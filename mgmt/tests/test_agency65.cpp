// #65 agency business: prospects recruited by odds after they declare, switching with a notice period and the
// statement deal, poaching's fallout, agencies folding and handing on clients, packages in talks, and the views.
#include <doctest/doctest.h>

#include <algorithm>
#include <set>

#include "footballmgmt/agency.h"
#include "footballmgmt/agents.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

namespace {

int& trait_of(World& w, Player& p, const char* k) { return p.personality[static_cast<std::size_t>(w.pd.trait(k))]; }

Player* starter_on(World& w, const std::string& team)
{
    Player* best = nullptr;
    for (Player* p : w.on_team(team, Status::Roster))
        if (w.contracts.count(p->id) && (!best || p->overall > best->overall)) best = p;
    return best;
}

} // namespace

TEST_CASE("#65 A4 the agencies are records; ties and track records feed the recruiting score")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    REQUIRE(w.agencies.size() == 5);
    for (const auto& g : w.agencies) {
        CHECK(g.folded == 0);
        CHECK(agency_by_name(w, g.name) == &g);
    }
    // every agent has his ties for recruiting
    for (const auto& a : w.agents) {
        CHECK_FALSE(a.college.empty());
        CHECK_FALSE(a.region.empty());
    }
    // a shared school raises an agent's pitch to a player
    Player* p = starter_on(w, w.L.teams[0].id);
    REQUIRE(p);
    Agent* a = nullptr;
    for (auto& x : w.agents)
        if (!x.retired && x.college != p->college && x.last != p->last) { a = &x; break; }
    REQUIRE(a);
    const double before = agency_pitch_score(w, *a, *p);
    a->college = p->college;
    CHECK(agency_pitch_score(w, *a, *p) > before + 0.5);
    CHECK(agency_track_record(w, *a) >= 0.0);
    CHECK(agency_track_record(w, *a) <= 1.0);
}

TEST_CASE("#65 A1 a prospect has no agent until he declares; undeclared classes wait")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    // at league start the upcoming class has declared; the class after it hasn't
    for (const auto& p : w.st.players) {
        if (p.status != Status::DraftProspect) continue;
        if (p.classYear <= w.year.season) CHECK(prospect_declared(w, p));
        if (p.classYear > w.year.season + 1) CHECK_FALSE(prospect_declared(w, p));
    }
    // an undeclared prospect without an agent is left alone by the daily pass; a declared one is recruited
    Player* later = nullptr;
    Player* now = nullptr;
    for (auto& p : w.st.players) {
        if (p.status != Status::DraftProspect) continue;
        if (!later && !prospect_declared(w, p)) later = &p;
        if (!now && prospect_declared(w, p)) now = &p;
    }
    REQUIRE(now);
    w.agentOf.erase(now->id);
    if (later) w.agentOf.erase(later->id);
    CHECK(agency_recruit(w) == 1);
    CHECK(w.agentOf.count(now->id) == 1);
    if (later) CHECK(w.agentOf.count(later->id) == 0);
    REQUIRE_FALSE(w.clientMoves.empty());
    CHECK(w.clientMoves.back().kind == "recruited");
    CHECK(w.clientMoves.back().playerId == now->id);
    CHECK_FALSE(w.clientMoves.back().reason.empty());
}

TEST_CASE("#65 A2 switch odds: disloyal and money-driven switch more, loyal rarely; most before a big contract")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    Player* p = starter_on(w, w.L.teams[0].id);
    REQUIRE(p);
    trait_of(w, *p, "loyalty") = 3;
    trait_of(w, *p, "financial_ambition") = 18;
    std::string why;
    const double fickle = agent_switch_odds(w, *p, &why);
    CHECK_FALSE(why.empty());
    trait_of(w, *p, "loyalty") = 19;
    trait_of(w, *p, "financial_ambition") = 5;
    const double loyal = agent_switch_odds(w, *p);
    CHECK(fickle > loyal * 3);
    CHECK(loyal >= 0.0);
    // the timing: the same player with his deal ending soon (a starter) against far off
    trait_of(w, *p, "loyalty") = 10;
    trait_of(w, *p, "financial_ambition") = 10;
    Contract& c = w.contracts.at(p->id);
    const bool big = before_big_contract(w, *p);
    const double now = agent_switch_odds(w, *p);
    const auto keep = c.years;
    while (static_cast<int>(c.years.size()) < 6) { c.years.push_back(c.years.back()); c.years.back().season += 1; }
    const bool bigLater = before_big_contract(w, *p);
    const double later = agent_switch_odds(w, *p);
    c.years = keep;
    if (big && !bigLater) CHECK(now > later);
}

TEST_CASE("#65 A2 a switch waits out its notice (no signing), then the new agent asks for a statement deal")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 30);
    const std::string team = w.L.teams[0].id;
    Player* p = nullptr;
    for (Player* q : w.on_team(team, Status::Roster))
        if (player_ask(w, q->id, team).willing && player_ask(w, q->id, team).apy > 2000000) { p = q; break; }
    REQUIRE(p);
    const std::string from = w.agentOf.at(p->id);
    std::string to;
    for (auto& a : w.agents)
        if (!a.retired && a.id != from) {
            to = a.id;
            a.personality[static_cast<std::size_t>(w.pd.trait("financial_ambition"))] = 16; // a statement deal worth seeing
            break;
        }
    start_agent_switch(w, p->id, to, "switched", "unhappy with his last deal");
    REQUIRE(agent_notice_until(w, p->id) == w.today + 5);
    CHECK_FALSE(player_ask(w, p->id, team).willing);
    CHECK(w.agentOf.at(p->id) == from); // not yet
    // the notice ends: the new agent, the move logged with its reason, news, and the statement deal
    w.agentNotice.at(p->id).until = w.today;
    const std::size_t logBefore = w.log.size();
    agency_daily(w);
    CHECK(w.agentOf.at(p->id) == to);
    CHECK(agent_notice_until(w, p->id) == -1);
    CHECK(player_ask(w, p->id, team).willing);
    REQUIRE_FALSE(w.clientMoves.empty());
    CHECK(w.clientMoves.back().from == from);
    CHECK(w.clientMoves.back().to == to);
    CHECK(w.clientMoves.back().reason == "unhappy with his last deal");
    bool news = false;
    for (std::size_t i = logBefore; i < w.log.size(); ++i) news = news || (w.log[i].kind == "agent_switch" && w.log[i].playerId == p->id);
    CHECK(news);
    CHECK(agency_statement_bump(w, p->id) > 0.0);
    const Money statement = opening_ask(w, team, p->id);
    w.statementDue.erase(p->id);
    CHECK(agency_statement_bump(w, p->id) == doctest::Approx(0.0));
    CHECK(opening_ask(w, team, p->id) < statement);
    // the views: his contract tab line, and the agent's client history (the reason fogged for a team that doesn't know him)
    const OJson line = player_agent_line(w, p->id, team);
    CHECK(line.at("agent").get<std::string>() == to);
    const OJson hist = agent_client_history(w, to, team);
    REQUIRE_FALSE(hist.empty());
    CHECK(hist.front().at("change").get<std::string>() == "gained");
}

TEST_CASE("#65 A4 a retiring agent's clients are handed on (mostly in house); a thin agency folds")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    // a big-agency agent with clients
    const Agent* big = nullptr;
    int most = 0;
    std::map<std::string, int> n;
    for (const auto& [pid, aid] : w.agentOf) ++n[aid];
    for (const auto& a : w.agents)
        if (!a.agency.empty() && n[a.id] > most) { most = n[a.id]; big = &a; }
    REQUIRE(big);
    const std::string id = big->id, agency = big->agency;
    for (auto& a : w.agents)
        if (a.id == id) a.retired = true;
    agency_hand_on_clients(w, id, "his agent retired");
    int inHouse = 0, moved = 0;
    for (const auto& m : w.clientMoves)
        if (m.from == id) {
            ++moved;
            CHECK(m.to != id);
            if (const Agent* to = agent_by_id(w, m.to); to && to->agency == agency) ++inHouse;
        }
    CHECK(moved > 0);
    CHECK(moved <= most);
    CHECK(inHouse * 2 >= moved);
    for (const auto& [pid, aid] : w.agentOf) CHECK(aid != id);
    // an agency with almost no clients folds at the season end; its agents join another or go alone
    Agency tiny;
    tiny.name = "Tiny Test Agency";
    w.agencies.push_back(tiny);
    std::string lone;
    for (auto& a : w.agents)
        if (!a.retired && a.agency.empty() && n[a.id] == 0) { a.agency = tiny.name; lone = a.id; break; }
    if (lone.empty())
        for (auto& a : w.agents)
            if (!a.retired && a.agency.empty()) { a.agency = tiny.name; lone = a.id; break; }
    REQUIRE_FALSE(lone.empty());
    agency_season_end(w);
    const Agency* g = agency_by_name(w, tiny.name);
    REQUIRE(g);
    CHECK(g->folded == w.year.season);
    CHECK(agent_by_id(w, lone)->agency != tiny.name);
    const OJson view = agencies_view(w);
    for (const auto& row : view.at("agencies")) CHECK(row.at("name").get<std::string>() != tiny.name);
}

TEST_CASE("#65 A5 packages: an accepted discount makes both offers worth more to them; a declined fair one costs nothing")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    const auto roster = w.on_team(team, Status::Roster);
    REQUIRE(roster.size() >= 2);
    const std::string a = roster[0]->id, b = roster[1]->id;
    BundleOffer d;
    d.id = w.nextBundleId++;
    d.day = w.today;
    d.until = w.today + 3;
    d.season = w.year.season;
    d.agentId = w.agentOf.at(a);
    d.team = team;
    d.star = a;
    d.other = b;
    d.kind = "discount";
    d.share = 0.03;
    w.bundles.push_back(d);
    CHECK(bundles_for(w, team, true).size() == 1);
    CHECK(bundles_for(w, w.L.teams[1].id, true).empty());
    CHECK_FALSE(answer_bundle(w, d.id, w.L.teams[1].id, true).empty()); // not theirs
    const Offer o{3, 5000000};
    const double plain = offer_value_factor(w, team, *w.player(a), o);
    CHECK(answer_bundle(w, d.id, team, true).empty());
    CHECK(agency_offer_factor(w, team, a) == doctest::Approx(1.0 / 0.97));
    CHECK(agency_offer_factor(w, team, b) == doctest::Approx(1.0 / 0.97));
    CHECK(agency_offer_factor(w, w.L.teams[1].id, a) == doctest::Approx(1.0));
    CHECK(offer_value_factor(w, team, *w.player(a), o) > plain);
    CHECK_FALSE(answer_bundle(w, d.id, team, true).empty()); // answered already
    // a fair package declined: nothing follows
    BundleOffer e = d;
    e.id = w.nextBundleId++;
    e.status = "open";
    e.star = roster.size() > 2 ? roster[2]->id : a;
    w.bundles.push_back(e);
    CHECK(answer_bundle(w, e.id, team, false).empty());
    CHECK(agency_offer_factor(w, team, e.star) == doctest::Approx(e.star == a ? 1.0 / 0.97 : 1.0));
    const OJson v = bundles_view(w, team);
    CHECK(v.size() == 2);
}

TEST_CASE("#65 a league year: prospects recruited at the declaration deadline, switches and agency news, the soak snapshot [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const int deadline = w.year.day_of("declare_deadline");
    f.run_until(deadline + 1);
    // every declared prospect has an agent; most of them came through recruiting
    int declared = 0, withAgent = 0;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && prospect_declared(w, p)) { ++declared; withAgent += w.agentOf.count(p.id) ? 1 : 0; }
    CHECK(declared > 0);
    CHECK(withAgent == declared);
    int recruited = 0;
    for (const auto& m : w.clientMoves) recruited += m.kind == "recruited";
    CHECK(recruited > 0);
    f.run_league_year(); // runs to the next league year's first day: w.year.season is still the year just played
    // the season's counters and the snapshot block exist
    CHECK(w.agencySoak.count(w.year.season) == 1);
    for (const auto& g : w.agencies)
        if (!g.folded) CHECK(g.clientsBySeason.count(w.year.season) == 1);
    const OJson ex = agency_export(w, w.L.teams[0].id);
    CHECK(ex.contains("clientMoves"));
    CHECK(ex.contains("agencies"));
}
