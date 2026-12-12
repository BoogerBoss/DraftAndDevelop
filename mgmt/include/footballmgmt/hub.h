#pragma once

// The data hub's reads (#14 Part C, docs/handoffs/analytics-hub-brief.md C1-C4): what the hub screens show, from the
// analytics store (analytics_types.h) and the catalogue. Read-only over the World; the UI draws it.
//
//   C2 Stats    - seasons, career lines, records, a team's game log and splits (the store's own rows)
//   C3 Advanced - a season's ranking (any stored season), the card blocks, a leaderboard for any metric, the tidbits
//                 the viewer may see (his director's reports and the writer's public ones; never another club's)
//   C4 Filling in - the season the hub opens on: last season's until this one has its second week in

#include <string>
#include <vector>

#include "footballmgmt/analytics.h"

namespace fmgmt {

class World;

// Seasons with analytics, newest first.
std::vector<int> hub_seasons(const World& w);
// Games the median team has played in `season` (0 when the season has none).
int hub_games_in(const World& w, int season);
// C4: the season the hub opens on. This season once its teams have played kHubOpenGames games; before that (week 1,
// the offseason after the league year turns) last season's, when there is one.
constexpr int kHubOpenGames = 2;
int hub_default_season(const World& w);

// C3: a season's ranking. The latest week's (World::analytics.now) for its season, computed for any other.
AnPercentiles hub_percentiles(const World& w, int season);

// The card block a metric goes in. Players: Style | Efficiency | Value | Small sample; teams: Efficiency |
// Tendencies | Luck | Coaching (small samples stay in their block, greyed). Mirrors analytics_player_card / team card.
std::string hub_block(const MetricDef& m, bool qualified);
const std::vector<std::string>& hub_player_blocks();
const std::vector<std::string>& hub_team_blocks();

// One row of a leaderboard.
struct HubRow {
    std::string id;    // player id, or "team:XXX"
    std::string team;  // his team that season (the team itself for a team)
    std::string group; // his position group (QB ... P; "team")
    double value = 0, sample = 0;
    float pct = -1;    // -1: below the sample threshold (greyed, unranked)
    int rank = 0, of = 0;
    bool qualified = false;
};
// A metric's leaderboard in `P` (a season's ranking): qualified rows by rank (best first; style metrics highest first),
// then, with `unqualified`, the rest by sample. `group` "" = every group the metric ranks.
std::vector<HubRow> hub_leaderboard(const World& w, const AnPercentiles& P, const MetricDef& m, int season,
                                    const std::string& group, bool unqualified);

// C2: a player's counts over every stored season (the career line) and the seasons he has.
PCounts hub_career(const World& w, const std::string& playerId);
std::vector<int> hub_player_seasons(const World& w, const std::string& playerId);

// C2: records. A season's best (every stored season, playoffs included) and a single game's best (the games whose
// logs are kept: this season and last), for the box-score counts that make records.
struct HubRecord {
    std::string stat;            // "Passing yards"
    bool game = false;           // single game (else a season)
    std::string playerId, team;
    int season = 0, week = 0;    // week: a single game's (0 = the playoffs)
    std::string opp;             // a single game's opponent
    double value = 0;
};
std::vector<HubRecord> hub_records(const World& w, bool game, const std::string& team = "");

// C3: the tidbits `viewer` may see, newest first: his own director's (opponent, practice) and the writer's public
// ones. Filters ("" = any): the subject's team, the subject (a player id or "team:XXX"), the tag.
std::vector<const Tidbit*> hub_tidbits(const World& w, const std::string& viewer, const std::string& subjectTeam = "",
                                       const std::string& subject = "", const std::string& tag = "");
// C5: a report's latest tidbits - `viewer`'s director's `where` ("opponent" | "practice") reports, the newest week
// that has any (on `subjectTeam` when given). `week` (out): that report's week, 0 none.
std::vector<const Tidbit*> hub_report(const World& w, const std::string& viewer, const std::string& where,
                                      const std::string& subjectTeam, int* week = nullptr);

// C7: the searchable numbers - every catalogue metric (with its percentile) and the box-score season counts.
struct HubStat {
    std::string key;   // "m:<metric id>" | "c:<count name>"
    std::string name;  // "EPA per dropback" | "Passing yards"
    std::string group; // the metric's group | "Box score"
    bool metric = false, lowBetter = false;
};
const std::vector<HubStat>& hub_stats(const World& w);
// A player's value of `key` in `season` (a metric from `P`, that season's ranking, with its percentile; a count from
// his season line). False when he has none (no snaps, not in the metric's groups).
bool hub_stat_value(const World& w, const AnPercentiles& P, int season, const std::string& playerId, const std::string& key,
                    double& value, float& pct);
// A filter: `key` at least `min` (or at most, `atMost`) - or, for a metric, a percentile of at least `minPct`
// (>= 0; then a metric below its sample fails).
struct HubFilter {
    std::string key;
    double min = 0;
    bool atMost = false;
    float minPct = -1;
    bool on() const { return !key.empty(); }
};
bool hub_passes(const World& w, const AnPercentiles& P, int season, const std::string& playerId, const HubFilter& f);

// The subject's team for a tidbit ("team:XXX" -> XXX, a player -> his team now).
std::string hub_subject_team(const World& w, const std::string& subject);

} // namespace fmgmt
