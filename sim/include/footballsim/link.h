#pragma once

#include <cstdint>

#include "footballsim/body.h"

namespace fsim {

using LinkId = std::uint32_t;
inline constexpr LinkId kNoLink = 0xffffffffu;

// Hands locked on an opponent, modelled as a spring-damper between the two body centres.
// Inside hands = stiffer (control); outside hands = softer (easier to escape).
struct LinkParams {
    Scalar rest_length = Scalar(0.9); // m between centres: about arm's length
    Scalar stiffness = 20000;         // N/m
    Scalar damping = 1500;            // N/(m/s)
    Scalar break_force = 2500;        // N of pull that tears the hands free (a shed)
};

struct Link {
    LinkId id = 0;
    BodyId a = 0; // always the lower id
    BodyId b = 0;
    LinkParams params;
    Scalar tension = 0; // last tick: > 0 pulling together, < 0 pushing apart (N)
};

} // namespace fsim
