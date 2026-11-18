#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Free agency in days (Topic 3 E, R5, B6; MG21): the negotiating window with verbal agreements, daily
// AI bidding, player decisions weighting money and preferences, RFA / ERFA tenders with offer sheets
// and a match window, and the unsigned-UFA June 1 tender.

// Offers a team makes (AI or user). Returns "" or why not (cap, roster, not a free agent, ...).
std::string make_fa_offer(World& w, const std::string& team, const std::string& playerId, int years, Money apy);
// How strongly an offer pulls him (offer APY / his ask from that team x reputation): >= the day's bar wins.
double offer_pull(const World& w, const FaOffer& o);
double fa_bar(const World& w, int dayOfFa);

// The phases, called by the franchise loop on their dates.
void fa_negotiating_window(World& w); // pending UFAs: offers and verbal agreements; RFA / ERFA tenders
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

} // namespace fmgmt
