#include <doctest/doctest.h>

#include "footballsim/world.h"
#include "sim_test_util.h"

using namespace fsim;
using namespace fsim::test;

namespace {

Scalar gap(const World& w, BodyId a, BodyId b)
{
    const Body& x = w.body(a);
    const Body& y = w.body(b);
    return length(y.pos - x.pos) - x.params.radius - y.params.radius;
}

} // namespace

TEST_CASE("bodies collide instead of passing through each other")
{
    World w(1);
    const BodyId a = w.add_body(Side::Offense, {}, {0, 0});
    const BodyId b = w.add_body(Side::Defense, {}, {3, 0}, {-1, 0});
    Scalar worst = 1;
    for (int i = 0; i < seconds(2); ++i) {
        w.step(std::vector<BodyInput>{{a, stick(0.4, 0)}, {b, stick(-0.4, 0)}});
        worst = min(worst, gap(w, a, b));
    }
    CHECK(worst > -0.03);                        // never more than ~3 cm of overlap
    CHECK(w.body(a).pos.x < w.body(b).pos.x);    // still on their own sides
}

TEST_CASE("equal pushers stalemate; the stronger one moves the weaker")
{
    auto shove = [](Scalar strong_force) {
        World w(1);
        BodyParams strong, weak;
        strong.max_drive_force = strong_force;
        weak.max_drive_force = 600;
        strong.traction = weak.traction = 2; // let strength decide, not footing
        const BodyId a = w.add_body(Side::Offense, strong, {0, 0});
        const BodyId b = w.add_body(Side::Defense, weak, {0.7, 0}, {-1, 0});
        run(w, std::vector<BodyInput>{{a, stick(1, 0)}, {b, stick(-1, 0)}}, seconds(1));
        return w.body(b).pos.x - 0.7; // how far the weaker one was driven back
    };
    CHECK(fsim::abs(shove(600)) < 0.05);
    CHECK(shove(900) > 0.5);
}

TEST_CASE("a driving body pushes a stationary one along")
{
    World w(1);
    BodyParams limp;
    limp.max_drive_force = 0;
    const BodyId a = w.add_body(Side::Offense, {}, {0, 0});
    const BodyId b = w.add_body(Side::Defense, limp, {1, 0});
    run(w, a, stick(1, 0), seconds(1));
    CHECK(w.body(b).pos.x > 1.5);
    CHECK(gap(w, a, b) > -0.03);
}

TEST_CASE("a fallen body is an obstacle: it doesn't move and can't be run through")
{
    World w(1);
    const BodyId runner = w.add_body(Side::Offense, {}, {0, 0});
    const BodyId down = w.add_body(Side::Defense, {}, {4, 0});
    w.knock_down(down);
    CHECK(w.body(down).is_down());

    // The fallen body ignores its own stick, too.
    run(w, std::vector<BodyInput>{{runner, stick(1, 0)}, {down, stick(1, 0)}}, seconds(1));
    CHECK(w.body(down).pos == Vec2{4, 0});
    CHECK(gap(w, runner, down) > -0.03);
    CHECK(w.body(runner).pos.x < 4);
}

TEST_CASE("a runner glancing off a fallen body slides around it")
{
    World w(1);
    const BodyId runner = w.add_body(Side::Offense, {}, {0, 0.5});
    const BodyId down = w.add_body(Side::Defense, {}, {3, 0});
    w.knock_down(down);
    run(w, runner, stick(1, 0), seconds(2));
    CHECK(w.body(runner).pos.x > 6); // got past it
}

TEST_CASE("a full-speed head-on collision knocks both players down; a bump doesn't")
{
    auto collide = [](Scalar speed_stick, std::uint16_t buttons) {
        World w(1);
        const BodyId a = w.add_body(Side::Offense, {}, {0, 0});
        const BodyId b = w.add_body(Side::Defense, {}, {30, 0}, {-1, 0});
        return run_collect(w, {{a, stick(speed_stick, 0, buttons)}, {b, stick(-speed_stick, 0, buttons)}},
                           seconds(4));
    };
    const auto big_hit = collide(1, kButtonSprint);
    CHECK(has_event(big_hit, EventType::Fell, 0));
    CHECK(has_event(big_hit, EventType::Fell, 1));

    const auto bump = collide(0.3, kButtonNone);
    CHECK_FALSE(has_event(bump, EventType::Fell, 0));
    CHECK_FALSE(has_event(bump, EventType::Stumbled, 0));
}
