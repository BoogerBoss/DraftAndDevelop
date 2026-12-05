// Your return (Rob 2026-12-04; docs/rulebook.md section 24 "Your return"; docs/design/proposals/live-kick-returns.md):
// a human returner on kickoffs and punts, and a game taking a front end's live kick in place of its own.
#include <doctest/doctest.h>

#include <cmath>

#include "footballsim/ball.h"
#include "footballsim/game.h"
#include "footballsim/kickplay.h"

using namespace fsim;

namespace {

KickSetup kickoff_setup(std::uint64_t seed, bool deep)
{
    KickSetup s;
    s.type = KickType::Kickoff;
    s.seed = seed;
    s.deep = deep;
    return s;
}

KickSetup punt_setup(std::uint64_t seed)
{
    KickSetup s;
    s.type = KickType::Punt;
    s.seed = seed;
    s.spot = 70; // his own 30
    return s;
}

// A human who gets under the ball himself (the stick, not the AI), then does `after` with it.
Input chase_ball(const KickPlay& p, Input after)
{
    const Body& rb = p.world().body(p.returner());
    if (p.ball().state == BallState::Held) return after;
    Vec2 to{p.ball().pos.x, p.ball().pos.y};
    Vec3 at;
    Scalar left = 0;
    if (p.ball().state == BallState::InFlight && ball_arrival(p.ball(), kCatchHeight, at, left)) to = {at.x, at.y};
    const Vec2 d = to - rb.pos;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return Input::from_stick({Scalar(0.31), 0}); // (past the take-over, barely moving)
    const Scalar want = std::sqrt(2 * Scalar(4) * dist) / rb.params.sprint_speed;
    return Input::from_stick(d / dist * clamp(want, Scalar(0.31), Scalar(1)), kButtonSprint);
}

} // namespace

TEST_CASE("your return: no input leaves the returner to the AI, the same play exactly")
{
    for (std::uint64_t seed = 1; seed <= 6; ++seed) {
        for (int type = 0; type < 2; ++type) {
            const KickSetup s = type == 0 ? kickoff_setup(seed, false) : punt_setup(seed);
            KickPlay ai(s), you(s);
            const KickReport r = ai.run();
            const Input none;
            while (!you.over()) you.step(&none);
            CHECK(you.hash() == ai.hash());
            CHECK(you.report().result == r.result);
            CHECK(you.report().spot == r.spot);
            CHECK_FALSE(you.human_live());
        }
    }
    // Y held all the way does nothing on a kickoff.
    const KickSetup s = kickoff_setup(3, false);
    KickPlay ai(s), you(s);
    ai.run();
    const Input y = Input::from_stick({}, kButtonFourth);
    while (!you.over()) you.step(&y);
    CHECK(you.hash() == ai.hash());
}

TEST_CASE("your return: the stick takes the returner over")
{
    const KickSetup s = kickoff_setup(5, false);
    KickPlay ai(s), you(s);
    const Input across = Input::from_stick({0, 1}, kButtonSprint); // toward his left sideline
    for (int t = 0; t < 120; ++t) {
        ai.step();
        you.step(&across);
    }
    CHECK(you.human_live());
    const Scalar ai_y = ai.world().body(ai.returner()).pos.y, you_y = you.world().body(you.returner()).pos.y;
    CHECK(you_y > ai_y + 3); // 2 s of running across: well away from where the AI took him
}

TEST_CASE("your return replays exactly from its inputs")
{
    for (int type = 0; type < 2; ++type) {
        const KickSetup s = type == 0 ? kickoff_setup(11, false) : punt_setup(12);
        KickPlay a(s);
        std::vector<Input> inputs;
        while (!a.over()) {
            // Get under it, then upfield with a weave.
            const Scalar weave = Scalar(0.4) * std::sin(Scalar(inputs.size()) / 25);
            const Input in = chase_ball(a, Input::from_stick({1, weave}, kButtonSprint));
            inputs.push_back(in);
            a.step(&inputs.back());
        }
        CHECK(a.human_live());
        KickPlay b(s);
        for (const Input& in : inputs) b.step(&in);
        CHECK(b.over());
        CHECK(b.hash() == a.hash());
        CHECK(b.report().result == a.report().result);
        CHECK(b.report().spot == a.report().spot);
    }
}

TEST_CASE("your return: Y on a punt in the air calls a fair catch")
{
    int found = 0;
    for (std::uint64_t seed = 1; seed <= 60 && found < 3; ++seed) {
        const KickSetup s = punt_setup(seed);
        const KickReport r = KickPlay(s).run();
        if (r.result != KickResult::Returned && r.result != KickResult::ReturnTD) continue; // the AI ran it back
        ++found;
        KickPlay you(s);
        while (!you.over()) {
            // The AI gets him under it (the stick untouched); Y as soon as the ball is in the air.
            const Input in = Input::from_stick({}, you.ball().state == BallState::InFlight ? kButtonFourth : kButtonNone);
            you.step(&in);
        }
        CHECK(you.report().result == KickResult::FairCatch);
    }
    CHECK(found == 3);
}

TEST_CASE("your return: X in your end zone takes a knee, a touchback at the 35")
{
    int knelt = 0, ran = 0;
    for (std::uint64_t seed = 1; seed <= 40 && (knelt < 2 || ran < 2); ++seed) {
        const KickSetup s = kickoff_setup(seed, true); // aimed through the end zone
        KickPlay probe(s);
        while (!probe.over() && probe.ball().state != BallState::InFlight) probe.step();
        Vec3 at;
        Scalar left = 0;
        if (probe.ball().state != BallState::InFlight || !ball_arrival(probe.ball(), kCatchHeight, at, left) || at.x > -2 || at.x < -yards(8)) continue;
        // Catch it in the end zone: X there; or run it out.
        for (int out = 0; out < 2; ++out) {
            KickPlay you(s);
            bool caught_deep = false;
            while (!you.over()) {
                const Body& rb = you.world().body(you.returner());
                const bool held = you.ball().state == BallState::Held;
                caught_deep = caught_deep || (held && rb.pos.x < 0);
                const Input after = out ? Input::from_stick({1, 0}, kButtonSprint) : Input::from_stick({}, kButtonTertiary);
                const Input in = chase_ball(you, after);
                you.step(&in);
            }
            if (!caught_deep) continue;
            if (out == 0) {
                CHECK(you.report().result == KickResult::Touchback);
                CHECK(you.report().spot == doctest::Approx(35));
                ++knelt;
            } else {
                CHECK(you.report().result != KickResult::Touchback);
                ++ran;
            }
        }
    }
    CHECK(knelt >= 2);
    CHECK(ran >= 2);
}

TEST_CASE("a game takes a live kick: its own result changes nothing; a copy finds the same kicks")
{
    GameSetup gs;
    gs.seed = 77;
    Game a(gs);
    a.play_all();
    // Every kickoff and punt handed back as if played live, with the AI's own result: the same game.
    GameSetup live = gs;
    for (std::size_t i = 0; i < a.kicks().size(); ++i) {
        const KickRecord& k = a.kicks()[i];
        if (k.field_goal) continue;
        live.live_kicks.push_back({i, k.setup.seed, KickPlay(k.setup).run(), {}});
    }
    REQUIRE(live.live_kicks.size() > 4);
    Game b(live);
    b.play_all();
    CHECK(b.hash() == a.hash());
    CHECK(b.kicks().size() == a.kicks().size());
    for (const KickRecord& k : b.kicks()) CHECK(k.live == !k.field_goal);

    // A copy run ahead kicks exactly the kicks the real game then kicks.
    Game g(gs);
    for (int snap = 0; snap < 60 && !g.over(); ++snap) {
        Game ahead = g;
        ahead.play_next();
        g.play_next();
        REQUIRE(ahead.kicks().size() == g.kicks().size());
        for (std::size_t i = 0; i < g.kicks().size(); ++i) CHECK(ahead.kicks()[i].setup.seed == g.kicks()[i].setup.seed);
        CHECK(ahead.hash() == g.hash());
    }
}

TEST_CASE("a game takes a live kick: your return touchdown on the opening kickoff counts")
{
    GameSetup gs;
    gs.seed = 78;
    const Game first(gs);
    REQUIRE(!first.kicks().empty());
    const KickRecord& k0 = first.kicks()[0];
    const int receiving = 1 - k0.kicking;
    LiveKick td;
    td.index = 0;
    td.seed = k0.setup.seed;
    td.report.result = KickResult::ReturnTD;
    td.report.spot = 100;
    td.report.return_yards = 100;
    td.inputs = {Input::from_stick({1, 0}, kButtonSprint)};
    gs.live_kicks.push_back(td);
    const Game g(gs);
    CHECK(g.state().score[std::size_t(receiving)] >= 6);
    CHECK(g.kicks()[0].live);
    CHECK(g.kicks()[0].human.size() == 1);
    // A kick with the wrong seed isn't taken.
    GameSetup wrong = gs;
    wrong.live_kicks[0].seed ^= 1;
    const Game h(wrong);
    CHECK_FALSE(h.kicks()[0].live);
    CHECK(h.hash() == first.hash());
}
