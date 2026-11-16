#include <doctest/doctest.h>

#include <cstdint>
#include <vector>

#include "footballsim/world.h"

using namespace fsim;

namespace {

// A replay is seed + per-tick inputs. Build a 22-body world, feed it scripted "random" stick
// and button inputs (from a separate generator, as a human would), and return the final hash.
struct RunOptions {
    std::uint64_t world_seed = 2026;
    std::uint64_t input_seed = 7;
    int ticks = 10 * kTicksPerSecond;
    int tweak_tick = -1; // if >= 0, nudge one input on this tick
};

std::vector<std::vector<BodyInput>> make_inputs(const RunOptions& o, int bodies)
{
    Pcg32 script(o.input_seed);
    std::vector<std::vector<BodyInput>> frames(static_cast<std::size_t>(o.ticks));
    for (int t = 0; t < o.ticks; ++t) {
        auto& frame = frames[static_cast<std::size_t>(t)];
        for (int b = 0; b < bodies; ++b) {
            const Vec2 stick{script.next_range(-1, 1), script.next_range(-1, 1)};
            const auto buttons = static_cast<std::uint16_t>(script.next_below(16));
            frame.push_back({static_cast<BodyId>(b), Input::from_stick(stick, buttons)});
        }
        if (t == o.tweak_tick) {
            frame[5].input.move_x = static_cast<std::int8_t>(frame[5].input.move_x ^ 1);
        }
    }
    return frames;
}

std::uint64_t run_game(const RunOptions& o)
{
    World w(o.world_seed);
    for (int i = 0; i < 22; ++i) {
        const Side side = i < 11 ? Side::Offense : Side::Defense;
        BodyParams p;
        p.mass = 90 + 5 * (i % 6);
        p.max_speed = 7 + 0.1 * (i % 10);
        const Scalar x = side == Side::Offense ? yards(-1) : yards(1);
        w.add_body(side, p, Vec2{x, yards(i % 11) - yards(5)});
    }
    // Five pairs locked up in hands, so links, contacts, falls and get-ups all get exercised.
    for (BodyId i = 0; i < 5; ++i) w.add_link(i, static_cast<BodyId>(i + 11));
    const auto frames = make_inputs(o, 22);
    for (const auto& f : frames) {
        w.step(f);
        w.rng().next_u32(); // stand-in for sim systems that draw random numbers each tick
    }
    return w.state_hash();
}

} // namespace

TEST_CASE("same seed + same inputs => same hash")
{
    const RunOptions o;
    const std::uint64_t first = run_game(o);
    const std::uint64_t second = run_game(o);
    CHECK(first == second);
}

TEST_CASE("a different world seed gives a different hash")
{
    RunOptions a;
    RunOptions b;
    b.world_seed = a.world_seed + 1;
    CHECK(run_game(a) != run_game(b));
}

TEST_CASE("changing a single input on a single tick changes the hash")
{
    RunOptions a;
    RunOptions b;
    b.tweak_tick = 300;
    CHECK(run_game(a) != run_game(b));
}

TEST_CASE("the hash moves as the game advances")
{
    World w(1);
    w.add_body(Side::Offense, {}, {});
    const std::uint64_t h0 = w.state_hash();
    const std::vector<BodyInput> frame{{0, Input::from_stick({1, 0})}};
    w.step(frame);
    CHECK(w.state_hash() != h0);
}
