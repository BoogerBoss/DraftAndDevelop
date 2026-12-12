#pragma once

#include "footballsim/card.h"
#include <array>
#include <cstdint>
#include <memory>

#include "footballsim/hash.h"
#include "footballsim/tendency.h"
#include "footballsim/world.h"

namespace fsim {

// Ratings are 0..100.
struct LinemanRatings {
    int strength = 70;      // -> max drive force
    int footwork = 70;      // -> traction, turn rate
    int technique = 70;     // -> pad level, hand fight, countering
    int balance = 70;       // -> base width
    int trigger = 70;       // -> how fast a blocker reads a move (#184 item 46: trigger, was anticipation)
    int pursuit = 70;       // -> angles chasing the ball carrier once off his block
    int motor = 15;         // -> effort chasing a play going away from him (#184 item 64: a 1-20 trait, was hustle 0-99)
    int speed = 58;         // -> top speed (#184 item 10: one scale - 58 is an average lineman, about a 5.0 s 40; was 70 on the old line scale)
    int power_moves = 70;   // rusher: bull rush, long arm
    int finesse_moves = 70; // rusher: swim/rip, spin
    int penalties = 70;    // blocker: resists holding when beaten (penalty proneness reversed; #89 G: was "discipline")
    int anchor = 75;        // sits down when driven back: a pass blocker's hold on a bull rush, a defender's on a run block
                            // (75 = the league norm the line is tuned at; the cards' pass block power / anchor)
    int goes_for_sack = 50; // tendency (#74, rushers): freelances inside for the sack <-> stays in his rush lane (0..100)
    int consistency = 10, concentration = 10, clutch = 10; // hidden, 1..20 (passplay.h SkillRatings)
    int resilience = 10, toughness = 75, leadership = 10;  // #27 / #93 / #90 (as SkillRatings)
    Scalar injury_risk = 1;                                // #93 (as SkillRatings)
    int stamina = 75;       // in-game energy (energy.h)
    // #89 step C. -1 = not supplied: pre-snap plays as anticipation, recovery as stamina.
    int presnap = -1;       // the line's calls before the snap (the centre's protection call)
    int recovery = -1;      // energy back between plays
    int presnap_r() const { return presnap < 0 ? 75 : presnap; } // #184 item 37: no anticipation stand-in
    // #89 step D: blockers carry a run set beside the pass set (footwork, technique, power_moves = pass block
    // footwork, technique and power - the punch). -1 = not supplied: a run plays the pass set, as before.
    int run_footwork = -1, run_technique = -1, run_power = -1;
    LinemanRatings for_run() const
    {
        LinemanRatings r = *this;
        if (run_footwork >= 0) r.footwork = run_footwork;
        if (run_technique >= 0) r.technique = run_technique;
        if (run_power >= 0) r.power_moves = run_power;
        return r;
    }
    int recovery_r() const { return recovery < 0 ? stamina : recovery; }
    // The supplied splits, tired, off-dayed and backed up like the rest (#89).
    template <class F> void each_mental_split(F f) { for (int* v : {&presnap, &reading_defense, &reading_offense}) if (*v >= 0) f(*v); }
    int scheme = -1; // #89 G: scheme discipline (his assignment); -1 = 75, no busts
    int loaf = 0;    // #89 I: odds (percent a play) he loafs: x0.85 speed and drive, no finishing (management's)
    int scheme_r() const { return scheme < 0 ? 75 : scheme; }
    template <class F> void each_run_split(F f) { for (int* v : {&run_footwork, &run_technique, &run_power, &speed_rush, &double_teams, &lead_block, &tackling, &block_shedding}) if (*v >= 0) f(*v); }
    // #89 tier 2 (22): the speed rush - the edge's arc and bend (drive on the arc, beating the hands at the
    // corner). The moves (swim, spin, long arm) keep finesse / power. -1 = not supplied: 75 (every arc the same).
    int speed_rush = -1;
    int speed_rush_r() const { return speed_rush < 0 ? 75 : speed_rush; }
    // #89 tier 2 (21): double teams - holding up against two blockers. On a run, his roll under a combo; on a pass,
    // a gate: under a double his power rush counts only up to it (and his drive through two bodies reads it).
    // -1 = not supplied: no gate, as before.
    int double_teams = -1;
    int double_r() const { return double_teams < 0 ? 75 : double_teams; }
    // #89 tier 2 (23): lead block - a fullback leading through the hole onto the linebacker filling it.
    // -1 = not supplied: the mean of his footwork and technique (the old lead).
    int lead_block = -1;
    int lead_r() const { return lead_block < 0 ? (footwork + technique) / 2 : lead_block; }
    // #89 tier 2 (16): jumping reach, against his position (75 = his position's average) - a rusher batting the
    // pass at the line, a kick block's leap. -1 = not supplied: 75.
    int jumping = -1;
    int jump_r() const { return jumping < 0 ? 75 : jumping; }
    // #92 (Rob 2026-12-02): a defensive lineman's tackling (the tackle once he's off his block) and block shedding
    // (getting off a run block: the shed, penetration, the hand fight on a run). -1 = not supplied: technique, as before.
    int tackling = -1, block_shedding = -1;
    int tackle_r() const { return tackling < 0 ? technique : tackling; }
    // #92, #184 items 71-72: a blocker's reading the defense - seeing the stunt, the twist and the blitzer entering his
    // gap (the pickup); trigger keeps reacting to the rusher's moves. -1 = not supplied: trigger, as before.
    int reading_defense = -1;
    int reading_defense_r() const { return reading_defense < 0 ? trigger : reading_defense; }
    // #184 items 38, 71: a rusher's reading the offense (was carried in his anticipation): reading the throw coming (his
    // jump at a pass). -1 = not supplied: trigger, as before.
    int reading_offense = -1;
    int reading_offense_r() const { return reading_offense < 0 ? trigger : reading_offense; }
    int shed_r() const { return block_shedding < 0 ? technique : block_shedding; }
    // #89 13-15: the movement ratings (rulebook 33): his push running free - to speed, a sideways step, a cut (a
    // pull, mirroring a rusher before the hands, a tackle's lateral step). Not his push in a block (strength) nor
    // the rush's first step (get-off). -1 = not supplied: as before.
    int acceleration = -1, quickness = -1, change_of_direction = -1;
    template <class F> void each_movement(F f) { for (int* v : {&acceleration, &quickness, &change_of_direction}) if (*v >= 0) f(*v); }
    Scalar weight = 140;    // kg
    BodySize body;          // #184 item 1: height, arm length, shoulders (-1 unsent)

    // Every rating set to `value`.
    static LinemanRatings overall(int value, Scalar weight);
    // Position profiles around an overall rating: tackles are heavy and slower; edge rushers
    // are lighter and quicker, a little less strong.
    static LinemanRatings tackle(int overall);
    static LinemanRatings edge_rusher(int overall);
    RatingCard card; // the full card (card.h, Rob 2026-12-02): every on-field rating, for a job outside his kind's own fields
};

BodyParams body_params_from(const LinemanRatings& r);
// The ratings line play reads (#34 step 4): pulled toward 75, a flatter curve (drill.cpp).
LinemanRatings line_play_ratings(const LinemanRatings& r);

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
// anticipation, with success set by technique. Everything random draws from the world's RNG.
//
// Human controls (Input buttons): Primary = bull rush (with Sprint held: long arm),
// Secondary = swim/rip (stick toward the middle = inside), Tertiary = spin.
class RushPair;

// One blocker against one rusher, both AI or the rusher human, attacking a QB spot that may
// move. Owns everything about that one-on-one: hands, moves, reads and counters, punches,
// re-engagement. Used by the M4 drill (one pair) and by 11-on-11 plays (one pair per rusher).
class RushPair {
public:
    void rebind(World& w) { w_ = &w; } // a copied play's own World (PassPlay::clone)
    enum class Event : std::uint8_t { None, Shed, Hold };

    RushPair(World& w, BodyId blocker, BodyId rusher, const LinemanRatings& blocker_ratings,
             const LinemanRatings& rusher_ratings, RushStyle style, Vec2 outside, bool edge);

    // The rusher's input this tick: the human's (moves from buttons) or the AI's, then shaped by
    // the active move. Also sets this tick's technique modifiers and hand spring.
    Input rusher_input(const Input* human, Vec2 qb);
    Input blocker_input(Vec2 qb) const;
    // Play-action (Rob 2026-11-19): he's read run off the fake and the line firing out, and plays
    // it - squeezing toward the mesh at 45% drive, no rush moves - until he reads pass.
    void set_run_read(bool on) { run_read_ = on; }
    bool run_read() const { return run_read_; }
    // Run blocking: drive into the man and wall him off from the ball carrier's side.
    Input run_block_input(Vec2 carrier) const;
    // A run play: the rusher reads before he uses moves, uses them less, and attacks the ball
    // carrier instead of arcing for a QB.
    void set_run(bool run) { run_ = run; }
    // Run block: the defender's leverage from the front and the slant, added to his edge in the rolls.
    void add_run_edge(Scalar e) { run_edge_ += e; }
    // Run blocking, a double team (docs/research/football-philosophy/11 6.6): a second blocker
    // (`helper`) is hip to hip on this defender. The run roll becomes the double's: he splits it
    // (penetration) rarely, otherwise he's held. release_double() is the helper climbing: the
    // defender gets a fresh single-block roll (a better one if the helper left too early).
    void set_double(const LinemanRatings& helper) { double_ = true; helper_ = helper; }
    const LinemanRatings& blocker_ratings() const { return br_; } // (tests: whose ratings the block plays with)
    void release_double(Scalar early_bonus);
    // Run blocking, a cutoff (11 6.4-6.5): the blocker hinges instead of firing out, so there's no
    // block at the snap; if the defender comes across him, hands lock with the cutoff roll
    // (penetration 0.16 + 0.5e, late shed 0.25 + 0.5e: he chases from behind).
    void set_cutoff() { cutoff_ = true; }
    // Run blocking, gap schemes (11 6.4-6.5, 6.8): this block type's roll (penetration pen + pen_e x e,
    // late shed shed + 0.5e); a pulling blocker with no hands at the snap (late); a defender nobody
    // blocks by design (inactive: hands never lock); and an outcome decided outside the roll (a
    // puller's contest): he gets off at that tick, -1 never.
    void set_run_roll(Scalar pen, Scalar pen_e, Scalar shed)
    {
        custom_roll_ = true;
        roll_pen_ = pen;
        roll_pen_e_ = pen_e;
        roll_shed_ = shed;
    }
    void set_late() { late_ = true; }
    // Run block: which way he drives his man once he's on him (default downfield; a kick-out or
    // trap drives him out toward the sideline).
    void set_drive(Vec2 d) { drive_ = d; }
    // A pass-off: the blocker expects his new man and reaches for him (hands lock from 2 m until
    // the first time they do).
    void set_expecting(Scalar rest_cap = 9) { expecting_ = true; expect_rest_cap_ = rest_cap; }
    void set_inactive(bool on = true) { inactive_ = on; }
    bool inactive() const { return inactive_; }
    bool late() const { return late_; }
    // Pass block (Rob 2026-11-20): a spare blocker on the rusher too - a double team; strength 0..1
    // (the helper's). Set each tick; takes effect on the next.
    void set_pass_help(bool on, Scalar strength = 0) { pass_help_ = on; help_strength_ = strength; }
    bool pass_help() const { return pass_help_; }
    // #89 T2-21: the rusher's power rush as it plays now - under a pass double, no more than his double teams.
    Scalar power_now() const;
    int finish_ticks(int t) const; // #89 T2-26: the late shed's delay, stretched by the blocker's hustle
    void decide_run(int shed_tick)
    {
        run_rolled_ = true;
        run_shed_tick_ = shed_tick;
    }
    bool doubled() const { return double_; }
    // Run block: the roll's shed tick passed `after` ticks ago or more - he's clear of this blocker.
    bool run_beaten(int after = 0) const { return run_ && run_shed_tick_ >= 0 && static_cast<int>(w_->tick()) >= run_shed_tick_ + after; }
    // After the world stepped: re-engage, sheds, holding, random punches.
    Event after_step(Scalar t);

    BodyId blocker() const { return blocker_; }
    BodyId rusher() const { return rusher_; }
    bool engaged() const { return w_->link_between(blocker_, rusher_) != kNoLink; }
    const MoveState& move() const { return move_; }
    Counter active_counter() const { return counter_ticks_ > 0 ? counter_ : Counter::None; }
    bool blocker_hands_out() const { return hands_out_ticks_ > 0; }
    Scalar blocker_lean() const;
    MoveTiming timing(RushMove m) const;

    int moves() const { return moves_; }
    int moves_countered() const { return moves_countered_; }
    Scalar shed_time() const { return shed_time_; }
    RushMove winning_move() const { return winning_move_; }

    void hash_into(Hasher& h) const;

private:
    Input ai_rusher_input(Vec2 qb);
    void start_move(RushMove m, int side);
    void read_move();
    Input apply_move(Input in, Vec2 qb);
    void engage(Scalar at);
    Scalar rng01() { return w_->rng().next_unit(); }

    World* w_; // (a pointer, so a copied play can re-point it: rebind)
    BodyId blocker_;
    BodyId rusher_;
    LinemanRatings br_;
    LinemanRatings rr_;
    RushStyle style_;
    Vec2 outside_;
    bool edge_;

    MoveState move_;
    LinkParams hands_;
    int move_cooldown_ = 0;
    Counter counter_ = Counter::None;
    int counter_ticks_ = 0;
    int hands_out_ticks_ = 0;
    int punch_ticks_ = 0;
    int stagger_ticks_ = 0;
    int lunge_ticks_ = 0;
    Vec2 lunge_dir_;
    int no_link_ticks_ = 0;
    bool spin_wasted_ = false;
    bool run_ = false;
    bool run_read_ = false;      // play-action: he's playing the run fake
    int run_shed_tick_ = -1;     // run block: when the defender gets off it (-1 = he doesn't)
    bool double_ = false;        // run block: doubled by a second blocker
    bool cutoff_ = false;        // run block: a backside cutoff (no block at the snap)
    bool late_ = false;          // run block: a puller (no hands at the snap)
    Vec2 drive_{1, 0};           // run block: drive direction
    bool expecting_ = false;     // pass block: a stunt's pass-off (reaches for his new man)
    Scalar expect_rest_cap_ = 9; // ... and pulls him in to this hand distance (m)
    bool inactive_ = false;      // run block: unblocked by design
    bool pass_help_ = false;     // pass block: a spare blocker doubling the rusher
    Scalar help_strength_ = 0;
    Scalar run_edge_ = 0;
public:
    // #184 item 25 (strength, Locked 2026-12-07): the collision at the engagement, mass x closing speed: the rusher's
    // momentum into the blocker against the blocker's into him, over their weight, x kCollisionEdge a m/s. A climbing
    // guard beats a standing linebacker; a linebacker filling downhill stops the guard in the hole. Marked for tuning.
    Scalar collision_edge() const;
private:        // run block: leverage from the front and the slant
    bool custom_roll_ = false;   // run block: a block type's own roll
    Scalar roll_pen_ = 0, roll_pen_e_ = 0, roll_shed_ = 0;
    LinemanRatings helper_;
    bool run_rolled_ = false;
    std::uint16_t prev_buttons_ = 0;
    // Where the rusher was over the last half second: the blocker reacts to what he saw a
    // moment ago (anticipation sets how long ago), not to where the rusher is right now.
    std::array<Vec2, 32> rusher_trail_{};
    Vec2 blocker_prev_{};          // the blocker where the last step left him (fast mode's engagement replay)
    int trail_pos_ = 0;

    int moves_ = 0;
    int moves_countered_ = 0;
    Scalar shed_time_ = -1;
    RushMove winning_move_ = RushMove::None;
};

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
    bool engaged() const { return pair_->engaged(); }

    const MoveState& move() const { return pair_->move(); }
    Counter active_counter() const { return pair_->active_counter(); }
    // Timing cues for the rusher.
    bool blocker_hands_out() const { return pair_->blocker_hands_out(); } // just punched: can't counter
    Scalar blocker_lean() const { return pair_->blocker_lean(); }         // 0..1: spin bait
    MoveTiming timing(RushMove m) const { return pair_->timing(m); }

    std::uint64_t hash() const;

private:
    void finish(DrillOutcome o);

    DrillSetup setup_;
    World w_;
    BodyId blocker_ = 0;
    BodyId rusher_ = 0;
    Vec2 qb_;
    std::unique_ptr<RushPair> pair_;
    bool blocker_was_down_ = false;
    DrillReport report_;
};

} // namespace fsim
