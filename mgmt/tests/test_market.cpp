// MG24M (Rob, mg23-market-changes.md): class-strength pick values by tier, the trade role scale, veteran
// ask anchoring, trade kinds and pick values in the record, and release savings under the top-51 rule.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballmgmt/class_tiers.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/trades.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 515}};
    World& w = f.w();
};

int idx(const World& w, const std::string& level)
{
    const auto& L = tier_levels(w);
    return static_cast<int>(std::find(L.begin(), L.end(), level) - L.begin());
}

} // namespace

TEST_CASE("market: each class has a true level per tier; teams see it or one step off; pick values follow")
{
    Lab L;
    const int up = L.w.upcoming_draft_year();
    const auto truth = class_tier_truth(L.w, up);
    REQUIRE(truth.size() == 3);
    int off = 0, n = 0;
    for (const auto& [tier, level] : truth)
        for (const auto& t : L.w.L.teams) {
            const std::string v = class_tier_view(L.w, t.id, up, tier);
            REQUIRE_FALSE(v.empty());
            CHECK(std::abs(idx(L.w, v) - idx(L.w, level)) <= 1);
            off += v != level;
            ++n;
        }
    MESSAGE("views one step off: " << off << " of " << n);
    CHECK(class_tier_view(L.w, "", up, "r1").size() > 0); // pundits' public view
    CHECK(class_tier_view(L.w, L.w.L.teams[0].id, up + 2, "r1").empty()); // no view two drafts out
    // pick value change: at most the table's extremes, half for next year's picks, none further out
    for (const auto& pk : L.w.picks) {
        const double a = pick_class_adj(L.w, L.w.L.teams[0].id, pk);
        const double cap = pk.round == 1 ? 0.15 : pk.round <= 3 ? 0.1 : 0.06;
        if (pk.year == up) CHECK(std::abs(a) <= cap + 1e-9);
        else if (pk.year == up + 1) CHECK(std::abs(a) <= cap / 2 + 1e-9);
        else CHECK(a == 0.0);
    }
}

TEST_CASE("market: a player is worth more where he'd start at a need than where he'd sit")
{
    Lab L;
    // the best WR in the league: a starter everywhere; a team's worst WR: a backup on his own team
    const Player* best = nullptr;
    const Player* worst = nullptr;
    for (const auto& p : L.w.st.players)
        if (p.status == Status::Roster && p.group == "WR") {
            if (!best || p.overall > best->overall) best = &p;
            if (p.teamId == L.w.L.teams[0].id && (!worst || p.overall < worst->overall)) worst = &p;
        }
    REQUIRE(best);
    REQUIRE(worst);
    for (const auto& t : L.w.L.teams) CHECK(trade_role_scale(L.w, t.id, *best) >= 1.0);
    CHECK(trade_role_scale(L.w, worst->teamId, *worst) < 1.0);
}

TEST_CASE("market: a veteran's ask anchors on his old contract and the anchor fades to zero by week 4")
{
    Lab L;
    World& w = L.w;
    Player* v = nullptr;
    for (auto& p : w.st.players)
        if (p.status == Status::Roster && p.age >= 30 && w.contracts.count(p.id)) { v = &p; break; }
    REQUIRE(v);
    release_player(w, v->teamId, v->id, "test");
    v->status = Status::FreeAgent;
    v->teamId.clear();
    const Money market = market_apy(w, *v, cap_season(w));
    w.file(v->id).lastApy = market * 2 + 5'000'000;
    w.today = w.year.start;
    const Money a0 = veteran_anchor(w, *v);
    const double gap = static_cast<double>(w.file(v->id).lastApy - market);
    MESSAGE("anchor at FA opening " << a0 / 1e6 << "M of a " << gap / 1e6 << "M gap (share " << veteran_anchor_share(w, *v) << ")");
    CHECK(static_cast<double>(a0) <= 0.2 * gap + 10000);
    CHECK(veteran_anchor_fade(w) == doctest::Approx(1.0));
    w.today = w.year.day_of("cutdown");
    const double atCut = veteran_anchor_fade(w);
    MESSAGE("left at the cut-down: " << atCut);
    CHECK(atCut >= 0.08);
    CHECK(atCut <= 0.25);
    w.today = w.year.weekGames.at(1);
    CHECK(veteran_anchor_fade(w) < atCut);
    w.today = w.year.weekGames.at(3) + 2;
    CHECK(veteran_anchor_fade(w) == doctest::Approx(0.0));
    CHECK(veteran_anchor(w, *v) == 0);
}

TEST_CASE("market: under the top-51 rule a player outside the 51 saves nothing when released")
{
    Lab L;
    World& w = L.w;
    w.today = w.year.start + 20; // offseason: top-51 counts
    const std::string team = w.L.teams[0].id;
    std::vector<std::pair<Money, std::string>> hits;
    for (const auto& [id, c] : w.contracts)
        if (c.teamId == team && c.kind != "practice_squad") hits.push_back({cap_hit(w, c, cap_season(w)), id});
    std::sort(hits.rbegin(), hits.rend());
    if (hits.size() > 52) {
        const std::string low = hits.back().second;
        CHECK(release_saving(w, low) <= 0);
        CHECK(release_saving(w, hits.front().second) <= hits.front().first - hits[51].first);
    }
}

TEST_CASE("market: a trade records its kind and the pick values both sides used")
{
    Lab L;
    World& w = L.w;
    const std::string a = w.L.teams[0].id, b = w.L.teams[1].id;
    const DraftPick* pa = nullptr;
    const DraftPick* pb = nullptr;
    for (const auto& pk : w.picks) {
        if (!pa && pk.owner == a && pk.year == w.upcoming_draft_year() && pk.round == 3) pa = &pk;
        if (!pb && pk.owner == b && pk.year == w.upcoming_draft_year() && pk.round == 4) pb = &pk;
    }
    REQUIRE(pa);
    REQUIRE(pb);
    TradeProposal t;
    t.from = a;
    t.to = b;
    t.fromPicks = {pa->id};
    t.toPicks = {pb->id};
    REQUIRE(execute_trade(w, t).empty());
    REQUIRE_FALSE(w.trades.empty());
    CHECK(w.trades.back().kind == "picks");
    CHECK(w.trades.back().pickValues.size() == 2);
}
