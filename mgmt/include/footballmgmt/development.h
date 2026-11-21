#pragma once

#include <array>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/player.h"
#include "footballmgmt/progression.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

// Development outside the weekly rating step (progression.h): position proficiency's weekly numbers (#26),
// retirement and the early-decline guardrail. Settings: data/players/development.json.

struct DevSettings {
    double profGamePerWeek = 1.0, profPracticePerWeek = 0.3, profPracticeCap = 90, profSlowAbove = 90, profSlowFactor = 0.5, profUnusedPerSeason = 2.0;
    std::vector<std::pair<int, double>> retirementByYears;   // years past regression -> chance
    double retireLowOverall = 58, retireLowMult = 2.2, retireHighOverall = 80, retireHighMult = 0.5, retireUnsignedMult = 2.5;
    double retireYoungHighAge = 27, retireYoungHighMult = 1.0; // a healthy young starter rarely walks away (early-cliff watch item)
    int retireMaxAge = 44;
    double retireOutOfLeague = 0; // MG24T: a player who has played but sat unsigned all season leaves the league
    std::string guardrailRating = "acceleration";
    int guardrailStart = 99, guardrailStartAge = 21, guardrailCheckAge = 26, guardrailMin = 97;
};
DevSettings load_dev_settings(const DataDir& dir, const PlayerDefs& defs);

// One week of position proficiency (#26 section 4): game snaps train the role he filled (past the practice cap),
// practice the role he is listed at (to the cap), unused roles fall toward their floors. `practiceValue` = his rep
// value under the week's plan x participation (0 = none); `gameShare` = his snap share in the week's game.
void proficiency_week(const PlayerDefs& d, const DevSettings& s, Player& p, const std::string& gameRole, double gameShare, double practiceValue, double weeks = 1.0);

// Chance this player retires this offseason (design #13, D5: age, decline, being unsigned, ...).
double retirement_chance(const PlayerDefs& d, const DevSettings& s, const Player& p, bool unsigned_);

// The early-decline guardrail player (99 acceleration rookie WR) developed with ordinary inputs from
// guardrailStartAge to guardrailStartAge + years. Returns acceleration per age (index 0 = start age).
std::vector<double> guardrail_curve(const PlayerDefs& d, const DevSettings& s, const ProgSettings& ps, int years, Player* out = nullptr);

} // namespace fmgmt
