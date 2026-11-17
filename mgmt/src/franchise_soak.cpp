#include "footballmgmt/franchise_soak.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"

namespace fmgmt {

namespace {

double mean(const std::vector<double>& v)
{
    if (v.empty()) return 0;
    double s = 0;
    for (double x : v) s += x;
    return s / static_cast<double>(v.size());
}

double median(std::vector<double> v)
{
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end());
    const std::size_t n = v.size();
    return n % 2 ? v[n / 2] : (v[n / 2 - 1] + v[n / 2]) / 2.0;
}

double r2(double x) { return std::round(x * 100.0) / 100.0; }

int career_seasons(const PlayerFile& f)
{
    int n = 0;
    for (const auto& l : f.seasons) n += l.gamesActive > 0;
    return n;
}

} // namespace

void record_retirement(World& w, const Player& p)
{
    const PlayerFile& f = w.file(p.id);
    RetirementRecord r;
    r.season = w.year.season;
    r.age = p.age;
    r.careerSeasons = career_seasons(f);
    r.peakAge = f.peakAge;
    r.peakOverall = f.peakOverall;
    r.overall = p.overall;
    r.playerId = p.id;
    r.group = p.group;
    r.position = p.position;
    w.retirements.push_back(r);
}

void take_season_snapshot(World& w)
{
    const int season = w.year.season;
    const int from = w.lastSnapshotDay; // churn since the last snapshot
    w.lastSnapshotDay = w.today;
    Json s;
    s["season"] = season;
    s["date"] = iso_date(w.today);

    // peaks: every player's best overall at a snapshot, and the age he first appeared at
    for (const auto& p : w.st.players) {
        if (p.status == Status::DraftProspect) continue;
        PlayerFile& f = w.file(p.id);
        if (f.firstSeenAge == 0) f.firstSeenAge = p.age;
        if (p.overall > f.peakOverall) { f.peakOverall = p.overall; f.peakAge = p.age; }
    }

    // ages on the 53-man rosters
    std::vector<double> ages, starters, overalls;
    std::map<std::string, std::vector<double>> byGroup, byRole;
    int n30 = 0, n33 = 0, n35 = 0, n40 = 0, oldest = 0, rookies = 0, n90 = 0;
    for (const auto& t : w.L.teams)
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            ages.push_back(p->age);
            overalls.push_back(p->overall);
            byGroup[p->group].push_back(p->age);
            if (p->group == "ST") byRole[p->position].push_back(p->age);
            n30 += p->age >= 30;
            n33 += p->age >= 33;
            n35 += p->age >= 35;
            n40 += p->age >= 40;
            oldest = std::max(oldest, p->age);
            rookies += p->yearsPro == 0;
            n90 += p->overall >= 90;
        }
    std::set<std::string> starterIds;
    for (const auto& [id, tf] : w.teams)
        for (const char* pk : {"base_off", "base_def"})
            if (auto it = tf.depth.chart.find(pk); it != tf.depth.chart.end())
                for (const auto& [slot, list] : it->second)
                    if (!list.empty()) starterIds.insert(list.front());
    for (const auto& id : starterIds)
        if (const Player* p = w.player(id)) starters.push_back(p->age);
    const double nAct = std::max<double>(1.0, static_cast<double>(ages.size()));
    const double teams = static_cast<double>(w.L.teams.size());
    Json age;
    age["mean"] = r2(mean(ages));
    age["startersMean"] = r2(mean(starters));
    age["share30"] = r2(n30 / nAct * 100.0);
    age["share33"] = r2(n33 / nAct * 100.0);
    age["share35"] = r2(n35 / nAct * 100.0);
    age["n40"] = n40;
    age["oldest"] = oldest;
    age["rookiesPerTeam"] = r2(rookies / teams);
    Json g = Json::object();
    for (const auto& grp : w.pd.groupOrder) g[grp] = r2(mean(byGroup[grp]));
    for (const auto& [role, v] : byRole) g[role] = r2(mean(v));
    age["byGroup"] = g;
    s["age"] = age;
    s["active"] = static_cast<int>(ages.size());
    s["meanOverall"] = r2(mean(overalls));
    s["n90"] = n90;

    // rosters and cap
    int shortTeams = 0, overCap = 0;
    std::vector<double> capUse, deadShare;
    double dead = 0;
    const int cs = cap_season(w);
    for (const auto& t : w.L.teams) {
        shortTeams += static_cast<int>(w.on_team(t.id, Status::Roster).size()) < w.rules.roster.rosterSize;
        const Money lim = cap_limit(w, t.id, cs);
        const Money used = team_cap_used(w, t.id, cs);
        const Money d = w.teams.at(t.id).cap.dead_in(cs);
        overCap += used > lim;
        if (lim > 0) {
            capUse.push_back(static_cast<double>(used) / static_cast<double>(lim) * 100.0);
            deadShare.push_back(static_cast<double>(d) / static_cast<double>(lim) * 100.0);
        }
        dead += static_cast<double>(d);
    }
    Json cap;
    cap["usePctMean"] = r2(mean(capUse));
    cap["usePctMin"] = capUse.empty() ? 0.0 : r2(*std::min_element(capUse.begin(), capUse.end()));
    cap["usePctMax"] = capUse.empty() ? 0.0 : r2(*std::max_element(capUse.begin(), capUse.end()));
    cap["overCap"] = overCap;
    cap["deadPctMean"] = r2(mean(deadShare));
    cap["deadPctMax"] = deadShare.empty() ? 0.0 : r2(*std::max_element(deadShare.begin(), deadShare.end()));
    cap["deadTotalM"] = r2(dead / 1e6);
    s["cap"] = cap;
    s["shortTeams"] = shortTeams;

    // churn since the last snapshot
    std::map<std::string, int> kinds;
    for (const auto& t : w.log)
        if (t.day > from) kinds[t.kind]++;
    Json churn;
    for (const char* k : {"sign", "release", "waive", "claim", "extension", "restructure", "holdout", "hold_in", "injury", "position_change",
                          "retire", "tag", "tender"})
        churn[k] = kinds[k];
    int trades = 0;
    for (const auto& t : w.trades) trades += t.day > from;
    churn["trades"] = trades;
    churn["transactions"] = [&] { int n = 0; for (const auto& t : w.log) n += t.day > from; return n; }();
    s["churn"] = churn;

    // free-agent prices by position since the last snapshot (APY as % of the cap; top 5 mean and median)
    std::map<std::string, std::vector<double>> fa;
    const double capNow = static_cast<double>(league_cap(w, cs));
    for (const auto& f : w.faLog)
        if (f.day > from)
            if (const Player* p = w.player(f.playerId)) fa[p->group == "ST" ? p->position : p->group].push_back(static_cast<double>(f.apy) / capNow * 100.0);
    Json faj = Json::object();
    for (auto& [k, v] : fa) {
        std::sort(v.rbegin(), v.rend());
        std::vector<double> top(v.begin(), v.begin() + static_cast<long>(std::min<std::size_t>(5, v.size())));
        faj[k] = {{"n", v.size()}, {"top5Pct", r2(mean(top))}, {"medianPct", r2(median(v))}};
    }
    s["faPrices"] = faj;

    // retirements since the last snapshot
    std::vector<double> retAge, career;
    for (const auto& r : w.retirements)
        if (r.season == season && r.careerSeasons > 0) { retAge.push_back(r.age); career.push_back(r.careerSeasons); }
    s["retired"] = {{"n", retAge.size()}, {"medianAge", r2(median(retAge))}, {"medianCareer", r2(median(career))}, {"meanCareer", r2(mean(career))}};
    // talent flow since the last snapshot (MG24T): the change in total rostered overall split into the
    // players who stayed (their development parts and everything else: injuries, in-season changes) and
    // the players who came in and went out; per rostered player, so the parts add up to the mean's change
    {
        std::map<std::string, int> now;
        for (const auto& t : w.L.teams)
            for (const Player* p : w.on_team(t.id, Status::Roster)) now[p->id] = p->overall;
        Json flow;
        if (!w.lastSnapRoster.empty()) {
            double stayDelta = 0, inRookie = 0, inOther = 0, outRetired = 0, outOther = 0;
            int nStay = 0, nInRookie = 0, nInOther = 0, nOutRetired = 0, nOutOther = 0;
            std::array<double, 5> parts{};
            std::set<std::string> retiredNow;
            for (const auto& r : w.retirements)
                if (r.season == season) retiredNow.insert(r.playerId);
            for (const auto& [id, ovr] : now) {
                auto prev = w.lastSnapRoster.find(id);
                if (prev != w.lastSnapRoster.end()) {
                    stayDelta += ovr - prev->second;
                    ++nStay;
                    if (auto dp = w.devParts.find(id); dp != w.devParts.end())
                        for (std::size_t k = 0; k < 5; ++k) parts[k] += dp->second[k];
                } else {
                    const Player* p = w.player(id);
                    if (p && p->yearsPro == 0) { inRookie += ovr; ++nInRookie; }
                    else { inOther += ovr; ++nInOther; }
                }
            }
            for (const auto& [id, ovr] : w.lastSnapRoster)
                if (!now.count(id)) {
                    if (retiredNow.count(id)) { outRetired += ovr; ++nOutRetired; }
                    else { outOther += ovr; ++nOutOther; }
                }
            double prevSum = 0, nowSum = 0;
            for (const auto& [id, o] : w.lastSnapRoster) prevSum += o;
            for (const auto& [id, o] : now) nowSum += o;
            const double N = std::max<double>(1.0, static_cast<double>(now.size()));
            const double devSum = parts[0] + parts[1] + parts[2] - parts[3] - parts[4];
            flow["meanChange"] = r2(nowSum / N - prevSum / std::max<double>(1.0, static_cast<double>(w.lastSnapRoster.size())));
            flow["perPlayer"] = {{"natural", r2(parts[0] / N)}, {"invested", r2(parts[1] / N)}, {"softCeiling", r2(parts[2] / N)},
                                 {"decline", r2(-parts[3] / N)}, {"cliff", r2(-parts[4] / N)}, {"stayersOther", r2((stayDelta - devSum) / N)},
                                 {"rookiesIn", r2(inRookie / N)}, {"othersIn", r2(inOther / N)}, {"retiredOut", r2(-outRetired / N)}, {"othersOut", r2(-outOther / N)},
                                 {"sizeEffect", r2(prevSum / N - prevSum / std::max<double>(1.0, static_cast<double>(w.lastSnapRoster.size())))}};
            flow["counts"] = {{"stayed", nStay}, {"rookiesIn", nInRookie}, {"othersIn", nInOther}, {"retiredOut", nOutRetired}, {"othersOut", nOutOther}};
            flow["means"] = {{"rookiesIn", r2(nInRookie ? inRookie / nInRookie : 0)}, {"othersIn", r2(nInOther ? inOther / nInOther : 0)},
                             {"retiredOut", r2(nOutRetired ? outRetired / nOutRetired : 0)}, {"othersOut", r2(nOutOther ? outOther / nOutOther : 0)},
                             {"stayersChange", r2(nStay ? stayDelta / nStay : 0)}};
        }
        // the soft ceiling's overshoot now: rostered players above their potential
        int over = 0;
        double overBy = 0;
        for (const auto& [id, ovr] : now)
            if (const Player* p = w.player(id); p && ovr > p->potential(w.pd)) { ++over; overBy += ovr - p->potential(w.pd); }
        flow["abovePotential"] = {{"n", over}, {"meanBy", r2(over ? overBy / over : 0)}};
        s["talentFlow"] = flow;
        w.lastSnapRoster = now;
        w.devParts.clear();
    }
    w.seasonSnapshots.push_back(s);
}

std::vector<SoakCheck> franchise_sanity(const World& w, int window)
{
    std::vector<SoakCheck> out;
    std::vector<const Json*> snaps;
    for (const auto& s : w.seasonSnapshots) snaps.push_back(&s);
    if (window > 0 && static_cast<int>(snaps.size()) > window) snaps.erase(snaps.begin(), snaps.end() - window);
    if (snaps.empty()) return out;
    auto avg = [&](auto get) {
        std::vector<double> v;
        for (const Json* s : snaps) v.push_back(get(*s));
        return mean(v);
    };
    auto add = [&](const std::string& group, const std::string& check, double value, double okMin, double okMax, double failMin = -1e18, double failMax = 1e18) {
        SoakCheck c;
        c.group = group;
        c.check = check;
        c.value = r2(value);
        c.okMin = okMin;
        c.okMax = okMax;
        c.failMin = failMin;
        c.failMax = failMax;
        char t[96];
        std::snprintf(t, sizeof t, "%g-%g", okMin, okMax);
        c.target = t;
        c.verdict = value < failMin || value > failMax ? "FAIL" : value < okMin || value > okMax ? "watch" : "ok";
        out.push_back(c);
    };
    const auto A = [](const Json& s, const char* k) { return s.at("age").at(k).get<double>(); };
    // ages (position-aging.md section 3)
    add("ages", "League mean age", avg([&](const Json& s) { return A(s, "mean"); }), 26.2, 26.9, -1e18, 27.3);
    add("ages", "Starters' mean age", avg([&](const Json& s) { return A(s, "startersMean"); }), 26.8, 27.6);
    add("ages", "Share aged 30+ (%)", avg([&](const Json& s) { return A(s, "share30"); }), 14, 19, -1e18, 24);
    add("ages", "Share aged 33+ (%)", avg([&](const Json& s) { return A(s, "share33"); }), 3, 6);
    add("ages", "Share aged 35+ (%)", avg([&](const Json& s) { return A(s, "share35"); }), 1, 2.5);
    add("ages", "Oldest active", avg([&](const Json& s) { return A(s, "oldest"); }), 40, 43);
    add("ages", "Players aged 40+", avg([&](const Json& s) { return A(s, "n40"); }), 1, 4);
    add("ages", "RB mean age", avg([&](const Json& s) { return s.at("age").at("byGroup").at("RB").get<double>(); }), 25, 25.8);
    add("ages", "LS mean age", avg([&](const Json& s) { return s.at("age").at("byGroup").value("LS", 0.0); }), 30, 31.5);
    add("ages", "Rookies and first-year players per team", avg([&](const Json& s) { return A(s, "rookiesPerTeam"); }), 7, 11);
    // careers and retirements (everyone who played, retired after the warm-up)
    const int firstSeason = snaps.front()->at("season").get<int>();
    std::vector<double> retAge, career;
    for (const auto& r : w.retirements)
        if (r.season >= firstSeason && r.careerSeasons > 0) { retAge.push_back(r.age); career.push_back(r.careerSeasons); }
    add("careers", "Median retirement age", median(retAge), 27, 29, -1e18, 30.5);
    add("careers", "Median career (seasons)", median(career), 3, 5, -1e18, 6);
    add("careers", "Mean career (seasons)", mean(career), 4.5, 6);
    // overall peak age by group: players first seen at 23 or younger who are now 31+ or retired
    std::map<std::string, std::pair<double, double>> peakTarget{{"QB", {30, 32}}, {"RB", {25, 26}}, {"WR", {26, 27}}, {"TE", {27, 29}}, {"OL", {27, 29}},
                                                                 {"DL", {27, 29}}, {"Edge", {26, 28}}, {"LB", {25, 27}}, {"CB", {26, 27}}, {"S", {27, 28}}};
    std::map<std::string, std::vector<double>> peaks;
    for (const auto& r : w.retirements) {
        const auto it = w.files.find(r.playerId);
        if (it != w.files.end() && it->second.firstSeenAge > 0 && it->second.firstSeenAge <= 23 && r.peakAge > 0) peaks[r.group].push_back(r.peakAge);
    }
    for (const auto& p : w.st.players) {
        const auto it = w.files.find(p.id);
        if (it != w.files.end() && it->second.firstSeenAge > 0 && it->second.firstSeenAge <= 23 && p.age >= 31 && it->second.peakAge > 0) peaks[p.group].push_back(it->second.peakAge);
    }
    for (const auto& [grp, t] : peakTarget)
        if (peaks[grp].size() >= 5) add("peaks", grp + " median overall peak age (n=" + std::to_string(peaks[grp].size()) + ")", median(peaks[grp]), t.first, t.second);
    // rosters, cap and churn (HANDOFF section 9 / Topic 3)
    add("rosters", "Teams short of 53 at week 1", avg([](const Json& s) { return s.at("shortTeams").get<double>(); }), 0, 1, -1e18, 4);
    add("cap", "Teams over the cap at week 1", avg([](const Json& s) { return s.at("cap").at("overCap").get<double>(); }), 0, 0, -1e18, 0.5);
    add("cap", "Mean cap use at week 1 (%)", avg([](const Json& s) { return s.at("cap").at("usePctMean").get<double>(); }), 88, 99);
    add("cap", "Mean dead money (% of cap)", avg([](const Json& s) { return s.at("cap").at("deadPctMean").get<double>(); }), 3, 12, -1e18, 25);
    add("churn", "Trades a year", avg([](const Json& s) { return s.at("churn").at("trades").get<double>(); }), 15, 60);
    add("churn", "Free-agent signings a year", avg([](const Json& s) { return s.at("churn").at("sign").get<double>(); }), 300, 1200, -1e18, 3000);
    add("churn", "Holdouts and hold-ins a year", avg([](const Json& s) { return s.at("churn").at("holdout").get<double>() + s.at("churn").at("hold_in").get<double>(); }), 1, 8);
    add("health", "Mean overall of rostered players", avg([](const Json& s) { return s.at("meanOverall").get<double>(); }), 60, 72);
    add("health", "Rostered players rated 90+", avg([](const Json& s) { return s.at("n90").get<double>(); }), 20, 80);
    // equilibrium: the trend over the window (least-squares slope a season)
    auto slope = [&](auto get) {
        const double n = static_cast<double>(snaps.size());
        if (n < 3) return 0.0;
        double sx = 0, sy = 0, sxx = 0, sxy = 0;
        for (std::size_t i = 0; i < snaps.size(); ++i) {
            const double x = static_cast<double>(i), y = get(*snaps[i]);
            sx += x; sy += y; sxx += x * x; sxy += x * y;
        }
        return (n * sxy - sx * sy) / std::max(1e-9, n * sxx - sx * sx);
    };
    add("trend", "Mean age change a season", slope([&](const Json& s) { return A(s, "mean"); }), -0.1, 0.1, -0.3, 0.3);
    add("trend", "Share 33+ change a season (points)", slope([&](const Json& s) { return A(s, "share33"); }), -0.4, 0.4);
    add("trend", "Mean overall change a season", slope([](const Json& s) { return s.at("meanOverall").get<double>(); }), -0.1, 0.1, -0.4, 0.4);
    // invariants: every day legal
    add("invariants", "Days checked with a roster or cap violation", static_cast<double>(w.invariantViolations), 0, 0, -1e18, 0);
    return out;
}

} // namespace fmgmt
