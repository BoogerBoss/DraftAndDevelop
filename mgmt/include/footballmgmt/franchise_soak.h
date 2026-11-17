#pragma once

// Long-run health of the franchise simulation (MG23 Topic 3 soak; MG33 full soak): one snapshot per
// season at week 1 (ages, rosters, cap, churn since the last one) and sanity checks against the targets
// in docs/research/position-aging.md section 3 and HANDOFF section 9.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Appends one snapshot to w.seasonSnapshots and updates every player's tracked peak. Called by the day
// loop on the first regular-season game day.
void take_season_snapshot(World& w);
// Called as a player retires (before he is removed).
void record_retirement(World& w, const Player& p);

struct SoakCheck {
    std::string group, check, target, verdict; // verdict: ok | watch (outside the target) | FAIL
    double value = 0, okMin = 0, okMax = 0, failMin = -1e18, failMax = 1e18;
};
// Checks over the snapshots after `warmup` seasons (the first ones still carry the generated league).
std::vector<SoakCheck> franchise_sanity(const World& w, int warmup = 3);

} // namespace fmgmt
