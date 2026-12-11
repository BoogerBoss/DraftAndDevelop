// Preseason games (Rob 2026-12-07): the league plays its preseason count on the calendar's dates; opponents are picked
// when the joint-practice partners are; the snaps go down the depth chart; morale, fans and the gate feel them scaled
// down; and the snaps (and a joint practice, for the partner only) open other teams' reads.
#include <doctest/doctest.h>

#include <map>
#include <set>

#include "footballmgmt/camp_theme.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/preseason.h"

using namespace fmgmt;

namespace {
// One league run to the day after its last preseason game (shared: the tests only read it).
Franchise& league()
{
    static Franchise f(DataDir(), {"default-32", 2028});
    static bool ran = false;
    if (!ran) {
        f.run_until(f.w().year.preseasonGames.back() + 1);
        // a preseason game day's chart is put back afterwards; rebuild it to read who was a starter (the roster is
        // the same until the cut-down)
        build_all_depth_charts(f.w());
        ran = true;
    }
    return f;
}
} // namespace

TEST_CASE("preseason: every team plays the count, no repeats, home games balanced, joint partners meet")
{
    World& w = league().w();
    const int count = static_cast<int>(w.year.preseasonGames.size());
    REQUIRE(count >= 3);
    REQUIRE(w.preseasonSeason == w.year.season);
    CHECK(w.preseason.size() == w.L.teams.size() * static_cast<std::size_t>(count) / 2);
    std::map<std::string, int> games, homes;
    std::map<std::string, std::set<std::string>> met;
    for (const auto& g : w.preseason) {
        CHECK(g.played);
        CHECK(g.day == w.year.preseasonGames[static_cast<std::size_t>(g.week - 1)]);
        ++games[g.home];
        ++games[g.away];
        ++homes[g.home];
        CHECK(met[g.home].insert(g.away).second); // never the same opponent twice
        met[g.away].insert(g.home);
    }
    for (const auto& t : w.L.teams) {
        CHECK(games[t.id] == count);
        CHECK(homes[t.id] >= count / 2 - 1);
        CHECK(homes[t.id] <= (count + 1) / 2 + 1);
        for (int k = 1; k <= count; ++k) CHECK(preseason_game_of(w, t.id, k));
    }
    // joint-practice partners: nearly every pair meets, flagged joint
    int pairs = 0, meet = 0;
    for (const auto& t : w.L.teams)
        for (const auto& jb : w.teams.at(t.id).joint)
            if (jb.host && !jb.days.empty()) {
                ++pairs;
                for (const auto& g : w.preseason)
                    if (g.joint && ((g.home == t.id && g.away == jb.partner) || (g.away == t.id && g.home == jb.partner))) { ++meet; break; }
            }
    INFO("joint pairs " << pairs << ", met " << meet);
    REQUIRE(pairs > 0);
    CHECK(meet >= pairs * 3 / 4);
}

TEST_CASE("preseason: the snaps go down the chart, starters sit the last game and a joint week")
{
    World& w = league().w();
    const int count = static_cast<int>(w.year.preseasonGames.size());
    const std::string team = w.L.teams[0].id;
    int starters = 0, backups = 0;
    double starterSnaps = 0, backupSnaps = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const int g = practice_group(w, team, p->id);
        // #127: a starter in a position battle isn't settled: he splits the spot's snaps with his rival, the rest game too
        if (g == 0) { if (!battle_of(w, team, p->id)) CHECK(preseason_share(w, team, p->id, count) == 0.0); starterSnaps += preseason_snaps(w, *p); ++starters; }
        else { backupSnaps += preseason_snaps(w, *p); ++backups; }
    }
    REQUIRE(starters > 10);
    REQUIRE(backups > 10);
    INFO("starters " << starterSnaps / starters << " games, the rest " << backupSnaps / backups);
    CHECK(backupSnaps / backups > starterSnaps / starters); // the backups play more of the preseason
    CHECK(starterSnaps / starters < 1.2);
    for (const auto& g : w.preseason)
        if (g.joint)
            for (const std::string* side : {&g.home, &g.away})
                for (const Player* p : w.on_team(*side, Status::Roster))
                    if (practice_group(w, *side, p->id) == 0 && !battle_of(w, *side, p->id)) CHECK(preseason_share(w, *side, p->id, g.week) == 0.0);
}

TEST_CASE("preseason: injuries, morale and the gate, scaled")
{
    World& w = league().w();
    // injuries: about the regular rate a team-game
    int hurt = 0;
    std::set<int> days(w.year.preseasonGames.begin(), w.year.preseasonGames.end());
    for (const auto& t : w.log)
        if (days.count(t.day) && (t.kind == "injury" || t.kind == "knock")) ++hurt;
    const double perTeamGame = hurt / static_cast<double>(2 * w.preseason.size());
    INFO("injuries a team-game " << perTeamGame);
    CHECK(perTeamGame > 0.2 * w.policy.injuriesPerTeamPerGame);
    CHECK(perTeamGame < 3.0 * w.policy.injuriesPerTeamPerGame);
    // morale: preseason results land, small
    int reasons = 0;
    for (const auto& [id, f] : w.files)
        for (const auto& m : f.mood)
            if (m.cause == "a preseason win" || m.cause == "a preseason loss") {
                ++reasons;
                CHECK(std::abs(m.size) < 3.0);
            }
    CHECK(reasons > 500);
    // the gate: one per preseason home game, a regular crowd less up to 5%, at the blended price
    int gates = 0;
    for (const auto& t : w.L.teams) {
        const BusinessState& b = w.teams.at(t.id).business;
        for (const auto& g : b.gates)
            if (g.preseason) {
                ++gates;
                CHECK(g.ticketsM > 0);
                CHECK(g.suitesM == 0);
                CHECK(g.price == doctest::Approx(b.seasonPrice * (0.75 + 0.25 * 0.8)));
                CHECK(g.attendance <= g.capacity + 1);
            }
    }
    CHECK(gates == static_cast<int>(w.preseason.size()));
}

TEST_CASE("preseason: a game day's chart doesn't carry into the season")
{
    Franchise f(DataDir(), {"default-32", 2029});
    World& w = f.w();
    f.run_until(w.year.preseasonGames.front() - 1);
    const std::string team = w.L.teams[3].id;
    const auto before = w.teams.at(team).depth.chart.size();
    const auto changes = w.depthAutoChanges.count(w.year.season) ? w.depthAutoChanges.at(w.year.season).size() : 0;
    f.run_until(w.year.preseasonGames.front() + 1);
    CHECK(w.preseason.front().played);
    CHECK(w.teams.at(team).depth.chart.size() == before);
    CHECK((w.depthAutoChanges.count(w.year.season) ? w.depthAutoChanges.at(w.year.season).size() : 0) == changes);
}

TEST_CASE("preseason: snaps open other teams' reads; a joint practice opens them for the partner only")
{
    World& w = league().w();
    const PreseasonGame* joint = nullptr;
    for (const auto& g : w.preseason)
        if (g.joint) { joint = &g; break; }
    REQUIRE(joint);
    const std::string third = [&] { // a team that held no joint practice with the away side
        for (const auto& t : w.L.teams) {
            if (t.id == joint->home || t.id == joint->away) continue;
            bool partner = false;
            for (const auto& jb : w.teams.at(joint->away).joint) partner = partner || jb.partner == t.id;
            if (!partner) return t.id;
        }
        return std::string();
    }();
    REQUIRE(!third.empty());
    // a second-stringer of the away side: played the preseason, so his read has opened (some or all)
    int n = 0;
    for (const Player* p : w.on_team(joint->away, Status::Roster)) {
        if (practice_group(w, joint->away, p->id) != 1 || preseason_snaps(w, *p) <= 0) continue;
        ++n;
        const double outsider = others_new_year_open(w, third, *p), partner = others_new_year_open(w, joint->home, *p);
        CHECK(outsider < 1.0);
        CHECK(partner <= outsider); // the host saw him in practice too
    }
    CHECK(n >= 3);
    // the joint credit is the partner's only
    int credited = 0;
    for (const Player* p : w.on_team(joint->away, Status::Roster)) {
        const Known* k = known_of(w, joint->home, p->id);
        if (k && k->jointSeason == w.year.season && k->jointSeen > 0) {
            ++credited;
            const Known* k3 = known_of(w, third, p->id);
            CHECK((!k3 || k3->jointSeason != w.year.season || k3->jointSeen == 0));
        }
    }
    CHECK(credited > 0);
}


