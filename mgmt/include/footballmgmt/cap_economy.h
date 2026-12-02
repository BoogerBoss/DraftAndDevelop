#pragma once

// Group 10 M2: #17 cap changes - how the cap grows.
// - Each season gets a year type (flat / normal / big) with base growth drawn in its band; last season's type is a
//   little likelier (streaks are odds). The league price index grows by the base growth (every money figure reads it).
// - A small local term from the league's own local revenue (tickets, suites, concessions, merchandise, playoffs).
// - One national TV deal: talks open the league year before its last season, it's signed between October and cap
//   day, and its jump lands in full on the cap of the new deal's first season.
// - Timing (pro): a December public range for next season's cap (each club's staff narrow it), the exact cap on cap
//   day in late February. Nothing is fixed further ahead.
// - The cap step runs whatever the business layer is. The Fixed model (Custom only) grows by capGrowthPercent.
// Data: business.json "capEconomy"; rules leagueAndCap.capGrowthModel.

#include <string>
#include <utility>
#include <vector>

#include "footballmgmt/rng.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// ---- the model's draws (pure: the soak's long-run check runs them without a league)
std::string draw_year_type(const Json& E, const std::string& lastType, Rng& r);
double draw_base_growth(const Json& E, const std::string& type, Rng& r);
int draw_deal_length(const Json& E, Rng& r);
struct TvDraw {
    std::string category;
    double jump = 0;
};
// `shift`: odds moved this many steps up (+) or down (-)
TvDraw draw_tv_deal(const Json& E, int shift, Rng& r);
// The expected base growth (the year types' mean) and the expected TV jump.
double expected_base_growth(const Json& E);
double expected_tv_jump(const Json& E);
// A long run of the model alone: `seasons` of growth from one seed (no local term). For the soak's #17 rows.
struct CapPathSeason {
    std::string type, tvCategory;
    double growth = 0;
};
std::vector<CapPathSeason> cap_model_run(const Json& E, std::uint64_t seed, int seasons, std::vector<int>* dealLengths = nullptr);

// ---- the league
void cap_economy_new_league_year(World& w, int season); // first call sets up (the save's running TV deal); then a deal starting, talks opening
void cap_economy_december(World& w);                     // next season's year type and the public range; each club's staff read
void cap_economy_cap_day(World& w);                      // next season's cap, exact
void cap_economy_daily(World& w);                        // the TV deal signed on its day

double price_index(const World& w, int season);          // 1 at the figures' base season
double tv_factor(const World& w, int season);            // TV money's multiplier from the deals' jumps
double league_tv_money_m(const World& w, int season);     // each club's TV money that season, $M (business.json tvM x the index x the deals)
Money cap_projection(const World& w, int season);        // league_cap for a season not yet announced (the public midpoint)
struct CapRange {
    Money lo = 0, hi = 0;
};
CapRange public_cap_range(const World& w, int season);   // the December range (or a wide one further out)
CapRange staff_cap_range(const World& w, const std::string& team, int season); // the club's staff's read
// The cap a club plans with: exact once announced, else its staff's range at the GM's aggression (low end to midpoint).
Money planning_cap(const World& w, const std::string& team, int season);
// flat | normal | big: the club's read of a season's growth (announced: its year type; a TV jump reads big).
std::string cap_outlook(const World& w, const std::string& team, int season);
// The planned growth a year over `years` seasons from `from` (contract raises follow it).
double planned_cap_growth(const World& w, const std::string& team, int from, int years);
// A signed TV deal's jump lands in `season` (the cap rises well beyond the usual).
bool tv_jump_in(const World& w, int season);
std::string cap_best_rater(const World& w, const std::string& team, double* rating = nullptr);

// ---- the cash floor (#17 section 7)
struct FloorTracker {
    int first = 0, last = 0;
    Money floor = 0;          // 90 % of the block's caps (projected for seasons not announced)
    Money cashSoFar = 0;      // paid in earlier seasons of the block
    Money dueThisSeason = 0;  // this season's cash: paid so far plus still due on today's contracts
    Money yearlyNeed = 0;     // what each season left after this one still has to pay
    double pace = 1;          // (cash so far + this season) / the floor's share to date
    std::string word;         // On track | Behind | Short
};
FloorTracker floor_tracker(const World& w, const std::string& team);
// The new block: a team short of the last block's floor pays the shortfall to its players; the owner pays it,
// outside the budget, and it costs the GM's Money standing.
void cap_floor_settle(World& w, int season);

// The export: the cap table's columns (announced, projected), the TV deal, the floor tracker.
Json cap_economy_view(const World& w, const std::string& team);

} // namespace fmgmt
