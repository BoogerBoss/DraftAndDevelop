#pragma once

#include <cstdint>

#include "footballsim/vec.h"

namespace fsim {

using BodyId = std::uint16_t;

enum class Side : std::uint8_t { Offense, Defense };

// Physical traits of a body. In M2 these are derived from ratings (strength, footwork, ...).
struct BodyParams {
    Scalar mass = 100;          // kg
    Scalar radius = Scalar(0.35); // m
    Scalar max_speed = Scalar(7.5);   // m/s, jogging/cruising
    Scalar sprint_speed = Scalar(9.0); // m/s, with sprint held
    Scalar max_accel = Scalar(6.0);    // m/s^2
};

// One player on the field: a 2D body. Position and velocity are on the field plane;
// facing is a unit vector.
struct Body {
    BodyId id = 0;
    Side side = Side::Offense;
    BodyParams params;
    Vec2 pos;
    Vec2 vel;
    Vec2 facing{1, 0};
};

} // namespace fsim
