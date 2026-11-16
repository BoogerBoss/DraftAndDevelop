#include <doctest/doctest.h>

#include "footballsim/drill.h"
#include "footballsim/physics.h"

using namespace fsim;

namespace {

int rusher_wins(int blocker, int rusher, int reps, std::uint64_t seed0 = 1)
{
    int wins = 0;
    for (int i = 0; i < reps; ++i) {
        DrillSetup s;
        s.blocker = LinemanRatings::tackle(blocker);
        s.rusher = LinemanRatings::edge_rusher(rusher);
        s.seed = seed0 + static_cast<std::uint64_t>(i);
        if (rusher_won(PassRushDrill(s).run().outcome)) ++wins;
    }
    return wins;
}

} // namespace

TEST_CASE("ratings map to physical traits in the right direction")
{
    LinemanRatings lo = LinemanRatings::overall(40, 130);
    LinemanRatings hi = LinemanRatings::overall(90, 130);
    const BodyParams a = body_params_from(lo);
    const BodyParams b = body_params_from(hi);
    CHECK(b.max_drive_force > a.max_drive_force);
    CHECK(b.traction > a.traction);
    CHECK(b.pad_level < a.pad_level); // better technique = lower pads
    CHECK(b.base_width > a.base_width);
    CHECK(b.max_speed > a.max_speed);
    CHECK(a.mass == 130);
}

TEST_CASE("a drill rep is deterministic")
{
    DrillSetup s;
    s.seed = 42;
    PassRushDrill a(s), b(s);
    while (!a.over()) {
        a.step();
        b.step();
        REQUIRE(a.hash() == b.hash());
    }
    CHECK(b.over());
    CHECK(a.report().outcome == b.report().outcome);
}

TEST_CASE("every rep ends by the time limit with an outcome")
{
    for (std::uint64_t seed = 1; seed <= 50; ++seed) {
        DrillSetup s;
        s.seed = seed;
        const DrillReport r = PassRushDrill(s).run();
        CHECK(r.outcome != DrillOutcome::InProgress);
        CHECK(r.end_time <= s.time_limit + kTickDt);
    }
}

TEST_CASE("a rusher who doesn't move loses the rep")
{
    DrillSetup s;
    PassRushDrill d(s);
    const Input idle;
    while (!d.over()) d.step(&idle);
    CHECK_FALSE(rusher_won(d.report().outcome));
}

TEST_CASE("ratings decide matchups: elite blockers stone poor rushers, elite rushers beat poor blockers")
{
    const int reps = 200;
    CHECK(rusher_wins(94, 45, reps) < reps * 25 / 100);
    CHECK(rusher_wins(45, 94, reps) > reps * 60 / 100);
    CHECK(rusher_wins(70, 94, reps) > rusher_wins(70, 45, reps));
}

TEST_CASE("disciplined blockers don't hold; undisciplined ones sometimes do")
{
    auto holds = [](int discipline) {
        int n = 0;
        for (std::uint64_t seed = 1; seed <= 300; ++seed) {
            DrillSetup s;
            s.blocker = LinemanRatings::overall(60, 145);
            s.blocker.discipline = discipline;
            s.rusher = LinemanRatings::overall(85, 120);
            s.seed = seed;
            if (PassRushDrill(s).run().outcome == DrillOutcome::Hold) ++n;
        }
        return n;
    };
    CHECK(holds(100) == 0);
    CHECK(holds(0) > 5);
}

TEST_CASE("timing matters: a swim into extended hands beats a swim into a ready blocker")
{
    // Human rusher: push for the QB, and swim either right after the blocker punches (his
    // hands are out, he can't counter) or while he's set.
    auto shed_rate = [](bool wait_for_hands_out) {
        int sheds = 0;
        for (std::uint64_t seed = 1; seed <= 300; ++seed) {
            DrillSetup s;
            s.seed = seed;
            s.blocker = LinemanRatings::tackle(65);
            PassRushDrill d(s);
            bool swum = false;
            while (!d.over()) {
                const Body& r = d.world().body(d.rusher());
                const Vec2 stick = normalized_or(d.qb() - r.pos, {-1, 0});
                std::uint16_t buttons = kButtonSprint;
                if (!swum && d.engaged() && d.move().move == RushMove::None
                    && d.blocker_hands_out() == wait_for_hands_out) {
                    buttons |= kButtonSecondary;
                    swum = true;
                }
                const Input in = Input::from_stick(stick, buttons);
                d.step(&in);
            }
            if (d.report().shed_time >= 0) ++sheds;
        }
        return sheds;
    };
    const int timed = shed_rate(true);
    const int untimed = shed_rate(false);
    MESSAGE("sheds with timing: " << timed << ", without: " << untimed);
    CHECK(timed > untimed);
}
