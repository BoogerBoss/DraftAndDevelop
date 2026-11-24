// #61 multi-team trades: the three-team deal's shape and legality, each team's own view, the deal carried out as one,
// the third-team search from blocked two-team deals, your offers.
#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/trade3.h"

using namespace fmgmt;

namespace {

// the team's cheapest tradeable player this season (so the taker fits him under the cap)
const Player* any_player(const World& w, const std::string& team)
{
    const int s = cap_season(w);
    const Player* best = nullptr;
    Money low = 0;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (auto c = w.contracts.find(p->id); c != w.contracts.end() && !c->second.noTrade)
            if (const ContractYear* y = c->second.year(s); y && (!best || y->base < low)) { low = y->base; best = p; }
    return best;
}

const DraftPick* late_pick(const World& w, const std::string& team)
{
    const DraftPick* best = nullptr;
    for (const auto& pk : w.picks)
        if (pk.owner == team && pk.usedOn.empty() && pk.year >= w.upcoming_draft_year() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts &&
            (!best || pk.round > best->round))
            best = &pk;
    return best;
}

// in season the 53s are full: cut the team's least valuable player so it can take one in
void make_room(World& w, const std::string& team)
{
    // (the least valuable first; a release can be refused, e.g. a hurt player, so go on to the next)
    std::vector<Player*> ros = w.on_team(team, Status::Roster);
    std::stable_sort(ros.begin(), ros.end(), [&](const Player* x, const Player* y) { return w.value(*x, team) < w.value(*y, team); });
    for (const Player* q : ros)
        if (release_player(w, team, q->id, "test").empty()) return;
}

// the first team from index i on that has a late pick to trade
std::string team_with_pick(const World& w, std::size_t i, const std::string& notA, const std::string& notB)
{
    for (; i < w.L.teams.size(); ++i)
        if (w.L.teams[i].id != notA && w.L.teams[i].id != notB && late_pick(w, w.L.teams[i].id)) return w.L.teams[i].id;
    return "";
}

} // namespace

TEST_CASE("#61 a three-team deal: shape, each side's view, legality")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string a = w.L.teams[0].id, b = w.L.teams[1].id, c = w.L.teams[2].id;
    make_room(w, b);
    const Player* pa = any_player(w, a);
    const DraftPick* kb = late_pick(w, b);
    const DraftPick* kc = late_pick(w, c);
    REQUIRE(pa);
    REQUIRE(kb);
    REQUIRE(kc);
    ThreeTeamDeal d;
    d.teams = {a, b, c};
    d.legs = {{pa->id, false, a, b}, {kb->id, true, b, c}, {kc->id, true, c, a}};
    // each side as a two-team proposal against the others
    const TradeProposal sa = three_team_side(w, d, a);
    CHECK(sa.to == a);
    CHECK(sa.toPlayers == std::vector<std::string>{pa->id});
    CHECK(sa.fromPicks == std::vector<std::string>{kc->id});
    CHECK(sa.from == c);
    const TradeProposal sb = three_team_side(w, d, b);
    CHECK(sb.fromPlayers == std::vector<std::string>{pa->id});
    CHECK(sb.toPicks == std::vector<std::string>{kb->id});
    INFO(check_three_team(w, d));
    CHECK(check_three_team(w, d).empty());
    CHECK(three_team_verdicts(w, d).size() == 3);
    // shape errors
    ThreeTeamDeal two = d;
    two.teams = {a, b, b};
    CHECK(!check_three_team(w, two).empty());
    ThreeTeamDeal twice = d;
    twice.legs.push_back({pa->id, false, a, c});
    CHECK(!check_three_team(w, twice).empty());
    ThreeTeamDeal nothing = d;
    nothing.legs = {{pa->id, false, a, b}, {kb->id, true, b, a}}; // c gets nothing
    CHECK(!check_three_team(w, nothing).empty());
    ThreeTeamDeal notHis = d;
    notHis.legs[0].from = c; // not c's player
    CHECK(!check_three_team(w, notHis).empty());
}

TEST_CASE("#61 a three-team deal is carried out as one")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string a = w.L.teams[3].id, b = w.L.teams[4].id, c = w.L.teams[5].id;
    make_room(w, b);
    const Player* pa = any_player(w, a);
    const DraftPick* kb = late_pick(w, b);
    const DraftPick* kc = late_pick(w, c);
    REQUIRE(pa);
    REQUIRE(kb);
    REQUIRE(kc);
    ThreeTeamDeal d;
    d.teams = {a, b, c};
    d.why = "yours";
    d.legs = {{pa->id, false, a, b}, {kb->id, true, b, c}, {kc->id, true, c, a}};
    INFO(check_three_team(w, d));
    REQUIRE(check_three_team(w, d).empty());
    const std::string pid = pa->id, kbid = kb->id, kcid = kc->id;
    const std::size_t logBefore = w.log.size(), trades = w.threeTeamDeals.size();
    REQUIRE(execute_three_team(w, d).empty());
    CHECK(w.player(pid)->teamId == b);
    for (const auto& pk : w.picks) {
        if (pk.id == kbid) CHECK(pk.owner == c);
        if (pk.id == kcid) CHECK(pk.owner == a);
    }
    REQUIRE(w.threeTeamDeals.size() == trades + 1);
    CHECK(w.threeTeamDeals.back().get.size() == 3);
    CHECK(w.threeTeamDeals.back().day == w.today);
    // one deal line in the log (the legs log their players, not three trade lines)
    int dealLines = 0, tradeLines = 0;
    for (std::size_t i = logBefore; i < w.log.size(); ++i) {
        dealLines += w.log[i].kind == "three_team_trade";
        tradeLines += w.log[i].kind == "trade";
    }
    CHECK(dealLines == 1);
    CHECK(tradeLines == 0);
    // the same deal again is no longer legal (the assets moved)
    CHECK(!check_three_team(w, d).empty());
}

TEST_CASE("#61 the third-team search: every suggestion is legal and liked by all three")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    // the tightest team asks for another team's most expensive player for a late pick: often over the cap
    const int s = cap_season(w);
    std::string tight;
    for (const auto& t : w.L.teams)
        if (tight.empty() || cap_room(w, t.id, s) < cap_room(w, tight, s)) tight = t.id;
    int checked = 0;
    for (const auto& o : w.L.teams) {
        if (o.id == tight || checked >= 6) continue;
        const Player* big = nullptr;
        Money top = 0;
        for (const Player* p : w.on_team(o.id, Status::Roster))
            if (auto c = w.contracts.find(p->id); c != w.contracts.end() && !c->second.noTrade)
                if (const ContractYear* y = c->second.year(s); y && y->base > top) { top = y->base; big = p; }
        const DraftPick* k = late_pick(w, tight);
        if (!big || !k) continue;
        TradeProposal t;
        t.from = tight;
        t.to = o.id;
        t.toPlayers = {big->id};
        t.fromPicks = {k->id};
        ++checked;
        for (const auto& d : find_third_team(w, t)) {
            CHECK(d.teams.size() == 3);
            CHECK((d.why == "salary" || d.why == "asset"));
            CHECK(check_three_team(w, d).empty());
            CHECK(three_team_accepted(w, d));
        }
    }
    CHECK(checked > 0);
}

TEST_CASE("#61 an AI-built deal with your team is one to-do item; your answer is checked")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[2] - 3);
    const std::string a = w.L.teams[5].id, b = w.L.teams[6].id, c = team_with_pick(w, 7, a, b);
    REQUIRE(!c.empty());
    make_room(w, b);
    w.userTeam = c;
    const Player* pa = any_player(w, a);
    const DraftPick* kb = late_pick(w, b);
    const DraftPick* kc = late_pick(w, c);
    REQUIRE(pa);
    REQUIRE(kb);
    REQUIRE(kc);
    ThreeTeamDeal d;
    d.teams = {a, b, c};
    d.why = "salary";
    d.legs = {{pa->id, false, a, b}, {kb->id, true, b, c}, {kc->id, true, c, a}};
    offer_three_to_user(w, d);
    REQUIRE(w.threeTeamOffers.size() == 1);
    const int id = w.threeTeamOffers[0].id;
    CHECK(!respond_to_three_team(w, id + 100, "accept").empty());
    CHECK(respond_to_three_team(w, id, "decline").empty());
    CHECK(w.threeTeamOffers.empty());
    CHECK(w.player(pa->id)->teamId == a); // nothing moved
}
