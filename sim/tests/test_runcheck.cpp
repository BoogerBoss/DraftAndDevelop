// Run checks at the line (docs/rulebook.md section 10): the QB reads the walked-up defenders on a
// called run and flips it away from the overload, or bounces it outside against Cover 0.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

PassSetup run_setup(int run, Coverage c, bool blitz, std::uint64_t seed, int personnel)
{
    PassSetup s;
    s.run = run;
    s.coverage = c;
    s.blitz = blitz;
    s.full_line = true;
    s.seed = seed;
    s.personnel = personnel;
    s.te_side = (seed & 1) ? 1 : -1;
    return s;
}

} // namespace

TEST_CASE("the run book mirrors: every run but the dive has its other side")
{
    for (int r = 0; r < int(run_book().size()); ++r) {
        const int m = mirror_run(r);
        if (run_book()[std::size_t(r)].scheme == RunScheme::Dive) {
            CHECK(m == r);
            continue;
        }
        REQUIRE(m != r);
        CHECK(run_book()[std::size_t(m)].scheme == run_book()[std::size_t(r)].scheme);
        CHECK(run_book()[std::size_t(m)].hole_y == -run_book()[std::size_t(r)].hole_y);
        CHECK(mirror_run(m) == r);
    }
    CHECK(run_book()[std::size_t(run_of(RunScheme::OutsideZone, 1))].hole_y > 0);
    CHECK(run_book()[std::size_t(run_of(RunScheme::OutsideZone, -1))].hole_y < 0);
}

TEST_CASE("the line look: the robber's side, Cover 0's empty middle, nothing extra against a four-man zone")
{
    for (std::uint64_t seed = 1; seed <= 40; ++seed) {
        for (int pers : {10, 11}) {
            PassPlay robber(run_setup(0, Coverage::Cover1, true, seed, pers));
            const LineLook a = robber.line_look();
            CHECK(a.extra == 1);
            CHECK_FALSE(a.zero);
            CHECK(Scalar(a.side) * robber.world().body(robber.defender(6)).pos.y > 0);
            PassPlay zero(run_setup(0, Coverage::Cover0, false, seed, pers));
            const LineLook z = zero.line_look();
            CHECK(z.zero);
            CHECK(z.extra >= 2);
            CHECK(Scalar(z.side) * zero.world().body(zero.defender(6)).pos.y > 0); // the edge safety's side
            for (Coverage c : {Coverage::Cover3, Coverage::Cover2, Coverage::Cover4}) {
                const LineLook n = PassPlay(run_setup(0, c, false, seed, pers)).line_look();
                CHECK(n.extra == 0);
                CHECK_FALSE(n.zero);
            }
        }
    }
}

TEST_CASE("in games the QB checks runs only against walked-up pressure, and it pays")
{
    int checks = 0, quiet_checks = 0, runs = 0;
    double checked_yards = 0, toward_yards = 0, toward = 0;
    for (int g = 0; g < 90; ++g) {
        GameSetup gs;
        gs.seed = 4400 + std::uint64_t(g) * 31;
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup s = game.setup_for_next();
            if (game.over()) break;
            if (s.run >= 0) {
                ++runs;
                const bool pressure = s.coverage == Coverage::Cover0 || (s.coverage == Coverage::Cover1 && s.blitz);
                if (s.run_check != RunCheck::None) {
                    ++checks;
                    if (!pressure) ++quiet_checks;
                }
            }
            const PassReport r = PassPlay(s).run();
            if (s.run >= 0 && r.run_check != RunCheck::None) checked_yards += r.yards;
            // The same snap had he not checked: the original run is gone, so compare with runs
            // into the pressure he didn't check (missed it, or it was already going away).
            if (s.run >= 0 && s.run_check == RunCheck::None && (s.coverage == Coverage::Cover0 || (s.coverage == Coverage::Cover1 && s.blitz))) {
                const LineLook look = PassPlay(s).line_look();
                if (run_book()[std::size_t(s.run)].hole_y * Scalar(look.side) > 0) {
                    toward_yards += r.yards;
                    toward += 1;
                }
            }
            game.apply(r);
        }
    }
    MESSAGE("runs " << runs << ", checked " << checks << " (" << checked_yards / checks << " a carry); unchecked runs into the pressure "
                    << toward << " (" << toward_yards / toward << ")");
    CHECK(quiet_checks == 0);
    CHECK(checks > runs / 40);
    // (90 games: with called fronts in the unchecked runs into the pressure are few - about 50 -
    // so the margin is loose.)
    CHECK(checked_yards / checks > toward_yards / toward); // 3.3 against 3.0 with fronts in (2.8 against 1.3 before)
    CHECK(checked_yards / checks > 2.8);
}
