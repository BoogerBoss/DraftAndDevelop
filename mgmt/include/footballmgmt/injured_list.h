#pragma once

// #82 Injured-list choices (docs/design/proposals/82-injured-list.md). Settings: data/health/injured_list.json (every
// number a placeholder). No stashing: only a player the doctor expects to miss the IR minimum can go on IR.
//   A1 IR or keep active: the doctor's read (his expected games out, a range), the suggestion and its cost;
//   A2 when to designate him to return: designating opens the practice window (21 days) and uses one of the season's
//      returns; he must be activated inside it or he stays on IR for the season; the doctor's odds he's ready in time;
//      the staff warn when the returns go fast;
//   A3 camp lists: at the cut-down, a player hurt since before camp can go on PUP (NFI for a college injury) instead of
//      IR: he doesn't count toward the 53 and comes back after the list's minimum games without using a return;
//   A4 AI teams make the same choices from the same doctor's read, valuing the roster spot by need.
//   Part B: the Injuries and medical screen's four tabs (injury_screen).

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// The doctor's expected games out (the middle of the range the team sees; the true games when no range was set).
double doctor_expected(const PlayerFile& f);
// The doctor's chance he's ready (no games left) inside a practice window opened today.
double ready_in_window(const World& w, const PlayerFile& f);

struct IrAdvice {
    std::string playerId;
    double lo = 0, hi = 0, expected = 0; // the doctor's read (games)
    bool canGoOnIr = false;              // expected at least the IR minimum
    std::string suggest;                 // ir | active
    std::string cost;                    // the line on the cost ("IR uses a return designation if he's back this season; 6 of 8 left")
    int returnsLeft = 0;
};
IrAdvice ir_advice(const World& w, const std::string& team, const std::string& playerId);
// The A1 move itself (roster cover's to-do, Rob 2026-12-09): IR now, back this season when the doctor and the team's
// return designations allow. "" or why not.
std::string place_on_ir_now(World& w, const std::string& team, const std::string& playerId);

// A2: open his practice window (uses one of the season's returns). "" or why not.
std::string designate_for_return(World& w, const std::string& team, const std::string& playerId);
struct WindowState {
    bool open = false;
    int day = 0, length = 0; // "practice window: day 9 of 21"
    double readyOdds = 0;    // the doctor's odds he's ready by the window's end
    std::string readyWord;   // the likelihood word
};
WindowState window_state(const World& w, const std::string& playerId);
// The staff's warning when returns go faster than the season ("" when not).
std::string designation_warning(const World& w, const std::string& team);
int returns_left(const World& w, const std::string& team);

// A3 at the cut-down: the camp list (PUP, or NFI for a college injury) for a player hurt since before camp, "" if he
// can't go on one.
std::string camp_list_for(const World& w, const std::string& team, const Player& p);

// A4: the AI at the cut-down (camp lists, IR) and each day in season (IR or active, designations, activations,
// windows that ran out). The windows that ran out are closed for every team (yours too).
void ai_cutdown_reserve(World& w, const std::string& team);
void injured_list_daily(World& w, const std::string& team, int remainingGames);

} // namespace fmgmt
