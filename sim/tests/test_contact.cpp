#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "footballsim/tackledrill.h"
#include "play_ids.h"

using namespace fsim;

namespace {

struct Totals {
    int reps = 0, attempts = 0, misses = 0, broken = 0, downs = 0, fumbles = 0;
    double yac = 0;
};

Totals run_many(int reps, TackleDrillSetup base, std::uint64_t seed0 = 1)
{
    Totals t;
    for (int i = 0; i < reps; ++i) {
        base.seed = seed0 + static_cast<std::uint64_t>(i);
        const TackleReport r = TackleDrill(base).run();
        ++t.reps;
        t.attempts += r.contact.attempts;
        t.misses += r.contact.misses;
        t.broken += r.contact.broken;
        t.downs += r.outcome == TackleOutcome::Down ? 1 : 0;
        t.fumbles += r.contact.fumbled ? 1 : 0;
        t.yac += r.yards_after_contact;
    }
    return t;
}

} // namespace

TEST_CASE("a tackling rep is deterministic")
{
    TackleDrillSetup s;
    s.tacklers.assign(2, TacklerRatings{});
    s.seed = 77;
    TackleDrill a(s), b(s);
    while (!a.over()) {
        a.step();
        b.step();
        REQUIRE(a.hash() == b.hash());
    }
    CHECK(a.report().outcome == b.report().outcome);
}

TEST_CASE("every tackling rep ends")
{
    for (int layout = 0; layout < 3; ++layout) {
        for (int n = 1; n <= 3; ++n) {
            TackleDrillSetup s;
            s.layout = static_cast<TackleLayout>(layout);
            s.tacklers.assign(std::size_t(n), TacklerRatings{});
            s.seed = static_cast<std::uint64_t>(layout * 10 + n);
            const TackleReport r = TackleDrill(s).run();
            CHECK(r.outcome != TackleOutcome::InProgress);
            CHECK(r.end_time <= s.time_limit + 0.05);
        }
    }
}

TEST_CASE("a solid wrap brings the carrier down; better tacklers miss and get shed less")
{
    TackleDrillSetup s;
    s.tacklers.assign(1, TacklerRatings{90, 90, 90});
    const Totals good = run_many(200, s);
    s.tacklers.assign(1, TacklerRatings{50, 50, 50});
    const Totals poor = run_many(200, s);
    CHECK(good.downs > poor.downs);
    CHECK(double(good.misses + good.broken) / good.attempts < double(poor.misses + poor.broken) / poor.attempts);
    CHECK(good.downs > good.reps / 2);
}

TEST_CASE("three tacklers get him down far more often than one")
{
    TackleDrillSetup s;
    s.tacklers.assign(1, TacklerRatings{});
    const Totals one = run_many(150, s);
    s.tacklers.assign(3, TacklerRatings{});
    const Totals three = run_many(150, s);
    CHECK(three.downs > one.downs);
}

TEST_CASE("a human ball carrier jogs unless he holds sprint")
{
    auto speed = [](bool sprint) {
        TackleDrill d(TackleDrillSetup{});
        const Input in = Input::from_stick({1, 0}, sprint ? kButtonSprint : kButtonNone);
        double top = 0;
        for (int i = 0; i < 90 && !d.over(); ++i) {
            d.step(&in);
            top = std::max(top, double(length(d.world().body(d.carrier()).vel)));
        }
        return top;
    };
    const double jog = speed(false), run = speed(true);
    MESSAGE("carrier top speed: jogging " << jog << " m/s, sprinting " << run << " m/s");
    CHECK(run > jog + 0.8);
}

TEST_CASE("a well-timed juke makes the tackler miss more")
{
    // Human carrier: run straight at one head-on tackler, juke (right stick left) when he's close, or not.
    auto misses = [](bool juke) {
        int m = 0, a = 0;
        for (std::uint64_t seed = 1; seed <= 200; ++seed) {
            TackleDrillSetup s;
            s.seed = seed;
            s.tacklers.assign(1, TacklerRatings{});
            TackleDrill d(s);
            bool done = false;
            while (!d.over()) {
                const Body& c = d.world().body(d.carrier());
                const Body& t = d.world().body(1);
                std::uint16_t buttons = kButtonSprint;
                if (juke && !done && length(t.pos - c.pos) < 2.6) {
                    buttons |= kButtonJukeLeft;
                    done = true;
                }
                const Input in = Input::from_stick({1, 0}, buttons);
                d.step(&in);
            }
            m += d.report().contact.misses;
            a += d.report().contact.attempts;
        }
        return double(m) / (a ? a : 1);
    };
    const double with = misses(true);
    const double without = misses(false);
    MESSAGE("miss rate with juke " << with << ", without " << without);
    CHECK(with > without);
}

TEST_CASE("down by contact: a dive in the open isn't down until a defender touches him")
{
    // Nobody near: he lands, lies there untouched, gets up and runs it in.
    {
        TackleDrillSetup s;
        s.tacklers.clear();
        s.goal_yards = 15;
        TackleDrill d(s);
        const Input run = Input::from_stick({1, 0}, kButtonSprint);
        for (int i = 0; i < 30; ++i) d.step(&run);
        const Input dive = Input::from_stick({1, 0}, kButtonSprint | kButtonTertiary); // X: dive
        d.step(&dive);
        bool lay = false;
        for (int i = 0; i < 600 && !d.over(); ++i) {
            d.step(&run);
            lay = lay || d.contact().grounded();
        }
        CHECK(lay);
        CHECK(d.report().outcome == TackleOutcome::Touchdown);
    }
    // One tackler coming: he dives well short of him, lands untouched, and is down where the tackler touches him
    // on the ground - at the spot he landed, the tackler credited.
    {
        TackleDrillSetup s;
        s.tacklers.assign(1, TacklerRatings{});
        TackleDrill d(s);
        const Input run = Input::from_stick({1, 0}, kButtonSprint);
        for (int i = 0; i < 20; ++i) d.step(&run);
        const Input dive = Input::from_stick({1, 0}, kButtonSprint | kButtonTertiary);
        d.step(&dive);
        Scalar landed = -1;
        const Input still{};
        for (int i = 0; i < 200 && !d.over(); ++i) {
            d.step(&still);
            if (landed < 0 && d.contact().grounded()) {
                landed = d.world().body(d.carrier()).pos.x;
                CHECK_FALSE(d.over());
            }
        }
        REQUIRE(landed > 0);
        CHECK(d.report().outcome == TackleOutcome::Down);
        CHECK(d.contact().stats().tackle_by != kNoBody);
        CHECK(fsim::abs(d.report().yards * kMetresPerYard - landed) < Scalar(0.35)); // (where he lies, give or take the ball's reach)
    }
}

TEST_CASE("down by contact: diving into a tackler he's down where he lands")
{
    int at_landing = 0, dives = 0;
    for (std::uint64_t seed = 1; seed <= 20; ++seed) {
        TackleDrillSetup s;
        s.seed = seed;
        s.tacklers.assign(1, TacklerRatings{});
        TackleDrill d(s);
        const Input run = Input::from_stick({1, 0}, kButtonSprint);
        const Input dive = Input::from_stick({1, 0}, kButtonSprint | kButtonTertiary);
        bool dove = false, grounded = false;
        for (int i = 0; i < 600 && !d.over(); ++i) {
            const Vec2 c = d.world().body(d.carrier()).pos, t = d.world().body(BodyId(1)).pos;
            const bool go = !dove && length(t - c) < Scalar(1.8);
            d.step(go ? &dive : &run);
            dove = dove || go;
            grounded = grounded || d.contact().grounded();
        }
        if (!dove) continue;
        ++dives;
        at_landing += d.report().outcome == TackleOutcome::Down && !grounded;
    }
    MESSAGE("dives into the tackler " << dives << ", down where he landed " << at_landing);
    REQUIRE(dives >= 15);
    CHECK(at_landing >= dives * 3 / 4);
}

TEST_CASE("down by contact replays the same")
{
    auto play = [] {
        TackleDrillSetup s;
        s.tacklers.assign(2, TacklerRatings{});
        TackleDrill d(s);
        const Input run = Input::from_stick({1, 0}, kButtonSprint);
        const Input dive = Input::from_stick({1, 0}, kButtonSprint | kButtonTertiary);
        for (int i = 0; i < 600 && !d.over(); ++i) d.step(i == 25 ? &dive : &run);
        return d.hash();
    };
    CHECK(play() == play());
}

TEST_CASE("ball security matters for fumbles")
{
    TackleDrillSetup s;
    s.tacklers.assign(3, TacklerRatings{80, 80, 99});
    s.carrier.ball_security = 99;
    const Totals sure = run_many(400, s);
    s.carrier.ball_security = 10;
    const Totals loose = run_many(400, s);
    CHECK(loose.fumbles > sure.fumbles);
}

TEST_CASE("completed passes in 7-on-7 now end in tackles")
{
    int completes = 0, tackled = 0;
    for (int i = 0; i < 60; ++i) {
        PassSetup s;
        s.play = play_of({"four_verticals", "slant_flat", "smash", "dagger", "curl_flat", "mesh"}, i);
        s.coverage = static_cast<Coverage>((i / 6) % kCoverageCount);
        s.seed = 300 + static_cast<std::uint64_t>(i);
        const PassReport r = PassPlay(s).run();
        if (r.outcome != PassOutcome::Complete || r.touchdown) continue;
        ++completes;
        if (r.tackling.attempts > 0) ++tackled;
    }
    CHECK(completes > 10);
    // Most catches end in a tackle. (Known open issue: too many long catch-and-runs where no
    // one gets a hand on him - deep safety angles and pursuit need work; see docs/tuning-eleven.txt.)
    CHECK(tackled > completes / 2);
}

// Hustle (Rob 2026-11-20; rulebook section 2): a defender behind a play going away from him keeps
// sprinting for 0.2 + 2.5 x hustle^2 s, then eases off.
TEST_CASE("hustle: a low-effort chaser eases off a carrier running away from him; a high-effort one keeps sprinting")
{
    auto gap_after = [](int hustle) {
        World w(5);
        const BodyId carrier = w.add_body(Side::Offense, skill_params(SkillRatings{}), {0, 0}, {1, 0});
        const BodyId chaser = w.add_body(Side::Defense, skill_params(SkillRatings{}), {-8, 0}, {1, 0});
        TacklerRatings tr;
        tr.hustle = hustle;
        ContactSystem cs(w, carrier, CarrierRatings{}, {{chaser, tr}}, 200);
        for (int t = 0; t < 180; ++t) { // 3 s, the carrier straight downfield
            std::vector<BodyInput> in;
            in.push_back({carrier, cs.carrier_input(nullptr, {1, 0})});
            cs.tackler_inputs(in);
            w.step(in);
            cs.after_step();
        }
        return length(w.body(carrier).pos - w.body(chaser).pos);
    };
    const Scalar loafer = gap_after(20), motor = gap_after(99);
    MESSAGE("gap after 3 s chasing from 8 m behind: hustle 20 " << loafer << " m, 99 " << motor << " m");
    CHECK(loafer > motor + 3);
}

// Animation step 3 (docs/handoffs/animation-review.md): the juke under way says which situation it was picked for,
// so the hurdle can be shown as a jump. A read-out only: the same juke_rating the sim reads.
TEST_CASE("the juke under way reports its kind: over a tackler going low, the hurdle")
{
    auto kind_of = [](int willingness, Vec2 tackler_at, Vec2 tackler_facing, Scalar speed) {
        World w(9);
        const BodyId carrier = w.add_body(Side::Offense, skill_params(SkillRatings{}), {0, 0}, {1, 0});
        const BodyId tackler = w.add_body(Side::Defense, skill_params(SkillRatings{}), tackler_at, tackler_facing);
        w.set_velocity(carrier, {speed, 0});
        TacklerRatings tr;
        tr.willingness = willingness;
        ContactSystem cs(w, carrier, CarrierRatings{}, {{tackler, tr}}, 200);
        for (int t = 0; t < 3; ++t) {
            Input in = Input::from_stick({1, 0}, t == 2 ? kButtonJukeLeft : kButtonNone);
            std::vector<BodyInput> frame;
            frame.push_back({carrier, cs.carrier_input(&in, {1, 0})});
            w.step(frame);
            cs.after_step();
        }
        REQUIRE(cs.move() == CarrierMove::Juke);
        return cs.juke_kind();
    };
    CHECK(kind_of(10, {4, 0}, {-1, 0}, 7) == JukeKind::Hurdle);
    CHECK(kind_of(80, {4, 0}, {-1, 0}, 7) == JukeKind::DeadLeg);
    CHECK(kind_of(80, {4, 0}, {-1, 0}, 2) == JukeKind::JumpCut);
    CHECK(kind_of(80, {-2, 3}, {1, 0}, 7) == JukeKind::StopGo);
}

// Falling with the hit (rulebook 18): every tackled carrier of an AI game goes down the way the pile was moving - mostly
// on downfield, some driven back, some knocked sideways; never the dead stop he used to show.
TEST_CASE("tackled carriers fall with the hit's momentum")
{
    int tackled = 0, forward = 0, back = 0, sideways = 0, still = 0;
    GameSetup gs;
    gs.seed = 21;
    Game g(gs);
    while (!g.over()) {
        const PassSetup s = g.setup_for_next();
        if (!g.pending()) continue;
        PassPlay p(s);
        while (!p.over()) p.step();
        const PassReport& r = p.report();
        if ((r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Run) && !r.touchdown && !r.out_of_bounds && !r.slid && !r.fumbled
            && p.carrier() != kNoBody && p.world().body(p.carrier()).is_down()) {
            const Vec2 v = p.world().body(p.carrier()).fall_vel;
            ++tackled;
            forward += v.x > Scalar(0.5);
            back += v.x < Scalar(-0.3);
            sideways += (v.y > Scalar(1) || v.y < Scalar(-1));
            still += length(v) < Scalar(0.1);
        }
        g.apply(r);
    }
    MESSAGE("tackled " << tackled << ": falling forward " << forward << ", driven back " << back << ", knocked sideways " << sideways << ", dead stop " << still);
    REQUIRE(tackled > 60);
    CHECK(forward > tackled / 3);
    CHECK(back > 0);
    CHECK(sideways > 0);
    CHECK(still < tackled / 10);
}

// The hit drives the pile (rulebook 18): a hard hitter head-on knocks the carrier back - the pile at the fall goes
// backward more often, and faster, than off a soft one; and a carrier driven back keeps his forward progress.
TEST_CASE("the hit drives the pile; a carrier driven back keeps his forward progress")
{
    auto drill = [](int hit_power, TackleLayout layout) {
        struct Out {
            int down = 0, back = 0, across = 0, given_back = 0;
            double vx = 0;
        } o;
        for (std::uint64_t seed = 1; seed <= 200; ++seed) {
            TackleDrillSetup s;
            s.seed = seed;
            s.layout = layout;
            if (layout != TackleLayout::HeadOn) s.tacklers.resize(2); // (one from an angle never gets there)
            for (TacklerRatings& t : s.tacklers) t.hit_power = hit_power;
            TackleDrill d(s);
            while (!d.over()) d.step();
            if (d.report().outcome != TackleOutcome::Down || d.report().contact.wraps == 0) continue;
            const Vec2 v = d.world().body(d.carrier()).fall_vel;
            ++o.down;
            o.vx += v.x;
            o.back += v.x < Scalar(-0.3);
            o.across += v.y > Scalar(0.8) || v.y < Scalar(-0.8);
            if (d.contact().stats().driven_back > 0) {
                ++o.given_back;
                CHECK(d.contact().stats().fall >= d.contact().stats().driven_back); // the spot is at least his progress
            }
        }
        if (o.down) o.vx /= o.down;
        return o;
    };
    const auto soft = drill(10, TackleLayout::HeadOn), hard = drill(99, TackleLayout::HeadOn), angle = drill(75, TackleLayout::Angle);
    MESSAGE("head-on wraps, hit power 10: " << soft.down << " down, driven back " << soft.back << ", mean fall speed downfield " << soft.vx
                                            << "; hit power 99: " << hard.down << " down, driven back " << hard.back << ", " << hard.vx
                                            << "; from an angle: " << angle.down << " down, knocked across " << angle.across
                                            << "; forward progress given back " << soft.given_back + hard.given_back + angle.given_back);
    REQUIRE(soft.down > 40);
    REQUIRE(hard.down > 40);
    CHECK(hard.vx < soft.vx - 0.2);
    CHECK(double(hard.back) / hard.down > double(soft.back) / soft.down);
    CHECK(angle.across > angle.down / 4);
    CHECK(soft.given_back + hard.given_back + angle.given_back > 0);
}
