#pragma once

// #61 Multi-team trades (docs/design/proposals/61-multi-team-trades.md): three teams at most, rare and for a reason.
//
// A1 A three-team deal: three different teams; each asset (player or pick) goes from one team to either of the
// others; every team sends something (a player, a pick, or cap relief by taking a contract) and receives something.
// A2 The AI looks for a third team only when a two-team deal is close but blocked:
//   - salary: one side can't fit the incoming contracts; a third team with room and a role for him takes one of its
//     contracts (with a late pick when he'd only be a backup there) - a salary-dump leg;
//   - asset: the seller wants more than the buyer can add (the buyer runs out of picks or assets); a third team that
//     would start one of the buyer's spare players sends picks to the seller for him.
//   It checks a short list of likely third teams (room and need), and every team must like its own part in its own
//   view (#9's evaluate_trade on its legs). A handful a season at most (settings: trades/three_team.json).
// A3 You: "Add a third team" (build a ThreeTeamDeal and read each team's verdict), "Find a third team" for a blocked
// two-team offer (up to 3 suggestions), AI deals reach you as one to-do item (all legs), a delegated GM may make them
// within your limits.
// A4 AI-to-AI: from blocked deals in the weekly trade calls and at the deadline; one deal in the news and the log.

#include <string>
#include <vector>

#include "footballmgmt/trades.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// ThreeTeamDeal (the teams and legs) is in draft_types.h, next to TradeRecord.

struct ThreeTeamVerdict {
    std::string team;
    TradeValuation value; // in its own view
    std::string word;     // the likelihood word (as for two-team offers)
};

// What `team` sends and gets, as a two-team proposal against the other two (to = team, from = the team that sends it
// the most); evaluate_trade reads it in `team`'s own view.
TradeProposal three_team_side(const World& w, const ThreeTeamDeal& d, const std::string& team);
// "" or why the deal isn't allowed (shape, window, ownership, no-trade clauses, rosters and the cap after all legs).
std::string check_three_team(const World& w, const ThreeTeamDeal& d);
// Each team's verdict in its own view.
std::vector<ThreeTeamVerdict> three_team_verdicts(const World& w, const ThreeTeamDeal& d);
// All three accept? In an AI-built deal (why salary or asset) the team whose deal it was (first) only needs it
// at least even (proposerFloor); the other two accept by their own bar.
bool three_team_accepted(const World& w, const ThreeTeamDeal& d);
// Checks, then moves every asset; one deal in the log and the news (World::threeTeamDeals). "" or why not.
std::string execute_three_team(World& w, const ThreeTeamDeal& d);

// A2: is this two-team deal blocked in a way a third team could solve? "salary", "asset" or "".
std::string blocked_why(const World& w, const TradeProposal& t);
// A2/A3: up to `max` three-team deals that unblock `t` (each accepted by all three), best for the proposer first.
std::vector<ThreeTeamDeal> find_third_team(const World& w, const TradeProposal& t, int max = 3);

// A3: your deal from Make a trade (a third column): the other two answer in their own view; made when both accept.
// "" when made, else the first team's reason.
std::string propose_three_team(World& w, const ThreeTeamDeal& d, const std::string& yourTeam);
// A3: an AI-built deal that includes your team: one to-do item (World::threeTeamOffers).
void offer_three_to_user(World& w, const ThreeTeamDeal& d);
// accept | decline. "" or why not.
std::string respond_to_three_team(World& w, int offerId, const std::string& answer);

// A4: an AI proposer's blocked two-team deal: maybe find a third team and make it (the season's cap and odds apply).
// True when a three-team deal was made or offered to you.
bool try_three_team(World& w, const TradeProposal& t);

} // namespace fmgmt
