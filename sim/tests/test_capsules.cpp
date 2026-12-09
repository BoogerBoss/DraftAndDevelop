// Player capsules (docs/design/proposals/player-capsules.md, Parts 1-2): every player is a capsule with a tilt; a fallen
// man lies flat along the way the hit took him and slides on with its momentum; contact decisions use one size.
#include <doctest/doctest.h>

#include <vector>

#include "footballsim/physics.h"
#include "footballsim/world.h"
#include "sim_test_util.h"

using namespace fsim;
using namespace fsim::test;

namespace {
void steps(World& w, int n)
{
    for (int i = 0; i < n; ++i) w.step(std::vector<BodyInput>{});
}
} // namespace

TEST_CASE("capsules: closest points between segments")
{
    Vec2 a, b;
    SUBCASE("two points: their distance")
    {
        CHECK(closest_points({0, 0}, {0, 0}, {3, 4}, {3, 4}, a, b) == doctest::Approx(25));
    }
    SUBCASE("a point beside a segment: the perpendicular")
    {
        CHECK(closest_points({1, 2}, {1, 2}, {0, 0}, {4, 0}, a, b) == doctest::Approx(4));
        CHECK(b.x == doctest::Approx(1));
    }
    SUBCASE("crossing segments touch")
    {
        CHECK(closest_points({-1, 0}, {1, 0}, {0, -1}, {0, 1}, a, b) == doctest::Approx(0));
    }
    SUBCASE("parallel segments: the gap between them")
    {
        CHECK(closest_points({0, 0}, {2, 0}, {0.5f, 1}, {3, 1}, a, b) == doctest::Approx(1));
    }
}

TEST_CASE("capsules: an upright player's shadow is today's circle")
{
    Body b;
    b.params.radius = Scalar(0.33);
    CHECK(b.shadow_radius() == doctest::Approx(0.33));
    CHECK(b.shadow_half() == 0);
    CHECK(b.shadow_a() == b.pos);
    CHECK(b.top() == doctest::Approx(b.params.height));
}

TEST_CASE("capsules: two upright players bump exactly as two circles")
{
    World w(1);
    BodyParams p;
    const BodyId a = w.add_body(Side::Offense, p, {0, 0});
    const BodyId b = w.add_body(Side::Defense, p, {Scalar(0.6), 0});
    w.set_velocity(a, {2, 0});
    w.step(std::vector<BodyInput>{});
    // Overlapping (0.6 < 0.7): pushed apart along the line between them, no sideways drift.
    CHECK(w.body(a).pos.y == doctest::Approx(0));
    CHECK(w.body(b).pos.y == doctest::Approx(0));
    CHECK(w.body(b).pos.x - w.body(a).pos.x > Scalar(0.6));
}

TEST_CASE("capsules: a fall tips him flat and slides him on with the hit, then stops")
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, {}, {0, 0});
    w.set_velocity(id, {8, 0});
    w.knock_down(id);
    REQUIRE(w.body(id).is_down());
    CHECK(w.body(id).lie_dir.x == doctest::Approx(1));
    steps(w, 60);
    const Body& b = w.body(id);
    CHECK(b.tilt == doctest::Approx(1)); // flat after the fall's 0.45 s
    CHECK(b.vel == Vec2{});              // stopped
    // Today's stopping feel: 8 m/s braked at 28 m/s^2 is 8^2 / 56 = 1.14 m (about 3.5 ft).
    CHECK(b.pos.x == doctest::Approx(1.14).epsilon(0.05));
    CHECK(b.spot() == Vec2{});           // the ball is spotted where he went down
    CHECK(b.shadow_half() > Scalar(0.6)); // his whole length on the turf
}

TEST_CASE("capsules: the fall goes the hit's way - sideways from the side, backwards from a big head-on hit")
{
    SUBCASE("a side hit moves him sideways")
    {
        World w(1);
        BodyParams light, heavy;
        light.mass = 90;
        heavy.mass = 110;
        const BodyId c = w.add_body(Side::Offense, light, {0, 0});
        const BodyId d = w.add_body(Side::Defense, heavy, {0, -Scalar(0.7)}, {0, 1});
        w.set_velocity(c, {6, 0});
        w.set_velocity(d, {0, 6});
        REQUIRE(w.add_link(c, d) != kNoLink);
        w.knock_down(c);
        steps(w, 60);
        CHECK(w.body(c).pos.y > Scalar(0.15)); // (today: 0, frozen where he fell)
        CHECK(w.body(c).lie_dir.y > 0);
    }
    SUBCASE("a heavier man head-on drives him back")
    {
        World w(1);
        BodyParams light, heavy;
        light.mass = 90;
        heavy.mass = 120;
        const BodyId c = w.add_body(Side::Offense, light, {0, 0});
        const BodyId d = w.add_body(Side::Defense, heavy, {Scalar(0.7), 0}, {-1, 0});
        w.set_velocity(c, {3, 0});
        w.set_velocity(d, {-6, 0});
        REQUIRE(w.add_link(c, d) != kNoLink);
        w.knock_down(c);
        steps(w, 60);
        CHECK(w.body(c).pos.x < 0);
        CHECK(w.body(c).spot().x == doctest::Approx(0));
    }
}

TEST_CASE("capsules: a body stack is a wall along its whole length (Part 3)")
{
    World w(1);
    // Two men down and flat along +y, hips at the origin (a body stack, above a knee): the top man's head 0.7 m or so
    // out at +y.
    BodyParams stays;
    stays.get_up_time = 10; // still down for the whole test
    const BodyId down = w.add_body(Side::Defense, stays, {0, 0}, {0, 1});
    const BodyId under = w.add_body(Side::Offense, stays, {0, Scalar(0.1)}, {0, 1});
    w.knock_down(down);
    w.knock_down(under);
    steps(w, 60);
    REQUIRE(w.stack_top_at({0, Scalar(0.3)}) > BodyParams{}.step_height);
    REQUIRE(w.body(down).tilt == doctest::Approx(1));
    // A runner coming along x at y = 0.7 (past where today's circle would reach) bumps his shoulders.
    const BodyId run = w.add_body(Side::Offense, {}, {-2, Scalar(0.7)});
    const Input go = Input::from_stick({1, 0}, kButtonSprint);
    bool bumped = false;
    for (int i = 0; i < 60; ++i) {
        w.step(std::vector<BodyInput>{{run, go}});
        Vec2 a, b;
        const Body& d = w.body(down);
        const Scalar gap = fsim::sqrt(closest_points(w.body(run).pos, w.body(run).pos, d.shadow_a(), d.shadow_b(), a, b));
        CHECK(gap > d.shadow_radius() + w.body(run).params.radius - Scalar(0.05)); // never through him
        if (length_sq(w.body(run).external_force) > 1) bumped = true;
    }
    CHECK(bumped);
    CHECK(w.body(down).pos == Vec2{}); // a man on the ground isn't moved by a runner
}

TEST_CASE("capsules: two men on the ground overlap (a body stack) without pushing each other")
{
    World w(1);
    const BodyId a = w.add_body(Side::Offense, {}, {0, 0}, {1, 0});
    const BodyId b = w.add_body(Side::Defense, {}, {Scalar(0.2), 0}, {0, 1});
    w.knock_down(a);
    w.knock_down(b);
    steps(w, 60);
    CHECK(w.body(a).pos == Vec2{});
    CHECK(w.body(b).pos.x == doctest::Approx(0.2));
}

TEST_CASE("capsules: he gets up where his hips are, standing again")
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, {}, {0, 0});
    w.set_velocity(id, {4, 0});
    w.knock_down(id);
    steps(w, 200); // longer than the 1.5 s get-up
    const Body& b = w.body(id);
    CHECK_FALSE(b.is_down());
    CHECK(b.tilt == 0);
    CHECK(b.pos.x > 0); // where his body slid to, not where he went down
}

TEST_CASE("capsules: one contact size for everyone (Part 1, review 2 S1)")
{
    // The contact gap reads only the centres: a wide lineman and a narrow corner reach a man at the same distance.
    CHECK(contact_gap(Scalar(1)) == doctest::Approx(1 - 2 * kContactRadius));
    CHECK(kContactRadius == doctest::Approx(0.35));
}

TEST_CASE("capsules: body sizes from the card (#184 item 1)")
{
    BodyParams p;
    BodySize unsent;
    apply_body_size(p, unsent, 73, 100);
    CHECK(p.height == doctest::Approx(73 * 0.0254));
    CHECK(p.arm_extra == 0); // unsent: no reach over the average
    BodySize sent;
    sent.height = 78;
    sent.arm = 35;
    sent.arm_avg = 34;
    apply_body_size(p, sent, 73, 140);
    CHECK(p.height == doctest::Approx(78 * 0.0254));
    CHECK(p.arm_extra == doctest::Approx(0.0254));
    CHECK(p.step_height == doctest::Approx(0.28 * 78 * 0.0254));
    CHECK(p.shoulders > Scalar(0.51)); // a heavier man is wider
}

namespace {
// A runner sprinting along x at y = `y` past a man lying flat across his path at x = 0 (along y); `hurdle` jumps at 1 m.
struct Crossing {
    Scalar min_speed = 1e9; // his slowest while his feet were over the body
    bool bumped = false, tripped = false, fell = false;
};
Crossing cross_body(std::uint64_t seed, Scalar speed_frac, bool hurdle)
{
    World w(seed);
    BodyParams stays;
    stays.get_up_time = 10;
    const BodyId down = w.add_body(Side::Defense, stays, {0, 0}, {0, 1});
    w.knock_down(down);
    steps(w, 60);
    BodyParams rp;
    const BodyId run = w.add_body(Side::Offense, rp, {-6, Scalar(0.3)});
    w.set_speed_scale(run, speed_frac);
    const Input go = Input::from_stick({1, 0}, kButtonSprint);
    Crossing out;
    for (int i = 0; i < 150 && w.body(run).pos.x < 3; ++i) {
        if (hurdle && w.body(run).pos.x > -1) w.start_hurdle(run);
        w.step(std::vector<BodyInput>{{run, go}});
        const Body& r = w.body(run);
        if (r.over_body) out.min_speed = min(out.min_speed, length(r.vel));
        if (length_sq(r.external_force) > 1) out.bumped = true;
        for (const Event& e : w.events()) {
            if (e.body != run) continue;
            if (e.type == EventType::Stumbled) out.tripped = true;
            if (e.type == EventType::Fell) out.fell = out.tripped = true;
        }
    }
    return out;
}
} // namespace

TEST_CASE("capsules: he steps over one body - slower while his feet cross it, no bump (Part 3)")
{
    const Crossing c = cross_body(3, 1, false);
    CHECK_FALSE(c.bumped);
    CHECK(c.min_speed < Scalar(0.7) * BodyParams{}.sprint_speed);
    CHECK(c.min_speed > 1);
}

TEST_CASE("capsules: a hurdle keeps his speed over the body (Part 3)")
{
    const Crossing h = cross_body(3, 1, true);
    CHECK_FALSE(h.bumped);
    CHECK_FALSE(h.tripped);
    CHECK(h.min_speed > Scalar(0.85) * BodyParams{}.sprint_speed); // in the air: no slowing
}

TEST_CASE("capsules: stepping over at full speed sometimes trips him, at a walk never (Part 3)")
{
    int trips_fast = 0, trips_slow = 0, falls = 0;
    for (std::uint64_t s = 0; s < 1500; ++s) {
        const Crossing f = cross_body(100 + s, 1, false);
        trips_fast += f.tripped;
        falls += f.fell;
        trips_slow += cross_body(100 + s, Scalar(0.15), false).tripped;
    }
    MESSAGE("trips in 1500 crossings: full speed " << trips_fast << " (" << falls << " falls), walking " << trips_slow);
    CHECK(trips_fast > 5);
    CHECK(trips_fast < 120);
    CHECK(trips_slow <= trips_fast / 10);
}

TEST_CASE("capsules: the QB slide lies feet first along his run, spotted where it started (Part 2)")
{
    World w(1);
    const BodyId q = w.add_body(Side::Offense, {}, {0, 0});
    for (int i = 0; i < 60; ++i) w.step(std::vector<BodyInput>{{q, Input::from_stick({1, 0}, kButtonSprint)}});
    const Vec2 at = w.body(q).pos;
    w.slide_down(q);
    steps(w, 60);
    const Body& b = w.body(q);
    CHECK(b.is_down());
    CHECK(b.lie_dir.x < -Scalar(0.9)); // head back: feet first
    CHECK(b.spot() == at);
    CHECK(b.pos.x > at.x); // his body slid on
}

TEST_CASE("capsules: a diver flies the way he launched, tips flat and lands there (Part 4)")
{
    World w(1);
    const BodyId d = w.add_body(Side::Defense, {}, {0, 0}, {1, 0});
    w.start_flight(d, {6, 0}, Scalar(0.5));
    steps(w, 15);
    CHECK_FALSE(w.body(d).is_down()); // still in the air
    CHECK(w.body(d).tilt == doctest::Approx(0.5).epsilon(0.05));
    steps(w, 16);
    CHECK(w.body(d).is_down()); // landed flat
    CHECK(w.body(d).fell_at.x == doctest::Approx(3).epsilon(0.05)); // 0.5 s at 6 m/s
    CHECK(w.body(d).tilt == doctest::Approx(1));
}
