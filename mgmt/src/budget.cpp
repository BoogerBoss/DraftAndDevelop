#include "footballmgmt/budget.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/facilities.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/business.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/seat.h"
#include "footballmgmt/sponsors.h"
#include "footballmgmt/stadium.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

const Json& B(const World& w) { return w.businessData; }

double infl(const World& w, int season)
{
    return price_index(w, season); // #17
}

double scale_of(const World& w, const std::string& team, const char* k)
{
    const auto& s = w.teams.at(team).owner.scales;
    auto it = s.find(k);
    return it == s.end() ? 10.5 : it->second;
}

double capM(const World& w, int season) { return static_cast<double>(league_cap(w, season)) / 1e6; }

std::string money(double m)
{
    char buf[32];
    std::snprintf(buf, sizeof buf, m >= 10 || m <= -10 ? "$%.0fM" : "$%.1fM", m);
    return buf;
}

// The share of this league year's regular-season pay still to come (1 before the season, 0 after it)
double pay_left(const World& w)
{
    if (w.year.weekGames.empty()) return 1.0;
    int left = 0;
    for (int d : w.year.weekGames) left += d >= w.today;
    return static_cast<double>(left) / static_cast<double>(w.year.weekGames.size());
}

// What the league's cash floor needs a club to pay its players this league year (the rest of the block's floor
// over the block's years left)
double cash_floor_need_m(const World& w, const std::string& team, int season)
{
    const auto& lc = w.rules.leagueAndCap;
    if (lc.capFloorBlockYears.empty()) return 0.9 * capM(w, season);
    const auto [first, last] = cap_floor_block(w, season);
    double caps = 0, paid = 0;
    for (int y = first; y <= last; ++y) caps += capM(w, y);
    const TeamCap& cap = w.teams.at(team).cap;
    for (int y = std::max(first, w.figures.baseSeason); y < season; ++y)
        if (auto it = cap.cash.find(y); it != cap.cash.end()) paid += static_cast<double>(it->second) / 1e6;
    const double floorTotal = caps * lc.capFloorPercent / 100.0;
    return std::max(0.0, floorTotal - paid) / std::max(1, last - season + 1);
}

// Players still to be paid this league year by the club's contracts (base salaries; practice squad at its rate)
double players_due_m(const World& w, const std::string& team)
{
    const int s = cap_season(w);
    const double left = pay_left(w);
    double m = 0;
    for (const auto& [id, c] : w.contracts) {
        if (c.teamId != team) continue;
        const Player* p = w.player(id);
        if (!p || p->teamId != team) continue;
        if (const ContractYear* y = c.year(s); y && !y->isVoid && !y->option) m += static_cast<double>(y->base) * y->payShare * left / 1e6;
    }
    return m;
}

double staff_committed_m(const World& w, const std::string& team)
{
    double m = staff_payroll_m(w, team) + staff_owed_m(w, team) + w.teams.at(team).clinicSpendM;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && business_role(w, s.role)) m += static_cast<double>(s.salary) / 1e6; // #49: business staff too
    return m;
}

double facilities_spent_m(const World& w, const std::string& team)
{
    double m = 0;
    for (const auto& [ty, f] : w.teams.at(team).facilities) m += f.spentM;
    return m;
}

bool you_run(const World& w, const std::string& team) { return !w.userTeam.empty() && team == w.userTeam; }

double ask_chance(const World& w, const std::string& team, const std::string& area, double nextShare, const std::string& playerId)
{
    const Json& A = B(w).at("ask");
    const OwnerState& o = w.teams.at(team).owner;
    double p = A.value("base", 0.15) + A.value("spending", 0.02) * (scale_of(w, team, "spending") - 10.5) + A.value("standing", 0.3) * (o.standing - 50) / 100.0 +
               A.value("share", 0.45) * std::clamp(nextShare, 0.0, 1.0);
    if (area == "players" && scale_of(w, team, "motive") <= 8) p += A.value("pride", 0.08);
    const Player* pl = playerId.empty() ? nullptr : w.player(playerId);
    if (pl && seen_as_star(w, team, *pl)) p += A.value("star", 0.08); // the owner's star: his club's read (Rob 2026-12-12)
    const BusinessState& b = w.teams.at(team).business;
    if (auto it = b.lastNo.find(playerId.empty() ? area : playerId); it != b.lastNo.end() && w.today - it->second <= A.value("recentDays", 180)) p += A.value("recentNo", -0.2);
    const Json& C = A.at("clamp");
    return std::clamp(p, C[0].get<double>(), C[1].get<double>());
}

// An AI club makes room for `needM` more in `area`: free money from the other areas (above their floors), then the
// owner (out of next year at half), then gives up
bool ai_make_room(World& w, const std::string& team, const std::string& area, double needM, const std::string& playerId)
{
    BusinessState& b = w.teams.at(team).business;
    double short_ = needM - area_free_m(w, team, area);
    if (short_ <= 1e-6) return true;
    for (const auto& other : budget_areas()) {
        if (other == area || short_ <= 1e-6) continue;
        const double room = std::min(area_free_m(w, team, other), b.budget[other] - b.floor[other]);
        const double take = std::min({room, short_, b.ceiling[area] - b.budget[area]});
        if (take > 1e-6 && budget_move(w, team, other, area, take).empty()) short_ -= take;
    }
    if (short_ <= 1e-6) return true;
    // over the ceiling (or nothing left to move): ask the owner, half of it out of next year (once a day at most)
    if (b.ask.day == w.today && b.ask.answer != "yes") return false;
    const OwnerAnswer a = budget_ask_owner(w, team, area, short_, 0.5, playerId);
    if (a.answer == "yes") return true;
    if (a.answer == "counter" && budget_accept_counter(w, team).empty()) return true;
    return false;
}

} // namespace

const std::vector<std::string>& budget_areas()
{
    static const std::vector<std::string> a = {"players", "staff", "facilities"};
    return a;
}

void budget_letter(World& w, const std::string& team, double revenueM, int season)
{
    TeamFile& tf = w.teams.at(team);
    BusinessState& b = tf.business;
    const Json& J = B(w);
    const Json& A = J.at("areas");
    const double idx = infl(w, season);
    const double spending = scale_of(w, team, "spending"), motive = scale_of(w, team, "motive");
    const double sp = std::clamp((spending - 1) / 19.0, 0.0, 1.0);
    const bool pride = motive <= 8, profit = motive >= 13;
    const bool off = business_layer(w) == "off";
    const double cap = capM(w, season);
    // goodwill from his standing at the review (a new GM's first year: neutral)
    const OwnerState& o = tf.owner;
    b.goodwill = 1.0 + (o.gmSeasons == 0 ? 0.0 : J.at("goodwill").value(standing_label(w, o.standing), 0.0));
    // the starting split (his personality) and each area's floor and ceiling
    std::map<std::string, double> start, fl, cl;
    const Json& P = A.at("players");
    const Json& S = A.at("staff");
    const Json& F = A.at("facilities");
    start["players"] = cap * (P.value("start", 1.1) + (pride ? P.value("startPride", 0.05) : 0.0) + (profit ? P.value("startProfit", -0.04) : 0.0));
    fl["players"] = cash_floor_need_m(w, team, season);
    cl["players"] = cap * (P.at("ceiling")[0].get<double>() + (P.at("ceiling")[1].get<double>() - P.at("ceiling")[0].get<double>()) * sp + (pride ? P.value("pride", 0.08) : 0.0) +
                           (profit ? P.value("profit", -0.05) : 0.0));
    const double payroll = staff_committed_m(w, team);
    start["staff"] = std::max(S.value("floor", 55.0) * idx, payroll * (S.value("start", 1.12) + (spending >= 13 ? S.value("startSpender", 0.08) : 0.0)));
    fl["staff"] = S.value("floor", 55.0) * idx;
    cl["staff"] = idx * (S.at("ceiling")[0].get<double>() + (S.at("ceiling")[1].get<double>() - S.at("ceiling")[0].get<double>()) * sp);
    start["facilities"] = idx * (F.value("start", 22.0) + (profit ? F.value("startProfit", 6.0) : 0.0));
    fl["facilities"] = F.value("floor", 10.0) * idx;
    cl["facilities"] = idx * (F.at("ceiling")[0].get<double>() + (F.at("ceiling")[1].get<double>() - F.at("ceiling")[0].get<double>()) * sp);
    // #104: a new stadium being built tightens every ceiling by the owner's share of it (floors stay: a roster above the
    // cap floor is always paid for)
    const double stadiumMult = stadium_ceiling_mult(w, team);
    if (stadiumMult < 1.0) {
        for (const auto& a : budget_areas()) cl[a] *= stadiumMult;
        seat_count(w, "stadium:buildLetters");
        seat_count(w, "stadium:buildCeilingCut", 1.0 - stadiumMult);
    }
    // goodwill moves floors and ceilings with the total (the Players floor never drops under the cash floor's need)
    for (const auto& a : budget_areas()) {
        cl[a] = std::max(cl[a] * b.goodwill, fl[a]);
        if (a != "players") fl[a] = std::max(fl[a] * b.goodwill, area_committed_m(w, team, a));
        cl[a] = std::max(cl[a], fl[a]);
    }
    // the total
    double total = 0;
    b.runningM = J.value("runningCostsM", 45.0) * idx;
    if (off) {
        double base = 0;
        for (const auto& a : budget_areas()) base += std::clamp(start[a], fl[a], cl[a]);
        total = base * b.offScale * b.goodwill;
        b.ownerShare = 0;
    } else {
        const auto& os = J.at("ownerShare");
        b.ownerShare = std::clamp(os[0].get<double>() + (os[1].get<double>() - os[0].get<double>()) * (motive - 1) / 19.0 + 0.0, 0.05, 0.5);
        total = (revenueM * (1.0 - b.ownerShare) - b.runningM) * b.goodwill;
    }
    b.lastCarryM = b.carryM;
    const double sponsorM = sponsor_take_next_year(w, team); // #49 B7: C6's repayment, C13's bet, C14's wins
    total += b.carryM - b.nextPaybackM + sponsorM;
    b.paybackM = b.nextPaybackM;
    b.nextPaybackM = 0;
    const double carried = b.carryM;
    b.carryM = 0;
    // split: his starting shares scaled to the total, inside floors and ceilings; floors win a short year (he pays),
    // a total over every ceiling stays with him
    double startSum = 0;
    for (const auto& a : budget_areas()) startSum += start[a];
    std::map<std::string, double> v;
    for (const auto& a : budget_areas()) v[a] = std::clamp(startSum > 0 ? total * start[a] / startSum : start[a], fl[a], cl[a]);
    for (int pass = 0; pass < 6; ++pass) {
        double sum = 0, room = 0;
        for (const auto& a : budget_areas()) sum += v[a];
        const double left = total - sum;
        if (std::abs(left) < 0.01) break;
        for (const auto& a : budget_areas()) room += left > 0 ? cl[a] - v[a] : v[a] - fl[a];
        if (room <= 1e-9) break;
        for (const auto& a : budget_areas()) {
            const double r = left > 0 ? cl[a] - v[a] : v[a] - fl[a];
            v[a] = std::clamp(v[a] + left * r / room, fl[a], cl[a]);
        }
    }
    b.budget.clear();
    b.floor = fl;
    b.ceiling = cl;
    b.letterSplit = v;
    b.totalBudgetM = 0;
    for (const auto& a : budget_areas()) {
        b.budget[a] = v[a];
        b.totalBudgetM += v[a];
    }
    // the soak's reads (#49): an area under its floor; the change on last year's total is read in budget_ai_moves
    for (const auto& a : budget_areas())
        if (b.budget[a] < b.floor[a] - 0.5) seat_count(w, "budget:underFloor");
    if (stadiumMult < 1.0) seat_count(w, "stadium:buildPlayersRoomM", (b.ceiling["players"] - b.floor["players"]) / infl(w, season)); // #104 soak: room over the cash floor
    b.prevTotalM = b.letterSeason == season - 1 ? b.lastTotalM : 0.0;
    b.lastTotalM = b.totalBudgetM;
    b.prevLetterRevenueM = b.letterSeason == season - 1 ? b.letterRevenueM : 0.0; // #103: the news reads the revenue's move
    b.letterRevenueM = revenueM;
    b.letterSeason = season;
    // one line on why
    const std::string gw = b.goodwill > 1.001 ? "a good season: I'm giving you a little more" : b.goodwill < 0.999 ? "a poor season: there's a little less this year" : "the same terms as before";
    b.letterWhy = "Your budget for " + std::to_string(season) + ": " + money(b.totalBudgetM) + " (" + gw + ")" + (carried > 0.05 ? "; carried over " + money(carried) : "") +
                  (b.paybackM > 0.05 ? "; repaying last year's advance " + money(b.paybackM) : "") +
                  (std::abs(sponsorM) > 0.05 ? std::string("; last year's sponsor ") + (sponsorM > 0 ? "adds " : "takes ") + money(std::abs(sponsorM)) : "");
}

double area_committed_m(const World& w, const std::string& team, const std::string& area)
{
    if (area == "players") {
        const auto& cash = w.teams.at(team).cap.cash;
        auto it = cash.find(cap_season(w));
        return (it == cash.end() ? 0.0 : static_cast<double>(it->second) / 1e6) + players_due_m(w, team);
    }
    if (area == "staff") return staff_committed_m(w, team);
    if (area == "facilities") return facilities_committed_m(w, team); // #78: upkeep, project payments so far and still due
    return 0;
}

double area_free_m(const World& w, const std::string& team, const std::string& area)
{
    const BusinessState& b = w.teams.at(team).business;
    auto it = b.budget.find(area);
    if (it == b.budget.end()) return 1e9; // no letter yet: nothing to check against
    return it->second - area_committed_m(w, team, area);
}

std::vector<BudgetYear> budget_outlook(const World& w, const std::string& team, int years)
{
    std::vector<BudgetYear> out;
    const int s = cap_season(w);
    const BusinessState& b = w.teams.at(team).business;
    for (int k = 1; k <= years; ++k) {
        BudgetYear y;
        y.season = s + k;
        y.forecastM = b.totalBudgetM * price_index(w, s + k) * tv_factor(w, s + k) / (price_index(w, s) * tv_factor(w, s)); // #17: prices and the TV deal
        double pl = 0;
        for (const auto& [id, c] : w.contracts)
            if (c.teamId == team)
                if (const ContractYear* cy = c.year(s + k); cy && !cy->isVoid && !cy->option) pl += static_cast<double>(cy->base + cy->rosterBonus + cy->workoutBonus) / 1e6;
        double st = 0;
        for (const auto& x : w.st.staff)
            if (x.teamId == team && x.contractEnd >= s + k) st += static_cast<double>(x.salary) / 1e6;
        y.committed["players"] = pl;
        y.committed["staff"] = st;
        y.committed["facilities"] = facilities_due_in_m(w, team, s + k); // #78: projects' payments and upkeep
        out.push_back(y);
    }
    return out;
}

std::string budget_move(World& w, const std::string& team, const std::string& from, const std::string& to, double amountM)
{
    BusinessState& b = w.teams.at(team).business;
    if (!b.budget.count(from) || !b.budget.count(to) || from == to) return "no such area";
    if (amountM <= 0) return "nothing to move";
    if (from == "facilities" && sponsor_facilities_locked(w, team)) return "Facilities are locked this year (a sponsor's terms)";
    if (b.budget[from] - amountM < b.floor[from] - 1e-6) return "that would take " + from + " under its floor (" + money(b.floor[from]) + ")";
    const double free = area_free_m(w, team, from);
    if (amountM > free + 1e-6) return b.floor.count(from) ? from + " has " + money(std::max(0.0, free)) + " free" : "not free";
    if (b.budget[to] + amountM > b.ceiling[to] + 1e-6) return "that would take " + to + " over its ceiling (" + money(b.ceiling[to]) + "): ask the owner";
    b.budget[from] -= amountM;
    b.budget[to] += amountM;
    w.log_tx(team, "budget_move", "", money(amountM) + " from " + from + " to " + to);
    return "";
}

OwnerAnswer budget_ask_owner(World& w, const std::string& team, const std::string& area, double amountM, double nextShare, const std::string& playerId)
{
    BusinessState& b = w.teams.at(team).business;
    OwnerAnswer out;
    if (!b.budget.count(area) || amountM <= 0) {
        out.answer = "no";
        return out;
    }
    nextShare = std::clamp(nextShare, 0.0, 1.0);
    const double p = ask_chance(w, team, area, nextShare, playerId);
    Rng r(w.seed ^ Rng::hash("budget-ask/" + team + "/" + area + "/" + playerId + "/" + std::to_string(w.today)), 79);
    BusinessState::Ask a;
    a.day = w.today;
    a.area = area;
    a.playerId = playerId;
    a.amountM = amountM;
    a.share = nextShare;
    if (r.chance(p)) {
        b.budget[area] += amountM;
        b.ceiling[area] = std::max(b.ceiling[area], b.budget[area]);
        b.nextPaybackM += amountM * nextShare;
        a.answer = out.answer = "yes";
        w.log_tx(team, "owner_budget", playerId, "yes: " + money(amountM) + " into " + area + (nextShare > 0 ? ", " + std::to_string(static_cast<int>(std::lround(nextShare * 100))) + " % of it from next year" : ""));
    } else if (nextShare < 0.999 && r.chance(B(w).at("ask").value("counter", 0.4))) {
        a.answer = out.answer = "counter";
        a.counterShare = out.counterShare = std::min(1.0, nextShare + B(w).at("ask").value("counterStep", 0.35));
        w.log_tx(team, "owner_budget", playerId, "counter: " + money(amountM) + " into " + area + " if " + std::to_string(static_cast<int>(std::lround(a.counterShare * 100))) + " % comes from next year");
    } else {
        a.answer = out.answer = "no";
        b.lastNo[playerId.empty() ? area : playerId] = w.today;
        w.log_tx(team, "owner_budget", playerId, "no: " + money(amountM) + " into " + area);
    }
    b.ask = a;
    return out;
}

std::string budget_accept_counter(World& w, const std::string& team)
{
    BusinessState& b = w.teams.at(team).business;
    if (b.ask.answer != "counter" || b.ask.day != w.today) return "no counter to accept";
    b.budget[b.ask.area] += b.ask.amountM;
    b.ceiling[b.ask.area] = std::max(b.ceiling[b.ask.area], b.budget[b.ask.area]);
    b.nextPaybackM += b.ask.amountM * b.ask.counterShare;
    b.ask.answer = "yes";
    w.log_tx(team, "owner_budget", b.ask.playerId, "counter accepted: " + money(b.ask.amountM) + " into " + b.ask.area);
    return "";
}

double comfort_line_m(const World& w, const std::string& team, int* years)
{
    const Json& C = B(w).at("comfort");
    const double spending = scale_of(w, team, "spending"), motive = scale_of(w, team, "motive");
    const int market = w.L.city_of(team).marketIndex;
    const int s = cap_season(w);
    double line = capM(w, s) * (C.value("cap", 0.10) + C.value("spending", 0.05) * (spending - 10.5) / 9.5 + (motive <= 8 ? C.value("pride", 0.02) : 0.0) +
                                C.value("market", 0.01) * (market - 3));
    // the cash floor raises it by the shortfall (he'd pay it anyway)
    const double need = cash_floor_need_m(w, team, s), have = area_committed_m(w, team, "players");
    line += std::max(0.0, need - have);
    if (years) {
        const Json& Y = C.at("years");
        *years = static_cast<int>(std::lround(Y[0].get<double>() + (Y[1].get<double>() - Y[0].get<double>()) * std::clamp((spending - 1) / 19.0, 0.0, 1.0)));
    }
    return std::max(0.0, line);
}

std::string owner_deal_ok(World& w, const std::string& team, const std::string& playerId, double guaranteedM, int years)
{
    BusinessState& b = w.teams.at(team).business;
    const std::string key = playerId + "|" + std::to_string(cap_season(w));
    if (auto it = b.dealOk.find(key); it != b.dealOk.end()) return it->second ? "yes" : "no";
    int lineYears = 0;
    const double line = comfort_line_m(w, team, &lineYears);
    if (guaranteedM <= line + 1e-6 && years <= lineYears) return "yes";
    const Json& K = B(w).at("comfort").at("ok");
    const OwnerState& o = w.teams.at(team).owner;
    double p = K.value("base", 0.35) + K.value("spending", 0.02) * (scale_of(w, team, "spending") - 10.5) + K.value("standing", 0.3) * (o.standing - 50) / 100.0;
    if (scale_of(w, team, "motive") <= 8) p += K.value("pride", 0.1);
    if (const Player* pl = w.player(playerId); pl && seen_as_star(w, team, *pl)) p += K.value("star", 0.15); // his club's read
    if (auto it = b.lastNo.find(playerId); it != b.lastNo.end() && w.today - it->second <= B(w).at("ask").value("recentDays", 180)) p += B(w).at("ask").value("recentNo", -0.2);
    const Json& C = K.at("clamp");
    Rng r(w.seed ^ Rng::hash("owner-deal/" + key), 83);
    const bool yes = r.chance(std::clamp(p, C[0].get<double>(), C[1].get<double>()));
    b.dealOk[key] = yes ? 1 : 0;
    if (!yes) b.lastNo[playerId] = w.today;
    w.log_tx(team, "owner_deal", playerId, std::string(yes ? "yes" : "no") + ": " + money(guaranteedM) + " guaranteed over his line (" + money(line) + ", " + std::to_string(lineYears) + " years)");
    return yes ? "yes" : "no";
}

double contract_cash_this_year_m(const World& w, const Contract& c)
{
    double m = 0;
    for (const auto& bo : c.bonuses) m += static_cast<double>(bo.amount) / 1e6; // signing bonuses: all up front
    if (const ContractYear* y = c.year(cap_season(w)); y && !y->isVoid && !y->option) {
        const double share = w.part() == "regular" ? y->payShare : pay_left(w) * y->payShare;
        m += static_cast<double>(y->base) * share / 1e6;
    }
    return m;
}

double contract_guaranteed_m(const Contract& c)
{
    double m = 0;
    for (const auto& b : c.bonuses) m += static_cast<double>(b.amount) / 1e6;
    for (const auto& y : c.years)
        if (!y.isVoid) m += static_cast<double>(y.guarantee == Guarantee::Full ? y.base : y.guaranteed) / 1e6;
    return m;
}

std::string budget_check_cash(World& w, const std::string& team, double needM, const std::string& playerId)
{
    if (!w.teams.count(team) || !w.teams.at(team).business.budget.count("players")) return "";
    const double free = area_free_m(w, team, "players");
    if (needM <= free + 1e-6) return "";
    if (!you_run(w, team) && ai_make_room(w, team, "players", needM, playerId)) return "";
    return "Players: " + money(std::max(0.0, area_free_m(w, team, "players"))) + " free, this needs " + money(needM) + ". Move money in, or ask the owner.";
}

std::string budget_check_contract(World& w, const Contract& c)
{
    // the draft's deals, the practice squad and minimum-type deals (promotions, poaching, futures) always fit
    if (c.kind == "rookie" || c.kind == "practice_squad" || c.kind == "minimum" || c.kind == "futures") return "";
    const double cash = contract_cash_this_year_m(w, c);
    const double cheap = B(w).value("cheapDeal", 1.2) * static_cast<double>(minimum_salary(w, 0, cap_season(w))) / 1e6;
    if (cash <= cheap) return "";
    // B6: over the owner's comfort line needs his OK (AI clubs ask at once; yours waits for your ask)
    const double g = contract_guaranteed_m(c);
    int lineYears = 0;
    const double line = comfort_line_m(w, c.teamId, &lineYears);
    int gYears = 0;
    for (const auto& y : c.years) gYears += !y.isVoid && (y.guarantee == Guarantee::Full || y.guaranteed > 0);
    if (g > line + 1e-6 || gYears > lineYears) {
        const BusinessState& b = w.teams.at(c.teamId).business;
        const std::string key = c.playerId + "|" + std::to_string(cap_season(w));
        auto it = b.dealOk.find(key);
        if (you_run(w, c.teamId)) {
            if (it == b.dealOk.end() || !it->second) return "Needs the owner's OK (" + money(g) + " guaranteed; he's comfortable up to " + money(line) + ", " + std::to_string(lineYears) + " years)";
        } else if (owner_deal_ok(w, c.teamId, c.playerId, g, gYears) != "yes")
            return "the owner said no (" + money(g) + " guaranteed)";
    }
    const std::string out = budget_check_cash(w, c.teamId, cash, c.playerId);
    if (out.empty() && (c.kind == "veteran" || c.kind == "franchise" || c.kind == "transition")) {
        double bonus = 0;
        for (const auto& bo : c.bonuses) bonus += static_cast<double>(bo.amount) / 1e6;
        if (bonus >= 0.03 * capM(w, cap_season(w))) {
            seat_count(w, "budget:bigBonus");
            seat_count(w, "budget:bigBonus:" + c.teamId);
        }
    }
    return out;
}

std::string budget_check_staff(World& w, const std::string& team, double salaryM)
{
    if (!w.teams.count(team) || !w.teams.at(team).business.budget.count("staff")) return "";
    if (salaryM <= area_free_m(w, team, "staff") + 1e-6) return "";
    if (!you_run(w, team) && ai_make_room(w, team, "staff", salaryM, "")) return "";
    return "Staff: " + money(std::max(0.0, area_free_m(w, team, "staff"))) + " free, this needs " + money(salaryM) + ". Move money in, or ask the owner.";
}

std::string budget_check_facilities(World& w, const std::string& team, double needM)
{
    if (!w.teams.count(team) || !w.teams.at(team).business.budget.count("facilities")) return "";
    if (needM <= area_free_m(w, team, "facilities") + 1e-6) return "";
    if (!you_run(w, team) && ai_make_room(w, team, "facilities", needM, "")) return "";
    return "Facilities: " + money(std::max(0.0, area_free_m(w, team, "facilities"))) + " free, this needs " + money(needM) + ". Move money in, or ask the owner.";
}

void budget_cover_staff(World& w, const std::string& team, const std::string& why)
{
    if (!w.teams.count(team) || !w.teams.at(team).business.budget.count("staff")) return;
    const double short_ = -area_free_m(w, team, "staff");
    if (short_ <= 1e-6) return;
    if (!you_run(w, team) && ai_make_room(w, team, "staff", 0.0, "")) {
        if (area_free_m(w, team, "staff") >= -1e-6) return;
    }
    BusinessState& b = w.teams.at(team).business;
    const double still = -area_free_m(w, team, "staff");
    if (still <= 1e-6) return;
    b.budget["staff"] += still;
    b.ceiling["staff"] = std::max(b.ceiling["staff"], b.budget["staff"]);
    b.totalBudgetM += still;
    seat_count(w, "budget:ownerCoveredSeat");
    w.log_tx(team, "budget_cover", "", "the owner covers " + money(still) + " in Staff (" + why + ")");
}

void budget_daily(World& w)
{
    for (const auto& t : w.L.teams) budget_cover_staff(w, t.id, "commitments");
}

void budget_season_end(World& w)
{
    const Json& U = B(w).at("unspent");
    for (const auto& t : w.L.teams) {
        BusinessState& b = w.teams.at(t.id).business;
        if (b.letterSeason != w.year.season || b.budget.empty()) continue;
        double unspent = 0;
        for (const auto& a : budget_areas()) unspent += std::max(0.0, area_free_m(w, t.id, a));
        if (unspent <= 0.05) continue;
        // he keeps a share: profit owners more, pride owners less; more after a poor season
        const double motive = scale_of(w, t.id, "motive");
        const double standing = w.teams.at(t.id).owner.standing;
        const Json& K = U.at("keep");
        const double keep = std::clamp(K[0].get<double>() + (K[1].get<double>() - K[0].get<double>()) * (0.7 * (motive - 1) / 19.0 + 0.3 * (1.0 - standing / 100.0)), K[0].get<double>(),
                                       K[1].get<double>());
        b.keptM = unspent * keep;
        b.carryM = unspent - b.keptM;
        // no hoarding (Rob): the carry-over is capped at `carryMax` of the total; the rest is his too
        const double carryMax = U.value("carryMax", 0.06) * b.totalBudgetM;
        if (b.carryM > carryMax) {
            b.keptM += b.carryM - carryMax;
            b.carryM = carryMax;
        }
        const double pts = std::min(U.value("moneyMax", 6.0), U.value("moneyPoints", 0.6) * 100.0 * b.keptM / std::max(1.0, b.totalBudgetM));
        if (pts > 0.05) owner_add_area(w, t.id, "money", pts, "Unspent money back to him");
        w.log_tx(t.id, "budget_unspent", "", money(unspent) + " unspent: the owner keeps " + money(b.keptM) + ", " + money(b.carryM) + " carries over");
    }
}

void budget_news(World& w, int season)
{
    if (!B(w).contains("budgetNews")) return;
    const Json& N = B(w).at("budgetNews");
    // each letter's total against last year's, over the league's mean change (prices and league revenue growth out)
    double sum = 0, revSum = 0;
    int n = 0, revN = 0;
    for (const auto& t : w.L.teams) {
        const BusinessState& bs = w.teams.at(t.id).business;
        if (bs.letterSeason != season || bs.prevTotalM <= 0) continue;
        sum += bs.lastTotalM / bs.prevTotalM;
        ++n;
        if (bs.prevLetterRevenueM > 0) { revSum += bs.letterRevenueM / bs.prevLetterRevenueM; ++revN; }
    }
    if (n == 0 || sum <= 0) return;
    const double mean = sum / n, revMean = revN > 0 ? revSum / revN : 1.0;
    std::vector<std::pair<double, std::string>> moves;
    for (const auto& t : w.L.teams) {
        const BusinessState& bs = w.teams.at(t.id).business;
        if (bs.letterSeason != season || bs.prevTotalM <= 0) continue;
        const double ch = bs.lastTotalM / bs.prevTotalM / mean - 1.0;
        if (std::abs(ch) >= N.value("threshold", 0.10)) moves.push_back({ch, t.id});
    }
    std::stable_sort(moves.begin(), moves.end(), [](const auto& a, const auto& b) { return std::abs(a.first) > std::abs(b.first); });
    const int cap = N.value("perSeason", 6);
    int told = 0;
    for (const auto& [ch, team] : moves) {
        if (told >= cap) break;
        const BusinessState& bs = w.teams.at(team).business;
        const bool up = ch > 0;
        // his reasons, from #49's drivers: last season, the money coming in, last year's carry-over or advance, a build
        std::vector<std::pair<std::string, std::string>> why; // (preposition, phrase)
        const SeasonResult* last = w.history.empty() ? nullptr : &w.history.back();
        const double pct = last ? last->standings.of(team).pct() : 0.5;
        const double rev = bs.prevLetterRevenueM > 0 && revMean > 0 ? bs.letterRevenueM / bs.prevLetterRevenueM / revMean - 1.0 : 0.0;
        double fillNow = -1, fillBefore = -1;
        if (bs.history.size() >= 2) {
            const BusinessBooks& a = bs.history[bs.history.size() - 1];
            const BusinessBooks& b0 = bs.history[bs.history.size() - 2];
            if (a.capacity > 0) fillNow = a.attendance / a.capacity;
            if (b0.capacity > 0) fillBefore = b0.attendance / b0.capacity;
        }
        const bool attendanceDown = fillNow >= 0 && fillBefore >= 0 && fillNow < fillBefore - 0.03;
        const double revWord = N.value("revenueWord", 0.05);
        if (up) {
            if (last && last->bracket.champion == team) why.push_back({"after", "the title run"});
            else if (pct > 0.5 && bs.goodwill > 1.0) why.push_back({"after", "a winning season"});
            if (rev >= revWord) why.push_back({"on", "rising revenue"});
            if (bs.lastCarryM > 0.03 * bs.totalBudgetM) why.push_back({"with", "last year's savings carried over"});
            if (why.empty()) why.push_back({"as", "the books allow it"});
        } else {
            if (pct < 0.5) why.push_back({"after", "a losing season"});
            if (attendanceDown) why.push_back({"after", "falling attendance"});
            else if (rev <= -revWord) why.push_back({"after", "falling revenue"});
            if (stadium_building(w, team)) why.push_back({"while", "the new stadium is built"});
            if (bs.paybackM > 0.03 * bs.totalBudgetM) why.push_back({"while", "the club repays an advance"});
            if (why.empty()) why.push_back({"to", "rein in costs"});
        }
        std::string reason = why[0].first + " " + why[0].second;
        if (why.size() > 1) reason += " and " + (why[1].first == why[0].first ? why[1].second : why[1].first + " " + why[1].second);
        const std::string city = w.L.team(team).city;
        NewsItem item;
        item.day = w.today;
        item.team = team;
        item.kind = "budget";
        item.tier = "feed";
        item.headline = up ? city + "'s owner hands his GM a bigger budget " + reason : city + "'s owner tightens the purse strings " + reason; // words, never numbers
        w.news.push_back(item);
        seat_count(w, "news:budget");
        seat_count(w, up ? "news:budgetUp" : "news:budgetDown");
        ++told;
    }
    w.stadiums.budgetNews[season] = told;
}

void budget_ai_moves(World& w)
{
    const Json& M = B(w).at("aiMoves");
    {
        double lo = 1e18, hi = 0, carry = 0;
        for (const auto& t : w.L.teams) {
            const BusinessState& bs = w.teams.at(t.id).business;
            lo = std::min(lo, bs.totalBudgetM);
            hi = std::max(hi, bs.totalBudgetM);
            carry = std::max(carry, bs.lastCarryM);
        }
        const Json& Fc = w.facilityData;
        const double project = Fc.value("cost", 12.0) * std::pow(4.0, Fc.value("costExponent", 1.6)) * infl(w, w.year.season); // a level-4 build
        if (lo > 0 && lo < 1e17) seat_count(w, "budget:spread", hi / lo);
        // the total after a title or a losing season, against the league's mean change (prices and revenue growth out)
        double sum = 0;
        int n = 0;
        for (const auto& t : w.L.teams) {
            const BusinessState& bs = w.teams.at(t.id).business;
            if (bs.prevTotalM > 0) { sum += bs.lastTotalM / bs.prevTotalM; ++n; }
        }
        if (n > 0 && !w.history.empty())
            for (const auto& t : w.L.teams) {
                const BusinessState& bs = w.teams.at(t.id).business;
                if (bs.prevTotalM <= 0) continue;
                const double ch = 100.0 * (bs.lastTotalM / bs.prevTotalM / (sum / n) - 1.0);
                if (w.history.back().bracket.champion == t.id) {
                    seat_count(w, "budget:afterTitleN");
                    seat_count(w, "budget:afterTitleSum", ch);
                } else if (w.history.back().standings.of(t.id).pct() < 0.5) {
                    seat_count(w, "budget:afterLosingN");
                    seat_count(w, "budget:afterLosingSum", ch);
                }
            }
        seat_count(w, "budget:seasons");
        seat_count(w, "budget:carryProjects", project > 0 ? carry / project : 0.0);
    }
    for (const auto& t : w.L.teams) {
        if (you_run(w, t.id)) continue;
        BusinessState& b = w.teams.at(t.id).business;
        if (b.budget.empty()) continue;
        const double winNow = w.teams.at(t.id).philosophy.get("win_now");
        if (winNow >= M.value("winNowFrom", 13.0)) {
            for (const char* from : {"facilities", "staff"}) {
                const double room = std::min(area_free_m(w, t.id, from), b.budget[from] - b.floor[from]) * M.value("contender", 0.5);
                const double take = std::min(room, b.ceiling["players"] - b.budget["players"]);
                if (take > 0.5) budget_move(w, t.id, from, "players", take);
            }
        } else if (winNow <= M.value("rebuildTo", 8.0)) {
            const double room = std::min(area_free_m(w, t.id, "players"), b.budget["players"] - b.floor["players"]) * M.value("rebuilder", 0.4);
            for (const char* to : {"staff", "facilities"}) {
                const double take = std::min(room / 2, b.ceiling[to] - b.budget[to]);
                if (take > 0.5) budget_move(w, t.id, "players", to, take);
            }
        }
    }
}

Json budget_view(const World& w, const std::string& team)
{
    const BusinessState& b = w.teams.at(team).business;
    Json v = Json::object();
    v["season"] = b.letterSeason;
    v["total"] = std::round(b.totalBudgetM * 10) / 10;
    v["letter"] = b.letterWhy;
    v["goodwill"] = std::round((b.goodwill - 1.0) * 1000) / 10;
    v["ownerShare"] = std::round(b.ownerShare * 1000) / 10;
    v["carriedOver"] = std::round(b.carryM * 10) / 10;
    v["repaying"] = std::round(b.paybackM * 10) / 10;
    v["repayNextYear"] = std::round(b.nextPaybackM * 10) / 10;
    Json areas = Json::array();
    const Json& A = B(w).at("areas");
    for (const auto& a : budget_areas()) {
        Json x = Json::object();
        x["id"] = a;
        x["label"] = A.contains(a) ? A.at(a).value("label", a) : a;
        auto get = [&](const std::map<std::string, double>& m) { auto it = m.find(a); return it == m.end() ? 0.0 : std::round(it->second * 10) / 10; };
        x["money"] = get(b.budget);
        x["floor"] = get(b.floor);
        x["ceiling"] = get(b.ceiling);
        x["letter"] = get(b.letterSplit);
        x["committed"] = std::round(area_committed_m(w, team, a) * 10) / 10;
        x["free"] = std::round(area_free_m(w, team, a) * 10) / 10;
        areas.push_back(x);
    }
    v["areas"] = areas;
    Json out = Json::array();
    for (const auto& y : budget_outlook(w, team)) {
        Json x = Json::object();
        x["season"] = y.season;
        x["forecast"] = std::round(y.forecastM * 10) / 10;
        for (const auto& [a, m] : y.committed) x[a] = std::round(m * 10) / 10;
        out.push_back(x);
    }
    v["outlook"] = out;
    int years = 0;
    const double line = comfort_line_m(w, team, &years);
    v["comfort"] = "Comfortable up to " + money(line) + " guaranteed, " + std::to_string(years) + " years";
    if (b.ask.day >= 0) v["ask"] = Json::object({{"area", b.ask.area}, {"amount", std::round(b.ask.amountM * 10) / 10}, {"answer", b.ask.answer}, {"counterShare", b.ask.counterShare}});
    return v;
}

} // namespace fmgmt
