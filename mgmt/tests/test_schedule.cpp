#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/dates.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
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

// The default 32-team alignment with a longer season (the Modern preset's 17 games, #18's 18-20).
League league_with_games(int games)
{
    Json cfg = DataDir().load("league/configs/default-32.json");
    cfg["id"] = "test-32-" + std::to_string(games);
    cfg["rulesOverrides"]["leagueAndCap"]["seasonGames"] = games;
    return load_league_config(DataDir(), cfg);
}

bool europe_team(const League& L, const std::string& t) { return L.city_of(t).region == "europe"; }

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

TEST_CASE("schedule: European road blocks - North American clubs' European away games back to back, European swings of 2-3 (#132 Q7)")
{
    // replaces the old "no back-to-back transatlantic trips" test: back-to-back trips on the same side are now one trip
    for (int games : {16, 17}) {
        const League L = league_with_games(games);
        for (std::uint64_t seed : {3u, 4u, 5u}) {
            INFO(games << " games, seed " << seed);
            Rng rng(seed);
            const Schedule s = make_schedule(L, 2027, {}, rng);
            expect_clean(L, s);
            int blocks = 0, swings = 0;
            for (const auto& t : L.teams) {
                const bool eu = europe_team(L, t.id);
                int far = 0;
                for (const Game* g : s.games_of(t.id)) far += far_side(L, *g, t.id) ? 1 : 0;
                const auto trips = team_trips(L, s, t.id);
                int singles = 0;
                for (const auto& tr : trips) {
                    CHECK(tr.games <= L.schedule.maxTripGames);
                    CHECK(tr.lastWeek - tr.firstWeek + 1 == tr.games); // consecutive weeks: a bye ends a trip
                    if (eu) {
                        CHECK(tr.games <= L.schedule.europeSwingMax);
                        if (far >= L.schedule.europeSwingMin) CHECK(tr.games >= L.schedule.europeSwingMin);
                        swings += tr.games >= 2 ? 1 : 0;
                    } else {
                        CHECK(tr.games <= L.schedule.northAmericaTrip);
                        singles += tr.games < L.schedule.northAmericaTrip ? 1 : 0;
                        blocks += tr.games == L.schedule.northAmericaTrip ? 1 : 0;
                    }
                }
                if (!eu) CHECK(singles <= far % L.schedule.northAmericaTrip); // the odd one out only
                CHECK(check_road_blocks(L, s, t.id).empty());
            }
            CHECK(blocks > 0); // North American clubs do play 2-game blocks in Europe
            CHECK(swings > 0);
        }
    }
}

TEST_CASE("schedule: the travel penalty only on the flights out and home - a hop inside a road block flies from the last city (#132 Q7)")
{
    const League L = league_with_games(17);
    Rng rng(8);
    const Schedule s = make_schedule(L, 2027, {}, rng);
    int hops = 0;
    for (const auto& t : L.teams) {
        const auto games = s.games_of(t.id);
        for (std::size_t i = 0; i < games.size(); ++i) {
            const TripLeg leg = trip_leg(L, s, *games[i], t.id);
            if (!on_road(*games[i], t.id)) {
                CHECK_FALSE(leg.travels); // a home game flies nowhere
                continue;
            }
            CHECK(leg.travels);
            const bool carriesOn = i > 0 && games[i - 1]->week == games[i]->week - 1 && far_side(L, *games[i - 1], t.id) && far_side(L, *games[i], t.id);
            CHECK(leg.fromAbroad == carriesOn);
            if (carriesOn) {
                ++hops;
                CHECK_FALSE(leg.crosses);                                   // no transatlantic flight inside a trip
                CHECK(leg.km < L.distance_km(t.id, games[i]->home));        // the hop is shorter than the flight from home
            } else if (far_side(L, *games[i], t.id)) {
                CHECK(leg.crosses);                                         // the flight out
                CHECK(leg.km == doctest::Approx(L.distance_km(t.id, games[i]->home)).epsilon(0.001));
            }
        }
    }
    CHECK(hops > 0);
}

TEST_CASE("schedule: the travel penalty in the season - a block's second game pays the hop, not the ocean [slow]")
{
    Franchise f(DataDir(), {"default-32", 1321});
    const World& w = f.w();
    const Schedule& s = w.season.schedule;
    int checked = 0;
    for (const auto& t : w.L.teams) {
        const auto games = s.games_of(t.id);
        for (std::size_t i = 1; i < games.size(); ++i) {
            const Game& a = *games[i - 1];
            const Game& b = *games[i];
            if (a.away != t.id || b.away != t.id || !a.site.empty() || !b.site.empty() || b.week != a.week + 1) continue;
            if (!far_side(w.L, a, t.id) || !far_side(w.L, b, t.id)) continue;
            // a must open the trip (a swing can run three games: its middle game is itself a hop)
            if (i >= 2 && games[i - 2]->week == a.week - 1 && far_side(w.L, *games[i - 2], t.id)) continue;
            const double out = travel_penalty(w, a, t.id), hop = travel_penalty(w, b, t.id);
            CHECK(out == doctest::Approx(travel_penalty(w, a.home, a.away))); // the flight out: the old trip penalty
            CHECK(hop < out);                                                  // the hop: far less than an ocean
            CHECK(hop <= travel_penalty(w, b.home, b.away));
            ++checked;
        }
    }
    CHECK(checked > 0);
}

TEST_CASE("schedule: 17 games - one more same-place game against the other conference's rotating division, home 9 / 8 alternating by conference (#132 Q1)")
{
    const League L = league_with_games(17);
    REQUIRE(rotation_formula_applies(L));
    std::map<std::string, int> finish;
    for (const auto& d : L.divisions)
        for (std::size_t i = 0; i < d.teams.size(); ++i) finish[d.teams[i]] = static_cast<int>(i) + 1;
    for (int y = 0; y < 4; ++y) {
        INFO("year " << y);
        Rng rng(40 + static_cast<std::uint64_t>(y));
        const Schedule s = make_schedule(L, L.firstSeason + y, finish, rng);
        CHECK(s.method == "rotation");
        CHECK(s.weeks == 18);
        CHECK(s.games.size() == 272);
        expect_clean(L, s);
        const std::string& hosts = L.conferences[static_cast<std::size_t>(y % 2)].id; // the first conference hosts in even years
        for (const auto& t : L.teams) {
            int home = 0, extra = 0;
            for (const Game* g : s.games_of(t.id)) {
                home += g->home == t.id ? 1 : 0;
                if (g->kind != "interconference_same_place") continue;
                ++extra;
                const std::string& o = g->home == t.id ? g->away : g->home;
                CHECK_FALSE(L.same_conference(o, t.id));
                CHECK(finish[o] == finish[t.id]);
                // the division it plays in full two years on (the 4-year cycle), never this year's
                for (const Game* h : s.games_of(t.id))
                    if (h->kind == "interconference_rotation") CHECK(L.team(h->home == t.id ? h->away : h->home).divisionId != L.team(o).divisionId);
            }
            CHECK(extra == 1);
            CHECK(home == (t.conferenceId == hosts ? 9 : 8));
        }
    }
}

TEST_CASE("schedule: 17 games - the cycles complete over 3 and 4 years; division twice every season")
{
    const League L = league_with_games(17);
    std::map<std::string, std::set<std::string>> conf, inter;
    for (int y = 0; y < 4; ++y) {
        Rng rng(5);
        const Schedule s = make_schedule(L, L.firstSeason + y, {}, rng);
        expect_clean(L, s);
        for (const auto& t : L.teams) {
            std::map<std::string, int> rivals;
            for (const Game* g : s.games_of(t.id)) {
                const std::string& o = g->home == t.id ? g->away : g->home;
                if (L.same_division(o, t.id)) rivals[o]++;
                if (g->kind == "conference_rotation" && y < 3) conf[t.id].insert(L.team(o).divisionId);
                if (g->kind == "interconference_rotation") inter[t.id].insert(L.team(o).divisionId);
            }
            CHECK(rivals.size() == 3);
            for (const auto& [o, k] : rivals) CHECK(k == 2);
        }
    }
    for (const auto& t : L.teams) {
        CHECK(conf[t.id].size() == 3);  // every other own-conference division over 3 years
        CHECK(inter[t.id].size() == 4); // every other-conference division over 4 years
    }
}

TEST_CASE("schedule: every team opens with two division games and closes with two (#132 Q3, always)")
{
    for (int games : {16, 17}) {
        const League L = league_with_games(games);
        for (std::uint64_t seed : {1u, 2u, 3u}) {
            Rng rng(seed);
            const Schedule s = make_schedule(L, 2028, {}, rng);
            for (const auto& t : L.teams)
                for (const Game* g : s.games_of(t.id))
                    if (g->week <= 2 || g->week > s.weeks - 2) CHECK(L.same_division(g->home, g->away));
            for (const auto& t : L.teams) {
                std::set<int> wks;
                for (const Game* g : s.games_of(t.id)) wks.insert(g->week);
                for (int w : {1, 2, s.weeks - 1, s.weeks}) CHECK(wks.count(w)); // no bye in those weeks
            }
        }
    }
}

TEST_CASE("schedule: slots - one Thursday at most, never a road Thursday after a road game, primetime capped (#132 Q2)")
{
    const League L = league_with_games(17);
    const int cap = L.schedule.slots.value("primetimeCap", 5);
    for (std::uint64_t seed : {11u, 12u, 13u}) {
        Rng rng(seed);
        const Schedule s = make_schedule(L, 2027, {}, rng);
        std::map<int, int> thursdays, sundayNights, mondays;
        for (const auto& g : s.games) {
            thursdays[g.week] += g.slot == "thursday" ? 1 : 0;
            sundayNights[g.week] += g.slot == "sunday_night" ? 1 : 0;
            mondays[g.week] += g.slot == "monday" ? 1 : 0;
            if (L.city_of(g.home).region == "europe") CHECK_FALSE(is_primetime(g.slot)); // a European evening is never primetime
        }
        for (const auto& [w, k] : thursdays) CHECK(k <= 1);
        for (const auto& [w, k] : sundayNights) CHECK(k <= 1);
        for (const auto& [w, k] : mondays) CHECK(k <= 2);
        CHECK(thursdays[s.weeks] == 0); // no Thursday night in the last week
        int primeGames = 0;
        for (const auto& t : L.teams) {
            const auto games = s.games_of(t.id);
            int thu = 0, prime = 0;
            for (std::size_t i = 0; i < games.size(); ++i) {
                thu += is_thursday(games[i]->slot) ? 1 : 0;
                prime += is_primetime(games[i]->slot) ? 1 : 0;
                if (is_thursday(games[i]->slot) && i > 0 && games[i - 1]->week == games[i]->week - 1) {
                    CHECK_FALSE((on_road(*games[i], t.id) && on_road(*games[i - 1], t.id)));
                    CHECK(games[i - 1]->slot != "monday"); // never Monday night into Thursday
                    CHECK(short_week(L, s, *games[i], t.id));
                    CHECK(rest_days(L, s, *games[i], t.id) <= 5);
                }
            }
            CHECK(thu <= 1);
            CHECK(prime <= cap);
            primeGames += prime;
        }
        CHECK(primeGames > 0);
        // the holiday hosts get the holiday game when they are home that week
        const int hw = L.schedule.slots.at("holiday").value("week", 0);
        for (const auto& g : s.games)
            if (g.slot == "holiday") {
                CHECK(g.week == hw);
                CHECK(L.schedule.slots.at("holiday").at("hosts").dump().find("\"" + g.home + "\"") != std::string::npos);
            }
    }
}

TEST_CASE("schedule: flex moves a better game into Sunday night late in the season (#132 Q4)")
{
    const League L = league_with_games(17);
    Rng rng(21);
    Schedule s = make_schedule(L, 2027, {}, rng);
    const int week = s.weeks - 2;
    const Game* snf = nullptr;
    const Game* best = nullptr;
    for (const auto& g : s.games)
        if (g.week == week && g.slot == "sunday_night") snf = &g;
    REQUIRE(snf);
    std::map<std::string, int> prime;
    for (const auto& g : s.games)
        if (is_primetime(g.slot)) { prime[g.home]++; prime[g.away]++; }
    for (const auto& g : s.games)
        if (g.week == week && (g.slot == "sunday_early" || g.slot == "sunday_late") && L.city_of(g.home).region != "europe" &&
            prime[g.home] < L.schedule.slots.value("primetimeCap", 5) && prime[g.away] < L.schedule.slots.value("primetimeCap", 5))
            best = &g;
    REQUIRE(best);
    std::map<std::string, double> share;
    for (const auto& t : L.teams) share[t.id] = 0.3;
    share[best->home] = share[best->away] = 0.9; // the race: two 9-win-share teams
    const std::string bestId = best->id, snfId = snf->id;
    CHECK(flex_week(L, s, week, share) == bestId);
    for (const auto& g : s.games) {
        if (g.id == bestId) { CHECK(g.slot == "sunday_night"); CHECK(g.flexed); }
        if (g.id == snfId) CHECK(g.slot != "sunday_night");
    }
    CHECK(flex_week(L, s, week, share).empty()); // once a week
    expect_clean(L, s);
}

TEST_CASE("schedule: the fairness report - strength of schedule, rest, short weeks, primetime, miles (#132 Q5)")
{
    const League L = league_with_games(17);
    Rng rng(31);
    const Schedule s = make_schedule(L, 2028, {}, rng);
    std::map<std::string, double> last;
    for (std::size_t i = 0; i < L.teams.size(); ++i) last[L.teams[i].id] = static_cast<double>(i % 17) / 16.0;
    const ScheduleFairness f = schedule_fairness(L, s, last);
    REQUIRE(f.rows.size() == L.teams.size());
    int restSum = 0, prime = 0, primeGames = 0;
    for (const auto& g : s.games) primeGames += is_primetime(g.slot) ? 1 : 0;
    for (const auto& r : f.rows) {
        restSum += r.restDiff;
        prime += r.primetime;
        CHECK(r.sos > 0.0);
        CHECK(r.sos < 1.0);
        CHECK(r.miles > 0);
        CHECK(r.toughFrom >= 1);
        CHECK(r.toughTo >= r.toughFrom);
        CHECK(r.toughSos <= 1.0);
        if (europe_team(L, r.team)) CHECK(r.trips >= 1);
    }
    CHECK(restSum == 0);              // every day one team has over the other, the other lacks
    CHECK(prime == 2 * primeGames);
    CHECK(f.sosSd > 0);
    const Json j = fairness_json(f);
    CHECK(j.at("teams").size() == L.teams.size());
}

TEST_CASE("schedule: the release day is in mid-May; before it the dates are hidden (#132 Q6) [slow]")
{
    const YearData yd = load_year_data(DataDir());
    const LeagueYearDates y = resolve_year(yd, 2027, 3, 18, 4, 9);
    const CivilDate d = civil(y.day_of("schedule_release"));
    CHECK(d.month == 5);
    CHECK(d.day >= 8);
    CHECK(d.day <= 20);
    CHECK(y.day_of("schedule_release") > y.start);
    CHECK(y.day_of("schedule_release") < y.day_of("camp"));
    Franchise f(DataDir(), {"default-32", 1322});
    World& w = f.w();
    w.today = w.year.start;
    CHECK_FALSE(schedule_released(w));
    w.today = w.year.day_of("schedule_release");
    CHECK(schedule_released(w));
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
