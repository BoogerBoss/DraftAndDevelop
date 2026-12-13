#include "footballmgmt/agency.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/news.h"
#include "footballmgmt/av_soak.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/contract_bets.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/trade_tools.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/valuation.h"
#include "footballmgmt/scoutjobs.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/health.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/roster.h"
#include <optional>
#include <utility>

namespace fmgmt {

namespace {

const Json& F(const World& w) { return w.faData; }

double interp(const Json& pts, double x)
{
    double px = pts[0][0], py = pts[0][1];
    if (x <= px) return py;
    for (std::size_t i = 1; i < pts.size(); ++i) {
        const double nx = pts[i][0], ny = pts[i][1];
        if (x <= nx) return py + (ny - py) * (x - px) / (nx - px);
        px = nx;
        py = ny;
    }
    return py;
}

int fa_day(const World& w) { return w.today - w.year.start; }

Money outstanding(const World& w, const std::string& team)
{
    Money m = 0;
    for (const auto& o : w.faOffers)
        if (o.team == team) m += o.apy;
    return m;
}

void drop_offers(World& w, const std::string& playerId)
{
    w.faOffers.erase(std::remove_if(w.faOffers.begin(), w.faOffers.end(), [&](const FaOffer& o) { return o.playerId == playerId; }), w.faOffers.end());
}

std::string sign_offer(World& w, const FaOffer& o, const std::string& how)
{
    Player* p = w.player(o.playerId);
    if (!p || p->status != Status::FreeAgent) return "not a free agent";
    if (const int until = agent_notice_until(w, o.playerId); until >= 0) return "changing agents: he can't sign until " + date_label(until); // #65 A2
    const ContractTerms t = shape_terms(w, *p, o.apy, o.years, o.shape, o.voidYears); // #45 A1: the offer's shape
    Contract c = build_contract(w, *p, o.team, "veteran", cap_season(w), t);
    add_terms(w, *p, c, o.escalator, o.role); // #45 A4 / A6
    c.noTrade = wants_no_trade(w, *p);       // #40 A10
    w.pendingContract = c;
    const std::string err = sign_player(w, o.team, o.playerId, Status::Roster, "sign");
    if (!err.empty()) return err;
    std::vector<std::string> considering;
    for (const auto& x : w.faOffers)
        if (x.playerId == o.playerId && x.team != o.team) considering.push_back(x.team);
    w.faLog.push_back({w.today, o.playerId, o.team, o.apy, o.years, how, considering, p->overall, p->age, p->group == "ST" ? p->position : p->group});
    if (w.faMarketSeason == cap_season(w)) w.faSpent[o.team] += o.apy; // AV4: the team's free-agency spend this league year
    w.faAsk.erase(o.playerId);
    w.faAskTrend.erase(o.playerId);
    drop_offers(w, o.playerId);
    return "";
}

// AV7 (#10 section 1): the team's need at a group from its weekly audit; a need filled this week is closed
int need_gap(const World& w, const std::string& team, const std::string& group)
{
    if (!need_open(w, team, group)) return 0;
    return static_cast<int>(std::ceil(need_level(w, team, group) - 1e-9));
}

double worst_starter(const World& w, const std::string& team, const std::string& group)
{
    std::vector<double> v;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (p->group == group) v.push_back(w.value(*p, team));
    std::sort(v.rbegin(), v.rend());
    const int n = w.gen.starters.count(group) ? w.gen.starters.at(group) : 1;
    return v.size() >= static_cast<std::size_t>(n) ? v[static_cast<std::size_t>(n - 1)] : 0.0;
}

// AI teams make offers (also used in the negotiating window for pending free agents).
void ai_offers(World& w, const std::vector<std::string>& pool, bool window)
{
    const int s = cap_season(w) + (window ? 1 : 0);
    Rng r = w.rng(window ? "fa-window" : "fa-offers");
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams) teams.push_back(t.id);
    r.shuffle(teams);
    const Money reserve = static_cast<Money>(F(w).at("reserveShare").get<double>() * static_cast<double>(league_cap(w, s)));
    for (const auto& team : teams) {
        const Philosophy& ph = w.teams.at(team).philosophy;
        const Json& OS = F(w).at("offerShare");
        double share = OS.at("base").get<double>() + OS.at("perSpenderPoint").get<double>() * ph.get("fa_spender");
        // a team sitting on a lot of room (rollover) bids up to roomBoost more (the real market heats up the same way)
        if (const double cap = static_cast<double>(league_cap(w, s)); cap > 0 && !window) {
            const double rs = static_cast<double>(cap_room(w, team, s)) / cap;
            share += OS.value("roomBoost", 0.0) * std::clamp((rs - OS.value("roomFrom", 0.1)) / std::max(1e-6, OS.value("roomTo", 0.3) - OS.value("roomFrom", 0.1)), 0.0, 1.0);
        }
        // the players worth chasing: starters / top backups at its thin positions, by value per dollar against its
        // needs (AV4, #9 section 7.6); star appetite from the aggressive and win-now scales
        const Json& B = F(w).at("budget");
        const double appetite = B.value("starAppetite", 0.5) * ((ph.get("aggressive") + ph.get("win_now")) / 2.0 - 10.0) / 10.0;
        std::vector<std::pair<double, std::string>> targets;
        std::map<std::string, double> worstMemo; // the list is built before any offer: its weakest starter at a group is fixed
        std::optional<SnapSharesHold> listHold(std::in_place, w); // building the list moves no one: rosters once
        for (const auto& id : pool) {
            const Player* p = w.player(id);
            if (!p || p->age > 33) continue;
            const double v = w.value(*p, team);
            auto wm = worstMemo.find(p->group);
            if (wm == worstMemo.end()) wm = worstMemo.emplace(p->group, worst_starter(w, team, p->group)).first;
            const double gain = v - wm->second;
            if (gain <= 0 && need_gap(w, team, p->group) <= 0) continue;
            if (p->age >= F(w).at("late").value("starterOnlyAge", 31) && gain < F(w).at("late").value("starterGain", 0.0)) continue; // a depth veteran waits for the late market (#184)
            const double perM = player_value(w, team, *p).value / std::max(0.5, static_cast<double>(market_apy(w, *p, s)) / 1e6);
            const double need = 1.0 + B.value("needWeight", 0.5) * std::max(0, need_gap(w, team, p->group)) + (gain > 0 ? B.value("starterWeight", 0.5) : 0.0);
            const double star = fa_tier(w, *p) == "star" ? 1.0 + appetite : 1.0;
            // #42 A4: a player his agent shopped to this team in the last week gets a look
            bool shopped = false;
            for (auto sit = w.shopping.rbegin(); sit != w.shopping.rend() && sit->day >= w.today - 7; ++sit)
                if (sit->team == team && sit->playerId == id) { shopped = true; break; }
            targets.push_back({perM * need * star * (shopped ? w.dir.cached("contracts/agents.json").at("shopping").value("targetBoost", 1.15) : 1.0), id});
        }
        listHold.reset();
        std::sort(targets.rbegin(), targets.rend());
        if (static_cast<int>(targets.size()) > F(w).at("targetsPerTeam").get<int>()) targets.resize(static_cast<std::size_t>(F(w).at("targetsPerTeam").get<int>()));
        int made = 0;
        for (const auto& [score, id] : targets) {
            if (made >= F(w).at("offersPerTeamPerDay").get<int>()) break;
            const Player* p = w.player(id);
            if (window && p->teamId == team) continue;
            if (w.faOfferHold && w.faOfferHold(w, team, id)) continue; // ui-prototype: the human's own team (others still bid)
            const Money market = static_cast<Money>(static_cast<double>(market_apy(w, *p, s)) * fa_market_factor(w, *p));
            // already offering? raise when another team is bidding too
            FaOffer* mine = nullptr;
            int rivals = 0;
            for (auto& o : w.faOffers)
                if (o.playerId == id) {
                    if (o.team == team) mine = &o;
                    else ++rivals;
                }
            Money apy = static_cast<Money>(static_cast<double>(market) * share * gm_price_factor(w, team, p->group)); // #44 A2
            if (mine) {
                if (rivals == 0) continue;
                apy = std::min(static_cast<Money>(static_cast<double>(market) * F(w).at("ceiling").get<double>()),
                               static_cast<Money>(static_cast<double>(mine->apy) * (1.0 + F(w).at("raisePerDay").get<double>())));
                if (apy <= mine->apy) continue;
            }
            const Money room = window ? league_cap(w, s) - team_cap_used(w, team, s) : cap_room(w, team, s);
            if (apy > room - reserve - outstanding(w, team) + (mine ? mine->apy : 0)) continue;
            // the yearly budget (AV4): what it has signed plus what it has offered stays inside it
            if (auto b = w.faBudget.find(team); b != w.faBudget.end() && w.faMarketSeason == s)
                if (w.faSpent[team] + outstanding(w, team) - (mine ? mine->apy : 0) + apy > b->second) continue;
            const ContractTerms t = market_terms(w, *p, apy);
            // #40 A7: signing a compensatory free agent cancels a projected comp pick; worth it only if he's worth more
            if (!mine)
                if (const int lost = comp_pick_cost(w, team, id, apy); lost > 0 && w.value(*p, team) - worst_starter(w, team, p->group) < comp_pick_points(w, lost)) continue;
            if (mine) { mine->apy = apy; mine->day = w.today; }
            else {
                // #40 A5: an AI team invites its targets for a visit in the first days (they may decline)
                if (fa_day(w) >= 0 && fa_day(w) <= w.faData.at("engine").at("visits").value("aiDays", 3) && !visited(w, team, id)) invite_visit(w, team, id);
                // #45 A7: the AI's structure (shape, void years, length, a bet, a role term for a playing-time player)
                const AiStructure ai = ai_structure(w, team, *p, apy, t.years);
                int ptDir = 1;
                const std::string role = preference_importance(*p, "playing_time", &ptDir) >= w.negotiationData.at("talks").at("ai").value("roleTermFrom", 14) ? team_role_term(w, *p, team) : "";
                w.faOffers.push_back({team, id, ai.years, apy, w.today, false, false, ai.shape, ai.voidYears, ai.escalator, role});
                scouting_fa_talk(w, team, id); // #36: free-agent talks tell you what matters to him
                add_rumour(w, team, id, "fa_interest", 0.5, w.L.team(team).fullName + " interested in " + p->position + " " + p->name()); // AV8
            }
            ++made;
        }
    }
}

} // namespace

namespace {

std::string market_key(const Player& p)
{
    if (p.group == "ST") return p.position;
    if (p.group == "OL") return p.position == "LT" || p.position == "RT" ? "OT" : "IOL";
    return p.group;
}

int starters_at(const World& w, const std::string& key)
{
    const Json& M = F(w).at("market");
    if (M.contains("starters") && M.at("starters").contains(key)) return M.at("starters").at(key).get<int>();
    auto it = w.gen.starters.find(key);
    return it == w.gen.starters.end() ? 1 : it->second;
}

double interp_spender(const Json& pts, double x)
{
    // pts: [[scale, share], ...]
    std::vector<std::pair<double, double>> v;
    for (const auto& r : pts) v.push_back({r[0].get<double>(), r[1].get<double>()});
    std::sort(v.begin(), v.end());
    if (x <= v.front().first) return v.front().second;
    for (std::size_t i = 1; i < v.size(); ++i)
        if (x <= v[i].first) return v[i - 1].second + (x - v[i - 1].first) / (v[i].first - v[i - 1].first) * (v[i].second - v[i - 1].second);
    return v.back().second;
}

// The day's end: every unsigned free agent's ask moves (falls with no serious offer, more slowly with serious offers
// below it; rises with each extra serious bidder, up to maxRise x his opening ask).
void fa_move_asks(World& w)
{
    const Json& A = F(w).at("ask");
    const int s = cap_season(w);
    std::map<std::string, std::vector<const FaOffer*>> by;
    for (const auto& o : w.faOffers) by[o.playerId].push_back(&o);
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent || !w.files.count(p.id) || w.files.at(p.id).seasons.empty()) continue;
        const double ref = static_cast<double>(market_apy(w, p, s)) * fa_ask_factor(w, p);
        int serious = 0;
        if (auto it = by.find(p.id); it != by.end())
            for (const FaOffer* o : it->second) serious += static_cast<double>(o->apy) >= A.value("seriousShare", 0.9) * ref;
        double& f = w.faAsk.try_emplace(p.id, 1.0).first->second;
        if (serious == 0) { f *= 1.0 - A.value("fallNoOffer", 0.02); w.faAskTrend[p.id] = -1; }
        else if (serious == 1) { f *= 1.0 - A.value("fallBelow", 0.01); w.faAskTrend[p.id] = 0; }
        else { f = std::min(A.value("maxRise", 1.25), f * (1.0 + A.value("risePerBidder", 0.03) * (serious - 1))); w.faAskTrend[p.id] = 1; }
        f = std::max(f, A.value("floor", 0.05));
    }
}

} // namespace

std::string fa_tier(const World& w, const Player& p)
{
    const Json& M = F(w).at("market");
    return p.overall >= M.value("starFrom", 80) ? "star" : p.overall >= M.value("starterFrom", 70) ? "starter" : "depth";
}

double fa_market_factor(const World& w, const Player& p)
{
    if (w.faMarket.empty()) return 1.0;
    auto it = w.faMarket.find(market_key(p) + "|" + fa_tier(w, p));
    return it == w.faMarket.end() ? 1.0 : it->second;
}

double fa_ask_factor(const World& w, const Player& p)
{
    if (p.status != Status::FreeAgent) return 1.0;
    auto it = w.faAsk.find(p.id);
    // #42 A1: his agent's read of his price (a weak negotiator over- or under-asks)
    return fa_market_factor(w, p) * (it == w.faAsk.end() ? 1.0 : it->second) * agent_price_read(w, p.id);
}

void fa_market_prepass(World& w)
{
    const Json& M = F(w).at("market");
    const int s = cap_season(w) + 1; // the league year the market is for
    w.faMarket.clear();
    w.faAsk.clear();
    w.faAskTrend.clear();
    w.faBudget.clear();
    w.faSpent.clear();
    w.faMarketSeason = s;
    const Money cap = league_cap(w, s);
    // supply: free agents and pending unrestricted free agents, by position and tier
    std::map<std::string, double> supply, demand;
    for (const auto& p : w.st.players) {
        bool on = p.status == Status::FreeAgent && w.files.count(p.id) && !w.files.at(p.id).seasons.empty();
        if (!on)
            if (auto c = w.contracts.find(p.id); c != w.contracts.end() && c->second.last_real_season() == s - 1 && c->second.kind != "practice_squad" && c->second.kind != "franchise" && c->second.kind != "transition" && free_agent_class(w, p.id) == "ufa")
                on = true;
        if (on) supply[market_key(p) + "|" + fa_tier(w, p)] += 1.0;
    }
    // demand: teams whose projected chart next season has a hole at the tier there and that can afford it
    const Json& price = M.at("tierPrice");
    for (const auto& t : w.L.teams) {
        const Philosophy& ph = w.teams.at(t.id).philosophy;
        const double weight = ph.get("fa_spender") / 10.0;
        const Money room = next_cap_budget(w, t.id) - team_cap_used(w, t.id, s);
        const ProjectedDepth d = project_depth(w, t.id, M.value("minKeep", 0.5));
        const std::size_t k = std::min<std::size_t>(d.seasons.size() - 1, static_cast<std::size_t>(std::max(0, s - horizon_first_season(w))));
        std::map<std::string, std::vector<double>> held; // market key -> projected overalls
        for (const auto& [g, slots] : d.seasons[k])
            for (const auto& sl : slots)
                if (const Player* p = w.player(sl.playerId)) held[market_key(*p)].push_back(sl.overall);
        for (const char* tier : {"star", "starter", "depth"}) {
            const double floor = std::string(tier) == "star" ? M.value("starFrom", 80) : std::string(tier) == "starter" ? M.value("starterFrom", 70) : 0.0;
            if (static_cast<double>(room) < price.value(tier, 0.01) * static_cast<double>(cap)) continue;
            for (const auto& [key, n] : supply) {
                if (key.substr(key.find('|') + 1) != tier) continue;
                const std::string pos = key.substr(0, key.find('|'));
                int have = 0;
                for (double o : held[pos]) have += o >= floor;
                const int need = std::string(tier) == "depth" ? starters_at(w, pos) * 2 : starters_at(w, pos);
                if (have < need) demand[key] += weight * std::min(need - have, M.value("maxPerTeam", 2));
            }
        }
        // the yearly budget: a share of its room by the spend scale (thrifty ~20 %, middle ~50 %, big spender ~85 %),
        // varying a little year to year
        const Json& B = F(w).at("budget");
        const double u = static_cast<double>(Rng::hash("fa-budget/" + t.id + "/" + std::to_string(s)) % 10000) / 10000.0 - 0.5;
        const double share = std::clamp(interp_spender(B.at("share"), ph.get("fa_spender")) * (1.0 + 2.0 * u * B.value("yearlyVary", 0.15)), 0.05, 1.0);
        w.faBudget[t.id] = std::max<Money>(0, static_cast<Money>(share * static_cast<double>(std::max<Money>(0, room))));
    }
    for (const auto& [key, n] : supply) {
        const double dem = demand.count(key) ? demand.at(key) : 0.0;
        w.faMarket[key] = std::clamp(std::pow(std::max(dem, M.value("minDemand", 0.25)) / std::max(n, 0.5), M.value("exponent", 0.25)), M.value("min", 0.8), M.value("max", 1.2));
    }
}


double offer_pull(const World& w, const FaOffer& o)
{
    const Ask a = player_ask(w, o.playerId, o.team);
    if (a.apy <= 0) return 0;
    // #45 A2: he ranks offers by his value of each (the money at his value of its structure), then his preferences
    const Player* pl = w.player(o.playerId);
    const double factor = pl ? offer_value_factor(w, o.team, *pl, Offer{o.years, o.apy, {}, o.shape, o.voidYears, o.escalator, o.role}) : 1.0;
    // #40 A8: coaching quality and the depth chart's opportunity by the type of player; a visit's boost
    const double reasons = (pl ? signing_reasons_factor(w, o.team, *pl) : 1.0) * relation_interest(w, o.playerId, o.team); // #5 A6
    return static_cast<double>(o.apy) * factor * reasons / static_cast<double>(a.apy) * (1.0 + agent_steer(w, o.playerId, o.team) + rep_effect(w, o.team, "faInterest") + trait_add(w, o.team, "faPull") + facility_effect(w, o.team, "amenities") + (w.player(o.playerId) ? identity_fa_pull(w, o.team, *w.player(o.playerId)) : 0.0) +
                                                    (pl ? (pl->age >= 28 ? facility_value(w, o.team, "familyPull") : 0.0) + facility_value(w, o.team, "farPull") * preference_importance(*pl, "hometown") / 20.0 : 0.0)); // #78
}

std::string make_fa_offer(World& w, const std::string& team, const std::string& id, int years, Money apy)
{
    const Player* p = w.player(id);
    if (!p || p->status != Status::FreeAgent) return id + " is not a free agent";
    if (!w.teams.count(team)) return "unknown team";
    if (apy > cap_room(w, team, cap_season(w)) - outstanding(w, team)) return team + " lacks the cap room for that offer";
    drop_offers(w, id); // (keeps it simple: one live offer per player from this call)
    w.faOffers.push_back({team, id, years, apy, w.today, false, false});
    scouting_fa_talk(w, team, id); // #36: free-agent talks tell you what matters to him
    return "";
}

// #40 A3: the value (points) of the draft pick a tender brings back when he leaves on an offer sheet.
double tender_pick_points(const World& w, const std::string& tenderKind, int draftRound)
{
    const Json& J = w.valuationData.at("expiring").at("tenderPickPoints");
    if (tenderKind == "first_round") return J.at(0).get<double>();
    if (tenderKind == "second_round") return J.at(1).get<double>();
    if (tenderKind == "original_round" && draftRound >= 1 && draftRound <= static_cast<int>(J.size())) return J.at(static_cast<std::size_t>(draftRound - 1)).get<double>();
    return 0.0;
}

void fa_negotiating_window(World& w)
{
    const int s = cap_season(w);
    fa_market_prepass(w); // AV4: the market's M by position and tier, and each AI team's budget, for the new league year
    // RFA / ERFA tenders before anyone else may talk to them
    fa_tenders(w);
    // pending unrestricted free agents: offers and verbal agreements
    std::vector<std::string> pool;
    for (const auto& [id, c] : w.contracts)
        if (c.last_real_season() == s && c.kind != "practice_squad" && free_agent_class(w, id) == "ufa") pool.push_back(id);
    fa_negotiating_window_offers(w, pool);
}

void fa_tenders(World& w, const std::string& only)
{
    const int s = cap_season(w);
    for (auto& [id, c] : w.contracts) {
        if (!only.empty() && c.teamId != only) continue;
        if (c.last_real_season() != s || c.kind == "practice_squad" || c.kind == "franchise" || c.kind == "transition") continue;
        Player* p = w.player(id);
        if (!p) continue;
        const std::string cls = free_agent_class(w, id);
        if (cls == "ufa") continue;
        // #40 A3: tenders by price (the cap planner's price of a year at the tender amount), the most protective level
        // that still prices within tenderMargin; the expiring-contracts decision rules ("let walk": none; "tender": at
        // least the cheapest)
        const std::string decided = expiring_decision(w, c.teamId, id);
        if (decided == "let walk" || decided == "re-sign") continue;
        if (decided.empty() && staff_hold(w, c.teamId, "tenders")) continue; // the staff pop-up (Rob 2026-12-12): left alone, not tendered
        const double margin = w.valuationData.at("expiring").value("tenderMargin", 2.0);
        std::string kind;
        if (cls == "erfa") {
            if (decided == "tender" || price_deal(w, c.teamId, *p, tender_amount(w, id, "erfa"), 1, s + 1) >= -margin) kind = "erfa";
        } else {
            const int round = w.file(id).draftRound;
            for (const char* k : {"first_round", "second_round", "original_round", "right_of_first_refusal"}) {
                if ((std::string(k) == "original_round" && round == 0) || (std::string(k) == "right_of_first_refusal" && round > 0)) continue;
                if (price_deal(w, c.teamId, *p, tender_amount(w, id, k), 1, s + 1) >= -margin) { kind = k; break; }
            }
            if (kind.empty() && decided == "tender") kind = round > 0 ? "original_round" : "right_of_first_refusal";
        }
        if (kind.empty()) continue;
        const Money amt = tender_amount(w, id, kind);
        if (ContractYear* nx = c.year(s + 1)) { // a void or option year becomes the tender year (its proration stays)
            nx->isVoid = nx->option = false;
            nx->base = amt;
        } else {
            ContractYear y;
            y.season = s + 1;
            y.base = amt;
            c.years.push_back(y);
        }
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season > s + 1 && (y.isVoid || y.option) && y.proration == 0; }), c.years.end());
        ContractYear yv;
        yv.base = amt;
        c.kind = kind == "erfa" ? "erfa_tender" : "rfa_tender";
        c.vetBenefit = false; // AV5 fix: the tender year counts in full
        c.tenderKind = kind;
        w.log_tx(c.teamId, "tender", id, kind + ": $" + std::to_string(yv.base / 1000) + "K");
    }
}

void fa_negotiating_window_offers(World& w, std::vector<std::string>& pool)
{
    for (const auto& id : pool)
        if (const Player* p = w.player(id)) w.windowTeam[id] = p->teamId;
    ai_offers(w, pool, true);
    for (const auto& id : pool) {
        // the player agrees verbally to the best offer that clears the bar
        FaOffer* best = nullptr;
        double bestPull = 0;
        for (auto& o : w.faOffers)
            if (o.playerId == id && o.team != w.windowTeam[id]) {
                const double pl = offer_pull(w, o);
                if (pl > bestPull) { bestPull = pl; best = &o; }
            }
        if (best && bestPull >= F(w).at("verbalBar").get<double>()) {
            best->verbal = true;
            w.log_tx(best->team, "verbal_agreement", id, "agreed terms: $" + std::to_string(best->apy / 1000) + "K a year");
        }
    }
}

void fa_open(World& w)
{
    // MG24M reports: veterans 30+ on the market and stars (85+) who reached it, tagged or extended first
    {
        const int s = cap_season(w);
        const int minAge = w.faData.at("veteranAnchor").value("retireMinAge", 30);
        std::array<int, 3> stars{};
        for (const auto& p : w.st.players) {
            if (p.status == Status::FreeAgent && p.age >= minAge && w.files.count(p.id) && w.files.at(p.id).line_of(s - 1)) { // played last season (#184: not last year's unsigned again)
                const Money m = market_apy(w, p, s);
                w.vetFa.push_back({s, p.id, p.age, m > 0 ? static_cast<double>(veteran_anchor(w, p)) / static_cast<double>(m) : 0.0});
            }
            if (p.overall < 85) continue;
            if (p.status == Status::FreeAgent && w.files.count(p.id) && !w.files.at(p.id).seasons.empty()) {
                ++stars[0];
                w.starFaIds[s].push_back({p.id, p.age, w.today});
            }
            if (auto c = w.contracts.find(p.id); c != w.contracts.end() && (c->second.kind == "franchise" || c->second.kind == "transition")) ++stars[1];
        }
        for (const auto& t : w.log)
            if (t.day > w.today - 365 && (t.kind == "extension" || t.kind == "core_extension"))
                if (const Player* p = w.player(t.playerId); p && p->overall >= 85) ++stars[2];
        w.starFa[s] = stars;
    }
    Rng r = w.rng("fa-open");
    std::vector<FaOffer> verbals;
    for (const auto& o : w.faOffers)
        if (o.verbal) verbals.push_back(o);
    for (const auto& o : verbals) {
        if (r.chance(verbal_fall_through_chance(w, o))) { // #40 A5: the rival gap, his personality, his agent
            w.log_tx(o.team, "verbal_fell_through", o.playerId);
            for (auto& x : w.faOffers)
                if (x.playerId == o.playerId && x.team == o.team) x.verbal = false;
            continue;
        }
        if (!sign_offer(w, o, "verbal agreement").empty())
            for (auto& x : w.faOffers)
                if (x.playerId == o.playerId && x.team == o.team) x.verbal = false;
    }
    // remaining window offers stay on the table for free agency
    w.windowTeam.clear();
}

// The players with offers decide (the best offer within his flexibility of his ask signs).
void fa_decide(World& w)
{
    const double within = F(w).at("ask").value("acceptWithin", 0.03);
    std::set<std::string> withOffers;
    for (const auto& o : w.faOffers) withOffers.insert(o.playerId);
    for (const auto& id : withOffers) {
        if (agent_notice_until(w, id) >= 0) continue; // #65 A2: changing agents, he decides after the notice
        const FaOffer* best = nullptr;
        double bestPull = 0;
        for (const auto& o : w.faOffers)
            if (o.playerId == id) {
                const double pl = offer_pull(w, o);
                if (pl > bestPull) { bestPull = pl; best = &o; }
            }
        if (!best || bestPull < 1.0 - within) continue;
        const FaOffer chosen = *best;
        if (!sign_offer(w, chosen, "free agency").empty())
            w.faOffers.erase(std::remove_if(w.faOffers.begin(), w.faOffers.end(), [&](const FaOffer& o) { return o.playerId == id && o.team == chosen.team; }), w.faOffers.end());
    }
}

void fa_daily(World& w)
{
    const int day = fa_day(w);
    if (day < 0) return;
    if (day == 0 || day == 21) av_fa_day(w, day); // AV9 soak
    if (day > F(w).at("activeDays").get<int>()) {
        // AV4: unsigned veterans' asks keep falling through the late market
        if (w.today <= w.year.day_of("cutdown") + 7 * F(w).at("late").value("untilWeek", 8)) fa_move_asks(w);
        return;
    }
    std::vector<std::string> pool;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && p.age <= 34) pool.push_back(p.id);
    // #40 A5: opening day runs in hours (Continue = 1 hour): offers and decisions each hour, then the day's last round
    if (day == 0) {
        const Json& H = F(w).at("engine").at("openingHours");
        for (const auto& h : H) {
            w.hour = h.get<int>();
            ai_offers(w, pool, false);
            fa_decide(w);
            pool.erase(std::remove_if(pool.begin(), pool.end(), [&](const std::string& id) { const Player* p = w.player(id); return !p || p->status != Status::FreeAgent; }), pool.end());
        }
        w.hour = 0;
    }
    ai_offers(w, pool, false);
    // players decide at the end of the day (AV4, #9 section 7): the best offer within his flexibility of his ask signs;
    // then every unsigned free agent's ask moves
    fa_decide(w);
    fa_move_asks(w);
    // offer sheets for tendered RFAs, until the deadline
    if (w.today <= w.year.day_of("rfa_offer_deadline")) {
        Rng r = w.rng("offer-sheets");
        for (const auto& [id, c] : w.contracts) {
            if (c.kind != "rfa_tender" || c.tenderKind == "erfa") continue;
            const Player* p = w.player(id);
            if (!p || !r.chance(F(w).at("sheetChancePerDay").get<double>())) continue;
            for (const auto& t : w.L.teams) {
                if (t.id == c.teamId) continue;
                if (w.value(*p, t.id) < worst_starter(w, t.id, p->group) + F(w).at("sheetMargin").get<double>()) continue;
                const Money apy = static_cast<Money>(static_cast<double>(market_apy(w, *p, cap_season(w))) * 1.05);
                // #40 A3: worth more to this team than the sheet plus the pick it would send
                if (price_deal(w, t.id, *p, apy, 4, cap_season(w)) < tender_pick_points(w, c.tenderKind, w.files.count(id) ? w.files.at(id).draftRound : 0)) continue;
                if (offer_sheet(w, t.id, id, 4, apy).empty()) break;
            }
        }
    }
    // the old team decides on sheets after the match window
    std::vector<OfferSheet> due;
    for (const auto& sh : w.offerSheets)
        if (!sh.decided && w.today - sh.day >= w.figures.offerSheetMatchDays) due.push_back(sh);
    for (const auto& sh : due) decide_offer_sheet(w, sh, staff_hold(w, sh.oldTeam, "offer_sheets"));
}

void decide_offer_sheet(World& w, const OfferSheet& sh, bool held)
{
    const Player* p = w.player(sh.playerId);
    // #40 A3: match when keeping him at the sheet's price is worth more than the pick the sheet would bring back
    // (held: the staff pop-up, Rob 2026-12-12; left alone, not matched: he leaves, a pick back if the tender owes one)
    bool match = !held && p && price_deal(w, sh.oldTeam, *p, sh.apy, sh.years, cap_season(w)) >= -tender_pick_points(w, sh.tenderKind, w.files.count(sh.playerId) ? w.files.at(sh.playerId).draftRound : 0);
    if (match) {
        const Money cost = offer_sheet_match_cost(w, sh);
        if (cap_room(w, sh.oldTeam, cap_season(w)) < cost) ai_make_cap_room(w, sh.oldTeam, cost, false); // restructures only: not worth cutting players for
        match = cap_room(w, sh.oldTeam, cap_season(w)) >= cost;
    }
    if (!match_offer_sheet(w, sh.oldTeam, sh.playerId, match).empty() && match) match_offer_sheet(w, sh.oldTeam, sh.playerId, false);
}

void decide_offer_sheets(World& w, const std::string& team)
{
    std::vector<OfferSheet> due;
    for (const auto& sh : w.offerSheets)
        if (!sh.decided && sh.oldTeam == team && w.today - sh.day >= w.figures.offerSheetMatchDays) due.push_back(sh);
    for (const auto& sh : due) decide_offer_sheet(w, sh, false);
}

// #184 (Rob): how well a player knows a team's system, 0-1. Players have no per-scheme proficiency yet (Topic 4
// designs one); until then it comes from history: on the team a full season -> `ownYear`, joined this year ->
// `ownNew`; from outside -> `sameScheme` when his last team ran this team's scheme on his side of the ball, else
// `otherScheme`. Specialists don't learn a scheme (`noSide`).
double system_knowledge(const World& w, const Player& p, const std::string& team)
{
    const Json& K = F(w).at("late").at("knowledge");
    static const std::set<std::string> offence{"QB", "RB", "FB", "WR", "TE", "OL"}, defence{"DL", "Edge", "LB", "CB", "S"};
    const bool off = offence.count(p.group) > 0, def = defence.count(p.group) > 0;
    if (!off && !def) return K.value("noSide", 1.0);
    if (p.teamId == team) return p.yearsWithTeam >= 1 ? K.value("ownYear", 1.0) : K.value("ownNew", 0.8);
    const auto f = w.files.find(p.id);
    std::string last;
    if (f != w.files.end())
        for (auto it = f->second.seasons.rbegin(); it != f->second.seasons.rend() && last.empty(); ++it) last = it->teamId;
    if (last.empty() || !w.teams.count(last) || !w.teams.count(team)) return K.value("otherScheme", 0.3);
    const TeamFile& a = w.teams.at(last);
    const TeamFile& b = w.teams.at(team);
    const bool same = off ? (!a.offScheme.empty() && a.offScheme == b.offScheme) : (!a.defScheme.empty() && a.defScheme == b.defScheme);
    return same ? K.value("sameScheme", 0.9) : K.value("otherScheme", 0.3);
}

// In season (practice squads exist): a veteran must beat the team's best practice-squad player at his position
// once system knowledge and money are counted - the team would rather promote its own (#184, Rob).
bool beats_own_practice_squad(const World& w, const Player& vet, const std::string& team, Money apy)
{
    const Json& K = F(w).at("late").at("knowledge");
    const Player* own = nullptr;
    for (const Player* q : w.on_team(team, Status::PracticeSquad))
        if (q->group == vet.group && !w.injured(*q) && (!own || q->overall > own->overall)) own = q;
    if (!own) return true;
    const int s = cap_season(w);
    const double toBase = static_cast<double>(league_cap(w, w.figures.baseSeason)) / static_cast<double>(std::max<Money>(1, league_cap(w, s)));
    const double extraM = std::max(0.0, static_cast<double>(apy - minimum_salary(w, w.files.at(own->id).credited, s))) / 1e6 * toBase;
    const double weight = K.value("weight", 6.0);
    const double vetScore = vet.overall + weight * system_knowledge(w, vet, team) - K.value("costPerMillion", 0.5) * extraM;
    const double ownScore = own->overall + weight * system_knowledge(w, *own, team);
    return vetScore > ownScore + K.value("overPracticeSquad", 1.0);
}

// ---- The late market (#184): after the main free-agency period, unsigned veterans sign when a team has a
// real hole - an injured starter, a position group below its minimum, or a veteran who would start - at a
// discount that grows through camp and the cut-down, on one-year deals, until week `untilWeek` of the season.
void fa_late(World& w)
{
    const Json& L = F(w).at("late");
    const int day = fa_day(w);
    const int active = F(w).at("activeDays").get<int>();
    if (day <= active || (day - active) % L.value("everyDays", 7) != 0) return;
    const int until = L.value("untilWeek", 8);
    const int end = static_cast<int>(w.year.weekGames.size()) >= until ? w.year.weekGames[static_cast<std::size_t>(until - 1)] : w.year.day_of("cutdown") + 28;
    if (w.today > end) return;
    const int s = cap_season(w);
    const int camp = w.year.day_of("camp"), cut = w.year.day_of("cutdown");
    const double share = w.today < camp ? L.value("shareBeforeCamp", 0.85) : w.today < cut ? L.value("shareCamp", 0.75) : L.value("shareAfterCut", 0.7);
    const Money reserve = static_cast<Money>(L.value("reserveShare", 0.01) * static_cast<double>(league_cap(w, s))); // what the in-season reserve is for
    std::vector<const Player*> pool;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && p.age <= L.value("maxAge", 36) && w.files.count(p.id) && !w.files.at(p.id).seasons.empty()) pool.push_back(&p);
    if (pool.empty()) return;
    Rng r = w.rng("fa-late");
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams) teams.push_back(t.id);
    r.shuffle(teams);
    for (const auto& team : teams) {
        if (!r.chance(L.value("teamChance", 0.5))) continue;
        std::optional<SnapSharesHold> lookHold(std::in_place, w); // the look below moves no one (the signing comes after it)
        // the team's holes: groups with an injured starter or below the minimum
        std::set<std::string> holes;
        for (const auto& [g, n] : w.gen.starters) {
            std::vector<const Player*> grp;
            for (const Player* p : std::as_const(w).on_team(team, Status::Roster))
                if (p->group == g) grp.push_back(p);
            std::sort(grp.begin(), grp.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) > w.value(*b, team); });
            for (int i = 0; i < n && i < static_cast<int>(grp.size()); ++i)
                if (w.injured(*grp[static_cast<std::size_t>(i)])) holes.insert(g);
            const int minN = w.policy.minimumByGroup.count(g) ? w.policy.minimumByGroup.at(g) : 0;
            if (static_cast<int>(grp.size()) < minN) holes.insert(g);
        }
        const Player* best = nullptr;
        double bestScore = 0;
        Money bestApy = 0;
        const Money room = cap_room(w, team, s) - reserve;
        std::map<std::string, double> weakestAt; // M6 speed: each group's weakest overall, once per look (no one moves in it)
        for (const Player* p : pool) {
            if (p->status != Status::FreeAgent) continue;
            const Money apy = std::max(minimum_salary(w, w.file(p->id).credited, s), static_cast<Money>(static_cast<double>(market_apy(w, *p, s)) * share * gm_price_factor(w, team, p->group)));
            if (apy > room) continue; // only the veterans it can afford
            const double v = w.value(*p, team);
            const double gain = v - worst_starter(w, team, p->group);
            double score = gain + (holes.count(p->group) ? L.value("holeBonus", 6.0) : 0.0);
            if (score <= 0) { // a backup: better now (overall, not potential) than the weakest player at his position
                auto wk = weakestAt.try_emplace(p->group, 1e9);
                if (wk.second)
                    for (const Player* q : std::as_const(w).on_team(team, Status::Roster))
                        if (q->group == p->group) wk.first->second = std::min(wk.first->second, static_cast<double>(q->overall));
                const double weakest = wk.first->second;
                // an open roster spot takes a better player; one that costs someone his place must be clearly better
                const double margin = roster_count(w, team) + 1 > roster_limit(w) ? L.value("backupMarginCut", 2.0) : L.value("backupMarginOpen", 0.0);
                if (p->overall > weakest + margin) score = L.value("backupWeight", 0.3) * (p->overall - weakest);
            }
            if (score > 0 && w.today >= cut && !beats_own_practice_squad(w, *p, team, apy)) continue; // promote our own instead
            if (score > bestScore) { bestScore = score; best = p; bestApy = apy; }
        }
        lookHold.reset();
        if (!best) continue;
        const FaOffer o{team, best->id, 1, bestApy, w.today, false, false};
        // AV4: one mechanism: his ask (fallen while unsigned) within his flexibility
        if (offer_pull(w, o) < 1.0 - F(w).at("ask").value("acceptWithin", 0.03)) continue;
        if (agent_notice_until(w, best->id) >= 0) continue; // #65 A2: changing agents
        if (staff_hold(w, team, "free_agency")) { // the staff pop-up (Rob 2026-12-12): yours unless delegated; left alone, nobody signs
            char buf[64];
            std::snprintf(buf, sizeof buf, "1 yr $%.2fM", static_cast<double>(bestApy) / 1e6);
            staff_ask(w, team, "free_agency", "sign " + best->position + " " + best->name() + ", " + buf + " (late market" +
                      (roster_count(w, team) + 1 > roster_limit(w) ? "; a release for room)" : ")"), "late_sign|" + best->id + "|" + std::to_string(bestApy));
            continue;
        }
        if (roster_count(w, team) + 1 > roster_limit(w)) {      // a full roster: cut the weakest at his position if he's better
            if (!w.makeRoom || !w.makeRoom(w, team, *best)) continue;
        }
        sign_offer(w, o, "late market");
    }
}

std::string fa_late_sign(World& w, const std::string& team, const std::string& id, Money apy)
{
    const Player* p = w.player(id);
    if (!p || p->status != Status::FreeAgent) return "he signed elsewhere";
    if (roster_count(w, team) + 1 > roster_limit(w) && (!w.makeRoom || !w.makeRoom(w, team, *p))) return "no room on the roster";
    return sign_offer(w, FaOffer{team, id, 1, apy, w.today, false, false}, "late market");
}

std::string offer_sheet(World& w, const std::string& team, const std::string& id, int years, Money apy)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.kind != "rfa_tender" || it->second.tenderKind == "erfa") return id + " is not a tendered restricted free agent";
    if (w.today > w.year.day_of("rfa_offer_deadline")) return "the offer-sheet deadline has passed";
    if (it->second.teamId == team) return "his own team can't sign him to a sheet";
    for (const auto& sh : w.offerSheets)
        if (sh.playerId == id && !sh.decided) return "he already has a sheet to decide";
    if (apy > cap_room(w, team, cap_season(w)) - outstanding(w, team)) return team + " lacks the cap room";
    w.offerSheets.push_back({id, team, it->second.teamId, years, apy, w.today, it->second.tenderKind, false, false});
    w.log_tx(team, "offer_sheet", id, "$" + std::to_string(apy / 1000) + "K a year for " + std::to_string(years) + " years", it->second.teamId);
    return "";
}

Money offer_sheet_match_cost(const World& w, const OfferSheet& sh)
{
    const Player* p = w.player(sh.playerId);
    auto it = w.contracts.find(sh.playerId);
    if (!p || it == w.contracts.end()) return 0;
    ContractTerms t = market_terms(w, *p, sh.apy);
    t.years = sh.years;
    const Contract n = build_contract(w, *p, sh.oldTeam, "veteran", cap_season(w), t);
    return cap_hit(w, n, cap_season(w)) - cap_hit(w, it->second, cap_season(w));
}

std::string match_offer_sheet(World& w, const std::string& oldTeam, const std::string& id, bool match)
{
    OfferSheet* sh = nullptr;
    for (auto& x : w.offerSheets)
        if (x.playerId == id && x.oldTeam == oldTeam && !x.decided) sh = &x;
    if (!sh) return "no offer sheet to decide";
    sh->decided = true;
    sh->matched = match;
    Player* p = w.player(id);
    if (!p || p->teamId != oldTeam || !w.contracts.count(id)) return "he is no longer with " + oldTeam; // cut or retired meanwhile
    if (match) {
        // the old team keeps him on the sheet's terms, if it has the cap room for them
        const Money cost = offer_sheet_match_cost(w, *sh);
        if (cost > cap_room(w, oldTeam, cap_season(w))) {
            sh->decided = false;
            return oldTeam + " lacks the cap room to match";
        }
        Contract& c = w.contracts.at(id);
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season >= cap_season(w); }), c.years.end());
        ContractTerms t = market_terms(w, *p, sh->apy);
        t.years = sh->years;
        Contract n = build_contract(w, *p, oldTeam, "veteran", cap_season(w), t);
        n.id = c.id;
        c = n;
        w.log_tx(oldTeam, "offer_sheet_matched", id, "", sh->newTeam);
        return "";
    }
    // not matched: he goes to the new team; the old team gets the tender's pick from it
    w.contracts.erase(id);
    p->status = Status::FreeAgent;
    p->teamId.clear();
    ContractTerms t = market_terms(w, *p, sh->apy);
    t.years = sh->years;
    w.pendingContract = build_contract(w, *p, sh->newTeam, "veteran", cap_season(w), t);
    if (!sign_player(w, sh->newTeam, id, Status::Roster, "offer_sheet").empty()) {
        // couldn't fit after all: he returns on his tender
        w.pendingContract.reset();
        p->status = Status::Roster;
        p->teamId = oldTeam;
        return "the new team could not fit him";
    }
    const int round = sh->tenderKind == "first_round" ? 1 : sh->tenderKind == "second_round" ? 2 : sh->tenderKind == "original_round" ? std::max(1, w.file(id).draftRound) : 0;
    if (round > 0)
        for (DraftPick* pk : picks_of(w, sh->newTeam, w.upcoming_draft_year()))
            if (pk->round == round) { trade_picks(w, sh->newTeam, oldTeam, {pk->id}); break; }
    w.log_tx(sh->newTeam, "offer_sheet_not_matched", id, round > 0 ? "round " + std::to_string(round) + " pick to " + oldTeam : "no compensation", oldTeam);
    return "";
}

void fa_june1(World& w)
{
    // unsigned 80+ unrestricted free agents: their old team can tender 110 % of last salary for exclusive
    // rights after July 22 (B6). The AI tenders when the player would start for it.
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent || p.overall < F(w).at("june1TenderMinOverall").get<int>()) continue;
        auto fit = w.files.find(p.id);
        if (fit == w.files.end()) continue;
        const PlayerFile& f = fit->second;
        if (f.expiredFrom.empty() || f.expiredSeason != w.year.season) continue;
        if (staff_hold(w, f.expiredFrom, "tenders")) { // the staff pop-up (Rob 2026-12-12): left alone, no rights taken
            staff_ask(w, f.expiredFrom, "tenders", "June 1 tender for " + p.position + " " + p.name() + " (110 % of last salary: exclusive rights after July 22 if unsigned)",
                      "june1|" + p.id);
            continue;
        }
        w.june1Rights[p.id] = f.expiredFrom;
        w.log_tx(f.expiredFrom, "june1_tender", p.id, "110 % tender: exclusive rights after July 22 if unsigned");
    }
}

std::string sign_fa_offer(World& w, const FaOffer& o) { return sign_offer(w, o, "plan"); }

} // namespace fmgmt
