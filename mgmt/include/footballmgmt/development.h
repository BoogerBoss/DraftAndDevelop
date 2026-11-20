#pragma once

#include <array>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/player.h"
#include "footballmgmt/rng.h"

namespace fmgmt {

// Development (design Topic 2, 2b): every rating grows and declines every year from day one, per area
// (physical / technical / mental) with the player's 6 ages. Settings: data/players/development.json.

struct DevSettings {
    double naturalGrowth = 1.0, growthTaper = 12, unusedRatingGrowth = 0.3;
    std::array<double, 3> practiceGrowth{}, playingTimeGrowth{}, preEndDecline{}, postEndDecline{};
    double headroomFull = 6, plateauHold = 0.6;
    double softLimit = 3, softRate = 0.35, softCostExponent = 2.0, softFocusWeight = 1.0; // soft ceiling (MG18D)
    std::array<double, 3> cliffExtra{4.5, 2.2, 1.2}; // MG22A
    double cliffGrowth = 0.15;
    double postEndExponent = 1.25, practiceSlowsDecline = 0.35, outOfLeagueMultiplier = 2.5, missedSeasonMultiplier = 2.0;
    double workEthicWeight = 0.45, professionalismWeight = 0.25, coachabilityWeight = 0.5, coachingEffect = 0.35;
    double growthNoise = 0.35, declineNoise = 0.15;
    double proficiencyGainPerSeason = 8, proficiencyUnusedDecay = 2;
    double injuryLossPerSeverity = 1.2, injuryHealingProtection = 140, injuryPotentialShare = 0.5;
    std::vector<std::pair<int, double>> retirementByYears;   // years past regression -> chance
    double retireLowOverall = 58, retireLowMult = 2.2, retireHighOverall = 80, retireHighMult = 0.5, retireUnsignedMult = 2.5;
    int retireMaxAge = 44;
    double retireOutOfLeague = 0; // MG24T: a player who has played but sat unsigned all season leaves the league
    std::string guardrailRating = "acceleration";
    int guardrailStart = 99, guardrailStartAge = 21, guardrailCheckAge = 26, guardrailMin = 97;
};
DevSettings load_dev_settings(const DataDir& dir, const PlayerDefs& defs);

// What shaped a player's year (inputs to development).
struct DevInputs {
    double snapShare = 0;        // 0-1 share of his team's snaps at his position (playing time)
    double coaching = 0.5;       // 0-1 quality of the coaching he got (staff ratings; 0.5 = average)
    double environment = 0.5;    // 0-1 team culture / composition (placeholder until Topic 5)
    bool outOfLeague = false;    // unsigned all season
    double practiceFocus = 0;    // 0-1 individual practice focus on him (Topic 4, MG25); feeds the soft ceiling
    double practiceQuality = 1.0; // MG25: the season's practice x his part in it (all areas)
    // #22: practice by area (physical, technical, mental) and per rating (a multiplier on each rating's share of
    // the practice / playing part, renormalised to average 1 over the ratings his role uses); from practice_growth()
    std::array<double, 3> practiceArea{1.0, 1.0, 1.0};
    std::vector<double> practiceEmphasis;
    double physicalGrowth = 1.0;  // #32: season wear's multiplier on physical growth
    bool missedSeason = false;   // lost the season to injury
};

struct DevYear {
    int overallBefore = 0, overallAfter = 0;
    std::array<double, 3> areaBefore{}, areaAfter{};
    // MG24T talent flow: the year's parts in approximate overall points (area amounts x his role's area weights)
    double natural = 0, invested = 0, soft = 0, decline = 0, cliff = 0;
};

// One offseason of development (does not change age; the caller ages the player afterwards).
DevYear develop_one_year(const PlayerDefs& d, const DevSettings& s, Player& p, const DevInputs& in, Rng& rng);

// Injury regression hook (design 2b; #33 until the progression rebuild): permanent loss on an injury type's
// primary ratings (full) and secondary (half); ratings his role doesn't use x roleUnused; the hidden potential
// loses potentialShare of the per-rating loss. severity 1-99. Returns the total rating points lost. The cliff
// rule lives in health (inflict_injury: Severe / Major, a chance).
double apply_injury(const PlayerDefs& d, const DevSettings& s, Player& p, const std::vector<int>& primary, const std::vector<int>& secondary, int severity, double roleUnused = 0.3);
// MG24T: a generated veteran's ratings already reflect his age. Lifts his ratings by the decline the
// development model gives from `fromAge` to his age, then runs those years, so he keeps about the same
// overall with an aged shape (physical down, technical / mental held). Returns the overall at fromAge.
int pre_age_veteran(const PlayerDefs& d, const DevSettings& s, Player& p, int fromAge, double snapShare, std::uint64_t seed);

// Chance this player retires this offseason (design #13, D5: age, decline, being unsigned, ...).
double retirement_chance(const PlayerDefs& d, const DevSettings& s, const Player& p, bool unsigned_);

// The early-decline guardrail player (99 acceleration rookie WR) developed with ordinary inputs from
// guardrailStartAge to guardrailStartAge + years. Returns acceleration per age (index 0 = start age).
std::vector<double> guardrail_curve(const PlayerDefs& d, const DevSettings& s, int years, Rng& rng, Player* out = nullptr);

} // namespace fmgmt
