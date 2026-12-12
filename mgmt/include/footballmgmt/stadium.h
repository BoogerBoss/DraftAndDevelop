#pragma once

// #104 new stadiums and relocation (proposal 104-stadium-and-season-tickets.md, approved 2026-12-01; rulebook 64).
// A new stadium: the owner dictates it (no say for you: not a goals talk or a budget ask); it arrives as his decision
// (a news story, a letter to you) with the build years (3-4). Odds each year from the stadium's age and facilities rank
// (#78), the owner's spending style and the market; rare (about one in the league every 2-3 seasons). The city deal is
// flavour in the news. During the build every budget area's ceiling (#49) is tighter by how much he is paying, and some
// owners add a money goal (#15); the team plays in the old stadium until it opens. On opening every stadium part (#78)
// rolls upward (how far by his spending and the market), capacity and maybe the roof change, the fans get a bump for
// the first seasons, and he may set a new budget style. Relocation: AI clubs only, rare and owner-driven, 3/4 of the
// owners at the annual meeting (#83); the club keeps its history; the new city's fans start fresh (mostly casual); a new
// stadium usually comes with it; the name may change (#23). Your owner never moves you; Commissioner mode can move any
// club, yours included, any time. Data: data/league/stadiums.json.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Each stadium's age at the save's start (business_init calls it; a no-op once set).
void stadium_init(World& w);
// The new league year (`season` the one starting), before the facilities' year and the owner's letter: last year's
// passed moves happen, due stadiums open, the owners' new builds are announced, money goals for builds, AI filings.
void stadium_new_league_year(World& w, int season);
// The annual meeting (league_timeline.cpp): the owners vote on this league year's relocation filings.
void stadium_annual_meeting(World& w);

// A new stadium is being built for the club (announced, not yet open).
bool stadium_building(const World& w, const std::string& team);
// #49: every budget area's ceiling during a build (1 = no build): 1 - ceilingCut x the owner's share of it.
double stadium_ceiling_mult(const World& w, const std::string& team);
// The fans' satisfaction points from a new stadium (fading over its first seasons; 0 otherwise).
double stadium_fan_term(const World& w, const std::string& team, const std::string& type);

// The owner's decision, forced (tests; the soak's watch): announce a build now ("" or why not).
std::string stadium_announce(World& w, const std::string& team, int season);
// Cities a club could move to (ids): the relocation list and any data city no club in this league uses.
std::vector<std::string> relocation_cities(const World& w);
// Commissioner mode (09 7a): move any club, yours included, now, with an owner's move's results. The save becomes
// Commissioner mode. "" or why not.
std::string commissioner_relocate(World& w, const std::string& team, const std::string& cityId);

// The stadium block of the business view: name, age, capacity, roof, a build under way (opens, public money or not,
// his share in words), its history lines and the club's relocations.
Json stadium_view(const World& w, const std::string& team);

} // namespace fmgmt
