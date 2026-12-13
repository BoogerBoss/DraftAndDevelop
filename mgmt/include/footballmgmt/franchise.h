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
    // M1 saves: the definitions and an empty World, for a load to fill (no league is generated)
    struct Empty {};
    Franchise(const DataDir& dir, Empty);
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
void ai_cutdown(World& w);
void ai_cutdown_team(World& w, const std::string& team); // one club's cut-down (the staff pop-up's fix; ai_cutdown skips a held club)                    // to 53 on cut-down day
void ai_form_practice_squads(World& w);
int ai_position_moves(World& w);              // MG22A: staff-suggested moves (CB to S) at the new league year; returns how many
// the staff pop-up's one-time fix for a held club's move (from/to as the move's entry): "" or why not
std::string position_move_now(World& w, const std::string& playerId, const std::string& from, const std::string& to);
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
void ai_fifth_year_options(World& w, const std::string& only = ""); // only: one club (the staff pop-up's fix)
void award_honours(World& w);
// Players the AI would keep at a position, best first (healthy, active roster).
std::vector<Player*> keepers(World& w, const std::string& team, const std::string& group);
// The group the AI fills first (below its minimum, then the audit's top need, then the thinnest open group).
std::string neediest_group(World& w, const std::string& team);
// Fill the 53 from the practice squad or free agents (the neediest group first).
void fill_active_roster(World& w, const std::string& team);
// The lowest-value player the AI would cut to make room (never a locked or last-at-minimum player; with healthyOnly,
// never an injured one: Rob 2026-12-08, room for cover never comes from releasing the hurt).
Player* cut_candidate(World& w, const std::string& team, const std::string& groupHint = "", bool healthyOnly = false);
// Roster cover (Rob 2026-12-08; docs/design/roster-injury-methodology.md). Game day, after the injury report and before
// the readiness roll: elevations by the doctor's odds, short groups first, then the total to the actives.
// elevate false (your 48 owned): the short-group count only; the elevations are your 48's to make (the staff's 48 lists them)
void cover_game_day(World& w, const std::string& team, int week, bool elevate = true);
// The Tuesday after a game: a group short of healthy players for a third straight game, with two out 2+ games, or with
// no one left to elevate gets a promotion or a signing for the season (room from the least valuable healthy player).
void cover_week(World& w, const std::string& team);
// A lasting hole's choices (your to-do, Rob 2026-12-09): the practice squad's best there, then up to 2 more free agents
// (the staff's pick among them first when it's a free agent). At most 3.
std::vector<std::string> cover_options(World& w, const std::string& team, const std::string& group);
// Who'd go to make room on a full 53 for cover at `group` (the least valuable healthy player, never one at `group`).
Player* cover_room_candidate(World& w, const std::string& team, const std::string& group);
// The move: room if the 53 is full, then the promotion or the signing (counted for the soak). "" or why not.
std::string cover_sign(World& w, const std::string& team, const std::string& group, const std::string& playerId);
// In season, daily: an AI practice squad below its size signs young players, the groups it keeps a body at first.
void practice_squad_restock(World& w, const std::string& team);
// Camp, every few days: an AI group too thin to practise signs camp bodies (a swap when the 90 are full).
void camp_bodies(World& w, const std::string& team);
// The regular-season week whose games are today (1-based), else 0.
int game_week_today(const World& w);
// A game day's morning (Rob 2026-12-08): every playing team's practice week and doctor's report, and the elevations.
// Once a day: the game-day check-in runs it before your game so you set your 48 on the report; play_game_day runs it
// otherwise. The readiness roll and the games come after.
void game_day_morning(World& w);

// #132 the schedule review
// Last season's win share by team (empty before the first season).
std::map<std::string, double> last_win_share(const World& w);
// The season's win share so far by team (every team, 0.5 before its first game).
std::map<std::string, double> win_share_now(const World& w);
// Q6: the schedule is released in mid-May (year.json "schedule_release"); before it the opponents are known but the
// dates aren't. True from the release day on (and in a league year without a release day).
bool schedule_released(const World& w);
// The fairness report of this season's schedule (strength of schedule on last season's records).
ScheduleFairness schedule_fairness_now(const World& w);

} // namespace fmgmt
