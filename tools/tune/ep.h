// Shared by the tuner's play-level tools (paired.cpp, stability.cpp): a parallel loop, and an expected-points table
// built from games' own play records (the offense's next score in the half, by down, distance and field position).
// Every number here is a placeholder to tune (the buckets, the 30-play floors).
#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <thread>
#include <vector>

#include "footballsim/game.h"

namespace tunetools {

template <class F> void par_for_p(int n, F f)
{
    std::atomic<int> next{0};
    std::vector<std::thread> pool;
    const int nt = std::max(1, std::min(int(std::thread::hardware_concurrency()), n));
    for (int k = 0; k < nt; ++k)
        pool.emplace_back([&] {
            for (int i = next++; i < n; i = next++) f(i);
        });
    for (std::thread& t : pool) t.join();
}

// Expected points: the offense's next score in the half (+ his, - theirs, 0 none), by down (1-4), distance bucket and
// yardline (5-yard bins from his own goal). Thin buckets fall back to down x yardline, then the yardline alone.
constexpr int kDistBuckets = 7, kYardBins = 20;
inline int dist_bucket(int d) { return d <= 1 ? 0 : d <= 3 ? 1 : d <= 6 ? 2 : d <= 9 ? 3 : d == 10 ? 4 : d <= 15 ? 5 : 6; }
inline int yard_bin(int yl) { return std::clamp((yl - 1) / 5, 0, kYardBins - 1); }

struct EpTable {
    std::array<double, 4 * kDistBuckets * kYardBins> s{}, n{};
    std::array<double, 4 * kYardBins> s2{}, n2{};
    std::array<double, kYardBins> s3{}, n3{};
    void add(int down, int dist, int yl, double v)
    {
        const int d = std::clamp(down, 1, 4) - 1, y = yard_bin(yl);
        const std::size_t i = std::size_t((d * kDistBuckets + dist_bucket(dist)) * kYardBins + y);
        s[i] += v;
        n[i] += 1;
        s2[std::size_t(d * kYardBins + y)] += v;
        n2[std::size_t(d * kYardBins + y)] += 1;
        s3[std::size_t(y)] += v;
        n3[std::size_t(y)] += 1;
    }
    double at(int down, int dist, int yl) const
    {
        const int d = std::clamp(down, 1, 4) - 1, y = yard_bin(std::clamp(yl, 1, 99));
        const std::size_t i = std::size_t((d * kDistBuckets + dist_bucket(dist)) * kYardBins + y);
        if (n[i] >= 30) return s[i] / n[i];
        if (n2[std::size_t(d * kYardBins + y)] >= 30) return s2[std::size_t(d * kYardBins + y)] / n2[std::size_t(d * kYardBins + y)];
        return n3[std::size_t(y)] > 0 ? s3[std::size_t(y)] / n3[std::size_t(y)] : 0;
    }
};

inline bool scrimmage(fsim::PlayKind k)
{
    return k == fsim::PlayKind::Pass || k == fsim::PlayKind::Run || k == fsim::PlayKind::Scramble || k == fsim::PlayKind::Sack;
}

// One game's next-score values, from its play records (scores before each snap; the next change in the half).
inline void add_game(EpTable& ep, const std::vector<fsim::PlayRecord>& plays)
{
    using fsim::PlayRecord;
    auto home = [](const PlayRecord& p) { return p.offense == 0 ? int(p.score_off) : int(p.score_def); };
    auto away = [](const PlayRecord& p) { return p.offense == 0 ? int(p.score_def) : int(p.score_off); };
    auto half = [](const PlayRecord& p) { return p.quarter <= 2 ? 0 : p.quarter <= 4 ? 1 : 2; };
    for (std::size_t i = 0; i < plays.size(); ++i) {
        const PlayRecord& p = plays[i];
        if (!scrimmage(p.kind) || p.down < 1) continue;
        double v = 0;
        for (std::size_t j = i + 1; j < plays.size(); ++j) {
            const PlayRecord& q = plays[j];
            if (half(q) != half(p)) break;
            const int dh = home(q) - home(p), da = away(q) - away(p);
            if (dh == 0 && da == 0) continue;
            v = p.offense == 0 ? double(dh - da) : double(da - dh);
            break;
        }
        ep.add(p.down, p.distance, p.yardline, v);
    }
}

// A scrimmage record's expected points added, from the next snap's situation the record carries (a touchdown: 7 less
// the kickoff's; the other side's ball: minus theirs).
inline double epa_of(const EpTable& ep, const fsim::PlayRecord& p)
{
    const double before = ep.at(p.down, p.distance, p.yardline);
    if (p.touchdown) return (p.turnover ? -1 : 1) * (7 - ep.at(1, 10, 25)) - before; // (a return touchdown: theirs)
    if (p.next_down < 1) return -before; // the game's last snap, or a kick next
    const double next = ep.at(p.next_down, p.next_distance, p.next_yardline);
    return (p.next_offense == p.offense ? next : -next) - before;
}

} // namespace tunetools
