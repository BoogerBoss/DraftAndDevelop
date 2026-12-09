// #81 in-season free agents and tryouts: the pool's rust, tryouts capped at the floor, shortlists Me / Staff, the
// emergency list feeding AI signings, futures by value and need.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/fa_pool.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"

using namespace fmgmt;

namespace {

void to_week(Franchise& f, int week)
{
    World& w = f.w();
    f.run_until(w.year.weekGames[static_cast<std::size_t>(week)] - 2);
}

// a free agent at the group the team knows least about (below the tryout floor)
const Player* unknown_free_agent(const World& w, const std::string& team)
{
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && known_pct(w, team, p, 0) < 40) return &p;
    return nullptr;
}

} // namespace

TEST_CASE("#81 a tryout sets the football % to the floor, never above; four a week")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week(f, 2);
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    w.tryoutsThisWeek.erase(team); // a fresh week for this team (the AI may have run some at the recap)
    REQUIRE(tryouts_left(w, team) == 4);
    const Player* p = unknown_free_agent(w, team);
    REQUIRE(p);
    const std::string id = p->id;
    const double before = known_pct(w, team, *p, 0);
    REQUIRE(run_tryout(w, team, id).empty());
    CHECK(known_pct(w, team, *w.player(id), 0) == doctest::Approx(50).epsilon(0.01));
    CHECK(known_pct(w, team, *w.player(id), 0) > before);
    REQUIRE(!w.tryouts.empty());
    CHECK(w.tryouts.back().playerId == id);
    CHECK(w.tryouts.back().rust == doctest::Approx(w.files.at(id).rust)); // his shape, exact
    // a second tryout adds nothing
    REQUIRE(run_tryout(w, team, id).empty());
    CHECK(known_pct(w, team, *w.player(id), 0) == doctest::Approx(50).epsilon(0.01));
    // the weekly cap: two used, two left, then none
    CHECK(tryouts_left(w, team) == 2);
    int more = 0;
    for (const auto& q : w.st.players)
        if (q.status == Status::FreeAgent && q.id != id && more < 3 && run_tryout(w, team, q.id).empty()) ++more;
    CHECK(more == 2);
    CHECK(tryouts_left(w, team) == 0);
    // only free agents
    const Player* rostered = w.on_team(team, Status::Roster).front();
    CHECK(!run_tryout(w, w.L.teams[1].id, rostered->id).empty());
}

TEST_CASE("#81 the pool: unsigned players grow rusty week by week; signings are counted with their rust")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week(f, 1);
    World& w = f.w();
    const Player* p = nullptr;
    for (const auto& q : w.st.players)
        if (q.status == Status::FreeAgent && w.files.count(q.id)) { p = &q; break; }
    REQUIRE(p);
    const std::string id = p->id;
    const double r0 = w.files.at(id).rust;
    const int wk0 = w.files.at(id).weeksUnsigned;
    to_week(f, 3);
    if (w.player(id) && w.player(id)->status == Status::FreeAgent) {
        CHECK(w.files.at(id).rust >= r0);
        CHECK(w.files.at(id).weeksUnsigned >= wk0 + 2);
    }
    CHECK(w.files.at(id).rust <= 1.0);
    // AI teams ran tryouts by now and logged them as news lines
    CHECK(w.tryoutsRun > 0);
    int lines = 0;
    for (const auto& t : w.log) lines += t.kind == "tryouts";
    CHECK(lines > 0);
}

TEST_CASE("#81 shortlists: the emergency list is Staff-kept; flipping to Me freezes it; pins stay")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week(f, 2);
    World& w = f.w();
    const std::string team = w.L.teams[2].id;
    Shortlist& em = default_shortlist(w, team, "emergency");
    CHECK(em.managedBy == "staff");
    CHECK(default_shortlist(w, team, "free_agents").managedBy == "me");
    staff_keep_lists(w, team);
    const Shortlist* l = find_shortlist(w, team, "emergency");
    REQUIRE(l);
    CHECK(!l->entries.empty());
    // about 2 a group
    std::map<std::string, int> byGroup;
    for (const auto& e : l->entries) ++byGroup[w.player(e.playerId)->group];
    for (const auto& [g, n] : byGroup) CHECK(n <= 2);
    // a pinned outsider stays on a Staff list
    const int id = l->id;
    std::string outsider;
    for (const auto& p : w.st.players) {
        bool on = false;
        for (const auto& e : l->entries) on |= e.playerId == p.id;
        if (p.status == Status::FreeAgent && !on) { outsider = p.id; break; }
    }
    REQUIRE(!outsider.empty());
    REQUIRE(shortlist_add(w, id, outsider).empty()); // added by you on a Staff list: pinned
    staff_keep_lists(w, team);
    bool kept = false;
    for (const auto& e : shortlist_by_id(w, id)->entries) kept |= e.playerId == outsider;
    CHECK(kept);
    // Me: the staff stop touching it
    REQUIRE(set_managed_by(w, id, "me").empty());
    const auto before = shortlist_by_id(w, id)->entries.size();
    REQUIRE(shortlist_remove(w, id, outsider).empty());
    staff_keep_lists(w, team);
    CHECK(shortlist_by_id(w, id)->entries.size() == before - 1);
    CHECK(!set_managed_by(w, id, "nobody").empty());
}

TEST_CASE("#81 AI teams sign from the emergency list first")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week(f, 4);
    World& w = f.w();
    CHECK(w.shortSigned + w.shortPromoted > 0);
    if (w.shortSigned > 0) CHECK(w.shortFromList > 0);
}

TEST_CASE("#81 futures: by value and need from the practice squad and the pool, up to the limit; your to-do [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.day_of("season_end") - 1);
    const std::string mine = w.L.teams[0].id;
    w.userTeam = mine;
    w.delegationLimits[mine].on = false;
    for (const auto& t : w.L.teams) {
        const auto picks = futures_picks(w, t.id);
        CHECK(static_cast<int>(picks.size()) <= 12);
        for (const auto& id : picks) {
            const Player* p = w.player(id);
            REQUIRE(p);
            CHECK(((p->status == Status::PracticeSquad && p->teamId == t.id) || p->status == Status::FreeAgent));
        }
    }
    const int before = w.futuresSigned;
    f.run_until(w.year.day_of("season_end") + 1);
    CHECK(w.futuresSigned > before);
    REQUIRE(w.futuresTodo.has_value());
    CHECK(w.futuresTodo->team == mine);
    // your practice squad waits for your answer
    const auto staff = w.futuresTodo->staffPicks;
    CHECK(!answer_futures(w, std::vector<std::string>(13, "x")).empty());
    REQUIRE(answer_futures(w, {}).empty()); // you sign nobody: the squad is released
    CHECK(!w.futuresTodo.has_value());
    CHECK(w.on_team(mine, Status::PracticeSquad).empty());
}

TEST_CASE("#81 verify fix: an AI team keeps room for next week's practice-squad pay")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string team = w.L.teams[2].id;
    const int s = cap_season(w);
    const Money cost = practice_squad_week_cost(w, team);
    REQUIRE(cost > 0);
    // squeeze the room to half a week of squad pay (as if the squad's earlier weeks had eaten it)
    w.teams[team].cap.psPaid[s] += cap_room(w, team, s) - cost / 2;
    REQUIRE(cap_room(w, team, s) < cost);
    const std::size_t squad = w.on_team(team, Status::PracticeSquad).size();
    f.run_until(w.today + 1);
    CHECK(cap_room(w, team, s) >= practice_squad_week_cost(w, team));
    CHECK(cap_room(w, team, s) >= 0);
    // (roster cover, Rob 2026-12-08: a short squad restocks, but only with room for next week's pay, checked above;
    // at most the one open spot here)
    CHECK(w.on_team(team, Status::PracticeSquad).size() <= std::max<std::size_t>(squad, static_cast<std::size_t>(w.rules.roster.practiceSquadSize)));
}
