#pragma once

#include <functional>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/calendar.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/schedule.h"
#include "footballmgmt/standings.h"

namespace fmgmt {

// Season runner (milestone MG7): plays a full season and playoffs through the calendar. Until the 11v11
// sim exists, games get **placeholder results**: seeded, driven by team strength and the home edge
// (data/league/placeholder-results.json). The same seed always gives the same season.

struct PlaceholderModel {
    double meanPoints = 22, pointsPerStrength = 0.55, touchdownShare = 0.72;
    double twoPointTryChance = 0.06, twoPointSuccess = 0.48, patSuccess = 0.95, safetyChancePerGame = 0.03;
    double altitudeBonusPoints = 0.6;
    int altitudeThresholdM = 1500;
    double overtimeChance = 1.0, overtimeTieChance = 0.12;
    double placeholderStrengthSd = 3.5;
};
PlaceholderModel load_placeholder_model(const DataDir& dir);

// Expected home edge in points for a game (0 at a neutral site).
double home_edge_points(const League& L, const PlaceholderModel& m, const std::string& home, const std::string& away, bool neutral);

// One placeholder game. `allowTie` = regular season with ties allowed. Touchdowns are counted for the
// net-touchdowns tiebreaker.
// #93: an injury the game engine (the sim) had on a play - who, the body area (#33's part names; "any" a bruise) and
// its class ("minor", "moderate", "serious", "concussion"), the force (m/s; 0 a non-contact injury) and what the game
// did with it (back in playing hurt, aggravated, snaps played hurt).
struct GameInjuryReport {
    std::string team, playerId, part, cls;
    double force = 0;
    bool contact = true, returned = false, aggravated = false;
    int hurtSnaps = 0, quarter = 1;
};

struct ScoreLine {
    int home = 0, away = 0, homeTd = 0, awayTd = 0;
    bool engine = false;                     // #93: played by the game engine (its injuries below stand for the game's)
    std::vector<GameInjuryReport> injuries;  // #93
};
ScoreLine placeholder_score(const League& L, const PlaceholderModel& m, const std::map<std::string, double>& strength,
                                      const std::string& home, const std::string& away, bool neutral, bool allowTie, Rng& rng);

// A league game handed to an outside game engine (World::gameEngine; the sim bridge, ui-prototype
// milestone 2). The engine returns one ScoreLine per request, in order.
struct GameRequest {
    std::string id;
    int season = 0, week = 0; // week 0 = a playoff game
    std::string home, away;
    bool neutral = false, playoff = false, allowTie = false;
    std::uint64_t seed = 0;
};

// Seeded strengths for when no rosters exist (mean 0).
std::map<std::string, double> placeholder_strengths(const League& L, const PlaceholderModel& m, Rng& rng);

struct SeasonResult {
    int season = 0;
    Schedule schedule;
    std::vector<GameResult> results; // regular season, in schedule order
    Standings standings;
    Bracket bracket;
    std::map<std::string, double> strength;
    bool complete = false;
};

// Drives a league through the calendar. Hooks let later systems (development, scouting) act on phases.
class SeasonRunner {
public:
    SeasonRunner(const League& league, const DataDir& dir, std::uint64_t seed);

    const League& league() const { return L_; }
    const Calendar& calendar() const { return C_; }
    const CalendarState& now() const { return now_; }
    const SeasonResult& current() const { return cur_; }
    const std::vector<SeasonResult>& history() const { return history_; }

    // Team strength used for placeholder results (set from rosters once they exist).
    void set_strength(const std::map<std::string, double>& s) { strength_ = s; }
    const std::map<std::string, double>& strength() const { return strength_; }

    // Called whenever the calendar arrives at a stop (after that stop's games are played).
    std::function<void(SeasonRunner&, const CalendarState&)> onStop;

    void step();                 // one calendar stop
    void sim_to_next_decision(); // per the calendar's decision flags
    void play_season();          // from wherever we are to the end of the current season's playoffs

private:
    void arrive(const CalendarState& s);
    void start_regular_season();

    const League& L_;
    Calendar C_;
    Tiebreakers TB_;
    PlaceholderModel M_;
    Rng rng_;
    std::uint64_t seed_;
    CalendarState now_;
    SeasonResult cur_;
    std::vector<SeasonResult> history_;
    std::map<std::string, double> strength_;
    std::map<std::string, int> lastFinish_;
    int playoffRoundsShown_ = 0;
};

// Plays a whole season (schedule, results, standings, playoffs) in one call — the same results the
// calendar-driven runner produces for the same seed.
SeasonResult play_full_season(const League& L, const Tiebreakers& tb, const PlaceholderModel& m, int season,
                              const std::map<std::string, int>& lastFinish, const std::map<std::string, double>& strength, std::uint64_t seed);

// FNV hash over every result of a season (for determinism tests).
std::uint64_t season_hash(const SeasonResult& s);

} // namespace fmgmt
