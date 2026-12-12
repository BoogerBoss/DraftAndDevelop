#pragma once

// #49 budget and club finance (group 9 M2): the owner's letter at the new league year (the total, three areas -
// Players, Staff, Facilities - each with a floor and a ceiling, his starting split), committed and free money per
// area and the next three years' commitments, moves between areas, asking the owner over a ceiling (straight up or
// out of next year), his comfort line on guaranteed money, the cash check at every signing, hire and project,
// unspent money at the year's end, and the AI's moves before free agency.

#include <string>
#include <vector>

#include "footballmgmt/contract_types.h"
#include "footballmgmt/world.h"

namespace fmgmt {

const std::vector<std::string>& budget_areas(); // players, staff, facilities

// B2 the owner's letter (business_new_league_year, business_init): sets the total, floors, ceilings and his split
void budget_letter(World& w, const std::string& team, double revenueM, int season);

// Committed this league year (players: cash paid so far + what's still due; staff: payroll, business staff,
// buyouts, clinics; facilities: spent so far) and free (the area's money less committed)
double area_committed_m(const World& w, const std::string& team, const std::string& area);
double area_free_m(const World& w, const std::string& team, const std::string& area);

// The next `years` league years' commitments per area against a forecast of the total
struct BudgetYear {
    int season = 0;
    std::map<std::string, double> committed;
    double forecastM = 0;
};
std::vector<BudgetYear> budget_outlook(const World& w, const std::string& team, int years = 3);

// B3 a move: any free money, any time, within the source's floor and the target's ceiling. "" or why not.
std::string budget_move(World& w, const std::string& team, const std::string& from, const std::string& to, double amountM);

// B3 over a ceiling: ask the owner for `amountM` into `area`, repaying `nextShare` (0-1) of it from next year's
// budget. Answer yes | no | counter (a bigger share: accept it with budget_accept_counter).
struct OwnerAnswer {
    std::string answer;
    double counterShare = -1;
};
OwnerAnswer budget_ask_owner(World& w, const std::string& team, const std::string& area, double amountM, double nextShare, const std::string& playerId = "");
std::string budget_accept_counter(World& w, const std::string& team);

// B6 the owner's comfort line: guaranteed $M and years (the cash floor raises it); a deal over it needs his OK
double comfort_line_m(const World& w, const std::string& team, int* years = nullptr);
std::string owner_deal_ok(World& w, const std::string& team, const std::string& playerId, double guaranteedM, int years); // yes | no

// A contract's cash in the current league year (bonuses up front + the base still to pay) and its guaranteed money
double contract_cash_this_year_m(const World& w, const Contract& c);
double contract_guaranteed_m(const Contract& c);
// The cash check at a signing (attach_contract) and an extension's bonus: "" fits; else the line ("Players: $6M free,
// this needs $14M. Move money in, or ask the owner."). An AI club moves money in and asks its owner first.
std::string budget_check_contract(World& w, const Contract& c);
std::string budget_check_cash(World& w, const std::string& team, double needM, const std::string& playerId);
// A staff hire or raise against Staff (the same, for `salaryM` a year)
std::string budget_check_staff(World& w, const std::string& team, double salaryM);
// A facility project's share this league year against Facilities (#78; an AI club moves money in first)
std::string budget_check_facilities(World& w, const std::string& team, double needM);
// A seat that must be filled (a firing's replacement, a departure) left Staff short: the club makes room the usual way
// (an AI club moves money and asks); what's still short the owner covers, so no seat stays empty and no area overspends
void budget_cover_staff(World& w, const std::string& team, const std::string& why);
// Daily: staff commitments that must be paid (a fired person's buyout, a new GM, a re-signing) never leave Staff
// overspent - budget_cover_staff for every club
void budget_daily(World& w);

// B5 the year's end: unspent money back to the owner (he keeps a share: Money area), the rest carried over
void budget_season_end(World& w);
// B9 the AI's moves before free agency (#44 philosophy)
void budget_ai_moves(World& w);
// #103 owner budget news (proposal 101): after every letter of `season`, the owners whose total moved notably against
// the league's mean change (business.json budgetNews: threshold, the biggest perSeason) make the league news, in words
// with his reason from #49's drivers (the title run, a winning or losing season, revenue, attendance, a carry-over, an
// advance, a stadium build). Your own club like anyone's (your letter keeps the numbers).
void budget_news(World& w, int season);
// The budget screen's data: the letter, each area (money, floor, ceiling, committed, free), the outlook, the open ask
Json budget_view(const World& w, const std::string& team);

} // namespace fmgmt
