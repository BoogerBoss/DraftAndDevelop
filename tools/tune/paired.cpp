// #116 The faster rating-effect test (docs/design/proposals/116-faster-rating-effect-test.md, approved 2026-12-01).
//
// Paired plays, not paired games. A library of game states - every scrimmage snap of ordinary even-team games, kept
// as the snap's setup (ratings, calls, field position and its seed) - is replayed one play at a time with one
// player's rating at 55, 75 and 95. The three runs of a state share their random numbers (the setup's seed), so
// they differ only where the rating mattered. Each row counts only the plays the rating can touch (his targets, his
// route or coverage snaps, his carries, the blocks and rushes he's in), in expected points added (a table built
// from the library's own games: the next score from each down, distance and field position), beside his own stat.
// A row runs until it's clear (|t| >= 3) or reaches the cap; one that never clears reports the smallest effect the
// run could have seen. The game-level check (tune --ratingeffect) stays as the league-level guard.
//
// Every number here is a placeholder to tune (the library's size, the cap, the expected-points buckets).

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <deque>
#include <map>
#include <set>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "ep.h"

using namespace fsim;
using namespace tunetools;

namespace {

// A library state: the snap as the game set it up, and the situation before it.
struct State {
    PassSetup s;
    int down = 1, distance = 10, yardline = 25;
};

// The offense's expected points after the play (from its report), the situation before it given.
double ep_after(const EpTable& ep, const State& st, const PassReport& r)
{
    const double kTd = 7 - ep.at(1, 10, 25); // the score, less the kickoff that follows (roughly their 1st and 10 at the 25)
    const int g = int(std::lround(double(r.yards)));
    const int yl = st.yardline + g;
    if (r.outcome == PassOutcome::Interception) {
        const int at = std::clamp(st.yardline + int(std::lround(double(r.yards))), 1, 99);
        return -ep.at(1, 10, std::clamp(100 - at, 1, 99));
    }
    if (r.fumbled && r.defense_recovered) return -ep.at(1, 10, std::clamp(100 - std::clamp(yl, 1, 99), 1, 99));
    if (r.touchdown || yl >= 100) return kTd;
    if (yl <= 0) return -2 - ep.at(1, 10, 35); // a safety, then their ball off the free kick
    if (g >= st.distance) return ep.at(1, std::min(10, 100 - yl), yl);
    if (st.down >= 4) return -ep.at(1, 10, std::clamp(100 - yl, 1, 99)); // turned over on downs
    return ep.at(st.down + 1, st.distance - g, yl);
}

// ---------------------------------------------------------------------------------------------
// The rows. set(s, dose): the player's rating in this snap's setup at the dose. plays(s, ra, rb): the plays the
// rating can touch, from either run of the pair. stat(r): his own stat on a counted play. sign: +1 the offense's
// expected points should rise with the rating, -1 fall (a defender's).
enum class RowSide { Offense, Defense };
struct Row {
    const char* rating;
    const char* who;
    const char* stat_name;
    RowSide side;
    int sign;
    std::function<void(PassSetup&, int)> set;
    std::function<bool(const PassSetup&, const PassReport&, const PassReport&)> plays;
    std::function<double(const PassReport&)> stat;
};

int x_slot(const PassSetup& s) { return s.te_side > 0 ? 3 : 0; } // the outside receiver away from the tight end
int te_slot(const PassSetup& s) { return s.personnel >= 11 && !s.te_flex ? (s.te_side > 0 ? 1 : 2) : -1; }
bool dropback(const PassSetup& s) { return s.run < 0; }
bool designed_run(const PassSetup& s) { return s.run >= 0; }
bool passed(const PassReport& r) { return r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Incomplete || r.outcome == PassOutcome::Interception; }

std::vector<Row> rows()
{
    using SF = int SkillRatings::*;
    using LF = int LinemanRatings::*;
    using QF = int QbRatings::*;
    std::vector<Row> v;
    // Who's counted.
    auto targeted = [](std::function<int(const PassSetup&)> slot) {
        return [slot](const PassSetup& s, const PassReport& a, const PassReport& b) {
            const int k = slot(s);
            return k >= 0 && ((passed(a) && a.target == k) || (passed(b) && b.target == k));
        };
    };
    auto drops = [](const PassSetup& s, const PassReport&, const PassReport&) { return dropback(s); };
    auto runs = [](const PassSetup& s, const PassReport&, const PassReport&) { return designed_run(s); };
    auto all = [](const PassSetup&, const PassReport&, const PassReport&) { return true; };
    // His stat.
    auto complete = [](const PassReport& r) { return r.outcome == PassOutcome::Complete ? 1.0 : 0.0; };
    auto yds = [](const PassReport& r) { return double(r.yards); };
    auto sack = [](const PassReport& r) { return r.outcome == PassOutcome::Sack ? 1.0 : 0.0; };
    auto pressure = [](const PassReport& r) { return r.pressured || r.outcome == PassOutcome::Sack ? 1.0 : 0.0; };
    auto turnover = [](const PassReport& r) { return r.outcome == PassOutcome::Interception || (r.fumbled && r.defense_recovered) ? 1.0 : 0.0; };
    // The setters.
    auto qb = [](QF f) { return [f](PassSetup& s, int d) { s.qb.*f = d; }; };
    auto xr = [](SF f) { return [f](PassSetup& s, int d) { s.receivers[std::size_t(x_slot(s))].*f = d; }; };
    auto te = [](SF f) { return [f](PassSetup& s, int d) { if (const int k = te_slot(s); k >= 0) s.receivers[std::size_t(k)].*f = d; }; };
    auto bk = [](SF f) { return [f](PassSetup& s, int d) { s.receivers[4].*f = d; }; };
    auto lg = [](LF f) { return [f](PassSetup& s, int d) { s.line[1].*f = d; }; };
    auto dt = [](LF f) { return [f](PassSetup& s, int d) { s.rush[1].*f = d; }; };
    auto le = [](LF f) { return [f](PassSetup& s, int d) { s.rush[0].*f = d; }; };
    auto cb = [](SF f) { return [f](PassSetup& s, int d) { s.defenders[0].*f = d; }; };
    auto mk = [](SF f) { return [f](PassSetup& s, int d) { s.defenders[4].*f = d; }; };
    auto sf = [](SF f) { return [f](PassSetup& s, int d) { s.defenders[5].*f = d; }; };
    auto add = [&](const char* r, const char* w, const char* st, RowSide sd, int sg, std::function<void(PassSetup&, int)> set,
                   std::function<bool(const PassSetup&, const PassReport&, const PassReport&)> pl, std::function<double(const PassReport&)> stat) {
        v.push_back({r, w, st, sd, sg, std::move(set), std::move(pl), std::move(stat)});
    };
    const auto O = RowSide::Offense, D = RowSide::Defense;
    // The quarterback: every dropback.
    add("arm strength", "QB", "yards", O, 1, qb(&QbRatings::arm), drops, yds);
    add("short accuracy", "QB", "completion", O, 1, qb(&QbRatings::acc_short), drops, complete);
    add("medium accuracy", "QB", "completion", O, 1, qb(&QbRatings::acc_medium), drops, complete);
    add("deep accuracy", "QB", "completion", O, 1, qb(&QbRatings::acc_deep), drops, complete);
    add("pocket presence", "QB", "sacked", O, 1, qb(&QbRatings::pocket), drops, sack);
    add("throw under pressure", "QB", "completion", O, 1, qb(&QbRatings::under_pressure), drops, complete);
    add("release speed", "QB", "sacked", O, 1, qb(&QbRatings::release_speed), drops, sack);
    add("throw on the run", "QB", "completion", O, 1, qb(&QbRatings::on_run), drops, complete);
    add("break sack", "QB", "sacked", O, 1, qb(&QbRatings::break_sack), drops, sack);
    add("play fake", "QB", "yards", O, 1, qb(&QbRatings::play_fake), drops, yds);
    // The QB's four mental ratings, as management sends them: each also moves decisions (their mean) a quarter of
    // its change. "Mental, all four" moves them together (decisions with them).
    auto qm = [](QF f) {
        return [f](PassSetup& s, int d) {
            const int old = s.qb.*f >= 0 ? s.qb.*f : s.qb.decisions;
            s.qb.*f = d;
            s.qb.decisions = std::clamp(s.qb.decisions + static_cast<int>(std::lround((d - old) / 4.0)), 1, 99);
        };
    };
    add("pre-snap (QB)", "QB", "yards", O, 1, qm(&QbRatings::presnap), drops, yds);
    add("coverage recognition (QB)", "QB", "yards", O, 1, qm(&QbRatings::recognition), drops, yds);
    add("progressions", "QB", "yards", O, 1, qm(&QbRatings::progressions), drops, yds);
    add("anticipation (QB)", "QB", "completion", O, 1, qm(&QbRatings::anticipation), drops, complete);
    add("mental, all four (QB)", "QB", "yards", O, 1,
        [](PassSetup& s, int d) { s.qb.presnap = s.qb.recognition = s.qb.progressions = s.qb.anticipation = s.qb.decisions = d; }, drops, yds);
    // The X receiver: ball-in-hand ratings on his targets (either run); the ones that decide whether he's thrown to,
    // every dropback (he runs a route on all of them).
    const auto xt = targeted([](const PassSetup& s) { return x_slot(s); });
    add("catching", "X receiver", "caught", O, 1, xr(&SkillRatings::hands), xt, complete);
    add("catch in traffic", "X receiver", "caught", O, 1, xr(&SkillRatings::catch_traffic), xt, complete);
    add("spectacular catch", "X receiver", "caught", O, 1, xr(&SkillRatings::ball_skills), xt, complete);
    add("ball tracking", "X receiver", "caught", O, 1, xr(&SkillRatings::ball_tracking), xt, complete);
    add("jumping reach", "X receiver", "caught", O, 1, xr(&SkillRatings::jumping_reach), xt, complete);
    add("hand fighting", "X receiver", "caught", O, 1, xr(&SkillRatings::hand_fighting), xt, complete);
    add("speed", "X receiver", "yards", O, 1, xr(&SkillRatings::speed), drops, yds);
    add("release", "X receiver", "yards", O, 1, xr(&SkillRatings::release), drops, yds);
    add("short routes", "X receiver", "yards", O, 1, xr(&SkillRatings::short_routes), drops, yds);
    add("medium routes", "X receiver", "yards", O, 1, xr(&SkillRatings::medium_routes), drops, yds);
    add("deep routes", "X receiver", "yards", O, 1, xr(&SkillRatings::deep_routes), drops, yds);
    add("blocking in space", "X receiver", "yards", O, 1, xr(&SkillRatings::blocking), runs, yds);
    // The tight end (11+ personnel, in-line).
    add("catching", "tight end", "caught", O, 1, te(&SkillRatings::hands), targeted(te_slot), complete);
    add("lead block (#89 T2-23)", "tight ends", "yards", O, 1, [](PassSetup& s, int d) { s.te_block.lead_block = d; }, runs, yds);
    add("lead block (#89 T2-23)", "fullback", "yards", O, 1, [](PassSetup& s, int d) { s.fb_block.lead_block = d; },
        [](const PassSetup& s, const PassReport&, const PassReport&) { return designed_run(s) && (s.personnel == 21 || s.personnel == 22); }, yds);
    // The back: his carries.
    add("speed", "back", "yards", O, 1, bk(&SkillRatings::speed), runs, yds);
    // The jukes (Rob 2026-12-05: no move, no juke - each counts only when he throws it, so elusiveness alone, their
    // average, moves nothing once they're sent): all five together as management sends them, then each.
    add("the jukes, all five", "back", "yards", O, 1,
        [](PassSetup& s, int d) { SkillRatings& b = s.receivers[4]; b.elusiveness = b.spin = b.dead_leg = b.jump_cut = b.hurdle = b.stop_go = d; }, runs, yds);
    add("spin", "back", "yards", O, 1, bk(&SkillRatings::spin), runs, yds);
    add("dead leg", "back", "yards", O, 1, bk(&SkillRatings::dead_leg), runs, yds);
    add("jump cut", "back", "yards", O, 1, bk(&SkillRatings::jump_cut), runs, yds);
    add("hurdle", "back", "yards", O, 1, bk(&SkillRatings::hurdle), runs, yds);
    add("stop and go", "back", "yards", O, 1, bk(&SkillRatings::stop_go), runs, yds);
    add("break tackle", "back", "yards", O, 1, bk(&SkillRatings::break_tackle), runs, yds);
    add("vision", "back", "yards", O, 1, bk(&SkillRatings::vision), runs, yds);
    add("balance", "back", "yards", O, 1, bk(&SkillRatings::balance), runs, yds);
    add("ball security", "back", "turnovers", O, 1, bk(&SkillRatings::ball_security), runs, turnover);
    // The left guard: pass sets on dropbacks, the run set on runs.
    add("strength", "left guard", "sacked", O, 1, lg(&LinemanRatings::strength), drops, sack);
    // (As management sends them: a blocker's finesse is the mean of his pass block technique and footwork.)
    add("pass block footwork", "left guard", "sacked", O, 1, [](PassSetup& s, int d) { LinemanRatings& l = s.line[1]; l.footwork = d; l.finesse_moves = (l.technique + d) / 2; }, drops, sack);
    add("pass block technique", "left guard", "sacked", O, 1, [](PassSetup& s, int d) { LinemanRatings& l = s.line[1]; l.technique = d; l.finesse_moves = (l.footwork + d) / 2; }, drops, sack);
    add("anchor", "left guard", "sacked", O, 1, lg(&LinemanRatings::anchor), drops, sack);
    add("run block power", "left guard", "yards", O, 1, lg(&LinemanRatings::run_power), runs, yds);
    add("run block technique", "left guard", "yards", O, 1, lg(&LinemanRatings::run_technique), runs, yds);
    // The defensive tackle and the left end: their rushes (dropbacks), their run fits (runs).
    add("power rush", "tackle", "pressure", D, -1, dt(&LinemanRatings::power_moves), drops, pressure);
    // (Technique rush is two fields, as management sends it: technique and the moves, finesse.)
    add("technique rush", "tackle", "pressure", D, -1, [](PassSetup& s, int d) { s.rush[1].technique = s.rush[1].finesse_moves = d; }, drops, pressure);
    add("get-off", "tackle", "pressure", D, -1, dt(&LinemanRatings::footwork), drops, pressure);
    add("jumping reach (#89 T2-16: batted balls)", "tackle", "completion", D, -1, dt(&LinemanRatings::jumping_reach), drops, complete);
    add("strength", "tackle", "yards", D, -1, dt(&LinemanRatings::strength), runs, yds);
    add("anchor", "tackle", "yards", D, -1, dt(&LinemanRatings::anchor), runs, yds);
    add("speed rush", "left end", "pressure", D, -1, le(&LinemanRatings::speed_rush), drops, pressure);
    add("pursuit", "left end", "yards", D, -1, le(&LinemanRatings::pursuit), runs, yds);
    // A corner: every dropback (his coverage decides whether he's thrown at).
    add("man coverage", "corner", "completion", D, -1, cb(&SkillRatings::man_coverage), drops, complete);
    add("press", "corner", "completion", D, -1, cb(&SkillRatings::press), drops, complete);
    add("coverage footwork", "corner", "completion", D, -1, cb(&SkillRatings::coverage_footwork), drops, complete);
    add("flip hips", "corner", "completion", D, -1, cb(&SkillRatings::flip_hips), drops, complete);
    add("zone coverage", "corner", "completion", D, -1, cb(&SkillRatings::zone_coverage), drops, complete);
    add("route squeeze (#89 T3-28/29)", "corner", "completion", D, -1, cb(&SkillRatings::route_squeeze), drops, complete);
    add("pass breakups", "corner", "completion", D, -1, cb(&SkillRatings::pass_breakups), drops, complete);
    add("interceptions", "corner", "turnovers", D, -1, cb(&SkillRatings::interceptions), drops, turnover);
    add("jumping reach", "corner", "completion", D, -1, cb(&SkillRatings::jumping_reach), drops, complete);
    add("speed", "corner", "completion", D, -1, cb(&SkillRatings::speed), drops, complete);
    // The Mike: run fits on runs, his zone on dropbacks.
    add("tackling", "Mike", "yards", D, -1, mk(&SkillRatings::tackling), runs, yds);
    add("block shedding", "Mike", "yards", D, -1, mk(&SkillRatings::block_shedding), runs, yds);
    add("pursuit", "Mike", "yards", D, -1, mk(&SkillRatings::pursuit), runs, yds);
    add("play recognition", "Mike", "yards", D, -1, mk(&SkillRatings::play_recognition), runs, yds);
    add("zone coverage", "Mike", "completion", D, -1, mk(&SkillRatings::zone_coverage), drops, complete);
    // A safety.
    add("zone coverage", "safety", "completion", D, -1, sf(&SkillRatings::zone_coverage), drops, complete);
    add("tackling", "safety", "yards", D, -1, sf(&SkillRatings::tackling), all, yds);
    // The control (proposal soak check "no fake effects"): toughness is read after the play (#93), never on it - the
    // three runs must come out identical.
    add("toughness (control: not read on a play)", "back", "yards", O, 1, bk(&SkillRatings::toughness), runs, yds);
    return v;
}

// Running sums for one dose against 75.
struct Acc {
    double n = 0, s = 0, s2 = 0;  // expected points: the dose's minus 75's
    double st_d = 0, st_b = 0;   // his stat at the dose, at 75
    void add(double d) { n += 1; s += d; s2 += d * d; }
    double mean() const { return n > 0 ? s / n : 0; }
    double se() const { return n > 1 ? std::sqrt(std::max(0.0, (s2 - s * s / n) / (n - 1)) / n) : 0; }
};

// ---------------------------------------------------------------------------------------------
// #92 the overall card (tune --paired G --overall): every card rating a role weights (data/players/positions.json),
// set on the sim slot that role plays, the way management sends it (sim_team.h: a card rating's own field, and the
// means it feeds - route running, elusiveness, a defender's ball skills, a blocker's finesse, the QB's accuracy and
// decisions). A card rating management doesn't send to the sim gets no row (the report lists it as not sent).
// Group rows ("position, all of it"): every slot of a position with all its card ratings at the dose - the
// position's value per +20, beside #34's.

std::deque<std::string>& names()
{
    static std::deque<std::string> n;
    return n;
}
const char* keep(const std::string& s)
{
    names().push_back(s);
    return names().back().c_str();
}

int avg_i(std::initializer_list<int> v)
{
    double t = 0;
    for (int x : v) t += x;
    return std::clamp(int(std::lround(t / double(v.size()))), 1, 99);
}

// The card's setters by kind of player. Returns false if the card rating isn't sent to the sim for this kind.
bool set_skill(SkillRatings& s, const std::string& c, int d, bool defender)
{
    static const std::map<std::string, int SkillRatings::*> direct = {
        {"speed", &SkillRatings::speed}, {"acceleration", &SkillRatings::acceleration}, {"agility", &SkillRatings::agility},
        {"change_of_direction", &SkillRatings::change_of_direction}, {"catching", &SkillRatings::hands}, {"anticipation", &SkillRatings::anticipation},
        {"play_recognition", &SkillRatings::play_recognition}, {"pursuit", &SkillRatings::pursuit}, {"hustle", &SkillRatings::hustle},
        {"route_squeeze", &SkillRatings::route_squeeze}, {"catch_in_traffic", &SkillRatings::catch_traffic}, {"hand_fighting", &SkillRatings::hand_fighting},
        {"ball_tracking", &SkillRatings::ball_tracking}, {"jumping_reach", &SkillRatings::jumping_reach}, {"break_tackle", &SkillRatings::break_tackle},
        {"stiff_arm", &SkillRatings::stiff_arm}, {"balance", &SkillRatings::balance}, {"vision", &SkillRatings::vision},
        {"ball_security", &SkillRatings::ball_security}, {"tackling", &SkillRatings::tackling}, {"block_shedding", &SkillRatings::block_shedding},
        {"hit_power", &SkillRatings::hit_power}, {"man_coverage", &SkillRatings::man_coverage}, {"press", &SkillRatings::press},
        {"release", &SkillRatings::release}, {"zone_coverage", &SkillRatings::zone_coverage}, {"coverage_footwork", &SkillRatings::coverage_footwork},
        {"flip_hips", &SkillRatings::flip_hips}, {"finding_space", &SkillRatings::coverage_recognition},
        {"coverage_recognition", &SkillRatings::coverage_recognition}, {"scheme_discipline", &SkillRatings::scheme}, {"pre_snap", &SkillRatings::presnap},
        {"blocking_in_space", &SkillRatings::blocking}, {"returns", &SkillRatings::returns}};
    if (const auto it = direct.find(c); it != direct.end()) {
        s.*(it->second) = d;
        return true;
    }
    if (c == "short_routes" || c == "medium_routes" || c == "deep_routes") {
        (c == "short_routes" ? s.short_routes : c == "medium_routes" ? s.medium_routes : s.deep_routes) = d;
        s.route_running = avg_i({s.routes_r(0), s.routes_r(1), s.routes_r(2)});
        return true;
    }
    if (c == "spectacular_catch" && !defender) {
        s.ball_skills = d;
        return true;
    }
    if ((c == "interceptions" || c == "pass_breakups") && defender) {
        (c == "interceptions" ? s.interceptions : s.pass_breakups) = d;
        s.ball_skills = avg_i({s.int_r(), s.pbu_r()});
        return true;
    }
    if (c == "spin" || c == "dead_leg" || c == "jump_cut" || c == "hurdle" || c == "stop_and_go") {
        auto r = [&](int v) { return v < 0 ? s.elusiveness : v; };
        const int sp = r(s.spin), dl = r(s.dead_leg), jc = r(s.jump_cut), hu = r(s.hurdle), sg = r(s.stop_go);
        s.spin = sp, s.dead_leg = dl, s.jump_cut = jc, s.hurdle = hu, s.stop_go = sg;
        (c == "spin" ? s.spin : c == "dead_leg" ? s.dead_leg : c == "jump_cut" ? s.jump_cut : c == "hurdle" ? s.hurdle : s.stop_go) = d;
        s.elusiveness = avg_i({s.spin, s.dead_leg, s.jump_cut, s.hurdle, s.stop_go});
        return true;
    }
    if (c == "trucking") {
        s.trucking = s.leg_drive = d;
        return true;
    }
    return false;
}

bool set_blocker(LinemanRatings& l, const std::string& c, int d)
{
    static const std::map<std::string, int LinemanRatings::*> direct = {
        {"strength", &LinemanRatings::strength}, {"run_block_footwork", &LinemanRatings::run_footwork},
        {"run_block_technique", &LinemanRatings::run_technique}, {"run_block_power", &LinemanRatings::run_power}, {"balance", &LinemanRatings::balance},
        {"anticipation", &LinemanRatings::anticipation}, {"pre_snap", &LinemanRatings::presnap}, {"pursuit", &LinemanRatings::pursuit},
        {"speed", &LinemanRatings::speed}, {"acceleration", &LinemanRatings::acceleration}, {"agility", &LinemanRatings::agility},
        {"change_of_direction", &LinemanRatings::change_of_direction}, {"pass_block_power", &LinemanRatings::power_moves},
        {"anchor", &LinemanRatings::anchor}, {"lead_block", &LinemanRatings::lead_block}, {"scheme_discipline", &LinemanRatings::scheme}};
    if (const auto it = direct.find(c); it != direct.end()) {
        l.*(it->second) = d;
        return true;
    }
    if (c == "pass_block_footwork" || c == "pass_block_technique") {
        (c == "pass_block_footwork" ? l.footwork : l.technique) = d;
        l.finesse_moves = avg_i({l.footwork, l.technique});
        return true;
    }
    return false;
}

bool set_rusher(LinemanRatings& l, const std::string& c, int d)
{
    static const std::map<std::string, int LinemanRatings::*> direct = {
        {"strength", &LinemanRatings::strength}, {"get_off", &LinemanRatings::footwork}, {"balance", &LinemanRatings::balance},
        {"play_recognition", &LinemanRatings::anticipation}, {"pursuit", &LinemanRatings::pursuit}, {"speed", &LinemanRatings::speed},
        {"acceleration", &LinemanRatings::acceleration}, {"agility", &LinemanRatings::agility}, {"change_of_direction", &LinemanRatings::change_of_direction},
        {"power_rush", &LinemanRatings::power_moves}, {"anchor", &LinemanRatings::anchor}, {"jumping_reach", &LinemanRatings::jumping_reach},
        {"speed_rush", &LinemanRatings::speed_rush}, {"double_teams", &LinemanRatings::double_teams}, {"scheme_discipline", &LinemanRatings::scheme}};
    if (const auto it = direct.find(c); it != direct.end()) {
        l.*(it->second) = d;
        return true;
    }
    if (c == "technique_rush") {
        l.technique = l.finesse_moves = d;
        return true;
    }
    return false;
}

bool set_qb(QbRatings& q, const std::string& c, int d)
{
    // The four mental ratings move decisions (their mean) a quarter of their change; the accuracies move accuracy.
    auto mental = [&](int QbRatings::*f) {
        const int old = q.*f >= 0 ? q.*f : q.decisions;
        q.*f = d;
        q.decisions = std::clamp(q.decisions + int(std::lround((d - old) / 4.0)), 1, 99);
    };
    if (c == "arm_strength") q.arm = d;
    else if (c == "short_accuracy" || c == "medium_accuracy" || c == "deep_accuracy") {
        const int s = q.acc_short_r(), m = q.acc_medium_r(), dp = q.acc_deep_r();
        q.acc_short = s, q.acc_medium = m, q.acc_deep = dp;
        (c == "short_accuracy" ? q.acc_short : c == "medium_accuracy" ? q.acc_medium : q.acc_deep) = d;
        q.accuracy = avg_i({q.acc_short, q.acc_medium, q.acc_deep});
    } else if (c == "pocket_presence") q.pocket = d;
    else if (c == "pre_snap") mental(&QbRatings::presnap);
    else if (c == "coverage_recognition" || c == "play_recognition") mental(&QbRatings::recognition);
    else if (c == "progressions") mental(&QbRatings::progressions);
    else if (c == "anticipation") mental(&QbRatings::anticipation);
    else if (c == "throw_under_pressure") q.under_pressure = d;
    else if (c == "release_speed") q.release_speed = d;
    else if (c == "throw_on_run") q.on_run = d;
    else if (c == "play_fake") q.play_fake = d;
    else if (c == "break_sack") q.break_sack = d;
    else if (c == "acceleration") q.acceleration = d;
    else if (c == "agility") q.agility = d;
    else if (c == "change_of_direction") q.change_of_direction = d;
    else return false;
    return true;
}

// The pass-only and run-only card ratings (read on those plays; the rest on every snap he's on the field).
bool pass_card(const std::string& c)
{
    static const std::set<std::string> p = {"catching", "short_routes", "medium_routes", "deep_routes", "release", "catch_in_traffic", "hand_fighting",
                                            "spectacular_catch", "ball_tracking", "finding_space", "coverage_recognition", "pass_block_footwork",
                                            "pass_block_technique", "pass_block_power", "man_coverage", "zone_coverage", "press", "coverage_footwork",
                                            "flip_hips", "route_squeeze", "pass_breakups", "interceptions", "speed_rush", "technique_rush", "get_off",
                                            "power_rush", "short_accuracy", "medium_accuracy", "deep_accuracy", "arm_strength", "progressions",
                                            "throw_under_pressure", "pocket_presence", "release_speed", "throw_on_run", "break_sack", "play_fake",
                                            "jumping_reach"};
    return p.count(c) > 0;
}
bool run_card(const std::string& c)
{
    static const std::set<std::string> r = {"run_block_footwork", "run_block_technique", "run_block_power", "lead_block", "vision", "double_teams"};
    return r.count(c) > 0;
}

// The base package's linebacker plays (defender slot 2 is backers[0]): the package called Base, or left Auto against
// heavy personnel (a tight end or fullback more: 12, 13, 21, 22).
bool base_lb(const PassSetup& s)
{
    return s.package == DefPackage::Base || (s.package == DefPackage::Auto && (s.personnel == 12 || s.personnel == 13 || s.personnel == 21 || s.personnel == 22));
}

bool g_paired_real = false; // --realistic (below)

// A sim slot: which kind of player, how to reach him in a snap's setup, and on which snaps he's on the field.
enum class Kind { Skill, Defender, Blocker, Rusher, Qb };
struct Slot {
    const char* name;
    Kind kind;
    RowSide side;
    std::function<void*(PassSetup&)> at; // the ratings (nullptr: not on this snap)
    std::function<bool(const PassSetup&)> on;
};

bool apply(const Slot& sl, PassSetup& s, const std::string& c, int d)
{
    void* p = sl.at(s);
    if (!p) return false;
    switch (sl.kind) {
    case Kind::Skill: return set_skill(*static_cast<SkillRatings*>(p), c, d, false);
    case Kind::Defender: return set_skill(*static_cast<SkillRatings*>(p), c, d, true);
    case Kind::Blocker: return set_blocker(*static_cast<LinemanRatings*>(p), c, d);
    case Kind::Rusher: return set_rusher(*static_cast<LinemanRatings*>(p), c, d);
    case Kind::Qb: return set_qb(*static_cast<QbRatings*>(p), c, d);
    }
    return false;
}

const std::vector<Slot>& slots()
{
    const auto O = RowSide::Offense, D = RowSide::Defense;
    auto always = [](const PassSetup&) { return true; };
    static const std::vector<Slot> v = {
        {"QB", Kind::Qb, O, [](PassSetup& s) -> void* { return &s.qb; }, always},
        {"back", Kind::Skill, O, [](PassSetup& s) -> void* { return &s.receivers[4]; }, always},
        {"outside WR", Kind::Skill, O, [](PassSetup& s) -> void* { return &s.receivers[std::size_t(x_slot(s))]; }, always},
        {"slot WR", Kind::Skill, O, [](PassSetup& s) -> void* { return &s.receivers[std::size_t(s.te_side > 0 ? 2 : 1)]; }, always},
        {"TE (catching)", Kind::Skill, O, [](PassSetup& s) -> void* { const int k = te_slot(s); return k >= 0 ? &s.receivers[std::size_t(k)] : nullptr; },
         [](const PassSetup& s) { return te_slot(s) >= 0; }},
        {"TE (blocking)", Kind::Blocker, O, [](PassSetup& s) -> void* { return &s.te_block; }, [](const PassSetup& s) { return s.personnel >= 11; }},
        {"fullback", Kind::Blocker, O, [](PassSetup& s) -> void* { return &s.fb_block; },
         [](const PassSetup& s) { return s.personnel == 21 || s.personnel == 22; }},
        {"left tackle", Kind::Blocker, O, [](PassSetup& s) -> void* { return &s.line[0]; }, always},
        {"left guard", Kind::Blocker, O, [](PassSetup& s) -> void* { return &s.line[1]; }, always},
        {"centre", Kind::Blocker, O, [](PassSetup& s) -> void* { return &s.line[2]; }, always},
        {"defensive tackle", Kind::Rusher, D, [](PassSetup& s) -> void* { return &s.rush[1]; }, always},
        {"edge", Kind::Rusher, D, [](PassSetup& s) -> void* { return &s.rush[0]; }, always},
        {"Mike", Kind::Defender, D, [](PassSetup& s) -> void* { return &s.defenders[4]; }, always},
        {"base linebacker", Kind::Defender, D, [](PassSetup& s) -> void* { return base_lb(s) ? &s.backers[0] : nullptr; },
         [](const PassSetup& s) { return base_lb(s); }},
        {"outside CB", Kind::Defender, D, [](PassSetup& s) -> void* { return &s.defenders[0]; }, always},
        {"nickel CB", Kind::Defender, D, [](PassSetup& s) -> void* { return base_lb(s) ? nullptr : &s.defenders[2]; },
         [](const PassSetup& s) { return !base_lb(s); }},
        {"deep safety", Kind::Defender, D, [](PassSetup& s) -> void* { return &s.defenders[5]; }, always},
        {"box safety", Kind::Defender, D, [](PassSetup& s) -> void* { return &s.defenders[6]; }, always},
    };
    return v;
}

// Every card rating the roles on a slot weight (the report maps roles to slots; it reads the same list).
const std::vector<std::pair<std::string, std::vector<std::string>>>& slot_cards()
{
    static const std::vector<std::pair<std::string, std::vector<std::string>>> v = {
        {"QB", {"short_accuracy", "medium_accuracy", "deep_accuracy", "arm_strength", "progressions", "throw_under_pressure", "pocket_presence",
                "anticipation", "release_speed", "throw_on_run", "play_recognition", "pre_snap", "break_sack", "play_fake", "acceleration", "agility"}},
        {"back", {"acceleration", "vision", "speed", "agility", "change_of_direction", "balance", "ball_security", "break_tackle", "trucking", "stiff_arm",
                  "spin", "dead_leg", "jump_cut", "stop_and_go", "hurdle", "catching", "short_routes", "anticipation", "play_recognition",
                  "finding_space"}},
        {"outside WR", {"speed", "catching", "release", "hand_fighting", "deep_routes", "medium_routes", "short_routes", "ball_tracking", "acceleration",
                        "catch_in_traffic", "spectacular_catch", "jumping_reach", "anticipation", "finding_space", "agility", "change_of_direction",
                        "vision", "ball_security", "blocking_in_space"}},
        {"slot WR", {"short_routes", "catching", "finding_space", "agility", "change_of_direction", "acceleration", "medium_routes", "catch_in_traffic",
                     "speed", "release", "vision", "play_recognition", "ball_security", "deep_routes"}},
        {"TE (catching)", {"catching", "catch_in_traffic", "short_routes", "medium_routes", "finding_space", "release", "speed", "acceleration",
                           "jumping_reach", "spectacular_catch", "deep_routes", "hand_fighting", "blocking_in_space"}},
        {"TE (blocking)", {"run_block_power", "run_block_technique", "run_block_footwork", "pass_block_power", "pass_block_technique", "strength",
                           "lead_block"}},
        {"fullback", {"lead_block", "run_block_power", "strength", "run_block_technique", "pass_block_power", "pass_block_technique"}},
        {"left tackle", {"pass_block_technique", "pass_block_footwork", "pass_block_power", "run_block_power", "run_block_technique", "strength", "balance",
                         "run_block_footwork", "agility", "anticipation", "anchor"}},
        {"left guard", {"run_block_power", "run_block_technique", "pass_block_power", "pass_block_technique", "strength", "run_block_footwork",
                        "pass_block_footwork", "balance", "anticipation", "anchor"}},
        {"centre", {"pre_snap", "run_block_technique", "pass_block_technique", "run_block_power", "run_block_footwork", "pass_block_power",
                    "pass_block_footwork", "strength", "anticipation", "anchor"}},
        {"defensive tackle", {"anchor", "double_teams", "strength", "power_rush", "get_off", "technique_rush", "acceleration", "play_recognition",
                              "pursuit", "speed_rush", "speed"}},
        {"edge", {"speed_rush", "get_off", "technique_rush", "acceleration", "power_rush", "speed", "pursuit", "agility", "strength", "anchor",
                  "play_recognition", "jumping_reach"}},
        {"Mike", {"tackling", "play_recognition", "block_shedding", "pursuit", "pre_snap", "zone_coverage", "speed", "anticipation", "hit_power",
                  "acceleration", "man_coverage", "coverage_footwork", "change_of_direction", "pass_breakups"}},
        {"base linebacker", {"tackling", "pursuit", "block_shedding", "zone_coverage", "play_recognition", "speed", "man_coverage", "hit_power",
                             "acceleration", "change_of_direction"}},
        {"outside CB", {"man_coverage", "flip_hips", "speed", "press", "route_squeeze", "zone_coverage", "pass_breakups", "acceleration", "interceptions",
                        "jumping_reach", "anticipation", "ball_tracking", "tackling"}},
        {"nickel CB", {"coverage_footwork", "man_coverage", "zone_coverage", "change_of_direction", "agility", "acceleration", "tackling", "pass_breakups",
                       "play_recognition", "speed"}},
        {"deep safety", {"zone_coverage", "speed", "play_recognition", "anticipation", "interceptions", "pass_breakups", "pursuit", "tackling",
                         "flip_hips", "route_squeeze", "man_coverage", "coverage_footwork", "pre_snap"}},
        {"box safety", {"tackling", "block_shedding", "pursuit", "play_recognition", "hit_power", "zone_coverage", "man_coverage", "speed",
                        "coverage_footwork", "change_of_direction"}},
    };
    return v;
}

// --realistic (Rob 2026-12-02): every slot at its position's level for the ratings management sends as they are -
// speed, balance, strength, a skill player's jumping reach and his weight (data/players/positions.json's group means;
// the movement ratings already come as 75 for an average man at his position). Each card rating is then dosed 10
// either side of its position's level (reported per 20).
struct Level {
    int speed, balance, strength, jump;
    Scalar kg;
};
const std::map<std::string, Level>& levels()
{
    static const std::map<std::string, Level> m = {
        {"QB", {68, 70, 65, 60, Scalar(101)}}, {"RB", {89, 83, 70, 74, Scalar(97)}},  {"FB", {72, 80, 82, 60, Scalar(111)}},
        {"WR", {90, 75, 60, 82, Scalar(91)}},  {"TE", {78, 78, 76, 74, Scalar(114)}}, {"OL", {55, 80, 88, 45, Scalar(0)}},
        {"DL", {64, 80, 88, 58, Scalar(0)}},   {"Edge", {80, 78, 80, 70, Scalar(0)}}, {"LB", {80, 78, 76, 70, Scalar(108)}},
        {"CB", {91, 75, 58, 82, Scalar(88)}},  {"S", {87, 76, 68, 78, Scalar(93)}}};
    return m;
}
const char* slot_group(const std::string& slot)
{
    if (slot == "QB") return "QB";
    if (slot == "back") return "RB";
    if (slot == "outside WR" || slot == "slot WR") return "WR";
    if (slot == "TE (catching)" || slot == "TE (blocking)") return "TE";
    if (slot == "fullback") return "FB";
    if (slot == "left tackle" || slot == "left guard" || slot == "centre") return "OL";
    if (slot == "defensive tackle") return "DL";
    if (slot == "edge") return "Edge";
    if (slot == "Mike" || slot == "base linebacker") return "LB";
    if (slot == "outside CB" || slot == "nickel CB") return "CB";
    return "S";
}
int centre(const Slot& sl, const std::string& c)
{
    if (!g_paired_real) return 75;
    const Level& lv = levels().at(slot_group(sl.name));
    if (c == "speed") return lv.speed;
    if (c == "balance") return lv.balance;
    if (c == "strength") return lv.strength;
    if (c == "jumping_reach" && (sl.kind == Kind::Skill || sl.kind == Kind::Defender)) return lv.jump; // (a rusher's is against his position)
    return 75;
}
// The dose 55 / 75 / 95 as this slot's value: 55 / 75 / 95 flat, or (realistic) its centre -10 / 0 / +10.
int dosed(const Slot& sl, const std::string& c, int d) { return g_paired_real ? std::clamp(centre(sl, c) + (d - 75) / 2, 1, 99) : d; }

// A team at its positions' levels (--realistic).
void realistic(Team& t)
{
    auto skill = [](SkillRatings& r, const char* g) {
        const Level& lv = levels().at(g);
        r.speed = lv.speed;
        r.balance = lv.balance;
        r.jumping_reach = lv.jump;
        r.weight = lv.kg;
    };
    auto line = [](LinemanRatings& r, const char* g) {
        const Level& lv = levels().at(g);
        r.speed = lv.speed;
        r.balance = lv.balance;
        r.strength = lv.strength;
    };
    for (int k = 0; k < 4; ++k) skill(t.receivers[std::size_t(k)], "WR");
    skill(t.receivers[4], "RB");
    skill(t.tight_end, "TE");
    for (int k : {0, 1, 2}) skill(t.defenders[std::size_t(k)], "CB");
    for (int k : {3, 5, 6}) skill(t.defenders[std::size_t(k)], "S");
    skill(t.defenders[4], "LB");
    for (SkillRatings& b : t.backers) skill(b, "LB");
    for (LinemanRatings& l : t.line) line(l, "OL");
    line(t.rush[0], "Edge");
    line(t.rush[3], "Edge");
    line(t.rush[1], "DL");
    line(t.rush[2], "DL");
    line(t.te_block, "TE");
    line(t.fb_block, "FB");
}

std::vector<Row> card_rows()
{
    std::vector<Row> v;
    auto yds = [](const PassReport& r) { return double(r.yards); };
    for (const Slot& sl : slots()) {
        const auto it = std::find_if(slot_cards().begin(), slot_cards().end(), [&](const auto& p) { return p.first == sl.name; });
        if (it == slot_cards().end()) continue;
        for (const std::string& c : it->second) {
            // Only card ratings management sends to the sim for this kind of player.
            PassSetup probe;
            probe.personnel = 11;
            if (sl.name == std::string("base linebacker")) probe.personnel = 12;
            if (!apply(sl, probe, c, 60)) continue;
            const bool pass = pass_card(c), run = run_card(c);
            const Slot* slp = &sl;
            v.push_back({keep(c), sl.name, "yards", sl.side, 1, [slp, c](PassSetup& s, int d) { apply(*slp, s, c, dosed(*slp, c, d)); },
                         [slp, pass, run](const PassSetup& s, const PassReport&, const PassReport&) {
                             return slp->on(s) && (!pass || dropback(s)) && (!run || designed_run(s));
                         },
                         yds});
        }
    }
    // Whole positions: every slot of it, all its card ratings at the dose.
    struct Group {
        const char* name;
        std::vector<std::string> slots;
    };
    static const std::vector<Group> groups = {{"QB", {"QB"}}, {"RB", {"back"}}, {"WR", {"outside WR", "slot WR"}}, {"TE", {"TE (catching)", "TE (blocking)"}},
                                              {"OL", {"left tackle", "left guard", "centre"}}, {"DL", {"defensive tackle"}}, {"Edge", {"edge"}},
                                              {"LB", {"Mike", "base linebacker"}}, {"CB", {"outside CB", "nickel CB"}}, {"S", {"deep safety", "box safety"}}};
    for (const Group& g : groups) {
        std::vector<std::string> gs = g.slots;
        v.push_back({keep(std::string("position, all of it: ") + g.name), keep(g.name), "yards",
                     std::string(g.name) == "DL" || std::string(g.name) == "Edge" || std::string(g.name) == "LB" || std::string(g.name) == "CB" ||
                             std::string(g.name) == "S"
                         ? RowSide::Defense
                         : RowSide::Offense,
                     1,
                     [gs](PassSetup& s, int d) {
                         for (const Slot& sl : slots()) {
                             if (std::find(gs.begin(), gs.end(), sl.name) == gs.end()) continue;
                             const auto it = std::find_if(slot_cards().begin(), slot_cards().end(), [&](const auto& p) { return p.first == sl.name; });
                             for (const std::string& c : it->second) apply(sl, s, c, dosed(sl, c, d));
                         }
                     },
                     [](const PassSetup&, const PassReport&, const PassReport&) { return true; }, yds});
    }
    return v;
}

} // namespace

std::string g_paired_only; // --pairedonly TEXT: only the rows whose rating holds TEXT
int g_paired_min = 2000;    // --pairedmin N: no row stops before N plays (stopping early on a lucky run inflates it)
bool g_paired_overall = false; // --overall: #92's card (every card rating a role weights, by slot; every row runs the cap)
void g_paired_set_real() { g_paired_real = true; } // --realistic

// tune --paired GAMES [--cap PLAYS] [--pairedonly TEXT]: the library from GAMES even-team games (fast mode); each row
// replays it (and again with fresh random numbers, up to the cap) until |t| >= 3. Writes docs/tuning-paired.txt.
int run_paired(int games, int cap)
{
    using clock = std::chrono::steady_clock;
    const auto t0 = clock::now();
    // The library and the expected-points table.
    std::vector<std::vector<State>> per(static_cast<std::size_t>(games));
    std::vector<std::vector<PlayRecord>> recs(static_cast<std::size_t>(games));
    par_for_p(games, [&](int g) {
        GameSetup gs;
        gs.teams[0].name = "Home";
        gs.teams[1].name = "Away";
        for (Team& t : gs.teams) t.qb.arm = t.qb.accuracy = t.qb.decisions = t.qb.pocket = 75;
        if (g_paired_real)
            for (Team& t : gs.teams) realistic(t);
        gs.seed = 116000ULL + std::uint64_t(g) * 7919ULL;
        gs.fast.on = true;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const GameState before = game.state();
            const PassSetup s = game.setup_for_next();
            if (game.over() || !game.pending()) continue;
            const GameState& now = game.state();
            State st;
            st.s = s;
            st.down = now.down;
            st.distance = now.distance;
            st.yardline = now.yardline;
            (void)before;
            per[std::size_t(g)].push_back(st);
            game.apply(PassPlay(s).run());
        }
        recs[std::size_t(g)] = game.plays();
    });
    EpTable ep;
    std::vector<State> lib;
    for (int g = 0; g < games; ++g) {
        add_game(ep, recs[std::size_t(g)]);
        for (State& s : per[std::size_t(g)]) lib.push_back(std::move(s));
    }
    per.clear();
    recs.clear();
    const double team_games = 2.0 * games;
    std::string out;
    char buf[1024];
    std::snprintf(buf, sizeof buf,
                  "Paired-play rating-effect test (#116): %zu snaps from %d even-team games (fast mode); expected points from those\n"
                  "games (1st and 10 at the 25: %.2f, at midfield %.2f, at their 20: %.2f). Each row replays his plays with the rating\n"
                  "at 55, 75 and 95 (same random numbers), until |t| >= 3 or %d plays. effect = expected points a play, 95 against\n"
                  "75 (+ is the right way); t its t; pts/g = effect x his plays a game; slope = the 75-55 step against the 95-75 step\n"
                  "(1 straight, under 1 flattening at the top).\n\n"
                  "%-40s %-12s %7s %8s %6s %8s %7s %-11s %7s %7s  %s\n",
                  lib.size(), games, ep.at(1, 10, 25), ep.at(1, 10, 50), ep.at(1, 10, 80), cap, "rating", "player", "plays/g", "effect", "t",
                  "pts/g", "slope", "his stat", "at 75", "at 95", "verdict");
    out += buf;
    std::fputs(buf, stdout);
    std::vector<Row> rs = g_paired_overall ? card_rows() : rows();
    if (g_paired_overall) g_paired_min = cap; // the same plays for every row: no early stop
    std::string csv = "slot,card,plays_per_game,effect,se,t,pts_per_game,slope\n";
    if (!g_paired_only.empty())
        std::erase_if(rs, [](const Row& r) { return std::string(r.rating).find(g_paired_only) == std::string::npos; });
    int clear = 0, flat = 0, wrong = 0, unread = 0;
    const int batch = 4000;
    for (const Row& row : rs) {
        Acc hi, lo;
        double eligible = 0, seen = 0;
        for (int start = 0; start < cap; start += batch) {
            const int nb = std::min(batch, cap - start);
            std::vector<std::array<double, 7>> res(static_cast<std::size_t>(nb));
            par_for_p(nb, [&](int i) {
                const std::size_t idx = std::size_t(start + i);
                const State& st = lib[idx % lib.size()];
                const std::uint64_t pass = idx / lib.size(); // a second pass round the library: fresh random numbers
                PassSetup s[3] = {st.s, st.s, st.s};
                const int dose[3] = {55, 75, 95};
                PassReport r[3];
                for (int k = 0; k < 3; ++k) {
                    s[k].seed = st.s.seed ^ (pass * 0x9E3779B97F4A7C15ULL);
                    row.set(s[k], dose[k]);
                    r[k] = PassPlay(s[k]).run();
                }
                auto& o = res[std::size_t(i)];
                o.fill(-1e9);
                const bool cnt_hi = row.plays(st.s, r[1], r[2]), cnt_lo = row.plays(st.s, r[1], r[0]);
                const double e0 = ep_after(ep, st, r[0]), e1 = ep_after(ep, st, r[1]), e2 = ep_after(ep, st, r[2]);
                if (cnt_hi) {
                    o[0] = (e2 - e1) * (row.side == RowSide::Offense ? 1 : -1); // + = good for his side
                    o[1] = row.stat(r[2]);
                    o[2] = row.stat(r[1]);
                }
                if (cnt_lo) o[3] = (e1 - e0) * (row.side == RowSide::Offense ? 1 : -1);
                o[4] = cnt_hi ? 1 : 0;
                o[5] = 1;
            });
            for (const auto& o : res) {
                seen += o[5];
                if (o[4] > 0) {
                    eligible += 1;
                    hi.add(o[0]);
                    hi.st_d += o[1];
                    hi.st_b += o[2];
                }
                if (o[3] > -1e8) lo.add(o[3]);
            }
            const double se = hi.se();
            if (hi.n >= g_paired_min && se > 0 && std::abs(hi.mean() / se) >= 3) break;
        }
        // His plays a game: the counted share of the library's snaps x the snaps a team-game.
        const double per_game = seen > 0 ? eligible / seen * double(lib.size()) / team_games : 0;
        const double per20 = g_paired_real ? 2.0 : 1.0; // (realistic: dosed +-10, reported per 20)
        const double eff = per20 * hi.mean(), se = per20 * hi.se(), t = se > 0 ? eff / se : 0;
        const double slope = std::abs(lo.mean()) > 1e-9 ? hi.mean() / lo.mean() : 0;
        const bool identical = hi.s2 == 0 && lo.s2 == 0;
        char verdict[160];
        if (identical) std::snprintf(verdict, sizeof verdict, "not read (identical runs)");
        else if (t >= 3) std::snprintf(verdict, sizeof verdict, "moves");
        else if (t <= -3) std::snprintf(verdict, sizeof verdict, "WRONG WAY");
        else std::snprintf(verdict, sizeof verdict, "unclear: under %.3f pts a game", 3 * se * per_game);
        clear += t >= 3;
        wrong += t <= -3;
        flat += !(t >= 3) && !(t <= -3) && !identical;
        unread += identical;
        std::snprintf(buf, sizeof buf, "%-40s %-12s %7.1f %+8.4f %6.1f %+8.3f %7.2f %-11s %7.3f %7.3f  %s (%.0f plays)\n", row.rating, row.who, per_game, eff, t, eff * per_game,
                      slope, row.stat_name, hi.n ? hi.st_b / hi.n : 0, hi.n ? hi.st_d / hi.n : 0, verdict, hi.n);
        out += buf;
        std::fputs(buf, stdout);
        std::fflush(stdout);
        std::snprintf(buf, sizeof buf, "%s,\"%s\",%.2f,%.6f,%.6f,%.2f,%.4f,%.3f\n", row.who, row.rating, per_game, eff, se, t, eff * per_game, slope);
        csv += buf;
    }
    std::snprintf(buf, sizeof buf, "\n%zu rows: %d move, %d unclear, %d the wrong way, %d not read on a play. (%.0f s)\n", rs.size(), clear, flat, wrong, unread,
                  std::chrono::duration<double>(clock::now() - t0).count());
    out += buf;
    std::fputs(buf, stdout);
    if (g_paired_overall) {
        if (FILE* f = std::fopen(g_paired_real ? "docs/tuning-overall-real.csv" : "docs/tuning-overall.csv", "w")) {
            std::fputs(csv.c_str(), f);
            std::fclose(f);
        }
        if (FILE* f = std::fopen(g_paired_real ? "docs/tuning-overall-real.txt" : "docs/tuning-overall.txt", "w")) {
            std::fputs(out.c_str(), f);
            std::fclose(f);
        }
    } else if (g_paired_only.empty())
        if (FILE* f = std::fopen("docs/tuning-paired.txt", "w")) {
            std::fputs(out.c_str(), f);
            std::fclose(f);
        }
    return 0;
}
