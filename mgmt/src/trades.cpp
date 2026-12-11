#include "footballmgmt/trades.h"
#include "footballmgmt/tx_history.h"
#include "footballmgmt/hot_seat.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/promises.h"
#include "footballmgmt/trade_review.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/trade3.h"
#include "footballmgmt/contract_grades.h"
#include "footballmgmt/trade_tools.h"
#include "footballmgmt/class_tiers.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/news.h"
#include "footballmgmt/av_soak.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/valuation.h"
#include "footballmgmt/cap_planner.h"

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/roster.h"

namespace fmgmt {

namespace {

const Json& T(const World& w) { return w.tradeData; }

std::string pos_key(const Player& p)
{
    if (p.group == "ST") return p.position;
    if (p.group == "OL") return p.position == "LT" || p.position == "RT" ? "OT" : "IOL"; // MG24P
    return p.group;
}

// AV7 (#10 section 1): how short the team is at a group, from its weekly audit (its projected chart), not a head count
int need_gap(const World& w, const std::string& team, const std::string& group)
{
    return static_cast<int>(std::ceil(need_level(w, team, group) - 1e-9));
}

// AV7: the free-agent channel: the best free agent at the group as the team reads him (0 if none)
double best_free_agent_value(const World& w, const std::string& team, const std::string& group)
{
    double best = 0;
    for (const auto& p : w.st.players)
        if (p.status == Status::FreeAgent && p.group == group && w.files.count(p.id) && !w.files.at(p.id).seasons.empty()) best = std::max(best, w.value(p, team));
    return best;
}

// Where he'd play on `team` (MG24M): x backup .. starter at a big need, x scheme fit.
double role_scale(const World& w, const std::string& team, const Player& p)
{
    const Json& R = T(w).at("roleScale");
    const int starters = w.gen.starters.count(p.group) ? w.gen.starters.at(p.group) : 1;
    int better = 0;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->id != p.id && q->group == p.group && !w.injured(*q) && q->overall > p.overall) ++better;
    double s;
    if (better < starters) {
        const int gap = need_gap(w, team, p.group) + (p.teamId == team ? 0 : 0);
        s = gap >= 2 ? R.at("starterBigNeed").get<double>() : gap >= 1 ? R.at("starterNeed").get<double>() : R.at("starter").get<double>();
    } else
        s = better < starters * 2 ? R.at("firstBackup").get<double>() : R.at("backup").get<double>();
    return s * std::max(0.5, 1.0 + R.value("fitPerPoint", 0.02) * (scheme_fit(w, team, p) - p.overall));
}

double win_share(const World& w, const std::string& team, int& games)
{
    int won = 0;
    double ties = 0;
    games = 0;
    for (const auto& g : w.season.results) {
        if (g.home != team && g.away != team) continue;
        ++games;
        const int mine = g.home == team ? g.homeScore : g.awayScore, theirs = g.home == team ? g.awayScore : g.homeScore;
        won += mine > theirs;
        ties += mine == theirs ? 0.5 : 0.0;
    }
    return games ? (won + ties) / games : 0.5;
}

bool trading_window(const World& w)
{
    if (!w.rules.leagueAndCap.noTradesFromDeadlineToNewLeagueYear) return true;
    return !w.afterTradeDeadline; // closed from the deadline to the new league year (reset at the league year)
}

} // namespace

double trade_role_scale(const World& w, const std::string& team, const Player& p) { return role_scale(w, team, p); }

double player_trade_value(const World& w, const std::string& team, const Player& p, bool asOwner)
{
    // AV2 (#9 sections 1-3): contribution over the GM's horizon from the team's own projection, at its risk quantile,
    // over the position's replacement level, x the contract, counted by the chance to keep him. The old age, role,
    // win-now and headroom terms live inside the projection and the horizon weights now.
    double v = player_value(w, team, p, asOwner).value;
    // #40 A9: a player holding out is worth less to everyone while he's away (his price includes the holdout)
    if (auto f = w.files.find(p.id); f != w.files.end() && f->second.holdoutUntil >= w.today) v *= T(w).at("holdout").value("tradeDiscount", 0.9);
    return v;
}

namespace {

const Json& TV(const World& w) { return w.valuationData.at("trades"); }

std::vector<const Player*> without_ids(std::vector<const Player*> v, const std::vector<std::string>& ids)
{
    v.erase(std::remove_if(v.begin(), v.end(), [&](const Player* p) { return std::find(ids.begin(), ids.end(), p->id) != ids.end(); }), v.end());
    return v;
}

std::vector<const Player*> with_ids(const World& w, std::vector<const Player*> v, const std::vector<std::string>& ids)
{
    for (const auto& id : ids)
        if (const Player* p = w.player(id)) v.push_back(p);
    return v;
}

// A team's rostered players after the trade (the trade's moves applied when it is one of the two sides).
std::vector<const Player*> roster_after(const World& w, const std::string& team, const TradeProposal* t)
{
    std::vector<const Player*> v = w.on_team(team, Status::Roster);
    if (!t) return v;
    if (team == t->from) v = with_ids(w, without_ids(v, t->fromPlayers), t->toPlayers);
    else if (team == t->to) v = with_ids(w, without_ids(v, t->toPlayers), t->fromPlayers);
    return v;
}

// Where an unset pick lands, as `team` sees it (#9 section 5): the original team's win share from its read of that
// roster after this trade, regressed toward .500 for later seasons; the chart averaged over a spread of slots.
double pick_base_value(const World& w, const std::string& team, const DraftPick& pk, const TradeProposal* t)
{
    const int up = w.upcoming_draft_year();
    if (pk.number > 0 && pk.year == up) return pick_value(w, pk.number);
    const Json& P = TV(w).at("pickSlots");
    const int teams = w.L.team_count();
    const double pGame = win_share_from_strength(w, strength_seen(w, team, roster_after(w, pk.original, t)));
    const int season = pk.year - 1; // the season that sets this draft's order
    double ws, spread;
    if (season == w.season.season && !w.season.complete) {
        int full = 0, played = 0;
        double won = 0;
        for (const auto& g : w.season.schedule.games) full += g.home == pk.original || g.away == pk.original;
        for (const auto& g : w.season.results) {
            if (g.home != pk.original && g.away != pk.original) continue;
            ++played;
            const int mine = g.home == pk.original ? g.homeScore : g.awayScore, theirs = g.home == pk.original ? g.awayScore : g.homeScore;
            won += mine > theirs ? 1.0 : mine == theirs ? 0.5 : 0.0;
        }
        if (full == 0) full = 17;
        const int left = std::max(0, full - played);
        ws = (won + left * pGame) / full;
        spread = P.value("spreadThisSeason", 6.0) * left / full + P.value("spreadFloor", 1.0);
    } else {
        const int ahead = season - w.season.season;
        const Json& reg = P.at("regress"); // projection weight by seasons ahead (1, 2, 3+)
        const double r = reg[static_cast<std::size_t>(std::clamp(ahead, 1, static_cast<int>(reg.size())) - 1)].get<double>();
        ws = r * pGame + (1.0 - r) * 0.5;
        const Json& sp = P.at("spread");
        spread = sp[static_cast<std::size_t>(std::clamp(ahead, 1, static_cast<int>(sp.size())) - 1)].get<double>();
    }
    const double slot = 1.0 + (teams - 1) * std::clamp(ws, 0.0, 1.0); // 1 = the worst team picks first
    // the chart averaged over the spread: a bell around the expected slot, +/- spread = two of its sd
    const double sd = std::max(0.5, spread / 2.0);
    double sum = 0, n = 0;
    for (int k = 1; k <= teams; ++k) {
        const double wk = std::exp(-0.5 * std::pow((k - slot) / sd, 2.0));
        sum += wk * pick_value(w, (pk.round - 1) * teams + k);
        n += wk;
    }
    return (n > 0 ? sum / n : pick_value(w, (pk.round - 1) * teams + teams / 2)) * future_pick_factor(w, pk.year - up, false, team);
}

double logistic(double x) { return 1.0 / (1.0 + std::exp(-x)); }

// #9 section 6: the AI's own chance that a condition is met (clamped).
double condition_chance(const World& w, const std::string& team, const PickCondition& c, const TradeProposal* t)
{
    const Json& C = TV(w).at("conditions");
    double P = 0.5;
    const int first = horizon_first_season(w);
    const std::size_t y = static_cast<std::size_t>(std::clamp(c.season - first, 0, 3));
    if (c.kind == "playoffs") {
        if (c.season == w.season.season && !w.season.complete && w.teams.count(c.playerId)) P = season_outlook(w, c.playerId).odds;
        else if (w.teams.count(c.playerId)) {
            const double ws = 0.6 * win_share_from_strength(w, strength_seen(w, team, roster_after(w, c.playerId, t))) + 0.2;
            P = logistic((ws - C.value("playoffLine", 0.56)) / C.value("playoffScale", 0.06));
        }
    } else if (const Player* p = w.player(c.playerId)) {
        // who holds him once the trade is done
        std::string holder = p->teamId;
        if (t && std::find(t->fromPlayers.begin(), t->fromPlayers.end(), p->id) != t->fromPlayers.end()) holder = t->to;
        if (t && std::find(t->toPlayers.begin(), t->toPlayers.end(), p->id) != t->toPlayers.end()) holder = t->from;
        const Projection& pr = project(w, team, *p);
        const SeasonProjection& sp = pr.seasons[std::min(y, pr.seasons.size() - 1)];
        if (c.kind == "snap_share" || c.kind == "games_started") {
            int better = 0;
            for (const Player* q : roster_after(w, holder, t))
                if (q->id != p->id && q->group == p->group && project(w, team, *q).seasons[std::min(y, pr.seasons.size() - 1)].median > sp.median) ++better;
            const int st = w.gen.starters.count(p->group) ? w.gen.starters.at(p->group) : 1;
            const double share = better < st ? C.value("starterShare", 0.85) * sp.games : better < 2 * st ? C.value("backupShare", 0.3) : 0.05;
            if (c.kind == "snap_share") P = logistic((share - c.threshold) / C.value("shareScale", 0.12));
            else P = logistic((share * 17.0 - c.threshold) / C.value("startsScale", 3.0));
        } else if (c.kind == "re_signed") {
            P = sp.control == "contract" || sp.control == "option" ? 1.0 : sp.keep;
        } else if (c.kind == "pro_bowl") {
            P = top_at_position(w, team, *p, 0.03) ? C.value("proBowlTop", 0.5) : top_at_position(w, team, *p, 0.08) ? C.value("proBowlGood", 0.2) : 0.03;
        }
    }
    return std::clamp(P, C.value("minChance", 0.05), C.value("maxChance", 0.95));
}

} // namespace

double pick_trade_value_in(const World& w, const std::string& team, const DraftPick& pk, const TradeProposal* t)
{
    const Philosophy& ph = w.teams.at(team).philosophy;
    double v = pick_base_value(w, team, pk, t) * (1.0 + pick_class_adj(w, team, pk)); // MG24M: its own view of the class tier
    // AV6 (#9 section 9): analytics GMs blend up to flatShare of a flatter chart (early seconds look better)
    {
        const Json& A = w.valuationData.at("value").at("analytics");
        const double b = A.value("flatShare", 0.3) * std::max(0.0, (ph.get("analytics") - 10) / 10.0);
        const double top = pick_value(w, 1);
        if (b > 0 && top > 0 && v > 0) v = (1.0 - b) * v + b * top * std::pow(v / top, A.value("flatPower", 0.6));
    }
    v *= pick_horizon_factor(w, team, pk.year); // #9 section 5: replaces the win-now multipliers on picks
    if (pk.owner == team) v *= hot_seat_own_pick_factor(w, team); // #125: a GM on the hot seat values his own picks less (All in) or more (safe)
    v *= 1.0 - (ph.get("trades_picks") - 10) * T(w).at("tradesPicksPerPoint").get<double>();
    // a conditional pick (#9 section 6): P x value if met + (1 - P) x value if not, P from its own view
    const PickCondition* cond = nullptr;
    if (t)
        for (const auto& [id, c] : t->conditions)
            if (id == pk.id) cond = &c;
    if (!cond && pk.condition && !pk.condition->resolved) cond = &*pk.condition;
    if (cond) {
        DraftPick shifted = pk;
        shifted.round = std::clamp(pk.round + cond->roundShift, 1, w.draftData.rounds);
        if (shifted.number > 0) shifted.number = std::max(1, pk.number + cond->roundShift * w.L.team_count());
        const double met = pick_base_value(w, team, shifted, t) * (1.0 + pick_class_adj(w, team, shifted)) * pick_horizon_factor(w, team, pk.year) *
                           (1.0 - (ph.get("trades_picks") - 10) * T(w).at("tradesPicksPerPoint").get<double>());
        const double P = condition_chance(w, team, *cond, t);
        v = P * met + (1.0 - P) * v;
    }
    return std::max(0.0, v);
}

double pick_trade_value(const World& w, const std::string& team, const DraftPick& pk) { return pick_trade_value_in(w, team, pk, nullptr); }

std::string check_condition(const World& w, const PickCondition& c)
{
    const Json& C = TV(w).at("conditions");
    bool known = false;
    for (const auto& k : C.at("kinds")) known = known || k.get<std::string>() == c.kind;
    if (!known) return "a condition of kind " + c.kind + " isn't allowed";
    if (c.kind == "snap_share" && std::abs(c.threshold * 10.0 - std::round(c.threshold * 10.0)) > 1e-6) return "snap-share conditions go in steps of 10 %";
    if (c.kind == "games_started" && (static_cast<int>(std::lround(c.threshold)) % 2 != 0)) return "games-started conditions go in steps of 2";
    if (std::abs(c.roundShift) != 1) return "a condition moves a pick one round";
    (void)w;
    return "";
}

std::string check_trade(const World& w, const TradeProposal& t)
{
    if (!w.teams.count(t.from) || !w.teams.count(t.to) || t.from == t.to) return "two different teams are needed";
    if (!trading_window(w)) return "trading is closed from the deadline to the new league year";
    if (t.fromPlayers.empty() && t.toPlayers.empty() && t.fromPicks.empty() && t.toPicks.empty()) return "an empty trade";
    for (const auto& [side, ids] : {std::pair{t.from, t.fromPlayers}, std::pair{t.to, t.toPlayers}})
        for (const auto& id : ids) {
            const Player* p = w.player(id);
            if (!p || p->teamId != side || (p->status != Status::Roster && p->status != Status::Reserve)) return id + " is not on " + side + "'s roster";
            if (!w.contracts.count(id)) return id + " has no contract";
            // #40 A10: a no-trade clause blocks it unless he waives it for this destination
            if (w.contracts.at(id).noTrade && !waives_no_trade(w, id, side == t.from ? t.to : t.from)) return id + " won't waive his no-trade clause";
        }
    for (const auto& [side, ids] : {std::pair{t.from, t.fromPicks}, std::pair{t.to, t.toPicks}})
        for (const auto& id : ids) {
            bool ok = false;
            for (const auto& pk : w.picks)
                if (pk.id == id) ok = pk.owner == side && pk.usedOn.empty() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts && pk.year >= w.upcoming_draft_year();
            if (!ok) return "pick " + id + " can't be traded by " + side;
        }
    for (const auto& [id, c] : t.conditions)
        if (const std::string bad = check_condition(w, c); !bad.empty()) return bad;
    // rosters after the trade
    const int lim = w.offseason_roster() ? w.rules.roster.offseasonRosterSize : w.rules.roster.rosterSize;
    auto active = [&](const std::vector<std::string>& ids) {
        int n = 0;
        for (const auto& id : ids) n += w.player(id)->status == Status::Roster;
        return n;
    };
    if (w.count(t.from, Status::Roster) - active(t.fromPlayers) + active(t.toPlayers) > lim) return t.from + " would be over the roster limit";
    if (w.count(t.to, Status::Roster) - active(t.toPlayers) + active(t.fromPlayers) > lim) return t.to + " would be over the roster limit";
    // cap after the trade: each team takes on the incoming cap hits (bonus proration stays behind as dead money)
    const int s = cap_season(w);
    auto incoming = [&](const std::vector<std::string>& ids) {
        Money m = 0;
        for (const auto& id : ids) {
            const Contract& c = w.contracts.at(id);
            if (const ContractYear* y = c.year(s)) m += y->base + y->rosterBonus + y->workoutBonus + y->ltbe;
        }
        return m;
    };
    auto leaving_saves = [&](const std::vector<std::string>& ids) {
        Money m = 0; // what leaves the books: the cap hit minus the proration that accelerates
        for (const auto& id : ids) {
            const Contract& c = w.contracts.at(id);
            m += cap_hit(w, c, s);
            for (const auto& y : c.years)
                if (y.season >= s && (y.season == s || w.today < day_number(s, 6, 1))) m -= y.proration;
        }
        return m;
    };
    if (team_cap_used(w, t.to, s) + incoming(t.fromPlayers) - leaving_saves(t.toPlayers) > cap_limit(w, t.to, s)) return t.to + " can't fit the incoming contracts under the cap";
    if (team_cap_used(w, t.from, s) + incoming(t.toPlayers) - leaving_saves(t.fromPlayers) > cap_limit(w, t.from, s)) return t.from + " can't fit the incoming contracts under the cap";
    return "";
}

double recent_trade_premium(const World& w, const Player& p)
{
    const auto f = w.files.find(p.id);
    if (f == w.files.end() || f->second.tradedInDay < 0) return 1.0;
    const Json& R = T(w).at("recentlyAcquired");
    const double fade = R.value("fadeDays", 56.0), days = w.today - f->second.tradedInDay;
    if (fade <= 0 || days >= fade) return 1.0;
    return 1.0 + R.value("premium", 0.5) * (1.0 - days / fade);
}

double contract_burden(const World& w, const std::string& team, const Player& p)
{
    const auto c = w.contracts.find(p.id);
    if (c == w.contracts.end() || !w.teams.count(team)) return 0;
    const Json& B = TV(w).at("contractBurden");
    const int s = cap_season(w);
    const double mkt = static_cast<double>(market_apy(w, p, s));
    if (mkt <= 0) return 0;
    const CapPlan& plan = cap_plan(w, team);
    const double from = B.value("from", 1.3), pMin = B.value("pressureMin", 0.5);
    double cost = 0;
    for (std::size_t y = 0; y < 4; ++y) {
        const double over = static_cast<double>(cap_hit(w, c->second, s + static_cast<int>(y))) - from * mkt;
        if (over > 0) cost += over / 1e6 * std::max(pMin, plan.seasons[y].pressure) * plan.dollarValue;
    }
    return cost;
}

TradeValuation evaluate_trade(const World& w, const std::string& team, const TradeProposal& t)
{
    TradeValuation v;
    const Json& E = TV(w);
    const bool answering = team == t.to;
    const auto& outPlayers = answering ? t.toPlayers : t.fromPlayers;
    const auto& inPlayers = answering ? t.fromPlayers : t.toPlayers;
    const auto& outPicks = answering ? t.toPicks : t.fromPicks;
    const auto& inPicks = answering ? t.fromPicks : t.toPicks;

    // players (#9 section 4): the roster after the trade against before, in the team's own view and horizon
    const std::vector<const Player*> before = roster_of(w, team);
    const std::vector<const Player*> mid = without_ids(before, outPlayers);
    const std::vector<const Player*> after = with_ids(w, mid, inPlayers);
    const double rvBefore = roster_value(w, team, before);
    const double rvMid = outPlayers.empty() ? rvBefore : roster_value(w, team, mid);
    const double rvAfter = inPlayers.empty() ? rvMid : roster_value(w, team, after);
    double givePlayers = rvBefore - rvMid, getPlayers = rvAfter - rvMid;
    // the owner's asking price on what goes out: public tags (a king's ransom .. for sale) and, for a deadline seller,
    // players whose value is mostly this season (veterans, expiring deals; young stars keep their price, section 10)
    if (!outPlayers.empty() && givePlayers > 0) {
        double num = 0, den = 0;
        for (const auto& id : outPlayers) {
            const Player* p = w.player(id);
            const double m = std::max(0.0, rvBefore - roster_value(w, team, without_ids(before, {id})));
            double ask = tag_reaction(w, id).ask * recent_trade_premium(w, *p);
            if (w.teams.at(team).selling) {
                const PlayerValue pv = player_value(w, team, *p);
                const double tot = pv.bySeason[0] + pv.bySeason[1] + pv.bySeason[2] + pv.bySeason[3];
                if (tot > 0 && pv.bySeason[0] / tot >= w.valuationData.at("value").value("sellerY1Share", 0.5)) ask *= T(w).at("deadline").at("sellerDiscount").get<double>();
            }
            num += m * ask;
            den += m;
        }
        if (den > 0) givePlayers *= num / den;
    }
    // roster slots: each extra body coming in costs the player cut to make room (in season) or a flat slot (offseason)
    int bodiesIn = 0, bodiesOut = 0;
    for (const auto& id : inPlayers) bodiesIn += w.player(id)->status == Status::Roster;
    for (const auto& id : outPlayers) bodiesOut += w.player(id)->status == Status::Roster;
    double slotCost = 0;
    if (bodiesIn > bodiesOut) {
        if (w.offseason_roster()) slotCost = (bodiesIn - bodiesOut) * E.value("slotCostOffseason", 0.5);
        else {
            std::vector<const Player*> sorted = after;
            std::stable_sort(sorted.begin(), sorted.end(), [&](const Player* a, const Player* b) { return w.value(*a, team) < w.value(*b, team); });
            for (int k = 0; k < bodiesIn - bodiesOut && k < static_cast<int>(sorted.size()); ++k)
                slotCost += std::max(0.0, rvAfter - roster_value(w, team, without_ids(after, {sorted[static_cast<std::size_t>(k)]->id})));
        }
    }
    // picks: out at full value; in with the Day 3 pile discount (section 4.3)
    double givePicks = 0, getPicks = 0;
    std::map<std::string, double> inPickValue;
    for (const auto& id : outPicks)
        for (const auto& pk : w.picks)
            if (pk.id == id) givePicks += pick_trade_value_in(w, team, pk, &t);
    std::map<int, std::vector<std::pair<double, std::string>>> day3In;
    const int day3From = E.value("day3FromRound", 4);
    for (const auto& id : inPicks)
        for (const auto& pk : w.picks)
            if (pk.id == id) {
                const double pv = pick_trade_value_in(w, team, pk, &t);
                inPickValue[id] = pv;
                if (pk.round >= day3From) day3In[pk.year].push_back({pv, id});
                else getPicks += pv;
            }
    const Json& pile = E.at("pileDiscount");
    const double soften = 1.0 + E.value("pileTradesPicksPerPoint", 0.03) * (w.teams.at(team).philosophy.get("trades_picks") - 10);
    for (auto& [year, list] : day3In) {
        int held = 0;
        for (const auto& pk : w.picks)
            if (pk.owner == team && pk.usedOn.empty() && pk.year == year && pk.round >= day3From && std::find(outPicks.begin(), outPicks.end(), pk.id) == outPicks.end()) ++held;
        const int own = w.draftData.rounds - day3From + 1; // its own one per Day 3 round
        std::sort(list.rbegin(), list.rend());             // the most valuable first: the least valuable take the steepest cut
        for (std::size_t i = 0; i < list.size(); ++i) {
            const int extra = held + static_cast<int>(i) + 1 - own;
            double m = 1.0;
            if (extra >= 1) {
                const double base = pile[static_cast<std::size_t>(std::min<int>(extra, static_cast<int>(pile.size())) - 1)].get<double>();
                m = std::clamp(1.0 - (1.0 - base) * soften, 0.0, 1.0);
            }
            getPicks += list[i].first * m;
            inPickValue[list[i].second] = list[i].first * m;
        }
    }
    // #146: a bad contract coming in is a burden; one going out is relief
    double burdenIn = 0, burdenOut = 0;
    for (const auto& id : inPlayers)
        if (const Player* p = w.player(id)) burdenIn += contract_burden(w, team, *p);
    for (const auto& id : outPlayers)
        if (const Player* p = w.player(id)) burdenOut += contract_burden(w, team, *p);
    v.give = givePlayers + givePicks + burdenIn;
    v.get = getPlayers + getPicks - slotCost + burdenOut;
    // AV6 (#9 section 9): the GM's trades rating: his judgement noise on what comes in (+/- up to noiseAtOne at
    // trades 1, none at 20), fixed for this proposal on this day
    {
        int trades = 10;
        const std::string gm = gm_of(w, team);
        for (const auto& st : w.st.staff)
            if (st.id == gm) trades = st.ratings[static_cast<std::size_t>(w.sd.rating("trades"))];
        std::string key = team + "/" + std::to_string(w.today);
        for (const auto* ids : {&t.fromPlayers, &t.toPlayers, &t.fromPicks, &t.toPicks})
            for (const auto& id : *ids) key += "/" + id;
        const double u = static_cast<double>(Rng::hash("judge/" + key) % 10000) / 10000.0 * 2.0 - 1.0;
        if (!w.fogOff) v.get *= 1.0 + u * E.value("noiseAtOne", 0.08) * (20 - trades) / 19.0; // (#62: judgement noise is fog)
    }

    const std::string other = answering ? t.from : t.to;
    // #86 point 3: a GM burned by a lopsided trade with the other side's GM asks a little more ("not again")
    const double margin = T(w).at("acceptMargin").get<double>() + rep_effect(w, other, "tradeCaution") + trade_history_margin(w, team, other);
    v.accept = v.get >= v.give * (1.0 + margin) && v.get > 0;
    v.reason = v.accept ? "fair" : v.get < v.give ? "giving_more" : "not_enough";
    v.why = v.accept ? "fair for us" : (v.get < v.give ? "we'd be giving more than we get" : "not enough over what we give");
    if (!v.accept && burdenIn > 0 && v.get > 0 && v.get >= (v.give - burdenIn) * (1.0 + margin)) {
        v.reason = "bad_contract";
        v.why = "his contract costs more than he brings: add something to take it on";
    }

    // the star floor (section 4.4): for a top player at his position, the package's two best assets >= the share of him
    for (const auto& id : outPlayers) {
        const Player* p = w.player(id);
        if (!top_at_position(w, team, *p, E.value("starTopShare", 0.03))) continue;
        const double star = player_value(w, team, *p, true).value;
        std::vector<double> assets;
        for (const auto& [pid, pv] : inPickValue) assets.push_back(pv);
        for (const auto& qid : inPlayers) assets.push_back(std::max(0.0, roster_value(w, team, with_ids(w, mid, {qid})) - rvMid));
        std::sort(assets.rbegin(), assets.rend());
        const double best2 = (assets.size() > 0 ? assets[0] : 0.0) + (assets.size() > 1 ? assets[1] : 0.0);
        if (best2 < E.value("starFloor", 0.5) * star) {
            v.accept = false;
            v.reason = "star_floor";
            v.why = "we need a difference-maker back, not volume";
        }
    }
    // the body count (section 10.4): never fewer healthy bodies at a group than it needs, counting who it can get now
    std::set<std::string> groups;
    for (const auto& id : outPlayers) groups.insert(w.player(id)->group);
    for (const auto& g : groups) {
        const int need = w.policy.minimumByGroup.count(g) ? w.policy.minimumByGroup.at(g) : 1;
        int have = 0;
        for (const Player* p : after) have += p->group == g && p->status == Status::Roster && !w.injured(*p);
        for (const Player* p : w.on_team(team, Status::PracticeSquad)) have += p->group == g;
        if (have >= need) continue;
        int now = 0; // free agents it could sign today (a cheap body at the group)
        for (const auto& p : w.st.players)
            if (p.status == Status::FreeAgent && p.group == g && p.overall >= replacement_level(w, g) - E.value("bodyGap", 8.0) && ++now >= need - have) break;
        if (have + now < need) {
            v.accept = false;
            v.reason = "body_count";
            v.why = "we'd have nobody to play " + g;
        }
    }
    return v;
}

TradeValuation answer_trade(World& w, const std::string& team, const TradeProposal& t)
{
    // #9 section 10.3: the same proposal within resendDays gets the same answer; a third identical one annoys the GM
    std::vector<std::string> parts = {t.from, t.to};
    for (const auto* v : {&t.fromPlayers, &t.toPlayers, &t.fromPicks, &t.toPicks}) {
        std::vector<std::string> s = *v;
        std::sort(s.begin(), s.end());
        std::string j;
        for (const auto& x : s) j += x + ",";
        parts.push_back(j);
    }
    std::string key;
    for (const auto& p : parts) key += p + "|";
    const Json& E = TV(w);
    const std::string calls = team + "|" + t.from;
    if (auto it = w.callsBlockedUntil.find(calls); it != w.callsBlockedUntil.end() && w.today < it->second) {
        TradeValuation v;
        v.reason = "not_taking_calls";
        v.why = "he isn't taking your calls";
        return v;
    }
    auto& m = w.tradeMemory[key];
    if (m.count > 0 && w.today - m.day <= E.value("resendDays", 7)) {
        ++m.count;
        if (m.count >= 3) {
            rep_event(w, t.from, "hard_ball");
            w.callsBlockedUntil[calls] = w.today + E.value("annoyedDays", 3);
        }
        TradeValuation v;
        v.accept = m.accept;
        v.give = m.give;
        v.get = m.get;
        v.why = m.why;
        v.reason = m.reason;
        return v;
    }
    const TradeValuation v = evaluate_trade(w, team, t);
    m.day = w.today;
    m.count = 1;
    m.accept = v.accept;
    m.give = v.give;
    m.get = v.get;
    m.why = v.why;
    m.reason = v.reason;
    return v;
}

std::string execute_trade(World& w, const TradeProposal& t)
{
    const std::string bad = check_trade(w, t);
    if (!bad.empty()) return bad;
    if (w.tradeGate && !w.tradeGate(w, t)) return "held for the user"; // ui-prototype: a game session's gate (once per trade)
    // #16 section 4: you told the owner he'd have his say on big moves: a trade giving away a first-round pick needs his yes
    if (!w.userTeam.empty() && (t.from == w.userTeam || t.to == w.userTeam)) {
        const auto& mine = t.from == w.userTeam ? t.fromPicks : t.toPicks;
        for (const auto& id : mine)
            for (const auto& pk : w.picks)
                if (pk.id == id && pk.round == 1) {
                    const std::string no = owner_big_move(w, w.userTeam, "trading away a first-round pick");
                    if (!no.empty()) return no;
                }
    }
    return execute_trade_leg(w, t);
}

std::string execute_trade_leg(World& w, const TradeProposal& t)
{
    if ((w.tradeReview || w.tradeTraces) && t.kind != "three_team") review_record(w, t); // #62: the referee's views, before anything moves
    const TradeValuation vf = evaluate_trade(w, t.from, t), vt = evaluate_trade(w, t.to, t);
    auto move = [&](const std::string& from, const std::string& to, const std::vector<std::string>& ids) {
        for (const auto& id : ids) {
            Player* p = w.player(id);
            // promises and tags broken by trading him away
            // #40 / #7 R1: tags are messages to other GMs only (no cost); a no-trade promise breaks when he's traded
            promise_traded(w, from, id);
            if (p->age >= 30) rep_event(w, from, "trades_veterans");
            // #42 A2: his agent remembers a trade right after he signed, and a granted request
            if (auto c = w.contracts.find(id); c != w.contracts.end() && c->second.signedDay > 0 && w.today - c->second.signedDay < 180) agent_event(w, id, from, "traded_after_signing");
            if (w.file(id).tradeRequested) agent_event(w, id, from, "trade_granted");
            record_acquisition(w, to, *p, "trade");
            move_contract_in_trade(w, from, to, id);
            PlayerFile& f = w.file(id);
            f.tag.clear();
            f.psProtected = false;
            f.tradedInDay = w.today;
            p->teamId = to;
            p->yearsWithTeam = 0;
            w.log_tx(to, "trade_acquire", id, "", from);
        }
    };
    std::vector<std::tuple<std::string, double, double>> pv;
    for (const auto* ids : {&t.fromPicks, &t.toPicks})
        for (const auto& id : *ids)
            for (const auto& pk : w.picks)
                if (pk.id == id) pv.emplace_back(id, pick_trade_value_in(w, t.from, pk, &t), pick_trade_value_in(w, t.to, pk, &t));
    move(t.from, t.to, t.fromPlayers);
    move(t.to, t.from, t.toPlayers);
    record_trade_grades(w, t.from, t.to, t.fromPlayers, t.toPlayers, vf.get, vf.give); // #72: graded for both sides
    if (!t.fromPicks.empty()) trade_picks(w, t.from, t.to, t.fromPicks);
    if (!t.toPicks.empty()) trade_picks(w, t.to, t.from, t.toPicks);
    for (const auto& [id, c] : t.conditions) set_pick_condition(w, id, c);
    TradeRecord rec;
    rec.day = w.today;
    rec.from = t.from;
    rec.to = t.to;
    rec.fromPlayers = t.fromPlayers;
    rec.toPlayers = t.toPlayers;
    rec.fromPicks = t.fromPicks;
    rec.toPicks = t.toPicks;
    rec.fromGive = vf.give;
    rec.fromGet = vf.get;
    rec.toGive = vt.give;
    rec.toGet = vt.get;
    rec.kind = t.kind == "three_team" ? t.kind : t.fromPlayers.empty() && t.toPlayers.empty() ? "picks" : t.kind; // #61: every leg of a three-team deal is that
    rec.pickValues = pv;
    rec.fromDirection = w.teams.at(t.from).direction; // #80
    rec.toDirection = w.teams.at(t.to).direction;
    w.trades.push_back(rec);
    if (t.kind != "three_team") w.log_tx(t.from, "trade", "", rec.kind + " trade with " + t.to, t.to); // #61: one log line per deal
    av_on_trade(w, t, vf.reason == "star_floor" || vt.reason == "star_floor"); // AV9 soak
    return "";
}

bool counter_offer(const World& w, TradeProposal& t)
{
    // add the proposer's picks (latest first), then players he can spare, until the other side accepts
    for (int guard = 0; guard < 8; ++guard) {
        if (evaluate_trade(w, t.to, t).accept) return check_trade(w, t).empty();
        if (static_cast<int>(t.fromPicks.size() + t.fromPlayers.size()) >= T(w).at("maxAssets").get<int>()) return false;
        const DraftPick* add = nullptr;
        for (const auto& pk : w.picks)
            if (pk.owner == t.from && pk.usedOn.empty() && pk.year >= w.upcoming_draft_year() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts &&
                std::find(t.fromPicks.begin(), t.fromPicks.end(), pk.id) == t.fromPicks.end() && (!add || pick_value(w, pk) < pick_value(w, *add)))
                add = &pk;
        if (!add) return false;
        // the smallest pick that closes the gap, else the biggest available
        const TradeValuation v = evaluate_trade(w, t.to, t);
        const double gap = v.give * (1.0 + T(w).at("acceptMargin").get<double>()) - v.get;
        const DraftPick* best = add;
        for (const auto& pk : w.picks)
            if (pk.owner == t.from && pk.usedOn.empty() && pk.year >= w.upcoming_draft_year() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts &&
                std::find(t.fromPicks.begin(), t.fromPicks.end(), pk.id) == t.fromPicks.end()) {
                const double pv = pick_trade_value(w, t.to, pk);
                const double bv = pick_trade_value(w, t.to, *best);
                if ((pv >= gap && (bv < gap || pv < bv)) || (bv < gap && pv > bv)) best = &pk;
            }
        t.fromPicks.push_back(best->id);
    }
    return false;
}

namespace {

// A side that would go over its roster limit sends its lowest-value player back as a throw-in (MG24M:
// real deals do; without it a team at 53 could never add a player).
void add_throw_ins(World& w, TradeProposal& t)
{
    const int lim = w.offseason_roster() ? w.rules.roster.offseasonRosterSize : w.rules.roster.rosterSize;
    for (int side = 0; side < 2; ++side) {
        const std::string& team = side == 0 ? t.from : t.to;
        auto& out = side == 0 ? t.fromPlayers : t.toPlayers;
        const auto& in = side == 0 ? t.toPlayers : t.fromPlayers;
        if (w.count(team, Status::Roster) - static_cast<int>(out.size()) + static_cast<int>(in.size()) <= lim) continue;
        const Player* c = cut_candidate(w, team);
        if (c && w.contracts.count(c->id) && std::find(out.begin(), out.end(), c->id) == out.end()) out.push_back(c->id);
    }
}

// Deadline sellers (MG24M): out-of-race teams shop veterans and expiring deals; contenders call.
int deadline_deals(World& w, Rng& r)
{
    const Json& D = T(w).at("deadline");
    for (auto& [id, tf] : w.teams) tf.selling = false;
    if (w.part() != "regular" || w.today > w.year.tradeDeadline || w.today < w.year.tradeDeadline - 7 * D.at("weeksBefore").get<int>()) return 0;
    const int cap = w.today == w.year.tradeDeadline ? T(w).value("deadlineDayMax", 10) : D.at("maxPerWeek").get<int>();
    std::vector<std::string> sellers, buyers;
    for (const auto& t : w.L.teams) {
        int games = 0;
        win_share(w, t.id, games);
        if (games < D.at("minGames").get<int>()) continue;
        // #9 section 2 / #10 section 1: this season's worth decides, whatever the GM's lean
        const SeasonOutlook o = season_outlook(w, t.id);
        // #80: a Rebuild / Blow it up team sells, a Win now / Contending team buys
        const bool seller = o.worth <= D.value("sellerWorth", 0.25) || direction_seller(w, t.id);
        if (w.today == w.year.tradeDeadline && o.odds < 0.1) { ++w.deadlineLongShots; w.deadlineLongShotSellers += seller; } // #62 soak
        if (seller) {
            sellers.push_back(t.id);
            w.teams.at(t.id).selling = true;
        } else if (o.odds >= D.value("buyerOdds", 0.5) || direction_buyer(w, t.id) || hot_seat_buyer(w, t.id)) buyers.push_back(t.id); // #125: All in buys
    }
    r.shuffle(sellers);
    int done = 0;
    const int s = cap_season(w);
    const int shops = w.today == w.year.tradeDeadline ? D.value("deadlineDayShops", 2) : 1; // AV9: deadline day is the busiest
    for (const auto& seller : sellers) {
        if (done >= cap) break;
        std::set<std::string> shopped;
        for (int k = 0; k < shops; ++k) {
        // his most tradeable veteran or expiring contract
        const Player* best = nullptr;
        double bestV = -1;
        for (const Player* p : w.on_team(seller, Status::Roster)) {
            auto c = w.contracts.find(p->id);
            if (c == w.contracts.end() || p->overall < D.at("minOverall").get<int>() || shopped.count(p->id)) continue;
            if (p->age < D.at("vetAge").get<int>() && c->second.last_real_season() != s) continue;
            const double v = player_trade_value(w, seller, *p, true);
            if (v > bestV) { bestV = v; best = p; }
        }
        if (!best) break;
        shopped.insert(best->id);
        // a contender who'd start him calls (the most aggressive first)
        std::vector<std::string> calls = buyers;
        std::stable_sort(calls.begin(), calls.end(), [&](const std::string& a, const std::string& b) {
            return w.teams.at(a).philosophy.get("win_now") + w.teams.at(a).philosophy.get("aggressive") > w.teams.at(b).philosophy.get("win_now") + w.teams.at(b).philosophy.get("aggressive");
        });
        for (const auto& buyer : calls) {
            if (role_scale(w, buyer, *best) < T(w).at("roleScale").at("starter").get<double>() - 1e-9) continue;
            TradeProposal t;
            t.from = buyer;
            t.to = seller;
            t.toPlayers = {best->id};
            t.kind = "deadline";
            add_throw_ins(w, t);
            if (!counter_offer(w, t)) {
                if (try_three_team(w, t)) { ++done; break; } // #61 A2: a third team unblocks it
                continue;
            }
            const TradeValuation mine = evaluate_trade(w, buyer, t);
            if (mine.get < mine.give * 0.9 || mine.reason == "star_floor" || mine.reason == "body_count") continue;
            if (!w.userTeam.empty() && t.to == w.userTeam) { offer_to_user(w, t); ++done; break; } // #40 A6: an offer to you
            if (execute_trade(w, t).empty()) { ++done; break; }
        }
        }
    }
    return done;
}

// Depth trades (MG24M): a backup elsewhere who'd start or rotate here, for a late pick.
int depth_trades(World& w, Rng& r)
{
    const Json& D = T(w).at("depth");
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams) teams.push_back(t.id);
    r.shuffle(teams);
    int done = 0;
    for (const auto& team : teams) {
        if (done >= D.at("maxPerWeek").get<int>()) break;
        if (!r.chance(D.at("chance").get<double>() * w.teams.at(team).philosophy.get("aggressive") / 10.0 * hot_seat_activity(w, team))) continue;
        const std::string need = top_need(w, team); // AV7: the audit's most urgent open need
        if (need.empty()) continue;
        const Player* target = nullptr;
        double best = -1;
        for (const auto& p : w.st.players) {
            if (p.status != Status::Roster || p.teamId.empty() || p.teamId == team || p.group != need || p.overall < D.at("minOverall").get<int>()) continue;
            if (!w.contracts.count(p.id) || role_scale(w, p.teamId, p) > T(w).at("roleScale").at("firstBackup").get<double>() + 1e-9) continue;
            if (role_scale(w, team, p) < T(w).at("roleScale").at("starter").get<double>() - 1e-9) continue;
            const double v = p.overall + r.unit() * 4;
            if (v > best) { best = v; target = &p; }
        }
        if (!target) continue;
        // AV7: every open channel competes; a free agent nearly as good costs only money
        if (best_free_agent_value(w, team, need) >= w.value(*target, team) - T(w).value("faChannelMargin", 2.0)) continue;
        TradeProposal t;
        t.from = team;
        t.to = target->teamId;
        t.toPlayers = {target->id};
        add_throw_ins(w, t);
        if (!counter_offer(w, t)) continue;
        const TradeValuation mine = evaluate_trade(w, team, t);
        if (mine.get < mine.give * 0.95 || mine.reason == "star_floor" || mine.reason == "body_count") continue;
        if (!w.userTeam.empty() && t.to == w.userTeam) { offer_to_user(w, t); ++done; continue; } // #40 A6: an offer to you
        if (execute_trade(w, t).empty()) ++done;
    }
    return done;
}

// Cap dumps (MG24M): a cap-tight team moves its most overpaid player to a team with room.
int cap_dumps(World& w)
{
    const Json& C = T(w).at("capDump");
    if (w.regular_or_playoffs()) return 0;
    const int s = cap_season(w);
    const Money cap = league_cap(w, s);
    int done = 0;
    for (const auto& t : w.L.teams) {
        if (done >= C.at("maxPerWeek").get<int>()) break;
        if (static_cast<double>(cap_room(w, t.id, s)) >= C.at("tightShare").get<double>() * static_cast<double>(cap)) continue;
        const Player* worst = nullptr;
        double worstExcess = C.at("minExcessM").get<double>() * 1e6;
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            auto c = w.contracts.find(p->id);
            if (c == w.contracts.end() || c->second.kind == "rookie") continue;
            const double excess = static_cast<double>(release_saving(w, p->id) - minimum_salary(w, 0, s));
            if (excess < worstExcess || cap_hit(w, c->second, s) <= market_apy(w, *p, s)) continue;
            worstExcess = excess;
            worst = p;
        }
        if (!worst) continue;
        const Money hit = cap_hit(w, w.contracts.at(worst->id), s);
        for (const auto& o : w.L.teams) {
            if (o.id == t.id) continue;
            if (static_cast<double>(cap_room(w, o.id, s)) < static_cast<double>(hit) + C.at("takerRoomShare").get<double>() * static_cast<double>(cap)) continue;
            const double role = role_scale(w, o.id, *worst);
            if (role < T(w).at("roleScale").at("firstBackup").get<double>() - 1e-9) continue;
            TradeProposal tp;
            tp.from = t.id;
            tp.to = o.id;
            tp.fromPlayers = {worst->id};
            tp.kind = "cap_dump";
            if (role < T(w).at("roleScale").at("starter").get<double>() - 1e-9) {
                // only a backup there: attach the latest late-round pick
                const DraftPick* sweet = nullptr;
                for (const auto& pk : w.picks)
                    if (pk.owner == t.id && pk.usedOn.empty() && pk.round >= C.at("sweetenerFromRound").get<int>() && pk.year >= w.upcoming_draft_year() &&
                        pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts && (!sweet || pk.round > sweet->round || (pk.round == sweet->round && pk.year > sweet->year)))
                        sweet = &pk;
                if (!sweet) continue;
                tp.fromPicks = {sweet->id};
            }
            if (!check_trade(w, tp).empty() || !evaluate_trade(w, o.id, tp).accept) continue;
            // #40 (#9 star floor): like every other AI trade, never dump a star the team itself rates top at his position
            // (a newly tagged star's tag can sit over his market)
            if (evaluate_trade(w, t.id, tp).reason == "star_floor") break;
            if (execute_trade(w, tp).empty()) { ++done; break; }
        }
    }
    return done;
}

} // namespace

void ai_trade_week(World& w)
{
    if (!trading_window(w)) return;
    Rng r = w.rng("trade-week");
    deadline_deals(w, r);
    cap_dumps(w);
    depth_trades(w, r);
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams) teams.push_back(t.id);
    r.shuffle(teams);
    int done = 0;
    for (const auto& team : teams) {
        if (done >= T(w).at("maxPerWeek").get<int>()) break;
        const Philosophy& ph = w.teams.at(team).philosophy;
        if (!r.chance(T(w).at("callChance").get<double>() * ph.get("aggressive") / 10.0 * hot_seat_activity(w, team))) continue; // #125
        // the most urgent open need from the weekly audit (AV7), and the best player another team would listen on there
        const std::string need = top_need(w, team);
        if (need.empty()) continue;
        const Player* target = nullptr;
        double best = -1;
        for (const auto& p : w.st.players) {
            if (p.status != Status::Roster || p.teamId.empty() || p.teamId == team || p.group != need) continue;
            const TagReaction tr = tag_reaction(w, p.id);
            const double score = player_trade_value(w, team, p, false) * tr.offerRate * (0.5 + r.unit());
            if (score > best) { best = score; target = &p; }
        }
        if (!target) continue;
        if (best_free_agent_value(w, team, need) >= w.value(*target, team) - T(w).value("faChannelMargin", 2.0)) continue; // AV7: the cheaper channel
        TradeProposal t;
        t.from = team;
        t.to = target->teamId;
        t.toPlayers = {target->id};
        add_throw_ins(w, t);
        if (!counter_offer(w, t)) {
            if (try_three_team(w, t)) { ++done; continue; } // #61 A2: a third team unblocks it
            // AV8 (#10 section 6): dead talks can leak
            add_rumour(w, team, target->id, "trade_talks", 0.1, w.L.team(team).fullName + " asked " + w.L.team(target->teamId).fullName + " about " + target->position + " " + target->name(), target->teamId);
            continue;
        }
        // the proposer must still like it
        {
            const TradeValuation mine = evaluate_trade(w, team, t); // the proposer must still like it, and never breaks its own star floor or body count
            if ((!mine.accept && mine.get < mine.give * 0.9) || mine.reason == "star_floor" || mine.reason == "body_count") continue;
        }
        if (!w.userTeam.empty() && t.to == w.userTeam) { offer_to_user(w, t); ++done; continue; } // #40 A6: an offer to you
        if (execute_trade(w, t).empty()) ++done;
    }
}

std::vector<ScoutReportLine> pro_scout_report(const World& w, const std::string& team)
{
    std::vector<ScoutReportLine> out;
    // the head pro scout's read is as good as his pro-scouting ratings
    double skill = 10;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Pro scout") skill = (s.ratings[static_cast<std::size_t>(w.sd.rating("sc_technique"))] + s.ratings[static_cast<std::size_t>(w.sd.rating("sc_athleticism"))]) / 2.0;
    auto noise = [&](const std::string& key) {
        const double u = static_cast<double>(Rng::hash(team + "/scout/" + key + "/" + std::to_string(w.today / 7)) % 1000) / 1000.0 - 0.5;
        return 1.0 + u * (1.0 - skill / 20.0) * 0.8;
    };
    // available: tagged for sale / listening
    for (const auto& p : w.st.players) {
        if (p.teamId.empty() || p.teamId == team || p.status != Status::Roster) continue;
        const std::string& tg = tag_of(w, p.id);
        if (tg != "for_sale" && tg != "listening") continue;
        out.push_back({"available", p.teamId, p.id, p.name() + " (" + p.position + ", " + std::to_string(p.age) + ") is " + (tg == "for_sale" ? "for sale" : "available if the price is right"),
                       player_trade_value(w, p.teamId, p, true) * noise(p.id)});
    }
    // cap trouble
    const int s = cap_season(w);
    for (const auto& t : w.L.teams) {
        if (t.id == team) continue;
        const Money next = team_cap_used(w, t.id, s + 1), cap = next_cap_budget(w, t.id);
        if (static_cast<double>(next) > T(w).at("capTroubleShare").get<double>() * static_cast<double>(cap)) {
            const double over = static_cast<double>(next - cap * 95 / 100) * noise(t.id + "cap") / 1e6;
            char buf[160];
            std::snprintf(buf, sizeof buf, "%s must clear about $%.0fM before next season", t.fullName.c_str(), std::max(1.0, over));
            out.push_back({"cap_trouble", t.id, "", buf, 0});
        }
    }
    // shopping: teams with cap room and a thin position
    for (const auto& t : w.L.teams) {
        if (t.id == team) continue;
        int thin = 0;
        std::string g;
        for (const auto& [grp, n] : w.gen.rosterShape)
            if (need_gap(w, t.id, grp) > thin) { thin = need_gap(w, t.id, grp); g = grp; }
        if (thin >= 2 && cap_room(w, t.id, s) > league_cap(w, s) / 20) out.push_back({"shopping", t.id, "", t.fullName + " are looking for help at " + g, 0});
    }
    // targets at our need positions
    std::vector<std::pair<double, const Player*>> tg;
    for (const auto& p : w.st.players)
        if (p.status == Status::Roster && !p.teamId.empty() && p.teamId != team && need_gap(w, team, p.group) > 0 && p.age <= 30)
            tg.push_back({player_trade_value(w, team, p, false), &p});
    std::sort(tg.begin(), tg.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    for (std::size_t i = 0; i < tg.size() && static_cast<int>(i) < T(w).at("reportTargets").get<int>(); ++i)
        out.push_back({"target", tg[i].second->teamId, tg[i].second->id, "Recommend: " + tg[i].second->name() + " (" + tg[i].second->position + ") would fill a need",
                       player_trade_value(w, tg[i].second->teamId, *tg[i].second, true) * noise(tg[i].second->id)});
    return out;
}

} // namespace fmgmt
