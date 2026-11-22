#pragma once

// Player value (#9 sections 1-3; AV2): what a player is worth to a team, as contribution over the four seasons its
// GM cares about, from its own projection (projection.h) read at the GM's risk quantile, over the position's
// replacement level, less what he costs, counting each season only by the chance the team still has him. The GM's
// lean sets the horizon weights; this season's worth (games left x playoff odds) scales Y1. Settings:
// ai/valuation.json `value`.

#include <array>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// The GM's effective win-now lean (1-20): his win-now scale +/- the owner's time horizon (up to 2 points).
double effective_lean(const World& w, const std::string& team);
// The team's own estimate of its playoff odds (0-1) and the playoff games it expects (from its record so far and the
// strength it sees in its roster).
struct SeasonOutlook { double odds = 0.5, playoffGames = 0, gamesLeft = 0, fullSeason = 17, worth = 1.0; };
SeasonOutlook season_outlook(const World& w, const std::string& team);
// The horizon weights Y1..Y4 (sum 1): the table by effective lean, Y1 x this season's worth, the weight it loses
// shared over Y2-Y4 in their table proportions.
std::array<double, 4> horizon_weights(const World& w, const std::string& team);
// The convex value curve (trades.json playerValue): unit x growth^((r - pivot) / step).
double value_curve(const World& w, double r);
// The position's replacement level that season: the overall a team can get cheaply there (the league's rostered
// players at the group at the replacement rank; cached per day).
double replacement_level(const World& w, const std::string& group);

// The value and its parts (Why? lines, news reasons).
struct PlayerValue {
    double value = 0;                 // the total
    std::array<double, 4> bySeason{}; // weighted contribution per season (before cost)
    double cost = 0;                  // the contract term (negative = overpaid)
    double positionFactor = 1, roleFactor = 1;
};
// A player's value to `team` (its view): Sum_y w_y x keep_y x games_y x role x pos x (v(r_y) - v(rep)), r_y at the
// GM's quantile, x the contract's surplus factor. `asOwner` applies the owner's tag ask.
PlayerValue player_value(const World& w, const std::string& team, const Player& p, bool asOwner = false);
// The plain horizon read in overall points (World::value's base): Sum_y w_y x (keep_y x r_y at the quantile +
// (1 - keep_y) x the position's replacement level).
double horizon_overall(const World& w, const std::string& team, const Player& p);

// AV3 (#9 section 4): the team's value over the horizon for a set of players (its own view): per season and group the
// players sorted by contribution (keep x games x (v(r) - v(rep)) x pos x the contract's factor); starters count in
// full, the first backups as insurance (the chance the starter misses time), the rest a little. In season, a starting
// slot nobody can fill this season costs (only who the team can get now plays).
double roster_value(const World& w, const std::string& team, const std::vector<const Player*>& players);
// The team's players for roster_value (roster and reserve lists).
std::vector<const Player*> roster_of(const World& w, const std::string& team);
// A team's strength as `viewer` sees it for this roster (mean projected Y1 overall of the best starters per group).
double strength_seen(const World& w, const std::string& viewer, const std::vector<const Player*>& players);
// The league's mean and spread of strength (each team's own read of itself; cached per day).
std::pair<double, double> league_strength_mean_sd(const World& w);
// The expected chance of winning a game for a team with this strength (the logistic in value.outlook).
double win_share_from_strength(const World& w, double strength);
// The horizon factor for a pick (#9 section 5): the share of this GM's horizon weight in the seasons a player drafted
// in `draftYear` plays, against a balanced GM's (clamped; ai/valuation.json picks).
double pick_horizon_factor(const World& w, const std::string& team, int draftYear);
// Is he in the top `share` at his group in `team`'s view (its believed overall of every rostered player there)?
bool top_at_position(const World& w, const std::string& team, const Player& p, double share);

} // namespace fmgmt
