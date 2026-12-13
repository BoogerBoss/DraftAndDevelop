// #65 agency business (proposals/65-agency-business.md, approved 2026-12-01). Settings: data/contracts/agency.json; #42's
// lines (star, starter) from contracts/agents.json. Every number not in the proposal is a placeholder to tune (#65).
#include "footballmgmt/agency.h"

#include <algorithm>
#include <cmath>
#include <utility>

#include "footballmgmt/agents.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/mood.h"

namespace fmgmt {

namespace {

const Json& AJ(const World& w) { return w.dir.cached("contracts/agency.json"); }
const Json& AG(const World& w) { return w.dir.cached("contracts/agents.json"); }

double unit(const std::string& k) { return static_cast<double>(Rng::hash(k) % 1000003) / 1000003.0; }
double z(int trait) { return (trait - 10.5) / 4.5; }

int ptrait(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10;
}

Agent* agent_mut(World& w, const std::string& id)
{
    for (auto& a : w.agents)
        if (a.id == id) return &a;
    return nullptr;
}

Agency* agency_mut(World& w, const std::string& name)
{
    for (auto& g : w.agencies)
        if (g.name == name && g.folded == 0) return &g;
    return nullptr;
}

std::string group_key(const Agent& a) { return a.agency.empty() ? a.id : "@" + a.agency; }

int star_from(const World& w) { return AG(w).value("starFrom", 82); }
int starter_from(const World& w) { return AG(w).value("starterFrom", 70); }

void soak(World& w, const std::string& k, double v = 1.0) { w.agencySoak[w.year.season][k] += v; }

bool active_player(const Player& p)
{
    return p.status == Status::Roster || p.status == Status::Reserve || p.status == Status::PracticeSquad || p.status == Status::FreeAgent ||
           p.status == Status::Waivers;
}

std::string agency_word(const Agent* a) { return !a ? std::string("no agent") : a->name() + (a->agency.empty() ? std::string(" (independent)") : " (" + a->agency + ")"); }

// The league's track records and agency sizes, worked out once a pass.
struct Ctx {
    std::map<std::string, double> track; // group key -> 0..1 against the best
    std::map<std::string, int> agencyAgents;
    std::map<std::string, std::vector<std::string>> clients; // agent -> clients (agentOf's order)
    std::map<std::string, const DealRecord*> lastDeal;       // player -> his latest signing
};

Ctx make_ctx(const World& w)
{
    Ctx c;
    const Json& R = AJ(w).at("recruit");
    const int s = w.year.season;
    for (const auto& [pid, aid] : w.agentOf) c.clients[aid].push_back(pid);
    for (const auto& a : w.agents)
        if (!a.retired && !a.agency.empty()) ++c.agencyAgents[a.agency];
    std::map<std::string, double> raw;
    for (const auto& a : w.agents)
        if (!a.retired) raw[group_key(a)] += 0.0;
    // early picks in the last drafts, by the agent he has now
    const int drafts = R.value("drafts", 3);
    for (const auto& [pid, aid] : w.agentOf) {
        auto f = w.files.find(pid);
        if (f == w.files.end() || f->second.draftYear <= 0 || f->second.draftYear < s - drafts + 1 || f->second.draftYear > s) continue;
        const Agent* a = agent_by_id(w, aid);
        if (!a) continue;
        if (f->second.draftRound == 1) raw[group_key(*a)] += 1.0;
        else if (f->second.draftRound == 2) raw[group_key(*a)] += R.value("secondRound", 0.5);
    }
    // big deals in the last seasons, by the agent who did them
    const int dealSeasons = R.value("dealSeasons", 3), bigRank = R.value("bigDealRank", 10);
    for (const auto& d : w.deals) {
        if (d.kind == "trade" || d.kind == "restructure") continue;
        if (!c.lastDeal.count(d.playerId) || c.lastDeal.at(d.playerId)->id < d.id) c.lastDeal[d.playerId] = &d;
        if (d.season < s - dealSeasons + 1 || d.apyRank <= 0 || d.apyRank > bigRank) continue;
        std::string aid;
        if (auto it = w.dealAgent.find(d.id); it != w.dealAgent.end()) aid = it->second;
        else if (auto jt = w.agentOf.find(d.playerId); jt != w.agentOf.end()) aid = jt->second;
        if (const Agent* a = agent_by_id(w, aid)) raw[group_key(*a)] += R.value("bigDeal", 1.0);
    }
    double best = 0;
    for (const auto& [k, v] : raw) best = std::max(best, v);
    for (const auto& [k, v] : raw) c.track[k] = best > 0 ? v / best : 0.0;
    return c;
}

double tie_score(const World& w, const Agent& a, const Player& p)
{
    const Json& R = AJ(w).at("recruit");
    double t = 0;
    if (!a.college.empty() && a.college == p.college) t += R.value("sameSchool", 1.0);
    if (!a.region.empty()) {
        const std::string pr = p.country.empty() || p.country == "USA" ? (p.hometown.rfind(", ") == std::string::npos ? p.hometown : p.hometown.substr(p.hometown.rfind(", ") + 2)) : p.country;
        if (pr == a.region) t += R.value("sameRegion", 0.6);
    }
    if (a.formerPlayer && !a.college.empty() && a.college == p.college) t += R.value("formerTeammate", 0.5);
    if (!a.last.empty() && a.last == p.last) t += R.value("family", 1.5);
    return t;
}

double score_with(const World& w, const Ctx& c, const Agent& a, const Player& p)
{
    const Json& R = AJ(w).at("recruit");
    const auto it = c.track.find(group_key(a));
    const double track = it == c.track.end() ? 0.0 : it->second;
    double s = R.value("trackRecord", 1.6) * track;
    s += R.value("relationships", 0.6) * (a.relationships - 10) / 10.0;
    s += R.value("reputation", 0.4) * (std::min(a.career, 20) / 20.0 + (a.formerPlayer ? 0.25 : 0.0));
    const double tie = tie_score(w, a, p);
    s += tie;
    // his personality: ego and money to the biggest deals; loyalty to the tie; professionalism to the honest name
    s += R.value("egoAmbition", 0.6) * (z(ptrait(w, p, "ego")) + z(ptrait(w, p, "financial_ambition"))) / 2.0 * track;
    if (tie > 0) s += R.value("loyaltyTies", 0.5) * z(ptrait(w, p, "loyalty"));
    s += R.value("professionalismHonesty", 0.4) * z(ptrait(w, p, "professionalism")) * z(a.trait(w.pd, "professionalism"));
    return s;
}

// One pick among candidates by exp(score / temperature).
const Agent* pick_agent(const World& w, const Ctx& c, const Player& p, const std::vector<const Agent*>& cand, Rng& r, double extraBig = 0.0)
{
    if (cand.empty()) return nullptr;
    const double temp = std::max(0.05, AJ(w).at("recruit").value("temperature", 0.6));
    std::vector<double> sc;
    double mx = -1e18;
    for (const Agent* a : cand) {
        sc.push_back(score_with(w, c, *a, p) + (a->agency.empty() ? 0.0 : extraBig));
        mx = std::max(mx, sc.back());
    }
    std::vector<double> wts;
    for (double v : sc) wts.push_back(std::exp((v - mx) / temp));
    return cand[static_cast<std::size_t>(r.weighted(wts))];
}

std::vector<const Agent*> active_agents(const World& w, const std::string& except = "")
{
    std::vector<const Agent*> v;
    for (const auto& a : w.agents)
        if (!a.retired && a.id != except) v.push_back(&a);
    return v;
}

void set_agent(World& w, const std::string& pid, const std::string& from, const std::string& to, const std::string& kind, const std::string& reason, bool beforeBig = false)
{
    w.agentOf[pid] = to;
    w.agentSince[pid] = w.today;
    w.clientMoves.push_back({w.today, w.year.season, pid, from, to, kind, reason, beforeBig});
}

// A2's read of one player: the season's odds, the reasons' sum, the main reason.
struct SwitchRead { double odds = 0, reasons = 0; std::string why; bool beforeBig = false; };

SwitchRead switch_read(const World& w, const Ctx& c, const Player& p)
{
    SwitchRead out;
    const Json& S = AJ(w).at("switching");
    const Agent* a = agent_for(w, p.id);
    if (!a) return out;
    const int s = cap_season(w);
    std::vector<std::pair<double, std::string>> why;
    // a poor deal: his latest signing graded well under his value (the media's grade, #72)
    if (auto it = c.lastDeal.find(p.id); it != c.lastDeal.end()) {
        const DealRecord& d = *it->second;
        if (d.season >= s - S.value("poorDealSeasons", 2) + 1 && d.atSigning.size() >= 2 && d.atSigning[1].score >= S.value("poorDealScore", 0.25))
            why.push_back({S.value("poorDeal", 0.05), "unhappy with his last deal"});
    }
    // left unsigned: a starter still on the market well into it
    const int faDay = w.today - w.year.start;
    if (p.status == Status::FreeAgent && p.overall >= starter_from(w) && faDay >= S.value("unsignedDays", 30))
        why.push_back({S.value("leftUnsigned", 0.08), "left unsigned"});
    // his agent is Hostile with the team he wants to stay with (his deal ending)
    if (p.status == Status::Roster && !p.teamId.empty()) {
        auto ck = w.contracts.find(p.id);
        if (ck != w.contracts.end() && ck->second.last_real_season() - s <= 1 && mood_score(w, p.id) >= 0 &&
            relation_word(w, agent_team_relation(w, p.id, p.teamId, c.clients.count(a->id) ? &c.clients.at(a->id) : nullptr)) == "Hostile")
            why.push_back({S.value("hostile", 0.06), "his agent is at odds with his team"});
    }
    double sum = 0;
    for (const auto& [v, k] : why) sum += v;
    out.reasons = sum;
    double f = 1.0 + S.value("lowLoyalty", 0.35) * (10.5 - ptrait(w, p, "loyalty")) / 4.5 + S.value("ambition", 0.3) * z(ptrait(w, p, "financial_ambition"));
    f = std::max(S.value("minFactor", 0.2), f);
    if (ptrait(w, p, "loyalty") >= S.value("loyalFrom", 16)) f *= S.value("loyalMult", 0.3);
    out.beforeBig = before_big_contract(w, p);
    const double timing = out.beforeBig ? S.value("beforeBigMult", 2.5) : S.value("otherMult", 0.6);
    out.odds = std::clamp((S.value("base", 0.01) + sum) * f * timing, 0.0, 0.95);
    if (!why.empty()) out.why = std::max_element(why.begin(), why.end())->second;
    else if (a->agency.empty() && (z(ptrait(w, p, "ego")) + z(ptrait(w, p, "financial_ambition"))) > 0.5) out.why = "wants a bigger agency";
    else out.why = "wants a change";
    return out;
}

void start_switch(World& w, const Ctx& c, const Player& p, const std::string& to, const std::string& kind, const std::string& reason, bool beforeBig, Rng& r)
{
    const Agent* cur = agent_for(w, p.id);
    std::string dest = to;
    if (dest.empty()) {
        const Json& S = AJ(w).at("switching");
        const double lean = std::max(0.0, (z(ptrait(w, p, "ego")) + z(ptrait(w, p, "financial_ambition"))) / 2.0);
        if (const Agent* a = pick_agent(w, c, p, active_agents(w, cur ? cur->id : ""), r, S.value("biggerAgency", 0.6) * lean)) dest = a->id;
    }
    if (dest.empty() || (cur && dest == cur->id)) return;
    AgentNotice n;
    n.from = cur ? cur->id : "";
    n.to = dest;
    n.kind = kind;
    n.reason = reason;
    n.day = w.today;
    n.until = w.today + AJ(w).at("switching").value("noticeDays", 5);
    n.beforeBig = beforeBig;
    w.agentNotice[p.id] = n;
}

void finish_notices(World& w)
{
    std::vector<std::string> done;
    for (const auto& [pid, n] : w.agentNotice)
        if (n.until <= w.today) done.push_back(pid);
    if (done.empty()) return;
    Ctx c;
    bool ctx = false;
    for (const auto& pid : done) {
        const AgentNotice n = w.agentNotice.at(pid);
        w.agentNotice.erase(pid);
        const Player* p = w.player(pid);
        if (!p || p->status == Status::Retired || p->status == Status::DraftProspect) continue;
        std::string to = n.to;
        const Agent* dest = agent_by_id(w, to);
        if (!dest || dest->retired) { // his new agent left the business meanwhile: he picks again
            if (!ctx) { c = make_ctx(w); ctx = true; }
            Rng r(w.seed ^ Rng::hash("agency-repick/" + pid + "/" + std::to_string(w.today)), 37);
            const Agent* a = pick_agent(w, c, *p, active_agents(w, n.from), r);
            if (!a) continue;
            to = a->id;
            dest = a;
        }
        set_agent(w, pid, n.from, to, n.kind, n.reason, n.beforeBig);
        w.statementDue[pid] = to;
        soak(w, "switches");
        soak(w, "switchesBeforeBig", n.beforeBig ? 1.0 : 0.0);
        if (n.kind == "poached") soak(w, "poached");
        // public: the switch (news); the reason only through a team's business side (the views)
        const Agent* old = agent_by_id(w, n.from);
        std::string when = n.beforeBig ? (p->status == Status::FreeAgent ? " as a free agent" : " before a big contract") : "";
        w.log_tx(p->teamId, "agent_switch", pid, "switches agents" + when + ": " + agency_word(old) + " to " + agency_word(dest));
    }
}

void note_deals(World& w)
{
    // deals since the last look (ids rise; old ones may be pruned): who did them, and statement deals done
    std::size_t top = w.agencyDealCursor;
    for (auto it = w.deals.rbegin(); it != w.deals.rend() && static_cast<std::size_t>(it->id) > w.agencyDealCursor; ++it) {
        top = std::max(top, static_cast<std::size_t>(it->id));
        if (auto a = w.agentOf.find(it->playerId); a != w.agentOf.end()) w.dealAgent[it->id] = a->second;
        if (it->kind == "trade" || it->kind == "restructure") continue;
        if (auto sd = w.statementDue.find(it->playerId); sd != w.statementDue.end()) {
            w.statementDue.erase(sd);
            soak(w, "statementDeals");
        }
    }
    w.agencyDealCursor = top;
}

// ---- A2 and A3: the monthly rolls
void monthly_rolls(World& w)
{
    const Ctx c = make_ctx(w);
    Rng r(w.seed ^ Rng::hash("agency-month/" + std::to_string(w.today)), 41);
    // A2 switching
    for (const auto& p : w.st.players) {
        if (!active_player(p) || w.agentNotice.count(p.id) || !w.agentOf.count(p.id)) continue;
        const SwitchRead sr = switch_read(w, c, p);
        const double month = 1.0 - std::pow(1.0 - sr.odds, 1.0 / 12.0);
        if (unit("agency-switch/" + p.id + "/" + std::to_string(w.today)) >= month) continue;
        start_switch(w, c, p, "", "switched", sr.why, sr.beforeBig, r);
    }
    // A3 poaching: targets are other agents' rising clients and clients heading into a big contract
    const Json& P = AJ(w).at("poaching");
    std::vector<const Player*> targets;
    for (const auto& p : w.st.players) {
        if (!active_player(p) || w.agentNotice.count(p.id) || !w.agentOf.count(p.id)) continue;
        const bool rising = p.age <= P.value("risingAge", 25) && p.overall >= P.value("risingFrom", 65) && p.overallPotential - p.overall >= P.value("risingGap", 5);
        if (rising || before_big_contract(w, p)) targets.push_back(&p);
    }
    if (targets.empty()) return;
    for (const auto& a : w.agents) {
        if (a.retired) continue;
        double attempts = P.value("base", 1.5) * std::max(0.0, 1.0 + (a.trait(w.pd, "competitiveness") - 10.5) / 9.0 + (a.trait(w.pd, "financial_ambition") - 10.5) / 9.0 -
                                                                  (a.trait(w.pd, "professionalism") - 10.5) / 9.0);
        if (!a.agency.empty()) attempts *= P.value("bigAgencyMult", 1.4);
        if (unit("agency-poach/" + a.id + "/" + std::to_string(w.today)) >= std::min(1.0, attempts / 12.0)) continue;
        std::vector<const Player*> pool;
        std::vector<double> wts;
        for (const Player* t : targets) {
            if (w.agentNotice.count(t->id) || w.agentOf.at(t->id) == a.id) continue;
            pool.push_back(t);
            wts.push_back(std::pow(std::max(1.0, t->overall - 50.0), 2.0));
        }
        if (pool.empty()) continue;
        const Player& t = *pool[static_cast<std::size_t>(r.weighted(wts))];
        const Agent* cur = agent_for(w, t.id);
        if (!cur) continue;
        const SwitchRead sr = switch_read(w, c, t);
        double held = score_with(w, c, *cur, t) + P.value("loyaltyHold", 0.5) * z(ptrait(w, t, "loyalty")) + (cur->agency.empty() ? 0.0 : P.value("bigHold", 0.5)) -
                      P.value("unhappyPer", 10.0) * sr.reasons;
        const double x = score_with(w, c, a, t) - held - P.value("hurdle", 1.5);
        const bool took = r.chance(1.0 / (1.0 + std::exp(-x)));
        soak(w, "poachAttempts");
        // A6: the player's team may hear of the pitch (through its business side)
        if (!t.teamId.empty() && w.teams.count(t.teamId)) {
            const double heard = P.value("pitchHeard", 0.25) * (agent_known(w, a.id, t.teamId) ? P.value("knownMult", 2.0) : 1.0);
            if (unit("agency-heard/" + t.id + "/" + std::to_string(w.today)) < heard) w.poachPitches.push_back({w.today, t.teamId, t.id, a.id, took});
        }
        if (!took) continue;
        const std::string loser = cur->id;
        start_switch(w, c, t, a.id, "poached", "a rival's pitch", sr.beforeBig, r);
        // fallout: the losing agent's grudge against the poacher (resilience and ego make it bigger)
        const double g = P.value("grudge", 30.0) * (1.0 + ((cur->trait(w.pd, "resilience") + cur->trait(w.pd, "ego")) / 2.0 - 10.5) / 9.0);
        w.agentGrudges[loser + "|" + a.id] += std::max(0.0, g);
    }
}

// ---- A5 packages
bool bundle_window(const World& w)
{
    const int faDay = w.today - w.year.start;
    return (faDay >= 0 && faDay <= w.faData.value("activeDays", 40)) || (w.today >= w.year.day_of("negotiating_window") && w.today < w.year.nextStart);
}

void close_bundle(World& w, BundleOffer& b, const std::string& status)
{
    b.status = status;
    w.bundleFactor.erase(b.team + "|" + b.star);
    if (b.kind == "discount") w.bundleFactor.erase(b.team + "|" + b.other);
}

void decline_bundle(World& w, BundleOffer& b)
{
    b.status = "declined";
    soak(w, "bundlesDeclined");
    if (b.kind != "leverage") return; // declining a fair package costs nothing
    const Json& B = AJ(w).at("bundles");
    const Agent* a = agent_by_id(w, b.agentId);
    const double follow = B.value("followBase", 0.6) * (a ? (a->trait(w.pd, "resilience") + a->trait(w.pd, "ego")) / 20.0 : 1.0);
    if (unit("agency-follow/" + std::to_string(b.id)) >= follow) return;
    b.followedThrough = true;
    w.bundleFactor[b.team + "|" + b.star] = 1.0 - b.share;
    soak(w, "bundlesFollowedThrough");
}

void accept_bundle(World& w, BundleOffer& b)
{
    b.status = "accepted";
    soak(w, "bundlesAccepted");
    if (b.kind == "discount") {
        w.bundleFactor[b.team + "|" + b.star] = 1.0 / (1.0 - b.share);
        w.bundleFactor[b.team + "|" + b.other] = 1.0 / (1.0 - b.share);
    } else if (const Player* o = w.player(b.other); o && o->status == Status::FreeAgent) {
        // "take him too": the team puts in an offer at his ask
        make_fa_offer(w, b.team, b.other, 1, market_apy(w, *o, cap_season(w)));
        b.status = "done";
    }
}

bool signed_with(const World& w, const std::string& pid, const std::string& team, int since)
{
    auto c = w.contracts.find(pid);
    const Player* p = w.player(pid);
    return p && p->status != Status::FreeAgent && c != w.contracts.end() && c->second.teamId == team && c->second.signedDay >= since;
}

bool signed_elsewhere(const World& w, const std::string& pid, const std::string& team, int since)
{
    auto c = w.contracts.find(pid);
    const Player* p = w.player(pid);
    return p && p->status != Status::FreeAgent && c != w.contracts.end() && c->second.teamId != team && c->second.signedDay >= since;
}

// AI teams (and your staff's one-time fix): take a fair discount; take a lesser client when there's a need and the room
bool takes_bundle(const World& w, const BundleOffer& b)
{
    if (b.kind == "discount") return true;
    const Player* o = w.player(b.other);
    return o && need_level(w, b.team, o->group) > 0 && cap_room(w, b.team, cap_season(w)) >= b.combined;
}

void bundles_daily(World& w)
{
    // packages standing: done when both signed with the team, broken when one went elsewhere; open ones past their day
    for (auto& b : w.bundles) {
        if (b.status == "open" && w.today > b.until) decline_bundle(w, b);
        if (b.status == "accepted" && b.kind == "discount") {
            if (signed_with(w, b.star, b.team, b.day) && signed_with(w, b.other, b.team, b.day)) { close_bundle(w, b, "done"); soak(w, "bundlesDone"); }
            else if (signed_elsewhere(w, b.star, b.team, b.day) || signed_elsewhere(w, b.other, b.team, b.day)) close_bundle(w, b, "broken");
        }
        if (b.followedThrough && w.bundleFactor.count(b.team + "|" + b.star) && (signed_with(w, b.star, b.team, b.day) || signed_elsewhere(w, b.star, b.team, b.day)))
            w.bundleFactor.erase(b.team + "|" + b.star);
    }
    if (!bundle_window(w)) {
        for (auto& b : w.bundles)
            if (b.status == "open" || b.status == "accepted") close_bundle(w, b, "expired");
        w.bundleFactor.clear();
        w.bundleTried.clear();
        w.bundles.erase(std::remove_if(w.bundles.begin(), w.bundles.end(), [&](const BundleOffer& b) { return b.season < w.year.season - 1; }), w.bundles.end());
        return;
    }
    // who each team is talking to, by agent: its free-agency offers, and its own players' talks this league year
    std::map<std::string, std::map<std::string, std::set<std::string>>> talking; // team -> agent -> players
    for (const auto& o : w.faOffers) {
        const Player* p = w.player(o.playerId);
        auto a = w.agentOf.find(o.playerId);
        if (p && p->status == Status::FreeAgent && a != w.agentOf.end()) talking[o.team][a->second].insert(o.playerId);
    }
    for (const auto& [key, st] : w.talks) {
        if (st.season != w.year.season || st.walked) continue;
        const auto bar = key.find('|');
        if (bar == std::string::npos) continue;
        const std::string team = key.substr(0, bar), pid = key.substr(bar + 1);
        const Player* p = w.player(pid);
        auto a = w.agentOf.find(pid);
        if (p && p->teamId == team && p->status != Status::FreeAgent && a != w.agentOf.end()) talking[team][a->second].insert(pid);
    }
    if (talking.empty()) return;
    const Json& B = AJ(w).at("bundles");
    const int s = cap_season(w);
    std::map<std::string, std::vector<std::string>> clientsOf;
    for (const auto& [pid, aid] : w.agentOf) clientsOf[aid].push_back(pid);
    auto byOverall = [&](const std::string& x, const std::string& y) {
        const Player* a = w.player(x);
        const Player* b = w.player(y);
        return (a ? a->overall : 0) != (b ? b->overall : 0) ? (a ? a->overall : 0) > (b ? b->overall : 0) : x < y;
    };
    for (const auto& [team, agents] : talking) {
        for (const auto& [aid, set] : agents) {
            const Agent* a = agent_by_id(w, aid);
            if (!a) continue;
            std::vector<std::string> ids(set.begin(), set.end());
            std::stable_sort(ids.begin(), ids.end(), byOverall);
            const Player* star = w.player(ids.front());
            if (!star) continue;
            auto make = [&](const std::string& kind, const std::string& other, double share) {
                BundleOffer b;
                b.id = w.nextBundleId++;
                b.day = w.today;
                b.until = w.today + B.value("answerDays", 3);
                b.season = w.year.season;
                b.agentId = aid;
                b.team = team;
                b.star = ids.front();
                b.other = other;
                b.kind = kind;
                b.share = share;
                const Player* o = w.player(other);
                b.combined = market_apy(w, *star, s) + (o ? market_apy(w, *o, s) : 0);
                w.bundles.push_back(b);
                soak(w, "bundles");
                soak(w, kind == "discount" ? "bundlesDiscount" : "bundlesLeverage");
                BundleOffer& nb = w.bundles.back();
                if (team == w.userTeam) return; // yours: answered in talks (or declined when its day passes)
                if (takes_bundle(w, nb)) accept_bundle(w, nb);
                else decline_bundle(w, nb);
            };
            // a discount for doing both: two clients in this team's talks
            if (ids.size() >= 2) {
                const std::string key = aid + "|" + team + "|" + ids[0] + "|" + ids[1] + "|" + std::to_string(w.year.season);
                if (w.bundleTried.insert(key).second) {
                    const std::string word = relation_word(w, agent_team_relation(w, ids[0], team));
                    double chance = B.value("discountChance", 0.08);
                    if ((word == "Good" || word == "Close") && a->trait(w.pd, "loyalty") >= B.value("loyaltyFrom", 12)) chance *= B.value("closeMult", 2.5);
                    if (unit("agency-bundle/" + key) < chance) {
                        const double lo = B.at("discount")[0].get<double>(), hi = B.at("discount")[1].get<double>();
                        make("discount", ids[1], lo + unit("agency-bundle-size/" + key) * (hi - lo));
                    }
                }
            }
            // leverage: a tough or hardline agent ties a lesser free-agent client to his star
            if (star && star->overall >= star_from(w) && (a->style == "tough" || a->hardliner)) {
                std::string lesser;
                for (const auto& pid : clientsOf[aid]) {
                    const Player* q = w.player(pid);
                    if (!q || q->status != Status::FreeAgent || set.count(pid) || q->overall >= starter_from(w)) continue;
                    if (lesser.empty() || byOverall(pid, lesser)) lesser = pid;
                }
                if (!lesser.empty()) {
                    const std::string key = aid + "|" + team + "|" + ids[0] + "|" + lesser + "|" + std::to_string(w.year.season);
                    if (w.bundleTried.insert(key).second && unit("agency-bundle/" + key) < B.value("leverageChance", 0.12)) make("leverage", lesser, B.value("push", 0.05));
                }
            }
        }
    }
}

// ---- A4 helpers
double agency_track(const Ctx& c, const std::string& name)
{
    auto it = c.track.find("@" + name);
    return it == c.track.end() ? 0.0 : it->second;
}

void agency_note(World& w, Agency& g, const std::string& kind, const std::string& agentId, const std::string& text)
{
    g.history.push_back({w.today, w.year.season, kind, agentId, text});
}

void agent_move(World& w, Agent& a, const std::string& kind, const std::string& to)
{
    a.moves.push_back({w.today, w.year.season, kind, a.agency, to});
    a.agency = to;
}

std::string new_agency_name(const World& w, const Agent& a)
{
    const Json& names = AJ(w).at("agencies").at("names");
    const std::size_t n = std::max<std::size_t>(1, names.size());
    for (std::size_t k = 0; k < n * 2; ++k) {
        std::string t = names.empty() ? std::string("{last} Sports") : names[(Rng::hash(a.id) + k) % n].get<std::string>();
        if (const auto at = t.find("{last}"); at != std::string::npos) t.replace(at, 6, a.last);
        if (k >= n) t += " Group";
        bool used = false;
        for (const auto& g : w.agencies) used = used || g.name == t;
        if (!used) return t;
    }
    return a.last + " Agency " + a.id;
}

int clients_of(const Ctx& c, const std::string& aid) { auto it = c.clients.find(aid); return it == c.clients.end() ? 0 : static_cast<int>(it->second.size()); }

// A departing agent's clients: each follows him by his loyalty against the agency's track record; the rest stay with
// the agency (another of its agents, by the odds).
void departing_clients(World& w, const Ctx& c, Agent& a, const std::string& oldAgency, Rng& r)
{
    const Json& A = AJ(w).at("agencies");
    const double track = agency_track(c, oldAgency);
    std::vector<const Agent*> stay;
    for (const auto& x : w.agents)
        if (!x.retired && x.agency == oldAgency && x.id != a.id) stay.push_back(&x);
    auto it = c.clients.find(a.id);
    if (it == c.clients.end()) return;
    for (const auto& pid : it->second) {
        const Player* p = w.player(pid);
        if (!p || w.agentOf[pid] != a.id) continue;
        const double follow = std::clamp(A.value("followBase", 0.6) + A.value("followPerLoyalty", 0.04) * (ptrait(w, *p, "loyalty") - 10.5) - A.value("followPerTrack", 0.3) * (track - 0.5), 0.05, 0.95);
        if (r.chance(follow) || stay.empty()) {
            w.clientMoves.push_back({w.today, w.year.season, pid, a.id, a.id, "followed", "followed his agent out of " + oldAgency, false});
            soak(w, "followed");
            continue;
        }
        if (const Agent* to = pick_agent(w, c, *p, stay, r)) set_agent(w, pid, a.id, to->id, "handed_on", "stayed with " + oldAgency + " when his agent left");
    }
}

} // namespace

// ------------------------------------------------------------------ setup and reads
void agency_init(World& w)
{
    if (!w.agencies.empty()) return;
    std::set<std::string> seen;
    if (AG(w).contains("agencies"))
        for (const auto& ag : AG(w).at("agencies")) {
            Agency g;
            g.name = ag.at("name").get<std::string>();
            if (seen.insert(g.name).second) w.agencies.push_back(g);
        }
    for (const auto& a : w.agents)
        if (!a.agency.empty() && seen.insert(a.agency).second) {
            Agency g;
            g.name = a.agency;
            w.agencies.push_back(g);
        }
}

const Agency* agency_by_name(const World& w, const std::string& name)
{
    for (const auto& g : w.agencies)
        if (g.name == name) return &g;
    return nullptr;
}

bool prospect_declared(const World& w, const Player& p)
{
    if (p.status != Status::DraftProspect) return true;
    if (p.classYear <= w.year.season) return true;
    return p.classYear == w.year.season + 1 && w.today >= w.year.day_of("declare_deadline");
}

bool before_big_contract(const World& w, const Player& p)
{
    if (p.overall < starter_from(w)) return false;
    if (p.status == Status::FreeAgent) return true;
    auto c = w.contracts.find(p.id);
    return c != w.contracts.end() && c->second.last_real_season() - cap_season(w) <= 1;
}

double agency_track_record(const World& w, const Agent& a)
{
    const Ctx c = make_ctx(w);
    auto it = c.track.find(group_key(a));
    return it == c.track.end() ? 0.0 : it->second;
}

double agency_pitch_score(const World& w, const Agent& a, const Player& p) { return score_with(w, make_ctx(w), a, p); }

double agent_switch_odds(const World& w, const Player& p, std::string* reason)
{
    const SwitchRead sr = switch_read(w, make_ctx(w), p);
    if (reason) *reason = sr.why;
    return sr.odds;
}

int agent_notice_until(const World& w, const std::string& playerId)
{
    auto it = w.agentNotice.find(playerId);
    return it == w.agentNotice.end() ? -1 : it->second.until;
}

void start_agent_switch(World& w, const std::string& playerId, const std::string& to, const std::string& kind, const std::string& reason)
{
    const Player* p = w.player(playerId);
    if (!p || !active_player(*p) || w.agentNotice.count(playerId)) return;
    Rng r(w.seed ^ Rng::hash("agency-switch-to/" + playerId + "/" + std::to_string(w.today)), 43);
    start_switch(w, make_ctx(w), *p, to, kind, reason, before_big_contract(w, *p), r);
}

double agency_statement_bump(const World& w, const std::string& playerId)
{
    auto it = w.statementDue.find(playerId);
    if (it == w.statementDue.end()) return 0.0;
    auto cur = w.agentOf.find(playerId);
    if (cur == w.agentOf.end() || cur->second != it->second) return 0.0;
    const Agent* a = agent_by_id(w, it->second);
    if (!a) return 0.0;
    return AJ(w).at("switching").value("statementAsk", 0.03) * a->trait(w.pd, "financial_ambition") / 10.0;
}

void agency_note_opening(World& w, const std::string& playerId, double inflation)
{
    if (agency_statement_bump(w, playerId) <= 0) return;
    if (const Agent* a = agent_for(w, playerId)) w.agencyStatementInfl[a->style].push_back(inflation);
}

double agency_offer_factor(const World& w, const std::string& team, const std::string& playerId)
{
    if (w.bundleFactor.empty()) return 1.0;
    auto it = w.bundleFactor.find(team + "|" + playerId);
    return it == w.bundleFactor.end() ? 1.0 : it->second;
}

std::vector<const BundleOffer*> bundles_for(const World& w, const std::string& team, bool openOnly)
{
    std::vector<const BundleOffer*> v;
    for (const auto& b : w.bundles)
        if (b.team == team && (!openOnly || b.status == "open")) v.push_back(&b);
    return v;
}

void bundles_staff_answer(World& w, const std::string& team)
{
    for (auto& b : w.bundles) {
        if (b.team != team || b.status != "open" || w.today < b.until) continue;
        const Agent* a = agent_by_id(w, b.agentId);
        const Player* p = w.player(b.star);
        const bool take = takes_bundle(w, b);
        if (take) accept_bundle(w, b);
        else decline_bundle(w, b);
        w.log_tx(team, "agent_bundle", b.star, std::string(take ? "took " : "turned down ") + (a ? a->name() : b.agentId) + "'s " + b.kind + " package (" + (p ? p->name() : b.star) + ")");
    }
}

std::string answer_bundle(World& w, int bundleId, const std::string& team, bool accept)
{
    for (auto& b : w.bundles) {
        if (b.id != bundleId) continue;
        if (b.team != team) return "that package was offered to another team";
        if (b.status != "open") return "that package is no longer open (" + b.status + ")";
        if (accept) {
            if (b.kind == "leverage")
                if (const Player* o = w.player(b.other); !o || o->status != Status::FreeAgent) return "he's no longer a free agent";
            accept_bundle(w, b);
        } else decline_bundle(w, b);
        return "";
    }
    return "no such package";
}

// ------------------------------------------------------------------ A1 recruiting
int agency_recruit(World& w)
{
    agency_init(w);
    std::vector<const Player*> cls;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && !w.agentOf.count(p.id) && prospect_declared(w, p)) cls.push_back(&p);
    if (cls.empty() || w.agents.empty()) return 0;
    // the order the agencies see: the consensus board, then the rest by upside
    std::map<std::string, int> rank;
    for (const auto& b : consensus_board(w)) rank[b.playerId] = b.rank;
    std::stable_sort(cls.begin(), cls.end(), [&](const Player* a, const Player* b) {
        const int ra = rank.count(a->id) ? rank.at(a->id) : 100000 - a->overallPotential;
        const int rb = rank.count(b->id) ? rank.at(b->id) : 100000 - b->overallPotential;
        return ra != rb ? ra < rb : a->id < b->id;
    });
    const Json& R = AJ(w).at("recruit");
    const Ctx c = make_ctx(w);
    Rng r(w.seed ^ Rng::hash("agency-recruit/" + std::to_string(w.today)), 31);
    std::map<std::string, std::vector<const Agent*>> pitched;
    const int maxPitchers = R.value("maxPitchers", 6);
    auto pitches_of = [&](const Agent& a) {
        const double size = a.agency.empty() ? 0.0 : c.agencyAgents.count(a.agency) ? c.agencyAgents.at(a.agency) : 0;
        return std::max(1, static_cast<int>(std::lround(R.value("pitchBase", 2.0) + R.value("pitchPerWorkEthic", 0.4) * a.trait(w.pd, "work_ethic") / 4.0 +
                                                        R.value("agencyPitchPerAgent", 0.4) * size)));
    };
    // big agencies first, best agents first: the top of the class
    std::vector<const Agent*> big, ind;
    for (const Agent* a : active_agents(w)) (a->agency.empty() ? ind : big).push_back(a);
    std::stable_sort(big.begin(), big.end(), [](const Agent* a, const Agent* b) { return a->negotiation + a->relationships > b->negotiation + b->relationships; });
    for (const Agent* a : big) {
        const int n = pitches_of(*a);
        const int window = std::max(n, static_cast<int>(R.value("topWindowPer", 3.0) * n));
        std::vector<const Player*> top;
        for (const Player* p : cls)
            if (static_cast<int>(pitched[p->id].size()) < maxPitchers && static_cast<int>(top.size()) < window) top.push_back(p);
        for (int k = 0; k < n && !top.empty(); ++k) {
            const std::size_t i = static_cast<std::size_t>(r.below(static_cast<int>(top.size())));
            pitched[top[i]->id].push_back(a);
            top.erase(top.begin() + static_cast<std::ptrdiff_t>(i));
        }
    }
    // independents: their ties first, then the prospects others passed over
    for (const Agent* a : ind) {
        int n = pitches_of(*a);
        for (const Player* p : cls)
            if (n > 0 && static_cast<int>(pitched[p->id].size()) < maxPitchers && tie_score(w, *a, *p) > 0) { pitched[p->id].push_back(a); --n; }
        if (n <= 0) continue;
        std::vector<const Player*> passed(cls.begin(), cls.end());
        std::stable_sort(passed.begin(), passed.end(), [&](const Player* x, const Player* y) { return pitched[x->id].size() < pitched[y->id].size(); });
        for (const Player* p : passed) {
            if (n <= 0) break;
            auto& v = pitched[p->id];
            if (static_cast<int>(v.size()) >= maxPitchers || std::find(v.begin(), v.end(), a) != v.end()) continue;
            v.push_back(a);
            --n;
        }
    }
    int signed_ = 0;
    for (const Player* p : cls) {
        auto& v = pitched[p->id];
        if (v.empty()) v = ind.empty() ? big : ind; // nobody came: he picks from whoever is around
        const Agent* a = pick_agent(w, c, *p, v, r);
        if (!a) continue;
        const std::string why = v.size() <= 1 ? std::string("the only agent who pitched him") : "chose him over " + std::to_string(v.size() - 1) + (v.size() == 2 ? " other pitch" : " other pitches");
        set_agent(w, p->id, "", a->id, "recruited", why);
        ++signed_;
        soak(w, "recruits");
        soak(w, "recruitsBig", a->agency.empty() ? 0.0 : 1.0);
    }
    return signed_;
}

// ------------------------------------------------------------------ the daily pass
void agency_daily(World& w)
{
    agency_init(w);
    note_deals(w);
    finish_notices(w);
    if (civil(w.today).day == 1) monthly_rolls(w);
    bundles_daily(w);
}

// ------------------------------------------------------------------ careers: a retiring agent's clients
void agency_hand_on_clients(World& w, const std::string& agentId, const std::string& why)
{
    const Agent* old = agent_by_id(w, agentId);
    const std::string agency = old ? old->agency : "";
    const Ctx c = make_ctx(w);
    Rng r(w.seed ^ Rng::hash("agency-handon/" + agentId + "/" + std::to_string(w.year.season)), 47);
    std::vector<const Agent*> house;
    for (const auto& x : w.agents)
        if (!x.retired && x.id != agentId && !agency.empty() && x.agency == agency) house.push_back(&x);
    const double again = AJ(w).at("agencies").value("chooseAgain", 0.3);
    auto it = c.clients.find(agentId);
    if (it == c.clients.end()) return;
    for (const auto& pid : it->second) {
        const Player* p = w.player(pid);
        if (!p || p->status == Status::Retired) { w.agentOf.erase(pid); continue; }
        if (!house.empty() && !r.chance(again)) {
            if (const Agent* to = pick_agent(w, c, *p, house, r)) { set_agent(w, pid, agentId, to->id, "handed_on", why); continue; }
        }
        if (const Agent* to = pick_agent(w, c, *p, active_agents(w, agentId), r)) set_agent(w, pid, agentId, to->id, "chose_again", why);
        else w.agentOf.erase(pid);
    }
}

// ------------------------------------------------------------------ A4 the season end
void agency_season_end(World& w)
{
    agency_init(w);
    const Json& A = AJ(w).at("agencies");
    const int s = w.year.season;
    Rng r(w.seed ^ Rng::hash("agency-season/" + std::to_string(s)), 53);
    Ctx c = make_ctx(w);
    // strength: the clients' share of the league's contract money plus the share of the last drafts' early picks
    std::map<std::string, double> money, picks;
    double moneyAll = 0, picksAll = 0;
    const int drafts = A.value("drafts", 3);
    for (const auto& [pid, aid] : w.agentOf) {
        const Agent* a = agent_by_id(w, aid);
        if (auto k = w.contracts.find(pid); k != w.contracts.end()) {
            moneyAll += static_cast<double>(k->second.apy());
            if (a && !a->agency.empty()) money[a->agency] += static_cast<double>(k->second.apy());
        }
        if (auto f = w.files.find(pid); f != w.files.end() && f->second.draftYear > s - drafts && f->second.draftYear <= s && f->second.draftRound >= 1 && f->second.draftRound <= 2) {
            picksAll += 1;
            if (a && !a->agency.empty()) picks[a->agency] += 1;
        }
    }
    double meanStrength = 0;
    int nAg = 0;
    for (auto& g : w.agencies) {
        if (g.folded) continue;
        g.strength = (moneyAll > 0 ? money[g.name] / moneyAll : 0.0) + A.value("pickWeight", 1.0) * (picksAll > 0 ? picks[g.name] / picksAll : 0.0);
        meanStrength += g.strength;
        ++nAg;
    }
    meanStrength = nAg ? meanStrength / nAg : 0.0;
    std::vector<Agency*> order;
    for (auto& g : w.agencies)
        if (!g.folded) order.push_back(&g);
    std::stable_sort(order.begin(), order.end(), [](const Agency* a, const Agency* b) { return a->strength > b->strength; });
    // hiring: an agency hires the best independent with a strong list and a good Negotiation rating
    std::set<std::string> hiredBy;
    for (Agency* g : order) {
        const double chance = A.value("hireChance", 0.3) * std::min(1.5, meanStrength > 0 ? g->strength / meanStrength : 1.0);
        if (!r.chance(chance)) continue;
        Agent* best = nullptr;
        double bestScore = 0;
        for (auto& a : w.agents) {
            if (a.retired || !a.agency.empty() || a.negotiation < A.value("hireMinNegotiation", 12)) continue;
            const int n = clients_of(c, a.id);
            if (n < A.value("hireMinClients", 8)) continue;
            const double sc = static_cast<double>(n) * a.negotiation;
            if (sc > bestScore) { bestScore = sc; best = &a; }
        }
        if (!best) continue;
        const double yes = A.value("hireYes", 0.6) + (best->trait(w.pd, "financial_ambition") - best->trait(w.pd, "ego")) / 40.0;
        if (!r.chance(yes)) continue;
        agent_move(w, *best, "hired", g->name);
        agency_note(w, *g, "hired", best->id, g->name + " hire " + best->name() + " and his " + std::to_string(clients_of(c, best->id)) + " clients");
        w.log_tx("", "agency_move", "", g->name + " hire independent agent " + best->name());
        hiredBy.insert(g->name);
        soak(w, "agentsHired");
    }
    c = make_ctx(w);
    // leaving: an agent passed over (his agency hired over him, or his list lags while he's as good) may leave, taking
    // clients with him; a strong one may start his own agency (below)
    std::vector<std::string> leavers;
    for (auto& a : w.agents) {
        if (a.retired || a.agency.empty()) continue;
        if (!a.moves.empty() && a.moves.back().season == s && a.moves.back().kind == "hired") continue; // a new hire stays his first season
        int sumN = 0, sumNeg = 0, k = 0;
        for (const auto& x : w.agents)
            if (!x.retired && x.agency == a.agency) { sumN += clients_of(c, x.id); sumNeg += x.negotiation; ++k; }
        const double meanN = k ? static_cast<double>(sumN) / k : 0.0, meanNeg = k ? static_cast<double>(sumNeg) / k : 10.0;
        const bool passedOver = hiredBy.count(a.agency) || (clients_of(c, a.id) < 0.5 * meanN && a.negotiation >= meanNeg);
        const double chance = (A.value("leaveBase", 0.02) + (passedOver ? A.value("leavePassedOver", 0.1) : 0.0)) * a.trait(w.pd, "ego") / 10.0;
        if (r.chance(chance)) leavers.push_back(a.id);
    }
    for (const auto& id : leavers) {
        Agent* a = agent_mut(w, id);
        if (!a) continue;
        const std::string old = a->agency;
        departing_clients(w, c, *a, old, r);
        agent_move(w, *a, "left", "");
        if (Agency* g = agency_mut(w, old)) agency_note(w, *g, "left", a->id, a->name() + " leaves " + old);
        w.log_tx("", "agency_move", "", a->name() + " leaves " + old);
        soak(w, "agentsLeft");
    }
    c = make_ctx(w);
    // starting: a strong, ambitious independent starts an agency
    for (auto& a : w.agents) {
        if (a.retired || !a.agency.empty() || clients_of(c, a.id) < A.value("startMinClients", 12)) continue;
        if ((a.trait(w.pd, "financial_ambition") + a.trait(w.pd, "ego")) / 2.0 < A.value("startTraitFrom", 13)) continue;
        if (!r.chance(A.value("startChance", 0.15))) continue;
        Agency g;
        g.name = new_agency_name(w, a);
        g.founded = s;
        g.founder = a.id;
        agency_note(w, g, "founded", a.id, a.name() + " starts " + g.name);
        w.agencies.push_back(g);
        agent_move(w, a, "started", g.name);
        w.log_tx("", "agency_move", "", a.name() + " starts his own agency, " + g.name);
        soak(w, "agenciesStarted");
    }
    c = make_ctx(w);
    // folding: an agency under the floor of clients folds; its agents join the strongest other agency or go alone
    std::map<std::string, int> agencyClients;
    for (const auto& [pid, aid] : w.agentOf)
        if (const Agent* a = agent_by_id(w, aid); a && !a->agency.empty()) ++agencyClients[a->agency];
    for (auto& g : w.agencies) {
        if (g.folded || g.founded >= s || agencyClients[g.name] >= A.value("foldFloor", 12)) continue;
        g.folded = s;
        agency_note(w, g, "folded", "", g.name + " folds");
        w.log_tx("", "agency_move", "", g.name + " folds");
        soak(w, "agenciesFolded");
        std::string strongest;
        double best = -1;
        for (const auto& x : w.agencies)
            if (!x.folded && x.name != g.name && x.strength > best) { best = x.strength; strongest = x.name; }
        for (auto& a : w.agents) {
            if (a.retired || a.agency != g.name) continue;
            const bool join = !strongest.empty() && unit("agency-scatter/" + a.id + "/" + std::to_string(s)) < A.value("joinChance", 0.5);
            agent_move(w, a, join ? "joined" : "left", join ? strongest : "");
            if (join)
                if (Agency* to = agency_mut(w, strongest)) agency_note(w, *to, "joined", a.id, a.name() + " joins from " + g.name);
        }
    }
    // merging (rare): the two weakest agencies, both well under the mean
    {
        std::vector<Agency*> live;
        for (auto& g : w.agencies)
            if (!g.folded && g.founded < s) live.push_back(&g);
        std::stable_sort(live.begin(), live.end(), [](const Agency* a, const Agency* b) { return a->strength < b->strength; });
        if (live.size() >= 3 && live[1]->strength < A.value("mergeBelow", 0.5) * meanStrength && r.chance(A.value("mergeChance", 0.05))) {
            Agency* weakest = live[0];
            Agency* into = live[1];
            const std::string from = weakest->name, to = into->name;
            for (auto& a : w.agents)
                if (!a.retired && a.agency == from) agent_move(w, a, "merged", to);
            weakest->folded = s;
            agency_note(w, *weakest, "merged", "", from + " merges into " + to);
            if (Agency* t = agency_mut(w, to)) agency_note(w, *t, "merged", "", from + " merges into " + to);
            w.log_tx("", "agency_move", "", from + " merges into " + to);
            soak(w, "agenciesMerged");
        }
    }
    // the record: each agency's size this season (its trend)
    std::map<std::string, int> cl, ag;
    for (const auto& [pid, aid] : w.agentOf)
        if (const Agent* a = agent_by_id(w, aid); a && !a->agency.empty()) ++cl[a->agency];
    for (const auto& a : w.agents)
        if (!a.retired && !a.agency.empty()) ++ag[a.agency];
    for (auto& g : w.agencies)
        if (!g.folded) { g.clientsBySeason[s] = cl[g.name]; g.agentsBySeason[s] = ag[g.name]; }
    // grudges fade; old pitches and deal notes go
    const double keep = 1.0 - AJ(w).at("poaching").value("fade", 0.33);
    for (auto it = w.agentGrudges.begin(); it != w.agentGrudges.end();) {
        it->second *= keep;
        it = it->second < 1.0 ? w.agentGrudges.erase(it) : std::next(it);
    }
    w.poachPitches.erase(std::remove_if(w.poachPitches.begin(), w.poachPitches.end(), [&](const PoachPitch& p) { return p.day < w.today - 730; }), w.poachPitches.end());
    int firstKept = w.nextDealId;
    for (const auto& d : w.deals)
        if (d.season >= s - AJ(w).at("recruit").value("dealSeasons", 3)) firstKept = std::min(firstKept, d.id);
    for (auto it = w.dealAgent.begin(); it != w.dealAgent.end();) it = it->first < firstKept ? w.dealAgent.erase(it) : std::next(it);
}

// ------------------------------------------------------------------ views
OJson agencies_view(const World& w)
{
    std::map<std::string, int> cl, ag;
    int indCl = 0, indAg = 0;
    for (const auto& [pid, aid] : w.agentOf) {
        const Agent* a = agent_by_id(w, aid);
        const Player* p = w.player(pid);
        if (!a || !p || p->status == Status::Retired) continue;
        if (a->agency.empty()) ++indCl;
        else ++cl[a->agency];
    }
    for (const auto& a : w.agents)
        if (!a.retired) (a.agency.empty() ? indAg : ag[a.agency])++;
    std::vector<OJson> rows;
    for (const auto& g : w.agencies) {
        if (g.folded) continue;
        const int now = cl[g.name];
        int last = -1;
        for (const auto& [season, n] : g.clientsBySeason)
            if (season < w.year.season) last = n;
        const std::string trend = last < 0 ? "new" : now > last * 1.05 ? "growing" : now < last * 0.95 ? "shrinking" : "steady";
        rows.push_back({{"name", g.name}, {"agents", ag[g.name]}, {"clients", now}, {"trend", trend}, {"lastSeason", last}, {"founded", g.founded}});
    }
    std::stable_sort(rows.begin(), rows.end(), [](const OJson& a, const OJson& b) { return a.at("clients").get<int>() > b.at("clients").get<int>(); });
    OJson list = OJson::array();
    for (auto& x : rows) list.push_back(std::move(x));
    OJson folded = OJson::array();
    for (const auto& g : w.agencies)
        if (g.folded) folded.push_back({{"name", g.name}, {"founded", g.founded}, {"folded", g.folded}});
    return {{"agencies", list}, {"independents", {{"agents", indAg}, {"clients", indCl}}}, {"gone", folded}};
}

OJson agent_client_history(const World& w, const std::string& agentId, const std::string& viewer)
{
    OJson out = OJson::array();
    for (auto it = w.clientMoves.rbegin(); it != w.clientMoves.rend() && out.size() < 60; ++it) {
        const ClientMove& m = *it;
        if (m.from != agentId && m.to != agentId) continue;
        const Player* p = w.player(m.playerId);
        // why he moved: public for recruiting and an agency's own moves; a switch's reason through your business side
        const bool own = p && !viewer.empty() && p->teamId == viewer;
        const bool known = own || (!viewer.empty() && agent_known(w, m.to, viewer));
        const bool publicWhy = m.kind != "switched" && m.kind != "poached";
        out.push_back({{"date", iso_date(m.day)}, {"player", m.playerId}, {"name", p ? p->name() : m.playerId},
                       {"change", m.to == agentId && m.from != agentId ? "gained" : m.from == agentId && m.to != agentId ? "lost" : "kept"},
                       {"kind", m.kind}, {"other", m.to == agentId ? m.from : m.to}, {"why", publicWhy || known ? m.reason : std::string()}});
    }
    return out;
}

OJson agent_agency_history(const World& w, const std::string& agentId)
{
    OJson out = OJson::array();
    const Agent* a = agent_by_id(w, agentId);
    if (!a) return out;
    for (const auto& m : a->moves) out.push_back({{"date", iso_date(m.day)}, {"kind", m.kind}, {"from", m.from}, {"to", m.to}});
    return out;
}

OJson player_agent_line(const World& w, const std::string& playerId, const std::string& viewer)
{
    const Agent* a = agent_for(w, playerId);
    OJson j = {{"agent", a ? a->id : ""}, {"name", a ? a->name() : ""}, {"agency", a ? (a->agency.empty() ? "Independent" : a->agency) : ""}};
    auto s = w.agentSince.find(playerId);
    j["since"] = s == w.agentSince.end() ? std::string("before the league began") : iso_date(s->second);
    if (auto n = w.agentNotice.find(playerId); n != w.agentNotice.end()) {
        const Agent* to = agent_by_id(w, n->second.to);
        const Player* p = w.player(playerId);
        const bool known = (p && !viewer.empty() && p->teamId == viewer) || (!viewer.empty() && agent_known(w, n->second.to, viewer));
        j["notice"] = {{"until", iso_date(n->second.until)}, {"to", to ? to->name() : ""}, {"note", "Changing agents: he can't sign a contract until " + date_label(n->second.until)},
                       {"why", known ? n->second.reason : std::string()}};
    }
    if (!viewer.empty())
        for (auto it = w.poachPitches.rbegin(); it != w.poachPitches.rend(); ++it)
            if (it->team == viewer && it->playerId == playerId) {
                const Agent* x = agent_by_id(w, it->agentId);
                j["rivalPitch"] = {{"date", iso_date(it->day)}, {"agent", x ? x->name() : it->agentId}};
                break;
            }
    return j;
}

OJson bundles_view(const World& w, const std::string& team)
{
    OJson out = OJson::array();
    for (const auto& b : w.bundles) {
        if (b.team != team) continue;
        const Agent* a = agent_by_id(w, b.agentId);
        const Player* s = w.player(b.star);
        const Player* o = w.player(b.other);
        const std::string line = b.kind == "discount"
                                     ? "Sign both and he takes " + std::to_string(static_cast<int>(std::lround(b.share * 100))) + " % less on the pair"
                                     : "Take " + (o ? o->name() : b.other) + " too, or " + (s ? s->name() : b.star) + " tests the market";
        out.push_back({{"id", b.id}, {"date", iso_date(b.day)}, {"answerBy", iso_date(b.until)}, {"agent", a ? a->name() : b.agentId}, {"kind", b.kind},
                       {"players", OJson::array({b.star, b.other})}, {"names", OJson::array({s ? s->name() : b.star, o ? o->name() : b.other})},
                       {"combined", b.combined}, {"saving", b.kind == "discount" ? static_cast<Money>(std::llround(static_cast<double>(b.combined) * b.share)) : 0},
                       {"status", b.status}, {"pushedHarder", b.followedThrough}, {"line", line}});
    }
    return out;
}

OJson agency_export(const World& w, const std::string& viewer)
{
    OJson j;
    j["agencies"] = agencies_view(w);
    OJson hist = OJson::array();
    for (const auto& g : w.agencies)
        for (const auto& n : g.history) hist.push_back({{"agency", g.name}, {"date", iso_date(n.day)}, {"kind", n.kind}, {"agent", n.agentId}, {"text", n.text}});
    j["agencyHistory"] = hist;
    OJson moves = OJson::array();
    const std::size_t from = w.clientMoves.size() > 400 ? w.clientMoves.size() - 400 : 0;
    for (std::size_t i = from; i < w.clientMoves.size(); ++i) {
        const ClientMove& m = w.clientMoves[i];
        moves.push_back({{"date", iso_date(m.day)}, {"player", m.playerId}, {"from", m.from}, {"to", m.to}, {"kind", m.kind}, {"reason", m.reason}, {"beforeBigContract", m.beforeBig}});
    }
    j["clientMoves"] = moves; // headless: every reason (the views fog them)
    OJson notices = OJson::array();
    for (const auto& [pid, n] : w.agentNotice) notices.push_back({{"player", pid}, {"from", n.from}, {"to", n.to}, {"until", iso_date(n.until)}, {"reason", n.reason}});
    j["notices"] = notices;
    j["bundles"] = bundles_view(w, viewer);
    OJson all = OJson::array();
    for (const auto& b : w.bundles)
        all.push_back({{"id", b.id}, {"team", b.team}, {"agent", b.agentId}, {"kind", b.kind}, {"star", b.star}, {"other", b.other}, {"share", b.share}, {"status", b.status}, {"followedThrough", b.followedThrough}});
    j["allBundles"] = all;
    OJson pitches = OJson::array();
    for (const auto& p : w.poachPitches)
        if (p.team == viewer) pitches.push_back({{"date", iso_date(p.day)}, {"player", p.playerId}, {"agent", p.agentId}, {"took", p.took}});
    j["rivalPitches"] = pitches;
    return j;
}

} // namespace fmgmt
