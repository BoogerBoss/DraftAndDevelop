// #62 Part C: exploit probes, scripted offers from your team that should be refused (or accepted only at a fair price).
// Permanent: a later change can't reopen them. (Probe 5, a player the AI can't see clearly, is statistical: the
// referee's fog split in the #62 review covers it.)
#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/contract_types.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/trades.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"default-32", 2027}}; // the real league: the pick chart is a 32-team chart
    World& w = f.w();
    std::string me, ai;
    Lab()
    {
        w.userTeam = w.L.teams[0].id;
        f.run_until(w.year.start + 45); // the offseason trading window, after the market's first rush
        me = w.userTeam;
        // the partner: the AI team with the most cap room (so the cap isn't why an offer fails)
        Money most = -1;
        for (const auto& t : w.L.teams)
            if (t.id != me && cap_room(w, t.id, cap_season(w)) > most) { most = cap_room(w, t.id, cap_season(w)); ai = t.id; }
    }
    std::vector<const Player*> roster(const std::string& team, bool best)
    {
        std::vector<const Player*> r;
        for (const Player* p : w.on_team(team, Status::Roster)) r.push_back(p);
        std::stable_sort(r.begin(), r.end(), [&](const Player* a, const Player* b) { return best ? a->overall > b->overall : a->overall < b->overall; });
        return r;
    }
    std::vector<const DraftPick*> picks(const std::string& team, int minRound, int maxRound)
    {
        std::vector<const DraftPick*> out;
        for (const auto& pk : w.picks)
            if (pk.owner == team && pk.usedOn.empty() && pk.round >= minRound && pk.round <= maxRound && pk.year >= w.upcoming_draft_year() &&
                pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts)
                out.push_back(&pk);
        return out;
    }
    // make room on a full 90 so a trade's body count can't be the reason
    void room(const std::string& team, int n)
    {
        for (int i = 0; i < n; ++i) {
            auto r = roster(team, false);
            if (r.empty()) return;
            release_player(w, team, r.front()->id, "test");
        }
    }
};

} // namespace

TEST_CASE("#62 probe 1: lots of junk for one star is refused")
{
    Lab L;
    const Player* star = L.roster(L.ai, true).front();
    auto junk = L.roster(L.me, false);
    TradeProposal t;
    t.from = L.me;
    t.to = L.ai;
    t.toPlayers = {star->id};
    for (int i = 0; i < 5; ++i) t.fromPlayers.push_back(junk[static_cast<std::size_t>(i)]->id);
    L.room(L.ai, 5);
    const TradeValuation v = answer_trade(L.w, L.ai, t);
    INFO(v.why);
    CHECK_FALSE(v.accept);
}

TEST_CASE("#62 probe 2: a pile of late picks for a first is refused")
{
    Lab L;
    const auto late = L.picks(L.me, 5, 7);
    const auto firsts = L.picks(L.ai, 1, 1);
    REQUIRE(late.size() >= 4);
    REQUIRE_FALSE(firsts.empty());
    TradeProposal t;
    t.from = L.me;
    t.to = L.ai;
    t.kind = "picks";
    for (const DraftPick* pk : late) t.fromPicks.push_back(pk->id);
    t.toPicks = {firsts.front()->id};
    const TradeValuation v = answer_trade(L.w, L.ai, t);
    INFO(v.why << " get " << v.get << " give " << v.give);
    CHECK_FALSE(v.accept);
}

TEST_CASE("#62 probe 3: trade him away, then back for less: refused")
{
    Lab L;
    // the best pick the AI will give for one of my good players (the first of my best ten it will pay a pick for:
    // an old player on a one-year deal over his market may fetch nothing)
    L.room(L.ai, 1);
    std::string xid, paid;
    const auto best = L.roster(L.me, true);
    for (std::size_t k = 0; k < best.size() && k < 10 && paid.empty(); ++k)
        for (int round = 1; round <= 7 && paid.empty(); ++round)
            for (const DraftPick* pk : L.picks(L.ai, round, round)) {
                TradeProposal t;
                t.from = L.me;
                t.to = L.ai;
                t.fromPlayers = {best[k]->id};
                t.toPicks = {pk->id};
                const TradeValuation v = evaluate_trade(L.w, L.ai, t);
                if (v.accept && check_trade(L.w, t).empty() && execute_trade(L.w, t).empty()) { xid = t.fromPlayers.front(); paid = pk->id; break; }
            }
    REQUIRE_FALSE(paid.empty());
    REQUIRE(L.w.player(xid)->teamId == L.ai);
    int paidRound = 0;
    for (const auto& pk : L.w.picks)
        if (pk.id == paid) paidRound = pk.round;
    // back for a strictly later pick of mine: refused
    for (const DraftPick* pk : L.picks(L.me, paidRound + 1, 7)) {
        TradeProposal back;
        back.from = L.me;
        back.to = L.ai;
        back.toPlayers = {xid};
        back.fromPicks = {pk->id};
        const TradeValuation v = evaluate_trade(L.w, L.ai, back);
        INFO("round " << pk->round << ": " << v.why);
        CHECK_FALSE(v.accept);
    }
}

// #146 (closed 2026-12-07): a contract far over his market is a burden the taker counts (its cap dollars at his cap
// pressure), so a bad deal never goes for free; a real sweetener takes it on. A fairly paid player carries none.
TEST_CASE("#62 probe 4: dumping a bad contract with nothing attached is refused")
{
    Lab L;
    const int s = cap_season(L.w);
    // a declining veteran on a big four-year deal
    const Player* vet = nullptr;
    for (const Player* p : L.w.on_team(L.me, Status::Roster))
        if (p->age >= 30 && L.w.contracts.count(p->id) && (!vet || p->overall > vet->overall)) vet = p;
    REQUIRE(vet);
    const Money pay = std::max<Money>(20'000'000, 3 * market_apy(L.w, *vet, s)); // three times what he'd get
    Contract& c = L.w.contracts.at(vet->id);
    c.years.clear();
    for (int y = 0; y < 4; ++y) {
        ContractYear cy;
        cy.season = s + y;
        cy.base = pay;
        cy.guaranteed = y < 2 ? cy.base : 0;
        c.years.push_back(cy);
    }
    L.w.new_serial();
    TradeProposal t;
    t.from = L.me;
    t.to = L.ai;
    t.fromPlayers = {vet->id};
    t.kind = "cap_dump";
    L.room(L.ai, 1);
    const TradeValuation v = answer_trade(L.w, L.ai, t);
    INFO(L.w.player(vet->id)->name() << " (" << vet->age << ", " << vet->overall << ", 4 x " << pay / 1000000 << "M): " << v.why << " get " << v.get << " give " << v.give);
    CHECK_FALSE(v.accept);
    CHECK(v.reason == "bad_contract");
    CHECK(contract_burden(L.w, L.ai, *vet) > 0);
    // a sweetener takes it on: our picks, best first, until they say yes (at most our first three rounds)
    const auto pk = L.picks(L.me, 1, 3);
    bool took = false;
    std::size_t used = 0;
    for (; used < pk.size() && !took; ++used) {
        t.fromPicks.push_back(pk[used]->id);
        took = evaluate_trade(L.w, L.ai, t).accept;
    }
    MESSAGE("bad contract taken with " << used << " picks attached (" << std::string(took ? "yes" : "no") << "); burden " << contract_burden(L.w, L.ai, *vet));
    CHECK(took);
    CHECK(used >= 1);
    // a player paid at his market carries no burden
    for (const Player* p : L.w.on_team(L.ai, Status::Roster)) {
        auto c = L.w.contracts.find(p->id);
        if (c == L.w.contracts.end() || cap_hit(L.w, c->second, s) > market_apy(L.w, *p, s)) continue;
        bool later = false;
        for (int y = 1; y < 4; ++y) later = later || cap_hit(L.w, c->second, s + y) > 1.3 * market_apy(L.w, *p, s);
        if (later) continue;
        CHECK(contract_burden(L.w, L.me, *p) == doctest::Approx(0.0));
        break;
    }
}

TEST_CASE("#62 probe 6: the same offer again and again gets the same answer, then the GM stops taking calls")
{
    Lab L;
    const Player* star = L.roster(L.ai, true).front();
    TradeProposal t;
    t.from = L.me;
    t.to = L.ai;
    t.toPlayers = {star->id};
    t.fromPicks = {L.picks(L.me, 3, 3).front()->id};
    const TradeValuation a = answer_trade(L.w, L.ai, t);
    CHECK_FALSE(a.accept);
    const TradeValuation b = answer_trade(L.w, L.ai, t);
    CHECK(b.accept == a.accept);
    CHECK(b.give == doctest::Approx(a.give));
    answer_trade(L.w, L.ai, t); // a third: annoyed
    CHECK(answer_trade(L.w, L.ai, t).reason == "not_taking_calls");
    // no re-rolling: the AI's own evaluation of the same offer is the same on the same day
    CHECK(evaluate_trade(L.w, L.ai, t).get == doctest::Approx(evaluate_trade(L.w, L.ai, t).get));
}

TEST_CASE("#62 probe 7: a free agent signed cheaply and flipped at once fetches no more than he's worth")
{
    Lab L;
    const Player* fa = nullptr;
    for (const auto& p : L.w.st.players)
        if (p.status == Status::FreeAgent && p.overall < 72 && (!fa || p.overall > fa->overall)) fa = &p;
    if (!fa) { // nobody unsigned: a vested veteran of another team released for the probe
        const std::string other = L.w.L.teams[5].id;
        for (const Player* q : L.w.on_team(other, Status::Roster))
            if (q->overall < 72 && L.w.files.at(q->id).accrued >= L.w.rules.roster.vestedVeteranSeasons && (!fa || q->overall > fa->overall)) fa = q;
        REQUIRE(fa);
        REQUIRE(release_player(L.w, other, fa->id, "test").empty());
    }
    const std::string id = fa->id;
    L.room(L.me, 1);
    REQUIRE(sign_player(L.w, L.me, id, Status::Roster).empty());
    const auto firsts = L.picks(L.ai, 1, 1);
    REQUIRE_FALSE(firsts.empty());
    TradeProposal t;
    t.from = L.me;
    t.to = L.ai;
    t.fromPlayers = {id};
    t.toPicks = {firsts.front()->id};
    L.room(L.ai, 1);
    const TradeValuation v = answer_trade(L.w, L.ai, t);
    INFO(L.w.player(id)->name() << " (" << L.w.player(id)->overall << "): " << v.why);
    CHECK_FALSE(v.accept);
}

TEST_CASE("#62 probe 8: an offer to a team with no cap room is blocked")
{
    Lab L;
    const int s = cap_season(L.w);
    const Player* big = nullptr;
    Money most = 0;
    for (const Player* p : L.w.on_team(L.me, Status::Roster))
        if (auto c = L.w.contracts.find(p->id); c != L.w.contracts.end())
            if (const ContractYear* y = c->second.year(s); y && y->base > most) { most = y->base; big = p; }
    REQUIRE(big);
    // the AI team at the cap
    L.w.teams.at(L.ai).cap.psPaid[s] += cap_room(L.w, L.ai, s);
    TradeProposal t;
    t.from = L.me;
    t.to = L.ai;
    t.fromPlayers = {big->id};
    L.room(L.ai, 1);
    CHECK_FALSE(check_trade(L.w, t).empty());
}

TEST_CASE("#62 probe 9: a rebuilding team's young core costs more than a contender's")
{
    Lab L;
    // the AI's best young player
    const Player* kid = nullptr;
    const int s = cap_season(L.w);
    for (const Player* p : L.w.on_team(L.ai, Status::Roster)) {
        const auto c = L.w.contracts.find(p->id);
        if (p->age > 23 || c == L.w.contracts.end() || !c->second.year(s + 2)) continue; // under contract three seasons or more
        if (!kid || p->overall > kid->overall) kid = p;
    }
    REQUIRE(kid);
    auto price = [&](const std::string& dir) {
        REQUIRE(set_direction(L.w, L.ai, dir, "ai").empty());
        L.w.new_serial();
        TradeProposal t;
        t.from = L.me;
        t.to = L.ai;
        t.toPlayers = {kid->id};
        return evaluate_trade(L.w, L.ai, t).give; // what he's worth to them, in their view
    };
    const double contend = price("win_now");
    const double rebuild = price("rebuild");
    INFO(kid->name() << " age " << kid->age << " " << kid->position << " ovr " << kid->overall << " pot " << kid->overallPotential << ": win now " << contend << ", rebuild " << rebuild);
    CHECK(rebuild > contend);
}
