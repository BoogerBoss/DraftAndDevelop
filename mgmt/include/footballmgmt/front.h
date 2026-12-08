#pragma once

// The front: the narrow door a game engine (Unreal) uses to run a franchise. It hides the World, the GameSession and
// every management header behind plain view structs (std::string, std::vector, int), so an engine includes this one
// header and links the management libraries built by CMake:
//   - no exception leaves it (every call catches and reports in `error`),
//   - every management call runs on the front's own worker thread (management keeps thread_local caches keyed on the
//     World, so one thread owns it), and the caller reads copies (snapshot()) from any thread at any time,
//   - nothing here includes nlohmann or Unreal (the sim's own headers come in for the game you play yourself).
// The UI prototype's headless session (game_session.h) is what it drives. The management screens' content comes as
// the screen views (screen_views.h, plain data with tones): the same the prototype draws, worked out on the worker.

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "footballcall/booth.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/screen_views.h"
#include "footballmgmt/sim_tracker.h"
#include "footballsim/game.h"

namespace fmgmt {

struct FrontTeam {
    std::string id, name;       // "CHI", "Chicago Bears"
    std::string division;       // division name
    // The team pick's detail (league_choices; the snapshot's teams leave them empty)
    std::string conference;     // "East"
    std::string primary, secondary; // "#A23B2C"
    std::string logoConcept, identity;
    std::string stadium, surface, roof; // "Lakefront Stadium", "grass", "open"
    int capacity = 0, founded = 0;
    std::string rival;          // the rival's full name
    std::string market;         // "large" | "mid-size" | "small"
    bool cold = false;          // cold winters
    std::string city, country;  // "Cleveland", "USA"
};

// A league to start (the new franchise's first step), read from data/league/configs without building anything.
struct FrontLeagueChoice {
    std::string id, name, description;
    int conferences = 0, divisions = 0, games = 0, playoffTeams = 0, deadlineWeek = 0;
    std::string reach;          // the cities' spread: "North America and Europe"
    std::vector<std::string> divisionNames; // in alignment order: "East · Atlantic"
    std::vector<FrontTeam> teams;           // in alignment order, every detail filled
};
// Every league configuration in the data folder ("" = the default, as FrontOptions::dataDir), biggest first. Reads
// files only (any thread; a few ms); a config that fails to load is left out and named in `error`.
std::vector<FrontLeagueChoice> league_choices(const std::string& dataDir, std::string& error);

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
    std::string kind;           // "depth_holes": your chart's empty starting spots (accepting hands it to the head coach)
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
    bool held = false;          // Continue is held today (your depth chart has empty starting spots: fill them, or
                                // accept the depth_holes to-do to hand the chart to the head coach)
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

    // Game day (the handoff to the 3D match)
    bool canPlay = false;       // today is your game day: play_game() hands it to the engine
    std::string matchup;        // today's game: "Week 3: Chicago Bears at Dallas Cowboys"
    bool playing = false;       // your game is out in the engine (take_match); the rest of the day waits for it

    // The management screens (docs/design/ui-spec.md), filled once you've picked your team (screens = true): the top
    // bar, Home's This week and the six section overviews. Links name screens as the prototype does ("Team",
    // "Depth chart"; "Hub" = the section's overview).
    bool screens = false;
    ui::Shell shell;
    ui::HomeWeek home;
    ui::TeamOverview team;
    ui::StaffOverview staff;
    ui::ScoutingOverview scouting;
    ui::TransactionsOverview transactions;
    ui::LeagueOverview league;
    ui::BusinessOverview business;
    // The built screen on show (open_page): its page, filled for that screen only (screen_pages.h), and what the
    // last page command did (pageNote, worded for a toast; pageNoteId grows with each one).
    ui::Page page;
    std::string pageNote;
    int pageNoteId = 0;

    // Continue a day at a time (step_day): the last step's result. stepAtStop: Continue's stop is reached (or nothing
    // moved): stop stepping and open shell.stopScreen. lastSim's first line reads "N days: <from> to <to>" meanwhile.
    bool stepAtStop = true;

    // Save and load (set_saves_dir): the saves in the folder, newest first (also before a league exists, for the
    // start screen's load list). loads grows with every league loaded: a UI starts over at Home.
    std::string savesDir;
    std::vector<ui::SaveRow> saves;
    int loads = 0;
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
    // Continue, one day of it (ui-spec: Continue walks Home's calendar a day at a time). The UI calls it again every
    // min(0.3, 4 / shell.daysToNext) s while snapshot().stepAtStop is false; stop stepping = stop calling it.
    void step_day();
    void go_to_game_day();                // Home's "Go to game day": sims to your next game's day (staff decide on the way)
    void sim_game();                      // Home's "Sim the game": sims past your next game
    // Game day: Continue, but your game comes out to the engine (take_match) instead of the sim playing it. The other
    // games are simmed meanwhile; once your game is finished the day ends and the Continue goes on to the recap.
    void play_game();
    std::shared_ptr<const FrontMatch> take_match(); // the match waiting for the engine (once), else null
    // The engine's finished game (any thread; the game must be over). The box score is built here and the day goes on.
    void finish_match(const fsim::Game& game, const SimGameTracker& tracker);
    void cancel_match();                  // the engine gives up: the sim plays the game from the kickoff
    // The built screens (screen_pages.h): the screen on show and its own settings (the tab, the month, the package...);
    // the snapshot's page is that screen's from then on. page_act runs one of its commands (a button's action).
    void open_page(const std::string& section, const std::string& screen, const ui::PageArgs& args = {});
    void page_act(const std::string& action);
    void todo_accept(int id);
    void todo_delegate(int id);
    // Save and load. set_saves_dir names the folder (made if missing) and the data folder a load replays with ("" = the
    // default, as FrontOptions::dataDir); the snapshot lists the saves from then on. save writes <dir>/<name>.json (your
    // team picked); load_game replaces the league with the save's, replayed (as long as simming those days took; the
    // busy text follows it). On the Saves page ("Home/Saves") its buttons are page commands: "save\t<name>",
    // "load\t<path>".
    void set_saves_dir(const std::string& dir, const std::string& dataDir = "");
    void save(const std::string& name);
    void load_game(const std::string& path);
    void stop();                          // a running Continue returns at the end of the current day

    FrontView snapshot() const;           // a copy, safe from any thread
    int version() const;                  // cheap: has anything changed?

private:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

} // namespace fmgmt
