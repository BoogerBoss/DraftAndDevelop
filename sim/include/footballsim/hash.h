#pragma once

#include <bit>
#include <cstdint>

#include "footballsim/vec.h"

namespace fsim {

// FNV-1a 64-bit. Used for state hashes: two runs with the same seed and inputs must produce the
// same hash, bit for bit.
class Hasher {
public:
    void add_u8(std::uint8_t v) { h_ = (h_ ^ v) * kPrime; }
    void add_u16(std::uint16_t v) { add_bytes(v, 2); }
    void add_u32(std::uint32_t v) { add_bytes(v, 4); }
    void add_u64(std::uint64_t v) { add_bytes(v, 8); }
    void add(Scalar v) { add_u64(std::bit_cast<std::uint64_t>(v)); }
    void add(Vec2 v) { add(v.x); add(v.y); }
    void add(Vec3 v) { add(v.x); add(v.y); add(v.z); }

    std::uint64_t value() const { return h_; }

private:
    static constexpr std::uint64_t kOffset = 0xcbf29ce484222325ULL;
    static constexpr std::uint64_t kPrime = 0x100000001b3ULL;

    void add_bytes(std::uint64_t v, int n)
    {
        for (int i = 0; i < n; ++i) add_u8(static_cast<std::uint8_t>(v >> (8 * i)));
    }

    std::uint64_t h_ = kOffset;
};

} // namespace fsim
