// #184 sim items (docs/design/proposals/184-code-changes.md), built in the player capsules work (Part 8). Each test
// names its item.
#include <doctest/doctest.h>

#include <algorithm>
#include <array>
#include <cmath>

#include "footballsim/ball.h"
#include "footballsim/body.h"
#include "footballsim/curve.h"
#include "footballsim/energy.h"
#include "footballsim/passplay.h"
#include "footballsim/physics.h"
#include "footballsim/world.h"

using namespace fsim;

TEST_CASE("#184 items 18, 22: every body's base from balance, wider")
{
    CHECK(balance_base(50) == doctest::Approx(1.05));
    CHECK(balance_base(99) == doctest::Approx(1.491));
    CHECK(balance_base(-1) == doctest::Approx(balance_base(75))); // unsent: 75
    // A 99 out-stays a 50 by more than the old base's whole range (0.8 + 0.5 x balance: 1.05 to 1.30).
    CHECK(balance_base(99) / balance_base(50) > Scalar(1.3) / Scalar(1.05));
}

TEST_CASE("#184 item 24: strength scales the moment's rating, never adds alone")
{
    CHECK(strength_moment(75, 75) == doctest::Approx(0.75));
    // A strong man with no technique doesn't win the moment by strength.
    CHECK(strength_moment(30, 99) < strength_moment(75, 75));
    // At even technique the stronger man's moment is bigger.
    CHECK(strength_moment(75, 90) > strength_moment(75, 60));
}

TEST_CASE("#184 item 23: a skill player's push in contact from his strength")
{
    CHECK(contact_push(100, 75) == doctest::Approx(875));
    CHECK(contact_push(100, 99) > contact_push(100, 50));
    // With hands on him the world uses it; running free, the old push.
    Body b;
    b.params.max_drive_force = 700;
    b.params.contact_drive_force = 1000;
    b.params.pad_level = Scalar(0.5);
    CHECK(max_drive_force(b, true) > max_drive_force(b, false));
}

TEST_CASE("#184 item 31: the refill reads stamina; recovery isn't read (item 32)")
{
    EnergyRules r;
    const Scalar s99 = recovery_scale(99, 75, 0, r), s75 = recovery_scale(75, 75, 0, r), s50 = recovery_scale(50, 75, 0, r);
    CHECK(s99 > s75);
    CHECK(s75 > s50);
    CHECK(recovery_scale(75, 20, 0, r) == doctest::Approx(recovery_scale(75, 99, 0, r)));
    CHECK(s99 / s50 == doctest::Approx(1.2 / 1.0).epsilon(0.02));
}

TEST_CASE("#184 rating curves: through the four ruled points, continuous past them")
{
    CHECK(rating_curve(99, 0.5, 0.35, 0.2, 0.1) == doctest::Approx(0.5));
    CHECK(rating_curve(75, 0.5, 0.35, 0.2, 0.1) == doctest::Approx(0.35));
    CHECK(rating_curve(50, 0.5, 0.35, 0.2, 0.1) == doctest::Approx(0.2));
    CHECK(rating_curve(30, 0.5, 0.35, 0.2, 0.1) == doctest::Approx(0.1));
    CHECK(rating_curve(20, 0.5, 0.35, 0.2, 0.1) == doctest::Approx(0.05)); // no zero floor at 30
    CHECK(rating_curve(-1, 0.5, 0.35, 0.2, 0.1) == doctest::Approx(0.35)); // unsent: 75
    // The tackler's top-heavy factor (items 114, 122): x0.40 / 1.0 / 1.3 / 1.6 at 99 / 75 / 50 / 30.
    CHECK(top_heavy(99, 3.8, 1.05) == doctest::Approx(0.40).epsilon(0.02));
    CHECK(top_heavy(75, 3.8, 1.05) == doctest::Approx(1.0));
    CHECK(top_heavy(50, 3.8, 1.05) == doctest::Approx(1.3).epsilon(0.02));
    CHECK(top_heavy(30, 3.8, 1.05) == doctest::Approx(1.6).epsilon(0.02));
    // Item 116: fumbles one per 400 / 130 / 70 / 40 touches, against a 75.
    CHECK(fumble_curve(75) == doctest::Approx(1.0));
    CHECK(fumble_curve(99) == doctest::Approx(130.0 / 400));
    CHECK(fumble_curve(30) == doctest::Approx(130.0 / 40));
}

TEST_CASE("#184 items 2, 3, 27: reach and release from the body")
{
    CHECK(jump_inches(99) == doctest::Approx(45));
    CHECK(jump_inches(75) == doctest::Approx(33));
    CHECK(jump_inches(-1) == doctest::Approx(33)); // unsent: 75
    BodyParams p;
    BodySize s;
    s.height = 75;
    s.arm = 33;
    s.arm_avg = 32.5;
    apply_body_size(p, s, 73, 100);
    CHECK(p.arm == doctest::Approx(33 * 0.0254));
    CHECK(p.arm_extra == doctest::Approx(0.5 * 0.0254));
    // Shoulder 0.82 x 75 = 61.5 in, + 33 in of arm: 94.5 in standing; a 75 jump timed fully adds 33 in.
    CHECK(standing_reach(p) / 0.0254 == doctest::Approx(94.5));
    CHECK(top_reach(p, 75, 1) / 0.0254 == doctest::Approx(127.5));
    CHECK(top_reach(p, 75, 0.5) < top_reach(p, 75, 1)); // a badly timed jump reaches part of it (item 28)
    // The release: 61.5 + 0.8 x 33 = 87.9 in.
    CHECK(release_height(p) / 0.0254 == doctest::Approx(87.9));
}

TEST_CASE("#184 group B: one speed scale, the 10-yard split, quickness and change of direction from the drills")
{
    // Item 10: the 40 and top speed.
    CHECK(forty_time(99) == doctest::Approx(4.22));
    CHECK(forty_time(75) == doctest::Approx(4.688));
    CHECK(top_speed_of(99) == doctest::Approx(10.0));
    CHECK(top_speed_of(75) == doctest::Approx(9.0).epsilon(0.01));
    CHECK(top_speed_of(50) == doctest::Approx(7.96).epsilon(0.01));
    // One scale: a lineman and a receiver with the same rating run the same top speed.
    LinemanRatings l = LinemanRatings::overall(75, 140);
    l.speed = 80;
    SkillRatings s;
    s.speed = 80;
    CHECK(body_params_from(l).sprint_speed == doctest::Approx(skill_params(s).sprint_speed));
    // Items 15, 17: x1 at 75, about x1.27 at 99, x0.80 at 50; unsent x1.
    CHECK(quickness_scale(75) == doctest::Approx(1.0).epsilon(0.01));
    CHECK(quickness_scale(99) == doctest::Approx(1.27).epsilon(0.01));
    CHECK(cod_scale_of(75) == doctest::Approx(1.0).epsilon(0.01));
    CHECK(cod_scale_of(-1) == 1);
    // Item 13: running free the push comes from acceleration; in a block, strength.
    LinemanRatings quick = l, slow = l;
    quick.acceleration = 95;
    slow.acceleration = 50;
    CHECK(body_params_from(quick).max_drive_force > body_params_from(slow).max_drive_force);
    CHECK(body_params_from(quick).contact_drive_force == body_params_from(slow).contact_drive_force);
}

TEST_CASE("#184 group F: one reaction lag, busts on a curve")
{
    // Item 33: 0.03 / 0.12 / 0.25 / 0.35 s at 99 / 75 / 50 / 30, in ticks (at least 1).
    CHECK(reaction_lag(99) == 2);
    CHECK(reaction_lag(75) == 7);
    CHECK(reaction_lag(50) == 15);
    CHECK(reaction_lag(30) == 21);
    CHECK(reaction_lag(-1) == 7); // unsent: 75
    // Item 48: 0.1 / 0.2 / 1 / 3% an assignment - continuous, never zero.
    CHECK(scheme_bust_odds(99) == doctest::Approx(0.001));
    CHECK(scheme_bust_odds(75) == doctest::Approx(0.002));
    CHECK(scheme_bust_odds(50) == doctest::Approx(0.01));
    CHECK(scheme_bust_odds(30) == doctest::Approx(0.03));
    CHECK(scheme_bust_odds(90) > 0);
}

TEST_CASE("#184 item 157: the release is one five-outcome contest; a better release wins more of them")
{
    // Cover 1: the corners press half the time. Count the outcomes against them by the receivers' release.
    auto tally = [](int release) {
        std::array<int, 6> n{};
        for (int i = 0; i < 300; ++i) {
            PassSetup s;
            s.play = i % 6;
            s.coverage = Coverage::Cover1;
            s.seed = 157000 + std::uint64_t(i);
            for (SkillRatings& r : s.receivers) r.release = release;
            const PassReport rep = PassPlay(s).run();
            for (int o : rep.release_outcome) ++n[std::size_t(o)];
        }
        return n;
    };
    const auto good = tally(99), poor = tally(30);
    const int pressed_g = good[1] + good[2] + good[3] + good[4] + good[5], pressed_p = poor[1] + poor[2] + poor[3] + poor[4] + poor[5];
    MESSAGE("release 99: beaten " << good[1] << " clean " << good[2] << " solid " << good[3] << " jammed " << good[4] << " rerouted " << good[5]
                                  << "; 30: " << poor[1] << " / " << poor[2] << " / " << poor[3] << " / " << poor[4] << " / " << poor[5]);
    REQUIRE(pressed_g > 100);
    REQUIRE(pressed_p > 100);
    // At 99, 29% get off free (beaten or clean) and 26% are held (jammed or rerouted); at 30, 1% and 77%.
    CHECK(double(good[1] + good[2]) / pressed_g > double(poor[1] + poor[2]) / pressed_p + 0.15);
    CHECK(double(poor[4] + poor[5]) / pressed_p > double(good[4] + good[5]) / pressed_g + 0.3);
}

TEST_CASE("#184 item 97: air drag - max-effort range by arm, and the flight solve still lands on its spot")
{
    // The farthest a ball carries (released at 1.9 m, caught at 1.3 m) at the arm's top speed.
    auto range_yd = [](Scalar mph) {
        Scalar best = 0;
        for (int deg = 20; deg <= 50; ++deg) {
            Ball b;
            b.state = BallState::InFlight;
            b.drag = kPassDrag;
            b.pos = {0, 0, kReleaseHeight};
            const Scalar v = mph * Scalar(0.44704), a = Scalar(deg) * Scalar(3.14159265358979) / 180;
            b.vel = {v * std::cos(a), 0, v * std::sin(a)};
            Vec3 at;
            Scalar t = 0;
            if (ball_arrival(b, kCatchHeight, at, t)) best = std::max(best, at.x / kMetresPerYard);
        }
        return best;
    };
    const Scalar r99 = range_yd(62), r75 = range_yd(56), r50 = range_yd(50), r30 = range_yd(45);
    MESSAGE("max-effort range: arm 99 " << r99 << " yd, 75 " << r75 << ", 50 " << r50 << ", 30 " << r30);
    CHECK(r99 == doctest::Approx(80).epsilon(0.04));
    CHECK(r75 == doctest::Approx(65).epsilon(0.04));
    CHECK(r50 == doctest::Approx(52).epsilon(0.04));
    CHECK(r30 == doctest::Approx(42).epsilon(0.05));
    // The solve with drag: the ball stepped tick by tick passes within 0.15 m of its target, and ball_arrival agrees.
    const Vec3 from{0, 0, kReleaseHeight}, to{yards(35), yards(8), kCatchHeight};
    const ThrowSolution sol = solve_throw(from, to, 25, ThrowType::Touch, kPassDrag);
    REQUIRE(sol.in_range);
    Ball b;
    b.state = BallState::InFlight;
    b.drag = kPassDrag;
    b.pos = from;
    b.vel = sol.velocity;
    Vec3 at;
    Scalar arrive = 0;
    REQUIRE(ball_arrival(b, kCatchHeight, at, arrive));
    CHECK(length(Vec2{at.x - to.x, at.y - to.y}) < Scalar(0.15));
    Scalar closest = 1e9;
    while (step_ball(b)) closest = std::min(closest, length(b.pos - to));
    CHECK(closest < Scalar(0.15));
}

TEST_CASE("#184 group H: under pressure he picks extend / away / eat it")
{
    // Behind a poor line: how often plays reach the pick (item 93), and the sacks, by pocket presence.
    auto tally = [](int pocket) {
        std::array<int, 4> pick{};
        int sacks = 0, grounding = 0;
        for (int i = 0; i < 240; ++i) {
            PassSetup s;
            s.full_line = true;
            s.play = i % 6;
            s.coverage = Coverage::Cover3;
            s.seed = 184930 + std::uint64_t(i);
            for (LinemanRatings& ol : s.line) ol = LinemanRatings::overall(40, 140);
            s.qb.pocket = pocket;
            const PassReport rep = PassPlay(s).run();
            ++pick[rep.pressure_pick];
            sacks += rep.outcome == PassOutcome::Sack;
            grounding += rep.grounding;
        }
        MESSAGE("pocket presence " << pocket << ": picks extend " << pick[1] << " away " << pick[2] << " eat " << pick[3] << "; sacks "
                                   << sacks << ", grounding " << grounding);
        return std::array<int, 3>{pick[1] + pick[2] + pick[3], sacks, grounding};
    };
    const auto good = tally(95), poor = tally(35);
    CHECK(good[0] + poor[0] > 0); // the pick is reached
    // The sacks by pocket presence (95 vs 35) are a final-tuning number (build log: "re-check at final tuning"), not a rule.
    MESSAGE("sacks: pocket presence 95 " << good[1] << ", 35 " << poor[1]);
}
