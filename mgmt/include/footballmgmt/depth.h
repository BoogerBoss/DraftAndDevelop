#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Depth chart by position and formation package, and public player tags (Topic 3 #2, #4 / R2, MG17).

// Staff grade of a player in a role as this team's coaches see it (truth + coach noise).
double staff_grade(const World& w, const std::string& team, const Player& p, const std::string& role, const std::string& side);
// Rebuilds a team's chart: tag promises first, then overrides, then the staff's best healthy players.
void build_depth_chart(World& w, const std::string& team);
void build_all_depth_charts(World& w);
// The user's override: put `playerId` at the top of `package/slot`. Breaking a "start" promise this way
// is allowed but logged ("tag_broken"). Returns "" or the reason it isn't allowed.
std::string set_depth_override(World& w, const std::string& team, const std::string& package, const std::string& slot, const std::string& playerId);
std::string clear_depth_override(World& w, const std::string& team, const std::string& package, const std::string& slot);

// Expected share of offensive / defensive snaps per player (0-1) from the chart (packages x rotation);
// special-teams roles count separately.
// #26 section 5: snaps per role, estimated from the depth chart (each package slot names a role) x package share.
std::map<std::string, std::map<std::string, double>> role_snap_shares(const World& w, const std::string& team);
std::map<std::string, double> snap_shares(const World& w, const std::string& team);
// Team strength for placeholder results from the chart: package-weighted starter grades (truth) - 75.
double chart_strength(const World& w, const std::string& team);

// --- tags (always public)
std::string set_tag(World& w, const std::string& team, const std::string& playerId, const std::string& tag); // "" tag removes it
const std::string& tag_of(const World& w, const std::string& playerId);
// How a team thinking about a trade reacts to a player's public tag: ask multiplier and how often it calls.
struct TagReaction {
    double ask = 1.0, offerRate = 1.0;
};
TagReaction tag_reaction(const World& w, const std::string& playerId);
// AI tagging for every team (start of camp): franchise player, day-1 starters, developing, veteran leader, for sale.
void ai_assign_tags(World& w);

} // namespace fmgmt
