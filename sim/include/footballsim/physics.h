#pragma once

#include "footballsim/body.h"

namespace fsim {

// Tunables for the 2D solver. Rough first values; M4's tuning runs refine them.
inline constexpr Scalar kGravity = Scalar(9.81);

// Stability (balance reserve 0..1).
inline constexpr Scalar kStabilityDrainRate = 1;            // per second, per unit of overload
inline constexpr Scalar kStabilityRecoverRate = Scalar(0.4); // per second when not overloaded
inline constexpr Scalar kStumbleBelow = Scalar(0.35);
inline constexpr Scalar kRecoverAbove = Scalar(0.6);         // hysteresis back to Upright
inline constexpr Scalar kStumbleDriveFactor = Scalar(0.4);
inline constexpr Scalar kGetUpStability = Scalar(0.5);

// Contacts.
inline constexpr int kContactIterations = 4;
inline constexpr Scalar kContactSlop = Scalar(0.005);     // m of overlap allowed
inline constexpr Scalar kContactCorrection = Scalar(0.8); // fraction of overlap fixed per pass
inline constexpr Scalar kContactReach = Scalar(0.5);     // m beyond touching still checked (broad phase)
// Player capsules, Part 2 (starting values, tunable; Ball Carrying and Tackling to define). A fallen man's body slides
// on with the hit's shared momentum (fall_vel), stopping with today's feel: the picture's carry braked a sprint at
// 28 m/s^2 (8 m/s to nothing in about 3.5 ft). He tips from upright to flat over kFallTipTime.
inline constexpr Scalar kFallSlideDecel = Scalar(28);    // m/s^2
// Player capsules Part 3 (starting values; Ball Carrying and Tackling rules them): stepping over a body - top speed
// x kOverSpeed, turning x kOverTurn, a trip kTripBase at full speed (none at a walk), a trip a fall kTripFall of the time;
// a hurdle kHurdleAir s in the air.
inline constexpr Scalar kOverSpeed = Scalar(2) / 3, kOverTurn = Scalar(0.5), kTripBase = Scalar(0.02), kTripFall = Scalar(0.25);
inline constexpr Scalar kHurdleAir = Scalar(0.4);
inline constexpr Scalar kFallTipTime = Scalar(0.45);     // s

// Pad level -> force multiplier: low pads win (1.15 at 0, 0.85 at 1).
inline Scalar leverage(Scalar pad_level)
{
    return Scalar(1.15) - Scalar(0.3) * clamp(pad_level, 0, 1);
}

// Most horizontal force the ground can give this body before its feet slip.
inline Scalar max_ground_force(const BodyParams& p) { return p.traction * p.mass * kGravity; }

// Most drive force this body can apply right now: strength x leverage, cut while stumbling,
// and never more than traction allows. Fallen bodies drive with nothing.
Scalar max_drive_force(const Body& b);
// With hands on him (or his on a man): his contact push (#184 item 23) where it's set.
Scalar max_drive_force(const Body& b, bool in_contact);

// How well a body resists a force from a given direction:
// 1.0 = square in the chest, 0.8 = from the side, 0.6 = from behind.
Scalar facing_factor(Vec2 facing, Vec2 force);

// External force a body can take without losing balance.
Scalar balance_threshold(const BodyParams& p, Scalar facing_factor);

// Result of one balance update.
struct BalanceChange {
    bool stumbled = false;  // Upright -> Stumbling
    bool recovered = false; // Stumbling -> Upright
    bool fell = false;      // -> Fallen
};

// One tick of balance for an upright or stumbling body under `external_force`: force above
// the threshold drains stability (in proportion to the overload), below it stability recovers.
// Low stability -> stumble; zero -> fall. Does nothing to fallen bodies.
BalanceChange update_balance(Body& b, Vec2 external_force, Scalar dt = kTickDt);

} // namespace fsim
