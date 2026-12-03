// Penalties (docs/rulebook.md section 21): fouls come from discipline, the game enforces them,
// the offended side accepts or declines.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"

using namespace fsim;

namespace {

struct Totals {
    double per_team[kFoulCount] = {};
    double all = 0;
};

Totals play_games(int n, int line_discipline, int defender_discipline, bool penalties = true)
{
    Totals t;
    for (int g = 0; g < n; ++g) {
        GameSetup gs;
        gs.seed = 5000 + std::uint64_t(g) * 31;
        gs.rules.penalties = penalties;
        for (Team& team : gs.teams) {
            for (LinemanRatings& l : team.line) l.penalties = line_discipline;
            for (LinemanRatings& l : team.rush) l.penalties = line_discipline;
            for (SkillRatings& d : team.defenders) d.penalties = defender_discipline;
        }
        Game game(gs);
        game.play_all();
        for (const TeamStats& st : game.stats()) {
            for (int f = 0; f < kFoulCount; ++f) t.per_team[f] += st.fouls[std::size_t(f)] / (2.0 * n);
            t.all += st.penalties / (2.0 * n);
        }
    }
    return t;
}

// A game at its first scrimmage snap, with no pre-snap fouls (so the test controls the flags).
Game snap_ready(GameSetup& gs)
{
    gs.rules.false_start_rate = 0;
    gs.rules.offside_rate = 0;
    Game game(gs);
    game.setup_for_next();
    return game;
}

} // namespace

TEST_CASE("penalties happen at about NFL rates, and only with officials on the field" * doctest::test_suite("slow"))
{
    const Totals t = play_games(40, 75, 75);
    MESSAGE("per team-game: all " << t.all << ", false start " << t.per_team[int(Foul::FalseStart)] << ", holding "
                                  << t.per_team[int(Foul::OffensiveHolding)] << ", DPI " << t.per_team[int(Foul::DefensivePI)]);
    CHECK(t.all > 3.0);
    CHECK(t.all < 5.5);
    for (int f = 1; f < kFoulCount; ++f) CHECK(t.per_team[f] > 0);
    const Totals none = play_games(10, 75, 75, false);
    CHECK(none.all == 0);
}

TEST_CASE("disciplined players foul less" * doctest::test_suite("slow"))
{
    const Totals tight = play_games(30, 92, 92), loose = play_games(30, 50, 50);
    MESSAGE("penalties per team-game: discipline 92 " << tight.all << ", discipline 50 " << loose.all);
    CHECK(loose.all > tight.all * 2.5);
    CHECK(loose.per_team[int(Foul::FalseStart)] > tight.per_team[int(Foul::FalseStart)]);
    CHECK(loose.per_team[int(Foul::DefensiveHolding)] + loose.per_team[int(Foul::DefensivePI)] >
          tight.per_team[int(Foul::DefensiveHolding)] + tight.per_team[int(Foul::DefensivePI)]);
}

TEST_CASE("pass interference is a spot foul and an automatic first down")
{
    GameSetup gs;
    gs.seed = 11;
    Game game = snap_ready(gs);
    const GameState before = game.state();
    PassReport r;
    r.outcome = PassOutcome::Incomplete;
    r.def_foul = Foul::DefensivePI;
    r.def_foul_x = 18;
    r.end_time = 3;
    game.apply(r);
    const GameState& after = game.state();
    CHECK(after.offense == before.offense);
    CHECK(after.yardline == std::min(99, before.yardline + 18));
    CHECK(after.down == 1);
    CHECK(game.stats()[std::size_t(1 - before.offense)].fouls[int(Foul::DefensivePI)] == 1);
    CHECK(game.stats()[std::size_t(before.offense)].penalty_first_downs == 1);
}

TEST_CASE("offensive holding: ten yards back, replay the down; declined when the play is worse")
{
    GameSetup gs;
    gs.seed = 12;
    Game game = snap_ready(gs);
    GameState before = game.state();
    PassReport r;
    r.outcome = PassOutcome::Run;
    r.run = true;
    r.yards = 6;
    r.end_time = 5;
    r.off_foul = Foul::OffensiveHolding;
    game.apply(r);
    const int lost = std::min(10, before.yardline / 2);
    CHECK(game.state().yardline == before.yardline - lost);
    CHECK(game.state().down == before.down);
    CHECK(game.state().distance == before.distance + lost);

    // An interception with a hold: the defence keeps the ball.
    game.setup_for_next();
    before = game.state();
    PassReport pick;
    pick.outcome = PassOutcome::Interception;
    pick.air_yards = 12;
    pick.end_time = 3;
    pick.off_foul = Foul::OffensiveHolding;
    game.apply(pick);
    CHECK(game.state().offense != before.offense);
}

TEST_CASE("a defensive foul is declined on a touchdown; offsetting fouls replay the down")
{
    GameSetup gs;
    gs.seed = 13;
    Game game = snap_ready(gs);
    const GameState before = game.state();
    PassReport td;
    td.outcome = PassOutcome::Complete;
    td.touchdown = true;
    td.yards = Scalar(100 - before.yardline);
    td.end_time = 6;
    td.def_foul = Foul::DefensiveHolding;
    game.apply(td);
    CHECK(game.state().score[std::size_t(before.offense)] >= 6);

    GameSetup gs2;
    gs2.seed = 14;
    Game g2 = snap_ready(gs2);
    const GameState b2 = g2.state();
    PassReport both;
    both.outcome = PassOutcome::Complete;
    both.yards = 15;
    both.end_time = 4;
    both.off_foul = Foul::OffensivePI;
    both.def_foul = Foul::DefensiveHolding;
    g2.apply(both);
    CHECK(g2.state().yardline == b2.yardline);
    CHECK(g2.state().down == b2.down);
    CHECK(g2.state().distance == b2.distance);
}

TEST_CASE("games with penalties stay deterministic")
{
    GameSetup gs;
    gs.seed = 99;
    Game a(gs), b(gs);
    a.play_all();
    b.play_all();
    CHECK(a.hash() == b.hash());
}
