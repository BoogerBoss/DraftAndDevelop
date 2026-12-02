// #40 A1 the cap planner: four seasons of cap, the price of every move, and cap compliance by price.
#include <doctest/doctest.h>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/cap_planner.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/franchise_export.h"

using namespace fmgmt;

namespace {
// A league early in its league year (before June 1: designations allowed), every team's books open.
struct CapLab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    CapLab() { f.run_until(w.year.start + 20); }
};
Staff* gm(World& w, const std::string& team)
{
    for (auto& s : w.st.staff)
        if (s.teamId == team && s.role == "General manager") return &s;
    return nullptr;
}
} // namespace

TEST_CASE("Cap planner: four seasons, room is cap less committed, dead and must-spend, tightness and pressure follow it")
{
    CapLab L;
    const std::string team = L.w.L.teams[0].id;
    const CapPlan& p = cap_plan(L.w, team);
    const int s = cap_season(L.w);
    for (int y = 0; y < 4; ++y) {
        const CapSeasonPlan& c = p.seasons[static_cast<std::size_t>(y)];
        CHECK(c.season == s + y);
        // #17: seasons ahead plan with the staff's read of the cap, not the public projection
        const Money base = y == 0 ? league_cap(L.w, c.season) : planning_cap(L.w, team, c.season);
        CHECK(c.cap >= base);
        const Money blur = static_cast<Money>(c.blur * static_cast<double>(base));
        CHECK(c.room == c.cap - c.committed - c.dead - c.mustSpend + blur);
        CHECK(c.pressure >= 0.2 - 1e-9);
        CHECK(c.pressure == doctest::Approx(std::max(0.2, 1.0 + 5.0 * c.tightness)));
    }
    CHECK(p.seasons[0].blur == 0);
    // this season's room is the books' room
    CHECK(p.seasons[0].room == cap_room(L.w, team, s));
    // seasons ahead have holes to fill as deals end
    CHECK(p.seasons[3].mustSpend >= p.seasons[1].mustSpend);
    CHECK(p.dollarValue > 0);
}

TEST_CASE("Cap planner: a weak cap manager misreads years 2-4, a strong one reads them clearly and tries more structures")
{
    CapLab L;
    const std::string team = L.w.L.teams[1].id;
    Staff* g = gm(L.w, team);
    REQUIRE(g);
    const auto cm = static_cast<std::size_t>(L.w.sd.rating("cap_management"));
    g->ratings[cm] = 20;
    L.f.run_until(L.w.today + 1);
    const CapPlan strong = cap_plan(L.w, team);
    for (const auto& c : strong.seasons) CHECK(c.blur == 0);
    g->ratings[cm] = 1;
    L.f.run_until(L.w.today + 1);
    const CapPlan weak = cap_plan(L.w, team);
    double off = 0;
    for (int y = 1; y < 4; ++y) off += std::abs(weak.seasons[static_cast<std::size_t>(y)].blur);
    CHECK(off > 0);
    CHECK(strong.structuresTried > weak.structuresTried);
}

TEST_CASE("Cap planner: a restructure saves now and costs later; tight later seasons make it dearer")
{
    CapLab L;
    const std::string team = L.w.L.teams[2].id;
    std::vector<CapMove> moves = price_cap_moves(L.w, team);
    const CapMove* r = nullptr;
    for (const auto& m : moves)
        if (m.kind == "restructure" && m.voidYears == 0) { r = &m; break; }
    REQUIRE(r);
    CHECK(r->capChange[0] < 0);
    CHECK(r->capChange[1] > 0);
    CHECK(r->spread >= 2);
    CHECK(r->valueChange == 0);
    // the same change priced against a plan whose later seasons are tight costs more
    CapPlan easy = cap_plan(L.w, team), tight = easy;
    for (int y = 1; y < 4; ++y) {
        easy.seasons[static_cast<std::size_t>(y)].pressure = 0.2;
        tight.seasons[static_cast<std::size_t>(y)].pressure = 2.0;
    }
    CHECK(cap_cost(tight, r->capChange) > cap_cost(easy, r->capChange));
    // every move frees room this season or is a front-load; releases lose the player's value over replacement
    for (const auto& m : moves) {
        CHECK(m.capChange[0] < 0);
        if (m.kind == "release" || m.kind == "release_june1") CHECK(m.valueChange <= 0);
        CHECK_FALSE(m.why.empty());
    }
    // before June 1 with designations left, a June-1 release is on the list for a player with bonus still to come
    bool june1 = false;
    for (const auto& m : moves) june1 = june1 || m.kind == "release_june1";
    CHECK(june1);
}

TEST_CASE("Cap planner: an AI team over the cap gets under it by the best-priced moves, restructuring only what it needs")
{
    CapLab L;
    const std::string team = L.w.L.teams[3].id;
    const int s = cap_season(L.w);
    // push the team over: a big roster-bonus charge this season
    const Money room = cap_room(L.w, team, s);
    L.w.teams.at(team).cap.adjustments[s] += room + 8000000;
    REQUIRE(cap_room(L.w, team, s) < 0);
    const std::size_t log0 = L.w.log.size();
    CHECK(ai_make_cap_room(L.w, team, 0));
    CHECK(cap_room(L.w, team, s) >= 0);
    // not far over what was needed: the moves stop once the team fits (one move can overshoot)
    CHECK(L.w.log.size() > log0); // something was done, and logged
    CHECK(cap_room(L.w, team, s) < 40000000);
    CHECK(check_contracts(L.w).empty());
}

TEST_CASE("Cap planner: a front-load prices well only when later seasons are dearer than this one")
{
    CapLab L;
    const std::string team = L.w.L.teams[4].id;
    std::string id;
    for (const auto& [cid, c] : L.w.contracts)
        if (c.teamId == team && (c.kind == "veteran" || c.kind == "extension") && c.years.size() >= 3) { id = cid; break; }
    REQUIRE_FALSE(id.empty());
    const CapMove m = price_front_load(L.w, team, id, 2000000);
    CHECK(m.amount >= 0);
    CHECK(m.capChange[0] == m.amount);
    Money later = 0;
    for (int y = 1; y < 4; ++y) later += m.capChange[static_cast<std::size_t>(y)];
    CHECK(later <= 0);
}

TEST_CASE("#40 + #45 export: franchise-contracts.json carries the plan, expiring calls, contract parts, market tables, free agents")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    f.run_until(f.w().year.start + 3);
    const auto files = export_franchise(f.w(), {"stage4-8", 2027, 1});
    REQUIRE(files.count("franchise-contracts.json"));
    const OJson& j = files.at("franchise-contracts.json");
    CHECK(j.at("teams").size() == f.w().L.teams.size());
    CHECK(j.at("teams")[0].at("planSeasons").size() == 4);
    CHECK(j.contains("contractParts"));
    CHECK(j.at("marketTables").contains("QB"));
    CHECK(j.contains("freeAgents"));
    CHECK(j.contains("tradeBlock"));
    CHECK(j.contains("finder"));
}
