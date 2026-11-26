// #58 poaching and roster games: poaching by need and odds with a keep window (promote / raise / let go) and the
// player's choice; stashing cuts and the come-back odds; waiver claims after contract cost and rare blocking claims.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/roster_games.h"

using namespace fmgmt;

namespace {

// a league in week 2 of the regular season (practice squads full)
void to_week2(Franchise& f) { f.run_until(f.w().year.weekGames[1] - 3); }

// an unprotected practice-squad player on a team other than `team`, not on this week's opponent
const Player* poachable(World& w, const std::string& team)
{
    // a roster spot: cut the team's least valuable player if it's full
    for (int i = 0; i < 2; ++i) {
        const Player* worst = nullptr;
        for (const Player* q : w.on_team(team, Status::Roster))
            if (!worst || w.value(*q, team) < w.value(*worst, team)) worst = q;
        if (worst) release_player(w, team, worst->id, "test");
    }
    for (const auto& p : w.st.players)
        if (p.status == Status::PracticeSquad && p.teamId != team && poach_blocked(w, team, p.id).empty()) return &p;
    return nullptr;
}

} // namespace

TEST_CASE("#58 poach odds rise with the value gap and a rebuilding GM, up to the cap")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week2(f);
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const double lo = poach_chance(w, team, 0), hi = poach_chance(w, team, 6);
    CHECK(lo > 0);
    CHECK(hi > lo);
    CHECK(poach_chance(w, team, 1000) <= 0.6 + 1e-9);
    // a rebuilding GM (win_now low) poaches more than a win-now one at the same gap
    auto& ph = w.teams.at(team).philosophy;
    ph.scale["win_now"] = 3;
    const double rebuild = poach_chance(w, team, 3);
    ph.scale["win_now"] = 18;
    CHECK(rebuild > poach_chance(w, team, 3));
}

TEST_CASE("#58 an AI poaching offer is answered at once and settled the next day")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week2(f);
    World& w = f.w();
    w.userTeam.clear();
    const std::string team = w.L.teams[0].id;
    const Player* p = poachable(w, team);
    REQUIRE(p);
    const std::string id = p->id, from = p->teamId;
    const int made = w.poachOffersMade;
    REQUIRE(poach_offer(w, team, id).empty());
    CHECK(w.poachOffersMade == made + 1);
    REQUIRE(w.poachOffers.size() == 1);
    const auto o = w.poachOffers[0];
    CHECK(!o.answer.empty());        // AI answered by value
    CHECK(o.answer == o.staffPick);
    CHECK(!o.userTodo);
    CHECK(!poach_offer(w, team, id).empty()); // one offer at a time
    // the window: nothing happens today
    poach_daily(w);
    CHECK(w.poachOffers.size() == 1);
    CHECK(w.player(id)->teamId == from);
    // next day: he stays (his team's answer applied) or goes to the poaching team's 53
    w.today = o.decideDay;
    const int kept = w.poachKept, taken = w.poachTaken;
    poach_daily(w);
    CHECK(w.poachOffers.empty());
    CHECK(w.poachKept + w.poachTaken == kept + taken + 1);
    const Player* q = w.player(id);
    if (w.poachTaken > taken) {
        CHECK(q->teamId == team);
        CHECK(q->status == Status::Roster);
    } else {
        CHECK(q->teamId == from);
        if (o.answer == "promote" && w.poachKeptPromoted > 0) CHECK(q->status == Status::Roster);
    }
}

TEST_CASE("#58 your player: a to-do with the staff's pick; your answer is checked")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week2(f);
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const Player* p = poachable(w, team);
    REQUIRE(p);
    w.userTeam = p->teamId;
    REQUIRE(poach_offer(w, team, p->id).empty());
    REQUIRE(w.poachOffers.size() == 1);
    auto& o = w.poachOffers[0];
    CHECK(o.userTodo);
    CHECK(o.answer.empty());
    CHECK(!o.staffPick.empty());
    CHECK(!o.staffWhy.empty());
    CHECK(!answer_poach(w, o.id, "trade him").empty());
    CHECK(!answer_poach(w, 9999, "raise").empty());
    CHECK(answer_poach(w, o.id, "let_go").empty());
    CHECK(w.poachOffers[0].answer == "let_go");
    CHECK(!w.poachOffers[0].userTodo);
}

TEST_CASE("#58 staying is likelier when promoted than raised, and likelier raised than let go")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week2(f);
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const Player* p = poachable(w, team);
    REQUIRE(p);
    World::PoachOffer o;
    o.team = team;
    o.from = p->teamId;
    o.playerId = p->id;
    const double pro = poach_stay_chance(w, o, "promote"), rai = poach_stay_chance(w, o, "raise"), go = poach_stay_chance(w, o, "let_go");
    CHECK(pro > rai);
    CHECK(rai > go);
    CHECK(go >= 0.02 - 1e-9);
    CHECK(pro <= 0.97 + 1e-9);
}

TEST_CASE("#58 protected players can't be poached")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week2(f);
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const Player* p = poachable(w, team);
    REQUIRE(p);
    w.file(p->id).psProtected = true;
    CHECK(!poach_blocked(w, team, p->id).empty());
    CHECK(!poach_offer(w, team, p->id).empty());
    CHECK(w.poachOffers.empty());
}

TEST_CASE("#58 stashing: the come-back odds stay in range; a cleared stash comes back or is lost")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week2(f);
    World& w = f.w();
    const std::string team = w.L.teams[1].id;
    // a practice-squad-eligible player on the team's 53
    const Player* p = nullptr;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (!practice_squad_veteran(w, q->id) && release_saving(w, q->id) >= 0) { p = q; break; }
    REQUIRE(p);
    const double c = stash_return_chance(w, team, *p);
    CHECK(c >= 0.15 - 1e-9);
    CHECK(c <= 0.95 + 1e-9);
    // make room on the practice squad, then cut him as a stash and clear him
    const std::string id = p->id;
    REQUIRE(release_player(w, team, id, "test").empty());
    w.stashes[id] = team;
    Player* q = w.player(id);
    q->status = Status::FreeAgent; // he cleared
    q->teamId.clear();
    w.file(id).waivedBy.clear();
    w.waivedContracts.erase(id);
    for (const Player* s : w.on_team(team, Status::PracticeSquad)) { release_player(w, team, s->id, "test"); break; }
    const int ret = w.stashReturned, lost = w.stashLost;
    stash_cleared(w, id);
    CHECK(!w.stashes.count(id));
    CHECK(w.stashReturned + w.stashLost == ret + lost + 1);
    if (w.stashReturned > ret) {
        CHECK(w.player(id)->teamId == team);
        CHECK(w.player(id)->status == Status::PracticeSquad);
    }
}

TEST_CASE("#58 claim value counts the contract's cost; takers are capped")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    to_week2(f);
    World& w = f.w();
    const std::string team = w.L.teams[2].id;
    // the most expensive player on another team: claiming him costs value
    const Player* big = nullptr;
    Money top = 0;
    for (const Player* p : w.on_team(w.L.teams[3].id, Status::Roster))
        if (auto c = w.contracts.find(p->id); c != w.contracts.end())
            if (const ContractYear* y = c->second.year(cap_season(w)); y && y->base > top) { top = y->base; big = p; }
    REQUIRE(big);
    CHECK(claim_value(w, team, *big) < w.value(*big, team));
    CHECK(likely_takers(w, w.L.teams[3].id, *big).size() <= 3);
}
