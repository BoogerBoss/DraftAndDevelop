#pragma once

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
};

struct SoakResult {
    std::vector<int> seasons;
    std::vector<SoakTracked> tracked;
    std::vector<SanityCheck> sanity;
    std::vector<SoakSeason> perSeason;
};

struct SoakOptions {
    int seasons = 10;
    int trackRosterSample = 120; // roster players tracked besides the first draft class
};

// Runs the soak on a copy of the league. Deterministic for the league's seed.
SoakResult run_soak(const DataDir& dir, LeagueState state, const PlayerDefs& defs, const GeneratorData& gen, const DevSettings& dev,
                    const SoakOptions& opt = {});

} // namespace fmgmt
