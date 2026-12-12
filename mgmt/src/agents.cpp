// #42 agents as people (proposals/42-agents-as-people.md). Settings: data/contracts/agents.json. Every number is a
// placeholder to tune.
#include "footballmgmt/agents.h"
#include "footballmgmt/agency.h"
#include "footballmgmt/relations.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/audit.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/news.h"
#include "footballmgmt/depth.h"
#include <utility>

namespace fmgmt {

namespace {

const Json& AG(const World& w) { return w.dir.cached("contracts/agents.json"); }

double unit(const std::string& k) { return static_cast<double>(Rng::hash(k) % 1000003) / 1000003.0; }

int clamp20(double v) { return std::clamp(static_cast<int>(std::lround(v)), 1, 20); }

double normal_cdf(double x) { return 0.5 * std::erfc(-x / std::sqrt(2.0)); }

void set_style(const World& w, Agent& a)
{
    const Json& S = AG(w).at("style");
    double score = 0;
    for (auto it = S.at("weights").begin(); it != S.at("weights").end(); ++it) score += it.value().get<double>() * (a.trait(w.pd, it.key().c_str()) - 10.5) / 4.5;
    const double q = normal_cdf(score / S.value("sd", 0.75)); // his place among agents, 0..1
    const double quick = S.value("quick", 0.25), tough = S.value("tough", 0.25);
    if (q < quick) { a.style = "quick"; a.bandPoint = q / quick; }
    else if (q > 1.0 - tough) { a.style = "tough"; a.bandPoint = (q - (1.0 - tough)) / tough; }
    else { a.style = "fair"; a.bandPoint = (q - quick) / (1.0 - quick - tough); }
    a.bandPoint = std::clamp(a.bandPoint, 0.0, 1.0);
    a.hardliner = true;
    for (auto it = S.at("hardliner").begin(); it != S.at("hardliner").end(); ++it) a.hardliner = a.hardliner && a.trait(w.pd, it.key().c_str()) >= it.value().get<int>();
}

Agent make_agent(World& w, const std::string& agency, Rng& r)
{
    const Json& J = AG(w);
    Agent a;
    a.id = "ag" + std::to_string(w.nextAgentId++);
    a.agency = agency;
    a.first = w.gen.first.empty() ? "Agent" : r.pick(w.gen.first);
    a.last = w.gen.last.empty() ? a.id : r.pick(w.gen.last);
    const Json& A = J.at("age");
    a.age = std::clamp(static_cast<int>(std::lround(r.gauss(A.value("mean", 47.0), A.value("sd", 9.0)))), A.value("min", 28), A.value("max", 72));
    a.career = std::clamp(a.age - 26 - r.below(6), 0, 45);
    a.personality.assign(w.pd.traits.size(), 10);
    for (auto& v : a.personality) v = clamp20(r.gauss(10.5, 4.0));
    for (const char* k : {"consistency", "clutch", "learning"}) a.mind[k] = clamp20(r.gauss(10.5, 4.0));
    const Json& R = J.at("ratings");
    const double mean = agency.empty() ? R.value("otherMean", 10.0) : R.value("bigMean", 13.0);
    a.negotiation = clamp20(r.gauss(mean, R.value("sd", 3.0)));
    a.relationships = clamp20(r.gauss(mean, R.value("sd", 3.0)));
    set_style(w, a);
    // #65 A1: his ties for recruiting, a school and a home region (hashed: the roll above is unchanged)
    {
        std::vector<const College*> all;
        for (const auto& [tier, list] : w.gen.colleges)
            for (const auto& c : list) all.push_back(&c);
        if (!all.empty()) a.college = all[Rng::hash("agent-college/" + a.id) % all.size()]->name;
        double total = 0;
        for (const auto& h : w.gen.usTowns) total += h.weight;
        double u = unit("agent-region/" + a.id) * total;
        for (const auto& h : w.gen.usTowns) {
            u -= h.weight;
            if (u <= 0) { a.region = h.place.rfind(", ") == std::string::npos ? h.place : h.place.substr(h.place.rfind(", ") + 2); break; }
        }
    }
    return a;
}

Agent* agent_mut(World& w, const std::string& id)
{
    for (auto& a : w.agents)
        if (a.id == id) return &a;
    return nullptr;
}

std::string gm_person(const World& w, const std::string& team) { return gm_of(w, team); }

int gm_relationships_rating(const World& w, const std::string& gmId)
{
    for (const auto& s : w.st.staff)
        if (s.id == gmId) return s.ratings[static_cast<std::size_t>(w.sd.rating("relationships"))];
    return 10;
}

double seed_score(const World& w, const Agent& a, const std::string& personId)
{
    const Json& R = AG(w).at("relationship");
    return (gm_relationships_rating(w, personId) - 10) * R.value("gmPer", 3.0) + (a.relationships - 10) * R.value("agentPer", 2.0);
}

int word_step(const World& w, double score)
{
    const std::string word = relation_word(w, score);
    return word == "Hostile" ? -2 : word == "Wary" ? -1 : word == "Good" ? 1 : word == "Close" ? 2 : 0;
}

} // namespace

// ------------------------------------------------------------------ A1 the agents and their clients
void generate_agents(World& w)
{
    const Json& J = AG(w);
    Rng r(w.seed ^ Rng::hash("agents"), 19);
    w.agents.clear();
    w.agentOf.clear();
    int big = 0;
    for (const auto& ag : J.at("agencies"))
        for (int i = 0; i < ag.value("agents", 6); ++i, ++big) w.agents.push_back(make_agent(w, ag.at("name").get<std::string>(), r));
    for (int i = big; i < J.value("count", 120); ++i) w.agents.push_back(make_agent(w, "", r));
    // every player gets an agent, best players first (so stars reach the big agencies before they fill)
    std::vector<const Player*> order;
    for (const auto& p : w.st.players)
        if (p.status != Status::Retired) order.push_back(&p);
    std::stable_sort(order.begin(), order.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
    for (const Player* p : order) assign_agent(w, p->id);
    agency_init(w); // #65: the agencies as their own records (history, size, strength)
}

void assign_agent(World& w, const std::string& playerId)
{
    if (w.agentOf.count(playerId) || w.agents.empty()) return;
    const Player* p = w.player(playerId);
    if (!p) return;
    const Json& J = AG(w);
    Rng r(w.seed ^ Rng::hash("agent-pick/" + playerId), 23);
    const Json& C = J.at("bigAgencyChance");
    const int ovr = p->status == Status::DraftProspect ? p->overallPotential : p->overall;
    const double chance = ovr >= J.value("starFrom", 82) ? C.value("star", 0.8) : ovr >= J.value("starterFrom", 70) ? C.value("starter", 0.5) : C.value("other", 0.3);
    const bool toBig = r.chance(chance);
    std::map<std::string, int> clients;
    for (const auto& [pid, aid] : w.agentOf) ++clients[aid];
    std::vector<double> wts;
    std::vector<const Agent*> pool;
    for (const auto& a : w.agents) {
        if (a.retired || a.agency.empty() == toBig) continue;
        const int n = clients.count(a.id) ? clients.at(a.id) : 0;
        // big agencies: the better agents land more; independents fill toward their cap
        // Rob 2026-11-23: no cap; the chance of taking a new client falls as his list grows (x 1 / (1 + clients / 15));
        // at a big agency the better agents land more
        const double base = toBig ? std::pow((a.negotiation + a.relationships) / 20.0, 2.0) : 1.0;
        const double wt = base / (1.0 + n / J.value("clientsHalf", 15.0));
        pool.push_back(&a);
        wts.push_back(wt);
    }
    if (pool.empty())
        for (const auto& a : w.agents)
            if (!a.retired) { pool.push_back(&a); wts.push_back(1.0); }
    if (pool.empty()) return;
    w.agentOf[playerId] = pool[static_cast<std::size_t>(r.weighted(wts))]->id;
}

const Agent* agent_by_id(const World& w, const std::string& agentId)
{
    for (const auto& a : w.agents)
        if (a.id == agentId) return &a;
    return nullptr;
}

const Agent* agent_for(const World& w, const std::string& playerId)
{
    auto it = w.agentOf.find(playerId);
    return it == w.agentOf.end() ? nullptr : agent_by_id(w, it->second);
}

std::string agent_style_of(const World&, const Agent& a) { return a.style; }

double agent_price_read(const World& w, const std::string& playerId)
{
    const Agent* a = agent_for(w, playerId);
    if (!a) return 1.0;
    const Json& P = AG(w).at("price");
    const std::string k = a->id + "/" + playerId + "/" + std::to_string(w.year.season);
    double f = (unit("agent-read/" + k) * 2.0 - 1.0) * P.value("readNoise", 0.12) * (20 - a->negotiation) / 19.0;
    if (unit("agent-big/" + k) < (20 - a->mind_of("consistency")) * P.value("bigPer", 0.006)) f += (unit("agent-bigsign/" + k) < 0.5 ? -1.0 : 1.0) * P.value("bigMisread", 0.12);
    return 1.0 + f;
}

// ------------------------------------------------------------------ A2 relationships
double agent_relation_score(const World& w, const std::string& agentId, const std::string& personId)
{
    auto it = w.ties.find(agentId + "|" + personId);
    if (it != w.ties.end() && it->second.seeded) return it->second.score;
    const Agent* a = agent_by_id(w, agentId);
    return a ? seed_score(w, *a, personId) : 0.0;
}

std::string relation_word(const World& w, double score)
{
    for (const auto& x : AG(w).at("relationship").at("words"))
        if (score < x.at("to").get<double>()) return x.at("word").get<std::string>();
    return "Close";
}

double agent_team_relation(const World& w, const std::string& playerId, const std::string& team)
{
    return agent_team_relation(w, playerId, team, nullptr);
}

double agent_team_relation(const World& w, const std::string& playerId, const std::string& team, const std::vector<std::string>* clients)
{
    const Agent* a = agent_for(w, playerId);
    if (!a || !w.teams.count(team)) return 0;
    double s = agent_relation_score(w, a->id, gm_person(w, team));
    // his clients on the team: how they feel there (A2: treating his players well matters)
    double mood = 0;
    int n = 0;
    for (const Player* q : w.on_team(team, Status::Roster)) {
        auto it = w.agentOf.find(q->id);
        if (it == w.agentOf.end() || it->second != a->id) continue;
        mood += std::clamp(mood_score(w, q->id) * 5.0, -50.0, 50.0);
        ++n;
    }
    if (n > 0) s += AG(w).at("relationship").value("clientWeight", 0.15) * mood / n;
    // #5 A4: his clients' ties with the team's decision-maker, at a quarter weight (a cut-while-hurt costs you with every
    // client of that agent)
    {
        double ties = 0;
        int m = 0;
        const std::string dm = decision_maker(w, team);
        static thread_local std::string k; // the "player|decision-maker" key, built in place: one lookup, no allocation
        auto tie = [&](const std::string& pid) {
            k.assign(pid);
            k += '|';
            k += dm;
            if (auto it = w.ties.find(k); it != w.ties.end()) { ties += tie_score(w, it->second); ++m; }
        };
        if (clients) for (const auto& pid : *clients) tie(pid); // the same players in the same order
        else for (const auto& [pid, aid] : w.agentOf) if (aid == a->id) tie(pid);
        if (m > 0) s += w.dir.cached("locker/relations.json").value("clientWeight", 0.25) * ties / m;
    }
    return std::clamp(s, -100.0, 100.0);
}

void agent_event(World& w, const std::string& playerId, const std::string& team, const std::string& event)
{
    const Agent* a = agent_for(w, playerId);
    if (!a || !w.teams.count(team)) return;
    const Json& R = AG(w).at("relationship");
    if (!R.at("events").contains(event)) return;
    const std::string gm = gm_person(w, team);
    if (gm.empty()) return;
    double d = R.at("events").at(event).get<double>();
    if (d < 0) d *= 1.0 + (a->trait(w.pd, "ego") - 10) / 20.0;
    else d *= 1.0 + (a->relationships - 10) / 20.0;
    AgentRelation& rel = w.ties[a->id + "|" + gm];
    if (!rel.seeded) { rel.score = seed_score(w, *a, gm); rel.seeded = true; }
    rel.score = std::clamp(rel.score + d, -100.0, 100.0);
    rel.reasons.push_back({w.today, event + (d >= 0 ? " (+" : " (") + std::to_string(static_cast<int>(std::lround(d))) + ")"});
    if (rel.reasons.size() > 12) rel.reasons.erase(rel.reasons.begin());
    ++w.agentDealings[a->id + "|" + team];
}

void agents_season_end(World& w)
{
    const Json& J = AG(w);
    // relationships fade toward neutral (grudges and favours both age)
    const double keep = 1.0 - J.at("relationship").value("fade", 0.33);
    for (auto& [k, rel] : w.ties) rel.score *= keep;
    // careers: a year older; young agents learn; some retire, new ones enter (a few former players)
    const Json& C = J.at("careers");
    Rng r(w.seed ^ Rng::hash("agent-careers/" + std::to_string(w.year.season)), 29);
    std::vector<std::string> gone;
    for (auto& a : w.agents) {
        if (a.retired) continue;
        ++a.age;
        ++a.career;
        if (a.career < 10 && r.chance(a.mind_of("learning") / 40.0)) a.negotiation = std::min(20, a.negotiation + 1);
        const double ret = C.value("baseRetire", 0.02) + (a.age >= C.value("retireFrom", 66) ? C.value("retireChance", 0.3) : 0.0);
        if (r.chance(ret)) { a.retired = true; gone.push_back(a.id); }
    }
    std::vector<const Player*> exPlayers;
    for (const auto& p : w.st.players)
        if (p.status == Status::Retired && p.age <= 40) exPlayers.push_back(&p);
    for (const auto& id : gone) {
        const Agent* old = agent_by_id(w, id);
        const std::string agency = old ? old->agency : "";
        Agent n = make_agent(w, agency, r);
        n.age = std::clamp(28 + r.below(12), 28, 45);
        n.career = 0;
        if (!exPlayers.empty() && r.chance(C.value("formerPlayerShare", 0.15))) {
            const Player* ex = exPlayers[static_cast<std::size_t>(r.below(static_cast<int>(exPlayers.size())))];
            n.first = ex->first;
            n.last = ex->last;
            n.formerPlayer = true;
            n.personality = ex->personality;
            n.exPlayerId = ex->id; // #65: his school and home are his ties
            n.college = ex->college;
            n.region = ex->country.empty() || ex->country == "USA" ? (ex->hometown.rfind(", ") == std::string::npos ? ex->hometown : ex->hometown.substr(ex->hometown.rfind(", ") + 2)) : ex->country;
            set_style(w, n);
        }
        // the newcomer takes the retiring agent's seat at his agency (if it still runs); #65 A4: the clients go to the
        // agency's other agents (some choose again); an independent's clients choose again
        if (!agency.empty() && !agency_by_name(w, agency)) n.agency.clear();
        if (const Agency* g = agency_by_name(w, agency); g && g->folded) n.agency.clear();
        w.agents.push_back(n);
        agency_hand_on_clients(w, id, "his agent retired");
    }
    for (const auto& p : w.st.players)
        if (p.status != Status::Retired && p.status != Status::DraftProspect && !w.agentOf.count(p.id)) assign_agent(w, p.id);
    agency_season_end(w); // #65 A4: agencies grow, shrink, start, fold and merge; grudges fade
}

// ------------------------------------------------------------------ A3 talks
double agent_opening_factor(const World& w, const std::string& playerId, const std::string& team)
{
    const Agent* a = agent_for(w, playerId);
    const Json& O = AG(w).at("opening");
    double f = 0;
    if (a && w.teams.count(team)) f += O.value(relation_word(w, agent_team_relation(w, playerId, team)), 0.0);
    // the player's feeling for his own team: happy and loyal discounts; unhappy adds a premium
    if (const Player* p = w.player(playerId); p && p->teamId == team) {
        const double mood = std::clamp(mood_score(w, playerId) / 10.0, -1.0, 1.0);
        const int loyalty = p->personality[static_cast<std::size_t>(w.pd.trait("loyalty"))];
        f -= O.value("feeling", 0.03) * mood * (mood > 0 ? loyalty / 10.0 : 1.0);
    }
    f += agency_statement_bump(w, playerId); // #65 A2: a new agent's statement deal (his first ask for this client)
    return (1.0 + f) * relation_ask_factor(w, playerId, team); // #5 A6: his ties with the team and with you
}

int agent_patience_rounds(const World& w, const std::string& playerId)
{
    const Agent* a = agent_for(w, playerId);
    if (!a) return 0;
    const Json& P = AG(w).at("patience");
    const int res = a->trait(w.pd, "resilience");
    return res >= P.value("patientFrom", 15) ? 1 : res <= P.value("impatientTo", 5) ? -1 : 0;
}

// ------------------------------------------------------------------ A4 free agency
double agent_honesty(const World& w, const std::string& playerId)
{
    const Agent* a = agent_for(w, playerId);
    return a ? a->trait(w.pd, "professionalism") / 20.0 : 0.5;
}

bool agent_hardliner(const World& w, const std::string& playerId)
{
    const Agent* a = agent_for(w, playerId);
    return a && a->hardliner;
}

double agent_steer(const World& w, const std::string& playerId, const std::string& team)
{
    const Agent* a = agent_for(w, playerId);
    if (!a || !w.teams.count(team)) return 0;
    const Json& S = AG(w).at("steer");
    const int step = word_step(w, agent_team_relation(w, playerId, team));
    const double loyal = a->trait(w.pd, "loyalty") >= S.value("loyaltyFrom", 12) ? 1.0 : 0.5;
    return S.value("perStep", 0.02) * step * loyal;
}

void agents_daily(World& w)
{
    const Json& J = AG(w);
    const int faDay = w.today - w.year.start;
    const bool faOpen = faDay >= 0 && faDay <= w.faData.value("activeDays", 40);
    // new prospects pick agents before the draft (big agencies take most top prospects); anyone new to the league
    // (a generated free agent) picks one the day he appears
    // #65 A1: a declared prospect is recruited (agencies pitch, he picks by the odds); an undeclared one has no agent yet
    bool recruit = false;
    for (const auto& p : w.st.players) {
        if (p.status == Status::Retired || w.agentOf.count(p.id)) continue;
        if (p.status != Status::DraftProspect) assign_agent(w, p.id);
        else recruit = recruit || prospect_declared(w, p);
    }
    if (recruit) agency_recruit(w);
    agency_daily(w); // #65: notices that end, the monthly switching and poaching, packages in talks
    // keep 30 days of shopping rows
    w.shopping.erase(std::remove_if(w.shopping.begin(), w.shopping.end(), [&](const ShoppingRow& s) { return s.day < w.today - 30; }), w.shopping.end());
    if (!faOpen && w.offseason_roster()) return;
    const Json& SH = J.at("shopping");
    const int s = cap_season(w);
    std::map<std::string, int> rowsToday;
    // #46: the loop below changes nothing these read (it only adds shopping rows and rumours), so each answer is
    // worked out once a day: a team's need at a group, its cap room, and an agent's standing with a team
    std::map<std::string, double> needMemo, relationMemo;
    std::map<std::string, Money> roomMemo;
    std::map<std::string, std::vector<std::string>> clientsOf; // each agent's clients, in agentOf's order (nothing below changes it)
    for (const auto& [pid, aid] : w.agentOf) clientsOf[aid].push_back(pid);
    // #65 A3 fallout: an agent with a grudge bids harder against his rival's clients (the groups the rival has free agents at)
    std::map<std::string, std::set<std::string>> faGroups; // agent -> groups of his free-agent clients
    if (!w.agentGrudges.empty())
        for (const auto& p : w.st.players)
            if (p.status == Status::FreeAgent)
                if (auto it = w.agentOf.find(p.id); it != w.agentOf.end()) faGroups[it->second].insert(p.group);
    const Json& PO = w.dir.cached("contracts/agency.json").at("poaching");
    auto grudge_extra = [&](const std::string& aid, const std::string& group) {
        const std::string pre = aid + "|";
        for (auto it = w.agentGrudges.lower_bound(pre); it != w.agentGrudges.end() && it->first.compare(0, pre.size(), pre) == 0; ++it)
            if (it->second >= PO.value("grudgeFrom", 15.0))
                if (auto g = faGroups.find(it->first.substr(pre.size())); g != faGroups.end() && g->second.count(group)) return PO.value("grudgeTeams", 2);
        return 0;
    };
    // A4 shopping: each free-agent client is offered to teams with a need and room, every few days (work ethic)
    const SnapSharesHold hold(w); // nothing below moves a player: rosters and snap shares once a day
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent) continue;
        const Agent* a = agent_for(w, p.id);
        if (!a) continue;
        const int every = std::max(1, 6 - a->trait(w.pd, "work_ethic") / 4);
        if ((w.today + static_cast<int>(Rng::hash(p.id) % 7)) % every != 0) continue;
        const Money apy = market_apy(w, p, s);
        std::vector<std::pair<double, std::string>> teams;
        for (const auto& t : w.L.teams) {
            const auto nm = needMemo.try_emplace(t.id + "|" + p.group, 0.0);
            if (nm.second) nm.first->second = need_level(w, t.id, p.group);
            const double need = nm.first->second;
            if (need <= 0) continue;
            const auto rm = roomMemo.try_emplace(t.id, 0);
            if (rm.second) rm.first->second = cap_room(w, t.id, s);
            if (rm.first->second < apy) continue;
            const auto am = relationMemo.try_emplace(a->id + "|" + t.id, 0.0);
            if (am.second) am.first->second = agent_team_relation(w, p.id, t.id, &clientsOf[a->id]);
            teams.push_back({need + am.first->second / 200.0, t.id});
        }
        std::stable_sort(teams.begin(), teams.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
        const int n = static_cast<int>(SH.value("baseTeams", 2) + SH.value("perWorkEthic", 0.25) * a->trait(w.pd, "work_ethic") / 4.0) + (a->agency.empty() ? 0 : SH.value("bigAgencyTeams", 2)) + grudge_extra(a->id, p.group);
        for (int i = 0; i < n && i < static_cast<int>(teams.size()); ++i) {
            const std::string& team = teams[static_cast<std::size_t>(i)].second;
            if (rowsToday[team] >= SH.value("maxRows", 12)) continue;
            ++rowsToday[team];
            ShoppingRow row{w.today, team, p.id, a->id, "free_agent", false, ""};
            // flagged when the team's scouts like him: their read is at least its weakest starter's level there
            const Belief b = believed(w, team, p);
            double weakest = 1e9;
            for (const Player* q : std::as_const(w).on_team(team, Status::Roster))
                if (q->group == p.group) weakest = std::min(weakest, static_cast<double>(q->overall));
            if (weakest < 1e9 && b.overall >= weakest) { row.flagged = true; row.scoutLine = "Our scouts have him at about " + std::to_string(static_cast<int>(std::lround(b.overall))) + ", better than our weakest " + p.group; }
            w.shopping.push_back(row);
        }
        // A4 leaks: an agent with offers on the table goes to the press (media), accurate when he's honest
        if (!faOpen) continue;
        Money best = 0;
        std::string bestTeam;
        for (const auto& o : w.faOffers)
            if (o.playerId == p.id && o.apy > best) { best = o.apy; bestTeam = o.team; }
        if (best <= 0) continue;
        const double leak = a->trait(w.pd, "media") * J.at("leaks").value("leakPer", 0.004);
        if (unit("agent-leak/" + p.id + "/" + std::to_string(w.today)) >= leak) continue;
        const bool accurate = unit("agent-leak-true/" + p.id + "/" + std::to_string(w.today)) < agent_honesty(w, p.id);
        const Money said = accurate ? best : static_cast<Money>(static_cast<double>(best) * (1.0 + J.at("leaks").value("inflate", 0.2)));
        const std::string text = p.name() + "'s agent: offers around $" + std::to_string(said / 100000 / 10.0).substr(0, 4) + "M a year on the table";
        add_rumour(w, bestTeam, p.id, "agent_leak", accurate ? 0.8 : 0.5, text);
        if (!w.rumours.empty() && w.rumours.back().day == w.today && w.rumours.back().playerId == p.id && w.rumours.back().kind == "agent_leak" && w.rumours.back().source.empty()) {
            w.rumours.back().source = "agent";
            w.rumours.back().accurate = accurate;
            ++w.agentLeaks;
            w.agentLeaksAccurate += accurate;
            if (a->trait(w.pd, "professionalism") >= J.at("considering").value("honestFrom", 14)) { ++w.agentLeaksHonest; w.agentLeaksHonestAccurate += accurate; }
        }
    }
}

// ------------------------------------------------------------------ A5 holdouts, trade requests
double agent_holdout_push(const World& w, const std::string& playerId)
{
    const Agent* a = agent_for(w, playerId);
    if (!a) return 0;
    const Json& H = AG(w).at("holdout");
    return (a->style == "tough" ? H.value("tough", 0.05) : 0.0) + (a->hardliner ? H.value("hardliner", 0.12) : 0.0);
}

bool agent_goes_public(const World& w, const std::string& playerId, const std::string& salt)
{
    const Agent* a = agent_for(w, playerId);
    if (!a) return false;
    const Json& G = AG(w).at("goPublic");
    const double c = G.value("base", 0.1) + G.value("perMedia", 0.03) * (a->trait(w.pd, "media") - 10) + (a->hardliner ? G.value("hardliner", 0.3) : 0.0);
    return unit("agent-public/" + playerId + "/" + salt) < c;
}

// ------------------------------------------------------------------ A6 rookies
int rookie_signing_delay(const World& w, const std::string& playerId, int overallPick)
{
    const Agent* a = agent_for(w, playerId);
    const Json& R = AG(w).at("rookies");
    if (!a || a->style != "tough" || overallPick > R.value("topPick", 10) || overallPick <= 0) return 0;
    if (unit("rookie-delay/" + playerId) >= R.value("delayChance", 0.15)) return 0;
    const int lo = R.at("delayDays")[0].get<int>(), hi = R.at("delayDays")[1].get<int>();
    return lo + static_cast<int>(unit("rookie-days/" + playerId) * (hi - lo + 1));
}

// ------------------------------------------------------------------ A7 fog
bool agent_known(const World& w, const std::string& agentId, const std::string& team)
{
    const Json& J = AG(w);
    auto it = w.agentDealings.find(agentId + "|" + team);
    if (it != w.agentDealings.end() && it->second >= J.value("knownDeals", 3)) return true;
    return gm_relationships_rating(w, gm_person(w, team)) >= J.value("knownRating", 15);
}

// ------------------------------------------------------------------ the old interface, now read from the person
std::string agent_of(const World& w, const std::string& playerId)
{
    auto it = w.agentOf.find(playerId);
    if (it != w.agentOf.end()) return it->second;
    return "agent" + std::to_string(Rng::hash("agent/" + playerId) % 40); // a player not yet given one (tests on bare worlds)
}

std::string agent_style(const World& w, const std::string& playerId)
{
    if (const Agent* a = agent_for(w, playerId)) return a->style;
    const double u = unit("style/" + agent_of(w, playerId));
    return u < 0.25 ? "quick" : u < 0.75 ? "fair" : "tough";
}

int agent_relationship(const World& w, const std::string& playerId, const std::string& team)
{
    return word_step(w, agent_team_relation(w, playerId, team));
}

} // namespace fmgmt
