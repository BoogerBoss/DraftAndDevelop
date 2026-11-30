#include "footballmgmt/av_soak.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/news.h"
#include "footballmgmt/health.h"
#include "footballmgmt/tendencies.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/valuation.h"

namespace fmgmt {

namespace {

Json& season_stats(World& w)
{
    const std::string k = std::to_string(w.year.season);
    if (!w.avStats.contains(k)) w.avStats[k] = Json::object();
    return w.avStats[k];
}

void bump(Json& j, const std::string& k, double by = 1.0)
{
    if (!j.is_object()) j = Json::object();
    j[k] = j.value(k, 0.0) + by;
}

double spearman(std::vector<std::pair<double, double>> v)
{
    const std::size_t n = v.size();
    if (n < 3) return 0;
    auto ranks = [&](bool first) {
        std::vector<std::size_t> idx(n);
        for (std::size_t i = 0; i < n; ++i) idx[i] = i;
        std::stable_sort(idx.begin(), idx.end(), [&](std::size_t a, std::size_t b) { return first ? v[a].first < v[b].first : v[a].second < v[b].second; });
        std::vector<double> r(n);
        for (std::size_t i = 0; i < n; ++i) r[idx[i]] = static_cast<double>(i);
        return r;
    };
    const auto a = ranks(true), b = ranks(false);
    double d2 = 0;
    for (std::size_t i = 0; i < n; ++i) d2 += (a[i] - b[i]) * (a[i] - b[i]);
    return 1.0 - 6.0 * d2 / (static_cast<double>(n) * (static_cast<double>(n) * n - 1.0));
}

} // namespace

void av_on_trade(World& w, const TradeProposal& t, bool starFloorBroken)
{
    Json& s = season_stats(w);
    if (w.today == w.year.tradeDeadline) bump(s, "deadlineDayTrades");
    // the star floor (#9 section 4): a side gave up a top-3 % player against its own floor (its verdict before the move)
    if (starFloorBroken) bump(s, "starFloorBroken");
    // young stars traded by losing teams (#9 section 10): judged after the move on the new team's player
    for (int side = 0; side < 2; ++side) {
        const std::string& team = side == 0 ? t.from : t.to;
        for (const auto& id : side == 0 ? t.fromPlayers : t.toPlayers) {
            const Player* p = w.player(id);
            if (!p || p->age > 26 || !top_at_position(w, p->teamId, *p, 0.03)) continue;
            bump(s, "starTrades");
            if (season_outlook(w, team).odds < 0.1) bump(s, "youngStarsSoldByLosers");
        }
    }
    // trades by the GMs' aggressive scale (per team)
    for (const auto& team : {t.from, t.to}) bump(s["tradesByTeam"], team);
}

void av_week(World& w, int week)
{
    Json& s = season_stats(w);
    // rank correlation of the AI's trade values with the truth (week 9, one team's view of the league)
    if (week == 9 && !w.L.teams.empty()) {
        const std::string viewer = w.L.teams.front().id;
        std::vector<std::pair<double, double>> v;
        int k = 0;
        for (const auto& p : w.st.players) {
            if (p.status != Status::Roster || p.teamId.empty() || p.teamId == viewer || p.group == "ST" || (k++ % 5) != 0) continue;
            const double truth = value_curve(w, p.overall) * player_value(w, viewer, p).positionFactor;
            v.push_back({player_trade_value(w, viewer, p, false), truth});
        }
        s["valueTruthRank"] = spearman(v);
        // the scripted haul: two firsts, two seconds and a starter for a star (most GMs accept)
        int asked = 0, yes = 0;
        // every team as the owner once a season (the next team buys), so the by-GM split has a sample
        for (std::size_t i = 0; i < w.L.teams.size(); ++i) {
            const std::string owner = w.L.teams[i].id, buyer = w.L.teams[(i + 1) % w.L.teams.size()].id;
            const Player* star = nullptr;
            for (const Player* p : w.on_team(owner, Status::Roster))
                if (w.contracts.count(p->id) && top_at_position(w, owner, *p, 0.03) && (!star || p->overall > star->overall)) star = p;
            if (!star) continue;
            TradeProposal t;
            t.from = buyer;
            t.to = owner;
            t.toPlayers = {star->id};
            const int y = w.upcoming_draft_year() + 1;
            for (const auto& pk : w.picks)
                if (pk.owner == buyer && pk.usedOn.empty() && pk.year >= y && pk.year <= y + 1 && pk.round <= 2) t.fromPicks.push_back(pk.id);
            if (t.fromPicks.size() < 4) continue;
            t.fromPicks.resize(4);
            const Player* starter = nullptr;
            for (const Player* p : w.on_team(buyer, Status::Roster))
                if (p->group == star->group && w.contracts.count(p->id) && (!starter || p->overall > starter->overall)) starter = p;
            if (starter) t.fromPlayers = {starter->id};
            ++asked;
            const bool ok = evaluate_trade(w, owner, t).accept;
            yes += ok;
            // by GM: his lean (win-now 0..20) and how much he likes picks (#24 trades_picks), for the spread check
            s["haulsByGm"].push_back(Json::array({effective_lean(w, owner), static_cast<double>(w.teams.at(owner).philosophy.get("trades_picks")), ok ? 1.0 : 0.0}));
        }
        if (asked > 0) s["haulAccepted"] = static_cast<double>(yes) / asked;
    }
    // deadline sellers: teams under 10 % playoff odds in the deadline week, and how many of them sell
    if (w.today <= w.year.tradeDeadline && w.today > w.year.tradeDeadline - 7)
        for (const auto& t : w.L.teams) {
            if (season_outlook(w, t.id).odds >= 0.1) continue;
            bump(s, "lowOddsTeams");
            if (w.teams.at(t.id).selling) bump(s, "lowOddsSelling");
        }
}

void av_fa_day(World& w, int faDay)
{
    Json& s = season_stats(w);
    if (faDay == 0) {
        // top-10 QB / WR / CB / Edge / LT reaching free agency (#9's premium positions; Edge and LT added, Rob 2026-11-21)
        for (const char* g : {"QB", "WR", "CB", "Edge", "LT"}) {
            const std::string key = g;
            std::vector<const Player*> v;
            for (const auto& p : w.st.players)
                if ((key == "LT" ? p.group == "OL" && p.position == "LT" : p.group == key) &&
                    (p.status == Status::Roster || p.status == Status::FreeAgent || p.status == Status::Reserve))
                    v.push_back(&p);
            std::stable_sort(v.begin(), v.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
            for (std::size_t i = 0; i < v.size() && i < 10; ++i) {
                bump(s, "top10Count");
                bump(s["top10CountBy"], key);
                if (v[i]->status != Status::FreeAgent) continue;
                bump(s, "top10Reached");
                bump(s["top10ReachedBy"], key);
                if (std::getenv("FMGMT_AVDIAG")) {
                    std::fprintf(stderr, "AVDIAG top10 %d %s %s age %d ovr %d:", w.year.season, g, v[i]->id.c_str(), v[i]->age, v[i]->overall);
                    for (const auto& t : w.log)
                        if (t.playerId == v[i]->id && t.day > w.today - 400) std::fprintf(stderr, " | %s %s %s", t.teamId.c_str(), t.kind.c_str(), t.detail.c_str());
                    std::fputc('\n', stderr);
                }
            }
        }
        // each team's room at the window (for the spend share)
        for (const auto& [team, b] : w.faBudget) {
            const Money room = cap_room(w, team, cap_season(w));
            s["faRoom"][team] = static_cast<double>(std::max<Money>(1, room));
            s["faSpender"][team] = w.teams.at(team).philosophy.get("fa_spender");
        }
    }
    if (faDay == 21) {
        double sum = 0;
        int n = 0;
        for (const auto& p : w.st.players)
            if (p.status == Status::FreeAgent && w.files.count(p.id) && !w.files.at(p.id).seasons.empty() && p.age >= 26)
                if (auto a = w.faAsk.find(p.id); a != w.faAsk.end()) { sum += 1.0 - a->second; ++n; }
        if (n > 0) s["askDropAt3Weeks"] = 100.0 * sum / n;
    }
}

void av_season_end(World& w)
{
    Json& s = season_stats(w);
    for (const auto& [team, spent] : w.faSpent) s["faSpent"][team] = static_cast<double>(spent);
    // signings at or near the minimum, this league year
    int all = 0, nearMin = 0;
    for (const auto& f : w.faLog) {
        if (f.day < w.year.start) continue;
        ++all;
        nearMin += static_cast<double>(f.apy) <= 1.1 * static_cast<double>(minimum_salary(w, 4, cap_season(w)));
    }
    if (all > 0) s["nearMinimumPct"] = 100.0 * nearMin / all;
    // #95: coaches at each end of each tendency (5 or less, 16 or more); players' mean aggression; practice fatigue
    // from coaching (the head coach's style x the remaining traits), the league mean
    {
        std::set<std::string> roles;
        for (const auto& r : w.traitData.at("coachRoles")) roles.insert(r.get<std::string>());
        const Json& read = w.dir.cached("players/tendencies.json").at("coaches").at("read");
        int n = 0;
        std::map<std::string, std::array<int, 2>> ends;
        for (const auto& st : w.st.staff) {
            if (st.teamId.empty() || !roles.count(st.role) || st.tendencies.empty()) continue;
            ++n;
            for (const auto& k : read) {
                const int v = coach_tendency(w, &st, k.get<std::string>());
                ends[k.get<std::string>()][0] += v <= 5;
                ends[k.get<std::string>()][1] += v >= 16;
            }
        }
        if (n > 0) {
            s["coachEndsN"] = n;
            for (const auto& [k, e] : ends) s["coachEnds"][k] = Json::array({e[0], e[1]});
        }
        const int ai = w.pd.tendency("aggression");
        double sum = 0;
        int m = 0;
        for (const auto& p : w.st.players)
            if (p.status == Status::Roster && ai >= 0 && static_cast<std::size_t>(ai) < p.tendencies.size()) { sum += p.tendencies[static_cast<std::size_t>(ai)]; ++m; }
        if (m > 0) s["playerAggression"] = sum / m;
        double fat = 0;
        for (const auto& t : w.L.teams)
            fat += trait_mult(w, t.id, "fatigue") * coach_effect_mult(w, "practiceFatigue", coach_tendency(w, team_coach(w, t.id, "Head coach"), "coaching_style"));
        if (!w.L.teams.empty()) s["coachFatigueMult"] = fat / static_cast<double>(w.L.teams.size());
    }
    // #16: the seat - the season's counts (firings, openings, hires, warnings, the proxy), GMs' tenure now
    {
        s["seatCounts"] = Json::object();
        if (const auto it = w.seatSoak.find(w.year.season); it != w.seatSoak.end())
            for (const auto& [k, v] : it->second) s["seatCounts"][k] = v;
        // a GM's philosophy went with him: of GMs on a club that isn't their first seat, the share whose club runs theirs
        int moved = 0, carried = 0;
        for (const auto& t : w.L.teams) {
            const std::string gm = gm_of(w, t.id);
            int seats = 0;
            for (const auto& x : w.seatTerms) seats += x.person == gm;
            if (seats < 2 || !w.gmPhilosophy.count(gm)) continue;
            ++moved;
            carried += w.gmPhilosophy.at(gm).scale == w.teams.at(t.id).philosophy.scale;
        }
        s["seatMoved"] = moved;
        s["seatCarried"] = carried;
    }
    // #13: the staff loop - the season's carousel counts; head coaches' age and playing past; mean fit and pay by role;
    // clubs over the football staff budget; seats short of the club's staff list
    {
        s["staffCounts"] = Json::object();
        if (const auto it = w.staffSoak.find(w.year.season); it != w.staffSoak.end())
            for (const auto& [k, v] : it->second) s["staffCounts"][k] = v;
        const Json& M = w.dir.cached("staff/career.json").at("market");
        double hcAge = 0, hcPro = 0, hcN = 0;
        std::map<std::string, std::array<double, 3>> byRole; // fit sum, pay ratio sum, n
        for (const auto& st : w.st.staff) {
            if (st.teamId.empty()) continue;
            if (st.role == "Head coach") { hcAge += st.age; hcPro += st.seasonsPlayed > 0; ++hcN; }
            auto& b = byRole[st.role];
            b[0] += fit_in(w, st, st.role);
            if (M.at("typical").contains(st.role)) b[1] += static_cast<double>(st.salary) / 1e6 / M.at("typical").at(st.role).get<double>();
            b[2] += 1;
        }
        if (hcN > 0) { s["staffHcAge"] = hcAge / hcN; s["staffHcProPct"] = 100.0 * hcPro / hcN; }
        for (const auto& [role, b] : byRole) {
            s["staffFit"][role] = b[0] / b[2];
            if (M.at("typical").contains(role)) s["staffPay"][role] = b[1] / b[2];
        }
        int over = 0, short_ = 0;
        for (const auto& t : w.L.teams) {
            const auto& tf = w.teams.at(t.id);
            const double budget = tf.business.budget.count("football_staff") ? tf.business.budget.at("football_staff") : 50.0;
            if (staff_payroll_m(w, t.id) + staff_owed_m(w, t.id) > budget) ++over;
            std::map<std::string, int> need, have;
            for (const auto& r : w.sd.teamStaff) need[r]++;
            for (const auto& st : w.st.staff)
                if (st.teamId == t.id) have[st.role]++;
            for (const auto& [r, n] : need) short_ += std::max(0, n - have[r]);
        }
        s["staffOverBudget"] = over;
        s["staffShortSeats"] = short_;
        int pool = 0;
        for (const auto& st : w.st.staff) pool += st.teamId.empty();
        s["staffPool"] = pool;
    }
    // #94: the doctor's designations against game day, and how often his read is a step off
    int lines = 0, qN = 0, qPlayed = 0, dN = 0, dPlayed = 0, outPlayed = 0, poorN = 0, poorOff = 0, goodN = 0, goodOff = 0;
    for (const auto& [id, tf] : w.teams)
        for (const auto& rep : tf.injuryReports) {
            if (rep.season != w.year.season) continue;
            for (const auto& l : rep.lines) {
                ++lines;
                if (l.designation == "Questionable") { ++qN; qPlayed += l.played; }
                if (l.designation == "Doubtful") { ++dN; dPlayed += l.played; }
                if (l.designation == "Out") outPlayed += l.played;
                if (l.trueDesignation == "Out") continue;
                const bool off = l.designation != l.trueDesignation;
                if (l.diagnosis <= 7) { ++poorN; poorOff += off; }
                if (l.diagnosis >= 14) { ++goodN; goodOff += off; }
            }
        }
    s["reportLines"] = lines;
    for (const auto& [k, v] : std::vector<std::pair<const char*, int>>{{"reportQ", qN}, {"reportQPlayed", qPlayed}, {"reportD", dN}, {"reportDPlayed", dPlayed}, {"reportOutPlayed", outPlayed},
                                                                     {"reportPoor", poorN}, {"reportPoorOff", poorOff}, {"reportGood", goodN}, {"reportGoodOff", goodOff}})
        s[k] = v;
    // in-season signings and claims by AI teams, and moves with a reason
    const int start = w.year.day_of("cutdown");
    int moves = 0, reasoned = 0, inSeason = 0;
    for (const auto& t : w.log) {
        if (t.day < w.year.start) continue;
        const bool move = t.kind == "sign" || t.kind == "claim" || t.kind == "release" || t.kind == "waive" || t.kind == "trade" || t.kind == "trade_acquire" ||
                          t.kind == "extension" || t.kind == "core_extension" || t.kind == "room_extension" || t.kind == "tag_franchise" || t.kind == "tag_transition";
        if (!move) continue;
        ++moves;
        reasoned += !t.reason.empty() && t.reason != "routine" && t.reason != "unknown";
        inSeason += (t.kind == "sign" || t.kind == "claim") && t.day >= start;
    }
    s["moves"] = moves;
    s["movesWithReason"] = reasoned;
    s["inSeasonAdds"] = inSeason;
}

void av_headline(World& w, const Player* p)
{
    if (!w.regular_or_playoffs()) return;
    Json& s = season_stats(w);
    bump(s["headlinesByWeek"], std::to_string(w.current_week()));
    if (p && public_profile(w, *p) < w.storyData.at("news").value("starterProfile", 4.0)) bump(s, "lowProfileHeadlines");
}

void av_double_fill(World& w) { bump(season_stats(w), "doubleFills"); }

Json av_report(const World& w)
{
    Json out = Json::object();
    double seasons = 0;
    auto sum = [&](const char* k) {
        double v = 0;
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) v += it.value().value(k, 0.0);
        return v;
    };
    auto mean = [&](const char* k) {
        double v = 0;
        int n = 0;
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it)
            if (it.value().contains(k)) { v += it.value().at(k).get<double>(); ++n; }
        return n ? v / n : -1.0;
    };
    for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) seasons += it.value().contains("moves");
    out["seasons"] = seasons;
    if (seasons <= 0) return out;
    out["deadlineDayTrades"] = sum("deadlineDayTrades") / seasons;
    out["starFloorBroken"] = sum("starFloorBroken");
    out["youngStarsSoldByLosers"] = sum("youngStarsSoldByLosers") / seasons;
    out["haulAccepted"] = mean("haulAccepted");
    // the haul by GM: acceptance in the bottom and top halves of the win-now lean and of the picks lean
    {
        std::vector<std::array<double, 3>> h;
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it)
            if (it.value().contains("haulsByGm"))
                for (const auto& r : it.value().at("haulsByGm")) h.push_back({r[0].get<double>(), r[1].get<double>(), r[2].get<double>()});
        auto split = [&](int k) {
            std::stable_sort(h.begin(), h.end(), [k](const auto& a, const auto& b) { return a[static_cast<std::size_t>(k)] < b[static_cast<std::size_t>(k)]; });
            double lo = 0, hi = 0;
            const std::size_t half = h.size() / 2;
            for (std::size_t i = 0; i < h.size(); ++i) (i < half ? lo : hi) += h[i][2];
            return Json::array({100.0 * lo / std::max<std::size_t>(1, half), 100.0 * hi / std::max<std::size_t>(1, h.size() - half)});
        };
        if (h.size() >= 10) {
            out["haulByLean"] = split(0);  // [rebuilding half, win-now half] acceptance %
            out["haulByPicks"] = split(1); // [player-minded half, pick-minded half]
            if (std::getenv("FMGMT_AVDIAG"))
                std::fprintf(stderr, "AVDIAG hauls n %zu lean %s picks %s\n", h.size(), out["haulByLean"].dump().c_str(), out["haulByPicks"].dump().c_str());
        }
    }
    out["valueTruthRank"] = mean("valueTruthRank");
    out["lowOddsSellingPct"] = sum("lowOddsTeams") > 0 ? 100.0 * sum("lowOddsSelling") / sum("lowOddsTeams") : -1.0;
    out["top10ReachedPct"] = sum("top10Count") > 0 ? 100.0 * sum("top10Reached") / sum("top10Count") : -1.0;
    {
        Json by = Json::object();
        for (const char* g : {"QB", "WR", "CB", "Edge", "LT"}) {
            double n = 0, r = 0;
            for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) {
                if (it.value().contains("top10CountBy")) n += it.value().at("top10CountBy").value(g, 0.0);
                if (it.value().contains("top10ReachedBy")) r += it.value().at("top10ReachedBy").value(g, 0.0);
            }
            if (n > 0) by[g] = 100.0 * r / n;
        }
        out["top10ReachedPctBy"] = by;
    }
    out["askDropAt3Weeks"] = mean("askDropAt3Weeks");
    out["nearMinimumPct"] = mean("nearMinimumPct");
    auto pct = [&](const char* a, const char* b) { return sum(b) > 0 ? 100.0 * sum(a) / sum(b) : -1.0; };
    out["reportQPlayedPct"] = pct("reportQPlayed", "reportQ");
    // #95: coaches at each end (share of coaches, all seasons), players' aggression first to last season
    {
        double n = 0;
        std::map<std::string, std::array<double, 2>> e;
        double first = -1, last = -1;
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) {
            const Json& v = it.value();
            if (v.contains("coachEndsN")) {
                n += v.at("coachEndsN").get<double>();
                for (auto k = v.at("coachEnds").begin(); k != v.at("coachEnds").end(); ++k) {
                    e[k.key()][0] += k.value()[0].get<double>();
                    e[k.key()][1] += k.value()[1].get<double>();
                }
            }
            if (v.contains("playerAggression")) {
                if (first < 0) first = v.at("playerAggression").get<double>();
                last = v.at("playerAggression").get<double>();
            }
        }
        Json ce = Json::object();
        if (n > 0)
            for (const auto& [k, x] : e) ce[k] = Json::array({100.0 * x[0] / n, 100.0 * x[1] / n});
        out["coachEndsPct"] = ce;
        out["playerAggressionFirst"] = first;
        out["playerAggressionLast"] = last;
        out["coachFatigueMult"] = mean("coachFatigueMult");
    }
    // #13: a year's carousel counts (mean over seasons), the life's levels, fit drift per season by role, pay vs the table
    {
        Json st = Json::object();
        std::map<std::string, double> counts;
        double n = 0, firstSeason = -1, lastSeason = -1;
        std::map<std::string, double> fitFirst, fitLast;
        std::map<std::string, std::pair<double, int>> pay;
        double hcAge = 0, hcAgeN = 0, hcPro = -1, over = 0, shortSeats = 0, pool = 0;
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) {
            const Json& v = it.value();
            if (!v.contains("staffCounts")) continue;
            ++n;
            for (auto k = v.at("staffCounts").begin(); k != v.at("staffCounts").end(); ++k) counts[k.key()] += k.value().get<double>();
            if (v.contains("staffHcAge")) { hcAge += v.at("staffHcAge").get<double>(); ++hcAgeN; hcPro = v.at("staffHcProPct").get<double>(); }
            if (v.contains("staffFit"))
                for (auto k = v.at("staffFit").begin(); k != v.at("staffFit").end(); ++k) {
                    if (!fitFirst.count(k.key())) fitFirst[k.key()] = k.value().get<double>();
                    fitLast[k.key()] = k.value().get<double>();
                }
            if (v.contains("staffPay"))
                for (auto k = v.at("staffPay").begin(); k != v.at("staffPay").end(); ++k) { pay[k.key()].first += k.value().get<double>(); pay[k.key()].second++; }
            over = std::max(over, v.value("staffOverBudget", 0.0));
            shortSeats = std::max(shortSeats, v.value("staffShortSeats", 0.0));
            pool += v.value("staffPool", 0.0);
            (void)firstSeason; (void)lastSeason;
        }
        if (n > 0) {
            for (const auto& [k, v] : counts) st["perYear"][k] = v / n;
            st["seasons"] = n;
            st["hcAge"] = hcAgeN ? hcAge / hcAgeN : -1.0;
            st["hcProPctLast"] = hcPro;
            st["firstTimeHcAge"] = counts["hcFirstTime"] > 0 ? counts["hcFirstTimeAge"] / counts["hcFirstTime"] : -1.0;
            for (const auto& [k, v] : fitFirst) st["fitDrift"][k] = n > 1 ? (fitLast[k] - v) / (n - 1) : 0.0;
            for (const auto& [k, v] : pay) st["payRatio"][k] = v.first / v.second;
            st["overBudgetMax"] = over;
            st["shortSeatsMax"] = shortSeats;
            st["pool"] = pool / n;
            for (const char* r : {"Head coach", "Offensive coordinator", "Position coach"}) {
                const std::string o = std::string("openings:") + r, q = std::string("poolPerOpening:") + r;
                st["poolPerOpening"][r] = counts[o] > 0 ? counts[q] / std::max(1.0, static_cast<double>(n)) : -1.0;
            }
        }
        out["staff"] = st;
    }
    // #16 your career: per-year counts and the proposal's soak checks
    {
        Json se = Json::object();
        std::map<int, std::map<std::string, double>> bySeason;
        double n = 0, moved = 0, carried = 0;
        std::set<int> soaked;
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) {
            const Json& v = it.value();
            if (!v.contains("seatCounts")) continue;
            ++n;
            soaked.insert(std::atoi(it.key().c_str()));
            moved += v.value("seatMoved", 0.0);
            carried += v.value("seatCarried", 0.0);
        }
        // the counts themselves straight from the store (a search can finish after the season's snapshot); the
        // proxy's and the rehires' are keyed by the season of the firing (later seasons add to them)
        for (const auto& [season, m] : w.seatSoak) {
            if (!soaked.count(season)) continue;
            for (const auto& [k, v] : m) {
                const bool byFiring = k == "proxyFired" || k == "proxyInterviewed" || k == "proxyHired" || k == "proxyFailed" || k == "firedRehired" || k == "proxyHiredCycles";
                bySeason[season][byFiring ? "byFiring:" + k : k] = v;
            }
        }
        if (n > 0) {
            std::map<std::string, double> sum;
            for (const auto& [season, m] : bySeason)
                for (const auto& [k, v] : m) sum[k] += v;
            for (const auto& [k, v] : sum)
                if (k.rfind("byFiring:", 0) != 0) se["perYear"][k] = v / n;
            se["seasons"] = n;
            auto get = [&](const char* k) { return sum.count(k) ? sum.at(k) : 0.0; };
            se["warnedPct"] = get("firings") > 0 ? 100.0 * get("firingsWarned") / get("firings") : 100.0;
            se["retreadPct"] = get("seatHires") > 0 ? 100.0 * get("retreads") / get("seatHires") : -1.0;
            se["promotedPct"] = get("seatHires") > 0 ? 100.0 * get("promoted") / get("seatHires") : -1.0;
            se["tenure"] = get("termsEnded") > 0 ? get("tenureSum") / get("termsEnded") : -1.0;
            double pc = 0;
            for (const auto& [season, m] : bySeason) pc = std::max(pc, m.count("pastCombine") ? m.at("pastCombine") : 0.0);
            se["pastCombineMax"] = pc;
            // fired GMs rehired within two cycles: firings old enough to have had two cycles
            int last = -1;
            for (const auto& [season, m] : bySeason) last = std::max(last, season);
            double fired = 0, rehired = 0, pf = 0, pi = 0, ph = 0, pfail = 0;
            for (const auto& [season, m] : bySeason) {
                auto g = [&](const std::string& k) { return m.count(k) ? m.at(k) : 0.0; };
                if (season <= last - 2) { fired += g("gmFired"); rehired += g("byFiring:firedRehired"); }
                if (season <= last - 2) { pf += g("byFiring:proxyFired"); pi += g("byFiring:proxyInterviewed"); ph += g("byFiring:proxyHired"); pfail += g("byFiring:proxyFailed"); }
            }
            se["rehiredPct"] = fired > 0 ? 100.0 * rehired / fired : -1.0;
            se["proxyEpisodes"] = pf;
            se["proxyInterviewedPct"] = pf > 0 ? 100.0 * pi / pf : -1.0;
            se["proxyHiredPct"] = pf > 0 ? 100.0 * ph / pf : -1.0;
            se["carriedPct"] = moved > 0 ? 100.0 * carried / moved : -1.0;
        }
        out["seat"] = se;
    }
    // #71: every person's quick card builds (and a full page for an even sample of them); every retired player keeps
    // a page (archived, or the coach he became)
    {
        const auto ids = people_ids(w);
        const std::string me = w.userTeam.empty() ? w.L.teams.front().id : w.userTeam;
        int cards = 0, pages = 0, sampled = 0;
        const std::size_t step = std::max<std::size_t>(1, ids.size() / 60);
        for (std::size_t i = 0; i < ids.size(); ++i) {
            const OJson c = quick_card(w, ids[i], me);
            cards += !c.empty() && !c.value("name", std::string()).empty();
            if (i % step == 0) {
                ++sampled;
                const OJson pg = person_page(w, ids[i], me);
                pages += !pg.empty() && pg.at("tabs").size() >= 4;
            }
        }
        int retired = 0, kept = 0;
        for (const auto& r : w.retirements) {
            ++retired;
            kept += !person_kind(w, r.playerId).empty();
        }
        out["people"] = {{"people", static_cast<int>(ids.size())}, {"cardsPct", ids.empty() ? -1.0 : 100.0 * cards / static_cast<double>(ids.size())},
                         {"pagesPct", sampled ? 100.0 * pages / sampled : -1.0}, {"retiredKeptPct", retired ? 100.0 * kept / retired : -1.0}, {"archived", static_cast<int>(w.retiredPeople.size())}};
    }
    out["reportDPlayedPct"] = pct("reportDPlayed", "reportD");
    out["reportOutPlayed"] = sum("reportOutPlayed");
    out["reportPoorOffPct"] = pct("reportPoorOff", "reportPoor");
    out["reportGoodOffPct"] = pct("reportGoodOff", "reportGood");
    out["movesWithReasonPct"] = sum("moves") > 0 ? 100.0 * sum("movesWithReason") / sum("moves") : -1.0;
    out["inSeasonAddsPerTeam"] = sum("inSeasonAdds") / seasons / std::max<std::size_t>(1, w.L.teams.size());
    out["lowProfileHeadlines"] = sum("lowProfileHeadlines");
    out["doubleFillsPerSeason"] = sum("doubleFills") / seasons;
    // headlines a week in season (mean of the weeks that had games)
    {
        double total = 0;
        int weeks = 0;
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it)
            if (it.value().contains("headlinesByWeek"))
                for (auto h = it.value().at("headlinesByWeek").begin(); h != it.value().at("headlinesByWeek").end(); ++h) { total += h.value().get<double>(); ++weeks; }
        out["headlinesPerWeek"] = weeks ? total / weeks : -1.0;
    }
    // philosophy fifths: FA spend share of room by the spend scale; trades a season by the aggressive scale
    {
        std::vector<std::pair<int, double>> trades;
        // the spend share is each fifth's total spend over its total room (tuning, 2026-11-21: a mean of each team's
        // share blew up when a spender began free agency with almost no room)
        std::vector<std::array<double, 3>> spend; // spend scale, spent, room
        for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) {
            const Json& s = it.value();
            if (s.contains("faRoom"))
                for (auto r = s.at("faRoom").begin(); r != s.at("faRoom").end(); ++r) {
                    const double spent = s.contains("faSpent") ? s.at("faSpent").value(r.key(), 0.0) : 0.0;
                    spend.push_back({static_cast<double>(s.at("faSpender").value(r.key(), 10)), spent, r.value().get<double>()});
                }
        }
        Json spendFifths = Json::array();
        if (spend.size() >= 5) {
            std::stable_sort(spend.begin(), spend.end(), [](const auto& a, const auto& b) { return a[0] < b[0]; });
            for (int f = 0; f < 5; ++f) {
                const std::size_t a = spend.size() * f / 5, b = spend.size() * (f + 1) / 5;
                double sp = 0, room = 0;
                for (std::size_t i = a; i < b; ++i) { sp += spend[i][1]; room += spend[i][2]; }
                spendFifths.push_back(100.0 * sp / std::max(1.0, room));
            }
        }
        auto fifths = [](std::vector<std::pair<int, double>> v) {
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
            Json j = Json::array();
            if (v.size() < 5) return j;
            for (int f = 0; f < 5; ++f) {
                const std::size_t a = v.size() * f / 5, b = v.size() * (f + 1) / 5;
                double m = 0;
                for (std::size_t i = a; i < b; ++i) m += v[i].second;
                j.push_back(m / std::max<std::size_t>(1, b - a));
            }
            return j;
        };
        out["faSpendPctByFifth"] = spendFifths;
        for (const auto& t : w.L.teams) {
            double n = 0;
            for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it)
                if (it.value().contains("tradesByTeam")) n += it.value().at("tradesByTeam").value(t.id, 0.0);
            trades.push_back({w.teams.at(t.id).philosophy.get("aggressive"), n / seasons});
        }
        out["tradesByAggressiveFifth"] = fifths(trades);
    }
    return out;
}

} // namespace fmgmt
