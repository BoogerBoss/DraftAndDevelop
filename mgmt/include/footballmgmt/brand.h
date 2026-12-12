// #23 league identity (group 10 M6; docs/design/proposals/23-league-identity.md). The slot is the franchise (city,
// history, division, rival, fans); an identity is its costume (name, colours, logo, the stadium's local name, the logo
// concept). Build your own team at setup; rebrand in the offseason (unveiled on draft day, paid by the owner, fans
// react); restore a former identity (a throwback); AI clubs rebrand rarely from a hand-made pool. Rulebook section 51.
#pragma once

#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/world.h"

namespace fmgmt {

struct LeagueState;

// ---- setup (Build your own team) ------------------------------------------------------------------------------
// Checks a build against the league's data; "" when fine. A typed name is never blocked (Rob 2026-11-27); colours
// must be #RRGGBB and stand apart from the division's other teams; the logo must be in the library.
std::string check_build(const DataDir& dir, const League& league, const Json& build);
// Dresses the build's slot in it (generate_league calls it before rosters; it keeps the shipped identity in
// st.builtFrom). Throws DataError on a bad build.
void apply_build(const DataDir& dir, LeagueState& st, const Json& build);

// ---- a save ---------------------------------------------------------------------------------------------------
void brand_init(World& w);           // every slot's identity at the save's start (a built team: two)
void brand_draft_day(World& w);      // pending rebrands are unveiled
void brand_season_end(World& w);     // AI rebrands are started; the soak's watch is read
void brand_new_league_year(World& w);

// The window: from the season's end to the draft (unveiled on draft day, worn the coming season).
bool rebrand_window(const World& w);
double rebrand_cost_m(const World& w, const std::string& team, bool throwback); // $M at this season's prices
// Starts a rebrand (`next`: name, colours, logo, concept; the city, history and stadium name stay). "" or why not.
std::string start_rebrand(World& w, const std::string& team, IdentityEra next);
std::string start_throwback(World& w, const std::string& team, int eraIndex); // restore a former identity
std::string cancel_rebrand(World& w, const std::string& team);
// The fan forecast in words ("Hardcore fans: strong dislike"), by fan type.
std::vector<std::pair<std::string, std::string>> rebrand_forecast(const World& w, const std::string& team, bool throwback);

// Read by the business model (business.cpp): satisfaction points a fan type gets from rebrands now, and the
// merchandise multiplier.
double brand_fan_term(const World& w, const std::string& team, const std::string& type);
double brand_merch_mult(const World& w, const std::string& team);

// #104 relocation: a new era from `season` in the new city with the new stadium's name (name, colours, logo and history
// stay); a rebrand waiting for draft day takes the new city too. `rebrand`: an AI club also starts a pool rebrand for
// draft day (#23's rules; never yours).
void brand_relocate(World& w, const std::string& team, const std::string& city, const std::string& stadiumName, int season, bool rebrand);

const IdentityEra* identity_in(const World& w, const std::string& team, int season); // the identity worn that season
Json brand_view(const World& w, const std::string& team); // the Brand view and the History tab's identities

// #23 section 4: every shipped and pool name (FLA teams, the spring league, the AI pool) against the real-team
// blocklist and each other; the problems ("" none).
std::vector<std::string> name_check(const DataDir& dir);

} // namespace fmgmt
