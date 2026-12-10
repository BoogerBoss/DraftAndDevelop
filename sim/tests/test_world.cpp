#include <doctest/doctest.h>

#include <vector>

#include "footballsim/physics.h"
#include "footballsim/world.h"
#include "sim_test_util.h"

using namespace fsim;
using namespace fsim::test;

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
    CHECK(w.body(b).posture == Posture::Upright);
    CHECK(w.body(b).stability == 1);
}

TEST_CASE("time advances in fixed ticks")
{
    World w(1);
    CHECK(w.tick() == 0);
    run(w, std::vector<BodyInput>{}, 60);
    CHECK(w.tick() == 60);
    CHECK(w.time() == doctest::Approx(1.0));
}

TEST_CASE("drive force limits acceleration (strength)")
{
    World w(1);
    BodyParams p;
    p.mass = 100;
    p.max_drive_force = 600;
    p.pad_level = 0.5; // leverage 1.0
    const BodyId id = w.add_body(Side::Offense, p, {});
    run(w, id, stick(1, 0), 1);
    CHECK(w.body(id).vel.x == doctest::Approx(600.0 / 100.0 / 60.0)); // 6 m/s^2
    CHECK(length(w.body(id).drive_force) == doctest::Approx(600));
}

TEST_CASE("traction limits acceleration on a slippery field")
{
    World w(1);
    BodyParams p;
    p.mass = 100;
    p.max_drive_force = 600;
    p.pad_level = 0.5;
    p.traction = 0.3; // wet turf: 0.3 * 100 * 9.81 = 294.3 N
    const BodyId id = w.add_body(Side::Offense, p, {});
    run(w, id, stick(1, 0), 1);
    CHECK(w.body(id).vel.x == doctest::Approx(0.3 * 9.81 / 60.0));
}

TEST_CASE("lower pads give more force")
{
    Body low, high;
    low.params.pad_level = 0;
    high.params.pad_level = 1;
    low.params.traction = high.params.traction = 5; // keep traction out of the way
    CHECK(max_drive_force(low) == doctest::Approx(650 * 1.15));
    CHECK(max_drive_force(high) == doctest::Approx(650 * 0.85));
}

TEST_CASE("a body reaches top speed and no faster")
{
    World w(1);
    BodyParams p;
    p.max_speed = 7.5;
    p.sprint_speed = 9.0;
    const BodyId id = w.add_body(Side::Offense, p, {});

    run(w, id, stick(1, 0), seconds(3));
    CHECK(length(w.body(id).vel) == doctest::Approx(7.5));

    run(w, id, stick(1, 0, kButtonSprint), seconds(3));
    CHECK(length(w.body(id).vel) == doctest::Approx(9.0));
}

TEST_CASE("letting go of the stick brings a body to a stop")
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, {}, {});
    run(w, id, stick(0, 1), 60);
    CHECK(w.body(id).vel.y > 0);
    run(w, id, Input{}, seconds(3));
    CHECK(length(w.body(id).vel) == doctest::Approx(0.0));
}

TEST_CASE("bodies turn to face the way they move, at a limited rate")
{
    World w(1);
    BodyParams p;
    p.turn_rate = 6; // rad/s
    const BodyId id = w.add_body(Side::Offense, p, {}, Vec2{1, 0});

    run(w, id, stick(0, -1), 6); // 0.1 s: at most 0.6 rad of turn
    CHECK(w.body(id).facing.x > 0.8);

    run(w, id, stick(0, -1), 30);
    CHECK(w.body(id).facing.x == doctest::Approx(0.0));
    CHECK(w.body(id).facing.y == doctest::Approx(-1.0));
}

TEST_CASE("inputs for unknown bodies are ignored; last input for a body wins")
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, {}, {});
    const std::vector<BodyInput> frame{
        {999, stick(1, 0)},
        {id, stick(1, 0)},
        {id, stick(-1, 0)},
    };
    w.step(frame);
    CHECK(w.body(id).vel.x < 0);
}

// Falling with the hit (rulebook 18; player capsules, Part 2): a man going down keeps the way he and everyone holding
// him were going - momentum over weight - and his body slides on with it (the ball is spotted where he went down).
TEST_CASE("a fall keeps the momentum of him and the men holding him")
{
    SUBCASE("alone: his own speed and direction")
    {
        World w(1);
        const BodyId id = w.add_body(Side::Offense, {}, {});
        w.set_velocity(id, {3, -2});
        w.knock_down(id);
        CHECK(w.body(id).is_down());
        CHECK(w.body(id).vel == Vec2{3, -2}); // sliding on with it
        CHECK(w.body(id).fall_vel == Vec2{3, -2});
        CHECK(w.body(id).spot() == Vec2{});
    }
    SUBCASE("held: the pile's momentum - a heavier man coming the other way drives him back")
    {
        World w(1);
        BodyParams light, heavy;
        light.mass = 90;
        heavy.mass = 120;
        const BodyId c = w.add_body(Side::Offense, light, {0, 0});
        const BodyId d = w.add_body(Side::Defense, heavy, {0.9f, 0}, {-1, 0});
        w.set_velocity(c, {2, 0});
        w.set_velocity(d, {-4, 1});
        REQUIRE(w.add_link(c, d) != kNoLink);
        w.knock_down(c);
        const Vec2 want = (Vec2{2, 0} * Scalar(90) + Vec2{-4, 1} * Scalar(120)) * (Scalar(1) / 210);
        CHECK(w.body(c).fall_vel.x == doctest::Approx(want.x));
        CHECK(w.body(c).fall_vel.y == doctest::Approx(want.y));
        CHECK(w.body(c).fall_vel.x < 0); // driven back
    }
    SUBCASE("knocked over by a push: the way he was going as it put him down")
    {
        World w(1);
        BodyParams p;
        const BodyId id = w.add_body(Side::Defense, p, {});
        w.set_velocity(id, {0, 2});
        // A shove far past his balance, from his side, every tick until he goes.
        for (int t = 0; t < 120 && !w.body(id).is_down(); ++t) {
            w.apply_force(id, {0, 6000});
            w.step(std::vector<BodyInput>{});
        }
        REQUIRE(w.body(id).is_down());
        CHECK(w.body(id).fall_vel.y > 0);
        CHECK(w.body(id).vel.y > 0); // sliding the way the push sent him
    }
}
