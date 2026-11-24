#pragma once

// #81 In-season free agents and tryouts (docs/design/proposals/81-in-season-free-agents.md). Settings:
// data/roster/fa_pool.json (every number a placeholder).
//   A1 the pool through the season: unsigned players get rusty week by week (the veteran's falling ask and unsigned
//      veterans retiring were already built: negotiation.cpp veteran_anchor, franchise.cpp unsigned_veterans_retire);
//   A2 tryouts: up to 4 free agents a team a week, no cost, setting the football % to 50 and never above it by
//      tryouts; his shape (rust) is exact on the day;
//   A3 shortlists with Managed by Me / Staff; the emergency list is a default Staff shortlist (about 2 a position group
//      by the team's own fogged value) and AI teams sign from it first;
//   A4 futures deals by value and need, from the team's practice squad and the pool, up to a limit; your team gets a
//      to-do with the staff's picks.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// ---- A3 shortlists
// The team's default list of a kind (free_agents | prospects | emergency), made on first use: emergency starts on Staff,
// the others on Me.
Shortlist& default_shortlist(World& w, const std::string& team, const std::string& kind);
const Shortlist* find_shortlist(const World& w, const std::string& team, const std::string& kind);
Shortlist* shortlist_by_id(World& w, int id);
// A list you make (on Me).
Shortlist& new_shortlist(World& w, const std::string& team, const std::string& name);
// "" or why not. Flipping to Me keeps everything and the staff stop touching it; back to Staff and they carry on.
std::string set_managed_by(World& w, int listId, const std::string& who);
std::string shortlist_add(World& w, int listId, const std::string& playerId);
std::string shortlist_remove(World& w, int listId, const std::string& playerId);
// A pinned player stays on a Staff list while he's available.
std::string shortlist_pin(World& w, int listId, const std::string& playerId, bool pinned);
// The staff's pass over every Staff-managed list of a team (Me lists are left alone).
void staff_keep_lists(World& w, const std::string& team);
// The emergency list's best available player at a group the team would sign now (null if none): what AI teams sign
// first when a group runs short.
Player* emergency_pick(World& w, const std::string& team, const std::string& group, double minValue);

// ---- A2 tryouts
// "" or why not: he's a free agent, the team has tryouts left this week. Sets his football % to the floor if below it
// (never above by a tryout), records his shape on the day and logs it.
std::string run_tryout(World& w, const std::string& team, const std::string& playerId);
int tryouts_left(const World& w, const std::string& team);
// The staff's picks for the week: the neediest groups first (injuries, groups below the minimum), from the emergency
// list then the pool, players the team knows least first.
std::vector<std::string> staff_tryout_picks(World& w, const std::string& team, int n);
// Your choice for this week's tryouts (the Monday recap); if you don't choose, the staff's picks run.
std::string choose_tryouts(World& w, const std::vector<std::string>& ids);

// ---- A1, A2, A3: the weekly pass (the Monday after each game): rust for unsigned players, tryouts, the staff's lists
void pool_week(World& w);
// At the cut-down: unsigned players start the season part rusty (they kept in shape on their own).
void pool_cutdown(World& w);

// ---- A4 futures
// The staff's futures picks for a team: own practice squad and the pool, by value and need, up to the limit.
std::vector<std::string> futures_picks(World& w, const std::string& team);
// Season's end: AI teams sign their picks; your team gets a to-do (the staff's picks stand if you don't answer, or at
// once when delegated). Practice-squad players not picked are released.
void futures_season_end(World& w);
// Your answer: the ids to sign (any of your practice squad or the pool, up to the limit). "" or why not.
std::string answer_futures(World& w, const std::vector<std::string>& ids);
// Daily: a futures to-do past its day takes the staff's picks.
void futures_daily(World& w);

} // namespace fmgmt
