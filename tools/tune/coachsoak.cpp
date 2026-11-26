// Coach tendencies soak (#95, Part S; rulebook section 28): N games with every play-caller's run <-> pass,
// tempo and the head coach's aggression rolled as management seeds them (10 plus a lean: about 1 in 6 at
// each end), against the same seeds with every coach at 10. Each team-game is bucketed by its coach's
// value (1-5, 6-15, 16-20): the run share in neutral situations, the hurry-up and burning-the-clock shares,
// the 4th-down go rate, and (by the defensive caller's run <-> pass) the opponent's box count. Checks: each
// spreads the right way, and the league averages (4th-down go rate within 5%, neutral run share within a
// point, points within 1.5: Rob accepted +1) stay as they were. Writes docs/tuning-coachtendencies.txt.
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <string>
#include <thread>
#include <initializer_list>
#include <vector>

#include "footballsim/game.h"
#include "footballsim/rng.h"
#include "footballsim/tendency.h"

using namespace fsim;

namespace {

struct CSide {
    int pass_first = 10, tempo = 10, aggression = 10, def_pass_first = 10;
    // The team's own game: neutral snaps and runs among them, hurry / burn / all snaps, 4th downs, points;
    // the opponent's snaps' box count (the defence's lean).
    int neutral = 0, neutral_runs = 0, hurry = 0, burn = 0, snaps = 0, faced = 0, go = 0, points = 0, box = 0, box_n = 0;
};

struct GameOut {
    std::array<CSide, 2> s;
};

// 10 plus a lean, as management rolls a new coach (#95 T2): about 1 in 6 at each end (5 or less, 16 or more).
int roll_tendency(Pcg32& r)
{
    // The sum of three uniforms (-1.5..1.5, sd 0.5) x 10: sd about 5.
    const Scalar z = r.next_unit() + r.next_unit() + r.next_unit() - Scalar(1.5);
    return std::clamp(int(std::lround(Scalar(10.5) + z * Scalar(10))), 1, 20);
}

GameOut play(std::uint64_t seed, bool rolled)
{
    GameSetup gs;
    gs.seed = seed;
    GameOut out;
    Pcg32 r(seed * 0x2545F4914F6CDD1DULL + 11, 0x95c0ac4ULL);
    for (int t = 0; t < 2; ++t) {
        CSide& sd = out.s[std::size_t(t)];
        if (rolled) {
            sd.pass_first = roll_tendency(r);
            sd.tempo = roll_tendency(r);
            sd.aggression = roll_tendency(r);
            sd.def_pass_first = roll_tendency(r);
        }
        Team& tm = gs.teams[std::size_t(t)];
        tm.oc.tend.pass_first = sd.pass_first;
        tm.oc.tend.tempo = sd.tempo;
        tm.hc.aggression = tendency_100(sd.aggression);
        tm.dc.tend.pass_first = sd.def_pass_first;
    }
    Game g(gs);
    g.play_all();
    for (const PlayRecord& p : g.plays()) {
        if (p.kind != PlayKind::Pass && p.kind != PlayKind::Run && p.kind != PlayKind::Scramble) continue;
        CSide& o = out.s[p.offense];
        CSide& d = out.s[1 - p.offense];
        const int lead = int(p.score_off) - int(p.score_def);
        if (p.down <= 2 && p.quarter <= 3 && lead > -10 && lead < 10 && p.yardline < 80) {
            ++o.neutral;
            if (p.kind == PlayKind::Run) ++o.neutral_runs;
        }
        d.box += p.box;
        ++d.box_n;
    }
    for (int t = 0; t < 2; ++t) {
        const TeamStats& st = g.stats()[std::size_t(t)];
        CSide& sd = out.s[std::size_t(t)];
        sd.hurry = st.hurry_snaps;
        sd.burn = st.burn_snaps;
        sd.snaps = st.plays;
        sd.faced = st.fourth_faced;
        sd.go = st.fourth_go;
        sd.points = g.state().score[std::size_t(t)];
    }
    return out;
}

std::vector<GameOut> play_all(int n, bool rolled)
{
    std::vector<GameOut> out(static_cast<std::size_t>(n), GameOut{});
    std::atomic<int> next{0};
    const unsigned cores = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> pool;
    for (unsigned c = 0; c < cores; ++c)
        pool.emplace_back([&] {
            for (int i = next++; i < n; i = next++) out[std::size_t(i)] = play(95000 + std::uint64_t(i), rolled);
        });
    for (std::thread& t : pool) t.join();
    return out;
}

struct Sum {
    double neutral = 0, runs = 0, hurry = 0, burn = 0, snaps = 0, faced = 0, go = 0, points = 0, box = 0, box_n = 0, teams = 0;
    void add(const CSide& s)
    {
        neutral += s.neutral;
        runs += s.neutral_runs;
        hurry += s.hurry;
        burn += s.burn;
        snaps += s.snaps;
        faced += s.faced;
        go += s.go;
        points += s.points;
        box += s.box;
        box_n += s.box_n;
        teams += 1;
    }
    double run_share() const { return runs / std::max(1.0, neutral); }
    double hurry_share() const { return hurry / std::max(1.0, snaps); }
    double burn_share() const { return burn / std::max(1.0, snaps); }
    double go_rate() const { return go / std::max(1.0, faced); }
    double box_avg() const { return box / std::max(1.0, box_n); }
};

int band(int t) { return t <= 5 ? 0 : (t >= 16 ? 2 : 1); }

} // namespace

int run_coachsoak(int games)
{
    const std::vector<GameOut> base = play_all(games, false), rolled = play_all(games, true);
    Sum b, l;
    std::array<Sum, 3> by_pf{}, by_tempo{}, by_agg{}, by_def{};
    std::array<int, 3> ends{};
    int coaches = 0;
    for (const GameOut& g : base)
        for (const CSide& s : g.s) b.add(s);
    for (const GameOut& g : rolled)
        for (const CSide& s : g.s) {
            l.add(s);
            by_pf[std::size_t(band(s.pass_first))].add(s);
            by_tempo[std::size_t(band(s.tempo))].add(s);
            by_agg[std::size_t(band(s.aggression))].add(s);
            by_def[std::size_t(band(s.def_pass_first))].add(s);
            for (int t : {s.pass_first, s.tempo, s.aggression, s.def_pass_first}) ++ends[std::size_t(band(t))], ++coaches;
        }

    std::string out;
    char buf[400];
    auto line = [&](const char* fmt, auto... a) {
        std::snprintf(buf, sizeof buf, fmt, a...);
        out += buf;
        std::fputs(buf, stdout);
    };
    int fails = 0;
    auto check = [&](bool ok, const char* what) {
        line("  %s  %s\n", ok ? "PASS" : "FAIL", what);
        if (!ok) ++fails;
    };
    line("Coach tendencies soak (#95, Part S): %d games rolled vs the same seeds with every coach at 10\n", games);
    line("Tendencies rolled: %.0f%% at 1-5, %.0f%% at 6-15, %.0f%% at 16-20 (target about 1 in 6 at each end)\n\n",
         100.0 * ends[0] / coaches, 100.0 * ends[1] / coaches, 100.0 * ends[2] / coaches);
    line("%-34s %10s %10s\n", "League (per team)", "all at 10", "rolled");
    line("%-34s %10.3f %10.3f\n", "neutral run share", b.run_share(), l.run_share());
    line("%-34s %10.3f %10.3f\n", "4th-down go rate", b.go_rate(), l.go_rate());
    line("%-34s %10.3f %10.3f\n", "hurry-up share of snaps", b.hurry_share(), l.hurry_share());
    line("%-34s %10.3f %10.3f\n", "burning-the-clock share of snaps", b.burn_share(), l.burn_share());
    line("%-34s %10.1f %10.1f\n", "snaps a game", b.snaps / b.teams, l.snaps / l.teams);
    line("%-34s %10.2f %10.2f\n", "points a game", b.points / b.teams, l.points / l.teams);
    line("%-34s %10.2f %10.2f\n\n", "box count", b.box_avg(), l.box_avg());
    line("%-34s %10s %10s %10s\n", "By the coach's tendency", "1-5", "6-15", "16-20");
    line("%-34s %10.3f %10.3f %10.3f\n", "OC run <-> pass: neutral run share", by_pf[0].run_share(), by_pf[1].run_share(), by_pf[2].run_share());
    line("%-34s %10.3f %10.3f %10.3f\n", "OC tempo: hurry-up share", by_tempo[0].hurry_share(), by_tempo[1].hurry_share(), by_tempo[2].hurry_share());
    line("%-34s %10.3f %10.3f %10.3f\n", "OC tempo: burning the clock", by_tempo[0].burn_share(), by_tempo[1].burn_share(), by_tempo[2].burn_share());
    line("%-34s %10.1f %10.1f %10.1f\n", "OC tempo: snaps a game", by_tempo[0].snaps / std::max(1.0, by_tempo[0].teams),
         by_tempo[1].snaps / std::max(1.0, by_tempo[1].teams), by_tempo[2].snaps / std::max(1.0, by_tempo[2].teams));
    line("%-34s %10.3f %10.3f %10.3f\n", "HC aggression: 4th-down go rate", by_agg[0].go_rate(), by_agg[1].go_rate(), by_agg[2].go_rate());
    line("%-34s %10.2f %10.2f %10.2f\n\n", "DC run <-> pass: box he shows", by_def[0].box_avg(), by_def[1].box_avg(), by_def[2].box_avg());

    line("Checks\n");
    check(std::abs(l.go_rate() - b.go_rate()) <= 0.05 * b.go_rate(), "league 4th-down go rate within 5% of all-at-10");
    check(std::abs(l.run_share() - b.run_share()) <= 0.01, "league neutral run share within a point");
    // Rob 2026-11-26 accepted the faster league (+2.6 snaps, +1 point): the hurry-up end saves 24 s a snap, the
    // burn end 1 s. The check guards against more than that.
    check(std::abs(l.points - b.points) / b.teams <= 1.5, "league points within 1.5 a game (+1 accepted, Rob 2026-11-26)");
    check(by_pf[0].run_share() > by_pf[1].run_share() && by_pf[1].run_share() > by_pf[2].run_share(), "run first runs more, pass first less");
    check(by_pf[0].run_share() - by_pf[2].run_share() < 0.20, "the run share spread is modest (under 20 points end to end)");
    check(by_tempo[2].hurry_share() > by_tempo[1].hurry_share() + 0.1 && by_tempo[2].hurry_share() < 0.45, "hurry-up coaches hurry (up to ~40%)");
    check(by_tempo[0].burn_share() > by_tempo[1].burn_share() + 0.1, "huddle coaches burn the clock");
    check(by_agg[2].go_rate() > by_agg[0].go_rate(), "aggressive head coaches go for it more");
    check(by_def[0].box_avg() > by_def[2].box_avg(), "run-stopping coordinators put more in the box");
    check(ends[0] * 10 > coaches && ends[0] * 4 < coaches && ends[2] * 10 > coaches && ends[2] * 4 < coaches, "about 1 in 6 at each end");
    line("\n%s: %d FAIL\n", fails ? "FAILED" : "OK", fails);
    if (FILE* f = std::fopen("docs/tuning-coachtendencies.txt", "w")) {
        std::fputs(out.c_str(), f);
        std::fclose(f);
    }
    return fails ? 1 : 0;
}
