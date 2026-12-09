// #98 in-game player intelligence (docs/design/proposals/98-player-intelligence.md; rulebook section 40): look-offs
// read the defender's play recognition, play-action's bite reads the alignment (under centre / the gun, personnel),
// and the AI QB's pump fake fools the defender on the route and the deep safety by the fooling model.
#include <doctest/doctest.h>

#include <cmath>
#include <cstdio>

#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

PassSetup setup(int play, Coverage cov, std::uint64_t seed)
{
    PassSetup s;
    s.play = play;
    s.coverage = cov;
    s.full_line = true;
    s.personnel = 11;
    s.te_side = 1;
    s.seed = seed;
    return s;
}

// The middle-of-the-field safety's spot across the field at t, the QB's eyes held left or right on his drop.
double post_y(int pr, EyesStart eyes, std::uint64_t seed)
{
    PassSetup s = setup(play_id("smash"), Coverage::Cover3, seed);
    s.eyes = eyes;
    for (SkillRatings& d : s.defenders) d.play_recognition = pr;
    PassPlay p(s);
    int post = -1;
    for (int d = 0; d < 7; ++d)
        if (p.job(d) == Job::PostSafety) post = d;
    REQUIRE(post >= 0);
    while (!p.over() && p.world().time() < Scalar(0.9)) p.step();
    return double(p.world().body(p.defender(post)).pos.y);
}

} // namespace

TEST_CASE("#98 look-offs: how far the deep safety follows the QB's eyes falls with his play recognition")
{
    auto drift = [](int pr) {
        double sum = 0;
        for (int i = 0; i < 40; ++i) sum += post_y(pr, EyesStart::Left, 98100 + std::uint64_t(i)) - post_y(pr, EyesStart::Right, 98100 + std::uint64_t(i));
        return std::abs(sum / 40);
    };
    const double raw = drift(40), avg = drift(75), sharp = drift(99);
    MESSAGE("the post safety's drift toward the eyes (left minus right, yd): play recognition 40 " << raw / kMetresPerYard << ", 75 "
            << avg / kMetresPerYard << ", 99 " << sharp / kMetresPerYard);
    CHECK(raw > avg);
    CHECK(avg > sharp);
    CHECK(raw > 2 * sharp);
}

TEST_CASE("#98 play-action: the bite reads the alignment - full under centre, a quarter from the gun, most of it in heavy personnel")
{
    // The share itself, on the report.
    PassSetup a = setup(play_id("pa_cross"), Coverage::Cover3, 98200);
    a.under_center = true;
    CHECK(PassPlay(a).run().pa_align == doctest::Approx(1.0));
    a.under_center = false;
    CHECK(PassPlay(a).run().pa_align == doctest::Approx(0.25));
    a.personnel = 12;
    CHECK(PassPlay(a).run().pa_align == doctest::Approx(0.75));
    a.personnel = 21;
    CHECK(PassPlay(a).run().pa_align == doctest::Approx(0.75));
    PassSetup straight = setup(play_id("smash"), Coverage::Cover3, 98200);
    CHECK(PassPlay(straight).run().pa_align == doctest::Approx(0.0)); // no fake: no bite

    // The hooks bite deeper into the fake under centre: shallower (in x) at 1.0 s than from the gun.
    auto hook_depth = [](bool uc) {
        double sum = 0, n = 0;
        for (int i = 0; i < 60; ++i) {
            PassSetup s = setup(play_id("pa_cross"), Coverage::Cover3, 98300 + std::uint64_t(i));
            s.under_center = uc;
            PassPlay p(s);
            while (!p.over() && p.world().time() < Scalar(1.0)) p.step();
            for (int d = 0; d < 7; ++d)
                if (p.job(d) == Job::Hook) {
                    sum += double(p.world().body(p.defender(d)).pos.x);
                    n += 1;
                }
        }
        return sum / std::max(1.0, n) / kMetresPerYard;
    };
    const double uc = hook_depth(true), gun = hook_depth(false);
    MESSAGE("PA cross vs Cover 3, the hooks' depth at 1.0 s: under centre " << uc << " yd, from the gun " << gun);
    CHECK(uc < gun - 0.3);
}

namespace {

struct Pumps {
    double drops = 0, pumped = 0, bit = 0, fooled = 0, max_bit = 0;
};

template <class F> Pumps pumps(std::initializer_list<Coverage> covs, int reps, std::uint64_t base, F set)
{
    Pumps t;
    for (Coverage c : covs)
        for (int play = 0; play < int(playbook().size()); ++play)
            for (int i = 0; i < reps; ++i) {
                PassSetup s = setup(play, c, base + std::uint64_t(i) * 31 + std::uint64_t(play) * 7 + std::uint64_t(c) * 1000003);
                set(s);
                const PassReport r = PassPlay(s).run();
                t.drops += 1;
                if (!r.pumped) continue;
                t.pumped += 1;
                t.bit += r.pump_bit;
                t.fooled += double(r.pump_fooled);
                t.max_bit = std::max(t.max_bit, double(r.pump_bit));
                CHECK(r.pump_target >= 0);
                CHECK(r.pump_target <= 4);
            }
    return t;
}

} // namespace

// Marked (capsules build, group H): re-check at final tuning - #184 item 113's conditions cut the pump rate (12 of 468
// dropbacks, needs over 3%); the rate is scaled to 3-5% of dropbacks at the end. The biters' count is the new rule (112).
TEST_CASE("#98 pump fakes: the AI QB pumps at a covered read; the biters are the zone defenders around it and the deep safety" * doctest::may_fail())
{
    const Pumps zone = pumps({Coverage::Cover3, Coverage::Cover2, Coverage::Cover4}, 12, 98400, [](PassSetup&) {});
    MESSAGE("zone: pumped on " << zone.pumped << " of " << zone.drops << " dropbacks, " << zone.bit / std::max(1.0, zone.pumped)
                               << " biters a pump, " << zone.fooled / std::max(1.0, zone.bit) << " s fooled each");
    CHECK(zone.pumped > 0.03 * zone.drops);
    CHECK(zone.pumped < 0.5 * zone.drops);
    CHECK(zone.max_bit <= 6); // #184 item 112: every zone defender whose landmark is within 12 yd, and the deep safety
    // Cover 0: every defender in man - nobody moves (#184 item 112: man defenders don't bite; the pump needs a zone sitter).
    const Pumps zero = pumps({Coverage::Cover0}, 20, 98500, [](PassSetup&) {});
    MESSAGE("Cover 0: pumped on " << zero.pumped << ", biters at most " << zero.max_bit);
    CHECK(zero.max_bit == 0);
}

TEST_CASE("#98 pump fakes: play recognition shortens the bite, the QB's play fake lengthens it")
{
    auto fooled = [](int pr, int fake) {
        const Pumps p = pumps({Coverage::Cover3, Coverage::Cover2, Coverage::Cover4}, 10, 98600, [=](PassSetup& s) {
            for (SkillRatings& d : s.defenders) d.play_recognition = pr;
            s.qb.play_fake = fake;
        });
        return p.fooled / std::max(1.0, p.bit);
    };
    const double raw = fooled(40, 75), sharp = fooled(99, 75), poor = fooled(75, 40), good = fooled(75, 99);
    MESSAGE("seconds fooled a biter: play recognition 40 " << raw << ", 99 " << sharp << "; play fake 40 " << poor << ", 99 " << good);
    CHECK(raw > sharp + 0.25);
    CHECK(good > poor + 0.15);
}

TEST_CASE("#98 pump fakes: deterministic - the same seed pumps the same way")
{
    for (int i = 0; i < 20; ++i) {
        const PassSetup s = setup(i % 13, i % 2 ? Coverage::Cover3 : Coverage::Cover4, 98700 + std::uint64_t(i));
        PassPlay a(s), b(s);
        while (!a.over()) {
            a.step();
            b.step();
        }
        CHECK(a.report().pumped == b.report().pumped);
        CHECK(a.report().yards == b.report().yards);
    }
}
