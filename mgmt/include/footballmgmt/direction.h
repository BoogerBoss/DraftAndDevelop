#pragma once

// #80 Team direction (docs/design/proposals/80-team-direction.md; data ai/direction.json).
//
// Five directions (Win now, Contending, Retool, Rebuild, Blow it up). A direction is a label; under it only the horizon
// weights act: they replace the GM's win-now lean in #9's value (horizon_weights), so trades, free agency, cuts, the
// draft board and the cap planner all follow with no extra rules. The same word feeds the depth chart's Auto starts
// (young players), players' mood, the owner's and fans' patience for losing, and the deadline's buyers and sellers.
// You set yours any time (your staff suggest one); AI teams pick at the season review and the deadline, shown as the
// media's read (usually right).

#include <array>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

const std::vector<std::string>& direction_ids();               // win_now .. blow_it_up, in order
std::string direction_label(const World& w, const std::string& id);
bool is_direction(const World& w, const std::string& id);
// The direction's own horizon weights (this season .. 3 out), before the lean nudge and this season's worth.
std::array<double, 4> direction_weights(const World& w, const std::string& id);

struct DirectionSuggestion {
    std::string id;
    double score = 0;   // strength, age, lean and cap together (data pick)
    std::string reason; // one line: "an old roster near the top: all in while the window's open"
};
// What the staff (or an AI front office) would pick now. `deadline`: blend in this season's playoff odds.
DirectionSuggestion suggest_direction(const World& w, const std::string& team, bool deadline = false);

// Sets a team's direction (yours: any time). Records the history, the public news, players' mood on a declared
// Rebuild / Blow it up, the fans' hit on Blow it up, and the cost of flip-flopping. "" if it took, else why not.
std::string set_direction(World& w, const std::string& team, const std::string& id, const std::string& by = "you");
// The media's read of a team's direction (an AI team's real direction can differ: data readError).
std::string direction_read(const World& w, const std::string& team);

// AI teams pick: on their first day without one, at the season review and at the start of the deadline weeks.
void directions_daily(World& w);
void directions_season_review(World& w);

// Hooks
double direction_young_bonus(const World& w, const std::string& team, const Player& p); // depth chart Auto starts
double direction_loss_scale(const World& w, const std::string& team);                   // owner: the losing shortfall x this
double direction_fan_shield(const World& w, const std::string& team);                   // fans: falling satisfaction pace x this
bool direction_seller(const World& w, const std::string& team);                         // the deadline
bool direction_buyer(const World& w, const std::string& team);

} // namespace fmgmt
