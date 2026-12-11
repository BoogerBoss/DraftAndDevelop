#include "footballmgmt/sponsors.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/relations.h"

#include "footballmgmt/duties.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/reports.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/dates.h"
#include "footballmgmt/health.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/schemes.h"

namespace fmgmt {

namespace {

const Json& P(const World& w) { return w.practiceData; }
const Json& H(const World& w) { return w.healthData; }

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL"; }

const Staff* staff_of(const World& w, const std::string& team, const std::string& role, int index = 0)
{
    int k = 0;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role && k++ == index) return &s;
    return nullptr;
}

double rating(const World& w, const Staff* s, const char* key, double fallback = 10)
{
    return s ? s->ratings[static_cast<std::size_t>(w.sd.rating(key))] : fallback;
}

int poisson(Rng& r, double mean)
{
    if (mean <= 0) return 0;
    int k = 0;
    double p = std::exp(-mean), s = p, u = r.unit();
    while (u > s && k < 50) { ++k; p *= mean / k; s += p; }
    return k;
}

double trait(const World& w, const Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }
double hidden(const World& w, const Player& p, const char* k) { return p.hidden[static_cast<std::size_t>(w.pd.hidden_index(k))]; }
double prating(const World& w, const Player& p, const char* k) { return p.ratings[static_cast<std::size_t>(w.pd.rating(k))]; }

// "level:focus" | "off" | "extra" | "game" | "post_game" | "travel"
PracticeSession parse_session(const std::string& s)
{
    PracticeSession x;
    const auto c = s.find(':');
    if (c == std::string::npos) x.level = s;
    else { x.level = s.substr(0, c); x.focus = s.substr(c + 1); }
    return x;
}

bool fixed_block(const std::string& level) { return level == "off" || level == "extra" || level == "game" || level == "post_game" || level == "travel"; }

const Game* game_of(const World& w, const std::string& team, int week)
{
    for (const auto& g : w.season.schedule.games)
        if (g.week == week && (g.home == team || g.away == team)) return &g;
    return nullptr;
}

// The team's game weeks from `from` to `to` inclusive (byes don't count).
int game_weeks(const World& w, const std::string& team, int from, int to)
{
    int n = 0;
    for (int k = from; k <= to; ++k) n += game_of(w, team, k) != nullptr;
    return n;
}

double fatigue_value(const World& w, double f)
{
    for (const auto& s : P(w).at("fatigueStates"))
        if (f < s.at("below").get<double>()) return s.at("value").get<double>();
    return 0.25;
}

std::string word_of(const Json& words, double x)
{
    for (const auto& s : words)
        if (x < s.at("below").get<double>()) return s.at("word").get<std::string>();
    return words.back().at("word").get<std::string>();
}

// Per-rating static facts the session loop needs.
struct RatingInfo {
    std::vector<int> area;      // 0 physical, 1 technical, 2 mental
    std::vector<bool> contact, never;
};
RatingInfo rating_info(const World& w)
{
    RatingInfo ri;
    const std::size_t n = w.pd.ratings.size();
    ri.area.resize(n);
    ri.contact.assign(n, false);
    ri.never.assign(n, false);
    for (std::size_t i = 0; i < n; ++i) ri.area[i] = static_cast<int>(w.pd.ratings[i].area);
    for (const auto& k : P(w).at("contactSkills")) ri.contact[static_cast<std::size_t>(w.pd.rating(k.get<std::string>()))] = true;
    for (const auto& k : P(w).at("neverTrained")) ri.never[static_cast<std::size_t>(w.pd.rating(k.get<std::string>()))] = true;
    return ri;
}

std::vector<bool> role_used(const World& w, const Player& p)
{
    std::vector<bool> used(w.pd.ratings.size(), false);
    const RoleDef& role = w.pd.role(p.bestRole.empty() ? p.position : p.bestRole);
    for (const auto& [i, wt] : role.weights) used[static_cast<std::size_t>(i)] = true;
    return used;
}

// The focus list for a player (offence or defence; specialists both).
std::vector<bool> focus_list(const World& w, const Json& focus, const Player& p)
{
    std::vector<bool> on(w.pd.ratings.size(), false);
    auto add = [&](const char* side) {
        if (!focus.contains(side)) return;
        for (const auto& k : focus.at(side)) on[static_cast<std::size_t>(w.pd.rating(k.get<std::string>()))] = true;
    };
    if (p.group == "ST") { add("off"); add("def"); }
    else add(offence_group(p.group) ? "off" : "def");
    return on;
}

double runner_quality(const World& w, const std::string& team, const Player& p)
{
    const char* role = p.group == "ST" ? "Special teams coordinator" : offence_group(p.group) ? "Offensive coordinator" : "Defensive coordinator";
    return std::clamp(rating(w, staff_of(w, team, role), "game_preparation") / 20.0, 0.0, 1.0);
}

double team_runner_quality(const World& w, const std::string& team)
{
    return std::clamp((rating(w, staff_of(w, team, "Offensive coordinator"), "game_preparation") + rating(w, staff_of(w, team, "Defensive coordinator"), "game_preparation")) / 40.0, 0.0, 1.0);
}

double scout_quality(const World& w, const std::string& team)
{
    // the Scout team and youth development duty (04 A4); uncovered keeps the neutral look (10) until the full staff (#13)
    const double r = duty_rating(w, team, "scout_team");
    return std::clamp((r < 0 ? 10.0 : r) / 20.0, 0.0, 1.0);
}

// Assigned individual-training players per position coach (0 offence, 1 defence and specialists).
std::array<int, 2> coach_load(const World& w, const std::string& team)
{
    std::array<int, 2> n{0, 0};
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const PlayerFile& f = w.files.at(p->id);
        if (!f.trainFocus.empty() || !f.retrainRole.empty()) n[offence_group(p->group) ? 0 : 1]++;
    }
    return n;
}

enum class Part { Full, Limited, Dnp };

// What the week's sessions accumulate for the log.
struct WeekCtx {
    double install = 0;
    int injuries = 0, fullPads = 0, maxMinutes = 0;
    int full = 0, limited = 0, dnp = 0, rested = 0, extraDays = 0, extraStayed = 0;
    double injuryMult = 1.0; // camp
};

struct TeamCtx {
    std::string team;
    std::vector<Player*> people;          // roster + practice squad
    std::map<std::string, int> group;     // practice group
    std::map<std::string, double> tag;    // rep tag multiplier, normalised within the group
    std::array<double, 3> value{1, 1, 1};  // rep plan values
    double scoutLook = 1.0, installLook = 1.0, runnerTeam = 0.5, coachStyle = 1.0, film = 1.0, prevention = 1.0;
    std::array<int, 2> load{0, 0};
    RatingInfo ri;
    std::map<std::string, std::vector<bool>> used;
};

TeamCtx team_ctx(World& w, const std::string& team, const std::string& repPlan)
{
    TeamCtx c;
    c.team = team;
    for (Player* p : w.on_team(team, Status::Roster)) c.people.push_back(p);
    for (Player* p : w.on_team(team, Status::PracticeSquad)) c.people.push_back(p);
    const Json& RP = P(w).at("repPlans").contains(repPlan) ? P(w).at("repPlans").at(repPlan) : P(w).at("repPlans").at("game_prep");
    for (int k = 0; k < 3; ++k) c.value[static_cast<std::size_t>(k)] = RP.at("value")[static_cast<std::size_t>(k)].get<double>();
    const TeamFile& tf = w.teams.at(team);
    std::array<double, 3> tagSum{0, 0, 0};
    std::array<int, 3> tagN{0, 0, 0};
    for (Player* p : c.people) {
        const int g = practice_group(w, team, p->id);
        c.group[p->id] = g;
        double t = 1.0;
        if (auto it = tf.repTag.find(p->id); it != tf.repTag.end() && P(w).at("repTags").contains(it->second)) t = P(w).at("repTags").at(it->second).get<double>();
        c.tag[p->id] = t;
        tagSum[static_cast<std::size_t>(g)] += t;
        tagN[static_cast<std::size_t>(g)]++;
        c.used[p->id] = role_used(w, *p);
    }
    // more reps for one come out of the others in his group
    for (auto& [id, t] : c.tag) {
        const auto g = static_cast<std::size_t>(c.group[id]);
        if (tagN[g] > 0 && tagSum[g] > 0) t *= tagN[g] / tagSum[g];
    }
    const Json& SL = P(w).at("scoutLook");
    const double sq = scout_quality(w, team);
    c.scoutLook = SL.value("min", 0.8) + (SL.value("max", 1.1) - SL.value("min", 0.8)) * sq;
    c.installLook = SL.value("installMin", 0.9) + (SL.value("installMax", 1.1) - SL.value("installMin", 0.9)) * sq;
    c.runnerTeam = team_runner_quality(w, team);
    // #95 T5: the head coach's coaching style, x0.92 (Player's coach) to x1.12 (Taskmaster)
    c.coachStyle = trait_mult(w, team, "fatigue") * coach_effect_mult(w, "practiceFatigue", coach_tendency(w, team_coach(w, team, "Head coach"), "coaching_style"));
    c.film = facility_effect(w, team, "film");
    c.prevention = prevention_mult(w, team);
    c.load = coach_load(w, team);
    c.ri = rating_info(w);
    return c;
}

// His participation today (#22 section 7).
Part participation(World& w, const TeamCtx& c, const Player& p, bool paddedDay, bool& rested)
{
    rested = false;
    const PlayerFile& f = w.files.at(p.id);
    if (w.injured(p) && !f.playingThrough) return Part::Dnp;
    if (f.suspendedGames > 0) return Part::Dnp;
    if (f.holdIn && f.holdoutUntil > w.today) return Part::Dnp;
    if (auto it = w.teams.at(c.team).repTag.find(p.id); it != w.teams.at(c.team).repTag.end() && it->second == "rest") { rested = true; return Part::Dnp; }
    if (f.playingThrough) return Part::Limited;
    const Json& PA = P(w).at("participation");
    if (paddedDay && p.status == Status::Roster && p.age >= PA.value("restAge", 30)) {
        if (f.wear >= PA.value("restWear", 0.6)) { rested = true; return Part::Dnp; }
        if (f.wear >= PA.value("limitedWear", 0.45)) return Part::Limited;
    }
    return Part::Full;
}

// One session for every participant.
void run_session(World& w, TeamCtx& c, const PracticeSession& s, const std::map<std::string, Part>& part, WeekCtx& wk, Rng& r)
{
    const Json& L = P(w).at("levels");
    if (!L.contains(s.level)) return;
    const Json& lv = L.at(s.level);
    const Json& F = P(w).at("focuses");
    const std::string fid = s.focus.empty() ? "standard" : s.focus;
    const Json& fo = F.contains(fid) ? F.at(fid) : F.at("standard");
    const double inten = P(w).at("intensity").value(s.intensity, 1.0);
    const bool standard = fid == "standard" || fo.value("all", false);
    const bool standardHalf = lv.value("standardHalf", true);
    const bool team = fo.value("team", false);
    const bool field = lv.value("field", false);
    const bool padded = lv.value("padded", false);
    const double fw = P(w).value("focusWeight", 2.0);
    const double unused = P(w).value("unusedShare", 0.3);
    const double growthMult = fo.value("growth", 1.0);
    const Json& RU = P(w).at("rust");
    const Json& PA = P(w).at("participation");
    const Json& WR = H(w).at("wear");
    const double lifting = lv.value("lifting", false) ? WR.value("lifting", 0.001) * facility_effect(w, c.team, "strength") : 0.0;
    const Json& ind = P(w).at("individual");
    const double profMult = trait_mult(w, c.team, "proficiency");
    if (padded) wk.fullPads++;
    if (padded || s.level == "shells") practice_fights(w, c.team, inten, w.today < w.year.day_of("cutdown")); // #5 A5
    std::vector<double> wts;
    std::vector<Player*> pool;
    for (Player* p : c.people) {
        const auto pit = part.find(p->id);
        const Part pt = pit == part.end() ? Part::Dnp : pit->second;
        double pm = pt == Part::Full ? 1.0 : pt == Part::Limited ? PA.value("limited", 0.5) : 0.0;
        if (pt == Part::Dnp) {
            if (s.level == "classroom") pm = 1.0;
            else if (s.level == "walkthrough") pm = PA.value("dnpWalkthrough", 0.5);
            else continue;
        }
        // Limited: no contact - full pads count as shells for him
        const Json& my = pt == Part::Limited && padded ? L.at("shells") : lv;
        PlayerFile& f = w.file(p->id);
        if (f.practiceRatingUnits.size() != w.pd.ratings.size()) f.practiceRatingUnits.assign(w.pd.ratings.size(), 0.0);
        const double fv = fatigue_value(w, f.fatigue);
        const std::vector<bool> on = standard ? std::vector<bool>() : focus_list(w, fo, *p);
        const std::vector<bool>& used = c.used[p->id];
        const int g = c.group.count(p->id) ? c.group.at(p->id) : 2;
        const double tag = c.tag.count(p->id) ? c.tag.at(p->id) : 1.0;
        const double scale = pm * fv * inten * growthMult;
        double total = 0;
        if (scale > 0 && !(pt == Part::Dnp && s.level != "classroom" && s.level != "walkthrough"))
            for (std::size_t i = 0; i < w.pd.ratings.size(); ++i) {
                if (c.ri.never[i]) continue;
                const char* areaKey = c.ri.area[i] == 0 ? "physical" : c.ri.area[i] == 1 ? "technical" : "mental";
                double st = c.ri.contact[i] ? my.value("contact", 0.0) : my.at("strength").value(areaKey, 0.0);
                if (st <= 0) continue;
                double fm = 1.0;
                if (!standard) fm = standardHalf ? (on[i] ? 0.5 + 0.5 * fw : 0.5) : (on[i] ? 1.0 : 0.0);
                if (fm <= 0) continue;
                double rep = 1.0;
                if (team) {
                    rep = c.value[static_cast<std::size_t>(g)] * tag;
                    // scout-look snaps: the scout team's contact and physical work at the second team's value
                    if (g == 2 && (c.ri.contact[i] || c.ri.area[i] == 0)) rep = std::max(rep, c.value[1] * c.scoutLook);
                }
                const double u = st * fm * rep * (used[i] ? 1.0 : unused) * scale;
                f.practiceRatingUnits[i] += u;
                total += u;
            }
        f.practiceUnits += total;
        // fatigue: a tired player's load is lightened too
        const double fat = my.value("fatigue", 0.0);
        f.fatigue = std::clamp(f.fatigue + (fat > 0 ? fat * inten * c.coachStyle * pm * fv : fat), 0.0, 1.0);
        // rust: field sessions clear it (specialists get kicking reps); Limited halves clearing
        double clear = -std::min(0.0, fo.contains("rust") && padded ? fo.at("rust").get<double>() : my.value("rust", 0.0));
        if (p->group == "ST" && field) clear = std::max(clear, fid == "special_teams" ? RU.value("specialistFocus", 0.35) : RU.value("specialistField", 0.2));
        if (pt == Part::Limited) clear *= 0.5;
        if (pt != Part::Dnp && clear > 0) f.rust = std::max(0.0, f.rust - clear);
        if (pt != Part::Dnp && (s.level == "full_pads" || s.level == "shells")) f.contactThisWeek = true;
        // wear: contact practice (x toughness and prevention), lifting (x the weight room), recovery clears a little
        if (pt != Part::Dnp) {
            const double cw = fo.contains("wear") && padded ? fo.at("wear").get<double>() : my.value("wear", 0.0);
            if (cw > 0) f.wear = std::min(1.0, f.wear + cw * inten * toughness_mult(w, *p) * c.prevention);
            else if (cw < 0) f.wear = std::max(0.0, f.wear + cw);
            if (lifting > 0) f.wear = std::min(1.0, f.wear + lifting);
            f.seasonPeakWear = std::max(f.seasonPeakWear, f.wear);
        }
        // retraining: reps at the new role in field sessions
        if (!f.retrainRole.empty() && field && pt != Part::Dnp) {
            const double learning = hidden(w, *p, "learning");
            f.retrainProgress += ind.value("retrainPerWeek", 3.0) / 5.0 * individual_quality(w, c.team, *p) * (0.5 + learning / 21.0) * profMult * pm;
        }
        if (pt != Part::Dnp && my.value("injury", 0.0) > 0) { pool.push_back(p); wts.push_back(injury_pick_weight(w, *p, f) * pm * fv); }
    }
    // install toward the next game
    wk.install += lv.value("install", 0.0) * inten * fo.value("install", 1.0) * c.film * (0.9 + 0.2 * c.runnerTeam) * c.installLook;
    // practice injuries (placeholder until the sim): x the practice runner's rep management
    const double injW = lv.value("injury", 0.0) * (padded ? fo.value("injury", 1.0) : 1.0) * inten;
    if (w.rules.sliders.injuries && injW > 0 && !pool.empty()) {
        const double mean = P(w).value("practiceInjuriesPerSession", 0.12) * injW * (1.1 - 0.2 * c.runnerTeam) * c.prevention * wk.injuryMult * w.rules.sliders.injuryRate;
        const int n = poisson(r, mean);
        for (int k = 0; k < n; ++k) {
            Player* p = pool[static_cast<std::size_t>(r.weighted(wts))];
            if (w.injured(*p)) continue;
            inflict_injury(w, c.team, p->id, wk.injuryMult != 1.0 ? "camp_injury" : "practice_injury", r);
            ++wk.injuries;
        }
    }
}

// Block 3: extra work on his individual focus (#22 section 6).
void run_extra(World& w, TeamCtx& c, const std::map<std::string, Part>& part, WeekCtx& wk, Rng& r)
{
    const Json& E = P(w).at("extraWork");
    for (Player* p : c.people) {
        PlayerFile& f = w.file(p->id);
        if (f.trainFocus.empty() && f.retrainRole.empty()) continue;
        const auto pit = part.find(p->id);
        if (pit == part.end() || pit->second == Part::Dnp) continue;
        ++wk.extraDays;
        ++f.extraDays;
        if (!r.chance(extra_work_benefit(w, *p))) continue;
        ++wk.extraStayed;
        ++f.extraStayed;
        const double q = individual_quality(w, c.team, *p) * fatigue_value(w, f.fatigue) * (pit->second == Part::Limited ? 0.5 : 1.0);
        if (!f.retrainRole.empty()) { f.retrainProgress += P(w).at("individual").value("retrainPerWeek", 3.0) / 10.0 * q; continue; }
        if (f.practiceRatingUnits.size() != w.pd.ratings.size()) f.practiceRatingUnits.assign(w.pd.ratings.size(), 0.0);
        const auto& used = c.used[p->id];
        int n = 0;
        for (std::size_t i = 0; i < w.pd.ratings.size(); ++i) n += used[i] && !c.ri.never[i] && w.pd.ratings[i].group == f.trainFocus;
        if (n == 0) continue;
        const double u = E.value("units", 0.35) * q;
        for (std::size_t i = 0; i < w.pd.ratings.size(); ++i)
            if (used[i] && !c.ri.never[i] && w.pd.ratings[i].group == f.trainFocus) f.practiceRatingUnits[i] += u;
        f.practiceUnits += u * n;
    }
    (void)wk;
}

// Fatigue's nightly recovery for a team's players (#32 section 2).
void nightly(World& w, const std::string& team, bool dayOff)
{
    const Json& FA = H(w).at("fatigue");
    const double staff = recovery_staff(w, team);
    const double med = medical_centre_mult(w, team);
    for (auto& p : w.st.players) {
        if (p.teamId != team) continue;
        PlayerFile& f = w.file(p.id);
        const double rec = hidden(w, p, "recovery"); // #184 57: the hidden trait (was healing; the rating is cut)
        const double n = FA.value("nightly", 0.0952) * (0.7 + 0.6 * (rec - 1.0) / 19.0) * (0.9 + 0.2 * staff / 20.0) * med * (1.0 + facility_value(w, team, "recovery")); // #78
        f.fatigue = std::clamp(f.fatigue * (1.0 - n) - (dayOff ? FA.value("dayOff", 0.3) : 0.0), 0.0, 1.0);
    }
}

// Travel day load (#32 section 5).
void travel(World& w, const TeamCtx& c, const Game& g)
{
    const Json& T = H(w).at("travel");
    // #132 Q7 "where he flew from": the leg the team flies to this game - from home, or inside a road block across the
    // Atlantic only the hop from the last game's city (the transatlantic load is the flight out's)
    const TripLeg leg = trip_leg(w.L, w.season.schedule, g, c.team);
    if (!leg.travels) return; // a home game: no flight (fix: a European club's home game against a North American club used to load it)
    const bool across = leg.crosses;
    const std::string tier = across ? "intercontinental" : w.L.tier_for(leg.km).id;
    double load = T.at("tierLoad").value(tier, 0.0);
    if (!across && leg.toUtc - leg.fromUtc >= T.value("eastHours", 2)) load *= T.value("eastBound", 1.25);
    const double ops = 1.1 - 0.2 * rating(w, staff_of(w, c.team, "Director of team operations"), "organisation") / 20.0;
    for (Player* p : c.people) {
        if (p->status != Status::Roster) continue;
        PlayerFile& f = w.file(p->id);
        const double adapt = 1.2 - 0.4 * hidden(w, *p, "adaptability") / 20.0;
        f.fatigue = std::min(1.0, f.fatigue + load * adapt * ops);
        if (across) { f.wear = std::min(1.0, f.wear + T.value("wear", 0.03)); f.seasonPeakWear = std::max(f.seasonPeakWear, f.wear); }
    }
}

// One day of three blocks.
void run_day(World& w, TeamCtx& c, const PracticeDay& d, WeekCtx& wk, Rng& r, const Game* g, std::array<std::string, 7>* partWord, int dayIndex)
{
    bool off = true, paddedDay = false, practiceDay = false, jointDay = false;
    int minutes = 0;
    for (int b = 0; b < 3; ++b) {
        const auto& s = d.blocks[static_cast<std::size_t>(b)];
        if (s.level != "off") off = false;
        jointDay = jointDay || s.focus == "joint";
        if (P(w).at("levels").contains(s.level)) {
            practiceDay = true;
            paddedDay = paddedDay || P(w).at("levels").at(s.level).value("padded", false);
            if (b < 2) minutes += P(w).at("levels").at(s.level).value("minutes", 0);
        }
    }
    wk.maxMinutes = std::max(wk.maxMinutes, minutes);
    std::map<std::string, Part> part;
    if (practiceDay)
        for (Player* p : c.people) {
            bool rested = false;
            const Part pt = participation(w, c, *p, paddedDay, rested);
            part[p->id] = pt;
            PlayerFile& f = w.file(p->id);
            if (pt == Part::Full) { ++wk.full; ++f.partFull; }
            else if (pt == Part::Limited) { ++wk.limited; ++f.partLimited; }
            else { ++wk.dnp; ++f.partDnp; wk.rested += rested; }
            if (partWord && dayIndex >= 2 && dayIndex <= 4) f.lastParticipation[static_cast<std::size_t>(dayIndex - 2)] = pt == Part::Full ? "Full" : pt == Part::Limited ? "Limited" : "DNP";
            report_practice_day(w, p->id, pt == Part::Full, pt == Part::Limited, jointDay); // #28 exposure
        }
    bool travelled = false;
    for (int b = 0; b < 3; ++b) {
        const auto& s = d.blocks[static_cast<std::size_t>(b)];
        if (s.level == "travel") {
            if (!travelled && g) travel(w, c, *g);
            travelled = true;
        } else if (s.level == "extra") run_extra(w, c, part, wk, r);
        else if (!fixed_block(s.level)) run_session(w, c, s, part, wk, r);
    }
    nightly(w, c.team, off);
}

void finish_retraining(World& w, const std::vector<Player*>& people)
{
    for (Player* p : people) {
        PlayerFile& f = w.file(p->id);
        if (f.retrainRole.empty() || f.retrainProgress < 1.0) continue;
        const int whole = static_cast<int>(f.retrainProgress);
        auto& v = p->proficiency[f.retrainRole];
        v = std::min(100, v + whole);
        f.retrainProgress -= whole;
    }
}

// The weekly practice grade (progression.md 5d; #32 section 7); -1 = a DNP week.
double weekly_grade(const World& w, const std::string& team, const Player& p, int fullDays, int limitedDays)
{
    if (fullDays + limitedDays == 0) return -1;
    const Json& G = P(w).at("grade");
    const PlayerFile& f = w.files.at(p.id);
    const bool off = offence_group(p.group);
    const Staff* pc = staff_of(w, team, "Position coach", off ? 0 : 1);
    const double coach = pc ? group_teaching_factor(w, pc, p.group) * (rating(w, pc, "co_technical") + rating(w, pc, "co_mental") + rating(w, pc, "co_physical")) / 60.0 : 0.5; // #13: his group slider
    const Staff* co = staff_of(w, team, p.group == "ST" ? "Special teams coordinator" : off ? "Offensive coordinator" : "Defensive coordinator");
    const double side = rating(w, co, p.group == "ST" ? "special_teams" : off ? "offence" : "defence") / 20.0;
    const double input = (coach + side + runner_quality(w, team, p)) / 3.0;
    const double pers = (trait(w, p, "work_ethic") + trait(w, p, "professionalism") + trait(w, p, "coachability")) / 3.0;
    const double cap = G.value("moodCap", 6.0);
    double g = G.value("base", 62.0) + G.value("coaching", 30.0) * (input - 0.5) + G.value("personality", 1.2) * (pers - 10.5) +
               std::clamp(G.value("mood", 6.0) * mood_score(w, p.id) / 30.0, -cap, cap);
    double health = 0;
    const auto& gf = G.at("fatigue");
    if (f.fatigue > gf[0].get<double>()) health += gf[1].get<double>() * (f.fatigue - gf[0].get<double>());
    const auto& gw = G.at("wear");
    if (f.wear > gw[0].get<double>()) health += gw[1].get<double>() * (f.wear - gw[0].get<double>()) / gw[2].get<double>();
    health += G.value("rust", 5.0) * f.rust;
    if (limitedDays > 0 && f.playingThrough) health += G.value("limitedHurt", 5.0);
    g -= std::min(health, G.value("healthCap", 25.0));
    // #3 section 5: scheme understanding (his effective proficiency in the scheme his side runs)
    g += scheme_grade_term(w, team, p);
    // #31: off weeks, one-sided (the model's grade is his best that week), re-centred so the league average holds
    if (G.contains("offWeek")) {
        const Json& OW = G.at("offWeek");
        const double c = p.trait_h(w.pd, "consistency");
        auto at = [&](const Json& pts, std::size_t k) { // interpolate column k of [[consistency, ...], ...]
            for (std::size_t i = 1; i < pts.size(); ++i)
                if (c <= pts[i][0].get<double>()) {
                    const double x0 = pts[i - 1][0].get<double>(), x1 = pts[i][0].get<double>();
                    return pts[i - 1][k].get<double>() + (pts[i][k].get<double>() - pts[i - 1][k].get<double>()) * std::clamp((c - x0) / (x1 - x0), 0.0, 1.0);
                }
            return pts.back()[k].get<double>();
        };
        const KeyedNoise kn{w.seed ^ Rng::hash("off-week")};
        const std::string key = p.id + "/" + std::to_string(w.today);
        g += OW.value("recentre", 1.1);
        if (kn.unit(key) < at(OW.at("chance"), 1)) g -= at(OW.at("drop"), 1) + kn.unit(key + "/drop") * (at(OW.at("drop"), 2) - at(OW.at("drop"), 1));
    }
    return std::clamp(g, 0.0, 100.0);
}

PracticeWeekLog new_log(const World& w, int week, const PracticeWeek& plan)
{
    PracticeWeekLog log;
    log.season = w.year.season;
    log.week = week;
    log.kind = plan.preset;
    log.repPlan = plan.repPlan;
    log.days = plan.days;
    return log;
}

void close_log(World& w, const std::string& team, PracticeWeekLog& log, const WeekCtx& wk)
{
    log.install = std::round(wk.install * 100) / 100.0;
    log.injuries = wk.injuries;
    log.fullPads = wk.fullPads;
    log.maxFieldMinutes = wk.maxMinutes;
    log.full = wk.full;
    log.limited = wk.limited;
    log.dnp = wk.dnp;
    log.rested = wk.rested;
    log.extraDays = wk.extraDays;
    log.extraStayed = wk.extraStayed;
    double fs = 0, rs = 0, ws = 0, gs = 0;
    int n = 0, gn = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const PlayerFile& f = w.files.at(p->id);
        fs += f.fatigue;
        rs += f.rust;
        ws += f.wear;
        ++n;
        if (f.lastGrade >= 0) { gs += f.lastGrade; ++gn; }
    }
    log.meanFatigue = n ? std::round(fs / n * 1000) / 1000.0 : 0;
    log.meanRust = n ? std::round(rs / n * 1000) / 1000.0 : 0;
    log.meanWear = n ? std::round(ws / n * 1000) / 1000.0 : 0;
    log.meanGrade = gn ? std::round(gs / gn * 10) / 10.0 : 0;
}

} // namespace

double practice_weekly_grade(const World& w, const std::string& team, const Player& p, int fullDays, int limitedDays) { return weekly_grade(w, team, p, fullDays, limitedDays); }

// ------------------------------------------------------------------ planning and limits

PracticeWeek practice_preset(const World& w, const std::string& name)
{
    const Json& PR = P(w).at("presets");
    const Json& x = PR.contains(name) ? PR.at(name) : PR.at("standard");
    PracticeWeek wk;
    wk.preset = PR.contains(name) ? name : "standard";
    wk.repPlan = x.value("repPlan", std::string("game_prep"));
    for (const auto& day : x.at("days")) {
        PracticeDay d;
        for (std::size_t b = 0; b < 3 && b < day.size(); ++b) d.blocks[b] = parse_session(day[b].get<std::string>());
        wk.days.push_back(d);
    }
    return wk;
}

std::string check_practice_plan(const World& w, const std::string& team, const PracticeWeek& plan, int week)
{
    const Json& L = P(w).at("levels");
    const Json& F = P(w).at("focuses");
    const Json& letters = P(w).at("levelLetters");
    const auto& R = w.rules.practice;
    if (plan.days.size() != 7) return "a week has 7 days";
    if (!P(w).at("repPlans").contains(plan.repPlan)) return "unknown rep plan " + plan.repPlan;
    const bool bye = !game_of(w, team, week);
    int pads = 0;
    static const char* names[] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    std::vector<bool> dayOff(7, false);
    for (std::size_t d = 0; d < 7; ++d) {
        int minutes = 0, padsToday = 0;
        bool off = true;
        for (std::size_t b = 0; b < 3; ++b) {
            const PracticeSession& s = plan.days[d].blocks[b];
            if (s.level != "off") off = false;
            if (fixed_block(s.level)) {
                if (b < 2 && s.level == "extra") return std::string(names[d]) + ": extra work belongs in block 3";
                if (b == 2 && s.level != "extra" && s.level != "off" && s.level != "post_game" && s.level != "travel") return std::string(names[d]) + ": block 3 is extra work";
                continue;
            }
            if (b == 2) return std::string(names[d]) + ": block 3 is always extra work";
            if (!L.contains(s.level)) return "unknown level " + s.level;
            const std::string fid = s.focus.empty() ? "standard" : s.focus;
            if (!F.contains(fid)) return "unknown focus " + fid;
            bool allowed = false;
            for (char ch : F.at(fid).value("levels", std::string()))
                allowed = allowed || letters.value(std::string(1, ch), std::string()) == s.level;
            if (!allowed) return F.at(fid).value("label", fid) + " can't be run in " + L.at(s.level).value("label", s.level);
            if (F.at(fid).value("campOnly", false)) return F.at(fid).value("label", fid) + " is for training camp only, with a booked partner";
            if (!P(w).at("intensity").contains(s.intensity)) return "unknown intensity " + s.intensity;
            minutes += L.at(s.level).value("minutes", 0);
            if (L.at(s.level).value("padded", false)) { ++pads; ++padsToday; }
            if (!bye && d == 5 && s.level != "walkthrough" && s.level != "classroom" && s.level != "recovery")
                return "the day before a game is walkthrough and light work only";
        }
        if (padsToday > R.fullPadsPerDay) return std::string(names[d]) + " has " + std::to_string(padsToday) + " padded practices (the rules allow " + std::to_string(R.fullPadsPerDay) + " a day)";
        if (minutes > R.fieldMinutesPerDay) return std::string(names[d]) + " has " + std::to_string(minutes) + " minutes of field time (the rules allow " + std::to_string(R.fieldMinutesPerDay) + ")";
        dayOff[d] = off;
    }
    if (!bye && plan.days[6].blocks[1].level != "game") return "the game day is fixed";
    if (bye) {
        int run = 0;
        for (int d = 6; d >= 0 && dayOff[static_cast<std::size_t>(d)]; --d) ++run;
        if (run < R.byeDaysOff) return "a bye gives " + std::to_string(R.byeDaysOff) + "+ days off in a row, including the weekend";
    } else if (std::count(dayOff.begin(), dayOff.end(), true) < 1) return "every week has a day off";
    const TeamFile& tf = w.teams.at(team);
    const bool early = week <= R.earlyWeeks;
    if (pads > R.fullPadsPerWeek) {
        if (pads > 2 || !early || tf.doubleWeeksUsed >= R.doubleFullPadsWeeks) return "this would be your second double-pads week";
    }
    if (tf.fullPadsUsed + pads > R.seasonFullPads) return "this would pass the season's " + std::to_string(R.seasonFullPads) + " padded practices";
    if (early && tf.fullPadsEarly + pads > R.earlyWeeksFullPads) return "weeks 1-" + std::to_string(R.earlyWeeks) + " allow only " + std::to_string(R.earlyWeeksFullPads) + " padded practices";
    return "";
}

PracticeWeek plan_practice_week(const World& w, const std::string& team, int week)
{
    const Game* g = game_of(w, team, week);
    if (!g) return practice_preset(w, "bye");
    const Json& A = P(w).at("ai");
    const auto& R = w.rules.practice;
    const TeamFile& tf = w.teams.at(team);
    double fat = 0;
    int n = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) { fat += w.files.at(p->id).fatigue; ++n; }
    PracticeWeek plan;
    // padded practices spread evenly over the weeks left (never spending the late ones early)
    const bool early = week <= R.earlyWeeks;
    const int last = early ? R.earlyWeeks : static_cast<int>(w.year.weekGames.size());
    const int left = early ? std::min(R.earlyWeeksFullPads - tf.fullPadsEarly, R.seasonFullPads - tf.fullPadsUsed) : R.seasonFullPads - tf.fullPadsUsed;
    const int weeksLeft = std::max(1, game_weeks(w, team, week, last));
    const bool padDue = left > 0 && tf.padCredit + static_cast<double>(left) / weeksLeft >= 1.0 - 1e-9;
    // out of contention: the development rep plan
    int won = 0, played = 0;
    for (const auto& res : w.season.results)
        if (res.home == team || res.away == team) {
            ++played;
            won += (res.home == team ? res.homeScore > res.awayScore : res.awayScore > res.homeScore);
        }
    const bool outOf = week >= A.value("outOfContentionWeek", 12) && played > 0 && static_cast<double>(won) / played < A.value("outOfContentionShare", 0.3);
    if (n && fat / n > A.value("tiredTeam", 0.42)) plan = practice_preset(w, "recovery");
    else if (outOf) {
        plan = practice_preset(w, "development");
        if (!padDue)
            for (auto& d : plan.days)
                for (auto& b : d.blocks)
                    if (b.level == "full_pads") b.level = "shells";
    } else plan = practice_preset(w, padDue ? "standard" : "no_pads");
    // #132 Q2: a Thursday game straight after last week's game - the short-week preset (placeholder numbers)
    if (short_week(w.L, w.season.schedule, *g, team) && P(w).at("presets").contains("short_week")) plan = practice_preset(w, "short_week");
    // travel: an away Saturday (both teams travel to a neutral-site game; #132 fix: a home game never travels)
    const bool travels = on_road(*g, team);
    if (travels) { plan.days[5].blocks[1] = {"travel", "", "normal"}; plan.days[5].blocks[2] = {"travel", "", "normal"}; }
    if (!check_practice_plan(w, team, plan, week).empty()) {
        plan = practice_preset(w, "no_pads");
        if (travels) { plan.days[5].blocks[1] = {"travel", "", "normal"}; plan.days[5].blocks[2] = {"travel", "", "normal"}; }
    }
    return plan;
}

std::string practice_limits_line(const World& w, const std::string& team)
{
    const auto& R = w.rules.practice;
    const TeamFile& tf = w.teams.at(team);
    std::string s = "Padded " + std::to_string(tf.fullPadsUsed) + " / " + std::to_string(R.seasonFullPads) + " · weeks 1-" + std::to_string(R.earlyWeeks) + ": " +
                    std::to_string(tf.fullPadsEarly) + " / " + std::to_string(R.earlyWeeksFullPads) + " · double weeks left " +
                    std::to_string(std::max(0, R.doubleFullPadsWeeks - tf.doubleWeeksUsed));
    if (!tf.practiceLog.empty())
        s += " · longest day " + std::to_string(tf.practiceLog.back().maxFieldMinutes / 60) + " h " + std::to_string(tf.practiceLog.back().maxFieldMinutes % 60) + " / " +
             std::to_string(R.fieldMinutesPerDay / 60) + " h";
    return s + " · " + std::to_string(R.fullPadsPerDay) + " padded a day · day off Tuesday";
}

// ------------------------------------------------------------------ running it

void practice_week(World& w, const std::string& team, int week)
{
    PracticeWeek plan = plan_practice_week(w, team, week);
    const Game* g = game_of(w, team, week);
    const bool bye = !g;
    TeamFile& tf = w.teams.at(team);
    const auto& R = w.rules.practice;
    // the AI's padded-practice spread
    {
        const bool early = week <= R.earlyWeeks;
        const int last = early ? R.earlyWeeks : static_cast<int>(w.year.weekGames.size());
        const int left = early ? std::min(R.earlyWeeksFullPads - tf.fullPadsEarly, R.seasonFullPads - tf.fullPadsUsed) : R.seasonFullPads - tf.fullPadsUsed;
        if (!bye) {
            const int weeksLeft = std::max(1, game_weeks(w, team, week, last));
            int pads = 0;
            for (const auto& d : plan.days)
                for (const auto& b : d.blocks) pads += P(w).at("levels").contains(b.level) && P(w).at("levels").at(b.level).value("padded", false);
            tf.padCredit = std::min(1.0, tf.padCredit + (left > 0 ? static_cast<double>(left) / weeksLeft : 0.0) - pads);
        }
    }
    TeamCtx c = team_ctx(w, team, plan.repPlan);
    Rng r = w.rng("practice/" + team);
    // Sunday night after the last game; the week's counters; the injured gather rust
    nightly(w, team, false);
    for (auto& p : w.st.players)
        if (p.teamId == team) {
            PlayerFile& f = w.file(p.id);
            f.contactThisWeek = false;
            f.lastParticipation = {};
            if (w.injured(p)) f.rust = std::min(1.0, f.rust + P(w).at("rust").value("perWeekInjured", 0.3));
        }
    // participation days per player this week (grade)
    std::map<std::string, std::array<int, 2>> days;
    WeekCtx wk;
    std::array<std::string, 7> words;
    for (std::size_t d = 0; d < plan.days.size(); ++d) {
        const int fullBefore = wk.full, limBefore = wk.limited;
        std::map<std::string, std::pair<int, int>> before;
        for (Player* p : c.people) before[p->id] = {w.files.at(p->id).partFull, w.files.at(p->id).partLimited};
        run_day(w, c, plan.days[d], wk, r, g, &words, static_cast<int>(d));
        for (Player* p : c.people) {
            auto& x = days[p->id];
            x[0] += w.files.at(p->id).partFull - before[p->id].first;
            x[1] += w.files.at(p->id).partLimited - before[p->id].second;
        }
        (void)fullBefore;
        (void)limBefore;
    }
    finish_retraining(w, c.people);
    // weekly wear clearing (#32 section 3); a bye clears more; idle bye teams gather rust
    const Json& WR = H(w).at("wear");
    const double staff = recovery_staff(w, team), med = medical_centre_mult(w, team);
    for (auto& p : w.st.players) {
        if (p.teamId != team) continue;
        PlayerFile& f = w.file(p.id);
        const double rec = hidden(w, p, "recovery"); // #184 57
        f.wear = std::max(0.0, f.wear - WR.value("weeklyClear", 0.01428) * (0.7 + 0.6 * (rec - 1.0) / 19.0) * (0.85 + 0.3 * staff / 20.0) * med - (bye ? WR.value("bye", 0.05) : 0.0));
        if (bye && !w.injured(p) && !f.contactThisWeek) f.rust = std::min(1.0, f.rust + P(w).at("rust").value("perWeekIdle", 0.22));
    }
    // weekly practice grades
    for (Player* p : c.people) {
        PlayerFile& f = w.file(p->id);
        const auto& x = days[p->id];
        double grade = weekly_grade(w, team, *p, x[0], x[1]);
        if (grade >= 0 && f.breakthroughUntil >= w.today) grade = std::min(100.0, grade + 10); // #6 a film-room breakthrough
        if (grade >= 0 && f.sulkUntil >= w.today) grade = std::max(0.0, grade - 8);           // #6 a sulk at practice
        f.lastGrade = grade < 0 ? -1 : std::round(grade * 10) / 10.0;
        if (grade >= 0) { f.gradeFactorSum += practice_grade_factor(w, grade); ++f.gradeWeeks; }
    }
    // the padded-practice counters
    if (wk.fullPads > 0) {
        tf.fullPadsUsed += wk.fullPads;
        if (week <= R.earlyWeeks) tf.fullPadsEarly += wk.fullPads;
        if (wk.fullPads > R.fullPadsPerWeek) tf.doubleWeeksUsed++;
    }
    // #94: the doctor's Injuries section gets the week's participation
    if (!tf.injuryReports.empty() && tf.injuryReports.back().week == week && tf.injuryReports.back().season == w.year.season)
        for (auto& l : tf.injuryReports.back().lines)
            if (w.files.count(l.playerId)) l.practice = w.files.at(l.playerId).lastParticipation;
    PracticeWeekLog log = new_log(w, week, plan);
    close_log(w, team, log, wk);
    tf.practiceLog.push_back(log);
    reports_week(w, team, week, "week");             // #28: the Friday stop
    if (bye) evaluations_for_team(w, team, "bye");   // #28: a full evaluation at the bye
}

// ------------------------------------------------------------------ joint practices (#19)

namespace {

int tier_index(const std::string& id)
{
    static const char* order[] = {"local", "regional", "national", "cross_country", "intercontinental"};
    for (int i = 0; i < 5; ++i)
        if (id == order[i]) return i;
    return 4;
}

std::string pair_tier(const World& w, const std::string& a, const std::string& b)
{
    const City& x = w.L.city_of(a);
    const City& y = w.L.city_of(b);
    return w.L.tier_for(haversine_km(x.lat, x.lon, y.lat, y.lon)).id;
}

// Coach relationships (09 5h) aren't built: a stable draw per pair of head coaches stands in.
std::string coach_relation(const World& w, const std::string& a, const std::string& b)
{
    const Staff* ha = staff_of(w, a, "Head coach");
    const Staff* hb = staff_of(w, b, "Head coach");
    if (!ha || !hb) return "neutral";
    const std::string key = ha->id < hb->id ? ha->id + "/" + hb->id : hb->id + "/" + ha->id;
    Rng r(w.seed ^ Rng::hash("coach-relation/" + key), 47);
    const double u = r.unit();
    const Json& R = P(w).at("joint").at("relationship");
    return u < R.value("hostile", 0.08) ? "hostile" : u < R.value("hostile", 0.08) + R.value("liked", 0.2) ? "liked" : "neutral";
}

int hosted(const TeamFile& tf)
{
    int n = 0;
    for (const auto& b : tf.joint) n += b.host;
    return n;
}

bool slot_free(const TeamFile& tf, const std::vector<int>& days)
{
    for (const auto& b : tf.joint)
        for (int d : b.days)
            if (std::find(days.begin(), days.end(), d) != days.end()) return false;
    return true;
}

JointBooking* booking_on(TeamFile& tf, int day)
{
    for (auto& b : tf.joint)
        if (std::find(b.days.begin(), b.days.end(), day) != b.days.end()) return &b;
    return nullptr;
}

double dirt20(const World& w, const Player& p) { return hidden(w, p, "dirtiness"); } // hidden traits are 1-20 (#27)

std::vector<Player*> starters_of(World& w, const std::string& team)
{
    std::vector<Player*> out;
    for (Player* p : w.on_team(team, Status::Roster))
        if (practice_group(w, team, p->id) == 0) out.push_back(p);
    return out;
}

// A joint day's scuffle roll, scouting credit and news (once per pair, by the host).
void joint_day_outcome(World& w, const std::string& host, JointBooking& hb, int day)
{
    const Json& J = P(w).at("joint");
    const std::string guest = hb.partner;
    Rng r = w.rng("joint/" + host + "/" + guest + "/" + std::to_string(day));
    // scuffles: dirtiness of both sides' starters, division rivals, both head coaches' Influence
    double dsum = 0;
    int dn = 0;
    for (const std::string* t : {&host, &guest})
        for (Player* p : starters_of(w, *t)) { dsum += dirt20(w, *p); ++dn; }
    const Json& S = J.at("scuffle");
    double chance = S.value("base", 0.1) + S.value("dirtiness", 0.02) * ((dn ? dsum / dn : 10.5) - 10.5) / 2.0 + (w.L.same_division(host, guest) ? S.value("division", 0.03) : 0.0);
    const double infl = (rating(w, staff_of(w, host, "Head coach"), "influence") + rating(w, staff_of(w, guest, "Head coach"), "influence")) / 2.0;
    chance *= S.at("influence")[0].get<double>() - S.at("influence")[1].get<double>() * infl / 20.0;
    JointBooking* gb = nullptr;
    for (auto& b : w.teams.at(guest).joint)
        if (b.partner == host) gb = &b;
    if (r.chance(std::clamp(chance, 0.0, 0.9))) {
        const bool brawl = r.chance(J.value("brawlShare", 0.2));
        ++hb.scuffles;
        if (gb) ++gb->scuffles;
        if (brawl) { ++hb.brawls; if (gb) ++gb->brawls; hb.brawlDays.push_back(day); if (gb) gb->brawlDays.push_back(day); }
        // one or two named players, the dirtier more likely
        const int named = r.chance(0.5) ? 2 : 1;
        for (int k = 0; k < named; ++k) {
            const std::string& side = k == 0 ? host : guest;
            std::vector<Player*> pool = starters_of(w, side);
            if (pool.empty()) continue;
            std::vector<double> wts;
            for (Player* p : pool) wts.push_back(dirt20(w, *p));
            Player* p = pool[static_cast<std::size_t>(r.weighted(wts))];
            const std::string other = side == host ? guest : host;
            w.log_tx(side, brawl ? "brawl" : "scuffle", p->id, std::string(brawl ? "a brawl" : "a scuffle") + " in the joint practice with " + other);
            if (r.chance(J.value("scuffleInjury", 0.15))) {
                const auto& types = J.at("scuffleInjuryTypes");
                inflict_injury(w, side, p->id, "joint_injury", r, types[static_cast<std::size_t>(r.range(0, static_cast<int>(types.size()) - 1))].get<std::string>());
                ++(side == host ? hb.injuries : (gb ? gb->injuries : hb.injuries));
            }
            if (brawl) w.news.push_back({w.today, side, "brawl", p->id, "Brawl at " + w.L.team(host).name + "'s joint practice with " + w.L.team(guest).name});
        }
    }
    // scouting credit both ways: the partner's players who practised, x the reader's judging
    const Json& SC = J.at("scouting");
    const double perDay = 1.0 / std::max(1, w.rules.practice.jointDaysPerPartner);
    for (int k = 0; k < 2; ++k) {
        const std::string& me = k == 0 ? host : guest;
        const std::string& them = k == 0 ? guest : host;
        TeamFile& mine = w.teams.at(me);
        JointBooking* mb = k == 0 ? &hb : gb;
        for (Player* p : w.on_team(them, Status::Roster)) {
            if (w.injured(*p)) continue;
            const double A = report_reader(w, me, p->group).judging();
            const double add = (practice_group(w, them, p->id) == 0 ? SC.value("starter", 4.0) : SC.value("depth", 6.0)) * perDay * (0.5 + A / 20.0);
            double& v = mine.jointScouted[p->id];
            if (v == 0 && mb) ++mb->scouted;
            v += add;
            knowledge_gain(w, me, *p, {add * P(w).at("joint").value("knowledgeShare", 1.0), 0, 0}); // FS6: joint practice film
            Known& kn = known(w, me, p->id); // the new-year reset fades for this team only (Rob 2026-12-07)
            if (kn.jointSeason != w.year.season) { kn.jointSeason = w.year.season; kn.jointSeen = 0; }
            kn.jointSeen += J.value("revealPerDay", 0.5);
        }
    }
}

} // namespace

std::string head_coach_relation(const World& w, const std::string& a, const std::string& b) { return coach_relation(w, a, b); }

std::string book_joint_practice(World& w, const std::string& team, const std::string& partner, bool host, bool chosen)
{
    const auto& R = w.rules.practice;
    if (team == partner || !w.teams.count(partner)) return "pick another team";
    TeamFile& a = w.teams.at(team);
    TeamFile& b = w.teams.at(partner);
    if (static_cast<int>(a.joint.size()) >= R.jointPartnersMax) return "your camp already has " + std::to_string(R.jointPartnersMax) + " joint practices";
    if (static_cast<int>(b.joint.size()) >= R.jointPartnersMax) return w.L.team(partner).name + " already have their joint practices";
    for (const auto& x : a.joint)
        if (x.partner == partner) return "already booked with " + w.L.team(partner).name;
    if (host && hosted(a) >= R.jointHostMax) return "you already host one";
    if (!host && hosted(b) >= R.jointHostMax) return w.L.team(partner).name + " already host one";
    if (tier_index(pair_tier(w, team, partner)) > tier_index(R.jointMaxTravelTier)) return w.L.team(partner).name + " is too far (beyond the " + R.jointMaxTravelTier + " travel tier)";
    if (!chosen && coach_relation(w, team, partner) == "hostile") return w.L.team(partner).name + "'s head coach won't work with yours";
    // the first slot both camps have free
    const int need = R.jointDaysPerPartner;
    for (const auto& s : P(w).at("joint").at("slots")) {
        std::vector<int> days;
        for (const auto& d : s)
            if (static_cast<int>(days.size()) < need) days.push_back(d.get<int>());
        if (static_cast<int>(days.size()) < need || days.front() < R.campAcclimationDays) continue;
        if (!slot_free(a, days) || !slot_free(b, days)) continue;
        JointBooking x;
        x.partner = partner;
        x.host = host;
        x.days = days;
        a.joint.push_back(x);
        x.partner = team;
        x.host = !host;
        b.joint.push_back(x);
        w.log_tx(team, "joint_practice", "", std::string(host ? "hosts " : "visits ") + w.L.team(partner).name + " for " + std::to_string(need) + " days of joint practice (camp days " + std::to_string(days.front() + 1) + "-" + std::to_string(days.back() + 1) + ")");
        return "";
    }
    return "no free dates left in both camps";
}

void joint_practices_book(World& w)
{
    const Json& J = P(w).at("joint");
    // (last year's bookings are cleared at the new league year: the Preseason plan books first, Rob 2026-12-07)
    // teams ask in a seeded order; every team (the user's when delegated) books by the head coach's rules
    std::vector<std::string> order;
    for (const auto& t : w.L.teams) order.push_back(t.id);
    Rng ro = w.rng("joint-order");
    for (std::size_t i = order.size(); i > 1; --i) std::swap(order[i - 1], order[static_cast<std::size_t>(ro.range(0, static_cast<int>(i) - 1))]);
    for (const auto& team : order) {
        TeamFile& tf = w.teams.at(team);
        if (!tf.jointDelegated) continue;
        Rng r = w.rng("joint-book/" + team);
        const double gp = rating(w, staff_of(w, team, "Head coach"), "game_preparation");
        double want = J.at("want")[0].get<double>() + J.at("want")[1].get<double>() * gp / 20.0;
        int wanted = r.chance(std::clamp(want, 0.0, 1.0)) ? (r.chance(J.value("second", 0.35)) ? 2 : 1) : 0;
        wanted = std::min(wanted, w.rules.practice.jointPartnersMax);
        if (static_cast<int>(tf.joint.size()) >= wanted) continue;
        // candidates: within the tier, not the week-1 opponent, liked coaches and non-rivals first
        const Game* g1 = game_of(w, team, 1);
        std::vector<std::pair<double, std::string>> cands;
        for (const auto& o : w.L.teams) {
            if (o.id == team || (g1 && (g1->home == o.id || g1->away == o.id))) continue;
            if (!w.teams.at(o.id).jointDelegated) continue; // a club that made its own Preseason plan books its own (Rob 2026-12-07)
            if (tier_index(pair_tier(w, team, o.id)) > tier_index(w.rules.practice.jointMaxTravelTier)) continue;
            const std::string rel = coach_relation(w, team, o.id);
            if (rel == "hostile") continue;
            double score = r.unit() + (rel == "liked" ? 0.5 : 0.0) - (w.L.same_division(team, o.id) ? 0.3 : 0.0);
            cands.push_back({-score, o.id});
        }
        std::sort(cands.begin(), cands.end());
        for (const auto& [s, other] : cands) {
            if (static_cast<int>(tf.joint.size()) >= wanted) break;
            // they accept: room, the coaches' relationship, rivals less often
            double acc = J.value("accept", 0.75) + (coach_relation(w, team, other) == "liked" ? J.value("liked", 0.15) : 0.0) - (w.L.same_division(team, other) ? J.value("rival", 0.25) : 0.0);
            const Game* og1 = game_of(w, other, 1);
            if (og1 && (og1->home == team || og1->away == team)) continue;
            if (!r.chance(std::clamp(acc, 0.0, 1.0))) continue;
            // the asker hosts when it can, else it visits
            const bool host = hosted(tf) < w.rules.practice.jointHostMax;
            if (!book_joint_practice(w, team, other, host).empty() && host) book_joint_practice(w, team, other, false);
        }
    }
}

namespace {

// #28: a camp week's practice grades (the truth) and the reader's report on them.
void camp_week_reports(World& w, const std::string& team)
{
    std::vector<Player*> people = w.on_team(team, Status::Roster);
    for (Player* p : w.on_team(team, Status::PracticeSquad)) people.push_back(p);
    for (Player* p : people) {
        PlayerFile& f = w.file(p->id);
        const double g = f.exposureThisWeek > 0 ? weekly_grade(w, team, *p, f.exposureThisWeek >= 1 ? 1 : 0, f.exposureThisWeek < 1 ? 1 : 0) : -1;
        f.lastGrade = g < 0 ? -1 : std::round(g * 10) / 10.0;
    }
    reports_week(w, team, 0, "camp");
}

} // namespace

void practice_daily(World& w)
{
    const int camp = w.year.day_of("camp"), cut = w.year.day_of("cutdown");
    if (w.today < camp || w.today >= cut) return;
    const int d = w.today - camp;
    // #19: each joint pair's day (scuffles, scouting) is settled once, by the host, before the sessions
    for (const auto& t : w.L.teams)
        for (auto& b : w.teams.at(t.id).joint)
            if (b.host && std::find(b.days.begin(), b.days.end(), d) != b.days.end()) joint_day_outcome(w, t.id, b, d);
    for (const auto& t : w.L.teams) {
        TeamFile& tf = w.teams.at(t.id);
        const Json& C = P(w).at("camp");
        const std::string preset = C.at("programmes").value(tf.campProgramme, C.at("programmes").value(C.value("default", std::string("balanced")), std::string("camp_balanced")));
        const PracticeWeek plan = practice_preset(w, preset);
        PracticeDay day = plan.days[static_cast<std::size_t>(d % 7)];
        // acclimation days: helmets in place of pads
        if (d < w.rules.practice.campAcclimationDays)
            for (auto& b : day.blocks)
                if (b.level == "full_pads") { b.level = "helmets"; if (b.focus == "scrimmage" || b.focus == "one_on_ones" || b.focus == "inside_run") b.focus = "standard"; }
        // padded blocks a day (rules: camp's limit, never above the season's per-day limit)
        int padded = 0;
        const int campMax = std::min(w.rules.practice.campPaddedPerDay, w.rules.practice.fullPadsPerDay);
        for (auto& b : day.blocks)
            if (b.level == "full_pads" && ++padded > campMax) b.level = "shells";
        // #19: a joint day: the padded block becomes the joint session (block 1 when the day had none); a brawl
        // ends the day there; the visitor travels on the first day
        if (JointBooking* jb = booking_on(tf, d)) {
            int at = -1;
            for (int b = 0; b < 2 && at < 0; ++b)
                if (day.blocks[static_cast<std::size_t>(b)].level == "full_pads") at = b;
            if (at < 0) at = 0;
            day.blocks[static_cast<std::size_t>(at)] = {"full_pads", "joint", "normal"};
            for (int b = 0; b < 2; ++b)
                if (b != at && day.blocks[static_cast<std::size_t>(b)].level == "full_pads") day.blocks[static_cast<std::size_t>(b)].level = "shells";
            if (std::find(jb->brawlDays.begin(), jb->brawlDays.end(), d) != jb->brawlDays.end())
                for (int b = at + 1; b < 3; ++b) day.blocks[static_cast<std::size_t>(b)] = {"off", "", "normal"};
            if (!jb->host && d == jb->days.front()) {
                const Json& T = H(w).at("travel");
                const double load = T.at("tierLoad").value(pair_tier(w, t.id, jb->partner), 0.0);
                for (Player* p : w.on_team(t.id, Status::Roster)) {
                    PlayerFile& f = w.file(p->id);
                    f.fatigue = std::min(1.0, f.fatigue + load * (1.2 - 0.4 * hidden(w, *p, "adaptability") / 20.0));
                }
            }
        }
        TeamCtx c = team_ctx(w, t.id, plan.repPlan);
        Rng r = w.rng("camp/" + t.id);
        WeekCtx wk;
        wk.injuryMult = P(w).value("campInjuryMult", 0.45);
        run_day(w, c, day, wk, r, nullptr, nullptr, d % 7);
        finish_retraining(w, c.people);
        // the camp's running log (week 0)
        if (tf.practiceLog.empty() || tf.practiceLog.front().week != 0 || tf.practiceLog.front().season != w.year.season) {
            PracticeWeek camp;
            camp.preset = preset;
            camp.repPlan = plan.repPlan;
            tf.practiceLog.insert(tf.practiceLog.begin(), new_log(w, 0, camp));
        }
        PracticeWeekLog& log = tf.practiceLog.front();
        if (log.days.size() < 7) log.days.push_back(day);
        log.install += wk.install;
        log.injuries += wk.injuries;
        log.fullPads += wk.fullPads;
        log.maxFieldMinutes = std::max(log.maxFieldMinutes, wk.maxMinutes);
        log.full += wk.full;
        log.limited += wk.limited;
        log.dnp += wk.dnp;
        log.rested += wk.rested;
        log.extraDays += wk.extraDays;
        log.extraStayed += wk.extraStayed;
        // #28: each camp week's read (grades, notes, bands)
        if (d % 7 == 6) camp_week_reports(w, t.id);
    }
}

void training_camp_start(World& w)
{
    const Json& O = H(w).at("outOfShape");
    const int lastCamp = w.year.day_of("camp") - 365;
    for (const auto& t : w.L.teams) {
        Rng r = w.rng("out-of-shape/" + t.id);
        int n = 0;
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            PlayerFile& f = w.file(p->id);
            f.outOfShape.clear();
            const double we = trait(w, *p, "work_ethic"), pr = trait(w, *p, "professionalism");
            double c = O.value("base", 0.004) + O.value("span", 0.2) * std::pow(std::max(0.0, 1.0 - (we + pr) / 40.0), O.value("power", 3.0));
            const Json& N = O.at("nudges");
            bool bigDeal = false;
            if (auto ct = w.contracts.find(p->id); ct != w.contracts.end())
                bigDeal = ct->second.signedDay > lastCamp && ct->second.apy() >= static_cast<Money>(O.value("bigContract", 10000000.0));
            if (bigDeal) c += N.value("contract", 0.015) + O.value("egoAfterContract", 0.02) * (trait(w, *p, "ego") + trait(w, *p, "financial_ambition")) / 40.0;
            if (f.offseasonAdherence > 0 && f.offseasonAdherence < O.value("skippedBelow", 0.5)) c += N.value("skipped", 0.03);
            if (p->age >= 30) c += N.value("age30", 0.01);
            if (f.holdoutUntil > w.today) c += N.value("holdout", 0.03);
            if (!r.chance(std::clamp(c, 0.0, 0.6))) continue;
            const std::string lvl = r.chance(O.value("severe", 0.3)) ? "out" : "little";
            const Json& L = O.at("levels").at(lvl);
            f.outOfShape = lvl;
            f.fatigue = std::max(f.fatigue, L.value("fatigue", 0.25));
            f.wear = std::max(f.wear, L.value("wear", 0.15));
            ++n;
            w.log_tx(t.id, "out_of_shape", p->id, lvl == "out" ? "reported to camp out of shape" : "reported to camp a little out of shape");
        }
        w.teams.at(t.id).outOfShapeCamp = n;
    }
}

void training_camp_end(World& w)
{
    // camp ran day by day (practice_daily); the summary closes here
    for (const auto& t : w.L.teams) {
        camp_week_reports(w, t.id);                 // #28: the last camp days
        evaluations_for_team(w, t.id, "camp");     // #28: the end-of-camp evaluation
        TeamFile& tf = w.teams.at(t.id);
        if (tf.practiceLog.empty() || tf.practiceLog.front().week != 0) continue;
        PracticeWeekLog& log = tf.practiceLog.front();
        WeekCtx wk;
        wk.install = log.install;
        wk.injuries = log.injuries;
        wk.fullPads = log.fullPads;
        wk.maxMinutes = log.maxFieldMinutes;
        wk.full = log.full;
        wk.limited = log.limited;
        wk.dnp = log.dnp;
        wk.rested = log.rested;
        wk.extraDays = log.extraDays;
        wk.extraStayed = log.extraStayed;
        close_log(w, t.id, log, wk);
    }
}

void rust_after_game(World& w, const std::string& team, const std::map<std::string, double>& snapShares)
{
    const Json& Ru = P(w).at("rust");
    const Json& FA = H(w).at("fatigue");
    for (Player* p : w.on_team(team, Status::Roster)) {
        PlayerFile& f = w.file(p->id);
        auto it = snapShares.find(p->id);
        const double share = it == snapShares.end() ? 0.0 : it->second;
        f.lastGameShare = share; // #28 exposure
        if (share > 0) {
            f.rust = std::max(0.0, f.rust - Ru.value("gameClear", 0.7) * share);
            f.fatigue = std::min(1.0, f.fatigue + FA.value("gameLoad", 0.3) * share * FA.at("groupLoad").value(p->group, 1.0));
        } else if (!w.injured(*p) && !f.contactThisWeek)
            f.rust = std::min(1.0, f.rust + Ru.value("perWeekIdle", 0.22));
    }
}

// ------------------------------------------------------------------ what it gives

double install_edge(const World& w, const std::string& team)
{
    const auto& log = w.teams.at(team).practiceLog;
    if (log.empty() || log.back().week == 0) return 0;
    const Json& I = P(w).at("install");
    const double e = I.value("edgePerPoint", 1.0) * (log.back().install / I.value("reference", 4.9) - 1.0);
    return std::clamp(e, -I.value("maxEdge", 0.6), I.value("maxEdge", 0.6));
}

double rust_penalty(const World& w, const std::string& team)
{
    const Json& Ru = P(w).at("rust");
    const auto& chart = w.teams.at(team).depth.chart;
    double sum = 0;
    int n = 0;
    for (const char* pk : {"base_off", "base_def"})
        if (auto it = chart.find(pk); it != chart.end())
            for (const auto& [slot, ids] : it->second)
                if (!ids.empty()) { sum += w.files.count(ids.front()) ? w.files.at(ids.front()).rust : 0.0; ++n; }
    // about 55 % of a role's weight is technical and 25 % mental
    return n ? sum / n * (0.55 * Ru.value("techDip", 4.0) + 0.25 * Ru.value("mentalDip", 3.0)) : 0.0;
}

double rusted_rating(const World& w, const Player& p, int i)
{
    const double base = p.ratings[static_cast<std::size_t>(i)];
    auto f = w.files.find(p.id);
    if (f == w.files.end() || f->second.rust <= 0) return base;
    const Area a = w.pd.ratings[static_cast<std::size_t>(i)].area;
    const Json& Ru = P(w).at("rust");
    if (a == Area::Technical) return base - Ru.value("techDip", 4.0) * f->second.rust;
    if (a == Area::Mental) return base - Ru.value("mentalDip", 3.0) * f->second.rust;
    return base;
}

double practice_grade_factor(const World& w, double grade)
{
    const Json& pts = P(w).at("grade").at("factor");
    if (grade <= pts[0][0].get<double>()) return pts[0][1].get<double>();
    for (std::size_t k = 1; k < pts.size(); ++k) {
        const double x0 = pts[k - 1][0].get<double>(), x1 = pts[k][0].get<double>();
        if (grade <= x1) {
            const double y0 = pts[k - 1][1].get<double>(), y1 = pts[k][1].get<double>();
            return y0 + (y1 - y0) * (grade - x0) / (x1 - x0);
        }
    }
    return pts.back()[1].get<double>();
}

PracticeGrowth practice_growth(const World& w, const Player& p)
{
    PracticeGrowth g;
    auto it = w.files.find(p.id);
    if (it == w.files.end()) return g;
    const PlayerFile& f = it->second;
    const Json& D = P(w).at("development");
    // season wear: physical growth x1.0 to Some wear, down to x0.6 when beaten up
    {
        const Json& pts = H(w).at("wear").at("physicalGrowth");
        const double x = f.seasonPeakWear;
        g.physicalWear = 1.0;
        if (x > pts[0][0].get<double>())
            for (std::size_t k = 1; k < pts.size(); ++k) {
                const double x0 = pts[k - 1][0].get<double>(), x1 = pts[k][0].get<double>();
                if (x <= x1 || k + 1 == pts.size()) {
                    const double y0 = pts[k - 1][1].get<double>(), y1 = pts[k][1].get<double>();
                    g.physicalWear = y0 + (y1 - y0) * std::clamp((x - x0) / (x1 - x0), 0.0, 1.0);
                    break;
                }
            }
    }
    if (f.practiceRatingUnits.size() != w.pd.ratings.size()) return g; // no practice this season: development's defaults
    g.meanGradeFactor = f.gradeWeeks > 0 ? f.gradeFactorSum / f.gradeWeeks : 1.0;
    const auto used = role_used(w, p);
    const RatingInfo ri = rating_info(w);
    std::array<double, 3> sum{0, 0, 0};
    std::array<int, 3> n{0, 0, 0};
    std::vector<double> units = f.practiceRatingUnits;
    // individual training: a share of his practice growth moves to his focus (no extra growth from the shift)
    if (!f.trainFocus.empty()) {
        const double shift = P(w).at("extraWork").value("shift", 0.2);
        double total = 0, focusN = 0;
        for (std::size_t i = 0; i < units.size(); ++i)
            if (used[i] && !ri.never[i]) { total += units[i]; focusN += w.pd.ratings[i].group == f.trainFocus; }
        if (focusN > 0 && total > 0)
            for (std::size_t i = 0; i < units.size(); ++i) {
                if (!used[i] || ri.never[i]) continue;
                units[i] *= 1.0 - shift;
                if (w.pd.ratings[i].group == f.trainFocus) units[i] += shift * total / focusN;
            }
    }
    for (std::size_t i = 0; i < units.size(); ++i)
        if (used[i] && !ri.never[i]) { sum[static_cast<std::size_t>(ri.area[i])] += units[i]; n[static_cast<std::size_t>(ri.area[i])]++; }
    static const char* keys[] = {"physical", "technical", "mental"};
    for (std::size_t a = 0; a < 3; ++a) {
        if (n[a] == 0) continue;
        const double perRating = sum[a] / n[a];
        g.area[a] = std::clamp(perRating / D.at("reference").value(keys[a], 30.0), D.value("min", 0.5), D.value("max", 1.4)) * g.meanGradeFactor;
    }
    // per-rating emphasis: each rating's units against its area's mean, blended toward even
    const double blend = D.value("emphasisBlend", 0.5);
    const double lo = D.at("emphasisRange")[0].get<double>(), hi = D.at("emphasisRange")[1].get<double>();
    g.emphasis.assign(units.size(), 1.0);
    for (std::size_t i = 0; i < units.size(); ++i) {
        const auto a = static_cast<std::size_t>(ri.area[i]);
        const double mean = n[a] ? sum[a] / n[a] : 0.0;
        if (mean <= 0 || ri.never[i]) continue;
        g.emphasis[i] = std::clamp(1.0 - blend + blend * units[i] / mean, lo, hi);
    }
    return g;
}

double practice_quality(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    if (!p) return 1.0;
    const PracticeGrowth g = practice_growth(w, *p);
    return (g.area[0] + g.area[1] + g.area[2]) / 3.0;
}

std::string fatigue_word(const World& w, double f) { return word_of(P(w).at("fatigueStates"), f); }
std::string wear_word(const World& w, double x) { return word_of(H(w).at("wear").at("words"), x); }
std::string rust_word(const World& w, double x) { return word_of(P(w).at("rust").at("words"), x); }

int practice_group(const World& w, const std::string& team, const std::string& id)
{
    const TeamFile& tf = w.teams.at(team);
    if (auto it = tf.practiceGroup.find(id); it != tf.practiceGroup.end()) return it->second == "first" ? 0 : it->second == "second" ? 1 : 2;
    const Player* p = w.player(id);
    if (!p || p->status == Status::PracticeSquad) return 2;
    int best = 2;
    for (const auto& [pk, slots] : tf.depth.chart)
        for (const auto& [slot, ids] : slots)
            for (std::size_t k = 0; k < ids.size() && k < 2; ++k)
                if (ids[k] == id) best = std::min(best, static_cast<int>(k));
    return best;
}

// ------------------------------------------------------------------ individual training

double individual_quality(const World& w, const std::string& team, const Player& p)
{
    const Json& ind = P(w).at("individual");
    const bool off = offence_group(p.group);
    const Staff* pc = staff_of(w, team, "Position coach", off ? 0 : 1);
    const double coach = pc ? group_teaching_factor(w, pc, p.group) * (rating(w, pc, "co_technical") + rating(w, pc, "co_mental") + rating(w, pc, "co_physical")) / 3.0 : 10.0; // #13: his group slider
    const Staff* co = staff_of(w, team, p.group == "ST" ? "Special teams coordinator" : off ? "Offensive coordinator" : "Defensive coordinator");
    const double side = rating(w, co, p.group == "ST" ? "special_teams" : off ? "offence" : "defence");
    double q = ind.value("positionCoach", 0.6) * coach / 20.0 + ind.value("coordinator", 0.4) * side / 20.0;
    // an overloaded position coach teaches his whole group less
    if (w.teams.count(team)) {
        const auto load = coach_load(w, team);
        const int mine = load[off ? 0 : 1];
        const double cap = ind.value("coachCapacity", 14.0);
        if (mine > cap) q *= cap / mine;
    }
    return std::clamp(q, 0.0, 1.0);
}

double extra_work_benefit(const World& w, const Player& p)
{
    const Json& E = P(w).at("extraWork");
    const double pers = (trait(w, p, "work_ethic") + trait(w, p, "professionalism") + trait(w, p, "competitiveness")) / 3.0;
    double b = E.at("benefit")[0].get<double>() + (E.at("benefit")[1].get<double>() - E.at("benefit")[0].get<double>()) * std::clamp((pers - 1.0) / 19.0, 0.0, 1.0);
    if (mood_score(w, p.id) < E.value("unhappyBelow", -10.0)) b *= E.value("unhappy", 0.8);
    return b;
}

void ai_individual_training(World& w)
{
    const Json& ind = P(w).at("individual");
    for (const auto& t : w.L.teams) {
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            PlayerFile& f = w.file(p->id);
            f.trainFocus.clear();
            f.retrainRole.clear();
            f.retrainProgress = 0;
            // retraining: another role of his group he'd grade better at with full proficiency
            std::string bestRole;
            double bestGain = ind.value("retrainGain", 2.0);
            for (const auto& r : w.pd.group(p->group).roles) {
                if (r == p->position || (p->proficiency.count(r) && p->proficiency.at(r) >= 95)) continue;
                Player full = *p;
                full.proficiency[r] = 100;
                const double gain = role_overall(w.pd, full, r) - p->overall;
                if (gain > bestGain) { bestGain = gain; bestRole = r; }
            }
            if (!bestRole.empty()) { f.retrainRole = bestRole; continue; }
            const int room = p->potential(w.pd) - p->overall;
            if (p->age > ind.value("maxAge", 25) || room < ind.value("minHeadroom", 4)) continue;
            // his weakest rating group against what his role asks for (#22: a rating group)
            const RoleDef& role = w.pd.role(p->bestRole.empty() ? p->position : p->bestRole);
            std::map<std::string, std::pair<double, double>> grp; // group -> (weighted rating sum, weight)
            for (const auto& [i, wt] : role.weights) {
                const auto& rd = w.pd.ratings[static_cast<std::size_t>(i)];
                auto& x = grp[rd.group];
                x.first += wt * p->ratings[static_cast<std::size_t>(i)];
                x.second += wt;
            }
            std::string weakest;
            double low = 1e9;
            for (const auto& [gid, x] : grp)
                if (x.second >= 3 && x.first / x.second < low) { low = x.first / x.second; weakest = gid; }
            f.trainFocus = weakest;
        }
    }
}

void offseason_programme_end(World& w)
{
    const Json& O = P(w).at("offseason");
    const Json& A = O.at("adherence");
    for (auto& p : w.st.players) {
        if (p.teamId.empty() || p.status != Status::Roster) continue;
        PlayerFile& f = w.file(p.id);
        const auto tr = [&](const char* k) { return static_cast<double>(p.personality[static_cast<std::size_t>(w.pd.trait(k))]); };
        // the AI's focus: rehab when hurt, strength for veterans, else the weakest area
        std::string focus;
        if (f.injuryGames > 0) focus = "rehab";
        else if (p.age >= 30) focus = "strength";
        else {
            const double ph = area_score(w.pd, p, Area::Physical), te = area_score(w.pd, p, Area::Technical), me = area_score(w.pd, p, Area::Mental);
            focus = ph <= te && ph <= me ? "speed" : te <= me ? "technique" : "film";
        }
        double adherence = A.value("base", 0.62) + A.value("work_ethic", 0.03) * (tr("work_ethic") - 10) + A.value("professionalism", 0.02) * (tr("professionalism") - 10) +
                           A.value("coachability", 0.015) * (tr("coachability") - 10);
        if (f.accrued >= O.value("vetAccrued", 4) && tr("professionalism") < O.value("skipBelow", 9)) adherence *= O.value("skipFactor", 0.6);
        adherence = std::clamp(adherence * sponsor_programme_mult(w, p.teamId) * (1.0 + facility_value(w, p.teamId, "programme")), 0.0, 1.0); // #49 B7 slot; #78 private travel
        f.offseasonFocus = focus;
        f.offseasonAdherence = std::round(adherence * 100) / 100.0;
        f.offseasonGain = 0; // the programme's growth runs through the weekly step (progression section 8)
    }
}

Json practice_season_summary(const World& w)
{
    const auto& R = w.rules.practice;
    const double teams = std::max<std::size_t>(1, w.L.teams.size());
    double padded = 0, oos = 0, grade = 0;
    int breaks = 0, stuck = 0, gradeN = 0;
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        padded += tf.fullPadsUsed;
        oos += tf.outOfShapeCamp;
        breaks += tf.fullPadsUsed > R.seasonFullPads || tf.fullPadsEarly > R.earlyWeeksFullPads || tf.doubleWeeksUsed > R.doubleFullPadsWeeks;
        int run = 0;
        for (const auto& wk : tf.practiceLog) {
            breaks += wk.maxFieldMinutes > R.fieldMinutesPerDay;
            if (wk.week == 0) continue;
            run = wk.meanFatigue > P(w).at("ai").value("tiredTeam", 0.42) ? run + 1 : 0;
            stuck += run >= 3;
            if (wk.meanGrade > 0) { grade += wk.meanGrade; ++gradeN; }
        }
    }
    // injuries since this season's camp: practice and camp vs all
    int practiceInj = 0, allInj = 0, knocks = 0, acl = 0, hamstring = 0, typed = 0, hurtCalls = 0, aggravated = 0;
    std::map<std::string, int> tiers;
    std::map<std::string, int> campInj; // team -> camp injuries (with vs without joint practices)
    const int camp = w.year.day_of("camp");
    const int cut = w.year.day_of("cutdown");
    for (const auto& x : w.log) {
        if (x.day < camp) continue;
        const bool prac = x.kind == "practice_injury" || x.kind == "camp_injury" || x.kind == "joint_injury";
        practiceInj += prac;
        allInj += prac || x.kind == "injury";
        if (prac || x.kind == "injury") {
            for (const char* t : {"Minor", "Moderate", "Serious", "Severe", "Major"})
                if (x.detail.find(std::string("(") + t + ")") != std::string::npos) { tiers[t]++; ++typed; }
            acl += x.detail.rfind("ACL tear", 0) == 0;
            hamstring += x.detail.rfind("Hamstring strain", 0) == 0;
            if (x.day < cut && (x.kind == "camp_injury" || x.kind == "joint_injury")) campInj[x.teamId]++;
        }
        knocks += x.kind.find("knock") != std::string::npos;
        hurtCalls += x.kind == "hurt_sat" || x.kind == "hurt_played";
        aggravated += x.kind == "injury_aggravated";
    }
    // joint practices this camp
    int jointTeams = 0, scuffles = 0, brawls = 0;
    double injWith = 0, injWithout = 0;
    int nWith = 0, nWithout = 0;
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        const int ci = campInj.count(t.id) ? campInj.at(t.id) : 0;
        if (!tf.joint.empty()) { ++jointTeams; injWith += ci; ++nWith; }
        else { injWithout += ci; ++nWithout; }
        for (const auto& b : tf.joint)
            if (b.host) { scuffles += b.scuffles; brawls += b.brawls; }
    }
    // peak wear of full-time starters (8+ games started) by group; extra work by personality
    std::map<std::string, std::pair<double, int>> wear;
    std::array<int, 4> extra{0, 0, 0, 0}; // low days, low stayed, high days, high stayed
    for (const auto& p : w.st.players) {
        if (p.teamId.empty()) continue;
        const auto it = w.files.find(p.id);
        if (it == w.files.end()) continue;
        const PlayerFile& f = it->second;
        if (const SeasonLine* l = f.line_of(w.year.season); l && l->gamesStarted >= 8) {
            auto& x = wear[p.group];
            x.first += f.seasonPeakWear;
            x.second++;
        }
        const double pers = (trait(w, p, "work_ethic") + trait(w, p, "professionalism") + trait(w, p, "competitiveness")) / 3.0;
        if (pers <= 6) { extra[0] += f.extraDays; extra[1] += f.extraStayed; }
        if (pers >= 15) { extra[2] += f.extraDays; extra[3] += f.extraStayed; }
    }
    Json pw = Json::object();
    for (const auto& [g, x] : wear)
        if (x.second > 0) pw[g] = std::round(x.first / x.second * 1000) / 1000.0;
    Json s;
    s["season"] = w.year.season;
    s["paddedMean"] = std::round(padded / teams * 100) / 100.0;
    s["limitBreaks"] = breaks;
    s["practiceInjuryPct"] = allInj ? std::round(1000.0 * practiceInj / allInj) / 10.0 : 0.0;
    s["outOfShapeMean"] = std::round(oos / teams * 100) / 100.0;
    s["stuckTired"] = stuck;
    s["extraLowPct"] = extra[0] ? std::round(1000.0 * extra[1] / extra[0]) / 10.0 : 0.0;
    s["extraHighPct"] = extra[2] ? std::round(1000.0 * extra[3] / extra[2]) / 10.0 : 0.0;
    s["meanGrade"] = gradeN ? std::round(grade / gradeN * 10) / 10.0 : 0.0;
    s["peakWear"] = pw;
    // #33: injuries by tier a team (game, practice, camp and joint; knocks cost no game), ACL tears a team,
    // hamstrings' share, playing-hurt calls against a player's wish, aggravations
    Json tj = Json::object();
    for (const auto& [k, n] : tiers) tj[k] = std::round(n / teams * 100) / 100.0;
    s["injuryTiers"] = tj;
    s["injuriesPerTeam"] = std::round(allInj / teams * 10) / 10.0;
    s["knocksPerTeam"] = std::round(knocks / teams * 10) / 10.0;
    s["aclPerTeam"] = std::round(acl / teams * 100) / 100.0;
    s["hamstringPct"] = typed ? std::round(1000.0 * hamstring / typed) / 10.0 : 0.0;
    s["hurtCallsAgainstWish"] = hurtCalls;
    s["aggravated"] = aggravated;
    // #19 joint practices
    s["joint"] = {{"teamsPct", std::round(1000.0 * jointTeams / teams) / 10.0}, {"scuffles", scuffles}, {"brawls", brawls},
                  {"campInjWith", nWith ? std::round(injWith / nWith * 100) / 100.0 : 0.0}, {"campInjWithout", nWithout ? std::round(injWithout / nWithout * 100) / 100.0 : 0.0}};
    // #28 practice reports
    s["reports"] = reports_season_summary(w);
    return s;
}

void practice_new_league_year(World& w)
{
    for (auto& [id, tf] : w.teams) {
        tf.fullPadsUsed = tf.fullPadsEarly = tf.doubleWeeksUsed = 0;
        tf.padCredit = 0;
        tf.outOfShapeCamp = 0;
        tf.practiceLog.clear();
    }
    for (auto& [id, f] : w.files) {
        f.practiceUnits = 0;
        f.practiceRatingUnits.clear();
        f.devUnits.clear();       // the weekly step's bookmark into the season's units
        f.devSources.clear();     // #30: a new season's sources of growth
        f.gradeFactorSum = 0;
        f.gradeWeeks = 0;
        f.lastGrade = -1;
        f.partFull = f.partLimited = f.partDnp = 0;
        f.extraDays = f.extraStayed = 0;
        f.careerLoad += f.seasonPeakWear; // #32 section 8 hook
        f.seasonPeakWear = 0;
        f.fatigue = 0;
    }
}

} // namespace fmgmt
