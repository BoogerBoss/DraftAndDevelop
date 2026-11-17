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

struct TradeValuation {
    double give = 0, get = 0; // as `team` sees it
    bool accept = false;
    std::string why;
};

// Value of a player / pick to `team` (chart points). Owners' asking prices add the tag reaction.
double player_trade_value(const World& w, const std::string& team, const Player& p, bool asOwner);
double pick_trade_value(const World& w, const std::string& team, const DraftPick& pk);
TradeValuation evaluate_trade(const World& w, const std::string& team, const TradeProposal& t); // `team` = to (the one answering)
std::string check_trade(const World& w, const TradeProposal& t);   // "" or why it isn't allowed
std::string execute_trade(World& w, const TradeProposal& t);       // checks, then moves players, contracts and picks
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
