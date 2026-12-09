// User defence (rulebook 38): a human drives one defender - autopilot until he touches the stick,
// B switches to the man nearest the ball (after a takeover delay), X dives, with the ball in the air Y picks, X swats
// and A hits the receiver (#112).
#include <doctest/doctest.h>

#include <set>

#include "footballsim/contact.h"
#include "footballsim/game.h"

using namespace fsim;

namespace {

// The first n snaps of a game, as the game would call them (pass plays and runs).
std::vector<PassSetup> snaps(std::uint64_t seed, int n)
{
    GameSetup gs;
    gs.seed = seed;
    Game g(gs);
    std::vector<PassSetup> out;
    for (int k = 0; k < n * 3 && int(out.size()) < n && !g.over(); ++k) {
        const PassSetup s = g.setup_for_next();
        if (g.over() || !g.pending()) break;
        out.push_back(s);
        PassPlay p(s);
        g.apply(p.run());
    }
    return out;
}

PassSetup first_pass(std::uint64_t seed)
{
    for (const PassSetup& s : snaps(seed, 40))
        if (s.run < 0) return s;
    FAIL("no pass call");
    return {};
}

} // namespace

TEST_CASE("a user defender nobody touches plays exactly as the AI would")
{
    int n = 0;
    for (const PassSetup& s : snaps(31, 25)) {
        PassPlay ai(s), user(s);
        user.control_defender(user.default_user_defender(), Scalar(0.3));
        const Input idle{};
        while (!ai.over()) {
            ai.step();
            user.step(nullptr, &idle);
        }
        CHECK(ai.report().yards == user.report().yards);
        CHECK(ai.report().outcome == user.report().outcome);
        CHECK(!user.user_live());
        ++n;
    }
    CHECK(n >= 20);
}

TEST_CASE("user defence replays exactly from the seed and the inputs")
{
    const PassSetup s = first_pass(5);
    auto play = [&](PassPlay& p) {
        p.control_defender(p.default_user_defender(), Scalar(0.25));
        for (int t = 0; !p.over() && t < 900; ++t) {
            std::uint16_t b = kButtonSprint;
            if (t == 20 || t == 90) b |= kButtonSecondary;   // switch
            if (t % 50 == 40) b |= kButtonTertiary;           // dive
            if (t % 30 == 15) b |= kButtonFourth;             // go for it
            const Input in = Input::from_stick(Vec2{-1, (t / 40) % 2 ? Scalar(0.5) : Scalar(-0.5)}, b);
            p.step(nullptr, &in);
        }
    };
    PassPlay a(s), b(s);
    play(a);
    play(b);
    CHECK(a.hash() == b.hash());
    CHECK(a.report().yards == b.report().yards);
}

TEST_CASE("the stick takes him over: he goes where it points, not to his job")
{
    const PassSetup s = first_pass(9);
    PassPlay ai(s), user(s);
    const BodyId me = user.default_user_defender();
    user.control_defender(me, 0);
    const Input across = Input::from_stick(Vec2{0, 1}, kButtonSprint); // straight to the offence's left
    const Scalar y0 = user.world().body(me).pos.y;
    for (int t = 0; t < 60 && !user.over() && !ai.over(); ++t) {
        ai.step();
        user.step(nullptr, &across);
    }
    CHECK(user.user_live());
    CHECK(user.user_defender() == me);
    CHECK(user.world().body(me).pos.y - y0 > Scalar(3)); // a second at a sprint: well over 3 m across
    CHECK(user.world().body(me).pos.y > ai.world().body(me).pos.y + Scalar(1));
}

TEST_CASE("B switches to the defender nearest the ball, and the takeover delay holds the stick off")
{
    const PassSetup s = first_pass(12);
    PassPlay p(s);
    // Start on the defender furthest from the ball, so the switch has somewhere to go.
    BodyId far = kNoBody;
    Scalar far_d = -1;
    for (BodyId id : p.defence_bodies()) {
        const Scalar d = length(p.world().body(id).pos - p.world().body(p.qb()).pos);
        if (d > far_d) {
            far_d = d;
            far = id;
        }
    }
    p.control_defender(far, Scalar(0.5)); // 30 ticks
    const Input idle{};
    for (int t = 0; t < 30; ++t) p.step(nullptr, &idle);
    REQUIRE(!p.over());
    const BodyId want = p.nearest_to_ball(far);
    const Input b = Input::from_stick(Vec2{-1, 0}, kButtonSecondary);
    p.step(nullptr, &b);
    CHECK(p.user_defender() == want);
    CHECK(p.user_defender() != far);
    CHECK(p.user_waiting());
    CHECK(!p.user_live());
    // Stick held through the delay: still his own man until it's over.
    const Input stick = Input::from_stick(Vec2{-1, 0}, kButtonSecondary);
    int waited = 0;
    while (p.user_waiting() && !p.over()) {
        p.step(nullptr, &stick);
        CHECK(!p.user_live());
        ++waited;
    }
    CHECK(waited >= 25);
    CHECK(waited <= 30);
    if (!p.over()) {
        p.step(nullptr, &stick);
        CHECK(p.user_live());
    }
}

TEST_CASE("with the delay off the switch takes him at once")
{
    const PassSetup s = first_pass(12);
    PassPlay p(s);
    p.control_defender(p.default_user_defender(), 0);
    const Input idle{};
    for (int t = 0; t < 30; ++t) p.step(nullptr, &idle);
    const Input b = Input::from_stick(Vec2{-1, 0}, kButtonSecondary);
    p.step(nullptr, &b);
    CHECK(!p.user_waiting());
    CHECK(p.user_live());
}

TEST_CASE("pre-snap picking: next in line visits all eleven; a direction finds the man that way")
{
    const PassSetup s = first_pass(3);
    PassPlay p(s);
    const std::vector<BodyId> all = p.defence_bodies();
    CHECK(all.size() == 11);
    std::set<BodyId> seen;
    BodyId at = p.default_user_defender();
    for (int k = 0; k < 11; ++k) {
        seen.insert(at);
        at = p.next_defender(at);
    }
    CHECK(seen.size() == 11);
    CHECK(at == p.default_user_defender()); // round the line and back
    CHECK(p.next_defender(p.next_defender(at), -1) == at);
    // The default is a back-seven man near the middle.
    CHECK(fsim::abs(p.world().body(p.default_user_defender()).pos.y) < yards(5));
    // Toward the line of scrimmage (-x) from the middle linebacker: a lineman, nearer the line.
    const BodyId mlb = p.default_user_defender();
    const BodyId down = p.defender_toward(mlb, {-1, 0});
    CHECK(down != mlb);
    CHECK(p.world().body(down).pos.x < p.world().body(mlb).pos.x);
    // No direction: stays.
    CHECK(p.defender_toward(mlb, {0, 0}) == mlb);
}

// Player capsules Part 4: the dive flies 0.5 s (from a stand at 3 m/s, about 1.5 m) the way he aims, plus the aim error;
// his hands reaching the carrier in flight, the tackle roll decides it; else he lands flat.
TEST_CASE("a dive in reach is a tackle attempt; out of reach he's on the ground")
{
    for (int far = 0; far < 2; ++far) {
        int grabbed = 0, downed = 0;
        for (std::uint64_t seed = 1; seed <= 200; ++seed) {
            World w(seed);
            const BodyId c = w.add_body(Side::Offense, BodyParams{}, {0, 0});
            const BodyId t = w.add_body(Side::Defense, BodyParams{}, {far ? Scalar(5) : Scalar(2), 0}, {-1, 0});
            ContactSystem cs(w, c, CarrierRatings{}, {{t, TacklerRatings{}}}, Scalar(100));
            cs.dive(t);
            bool got = false;
            for (int i = 0; i < 60 && !got; ++i) {
                w.step(std::vector<BodyInput>{});
                cs.after_step();
                got = cs.gripping(t);
            }
            grabbed += got;
            downed += w.body(t).is_down();
            CHECK(got != w.body(t).is_down()); // missed: laid out
        }
        if (far) {
            CHECK(grabbed == 0);
            CHECK(downed == 200);
        } else {
            CHECK(grabbed > 50); // a lunge from 1.2 m out: it misses sometimes, but not often
            CHECK(downed > 0); // (Part 4: the dive's extra 5% miss is gone - the aim error replaces it; a standing target: about 1.5%)
        }
    }
}

namespace {

struct BallTally {
    int plays = 0, ints = 0, pbus = 0, hits = 0, downed = 0, whiffs = 0, lunges = 0;
};

// On every pass: the moment it's in the air, the human takes the defender nearest the landing spot and runs him at it,
// tapping `button` every 0.2 s (a press stays good for 0.5 s; 0: never). `hp`: every defender's hit power (-1 as is).
BallTally ball_buttons(std::uint16_t button, int hp = -1, int seeds = 40)
{
    BallTally t;
    for (std::uint64_t seed = 1; seed <= std::uint64_t(seeds); ++seed) {
        for (PassSetup s : snaps(seed * 101, 40)) {
            if (s.run >= 0) continue;
            if (hp >= 0)
                for (SkillRatings& d : s.defenders) d.hit_power = hp;
            PassPlay p(s);
            bool on = false, was_down = false;
            int pressed_at = -1;
            while (!p.over()) {
                if (!on && p.phase() == PlayPhase::BallInAir) {
                    p.control_defender(p.nearest_to_ball(kNoBody), 0);
                    on = true;
                    ++t.plays;
                }
                if (!on) {
                    p.step();
                    continue;
                }
                const bool air = p.phase() == PlayPhase::BallInAir;
                const Vec3 tg = p.ball_target();
                const Body& me = p.world().body(p.user_defender());
                const Vec2 to = Vec2{tg.x, tg.y} - me.pos;
                std::uint16_t b = kButtonSprint;
                ++pressed_at;
                if (air && button && pressed_at % 12 == 1) b |= button; // (only while it's in the air: X is a dive after)
                const Input in = Input::from_stick(length(to) > Scalar(0.3) ? normalized_or(to, {}) : Vec2{}, b);
                p.step(nullptr, &in);
                if (air && p.world().body(p.user_defender()).is_down()) was_down = true;
            }
            if (!on) continue;
            const PassReport& r = p.report();
            int me = -1;
            for (int i = 0; i < 7; ++i)
                if (p.defender(i) == p.user_defender()) me = i;
            if (me < 0) continue;
            t.ints += r.outcome == PassOutcome::Interception && r.intercepted_by == me;
            t.pbus += r.broken_up && r.pbu_by == me && r.hit_loose_by < 0;
            t.hits += r.hit_loose_by == me;
            t.downed += was_down;
            t.whiffs += r.user_hit_missed == 1;
            t.lunges += r.user_hit_missed == 2;
        }
    }
    return t;
}

} // namespace

TEST_CASE("the ball buttons: X swats (never picks), Y picks more than the AI, A hits the receiver" * doctest::test_suite("slow"))
{
    const BallTally none = ball_buttons(0), y = ball_buttons(kButtonFourth), x = ball_buttons(kButtonTertiary), a = ball_buttons(kButtonPrimary);
    MESSAGE("plays " << none.plays << "; picks none " << none.ints << " Y " << y.ints << " X " << x.ints << " A " << a.ints << "; breakups none "
                     << none.pbus << " Y " << y.pbus << " X " << x.pbus << " A " << a.pbus << "; knocked loose by A " << a.hits << " (whiffs "
                     << a.whiffs << ", lunges " << a.lunges << ")");
    CHECK(none.plays > 150);
    CHECK(y.ints > none.ints);
    CHECK(x.ints == 0);
    CHECK(x.pbus > y.pbus);
    CHECK(x.downed <= none.downed + 3); // with the ball in the air X is the swat, not a dive (down only if knocked down, as without it)
    // A plays the man: never the ball (no pick, no swat), it comes loose by the hit.
    CHECK(a.ints == 0);
    CHECK(a.pbus == 0);
    CHECK(a.hits > 0);
    CHECK(a.whiffs > 0); // in reach and it held: he's still on his feet
}

TEST_CASE("#112 your hit is the jolt (#184 item 144), not hit power; a lunge from out of reach puts you on the ground" * doctest::test_suite("slow"))
{
    const BallTally soft = ball_buttons(kButtonPrimary, 40), heavy = ball_buttons(kButtonPrimary, 99);
    MESSAGE("knocked loose: hit power 40 " << soft.hits << ", 99 " << heavy.hits << " (of " << soft.plays << " plays); lunges " << soft.lunges
                                           << " / " << heavy.lunges);
    // #184 item 144: the knock-loose is the jolt (closing speed and mass) against catch in traffic; hit power alone moves
    // nothing (was: 99 knocks more loose than 40).
    CHECK(std::abs(heavy.hits - soft.hits) <= 3);
    CHECK(soft.lunges + heavy.lunges > 0);
}
