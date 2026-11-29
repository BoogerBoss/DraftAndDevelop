#include "footballmgmt/trade3.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/audit.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/rng.h"
#include "footballmgmt/trade_tools.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {

const Json& S3(const World& w) { return w.dir.cached("trades/three_team.json"); }
double num(const Json& j, const char* k, double d) { return j.contains(k) ? j.at(k).get<double>() : d; }

bool has(const std::vector<std::string>& v, const std::string& x) { return std::find(v.begin(), v.end(), x) != v.end(); }

const DraftPick* pick_of(const World& w, const std::string& id)
{
    for (const auto& pk : w.picks)
        if (pk.id == id) return &pk;
    return nullptr;
}

bool tradeable_pick(const World& w, const DraftPick& pk, const std::string& owner)
{
    return pk.owner == owner && pk.usedOn.empty() && pk.year >= w.upcoming_draft_year() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts;
}

// the cap a contract brings in this season (as check_trade counts it)
Money incoming_hit(const World& w, const std::string& id, int s)
{
    const Contract& c = w.contracts.at(id);
    const ContractYear* y = c.year(s);
    return y ? y->base + y->rosterBonus + y->workoutBonus + y->ltbe : 0;
}

// what leaves the books when he's traded: the cap hit minus the proration that accelerates (as check_trade counts it)
Money leaving_saves(const World& w, const std::string& id, int s)
{
    const Contract& c = w.contracts.at(id);
    Money m = cap_hit(w, c, s);
    for (const auto& y : c.years)
        if (y.season >= s && (y.season == s || w.today < day_number(s, 6, 1))) m -= y.proration;
    return m;
}

// a team's cap after a set of players comes in and goes out
Money cap_after(const World& w, const std::string& team, const std::vector<std::string>& in, const std::vector<std::string>& out)
{
    const int s = cap_season(w);
    Money m = team_cap_used(w, team, s);
    for (const auto& id : in) m += incoming_hit(w, id, s);
    for (const auto& id : out) m -= leaving_saves(w, id, s);
    return m;
}

double role_of(const World& w, const char* k) { return w.tradeData.at("roleScale").at(k).get<double>(); }

int deals_this_season(const World& w)
{
    int n = 0;
    for (const auto& d : w.threeTeamDeals) n += d.day >= w.year.start;
    return n;
}

bool user_in(const World& w, const ThreeTeamDeal& d) { return !w.userTeam.empty() && has(d.teams, w.userTeam); }

// the user's delegated GM may answer for him when the deal is within his limits
bool delegated_ok(const World& w, const ThreeTeamDeal& d)
{
    auto it = w.delegationLimits.find(w.userTeam);
    if (it == w.delegationLimits.end() || !it->second.on) return false;
    return !needs_approval_trade(w, w.userTeam, three_team_side(w, d, w.userTeam));
}

// the side the proposer of `t` would like best (its get - give)
double proposer_net(const World& w, const ThreeTeamDeal& d, const std::string& team)
{
    const TradeValuation v = evaluate_trade(w, team, three_team_side(w, d, team));
    return v.get - v.give;
}

ThreeTeamDeal from_two(const TradeProposal& t, const std::string& third, const std::string& why)
{
    ThreeTeamDeal d;
    d.teams = {t.from, t.to, third};
    d.why = why;
    for (const auto& id : t.fromPlayers) d.legs.push_back({id, false, t.from, t.to});
    for (const auto& id : t.toPlayers) d.legs.push_back({id, false, t.to, t.from});
    for (const auto& id : t.fromPicks) d.legs.push_back({id, true, t.from, t.to});
    for (const auto& id : t.toPicks) d.legs.push_back({id, true, t.to, t.from});
    return d;
}

std::vector<std::string> players_of(const ThreeTeamDeal& d, const std::string& team, bool in)
{
    std::vector<std::string> v;
    for (const auto& l : d.legs)
        if (!l.pick && (in ? l.to : l.from) == team) v.push_back(l.asset);
    return v;
}

// a team that would end over its roster limit sends its least valuable spare player to a team in the deal with room
// (two-team trades do the same with a throw-in, MG24M; without it a team at 53 could never take a player)
void balance_rosters(const World& w, ThreeTeamDeal& d)
{
    const int lim = w.offseason_roster() ? w.rules.roster.offseasonRosterSize : w.rules.roster.rosterSize;
    auto after = [&](const std::string& x) {
        int n = w.count(x, Status::Roster);
        for (const auto& l : d.legs) {
            if (l.pick) continue;
            const Player* p = w.player(l.asset);
            if (!p || p->status != Status::Roster) continue;
            n += (l.to == x) - (l.from == x);
        }
        return n;
    };
    for (int guard = 0; guard < 3; ++guard) {
        bool moved = false;
        for (const auto& x : d.teams) {
            if (after(x) <= lim) continue;
            std::string to;
            for (const auto& y : d.teams)
                if (y != x && after(y) < lim && (to.empty() || after(y) < after(to))) to = y;
            if (to.empty()) return;
            const Player* c = nullptr;
            for (const Player* p : w.on_team(x, Status::Roster)) {
                bool inDeal = false;
                for (const auto& l : d.legs) inDeal |= l.asset == p->id;
                if (inDeal || !w.contracts.count(p->id) || w.contracts.at(p->id).noTrade) continue;
                if (!c || w.value(*p, x) < w.value(*c, x)) c = p;
            }
            if (!c) return;
            d.legs.push_back({c->id, false, x, to});
            moved = true;
        }
        if (!moved) return;
    }
}

// A2 salary: the team over the cap moves one of its own contracts to a third team with room and a role for him
void salary_fixes(const World& w, const TradeProposal& t, std::vector<ThreeTeamDeal>& out, int max)
{
    const Json& C = S3(w).at("salary");
    const int s = cap_season(w);
    const Money cap = league_cap(w, s);
    for (const std::string& x : {t.from, t.to}) {
        const auto& in = x == t.from ? t.toPlayers : t.fromPlayers;
        const auto& outIds = x == t.from ? t.fromPlayers : t.toPlayers;
        const Money over = cap_after(w, x, in, outIds) - cap_limit(w, x, s);
        if (over <= 0) continue;
        // his contracts that would clear it, the least valuable to him per dollar saved first
        std::vector<std::pair<double, const Player*>> dumps;
        for (const Player* p : w.on_team(x, Status::Roster)) {
            if (has(outIds, p->id) || !w.contracts.count(p->id) || w.contracts.at(p->id).noTrade) continue;
            const Money save = leaving_saves(w, p->id, s);
            if (save < over) continue;
            if (top_at_position(w, x, *p, w.valuationData.at("trades").value("starTopShare", 0.03))) continue;
            dumps.push_back({w.value(*p, x) / std::max(1.0, static_cast<double>(save) / 1e6), p});
        }
        std::stable_sort(dumps.begin(), dumps.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
        if (dumps.size() > static_cast<std::size_t>(num(C, "players", 3))) dumps.resize(static_cast<std::size_t>(num(C, "players", 3)));
        for (const auto& [score, p] : dumps) {
            const Money hit = incoming_hit(w, p->id, s);
            // takers: room for him and a role, the most room first
            std::vector<std::pair<Money, std::string>> takers;
            for (const auto& o : w.L.teams) {
                if (o.id == t.from || o.id == t.to) continue;
                if (static_cast<double>(cap_room(w, o.id, s)) < static_cast<double>(hit) + num(C, "takerRoomShare", 0.02) * static_cast<double>(cap)) continue;
                if (trade_role_scale(w, o.id, *p) < role_of(w, "firstBackup") - 1e-9) continue;
                takers.push_back({cap_room(w, o.id, s), o.id});
            }
            std::stable_sort(takers.begin(), takers.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            if (takers.size() > static_cast<std::size_t>(num(S3(w), "candidates", 4))) takers.resize(static_cast<std::size_t>(num(S3(w), "candidates", 4)));
            for (const auto& [room, c] : takers) {
                ThreeTeamDeal d = from_two(t, c, "salary");
                d.legs.push_back({p->id, false, x, c});
                // only a backup there: a late pick goes with him
                if (trade_role_scale(w, c, *p) < role_of(w, "starter") - 1e-9) {
                    const DraftPick* sweet = nullptr;
                    for (const auto& pk : w.picks)
                        if (tradeable_pick(w, pk, x) && pk.round >= num(C, "sweetenerFromRound", 5) && !has(t.fromPicks, pk.id) && !has(t.toPicks, pk.id) &&
                            (!sweet || pk.round > sweet->round || (pk.round == sweet->round && pk.year > sweet->year)))
                            sweet = &pk;
                    if (!sweet) continue;
                    d.legs.push_back({sweet->id, true, x, c});
                }
                balance_rosters(w, d);
                if (check_three_team(w, d).empty() && three_team_accepted(w, d)) {
                    out.push_back(d);
                    if (static_cast<int>(out.size()) >= max) return;
                    break; // one taker per dumped contract
                }
            }
        }
    }
}

// A2 asset: the seller wants more than the buyer can add; a third team sends picks to the seller for one of the
// buyer's spare players it would start
void asset_fixes(const World& w, const TradeProposal& t, std::vector<ThreeTeamDeal>& out, int max)
{
    const Json& A = S3(w).at("asset");
    const std::string& buyer = t.from;
    const std::string& seller = t.to;
    std::vector<const Player*> spare;
    for (const Player* p : w.on_team(buyer, Status::Roster)) {
        if (has(t.fromPlayers, p->id) || !w.contracts.count(p->id) || w.contracts.at(p->id).noTrade) continue;
        if (trade_role_scale(w, buyer, *p) > role_of(w, "firstBackup") + 1e-9) continue; // a starter he keeps
        spare.push_back(p);
    }
    std::stable_sort(spare.begin(), spare.end(), [&](const Player* a, const Player* b) { return w.value(*a, buyer) > w.value(*b, buyer); });
    if (spare.size() > static_cast<std::size_t>(num(A, "players", 4))) spare.resize(static_cast<std::size_t>(num(A, "players", 4)));
    for (const Player* p : spare) {
        std::vector<std::pair<double, std::string>> takers; // by the role he'd have there
        for (const auto& o : w.L.teams) {
            if (o.id == buyer || o.id == seller) continue;
            if (!need_open(w, o.id, p->group) || trade_role_scale(w, o.id, *p) < role_of(w, "starter") - 1e-9) continue;
            takers.push_back({trade_role_scale(w, o.id, *p), o.id});
        }
        std::stable_sort(takers.begin(), takers.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        if (takers.size() > static_cast<std::size_t>(num(S3(w), "candidates", 4))) takers.resize(static_cast<std::size_t>(num(S3(w), "candidates", 4)));
        for (const auto& [role, c] : takers) {
            ThreeTeamDeal d = from_two(t, c, "asset");
            d.legs.push_back({p->id, false, buyer, c});
            // the third team's picks to the seller, the smallest first, until the seller accepts
            std::vector<const DraftPick*> pks;
            for (const auto& pk : w.picks)
                if (tradeable_pick(w, pk, c)) pks.push_back(&pk);
            std::stable_sort(pks.begin(), pks.end(), [&](const DraftPick* a, const DraftPick* b) { return pick_value(w, *a) < pick_value(w, *b); });
            bool ok = false;
            for (int k = 0; k < static_cast<int>(num(A, "maxPicks", 3)) && !pks.empty(); ++k) {
                // the smallest pick that closes the seller's gap, else the biggest of the smallest few
                const TradeValuation sv = evaluate_trade(w, seller, three_team_side(w, d, seller));
                const double gapV = sv.give * (1.0 + w.tradeData.at("acceptMargin").get<double>()) - sv.get;
                std::size_t pick = pks.size() - 1;
                for (std::size_t i = 0; i < pks.size(); ++i)
                    if (pick_trade_value(w, seller, *pks[i]) >= gapV) { pick = i; break; }
                d.legs.push_back({pks[pick]->id, true, c, seller});
                pks.erase(pks.begin() + static_cast<std::ptrdiff_t>(pick));
                if (evaluate_trade(w, seller, three_team_side(w, d, seller)).accept) { ok = true; break; }
            }
            if (ok) balance_rosters(w, d);
            if (ok && check_three_team(w, d).empty() && three_team_accepted(w, d)) {
                out.push_back(d);
                if (static_cast<int>(out.size()) >= max) return;
                break;
            }
        }
    }
}

} // namespace

TradeProposal three_team_side(const World& w, const ThreeTeamDeal& d, const std::string& team)
{
    (void)w;
    TradeProposal t;
    t.to = team;
    t.kind = "three_team";
    std::map<std::string, int> sends;
    for (const auto& l : d.legs) {
        if (l.to == team) {
            ++sends[l.from];
            (l.pick ? t.fromPicks : t.fromPlayers).push_back(l.asset);
        } else if (l.from == team) {
            (l.pick ? t.toPicks : t.toPlayers).push_back(l.asset);
        }
    }
    // the other side: the team that sends it the most (the first other team when none does)
    int best = -1;
    for (const auto& x : d.teams)
        if (x != team && sends[x] > best) { best = sends[x]; t.from = x; }
    return t;
}

std::string check_three_team(const World& w, const ThreeTeamDeal& d)
{
    if (d.teams.size() != 3) return "three teams are needed";
    for (const auto& x : d.teams)
        if (!w.teams.count(x)) return x + " is not a team";
    if (d.teams[0] == d.teams[1] || d.teams[0] == d.teams[2] || d.teams[1] == d.teams[2]) return "three different teams are needed";
    std::set<std::string> seen;
    for (const auto& l : d.legs) {
        if (!has(d.teams, l.from) || !has(d.teams, l.to) || l.from == l.to) return "every asset goes between two of the three teams";
        if (!seen.insert(l.asset).second) return l.asset + " is in the deal twice";
        if (l.pick) {
            const DraftPick* pk = pick_of(w, l.asset);
            if (!pk || !tradeable_pick(w, *pk, l.from)) return "pick " + l.asset + " can't be traded by " + l.from;
        } else {
            const Player* p = w.player(l.asset);
            if (!p || p->teamId != l.from || (p->status != Status::Roster && p->status != Status::Reserve)) return l.asset + " is not on " + l.from + "'s roster";
            if (!w.contracts.count(l.asset)) return l.asset + " has no contract";
            if (w.contracts.at(l.asset).noTrade && !waives_no_trade(w, l.asset, l.to)) return l.asset + " won't waive his no-trade clause";
        }
    }
    const int lim = w.offseason_roster() ? w.rules.roster.offseasonRosterSize : w.rules.roster.rosterSize;
    const int s = cap_season(w);
    for (const auto& x : d.teams) {
        bool sends = false, gets = false, takesContract = false;
        for (const auto& l : d.legs) {
            sends |= l.from == x;
            gets |= l.to == x;
            takesContract |= l.to == x && !l.pick;
        }
        if (!gets) return x + " gets nothing in the deal";
        if (!sends && !takesContract) return x + " sends nothing in the deal";
        const auto in = players_of(d, x, true), out = players_of(d, x, false);
        int active = w.count(x, Status::Roster);
        for (const auto& id : in) active += w.player(id)->status == Status::Roster;
        for (const auto& id : out) active -= w.player(id)->status == Status::Roster;
        if (active > lim) return x + " would be over the roster limit";
        if (cap_after(w, x, in, out) > cap_limit(w, x, s)) return x + " can't fit the incoming contracts under the cap";
    }
    // the trading window (check_trade's rule) on a side's two-team view
    {
        TradeProposal probe;
        probe.from = d.teams[0];
        probe.to = d.teams[1];
        if (const std::string e = check_trade(w, probe); e.rfind("trading is closed", 0) == 0) return e;
    }
    return "";
}

std::vector<ThreeTeamVerdict> three_team_verdicts(const World& w, const ThreeTeamDeal& d)
{
    std::vector<ThreeTeamVerdict> out;
    const double slope = num(S3(w), "oddsSlope", 0.08);
    for (const auto& x : d.teams) {
        ThreeTeamVerdict v;
        v.team = x;
        v.value = evaluate_trade(w, x, three_team_side(w, d, x));
        const double m = (v.value.get - v.value.give) / std::max({1.0, std::abs(v.value.get), std::abs(v.value.give)});
        double c = 1.0 / (1.0 + std::exp(-m / slope));
        c = v.value.accept ? std::max(c, 0.55) : std::min(c, 0.45);
        v.word = label_for(w, "likelihood", std::clamp(c, 0.02, 0.98), "0-1");
        out.push_back(v);
    }
    return out;
}

bool three_team_accepted(const World& w, const ThreeTeamDeal& d)
{
    for (std::size_t i = 0; i < d.teams.size(); ++i) {
        const TradeValuation v = evaluate_trade(w, d.teams[i], three_team_side(w, d, d.teams[i]));
        // the team whose deal it was (first in an AI-built deal) goes ahead if it is at least even in its own view
        // (proposerFloor) with no star-floor or body-count refusal, a lower bar than accepting a deal; the others accept
        if (i == 0 && (d.why == "salary" || d.why == "asset")) {
            if (v.get < v.give * num(S3(w), "proposerFloor", 1.0) || v.reason == "star_floor" || v.reason == "body_count") return false;
        } else if (!v.accept) return false;
    }
    return true;
}

std::string execute_three_team(World& w, const ThreeTeamDeal& d)
{
    if (const std::string e = check_three_team(w, d); !e.empty()) return e;
    if (w.threeTeamGate && !w.threeTeamGate(w, d)) return "held for the user"; // ui-prototype: a game session's gate
    ThreeTeamDeal rec = d;
    rec.day = w.today;
    for (const auto& x : d.teams) {
        const TradeValuation v = evaluate_trade(w, x, three_team_side(w, d, x));
        rec.get.push_back(v.get);
        rec.give.push_back(v.give);
    }
    // carried out as up to three two-team legs (one per pair that swaps anything), legality checked on the whole above
    for (std::size_t i = 0; i < 3; ++i)
        for (std::size_t j = i + 1; j < 3; ++j) {
            TradeProposal t;
            t.from = d.teams[i];
            t.to = d.teams[j];
            t.kind = "three_team";
            for (const auto& l : d.legs) {
                if (l.from == t.from && l.to == t.to) (l.pick ? t.fromPicks : t.fromPlayers).push_back(l.asset);
                if (l.from == t.to && l.to == t.from) (l.pick ? t.toPicks : t.toPlayers).push_back(l.asset);
            }
            if (t.fromPlayers.empty() && t.toPlayers.empty() && t.fromPicks.empty() && t.toPicks.empty()) continue;
            if (const std::string e = execute_trade_leg(w, t); !e.empty()) return e; // cannot fail after the check
        }
    w.threeTeamDeals.push_back(rec);
    w.log_tx(d.teams[0], "three_team_trade", "",
             "three-team trade with " + w.L.team(d.teams[1]).fullName + " and " + w.L.team(d.teams[2]).fullName + " (" + d.why + ")", d.teams[1]);
    return "";
}

std::string blocked_why(const World& w, const TradeProposal& t)
{
    const std::string e = check_trade(w, t);
    if (e.find("under the cap") != std::string::npos) {
        // close on value: both sides like it
        return evaluate_trade(w, t.to, t).accept && evaluate_trade(w, t.from, t).get >= evaluate_trade(w, t.from, t).give * 0.9 ? "salary" : "";
    }
    if (!e.empty()) return "";
    const TradeValuation v = evaluate_trade(w, t.to, t);
    if (v.accept || v.reason == "star_floor" || v.reason == "body_count") return "";
    // close: the seller's gap is at most `closeShare` of what it gives
    if (v.give * (1.0 + w.tradeData.at("acceptMargin").get<double>()) - v.get > num(S3(w).at("asset"), "closeShare", 0.5) * v.give) return "";
    TradeProposal c = t;
    return counter_offer(w, c) ? "" : "asset";
}

std::vector<ThreeTeamDeal> find_third_team(const World& w, const TradeProposal& t, int max)
{
    std::vector<ThreeTeamDeal> out;
    const std::string why = blocked_why(w, t);
    if (why == "salary") salary_fixes(w, t, out, max);
    else if (why == "asset") asset_fixes(w, t, out, max);
    std::stable_sort(out.begin(), out.end(), [&](const ThreeTeamDeal& a, const ThreeTeamDeal& b) { return proposer_net(w, a, t.from) > proposer_net(w, b, t.from); });
    return out;
}

std::string propose_three_team(World& w, const ThreeTeamDeal& d, const std::string& yourTeam)
{
    if (!has(d.teams, yourTeam)) return "your team isn't in the deal";
    if (const std::string e = check_three_team(w, d); !e.empty()) return e;
    for (const auto& x : d.teams)
        if (x != yourTeam)
            if (const TradeValuation v = evaluate_trade(w, x, three_team_side(w, d, x)); !v.accept) return w.L.team(x).fullName + ": " + v.why;
    ThreeTeamDeal mine = d;
    if (mine.why.empty()) mine.why = "yours";
    return execute_three_team(w, mine);
}

void offer_three_to_user(World& w, const ThreeTeamDeal& d)
{
    World::ThreeTeamOffer o;
    o.id = ++w.nextOfferId;
    o.deal = d;
    o.day = w.today;
    o.deadline = w.today == w.year.tradeDeadline ? w.today : w.today + static_cast<int>(num(S3(w), "offerDays", 2));
    w.threeTeamOffers.push_back(o);
    w.log_tx(w.userTeam, "offer_in", "", "a three-team trade offer (answer by " + date_label(o.deadline) + ")", d.teams[0]);
}

std::string respond_to_three_team(World& w, int id, const std::string& answer)
{
    auto it = std::find_if(w.threeTeamOffers.begin(), w.threeTeamOffers.end(), [&](const World::ThreeTeamOffer& o) { return o.id == id; });
    if (it == w.threeTeamOffers.end()) return "no such offer";
    const World::ThreeTeamOffer o = *it;
    w.threeTeamOffers.erase(it);
    if (w.today > o.deadline) return "the offer has expired";
    if (answer == "decline") {
        w.log_tx(w.userTeam, "offer_declined", "", "declined a three-team trade", o.deal.teams[0]);
        return "";
    }
    if (answer != "accept") return "answer accept or decline";
    // the other two still have to like it today
    for (const auto& x : o.deal.teams)
        if (x != w.userTeam && !evaluate_trade(w, x, three_team_side(w, o.deal, x)).accept) return w.L.team(x).fullName + " no longer want the deal";
    return execute_three_team(w, o.deal);
}

bool try_three_team(World& w, const TradeProposal& t)
{
    const Json& S = S3(w);
    if (deals_this_season(w) >= static_cast<int>(num(S, "maxPerSeason", 3))) return false;
    Rng r = w.rng("three-team|" + t.from + "|" + t.to + "|" + std::to_string(w.today));
    if (!r.chance(num(S, "chance", 0.25))) return false;
    auto found = find_third_team(w, t, 1);
    if (found.empty()) return false;
    const ThreeTeamDeal& d = found[0];
    ++(d.why == "salary" ? w.threeTeamSearchSalary : w.threeTeamSearchAsset);
    if (user_in(w, d) && !delegated_ok(w, d)) {
        offer_three_to_user(w, d);
        return true;
    }
    return execute_three_team(w, d).empty();
}

} // namespace fmgmt
