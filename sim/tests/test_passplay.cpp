#include <doctest/doctest.h>

#include "footballsim/ball.h"
#include "footballsim/passplay.h"
#include "footballsim/physics.h"
#include "play_ids.h"

using namespace fsim;

namespace {

// Fly a throw tick by tick; return the closest the ball came to `target`.
Scalar closest_approach(Vec3 from, Vec3 vel, Vec3 target)
{
    Ball b;
    b.state = BallState::InFlight;
    b.pos = from;
    b.vel = vel;
    Scalar best = length(b.pos - target);
    while (step_ball(b)) best = min(best, length(b.pos - target));
    return best;
}

struct PassStats {
    int attempts = 0, completions = 0, interceptions = 0, sacks = 0;
    double yards = 0;
};

PassStats play_many(int reps, int receiver_rating, int defender_rating, int accuracy = 80)
{
    PassStats s;
    int n = 0;
    for (int i = 0; i < reps; ++i) {
        PassSetup setup;
        setup.play = i % static_cast<int>(playbook().size());
        setup.coverage = static_cast<Coverage>((i / static_cast<int>(playbook().size())) % kCoverageCount);
        setup.qb.accuracy = accuracy;
        for (auto& r : setup.receivers) r = SkillRatings{receiver_rating, receiver_rating, receiver_rating, receiver_rating, receiver_rating, 92};
        for (auto& d : setup.defenders) d = SkillRatings{defender_rating, defender_rating, defender_rating, defender_rating, defender_rating, 92};
        setup.seed = 100 + static_cast<std::uint64_t>(n++);
        const PassReport r = PassPlay(setup).run();
        if (r.outcome == PassOutcome::Sack) {
            ++s.sacks;
            continue;
        }
        ++s.attempts;
        if (r.outcome == PassOutcome::Complete) {
            ++s.completions;
            s.yards += r.yards;
        }
        if (r.outcome == PassOutcome::Interception) ++s.interceptions;
    }
    return s;
}

} // namespace

TEST_CASE("a thrown ball falls under gravity and lands")
{
    Ball b;
    b.state = BallState::InFlight;
    b.pos = {0, 0, 2};
    b.vel = {10, 0, 5};
    int ticks = 0;
    while (step_ball(b)) ++ticks;
    CHECK(b.pos.z == 0);
    CHECK(ticks > 60);  // about 1.3 s of flight
    CHECK(ticks < 100);
}

TEST_CASE("the throw solver hits its target, and predicts the arrival")
{
    const Vec3 from{0, 0, kReleaseHeight};
    const Vec3 to{25, 8, kCatchHeight};
    const ThrowSolution bullet = solve_throw(from, to, 24, ThrowType::Bullet);
    const ThrowSolution touch = solve_throw(from, to, 24, ThrowType::Touch);
    const ThrowSolution lob = solve_throw(from, to, 24, ThrowType::Lob);
    REQUIRE(bullet.in_range);
    REQUIRE(touch.in_range);
    REQUIRE(lob.in_range);
    CHECK(length(bullet.velocity) <= doctest::Approx(24).epsilon(0.01));
    CHECK(bullet.time < touch.time); // touch hangs a bit longer...
    CHECK(touch.time < lob.time);    // ...the lob longest
    CHECK(bullet.velocity.z < touch.velocity.z);
    CHECK(touch.velocity.z < lob.velocity.z);
    CHECK(closest_approach(from, bullet.velocity, to) < 0.2);
    CHECK(closest_approach(from, touch.velocity, to) < 0.2);
    CHECK(closest_approach(from, lob.velocity, to) < 0.2);

    Ball b;
    b.state = BallState::InFlight;
    b.pos = from;
    b.vel = bullet.velocity;
    Vec3 at;
    Scalar t = 0;
    REQUIRE(ball_arrival(b, kCatchHeight, at, t));
    CHECK(t == doctest::Approx(bullet.time).epsilon(0.02));
    CHECK(length(at - to) < 0.2);
}

TEST_CASE("throws beyond the arm are flagged and fall short")
{
    const Vec3 from{0, 0, kReleaseHeight};
    const Vec3 to{80, 0, kCatchHeight};
    const ThrowSolution sol = solve_throw(from, to, 20, ThrowType::Bullet);
    CHECK_FALSE(sol.in_range);
    Ball b;
    b.state = BallState::InFlight;
    b.pos = from;
    b.vel = sol.velocity;
    while (step_ball(b)) {}
    CHECK(b.pos.x < 60);
}

TEST_CASE("a pass play is deterministic")
{
    PassSetup s;
    s.seed = 9;
    PassPlay a(s), b(s);
    while (!a.over()) {
        a.step();
        b.step();
        REQUIRE(a.hash() == b.hash());
    }
    CHECK(a.report().outcome == b.report().outcome);
}

TEST_CASE("every play ends with an outcome")
{
    for (int c = 0; c < static_cast<int>(playbook().size()); ++c) {
        for (int cov = 0; cov < 3; ++cov) {
            PassSetup s;
            s.play = c;
            s.coverage = static_cast<Coverage>(cov);
            s.seed = static_cast<std::uint64_t>(c * 10 + cov);
            const PassReport r = PassPlay(s).run();
            CHECK(r.outcome != PassOutcome::InProgress);
            CHECK(r.end_time <= 15.5);
        }
    }
}

TEST_CASE("a QB who never throws gets sacked when the clock runs out")
{
    PassSetup s;
    PassPlay p(s);
    const Input hold;
    while (!p.over()) p.step(&hold);
    CHECK(p.report().outcome == PassOutcome::Sack);
    CHECK(p.report().end_time == doctest::Approx(s.pass_clock).epsilon(0.02));
}

TEST_CASE("your QB takes the play's drop on his own until you push the stick (rulebook 38, Your drop)")
{
    PassSetup s;
    s.full_line = true;
    s.play = play_id("smash");
    const Drop dr = PassPlay(s).pass_concept().drop;
    const Scalar set = -yards(drop_depth(dr) + drop_carry(dr));
    {
        PassPlay p(s);
        const Input hands_off;
        while (p.world().time() < Scalar(2.0) && p.phase() == PlayPhase::Dropback) p.step(&hands_off);
        const Vec2 q = p.world().body(p.qb()).pos;
        CHECK(q.x == doctest::Approx(set).epsilon(0.1)); // at his set depth...
        CHECK(q.y * q.y < Scalar(0.25));
        CHECK(length(p.world().body(p.qb()).vel) < Scalar(0.6)); // ...and standing there
    }
    {
        PassPlay p(s);
        const Input hands_off, right = Input::from_stick({0, 1});
        while (p.world().time() < Scalar(0.5)) p.step(&hands_off);
        while (p.world().time() < Scalar(1.6) && p.phase() == PlayPhase::Dropback) p.step(&right);
        const Vec2 q = p.world().body(p.qb()).pos;
        CHECK(q.y > Scalar(2.0));            // the stick took him over...
        CHECK(q.x > set + Scalar(1.0));      // ...short of the drop he'd have finished
    }
}

TEST_CASE("tapping a receiver's button throws to him")
{
    PassSetup s;
    s.play = play_id("smash"); // smash: A runs a hitch
    PassPlay p(s);
    const Input wait;
    while (p.world().time() < 1.2) p.step(&wait);
    const Input tap = Input::from_stick({}, kReceiverButtons[0]);
    p.step(&tap);
    CHECK(p.throwing()); // the throwing motion has started...
    for (int i = 0; i < 15; ++i) p.step(&wait);
    CHECK(p.report().target == 0); // ...and a quarter second later the ball is out
    CHECK(p.ball().state == BallState::InFlight);
    while (!p.over()) p.step(&wait);
    CHECK(p.report().outcome != PassOutcome::Sack);
}

TEST_CASE("a QB who runs past the line is a scramble, not a sack")
{
    int scrambles = 0, sacks = 0;
    double yards = 0;
    for (int i = 0; i < 20; ++i) {
        PassSetup s;
        s.full_line = true;
        s.seed = 51000 + std::uint64_t(i);
        PassPlay p(s);
        // Wait for the drop, then take off up the left side, sprinting.
        const Input wait{}, go = Input::from_stick({0.6, 0.8}, kButtonSprint);
        for (int t = 0; t < 900 && !p.over(); ++t) p.step(t < 60 ? &wait : &go);
        const PassReport& r = p.report();
        if (r.scramble) {
            ++scrambles;
            yards += r.yards;
            CHECK(r.outcome == PassOutcome::Run);
        }
        if (r.outcome == PassOutcome::Sack) ++sacks;
    }
    MESSAGE("scrambles " << scrambles << "/20, sacks " << sacks << ", yards per scramble " << (scrambles ? yards / scrambles : 0));
    CHECK(scrambles > 0);
}

TEST_CASE("the button that snaps the ball doesn't throw it: only a fresh press does")
{
    PassSetup s;
    s.full_line = true;
    PassPlay p(s);
    const Input held = Input::from_stick({}, kButtonPrimary); // A held from the snap
    for (int i = 0; i < 60 && !p.over(); ++i) p.step(&held);
    CHECK(p.phase() == PlayPhase::Dropback); // still holding the ball
    const Input none{};
    p.step(&none);
    p.step(&held); // let go, press again: now it's a throw
    for (int i = 0; i < 30 && p.phase() == PlayPhase::Dropback && !p.over(); ++i) p.step(&none);
    CHECK(p.report().target == 0);
}

TEST_CASE("passing numbers are in a sane range, and ratings matter")
{
    const PassStats avg = play_many(360, 75, 75);
    const double comp = double(avg.completions) / avg.attempts;
    MESSAGE("completion " << comp * 100 << "%  ypa " << avg.yards / avg.attempts << "  int "
                          << 100.0 * avg.interceptions / avg.attempts << "%  sacks " << avg.sacks);
    CHECK(comp > 0.4);
    CHECK(comp < 0.85);
    CHECK(avg.interceptions < avg.attempts / 10);

    const PassStats good_o = play_many(240, 90, 60);
    const PassStats good_d = play_many(240, 60, 90);
    // The QB adapts (he waits for a window against good coverage), so judge by yards per attempt.
    MESSAGE("ypa: good offense " << good_o.yards / good_o.attempts << ", good defense " << good_d.yards / good_d.attempts);
    CHECK(good_o.yards / good_o.attempts > good_d.yards / good_d.attempts);

    const PassStats sharp = play_many(480, 75, 75, 99);
    const PassStats wild = play_many(480, 75, 75, 20);
    CHECK(double(sharp.completions) / sharp.attempts > double(wild.completions) / wild.attempts);
}
