#pragma once

// #14 Part B, management's analytics (group 8 M5; docs/handoffs/analytics-hub-brief.md, design
// docs/design/proposals/14-analytics-department.md D1-D7). Sim-free: it reads the counts the play layer
// (analytics_ingest.h) adds up from the sim's play records into World::analytics.
//
//   B1 season lines, game logs and splits  - AnalyticsStore (analytics_types.h): counts per player- and team-season
//   B2 the models                          - an_ep, an_wp, an_xcomp, ... from data/analytics/models.json (tools/analytics)
//   B3 the catalogue                       - data/analytics/catalogue.json; an_metric computes any metric from counts
//   B5 percentiles                         - analytics_percentiles: by position group (players), against all 32 (teams)
//   B6 WAR                                 - analytics_war
//   B7 tidbits                             - analytics_week (the weekly reports), player_tidbits (pages and searches)
//   B8 game-day advice                     - game_day_advice (exact numbers; only with a director and the setting on)
//   B9 AI valuation                        - analytics_value_signal (projection.cpp's AV6 blend)
//   B10 the writer                         - analytics_week posts his tidbits and the hot take to the news
//   B11 exports                            - export_analytics
// Numbers are facts: exact and the same for every team. The director's quality changes only his tidbits.

#include <string>
#include <vector>

#include "footballmgmt/analytics_types.h"
#include "footballmgmt/data.h"

namespace fmgmt {

class World;
struct Player;
struct Staff;

// The data (the World constructor): data/analytics/{analytics,catalogue,models}.json and the parsed catalogue.
void analytics_load(World& w);

// --- B2 the models (exact; public). A situation from the offence's side.
struct AnSituation {
    int quarter = 1;         // 5 = overtime
    int clock = 9000;        // tenths of a second left in the quarter
    int down = 1, distance = 10, yardline = 25; // yards from the offence's own goal line
    int scoreOff = 0, scoreDef = 0, toOff = 3, toDef = 3;
    bool offHome = true;
};
double an_ep(const World& w, int down, int distance, int yardline);   // expected points (the next score, offence +)
double an_wp(const World& w, const AnSituation& s);                    // the offence's win probability (0-1)
double an_xcomp(const World& w, double air, double sepThrow, bool pressured, bool blind, int readStep, double ttt);
double an_xrush(const World& w, int box, int distance, int yardline);  // expected rush yards
double an_xyac(const World& w, double air, double sepCatch);           // expected yards after the catch
double an_fg(const World& w, int distance);                            // field-goal make chance
double an_convert(const World& w, int distance);                       // a go-for-it's chance to convert
double an_punt_net(const World& w, int yardline);                      // expected net punt from the line
double an_xp(const World& w);
double an_two(const World& w);
double an_points_per_win(const World& w);
bool an_models_fitted(const World& w);

// --- B3 the catalogue
const std::vector<MetricDef>& an_metrics(const World& w);
int an_metric_index(const World& w, const std::string& id); // -1 unknown
struct MetricValue {
    double value = 0, sample = 0;
    bool has = false, qualified = false; // has: a sample at all; qualified: at or above the threshold
};
// A player metric from his counts (war reads World::analytics.war for `season`).
MetricValue an_player_metric(const World& w, const MetricDef& m, const PCounts& c, const std::string& id = "", int season = 0);
// A team metric (adjusted efficiency reads the team's games and the opponents' seasons).
MetricValue an_team_metric(const World& w, const MetricDef& m, const TCounts& c, const std::string& team = "", int season = 0, int half = -1);
std::string an_format(const MetricDef& m, double v); // "8.2 yd", "41 %", ...
double passer_rating(double att, double comp, double yards, double td, double ints);

// The position group a player is ranked in: QB RB WR TE OL DL Edge LB CB S K P ("" = not ranked: FB, LS, ...).
std::string an_group(const Player& p);
std::string an_group_of(const World& w, const std::string& playerId);

// --- B5 percentiles (weekly, and on demand)
void analytics_percentiles(World& w, int season, int week);
// The same ranking for any stored season, without touching World::analytics.now (the data hub's past seasons).
AnPercentiles analytics_percentiles_of(const World& w, int season, int week);
// The latest percentile of a player ("team:XXX" for a team) on a metric; -1 unranked.
double an_pct(const World& w, const std::string& id, const std::string& metric);
double an_value(const World& w, const std::string& id, const std::string& metric, bool* has = nullptr);

// --- B6 WAR (each season's, recomputed weekly)
void analytics_war(World& w, int season);
double an_war(const World& w, const std::string& playerId, int season);
double an_war_range(const World& w);
// --- D3 surplus value (Rob 2026-12-01; analytics.json "surplus"), measured, not projected: his WAR in dollars (the
// league's price of a win: its pay above the minimum salary, by the share of the season played, over its WAR so far)
// less his cap hit for the share of the season his team has played. Every player under contract; recomputed weekly.
void analytics_surplus(World& w, int season);
double an_win_price(const World& w, int season);                                  // $ a win (0: not yet)
double an_surplus(const World& w, const std::string& playerId, int season);       // $ so far (0: none)
double an_surplus_per_game(const World& w, const std::string& playerId, int season); // $ a game his team played
struct AnTeamSurplus { double total = 0; int players = 0; std::string best, worst; double bestValue = 0, worstValue = 0; };
AnTeamSurplus an_team_surplus(const World& w, const std::string& team, int season); // the roster's, summed

// --- B7 tidbits. The director's quality (0-1), -1 = no director.
const Staff* analytics_director(const World& w, const std::string& team);
double director_quality(const World& w, const std::string& team);
// A report's tidbits as `team`'s director would write them this week (opponent: on `subjectTeam`; practice: on his
// own team). Empty without a director.
std::vector<Tidbit> report_tidbits(const World& w, const std::string& team, const std::string& where, const std::string& subjectTeam, int week);
// Scouting and Contract tidbits on a player (his page, free-agency and trade searches), as `viewer`'s director sees.
std::vector<Tidbit> player_tidbits(const World& w, const std::string& viewer, const std::string& playerId);

// The weekly pass after the games (franchise.cpp): percentiles, WAR, every team's report tidbits, the writer.
void analytics_week(World& w, int week);
// The new league year: game logs, halves and play-level data older than last season are dropped.
void analytics_new_league_year(World& w);
// League start: a director of analytics on every club, on his own stream (his quality leans on the GM's analytics scale).
void staff_add_analytics_directors(World& w);

// --- B8 game-day advice (exact; the director's only; never when the head coach runs the game)
struct AdviceOption {
    std::string option; // go | punt | field goal | kick (the extra point) | two | timeout | save it
    double wp = 0;      // the offence's (or your) win probability after choosing it
    double chance = -1; // the chance it works (to convert, the make) where it applies
};
struct Advice {
    bool available = false;  // false: no director, the setting off, or not a decision point
    std::string kind;        // fourth | two | timeout
    std::string pick;        // the suggestion
    std::vector<AdviceOption> options;
    std::string line;        // "Director: Go for it: 61 % to convert, WP 48 % -> 52 %"
};
// The options' exact numbers at a decision (no director check: the decision review uses it too).
Advice decision_options(const World& w, const AnSituation& s, const std::string& kind);
// Advice for `team` (the side with the decision) - available only with a director and the setting on.
Advice game_day_advice(const World& w, const std::string& team, const AnSituation& s, const std::string& kind);

// --- B9 AI valuation: a player's last-season signal (-1..1, how much better his numbers are than his rating
// says), blended by `team`'s GM analytics scale: box-score production at 1, Skill metrics and WAR at 20. False when
// he has no analytics season (no sim engine; under the sample): the caller keeps its own signal.
bool analytics_value_signal(const World& w, const std::string& team, const Player& p, double& signal);
// The two signals apart (the soak's valuation gap).
bool analytics_signals(const World& w, const Player& p, int season, double& box, double& skill);

// --- The cards (D2b): every metric's number, percentile and band, in blocks. A player card: Style, Efficiency,
// Value, Small sample (below the threshold: greyed, unranked). A team dashboard: Efficiency, Tendencies, Luck,
// Coaching. Season and game log lines from the counts. Empty object when there's nothing yet.
OJson analytics_player_card(const World& w, const std::string& playerId);
OJson analytics_team_card(const World& w, const std::string& team);

// --- B11 exports: leaders, the metric table, tidbit counts by director quality, the decision review.
OJson export_analytics(const World& w);

} // namespace fmgmt
