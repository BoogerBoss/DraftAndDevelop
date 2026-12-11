#pragma once

// #128 Individual offseason plans (proposals/128-offseason-plans.md; the person Bible's weight entry wins where they
// differ). Numbers: data/practice/practice.json "offseasonPlan" (placeholders, marked "placeholder (#128)").
//
// The plan step comes at season's end, after the futures to-do (#81 A4): each player's S&C and position coaches
// suggest one #133 individual training option (or a weight goal: Put on / Cut weight, 3 / 6 / 9 lb), with a reason;
// you apply one to the whole team or a position group, change any player, or leave it all to the staff. AI teams set
// theirs at the season's end by the same rules (size picks by position fit and the coordinator's scheme).
// Two parts: on his own from season end to phase 1 (his plan x work ethic, counted double, x professionalism; no
// coaching), then with your coaches through phases 1-3 (attended days: S&C coach, position coach and the weight room;
// skipped days are his own work). The plan runs to the end of OTAs (the day before the mandatory minicamp).
// Check-ins: at phase 1 (the position coach's read of his winter: on track / behind / ahead, fogged; change the goal
// or have a word, a #6 talk) and at camp (the result: Met / Partly / Missed, the weight change and the ratings it
// moved). A badly missed Cut weight goal raises the odds he reports out of shape (#32). Weight moves only here, never
// outside his body group's limits, and is fixed from camp to the season's end.

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/practice.h"
#include "footballmgmt/world.h"

namespace fmgmt {

// --- the window
// The season a plan made today leads into (season end onwards: next season; before it: this one).
int plan_year_now(const World& w);
// His plan is running today (set for this plan year, and before the end of OTAs).
bool plan_active(const World& w, const PlayerFile& f);
// The part of the plan today: "own" (season end to phase 1), "team" (phases 1-3) or "" (no plan window).
std::string plan_part(const World& w);
// The individual training focus the weekly step reads: his plan's option while it runs, else his #133 option.
const std::string& training_focus_now(const World& w, const PlayerFile& f);

// --- options and limits
// The options a plan may hold for him: #133's offered list (less a position change, which runs through camp and the
// season) plus the weight goals his body allows.
std::vector<const TrainingOption*> plan_offered(const World& w, const Player& p);
// The weight goals allowed (signed lb: +3 +6 +9 -3 -6 -9, as his position and frame allow; a cornerback only 3 lb
// either way; never past his body group's limits). Empty = none.
std::vector<int> plan_weight_goals(const World& w, const Player& p);
// "a little weight" / "weight" / "a lot of size" (put on), "a little" / "weight" / "a lot" (cut).
std::string plan_goal_label(const World& w, int goalLb);
// The ratings a weight change moves, per the person Bible (per 3 lb: strength +1.5, anchor +1 for linemen or leg
// drive +1 for carriers, speed -1, quickness -1; the reverse for a loss). rating index -> points.
std::map<int, double> plan_weight_effects(const World& w, const Player& p, int changeLb);

// --- suggestions and setting
struct PlanSuggestion {
    std::string option;   // "" = none; "weight" with goalLb
    int goalLb = 0;
    std::string coach, reason;
};
PlanSuggestion plan_suggestion(const World& w, const std::string& team, const Player& p);
// Sets his plan: option "" clears, "staff" = his coaches' suggestion; "weight" needs an allowed goal. "" = done, else
// why not. Only from the team's plan step (after the futures) to the end of OTAs.
std::string set_offseason_plan(World& w, const std::string& team, const std::string& playerId, const std::string& option, int goalLb = 0, bool byUser = true);
// One plan for a position group ("" = the team): every player it is allowed for takes it. How many took it.
int apply_offseason_plan(World& w, const std::string& team, const std::string& group, const std::string& option, int goalLb = 0, bool byUser = true);
// The phase-1 word (#6): a talk on his plan (approach as talks.h); a landed word lifts his programme work, a backfire
// lowers it. Returns the talk's outcome ("" = no plan or no such player).
std::string plan_talk(World& w, const std::string& team, const std::string& playerId, const std::string& approach, const std::string& speaker = "you");

// --- the calendar (called by the day loop)
// Daily: a team's plan step once its season is over and its futures to-do is answered (AI teams at once; logs
// "offseason_plans"); the phase-1 check-in (logs "plan_checkin"); the plan's end at the end of OTAs (the result, the
// weight and its ratings).
void offseason_plans_daily(World& w);
// Weekly (the development step): each running plan's week of work, on his own or with the coaches.
void offseason_plans_week(World& w);
// At camp (before out of shape is rolled): the result check-in (logs "plan_result" a player, "plan_results" a team).
void offseason_plans_camp(World& w);
// The out-of-shape nudge for a badly missed Cut weight goal (training_camp_start adds it to his chance).
double plan_out_of_shape_nudge(const World& w, const PlayerFile& f);

// --- what you see
// One player's plan: option, label, goal, set by, the suggestion, the options and weight goals offered, the phase-1
// read, the result with the weight change and the ratings it moved.
Json plan_view(const World& w, const std::string& team, const Player& p);
// The team's plan step: every rostered player's plan_view, the counts (weight goals, set by you), the open window.
Json plans_view(const World& w, const std::string& team);
// The season's plan results over the league (soak): met / partly / missed shares, weight goals by step and group.
Json plans_summary(const World& w);

} // namespace fmgmt
