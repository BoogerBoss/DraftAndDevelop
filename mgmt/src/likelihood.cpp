#include "footballmgmt/likelihood.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/consensus.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/fog.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/ladders.h"

namespace fmgmt {

namespace {

const Json& LK(const World& w) { return w.negotiationData.at("likelihood"); }
double sigmoid(double x) { return 1.0 / (1.0 + std::exp(-x)); }
double r2(double x) { return std::round(x * 100.0) / 100.0; }

int years_left(const World& w, const Player& p)
{
    const auto c = w.contracts.find(p.id);
    if (c == w.contracts.end()) return -1;
    return std::max(0, c->second.last_real_season() - cap_season(w));
}

Likelihood finish(const World& w, double chance, double known, const std::string& why)
{
    Likelihood l;
    l.chance = std::clamp(chance, 0.0, 1.0);
    l.word = label_for(w, "likelihood", l.chance, "0-1");
    l.meter = meter_letter(w.fog, std::clamp(known, 0.0, 1.0));
    l.why = why;
    return l;
}

// next season's commitments as a share of next season's cap (a tight team lets more walk)
double committed_share(const World& w, const std::string& team)
{
    const int s = cap_season(w);
    Money committed = w.teams.at(team).cap.dead_in(s + 1);
    for (const auto& [id, c] : w.contracts)
        if (c.teamId == team) committed += cap_hit(w, c, s + 1);
    const Money cap = next_cap_budget(w, team); // the AI's re-sign budget: the cap plus the carryover
    return cap > 0 ? static_cast<double>(committed) / static_cast<double>(cap) : 0.0;
}

Likelihood market_chance_with(const World& w, const std::string& viewer, const Player& p, const std::map<std::string, double>& shares, double committed)
{
    const Json& M = LK(w).at("market");
    const int yl = years_left(w, p);
    if (yl < 0 || p.teamId.empty()) return {};
    const Belief b = believed(w, viewer, p);
    const auto sh = shares.find(p.id);
    const bool contributor = (sh != shares.end() && sh->second >= 0.3) || (p.age <= 25 && b.potential - b.overall >= 8);
    // his GM's age limit as the viewer can read it: exact at his own club, from the GM's record once it shows his
    // style, else a middle GM (the fog, Rob 2026-12-06)
    const Philosophy& ph = w.teams.at(p.teamId).philosophy;
    const bool seen = viewer == p.teamId || philosophy_seen(w, gm_of(w, p.teamId), viewer);
    const int ageLimit = 31 + (10 - (seen ? ph.get("ruthless") : 10)) / 4;
    const std::string cls = free_agent_class(w, p.id);
    double x = M.value("base", -0.4);
    std::string why = "his deal ends";
    if (!contributor) { x += M.value("notContributor", 1.6); why = "a part-time player there"; }
    if (p.age > ageLimit) { x += M.value("old", 1.6); why = "older than his GM keeps"; }
    if (b.overall >= 85 && p.age <= 31) { x += M.value("star", -1.5); why = "a star his team will want to keep"; }
    if (committed > M.value("tightAt", 0.92)) { x += M.value("tight", 0.6); if (contributor) why = "his team is short of cap room"; }
    if (cls != "ufa") { x += M.value("restricted", -2.0); why = "a restricted free agent (his team can tender him)"; }
    double c = sigmoid(x);
    if (yl > 0) { c *= std::pow(M.value("fadePerYearLeft", 0.35), yl); why = std::to_string(yl) + (yl == 1 ? " year" : " years") + " left on his deal"; }
    const double known = (known_pct(w, viewer, p, TrFootball) + known_pct(w, viewer, p, TrCharacter)) / 200.0;
    return finish(w, c, known, why);
}

} // namespace

Likelihood leave_risk(const World& w, const std::string& team, const Player& p, const Offer* offer)
{
    const Json& L = LK(w).at("leave");
    const int yl = std::max(0, years_left(w, p));
    const Ask a = player_ask(w, p.id, team, offer ? offer->promises : std::vector<std::string>{});
    double c;
    std::string why;
    if (!a.willing) {
        c = L.value("unwilling", 0.9);
        why = a.why.empty() ? "he won't talk" : a.why;
    } else {
        const double ask = std::max<double>(1.0, static_cast<double>(a.apy));
        const double apy = offer ? static_cast<double>(offer->apy) : static_cast<double>(market_apy(w, p, cap_season(w) + 1));
        const double ratio = apy / ask;
        double x = L.value("atAsk", -2.0) + L.value("perShort", 13.0) * (1.0 - ratio);
        if (offer) x += L.value("perYearOff", 0.3) * std::abs(offer->years - a.years);
        c = sigmoid(x);
        const int pct = static_cast<int>(std::lround((1.0 - ratio) * 100.0));
        why = pct <= 0 ? (offer ? "the offer meets his ask" : "his market value meets his ask")
                       : (offer ? "the offer is " : "his market value is ") + std::to_string(pct) + " % under his ask";
    }
    if (!offer && yl > 0) {
        c *= std::pow(L.value("fadePerYearLeft", 0.5), yl);
        why = std::to_string(yl) + (yl == 1 ? " year" : " years") + " left; " + why;
    }
    return finish(w, c, known_pct(w, team, p, TrCharacter) / 100.0, why);
}

double leave_chance(const World& w, const std::string& team, const Player& p)
{
    const Json& L = LK(w).at("leave");
    const int yl = std::max(0, years_left(w, p));
    const Ask a = player_ask(w, p.id, team, {});
    double c;
    if (!a.willing) c = L.value("unwilling", 0.9);
    else {
        const double ask = std::max<double>(1.0, static_cast<double>(a.apy));
        const double ratio = static_cast<double>(market_apy(w, p, cap_season(w) + 1)) / ask;
        c = sigmoid(L.value("atAsk", -2.0) + L.value("perShort", 13.0) * (1.0 - ratio));
    }
    if (yl > 0) c *= std::pow(L.value("fadePerYearLeft", 0.5), yl);
    return std::clamp(c, 0.0, 1.0); // as finish() keeps it
}

Likelihood market_chance(const World& w, const std::string& viewer, const Player& p)
{
    if (p.teamId.empty()) return {};
    return market_chance_with(w, viewer, p, snap_shares(w, p.teamId), committed_share(w, p.teamId));
}

double declare_chance(const World& w, const Player& p, int rank, double known)
{
    const auto& d = w.draftData;
    const double t = std::clamp(static_cast<double>(rank - d.declareTopRank) / std::max(1, d.declareBottomRank - d.declareTopRank), 0.0, 1.0);
    const double chance = d.declareTop + t * (d.declareBottom - d.declareTop);
    // #2 section 6: personality moves it (financial ambition up; loyalty and lots of mental room down), up to +/-0.15
    const auto tr = [&](const char* k) { return (p.personality[static_cast<std::size_t>(w.pd.trait(k))] - 10.5) / 9.5; };
    const double mentalRoom = std::clamp((p.room * w.gen.prog.columnRoom[ColMental] - 12.0) / 12.0, 0.0, 1.0);
    const double shift = std::clamp(0.1 * tr("financial_ambition") - 0.075 * tr("loyalty") - 0.05 * mentalRoom, -0.15, 0.15);
    return std::clamp(chance + std::clamp(known, 0.0, 1.0) * shift, 0.0, 1.0);
}

Likelihood will_declare(const World& w, const std::string& viewer, const Player& p, int rank)
{
    const double known = known_pct(w, viewer, p, TrCharacter) / 100.0;
    const std::string why = "projected #" + std::to_string(rank) + " on the public board";
    return finish(w, declare_chance(w, p, rank, known), known, why);
}

std::map<std::string, int> declare_ranks(const World& w)
{
    const int y = w.year.season + 1;
    std::map<std::string, int> out;
    for (const auto& b : consensus_on(w, y, -1)) // #38: the same public rank the declaration reads
        if (w.files.count(b.playerId) && w.files.at(b.playerId).junior) out[b.playerId] = b.rank;
    return out;
}

void record_likelihood_predictions(World& w)
{
    Json market = Json::array(), declare = Json::array();
    const int s = cap_season(w);
    std::map<std::string, std::pair<std::map<std::string, double>, double>> teamCtx;
    for (const auto& t : w.L.teams) teamCtx[t.id] = {snap_shares(w, t.id), committed_share(w, t.id)};
    for (std::size_t i = 0; i < w.L.teams.size(); ++i) {
        const std::string& team = w.L.teams[i].id;
        const std::string& viewer = w.L.teams[(i + 1) % w.L.teams.size()].id; // a neutral viewer: the next team
        for (const auto& [id, c] : w.contracts) {
            if (c.teamId != team || c.last_real_season() != s || c.kind == "practice_squad" || c.kind == "franchise" || c.kind == "transition") continue;
            const Player* p = w.player(id);
            if (!p || p->teamId != team || p->status == Status::Retired) continue;
            const Likelihood l = market_chance_with(w, viewer, *p, teamCtx[team].first, teamCtx[team].second);
            market.push_back({id, team, r2(l.chance)});
        }
    }
    const std::string viewer = w.L.teams.front().id;
    for (const auto& [id, rank] : declare_ranks(w))
        if (const Player* p = w.player(id)) declare.push_back({id, r2(will_declare(w, viewer, *p, rank).chance)});
    w.fogReports[w.year.season]["likelihoodPred"] = {{"market", market}, {"declare", declare}};
}

void record_market_outcomes(World& w)
{
    // the league year has just turned: last season's predictions
    const auto it = w.fogReports.find(w.year.season - 1);
    if (it == w.fogReports.end() || !it->second.contains("likelihoodPred")) return;
    Json out = Json::array();
    for (const auto& x : it->second.at("likelihoodPred").at("market")) {
        const Player* p = w.player(x[0].get<std::string>());
        if (!p || p->status == Status::Retired) continue;
        const bool reached = p->status == Status::FreeAgent || p->teamId != x[1].get<std::string>();
        out.push_back({x[2], reached ? 1 : 0});
    }
    it->second["marketOutcome"] = out;
}

void record_declare_outcomes(World& w)
{
    const auto it = w.fogReports.find(w.year.season);
    if (it == w.fogReports.end() || !it->second.contains("likelihoodPred")) return;
    Json out = Json::array();
    for (const auto& x : it->second.at("likelihoodPred").at("declare")) {
        const Player* p = w.player(x[0].get<std::string>());
        if (!p) continue;
        out.push_back({x[1], p->classYear == w.year.season + 1 ? 1 : 0});
    }
    it->second["declareOutcome"] = out;
}

Json likelihood_json(const World& w, const std::string& team)
{
    const Json& E = LK(w).at("export");
    Json own = Json::array(), market = Json::array(), declare = Json::array();
    auto lj = [](const Likelihood& l) { return Json{{"chance", r2(l.chance)}, {"word", l.word}, {"meter", l.meter}, {"why", l.why}}; };
    // your players whose deals end within a year: the player page's word and the contract screen's offer curve
    for (const auto& p : w.st.players) {
        if (p.teamId != team || p.status == Status::Retired || p.status == Status::DraftProspect) continue;
        const int yl = years_left(w, p);
        if (yl < 0 || yl > E.value("ownYearsLeft", 1)) continue;
        const Ask a = player_ask(w, p.id, team);
        Json curve = Json::array();
        if (a.willing)
            for (const auto& pct : E.at("offerPcts")) {
                const Offer o{a.years, static_cast<Money>(static_cast<double>(a.apy) * pct.get<double>() / 100.0), {}};
                const Likelihood l = leave_risk(w, team, p, &o);
                curve.push_back({{"offerPctOfAsk", pct}, {"apy", o.apy}, {"chance", r2(l.chance)}, {"word", l.word}});
            }
        own.push_back({{"id", p.id}, {"name", p.name()}, {"pos", p.position}, {"age", p.age}, {"yearsLeft", yl}, {"ask", a.willing ? Json(a.apy) : Json(nullptr)},
                       {"leave", lj(leave_risk(w, team, p))}, {"offers", curve}});
    }
    // other teams' players in the last year of their deals, best read first
    std::vector<std::pair<double, const Player*>> others;
    for (const auto& p : w.st.players)
        if (!p.teamId.empty() && p.teamId != team && p.status == Status::Roster && years_left(w, p) == 0) others.push_back({believed(w, team, p).overall, &p});
    std::sort(others.begin(), others.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second->id < b.second->id; });
    std::map<std::string, std::pair<std::map<std::string, double>, double>> ctx;
    for (std::size_t i = 0; i < others.size() && static_cast<int>(i) < E.value("marketTop", 60); ++i) {
        const Player& p = *others[i].second;
        if (!ctx.count(p.teamId)) ctx[p.teamId] = {snap_shares(w, p.teamId), committed_share(w, p.teamId)};
        market.push_back({{"id", p.id}, {"name", p.name()}, {"team", p.teamId}, {"pos", p.position}, {"age", p.age}, {"overallRead", std::lround(others[i].first)},
                          {"market", lj(market_chance_with(w, team, p, ctx[p.teamId].first, ctx[p.teamId].second))}});
    }
    // underclassmen before the declare date (the draft board)
    for (const auto& [id, rank] : declare_ranks(w)) {
        if (rank > E.value("declareTop", 200)) continue;
        if (const Player* p = w.player(id)) declare.push_back({{"id", id}, {"name", p->name()}, {"pos", p->position}, {"publicRank", rank}, {"declare", lj(will_declare(w, team, *p, rank))}});
    }
    std::sort(declare.begin(), declare.end(), [](const Json& a, const Json& b) { return a.at("publicRank").get<int>() < b.at("publicRank").get<int>(); });
    return Json{{"team", team}, {"own", own}, {"market", market}, {"declare", declare}};
}

} // namespace fmgmt
