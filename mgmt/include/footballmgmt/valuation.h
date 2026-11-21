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

} // namespace fmgmt
