#include "footballmgmt/reports.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/camp_theme.h"
#include "footballmgmt/health.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/practice.h"

namespace fmgmt {

namespace {

const Json& RP(const World& w) { return w.practiceData.at("reports"); }

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL"; }

std::string side_of(const std::string& group) { return group == "ST" ? "special" : offence_group(group) ? "offence" : "defence"; }

double srating(const World& w, const Staff& s, const char* key) { return s.ratings[static_cast<std::size_t>(w.sd.rating(key))]; }

const Staff* staff_of(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

double clamp01(double x) { return std::clamp(x, 0.0, 1.0); }

// keyed normal noise: stable for (team, player, season, what)
double keyed_gauss(const World& w, const std::string& key)
{
    Rng r(w.seed ^ Rng::hash("reports/" + key), 37);
    return r.gauss(0, 1);
}
double keyed_unit(const World& w, const std::string& key)
{
    Rng r(w.seed ^ Rng::hash("reports-u/" + key), 41);
    return r.unit();
}

const char* coordinator_for(const std::string& side) { return side == "offence" ? "Offensive coordinator" : side == "defence" ? "Defensive coordinator" : "Special teams coordinator"; }

ScoutSkills scaled(const World& w, const Staff& s, double mult)
{
    ScoutSkills k = scout_skills(w.sd, s);
    k.athleticism *= mult;
    k.technique *= mult;
    k.mental *= mult;
    k.potential *= mult;
    k.character *= mult;
    return k;
}

} // namespace

// ------------------------------------------------------------------ the duty

bool can_hold_report_duty(const World& w, const Staff& s) { return is_coach(w, s); }

std::string set_report_duty(World& w, const std::string& team, const std::string& side, const std::vector<std::string>& staffIds)
{
    if (side != "offence" && side != "defence") return "side must be offence or defence";
    return set_duty(w, team, "reports_" + side, staffIds);
}

void reports_init_duties(World& w) { duties_init(w); }

void reports_ai_layout(World& w, const std::string& team) { duties_ai_layout(w, team); }

ReportReader report_reader(const World& w, const std::string& team, const std::string& group)
{
    ReportReader rd;
    const std::string side = side_of(group);
    if (side == "special") { // read within the special teams duty
        const auto st = duty_holders(w, team, "special_teams");
        if (const Staff* s = st.empty() ? staff_of(w, team, "Special teams coordinator") : st.front()) {
            rd.skills = scaled(w, *s, 0.6 + 0.4 * coach_effectiveness(w, *s));
            rd.who = s->id;
            rd.evaluator = std::count(s->traits.begin(), s->traits.end(), "evaluator") > 0;
        }
        return rd;
    }
    const std::vector<const Staff*> holders = duty_holders(w, team, "reports_" + side);
    if (holders.empty()) { // uncovered: the coach running that side's practice covers it
        const auto runners = duty_holders(w, team, "practice_" + side);
        const Staff* runner = runners.empty() ? staff_of(w, team, coordinator_for(side)) : runners.front();
        if (!runner) runner = staff_of(w, team, "Head coach");
        if (!runner) return rd;
        rd.skills = scaled(w, *runner, RP(w).value("uncoveredShare", 0.75));
        rd.who = runner->id;
        rd.covering = true;
        rd.evaluator = std::count(runner->traits.begin(), runner->traits.end(), "evaluator") > 0;
        return rd;
    }
    ScoutSkills sum;
    sum.athleticism = sum.technique = sum.mental = sum.potential = sum.character = 0;
    for (const Staff* s : holders) {
        const ScoutSkills k = scaled(w, *s, 0.6 + 0.4 * coach_effectiveness(w, *s));
        sum.athleticism += k.athleticism;
        sum.technique += k.technique;
        sum.mental += k.mental;
        sum.potential += k.potential;
        sum.character += k.character;
        rd.evaluator = rd.evaluator || std::count(s->traits.begin(), s->traits.end(), "evaluator") > 0;
    }
    const double n = static_cast<double>(holders.size());
    rd.skills = scout_skills(w.sd, *holders.front());
    rd.skills.athleticism = sum.athleticism / n;
    rd.skills.technique = sum.technique / n;
    rd.skills.mental = sum.mental / n;
    rd.skills.potential = sum.potential / n;
    rd.skills.character = sum.character / n;
    rd.who = holders.front()->id;
    return rd;
}

// ------------------------------------------------------------------ bands

double band_floor(const World& w, const Player& p) { return w.fog.bands.floor[static_cast<std::size_t>(std::clamp(p.yearsPro, 0, 3))]; }

double band_open_width(const World& w, const std::string& team, const Player& p)
{
    const auto& B = w.fog.bands;
    double open = B.open[static_cast<std::size_t>(std::clamp(p.yearsPro, 0, 3))];
    if (p.yearsWithTeam == 0 && p.yearsPro > 0) { // new to you: the wider of the table and what your scouts had, + 2
        const Known* k = known_of(w, team, p.id);
        open = std::max(open, k && k->arrivalBand >= 0 ? k->arrivalBand : open) + B.newTeam;
    } else if (p.yearsWithTeam >= 1) open -= B.seasonWithYou; // one step after a full season with you
    return std::max(band_floor(w, p), open);
}

double rating_half_width(const World& w, const std::string& team, const Player& p, int rating)
{
    const auto f = w.files.find(p.id);
    if (f == w.files.end() || f->second.bandTeam != team || f->second.bandWidth < 0) return band_open_width(w, team, p);
    double hw = f->second.bandWidth;
    if (auto it = f->second.ratingBand.find(rating); it != f->second.ratingBand.end()) hw = std::max(hw, it->second);
    return hw <= w.fog.bands.exactAt ? 0.0 : hw;
}

void band_narrow(World& w, const std::string& team, Player& p, double exposure)
{
    PlayerFile& f = w.file(p.id);
    if (f.bandTeam != team || f.bandWidth < 0) {
        f.bandTeam = team;
        f.bandOpen = band_open_width(w, team, p);
        f.bandWidth = f.bandOpen;
        f.ratingBand.clear();
    }
    if (exposure <= 0) return;
    const double by = band_narrowing(w, team, p, exposure);
    const double floor = band_floor(w, p);
    f.bandWidth = std::max(floor, f.bandWidth - by);
    for (auto it = f.ratingBand.begin(); it != f.ratingBand.end();) {
        it->second = std::max(floor, it->second - by);
        if (it->second <= f.bandWidth + 1e-9) it = f.ratingBand.erase(it);
        else ++it;
    }
}

void band_injury_reopen(World& w, const std::string& team, const Player& p, const std::vector<int>& ratings)
{
    PlayerFile& f = w.file(p.id);
    if (team.empty() || f.bandTeam != team || f.bandWidth < 0) return; // not read yet: it opens wide anyway
    for (int i : ratings) f.ratingBand[i] = std::max(f.ratingBand.count(i) ? f.ratingBand[i] : 0.0, w.fog.bands.injuryReopen);
    w.log_tx(team, "band_reopened", p.id, std::to_string(ratings.size()) + " rating(s) back to +/-" + std::to_string(static_cast<int>(w.fog.bands.injuryReopen)) + " after a serious injury");
}

double band_narrowing(const World& w, const std::string& team, const Player& p, double exposure)
{
    const Json& R = RP(w);
    const ReportReader rd = report_reader(w, team, p.group);
    const double A = std::clamp(rd.judging(), 1.0, 20.0);
    const double acc = R.at("accuracy")[0].get<double>() + R.at("accuracy")[1].get<double>() * A / 20.0;
    const double filmRating = duty_rating(w, team, "film"); // the Cutting game film duty (04 A4); uncovered: nobody cuts it
    const double filmDuty = filmRating < 0 ? 0.0 : filmRating;
    const double film = (R.at("film")[0].get<double>() + R.at("film")[1].get<double>() * filmDuty / 20.0) * facility_effect(w, team, "film");
    const double eval = rd.evaluator ? R.value("evaluator", 1.5) : 1.0;
    return R.value("narrowPerWeek", 0.3) * acc * film * eval * exposure * camp_theme_exposure_mult(w, team); // #127 1 on 1s
}

double centre_error_sd(double judging) { return 0.5 + 2.5 * (1.0 - std::clamp(judging, 1.0, 20.0) / 20.0); }
double grade_error_sd(double judging) { return 1.0 + 7.0 * (1.0 - std::clamp(judging, 1.0, 20.0) / 20.0); }

int grade_meter(const World& w, double sd)
{
    const Json& M = RP(w).at("gradeMeter"); // sd at or under each cut-off: 4, 3, 2 blocks; else 1
    if (sd <= M[0].get<double>()) return 4;
    if (sd <= M[1].get<double>()) return 3;
    if (sd <= M[2].get<double>()) return 2;
    return 1;
}

// ------------------------------------------------------------------ the week

void report_practice_day(World& w, const std::string& playerId, bool full, bool limited, bool joint)
{
    const Json& E = RP(w).at("exposure");
    double u = full ? 1.0 : limited ? E.value("limitedDay", 0.5) : 0.0;
    if (joint) u *= E.value("joint", 1.25);
    w.file(playerId).exposureThisWeek += u;
}

namespace {

double week_exposure(const World& w, const PlayerFile& f)
{
    const Json& E = RP(w).at("exposure");
    if (f.exposureThisWeek <= 0 && f.lastGameShare <= 0) return 0.0; // out
    const double practice = E.value("practice", 0.6) * std::min(E.value("maxWeeks", 2.0), f.exposureThisWeek / E.value("daysForWeek", 3.0));
    const double game = f.lastGameShare > 0 ? E.value("game", 0.4) : 0.0;
    return practice + (f.exposureThisWeek > 0 ? game : (f.lastGameShare > 0 ? E.value("practice", 0.6) : 0.0));
}

std::string area_word(int area) { return area == 0 ? "athleticism" : area == 1 ? "technique" : "mental side"; }

// The reader's noisy look at his role's rating groups this week: the best and the worst.
std::pair<std::string, std::string> best_worst_groups(const World& w, const Player& p, double judging, const std::string& key)
{
    const RoleDef& role = w.pd.role(p.bestRole.empty() ? p.position : p.bestRole);
    std::map<std::string, std::pair<double, double>> g; // group label -> (weighted sum, weight)
    for (const auto& [i, wt] : role.weights) {
        const auto& def = w.pd.ratings[static_cast<std::size_t>(i)];
        auto& x = g[def.groupLabel];
        x.first += p.ratings[static_cast<std::size_t>(i)] * wt;
        x.second += wt;
    }
    std::string best, worst;
    double hi = -1e9, lo = 1e9;
    const double sd = centre_error_sd(judging) * 2.0;
    for (const auto& [label, x] : g) {
        if (x.second <= 0) continue;
        const double v = x.first / x.second + keyed_gauss(w, key + "/g/" + label) * sd;
        if (v > hi) { hi = v; best = label; }
        if (v < lo) { lo = v; worst = label; }
    }
    auto lower = [](std::string s) { if (!s.empty() && s[0] >= 'A' && s[0] <= 'Z') s[0] = static_cast<char>(s[0] - 'A' + 'a'); return s; };
    return {lower(best), lower(worst)};
}

} // namespace

void reports_week(World& w, const std::string& team, int week, const std::string& kind)
{
    const Json& R = RP(w);
    TeamFile& tf = w.teams.at(team);
    std::vector<Player*> people = w.on_team(team, Status::Roster);
    for (Player* p : w.on_team(team, Status::PracticeSquad)) people.push_back(p);
    for (Player* p : people) {
        PlayerFile& f = w.file(p->id);
        const ReportReader rd = report_reader(w, team, p->group);
        const double A = std::clamp(rd.judging(), 1.0, 20.0);
        const std::string key = team + "/" + p->id + "/" + std::to_string(w.year.season) + "/" + std::to_string(week) + "/" + kind;
        // the band: opened when he's new to this team's read, then narrowed by this week's exposure (#25 section 2)
        const double exposure = week_exposure(w, f);
        band_narrow(w, team, *p, exposure);
        // the shown grade (the truth is f.lastGrade, set by practice_week / camp)
        const bool practised = f.exposureThisWeek > 0;
        if (f.lastGrade >= 0 && practised) {
            const double sd = grade_error_sd(A);
            f.shownGrade = std::round(std::clamp(f.lastGrade + keyed_gauss(w, key + "/grade") * sd, 0.0, 100.0) * 10) / 10.0;
            f.recentShown.push_back(f.shownGrade);
            if (f.recentShown.size() > 4) f.recentShown.erase(f.recentShown.begin());
            // the weekly note
            PracticeNote n;
            n.season = w.year.season;
            n.week = week;
            n.playerId = p->id;
            n.readerId = rd.who;
            n.shownGrade = f.shownGrade;
            n.meter = grade_meter(w, sd);
            const int full = static_cast<int>(f.exposureThisWeek + 1e-9);
            n.participation = f.lastParticipation[0].empty() ? (full > 0 ? "Full" : "Limited") : f.lastParticipation[0] + " / " + f.lastParticipation[1] + " / " + f.lastParticipation[2];
            const auto [best, worst] = best_worst_groups(w, *p, A, key);
            const Json& NT = R.at("notes");
            if (f.shownGrade >= NT.value("sharp", 70.0)) n.note = "Sharp all week; " + best + " stood out";
            else if (f.shownGrade >= NT.value("solid", 60.0)) n.note = "Solid week; good " + best + ", " + worst + " still loose";
            else if (f.shownGrade >= NT.value("upDown", 50.0)) n.note = "Up and down; " + worst + " was loose";
            else n.note = "Struggled; " + worst + " a problem all week";
            // anything new: a rating the reader saw move (since his last note), development, effort, readiness
            if (f.noteOverall > 0 && std::abs(p->overall - f.noteOverall) >= NT.value("moveMin", 1) &&
                keyed_unit(w, key + "/move") < 0.35 + 0.6 * A / 20.0)
                n.news.push_back(p->overall > f.noteOverall ? best + " looks sharper" : worst + " slipping");
            const double potA = std::clamp(rd.skills.potential, 1.0, 20.0);
            const bool jumpTrue = p->age <= NT.value("jumpAge", 24) && p->potential(w.pd) - p->overall >= NT.value("jumpGap", 8) && f.lastGrade >= NT.value("jumpGrade", 64.0);
            const bool right = keyed_unit(w, key + "/dev") < R.at("growthRight")[0].get<double>() + R.at("growthRight")[1].get<double>() * potA / 20.0;
            if (jumpTrue && right) n.news.push_back("close to a jump");
            else if (!jumpTrue && !right && p->age <= NT.value("jumpAge", 24) && keyed_unit(w, key + "/false") < NT.value("falseNote", 0.08)) n.news.push_back("close to a jump"); // a wrong read
            if (p->age >= NT.value("ceilingAge", 27) && p->potential(w.pd) - p->overall <= 1 && right && keyed_unit(w, key + "/ceil") < 0.25) n.news.push_back("nearing his ceiling");
            if (loaf_chance(w, *p) > 0 && keyed_unit(w, key + "/loaf") < R.at("loafSpot")[0].get<double>() + R.at("loafSpot")[1].get<double>() * std::clamp(rd.skills.character, 1.0, 20.0) / 20.0)
                n.news.push_back("coasting this week");
            if (practice_group(w, team, p->id) != 0 && f.shownGrade >= NT.value("ready", 68.0)) n.news.push_back("ready for more snaps");
            n.notable = !n.news.empty() || f.shownGrade >= NT.value("notableHigh", 72.0) || f.shownGrade <= NT.value("notableLow", 46.0);
            f.noteOverall = p->overall;
            tf.practiceNotes.push_back(std::move(n));
        } else if (!practised) f.shownGrade = -1;
        f.exposureThisWeek = 0;
    }
    // keep this season's notes bounded (the latest 6 weeks)
    const int keepFrom = week - R.value("keepWeeks", 6);
    tf.practiceNotes.erase(std::remove_if(tf.practiceNotes.begin(), tf.practiceNotes.end(), [&](const PracticeNote& n) { return n.season == w.year.season && n.week < keepFrom && n.week != 0; }), tf.practiceNotes.end());
}

PracticeEvaluation full_evaluation(World& w, const std::string& team, const std::string& playerId, const std::string& kind)
{
    PracticeEvaluation ev;
    Player* p = w.player(playerId);
    if (!p) return ev;
    PlayerFile& f = w.file(playerId);
    const ReportReader rd = report_reader(w, team, p->group);
    const std::string key = team + "/" + p->id + "/" + std::to_string(w.year.season) + "/eval/" + kind + "/" + std::to_string(w.today);
    ev.season = w.year.season;
    ev.day = w.today;
    ev.kind = kind;
    ev.readerId = rd.who;
    const auto band = season_band(w, team, *p);
    const double centre = band.first;
    ev.verdict = w.fog.roleVerdicts.back().second;
    for (const auto& [min, label] : w.fog.roleVerdicts)
        if (centre >= min) { ev.verdict = label; break; }
    // letter grades by area (the reader's noise by his skill in that area), potential from his potential read
    const double skills[3] = {rd.skills.athleticism, rd.skills.technique, rd.skills.mental};
    const char* names[3] = {"athleticism", "technique", "mental"};
    const Area areas[3] = {Area::Physical, Area::Technical, Area::Mental};
    for (int a = 0; a < 3; ++a)
        ev.letters[names[a]] = w.fog.letter(area_score(w.pd, *p, areas[a]) + keyed_gauss(w, key + "/" + names[a]) * centre_error_sd(skills[a]) * 1.5);
    const double potSd = (w.fog.potentialNoiseFloor) * (w.fog.skillHigh - std::clamp(rd.skills.potential, 1.0, 20.0) / 20.0 * w.fog.skillSpan);
    ev.letters["potential"] = w.fog.letter(p->potential(w.pd) + keyed_gauss(w, key + "/pot") * potSd);
    // strengths and weaknesses: his role's ratings as the reader sees them
    const RoleDef& role = w.pd.role(p->bestRole.empty() ? p->position : p->bestRole);
    std::vector<std::pair<double, int>> seen;
    for (const auto& [i, wt] : role.weights) {
        const double sd = centre_error_sd(skills[static_cast<int>(w.pd.ratings[static_cast<std::size_t>(i)].area)]) * 2.0;
        seen.push_back({p->ratings[static_cast<std::size_t>(i)] + keyed_gauss(w, key + "/r" + std::to_string(i)) * sd, i});
    }
    std::sort(seen.begin(), seen.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
    for (std::size_t k = 0; k < seen.size() && k < 3; ++k) ev.strengths.push_back(w.pd.ratings[static_cast<std::size_t>(seen[k].second)].label);
    for (std::size_t k = 0; k < seen.size() && k < 3; ++k) ev.weaknesses.push_back(w.pd.ratings[static_cast<std::size_t>(seen[seen.size() - 1 - k].second)].label);
    // role fit and best position
    std::string bestRole = p->bestRole.empty() ? p->position : p->bestRole;
    double bestV = -1;
    for (const auto& rid : w.pd.graded_roles(p->group)) {
        const double v = role_overall(w.pd, *p, rid) + keyed_gauss(w, key + "/role/" + rid) * centre_error_sd(rd.judging());
        if (v > bestV) { bestV = v; bestRole = rid; }
    }
    ev.roleFit = bestRole == (p->bestRole.empty() ? p->position : p->bestRole) ? "Fits his role" : "Better suited as " + bestRole;
    ev.bestPosition = bestRole;
    // outlook: from his age against his position's peak, the reader's potential read
    // (M1: the club's reads, believed potential over his band's centre, not the truth's gap)
    const int gap = static_cast<int>(std::lround(believed(w, team, *p).potential - season_band(w, team, *p).first));
    ev.outlook = p->age <= 24 && gap >= 6 ? "Still growing" : gap >= 3 ? "Some growth left" : p->age >= 31 ? "On the decline" : "At his peak";
    // comparison with his position room (by the team's band centres)
    std::vector<std::pair<double, std::string>> room;
    for (Player* q : w.on_team(team, Status::Roster))
        if (q->group == p->group) room.push_back({season_band(w, team, *q).first, q->id});
    std::sort(room.begin(), room.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
    for (std::size_t k = 0; k < room.size(); ++k)
        if (room[k].second == p->id) ev.comparison = std::to_string(k + 1) + " of " + std::to_string(room.size()) + " in the " + p->group + " room";
    f.evaluations.push_back(ev);
    if (f.evaluations.size() > 4) f.evaluations.erase(f.evaluations.begin());
    return ev;
}

void evaluations_for_team(World& w, const std::string& team, const std::string& kind)
{
    for (Player* p : w.on_team(team, Status::Roster)) full_evaluation(w, team, p->id, kind);
}

void reports_new_league_year(World& w)
{
    for (auto& [id, f] : w.files) {
        f.bandWidth = -1; // reopens at the first read (offseason change is hidden until seen again)
        f.ratingBand.clear();
        f.shownGrade = -1;
        f.recentShown.clear();
        f.evaluations.clear();
        f.exposureThisWeek = 0;
        f.noteOverall = 0;
    }
    for (auto& [id, tf] : w.teams) tf.practiceNotes.clear();
}

Json reports_season_summary(const World& w)
{
    // own-player band widths at season end and shown-grade error, by the reader's judging (strong 13+ / weak < 9)
    double wS = 0, wW = 0, eS = 0, eW = 0;
    int nS = 0, nW = 0, gS = 0, gW = 0, overloaded = 0, holders = 0, uncovered = 0, notes = 0, notable = 0;
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            const PlayerFile& f = w.files.at(p->id);
            if (f.bandTeam != t.id || f.bandWidth < 0 || p->group == "ST") continue;
            const double A = report_reader(w, t.id, p->group).judging();
            if (A >= 13) { wS += f.bandWidth; ++nS; }
            else if (A < 9) { wW += f.bandWidth; ++nW; }
            if (f.shownGrade >= 0 && f.lastGrade >= 0) {
                if (A >= 13) { eS += std::abs(f.shownGrade - f.lastGrade); ++gS; }
                else if (A < 9) { eW += std::abs(f.shownGrade - f.lastGrade); ++gW; }
            }
        }
        for (const char* side : {"offence", "defence"}) {
            const auto ids = duty_holders(w, t.id, std::string("reports_") + side);
            if (ids.empty()) ++uncovered;
            for (const Staff* s : ids) {
                ++holders;
                if (coach_load(w, *s) > coach_capacity(w, *s) * 1.5) ++overloaded;
            }
        }
        for (const auto& n : tf.practiceNotes) { ++notes; notable += n.notable; }
    }
    Json j;
    j["bandStrong"] = nS ? std::round(wS / nS * 100) / 100.0 : 0.0;
    j["bandWeak"] = nW ? std::round(wW / nW * 100) / 100.0 : 0.0;
    j["bandStrongN"] = nS;
    j["bandWeakN"] = nW;
    j["gradeErrStrong"] = gS ? std::round(eS / gS * 100) / 100.0 : 0.0;
    j["gradeErrWeak"] = gW ? std::round(eW / gW * 100) / 100.0 : 0.0;
    j["holders"] = holders;
    j["overloadedHolders"] = overloaded;
    j["uncoveredSides"] = uncovered;
    j["notablePct"] = notes ? std::round(1000.0 * notable / notes) / 10.0 : 0.0;
    return j;
}

} // namespace fmgmt
