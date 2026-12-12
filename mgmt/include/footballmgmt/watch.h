#pragma once
// M2: a watched sim. Your game is played through the sim (full mode, as it would be anyway), then handed to the
// game-day page as a replay: the scoreboard after every play, the drives, a play-by-play with names and the booth's
// lines. The page plays it at the speed you pick and can skip to the end; nothing in it can change the game (watch
// only). Built on the worker thread that owns the World.

#include <array>
#include <string>
#include <vector>

#include <footballcall/booth.h>
#include <footballsim/game.h>

namespace fmgmt {

class World;
struct SimMatch;
struct SimBoxScore;

struct ReplayPlay {
    int quarter = 1;
    double clock = 0;          // seconds left in the quarter at the snap
    int offense = 0;           // 0 home, 1 away
    std::string situation;     // "2nd & 6 at NY 37" ("Kickoff", "Extra point" for kicks)
    std::string text;          // "Reece Leastone pass complete to Evan Edham for 12" (names from the lineups)
    std::array<int, 2> score{}; // [home, away] after the play
    int drive = -1;            // its drive (index into drives; -1 a kick between drives)
    bool scoring = false, turnover = false;
    int boothFirst = 0, boothEnd = 0; // its booth lines: [boothFirst, boothEnd) in lines
};

struct ReplayDrive {
    int team = 0;              // 0 home, 1 away
    int quarter = 1;
    double clock = 0;          // at its first snap
    std::string start;         // "NY 25"
    int plays = 0, yards = 0;
    int seconds = 0;           // game time it took
    std::string result;        // Touchdown, Field goal, Missed field goal, Punt, Interception, Fumble, Downs, Safety,
                               // End of half, End of game
    int firstPlay = 0, lastPlay = 0;
};

struct ReplayLine {
    int play = 0;              // the play it belongs to (index into plays)
    std::string who;           // Play-by-play, Analyst, Referee
    std::string text;
    double at = 0;             // seconds from that play's snap (negative: before it)
};

struct GameReplay {
    std::string title;               // "Week 3: ... at ..."
    std::array<std::string, 2> team; // [home, away] full names
    std::array<std::string, 2> abbr; // team ids
    int you = 0;                     // 0 home, 1 away
    std::string line;                // #126 the closing line ("" lines off)
    std::vector<ReplayPlay> plays;
    std::vector<ReplayDrive> drives;
    std::vector<ReplayLine> lines;
    std::array<int, 2> final{};
    double quarterSeconds = 900;
};

// The replay of a finished game. rules: the booth's line files (nullptr: no booth lines); info: the booth's snapshot.
GameReplay build_replay(const World& w, const SimMatch& m, const fsim::Game& game, const SimBoxScore& box,
                        const fcall::RuleSet* rules, fcall::BoothInfo info);

// The scoring summary shown at the final (Rob 2026-12-12): every score in order, who scored it (the side whose points
// went up, so a defensive score or a safety goes to the defence), what it was and the score after it.
struct ReplayScore {
    int play = 0;              // index into plays
    int quarter = 1;
    double clock = 0;
    int team = 0;              // 0 home, 1 away: the side that scored
    int points = 0;
    std::string text;          // the play's line
    std::array<int, 2> score{}; // [home, away] after it
};
std::vector<ReplayScore> scoring_summary(const GameReplay& r);

// A drive's result in words, and one play's line (exposed for the tests)
std::string replay_play_text(const World& w, const SimBoxScore& box, const fsim::PlayRecord& r);

} // namespace fmgmt
