#pragma once

// #8 Mentoring and the personality drift limits (group 7 G5; docs/design/proposals/08-mentoring.md, the Refresh
// overrides; data locker/mentoring.json).
//
// Position-room groups with dilution, no caps (M3). Effectiveness from the mentor (leadership, professionalism,
// years, standing, success) and the mentee (coachability, ego), their tie, the heir problem (x0.5). It moves the
// mentee's mental growth (x up to 1.1, by a growth factor from the overall gap, same room only) and his personality
// toward the mentor's. The shared drift budget (M11): mentor, room and team pulls, summed and held to per-season
// limits by age; events never move personality. Head coaches assign (staff suggest), at the cut-down and when
// something changes; staff flag a bad influence through their Character read.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

std::string mentoring_room(const World& w, const Player& p);          // QB, RB, WR, TE, OL, DL, Edge, LB, DB ("" = none)
bool can_mentee(const World& w, const Player& p);
bool can_mentor(const World& w, const Player& mentor, const Player& mentee);
double mentor_effectiveness(const World& w, const std::string& team, const Player& mentor, const Player& mentee); // 0-1, before dilution
double mentor_dilution(const World& w, const std::string& team, const std::string& mentorId); // by his mentee count
std::string mentor_fit_word(const World& w, double effXdilution);
// The mentee's mental column multiplier from his mentor (1.0 = none).
double mentoring_mental_mult(const World& w, const Player& p);
// Assign (or set) a mentor; "" if done or why not. The head coach's pick: mentoring_assign.
std::string set_mentor(World& w, const std::string& team, const std::string& menteeId, const std::string& mentorId);
void mentoring_assign(World& w, const std::string& team); // the head coach fills rooms (staff never pick a worse example)
void mentoring_week(World& w);                             // drift (every player, shared budget), bonds, flags, endings
void mentoring_cutdown(World& w);                          // graduations and new assignments
void mentoring_new_league_year(World& w);                  // the per-season drift budget resets
// The per-season drift limit for his age (a trait).
double drift_limit(const World& w, int age);
// Is he paired with this player (mentor and mentee either way)?
bool mentoring_pair(const World& w, const std::string& team, const std::string& a, const std::string& b);

} // namespace fmgmt
