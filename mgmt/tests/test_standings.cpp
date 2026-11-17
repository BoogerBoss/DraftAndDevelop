#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/schedule.h"
#include "footballmgmt/season.h"
#include "footballmgmt/standings.h"

using namespace fmgmt;

namespace {

// 16 teams: conference C1 = divisions D1 {A B C D} and D2 {E F G H}; C2 = D3, D4. 4 seeds per conference.
League test_league()
{
    const Json cfg = Json::parse(R"({
      "id": "test-16", "name": "test", "rules": "classic-pro",
      "rulesOverrides": {"leagueAndCap": {"seasonGames": 14, "playoffTeams": 8, "playoffByes": 0}},
      "scheduleOverrides": {"byesPerTeam": 0, "byeWindow": [1, 14]},
      "conferences": [
        {"id": "C1", "name": "One", "divisions": [
          {"id": "D1", "name": "D1", "teams": ["NY", "BOS", "PHI", "TOR"]},
          {"id": "D2", "name": "D2", "teams": ["DC", "BAL", "PIT", "CLE"]}]},
        {"id": "C2", "name": "Two", "divisions": [
          {"id": "D3", "name": "D3", "teams": ["CHI", "DET", "MIN", "CIN"]},
          {"id": "D4", "name": "D4", "teams": ["LA", "BAY", "SEA", "VAN"]}]}]})");
    return load_league_config(DataDir(), cfg);
}

struct Results {
    std::vector<GameResult> list;
    void win(const std::string& winner, const std::string& loser, int margin = 7)
    {
        list.push_back({"G" + std::to_string(list.size() + 1), 1, winner, loser, 20 + margin, 20});
    }
};

} // namespace

TEST_CASE("tiebreakers: data loads; every chain ends with a coin toss")
{
    const Tiebreakers tb = load_tiebreakers(DataDir());
    CHECK(tb.division.front() == "head_to_head");
    CHECK(tb.wildcard.front() == "head_to_head_sweep");
    CHECK(tb.division.back() == "coin_toss");
    CHECK(tb.label("strength_of_victory") == "strength of victory");
}

TEST_CASE("standings: 2-team division tie goes to head-to-head")
{
    const League L = test_league();
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Results r;
    // NY and BOS both 2-1; NY beat BOS.
    r.win("NY", "BOS");
    r.win("BOS", "PHI");
    r.win("BOS", "TOR");
    r.win("NY", "PHI");
    r.win("TOR", "NY");
    const Standings S = compute_standings(L, r.list, tb, 1);
    CHECK(S.of("NY").divRank == 1);
    CHECK(S.of("BOS").divRank == 2);
    CHECK(S.of("NY").divRankReason.find("head-to-head") != std::string::npos);
}

TEST_CASE("standings: 3-way division tie — head-to-head picks the winner, then the two left start over")
{
    const League L = test_league();
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Results r;
    // Among NY, BOS, PHI: NY 3-1, BOS 2-2, PHI 1-3.
    r.win("NY", "BOS"); r.win("NY", "BOS");
    r.win("NY", "PHI"); r.win("PHI", "NY");
    r.win("BOS", "PHI"); r.win("BOS", "PHI");
    // vs TOR: NY 1-1, BOS 2-0, PHI 2-0
    r.win("NY", "TOR"); r.win("TOR", "NY");
    r.win("BOS", "TOR"); r.win("BOS", "TOR");
    r.win("PHI", "TOR"); r.win("PHI", "TOR");
    // even the overall records out: NY 4-2, BOS 4-2, PHI 3-3 -> PHI +1 win, NY and BOS +1 loss each => all 4-3
    r.win("PHI", "DC");
    r.win("DC", "NY");
    r.win("DC", "BOS");
    const Standings S = compute_standings(L, r.list, tb, 1);
    CHECK(S.of("NY").record() == "4-3");
    CHECK(S.of("BOS").record() == "4-3");
    CHECK(S.of("PHI").record() == "4-3");
    CHECK(S.of("NY").divRank == 1);
    CHECK(S.of("BOS").divRank == 2); // beat PHI twice once the tie restarts with two teams
    CHECK(S.of("PHI").divRank == 3);
    CHECK(S.of("TOR").divRank == 4);
    CHECK(S.of("NY").divRankReason.find("head-to-head") != std::string::npos);
}

TEST_CASE("standings: 3-way tie with even head-to-head goes to division record, then conference record")
{
    const League L = test_league();
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Results r;
    // NY, BOS, PHI split every pair 1-1.
    r.win("NY", "BOS"); r.win("BOS", "NY");
    r.win("BOS", "PHI"); r.win("PHI", "BOS");
    r.win("NY", "PHI"); r.win("PHI", "NY");
    // vs TOR: NY 2-0, BOS 1-1, PHI 1-1 -> division records 4-2, 3-3, 3-3
    r.win("NY", "TOR"); r.win("NY", "TOR");
    r.win("BOS", "TOR"); r.win("TOR", "BOS");
    r.win("PHI", "TOR"); r.win("TOR", "PHI");
    // overall 4-3 each: NY loses to DC (conference); BOS beats DC (conference); PHI beats CHI (other conference)
    r.win("DC", "NY");
    r.win("BOS", "DC");
    r.win("PHI", "CHI");
    const Standings S = compute_standings(L, r.list, tb, 1);
    CHECK(S.of("NY").record() == S.of("BOS").record());
    CHECK(S.of("BOS").record() == S.of("PHI").record());
    CHECK(S.of("NY").divRank == 1);
    CHECK(S.of("NY").divRankReason.find("division record") != std::string::npos);
    // BOS v PHI: head-to-head 1-1, division 3-3 each; common games: both 1-1 v NY and v TOR, DC and CHI
    // are not common -> conference record: BOS 4-3 (all conference) beats PHI 3-3.
    CHECK(S.of("BOS").divRank == 2);
    CHECK(S.of("BOS").divRankReason.find("conference record") != std::string::npos);
}

TEST_CASE("standings: a 4-way tie is fully ordered and the coin toss is deterministic")
{
    const League L = test_league();
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Results r;
    // Every pair in D1 splits 1-1: four-way tie at 3-3 with identical everything (equal margins).
    const std::vector<std::string> d = {"NY", "BOS", "PHI", "TOR"};
    for (std::size_t i = 0; i < d.size(); ++i)
        for (std::size_t j = i + 1; j < d.size(); ++j) { r.win(d[i], d[j]); r.win(d[j], d[i]); }
    const Standings a = compute_standings(L, r.list, tb, 42);
    const Standings b = compute_standings(L, r.list, tb, 42);
    std::set<int> ranks;
    for (const auto& t : d) {
        ranks.insert(a.of(t).divRank);
        CHECK(a.of(t).divRank == b.of(t).divRank);
    }
    CHECK(ranks == std::set<int>{1, 2, 3, 4});
    CHECK(a.of(d[0]).divRank > 0);
    bool coin = false;
    for (const auto& t : d) coin = coin || a.of(t).divRankReason.find("coin toss") != std::string::npos;
    CHECK(coin);
}

TEST_CASE("seeding: division winners first; a wild-card tie is cut to one team per division, then broken")
{
    const League L = test_league();
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Results r;
    r.win("NY", "TOR"); r.win("NY", "TOR"); r.win("NY", "TOR");     // NY 3-0 wins D1
    r.win("DC", "CLE"); r.win("DC", "CLE"); r.win("DC", "CLE");     // DC 3-0 wins D2
    r.win("BOS", "PHI"); r.win("BOS", "BAL"); r.win("DET", "BOS");  // BOS 2-1
    r.win("PHI", "CHI"); r.win("PHI", "DET");                       // PHI 2-1 (lost to BOS)
    r.win("BAL", "MIN"); r.win("BAL", "CIN");                       // BAL 2-1 (lost to BOS)
    r.win("CHI", "PIT"); r.win("MIN", "PIT");                       // PIT 0-2
    const Standings S = compute_standings(L, r.list, tb, 7);
    const auto& seeds = S.seeds.at("C1");
    REQUIRE(seeds.size() == 4);
    CHECK(std::set<std::string>{seeds[0], seeds[1]} == std::set<std::string>{"NY", "DC"});
    // BOS, PHI and BAL tie at 2-1. PHI drops out first (below BOS in their division); BOS beat BAL.
    CHECK(seeds[2] == "BOS");
    CHECK(S.of("BOS").seedReason.find("head-to-head") != std::string::npos);
    CHECK(S.of("BOS").seedReason.find("Philadelphia") != std::string::npos);
    // PHI v BAL: never met, conference records equal, too few common games -> strength of victory.
    CHECK(seeds[3] == "PHI");
    CHECK(S.of("PHI").seedReason.find("strength of victory") != std::string::npos);
    CHECK(S.of("BAL").seed == 0);
    CHECK(S.of(seeds[0]).seedReason.find("Won the") == 0);
    CHECK(S.of("BOS").seedReason.find("Wild card") == 0);
}
TEST_CASE("playoffs: 12 teams, top-2 byes, reseeding, neutral-site championship")
{
    const League L = load_league(DataDir(), "default-32");
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Rng rng(3);
    const Schedule s = make_schedule(L, 2027, {}, rng);
    std::vector<GameResult> res;
    for (const auto& g : s.games) {
        const int hs = 10 + rng.below(30), as = 10 + rng.below(30);
        res.push_back({g.id, g.week, g.home, g.away, hs, as == hs ? as + 1 : as});
    }
    const Standings S = compute_standings(L, res, tb, 3);
    for (const auto& c : L.conferences) CHECK(S.seeds.at(c.id).size() == 6);
    int seeded = 0;
    for (const auto& r : S.teams) seeded += r.seed > 0;
    CHECK(seeded == 12);
    // every division winner is seeded 1-4
    for (const auto& r : S.teams)
        if (r.divRank == 1) { CHECK(r.seed >= 1); CHECK(r.seed <= 4); }

    // Higher seed always wins: the bracket is fully predictable.
    std::map<std::string, int> seedOf;
    for (const auto& r : S.teams) seedOf[r.teamId] = r.seed;
    const Bracket B = run_playoffs(L, S, 2027, [&](const std::string& h, const std::string& a, bool) {
        return seedOf[h] <= seedOf[a] ? std::pair{24, 17} : std::pair{17, 24};
    });
    REQUIRE(B.rounds.size() == 7); // 3 conference rounds x 2 + the championship
    CHECK(B.rounds[0].name == "Wild card");
    CHECK(B.rounds[0].games.size() == 2);
    CHECK(B.rounds[2].name == "Divisional");
    CHECK(B.rounds[4].name == "Conference championship");
    CHECK(B.rounds[6].name == "World Championship");
    CHECK(B.rounds[6].games[0].neutral);
    // Wild card: 3 v 6 and 4 v 5; top 2 seeds do not play.
    for (const auto& g : B.rounds[0].games) {
        CHECK(seedOf[g.home] + seedOf[g.away] == 9);
        CHECK(seedOf[g.home] < seedOf[g.away]);
    }
    // Divisional (reseeded): 1 hosts the lowest remaining (4), 2 hosts 3.
    for (const auto& g : B.rounds[2].games) CHECK(seedOf[g.home] + seedOf[g.away] == 5);
    CHECK(seedOf[B.champion] == 1);
}

TEST_CASE("playoffs: the 8-team league plays a conference final and a championship")
{
    const League L = load_league(DataDir(), "stage4-8");
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Rng rng(8);
    const Schedule s = make_schedule(L, 2027, {}, rng);
    std::vector<GameResult> res;
    for (const auto& g : s.games) res.push_back({g.id, g.week, g.home, g.away, 21 + rng.below(10), 14 + rng.below(10)});
    const Standings S = compute_standings(L, res, tb, 8);
    const Bracket B = run_playoffs(L, S, 2027, [&](const std::string&, const std::string&, bool) { return std::pair{20, 13}; });
    REQUIRE(B.rounds.size() == 3);
    CHECK(B.rounds[0].name == "Conference championship");
    CHECK(B.rounds[2].name == "World Championship");
    CHECK_FALSE(B.champion.empty());
}

TEST_CASE("tiebreakers: the two pro procedures are complete (12 division steps, 11 wild-card steps)")
{
    const Tiebreakers tb = load_tiebreakers(DataDir());
    CHECK(tb.division.size() == 12);
    CHECK(tb.wildcard.size() == 11);
    auto pos = [](const std::vector<std::string>& v, const char* s) { return std::find(v.begin(), v.end(), s) - v.begin(); };
    // wild card: conference record comes before common games; division: the other way round
    CHECK(pos(tb.wildcard, "conference_record") < pos(tb.wildcard, "common_games"));
    CHECK(pos(tb.division, "common_games") < pos(tb.division, "conference_record"));
    CHECK(tb.commonMinWildcard == 4);
    CHECK(pos(tb.division, "net_touchdowns") == 10);
    CHECK(pos(tb.wildcard, "combined_rank_conference") == 5);
}

TEST_CASE("standings: a tie that survives every points step goes to net touchdowns")
{
    const League L = test_league();
    const Tiebreakers tb = load_tiebreakers(DataDir());
    std::vector<GameResult> list;
    // NY and BOS both beat PHI 27-20; NY with 3 touchdowns, BOS with 1 (and field goals). Same everything else.
    GameResult a{"G1", 1, "NY", "PHI", 27, 20};
    a.homeTd = 3; a.awayTd = 2;
    GameResult b{"G2", 2, "BOS", "PHI", 27, 20};
    b.homeTd = 1; b.awayTd = 2;
    list = {a, b};
    const Standings S = compute_standings(L, list, tb, 1);
    CHECK(S.of("NY").divRank == 1);
    CHECK(S.of("BOS").divRank == 2);
    CHECK(S.of("NY").divRankReason.find("net touchdowns") != std::string::npos);
}

TEST_CASE("standings: 3-way wild-card tie — each division cut to one club, then the wild-card procedure")
{
    const League L = test_league();
    const Tiebreakers tb = load_tiebreakers(DataDir());
    Results r;
    // Division winners: NY (D1) and DC (D2) with 3 wins each. BOS (D1), PHI (D1) and BAL (D2) finish 2-1;
    // BOS is above PHI in D1 (beat him), so the wild-card tie is BOS v BAL; BOS has the better conference record.
    r.win("NY", "TOR"); r.win("NY", "TOR"); r.win("NY", "CHI");
    r.win("DC", "CLE"); r.win("DC", "CLE"); r.win("DC", "CHI");
    r.win("BOS", "PHI"); r.win("BOS", "TOR"); r.win("CHI", "BOS");
    r.win("PHI", "TOR"); r.win("PHI", "TOR"); // and lost to BOS
    r.win("BAL", "CLE"); r.win("BAL", "DET"); r.win("PIT", "BAL"); r.win("CLE", "PIT");
    const Standings S = compute_standings(L, r.list, tb, 1);
    CHECK(S.of("BOS").record() == "2-1");
    CHECK(S.of("PHI").record() == "2-1");
    CHECK(S.of("BAL").record() == "2-1");
    CHECK(S.of("BOS").divRank < S.of("PHI").divRank);
    CHECK(S.of("BOS").seed == 3);
    CHECK(S.of("BOS").seedReason.find("conference record") != std::string::npos);
    CHECK(S.of("BOS").seedReason.find("finished above") != std::string::npos); // PHI, cut as lower in the division
    CHECK(S.of("PHI").seed == 4); // next spot: PHI v BAL, PHI has the better conference record (2-1 v 1-1)
    CHECK(S.of("BAL").seed == 0);
}

TEST_CASE("playoffs: reseeding vs a fixed bracket (rule setting)")
{
    DataDir dir;
    Json cfg = dir.load("league/configs/default-32.json");
    cfg["rulesOverrides"]["leagueAndCap"]["playoffReseed"] = false;
    const League fixed = load_league_config(dir, cfg);
    const SeasonResult s = play_full_season(fixed, load_tiebreakers(dir), load_placeholder_model(dir), 2027, {}, {}, 4242);
    for (const auto& c : fixed.conferences) {
        const auto& seeds = s.standings.seeds.at(c.id);
        std::vector<const PlayoffRound*> rounds;
        for (const auto& pr : s.bracket.rounds)
            if (pr.conference == c.id) rounds.push_back(&pr);
        REQUIRE(rounds.size() >= 2);
        const PlayoffRound* r1 = rounds[0];
        const PlayoffRound* r2 = rounds[1];
        std::string w45;
        for (const auto& g : r1->games)
            if ((g.home == seeds[3] && g.away == seeds[4]) || (g.home == seeds[4] && g.away == seeds[3])) w45 = g.winner;
        REQUIRE(!w45.empty());
        bool found = false;
        for (const auto& g : r2->games)
            if (g.home == seeds[0]) { CHECK(g.away == w45); found = true; } // fixed: the 1 seed meets the 4/5 winner
        CHECK(found);
    }
}