// #49 group 9 M2: the owner's letter, three areas with floors and ceilings, committed and free, moves, asking the
// owner, the comfort line, the cash check, unspent money.
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/budget.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/owner.h"

using namespace fmgmt;

TEST_CASE("#49 M2: the owner's letter - three areas inside their floors and ceilings; the Players floor covers the cash floor")
{
    Franchise f{DataDir(), {"default-32", 4901}};
    World& w = f.w();
    for (const auto& t : w.L.teams) {
        const BusinessState& b = w.teams.at(t.id).business;
        REQUIRE(b.budget.size() == 3);
        double sum = 0;
        for (const auto& a : budget_areas()) {
            CHECK(b.budget.at(a) >= b.floor.at(a) - 1e-6);
            CHECK(b.budget.at(a) <= b.ceiling.at(a) + 1e-6);
            sum += b.budget.at(a);
        }
        CHECK(sum == doctest::Approx(b.totalBudgetM));
        CHECK(b.floor.at("players") >= 0.85 * static_cast<double>(league_cap(w, w.year.season)) / 1e6); // the cash floor (90 % of the block)
        CHECK(b.budget.at("staff") >= area_committed_m(w, t.id, "staff") - 1e-6);                           // the staff he has are paid
        CHECK_FALSE(b.letterWhy.empty());
    }
    const Json v = budget_view(w, w.L.teams[0].id);
    CHECK(v.at("areas").size() == 3);
    CHECK(v.at("outlook").size() == 3);
    CHECK_FALSE(v.value("comfort", std::string()).empty());
}

TEST_CASE("#49 M2: moves - free money only, within the source's floor and the target's ceiling")
{
    Franchise f{DataDir(), {"stage4-8", 4902}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    BusinessState& b = w.teams.at(A).business;
    // make room to test with: a known split
    b.floor["facilities"] = 5;
    b.ceiling["facilities"] = 60;
    b.budget["facilities"] = 30;
    b.ceiling["staff"] = b.budget["staff"] + 10;
    const double fac = b.budget["facilities"], st = b.budget["staff"];
    CHECK(budget_move(w, A, "facilities", "staff", 8).empty());
    CHECK(b.budget["facilities"] == doctest::Approx(fac - 8));
    CHECK(b.budget["staff"] == doctest::Approx(st + 8));
    CHECK(budget_move(w, A, "facilities", "staff", 5).find("ceiling") != std::string::npos); // staff would pass its ceiling
    CHECK(budget_move(w, A, "facilities", "players", 25).find("floor") != std::string::npos); // facilities under its floor
    CHECK_FALSE(budget_move(w, A, "facilities", "facilities", 1).empty());
}

TEST_CASE("#49 M2: your club can't sign what it can't pay; an AI club makes room or gives up; the owner answers by odds")
{
    Franchise f{DataDir(), {"default-32", 4903}};
    World& w = f.w();
    const std::string mine = w.L.teams[0].id, ai = w.L.teams[1].id;
    w.userTeam = mine;
    const double free = area_free_m(w, mine, "players");
    const std::string line = budget_check_cash(w, mine, free + 50, "");
    CHECK(line.find("Players:") == 0);
    CHECK(line.find("ask the owner") != std::string::npos);
    CHECK(budget_check_cash(w, mine, std::max(0.0, free - 1), "").empty());
    // an AI club moves its free money in first (no ask needed for a small gap)
    BusinessState& b = w.teams.at(ai).business;
    const double fa = area_free_m(w, ai, "players");
    b.ceiling["players"] = b.budget["players"] + 20;
    const double room = std::min(area_free_m(w, ai, "facilities"), b.budget["facilities"] - b.floor["facilities"]);
    if (room > 2) CHECK(budget_check_cash(w, ai, fa + 1, "").empty());
    // asking: offering all of it back from next year is likelier than asking straight up (across the league)
    int straight = 0, full = 0;
    for (const auto& t : w.L.teams) {
        straight += budget_ask_owner(w, t.id, "facilities", 5, 0.0).answer == "yes";
        w.today += 1;
        full += budget_ask_owner(w, t.id, "facilities", 5, 1.0).answer == "yes";
    }
    MESSAGE("owners saying yes: straight up " << straight << ", repaid in full next year " << full);
    CHECK(full > straight);
    // a yes repays from next year's letter
    for (const auto& t : w.L.teams)
        if (w.teams.at(t.id).business.nextPaybackM > 0) {
            const double pay = w.teams.at(t.id).business.nextPaybackM;
            budget_letter(w, t.id, 800, w.year.season + 1);
            CHECK(w.teams.at(t.id).business.paybackM == doctest::Approx(pay));
            CHECK(w.teams.at(t.id).business.letterWhy.find("repaying") != std::string::npos);
            break;
        }
}

TEST_CASE("#49 M2: the comfort line - his line differs by owner; over it needs his OK; unspent money back to him")
{
    Franchise f{DataDir(), {"default-32", 4904}};
    World& w = f.w();
    double lo = 1e9, hi = 0;
    for (const auto& t : w.L.teams) {
        int years = 0;
        const double line = comfort_line_m(w, t.id, &years);
        lo = std::min(lo, line);
        hi = std::max(hi, line);
        CHECK(years >= 2);
        CHECK(years <= 4);
    }
    CHECK(hi > lo * 1.2); // owners differ
    const std::string A = w.L.teams[0].id;
    std::string pid;
    for (const Player* p : w.on_team(A, Status::Roster)) pid = p->id;
    const std::string first = owner_deal_ok(w, A, pid, 1e4, 9);
    CHECK((first == "yes" || first == "no"));
    CHECK(owner_deal_ok(w, A, pid, 1e4, 9) == first); // he answers once a season
    CHECK(owner_deal_ok(w, A, "nobody", 0.1, 1) == "yes"); // inside the line: no question
    // unspent: he keeps a share, the rest carries into next year's letter
    BusinessState& b = w.teams.at(A).business;
    const double before = w.teams.at(A).owner.areas.at("money");
    b.budget["facilities"] += 20;
    budget_season_end(w);
    CHECK(b.keptM > 0);
    CHECK(b.carryM > 0);
    CHECK(w.teams.at(A).owner.areas.at("money") > before);
    const double carry = b.carryM;
    budget_letter(w, A, 800, w.year.season + 1);
    CHECK(b.carryM == doctest::Approx(0));
    CHECK(b.letterWhy.find("carried over") != std::string::npos);
    (void)carry;
}
