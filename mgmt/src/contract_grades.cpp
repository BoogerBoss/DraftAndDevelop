// #72 contract grades and hindsight (proposals/72-contract-grades.md). Settings: data/contracts/grades.json. Every
// number is a placeholder to tune.
#include "footballmgmt/contract_grades.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/audit.h"
#include "footballmgmt/contract_value.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/negotiation.h"

namespace fmgmt {

namespace {

const Json& GR(const World& w) { return w.dir.cached("contracts/grades.json"); }

double age_step(const World& w, int age)
{
    for (const auto& a : GR(w).at("ageCurve"))
        if (age <= a.at("to").get<int>()) return a.at("per").get<double>();
    return -3.0;
}

double win_share(const World& w, const std::string& team)
{
    if (w.history.empty()) return 0.5;
    return w.history.back().standings.of(team).pct();
}

int gm_ego(const World& w, const std::string& team)
{
    const std::string gm = gm_of(w, team);
    for (const auto& s : w.st.staff)
        if (s.id == gm) return s.personality[static_cast<std::size_t>(w.pd.trait("ego"))];
    return 10;
}

// a grader's read of his current level
double grader_overall(const World& w, const std::string& team, const Player& p, const std::string& grader)
{
    if (grader == "staff") return team.empty() ? p.overall : seen_overall(w, team, p);
    // media and fans: public value (his level blurred toward his position's average: they see stats, not ratings)
    double sum = 0;
    int n = 0;
    for (const auto& q : w.st.players)
        if (q.group == p.group && q.status == Status::Roster) { sum += q.overall; ++n; }
    const double avg = n ? sum / n : p.overall;
    const double blur = GR(w).at("media").value("publicBlur", 0.3);
    return p.overall * (1.0 - blur) + avg * blur;
}

int apy_rank(const World& w, const Player& p, Money apy, const std::string& exceptId)
{
    int r = 1;
    for (const auto& [id, c] : w.contracts) {
        if (id == exceptId || c.kind == "practice_squad") continue;
        const Player* q = w.player(id);
        if (q && q->group == p.group && c.apy() > apy) ++r;
    }
    return r;
}

int play_rank(const World& w, const Player& p, double overall)
{
    int r = 1;
    for (const auto& q : w.st.players)
        if (q.id != p.id && q.group == p.group && q.status == Status::Roster && q.overall > overall) ++r;
    return r;
}

// value and cost over the deal's seasons from now, as the grader reads him
// the open market's price for a season at this level: his position's market, or his comparables' for a star
double market_value(const World& w, const Player& p, int season, double overall)
{
    const double m = static_cast<double>(market_apy_at(w, p, season, overall));
    const Standing st = standing(w, p, season, overall);
    return std::max(m, static_cast<double>(st.anchorApy));
}

std::pair<double, double> value_cost(const World& w, const Contract& c, const Player& p, double overall)
{
    const int s0 = cap_season(w);
    double value = 0, cost = 0, ovr = overall;
    int age = p.age;
    const double expect = GR(w).value("expectedPlay", 0.85);
    for (const auto& y : c.years) {
        if (y.isVoid || y.season < s0) continue;
        value += expect * market_value(w, p, y.season, ovr);
        cost += static_cast<double>(cap_hit(w, c, y.season));
        ovr += age_step(w, age);
        ++age;
    }
    return {value, cost};
}

double context_bonus(const World& w, const std::string& team, const Contract& c, const Player& p)
{
    const Json& C = GR(w).at("context");
    double b = 0;
    if (win_share(w, team) >= C.value("contenderFrom", 0.6) && need_level(w, team, p.group) > 0) b += C.value("bonus", 0.06);
    const int s = cap_season(w);
    if (static_cast<double>(cap_room(w, team, s)) >= C.value("roomFrom", 0.15) * static_cast<double>(league_cap(w, s))) {
        Money first = 0, total = 0;
        int n = 0;
        for (const auto& y : c.years)
            if (!y.isVoid && y.season >= s) { const Money h = cap_hit(w, c, y.season); if (n == 0) first = h; total += h; ++n; }
        if (n > 1 && first * n > total) b += C.value("bonus", 0.06); // front-loaded with room
    }
    return b;
}

} // namespace

std::string grade_letter(const World& w, double x)
{
    for (const auto& l : GR(w).at("letters"))
        if (x >= l.at("from").get<double>()) return l.at("letter").get<std::string>();
    return "F";
}

int grade_step(const World& w, const std::string& letter)
{
    int i = 0;
    for (const auto& l : GR(w).at("letters")) {
        if (l.at("letter").get<std::string>() == letter) return i;
        ++i;
    }
    return i;
}

DealGrade grade_contract(const World& w, const std::string& team, const Contract& c, const std::string& grader)
{
    DealGrade g;
    g.grader = grader;
    const Player* p = w.player(c.playerId);
    if (!p) return g;
    const Json& J = GR(w);
    const double ovr = grader_overall(w, team, *p, grader);
    const auto [value, cost] = value_cost(w, c, *p, ovr);
    if (cost <= 0) { g.letter = "B"; g.reason = "no cost"; return g; }
    double x = std::log(std::max(1.0, value) / cost) + context_bonus(w, c.teamId, c, *p);
    if (grader == "staff" && c.teamId == team) x += J.at("staff").value("perEgo", 0.008) * (gm_ego(w, team) - 10); // a proud GM grades his own up
    if (grader == "media") {
        x *= J.at("media").value("hotTake", 1.3);
        if (p->overall >= 85) x += J.at("media").value("bigName", 0.06);
    }
    if (grader == "fans") {
        if (p->overall >= 85) x += J.at("fans").value("starBonus", 0.12);
        if (win_share(w, c.teamId) >= J.at("context").value("contenderFrom", 0.6)) x += J.at("fans").value("winNow", 0.04);
    }
    g.score = x;
    g.letter = grade_letter(w, x);
    int seasons = 0;
    for (const auto& y : c.years) seasons += !y.isVoid && y.season >= cap_season(w);
    g.surplus = static_cast<Money>((value - cost) / std::max(1, seasons));
    g.reason = "paid like a top-" + std::to_string(apy_rank(w, *p, c.apy(), c.playerId)) + " " + p->group + ", plays like a top-" + std::to_string(play_rank(w, *p, ovr));
    return g;
}

DealGrade grade_offer(const World& w, const std::string& team, const std::string& playerId, int years, Money apy)
{
    const Player* p = w.player(playerId);
    if (!p) return {};
    Contract c = build_contract(w, *p, team, "veteran", cap_season(w), market_terms(w, *p, apy));
    (void)years;
    return grade_contract(w, team, c, "staff");
}

void record_deal(World& w, const std::string& team, const std::string& playerId, const std::string& kind)
{
    auto it = w.contracts.find(playerId);
    const Player* p = w.player(playerId);
    if (it == w.contracts.end() || !p || !w.teams.count(team)) return;
    const Contract& c = it->second;
    if (c.kind == "practice_squad" || c.kind == "futures") return;
    // a new deal replaces his open one with this team (an extension or rework): that one locks as it stands (a
    // restructure changes the same deal's cap; both are followed)
    for (auto& d : w.deals)
        if (kind != "restructure" && !d.locked && d.kind != "trade" && d.kind != "restructure" && d.playerId == playerId && d.team == team) {
            d.locked = true;
            d.final_ = d.costSum > 0 ? grade_letter(w, std::log(std::max(1.0, d.valueSum) / d.costSum)) : !d.running.empty() ? d.running : d.atSigning.empty() ? "C" : d.atSigning[0].letter;
        }
    DealRecord d;
    d.id = w.nextDealId++;
    d.day = w.today;
    d.season = cap_season(w);
    d.team = team;
    d.gm = gm_of(w, team);
    d.kind = kind.empty() ? c.kind : kind;
    d.playerId = playerId;
    d.contractId = c.id;
    d.firstSeason = cap_season(w);
    d.lastSeason = c.last_real_season();
    d.apy = c.apy();
    d.apyRank = apy_rank(w, *p, d.apy, playerId);
    for (const char* g : {"staff", "media", "fans"}) d.atSigning.push_back(grade_contract(w, team, c, g));
    // a big signing: the media's grade in the news, and its fans' confidence moves a little
    const Json& J = GR(w);
    if (d.apyRank <= J.value("bigTop", 5) && d.apy >= minimum_salary(w, 4, d.season) * 4) {
        NewsItem n;
        n.day = w.today;
        n.team = team;
        n.kind = "deal_grade";
        n.playerId = playerId;
        n.headline = p->name() + "'s deal with " + w.L.team(team).fullName + ": the media grade it " + d.atSigning[1].letter + " (" + d.atSigning[1].reason + ")";
        w.news.push_back(n);
        auto& biz = w.teams.at(team).business;
        const int step = grade_step(w, d.atSigning[2].letter); // 0 A+ .. 10 F; B is 4
        biz.confidence = std::clamp(biz.confidence + J.value("fanNudge", 1.0) * (4 - step) / 4.0, 0.0, 100.0);
    }
    w.deals.push_back(std::move(d));
}

void record_trade_grades(World& w, const std::string& from, const std::string& to, const std::vector<std::string>& fromPlayers,
                         const std::vector<std::string>& toPlayers, double fromValueIn, double fromValueOut,
                         const std::vector<std::string>& fromPicks, const std::vector<std::string>& toPicks)
{
    const Json& J = GR(w);
    auto public_value = [&](const std::vector<std::string>& ids) {
        double v = 0;
        for (const auto& id : ids)
            if (const Player* p = w.player(id)) v += market_value(w, *p, cap_season(w), grader_overall(w, "", *p, "media"));
        return v;
    };
    // each side: staff from its own valuation (the caller's numbers for `from`; the mirror for `to`), media and fans
    // from public value (fans add star power on the way in)
    const double pubFromIn = public_value(toPlayers), pubFromOut = public_value(fromPlayers);
    for (int side = 0; side < 2; ++side) {
        DealRecord d;
        d.id = w.nextDealId++;
        d.day = w.today;
        d.season = cap_season(w);
        d.team = side == 0 ? from : to;
        d.otherTeam = side == 0 ? to : from;
        d.gm = gm_of(w, d.team);
        d.kind = "trade";
        d.playersIn = side == 0 ? toPlayers : fromPlayers;
        d.playersOut = side == 0 ? fromPlayers : toPlayers;
        d.picksIn = side == 0 ? toPicks : fromPicks;
        d.picksOut = side == 0 ? fromPicks : toPicks;
        d.firstSeason = d.season;
        d.lastSeason = d.season + 2; // traded players are followed for three seasons
        const double in = side == 0 ? fromValueIn : fromValueOut, out = side == 0 ? fromValueOut : fromValueIn;
        const double pin = side == 0 ? pubFromIn : pubFromOut, pout = side == 0 ? pubFromOut : pubFromIn;
        auto score = [&](double a, double b) { return std::max(a, b) > 0 ? J.value("tradeScale", 0.6) * (a - b) / std::max(a, b) : 0.0; };
        DealGrade st{"staff", "", "", score(in, out), 0};
        DealGrade me{"media", "", "", score(pin, pout) * J.at("media").value("hotTake", 1.3), 0};
        double stars = 0;
        for (const auto& id : d.playersIn) if (const Player* p = w.player(id); p && p->overall >= 85) stars += J.at("fans").value("starBonus", 0.12);
        DealGrade fa{"fans", "", "", score(pin, pout) + stars, 0};
        for (DealGrade* g : {&st, &me, &fa}) {
            g->letter = grade_letter(w, g->score);
            g->reason = std::to_string(d.playersIn.size()) + " in, " + std::to_string(d.playersOut.size()) + " out";
            d.atSigning.push_back(*g);
        }
        w.deals.push_back(std::move(d));
    }
}

// ------------------------------------------------------------------ hindsight
namespace {

// what his season was worth on the open market: his level x availability x role
double actual_value(const World& w, const Player& p, int season, const std::string& team, int* missed)
{
    const Json& H = GR(w).at("hindsight");
    const auto f = w.files.find(p.id);
    const SeasonLine* l = f == w.files.end() ? nullptr : f->second.line_of(season);
    const int games = std::max(1, static_cast<int>(w.year.weekGames.size()));
    if (!l || l->teamId != team) { if (missed) *missed = 0; return 0.0; }
    if (missed) *missed = std::max(0, l->gamesOnPay - l->gamesActive);
    const double avail = std::clamp(static_cast<double>(l->gamesActive) / games, 0.0, 1.0);
    const double perGame = l->gamesActive > 0 ? l->snaps / l->gamesActive : 0.0;
    const double role = std::clamp(perGame / H.value("fullRoleFrom", 0.6), 0.0, 1.0);
    return market_value(w, p, season, p.overall) * avail * role;
}

Money dead_for(const World& w, const std::string& team, const std::string& pid, int season, int fromDay)
{
    Money m = 0;
    if (!w.teams.count(team)) return 0;
    for (const auto& d : w.teams.at(team).cap.dead)
        if (d.playerId == pid && d.season == season && d.day >= fromDay) m += d.amount;
    return m;
}

int last_dead_season(const World& w, const std::string& team, const std::string& pid, int fromDay)
{
    int s = -1;
    if (!w.teams.count(team)) return s;
    for (const auto& d : w.teams.at(team).cap.dead)
        if (d.playerId == pid && d.day >= fromDay) s = std::max(s, d.season);
    return s;
}

} // namespace

void grades_season_end(World& w)
{
    const Json& J = GR(w);
    const int s = w.year.season;
    const int games = std::max(1, static_cast<int>(w.year.weekGames.size()));
    for (auto& d : w.deals) {
        if (d.locked || d.firstSeason > s) continue;
        double value = 0, cost = 0;
        if (d.kind == "trade") {
            for (const auto& id : d.playersIn) if (const Player* p = w.player(id)) value += actual_value(w, *p, s, d.team, nullptr);
            for (const auto& id : d.playersOut)
                if (const Player* p = w.player(id)) cost += actual_value(w, *p, s, p->teamId, nullptr);
            // fix 2026-12-12: a traded pick counts as the player it was used on (an unused pick counts nothing yet);
            // before, picks were left out, so every trade with picks in it read as lopsided
            auto pickValue = [&](const std::string& pickId) {
                for (const auto& pk : w.picks)
                    if (pk.id == pickId && !pk.usedOn.empty())
                        if (const Player* p = w.player(pk.usedOn)) return actual_value(w, *p, s, p->teamId, nullptr);
                return 0.0;
            };
            for (const auto& id : d.picksIn) value += pickValue(id);
            for (const auto& id : d.picksOut) cost += pickValue(id);
            // a trade's season: what came in against what went out (both at their actual seasons)
            if (value + cost > 0) {
                const double x = J.value("tradeScale", 0.6) * (value - cost) / std::max(value, cost);
                d.seasons[s] = {grade_letter(w, x), x};
                d.valueSum += value;
                d.costSum += cost;
                const double whole = std::max(d.valueSum, d.costSum) > 0 ? J.value("tradeScale", 0.6) * (d.valueSum - d.costSum) / std::max(d.valueSum, d.costSum) : 0.0;
                d.running = grade_letter(w, whole);
            }
            if (s >= d.lastSeason) { d.locked = true; d.final_ = d.running.empty() ? "C" : d.running; }
            continue;
        }
        const Player* p = w.player(d.playerId);
        const auto c = w.contracts.find(d.playerId);
        const bool same = p && c != w.contracts.end() && c->second.id == d.contractId && c->second.teamId == d.team;
        int missed = 0;
        if (same && p) {
            value = actual_value(w, *p, s, d.team, &missed);
            cost = static_cast<double>(cap_hit(w, c->second, s));
        }
        cost += static_cast<double>(dead_for(w, d.team, d.playerId, s, d.day));
        if (cost > 0) {
            const double x = std::log(std::max(1.0, value) / cost);
            d.seasons[s] = {grade_letter(w, x), x};
            d.valueSum += value;
            d.costSum += cost;
            d.running = grade_letter(w, std::log(std::max(1.0, d.valueSum) / d.costSum));
            if (missed >= J.at("hindsight").value("injuryShare", 0.33) * games && d.note.empty()) d.note = "injury: missed " + std::to_string(missed) + " games in " + std::to_string(s);
            // he outplayed his deal by a lot: he feels underpaid (the standing reason #40 reads for holdouts)
            if (same && value > J.value("underpaid", 1.6) * cost && p) add_mood_reason(w, d.playerId, "underpaid", d.team);
        }
        // a deal that turned: its running grade far from what the staff thought at signing (a news story)
        if (!d.turned && !d.running.empty() && !d.atSigning.empty() && std::abs(grade_step(w, d.running) - grade_step(w, d.atSigning[0].letter)) >= J.value("turnSteps", 4)) {
            d.turned = true;
            if (p && d.apyRank <= 10) {
                NewsItem n;
                n.day = w.today;
                n.team = d.team;
                n.kind = "deal_turned";
                n.playerId = d.playerId;
                const bool better = grade_step(w, d.running) < grade_step(w, d.atSigning[0].letter);
                n.headline = p->name() + "'s deal with " + w.L.team(d.team).fullName + (better ? " has become a bargain" : " has turned sour") + " (" + d.running + ")";
                w.news.push_back(n);
            }
        }
        // the deal ends: its last season played, or he's gone and no dead money is left to pay
        if (s >= d.lastSeason || (!same && last_dead_season(w, d.team, d.playerId, d.day) <= s)) {
            d.locked = true;
            d.final_ = d.running.empty() ? (d.atSigning.empty() ? "C" : d.atSigning[0].letter) : d.running;
        }
    }
    // #44 A7 his bets: each GM's final grades against his staff's signing grades, over the last few seasons
    std::map<std::string, std::pair<double, int>> bets;
    for (const auto& d : w.deals) {
        if (!d.locked || d.gm.empty() || d.season < s - J.value("betsSeasons", 3) || d.atSigning.empty() || d.final_.empty()) continue;
        if (d.kind != "trade" && d.apyRank > 20) continue; // the bets that count: big deals and trades
        bets[d.gm].first += (grade_step(w, d.atSigning[0].letter) - grade_step(w, d.final_)) / 4.0;
        ++bets[d.gm].second;
    }
    w.gmBets.clear();
    for (const auto& [gm, b] : bets) w.gmBets[gm] = std::clamp(b.first / b.second, -1.0, 1.0);
    // keep the record bounded: locked deals older than 12 seasons go
    w.deals.erase(std::remove_if(w.deals.begin(), w.deals.end(), [&](const DealRecord& d) { return d.locked && d.season < s - 12; }), w.deals.end());
}

double season_market_value(const World& w, const Player& p, int season, int* missed)
{
    const auto f = w.files.find(p.id);
    const SeasonLine* l = f == w.files.end() ? nullptr : f->second.line_of(season);
    if (!l) { if (missed) *missed = 0; return 0.0; }
    return actual_value(w, p, season, l->teamId, missed);
}

double read_season_value(const World& w, const Player& p, int season, double overall)
{
    return GR(w).value("expectedPlay", 0.85) * market_value(w, p, season, overall);
}

std::vector<const DealRecord*> best_deals(const World& w, const std::string& team, bool worst, bool thisSeason, int n)
{
    std::vector<std::pair<double, const DealRecord*>> v;
    const int s = w.year.season;
    for (const auto& d : w.deals) {
        if (!team.empty() && d.team != team) continue;
        if (thisSeason) {
            auto it = d.seasons.find(s);
            if (it != d.seasons.end()) v.push_back({it->second.second, &d});
        } else if (d.costSum > 0 && d.kind != "trade")
            v.push_back({std::log(std::max(1.0, d.valueSum) / d.costSum), &d});
    }
    std::stable_sort(v.begin(), v.end(), [&](const auto& a, const auto& b) { return worst ? a.first < b.first : a.first > b.first; });
    std::vector<const DealRecord*> out;
    for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < n; ++i) out.push_back(v[i].second);
    return out;
}

GmRecord gm_record(const World& w, const std::string& gmId)
{
    GmRecord r;
    r.gm = gmId;
    int big = 0, bigHit = 0;
    double sum = 0;
    for (const auto& d : w.deals) {
        if (d.gm != gmId) continue;
        ++r.deals;
        if (!d.locked || d.final_.empty()) continue;
        ++r.finals;
        sum += grade_step(w, d.final_);
        if (d.kind != "trade" && d.apyRank <= 10) { ++big; bigHit += grade_step(w, d.final_) <= grade_step(w, "B-"); }
    }
    r.meanFinal = r.finals ? sum / r.finals : 0.0;
    r.bigHitRate = big ? static_cast<double>(bigHit) / big : 0.0;
    return r;
}

} // namespace fmgmt
