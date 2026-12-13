#pragma once

// #58 poaching and roster games (proposals/58-poaching-roster-games.md).
//
// A1 Poaching by reasons: the Tuesday after each game a team looks at its neediest group, and a practice-squad player
// there whose value to it beats its weakest by a margin is a target; whether it acts this week is odds on the value gap
// and the GM's lean (#44: rebuilding GMs poach more), replacing the flat weekly roll. The offer is a real 53-man
// contract (#45). The original team then has a keep window (the next day): promote him to its 53, raise his
// practice-squad pay, or let him go (AI by value; your team: a to-do with the staff's pick, or delegate). Then the
// player chooses, by the answer, his loyalty and where he'd sit on each depth chart. "Sign off practice squad" for you
// is the same path (poach_offer).
// A2 Stashing: cutting a player you'd like back on the practice squad; if he clears waivers he comes back by odds
// (loyalty, and how many other teams would sign him), else he's open to all. The cut-down export shows both chances.
// A3 Waiver claims by value after contract cost and need; rare blocking claims against a division rival.
// Settings: roster/roster_games.json.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// his place at his group on `team` by that team's value (1 = best), counting him in
int group_rank(const World& w, const std::string& team, const Player& p);
// the chance `team` acts on a target this week, from the value gap over its weakest at the group and its GM's lean
double poach_chance(const World& w, const std::string& team, double gap);
// Make a poaching offer (rules checked: protection, next opponent, roster room, cap). "" when made; the original team's
// answer comes in its keep window (AI now; your team: a to-do item unless your roster moves are delegated).
std::string poach_offer(World& w, const std::string& team, const std::string& playerId);
// The staff's pick for the original team: promote | raise | let_go (and the reason).
std::pair<std::string, std::string> staff_poach_pick(const World& w, const std::string& team, const Player& p);
// Your answer to a poaching offer for one of yours (promote | raise | let_go). "" or why not.
std::string answer_poach(World& w, int offerId, const std::string& answer);
// The chance he stays, given the original team's answer.
double poach_stay_chance(const World& w, const World::PoachOffer& o, const std::string& answer);
// Daily: offers whose window has closed are settled (the answer applied, the player chooses).
void poach_daily(World& w);
// Weekly (the Tuesday after the game): AI teams poach by need, value gap and odds.
void ai_poach_week(World& w);

// A3: his value to `team` after the cost of his contract (claiming takes it on).
double claim_value(const World& w, const std::string& team, const Player& p);
// A3 (Rob 2026-12-02): `team`'s guess (0-1) that `rival` will claim him, from what it can see: the rival's healthy depth
// at his group, whether it just filled that need, his contract, and `team`'s own scouts' read of him and of the rival's
// players (a player it knows badly is guessed more loosely). Likely only when the rival is short of its minimum there
// (a rival with full depth: at most 0.11, fitted to the cut-down). It never reads the rival's real claim decision.
double guessed_claim_want(const World& w, const std::string& team, const std::string& rival, const Player& p);
// A3: may `team` claim him mainly to block a division rival just behind in the order that it guesses wants him (at
// "Likely" or better)? `rival` gets that team's id. No other team's claims are read, the human team's included.
bool blocking_claim(const World& w, const std::string& team, const Player& p, const std::vector<std::string>& order, std::string* rival = nullptr);

// A2: would `team` stash this cut (PS-eligible and close to its weakest kept at the group)?
bool would_stash(const World& w, const std::string& team, const Player& p);
// A2: how many cuts a team stashes at the cut-down (its best stashable cuts)
int stash_limit(const World& w);
// A2: the chance he comes back to `team`'s practice squad if he clears waivers (the real odds: other teams' own reads).
double stash_return_chance(const World& w, const std::string& team, const Player& p);
// The fog (Rob 2026-12-06): the same odds as `team`'s staff estimate them, from what it can see (its own read of him and
// of the other teams' healthy players at his group). The cut-down screen shows this.
double stash_return_estimate(const World& w, const std::string& team, const Player& p);
// The weakest healthy player at `group` on `team`, as `viewer` reads him (0 if none).
double visible_weakest(const World& w, const std::string& viewer, const std::string& team, const std::string& group);
// A2: he cleared waivers; a stashing team gets him back by odds (signed to its practice squad), else he's open.
void stash_cleared(World& w, const std::string& playerId);
// A stash back to `team`'s practice squad, if he comes (the staff's move; the staff pop-up's fix for a held club)
std::string stash_return(World& w, const std::string& team, const std::string& playerId);
// A2/#12: the teams `fromTeam`'s staff think would claim him (his claim value as it reads him against each team's
// weakest healthy player there as it reads them), best first, up to the setting's `takers`. Never another team's own read.
std::vector<std::string> likely_takers(const World& w, const std::string& fromTeam, const Player& p);

} // namespace fmgmt
