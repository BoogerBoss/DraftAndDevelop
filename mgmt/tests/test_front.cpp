// The front (front.h): the narrow door for a game engine. Commands queue to its worker; snapshots are copies.
#include <doctest/doctest.h>

#include <chrono>
#include <thread>

#include "footballmgmt/front.h"
#include "footballmgmt/data.h"
#include "footballsim/passplay.h"

using namespace fmgmt;

namespace {

// Waits until the worker has nothing queued (or a minute passes).
FrontView settle(const Front& f)
{
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    for (;;) {
        FrontView v = f.snapshot();
        if (!v.busy || std::chrono::steady_clock::now() > until) return v;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

// Game day's holds through their to-dos: the chart's holes to the head coach, then the staff's 48 at the check-in;
// then today's stop is game day again
FrontView take_staff_48(Front& f, FrontView v)
{
    for (int round = 0; round < 3; ++round) {
        bool took = false;
        for (const auto& t : v.todos)
            if (t.kind == "depth_holes" || t.kind == "actives") {
                f.todo_accept(t.id);
                v = settle(f);
                took = true;
                break;
            }
        if (!took) break;
    }
    return v;
}

} // namespace

TEST_CASE("front: build a league, pick a team, Continue to game day and the recap")
{
    Front f;
    CHECK_FALSE(f.snapshot().ready);
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = 7301;
    f.new_league(o);
    CHECK(f.snapshot().busy); // queued: busy at once
    FrontView v = settle(f);
    REQUIRE(v.ready);
    CHECK(v.error.empty());
    CHECK(v.teams.size() == 8);
    CHECK_FALSE(v.chosen);

    f.advance(); // before a pick: refused, reported, nothing breaks
    v = settle(f);
    CHECK_FALSE(v.error.empty());

    const std::string pick = v.teams[2].id;
    f.choose_team(pick);
    v = settle(f);
    CHECK(v.chosen);
    CHECK(v.error.empty());
    CHECK(v.teamName == v.teams[2].name);
    CHECK_FALSE(v.nextStop.empty());

    // Continue until your first game has been played
    int guard = 0;
    while (v.lastGame.empty() && guard++ < 20) {
        const int before = v.version;
        f.advance();
        v = settle(f);
        CHECK(v.version > before);
        CHECK(v.error.empty());
        v = take_staff_48(f, v);
    }
    CHECK_FALSE(v.lastGame.empty());
    CHECK_FALSE(v.scores.empty());
    bool ours = false;
    for (const auto& g : v.scores) ours = ours || g.ours;
    CHECK(ours);
    CHECK(v.division.size() >= 2);
    CHECK_FALSE(v.record.empty());
}

TEST_CASE("front: destroying it while a Continue runs returns promptly")
{
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = 7302;
    auto f = std::make_unique<Front>();
    f->new_league(o);
    FrontView v = settle(*f);
    REQUIRE(v.ready);
    f->choose_team(v.teams[0].id);
    settle(*f);
    f->advance();
    f->advance();
    const auto a = std::chrono::steady_clock::now();
    f.reset();
    CHECK(std::chrono::duration<double>(std::chrono::steady_clock::now() - a).count() < 20.0);
}

namespace {

// Waits for the match to come out (or a minute).
std::shared_ptr<const FrontMatch> wait_match(Front& f)
{
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    while (std::chrono::steady_clock::now() < until) {
        if (auto m = f.take_match()) return m;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    return nullptr;
}

FrontView to_game_day(Front& f, std::uint64_t seed)
{
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = seed;
    f.new_league(o);
    FrontView v = settle(f);
    f.choose_team(v.teams[1].id);
    v = settle(f);
    for (int guard = 0; !v.canPlay && guard < 20; ++guard) {
        f.advance();
        v = settle(f);
        v = take_staff_48(f, v);
    }
    return v;
}

} // namespace

TEST_CASE("front: game day hands your game to the engine; the finished game is the league's result")
{
    Front f;
    FrontView v = to_game_day(f, 7303);
    REQUIRE(v.canPlay);
    CHECK(v.matchup.rfind("Week ", 0) == 0);
    CHECK_FALSE(f.take_match()); // nothing out before play_game

    f.play_game();
    auto m = wait_match(f);
    REQUIRE(m);
    CHECK_FALSE(f.take_match()); // handed out once
    CHECK(f.snapshot().playing);
    CHECK_FALSE(m->setup.fast.on); // a game you play is full mode
    CHECK(m->setup.teams[static_cast<std::size_t>(m->you)].name == v.teamName);
    CHECK(m->title == v.matchup);

    // The engine's loop: snap by snap with the AI's calls, the tracker watching (as the 3D director does)
    fsim::Game game(m->setup);
    SimGameTracker t(game);
    for (int guard = 0; guard < 400 && !game.over(); ++guard) {
        const fsim::PassSetup s = game.setup_for_next();
        t.observe(game);
        if (game.over() || !game.pending()) continue;
        game.apply(fsim::PassPlay(s).run());
        t.observe(game);
    }
    REQUIRE(game.over());
    int q0 = 0, q1 = 0;
    for (int q = 0; q < 5; ++q) {
        q0 += t.quarters()[0][static_cast<std::size_t>(q)];
        q1 += t.quarters()[1][static_cast<std::size_t>(q)];
    }
    CHECK(q0 == game.state().score[0]); // every point counted in some quarter
    CHECK(q1 == game.state().score[1]);
    f.finish_match(game, t);
    v = settle(f);
    CHECK(v.error.empty());
    CHECK_FALSE(v.playing);
    CHECK_FALSE(v.canPlay); // the Continue went on past game day
    REQUIRE_FALSE(v.lastGame.empty());
    // the league kept the score you played (a tie the regular season allows stays a tie)
    const std::string home = std::to_string(game.state().score[0]), away = std::to_string(game.state().score[1]);
    CHECK(v.lastGame.find(m->away + " " + away + " at " + m->home + " " + home) != std::string::npos);
}

TEST_CASE("front: a match the engine gives up on is simmed; closing mid-match returns [slow]")
{
    {
        Front f;
        FrontView v = to_game_day(f, 7304);
        REQUIRE(v.canPlay);
        f.play_game();
        auto m = wait_match(f);
        REQUIRE(m);
        f.cancel_match();
        v = settle(f);
        CHECK(v.error.empty());
        CHECK_FALSE(v.lastGame.empty());
    }
    auto f = std::make_unique<Front>();
    FrontView v = to_game_day(*f, 7305);
    REQUIRE(v.canPlay);
    f->play_game();
    REQUIRE(wait_match(*f));
    const auto t0 = std::chrono::steady_clock::now();
    f.reset(); // the match is out: closing sims it and ends the day
    CHECK(std::chrono::steady_clock::now() - t0 < std::chrono::seconds(20));
}

TEST_CASE("front: the data folder can be named (a packaged game's copy); a wrong one is reported")
{
    {
        Front f;
        FrontOptions o;
        o.config = "stage4-8";
        o.seed = 7306;
        o.dataDir = DataDir::default_root(); // the same folder, named
        f.new_league(o);
        const FrontView v = settle(f);
        CHECK(v.ready);
        CHECK(v.error.empty());
        CHECK(v.teams.size() == 8);
    }
    Front f;
    FrontOptions o;
    o.config = "stage4-8";
    o.dataDir = DataDir::default_root() + "/no-such-folder";
    f.new_league(o);
    const FrontView v = settle(f);
    CHECK_FALSE(v.ready);
    CHECK(v.error.find("no league data") != std::string::npos);
}
