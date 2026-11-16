#pragma once

#include <cmath>
#include <cstdint>

namespace fsim {

// Every number in the sim goes through Scalar. Today it is a double; if online play ever needs
// bit-identical results across machines, this (and the helpers below) is the one place to swap
// in fixed-point.
using Scalar = double;

// Fixed sim tick rate. The sim never reads the wall clock.
inline constexpr int kTicksPerSecond = 60;
inline constexpr Scalar kTickDt = Scalar(1) / Scalar(kTicksPerSecond);

// Units: metres, kilograms, seconds. Field helpers convert from yards.
inline constexpr Scalar kMetresPerYard = Scalar(0.9144);
constexpr Scalar yards(Scalar y) { return y * kMetresPerYard; }

inline Scalar sqrt(Scalar v) { return std::sqrt(v); }
inline Scalar abs(Scalar v) { return std::fabs(v); }
inline Scalar cos(Scalar v) { return std::cos(v); }
inline Scalar sin(Scalar v) { return std::sin(v); }

constexpr Scalar clamp(Scalar v, Scalar lo, Scalar hi) { return v < lo ? lo : (v > hi ? hi : v); }
constexpr Scalar min(Scalar a, Scalar b) { return a < b ? a : b; }
constexpr Scalar max(Scalar a, Scalar b) { return a > b ? a : b; }

} // namespace fsim
