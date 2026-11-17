#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/league.h"

using namespace fmgmt;

TEST_CASE("league: default 32 loads with the design's alignment")
{
    const League L = load_league(DataDir(), "default-32");
    CHECK(L.name == "Football League of America");
    CHECK(L.team_count() == 32);
    CHECK(L.conferences.size() == 2);
    CHECK(L.divisions.size() == 8);
    for (const auto& d : L.divisions) CHECK(d.teams.size() == 4);
    // The four European teams share one division (design Q6).
    const auto& eur = L.division(L.team("LON").divisionId);
    CHECK(eur.name == "Europe");
    for (const auto& t : eur.teams) CHECK(L.city_of(t).region == "europe");
    CHECK(L.team("CAR").fullName == "Carolina Charm");
    CHECK(L.team("DC").fullName == "DC Statesmen");
    CHECK(L.team("CLE").rivalId == "PIT");
    CHECK(L.team("CLE").rivalFromData);
    // 25 US, 2 Canada, 1 Mexico, 4 Europe (design #12)
    std::map<std::string, int> byCountry;
    for (const auto& t : L.teams) byCountry[L.city_of(t.id).country]++;
    CHECK(byCountry["USA"] == 25);
    CHECK(byCountry["Canada"] == 2);
    CHECK(byCountry["Mexico"] == 1);
    CHECK(byCountry["UK"] + byCountry["Germany"] + byCountry["France"] + byCountry["Spain"] == 4);
    CHECK(L.city_of("DEN").altitudeM > 1500);
    CHECK(L.city_of("MEX").altitudeM > 2000);
    CHECK(L.team("DET").stadium.roof == "dome");
}

TEST_CASE("league: every team has a unique colour pair within its division")
{
    const League L = load_league(DataDir(), "default-32");
    for (const auto& d : L.divisions) {
        std::set<std::string> primaries;
        for (const auto& t : d.teams) primaries.insert(L.team(t).primary);
        CHECK(primaries.size() == d.teams.size());
    }
}

TEST_CASE("league: travel distances, tiers and the transatlantic flag")
{
    const League L = load_league(DataDir(), "default-32");
    CHECK(L.distance_km("NY", "BOS") == doctest::Approx(306).epsilon(0.05));
    CHECK(L.tier_for(L.distance_km("NY", "BOS")).id == "local");
    CHECK(L.tier_for(L.distance_km("NY", "LA")).id == "cross_country");
    CHECK(L.tier_for(L.distance_km("NY", "LON")).id == "intercontinental");
    CHECK(L.transatlantic("NY", "LON"));
    CHECK(L.transatlantic("MUN", "VAN"));
    CHECK_FALSE(L.transatlantic("LON", "PAR"));
    CHECK_FALSE(L.transatlantic("NY", "MEX"));
}

TEST_CASE("league: the 8-team stage-4 league is just another configuration")
{
    const League L = load_league(DataDir(), "stage4-8");
    CHECK(L.team_count() == 8);
    CHECK(L.rules.leagueAndCap.seasonGames == 14);
    CHECK(L.rules.leagueAndCap.playoffTeams == 4);
    CHECK(L.schedule.byesPerTeam == 0);
    CHECK(L.seeds_per_conference() == 2);
    // A rival outside the league is replaced by a division mate.
    CHECK(L.team("PIT").rivalId == "CLE");
    CHECK(L.team("LA").rivalId == "BAY");
    for (const auto& t : L.teams) CHECK(L.team_index(t.rivalId) >= 0);
}

TEST_CASE("league: unknown configuration names the ones that exist")
{
    try {
        load_league(DataDir(), "nope");
        FAIL("expected DataError");
    } catch (const DataError& e) {
        CHECK(std::string(e.what()).find("default-32") != std::string::npos);
    }
}
