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
    bool played = false;
    int homeScore = 0, awayScore = 0;
};

// Picks the season's preseason opponents (stub, Rob 2026-12-07: when you would pick your joint-practice partners; for
// now every club's head coach picks, yours included). Joint-practice partners meet the week of their practices; the
// rest pair up by the clubs' preferences (outside the division, the other conference, coaches who get on, not too far);
// a team with fewer regular-season home games gets more preseason home games.
void preseason_schedule(World& w);

// Plays the preseason games due today (call once a day).
void play_preseason_if_due(World& w);

// A player's preseason snaps this season (game-equivalents) and his share in the game a team plays in week `week`.
double preseason_snaps(const World& w, const Player& p);
double preseason_share(const World& w, const std::string& team, const std::string& playerId, int week);

// The team's preseason game in week `week` (1-based), or null.
const PreseasonGame* preseason_game_of(const World& w, const std::string& team, int week);

} // namespace fmgmt
