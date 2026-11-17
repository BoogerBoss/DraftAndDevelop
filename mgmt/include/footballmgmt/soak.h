#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "footballmgmt/development.h"
#include "footballmgmt/leaguegen.h"
#include "footballmgmt/season.h"

namespace fmgmt {

// The 10-season development soak (milestone MG10, design P11 / Topic 8 #10 stat-sanity tests): a whole
// league lives through N seasons — placeholder games, playing time from depth charts, yearly
// development, aging, retirement, a placeholder draft and roster rebuilds — while a sample of players
// is tracked and league-wide numbers are checked against sane ranges.

struct SoakYear {
    int season = 0, age = 0;
    double overall = 0, physical = 0, technical = 0, mental = 0;
    int snaps = 0;
    bool retired = false;
    std::optional<double> acceleration; // the guardrail player only
};

struct SoakTracked {
    std::string playerId, name, group, developmentArchetype, startStatus;
    bool guardrail = false;
    std::vector<SoakYear> years;
};

struct SanityCheck {
    std::string check;
    double value = 0, min = 0, max = 0;
    bool pass = true;
};

struct SoakSeason {
    int season = 0;
    std::string champion;
    double meanOverall = 0, meanAge = 0;
    int players = 0, elite = 0, retirements = 0, drafted = 0, released = 0;
    int leftLeague = 0; // unsigned players who left the league (not real retirements; Rob 2026-11-17)
};

// Review numbers for Rob (MG15R): where the league ends up after the soak.
struct SpreadRow {
    std::string key; // position group, or season
    int n = 0;
    double p10 = 0, median = 0, p90 = 0, max = 0, mean = 0;
};
struct SoakReview {
    std::vector<SpreadRow> overallByGroup;     // active roster players at the end
    std::vector<SpreadRow> retirementAgeByGroup; // real retirements (players under contract) in the soak ("all" first)
    SpreadRow leftLeagueAge;                     // unsigned free agents who left the league
    std::vector<SpreadRow> peakAgeByGroup;     // tracked players followed 6+ seasons: age of their best overall
    std::vector<SpreadRow> draftClasses;       // per class (key = draft year): overall spread; mean = top-32 mean
    std::vector<int> draftClassHighPotential;  // per class: prospects with potential 85+
    std::map<std::string, int> tiebreakerSteps; // step id -> times it decided a division place or a seed
    int tiesDecided = 0;
};

struct SoakResult {
    std::vector<int> seasons;
    std::vector<SoakTracked> tracked;
    std::vector<SanityCheck> sanity;
    std::vector<SoakSeason> perSeason;
    SoakReview review;
};

// p10 / median / p90 / max / mean of a list (key set by the caller).
SpreadRow spread_of(const std::string& key, std::vector<double> v);

struct SoakOptions {
    int seasons = 10;
    int trackRosterSample = 120; // roster players tracked besides the first draft class
};

// Runs the soak on a copy of the league. Deterministic for the league's seed.
SoakResult run_soak(const DataDir& dir, LeagueState state, const PlayerDefs& defs, const GeneratorData& gen, const DevSettings& dev,
                    const SoakOptions& opt = {});

} // namespace fmgmt
