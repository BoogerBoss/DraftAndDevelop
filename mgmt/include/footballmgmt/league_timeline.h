#pragma once

// Group 10 M1: the league timeline and rules by season.
// - One timeline of dated league events in the save (#18 section 10): cap projection and cap day, the annual
//   meeting, Black Monday, rule changes with the season they take effect, and later (M2-M6) TV deals, proposals and
//   votes, rebrand unveilings and spring-league dates.
// - Rules by season: the league's rules as it began plus dated changes. A change waits until its season's new
//   league year, then applies as a patch over the rules (the same deep merge as a preset's "extends"); the schedule
//   that season is built from the new rules.
// - Which rules the game engine reads (the hand-off in sim_bridge.cpp): only those can be put to a vote (#18 s5).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Adds an event to the timeline on today's date (season -1 = this league year).
void league_event(World& w, const std::string& kind, const std::string& text, const Json& data = Json::object(), int season = -1);
// Events of one league year (-1 = all) and kind ("" = all), in date order.
std::vector<const LeagueEvent*> league_events(const World& w, int season = -1, const std::string& kind = "");

// Schedules a rule change taking effect in `effectiveSeason` (a later league year than this one). `patch` has a
// preset's shape, e.g. {"kicking": {"kickoffTouchbackYardLine": 30}}. Returns "" or why not: an unknown setting,
// rules that don't validate, too many games (at most 20), a season not in the future. Logged on the timeline.
std::string schedule_rule_change(World& w, int effectiveSeason, const Json& patch, const std::string& why);
// The new league year `season`: the changes due take effect (before the schedule is made). Logged with what changed.
void rules_new_league_year(World& w, int season);
// The rules in force in a season (the league's first rules plus every change up to it).
Rules rules_for_season(const World& w, int season);
// Changes waiting for a later season (effective season -> the patch).
const std::map<int, Json>& pending_rule_changes(const World& w);

// Calendar days with a league event (year.json): december_projection, cap_day, annual_meeting.
void timeline_calendar_event(World& w, const std::string& eventId);

// A rule the game engine reads, by its path in the rules ("timing.quarterMinutes", "penalties.false_start.yards").
struct EngineRule {
    std::string key;      // the path in the rules
    bool read = false;    // the engine reads it (votable)
    std::string note;     // what it does in the engine, or why it isn't read
};
const std::vector<EngineRule>& engine_rules();
bool rule_votable(const std::string& key);

// The timeline and the rules history for the export.
Json timeline_view(const World& w);

} // namespace fmgmt
