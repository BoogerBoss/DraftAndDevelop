#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "footballsim/passplay.h"
#include "footballsim/rng.h"

namespace fsim {

// Every rule the game uses is data (HANDOFF decision 22). Defaults follow the pro rules.
struct Rules {
    int quarters = 4;
    Scalar quarter_seconds = 900;
    Scalar overtime_seconds = 600;          // one period; both teams get a possession
    Scalar play_clock = 40;
    Scalar two_minute_warning = 120;        // clock stops at this time left in the 2nd and 4th (0 = none)
    Scalar oob_stops_clock_q2 = 120;        // out of bounds stops the clock inside this much of the 2nd...
    Scalar oob_stops_clock_q4 = 300;        // ...and of the 4th; otherwise it restarts on the spot
    int timeouts_per_half = 3;
    int first_down_yards = 10;
    int kickoff_start = 30;                 // average starting spot after a kickoff (touchback 35)
    int kickoff_start_spread = 6;           // +/- yards around it
    int punt_touchback = 20;
    int safety_free_kick_start = 35;
    int touchdown_points = 6;
    int extra_point_points = 1;
    Scalar extra_point_make = Scalar(0.95);
    int field_goal_points = 3;
    int safety_points = 2;
    // Field goal make rate by kick distance (yards): piecewise linear between these points.
    std::array<Scalar, 6> fg_distance{20, 30, 40, 50, 55, 63};
    std::array<Scalar, 6> fg_make{Scalar(0.995), Scalar(0.97), Scalar(0.9), Scalar(0.8), Scalar(0.7), Scalar(0.4)};
    Scalar punt_net = 42;                   // yards, average
    Scalar punt_spread = 8;
    // Time between snaps while the clock runs (s): normal pace, hurry-up, and burning clock.
    Scalar huddle_runoff = 38;
    Scalar hurry_runoff = 14;
    Scalar milk_runoff = 39;
};

// The defensive coordinator's personality (docs/coverage-next.md item 4, option B): it scales the
// call sheet. 50 is a league-average coordinator on every dial.
struct Coordinator {
    int aggression = 50; // blitz rate: Cover 0, fire zones, Cover 1 robber blitz
    int man_lean = 50;   // man calls (Cover 1, 2-Man, Cover 0) against zone
    int disguise = 30;   // % of single-high calls shown as two-high before the snap
    int bracket = 50;    // how readily he doubles the offense's best receiver in man
};

struct Team {
    std::string name = "Team";
    Coordinator dc;
    QbRatings qb;
    std::array<SkillRatings, 5> receivers{};
    std::array<SkillRatings, 7> defenders{};
    std::array<LinemanRatings, 5> line{LinemanRatings::tackle(75), LinemanRatings::overall(75, 142), LinemanRatings::overall(75, 138),
                                       LinemanRatings::overall(75, 142), LinemanRatings::tackle(75)};
    std::array<LinemanRatings, 4> rush{LinemanRatings::edge_rusher(75), LinemanRatings::overall(75, 135),
                                       LinemanRatings::overall(75, 135), LinemanRatings::edge_rusher(75)};
};

struct GameSetup {
    Rules rules;
    std::array<Team, 2> teams;   // 0 = home, 1 = away
    std::uint64_t seed = 1;
};

struct TeamStats {
    int points = 0, plays = 0;
    int pass_att = 0, completions = 0, pass_yards = 0, interceptions = 0, sacks = 0, sack_yards = 0;
    int rush_att = 0, rush_yards = 0;
    int first_downs = 0, third_att = 0, third_conv = 0, fourth_att = 0, fourth_conv = 0;
    int punts = 0, fg_att = 0, fg_made = 0, fumbles_lost = 0, touchdowns = 0, drives = 0;
    Scalar possession_time = 0;
};

// Where the game stands before a snap.
struct GameState {
    int quarter = 1;              // 5 = overtime
    Scalar clock = 900;           // seconds left in the quarter
    int offense = 0;              // team index with the ball
    int down = 1, distance = 10;
    int yardline = 25;            // yards from the offense's own goal line (1..99)
    std::array<int, 2> score{};
    std::array<int, 2> timeouts{};
    bool clock_running = false;
    bool warned = false;          // two-minute warning given this half
    bool over = false;
};

// One snap, as the play-by-play shows it.
struct PlayLog {
    int quarter;
    Scalar clock;
    int offense, down, distance, yardline;
    std::string text;
};

// A whole game, AI against AI (or driven one snap at a time by a front end: setup_for_next()
// gives the play to simulate, apply() feeds the result back). Deterministic from the seed.
class Game {
public:
    explicit Game(const GameSetup& setup);

    bool over() const { return state_.over; }
    const GameState& state() const { return state_; }
    const std::array<TeamStats, 2>& stats() const { return stats_; }
    const std::vector<PlayLog>& log() const { return log_; }
    const Rules& rules() const { return setup_.rules; }

    // The next scrimmage play: calls made by both play callers, ratings, field position.
    PassSetup setup_for_next();
    // A front end's own offensive call (a human picking the play): replaces the play, run and the
    // QB's eyes in the pending call from setup_for_next() and returns the updated setup. play is
    // an index into playbook() (used when run < 0), run an index into run_book() or -1.
    PassSetup call_offense(int play, int run, EyesStart eyes);
    // Apply a finished play (from setup_for_next()). Handles fourth downs, kicks, scores, the
    // clock, quarters and the end of the game. setup_for_next() may resolve kicks itself first.
    void apply(const PassReport& report);
    // Play the next snap AI vs AI.
    void play_next();
    // Play to the end.
    void play_all();

    std::uint64_t hash() const;

private:
    bool fourth_down_kick();        // decided to punt or kick: resolved here
    void kickoff(int receiving);
    void turnover(int new_offense, int new_yardline);
    void score_touchdown();
    void end_play(Scalar elapsed, bool stop_clock);
    void advance_quarter();
    void note(const std::string& s);
    Scalar u01() { return rng_.next_unit(); }

    GameSetup setup_;
    GameState state_;
    std::array<TeamStats, 2> stats_{};
    std::vector<PlayLog> log_;
    Pcg32 rng_;
    PassSetup pending_;
    bool pending_valid_ = false;
    int first_half_receiver_ = 0;
    std::array<bool, 2> ot_possessed_{};
    int play_count_ = 0;
};

} // namespace fsim
