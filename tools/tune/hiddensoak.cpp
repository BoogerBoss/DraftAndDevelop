// Hidden traits soak (#91, docs/design/proposals/91-hidden-traits-review.md "Soak checks"; rulebook 23): N games a
// variant on every core, the same seeds in each.
//   A  as built (every trait at 10): off days, the position coach's callouts, lapses (and the long snapper's), big
//      moments, the kicker's moments, the league's numbers;
//   B  #91's raisers off (low energy, the road crowd, the 4th-down moment): what they add;
//   C  only the energy raiser off; D  only the road crowd off;
//   E / F  the home side's players and kicker all clutch 20 against all clutch 1 (and the other way), the margin;
//   G / H  the same in playoff games (big moments: the last 5 minutes, overtime, any 4th down, 3rd downs after halftime);
//   I / J  both teams sent in worn down (fatigue 1: kickoff energy 70), as built and with the energy raiser off.
// Writes docs/tuning-hidden.txt.
#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

#include "footballsim/game.h"

using namespace fsim;

extern int g_hidden_stamina;                                  // main.cpp: --stamina S

namespace {

struct Out {
    double games = 0, snaps = 0, points = 0, home_margin = 0, home_wins = 0;
    double off_days = 0, noticed = 0, lapses = 0, snap_lapses = 0, big = 0, kick_moments = 0;
    double home_off_lapses = 0, home_off_snaps = 0, away_off_lapses = 0, away_off_snaps = 0;
    double rush_att = 0, rush_yards = 0, pass_att = 0, pass_yards = 0, sacks = 0;
    double men = 0;
    std::array<double, 4> under{};
    void add(const Out& o)
    {
        men += o.men;
        for (std::size_t k = 0; k < 4; ++k) under[k] += o.under[k];
        games += o.games; snaps += o.snaps; points += o.points; home_margin += o.home_margin; home_wins += o.home_wins;
        off_days += o.off_days; noticed += o.noticed; lapses += o.lapses; snap_lapses += o.snap_lapses; big += o.big;
        kick_moments += o.kick_moments; home_off_lapses += o.home_off_lapses; home_off_snaps += o.home_off_snaps;
        away_off_lapses += o.away_off_lapses; away_off_snaps += o.away_off_snaps; rush_att += o.rush_att;
        rush_yards += o.rush_yards; pass_att += o.pass_att; pass_yards += o.pass_yards; sacks += o.sacks;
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

Out play(std::uint64_t seed, char v)
{
    GameSetup gs;
    gs.seed = seed;
    if (g_hidden_stamina >= 0)
        for (Team& t : gs.teams)
            every_player(t, [](auto& r) {
                if constexpr (requires { r.stamina; }) r.stamina = g_hidden_stamina;
                if constexpr (requires { r.recovery; }) r.recovery = -1;
            });
    if (v == 'B') {
        gs.rules.lapse_tired = 0;
        gs.rules.lapse_road = 0;
        gs.rules.clutch_fourth_margin = -1;
    }
    if (v == 'C' || v == 'J') gs.rules.lapse_tired = 0;
    if (v == 'I' || v == 'J')
        for (Team& t : gs.teams) t.fatigue.fill(1);
    if (v == 'D') gs.rules.lapse_road = 0;
    if (v == 'E' || v == 'F' || v == 'G' || v == 'H') {
        const bool home_clutch = v == 'E' || v == 'G';
        for (int t = 0; t < 2; ++t) {
            const int c = (t == 0) == home_clutch ? 20 : 1;
            every_player(gs.teams[std::size_t(t)], [&](auto& r) { r.clutch = c; });
            gs.teams[std::size_t(t)].kicker.clutch = c;
            gs.teams[std::size_t(t)].punter.clutch = c;
        }
        gs.playoff = v == 'G' || v == 'H';
    }
    Game g(gs);
    g.play_all();
    Out o;
    o.games = 1;
    const auto& st = g.stats();
    for (int t = 0; t < 2; ++t) {
        const TeamStats& s = st[std::size_t(t)];
        o.snaps += s.plays;
        o.points += g.state().score[std::size_t(t)];
        o.lapses += s.lapses;
        o.snap_lapses += s.snap_lapses;
        o.big += s.big_moment_snaps;
        o.kick_moments += s.kick_moments;
        o.noticed += s.off_days_noticed;
        o.off_days += s.off_days;
        o.rush_att += s.rush_att;
        o.rush_yards += s.rush_yards;
        o.pass_att += s.pass_att;
        o.pass_yards += s.pass_yards;
        o.sacks += s.sacks;
        for (const auto& side : s.snap_energy)
            for (const auto& q : side)
                for (std::size_t b = 0; b < 11; ++b) {
                    o.men += q[b];
                    for (std::size_t k = 0; k < 4; ++k)
                        if (b < 9 - k) o.under[k] += q[b]; // under 90 / 80 / 70 / 60
                }
    }
    // Lapses on each side's offensive snaps (TeamStats::lapses counts both sides of the ball on that offence's snaps).
    o.home_off_lapses = st[0].lapses - st[0].snap_lapses;
    o.home_off_snaps = st[0].plays;
    o.away_off_lapses = st[1].lapses - st[1].snap_lapses;
    o.away_off_snaps = st[1].plays;
    const auto& sc = g.state().score;
    o.home_margin = sc[0] - sc[1];
    o.home_wins = sc[0] > sc[1] ? 1 : sc[0] == sc[1] ? 0.5 : 0;
    return o;
}

Out run_variant(int games, char v)
{
    std::vector<Out> outs(static_cast<std::size_t>(games));
    std::atomic<int> next{0};
    const unsigned cores = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> pool;
    for (unsigned c = 0; c < cores; ++c)
        pool.emplace_back([&] {
            for (int i = next++; i < games; i = next++) outs[std::size_t(i)] = play(910000 + std::uint64_t(i), v);
        });
    for (std::thread& t : pool) t.join();
    Out sum;
    for (const Out& o : outs) sum.add(o);
    return sum;
}

} // namespace

int run_hiddensoak(int games)
{
    std::string text;
    char buf[512];
    auto line = [&](const char* fmt, auto... a) {
        std::snprintf(buf, sizeof buf, fmt, a...);
        std::printf("%s\n", buf);
        text += buf;
        text += "\n";
    };
    line("Hidden traits soak (#91): %d games a variant, seeds 910000+", games);
    const char* names = "ABCDEFGHIJ";
    std::array<Out, 10> r{};
    for (int k = 0; k < 10; ++k) r[std::size_t(k)] = run_variant(games, names[k]);
    const Out& a = r[0];
    const double n = a.games;
    line("");
    line("A as built (every trait 10):");
    line("  off days a game %.1f; the position coach noticed %.1f%% (%.1f a game)", a.off_days / n, 100 * a.noticed / a.off_days, a.noticed / n);
    line("  lapses a game %.1f (%.3f a snap, both sides); long snapper %.3f a game", a.lapses / n, a.lapses / a.snaps, a.snap_lapses / n);
    line("  lapses a snap on the home offence's snaps %.4f, the visitors' %.4f (road x%.2f)", a.home_off_lapses / a.home_off_snaps,
         a.away_off_lapses / a.away_off_snaps, (a.away_off_lapses / a.away_off_snaps) / (a.home_off_lapses / a.home_off_snaps));
    line("  big-moment snaps a game %.1f (%.1f%% of snaps); kicker's moments %.2f a game", a.big / n, 100 * a.big / a.snaps, a.kick_moments / n);
    line("  energy of the men on the field at the snap: under 90 %.1f%%, under 80 %.1f%%, under 70 %.1f%%, under 60 %.1f%%",
         100 * a.under[0] / a.men, 100 * a.under[1] / a.men, 100 * a.under[2] / a.men, 100 * a.under[3] / a.men);
    auto league = [&](const char* name, const Out& o) {
        line("  %-26s points %.2f, yards a carry %.2f, yards a pass attempt %.2f, sacks %.2f, home wins %.1f%% by %.2f", name,
             o.points / (2 * o.games), o.rush_yards / o.rush_att, o.pass_yards / o.pass_att, o.sacks / (2 * o.games),
             100 * o.home_wins / o.games, o.home_margin / o.games);
    };
    line("");
    line("What #91's raisers add (lapses a game; big moments a game):");
    const char* lab[4] = {"A as built", "B raisers off", "C no energy raiser", "D no road crowd"};
    for (int k = 0; k < 4; ++k)
        line("  %-20s lapses %.2f, big-moment snaps %.1f", lab[k], r[std::size_t(k)].lapses / r[std::size_t(k)].games,
             r[std::size_t(k)].big / r[std::size_t(k)].games);
    line("  energy adds %.1f%% to lapses, the road crowd %.1f%%", 100 * (a.lapses / r[2].lapses - 1), 100 * (a.lapses / r[3].lapses - 1));
    line("  worn-down teams (fatigue 1): lapses %.2f a game as built, %.2f without the energy raiser (+%.1f%%)", r[8].lapses / r[8].games,
         r[9].lapses / r[9].games, 100 * (r[8].lapses / r[9].lapses - 1));
    line("");
    line("League numbers:");
    league("A as built", a);
    league("B raisers off", r[1]);
    line("");
    line("Clutch (home side all clutch 20 vs all 1, and the other way; the margin is the home side's):");
    league("E home 20, away 1", r[4]);
    league("F home 1, away 20", r[5]);
    league("G playoff home 20, away 1", r[6]);
    league("H playoff home 1, away 20", r[7]);
    line("  clutch 20 vs 1 is worth %.2f points a game in the regular season (half of E - F), %.2f in playoff games",
         (r[4].home_margin / r[4].games - r[5].home_margin / r[5].games) / 2, (r[6].home_margin / r[6].games - r[7].home_margin / r[7].games) / 2);
    if (FILE* f = std::fopen("docs/tuning-hidden.txt", "w")) {
        std::fputs(text.c_str(), f);
        std::fclose(f);
    }
    return 0;
}
