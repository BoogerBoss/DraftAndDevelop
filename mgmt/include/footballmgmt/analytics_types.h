#pragma once

// #14 Part B (group 8 M5; docs/handoffs/analytics-hub-brief.md): the analytics store's types. Sim-free: the play
// layer (analytics_ingest.cpp, in footballmgmt_play) turns the sim's play records into these counts; everything else
// (metrics, percentiles, WAR, tidbits, advice, the AI's valuation) reads them here.
//
// A player-season and a team-season are each one array of counts (sums). Every metric is a ratio of counts, so a
// metric on half the games (the stability harness's split halves) is the same formula on the half's counts.

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace fmgmt {

// Player counts. X(id) - the id is also the export name.
#define FMGMT_PLAYER_COUNTS(X)                                                                                         \
    /* the box score (traditional stats) */                                                                            \
    X(games) X(snaps) X(pass_att) X(completions) X(pass_yards) X(pass_td) X(ints_thrown) X(sacked) X(sack_yards)       \
    X(rush_att) X(rush_yards) X(rush_td) X(targets) X(receptions) X(rec_yards) X(rec_td) X(fumbles_lost)               \
    X(tackles) X(assists) X(sacks) X(pressures) X(pass_breakups) X(interceptions) X(missed_tackles) X(forced_fumbles)  \
    X(fg_att) X(fg_made) X(xp_att) X(xp_made) X(punts) X(punt_yards) X(punt_net) X(punts_in20)                         \
    X(kick_ret) X(kick_ret_yards) X(punt_ret) X(punt_ret_yards) X(ret_td)                                              \
    /* passing (the passer) */                                                                                         \
    X(dropbacks) X(aimed) X(air_sum) X(ttt_sum) X(ttt_n) X(short_n) X(medium_n) X(deep_n) X(third_att) X(third_short)  \
    X(first_read) X(read_n) X(xcomp_sum) X(aimed_comp) X(pressured_db) X(sacks_pressured) X(risky) X(risky_int)        \
    X(great) X(db_epa) X(db_success) X(scrambles) X(throwaways)                                                        \
    /* rushing (the carrier on designed runs) */                                                                       \
    X(carries) X(run_yards) X(before_sum) X(after_sum) X(missed_forced) X(xrush_sum) X(stuffs) X(explosive) X(bounces)  \
    X(light_n) X(light_yds) X(heavy_n) X(heavy_yds) X(rush_epa) X(rush_success)                                        \
    /* receiving (the target) */                                                                                       \
    X(routes) X(team_att) X(tgt_air_sum) X(sepc_sum) X(sepc_n) X(yac_sum) X(xyac_sum) X(xyac_n) X(contested_t)         \
    X(contested_c) X(catchable) X(drops) X(rec_epa)                                                                    \
    /* the line (a lineman's slot) */                                                                                  \
    X(pb_25) X(pb_held) X(pb_beat) X(sacks_allowed) X(run_snaps) X(run_stuffs)                                         \
    /* the pass rush (the four rushers) */                                                                             \
    X(pr_25) X(pr_wins) X(rush_pressures) X(rush_sacks)                                                                \
    /* run defence and coverage */                                                                                     \
    X(run_stops) X(tackle_att) X(cov_snaps) X(cov_targets) X(cov_comp) X(cov_yards) X(cov_td) X(cov_int) X(cov_sep_sum) \
    X(cov_sep_n)                                                                                                       \
    /* kicking */                                                                                                      \
    X(fg_xmade)                                                                                                        \
    /* value (WAR's inputs) */                                                                                         \
    X(epa_credit) X(grade_sum) X(credit_plays)

#define FMGMT_TEAM_COUNTS(X)                                                                                           \
    X(games) X(wins) X(losses) X(ties) X(points_for) X(points_against) X(one_score_w) X(one_score_l)                   \
    X(off_plays) X(off_epa) X(off_success) X(off_pass) X(off_pass_epa) X(off_run) X(off_run_epa)                       \
    X(def_plays) X(def_epa) X(def_success) X(def_pass) X(def_pass_epa) X(def_run) X(def_run_epa)                       \
    X(st_plays) X(st_epa) X(early) X(early_pass) X(def_dropbacks) X(def_blitz) X(box_sum) X(box_n)                     \
    X(pers_10) X(pers_11) X(pers_12) X(pers_13) X(pers_21) X(pers_22) X(under_center) X(play_action)                   \
    X(d1_n) X(d1_s) X(d2_n) X(d2_s) X(d3_n) X(d3_s) X(third_conv) X(rz_trips) X(rz_td) X(turnovers) X(takeaways)       \
    X(penalties)                                                                                                       \
    /* the decision review (the head coach's calls against the model) */                                               \
    X(fourth_n) X(fourth_go) X(fourth_model_go) X(fourth_agree) X(fourth_wp_lost) X(two_n) X(two_agree) X(two_wp_lost)

#define FMGMT_ENUM_ITEM(x) x,
enum class PC : int { FMGMT_PLAYER_COUNTS(FMGMT_ENUM_ITEM) kCount };
enum class TC : int { FMGMT_TEAM_COUNTS(FMGMT_ENUM_ITEM) kCount };
#undef FMGMT_ENUM_ITEM
constexpr int kPlayerCounts = static_cast<int>(PC::kCount);
constexpr int kTeamCounts = static_cast<int>(TC::kCount);
const char* player_count_name(int i);
const char* team_count_name(int i);

using PCounts = std::array<float, kPlayerCounts>;
using TCounts = std::array<float, kTeamCounts>;
inline float& at(PCounts& c, PC k) { return c[static_cast<std::size_t>(k)]; }
inline float at(const PCounts& c, PC k) { return c[static_cast<std::size_t>(k)]; }
inline float& at(TCounts& c, TC k) { return c[static_cast<std::size_t>(k)]; }
inline float at(const TCounts& c, TC k) { return c[static_cast<std::size_t>(k)]; }

// One game in a player's or a team's log (current and last season only; older seasons keep their lines).
struct AnGameRow {
    int week = 0;           // 0 = playoffs
    std::string team, opp;  // his team that day, the opponent
    bool home = false;
    int pointsFor = 0, pointsAgainst = 0;
    PCounts c{};            // the game's counts (players)
};
struct AnTeamGame {
    int week = 0;
    std::string opp;
    bool home = false;
    int pointsFor = 0, pointsAgainst = 0;
    TCounts c{};
};

struct AnPlayerSeason {
    std::string team;                // the team he last played for that season
    PCounts c{};                     // the season's counts
    std::vector<PCounts> half;       // [0] odd, [1] even games (the stability harness's split halves; pruned with the log)
    std::vector<AnGameRow> log;      // game logs (current and last season)
};

// A team's offensive splits (B1): plays, yards, EPA, successes, first downs, touchdowns.
struct AnSplit {
    float plays = 0, yards = 0, epa = 0, success = 0, firsts = 0, tds = 0;
};
struct AnTeamSeason {
    TCounts c{};
    std::vector<TCounts> half;             // [0] odd, [1] even games (pruned with the log)
    std::map<std::string, AnSplit> splits; // home | away | q1-q4 | ot | d1-d4 | redzone | 3rd:short|mid|long | vs:TEAM | win | loss
    std::vector<AnTeamGame> log;
    std::string headCoach;                 // the head coach at the last game (the decision review's owner)
};

// One tidbit (B7, D4): a line on a player or a team from a metric that stands out with enough sample.
struct Tidbit {
    int season = 0, week = 0;
    std::string team;        // whose report it is in ("" = the writer's, public)
    std::string where;       // opponent | practice | player | writer
    std::string subject;     // player id, or "team:XXX"
    std::string metric, tag; // tag: Game plan | Self-scout | Scouting | Contract | Regression
    std::string text;
    double value = 0, pct = 0;
    int rank = 0, of = 0;
    bool luckRead = false;   // a Luck-band metric read as skill (the caveat dropped)
    double quality = -1;     // the director's quality when he wrote it (-1: the writer)
};

// One catalogue metric (B3: data/analytics/catalogue.json).
struct MetricDef {
    std::string id, name, group, band, better, sample, fmt, high, low;
    std::vector<std::string> who; // position groups ("team" for team metrics)
    double threshold = 0;
    bool team = false;
    int formula = -1;             // analytics.cpp's formula (from the id)
};

// Percentiles of one season (B5): id ("player id" or "team:XXX") -> metric index -> percentile 0-100 (high = good;
// style metrics unflipped), -1 below the sample threshold.
struct AnPercentiles {
    int season = 0, week = -1;
    std::map<std::string, std::vector<float>> pct;
    std::map<std::string, std::vector<float>> val; // the metric values (NaN = no sample)
    std::map<std::string, std::vector<short>> rank; // 1 = best (style: 1 = highest), 0 unranked
    std::map<std::string, std::vector<short>> of;   // how many were ranked with him
};

struct AnalyticsStore {
    // data (World constructor): data/analytics/{analytics,catalogue,models}.json
    nlohmann::json settings = nlohmann::json::object(), catalogue = nlohmann::json::object(), models = nlohmann::json::object();
    bool on = false;          // something has been ingested (the sim engine is installed)
    bool adviceOn = true;     // B8: the game-day advice setting (yours)
    std::map<int, std::map<std::string, AnPlayerSeason>> players; // season -> player id
    std::map<int, std::map<std::string, AnTeamSeason>> teams;     // season -> team id
    std::map<int, std::map<std::string, float>> war;              // season -> player id -> WAR (B6)
    // D3 surplus value (Rob 2026-12-01): season -> player id -> {WAR in dollars less his cap hit so far, $; his team's games}
    std::map<int, std::map<std::string, std::pair<double, int>>> surplus;
    std::map<int, double> winPrice;                               // season -> the league's market price of a win, $
    AnPercentiles now;                                            // the latest weekly percentiles
    std::vector<AnPercentiles> history;                           // the last few weeks' (B7's change over 4 weeks)
    std::vector<Tidbit> tidbits;                                  // the Tidbits log (every report's)
    std::vector<MetricDef> defs;                                  // the catalogue, parsed
    // B9: season -> player id -> {box-score production pct, Skill metrics and WAR pct, his rating's pct} in his group
    std::map<int, std::map<std::string, std::array<float, 3>>> signals;
    long long plays = 0, games = 0;
};

} // namespace fmgmt
