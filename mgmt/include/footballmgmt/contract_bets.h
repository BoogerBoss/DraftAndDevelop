#pragma once

// #45 contract structure, engine part two (A4-A7): contract bets (incentives and negotiated escalators, each side
// pricing them on its own odds), options and terms (team and player options, option bonuses, offsets), roles as a
// lever (Star, Starter, Rotation, Backup, Bottom of roster: expectations, steep odds below them, dealbreakers from
// personality, kept or broken through the season, voided by a trade or a claim) and how AI teams structure a deal (the
// cap planner, the GM's scales, his negotiation rating, the agent's style). Settings: contracts/structure.json `bets`,
// `options`, `roles`, `aiStructure`.

#include <string>
#include <vector>

#include "footballmgmt/contracts.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// --- A4 contract bets
extern const char* const kIncentiveTypes[7]; // snaps, starts, production, pro_bowl, all_league, playoffs, wins
// An incentive of `type` for `season` at the threshold the structure data sets for him (snaps: a share; production: his
// last season +10 %, ...).
Incentive make_incentive(const World& w, const Player& p, const std::string& type, int season, Money amount, bool escalator);
// The chance he clears it, as `viewer` sees it: a team id (its scouts' projection of him) or "" (his own belief).
double incentive_odds(const World& w, const Player& p, const Incentive& inc, const std::string& viewer);
// After its season: did he clear it (his season line, his team's record)?
bool incentive_earned(const World& w, const std::string& playerId, const std::string& teamId, const Incentive& inc);
// Likely to be earned (pro rule: by last season; nothing last season = not likely).
bool incentive_likely(const World& w, const std::string& playerId, const std::string& teamId, const Incentive& inc);
// The cap charge this season of a contract's likely incentives (cap_hit adds it).
Money likely_incentives(const Contract& c, int season);
// The new league year: settle last season's incentives (true-up), raise next season's base for earned escalators.
void settle_incentives(World& w, int prevSeason);

// Attach negotiated terms to a built contract: an escalator of `escalator` a year (earned in each season but the last,
// raising the next season's base) and a role term.
void add_terms(const World& w, const Player& p, Contract& c, Money escalator, const std::string& role);

// --- A5 options
// He may void his player-option season at the league year when his market (his belief) beats its pay by optOutMargin.
void player_options(World& w);
// A team decides its veteran team options at the option deadline by the cap planner's price; an exercised option's
// bonus prorates from that season.
void team_options(World& w, const std::string& only = ""); // only: one club (the staff pop-up's fix)
std::string decide_team_option(World& w, const std::string& playerId, bool exercise); // M3: one decision ("" or why not)
// A released player with offsets who signs elsewhere: his old team's dead money this season is reduced by his new pay.
void apply_offset(World& w, const std::string& playerId, const std::string& newTeam);

// --- A6 roles
extern const char* const kRoles[5]; // star, starter, rotation, backup, bottom (best first)
int role_rank(const std::string& role); // 0 star .. 4 bottom; -1 unknown
// The role he expects, from his self-belief and where that puts him on the team's chart.
std::string expected_role(const World& w, const Player& p, const std::string& team);
// What a role term does to his ask: meeting his expectation 1.0, one above a small discount, each step below steeply
// more; `dealbreaker` set when his playing-time preference and ego make two steps below a no.
double role_ask_factor(const World& w, const Player& p, const std::string& team, const std::string& offered, bool* dealbreaker);
// Was the role kept this season (snap share over the games he was available, by the role's line)?
bool role_kept(const World& w, const std::string& playerId, const std::string& role, int season);
// Season end: each role term checked; a broken one hurts his mood and his agent's relationship with the team.
void resolve_roles(World& w);

// The role term a team writes in for him: the one he expects, only when its own read of him meets it ("" none).
std::string team_role_term(const World& w, const Player& p, const std::string& team);

// --- A7 how AI teams structure a deal
struct AiStructure {
    std::string shape = "even";
    int voidYears = 0;
    int years = 1;
    Money escalator = 0;   // a negotiated escalator a year (0 none), for a player who believes more than the team does
    std::string role;      // a role term ("" none)
};
AiStructure ai_structure(const World& w, const std::string& team, const Player& p, Money apy, int years);

} // namespace fmgmt
