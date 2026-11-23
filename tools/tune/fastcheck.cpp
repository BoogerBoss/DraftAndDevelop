// Fast mode validation (HANDOFF decision 25; rulebook section 29): the same seeds played in full and
// in fast mode, compared as distributions, not just means.
//
// Three levels:
//  1. Games: N AI-vs-AI games a mode on paired seeds. Per team-game: points, plays, yards a play,
//     sacks, pressure rate, completion %, yards an attempt, yards a carry, explosive plays (runs
//     10+, passes 20+), turnovers, penalties, 3rd-down %, red-zone TD %.
//  2. Dropbacks: 11-on-11 passes by protection x coverage (the rulebook section 10 table): pressure,
//     sacks, yards a dropback.
//  3. Designed runs by coverage: yards a carry, stuffed, 10+.
//
// "Matches" (rulebook section 29; set before the calibration, then the per-call threshold refined
// for the number of tests - logged there):
//  - Means: z = (fast - full) / SE of the difference (independent samples: the two modes' games
//    diverge after a few ticks). Every game metric |z| <= 3, and at most 2 of the 13 past 2.
//  - Shapes: a two-sample Kolmogorov-Smirnov test on every game metric; D under the 0.1% critical
//    value 1.95 x sqrt(2 / n) (13 tests: a 1% one would fail a true match one run in eight).
//  - Per call: every protection row, coverage row, play-action and screen row, and run row: |z| <=
//    3.5 on pressure, sacks and yards (about 90 tests: at 3 a true match would fail one run in
//    five); the ALL rows |z| <= 3. The cells are printed for reading, not judged.
//  - The verdict: three independent seed sets (--seeds 0, 5000000, 9000000), 400 games a mode and
//    20 reps each; all three must pass.
// Speed: games a second in each mode (wall clock: the tool's, never the sim's).
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

struct Metric {
    const char* name;
    std::vector<double> v[2]; // [full, fast]
};

double mean(const std::vector<double>& x)
{
    double s = 0;
    for (double a : x) s += a;
    return x.empty() ? 0 : s / double(x.size());
}

double var(const std::vector<double>& x)
{
    if (x.size() < 2) return 0;
    const double m = mean(x);
    double s = 0;
    for (double a : x) s += (a - m) * (a - m);
    return s / double(x.size() - 1);
}

double zscore(const std::vector<double>& a, const std::vector<double>& b)
{
    const double se = std::sqrt(var(a) / double(a.size()) + var(b) / double(b.size()));
    return se > 0 ? (mean(b) - mean(a)) / se : 0;
}

// Two-sample Kolmogorov-Smirnov statistic.
double ks(std::vector<double> a, std::vector<double> b)
{
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    std::size_t i = 0, j = 0;
    double d = 0;
    while (i < a.size() && j < b.size()) {
        const double x = std::min(a[i], b[j]);
        while (i < a.size() && a[i] <= x) ++i;
        while (j < b.size() && b[j] <= x) ++j;
        d = std::max(d, std::abs(double(i) / double(a.size()) - double(j) / double(b.size())));
    }
    return d;
}

double pct(std::vector<double> x, double p)
{
    if (x.empty()) return 0;
    std::sort(x.begin(), x.end());
    return x[std::size_t(std::lround(p * double(x.size() - 1)))];
}

// A rate's z between two modes (binomial counts).
double zrate(double k1, double n1, double k2, double n2)
{
    if (n1 <= 0 || n2 <= 0) return 0;
    const double p1 = k1 / n1, p2 = k2 / n2;
    const double se = std::sqrt(p1 * (1 - p1) / n1 + p2 * (1 - p2) / n2);
    return se > 0 ? (p2 - p1) / se : 0;
}

struct Rates {
    double n = 0, pressure = 0, sacks = 0, yards = 0, yards_sq = 0, doubles = 0, ttt = 0, thrown = 0;
    double p_engaged = 0, p_by[4] = {}, p_time = 0;
    void add(const PassReport& r)
    {
        ++n;
        if (r.pressured) {
            p_engaged += r.pressure_engaged ? 1 : 0;
            p_by[r.pressure_by < 0 ? 3 : r.pressure_by == 0 || r.pressure_by == 3 ? 0 : r.pressure_by < 4 ? 1 : 2] += 1;
            p_time += r.pressure_time;
        }
        doubles += r.doubles / 60.0;
        if (r.time_to_throw > 0 && !r.run) {
            ttt += r.time_to_throw;
            ++thrown;
        }
        pressure += r.pressured ? 1 : 0;
        sacks += r.outcome == PassOutcome::Sack ? 1 : 0;
        yards += r.yards;
        yards_sq += double(r.yards) * double(r.yards);
    }
    double ymean() const { return n > 0 ? yards / n : 0; }
    double yvar() const { return n > 1 ? (yards_sq - yards * yards / n) / (n - 1) : 0; }
};

double zyards(const Rates& a, const Rates& b)
{
    const double se = std::sqrt(a.yvar() / std::max(1.0, a.n) + b.yvar() / std::max(1.0, b.n));
    return se > 0 ? (b.ymean() - a.ymean()) / se : 0;
}

// Run f(0..n-1) on every core (each call its own sim; callers gather results by index).
template <class F> void parallel_for(int n, F f)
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

const char* flag(double z) { return std::abs(z) > 3.5 ? "FAIL" : std::abs(z) > 2 ? "(2+)" : ""; }

} // namespace

extern double g_fast_scr; // main.cpp: --scr X, fast mode's scramble scale
int run_fastcheck(int games, int reps, int step_ticks, int substeps, double arm, double ahead, double hold, bool menu, std::uint64_t seed_base)
{
    using clock = std::chrono::steady_clock;
    int failures = 0;
    int threads_used = 1;
    std::printf("Fast mode check: a step of %d ticks, physics in %d pass%s (full: 1 tick, 1 pass)\n\n", step_ticks, substeps, substeps == 1 ? "" : "es");

    // ---- 1. Games -------------------------------------------------------------------------
    std::vector<Metric> m = {{"points"},       {"plays"},          {"yards a play"},  {"sacks"},          {"pressure rate"},
                             {"completion %"}, {"yards an attempt"}, {"yards a carry"}, {"explosive plays"}, {"turnovers"},
                             {"penalties"},    {"3rd-down %"},     {"red-zone TD %"}};
    constexpr int kMetrics = 13, kDiag = 7;
    struct GameOut {
        double v[2][kMetrics] = {};
        bool has_rz[2] = {};
        double diag[kDiag] = {}; // completions, air yards, YAC, screens, screen yards, play-action, PA yards
    };
    double secs[2] = {};
    double diag[2][kDiag] = {};
    for (int mode = 0; mode < 2 && games > 0; ++mode) {
        const auto t0 = clock::now();
        std::vector<GameOut> out(static_cast<std::size_t>(games));
        auto play = [&](int g) {
            GameSetup gs;
            gs.teams[0].name = "Home";
            gs.teams[1].name = "Away";
            gs.seed = 31000ULL + seed_base + std::uint64_t(g) * 977ULL;
            gs.rules.protection_menu = menu;
            gs.fast.on = mode == 1;
            gs.fast.step_ticks = step_ticks;
            gs.fast.substeps = substeps;
            gs.fast.engage_arm = arm;
            gs.fast.read_ahead = ahead;
            gs.fast.hold_scale = hold;
            gs.fast.scramble_scale = g_fast_scr;
            Game game(gs);
            GameOut& go = out[std::size_t(g)];
            // Per team: snaps, yards, dropbacks and pressures, explosive plays, red-zone drives and TDs.
            double snaps[2] = {}, yards[2] = {}, drops[2] = {}, press[2] = {}, expl[2] = {}, rz[2] = {}, rz_td[2] = {};
            int rz_drive = -1; // the team whose current drive reached the red zone
            for (int guard = 0; guard < 2000 && !game.over(); ++guard) {
                const PassSetup s = game.setup_for_next();
                if (game.over()) break;
                if (!game.pending()) continue; // nothing to snap (play_next does the same)
                const int o = game.state().offense;
                if (rz_drive >= 0 && rz_drive != o) rz_drive = -1; // the ball changed hands
                if (game.state().yardline >= 80 && rz_drive != o) {
                    rz_drive = o;
                    ++rz[o];
                }
                const PassReport r = PassPlay(s).run();
                ++snaps[o];
                yards[o] += r.yards;
                const bool dropback = !r.run || r.scramble;
                if (dropback) {
                    ++drops[o];
                    press[o] += r.pressured ? 1 : 0;
                }
                if (!r.run && r.outcome == PassOutcome::Complete) {
                    go.diag[0] += 1;
                    go.diag[1] += r.air_yards;
                    go.diag[2] += r.yards - r.air_yards;
                }
                if (!r.run && r.screen > 0) {
                    go.diag[3] += 1;
                    go.diag[4] += r.yards;
                } else if (!r.run && s.run < 0 && s.play >= 0 && s.play < int(playbook().size()) && playbook()[std::size_t(s.play)].fake > 0) {
                    go.diag[5] += 1;
                    go.diag[6] += r.yards;
                }
                if ((r.run && !r.scramble && r.yards >= 10) || (!r.run && r.outcome == PassOutcome::Complete && r.yards >= 20)) ++expl[o];
                if (r.touchdown && !r.defense_recovered && r.outcome != PassOutcome::Interception && rz_drive == o) {
                    ++rz_td[o];
                    rz_drive = -1;
                }
                game.apply(r);
            }
            for (int t = 0; t < 2; ++t) {
                const TeamStats& st = game.stats()[std::size_t(t)];
                double* v = go.v[t];
                v[0] = game.state().score[std::size_t(t)];
                v[1] = st.plays;
                v[2] = snaps[t] > 0 ? yards[t] / snaps[t] : 0;
                v[3] = st.sacks;
                v[4] = drops[t] > 0 ? press[t] / drops[t] : 0;
                v[5] = st.pass_att > 0 ? double(st.completions) / st.pass_att : 0;
                v[6] = st.pass_att > 0 ? double(st.pass_yards) / st.pass_att : 0;
                v[7] = st.rush_att > 0 ? double(st.rush_yards) / st.rush_att : 0;
                v[8] = expl[t];
                v[9] = st.interceptions + st.fumbles_lost;
                v[10] = st.penalties;
                v[11] = st.third_att > 0 ? double(st.third_conv) / st.third_att : 0;
                go.has_rz[t] = rz[t] > 0;
                v[12] = rz[t] > 0 ? rz_td[t] / rz[t] : 0;
            }
        };
        // Games on parallel threads (each game is its own deterministic sim; gathered in order).
        std::atomic<int> next{0};
        std::vector<std::thread> pool;
        const int nt = std::max(1, std::min(int(std::thread::hardware_concurrency()), games));
        for (int k = 0; k < nt; ++k)
            pool.emplace_back([&] {
                for (int g = next++; g < games; g = next++) play(g);
            });
        for (std::thread& t : pool) t.join();
        for (const GameOut& go : out) {
            for (int t = 0; t < 2; ++t)
                for (int k = 0; k < kMetrics; ++k)
                    if (k != 12 || go.has_rz[t]) m[std::size_t(k)].v[mode].push_back(go.v[t][k]);
            for (int k = 0; k < kDiag; ++k) diag[mode][k] += go.diag[k];
        }
        secs[mode] = std::chrono::duration<double>(clock::now() - t0).count();
        threads_used = nt;
    }
    if (games > 0) {
        std::printf("1. Games: %d a mode, paired seeds (team-games: %zu full, %zu fast)\n", games, m[0].v[0].size(), m[0].v[1].size());
        std::printf("   speed (%d threads, wall clock): full %.1f games/s, fast %.1f games/s (x%.2f)\n\n", threads_used, games / secs[0], games / secs[1],
                    secs[0] / secs[1]);
        std::printf("   %-17s %8s %8s %6s %6s %5s   %-26s %-26s\n", "", "full", "fast", "z", "KS D", "crit", "full p10/25/50/75/90", "fast p10/25/50/75/90");
        int past2 = 0;
        for (const Metric& x : m) {
            const double z = zscore(x.v[0], x.v[1]);
            const double d = ks(x.v[0], x.v[1]);
            const double n1 = double(x.v[0].size()), n2 = double(x.v[1].size());
            const double crit = 1.949 * std::sqrt((n1 + n2) / (n1 * n2)); // the 0.1% level
            const bool fail = std::abs(z) > 3 || d > crit;
            past2 += std::abs(z) > 2 ? 1 : 0;
            failures += fail ? 1 : 0;
            auto q = [&](const std::vector<double>& v) {
                char b[64];
                std::snprintf(b, sizeof b, "%.3g/%.3g/%.3g/%.3g/%.3g", pct(v, 0.1), pct(v, 0.25), pct(v, 0.5), pct(v, 0.75), pct(v, 0.9));
                return std::string(b);
            };
            std::printf("   %-17s %8.3f %8.3f %+6.2f %6.3f %5.3f   %-26s %-26s %s\n", x.name, mean(x.v[0]), mean(x.v[1]), z, d, crit, q(x.v[0]).c_str(),
                        q(x.v[1]).c_str(), fail ? "FAIL" : std::abs(z) > 2 ? "(2+)" : "");
        }
        if (past2 > 2) ++failures;
        std::printf("   game metrics past |z| 2: %d (allowed 2)\n", past2);
        auto per = [](const double* d, int k, int n) { return d[k] / std::max(1.0, d[n]); };
        std::printf("   (read only) a completion: air %.2f / %.2f yd, after the catch %.2f / %.2f; screens %.2f / %.2f yd (%.0f / %.0f); "
                    "play-action %.2f / %.2f yd (%.0f / %.0f)\n\n",
                    per(diag[0], 1, 0), per(diag[1], 1, 0), per(diag[0], 2, 0), per(diag[1], 2, 0), per(diag[0], 4, 3), per(diag[1], 4, 3), diag[0][3],
                    diag[1][3], per(diag[0], 6, 5), per(diag[1], 6, 5), diag[0][5], diag[1][5]);
    }

    // ---- 2. Dropbacks by protection x coverage -------------------------------------------
    struct ProtCase {
        Protection p;
        int personnel;
    };
    const ProtCase prots[] = {{Protection::Jet, 10}, {Protection::HalfSlideL, 10}, {Protection::SlideL, 10},
                              {Protection::BOB, 10}, {Protection::SevenL, 11},     {Protection::MaxL, 21}};
    constexpr int kProts = 6;
    std::array<std::array<Rates, kCoverageCount>, kProts> cell[2];
    Rates fam[2][3]; // straight dropbacks, play-action and boots, screens
    const auto& book = playbook();
    if (reps > 0) {
        // Every snap is its own sim: run them on parallel threads, gather in order.
        const int nc = int(book.size());
        const int per_mode = kProts * nc * kCoverageCount * reps;
        std::vector<PassReport> reps_out(static_cast<std::size_t>(2 * per_mode));
        parallel_for(2 * per_mode, [&](int idx) {
            int k = idx;
            const int i = k % reps;
            k /= reps;
            const int cov = k % kCoverageCount;
            k /= kCoverageCount;
            const int c = k % nc;
            k /= nc;
            const int pi = k % kProts;
            const int mode = k / kProts;
            PassSetup s;
            if (mode == 1) {
                s.step_ticks = step_ticks;
                s.substeps = substeps;
                s.engage_arm = arm;
                s.read_ahead = ahead;
                s.hold_scale = hold;
                s.scramble_scale = g_fast_scr;
            }
            s.play = c;
            s.coverage = static_cast<Coverage>(cov);
            s.full_line = true;
            s.protection = prots[pi].p;
            s.personnel = prots[pi].personnel;
            s.te_side = (i & 1) ? 1 : -1;
            s.seed = 61000ULL + seed_base + std::uint64_t(pi) * 1000003ULL + std::uint64_t(c) * 7919ULL + std::uint64_t(cov) * 104729ULL + std::uint64_t(i);
            reps_out[static_cast<std::size_t>(idx)] = PassPlay(s).run();
        });
        for (int idx = 0; idx < 2 * per_mode; ++idx) {
            int k = idx / reps;
            const int cov = k % kCoverageCount;
            k /= kCoverageCount;
            const int c = k % nc;
            k /= nc;
            const int pi = k % kProts;
            const int mode = k / kProts;
            const PassReport& r = reps_out[static_cast<std::size_t>(idx)];
            const int f = r.screen > 0 ? 2 : book[std::size_t(c)].fake > 0 ? 1 : 0;
            fam[mode][f].add(r);
            if (f == 0) cell[mode][std::size_t(pi)][std::size_t(cov)].add(r); // the protection table: straight dropbacks
        }
        std::printf("2. Pass plays (11-on-11, every concept x coverage x %d reps a protection; the tables: straight dropbacks): full / fast, z\n", reps);
        std::printf("   %-18s %26s %26s %28s\n", "", "pressure", "sacks", "yards a dropback");
        auto row = [&](const char* name, const Rates& a, const Rates& b) {
            const double zp = zrate(a.pressure, a.n, b.pressure, b.n), zs = zrate(a.sacks, a.n, b.sacks, b.n), zy = zyards(a, b);
            const double lim = std::string(name) == "ALL" ? 3 : 3.5;
            const bool fail = std::abs(zp) > lim || std::abs(zs) > lim || std::abs(zy) > lim;
            failures += fail ? 1 : 0;
            std::printf("   %-18s %6.1f%% / %5.1f%% %+5.1f %4s %5.1f%% / %5.1f%% %+5.1f %4s %5.2f / %5.2f %+5.1f %4s %s\n", name, 100 * a.pressure / a.n,
                        100 * b.pressure / b.n, zp, flag(zp), 100 * a.sacks / a.n, 100 * b.sacks / b.n, zs, flag(zs), a.ymean(), b.ymean(), zy, flag(zy),
                        fail ? "FAIL" : "");
        };
        auto merge = [](Rates& t, const Rates& x) {
            t.n += x.n;
            t.pressure += x.pressure;
            t.sacks += x.sacks;
            t.yards += x.yards;
            t.yards_sq += x.yards_sq;
            t.doubles += x.doubles;
            t.p_engaged += x.p_engaged;
            t.p_time += x.p_time;
            for (int q = 0; q < 4; ++q) t.p_by[q] += x.p_by[q];
            t.ttt += x.ttt;
            t.thrown += x.thrown;
        };
        Rates all[2];
        for (int pi = 0; pi < kProts; ++pi) {
            Rates t[2];
            for (int mode = 0; mode < 2; ++mode)
                for (int cov = 0; cov < kCoverageCount; ++cov) merge(t[mode], cell[mode][std::size_t(pi)][std::size_t(cov)]);
            merge(all[0], t[0]);
            merge(all[1], t[1]);
            row(to_string(prots[pi].p), t[0], t[1]);
            std::printf("   %-18s double teams %.2f / %.2f s a dropback, time to throw %.2f / %.2f s\n", "", t[0].doubles / t[0].n, t[1].doubles / t[1].n,
                        t[0].ttt / std::max(1.0, t[0].thrown), t[1].ttt / std::max(1.0, t[1].thrown));
            for (int mode = 0; mode < 2; ++mode) {
                const double np = std::max(1.0, t[mode].pressure);
                std::printf("   %-18s %s pressures: engaged %.0f%%, by ends %.0f%% tackles %.0f%% blitzers %.0f%%, at %.2f s\n", "", mode ? "fast" : "full",
                            100 * t[mode].p_engaged / np, 100 * t[mode].p_by[0] / np, 100 * t[mode].p_by[1] / np, 100 * t[mode].p_by[2] / np, t[mode].p_time / np);
            }
        }
        std::printf("\n");
        for (int cov = 0; cov < kCoverageCount; ++cov) {
            Rates t[2];
            for (int mode = 0; mode < 2; ++mode)
                for (int pi = 0; pi < kProts; ++pi) merge(t[mode], cell[mode][std::size_t(pi)][std::size_t(cov)]);
            row(to_string(static_cast<Coverage>(cov)), t[0], t[1]);
        }
        row("ALL", all[0], all[1]);
        std::printf("\n");
        row("play-action, boot", fam[0][1], fam[1][1]);
        row("screens", fam[0][2], fam[1][2]);
        std::printf("\n   Sacks by protection x coverage, full / fast (read only: ~%d snaps a cell):\n   %-12s", int(cell[0][0][0].n), "");
        for (int cov = 0; cov < kCoverageCount; ++cov) std::printf(" %11.11s", to_string(static_cast<Coverage>(cov)));
        std::printf("\n");
        for (int pi = 0; pi < kProts; ++pi) {
            std::printf("   %-12.12s", to_string(prots[pi].p));
            for (int cov = 0; cov < kCoverageCount; ++cov) {
                const Rates& a = cell[0][std::size_t(pi)][std::size_t(cov)];
                const Rates& b = cell[1][std::size_t(pi)][std::size_t(cov)];
                std::printf("   %3.0f / %3.0f", 100 * a.sacks / std::max(1.0, a.n), 100 * b.sacks / std::max(1.0, b.n));
            }
            std::printf("\n");
        }
        std::printf("\n");

        // ---- 3. Designed runs ------------------------------------------------------------
        struct RunRow {
            double n = 0, yards = 0, yards_sq = 0, stuffed = 0, ten = 0;
        };
        std::array<RunRow, kCoverageCount> runs[2];
        const int nr = int(run_book().size());
        const int run_reps = reps * 2;
        const int runs_per_mode = nr * kCoverageCount * run_reps;
        std::vector<PassReport> run_out(static_cast<std::size_t>(2 * runs_per_mode));
        parallel_for(2 * runs_per_mode, [&](int idx) {
            int q = idx;
            const int i = q % run_reps;
            q /= run_reps;
            const int cov = q % kCoverageCount;
            q /= kCoverageCount;
            const int k = q % nr;
            const int mode = q / nr;
            PassSetup s;
            if (mode == 1) {
                s.step_ticks = step_ticks;
                s.substeps = substeps;
                s.engage_arm = arm;
                s.read_ahead = ahead;
                s.hold_scale = hold;
                s.scramble_scale = g_fast_scr;
            }
            s.run = k;
            s.coverage = static_cast<Coverage>(cov);
            s.full_line = true;
            s.te_side = (i & 1) ? 1 : -1;
            s.seed = 880000ULL + seed_base + std::uint64_t(k) * 7919ULL + std::uint64_t(cov) * 104729ULL + std::uint64_t(i);
            run_out[static_cast<std::size_t>(idx)] = PassPlay(s).run();
        });
        for (int idx = 0; idx < 2 * runs_per_mode; ++idx) {
            const int q = idx / run_reps;
            const int cov = q % kCoverageCount;
            const int mode = q / kCoverageCount / nr;
            const PassReport& r = run_out[static_cast<std::size_t>(idx)];
            RunRow& rr = runs[mode][std::size_t(cov)];
            ++rr.n;
            rr.yards += r.yards;
            rr.yards_sq += double(r.yards) * double(r.yards);
            rr.stuffed += r.yards <= 0 ? 1 : 0;
            rr.ten += r.yards >= 10 ? 1 : 0;
        }
        std::printf("3. Designed runs (every run x coverage x %d reps): full / fast, z\n", reps * 2);
        std::printf("   %-18s %26s %26s %26s\n", "", "yards a carry", "stuffed", "10+");
        auto run_row = [&](const char* name, const RunRow& a, const RunRow& b) {
            auto mv = [](const RunRow& r, double& mu, double& v) {
                mu = r.n > 0 ? r.yards / r.n : 0;
                v = r.n > 1 ? (r.yards_sq - r.yards * r.yards / r.n) / (r.n - 1) : 0;
            };
            double ma, va, mb, vb;
            mv(a, ma, va);
            mv(b, mb, vb);
            const double se = std::sqrt(va / std::max(1.0, a.n) + vb / std::max(1.0, b.n));
            const double zy = se > 0 ? (mb - ma) / se : 0;
            const double zs = zrate(a.stuffed, a.n, b.stuffed, b.n), zt = zrate(a.ten, a.n, b.ten, b.n);
            const double lim = std::string(name) == "ALL" ? 3 : 3.5;
            const bool fail = std::abs(zy) > lim || std::abs(zs) > lim || std::abs(zt) > lim;
            failures += fail ? 1 : 0;
            std::printf("   %-18s %5.2f / %5.2f %+5.1f %4s %5.1f%% / %5.1f%% %+5.1f %4s %5.1f%% / %5.1f%% %+5.1f %4s %s\n", name, ma, mb, zy, flag(zy),
                        100 * a.stuffed / a.n, 100 * b.stuffed / b.n, zs, flag(zs), 100 * a.ten / a.n, 100 * b.ten / b.n, zt, flag(zt), fail ? "FAIL" : "");
        };
        RunRow tot[2];
        for (int cov = 0; cov < kCoverageCount; ++cov) {
            run_row(to_string(static_cast<Coverage>(cov)), runs[0][std::size_t(cov)], runs[1][std::size_t(cov)]);
            for (int mode = 0; mode < 2; ++mode) {
                const RunRow& x = runs[mode][std::size_t(cov)];
                tot[mode].n += x.n;
                tot[mode].yards += x.yards;
                tot[mode].yards_sq += x.yards_sq;
                tot[mode].stuffed += x.stuffed;
                tot[mode].ten += x.ten;
            }
        }
        run_row("ALL", tot[0], tot[1]);
        std::printf("\n");
    }

    std::printf("RESULT: %s (%d check%s failed)\n", failures == 0 ? "MATCHES" : "DOES NOT MATCH", failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
