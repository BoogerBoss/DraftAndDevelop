#include "footballmgmt/trades.h"
#include "footballmgmt/class_tiers.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/knowledge.h"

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

int need_gap(const World& w, const std::string& team, const std::string& group)
{
    auto it = w.gen.rosterShape.find(group);
    if (it == w.gen.rosterShape.end()) return 0;
    int have = 0;
    for (const Player* p : w.on_team(team, Status::Roster)) have += p->group == group && p->age <= 31;
    return it->second - have;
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
    const Json& pv = T(w).at("playerValue");
    const Belief b = risk_read(w, team, p); // the team's read at its GM's quantile, never the truth (FS8; #9 section 3)
    double eo = b.overall;
    if (p.age <= pv.at("youngAge").get<int>()) eo += pv.at("headroomShare").get<double>() * std::max(0.0, b.potential - b.overall);
    eo += draft_role(w.pd, p).adj; // MG22B: a slot-only receiver or a nose tackle is worth a little less (the group is in the market share below)
    double v = pv.at("unit").get<double>() * std::pow(pv.at("growth").get<double>(), (eo - pv.at("pivot").get<double>()) / pv.at("step").get<double>());
    // position
    auto ts = w.market.topShare.find(pos_key(p));
    v *= std::pow((ts == w.market.topShare.end() ? 0.05 : ts->second) / T(w).at("position").at("reference").get<double>(), T(w).at("position").at("exponent").get<double>());
    // age (win-now GMs mind it less)
    const Philosophy& ph = w.teams.at(team).philosophy;
    const Json& ag = T(w).at("age");
    const double perYear = ag.at("perYear").get<double>() * (1.0 - (ph.get("win_now") - 10) * 0.04);
    v *= std::max(ag.at("floor").get<double>(), 1.0 - perYear * std::max(0, p.age - ag.at("from").get<int>()));
    // contract surplus
    if (auto c = w.contracts.find(p.id); c != w.contracts.end()) {
        const int s = cap_season(w);
        const Money market = market_apy(w, p, s);
        double surplus = 0;
        int years = 0;
        for (const auto& y : c->second.years)
            if (y.season >= s && !y.isVoid && !y.option) { surplus += static_cast<double>(market - cap_hit(w, c->second, y.season)); ++years; }
        const double mx = T(w).at("contract").at("max");
        if (market > 0) v *= 1.0 + std::clamp(surplus / (3.0 * static_cast<double>(market)), -mx, mx);
    }
    // the role he'd have there, need and scheme fit (MG24M; the owner reads his own roster the same way)
    v *= role_scale(w, team, p);
    // a deadline seller lets veterans and expiring deals go cheaper
    if (asOwner && w.teams.at(team).selling && p.age >= T(w).at("deadline").at("vetAge").get<int>()) v *= T(w).at("deadline").at("sellerDiscount").get<double>();
    v *= 1.0 + (ph.get("win_now") - 10) * T(w).at("winNowPerPoint").get<double>();
    // the owner's asking price follows the public tag (Franchise player = a king's ransom, For sale = cheaper)
    if (asOwner) v *= tag_reaction(w, p.id).ask;
    return v;
}

double pick_trade_value(const World& w, const std::string& team, const DraftPick& pk)
{
    const Philosophy& ph = w.teams.at(team).philosophy;
    double v = pick_value(w, pk, false, team) * (1.0 + pick_class_adj(w, team, pk)); // MG24M: its own view of the class tier and of future picks
    v *= 1.0 - (ph.get("win_now") - 10) * T(w).at("winNowPerPoint").get<double>();
    v *= 1.0 - (ph.get("trades_picks") - 10) * T(w).at("tradesPicksPerPoint").get<double>();
    return std::max(0.0, v);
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
        }
    for (const auto& [side, ids] : {std::pair{t.from, t.fromPicks}, std::pair{t.to, t.toPicks}})
        for (const auto& id : ids) {
            bool ok = false;
            for (const auto& pk : w.picks)
                if (pk.id == id) ok = pk.owner == side && pk.usedOn.empty() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts && pk.year >= w.upcoming_draft_year();
            if (!ok) return "pick " + id + " can't be traded by " + side;
        }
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

TradeValuation evaluate_trade(const World& w, const std::string& team, const TradeProposal& t)
{
    TradeValuation v;
    const bool answering = team == t.to;
    const auto& outPlayers = answering ? t.toPlayers : t.fromPlayers;
    const auto& inPlayers = answering ? t.fromPlayers : t.toPlayers;
    const auto& outPicks = answering ? t.toPicks : t.fromPicks;
    const auto& inPicks = answering ? t.fromPicks : t.toPicks;
    for (const auto& id : outPlayers) v.give += player_trade_value(w, team, *w.player(id), true);
    for (const auto& id : inPlayers) v.get += player_trade_value(w, team, *w.player(id), false);
    for (const auto& id : outPicks)
        for (const auto& pk : w.picks)
            if (pk.id == id) v.give += pick_trade_value(w, team, pk);
    for (const auto& id : inPicks)
        for (const auto& pk : w.picks)
            if (pk.id == id) v.get += pick_trade_value(w, team, pk);
    const std::string other = answering ? t.from : t.to;
    const double margin = T(w).at("acceptMargin").get<double>() + rep_effect(w, other, "tradeCaution");
    v.accept = v.get >= v.give * (1.0 + margin) && v.get > 0;
    v.why = v.accept ? "fair for us" : (v.get < v.give ? "we'd be giving more than we get" : "not enough over what we give");
    return v;
}

std::string execute_trade(World& w, const TradeProposal& t)
{
    const std::string bad = check_trade(w, t);
    if (!bad.empty()) return bad;
    const TradeValuation vf = evaluate_trade(w, t.from, t), vt = evaluate_trade(w, t.to, t);
    auto move = [&](const std::string& from, const std::string& to, const std::vector<std::string>& ids) {
        for (const auto& id : ids) {
            Player* p = w.player(id);
            // promises and tags broken by trading him away
            const std::string& tg = tag_of(w, id);
            if (tg == "not_for_sale" || tg == "franchise_player" || tg == "cornerstone") {
                const TagDef* td = w.depthData.tag(tg);
                w.teams[from].brokenPromises += td ? td->breakCost : 2;
                rep_event(w, from, "breaks_promises");
                w.log_tx(from, "tag_broken", id, (td ? td->label : tg) + ": traded");
            }
            for (auto& pr : w.promises)
                if (pr.playerId == id && pr.team == from && pr.kind == "no_trade" && !pr.resolved) {
                    pr.resolved = true;
                    pr.kept = false;
                    rep_event(w, from, "breaks_promises");
                }
            if (p->age >= 30) rep_event(w, from, "trades_veterans");
            record_acquisition(w, to, *p, "trade");
            move_contract_in_trade(w, from, to, id);
            PlayerFile& f = w.file(id);
            f.tag.clear();
            f.psProtected = false;
            p->teamId = to;
            p->yearsWithTeam = 0;
            w.log_tx(to, "trade_acquire", id, "", from);
        }
    };
    std::vector<std::tuple<std::string, double, double>> pv;
    for (const auto* ids : {&t.fromPicks, &t.toPicks})
        for (const auto& id : *ids)
            for (const auto& pk : w.picks)
                if (pk.id == id) pv.emplace_back(id, pick_trade_value(w, t.from, pk), pick_trade_value(w, t.to, pk));
    move(t.from, t.to, t.fromPlayers);
    move(t.to, t.from, t.toPlayers);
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
    rec.kind = t.fromPlayers.empty() && t.toPlayers.empty() ? "picks" : t.kind;
    rec.pickValues = pv;
    w.trades.push_back(rec);
    w.log_tx(t.from, "trade", "", rec.kind + " trade with " + t.to, t.to);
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
        const double ws = win_share(w, t.id, games);
        if (games < D.at("minGames").get<int>()) continue;
        const Philosophy& ph = w.teams.at(t.id).philosophy;
        if (ws <= D.at("sellerMaxWinPct").get<double>() || (ph.get("win_now") <= D.at("rebuildMaxWinNow").get<int>() && ws < 0.5)) {
            sellers.push_back(t.id);
            w.teams.at(t.id).selling = true;
        } else if (ws >= D.at("buyerMinWinPct").get<double>()) buyers.push_back(t.id);
    }
    r.shuffle(sellers);
    int done = 0;
    const int s = cap_season(w);
    for (const auto& seller : sellers) {
        if (done >= cap) break;
        // his most tradeable veteran or expiring contract
        const Player* best = nullptr;
        double bestV = -1;
        for (const Player* p : w.on_team(seller, Status::Roster)) {
            auto c = w.contracts.find(p->id);
            if (c == w.contracts.end() || p->overall < D.at("minOverall").get<int>()) continue;
            if (p->age < D.at("vetAge").get<int>() && c->second.last_real_season() != s) continue;
            const double v = player_trade_value(w, seller, *p, true);
            if (v > bestV) { bestV = v; best = p; }
        }
        if (!best) continue;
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
            if (!counter_offer(w, t)) continue;
            const TradeValuation mine = evaluate_trade(w, buyer, t);
            if (mine.get < mine.give * 0.9) continue;
            if (execute_trade(w, t).empty()) { ++done; break; }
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
        if (!r.chance(D.at("chance").get<double>() * w.teams.at(team).philosophy.get("aggressive") / 10.0)) continue;
        std::string need;
        int gap = 0;
        for (const auto& [g, n] : w.gen.rosterShape)
            if (need_gap(w, team, g) > gap) { gap = need_gap(w, team, g); need = g; }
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
        TradeProposal t;
        t.from = team;
        t.to = target->teamId;
        t.toPlayers = {target->id};
        add_throw_ins(w, t);
        if (!counter_offer(w, t)) continue;
        const TradeValuation mine = evaluate_trade(w, team, t);
        if (mine.get < mine.give * 0.95) continue;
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
        if (!r.chance(T(w).at("callChance").get<double>() * ph.get("aggressive") / 10.0)) continue;
        // the neediest position, and the best player another team would listen on there
        std::string need;
        int gap = 0;
        for (const auto& [g, n] : w.gen.rosterShape)
            if (need_gap(w, team, g) > gap) { gap = need_gap(w, team, g); need = g; }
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
        TradeProposal t;
        t.from = team;
        t.to = target->teamId;
        t.toPlayers = {target->id};
        add_throw_ins(w, t);
        if (!counter_offer(w, t)) continue;
        // the proposer must still like it
        if (!evaluate_trade(w, team, t).accept && evaluate_trade(w, team, t).get < evaluate_trade(w, team, t).give * 0.9) continue;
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
