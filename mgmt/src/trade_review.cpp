// #62 trade logic review (trade_review.h).
#include "footballmgmt/trade_review.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <sstream>

#include "footballmgmt/contracts.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/valuation.h"
#include "footballmgmt/audit.h"
#include "footballmgmt/knowledge.h"

namespace fmgmt {

namespace {

// the team as a neutral GM would run it: default philosophy, Retool, a middling owner horizon (restored on scope exit)
struct Neutral {
    World& w;
    std::string team;
    Philosophy ph;
    std::string dir;
    int horizon = 10;
    bool hadHorizon = false;
    Neutral(World& w_, const std::string& t) : w(w_), team(t)
    {
        TeamFile& tf = w.teams.at(team);
        ph = tf.philosophy;
        dir = tf.direction;
        hadHorizon = tf.owner.scales.count("horizon") > 0;
        if (hadHorizon) horizon = tf.owner.scales.at("horizon");
        tf.philosophy = Philosophy{};
        tf.direction = "retool";
        tf.owner.scales["horizon"] = 10;
        w.new_serial();
    }
    ~Neutral()
    {
        TeamFile& tf = w.teams.at(team);
        tf.philosophy = ph;
        tf.direction = dir;
        if (hadHorizon) tf.owner.scales["horizon"] = horizon;
        else tf.owner.scales.erase("horizon");
        w.new_serial();
    }
};

struct FogOff {
    World& w;
    bool was;
    explicit FogOff(World& w_) : w(w_), was(w_.fogOff) { w.fogOff = true; w.new_serial(); }
    ~FogOff() { w.fogOff = was; w.new_serial(); }
};

double lr(const TradeValuation& v) { return std::log(std::max(1e-6, v.get) / std::max(1e-6, v.give)); }

TradeValuation truth_eval(World& w, const std::string& team, const TradeProposal& t)
{
    FogOff f(w);
    Neutral n(w, team);
    return evaluate_trade(w, team, t);
}

int years_left(const World& w, const std::string& id)
{
    const auto c = w.contracts.find(id);
    if (c == w.contracts.end()) return 0;
    const int s = cap_season(w);
    int n = 0;
    for (const auto& y : c->second.years) n += y.season >= s && !y.isVoid;
    return n;
}

} // namespace

SideViews referee(World& w, const std::string& team, const TradeProposal& t)
{
    SideViews s;
    const TradeValuation own = evaluate_trade(w, team, t);
    TradeValuation fogless, truth;
    {
        FogOff f(w);
        fogless = evaluate_trade(w, team, t);
    }
    truth = truth_eval(w, team, t);
    s.own = lr(own);
    s.fogless = lr(fogless);
    s.truth = lr(truth);
    // a side that gives (or gets) next to nothing has no ratio worth reading
    s.valid = own.give > 1.0 && own.get > 1.0 && truth.give > 1.0 && truth.get > 1.0;
    return s;
}

void review_record(World& w, const TradeProposal& t)
{
    review_trace(w, t, (t.from == w.userTeam || t.to == w.userTeam ? "with you: " : "AI to AI: ") + t.kind);
    if (!w.tradeReview) return;
    std::vector<TradeReviewRow>* out = w.tradeReview;
    w.tradeReview = nullptr; // (the referee's evaluations mustn't record themselves)
    for (const bool prop : {true, false}) {
        TradeReviewRow r;
        r.day = w.today;
        r.season = w.year.season;
        r.kind = t.kind;
        r.team = prop ? t.from : t.to;
        r.other = prop ? t.to : t.from;
        r.proposer = prop;
        r.direction = w.teams.at(r.team).direction;
        r.otherDirection = w.teams.at(r.other).direction;
        r.sameDivision = w.L.same_division(r.team, r.other);
        r.deadline = t.kind == "deadline";
        const auto& inP = prop ? t.toPlayers : t.fromPlayers;
        const auto& outP = prop ? t.fromPlayers : t.toPlayers;
        const auto& inK = prop ? t.toPicks : t.fromPicks;
        const auto& outK = prop ? t.fromPicks : t.toPicks;
        r.playersIn = static_cast<int>(inP.size());
        r.playersOut = static_cast<int>(outP.size());
        r.picksIn = static_cast<int>(inK.size());
        r.picksOut = static_cast<int>(outK.size());
        double best = -1;
        for (const auto& id : inP)
            if (const Player* p = w.player(id)) {
                const double v = w.value(*p, r.team);
                if (v > best) { best = v; r.bestInAge = p->age; r.bestInOverall = p->overall; r.bestInGroup = p->group; r.bestInYearsLeft = years_left(w, id); }
            }
        for (const auto& id : inK)
            for (const auto& pk : w.picks)
                if (pk.id == id) {
                    if (r.bestPickInRound == 0 || pk.round < r.bestPickInRound) r.bestPickInRound = pk.round;
                    r.pickInFuture = r.pickInFuture || pk.year > w.upcoming_draft_year();
                }
        r.v = referee(w, r.team, t);
        out->push_back(r);
    }
    if (out->size() >= 2) { // the two sides of this trade
        TradeReviewRow& a = (*out)[out->size() - 2];
        TradeReviewRow& b = (*out)[out->size() - 1];
        a.otherTruth = b.v.truth;
        b.otherTruth = a.v.truth;
        if (!a.v.valid || !b.v.valid) a.v.valid = b.v.valid = false; // the edge needs both sides
    }
    w.tradeReview = out;
}

std::vector<ReviewGroup> review_groups(const std::vector<TradeReviewRow>& rows, double flag, int minN)
{
    std::map<std::string, std::vector<const TradeReviewRow*>> by;
    auto age = [](int a) { return a == 0 ? std::string() : a <= 24 ? "24 or under" : a <= 29 ? "25-29" : "30 and over"; };
    for (const auto& r : rows) {
        if (!r.v.valid) continue;
        by["all"].push_back(&r);
        by["kind: " + r.kind].push_back(&r);
        by[std::string(r.proposer ? "side: proposer" : "side: answering")].push_back(&r);
        if (r.bestInAge) {
            by["player in, age " + age(r.bestInAge)].push_back(&r);
            by["player in, group " + r.bestInGroup].push_back(&r);
            by["player in, years left " + std::string(r.bestInYearsLeft <= 1 ? "1" : r.bestInYearsLeft <= 3 ? "2-3" : "4+")].push_back(&r);
            by["player in, overall " + std::string(r.bestInOverall >= 85 ? "85+" : r.bestInOverall >= 75 ? "75-84" : "under 75")].push_back(&r);
        }
        if (r.bestPickInRound) by["pick in, round " + std::string(r.bestPickInRound == 1 ? "1" : r.bestPickInRound <= 3 ? "2-3" : "4-7")].push_back(&r);
        if (r.picksIn) by[std::string(r.pickInFuture ? "pick in: a future year" : "pick in: this year's draft")].push_back(&r);
        const int in = r.playersIn + r.picksIn, out = r.playersOut + r.picksOut;
        by["shape: " + std::string(in >= 2 && out == 1 ? "2+ for 1 (getting more pieces)" : in == 1 && out >= 2 ? "1 for 2+ (getting fewer)" : in == 1 && out == 1 ? "1 for 1" : "other")].push_back(&r);
        if (r.playersIn == 0 && r.playersOut == 0) by["shape: picks only"].push_back(&r);
        if (!r.direction.empty()) by["direction: " + r.direction].push_back(&r);
        if (!r.direction.empty() && !r.otherDirection.empty()) by["directions: " + r.direction + " with " + r.otherDirection].push_back(&r);
        by[std::string(r.sameDivision ? "partner: same division" : "partner: other division")].push_back(&r);
    }
    std::vector<ReviewGroup> out;
    for (const auto& [k, v] : by) {
        ReviewGroup g;
        g.key = k;
        g.n = static_cast<int>(v.size());
        for (const auto* r : v) {
            g.fog += r->v.own - r->v.fogless;
            g.opinion += r->v.fogless - r->v.truth;
            g.logic += r->v.truth;
            g.ownMean += r->v.own;
        }
        const double n = std::max(1, g.n);
        g.fog /= n;
        g.opinion /= n;
        g.logic /= n;
        g.ownMean /= n;
        double var = 0, evar = 0;
        for (const auto* r : v) {
            var += (r->v.truth - g.logic) * (r->v.truth - g.logic);
            g.edge += (r->v.truth - r->otherTruth) / 2.0;
        }
        g.edge /= n;
        for (const auto* r : v) evar += std::pow((r->v.truth - r->otherTruth) / 2.0 - g.edge, 2);
        g.logicSe = g.n > 1 ? std::sqrt(var / (n - 1) / n) : 0.0;
        g.edgeSe = g.n > 1 ? std::sqrt(evar / (n - 1) / n) : 0.0;
        g.flagged = g.n >= minN && std::abs(g.edge) > flag && std::abs(g.edge) > 2.0 * g.edgeSe;
        out.push_back(g);
    }
    return out;
}

std::string review_table(const std::vector<ReviewGroup>& g)
{
    std::ostringstream o;
    auto pct = [](double x) { std::ostringstream s; s.setf(std::ios::fixed); s.precision(1); s << (x >= 0 ? "+" : "") << 100.0 * (std::exp(x) - 1.0) << " %"; return s.str(); };
    o << "| Group | Sides | Own view | Fog | Opinion | True gain | Edge over partner | Flag |\n|---|---|---|---|---|---|---|---|\n";
    for (const auto& x : g)
        o << "| " << x.key << " | " << x.n << " | " << pct(x.ownMean) << " | " << pct(x.fog) << " | " << pct(x.opinion) << " | " << pct(x.logic) << " | " << pct(x.edge) << " | "
          << (x.flagged ? "**flag**" : "") << " |\n";
    return o.str();
}

std::string trace_trade(World& w, const TradeProposal& t, const std::string& label)
{
    std::vector<std::string> L;
    auto num = [](double x) { char b[32]; std::snprintf(b, sizeof b, "%.1f", x); return std::string(b); };
    auto team_line = [&](const std::string& id) {
        const TeamFile& tf = w.teams.at(id);
        const SeasonOutlook o = season_outlook(w, id);
        return id + " (" + (tf.direction.empty() ? std::string("no direction") : direction_label(w, tf.direction)) + ", playoff odds " + num(100 * o.odds) + " %, this season's worth " +
               num(o.worth) + ", cap room $" + num(static_cast<double>(cap_room(w, id, cap_season(w))) / 1e6) + "M)";
    };
    L.push_back("### " + label + " (" + t.kind + ", day " + std::to_string(w.today) + ")");
    L.push_back("1. Who's looking: " + team_line(t.from) + " calls " + team_line(t.to) + ".");
    L.push_back("2. What they need: " + t.from + "'s top need " + top_need(w, t.from) + "; " + t.to + "'s " + top_need(w, t.to) + ".");
    auto asset = [&](const std::string& id, bool pick) {
        if (pick) {
            for (const auto& pk : w.picks)
                if (pk.id == id)
                    return pk.id + " (round " + std::to_string(pk.round) + "): " + t.from + " sees " + num(pick_trade_value(w, t.from, pk)) + ", " + t.to + " sees " + num(pick_trade_value(w, t.to, pk));
            return id;
        }
        const Player* p = w.player(id);
        if (!p) return id;
        return p->name() + " (" + p->group + ", " + std::to_string(p->age) + ", true overall " + std::to_string(p->overall) + "; " + t.from + " believes " + num(believed(w, t.from, *p).overall) +
               ", " + t.to + " " + num(believed(w, t.to, *p).overall) + "): value " + num(player_trade_value(w, t.from, *p, p->teamId == t.from)) + " to " + t.from + ", " +
               num(player_trade_value(w, t.to, *p, p->teamId == t.to)) + " to " + t.to;
    };
    std::string ask;
    for (const auto& id : t.toPlayers) ask += (ask.empty() ? "" : "; ") + asset(id, false);
    for (const auto& id : t.toPicks) ask += (ask.empty() ? "" : "; ") + asset(id, true);
    L.push_back("3. Who they ask about: " + (ask.empty() ? std::string("nothing (a dump)") : ask) + ".");
    L.push_back("4. Who they call: " + t.to + (w.L.same_division(t.from, t.to) ? " (same division)" : " (another division)") + ".");
    std::string give;
    for (const auto& id : t.fromPlayers) give += (give.empty() ? "" : "; ") + asset(id, false);
    for (const auto& id : t.fromPicks) give += (give.empty() ? "" : "; ") + asset(id, true);
    L.push_back("5. What they offer: " + (give.empty() ? std::string("nothing") : give) + ".");
    const std::string legal = check_trade(w, t);
    L.push_back("6. Does the cap work: " + (legal.empty() ? std::string("yes, both sides fit and the rosters hold") : legal) + ".");
    const TradeValuation a = evaluate_trade(w, t.to, t), b = evaluate_trade(w, t.from, t);
    L.push_back("7. Does the other side accept: " + t.to + " gets " + num(a.get) + " for " + num(a.give) + " (" + a.why + ", " + (a.accept ? "yes" : "no") + "); " + t.from + " gets " + num(b.get) +
                " for " + num(b.give) + " (" + b.why + ").");
    auto* saved = w.tradeReview;
    w.tradeReview = nullptr;
    const SideViews ra = referee(w, t.to, t), rb = referee(w, t.from, t);
    w.tradeReview = saved;
    auto pc = [&](double x) { return num(100.0 * (std::exp(x) - 1.0)) + " %"; };
    L.push_back("   The referee (get over give): " + t.to + " own " + pc(ra.own) + ", fog off " + pc(ra.fogless) + ", true " + pc(ra.truth) + "; " + t.from + " own " + pc(rb.own) + ", fog off " +
                pc(rb.fogless) + ", true " + pc(rb.truth) + ".");
    L.push_back("8. What happens after: a transaction line and news, #72's grades for both sides, the traded players' mood (\"traded\"), the trade record with both directions.");
    std::string out;
    for (const auto& l : L) out += l + "\n";
    return out;
}

void review_trace(World& w, const TradeProposal& t, const std::string& label)
{
    if (!w.tradeTraces || w.tradeTraces->count(label)) return;
    auto* keep = w.tradeTraces;
    w.tradeTraces = nullptr;
    (*keep)[label] = trace_trade(w, t, label);
    w.tradeTraces = keep;
}

void clean_room(World& w)
{
    w.fogOff = true;
    for (auto& [id, ph] : w.gmPhilosophy) ph = Philosophy{};
    for (auto& [id, t] : w.teams) {
        t.philosophy = Philosophy{};
        t.owner.scales["horizon"] = 10;
        set_direction(w, id, "retool", "ai");
    }
    w.cleanRoom = true;
    w.new_serial();
}

std::map<std::string, RoundTrip> round_trips(World& w, int partners)
{
    const double m = w.tradeData.at("acceptMargin").get<double>();
    std::map<std::string, RoundTrip> out;
    std::map<std::string, double> sum;
    std::map<std::string, int> wins;
    const auto& teams = w.L.teams;
    for (std::size_t i = 0; i < teams.size(); ++i)
        for (const Player* p : w.on_team(teams[i].id, Status::Roster)) {
            const double ask = player_trade_value(w, teams[i].id, *p, true) * (1.0 + m);
            if (ask <= 1.0) continue;
            for (int k = 1; k <= partners; ++k) {
                const std::string& c = teams[(i + static_cast<std::size_t>(k) * 7) % teams.size()].id; // spread across the league
                if (c == teams[i].id) continue;
                const double sell = player_trade_value(w, c, *p, false) / (1.0 + m);
                if (sell <= 0) continue;
                const double lp = std::log(sell / ask);
                const int yl = years_left(w, p->id);
                for (const std::string& key : {std::string("all"), std::string(p->age <= 24 ? "age 24 or under" : p->age <= 29 ? "age 25-29" : "age 30 and over"),
                                               "group " + p->group, std::string("years left ") + (yl <= 1 ? "1" : yl <= 3 ? "2-3" : "4+"),
                                               std::string(p->overall >= 85 ? "overall 85+" : p->overall >= 75 ? "overall 75-84" : "overall under 75")}) {
                    ++out[key].n;
                    sum[key] += lp;
                    wins[key] += lp > 0;
                }
            }
        }
    for (auto& [k, r] : out) {
        r.meanLog = sum[k] / std::max(1, r.n);
        r.profitShare = static_cast<double>(wins[k]) / std::max(1, r.n);
    }
    return out;
}

std::map<std::string, std::map<double, double>> acceptance_curves(World& w, const std::vector<double>& shares)
{
    std::map<std::string, std::map<double, double>> hits, tries;
    const auto& teams = w.L.teams;
    for (std::size_t i = 0; i < teams.size(); ++i) {
        const std::string& seller = teams[i].id;
        const std::string& buyer = teams[(i + 1) % teams.size()].id; // the next team offers its picks
        // the buyer's picks, most valuable first (true view of the seller)
        std::vector<std::pair<double, std::string>> picks;
        {
            FogOff f(w);
            Neutral n(w, seller);
            for (const auto& pk : w.picks)
                if (pk.owner == buyer && pk.usedOn.empty() && pk.year >= w.upcoming_draft_year() && pk.year < w.upcoming_draft_year() + w.rules.leagueAndCap.tradeFutureDrafts)
                    picks.push_back({pick_trade_value(w, seller, pk), pk.id});
        }
        std::stable_sort(picks.begin(), picks.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        // five of the seller's players across the roster
        std::vector<Player*> ros = w.on_team(seller, Status::Roster);
        std::stable_sort(ros.begin(), ros.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
        for (std::size_t k = 0; k < ros.size() && k < 25; k += 5) {
            const Player* p = ros[k];
            TradeProposal base;
            base.from = buyer;
            base.to = seller;
            base.toPlayers = {p->id};
            const double trueValue = truth_eval(w, seller, base).give;
            if (trueValue <= 1.0) continue;
            const std::string grp = std::string(p->age <= 24 ? "age 24 or under" : p->age <= 29 ? "age 25-29" : "age 30 and over");
            const std::string yrs = "years left " + std::string(years_left(w, p->id) <= 1 ? "1" : years_left(w, p->id) <= 3 ? "2-3" : "4+");
            for (double sh : shares) {
                // picks summing to about sh x his true value (greedy, the closest from below then one more if it helps)
                TradeProposal t = base;
                double sum = 0;
                for (const auto& [v, id] : picks) {
                    if (sum + v <= sh * trueValue * 1.02) { t.fromPicks.push_back(id); sum += v; }
                    if (sum >= sh * trueValue * 0.98) break;
                }
                if (t.fromPicks.empty() || std::abs(sum / trueValue - sh) > 0.08) continue; // couldn't build it
                const bool ok = evaluate_trade(w, seller, t).accept;
                for (const std::string& key : {std::string("all"), grp, yrs, "group " + p->group}) {
                    tries[key][sh] += 1;
                    hits[key][sh] += ok;
                }
            }
        }
    }
    std::map<std::string, std::map<double, double>> out;
    for (const auto& [k, m] : tries)
        for (const auto& [sh, n] : m) out[k][sh] = n > 0 ? hits[k][sh] / n : 0.0;
    return out;
}

} // namespace fmgmt
