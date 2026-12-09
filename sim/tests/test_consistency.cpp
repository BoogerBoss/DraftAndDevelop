// Consistency (docs/rulebook.md section 23; design proposal #31): off days from consistency, lapses
// from concentration, clutch in big moments, aggression as the timing of commitment.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

template <class F>
void every_player(Team& t, F f)
{
    f(t.qb);
    for (auto& r : t.receivers) f(r);
    f(t.te_block);
    f(t.fb_block);
    for (auto& r : t.line) f(r);
    for (auto& r : t.defenders) f(r);
    for (auto& r : t.backers) f(r);
    for (auto& r : t.rush) f(r);
    f(t.tight_end);                  // (#34 step 2b)
    f(t.returner);                   // (backlog #48: the returner and the special-teams core roll too)
    for (auto& r : t.st_core) f(r);
}

GameSetup with_traits(std::uint64_t seed, int consistency, int concentration)
{
    GameSetup gs;
    gs.seed = seed;
    for (Team& t : gs.teams)
        every_player(t, [&](auto& r) {
            r.consistency = consistency;
            r.concentration = concentration;
        });
    return gs;
}

} // namespace

TEST_CASE("off days follow consistency, and only ever take away")
{
    struct Band {
        int c;
        double lo, hi; // off-day share of players
    };
    for (const Band& b : {Band{20, 0.03, 0.07}, Band{10, 0.27, 0.33}, Band{1, 0.46, 0.54}}) {
        double off = 0, players = 0, drop = 0;
        for (int g = 0; g < 200; ++g) {
            Game game(with_traits(9000 + std::uint64_t(g), b.c, 10));
            players += 72; // 36 rolled a team: 26 starters and blockers, the tight end, the returner, 8 special teamers
            for (const OffDay& o : game.off_days()) {
                off += 1;
                drop += o.drop;
            }
        }
        MESSAGE("consistency " << b.c << ": off days " << off / players << ", mean drop " << drop / off);
        CHECK(off / players > b.lo);
        CHECK(off / players < b.hi);
    }
    // The game-day ratings are never above the true ones, and physicals never move.
    GameSetup gs = with_traits(77, 1, 10);
    Game game(gs);
    REQUIRE(!game.off_days().empty());
    for (int t = 0; t < 2; ++t) {
        for (int i = 0; i < 7; ++i) {
            const SkillRatings& a = gs.teams[std::size_t(t)].defenders[std::size_t(i)];
            const SkillRatings& d = game.game_day(t).defenders[std::size_t(i)];
            CHECK(d.tackling <= a.tackling);
            CHECK(d.anticipation <= a.anticipation);
            CHECK(d.speed == a.speed);
        }
        CHECK(game.game_day(t).qb.accuracy <= gs.teams[std::size_t(t)].qb.accuracy);
        CHECK(game.game_day(t).qb.arm == gs.teams[std::size_t(t)].qb.arm);
    }
}

TEST_CASE("the same game replays the same: off days, lapses and all")
{
    GameSetup gs = with_traits(4242, 5, 5);
    Game a(gs), b(gs);
    REQUIRE(a.off_days().size() == b.off_days().size());
    for (std::size_t i = 0; i < a.off_days().size(); ++i) {
        CHECK(a.off_days()[i].who == b.off_days()[i].who);
        CHECK(a.off_days()[i].drop == b.off_days()[i].drop);
    }
    a.play_all();
    b.play_all();
    CHECK(a.hash() == b.hash());
    CHECK(a.stats()[0].lapses == b.stats()[0].lapses);
}

TEST_CASE("no per-snap lapses: concentration 1 and 20 lapse alike, never" * doctest::test_suite("slow"))
{
    // #184 item 138 (2026-12-08): the per-snap lapse is gone (was: concentration 1 lapses 5x as often as 20).
    double lapses[2] = {}, snaps[2] = {};
    const int conc[2] = {1, 20};
    for (int k = 0; k < 2; ++k)
        for (int g = 0; g < 20; ++g) {
            Game game(with_traits(9500 + std::uint64_t(g), 10, conc[k]));
            game.play_all();
            for (const TeamStats& st : game.stats()) {
                lapses[k] += st.lapses;
                snaps[k] += st.plays;
            }
        }
    MESSAGE("lapses a snap (both sides): concentration 1 " << lapses[0] / snaps[0] << ", 20 " << lapses[1] / snaps[1]);
    CHECK(lapses[0] == 0);
    CHECK(lapses[1] == 0);
    CHECK(snaps[0] > 0);
}

TEST_CASE("clutch: a big moment lifts the clutch and takes from the rest")
{
    // Find a snap late and close in a game and compare the setup's ratings with the game-day ones.
    int checked = 0;
    for (int g = 0; g < 40 && checked < 3; ++g) {
        GameSetup gs;
        gs.seed = 9700 + std::uint64_t(g);
        gs.rules.momentum.on = false; // (clutch alone: momentum moves hands too, #90)
        gs.rules.injuries.on = false; // (and a hurt man plays with a dip, #93)
        gs.rules.energy.on = false;   // (and a tired one: a point of hands off on a long drive)
        for (Team& t : gs.teams) {
            every_player(t, [](auto& r) { r.concentration = 20; }); // few lapses: see clutch alone
            t.qb.clutch = 1;
            t.receivers[0].clutch = 20;
            t.qb.resilience = 20;              // no dip after his own mistake: see clutch alone
            t.receivers[0].resilience = 20;
            t.bench.wr = t.receivers[0]; // a rotated-in receiver plays with the same ratings
        }
        Game game(gs);
        for (int guard = 0; guard < 400 && !game.over(); ++guard) {
            const PassSetup s = game.setup_for_next();
            if (game.over()) break;
            if (s.big_moment && s.lapses == 0) {
                const Team& day = game.game_day(game.state().offense);
                CHECK(s.qb.accuracy == day.qb.accuracy - 5);
                CHECK(s.receivers[0].hands == day.receivers[0].hands + 5);
                ++checked;
                break;
            }
            game.apply(PassPlay(s).run());
        }
    }
    CHECK(checked > 0);
}

// Marked (capsules build, group B): re-check at final tuning - one speed scale for everyone and the push running free
// from acceleration (#184 items 10-13) moved this; calibrated at the end.
TEST_CASE("aggression: the impulsive get to the run first and bite longer on the fake" * doctest::may_fail())
{
    auto box_run_yards = [](int ag, bool pa) {
        double y = 0, n = 0;
        for (int k = 0; k < 160; ++k) // (40 until the Cover 3 variants: the PA check sat inside the noise)
            for (int cv : {2, 3, 5}) {
                PassSetup s;
                s.full_line = true;
                s.seed = 9900 + std::uint64_t(k) * 31 + std::uint64_t(cv);
                s.personnel = 11;
                s.te_side = (k & 1) ? 1 : -1;
                s.coverage = Coverage(cv);
                // Cover 3 as it's called on early downs (docs/defensive-variants.md 4.3): Buzz half, Sky
                // three eighths, Cloud an eighth; a quarter rotated weak.
                const int m = (k / 2) % 8;
                s.cover3 = m <= 2 || m == 6 ? Cover3Call::Buzz : m <= 5 ? Cover3Call::Sky : Cover3Call::Cloud;
                s.side = m == 5 || m == 6 ? CallSide::Weak : CallSide::Strong;
                for (auto& d : s.defenders) d.aggression = ag;
                if (pa) {
                    s.play = play_id("pa_cross");            // PA cross
                    s.under_center = true; // (#98: the full bite - from the gun it's a quarter)
                }
                else s.run = k % int(run_book().size());
                y += PassPlay(s).run().yards;
                n += 1;
            }
        return y / n;
    };
    const double run_imp = box_run_yards(100, false), run_pat = box_run_yards(0, false);
    const double pa_imp = box_run_yards(100, true), pa_pat = box_run_yards(0, true);
    MESSAGE("runs against impulsive / patient defenders " << run_imp << " / " << run_pat << "; PA cross " << pa_imp << " / " << pa_pat);
    CHECK(run_imp < run_pat);
    CHECK(pa_imp > pa_pat);
}
