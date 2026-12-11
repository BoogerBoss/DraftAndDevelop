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
};

struct FrontTodo {
    int id = 0;
    std::string text, recommendation;
    bool decision = false;      // a decision waits for you (else an FYI)
    std::string kind;           // "depth_holes": your chart's empty starting spots (accepting hands it to the head coach);
                                // "discipline" (#107): a case - accept sticks to the code, delegate hands every card to the
                                // head coach, discipline_answer adjusts it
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
    bool held = false;          // Continue is held today (your depth chart has empty starting spots: fill them, or
                                // accept the depth_holes to-do to hand the chart to the head coach)
    std::vector<std::string> nextStopDetail; // what Continue will sim on the way
    std::vector<std::string> lastSim;        // what the last Continue simmed
    std::string lastGame;       // "Week 1: Chicago 24, Detroit 17 (W)" ("" before the first)
    std::vector<FrontGame> scores;           // the latest week's scores
    std::vector<FrontTodo> todos;            // open to-do items
    std::vector<FrontStanding> division;     // your division, today
    std::vector<std::string> staffLog;       // the staff's latest moves (newest first, up to 12)

    // #107 your code of conduct this season: its word (Lenient .. Iron-fisted), the staff's read of the room, whether it's
    // announced (then fixed), and one line per infraction ("Missed practice: $25,000 and 2 quarters | $50,000 and 1 game | ...")
    std::string codeWord, codeRead, disciplineMode; // mode: ask | head_coach | apply_code
    bool codeAnnounced = false;
    std::vector<std::string> code;

    // Game day (the handoff to the 3D match)
    bool canPlay = false;       // today is your game day: play_game() hands it to the engine
    std::string matchup;        // today's game: "Week 3: Chicago Bears at Dallas Cowboys"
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
};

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
    // #107: a discipline card - choice code | head_coach | adjust (with the fine in dollars, quarters, games and a reason
    // id: first_in_years | family | done_before | none); the mode for every later card: ask | head_coach | apply_code
    void discipline_answer(int id, const std::string& choice, long long fine = 0, int quarters = 0, int games = 0, const std::string& reason = "");
    void discipline_mode(const std::string& mode);
    void stop();                          // a running Continue returns at the end of the current day

    FrontView snapshot() const;           // a copy, safe from any thread
    int version() const;                  // cheap: has anything changed?

private:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

} // namespace fmgmt
