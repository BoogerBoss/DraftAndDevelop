// The 3D game's short quarters (rulebook 45): Rules::short_quarters, and the situational times scaling with the quarter.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

#include <cstdio>
#include <string>

using namespace fsim;

namespace
{
GameSetup short_game(std::uint64_t seed)
{
    GameSetup gs;
    gs.seed = seed;
    gs.rules.short_quarters(120, kShortQuarterRunoff);
    return gs;
}
} // namespace

TEST_CASE("short quarters: the helper scales overtime and keeps the pace's proportions")
{
    Rules r;
    CHECK(r.time_scale() == 1);
    r.short_quarters(120, 6);
    CHECK(r.quarter_seconds == 120);
    CHECK(r.time_scale() == doctest::Approx(120.0 / 900));
    CHECK(r.overtime_seconds == doctest::Approx(600.0 * 120 / 900));
    CHECK(r.huddle_runoff == 6);
    CHECK(r.hurry_runoff == doctest::Approx(6.0 * 14 / 38));
    CHECK(r.milk_runoff == doctest::Approx(6.0 * 39 / 38));
}

TEST_CASE("short quarters: a 2-minute-quarter game plays out with a 3D game's snaps per team")
{
    // Rob's target (overnight brief, 2026-12-03): roughly 25-35 offensive snaps a team.
    const int games = 24;
    double snaps = 0, kicks = 0, points = 0;
    int warnings = 0, warning_late = 0;
    for (int k = 0; k < games; ++k) {
        Game g(short_game(9100 + std::uint64_t(k)));
        g.play_all();
        REQUIRE(g.over());
        CHECK(g.state().quarter >= 4);
        for (int t = 0; t < 2; ++t) {
            snaps += g.stats()[std::size_t(t)].plays;
            points += g.state().score[std::size_t(t)];
        }
        for (const PlayRecord& r : g.plays())
            if (r.kind == PlayKind::Kickoff || r.kind == PlayKind::Punt || r.kind == PlayKind::FieldGoal || r.kind == PlayKind::ExtraPoint) ++kicks;
        for (const PlayLog& l : g.log()) {
            if (l.text != "Two-minute warning") continue;
            ++warnings;
            if (l.clock <= Scalar(16) + Scalar(0.001)) ++warning_late; // 2:00 of 15:00 = 0:16 of 2:00
        }
        // Both teams together hold the ball for the length of the game (8 minutes; an overtime adds).
        const double top = g.stats()[0].possession_time + g.stats()[1].possession_time;
        CHECK(top > 420);
        CHECK(top < 600);
    }
    const double per_team = snaps / (2.0 * games);
    std::printf("short quarters (120 s, runoff %.0f s): %.1f snaps a team, %.1f kicks a game, %.1f points a team, %d warnings\n",
                double(kShortQuarterRunoff), per_team, kicks / games, points / (2.0 * games), warnings);
    CHECK(per_team >= 25);
    CHECK(per_team <= 35);
    // The two-minute warning still comes, in the 2nd and the 4th, at the scaled time.
    CHECK(warnings >= games);
    CHECK(warning_late == warnings);
}

TEST_CASE("short quarters: a 15-minute game's situational times are unchanged")
{
    // time_scale() is exactly 1 at 900 s, so every scaled threshold is the same number as before.
    Rules r;
    CHECK(r.two_minute_warning * r.time_scale() == 120);
    CHECK(r.oob_stops_clock_q4 * r.time_scale() == 300);
    CHECK(Scalar(40) * r.milk_runoff / Scalar(39) == 40);
    GameSetup a, b;
    a.seed = b.seed = 77;
    Game ga(a), gb(b);
    ga.play_all();
    gb.play_all();
    CHECK(ga.hash() == gb.hash());
}

TEST_CASE("a timeout before the snap: one fewer, the clock stopped and the runoff given back")
{
    for (const bool short_q : {false, true}) {
        GameSetup gs;
        gs.seed = 515;
        if (short_q) gs.rules.short_quarters(120, kShortQuarterRunoff);
        Game g(gs);
        // Play until a snap ends with the clock running.
        for (int k = 0; k < 200 && !(g.state().clock_running && g.state().quarter == 1 && k > 3); ++k) {
            const PassSetup s = g.setup_for_next();
            PassPlay p(s);
            g.apply(p.run());
        }
        REQUIRE(g.state().clock_running);
        const Scalar clock = g.state().clock;
        const int team = 1 - g.state().offense;
        const int left = g.state().timeouts[std::size_t(team)];
        REQUIRE(g.call_timeout(team));
        CHECK(g.state().timeouts[std::size_t(team)] == left - 1);
        CHECK_FALSE(g.state().clock_running);
        CHECK(g.state().clock > clock); // the runoff came back
        CHECK(g.state().clock - clock <= (short_q ? kShortQuarterRunoff * 39 / 38 + Scalar(0.001) : Scalar(39.001)));
        CHECK(g.log().back().text.find("timeout") != std::string::npos);
        // A second right away: the clock is already stopped, nothing comes back.
        const Scalar stopped = g.state().clock;
        REQUIRE(g.call_timeout(team));
        CHECK(g.state().clock == stopped);
        // None left: refused.
        while (g.state().timeouts[std::size_t(team)] > 0) g.call_timeout(team);
        CHECK_FALSE(g.call_timeout(team));
        // The game plays on.
        const PassSetup s = g.setup_for_next();
        PassPlay p(s);
        g.apply(p.run());
        CHECK(g.plays().size() > 0);
    }
}

TEST_CASE("the user's fourth-down call: go, punt or a field goal, every time it's called")
{
    for (const FourthCall call : {FourthCall::Go, FourthCall::Punt, FourthCall::FieldGoal}) {
        int faced = 0;
        for (std::uint64_t seed = 900; seed < 906; ++seed) {
            Game g(short_game(seed));
            int guard = 0;
            while (!g.over() && ++guard < 2000) {
                // Before the snap: Home's fourth downs get the user's call (as the call screen sets it). (A fourth down
                // the sim reaches on its own inside setup_for_next - after a kneel - stays the chart's.)
                const bool called = g.state().down == 4 && g.state().offense == 0;
                const TeamStats before = g.stats()[0];
                if (called) {
                    g.set_fourth_call(call);
                    ++faced;
                }
                const PassSetup s = g.setup_for_next();
                CHECK(g.fourth_call() == FourthCall::Auto); // used up
                if (called) {
                    const TeamStats& h = g.stats()[0];
                    // (A pre-snap foul that repeats the down asks again: the go counts twice, as for the AI.)
                    if (call == FourthCall::Go) CHECK(h.fourth_go - before.fourth_go >= 1);
                    else CHECK(h.fourth_go == before.fourth_go);
                    CHECK(h.punts - before.punts == (call == FourthCall::Punt ? 1 : 0));
                    CHECK(h.fg_att - before.fg_att == (call == FourthCall::FieldGoal ? 1 : 0));
                }
                if (g.over()) break;
                PassPlay p(s);
                g.apply(p.run());
            }
        }
        CHECK(faced > 5); // the call came up
    }
}

TEST_CASE("the fourth-down call left at Auto plays the same game")
{
    GameSetup gs = short_game(77);
    Game a(gs), b(gs);
    while (!a.over()) {
        PassSetup s = a.setup_for_next();
        if (a.over()) break;
        PassPlay p(s);
        a.apply(p.run());
    }
    while (!b.over()) {
        b.set_fourth_call(FourthCall::Auto);
        PassSetup s = b.setup_for_next();
        if (b.over()) break;
        PassPlay p(s);
        b.apply(p.run());
    }
    CHECK(a.state().score == b.state().score);
    CHECK(a.plays().size() == b.plays().size());
}

TEST_CASE("the user's defensive call replaces the AI's coverage for the snap")
{
    Game g(short_game(31));
    PassSetup s = g.setup_for_next();
    REQUIRE(g.pending());
    s = g.call_defense(Coverage::Cover4, true);
    CHECK(s.coverage == Coverage::Cover4);
    CHECK_FALSE(s.blitz); // the robber blitz is Cover 1's
    s = g.call_defense(Coverage::Cover1, true);
    CHECK(s.coverage == Coverage::Cover1);
    CHECK(s.blitz);
    PassPlay p(s);
    g.apply(p.run());
    CHECK_FALSE(g.pending());
}
