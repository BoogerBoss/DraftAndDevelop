// #40 A6-A10: the trade finder, the block, incoming offers, trade tags as messages, the no-trade clause, permission
// to seek a trade, delegated-GM limits, the undrafted scramble.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/trade_tools.h"

using namespace fmgmt;

namespace {
struct TradeLab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    TradeLab() { f.run_until(w.year.start + 30); }
};
} // namespace

TEST_CASE("#40 A6 the trade finder: up to 8 partners, 3 packages each, every package legal, priced by your staff")
{
    TradeLab L;
    const std::string team = L.w.L.teams[0].id;
    const auto ideas = find_trades_for_position(L.w, team, "WR");
    CHECK(ideas.size() <= 8);
    for (const auto& i : ideas) {
        CHECK(i.team != team);
        CHECK(i.packages.size() <= 3);
        CHECK(i.packages.size() == i.give.size());
        for (std::size_t k = 0; k < i.packages.size(); ++k) {
            CHECK(check_trade(L.w, i.packages[k]).empty());
            CHECK(i.give[k] > 0);
        }
    }
    // shopping your own player: offers from teams by their need
    const Player* mine = L.w.on_team(team, Status::Roster).front();
    for (const auto& i : shop_player(L.w, team, mine->id)) {
        CHECK(i.packages.size() <= 3);
        for (const auto& t : i.packages) CHECK(t.toPlayers.front() == mine->id);
    }
}

TEST_CASE("#40 A6 the block and trade tags: For sale is listed; trading a Not for sale player costs nothing (a message)")
{
    TradeLab L;
    const std::string team = L.w.L.teams[1].id;
    auto roster = L.w.on_team(team, Status::Roster);
    REQUIRE(roster.size() > 3);
    REQUIRE(set_tag(L.w, team, roster[0]->id, "for_sale").empty());
    bool listed = false;
    for (const auto& b : trade_block(L.w)) listed = listed || b.playerId == roster[0]->id;
    CHECK(listed);
    REQUIRE(set_tag(L.w, team, roster[1]->id, "not_for_sale").empty());
    CHECK(tag_reaction(L.w, roster[1]->id).ask == doctest::Approx(1.25));
    REQUIRE(set_tag(L.w, team, roster[2]->id, "untouchable").empty());
    CHECK(tag_reaction(L.w, roster[2]->id).ask == doctest::Approx(1.6));
}

TEST_CASE("#40 A6 incoming offers to your team are to-do items with a deadline; A11 delegation limits")
{
    TradeLab L;
    const std::string me = L.w.L.teams[2].id, them = L.w.L.teams[3].id;
    L.w.userTeam = me;
    TradeProposal t;
    t.from = them;
    t.to = me;
    t.toPlayers = {L.w.on_team(me, Status::Roster).back()->id};
    for (const auto& pk : L.w.picks)
        if (pk.owner == them && pk.usedOn.empty() && pk.round == 7) { t.fromPicks = {pk.id}; break; }
    offer_to_user(L.w, t);
    REQUIRE(L.w.incomingOffers.size() == 1);
    CHECK(L.w.incomingOffers[0].deadline == L.w.today + 2);
    const int id = L.w.incomingOffers[0].id;
    CHECK(respond_to_offer(L.w, id, "decline").empty());
    CHECK(L.w.incomingOffers.empty());
    offer_to_user(L.w, t);
    const int second = L.w.incomingOffers.back().id;
    L.f.run_until(L.w.today + 4); // the day after the deadline has been processed
    for (const auto& o : L.w.incomingOffers) CHECK(o.id != second); // expired (AI teams may have made new offers since)
    for (const auto& o : L.w.incomingOffers) CHECK(o.deadline >= L.w.today - 1);
    // delegation: a first-round pick or a big guarantee comes to you
    World::DelegationLimits lim;
    lim.maxGuarantee = 20000000;
    L.w.delegationLimits[me] = lim;
    CHECK(needs_approval_signing(L.w, me, 30000000));
    CHECK_FALSE(needs_approval_signing(L.w, me, 10000000));
    TradeProposal give1st;
    give1st.from = me;
    give1st.to = them;
    for (const auto& pk : L.w.picks)
        if (pk.owner == me && pk.round == 1 && pk.usedOn.empty()) { give1st.fromPicks = {pk.id}; break; }
    CHECK(needs_approval_trade(L.w, me, give1st));
}

TEST_CASE("#40 A10 the no-trade clause blocks a trade unless he waives it; permission to seek a trade")
{
    TradeLab L;
    const std::string a = L.w.L.teams[4].id, b = L.w.L.teams[5].id;
    Player* p = L.w.on_team(a, Status::Roster).front();
    Contract& c = L.w.contracts.at(p->id);
    c.noTrade = true;
    TradeProposal t;
    t.from = a;
    t.to = b;
    t.fromPlayers = {p->id};
    const std::string why = check_trade(L.w, t);
    CHECK((why.empty() || why.find("no-trade") != std::string::npos));
    CHECK(waives_no_trade(L.w, p->id, b) == why.empty());
    c.noTrade = false;
    // permission: on the block as For sale, pleased
    CHECK(grant_trade_permission(L.w, a, p->id).empty());
    CHECK(tag_of(L.w, p->id) == "for_sale");
    CHECK(L.w.files.at(p->id).tradePermission);
}

TEST_CASE("#40 A8 the undrafted scramble: budgets, bids, players choosing")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.day_of("udfa") + 1);
    const int s = cap_season(w);
    REQUIRE(w.udfaBudgetUsed.count(s));
    double used = 0;
    for (const auto& [team, share] : w.udfaBudgetUsed.at(s)) {
        CHECK((share >= 0 && share <= 1.0 + 1e-9));
        used += share;
    }
    CHECK(used / static_cast<double>(w.udfaBudgetUsed.at(s).size()) > 0.3); // most teams spend much of their budget
    int udfa = 0;
    for (const auto& [id, c] : w.contracts) udfa += c.kind == "udfa" && c.signedSeason == s;
    CHECK(udfa > 0);
}
