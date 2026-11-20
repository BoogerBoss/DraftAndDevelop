#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballmgmt/fog.h"
#include "footballmgmt/leaguegen.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

class World;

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
    // #28: own players' reader by team and side (offence | defence | special): the practice-reports duty holder's
    // effective skills. Absent: the side's coordinator (one reader per side; no head-coach share).
    const std::map<std::string, std::map<std::string, ScoutSkills>>* ownReaders = nullptr;
    // #33 9: prospects with an injury or a history get the lowest certainty (% scouted x lowCertaintyMult).
    const std::set<std::string>* lowCertainty = nullptr;
    double lowCertaintyMult = 0.7;
    // FS2: a franchise's stored knowledge (three tracks per team per player, own-player seasonal bands). Without it
    // (the one-season export), every team starts from the public floors and own players are read exactly.
    const World* world = nullptr;
};

TeamKnowledge build_team_knowledge(const ScoutingInputs& in, const std::string& teamId, bool full);

// The public football floor of a prospect from his consensus rank, without a franchise (#25 section 4, #36 section 4).
double prospect_base_pct(const FogSettings& fs, const PlayerDefs& pd, const GeneratorData& gen, const Player& p, int consensusRank = 0);

} // namespace fmgmt
