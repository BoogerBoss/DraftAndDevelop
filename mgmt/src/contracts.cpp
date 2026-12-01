#include "footballmgmt/contracts.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/contract_grades.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>

#include "footballmgmt/contract_bets.h"
#include "footballmgmt/negotiation.h"

namespace fmgmt {

namespace {

bool full_model(const World& w) { return w.rules.leagueAndCap.capModel == CapModel::Full; }

Money round_to(double v, Money step = 5000) { return static_cast<Money>(std::llround(v / static_cast<double>(step))) * step; }

std::string pos_key(const Player& p)
{
    if (p.group == "ST") return p.position;
    if (p.group == "OL") return p.position == "LT" || p.position == "RT" ? "OT" : "IOL"; // MG24P: tackles vs interior
    return p.group;
}

double interp(const std::vector<std::pair<int, double>>& a, int x, bool logLinear)
{
    if (x <= a.front().first) return a.front().second;
    if (x >= a.back().first) return a.back().second;
    for (std::size_t i = 1; i < a.size(); ++i)
        if (x <= a[i].first) {
            const double t = static_cast<double>(x - a[i - 1].first) / (a[i].first - a[i - 1].first);
            if (logLinear) return std::exp(std::log(a[i - 1].second) + t * (std::log(a[i].second) - std::log(a[i - 1].second)));
            return a[i - 1].second + t * (a[i].second - a[i - 1].second);
        }
    return a.back().second;
}

int credited_of(const World& w, const std::string& id)
{
    auto it = w.files.find(id);
    return it == w.files.end() ? 0 : it->second.credited;
}

int league_year_day(const World& w, int season) { return day_number(season, w.yearData.startMonth, w.yearData.startDay); }

int june1_day(int season) { return day_number(season, 6, 1); }

void add_cash(World& w, const std::string& team, Money m) { w.teams[team].cap.cash[cap_season(w)] += m; }

void book_dead(World& w, const std::string& team, int season, const std::string& id, Money amount, const std::string& reason)
{
    if (amount == 0) return;
    w.teams[team].cap.dead.push_back({season, w.today, id, reason, amount});
}

// Spread `amount` over the first `n` seasons from `first` that exist in the contract.
void prorate(Contract& c, Money amount, int first, int n)
{
    std::vector<ContractYear*> ys;
    for (auto& y : c.years)
        if (y.season >= first && static_cast<int>(ys.size()) < n) ys.push_back(&y);
    if (ys.empty()) return;
    const Money each = amount / static_cast<Money>(ys.size());
    Money left = amount;
    for (std::size_t i = 0; i < ys.size(); ++i) {
        const Money part = i + 1 == ys.size() ? left : each;
        ys[i]->proration += part;
        left -= part;
    }
}

} // namespace

// ------------------------------------------------------------------ league numbers
int cap_season(const World& w) { return w.year.season; }

Money league_cap(const World& w, int season)
{
    auto it = w.capBySeason.find(season);
    if (it != w.capBySeason.end()) return it->second;
    const auto& lc = w.rules.leagueAndCap;
    if (!w.capBySeason.empty() && w.capBySeason.begin()->first < season) { // MG32: project from the last cap set (league revenue, U8)
        auto last = w.capBySeason.lower_bound(season);
        --last;
        return round_to(static_cast<double>(last->second) * std::pow(1.0 + lc.capGrowthPercent / 100.0, season - last->first), 100000);
    }
    return round_to(static_cast<double>(lc.capAmount) * std::pow(1.0 + lc.capGrowthPercent / 100.0, season - w.figures.baseSeason), 100000);
}

Money minimum_salary(const World& w, int credited, int season)
{
    const auto& t = w.figures.minimumSalary;
    const Money base = t[static_cast<std::size_t>(std::clamp(credited, 0, static_cast<int>(t.size()) - 1))];
    if (w.figures.minimumGrowsWithCap) // MG24P: a share of the cap
        return round_to(static_cast<double>(base) * static_cast<double>(league_cap(w, season)) / static_cast<double>(league_cap(w, w.figures.baseSeason)), 5000);
    return base + w.figures.minimumStep * std::max(0, season - w.figures.baseSeason);
}

double market_cap_factor(const World& w, int season)
{
    // F72 / AV4 (#9 section 7): prices follow the money teams have: the cap plus the league's mean carryover (as a
    // share of the cap, x carryPriced, at most carryMax). Without it league-wide carryover could only grow.
    const Json& J = w.faData.contains("market") ? w.faData.at("market") : Json::object();
    const double priced = J.value("carryPriced", 0.0);
    if (priced <= 0 || !w.rules.leagueAndCap.capRollover) return 1.0;
    static struct { int day = -1; std::uint64_t serial = 0; std::map<int, double> by; } c;
    if (c.day != w.today || c.serial != w.serial) { c.day = w.today; c.serial = w.serial; c.by.clear(); }
    if (auto it = c.by.find(season); it != c.by.end()) return it->second;
    // the latest season whose carryover is set (next season's isn't until the league year turns)
    double sum = 0;
    int n = 0;
    for (int s = season; s >= season - 1 && n == 0; --s)
        for (const auto& [id, tf] : w.teams)
            if (auto r = tf.cap.rollover.find(s); r != tf.cap.rollover.end()) { sum += static_cast<double>(r->second) / static_cast<double>(std::max<Money>(1, league_cap(w, s))); ++n; }
    const double share = n ? std::max(0.0, sum / static_cast<double>(w.teams.size())) : 0.0;
    const double f = 1.0 + std::min(J.value("carryMax", 0.3), priced * share);
    c.by[season] = f;
    return f;
}

Money market_apy(const World& w, const Player& p, int season)
{
    const auto& m = w.market;
    auto it = m.topShare.find(pos_key(p));
    const double share = it == m.topShare.end() ? 0.05 : it->second;
    const double cap = static_cast<double>(league_cap(w, season)) * market_cap_factor(w, season);
    const double minS = static_cast<double>(minimum_salary(w, credited_of(w, p.id), season));
    const double f = std::clamp((p.overall - m.floorOverall) / (m.topOverall - m.floorOverall), 0.0, 1.0);
    double v = minS + (share * cap - minS) * std::pow(f, m.curve);
    // age (MG24P: by position)
    const auto ag = m.ageByGroup.find(p.group == "ST" ? p.position : p.group);
    const int from = ag != m.ageByGroup.end() ? ag->second.first : p.group == "RB" ? m.rbAgeFrom : m.ageFrom;
    const double per = ag != m.ageByGroup.end() ? ag->second.second : m.agePerYear;
    if (p.age > from) v *= std::max(m.ageFloor, 1.0 - per * (p.age - from));
    // last season's production against what his rating predicts
    auto fit = w.files.find(p.id);
    if (fit != w.files.end())
        if (const SeasonLine* l = fit->second.line_of(season - 1); l && l->gamesActive >= 4 && l->snaps > 1) {
            const double perSnap = l->production / l->snaps, expected = (p.overall - 50) / 25.0;
            v *= 1.0 + m.production * std::clamp(perSnap - expected, -1.0, 1.0);
        }
    return std::max(static_cast<Money>(minS), round_to(v, 10000));
}

int rookie_scale_pick(const World& w, int pick)
{
    const int teams = std::max<int>(1, static_cast<int>(w.L.teams.size()));
    if (pick <= 0 || teams == w.figures.rookieScaleTeams) return pick;
    return 1 + static_cast<int>(std::lround(static_cast<double>(pick - 1) * w.figures.rookieScaleTeams / teams));
}

std::pair<Money, Money> rookie_scale(const World& w, int pick, int season)
{
    const double share = interp(w.figures.rookieScale, pick, true);
    const Money total = round_to(share * static_cast<double>(league_cap(w, season)), 1000);
    const double b = interp(w.figures.rookieBonusShare, pick, false);
    return {total, round_to(static_cast<double>(total) * b, 1000)};
}

// ------------------------------------------------------------------ cap maths
Money cap_hit(const World& w, const Contract& c, int season)
{
    const ContractYear* y = c.year(season);
    if (!y || y->isVoid || y->option) return 0;
    if (c.vetBenefit && season == c.first_season())
        return minimum_salary(w, w.figures.vetBenefitCountsAs, season) + y->proration + y->rosterBonus + y->workoutBonus;
    // #45 A9: a mid-season signing's base counts only for the weeks left (payShare); bonuses and incentives in full
    const Money base = y->payShare < 1.0 ? static_cast<Money>(static_cast<double>(y->base) * y->payShare) : y->base;
    return base + y->rosterBonus + y->workoutBonus + y->proration + y->ltbe + likely_incentives(c, season); // #45 A4
}

bool top51_now(const World& w)
{
    // until the cut-down to 53 (rosters are then ~51 + IR + practice squad and everything counts)
    return w.rules.leagueAndCap.offseasonCapRule == OffseasonCapRule::Top51 && w.today >= w.year.start && w.today < w.year.day_of("cutdown");
}

Money team_cap_used(const World& w, const std::string& team, int season)
{
    if (!w.rules.leagueAndCap.capEnabled) return 0;
    std::vector<Money> hits;
    for (const auto& [id, c] : w.contracts)
        if (c.teamId == team && c.kind != "practice_squad") hits.push_back(cap_hit(w, c, season));
    const TeamCap& tc = w.teams.at(team).cap;
    Money used = tc.dead_in(season);
    if (auto it = tc.adjustments.find(season); it != tc.adjustments.end()) used += it->second;
    if (auto it = tc.psPaid.find(season); it != tc.psPaid.end()) used += it->second;
    if (top51_now(w) && season == w.year.season) {
        std::sort(hits.rbegin(), hits.rend());
        if (static_cast<int>(hits.size()) > w.rules.leagueAndCap.top51Count) hits.resize(static_cast<std::size_t>(w.rules.leagueAndCap.top51Count));
    }
    for (Money h : hits) used += h;
    return used;
}

Money cap_limit(const World& w, const std::string& team, int season)
{
    const TeamCap& tc = w.teams.at(team).cap;
    auto it = tc.rollover.find(season);
    return league_cap(w, season) + (it == tc.rollover.end() ? 0 : it->second);
}

Money cap_room(const World& w, const std::string& team, int season) { return cap_limit(w, team, season) - team_cap_used(w, team, season); }

std::pair<int, int> cap_floor_block(const World& w, int season)
{
    const auto& l = w.rules.leagueAndCap;
    const auto& b = l.capFloorBlockYears;
    if (b.empty() || season < b.front()) return {season, season};
    for (std::size_t i = 0; i + 1 < b.size(); ++i)
        if (season < b[i + 1]) return {b[i], b[i + 1] - 1};
    const int len = std::max(1, l.capFloorBlockLength);
    const int first = b.back() + (season - b.back()) / len * len;
    return {first, first + len - 1};
}

Money next_cap_budget(const World& w, const std::string& team)
{
    const int s = cap_season(w);
    Money b = league_cap(w, s + 1);
    if (w.rules.leagueAndCap.capRollover && full_model(w)) b += std::max<Money>(0, cap_room(w, team, s));
    return b;
}

double cash_floor_pace(const World& w, const std::string& team)
{
    const int s = cap_season(w);
    const auto [first, last] = cap_floor_block(w, s);
    (void)last;
    const TeamCap& tc = w.teams.at(team).cap;
    Money cash = 0, caps = 0;
    for (int y = std::max(first, w.figures.baseSeason); y < s; ++y) {
        auto it = tc.cash.find(y);
        cash += it == tc.cash.end() ? 0 : it->second;
        caps += league_cap(w, y);
    }
    if (caps <= 0) return 1.0;
    return static_cast<double>(cash) / (static_cast<double>(caps) * w.rules.leagueAndCap.capFloorPercent / 100.0);
}

bool fits_under_cap(const World& w, const std::string& team, const Contract& c)
{
    if (!w.rules.leagueAndCap.capEnabled) return true;
    const int s = cap_season(w);
    Money add = cap_hit(w, c, s);
    if (add == 0) return true;
    if (top51_now(w)) {
        // with the top-51 rule a new contract only counts if it is among the 51 biggest
        std::vector<Money> hits;
        for (const auto& [id, k] : w.contracts)
            if (k.teamId == team && k.kind != "practice_squad" && id != c.playerId) hits.push_back(cap_hit(w, k, s));
        std::sort(hits.rbegin(), hits.rend());
        const std::size_t n = static_cast<std::size_t>(w.rules.leagueAndCap.top51Count);
        if (hits.size() >= n) add = std::max<Money>(0, add - hits[n - 1]);
    }
    Money cur = team_cap_used(w, team, s);
    if (auto it = w.contracts.find(c.playerId); it != w.contracts.end() && it->second.teamId == team) cur -= cap_hit(w, it->second, s);
    return cur + add <= cap_limit(w, team, s);
}

// ------------------------------------------------------------------ building contracts
ContractTerms market_terms(const World& w, const Player& p, Money apy)
{
    const auto& m = w.market;
    ContractTerms t;
    t.apy = apy;
    t.years = 1;
    const auto& table = p.status == Status::FreeAgent && !m.faYearsByAge.empty() ? m.faYearsByAge : m.yearsByAge; // MG24P
    for (const auto& [age, yrs] : table)
        if (p.age <= age) { t.years = yrs; break; }
    const bool star = p.overall >= m.starOverall, starter = p.overall >= m.starterOverall;
    t.bonusShare = star ? m.bonusStar : starter ? m.bonusStarter : m.bonusDepth;
    t.fullGuaranteedYears = star ? m.fullGuarStar : starter ? m.fullGuarStarter : m.fullGuarDepth;
    t.injuryGuaranteedYears = star ? m.injGuarStar : starter ? m.injGuarStarter : m.injGuarDepth;
    t.raisePerYear = m.raisePerYear;
    // #45 A11 (soak: guaranteed share by position value): the market guarantees less at lower-value positions
    if (w.structureData.contains("guaranteeByValue")) {
        const Json& G = w.structureData.at("guaranteeByValue");
        const std::string k = pos_key(p);
        bool premium = false;
        for (const auto& x : G.at("premiumKeys")) premium = premium || x.get<std::string>() == k;
        const double f = k == "QB" ? G.value("QB", 1.0) : premium ? G.value("premium", 0.8) : G.value("other", 0.55);
        t.bonusShare *= f;
        t.fullGuaranteedYears = static_cast<int>(std::lround(t.fullGuaranteedYears * f));
        t.injuryGuaranteedYears = static_cast<int>(std::floor(t.injuryGuaranteedYears * f));
    }
    if (apy <= minimum_salary(w, credited_of(w, p.id), cap_season(w)) * 11 / 10) { // a minimum-type deal
        t.years = std::min(t.years, 2);
        t.bonusShare = 0;
        t.fullGuaranteedYears = t.injuryGuaranteedYears = 0;
        t.raisePerYear = 0;
    }
    return t;
}

Contract build_contract(const World& w, const Player& p, const std::string& team, const std::string& kind, int firstSeason, const ContractTerms& t)
{
    Contract c;
    c.playerId = p.id;
    c.teamId = team;
    c.kind = kind;
    c.signedDay = w.today;
    c.signedSeason = cap_season(w);
    const int years = std::max(1, t.years);
    const int cred = credited_of(w, p.id) + std::max(0, firstSeason - cap_season(w));
    const Money total = t.apy * years;
    const bool full = full_model(w);
    const Money bonus = full ? round_to(static_cast<double>(total) * t.bonusShare, 1000) : 0;
    const Money workout = full ? t.workoutBonus : 0;
    // base salaries rising by raisePerYear, never below the minimum for his service that year
    double wsum = 0;
    for (int i = 0; i < years; ++i) wsum += std::pow(1.0 + t.raisePerYear, i);
    const Money baseTotal = std::max<Money>(0, total - bonus - workout * years - (t.incentive * years));
    for (int i = 0; i < years; ++i) {
        ContractYear y;
        y.season = firstSeason + i;
        const Money minS = minimum_salary(w, cred + i, y.season);
        y.base = std::max(minS, round_to(static_cast<double>(baseTotal) * std::pow(1.0 + t.raisePerYear, i) / wsum, 1000));
        y.workoutBonus = workout;
        if (i < t.fullGuaranteedYears) { y.guaranteed = y.base; y.guarantee = Guarantee::Full; }
        else if (i < t.fullGuaranteedYears + t.injuryGuaranteedYears) {
            y.guaranteed = y.base;
            y.guarantee = Guarantee::Injury;
            y.vestDay = league_year_day(w, y.season) + w.figures.guaranteeVestDays;
        }
        if (t.incentive > 0 && full) {
            // likely to be earned if he reached the playing time last season
            y.incentiveSnapShare = t.incentiveSnapShare;
            bool hit = false;
            if (auto fit = w.files.find(p.id); fit != w.files.end())
                if (const SeasonLine* l = fit->second.line_of(cap_season(w) - 1))
                    hit = l->snaps / std::max(1.0, static_cast<double>(w.rules.leagueAndCap.seasonGames)) >= t.incentiveSnapShare;
            (hit ? y.ltbe : y.nltbe) = t.incentive;
        }
        c.years.push_back(y);
    }
    for (int i = 0; i < (full ? t.voidYears : 0); ++i) {
        ContractYear v;
        v.season = firstSeason + years + i;
        v.isVoid = true;
        c.years.push_back(v);
    }
    if (bonus > 0) {
        const int n = std::min(static_cast<int>(c.years.size()), w.figures.maxProration);
        c.bonuses.push_back({"signing", bonus, firstSeason, n});
        prorate(c, bonus, firstSeason, n);
    }
    // the veteran salary benefit: 4+ credited seasons on a one-year minimum deal
    if (years == 1 && credited_of(w, p.id) >= w.figures.vetBenefitMinCredited && c.years[0].base <= minimum_salary(w, credited_of(w, p.id), firstSeason) &&
        bonus <= w.figures.vetBenefitMaxBonus)
        c.vetBenefit = true;
    return c;
}

Contract rookie_contract(const World& w, const Player& p, const std::string& team, int round, int pick, int season)
{
    const auto [total, bonus0] = rookie_scale(w, rookie_scale_pick(w, pick), season);
    Contract c;
    c.playerId = p.id;
    c.teamId = team;
    c.kind = "rookie";
    c.signedDay = w.today;
    c.signedSeason = season;
    c.draftRound = round;
    c.draftPick = pick;
    const int years = w.figures.rookieYearsDrafted;
    const bool full = full_model(w);
    const Money bonus = full ? bonus0 : 0;
    // base salaries: year-one base x (1, 1.25, 1.5, 1.75) (the 25 % raise cap), never below the minimums
    const Money rest = total - bonus;
    double steps = 0;
    for (int i = 0; i < years; ++i) steps += 1.0 + w.figures.rookieRaiseCap * i;
    const Money b1 = std::max(minimum_salary(w, 0, season), round_to(static_cast<double>(rest) / steps, 1000));
    for (int i = 0; i < years; ++i) {
        ContractYear y;
        y.season = season + i;
        y.base = std::max(minimum_salary(w, i, y.season), round_to(static_cast<double>(b1) * (1.0 + w.figures.rookieRaiseCap * i), 1000));
        y.base = std::min<Money>(y.base, b1 + static_cast<Money>(w.figures.rookieRaiseCap * static_cast<double>(b1) * i));
        y.base = std::max(y.base, minimum_salary(w, i, y.season));
        // first-rounders fully guaranteed; second-rounders the first two years
        if (round == 1 || (round == 2 && i < 2)) { y.guaranteed = y.base; y.guarantee = Guarantee::Full; }
        c.years.push_back(y);
    }
    if (round == 1) {
        ContractYear opt;
        opt.season = season + years;
        opt.option = true;
        c.years.push_back(opt);
        c.fifthYearOption = true;
    }
    if (bonus > 0) {
        c.bonuses.push_back({"signing", bonus, season, std::min(years, w.figures.rookieMaxProration)});
        prorate(c, bonus, season, std::min(years, w.figures.rookieMaxProration));
    }
    return c;
}

Contract udfa_contract(const World& w, const Player& p, const std::string& team, int season, Money bonus)
{
    Contract c = udfa_contract(w, p, team, season);
    if (!full_model(w)) return c;
    c.bonuses.clear();
    for (auto& y : c.years) y.proration = 0;
    if (bonus > 0) {
        const int years = static_cast<int>(c.years.size());
        c.bonuses.push_back({"signing", bonus, season, years});
        prorate(c, bonus, season, years);
    }
    return c;
}

Contract udfa_contract(const World& w, const Player& p, const std::string& team, int season)
{
    Contract c;
    c.playerId = p.id;
    c.teamId = team;
    c.kind = "udfa";
    c.signedDay = w.today;
    c.signedSeason = season;
    const int years = w.figures.rookieYearsUndrafted;
    for (int i = 0; i < years; ++i) {
        ContractYear y;
        y.season = season + i;
        y.base = minimum_salary(w, i, y.season);
        c.years.push_back(y);
    }
    if (full_model(w)) {
        // a small signing bonus, more for the better prospects
        const double q = std::clamp((p.overall - 45) / 20.0, 0.0, 1.0);
        const Money bonus = round_to(static_cast<double>(w.figures.udfaBonusMin) + q * static_cast<double>(w.figures.udfaBonusMax - w.figures.udfaBonusMin), 1000);
        c.bonuses.push_back({"signing", bonus, season, years});
        prorate(c, bonus, season, years);
    }
    return c;
}

Contract minimum_contract(const World& w, const Player& p, const std::string& team, int season, int years, const std::string& kind)
{
    ContractTerms t;
    t.years = years;
    t.apy = minimum_salary(w, credited_of(w, p.id), season);
    Contract c = build_contract(w, p, team, kind, season, t);
    return c;
}

Contract practice_squad_contract(const World& w, const Player& p, const std::string& team, int season)
{
    Contract c;
    c.playerId = p.id;
    c.teamId = team;
    c.kind = "practice_squad";
    c.signedDay = w.today;
    c.signedSeason = season;
    ContractYear y;
    y.season = season;
    c.years.push_back(y); // weekly pay, booked as it is paid
    return c;
}

std::vector<std::string> check_contract_shape(const World& w, const Contract& c)
{
    std::vector<std::string> out;
    const std::string who = "contract of " + c.playerId + " (" + c.teamId + "): ";
    for (std::size_t i = 0; i < c.years.size(); ++i) {
        const auto& y = c.years[i];
        if (i > 0 && y.season != c.years[i - 1].season + 1) out.push_back(who + "years are not consecutive");
        if (y.base < 0 || y.proration < 0 || y.rosterBonus < 0 || y.workoutBonus < 0 || y.guaranteed < 0 || y.ltbe < 0 || y.nltbe < 0) out.push_back(who + "negative money");
        if (y.guaranteed > y.base) out.push_back(who + "guarantee above the base in " + std::to_string(y.season));
        if (y.isVoid && (y.base > 0 || y.rosterBonus > 0)) out.push_back(who + "a void year carries salary");
    }
    Money pro = 0;
    for (const auto& y : c.years) pro += y.proration;
    if (pro + c.accelerated != c.bonus_total()) out.push_back(who + "bonus proration " + std::to_string(pro) + " + accelerated " + std::to_string(c.accelerated) + " != bonuses " + std::to_string(c.bonus_total()));
    for (const auto& b : c.bonuses) {
        const int maxN = c.kind == "rookie" || c.kind == "udfa" ? std::max(w.figures.rookieMaxProration, w.figures.rookieYearsUndrafted) : w.figures.maxProration;
        if (b.years > maxN) out.push_back(who + "bonus prorated over " + std::to_string(b.years) + " years");
    }
    if (c.kind == "rookie" && !c.years.empty()) {
        const Money b1 = c.years[0].base;
        bool allMin = true;
        for (std::size_t i = 0; i < c.years.size(); ++i)
            if (!c.years[i].option && !c.years[i].isVoid && c.years[i].base > minimum_salary(w, static_cast<int>(i), c.years[i].season)) allMin = false;
        for (std::size_t i = 1; i < c.years.size(); ++i) {
            if (c.years[i].option || c.years[i].isVoid || c.years[i].season > c.first_season() + 3) continue;
            if (!allMin && c.ppeLevel == 0 && c.years[i].base - c.years[i - 1].base > static_cast<Money>(w.figures.rookieRaiseCap * static_cast<double>(b1)) + 1000)
                out.push_back(who + "rookie raise above 25 % of year one in " + std::to_string(c.years[i].season));
        }
    }
    if (!full_model(w) && (c.bonus_total() > 0)) out.push_back(who + "bonuses in the simple cap model");
    return out;
}

std::string attach_contract(World& w, Contract c)
{
    const auto bad = check_contract_shape(w, c);
    if (!bad.empty()) return bad.front();
    if (!fits_under_cap(w, c.teamId, c)) return c.teamId + " is over the cap with this contract";
    // #49: the club must also have the cash this league year (the Players area; the owner's comfort line)
    if (const std::string cash = budget_check_contract(w, c); !cash.empty()) return cash;
    c.id = "C" + std::to_string(w.nextContractId++);
    if (c.signedDay == 0) c.signedDay = w.today;
    // #45 A9: signed in season, the first year's base counts (and is paid) only for the weeks left
    if (w.part() == "regular" && !w.year.weekGames.empty() && c.kind != "practice_squad")
        if (ContractYear* y = c.year(cap_season(w)); y && !y->isVoid) {
            int left = 0;
            for (int d : w.year.weekGames) left += d >= w.today;
            y->payShare = static_cast<double>(left) / static_cast<double>(w.year.weekGames.size());
        }
    // signing / restructure bonuses are cash now
    Money cashNow = 0;
    for (const auto& b : c.bonuses) cashNow += b.amount;
    if (cashNow > 0) add_cash(w, c.teamId, cashNow);
    const std::string pid = c.playerId, tid = c.teamId;
    w.contracts[c.playerId] = std::move(c);
    apply_offset(w, pid, tid); // #45 A5
    record_deal(w, tid, pid, ""); // #72: graded at signing
    return "";
}

// ------------------------------------------------------------------ releases, claims, trades
void on_release(World& w, const std::string& team, const std::string& id, bool waived)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end()) return;
    Contract c = it->second;
    w.contracts.erase(it);
    if (c.kind == "practice_squad") return;
    if (c.offsets) w.file(id).offsetTeam = team; // #45 A5: his next team's pay offsets the guarantee
    PlayerFile& f = w.file(id);
    f.lastApy = c.apy();
    const int s = cap_season(w);
    if (full_model(w)) {
        const bool afterJune1 = w.today >= june1_day(s) && w.today < w.year.nextStart;
        const bool designated = f.june1Designated && !afterJune1;
        const bool hurt = w.injured(*w.player(id));
        Money curPro = 0, futPro = 0, curG = 0, futG = 0;
        for (const auto& y : c.years) {
            if (y.season < s) continue;
            const Money g = y.guarantee == Guarantee::Full || (y.guarantee == Guarantee::Injury && hurt) ? y.guaranteed : 0;
            (y.season == s ? curPro : futPro) += y.proration;
            (y.season == s ? curG : futG) += g;
        }
        // guaranteed base of the current year: only the part not yet paid (paid weekly in season)
        if (afterJune1 || designated) {
            book_dead(w, team, s, id, curPro, "proration (release)");
            book_dead(w, team, s, id, curG, "guaranteed salary");
            if (designated) {
                // the future part counts now and moves to next season on June 2
                book_dead(w, team, s, id, futPro + futG, "post-June-1 designation (moves on June 2)");
                w.teams[team].cap.june1Pending.push_back({id, futPro + futG, s});
            } else {
                book_dead(w, team, s + 1, id, futPro, "proration (post-June-1 release)");
                book_dead(w, team, s + 1, id, futG, "guaranteed salary");
            }
        } else {
            book_dead(w, team, s, id, curPro + futPro, "proration (release)");
            book_dead(w, team, s, id, curG + futG, "guaranteed salary");
        }
        add_cash(w, team, curG + futG);
    }
    f.june1Designated = false;
    if (waived) w.waivedContracts[id] = c; // a claiming team takes the base salaries
}

void on_claim(World& w, const std::string& newTeam, const std::string& id)
{
    auto it = w.waivedContracts.find(id);
    const Player* p = w.player(id);
    Contract c;
    if (it != w.waivedContracts.end()) {
        Contract old = it->second;
        w.waivedContracts.erase(it);
        old.role.clear(); // #45 A6: the new team never agreed to his role term
        // the old team no longer owes the guarantees the new team takes on
        auto& dead = w.teams[old.teamId].cap.dead;
        dead.erase(std::remove_if(dead.begin(), dead.end(), [&](const DeadMoney& d) { return d.playerId == id && d.reason == "guaranteed salary" && d.day >= w.file(id).waiverDay; }), dead.end());
        c = old;
        c.teamId = newTeam;
        c.bonuses.clear();
        c.accelerated = 0;
        c.vetBenefit = false;
        std::vector<ContractYear> keep;
        for (auto y : c.years)
            if (y.season >= cap_season(w) && !y.isVoid) { y.proration = 0; keep.push_back(y); }
        c.years = keep;
        c.kind = c.kind == "rookie" ? "rookie" : "claimed";
        c.signedDay = w.today;
    }
    if (c.years.empty() && p) c = minimum_contract(w, *p, newTeam, cap_season(w));
    c.id = "C" + std::to_string(w.nextContractId++);
    w.contracts[id] = c;
}

std::string designate_post_june1(World& w, const std::string& team, const std::string& id)
{
    const int s = cap_season(w);
    if (!full_model(w)) return "the simple cap model has no June 1 rules";
    if (w.today >= june1_day(s)) return "after June 1 every release already splits";
    TeamCap& tc = w.teams[team].cap;
    if (tc.june1Used[s] + 1 > w.figures.postJune1Designations) return team + " has used its post-June-1 designations";
    const Player* p = w.player(id);
    if (!p || p->teamId != team) return id + " is not on " + team;
    tc.june1Used[s]++;
    w.file(id).june1Designated = true;
    return "";
}

std::string restructure(World& w, const std::string& team, const std::string& id, Money amount, int voidYears)
{
    if (!full_model(w)) return "restructures need the full cap model";
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.teamId != team) return id + " has no contract with " + team;
    Contract& c = it->second;
    // a tag is a one-year tender: no bonus, no void years (extend him instead). Without this a tagged star's money
    // could be pushed into later years and land as dead money if he retired (the 2045 CLE soak case).
    if (c.kind == "franchise" || c.kind == "transition") return "a tag is a one-year tender: it can't be restructured";
    const int s = cap_season(w);
    ContractYear* y = c.year(s);
    if (!y || y->isVoid) return "no salary this season";
    if (w.part() == "regular" && w.current_week() > w.figures.inSeasonChangeDeadlineWeek) return "too late in the season to restructure";
    const Money minS = minimum_salary(w, credited_of(w, id), s);
    if (amount <= 0 || y->base - amount < minS) return "can only convert base salary above the minimum";
    y->base -= amount;
    y->guaranteed = std::min(y->guaranteed, y->base);
    for (int i = 0; i < voidYears; ++i) {
        ContractYear v;
        v.season = c.years.back().season + 1;
        v.isVoid = true;
        c.years.push_back(v);
    }
    int n = 0;
    for (const auto& yy : c.years) n += yy.season >= s;
    n = std::min(n, w.figures.maxProration);
    c.bonuses.push_back({"restructure", amount, s, n});
    prorate(c, amount, s, n);
    w.log_tx(team, "restructure", id, "converted $" + std::to_string(amount / 1000) + "K into a bonus over " + std::to_string(n) + " years");
    record_deal(w, team, id, "restructure"); // #72
    return "";
}

namespace {
// The first season an Extension's new money covers: always next season (this season's pay stands; a Rework changes it).
int new_money_start(const World& w) { return cap_season(w) + 1; }
std::string money_m(Money m)
{
    char b[32];
    std::snprintf(b, sizeof b, "$%.1fM", static_cast<double>(m) / 1e6);
    return b;
}
} // namespace

std::string rookie_deal_lock(const World& w, const Contract& c)
{
    if (c.kind != "rookie") return "";
    const int n = w.rules.leagueAndCap.rookieExtensionAfterYears;
    const int s = cap_season(w);
    const int played = s - c.signedSeason + 1; // his seasons on the deal including this one
    if (played > n) return "";
    if (played == n && w.year.season == s && !w.year.weekGames.empty() && w.today > w.year.weekGames.back()) return "";
    return "rookie deals can't change until after his " + std::to_string(n) + (n == 3 ? "rd" : "th") + " season's last regular-season game";
}

std::string raise_lock(const World& w, const Contract& c)
{
    if (c.renegotiations == 0 || c.lastRaiseDay < 0) return "";
    if (w.today - c.lastRaiseDay >= 365) return "";
    return "a raise only 12 months after the last one (" + date_label(c.lastRaiseDay + 365) + ")";
}

std::string extension_line(const World& w, const std::string& id, int years, Money newApy, Money bonus)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end()) return "";
    const int start = new_money_start(w);
    int replaced = 0;
    Money old = 0;
    for (const auto& y : it->second.years)
        if (y.season >= start && !y.isVoid && !y.option) {
            ++replaced;
            old += y.base + y.rosterBonus + y.workoutBonus;
        }
    years = std::max(years, replaced + 1);
    const Money newMoney = newApy * years - old;
    std::string line = replaced > 0 ? "replaces his last " + std::to_string(replaced) + (replaced == 1 ? " year" : " years") + ", adds " + std::to_string(years - replaced)
                                    : "adds " + std::to_string(years) + (years == 1 ? " year" : " years");
    line += "; new money " + money_m(newMoney);
    if (bonus > 0) line += " (" + money_m(bonus) + " signing bonus)";
    return line;
}

std::string extend_contract(World& w, const std::string& team, const std::string& id, int years, Money newApy, Money bonus)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.teamId != team) return id + " has no contract with " + team;
    Contract& c = it->second;
    const int s = cap_season(w);
    if (const std::string lock = rookie_deal_lock(w, c); !lock.empty()) return lock;
    if (!full_model(w)) bonus = 0;
    const Player* p = w.player(id);
    const Contract before = c;
    const std::string line = extension_line(w, id, years, newApy, bonus);
    // a deal done after the season ends (negotiating window) starts its bonus in the next league year
    const int bonusFrom = w.today >= w.year.day_of("season_end") ? s + 1 : s;
    const int start = new_money_start(w);
    // tear up: void years, an undecided option and every real year from next season go; the new deal replaces them
    int replaced = 0;
    for (const auto& y : c.years) replaced += y.season >= start && !y.isVoid && !y.option;
    years = std::max(years, replaced + 1);
    c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.isVoid || y.option || y.season >= start; }), c.years.end());
    const int cred = credited_of(w, id);
    const Money baseEach = std::max<Money>(0, (newApy * years - bonus) / std::max(1, years));
    for (int i = 0; i < years; ++i) {
        ContractYear y;
        y.season = start + i;
        y.base = std::max(minimum_salary(w, cred + (y.season - s), y.season), round_to(static_cast<double>(baseEach), 1000));
        if (i == 0 && p && p->overall >= w.market.starterOverall) { y.guaranteed = y.base; y.guarantee = Guarantee::Full; }
        c.years.push_back(y);
    }
    // the old bonus still to be charged moves onto the years that remain (part of it sat on the torn-up years)
    {
        Money pro = 0;
        for (const auto& y : c.years) pro += y.proration;
        const Money missing = c.bonus_total() - c.accelerated - pro;
        if (missing > 0) prorate(c, missing, s, std::min(static_cast<int>(c.years.size()), w.figures.maxProration));
    }
    if (bonus > 0) {
        int n = 0;
        for (const auto& y : c.years) n += y.season >= bonusFrom;
        n = std::min(n, w.figures.maxProration);
        c.bonuses.push_back({"extension", bonus, bonusFrom, n});
        prorate(c, bonus, bonusFrom, n);
    }
    if (team_cap_used(w, team, s) > cap_limit(w, team, s)) {
        c = before;
        return team + " has no cap room for that extension this season";
    }
    // #49: the extension's bonus is cash now (the Players area)
    if (bonus > 0)
        if (const std::string cash = budget_check_cash(w, team, static_cast<double>(bonus) / 1e6, c.playerId); !cash.empty()) {
            c = before;
            return cash;
        }
    if (bonus > 0) add_cash(w, team, bonus);
    ++c.renegotiations;
    c.lastRaiseDay = w.today;
    c.kind = "extension";
    c.vetBenefit = false; // AV5 fix: an extended deal is no longer a minimum-salary benefit deal (its full base counts)
    c.signedDay = w.today;
    c.signedSeason = s;
    w.log_tx(team, "extension", id, "Extension: " + line + " (" + money_m(newApy) + " a year)");
    record_deal(w, team, id, "extension"); // #72
    return "";
}

std::string rework_contract(World& w, const std::string& team, const std::string& id, const Rework& r)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.teamId != team) return id + " has no contract with " + team;
    Contract& c = it->second;
    const int s = cap_season(w);
    if (const std::string lock = rookie_deal_lock(w, c); !lock.empty()) return lock;
    if (r.raise > 0)
        if (const std::string lock = raise_lock(w, c); !lock.empty()) return lock;
    if (w.part() == "regular" && w.current_week() > w.figures.inSeasonChangeDeadlineWeek) return "too late in the season to change a deal";
    const Contract before = c;
    const int cred = credited_of(w, id);
    Money guarLeft = r.addGuarantee;
    std::vector<std::string> parts;
    for (auto& y : c.years) {
        if (y.season < s || y.isVoid || y.option) continue;
        y.base += r.raise;
        if (r.payCut > 0) y.base = std::max({y.base - r.payCut, minimum_salary(w, cred + (y.season - s), y.season), y.guaranteed});
        if (guarLeft > 0) {
            const Money add = std::min(guarLeft, y.base - y.guaranteed);
            if (add > 0) {
                y.guaranteed += add;
                y.guarantee = Guarantee::Full;
                guarLeft -= add;
            }
        }
    }
    if (team_cap_used(w, team, s) > cap_limit(w, team, s)) {
        c = before;
        return team + " has no cap room for that this season";
    }
    if (r.raise > 0) parts.push_back("a raise of " + money_m(r.raise) + " a year");
    if (r.addGuarantee > 0) parts.push_back(money_m(r.addGuarantee - guarLeft) + " more guaranteed");
    if (r.payCut > 0) parts.push_back("a pay cut of up to " + money_m(r.payCut) + " a year");
    if (parts.empty()) return "nothing to change";
    if (r.raise > 0) c.lastRaiseDay = w.today;
    ++c.renegotiations;
    std::string line;
    for (const auto& x : parts) line += (line.empty() ? "" : ", ") + x;
    w.log_tx(team, "rework", id, "Rework (no new years): " + line);
    record_deal(w, team, id, "rework"); // #72
    return "";
}

std::vector<DealKind> deal_kinds(const World& w, const std::string& team, const std::string& id)
{
    std::vector<DealKind> out;
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.teamId != team) {
        for (const char* k : {"extension", "rework", "restructure"}) out.push_back({k, false, "not under contract with this team"});
        return out;
    }
    const Contract& c = it->second;
    const std::string rookie = rookie_deal_lock(w, c), raise = raise_lock(w, c);
    const bool tagged = c.kind == "franchise" || c.kind == "transition";
    const bool late = w.part() == "regular" && w.current_week() > w.figures.inSeasonChangeDeadlineWeek;
    DealKind e{"extension", true, "new money from next season: tears up and replaces the years he has left"};
    if (!rookie.empty()) e = {"extension", false, rookie};
    else if (!raise.empty()) e = {"extension", false, raise};
    else if (tagged && w.today > w.year.day_of("tag_deadline") && w.today < w.year.day_of("season_end")) e = {"extension", false, "tagged players can't sign long-term after the July deadline until the season ends"};
    out.push_back(e);
    DealKind rw{"rework", true, "no new years: a raise, more guarantees or a pay cut"};
    if (!rookie.empty()) rw = {"rework", false, rookie};
    else if (late) rw = {"rework", false, "too late in the season to change a deal"};
    out.push_back(rw);
    DealKind rs{"restructure", true, "base salary into a signing bonus for cap room now (spread over the years left, up to 5)"};
    const ContractYear* y = c.year(cap_season(w));
    if (!full_model(w)) rs = {"restructure", false, "restructures need the full cap model"};
    else if (tagged) rs = {"restructure", false, "a tag is a one-year tender: it can't be restructured"};
    else if (!y || y->isVoid) rs = {"restructure", false, "no salary this season"};
    else if (late) rs = {"restructure", false, "too late in the season to restructure"};
    else if (y->base <= minimum_salary(w, credited_of(w, id), cap_season(w))) rs = {"restructure", false, "his base is already the minimum"};
    out.push_back(rs);
    return out;
}

std::string move_contract_in_trade(World& w, const std::string& from, const std::string& to, const std::string& id)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.teamId != from) return id + " has no contract with " + from;
    Contract& c = it->second;
    const int s = cap_season(w);
    if (!c.role.empty()) { // #45 A6: a role term voids on a trade (the new team never agreed to it)
        c.role.clear();
        w.log_tx(to, "role_voided", id, "his role term voided by the trade");
    }
    if (full_model(w)) {
        const bool afterJune1 = w.today >= june1_day(s) && w.today < w.year.nextStart;
        Money cur = 0, fut = 0;
        for (auto& y : c.years) {
            if (y.season < s) continue;
            (y.season == s ? cur : fut) += y.proration;
            y.proration = 0;
        }
        if (afterJune1) {
            book_dead(w, from, s, id, cur, "proration (traded)");
            book_dead(w, from, s + 1, id, fut, "proration (traded, after June 1)");
        } else {
            book_dead(w, from, s, id, cur + fut, "proration (traded)");
        }
        c.accelerated += cur + fut;
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [](const ContractYear& y) { return y.isVoid; }), c.years.end());
    }
    c.teamId = to;
    return "";
}

// ------------------------------------------------------------------ options, escalators, tags, tenders
namespace {

// Season snap share (0-1) of a player.
double snap_share(const World& w, const std::string& id, int season)
{
    auto it = w.files.find(id);
    if (it == w.files.end()) return 0;
    const SeasonLine* l = it->second.line_of(season);
    return l ? std::min(1.0, l->snaps / std::max(1.0, static_cast<double>(w.rules.leagueAndCap.seasonGames))) : 0.0;
}

// Cap hits at a position this season, biggest first.
std::vector<Money> position_hits(const World& w, const std::string& posKey, int season)
{
    std::vector<Money> v;
    for (const auto& [id, c] : w.contracts) {
        const Player* p = w.player(id);
        if (p && pos_key(*p) == posKey) v.push_back(cap_hit(w, c, season));
    }
    std::sort(v.rbegin(), v.rend());
    return v;
}

Money avg_ranks(const std::vector<Money>& v, int from, int to)
{
    Money s = 0;
    int n = 0;
    for (int r = from; r <= to && r <= static_cast<int>(v.size()); ++r) { s += v[static_cast<std::size_t>(r - 1)]; ++n; }
    return n ? s / n : 0;
}

} // namespace

Money franchise_tag_amount(const World& w, const std::string& posKey, int season, bool exclusive, bool transition)
{
    // 5-year average of the top-5 (top-10) cap-hit share at the position, seeded until the league has history
    double sum = 0;
    for (int k = 1; k <= 5; ++k) {
        const int s = season - k;
        auto it = w.topCapShare.find(s);
        double share = 0;
        if (it != w.topCapShare.end() && it->second.count(posKey)) share = transition ? it->second.at(posKey).second : it->second.at(posKey).first;
        else {
            auto sd = w.figures.tagSeedShare.find(posKey);
            share = (sd == w.figures.tagSeedShare.end() ? 0.05 : sd->second) * (transition ? w.figures.transitionToFranchise : 1.0);
        }
        sum += share;
    }
    Money amt = round_to(sum / 5.0 * static_cast<double>(league_cap(w, season)), 1000);
    if (exclusive) {
        const auto hits = position_hits(w, posKey, season);
        amt = std::max(amt, avg_ranks(hits, 1, 5));
    }
    return amt;
}

Money tag_amount_for(const World& w, const std::string& id, const std::string& tagKind)
{
    const Player* p = w.player(id);
    if (!p) return 0;
    const int next = cap_season(w) + 1;
    Money amt = franchise_tag_amount(w, pos_key(*p), next, tagKind == "exclusive", tagKind == "transition");
    auto it = w.contracts.find(id);
    const Money last = it == w.contracts.end() ? 0 : cap_hit(w, it->second, cap_season(w));
    const int times = it == w.contracts.end() ? 0 : it->second.tagCount;
    if (times == 1) amt = std::max(amt, round_to(static_cast<double>(last) * w.figures.tagSecond, 1000));
    else if (times >= 2) amt = std::max(round_to(static_cast<double>(last) * w.figures.tagThird, 1000), franchise_tag_amount(w, "QB", next, false, false));
    else amt = std::max(amt, round_to(static_cast<double>(last) * w.figures.tagLastSalaryFactor, 1000));
    return amt;
}

std::string apply_tag(World& w, const std::string& team, const std::string& id, const std::string& tagKind)
{
    if (tagKind != "franchise" && tagKind != "exclusive" && tagKind != "transition") return "unknown tag " + tagKind;
    if ((tagKind == "transition" && !w.rules.leagueAndCap.transitionTag) || (tagKind != "transition" && !w.rules.leagueAndCap.franchiseTag)) return "tags are off in these rules";
    const int open = w.year.day_of("tag_window"), close = w.year.day_of("tag_window_close");
    if (w.today < open || w.today > close) return "the tag window is closed";
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.teamId != team) return id + " has no contract with " + team;
    Contract& c = it->second;
    const int s = cap_season(w);
    if (c.last_real_season() != s) return "only a player whose contract ends this season can be tagged";
    TeamCap& tc = w.teams[team].cap;
    if (tc.tagsUsed[s + 1] >= 1) return team + " has already used its tag";
    const Money amt = tag_amount_for(w, id, tagKind);
    c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season > s; }), c.years.end());
    Money pro = 0;
    for (const auto& y : c.years) pro += y.proration;
    if (pro + c.accelerated < c.bonus_total()) c.accelerated += c.bonus_total() - pro - c.accelerated; // void-year proration already gone
    ContractYear y;
    y.season = s + 1;
    y.base = amt;
    y.guaranteed = amt;
    y.guarantee = Guarantee::Full;
    c.years.push_back(y);
    c.kind = tagKind == "transition" ? "transition" : "franchise";
    c.vetBenefit = false; // AV5 fix: a tagged year counts in full (a minimum-benefit deal kept counting the minimum)
    c.tagCount++;
    if (c.tagCount >= 2) rep_event(w, team, "repeat_tags");
    tc.tagsUsed[s + 1]++;
    PlayerFile& f = w.file(id);
    f.franchiseTag = tagKind;
    f.franchiseTagSeason = s + 1;
    w.log_tx(team, "tag_" + tagKind, id, "$" + std::to_string(amt / 100000 / 10.0).substr(0, 4) + "M for " + std::to_string(s + 1));
    record_deal(w, team, id, "tag_" + tagKind); // #72
    return "";
}

Money tender_amount(const World& w, const std::string& id, const std::string& kind)
{
    const int next = cap_season(w) + 1;
    auto it = w.contracts.find(id);
    const Money last = it == w.contracts.end() ? 0 : (it->second.year(cap_season(w)) ? it->second.year(cap_season(w))->base : 0);
    if (kind == "erfa") return minimum_salary(w, credited_of(w, id) + 1, next);
    auto t = w.figures.rfaTenders.find(kind);
    if (t == w.figures.rfaTenders.end()) return 0;
    const Money amt = round_to(t->second * static_cast<double>(league_cap(w, next)), 1000);
    if (kind == "right_of_first_refusal") return amt;
    return std::max(amt, round_to(static_cast<double>(last) * w.figures.rfaLastSalaryFactor, 1000));
}

std::string free_agent_class(const World& w, const std::string& id)
{
    auto it = w.files.find(id);
    const int acc = it == w.files.end() ? 0 : it->second.accrued;
    return acc >= 4 ? "ufa" : acc == 3 ? "rfa" : "erfa";
}

Money fifth_year_option_amount(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    auto it = w.contracts.find(id);
    if (!p || it == w.contracts.end()) return 0;
    const Contract& c = it->second;
    const int s = cap_season(w), first = c.first_season();
    const auto hits = position_hits(w, pos_key(*p), s);
    const auto& f = w.figures;
    const int pb = w.files.at(id).proBowls;
    if (pb >= 2) return franchise_tag_amount(w, pos_key(*p), s + 1, false, false);
    if (pb == 1) return franchise_tag_amount(w, pos_key(*p), s + 1, false, true);
    double sh[3] = {snap_share(w, id, first), snap_share(w, id, first + 1), snap_share(w, id, first + 2)};
    const int over75 = (sh[0] >= f.optionPtTwoOfThree) + (sh[1] >= f.optionPtTwoOfThree) + (sh[2] >= f.optionPtTwoOfThree);
    const bool playingTime = over75 >= 2 || (sh[0] + sh[1] + sh[2]) / 3 >= f.optionPtAverage ||
                             (sh[0] >= f.optionPtEachYear && sh[1] >= f.optionPtEachYear && sh[2] >= f.optionPtEachYear);
    return playingTime ? avg_ranks(hits, f.optionPtRankFrom, f.optionPtRankTo) : avg_ranks(hits, f.optionBaseRankFrom, f.optionBaseRankTo);
}

std::string exercise_fifth_year_option(World& w, const std::string& team, const std::string& id, bool exercise)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.teamId != team) return id + " has no contract with " + team;
    Contract& c = it->second;
    if (!c.fifthYearOption || c.optionDecided) return "no option to decide";
    ContractYear* opt = nullptr;
    for (auto& y : c.years)
        if (y.option) opt = &y;
    if (!opt) return "no option year";
    if (exercise) {
        const Money amt = fifth_year_option_amount(w, id);
        // exercising guarantees the option year and any unguaranteed 4th-year salary
        ContractYear* y4 = c.year(opt->season - 1);
        if (y4) { y4->guaranteed = y4->base; y4->guarantee = Guarantee::Full; }
        opt->option = false;
        opt->base = amt;
        opt->guaranteed = amt;
        opt->guarantee = Guarantee::Full;
        w.log_tx(team, "fifth_year_option", id, "exercised: $" + std::to_string(amt / 100000 / 10.0).substr(0, 4) + "M");
    } else {
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [](const ContractYear& y) { return y.option; }), c.years.end());
        w.log_tx(team, "fifth_year_option", id, "declined");
    }
    c.optionDecided = true;
    return "";
}

int ppe_level(const World& w, const std::string& id)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end() || it->second.kind != "rookie" || it->second.draftRound < 2) return 0;
    const Contract& c = it->second;
    const int first = c.first_season();
    const auto& f = w.figures;
    if (w.files.at(id).proBowls >= 1) return 3;
    double sh[3] = {snap_share(w, id, first), snap_share(w, id, first + 1), snap_share(w, id, first + 2)};
    const double avg = (sh[0] + sh[1] + sh[2]) / 3;
    const int over60 = (sh[0] >= f.ppeL2TwoOfThree) + (sh[1] >= f.ppeL2TwoOfThree) + (sh[2] >= f.ppeL2TwoOfThree);
    if (avg >= f.ppeL2Cumulative || over60 >= 2) return 2;
    const double need = c.draftRound == 2 ? f.ppeL1Round2 : f.ppeL1Later;
    const int over = (sh[0] >= need) + (sh[1] >= need) + (sh[2] >= need);
    return over >= 2 || avg >= need ? 1 : 0;
}

// ------------------------------------------------------------------ yearly and daily processing
static Money practice_squad_veteran_pay(const World& w, const std::string& id);

Money practice_squad_week_cost(const World& w, const std::string& team)
{
    const int weeks = std::max<int>(1, static_cast<int>(w.year.weekGames.size()));
    const int s = cap_season(w);
    Money total = 0;
    std::vector<Money> callUp; // what an elevation adds over his squad pay
    for (const auto& [id, c] : w.contracts) {
        if (c.teamId != team || c.kind != "practice_squad") continue;
        const Player* p = w.player(id);
        if (!p || p->teamId != team) continue;
        const Money pay = practice_squad_veteran_pay(w, id);
        total += pay;
        const auto f = w.files.find(id);
        callUp.push_back(std::max<Money>(0, minimum_salary(w, f != w.files.end() ? f->second.credited : 0, s) / weeks - pay));
    }
    std::sort(callUp.rbegin(), callUp.rend());
    for (std::size_t i = 0; i < callUp.size() && static_cast<int>(i) < w.rules.roster.elevationsPerGame; ++i) total += callUp[i];
    return total;
}

void pay_game_week(World& w)
{
    const int weeks = std::max<int>(1, static_cast<int>(w.year.weekGames.size()));
    const int s = cap_season(w);
    for (const auto& [id, c] : w.contracts) {
        const Player* p = w.player(id);
        if (!p || p->teamId != c.teamId) continue;
        if (c.kind == "practice_squad") {
            Money pay = practice_squad_veteran_pay(w, id);
            // #45 A9: a call-up (elevated for the game) earns the 53-man weekly rate that week
            if (auto f = w.files.find(id); f != w.files.end() && f->second.elevated)
                pay = std::max(pay, minimum_salary(w, f->second.credited, s) / weeks);
            w.teams[c.teamId].cap.psPaid[s] += pay;
            add_cash(w, c.teamId, pay);
            continue;
        }
        if (const ContractYear* y = c.year(s); y && !y->isVoid && !y->option) add_cash(w, c.teamId, y->base / weeks); // per game: a mid-season signing is paid for the weeks he's there
    }
}

static Money practice_squad_veteran_pay(const World& w, const std::string& id)
{
    // #45 A9: the weekly minimum by tier grows with the cap (the figures are base-season dollars), plus any raise his team
    // gave him to keep him
    auto it = w.files.find(id);
    const bool vet = it != w.files.end() && it->second.accrued > w.rules.roster.practiceSquadMaxAccruedSeasons;
    const int s = cap_season(w);
    const double grow = static_cast<double>(league_cap(w, s)) / static_cast<double>(std::max<Money>(1, league_cap(w, w.figures.baseSeason)));
    const Money base = static_cast<Money>(static_cast<double>(vet ? w.figures.psWeeklyVeteran : w.figures.psWeeklyRestricted) * grow) / 100 * 100;
    return base + (it != w.files.end() ? it->second.psRaise : 0);
}

void contracts_daily(World& w)
{
    const int s = cap_season(w);
    for (auto& [id, c] : w.contracts)
        if (ContractYear* y = c.year(s); y && y->guarantee == Guarantee::Injury && y->vestDay == w.today) y->guarantee = Guarantee::Full;
    if (w.today == w.year.day_of("june1_relief"))
        for (auto& [team, t] : w.teams) {
            auto& tc = t.cap;
            for (const auto& pnd : tc.june1Pending) {
                for (auto& d : tc.dead)
                    if (d.playerId == pnd.playerId && d.season == pnd.season && d.reason == "post-June-1 designation (moves on June 2)") {
                        d.season = pnd.season + 1;
                        d.reason = "post-June-1 designation";
                    }
            }
            tc.june1Pending.clear();
        }
}

void contracts_new_league_year(World& w)
{
    // runs at the start of league year `w.year.season` (dates already resolved); `prev` = the season just ended
    const int s = cap_season(w), prev = s - 1;
    for (auto& [team, t] : w.teams) {
        TeamCap& tc = t.cap;
        // rollover of last season's unused room
        if (w.rules.leagueAndCap.capRollover && full_model(w)) {
            Money used = tc.dead_in(prev);
            if (auto it = tc.adjustments.find(prev); it != tc.adjustments.end()) used += it->second;
            if (auto it = tc.psPaid.find(prev); it != tc.psPaid.end()) used += it->second;
            for (const auto& [id, c] : w.contracts)
                if (c.teamId == team && c.kind != "practice_squad") used += cap_hit(w, c, prev);
            const Money lim = league_cap(w, prev) + (tc.rollover.count(prev) ? tc.rollover.at(prev) : 0);
            tc.rollover[s] = std::max<Money>(0, lim - used);
        }
    }
    settle_incentives(w, prev); // #45 A4: incentives and escalators in Contract::incentives
    // incentive settlement: unearned likely incentives are credited, earned unlikely ones charged
    for (const auto& [id, c] : w.contracts) {
        const ContractYear* y = c.year(prev);
        if (!y || (y->ltbe == 0 && y->nltbe == 0)) continue;
        const bool earned = snap_share(w, id, prev) >= y->incentiveSnapShare;
        Money adj = 0;
        if (y->ltbe > 0 && !earned) adj -= y->ltbe;
        if (y->nltbe > 0 && earned) adj += y->nltbe;
        if (adj != 0) w.teams[c.teamId].cap.adjustments[s] += adj;
    }
    // top cap-hit shares at each position for the tag formula
    {
        std::map<std::string, std::vector<Money>> by;
        for (const auto& [id, c] : w.contracts)
            if (const Player* p = w.player(id)) by[pos_key(*p)].push_back(cap_hit(w, c, prev));
        const double cap = static_cast<double>(league_cap(w, prev));
        for (auto& [k, v] : by) {
            std::sort(v.rbegin(), v.rend());
            w.topCapShare[prev][k] = {avg_ranks(v, 1, 5) / cap, avg_ranks(v, 1, 10) / cap};
        }
    }
    // roll contracts: drop past years; void years accelerate; undecided options lapse; expiries
    std::vector<std::string> expired;
    for (auto& [id, c] : w.contracts) {
        Money pastPro = 0;
        for (const auto& y : c.years)
            if (y.season < s) pastPro += y.proration;
        c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season < s; }), c.years.end());
        c.accelerated += pastPro; // charged in past seasons
        if (c.fifthYearOption && !c.optionDecided) c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [](const ContractYear& y) { return y.option; }), c.years.end());
        bool anyReal = false;
        for (const auto& y : c.years) anyReal = anyReal || (!y.isVoid && !y.option);
        if (!anyReal) {
            Money voidPro = 0;
            for (const auto& y : c.years) voidPro += y.proration;
            if (voidPro > 0) book_dead(w, c.teamId, s, id, voidPro, "void years");
            expired.push_back(id);
        }
    }
    for (const auto& id : expired) {
        const Contract c = w.contracts.at(id);
        w.contracts.erase(id);
        Player* p = w.player(id);
        if (!p || c.kind == "practice_squad") continue;
        if (p->teamId == c.teamId && (p->status == Status::Roster || p->status == Status::Reserve)) {
            p->status = Status::FreeAgent;
            p->teamId.clear();
            PlayerFile& f = w.file(id);
            f.reserve = Reserve::None;
            f.lastTeam = c.teamId;
            f.lastApy = c.apy();
            if (free_agent_class(w, id) == "ufa") { f.expiredFrom = c.teamId; f.expiredSeason = s; }
            w.log_tx(c.teamId, "contract_expired", id, free_agent_class(w, id));
        }
    }
    // proven performance escalator: rounds 2-7 entering their 4th season
    for (auto& [id, c] : w.contracts) {
        if (c.kind != "rookie" || c.draftRound < 2 || c.ppeLevel > 0 || s - c.signedSeason != 3) continue; // MG24M: signed season (past years roll off)
        const int lvl = ppe_level(w, id);
        if (lvl == 0) continue;
        ContractYear* y = c.year(s);
        if (!y) continue;
        Money amt = lvl == 3 ? round_to(w.figures.rfaTenders.at("second_round") * static_cast<double>(league_cap(w, s)), 1000)
                             : round_to(w.figures.rfaTenders.at("original_round") * static_cast<double>(league_cap(w, s)), 1000) + (lvl == 2 ? w.figures.ppeL2Extra : 0);
        if (amt > y->base) {
            y->base = amt;
            c.ppeLevel = lvl;
            w.log_tx(c.teamId, "escalator", id, "proven performance escalator level " + std::to_string(lvl) + ": $" + std::to_string(amt / 1000) + "K");
        }
    }
    // cash floor: settled at the start of a new block for the block that just ended (per team 90 %, then the
    // league as a whole 95 %; blocks repeat every capFloorBlockLength years after the last listed start)
    const auto& lc = w.rules.leagueAndCap;
    if (!lc.capFloorBlockYears.empty() && s > lc.capFloorBlockYears.front() && cap_floor_block(w, s).first == s) {
        const int from = cap_floor_block(w, s - 1).first;
        Money leagueCash = 0, leagueCaps = 0;
        std::map<std::string, Money> teamCash, teamCaps;
        for (auto& [team, t] : w.teams) {
            Money cash = 0, caps = 0;
            for (int y = std::max(from, w.figures.baseSeason); y < s; ++y) {
                cash += t.cap.cash[y];
                caps += league_cap(w, y);
            }
            const Money floor = static_cast<Money>(static_cast<double>(caps) * lc.capFloorPercent / 100.0);
            if (cash < floor && caps > 0) {
                t.cap.cash[s] += floor - cash;
                w.log_tx(team, "cash_floor", "", "paid its players the $" + std::to_string((floor - cash) / 1000) + "K shortfall under the cash floor");
                cash = floor; // the shortfall payment counts toward the league's total
            }
            teamCash[team] = cash;
            teamCaps[team] = caps;
            leagueCash += cash;
            leagueCaps += caps;
        }
        // the league floor: a league-wide shortfall is paid to the players, split among the teams in proportion to
        // how far each sat below the league line (inference F69: the CBA leaves the split to the league and the union)
        const Money leagueFloor = static_cast<Money>(static_cast<double>(leagueCaps) * lc.leagueCashFloorPercent / 100.0);
        if (leagueCash < leagueFloor && leagueCaps > 0) {
            const Money short_ = leagueFloor - leagueCash;
            std::map<std::string, Money> under;
            Money underSum = 0;
            for (const auto& [team, caps] : teamCaps) {
                const Money line = static_cast<Money>(static_cast<double>(caps) * lc.leagueCashFloorPercent / 100.0);
                under[team] = std::max<Money>(0, line - teamCash[team]);
                underSum += under[team];
            }
            for (auto& [team, t] : w.teams) {
                const Money pay = underSum > 0 ? static_cast<Money>(static_cast<double>(short_) * static_cast<double>(under[team]) / static_cast<double>(underSum))
                                               : short_ / static_cast<Money>(w.teams.size());
                if (pay <= 0) continue;
                t.cap.cash[s] += pay;
                w.log_tx(team, "league_cash_floor", "", "paid its share ($" + std::to_string(pay / 1000) + "K) of the league's shortfall under the league cash floor");
            }
        }
    }
}

// ------------------------------------------------------------------ legality
std::vector<std::string> check_contracts(const World& w)
{
    std::vector<std::string> out;
    const std::string when = date_label(w.today) + ": ";
    const int s = cap_season(w);
    for (const auto& p : w.st.players) {
        const bool onTeam = p.status == Status::Roster || p.status == Status::Reserve || p.status == Status::PracticeSquad;
        auto it = w.contracts.find(p.id);
        if (onTeam && it == w.contracts.end()) { out.push_back(when + p.id + " is on " + p.teamId + " without a contract"); continue; }
        if (!onTeam && it != w.contracts.end()) out.push_back(when + p.id + " (" + to_string(p.status) + ") still holds a contract with " + it->second.teamId);
        if (onTeam && it->second.teamId != p.teamId) out.push_back(when + p.id + " plays for " + p.teamId + " under a contract with " + it->second.teamId);
        if (onTeam && (p.status == Status::PracticeSquad) != (it->second.kind == "practice_squad")) out.push_back(when + p.id + " has the wrong kind of contract for his list");
    }
    for (const auto& [id, c] : w.contracts) {
        if (!w.player(id)) out.push_back(when + "contract " + c.id + " for a player who no longer exists");
        for (const auto& m : check_contract_shape(w, c)) out.push_back(when + m);
        if (c.kind != "practice_squad" && c.last_real_season() < s && c.first_season() <= s) out.push_back(when + "contract of " + id + " has run out but is still active");
    }
    if (w.rules.leagueAndCap.capEnabled)
        for (const auto& [team, t] : w.teams) {
            const Money used = team_cap_used(w, team, s), lim = cap_limit(w, team, s);
            if (used > lim) out.push_back(when + team + " is over the cap: $" + std::to_string(used / 1000) + "K of $" + std::to_string(lim / 1000) + "K");
        }
    return out;
}

// ------------------------------------------------------------------ the starting league
void generate_initial_contracts(World& w)
{
    const int s = cap_season(w);
    Rng r = w.rng("initial-contracts");
    // rookies: estimate each young player's draft slot from his overall within his class
    std::map<int, std::vector<Player*>> byClass;
    for (auto& p : w.st.players)
        if ((p.status == Status::Roster || p.status == Status::PracticeSquad) && p.yearsPro <= 3) byClass[p.yearsPro].push_back(&p);
    std::map<std::string, std::pair<int, int>> slot; // id -> round, pick
    for (auto& [yp, list] : byClass) {
        std::stable_sort(list.begin(), list.end(), [&](const Player* a, const Player* b) { return a->overall > b->overall; });
        for (std::size_t i = 0; i < list.size(); ++i) {
            const int pick = static_cast<int>(i) + 1;
            const int teams = w.L.team_count();
            if (pick <= 7 * teams) slot[list[i]->id] = {(pick - 1) / teams + 1, pick};
        }
    }
    struct Pending { Player* p; Money apy; int remaining, length; };
    std::map<std::string, std::vector<Pending>> vets;
    for (auto& p : w.st.players) {
        if (p.status != Status::Roster && p.status != Status::PracticeSquad) continue;
        const std::string team = p.teamId;
        if (p.yearsPro <= 3 && slot.count(p.id)) {
            const auto [round, pick] = slot[p.id];
            Contract c = rookie_contract(w, p, team, round, pick, s - p.yearsPro);
            // the past years are already paid and charged
            Money past = 0;
            for (const auto& y : c.years)
                if (y.season < s) past += y.proration;
            c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season < s; }), c.years.end());
            c.accelerated = past;
            if (c.fifthYearOption && s - c.first_season() >= 0 && c.years.size() >= 1) c.optionDecided = false;
            c.signedDay = w.today - 365 * p.yearsPro;
            c.id = "C" + std::to_string(w.nextContractId++);
            w.contracts[p.id] = c;
            w.file(p.id).draftRound = round;
            w.file(p.id).draftPick = pick;
            continue;
        }
        if (p.yearsPro <= 3) { // went undrafted
            Contract c = udfa_contract(w, p, team, s);
            c.id = "C" + std::to_string(w.nextContractId++);
            w.contracts[p.id] = c;
            continue;
        }
        const Money apy = market_apy(w, p, s);
        const ContractTerms t = market_terms(w, p, apy);
        const int remaining = 1 + r.below(std::max(1, t.years));
        vets[team].push_back({&p, apy, remaining, t.years});
    }
    // scale veterans so each team uses a believable share of the cap (counted as the cap counts it today)
    for (const auto& team : w.L.teams) {
        const double target = static_cast<double>(league_cap(w, s)) * (w.market.startCapUseMin + r.unit() * (w.market.startCapUseMax - w.market.startCapUseMin));
        double k = 1.0;
        for (int iter = 0; iter < 6; ++iter) {
            for (const auto& v : vets[team.id]) {
                const Money minS = minimum_salary(w, credited_of(w, v.p->id), s);
                // never above 115 % of the top of his position's market
                auto ts = w.market.topShare.find(pos_key(*v.p));
                const double top = 1.15 * (ts == w.market.topShare.end() ? 0.05 : ts->second) * static_cast<double>(league_cap(w, s));
                const Money apy = std::max(minS, round_to(std::min(top, static_cast<double>(v.apy) * k), 10000));
                ContractTerms t = market_terms(w, *v.p, apy);
                t.years = v.length;
                const int signedSeason = s - (v.length - v.remaining);
                Contract c = build_contract(w, *v.p, team.id, "veteran", signedSeason, t);
                Money past = 0;
                for (const auto& y : c.years)
                    if (y.season < s) past += y.proration;
                c.years.erase(std::remove_if(c.years.begin(), c.years.end(), [&](const ContractYear& y) { return y.season < s; }), c.years.end());
                c.accelerated = past;
                c.vetBenefit = c.vetBenefit && c.first_season() == s;
                c.signedSeason = signedSeason;
                c.id = w.contracts.count(v.p->id) ? w.contracts[v.p->id].id : "C" + std::to_string(w.nextContractId++);
                w.contracts[v.p->id] = c;
            }
            const double used = static_cast<double>(team_cap_used(w, team.id, s));
            if (used <= 0 || std::fabs(target / used - 1.0) < 0.01) break;
            k = std::clamp(k * target / used, 0.5, 1.8);
        }
        // never start over the cap
        for (int guard = 0; guard < 20 && team_cap_used(w, team.id, s) > league_cap(w, s); ++guard)
            for (const auto& v : vets[team.id]) {
                Contract& c = w.contracts[v.p->id];
                for (auto& y : c.years) y.base = std::max(minimum_salary(w, credited_of(w, v.p->id), y.season), y.base * 95 / 100);
                for (auto& y : c.years) y.guaranteed = std::min(y.guaranteed, y.base);
            }
    }
}
// MG24T (public): what releasing `id` today would save this season (the cap hit that stops counting minus
// the dead money it creates now). MG24M: under the offseason top-51 rule only a top-51 hit counts, and
// releasing one lets the 52nd count instead; a player outside the 51 saves nothing.
std::string proration_line(const World& w, const std::string& id)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end()) return "";
    const ContractYear* y = it->second.year(cap_season(w));
    if (!y || y->payShare >= 1.0) return "";
    const int weeks = static_cast<int>(std::lround(y->payShare * static_cast<double>(w.year.weekGames.size())));
    char b[120];
    std::snprintf(b, sizeof b, "this season: $%.2fM of $%.2fM (%d weeks left)", static_cast<double>(y->base) * y->payShare / 1e6, static_cast<double>(y->base) / 1e6, weeks);
    return b;
}

Money release_saving(const World& w, const std::string& id)
{
    auto it = w.contracts.find(id);
    if (it == w.contracts.end()) return 0;
    const Contract& c = it->second;
    const int s = cap_season(w);
    Money hit = cap_hit(w, c, s), dead = 0;
    if (top51_now(w) && s == w.year.season && c.kind != "practice_squad") {
        auto& cache = w.top51Cache[c.teamId];
        if (cache.day != w.today || cache.contracts != w.contracts.size()) {
            cache.day = w.today;
            cache.contracts = w.contracts.size();
            cache.hits.clear();
            for (const auto& [k, x] : w.contracts)
                if (x.teamId == c.teamId && x.kind != "practice_squad") cache.hits.push_back(cap_hit(w, x, s));
            std::sort(cache.hits.rbegin(), cache.hits.rend());
        }
        const auto n = static_cast<std::size_t>(w.rules.leagueAndCap.top51Count);
        if (cache.hits.size() > n) {
            const Money cut51 = cache.hits[n - 1], next = cache.hits[n];
            hit = hit < cut51 ? 0 : hit - next; // outside the 51: nothing; inside: the 52nd takes his place
        }
    }
    const bool afterJune1 = w.today >= day_number(s, 6, 1);
    if (w.rules.leagueAndCap.capModel == CapModel::Full)
        for (const auto& y : c.years) {
            if (y.season < s) continue;
            if (y.season == s || !afterJune1) dead += y.proration + (y.guarantee == Guarantee::Full ? y.guaranteed : 0);
        }
    return hit - dead;
}

} // namespace fmgmt
