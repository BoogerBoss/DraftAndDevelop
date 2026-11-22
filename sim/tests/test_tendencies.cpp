// Tendencies (#74; docs/handoffs/sim-tendencies.md): the 1..20 scale and the QB's four. A tendency
// changes what he chooses, never how well.
#include <doctest/doctest.h>

#include <string>

#include "footballsim/passplay.h"

using namespace fsim;

TEST_CASE("tendencies: 1..20 comes in as 0..100, 10 is neither end")
{
    CHECK(tendency_100(1) == 0);
    CHECK(tendency_100(10) == 50);
    CHECK(tendency_100(20) == 100);
    CHECK(tendency_100(15) == 75);
    CHECK(tendency_100(0) == 0);
    CHECK(tendency_100(25) == 100);
    for (int t = 1; t < 20; ++t) CHECK(tendency_100(t) < tendency_100(t + 1));
    CHECK(tendency_lean(50) == doctest::Approx(1.0));
    CHECK(tendency_lean(0) == doctest::Approx(0.2));
    CHECK(tendency_lean(100) == doctest::Approx(1.8));
}

namespace {

struct Line {
    double drops = 0, sacks = 0, scrambles = 0, aways = 0, att = 0, depth = 0, ttt = 0, thrown = 0;
};

// 11-on-11 reps of every concept against the coverage mix, the QB's tendency set on 1..20.
Line reps(void (*set)(QbRatings&, int), int t20)
{
    Line l;
    for (int play = 0; play < 13; ++play)
        for (int i = 0; i < 50; ++i) {
            PassSetup s;
            s.play = play;
            s.coverage = static_cast<Coverage>(i % 6);
            s.full_line = true;
            s.personnel = 11;
            s.te_side = 1;
            s.seed = 97000 + std::uint64_t(i) * 19 + std::uint64_t(play);
            set(s.qb, tendency_100(t20));
            const PassReport r = PassPlay(s).run();
            l.drops += 1;
            l.sacks += r.outcome == PassOutcome::Sack;
            l.scrambles += r.scramble;
            l.aways += r.thrown_away;
            if (r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Incomplete || r.outcome == PassOutcome::Interception) {
                l.att += 1;
                if (!r.thrown_away) {
                    l.depth += r.throw_depth;
                    l.thrown += 1;
                }
            }
            if (r.time_to_throw > 0 && !r.scramble) l.ttt += r.time_to_throw;
        }
    return l;
}

} // namespace

TEST_CASE("tendencies: the QB's choices follow them")
{
    const Line deep_lo = reps([](QbRatings& q, int v) { q.throws_deep = v; }, 1);
    const Line deep_hi = reps([](QbRatings& q, int v) { q.throws_deep = v; }, 20);
    MESSAGE("throws deep 1 / 20: depth of target " << deep_lo.depth / deep_lo.thrown << " / " << deep_hi.depth / deep_hi.thrown << " yd, sacks "
                                                   << deep_lo.sacks / deep_lo.drops << " / " << deep_hi.sacks / deep_hi.drops);
    CHECK(deep_hi.depth / deep_hi.thrown > deep_lo.depth / deep_lo.thrown + 0.5);

    const Line scr_lo = reps([](QbRatings& q, int v) { q.scramble = v; }, 1);
    const Line scr_hi = reps([](QbRatings& q, int v) { q.scramble = v; }, 20);
    MESSAGE("scramble 1 / 20: scrambles " << scr_lo.scrambles / scr_lo.drops << " / " << scr_hi.scrambles / scr_hi.drops);
    CHECK(scr_hi.scrambles > 3 * scr_lo.scrambles);

    const Line away_lo = reps([](QbRatings& q, int v) { q.throw_away = v; }, 1);
    const Line away_hi = reps([](QbRatings& q, int v) { q.throw_away = v; }, 20);
    MESSAGE("throw away 1 / 20: throwaways " << away_lo.aways / away_lo.drops << " / " << away_hi.aways / away_hi.drops << ", sacks "
                                             << away_lo.sacks / away_lo.drops << " / " << away_hi.sacks / away_hi.drops);
    CHECK(away_hi.aways > 2 * away_lo.aways);
    CHECK(away_hi.sacks <= away_lo.sacks);
}
