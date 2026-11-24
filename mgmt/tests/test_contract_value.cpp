// #45 A1-A3, A11: offer shapes, a player's value of each part, his self-belief, asks anchored on comparables.
#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/contract_value.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {
struct ValueLab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    ValueLab() { f.run_until(w.year.start + 30); }
    // the best and a depth player at a position, by truth
    std::pair<Player*, Player*> best_and_depth(const std::string& group)
    {
        Player *best = nullptr, *depth = nullptr;
        for (auto& p : w.st.players) {
            if (p.group != group || p.status != Status::Roster || p.teamId.empty()) continue;
            if (!best || p.overall > best->overall) best = &p;
            if (!depth || p.overall < depth->overall) depth = &p;
        }
        return {best, depth};
    }
};
Money cap_hit_year(const World& w, const Contract& c, int season) { return cap_hit(w, c, season); }
} // namespace

TEST_CASE("#45 A1 offer shapes: cap-friendly costs less now, team-friendly less later, max guarantees guarantees more")
{
    ValueLab L;
    auto [star, depth] = L.best_and_depth("WR");
    REQUIRE(star);
    const int s = cap_season(L.w);
    const Money apy = 20000000;
    auto build = [&](const char* shape, int voids = 0) {
        return build_contract(L.w, *star, star->teamId, "veteran", s, shape_terms(L.w, *star, apy, 4, shape, voids));
    };
    const Contract capF = build("cap_friendly"), even = build("even"), team = build("team_friendly"), maxG = build("max_guarantees");
    CHECK(cap_hit_year(L.w, capF, s) < cap_hit_year(L.w, even, s));
    CHECK(cap_hit_year(L.w, team, s + 3) < cap_hit_year(L.w, even, s + 3));
    CHECK(guaranteed_at_signing(maxG) > guaranteed_at_signing(even));
    // void years spread the bonus over more seasons: a lower hit now
    const Contract voided = build("cap_friendly", 2);
    CHECK(cap_hit_year(L.w, voided, s) < cap_hit_year(L.w, capF, s));
    for (const char* sh : kOfferShapes) CHECK(valid_shape(sh));
    CHECK_FALSE(valid_shape("balloon"));
}

TEST_CASE("#45 A2 a player values each part: guarantees over hope, a depth player fears the cut more than a star")
{
    ValueLab L;
    auto [star, depth] = L.best_and_depth("CB");
    REQUIRE(star);
    REQUIRE(depth);
    const PartWeights ws = part_weights(L.w, *star, star->teamId, 4), wd = part_weights(L.w, *depth, depth->teamId, 4);
    CHECK(ws.keepChance[0] > 0.85);
    CHECK(wd.keepChance[0] < ws.keepChance[0]);
    CHECK(ws.keepChance[3] < ws.keepChance[0]); // compounding by year
    CHECK(ws.fullGuar >= 0.95);
    CHECK(ws.injuryGuar < ws.fullGuar);
    // the same money a year: the max-guarantee shape is worth more to him than the market's own, more so to a depth player
    const int s = cap_season(L.w);
    const Offer even{4, 3000000, {}, "even", 0}, maxG{4, 3000000, {}, "max_guarantees", 0};
    const double fs = offer_value_factor(L.w, star->teamId, *star, maxG), fd = offer_value_factor(L.w, depth->teamId, *depth, maxG);
    CHECK(offer_value_factor(L.w, star->teamId, *star, even) == doctest::Approx(1.0));
    CHECK(fs >= 1.0);
    CHECK(fd >= fs);
    (void)s;
}

TEST_CASE("#45 A3 self-belief: young confident players believe in more than today; a veteran believes in today")
{
    ValueLab L;
    Player* young = nullptr;
    Player* vet = nullptr;
    for (auto& p : L.w.st.players) {
        if (p.status != Status::Roster) continue;
        if (!young && p.age <= 23 && p.potential(L.w.pd) - p.overall >= 8) young = &p;
        if (!vet && p.age >= 31) vet = &p;
    }
    REQUIRE(young);
    REQUIRE(vet);
    const auto ego = static_cast<std::size_t>(L.w.pd.trait("ego"));
    young->personality[ego] = 18;
    CHECK(self_belief(L.w, *young, 3) > young->overall);
    CHECK(self_belief(L.w, *young, 3) >= self_belief(L.w, *young, 1));
    CHECK(self_belief(L.w, *vet, 3) == doctest::Approx(self_belief(L.w, *vet, 0)));
    // his belief prices into his ask: more belief, a higher ask
    const int s = cap_season(L.w);
    CHECK(market_apy_at(L.w, *young, s, young->overall + 8) > market_apy_at(L.w, *young, s, young->overall));
}

TEST_CASE("#45 A11 asks anchored on comparables: the best resets the market, guarantees rise with standing")
{
    ValueLab L;
    auto [star, depth] = L.best_and_depth("QB");
    REQUIRE(star);
    const int s = cap_season(L.w);
    const auto& table = market_table(L.w, "QB");
    REQUIRE(table.size() >= 3);
    for (std::size_t i = 1; i < table.size(); ++i) CHECK(table[i - 1].apyShare >= table[i].apyShare);
    const Standing st = standing(L.w, *star, s);
    CHECK(st.rank <= 3);
    CHECK(st.band == "best");
    // the biggest current deal (his own aside) plus 2-8 %
    double top = 0;
    for (const auto& r : table)
        if (r.playerId != star->id) { top = r.apyShare; break; }
    CHECK(static_cast<double>(st.anchorApy) >= top * 1.02 * static_cast<double>(league_cap(L.w, s)) - 1.0);
    CHECK(static_cast<double>(st.anchorApy) <= top * 1.08 * static_cast<double>(league_cap(L.w, s)) + 1.0);
    CHECK(st.anchorGuar > 0);
    CHECK_FALSE(st.comparables.empty());
    // a depth player at a deep position (beyond the top 25) has no anchor (an 8-team league has only ~24 QBs)
    const auto [bestWr, depthWr] = L.best_and_depth("WR");
    REQUIRE(depthWr);
    if (standing(L.w, *depthWr, s).rank > 25) CHECK(standing(L.w, *depthWr, s).band == "none");
    (void)bestWr;
    (void)depth;
    // his ask carries the anchor and the guarantee; an offer far under that guarantee is a lowball even at his money
    const Ask a = player_ask(L.w, star->id, star->teamId);
    if (a.willing) {
        CHECK(a.guaranteed == st.anchorGuar);
        CHECK(a.apy >= st.anchorApy / 10000 * 10000 - 10000);
        Offer cheapGuar{a.years, a.apy, {}, "team_friendly", 0};
        Offer bigGuar{a.years, a.apy, {}, "max_guarantees", 0};
        CHECK(guarantee_lowball(L.w, star->teamId, *star, cheapGuar, a) >= guarantee_lowball(L.w, star->teamId, *star, bigGuar, a));
    }
}
