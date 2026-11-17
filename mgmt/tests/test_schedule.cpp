#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/schedule.h"

using namespace fmgmt;

namespace {

std::string fingerprint(const Schedule& s)
{
    std::string f;
    for (const auto& g : s.games) f += std::to_string(g.week) + g.home + "@" + g.away + ";";
    return f;
}

void expect_clean(const League& L, const Schedule& s)
{
    const auto problems = check_schedule(L, s);
    for (const auto& p : problems) MESSAGE(p);
    CHECK(problems.empty());
}

Json small_config(const std::string& id, const Json& conferences, int games, int playoffTeams, int byes, int weeksWindowLast, int maxByes)
{
    Json c;
    c["id"] = id;
    c["name"] = id;
    c["rules"] = "classic-pro";
    c["rulesOverrides"] = {{"leagueAndCap", {{"seasonGames", games}, {"playoffTeams", playoffTeams}, {"playoffByes", 0}, {"tradeDeadlineWeek", 6}}}};
    c["scheduleOverrides"] = {{"byesPerTeam", byes}, {"byeWindow", {1, weeksWindowLast}}, {"maxByesPerWeek", maxByes}};
    c["conferences"] = conferences;
    return c;
}

} // namespace

TEST_CASE("schedule: default 32 uses the rotation formula and meets every rule")
{
    const League L = load_league(DataDir(), "default-32");
    CHECK(rotation_formula_applies(L));
    Rng rng(2027);
    const Schedule s = make_schedule(L, 2027, {}, rng);
    CHECK(s.method == "rotation");
    CHECK(s.weeks == 17);
    CHECK(s.games.size() == 256);
    expect_clean(L, s);
    for (const auto& t : L.teams) {
        int home = 0;
        std::map<std::string, int> kinds;
        for (const Game* g : s.games_of(t.id)) {
            home += g->home == t.id;
            kinds[g->kind]++;
        }
        CHECK(home == 8);
        CHECK(kinds["division"] == 6);
        CHECK(kinds["conference_rotation"] == 4);
        CHECK(kinds["interconference_rotation"] == 4);
        CHECK(kinds["same_place"] == 2);
        REQUIRE(s.byes.count(t.id));
        CHECK(s.byes.at(t.id).size() == 1);
    }
}

TEST_CASE("schedule: rotation covers every own-conference division over three years and the other conference over four")
{
    const League L = load_league(DataDir(), "default-32");
    std::set<std::string> seenConf, seenInter;
    for (int y = 0; y < 4; ++y) {
        Rng rng(5);
        const Schedule s = make_schedule(L, L.firstSeason + y, {}, rng);
        expect_clean(L, s);
        for (const auto& g : s.games) {
            const auto& dh = L.team(g.home).divisionId;
            const auto& da = L.team(g.away).divisionId;
            const std::string key = dh < da ? dh + "|" + da : da + "|" + dh;
            if (g.kind == "conference_rotation" && y < 3) seenConf.insert(key);
            if (g.kind == "interconference_rotation") seenInter.insert(key);
        }
    }
    CHECK(seenConf.size() == 12); // 2 conferences x C(4,2) division pairs
    CHECK(seenInter.size() == 16); // 4 x 4 cross-conference division pairs
}

TEST_CASE("schedule: same-place games follow last season's division finish")
{
    const League L = load_league(DataDir(), "default-32");
    std::map<std::string, int> finish;
    for (const auto& d : L.divisions)
        for (std::size_t i = 0; i < d.teams.size(); ++i) finish[d.teams[i]] = static_cast<int>(i) + 1;
    Rng rng(11);
    const Schedule s = make_schedule(L, 2027, finish, rng);
    for (const auto& g : s.games)
        if (g.kind == "same_place") CHECK(finish[g.home] == finish[g.away]);
}

TEST_CASE("schedule: same seed gives the same schedule; another seed a different one")
{
    const League L = load_league(DataDir(), "default-32");
    Rng a(1), b(1), c(2);
    const Schedule sa = make_schedule(L, 2027, {}, a);
    const Schedule sb = make_schedule(L, 2027, {}, b);
    const Schedule sc = make_schedule(L, 2027, {}, c);
    CHECK(fingerprint(sa) == fingerprint(sb));
    CHECK(fingerprint(sa) != fingerprint(sc));
}

TEST_CASE("schedule: no back-to-back transatlantic trips, checked directly for every team")
{
    const League L = load_league(DataDir(), "default-32");
    for (std::uint64_t seed : {3u, 4u, 5u}) {
        Rng rng(seed);
        const Schedule s = make_schedule(L, 2027, {}, rng);
        int trips = 0;
        for (const auto& t : L.teams) {
            const auto games = s.games_of(t.id);
            for (std::size_t i = 0; i < games.size(); ++i) {
                const bool tripNow = games[i]->away == t.id && games[i]->transatlantic;
                trips += tripNow;
                if (i > 0 && tripNow) CHECK_FALSE((games[i - 1]->away == t.id && games[i - 1]->transatlantic));
            }
        }
        CHECK(trips > 0);
    }
}

TEST_CASE("schedule: the 8-team stage-4 league plays everyone twice with no byes")
{
    const League L = load_league(DataDir(), "stage4-8");
    CHECK_FALSE(rotation_formula_applies(L));
    Rng rng(9);
    const Schedule s = make_schedule(L, 2027, {}, rng);
    CHECK(s.method == "balanced");
    CHECK(s.weeks == 14);
    expect_clean(L, s);
    for (const auto& t : L.teams) {
        std::map<std::string, int> opp;
        int home = 0;
        for (const Game* g : s.games_of(t.id)) {
            opp[g->home == t.id ? g->away : g->home]++;
            home += g->home == t.id;
        }
        CHECK(opp.size() == 7);
        for (const auto& [o, k] : opp) CHECK(k == 2);
        CHECK(home == 7);
        CHECK(s.byes.count(t.id) == 0);
    }
}

TEST_CASE("schedule: balanced fallback for an odd-sized league (9 teams, uneven divisions)")
{
    const Json conf = Json::parse(R"([
      {"id": "A", "name": "A", "divisions": [{"id": "A1", "name": "A1", "teams": ["NY", "BOS", "PHI"]}, {"id": "A2", "name": "A2", "teams": ["PIT", "CLE"]}]},
      {"id": "B", "name": "B", "divisions": [{"id": "B1", "name": "B1", "teams": ["CHI", "DET"]}, {"id": "B2", "name": "B2", "teams": ["LA", "BAY"]}]}
    ])");
    const League L = load_league_config(DataDir(), small_config("test-9", conf, 12, 4, 2, 14, 3));
    CHECK(L.team_count() == 9);
    Rng rng(21);
    const Schedule s = make_schedule(L, 2027, {}, rng);
    CHECK(s.method == "balanced");
    expect_clean(L, s);
    for (const auto& t : L.teams) {
        std::map<std::string, int> opp;
        for (const Game* g : s.games_of(t.id)) opp[g->home == t.id ? g->away : g->home]++;
        int lo = 99, hi = 0;
        for (const auto& [o, k] : opp)
            if (!L.same_division(o, t.id)) { lo = std::min(lo, k); hi = std::max(hi, k); }
        CHECK(hi - lo <= 1); // the rest is spread evenly
        CHECK(s.byes.at(t.id).size() == 2);
    }
}

TEST_CASE("schedule: a 24-team league (2 x 4 x 3) uses the balanced generator with one bye")
{
    Json conf = Json::array();
    const char* ids[2][4][3] = {{{"NY", "BOS", "PHI"}, {"DC", "BAL", "PIT"}, {"MIA", "ATL", "CAR"}, {"LON", "MUN", "PAR"}},
                                {{"CHI", "DET", "MIN"}, {"KC", "STL", "DEN"}, {"DAL", "HOU", "NO"}, {"LA", "BAY", "SEA"}}};
    for (int c = 0; c < 2; ++c) {
        Json cc = {{"id", c ? "W" : "E"}, {"name", c ? "W" : "E"}, {"divisions", Json::array()}};
        for (int d = 0; d < 4; ++d) {
            Json dd = {{"id", std::string(c ? "W" : "E") + std::to_string(d)}, {"name", "D" + std::to_string(d)}, {"teams", Json::array()}};
            for (int t = 0; t < 3; ++t) dd["teams"].push_back(ids[c][d][t]);
            cc["divisions"].push_back(dd);
        }
        conf.push_back(cc);
    }
    Json cfg = small_config("test-24", conf, 16, 12, 1, 14, 6);
    cfg["rulesOverrides"]["leagueAndCap"]["playoffByes"] = 2;
    cfg["scheduleOverrides"]["byeWindow"] = {5, 14};
    const League L = load_league_config(DataDir(), cfg);
    Rng rng(4);
    const Schedule s = make_schedule(L, 2027, {}, rng);
    CHECK(s.method == "balanced");
    CHECK(s.weeks == 17);
    expect_clean(L, s);
}

TEST_CASE("schedule: twelve seasons in a row all meet every rule (rotation cycles, varied finishes)")
{
    const League L = load_league(DataDir(), "default-32");
    Rng rng(77);
    std::map<std::string, int> finish;
    for (int y = 0; y < 12; ++y) {
        const Schedule s = make_schedule(L, L.firstSeason + y, finish, rng);
        expect_clean(L, s);
        // a made-up finish order for next year's same-place games
        for (const auto& d : L.divisions) {
            std::vector<std::string> order = d.teams;
            rng.shuffle(order);
            for (std::size_t i = 0; i < order.size(); ++i) finish[order[i]] = static_cast<int>(i) + 1;
        }
    }
}
