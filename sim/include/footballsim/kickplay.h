#pragma once

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

#include "footballsim/ball.h"
#include "footballsim/contact.h"
#include "footballsim/events.h"
#include "footballsim/hash.h"
#include "footballsim/owned.h"
#include "footballsim/passplay.h"
#include "footballsim/world.h"

namespace fsim {

// Live kicking plays (Rob 2026-11-19; docs/rulebook.md section 24; research 07-special-teams).
//
// Field frame: x is metres from the RECEIVING team's goal line, toward the kicking team's; the
// returner runs toward +x (the kicking team's goal line is at 100 yd). y as everywhere else (+ left
// from the receivers' view, the field's centre at 0).

// The kicker's (kick power, kick accuracy) or the punter's (punt power, punt accuracy) - a punt reads the punter's
// own. A punt's hang comes from its power and accuracy together (person-bible, Punt power, Locked 2026-11-23 #89:
// there is no hang rating; audit F5).
struct KickerRatings {
    int power = 75;    // distance (kickoffs and punts), field-goal range
    int accuracy = 75; // placement: landing spot, the field goal's line
    Scalar weight = 95;
};

enum class KickType : std::uint8_t { Kickoff, Punt };

enum class KickResult : std::uint8_t {
    Touchback,  // kickoff in the air into the end zone (receivers at Rules 35); punt into the end zone (20)
    Returned,   // run back and tackled (or out of bounds)
    ReturnTD,
    FairCatch,
    Downed,     // a punt that stops or is downed by the kicking team
    OutOfBounds, // a punt out of bounds (at the spot) / a kickoff out of bounds (receivers at the 40)
    Short,      // a kickoff that lands short of the landing zone: receivers at the 40
    MuffLost,   // the returner muffs it and the kicking team recovers
    Blocked,    // a punt blocked
};
const char* to_string(KickResult r);

struct KickSetup {
    KickType type = KickType::Kickoff;
    std::uint64_t seed = 1;
    int step_ticks = 1, substeps = 1; // fast mode (World::set_step): ticks a step, physics passes a step
    Scalar engage_arm = 0;            // ... and its engagement arm (m)
    Scalar read_ahead = 0;            // ... and its read-ahead
    Scalar hold_scale = 1;            // ... and its hold scale
    // Kickoff: the kick spot (yards from the receivers' goal; 65 = the kicking team's 35). Punt: the
    // line of scrimmage, yards from the receivers' goal.
    Scalar spot = 65;
    // The kicking team's plan: kickoff - aim through the end zone (a touchback) or into the landing
    // zone; punt - pin it inside the 10 (from plus territory) or kick for distance.
    bool deep = false;
    bool pin = false;
    KickerRatings kicker;
    std::array<SkillRatings, 10> coverage{};  // kickoff: the 10 on the line; punt: gunners [0], [1], then the rest
    std::array<SkillRatings, 10> blockers{};  // the return team's blockers (punt: vises [0], [1], then the rest)
    SkillRatings returner;
    // The special teams coordinators (backlog #48), 0..1, 0.5 = league average: the kicking team's
    // (its coverage) and the return team's (its blocks).
    Scalar cover_coach = Scalar(0.5), return_coach = Scalar(0.5);
    // The rules (game.h Rules).
    Scalar kickoff_touchback = 35, kickoff_short_spot = 40, punt_touchback = 20;
    Scalar punt_block_rate = Scalar(0.004);
    // The long snapper's long snap (#89 T3-30; -1 = not supplied, plays as 75): the snap's time, the
    // block odds it leaves, the odd bad snap (long_snap_time() and the rest, below).
    int long_snap = -1;
};

struct KickReport {
    KickResult result = KickResult::Returned;
    Scalar spot = 0;        // where the receiving team takes over, yards from their goal (100 = a return TD)
    Scalar landed = 0;      // where the kick came down, yards from the receivers' goal (negative: in the end zone)
    Scalar hang = 0;        // s in the air
    Scalar gross = 0;       // punts: line of scrimmage to where it came down, yards
    Scalar return_yards = 0;
    bool fumble_lost = false; // the returner fumbled after the catch and the kicking team recovered
    bool bad_snap = false;    // a punt: the snap was off target (#89 T3-30)
    Scalar snap_time = 0;     // a punt: the snap's time, s
    int blocks = 0;           // blocks made in space (a coverer walled off)
    int held_ticks = 0;       // coverer-ticks held by a block (tuning)
    int return_end = 0;       // a return ended: 0 tackled, 1 out of bounds, 2 the clock (tuning)
    int end_by = -1;          // ... the nearest coverer then (0-9, 10 the kicker)
    bool end_behind = false;  // ... and he came from behind
    ContactStats tackling;
    Scalar end_time = 0;
};

class KickPlay {
public:
    explicit KickPlay(const KickSetup& setup);
    std::unique_ptr<KickPlay> clone() const; // a copy as it stands (the presentation's look-ahead; PassPlay::clone)
    // human: your returner (Rob 2026-12-04; rulebook 24 "Your return"), null = the AI. The AI drives him until the
    // stick moves past kHumanTakeOver, then he's yours: the stick (RT sprints), before the catch and as the carrier
    // (the carrier's moves). Y on a punt in the air: a fair catch. X with the ball in your end zone: a knee (touchback).
    void step(const Input* human = nullptr);
    KickReport run();
    bool human_live() const { return human_live_; } // the human has taken the returner over
    bool over() const { return over_; }
    const KickReport& report() const { return report_; }
    // The play's moments so far, in order (#110 layer A; events.h). Empty in fast mode.
    const std::vector<PlayEvent>& events() const { return events_; }
    const World& world() const { return w_; }
    const Ball& ball() const { return ball_; }
    BodyId returner() const { return returner_; }
    BodyId kicker() const { return kicker_; }
    BodyId coverer(int i) const { return cover_[static_cast<std::size_t>(i)]; }
    BodyId blocker(int i) const { return block_[static_cast<std::size_t>(i)]; }
    const ContactSystem* contact() const { return contact_.get(); }
    bool released() const { return released_; }
    bool was_blocked(int coverer) const { return rolled_[static_cast<std::size_t>(coverer)]; } // a blocker got on him at some point
    std::uint64_t hash() const;

private:
    void advance(); // one step of the play (step() = advance + log_events)
    void log_events();
    void kick();
    void finish(KickResult r, Scalar spot);
    void returner_ai(std::vector<BodyInput>& frame);
    void coverage_ai(std::vector<BodyInput>& frame);
    void blocker_ai(std::vector<BodyInput>& frame);
    void walls();
    void catch_or_land();
    Vec2 landing() const { return {land_.x, land_.y}; }
    Scalar rng01() { return w_.rng().next_unit(); }

    KickSetup setup_;
    World w_;
    Ball ball_;
    KickReport report_;
    BodyId kicker_ = kNoBody, returner_ = kNoBody;
    std::array<BodyId, 10> cover_{}, block_{};
    std::array<int, 10> man_{};         // each blocker's coverage man
    std::array<int, 10> held_until_{};  // a coverer held by his blocker until this tick (0 = not yet caught)
    std::array<bool, 10> rolled_{};
    std::array<int, 10> engaged_{};     // blocks made on a coverer (a punt's: the jam, then the block at the return)
    std::array<int, 10> freed_at_{};    // the tick his last block came off
    std::array<LinkId, 10> hands_{kNoLink, kNoLink, kNoLink, kNoLink, kNoLink, kNoLink, kNoLink, kNoLink, kNoLink, kNoLink}; // a coverer's blocker's hands on him
    std::array<Scalar, 10> lane_{};     // each coverer's lane (m across, relative to the ball)
    Owned<ContactSystem> contact_;
    std::array<Scalar, 10> seam_err_{}; // #184 item 120: the returner's misjudgement of each coverer's spot across (m)
    bool seam_drawn_ = false;
    Vec3 land_;                          // where the kick comes down
    Scalar kick_time_ = 0;               // when the ball is kicked (punt: after the snap and get-off)
    bool aimed_away_ = false; // a punt aimed at the sideline away from a dangerous returner
    Scalar misjudge_ = 0;     // the returner's misjudging of the coverage on this punt, s (#89 T3-31)
    bool kicked_ = false, released_ = false, landed_ = false, fielded_ = false, fair_catch_ = false, let_go_ = false;
    bool over_ = false;
    // Your return: the human's input this step, whether he has taken the returner over, and whether a human has
    // driven him at all this play (then a return ended in the end zone is a touchback).
    const Input* human_ = nullptr;
    bool human_live_ = false;
    // #110 play events and what log_events has already seen.
    std::vector<PlayEvent> events_;
    bool seen_kick_ = false, seen_fielded_ = false, seen_over_ = false;
    ContactWatch seen_contact_;
};

// A field goal or extra point, kicked live: the ball's flight from the hold (7 yd behind the line)
// toward the uprights at the back of the end zone, with the kicker's power and accuracy, from the
// hash. distance = the kick's length in yards (line of scrimmage + 17). Blocked with a small chance
// (the rush). Deterministic from rng.
struct FieldGoalResult {
    bool good = false;
    bool blocked = false;
    bool short_ = false; // under the crossbar
    bool bad_snap = false; // the snap was off target (#89 T3-30): the hold was bobbled
    bool no_kick = false;  // ... and never got down: no kick (not good)
    Scalar miss_by = 0;  // m wide of the nearer upright (0 if inside)
    // The ball off the foot, for drawing: from the hold (z 0.2 m) with x toward the uprights, y as the
    // field's (the ball's y = hash + v.y / v.x x the distance run). Zero if blocked.
    Vec3 launch_vel{};
};
FieldGoalResult kick_field_goal(const KickerRatings& k, Scalar distance_yards, Scalar hash_y, Scalar block_rate, Pcg32& rng,
                                int long_snap = -1);

// The long snap (#89 T3-30; rulebook 24). r = the snapper's long snap, -1 = not supplied (plays as 75,
// exactly today's: 0.8 s, no bad snaps). Time to the punter = 0.8 + 0.4 x (0.75 - r) s (99 0.70 s,
// 50 0.90 s); the block odds x clamp(1 + 2 x (0.75 - r), 0.5, 2); a bad snap with chance
// 0.03 x max(0, 0.75 - r) (a 50 one in 133, 75 and up never).
Scalar long_snap_time(int r);
Scalar long_snap_block(int r);
Scalar long_snap_bad(int r);

} // namespace fsim
