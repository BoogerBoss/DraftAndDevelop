// #82 injured-list choices: no stashing healthy players on IR, the return designation opens a practice window that can
// run out, camp lists at the cut-down, the AI's choices over a season.
#include <doctest/doctest.h>

#include "footballmgmt/franchise.h"
#include "footballmgmt/injured_list.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

namespace {

Player* hurt(World& w, const std::string& team, int games, std::size_t nth = 0)
{
    auto ros = w.on_team(team, Status::Roster);
    std::size_t k = 0;
    for (Player* p : ros) {
        PlayerFile& f = w.file(p->id);
        if (f.injuryGames > 0) continue;
        if (k++ < nth) continue;
        f.injuryGames = games;
        f.injuryLo = std::max(0, games - 1);
        f.injuryHi = games + 1;
        f.injuryDay = w.today;
        return p;
    }
    return nullptr;
}

} // namespace

TEST_CASE("#82 only a player the doctor expects to miss the IR minimum can go on IR")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string team = w.L.teams[0].id;
    Player* light = hurt(w, team, 2);
    REQUIRE(light);
    const IrAdvice a = ir_advice(w, team, light->id);
    CHECK(!a.canGoOnIr);
    CHECK(a.suggest == "active");
    CHECK(!place_on_reserve(w, team, light->id, Reserve::IR).empty());
    // a healthy player: never
    Player* fine = nullptr;
    for (Player* p : w.on_team(team, Status::Roster))
        if (w.files.at(p->id).injuryGames == 0) { fine = p; break; }
    REQUIRE(fine);
    CHECK(!place_on_reserve(w, team, fine->id, Reserve::IR).empty());
    // a long injury: yes, and the advice carries the cost
    Player* longer = hurt(w, team, 9);
    REQUIRE(longer);
    const IrAdvice b = ir_advice(w, team, longer->id);
    CHECK(b.canGoOnIr);
    CHECK(b.suggest == "ir");
    CHECK(b.cost.find("of " + std::to_string(w.rules.roster.injuredReserveReturns) + " left") != std::string::npos);
    CHECK(place_on_reserve(w, team, longer->id, Reserve::IR, true).empty());
}

TEST_CASE("#82 a return designation opens the practice window and uses a return; activation needs it")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string team = w.L.teams[1].id;
    Player* p = hurt(w, team, 5);
    REQUIRE(p);
    const std::string id = p->id;
    REQUIRE(place_on_reserve(w, team, id, Reserve::IR, true).empty());
    // too early
    CHECK(!designate_for_return(w, team, id).empty());
    PlayerFile& file = w.file(id);
    file.irEarliestReturnDay = w.today; // (the minimum games have passed)
    // no activation without the designation
    file.injuryGames = 0;
    CHECK(activate_from_reserve(w, team, id).find("designation") != std::string::npos);
    const int left = returns_left(w, team);
    REQUIRE(designate_for_return(w, team, id).empty());
    CHECK(returns_left(w, team) == left - 1);
    CHECK(!designate_for_return(w, team, id).empty()); // the window is already open
    const WindowState ws = window_state(w, id);
    CHECK(ws.open);
    CHECK(ws.day == 1);
    CHECK(ws.length == w.rules.roster.injuredReservePracticeWindowDays);
    // a roster spot, then back
    if (w.count(team, Status::Roster) >= w.rules.roster.rosterSize) {
        Player* c = w.on_team(team, Status::Roster).back();
        REQUIRE(release_player(w, team, c->id, "test").empty());
    }
    CHECK(activate_from_reserve(w, team, id).empty());
    CHECK(w.player(id)->status == Status::Roster);
    CHECK(returns_left(w, team) == left - 1); // activation doesn't use another
}

TEST_CASE("#82 a practice window that runs out leaves him on IR for the season")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string team = w.L.teams[2].id;
    Player* p = hurt(w, team, 8);
    REQUIRE(p);
    const std::string id = p->id;
    REQUIRE(place_on_reserve(w, team, id, Reserve::IR, true).empty());
    PlayerFile& file = w.file(id);
    file.irEarliestReturnDay = w.today;
    REQUIRE(designate_for_return(w, team, id).empty());
    file.practiceWindowOpenedDay = w.today - w.rules.roster.injuredReservePracticeWindowDays; // still hurt, the window is over
    const int expired = w.irWindowsExpired;
    injured_list_daily(w, team, 10);
    CHECK(w.irWindowsExpired == expired + 1);
    CHECK(file.irSeasonOver);
    CHECK(w.player(id)->status == Status::Reserve);
    file.injuryGames = 0;
    CHECK(!activate_from_reserve(w, team, id).empty());
}

TEST_CASE("#82 camp lists: hurt since before camp goes on PUP (a college injury on NFI), not IR")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.day_of("cutdown") - 1);
    const std::string team = w.L.teams[3].id;
    Player* vet = hurt(w, team, 6);
    REQUIRE(vet);
    w.file(vet->id).injuryDay = w.year.day_of("camp") - 3;
    Player* rook = hurt(w, team, 6, 1);
    REQUIRE(rook);
    w.file(rook->id).injuryDay = w.year.day_of("camp");
    w.file(rook->id).injuryCollege = true;
    Player* camp = hurt(w, team, 6, 2);
    REQUIRE(camp);
    w.file(camp->id).injuryDay = w.year.day_of("camp") + 5; // hurt in camp: IR, not a camp list
    CHECK(camp_list_for(w, team, *vet) == "PUP");
    CHECK(camp_list_for(w, team, *rook) == "NFI");
    CHECK(camp_list_for(w, team, *camp).empty());
    const std::string v = vet->id, r = rook->id, c = camp->id;
    ai_cutdown_reserve(w, team);
    CHECK(w.files.at(v).reserve == Reserve::PUP);
    CHECK(w.files.at(r).reserve == Reserve::NFI);
    CHECK(w.files.at(c).reserve == Reserve::IR);
}

TEST_CASE("#82 a season of AI choices: designations within the limit, nobody healthy on IR [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames.back());
    for (const auto& t : w.L.teams) CHECK(w.teams.at(t.id).irReturnsUsed <= w.rules.roster.injuredReserveReturns);
    CHECK(w.irPlacements > 0);
    CHECK(w.irBlockedShort == 0); // the AI only asks for IR on the doctor's read
    // every designated player was activated or ran out (or is still inside his window)
    int open = 0;
    for (const auto& [id, fl] : w.files) open += fl.reserve == Reserve::IR && fl.practiceWindowOpenedDay >= 0;
    CHECK(w.irDesignationsMade >= w.irActivations);
    CHECK(w.irDesignationsMade - w.irActivations - w.irWindowsExpired <= open + 2);
}
