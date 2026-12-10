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

// One continuous chart (Rob 2026-12-07). Every chart exists from league creation. A head coach's chart (AI clubs, and
// yours when you hand it over) follows every move (depth_daily). Your chart (TeamDepth::owned) is kept as you set it:
// a player who leaves the team leaves a blank spot, a hole, until you fill it or hand the chart to the head coach.
// On a game day the head coach covers the holes and the injured for that game only (GameDayCharts), from your order.
struct GameDayCharts {
    explicit GameDayCharts(World& w);
    ~GameDayCharts();
    GameDayCharts(const GameDayCharts&) = delete;
    GameDayCharts& operator=(const GameDayCharts&) = delete;
    World& w;
    bool active = false;
    std::map<std::string, TeamDepth> kept;
};
// Starting spots (rank 0) with no one, as package/slot pairs.
std::vector<std::pair<std::string, std::string>> depth_holes(const World& w, const std::string& team);
// Your chart: put a player at `rank` of a slot (the one there moves down), or blank a spot.
std::string depth_place(World& w, const std::string& team, const std::string& package, const std::string& slot, int rank, const std::string& playerId);
std::string depth_blank(World& w, const std::string& team, const std::string& package, const std::string& slot, int rank);
// Hand the chart to the head coach (he rebuilds it now and keeps it) or take it back (it's yours as it stands).
void depth_delegate(World& w, const std::string& team, bool toHeadCoach);
// Daily: head coaches' charts rebuilt when the roster or playbook changed (not health); yours loses players who left.
void depth_daily(World& w);

// #12 roster management (proposals/12-saved-depth-charts.md; data roster/charts.json).
// A pin at any rank (Locked or Set, with a length; "across" for the role in every package). Staff keep pins; an
// unavailable pinned player waits in his spot (the chart the sim reads skips him and everyone below moves up) and takes
// his number back when available; a pin ends when he leaves the team, can't play the role, the package is dropped or
// its length runs out (an FYI note and a log line).
std::string set_depth_pin(World& w, const std::string& team, const DepthPin& pin);
std::string clear_depth_pin(World& w, const std::string& team, const std::string& package, const std::string& slot, int rank = -1); // -1: every rank
void migrate_depth_overrides(TeamDepth& td);
void prune_pins(World& w, const std::string& team);
void delegated_overwrite(World& w, const std::string& team); // delegated staff drop Set pins (Locked stay)
// Saved charts (up to 12; scopes team / offence / defence / special) and their triggers, checked before each game.
std::string save_depth_chart(World& w, const std::string& team, const SavedChart& chart);
std::string apply_depth_chart(World& w, const std::string& team, const std::string& name, bool byTrigger = false);
std::string delete_depth_chart(World& w, const std::string& team, const std::string& name);
void head_coach_sets_chart(World& w, const std::string& team); // "Head coach sets chart": a clean slate
// 5b snap limit tags: full | 75 | half | situational ("" clears); the share of his snaps he may play.
std::string set_snap_limit(World& w, const std::string& team, const std::string& playerId, const std::string& tag);
double snap_limit_share(const World& w, const std::string& team, const std::string& playerId);
// Before each game: saved-chart triggers (a promised starter's benching waits as a to-do), AI snap limits.
void depth_game_day(World& w, const std::string& gameType);

// Expected share of offensive / defensive snaps per player (0-1) from the chart (packages x rotation);
// special-teams roles count separately.
// #26 section 5: snaps per role, estimated from the depth chart (each package slot names a role) x package share.
std::map<std::string, std::map<std::string, double>> role_snap_shares(const World& w, const std::string& team);
std::map<std::string, double> snap_shares(const World& w, const std::string& team);
// While one is alive on this thread, snap_shares(w, team) for that World is worked out once a team and reused. Only for
// a stretch that reads the world and changes nothing it reads (a const World& rebuild): the answers are the same.
struct SnapSharesHold {
    explicit SnapSharesHold(const World& w);
    ~SnapSharesHold();
    SnapSharesHold(const SnapSharesHold&) = delete;
    SnapSharesHold& operator=(const SnapSharesHold&) = delete;
    bool owner;
    RosterHold rosters; // the same stretch: each team's roster list once
};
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
