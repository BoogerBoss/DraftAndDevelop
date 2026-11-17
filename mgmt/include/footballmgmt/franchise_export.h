#pragma once

#include <map>
#include <string>

#include "footballmgmt/franchise.h"

namespace fmgmt {

// JSON export of a franchise run (Topics 3-6) for the viewer: written next to the Topics 1-2 export
// as json/franchise*.json. Same contract rules: ordered keys, schemaVersion, byte-identical per seed.
// Each later milestone adds its own file (contracts, draft, free agency, ...).
struct FranchiseRun {
    std::string config;
    std::uint64_t seed = 0;
    int years = 0;
};

std::map<std::string, OJson> export_franchise(const World& w, const FranchiseRun& run);

// Compact player index entry used by every franchise file: [name, group, position, age, overall, team, status].
OJson person_row(const World& w, const Player& p);

} // namespace fmgmt
