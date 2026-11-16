#include <doctest/doctest.h>

#include <vector>

#include "footballsim/world.h"

using namespace fsim;

namespace {

void run(World& w, BodyId id, Input in, int ticks)
{
    const std::vector<BodyInput> frame{{id, in}};
    for (int i = 0; i < ticks; ++i) w.step(frame);
}

} // namespace

TEST_CASE("bodies get sequential ids and keep their setup")
{
    World w(1);
    const BodyId a = w.add_body(Side::Offense, {}, Vec2{1, 2});
    const BodyId b = w.add_body(Side::Defense, {}, Vec2{3, 4}, Vec2{-2, 0});
    CHECK(a == 0);
    CHECK(b == 1);
    CHECK(w.body(b).side == Side::Defense);
    CHECK(w.body(b).pos == Vec2{3, 4});
    CHECK(w.body(b).facing == Vec2{-1, 0}); // normalised
}

TEST_CASE("time advances in fixed ticks")
{
    World w(1);
    CHECK(w.tick() == 0);
    for (int i = 0; i < 60; ++i) w.step({});
    CHECK(w.tick() == 60);
    CHECK(w.time() == doctest::Approx(1.0));
}

TEST_CASE("acceleration is limited per tick")
{
    World w(1);
    BodyParams p;
    p.max_accel = 6;
    const BodyId id = w.add_body(Side::Offense, p, {});
    run(w, id, Input::from_stick({1, 0}), 1);
    CHECK(w.body(id).vel.x == doctest::Approx(6.0 / 60.0));
}

TEST_CASE("a body reaches top speed and no faster")
{
    World w(1);
    BodyParams p;
    p.max_speed = 7.5;
    p.sprint_speed = 9.0;
    p.max_accel = 6;
    const BodyId id = w.add_body(Side::Offense, p, {});

    run(w, id, Input::from_stick({1, 0}), 3 * 60);
    CHECK(length(w.body(id).vel) == doctest::Approx(7.5));

    run(w, id, Input::from_stick({1, 0}, kButtonSprint), 3 * 60);
    CHECK(length(w.body(id).vel) == doctest::Approx(9.0));
}

TEST_CASE("letting go of the stick brings a body to a stop")
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, {}, {});
    run(w, id, Input::from_stick({0, 1}), 60);
    CHECK(w.body(id).vel.y > 0);
    run(w, id, Input{}, 3 * 60);
    CHECK(length(w.body(id).vel) == doctest::Approx(0.0));
}

TEST_CASE("bodies face the way they move")
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, {}, {}, Vec2{1, 0});
    run(w, id, Input::from_stick({0, -1}), 30);
    CHECK(w.body(id).facing.x == doctest::Approx(0.0));
    CHECK(w.body(id).facing.y == doctest::Approx(-1.0));
}

TEST_CASE("inputs for unknown bodies are ignored; last input for a body wins")
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, {}, {});
    const std::vector<BodyInput> frame{
        {999, Input::from_stick({1, 0})},
        {id, Input::from_stick({1, 0})},
        {id, Input::from_stick({-1, 0})},
    };
    w.step(frame);
    CHECK(w.body(id).vel.x < 0);
}
