#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/season.h"

using namespace fmgmt;

TEST_CASE("season: the calendar-driven runner plays a full season and playoffs")
{
    const League L = load_league(DataDir(), "default-32");
    SeasonRunner run(L, DataDir(), 2027);
    run.play_season();
    REQUIRE(run.history().size() == 1);
    const SeasonResult& s = run.history().back();
    CHECK(s.season == 2027);
    CHECK(s.complete);
    CHECK(s.results.size() == 256);
    CHECK_FALSE(s.bracket.champion.empty());
    CHECK(s.bracket.rounds.back().name == "World Championship");
    CHECK(run.calendar().phase(run.now()).id == "playoffs");
    int seeded = 0;
    for (const auto& t : s.standings.teams) seeded += t.seed > 0;
    CHECK(seeded == 12);
}

TEST_CASE("season: deterministic — same seed same season; the runner equals the one-call version")
{
    const League L = load_league(DataDir(), "default-32");
    DataDir dir;
    SeasonRunner a(L, dir, 99), b(L, dir, 99), c(L, dir, 100);
    a.play_season();
    b.play_season();
    c.play_season();
    CHECK(season_hash(a.history()[0]) == season_hash(b.history()[0]));
    CHECK(season_hash(a.history()[0]) != season_hash(c.history()[0]));
    const SeasonResult full = play_full_season(L, load_tiebreakers(dir), load_placeholder_model(dir), 2027, {}, a.strength(), 99);
    CHECK(season_hash(full) == season_hash(a.history()[0]));
    // stepping one stop at a time or skipping to decisions gives the same season
    SeasonRunner d(L, dir, 99);
    while (d.history().empty()) d.sim_to_next_decision();
    CHECK(season_hash(d.history()[0]) == season_hash(a.history()[0]));
}

TEST_CASE("season: placeholder results look like football and follow strength")
{
    const League L = load_league(DataDir(), "default-32");
    DataDir dir;
    const auto tb = load_tiebreakers(dir);
    const auto m = load_placeholder_model(dir);
    double pts = 0, games = 0, homeWins = 0, decided = 0, ties = 0;
    double strongWins = 0, strongGames = 0;
    for (std::uint64_t seed = 1; seed <= 6; ++seed) {
        Rng rng(seed);
        const auto str = placeholder_strengths(L, m, rng);
        const SeasonResult s = play_full_season(L, tb, m, 2027, {}, str, seed);
        for (const auto& g : s.results) {
            pts += g.homeScore + g.awayScore;
            games += 2;
            if (g.homeScore == g.awayScore) { ++ties; continue; }
            ++decided;
            homeWins += g.homeScore > g.awayScore;
            const double d = str.at(g.home) - str.at(g.away);
            if (std::fabs(d) > 4) {
                ++strongGames;
                strongWins += (d > 0) == (g.homeScore > g.awayScore);
            }
        }
    }
    const double ppg = pts / games;
    MESSAGE("points per team-game " << ppg << ", home win " << homeWins / decided << ", stronger side wins " << strongWins / strongGames << ", ties " << ties);
    CHECK(ppg > 19);
    CHECK(ppg < 26);
    CHECK(homeWins / decided > 0.52);
    CHECK(homeWins / decided < 0.65);
    CHECK(strongWins / strongGames > 0.6);
    CHECK(ties / (games / 2) < 0.01);
}

TEST_CASE("season: the 8-team league runs through the same code")
{
    const League L = load_league(DataDir(), "stage4-8");
    SeasonRunner run(L, DataDir(), 4);
    run.play_season();
    REQUIRE(run.history().size() == 1);
    CHECK(run.history()[0].results.size() == 56);
    CHECK(run.history()[0].bracket.rounds.size() == 3);
}

TEST_CASE("season: three seasons in a row; the second schedule uses the first season's finish")
{
    const League L = load_league(DataDir(), "default-32");
    SeasonRunner run(L, DataDir(), 5);
    for (int i = 0; i < 3; ++i) run.play_season();
    REQUIRE(run.history().size() == 3);
    CHECK(run.history()[1].season == 2028);
    CHECK(run.history()[2].season == 2029);
    const auto finish = run.history()[0].standings.division_finish();
    for (const auto& g : run.history()[1].schedule.games)
        if (g.kind == "same_place") CHECK(finish.at(g.home) == finish.at(g.away));
}
