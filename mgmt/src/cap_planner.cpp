// The cap planner (#40 A1). See cap_planner.h.
#include "footballmgmt/cap_planner.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {
const Json& CP(const World& w) { return w.valuationData.at("capPlanner"); }

double gm_cap_rating(const World& w, const std::string& team)
{
    for (const auto& st : w.st.staff)
        if (st.teamId == team && st.role == "General manager") return st.ratings[static_cast<std::size_t>(w.sd.rating("cap_management"))];
    return 10;
}

std::string market_key_of(const std::string& group, bool tackle)
{
    if (group == "OL") return tackle ? "OT" : "IOL";
    return group;
}

// What a starter at the bar costs on the market that season (the market curve at the starter overall).
Money starter_price(const World& w, const std::string& group, int season)
{
    const auto& m = w.market;
    auto share_of = [&](const std::string& k) {
        auto it = m.topShare.find(k);
        return it == m.topShare.end() ? 0.05 : it->second;
    };
    const double share = group == "OL" ? (share_of("OT") * 2 + share_of("IOL") * 3) / 5 : share_of(market_key_of(group, false));
    const double cap = static_cast<double>(league_cap(w, season)) * market_cap_factor(w, season);
    const double minS = static_cast<double>(minimum_salary(w, 0, season));
    const double f = std::clamp((m.starterOverall - m.floorOverall) / (m.topOverall - m.floorOverall), 0.0, 1.0);
    return static_cast<Money>(minS + (share * cap - minS) * std::pow(f, m.curve));
}

// The team's cap hits for a future season, its top 51 when the offseason rule is on (rookie and camp deals far down
// the list don't count).
Money committed_in(const World& w, const std::string& team, int season)
{
    std::vector<Money> hits;
    for (const auto& [id, c] : w.contracts)
        if (c.teamId == team && c.kind != "practice_squad") hits.push_back(cap_hit(w, c, season));
    std::sort(hits.rbegin(), hits.rend());
    const auto n = static_cast<std::size_t>(std::max(1, w.rules.leagueAndCap.top51Count));
    if (w.rules.leagueAndCap.offseasonCapRule == OffseasonCapRule::Top51 && hits.size() > n) hits.resize(n);
    Money sum = 0;
    for (Money h : hits) sum += h;
    return sum;
}

double base_dollar(const World& w, int season)
{
    return static_cast<double>(league_cap(w, w.figures.baseSeason)) / static_cast<double>(std::max<Money>(1, league_cap(w, season)));
}

double vor(const World& w, const std::string& team, const Player& p)
{
    return std::max(0.0, w.value(p, team) - replacement_level(w, p.group));
}
} // namespace

const CapPlan& cap_plan(const World& w, const std::string& team)
{
    // cached per day, refreshed when the team's books change (a signing, release or restructure the same day)
    static struct { int day = -1; std::uint64_t serial = 0; std::map<std::string, std::pair<Money, CapPlan>> by; } cache;
    if (cache.day != w.today || cache.serial != w.serial) { cache.day = w.today; cache.serial = w.serial; cache.by.clear(); }
    const Money books = team_cap_used(w, team, cap_season(w)) * 7 + static_cast<Money>(w.contracts.size());
    if (auto it = cache.by.find(team); it != cache.by.end() && it->second.first == books) return it->second.second;

    const Json& J = CP(w);
    CapPlan plan;
    plan.team = team;
    const int s = cap_season(w);
    const TeamCap& tc = w.teams.at(team).cap;
    const double rating = gm_cap_rating(w, team);
    const double weak = std::clamp((20.0 - rating) / 19.0, 0.0, 1.0);
    plan.structuresTried = std::max(1, static_cast<int>(std::lround(J.value("structuresMin", 2) + J.value("structuresPerPoint", 0.25) * rating)));
    // the GM's misread of years 2-4: fixed for the season (his read, not dice each day), optimistic on average
    Rng r(w.seed ^ Rng::hash("cap-plan/" + team + "/" + std::to_string(s)), Rng::hash("cap-plan") | 1u);
    const ProjectedDepth depth = project_depth(w, team, J.value("depthMinKeep", 0.5));
    Money carry = 0;
    for (int y = 0; y < 4; ++y) {
        CapSeasonPlan& c = plan.seasons[static_cast<std::size_t>(y)];
        c.season = s + y;
        const Money cap = y == 0 ? league_cap(w, c.season) : planning_cap(w, team, c.season); // #17: the staff's read beyond the announced cap
        if (y == 0) {
            auto ro = tc.rollover.find(s);
            c.rollover = ro == tc.rollover.end() ? 0 : ro->second;
            c.dead = tc.dead_in(s);
            c.committed = team_cap_used(w, team, s) - c.dead;
        } else {
            c.rollover = w.rules.leagueAndCap.capRollover ? carry : 0;
            c.dead = tc.dead_in(c.season);
            c.committed = committed_in(w, team, c.season);
        }
        c.cap = cap + c.rollover;
        // must-spend: the starting slots the projection leaves empty (or held below replacement), at the market's price
        if (y > 0 && static_cast<std::size_t>(y) < depth.seasons.size())
            for (const auto& [g, n] : w.gen.starters) {
                int have = 0;
                if (auto it = depth.seasons[static_cast<std::size_t>(y)].find(g); it != depth.seasons[static_cast<std::size_t>(y)].end())
                    for (const auto& sl : it->second) have += sl.overall >= replacement_level(w, g);
                if (have < n) c.mustSpend += (n - have) * starter_price(w, g, c.season);
            }
        c.room = c.cap - c.committed - c.dead - c.mustSpend;
        if (y > 0) {
            c.blur = weak * (r.uniform(-1.0, 1.0) * J.value("blurSd", 0.04) + J.value("blurOptimism", 0.02)) * (y / 3.0 + 0.34);
            c.room += static_cast<Money>(c.blur * static_cast<double>(cap));
        }
        c.tightness = -static_cast<double>(c.room) / static_cast<double>(std::max<Money>(1, cap));
        c.pressure = std::max(J.value("pressureFloor", 0.2), 1.0 + J.value("pressurePerTight", 5.0) * c.tightness);
        carry = static_cast<Money>(std::max<double>(0.0, static_cast<double>(c.room + c.mustSpend)) * J.value("rolloverCarry", 0.5));
    }
    // the cash floor: what the block still needs, against cash so far and the committed years left in the block
    {
        const auto [first, last] = cap_floor_block(w, s);
        double need = 0, have = 0;
        for (int y = std::max(first, w.figures.baseSeason); y <= last; ++y) {
            need += static_cast<double>(league_cap(w, y)) * w.rules.leagueAndCap.capFloorPercent / 100.0;
            if (y < s) {
                auto it = tc.cash.find(y);
                have += it == tc.cash.end() ? 0.0 : static_cast<double>(it->second);
            } else if (y - s < 4) {
                const auto& c = plan.seasons[static_cast<std::size_t>(y - s)];
                have += static_cast<double>(c.committed + c.mustSpend);
            }
        }
        plan.floorShortfall = static_cast<Money>(std::max(0.0, need - have));
    }
    plan.dollarValue = J.value("pointsPerMillion", 0.67) * base_dollar(w, s);
    auto& slot = cache.by[team];
    slot = {books, std::move(plan)};
    return slot.second;
}

double cap_cost(const CapPlan& plan, const std::array<Money, 4>& capChange)
{
    double cost = 0;
    for (std::size_t y = 0; y < 4; ++y) cost += static_cast<double>(capChange[y]) / 1e6 * plan.seasons[y].pressure * plan.dollarValue;
    return cost;
}

std::vector<CapMove> price_cap_moves(const World& w, const std::string& team)
{
    std::vector<CapMove> out;
    const CapPlan& plan = cap_plan(w, team);
    const Json& J = CP(w);
    const int s = cap_season(w);
    const bool full = w.rules.leagueAndCap.capModel == CapModel::Full;
    const bool afterJune1 = w.today >= day_number(s, 6, 1);
    char buf[200];

    // restructures: his GM looks at the biggest base salaries (as many as his rating lets him), each with 0..maxVoid void years
    if (full && season_terms_lock(w).empty()) {
        std::vector<std::pair<Money, std::string>> bases;
        for (const auto& [id, c] : w.contracts) {
            if (c.teamId != team || c.kind == "practice_squad" || c.kind == "rookie" || c.kind == "franchise" || c.kind == "transition" || c.vetBenefit) continue;
            const ContractYear* y = c.year(s);
            if (!y || y->isVoid) continue;
            const Money minS = minimum_salary(w, w.files.count(id) ? w.files.at(id).credited : 0, s);
            if (y->base > 3 * minimum_salary(w, 4, s)) bases.push_back({y->base - minS, id});
        }
        std::sort(bases.rbegin(), bases.rend());
        if (static_cast<int>(bases.size()) > plan.structuresTried) bases.resize(static_cast<std::size_t>(plan.structuresTried));
        for (const auto& [amt, id] : bases) {
            const Contract& c = w.contracts.at(id);
            int real = 0, voids = 0;
            for (const auto& y : c.years) {
                real += y.season >= s && !y.isVoid;
                voids += y.isVoid;
            }
            const int maxVoid = std::max(0, J.value("maxVoidYears", 4) - voids);
            for (int v = 0; v <= maxVoid; ++v) {
                if (v > 0 && real >= J.value("voidOnlyUnderYears", 3)) break; // a long deal spreads without dummy years
                int n = 0;
                for (const auto& y : c.years) n += y.season >= s;
                n = std::min(n + v, w.figures.maxProration);
                if (n < 2) continue;
                CapMove m;
                m.kind = "restructure";
                m.playerId = id;
                m.amount = amt;
                m.voidYears = v;
                m.spread = n;
                const Money per = amt / n;
                m.capChange[0] = -amt + per;
                for (int k = 1; k < n && k < 4; ++k) m.capChange[static_cast<std::size_t>(k)] = per;
                // years past the horizon still carry the bonus: charged at the last season's pressure
                double beyond = n > 4 ? static_cast<double>(per) * (n - 4) / 1e6 * plan.seasons[3].pressure * plan.dollarValue : 0.0;
                m.price = -cap_cost(plan, m.capChange) - beyond;
                std::snprintf(buf, sizeof buf, "restructure: $%.1fM base into a bonus over %d years%s", static_cast<double>(amt) / 1e6, n,
                              v ? (", " + std::to_string(v) + " void").c_str() : "");
                m.why = buf;
                out.push_back(m);
            }
        }
    }
    // releases and trades: every rostered contract that frees room this season
    std::map<std::string, int> inGroup;
    for (const Player* p : w.on_team(team, Status::Roster)) inGroup[p->group]++;
    const TeamCap& tc = w.teams.at(team).cap;
    const bool june1Left = full && !afterJune1 && tc.june1Used.count(s) ? tc.june1Used.at(s) < w.figures.postJune1Designations : full && !afterJune1;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        auto cit = w.contracts.find(p->id);
        if (cit == w.contracts.end() || w.files.at(p->id).poachedLockUntil > w.today) continue;
        const Contract& c = cit->second;
        const bool atMinimum = [&] {
            const auto mn = w.policy.minimumByGroup.find(p->group);
            return mn != w.policy.minimumByGroup.end() && inGroup[p->group] <= mn->second;
        }();
        const double lost = vor(w, team, *p);
        // the future seasons a release takes off the books (their bonus and guaranteed money accelerate)
        std::array<Money, 4> future{};
        Money accelFuture = 0;
        for (int k = 1; k < 4; ++k) future[static_cast<std::size_t>(k)] = cap_hit(w, c, s + k);
        for (const auto& y : c.years)
            if (y.season > s) accelFuture += y.proration + (y.guarantee == Guarantee::Full ? y.guaranteed : 0);
        // #40 pay cuts and taking less: ask him to take less (a Rework, no new years) - the cut the team reads he'd take
        // (its read of him, so he may refuse), priced as the room it frees less his mood's cost
        if (season_terms_lock(w).empty() && c.kind != "rookie" && c.kind != "franchise" && c.kind != "transition" && c.kind != "practice_squad") {
            const Json& PCJ = w.negotiationData.at("payCut");
            const Money cut = acceptable_pay_cut(w, p->id, seen_overall(w, team, *p));
            if (cut >= PCJ.value("aiMinCut", static_cast<Money>(250000))) {
                CapMove m;
                m.kind = "pay_cut";
                m.playerId = p->id;
                m.amount = cut;
                const int cred = w.files.count(p->id) ? w.files.at(p->id).credited : 0;
                for (const auto& y : c.years) {
                    if (y.season < s || y.season >= s + 4 || y.isVoid || y.option) continue;
                    const Money nb = std::max({y.base - cut, minimum_salary(w, cred + (y.season - s), y.season), y.guaranteed});
                    m.capChange[static_cast<std::size_t>(y.season - s)] = nb - y.base;
                }
                m.valueChange = -PCJ.value("aiValueCost", 1.0);
                m.price = m.valueChange - cap_cost(plan, m.capChange);
                std::snprintf(buf, sizeof buf, "ask for a pay cut: $%.1fM a year (frees $%.1fM this season)", static_cast<double>(cut) / 1e6, static_cast<double>(-m.capChange[0]) / 1e6);
                m.why = buf;
                if (m.capChange[0] < 0) out.push_back(m);
            }
        }
        const Money saveNow = release_saving(w, p->id);
        if (!atMinimum && saveNow > 0) {
            CapMove m;
            m.kind = "release";
            m.playerId = p->id;
            m.capChange[0] = -saveNow;
            for (int k = 1; k < 4; ++k) m.capChange[static_cast<std::size_t>(k)] = -future[static_cast<std::size_t>(k)];
            if (afterJune1) { // after June 1 the future bonus lands next season, not now
                m.capChange[1] += accelFuture;
            }
            m.valueChange = -lost;
            m.price = m.valueChange - cap_cost(plan, m.capChange);
            std::snprintf(buf, sizeof buf, "release: frees $%.1fM this season", static_cast<double>(saveNow) / 1e6);
            m.why = buf;
            out.push_back(m);
            if (june1Left && accelFuture > 0) {
                CapMove j = m;
                j.kind = "release_june1";
                j.capChange[0] = -(saveNow + accelFuture);
                j.capChange[1] += accelFuture;
                j.price = j.valueChange - cap_cost(plan, j.capChange);
                std::snprintf(buf, sizeof buf, "release with a June 1 designation: frees $%.1fM now, $%.1fM dead next season",
                              static_cast<double>(saveNow + accelFuture) / 1e6, static_cast<double>(accelFuture) / 1e6);
                j.why = buf;
                out.push_back(j);
            }
        }
        // a trade: his whole cap hit leaves except the bonus already paid (it accelerates here), a sweetener's cost
        Money tradeNow = cap_hit(w, c, s);
        for (const auto& y : c.years)
            if (y.season == s || (y.season > s && !afterJune1)) tradeNow -= y.proration;
        if (tradeNow > 3 * minimum_salary(w, 0, s)) {
            CapMove t;
            t.kind = "trade";
            t.playerId = p->id;
            t.capChange[0] = -tradeNow;
            for (int k = 1; k < 4; ++k) t.capChange[static_cast<std::size_t>(k)] = -future[static_cast<std::size_t>(k)];
            Money prorFuture = 0;
            for (const auto& y : c.years)
                if (y.season > s) prorFuture += y.proration;
            if (afterJune1) t.capChange[1] += prorFuture;
            // a contract worth more than its money brings something back; a bad one needs a sweetener
            t.valueChange = -lost * J.value("tradeKeepShare", 0.5) - J.value("sweetener", 3.0);
            t.price = t.valueChange - cap_cost(plan, t.capChange);
            std::snprintf(buf, sizeof buf, "trade his contract: frees $%.1fM this season", static_cast<double>(tradeNow) / 1e6);
            t.why = buf;
            out.push_back(t);
        }
    }
    std::stable_sort(out.begin(), out.end(), [](const CapMove& a, const CapMove& b) {
        if (a.price != b.price) return a.price > b.price;
        return a.playerId < b.playerId;
    });
    return out;
}

CapMove price_front_load(const World& w, const std::string& team, const std::string& id, Money amount)
{
    const CapPlan& plan = cap_plan(w, team);
    CapMove m;
    m.kind = "front_load";
    m.playerId = id;
    m.amount = amount;
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || amount <= 0) return m;
    const int s = cap_season(w);
    // the base moves from the latest years first (as front_load_contract does)
    Money left = amount;
    for (auto y = it->second.years.rbegin(); y != it->second.years.rend() && left > 0; ++y) {
        if (y->season <= s || y->isVoid || y->option) continue;
        const Money floor = std::max(minimum_salary(w, w.files.count(id) ? w.files.at(id).credited : 0, y->season), y->guaranteed);
        const Money mv = std::min(left, std::max<Money>(0, y->base - floor));
        if (y->season - s < 4) m.capChange[static_cast<std::size_t>(y->season - s)] -= mv;
        left -= mv;
    }
    m.amount = amount - left;
    m.capChange[0] = m.amount;
    // cash the team must spend anyway to reach the floor is nearly free (#40 A1)
    const double floorShare = plan.floorShortfall > 0 ? std::min(1.0, static_cast<double>(plan.floorShortfall) / static_cast<double>(std::max<Money>(1, m.amount))) : 0.0;
    // this season's spare room isn't lost when it goes unspent (rollover carries it), so spending it costs only
    // frontLoadNowShare of a dollar; without rollover it costs in full
    const double nowShare = w.rules.leagueAndCap.capRollover ? CP(w).value("frontLoadNowShare", 0.1) : 1.0;
    const double nowCost = static_cast<double>(m.amount) / 1e6 * plan.seasons[0].pressure * plan.dollarValue * nowShare * (1.0 - floorShare * (1.0 - CP(w).value("floorDiscount", 0.1)));
    std::array<Money, 4> later = m.capChange;
    later[0] = 0;
    m.price = -nowCost - cap_cost(plan, later);
    char buf[120];
    std::snprintf(buf, sizeof buf, "front-load: $%.1fM of later base into this season", static_cast<double>(m.amount) / 1e6);
    m.why = buf;
    return m;
}

} // namespace fmgmt
