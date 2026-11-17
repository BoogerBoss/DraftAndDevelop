#pragma once

#include <cmath>
#include <cstdint>
#include <string_view>
#include <vector>

#include "footballsim/rng.h"

namespace fmgmt {

// Deterministic randomness for management. Wraps the sim's PCG32 (the only sim header mgmt uses)
// and adds the few distributions management needs. Never use std:: distributions or std::shuffle:
// their output differs between standard libraries.
class Rng {
public:
    explicit Rng(std::uint64_t seed = 1, std::uint64_t stream = fsim::Pcg32::kDefaultStream) : pcg_(seed, stream) {}

    // A child generator for one sub-task, so adding draws in one system never shifts another.
    Rng fork(std::string_view label) { return Rng(next_u64() ^ hash(label), hash(label) | 1u); }

    std::uint64_t next_u64()
    {
        const std::uint64_t hi = pcg_.next_u32();
        return (hi << 32) | pcg_.next_u32();
    }
    double unit() { return pcg_.next_unit(); }                        // [0, 1)
    double uniform(double lo, double hi) { return lo + (hi - lo) * unit(); }
    int below(int n) { return n <= 0 ? 0 : static_cast<int>(pcg_.next_below(static_cast<std::uint32_t>(n))); }
    int range(int lo, int hi) { return lo + below(hi - lo + 1); }  // inclusive
    bool chance(double p) { return unit() < p; }

    // Normal(mean, sd) by Box-Muller (no cached second value, so the sequence stays simple).
    double gauss(double mean = 0.0, double sd = 1.0)
    {
        double u1 = unit();
        if (u1 < 1e-300) u1 = 1e-300;
        const double u2 = unit();
        return mean + sd * std::sqrt(-2.0 * std::log(u1)) * std::cos(6.283185307179586 * u2);
    }

    // Triangular(lo, hi, mode).
    double triangular(double lo, double hi, double mode)
    {
        const double u = unit();
        const double c = (mode - lo) / (hi - lo);
        return u < c ? lo + std::sqrt(u * (hi - lo) * (mode - lo)) : hi - std::sqrt((1 - u) * (hi - lo) * (hi - mode));
    }

    // Index picked with the given non-negative weights (returns 0 if all weights are zero).
    template <class W>
    int weighted(const std::vector<W>& weights)
    {
        double total = 0;
        for (const auto& w : weights) total += static_cast<double>(w);
        if (total <= 0) return 0;
        double r = unit() * total;
        for (std::size_t i = 0; i < weights.size(); ++i) {
            r -= static_cast<double>(weights[i]);
            if (r < 0) return static_cast<int>(i);
        }
        return static_cast<int>(weights.size()) - 1;
    }

    template <class T>
    void shuffle(std::vector<T>& v)
    {
        for (int i = static_cast<int>(v.size()) - 1; i > 0; --i) {
            const int j = below(i + 1);
            std::swap(v[static_cast<std::size_t>(i)], v[static_cast<std::size_t>(j)]);
        }
    }

    template <class T>
    const T& pick(const std::vector<T>& v) { return v[static_cast<std::size_t>(below(static_cast<int>(v.size())))]; }

    // FNV-1a of a label; also used to derive stable per-item randomness (see fog).
    static std::uint64_t hash(std::string_view s, std::uint64_t h = 0xcbf29ce484222325ULL)
    {
        for (char c : s) h = (h ^ static_cast<std::uint8_t>(c)) * 0x100000001b3ULL;
        return h;
    }

private:
    fsim::Pcg32 pcg_;
};

// Stable "random" numbers from a key, independent of draw order: the same key always gives the same
// value. Used where a value must not change when unrelated things are generated (fog noise per
// team / player / rating, coin flips).
struct KeyedNoise {
    std::uint64_t seed = 0;
    std::uint64_t mix(std::uint64_t h) const
    {
        h ^= seed + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 33; h *= 0xc4ceb9fe1a85ec53ULL; h ^= h >> 33;
        return h;
    }
    double unit(std::string_view key) const { return static_cast<double>(mix(Rng::hash(key)) >> 11) * (1.0 / 9007199254740992.0); }
    double gauss(std::string_view key) const
    {
        double u1 = unit(key);
        if (u1 < 1e-300) u1 = 1e-300;
        const std::uint64_t h2 = mix(Rng::hash(key) ^ 0x5bd1e995ULL);
        const double u2 = static_cast<double>(h2 >> 11) * (1.0 / 9007199254740992.0);
        return std::sqrt(-2.0 * std::log(u1)) * std::cos(6.283185307179586 * u2);
    }
};

inline double clampd(double v, double lo, double hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline int roundi(double v) { return static_cast<int>(std::lround(v)); }
inline double round1(double v) { return std::round(v * 10.0) / 10.0; }

} // namespace fmgmt
