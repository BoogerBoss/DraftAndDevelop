#pragma once

// #78 facilities (group 9 M4): four groups (Stadium, Training facilities, Player amenities, Player services), each
// with sub-facilities ("parts") of their own level 1-5, shown as words (Outdated ... State of the art) with an arrow.
// Projects go one step at a time (dearer and longer each step), are paid from the owner's Facilities area (#49) over
// the build and work at the old level while built; renovating resets the ageing clock; a part loses a step every
// `ageYears` without one. Upkeep is committed first at the new league year. Data: data/facilities/facilities.json.
// #106: a big upgrade's opening makes the league news (the ribbon cutting; a groundbreaking line for a big stadium
// project), at most `ribbon.perSeason` a season, yours always. #104: stadium parts take no projects while a new
// stadium is built (stadium.h); it re-rolls them on opening.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// A new league (or a league from before #78): each part starts at the level of the old type it came from, else in
// the start range (stadium parts lean with the market); the first year's upkeep is committed.
void init_facilities(World& w);
// The new league year, before the owner's letter: ageing, then every part's upkeep committed (so the letter's
// Facilities floor covers it).
void facilities_year_start(World& w);
// After the letter: the AI's renovations and upgrades (F7), by owner and plan, asking the owner when short.
void facilities_new_league_year(World& w);
// Daily: projects paid day by day; finished builds take their new level.
void facilities_daily(World& w);

// A part's level (1-5; 3 for an unknown part).
int facility_part_level(const World& w, const std::string& team, const std::string& part);
// The sum over every part of an effect `key` (e.g. "injury", or "fans" with `sub` "family"): size x steps[level-1].
double facility_value(const World& w, const std::string& team, const std::string& key, const std::string& sub = "");
// The five effects from before #78, read the old way (training / medical: an addition; film / strength: a
// multiplier; amenities: free-agent pull), now from the part each one became.
double facility_effect(const World& w, const std::string& team, const std::string& type);

// A project's price and time: an upgrade one step up, or a renovation. `thisYearM` is what falls in this league year.
struct FacilityQuote {
    bool ok = false;
    std::string why;      // why not, when !ok
    double costM = 0, thisYearM = 0;
    int weeks = 0;
};
FacilityQuote facility_quote(const World& w, const std::string& team, const std::string& part, bool renovate);
// Start a project ("" = started). Your club's needs free Facilities money for this year's share; an AI club makes room
// and asks its owner first.
std::string facility_upgrade(World& w, const std::string& team, const std::string& part);
std::string facility_renovate(World& w, const std::string& team, const std::string& part);
// Before #78 any level could be bought: now only the next step (an upgrade).
std::string buy_facility_level(World& w, const std::string& team, const std::string& part, int level);

// Committed this league year (spent so far + projects still due before it ends) and in a later league year.
double facilities_committed_m(const World& w, const std::string& team);
double facilities_due_in_m(const World& w, const std::string& team, int season);

// Words, arrows, ranks, projects and upkeep for the UI (F2, F6).
std::string facility_word(const World& w, int level);
int facilities_rank(const World& w, const std::string& team, const std::string& part = ""); // 1 = best ("" = overall)
Json facilities_view(const World& w, const std::string& team);

} // namespace fmgmt
