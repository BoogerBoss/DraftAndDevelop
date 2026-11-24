// The front (front.h): the narrow door for a game engine. Commands queue to its worker; snapshots are copies.
#include <doctest/doctest.h>

#include <chrono>
#include <thread>

#include "footballmgmt/front.h"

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
