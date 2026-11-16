// Tuning runner (M4): plays N pass-rush reps for every blocker x rusher rating matchup and
// reports how often each side wins, how fast pressure comes, and how reps end.
//
//   tune [--reps N] [--csv path] [--style power|finesse|balanced]
//
// Prints a summary table plus the HANDOFF section 9 checks, and writes one CSV row per matchup.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "footballsim/drill.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

struct Tier {
    const char* name;
    int rating;
};

const Tier kTiers[] = {{"poor", 45}, {"backup", 58}, {"average", 70}, {"good", 82}, {"elite", 94}};

struct Stats {
    int reps = 0;
    int rusher_wins = 0;
    int wins_in_2_5 = 0; // rusher beat the block within 2.5 s (pass-rush-win-rate style)
    int sacks = 0;
    int pressures = 0;
    int holds = 0;
    int blocker_down = 0;
    int stalemates = 0;
    int pancakes = 0;
    int moves = 0;
    int countered = 0;
    std::vector<double> pressure_times;
    int by_move[5] = {};

    double pct(int n) const { return reps ? 100.0 * n / reps : 0; }
    double median_pressure() const
    {
        if (pressure_times.empty()) return -1;
        std::vector<double> t = pressure_times;
        std::sort(t.begin(), t.end());
        return t[t.size() / 2];
    }
};

Stats run_matchup(int blocker, int rusher, RushStyle style, int reps)
{
    Stats s;
    for (int i = 0; i < reps; ++i) {
        DrillSetup setup;
        setup.blocker = LinemanRatings::tackle(blocker);
        setup.rusher = LinemanRatings::edge_rusher(rusher);
        setup.style = style;
        setup.seed = 1000003ULL * static_cast<std::uint64_t>(blocker) + 7919ULL * static_cast<std::uint64_t>(rusher)
            + static_cast<std::uint64_t>(i);
        PassRushDrill drill(setup);
        const DrillReport r = drill.run();
        ++s.reps;
        s.moves += r.moves;
        s.countered += r.moves_countered;
        const bool won = rusher_won(r.outcome);
        if (won) {
            ++s.rusher_wins;
            ++s.by_move[static_cast<int>(r.winning_move)];
        }
        const double beat_time = r.shed_time >= 0 ? r.shed_time : r.pressure_time;
        if (won && beat_time >= 0 && beat_time <= 2.5) ++s.wins_in_2_5;
        if (r.pressure_time >= 0) s.pressure_times.push_back(r.pressure_time);
        switch (r.outcome) {
        case DrillOutcome::Sack: ++s.sacks; break;
        case DrillOutcome::Pressure: ++s.pressures; break;
        case DrillOutcome::Hold: ++s.holds; break;
        case DrillOutcome::BlockerDown: ++s.blocker_down; break;
        case DrillOutcome::Stalemate: ++s.stalemates; break;
        case DrillOutcome::Pancake: ++s.pancakes; break;
        case DrillOutcome::InProgress: break;
        }
    }
    return s;
}

RushStyle parse_style(const char* s)
{
    if (!std::strcmp(s, "power")) return RushStyle::Power;
    if (!std::strcmp(s, "finesse")) return RushStyle::Finesse;
    return RushStyle::Balanced;
}

} // namespace

// --passing: 7-on-7 pass plays, every concept against every coverage.
int run_passing(int reps)
{
    struct Row {
        int plays = 0, att = 0, comp = 0, ints = 0, sacks = 0, drops = 0, pbu = 0, away = 0, ground = 0, td = 0;
        double yards = 0, air = 0, ttt = 0, sep = 0;
    };
    auto add = [](Row& row, const PassReport& r) {
        ++row.plays;
        if (r.outcome == PassOutcome::Sack) { ++row.sacks; return; }
        ++row.att;
        row.ttt += r.time_to_throw;
        row.sep += r.separation;
        if (r.outcome == PassOutcome::Complete) { ++row.comp; row.yards += r.yards; row.air += r.air_yards; }
        if (r.outcome == PassOutcome::Interception) ++row.ints;
        if (r.touchdown) ++row.td;
        if (r.dropped) ++row.drops;
        else if (r.broken_up) ++row.pbu;
        else if (r.thrown_away) ++row.away;
        else if (r.outcome == PassOutcome::Incomplete) ++row.ground;
    };
    auto print = [](const char* name, const Row& r) {
        const double a = r.att ? r.att : 1;
        std::printf("%-18s %5.1f%% %5.1f %5.1f%% %5.1f%%  %5.2f  %5.2f | drop %4.1f%% pbu %4.1f%% away %4.1f%% missed %4.1f%%\n", name,
                    100 * r.comp / a, r.yards / a, 100 * r.ints / a, r.plays ? 100.0 * r.sacks / r.plays : 0, r.ttt / a, r.sep / a,
                    100 * r.drops / a, 100 * r.pbu / a, 100 * r.away / a, 100 * r.ground / a);
    };
    const auto& book = playbook();
    Row total, by_cov[3];
    std::vector<Row> by_play(book.size());
    for (int c = 0; c < int(book.size()); ++c) {
        for (int cov = 0; cov < 3; ++cov) {
            for (int i = 0; i < reps; ++i) {
                PassSetup s;
                s.play = c;
                s.coverage = static_cast<Coverage>(cov);
                s.seed = 50000ULL + std::uint64_t(c) * 7919ULL + std::uint64_t(cov) * 104729ULL + std::uint64_t(i);
                const PassReport r = PassPlay(s).run();
                add(total, r);
                add(by_cov[cov], r);
                add(by_play[std::size_t(c)], r);
            }
        }
    }
    std::printf("7-on-7 passing, %d reps per play x coverage (all ratings 75-80)\n\n", reps);
    std::printf("%-18s %6s %5s %6s %6s  %5s  %5s\n", "", "comp", "ypa", "int", "sack", "ttt", "sep");
    print("ALL", total);
    std::printf("\n");
    for (int cov = 0; cov < 3; ++cov) print(to_string(static_cast<Coverage>(cov)), by_cov[cov]);
    std::printf("\n");
    for (std::size_t c = 0; c < book.size(); ++c) print(book[c].name, by_play[c]);
    const double a = total.att ? total.att : 1;
    std::printf("\nTargets (NFL-like, no pass rush): completion 60-70%% %s, yards/attempt 6.5-8.5 %s, interceptions 1.5-3.5%% %s\n",
                (total.comp / a > 0.6 && total.comp / a < 0.7) ? "OK" : "OFF",
                (total.yards / a > 6.5 && total.yards / a < 8.5) ? "OK" : "OFF",
                (total.ints / a > 0.015 && total.ints / a < 0.035) ? "OK" : "OFF");
    return 0;
}

int main(int argc, char** argv)
{
    int reps = 400;
    const char* csv_path = nullptr;
    RushStyle style = RushStyle::Balanced;
    bool sweep = false;
    bool passing = false;
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--sweep")) sweep = true;
        if (!std::strcmp(argv[i], "--passing")) passing = true;
        if (!std::strcmp(argv[i], "--reps") && i + 1 < argc) reps = std::atoi(argv[++i]);
        else if (!std::strcmp(argv[i], "--csv") && i + 1 < argc) csv_path = argv[++i];
        else if (!std::strcmp(argv[i], "--style") && i + 1 < argc) style = parse_style(argv[++i]);
    }

    if (passing) return run_passing(reps);
    if (sweep) {
        // One rating at a time: average tackle vs average edge, then raise a single attribute.
        struct Attr {
            const char* name;
            int LinemanRatings::*field;
        };
        const Attr attrs[] = {{"strength", &LinemanRatings::strength},   {"footwork", &LinemanRatings::footwork},
                              {"technique", &LinemanRatings::technique}, {"balance", &LinemanRatings::balance},
                              {"awareness", &LinemanRatings::awareness}, {"speed", &LinemanRatings::speed},
                              {"power moves", &LinemanRatings::power_moves},
                              {"finesse moves", &LinemanRatings::finesse_moves}};
        auto rate = [&](LinemanRatings b, LinemanRatings r) {
            int wins = 0;
            for (int i = 0; i < reps; ++i) {
                DrillSetup setup;
                setup.blocker = b;
                setup.rusher = r;
                setup.style = style;
                setup.seed = 77 + static_cast<std::uint64_t>(i);
                if (rusher_won(PassRushDrill(setup).run().outcome)) ++wins;
            }
            return 100.0 * wins / reps;
        };
        std::printf("Baseline average vs average: rusher wins %.1f%%\n\n",
                    rate(LinemanRatings::tackle(70), LinemanRatings::edge_rusher(70)));
        std::printf("%-14s %18s %18s\n", "attribute", "blocker at 94", "rusher at 94");
        for (const Attr& a : attrs) {
            LinemanRatings b = LinemanRatings::tackle(70), r = LinemanRatings::edge_rusher(70);
            b.*a.field = 94;
            const double with_b = rate(b, LinemanRatings::edge_rusher(70));
            r.*a.field = 94;
            const double with_r = rate(LinemanRatings::tackle(70), r);
            std::printf("%-14s %17.1f%% %17.1f%%\n", a.name, with_b, with_r);
        }
        return 0;
    }

    std::FILE* csv = csv_path ? std::fopen(csv_path, "w") : nullptr;
    if (csv) {
        std::fprintf(csv, "blocker,rusher,reps,rusher_win_pct,win_2_5s_pct,sack_pct,pressure_pct,hold_pct,"
                          "blocker_down_pct,stalemate_pct,pancake_pct,median_pressure_s,moves_per_rep,"
                          "countered_pct,won_bull,won_swim,won_spin,won_long_arm,won_no_move\n");
    }

    std::printf("Pass-rush drill: %d reps per matchup. Cells = rusher win %% (wins inside 2.5 s).\n\n", reps);
    std::printf("%-16s", "blocker \\ rusher");
    for (const Tier& r : kTiers) std::printf("%16s", r.name);
    std::printf("\n");

    Stats grid[5][5];
    for (int bi = 0; bi < 5; ++bi) {
        std::printf("%-16s", kTiers[bi].name);
        for (int ri = 0; ri < 5; ++ri) {
            const Stats s = run_matchup(kTiers[bi].rating, kTiers[ri].rating, style, reps);
            grid[bi][ri] = s;
            char cell[32];
            std::snprintf(cell, sizeof cell, "%5.1f (%4.1f)", s.pct(s.rusher_wins), s.pct(s.wins_in_2_5));
            std::printf("%16s", cell);
            if (csv) {
                std::fprintf(csv, "%d,%d,%d,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.3f,%.2f,%.2f,%d,%d,%d,%d,%d\n",
                             kTiers[bi].rating, kTiers[ri].rating, s.reps, s.pct(s.rusher_wins), s.pct(s.wins_in_2_5),
                             s.pct(s.sacks), s.pct(s.pressures), s.pct(s.holds), s.pct(s.blocker_down),
                             s.pct(s.stalemates), s.pct(s.pancakes), s.median_pressure(),
                             s.reps ? double(s.moves) / s.reps : 0,
                             s.moves ? 100.0 * s.countered / s.moves : 0, s.by_move[1], s.by_move[2], s.by_move[3],
                             s.by_move[4], s.by_move[0]);
            }
        }
        std::printf("\n");
    }
    if (csv) std::fclose(csv);

    const Stats& avg = grid[2][2];
    std::printf("\nAverage vs average: rusher wins %.1f%%  (sack %.1f, pressure %.1f, hold %.1f, blocker down %.1f)\n",
                avg.pct(avg.rusher_wins), avg.pct(avg.sacks), avg.pct(avg.pressures), avg.pct(avg.holds),
                avg.pct(avg.blocker_down));
    std::printf("                    blocker wins %.1f%%  (stalemate %.1f, pancake %.1f)\n",
                100 - avg.pct(avg.rusher_wins), avg.pct(avg.stalemates), avg.pct(avg.pancakes));
    std::printf("                    median time to pressure %.2f s, %.1f moves/rep, %.0f%% countered\n",
                avg.median_pressure(), double(avg.moves) / avg.reps, avg.moves ? 100.0 * avg.countered / avg.moves : 0);
    std::printf("                    winning moves: bull %d, swim %d, spin %d, long arm %d, none %d\n", avg.by_move[1],
                avg.by_move[2], avg.by_move[3], avg.by_move[4], avg.by_move[0]);

    // HANDOFF section 9 checks.
    const Stats& elite_vs_avg = grid[4][2];
    const double blocker_wins = 100 - elite_vs_avg.pct(elite_vs_avg.rusher_wins);
    const bool most_not_all = blocker_wins >= 60 && blocker_wins <= 95;
    std::printf("\nTargets\n");
    std::printf("  Elite tackle vs average edge: blocker wins %.1f%%  -> %s (want most reps, not all: 60-95%%)\n",
                blocker_wins, most_not_all ? "OK" : "OFF");
    const double med = avg.median_pressure();
    std::printf("  Median time to pressure (avg vs avg): %.2f s -> %s (want about 2.5 s)\n", med,
                med > 2.0 && med < 3.0 ? "OK" : "OFF");
    bool monotonic = true;
    for (int bi = 0; bi < 5; ++bi) {
        for (int ri = 1; ri < 5; ++ri) {
            if (grid[bi][ri].rusher_wins + reps / 25 < grid[bi][ri - 1].rusher_wins) monotonic = false;
        }
    }
    std::printf("  Better rushers win more against every blocker tier: %s\n", monotonic ? "OK" : "OFF");
    return 0;
}
