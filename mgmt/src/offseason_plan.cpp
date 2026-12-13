// #128 Individual offseason plans: the plan step at season's end, the weekly work on his own and with the coaches,
// the phase-1 check-in, the plan's end (the result, the weight and the ratings it moves) and the camp check-in.
// See offseason_plan.h; numbers in data/practice/practice.json "offseasonPlan".
#include "footballmgmt/offseason_plan.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/facilities.h"
#include "footballmgmt/player.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/talks.h"

namespace fmgmt {

namespace {

const Json& D(const World& w) { return w.practiceData.at("offseasonPlan"); }

double trait(const World& w, const Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "FB" || g == "WR" || g == "TE" || g == "OL"; }

bool in_list(const Json& a, const std::string& x)
{
    for (const auto& v : a)
        if (v.get<std::string>() == x) return true;
    return false;
}

// The body group of the position he plays now (its limits are his limits).
std::string body_now(const World& w, const Player& p) { return w.pd.body_group(p.group, p.position); }

const Staff* staff_in_role(const World& w, const std::string& team, const char* role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

double srat(const World& w, const Staff* s, const char* key) { return s ? s->ratings[static_cast<std::size_t>(w.sd.rating(key))] : 10.0; }

bool window_open(const World& w) { return w.today >= w.year.day_of("season_end") || w.today < w.year.day_of("minicamp"); }

// A week of his own work (no coaching): work ethic counts double, with professionalism.
double own_work(const World& w, const Player& p)
{
    const Json& O = D(w).at("own");
    return O.value("base", 0.62) + O.value("work_ethic", 0.03) * O.value("workEthicCounts", 2.0) * (trait(w, p, "work_ethic") - 10.0) +
           O.value("professionalism", 0.02) * (trait(w, p, "professionalism") - 10.0);
}

// An attended week's quality with the coaches: the S&C coach, his position coach and the weight room.
double coach_quality(const World& w, const std::string& team, const Player& p)
{
    const Json& Q = D(w).at("quality");
    const Staff* sc = staff_in_role(w, team, "Strength and conditioning coach");
    const double scR = (srat(w, sc, "co_physical") + srat(w, sc, "conditioning")) / 2.0;
    const double lv = facility_part_level(w, team, "weight_room");
    const double c = Q.value("sc", 0.4) * (scR - 1.0) / 19.0 + Q.value("position", 0.3) * individual_quality(w, team, p) + Q.value("facility", 0.3) * (lv - 1.0) / 4.0;
    return Q.value("lo", 0.85) + (Q.value("hi", 1.15) - Q.value("lo", 0.85)) * std::clamp(c, 0.0, 1.0);
}

// A fresh plan year for him: last year's tallies and result cleared.
void new_plan(PlayerFile& f, int year)
{
    if (f.planYear == year) return;
    f.planYear = year;
    f.planOption.clear();
    f.planGoalLb = 0;
    f.planByUser = false;
    f.planOwnSum = f.planTeamSum = 0;
    f.planOwnWeeks = f.planTeamWeeks = 0;
    f.planTalk = 0;
    f.planCheckin.clear();
    f.planResult.clear();
    f.planScore = 0;
    f.planWeightChange = 0;
    f.planBadCut = false;
    f.planMoved.clear();
}

// The size pick (AI teams and your coaches' suggestion): his weight against his body group's mean and the scheme's
// lean; a young man toward his settled weight. Signed lb (0 = none), the largest allowed goal no bigger than the pick.
int size_pick(const World& w, const std::string& team, const Player& p, std::string* reason)
{
    const Json& A = D(w).at("ai");
    const std::string bg = body_now(w, p);
    const BodyDef& b = w.pd.body(bg);
    const double stepLb = D(w).value("stepLb", 3);
    double lean = 0;
    std::string scheme;
    if (!team.empty() && p.group != "ST") {
        scheme = team_scheme(w, team, offence_group(p.group));
        const Json& L = A.at("schemeLean");
        if (!scheme.empty() && L.contains(scheme) && L.at(scheme).contains(p.group)) lean = L.at(scheme).at(p.group).get<double>();
    }
    const double target = b.weight.mean + lean * A.value("schemeLb", 6.0);
    const double dev = p.body.weightLb - target, gap = A.value("gapSd", 1.25) * b.weight.sd;
    int want = 0;
    char buf[200];
    if (std::abs(dev) > gap) {
        const int steps = 1 + static_cast<int>(std::floor((std::abs(dev) - gap) / std::max(1.0, A.value("stepEveryLb", 6.0))));
        want = (dev < 0 ? 1 : -1) * steps * static_cast<int>(stepLb);
        std::snprintf(buf, sizeof buf, "He's %d lb %s for a %s%s: %s", static_cast<int>(std::lround(std::abs(dev))), dev < 0 ? "light" : "heavy", p.position.c_str(),
                      lean > 0 ? " in our power looks" : lean < 0 ? " in our scheme, which wants him lighter" : "", dev < 0 ? "put on weight" : "cut weight");
        if (reason) *reason = buf;
    } else if (p.age < 25 && p.body.settledLb > 0 && std::abs(p.body.settledLb - p.body.weightLb) >= A.value("settledGap", 6.0)) {
        want = (p.body.settledLb > p.body.weightLb ? 1 : -1) * static_cast<int>(stepLb);
        if (reason) *reason = want > 0 ? "His frame is still filling out: a little weight comes easily now" : "He's carrying more than his frame will settle at: a little off keeps his speed";
    }
    if (want == 0) return 0;
    int best = 0;
    for (const int g : plan_weight_goals(w, p))
        if ((g > 0) == (want > 0) && std::abs(g) <= std::abs(want) && std::abs(g) > std::abs(best)) best = g;
    return best;
}

std::string word_shift(const std::string& word, bool up)
{
    if (word == "on track") return up ? "ahead" : "behind";
    return "on track";
}

std::string plan_label(const World& w, const PlayerFile& f)
{
    if (f.planOption == "weight") return (f.planGoalLb > 0 ? "Put on " : "Cut ") + plan_goal_label(w, f.planGoalLb) + " (" + (f.planGoalLb > 0 ? "+" : "") + std::to_string(f.planGoalLb) + " lb)";
    const TrainingOption* o = training_option(w, f.planOption);
    return o ? o->label : f.planOption;
}

// The phase-1 check-in: the read of his winter on his own (fogged by his position coach), the AI's goal change and
// the word for a man behind.
void checkin(World& w, int year)
{
    const Json& C = D(w).at("checkin");
    const double stepLb = D(w).value("stepLb", 3);
    for (const auto& t : w.L.teams) {
        int on = 0, ahead = 0, behind = 0;
        std::vector<std::string> behindIds;
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            PlayerFile& f = w.file(p->id);
            if (f.planYear != year || f.planOption.empty()) continue;
            const double own = f.planOwnWeeks > 0 ? f.planOwnSum / f.planOwnWeeks : own_work(w, *p);
            std::string word = own >= C.value("ahead", 0.80) ? "ahead" : own < C.value("behind", 0.52) ? "behind" : "on track";
            Rng r = w.rng("plan-checkin/" + p->id);
            if (r.chance(C.value("misreadMax", 0.3) * (1.0 - individual_quality(w, t.id, *p)))) word = word_shift(word, r.chance(0.5));
            f.planCheckin = word;
            on += word == "on track";
            ahead += word == "ahead";
            behind += word == "behind";
            if (word != "behind") continue;
            behindIds.push_back(p->id);
            if (t.id == w.userTeam) {
                // yours: a word is offered (plan_talk); unanswered, it closes at the plan's end
                w.oneOnOnes.push_back({w.today, t.id, p->id, "plan_behind", "", "", "", true});
                w.log_tx(t.id, "talk_offered", p->id, "Behind on his offseason plan");
                continue;
            }
            // AI teams: the coach drops a big weight goal a step and the head coach has his word
            if (!f.planByUser && f.planOption == "weight" && std::abs(f.planGoalLb) >= 2 * stepLb) f.planGoalLb -= (f.planGoalLb > 0 ? 1 : -1) * static_cast<int>(stepLb);
            const Json& S = w.dir.cached("locker/talks.json").at("situations");
            plan_talk(w, t.id, p->id, S.contains("plan_behind") ? S.at("plan_behind").value("recommend", "challenge") : "challenge", "coach");
        }
        if (on + ahead + behind == 0) continue;
        std::string detail = "Offseason plans, phase 1 check-in: " + std::to_string(on) + " on track, " + std::to_string(ahead) + " ahead, " + std::to_string(behind) + " behind";
        for (std::size_t k = 0; k < behindIds.size() && k < 3; ++k)
            if (const Player* p = w.player(behindIds[k])) detail += (k ? ", " : " (") + p->position + " " + p->name() + (k + 1 == std::min<std::size_t>(3, behindIds.size()) ? ")" : "");
        w.log_tx(t.id, "plan_checkin", "", detail);
        w.log.back().line = detail;
    }
}

// The plan's end (the end of OTAs): each plan's result; a weight goal's pounds and the ratings they move.
void plans_end(World& w, int year)
{
    const Json& R = D(w).at("result");
    const Json& B = D(w).at("body");
    for (auto& p : w.st.players) {
        if (p.status == Status::Retired || p.status == Status::DraftProspect) continue;
        auto it = w.files.find(p.id);
        if (it == w.files.end()) continue;
        PlayerFile& f = it->second;
        if (f.planYear != year || f.planOption.empty() || !f.planResult.empty()) continue;
        const int weeks = f.planOwnWeeks + f.planTeamWeeks;
        double score = weeks > 0 ? (f.planOwnSum + f.planTeamSum) / weeks : own_work(w, p);
        if (f.planOption == "weight" && f.planGoalLb != 0) {
            // his body: a goal toward his settled weight comes easier; a veteran cuts harder
            if (p.body.settledLb > 0 && (p.body.settledLb - p.body.weightLb) * f.planGoalLb > 0) score += B.value("towardSettled", 0.1);
            if (f.planGoalLb < 0 && p.age >= B.value("veteranAge", 30)) score -= B.value("veteranCut", 0.08);
        }
        Rng r = w.rng("plan-end/" + p.id);
        score += r.gauss(0, R.value("endSd", 0.12));
        f.planScore = score;
        f.planResult = score >= R.value("met", 0.66) ? "Met" : score < R.value("missedBelow", 0.49) ? "Missed" : "Partly";
        if (f.planOption != "weight" || f.planGoalLb == 0) continue;
        int change = f.planResult == "Met" ? f.planGoalLb : f.planResult == "Partly" ? static_cast<int>(std::lround(f.planGoalLb * R.value("partlyShare", 0.5))) : 0;
        const BodyDef& b = w.pd.body(body_now(w, p));
        // never past his body group's limits (and never pushed the other way by them)
        const int w0 = p.body.weightLb, lo = static_cast<int>(std::ceil(b.weight.lo)), hi = static_cast<int>(std::floor(b.weight.hi));
        const int to = change > 0 ? std::min(w0 + change, std::max(w0, hi)) : std::max(w0 + change, std::min(w0, lo));
        change = to - w0;
        f.planBadCut = f.planGoalLb < 0 && f.planResult == "Missed" && score < R.value("badCutBelow", 0.38);
        if (change == 0) continue;
        p.body.weightLb += change;
        f.planWeightChange = change;
        for (const auto& [i, d] : plan_weight_effects(w, p, change)) {
            const auto k = static_cast<std::size_t>(i);
            const double r0 = p.ratings[k];
            p.ratings[k] = std::clamp(r0 + d, 0.0, 99.0);
            if (k < p.pot.size()) p.pot[k] = std::clamp(p.pot[k] + (p.ratings[k] - r0), p.ratings[k], 99.0);
            f.planMoved[w.pd.ratings[k].key] += p.ratings[k] - r0;
        }
        refresh(w.pd, p);
    }
    // your unanswered phase-1 words close with the plan
    for (auto& t : w.oneOnOnes)
        if (t.open && t.situation == "plan_behind") { t.open = false; t.outcome = "nothing"; }
}

} // namespace

// ------------------------------------------------------------------ the window

int plan_year_now(const World& w) { return w.today >= w.year.day_of("season_end") ? w.year.season + 1 : w.year.season; }

bool plan_active(const World& w, const PlayerFile& f) { return !f.planOption.empty() && f.planYear == plan_year_now(w) && window_open(w); }

std::string plan_part(const World& w)
{
    if (!window_open(w)) return "";
    return w.today >= w.year.day_of("season_end") || w.today < w.year.day_of("offseason_phase1") ? "own" : "team";
}

const std::string& training_focus_now(const World& w, const PlayerFile& f) { return plan_active(w, f) ? f.planOption : f.trainFocus; }

// ------------------------------------------------------------------ options and limits

std::vector<int> plan_weight_goals(const World& w, const Player& p)
{
    const Json& d = D(w);
    const std::string bg = body_now(w, p);
    const BodyDef& b = w.pd.body(bg);
    const Json& M = d.at("maxSteps");
    int steps = M.contains(bg) ? M.at(bg).get<int>() : M.value("default", 2);
    if (!in_list(d.at("fixed"), bg) && !p.body.group.empty() && p.body.group != bg) steps += d.value("positionChangeSteps", 1); // playing away from the body he was made at
    const int stepLb = d.value("stepLb", 3);
    std::vector<int> out;
    for (const int sign : {1, -1})
        for (int k = 1; k <= std::min(steps, 3); ++k) {
            const int g = sign * k * stepLb;
            if (p.body.weightLb + g >= b.weight.lo && p.body.weightLb + g <= b.weight.hi) out.push_back(g);
        }
    return out;
}

std::string plan_goal_label(const World& w, int goalLb)
{
    if (goalLb == 0) return "";
    const Json& L = D(w).at("stepLabels").at(goalLb > 0 ? "on" : "off");
    const int k = std::clamp(std::abs(goalLb) / std::max(1, D(w).value("stepLb", 3)) - 1, 0, static_cast<int>(L.size()) - 1);
    return L[static_cast<std::size_t>(k)].get<std::string>();
}

std::map<int, double> plan_weight_effects(const World& w, const Player& p, int changeLb)
{
    const Json& d = D(w);
    const Json& S = d.at("perStep");
    const double k = static_cast<double>(changeLb) / std::max(1, d.value("stepLb", 3));
    std::map<int, double> m;
    if (changeLb == 0) return m;
    m[w.pd.rating("strength")] += S.value("strength", 1.5) * k;
    if (in_list(d.at("anchorGroups"), p.group)) m[w.pd.rating("anchor")] += S.value("anchorOrLegDrive", 1.0) * k;
    else if (in_list(d.at("legDriveGroups"), p.group)) m[w.pd.rating("leg_drive")] += S.value("anchorOrLegDrive", 1.0) * k;
    m[w.pd.rating("speed")] += S.value("speed", -1.0) * k;
    m[w.pd.rating("quickness")] += S.value("quickness", -1.0) * k;
    return m;
}

std::vector<const TrainingOption*> plan_offered(const World& w, const Player& p)
{
    std::vector<const TrainingOption*> v;
    for (const auto* o : training_offered(w, p))
        if (o->kind != "position") v.push_back(o); // a position change runs through camp and the season
    if (const TrainingOption* wt = training_option(w, "weight"); wt && wt->enabled && !plan_weight_goals(w, p).empty()) v.push_back(wt);
    return v;
}

// ------------------------------------------------------------------ suggestions and setting

PlanSuggestion plan_suggestion(const World& w, const std::string& team, const Player& p)
{
    PlanSuggestion s;
    const bool hurt = w.injured(p);
    // rehab first; then the S&C coach's size pick; then the #133 suggestion
    if (!hurt) {
        std::string why;
        if (const int g = size_pick(w, team, p, &why); g != 0) {
            s.option = "weight";
            s.goalLb = g;
            s.coach = "Strength and conditioning coach";
            s.reason = why;
            return s;
        }
    }
    const TrainingSuggestion t = training_suggestion(w, team, p);
    s.option = t.option;
    s.coach = t.coach;
    s.reason = t.reason;
    if (s.option == "position_change") {
        s.option.clear();
        for (const auto* o : plan_offered(w, p))
            if (o->id == "conditioning") {
                s.option = "conditioning";
                s.coach = "Strength and conditioning coach";
                s.reason = "His position change runs through camp: the winter is for conditioning";
            }
        if (s.option.empty()) s.reason.clear();
    }
    if (!s.option.empty()) {
        bool ok = false;
        for (const auto* o : plan_offered(w, p)) ok = ok || o->id == s.option;
        if (!ok) s = PlanSuggestion{};
    }
    return s;
}

std::string set_offseason_plan(World& w, const std::string& team, const std::string& playerId, const std::string& option, int goalLb, bool byUser)
{
    Player* p = w.player(playerId);
    if (!p || p->teamId != team) return "he isn't on the team";
    const int year = plan_year_now(w);
    if (!window_open(w)) return "the offseason plans have ended (OTAs are over); the next come at the season's end";
    const auto tf = w.teams.find(team);
    if (tf == w.teams.end() || tf->second.planYear != year) return "the offseason plans come at the season's end, after your futures signings";
    if (option == "staff") {
        const PlanSuggestion s = plan_suggestion(w, team, *p);
        return set_offseason_plan(w, team, playerId, s.option, s.goalLb, false);
    }
    PlayerFile& f = w.file(playerId);
    if (option.empty()) {
        new_plan(f, year);
        f.planOption.clear();
        f.planGoalLb = 0;
        f.planByUser = byUser;
        return "";
    }
    const TrainingOption* o = training_option(w, option);
    if (!o) return "no such training option: " + option;
    bool offered = false;
    for (const auto* x : plan_offered(w, *p)) offered = offered || x == o;
    if (!offered) return o->label + " isn't open to him (his position doesn't use it, or his body has no room)";
    if (o->kind == "weight") {
        const auto goals = plan_weight_goals(w, *p);
        if (std::find(goals.begin(), goals.end(), goalLb) == goals.end()) return "that weight goal isn't open to him (3, 6 or 9 lb as his position and frame allow)";
    } else goalLb = 0;
    new_plan(f, year);
    f.planOption = option;
    f.planGoalLb = goalLb;
    f.planByUser = byUser;
    return "";
}

int apply_offseason_plan(World& w, const std::string& team, const std::string& group, const std::string& option, int goalLb, bool byUser)
{
    int n = 0;
    for (const Status st : {Status::Roster, Status::PracticeSquad})
        for (Player* p : w.on_team(team, st))
            if ((group.empty() || p->group == group) && set_offseason_plan(w, team, p->id, option, goalLb, byUser).empty()) ++n;
    return n;
}

std::string plan_talk(World& w, const std::string& team, const std::string& playerId, const std::string& approach, const std::string& speaker)
{
    const Player* p = w.player(playerId);
    if (!p || p->teamId != team) return "";
    PlayerFile& f = w.file(playerId);
    if (!plan_active(w, f)) return "";
    if (!w.dir.cached("locker/talks.json").at("approaches").contains(approach)) return "";
    // the word answers his plan_behind talk (a fresh record last, so talk() takes it; an older one closes)
    for (auto& t : w.oneOnOnes)
        if (t.open && t.team == team && t.playerId == playerId && t.situation == "plan_behind") { t.open = false; t.outcome = "nothing"; }
    w.oneOnOnes.push_back({w.today, team, playerId, "plan_behind", "", "", "", true});
    const std::string outcome = talk(w, team, playerId, approach, speaker);
    const Json& T = D(w).at("talk");
    if (outcome == "land") f.planTalk += T.value("land", 0.06);
    else if (outcome == "backfire") f.planTalk += T.value("backfire", -0.05);
    return outcome;
}

// ------------------------------------------------------------------ the calendar

void offseason_plans_daily(World& w)
{
    if (!window_open(w)) return;
    const int year = plan_year_now(w);
    const bool phase1 = w.today == w.year.day_of("offseason_phase1");
    // the plan step: at the season's end once the futures to-do is answered (AI teams at once); a team that never had
    // one (a league begun after the season's end) gets it at phase 1, with only the coaches' part
    if (w.today >= w.year.day_of("season_end") || phase1)
        for (const auto& t : w.L.teams) {
            TeamFile& tf = w.teams.at(t.id);
            if (tf.planYear == year) continue;
            if (w.futuresTodo && w.futuresTodo->team == t.id) continue; // the futures first, so the futures players have plans too
            tf.planYear = year;
            int n = 0, weight = 0;
            for (const Status st : {Status::Roster, Status::PracticeSquad})
                for (Player* p : w.on_team(t.id, st)) {
                    PlayerFile& f = w.file(p->id);
                    new_plan(f, year);
                    const PlanSuggestion s = plan_suggestion(w, t.id, *p);
                    if (s.option.empty() || !set_offseason_plan(w, t.id, p->id, s.option, s.goalLb, false).empty()) continue;
                    ++n;
                    weight += s.option == "weight";
                }
            const std::string detail = "Offseason plans: the coaches' suggestions are set for " + std::to_string(n) + " players (" + std::to_string(weight) +
                                       " weight goals); change any player or apply one to a group until the end of OTAs";
            w.log_tx(t.id, "offseason_plans", "", detail);
            w.log.back().line = detail;
        }
    // arrivals since the plan step (the draft, free agency): their coaches' suggestion, at phase 1
    if (phase1) {
        for (const auto& t : w.L.teams) {
            // the staff pop-up (Rob 2026-12-12): yours, the plans you didn't set don't run with the coaches (left alone)
            const bool held = staff_hold(w, t.id, "offseason_plans");
            for (Player* p : w.on_team(t.id, Status::Roster)) {
                PlayerFile& f = w.file(p->id);
                if (held && f.planYear == year && !f.planByUser && !f.planOption.empty()) {
                    f.planOption.clear();
                    f.planGoalLb = 0;
                    continue;
                }
                if (f.planYear == year) continue;
                new_plan(f, year);
                if (held) continue;
                const PlanSuggestion s = plan_suggestion(w, t.id, *p);
                if (!s.option.empty()) set_offseason_plan(w, t.id, p->id, s.option, s.goalLb, false);
            }
            if (held) w.log_tx(t.id, "offseason_plans_held", "", "phase 1: only the offseason plans you set run with the coaches");
        }
        checkin(w, year);
    }
    if (w.today == w.year.day_of("minicamp") - 1) plans_end(w, year); // the end of OTAs
}

void offseason_plans_week(World& w)
{
    const std::string part = plan_part(w);
    if (part.empty()) return;
    const double sd = D(w).value("weekSd", 0.1);
    for (auto& p : w.st.players) {
        if (p.status == Status::Retired || p.status == Status::DraftProspect) continue;
        auto it = w.files.find(p.id);
        if (it == w.files.end() || !plan_active(w, it->second)) continue;
        PlayerFile& f = it->second;
        Rng r = w.rng("plan-week/" + p.id);
        const double own = std::clamp(own_work(w, p) + r.gauss(0, sd), 0.0, 1.2);
        if (part == "own" || p.teamId.empty()) {
            f.planOwnSum += own;
            ++f.planOwnWeeks;
            continue;
        }
        // with the coaches: the days he attends at their quality, the days he skips his own work
        const double att = std::clamp(offseason_adherence(w, p) + f.planTalk + r.gauss(0, sd), 0.0, 1.0);
        f.planTeamSum += att * coach_quality(w, p.teamId, p) + (1.0 - att) * own;
        ++f.planTeamWeeks;
    }
}

void offseason_plans_camp(World& w)
{
    const int year = w.year.season;
    for (const auto& t : w.L.teams) {
        int met = 0, partly = 0, missed = 0, lb = 0;
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            const PlayerFile& f = w.file(p->id);
            if (f.planYear != year || f.planResult.empty()) continue;
            met += f.planResult == "Met";
            partly += f.planResult == "Partly";
            missed += f.planResult == "Missed";
            lb += std::abs(f.planWeightChange);
            if (t.id != w.userTeam) continue;
            std::string d = f.planResult + ": " + plan_label(w, f);
            if (f.planOption == "weight") {
                d += f.planWeightChange == 0 ? ", no change" : std::string(", ") + (f.planWeightChange > 0 ? "+" : "") + std::to_string(f.planWeightChange) + " lb";
                for (const auto& [k, v] : f.planMoved) {
                    char buf[64];
                    std::snprintf(buf, sizeof buf, "; %s %+.1f", w.pd.ratings[static_cast<std::size_t>(w.pd.rating(k))].label.c_str(), v);
                    d += buf;
                }
            }
            w.log_tx(t.id, "plan_result", p->id, d);
            w.log.back().line = p->position + " " + p->name() + ": " + d;
        }
        if (met + partly + missed == 0) continue;
        const std::string detail = "Offseason plans at camp: " + std::to_string(met) + " met, " + std::to_string(partly) + " partly, " + std::to_string(missed) + " missed; " +
                                   std::to_string(lb) + " lb moved in all";
        w.log_tx(t.id, "plan_results", "", detail);
        w.log.back().line = detail;
    }
}

double plan_out_of_shape_nudge(const World& w, const PlayerFile& f)
{
    return f.planBadCut && f.planYear == w.year.season ? D(w).at("result").value("badCut", 0.25) : 0.0;
}

// ------------------------------------------------------------------ what you see

Json plan_view(const World& w, const std::string& team, const Player& p)
{
    Json v = Json::object();
    const auto it = w.files.find(p.id);
    if (it == w.files.end()) return v;
    const PlayerFile& f = it->second;
    const bool current = f.planYear == plan_year_now(w) || f.planYear == w.year.season;
    v["player"] = p.id;
    v["name"] = p.name();
    v["position"] = p.position;
    v["group"] = p.group;
    v["weightLb"] = p.body.weightLb;
    v["option"] = current ? f.planOption : "";
    v["goalLb"] = current ? f.planGoalLb : 0;
    v["label"] = current && !f.planOption.empty() ? plan_label(w, f) : "";
    v["setBy"] = !current || f.planOption.empty() ? "" : f.planByUser ? "you" : "staff";
    v["active"] = plan_active(w, f);
    const PlanSuggestion s = plan_suggestion(w, team, p);
    v["suggestion"] = {{"option", s.option}, {"goalLb", s.goalLb}, {"coach", s.coach}, {"reason", s.reason}};
    Json off = Json::array();
    for (const auto* o : plan_offered(w, p)) off.push_back({{"id", o->id}, {"label", o->label}, {"area", o->area}});
    v["offered"] = off;
    Json goals = Json::array();
    for (const int g : plan_weight_goals(w, p)) goals.push_back({{"goalLb", g}, {"label", (g > 0 ? "Put on " : "Cut ") + plan_goal_label(w, g)}});
    v["weightGoals"] = goals;
    if (current && !f.planCheckin.empty()) v["checkin"] = f.planCheckin; // the position coach's read (fogged)
    if (current && !f.planResult.empty()) {
        Json moved = Json::object();
        for (const auto& [k, x] : f.planMoved) moved[k] = std::round(x * 10.0) / 10.0;
        v["result"] = {{"result", f.planResult}, {"weightChange", f.planWeightChange}, {"moved", moved}};
    }
    return v;
}

Json plans_view(const World& w, const std::string& team)
{
    Json v = Json::object();
    const auto tf = w.teams.find(team);
    const int year = plan_year_now(w);
    v["open"] = window_open(w) && tf != w.teams.end() && tf->second.planYear == year;
    v["part"] = plan_part(w);
    v["planYear"] = year;
    Json rows = Json::array();
    int weight = 0, yours = 0;
    for (const Status st : {Status::Roster, Status::PracticeSquad})
        for (const Player* p : w.on_team(team, st)) {
            Json r = plan_view(w, team, *p);
            weight += r.value("option", "") == "weight";
            yours += r.value("setBy", "") == "you";
            rows.push_back(std::move(r));
        }
    v["players"] = rows;
    v["weightGoals"] = weight;
    v["setByYou"] = yours;
    return v;
}

Json plans_summary(const World& w)
{
    int met = 0, partly = 0, missed = 0, plans = 0, weightGoals = 0, players = 0, changed = 0, badCut = 0;
    std::map<int, int> bySize;
    std::map<std::string, int> bigByGroup;
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || p.status != Status::Roster) continue;
        const auto it = w.files.find(p.id);
        if (it == w.files.end()) continue;
        const PlayerFile& f = it->second;
        ++players;
        if (f.planYear != w.year.season || f.planOption.empty()) continue;
        ++plans;
        met += f.planResult == "Met";
        partly += f.planResult == "Partly";
        missed += f.planResult == "Missed";
        if (f.planOption == "weight") {
            ++weightGoals;
            ++bySize[std::abs(f.planGoalLb)];
            if (f.planGoalLb >= 9) ++bigByGroup[p.group];
        }
        changed += f.planWeightChange != 0;
        badCut += f.planBadCut;
    }
    const int judged = std::max(1, met + partly + missed);
    Json sizes = Json::object();
    for (const auto& [k, n] : bySize) sizes[std::to_string(k)] = n;
    Json big = Json::object();
    for (const auto& [g, n] : bigByGroup) big[g] = n;
    return Json{{"players", players}, {"plans", plans}, {"met", met}, {"partly", partly}, {"missed", missed},
                {"metPct", 100.0 * met / judged}, {"partlyPct", 100.0 * partly / judged}, {"missedPct", 100.0 * missed / judged},
                {"weightGoals", weightGoals}, {"weightChanged", changed}, {"goalSizes", sizes}, {"aLotOfSizeByGroup", big}, {"badCut", badCut}};
}

} // namespace fmgmt
