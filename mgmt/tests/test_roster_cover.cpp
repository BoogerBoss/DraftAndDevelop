// Roster cover (Rob 2026-12-08; docs/design/roster-injury-methodology.md, rulebook 61): a team dresses a full 48 through
// its injuries. Elevations by the doctor's odds, short groups first, then the total; a lasting hole gets a promotion or a
// signing; room comes from the least valuable healthy player, never the hurt; practice squads restock; thin camp
// groups sign camp bodies.
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

namespace {
// One league in season, the day after week 2's games (shared: each test uses its own team).
Franchise& league()
{
    static Franchise f(DataDir(), {"default-32", 2041});
    static bool ran = false;
    if (!ran) {
        f.run_until(f.w().year.weekGames[1] + 1);
        ran = true;
    }
    return f;
}
std::vector<Player*> healthy_at(World& w, const std::string& team, const std::string& g)
{
    std::vector<Player*> out;
    for (Player* p : w.on_team(team, Status::Roster))
        if (p->group == g && !w.injured(*p)) out.push_back(p);
    return out;
}
// hurt n healthy players at a group for `games` games (short of IR)
std::set<std::string> hurt(World& w, const std::string& team, const std::string& g, int n, int games)
{
    std::set<std::string> ids;
    for (Player* p : healthy_at(w, team, g)) {
        if (static_cast<int>(ids.size()) >= n) break;
        w.file(p->id).injuryGames = games;
        ids.insert(p->id);
    }
    return ids;
}
} // namespace

TEST_CASE("roster cover: three corners hurt short of IR, the game day still dresses a full 48")
{
    World& w = league().w();
    const std::string team = w.L.teams[2].id;
    revert_elevations(w);
    hurt(w, team, "CB", 3, 2);
    const int before = static_cast<int>(game_day_actives(w, team).actives.size());
    cover_game_day(w, team, w.current_week());
    const GameDay gd = game_day_actives(w, team);
    INFO("actives before " << before << ", after " << gd.actives.size() << ", elevated " << w.teams.at(team).elevatedThisGame);
    CHECK(w.teams.at(team).elevatedThisGame >= 1);
    CHECK(gd.actives.size() >= 47);
    int cbs = 0;
    for (const auto& id : gd.actives) cbs += w.player(id)->group == "CB";
    CHECK(cbs >= w.policy.minimumByGroup.at("CB") - 1); // the short group covered first (2 elevations a game)
    CHECK(w.teams.at(team).coverStreak.at("CB") == 1);
    revert_elevations(w);
}

TEST_CASE("roster cover: a group short a third game running gets a promotion or a signing; the hurt stay")
{
    World& w = league().w();
    const std::string team = w.L.teams[5].id;
    const auto out = hurt(w, team, "LB", 2, 3);
    w.teams.at(team).coverStreak["LB"] = 2;
    const int healthyBefore = static_cast<int>(healthy_at(w, team, "LB").size());
    REQUIRE(healthyBefore < w.policy.minimumByGroup.at("LB"));
    const int moves = w.coverPromoted + w.coverSigned;
    cover_week(w, team);
    CHECK(w.coverPromoted + w.coverSigned == moves + 1);
    CHECK(static_cast<int>(healthy_at(w, team, "LB").size()) == healthyBefore + 1);
    CHECK(w.teams.at(team).coverStreak.at("LB") == 0);
    for (const auto& id : out) CHECK(w.player(id)->teamId == team); // nobody hurt was released
    CHECK(w.count(team, Status::Roster) <= w.rules.roster.rosterSize);
}

TEST_CASE("roster cover: two out at one group move at once; a squad with no elevations left promotes")
{
    World& w = league().w();
    const std::string team = w.L.teams[8].id;
    hurt(w, team, "S", 2, 2); // two safeties out two games: no waiting for the streak
    const auto safeties = healthy_at(w, team, "S").size();
    REQUIRE(static_cast<int>(safeties) < w.policy.minimumByGroup.at("S"));
    cover_week(w, team);
    CHECK(healthy_at(w, team, "S").size() == safeties + 1);
    // every practice-squad corner at his 3 elevations: nobody left to lift, so the next short game promotes
    const std::string t2 = w.L.teams[11].id;
    for (Player* p : w.on_team(t2, Status::PracticeSquad)) w.file(p->id).elevations = w.rules.roster.elevationsPerPlayerPerSeason;
    hurt(w, t2, "CB", 1, 2);
    const auto corners = healthy_at(w, t2, "CB").size();
    if (static_cast<int>(corners) < w.policy.minimumByGroup.at("CB")) {
        cover_week(w, t2);
        CHECK(healthy_at(w, t2, "CB").size() == corners + 1);
    }
}

TEST_CASE("roster cover: room never comes from an injured player")
{
    World& w = league().w();
    const std::string team = w.L.teams[14].id;
    // hurt the five least valuable players on the 53
    auto roster = w.on_team(team, Status::Roster);
    std::stable_sort(roster.begin(), roster.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) < w.value(*b, team); });
    for (std::size_t i = 0; i < 5 && i < roster.size(); ++i) w.file(roster[i]->id).injuryGames = 2;
    const Player* c = cut_candidate(w, team, "", true);
    REQUIRE(c);
    CHECK_FALSE(w.injured(*c));
}

TEST_CASE("roster cover: a practice squad below its size restocks with young players")
{
    World& w = league().w();
    const std::string team = w.L.teams[17].id;
    auto ps = w.on_team(team, Status::PracticeSquad);
    REQUIRE(ps.size() >= 3);
    for (int i = 0; i < 2; ++i) REQUIRE(release_player(w, team, ps[static_cast<std::size_t>(i)]->id, "test").empty());
    REQUIRE(w.count(team, Status::PracticeSquad) < w.rules.roster.practiceSquadSize);
    practice_squad_restock(w, team);
    CHECK(w.count(team, Status::PracticeSquad) >= w.rules.roster.practiceSquadSize);
}

TEST_CASE("roster cover: a camp group too thin to practise signs camp bodies")
{
    Franchise f(DataDir(), {"default-32", 2042});
    World& w = f.w();
    f.run_until(w.year.day_of("camp") + 1);
    const std::string team = w.L.teams[3].id;
    const int want = w.policy.cover.at("campThin").at("CB").get<int>();
    hurt(w, team, "CB", static_cast<int>(healthy_at(w, team, "CB").size()) - (want - 3), 3);
    REQUIRE(static_cast<int>(healthy_at(w, team, "CB").size()) < want);
    const int bodies = w.campBodies;
    camp_bodies(w, team);
    CHECK(w.campBodies > bodies);
    CHECK(static_cast<int>(healthy_at(w, team, "CB").size()) >= want);
    CHECK(w.count(team, Status::Roster) <= w.rules.roster.offseasonRosterSize);
}
