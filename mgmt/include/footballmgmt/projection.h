#pragma once

// The projection engine (#11 section 1; AV1): each team's estimate of each player's role overall for the next four
// seasons, from ITS OWN view (knowledge.h beliefs, never the truth): start from today's belief, add growth toward the
// believed potential on the position's public age curve, take off the expected decline, widen the band each season
// ahead, mark the games he is expected to miss and who controls him each season. One engine for #9's values (r_y),
// #10's needs list and (later) your own planner. Cached per team, player and week. Settings: ai/valuation.json
// `projection`.

#include <array>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct SeasonProjection {
    int season = 0;
    int age = 0;
    double median = 0;  // projected role overall (the team's plain read)
    double sd = 0;      // how unsure (one sd, overall points), wider each season ahead
    double games = 1.0; // the share of the season he is expected to be available (injuries)
    // who holds him: contract | option | erfa | rfa | ufa (after his deal) | none (not under contract: a free agent)
    std::string control;
    double keep = 1.0;  // the chance he is still the team's that season (1 under contract)
    Money capHit = 0;   // his cap hit that season while under contract (0 after it ends)
    double at(double q) const; // the read at quantile q of the band
};

struct Projection {
    std::string team, playerId;
    std::vector<SeasonProjection> seasons; // Y1..Y4: Y1 = this league year's season
};

// The first season of the horizon (Y1): this league year's season (the rest of it in season, else the coming one).
int horizon_first_season(const World& w);
// A team's projection of a player (cached for the day; a move, a new contract or an injury refreshes it).
const Projection& project(const World& w, const std::string& team, const Player& p);
// A copy's projections dropped when it goes (a pop-up's preview): the cache keeps up to 8 Worlds and evicts the oldest,
// so a copy's leftovers would decide when the live World's own are rebuilt
void projection_forget(std::uint64_t serial);

// The projected depth chart (#11 section 2, the engine only): for each season of the horizon and each position group,
// the players the team expects to hold (keep >= minKeep), best projected first, with their projected overall.
struct ProjectedDepth {
    struct Slot { std::string playerId; double overall = 0, keep = 1, games = 1; };
    std::vector<std::map<std::string, std::vector<Slot>>> seasons; // [y][group]
};
ProjectedDepth project_depth(const World& w, const std::string& team, double minKeep = 0.5);

} // namespace fmgmt
