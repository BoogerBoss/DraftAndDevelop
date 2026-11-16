#pragma once

#include <array>
#include <cstdint>

#include "footballsim/world.h"

namespace fsim {

// Ratings are 0..100.
struct LinemanRatings {
    int strength = 70;      // -> max drive force
    int footwork = 70;      // -> traction, turn rate
    int technique = 70;     // -> pad level, hand fight, countering
    int balance = 70;       // -> base width
    int awareness = 70;     // -> how fast a blocker reads a move
    int speed = 70;         // -> top speed
    int power_moves = 70;   // rusher: bull rush, long arm
    int finesse_moves = 70; // rusher: swim/rip, spin
    int discipline = 70;    // blocker: resists holding when beaten
    Scalar weight = 140;    // kg

    // Every rating set to `value`.
    static LinemanRatings overall(int value, Scalar weight);
    // Position profiles around an overall rating: tackles are heavy and slower; edge rushers
    // are lighter and quicker, a little less strong.
    static LinemanRatings tackle(int overall);
    static LinemanRatings edge_rusher(int overall);
};

BodyParams body_params_from(const LinemanRatings& r);

enum class RushStyle : std::uint8_t { Power, Finesse, Balanced };
enum class RushMove : std::uint8_t { None, BullRush, Swim, Spin, LongArm };
enum class Counter : std::uint8_t { None, Anchor, Punch, Mirror, StaySquare };

enum class DrillOutcome : std::uint8_t {
    InProgress,
    Sack,        // rusher reached the QB
    Pressure,    // rusher got within 2 yards of the QB before the ball came out
    BlockerDown, // rusher put the blocker on the ground (a rusher pancake)
    Hold,        // blocker grabbed a beaten rusher: flag
    Stalemate,   // blocker kept him away until the ball came out
    Pancake,     // rusher ended up on the ground
};

bool rusher_won(DrillOutcome o);
const char* to_string(DrillOutcome o);
const char* to_string(RushMove m);
const char* to_string(Counter c);

struct DrillSetup {
    LinemanRatings blocker = LinemanRatings::tackle(70);
    LinemanRatings rusher = LinemanRatings::edge_rusher(70);
    RushStyle style = RushStyle::Balanced; // AI rusher's move preferences
    std::uint64_t seed = 1;
    Scalar qb_depth = yards(7);
    Scalar time_limit = 4;                 // s until the QB gets rid of the ball
};

struct DrillReport {
    DrillOutcome outcome = DrillOutcome::InProgress;
    Scalar end_time = 0;
    Scalar pressure_time = -1; // first time within 2 yards of the QB, -1 if never
    Scalar shed_time = -1;     // first time the rusher tore free of the hands, -1 if never
    int moves = 0;
    int moves_countered = 0;
    RushMove winning_move = RushMove::None;
};

// Move timing, in ticks: windup (tells the blocker what's coming), active (the force pattern),
// recovery (can't start another).
struct MoveTiming {
    int windup;
    int active;
    int recovery;
};
MoveTiming move_timing(RushMove m);

struct MoveState {
    RushMove move = RushMove::None;
    int tick = 0;        // ticks since the move started
    int side = 1;        // +1 around the outside shoulder, -1 inside
    int read_tick = -1;  // tick at which the blocker reads it
    bool read = false;   // the blocker has had his look
    Counter counter = Counter::None;
};

// M4: one blocker (offense, AI) vs one edge rusher (defense, AI or human), with a QB spot
// `qb_depth` behind the line. Hands lock on contact; rush moves are force patterns layered on
// the physics (HANDOFF 5.1); the blocker reads and counters them after a reaction time set by
// awareness, with success set by technique. Everything random draws from the world's RNG.
//
// Human controls (Input buttons): Primary = bull rush (with Sprint held: long arm),
// Secondary = swim/rip (stick toward the middle = inside), Tertiary = spin.
class PassRushDrill {
public:
    explicit PassRushDrill(const DrillSetup& setup);

    // One tick. Pass the human's input to drive the rusher, or nullptr for the AI rusher.
    void step(const Input* human = nullptr);
    // AI vs AI to the end.
    DrillReport run();

    bool over() const { return report_.outcome != DrillOutcome::InProgress; }
    const DrillReport& report() const { return report_; }
    const DrillSetup& setup() const { return setup_; }

    const World& world() const { return w_; }
    BodyId blocker() const { return blocker_; }
    BodyId rusher() const { return rusher_; }
    Vec2 qb() const { return qb_; }
    bool engaged() const { return w_.link_between(blocker_, rusher_) != kNoLink; }

    const MoveState& move() const { return move_; }
    Counter active_counter() const { return counter_ticks_ > 0 ? counter_ : Counter::None; }
    // Timing cues for the rusher.
    bool blocker_hands_out() const { return hands_out_ticks_ > 0; } // just punched: can't counter
    Scalar blocker_lean() const; // 0..1: how hard he's leaning into you (spin bait)

    std::uint64_t hash() const;

    // This rusher's timing for a move: skilled rushers disguise it (shorter windup).
    MoveTiming timing(RushMove m) const;

private:
    Input ai_rusher_input();
    Input ai_blocker_input() const;
    void start_move(RushMove m, int side);
    void read_move();
    Input apply_move(Input rusher_in);
    void after_step();
    void engage();
    void finish(DrillOutcome o);
    Scalar rng01() { return w_.rng().next_unit(); }

    DrillSetup setup_;
    World w_;
    BodyId blocker_ = 0;
    BodyId rusher_ = 0;
    Vec2 qb_;
    Vec2 outside_{0, -1};

    MoveState move_;
    LinkParams hands_;          // this engagement's hands (inside = stiff, outside = soft)
    int move_cooldown_ = 0;     // AI rusher: ticks before the next move
    Counter counter_ = Counter::None;
    int counter_ticks_ = 0;
    int hands_out_ticks_ = 0;   // blocker punch recovery
    int punch_ticks_ = 0;       // punch force on the rusher still to apply
    int stagger_ticks_ = 0;     // rusher pushed back after a countered move
    int lunge_ticks_ = 0;       // blocker falling forward after a spin
    Vec2 lunge_dir_;
    int no_link_ticks_ = 0;     // hands can't re-lock yet (after a shed or spin)
    bool spin_wasted_ = false;
    bool blocker_was_down_ = false;
    std::uint16_t prev_buttons_ = 0;
    // Where the rusher was over the last half second: the blocker reacts to what he saw a
    // moment ago (awareness sets how long ago), not to where the rusher is right now.
    std::array<Vec2, 32> rusher_trail_{};
    int trail_pos_ = 0;
    DrillReport report_;
};

} // namespace fsim
