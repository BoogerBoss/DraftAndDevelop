// Phase A6 (docs/research/football-philosophy/13 5, 7, 8): the hot count and sight routes, the Tex
// stunt's pass-off, the Mike creeper.
#include <doctest/doctest.h>

#include "footballsim/passplay.h"

using namespace fsim;

namespace {

PassSetup eleven(int play, Coverage cov, std::uint64_t seed)
{
    PassSetup s;
    s.play = play;
    s.coverage = cov;
    s.full_line = true;
    s.seed = seed;
    s.disguise = 0;
    return s;
}

constexpr int kSmash = 2;

} // namespace

TEST_CASE("the count leaves Cover 0's extra rusher unaccounted: the QB expects the hot, the slot runs his sight route")
{
    int expected = 0, sight = 0, c3_expected = 0, c3_sight = 0;
    for (int i = 0; i < 100; ++i) {
        PassSetup s = eleven(kSmash, Coverage::Cover0, 700 + std::uint64_t(i));
        s.qb.decisions = 99;
        s.protection = Protection::Jet;
        PassPlay p(s);
        if (p.report().hot_expected) ++expected;
        p.run();
        if (p.report().sight_converted) ++sight;
        PassSetup t = eleven(kSmash, Coverage::Cover3, 700 + std::uint64_t(i));
        PassPlay q(t);
        if (q.report().hot_expected) ++c3_expected;
        q.run();
        if (q.report().sight_converted) ++c3_sight;
    }
    MESSAGE("cover 0: hot expected " << expected << "/100, sight routes " << sight << "/100; cover 3: " << c3_expected << ", " << c3_sight);
    CHECK(expected > 80);
    CHECK(sight > 40);
    CHECK(c3_expected == 0);
    CHECK(c3_sight == 0);
}

TEST_CASE("Tex: the pass-off rolls on every stunt, cleaner for the slide side's zone blockers than for man blockers")
{
    int zone_clean = 0, zone_n = 0, man_clean = 0, man_n = 0, none = 0;
    for (int i = 0; i < 400; ++i) {
        PassSetup s = eleven(kSmash, Coverage::Cover3, 2000 + std::uint64_t(i));
        s.stunt = true;
        s.protection = i % 2 ? Protection::HalfSlideL : Protection::HalfSlideR;
        PassPlay p(s);
        p.run();
        const PassReport& r = p.report();
        CHECK(r.stunt);
        if (r.passoff == 0) {
            ++none; // the ball was out before the loop
            continue;
        }
        if (p.stunt_side() == p.slide_side()) {
            ++zone_n;
            if (r.passoff == 1) ++zone_clean;
        } else {
            ++man_n;
            if (r.passoff == 1) ++man_clean;
        }
    }
    const double zone = double(zone_clean) / zone_n, man = double(man_clean) / man_n;
    MESSAGE("clean pass-offs: slide side " << zone << " (" << zone_n << "), man side " << man << " (" << man_n << "), no roll " << none);
    CHECK(zone > man + 0.15);
    // No stunt, no pass-off.
    PassPlay plain(eleven(kSmash, Coverage::Cover3, 5));
    plain.run();
    CHECK(plain.report().passoff == 0);
    CHECK(plain.stunt_side() == 0);
}

TEST_CASE("the Mike creeper: four rush, the end on the Mike's side drops into the hook window")
{
    int dropped = 0, played = 0;
    for (int i = 0; i < 40; ++i) {
        PassSetup s = eleven(kSmash, Coverage::Cover3, 3000 + std::uint64_t(i));
        s.creeper = true;
        PassPlay p(s);
        CHECK(p.report().creeper);
        CHECK(p.report().rushers == 4);
        CHECK(p.blitzing(4)); // the Mike
        const Input hold{};
        while (p.world().time() < Scalar(1.5) && p.phase() == PlayPhase::Dropback) p.step(&hold);
        if (p.world().time() < Scalar(1.5)) continue; // the ball came out first (the timed Mike draws a quick throw)
        ++played;
        for (int k : {0, 3})
            if (p.world().body(p.rusher(k)).pos.x > yards(4)) ++dropped;
    }
    CHECK(played > 30);
    CHECK(dropped == played); // exactly one end drops, every time
}

TEST_CASE("pressure packages are deterministic")
{
    for (bool stunt : {false, true}) {
        PassSetup s = eleven(kSmash, Coverage::Cover3, 91);
        s.stunt = stunt;
        s.creeper = !stunt;
        PassPlay a(s), b(s);
        a.run();
        b.run();
        CHECK(a.hash() == b.hash());
    }
}
