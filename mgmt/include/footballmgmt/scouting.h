#pragma once

#include <string>
#include <vector>

#include "footballmgmt/fog.h"
#include "footballmgmt/leaguegen.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

// Scouting for a season (design Topic 2 F1, F11, F12; Topic 3 #8): every scout gets assignments (weeks
// on players), and each team's knowledge is built from them: draft prospects from scouting,
// own players from practice reports, other teams' players from pro scouts.

struct ScoutAssignment {
    std::string scoutId, teamId, playerId;
    int weeks = 1;
};

std::vector<ScoutAssignment> make_assignments(const LeagueState& st, const StaffDefs& sd, const std::vector<BoardEntry>& publicBoard, std::uint64_t seed);

struct TeamKnowledge {
    std::string teamId;
    bool full = false;                       // per-rating detail (letters / bands / notes)
    std::vector<PlayerKnowledge> players;    // sorted by player id
    std::vector<BoardEntry> directorBoard;   // the director of player personnel's board
};

struct ScoutingInputs {
    const LeagueState* state = nullptr;
    const StaffDefs* staffDefs = nullptr;
    const FogSettings* fog = nullptr;
    const PlayerDefs* playerDefs = nullptr;
    const GeneratorData* gen = nullptr;
    const std::vector<ScoutAssignment>* assignments = nullptr;
    const std::vector<BoardEntry>* publicBoard = nullptr;
    int extraProsFull = 60; // other teams' starters a full-detail team also has a file on (tape)
};

TeamKnowledge build_team_knowledge(const ScoutingInputs& in, const std::string& teamId, bool full);

// The % a team has scouted a prospect before / after its scouts' weeks (exposed for reports and tests).
double prospect_base_pct(const FogSettings& fs, const PlayerDefs& pd, const GeneratorData& gen, const Player& p);

} // namespace fmgmt
