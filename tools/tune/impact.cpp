// Position impact grid (proposal #34, approved 2026-11-20; its recommended answers to
// questions 1-7 are the working assumptions). One depth-chart slot of one team is raised (or
// lowered) to a target role overall; everyone else stays even. The same seeds are played with and
// without the change, so the difference is the slot.
//
// The slot-setter: a role's overall is the weighted mean of its ratings (positions.json role
// weights), so setting every sim rating the role weighs - through the management-to-sim map in
// docs/handoffs/sim-integration-notes.md section 2 - to the target puts the role overall on the
// target. Ratings the role doesn't weigh stay at 75. The sim keeps fewer ratings than management
// (several management ratings feed one sim field), so the map is listed per slot in the report.
//
// Writes docs/reports/position-impact.md, docs/reports/position-impact.json and
// data/players/position-values.json (value per slot, QB = 1; status "final" only once every #34
// watch item passes - management reads it only then, #34 Q8).
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/drill.h"
#include "footballsim/game.h"
#include "footballsim/kickplay.h"
#include "footballsim/passplay.h"
#include "footballsim/version.h"

using namespace fsim;

namespace {

template <class F> void par_for(int n, F f)
{
    std::atomic<int> next{0};
    std::vector<std::thread> pool;
    const int nt = std::max(1, std::min(int(std::thread::hardware_concurrency()), n));
    for (int k = 0; k < nt; ++k)
        pool.emplace_back([&] {
            for (int i = next++; i < n; i = next++) f(i);
        });
    for (std::thread& t : pool) t.join();
}

struct Slot {
    const char* id;      // the value table's key
    const char* label;   // what it is in the sim
    const char* role;    // positions.json role whose weights set it
    const char* fields;  // the sim ratings set to the target (the role's weighted ratings, mapped)
    bool headline;       // proposal #34: headline cells first
    std::function<void(Team&, int)> set;
};

void skill(SkillRatings& r, int v, std::initializer_list<int SkillRatings::*> f)
{
    for (auto m : f) r.*m = v;
}
void line(LinemanRatings& r, int v, std::initializer_list<int LinemanRatings::*> f)
{
    for (auto m : f) r.*m = v;
}

using S = SkillRatings;
using L = LinemanRatings;

// Position profiles (#34 round 4; backlog #57): the physical ratings a slot gets at a level. Each row:
// the slot, which rating, its value at 60 and at 99 (sourced: docs/research/position-profiles-and-pressure.md);
// at 75 it keeps the even team's own value, and the other levels sit on straight lines between.
struct Profile {
    const char* slot;
    std::function<int&(Team&)> field;
    int at60, at99;
};
const std::vector<Profile>& position_profiles();

void apply_profile(const std::string& id, Team& t, int lv)
{
    static Team base{}; // the defaults (the even team changes only the QB)
    for (const Profile& p : position_profiles()) {
        if (id != p.slot) continue;
        const int b = p.field(base);
        const double x = lv >= 75 ? b + (lv - 75) / 24.0 * (p.at99 - b) : b - (75 - lv) / 15.0 * (b - p.at60);
        p.field(t) = int(std::lround(x));
    }
}

// The speed profiles (#34 round 4; backlog #57's first numbers). From the combine 40s by tier in
// docs/research/position-profiles-and-pressure.md A3 (elite ~ the prospect mean less 1 SD, average starter,
// backup ~ the prospect mean): his sim top speed moves by v x (the 40's gap) / (the average 40 - 0.9 s),
// at 0.02 m/s a point (skill players 7.8 + 2 x speed, linemen 5.5 + 2 x speed). The 99 level is the elite
// tier, the 60 level the backup tier; skills still go to the level. Strength, the QB, the kickers and the
// special teamers keep the level (no sourced tiers).
const std::vector<Profile>& position_profiles()
{
    auto rec = [](int k) { return [k](Team& t) -> int& { return t.receivers[std::size_t(k)].speed; }; };
    auto def = [](int k) { return [k](Team& t) -> int& { return t.defenders[std::size_t(k)].speed; }; };
    auto ol = [](int k) { return [k](Team& t) -> int& { return t.line[std::size_t(k)].speed; }; };
    auto dl = [](int k) { return [k](Team& t) -> int& { return t.rush[std::size_t(k)].speed; }; };
    static const std::vector<Profile> p = {
        {"WR1", rec(0), 70, 92},  {"WR2", rec(3), 70, 92},  {"SLOT", rec(1), 70, 92},          // WR 4.35 / 4.48 / 4.52
        {"TE", [](Team& t) -> int& { return t.tight_end.speed; }, 63, 82},                       // TE 4.60 / 4.70 / 4.76
        {"HB", rec(4), 63, 84},                                                                  // RB 4.42 / 4.49 / 4.58
        {"CB1", def(0), 72, 85},  {"CB2", def(1), 72, 85},  {"NICKEL", def(2), 72, 85},        // CB 4.40 / 4.48 / 4.50
        {"S1", def(5), 71, 87},   {"S2", def(6), 71, 87},                                      // S 4.45 / 4.54 / 4.57
        {"MIKE", def(4), 68, 92},                                                                // LB 4.56 / 4.70 / 4.76
        {"SAMWILL", [](Team& t) -> int& { return t.backers[0].speed; }, 63, 87},
        {"LT", ol(0), 45, 64},    {"RT", ol(4), 45, 64},                                       // OT 5.06 / 5.25 / 5.32
        {"LG", ol(1), 73, 91},    {"C", ol(2), 73, 91},     {"RG", ol(3), 73, 91},            // OG / C 5.10 / 5.30 / 5.33
        {"DT", dl(1), 72, 86},    {"DT2", dl(2), 72, 86},                                      // DT 4.93 / 5.06 / 5.10
        {"LE", dl(0), 78, 97},    {"RE", dl(3), 78, 97},                                       // EDGE 4.60 / 4.75 / 4.80
    };
    return p;
}

// The bench back (#34 round 4, Rob: the back's replacement test against a real bench back): skills at
// 68 (the sim's backups are 7 under) and the backup tier's speed.
constexpr int kBenchBackLevel = 68, kBenchBackSpeed = 63;

std::vector<Slot> slots()
{
    const auto ol = [](int k) {
        return [k](Team& t, int v) { line(t.line[std::size_t(k)], v, {&L::strength, &L::footwork, &L::technique, &L::balance, &L::anticipation, &L::speed, &L::power_moves, &L::anchor}); };
    };
    const char* ol_fields = "strength, footwork, technique, balance, anticipation, speed, power_moves, anchor (pass_block_power)";
    const auto end = [](int k) {
        return [k](Team& t, int v) { line(t.rush[std::size_t(k)], v, {&L::finesse_moves, &L::footwork, &L::technique, &L::speed, &L::power_moves, &L::strength, &L::pursuit}); };
    };
    const auto dt = [](int k) {
        return [k](Team& t, int v) {
            line(t.rush[std::size_t(k)], v, {&L::power_moves, &L::strength, &L::footwork, &L::technique, &L::finesse_moves, &L::speed, &L::anticipation, &L::pursuit, &L::anchor});
        };
    };
    const auto wr = [](int k) {
        return [k](Team& t, int v) { skill(t.receivers[std::size_t(k)], v, {&S::speed, &S::hands, &S::route_running, &S::release, &S::ball_tracking, &S::ball_skills, &S::anticipation}); };
    };
    const auto cb = [](int k) {
        return [k](Team& t, int v) { skill(t.defenders[std::size_t(k)], v, {&S::man_coverage, &S::press, &S::speed, &S::ball_skills, &S::anticipation, &S::tackling}); };
    };
    const auto deep = [](int k) {
        return [k](Team& t, int v) {
            skill(t.defenders[std::size_t(k)], v, {&S::speed, &S::play_recognition, &S::anticipation, &S::ball_skills, &S::pursuit, &S::tackling, &S::man_coverage});
        };
    };
    std::vector<Slot> v = {
        {"QB", "QB", "QB", "arm, accuracy, decisions, pocket (every QB rating the sim keeps)", true, [](Team& t, int v) { t.qb.arm = t.qb.accuracy = t.qb.decisions = t.qb.pocket = v; }},
        {"LT", "line 0 (left tackle)", "LT", ol_fields, true, ol(0)},
        {"RT", "line 4 (right tackle)", "RT", ol_fields, true, ol(4)},
        {"LG", "line 1 (left guard)", "LG", ol_fields, true, ol(1)},
        {"C", "line 2 (centre)", "C", ol_fields, true, ol(2)},
        {"RG", "line 3 (right guard)", "RG", ol_fields, false, ol(3)},
        {"WR1", "receiver 0 (outside, boundary)", "Boundary", "speed, hands, route_running, release, ball_tracking, ball_skills, anticipation", true, wr(0)},
        {"WR2", "receiver 3 (outside, boundary)", "Boundary", "speed, hands, route_running, release, ball_tracking, ball_skills, anticipation", false, wr(3)},
        {"SLOT", "receiver 1 (the left slot receiver; the tight end takes his spot when he lines up left)", "Slot",
         "route_running, hands, speed, anticipation, elusiveness, release, play_recognition, ball_security", false,
         [](Team& t, int v) {
             skill(t.receivers[1], v, {&S::route_running, &S::hands, &S::speed, &S::anticipation, &S::elusiveness, &S::release, &S::play_recognition, &S::ball_security});
         }},
        {"TE", "the tight end (Team::tight_end, and te_block for his blocking)", "Inline",
         "route_running, hands, speed, release, ball_skills, anticipation; blocking strength, technique, footwork, anticipation", true,
         [](Team& t, int v) {
             skill(t.tight_end, v, {&S::route_running, &S::hands, &S::speed, &S::release, &S::ball_skills, &S::anticipation});
             line(t.te_block, v, {&L::strength, &L::technique, &L::footwork, &L::anticipation});
         }},
        {"HB", "receiver 4 (the back)", "HB", "speed, elusiveness, balance, ball_security, break_tackle, trucking, vision, hands, anticipation, route_running", true,
         [](Team& t, int v) {
             skill(t.receivers[4], v,
                   {&S::speed, &S::elusiveness, &S::balance, &S::ball_security, &S::break_tackle, &S::trucking, &S::vision, &S::hands, &S::anticipation, &S::route_running});
         }},
        {"FB", "the fullback's blocking (fb_block; 21 personnel only)", "Fullback", "strength, technique, footwork, anticipation", false,
         [](Team& t, int v) { line(t.fb_block, v, {&L::strength, &L::technique, &L::footwork, &L::anticipation}); }},
        {"LE", "rush 0 (left end)", "Edge", "finesse_moves, footwork (get_off), technique, speed, power_moves, strength, pursuit", true, end(0)},
        {"RE", "rush 3 (right end)", "Edge", "finesse_moves, footwork (get_off), technique, speed, power_moves, strength, pursuit", true, end(3)},
        {"DT", "rush 1 (tackle / nose)", "DT", "power_moves, strength, footwork, technique, finesse_moves, speed, anticipation, pursuit, anchor", true, dt(1)},
        {"DT2", "rush 2 (tackle / nose)", "DT", "power_moves, strength, footwork, technique, finesse_moves, speed, anticipation, pursuit, anchor", false, dt(2)},
        {"MIKE", "defender 4 (Mike)", "MIKE", "tackling, play_recognition, block_shedding, pursuit, speed, anticipation, hit_power", true,
         [](Team& t, int v) {
             skill(t.defenders[4], v, {&S::tackling, &S::play_recognition, &S::block_shedding, &S::pursuit, &S::speed, &S::anticipation, &S::hit_power});
         }},
        {"SAMWILL", "backer 0 (Sam / Will, base package only)", "WILL", "pursuit, tackling, speed, play_recognition, man_coverage, block_shedding", false,
         [](Team& t, int v) { skill(t.backers[0], v, {&S::pursuit, &S::tackling, &S::speed, &S::play_recognition, &S::man_coverage, &S::block_shedding}); }},
        {"CB1", "defender 0 (outside corner)", "Outside", "man_coverage, press, speed, ball_skills, anticipation, tackling", true, cb(0)},
        {"CB2", "defender 1 (outside corner)", "Outside", "man_coverage, press, speed, ball_skills, anticipation, tackling", false, cb(1)},
        {"NICKEL", "defender 2 (nickel)", "Nickel", "man_coverage, speed, anticipation, play_recognition, tackling, ball_skills", false,
         [](Team& t, int v) { skill(t.defenders[2], v, {&S::man_coverage, &S::speed, &S::anticipation, &S::play_recognition, &S::tackling, &S::ball_skills}); }},
        {"S1", "defender 5 (safety, mostly single-high)", "Single high", "speed, play_recognition, anticipation, ball_skills, pursuit, tackling, man_coverage", true, deep(5)},
        {"S2", "defender 6 (safety, mostly box)", "Box", "tackling, block_shedding, pursuit, play_recognition, hit_power, speed, man_coverage", false,
         [](Team& t, int v) {
             skill(t.defenders[6], v, {&S::tackling, &S::block_shedding, &S::pursuit, &S::play_recognition, &S::hit_power, &S::speed, &S::man_coverage});
         }},
        {"K", "the kicker", "K", "power, accuracy", true, [](Team& t, int v) { t.kicker.power = t.kicker.accuracy = v; }},
        {"P", "the punter", "P", "power, accuracy, hang", true, [](Team& t, int v) { t.punter.power = t.punter.accuracy = t.punter.hang = v; }},
        {"RET", "the returner", "Returner", "speed, elusiveness, vision, ball_security", false,
         [](Team& t, int v) { skill(t.returner, v, {&S::speed, &S::elusiveness, &S::vision, &S::ball_security}); }},
        // Special-teams units (backlog #48): one core special teamer each; the default depth chart puts
        // him where his ratings fit (a 99 gunner covers kickoffs too; at 60 he may drop off a unit).
        {"GUNNER", "special teams 0 (a gunner's ratings)", "Gunner", "speed, tackling, block_shedding, pursuit", false,
         [](Team& t, int v) { skill(t.st_core[0], v, {&S::speed, &S::tackling, &S::block_shedding, &S::pursuit}); }},
        {"STCOV", "special teams 1 (a coverer's ratings)", "Coverage", "tackling, pursuit, block_shedding, speed", false,
         [](Team& t, int v) { skill(t.st_core[1], v, {&S::tackling, &S::pursuit, &S::block_shedding, &S::speed}); }},
        {"STBLK", "special teams 2 (a return blocker's ratings)", "Return blocker", "blocking, speed, block_shedding", false,
         [](Team& t, int v) { skill(t.st_core[2], v, {&S::blocking, &S::speed, &S::block_shedding}); }},
        // The special teams coordinator (a staff line, 0-100 with 50 average): level v -> 50 + 2 x (v - 75)
        // (60 -> 20, 90 -> 80, 99 -> 98).
        {"STC", "the special teams coordinator (CoachingContext::st_coach)", "ST coordinator", "st_coach = 50 + 2 x (level - 75)", false,
         [](Team& t, int v) { t.coaching.st_coach = std::clamp(50 + 2 * (v - 75), 0, 100); }},
    };
    // Position profiles (#34 round 4, Rob 2026-11-21; backlog #57): a slot's skills go to the level, its
    // physical ratings only to its position's profile - see position_profiles().
    for (Slot& s : v) {
        auto inner = s.set;
        const std::string id = s.id;
        s.set = [inner, id](Team& t, int lv) {
            inner(t, lv);
            apply_profile(id, t, lv);
        };
    }
    return v;
}

// The even team: the tuner's even team with the QB's three ratings at 75 too (the sim's default QB is 80).
Team even_team(const char* name)
{
    Team t;
    t.name = name;
    t.qb.arm = t.qb.accuracy = t.qb.decisions = t.qb.pocket = 75;
    return t;
}

struct GameRow {
    double margin = 0, win = 0;                                   // the test team's
    double pf = 0, pa = 0, sacks_allowed = 0, sacks_made = 0;     // points for / against, sacks
    double ypa = 0, ypc = 0, comp = 0, opp_ypa = 0, opp_ypc = 0;  // per game ratios
    double to = 0, opp_to = 0;                                    // turnovers
    double opp_comp = 0, fg_made = 0, fg_miss = 0, punt_net = 0, kr_start = 0, opp_punt_net = 0; // the rating-effect check's measures (#89)
    double pump_fooled = 0;                                       // #98: seconds a pump fooled its biters (this offence, a game)
    double injuries = 0;                                          // #93: the test team's in-game injuries
};

GameRow play_game(std::uint64_t seed, int test_team, bool fast, const std::function<void(Team&)>& mod)
{
    GameSetup gs;
    gs.teams[0] = even_team("Home");
    gs.teams[1] = even_team("Away");
    if (mod) mod(gs.teams[std::size_t(test_team)]);
    gs.seed = seed;
    gs.fast.on = fast;
    Game game(gs);
    game.play_all();
    const int a = test_team, b = 1 - test_team;
    const TeamStats& sa = game.stats()[std::size_t(a)];
    const TeamStats& sb = game.stats()[std::size_t(b)];
    GameRow r;
    r.pf = game.state().score[std::size_t(a)];
    r.pa = game.state().score[std::size_t(b)];
    r.margin = r.pf - r.pa;
    r.win = r.margin > 0 ? 1 : r.margin == 0 ? 0.5 : 0;
    r.sacks_allowed = sa.sacks;
    r.sacks_made = sb.sacks;
    r.ypa = sa.pass_att ? double(sa.pass_yards) / sa.pass_att : 0;
    r.ypc = sa.rush_att ? double(sa.rush_yards) / sa.rush_att : 0;
    r.comp = sa.pass_att ? double(sa.completions) / sa.pass_att : 0;
    r.opp_ypa = sb.pass_att ? double(sb.pass_yards) / sb.pass_att : 0;
    r.opp_ypc = sb.rush_att ? double(sb.rush_yards) / sb.rush_att : 0;
    r.to = sa.interceptions + sa.fumbles_lost;
    r.opp_to = sb.interceptions + sb.fumbles_lost;
    r.opp_comp = sb.pass_att ? double(sb.completions) / sb.pass_att : 0;
    r.fg_made = sa.fg_made;
    r.fg_miss = sa.fg_att - sa.fg_made;
    r.punt_net = sa.punts ? double(sa.punt_net_sum) / sa.punts : 0;
    r.kr_start = sa.kick_returns ? double(sa.kick_return_start_sum) / sa.kick_returns : 0;
    r.opp_punt_net = sb.punts ? double(sb.punt_net_sum) / sb.punts : 0;
    r.pump_fooled = sa.pump_bites ? double(sa.pump_fooled) / sa.pump_bites : 0;
    r.injuries = sa.injuries;
    return r;
}

std::vector<GameRow> run(int games, bool fast, const std::function<void(Team&)>& mod)
{
    std::vector<GameRow> out(static_cast<std::size_t>(games));
    par_for(games, [&](int g) {
        // The test team alternates home and away; seeds shared by every cell (paired).
        out[std::size_t(g)] = play_game(41000ULL + std::uint64_t(g) * 7919ULL, g & 1, fast, mod);
    });
    return out;
}

struct Cell {
    double margin = 0, se = 0, win = 0;
    GameRow avg; // averages of the test team's rows
};

Cell compare(const std::vector<GameRow>& base, const std::vector<GameRow>& test)
{
    const std::size_t n = std::min(base.size(), test.size());
    double s = 0, s2 = 0;
    Cell c;
    for (std::size_t g = 0; g < n; ++g) {
        const double d = test[g].margin - base[g].margin;
        s += d;
        s2 += d * d;
        const GameRow& t = test[g];
        c.win += t.win;
        c.avg.pf += t.pf;
        c.avg.pa += t.pa;
        c.avg.sacks_allowed += t.sacks_allowed;
        c.avg.sacks_made += t.sacks_made;
        c.avg.ypa += t.ypa;
        c.avg.ypc += t.ypc;
        c.avg.comp += t.comp;
        c.avg.opp_ypa += t.opp_ypa;
        c.avg.opp_ypc += t.opp_ypc;
        c.avg.to += t.to;
        c.avg.opp_to += t.opp_to;
    }
    const double N = double(n);
    c.margin = s / N;
    c.se = std::sqrt(std::max(0.0, (s2 - s * s / N) / (N - 1)) / N);
    c.win /= N;
    for (double* p : {&c.avg.pf, &c.avg.pa, &c.avg.sacks_allowed, &c.avg.sacks_made, &c.avg.ypa, &c.avg.ypc, &c.avg.comp, &c.avg.opp_ypa, &c.avg.opp_ypc, &c.avg.to,
                      &c.avg.opp_to})
        *p /= N;
    return c;
}

} // namespace

// games: per cell; levels: target role overalls; headline_only: the headline cells; full_check: a
// few cells also in full mode.
int run_impact(int games, bool headline_only, int full_check_games, bool fast)
{
    using clock = std::chrono::steady_clock;
    const auto t0 = clock::now();
    const int levels[3] = {60, 90, 99};
    const auto all = slots();
    std::vector<const Slot*> grid;
    for (const Slot& s : all)
        if (s.headline) grid.push_back(&s);
    if (!headline_only)
        for (const Slot& s : all)
            if (!s.headline) grid.push_back(&s);

    std::printf("Position impact (#34): %d games a cell, %s, paired seeds; %zu slots x 3 levels\n", games, fast ? "fast mode" : "the full engine",
                grid.size());
    const std::vector<GameRow> base = run(games, fast, nullptr);
    Cell base_cell = compare(base, base);
    std::printf("baseline (even teams): test team %.2f - %.2f, wins %.1f%%\n", base_cell.avg.pf, base_cell.avg.pa, 100 * base_cell.win);
    std::fflush(stdout);

    struct Result {
        const Slot* slot;
        Cell cell[3];
    };
    std::vector<Result> res;
    for (const Slot* s : grid) {
        Result r{s, {}};
        for (int l = 0; l < 3; ++l) {
            const int v = levels[l];
            r.cell[l] = compare(base, run(games, fast, [&](Team& t) { s->set(t, v); }));
        }
        std::printf("%-8s 60: %+6.2f (%.2f)   90: %+6.2f (%.2f)   99: %+6.2f (%.2f)\n", s->id, r.cell[0].margin, r.cell[0].se, r.cell[1].margin, r.cell[1].se,
                    r.cell[2].margin, r.cell[2].se);
        std::fflush(stdout);
        res.push_back(r);
    }

    // The bench back (#34 round 4): one more cell - the back at a real bench back's profile.
    Cell bench_back;
    bool have_bench = false;
    for (const Slot* s : grid) {
        if (std::string(s->id) != "HB") continue;
        bench_back = compare(base, run(games, fast, [&](Team& t) {
            s->set(t, kBenchBackLevel);
            t.receivers[4].speed = kBenchBackSpeed;
        }));
        have_bench = true;
        std::printf("HB bench back (skills %d, speed %d): %+6.2f (%.2f)\n", kBenchBackLevel, kBenchBackSpeed, bench_back.margin, bench_back.se);
        std::fflush(stdout);
    }

    // Spot checks in the full engine (proposal: fast mode's values must match within the error).
    struct Spot {
        const char* id;
        int level;
        double fast, fast_se, full, full_se;
    };
    std::vector<Spot> spots;
    if (full_check_games > 0) {
        const std::vector<GameRow> fbase = run(full_check_games, !fast, nullptr);
        for (const char* id : {"QB", "LT", "LE", "CB1", "HB"}) {
            for (const Result& r : res) {
                if (std::string(r.slot->id) != id) continue;
                const Cell c = compare(fbase, run(full_check_games, !fast, [&](Team& t) { r.slot->set(t, 99); }));
                spots.push_back({id, 99, r.cell[2].margin, r.cell[2].se, c.margin, c.se});
                std::printf("other-engine check %-4s 99: this run %+6.2f (%.2f), the other engine %+6.2f (%.2f)\n", id, r.cell[2].margin, r.cell[2].se,
                            c.margin, c.se);
                std::fflush(stdout);
            }
        }
    }

    // Value per rating point, per slot: the mean of the 75 -> 90 and 75 -> 99 margins per point raised;
    // the weak-link cost: the 75 -> 60 margin per point lowered. Normalised so QB = 1.
    auto per_point = [](const Result& r) { return 0.5 * (r.cell[1].margin / 15.0 + r.cell[2].margin / 24.0); };
    double qb = 1;
    for (const Result& r : res)
        if (std::string(r.slot->id) == "QB") qb = per_point(r);
    const double secs = std::chrono::duration<double>(clock::now() - t0).count();

    // #34 section 4's watch items, judged on the 99 margins (order, not size). A missing slot (a
    // headline-only run) fails its item.
    auto m99 = [&](const char* id) {
        for (const Result& r : res)
            if (std::string(r.slot->id) == id) return r.cell[2].margin;
        return std::nan("");
    };
    auto mean2 = [&](const char* a, const char* b) { return 0.5 * (m99(a) + m99(b)); };
    auto m60 = [&](const char* id) {
        for (const Result& r : res)
            if (std::string(r.slot->id) == id) return r.cell[0].margin;
        return std::nan("");
    };
    std::string also; // reported, not judged (#34 addendum 2): the Sam / Will and the fullback
    struct Watch {
        std::string item, result;
        bool pass;
        bool judged = true; // false: reported, not part of the values' readiness (Rob's call)
    };
    std::vector<Watch> watch;
    {
        char buf[256];
        const double q = m99("QB");
        double other = -1e9;
        const char* who = "";
        for (const Result& r : res)
            if (std::string(r.slot->id) != "QB" && r.cell[2].margin > other) {
                other = r.cell[2].margin;
                who = r.slot->id;
            }
        std::snprintf(buf, sizeof buf, "QB %+.2f; the next, %s, %+.2f (half the QB: %+.2f)", q, who, other, 0.5 * q);
        watch.push_back({"QB has the largest effect, no other slot within half of him", buf, other < 0.5 * q});
        const double tk = mean2("LT", "RT"), gd = mean2("LG", "RG");
        std::snprintf(buf, sizeof buf, "tackles %+.2f / %+.2f (mean %+.2f), guards %+.2f / %+.2f (mean %+.2f)", m99("LT"), m99("RT"), tk, m99("LG"), m99("RG"), gd);
        watch.push_back({"A 99 tackle above a 99 guard", buf, tk > gd});
        // The back (Rob 2026-11-21, replacing "a 99 back below a 99 WR"): small in the middle, big at the top -
        // well below the QB (under half of him), an average back close to replacement (within a point a game
        // of the bench back's cell, round 4: a real bench back's profile), a 99 back clearly more (over a
        // point, about 3 standard errors). Back against WR: reported, the data decides.
        const double hb = m99("HB"), wr = mean2("WR1", "WR2"), rep = have_bench ? bench_back.margin : std::nan("");
        std::snprintf(buf, sizeof buf, "back %+.2f at 99 (half the QB %+.2f); an average back over the bench back (skills %d, speed %d) %+.2f; outside receivers' mean %+.2f",
                      hb, 0.5 * q, kBenchBackLevel, kBenchBackSpeed, -rep, wr);
        watch.push_back({"RB small in the middle, big at the top: well below the QB, average near replacement, 99 clearly more", buf,
                         hb < 0.5 * q && -rep < 1.0 && hb > 1.0});
        const double edge = mean2("LE", "RE"), cb = mean2("CB1", "CB2"), idl = mean2("DT", "DT2"), lb = m99("MIKE");
        std::snprintf(buf, sizeof buf, "ends %+.2f; defensive tackles %+.2f, Mike %+.2f (means)", edge, idl, lb);
        watch.push_back({"Edge above interior DL and LB", buf, edge > idl && edge > lb});
        // Rob 2026-11-21: the corners against the Mike is accepted as within the noise - reported.
        std::snprintf(buf, sizeof buf, "outside corners %+.2f; defensive tackles %+.2f, Mike %+.2f (means)", cb, idl, lb);
        watch.push_back({"CB above interior DL and LB (reported: Rob accepted the miss against the Mike)", buf, cb > idl && cb > lb, false});
        double ol = 1e9;
        for (const char* id : {"LT", "LG", "C", "RG", "RT"}) ol = std::min(ol, m99(id));
        std::snprintf(buf, sizeof buf, "kicker %+.2f, punter %+.2f; the lowest starting lineman %+.2f", m99("K"), m99("P"), ol);
        watch.push_back({"A 99 kicker below every starting OL slot (reported: Rob, leave it)", buf, m99("K") < ol && m99("P") < ol, false});
        // #34 addendum (Rob 2026-11-20): a 99 tight end clearly beats a 60 one - by more than a point a
        // game (about 2.3 standard errors of the difference).
        std::snprintf(buf, sizeof buf, "tight end %+.2f at 99, %+.2f at 60 (gap %.2f)", m99("TE"), m60("TE"), m99("TE") - m60("TE"));
        watch.push_back({"A 99 TE clearly beats a 60 TE", buf, m99("TE") - m60("TE") > 1.0});
        std::snprintf(buf, sizeof buf, "Sam / Will (base package) %+.2f at 99, %+.2f at 60; fullback %+.2f at 99, %+.2f at 60", m99("SAMWILL"),
                      m60("SAMWILL"), m99("FB"), m60("FB"));
        also = buf;
    }
    bool all_pass = true;
    for (const Watch& w : watch) all_pass = all_pass && (w.pass || !w.judged);

    char date[32];
    const std::time_t now = std::time(nullptr);
    std::strftime(date, sizeof date, "%Y-%m-%d", std::localtime(&now));

    // ---- JSON table -------------------------------------------------------------------------
    if (FILE* f = std::fopen("docs/reports/position-impact.json", "w")) {
        std::fprintf(f, all_pass ? "{\n  \"status\": \"final - every #34 watch item passes\",\n" : "{\n  \"status\": \"pending - #34 watch items not all passing\",\n");
        std::fprintf(f, "  \"date\": \"%s\",\n  \"sim_version\": \"%s\",\n  \"games_per_cell\": %d,\n",
                     date, version(), games);
        std::fprintf(f, "  \"mode\": \"%s\",\n  \"baseline\": \"both teams even (every role 75)\",\n  \"slots\": [\n", fast ? "fast" : "full");
        for (std::size_t i = 0; i < res.size(); ++i) {
            const Result& r = res[i];
            std::fprintf(f, "    {\"id\": \"%s\", \"sim_slot\": \"%s\", \"role\": \"%s\", \"value_per_point\": %.5f, \"value_vs_qb\": %.3f, \"levels\": {", r.slot->id,
                         r.slot->label, r.slot->role, per_point(r), qb != 0 ? per_point(r) / qb : 0.0);
            for (int l = 0; l < 3; ++l) {
                const Cell& c = r.cell[l];
                std::fprintf(f, "%s\"%d\": {\"margin\": %.3f, \"se\": %.3f, \"win\": %.4f, \"points_for\": %.2f, \"points_against\": %.2f, \"sacks_allowed\": %.3f, "
                                "\"sacks_made\": %.3f, \"ypa\": %.3f, \"ypc\": %.3f, \"completion\": %.4f, \"opp_ypa\": %.3f, \"opp_ypc\": %.3f, \"turnovers\": %.3f, "
                                "\"takeaways\": %.3f}",
                             l ? ", " : "", levels[l], c.margin, c.se, c.win, c.avg.pf, c.avg.pa, c.avg.sacks_allowed, c.avg.sacks_made, c.avg.ypa, c.avg.ypc, c.avg.comp,
                             c.avg.opp_ypa, c.avg.opp_ypc, c.avg.to, c.avg.opp_to);
            }
            std::fprintf(f, "}}%s\n", i + 1 < res.size() ? "," : "");
        }
        std::fprintf(f, "  ]\n}\n");
        std::fclose(f);
    }

    // ---- Position values (#34 Q8: management reads it only once every watch item passes) -----
    if (FILE* f = std::fopen("data/players/position-values.json", "w")) {
        std::fprintf(f, "{\n  // How much each slot's rating is worth on the field, per rating point, from the sim's position\n");
        std::fprintf(f, "  // impact grid (docs/reports/position-impact.md), QB = 1. Proposal #34 (approved 2026-11-20).\n");
        std::fprintf(f, "  // value: the mean of the 75 -> 90 and 75 -> 99 point margins per point raised; weakLink: the\n");
        std::fprintf(f, "  // 75 -> 60 margin per point lowered (also QB = 1 scale). Management reads this file only when\n");
        std::fprintf(f, "  // status is \"final\" (every #34 watch item passes; #34 Q8).\n");
        std::fprintf(f, all_pass ? "  \"status\": \"final\",\n" : "  \"status\": \"pending\",\n");
        std::fprintf(f, "  \"watchItems\": {");
        for (std::size_t i = 0; i < watch.size(); ++i) std::fprintf(f, "%s\"%s\": %s", i ? ", " : "", watch[i].item.c_str(), watch[i].pass ? "true" : "false");
        std::fprintf(f, "},\n");
        std::fprintf(f, "  \"engine\": \"%s\",\n  \"date\": \"%s\",\n  \"simVersion\": \"%s\",\n  \"gamesPerCell\": %d,\n  \"slots\": {\n", fast ? "fast" : "full", date, version(), games);
        for (std::size_t i = 0; i < res.size(); ++i) {
            const Result& r = res[i];
            const double weak = qb != 0 ? (-r.cell[0].margin / 15.0) / qb : 0;
            std::fprintf(f, "    \"%s\": { \"role\": \"%s\", \"value\": %.3f, \"weakLink\": %.3f }%s\n", r.slot->id, r.slot->role, qb != 0 ? per_point(r) / qb : 0.0, weak,
                         i + 1 < res.size() ? "," : "");
        }
        std::fprintf(f, "  }\n}\n");
        std::fclose(f);
    }

    // ---- The report ---------------------------------------------------------------------------
    std::vector<const Result*> order;
    for (const Result& r : res) order.push_back(&r);
    std::stable_sort(order.begin(), order.end(), [&](const Result* a, const Result* b) { return per_point(*a) > per_point(*b); });
    // Hand-written findings from the "<!-- findings -->" marker on survive a re-run.
    std::string kept;
    if (FILE* in = std::fopen("docs/reports/position-impact.md", "r")) {
        char buf[4096];
        std::size_t n;
        while ((n = std::fread(buf, 1, sizeof buf, in)) > 0) kept.append(buf, n);
        std::fclose(in);
        const std::size_t at = kept.find("<!-- findings -->");
        kept = at == std::string::npos ? std::string() : kept.substr(at);
    }
    if (FILE* f = std::fopen("docs/reports/position-impact.md", "w")) {
        std::fprintf(f, "# Position impact\n\n");
        std::fprintf(f, "_Generated %s by `tune --impact` (sim %s). Proposal #34, approved 2026-11-20. Management reads the values\n", date, version());
        std::fprintf(f, "(data/players/position-values.json) only once every judged watch item below passes (#34 Q8; the kicker and the corners are reported only, Rob 2026-11-21): **%s**._\n\n",
                     all_pass ? "they all pass - the values are final" : "not all pass yet - the values are pending");
        std::fprintf(f, "**Watch items** (#34 section 4; the 99 margins, judged on order):\n\n| Item | Result | Passes |\n|---|---|---|\n");
        for (const Watch& w : watch) std::fprintf(f, "| %s | %s | %s |\n", w.item.c_str(), w.result.c_str(), w.pass ? "yes" : "**no**");
        std::fprintf(f, "\nAlso reported (not judged): %s.\n\n", also.c_str());
        std::fprintf(f, "**Method.** Two even teams (every role 75; the sim's default QB of 80 set to 75 for this). One slot of the test team is set to\n");
        std::fprintf(f, "60, 90 or 99 and the same %d seeds are played with and without it, in %s, the test team home in\n", games,
                     fast ? "fast mode (rulebook section 29)" : "the full engine (not fast mode: section 29's line calibration blunts the line's ratings)");
        std::fprintf(f, "half and away in half. **Margin** = the test team's points margin with the change minus without it, per game, with its\n");
        std::fprintf(f, "standard error. **Value a point** = the mean of the 90 and 99 margins per rating point raised; the table below is sorted by it\n");
        std::fprintf(f, "and normalised so QB = 1. Run time %.0f s on %u threads.\n\n", secs, std::thread::hardware_concurrency());
        std::fprintf(f, "| Slot | Sim slot | Value a point (QB = 1) | 60 | 90 | 99 | Win %% at 99 |\n|---|---|---|---|---|---|---|\n");
        for (const Result* r : order) {
            std::fprintf(f, "| %s | %s | %.2f | %+.2f (%.2f) | %+.2f (%.2f) | %+.2f (%.2f) | %.1f |\n", r->slot->id, r->slot->label, qb != 0 ? per_point(*r) / qb : 0.0,
                         r->cell[0].margin, r->cell[0].se, r->cell[1].margin, r->cell[1].se, r->cell[2].margin, r->cell[2].se, 100 * r->cell[2].win);
        }
        std::fprintf(f, "\n**The slot's own effect at 99** (the test team's per-game averages; baseline: %.2f points for, %.2f against, %.2f sacks allowed,\n",
                     base_cell.avg.pf, base_cell.avg.pa, base_cell.avg.sacks_allowed);
        std::fprintf(f, "%.2f sacks made, %.2f yards an attempt, %.2f a carry, completion %.1f%%, opponents %.2f an attempt and %.2f a carry, %.2f turnovers, %.2f\n",
                     base_cell.avg.sacks_made, base_cell.avg.ypa, base_cell.avg.ypc, 100 * base_cell.avg.comp, base_cell.avg.opp_ypa, base_cell.avg.opp_ypc, base_cell.avg.to,
                     base_cell.avg.opp_to);
        std::fprintf(f, "takeaways):\n\n| Slot | Points for | Points against | Sacks allowed | Sacks made | Yd/att | Yd/carry | Comp %% | Opp yd/att | Opp yd/carry | Turnovers | Takeaways |\n");
        std::fprintf(f, "|---|---|---|---|---|---|---|---|---|---|---|---|\n");
        for (const Result* r : order) {
            const GameRow& a = r->cell[2].avg;
            std::fprintf(f, "| %s | %.2f | %.2f | %.2f | %.2f | %.2f | %.2f | %.1f | %.2f | %.2f | %.2f | %.2f |\n", r->slot->id, a.pf, a.pa, a.sacks_allowed, a.sacks_made,
                         a.ypa, a.ypc, 100 * a.comp, a.opp_ypa, a.opp_ypc, a.to, a.opp_to);
        }
        if (!spots.empty()) {
            std::fprintf(f, fast ? "\n**Fast mode against the full engine** (99, %d games a cell in the full engine):\n\n| Slot | Fast | Full |\n|---|---|---|\n"
                                 : "\n**The full engine against fast mode** (99, %d games a cell in fast mode):\n\n| Slot | Full | Fast |\n|---|---|---|\n",
                         full_check_games);
            for (const Spot& s : spots) std::fprintf(f, "| %s | %+.2f (%.2f) | %+.2f (%.2f) |\n", s.id, s.fast, s.fast_se, s.full, s.full_se);
        }
        std::fprintf(f, "\n**The slot-setter** (role weights from positions.json, mapped onto the sim's ratings by docs/handoffs/sim-integration-notes.md\n");
        std::fprintf(f, "section 2; every rating listed is set to the target, the rest stay 75):\n\n| Slot | Role | Sim ratings set |\n|---|---|---|\n");
        for (const Result& r : res) std::fprintf(f, "| %s | %s | %s |\n", r.slot->id, r.slot->role, r.slot->fields);
        std::fprintf(f, "\n%s", kept.empty() ? "<!-- findings -->\n## Findings\n\n(to be written)\n" : kept.c_str());
        std::fclose(f);
    }
    std::printf("wrote docs/reports/position-impact.md, docs/reports/position-impact.json, data/players/position-values.json (%.0f s)\n", secs);
    return 0;
}

// The grid's slots plus the single-rating probes (not in the grid), for --probe and --qbstats.
std::vector<Slot> probe_slots()
{
    std::vector<Slot> all = slots();
    // Single-rating probes (not in the grid): one QB rating at a time.
    all.push_back({"QBacc", "QB accuracy", "QB", "accuracy", false, [](Team& t, int v) { t.qb.accuracy = v; }});
    all.push_back({"QBdec", "QB decisions", "QB", "decisions", false, [](Team& t, int v) { t.qb.decisions = v; }});
    all.push_back({"QBarm", "QB arm", "QB", "arm", false, [](Team& t, int v) { t.qb.arm = v; }});
    all.push_back({"QBpkt", "QB pocket presence", "QB", "pocket", false, [](Team& t, int v) { t.qb.pocket = v; }});
    // The split QB ratings (QB realism step 3), one at a time; the others stay 75. QBdec above moves
    // every mental rating (the splits follow decisions until supplied); QBjud is decisions alone.
    const auto mental75 = [](Team& t) { t.qb.presnap = t.qb.recognition = t.qb.progressions = t.qb.anticipation = 75; };
    const auto acc75 = [](Team& t) { t.qb.acc_short = t.qb.acc_medium = t.qb.acc_deep = 75; };
    all.push_back({"QBjud", "", "", "", false, [=](Team& t, int v) { mental75(t); t.qb.decisions = v; }});
    all.push_back({"QBpre", "", "", "", false, [](Team& t, int v) { t.qb.presnap = v; }});
    all.push_back({"QBrec", "", "", "", false, [](Team& t, int v) { t.qb.recognition = v; }});
    all.push_back({"QBprog", "", "", "", false, [](Team& t, int v) { t.qb.progressions = v; }});
    all.push_back({"QBant", "", "", "", false, [](Team& t, int v) { t.qb.anticipation = v; }});
    all.push_back({"QBaccS", "", "", "", false, [=](Team& t, int v) { acc75(t); t.qb.acc_short = v; }});
    all.push_back({"QBaccM", "", "", "", false, [=](Team& t, int v) { acc75(t); t.qb.acc_medium = v; }});
    all.push_back({"QBaccD", "", "", "", false, [=](Team& t, int v) { acc75(t); t.qb.acc_deep = v; }});
    // The back, one group at a time (#34 step 3).
    all.push_back({"HBspd", "", "", "", false, [](Team& t, int v) { t.receivers[4].speed = v; }});
    all.push_back({"HBelu", "", "", "", false, [](Team& t, int v) { t.receivers[4].elusiveness = v; }});
    all.push_back({"HBpow", "", "", "", false, [](Team& t, int v) { t.receivers[4].break_tackle = t.receivers[4].trucking = t.receivers[4].balance = v; }});
    all.push_back({"HBvis", "", "", "", false, [](Team& t, int v) { t.receivers[4].vision = v; }});
    all.push_back({"HBrec", "", "", "", false, [](Team& t, int v) { t.receivers[4].hands = t.receivers[4].route_running = t.receivers[4].anticipation = v; }});
    all.push_back({"HBsec", "", "", "", false, [](Team& t, int v) { t.receivers[4].ball_security = v; }});
    // The tight end's two halves (#34 round 3).
    all.push_back({"TErec", "", "", "", false, [](Team& t, int v) { t.tight_end.route_running = t.tight_end.hands = t.tight_end.speed = t.tight_end.release = t.tight_end.ball_skills = t.tight_end.anticipation = v; }});
    all.push_back({"TEblk", "", "", "", false, [](Team& t, int v) { t.te_block.strength = t.te_block.technique = t.te_block.footwork = t.te_block.anticipation = v; }});
    all.push_back({"TEspd", "", "", "", false, [](Team& t, int v) { t.tight_end.speed = v; }});
    // The left end, one rating at a time (#34 step 4).
    all.push_back({"LEspd", "", "", "", false, [](Team& t, int v) { t.rush[0].speed = v; }});
    all.push_back({"LEfin", "", "", "", false, [](Team& t, int v) { t.rush[0].finesse_moves = v; }});
    all.push_back({"LEpow", "", "", "", false, [](Team& t, int v) { t.rush[0].power_moves = v; }});
    all.push_back({"LEtec", "", "", "", false, [](Team& t, int v) { t.rush[0].technique = v; }});
    all.push_back({"LEstr", "", "", "", false, [](Team& t, int v) { t.rush[0].strength = v; }});
    all.push_back({"LEfoot", "", "", "", false, [](Team& t, int v) { t.rush[0].footwork = v; }});
    // The QB's tendencies (#74), set on 1..20 and converted (tendency_100).
    all.push_back({"QBagg", "", "", "", false, [](Team& t, int v) { t.qb.aggression = tendency_100(v); }});
    all.push_back({"QBdeep", "", "", "", false, [](Team& t, int v) { t.qb.throws_deep = tendency_100(v); }});
    all.push_back({"QBscr", "", "", "", false, [](Team& t, int v) { t.qb.scramble = tendency_100(v); }});
    all.push_back({"QBaway", "", "", "", false, [](Team& t, int v) { t.qb.throw_away = tendency_100(v); }});
    // The defence's tendencies (#74, tendencies step 3), the whole unit at once, on 1..20. In --qbstats a
    // DEF / DL slot counts the away offence (playing against the set defence).
    all.push_back({"DEFhawk", "", "", "", false, [](Team& t, int v) {
                       for (SkillRatings& r : t.defenders) r.ball_hawk = tendency_100(v);
                       for (SkillRatings& r : t.backers) r.ball_hawk = tendency_100(v);
                   }});
    all.push_back({"DEFhit", "", "", "", false, [](Team& t, int v) {
                       for (SkillRatings& r : t.defenders) r.hit_or_wrap = tendency_100(v);
                       for (SkillRatings& r : t.backers) r.hit_or_wrap = tendency_100(v);
                   }});
    all.push_back({"DEFgap", "", "", "", false, [](Team& t, int v) {
                       for (SkillRatings& r : t.defenders) r.shoots_gaps = tendency_100(v);
                       for (SkillRatings& r : t.backers) r.shoots_gaps = tendency_100(v);
                   }});
    all.push_back({"DEFagg", "", "", "", false, [](Team& t, int v) {
                       for (SkillRatings& r : t.defenders) r.aggression = tendency_100(v);
                       for (SkillRatings& r : t.backers) r.aggression = tendency_100(v);
                   }});
    all.push_back({"DLsack", "", "", "", false, [](Team& t, int v) {
                       for (LinemanRatings& r : t.rush) r.goes_for_sack = tendency_100(v);
                   }});
    // Carriers, receivers and returners (#74, tendencies step 4), on 1..20.
    all.push_back({"RBseek", "", "", "", false, [](Team& t, int v) { t.receivers[4].seeks_contact = tendency_100(v); }});
    all.push_back({"RBbounce", "", "", "", false, [](Team& t, int v) { t.receivers[4].bounce = tendency_100(v); }});
    all.push_back({"RBpat", "", "", "", false, [](Team& t, int v) { t.receivers[4].patience = tendency_100(v); }});
    all.push_back({"WRseek", "", "", "", false, [](Team& t, int v) {
                       for (int i = 0; i < 4; ++i) t.receivers[std::size_t(i)].seeks_contact = tendency_100(v);
                       t.tight_end.seeks_contact = tendency_100(v);
                   }});
    all.push_back({"WRmid", "", "", "", false, [](Team& t, int v) {
                       for (int i = 0; i < 4; ++i) t.receivers[std::size_t(i)].over_middle = tendency_100(v);
                       t.tight_end.over_middle = tendency_100(v);
                   }});
    all.push_back({"QBseek", "", "", "", false, [](Team& t, int v) { t.qb.seeks_contact = tendency_100(v); }});
    all.push_back({"KRfair", "", "", "", false, [](Team& t, int v) { t.returner.fair_catch = tendency_100(v); }});
    // The game plan's dials (#74 A5, tendencies step 5): the level is 10 + the dial (7 = -3, 13 = +3).
    all.push_back({"PLANqb", "", "", "", false, [](Team& t, int v) { t.plan.qb = v - 10; }});
    all.push_back({"DEFplan", "", "", "", false, [](Team& t, int v) { t.plan.defence = v - 10; }});
    all.push_back({"PLANcar", "", "", "", false, [](Team& t, int v) { t.plan.carriers = v - 10; }});
    all.push_back({"PLANret", "", "", "", false, [](Team& t, int v) { t.plan.returners = v - 10; }});
    return all;
}

// A quick probe for the fix pass: the named slots (comma-separated ids, plus the single-rating
// probes in probe_slots) at the given levels, printing the margin and the test team's stats. Writes nothing.
int run_probe(int games, const char* ids, const char* lvls, bool fast)
{
    const std::vector<Slot> all = probe_slots();
    std::vector<int> levels;
    for (const char* p = lvls; *p;) {
        levels.push_back(std::atoi(p));
        while (*p && *p != ',') ++p;
        if (*p) ++p;
    }
    const std::vector<GameRow> base = run(games, fast, nullptr);
    const Cell b = compare(base, base);
    std::printf("probe: %d games, %s; base pf %.2f comp %.3f ypa %.2f ypc %.2f sacks %.2f to %.2f | opp ypa %.2f ypc %.2f\n", games,
                fast ? "fast" : "full", b.avg.pf, b.avg.comp, b.avg.ypa, b.avg.ypc, b.avg.sacks_allowed, b.avg.to, b.avg.opp_ypa, b.avg.opp_ypc);
    std::string want = std::string(",") + ids + ",";
    for (const Slot& s : all) {
        if (want.find(std::string(",") + s.id + ",") == std::string::npos) continue;
        for (int v : levels) {
            const Cell c = compare(base, run(games, fast, [&](Team& t) { s.set(t, v); }));
            std::printf("%-8s %3d: %+6.2f (%.2f)  pf %.2f pa %.2f comp %.3f ypa %.2f ypc %.2f sk %.2f/%.2f to %.2f/%.2f opp ypa %.2f ypc %.2f\n", s.id, v,
                        c.margin, c.se, c.avg.pf, c.avg.pa, c.avg.comp, c.avg.ypa, c.avg.ypc, c.avg.sacks_allowed, c.avg.sacks_made, c.avg.to, c.avg.opp_to,
                        c.avg.opp_ypa, c.avg.opp_ypc);
            std::fflush(stdout);
        }
    }
    return 0;
}

// Per-play diagnostics for the fix pass: the named slot at each level on the home team (team 0),
// every snap driven here so the play reports can be read. Prints, for the home offence and the
// away offence: sacks a dropback, completion and interceptions a throw, yards an attempt, the
// separation at the throw, the share of tight-window throws (under 1 yd), contested, broken up,
// yards after the catch, and yards a carry. Writes nothing.
int run_diag(int games, const char* ids, const char* lvls)
{
    std::vector<Slot> all = slots();
    all.push_back({"QBacc", "", "", "", false, [](Team& t, int v) { t.qb.accuracy = v; }});
    all.push_back({"QBdec", "", "", "", false, [](Team& t, int v) { t.qb.decisions = v; }});
    all.push_back({"QBarm", "", "", "", false, [](Team& t, int v) { t.qb.arm = v; }});
    all.push_back({"QBpkt", "", "", "", false, [](Team& t, int v) { t.qb.pocket = v; }});
    std::vector<int> levels;
    for (const char* p = lvls; *p;) {
        levels.push_back(std::atoi(p));
        while (*p && *p != ',') ++p;
        if (*p) ++p;
    }
    enum { DROP, SACK, ATT, COMP, INT, PYDS, SEP, TIGHT, CONT, PBU, YAC, RUSH, RYDS, AWAY, PRESS, TTT, BLIND, BINT, BPLAY, DLANE, DMIN, FATT, FCOMP, FYDS, FSEP, FCONT, FINT, FPBU, SLL, SLR, HSL, HSR, FSL, FSR, JET, PDL0, PDL3, PDLM, CHIP, PENG, IN_T, EDGE_T, SKE, SKI, SKO, DBL, WINE, WINI, SKU, SKP, PK1, PK2, PK3, PK4, N };
    const std::string want = std::string(",") + ids + ",";
    for (const Slot& s : all) {
        if (want.find(std::string(",") + s.id + ",") == std::string::npos) continue;
        // The slot's own throws: a receiver's targets (home offence), or a defender's - throws whose
        // target he was nearest at the throw (away offence).
        const std::string sid = s.id;
        const int ridx = sid == "WR1" ? 0 : sid == "WR2" ? 3 : sid == "SLOT" ? 1 : sid == "HB" ? 4 : -1;
        const int didx = sid == "CB1" ? 0 : sid == "CB2" ? 1 : sid == "NICKEL" ? 2 : sid == "MIKE" ? 4 : sid == "S1" ? 5 : sid == "S2" ? 6 : -1;
        for (int v : levels) {
            std::vector<std::array<double, 2 * N>> out(static_cast<std::size_t>(games));
            par_for(games, [&](int g) {
                GameSetup gs;
                gs.teams[0] = even_team("Home");
                gs.teams[1] = even_team("Away");
                if (v != 75) s.set(gs.teams[0], v);
                gs.seed = 41000ULL + std::uint64_t(g) * 7919ULL;
                Game game(gs);
                auto& a = out[std::size_t(g)];
                a.fill(0);
                for (int guard = 0; guard < 2000 && !game.over(); ++guard) {
                    const PassSetup ps = game.setup_for_next();
                    if (game.over()) break;
                    if (!game.pending()) continue;
                    const int o = game.state().offense;
                    const PassReport r = PassPlay(ps).run();
                    double* x = &a[std::size_t(o * N)];
                    if (r.run && !r.scramble) {
                        x[RUSH] += 1;
                        x[RYDS] += r.yards / kMetresPerYard;
                    } else {
                        x[DROP] += 1;
                        x[PRESS] += r.pressured;
                        x[SLL] += r.slide > 0;
                        x[SLR] += r.slide < 0;
                        x[HSL] += r.protection == Protection::HalfSlideL;
                        x[HSR] += r.protection == Protection::HalfSlideR;
                        x[FSL] += r.protection == Protection::SlideL || r.protection == Protection::SevenL || r.protection == Protection::MaxL;
                        x[FSR] += r.protection == Protection::SlideR || r.protection == Protection::SevenR || r.protection == Protection::MaxR;
                        x[JET] += r.protection == Protection::Jet;
                        x[CHIP] += r.chip;
                        if (r.pressured) { x[PDL0] += r.pressure_by == 0; x[PDL3] += r.pressure_by == 3; x[PDLM] += r.pressure_by == 1 || r.pressure_by == 2; x[PENG] += (r.pressure_by == 1 || r.pressure_by == 2) && r.pressure_engaged; x[IN_T] += (r.pressure_by == 1 || r.pressure_by == 2) ? r.pressure_time : 0; x[EDGE_T] += (r.pressure_by == 0 || r.pressure_by == 3) ? r.pressure_time : 0; }
                        x[DBL] += r.doubles > 0;
                        for (int k = 0; k < 4; ++k) {
                            const bool won = r.shed_at[std::size_t(k)] >= 0 && r.shed_at[std::size_t(k)] < 2.5;
                            (k == 0 || k == 3 ? x[WINE] : x[WINI]) += won;
                        }
                        if (r.outcome == PassOutcome::Sack) { x[SACK] += 1; x[SKE] += r.sacked_by == 0 || r.sacked_by == 3; x[SKI] += r.sacked_by == 1 || r.sacked_by == 2; x[SKO] += r.sacked_by >= 4 || r.sacked_by < 0; x[SKU] += r.sacked_by >= 4 && r.pressure_source == PressureSource::UnblockedBlitz; x[SKP] += r.sacked_by >= 4 && r.pressure_source == PressureSource::BlitzBeatPickup; x[PK1] += r.sack_pickup == 1; x[PK2] += r.sack_pickup == 2; x[PK3] += r.sack_pickup == 3; x[PK4] += r.sack_pickup == 4; }
                        else if (r.thrown_away) x[AWAY] += 1;
                        else if (r.target >= 0 && !r.scramble) {
                            x[ATT] += 1;
                            x[TTT] += r.time_to_throw;
                            x[BLIND] += r.blind;
                            x[BINT] += r.blind && r.outcome == PassOutcome::Interception;
                            x[BPLAY] += r.blind && r.ball_play == 1;
                            if (r.blind) { x[DLANE] += r.ball_play == 5; x[DMIN] += r.ball_play == 5 && r.outcome == PassOutcome::Interception; }
                            x[COMP] += r.outcome == PassOutcome::Complete;
                            x[INT] += r.outcome == PassOutcome::Interception;
                            x[PYDS] += r.outcome == PassOutcome::Complete ? r.yards / kMetresPerYard : 0;
                            x[SEP] += r.separation / kMetresPerYard;
                            x[TIGHT] += r.separation < kMetresPerYard;
                            x[CONT] += r.contested;
                            x[PBU] += r.broken_up;
                            if (r.outcome == PassOutcome::Complete) x[YAC] += (r.yards - r.air_yards) / kMetresPerYard;
                            if ((o == 0 && r.target == ridx) || (o == 1 && didx >= 0 && r.covered_by == didx)) {
                                x[FATT] += 1;
                                x[FCOMP] += r.outcome == PassOutcome::Complete;
                                x[FYDS] += r.outcome == PassOutcome::Complete ? r.yards / kMetresPerYard : 0;
                                x[FSEP] += r.separation / kMetresPerYard;
                                x[FCONT] += r.contested;
                                x[FINT] += r.outcome == PassOutcome::Interception;
                                x[FPBU] += r.broken_up;
                            }
                        }
                    }
                    game.apply(r);
                }
            });
            double t[2 * N] = {};
            for (const auto& a : out)
                for (int k = 0; k < 2 * N; ++k) t[k] += a[std::size_t(k)];
            for (int o = 0; o < 2; ++o) {
                const double* x = t + o * N;
                std::printf("%-7s %3d %s: sack %5.2f%% press %4.1f%% away %4.1f%% | comp %4.1f%% int %4.2f%% ypa %5.2f ttt %4.2f | sep %4.2f tight %4.1f%% cont %4.1f%% pbu %4.1f%% yac %4.2f | ypc %4.2f | blind %4.1f%% (int %4.1f%% atball %4.1f%% jumped %4.2f jint %4.1f%%)\n",
                            s.id, v, o == 0 ? "home off" : "away off", 100 * x[SACK] / x[DROP], 100 * x[PRESS] / x[DROP], 100 * x[AWAY] / x[DROP],
                            100 * x[COMP] / x[ATT], 100 * x[INT] / x[ATT], x[PYDS] / x[ATT], x[TTT] / x[ATT], x[SEP] / x[ATT], 100 * x[TIGHT] / x[ATT],
                            100 * x[CONT] / x[ATT], 100 * x[PBU] / x[ATT], x[YAC] / max(1.0, x[COMP]), x[RYDS] / max(1.0, x[RUSH]), 100 * x[BLIND] / x[ATT], 100 * x[BINT] / max(1.0, x[BLIND]), 100 * x[BPLAY] / max(1.0, x[BLIND]), x[DLANE] / max(1.0, x[BLIND]), 100 * x[DMIN] / max(1.0, x[BLIND]));
            }
            for (int o = 0; o < 2; ++o) {
                const double* x = t + o * N;
                std::printf("%-7s %3d   sides (%s): count slide L %4.1f%% R %4.1f%% | half slide L %4.1f%% R %4.1f%% full L %4.1f%% R %4.1f%% jet %4.1f%% chip %4.1f%% | pressure by DL0 %4.1f%% DL3 %4.1f%% inside %4.1f%% of drops\n", s.id, v,
                            o == 0 ? "home off" : "away off", 100 * x[SLL] / x[DROP], 100 * x[SLR] / x[DROP], 100 * x[HSL] / x[DROP], 100 * x[HSR] / x[DROP],
                            100 * x[FSL] / x[DROP], 100 * x[FSR] / x[DROP], 100 * x[JET] / x[DROP], 100 * x[CHIP] / x[DROP], 100 * x[PDL0] / x[DROP], 100 * x[PDL3] / x[DROP], 100 * x[PDLM] / x[DROP]);
                std::printf("%-7s %3d   pressure (%s): inside engaged %4.1f%% of inside, at %4.2f s; edges at %4.2f s\n", s.id, v, o == 0 ? "home off" : "away off",
                            100 * x[PENG] / std::max(1.0, x[PDLM]), x[IN_T] / std::max(1.0, x[PDLM]), x[EDGE_T] / std::max(1.0, x[PDL0] + x[PDL3]));
                std::printf("%-7s %3d   sacks (%s): edge %4.1f%% inside %4.1f%% other %4.1f%% | pressure: edge %4.1f%% inside %4.1f%% other %4.1f%% of pressures | a double on %4.1f%% of drops | won within 2.5 s: edge %4.1f%% inside %4.1f%% of rushes\n",
                            s.id, v, o == 0 ? "home off" : "away off", 100 * x[SKE] / std::max(1.0, x[SACK]), 100 * x[SKI] / std::max(1.0, x[SACK]),
                            100 * x[SKO] / std::max(1.0, x[SACK]), 100 * (x[PDL0] + x[PDL3]) / std::max(1.0, x[PRESS]), 100 * x[PDLM] / std::max(1.0, x[PRESS]),
                            100 * (x[PRESS] - x[PDL0] - x[PDL3] - x[PDLM]) / std::max(1.0, x[PRESS]), 100 * x[DBL] / x[DROP], 50 * x[WINE] / x[DROP], 50 * x[WINI] / x[DROP]);
                std::printf("%-7s %3d   blitz sacks (%s): unblocked %4.1f%% beat the pickup %4.1f%% of all sacks (a lineman's: never on him %4.1f%%, shed %4.1f%%; the back's: never %4.1f%%, shed %4.1f%%); sacks %.2f%% of drops\n", s.id, v,
                            o == 0 ? "home off" : "away off", 100 * x[SKU] / std::max(1.0, x[SACK]), 100 * x[SKP] / std::max(1.0, x[SACK]), 100 * x[PK1] / std::max(1.0, x[SACK]),
                            100 * x[PK2] / std::max(1.0, x[SACK]), 100 * x[PK3] / std::max(1.0, x[SACK]), 100 * x[PK4] / std::max(1.0, x[SACK]), 100 * x[SACK] / x[DROP]);
            }
            for (int o = 0; o < 2; ++o) {
                const double* x = t + o * N;
                if (x[FATT] < 1) continue;
                std::printf("%-7s %3d   his throws (%s): %4.1f%% of attempts | comp %4.1f%% ypt %5.2f sep %4.2f cont %4.1f%% int %4.2f%% pbu %4.1f%%\n", s.id, v,
                            o == 0 ? "targeted" : "covering", 100 * x[FATT] / x[ATT], 100 * x[FCOMP] / x[FATT], x[FYDS] / x[FATT], x[FSEP] / x[FATT],
                            100 * x[FCONT] / x[FATT], 100 * x[FINT] / x[FATT], 100 * x[FPBU] / x[FATT]);
            }
            std::fflush(stdout);
        }
    }
    return 0;
}

// Where the passes go (#34 step 2b): N even-team games; for every throw (not thrown away), the
// target's slot (A, B, X, Y, RB) - overall, by personnel, on 3rd down, and by concept. Also each
// slot's catch rate and yards a target. Writes nothing.
int run_targets(int games)
{
    const auto& book = playbook();
    const std::size_t nc = book.size();
    // [concept][slot]: targets, catches, yards; plus [nc] = all, [nc+1] = 3rd down, [nc+2..] personnel 10/11/12/21
    const std::size_t rows = nc + 6;
    std::vector<std::array<double, 15>> out(static_cast<std::size_t>(games) * rows);
    std::vector<std::array<double, 32>> side_left(static_cast<std::size_t>(games)), side_n(static_cast<std::size_t>(games));
    for (auto& x : side_left) x.fill(0);
    for (auto& x : side_n) x.fill(0);
    par_for(games, [&](int g) {
        GameSetup gs;
        gs.teams[0] = even_team("Home");
        gs.teams[1] = even_team("Away");
        gs.seed = 41000ULL + std::uint64_t(g) * 7919ULL;
        Game game(gs);
        auto* a = &out[std::size_t(g) * rows];
        for (std::size_t r = 0; r < rows; ++r) a[r].fill(0);
        for (int guard = 0; guard < 2000 && !game.over(); ++guard) {
            const PassSetup ps = game.setup_for_next();
            if (game.over()) break;
            if (!game.pending()) continue;
            PassPlay pp(ps);
            const PassReport r = pp.run();
            if (!r.run && ps.play >= 0 && std::size_t(ps.play) < nc) {
                a[std::size_t(ps.play)][14] += 0; // (slot kept for yards)
                side_left[std::size_t(g)][std::size_t(ps.play)] += pp.read_side() > 0;
                side_n[std::size_t(g)][std::size_t(ps.play)] += 1;
            }
            if (!r.run && !r.thrown_away && r.target >= 0 && r.outcome != PassOutcome::Sack && ps.play >= 0 && std::size_t(ps.play) < nc) {
                const int t = r.target;
                const double c = r.outcome == PassOutcome::Complete, y = c ? r.yards / kMetresPerYard : 0;
                const int pers = ps.personnel == 10 ? 0 : ps.personnel == 11 ? 1 : ps.personnel == 12 ? 2 : ps.personnel == 21 ? 3 : -1;
                std::size_t rs[4] = {std::size_t(ps.play), nc, ps.down == 3 ? nc + 1 : rows, pers >= 0 ? nc + 2 + std::size_t(pers) : rows};
                for (std::size_t rr : rs) {
                    if (rr >= rows) continue;
                    a[rr][std::size_t(t)] += 1;
                    a[rr][5 + std::size_t(t)] += c;
                    a[rr][10 + std::size_t(t)] += y;
                }
            }
            game.apply(r);
        }
    });
    std::vector<std::array<double, 15>> t(rows);
    for (auto& x : t) x.fill(0);
    for (int g = 0; g < games; ++g)
        for (std::size_t r = 0; r < rows; ++r)
            for (int k = 0; k < 15; ++k) t[r][std::size_t(k)] += out[std::size_t(g) * rows + r][std::size_t(k)];
    auto line = [&](const char* name, const std::array<double, 15>& x) {
        const double n = x[0] + x[1] + x[2] + x[3] + x[4];
        if (n < 1) return;
        std::printf("%-14s %6.0f thr |", name, n);
        for (int k = 0; k < 5; ++k) std::printf(" %s %4.1f%%", k == 0 ? "A" : k == 1 ? "B" : k == 2 ? "X" : k == 3 ? "Y" : "RB", 100 * x[std::size_t(k)] / n);
        std::printf(" | ypt");
        for (int k = 0; k < 5; ++k) std::printf(" %4.1f", x[std::size_t(k)] > 0 ? x[10 + std::size_t(k)] / x[std::size_t(k)] : 0.0);
        std::printf("\n");
    };
    line("ALL", t[nc]);
    line("3rd down", t[nc + 1]);
    const char* pn[4] = {"10 pers", "11 pers", "12 pers", "21 pers"};
    for (int p = 0; p < 4; ++p) line(pn[p], t[nc + 2 + std::size_t(p)]);
    for (std::size_t c = 0; c < nc; ++c) {
        line(book[c].name, t[c]);
        double l = 0, n = 0;
        for (int g = 0; g < games; ++g) {
            l += side_left[std::size_t(g)][c];
            n += side_n[std::size_t(g)][c];
        }
        if (n > 0) std::printf("               read side left %4.1f%% of %0.f dropbacks\n", 100 * l / n, n);
    }
    return 0;
}

// QB realism, step 1 (docs/handoffs/sim-qb-realism.md): time to throw by concept, drop and read step;
// how dropbacks end (sacks, scrambles, throwaways); target shares by position (the tight end on his
// own). te_level > 0 sets the home tight end to that level (the #34 grid's setter) and counts only
// the home offense; otherwise both teams, even.
extern int g_fast; // main.cpp: --fast N (qbstats plays the game's default fast mode)
// #98 soak (`tune --pacheck N`): what the play-action bite is worth by alignment. The play-action concepts (PA cross,
// the boot) against every coverage, N reps a cell, with the bite as designed and with none (PassSetup::pa_bite 0), on
// the same seeds: yards a dropback (sacks in), from under centre and the gun, in 11 and 12 personnel.
int run_pacheck(int reps)
{
    const auto& book = playbook();
    std::vector<int> plays;
    for (int c = 0; c < int(book.size()); ++c)
        if (book[std::size_t(c)].fake > 0) plays.push_back(c);
    struct Cell { const char* name; int personnel; bool uc; };
    const Cell cells[4] = {{"under centre, 11 personnel", 11, true}, {"the gun, 11 personnel", 11, false},
                           {"under centre, 12 personnel", 12, true}, {"the gun, 12 personnel", 12, false}};
    std::printf("Play-action by alignment (#98): %d play-action concepts x %d coverages x %d reps a cell, the bite as designed / none, same seeds\n\n",
                int(plays.size()), kCoverageCount, reps);
    // The straight dropbacks (no fake, no set time of their own) from the same alignment: play-action's lift as the
    // research measures it - play-action dropbacks against the rest.
    std::vector<int> straight;
    for (int c = 0; c < int(book.size()); ++c)
        if (book[std::size_t(c)].fake <= 0 && book[std::size_t(c)].set_time <= 0) straight.push_back(c);
    const int sreps = std::max(1, reps * int(plays.size()) / std::max(1, int(straight.size())));
    std::printf("  %-28s %9s %9s %8s %7s   %-34s %9s %s\n", "", "bite", "none", "lift", "(se)", "completion, sacks: bite / none", "straight", "PA - straight (bite / none)");
    double lift[4] = {}, plift[4] = {};
    for (int ci = 0; ci < 4; ++ci) {
        const Cell& cell = cells[ci];
        const int n = int(plays.size()) * kCoverageCount * reps;
        std::vector<double> y(std::size_t(n) * 2), cm(std::size_t(n) * 2), sk(std::size_t(n) * 2), at(std::size_t(n) * 2);
        par_for(n, [&](int j) {
            const int c = plays[std::size_t(j / (kCoverageCount * reps))];
            const int cov = (j / reps) % kCoverageCount, i = j % reps;
            for (int b = 0; b < 2; ++b) {
                PassSetup s;
                if (g_fast > 0) s.step_ticks = g_fast;
                s.play = c;
                s.coverage = static_cast<Coverage>(cov);
                s.full_line = true;
                s.personnel = cell.personnel;
                s.under_center = cell.uc;
                s.te_side = (i & 1) ? 1 : -1;
                s.pa_bite = b == 0 ? Scalar(1) : Scalar(0);
                s.seed = 98000ULL + std::uint64_t(c) * 7919ULL + std::uint64_t(cov) * 104729ULL + std::uint64_t(i);
                const PassReport r = PassPlay(s).run();
                const std::size_t k = std::size_t(j) * 2 + std::size_t(b);
                y[k] = double(r.yards) / kMetresPerYard;
                sk[k] = r.outcome == PassOutcome::Sack;
                at[k] = r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Incomplete || r.outcome == PassOutcome::Interception;
                cm[k] = r.outcome == PassOutcome::Complete;
            }
        });
        double s0 = 0, s1 = 0, d = 0, dd = 0, c0 = 0, c1 = 0, a0 = 0, a1 = 0, k0 = 0, k1 = 0;
        for (int j = 0; j < n; ++j) {
            const double v0 = y[std::size_t(j) * 2], v1 = y[std::size_t(j) * 2 + 1];
            s0 += v0; s1 += v1; d += v0 - v1; dd += (v0 - v1) * (v0 - v1);
            c0 += cm[std::size_t(j) * 2]; c1 += cm[std::size_t(j) * 2 + 1]; a0 += at[std::size_t(j) * 2]; a1 += at[std::size_t(j) * 2 + 1];
            k0 += sk[std::size_t(j) * 2]; k1 += sk[std::size_t(j) * 2 + 1];
        }
        const double m = d / n, se = std::sqrt(std::max(0.0, dd / n - m * m) / n);
        lift[ci] = m;
        const int sn = int(straight.size()) * kCoverageCount * sreps;
        std::vector<double> stv(static_cast<std::size_t>(sn), 0.0);
        par_for(sn, [&](int j) {
            const int c = straight[std::size_t(j / (kCoverageCount * sreps))];
            const int cov = (j / sreps) % kCoverageCount, i = j % sreps;
            PassSetup s;
            if (g_fast > 0) s.step_ticks = g_fast;
            s.play = c;
            s.coverage = static_cast<Coverage>(cov);
            s.full_line = true;
            s.personnel = cell.personnel;
            s.under_center = cell.uc;
            s.te_side = (i & 1) ? 1 : -1;
            s.seed = 98500ULL + std::uint64_t(c) * 7919ULL + std::uint64_t(cov) * 104729ULL + std::uint64_t(i);
            stv[std::size_t(j)] = double(PassPlay(s).run().yards) / kMetresPerYard;
        });
        double st = 0;
        for (double v : stv) st += v;
        st /= std::max(1, sn);
        plift[ci] = s0 / n - st;
        if (std::getenv("FSIM_PACHECK_DETAIL")) { // (by concept x coverage: the lift)
            for (std::size_t pi = 0; pi < plays.size(); ++pi) {
                std::printf("      %-10s", book[std::size_t(plays[pi])].name);
                for (int cov = 0; cov < kCoverageCount; ++cov) {
                    double a = 0;
                    for (int i = 0; i < reps; ++i) { const std::size_t j = (pi * kCoverageCount + std::size_t(cov)) * std::size_t(reps) + std::size_t(i); a += y[j * 2] - y[j * 2 + 1]; }
                    std::printf(" %s %+.1f", to_string(Coverage(cov)), a / reps);
                }
                std::printf("\n");
            }
        }
        std::printf("  %-28s %9.2f %9.2f %+8.2f %7.2f   %5.1f%% / %5.1f%%, %4.1f%% / %4.1f%%      %9.2f %+.2f / %+.2f\n", cell.name, s0 / n, s1 / n, m, se,
                    100 * c0 / std::max(1.0, a0), 100 * c1 / std::max(1.0, a1), 100 * k0 / n, 100 * k1 / n, st, s0 / n - st, s1 / n - st);
    }
    std::printf("\n  the bite's lift, under centre over the gun: 11 personnel x%.1f, 12 personnel x%.1f\n",
                lift[1] != 0 ? lift[0] / lift[1] : 0.0, lift[3] != 0 ? lift[2] / lift[3] : 0.0);
    std::printf("  play-action over straight dropbacks: under centre %+.2f / the gun %+.2f in 11 personnel, %+.2f / %+.2f in 12 (#98 soak: about +2.5 / +0.5 in 11, the gap closing in heavy)\n",
                plift[0], plift[1], plift[2], plift[3]);
    return 0;
}

int run_qbstats(int games, int te_level, const char* id)
{
    const auto& book = playbook();
    const std::size_t nc = book.size();
    std::function<void(Team&, int)> te_set;
    for (const Slot& s : probe_slots())
        if (std::string(s.id) == id) te_set = s.set;
    const bool def_slot = std::string(id).rfind("DEF", 0) == 0 || std::string(id).rfind("DL", 0) == 0; // the set side is the defence: count the away offence
    if (!te_set) {
        std::printf("no slot %s\n", id);
        return 1;
    }
    // Per game: [0..nc) concepts, then drops (3), then kinds: hot, step 0..3+, checkdown-ish (back), pressured, clean.
    enum { kDrops = 3, kKinds = 10 };
    const std::size_t rows = nc + kDrops + kKinds;
    struct Acc { double n = 0, t = 0; };
    struct G {
        std::vector<Acc> ttt;
        double drop = 0, sack = 0, scr = 0, away = 0, thrown = 0, uc = 0, pa = 0, uc_pa = 0, uc_sack = 0, pa_sack = 0;
        double tgt[6] = {0, 0, 0, 0, 0, 0}; // outside WR, slot WR, TE, 2nd TE / FB, RB, (total)
        std::array<double, 5> by_rcv{}; // targets by receiver index (A B X Y RB)
        double air = 0, air_n = 0;
        double yds[5] = {0, 0, 0, 0, 0}, cmp[5] = {0, 0, 0, 0, 0};
        double cs[32][4] = {}; // per concept: gun dropbacks, gun sacks, uc dropbacks, uc sacks
        double pa_t[2][3][2][2] = {}; // #98: [play-action][gun light / gun heavy / under centre][early down / 3rd-4th and 7+][dropbacks, yards]
        double pump[4] = {};          // #98: pumps, biters, seconds fooled, yards on pumped dropbacks
        double cy[32][4] = {}; // per concept: dropbacks, yards, flipped dropbacks, flipped yards
        double cc[32][4] = {}; // per concept: attempts (not sacks or scrambles; throwaways in), completions, passing yards, interceptions
        double tb[5] = {0, 0, 0, 0, 0}; // throws released <2.0, 2.0-2.5, 2.5-3.0, 3.0-4.0, 4.0+ s
        double sep = 0, sep_n = 0, sep_tight = 0, sep_open = 0, sack_t = 0, sack_early = 0, press = 0, press_t = 0, press_early = 0, unbl = 0, blitz = 0, rd[3] = {0, 0, 0}, long_drop = 0, sk_n[3] = {0, 0, 0}, sk_t[3] = {0, 0, 0}, sk_e[3] = {0, 0, 0}, sk_unbl = 0, sk_knew = 0;
        double prs_eng = 0, prs_end = 0, prs_tk = 0, prs_blz = 0, sk_gap = 0, sk_gap_n = 0, sk_eng = 0, sk_p = 0;
        double pk[2][2][3] = {}; // [1.5 s / 2.5 s][end / tackle][depth sum, n, held]
        double pq[2][8] = {};    // pressures [end / tackle][QB depth, rusher depth, n, time, escaped, under centre, play-action, QB inside 5.5 yd]
        double rsep[20][4] = {}; // by route at the catch point: sum, n, tight, the throw's separation
        double rt[20][4] = {};   // by the target's route: targets, completions, yards, interceptions
        double why[2][7] = {};   // targets [others / the back][hot, read 1, later read, checkdown, pressure, clock, other]
        double bkr[20] = {};     // the back's targets by his route
        double csep = 0, csep_n = 0, sep_pos[5][2] = {}, sep_cov[kCoverageCount][4] = {}; // by target position / by coverage: sum, n (, tight, sum at the throw)
        double att = 0, comp = 0, ints = 0, pyds = 0, big = 0, scr_yds = 0, scr_sack = 0, slid = 0, tk_att = 0, tk_miss = 0, tk_dive = 0, tk_dive_hit = 0, tk_juke = 0, tk_wrong = 0, tk_juked = 0, tk_ch = 0, tk_seen = 0, tk_moves = 0, ff = 0, plays = 0, pbu = 0, esc = 0, scr_early = 0, car = 0, car_yds = 0, bnc = 0, stepped = 0, before = 0, before_n = 0, punts = 0, fcs = 0, punt_spot = 0; // passing (attempts incl. throwaways), 20+ yd completions
    };
    std::vector<G> out(static_cast<std::size_t>(games));
    par_for(games, [&](int g) {
        GameSetup gs;
        gs.teams[0] = even_team("Home");
        gs.teams[1] = even_team("Away");
        if (te_level > 0 && te_set) te_set(gs.teams[0], te_level);
        gs.fast.on = g_fast > 0;
        gs.seed = 41000ULL + std::uint64_t(g) * 7919ULL;
        Game game(gs);
        G& a = out[std::size_t(g)];
        a.ttt.assign(rows, Acc{});
        for (int guard = 0; guard < 2000 && !game.over(); ++guard) {
            const PassSetup ps = game.setup_for_next();
            if (game.over()) break;
            if (!game.pending()) continue;
            const int off = game.state().offense;
            const int down = game.state().down, dist = game.state().distance;
            PassPlay pp(ps);
            const PassReport r = pp.run();
            game.apply(r);
            if (te_level > 0 && off != (def_slot ? 1 : 0)) continue;
            // The defence's side of every play (runs and passes): tackles tried and missed, forced
            // fumbles, passes broken up.
            a.tk_att += r.tackling.attempts;
            a.tk_miss += r.tackling.misses;
            a.tk_dive += r.tackling.dives;
            a.tk_dive_hit += r.tackling.dive_hits;
            a.tk_juke += r.tackling.jukes;
            a.tk_wrong += r.tackling.wrong_jukes;
            a.tk_juked += r.tackling.juked_tries;
            a.tk_ch += r.tackling.chances;
            a.tk_seen += r.tackling.chances_seen;
            a.tk_moves += r.tackling.moves;
            a.ff += r.fumbled;
            a.plays += 1;
            a.stepped += r.stepped_out;
            if (ps.run >= 0 && !r.qb_keep && !r.scramble) {
                a.car += 1;
                a.car_yds += double(r.yards) / kMetresPerYard;
                a.bnc += r.bounced;
                if (r.contact_yards > -1e-9) { a.before += r.contact_yards; a.before_n += 1; }
            }
            if (ps.run >= 0 || ps.play < 0 || std::size_t(ps.play) >= nc) continue;
            a.drop += 1;
            a.pbu += r.broken_up;
            if (std::size_t(ps.play) < 32) { auto& c = a.cs[ps.play]; c[r.under_center ? 2 : 0] += 1; c[r.under_center ? 3 : 1] += r.outcome == PassOutcome::Sack; }
            if (std::size_t(ps.play) < 32 && r.outcome != PassOutcome::Sack && !r.scramble) {
                auto& q = a.cc[ps.play];
                q[0] += 1; q[1] += r.outcome == PassOutcome::Complete; q[3] += r.outcome == PassOutcome::Interception;
                q[2] += r.outcome == PassOutcome::Complete ? double(r.yards) / kMetresPerYard : 0.0;
            }
            if (std::size_t(ps.play) < 32) { auto& y = a.cy[ps.play]; const double yd = double(r.yards) / kMetresPerYard; y[0] += 1; y[1] += yd; y[2] += r.mirrored; y[3] += r.mirrored ? yd : 0.0; }
            a.uc += r.under_center;
            {
                const int pa = book[std::size_t(ps.play)].fake > 0 ? 1 : 0;
                const int al = r.under_center ? 2 : (ps.personnel / 10 >= 2 || ps.personnel % 10 >= 2) ? 1 : 0;
                const int sit = down <= 2 ? 0 : dist >= 7 ? 1 : -1;
                if (sit >= 0) { a.pa_t[pa][al][sit][0] += 1; a.pa_t[pa][al][sit][1] += double(r.yards) / kMetresPerYard; }
                if (r.pumped) { a.pump[0] += 1; a.pump[1] += r.pump_bit; a.pump[2] += double(r.pump_fooled); a.pump[3] += double(r.yards) / kMetresPerYard; }
            }
            a.uc_sack += r.under_center && r.outcome == PassOutcome::Sack;
            a.pa_sack += book[std::size_t(ps.play)].fake > 0 && r.outcome == PassOutcome::Sack;
            a.pa += book[std::size_t(ps.play)].fake > 0;
            a.sack += r.outcome == PassOutcome::Sack;
            if (r.outcome == PassOutcome::Sack) {
                a.sack_t += r.end_time; a.sack_early += r.end_time < 2.5;
                const int k = r.sacked_by == 1 || r.sacked_by == 2 ? 0 : r.sacked_by == 0 || r.sacked_by == 3 ? 1 : 2; // tackles / ends / others
                a.sk_n[k] += 1; a.sk_t[k] += r.end_time; a.sk_e[k] += r.end_time < 2.5;
                if (k == 2) { a.sk_unbl += r.unblocked; a.sk_knew += r.hot_expected; }
            }
            a.blitz += r.rushers >= 5;
            for (int k = 0; k < 4; ++k) {
                const int y = k == 0 || k == 3 ? 0 : 1;
                if (r.rush_depth_15[std::size_t(k)] > -90) { a.pk[0][y][0] += r.rush_depth_15[std::size_t(k)]; a.pk[0][y][1] += 1; }
                if (r.rush_depth_25[std::size_t(k)] > -90) { a.pk[1][y][0] += r.rush_depth_25[std::size_t(k)]; a.pk[1][y][1] += 1; a.pk[1][y][2] += r.rush_held_25[std::size_t(k)]; }
            }
            if (r.pressured && r.pressure_time >= 0) {
                a.prs_eng += r.pressure_engaged;
                a.prs_end += r.pressure_by == 0 || r.pressure_by == 3;
                a.prs_tk += r.pressure_by == 1 || r.pressure_by == 2;
                {
                    const int y = r.pressure_by == 1 || r.pressure_by == 2 ? 1 : r.pressure_by == 0 || r.pressure_by == 3 ? 0 : -1;
                    if (y >= 0) { a.pq[y][0] += r.pressure_qb_depth; a.pq[y][1] += r.pressure_rusher_depth; a.pq[y][2] += 1; a.pq[y][3] += r.pressure_time; a.pq[y][4] += r.pressure_running; a.pq[y][5] += r.under_center; a.pq[y][6] += book[std::size_t(ps.play)].fake > 0; a.pq[y][7] += r.pressure_qb_depth < 5.5; }
                }
                a.prs_blz += r.pressure_by >= 4;
                if (r.outcome == PassOutcome::Sack) { a.sk_gap += r.end_time - r.pressure_time; a.sk_gap_n += 1; a.sk_eng += r.pressure_engaged; a.sk_p += r.pressure_time; }
            }
            if (r.pressured && r.pressure_time >= 0) { a.press += 1; a.press_t += r.pressure_time; a.press_early += r.pressure_time < 2.5; a.unbl += r.unblocked; }
            // Dropbacks that last 4 s or more (NFL ~13%): released at 4+, or a sack / scramble that late.
            a.long_drop += (r.time_to_throw >= 4.0) || (r.time_to_throw < 0 && r.end_time >= 4.0);
            a.scr += r.scramble;
            a.scr_sack += r.scramble_sacked;
            a.esc += r.escaped;
            a.scr_early += r.scramble && !r.escaped;
            a.slid += r.slid;
            a.away += r.thrown_away;
            if (r.scramble) a.scr_yds += double(r.yards) / kMetresPerYard;
            if (r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Incomplete || r.outcome == PassOutcome::Interception) {
                a.att += 1;
                a.comp += r.outcome == PassOutcome::Complete;
                a.ints += r.outcome == PassOutcome::Interception;
                const double y = r.outcome == PassOutcome::Complete ? double(r.yards) / kMetresPerYard : 0.0;
                a.pyds += y;
                a.big += y >= 20;
            }
            if (r.outcome == PassOutcome::Sack || r.scramble || r.time_to_throw < 0) continue;
            a.thrown += 1;
            const double t = r.time_to_throw;
            auto add = [&](std::size_t k) { a.ttt[k].n += 1; a.ttt[k].t += t; };
            add(std::size_t(ps.play));
            add(nc + std::size_t(book[std::size_t(ps.play)].drop));
            const std::size_t kb = nc + kDrops;
            if (r.hot_thrown) add(kb + 0);
            else if (r.read_step >= 0) add(kb + 1 + std::size_t(std::min(r.read_step, 3)));
            if (r.target == 4) add(kb + 5);
            add(kb + (r.pressured ? 6 : 7));
            add(kb + (r.under_center ? 9 : 8));
            a.tb[t < 2.0 ? 0 : t < 2.5 ? 1 : t < 3.0 ? 2 : t < 4.0 ? 3 : 4] += 1;
            a.uc_pa += r.under_center && book[std::size_t(ps.play)].fake > 0;
            if (r.thrown_away || r.target < 0) continue;
            const int te = r.te_flex ? (ps.te_side > 0 ? 1 : 2) : pp.tight_end();
            const int t2 = pp.second_tight_end() >= 0 ? pp.second_tight_end() : pp.fullback();
            const int k = r.target;
            const int pos = k == te ? 2 : k == t2 ? 3 : k == 4 ? 4 : (k == 0 || k == 3) ? 0 : 1;
            a.tgt[pos] += 1;
            if (r.separation_now >= 0) {
                const double sy = double(r.separation_now) / kMetresPerYard;
                a.sep += sy; a.sep_n += 1; a.sep_open += sy >= 3.0;
            }
            if (r.separation_catch >= 0) { // at the catch point, as NFL Next Gen Stats measure it
                const double sy = double(r.separation_catch) / kMetresPerYard;
                a.csep += sy; a.csep_n += 1; a.sep_tight += sy < 1.0;
                a.sep_pos[pos][0] += sy; a.sep_pos[pos][1] += 1;
                const int ro = std::min(19, int(pp.route_of(k)));
                a.rsep[ro][0] += sy; a.rsep[ro][1] += 1; a.rsep[ro][2] += sy < 1.0; a.rsep[ro][3] += double(std::max(Scalar(0), r.separation_now)) / kMetresPerYard;
                auto& sc = a.sep_cov[std::size_t(ps.coverage)]; sc[0] += sy; sc[1] += 1; sc[2] += sy < 1.0; sc[3] += double(std::max(Scalar(0), r.separation_now)) / kMetresPerYard;
            }
            a.rd[k == 4 ? 2 : (r.hot_thrown || r.read_step <= 0) ? 0 : 1] += 1;
            {
                const int w = r.hot_thrown || r.throw_reason == ThrowReason::Hot ? 0
                            : r.throw_reason == ThrowReason::Read ? (r.read_step <= 0 ? 1 : 2)
                            : r.throw_reason == ThrowReason::Checkdown ? 3 : r.throw_reason == ThrowReason::Pressure ? 4
                            : r.throw_reason == ThrowReason::Clock ? 5 : 6;
                a.why[k == 4 ? 1 : 0][w] += 1;
                if (k == 4 && r.route >= 0 && r.route < 20) a.bkr[r.route] += 1;
            }
            a.by_rcv[std::size_t(k)] += 1;
            a.tgt[5] += 1;
            a.cmp[pos] += r.outcome == PassOutcome::Complete;
            {
                auto& q = a.rt[std::min(19, int(pp.route_of(k)))];
                q[0] += 1; q[1] += r.outcome == PassOutcome::Complete; q[3] += r.outcome == PassOutcome::Interception;
                q[2] += r.outcome == PassOutcome::Complete ? double(r.yards) / kMetresPerYard : 0.0;
            }
            a.yds[pos] += r.outcome == PassOutcome::Complete ? double(r.yards) / kMetresPerYard : 0.0;
            a.air += r.throw_depth;
            a.air_n += 1;
        }
        // Punts the counted side returned (the home returner unless a DEF slot is set): fair catches.
        for (const KickRecord& k : game.kicks()) {
            if (k.field_goal || k.setup.type != KickType::Punt || k.kicking != (te_level > 0 && !def_slot ? 1 : 0)) continue;
            a.punts += 1;
            a.fcs += k.result == KickResult::FairCatch;
            a.punt_spot += k.spot;
        }
    });
    G t;
    t.ttt.assign(rows, Acc{});
    for (const G& a : out) {
        for (std::size_t k = 0; k < rows; ++k) { t.ttt[k].n += a.ttt[k].n; t.ttt[k].t += a.ttt[k].t; }
        for (int c = 0; c < 32; ++c) for (int k = 0; k < 4; ++k) { t.cs[c][k] += a.cs[c][k]; t.cy[c][k] += a.cy[c][k]; t.cc[c][k] += a.cc[c][k]; }
        t.uc_sack += a.uc_sack; t.pa_sack += a.pa_sack;
        for (int k = 0; k < 5; ++k) t.tb[k] += a.tb[k];
        for (int k = 0; k < 3; ++k) t.rd[k] += a.rd[k];
        for (int k = 0; k < 7; ++k) { t.why[0][k] += a.why[0][k]; t.why[1][k] += a.why[1][k]; }
        for (int k = 0; k < 20; ++k) t.bkr[k] += a.bkr[k];
        t.sep += a.sep; t.sep_n += a.sep_n; t.csep += a.csep; t.csep_n += a.csep_n; t.sep_tight += a.sep_tight; t.sep_open += a.sep_open; t.sack_t += a.sack_t; t.sack_early += a.sack_early;
        t.sk_unbl += a.sk_unbl; t.sk_knew += a.sk_knew;
        for (int k = 0; k < 3; ++k) { t.sk_n[k] += a.sk_n[k]; t.sk_t[k] += a.sk_t[k]; t.sk_e[k] += a.sk_e[k]; }
        for (int k = 0; k < 5; ++k) for (int j = 0; j < 2; ++j) t.sep_pos[k][j] += a.sep_pos[k][j];
        for (int k = 0; k < kCoverageCount; ++k) for (int j = 0; j < 4; ++j) t.sep_cov[k][j] += a.sep_cov[k][j];
        for (int k = 0; k < 20; ++k) for (int j = 0; j < 4; ++j) { t.rsep[k][j] += a.rsep[k][j]; t.rt[k][j] += a.rt[k][j]; }
        for (int x = 0; x < 2; ++x) for (int y = 0; y < 2; ++y) for (int z = 0; z < 3; ++z) t.pk[x][y][z] += a.pk[x][y][z];
        for (int x = 0; x < 2; ++x) for (int z = 0; z < 8; ++z) t.pq[x][z] += a.pq[x][z];
        t.prs_eng += a.prs_eng; t.prs_end += a.prs_end; t.prs_tk += a.prs_tk; t.prs_blz += a.prs_blz; t.sk_gap += a.sk_gap; t.sk_gap_n += a.sk_gap_n; t.sk_eng += a.sk_eng; t.sk_p += a.sk_p;
        t.press += a.press; t.press_t += a.press_t; t.press_early += a.press_early; t.unbl += a.unbl; t.blitz += a.blitz; t.long_drop += a.long_drop;
        t.uc += a.uc; t.pa += a.pa; t.uc_pa += a.uc_pa;
        for (int x = 0; x < 2; ++x) for (int y = 0; y < 3; ++y) for (int z = 0; z < 2; ++z) for (int w = 0; w < 2; ++w) t.pa_t[x][y][z][w] += a.pa_t[x][y][z][w];
        for (int k = 0; k < 4; ++k) t.pump[k] += a.pump[k];
        t.drop += a.drop; t.sack += a.sack; t.scr += a.scr; t.away += a.away; t.thrown += a.thrown;
        for (int k = 0; k < 6; ++k) t.tgt[k] += a.tgt[k];
        for (int k = 0; k < 5; ++k) t.by_rcv[std::size_t(k)] += a.by_rcv[std::size_t(k)];
        for (int k = 0; k < 5; ++k) { t.yds[k] += a.yds[k]; t.cmp[k] += a.cmp[k]; }
        t.air += a.air; t.air_n += a.air_n;
        t.att += a.att; t.comp += a.comp; t.ints += a.ints; t.pyds += a.pyds; t.big += a.big; t.scr_yds += a.scr_yds; t.scr_sack += a.scr_sack; t.slid += a.slid;
        t.tk_att += a.tk_att; t.tk_miss += a.tk_miss; t.tk_dive += a.tk_dive; t.tk_dive_hit += a.tk_dive_hit; t.tk_juke += a.tk_juke; t.tk_wrong += a.tk_wrong; t.tk_juked += a.tk_juked; t.tk_ch += a.tk_ch; t.tk_seen += a.tk_seen; t.tk_moves += a.tk_moves; t.ff += a.ff; t.plays += a.plays; t.pbu += a.pbu;
        t.esc += a.esc; t.scr_early += a.scr_early;
        t.car += a.car; t.car_yds += a.car_yds; t.bnc += a.bnc; t.stepped += a.stepped; t.before += a.before; t.before_n += a.before_n; t.punts += a.punts; t.fcs += a.fcs; t.punt_spot += a.punt_spot;
    }
    std::printf("QB stats: %d games, %s\n", games, te_level > 0 ? "home offense only, one slot set to the level" : "both offenses, even teams");
    if (te_level > 0) std::printf("%s set to %d\n", id, te_level);
    std::printf("passing: %.1f%% complete, %.2f yards an attempt, interceptions %.1f%% of attempts, 20+ yd completions %.1f%% of attempts; scramble %.1f yards each\n",
                100 * t.comp / t.att, t.pyds / t.att, 100 * t.ints / t.att, 100 * t.big / t.att, t.scr_yds / std::max(1.0, t.scr));
    std::printf("scrambles: %.1f%% of them slid or gave himself up; scrambles brought down behind the line (counted as sacks) %.1f%% of dropbacks\n",
                100 * t.slid / std::max(1.0, t.scr), 100 * t.scr_sack / t.drop);
    std::printf("pocket: escapes %.1f%% of dropbacks; scrambles without an escape %.1f%%\n", 100 * t.esc / t.drop, 100 * t.scr_early / t.drop);
    std::printf("defence's side: tackles missed %.1f%% of attempts, forced fumbles %.2f a game, passes broken up %.1f%% of attempts, interceptions %.1f%%, 20+ yd completions %.1f%% of attempts\n", 100 * t.tk_miss / std::max(1.0, t.tk_att), t.ff / games, 100 * t.pbu / std::max(1.0, t.att), 100 * t.ints / std::max(1.0, t.att), 100 * t.big / std::max(1.0, t.att));
    std::printf("  tackling (rulebook 18): AI dives %.2f a team-game (%.0f%% got hands on him), carrier moves %.2f a team-game, AI jukes %.2f (%.0f%% the wrong one), tackles tried into a live juke %.2f; juke chances %.2f (%.0f%% seen)\n",
                t.tk_dive / (2 * games), 100 * t.tk_dive_hit / std::max(1.0, t.tk_dive), t.tk_moves / (2 * games), t.tk_juke / (2 * games), 100 * t.tk_wrong / std::max(1.0, t.tk_juke), t.tk_juked / (2 * games), t.tk_ch / (2 * games), 100 * t.tk_seen / std::max(1.0, t.tk_ch));
    std::printf("carriers: designed runs %.2f yards a carry, bounced outside %.1f%%, yards before contact %.2f; stepped out %.2f a game; punts returned: fair catches %.1f%% of %.0f, taken over at the %.1f\n", t.car_yds / std::max(1.0, t.car), 100 * t.bnc / std::max(1.0, t.car), t.before / std::max(1.0, t.before_n), t.stepped / games, 100 * t.fcs / std::max(1.0, t.punts), t.punts, t.punt_spot / std::max(1.0, t.punts));
    std::printf("dropbacks %.0f: sacks %.1f%%, scrambles %.1f%%, throwaways %.1f%% -> together %.1f%% (NFL ~16%%)\n", t.drop, 100 * t.sack / t.drop,
                100 * t.scr / t.drop, 100 * t.away / t.drop, 100 * (t.sack + t.scr + t.away) / t.drop);
    auto row = [&](const char* name, const Acc& x) {
        if (x.n < 1) return;
        std::printf("  %-22s %6.0f throws, %4.1f%% of them, average time to throw %.2f s\n", name, x.n, 100 * x.n / t.thrown, x.t / x.n);
    };
    Acc all;
    for (std::size_t c = 0; c < nc; ++c) { all.n += t.ttt[c].n; all.t += t.ttt[c].t; }
    std::printf("time to throw (snap to release), all throws incl. throwaways: %.2f s (NFL ~2.8 s)\n", all.t / all.n);
    {
        // Pass timing (reports/NFL pass play timing.md, 2026-11-23).
        double tn = 0;
        for (double x : t.tb) tn += x;
        tn = std::max(1.0, tn);
        std::printf("timing: released <2.0 s %.0f%%, 2.0-2.5 %.0f%%, 2.5-3.0 %.0f%%, 3.0-4.0 %.0f%%, 4.0+ %.0f%%; out by 2.5 s %.0f%% (NFL ~52%%), by 3.0 s %.0f%% (~70%%)\n",
                    100 * t.tb[0] / tn, 100 * t.tb[1] / tn, 100 * t.tb[2] / tn, 100 * t.tb[3] / tn, 100 * t.tb[4] / tn, 100 * (t.tb[0] + t.tb[1]) / tn,
                    100 * (t.tb[0] + t.tb[1] + t.tb[2]) / tn);
        std::printf("  dropbacks lasting 4 s+ %.1f%% (NFL ~13%%); sacks at %.2f s on average, %.0f%% of them inside 2.5 s (NFL ~5%%)\n", 100 * t.long_drop / t.drop,
                    t.sack_t / std::max(1.0, t.sack), 100 * t.sack_early / std::max(1.0, t.sack));
        {
            const char* who[3] = {"tackles", "ends", "blitzers / others"};
            std::printf("  sacks by");
            for (int k = 0; k < 3; ++k)
                std::printf("%s %s %.0f%% at %.2f s (%.0f%% inside 2.5 s)", k ? "," : "", who[k], 100 * t.sk_n[k] / std::max(1.0, t.sack),
                            t.sk_t[k] / std::max(1.0, t.sk_n[k]), 100 * t.sk_e[k] / std::max(1.0, t.sk_n[k]));
            std::printf("; the blitzers' sacks: unblocked %.0f%%, the QB knew his hot %.0f%%\n", 100 * t.sk_unbl / std::max(1.0, t.sk_n[2]),
                        100 * t.sk_knew / std::max(1.0, t.sk_n[2]));
        }
        std::printf("  pressure %.1f%% of dropbacks (NFL 31-34%%), at %.2f s on average (NFL ~2.9), %.0f%% of it inside 2.5 s (NFL ~40-45%%), unblocked %.1f%% of pressures (~5-8%%); blitz (5+) %.1f%% of dropbacks (NFL 27-32%%)\n",
                    100 * t.press / t.drop, t.press_t / std::max(1.0, t.press), 100 * t.press_early / std::max(1.0, t.press), 100 * t.unbl / std::max(1.0, t.press),
                    100 * t.blitz / t.drop);
        std::printf("  pressures: still engaged %.0f%%, by ends %.0f%%, tackles %.0f%%, blitzers / dropped %.0f%%; sacks after a pressure: pressure at %.2f s, the sack %.2f s later, engaged at the pressure %.0f%%\n",
                    100 * t.prs_eng / std::max(1.0, t.press), 100 * t.prs_end / std::max(1.0, t.press), 100 * t.prs_tk / std::max(1.0, t.press), 100 * t.prs_blz / std::max(1.0, t.press),
                    t.sk_p / std::max(1.0, t.sk_gap_n), t.sk_gap / std::max(1.0, t.sk_gap_n), 100 * t.sk_eng / std::max(1.0, t.sk_gap_n));
        std::printf("  pocket: rushers' depth behind the line (yd) while he holds it - tackles %.2f at 1.5 s, %.2f at 2.5 s (engaged %.0f%%); ends %.2f, %.2f (engaged %.0f%%)\n",
                    t.pk[0][1][0] / std::max(1.0, t.pk[0][1][1]), t.pk[1][1][0] / std::max(1.0, t.pk[1][1][1]), 100 * t.pk[1][1][2] / std::max(1.0, t.pk[1][1][1]),
                    t.pk[0][0][0] / std::max(1.0, t.pk[0][0][1]), t.pk[1][0][0] / std::max(1.0, t.pk[1][0][1]), 100 * t.pk[1][0][2] / std::max(1.0, t.pk[1][0][1]));
        for (int y = 1; y >= 0; --y) {
            const double n = std::max(1.0, t.pq[y][2]);
            std::printf("  at a pressure by the %s: the QB %.2f yd deep (inside 5.5 yd %.0f%%), the rusher %.2f, at %.2f s; he was already on the move (escaped or scrambling) %.0f%%; under centre %.0f%%, play-action %.0f%%\n",
                        y ? "tackles" : "ends", t.pq[y][0] / n, 100 * t.pq[y][7] / n, t.pq[y][1] / n, t.pq[y][3] / n, 100 * t.pq[y][4] / n, 100 * t.pq[y][5] / n, 100 * t.pq[y][6] / n);
        }
        const double rn = std::max(1.0, t.rd[0] + t.rd[1] + t.rd[2]);
        std::printf("  throws at a receiver: first read (or hot) %.0f%%, a later read %.0f%%, the back %.0f%% (NFL 76 / 11 / 13)\n", 100 * t.rd[0] / rn, 100 * t.rd[1] / rn, 100 * t.rd[2] / rn);
        {
            const char* wn[7] = {"hot", "read 1", "later read", "checkdown", "pressure", "clock", "other"};
            for (int b = 0; b < 2; ++b) {
                double n = 0;
                for (double v : t.why[b]) n += v;
                std::printf("    why thrown, %s:", b ? "to the back" : "to the others");
                for (int k = 0; k < 7; ++k) std::printf(" %s %.0f%%", wn[k], 100 * t.why[b][k] / std::max(1.0, n));
                std::printf("\n");
            }
            double n = 0;
            for (double v : t.bkr) n += v;
            std::printf("    the back's targets by route:");
            for (int k = 0; k < 20; ++k) if (t.bkr[k] > 0) std::printf(" %s %.0f%%", to_string(Route(k)), 100 * t.bkr[k] / std::max(1.0, n));
            std::printf("\n");
        }
        std::printf("  target's nearest defender at the throw %.2f yd (NFL ~3.4, not firm), 3+ yd %.0f%%; at the catch point %.2f yd (NFL Next Gen Stats ~3), under 1 yd %.1f%% (tight window, NFL ~15%%)\n",
                    t.sep / std::max(1.0, t.sep_n), 100 * t.sep_open / std::max(1.0, t.sep_n), t.csep / std::max(1.0, t.csep_n), 100 * t.sep_tight / std::max(1.0, t.csep_n));
        std::printf("    at the catch point by target: outside WR %.2f, slot WR %.2f, tight end %.2f, 2nd TE / FB %.2f, back %.2f yd\n", t.sep_pos[0][0] / std::max(1.0, t.sep_pos[0][1]),
                    t.sep_pos[1][0] / std::max(1.0, t.sep_pos[1][1]), t.sep_pos[2][0] / std::max(1.0, t.sep_pos[2][1]), t.sep_pos[3][0] / std::max(1.0, t.sep_pos[3][1]),
                    t.sep_pos[4][0] / std::max(1.0, t.sep_pos[4][1]));
        std::printf("    by route (at the throw -> at the catch point, share tight, share of targets):");
        for (int k = 0; k < 20; ++k)
            if (t.rsep[k][1] > 0) std::printf(" %s %.1f -> %.1f (%.0f%%, %.0f%%);", to_string(Route(k)), t.rsep[k][3] / t.rsep[k][1], t.rsep[k][0] / t.rsep[k][1], 100 * t.rsep[k][2] / t.rsep[k][1], 100 * t.rsep[k][1] / std::max(1.0, t.csep_n));
        std::printf("\n");
        std::printf("    by coverage:");
        for (int k = 0; k < kCoverageCount; ++k)
            if (t.sep_cov[k][1] > 0) std::printf(" %s %.1f -> %.2f yd (%.0f%%, tight %.0f%%);", to_string(Coverage(k)), t.sep_cov[k][3] / t.sep_cov[k][1], t.sep_cov[k][0] / t.sep_cov[k][1], 100 * t.sep_cov[k][1] / std::max(1.0, t.csep_n), 100 * t.sep_cov[k][2] / t.sep_cov[k][1]);
        std::printf("\n");
    }
    std::printf("under centre %.1f%% of dropbacks (NFL ~20%%); play-action %.1f%% of dropbacks, under centre on %.1f%% of the thrown ones\n", 100 * t.uc / t.drop,
                100 * t.pa / t.drop, 100 * t.uc_pa / std::max(1.0, t.pa));
    std::printf("sack rate: from the gun %.1f%%, from under centre %.1f%%; on play-action %.1f%%\n", 100 * (t.sack - t.uc_sack) / std::max(1.0, t.drop - t.uc),
                100 * t.uc_sack / std::max(1.0, t.uc), 100 * t.pa_sack / std::max(1.0, t.pa));
    // #98: play-action's lift (yards a dropback, sacks and scrambles in) over the straight dropbacks from the same
    // alignment and situation.
    std::printf("play-action lift (yards a dropback, PA vs straight; #98 soak: under centre ~4-5x the gun's in light personnel, ~none on 3rd and long):\n");
    const char* an[3] = {"gun, 10/11 personnel", "gun, heavy (2 TE or 2 backs)", "under centre"};
    for (int z = 0; z < 2; ++z)
        for (int y = 0; y < 3; ++y) {
            const double* p = t.pa_t[1][y][z];
            const double* q = t.pa_t[0][y][z];
            const double pa = p[1] / std::max(1.0, p[0]), st = q[1] / std::max(1.0, q[0]);
            std::printf("  %-14s %-30s PA %6.2f (%5.0f)  straight %6.2f (%6.0f)  lift %+5.2f\n", z == 0 ? "early downs" : "3rd/4th & 7+", an[y], pa, p[0], st, q[0], pa - st);
        }
    {
        double pn = 0, py = 0, sn = 0, sy = 0;
        for (int y = 0; y < 3; ++y)
            for (int z = 0; z < 2; ++z) { pn += t.pa_t[1][y][z][0]; py += t.pa_t[1][y][z][1]; sn += t.pa_t[0][y][z][0]; sy += t.pa_t[0][y][z][1]; }
        std::printf("  all: PA %.2f, straight %.2f, lift %+.2f (#98 soak: about +1)\n", py / std::max(1.0, pn), sy / std::max(1.0, sn), py / std::max(1.0, pn) - sy / std::max(1.0, sn));
    }
    std::printf("pump fakes: %.1f%% of dropbacks; %.2f biters a pump, %.2f s fooled each; %.2f yards a pumped dropback\n", 100 * t.pump[0] / std::max(1.0, t.drop),
                t.pump[1] / std::max(1.0, t.pump[0]), t.pump[2] / std::max(1.0, t.pump[1]), t.pump[3] / std::max(1.0, t.pump[0]));
    std::printf("by drop:\n");
    const char* dn[3] = {"quick (1-step)", "rhythm (3-step)", "deep (5-step)"};
    for (int d = 0; d < 3; ++d) row(dn[d], t.ttt[nc + std::size_t(d)]);
    std::printf("by read step:\n");
    const char* kn[kKinds] = {"pre-snap hot", "first read", "second read", "third read", "fourth+ read", "to the back", "pressured", "clean pocket", "from the gun", "from under centre"};
    for (int k = 0; k < kKinds; ++k) row(kn[k], t.ttt[nc + kDrops + std::size_t(k)]);
    std::printf("by concept:\n");
    for (std::size_t c = 0; c < nc; ++c) {
        row(book[c].name, t.ttt[c]);
        const auto& x = t.cs[std::min<std::size_t>(c, 31)];
        if (x[2] > 0) std::printf("      sacks: gun %.1f%% of %.0f, under centre %.1f%% of %.0f\n", 100 * x[1] / std::max(1.0, x[0]), x[0], 100 * x[3] / x[2], x[2]);
        const auto& y = t.cy[std::min<std::size_t>(c, 31)];
        if (y[0] > 0) std::printf("      %.2f yards a dropback (%.0f)%s", y[1] / y[0], y[0], y[2] > 0 ? "" : "\n");
        if (y[2] > 0) std::printf("; flipped on %.0f%%: %.2f yards, as drawn %.2f\n", 100 * y[2] / y[0], y[3] / y[2], (y[1] - y[3]) / std::max(1.0, y[0] - y[2]));
        const auto& q = t.cc[std::min<std::size_t>(c, 31)];
        if (q[0] > 0) std::printf("      passes %.0f: %.1f%% complete, %.2f yards an attempt, %.2f%% intercepted\n", q[0], 100 * q[1] / q[0], q[2] / q[0], 100 * q[3] / q[0]);
    }
    std::printf("targets by receiver: A (WR1) %.1f%%, B %.1f%%, X %.1f%%, Y (WR2) %.1f%%, the back %.1f%%\n", 100 * t.by_rcv[0] / t.tgt[5], 100 * t.by_rcv[1] / t.tgt[5], 100 * t.by_rcv[2] / t.tgt[5], 100 * t.by_rcv[3] / t.tgt[5], 100 * t.by_rcv[4] / t.tgt[5]);
    std::printf("target shares (thrown at a receiver): outside WR %.1f%%, slot WR %.1f%%, tight end %.1f%%, 2nd TE / FB %.1f%%, back %.1f%%\n",
                100 * t.tgt[0] / t.tgt[5], 100 * t.tgt[1] / t.tgt[5], 100 * t.tgt[2] / t.tgt[5], 100 * t.tgt[3] / t.tgt[5], 100 * t.tgt[4] / t.tgt[5]);
    {
        const char* pn[5] = {"outside WR", "slot WR", "tight end", "2nd TE / FB", "back"};
        for (int k = 0; k < 5; ++k)
            if (t.tgt[k] > 0) std::printf("  %-12s caught %4.1f%% of targets, %4.1f yards per target\n", pn[k], 100 * t.cmp[k] / t.tgt[k], t.yds[k] / t.tgt[k]);
        std::printf("by the target's route (as drawn): targets, caught, yards per target, intercepted\n");
        for (int k = 0; k < 20; ++k)
            if (t.rt[k][0] > 0)
                std::printf("  %-10s %6.0f  %5.1f%%  %5.2f  %4.2f%%\n", to_string(Route(k)), t.rt[k][0], 100 * t.rt[k][1] / t.rt[k][0], t.rt[k][2] / t.rt[k][0], 100 * t.rt[k][3] / t.rt[k][0]);
    }
    std::printf("average depth of target %.1f yards past the line (NFL ~7.5-8)\n", t.air / t.air_n);
    return 0;
}

// QB realism step 1: the tight end's grid value split into catching and blocking (99 each, paired seeds).
int run_te_split(int games)
{
    const auto base = run(games, false, nullptr);
    struct P { const char* name; std::function<void(Team&)> mod; };
    const P parts[3] = {
        {"receiving only (route_running, hands, speed, release, ball_skills, anticipation)", [](Team& t) {
             skill(t.tight_end, 99, {&S::route_running, &S::hands, &S::speed, &S::release, &S::ball_skills, &S::anticipation});
             apply_profile("TE", t, 99);
         }},
        {"blocking only (te_block)", [](Team& t) { line(t.te_block, 99, {&L::strength, &L::technique, &L::footwork, &L::anticipation}); }},
        {"both (the grid's setter)", [](Team& t) {
             for (const Slot& s : slots())
                 if (std::string(s.id) == "TE") s.set(t, 99);
         }},
    };
    for (const P& p : parts) {
        const Cell c = compare(base, run(games, false, p.mod));
        std::printf("TE 99 %-80s %+.2f points a game (se %.2f), pass yards an attempt %.2f, a carry %.2f\n", p.name, c.margin, c.se, c.avg.ypa, c.avg.ypc);
    }
    return 0;
}

// One-on-one pass rush (#34 step 4): a tackle (the grid's OL setter) at 60 / 75 / 99 against an end
// (the edge setter) at 60 / 75 / 99, rusher win rate (sack, pressure, blocker down, hold) and sack rate.
int run_line_drill(int reps)
{
    const int lv[3] = {60, 75, 99};
    std::printf("rusher wins (sacks) - rows: the tackle, columns: the end\n            end 60          end 75          end 99\n");
    for (int bi = 0; bi < 3; ++bi) {
        std::printf("tackle %2d ", lv[bi]);
        for (int ri = 0; ri < 3; ++ri) {
            LinemanRatings b = LinemanRatings::overall(75, 140), r = LinemanRatings::overall(75, 120);
            line(b, lv[bi], {&L::strength, &L::footwork, &L::technique, &L::balance, &L::anticipation, &L::speed, &L::power_moves});
            line(r, lv[ri], {&L::finesse_moves, &L::footwork, &L::technique, &L::speed, &L::power_moves, &L::strength, &L::pursuit});
            std::atomic<int> wins{0}, sacks{0};
            par_for(reps, [&](int i) {
                DrillSetup s;
                s.blocker = b;
                s.rusher = r;
                s.style = RushStyle::Balanced;
                s.seed = 5000 + std::uint64_t(i) * 31;
                const DrillReport d = PassRushDrill(s).run();
                if (rusher_won(d.outcome)) ++wins;
                if (d.outcome == DrillOutcome::Sack) ++sacks;
            });
            std::printf("   %5.1f%% (%4.1f%%)", 100.0 * wins / reps, 100.0 * sacks / reps);
        }
        std::printf("\n");
    }
    return 0;
}

// Special teams in games (backlog #48): every live kick of N even-team games, replayed from its record
// (deterministic), against the NFL (docs/research/special-teams-numbers.md; 2025 rules).
int run_kicks(int games)
{
    struct Acc {
        double ko_long = 0, ko_long_oob = 0, ko_long_kicker = 0, ko_long_behind = 0;
        double ko_long_by[10] = {};
        double ko = 0, ko_ret = 0, ko_tb = 0, ko_start = 0, ko_yds = 0, ko_40 = 0, ko_td = 0, ko_short = 0, ko_max = 0, ko_60 = 0;
        double pu = 0, pu_ret = 0, pu_fair = 0, pu_down = 0, pu_oob = 0, pu_tb = 0, pu_in20 = 0, pu_yds = 0, pu_0_4 = 0, pu_5_9 = 0, pu_10_19 = 0,
               pu_20 = 0, pu_40 = 0, pu_td = 0, pu_gross = 0, pu_net = 0, pu_blk = 0, pu_muff = 0;
    };
    std::vector<Acc> out(static_cast<std::size_t>(games));
    par_for(games, [&](int g) {
        GameSetup gs;
        gs.teams[0] = even_team("Home");
        gs.teams[1] = even_team("Away");
        gs.seed = 41000ULL + std::uint64_t(g) * 7919ULL;
        Game game(gs);
        game.play_all();
        Acc& a = out[std::size_t(g)];
        for (const KickRecord& k : game.kicks()) {
            if (k.field_goal) continue;
            const KickReport r = KickPlay(k.setup).run();
            const bool returned = r.result == KickResult::Returned || r.result == KickResult::ReturnTD;
            if (k.setup.type == KickType::Kickoff) {
                a.ko += 1;
                a.ko_ret += returned;
                a.ko_tb += r.result == KickResult::Touchback;
                a.ko_short += r.result == KickResult::Short || r.result == KickResult::OutOfBounds;
                a.ko_start += r.result == KickResult::ReturnTD ? 0 : r.spot;
                if (returned) {
                    a.ko_yds += r.return_yards;
                    a.ko_40 += r.return_yards >= 40;
                    if (r.return_yards >= 40 && r.result == KickResult::Returned) {
                        a.ko_long += 1;
                        a.ko_long_oob += r.return_end == 1;
                        a.ko_long_kicker += r.end_by == 10;
                        a.ko_long_behind += r.end_behind;
                        if (r.end_by >= 0 && r.end_by < 10) a.ko_long_by[r.end_by] += 1;
                    }
                    a.ko_60 += r.return_yards >= 60;
                    a.ko_max = std::max(a.ko_max, double(r.return_yards));
                    a.ko_td += r.result == KickResult::ReturnTD;
                }
            } else {
                a.pu += 1;
                a.pu_ret += returned;
                a.pu_fair += r.result == KickResult::FairCatch;
                a.pu_down += r.result == KickResult::Downed;
                a.pu_oob += r.result == KickResult::OutOfBounds;
                a.pu_tb += r.result == KickResult::Touchback;
                a.pu_blk += r.result == KickResult::Blocked;
                a.pu_muff += r.result == KickResult::MuffLost;
                a.pu_in20 += r.result != KickResult::ReturnTD && r.result != KickResult::Blocked && r.spot <= 20;
                a.pu_gross += r.gross;
                a.pu_net += k.setup.spot - (r.result == KickResult::ReturnTD ? 100 : r.spot) - 0; // yards from the LOS to the receivers' start
                if (returned) {
                    const double y = r.return_yards;
                    a.pu_yds += y;
                    a.pu_0_4 += y < 5;
                    a.pu_5_9 += y >= 5 && y < 10;
                    a.pu_10_19 += y >= 10 && y < 20;
                    a.pu_20 += y >= 20;
                    a.pu_40 += y >= 40;
                    a.pu_td += r.result == KickResult::ReturnTD;
                }
            }
        }
    });
    Acc t;
    for (const Acc& a : out) {
        const double* s = &a.ko_long;
        double* d = &t.ko_long;
        for (std::size_t k = 0; k < sizeof(Acc) / sizeof(double); ++k) d[k] += s[k];
    }
    double ko_max = 0;
    for (const Acc& a : out) ko_max = std::max(ko_max, a.ko_max);
    std::printf("special teams, %d games (%.0f kickoffs, %.0f punts; NFL 2025 in brackets)\n", games, t.ko, t.pu);
    std::printf("          (kick returns of 60+ %.2f%%, the longest %.0f yd; of 40+ not scoring %.0f: out of bounds %.0f%%, the kicker nearest %.0f%%)\n",
                100 * t.ko_60 / t.ko_ret, ko_max, t.ko_long, 100 * t.ko_long_oob / std::max(1.0, t.ko_long), 100 * t.ko_long_kicker / std::max(1.0, t.ko_long));
    std::printf("          (... from behind %.0f%%; by coverer", 100 * t.ko_long_behind / std::max(1.0, t.ko_long));
    for (int i = 0; i < 10; ++i) std::printf(" %.0f", t.ko_long_by[i]);
    std::printf(")\n");
    std::printf("kickoffs: returned %4.1f%% (74.5)  touchback %4.1f%% (20.7)  short / out %4.1f%%  start %4.1f (31.0)\n", 100 * t.ko_ret / t.ko,
                100 * t.ko_tb / t.ko, 100 * t.ko_short / t.ko, t.ko_start / (t.ko - t.ko_td));
    std::printf("          return %4.1f yd (25.9)  40+ %4.1f%% (4.2)  TD %4.2f%% of returns (0.3), %.2f a team-season\n", t.ko_yds / t.ko_ret, 100 * t.ko_40 / t.ko_ret,
                100 * t.ko_td / t.ko_ret, t.ko_td / (2.0 * games) * 17);
    std::printf("punts: returned %4.1f%% (43)  fair %4.1f%% (27)  downed %4.1f%% (12)  out %4.1f%% (10)  touchback %4.1f%% (7.6)  blocked %4.2f%% (0.5)  muffed %4.2f%%\n",
                100 * t.pu_ret / t.pu, 100 * t.pu_fair / t.pu, 100 * t.pu_down / t.pu, 100 * t.pu_oob / t.pu, 100 * t.pu_tb / t.pu, 100 * t.pu_blk / t.pu,
                100 * t.pu_muff / t.pu);
    std::printf("       inside the 20 %4.1f%% (40)  gross %4.1f (47.4)  net %4.1f (41.4)\n", 100 * t.pu_in20 / t.pu, t.pu_gross / t.pu, t.pu_net / t.pu);
    std::printf("       return %4.1f yd (10.2)  0-4 %4.1f%%  5-9 %4.1f%%  10-19 %4.1f%%  20+ %4.1f%% (9)  40+ %4.1f%% (2-3.6)  TD %4.2f%% of returns (1-1.8)\n",
                t.pu_yds / t.pu_ret, 100 * t.pu_0_4 / t.pu_ret, 100 * t.pu_5_9 / t.pu_ret, 100 * t.pu_10_19 / t.pu_ret, 100 * t.pu_20 / t.pu_ret,
                100 * t.pu_40 / t.pu_ret, 100 * t.pu_td / t.pu_ret);
    return 0;
}

// QB realism step 6: a QB's stat line against real distributions, for an average QB and a few
// profiles (the home QB set, everything else even; N full games each; only the home offense
// counted). Writes docs/tuning-qbrealism.txt. Real figures: deep (20+ air yards) 39.6% complete
// (PFF, 2025), behind the line ~78.5% (Football Perspective, 2012); the rest est.
namespace qbreal {
struct Line {
    double drop = 0, sack = 0, scr = 0, away = 0, att = 0, comp = 0, ints = 0, yds = 0, air = 0, air_n = 0, ttt = 0, ttt_n = 0;
    double b_att[4] = {0, 0, 0, 0}, b_comp[4] = {0, 0, 0, 0}, b_yds[4] = {0, 0, 0, 0}; // behind the line, 0-9, 10-19, 20+
};

Line play(int games, const std::function<void(QbRatings&)>& set)
{
    std::vector<Line> out(static_cast<std::size_t>(games));
    par_for(games, [&](int g) {
        GameSetup gs;
        gs.teams[0] = even_team("Home");
        gs.teams[1] = even_team("Away");
        if (set) set(gs.teams[0].qb);
        gs.seed = 61000ULL + std::uint64_t(g) * 7919ULL;
        Game game(gs);
        Line& a = out[std::size_t(g)];
        for (int guard = 0; guard < 2000 && !game.over(); ++guard) {
            const PassSetup ps = game.setup_for_next();
            if (game.over()) break;
            if (!game.pending()) continue;
            const int off = game.state().offense;
            const PassReport r = PassPlay(ps).run();
            game.apply(r);
            if (off != 0 || ps.run >= 0 || ps.play < 0) continue;
            a.drop += 1;
            a.sack += r.outcome == PassOutcome::Sack;
            a.scr += r.scramble;
            a.away += r.thrown_away;
            if (r.time_to_throw > 0 && !r.scramble && r.outcome != PassOutcome::Sack) {
                a.ttt += r.time_to_throw;
                a.ttt_n += 1;
            }
            if (r.outcome != PassOutcome::Complete && r.outcome != PassOutcome::Incomplete && r.outcome != PassOutcome::Interception) continue;
            const bool caught = r.outcome == PassOutcome::Complete;
            const double y = caught ? double(r.yards) / kMetresPerYard : 0.0;
            a.att += 1;
            a.comp += caught;
            a.ints += r.outcome == PassOutcome::Interception;
            a.yds += y;
            if (r.thrown_away) continue;
            a.air += r.throw_depth;
            a.air_n += 1;
            const int b = r.throw_depth < 0 ? 0 : r.throw_depth < 10 ? 1 : r.throw_depth < 20 ? 2 : 3;
            a.b_att[b] += 1;
            a.b_comp[b] += caught;
            a.b_yds[b] += y;
        }
    });
    Line t;
    for (const Line& a : out) {
        t.drop += a.drop; t.sack += a.sack; t.scr += a.scr; t.away += a.away; t.att += a.att; t.comp += a.comp; t.ints += a.ints; t.yds += a.yds;
        t.air += a.air; t.air_n += a.air_n; t.ttt += a.ttt; t.ttt_n += a.ttt_n;
        for (int k = 0; k < 4; ++k) { t.b_att[k] += a.b_att[k]; t.b_comp[k] += a.b_comp[k]; t.b_yds[k] += a.b_yds[k]; }
    }
    return t;
}
} // namespace qbreal

int run_qbrealism(int games)
{
    using qbreal::Line;
    struct Profile {
        const char* name;
        std::function<void(QbRatings&)> set;
    };
    const auto all = [](QbRatings& q, int v) { q.arm = q.accuracy = q.decisions = q.pocket = v; };
    const Profile profiles[] = {
        {"average (75, tendencies 10)", [&](QbRatings& q) { all(q, 75); }},
        {"elite (90)", [&](QbRatings& q) { all(q, 90); }},
        {"poor (60)", [&](QbRatings& q) { all(q, 60); }},
        {"gunslinger (75; throws deep 18, aggression 16)", [&](QbRatings& q) { all(q, 75); q.throws_deep = tendency_100(18); q.aggression = tendency_100(16); }},
        {"game manager (75; throws deep 4, aggression 5, throw away 15)",
         [&](QbRatings& q) { all(q, 75); q.throws_deep = tendency_100(4); q.aggression = tendency_100(5); q.throw_away = tendency_100(15); }},
        {"scrambler (75; scramble 18)", [&](QbRatings& q) { all(q, 75); q.scramble = tendency_100(18); }},
    };
    struct Target {
        const char* name;
        double lo, hi;
        const char* src;
    };
    // The real ranges for an average starter; the average profile is judged on these.
    const Target tg[] = {
        {"completion %", 62, 68, "NFL 2023-25 ~64-66%"},
        {"yards an attempt", 6.5, 7.5, "NFL ~6.9-7.1"},
        {"interceptions % of attempts", 1.8, 2.8, "NFL ~2.2-2.5%"},
        {"sacks % of dropbacks", 6.0, 8.0, "NFL ~6.5-7%"},
        {"scrambles % of dropbacks", 4.0, 6.5, "NFL ~4.5-6% (research 12 7.2)"},
        {"throwaways % of dropbacks", 3.0, 5.0, "NFL ~3-5% (research 12 7.3)"},
        {"depth of target (yd)", 6.5, 9.5, "NFL starters ~6.5-9.5"},
        {"time to throw (s)", 2.6, 3.1, "NFL ~2.8 s (PFF, Next Gen)"},
        {"complete, behind the line %", 72, 85, "~78.5% (Football Perspective)"},
        {"complete, 0-9 yd %", 68, 78, "est. ~70-75%"},
        {"complete, 10-19 yd %", 50, 62, "est. ~55-60%"},
        {"complete, 20+ yd %", 33, 46, "39.6% (PFF, 2025)"},
    };
    constexpr int kRows = 12;
    const auto vals = [](const Line& t, double v[kRows]) {
        v[0] = 100 * t.comp / t.att;
        v[1] = t.yds / t.att;
        v[2] = 100 * t.ints / t.att;
        v[3] = 100 * t.sack / t.drop;
        v[4] = 100 * t.scr / t.drop;
        v[5] = 100 * t.away / t.drop;
        v[6] = t.air / t.air_n;
        v[7] = t.ttt / t.ttt_n;
        for (int k = 0; k < 4; ++k) v[8 + k] = 100 * t.b_comp[k] / std::max(1.0, t.b_att[k]);
    };
    std::string out;
    char buf[512];
    std::snprintf(buf, sizeof buf, "QB realism (QB realism step 6): %d full games a profile, the home QB set, everything else even; his own dropbacks only.\n\n", games);
    out += buf;
    std::vector<std::array<double, kRows>> rows;
    std::vector<Line> lines;
    for (const Profile& p : profiles) {
        lines.push_back(qbreal::play(games, p.set));
        std::array<double, kRows> v{};
        vals(lines.back(), v.data());
        rows.push_back(v);
    }
    std::snprintf(buf, sizeof buf, "%-30s %9s %9s %9s %9s %9s %9s   %-6s %s\n", "", "average", "elite", "poor", "gunsling", "game mgr", "scramblr", "judged", "real");
    out += buf;
    int off = 0;
    for (int k = 0; k < kRows; ++k) {
        const bool ok = rows[0][std::size_t(k)] >= tg[k].lo && rows[0][std::size_t(k)] <= tg[k].hi;
        off += ok ? 0 : 1;
        std::snprintf(buf, sizeof buf, "%-30s %9.2f %9.2f %9.2f %9.2f %9.2f %9.2f   %-6s %s (%.4g-%.4g)\n", tg[k].name, rows[0][std::size_t(k)], rows[1][std::size_t(k)],
                      rows[2][std::size_t(k)], rows[3][std::size_t(k)], rows[4][std::size_t(k)], rows[5][std::size_t(k)], ok ? "OK" : "OFF", tg[k].src, tg[k].lo, tg[k].hi);
        out += buf;
    }
    out += "\nYards an attempt by depth (incompletions as 0), and that depth's share of attempts:\n";
    const char* bn[4] = {"behind the line", "0-9 yd", "10-19 yd", "20+ yd"};
    for (int b = 0; b < 4; ++b) {
        std::snprintf(buf, sizeof buf, "  %-16s", bn[b]);
        out += buf;
        for (const Line& t : lines) {
            std::snprintf(buf, sizeof buf, " %6.2f (%4.1f%%)", t.b_yds[b] / std::max(1.0, t.b_att[b]), 100 * t.b_att[b] / std::max(1.0, t.att));
            out += buf;
        }
        out += "\n";
    }
    out += "\nProfiles:";
    for (const Profile& p : profiles) {
        out += " ";
        out += p.name;
        out += ";";
    }
    std::snprintf(buf, sizeof buf, "\nAverage QB: %d of %d lines outside the real range.\n", off, kRows);
    out += buf;
    std::fputs(out.c_str(), stdout);
    if (FILE* f = std::fopen("docs/tuning-qbrealism.txt", "w")) {
        std::fputs(out.c_str(), f);
        std::fclose(f);
    }
    return 0;
}

// Tendencies step 7: the soak checks (#74's table). Every player on both teams gets random tendencies
// (10 + a bell-curve roll, sd 3, kept to 1..20 - about two in three within +-3, the ends rare; #74 A3's
// shape without the leans, which are management's), and N home QBs (with their teams) play G games each.
// Writes docs/tuning-tendencies.txt.
namespace soak {
struct Rec {
    double t_deep = 0, t_agg = 0, t_scr = 0, t_away = 0, d_hawk = 0, d_hit = 0, d_sack = 0;
    double drop = 0, throws = 0, depth = 0, att = 0, ints = 0, scr = 0, away = 0, sacks = 0;
    double opp_att = 0, opp_ints = 0, opp_big = 0, opp_comp = 0, tk_att = 0, tk_miss = 0, ff = 0, opp_plays = 0;
    double pf = 0, pa = 0, games = 0;
};

int roll20(Pcg32& r)
{
    // A bell curve from the sum of three uniforms (sd ~3 after scaling), around 10.
    const double u = (r.next_unit() + r.next_unit() + r.next_unit() - 1.5) * 6.0;
    const int t = static_cast<int>(std::lround(10 + u));
    return t < 1 ? 1 : (t > 20 ? 20 : t);
}

void randomise(Team& t, Pcg32& r)
{
    auto skill = [&](SkillRatings& s) {
        for (int* v : {&s.aggression, &s.ball_hawk, &s.hit_or_wrap, &s.seeks_contact, &s.over_middle, &s.bounce, &s.patience, &s.fair_catch, &s.shoots_gaps,
                       &s.reach_for_it, &s.willingness})
            *v = tendency_100(roll20(r));
    };
    for (SkillRatings& s : t.receivers) skill(s);
    skill(t.tight_end);
    for (SkillRatings& s : t.defenders) skill(s);
    for (SkillRatings& s : t.backers) skill(s);
    skill(t.returner);
    for (LinemanRatings& l : t.rush) l.goes_for_sack = tendency_100(roll20(r));
    for (int* v : {&t.qb.aggression, &t.qb.throws_deep, &t.qb.scramble, &t.qb.throw_away, &t.qb.seeks_contact}) *v = tendency_100(roll20(r));
}
} // namespace soak

int run_soak(int qbs, int games_each)
{
    using soak::Rec;
    std::vector<Rec> recs(static_cast<std::size_t>(qbs));
    par_for(qbs, [&](int q) {
        Pcg32 r(0x50a4ULL + std::uint64_t(q) * 0x9E3779B97F4A7C15ULL, 0x7e9dULL);
        Team home = even_team("Home");
        soak::randomise(home, r);
        Rec& a = recs[std::size_t(q)];
        a.t_deep = home.qb.throws_deep;
        a.t_agg = home.qb.aggression;
        a.t_scr = home.qb.scramble;
        a.t_away = home.qb.throw_away;
        for (const SkillRatings& s : home.defenders) {
            a.d_hawk += s.ball_hawk / 7.0;
            a.d_hit += s.hit_or_wrap / 7.0;
        }
        for (const LinemanRatings& l : home.rush) a.d_sack += l.goes_for_sack / 4.0;
        for (int g = 0; g < games_each; ++g) {
            GameSetup gs;
            gs.teams[0] = home;
            gs.teams[1] = even_team("Away");
            soak::randomise(gs.teams[1], r);
            gs.seed = 71000ULL + std::uint64_t(q) * 1009ULL + std::uint64_t(g) * 7919ULL;
            Game game(gs);
            for (int guard = 0; guard < 2000 && !game.over(); ++guard) {
                const PassSetup ps = game.setup_for_next();
                if (game.over()) break;
                if (!game.pending()) continue;
                const int off = game.state().offense;
                const PassReport rep = PassPlay(ps).run();
                game.apply(rep);
                const bool pass = rep.outcome == PassOutcome::Complete || rep.outcome == PassOutcome::Incomplete || rep.outcome == PassOutcome::Interception;
                if (off == 0) {
                    if (ps.run >= 0 || ps.play < 0) continue;
                    a.drop += 1;
                    a.sacks += rep.outcome == PassOutcome::Sack;
                    a.scr += rep.scramble;
                    a.away += rep.thrown_away;
                    if (!pass) continue;
                    a.att += 1;
                    a.ints += rep.outcome == PassOutcome::Interception;
                    if (!rep.thrown_away) {
                        a.throws += 1;
                        a.depth += rep.throw_depth;
                    }
                } else {
                    a.opp_plays += 1;
                    a.tk_att += rep.tackling.attempts;
                    a.tk_miss += rep.tackling.misses;
                    a.ff += rep.fumbled;
                    if (!pass || rep.thrown_away) continue;
                    a.opp_att += 1;
                    a.opp_ints += rep.outcome == PassOutcome::Interception;
                    a.opp_comp += rep.outcome == PassOutcome::Complete;
                    a.opp_big += rep.outcome == PassOutcome::Complete && rep.yards >= 20;
                }
            }
            a.pf += game.state().score[0];
            a.pa += game.state().score[1];
            a.games += 1;
        }
    });
    std::string out;
    char buf[400];
    std::snprintf(buf, sizeof buf, "Tendency soak (tendencies step 7): %d home teams with random tendencies (10 + a bell-curve roll, sd ~3) for every player, %d games each against a random-tendency opponent; ratings all 75.\n\n", qbs, games_each);
    out += buf;
    // QB depth of target across the QBs.
    std::vector<double> adot;
    for (const Rec& a : recs) adot.push_back(a.depth / std::max(1.0, a.throws));
    std::vector<double> sorted = adot;
    std::sort(sorted.begin(), sorted.end());
    auto pct = [&](double p) { return sorted[std::min(sorted.size() - 1, static_cast<std::size_t>(p * double(sorted.size())))]; };
    std::snprintf(buf, sizeof buf, "QB depth of target across %d QBs: lowest %.1f, 10th %.1f, median %.1f, 90th %.1f, highest %.1f yd (real starters ~6.5-9.5)\n", qbs,
                  sorted.front(), pct(0.1), pct(0.5), pct(0.9), sorted.back());
    out += buf;
    // Quartiles by a key, and a measure in each.
    auto by_quartile = [&](const char* name, auto key, auto num, auto den, const char* unit, double scale) {
        std::vector<std::size_t> idx(recs.size());
        for (std::size_t i = 0; i < idx.size(); ++i) idx[i] = i;
        std::sort(idx.begin(), idx.end(), [&](std::size_t x, std::size_t y) { return key(recs[x]) < key(recs[y]); });
        std::string line = std::string("  ") + name + ": ";
        for (int qq = 0; qq < 4; ++qq) {
            double n = 0, d = 0, k = 0;
            const std::size_t lo = idx.size() * std::size_t(qq) / 4, hi = idx.size() * std::size_t(qq + 1) / 4;
            for (std::size_t i = lo; i < hi; ++i) {
                n += num(recs[idx[i]]);
                d += den(recs[idx[i]]);
                k += key(recs[idx[i]]);
            }
            std::snprintf(buf, sizeof buf, "%s%.2f%s (tendency %.0f)", qq ? " | " : "", scale * n / std::max(1.0, d), unit, k / double(hi - lo));
            line += buf;
        }
        out += line + "\n";
    };
    out += "\nBy quartile of the tendency (lowest quarter of teams first; the tendency's average on 0-100 in brackets):\n";
    by_quartile("scrambles by QB scramble", [](const Rec& a) { return a.t_scr; }, [](const Rec& a) { return a.scr; }, [](const Rec& a) { return a.drop; }, "%", 100);
    by_quartile("interceptions by QB throws deep + aggression", [](const Rec& a) { return a.t_deep + a.t_agg; }, [](const Rec& a) { return a.ints; },
                [](const Rec& a) { return a.att; }, "%", 100);
    by_quartile("depth of target by QB throws deep", [](const Rec& a) { return a.t_deep; }, [](const Rec& a) { return a.depth; }, [](const Rec& a) { return a.throws; },
                " yd", 1);
    by_quartile("throwaways by QB throw away", [](const Rec& a) { return a.t_away; }, [](const Rec& a) { return a.away; }, [](const Rec& a) { return a.drop; }, "%", 100);
    by_quartile("defence's interceptions by ball hawk", [](const Rec& a) { return a.d_hawk; }, [](const Rec& a) { return a.opp_ints; },
                [](const Rec& a) { return a.opp_att; }, "%", 100);
    by_quartile("20+ yd completions allowed by ball hawk", [](const Rec& a) { return a.d_hawk; }, [](const Rec& a) { return a.opp_big; },
                [](const Rec& a) { return a.opp_att; }, "%", 100);
    by_quartile("forced fumbles a game by hit or wrap", [](const Rec& a) { return a.d_hit; }, [](const Rec& a) { return a.ff; }, [](const Rec& a) { return a.games; }, "",
                1);
    by_quartile("missed tackles by hit or wrap", [](const Rec& a) { return a.d_hit; }, [](const Rec& a) { return a.tk_miss; }, [](const Rec& a) { return a.tk_att; }, "%",
                100);
    by_quartile("points margin a game by QB throws deep", [](const Rec& a) { return a.t_deep; }, [](const Rec& a) { return a.pf - a.pa; },
                [](const Rec& a) { return a.games; }, "", 1);
    by_quartile("points margin a game by ball hawk", [](const Rec& a) { return a.d_hawk; }, [](const Rec& a) { return a.pf - a.pa; }, [](const Rec& a) { return a.games; },
                "", 1);
    double pf = 0, games = 0, drop = 0, sacks = 0, scr = 0, away = 0, att = 0, ints = 0;
    for (const Rec& a : recs) {
        pf += a.pf + a.pa;
        games += 2 * a.games;
        drop += a.drop;
        sacks += a.sacks;
        scr += a.scr;
        away += a.away;
        att += a.att;
        ints += a.ints;
    }
    std::snprintf(buf, sizeof buf,
                  "\nLeague with random tendencies: %.1f points a team a game; the home QBs' dropbacks: sacks %.1f%%, scrambles %.1f%%, throwaways %.1f%%; interceptions %.1f%% of attempts.\n",
                  pf / games, 100 * sacks / drop, 100 * scr / drop, 100 * away / drop, 100 * ints / att);
    out += buf;
    std::fputs(out.c_str(), stdout);
    if (FILE* f = std::fopen("docs/tuning-tendencies.txt", "w")) {
        std::fputs(out.c_str(), f);
        std::fclose(f);
    }
    return 0;
}

// The rating-effect check (#89 step 0; Rob 2026-11-23, a standing soak check). Each row raises one player's one sim
// rating by 20 (75 -> 95) on even teams (`--unit`: his whole position group), plays the same seeds with and without it,
// and measures the outcome that
// rating should move. A row whose measure doesn't move (under 2 standard errors, in the expected direction) fails:
// "a rating that moves nothing". The card ratings feeding each sim field are listed (sim_team.h); a blended field
// lists all its cards. A field the games never read moves nothing at all, not even the score: "not read in games".
// Writes docs/tuning-ratingeffect.txt (one player) or docs/tuning-ratingeffect-unit.txt. Each wiring step adds its rows.
namespace effect {
// One row: a sim field and who carries it. `up(t, unit)` raises it by 20 for the one player, or with unit set for his
// whole position group (all receivers and the tight end, the five linemen, the four rushers, the three corners, the
// Mike and the base linebackers), which shows a rating's direction with far fewer games.
struct Row {
    const char* cards;   // the card rating(s) that reach this sim field
    const char* who;     // the player raised
    const char* measure; // what it should move
    double GameRow::*m;
    int sign;            // +1: should rise, -1: should fall
    std::function<void(Team&, bool)> up;
};
using SF = int SkillRatings::*;
using LF = int LinemanRatings::*;
std::function<void(Team&, bool)> rcv(SF f)
{
    return [f](Team& t, bool u) {
        if (!u) { t.receivers[2].*f += 20; return; }
        for (int i = 0; i < 4; ++i) t.receivers[std::size_t(i)].*f += 20;
        t.tight_end.*f += 20;
    };
}
std::function<void(Team&, bool)> back(SF f) { return [f](Team& t, bool) { t.receivers[4].*f += 20; }; }
std::function<void(Team&, bool)> guard(LF f)
{
    return [f](Team& t, bool u) {
        if (!u) { t.line[1].*f += 20; return; }
        for (LinemanRatings& r : t.line) r.*f += 20;
    };
}
std::function<void(Team&, bool)> tackle(LF f)
{
    return [f](Team& t, bool u) {
        if (!u) { t.rush[1].*f += 20; return; }
        for (LinemanRatings& r : t.rush) r.*f += 20;
    };
}
std::function<void(Team&, bool)> end(LF f)
{
    return [f](Team& t, bool u) {
        t.rush[0].*f += 20;
        if (u) t.rush[3].*f += 20;
    };
}
std::function<void(Team&, bool)> corner(SF f)
{
    return [f](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].*f += 20;
    };
}
std::function<void(Team&, bool)> mike(SF f)
{
    return [f](Team& t, bool u) {
        t.defenders[4].*f += 20;
        if (u)
            for (SkillRatings& r : t.backers) r.*f += 20;
    };
}
std::vector<Row> rows()
{
    using G = GameRow;
    std::vector<Row> v;
    auto add = [&](const char* c, const char* w, const char* me, double G::*m, int sg, std::function<void(Team&, bool)> f) {
        v.push_back({c, w, me, m, sg, std::move(f)});
    };
    // The quarterback (the split ratings start from his decisions / accuracy, as when management doesn't send them).
    add("arm strength", "QB", "yards an attempt", &G::ypa, 1, [](Team& t, bool) { t.qb.arm += 20; });
    add("short accuracy", "QB", "completion", &G::comp, 1, [](Team& t, bool) { t.qb.acc_short = t.qb.accuracy + 20; });
    add("medium accuracy", "QB", "completion", &G::comp, 1, [](Team& t, bool) { t.qb.acc_medium = t.qb.accuracy + 20; });
    add("deep accuracy", "QB", "yards an attempt", &G::ypa, 1, [](Team& t, bool) { t.qb.acc_deep = t.qb.accuracy + 20; });
    add("pocket presence", "QB", "sacks taken", &G::sacks_allowed, -1, [](Team& t, bool) { t.qb.under_pressure = t.qb.under_pressure_r(); t.qb.pocket += 20; });
    add("throw under pressure", "QB", "completion", &G::comp, 1, [](Team& t, bool) { t.qb.under_pressure = t.qb.under_pressure_r() + 20; });
    add("release speed", "QB", "sacks taken", &G::sacks_allowed, -1, [](Team& t, bool) { t.qb.release_speed = t.qb.release_r() + 20; });
    add("throw on the run", "QB", "completion", &G::comp, 1, [](Team& t, bool) { t.qb.on_run = t.qb.on_run_r() + 20; });
    add("break sack", "QB", "sacks taken", &G::sacks_allowed, -1, [](Team& t, bool) { t.qb.break_sack = t.qb.break_sack_r() + 20; });
    add("play fake", "QB", "yards an attempt", &G::ypa, 1, [](Team& t, bool) { t.qb.play_fake = t.qb.play_fake_r() + 20; });
    add("play fake (pumps, #98)", "QB", "s a pump biter is fooled", &G::pump_fooled, 1, [](Team& t, bool) { t.qb.play_fake = t.qb.play_fake_r() + 20; });
    add("pre-snap (QB)", "QB", "points", &G::pf, 1, [](Team& t, bool) { t.qb.presnap = t.qb.decisions + 20; });
    add("coverage recognition (QB)", "QB", "points", &G::pf, 1, [](Team& t, bool) { t.qb.recognition = t.qb.decisions + 20; });
    add("progressions", "QB", "points", &G::pf, 1, [](Team& t, bool) { t.qb.progressions = t.qb.decisions + 20; });
    add("anticipation (QB)", "QB", "completion", &G::comp, 1, [](Team& t, bool) { t.qb.anticipation = t.qb.decisions + 20; });
    // The X receiver (unit: every receiver and the tight end).
    add("speed", "X receiver", "yards an attempt", &G::ypa, 1, rcv(&SkillRatings::speed));
    add("short + medium + deep routes", "X receiver", "completion", &G::comp, 1, rcv(&SkillRatings::route_running));
    // #89 C: one depth at a time (unsent, they play as route running: start from it).
    add("short routes", "X receiver", "completion", &G::comp, 1, [](Team& t, bool u) {
        auto up = [](SkillRatings& r) { r.short_routes = r.routes_r(0) + 20; };
        if (!u) { up(t.receivers[2]); return; }
        for (int i = 0; i < 4; ++i) up(t.receivers[std::size_t(i)]);
        up(t.tight_end);
    });
    add("deep routes", "X receiver", "yards an attempt", &G::ypa, 1, [](Team& t, bool u) {
        auto up = [](SkillRatings& r) { r.deep_routes = r.routes_r(2) + 20; };
        if (!u) { up(t.receivers[2]); return; }
        for (int i = 0; i < 4; ++i) up(t.receivers[std::size_t(i)]);
        up(t.tight_end);
    });
    add("catching", "X receiver", "completion", &G::comp, 1, rcv(&SkillRatings::hands));
    // #89 T2-17: the fight for it apart from the acrobatic ball (each starts from ball skills, as unsent)
    add("catch in traffic", "X receiver", "completion", &G::comp, 1, [](Team& t, bool u) {
        auto up = [](SkillRatings& r) { r.catch_traffic = r.traffic_r() + 20; };
        if (!u) { up(t.receivers[2]); return; }
        for (int i = 0; i < 4; ++i) up(t.receivers[std::size_t(i)]);
        up(t.tight_end);
    });
    add("spectacular catch", "X receiver", "completion", &G::comp, 1, [](Team& t, bool u) {
        auto up = [](SkillRatings& r) { r.catch_traffic = r.traffic_r(); r.ball_skills += 20; };
        if (!u) { up(t.receivers[2]); return; }
        for (int i = 0; i < 4; ++i) up(t.receivers[std::size_t(i)]);
        up(t.tight_end);
    });
    add("ball tracking", "X receiver", "yards an attempt", &G::ypa, 1, rcv(&SkillRatings::ball_tracking));
    add("jumping reach", "X receiver", "completion", &G::comp, 1, [](Team& t, bool u) { // #89 T2-16 (unsent, 75)
        auto up = [](SkillRatings& r) { r.jumping_reach = r.jump_r() + 20; };
        if (!u) { up(t.receivers[2]); return; }
        for (int i = 0; i < 4; ++i) up(t.receivers[std::size_t(i)]);
        up(t.tight_end);
    });
    add("release", "X receiver", "yards an attempt", &G::ypa, 1, rcv(&SkillRatings::release));
    add("anticipation", "X receiver", "completion", &G::comp, 1, rcv(&SkillRatings::anticipation));
    add("coverage recognition", "X receiver", "completion", &G::comp, 1, [](Team& t, bool u) {
        auto up = [](SkillRatings& r) { r.coverage_recognition = r.covrec_r() + 20; };
        if (!u) { up(t.receivers[2]); return; }
        for (int i = 0; i < 4; ++i) up(t.receivers[std::size_t(i)]);
        up(t.tight_end);
    });
    add("blocking in space", "X receiver", "yards a carry", &G::ypc, 1, rcv(&SkillRatings::blocking));
    // #89 T2-23: the fullback's lead (his 21-personnel snaps; unsent, footwork and technique)
    add("lead block", "fullback", "yards a carry", &G::ypc, 1, [](Team& t, bool) { t.fb_block.lead_block = t.fb_block.lead_r() + 20; });
    // The back.
    add("speed", "back", "yards a carry", &G::ypc, 1, back(&SkillRatings::speed));
    add("the five jukes", "back", "yards a carry", &G::ypc, 1, back(&SkillRatings::elusiveness));
    // #89 T2-25: the three power moves apart (stiff arm and leg drive sent at what they played as, then one +20)
    auto power = [](int which) {
        return [which](Team& t, bool) {
            SkillRatings& b = t.receivers[4];
            b.stiff_arm = b.break_tackle;
            b.leg_drive = b.trucking;
            (which == 0 ? b.break_tackle : which == 1 ? b.leg_drive : b.stiff_arm) += 20;
        };
    };
    add("break tackle", "back", "yards a carry", &G::ypc, 1, power(0));
    add("leg drive", "back", "yards a carry", &G::ypc, 1, power(1));
    add("stiff arm", "back", "yards a carry", &G::ypc, 1, power(2));
    add("balance", "back", "yards a carry", &G::ypc, 1, back(&SkillRatings::balance));
    add("vision", "back", "yards a carry", &G::ypc, 1, back(&SkillRatings::vision));
    add("ball security", "back", "turnovers", &G::to, -1, back(&SkillRatings::ball_security));
    add("stamina", "back", "yards a carry", &G::ypc, 1, back(&SkillRatings::stamina));
    add("recovery", "back", "yards a carry", &G::ypc, 1, [](Team& t, bool) { t.receivers[4].recovery = t.receivers[4].recovery_r() + 20; });
    // The left guard (unit: the five linemen).
    add("strength", "left guard", "sacks taken", &G::sacks_allowed, -1, guard(&LinemanRatings::strength));
    add("pass + run block footwork", "left guard", "sacks taken", &G::sacks_allowed, -1, guard(&LinemanRatings::footwork));
    add("pass + run block technique", "left guard", "sacks taken", &G::sacks_allowed, -1, guard(&LinemanRatings::technique));
    add("pass + run block power", "left guard", "yards a carry", &G::ypc, 1, guard(&LinemanRatings::power_moves));
    add("anchor", "left guard", "sacks taken", &G::sacks_allowed, -1, guard(&LinemanRatings::anchor));
    // #89 D: one set at a time (the run set unsent plays as the pass set: hold it there, then raise one).
    add("pass block power (the punch)", "left guard", "sacks taken", &G::sacks_allowed, -1, [](Team& t, bool u) {
        auto up = [](LinemanRatings& r) { r.run_power = r.for_run().power_moves; r.power_moves += 20; };
        if (!u) { up(t.line[1]); return; }
        for (LinemanRatings& r : t.line) up(r);
    });
    add("run block power (the drive)", "left guard", "yards a carry", &G::ypc, 1, [](Team& t, bool u) {
        auto up = [](LinemanRatings& r) { r.run_power = r.for_run().power_moves + 20; };
        if (!u) { up(t.line[1]); return; }
        for (LinemanRatings& r : t.line) up(r);
    });
    add("run block technique", "left guard", "yards a carry", &G::ypc, 1, [](Team& t, bool u) {
        auto up = [](LinemanRatings& r) { r.run_technique = r.for_run().technique + 20; };
        if (!u) { up(t.line[1]); return; }
        for (LinemanRatings& r : t.line) up(r);
    });
    add("anticipation", "left guard", "sacks taken", &G::sacks_allowed, -1, guard(&LinemanRatings::anticipation));
    add("hustle (finishing, #89 T2-26)", "left guard", "yards a carry", &G::ypc, 1, guard(&LinemanRatings::hustle));
    // #89 G: scheme discipline (unsent, 75: no busts; the effect of +20 is nil by design - this row checks it -20).
    add("pre-snap calls -20 (#89 H)", "Mike + safeties", "opponent yards an attempt", &G::opp_ypa, 1, [](Team& t, bool) {
        for (int k : {4, 5, 6}) t.defenders[std::size_t(k)].presnap = t.defenders[std::size_t(k)].presnap_r() - 20;
    });
    add("scheme discipline -20 (#89 G)", "Mike", "opponent yards a carry", &G::opp_ypc, 1, [](Team& t, bool u) {
        t.defenders[4].scheme = t.defenders[4].scheme_r() - 20;
        if (u)
            for (SkillRatings& r : t.backers) r.scheme = r.scheme_r() - 20;
    });
    add("pre-snap (#89 C)", "centre", "sacks taken", &G::sacks_allowed, -1, [](Team& t, bool) { t.line[2].presnap = t.line[2].presnap_r() + 20; });
    add("balance", "left guard", "sacks taken", &G::sacks_allowed, -1, guard(&LinemanRatings::balance));
    // A defensive tackle (unit: the four rushers) and the left end (unit: both ends).
    add("strength", "tackle", "opponent yards a carry", &G::opp_ypc, -1, tackle(&LinemanRatings::strength));
    add("get-off", "tackle", "sacks made", &G::sacks_made, 1, tackle(&LinemanRatings::footwork));
    add("technique rush", "tackle", "sacks made", &G::sacks_made, 1, tackle(&LinemanRatings::technique));
    add("power rush", "tackle", "sacks made", &G::sacks_made, 1, tackle(&LinemanRatings::power_moves));
    add("swim and spin (technique rush, #89 T2-22)", "tackle", "sacks made", &G::sacks_made, 1, tackle(&LinemanRatings::finesse_moves));
    // #89 T2-22: the edge's arc (unsent, 75)
    add("speed rush", "left end", "sacks made", &G::sacks_made, 1, [](Team& t, bool u) {
        t.rush[0].speed_rush = t.rush[0].speed_rush_r() + 20;
        if (u) t.rush[3].speed_rush = t.rush[3].speed_rush_r() + 20;
    });
    // #89 T2-21: double teams (unsent, no gate: start from 75)
    add("double teams", "tackle", "sacks made", &G::sacks_made, 1, [](Team& t, bool u) {
        auto up = [](LinemanRatings& r) { r.double_teams = r.double_r() + 20; };
        if (!u) { up(t.rush[1]); return; }
        for (LinemanRatings& r : t.rush) up(r);
    });
    add("anchor", "tackle", "opponent yards a carry", &G::opp_ypc, -1, tackle(&LinemanRatings::anchor));
    add("play recognition", "tackle", "opponent yards a carry", &G::opp_ypc, -1, tackle(&LinemanRatings::anticipation));
    add("speed (acceleration its own, #89 13-15)", "left end", "sacks made", &G::sacks_made, 1, end(&LinemanRatings::speed));
    add("pursuit", "left end", "opponent yards a carry", &G::opp_ypc, -1, end(&LinemanRatings::pursuit));
    // A corner (unit: the three corners).
    add("man coverage", "corner", "opponent yards an attempt", &G::opp_ypa, -1, corner(&SkillRatings::man_coverage));
    add("press", "corner", "opponent yards an attempt", &G::opp_ypa, -1, corner(&SkillRatings::press));
    add("speed", "corner", "opponent yards an attempt", &G::opp_ypa, -1, corner(&SkillRatings::speed));
    add("anticipation", "corner", "opponent completion", &G::opp_comp, -1, corner(&SkillRatings::anticipation));
    add("interceptions (#89 C)", "corner", "takeaways", &G::opp_to, 1, [](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].interceptions = t.defenders[std::size_t(i)].int_r() + 20;
    });
    add("pass breakups (#89 C)", "corner", "opponent completion", &G::opp_comp, -1, [](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].pass_breakups = t.defenders[std::size_t(i)].pbu_r() + 20;
    });
    // #89 A: the split coverage ratings (unsent, they play as the old rating: start from it).
    // #89 T3-28/29: the downfield contest (unsent: no contest; the row turns it on at 95 against the receivers' 75)
    add("route squeeze", "corner", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].route_squeeze = 95;
    });
    add("coverage footwork", "corner", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].coverage_footwork = t.defenders[std::size_t(i)].footwork_r() + 20;
    });
    add("flip hips", "corner", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].flip_hips = t.defenders[std::size_t(i)].flip_r() + 20;
    });
    add("zone coverage", "Mike", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool u) {
        t.defenders[4].zone_coverage = t.defenders[4].zone_r() + 20;
        if (u)
            for (SkillRatings& r : t.backers) r.zone_coverage = r.zone_r() + 20;
    });
    add("zone coverage", "safety", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool u) {
        for (int i = 5; i < (u ? 7 : 6); ++i) t.defenders[std::size_t(i)].zone_coverage = t.defenders[std::size_t(i)].zone_r() + 20;
    });
    // #112: zone landmarks and hand-offs (corner; unit: the three corners) and the whole defence's zone play (one row:
    // all seven either way); the hit at the catch reads hit power (a safety; unit: all seven).
    add("zone coverage (#112)", "corner", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].zone_coverage = t.defenders[std::size_t(i)].zone_r() + 20;
    });
    add("zone coverage (#112), all seven", "defence", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool) {
        for (SkillRatings& r : t.defenders) r.zone_coverage = r.zone_r() + 20;
        for (SkillRatings& r : t.backers) r.zone_coverage = r.zone_r() + 20;
    });
    add("hit power (#112 the hit at the catch)", "safety", "opponent completion", &G::opp_comp, -1, [](Team& t, bool u) {
        for (int i = (u ? 0 : 5); i < (u ? 7 : 6); ++i) t.defenders[std::size_t(i)].hit_power += 20;
        if (u)
            for (SkillRatings& r : t.backers) r.hit_power += 20;
    });
    // The Mike (unit: and the base linebackers).
    add("tackling", "Mike", "opponent yards a carry", &G::opp_ypc, -1, mike(&SkillRatings::tackling));
    add("block shedding", "Mike", "opponent yards a carry", &G::opp_ypc, -1, mike(&SkillRatings::block_shedding));
    add("pursuit", "Mike", "opponent yards a carry", &G::opp_ypc, -1, mike(&SkillRatings::pursuit));
    add("play recognition", "Mike", "opponent yards a carry", &G::opp_ypc, -1, mike(&SkillRatings::play_recognition));
    add("hustle", "Mike", "opponent yards a carry", &G::opp_ypc, -1, mike(&SkillRatings::hustle));
    add("hit power", "Mike", "takeaways", &G::opp_to, 1, mike(&SkillRatings::hit_power));
    // Specialists.
    add("kick power", "kicker", "field goals made", &G::fg_made, 1, [](Team& t, bool) { t.kicker.power += 20; });
    add("kick accuracy", "kicker", "field goals missed", &G::fg_miss, -1, [](Team& t, bool) { t.kicker.accuracy += 20; });
    add("punt power", "punter", "net a punt", &G::punt_net, 1, [](Team& t, bool) { t.punter.power += 20; });
    add("punt accuracy", "punter", "net a punt", &G::punt_net, 1, [](Team& t, bool) { t.punter.accuracy += 20; });
    add("long snap (#89 T3-30)", "long snapper", "field goals missed", &G::fg_miss, -1, [](Team& t, bool) { t.long_snap = 95; }); // unsent plays as 75
    // #89 T3-32: the jukes apart (unsent, elusiveness: start from it)
    for (auto [name, f] : {std::pair<const char*, int SkillRatings::*>{"dead leg (#89 T3-32)", &SkillRatings::dead_leg}, {"stop and go", &SkillRatings::stop_go},
                           {"jump cut", &SkillRatings::jump_cut}, {"spin", &SkillRatings::spin}})
        add(name, "back", "yards a carry", &G::ypc, 1, [f = f](Team& t, bool) { t.receivers[4].*f = t.receivers[4].elusiveness + 20; });
    // #89 13-15: the movement ratings (unsent, they play as before: start from 75)
    add("acceleration (#89 13-15)", "back", "yards a carry", &G::ypc, 1, [](Team& t, bool) { t.receivers[4].acceleration = 95; });
    add("agility (#89 13-15)", "back", "yards a carry", &G::ypc, 1, [](Team& t, bool) { t.receivers[4].agility = 95; });
    add("change of direction (#89 13-15)", "back", "yards a carry", &G::ypc, 1, [](Team& t, bool) { t.receivers[4].change_of_direction = 95; });
    add("change of direction (#89 13-15)", "X receiver", "yards an attempt", &G::ypa, 1, [](Team& t, bool u) {
        if (!u) { t.receivers[2].change_of_direction = 95; return; }
        for (int i = 0; i < 4; ++i) t.receivers[std::size_t(i)].change_of_direction = 95;
        t.tight_end.change_of_direction = 95;
    });
    add("acceleration (#89 13-15)", "corner", "opponent yards an attempt", &G::opp_ypa, -1, [](Team& t, bool u) {
        for (int i = 0; i < (u ? 3 : 1); ++i) t.defenders[std::size_t(i)].acceleration = 95;
    });
    add("acceleration (#89 13-15)", "left end", "sacks made", &G::sacks_made, 1, [](Team& t, bool u) {
        t.rush[0].acceleration = 95;
        if (u) t.rush[3].acceleration = 95;
    });
    add("returns (#89 T3-31)", "returner", "net a punt (theirs)", &G::opp_punt_net, -1, [](Team& t, bool) { t.returner.returns = t.returner.returns_r() + 20; });
    add("vision, elusiveness", "kick returner", "kick return start", &G::kr_start, 1, [](Team& t, bool) {
        t.returner.vision += 20;
        t.returner.elusiveness += 20;
    });
    // #93 / #90: read across a game, not on a play (the paired-play test can't see them): the whole team either way.
    auto everyone = [](Team& t, auto f) {
        f(t.qb);
        for (SkillRatings& r : t.receivers) f(r);
        f(t.tight_end);
        for (SkillRatings& r : t.backers) f(r);
        for (SkillRatings& r : t.defenders) f(r);
        for (LinemanRatings& r : t.line) f(r);
        for (LinemanRatings& r : t.rush) f(r);
    };
    add("toughness (#93)", "whole team", "in-game injuries", &G::injuries, -1, [everyone](Team& t, bool) { everyone(t, [](auto& r) { r.toughness += 20; }); });
    add("leadership (#90, 10 -> 20)", "whole team", "points", &G::pf, 1, [everyone](Team& t, bool) { everyone(t, [](auto& r) { r.leadership = 20; }); });
    return v;
}
} // namespace effect

int run_ratingeffect(int games, bool fast, bool unit)
{
    using clock = std::chrono::steady_clock;
    const auto t0 = clock::now();
    std::vector<effect::Row> rows = effect::rows();
    // --effectonly TEXT: just the rows whose card rating(s) hold TEXT (a step's own rows; the written file is skipped
    // so the full table stays as it is).
    extern std::string g_effect_only;
    if (!g_effect_only.empty())
        std::erase_if(rows, [](const effect::Row& r) { return std::string(r.cards).find(g_effect_only) == std::string::npos; });
    const std::vector<GameRow> base = run(games, fast, nullptr);
    std::string out;
    char buf[1024];
    // Every row is compared with these same base games, so their luck is shared: a base whose margin came out
    // off zero by chance moves every row's margin the other way (a changed game soon plays out unlike its base).
    double bm = 0, bm2 = 0;
    for (const GameRow& g : base) {
        bm += g.margin;
        bm2 += g.margin * g.margin;
    }
    const double bN = double(base.size()), bmean = bm / bN, bse = std::sqrt(std::max(0.0, (bm2 - bm * bm / bN) / (bN - 1)) / bN);
    std::snprintf(buf, sizeof buf,
                  "Base games: the test team's margin %+.2f (standard error %.2f; even teams, so 0 apart from luck). The rows share\n"
                  "these games, so that luck shifts every row's margin the other way together: read the margins against it.\n",
                  bmean, bse);
    out += buf;
    std::fputs(buf, stdout);
    std::snprintf(buf, sizeof buf,
                  "Rating-effect check (#89): %s rating +20 (75 -> 95) on even teams, %d paired games a row, %s mode.\n"
                  "effect = the measure with the rating up minus without (same seeds); t = effect / its standard error;\n"
                  "margin = the test team's points margin gained, mt its t.\n"
                  "A row passes when its measure (t) or the score (mt) moves by 2+ standard errors the right way;\n"
                  "otherwise it fails: the rating moves nothing. \"Not read in games\": not one game changed.\n\n"
                  "%-34s %-13s %-26s %8s %8s %8s %6s %7s %5s  %s\n",
                  unit ? "the position group's" : "one player's", games, fast ? "fast" : "full", "card rating(s)", "player", "measure", "base", "+20", "effect", "t", "margin", "mt", "verdict");
    out += buf;
    std::fputs(buf, stdout);
    int fails = 0;
    for (const effect::Row& r : rows) {
        const std::vector<GameRow> test = run(games, fast, [&](Team& t) { r.up(t, unit); });
        double s = 0, s2 = 0, b = 0, m = 0, m2 = 0;
        const double N = double(games);
        for (int g = 0; g < games; ++g) {
            const double d = test[std::size_t(g)].*r.m - base[std::size_t(g)].*r.m;
            s += d;
            s2 += d * d;
            b += base[std::size_t(g)].*r.m;
            const double dm = test[std::size_t(g)].margin - base[std::size_t(g)].margin;
            m += dm;
            m2 += dm * dm;
        }
        const double mean = s / N, se = std::sqrt(std::max(0.0, (s2 - s * s / N) / (N - 1)) / N);
        const double t = se > 0 ? r.sign * mean / se : 0;
        const double mse = std::sqrt(std::max(0.0, (m2 - m * m / N) / (N - 1)) / N);
        const double mt = mse > 0 ? m / N / mse : 0;
        const bool ok = t >= 2 || mt >= 2, unread = s2 == 0 && m2 == 0;
        fails += !ok;
        std::snprintf(buf, sizeof buf, "%-34s %-13s %-26s %8.3f %8.3f %+8.3f %6.1f %+7.2f %5.1f  %s\n", r.cards, r.who, r.measure, b / N, b / N + mean, mean, t, m / N,
                      mt, t >= 2 ? "moves" : (mt >= 2 ? "moves the score" : (unread ? "FAIL: not read in games" : "FAIL: moves nothing")));
        out += buf;
        std::fputs(buf, stdout);
        std::fflush(stdout);
    }
    std::snprintf(buf, sizeof buf, "\n%d of %zu rows move their measure; %d fail. (%.0f s)\n", int(rows.size()) - fails, rows.size(), fails,
                  std::chrono::duration<double>(clock::now() - t0).count());
    out += buf;
    std::fputs(buf, stdout);
    extern std::string g_effect_only;
    if (FILE* f = g_effect_only.empty() ? std::fopen(unit ? "docs/tuning-ratingeffect-unit.txt" : "docs/tuning-ratingeffect.txt", "w") : nullptr) {
        std::fputs(out.c_str(), f);
        std::fclose(f);
    }
    return fails > 0 ? 1 : 0;
}
