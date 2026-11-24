// #89 ratings wiring (docs/handoffs/sim-ratings-wiring-plan.md; rulebook section 33): each rating split out of an
// old blend plays as that blend until supplied, and moves what it should once it is.
#include <doctest/doctest.h>

#include <cstdio>

#include "footballsim/passplay.h"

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

struct Tally {
    double att = 0, comp = 0, yards = 0;
    double rate() const { return att > 0 ? comp / att : 0; }
    double ypa() const { return att > 0 ? yards / att : 0; }
};

// Every pass play against the given coverages, `reps` seeds each, with `set` applied to the setup.
template <class F> Tally passes(std::initializer_list<Coverage> covs, int reps, std::uint64_t base, F set)
{
    Tally t;
    for (Coverage c : covs)
        for (int play = 0; play < 13; ++play)
            for (int i = 0; i < reps; ++i) {
                PassSetup s = setup(play, c, base + std::uint64_t(i) * 17 + std::uint64_t(play) * 3 + std::uint64_t(c) * 1000003);
                set(s);
                const PassReport r = PassPlay(s).run();
                if (r.outcome != PassOutcome::Complete && r.outcome != PassOutcome::Incomplete && r.outcome != PassOutcome::Interception) continue;
                t.att += 1;
                t.comp += r.outcome == PassOutcome::Complete;
                t.yards += r.outcome == PassOutcome::Complete ? r.yards : 0;
            }
    return t;
}

} // namespace

TEST_CASE("#89 A: unsupplied coverage ratings play as the old ones, and supplied at those values change nothing")
{
    SkillRatings r;
    r.anticipation = 61;
    r.man_coverage = 83;
    r.route_running = 70;
    CHECK(r.zone_r() == 61);
    CHECK(r.footwork_r() == 83);
    CHECK(r.flip_r() == 83);
    CHECK(r.covrec_r() == 70);
    for (Coverage c : {Coverage::Cover1, Coverage::Cover3, Coverage::Cover4})
        for (int play : {0, 2, 3, 5, 7, 12})
            for (int i = 0; i < 6; ++i) {
                PassSetup a = setup(play, c, 96000 + std::uint64_t(i) * 11 + std::uint64_t(play));
                PassSetup b = a;
                for (SkillRatings& d : b.defenders) {
                    d.zone_coverage = d.anticipation;
                    d.coverage_footwork = d.flip_hips = d.man_coverage;
                }
                for (SkillRatings& k : b.receivers) k.coverage_recognition = k.route_running;
                const PassReport ra = PassPlay(a).run(), rb = PassPlay(b).run();
                CHECK(ra.outcome == rb.outcome);
                CHECK(ra.yards == rb.yards);
                CHECK(ra.time_to_throw == rb.time_to_throw);
            }
}

// One play (or all 13 with play < 0) against the given coverages.
template <class F> Tally play_passes(int only, std::initializer_list<Coverage> covs, int reps, std::uint64_t base, F set)
{
    Tally t;
    for (Coverage c : covs)
        for (int play = 0; play < 13; ++play) {
            if (only >= 0 && play != only) continue;
            for (int i = 0; i < reps; ++i) {
                PassSetup s = setup(play, c, base + std::uint64_t(i) * 17 + std::uint64_t(play) * 3 + std::uint64_t(c) * 1000003);
                set(s);
                const PassReport r = PassPlay(s).run();
                if (r.outcome != PassOutcome::Complete && r.outcome != PassOutcome::Incomplete && r.outcome != PassOutcome::Interception) continue;
                t.att += 1;
                t.comp += r.outcome == PassOutcome::Complete;
                t.yards += r.outcome == PassOutcome::Complete ? r.yards : 0;
            }
        }
    return t;
}

TEST_CASE("#89 A: zone coverage tightens zone calls")
{
    // Measured at 150 reps: 8.69 yd an attempt at 40, 8.28 at 99.
    auto at = [](int v) {
        return play_passes(-1, {Coverage::Cover3, Coverage::Cover2, Coverage::Cover4}, 150, 97000, [v](PassSetup& s) {
            for (SkillRatings& d : s.defenders) d.zone_coverage = v;
        });
    };
    const Tally lo = at(40), hi = at(99);
    MESSAGE("zone calls, zone coverage 40: completion " << lo.rate() << ", " << lo.ypa() << " yd an attempt; 99: " << hi.rate() << ", " << hi.ypa());
    CHECK(hi.ypa() < lo.ypa() - 0.2);
}

TEST_CASE("#89 A: coverage footwork tightens man; flip hips shows on the verticals")
{
    auto at = [](int only, int reps, void (*set)(SkillRatings&, int), int v) {
        return play_passes(only, {Coverage::Cover1, Coverage::Man2}, reps, 98000, [=](PassSetup& s) {
            for (SkillRatings& d : s.defenders) set(d, v);
        });
    };
    const auto fw = [](SkillRatings& d, int v) { d.coverage_footwork = v; };
    const auto flip = [](SkillRatings& d, int v) { d.flip_hips = v; };
    // Measured: footwork 7.75 / 7.47 yd an attempt over every play (200 reps).
    const Tally f_lo = at(-1, 200, fw, 40), f_hi = at(-1, 200, fw, 99);
    const Tally h_lo = at(0, 600, flip, 40), h_hi = at(0, 600, flip, 99);
    MESSAGE("man, coverage footwork 40 / 99: " << f_lo.ypa() << " / " << f_hi.ypa() << " yd an attempt; four verticals, flip hips 40 / 99: " << h_lo.ypa()
                                                << " / " << h_hi.ypa());
    CHECK(f_hi.ypa() < f_lo.ypa() - 0.12);
    CHECK(h_hi.ypa() < h_lo.ypa() - 0.3);
}

TEST_CASE("#89 A: the catchers' coverage recognition: the man-or-zone read and settling in the window")
{
    // Small in yards (7.85 / 7.92 an attempt at 40 / 99, inside the noise): checked at its source instead - the
    // share of receivers who read the call wrong.
    int wrong[2] = {0, 0}, reads[2] = {0, 0};
    for (int k = 0; k < 2; ++k)
        for (Coverage c : {Coverage::Cover1, Coverage::Cover3})
            for (int i = 0; i < 200; ++i) {
                PassSetup s = setup(3, c, 99500 + std::uint64_t(i) * 7);
                for (SkillRatings& r : s.receivers) r.coverage_recognition = k == 0 ? 40 : 99;
                PassPlay p(s);
                p.run();
                for (int r = 0; r < 4; ++r) {
                    const int got = p.receiver_read(r);
                    if (got < 0) continue;
                    reads[k] += 1;
                    wrong[k] += (got == 1) != (c == Coverage::Cover1);
                }
            }
    const double w0 = double(wrong[0]) / reads[0], w1 = double(wrong[1]) / reads[1];
    MESSAGE("receivers who read the call wrong: coverage recognition 40 " << w0 << ", 99 " << w1);
    CHECK(w0 > w1 + 0.1);
}

TEST_CASE("#89 B: unsupplied, throw under pressure plays as pocket presence and release speed as 75; supplied so, nothing changes")
{
    QbRatings q;
    q.pocket = 66;
    CHECK(q.under_pressure_r() == 66);
    CHECK(q.release_r() == 75);
    for (Coverage c : {Coverage::Cover0, Coverage::Cover3})
        for (int play : {0, 2, 3, 5, 7, 12})
            for (int i = 0; i < 6; ++i) {
                PassSetup a = setup(play, c, 96500 + std::uint64_t(i) * 11 + std::uint64_t(play));
                PassSetup b = a;
                b.qb.under_pressure = b.qb.pocket;
                b.qb.release_speed = 75;
                const PassReport ra = PassPlay(a).run(), rb = PassPlay(b).run();
                CHECK(ra.outcome == rb.outcome);
                CHECK(ra.yards == rb.yards);
                CHECK(ra.time_to_throw == rb.time_to_throw);
            }
}

TEST_CASE("#89 B: release speed: the ball comes out sooner")
{
    // Same seeds: until the decision nothing differs, so the release is 15 - 16 x (r - 0.75) ticks after it.
    double t[2] = {0, 0}, n = 0;
    for (int play = 0; play < 13; ++play)
        for (int i = 0; i < 20; ++i) {
            PassSetup s = setup(play, Coverage::Cover3, 97500 + std::uint64_t(i) * 13 + std::uint64_t(play));
            s.qb.release_speed = 40;
            const PassReport slow = PassPlay(s).run();
            s.qb.release_speed = 99;
            const PassReport quick = PassPlay(s).run();
            if (slow.time_to_throw <= 0 || quick.time_to_throw <= 0) continue;
            t[0] += slow.time_to_throw;
            t[1] += quick.time_to_throw;
            n += 1;
        }
    MESSAGE("time to throw: release speed 40 " << t[0] / n << " s, 99 " << t[1] / n << " s");
    CHECK(t[0] / n - t[1] / n > 0.08);
}

TEST_CASE("#89 B: throw under pressure: the pressured throws land")
{
    double c[2] = {0, 0}, a[2] = {0, 0};
    for (int k = 0; k < 2; ++k)
        for (Coverage cov : {Coverage::Cover0, Coverage::FireZone, Coverage::Cover1})
            for (int play = 0; play < 13; ++play)
                for (int i = 0; i < 160; ++i) {
                    PassSetup s = setup(play, cov, 98500 + std::uint64_t(i) * 17 + std::uint64_t(play) * 5 + std::uint64_t(cov) * 101);
                    s.qb.under_pressure = k == 0 ? 30 : 99;
                    const PassReport r = PassPlay(s).run();
                    if (!r.pressured || (r.outcome != PassOutcome::Complete && r.outcome != PassOutcome::Incomplete && r.outcome != PassOutcome::Interception)) continue;
                    a[k] += 1;
                    c[k] += r.outcome == PassOutcome::Complete;
                }
    MESSAGE("pressured throws completed: throw under pressure 30 " << c[0] / a[0] << " of " << a[0] << ", 99 " << c[1] / a[1] << " of " << a[1]);
    CHECK(c[1] / a[1] > c[0] / a[0] + 0.012); // a small effect: placement seldom decides a pressured catch (#89 B finding)
}

TEST_CASE("#89 B: pocket presence: a poor one bails into the rush, a good one feels it and finds the lane")
{
    double sacks[2] = {0, 0}, drops[2] = {0, 0};
    for (int k = 0; k < 2; ++k)
        for (Coverage cov : {Coverage::Cover3, Coverage::Cover1, Coverage::FireZone})
            for (int play = 0; play < 13; ++play)
                for (int i = 0; i < 60; ++i) {
                    PassSetup s = setup(play, cov, 99700 + std::uint64_t(i) * 19 + std::uint64_t(play) * 7 + std::uint64_t(cov) * 211);
                    s.qb.pocket = k == 0 ? 30 : 99;
                    s.qb.under_pressure = 75; // his accuracy under pressure held apart
                    const PassReport r = PassPlay(s).run();
                    drops[k] += 1;
                    sacks[k] += r.outcome == PassOutcome::Sack;
                }
    MESSAGE("sacks a dropback: pocket presence 30 " << sacks[0] / drops[0] << ", 99 " << sacks[1] / drops[1]);
    CHECK(sacks[0] / drops[0] > sacks[1] / drops[1] + 0.015);
}
