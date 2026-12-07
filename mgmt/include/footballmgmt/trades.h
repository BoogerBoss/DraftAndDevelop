#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Trades and AI GMs (Topic 3 F, R7, B9; MG22): one trade AI for every team; players and picks valued
// in pick-chart points; legality (window, rosters, cap, ownership); AI-initiated offers; counteroffers;
// the trade deadline; the head pro scout's report.

struct TradeProposal {
    std::string from, to;                                  // `from` proposes
    std::vector<std::string> fromPlayers, toPlayers;        // players going from -> to, and to -> from
    std::vector<std::string> fromPicks, toPicks;
    std::vector<std::pair<std::string, PickCondition>> conditions; // pick id -> condition
    std::string kind = "player"; // MG24M: player | deadline | cap_dump | picks (no players)
};

// MG24M: the role he'd have on `team` (backup x0.8 .. starter at a big need x1.35, x scheme fit).
double trade_role_scale(const World& w, const std::string& team, const Player& p);
// The recently acquired premium (Rob 2026-12-07): a team asks more for a player it traded for lately, 1 + premium on
// the day he arrived, fading to 1 over fadeDays (trades.json recentlyAcquired).
double recent_trade_premium(const World& w, const Player& p);
// #146: the value points a contract costs `team` beyond what his value already prices: his cap hit over
// contractBurden.from x his market, each of the next four seasons, at the team's cap pressure (0 for a fair deal).
double contract_burden(const World& w, const std::string& team, const Player& p);

struct TradeValuation {
    double give = 0, get = 0; // as `team` sees it
    bool accept = false;
    std::string why;
    std::string reason; // AV3: fair | giving_more | not_enough | bad_contract (#146) | star_floor | body_count | not_taking_calls
};

// Value of a player / pick to `team` (chart points). Owners' asking prices add the tag reaction.
double player_trade_value(const World& w, const std::string& team, const Player& p, bool asOwner);
double pick_trade_value(const World& w, const std::string& team, const DraftPick& pk);
// AV3 (#9 sections 5-6): a pick's value inside a proposal: an unset pick lands where `team` projects the original team
// after this trade; a condition is priced at `team`'s own chance it is met.
double pick_trade_value_in(const World& w, const std::string& team, const DraftPick& pk, const TradeProposal* t);
// "" or why a pick condition isn't allowed (only the listed kinds, in fixed steps; #9 section 6).
std::string check_condition(const World& w, const PickCondition& c);
// AV3 (#9 sections 4-6, 10): the roster after the trade against before (marginal team value over the horizon), roster
// slots, the Day 3 pick-pile discount, picks priced from where they'll land, conditions at the team's own chance, the
// star floor and the body count.
TradeValuation evaluate_trade(const World& w, const std::string& team, const TradeProposal& t); // `team` = to (the one answering)
// Your proposals (#9 section 10.3): the same proposal within resendDays gets the same answer; a third identical one
// annoys the GM (he stops taking your calls for annoyedDays).
TradeValuation answer_trade(World& w, const std::string& team, const TradeProposal& t);
std::string check_trade(const World& w, const TradeProposal& t);   // "" or why it isn't allowed
std::string execute_trade(World& w, const TradeProposal& t);       // checks, then moves players, contracts and picks
// #61: one leg of a three-team deal, whose legality was checked on the whole deal (check_three_team): moves without
// check_trade (a leg alone can break the cap until the other legs land).
std::string execute_trade_leg(World& w, const TradeProposal& t);
// "What would make this work?": adds the proposer's assets until the other side accepts (or gives up).
bool counter_offer(const World& w, TradeProposal& t);

void ai_trade_week(World& w); // AI-initiated offers (weekly in season, and in the offseason window)

// The head pro scout's report for a team (R7): who's available, who's shopping, cap trouble, targets.
struct ScoutReportLine {
    std::string kind, teamId, playerId, text;
    double estimate = 0; // estimated cost in chart points (the scout's read: can be off)
};
std::vector<ScoutReportLine> pro_scout_report(const World& w, const std::string& team);

} // namespace fmgmt
