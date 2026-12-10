#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Contracts and the salary cap (Topic 3 D, pass 3 B1-B8, pro rules review 03; MG18). Two cap models
// (rules leagueAndCap.capModel): Simple — each year's salary is the cap hit, no bonuses, no dead
// money, no rollover; Full — proration (max 5 years, 4 for rookies), dead money, June 1 designations,
// restructures, void years, option bonuses, guarantees with vesting, the veteran salary benefit,
// rookie scale with the 5th-year option and the proven performance escalator, tags and tenders,
// top-51 in the offseason, the cash floor and rollover.

// --- the league's numbers for a season
Money league_cap(const World& w, int season);
Money minimum_salary(const World& w, int creditedSeasons, int season);
// Market value (APY) of a player now, as the league prices him (Topic 3 #27).
Money market_apy(const World& w, const Player& p, int season);
// The same with his overall taken as `overall` (no copy of the player)
Money market_apy_as(const World& w, const Player& p, int season, int overall);
// F72 / AV4: the factor on the cap that prices follow (1 + the league's mean carryover share x carryPriced, capped).
double market_cap_factor(const World& w, int season);
// Pick value of the rookie scale: total 4-year value and the signing bonus.
std::pair<Money, Money> rookie_scale(const World& w, int overallPick, int season);
// A pick in this league priced on the rookie scale's league size: 1 + (pick - 1) x rookieScaleTeams / teams.
int rookie_scale_pick(const World& w, int pick);

// --- cap maths
Money cap_hit(const World& w, const Contract& c, int season);
// Every team's cap use this season; in the offseason with the top-51 rule only the 51 biggest cap hits
// count (plus dead money and adjustments).
Money team_cap_used(const World& w, const std::string& team, int season);
Money cap_limit(const World& w, const std::string& team, int season); // cap + rollover
Money cap_room(const World& w, const std::string& team, int season);
// The cash-floor block holding `season`: {first, last} (the listed starts, then capFloorBlockLength-year blocks).
std::pair<int, int> cap_floor_block(const World& w, int season);
// What a team can plan to spend next season: next season's cap plus the room it will carry over (this season's
// room, when rollover is on). AI re-signings and extensions budget against this, not the bare cap: a GM sitting on
// carryover spends it (cap-use fix, 2026-11-20).
Money next_cap_budget(const World& w, const std::string& team);
// A team's players' cash over the finished years of the current block against the floor's pace (1 = on pace).
double cash_floor_pace(const World& w, const std::string& team);
bool top51_now(const World& w);
int cap_season(const World& w); // the league year the cap books are in today
Money release_saving(const World& w, const std::string& playerId);
// #45 A9: "this season: $X of $Y (N weeks left)" for a mid-season contract ("" for a full season)
std::string proration_line(const World& w, const std::string& playerId); // cap hit this season less the dead money a release now creates

// --- building contracts (pure: nothing changes until sign / attach)
struct ContractTerms {
    int years = 1;
    Money apy = 0;
    double bonusShare = 0;      // signing bonus share of the total (full model)
    int fullGuaranteedYears = 0, injuryGuaranteedYears = 0;
    int voidYears = 0;
    double raisePerYear = 0.0;
    Money workoutBonus = 0;
    Money incentive = 0;        // a playing-time incentive per year
    double incentiveSnapShare = 0;
};
Contract build_contract(const World& w, const Player& p, const std::string& team, const std::string& kind, int firstSeason, const ContractTerms& t);
Contract rookie_contract(const World& w, const Player& p, const std::string& team, int round, int overallPick, int season);
Contract udfa_contract(const World& w, const Player& p, const std::string& team, int season);
Contract udfa_contract(const World& w, const Player& p, const std::string& team, int season, Money bonus); // #40 A8: the scramble's bid
Contract minimum_contract(const World& w, const Player& p, const std::string& team, int season, int years = 1, const std::string& kind = "minimum");
Contract practice_squad_contract(const World& w, const Player& p, const std::string& team, int season);
// The terms an AI GM offers a veteran at market value (MG20 negotiation moves them).
ContractTerms market_terms(const World& w, const Player& p, Money apy);

// --- what is legal about a contract itself (empty = fine)
std::vector<std::string> check_contract_shape(const World& w, const Contract& c);

// --- operations (each returns "" or why not)
// Attach a contract to a player who is (being) signed by `team`: checks shape and cap room.
std::string attach_contract(World& w, Contract c);
bool fits_under_cap(const World& w, const std::string& team, const Contract& c);
// Release consequences (called by roster.h when a player leaves a team): dead money by the June 1 rules.
// `waived` = he goes on waivers (a claim later takes the base salaries and returns the guarantees).
void on_release(World& w, const std::string& team, const std::string& playerId, bool waived);
void on_claim(World& w, const std::string& newTeam, const std::string& playerId);
std::string designate_post_june1(World& w, const std::string& team, const std::string& playerId);
std::string restructure(World& w, const std::string& team, const std::string& playerId, Money amount, int voidYears = 0);
// #40 A2 Extension (the pro word): new money from next season, tearing up and replacing any years he has left
// ("replaces his last 2 years, adds 3; new money $84M"); `years` = the new deal's seasons from next season (at least
// one more than he has left). Signing bonus prorated over the new length from the signing season.
std::string extend_contract(World& w, const std::string& team, const std::string& playerId, int years, Money newApy, Money bonus);
// The Extension's info line before it's done: what it replaces, adds and the new money.
std::string extension_line(const World& w, const std::string& playerId, int years, Money newApy, Money bonus);
// #40 A2 Rework: no new years. A raise (added to every real year's base from this season), added full guarantees (on
// this season's and later base, up to `addGuarantee`), or a pay cut (base down, never below the minimum or a guarantee).
// A pay cut needs his yes (negotiation.h acceptable_pay_cut: his pay stays at or above what he expects to keep); asking
// stings either way (pay_cut_sting). A refusal returns why; the team keeps him or cuts him.
struct Rework { Money raise = 0, addGuarantee = 0, payCut = 0; };
std::string rework_contract(World& w, const std::string& team, const std::string& playerId, const Rework& r);
// #40 A2 the rules: a rookie deal is locked until after the last regular-season game of his
// `rookieExtensionAfterYears`-th season; a raise (Extension or Rework raise) only 12 months after the last one, except a
// deal's first renegotiation. Each returns "" when allowed, else why (the ⓘ reason).
std::string rookie_deal_lock(const World& w, const Contract& c);
std::string raise_lock(const World& w, const Contract& c);
// #40 Renegotiation (Rob 2026-12-01, the pro rule; replaces the week-10 block): reworks and restructures change this
// season's terms up to its last regular-season game, not after it until the new league year. Extensions (new money from
// next season) are not held by it.
std::string season_terms_lock(const World& w);
// The three kinds of deal for his Contract tab, each allowed or not with its ⓘ reason: extension | rework | restructure.
struct DealKind { std::string kind; bool allowed = false; std::string why; };
std::vector<DealKind> deal_kinds(const World& w, const std::string& team, const std::string& playerId);
// Trade: the old team keeps (accelerates) the remaining proration; the new team takes the rest.
std::string move_contract_in_trade(World& w, const std::string& from, const std::string& to, const std::string& playerId);
std::string exercise_fifth_year_option(World& w, const std::string& team, const std::string& playerId, bool exercise);
Money fifth_year_option_amount(const World& w, const std::string& playerId);
int ppe_level(const World& w, const std::string& playerId);
Money franchise_tag_amount(const World& w, const std::string& group, int season, bool exclusive, bool transition);
Money tag_amount_for(const World& w, const std::string& playerId, const std::string& tagKind); // franchise | exclusive | transition
std::string apply_tag(World& w, const std::string& team, const std::string& playerId, const std::string& tagKind);
Money tender_amount(const World& w, const std::string& playerId, const std::string& tenderKind);
// Which free agency a player with an expiring contract has: "ufa", "rfa" or "erfa" (accrued seasons).
std::string free_agent_class(const World& w, const std::string& playerId);

// --- yearly / daily processing
void contracts_new_league_year(World& w);   // roll contracts, void years, expiries, PPE, rollover, incentive settlement
void contracts_daily(World& w);             // vesting, June 2 relief, weekly pay (cash), cash-floor settlement
// One game week of a team's practice-squad pay as pay_game_week charges it, with its call-ups (elevationsPerGame of the
// squad at the 53-man weekly rate): the room an AI team keeps free before each game.
Money practice_squad_week_cost(const World& w, const std::string& team);
void pay_game_week(World& w);               // base salary and practice-squad pay for one regular-season week

// --- legality (tests run it every day): every team cap-legal, every rostered player under one
// contract with his team, every contract year accounted for, shapes legal.
std::vector<std::string> check_contracts(const World& w);

// --- the starting league: contracts for every rostered player, scaled to sensible cap use
void generate_initial_contracts(World& w);

} // namespace fmgmt
