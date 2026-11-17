#pragma once

// Schemes, playbooks and the weekly game plan (Topic 4 A #1-#4, P7; MG24).
//
// Sim hooks (docs/handoffs/sim-integration-notes.md): the sim reads a team's GamePlan for substitutions
// (rotation per group) and asks recommend_play() for play calls / suggestions; until then the
// placeholder result reads game_plan_edge().

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Gives every team an offence (from its offensive coordinator), a defence and a coverage style (from its
// defensive coordinator) and builds its packages. Deterministic per seed and coordinator.
void assign_schemes(World& w);
// Sets one team's schemes (validated) and rebuilds its packages and role snap shares.
std::string set_team_schemes(World& w, const std::string& team, const std::string& offence, const std::string& defence, const std::string& coverage);
// The team's depth packages (its schemes applied), or the league defaults.
const std::vector<DepthPackage>& team_packages(const World& w, const std::string& team);
// His best grade at a role the team's schemes use (or his overall less the unused-group penalty).
double scheme_fit(const World& w, const std::string& team, const Player& p);

// The coordinators' suggested plan against `opponent` this week.
GamePlan suggest_game_plan(const World& w, const std::string& team, const std::string& opponent, int week);
// How predictable a team's recent plans are (0 = unreadable, 1 = an open book) over the read window.
double predictability(const World& w, const std::string& team);
// How well `reader` reads `team` this week: predictability x the reader's defensive coordinator's prep.
double tendency_read(const World& w, const std::string& reader, const std::string& team);
// Strength adjustment in the placeholder result from both plans (matchup edge, being read).
double game_plan_edge(const GamePlan& mine, const GamePlan& theirs, const World& w);
// Plans for this week's games, recorded on each team (called on game day before the results).
void make_game_plans(World& w, int week);

// In-game recommendation hook: a play from the team's playbook for a situation, weighted by the plan
// (pass rate, play action, blitz rate). `side`: offence | defence.
struct PlaySituation {
    int down = 1, distance = 10, yardLine = 25, quarter = 1, scoreDiff = 0, secondsLeft = 900;
};
std::string situation_tag(const PlaySituation& s);
const Play* recommend_play(const World& w, const std::string& team, const std::string& side, const PlaySituation& s, Rng& rng);

} // namespace fmgmt
