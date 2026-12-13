#pragma once
// The business (Topic 6 B-C, MG32): revenue streams and the ticket demand model, the budget built from revenue
// with per-area minimums and maximums, the business staff (three roles, a strength and a drawback each), seven
// fan types with fan confidence, home atmosphere (a home-field input), the business layer setting, and the cap
// rising with league revenue. Data: data/business/business.json.
#include <map>
#include <string>

namespace fmgmt {

class World;
struct GameResult;

std::string business_layer(const World& w); // off | delegate | full ("light" in older data reads as delegate)
// The staff pop-up's preview of the new league year's season ticket price for your club (on a copy)
void season_price_preview(World& w, const std::string& team);

// M8: your business controls (any layer but off, as season tickets): the priority your business staff run the levers
// to ("fill_seats" | "balanced" | "profit"), and a lever set yourself - "concessions" and "merch" (a price index
// inside business.json's priceMin..priceMax) or "game_ticket" (single games' price as a shift off the season price,
// inside tickets.inSeasonBand). `you` = false hands it back to the staff. "" or why not.
std::string business_set_priority(World& w, const std::string& team, const std::string& priority, bool you = true);
std::string business_set_lever(World& w, const std::string& team, const std::string& lever, double value, bool you = true);

// Set up fan bases, levers and the first budget (end of the Franchise constructor).
void business_init(World& w);
// A new league year: next budget from last season's revenue and the owner's share, AI levers by priority, and
// the cap two seasons out from league revenue growth (U8). Runs before the facilities' year.
void business_new_league_year(World& w, int season); // called before w.year moves to `season`
// A home game's gate: tickets (the demand model), premium seats, concessions; sets the home atmosphere.
void business_home_game(World& w, const std::string& home, const std::string& away, bool playoff);
// Each game week for a team that played: fan satisfaction by type, fan confidence, merchandise.
void fans_week(World& w, const std::string& team);
// Preseason (Rob 2026-12-07): a preseason result moves the fans `scale` of what the same result would in a regular week;
// the gate sells season-ticket seats at the season price and single games at preseason.gate.singleGamePrice of it, to
// the regular-season crowd less 0-5 %.
void fans_preseason_game(World& w, const std::string& team, const GameResult& result, double scale);
void business_preseason_gate(World& w, const std::string& home, const std::string& away);
// The season's books close: TV, the operating result, the fan mix shifts.
void business_season_end(World& w);

// Home strength from the crowd (0 with the layer off). Sim hook: docs/handoffs/sim-integration-notes.md.
double atmosphere_edge(const World& w, const std::string& team);
// Fan confidence 0-100 (-1 with the layer off).
double fan_confidence(const World& w, const std::string& team);
// One home game's ticket revenue ($M) and attendance at a price index (1 = the market reference): the demand
// curve, for the AI, the viewer and tests.
struct GateQuote {
    double price = 1, demand = 0, attendance = 0, revenueM = 0, fill = 0;
};
GateQuote ticket_quote(const World& w, const std::string& team, const std::string& opponent, double priceIndex);
// A home game's gate before it is played: this game's price (season price moved within its band, or the playoff price)
// and the demand at it - what business_home_game books. The 3D match fills its stands from `fill`.
GateQuote home_game_quote(const World& w, const std::string& home, const std::string& away, bool playoff);
// This season's operating result so far ($M): revenue less player cash and operations.
double operating_result(const World& w, const std::string& team);
// #16 (M3): the season's result as the books will close it (TV money, the season's cash and the operations
// budget), for an owner's review the day after the club's last game, before season_end closes the books.
double projected_operating_result(const World& w, const std::string& team);
// A business staff member's trait id for a role ("" when the role is vacant).
std::string business_trait(const World& w, const std::string& team, const std::string& role);
// The facilities budget this league year ($M; the placeholder with the layer off) and the cost multiplier on
// facility work (the president of business operations).
double facilities_budget(const World& w, const std::string& team);
double facility_cost_mult(const World& w, const std::string& team);
// Media approval points from the PR director (fit and trait); `incidentShield` multiplies the incident penalty.
double pr_media_term(const World& w, const std::string& team);
double pr_incident_shield(const World& w, const std::string& team);
double business_role_term(const World& w, const std::string& team, const std::string& role); // a business role's fit term (#23 reads the marketing director)
// #105: the general (non-premium) seats, and premium-seat demand at the reference price (1 = every premium seat sold)
double general_seats(const World& w, const std::string& team);
double suite_demand(const World& w, const std::string& team);
// #104 relocation: the old city's fans are lost; the new city's fan base starts at `fanBaseShare` of a normal one there,
// in `mix` (mostly casual), drifting toward the city's own mix; satisfaction and confidence start neutral
void business_relocated(World& w, const std::string& team, double fanBaseShare, const std::map<std::string, double>& mix);

} // namespace fmgmt
