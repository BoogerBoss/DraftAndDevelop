// Group 10 M5: #84 the spring league - its teams and dates, who goes, the results, growth and tape, players leaving
// for an FLA deal, the pro scout's job, the Other leagues page.
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/spring_league.h"

using namespace fmgmt;

namespace {

int final_day(const World& w) { return spring_game_days(w).back(); }

} // namespace

TEST_CASE("spring84: 8 teams in cities without an FLA team, March to June inside the offseason")
{
    Franchise f(DataDir(), {"default-32", 8401});
    const World& w = f.w();
    const auto teams = spring_teams(w);
    REQUIRE(teams.size() == 8);
    std::set<std::string> fla, ids;
    for (const auto& t : w.L.teams) fla.insert(t.city);
    for (const auto& t : teams) {
        CHECK_FALSE(fla.count(t.city));
        CHECK(ids.insert(t.id).second);
        CHECK(spring_team_name(w, t.id) == t.city + " " + t.name);
    }
    const auto days = spring_game_days(w);
    REQUIRE(days.size() == 12); // 10 regular weeks, semi-finals, final
    CHECK(spring_open_day(w) > w.year.day_of("league_year"));
    CHECK(days.front() > spring_open_day(w));
    for (std::size_t i = 1; i < days.size(); ++i) CHECK(days[i] - days[i - 1] == 7);
    CHECK(days.back() < w.year.day_of("rookies_report") - 7 * 4); // ends a month before camp
    CHECK(w.year.day_of("rookies_report") + 54 - days.back() > 7 * 12); // about 13 weeks before week 1
}

TEST_CASE("spring84: who goes - a better player waits longer for an FLA deal; old players don't go")
{
    Franchise f(DataDir(), {"default-32", 8402});
    World& w = f.w();
    Player* p = nullptr;
    for (auto& x : w.st.players)
        if (x.status == Status::Roster) { p = &x; break; } // a new save has no free agents; any player stands in
    REQUIRE(p);
    Player a = *p, b = *p;
    a.overall = 55;
    b.overall = 72;
    CHECK(spring_wait_days(w, a) >= w.dir.cached("league/spring.json").value("minUnsignedDays", 21));
    CHECK(spring_wait_days(w, b) > spring_wait_days(w, a));
    Player old = *p;
    old.age = 34;
    CHECK_FALSE(spring_would_go(w, old));
    // young players go far more often than 30-year-olds
    int young = 0, older = 0;
    for (int i = 0; i < 400; ++i) {
        Player y = *p, o = *p;
        y.id = "Y" + std::to_string(i);
        o.id = "O" + std::to_string(i);
        y.age = 23;
        o.age = 30;
        young += spring_would_go(w, y);
        older += spring_would_go(w, o);
    }
    MESSAGE("would go: 23-year-olds " << young << " / 400, 30-year-olds " << older << " / 400");
    CHECK(young > older + 100);
}

TEST_CASE("spring84: the results model - a better unit makes a better offence or defence")
{
    Franchise f(DataDir(), {"default-32", 8403});
    const World& w = f.w();
    std::map<std::string, std::vector<int>> s = {{"QB", {60}}, {"RB", {60}}, {"WR", {60, 60, 60}}, {"TE", {60}}, {"OL", {60, 60, 60, 60, 60}},
                                                 {"DL", {60, 60}}, {"Edge", {60, 60}}, {"LB", {60, 60, 60}}, {"CB", {60, 60, 60}}, {"S", {60, 60}}};
    const double off = spring_offence(w, s), def = spring_defence(w, s);
    CHECK(off == doctest::Approx(60));
    CHECK(def == doctest::Approx(60));
    auto better = s;
    better["QB"] = {75};
    CHECK(spring_offence(w, better) > off + 4);
    better["CB"] = {72, 70, 68};
    CHECK(spring_defence(w, better) > def + 2);
    auto missing = s;
    missing.erase("OL"); // a missing starter counts as a poor one
    CHECK(spring_offence(w, missing) < off);
}

TEST_CASE("spring84: a new save has no free agents in its first offseason, so its first spring is skipped")
{
    Franchise f(DataDir(), {"default-32", 8404});
    World& w = f.w();
    f.run_until(spring_open_day(w) + 1);
    CHECK_FALSE(w.spring.ready);
    CHECK(w.spring.rosters.empty());
}

TEST_CASE("spring84: the second year's spring - free agents' rosters, scores, a champion, lines, tape, leaving for the FLA, a pro scout [slow]")
{
    Franchise f(DataDir(), {"default-32", 8405});
    World& w = f.w();
    f.run_until(w.year.nextStart + 1);
    const int open = spring_open_day(w);
    f.run_until(open + 1);
    REQUIRE(w.spring.ready);
    CHECK(w.spring.season == w.year.season);
    std::size_t rostered = 0;
    for (const auto& [t, ids] : w.spring.rosters) {
        rostered += ids.size();
        CHECK(ids.size() <= 48);
        for (const auto& id : ids) {
            const Player* p = w.player(id);
            REQUIRE(p);
            // nobody is allocated; they stay free agents (an FLA team may have signed one since the pass this morning)
            CHECK((p->status == Status::FreeAgent || !p->teamId.empty()));
            CHECK(p->age <= 33);
        }
    }
    MESSAGE("spring rosters at the open: " << rostered);
    CHECK(rostered > 100);
    // week 2: an FLA team signs one; a scout is put on the league
    const auto days = spring_game_days(w);
    f.run_until(days[1] + 1);
    std::string signedId;
    for (const auto& [t, ids] : w.spring.rosters)
        if (!ids.empty()) {
            signedId = ids.back();
            break;
        }
    REQUIRE(!signedId.empty());
    const std::string fla = w.L.teams.front().id;
    REQUIRE(sign_player(w, fla, signedId, Status::Roster).empty());
    const std::string scouting = w.L.teams.back().id;
    ScoutJob job;
    job.type = "spring";
    job.focus = "tape";
    std::string err;
    REQUIRE_MESSAGE(create_scout_job(w, scouting, job, &err) > 0, err);
    std::vector<std::string> ids;
    for (const auto& [t, v] : w.spring.rosters)
        for (const auto& id : v)
            if (id != signedId) ids.push_back(id);
    double before = 0;
    for (const auto& pid : ids) before += known_pct(w, scouting, *w.player(pid), TrFootball);
    // week 4: games, lines, tape; the signed player left and it was news; the scout read the league
    f.run_until(days[3] + 1);
    CHECK(spring_team_of(w, signedId).empty());
    bool leftNews = false;
    for (const auto& n : w.news) leftNews = leftNews || (n.kind == "spring" && n.playerId == signedId);
    CHECK(leftNews);
    CHECK(w.spring.alumni.at(signedId).returned);
    double after = 0;
    int still = 0;
    for (const auto& pid : ids) {
        const Player* p = w.player(pid);
        if (!p || p->status != Status::FreeAgent) continue;
        after += known_pct(w, scouting, *p, TrFootball);
        ++still;
    }
    MESSAGE("football % on spring players: " << before / ids.size() << " -> " << after / std::max(1, still));
    CHECK(after / std::max(1, still) > before / ids.size());
    int played = 0, points = 0;
    for (const auto& g : w.spring.games)
        if (g.homeScore >= 0) {
            ++played;
            points += g.homeScore + g.awayScore;
        }
    REQUIRE(played == 16); // 4 weeks of 4 games
    MESSAGE("points a team a game: " << points / (2.0 * played));
    CHECK(points / (2.0 * played) > 12);
    CHECK(points / (2.0 * played) < 32);
    const Player* starter = nullptr;
    for (const auto& [t, v] : w.spring.rosters)
        for (const auto& id : v) {
            const SpringStatLine* l = spring_line(w, id, w.spring.season);
            if (!starter && l && l->gs >= 4) starter = w.player(id);
        }
    REQUIRE(starter);
    const Json& S = w.dir.cached("league/spring.json");
    const double tape = std::min(S.value("tapeMax", 50.0), S.value("tapeBase", 30.0) + S.value("tapePerGame", 2.0) * 4);
    CHECK(public_floor(w, *starter, TrFootball) >= tape - 1e-9);
    // the rest: the playoffs and a champion; the unsigned stay in the pool
    f.run_until(final_day(w) + 2);
    REQUIRE(w.spring.champions.count(w.spring.season));
    int playoff = 0;
    for (const auto& g : w.spring.games) {
        CHECK(g.homeScore >= 0);
        if (g.playoff) {
            ++playoff;
            CHECK(g.homeScore != g.awayScore);
        }
    }
    CHECK(playoff == 3); // two semi-finals and the final
    CHECK(w.spring.rosters.empty());
    const Json v = spring_view(w, fla);
    CHECK(v.at("standings").size() == 8);
    CHECK(v.at("leaders").at("passYds").size() == 5);
    CHECK(!v.at("lines").empty());
}
