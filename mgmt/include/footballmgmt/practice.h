#pragma once

// Practice, rust and training (Topic 4 B, P1-P2, T2-T4; MG25; #22 practice types; #32 rust, fatigue and wear).
//
// A day has three blocks: two sessions (a level - full pads, shells, helmets, walkthrough, classroom, strength
// and conditioning, recovery - and a focus) and block 3 extra work. A week is 7 days to the game; game days,
// away Saturdays and the day off have fixed shapes; byes and camp run the same block loop. Each session trains
// ratings (half the level's Standard, half the focus), scaled by the player's practice group and the rep plan,
// his participation (Full / Limited / DNP) and his fatigue; it adds fatigue, wear and injury risk and clears
// rust. Each player gets a weekly practice grade. The yearly development step reads the season's practice
// through practice_growth(); the future weekly step (progression.md) will read the same units week by week.
// Sim hooks: effective ratings with rust (rusted_rating), fatigue / wear / rust per player.

#include <array>
#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// --- planning and limits (#22 sections 8-10)
// A preset by name ("standard", "no_pads", "recovery", "development", "bye", "camp_balanced", ...).
PracticeWeek practice_preset(const World& w, const std::string& name);
// The AI's (or delegation's) plan for this week: bye, recovery, development or standard / no pads, padded
// practices spread evenly, travel on an away Saturday. Always legal.
PracticeWeek plan_practice_week(const World& w, const std::string& team, int week);
// Checks a week against the practice rules ("" = legal; otherwise one line saying why).
std::string check_practice_plan(const World& w, const std::string& team, const PracticeWeek& plan, int week);
// The limits bar: padded used / season, early weeks used, double weeks left, the latest week's longest day.
std::string practice_limits_line(const World& w, const std::string& team);

// --- running it
// Runs a week of practice for a team (called on game day, before the games; a team on a bye runs its bye week).
void practice_week(World& w, const std::string& team, int week);
// Camp, day by day from camp to the cut-down (call every day; does nothing outside camp).
void practice_daily(World& w);
// At camp: who reports out of shape (#32 5b). At the cut-down: the camp's summary.
void training_camp_start(World& w);
void training_camp_end(World& w);
// After a game: snaps clear rust and add game load to fatigue; idle healthy players gather rust.
void rust_after_game(World& w, const std::string& team, const std::map<std::string, double>& snapShares);

// --- what it gives
// Placeholder-result effects: install quality (strength points) and the starters' rust (points lost).
double install_edge(const World& w, const std::string& team);
double rust_penalty(const World& w, const std::string& team);
// A rating with rust applied (technical and mental ratings dip with the rust level).
double rusted_rating(const World& w, const Player& p, int ratingIndex);
// The one interface development reads: per area the season's practice quality (units against the
// reference x the mean grade factor), per rating its emphasis, and season wear's physical multiplier.
struct PracticeGrowth {
    std::array<double, 3> area{1.0, 1.0, 1.0};
    std::vector<double> emphasis; // per rating (empty = even)
    double physicalWear = 1.0;
    double meanGradeFactor = 1.0;
};
PracticeGrowth practice_growth(const World& w, const Player& p);
double practice_quality(const World& w, const std::string& playerId); // the mean of practice_growth's areas
// A player's weekly practice grade (progression 5d): personality, coaching, mood, health, scheme understanding (#3),
// off weeks (#31). -1 when he did not practise.
double practice_weekly_grade(const World& w, const std::string& team, const Player& p, int fullDays, int limitedDays);
// Grades and words.
double practice_grade_factor(const World& w, double grade);
std::string fatigue_word(const World& w, double f);
std::string wear_word(const World& w, double wear);
std::string rust_word(const World& w, double rust);
// A player's practice group this week: 0 first team, 1 second, 2 scout (depth chart, then overrides).
int practice_group(const World& w, const std::string& team, const std::string& playerId);

// --- individual training (#22 section 6)
// The quality a player gets (0-1) from his position coach and coordinator (x the coach's load).
double individual_quality(const World& w, const std::string& team, const Player& p);
// Block 3's share of days he stays after practice (personality, mood).
double extra_work_benefit(const World& w, const Player& p);
void ai_individual_training(World& w);      // at camp: who trains individually (a rating group or retraining)
void offseason_programme_end(World& w);     // when phase 3 ends: adherence x quality -> rating gains
void practice_new_league_year(World& w);    // season counters reset (after development read them)
// At the season's end: padded practices used, limits broken, practice injuries' share, out of shape, peak wear by
// group, teams stuck tired, extra work by personality, the mean weekly grade (the soak reads it).
Json practice_season_summary(const World& w);

// --- joint practices in camp (#19)
// Books a partner (rules: partners, days, host at most one, travel tier; the partner's coach must work with
// yours; the first camp slot both have free). "" = booked.
// `chosen`: you booked it in the Preseason plan (Rob 2026-12-07: whoever you want; the other club doesn't refuse).
std::string book_joint_practice(World& w, const std::string& team, const std::string& partner, bool host, bool chosen = false);
// The Preseason plan's booking (the end of offseason programme day 1, preseason.h): every team whose booking is
// delegated to the head coach (AI teams always) books 0-2 partners, around what's already booked.
void joint_practices_book(World& w);
// The two head coaches' relationship (09 5h, seeded): "liked", "neutral" or "hostile".
std::string head_coach_relation(const World& w, const std::string& a, const std::string& b);

} // namespace fmgmt
