#include <doctest/doctest.h>

#include "footballsim/input.h"

using namespace fsim;

TEST_CASE("stick input is quantised and round-trips")
{
    const Input in = Input::from_stick(Vec2{1, 0}, kButtonSprint);
    CHECK(in.move_x == 127);
    CHECK(in.move_y == 0);
    CHECK(in.move() == Vec2{1, 0});
    CHECK(in.held(kButtonSprint));
    CHECK_FALSE(in.held(kButtonPrimary));
    // The right stick as ball-carrier gestures: left / right juke, up truck, a small push nothing.
    CHECK(carrier_gestures(-0.9f, 0.1f) == kButtonJukeLeft);
    CHECK(carrier_gestures(0.9f, -0.2f) == kButtonJukeRight);
    CHECK(carrier_gestures(0.2f, 0.9f) == kButtonTruck);
    CHECK(carrier_gestures(0.3f, 0.3f) == kButtonNone);
}

TEST_CASE("stick input longer than 1 is clamped")
{
    const Input in = Input::from_stick(Vec2{3, 4});
    CHECK(length(in.move()) <= doctest::Approx(1.0));
    CHECK(in.move().x == doctest::Approx(0.6).epsilon(0.01));
    CHECK(in.move().y == doctest::Approx(0.8).epsilon(0.01));
}

TEST_CASE("neutral input means no movement")
{
    CHECK(Input{}.move() == Vec2{});
    CHECK(Input{}.buttons == kButtonNone);
}
