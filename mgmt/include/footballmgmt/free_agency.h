#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// AV4 (#9 section 7): the market. The pre-pass (once, at the negotiating window) sets M per position and tier from
// demand (teams with a projected hole there that can afford the tier, by their spend scale) over supply (the free
// agents in the tier); a free agent's ask = his price x M x his moving factor, which falls each day his ask isn't met
// (faster with no serious offer) and rises with each extra serious bidder; he signs at the end of a day with the best
// offer within his flexibility. AI teams spend a yearly budget (a share of cap room by their spend scale) by value
// per dollar. Settings: free_agency.json `market`, `ask`, `budget`.
std::string fa_tier(const World& w, const Player& p);
void fa_market_prepass(World& w);
double fa_market_factor(const World& w, const Player& p);
double fa_ask_factor(const World& w, const Player& p); // M x his moving factor (1 when not a free agent)

// Free agency in days (Topic 3 E, R5, B6; MG21): the negotiating window with verbal agreements, daily
// AI bidding, player decisions weighting money and preferences, RFA / ERFA tenders with offer sheets
// and a match window, and the unsigned-UFA June 1 tender.

// Offers a team makes (AI or user). Returns "" or why not (cap, roster, not a free agent, ...).
// Sign a free agent on these terms now (the normal signing path, offer shape and all), as when he accepts an offer.
std::string sign_fa_offer(World& w, const FaOffer& o);
std::string make_fa_offer(World& w, const std::string& team, const std::string& playerId, int years, Money apy);
// How strongly an offer pulls him (offer APY / his ask from that team x reputation): the best pull within his
// flexibility of 1 (ask.acceptWithin) signs at the end of the day (AV4).
double offer_pull(const World& w, const FaOffer& o);

// The phases, called by the franchise loop on their dates.
double tender_pick_points(const World& w, const std::string& tenderKind, int draftRound); // #40 A3: the pick's worth in value points
void fa_negotiating_window(World& w); // pending UFAs: offers and verbal agreements; RFA / ERFA tenders
void fa_tenders(World& w, const std::string& only = ""); // its RFA / ERFA tenders (one club's: only); a held club's undecided aren't tendered
void fa_negotiating_window_offers(World& w, std::vector<std::string>& pool); // its offers and verbal agreements
void fa_open(World& w);               // league year day 0: verbal deals are signed (or fall through)
void fa_daily(World& w);              // every day of the active period: AI offers, players decide, offer sheets
void fa_late(World& w);               // weekly after it, to week 4: teams with a hole sign unsigned veterans (#184)
double system_knowledge(const World& w, const Player& p, const std::string& team); // 0-1: how well he knows the team's system (#184)
bool beats_own_practice_squad(const World& w, const Player& vet, const std::string& team, Money apy); // in season: worth signing over its own
void fa_june1(World& w);              // June 1 tenders for unsigned UFAs
std::string offer_sheet(World& w, const std::string& team, const std::string& playerId, int years, Money apy);
// Cap room the old team needs to match (the sheet's first-year hit less the tender's); matching without it is refused.
Money offer_sheet_match_cost(const World& w, const OfferSheet& sh);
std::string match_offer_sheet(World& w, const std::string& oldTeam, const std::string& playerId, bool match);
// The old team's call on a sheet past its match window (held: the staff pop-up; not matched); a club's due sheets.
void decide_offer_sheet(World& w, const OfferSheet& sh, bool held);
void decide_offer_sheets(World& w, const std::string& team);
// The staff pop-up's one-time fix for a late-market signing (fa_late's pick for a held club)
std::string fa_late_sign(World& w, const std::string& team, const std::string& playerId, Money apy);

} // namespace fmgmt
