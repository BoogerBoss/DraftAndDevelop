#pragma once

// #6 Locker-room upside and escalation (group 7 G6; docs/design/proposals/06-locker-room-escalation.md, the Refresh
// overrides; data locker/escalation.json).
//
// Happy players make good events (odds a week, lower for a team that just had one) and goodwill. Pressure (the
// storyteller's boiling point) breaks in three tiers against a personal threshold; a break vents the grievances behind
// it and cools his odds off (no fixed gaps). Causes gather players behind a demand (Pay him, Keep him, Keep the coach,
// Treat us right); one needs a Team leader or two Locker room voices behind it to reach an ultimatum, answered with
// Accept, Promise (#7) or Refuse. Holdouts climb to a public trade demand. AI teams answer by the same rules. Breaks
// don't move the Room by themselves: they add reasons (E7).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// A player's break threshold multiplier (ego) and the tier his pressure reaches ("" = none).
std::string break_tier(const World& w, const Player& p, double pressure);
// After a team's game week: good events, breaks, causes, the holdout ladder (pacing through the storyteller).
void escalation_week(World& w, const std::string& team, double styleMult);
// A cause's ultimatum answered (accept | promise | refuse); your team's are answered by the AI rule in headless runs.
void answer_cause(World& w, const std::string& team, const std::string& causeKey, const std::string& answer);
// The words for the Locker room screen: his pressure as the coaches read it (Settled, Frustrated, Close to speaking out).
std::string pressure_word(const World& w, const std::string& team, const Player& p);

} // namespace fmgmt
