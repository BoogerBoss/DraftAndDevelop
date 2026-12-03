// Fast mode (HANDOFF decision 25; rulebook section 29): the same engine with a coarser step for
// games nobody watches. Full mode must be untouched; fast mode must be deterministic and play a
// normal game. (The distribution match is tools/tune --fastcheck: docs/tuning-fastmode.txt.)
#include <doctest/doctest.h>

#include <array>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "footballsim/world.h"

using namespace fsim;

TEST_CASE("World steps: a fast step covers its ticks; full mode is one tick")
{
    World full(1), fast(1);
    fast.set_step(2, 1);
    BodyParams p;
    full.add_body(Side::Offense, p, {0, 0});
    fast.add_body(Side::Offense, p, {0, 0});
    const BodyInput in{0, Input::from_stick({1, 0}, kButtonSprint)};
    for (int i = 0; i < 30; ++i) full.step(std::span<const BodyInput>(&in, 1));
    for (int i = 0; i < 15; ++i) fast.step(std::span<const BodyInput>(&in, 1));
    CHECK(full.tick() == 30);
    CHECK(fast.tick() == 30);
    CHECK(fast.time() == doctest::Approx(full.time()));
    CHECK(fast.dt() == doctest::Approx(2 * full.dt()));
    // Half a second of sprinting gets him about as far either way.
    CHECK(fast.body(0).pos.x == doctest::Approx(full.body(0).pos.x).epsilon(0.05));
}

TEST_CASE("a per-tick chance rolled once a step keeps its rate")
{
    World full(1), fast(1);
    fast.set_step(2, 1);
    CHECK(full.chance(Scalar(0.1)) == Scalar(0.1));                          // full mode: p itself
    CHECK(fast.chance(Scalar(0.1)) == doctest::Approx(1 - 0.9 * 0.9));       // two ticks' worth
}

TEST_CASE("trails read between ticks only in fast mode")
{
    std::array<Vec2, 32> trail{};
    for (int i = 0; i < 32; ++i) trail[std::size_t(i)] = {Scalar(i), 0}; // newest at index 31
    World full(1), fast(1);
    fast.set_step(2, 1);
    fast.set_read_ahead(Scalar(0.5)); // half of the one extra tick
    CHECK(full.read_trail(trail, 0, 3).x == 28);                          // 3 ticks ago, exactly
    CHECK(fast.read_trail(trail, 0, 3).x == doctest::Approx(28.5));       // 2.5 ticks ago
    CHECK(fast.read_trail(trail, 0, 0).x == 31);                          // now is now
}

namespace {

GameSetup setup(std::uint64_t seed, bool fast)
{
    GameSetup gs;
    gs.seed = seed;
    gs.fast.on = fast;
    return gs;
}

} // namespace

TEST_CASE("fast mode: the same seed plays the same game")
{
    Game a(setup(4242, true)), b(setup(4242, true));
    a.play_all();
    b.play_all();
    CHECK(a.over());
    CHECK(a.hash() == b.hash());
    CHECK(a.state().score == b.state().score);
}

TEST_CASE("fast mode leaves the full engine alone: a play with step 1 is the play it always was")
{
    PassSetup s;
    s.full_line = true;
    s.play = 3;
    s.coverage = Coverage::Cover3;
    s.seed = 777;
    PassSetup t = s;
    t.engage_arm = Scalar(0.5); // fast-mode settings mean nothing at a step of 1 tick
    t.read_ahead = 2;
    t.hold_scale = 5;
    PassPlay p(s), q(t);
    p.run();
    q.run();
    CHECK(p.hash() == q.hash());
}

TEST_CASE("fast mode plays a normal game, about as the full engine does (small sample)" * doctest::test_suite("slow"))
{
    double pts[2] = {}, plays[2] = {}, sacks[2] = {};
    const int games = 48; // (was 24: 2026-12-03 energy retune drew a 5.9-point gap there; the 400-game fastcheck matched)
    for (int mode = 0; mode < 2; ++mode) {
        for (int g = 0; g < games; ++g) {
            Game game(setup(5100 + std::uint64_t(g), mode == 1));
            game.play_all();
            REQUIRE(game.over());
            for (int t = 0; t < 2; ++t) {
                pts[mode] += game.state().score[std::size_t(t)];
                plays[mode] += game.stats()[std::size_t(t)].plays;
                sacks[mode] += game.stats()[std::size_t(t)].sacks;
            }
        }
    }
    for (int mode = 0; mode < 2; ++mode) {
        pts[mode] /= 2 * games;
        plays[mode] /= 2 * games;
        sacks[mode] /= 2 * games;
    }
    MESSAGE("full / fast, a team a game: points " << pts[0] << " / " << pts[1] << ", plays " << plays[0] << " / " << plays[1] << ", sacks "
                                                   << sacks[0] << " / " << sacks[1]);
    CHECK(std::abs(pts[1] - pts[0]) < 5); // (48 games: +-1.5 points of noise; the 400-game fastcheck is the judge)
    CHECK(std::abs(plays[1] - plays[0]) < 4);
    CHECK(std::abs(sacks[1] - sacks[0]) < 1);
}
