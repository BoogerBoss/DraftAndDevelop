#include "footballmgmt/plan_mode.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/contract_value.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/roster_view.h"
#include "footballmgmt/trade_tools.h"
#include "footballmgmt/trades.h"

namespace fmgmt {

namespace {

const Json& PL(const World& w) { return w.dir.cached("contracts/plan.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }

const char* roundName(int r)
{
    static const char* n[] = {"", "1st", "2nd", "3rd", "4th", "5th", "6th", "7th"};
    return r >= 1 && r <= 7 ? n[r] : "?";
}

TradeProposal proposal_of(const World& w, const std::string& team, const World::PlanMove& m)
{
    TradeProposal t;
    t.from = team;
    t.to = m.otherTeam;
    t.fromPlayers = m.givePlayers;
    t.toPlayers = m.getPlayers;
    t.fromPicks = m.givePicks;
    t.toPicks = m.getPicks;
    if (m.kind == "trade_away" && std::find(t.fromPlayers.begin(), t.fromPlayers.end(), m.playerId) == t.fromPlayers.end())
        t.fromPlayers.push_back(m.playerId);
    if (m.kind == "trade_for") {
        if (std::find(t.toPlayers.begin(), t.toPlayers.end(), m.playerId) == t.toPlayers.end()) t.toPlayers.push_back(m.playerId);
        if (t.to.empty())
            if (const Player* p = w.player(m.playerId)) t.to = p->teamId;
    }
    return t;
}

// the team's next unused pick in the coming draft (lowest round, then number)
const DraftPick* next_pick(const World& w, const std::string& team)
{
    const int y = w.upcoming_draft_year();
    const DraftPick* best = nullptr;
    for (const auto& pk : w.picks) {
        if (pk.owner != team || pk.year != y || !pk.usedOn.empty()) continue;
        if (!best || pk.round < best->round || (pk.round == best->round && pk.number && pk.number < best->number)) best = &pk;
    }
    return best;
}

double logistic(double x) { return 1.0 / (1.0 + std::exp(-x)); }

// the staff's read of his ask: the truth blurred by their cap-management miss (keyed, so it holds still day to day)
double staff_ask_blur(const World& w, const std::string& team, const std::string& id)
{
    const double blur = num(PL(w).at("odds"), "staffBlur", 0.08);
    const std::uint64_t h = Rng::hash(team + "|" + id + "|plan-ask");
    const double u = static_cast<double>(h % 10001) / 10000.0 * 2.0 - 1.0; // -1..1
    return 1.0 + blur * u;
}

} // namespace

World plan_copy(const World& w)
{
    World c = w;
    c.new_serial();
    return c;
}

void plan_copy_done(const World& c)
{
    projection_forget(c.serial);
    roster_audit_forget(c.serial);
}

bool plan_move_known(const std::string& kind)
{
    static const char* k[] = {"keep", "extend", "rework", "restructure", "cut", "june1_cut", "trade_away", "let_walk", "tag",
                              "sign", "trade_for", "claim", "draft"};
    return std::find(std::begin(k), std::end(k), kind) != std::end(k);
}

int plan_order(const std::string& kind)
{
    // restructures and cuts first (they make the room), then your own deals, trades, claims, signings, the draft
    static const char* k[] = {"restructure", "rework", "cut", "june1_cut", "let_walk", "keep", "extend", "tag", "trade_away",
                              "trade_for", "claim", "sign", "draft"};
    for (std::size_t i = 0; i < std::size(k); ++i)
        if (kind == k[i]) return static_cast<int>(i);
    return 99;
}

std::string apply_plan_move(World& w, const std::string& team, const World::PlanMove& m)
{
    const Player* p = w.player(m.playerId);
    if (!p) return "no such player";
    const std::string& k = m.kind;
    if (k == "keep" || k == "let_walk") return p->teamId == team ? "" : "no longer on the team";
    if (k == "cut") return release_player(w, team, m.playerId, "plan");
    if (k == "june1_cut") {
        if (std::string e = designate_post_june1(w, team, m.playerId); !e.empty()) return e;
        return release_player(w, team, m.playerId, "plan");
    }
    if (k == "restructure") return restructure(w, team, m.playerId, m.amount, m.voidYears);
    if (k == "rework") {
        Rework r;
        r.raise = m.apy;
        r.addGuarantee = m.bonus;
        r.payCut = m.amount; // #40: a pay cut a year (he may refuse)
        return rework_contract(w, team, m.playerId, r);
    }
    if (k == "extend") return extend_contract(w, team, m.playerId, m.years, m.apy, m.bonus);
    if (k == "tag") return apply_tag(w, team, m.playerId, m.tagKind);
    if (k == "trade_away" || k == "trade_for") return execute_trade(w, proposal_of(w, team, m));
    if (k == "claim") return claim_player(w, team, m.playerId);
    if (k == "sign") {
        if (p->status != Status::FreeAgent) return "no longer a free agent";
        FaOffer o;
        o.team = team;
        o.playerId = m.playerId;
        o.years = std::max(1, m.years);
        o.apy = m.apy;
        o.day = w.today;
        return sign_fa_offer(w, o);
    }
    if (k == "draft") {
        if (p->status != Status::DraftProspect) return "no longer a prospect";
        const DraftPick* pk = next_pick(w, team);
        if (!pk) return "no pick left in the coming draft";
        w.pendingContract = rookie_contract(w, *p, team, pk->round, pk->number > 0 ? pk->number : pk->round * w.L.team_count() - w.L.team_count() / 2, w.upcoming_draft_year());
        return sign_player(w, team, m.playerId, Status::Roster, "draft");
    }
    return "unknown move " + k;
}

PlanStrip plan_strip(const World& w, const std::string& team)
{
    PlanStrip s;
    const int y = cap_season(w);
    s.roomNow = cap_room(w, team, y);
    s.roomNext = cap_room(w, team, y + 1);
    if (const auto t = w.teams.find(team); t != w.teams.end()) s.deadNow = t->second.cap.dead_in(y);
    s.rosterCount = roster_count(w, team);
    for (const auto& r : position_counts(w, team))
        if (r.under) s.shortGroups.push_back(r.group);
    for (const auto& c : projected_comp_picks(w, team))
        s.compPicks.push_back(std::string(c.cancelled ? "cancelled: " : "") + roundName(c.round) + " for " + c.playerId);
    return s;
}

double plan_odds(const World& w, const std::string& team, const World::PlanMove& m)
{
    const Json& O = PL(w).at("odds");
    const Player* p = w.player(m.playerId);
    if (!p) return 0;
    const std::string& k = m.kind;
    if (k == "sign" || k == "extend") {
        Offer o;
        o.years = std::max(1, m.years);
        o.apy = m.apy;
        const NegotiationResult r = evaluate_offer(w, team, m.playerId, o);
        if (!r.ask.willing) return 0.02;
        const double ask = static_cast<double>(r.ask.apy) * staff_ask_blur(w, team, m.playerId);
        const double gap = (static_cast<double>(m.apy) - ask) / std::max(1.0, ask);
        double c = logistic(gap / num(O, "askSlope", 0.06));
        if (std::abs(o.years - r.ask.years) > 1) c *= 0.5;
        return std::clamp(c, 0.02, 0.98);
    }
    if (k == "trade_away" || k == "trade_for") {
        const TradeProposal t = proposal_of(w, team, m);
        if (!check_trade(w, t).empty()) return 0;
        const TradeValuation v = evaluate_trade(w, t.to, t);
        const double m2 = (v.get - v.give) / std::max({1.0, std::abs(v.get), std::abs(v.give)});
        double c = logistic(m2 / num(O, "tradeSlope", 0.08));
        c = v.accept ? std::max(c, 0.55) : std::min(c, 0.45);
        return std::clamp(c, 0.02, 0.98);
    }
    if (k == "claim") return p->status == Status::Waivers ? num(O, "claim", 0.5) : 0;
    if (k == "draft") {
        const DraftPick* pk = next_pick(w, team);
        if (!pk) return 0;
        const int rank = consensus_rank(w, m.playerId);
        const int n = std::max(1, static_cast<int>(w.L.teams.size())); // the league's size (was 32 for every league)
        const int at = pk->number > 0 ? pk->number : pk->round * n - n / 2;
        if (rank <= 0) return 0.9; // off the public board: he'll be there
        return std::clamp(logistic((rank - at) / num(O, "draftSpread", 8.0)), 0.02, 0.98);
    }
    return 1; // your own contracts: certain
}

PlanView plan_view(const World& w, const World::Plan& plan)
{
    PlanView v;
    v.now = plan_strip(w, plan.team);
    World c = plan_copy(w);
    const int y = cap_season(w);
    std::vector<World::PlanMove> moves = plan.moves;
    std::stable_sort(moves.begin(), moves.end(), [](const auto& a, const auto& b) { return plan_order(a.kind) < plan_order(b.kind); });
    for (const auto& m : moves) {
        PlanLine l;
        l.move = m;
        l.odds = plan_odds(w, plan.team, m);
        l.oddsWord = (l.odds >= 1.0) ? "Certain" : label_for(w, "likelihood", l.odds, "0-1");
        if (m.kind == "sign")
            if (const int rd = comp_pick_cost(c, plan.team, m.playerId, m.apy); rd > 0)
                for (const auto& cp : projected_comp_picks(c, plan.team))
                    if (!cp.cancelled && cp.round == rd) { l.compNote = "signing " + m.playerId + " cancels the " + roundName(rd) + " for " + cp.playerId; break; }
        const Money before0 = team_cap_used(c, plan.team, y), before1 = team_cap_used(c, plan.team, y + 1);
        if (const std::string e = apply_plan_move(c, plan.team, m); !e.empty()) {
            l.possible = false;
            l.flag = e;
        } else {
            l.capNow = team_cap_used(c, plan.team, y) - before0;
            l.capNext = team_cap_used(c, plan.team, y + 1) - before1;
        }
        c.pendingContract.reset();
        v.lines.push_back(l);
    }
    v.planned = plan_strip(c, plan.team);
    return v;
}

PlanStrip plan_preview(const World& w, const World::Plan& plan, const World::PlanMove& extra)
{
    World::Plan p = plan;
    p.moves.push_back(extra);
    return plan_view(w, p).planned;
}

World::Plan& current_plan(World& w, const std::string& team)
{
    World::Plan& p = w.plans[team];
    p.team = team;
    return p;
}

std::string pencil(World& w, const std::string& team, World::PlanMove m)
{
    if (!plan_move_known(m.kind)) return "unknown move " + m.kind;
    if (!w.player(m.playerId)) return "no such player";
    if (m.who != "me" && m.who != "delegate") return "who is me or delegate";
    World::Plan& p = current_plan(w, team);
    p.moves.erase(std::remove_if(p.moves.begin(), p.moves.end(), [&](const auto& x) { return x.playerId == m.playerId; }), p.moves.end());
    p.moves.push_back(std::move(m));
    w.planMode.insert(team);
    return "";
}

std::string unpencil(World& w, const std::string& team, const std::string& playerId)
{
    World::Plan& p = current_plan(w, team);
    const auto n = p.moves.size();
    p.moves.erase(std::remove_if(p.moves.begin(), p.moves.end(), [&](const auto& x) { return x.playerId == playerId; }), p.moves.end());
    return p.moves.size() == n ? "not in the plan" : "";
}

std::string save_plan(World& w, const std::string& team, const std::string& name)
{
    if (name.empty()) return "a saved plan needs a name";
    auto& v = w.savedPlans[team];
    const int maxSaved = static_cast<int>(num(PL(w), "maxSaved", 2));
    World::Plan p = current_plan(w, team);
    p.name = name;
    p.savedDay = w.today;
    for (auto& s : v)
        if (s.name == name) { s = p; return ""; }
    if (static_cast<int>(v.size()) >= maxSaved) return "you can keep " + std::to_string(maxSaved) + " saved plans; replace one by its name";
    v.push_back(p);
    return "";
}

std::string load_plan(World& w, const std::string& team, const std::string& name)
{
    for (const auto& s : w.savedPlans[team])
        if (s.name == name) {
            World::Plan p = s;
            p.name.clear();
            w.plans[team] = p;
            w.planMode.insert(team);
            return "";
        }
    return "no saved plan called " + name;
}

void delegate_all(World& w, const std::string& team)
{
    for (auto& m : current_plan(w, team).moves) m.who = "delegate";
}

namespace {

std::string todo_text(const World& w, const World::PlanMove& m)
{
    const Player* p = w.player(m.playerId);
    const std::string who = p ? p->name() : m.playerId;
    if (m.kind == "draft") return "Draft day: take " + who + " if he's there";
    return "Plan: " + m.kind + " " + who;
}

Money guarantee_of(const World& w, const std::string& id)
{
    auto it = w.contracts.find(id);
    return it == w.contracts.end() ? 0 : guaranteed_at_signing(it->second);
}

// the delegated GM works one line for real; the report says what happened and why
World::PlanReport work_line(World& w, const std::string& team, const World::PlanMove& m)
{
    World::PlanReport r{w.today, team, m.playerId, m.kind, "delegate", "", ""};
    const Json& D = PL(w).at("delegate");
    ++w.planDelegated;
    if (m.kind == "draft") { r.result = "queued"; r.why = "the GM takes him on draft day if he's there"; return r; }
    if (m.kind == "trade_away" || m.kind == "trade_for") {
        const TradeProposal t = proposal_of(w, team, m);
        if (needs_approval_trade(w, team, t)) { r.result = "to you"; r.why = "beyond your limits (a first-round pick)"; return r; }
        if (const std::string e = check_trade(w, t); !e.empty()) { r.result = "failed"; r.why = e; return r; }
        const TradeValuation v = answer_trade(w, t.to, t);
        if (!v.accept) { r.result = "failed"; r.why = t.to + " said no: " + (v.why.empty() ? v.reason : v.why); return r; }
        const std::string e = execute_trade(w, t);
        r.result = e.empty() ? "done" : "failed";
        r.why = e.empty() ? "traded with " + t.to : e;
        return r;
    }
    if (m.kind == "sign" || m.kind == "extend") {
        Offer o;
        o.years = std::max(1, m.years);
        o.apy = m.apy;
        NegotiationResult nr = evaluate_offer(w, team, m.playerId, o);
        bool changed = false;
        if (!nr.accepted && nr.ask.willing && static_cast<double>(nr.ask.apy) <= static_cast<double>(m.apy) * (1.0 + num(D, "raiseRoom", 0.05))) {
            o.apy = nr.ask.apy; // the GM meets his ask when it's within the room you gave him
            o.years = nr.ask.years;
            changed = true;
        }
        const Money guar = static_cast<Money>(static_cast<double>(o.apy) * o.years * num(D, "guaranteeShare", 0.5));
        if (needs_approval_signing(w, team, guar)) { r.result = "to you"; r.why = "beyond your limits (guaranteed money)"; return r; }
        if (m.kind == "extend") {
            nr = negotiate_extension(w, team, m.playerId, o);
            r.result = nr.accepted ? "done" : "failed";
            r.why = nr.accepted ? (changed ? "terms changed: met his ask" : "agreed") : nr.message;
            if (nr.accepted && w.delegationLimits.count(team) && w.delegationLimits.at(team).maxGuarantee > 0 &&
                guarantee_of(w, m.playerId) > w.delegationLimits.at(team).maxGuarantee)
                ++w.planDelegatedOverLimit;
            return r;
        }
        const std::string e = make_fa_offer(w, team, m.playerId, o.years, o.apy);
        r.result = e.empty() ? "offer made" : "failed";
        r.why = e.empty() ? (changed ? "terms changed: offered his ask" : "offered your terms") : e;
        return r;
    }
    const std::string e = apply_plan_move(w, team, m);
    w.pendingContract.reset();
    r.result = e.empty() ? "done" : "failed";
    r.why = e.empty() ? "as planned" : e;
    return r;
}

} // namespace

std::vector<World::PlanReport> make_plan_real(World& w, const std::string& team)
{
    std::vector<World::PlanReport> out;
    World::Plan plan = current_plan(w, team);
    std::stable_sort(plan.moves.begin(), plan.moves.end(), [](const auto& a, const auto& b) { return plan_order(a.kind) < plan_order(b.kind); });
    for (const auto& m : plan.moves) {
        if (m.kind == "keep" || m.kind == "let_walk") {
            out.push_back({w.today, team, m.playerId, m.kind, m.who, "done", m.kind == "keep" ? "kept" : "let walk at the deal's end"});
            continue;
        }
        if (m.who == "me" || m.day > w.today) {
            World::PlanTodo t{w.today, std::max(w.today, m.day), team, m, todo_text(w, m), m.day <= w.today};
            w.planTodos.push_back(t);
            out.push_back({w.today, team, m.playerId, m.kind, m.who, m.who == "me" ? "queued" : "waiting", m.day > w.today ? "dated: waits for its day" : "a queued deal on your to-do list"});
            continue;
        }
        out.push_back(work_line(w, team, m));
    }
    for (const auto& r : out) {
        if (r.who == "delegate" && r.why.empty()) ++w.planDelegatedNoReason;
        w.planReports.push_back(r);
    }
    w.plans.erase(team);
    w.planMode.erase(team);
    return out;
}

void plan_daily(World& w)
{
    // dated lines: Me lines become due; delegated ones are worked on their day
    std::vector<World::PlanTodo> keep;
    for (auto& t : w.planTodos) {
        if (t.due > w.today) { keep.push_back(t); continue; }
        if (t.move.who == "delegate" && t.move.kind != "draft") {
            World::PlanMove m = t.move;
            m.day = -1;
            w.planReports.push_back(work_line(w, t.team, m));
            continue;
        }
        t.isDue = true;
        if (w.today - t.due <= static_cast<int>(num(PL(w), "todoDays", 30))) keep.push_back(t);
    }
    w.planTodos = std::move(keep);
    const int days = static_cast<int>(num(PL(w), "reportDays", 60));
    w.planReports.erase(std::remove_if(w.planReports.begin(), w.planReports.end(), [&](const auto& r) { return w.today - r.day > days; }), w.planReports.end());
}

void plan_comp_forecast(World& w)
{
    auto& f = w.compForecast[w.year.season];
    f.clear();
    for (const auto& t : w.L.teams)
        for (const auto& c : projected_comp_picks(w, t.id))
            if (!c.cancelled) f[t.id].push_back(c.playerId + "|" + std::to_string(c.round));
}

void plan_comp_check(World& w)
{
    if (w.compForecast.empty()) return;
    auto it = std::prev(w.compForecast.end()); // the latest forecast (the day before this league year)
    const int y = w.upcoming_draft_year();
    for (const auto& t : w.L.teams) {
        std::vector<int> got;
        for (const auto& pk : w.picks)
            if (pk.comp && pk.year == y && pk.owner == t.id && pk.original == t.id && pk.compReason.rfind("lost ", 0) == 0) got.push_back(pk.round);
        w.compAwarded += static_cast<int>(got.size());
        const auto f = it->second.find(t.id);
        if (f == it->second.end()) continue;
        for (const auto& s : f->second) {
            ++w.compForecastPicks;
            const int rd = std::stoi(s.substr(s.find('|') + 1));
            if (auto g = std::find(got.begin(), got.end(), rd); g != got.end()) { ++w.compForecastHits; got.erase(g); }
        }
    }
    w.compForecast.erase(it);
}

// The soak's plan-vs-reality probe (on copies; the league is untouched): a team's own-contract moves pencilled, the
// planned cap read, then made real by the delegated GM on a second copy; the two must match exactly.
void plan_soak_probe(World& w, const std::string& team)
{
    World::Plan plan;
    plan.team = team;
    // the move set: cut the weakest veteran whose release saves room, restructure the top cap hit that can convert
    const int y = cap_season(w);
    const Player* cut = nullptr;
    const Player* top = nullptr;
    Money topHit = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        auto c = w.contracts.find(p->id);
        if (c == w.contracts.end()) continue;
        if (release_saving(w, p->id) > 0 && (!cut || w.value(*p, team) < w.value(*cut, team))) cut = p;
        const ContractYear* cy = c->second.year(y);
        if (cy && !cy->isVoid && cy->base > topHit) { topHit = cy->base; top = p; }
    }
    if (cut) plan.moves.push_back({"cut", cut->id});
    if (top && top != cut) {
        World::PlanMove m{"restructure", top->id};
        m.amount = topHit / 2;
        plan.moves.push_back(m);
    }
    if (plan.moves.empty()) return;
    for (auto& m : plan.moves) m.who = "delegate";
    const PlanView v = plan_view(w, plan);
    World real = plan_copy(w);
    real.plans[team] = plan;
    make_plan_real(real, team);
    const PlanStrip after = plan_strip(real, team);
    World& wm = w;
    ++wm.planChecks;
    const Money d = std::max(std::llabs(after.roomNow - v.planned.roomNow), std::llabs(after.roomNext - v.planned.roomNext));
    wm.planCapDiffMax = std::max(wm.planCapDiffMax, d);
    if (d != 0) ++wm.planCapMismatch;
    wm.planDelegated += real.planDelegated - w.planDelegated;
    wm.planDelegatedNoReason += real.planDelegatedNoReason - w.planDelegatedNoReason;
    wm.planDelegatedOverLimit += real.planDelegatedOverLimit - w.planDelegatedOverLimit;
}

} // namespace fmgmt
