// In-game energy and the rotation (Rob 2026-11-20; proposal #32 section 1; docs/rulebook.md
// section 25).
#include <doctest/doctest.h>

#include "footballsim/energy.h"
#include "footballsim/game.h"

using namespace fsim;

TEST_CASE("a play costs what he did: a lineman's snap, a deep route, a long run")
{
    const EnergyRules r;
    BodyEffort line;
    line.metres = 3;
    line.engaged = 2.5;
    BodyEffort deep;
    deep.metres = 35;
    deep.fast_metres = 30;
    BodyEffort run75;
    run75.metres = 75;
    run75.fast_metres = 65;
    BodyEffort idle;
    // At stamina 50 the scale is about 1.0.
    const Scalar l = play_cost(line, 50, r), dp = play_cost(deep, 50, r), lr = play_cost(run75, 50, r), id = play_cost(idle, 50, r);
    MESSAGE("costs at stamina 50: lineman " << l << ", deep route " << dp << ", 75-yard run " << lr << ", standing " << id);
    CHECK(l > 3);
    CHECK(l < 5);
    CHECK(dp > 6);
    CHECK(lr > 25);
    CHECK(lr < 40);
    CHECK(id < 1.2);
    // Stamina: a 99 pays about half what a 0 does.
    CHECK(play_cost(deep, 99, r) < Scalar(0.55) * play_cost(deep, 0, r));
}

TEST_CASE("recovery: stamina speeds it, the game's workload slows it (never below the floor)")
{
    const EnergyRules r;
    CHECK(recovery_scale(99, 0, r) > recovery_scale(30, 0, r));
    CHECK(recovery_scale(75, 150, r) < recovery_scale(75, 0, r));
    // At a huge workload the floor holds.
    CHECK(recovery_scale(75, 5000, r) == doctest::Approx(double((Scalar(0.6) + Scalar(0.8) * Scalar(75) / 99) * r.workload_floor)));
}

TEST_CASE("below 80 his ratings drop: physical most, technical and mental a little")
{
    const EnergyRules r;
    SkillRatings s;
    tire(s, 85, r);
    CHECK(s.speed == 75);
    CHECK(s.hands == 75);
    tire(s, 60, r); // 20 under: physical -6, technical -2, mental -2
    CHECK(s.speed == 69);
    CHECK(s.hands == 73);
    CHECK(s.anticipation == 73);
    LinemanRatings l = LinemanRatings::overall(75, 140);
    tire(l, 40, r);
    CHECK(l.strength == 63);
    CHECK(l.technique == 71);
    QbRatings q;
    tire(q, 70, r);
    CHECK(q.arm == 77);
    CHECK(q.accuracy == 79);
    CHECK(std::string(energy_word(95)) == "fresh");
    CHECK(std::string(energy_word(55)) == "exhausted");
}

TEST_CASE("in games the rotation hits the planned shares; QBs and linemen play every snap")
{
    double qb = 0, line = 0, rb = 0, dt = 0, edge = 0, cb = 0, wr = 0;
    int n = 0;
    for (int g = 0; g < 12; ++g) {
        GameSetup gs;
        gs.seed = 7100 + std::uint64_t(g) * 13;
        Game game(gs);
        game.play_all();
        for (int t = 0; t < 2; ++t) {
            const double os = game.unit_snaps(t, true), ds = game.unit_snaps(t, false);
            qb += game.load(t, kPersonQB).snaps / os;
            line += game.load(t, kPersonLine + 2).snaps / os;
            rb += game.load(t, kPersonReceiver + 4).snaps / os;
            wr += game.load(t, kPersonReceiver).snaps / os;
            dt += game.load(t, kPersonRush + 1).snaps / ds;
            edge += game.load(t, kPersonRush).snaps / ds;
            cb += game.load(t, kPersonDefender).snaps / ds;
            ++n;
        }
    }
    MESSAGE("snap shares: qb " << qb / n << ", centre " << line / n << ", back " << rb / n << ", receiver A " << wr / n << ", tackle "
                               << dt / n << ", end " << edge / n << ", corner " << cb / n);
    CHECK(qb / n == doctest::Approx(1.0));
    CHECK(line / n == doctest::Approx(1.0));
    CHECK(rb / n > 0.55);
    CHECK(rb / n < 0.70);
    CHECK(dt / n > 0.60);
    CHECK(dt / n < 0.75);
    CHECK(edge / n > 0.75);
    CHECK(edge / n < 0.85);
    CHECK(wr / n > 0.85);
    CHECK(cb / n > 0.93);
}

TEST_CASE("energy: fatigue and wear set the kickoff level, workload builds, halftime restores")
{
    GameSetup gs;
    gs.seed = 7300;
    gs.teams[0].fatigue[kPersonReceiver + 4] = Scalar(0.5); // a tired back: kicks off at 85
    gs.teams[0].wear[kPersonLine] = Scalar(0.5);            // a worn tackle: capped at 90
    Game game(gs);
    CHECK(game.load(0, kPersonReceiver + 4).kickoff == doctest::Approx(85.0)); // (the opening kickoff is a rest: he has a little more now)
    CHECK(game.load(0, kPersonLine).cap == doctest::Approx(90.0));
    CHECK(game.load(0, kPersonLine).energy == doctest::Approx(90.0));
    Scalar low_before_half = 100;
    while (!game.over() && game.state().quarter <= 2) {
        game.play_next();
        low_before_half = min(low_before_half, game.load(1, kPersonDefender).energy);
    }
    REQUIRE(game.state().quarter == 3);
    MESSAGE("away corner: lowest before the half " << low_before_half << ", after it " << game.load(1, kPersonDefender).energy
                                                    << "; workload " << game.load(1, kPersonDefender).workload);
    CHECK(low_before_half < 95);
    CHECK(game.load(1, kPersonDefender).energy > 92);
    CHECK(game.load(0, kPersonLine).energy <= 90.0001); // never above his cap
    CHECK(game.load(0, kPersonReceiver).workload > 0);
}

TEST_CASE("energy off: every starter plays every snap at full energy; low stamina tires faster")
{
    GameSetup off;
    off.seed = 7400;
    off.rules.energy.on = false;
    Game a(off);
    a.play_all();
    CHECK(a.load(0, kPersonReceiver + 4).snaps == 0); // nothing tracked
    CHECK(a.load(0, kPersonBenchRB).snaps == 0);

    auto lows = [](int stamina) {
        double low = 0;
        for (int g = 0; g < 6; ++g) {
            GameSetup gs;
            gs.seed = 7500 + std::uint64_t(g);
            for (SkillRatings& d : gs.teams[1].defenders) d.stamina = stamina;
            Game game(gs);
            game.play_all();
            low += game.load(1, kPersonDefender).low;
        }
        return low / 6;
    };
    const double weak = lows(30), strong = lows(95);
    MESSAGE("a corner's lowest energy: stamina 30 " << weak << ", 95 " << strong);
    CHECK(weak < strong - 3);

    GameSetup gs;
    gs.seed = 7600;
    Game x(gs), y(gs);
    x.play_all();
    y.play_all();
    CHECK(x.hash() == y.hash());
}
