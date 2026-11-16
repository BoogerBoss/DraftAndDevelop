#include <doctest/doctest.h>

#include "footballsim/world.h"
#include "sim_test_util.h"

using namespace fsim;
using namespace fsim::test;

TEST_CASE("links are only made between two different upright bodies")
{
    World w(1);
    const BodyId a = w.add_body(Side::Offense, {}, {0, 0});
    const BodyId b = w.add_body(Side::Defense, {}, {1, 0});
    const BodyId c = w.add_body(Side::Defense, {}, {2, 0});
    CHECK(w.add_link(a, a) == kNoLink);
    CHECK(w.add_link(a, 99) == kNoLink);
    w.knock_down(c);
    CHECK(w.add_link(a, c) == kNoLink);
    const LinkId l = w.add_link(b, a);
    REQUIRE(l != kNoLink);
    CHECK(w.find_link(l)->a == a); // stored lower id first
    CHECK(w.remove_link(l));
    CHECK_FALSE(w.remove_link(l));
}

TEST_CASE("a link pulls two bodies to arm's length and holds them there")
{
    World w(1);
    const BodyId a = w.add_body(Side::Offense, {}, {0, 0});
    const BodyId b = w.add_body(Side::Defense, {}, {1.1, 0});
    LinkParams lp;
    lp.rest_length = 0.9;
    lp.break_force = 1e9;
    w.add_link(a, b, lp);
    run(w, std::vector<BodyInput>{}, seconds(2));
    CHECK(length(w.body(b).pos - w.body(a).pos) == doctest::Approx(0.9).epsilon(0.05));
    CHECK(length(w.body(a).vel) < 0.01);
}

TEST_CASE("engaged players square up to each other")
{
    World w(1);
    const BodyId a = w.add_body(Side::Offense, {}, {0, 0}, {0, 1});
    const BodyId b = w.add_body(Side::Defense, {}, {0.9, 0}, {0, -1});
    w.add_link(a, b);
    run(w, std::vector<BodyInput>{}, seconds(0.5));
    CHECK(w.body(a).facing.x == doctest::Approx(1.0));
    CHECK(w.body(b).facing.x == doctest::Approx(-1.0));
}

TEST_CASE("leverage is measured: through the hands, the stronger side moves the pair")
{
    auto drive = [](Scalar a_force, Scalar b_force) {
        World w(1);
        BodyParams pa, pb;
        pa.max_drive_force = a_force;
        pb.max_drive_force = b_force;
        pa.traction = pb.traction = 2;
        const BodyId a = w.add_body(Side::Offense, pa, {0, 0});
        const BodyId b = w.add_body(Side::Defense, pb, {0.9, 0}, {-1, 0});
        w.add_link(a, b);
        run(w, std::vector<BodyInput>{{a, stick(1, 0)}, {b, stick(-1, 0)}}, seconds(1));
        return w.body(a).pos.x; // > 0: offense moving defense back
    };
    CHECK(fsim::abs(drive(650, 650)) < 0.05);
    CHECK(drive(900, 650) > 0.5);
    CHECK(drive(650, 900) < -0.5);
}

TEST_CASE("pulling apart hard enough breaks the hands (a shed)")
{
    auto pull = [](Scalar break_force) {
        World w(1);
        const BodyId a = w.add_body(Side::Offense, {}, {0, 0});
        const BodyId b = w.add_body(Side::Defense, {}, {0.9, 0});
        LinkParams lp;
        lp.break_force = break_force;
        const LinkId l = w.add_link(a, b, lp);
        const auto events = run_collect(w, {{a, stick(-1, 0)}, {b, stick(1, 0)}}, seconds(1));
        return std::pair{w.find_link(l) == nullptr, has_event(events, EventType::LinkBroken, a)};
    };
    const auto [weak_gone, weak_event] = pull(400);
    CHECK(weak_gone);
    CHECK(weak_event);

    const auto [strong_gone, strong_event] = pull(5000);
    CHECK_FALSE(strong_gone);
    CHECK_FALSE(strong_event);
}

TEST_CASE("a link is released when either player goes down")
{
    World w(1);
    const BodyId a = w.add_body(Side::Offense, {}, {0, 0});
    const BodyId b = w.add_body(Side::Defense, {}, {0.9, 0});
    const LinkId l = w.add_link(a, b);
    w.knock_down(b);
    CHECK(w.find_link(l) == nullptr);
    bool released = false;
    for (const Event& e : w.events()) released |= e.type == EventType::LinkReleased && e.link == l;
    CHECK(released);
}
