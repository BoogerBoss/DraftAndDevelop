#pragma once

// #40 A2 expiring contracts: a hard stop the day before the negotiating window ("Expiring contracts") where every
// undecided expiring player gets re-sign, tag, tender or let walk; your staff recommend each (bulk "use the staff's
// recommendation", or delegate). Before it, undecided expiring players come up as reminders every two weeks from the
// trade deadline to the end of the regular season, then weekly until the stop; "let walk" ends his reminders. AI teams
// decide at the stop by the cap planner's price (the same engine). #40 A3 / A4 price tags, tenders, offer sheets and
// the 5th-year option the same way. Settings: ai/valuation.json `capPlanner` (deal pricing) and `expiring`.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// What a deal is worth to the team (value points): his value over replacement for each season it covers (horizon
// weighted) less its cap cost over the planner's four seasons. Positive: worth doing.
double price_deal(const World& w, const std::string& team, const Player& p, Money apy, int years, int firstSeason);

struct ExpiringChoice {
    std::string playerId, choice;      // re-sign | tag | tender | let walk
    std::string decided;               // the team's decision so far ("" undecided)
    std::string why;                   // the staff's reason (ⓘ)
    std::string freeAgentClass;        // ufa | rfa | erfa
    Money askApy = 0;                  // his ask (as the staff read it)
    int askYears = 0;
    double priceResign = 0, priceTag = 0, priceTender = 0;
};
// The team's expiring players (contracts ending this league year) with the staff's recommendation, best first.
std::vector<ExpiringChoice> expiring_contracts(const World& w, const std::string& team);
// Your decision on one of them ("re-sign", "tag", "tender", "let walk"); "" or why not.
std::string decide_expiring(World& w, const std::string& team, const std::string& playerId, const std::string& choice);
// The reminder days this league year: every two weeks from the trade deadline to the last regular-season game, then
// weekly until the stop (the day before the negotiating window).
std::vector<int> expiring_reminder_days(const World& w);
int expiring_stop_day(const World& w);
// Daily: on a reminder day each team's undecided expiring players are logged as a reminder ("expiring" to-do).
void expiring_reminders(World& w);
// The stop: every team's undecided players take the staff's recommendation (AI teams; your delegated staff).
void expiring_stop(World& w);
void expiring_stop_team(World& w, const std::string& team); // one club's (held by the staff pop-up: the undecided walk)
// The decision the team made for him this league year ("" none).
std::string expiring_decision(const World& w, const std::string& team, const std::string& playerId);

} // namespace fmgmt
