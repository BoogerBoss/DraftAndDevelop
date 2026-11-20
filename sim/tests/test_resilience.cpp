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
    MESSAGE("poor calls per snap: play-calling 50 " << avg << " (resilience dips only), 10 " << bad);
    CHECK(avg < 0.01);
    CHECK(bad > 0.08); // 0.25 x 0.9^1.5 - 0.088, offence and defence each
}
