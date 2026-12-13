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
#include <map>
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
// M4: the week a team set itself (TeamFile::practicePlan / practiceWeeks / practiceRepPlan); false = none set, or it
// breaks the rules (then *why says why and the staff plan runs).
bool own_practice_week(const World& w, const std::string& team, int week, PracticeWeek& out, std::string* why = nullptr);
// The day a season week opens: the day after the last week's game (week 1: six days before its game). Past it, the
// week's practice is under way and locked (Rob 2026-12-13).
int week_opens(const World& w, int week);
bool practice_week_locked(const World& w, int week);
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
void ai_individual_training(World& w);      // at camp: every AI-set player takes his coaches' suggestion (#133)

// --- #133 individual training options (data/practice/practice.json "training")
struct TrainingOption {
    std::string id, label, area, kind = "ratings", coach = "position"; // kind: ratings | leadership | playbook | position | weight | rehab | maintenance
    std::vector<int> ratings;      // rating indexes (kind "ratings")
    bool offseasonOnly = false, enabled = true;
    int minAge = 0;
};
// The list, parsed once per data (throws on a rating key that isn't a rating: traits such as motor never train).
const std::vector<TrainingOption>& training_options(const World& w);
const TrainingOption* training_option(const World& w, const std::string& id); // nullptr = unknown
// The options offered to him: rating options his role uses (any rating in his role's weights), then the "Other"
// options that fit (leadership, playbook unless a specialist, a position change if his group has another role, rehab
// when hurt or owed points, maintenance at 30+). Offseason-only options (weight, #128)
// are never offered here: they are offseason plan goals (offseason_plan.h plan_offered).
std::vector<const TrainingOption*> training_offered(const World& w, const Player& p);
// The ratings his focus trains that his role uses (an option's ratings, or an old whole rating group); empty = none.
std::vector<bool> training_targets(const World& w, const Player& p, const std::string& focus);
// The ratings the shift reads: his role's, less the never-trained list.
std::vector<bool> training_eligible(const World& w, const Player& p);
// The shift (#133 5b): `shift` of the eligible units moves to the targets, split among them; a target gets at most
// shiftCap x its own units (the leftover goes back to the others pro rata). Total unchanged.
void training_shift(const World& w, std::vector<double>& units, const std::vector<bool>& targets, const std::vector<bool>& eligible);
// His coaches' suggestion: the option (and role, for a position change), who suggests it and why. option "" = none.
struct TrainingSuggestion {
    std::string option, role, coach, reason;
};
TrainingSuggestion training_suggestion(const World& w, const std::string& team, const Player& p);
// Sets his option ("" clears; "staff" hands him back to his coaches, who apply their suggestion). `role` is the new
// role for a position change (default: the suggestion's). "" = done, else why not. `byUser` marks it yours.
std::string set_training(World& w, const std::string& team, const std::string& playerId, const std::string& option, const std::string& role = "", bool byUser = true);
// Applies an option to a position group ("" = the whole team; roster and practice squad): every player offered it
// takes it. Returns how many.
int apply_training(World& w, const std::string& team, const std::string& group, const std::string& option, bool byUser = true);
// Position change as stages (#133 5; proficiency is a 1-100 number): his proficiency at the new role, the next stage
// and the estimated weeks to it at his practice and extra-work pace (0 = past the last stage).
struct PositionPath {
    std::string role;
    int proficiency = 0, nextStage = 0, weeks = 0;
};
PositionPath training_position_path(const World& w, const std::string& team, const Player& p);
// The Training tab (#133 3): his option and the ratings it trains, the shift's line, extra work (stayed of days),
// this season's points on the option's ratings and the part from training, the suggestion and the drivers (snaps,
// age, the development label - his ceiling, fogged as his ratings are), the options offered, the position path.
Json training_tab(const World& w, const std::string& team, const Player& p);
// The monthly line (#133 6): on the first development step of a month, one line a team (log kind
// "training_progress") with its biggest gains; the AI's players are re-checked against their coaches' suggestion
// (rehab on and off). Called by the weekly development step.
void training_month(World& w);
// Learn the playbook (#133): the weekly step snapshots his team-scheme knowledge before scheme_knowledge_week and
// multiplies that week's gain by the option's `mult` after it (to the same staff cap).
std::map<std::string, double> training_playbook_before(const World& w);
void training_playbook_after(World& w, const std::map<std::string, double>& before);
// The offseason programme's start (startDays after the league year): each rostered player's attendance for its weeks
// (offseason_adherence) and the focus label the export shows (his #128 plan's option while it runs). The programme's
// growth runs through the weekly step (progression section 8), not here. (Was misnamed offseason_programme_end.)
void offseason_programme_start(World& w);
// His share of the programme's voluntary days (work ethic, professionalism, coachability; veterans with low
// professionalism skip; the sponsor and facilities slots). 0 without a team.
double offseason_adherence(const World& w, const Player& p);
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
