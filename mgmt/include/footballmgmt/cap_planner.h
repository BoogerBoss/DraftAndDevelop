#pragma once

// The cap planner (#40 A1): each team's four-season cap picture and the price of every cap move over it. One engine
// for AI teams, your delegated GM and your staff's suggestions (#40 principle 1); #10's channels compare its prices.
//
// Per season Y1..Y4: the projected cap (the league's cap plus rollover), what is committed (every contract's cap hit),
// dead money, must-spend (the market cost of the starting slots #11's projection leaves empty), and room = cap -
// committed - dead - must-spend. Tightness = shortfall / cap (negative with room to spare); the pressure weight =
// 1 + pressurePerTight x tightness, never below pressureFloor (a roomy season's dollars are cheap, never free).
// A move's price = its value change (World::value points) - Sum_y (cap change_y x pressure_y x the value of a cap
// dollar), the dollar in base-season dollars so the price keeps pace with a growing cap. The GM's cap-management
// rating blurs years 2-4 (an optimistic misread, worst for weak GMs) and sets how many structures he tries. The cash
// floor sits in the same plan: the cash a team must still spend over its 4-year block to reach the floor. Settings:
// ai/valuation.json `capPlanner`.

#include <array>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct CapSeasonPlan {
    int season = 0;
    Money cap = 0, committed = 0, dead = 0, rollover = 0, mustSpend = 0, room = 0;
    double tightness = 0, pressure = 1;
    double blur = 0; // the GM's misread of this season's room, as a share of the cap (0 in Y1)
};
struct CapPlan {
    std::string team;
    std::array<CapSeasonPlan, 4> seasons{};
    Money floorShortfall = 0;   // cash still to spend over the current block to reach the floor (0 when on pace)
    double dollarValue = 0;     // value points per $1M of cap this season (base-season dollars x pointsPerMillion)
    int structuresTried = 1;    // how many restructure candidates his GM looks at
};
// The plan as the team's GM sees it today (cached per day and world change).
const CapPlan& cap_plan(const World& w, const std::string& team);
// The cap cost of a change in cap hits by season (Y1..Y4; + spends room) in value points, weighted by pressure.
double cap_cost(const CapPlan& plan, const std::array<Money, 4>& capChange);

// A priced cap move.
struct CapMove {
    std::string kind;     // restructure | release | release_june1 | trade | front_load | pay_cut (#40: amount = the cut a year)
    std::string playerId;
    Money amount = 0;     // restructure / front-load: the base moved
    int voidYears = 0;    // restructure: void years added
    int spread = 0;       // restructure: the seasons the bonus spreads over
    std::array<Money, 4> capChange{}; // by season, Y1..Y4 (negative = frees room)
    double valueChange = 0;           // value points (a release or trade loses the player over replacement)
    double price = 0;                 // valueChange - cap_cost
    std::string why;                  // the reason line (ⓘ, #10 Why?)
};
// Every move that frees room this season for `team`, priced; best first. Restructures (each candidate, each void-year
// count up to the limit), releases (now, and with a June-1 designation while one is allowed), trades of a contract to
// a team with room (a sweetener's cost included).
std::vector<CapMove> price_cap_moves(const World& w, const std::string& team);
// A front-load of `id`'s later base into this season, priced (the planner's view of whether it's worth it).
CapMove price_front_load(const World& w, const std::string& team, const std::string& id, Money amount);

} // namespace fmgmt
