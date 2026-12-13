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
#include <utility>
#include <vector>

#include "footballcall/booth.h"
#include "footballmgmt/logo.h"
#include "footballmgmt/screen_pages.h"
#include "footballmgmt/screen_views.h"
#include "footballmgmt/sim_tracker.h"
#include "footballmgmt/watch.h"
#include "footballsim/game.h"

namespace fmgmt {

struct FrontTeam {
    std::string id, name;       // "CHI", "Chicago Bears"
    std::string division;       // division name
    // The team pick's detail (league_choices; the snapshot's teams leave them empty)
    std::string conference;     // "East"
    std::string primary, secondary; // "#A23B2C"
    std::string logo;           // M7: its logo (logo.h's key: front_logo draws it; set in the snapshot's teams too)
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
    // #126 the book's line under the teams ("Skyline -3.5 · O/U 44.5 · ML +150 / -175"; "" with lines off): the
    // closing line on a result, with how it went ("Closed Skyline -3.5 · Freedom covered · over")
    std::string line, lineResult;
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

// #99 / #16 the job market while you're out of work: an offer, an interview's questions with their replies.
struct FrontJobOffer {
    int id = 0;
    std::string team, text;     // "Detroit Lions: 4 years, $2.1M a year (reply by Feb 3 2028)"
    bool guaranteed = false;    // the just-hired start's guaranteed offer
};
struct FrontReply { std::string id, text; };
struct FrontQuestion {
    std::string id, text;
    std::vector<FrontReply> replies;
};
struct FrontInterview {
    int id = 0;
    std::string team, deadline;
    std::vector<FrontQuestion> questions;
};

// #133 individual training: one of your players' Training tab facts (the options offered, his coaches' suggestion).
struct FrontTrainingOption {
    std::string id, label, area;
    std::vector<std::string> ratings;   // exactly what it trains
};
struct FrontTraining {
    std::string playerId, name, position;
    std::string option, label;          // his option ("" = none) and its label
    std::string setBy;                  // "you" | "staff" | ""
    std::vector<std::string> ratings;   // the ratings it trains (the ones his role uses)
    std::string aimed;                  // "20 % of his practice growth goes to Hands"
    std::string extra;                  // "stayed 11 of 14 days"
    std::string line;                   // "Hands: +2.1 this season, +0.9 from training"
    std::string position_line;          // a position change: "about 8 weeks to 60 proficiency at MLB"
    std::string suggestion, suggestionRole, suggestionCoach, suggestionReason;
    double snaps = 0;                   // the drivers: snaps this season, age, his development label (fogged)
    int age = 0;
    std::string development;
    std::vector<FrontTrainingOption> offered;
};

// #128 offseason plans: one of your players' plan (from the plan step at season's end to the result at camp).
struct FrontPlanGoal {
    int goalLb = 0;                     // +-3 / 6 / 9
    std::string label;                  // "Put on a little weight", "Cut a lot"
};
struct FrontPlan {
    std::string playerId, name, position, group;
    int weightLb = 0;
    std::string option, label;          // his plan ("" = none; "weight" with goalLb) and its label
    int goalLb = 0;
    std::string setBy;                  // "you" | "staff" | ""
    std::string suggestion, suggestionCoach, suggestionReason;
    int suggestionGoalLb = 0;
    std::vector<FrontTrainingOption> offered; // the options open to him (ratings left empty)
    std::vector<FrontPlanGoal> weightGoals;   // the weight goals his position and frame allow
    std::string checkin;                // phase 1's read (fogged): on track | behind | ahead
    std::string result;                 // at camp: Met | Partly | Missed
    int weightChange = 0;
    std::vector<std::pair<std::string, double>> moved; // rating key -> points the weight change moved
};

// #127 camp theme: your team's theme (the camp screen and the team page), the head coach's suggestion, the themes to
// pick from, the ratings it lifts (each with the "Camp theme" marker), the position battles and the end-of-camp line.
struct FrontCampThemeOption {
    std::string id, label, kind, text;
};
struct FrontCampBoost {
    std::string playerId, name, position;
    std::vector<std::pair<std::string, int>> ratings; // rating label -> delta (shown with the "Camp theme" marker)
};
struct FrontBattle {
    std::string package, slot, role, by;
    std::vector<std::string> playerIds, names;
    bool open = true;
    std::string leader, read, winner;   // the position coach's latest read (fogged); the winner at the cut-down
};
struct FrontCampTheme {
    bool pickOpen = false, battlesOpen = false, named = false, buffsOn = false;
    std::string theme, label, text, by;  // named at camp opening ("" before)
    std::string pick;                    // your pick for the coming camp ("" = the head coach's suggestion)
    std::string suggestion, suggestionLabel, suggestionReason;
    std::vector<FrontCampThemeOption> themes;
    std::vector<FrontCampBoost> boosts;
    std::vector<FrontBattle> battles;
    int maxBattles = 6;
    std::string report;                  // the end-of-camp line
};

// #124 the season in review: the tabbed page (Your team first, with a team picker), each section's cards with their
// one- or two-line blurbs and links (kind, id: player | team | staff | you | game | deal | person).
struct FrontReviewCard {
    std::string title, blurb;
    std::vector<std::pair<std::string, std::string>> links;
};
struct FrontReviewSection {
    std::string id, title, note;
    std::vector<FrontReviewCard> cards;
};
struct FrontReviewTab {
    std::string id, title;
    std::vector<FrontReviewSection> sections;
};
struct FrontSeasonReview {
    int season = 0;                         // 0 = no review yet
    std::string title, team;                // the team the first tab reads
    bool yours = false;                     // the first tab is your team's
    std::vector<FrontTeam> picker;          // every club (id, name)
    std::vector<FrontReviewTab> tabs;       // the first: the team's; then The season, Players, ... (empty ones left out)
    std::vector<std::string> notBuilt;      // the sections whose source isn't built yet
    std::vector<int> seasons;               // every season with a review (the almanac's season pages)
};

// #118 one news line; #102 one compare row
struct FrontNews {
    std::string date, team, group, text; // group: its news group's label
    bool headline = false;
};
struct FrontCompareRow {
    std::string section, label, a, b;
    std::string better;         // "a" | "b" | "" (no better side)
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
    std::vector<FrontGame> slate;            // #126: next week's games with the book's lines (empty with lines off)
    bool linesOn = false;                    // #126: the league setting (off: no lines, futures or mentions)
    std::vector<FrontTodo> todos;            // open to-do items
    std::vector<FrontStanding> division;     // your division, today
    std::vector<std::string> staffLog;       // the staff's latest moves (newest first, up to 12)
    // News -> Voices (#56 / #121 / #122): your team's latest posts, fans' lines and community work (newest first, up to
    // 12, "Jan 3  Name: text"), the latest Monday talk-radio calls, and your settings (Q6 line, #122 programme)
    std::vector<std::string> voices;
    std::vector<std::string> radio;
    std::string socialLine, programme;       // "Careful", "staff"

    // #107 your code of conduct this season: its word (Lenient .. Iron-fisted), the staff's read of the room, whether it's
    // announced (then fixed), and one line per infraction ("Missed practice: $25,000 and 2 quarters | $50,000 and 1 game | ...")
    std::string codeWord, codeRead, disciplineMode; // mode: ask | head_coach | apply_code
    bool codeAnnounced = false;
    std::vector<std::string> code;
    std::vector<FrontTraining> training;     // #133: your roster's individual training
    bool plansOpen = false;                  // #128: the plan step has come and the plans run (to the end of OTAs)
    std::vector<FrontPlan> plans;            // #128: your roster's offseason plans
    FrontCampTheme campTheme;                // #127: your camp theme and position battles
    FrontSeasonReview review;                // #124: the latest season in review (or the one season_review picked)
    // #118 League -> News through your filters (remembered), the headline spots (muting applied; your own team's never
    // muted), the groups (id, label) with those ticked and muted, and the search box's results ("people: ...")
    std::vector<FrontNews> news, headlines;
    std::vector<std::pair<std::string, std::string>> newsGroups;
    std::vector<std::string> newsGroupsOn, newsMuted;
    bool newsFollowing = false;
    std::string searchQuery;
    std::vector<std::string> searchResults;
    // #101 who you follow ("QB John Smith (CHI)", "Chicago Bears") and the shortlist setting; alerts arrive as to-dos
    std::vector<std::string> following;
    bool followShortlists = false;
    // #102 the last compare asked for (two staff of the same kind), or why not
    std::string compareA, compareB, compareError;
    std::vector<FrontCompareRow> compare;
    // #86 the Transaction log as last filtered (newest first, up to 60 lines) and, for trades between two clubs, the
    // summary line
    std::vector<std::string> transactionLog;
    std::string tradeSummary;

    // Game day (the handoff to the 3D match)
    bool canPlay = false;       // today is your game day: play_game() hands it to the engine
    // Rob 2026-12-12: the game is today but your depth chart has empty starting spots: Play asks first (fill them, or
    // hand the chart to the head coach and play: play_game(true)). "" when nothing holds it.
    std::string playHold;
    std::string matchup;        // today's game: "Week 3: Chicago Bears at Dallas Cowboys"
    std::string matchupLine;    // #126: its line ("" with lines off), and where it opened ("opened Skyline -2.5")
    std::string matchupOpen;
    bool playing = false;       // your game is out in the engine (take_match); the rest of the day waits for it
    // M2: your last watched game (watch_game), to play back at the speed you pick; replayId moves with each new one
    std::shared_ptr<const GameReplay> replay;
    int replayId = 0;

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
    std::vector<ui::Popup> popups; // the staff pop-up (Rob 2026-12-12): drawn over any screen until answered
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
    // M7 the App settings (set_settings_file; every save), as last saved
    AppSettings app;
    // #99 out of work (the just-hired start, or fired): the openings, your interviews and offers
    bool outOfWork = false;
    std::vector<std::string> jobOpenings;        // team names
    std::vector<FrontJobOffer> jobOffers;
    std::vector<FrontInterview> jobInterviews;
    std::string jobQuestion;                     // "Sit out a season, or take the ... job?" ("" none)
};

// Your game, handed to the engine to play: the sim's setup (both teams as management built them for this game, full
// mode), which side is yours and the names. The engine plays it snap by snap with fsim::Game, a SimGameTracker
// watching, and hands the finished game back (finish_match) - or gives up (cancel_match: the sim plays it).
struct FrontMatch {
    fsim::GameSetup setup;
    int you = 0;                // 0 home, 1 away
    std::string home, away;     // full names
    std::string title;          // "Week 3: Chicago Bears at Dallas Cowboys"
    double fill = -1;           // the home gate's share of seats sold (0..1; the business model's quote for this game), -1 unknown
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
    // Setup step 5's start point (#99): "" = pick your team (choose_team); "just_hired" = out of work, the save opens on
    // Black Monday and the owners decide (no choose_team: the job market's commands below)
    std::string start;
    std::string name = "You";
    // M7 new-league setup (09-ui-flow 7b; ui::setup_page / setup_choice): the rules preset ("" = the league's own), the
    // league preset ("" | classic | modern), the difficulty and first-season guidance. All but the guidance lock.
    std::string rules, leaguePreset, difficulty = "standard";
    bool hints = true;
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
    void play_game(bool handChartToHeadCoach = false); // true: your chart's empty spots go to the head coach first
    // M2: game day, watched: the sim plays your game (as Sim the game would), and the view's replay carries it - the
    // scoreboard, drives, play-by-play and the booth - for the game-day page to play back. Watch only.
    void watch_game();
    std::shared_ptr<const FrontMatch> take_match(); // the match waiting for the engine (once), else null
    // The engine's finished game (any thread; the game must be over). The box score is built here and the day goes on.
    void finish_match(const fsim::Game& game, const SimGameTracker& tracker);
    void cancel_match();                  // the engine never got it going: the sim plays it from the kickoff (a game
                                          // left partway is finished from there by the engine and handed back, F8)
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
    // M7: the App settings' file (Documents/Football/settings.json in a packaged game): read now, written on every App
    // command. The Settings pages ("Settings/League|Game|App") open with open_page; the App tab's buttons
    // ("app\t<key>\t<value>") and the saves' rename and delete ("rename\t<path>\t<name>", "delete\t<path>") are page
    // commands the front runs itself.
    void set_settings_file(const std::string& path);
    void save(const std::string& name);
    void load_game(const std::string& path);
    void set_social_line(const std::string& line);           // open | careful | locked (before the season)
    void set_community_programme(const std::string& choice); // run | skip | staff
    // #99 / #16 the job market (out of work)
    void job_interest(const std::string& teamId);
    void job_answer(int interviewId, const std::vector<std::pair<std::string, std::string>>& answers); // question id -> reply id
    void job_accept(int offerId);
    void job_decline(int offerId);
    void job_sit_out(bool out);
    void bundle_answer(int id, bool accept); // #65 A5: an agent's package in your talks (GameSession::bundle_answer)
    // #107: a discipline card - choice code | head_coach | adjust (with the fine in dollars, quarters, games and a reason
    // id: first_in_years | family | done_before | none); the mode for every later card: ask | head_coach | apply_code
    void discipline_answer(int id, const std::string& choice, long long fine = 0, int quarters = 0, int games = 0, const std::string& reason = "");
    void discipline_mode(const std::string& mode);
    // #133 individual training: a player's option ("" none, "staff" his coaches' suggestion; `role` for a position
    // change), or one option for a position group ("" = the team). Failures show in `error`.
    void set_training(const std::string& playerId, const std::string& option, const std::string& role = "");
    void apply_training(const std::string& group, const std::string& option);
    // #128 offseason plans: a player's plan ("" none, "staff" his coaches' suggestion, "weight" with goalLb), one plan
    // for a position group ("" = the team), the phase-1 word (a #6 talk approach). Failures show in `error`.
    void set_offseason_plan(const std::string& playerId, const std::string& option, int goalLb = 0);
    void apply_offseason_plan(const std::string& group, const std::string& option, int goalLb = 0);
    void offseason_plan_talk(const std::string& playerId, const std::string& approach);
    // #127 camp theme: your pick ("" = the head coach's suggestion), a position battle named (2-3 players at
    // package/slot) or dropped. Failures show in `error`.
    void set_camp_theme(const std::string& themeId);
    void name_battle(const std::string& package, const std::string& slot, const std::vector<std::string>& playerIds);
    void drop_battle(const std::string& package, const std::string& slot);
    // #124 the season in review: which season (0 = the latest) and which club's season the first tab reads ("" = yours)
    void season_review(int season, const std::string& teamId = "");
    // #101 follow a person (player or staff id) or a team; everyone on your shortlists
    void follow(const std::string& id);
    void unfollow(const std::string& id);
    void follow_shortlists(bool on);
    // #118 the news filters (group ids from snapshot().newsGroups; "" team = all), Reset, the headline muting, search
    void news_filter(const std::vector<std::string>& groups, bool following, const std::string& team = "");
    void news_reset();
    void news_mute(const std::vector<std::string>& groups);
    void search(const std::string& query);
    // #102 compare two staff (ids); #86 the Transaction log filtered (team "" = your club, "all" = league-wide; type: a
    // type id or ""; other: the other club, "" = any)
    void compare(const std::string& a, const std::string& b);
    void transactions(const std::string& team, const std::string& type, const std::string& other);
    void stop();                          // a running Continue returns at the end of the current day

    FrontView snapshot() const;           // a copy, safe from any thread
    int version() const;                  // cheap: has anything changed?

private:
    struct Impl;
    std::unique_ptr<Impl> p_;
};

} // namespace fmgmt
