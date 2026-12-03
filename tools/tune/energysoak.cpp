// Energy soak (Rob 2026-12-03: "more movement in energy throughout the game"; rulebook 25): N games on every core, the
// same seeds each run, and how energy moves - the men on the field at the snap by quarter and side, how often they are
// under 80 / 70 / 60, each slot's share of the snaps and lowest energy, and the league's numbers beside them.
// Levers (each overrides Rules::energy for the run): --cost X (every play cost x X), --fieldrec R, --hurryrec R,
// --benchrec R, --wslow S, --wfloor F, --halfback B, --outat E --backat E (the rotation), --b7out E --b7back E (the back
// seven's), --softk K --softfrom S (low stamina softened), --stamina S (every player's stamina and recovery at S).
// Writes docs/tuning-energy.txt.
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/game.h"

using namespace fsim;

double g_en_softk = -1, g_en_softfrom = -1;
double g_en_out = -1, g_en_back = -1, g_en_b7out = -1, g_en_b7back = -1;
double g_en_cost = -1, g_en_field = -1, g_en_hurry = -1, g_en_bench = -1, g_en_wslow = -1, g_en_wfloor = -1, g_en_half = -1;
int g_en_stamina = -1;

namespace {

struct Out {
    double games = 0, points = 0, home_margin = 0, home_wins = 0;
    double rush_att = 0, rush_yards = 0, pass_att = 0, pass_yards = 0, sacks = 0, injuries = 0, lapses = 0;
    // [side 0 offence, 1 defence][quarter 0..3][bucket 0..10]
    std::array<std::array<std::array<double, 11>, 4>, 2> e{};
    std::array<double, kPeople> share{}, low{}, end{};
    void add(const Out& o)
    {
        games += o.games; points += o.points; home_margin += o.home_margin; home_wins += o.home_wins;
        rush_att += o.rush_att; rush_yards += o.rush_yards; pass_att += o.pass_att; pass_yards += o.pass_yards;
        sacks += o.sacks; injuries += o.injuries; lapses += o.lapses;
        for (std::size_t s = 0; s < 2; ++s)
            for (std::size_t q = 0; q < 4; ++q)
                for (std::size_t b = 0; b < 11; ++b) e[s][q][b] += o.e[s][q][b];
        for (std::size_t p = 0; p < kPeople; ++p) {
            share[p] += o.share[p];
            low[p] += o.low[p];
            end[p] += o.end[p];
        }
    }
};

template <class F>
void every_player(Team& t, F f)
{
    f(t.qb);
    f(t.backup_qb);
    for (auto& r : t.receivers) f(r);
    f(t.te_block);
    f(t.fb_block);
    for (auto& r : t.line) f(r);
    for (auto& r : t.defenders) f(r);
    for (auto& r : t.backers) f(r);
    for (auto& r : t.rush) f(r);
    f(t.tight_end);
    f(t.returner);
    for (auto& r : t.st_core) f(r);
    f(t.bench.rb); f(t.bench.wr); f(t.bench.db); f(t.bench.lb); f(t.bench.edge); f(t.bench.tackle); f(t.bench.ol);
}

Out play(std::uint64_t seed)
{
    GameSetup gs;
    gs.seed = seed;
    EnergyRules& er = gs.rules.energy;
    if (g_en_cost >= 0) {
        er.base_cost *= g_en_cost;
        er.per_metre *= g_en_cost;
        er.per_fast_metre *= g_en_cost;
        er.per_engaged_s *= g_en_cost;
    }
    if (g_en_field >= 0) er.field_recovery = g_en_field;
    if (g_en_hurry >= 0) er.hurry_recovery = g_en_hurry;
    if (g_en_bench >= 0) er.bench_recovery = g_en_bench;
    if (g_en_wslow >= 0) er.workload_slow = g_en_wslow;
    if (g_en_wfloor >= 0) er.workload_floor = g_en_wfloor;
    if (g_en_half >= 0) er.halftime_back = g_en_half;
    if (g_en_softk >= 0) er.soft_k = g_en_softk;
    if (g_en_softfrom >= 0) er.soft_from = g_en_softfrom;
    if (g_en_out >= 0) er.out_at = g_en_out;
    if (g_en_back >= 0) er.back_at = g_en_back;
    if (g_en_b7out >= 0) er.back7_out_at = g_en_b7out;
    if (g_en_b7back >= 0) er.back7_back_at = g_en_b7back;
    if (g_en_stamina >= 0)
        for (Team& t : gs.teams)
            every_player(t, [](auto& r) {
                if constexpr (requires { r.stamina; }) r.stamina = g_en_stamina;
                if constexpr (requires { r.recovery; }) r.recovery = -1;
            });
    Game g(gs);
    g.play_all();
    Out o;
    o.games = 1;
    for (int t = 0; t < 2; ++t) {
        const TeamStats& s = g.stats()[std::size_t(t)];
        o.points += g.state().score[std::size_t(t)];
        o.rush_att += s.rush_att;
        o.rush_yards += s.rush_yards;
        o.pass_att += s.pass_att;
        o.pass_yards += s.pass_yards;
        o.sacks += s.sacks;
        o.injuries += s.injuries;
        o.lapses += s.lapses;
        for (std::size_t sd = 0; sd < 2; ++sd)
            for (std::size_t q = 0; q < 4; ++q)
                for (std::size_t b = 0; b < 11; ++b) o.e[sd][q][b] += s.snap_energy[sd][q][b];
        for (int p = 0; p < kPeople; ++p) {
            const PlayerLoad& pl = g.load(t, p);
            const bool offense = p < kPersonRush || p == kPersonBenchRB || p == kPersonBenchWR || p == kPersonBenchOL;
            const int unit = g.unit_snaps(t, offense);
            o.share[std::size_t(p)] += unit ? double(pl.snaps) / unit / 2 : 0;
            o.low[std::size_t(p)] += pl.low / 2;
            o.end[std::size_t(p)] += pl.energy / 2;
        }
    }
    const auto& sc = g.state().score;
    o.home_margin = sc[0] - sc[1];
    o.home_wins = sc[0] > sc[1] ? 1 : sc[0] == sc[1] ? 0.5 : 0;
    return o;
}

} // namespace

int run_energysoak(int games)
{
    std::vector<Out> outs(static_cast<std::size_t>(games));
    std::atomic<int> next{0};
    const unsigned cores = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> pool;
    for (unsigned c = 0; c < cores; ++c)
        pool.emplace_back([&] {
            for (int i = next++; i < games; i = next++) outs[std::size_t(i)] = play(920000 + std::uint64_t(i));
        });
    for (std::thread& t : pool) t.join();
    Out a;
    for (const Out& o : outs) a.add(o);
    const double n = a.games;

    std::string text;
    char buf[512];
    auto line = [&](const char* fmt, auto... v) {
        std::snprintf(buf, sizeof buf, fmt, v...);
        std::printf("%s\n", buf);
        text += buf;
        text += "\n";
    };
    const EnergyRules d;
    line("Energy soak: %d games, seeds 920000+; cost x%.2f, recovery on the field %.2f (hurry-up %.2f), off the field %.2f, workload slow "
         "%.2f floor %.2f, halftime back %.2f%s",
         games, g_en_cost >= 0 ? g_en_cost : 1.0, g_en_field >= 0 ? g_en_field : d.field_recovery, g_en_hurry >= 0 ? g_en_hurry : d.hurry_recovery,
         g_en_bench >= 0 ? g_en_bench : d.bench_recovery, g_en_wslow >= 0 ? g_en_wslow : d.workload_slow,
         g_en_wfloor >= 0 ? g_en_wfloor : d.workload_floor, g_en_half >= 0 ? g_en_half : d.halftime_back,
         g_en_stamina >= 0 ? (", every stamina " + std::to_string(g_en_stamina)).c_str() : "");
    line("");
    line("Energy of the men on the field at the snap (average; share under 80 / 70 / 60):");
    auto row = [&](const char* name, auto pick) {
        double men = 0, sum = 0, u80 = 0, u70 = 0, u60 = 0;
        for (std::size_t s = 0; s < 2; ++s)
            for (std::size_t q = 0; q < 4; ++q) {
                if (!pick(s, q)) continue;
                for (std::size_t b = 0; b < 11; ++b) {
                    const double c = a.e[s][q][b];
                    men += c;
                    sum += c * (b == 10 ? 100.0 : b * 10 + 5);
                    if (b < 8) u80 += c;
                    if (b < 7) u70 += c;
                    if (b < 6) u60 += c;
                }
            }
        if (men <= 0) men = 1;
        line("  %-18s %5.1f   %5.1f%%  %5.1f%%  %5.1f%%", name, sum / men, 100 * u80 / men, 100 * u70 / men, 100 * u60 / men);
    };
    row("all", [](std::size_t, std::size_t) { return true; });
    const char* qn[4] = {"1st quarter", "2nd quarter", "3rd quarter", "4th quarter"};
    for (std::size_t q = 0; q < 4; ++q) row(qn[q], [q](std::size_t, std::size_t qq) { return qq == q; });
    row("offence", [](std::size_t s, std::size_t) { return s == 0; });
    row("defence", [](std::size_t s, std::size_t) { return s == 1; });
    line("");
    line("Each slot: share of his unit's snaps / lowest energy in the game / energy at the end (averages):");
    for (int p = 0; p < kPersonST0; ++p) {
        if (p == kPersonQB2 || a.share[std::size_t(p)] / n < 0.01) continue;
        line("  %-22s %5.1f%%  low %5.1f  end %5.1f", person_name(p).c_str(), 100 * a.share[std::size_t(p)] / n, a.low[std::size_t(p)] / n,
             a.end[std::size_t(p)] / n);
    }
    line("");
    line("League: points %.2f, yards a carry %.2f, yards a pass attempt %.2f, sacks %.2f, injuries %.2f, lapses %.1f a game; home wins %.1f%% "
         "by %.2f",
         a.points / (2 * n), a.rush_yards / a.rush_att, a.pass_yards / a.pass_att, a.sacks / (2 * n), a.injuries / n, a.lapses / n,
         100 * a.home_wins / n, a.home_margin / n);
    if (FILE* f = std::fopen("docs/tuning-energy.txt", "w")) {
        std::fputs(text.c_str(), f);
        std::fclose(f);
    }
    return 0;
}
