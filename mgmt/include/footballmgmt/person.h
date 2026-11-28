#pragma once

// Group 8 (M0, approved 2026-11-26; docs/handoffs/group8-m0-person-plan.md): the person layer's shared pieces. A player
// who goes into coaching keeps his id; his person layer is copied once at retirement (staff_career.h). The pieces here
// exist once, in one form, for players and staff alike.

#include <string>
#include <vector>

namespace fmgmt {

// MG27: one dated mood reason (Topic 5 S3): a true size that fades to nothing over fadeDays. Players' morale and,
// since #13, staff morale (S1: one word for both) use it.
struct MoodReason {
    int day = 0, fadeDays = 28;
    std::string kind, cause, team;
    double size = 0;
    double vented = 0; // #6: the share that no longer counts toward pressure (a break aired it)
};

// #13 / #68: one past or present job. `team` is a club id; a job away from the league (college, a playing career
// elsewhere) has an empty team and a `place` ("a mid-level college"). `to` = 0: he still holds it.
struct CareerJob {
    int from = 0, to = 0;   // seasons
    std::string team, role, place;
    std::string note;       // a short line of what happened ("unit ranked 4th", "fired")
};

} // namespace fmgmt
