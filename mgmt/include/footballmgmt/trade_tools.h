#pragma once

// #40 A6-A10 trades and the players' side: the trade finder on your staff's fogged values (8 partners x 3 packages),
// the trade block, incoming AI offers as to-do items with a deadline, trade tags as messages (Not for sale ~1.25x,
// Untouchable ~1.6x what callers offer; For sale and Listening draw more calls), the no-trade clause as a contract term
// he can waive by destination, permission to seek a trade, and the delegated GM's limits. Settings: trades/trades.json
// `finder`, `offers`, `noTrade`, `permission`, `delegation`.

#include <string>
#include <vector>

#include "footballmgmt/trades.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// --- the trade finder (v1)
struct TradeIdea {
    std::string team;                       // the partner
    std::string fitWord;                    // their need at the position, as your staff read it
    std::vector<TradeProposal> packages;    // up to 3
    std::vector<double> give, get;          // your staff's value of each side, per package
};
// Target a player: likely packages to get him (his team only). Target a position (group): likely partners and packages.
std::vector<TradeIdea> find_trades_for_player(const World& w, const std::string& team, const std::string& playerId);
std::vector<TradeIdea> find_trades_for_position(const World& w, const std::string& team, const std::string& group);
// Shop your player: likely offers (partners by need, what they'd give).
std::vector<TradeIdea> shop_player(const World& w, const std::string& team, const std::string& playerId);

// --- the trade block: players league-wide whose team put a public trade tag on them (Listening, For sale)
struct BlockLine { std::string playerId, teamId, tag; };
std::vector<BlockLine> trade_block(const World& w);

// --- incoming offers to your team (to-do items with a deadline; they stop the sim only on deadline and draft day)
// AI trade paths hand an offer for the user's team here instead of executing it.
void offer_to_user(World& w, const TradeProposal& t);
// accept | decline. "" or why not (gone, no longer legal, past its deadline).
std::string respond_to_offer(World& w, int offerId, const std::string& answer);
void expire_offers(World& w); // daily

// --- the no-trade clause (a contract term; #45 values it)
// Would he waive it for a trade to `to`? (destination: contender, his role there, location by his preferences; his
// mood). Fixed per player, destination and week.
bool waives_no_trade(const World& w, const std::string& playerId, const std::string& to);

// Does he ask for one (a top-3 player at his position with a tough agent or a strong loyalty)? AI teams grant it.
bool wants_no_trade(const World& w, const Player& p);

// --- permission to seek a trade
// From his Contract tab: his agent shops him (he's on the block as For sale, callers come more often) and he's
// pleased ("Allowed to find a new team").
std::string grant_trade_permission(World& w, const std::string& team, const std::string& playerId);

// --- delegated-GM limits (World::delegationLimits; your GM works within them; deals beyond come to you as to-do items)
// Does this signing (guaranteed money) / trade need your approval under your limits?
bool needs_approval_signing(const World& w, const std::string& team, Money guaranteed);
bool needs_approval_trade(const World& w, const std::string& team, const TradeProposal& t);

} // namespace fmgmt
