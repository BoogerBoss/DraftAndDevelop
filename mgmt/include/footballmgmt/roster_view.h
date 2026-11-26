#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// #12 Part B (#39's roster scope): the cut-down table, daily waivers that stop when a scout flags a player, and the
// roster tabs with the counter strip. Headless: computed for any team and exported for the sample team.

// The cut-down table: every player with the staff's keep ranking (1 = keep first), whether the staff would cut him,
// whether he's on the bubble, practice-squad eligibility, the chance he's claimed on waivers (a likelihood word), and
// a cut's dead money and cap saving this season.
struct CutRow {
    std::string playerId, group, position;
    int keepRank = 0;
    bool suggestedCut = false, bubble = false, psEligible = false;
    double claimChance = 0;
    std::string claimWord;
    // #58 A2: the chance he comes back to your practice squad if he clears, and who might take him
    double comeBackChance = 0;
    std::string comeBackWord;
    std::vector<std::string> takers;
    Money deadMoney = 0, saving = 0;
};
std::vector<CutRow> cutdown_table(const World& w, const std::string& team);
// Player count by position group against the staff's recommended minimums (flagged when under).
struct CountRow { std::string group; int have = 0, minimum = 0; bool under = false; };
std::vector<CountRow> position_counts(const World& w, const std::string& team);

// Daily: each team's scouts flag waiver players worth a claim (read at or over its weakest at his group). For the
// user's team a flag is a stop with a to-do item (1-3 players and why), unless muted; headless they're logged.
void waiver_flags_daily(World& w);
std::string mute_waiver_stops(World& w, const std::string& team, int days); // days < 0: forever

// The counter strip: Active n/53, Practice squad n/16, Return designations used n/8, call-ups used.
struct CounterStrip { int active = 0, activeMax = 0, ps = 0, psMax = 0, returnsUsed = 0, returnsMax = 0, callUpsUsed = 0; };
CounterStrip counter_strip(const World& w, const std::string& team);

} // namespace fmgmt
