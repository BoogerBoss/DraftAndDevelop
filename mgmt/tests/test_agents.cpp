// #42 agents as people: the agents and agencies, clients, style from personality, relationships per GM both ways with
// fading, the opening ask's hooks, honesty, steering, holdouts and the fog.
#include <doctest/doctest.h>

#include <algorithm>
#include <set>

#include "footballmgmt/agency.h"
#include "footballmgmt/agents.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

TEST_CASE("#42 A1 about 120 agents, five big agencies holding most stars; every player has an agent")
{
    Franchise f(DataDir(), {"default-32", 2027});
    const World& w = f.w();
    CHECK(w.agents.size() == 120);
    std::set<std::string> agencies;
    int big = 0;
    for (const auto& a : w.agents) {
        CHECK_FALSE(a.first.empty());
        CHECK(a.negotiation >= 1);
        CHECK(a.negotiation <= 20);
        CHECK((a.style == "quick" || a.style == "fair" || a.style == "tough"));
        CHECK(a.bandPoint >= 0.0);
        CHECK(a.bandPoint <= 1.0);
        if (!a.agency.empty()) { agencies.insert(a.agency); ++big; }
    }
    CHECK(agencies.size() == 5);
    CHECK(big >= 30);
    int stars = 0, starsBig = 0;
    for (const auto& p : w.st.players) {
        if (p.status == Status::Retired) continue;
        if (!prospect_declared(w, p)) { CHECK_FALSE(w.agentOf.count(p.id)); continue; } // #65 A1: recruited when he declares
        REQUIRE_MESSAGE(w.agentOf.count(p.id), p.id);
        if (p.status == Status::Roster && p.overall >= 82) {
            ++stars;
            starsBig += !agent_for(w, p.id)->agency.empty();
        }
    }
    REQUIRE(stars > 10);
    CHECK(starsBig * 2 >= stars);
    // styles come from personality: tough agents are the money-hungry ones
    double toughFin = 0, quickFin = 0;
    int nt = 0, nq = 0;
    for (const auto& a : w.agents) {
        if (a.style == "tough") { toughFin += a.trait(w.pd, "financial_ambition"); ++nt; }
        if (a.style == "quick") { quickFin += a.trait(w.pd, "financial_ambition"); ++nq; }
    }
    REQUIRE(nt > 0);
    REQUIRE(nq > 0);
    CHECK(toughFin / nt > quickFin / nq + 2.0);
}

TEST_CASE("#42 A2 relationships are per GM, move both ways, fade a third a season, and a new GM starts fresh")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const Player* p = w.on_team(team, Status::Roster).front();
    const Agent* a = agent_for(w, p->id);
    REQUIRE(a);
    const std::string gm = gm_of(w, team);
    const double start = agent_relation_score(w, a->id, gm);
    agent_event(w, p->id, team, "insult");
    agent_event(w, p->id, team, "verbal_broken");
    const double after = agent_relation_score(w, a->id, gm);
    CHECK(after < start - 30);
    agent_event(w, p->id, team, "deal_done");
    CHECK(agent_relation_score(w, a->id, gm) > after);
    CHECK(w.ties.at(a->id + "|" + gm).reasons.size() == 3);
    // fades toward neutral
    const double before = agent_relation_score(w, a->id, gm);
    agents_season_end(w);
    CHECK(std::abs(agent_relation_score(w, a->id, gm)) < std::abs(before));
    // a different person (a new GM) starts from the ratings, not this grudge
    CHECK(agent_relation_score(w, a->id, "someone-else") > agent_relation_score(w, a->id, gm));
    // the old -2..+2 read follows the word
    CHECK(relation_word(w, -80) == "Hostile");
    CHECK(relation_word(w, 0) == "Neutral");
    CHECK(relation_word(w, 80) == "Close");
}

TEST_CASE("#42 A3 the opening ask reads the relationship: Close lower, Hostile higher")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 30);
    const std::string team = w.L.teams[0].id;
    const Player* p = nullptr;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (player_ask(w, q->id, team).willing && player_ask(w, q->id, team).apy > 2000000) { p = q; break; }
    REQUIRE(p);
    const Agent* a = agent_for(w, p->id);
    const std::string gm = gm_of(w, team);
    AgentRelation& rel = w.ties[a->id + "|" + gm];
    rel.seeded = true;
    rel.score = 90;
    const Money close = opening_ask(w, team, p->id);
    rel.score = -90;
    const Money hostile = opening_ask(w, team, p->id);
    CHECK(static_cast<double>(hostile) / static_cast<double>(close) > 1.08);
}

TEST_CASE("#42 A1 Negotiation prices the client: a weak agent misreads more than a strong one")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    double weak = 0, strong = 0;
    int n = 0;
    for (const auto& p : w.st.players) {
        if (p.status != Status::Roster || n >= 400) continue;
        Agent* a = nullptr;
        for (auto& x : w.agents) if (x.id == w.agentOf.at(p.id)) a = &x;
        const int keepN = a->negotiation, keepC = a->mind["consistency"];
        a->mind["consistency"] = 20;
        a->negotiation = 2;
        weak += std::abs(agent_price_read(w, p.id) - 1.0);
        a->negotiation = 20;
        strong += std::abs(agent_price_read(w, p.id) - 1.0);
        a->negotiation = keepN;
        a->mind["consistency"] = keepC;
        ++n;
    }
    CHECK(strong == doctest::Approx(0.0));
    CHECK(weak / n > 0.03);
}

TEST_CASE("#42 A4 steering and honesty: a Close agent nudges his client, an honest one tells more")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const Player* p = w.on_team(team, Status::Roster).front();
    const Agent* a = agent_for(w, p->id);
    AgentRelation& rel = w.ties[a->id + "|" + gm_of(w, team)];
    rel.seeded = true;
    rel.score = 90;
    CHECK(agent_steer(w, p->id, team) > 0);
    rel.score = -90;
    CHECK(agent_steer(w, p->id, team) < 0);
    rel.score = 0;
    CHECK(agent_steer(w, p->id, team) == doctest::Approx(0.0));
    CHECK(agent_honesty(w, p->id) == doctest::Approx(a->trait(w.pd, "professionalism") / 20.0));
}

TEST_CASE("#42 A7 fog: a team learns an agent through dealings; a franchise season shops clients and logs leaks")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    // a GM with modest relationships doesn't know a new agent
    for (auto& s : w.st.staff)
        if (s.id == gm_of(w, team)) s.ratings[static_cast<std::size_t>(w.sd.rating("relationships"))] = 8;
    const Player* p = w.on_team(team, Status::Roster).front();
    const std::string aid = w.agentOf.at(p->id);
    w.agentDealings.erase(aid + "|" + team);
    CHECK_FALSE(agent_known(w, aid, team));
    for (int i = 0; i < 3; ++i) agent_event(w, p->id, team, "fair_offer");
    CHECK(agent_known(w, aid, team));
    // (a generated league's first year can have nobody unsigned: put two good vested veterans on the market)
    for (int k = 1; k <= 2; ++k) {
        const std::string other = w.L.teams[static_cast<std::size_t>(k)].id;
        const Player* best = nullptr;
        for (const Player* q : w.on_team(other, Status::Roster))
            if (w.files.at(q->id).accrued >= w.rules.roster.vestedVeteranSeasons && (!best || q->overall > best->overall)) best = q;
        if (best) release_player(w, other, best->id, "test");
    }
    f.run_until(w.year.start + 20); // into free agency
    CHECK_FALSE(w.shopping.empty());
    bool anyFlag = false;
    for (const auto& s : w.shopping) anyFlag = anyFlag || s.flagged;
    CHECK(anyFlag);
}
