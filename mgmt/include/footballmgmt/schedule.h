#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/league.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

// Regular-season schedule (design Topic 1 #3, #4, #13a; Q3).
// - Pro rotation formula when the alignment fits it (data/league/schedule.json "formula"): division
//   opponents twice, one own-conference division (3-year cycle), one other-conference division (4-year
//   cycle), and the same-place finishers of the two remaining own-conference divisions.
// - Otherwise a balanced generator: division opponents twice, the rest spread as evenly as possible.
// Then a seeded constraint solver places games in weeks: one game per team per week, the right number
// of byes inside the bye window, at most N byes a week, and no back-to-back transatlantic trips.

struct Game {
    std::string id;     // G001...
    int week = 0;       // 1-based
    std::string home, away;
    bool neutral = false;
    int travelKm = 0;   // the away team's one-way trip
    std::string travelTier;
    bool transatlantic = false;
    std::string kind;   // division | conference_rotation | interconference_rotation | same_place | balanced
    std::string site, siteName, siteRegion; // #18: an international game's neutral city (the home team hosts it)
};

struct Schedule {
    int season = 0;
    int weeks = 0;
    std::string method; // "rotation" or "balanced"
    std::vector<Game> games;                            // sorted by week, then home team's league order
    std::map<std::string, std::vector<int>> byes;       // team -> bye weeks (sorted)
    int solverAttempts = 0;
    long long solverIterations = 0;

    std::vector<const Game*> games_of(const std::string& team) const; // sorted by week
};

// lastFinish: team -> 1-based finish in its division last season (used by the same-place games). Empty
// means "no last season": a seeded random order is used.
Schedule make_schedule(const League& league, int season, const std::map<std::string, int>& lastFinish, Rng& rng);

// Independent check of every schedule rule. Returns the problems found (empty = all good).
std::vector<std::string> check_schedule(const League& league, const Schedule& s);

// True when the alignment and season length fit the rotation formula in the data.
bool rotation_formula_applies(const League& league);

} // namespace fmgmt
