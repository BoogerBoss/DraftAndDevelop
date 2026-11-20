// Position impact grid (proposal #34, a DRAFT run: #34 isn't approved; its recommended answers to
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
// Writes docs/reports/position-impact.md, docs/reports/json/position-impact.json and the DRAFT
// data/players/position-values.json (value per slot, QB = 1; management doesn't read it until #34
// is approved).
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <functional>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/game.h"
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

std::vector<Slot> slots()
{
    const auto ol = [](int k) {
        return [k](Team& t, int v) { line(t.line[std::size_t(k)], v, {&L::strength, &L::footwork, &L::technique, &L::balance, &L::anticipation, &L::speed, &L::power_moves}); };
    };
    const char* ol_fields = "strength, footwork, technique, balance, anticipation, speed, power_moves (pass_block_power)";
    const auto end = [](int k) {
        return [k](Team& t, int v) { line(t.rush[std::size_t(k)], v, {&L::finesse_moves, &L::footwork, &L::technique, &L::speed, &L::power_moves, &L::strength, &L::pursuit}); };
    };
    const auto dt = [](int k) {
        return [k](Team& t, int v) {
            line(t.rush[std::size_t(k)], v, {&L::power_moves, &L::strength, &L::footwork, &L::technique, &L::finesse_moves, &L::speed, &L::anticipation, &L::pursuit});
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
    return {
        {"QB", "QB", "QB", "arm, accuracy, decisions (every QB rating the sim keeps)", true, [](Team& t, int v) { t.qb.arm = t.qb.accuracy = t.qb.decisions = v; }},
        {"LT", "line 0 (left tackle)", "LT", ol_fields, true, ol(0)},
        {"RT", "line 4 (right tackle)", "RT", ol_fields, true, ol(4)},
        {"LG", "line 1 (left guard)", "LG", ol_fields, true, ol(1)},
        {"C", "line 2 (centre)", "C", ol_fields, true, ol(2)},
        {"RG", "line 3 (right guard)", "RG", ol_fields, false, ol(3)},
        {"WR1", "receiver 0 (outside, boundary)", "Boundary", "speed, hands, route_running, release, ball_tracking, ball_skills, anticipation", true, wr(0)},
        {"WR2", "receiver 3 (outside, boundary)", "Boundary", "speed, hands, route_running, release, ball_tracking, ball_skills, anticipation", false, wr(3)},
        {"SLOT", "receiver 1 (slot WR, or the tight end's catching: 56% of his snaps are at TE)", "Slot",
         "route_running, hands, speed, anticipation, elusiveness, release, play_recognition, ball_security", false,
         [](Team& t, int v) {
             skill(t.receivers[1], v, {&S::route_running, &S::hands, &S::speed, &S::anticipation, &S::elusiveness, &S::release, &S::play_recognition, &S::ball_security});
         }},
        {"TE", "the tight ends' blocking (te_block)", "Inline", "strength, technique, footwork, anticipation", true,
         [](Team& t, int v) { line(t.te_block, v, {&L::strength, &L::technique, &L::footwork, &L::anticipation}); }},
        {"HB", "receiver 4 (the back)", "HB", "speed, elusiveness, balance, ball_security, break_tackle, trucking, vision, hands, anticipation, route_running", true,
         [](Team& t, int v) {
             skill(t.receivers[4], v,
                   {&S::speed, &S::elusiveness, &S::balance, &S::ball_security, &S::break_tackle, &S::trucking, &S::vision, &S::hands, &S::anticipation, &S::route_running});
         }},
        {"FB", "the fullback's blocking (fb_block; 21 personnel only)", "Fullback", "strength, technique, footwork, anticipation", false,
         [](Team& t, int v) { line(t.fb_block, v, {&L::strength, &L::technique, &L::footwork, &L::anticipation}); }},
        {"LE", "rush 0 (left end)", "Edge", "finesse_moves, footwork (get_off), technique, speed, power_moves, strength, pursuit", true, end(0)},
        {"RE", "rush 3 (right end)", "Edge", "finesse_moves, footwork (get_off), technique, speed, power_moves, strength, pursuit", true, end(3)},
        {"DT", "rush 1 (tackle / nose)", "DT", "power_moves, strength, footwork, technique, finesse_moves, speed, anticipation, pursuit", true, dt(1)},
        {"DT2", "rush 2 (tackle / nose)", "DT", "power_moves, strength, footwork, technique, finesse_moves, speed, anticipation, pursuit", false, dt(2)},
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
    };
}

// The even team: the tuner's even team with the QB's three ratings at 75 too (the sim's default QB is 80).
Team even_team(const char* name)
{
    Team t;
    t.name = name;
    t.qb.arm = t.qb.accuracy = t.qb.decisions = 75;
    return t;
}

struct GameRow {
    double margin = 0, win = 0;                                   // the test team's
    double pf = 0, pa = 0, sacks_allowed = 0, sacks_made = 0;     // points for / against, sacks
    double ypa = 0, ypc = 0, comp = 0, opp_ypa = 0, opp_ypc = 0;  // per game ratios
    double to = 0, opp_to = 0;                                    // turnovers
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

    std::printf("Position impact (DRAFT, #34): %d games a cell, %s, paired seeds; %zu slots x 3 levels\n", games, fast ? "fast mode" : "the full engine",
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

    char date[32];
    const std::time_t now = std::time(nullptr);
    std::strftime(date, sizeof date, "%Y-%m-%d", std::localtime(&now));

    // ---- JSON table -------------------------------------------------------------------------
    if (FILE* f = std::fopen("docs/reports/json/position-impact.json", "w")) {
        std::fprintf(f, "{\n  \"status\": \"DRAFT - proposal #34 not approved\",\n  \"date\": \"%s\",\n  \"sim_version\": \"%s\",\n  \"games_per_cell\": %d,\n",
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

    // ---- Draft position values (management reads it only after #34 is approved) ------------
    if (FILE* f = std::fopen("data/players/position-values.json", "w")) {
        std::fprintf(f, "{\n  // DRAFT (proposal #34 is not approved): how much each slot's rating is worth on the field, per\n");
        std::fprintf(f, "  // rating point, from the sim's position impact grid (docs/reports/position-impact.md), QB = 1.\n");
        std::fprintf(f, "  // value: the mean of the 75 -> 90 and 75 -> 99 point margins per point raised; weakLink: the\n");
        std::fprintf(f, "  // 75 -> 60 margin per point lowered (also QB = 1 scale). Management must not read this file until\n");
        std::fprintf(f, "  // Rob approves #34.\n");
        std::fprintf(f, "  \"status\": \"draft\",\n  \"date\": \"%s\",\n  \"simVersion\": \"%s\",\n  \"gamesPerCell\": %d,\n  \"slots\": {\n", date, version(), games);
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
        std::fprintf(f, "# Position impact (DRAFT)\n\n");
        std::fprintf(f, "_Generated %s by `tune --impact` (sim %s). **Proposal #34 is not approved**: this run uses its recommended answers to\n", date, version());
        std::fprintf(f, "questions 1-7 as working assumptions (points margin as the headline, levels 60 / 90 / 99 from an even 75, fix the sim not the\n");
        std::fprintf(f, "overall, one value table, real WAR and pay as references judged on order, headline cells first, specialists included).\n");
        std::fprintf(f, "Management does not read these values until Rob approves #34._\n\n");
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
    std::printf("wrote docs/reports/position-impact.md, docs/reports/json/position-impact.json, data/players/position-values.json (%.0f s)\n", secs);
    return 0;
}
