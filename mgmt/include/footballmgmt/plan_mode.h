#pragma once

// #54 Plan mode (proposals/54-scenarios.md): try moves without making them, then act on them in one go.
//
// A plan is a list of pencilled moves for one team. Nothing happens to the league while it's pencilled: every view runs
// the moves through their normal paths (release, restructure, extend, trade, sign...) on a copy of the world, so the
// numbers are what would happen in the team's staff's view (A6: an offer's odds are the staff's estimate). The strip
// (A2) shows cap room this season and next, dead money this season, the roster count, groups under the staff's
// minimums and next year's projected comp picks, now -> planned. Make it real (A4) turns the lines into work in a
// sensible order: Me lines become queued deals on the to-do list, Delegate lines go to the GM, who works them within
// the delegation limits (#40 A11) and reports back; dated lines wait until their day. One current plan per team plus up
// to `maxSaved` named alternatives (A5). Settings: contracts/plan.json.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// A copy of the world for trying things: its own serial so no cache mixes it up with the real one. The copy reads the
// original's league and rules (World holds references to them), so it must not outlive `w`.
World plan_copy(const World& w);
// A copy you're done with: its cached projections and audits go, so they can't push out the live World's (a session's
// run would depend on the copies made before it)
void plan_copy_done(const World& c);

// The moves a plan line can hold (A3's toggle): your players keep | extend | rework | restructure | cut | june1_cut |
// trade_away | let_walk | tag; others sign | trade_for | claim | draft.
bool plan_move_known(const std::string& kind);
// Apply one move to `w` through its normal path. "" when done, else why not (the line's flag).
std::string apply_plan_move(World& w, const std::string& team, const World::PlanMove& m);

// The strip's values for a team (A2).
struct PlanStrip {
    Money roomNow = 0, roomNext = 0, deadNow = 0;
    int rosterCount = 0;
    std::vector<std::string> shortGroups;        // groups under the staff's minimums
    std::vector<std::string> compPicks;          // "4th for <id>" (cancelled ones as "cancelled: 4th for <id>")
};
PlanStrip plan_strip(const World& w, const std::string& team);

// The Plan list (A3): one line per move with its cap effect (this season and next, in order: each line's change on top
// of the lines before it), the odds the other side agrees (a likelihood word; moves of your own are certain) and
// whether it's still possible (the reason when not).
struct PlanLine {
    World::PlanMove move;
    Money capNow = 0, capNext = 0;  // the change in the team's cap used (negative frees room)
    double odds = 1;
    std::string oddsWord;
    bool possible = true;
    std::string flag;               // why it's no longer possible
    std::string compNote;           // "signing X cancels the 4th for Y"
};
struct PlanView {
    PlanStrip now, planned;
    std::vector<PlanLine> lines;
};
PlanView plan_view(const World& w, const World::Plan& plan);
// The strip if `extra` were added (A2's preview before pencilling).
PlanStrip plan_preview(const World& w, const World::Plan& plan, const World::PlanMove& extra);
// The staff's estimate of the other side agreeing (0-1): a signing or extension against his ask, a trade by the other
// team's own value, a claim by waiver order, a draft pick by whether he lasts to the team's pick.
double plan_odds(const World& w, const std::string& team, const World::PlanMove& m);

// Editing (headless; the UI calls these). Each returns "" or why not.
World::Plan& current_plan(World& w, const std::string& team);
std::string pencil(World& w, const std::string& team, World::PlanMove m); // replaces any line for the same player
std::string unpencil(World& w, const std::string& team, const std::string& playerId);
std::string save_plan(World& w, const std::string& team, const std::string& name);  // A5: up to maxSaved alternatives
std::string load_plan(World& w, const std::string& team, const std::string& name);
void delegate_all(World& w, const std::string& team);

// A4 Make it real: the lines in order (restructures and cuts first, then extensions, trades, claims, signings, the
// draft); returns the reports (one per line). The plan empties and Plan mode switches off.
std::vector<World::PlanReport> make_plan_real(World& w, const std::string& team);
// Daily: dated delegated lines whose day has come are worked; Me lines due today stay on the to-do list, marked due.
void plan_daily(World& w);
// The order a line runs in (lower first).
int plan_order(const std::string& kind);

// Soak (#54 checks). At the league year, just before the comp picks are awarded: each team's projection as the plan
// shows it (the league year opens on the year's first day, so this is the last state before the award).
void plan_comp_forecast(World& w);
// After the comp picks are awarded: that forecast against what was awarded.
void plan_comp_check(World& w);
// Plan vs reality on copies (the league is untouched): a team's own-contract moves pencilled, then made real by its
// delegated GM; the planned cap must match exactly. Counts in World::planChecks / planCapMismatch.
void plan_soak_probe(World& w, const std::string& team);

} // namespace fmgmt
