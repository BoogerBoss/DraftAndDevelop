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
    // Stamina: a 99 pays about two thirds of what a 0 does (Rob 2026-12-03: low stamina softened below 75 - a 40 pays
    // about 10% more than a 75; unsoftened (soft_k 1) about 30% more, and a 99 about half a 0).
    CHECK(play_cost(deep, 99, r) < Scalar(0.7) * play_cost(deep, 0, r));
    CHECK(play_cost(deep, 40, r) > play_cost(deep, 75, r));
    CHECK(play_cost(deep, 40, r) < Scalar(1.15) * play_cost(deep, 75, r));
    EnergyRules hard = r;
    hard.soft_k = 1;
    CHECK(play_cost(deep, 40, hard) > Scalar(1.25) * play_cost(deep, 75, hard));
    CHECK(play_cost(deep, 99, hard) < Scalar(0.55) * play_cost(deep, 0, hard));
    CHECK(play_cost(deep, 80, hard) == play_cost(deep, 80, r)); // 75 and up as rated
}

TEST_CASE("recovery: stamina speeds it, the game's workload slows it (never below the floor)")
{
    const EnergyRules r;
    CHECK(recovery_scale(99, 99, 0, r) > recovery_scale(30, 30, 0, r));
    CHECK(recovery_scale(75, 99, 0, r) > recovery_scale(75, 30, 0, r)); // #89 C: recovery sets the rate
    CHECK(recovery_scale(75, 75, 150, r) < recovery_scale(75, 75, 0, r));
    // At a huge workload the floor holds.
    CHECK(recovery_scale(75, 75, 5000, r) == doctest::Approx(double((Scalar(0.6) + Scalar(0.8) * Scalar(75) / 99) * r.workload_floor)));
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
        gs.rules.injuries.on = false; // (the rotation alone: an injured man leaves, #93)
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

TEST_CASE("the swing lineman: in only for a spent lineman (under 50), who sits until 70")
{
    // One worn-out left tackle (stamina 1, kicking off at 70) on an otherwise normal line: the swing
    // man spells him when he's spent; with no subs he plays every snap and runs lower.
    auto run = [](Scalar out_at, int& bench, int& tackle_snaps, double& tackle_low) {
        for (int g = 0; g < 6; ++g) {
            GameSetup gs;
            gs.seed = 7300 + std::uint64_t(g);
            gs.rules.energy.ol_out_at = out_at;
            gs.rules.injuries.on = false; // (the rotation alone, #93)
            for (Team& t : gs.teams) {
                t.line[0].stamina = 1;
                t.fatigue[std::size_t(kPersonLine)] = 1;
            }
            Game game(gs);
            game.play_all();
            for (int t = 0; t < 2; ++t) {
                bench += game.load(t, kPersonBenchOL).snaps;
                tackle_snaps += game.load(t, kPersonLine).snaps;
                tackle_low += double(game.load(t, kPersonLine).low) / 12;
                CHECK(game.load(t, kPersonLine + 2).snaps == game.unit_snaps(t, true)); // the centre: every snap
            }
        }
    };
    int bench = 0, snaps = 0, never = 0, snaps_never = 0;
    double low = 0, low_never = 0;
    run(50, bench, snaps, low);
    run(0, never, snaps_never, low_never);
    MESSAGE("6 games, one worn-out left tackle: swing lineman snaps " << bench << " (" << never << " with no subs), the tackle's snaps "
                                                                       << snaps << " (" << snaps_never << "), his lowest " << low << " ("
                                                                       << low_never << ")");
    CHECK(bench > 0);
    CHECK(never == 0);
    CHECK(snaps < snaps_never);
    CHECK(low > 44); // he comes out under 50 and sits until 70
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
        // (Any of the defensive backs: one man's workload depends on which side the QB reads and who
        // the line play leaves free - #34 steps 2b and 4 moved it.)
        for (int k : {0, 1, 2, 3, 5, 6}) low_before_half = min(low_before_half, game.load(1, kPersonDefender + k).energy);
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
    CHECK(a.load(0, kPersonReceiver + 4).energy == doctest::Approx(100.0)); // no energy
    CHECK(a.load(0, kPersonReceiver + 4).snaps == a.unit_snaps(0, true)); // and no rotation: every snap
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

// Snaps per role (Rob 2026-11-20; proposal #26).
TEST_CASE("snaps per role: each play tags the role every player lined up in")
{
    auto roles = [](PassSetup s) { return PassPlay(s).report().roles; };
    PassSetup s;
    s.full_line = true;
    s.personnel = 21;
    s.te_side = 1;
    s.coverage = Coverage::Cover3;
    s.front = Front::Odd;
    s.down = 3;
    s.to_go = 9;
    auto r = roles(s);
    CHECK(r[0] == SnapRole::QB);
    CHECK(r[1 + 4] == SnapRole::ThirdDownBack);
    CHECK(r[1 + 1] == SnapRole::TightEnd);     // 21: the tight end on the left (receiver 1)
    CHECK(r[1 + 2] == SnapRole::Fullback);     // and the fullback in the other slot
    CHECK(r[1 + 0] == SnapRole::Boundary);
    CHECK(r[6 + 2] == SnapRole::C);
    CHECK(r[11 + 0] == SnapRole::StandUpOLB);  // the odd front's outside linebacker
    CHECK(r[11 + 2] == SnapRole::Nose);
    CHECK(r[15 + 2] == SnapRole::Sam);         // base: the linebacker on the tight end's side
    CHECK(r[15 + 3] == SnapRole::Will);
    CHECK(r[15 + 5] == SnapRole::SingleHigh);  // Cover 3's post safety
    CHECK(r[15 + 6] == SnapRole::Box);
    s.personnel = 10;
    s.coverage = Coverage::Cover2;
    s.front = Front::Wide;
    s.down = 1;
    s.to_go = 10;
    s.yards_to_goal = 2;
    r = roles(s);
    CHECK(r[1 + 4] == SnapRole::GoalLineBack);
    CHECK(r[1 + 1] == SnapRole::Slot);
    CHECK(r[11 + 0] == SnapRole::Edge);        // a wide 9
    CHECK(r[11 + 1] == SnapRole::Tackle);
    CHECK(r[15 + 2] == SnapRole::Nickel);
    CHECK(r[15 + 5] == SnapRole::TwoHigh);

    // In games every snap lands in one role, and the totals add up.
    GameSetup gs;
    gs.seed = 7700;
    Game game(gs);
    game.play_all();
    for (int t = 0; t < 2; ++t)
        for (int p = 0; p < kPeople; ++p) {
            const PlayerLoad& pl = game.load(t, p);
            int sum = 0;
            for (int n : pl.role_snaps) sum += n;
            CHECK(sum == pl.snaps);
        }
    const PlayerLoad& slot = game.load(0, kPersonReceiver + 1);
    MESSAGE("receiver B: " << slot.snaps << " snaps - slot " << slot.role_snaps[int(SnapRole::Slot)] << ", tight end "
                           << slot.role_snaps[int(SnapRole::TightEnd)] << ", fullback " << slot.role_snaps[int(SnapRole::Fullback)]);
    CHECK(slot.role_snaps[int(SnapRole::Slot)] > 0);
    CHECK(slot.role_snaps[int(SnapRole::TightEnd)] > 0);
}

TEST_CASE("#34 the back: a high-stamina bell cow carries more, a pass-down back plays 3rd and long, touches count" * doctest::test_suite("slow"))
{
    // Snap share and carries for home's starting back over 12 games, with his stamina and the
    // third-down rule set.
    auto run = [](int stamina, int third, double& share, double& carry_share, int& bench_snaps) {
        share = carry_share = 0;
        bench_snaps = 0;
        int carries = 0, bench_carries = 0;
        for (int g = 0; g < 12; ++g) {
            GameSetup gs;
            gs.seed = 8300 + std::uint64_t(g) * 17;
            gs.teams[0].receivers[4].stamina = stamina;
            gs.teams[0].third_down_back = third;
            Game game(gs);
            game.play_all();
            share += game.load(0, kPersonReceiver + 4).snaps / double(game.unit_snaps(0, true)) / 12;
            carries += game.load(0, kPersonReceiver + 4).carries;
            bench_carries += game.load(0, kPersonBenchRB).carries;
            bench_snaps += game.load(0, kPersonBenchRB).snaps;
        }
        carry_share = carries / double(std::max(1, carries + bench_carries));
    };
    double s99, c99, s60, c60, sx, cx;
    int b99, b60, bx;
    run(99, 0, s99, c99, b99);
    run(60, 0, s60, c60, b60);
    run(75, 1, sx, cx, bx);
    MESSAGE("stamina 99: snaps " << s99 << ", carries " << c99 << " | stamina 60: snaps " << s60 << ", carries " << c60
                                 << " | a bench pass-down back: starter's snaps " << sx);
    CHECK(s99 > 0.8);
    CHECK(c99 > 0.8);
    CHECK(s60 < 0.6);
    CHECK(s99 > s60 + 0.25);
    CHECK(sx < s60 + 0.2); // the bench back takes every 3rd and 5+ on top of the rotation
    CHECK(bx > b99);
}
