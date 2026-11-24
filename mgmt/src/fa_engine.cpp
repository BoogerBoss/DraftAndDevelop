// #40 A5 free-agency engine pieces. See fa_engine.h.
#include "footballmgmt/fa_engine.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/audit.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {
const Json& EN(const World& w) { return w.faData.at("engine"); }
int trait_of(const World& w, const Player& p, const char* key) { return p.personality[static_cast<std::size_t>(w.pd.trait(key))]; }
double unit(const std::string& key) { return static_cast<double>(Rng::hash(key) % 10000) / 10000.0; }

// His pull toward a team without the money: preferences, reputation, coaching, opportunity (the offer at his ask).
double interest_in(const World& w, const std::string& team, const Player& p)
{
    const Ask a = player_ask(w, p.id, team);
    if (a.apy <= 0) return 0;
    FaOffer o;
    o.team = team;
    o.playerId = p.id;
    o.years = a.years;
    o.apy = a.apy;
    return offer_pull(w, o);
}
} // namespace

double verbal_fall_through_chance(const World& w, const FaOffer& v)
{
    const Json& E = EN(w).at("verbal");
    const Player* p = w.player(v.playerId);
    if (!p) return 0;
    const double mine = offer_pull(w, v);
    double rival = 0;
    for (const auto& o : w.faOffers)
        if (o.playerId == v.playerId && o.team != v.team) rival = std::max(rival, offer_pull(w, o));
    const double gap = mine > 0 ? std::max(0.0, rival / mine - 1.0) : 0.0;
    double c = E.value("base", 0.02) + E.value("perGap", 0.6) * gap;
    c -= E.value("perLoyalty", 0.004) * (trait_of(w, *p, "loyalty") - 10) + E.value("perProfessionalism", 0.004) * (trait_of(w, *p, "professionalism") - 10);
    const std::string style = agent_style(w, p->id);
    c += style == "tough" ? E.value("toughAgent", 0.03) : style == "quick" ? -E.value("quickAgent", 0.01) : 0.0;
    c -= E.value("perHonesty", 0.04) * (agent_honesty(w, p->id) - 0.5); // #42 A4: an honest agent honours a verbal
    return std::clamp(c, 0.0, E.value("max", 0.6));
}

std::string break_verbal(World& w, const std::string& team, const std::string& id)
{
    bool found = false;
    for (auto& o : w.faOffers)
        if (o.playerId == id && o.team == team && o.verbal) {
            o.verbal = false;
            found = true;
        }
    if (!found) return "no verbal agreement with him";
    rep_event(w, team, "breaks_verbals");
    agent_event(w, id, team, "verbal_broken"); // #42 A2
    w.log_tx(team, "verbal_broken", id, "broke a verbal agreement");
    return "";
}

std::vector<Considering> teams_considering(const World& w, const std::string& viewer, const std::string& id)
{
    std::vector<std::pair<double, std::string>> offers;
    for (const auto& o : w.faOffers)
        if (o.playerId == id) offers.push_back({offer_pull(w, o), o.team});
    std::stable_sort(offers.begin(), offers.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<Considering> out;
    if (offers.empty()) return out;
    // how many you see: his agent's openness (style and your relationship) and your scouts' knowledge of him
    const std::string style = agent_style(w, id);
    int shown = EN(w).at("considering").value("base", 1) + agent_relationship(w, id, viewer) + (style == "quick" ? 1 : style == "tough" ? -1 : 0);
    // #42 A4: what the agent chooses to tell: an honest agent tells more; a loose one talks up interest that isn't there
    const double honesty = agent_honesty(w, id);
    if (honesty >= 0.7) ++shown;
    if (w.teams.count(viewer))
        if (const Player* p = w.player(id); p && believed(w, viewer, *p).overallSd < EN(w).at("considering").value("knownSd", 3.0)) ++shown;
    const double top = offers.front().first;
    for (std::size_t i = 0; i < offers.size(); ++i) {
        const bool mine = offers[i].second == viewer;
        if (!mine && static_cast<int>(out.size()) >= std::max(0, shown)) continue;
        const double rel = top > 0 ? offers[i].first / top : 0;
        out.push_back({offers[i].second, i == 0 ? "leading" : rel >= EN(w).at("considering").value("mixFrom", 0.95) ? "in the mix" : "outside chance"});
    }
    if (honesty <= 0.35 && w.teams.count(viewer)) // an inflated list: a team with a need that hasn't bid, "in the mix"
        if (const Player* p = w.player(id))
            for (const auto& t : w.L.teams) {
                if (t.id == viewer || std::any_of(out.begin(), out.end(), [&](const Considering& c) { return c.team == t.id; })) continue;
                if (need_level(w, t.id, p->group) > 0) { out.push_back({t.id, "in the mix"}); break; }
            }
    return out;
}

std::string invite_visit(World& w, const std::string& team, const std::string& id)
{
    const Player* p = w.player(id);
    if (!p || p->status != Status::FreeAgent) return "not a free agent";
    if (!w.teams.count(team)) return "unknown team";
    if (visited(w, team, id)) return "he has already visited";
    auto& cnt = w.faVisitCount[team];
    if (cnt.first != w.today) cnt = {w.today, 0};
    if (cnt.second >= EN(w).at("visits").value("perDay", 3)) return "no more visits today (the calendar is full)";
    ++cnt.second;
    // will he come? close to a deal elsewhere, a poor fit, a bad relationship with his agent; stars decline more
    const Json& V = EN(w).at("visits");
    double best = 0;
    for (const auto& o : w.faOffers)
        if (o.playerId == id && o.team != team) best = std::max(best, offer_pull(w, o));
    const double interest = interest_in(w, team, *p);
    double decline = V.value("base", 0.1) + (best >= V.value("closeElsewhere", 0.97) ? V.value("closeAdd", 0.4) : 0.0) +
                     std::max(0.0, V.value("fitFrom", 1.0) - interest) * V.value("perPoorFit", 1.5) - V.value("perRelationship", 0.1) * agent_relationship(w, id, team) +
                     (p->overall >= V.value("starFrom", 85) ? V.value("starAdd", 0.2) : 0.0);
    decline = std::clamp(decline, 0.0, 0.95);
    if (unit("visit/" + team + "/" + id + "/" + std::to_string(w.today)) < decline) {
        w.log_tx(team, "visit_declined", id, "declined a visit");
        return "he declined the visit";
    }
    w.faVisits[id].insert(team);
    scouting_fa_talk(w, team, id); // a visit tells the team what matters to him (#36)
    w.log_tx(team, "visit", id, "visited");
    return "";
}

bool visited(const World& w, const std::string& team, const std::string& id)
{
    auto it = w.faVisits.find(id);
    return it != w.faVisits.end() && it->second.count(team);
}

double signing_reasons_factor(const World& w, const std::string& team, const Player& p)
{
    if (!w.teams.count(team)) return 1.0;
    const Json& S = EN(w).at("reasons");
    // the type of player: undrafted / young, veteran, or in between
    const bool young = p.yearsPro <= S.value("youngYearsPro", 1) || p.age <= S.value("youngAge", 23);
    const bool vet = p.age >= S.value("veteranAge", 29);
    const double wOpp = young ? S.value("youngOpportunity", 0.12) : vet ? S.value("vetRole", 0.06) : S.value("midOpportunity", 0.08);
    const double wDev = young ? S.value("youngDevelopment", 0.08) : vet ? S.value("vetDevelopment", 0.01) : S.value("midDevelopment", 0.04);
    // opportunity: his projected role on that team's chart (starter 1, first backup 0.5, else 0)
    const double role = trade_role_scale(w, team, p);
    const Json& R = w.tradeData.at("roleScale");
    const double starter = R.at("starter").get<double>(), backup = R.at("firstBackup").get<double>();
    const double opp = role >= starter - 1e-9 ? 1.0 : role >= backup - 1e-9 ? 0.5 : 0.0;
    // coaching: his position coaches' teaching (else the head coach's), 1-20
    double coach = 0;
    int n = 0;
    for (const auto& d : duty_defs(w))
        if (d.group == p.group)
            for (const Staff* s : duty_holders(w, team, d.id)) {
                coach += (effective_rating(w, *s, "co_technical") + effective_rating(w, *s, "co_mental") + effective_rating(w, *s, "co_physical")) / 3.0;
                ++n;
            }
    if (n == 0)
        for (const auto& s : w.st.staff)
            if (s.teamId == team && s.role == "Head coach") {
                coach = (effective_rating(w, s, "co_technical") + effective_rating(w, s, "co_mental") + effective_rating(w, s, "co_physical")) / 3.0;
                n = 1;
            }
    const double dev = n ? (coach / n - 10.0) / 10.0 : 0.0;
    double f = 1.0 + wOpp * (opp - 0.5) + wDev * dev;
    if (visited(w, team, p.id)) f *= 1.0 + EN(w).at("visits").value("boost", 0.03);
    return f;
}

int comp_round_for(const World& w, const std::string& id, long long apy, int season)
{
    const auto& d = w.draftData;
    if (apy < static_cast<long long>(d.compMinApyShare * static_cast<double>(league_cap(w, season)))) return 0;
    std::vector<long long> apys;
    static struct { int day = -1; std::uint64_t serial = 0; std::size_t n = 0; std::vector<long long> v; } cache;
    if (cache.day != w.today || cache.serial != w.serial || cache.n != w.contracts.size()) {
        cache.day = w.today;
        cache.serial = w.serial;
        cache.n = w.contracts.size();
        cache.v.clear();
        for (const auto& [cid, c] : w.contracts)
            if (c.kind != "practice_squad") cache.v.push_back(c.apy());
        std::sort(cache.v.begin(), cache.v.end());
    }
    const auto& v = cache.v;
    double value = v.empty() ? 0.0 : static_cast<double>(std::upper_bound(v.begin(), v.end(), apy) - v.begin()) / static_cast<double>(v.size());
    if (auto f = w.files.find(id); f != w.files.end())
        if (const SeasonLine* l = f->second.line_of(season)) {
            if (l->snaps / std::max(1.0, static_cast<double>(w.rules.leagueAndCap.seasonGames)) >= 0.5) value += d.compSnapBonus;
            if (l->proBowl) value += d.compProBowlBonus;
        }
    value = std::min(1.0, value);
    for (const auto& [min, r] : d.compRounds)
        if (value >= min) return r;
    return d.compLastRound;
}

std::vector<CompProjection> projected_comp_picks(const World& w, const std::string& team)
{
    const int faSeason = cap_season(w) - 1;
    std::vector<CompProjection> losses;
    std::vector<int> gains;
    for (const auto& r : w.cfa) {
        if (r.season != faSeason) continue;
        if (r.fromTeam == team)
            if (const int rd = comp_round_for(w, r.playerId, r.apy, faSeason); rd > 0) losses.push_back({r.playerId, rd, false});
        if (r.toTeam == team)
            if (const int rd = comp_round_for(w, r.playerId, r.apy, faSeason); rd > 0) gains.push_back(rd);
    }
    std::stable_sort(losses.begin(), losses.end(), [](const CompProjection& a, const CompProjection& b) { return a.round < b.round; });
    std::sort(gains.begin(), gains.end());
    for (int g : gains)
        for (auto& l : losses)
            if (!l.cancelled && l.round >= g) { l.cancelled = true; break; }
    int n = 0;
    for (auto& l : losses)
        if (!l.cancelled && ++n > w.draftData.compMaxPerTeam) l.cancelled = true;
    return losses;
}

int comp_pick_cost(const World& w, const std::string& team, const std::string& id, long long apy)
{
    const Player* p = w.player(id);
    if (!p || !w.files.count(id)) return 0;
    // a compensatory free agent: his contract expired with another team this league year
    const std::string from = w.files.at(id).lastTeam;
    if (from.empty() || from == team || p->status != Status::FreeAgent) return 0;
    const int rd = comp_round_for(w, id, apy, cap_season(w) - 1);
    if (rd == 0) return 0;
    for (const auto& l : projected_comp_picks(w, team))
        if (!l.cancelled && l.round >= rd) return l.round; // the pick it would cancel
    return 0;
}

double comp_pick_points(const World& w, int round)
{
    const Json& P = EN(w).at("compPickPoints"); // rounds 3..7
    const int i = round - 3;
    if (round <= 0 || i < 0 || i >= static_cast<int>(P.size())) return 0.0;
    return P.at(static_cast<std::size_t>(i)).get<double>();
}

std::vector<FitMark> fit_marks(const World& w, const std::string& team, const std::string& id)
{
    std::vector<FitMark> out;
    const Player* p = w.player(id);
    if (!p || !w.teams.count(team)) return out;
    const Json& M = w.structureData.at("fitMarks");
    const auto believed = believed_preferences(w, team, id); // your staff's read of what matters to him
    for (const auto& pr : p->preferences) {
        auto b = believed.find(pr.key);
        const int imp = b == believed.end() ? pr.importance : b->second;
        if (imp < M.value("mattersFrom", 12)) continue;
        const double fit = preference_fit(w, team, *p, pr.key, pr.direction);
        const char* mark = fit >= M.value("great", 0.6) ? "++" : fit >= M.value("good", 0.2) ? "+" : fit > -M.value("good", 0.2) ? "·" : fit > -M.value("great", 0.6) ? "-" : "--";
        const char* word = std::string(mark) == "++" ? "great fit" : std::string(mark) == "+" ? "good fit" : std::string(mark) == "·" ? "neutral" : std::string(mark) == "-" ? "poor fit" : "bad fit";
        out.push_back({pr.key, mark, word, imp});
    }
    std::stable_sort(out.begin(), out.end(), [](const FitMark& a, const FitMark& b) { return a.importance > b.importance; });
    return out;
}

std::string overall_fit(const World& w, const std::string& team, const std::string& id)
{
    const auto marks = fit_marks(w, team, id);
    if (marks.empty()) return "Neutral";
    double sum = 0, wsum = 0;
    for (const auto& m : marks) {
        const double v = m.mark == "++" ? 2 : m.mark == "+" ? 1 : m.mark == "·" ? 0 : m.mark == "-" ? -1 : -2;
        sum += v * m.importance;
        wsum += m.importance;
    }
    const double x = sum / wsum;
    return x >= 1.2 ? "Great fit" : x >= 0.4 ? "Good fit" : x > -0.4 ? "Neutral" : x > -1.2 ? "Poor fit" : "Bad fit";
}

std::string interest_word(const World& w, const std::string& team, const std::string& id)
{
    const Player* p = w.player(id);
    if (!p) return "";
    const double interest = interest_in(w, team, *p);
    // fogged: your staff's read, clearer with agents you get on with
    const Json& I = EN(w).at("interest");
    const double fog = I.value("fog", 0.08) * (1.0 - 0.25 * (agent_relationship(w, id, team) + 2)) * (unit("interest/" + team + "/" + id + "/" + std::to_string(cap_season(w))) * 2 - 1);
    const double x = interest + fog;
    if (x >= I.value("open", 1.04)) return "Open to you";
    if (x >= I.value("interested", 0.98)) return "Interested";
    if (x >= I.value("unsure", 0.92)) return "Unsure";
    return "Unlikely";
}

} // namespace fmgmt
