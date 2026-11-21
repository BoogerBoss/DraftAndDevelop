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
// Progression soak (#2 sections 5, 8, 11): the class just drafted (rookies by round band, outcome shares, rare
// ratings, labels, body limits), kept in w.classReports. Called at the end of the draft.
void record_class_report(World& w, int year);
// FS10 (#25, #36 soak checks): the coming class's coverage, track %s and notes on draft day (before round 1); own
// players' bands at week 4, week 9 and season end ("week4" | "week9" | "seasonEnd"); the belief error at camp opening.
void record_fog_draft(World& w);
void record_fog_week(World& w, const std::string& when);
void record_fog_reopen(World& w);
// Answers (Rob's soak check, #9 section 3): claims and trades a season and how often the player claimed or traded for
// is worse than the acquiring team's read, overall and by the bottom, middle and top fifth of the GMs' aggressive scale.
Json acquisition_report(const World& w);
// Called as a player retires (before he is removed).
void record_retirement(World& w, const Player& p);

struct SoakCheck {
    std::string group, check, target, verdict; // verdict: ok | watch (outside the target) | FAIL
    double value = 0, okMin = 0, okMax = 0, failMin = -1e18, failMax = 1e18;
};
// Checks read at equilibrium (MG24T): the last `window` snapshots (all of them if window <= 0 or fewer
// exist), plus trend checks: mean age and mean overall must move less than about 0.1 a season.
std::vector<SoakCheck> franchise_sanity(const World& w, int window = 5);
// MG24M market report: free-agent prices by position (last `lastSeasons` seasons pooled, and per season,
// with the market model's own value), stars (85+) reaching free agency, veterans 30+ signing by phase.
Json market_report(const World& w, int lastSeasons = 5);

} // namespace fmgmt
