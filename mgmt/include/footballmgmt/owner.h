#pragma once

// The owner (Topic 6 A, O1-O2, U3-U4; MG31): personality on five scales (a little fogged at first), tiered
// goals and a multi-year vision, standing as a 5-step label with a trend, an emergency meeting, warnings and
// firing, the end-of-season review with one money pitch, and at most two one-off talks a season.

#include <string>

#include "footballmgmt/world.h"

namespace fmgmt {

void owner_init(World& w);                                      // at the franchise start
void owner_new_league_year(World& w);                           // goals for the year, talks reset
void owner_week(World& w, const std::string& team);             // after a game: standing, meetings, firing
void owner_review(World& w);                                    // season end: any club's review still due
// #16 section 2: one club's review, the day after its last game: report card, verdict (a warning first), pitch,
// the resume's season line, the seat's contract
void owner_review_team(World& w, const std::string& team);
std::string owner_talk(World& w, const std::string& team, const std::string& topic); // yes | no | yes_if:<goal> | "" (none left)
std::string standing_label(const World& w, double standing);
std::string standing_trend(const World& w, const std::string& team);
int owner_scale_seen(const World& w, const std::string& team, const std::string& scale); // the GM's read (fogged)
void fire_gm(World& w, const std::string& team, const std::string& reason);
// A vision kind's metric for a team now; `known` = false when owner.json names a kind with no rule.
double owner_vision_metric(const World& w, const std::string& team, const OwnerGoal& v, bool& known);

} // namespace fmgmt
