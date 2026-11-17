#pragma once

// Pick values follow class quality by tier (MG24M; Rob, mg23-market-changes.md section 5).
// Each draft class has a true level per tier (round 1 / rounds 2-3 / rounds 4-7); each team sees the truth
// or one step either side; a pick's trade value moves with the team's own view of its tier.

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

const std::vector<std::string>& tier_levels(const World& w); // barren .. elite
std::string tier_of_round(const World& w, int round);        // r1 | r23 | r47
// The class's true level per tier (computed from the prospects still in it; empty when it has none).
std::map<std::string, std::string> class_tier_truth(const World& w, int year);
// A team's view of a tier ("" = the public / pundits). Empty for a class 2+ drafts away or without a truth.
std::string class_tier_view(const World& w, const std::string& team, int year, const std::string& tier);
// The miss chance behind that view (0-1).
double class_tier_miss(const World& w, const std::string& team, int year);
// A pick's trade-value change from the team's view of its class tier (a fraction, e.g. +0.08).
double pick_class_adj(const World& w, const std::string& team, const DraftPick& pk);

} // namespace fmgmt
