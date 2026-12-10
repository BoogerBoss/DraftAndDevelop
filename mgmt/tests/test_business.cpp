// MG32: the business - revenue, the ticket demand model, the budget with area limits, business staff, fans,
// atmosphere, the layer setting, the cap rising with league revenue.
#include <doctest/doctest.h>

#include <algorithm>
#include <map>

#include "footballmgmt/business.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

TEST_CASE("business: max price never wins - revenue peaks near the sell-out price")
{
    Franchise f{DataDir(), {"stage4-8", 4141}};
    World& w = f.w();
    for (const auto& t : w.L.teams) {
        double best = 0, bestPrice = 0;
        for (double p = 0.6; p <= 2.0001; p += 0.05) {
            const GateQuote q = ticket_quote(w, t.id, "", p);
            if (q.revenueM > best) { best = q.revenueM; bestPrice = p; }
        }
        const GateQuote top = ticket_quote(w, t.id, "", 2.0);
        CHECK(top.revenueM < best * 0.8);
        CHECK(bestPrice < 1.6);
        CHECK(ticket_quote(w, t.id, "", bestPrice).fill > 0.94); // the peak sits at (about) a sell-out (0.05 price steps; #184's league gave 0.948)
    }
}

TEST_CASE("business: budget areas stay within the owner's minimums and maximums; staff roles and traits exist")
{
    Franchise f{DataDir(), {"stage4-8", 4242}};
    World& w = f.w();
    const Json& A = w.businessData.at("areas");
    for (const auto& t : w.L.teams) {
        const BusinessState& b = w.teams.at(t.id).business;
        CHECK(b.totalBudgetM > 0);
        for (const auto& [k, a] : A.items()) {
            REQUIRE(b.budget.count(k)); // #49: each area inside the owner's floor and ceiling
            CHECK(b.budget.at(k) >= b.floor.at(k) - 1e-6);
            CHECK(b.budget.at(k) <= b.ceiling.at(k) + 1e-6);
        }
        for (const char* r : {"President of business operations", "Marketing and sales director", "PR director"}) CHECK_FALSE(business_trait(w, t.id, r).empty());
        double mix = 0;
        for (const auto& [k, v] : b.mix) mix += v;
        CHECK(mix == doctest::Approx(1.0));
        CHECK(b.mix.size() == 7);
    }
}

TEST_CASE("business: a season of revenue, fan confidence and atmosphere [slow]")
{
    Franchise f{DataDir(), {"default-32", 4343}};
    f.run_league_year();
    World& w = f.w();
    double lo = 1e9, hi = 0, att = 0, capSum = 0;
    for (const auto& t : w.L.teams) {
        const auto& h = w.teams.at(t.id).business.history;
        REQUIRE_FALSE(h.empty());
        const BusinessBooks& k = h.back();
        lo = std::min(lo, k.revenue());
        hi = std::max(hi, k.revenue());
        att += k.attendance;
        capSum += k.capacity;
        CHECK(k.tvM > 0);
        CHECK(k.ticketsM > 0);
        CHECK(k.homeGames >= 8);
        CHECK(k.confidence >= 0);
        CHECK(k.confidence <= 100);
    }
    MESSAGE("revenue $" << lo << "M - $" << hi << "M, fill " << att / capSum);
    CHECK(hi / lo > 1.15);
    CHECK(hi / lo < 2.6);
    CHECK(att / capSum > 0.85);
}

// Split from the test above (Rob 2026-12-10: the longest test set the floor of a sliced run): the cap's part runs three
// years of the 8-team league instead of the 32 (the same cap rule reads league revenue in both).
TEST_CASE("business: the cap follows league revenue, set for the next season only [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 4343}};
    f.run_league_year();
    f.run_league_year();
    f.run_league_year();
    World& w = f.w();
    const int s = w.year.season;
    // #17: caps are set on cap day for the next season only (pro timing): nothing two seasons ahead
    CHECK(w.capBySeason.count(s) == 1);
    CHECK(w.capBySeason.count(s + 2) == 0);
    const double g = static_cast<double>(league_cap(w, s)) / static_cast<double>(league_cap(w, s - 1)) - 1.0;
    MESSAGE("cap growth " << g);
    CHECK(g >= 0.0);
    CHECK(g <= 0.10 + 0.28 + 0.015 + 1e-9);
}

TEST_CASE("business: the layer off gives a fixed budget, no atmosphere edge and no fan confidence")
{
    Franchise f{DataDir(), {"stage4-8", 4444}};
    World& w = f.w();
    w.businessData["layer"] = "off";
    for (const auto& t : w.L.teams) {
        CHECK(atmosphere_edge(w, t.id) == 0.0);
        CHECK(fan_confidence(w, t.id) < 0);
    }
    business_new_league_year(w, w.year.season + 1);
    const auto& b = w.teams.at(w.L.teams[0].id).business;
    CHECK(b.budget.at("facilities") > 0);    // Topic 9 7a renamed the layers Off / Delegate / Full; "light" in older data reads as delegate
    w.businessData["layer"] = "light";
    CHECK(business_layer(w) == "delegate");
    w.businessData["layer"] = "delegate";
    CHECK(business_layer(w) == "delegate");
}

TEST_CASE("business: years of losing empty seats - the season price can't go below the floor (#178) [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 4545}};
    f.run_league_year();
    World& w = f.w();
    REQUIRE_FALSE(w.history.empty());
    const std::string loser = w.L.teams[0].id, winner = w.L.teams[1].id;
    // two past seasons: 2-15 for one club, 15-2 for the other; same fan confidence, nothing played yet
    w.history.push_back(w.history.back());
    for (auto it = w.history.rbegin(); it != w.history.rbegin() + 2; ++it) {
        auto& l = it->standings.of(loser);
        auto& v = it->standings.of(winner);
        l.w = 2; l.l = 15; l.t = 0;
        v.w = 15; v.l = 2; v.t = 0;
    }
    w.season.results.clear();
    for (const auto& id : {loser, winner}) w.teams.at(id).business.confidence = 45;
    business_new_league_year(w, w.year.season);
    const double floor = w.businessData.at("tickets").at("priceMin").get<double>();
    const BusinessState& L = w.teams.at(loser).business;
    const BusinessState& V = w.teams.at(winner).business;
    CHECK(L.seasonPrice >= floor - 1e-9);
    const GateQuote ql = ticket_quote(w, loser, "", L.seasonPrice), qv = ticket_quote(w, winner, "", V.seasonPrice);
    MESSAGE("loser price " << L.seasonPrice << " fill " << ql.fill << "; winner price " << V.seasonPrice << " fill " << qv.fill);
    CHECK(ql.fill < 0.9);
    CHECK(ql.fill > 0.5);
    CHECK(qv.fill > 0.9);
    CHECK(V.seasonPrice > L.seasonPrice);
}
