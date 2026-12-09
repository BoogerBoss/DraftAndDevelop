// MG28: the locker room - tiers, groups, captains, chemistry, buy-in, atmosphere, trade requests (Topic 5 B).
#include <doctest/doctest.h>

#include <map>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mood.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

} // namespace

TEST_CASE("locker: tiers, one group per player, captains")
{
    Lab L;
    build_all_depth_charts(L.w);
    locker_form(L.w, L.A);
    const LockerRoom& R = L.w.teams.at(L.A).locker;
    std::map<std::string, int> tiers;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        tiers[tier_of(L.w, L.A, p->id)]++;
        CHECK(R.group.count(p->id) == 1); // exactly one group (or a loner)
    }
    MESSAGE("leaders " << tiers["leader"] << ", voices " << tiers["voice"] << ", core " << tiers["core"] << ", low sway " << tiers["low"]
                       << "; groups " << R.groupSeeds.size() << ", captains " << R.captains.size());
    CHECK(tiers["leader"] <= 3); // #87 C2: by thresholds, so a young room can have none
    CHECK(tiers["leader"] + tiers["voice"] >= 1);
    CHECK(R.groupSeeds.size() >= 3);
    CHECK(R.groupSeeds.size() <= 5);
    CHECK(R.captains.size() == 3);
    int loners = 0;
    for (const auto& [id, g] : R.group) loners += g < 0;
    CHECK(loners < static_cast<int>(R.group.size()) / 2);
}

TEST_CASE("locker: an unhappy player asks to be traded; buy-in and atmosphere follow the room")
{
    Lab L;
    build_all_depth_charts(L.w);
    locker_form(L.w, L.A);
    Player* p = nullptr;
    for (Player* q : L.w.on_team(L.A, Status::Roster))
        if (tier_of(L.w, L.A, q->id) == "low") { p = q; break; }
    REQUIRE(p);
    p->personality[static_cast<std::size_t>(L.w.pd.trait("ego"))] = 16;
    for (int i = 0; i < 6; ++i) add_mood_reason(L.w, p->id, "promise_broken", "test");
    const double before = L.w.teams.at(L.A).locker.buyIn;
    for (int k = 0; k < 3; ++k) locker_week(L.w, L.A);
    CHECK(L.w.files.at(p->id).tradeRequested);
    int requests = 0;
    for (const auto& t : L.w.log) requests += t.kind == "trade_request" && t.playerId == p->id;
    CHECK(requests == 1);
    const LockerRoom& R = L.w.teams.at(L.A).locker;
    MESSAGE("buy-in " << before << " -> " << R.buyIn << ", atmosphere " << R.atmosphere);
    CHECK(R.buyIn >= 0);
    CHECK(R.buyIn <= 100);
    CHECK_FALSE(R.atmosphere.empty());
}

TEST_CASE("locker: a season of the room: chemistry, pairings and the placeholder effect stay small [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 3030}};
    f.run_league_year();
    World& w = f.w();
    for (const auto& t : w.L.teams) {
        const double s = chemistry_strength(w, t.id);
        CHECK(std::abs(s * w.placeholder.pointsPerStrength) < 6.0); // #87: the room's measures, points a game (budget about -10 .. +3)
        CHECK_FALSE(w.teams.at(t.id).locker.tier.empty());
    }
}

TEST_CASE("locker: the captain's mood boost comes when he's named, not again at every re-form (audit F13)")
{
    Lab L;
    build_all_depth_charts(L.w);
    locker_form(L.w, L.A);
    const LockerRoom& R = L.w.teams.at(L.A).locker;
    REQUIRE_FALSE(R.captains.empty());
    auto boosts = [&](const std::string& id) {
        int n = 0;
        for (const auto& m : L.w.files.at(id).mood) n += m.kind == "captain";
        return n;
    };
    const std::string cap = R.captains[0];
    const int once = boosts(cap);
    CHECK(once >= 1);
    locker_form(L.w, L.A); // re-formed (league year, cut-down): the same captains
    locker_form(L.w, L.A);
    if (std::count(R.captains.begin(), R.captains.end(), cap)) CHECK(boosts(cap) == once);
}
