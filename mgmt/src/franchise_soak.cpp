#include "footballmgmt/franchise_soak.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/calendar.h"
#include "footballmgmt/mood.h"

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
    r.careerSeasons = career_seasons(f) + f.priorSeasons;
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
    for (const char* k : {"sign", "release", "waive", "claim", "extension", "core_extension", "restructure", "holdout", "hold_in", "injury", "position_change",
                          "retire", "tag", "tender", "gm_fired", "hc_fired", "owner_meeting", "league_ruling", "trade_request", "conduct_fine"})
        churn[k] = kinds[k];
    int trades = 0, playerTrades = 0, deadline = 0, dumps = 0, pickTrades = 0;
    for (const auto& t : w.trades) {
        if (t.day <= from) continue;
        ++trades;
        if (t.kind == "cap_dump") ++dumps;
        else if (t.kind == "picks") ++pickTrades;
        else { ++playerTrades; deadline += t.kind == "deadline"; }
    }
    for (const auto& t : w.pickTrades) pickTrades += t.day > from;
    churn["trades"] = trades;
    churn["playerTrades"] = playerTrades;
    churn["deadlineDeals"] = deadline;
    churn["capDumps"] = dumps;
    churn["pickTrades"] = pickTrades;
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
    // MG32 / MG33: the business (last closed season's books), morale levels and injuries for the review
    {
        std::vector<double> rev, fill, conf, result, atm;
        for (const auto& t : w.L.teams) {
            const auto& h = w.teams.at(t.id).business.history;
            if (h.empty()) continue;
            const BusinessBooks& k = h.back();
            rev.push_back(k.revenue());
            if (k.capacity > 0) fill.push_back(k.attendance / k.capacity * 100.0);
            conf.push_back(k.confidence);
            result.push_back(k.result());
            atm.push_back(k.atmosphere);
        }
        Json b;
        b["revenueMeanM"] = r2(mean(rev));
        b["revenueMinM"] = rev.empty() ? 0.0 : r2(*std::min_element(rev.begin(), rev.end()));
        b["revenueMaxM"] = rev.empty() ? 0.0 : r2(*std::max_element(rev.begin(), rev.end()));
        b["fillPctMean"] = r2(mean(fill));
        b["fillPctMin"] = fill.empty() ? 0.0 : r2(*std::min_element(fill.begin(), fill.end()));
        b["confidenceMean"] = r2(mean(conf));
        b["confidenceMin"] = conf.empty() ? 0.0 : r2(*std::min_element(conf.begin(), conf.end()));
        b["confidenceMax"] = conf.empty() ? 0.0 : r2(*std::max_element(conf.begin(), conf.end()));
        b["resultMeanM"] = r2(mean(result));
        b["resultMinM"] = result.empty() ? 0.0 : r2(*std::min_element(result.begin(), result.end()));
        b["atmosphereMean"] = r2(mean(atm));
        b["capM"] = r2(static_cast<double>(league_cap(w, season)) / 1e6);
        s["business"] = b;
        Json m = Json::object();
        int n = 0;
        for (const auto& p : w.st.players)
            if (p.status == Status::Roster && !p.teamId.empty()) {
                const Json& lv = morale_level(w, p.id);
                m[lv.value("label", std::string("?"))] = m.value(lv.value("label", std::string("?")), 0) + 1;
                ++n;
            }
        s["morale"] = m;
        s["moraleN"] = n;
    }
    // MG24P: the biggest contract in force per position (APY as % of the cap) against market.json's top share
    {
        std::map<std::string, double> top;
        for (const auto& [id, c] : w.contracts) {
            if (c.kind == "practice_squad" || c.kind == "rookie") continue;
            const Player* p = w.player(id);
            if (!p) continue;
            const std::string k = p->group == "ST" ? p->position : p->group == "OL" ? (p->position == "LT" || p->position == "RT" ? "OT" : "IOL") : p->group;
            top[k] = std::max(top[k], static_cast<double>(c.apy()) / capNow * 100.0);
        }
        Json tj = Json::object();
        for (const auto& [k, v] : top) {
            auto ts = w.market.topShare.find(k);
            tj[k] = {{"topPct", r2(v)}, {"targetPct", ts == w.market.topShare.end() ? 0.0 : r2(ts->second * 100.0)}};
        }
        s["topContracts"] = tj;
    }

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
    if (!w.lastPracticeSummary.is_null()) s["practice"] = w.lastPracticeSummary; // #22 / #32: the season before
    w.seasonSnapshots.push_back(s);
}

Json market_report(const World& w, int lastSeasons)
{
    Json out;
    // league year of a signing day: the season whose year starts on or before it
    auto season_of = [&](int day) {
        const CivilDate c = civil(day);
        return c.month < 3 || (c.month == 3 && c.day < 11) ? c.year - 1 : c.year;
    };
    std::map<int, std::map<std::string, std::vector<const FaSigning*>>> by;
    int maxSeason = 0;
    for (const auto& f : w.faLog) {
        const Player* p = w.player(f.playerId);
        const std::string g = !f.pos.empty() ? f.pos : p ? (p->group == "ST" ? p->position : p->group) : "";
        if (g.empty()) continue;
        const int s = season_of(f.day);
        by[s][g].push_back(&f);
        maxSeason = std::max(maxSeason, s);
    }
    auto stats = [&](std::vector<const FaSigning*> v, int season) {
        const double cap = static_cast<double>(league_cap(w, season));
        std::sort(v.begin(), v.end(), [](const FaSigning* a, const FaSigning* b) { return a->apy > b->apy; });
        std::vector<double> pct;
        for (const auto* f : v) pct.push_back(static_cast<double>(f->apy) / cap * 100.0);
        auto meanTop = [&](std::size_t k) { double s = 0; std::size_t n = std::min(k, pct.size()); for (std::size_t i = 0; i < n; ++i) s += pct[i]; return n ? s / n : 0.0; };
        double ovr = 0, age = 0;
        const std::size_t n5 = std::min<std::size_t>(5, v.size());
        for (std::size_t i = 0; i < n5; ++i) { ovr += v[i]->overall; age += v[i]->age; }
        Json j;
        j["n"] = v.size();
        j["top5Pct"] = r2(meanTop(5));
        j["top10Pct"] = r2(meanTop(10));
        j["medianPct"] = r2(median(pct));
        std::vector<double> sorted = pct;
        std::sort(sorted.begin(), sorted.end());
        j["p90Pct"] = sorted.empty() ? 0.0 : r2(sorted[static_cast<std::size_t>(std::min<double>(sorted.size() - 1, std::floor(0.9 * (sorted.size() - 1))))]);
        j["top5Overall"] = r2(n5 ? ovr / n5 : 0);
        j["top5Age"] = r2(n5 ? age / n5 : 0);
        return j;
    };
    // the market model's value for a player like the top five (overall, age 27), as % of the cap
    auto model = [&](const std::string& g, double overall, int season) {
        Player x;
        x.id = "model";
        const bool st = g == "K" || g == "P" || g == "LS";
        x.group = st ? "ST" : g;
        x.position = st ? g : (w.pd.group(x.group).roles.empty() ? g : w.pd.group(x.group).roles.front());
        x.overall = static_cast<int>(std::lround(overall));
        x.age = 27;
        return r2(static_cast<double>(market_apy(w, x, season)) / static_cast<double>(league_cap(w, season)) * 100.0);
    };
    const int first = maxSeason - lastSeasons + 1;
    Json last = Json::object();
    std::map<std::string, std::vector<const FaSigning*>> pooled;
    for (const auto& [s, groups] : by)
        if (s >= first)
            for (const auto& [g, v] : groups) pooled[g].insert(pooled[g].end(), v.begin(), v.end());
    for (const auto& [g, v] : pooled) {
        Json j = stats(v, maxSeason);
        j["modelTop5Pct"] = model(g, j.at("top5Overall").get<double>(), maxSeason);
        last[g] = j;
    }
    out["seasons"] = {first, maxSeason};
    out["lastSeasons"] = last;
    Json per = Json::object();
    for (const auto& [s, groups] : by) {
        Json ss = Json::object();
        for (const auto& [g, v] : groups) {
            Json j = stats(v, s);
            j["modelTop5Pct"] = model(g, j.at("top5Overall").get<double>(), s);
            ss[g] = j;
        }
        per[std::to_string(s)] = ss;
    }
    out["perSeason"] = per;
    Json stars = Json::object();
    for (const auto& [s, a] : w.starFa) {
        // #185: where the stars who reached free agency went - agreed in the negotiating window, re-signed with
        // their old team, moved, or still unsigned - and how many were 29 or under
        int early = 0, stayed = 0, moved = 0, unsignedN = 0, young = 0;
        if (auto it = w.starFaIds.find(s); it != w.starFaIds.end())
            for (const auto& st : it->second) {
                young += st.age <= 29;
                const FaSigning* first = nullptr;
                for (const auto& g : w.faLog)
                    if (g.playerId == st.id && g.day >= st.day - 3 && (!first || g.day < first->day)) first = &g;
                const auto f = w.files.find(st.id);
                const std::string last = f == w.files.end() ? std::string() : f->second.expiredFrom;
                if (!first) ++unsignedN;
                else if (first->how == "verbal agreement") ++early;
                else if (!last.empty() && first->team == last) ++stayed;
                else ++moved;
            }
        stars[std::to_string(s)] = {{"reachedFa", a[0]}, {"tagged", a[1]}, {"extendedLastYear", a[2]}, {"agreedEarly", early}, {"reSigned", stayed},
                                    {"moved", moved}, {"unsigned", unsignedN}, {"aged29OrUnder", young}};
    }
    out["stars85"] = stars;
    // veterans 30+ in free agency: when they signed, by phase, and their anchors
    Json vets = Json::object();
    for (const auto& v : w.vetFa) {
        const int s = v.season;
        int signedDay = -1;
        for (const auto& t : w.log)
            if (t.playerId == v.playerId && (t.kind == "sign" || t.kind == "udfa") && season_of(t.day) == s) { signedDay = t.day; break; }
        std::string phase = "never";
        if (signedDay >= 0) {
            const LeagueYearDates yd = resolve_year(w.yearData, s, w.rules.leagueAndCap.preseasonGames, w.season.schedule.weeks, 0, w.rules.leagueAndCap.tradeDeadlineWeek);
            const int open = yd.start, camp = yd.day_of("camp"), cut = yd.day_of("cutdown");
            const int wk4 = yd.weekGames.size() >= 4 ? yd.weekGames[3] + 1 : cut + 28;
            phase = signedDay < open + 7 ? "fa_week1" : signedDay < camp ? "fa_rest" : signedDay < cut ? "camp" : signedDay <= (yd.weekGames.empty() ? cut : yd.weekGames[0]) ? "cutdown" : signedDay <= wk4 ? "weeks1_4" : "later";
        }
        Json& sj = vets[std::to_string(s)];
        if (sj.is_null()) sj = {{"n", 0}, {"anchored", 0}, {"anchorMeanPct", 0.0}, {"phases", Json::object()}};
        sj["n"] = sj["n"].get<int>() + 1;
        if (v.anchorShare > 0) {
            sj["anchored"] = sj["anchored"].get<int>() + 1;
            sj["anchorMeanPct"] = sj["anchorMeanPct"].get<double>() + v.anchorShare * 100.0;
        }
        sj["phases"][phase] = sj["phases"].value(phase, 0) + 1;
    }
    for (auto it = vets.begin(); it != vets.end(); ++it) it.value()["anchorMeanPct"] = r2(it.value()["anchorMeanPct"].get<double>() / std::max(1, it.value()["anchored"].get<int>()));
    out["veterans30"] = vets;
    return out;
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
    // overall peak age by group: players first seen at 23 or younger who are now 31+ or retired, with a real
    // career (4+ seasons with a game; the development soak counts 6+ seasons): fringe players
    // who wash out after a season or two "peak" at 23-24 and say nothing about how careers age (#181)
    std::map<std::string, std::pair<double, double>> peakTarget{{"QB", {30, 32}}, {"RB", {25, 26}}, {"WR", {26, 27}}, {"TE", {27, 29}}, {"OL", {27, 29}},
                                                                 {"DL", {27, 29}}, {"Edge", {26, 28}}, {"LB", {25, 27}}, {"CB", {26, 27}}, {"S", {27, 28}}};
    constexpr int kPeakMinCareer = 4;
    std::map<std::string, std::vector<double>> peaks;
    for (const auto& r : w.retirements) {
        const auto it = w.files.find(r.playerId);
        if (it != w.files.end() && it->second.firstSeenAge > 0 && it->second.firstSeenAge <= 23 && r.peakAge > 0 && r.careerSeasons >= kPeakMinCareer) peaks[r.group].push_back(r.peakAge);
    }
    for (const auto& p : w.st.players) {
        const auto it = w.files.find(p.id);
        if (it != w.files.end() && it->second.firstSeenAge > 0 && it->second.firstSeenAge <= 23 && p.age >= 31 && it->second.peakAge > 0 &&
            career_seasons(it->second) + it->second.priorSeasons >= kPeakMinCareer)
            peaks[p.group].push_back(it->second.peakAge);
    }
    for (const auto& [grp, t] : peakTarget)
        if (peaks[grp].size() >= 5) add("peaks", grp + " median overall peak age, careers of 4+ seasons (n=" + std::to_string(peaks[grp].size()) + ")", median(peaks[grp]), t.first, t.second);
    // rosters, cap and churn (HANDOFF section 9 / Topic 3)
    add("rosters", "Teams short of 53 at week 1", avg([](const Json& s) { return s.at("shortTeams").get<double>(); }), 0, 1, -1e18, 4);
    add("cap", "Teams over the cap at week 1", avg([](const Json& s) { return s.at("cap").at("overCap").get<double>(); }), 0, 0, -1e18, 0.5);
    add("cap", "Mean cap use at week 1 (%)", avg([](const Json& s) { return s.at("cap").at("usePctMean").get<double>(); }), 88, 99);
    // MG24P: the top contract in force at each position within about 20 % of its target share
    {
        int within = 0, n = 0;
        if (snaps.back()->contains("topContracts"))
            for (auto it = snaps.back()->at("topContracts").begin(); it != snaps.back()->at("topContracts").end(); ++it) {
                const double t = it.value().at("targetPct").get<double>();
                if (t <= 0.5) continue;
                ++n;
                within += std::abs(it.value().at("topPct").get<double>() / t - 1.0) <= 0.2;
            }
        if (n) add("cap", "Positions whose top contract is within 20 % of its share (last season)", static_cast<double>(within) / n * 100.0, 80, 100);
    }
    add("cap", "Mean dead money (% of cap)", avg([](const Json& s) { return s.at("cap").at("deadPctMean").get<double>(); }), 3, 12, -1e18, 25);
    // targets corrected from real data (Rob, trade-patterns.md): player 40-70, draft weekend 25-40, dumps 2-6, all 85-110
    add("churn", "Player trades a year (incl. deadline deals)", avg([](const Json& s) { return s.at("churn").value("playerTrades", 0.0); }), 40, 70);
    add("churn", "Pick trades a year (draft weekend and pick-only)", avg([](const Json& s) { return s.at("churn").value("pickTrades", 0.0); }), 25, 40);
    add("churn", "Cap dumps a year", avg([](const Json& s) { return s.at("churn").value("capDumps", 0.0); }), 2, 6);
    add("churn", "All trades a year", avg([](const Json& s) { return s.at("churn").value("playerTrades", 0.0) + s.at("churn").value("pickTrades", 0.0) + s.at("churn").value("capDumps", 0.0); }), 85, 110);
    add("churn", "Free-agent signings a year", avg([](const Json& s) { return s.at("churn").at("sign").get<double>(); }), 300, 1200, -1e18, 3000);
    add("churn", "Holdouts and hold-ins a year", avg([](const Json& s) { return s.at("churn").at("holdout").get<double>() + s.at("churn").at("hold_in").get<double>(); }), 2, 6);
    // MG31-32: owners and the business (targets: about 5-7 coach / GM changes a year; real revenue spreads ~2x)
    add("owner", "GMs fired a year", avg([](const Json& s) { return s.at("churn").value("gm_fired", 0.0); }), 2, 7, -1e18, 12);
    add("business", "Revenue spread, best / worst team", avg([](const Json& s) { const Json& b = s.value("business", Json::object()); return b.value("revenueMinM", 0.0) > 0 ? b.value("revenueMaxM", 0.0) / b.value("revenueMinM", 1.0) : 1.6; }), 1.3, 2.6, 1.05, 4.0);
    add("business", "Mean home attendance (% of capacity)", avg([](const Json& s) { return s.value("business", Json::object()).value("fillPctMean", 95.0); }), 88, 100, 70, 100.01);
    // #22 / #32: practice and health (the season before each snapshot)
    {
        std::vector<const Json*> ps;
        for (const Json* s : snaps)
            if (s->contains("practice")) ps.push_back(&s->at("practice"));
        auto pavg = [&](const char* k) {
            std::vector<double> v;
            for (const Json* p : ps)
                if (p->contains(k)) v.push_back(p->at(k).get<double>());
            return v.empty() ? 0.0 : mean(v);
        };
        auto wavg = [&](const char* g) {
            std::vector<double> v;
            for (const Json* p : ps)
                if (p->at("peakWear").contains(g)) v.push_back(p->at("peakWear").at(g).get<double>());
            return v.empty() ? 0.0 : mean(v);
        };
        if (!ps.empty()) {
            add("practice", "Padded practices a team a season (AI 12-14)", pavg("paddedMean"), 12, 14, 8, 14.01);
            add("practice", "Practice limits broken a season", pavg("limitBreaks"), 0, 0, -1e18, 0);
            add("practice", "Practice and camp injuries, share of all injuries (%)", pavg("practiceInjuryPct"), 10, 40, -1e18, 50);
            add("practice", "Out of shape at camp, a team", pavg("outOfShapeMean"), 1, 3, 0.2, 6);
            add("practice", "Team-weeks stuck Tired 3+ weeks in a row", pavg("stuckTired"), 0, 0, -1e18, 5);
            add("practice", "Extra work stays, poorest personalities (%)", pavg("extraLowPct"), 15, 45);
            add("practice", "Extra work stays, best personalities (%)", pavg("extraHighPct"), 75, 96);
            add("practice", "Mean weekly practice grade", pavg("meanGrade"), 55, 66, 45, 75);
            add("wear", "RB peak wear, full-time starters", wavg("RB"), 0.65, 0.95);
            add("wear", "OL peak wear, full-time starters", wavg("OL"), 0.5, 0.75);
            add("wear", "WR peak wear, full-time starters", wavg("WR"), 0.3, 0.5);
            add("wear", "QB peak wear, full-time starters", wavg("QB"), 0.25, 0.45);
            // #33 injury types and tiers; #19 joint practices; #28 practice reports
            auto navg = [&](const char* a, const char* b) {
                std::vector<double> v;
                for (const Json* p : ps)
                    if (p->contains(a) && p->at(a).contains(b)) v.push_back(p->at(a).at(b).get<double>());
                return v.empty() ? 0.0 : mean(v);
            };
            add("injuries", "Injuries costing a game, a team a season (game, practice, camp)", pavg("injuriesPerTeam"), 25, 70, 15, 100);
            add("injuries", "Knocks (no game lost), a team a season", pavg("knocksPerTeam"), 15, 60, 5, 100);
            add("injuries", "Major injuries (17+ games), a team a season", navg("injuryTiers", "Major"), 0.3, 2.5, 0, 5);
            add("injuries", "ACL tears, a team a season (research: about 2 or fewer)", pavg("aclPerTeam"), 0.3, 2.0, 0, 3);
            add("injuries", "Hamstrings, share of game-costing injuries (%; the most common)", pavg("hamstringPct"), 10, 25, 5, 35);
            add("joint", "Teams holding joint practices (%; real share about 40-60)", navg("joint", "teamsPct"), 40, 60, 10, 90);
            add("joint", "Joint-practice scuffles a camp, league-wide", navg("joint", "scuffles"), 1, 8, 0, 20);
            add("joint", "Joint-practice brawls a camp, league-wide", navg("joint", "brawls"), 0, 2, -1e18, 6);
            add("reports", "Own-player band at season end: weak reader minus strong (points)", navg("reports", "bandWeak") - navg("reports", "bandStrong"), 0.2, 5, -0.5, 8);
            add("reports", "Shown-grade error: weak reader minus strong", navg("reports", "gradeErrWeak") - navg("reports", "gradeErrStrong"), 0.5, 6, 0, 10);
            add("reports", "Practice-report holders chronically overloaded (150 %+)", navg("reports", "overloadedHolders"), 0, 0, -1e18, 3);
            add("reports", "Weekly notes flagged notable (%)", navg("reports", "notablePct"), 10, 50, 2, 80);
        }
    }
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
