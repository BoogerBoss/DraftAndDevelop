#pragma once

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// Roster rules (Topic 3 A, pro rules review 04, MG16). Every move goes through these operations; each
// checks the rules first and returns "" on success or the reason it is not allowed (nothing changes
// then). AI teams use exactly the same calls.

// --- moves
std::string sign_player(World& w, const std::string& team, const std::string& id, Status to, const std::string& kind = "sign");
std::string release_player(World& w, const std::string& team, const std::string& id, const std::string& why = "");
std::string claim_player(World& w, const std::string& team, const std::string& id);
std::string sign_to_practice_squad(World& w, const std::string& team, const std::string& id);
std::string promote_from_practice_squad(World& w, const std::string& team, const std::string& id); // PS -> active 53
std::string poach_player(World& w, const std::string& team, const std::string& id);
// #58: why `team` can't make a poaching offer for him now ("" when it can): protected, or next week's opponent (a full
// roster doesn't block it: the poaching team cuts to make room if he accepts). (poach_player signs him; roster_games.h's poach_offer runs the keep window and his choice first.)
std::string poach_blocked(const World& w, const std::string& team, const std::string& id);              // another team's PS -> our 53
std::string elevate_player(World& w, const std::string& team, const std::string& id);            // PS -> game day
std::string unelevate_player(World& w, const std::string& team, const std::string& id);          // takes an elevation back (game-day check-in)
std::string place_on_reserve(World& w, const std::string& team, const std::string& id, Reserve list, bool designateForReturn = false);
std::string activate_from_reserve(World& w, const std::string& team, const std::string& id);
std::string set_protected(World& w, const std::string& team, const std::vector<std::string>& ids); // all indefinitely
// Queue 7 (#12, Rob 2026-11-21): the pro weekly rule. Protect one practice-squad player for a length: weeks 0 =
// indefinitely, 1 = this week only, N = this week and the next N - 1. At most practiceSquadProtected at a time;
// protecting someone already protected changes his length.
constexpr int kProtectIndefinitely = 1000;
std::string protect_player(World& w, const std::string& team, const std::string& id, int weeks);
std::string unprotect_player(World& w, const std::string& team, const std::string& id);
void expire_protections(World& w, int week); // protections whose last week is before `week` end
std::string sign_futures(World& w, const std::string& team, const std::string& id);

// --- questions
bool vested(const World& w, const std::string& id);               // 4+ accrued seasons
bool practice_squad_veteran(const World& w, const std::string& id); // more accrued seasons than the PS limit allows for restricted spots
std::vector<std::string> waiver_order(const World& w);              // claim priority, best first
int roster_limit_count(const World& w, const std::string& team);            // who counts to the limit now (the 90 or the 53)
int roster_limit(const World& w);                                   // 90 in the offseason, 53 after the cut-down
int roster_count(const World& w, const std::string& team);           // players counting against that limit today
// The game-day actives: 48 if 8 offensive linemen are active, else 47 (+ an emergency third QB when the
// rule is on). Healthy players only; elevated practice-squad players included.
struct GameDay {
    std::vector<std::string> actives;
    std::string emergencyQb;
    int offensiveLinemen = 0;
};
GameDay game_day_actives(const World& w, const std::string& team);
// The head coach's 48 (the policy minimums first, then the best), whatever you set (Rob 2026-12-08: the check-in's proposal).
GameDay staff_game_day_actives(const World& w, const std::string& team);

// --- legality: every problem in the world right now (empty = legal). Used by tests every simulated day.
std::vector<std::string> check_rosters(const World& w);

// --- daily processing
void process_waivers(World& w);   // claims after the claim period, by priority; unclaimed players become free agents
void revert_elevations(World& w); // the day after a game

} // namespace fmgmt
