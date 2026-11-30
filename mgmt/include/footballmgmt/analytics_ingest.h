#pragma once

// #14 Part B: the play layer's half of the analytics (footballmgmt_play; analytics.h is management's). One finished
// game's play records (fsim::PlayRecord, #14 A1) become counts in World::analytics: each player's and each team's
// season, the game logs, the splits, the expected values (B2's models), EPA, WAR's credit and the head coach's
// decision review. SimEngine::play calls it for every game, in schedule order, on the calling thread.

#include "footballmgmt/sim_bridge.h"

namespace fmgmt {

void analytics_ingest(World& w, const SimBoxScore& b);

// The EPA of each record of a game (0 for tries and records that don't count), the offence's point of view
// (a kickoff's: the kicking team's). Exposed for the tests and the fit tool.
std::vector<double> analytics_play_epa(const World& w, const std::vector<fsim::PlayRecord>& plays);

} // namespace fmgmt
