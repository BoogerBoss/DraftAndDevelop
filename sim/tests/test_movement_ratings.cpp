// #89 13-15: the movement ratings - acceleration, agility, change of direction (rulebook 33).
#include <doctest/doctest.h>

#include <vector>

#include "footballsim/energy.h"
#include "footballsim/drill.h"
#include "footballsim/passplay.h"
#include "footballsim/world.h"
#include "sim_test_util.h"

using namespace fsim;
using namespace fsim::test;

namespace {

SkillRatings back(int acc, int agi, int cod)
{
    SkillRatings r;
    r.speed = 75;
    r.weight = 95;
    r.acceleration = acc;
    r.agility = agi;
    r.change_of_direction = cod;
    return r;
}

// Seconds to 10 yards from a standing start, sprinting.
Scalar ten_yards(const SkillRatings& r)
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, skill_params(r), {});
    int t = 0;
    while (w.body(id).pos.x < Scalar(9.144) && t < 600) {
        run(w, id, stick(1, 0, kButtonSprint), 1);
        ++t;
    }
    return Scalar(t) / kTicksPerSecond;
}

// At full speed going +x, a 90-degree cut to +y: seconds until he's going 90% of his top speed the new way.
Scalar cut(const SkillRatings& r)
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, skill_params(r), {});
    run(w, id, stick(1, 0, kButtonSprint), seconds(3));
    const Scalar top = w.body(id).params.sprint_speed;
    int t = 0;
    while (w.body(id).vel.y < Scalar(0.9) * top && t < 600) {
        run(w, id, stick(0, 1, kButtonSprint), 1);
        ++t;
    }
    return Scalar(t) / kTicksPerSecond;
}

// Jogging +x at about 2 m/s, a juke's side step (the stick hard right): metres covered sideways in 0.3 s.
Scalar side_step(const SkillRatings& r)
{
    World w(1);
    const BodyId id = w.add_body(Side::Offense, skill_params(r), {}, {1, 0});
    run(w, id, stick(Scalar(0.3), 0), seconds(1));
    run(w, id, stick(0, 1), seconds(0.3));
    return w.body(id).pos.y;
}

} // namespace

TEST_CASE("movement ratings not supplied, or at 75: the body as before")
{
    const BodyParams old = skill_params(back(-1, -1, -1));
    for (const SkillRatings& r : {back(75, 75, 75), back(-1, -1, -1)}) {
        const BodyParams p = skill_params(r);
        CHECK(p.max_drive_force == old.max_drive_force);
        CHECK(p.accel_scale == 1);
        CHECK(p.agility_scale == 1);
        CHECK(p.cod_scale == 1);
    }
    CHECK(ten_yards(back(75, 75, 75)) == ten_yards(back(-1, -1, -1)));
    CHECK(cut(back(75, 75, 75)) == cut(back(-1, -1, -1)));
}

TEST_CASE("acceleration: a 99 is about 0.15 s faster to 10 yards than a 50, top speed the same")
{
    const Scalar fast = ten_yards(back(99, 75, 75)), slow = ten_yards(back(50, 75, 75)), mid = ten_yards(back(75, 75, 75));
    MESSAGE("10 yards: 99 " << fast << " s, 75 " << mid << " s, 50 " << slow << " s");
    CHECK(fast < mid);
    CHECK(mid < slow);
    CHECK(slow - fast == doctest::Approx(0.15).epsilon(0.25));
    // Top speed is speed's alone.
    CHECK(skill_params(back(99, 75, 75)).sprint_speed == skill_params(back(50, 75, 75)).sprint_speed);
}

TEST_CASE("change of direction: a 99 is back to speed sooner out of a cut at full speed")
{
    const Scalar good = cut(back(75, 75, 99)), poor = cut(back(75, 75, 50));
    MESSAGE("90-degree cut, back to 90% speed: COD 99 " << good << " s, 50 " << poor << " s");
    CHECK(good < poor);
    // Agility is the low-speed step: it barely touches a cut at full speed.
    CHECK(cut(back(75, 99, 75)) == doctest::Approx(cut(back(75, 75, 75))).epsilon(0.05));
}

TEST_CASE("agility: a 99 steps further sideways out of a jog")
{
    const Scalar good = side_step(back(75, 99, 75)), poor = side_step(back(75, 50, 75));
    MESSAGE("side step in 0.3 s: agility 99 " << good << " m, 50 " << poor << " m");
    CHECK(good > poor);
    // Acceleration is the push the way he's going: once he's moving sideways it helps too, but agility leads.
    const Scalar acc = side_step(back(99, 75, 75)) - side_step(back(75, 75, 75));
    MESSAGE("acceleration 99's share: " << acc << " m");
    CHECK(acc < Scalar(0.5) * (good - side_step(back(75, 75, 75))));
}

TEST_CASE("the movement ratings don't touch a push in a block")
{
    // Two bodies held together: the scaled body pushes as hard as an unscaled one.
    auto push = [](Scalar scale) {
        World w(1);
        BodyParams p;
        p.mass = 140;
        p.max_drive_force = 1100;
        p.pad_level = 0.5;
        p.accel_scale = p.agility_scale = p.cod_scale = scale;
        const BodyId a = w.add_body(Side::Offense, p, {0, 0});
        const BodyId b = w.add_body(Side::Defense, BodyParams{}, {Scalar(0.8), 0}, {-1, 0});
        w.add_link(a, b, LinkParams{});
        run(w, {{a, stick(1, 0)}}, 10);
        return length(w.body(a).drive_force);
    };
    CHECK(push(Scalar(1.137)) == doctest::Approx(push(1)));
}

TEST_CASE("the movement ratings tire as speed does, and the line's pull toward 75 reads them")
{
    SkillRatings s = back(90, 90, 90);
    EnergyRules rules;
    tire(s, Scalar(0.2), rules);
    CHECK(s.acceleration < 90);
    CHECK(s.agility == s.acceleration);
    CHECK(s.change_of_direction == s.acceleration);
    LinemanRatings l = LinemanRatings::overall(75, 140);
    l.acceleration = 95;
    CHECK(line_play_ratings(l).acceleration < 95);
    CHECK(body_params_from(l).accel_scale > 1);
    LinemanRatings none = LinemanRatings::overall(75, 140);
    CHECK(body_params_from(none).accel_scale == 1);
}
