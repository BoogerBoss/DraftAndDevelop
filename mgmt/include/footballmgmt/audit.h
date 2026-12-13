#pragma once

// The AI GM's weekly roster audit (#10 section 1, step 1; AV7): one needs list per team from its own projected depth
// chart (projection.h, the #11 engine): holes now / next season / later, short groups, cap trouble, surplus and dead
// weight, each with a reason in words. Every channel (free agency, trades, waivers, the draft board, roster fills)
// reads this list instead of counting heads itself, and a need filled this week is closed (no double-filling).
// Settings: ai/valuation.json `audit`.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct Need {
    std::string group;
    int when = 0;        // 0 this season, 1 next season, 2 later
    double urgency = 0;  // starters missing x the season's weight (+ bodies short of the minimum)
    std::string reason;  // "no starter-quality CB after this season", "starting LT out 6 weeks", "short at S"
};

struct RosterAudit {
    int day = -1;
    std::vector<Need> needs;             // most urgent first
    std::vector<std::string> surplus;    // players beyond the group's starters + its depth, starter quality
    std::vector<std::string> deadWeight; // paid well over their market and projected below a starter
    Money capGap = 0;                    // next season's commitments over its budget (0 = none)
};

// The team's audit (its own view; cached per day).
const RosterAudit& roster_audit(const World& w, const std::string& team);
void roster_audit_forget(std::uint64_t serial); // a copy's audits dropped when it goes (as projection_forget)
// #109 4: rebuilds the team's audit now (the draft refreshes its needs after every pick, on the same day).
void roster_audit_refresh(const World& w, const std::string& team);
// How much a group is needed: this season's urgency + the next seasons' at their weights.
double need_level(const World& w, const std::string& team, const std::string& group);
// The most needed group with the need still open this week ("" if none).
std::string top_need(const World& w, const std::string& team);
// A need at a group counts as filled for `audit.filledDays` after the team signs, claims or trades for a player there.
bool need_open(const World& w, const std::string& team, const std::string& group);
// The reason line for a group's top need ("" if none).
std::string need_reason(const World& w, const std::string& team, const std::string& group);

} // namespace fmgmt
