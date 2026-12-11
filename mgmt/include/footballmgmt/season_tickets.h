#pragma once

// #105 season tickets (proposal 104-stadium-and-season-tickets.md, approved 2026-12-01; rulebook 64). Holders live with
// the fans: each of the seven fan types has a holder share and the season-ticket base is the sum of every type's
// holders. Spring renewals (the new league year) follow each type's own mood (hardcore renew through losing seasons;
// fair-weather and corporate drop first after bad years or price rises; family are the most price-sensitive). Lost
// holders' seats go back on sale: the waiting list first, then new demand; demand beyond the seats waits on the list.
// The business staff set the prices by seat tier (standard, club, loge, luxury) by default; you can take over (the
// business layer). With the layer off the staff handle it unseen. No seat licences. Data: business.json seasonTickets.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

const std::vector<std::string>& season_ticket_tiers(); // standard, club, loge, luxury

// A fresh base (a new league; a relocated club): this spring's demand fills the seats, the rest waits on the list.
void season_tickets_start(World& w, const std::string& team, int season);
// The new league year, after the season price is set (business_new_league_year): every club's renewals by fan type,
// lapsed seats refilled from the waiting list, then new sales; unmet demand joins the list.
void season_tickets_spring(World& w, int season);

// Holders now (people; 0 with the business layer off), and a tier's price index (standard: the season price).
double season_ticket_holders(const World& w, const std::string& team);
double season_tier_price(const World& w, const std::string& team, const std::string& tier);
// Your standard price when you took the prices over (set_season_price keeps it); false while the staff set them.
bool season_tickets_user_price(const World& w, const std::string& team, double* standard);

// Take the prices over from the business staff (you = true) or hand them back. "" or why not.
std::string season_tickets_take_over(World& w, const std::string& team, bool you);
// Set a tier's price index (taking the prices over). The standard tier is the season price: set outside the regular
// season (before its first game it applies at once; after its last game, from the next league year). "" or why not.
std::string season_ticket_price(World& w, const std::string& team, const std::string& tier, double index);

// The business view's season-ticket block: holders (total and by fan type), seats, renewal rate, waiting list, the
// spring's movements, this season's revenue, the tier prices, who sets them, and the risk line when holders are lost.
Json season_tickets_view(const World& w, const std::string& team);

} // namespace fmgmt
