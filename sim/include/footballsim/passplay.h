#pragma once

#include <array>
#include <memory>
#include <cstdint>
#include <vector>

#include "footballsim/ball.h"
#include "footballsim/contact.h"
#include "footballsim/world.h"

namespace fsim {

// Ratings are 0..100.
struct SkillRatings {
    int speed = 75;
    int route_running = 75; // sharpness of cuts
    int hands = 75;         // catching
    int awareness = 75;     // reaction time (coverage reads, tracking the ball)
    int ball_skills = 75;   // contested catches, breakups, interceptions
    Scalar weight = 92;     // kg
    // With the ball (stage 2 contact)
    int elusiveness = 75;
    int break_tackle = 75;
    int ball_security = 75;
    // Tackling (defenders)
    int tackling = 75;
    int hit_power = 75;
};

struct QbRatings {
    int arm = 80;       // throw speed
    int accuracy = 80;  // ball placement
    int decisions = 80; // reading the field: on time, and not into coverage
    Scalar weight = 102;
};

BodyParams skill_params(const SkillRatings& r);
BodyParams qb_params(const QbRatings& r);

enum class Route : std::uint8_t { Go, Slant, Out, Dig, Post, Corner, Curl, Hitch, Flat, Seam, Drag };
const char* to_string(Route r);

enum class Coverage : std::uint8_t { Cover1, Cover2, Cover3 };
const char* to_string(Coverage c);

// A pass concept: one route per receiver (A, B, X, Y, RB) and the QB's read order.
struct PassConcept {
    const char* name;
    Route routes[5];
    int progression[5];
};
const std::vector<PassConcept>& playbook();

enum class PassOutcome : std::uint8_t { InProgress, Complete, Incomplete, Interception, Sack };
const char* to_string(PassOutcome o);

enum class PlayPhase : std::uint8_t { Dropback, BallInAir, AfterCatch, Over };

struct PassReport {
    PassOutcome outcome = PassOutcome::InProgress;
    bool touchdown = false;
    bool dropped = false;
    bool broken_up = false;
    bool contested = false;
    bool thrown_away = false;
    int target = -1;               // receiver index 0..4
    Scalar time_to_throw = -1;     // s
    Scalar separation = -1;        // m: target's nearest defender at the throw
    Scalar air_yards = 0;          // where it was caught, past the line
    Scalar yards = 0;              // net gain on the play
    Scalar end_time = 0;
    bool fumbled = false;
    bool defense_recovered = false;
    ContactStats tackling;         // after the catch
};

struct PassSetup {
    int play = 0;                  // index into playbook()
    Coverage coverage = Coverage::Cover3;
    QbRatings qb;
    std::array<SkillRatings, 5> receivers{};
    std::array<SkillRatings, 7> defenders{};
    std::uint64_t seed = 1;
    Scalar pass_clock = 4;         // 7-on-7: no rush, the QB must throw within this
    Scalar yards_to_goal = 65;
};

// Build stage 1: one 7-on-7 passing play (QB + 5 receivers vs 7 defenders, no line). The
// offense attacks +x from a line of scrimmage at x = 0. Receivers run their routes, defenders
// play man or zone off what they *see* (with a reaction lag set by awareness), the QB reads his
// progression (or the human taps a receiver's button), the 3D ball flies, and the sim decides
// catch, drop, breakup or interception, then the run after the catch until he's tackled (the
// stage 2 contact system: misses, arm tackles, wraps, broken tackles, hits, fumbles).
//
// Human controls: before the throw you are the QB (stick moves in the pocket; A/B/X/Y/RB
// throws to that receiver: tap = bullet, hold LT (kButtonSixth) = touch, hold RT (Sprint) = lob).
// After a catch you drive the carrier.
class PassPlay {
public:
    explicit PassPlay(const PassSetup& setup);

    void step(const Input* human = nullptr);
    PassReport run();

    bool over() const { return phase_ == PlayPhase::Over; }
    PlayPhase phase() const { return phase_; }
    const PassReport& report() const { return report_; }
    const PassSetup& setup() const { return setup_; }
    const PassConcept& pass_concept() const;

    const World& world() const { return w_; }
    const Ball& ball() const { return ball_; }
    const ContactSystem* contact() const { return contact_.get(); }
    BodyId qb() const { return qb_; }
    BodyId receiver(int i) const { return receivers_[static_cast<std::size_t>(i)]; }
    BodyId defender(int i) const { return defenders_[static_cast<std::size_t>(i)]; }
    // The body a human drives right now: the QB, then the ball carrier.
    BodyId human_body() const;
    // Where the ball is coming down (valid while it's in the air).
    Vec3 ball_target() const { return ball_target_; }

    std::uint64_t hash() const;

private:
    struct Zone {
        Vec2 landmark;
        Scalar y_min, y_max;
        bool deep;
    };

    Input qb_ai();
    Input receiver_ai(int i);
    Input defender_ai(int i);
    void throw_to(int target, ThrowType type, bool throw_away = false);
    void resolve_ball();
    void after_step();
    void end(PassOutcome o);
    Scalar separation_of(int i) const;
    bool route_ready(int i) const;
    Vec2 predict_route(int i, Scalar t) const;
    Vec2 seen(BodyId id, int lag) const;
    int defender_lag(int i) const;
    Scalar rng01() { return w_.rng().next_unit(); }
    Scalar normal();

    PassSetup setup_;
    World w_;
    Ball ball_;
    BodyId qb_ = 0;
    std::array<BodyId, 5> receivers_{};
    std::array<BodyId, 7> defenders_{};
    std::array<std::vector<Vec2>, 5> paths_;   // route waypoints per receiver
    std::array<int, 5> waypoint_{};
    std::array<int, 7> man_{};                  // man assignment (receiver index), -1 = zone
    std::array<Zone, 7> zones_{};
    std::array<bool, 13> tried_{};              // body already had his chance at this ball
    // Everyone's position over the last half second, for reaction lag.
    std::vector<std::array<Vec2, 32>> trail_;
    int trail_pos_ = 0;

    PlayPhase phase_ = PlayPhase::Dropback;
    BodyId carrier_ = kNoBody;
    Vec3 ball_target_;
    int throw_tick_ = -1;
    int read_index_ = 0;   // QB AI: which progression receiver he's looking at
    int read_ticks_ = 0;   // and for how long
    std::uint16_t prev_buttons_ = 0;
    std::unique_ptr<ContactSystem> contact_; // after the catch
    PassReport report_;
};

} // namespace fsim
