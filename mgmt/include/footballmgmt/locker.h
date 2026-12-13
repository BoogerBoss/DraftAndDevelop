#pragma once

// The locker room (Topic 5 B, S4, S4b, F1-F4; MG28): hierarchy tiers, one social group per player, team
// chemistry with pairings, buy-in, leaders taking sides, atmosphere, captains, troublemakers and trade
// requests. All of it feeds mood (MG27) and the placeholder result.

#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

void locker_form(World& w, const std::string& team);   // tiers, groups, captains (league year, cut-down)
// Your captains (the staff pop-up, Rob 2026-12-12: held, the head coach names none): up to captains.count on your 53
std::string name_captains(World& w, const std::string& team, const std::vector<std::string>& ids);
void locker_tiers(World& w, const std::string& team);  // tiers only (weekly)
void locker_week(World& w, const std::string& team);   // after a game: pull, troublemakers, trade requests, chemistry, buy-in, atmosphere
void locker_new_league_year(World& w);                 // turnover hits chemistry; groups re-form
void locker_cutdown(World& w);                         // groups re-form, turnover, team bonding
double chemistry_strength(const World& w, const std::string& team); // placeholder result: chemistry + pairings
double player_opinion(const World& w, const std::string& team, const Player& p); // of the GM and head coach
std::string tier_of(const World& w, const std::string& team, const std::string& playerId);
int group_of(const World& w, const std::string& team, const std::string& playerId); // -1 = a loner

} // namespace fmgmt
