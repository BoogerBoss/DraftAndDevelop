#pragma once

// The commentary booth's knowledge of a managed game (#110 C3/C8): the teams' names, each player's name and
// background (rookie, years in the league, draft round, college, hometown, Pro Bowls, a contract year, a team he
// played for in the last three seasons, career touchdowns from the sim's box scores) and his reputation from what
// he has visibly done (#74 style stats: a deep thrower, a scrambler, a ball hawk), plus the season memory that keeps
// the booth from telling the same story about him every week (World::boothSaid). Public knowledge only: never true
// ratings, potentials, personality or hidden traits (fog, decision 24).
//
// Part of the play layer (footballmgmt_play): it links the sim and the commentary library.

#include "footballcall/booth.h"
#include "footballmgmt/sim_bridge.h"

namespace fmgmt {

// The booth for a prepared match (prepare_sim_match). `engine` (may be null) supplies career touchdowns from its
// box scores; without it they're unknown. The returned callbacks hold references to `w`: the World must outlive
// the booth's use of them.
fcall::BoothInfo booth_info(World& w, const SimMatch& m, const SimEngine* engine = nullptr);

// The same, taken now as a snapshot that never touches the World again (a game played on another thread: the 3D
// match). What the booth marks as said is queued in `said` ("player|topic") for apply_booth_said once the game is in.
fcall::BoothInfo booth_snapshot(World& w, const SimMatch& m, const SimEngine* engine, std::shared_ptr<std::vector<std::string>> said);
void apply_booth_said(World& w, const std::vector<std::string>& said);

} // namespace fmgmt
