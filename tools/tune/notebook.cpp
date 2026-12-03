// The notebook soak (#97, docs/design/proposals/97-play-calling-intelligence.md; rulebook section 28, *The notebook*):
// N games a setting with the home team's staff changed one way, each with the notebook on and off on the same seeds.
// Both teams' coordinators get league-like dials every game (man lean and aggression 20-80, run <-> pass rolled as
// management seeds a coach), so there are tendencies to read; margins are against the average setting on the same seeds. The proposal's checks:
//   1. a better play-caller (home callers at 90, and at 10) beats an average one by a measurable, modest margin -
//      #20's staff-effect target for coordinators, about +1.5 to +3 points a game;
//   2. second-half scoring shifts after halftime (home game plans at 90 against 10: the second half's margin less
//      the first's grows with the notebook on);
//   3. a very predictable team (home run <-> pass at 1 or 20) gets punished more as the game goes on (its yards a play,
//      second half less first, worse with the notebook on);
//   4. patient callers stay with the run longer: run share in neutral situations by quarter, home patience 1 / 10 / 20,
//      over all games and over the games whose first-half run game failed.
// It also prints the league's shares the notebook reads against (man and 5+ rushers by situation, run and pass
// success; the notebook off) for NotebookRules. Writes docs/tuning-notebook.txt.
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdarg>
#include <cmath>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/game.h"
#include "footballsim/rng.h"

using namespace fsim;

extern bool g_no_value;    // main.cpp: --no-value
extern double g_good_call; // main.cpp: --goodcall X

namespace {

struct Cfg {
    const char* name;
    int pc = -1, plan = -1, pass_first = -1, patience = -1;
};

struct Out {
    int margin = 0, h1 = 0, h2 = 0;
    // The home offence: yards and snaps by half; neutral snaps and runs by quarter; first-half runs and successes.
    std::array<double, 2> yds{}, snaps{};
    std::array<double, 4> neutral{}, runs{};
    int r1 = 0, r1_ok = 0;
    // League shares (both teams' snaps): man and 5+ by bucket; run / pass success.
    std::array<double, 5> b_snaps{}, b_man{}, b_blitz{};
    double run_n = 0, run_ok = 0, pass_n = 0, pass_ok = 0;
    double reads = 0, breaks = 0, hot = 0;
};

bool success(const PlayRecord& p)
{
    if (p.turnover) return false;
    if (p.touchdown || p.first_down) return true;
    const int need10 = p.down <= 1 ? 4 * int(p.distance) : p.down == 2 ? 6 * int(p.distance) : 10 * int(p.distance);
    return 10 * int(p.yards) >= need10;
}

// 10 plus a lean, as management rolls a new coach (#95 T2; coachsoak.cpp): about 1 in 6 at each end.
int roll_tendency(Pcg32& r)
{
    const Scalar z = r.next_unit() + r.next_unit() + r.next_unit() - Scalar(1.5);
    return std::clamp(int(std::lround(Scalar(10.5) + z * Scalar(10))), 1, 20);
}

Out play(std::uint64_t seed, const Cfg& c, bool on)
{
    GameSetup gs;
    gs.seed = seed;
    gs.rules.notebook.on = on;
    gs.rules.good_call_value = !g_no_value;
    if (g_good_call >= 0) gs.rules.good_call = Scalar(g_good_call);
    Pcg32 dials(seed * 0x2545F4914F6CDD1DULL + 97, 0x97d1a1ULL);
    for (Team& t : gs.teams) {
        t.dc.man_lean = 20 + int(dials.next_below(61));
        t.dc.aggression = 20 + int(dials.next_below(61));
        t.oc.tend.pass_first = roll_tendency(dials);
        t.dc.tend.pass_first = roll_tendency(dials);
    }
    Team& h = gs.teams[0];
    if (c.pc >= 0) h.hc.play_calling = h.oc.play_calling = h.dc.play_calling = c.pc;
    if (c.plan >= 0) h.coaching.plan_off = h.coaching.plan_def = c.plan;
    if (c.pass_first >= 0) h.oc.tend.pass_first = c.pass_first;
    if (c.patience >= 0) h.oc.tend.patience = h.dc.tend.patience = c.patience;
    // (the away team's game plans opposite the home team's, so check 2 reads a preparation gap)
    if (c.plan >= 0) gs.teams[1].coaching.plan_off = gs.teams[1].coaching.plan_def = 100 - c.plan;
    Game g(gs);
    g.play_all();
    Out o;
    o.margin = g.state().score[0] - g.state().score[1];
    for (const PlayRecord& p : g.plays()) {
        const bool scrim = p.kind == PlayKind::Pass || p.kind == PlayKind::Run || p.kind == PlayKind::Scramble || p.kind == PlayKind::Sack;
        if (!scrim) continue;
        const int b = notebook_bucket(p.down, p.distance);
        o.b_snaps[std::size_t(b)] += 1;
        o.b_man[std::size_t(b)] += p.man;
        o.b_blitz[std::size_t(b)] += p.blitz;
        if (p.counted) {
            if (p.kind == PlayKind::Run) o.run_n += 1, o.run_ok += success(p);
            else o.pass_n += 1, o.pass_ok += success(p);
        }
        if (p.offense != 0 || p.quarter > 4) continue;
        const int half = p.quarter <= 2 ? 0 : 1;
        if (p.counted) {
            o.yds[std::size_t(half)] += p.yards;
            o.snaps[std::size_t(half)] += 1;
        }
        const int lead = int(p.score_off) - int(p.score_def);
        if (p.down <= 2 && lead > -10 && lead < 10 && p.yardline < 80 && !(p.quarter == 2 && p.clock < 1200) && !(p.quarter == 4 && p.clock < 3000)) {
            o.neutral[std::size_t(p.quarter - 1)] += 1;
            o.runs[std::size_t(p.quarter - 1)] += p.kind == PlayKind::Run;
        }
        if (half == 0 && p.kind == PlayKind::Run && p.counted) {
            ++o.r1;
            o.r1_ok += success(p);
        }
    }
    // Halves' scores: the score at the first snap of the 3rd quarter.
    int s0 = 0, s1 = 0;
    bool found = false;
    for (const PlayRecord& p : g.plays())
        if (p.quarter >= 3) {
            s0 = p.offense == 0 ? p.score_off : p.score_def;
            s1 = p.offense == 0 ? p.score_def : p.score_off;
            found = true;
            break;
        }
    if (!found) s0 = g.state().score[0], s1 = g.state().score[1];
    o.h1 = s0 - s1;
    o.h2 = o.margin - o.h1;
    const TeamStats& st = g.stats()[0];
    o.reads = st.read_calls;
    o.breaks = st.breaks;
    o.hot = st.hot_reads;
    return o;
}

std::vector<Out> run_all(int n, const Cfg& c, bool on)
{
    std::vector<Out> out(static_cast<std::size_t>(n));
    std::atomic<int> next{0};
    const unsigned cores = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> pool;
    for (unsigned k = 0; k < cores; ++k)
        pool.emplace_back([&] {
            for (int i = next++; i < n; i = next++) out[std::size_t(i)] = play(97000 + std::uint64_t(i) * 131, c, on);
        });
    for (std::thread& t : pool) t.join();
    return out;
}

struct Agg {
    double vs_base = 0, se_vs = 0; // the margin less the average setting's on the same seed
    double margin = 0, h1 = 0, h2 = 0, n = 0;
    std::array<double, 2> yds{}, snaps{};
    std::array<double, 4> neutral{}, runs{}, fneutral{}, fruns{};
    double failed = 0, reads = 0, breaks = 0, hot = 0;
    double se_margin = 0; // the margin's standard error
};

Agg agg(const std::vector<Out>& v, double league_run, const std::vector<Out>* base = nullptr)
{
    Agg a;
    double sq = 0, dsq = 0;
    for (std::size_t i = 0; i < v.size(); ++i) {
        const Out& o = v[i];
        if (base) {
            const double d = o.margin - (*base)[i].margin;
            a.vs_base += d;
            dsq += d * d;
        }
        a.margin += o.margin;
        sq += double(o.margin) * o.margin;
        a.h1 += o.h1;
        a.h2 += o.h2;
        a.n += 1;
        for (int k = 0; k < 2; ++k) a.yds[std::size_t(k)] += o.yds[std::size_t(k)], a.snaps[std::size_t(k)] += o.snaps[std::size_t(k)];
        for (int k = 0; k < 4; ++k) a.neutral[std::size_t(k)] += o.neutral[std::size_t(k)], a.runs[std::size_t(k)] += o.runs[std::size_t(k)];
        // A failed first-half run game: 6+ runs at least 10 points under the league's success.
        if (o.r1 >= 6 && double(o.r1_ok) / o.r1 < league_run - 0.10) {
            a.failed += 1;
            for (int k = 0; k < 4; ++k) a.fneutral[std::size_t(k)] += o.neutral[std::size_t(k)], a.fruns[std::size_t(k)] += o.runs[std::size_t(k)];
        }
        a.reads += o.reads;
        a.breaks += o.breaks;
        a.hot += o.hot;
    }
    const double n = std::max(1.0, a.n);
    a.margin /= n;
    a.h1 /= n;
    a.h2 /= n;
    a.se_margin = std::sqrt(std::max(0.0, sq / n - a.margin * a.margin) / n);
    a.vs_base /= n;
    a.se_vs = std::sqrt(std::max(0.0, dsq / n - a.vs_base * a.vs_base) / n);
    a.reads /= n;
    a.breaks /= n;
    a.hot /= n;
    return a;
}

std::string g_out;
void out(const char* fmt, ...)
{
    char buf[2048];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    std::fputs(buf, stdout);
    g_out += buf;
}

} // namespace

int run_notebook(int games)
{
    // The league's shares, the notebook off, every staff average.
    const Cfg base{"average"};
    const std::vector<Out> b_off = run_all(games, base, false), b_on = run_all(games, base, true);
    Out lg;
    for (const Out& o : b_off) {
        for (int k = 0; k < 5; ++k)
            lg.b_snaps[std::size_t(k)] += o.b_snaps[std::size_t(k)], lg.b_man[std::size_t(k)] += o.b_man[std::size_t(k)],
                lg.b_blitz[std::size_t(k)] += o.b_blitz[std::size_t(k)];
        lg.run_n += o.run_n, lg.run_ok += o.run_ok, lg.pass_n += o.pass_n, lg.pass_ok += o.pass_ok;
    }
    const double league_run = lg.run_ok / std::max(1.0, lg.run_n);
    out("Notebook soak (#97): %d games a setting, the home team's staff changed, both teams' coordinators with league-like dials;\n"
        "the notebook on / off on the same seeds.\n\n", games);
    out("League shares (notebook off; NotebookRules' priors) by situation (1st, 2nd 1-6, 2nd 7+, 3rd/4th 1-3, 3rd/4th 4+):\n  man  ");
    for (int k = 0; k < 5; ++k) out(" %.3f", lg.b_man[std::size_t(k)] / std::max(1.0, lg.b_snaps[std::size_t(k)]));
    out("\n  5+   ");
    for (int k = 0; k < 5; ++k) out(" %.3f", lg.b_blitz[std::size_t(k)] / std::max(1.0, lg.b_snaps[std::size_t(k)]));
    out("\n  success: runs %.3f, passes %.3f\n", league_run, lg.pass_ok / std::max(1.0, lg.pass_n));
    {
        const Agg a = agg(b_on, league_run);
        out("  average staffs, notebook on: %.2f calls on the read, %.2f breaks, %.2f hot alerts a team a game (home)\n\n", a.reads, a.breaks, a.hot);
    }

    // 1. Play calling.
    out("1. Play calling (home hc / oc / dc at N, the margin against the all-50 games on the same seeds; target: a good caller\n"
        "   +1.5 to +3 points a game, #20):\n");
    double m90_on = 0;
    for (int pc : {90, 10}) {
        const Cfg c{"pc", pc};
        const Agg on = agg(run_all(games, c, true), league_run, &b_on), off = agg(run_all(games, c, false), league_run, &b_off);
        out("  callers %2d: %+.2f (+/- %.2f) with the notebook, %+.2f (+/- %.2f) without; the notebook's part %+.2f; reads %.1f, breaks %.1f a game\n", pc,
            on.vs_base, on.se_vs, off.vs_base, off.se_vs, on.vs_base - off.vs_base, on.reads, on.breaks);
        if (pc == 90) m90_on = on.vs_base;
    }
    out("  -> callers 90 at %+.2f a game: %s\n\n", m90_on, m90_on >= 1.5 && m90_on <= 3 ? "inside the target" : m90_on > 3 ? "OVER the target" : "UNDER the target");

    // 2. Halftime.
    out("2. Halftime (home game plans 90, away 10): margin by half (second less first)\n");
    {
        const Cfg c{"plan", -1, 90};
        const Agg on = agg(run_all(games, c, true), league_run), off = agg(run_all(games, c, false), league_run);
        out("  notebook on:  1st half %+.2f, 2nd half %+.2f (shift %+.2f)\n", on.h1, on.h2, on.h2 - on.h1);
        out("  notebook off: 1st half %+.2f, 2nd half %+.2f (shift %+.2f)\n", off.h1, off.h2, off.h2 - off.h1);
        out("  -> the halftime update's part: %+.2f points in the second half (%s)\n\n", (on.h2 - on.h1) - (off.h2 - off.h1),
            (on.h2 - on.h1) - (off.h2 - off.h1) > 0 ? "the better preparer gains" : "NO gain");
    }

    // 3. Predictability.
    out("3. A predictable offence (home run <-> pass at the ends): its yards a play by half\n");
    for (int pf : {1, 20}) {
        const Cfg c{"pf", -1, -1, pf};
        const Agg on = agg(run_all(games, c, true), league_run, &b_on), off = agg(run_all(games, c, false), league_run, &b_off);
        auto ypp = [](const Agg& a, int h) { return a.yds[std::size_t(h)] / std::max(1.0, a.snaps[std::size_t(h)]); };
        const double d_on = ypp(on, 1) - ypp(on, 0), d_off = ypp(off, 1) - ypp(off, 0);
        out("  run <-> pass %2d: on %.2f -> %.2f (%+.2f), off %.2f -> %.2f (%+.2f); margin on %+.2f off %+.2f -> %s\n", pf, ypp(on, 0), ypp(on, 1), d_on,
            ypp(off, 0), ypp(off, 1), d_off, on.vs_base, off.vs_base, d_on < d_off ? "punished more as the game goes on" : "NOT punished more");
    }
    out("\n");

    // 4. Patience.
    out("4. Patience (home callers' patience; run share in neutral situations by quarter, all games / games whose first-half run game failed):\n");
    for (int pat : {1, 10, 20}) {
        const Cfg c{"pat", -1, -1, -1, pat};
        const Agg a = agg(run_all(games, c, true), league_run);
        out("  patience %2d: all", pat);
        for (int k = 0; k < 4; ++k) out(" Q%d %.1f%%", k + 1, 100 * a.runs[std::size_t(k)] / std::max(1.0, a.neutral[std::size_t(k)]));
        out(" | failed (%d games)", int(a.failed));
        for (int k = 0; k < 4; ++k) out(" Q%d %.1f%%", k + 1, 100 * a.fruns[std::size_t(k)] / std::max(1.0, a.fneutral[std::size_t(k)]));
        out("\n");
    }
    if (FILE* f = std::fopen("docs/tuning-notebook.txt", "w")) {
        std::fputs(g_out.c_str(), f);
        std::fclose(f);
    }
    return 0;
}
