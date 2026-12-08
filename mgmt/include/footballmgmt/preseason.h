// Preseason games (Rob 2026-12-07; 01 #7, 00 "a preseason week runs like an in-season game week"): the league's preseason
// count on the calendar's preseason dates. A self-scouting tool before the cut-down: the snaps go down the whole depth chart
// by a plan (starters a little early, none in the last game), the results don't count, and morale, fans and the gate feel
// them scaled down (data/practice/practice.json preseason).
#pragma once

#include <string>
#include <vector>

namespace fmgmt {

class World;
struct Player;

struct PreseasonGame {
    std::string id;          // S<season>-<n>-<home>-<away>
    int week = 0;            // 1-based preseason game
    int day = 0;
    std::string home, away;
    bool joint = false;      // the two camps practised together the week of this game
    bool picked = false;     // booked in a GM's Preseason plan (before the head coaches book the rest)
    bool played = false;
    int homeScore = 0, awayScore = 0;
};

// The Preseason plan (Rob 2026-12-07): a stop on the first day of the offseason programme. You book your joint
// practices and preseason games with whoever you want (the other club doesn't refuse); at the end of that day the
// head coaches book everything else (AI clubs, and whatever you left open: the joint practices if you didn't touch
// them, the weeks you didn't fill). From the new league year until then the plan is open.
int preseason_plan_day(const World& w);
bool preseason_plan_open(const World& w);
std::string preseason_book_game(World& w, const std::string& team, int week, const std::string& opponent, bool home);
std::string preseason_cancel_game(World& w, const std::string& team, int week);
std::string preseason_book_joint(World& w, const std::string& team, const std::string& partner, bool host);
std::string preseason_cancel_joint(World& w, const std::string& team, const std::string& partner);
// No joint practices this year (the head coach won't add any).
std::string preseason_no_joint(World& w, const std::string& team);
// Hand the plan back to the head coach: your picks are cleared and he books it all at the end of the day.
std::string preseason_delegate(World& w, const std::string& team);
// The head coaches book (the joint practices, then the games around the picks). Runs once a season.
void preseason_plan_book(World& w);
// The new league year: last year's plan, games and joint practices are cleared.
void preseason_new_league_year(World& w);

// The head coaches' schedule around the picks: joint-practice partners meet the week of their practices; the rest
// pair up by the clubs' preferences (outside the division, the other conference, coaches who get on, not too far); a
// team's home games split evenly (an odd count's extra home game alternates by season).
void preseason_schedule(World& w);

// Plays the preseason games due today (call once a day).
void play_preseason_if_due(World& w);

// A player's preseason snaps this season (game-equivalents) and his share in the game a team plays in week `week`.
double preseason_snaps(const World& w, const Player& p);
double preseason_share(const World& w, const std::string& team, const std::string& playerId, int week);

// The team's preseason game in week `week` (1-based), or null.
const PreseasonGame* preseason_game_of(const World& w, const std::string& team, int week);

} // namespace fmgmt
