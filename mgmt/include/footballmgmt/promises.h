#pragma once

// #7 Promises with conditions (group 7 G3; docs/design/proposals/07-conditional-promises.md, the Refresh overrides;
// data contracts/negotiation.json `promises`).
//
// A promise = a commitment (start, role, snap share, start next season, start when X leaves, extension talks,
// extension, no trade, keep a teammate) + an optional condition on a visible measure (game grades, conduct) + a window
// + a delivery deadline once met. Internal only: between you and the player (R1). Checked weekly after games, not at
// season end. Start promises are judged over the window: kept when he starts about 85 % of the games he's available
// for; injuries and suspensions are excused (R4). Close enough counts (R9): a shortfall inside his tolerance is kept,
// past it a partial break growing to the full break at 25 % short. Keeping and breaking are reasons (R5): on his tie
// with you (#5), his morale, the team's credibility; buy-in follows through the tie (#87). No caps (R6): belief in a
// promise falls as you promise more. Trade tags are messages to other GMs only (no promise, no cost).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct PromiseSpec {
    std::string commitment;      // start | role | snap_share | start_next_season | start_when | extension_talks | extension | no_trade | keep_teammate
    std::string param;           // role: the slot (LT, SLOT, ...); start_when / keep_teammate: the other player's id
    double share = 0;            // snap_share: the share promised (0-1)
    std::string measure;         // "" (none) | grade (his game grades' average) | conduct (no fines)
    double target = 0;           // grade: the average to reach
    int windowGames = 0;         // the condition's window (games he plays; injuries extend it up to double)
    int dueSeason = 0;           // 0: this season (next season for start_next_season)
};

// Makes a promise ("" or why not). The old three kinds (start, no_trade, extension) are unconditional specs.
std::string make_promise(World& w, const std::string& team, const std::string& playerId, const PromiseSpec& spec);
// After each game week, for a team that played: progress, conditions met, deliveries, windows that ended.
void promises_week(World& w, const std::string& team);
// The placeholder game grade (0-100) for each player who played (until the sim hands back per-play grades).
void record_game_grades(World& w, const std::string& team);
// Must the staff start him (an open start promise that is unconditional or met)? Used by the depth chart.
bool promised_start(const World& w, const std::string& team, const std::string& playerId);
// Would benching him break a promise? The warning line to show first ("" = no).
std::string promise_warning(const World& w, const std::string& team, const std::string& playerId);
// His belief in it (0.1-1): form against the target, his ego, the open promises to the same job and the team's total.
double promise_belief(const World& w, const std::string& team, const std::string& playerId, const PromiseSpec& spec);
// The share off his ask a promise is worth in talks: base x credibility / 100 x belief.
double promise_value(const World& w, const std::string& team, const std::string& playerId, const PromiseSpec& spec);
// The status word (On track, Behind, Met - deliver by ..., Kept, Broken, Missed, Void) and the progress line.
std::string promise_status_word(const World& w, const Promise& p);
std::string promise_progress(const World& w, const Promise& p);
// He was traded: an open no-trade promise breaks (after he met its condition: the bigger break); the rest go void.
void promise_traded(World& w, const std::string& fromTeam, const std::string& playerId);
// His recent form: the average of his last n game grades (no games: what his level suggests). Targets read it.
double promise_form(const World& w, const std::string& playerId, int n = 4);
// His tolerance for a shortfall (share; base 5 %, morale, personality, winning).
double promise_tolerance(const World& w, const Promise& p);

} // namespace fmgmt
