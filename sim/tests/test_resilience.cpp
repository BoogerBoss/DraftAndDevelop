// Resilience after a mistake, and play-calling (Rob 2026-11-20; proposal #27; docs/rulebook.md
// section 26).
#include <doctest/doctest.h>

#include "footballsim/game.h"

using namespace fsim;

namespace {

PassReport play(PassOutcome o, int yards, int target = 1)
{
    PassReport r;
    r.outcome = o;
    r.yards = Scalar(yards);
    r.target = target;
    r.end_time = 5;
    return r;
}

} // namespace

TEST_CASE("a dropped pass costs the receiver his next four snaps, by his resilience")
{
    auto route_after_drop = [](int resilience) {
        GameSetup gs;
        gs.seed = 8100;
        gs.rules.energy.on = false; // no rotation, no tiring: only the dip
        gs.rules.penalties = false;
        for (Team& t : gs.teams) t.receivers[0].resilience = resilience;
        Game game(gs);
        PassSetup s = game.setup_for_next();
        const int team = game.state().offense;
        PassReport drop = play(PassOutcome::Incomplete, 0, 0);
        drop.dropped = true;
        game.apply(drop);
        std::vector<int> route;
        for (int k = 0; k < 6 && !game.over(); ++k) {
            s = game.setup_for_next();
            if (game.state().offense != team) break;
            route.push_back(s.receivers[0].route_running);
            game.apply(play(PassOutcome::Complete, 12)); // keep the ball: first downs
        }
        return route;
    };
    const std::vector<int> low = route_after_drop(1), mid = route_after_drop(10), high = route_after_drop(20);
    REQUIRE(low.size() >= 5);
    MESSAGE("route running on the next snaps after a drop: resilience 1 " << low[0] << " ... " << low[4] << ", 10 " << mid[0] << ", 20 " << high[0]);
    CHECK(low[0] == 69);  // 6 down
    CHECK(low[3] == 69);  // still on his 4th snap
    CHECK(low[4] == 75);  // over
    CHECK(mid[0] == 72);  // 3 down
    CHECK(high[0] == 75); // shrugs it off
}

TEST_CASE("an interception dips the QB and the play-caller; a poor play-caller makes situation-blind calls")
{
    GameSetup gs;
    gs.seed = 8200;
    gs.rules.energy.on = false;
    gs.rules.penalties = false;
    gs.teams[0].qb.resilience = 1;
    gs.teams[1].qb.resilience = 1;
    Game game(gs);
    PassSetup s = game.setup_for_next();
    const int team = game.state().offense;
    const int acc = s.qb.accuracy;
    game.apply(play(PassOutcome::Interception, 0));
    CHECK(game.stats()[std::size_t(team)].dips == 1);
    CHECK(game.stats()[std::size_t(team)].coach_dips == 1);
    // Back on offense: the QB is down 6.
    for (int guard = 0; guard < 40 && !game.over(); ++guard) {
        s = game.setup_for_next();
        if (game.state().offense == team) break;
        game.apply(play(PassOutcome::Incomplete, 0)); // three and out
    }
    CHECK(s.qb.accuracy == acc - 6);

    auto poor = [](int pc) {
        int calls = 0, plays = 0;
        for (int g = 0; g < 6; ++g) {
            GameSetup x;
            x.seed = 8300 + std::uint64_t(g);
            for (Team& t : x.teams) {
                t.hc.play_calling = pc;
                t.oc.play_calling = pc;
                t.dc.play_calling = pc;
            }
            Game game2(x);
            game2.play_all();
            for (const TeamStats& st : game2.stats()) {
                calls += st.poor_calls;
                plays += st.plays;
            }
        }
        return double(calls) / plays;
    };
    const double avg = poor(50), bad = poor(10);
    MESSAGE("poor calls per snap: play-calling 50 " << avg << ", 10 " << bad);
    CHECK(avg < 0.03); // resilience dips, off games and big moments only
    CHECK(bad > 0.08); // 0.25 x 0.9^1.5 - 0.088, offence and defence each
}

TEST_CASE("the coaches' minds: off games follow consistency; blunders come in big moments, more with poor concentration" * doctest::test_suite("slow"))
{
    auto off_share = [](int consistency) {
        int off = 0, n = 0;
        for (int g = 0; g < 300; ++g) {
            GameSetup gs;
            gs.seed = 8400 + std::uint64_t(g);
            for (Team& t : gs.teams) {
                t.hc.consistency = consistency;
                t.dc.consistency = consistency;
            }
            Game game(gs);
            for (int t = 0; t < 2; ++t)
                for (bool head : {true, false}) {
                    ++n;
                    if (game.coach_off(t, head) > 0) ++off;
                    CHECK(game.coach_off(t, head) >= 0);
                }
        }
        return double(off) / n;
    };
    const double low = off_share(1), high = off_share(20);
    MESSAGE("coaches' off games: consistency 1 " << low << ", 20 " << high);
    CHECK(low > 0.28);
    CHECK(high < 0.09);

    auto blunders = [](int concentration) {
        int b = 0;
        for (int g = 0; g < 40; ++g) {
            GameSetup gs;
            gs.seed = 8600 + std::uint64_t(g);
            for (Team& t : gs.teams) t.hc.concentration = concentration;
            Game game(gs);
            game.play_all();
            for (const TeamStats& st : game.stats()) b += st.blunders;
        }
        return b;
    };
    const int sloppy = blunders(1), sharp = blunders(20);
    MESSAGE("blunders in 40 games: concentration 1 " << sloppy << ", 20 " << sharp);
    CHECK(sloppy > sharp);
    CHECK(sloppy > 0);
}

TEST_CASE("a clutch coach calls better in big moments, a shaky one worse (only below an average caller's)" * doctest::test_suite("slow"))
{
    auto poor_late = [](int clutch) {
        int calls = 0;
        for (int g = 0; g < 30; ++g) {
            GameSetup gs;
            gs.seed = 8800 + std::uint64_t(g);
            gs.playoff = true; // every snap a big moment
            for (Team& t : gs.teams) {
                t.hc.play_calling = 45;
                t.oc.play_calling = 45;
                t.dc.play_calling = 45;
                t.hc.clutch = clutch;
                t.oc.clutch = clutch;
                t.dc.clutch = clutch;
                t.hc.consistency = 20; // no off games
                t.oc.consistency = 20;
                t.dc.consistency = 20;
            }
            Game game(gs);
            game.play_all();
            for (const TeamStats& st : game.stats()) calls += st.poor_calls;
        }
        return calls;
    };
    const int shaky = poor_late(1), clutch = poor_late(20);
    MESSAGE("situation-blind calls in 30 playoff games at play-calling 45: clutch 1 " << shaky << ", 20 " << clutch);
    CHECK(shaky > 3 * std::max(1, clutch));
}
