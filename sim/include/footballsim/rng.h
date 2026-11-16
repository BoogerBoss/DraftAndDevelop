#pragma once

#include <cstdint>

#include "footballsim/scalar.h"

namespace fsim {

// PCG32 (XSH-RR, 64-bit state), per O'Neill's reference pcg32_random_r. Small, fast, and gives
// the same sequence on every platform. The sim owns exactly one per game; never use rand() or
// engine random anywhere in the sim.
class Pcg32 {
public:
    static constexpr std::uint64_t kDefaultStream = 0xda3e39cb94b95bdbULL;

    explicit Pcg32(std::uint64_t seed = 0x853c49e6748fea9bULL, std::uint64_t stream = kDefaultStream)
    {
        reseed(seed, stream);
    }

    void reseed(std::uint64_t seed, std::uint64_t stream = kDefaultStream)
    {
        state_ = 0;
        inc_ = (stream << 1u) | 1u;
        next_u32();
        state_ += seed;
        next_u32();
    }

    std::uint32_t next_u32()
    {
        const std::uint64_t old = state_;
        state_ = old * 6364136223846793005ULL + inc_;
        const auto xorshifted = static_cast<std::uint32_t>(((old >> 18u) ^ old) >> 27u);
        const auto rot = static_cast<std::uint32_t>(old >> 59u);
        return (xorshifted >> rot) | (xorshifted << ((32u - rot) & 31u));
    }

    // Uniform integer in [0, bound), without modulo bias. bound must be > 0.
    std::uint32_t next_below(std::uint32_t bound)
    {
        const std::uint32_t threshold = (~bound + 1u) % bound; // == 2^32 % bound
        for (;;) {
            const std::uint32_t r = next_u32();
            if (r >= threshold) return r % bound;
        }
    }

    // Uniform Scalar in [0, 1) with 53 bits of precision.
    Scalar next_unit()
    {
        const std::uint64_t a = next_u32() >> 5; // 27 bits
        const std::uint64_t b = next_u32() >> 6; // 26 bits
        return static_cast<Scalar>((a << 26) | b) * (Scalar(1) / Scalar(9007199254740992.0)); // 2^53
    }

    // Uniform Scalar in [lo, hi).
    Scalar next_range(Scalar lo, Scalar hi) { return lo + (hi - lo) * next_unit(); }

    // True with probability p.
    bool chance(Scalar p) { return next_unit() < p; }

    std::uint64_t state() const { return state_; }
    std::uint64_t increment() const { return inc_; }

private:
    std::uint64_t state_ = 0;
    std::uint64_t inc_ = 0;
};

} // namespace fsim
