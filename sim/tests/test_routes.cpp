// Phase A5 (docs/research/football-philosophy/12 3.2-3.4, 4): drops and timing by concept, the
// gun snap, and route conversions.
#include <doctest/doctest.h>

#include <string>

#include "footballsim/passplay.h"

using namespace fsim;

namespace {

int concept_index(const char* name)
{
    for (std::size_t i = 0; i < playbook().size(); ++i)
        if (std::string(playbook()[i].name) == name) return static_cast<int>(i);
    return -1;
}

PassSetup eleven(int play, Coverage cov, std::uint64_t seed)
{
    PassSetup s;
    s.play = play;
    s.coverage = cov;
    s.full_line = true;
    s.seed = seed;
    return s;
}

} // namespace

TEST_CASE("the QB waits for the gun snap, then drops to his concept's depth")
{
    const int verts = concept_index("Four verticals"), smash = concept_index("Smash");
    PassPlay deep(eleven(verts, Coverage::Cover3, 5)), rhythm(eleven(smash, Coverage::Cover3, 5));
    const Vec2 start = deep.world().body(deep.qb()).pos;
    while (deep.world().time() < kGunSnapTime - Scalar(0.02)) deep.step();
    CHECK(length(deep.world().body(deep.qb()).pos - start) < Scalar(0.05)); // still waiting for the ball
    CHECK_FALSE(deep.throwing());
    while (deep.world().time() < Scalar(1.3) && deep.phase() == PlayPhase::Dropback) deep.step();
    while (rhythm.world().time() < Scalar(1.3) && rhythm.phase() == PlayPhase::Dropback) rhythm.step();
    MESSAGE("QB depth at 1.3 s: deep drop " << deep.world().body(deep.qb()).pos.x / kMetresPerYard << " yd, rhythm "
                                           << rhythm.world().body(rhythm.qb()).pos.x / kMetresPerYard << " yd");
    CHECK(deep.world().body(deep.qb()).pos.x < rhythm.world().body(rhythm.qb()).pos.x);
}

// A human QB who never throws: the routes run out in full.
TEST_CASE("crossers sit in zone windows and run through man")
{
    const int mesh = concept_index("Mesh");
    // Their speed at 2.8 s: a sitter has stopped in his window, a crosser beating man is still
    // running.
    auto speed = [&](Coverage cov) {
        double sum = 0;
        int n = 0;
        for (int i = 0; i < 40; ++i) {
            PassSetup s = eleven(mesh, cov, 400 + std::uint64_t(i));
            s.receivers[1].route_running = 99; // he reads it right
            s.receivers[2].route_running = 99;
            PassPlay p(s);
            const Input hold{};
            while (p.world().time() < Scalar(2.8) && p.phase() == PlayPhase::Dropback) p.step(&hold);
            if (p.phase() != PlayPhase::Dropback) continue;
            for (int k : {1, 2}) sum += double(length(p.world().body(p.receiver(k)).vel));
            n += 2;
        }
        return n ? sum / n : 0;
    };
    const double zone = speed(Coverage::Tampa2), man = speed(Coverage::Cover1);
    MESSAGE("crossers' speed at 2.8 s: tampa 2 " << zone << " m/s, cover 1 " << man << " m/s");
    CHECK(man > zone + 1.5);
}

TEST_CASE("the corner runs as drawn against any shell (#129: no coded flatten or push)")
{
    const int smash = concept_index("Smash");
    auto depth = [&](Coverage cov) {
        double sum = 0;
        int n = 0;
        for (int i = 0; i < 30; ++i) {
            PassSetup s = eleven(smash, cov, 600 + std::uint64_t(i));
            s.disguise = 0;
            PassPlay p(s);
            const Input hold{};
            while (p.world().time() < Scalar(2.8) && p.phase() == PlayPhase::Dropback) p.step(&hold);
            if (p.phase() != PlayPhase::Dropback) continue;
            sum += double(p.world().body(p.receiver(1)).pos.x / kMetresPerYard);
            ++n;
        }
        return n ? sum / n : 0;
    };
    const double open = depth(Coverage::Cover2), closed = depth(Coverage::Cover3);
    MESSAGE("corner depth at 2.8 s: cover 2 " << open << " yd, cover 3 " << closed << " yd");
    // Routes Bible, Corner (Rob 2026-12-04): 45 deg toward the pylon whatever the shell (was flattened vs two-high, pushed
    // vs one-high: 2+ yd apart).
    CHECK(std::abs(closed - open) < 1.5);
}

TEST_CASE("on 3rd and long the curls run as drawn (Rob 2026-12-05: no automatic stretch to the sticks)")
{
    const int cf = concept_index("Curl-flat");
    auto curl_depth = [&](int down, int to_go) {
        PassSetup s = eleven(cf, Coverage::Cover3, 31);
        s.down = down;
        s.to_go = to_go;
        PassPlay p(s);
        Scalar deepest = 0;
        while (p.world().time() < Scalar(2.2) && p.phase() == PlayPhase::Dropback) {
            p.step();
            deepest = max(deepest, p.world().body(p.receiver(0)).pos.x);
        }
        return deepest / kMetresPerYard;
    };
    const Scalar first = curl_depth(1, 10), third = curl_depth(3, 14);
    MESSAGE("curl stem: 1st and 10 " << first << " yd, 3rd and 14 " << third << " yd");
    CHECK(std::abs(third - first) < 1);
}

TEST_CASE("route conversions are deterministic and off for the classic QB")
{
    PassSetup s = eleven(concept_index("Mesh"), Coverage::Tampa2, 12);
    PassPlay a(s), b(s);
    a.run();
    b.run();
    CHECK(a.hash() == b.hash());
    s.classic_qb = true;
    PassPlay c(s);
    const Vec2 start = c.world().body(c.qb()).pos;
    c.step();
    c.step();
    CHECK(length(c.world().body(c.qb()).pos - start) > 0); // no snap wait for the classic QB
}
