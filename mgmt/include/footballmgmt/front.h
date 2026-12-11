#pragma once

// The front: the narrow door a game engine (Unreal) uses to run a franchise. It hides the World, the GameSession and
// every management header behind plain view structs (std::string, std::vector, int), so an engine includes this one
// header and links the management libraries built by CMake:
//   - no exception leaves it (every call catches and reports in `error`),
//   - every management call runs on the front's own worker thread (management keeps thread_local caches keyed on the
//     World, so one thread owns it), and the caller reads copies (snapshot()) from any thread at any time,
//   - nothing here includes nlohmann or Unreal (the sim's own headers come in for the game you play yourself).
// The UI prototype's headless session (game_session.h) is what it drives.

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "footballcall/booth.h"
#include "footballmgmt/sim_tracker.h"
#include "footballsim/game.h"

namespace fmgmt {

struct FrontTeam {
    std::string id, name;       // "CHI", "Chicago Bears"
    std::string division;       // division name
};

struct FrontGame {
    std::string home, away;     // team names
    int homeScore = 0, awayScore = 0;
    int week = 0;
    bool ours = false;          // your team played
    // #126 the book's line under the teams ("Skyline -3.5 · O/U 44.5 · ML +150 / -175"; "" with lines off): the
    // closing line on a result, with how it went ("Closed Skyline -3.5 · Freedom covered · over")
    std::string line, lineResult;
};

struct FrontTodo {
    int id = 0;
    std::string text, recommendation;
    bool decision = false;      // a decision waits for you (else an FYI)
};

struct FrontStanding {
    std::string team, record;   // "Chicago Bears", "7-3"
    int pf = 0, pa = 0;
    bool ours = false;
};

struct FrontView {
    int version = 0;            // grows with every change; a UI redraws when it moves
    bool ready = false;         // a league exists
    bool chosen = false;        // you picked your team
    bool busy = false;          // the worker is building or simming; commands wait
    std::string busyText;       // what it's doing
    std::string error;          // the last failure ("" = none)

    std::vector<FrontTeam> teams; // every team (for the pick)

    std::string date;           // "Sep 12 2027"
    std::string teamName, record;
    std::string stopLabel;      // where you are: "Sun Sep 12: game day vs Chicago"
    bool stopHard = false;      // a major event
    std::string nextStop;       // "Next stop: Mon Sep 13, Monday recap · 1 day"
    std::vector<std::string> nextStopDetail; // what Continue will sim on the way
    std::vector<std::string> lastSim;        // what the last Continue simmed
    std::string lastGame;       // "Week 1: Chicago 24, Detroit 17 (W)" ("" before the first)
    std::vector<FrontGame> scores;           // the latest week's scores
    std::vector<FrontGame> slate;            // #126: next week's games with the book's lines (empty with lines off)
    bool linesOn = false;                    // #126: the league setting (off: no lines, futures or mentions)
    std::vector<FrontTodo> todos;            // open to-do items
    std::vector<FrontStanding> division;     // your division, today
    std::vector<std::string> staffLog;       // the staff's latest moves (newest first, up to 12)

    // Game day (the handoff to the 3D match)
    bool canPlay = false;       // today is your game day: play_game() hands it to the engine
    std::string matchup;        // today's game: "Week 3: Chicago Bears at Dallas Cowboys"
    std::string matchupLine;    // #126: its line ("" with lines off), and where it opened ("opened Skyline -2.5")
    std::string matchupOpen;
    bool playing = false;       // your game is out in the engine (take_match); the rest of the day waits for it
};

// Your game, handed to the engine to play: the sim's setup (both teams as management built them for this game, full
// mode), which side is yours and the names. The engine plays it snap by snap with fsim::Game, a SimGameTracker
// watching, and hands the finished game back (finish_match) - or gives up (cancel_match: the sim plays it).
struct FrontMatch {
    fsim::GameSetup setup;
    int you = 0;                // 0 home, 1 away
    std::string home, away;     // full names
    std::string title;          // "Week 3: Chicago Bears at Dallas Cowboys"
    // The commentary booth's knowledge of this game (#110): names, backgrounds, season memory - a snapshot, safe to use
    // on the game's thread; what it marks as said goes back to the league when the game is handed back.
    fcall::BoothInfo booth;
    // #126: the closing line, and the book's margin for live odds (front_live_moneyline); linesOn false: show none
    std::string line;
    bool linesOn = false;
    double vig = 0;
};

// #126 live odds in game: a moneyline from the public win probability (#14; the booth's stand-in until it's built),
// "ML -240 / +195" (home / away). Safe on any thread.
std::string front_live_moneyline(double homeWinProb, double vig);

struct FrontOptions {
    std::string config = "default-32";
    std::uint64_t seed = 2027;
    bool fast = true;           // the sim's fast mode for every game
    int threads = 0;            // 0 = every core
    // Management's data folder (league configs, rules, names...). "" = the default: FMGMT_DATA_OVERRIDE if set, else
    // the repo's data/ as compiled in (fine on this machine; a packaged game passes the copy it ships with).
    std::string dataDir;
};

class Front {
public:
    Front();
    ~Front();                   // stops the worker (a running Continue ends at the end of its day)
    Front(const Front&) = delete;
    Front& operator=(const Front&) = delete;

    // Commands queue to the worker and return at once; snapshot() shows when they're done.
    void new_league(const FrontOptions& o);
    void choose_team(const std::string& teamId);
    void advance();                       // Continue
    // Game day: Continue, but your game comes out to the engine (take_match) instead of the sim playing it. The other
    // games are simmed meanwhile; once your game is finished the day ends and the Continue goes on to the recap.
    void play_game();
    std::shared_ptr<const FrontMatch> take_match(); // the match waiting for the engine (once), else null
    // The engine's finished game (any thread; the game must be over). The box score is built here and the day goes on.
    void finish_match(const fsim::Game& game, const SimGameTracker& tracker);
    void cancel_match();                  // the engine gives up: the sim plays the game from the kickoff
    void todo_accept(int id);
    void todo_delegate(int id);
    void stop();                          // a running Continue returns at the end of the current day

    FrontView snapshot() const;           // a copy, safe from any thread
    int version() const;                  // cheap: has anything changed?

private:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

} // namespace fmgmt
