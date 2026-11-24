#pragma once

#include <functional>
#include <memory>

#include "footballmgmt/roster.h"

namespace fmgmt {

// The franchise simulation (Topics 3-6): owns the definitions and the World, and moves it one day at
// a time. Every day: that day's league events (league year, draft, cut-down, games, ...), then the AI
// teams' roster work, then waivers, then the milestone hooks.
class Franchise {
public:
    Franchise(const DataDir& dir, const LeagueGenOptions& opt);
    Franchise(const Franchise&) = delete;
    Franchise& operator=(const Franchise&) = delete;

    DataDir dir;
    PlayerDefs pd;
    GeneratorData gen;
    std::unique_ptr<World> world;

    World& w() { return *world; }
    const World& w() const { return *world; }

    void advance_day();
    void advance_day_checked(const std::function<void(const World&)>& endOfDay);
    // Runs until `day` (exclusive). `everyDay` is called after each simulated day (tests check legality there).
    void run_until(int day, const std::function<void(const World&)>& everyDay = {});
    void run_league_year(const std::function<void(const World&)>& everyDay = {}); // to the next league year's first day
};

// --- pieces of the day, exposed for tests and later milestones
void begin_league_year(World& w, int season); // accrual, development, aging, retirements, contracts roll (later), schedule
void play_game_day(World& w);                 // the regular-season games of today
void play_playoffs_if_due(World& w);
void ai_roster_daily(World& w);               // roster AI for every team (IR, holes, poaching, protections)
void ai_cutdown(World& w);                    // to 53 on cut-down day
void ai_form_practice_squads(World& w);
int ai_position_moves(World& w);              // MG22A: staff-suggested moves (CB to S) at the new league year; returns how many
void ai_offseason_fill(World& w);             // after the draft: undrafted free agents to the 90
void ai_season_end(World& w);                 // futures deals; practice squads dissolve
// Contract work (ai_contracts.cpp): stay cap-legal, tags, options, honours; stand-ins for re-signing and
// free agency until MG20 / MG21.
bool ai_make_cap_room(World& w, const std::string& team, Money need, bool allowRelease = true);
void ai_cap_compliance(World& w);
int ai_dead_weight_cuts(World& w); // #40 A1 / #10: dead weight released at the new league year when the planner prices it
int ai_front_load(World& w);
// #40 A8: the undrafted scramble (signs up to `target` a team); returns how many signed
int udfa_scramble(World& w, int target);
// a team's practice-squad / roster-fill value of a player (young players with room to grow)
double ps_value(const World& w, const Player& p, const std::string& team); // MG24P: well under the cap before camp -> front-load multi-year deals
Money front_load_contract(World& w, const std::string& id, Money budget); // later base salaries into this season; returns what moved
void ai_tags(World& w);
void ai_fifth_year_options(World& w);
void award_honours(World& w);
// Players the AI would keep at a position, best first (healthy, active roster).
std::vector<Player*> keepers(World& w, const std::string& team, const std::string& group);
// The group the AI fills first (below its minimum, then the audit's top need, then the thinnest open group).
std::string neediest_group(World& w, const std::string& team);
// Fill the 53 from the practice squad or free agents (the neediest group first).
void fill_active_roster(World& w, const std::string& team);
// The lowest-value player the AI would cut to make room (never a locked or last-at-minimum player).
Player* cut_candidate(World& w, const std::string& team, const std::string& groupHint = "");

} // namespace fmgmt
