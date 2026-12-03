// Tuning runner (M4): plays N pass-rush reps for every blocker x rusher rating matchup and
// reports how often each side wins, how fast pressure comes, and how reps end.
//
//   tune [--reps N] [--csv path] [--style power|finesse|balanced]
//
// Prints a summary table plus the HANDOFF section 9 checks, and writes one CSV row per matchup.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "footballsim/drill.h"
#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "footballsim/playbook.h"
#include "footballsim/tackledrill.h"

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

bool g_classic_qb = false; // --classic: the old QB (fixed progression) instead of the read engine
Protection g_protection = Protection::Auto; // --protection jet|left|right: force one protection
bool g_stunt = false;   // --stunt: every four-man rush runs a Tex stunt
bool g_creeper = false; // --creeper: every Cover 3 / 3 Match call is a Mike creeper
Front g_front = Front::Even; // --front even|over|under|wide|goal|odd
bool g_twist = false;
int g_hustle = -1;                        // --hustle N: every defender's hustle (passing and running tuners)
MugLook g_mug = MugLook::None;            // --mug / --single-mug: every eligible call shows a double / single mug
bool g_press_bail = false;                // --pressbail: every Cover 3 presses and bails
int run_fastcheck(int games, int reps, int step_ticks, int substeps, double lead, double ahead, double hold, bool menu, std::uint64_t seed_base);
std::uint64_t g_seed_base = 0;            // --seeds N: shift every fastcheck seed (a fresh sample) // fastcheck.cpp
int run_impact(int games, bool headline_only, int full_check_games, bool fast); // impact.cpp
int run_probe(int games, const char* ids, const char* lvls, bool fast); // impact.cpp
int run_diag(int games, const char* ids, const char* lvls); // impact.cpp
bool g_diag = false;
int run_targets(int games); // impact.cpp
int run_qbstats(int games, int te_level, const char* id); // impact.cpp
int run_pacheck(int reps);                                // impact.cpp (#98)
int g_pacheck = 0;
int run_booth(int games, int argc, char** argv); // booth.cpp (#110: the commentary booth)
int run_te_split(int games); // impact.cpp
int run_qbrealism(int games); // impact.cpp
int run_ratingeffect(int games, bool fast, bool unit); // impact.cpp (#89)
int g_ratingeffect = 0; bool g_effect_unit = false;
int run_paired(int games, int cap); // paired.cpp (#116)
extern std::string g_paired_only;
extern int g_paired_min;
extern bool g_paired_overall;
void g_paired_set_real(); // paired.cpp: --realistic

int g_paired = 0, g_paired_cap = 200000;
int run_stability(int seasons); // stability.cpp
extern bool g_stab_no_momentum, g_stab_no_injuries, g_stab_shuffle;
int g_stability = 0;
std::string g_effect_only; // --effectonly TEXT (impact.cpp)
int run_soak(int qbs, int games_each); // impact.cpp
int run_coachsoak(int games);        // coachsoak.cpp
int run_notebook(int games);         // notebook.cpp (#97)
int run_conceptvalue(int games);     // conceptvalue.cpp (#97 tuning)
int g_conceptvalue = 0;
int g_notebook = 0;
int g_coachsoak = 0;
int g_soak = 0, g_soak_games = 10;
int run_line_drill(int reps); // impact.cpp
int run_pocketlab(int reps); // pocketlab.cpp
int run_kicks(int games); // impact.cpp
int g_kicks = 0;
bool g_line_drill = false;
int g_targets = 0;
int g_qbstats = 0, g_te_level = 0, g_qbrealism = 0;
bool g_uc = false; // --uc: the trace's pass from under centre
double g_pabite = 1; // --pabite X: the play-action bite x X (PassSetup::pa_bite; #98)
int g_zone = -1;     // --zone N: every defender's zone coverage at N in the passing tuner (#112)
const char* g_probe = nullptr; const char* g_levels = "60,99";
int g_impact = -1, g_impact_full = 0; bool g_headline = false, g_impact_fast = true; // --impact N [--headline] [--fullcheck M] [--engine full] (proposal #34, draft)
int g_fastcheck = -1;                      // --fastcheck N: N games a mode, full vs fast (section 29)
double g_fast_arm = FastMode{}.engage_arm; // --arm X: fast mode's engagement arm (m)
double g_fast_ahead = FastMode{}.read_ahead; // --ahead X: fast mode's read-ahead
double g_fast_hold = FastMode{}.hold_scale;  // --hold X: fast mode's hold scale
double g_fast_scr = FastMode{}.scramble_scale; // --scr X: fast mode's scramble scale
double g_good_call = -1;                  // --goodcall X: Rules::good_call (a good call's chance at 100 play calling)
bool g_no_value = false;                   // --no-value: good calls by section 28's man / zone beaters, not the concept value table
bool g_no_notebook = false;                // --no-notebook: #97's in-game reads off (the play-callers as before)
int g_fast = 0, g_fast_sub = 1;            // --fast N [--substeps S]: fast mode, a step of N ticks (section 29)
int g_staff = -1;                         // --staff N: the home team's whole staff rated N (0..100), the away team's average (section 28)
bool g_exchange = false;                  // --exchange: every eligible pass call plays the zone exchange (a rusher drops)
double g_disguise = -1;                   // --disguise X: the disguise rate (default 0.3)        // --twist: the --stunt games are tackle twists
bool g_no_menu = false; // --no-menu: games call only Jet and the half slide
bool g_menu = false;    // --protection menu: the offense's AI calls from the whole protection menu
int g_personnel = 10;   // --personnel N: the passing tuner's offensive personnel (10, 11, 12, 21, 13, 22)
int g_scan = -1, g_chip = -1; // --scan / --chip: force the tag on every dropback

// --passing: 7-on-7 pass plays, every concept against every coverage.
int run_passing(int reps, bool eleven)
{
    struct Row {
        int plays = 0, att = 0, comp = 0, ints = 0, sacks = 0, drops = 0, hard = 0, pbu = 0, cmiss = 0, away = 0, ground = 0, td = 0, pressured = 0, holds = 0;
        int rushers = 0, unblocked = 0, picks = 0, big = 0;
        int reason[6] = {}, step[6] = {}, source[4] = {}, branch[4] = {};
        int fooled = 0, fooled_att = 0, honest_att = 0, deep = 0;
        int stunts = 0, passoff[4] = {}, hot_exp = 0, hot_thrown = 0, sight = 0, creepers = 0;
        int scrambles = 0, escapes = 0, slips = 0, grounding = 0, throwaways = 0;
        int five_man = 0, chips = 0, chipped = 0, scans = 0;
        double yards = 0, air = 0, ttt = 0, sep = 0, fooled_ttt = 0, honest_ttt = 0, fooled_yds = 0, honest_yds = 0;
        std::vector<double> pressure_times;
    };
    auto add = [](Row& row, const PassReport& r) {
        ++row.plays;
        if (r.pressured) { ++row.pressured; row.pressure_times.push_back(r.pressure_time); }
        if (r.holding) ++row.holds;
        row.rushers += r.rushers;
        if (r.unblocked) ++row.unblocked;
        row.picks += r.picks;
        if (r.yards >= 20) ++row.big;
        ++row.source[static_cast<int>(r.pressure_source)];
        if (r.outcome != PassOutcome::Sack) {
            ++row.reason[static_cast<int>(r.throw_reason)];
            if (r.throw_reason == ThrowReason::Read) ++row.step[std::min(5, std::max(0, r.read_step))];
            if (r.throw_reason == ThrowReason::Read) ++row.branch[std::clamp(r.read_branch, 0, 3)];
        }
        if (r.fooled) ++row.fooled;
        if (r.stunt) ++row.stunts;
        ++row.passoff[std::clamp(r.passoff, 0, 3)];
        if (r.hot_expected) ++row.hot_exp;
        if (r.hot_thrown) ++row.hot_thrown;
        if (r.sight_converted) ++row.sight;
        if (r.creeper) ++row.creepers;
        if (r.scramble) ++row.scrambles;
        if (r.escaped) ++row.escapes;
        if (r.sack_avoided) ++row.slips;
        if (r.grounding) ++row.grounding;
        if (r.thrown_away) ++row.throwaways;
        if (r.blockers <= 5) ++row.five_man;
        if (r.chip) ++row.chips;
        if (r.chipped) ++row.chipped;
        if (r.scan) ++row.scans;
        if (r.outcome == PassOutcome::Sack) { ++row.sacks; return; }
        ++row.att;
        row.ttt += r.time_to_throw;
        if (r.disguised && r.fooled) { ++row.fooled_att; row.fooled_ttt += r.time_to_throw; row.fooled_yds += r.yards; }
        else if (r.disguised) { ++row.honest_att; row.honest_ttt += r.time_to_throw; row.honest_yds += r.yards; }
        row.sep += r.separation;
        if (r.outcome == PassOutcome::Complete) { ++row.comp; row.yards += r.yards; row.air += r.air_yards; }
        if (r.outcome == PassOutcome::Interception) ++row.ints;
        if (r.touchdown) ++row.td;
        if (r.dropped) ++row.drops;
        else if (r.difficult) ++row.hard;
        else if (r.broken_up && r.ball_play == 3) ++row.cmiss; // contested, not caught: nobody touched it
        else if (r.broken_up) ++row.pbu;                       // a defender got a hand on it
        else if (r.thrown_away) ++row.away;
        else if (r.outcome == PassOutcome::Incomplete) ++row.ground;
    };
    auto print = [](const char* name, const Row& r) {
        const double a = r.att ? r.att : 1;
        std::printf("%-18s %5.1f%% %5.1f %5.1f%% %5.1f%%  %5.2f  %5.2f  air/catch %5.1f  YAC %5.1f | drop %4.1f%% hard %4.1f%% pbu %4.1f%% contested %4.1f%% away %4.1f%% missed %4.1f%%\n", name,
                    100 * r.comp / a, r.yards / a, 100 * r.ints / a, r.plays ? 100.0 * r.sacks / r.plays : 0, r.ttt / a, r.sep / a,
                    r.comp ? r.air / r.comp : 0, r.comp ? (r.yards - r.air) / r.comp : 0,
                    100 * r.drops / a, 100 * r.hard / a, 100 * r.pbu / a, 100 * r.cmiss / a, 100 * r.away / a, 100 * r.ground / a);
    };
    const auto& book = playbook();
    Row total, by_cov[kCoverageCount], by_prot[kProtectionCount];
    std::vector<Row> by_play(book.size());
    std::vector<Row> cell(book.size() * kCoverageCount);
    for (int c = 0; c < int(book.size()); ++c) {
        for (int cov = 0; cov < kCoverageCount; ++cov) {
            for (int i = 0; i < reps; ++i) {
                PassSetup s;
                if (g_fast > 0) { s.step_ticks = g_fast; s.substeps = g_fast_sub; s.engage_arm = g_fast_arm; s.read_ahead = g_fast_ahead; s.hold_scale = g_fast_hold; s.scramble_scale = g_fast_scr; }
                s.play = c;
                s.coverage = static_cast<Coverage>(cov);
                s.full_line = eleven;
                s.classic_qb = g_classic_qb;
                s.protection = g_protection;
                s.protection_menu = g_menu;
                s.front = g_front;
                s.personnel = g_personnel;
                s.under_center = g_uc; // --uc: every pass from under centre (#98)
                s.pa_bite = Scalar(g_pabite);
                if (g_zone >= 0)
                    for (SkillRatings& d : s.defenders) d.zone_coverage = g_zone;
                if (g_hustle >= 0) {
                    for (SkillRatings& d : s.defenders) d.hustle = g_hustle;
                    for (LinemanRatings& d : s.rush) d.hustle = g_hustle;
                }
                s.te_side = (i & 1) ? 1 : -1;
                s.scan = g_scan;
                s.chip = g_chip;
                s.stunt = g_stunt && !(s.coverage == Coverage::Cover0 || s.coverage == Coverage::FireZone);
                s.creeper = g_creeper && (s.coverage == Coverage::Cover3 || s.coverage == Coverage::Cover3Match);
                if (g_twist && s.stunt) s.stunt_kind = StuntKind::Twist;
                s.mug = g_mug;
                s.press_bail = g_press_bail;
                if (g_exchange) s.exotic = Exotic::ZoneExchange;
                if (g_disguise >= 0) s.disguise = Scalar(g_disguise);
                s.seed = 50000ULL + std::uint64_t(c) * 7919ULL + std::uint64_t(cov) * 104729ULL + std::uint64_t(i);
                const PassReport r = PassPlay(s).run();
                add(total, r);
                add(by_cov[cov], r);
                add(by_prot[static_cast<int>(r.protection)], r);
                add(by_play[std::size_t(c)], r);
                add(cell[std::size_t(c * kCoverageCount + cov)], r);
            }
        }
    }
    std::printf("%s passing, %d reps per play x coverage (all ratings 75-80)%s\n\n", eleven ? "11-on-11" : "7-on-7", reps,
                g_classic_qb ? ", CLASSIC QB" : ", read engine");
    std::printf("%-18s %6s %5s %6s %6s  %5s  %5s\n", "", "comp", "ypa", "int", "sack", "ttt", "sep");
    print("ALL", total);
    std::printf("\n");
    for (int cov = 0; cov < kCoverageCount; ++cov) print(to_string(static_cast<Coverage>(cov)), by_cov[cov]);
    std::printf("\n");
    for (std::size_t c = 0; c < book.size(); ++c) print(book[c].name, by_play[c]);
    // Read-engine health (12 10.2): share of throws on the first step, from the checkdown, and on
    // a key's trigger vs a step's default.
    std::printf("\nRead health        1st step  checkdown  trigger  default  single  | hot  pressure  clock\n");
    for (std::size_t c = 0; c < book.size(); ++c) {
        const Row& r = by_play[c];
        const double th = r.att ? r.att : 1;
        const int reads = std::max(1, r.reason[1]);
        std::printf("%-18s %7.0f%% %9.0f%% %7.0f%% %7.0f%% %6.0f%%  | %3.0f%% %8.0f%% %5.0f%%\n", book[c].name, 100.0 * r.step[0] / th,
                    100.0 * r.reason[5] / th, 100.0 * r.branch[1] / reads, 100.0 * r.branch[2] / reads, 100.0 * r.branch[3] / reads,
                    100.0 * r.reason[2] / th, 100.0 * r.reason[3] / th, 100.0 * r.reason[4] / th);
    }
    std::printf("Disguise: fooled on %.1f%% of snaps. Disguised snaps, fooled vs saw through it: time to throw %.2f vs %.2f s, yards per attempt %.1f vs %.1f\n",
                100.0 * total.fooled / std::max(1, total.plays), total.fooled_att ? total.fooled_ttt / total.fooled_att : 0,
                total.honest_att ? total.honest_ttt / total.honest_att : 0, total.fooled_att ? total.fooled_yds / total.fooled_att : 0,
                total.honest_att ? total.honest_yds / total.honest_att : 0);
    // Concept x coverage: yards per attempt (sacks count as attempts here, at their yardage).
    std::printf("\nYards per dropback, concept x coverage (completion %%)\n%-16s", "");
    for (int cov = 0; cov < kCoverageCount; ++cov) std::printf(" %13.13s", to_string(static_cast<Coverage>(cov)));
    std::printf("\n");
    for (std::size_t c = 0; c < book.size(); ++c) {
        std::printf("%-16s", book[c].name);
        for (int cov = 0; cov < kCoverageCount; ++cov) {
            const Row& r = cell[c * kCoverageCount + std::size_t(cov)];
            std::printf("   %5.1f (%3.0f)", r.plays ? r.yards / r.plays : 0, r.att ? 100.0 * r.comp / r.att : 0);
        }
        std::printf("\n");
    }
    const double a = total.att ? total.att : 1;
    if (eleven) {
        std::vector<double> t = total.pressure_times;
        std::sort(t.begin(), t.end());
        const double med = t.empty() ? -1 : t[t.size() / 2];
        const double pr = double(total.pressured) / total.plays, sk = double(total.sacks) / total.plays;
        std::printf("\nPass rush: pressure %.1f%% of dropbacks %s (30-35%%), sacks %.1f%% %s (6-7%%), median time to pressure %.2f s %s (about 2.5), holding %.1f%%\n",
                    100 * pr, (pr > 0.27 && pr < 0.38) ? "OK" : "OFF", 100 * sk, (sk > 0.05 && sk < 0.08) ? "OK" : "OFF", med,
                    (med > 2.1 && med < 2.9) ? "OK" : "OFF", 100.0 * total.holds / total.plays);
        // Logging (Phase 0): why the QB threw, which read, where pressure came from.
        const double thrown = total.att ? total.att : 1;
        std::printf("Why he threw: read %.0f%%, checkdown %.0f%%, hot %.0f%%, pressure %.0f%%, clock %.0f%%   read step (of reads): 1st %.0f%%, 2nd %.0f%%, 3rd %.0f%%, 4th+ %.0f%%\n",
                    100 * total.reason[1] / thrown, 100 * total.reason[5] / thrown, 100 * total.reason[2] / thrown, 100 * total.reason[3] / thrown, 100 * total.reason[4] / thrown,
                    100.0 * total.step[0] / std::max(1, total.reason[1]), 100.0 * total.step[1] / std::max(1, total.reason[1]),
                    100.0 * total.step[2] / std::max(1, total.reason[1]),
                    100.0 * (total.step[3] + total.step[4] + total.step[5]) / std::max(1, total.reason[1]));
        if (total.stunts) {
            const int po = std::max(1, total.passoff[1] + total.passoff[2] + total.passoff[3]);
            std::printf("Stunts: %d (%.0f%% of snaps); pass-off clean %.0f%%, late %.0f%%, free %.0f%%\n", total.stunts, 100.0 * total.stunts / total.plays,
                        100.0 * total.passoff[1] / po, 100.0 * total.passoff[2] / po, 100.0 * total.passoff[3] / po);
        }
        if (total.creepers) std::printf("Creepers: %d snaps\n", total.creepers);
        std::printf("Hot count: QB expected a hot on %.1f%% of snaps, threw it on %.1f%%; a receiver ran his sight route on %.1f%%\n",
                    100.0 * total.hot_exp / total.plays, 100.0 * total.hot_thrown / total.plays, 100.0 * total.sight / total.plays);
        std::printf("Pocket: scrambles %.1f%% of dropbacks (4.5-6), throwaways %.1f%% (3-5), escapes %.1f%%, sacks slipped %.1f%%, grounding %.1f%%; sacks per pressure %.0f%% (19-21)\n",
                    100.0 * total.scrambles / total.plays, 100.0 * total.throwaways / total.plays, 100.0 * total.escapes / total.plays,
                    100.0 * total.slips / total.plays, 100.0 * total.grounding / total.plays,
                    100.0 * total.sacks / std::max(1, total.pressured));
        std::printf("By protection (pressure, sacks, unblocked, yards a dropback):\n");
        for (int k = 1; k < kProtectionCount; ++k) {
            const Row& r = by_prot[k];
            if (!r.plays) continue;
            std::printf("  %-17s %5d snaps: pressure %4.1f%%, sacks %4.1f%%, unblocked %4.1f%%, %5.2f yd\n", to_string(static_cast<Protection>(k)), r.plays,
                        100.0 * r.pressured / r.plays, 100.0 * r.sacks / r.plays, 100.0 * r.unblocked / r.plays, r.yards / r.plays);
        }
        std::printf("Five-man protection (nobody but the line blocked) %.1f%% of dropbacks (70+); scan tag %.1f%%, chip tag %.1f%% (landed %.0f%% of them)\n",
                    100.0 * total.five_man / total.plays, 100.0 * total.scans / total.plays, 100.0 * total.chips / total.plays,
                    100.0 * total.chipped / std::max(1, total.chips));
        const int pressured = std::max(1, total.pressured);
        std::printf("Pressure came from: a lineman beating his block %.0f%%, an unblocked blitzer %.0f%%, a blitzer beating his pickup %.0f%%\n",
                    100.0 * total.source[1] / pressured, 100.0 * total.source[2] / pressured, 100.0 * total.source[3] / pressured);
    }
    // The NFL coverage mix (2024 charting, reports/NFL defensive coverage review.md: Cover 3 ~30%,
    // Cover 1 ~22%, Quarters ~14%, Cover 2 ~15%, Cover 6 ~8%, Cover 0 ~4%) mapped onto our calls.
    // Targets are judged on this blend, not on every call equally.
    const double mix[kCoverageCount] = {0.21, 0.08, 0.18, 0.08, 0.04, 0.15, 0.08, 0.03, 0.04, 0.11};
    if (eleven) {
        std::printf("\nPressure packages and man traffic, per call\n%-18s %8s %8s %10s %8s %10s\n", "", "rushers", "sack", "unblocked", "picks", "20+ plays");
        for (int cov = 0; cov < kCoverageCount; ++cov) {
            const Row& r = by_cov[cov];
            const double n = r.plays ? r.plays : 1;
            std::printf("%-18s %8.2f %7.1f%% %9.1f%% %8.2f %9.1f%%\n", to_string(static_cast<Coverage>(cov)), r.rushers / n, 100 * r.sacks / n,
                        100 * r.unblocked / n, r.picks / n, 100 * r.big / n);
        }
    }
    double m_comp = 0, m_ypa = 0, m_int = 0, m_sack = 0;
    for (int cov = 0; cov < kCoverageCount; ++cov) {
        const Row& r = by_cov[cov];
        const double at = r.att ? r.att : 1;
        m_comp += mix[cov] * r.comp / at;
        m_ypa += mix[cov] * r.yards / at;
        m_int += mix[cov] * r.ints / at;
        m_sack += mix[cov] * (r.plays ? double(r.sacks) / r.plays : 0);
    }
    std::printf("\nNFL coverage mix: completion %.1f%%, yards/attempt %.1f, interceptions %.1f%%, sacks %.1f%% (all-calls average: %.1f%%, %.1f)\n",
                100 * m_comp, m_ypa, 100 * m_int, 100 * m_sack, 100 * total.comp / a, total.yards / a);
    std::printf("Targets (NFL-like, on the coverage mix): completion 60-70%% %s, yards/attempt 6.5-8.5 %s, interceptions 1.5-3.5%% %s\n",
                (m_comp > 0.6 && m_comp < 0.7) ? "OK" : "OFF", (m_ypa > 6.5 && m_ypa < 8.5) ? "OK" : "OFF",
                (m_int > 0.015 && m_int < 0.035) ? "OK" : "OFF");
    return 0;
}

// --tackling: open-field contact, every layout with one to three tacklers.
int run_tackling(int reps)
{
    struct Row {
        int reps = 0, attempts = 0, misses = 0, broken = 0, wraps = 0, arms = 0, hits = 0, fumbles = 0, tds = 0, downs = 0;
        double yards = 0, yac = 0;
        int contacts = 0;
    };
    auto add = [](Row& r, const TackleReport& t) {
        ++r.reps;
        r.attempts += t.contact.attempts;
        r.misses += t.contact.misses;
        r.broken += t.contact.broken;
        r.wraps += t.contact.wraps;
        r.arms += t.contact.arm_tackles;
        r.hits += t.contact.big_hits;
        r.fumbles += t.contact.fumbled ? 1 : 0;
        r.tds += t.outcome == TackleOutcome::Touchdown ? 1 : 0;
        r.downs += t.outcome == TackleOutcome::Down ? 1 : 0;
        r.yards += t.yards;
        if (t.contact.first_contact_x > -1e8) {
            ++r.contacts;
            r.yac += t.yards_after_contact;
        }
    };
    auto print = [](const char* name, const Row& r) {
        const double a = r.attempts ? r.attempts : 1;
        std::printf("%-22s miss %5.1f%%  broken %5.1f%%  wrap %5.1f%%  arm %5.1f%%  hit %5.1f%% | YAC %4.2f  yds %5.1f  TD %4.1f%%  fumble %4.1f%%\n",
                    name, 100 * r.misses / a, 100 * r.broken / a, 100 * r.wraps / a, 100 * r.arms / a, 100 * r.hits / a,
                    r.contacts ? r.yac / r.contacts : 0, r.reps ? r.yards / r.reps : 0, r.reps ? 100.0 * r.tds / r.reps : 0,
                    r.reps ? 100.0 * r.fumbles / r.reps : 0);
    };

    std::printf("Open-field tackling, %d reps per layout x tackler count (all ratings 75)\n", reps);
    std::printf("Rates are per tackle attempt; YAC = yards after first contact.\n\n");
    Row all;
    for (int layout = 0; layout < 3; ++layout) {
        for (int n = 1; n <= 3; ++n) {
            Row row;
            for (int i = 0; i < reps; ++i) {
                TackleDrillSetup s;
                s.layout = static_cast<TackleLayout>(layout);
                s.tacklers.assign(std::size_t(n), TacklerRatings{});
                s.seed = 90000ULL + std::uint64_t(layout) * 1000003ULL + std::uint64_t(n) * 7919ULL + std::uint64_t(i);
                const TackleReport r = TackleDrill(s).run();
                add(row, r);
                add(all, r);
            }
            char name[64];
            std::snprintf(name, sizeof name, "%s, %d tackler%s", to_string(static_cast<TackleLayout>(layout)), n, n > 1 ? "s" : "");
            print(name, row);
        }
    }
    std::printf("\n");
    print("ALL", all);

    // Who wins: carrier styles against tackler quality.
    std::printf("\nCarrier types vs one head-on tackler (rating 60 / 75 / 90):\n");
    struct Kind {
        const char* name;
        CarrierRatings r;
        double weight;
    };
    const Kind kinds[] = {{"average back", {75, 75, 75}, 95}, {"elusive 99", {99, 75, 75}, 95}, {"elusive scatback", {95, 55, 70}, 85}, {"power back", {55, 95, 85}, 108}};
    for (const Kind& k : kinds) {
        std::printf("  %-18s", k.name);
        for (int tq : {60, 75, 90}) {
            Row row;
            for (int i = 0; i < reps; ++i) {
                TackleDrillSetup s;
                s.carrier = k.r;
                s.carrier_weight = k.weight;
                s.tacklers.assign(1, TacklerRatings{tq, tq, tq});
                s.seed = 123457ULL + std::uint64_t(tq) * 7919ULL + std::uint64_t(i);
                add(row, TackleDrill(s).run());
            }
            const double a = row.attempts ? row.attempts : 1;
            std::printf("   vs %d: miss+broken %5.1f%% YAC %4.2f", tq, 100 * (row.misses + row.broken) / a, row.contacts ? row.yac / row.contacts : 0);
        }
        std::printf("\n");
    }

    const double a = all.attempts ? all.attempts : 1;
    const double mb = (all.misses + all.broken) / a;
    const double yac = all.contacts ? all.yac / all.contacts : 0;
    const double fum = all.reps ? double(all.fumbles) / all.reps : 0;
    std::printf("\nTargets: missed+broken tackles 10-20%% of attempts: %.1f%% %s | yards after contact 1.5-3.5: %.2f %s | fumbles 0.5-2%% per touch: %.1f%% %s\n",
                100 * mb, (mb > 0.1 && mb < 0.2) ? "OK" : "OFF", yac, (yac > 1.5 && yac < 3.5) ? "OK" : "OFF", 100 * fum,
                (fum > 0.005 && fum < 0.02) ? "OK" : "OFF");
    return 0;
}

// --calibrate: a "random QB" throws to a random ready receiver at a random moment, thousands of
// times, in 7-on-7 and 11-on-11. Each throw is binned by the window the QB saw and the throw
// distance; the value is what it actually produced (yards if caught, 0 if not, -25 for a pick).
// Writes the tables the AI QB decides from: sim/src/throw_value_table.inc.
namespace calib {
constexpr int kWin = 13;   // window bins: -4 .. +8 m, 1 m wide (clamped)
constexpr int kDist = 5;   // distance bins: 0-8, 8-16, 16-24, 24-32, 32+ m
int win_bin(double w) { int b = int(std::floor(w + 4)); return b < 0 ? 0 : (b >= kWin ? kWin - 1 : b); }
int dist_bin(double d) { int b = int(d / 8); return b >= kDist ? kDist - 1 : b; }
}

int run_calibrate(int plays, const char* out_path)
{
    using namespace calib;
    double value[2][kDist][kWin] = {};
    int count[2][kDist][kWin] = {};
    int caught[2][kDist][kWin] = {};
    for (int mode = 0; mode < 2; ++mode) {
        Pcg32 script(4242 + std::uint64_t(mode));
        for (int k = 0; k < plays; ++k) {
            PassSetup s;
            if (g_fast > 0) { s.step_ticks = g_fast; s.substeps = g_fast_sub; s.engage_arm = g_fast_arm; s.read_ahead = g_fast_ahead; s.hold_scale = g_fast_hold; s.scramble_scale = g_fast_scr; }
            s.play = k % int(playbook().size());
            s.coverage = static_cast<Coverage>((k / 6) % kCoverageCount);
            s.full_line = mode == 1;
            s.seed = 700000ULL + std::uint64_t(k) * 31ULL + std::uint64_t(mode);
            PassPlay p(s);
            const double start = mode == 1 ? 1.5 : 0.9;
            const double when = start + script.next_unit() * 2.2;
            int target = -1;
            double win = 0, dist = 0;
            while (!p.over()) {
                std::uint16_t buttons = 0;
                if (target < 0 && p.world().time() >= when && p.phase() == PlayPhase::Dropback && !p.throwing()) {
                    int ready[5], n = 0;
                    for (int i = 0; i < 5; ++i) if (p.ready(i)) ready[n++] = i;
                    if (n > 0) {
                        target = ready[script.next_below(std::uint32_t(n))];
                        win = p.window(target);
                        dist = p.throw_distance(target);
                        buttons = kReceiverButtons[target];
                    }
                }
                const Input in = Input::from_stick({}, buttons);
                p.step(&in);
            }
            const PassReport& r = p.report();
            if (target < 0 || r.outcome == PassOutcome::Sack || r.target != target) continue;
            double v = 0;
            if (r.outcome == PassOutcome::Complete) v = r.yards;
            if (r.outcome == PassOutcome::Interception) v = -25;
            const int db = dist_bin(dist), wb = win_bin(win);
            value[mode][db][wb] += v;
            ++count[mode][db][wb];
            caught[mode][db][wb] += r.outcome == PassOutcome::Complete ? 1 : 0;
        }
    }

    const char* names[2] = {"7-on-7", "11-on-11"};
    for (int mode = 0; mode < 2; ++mode) {
        std::printf("\n%s: expected yards per throw (completion %%) by window (columns, m) and distance (rows, m)\n        ", names[mode]);
        for (int w = 0; w < kWin; ++w) std::printf("%9d", w - 4);
        std::printf("\n");
        for (int d = 0; d < kDist; ++d) {
            std::printf("%3d-%-3d ", d * 8, d == kDist - 1 ? 99 : d * 8 + 8);
            for (int w = 0; w < kWin; ++w) {
                if (count[mode][d][w] < 20) std::printf("%9s", "-");
                else std::printf(" %4.1f(%2.0f)", value[mode][d][w] / count[mode][d][w], 100.0 * caught[mode][d][w] / count[mode][d][w]);
            }
            std::printf("\n");
        }
    }

    // The table the AI reads. Thin cells borrow from their neighbours (shrunk toward 0 = "no idea,
    // don't throw it").
    if (std::FILE* f = std::fopen(out_path, "w")) {
        std::fprintf(f, "// Generated by `tune --calibrate` - expected yards per throw, measured from random throws.\n");
        std::fprintf(f, "// [mode: 0 = 7-on-7, 1 = 11-on-11][distance bin: 8 m each, last = 32+][window bin: -4..+8 m]\n");
        std::fprintf(f, "// Re-run the calibration whenever coverage, catching, tackling or throwing changes.\n");
        std::fprintf(f, "inline constexpr int kThrowTableDist = %d;\ninline constexpr int kThrowTableWin = %d;\n", kDist, kWin);
        std::fprintf(f, "inline constexpr double kThrowValue[2][%d][%d] = {\n", kDist, kWin);
        for (int mode = 0; mode < 2; ++mode) {
            std::fprintf(f, "    {\n");
            for (int d = 0; d < kDist; ++d) {
                std::fprintf(f, "        {");
                for (int w = 0; w < kWin; ++w) {
                    double sum = value[mode][d][w], n = count[mode][d][w];
                    for (int dw = -1; dw <= 1; dw += 2) {
                        const int ww = w + dw;
                        if (ww >= 0 && ww < kWin) { sum += 0.5 * value[mode][d][ww]; n += 0.5 * count[mode][d][ww]; }
                    }
                    const double v = n > 0 ? sum / (n + 10) : 0; // +10: shrink thin cells toward 0
                    std::fprintf(f, "%s%.2f", w ? ", " : "", v);
                }
                std::fprintf(f, "},\n");
            }
            std::fprintf(f, "    },\n");
        }
        std::fprintf(f, "};\n");
        std::fclose(f);
        std::printf("\nWrote %s\n", out_path);
    }
    return 0;
}

// --separation: how open each route gets against each coverage, with the QB holding the ball
// (7-on-7, no throw). Mean separation (yards) of A, B, X, Y and the back at 1.8 s and 2.6 s.
int run_separation(int reps)
{
    std::printf("Separation by route, QB holding the ball (7-on-7, %d reps): yards to the nearest defender at 1.8 s / 2.6 s\n", reps);
    for (int play = 0; play < int(playbook().size()); ++play) {
        const PassConcept& c = playbook()[std::size_t(play)];
        std::printf("\n%-16s", c.name);
        for (int i = 0; i < 5; ++i) std::printf("  %-12s", to_string(c.routes[i]));
        std::printf("\n");
        for (int cov = 0; cov < kCoverageCount; ++cov) {
            double early[5] = {}, late[5] = {};
            for (int k = 0; k < reps; ++k) {
                PassSetup s;
                if (g_fast > 0) { s.step_ticks = g_fast; s.substeps = g_fast_sub; s.engage_arm = g_fast_arm; s.read_ahead = g_fast_ahead; s.hold_scale = g_fast_hold; s.scramble_scale = g_fast_scr; }
                s.play = play;
                s.coverage = static_cast<Coverage>(cov);
                s.seed = 9100ULL + std::uint64_t(k) * 17ULL;
                PassPlay p(s);
                const Input hold{};
                while (!p.over() && p.world().time() < 2.6) {
                    p.step(&hold);
                    if (p.world().tick() == 108) for (int i = 0; i < 5; ++i) early[i] += p.separation(i) / kMetresPerYard;
                }
                for (int i = 0; i < 5; ++i) late[i] += p.separation(i) / kMetresPerYard;
            }
            std::printf("  %-14s", to_string(static_cast<Coverage>(cov)));
            for (int i = 0; i < 5; ++i) std::printf("  %4.1f / %4.1f ", early[i] / reps, late[i] / reps);
            std::printf("\n");
        }
    }
    return 0;
}

// --trace PLAY COV SEED [ai] [eleven]: positions (yards), jobs and locks every 0.3 s. By default
// the QB holds the ball; with "ai" the QB AI plays it out and the result is printed.
int run_trace(int play, int cov, std::uint64_t seed, bool ai, bool eleven, bool run)
{
    PassSetup s;
    if (g_fast > 0) { s.step_ticks = g_fast; s.substeps = g_fast_sub; s.engage_arm = g_fast_arm; s.read_ahead = g_fast_ahead; s.hold_scale = g_fast_hold; s.scramble_scale = g_fast_scr; }
    s.play = play;
    s.coverage = static_cast<Coverage>(cov);
    s.seed = seed;
    s.full_line = eleven || run;
    s.protection = g_protection; // --protection / --personnel apply to the trace too
    s.under_center = g_uc;
    s.pa_bite = Scalar(g_pabite);
    s.personnel = g_personnel;
    if (g_exchange) s.exotic = Exotic::ZoneExchange;
    if (run) { s.run = play; ai = true; }
    PassPlay p(s);
    std::printf("%s vs %s, seed %llu\n", p.pass_concept().name, to_string(s.coverage), static_cast<unsigned long long>(seed));
    const Input hold{};
    while (!p.over() && (ai || p.world().time() < 3.01)) {
        p.step(ai ? nullptr : &hold);
        if (p.phase() == PlayPhase::BallInAir && p.report().target >= 0 && p.world().tick() % 6 == 0) {
            const Body& tb = p.world().body(p.receiver(p.report().target));
            std::printf("    ball (%.1f,%.1f,%.1f) -> lands (%.1f,%.1f)  target at (%.1f,%.1f) vel (%.1f,%.1f)\n", p.ball().pos.x / kMetresPerYard,
                        p.ball().pos.y / kMetresPerYard, p.ball().pos.z, p.ball_target().x / kMetresPerYard, p.ball_target().y / kMetresPerYard,
                        tb.pos.x / kMetresPerYard, tb.pos.y / kMetresPerYard, tb.vel.x, tb.vel.y);
        }
        if (p.world().tick() % 18 != 0) continue;
        std::printf("t=%.1f %s\n  receivers:", p.world().time(), p.phase() == PlayPhase::Dropback ? "" : p.phase() == PlayPhase::BallInAir ? "(ball in air)" : "(after catch)");
        for (int i = 0; i < 5; ++i) {
            const Body& b = p.world().body(p.receiver(i));
            std::printf(" %d(%5.1f,%6.1f sep %4.1f)", i, b.pos.x / kMetresPerYard, b.pos.y / kMetresPerYard, p.separation(i) / kMetresPerYard);
        }
        std::printf("\n");
        if (s.full_line) {
            const Body& q = p.world().body(p.qb());
            const Body& rb = p.world().body(p.receiver(4));
            std::printf("  RB vel (%.1f,%.1f) move %s\n", rb.vel.x, rb.vel.y, p.contact() ? to_string(p.contact()->move()) : "-");
            std::printf("  QB (%5.1f,%5.1f)  OL", q.pos.x / kMetresPerYard, q.pos.y / kMetresPerYard);
            for (int k = 0; k < 5; ++k) {
                const Body& b = p.world().body(p.lineman(k));
                std::printf(" (%4.1f,%5.1f)", b.pos.x / kMetresPerYard, b.pos.y / kMetresPerYard);
            }
            std::printf("  DL");
            for (int k = 0; k < 4; ++k) {
                const Body& b = p.world().body(p.rusher(k));
                std::printf(" (%4.1f,%5.1f)%s", b.pos.x / kMetresPerYard, b.pos.y / kMetresPerYard, b.is_down() ? "v" : "");
            }
            std::printf("\n");
        }
        for (int d = 0; d < 7; ++d) {
            const Body& b = p.world().body(p.defender(d));
            const Vec2 tg = p.coverage_target(d);
            std::printf("  D%d %-16s (%5.1f,%6.1f) on %2d -> (%5.1f,%6.1f)%s\n", d, to_string(p.job(d)), b.pos.x / kMetresPerYard,
                        b.pos.y / kMetresPerYard, p.zone_match(d), tg.x / kMetresPerYard, tg.y / kMetresPerYard, b.is_down() ? " DOWN" : "");
            if (s.full_line && p.blitzing(d)) std::printf("      picked up: %s\n", p.picked_up_by(d) < 0 ? "NO" : p.picked_up_by(d) == 5 ? "back" : "line/kept-in");
        }
    }
    const PassReport& r = p.report();
    std::printf("result: %s, target %d, thrown at %.2f s, separation %.1f yd, air %.1f, yards %.1f%s\n", to_string(r.outcome), r.target,
                r.time_to_throw, r.separation / kMetresPerYard, r.air_yards / kMetresPerYard, r.yards / kMetresPerYard, r.touchdown ? " TD" : "");
    std::printf("  protection %s (personnel %d), rushers %d, unblocked %s, pressure %s, sack %s\n", to_string(r.protection), s.personnel, r.rushers,
                r.unblocked ? "yes" : "no", r.pressured ? "yes" : "no", r.outcome == PassOutcome::Sack ? "yes" : "no");
    std::printf("  tackling: attempts %d misses %d arm %d wraps %d broken %d, ended at %.2f s, carrier %s\n", r.tackling.attempts, r.tackling.misses,
                r.tackling.arm_tackles, r.tackling.wraps, r.tackling.broken, r.end_time,
                r.target >= 0 && p.world().body(p.receiver(r.target)).is_down() ? "down" : "up");
    {
        const BodyId ft = r.tackling.first_tackler;
        std::string who = "-";
        for (int d = 0; d < 7; ++d) if (p.defender(d) == ft) who = "D" + std::to_string(d);
        if (s.full_line) for (int k = 0; k < 4; ++k) if (p.rusher(k) == ft) who = "DL" + std::to_string(k);
        std::printf("  first tackler: %s\n", who.c_str());
    }
    return 0;
}

// --running: 11-on-11 designed runs, every run concept against every coverage.
int run_running(int reps)
{
    struct Row {
        int carries = 0, stuffs = 0, ten = 0, fumbles = 0, td = 0, block_tries = 0;
        int cause[7] = {};
        double yards = 0, before = 0, box = 0;
    };
    auto add = [](Row& r, const PassReport& p) {
        ++r.carries;
        r.yards += p.yards;
        r.before += p.contact_yards;
        if (p.yards <= 0) ++r.stuffs;
        if (p.yards >= 10) ++r.ten;
        if (p.fumbled && p.defense_recovered) ++r.fumbles;
        if (p.touchdown) ++r.td;
        r.block_tries += p.tackling.from_block;
        ++r.cause[static_cast<int>(p.stuff_cause)];
        r.box += p.box_count;
    };
    auto print = [](const char* name, const Row& r) {
        const double n = r.carries ? r.carries : 1;
        std::printf("%-20s ypc %5.2f  before contact %5.2f  stuffed %5.1f%%  10+ %5.1f%%  lost fumbles %4.1f%%  TD %4.1f%%  tries from a block %4.2f\n", name,
                    r.yards / n, r.before / n, 100 * r.stuffs / n, 100 * r.ten / n, 100 * r.fumbles / n, 100 * r.td / n, r.block_tries / n);
    };
    const auto& book = run_book();
    Row total;
    std::vector<Row> by_run(book.size());
    Row by_cov[kCoverageCount];
    for (int k = 0; k < int(book.size()); ++k) {
        for (int cov = 0; cov < kCoverageCount; ++cov) {
            for (int i = 0; i < reps; ++i) {
                PassSetup s;
                if (g_fast > 0) { s.step_ticks = g_fast; s.substeps = g_fast_sub; s.engage_arm = g_fast_arm; s.read_ahead = g_fast_ahead; s.hold_scale = g_fast_hold; s.scramble_scale = g_fast_scr; }
                s.run = k;
                s.coverage = static_cast<Coverage>(cov);
                s.full_line = true;
                s.seed = 880000ULL + std::uint64_t(k) * 7919ULL + std::uint64_t(cov) * 104729ULL + std::uint64_t(i);
                s.front = g_front;
                s.personnel = g_personnel;
                if (g_hustle >= 0) {
                    for (SkillRatings& d : s.defenders) d.hustle = g_hustle;
                    for (LinemanRatings& d : s.rush) d.hustle = g_hustle;
                }
                s.te_side = (i & 1) ? 1 : -1;
                const PassReport r = PassPlay(s).run();
                add(total, r);
                add(by_run[std::size_t(k)], r);
                add(by_cov[cov], r);
            }
        }
    }
    std::printf("11-on-11 designed runs, %d reps per run x coverage (all ratings 75)\n\n", reps);
    print("ALL", total);
    // The offense's call mix (RunConcept::weight: zone 60%, gap runs 40%): what the targets judge.
    double w = 0, ypc = 0, bc = 0, stuff = 0, ten = 0, gap_w = 0;
    for (std::size_t k = 0; k < book.size(); ++k) {
        const Row& r = by_run[k];
        const double c = r.carries ? r.carries : 1;
        w += book[k].weight;
        ypc += book[k].weight * r.yards / c;
        bc += book[k].weight * r.before / c;
        stuff += book[k].weight * r.stuffs / c;
        ten += book[k].weight * r.ten / c;
        if (book[k].scheme == RunScheme::Power || book[k].scheme == RunScheme::Counter || book[k].scheme == RunScheme::Trap) gap_w += book[k].weight;
    }
    w = w > 0 ? w : 1;
    ypc /= w;
    bc /= w;
    stuff /= w;
    ten /= w;
    std::printf("CALL MIX (%2.0f%% gap)  ypc %5.2f  before contact %5.2f  stuffed %5.1f%%  10+ %5.1f%%\n", 100 * gap_w / w, ypc, bc, 100 * stuff, 100 * ten);
    std::printf("\n");
    for (std::size_t k = 0; k < book.size(); ++k) print(book[k].name, by_run[k]);
    std::printf("\n");
    for (int cov = 0; cov < kCoverageCount; ++cov) print(to_string(static_cast<Coverage>(cov)), by_cov[cov]);
    const double n = total.carries ? total.carries : 1;
    std::printf("\nTargets on the call mix (NFL 2024): yards/carry 4.2-4.6 %s, before contact 1.5-2.5 %s, stuffed (<=0) 15-20%% %s, 10+ yard runs 9-13%% %s\n",
                (ypc > 4.2 && ypc < 4.6) ? "OK" : "OFF", (bc > 1.5 && bc < 2.5) ? "OK" : "OFF", (stuff > 0.15 && stuff < 0.2) ? "OK" : "OFF",
                (ten > 0.09 && ten < 0.13) ? "OK" : "OFF");
    // Logging (Phase 0): why runs were stuffed (research 11 10.3 targets, est: penetration playside
    // 35-40%, backside ~25%, unblocked ~20%, edge ~15%, LB fill / back's misread ~5%), and the box.
    const double stuffs = total.stuffs ? total.stuffs : 1;
    std::printf("\nStuff causes:");
    for (int c = 1; c < 7; ++c) std::printf("  %s %.0f%%", to_string(static_cast<StuffCause>(c)), 100 * total.cause[c] / stuffs);
    std::printf("\nBox count at the snap: %.2f defenders (x <= 7 yd, |y| <= 5.1 yd)\n", total.box / n);
    return 0;
}

// --game N [--log]: N full AI-vs-AI games with even teams; per-team averages against NFL values.
int run_games(int games, bool show_log)
{
    double pts = 0, plays = 0, rush = 0, rush_yds = 0, att = 0, comp = 0, pass_yds = 0, sacks = 0, ints = 0, fum = 0, fd = 0,
           third_a = 0, third_c = 0, punts = 0, fga = 0, fgm = 0, td = 0, top = 0, drives = 0, ot = 0, ties = 0, total_plays = 0;
    double f_faced = 0, f_go = 0, f1 = 0, f1_go = 0, f1o = 0, f1o_go = 0, two_a = 0, two_m = 0, kr = 0, kr_start = 0, punt_net = 0, onside_a = 0, onside_r = 0, st_fakes = 0, st_fakes_made = 0, st_fouls = 0, st_kicks = 0;
    double td_bd_a[4] = {}, td_bd_c[4] = {};
    double pen = 0, pen_yds = 0, pen_dec = 0, pen_fd = 0, by_foul[kFoulCount] = {};
    double e_share[kPeople] = {}, e_low[kPeople] = {}, e_end[kPeople] = {}, e_load[kPeople] = {};
    static double e_roles[kPeople][kSnapRoleCount] = {};
    int e_n = 0;
    double m_dips = 0, m_cdips = 0, m_poor = 0, m_good = 0, m_reads = 0, m_breaks = 0, m_hot = 0; // resilience and play-calling (sections 26, 28)
    // #93 in-game injuries: count, contact, by unit (QB, receivers and backs, line, rushers, defensive backs, linebackers),
    // by class, by area, returned, aggravated, the backup QB's games.
    double inj_n = 0, inj_contact = 0, inj_ret = 0, inj_agg = 0, inj_qb2 = 0;
    double pd_pbu = 0, pd_int = 0, pd_bat = 0, k_fg = 0, k_fgb = 0, k_xp = 0, k_xpb = 0, k_pu = 0, k_pub = 0; // #89 T2-16
    double inj_unit[6] = {}, inj_class[4] = {}, inj_area[kBodyAreaCount] = {};
    // #90 momentum: home wins and margin, snaps by level, big hits, momentum timeouts.
    double mo_home_w = 0, mo_margin = 0, mo_lvl[11] = {}, mo_hits = 0, mo_to = 0, mo_games = 0;
    std::vector<int> mo_abs; // |meter| before each snap
    double g_pk[kDefPackageCount] = {}, g_pk_long[kDefPackageCount] = {}, g_flex = 0; // packages (section 30)
    double staff_w = 0, staff_margin = 0;
    for (int g = 0; g < games; ++g) {
        GameSetup s;
        s.teams[0].name = "Home";
        s.teams[1].name = "Away";
        s.seed = 31000ULL + std::uint64_t(g) * 977ULL;
        s.rules.protection_menu = !g_no_menu;
        s.rules.notebook.on = !g_no_notebook;
        s.rules.good_call_value = !g_no_value;
        if (g_good_call >= 0) s.rules.good_call = Scalar(g_good_call);
        if (g_fast > 0) {
            s.fast.on = true;
            s.fast.step_ticks = g_fast;
            s.fast.substeps = g_fast_sub;
        }
        if (g_staff >= 0) {
            Team& h = s.teams[0];
            h.hc.play_calling = h.oc.play_calling = h.dc.play_calling = g_staff;
            h.hc.game_management = g_staff;
            CoachingContext& c = h.coaching;
            c.plan_off = c.plan_def = c.situational_off = c.situational_def = g_staff;
            c.influence_hc = c.influence_off = c.influence_def = g_staff;
        }
        Game game(s);
        game.play_all();
        {
            const int a = game.state().score[0], b = game.state().score[1];
            mo_home_w += a > b ? 1 : a == b ? 0.5 : 0;
            mo_margin += a - b;
            for (int k = 0; k < 11; ++k) mo_lvl[k] += game.level_snaps()[std::size_t(k)];
            for (const PlayRecord& pr : game.plays()) {
                mo_hits += pr.big_hit;
                if (pr.kind == PlayKind::Pass || pr.kind == PlayKind::Run || pr.kind == PlayKind::Scramble || pr.kind == PlayKind::Sack)
                    mo_abs.push_back(std::abs(int(pr.meter)));
            }
            mo_to += game.momentum_timeouts(0) + game.momentum_timeouts(1);
            ++mo_games;
        }
        if (g_staff >= 0) {
            const int a = game.state().score[0], b = game.state().score[1];
            staff_w += a > b ? 1 : a == b ? 0.5 : 0;
            staff_margin += a - b;
        }
        if (show_log && g == 0) {
            for (const PlayLog& l : game.log()) {
                const int m = static_cast<int>(l.clock) / 60, sec = static_cast<int>(l.clock) % 60;
                std::printf("Q%d %2d:%02d  %d&%-2d at %-3d  %s\n", l.quarter, m, sec, l.down, l.distance, l.yardline, l.text.c_str());
            }
            std::printf("\nFinal: Home %d, Away %d\n\n", game.state().score[0], game.state().score[1]);
            // Style stats (#74 A6): what each man's tendencies showed, for the box score.
            for (int t = 0; t < 2; ++t) {
                std::printf("Style, %s:\n", t == 0 ? "Home" : "Away");
                const StyleLine& q = game.style(t, kPersonQB);
                std::printf("  QB: %d dropbacks, depth of target %.1f yd, time to throw %.2f s, %d scrambles, %d throwaways\n", q.dropbacks,
                            q.throws ? double(q.throw_depth) / q.throws : 0.0, q.throws ? double(q.time_to_throw) / q.throws : 0.0, q.scrambles, q.throwaways);
                const StyleLine& rb = game.style(t, kPersonReceiver + 4);
                std::printf("  back: %d carries, %.1f yd before contact, %d outside\n", rb.carries, rb.carries ? double(rb.before_contact) / rb.carries : 0.0,
                            rb.outside_runs);
                for (int p = 0; p < kPeople; ++p) {
                    const StyleLine& sl = game.style(t, p);
                    if (sl.missed_tackles + sl.forced_fumbles + sl.interceptions + sl.big_plays_allowed + sl.targets_allowed == 0) continue;
                    std::printf("  %-22s targeted %d, 20+ allowed %d, INT %d, missed tackles %d, forced fumbles %d\n", person_name(p).c_str(), sl.targets_allowed,
                                sl.big_plays_allowed, sl.interceptions, sl.missed_tackles, sl.forced_fumbles);
                }
                const StyleLine& r = game.style(t, kPersonRET);
                std::printf("  returner: %d punts fielded, %d fair catches\n\n", r.punts_fielded, r.fair_catches);
            }
        }
        for (int t = 0; t < 2; ++t) {
            // Energy and snaps (Rob 2026-11-20): each person's share of his unit's snaps, his lowest
            // energy, his energy at the end and his game load, summed by person over the games.
            for (int p = 0; p < kPeople; ++p) {
                const PlayerLoad& pl = game.load(t, p);
                const bool offense = p < kPersonRush || p == kPersonBenchRB || p == kPersonBenchWR;
                const int unit = game.unit_snaps(t, offense);
                e_share[p] += unit ? double(pl.snaps) / unit : 0;
                e_low[p] += pl.low;
                e_end[p] += pl.energy;
                e_load[p] += pl.game_load();
                for (int k = 0; k < kSnapRoleCount; ++k) e_roles[p][k] += pl.role_snaps[std::size_t(k)];
            }
            ++e_n;
            const TeamStats& st = game.stats()[std::size_t(t)];
            m_dips += st.dips;
            m_cdips += st.coach_dips;
            if (game.load(t, kPersonQB2).snaps > 0) ++inj_qb2;
            m_poor += st.poor_calls;
            m_good += st.good_calls;
            m_reads += st.read_calls;
            m_breaks += st.breaks;
            m_hot += st.hot_reads;
            for (int k = 0; k < kDefPackageCount; ++k) {
                g_pk[k] += st.def_packages[std::size_t(k)];
                g_pk_long[k] += st.def_packages_long[std::size_t(k)];
            }
            g_flex += st.te_flex_snaps;
            pd_bat += st.batted;
            for (int p = 0; p < kPeople; ++p) {
                pd_pbu += game.player_line(t, p).pass_breakups;
                pd_int += game.player_line(t, p).interceptions;
            }
            if (t == 0)
                for (const PlayRecord& pr : game.plays()) {
                    if (pr.kind == PlayKind::FieldGoal) { ++k_fg; k_fgb += pr.blocked; }
                    if (pr.kind == PlayKind::ExtraPoint) { ++k_xp; k_xpb += pr.blocked; }
                    if (pr.kind == PlayKind::Punt) { ++k_pu; k_pub += pr.blocked; }
                }
            if (t == 0)
                for (const GameInjury& gi : game.injuries()) {
                    ++inj_n;
                    inj_contact += gi.contact;
                    inj_ret += gi.returned;
                    inj_agg += gi.aggravated;
                    ++inj_class[int(gi.severity)];
                    ++inj_area[int(gi.area)];
                    const int p = gi.person;
                    const int u = p == kPersonQB || p == kPersonQB2 ? 0
                                  : (p >= kPersonReceiver && p < kPersonLine) || p == kPersonTE || p == kPersonBenchRB || p == kPersonBenchWR ? 1
                                  : (p >= kPersonLine && p < kPersonRush) || p == kPersonBenchOL                                             ? 2
                                  : (p >= kPersonRush && p < kPersonDefender) || p == kPersonBenchEdge || p == kPersonBenchDT                ? 3
                                  : p == kPersonDefender + 4 || (p >= kPersonBacker && p < kPersonBenchRB) || p == kPersonBenchLB            ? 5
                                                                                                                                              : 4;
                    ++inj_unit[u];
                }
            pts += game.state().score[std::size_t(t)];
            plays += st.rush_att + st.pass_att + st.sacks; // scrimmage snaps, as the NFL counts them (no punts or kicks)
            rush += st.rush_att;
            rush_yds += st.rush_yards;
            att += st.pass_att;
            comp += st.completions;
            pass_yds += st.pass_yards;
            sacks += st.sacks;
            ints += st.interceptions;
            fum += st.fumbles_lost;
            fd += st.first_downs;
            third_a += st.third_att;
            third_c += st.third_conv;
            punts += st.punts;
            fga += st.fg_att;
            fgm += st.fg_made;
            td += st.touchdowns;
            top += st.possession_time;
            drives += st.drives;
            total_plays += st.plays;
            f_faced += st.fourth_faced;
            f_go += st.fourth_go;
            f1 += st.fourth1_faced;
            f1_go += st.fourth1_go;
            f1o += st.fourth1_opp_faced;
            f1o_go += st.fourth1_opp_go;
            two_a += st.two_pt_att;
            two_m += st.two_pt_made;
            kr += st.kick_returns;
            kr_start += st.kick_return_start_sum;
            punt_net += st.punt_net_sum;
            onside_a += st.onside_att;
            onside_r += st.onside_rec;
            st_fakes += st.fakes;
            st_fakes_made += st.fakes_made;
            st_fouls += st.st_fouls;
            st_kicks += st.st_snaps;
            pen += st.penalties;
            pen_yds += st.penalty_yards;
            pen_dec += st.declined;
            pen_fd += st.penalty_first_downs;
            for (int f = 0; f < kFoulCount; ++f) by_foul[f] += st.fouls[std::size_t(f)];
            for (int b = 0; b < 4; ++b) {
                td_bd_a[b] += st.third_by_dist_att[std::size_t(b)];
                td_bd_c[b] += st.third_by_dist_conv[std::size_t(b)];
            }
        }
        if (game.state().quarter >= 5) ++ot;
        if (game.state().score[0] == game.state().score[1]) ++ties;
    }
    const double n = 2.0 * games;
    auto ok = [](double v, double lo, double hi) { return v >= lo && v <= hi ? "OK " : "OFF"; };
    std::printf("%d games, even teams (all ratings 75). Per team per game, vs NFL 2024:\n\n", games);
    std::printf("points          %6.1f   %s (21-24)\n", pts / n, ok(pts / n, 21, 24));
    std::printf("offensive plays %6.1f   %s (60-66: runs, passes, sacks)\n", plays / n, ok(plays / n, 60, 66));
    std::printf("drives          %6.1f   %s (10.5-12)\n", drives / n, ok(drives / n, 10.5, 12));
    std::printf("rush att        %6.1f   %s (25-29)   yds/carry %4.2f %s (4.2-4.6)\n", rush / n, ok(rush / n, 25, 29), rush_yds / rush,
                ok(rush_yds / rush, 4.2, 4.6));
    std::printf("pass att        %6.1f   %s (31-36)   comp %4.1f%% %s (62-68)   yds/att %4.2f %s (6.5-7.5)\n", att / n, ok(att / n, 31, 36),
                100 * comp / att, ok(100 * comp / att, 62, 68), pass_yds / att, ok(pass_yds / att, 6.5, 7.5));
    std::printf("sacks           %6.2f   %s (2.2-2.8)\n", sacks / n, ok(sacks / n, 2.2, 2.8));
    std::printf("turnovers       %6.2f   %s (1.0-1.5: %.2f INT, %.2f lost fumbles)\n", (ints + fum) / n, ok((ints + fum) / n, 1.0, 1.5), ints / n, fum / n);
    std::printf("first downs     %6.1f   %s (18-21)\n", fd / n, ok(fd / n, 18, 21));
    std::printf("3rd down conv   %5.1f%%   %s (37-41%%)\n", 100 * third_c / third_a, ok(100 * third_c / third_a, 37, 41));
    std::printf("punts           %6.2f   %s (3.3-4.0; 2023-25 trend 4.2, 3.8, 3.5)\n", punts / n, ok(punts / n, 3.3, 4.0));
    std::printf("field goals     %4.2f / %4.2f att, %4.1f%% %s (84-88%%)\n", fgm / n, fga / n, fga ? 100 * fgm / fga : 0, ok(fga ? 100 * fgm / fga : 0, 84, 88));
    std::printf("touchdowns      %6.2f   %s (2.3-2.8)\n", td / n, ok(td / n, 2.3, 2.8));
    std::printf("possession      %5.1f min (both teams together should be about 60)\n", top / n / 60);
    // NFL 2024 accepted, per team-game (nflpenalties.com): these seven types 4.1 of 6.4 in all.
    std::printf("penalties       %6.2f   %s (4.1 of the kinds built; NFL all kinds 6.4)  %.1f yards, %.2f declined, %.2f first downs by penalty\n",
                pen / n, ok(pen / n, 3.7, 4.5), pen_yds / n, pen_dec / n, pen_fd / n);
    const double nfl_foul[kFoulCount] = {0, 1.24, 0.52, 1.24, 0.32, 0.10, 0.55, 0.13};
    std::printf("  by type (NFL): ");
    for (int f = 1; f < kFoulCount; ++f) std::printf("%s %.2f (%.2f)%s", to_string(static_cast<Foul>(f)), by_foul[f] / n, nfl_foul[f], f + 1 < kFoulCount ? ", " : "\n");
    std::printf("overtime %4.1f%% of games, ties %4.1f%%\n", 100.0 * ot / games, 100.0 * ties / games);

    // Situational football (docs/research/football-philosophy 07 and 08).
    const char* bucket[4] = {"1-2", "3-6", "7-10", "11+"};
    const double target_share[4] = {20, 26.5, 30, 20}, target_conv[4] = {63, 47, 34, 16};
    double third_all = 0;
    for (double v : td_bd_a) third_all += v;
    std::printf("\n3rd downs by distance (share of 3rd downs / conversion; NFL share ~20/27/30/20%%, conversion 63/47/34/16%%):\n");
    for (int b = 0; b < 4; ++b) {
        const double share = third_all ? 100 * td_bd_a[b] / third_all : 0, conv = td_bd_a[b] ? 100 * td_bd_c[b] / td_bd_a[b] : 0;
        std::printf("  3rd & %-4s  share %5.1f%% %s   conv %5.1f%% %s\n", bucket[b], share, ok(share, target_share[b] - 4, target_share[b] + 4), conv,
                    ok(conv, target_conv[b] - 4, target_conv[b] + 4));
    }
    const double season = 17.0;
    std::printf("4th downs: go-for-it %.1f per team-season %s (24-26), 4th-and-1 go rate %.0f%% %s (~71), in opp half %.0f%% %s (~88)\n",
                season * f_go / n, ok(season * f_go / n, 22, 28), f1 ? 100 * f1_go / f1 : 0, ok(f1 ? 100 * f1_go / f1 : 0, 64, 78),
                f1o ? 100 * f1o_go / f1o : 0, ok(f1o ? 100 * f1o_go / f1o : 0, 80, 95));
    std::printf("2-point tries: %.1f%% of TDs %s (~10), made %.0f%% %s (~48)\n", td ? 100 * two_a / td : 0, ok(td ? 100 * two_a / td : 0, 7, 13),
                two_a ? 100 * two_m / two_a : 0, ok(two_a ? 100 * two_m / two_a : 0, 40, 56));
    std::printf("kickoffs: returned start %.1f (~29)   punts: net %.1f %s (41-42)   onside: %.0f tries, %.0f%% recovered (5-9)\n",
                kr ? kr_start / kr : 0, punts ? punt_net / punts : 0, ok(punts ? punt_net / punts : 0, 40, 43), onside_a,
                onside_a ? 100 * onside_r / onside_a : 0);
    std::printf("special teams (backlog #48): %.1f kicks with the units a team-game; fakes %.2f a team-season (%.0f%% made); return fouls %.2f a team-game\n",
                st_kicks / (2.0 * games), st_fakes / (2.0 * games) * 17, st_fakes ? 100 * st_fakes_made / st_fakes : 0, st_fouls / (2.0 * games));
    // Energy and snaps per person (targets: proposal #32 - QB, OL ~100%; CB, S 95+; WR1 85-95; LB 85-100;
    // edge 75-85; DL 60-75; RB1 55-70; TE1 70-90; a full-time starter's game load about 0.30).
    std::printf("\nResilience: %.2f player dips a team a game, %.2f play-caller dips, %.2f situation-blind calls\n", m_dips / std::max(1, e_n),
                m_cdips / std::max(1, e_n), m_poor / std::max(1, e_n));
    std::printf("Coaching: %.2f good calls a team a game\n", m_good / std::max(1, e_n));
    if (!g_no_notebook)
        std::printf("Notebook (#97): %.2f calls on today's read, %.2f tendency breaks, %.2f snaps with the QB alert to the hot side, a team a game\n",
                    m_reads / std::max(1, e_n), m_breaks / std::max(1, e_n), m_hot / std::max(1, e_n));
    {
        const double tg = std::max(1, e_n), ni = std::max(1.0, inj_n);
        std::printf("In-game injuries (#93): %.2f a team-game (target 2.5: management's 2.6 less illness), contact %.0f%%, back in hurt %.0f%%, "
                    "aggravated %.0f%%; the backup QB played in %.1f%% of team-games\n",
                    inj_n / tg, 100 * inj_contact / ni, 100 * inj_ret / ni, 100 * inj_agg / ni, 100 * inj_qb2 / tg);
        std::printf("Passes defensed (#89 T2-16): %.2f a team-game (NFL about 4.5: breakups + picks), breakups %.2f, of them batted at the line %.2f "
                    "(%.1f%% of attempts; NFL about 1.5-2%%), picks %.2f\n",
                    (pd_pbu + pd_int) / tg, pd_pbu / tg, pd_bat / tg, att ? 100 * pd_bat / att : 0, pd_int / tg);
        std::printf("Blocked kicks: field goals %.1f%% of %.0f (NFL about 1.5-2%%), extra points %.1f%% of %.0f (about 0.7%%), punts %.1f%% of %.0f (about 0.4%%)\n",
                    k_fg ? 100 * k_fgb / k_fg : 0, k_fg, k_xp ? 100 * k_xpb / k_xp : 0, k_xp, k_pu ? 100 * k_pub / k_pu : 0, k_pu);
        std::printf("  by unit a team-game: QB %.3f, receivers and backs %.2f, line %.2f, rushers %.2f, defensive backs %.2f, linebackers %.2f\n",
                    inj_unit[0] / tg, inj_unit[1] / tg, inj_unit[2] / tg, inj_unit[3] / tg, inj_unit[4] / tg, inj_unit[5] / tg);
        double tl = 0;
        for (double v : mo_lvl) tl += v;
        tl = std::max(1.0, tl);
        const double mg = std::max(1.0, mo_games);
        std::printf("Momentum (#90): home wins %.1f%% (target 53-56), home margin %+.2f (1.5-2); big hits %.2f a game, momentum timeouts %.2f a game\n",
                    100 * mo_home_w / mg, mo_margin / mg, mo_hits / mg, mo_to / mg);
        std::printf("  snaps by level (either team; targets 0 40%%, 1 25%%, 2 17%%, 3 10%%, 4 6%%, 5 2%%): 0 %.1f%%, 1 %.1f%%, 2 %.1f%%, 3 %.1f%%, 4 %.1f%%, 5 %.1f%%"
                    " (home side %.1f%%)\n",
                    100 * mo_lvl[5] / tl, 100 * (mo_lvl[4] + mo_lvl[6]) / tl, 100 * (mo_lvl[3] + mo_lvl[7]) / tl, 100 * (mo_lvl[2] + mo_lvl[8]) / tl,
                    100 * (mo_lvl[1] + mo_lvl[9]) / tl, 100 * (mo_lvl[0] + mo_lvl[10]) / tl,
                    100 * (mo_lvl[6] + mo_lvl[7] + mo_lvl[8] + mo_lvl[9] + mo_lvl[10]) / tl);
        if (!mo_abs.empty()) {
            std::sort(mo_abs.begin(), mo_abs.end());
            auto q = [&](double f) { return mo_abs[std::min(mo_abs.size() - 1, std::size_t(f * double(mo_abs.size())))]; };
            std::printf("  |meter| at the target shares' cuts (40/65/82/92/98%%): %d %d %d %d %d; max %d\n", q(0.40), q(0.65), q(0.82), q(0.92), q(0.98),
                        mo_abs.back());
        }
        std::printf("  class: minor %.0f%%, moderate %.0f%%, serious %.0f%%, concussion %.0f%%; area:", 100 * inj_class[0] / ni, 100 * inj_class[1] / ni,
                    100 * inj_class[2] / ni, 100 * inj_class[3] / ni);
        for (int a = 0; a < kBodyAreaCount; ++a) std::printf(" %s %.0f%%", to_string(static_cast<BodyArea>(a)), 100 * inj_area[a] / ni);
        std::printf("\n");
    }
    {
        // Packages (section 30): NFL 2023-25 base 21-30%, nickel 59-67% (with the big nickel), dime 9.4-9.9%; dime 43% on 3rd and 7-10.
        double pn = 0, pnl = 0;
        for (int k = 0; k < kDefPackageCount; ++k) {
            pn += g_pk[k];
            pnl += g_pk_long[k];
        }
        pn = std::max(1.0, pn);
        pnl = std::max(1.0, pnl);
        std::printf("Packages: base %.1f%%, nickel %.1f%%, big nickel %.1f%%, dime %.1f%% (no call %.1f%%); on 3rd and 7+: base %.1f%%, nickel %.1f%%, "
                    "big nickel %.1f%%, dime %.1f%%; tight end flexed on %.1f%% of snaps\n",
                    100 * g_pk[1] / pn, 100 * g_pk[2] / pn, 100 * g_pk[4] / pn, 100 * g_pk[3] / pn, 100 * g_pk[0] / pn, 100 * g_pk_long[1] / pnl,
                    100 * g_pk_long[2] / pnl, 100 * g_pk_long[4] / pnl, 100 * g_pk_long[3] / pnl, 100 * g_flex / pn);
    }
    if (g_staff >= 0)
        std::printf("Staff %d at home vs an average staff: home wins %.1f%%, margin %+.2f points a game\n", g_staff, 100 * staff_w / games,
                    staff_margin / games);
    std::printf("\nEnergy and snaps (share of his unit's snaps / lowest energy / energy at the end / game load):\n");
    const int show[] = {kPersonQB, kPersonReceiver, kPersonReceiver + 1, kPersonReceiver + 4, kPersonBenchRB, kPersonBenchWR, kPersonLine + 2,
                        kPersonRush, kPersonRush + 1, kPersonBenchEdge, kPersonBenchDT, kPersonDefender, kPersonDefender + 2, kPersonDefender + 4,
                        kPersonDefender + 5, kPersonBacker, kPersonBenchDB, kPersonBenchLB};
    for (int p : show) {
        const double en = e_n ? e_n : 1;
        std::printf("  %-22s %5.1f%%  low %5.1f  end %5.1f  load %.2f\n", person_name(p).c_str(), 100 * e_share[p] / en, e_low[p] / en, e_end[p] / en,
                    e_load[p] / en);
    }
    // Snaps per role (proposal #26): where each one lined up, share of his snaps.
    std::printf("\nSnaps per role (share of his snaps):\n");
    const int roles_of[] = {kPersonReceiver + 1, kPersonReceiver + 4, kPersonBenchRB, kPersonRush, kPersonRush + 1, kPersonDefender + 2,
                            kPersonDefender + 5, kPersonDefender + 6, kPersonBacker, kPersonBenchDB};
    for (int p : roles_of) {
        double tot = 0;
        for (int k = 0; k < kSnapRoleCount; ++k) tot += e_roles[p][k];
        std::printf("  %-22s", person_name(p).c_str());
        for (int k = 0; k < kSnapRoleCount; ++k)
            if (tot > 0 && e_roles[p][k] / tot >= 0.01) std::printf("  %s %.0f%%", to_string(static_cast<SnapRole>(k)), 100 * e_roles[p][k] / tot);
        std::printf("\n");
    }
    return 0;
}

// The playbook checker (#138, rulebook 44): validates data/plays (or <dir>/plays) and prints its errors, notes and a
// summary of the library. Exit 1 when it has errors.
static int run_playcheck(const char* dir)
{
    std::unique_ptr<PlayLibrary> lib;
    const std::string d = dir ? dir : play_data_dir();
    try {
        lib = load_play_library(d);
    } catch (const std::exception& e) {
        std::printf("%s\n", e.what());
        return 1;
    }
    const PlayCheck c = check_play_library(*lib);
    std::printf("Play library %s/plays: %zu formations, %zu pass plays, %zu runs\n", d.c_str(), lib->formations.size(), lib->pass.size(),
                lib->run.size());
    int pa = 0, screens = 0, te = 0;
    for (std::size_t i = 0; i < lib->pass.size(); ++i) {
        const PassConcept& p = lib->pass[i];
        pa += p.fake > 0;
        screens += lib->pass_info[i].family == "screen";
        te += p.te_concept;
        std::printf("  pass %-16s %-12s %-6s %s\n", lib->pass_info[i].id.c_str(), lib->pass_info[i].family.c_str(), to_string(p.drop),
                    p.read_text);
    }
    for (std::size_t i = 0; i < lib->run.size(); ++i)
        std::printf("  run  %-18s %-12s hole %+.1f  share %.3f\n", lib->run_info[i].id.c_str(), lib->run_info[i].family.c_str(),
                    double(lib->run[i].hole_y), double(lib->run[i].weight));
    std::printf("Pass plays: %d play-action, %d screens, %d tight-end concepts\n", pa, screens, te);
    std::printf("\n%zu errors\n", c.errors.size());
    for (const std::string& e : c.errors) std::printf("  ERROR %s\n", e.c_str());
    std::printf("%zu notes\n", c.notes.size());
    for (const std::string& n : c.notes) std::printf("  note  %s\n", n.c_str());
    return c.errors.empty() ? 0 : 1;
}

int main(int argc, char** argv)
{
    int reps = 400;
    const char* csv_path = nullptr;
    RushStyle style = RushStyle::Balanced;
    bool sweep = false;
    bool passing = false;
    bool tackling = false;
    bool eleven = false;
    bool calibrate = false;
    bool separation = false;
    bool running = false;
    int games = 0;
    bool game_log = false;
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--sweep")) sweep = true;
        if (!std::strcmp(argv[i], "--passing")) passing = true;
        if (!std::strcmp(argv[i], "--tackling")) tackling = true;
        if (!std::strcmp(argv[i], "--eleven")) eleven = true;
        if (!std::strcmp(argv[i], "--classic")) g_classic_qb = true;
        if (!std::strcmp(argv[i], "--stunt")) g_stunt = true;
        if (!std::strcmp(argv[i], "--creeper")) g_creeper = true;
        if (!std::strcmp(argv[i], "--protection") && i + 1 < argc) {
            const char* v = argv[i + 1];
            g_protection = !std::strcmp(v, "jet") ? Protection::Jet : !std::strcmp(v, "left") ? Protection::HalfSlideL
                         : !std::strcmp(v, "right") ? Protection::HalfSlideR : !std::strcmp(v, "slide") ? Protection::SlideL
                         : !std::strcmp(v, "bob") ? Protection::BOB : !std::strcmp(v, "seven") ? Protection::SevenL
                         : !std::strcmp(v, "max") ? Protection::MaxL : Protection::Auto;
            g_menu = !std::strcmp(v, "menu");
        }
        if (!std::strcmp(argv[i], "--personnel") && i + 1 < argc) g_personnel = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--scan")) g_scan = 1;
        if (!std::strcmp(argv[i], "--no-menu")) g_no_menu = true;
        if (!std::strcmp(argv[i], "--twist")) g_twist = true;
        if (!std::strcmp(argv[i], "--mug")) g_mug = MugLook::Double;
        if (!std::strcmp(argv[i], "--single-mug")) g_mug = MugLook::Single;
        if (!std::strcmp(argv[i], "--hustle") && i + 1 < argc) g_hustle = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--pressbail")) g_press_bail = true;
        if (!std::strcmp(argv[i], "--exchange")) g_exchange = true;
        if (!std::strcmp(argv[i], "--staff") && i + 1 < argc) g_staff = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--fast") && i + 1 < argc) g_fast = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--no-notebook")) g_no_notebook = true;
        if (!std::strcmp(argv[i], "--no-value")) g_no_value = true;
        if (!std::strcmp(argv[i], "--goodcall") && i + 1 < argc) g_good_call = std::atof(argv[i + 1]);
        if (!std::strcmp(argv[i], "--fastcheck") && i + 1 < argc) g_fastcheck = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--impact") && i + 1 < argc) g_impact = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--headline")) g_headline = true;
        if (!std::strcmp(argv[i], "--probe") && i + 1 < argc) g_probe = argv[i + 1];
        if (!std::strcmp(argv[i], "--diag")) g_diag = true;
        if (!std::strcmp(argv[i], "--linedrill")) g_line_drill = true;
        if (!std::strcmp(argv[i], "--pocketlab") && i + 1 < argc) return run_pocketlab(std::atoi(argv[i + 1]));
        if (!std::strcmp(argv[i], "--kicks") && i + 1 < argc) g_kicks = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--targets") && i + 1 < argc) g_targets = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--uc")) g_uc = true;
        if (!std::strcmp(argv[i], "--pabite") && i + 1 < argc) g_pabite = std::atof(argv[i + 1]);
        if (!std::strcmp(argv[i], "--zone") && i + 1 < argc) g_zone = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--qbstats") && i + 1 < argc) g_qbstats = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--playcheck")) return run_playcheck(i + 1 < argc && argv[i + 1][0] != '-' ? argv[i + 1] : nullptr);
        if (!std::strcmp(argv[i], "--pacheck") && i + 1 < argc) g_pacheck = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--te") && i + 1 < argc) g_te_level = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--qbrealism") && i + 1 < argc) g_qbrealism = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--ratingeffect") && i + 1 < argc) g_ratingeffect = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--paired") && i + 1 < argc) g_paired = std::atoi(argv[i + 1]); // #116
        if (!std::strcmp(argv[i], "--cap") && i + 1 < argc) g_paired_cap = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--stab-nomomentum")) g_stab_no_momentum = true;
        if (!std::strcmp(argv[i], "--stab-noinjuries")) g_stab_no_injuries = true;
        if (!std::strcmp(argv[i], "--stab-shuffle")) g_stab_shuffle = true;
        if (!std::strcmp(argv[i], "--stability")) g_stability = i + 1 < argc && std::atoi(argv[i + 1]) > 0 ? std::atoi(argv[i + 1]) : 2;
        if (!std::strcmp(argv[i], "--pairedonly") && i + 1 < argc) g_paired_only = argv[i + 1];
        if (!std::strcmp(argv[i], "--pairedmin") && i + 1 < argc) g_paired_min = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--overall")) g_paired_overall = true;
        if (!std::strcmp(argv[i], "--realistic")) g_paired_set_real();
        if (!std::strcmp(argv[i], "--effectonly") && i + 1 < argc) g_effect_only = argv[i + 1];
        if (!std::strcmp(argv[i], "--unit")) g_effect_unit = true;
        if (!std::strcmp(argv[i], "--soak") && i + 1 < argc) g_soak = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--coachsoak") && i + 1 < argc) g_coachsoak = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--notebook") && i + 1 < argc) g_notebook = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--conceptvalue") && i + 1 < argc) g_conceptvalue = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--soak-games") && i + 1 < argc) g_soak_games = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--levels") && i + 1 < argc) g_levels = argv[i + 1];
        if (!std::strcmp(argv[i], "--engine") && i + 1 < argc) g_impact_fast = std::strcmp(argv[i + 1], "full") != 0;
        if (!std::strcmp(argv[i], "--fullcheck") && i + 1 < argc) g_impact_full = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--substeps") && i + 1 < argc) g_fast_sub = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--arm") && i + 1 < argc) g_fast_arm = std::atof(argv[i + 1]);
        if (!std::strcmp(argv[i], "--ahead") && i + 1 < argc) g_fast_ahead = std::atof(argv[i + 1]);
        if (!std::strcmp(argv[i], "--hold") && i + 1 < argc) g_fast_hold = std::atof(argv[i + 1]);
        if (!std::strcmp(argv[i], "--scr") && i + 1 < argc) g_fast_scr = std::atof(argv[i + 1]);
        if (!std::strcmp(argv[i], "--seeds") && i + 1 < argc) g_seed_base = std::strtoull(argv[i + 1], nullptr, 10);
        if (!std::strcmp(argv[i], "--disguise") && i + 1 < argc) g_disguise = std::atof(argv[i + 1]);
        if (!std::strcmp(argv[i], "--front") && i + 1 < argc) {
            const char* v = argv[i + 1];
            g_front = !std::strcmp(v, "over") ? Front::Over : !std::strcmp(v, "under") ? Front::Under : !std::strcmp(v, "wide") ? Front::Wide
                    : !std::strcmp(v, "goal") ? Front::GoalLine : !std::strcmp(v, "odd") ? Front::Odd : Front::Even;
        }
        if (!std::strcmp(argv[i], "--chip")) g_chip = 1;
        if (!std::strcmp(argv[i], "--calibrate")) calibrate = true;
        if (!std::strcmp(argv[i], "--separation")) separation = true;
        if (!std::strcmp(argv[i], "--running")) running = true;
        if (!std::strcmp(argv[i], "--booth") && i + 1 < argc) return run_booth(std::atoi(argv[i + 1]), argc, argv);
        if (!std::strcmp(argv[i], "--game") && i + 1 < argc) games = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--log")) game_log = true;
        if (!std::strcmp(argv[i], "--trace") && i + 3 < argc) {
            bool ai = false, el = false, rn = false;
            for (int j = i + 4; j < argc; ++j) {
                if (!std::strcmp(argv[j], "ai")) ai = true;
                if (!std::strcmp(argv[j], "eleven")) el = true;
                if (!std::strcmp(argv[j], "run")) rn = true;
            }
            return run_trace(std::atoi(argv[i + 1]), std::atoi(argv[i + 2]), std::strtoull(argv[i + 3], nullptr, 10), ai, el, rn);
        }
        if (!std::strcmp(argv[i], "--reps") && i + 1 < argc) reps = std::atoi(argv[++i]);
        else if (!std::strcmp(argv[i], "--csv") && i + 1 < argc) csv_path = argv[++i];
        else if (!std::strcmp(argv[i], "--style") && i + 1 < argc) style = parse_style(argv[++i]);
    }

    if (g_targets > 0) return run_targets(g_targets);
    if (g_qbrealism > 0) return run_qbrealism(g_qbrealism);
    if (g_ratingeffect > 0) return run_ratingeffect(g_ratingeffect, g_impact_fast, g_effect_unit);
    if (g_paired > 0) return run_paired(g_paired, g_paired_cap);
    if (g_stability > 0) return run_stability(g_stability);
    if (g_soak > 0) return run_soak(g_soak, g_soak_games);
    if (g_coachsoak > 0) return run_coachsoak(g_coachsoak);
    if (g_notebook > 0) return run_notebook(g_notebook);
    if (g_conceptvalue > 0) return run_conceptvalue(g_conceptvalue);
    if (g_pacheck > 0) return run_pacheck(g_pacheck);
    if (g_qbstats > 0 && g_te_level < 0) return run_te_split(g_qbstats);
    if (g_qbstats > 0) return run_qbstats(g_qbstats, g_te_level, g_probe ? g_probe : "TE");
    if (g_line_drill) return run_line_drill(reps);
    if (g_kicks > 0) return run_kicks(g_kicks);
    if (g_impact > 0 && g_probe && g_diag) return run_diag(g_impact, g_probe, g_levels);
    if (g_impact > 0 && g_probe) return run_probe(g_impact, g_probe, g_levels, g_impact_fast);
    if (g_impact > 0) return run_impact(g_impact, g_headline, g_impact_full, g_impact_fast);
    if (g_fastcheck >= 0) return run_fastcheck(g_fastcheck, reps, g_fast > 0 ? g_fast : 2, g_fast_sub, g_fast_arm, g_fast_ahead, g_fast_hold, !g_no_menu, g_seed_base);
    if (games > 0) return run_games(games, game_log);
    if (running) return run_running(reps);
    if (separation) return run_separation(reps);
    if (calibrate) return run_calibrate(reps, "sim/src/throw_value_table.inc");
    if (passing || eleven) return run_passing(reps, eleven);
    if (tackling) return run_tackling(reps);
    if (sweep) {
        // One rating at a time: average tackle vs average edge, then raise a single attribute.
        struct Attr {
            const char* name;
            int LinemanRatings::*field;
        };
        const Attr attrs[] = {{"strength", &LinemanRatings::strength},   {"footwork", &LinemanRatings::footwork},
                              {"technique", &LinemanRatings::technique}, {"balance", &LinemanRatings::balance},
                              {"anticipation", &LinemanRatings::anticipation}, {"speed", &LinemanRatings::speed},
                              {"power moves", &LinemanRatings::power_moves},
                              {"finesse moves", &LinemanRatings::finesse_moves}, {"anchor", &LinemanRatings::anchor}};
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
