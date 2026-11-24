#pragma once

// The front: the narrow door a game engine (Unreal) uses to run a franchise. It hides the World, the GameSession and
// every management header behind plain view structs (std::string, std::vector, int), so an engine includes this one
// header and links the management libraries built by CMake:
//   - no exception leaves it (every call catches and reports in `error`),
//   - every management call runs on the front's own worker thread (management keeps thread_local caches keyed on the
//     World, so one thread owns it), and the caller reads copies (snapshot()) from any thread at any time,
//   - nothing here includes nlohmann or Unreal.
// The UI prototype's headless session (game_session.h) is what it drives.

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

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
    std::vector<FrontTodo> todos;            // open to-do items
    std::vector<FrontStanding> division;     // your division, today
    std::vector<std::string> staffLog;       // the staff's latest moves (newest first, up to 12)
};

struct FrontOptions {
    std::string config = "default-32";
    std::uint64_t seed = 2027;
    bool fast = true;           // the sim's fast mode for every game
    int threads = 0;            // 0 = every core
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
