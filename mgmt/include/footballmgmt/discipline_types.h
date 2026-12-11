#pragma once

// #107 Team discipline: the state the World keeps (discipline.h has the rules; data locker/discipline.json).

#include <array>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/contract_types.h"

namespace fmgmt {

// One cell of the code: a fine and a benching (quarters 0-3, whole games 0+). Quarters are recorded and felt, but not
// served on the field yet (that needs the sim hook, #107 point 6); whole games are served through the depth chart.
struct CodeCell {
    Money fine = 0;
    int quarters = 0, games = 0;
    bool operator==(const CodeCell& o) const { return fine == o.fine && quarters == o.quarters && games == o.games; }
    bool operator!=(const CodeCell& o) const { return !(*this == o); }
};

// The code's line for one infraction: 1st, 2nd and 3rd+ offence this season. A per-day row (the conditioning test)
// charges its 1st cell's fine for every day until passed.
struct CodeRow {
    std::array<CodeCell, 3> cells{};
};

// A team's code of conduct for one season: written at the new league year, announced at camp, then fixed (Q6).
struct TeamCode {
    int season = 0;
    bool announced = false;
    std::string author = "head_coach";  // head_coach | you
    std::string social = "careful";     // the social media line: open | careful | locked
    std::map<std::string, CodeRow> rows; // infraction id -> its line
};

// One infraction and how it was handled.
struct DisciplineCase {
    int id = 0, day = 0, season = 0;
    std::string team, playerId, kind, detail;
    int offence = 1;            // his nth of this kind this season
    int days = 0;               // a per-day row: the days it ran
    CodeCell code;              // what the code says
    CodeCell advice;            // the head coach's call (what he'd do, or did)
    CodeCell decided;           // what was done
    std::string reason;         // an adjustment's reason id ("" = none)
    bool reasonFits = false;    // the game's check of that reason
    bool familyMatter = false;  // hidden: a family matter is true here (the reason "a family matter" fits)
    std::string by;             // code | you | head_coach (who decided)
    std::string tier;           // his standing tier when it happened (leader | voice | core | low)
    bool starter = false;
    bool open = false;          // waiting for you (a decision card)
    std::string doubleStandard; // "" | favouritism | scapegoating (what this decision was read as)
};

// A line of a player's history (follows him between teams).
struct DisciplineMark {
    int season = 0;
    std::string team, kind;
    Money fine = 0;
    int quarters = 0, games = 0;
};

// Soak tallies (running totals; the soak differences them).
struct DisciplineSoak {
    long long infractions = 0, lowProf = 0, starterBenchings = 0, benchings = 0, adjustedDown = 0, adjustedUp = 0, doubleStandards = 0;
    long long teamSeasons = 0;
    long long followerSeasons = 0, patternSeasons = 0;
    double followerBuyIn = 0, patternBuyIn = 0; // summed buy-in change camp -> season end
};

struct DisciplineState {
    std::map<std::string, TeamCode> codes;                            // team -> this season's code
    std::vector<DisciplineCase> cases;                                // this season and last
    std::map<std::string, std::map<std::string, int>> counts;         // player -> infraction -> this season
    std::map<std::string, int> benchGames;                            // player -> whole games still to sit
    std::map<std::string, int> benchQuarters;                         // player -> quarters decided (not served: sim hook)
    std::map<std::string, std::vector<DisciplineMark>> history;       // player -> every season
    std::map<std::string, double> buyInAtCamp;                        // team -> team buy-in when the code was announced
    int nextCase = 1;
    DisciplineSoak soak;
};

} // namespace fmgmt
