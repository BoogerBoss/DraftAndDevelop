#pragma once

#include <cstdint>

#include "footballsim/body.h"
#include "footballsim/vec.h"

namespace fsim {

// The ball is the one fully 3D object in the sim (HANDOFF 4.1): position and velocity in
// metres, z = height above the turf.
enum class BallState : std::uint8_t {
    Held,     // carried by `holder`
    InFlight, // thrown, following a ballistic arc
    Dead,     // on the ground / play over
};

struct Ball {
    BallState state = BallState::Held;
    BodyId holder = kNoBody;
    Vec3 pos;
    Vec3 vel;
};

inline constexpr Scalar kReleaseHeight = Scalar(1.9); // QB's hand at release
inline constexpr Scalar kCatchHeight = Scalar(1.3);   // where a pass is aimed: the chest

// One tick of flight: gravity only for now (drag and spin later). Returns true while the ball
// is still in the air; on reaching the ground it's left at z = 0.
bool step_ball(Ball& b, Scalar dt = kTickDt);

// Where and when a ball in flight comes down through `height` (on the way down).
// Returns false if it never will (already below and falling, or no flight).
bool ball_arrival(const Ball& b, Scalar height, Vec3& at, Scalar& time);

enum class ThrowType : std::uint8_t {
    Bullet, // fastest arc the arm allows: hard to undercut, hard to drop in over defenders
    Touch,  // in between: a little air under it, over a linebacker, still arrives quickly
    Lob,    // high, slow arc: drops in over the top, but gives deep defenders time to close
};

struct ThrowSolution {
    Vec3 velocity;
    Scalar time = 0; // seconds to reach the target
    bool in_range = false; // false: beyond the arm; velocity is the farthest-reaching attempt
};

// Velocity that takes a ball from `from` to `to` thrown at no more than `max_speed` m/s.
ThrowSolution solve_throw(Vec3 from, Vec3 to, Scalar max_speed, ThrowType type);

} // namespace fsim
