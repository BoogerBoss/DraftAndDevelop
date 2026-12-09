// #112 coverage actions (docs/design/proposals/112-coverage-actions.md; rulebook sections 4 and 41): zone coverage reads
// his landmarks (how far past his area he reaches), hand-offs (how hard he holds his receiver) and the catch point (a
// zone defender who drove on the ball contests it by his zone coverage), and break and drive's finish (the hit at the
// catch, by hit power and the hit-or-wrap tendency), and hand-offs between zone defenders (late on a lapse, busted on
// scheme discipline).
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

struct Tally {
    double plays = 0, att = 0, comp = 0, yards = 0, tries = 0, loose = 0, hand = 0, late = 0, bust = 0;
    double rate() const { return att > 0 ? comp / att : 0; }
};

template <class F> Tally zone_passes(std::initializer_list<Coverage> covs, int reps, std::uint64_t base, F set)
{
    Tally t;
    for (Coverage c : covs)
        for (int play = 0; play < int(playbook().size()); ++play)
            for (int i = 0; i < reps; ++i) {
                PassSetup s = setup(play, c, base + std::uint64_t(i) * 13 + std::uint64_t(play) * 101 + std::uint64_t(c) * 100003);
                s.te_side = (i & 1) ? 1 : -1;
                set(s);
                const PassReport r = PassPlay(s).run();
                t.plays += 1;
                t.tries += r.zone_hits;
                t.loose += r.hit_loose_by >= 0;
                t.hand += r.handoffs;
                t.late += r.handoff_late;
                t.bust += r.handoff_bust;
                if (r.outcome != PassOutcome::Complete && r.outcome != PassOutcome::Incomplete && r.outcome != PassOutcome::Interception) continue;
                t.att += 1;
                t.comp += r.outcome == PassOutcome::Complete;
                t.yards += r.outcome == PassOutcome::Complete ? double(r.yards) / kMetresPerYard : 0;
            }
    return t;
}

} // namespace

// #184 item 37: unsent, zone coverage is 75 (no anticipation stand-in).
TEST_CASE("#112 zone coverage unsupplied plays as 75: supplied at that value nothing changes")
{
    for (Coverage c : {Coverage::Cover2, Coverage::Cover3, Coverage::Tampa2, Coverage::Cover4})
        for (int i = 0; i < 10; ++i) {
            PassSetup a = setup(i % 13, c, 112100 + std::uint64_t(i));
            for (SkillRatings& d : a.defenders) d.anticipation = 60 + (i * 7) % 35;
            PassSetup b = a;
            for (SkillRatings& d : b.defenders) d.zone_coverage = 75;
            const PassReport ra = PassPlay(a).run(), rb = PassPlay(b).run();
            CHECK(ra.outcome == rb.outcome);
            CHECK(ra.yards == rb.yards);
        }
}

TEST_CASE("#112 zone coverage moves the zone game: a good zone defence allows fewer completions and yards" * doctest::test_suite("slow"))
{
    auto zone = [](int z) {
        return zone_passes({Coverage::Cover2, Coverage::Cover3, Coverage::Tampa2, Coverage::Cover3Match, Coverage::Cover4}, 24, 112200,
                           [=](PassSetup& s) {
                               for (SkillRatings& d : s.defenders) d.zone_coverage = z;
                           });
    };
    const Tally poor = zone(50), good = zone(99);
    MESSAGE("every defender's zone coverage 50: " << poor.rate() << " complete, " << poor.yards / poor.att << " yd an attempt; 99: " << good.rate()
                                                   << ", " << good.yards / good.att);
    CHECK(good.rate() < poor.rate() - 0.02);
    CHECK(good.yards / good.att < poor.yards / poor.att);
}

TEST_CASE("#112 the hit at the catch: zone defenders only, chosen by hit or wrap, knocked loose by hit power" * doctest::test_suite("slow"))
{
    // Cover 0: every defender in man - nobody plays the zone hit.
    const Tally man = zone_passes({Coverage::Cover0}, 20, 112300, [](PassSetup&) {});
    CHECK(man.tries == 0);
    auto hits = [](int hw, int hp) {
        return zone_passes({Coverage::Cover2, Coverage::Cover3, Coverage::Tampa2}, 30, 112400, [=](PassSetup& s) {
            for (SkillRatings& d : s.defenders) {
                d.hit_or_wrap = hw;
                d.hit_power = hp;
            }
        });
    };
    const Tally wrap = hits(0, 75), hitter = hits(100, 75), soft = hits(100, 40), heavy = hits(100, 99);
    MESSAGE("hits tried a play: hit or wrap 0 " << wrap.tries / wrap.plays << ", 100 " << hitter.tries / hitter.plays << "; knocked loose a try: hit power 40 "
                                                << soft.loose / soft.tries << ", 99 " << heavy.loose / heavy.tries);
    CHECK(hitter.tries > 2 * wrap.tries);
    CHECK(heavy.loose / heavy.tries > soft.loose / soft.tries + 0.03);
}

TEST_CASE("#112 hand-offs: zone defenders pass crossers on; a lapse picks him up late, a bust leaves both on him" * doctest::test_suite("slow"))
{
    auto run = [](int conc, int zone, int scheme) {
        return zone_passes({Coverage::Cover2, Coverage::Cover3, Coverage::Tampa2, Coverage::Cover3Match}, 24, 112500, [=](PassSetup& s) {
            for (SkillRatings& d : s.defenders) {
                d.concentration = conc;
                d.zone_coverage = zone;
                d.scheme = scheme;
            }
        });
    };
    const Tally sharp = run(20, 90, 90), lapsing = run(1, 55, 90), busting = run(20, 90, 40);
    MESSAGE("hand-offs a play " << sharp.hand / sharp.plays << "; late a hand-off: sharp " << sharp.late / sharp.hand << ", lapsing "
                                << lapsing.late / lapsing.hand << "; busted: sharp " << sharp.bust / sharp.hand << ", scheme 40 "
                                << busting.bust / busting.hand << "; complete " << sharp.rate() << " / " << lapsing.rate() << " / "
                                << busting.rate());
    CHECK(sharp.hand / sharp.plays > 0.3);
    CHECK(sharp.bust == 0); // scheme 90: never busts
    CHECK(lapsing.late / lapsing.hand > 4 * sharp.late / sharp.hand);
    CHECK(busting.bust / busting.hand > 0.04);
    CHECK(busting.rate() > sharp.rate());
    CHECK(lapsing.rate() > sharp.rate());
}
