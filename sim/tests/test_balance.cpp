#include <doctest/doctest.h>

#include "footballsim/physics.h"
#include "footballsim/world.h"
#include "sim_test_util.h"

using namespace fsim;
using namespace fsim::test;

namespace {

// A standard body facing +x: threshold from the front = 0.8 * 100 * 9.81 = 784.8 N.
Body standing()
{
    Body b;
    b.facing = {1, 0};
    return b;
}

// Push from the front means a force pointing back at the body (-x).
const Vec2 kFromFront{-1, 0};
const Vec2 kFromSide{0, 1};

int ticks_until_posture(Body b, Vec2 force, Posture target, int max_ticks = 600)
{
    for (int t = 1; t <= max_ticks; ++t) {
        update_balance(b, force);
        if (b.posture == target) return t;
    }
    return -1;
}

} // namespace

TEST_CASE("force below the balance threshold doesn't drain stability")
{
    Body b = standing();
    for (int i = 0; i < 300; ++i) update_balance(b, kFromFront * 700);
    CHECK(b.stability == 1);
    CHECK(b.posture == Posture::Upright);
}

TEST_CASE("a sustained overload makes a player stumble, then fall")
{
    const int stumble = ticks_until_posture(standing(), kFromFront * 2000, Posture::Stumbling);
    const int fall = ticks_until_posture(standing(), kFromFront * 2000, Posture::Fallen);
    REQUIRE(stumble > 0);
    REQUIRE(fall > 0);
    CHECK(stumble < fall);

    Body b = standing();
    for (int i = 0; i < fall; ++i) update_balance(b, kFromFront * 2000);
    CHECK(b.is_down());
    CHECK(b.stability == 0);
}

TEST_CASE("a push from the side unbalances faster than one from the front")
{
    Body front = standing();
    Body side = standing();
    for (int i = 0; i < 30; ++i) {
        update_balance(front, kFromFront * 1000);
        update_balance(side, kFromSide * 1000);
    }
    CHECK(side.stability < front.stability);
    CHECK(facing_factor({1, 0}, kFromFront) == doctest::Approx(1.0));
    CHECK(facing_factor({1, 0}, kFromSide) == doctest::Approx(0.8));
    CHECK(facing_factor({1, 0}, -kFromFront) == doctest::Approx(0.6));
}

TEST_CASE("a wider base resists longer")
{
    Body narrow = standing();
    Body wide = standing();
    wide.params.base_width = 1.3;
    const int narrow_falls = ticks_until_posture(narrow, kFromFront * 1500, Posture::Fallen);
    const int wide_falls = ticks_until_posture(wide, kFromFront * 1500, Posture::Fallen);
    CHECK(wide_falls > narrow_falls);
}

TEST_CASE("stumbling cuts drive force, and recovery needs some margin")
{
    Body b = standing();
    b.params.traction = 5;
    const Scalar upright_force = max_drive_force(b);
    b.stability = 0.3;
    update_balance(b, {});
    REQUIRE(b.posture == Posture::Stumbling);
    CHECK(max_drive_force(b) == doctest::Approx(upright_force * kStumbleDriveFactor));

    // Still stumbling at 0.5; back upright only once stability reaches 0.6.
    while (b.stability < 0.5) update_balance(b, {});
    CHECK(b.posture == Posture::Stumbling);
    while (b.stability < 0.6) update_balance(b, {});
    CHECK(b.posture == Posture::Upright);
}

TEST_CASE("a fallen player stays down for get_up_time, then gets up partly balanced")
{
    World w(1);
    BodyParams p;
    p.get_up_time = 1.0;
    const BodyId id = w.add_body(Side::Offense, p, {});
    w.knock_down(id);
    run(w, id, stick(1, 0), seconds(1) - 1);
    CHECK(w.body(id).is_down());
    const auto events = run_collect(w, {{id, stick(1, 0)}}, 1);
    CHECK(has_event(events, EventType::GotUp, id));
    CHECK(w.body(id).posture == Posture::Upright);
    CHECK(w.body(id).stability == doctest::Approx(kGetUpStability));
}

TEST_CASE("in the world, being driven back hard by a stronger player drains balance")
{
    World w(1);
    BodyParams strong, weak;
    strong.mass = 150;
    strong.max_drive_force = 3000;
    strong.traction = 2.0;
    const BodyId a = w.add_body(Side::Offense, strong, {0, 0});
    const BodyId b = w.add_body(Side::Defense, weak, {0.9, 0}, {-1, 0});
    LinkParams lp;
    lp.break_force = 1e9;
    w.add_link(a, b, lp);
    const auto events = run_collect(w, {{a, stick(1, 0)}, {b, stick(-1, 0)}}, seconds(1));
    CHECK(w.body(b).stability < 0.9);
    CHECK(w.body(a).stability == doctest::Approx(1.0));
    CHECK(has_event(events, EventType::Stumbled, b));
}
