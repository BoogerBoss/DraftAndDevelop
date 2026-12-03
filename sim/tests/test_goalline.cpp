// The goal line (docs/rulebook.md sections 17-18): the ball breaking the plane, the dive only when
// it gets there, and the QB sneak.
#include <doctest/doctest.h>

#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

struct GL {
    double n = 0, td = 0, lost = 0, conv = 0;
};

GL runs_from(Scalar ytg, bool sneak, int reps)
{
    GL g;
    for (int k = 0; k < reps; ++k)
        for (int cv : {0, 1, 2, 8})
            for (int r = 0; r < (sneak ? 1 : int(run_book().size())); ++r) {
                PassSetup s;
                s.full_line = true;
                s.seed = 1700000 + std::uint64_t(k) * 131 + std::uint64_t(cv) * 17 + std::uint64_t(r);
                s.personnel = 12;
                s.te_side = (k & 1) ? 1 : -1;
                s.coverage = Coverage(cv);
                s.run = sneak ? 4 : r;
                s.sneak = sneak;
                s.yards_to_goal = ytg;
                s.down = 3;
                s.to_go = ytg < 5 ? int(ytg) : 1;
                const PassReport rep = PassPlay(s).run();
                g.n += 1;
                g.td += rep.touchdown ? 1 : 0;
                g.lost += rep.yards < 0 ? 1 : 0;
                g.conv += rep.yards >= 1 || rep.touchdown ? 1 : 0;
            }
    return g;
}

} // namespace

TEST_CASE("runs from the 1 score most of the time and rarely lose yards")
{
    // (Before 2026-11-19 the back dove from 2.5 m out - behind his own line at the 1 - and a fall
    // over the plane was spotted on the goal line: 20% scored, 30-47% lost yards.)
    const GL g = runs_from(1, false, 10);
    MESSAGE("from the 1: scored " << g.td / g.n << ", lost yards " << g.lost / g.n);
    CHECK(g.td / g.n > 0.5);
    CHECK(g.lost / g.n < 0.25);
}

TEST_CASE("the QB sneak: under center, straight ahead")
{
    PassSetup s;
    s.full_line = true;
    s.seed = 3;
    s.run = run_id("dive");
    s.sneak = true;
    PassPlay p(s);
    CHECK(p.world().body(p.qb()).pos.x == doctest::Approx(-yards(1.4)));
    const GL mid = runs_from(50, true, 60), goal = runs_from(1, true, 60);
    MESSAGE("sneak: 3rd and 1 converted " << mid.conv / mid.n << ", from the 1 scored " << goal.td / goal.n);
    CHECK(mid.conv / mid.n > 0.65);
    CHECK(goal.td / goal.n > 0.6);
}
