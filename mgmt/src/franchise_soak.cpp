#include "footballmgmt/brand.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/cap_economy.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"
#include "footballmgmt/talks.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/escalation.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/discipline.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/av_soak.h"
#include "footballmgmt/sense_soak.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/likelihood.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/agents.h"
#include "footballmgmt/reports.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/eras.h"
#include "footballmgmt/contract_grades.h"
#include "footballmgmt/hall_of_fame.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/contract_value.h"
#include "footballmgmt/negotiation.h"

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
    r.status = to_string(p.status);
    r.injuryGames = w.file(p.id).injuryGames;
    w.retirements.push_back(r);
}

void record_fog_draft(World& w)
{
    const int year = w.upcoming_draft_year();
    std::vector<const Player*> cls;
    for (const Player* p : current_class(w))
        if (p->classYear == 0 || p->classYear == year) cls.push_back(p);
    Json teams = Json::object();
    double sums[2][3] = {{0, 0, 0}, {0, 0, 0}};
    int counts[2] = {0, 0};
    int strongSeen = 0, strongFound = 0, found = 0, wrong = 0;
    for (const auto& t : w.L.teams) {
        int deep = 0, fund = 0, light = 0, floor = 0;
        for (const Player* p : cls) {
            const double fb = known_pct(w, t.id, *p, TrFootball);
            (fb >= 75 ? deep : fb >= 50 ? fund : fb >= 25 ? light : floor)++;
            const int rank = consensus_rank(w, p->id);
            const int band = rank > 0 && rank <= 32 ? 0 : rank >= 101 && rank <= 260 ? 1 : -1;
            if (band >= 0) {
                for (int k = 0; k < 3; ++k) sums[band][k] += known_pct(w, t.id, *p, k);
                ++counts[band];
            }
            const Known* kn = known_of(w, t.id, p->id);
            for (int i = 0; i < w.fog.note_count(); ++i) {
                const NoteSpec ns = note_spec(w.fog, w.pd, *p, i);
                const bool got = kn && (kn->found >> i & 1ULL);
                if (got) { ++found; wrong += kn->wrong >> i & 1ULL; }
                if (ns.track == TrFootball && ns.hit && ns.from == w.fog.notesStrongAt && fb >= 75) { ++strongSeen; strongFound += got; }
            }
        }
        const TeamFile& tf = w.teams.at(t.id);
        teams[t.id] = {{"deep", deep}, {"fundamental", fund}, {"light", light}, {"floor", floor}, {"interviews", tf.interviewsUsed}, {"visits", tf.visitsUsed}};
    }
    auto m = [&](int b, int k) { return counts[b] ? r2(sums[b][k] / counts[b]) : 0.0; };
    Json r;
    r["classSize"] = static_cast<int>(cls.size());
    r["teams"] = teams;
    r["r1"] = {m(0, 0), m(0, 1), m(0, 2)};
    r["day3"] = {m(1, 0), m(1, 1), m(1, 2)};
    r["strongNotesFoundPct"] = strongSeen ? r2(100.0 * strongFound / strongSeen) : 0.0;
    r["wrongNotesPct"] = found ? r2(100.0 * wrong / found) : 0.0;
    w.fogReports[year]["draft"] = r;
}

void record_fog_week(World& w, const std::string& when)
{
    double exact[4] = {0, 0, 0, 0}, width[4] = {0, 0, 0, 0};
    int n[4] = {0, 0, 0, 0};
    for (const auto& p : w.st.players) {
        // players with a full season on the team (#25's targets; a new arrival opens from your scouts' read + 2)
        if (!on_team(p, p.teamId) || p.status != Status::Roster || p.group == "ST" || p.yearsWithTeam < 1) continue;
        const auto f = w.files.find(p.id);
        const bool read = f != w.files.end() && f->second.bandTeam == p.teamId && f->second.bandWidth >= 0;
        const double h = read ? f->second.bandWidth : band_open_width(w, p.teamId, p);
        const std::size_t y = static_cast<std::size_t>(std::clamp(p.yearsPro, 0, 3));
        exact[y] += read && h <= w.fog.bands.exactAt && f->second.ratingBand.empty();
        width[y] += h;
        ++n[y];
    }
    Json r;
    for (std::size_t y = 0; y < 4; ++y) {
        r["exactPct"].push_back(n[y] ? r2(100.0 * exact[y] / n[y]) : 0.0);
        r["halfWidth"].push_back(n[y] ? r2(width[y] / n[y]) : 0.0);
    }
    double rw = 0;
    int rn = 0;
    for (const auto& p : w.st.players) { // rookies: all new to their team
        if (!on_team(p, p.teamId) || p.status != Status::Roster || p.group == "ST" || p.yearsPro != 0) continue;
        const auto f = w.files.find(p.id);
        rw += f != w.files.end() && f->second.bandTeam == p.teamId && f->second.bandWidth >= 0 ? f->second.bandWidth : band_open_width(w, p.teamId, p);
        ++rn;
    }
    r["rookieHalfWidth"] = rn ? r2(rw / rn) : 0.0;
    if (when == "seasonEnd") { // the GMs' aggressive scale this season (the acquisitions split, Answers)
        Json gm = Json::object();
        for (const auto& t : w.L.teams) gm[t.id] = w.teams.at(t.id).philosophy.get("aggressive");
        r["gmAggressive"] = gm;
    }
    w.fogReports[w.year.season][when] = r;
}

void record_fog_reopen(World& w)
{
    double err = 0, minPot = 99;
    int n = 0;
    for (const auto& p : w.st.players) {
        if (!on_team(p, p.teamId) || p.status != Status::Roster) continue;
        const double pw = potential_width(w.fog, p, std::max(1.0, known_pct(w, p.teamId, p, TrFootball)), true, false);
        minPot = std::min(minPot, pw);
        if (p.prevOverall <= 0 || std::abs(p.overall - p.prevOverall) < 3) continue;
        err += std::abs(believed(w, p.teamId, p).overall - p.overall);
        ++n;
    }
    w.fogReports[w.year.season]["reopen"] = {{"changedBy3", n}, {"meanError", n ? r2(err / n) : 0.0}, {"narrowestPotential", r2(minPot)}};
}

Json acquisition_report(const World& w)
{
    // team-seasons with a recorded GM scale (season end), and the fifths of that scale
    std::vector<int> scale;
    std::set<int> seasons;
    for (const auto& [y, r] : w.fogReports)
        if (r.contains("seasonEnd") && r.at("seasonEnd").contains("gmAggressive")) {
            seasons.insert(y);
            for (const auto& [t, a] : r.at("seasonEnd").at("gmAggressive").items()) scale.push_back(a.get<int>());
        }
    Json out;
    out["seasons"] = static_cast<int>(seasons.size());
    if (seasons.empty() || scale.empty()) return out;
    std::sort(scale.begin(), scale.end());
    auto pct = [&](double q) { return scale[std::min(scale.size() - 1, static_cast<std::size_t>(q * static_cast<double>(scale.size())))]; };
    const int p20 = pct(0.2), p40 = pct(0.4), p60 = pct(0.6), p80 = pct(0.8);
    // group of a GM scale value: 0 bottom fifth (cautious), 1 middle fifth, 2 top fifth (aggressive), -1 none
    auto group = [&](int a) { return a <= p20 ? 0 : a >= p80 ? 2 : a >= p40 && a <= p60 ? 1 : -1; };
    int teamSeasons[3] = {0, 0, 0};
    for (int a : scale)
        if (group(a) >= 0) ++teamSeasons[group(a)];
    struct G { int claims = 0, trades = 0, worse = 0, n = 0; double over = 0; } g[4]; // [3] = everyone
    for (const auto& a : w.acquisitions) {
        if (!seasons.count(a.season)) continue;
        const int k = group(a.aggressive);
        for (int i : {3, k}) {
            if (i < 0) continue;
            (a.kind == "claim" ? g[i].claims : g[i].trades)++;
            ++g[i].n;
            g[i].worse += a.truth < a.read;
            g[i].over += a.read - a.truth;
        }
    }
    int trades = 0; // every trade (player, deadline, cap dumps, picks), as the league's own "All trades a year" counts them
    auto in_seasons = [&](int day) { const CivilDate c = civil(day); return seasons.count(c.month < 3 || (c.month == 3 && c.day < 11) ? c.year - 1 : c.year) > 0; };
    for (const auto& t : w.trades) trades += in_seasons(t.day);
    for (const auto& t : w.pickTrades) trades += in_seasons(t.day);
    const double S = static_cast<double>(seasons.size());
    out["claimsPerSeason"] = r2(g[3].claims / S);
    out["tradesPerSeason"] = r2(trades / S);
    out["playersTradedForPerSeason"] = r2(g[3].trades / S);
    out["worsePct"] = g[3].n ? r2(100.0 * g[3].worse / g[3].n) : 0.0;
    out["meanOverRead"] = g[3].n ? r2(g[3].over / g[3].n) : 0.0;
    out["fifths"] = {{"bottomTo", p20}, {"middle", {p40, p60}}, {"topFrom", p80}};
    const char* names[3] = {"cautious", "middle", "aggressive"};
    for (int i = 0; i < 3; ++i) {
        const double ts = std::max(1, teamSeasons[i]);
        out["byGm"][names[i]] = {{"teamSeasons", teamSeasons[i]}, {"claimsPerTeamSeason", r2(g[i].claims / ts)}, {"tradedForPerTeamSeason", r2(g[i].trades / ts)},
                                 {"acquisitions", g[i].n}, {"worsePct", g[i].n ? r2(100.0 * g[i].worse / g[i].n) : 0.0},
                                 {"meanOverRead", g[i].n ? r2(g[i].over / g[i].n) : 0.0}};
    }
    return out;
}

void record_class_report(World& w, int year)
{
    std::map<std::string, int> roundOf;
    for (const auto& r : w.draftHistory)
        if (r.year == year) roundOf[r.playerId] = r.round;
    std::vector<const Player*> cls;
    for (const auto& id : [&] { std::vector<std::string> v; for (const auto& [i, r] : roundOf) v.push_back(i); return v; }())
        if (const Player* p = w.player(id)) cls.push_back(p);
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == year) cls.push_back(&p);
    auto band = [&](const Player* p) {
        auto it = roundOf.find(p->id);
        if (it == roundOf.end()) return std::string("undrafted");
        return it->second == 1 ? std::string("r1") : it->second <= 3 ? std::string("r2-3") : std::string("r4-7");
    };
    std::map<std::string, std::vector<double>> ov, pot;
    std::map<std::string, std::map<std::string, double>> outcome;
    std::map<std::string, int> n;
    int rare = 0, broken = 0, intl = 0, juniors = 0;
    std::map<int, int> ages;
    for (const Player* p : cls) {
        const std::string b = band(p);
        for (const std::string& k : {b, std::string("all")}) {
            ov[k].push_back(p->overall);
            pot[k].push_back(p->overallPotential);
            ++n[k];
            auto& o = outcome[k];
            o["goodNow"] += p->overallPotential - p->overall <= 6;
            o["goodLater"] += p->room >= 15;
            o["flat"] += p->room <= 3;
            o["lateBloomer"] += p->dials.timing >= 1.4;
            const auto& gd = w.pd.group(p->group);
            const auto ri = gd.roleAges.find(p->position);
            const int baseEnd = (ri != gd.roleAges.end() ? ri->second.colAges : gd.colAges)[ColTechnical][1];
            o["earlyFade"] += p->colAges[ColTechnical].end - baseEnd <= -2;
            o["longShelf"] += p->colAges[ColTechnical].end - baseEnd >= 2;
        }
        bool hasRare = false;
        for (double r : p->ratings) hasRare = hasRare || r >= 95;
        rare += hasRare && p->overall < 75;
        const BodyDef& bd = w.pd.body(p->body.group.empty() ? w.pd.body_group(p->group, p->position) : p->body.group); // #184
        broken += p->body.weightLb < bd.weight.lo - 1 || p->body.weightLb > bd.weight.hi + 1 || p->body.heightIn < bd.height.lo - 0.5 || p->body.heightIn > bd.height.hi + 0.5;
        intl += p->international;
        juniors += p->bg.junior;
        ages[p->bg.draftAge > 0 ? p->bg.draftAge : p->age]++;
    }
    Json r;
    r["year"] = year;
    Json bands = Json::object();
    for (const auto& [k, v] : ov) {
        Json o = Json::object();
        for (const auto& [name, c] : outcome[k]) o[name] = r2(100.0 * c / std::max(1, n[k]));
        bands[k] = {{"n", n[k]}, {"overallMedian", r2(median(v))}, {"potentialMedian", r2(median(pot[k]))}, {"outcomesPct", o}};
    }
    r["bands"] = bands;
    r["rareOnLow"] = rare;
    r["bodyBreaks"] = broken;
    r["internationalPct"] = r2(100.0 * intl / std::max<std::size_t>(1, cls.size()));
    r["juniorsPct"] = r2(100.0 * juniors / std::max<std::size_t>(1, cls.size()));
    Json ag = Json::object();
    for (const auto& [a, c] : ages) ag[std::to_string(a)] = r2(100.0 * c / std::max<std::size_t>(1, cls.size()));
    r["draftAgePct"] = ag;
    if (auto it = w.classStrength.find(year); it != w.classStrength.end()) {
        Json gz = Json::object(), gl = Json::object();
        for (const auto& [g, z] : it->second.groupZ) gz[g] = r2(z);
        for (const auto& [g, l] : it->second.groupLevel) gl[g] = l;
        r["classZ"] = r2(it->second.classZ);
        r["classMean"] = r2(it->second.classMean);
        Json gm = Json::object();
        for (const auto& [g, m] : it->second.groupMean) gm[g] = r2(m);
        r["groupMean"] = gm;
        r["classLabel"] = it->second.classLevel;
        r["groupZ"] = gz;
        r["groupLabel"] = gl;
    }
    w.classReports[year] = r;
}

namespace {

// Per-season progression measures at the week-1 snapshot; also keeps the outlier sets (#2 section 5).
Json progression_snapshot(World& w)
{
    Json s;
    std::map<std::string, int> n, n85, best;
    int total = 0, stars = 0, overPot = 0, owed = 0, reached = 0, olderN = 0;
    std::map<std::string, int> reachN, reachGot;
    double owedPts = 0;
    for (const auto& t : w.L.teams)
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            const std::string g = p->group == "ST" ? p->position : p->group;
            ++n[g];
            ++total;
            if (p->overall >= 85) { ++n85[g]; ++stars; }
            best[g] = std::max(best[g], p->overall);
            overPot += p->overall > p->overallPotential + 3;
            double gap = 0;
            for (std::size_t i = 0; i < p->mark.size(); ++i)
                if (p->mark[i] >= 0) gap += p->mark[i] - p->ratings[i];
            if (gap > 0.05) { ++owed; owedPts += gap; }
            if (p->age >= 27) {
                ++olderN;
                const bool got = p->overall >= p->overallPotential - 2;
                reached += got;
                const std::string rb = p->room < 9 ? "room under 9" : p->room < 16 ? "room 9-15" : "room 16+";
                const std::string tb = p->dials.timing < 0.7 ? "front-loaded" : p->dials.timing > 1.3 ? "back-loaded" : "even";
                for (const std::string& k : {rb, tb}) { reachN[k]++; reachGot[k] += got; }
            }
            const PlayerFile& f = w.files.at(p->id);
            if (p->group != "QB" && p->group != "ST" && p->age >= 34 && p->overall >= 88) w.outliers["eliteMid30s"].insert(p->id);
            if (p->age <= 22 && p->overall >= 85) w.outliers["eliteBy22"].insert(p->id);
            if (f.peakOverall >= 78 && p->age <= 27 && p->overall <= f.peakOverall - 12) w.outliers["earlyCliff"].insert(p->id);
        }
    // early cliff: a starter-level player (peak 75+) whose career ended by 27
    for (const auto& r : w.retirements)
        if (r.age <= 27 && r.peakOverall >= 80) w.outliers["earlyCliff"].insert(r.playerId);
    // bloomers from nowhere: undrafted or a late pick now top-10 at his group
    std::map<std::string, std::vector<std::pair<int, std::string>>> byGroup;
    for (const auto& t : w.L.teams)
        for (const Player* p : w.on_team(t.id, Status::Roster)) byGroup[p->group].push_back({p->overall, p->id});
    for (auto& [g, v] : byGroup) {
        std::sort(v.rbegin(), v.rend());
        for (std::size_t i = 0; i < v.size() && i < 10; ++i) {
            const PlayerFile& f = w.files.at(v[i].second);
            const Player* p = w.player(v[i].second);
            if (p && p->classYear > 0 && g != "ST" && (f.draftRound == 0 || f.draftRound >= 5)) w.outliers["bloomerFromNowhere"].insert(v[i].second); // a class the sim made
        }
    }
    Json share = Json::object(), top = Json::object();
    for (const auto& [g, c] : n) {
        if (stars > 0 && total > 0) share[g] = r2((static_cast<double>(n85[g]) / stars) / (static_cast<double>(c) / total));
        top[g] = best[g];
    }
    s["starShare"] = share;
    s["bestByGroup"] = top;
    s["stars85"] = stars;
    s["abovePotentialPlus3"] = overPot;
    s["owedPlayers"] = owed;
    s["owedMeanPoints"] = r2(owed ? owedPts / owed : 0);
    s["reachedPotentialPct27"] = r2(100.0 * reached / std::max(1, olderN));
    Json rby = Json::object();
    for (const auto& [k, n] : reachN) rby[k] = r2(100.0 * reachGot[k] / std::max(1, n));
    s["reachedPotentialBy"] = rby; // by his room and his growth timing (progression section 12: not too consistent)
    // #33: lasting damage since the last snapshot, by the tier recorded in the log line
    int potLoss = 0;
    Json byTier = Json::object();
    for (auto it = w.log.rbegin(); it != w.log.rend() && it->day >= w.lastSnapshotDay - 365; ++it)
        if (it->kind == "potential_loss") {
            ++potLoss;
            for (const char* tier : {"Serious", "Severe", "Major"})
                if (it->detail.find(std::string("(") + tier + ")") != std::string::npos) byTier[tier] = byTier.value(tier, 0) + 1;
        }
    s["potentialLosses"] = potLoss;
    s["potentialLossesByTier"] = byTier;
    // #3: team knowledge per side, Expert players, teams still learning
    double ko = 0, kd = 0;
    int learning = 0, expert = 0, nk = 0;
    for (const auto& t : w.L.teams) {
        const double o = team_scheme_proficiency(w, t.id, true), d = team_scheme_proficiency(w, t.id, false);
        ko += o;
        kd += d;
        learning += (o < 9) + (d < 9);
        for (const Player* p : w.on_team(t.id, Status::Roster)) {
            if (p->group == "ST") continue;
            const bool off = p->group == "QB" || p->group == "RB" || p->group == "FB" || p->group == "WR" || p->group == "TE" || p->group == "OL";
            expert += effective_scheme(w, p->schemes, team_scheme(w, t.id, off)) >= 17;
            ++nk;
        }
    }
    const double T = std::max<std::size_t>(1, w.L.teams.size());
    s["schemes"] = {{"offenceMean", r2(ko / T)}, {"defenceMean", r2(kd / T)}, {"sidesBelowCompetent", learning}, {"expertPct", r2(100.0 * expert / std::max(1, nk))}};
    Json tr = Json::object();
    for (const auto& [g, v] : w.positionTrend) tr[g] = r2(v);
    s["positionTrend"] = tr;
    Json out = Json::object();
    for (const auto& [k, ids] : w.outliers) out[k] = static_cast<int>(ids.size());
    s["outliersSoFar"] = out;
    // the early cliffs so far, case by case (the watch item): retired by 27, or 12+ under his peak by 27
    if (w.outliers.count("earlyCliff")) {
        Json cases = Json::array();
        for (const auto& id : w.outliers.at("earlyCliff")) {
            Json c = {{"id", id}};
            const auto rr = std::find_if(w.retirements.begin(), w.retirements.end(), [&](const RetirementRecord& r) { return r.playerId == id; });
            if (rr != w.retirements.end())
                c.update({{"path", "retired"}, {"age", rr->age}, {"peak", rr->peakOverall}, {"overall", rr->overall}, {"status", rr->status},
                          {"injuryGames", rr->injuryGames}, {"season", rr->season}, {"group", rr->group}});
            else if (const Player* p = w.player(id))
                c.update({{"path", "dropped"}, {"age", p->age}, {"peak", w.files.at(id).peakOverall}, {"overall", p->overall}, {"status", to_string(p->status)},
                          {"group", p->group}, {"room", p->room}});
            cases.push_back(c);
        }
        s["earlyCliffCases"] = cases;
    }
    return s;
}

} // namespace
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
    int shortTeams = 0, overCap = 0, june1 = 0;
    std::vector<double> capUse, deadShare;
    Json tight = Json::array(); // #40 soak: teams with room under 2 % of the cap (cap hell when three seasons running)
    double dead = 0;
    const int cs = cap_season(w);
    for (const auto& t : w.L.teams) {
        shortTeams += static_cast<int>(w.on_team(t.id, Status::Roster).size()) < w.rules.roster.rosterSize;
        const Money lim = cap_limit(w, t.id, cs);
        const Money used = team_cap_used(w, t.id, cs);
        const Money d = w.teams.at(t.id).cap.dead_in(cs);
        overCap += used > lim;
        if (auto j1 = w.teams.at(t.id).cap.june1Used.find(cs); j1 != w.teams.at(t.id).cap.june1Used.end()) june1 += j1->second;
        if (lim > 0 && static_cast<double>(lim - used) < 0.02 * static_cast<double>(league_cap(w, cs))) tight.push_back(t.id);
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
    cap["june1"] = june1;
    cap["tight"] = tight;
    // #45 soak: top deals signed since the last snapshot (top 5 money a year at the position), their guaranteed share at
    // signing by position value; market resets (a position whose biggest deal was signed since)
    {
        std::map<std::string, std::vector<double>> guar;
        int resets = 0;
        std::set<std::string> keys;
        for (const auto& [id, c] : w.contracts)
            if (const Player* p = w.player(id)) keys.insert(position_key(*p));
        for (const auto& k : keys) {
            const auto& rows = market_table(w, k);
            for (std::size_t i = 0; i < rows.size() && i < 5; ++i) {
                const Contract& c = w.contracts.at(rows[i].playerId);
                if (c.signedDay <= from) continue;
                if (i == 0) ++resets;
                Money total = 0;
                for (const auto& y : c.years)
                    if (!y.isVoid && !y.option) total += y.base + y.rosterBonus + y.workoutBonus;
                for (const auto& b : c.bonuses) total += b.amount;
                if (total <= 0) continue;
                const std::string tier = k == "QB" ? "qb" : (k == "Edge" || k == "OT" || k == "WR" || k == "CB" || k == "DL") ? "premium" : "other";
                guar[tier].push_back(static_cast<double>(guaranteed_at_signing(c)) / static_cast<double>(total) * 100.0);
            }
        }
        Json gs;
        for (const char* t : {"qb", "premium", "other"}) gs[t] = guar[t].empty() ? -1.0 : r2(mean(guar[t]));
        cap["topGuarPct"] = gs;
        cap["resets"] = resets;
        // #45 A4 / A6: deals signed since the last snapshot with a bet (incentive or escalator) or a role term
        int deals = 0, bets = 0, roles = 0;
        for (const auto& [id, c] : w.contracts) {
            if (c.signedDay <= from || (c.kind != "veteran" && c.kind != "extension")) continue;
            ++deals;
            bets += !c.incentives.empty();
            roles += !c.role.empty();
        }
        cap["betPct"] = deals ? r2(100.0 * bets / deals) : 0.0;
        // #40 A8 / A9 / A10: undrafted budgets used, holdouts that ran into the season, no-trade clauses in force
        {
            double used = 0;
            int n = 0;
            if (auto u = w.udfaBudgetUsed.find(cs); u != w.udfaBudgetUsed.end())
                for (const auto& [t, sh] : u->second) { used += sh; ++n; }
            cap["udfaBudgetUsed"] = n ? r2(used / n) : -1.0;
            int into = 0, clauses = 0;
            const int cut = w.year.day_of("cutdown");
            for (const auto& [pid, f] : w.files) into += f.holdoutUntil > cut;
            for (const auto& [cid, c] : w.contracts) clauses += c.noTrade;
            cap["holdoutsIntoSeason"] = into;
            cap["noTradeClauses"] = clauses;
        }
        // #45 A8: what the same free agents ask a very-high-tax team over a no-tax one (mean ratio, those who care count most)
        {
            std::string none, very;
            for (const auto& t : w.L.teams) {
                const std::string& tax = w.L.city_of(t.id).tax;
                if (tax == "none" && none.empty()) none = t.id;
                if (tax == "very_high" && very.empty()) very = t.id;
            }
            double sum = 0;
            int n = 0;
            if (!none.empty() && !very.empty())
                for (const auto& p : w.st.players) {
                    if (p.status != Status::FreeAgent || n >= 60) continue;
                    const Ask a = player_ask(w, p.id, none), b = player_ask(w, p.id, very);
                    if (a.apy > 0) { sum += static_cast<double>(b.apy) / static_cast<double>(a.apy); ++n; }
                }
            cap["taxCostRatio"] = n ? r2(sum / n) : 1.0;
        }
        // #40 pay cuts (Rob 2026-12-05: "a starter at 95 % to stay must not mean I always get a 5 % discount"): every
        // starter whose deal pays, on average over its years left, at or under his market; the most he'd give back (his
        // pay over those years less what he expects to keep, the cut he'd take) as a share of that pay
        {
            const double starterStay = w.negotiationData.at("payCut").at("stay").value("starter", 0.95);
            const int cs = cap_season(w);
            std::vector<double> cuts;
            int some = 0;
            for (const auto& [pid, c] : w.contracts) {
                if (c.kind != "veteran" && c.kind != "extension") continue;
                const Player* p = w.player(pid);
                if (!p || p->teamId != c.teamId || p->status != Status::Roster) continue;
                const KeepView k = expected_keep(w, pid, cs);
                if (k.years == 0 || k.pay <= 0 || k.pay > k.market * k.years) continue;
                if (k.stay < starterStay - 1e-9) continue; // a backup (paid at or under market this season: no overpaid drop)
                const double share = 100.0 * static_cast<double>(k.pay - k.keep) / static_cast<double>(k.pay);
                cuts.push_back(share);
                some += share >= 1.0;
            }
            cap["fairStarters"] = static_cast<double>(cuts.size());
            cap["fairStarterCutPct"] = r2(mean(cuts));
            cap["fairStarterCutMax"] = cuts.empty() ? 0.0 : r2(*std::max_element(cuts.begin(), cuts.end()));
            cap["fairStarterCut1Pct"] = cuts.empty() ? 0.0 : r2(100.0 * some / static_cast<double>(cuts.size()));
        }
        cap["rolePct"] = deals ? r2(100.0 * roles / deals) : 0.0;
    }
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
    for (const char* k : {"sign", "release", "waive", "claim", "extension", "core_extension", "room_extension", "cash_floor", "league_cash_floor", "restructure", "holdout", "hold_in", "injury", "position_change",
                          "retire", "tag", "tender", "gm_fired", "hc_fired", "owner_meeting", "league_ruling", "trade_request", "conduct_fine",
                          "role_broken", "escalator_earned", "incentive_earned", "player_option", "team_option", "verbal_fell_through", "visit", "visit_declined", "poach", "ps_promoted"})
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
    // #62 Part D: draft-day pick trades apart from pick-only deals; blockbusters (a first-round pick or a top-10 player
    // at his group moving) and stars (top 5); trades within a division
    {
        std::map<std::string, int> roundOf;
        for (const auto& pk : w.picks) roundOf[pk.id] = pk.round;
        // ranked at his position (an OT among OTs), kickers, punters and long snappers left out
        auto posOf = [](const Player& p) { return p.group == "OL" ? (p.position == "LT" || p.position == "RT" ? std::string("OT") : std::string("IOL")) : p.group; };
        std::map<std::string, std::vector<int>> byGroup;
        for (const auto& p : w.st.players)
            if (!p.teamId.empty() && p.status == Status::Roster && p.group != "ST") byGroup[posOf(p)].push_back(p.overall);
        for (auto& [g, v] : byGroup) std::sort(v.rbegin(), v.rend());
        auto rankAt = [&](const Player& p) { if (p.group == "ST") return 999; const auto& v = byGroup[posOf(p)]; int r = 1; for (int x : v) r += x > p.overall; return r; };
        int draftDay = 0, blockbusters = 0, stars = 0, division = 0, twoTeam = 0;
        for (const auto& t : w.pickTrades) draftDay += t.day > from;
        for (const auto& t : w.trades) {
            if (t.day <= from || t.kind == "three_team") continue;
            ++twoTeam;
            division += w.L.same_division(t.from, t.to);
            bool big = false, star = false;
            for (const auto* ids : {&t.fromPicks, &t.toPicks})
                for (const auto& id : *ids) big = big || (roundOf.count(id) && roundOf.at(id) == 1);
            for (const auto* ids : {&t.fromPlayers, &t.toPlayers})
                for (const auto& id : *ids)
                    if (const Player* p = w.player(id)) {
                        const int r = rankAt(*p);
                        big = big || r <= 10;
                        star = star || r <= 5;
                    }
            blockbusters += big;
            stars += star;
        }
        churn["draftDayPickTrades"] = draftDay;
        churn["blockbusters"] = blockbusters;
        churn["starsTraded"] = stars;
        churn["divisionTrades"] = division;
        churn["twoTeamTrades"] = twoTeam;
        churn["longShots"] = w.deadlineLongShots;
        churn["longShotSellers"] = w.deadlineLongShotSellers;
    }
    churn["transactions"] = [&] { int n = 0; for (const auto& t : w.log) n += t.day > from; return n; }();
    s["churn"] = churn;

    // #44: GM labels, scheme matches, sliders against where the money went, character-risk picks by GM
    {
        Json gm = Json::object();
        std::map<std::string, int> labelN;
        int balanced = 0, gms = 0;
        for (const auto& t : w.L.teams) {
            const Philosophy& ph = w.teams.at(t.id).philosophy;
            ++gms;
            if (ph.labels.empty()) ++balanced;
            for (const auto& l : ph.labels) ++labelN[l];
        }
        int topLabel = 0;
        for (const auto& [l, n] : labelN) topLabel = std::max(topLabel, n);
        gm["balancedPct"] = gms ? 100.0 * balanced / gms : 0.0;
        gm["topLabelPct"] = gms ? 100.0 * topLabel / gms : 0.0;
        gm["labelKinds"] = labelN.size();
        gm["labelChanges"] = w.gmLabelChanges.empty() ? 0 : w.gmLabelChanges.rbegin()->second; // the latest drift (it runs at the season's end)
        int hires = 0, matches = 0;
        for (const auto& [y, n] : w.hcSchemeHires) hires += n;
        for (const auto& [y, n] : w.hcSchemeMatches) matches += n;
        gm["hcHires"] = hires;
        gm["hcMatches"] = matches;
        // a group's share of its team's cap where the GM's slider is high (+1 or more) against low (-1 or less)
        double hi = 0, lo = 0;
        int nHi = 0, nLo = 0;
        for (const auto& t : w.L.teams) {
            std::map<std::string, double> byGroup;
            double total = 0;
            for (const auto& [id, c] : w.contracts) {
                if (c.teamId != t.id) continue;
                const Player* p = w.player(id);
                if (!p) continue;
                const double hit = static_cast<double>(cap_hit(w, c, cs));
                byGroup[p->group] += hit;
                total += hit;
            }
            if (total <= 0) continue;
            for (const auto& [g, v] : w.teams.at(t.id).philosophy.positionalValue) {
                const double share = byGroup[g] / total;
                if (v >= 1.0) { hi += share; ++nHi; }
                else if (v <= -1.0) { lo += share; ++nLo; }
            }
        }
        // per-group normalisation would be better; as a first read, the mean share where high over where low
        gm["sliderHighShare"] = nHi ? hi / nHi : 0.0;
        gm["sliderLowShare"] = nLo ? lo / nLo : 0.0;
        // character-risk picks (professionalism 7 or less) this draft: by GMs of high (13+) and low (8-) professionalism
        int hiPicks = 0, hiRisk = 0, loPicks = 0, loRisk = 0;
        const int prof = w.pd.trait("professionalism");
        for (const auto& pk : w.picks) {
            if (pk.year != w.year.season || pk.usedOn.empty()) continue;
            const Player* p = w.player(pk.usedOn);
            const std::string gmId = gm_of(w, pk.owner);
            const Staff* g = nullptr;
            for (const auto& st : w.st.staff) if (st.id == gmId) g = &st;
            if (!p || !g || prof < 0) continue;
            const int gp = g->personality[static_cast<std::size_t>(prof)];
            const bool risk = p->personality[static_cast<std::size_t>(prof)] <= 7;
            if (gp >= 13) { ++hiPicks; hiRisk += risk; }
            else if (gp <= 8) { ++loPicks; loRisk += risk; }
        }
        gm["charHiGmPicks"] = hiPicks;
        gm["charHiGmRisk"] = hiRisk;
        gm["charLoGmPicks"] = loPicks;
        gm["charLoGmRisk"] = loRisk;
        for (const auto& [k, v] : w.charDiag) gm["charDiag_" + k] = v; // running totals
        s["gm"] = gm;
    }
    // #72 grades: the signing grades' spread this league year, hindsight against signing for deals that locked, big deals
    // that ended badly, the spread of GM records
    {
        Json gr = Json::object();
        std::map<std::string, int> letters;
        int signed_ = 0, mediaRight = 0, staffRightHi = 0, staffHi = 0, staffRightLo = 0, staffLo = 0, locked = 0, big = 0, bigBad = 0;
        for (const auto& d : w.deals) {
            if (d.kind == "trade" || d.atSigning.size() < 3) continue;
            if (d.day > from) { ++signed_; ++letters[d.atSigning[0].letter.substr(0, 1)]; }
            if (!d.locked || d.final_.empty() || d.seasons.empty()) continue;
            ++locked;
            const int fin = grade_step(w, d.final_);
            mediaRight += std::abs(grade_step(w, d.atSigning[1].letter) - fin) <= 2;
            int biz = 10;
            for (const auto& st : w.st.staff) if (st.id == d.gm) biz = st.ratings[static_cast<std::size_t>(w.sd.rating("cap_management"))];
            const bool right = std::abs(grade_step(w, d.atSigning[0].letter) - fin) <= 2;
            if (biz >= 13) { ++staffHi; staffRightHi += right; } else if (biz <= 8) { ++staffLo; staffRightLo += right; }
            if (d.apyRank <= 10) { ++big; bigBad += fin >= grade_step(w, "C+"); }
        }
        gr["signed"] = signed_;
        for (const char* L : {"A", "B", "C", "D", "F"}) gr[std::string("pct") + L] = signed_ ? 100.0 * letters[L] / signed_ : 0.0;
        gr["locked"] = locked;
        gr["mediaRightPct"] = locked ? 100.0 * mediaRight / locked : 0.0;
        gr["staffRightHiPct"] = staffHi ? 100.0 * staffRightHi / staffHi : 0.0;
        gr["staffRightLoPct"] = staffLo ? 100.0 * staffRightLo / staffLo : 0.0;
        gr["bigBadPct"] = big ? 100.0 * bigBad / big : 0.0;
        std::vector<double> means;
        for (const auto& t : w.L.teams) { const GmRecord r = gm_record(w, gm_of(w, t.id)); if (r.finals >= 10) means.push_back(r.meanFinal); }
        double m = 0, v = 0;
        for (double x : means) m += x;
        if (!means.empty()) m /= static_cast<double>(means.size());
        for (double x : means) v += (x - m) * (x - m);
        gr["gmSpread"] = means.size() > 1 ? std::sqrt(v / static_cast<double>(means.size() - 1)) : 0.0;
        gr["gmWithRecords"] = means.size();
        s["grades"] = gr;
    }
    // #12: Auto starter changes with the incumbent available, per team this season; empty starting slots now
    {
        Json dc = Json::object();
        // (the snapshot is at week 1; changes count in the regular season only, Rob 2026-12-07: last season's, whole)
        double changes = 0;
        if (w.depthAutoChanges.count(w.year.season - 1))
            for (const auto& [t, n] : w.depthAutoChanges.at(w.year.season - 1)) changes += n;
        dc["autoChangesPerTeam"] = changes / std::max<std::size_t>(1, w.L.teams.size());
        int empty = 0;
        for (const auto& t : w.L.teams)
            for (const auto& pk : team_packages(w, t.id)) {
                if (pk.side == "special") continue;
                auto it = w.teams.at(t.id).depth.chart.find(pk.id);
                for (const auto& sl : pk.slots) empty += it == w.teams.at(t.id).depth.chart.end() || !it->second.count(sl.id) || it->second.at(sl.id).empty();
            }
        dc["emptyStartingSlots"] = empty;
        s["depth"] = dc;
    }
    // #42 agents: stars at the big agencies, clients per agent, opening inflation by style, relationships across the
    // league, holdouts by hardline agents, accurate leaks by honesty
    if (!w.agents.empty()) {
        Json ag = Json::object();
        int stars = 0, starsBig = 0;
        std::map<std::string, int> clients;
        for (const auto& [pid, aid] : w.agentOf) {
            const Player* p = w.player(pid);
            if (!p || p->status == Status::Retired) continue;
            ++clients[aid];
            if ((p->status == Status::Roster || p->status == Status::FreeAgent) && p->overall >= 82) {
                ++stars;
                if (const Agent* a = agent_by_id(w, aid); a && !a->agency.empty()) ++starsBig;
            }
        }
        ag["starsBigPct"] = stars ? 100.0 * starsBig / stars : 0.0;
        int mn = 1 << 30, mx = 0, active = 0, total = 0;
        double bigMean = 0, indMean = 0;
        int nb = 0, ni = 0;
        for (const auto& a : w.agents) {
            if (a.retired) continue;
            const int n = clients.count(a.id) ? clients.at(a.id) : 0;
            ++active;
            total += n;
            mn = std::min(mn, n);
            mx = std::max(mx, n);
            if (a.agency.empty()) { indMean += n; ++ni; } else { bigMean += n; ++nb; }
        }
        ag["agents"] = active;
        ag["clientsMin"] = mn;
        ag["clientsMax"] = mx;
        ag["clientsBigMean"] = nb ? bigMean / nb : 0.0;
        ag["clientsIndependentMean"] = ni ? indMean / ni : 0.0;
        for (const char* st : {"quick", "fair", "tough"}) {
            auto it = w.agentInflation.find(st);
            double m = 0;
            if (it != w.agentInflation.end() && !it->second.empty()) { for (double v : it->second) m += v; m /= static_cast<double>(it->second.size()); }
            ag[std::string("inflation_") + st] = 100.0 * m;
        }
        // relationships: each team's GM with every agent who has a client on its roster
        std::map<std::string, int> words;
        int pairs = 0;
        for (const auto& t : w.L.teams) {
            const std::string gm = gm_of(w, t.id);
            std::set<std::string> seen;
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                auto it = w.agentOf.find(p->id);
                if (it == w.agentOf.end() || !seen.insert(it->second).second) continue;
                ++words[relation_word(w, agent_relation_score(w, it->second, gm))];
                ++pairs;
            }
        }
        const double teams = std::max<std::size_t>(1, w.L.teams.size());
        ag["neutralPct"] = pairs ? 100.0 * words["Neutral"] / pairs : 0.0;
        ag["closePerTeam"] = words["Close"] / teams;
        ag["hostilePerTeam"] = words["Hostile"] / teams;
        // holdouts this league year by the agent's kind
        int hold = 0, holdHard = 0;
        for (const auto& t : w.log) {
            if (t.day <= from || (t.kind != "holdout" && t.kind != "hold_in")) continue;
            ++hold;
            holdHard += agent_hardliner(w, t.playerId);
        }
        int hardClients = 0, allClients = 0;
        for (const auto& [pid, aid] : w.agentOf) {
            const Player* p = w.player(pid);
            if (!p || p->status != Status::Roster) continue;
            ++allClients;
            hardClients += agent_hardliner(w, pid);
        }
        ag["holdouts"] = hold;
        ag["holdoutsHardliner"] = holdHard;
        ag["hardlinerClientShare"] = allClients ? static_cast<double>(hardClients) / allClients : 0.0;
        ag["leaks"] = w.agentLeaks;
        ag["leaksAccurate"] = w.agentLeaksAccurate;
        ag["leaksHonest"] = w.agentLeaksHonest;
        ag["leaksHonestAccurate"] = w.agentLeaksHonestAccurate;
        s["agents"] = ag;
    }
    // #65 agency business: this year's first-round picks at agencies, last league year's switches (and how many came
    // before a big contract), agencies running and the biggest one's share, packages, statement deals
    if (!w.agents.empty()) {
        Json ab = Json::object();
        int first = 0, firstBig = 0, active = 0;
        for (const auto& p : w.st.players) {
            if (p.status == Status::Retired || p.status == Status::DraftProspect) continue;
            ++active;
            auto f = w.files.find(p.id);
            if (f == w.files.end() || f->second.draftYear != w.year.season || f->second.draftRound != 1) continue;
            ++first;
            if (const Agent* a = agent_for(w, p.id); a && !a->agency.empty()) ++firstBig;
        }
        ab["firstRound"] = first;
        ab["firstRoundBigPct"] = first ? 100.0 * firstBig / first : -1.0;
        const auto last = w.agencySoak.find(w.year.season - 1);
        auto L = [&](const char* k) { return last == w.agencySoak.end() || !last->second.count(k) ? 0.0 : last->second.at(k); };
        ab["switches"] = L("switches");
        ab["switchPct"] = active ? 100.0 * L("switches") / active : 0.0;
        ab["switchBeforeBigPct"] = L("switches") > 0 ? 100.0 * L("switchesBeforeBig") / L("switches") : -1.0;
        ab["poached"] = L("poached");
        ab["poachAttempts"] = L("poachAttempts");
        ab["recruits"] = L("recruits");
        ab["bundles"] = L("bundles");
        ab["bundlesDiscount"] = L("bundlesDiscount");
        ab["bundlesLeverage"] = L("bundlesLeverage");
        ab["bundlesFollowedThrough"] = L("bundlesFollowedThrough");
        ab["agenciesStarted"] = L("agenciesStarted");
        ab["agenciesFolded"] = L("agenciesFolded");
        ab["agenciesMerged"] = L("agenciesMerged");
        ab["agentsHired"] = L("agentsHired");
        ab["agentsLeft"] = L("agentsLeft");
        std::map<std::string, int> held;
        int clients = 0;
        for (const auto& [pid, aid] : w.agentOf) {
            const Player* p = w.player(pid);
            if (!p || p->status == Status::Retired) continue;
            ++clients;
            if (const Agent* a = agent_by_id(w, aid); a && !a->agency.empty()) ++held[a->agency];
        }
        int running = 0, most = 0;
        for (const auto& g : w.agencies)
            if (!g.folded) { ++running; most = std::max(most, held.count(g.name) ? held.at(g.name) : 0); }
        ab["agencies"] = running;
        ab["biggestSharePct"] = clients ? 100.0 * most / clients : 0.0;
        // statement deals: a switched player's opening inflation over the same style's (running, all seasons)
        double diff = 0, n = 0;
        for (const auto& [style, v] : w.agencyStatementInfl) {
            auto all = w.agentInflation.find(style);
            if (v.empty() || all == w.agentInflation.end() || all->second.empty()) continue;
            double ms = 0, ma = 0;
            for (double x : v) ms += x;
            for (double x : all->second) ma += x;
            diff += (ms / static_cast<double>(v.size()) - ma / static_cast<double>(all->second.size())) * static_cast<double>(v.size());
            n += static_cast<double>(v.size());
        }
        ab["statementTalks"] = n;
        ab["statementOverPts"] = n > 0 ? 100.0 * diff / n : 0.0;
        s["agency"] = ab;
    }
    // #54 Plan mode (running totals)
    s["plan"] = Json{{"checks", w.planChecks}, {"mismatch", w.planCapMismatch}, {"diffMax", w.planCapDiffMax},
                     {"delegated", w.planDelegated}, {"noReason", w.planDelegatedNoReason}, {"overLimit", w.planDelegatedOverLimit},
                     {"compForecast", w.compForecastPicks}, {"compHits", w.compForecastHits}, {"compAwarded", w.compAwarded}};
    // #58 poaching and roster games (running totals)
    s["rosterGames"] = Json{{"offers", w.poachOffersMade}, {"kept", w.poachKept}, {"keptPromoted", w.poachKeptPromoted}, {"keptRaised", w.poachKeptRaised},
                            {"taken", w.poachTaken}, {"stashes", w.stashCount}, {"stashReturned", w.stashReturned}, {"stashLost", w.stashLost},
                            {"stashClaimed", w.stashClaimed}, {"blockClaims", w.blockClaims}, {"blockWasted", w.blockClaimsWasted}, {"cutdownClaims", w.cutdownClaims}, {"cutdownTopNeed", w.cutdownClaimsTopNeed}};
    // #125 GM hot seat (running totals): responses rolled, hot GMs a regular-season day, team-seasons stripped of their
    // first- and second-round picks, and the All in / Hold steady GMs' seasons (deadline buys, top picks held, next
    // season's win share)
    {
        Json h{{"teamDays", w.hotSeatTeamDays}, {"days", w.hotSeatDays}, {"max", w.hotSeatMax}, {"teamSeasons", w.hotSeatTeamSeasons}, {"stripped", w.hotSeatStripped}};
        for (const char* k : {"all_in", "hold_steady", "play_safe", "reset"}) h[std::string("roll_") + k] = w.hotSeatRolls.count(k) ? w.hotSeatRolls.at(k) : 0;
        for (const char* k : {"all_in", "hold_steady"}) {
            double n = 0, buys = 0, picks = 0, nextN = 0, nextSum = 0;
            for (const auto& r : w.hotSeatLog) {
                if (r.response != k) continue;
                ++n;
                buys += r.deadlineBuys;
                picks += r.topPicks;
                if (r.winNext >= 0) { ++nextN; nextSum += r.winNext; }
            }
            const std::string p = k;
            h[p + "_n"] = n;
            h[p + "_buys"] = buys;
            h[p + "_picks"] = picks;
            h[p + "_nextN"] = nextN;
            h[p + "_nextSum"] = nextSum;
        }
        s["hotSeat"] = h;
    }
    // #81 in-season free agents and tryouts (running totals)
    s["faPool"] = Json{{"inSeason", w.inSeasonSignings}, {"tryouts", w.tryoutsRun}, {"tryHurt", w.tryoutsHurt}, {"tryCalm", w.tryoutsCalm},
                       {"weeksHurt", w.tryoutTeamWeeksHurt}, {"weeksCalm", w.tryoutTeamWeeksCalm}, {"rustSignN", w.rustAtSignN}, {"rustSignSum", w.rustAtSignSum},
                       {"rustAfterN", w.rustAfterN}, {"rustAfterSum", w.rustAfterSum}, {"shortSigned", w.shortSigned}, {"shortPromoted", w.shortPromoted},
                       {"shortFromList", w.shortFromList}, {"retired", w.unsignedRetired}, {"retired31", w.unsignedRetired31},
                       {"futures", w.futuresSigned}, {"futuresPool", w.futuresFromPool}, {"futuresTeams", w.futuresTeams}, {"teams", w.L.teams.size()}};
    // roster cover (Rob 2026-12-08; running totals)
    {
        int games = 0, full = 0, thin = 0;
        for (const auto& [n, c] : w.dressed) { games += c; full += n >= 47 ? c : 0; thin += n <= 45 ? c : 0; }
        s["cover"] = Json{{"teamGames", w.coverTeamGames}, {"elevations", w.coverElevations}, {"promoted", w.coverPromoted + w.shortPromoted},
                          {"signed", w.coverSigned + w.shortSigned}, {"released", w.coverReleased}, {"stashed", w.coverStashed},
                          {"restocked", w.psRestocked}, {"campBodies", w.campBodies}, {"campSwaps", w.campSwaps}, {"irPlaced", w.irPlacedInSeason},
                          {"heldWeeks", w.heldWeeks}, {"heldPlayers", w.heldPlayers}, {"dressedGames", games}, {"dressedFull", full},
                          {"dressedThin", thin}, {"teams", w.L.teams.size()}};
    }
    // #107 team discipline (running totals; the register's three rows)
    {
        const DisciplineSoak& k = w.discipline.soak;
        s["discipline"] = Json{{"infractions", k.infractions}, {"lowProf", k.lowProf}, {"benchings", k.benchings}, {"starterBenchings", k.starterBenchings},
                               {"down", k.adjustedDown}, {"up", k.adjustedUp}, {"doubleStandards", k.doubleStandards}, {"teamSeasons", k.teamSeasons},
                               {"followerSeasons", k.followerSeasons}, {"followerBuyIn", k.followerBuyIn}, {"patternSeasons", k.patternSeasons},
                               {"patternBuyIn", k.patternBuyIn}};
    }
    // #80 team direction: the mix now (AI teams), changes and flip-flops (running totals), each team's direction, and
    // the young (25 and under) share of its starters' snaps this season
    {
        Json dj = Json::object();
        Json mix = Json::object();
        Json byTeam = Json::object();
        for (const auto& t : w.L.teams) {
            const std::string& d = w.teams.at(t.id).direction;
            if (t.id != w.userTeam && !d.empty()) mix[d] = mix.value(d, 0) + 1;
            byTeam[t.id] = d;
        }
        dj["mix"] = mix;
        dj["byTeam"] = byTeam;
        dj["changes"] = w.directionChangesMade;
        dj["flips"] = w.directionFlipFlops;
        dj["teams"] = w.L.teams.size();
        dj["day"] = w.today;
        s["direction"] = dj;
    }
    // queue 20 nagging injuries (running totals)
    s["nagging"] = Json{{"minorMod", w.minorModInjuries}, {"rolled", w.nagRolled}, {"extensions", w.nagExtensions}, {"aggravated", w.nagAggravated},
                        {"spellsPlayed", w.nagSpellsPlayed}, {"spellsRested", w.nagSpellsRested}, {"gamesPlayed", w.nagGamesPlayed}, {"gamesRested", w.nagGamesRested},
                        {"startPlayed", w.nagStartPlayed}, {"startRested", w.nagStartRested}, {"minorModSpells", w.minorModSpells}, {"longest", w.longestMinorModSpell}};
    // #5 relationships: fights (running totals); notable ties per player, Hostile pairs per roster and in one social group,
    // agents' ties with front offices (now)
    {
        Json rj = Json::object();
        rj["fights"] = w.practiceFights;
        rj["escalations"] = w.fightEscalations;
        double good = 0, bad = 0, players = 0, hostile = 0, hostileGroup = 0;
        for (const auto& t : w.L.teams)
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                ++players;
                for (const auto& n : notable_ties(w, p->id)) {
                    (n.score > 0 ? good : bad) += 1;
                    if (n.score <= -50 && p->id < n.other)
                        if (const Player* o = w.player(n.other); o && o->teamId == t.id) {
                            ++hostile;
                            const int g = group_of(w, t.id, p->id);
                            hostileGroup += g >= 0 && g == group_of(w, t.id, o->id);
                        }
                }
            }
        double agentAbs = 0, agents = 0;
        for (const auto& [k, tie] : w.ties)
            if (!tie.reasons.empty() || tie.seeded) {
                const auto bar = k.find('|');
                if (w.player(k.substr(0, bar))) continue; // (player ties)
                agentAbs += std::abs(tie.score);
                ++agents;
            }
        rj["goodPerPlayer"] = players ? good / players : 0.0;
        rj["badPerPlayer"] = players ? bad / players : 0.0;
        rj["hostilePerRoster"] = hostile / std::max<std::size_t>(1, w.L.teams.size());
        rj["hostileSameGroup"] = hostileGroup / std::max<std::size_t>(1, w.L.teams.size());
        rj["agentAbs"] = agents ? agentAbs / agents : 0.0;
        rj["teams"] = w.L.teams.size();
        s["relations"] = rj;
    }
    // #87 the room's measures (now; the Room's extremes as running totals from the log)
    {
        Json rm = Json::object();
        double leaders = 0, rookieLeaders = 0, few = 0, ages = 0, agesIn = 0, stars = 0, qbs = 0, vets = 0;
        double hiCont = 0, hiN = 0, loCont = 0, loN = 0, pts = 0, ptsMin = 1e9, ptsMax = -1e9;
        std::map<std::string, double> levels;
        double players = 0;
        for (const auto& t : w.L.teams) {
            int n = 0;
            int startersOld = 0, startersAll = 0;
            const auto& chart = w.teams.at(t.id).depth.chart;
            for (const char* pk : {"base_off", "base_def"})
                if (auto it = chart.find(pk); it != chart.end())
                    for (const auto& [slot, ids] : it->second)
                        if (!ids.empty())
                            if (const Player* q = w.player(ids.front())) { ++startersAll; startersOld += q->yearsWithTeam >= 2; }
            for (const Player* p : w.on_team(t.id, Status::Roster)) {
                ++players;
                levels[morale_level(w, p->id).at("id").get<std::string>()] += 1;
                if (tier_of(w, t.id, p->id) != "leader") continue;
                ++n;
                rookieLeaders += p->yearsPro <= 0;
                ages += 1;
                agesIn += p->age >= 26 && p->age <= 32;
                qbs += p->group == "QB";
                vets += p->yearsWithTeam >= 4;
                const auto st = w.teams.at(t.id).locker.standing;
                stars += st.count(p->id) && p->overall >= 80;
            }
            leaders += n;
            few += n <= 1;
            const double side = 0.5 * (side_chemistry(w, t.id, "offence") + side_chemistry(w, t.id, "defence"));
            const double cont = startersAll ? static_cast<double>(startersOld) / startersAll : 0.0;
            if (cont >= 0.6) { hiCont += side; ++hiN; }
            if (cont <= 0.35) { loCont += side; ++loN; }
            const double p2 = room_strength(w, t.id) * w.placeholder.pointsPerStrength;
            pts += p2;
            ptsMin = std::min(ptsMin, p2);
            ptsMax = std::max(ptsMax, p2);
        }
        const double teams = std::max<double>(1, w.L.teams.size());
        rm["leadersPerTeam"] = leaders / teams;
        rm["rookieLeaders"] = rookieLeaders;
        rm["fewLeadersShare"] = 100.0 * few / teams;
        rm["leaderAges2632"] = ages ? 100.0 * agesIn / ages : 0.0;
        rm["leaderStarsQbVets"] = ages ? 100.0 * std::min(ages, stars + qbs + vets) / ages : 0.0;
        rm["chemHighCont"] = hiN ? hiCont / hiN : -1.0;
        rm["chemLowCont"] = loN ? loCont / loN : -1.0;
        rm["pointsSpread"] = ptsMax - ptsMin;
        for (const char* l : {"happy", "content", "unsettled", "unhappy", "checked_out"}) rm[std::string("level_") + l] = players ? 100.0 * levels[l] / players : 0.0;
        int toxic = 0, electric = 0;
        for (const auto& t : w.log) { toxic += t.kind == "room_toxic"; electric += t.kind == "room_electric"; }
        rm["toxic"] = toxic;
        rm["electric"] = electric;
        s["room"] = rm;
    }
    // #7 promises (running totals by status; credibility now)
    {
        Json pj = Json::object();
        std::map<std::string, double> by;
        double conditional = 0, condMet = 0;
        for (const auto& pr : w.promises) {
            by["made"] += 1;
            by[pr.status] += 1;
            if (!pr.measure.empty()) {
                conditional += pr.resolved || pr.status == "met";
                condMet += pr.status == "met" || pr.status == "kept" || pr.status == "broken_met" || (pr.status == "broken" && pr.metDay >= 0);
            }
        }
        for (const auto& [k, v] : by) pj[k] = v;
        pj["conditional"] = conditional;
        pj["conditionalMet"] = condMet;
        std::vector<double> cred;
        for (const auto& t : w.L.teams) cred.push_back(w.teams.at(t.id).reputation.credibility);
        pj["credMin"] = cred.empty() ? 0.0 : *std::min_element(cred.begin(), cred.end());
        pj["credMax"] = cred.empty() ? 0.0 : *std::max_element(cred.begin(), cred.end());
        s["promises7"] = pj;
    }
    // #88 talks and meetings (running totals: the talk log keeps two seasons, so counts accumulate here)
    {
        Json tj = Json::object();
        for (const auto& t : w.oneOnOnes)
            if (!t.open && t.day > w.soakTalkCursor) {
                w.soakTalks["offered"] += 1;
                w.soakTalks[t.approach] += 1;
                w.soakTalks[t.approach + "_" + t.outcome] += 1;
            }
        int last = w.soakTalkCursor;
        for (const auto& t : w.oneOnOnes) if (!t.open) last = std::max(last, t.day);
        w.soakTalkCursor = last;
        for (const auto& [k, v] : w.soakTalks) tj[k] = v;
        tj["meetings"] = static_cast<double>(w.meetings.size());
        s["talks88"] = tj;
    }
    // #126 betting odds (running totals since the book opened: games graded against the closing line, its misses,
    // favourites, against the spread by side and by team, the week's moves, preseason win totals)
    {
        Json oj = Json::object();
        for (const auto& [k, v] : w.odds.soak) oj[k] = v;
        s["odds126"] = oj;
    }
    // #8 mentoring and drift (now): young players with a mentor (AI teams), the league's work ethic and
    // professionalism means, the largest season drift against its limit
    {
        Json mj = Json::object();
        double young = 0, mentored = 0, we = 0, pr = 0, n = 0, over = 0, used = 0, usedN = 0;
        const int wi = w.pd.trait("work_ethic"), pi = w.pd.trait("professionalism");
        for (const auto& p : w.st.players) {
            if (p.status != Status::Roster && p.status != Status::PracticeSquad) continue;
            if (p.teamId.empty()) continue;
            if (p.teamId != w.userTeam && can_mentee(w, p) && !mentoring_room(w, p).empty()) {
                ++young;
                mentored += w.teams.at(p.teamId).locker.mentorOf.count(p.id);
            }
            if (wi >= 0) we += p.personality[static_cast<std::size_t>(wi)];
            if (pi >= 0) pr += p.personality[static_cast<std::size_t>(pi)];
            ++n;
            if (const auto f = w.files.find(p.id); f != w.files.end())
                for (double d : f->second.traitSeason) {
                    over += std::abs(d) > drift_limit(w, p.age) + 1e-9;
                    used += std::abs(d) / std::max(0.01, drift_limit(w, p.age));
                    ++usedN;
                }
        }
        mj["mentoredShare"] = young ? 100.0 * mentored / young : 0.0;
        mj["workEthic"] = n ? we / n : 0.0;
        mj["professionalism"] = n ? pr / n : 0.0;
        mj["overLimit"] = over;
        mj["limitUsed"] = usedN ? 100.0 * used / usedN : 0.0;
        s["mentoring8"] = mj;
    }
    // #6 upside and escalation (running totals)
    {
        Json ej = Json::object();
        for (const auto& [k, v] : w.soakEsc) ej[k] = v;
        s["esc6"] = ej;
    }
    // #56 posts, #121 fan lines, #122 community work (running totals) and the teams holding "Community club" now
    {
        Json vj = Json::object();
        for (const auto& [k, v] : w.social.soak) vj[k] = v;
        int club = 0;
        for (const auto& t : w.L.teams) club += team_identity(w, t.id).first == "Community club";
        vj["communityClubTeams"] = club;
        s["voices"] = vj;
    }
    // #41 approval groups (now): each group's spread across the five words, players vs buy-in
    {
        Json aj = Json::object();
        std::map<std::string, std::map<std::string, int>> words;
        int split = 0, n = 0;
        for (const auto& t : w.L.teams) {
            const TeamFile& tf = w.teams.at(t.id);
            for (const char* g : {"owner", "fans", "players", "staff", "media"})
                if (tf.approval.count(g)) words[g][approval_label(w, tf.approval.at(g))]++;
            if (tf.approval.count("players")) {
                ++n;
                split += approval_label(w, tf.approval.at("players")) != approval_label(w, tf.locker.buyIn);
            }
        }
        for (const auto& [g, m] : words) aj[g + "Words"] = static_cast<double>(m.size());
        aj["playersVsBuyIn"] = n ? 100.0 * split / n : 0.0;
        s["approval41"] = aj;
    }
    // #82 injured-list choices (running totals)
    s["injuredList"] = Json{{"placements", w.irPlacements}, {"trueShort", w.irPlacementsTrueShort}, {"blocked", w.irBlockedShort}, {"designations", w.irDesignationsMade},
                            {"expired", w.irWindowsExpired}, {"activations", w.irActivations}, {"campLists", w.campListPlacements}, {"teams", w.L.teams.size()}};
    // #61 three-team deals (running totals): made, by reason, and deals where a team's own view was a loss
    {
        int salary = 0, asset = 0, other = 0, losing = 0;
        for (const auto& d : w.threeTeamDeals) {
            (d.why == "salary" ? salary : d.why == "asset" ? asset : other) += 1;
            bool lose = false;
            for (std::size_t i = 0; i < d.get.size() && i < d.give.size(); ++i) lose |= d.get[i] < d.give[i] * 0.99;
            losing += lose;
        }
        s["threeTeam"] = Json{{"deals", w.threeTeamDeals.size()}, {"salary", salary}, {"asset", asset}, {"other", other}, {"losing", losing},
                              {"searchSalary", w.threeTeamSearchSalary}, {"searchAsset", w.threeTeamSearchAsset}};
    }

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
    s["progression"] = progression_snapshot(w); // the progression rebuild's soak measures
    w.seasonSnapshots.push_back(s);
    sense_week1(w); // #114 / #115: the week-1 reads (roster kept, free agency, cap room, starting QBs)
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
    // #40 A1 (the cap planner): restructures, AI June-1 designations, and cap hell (room under 2 % three seasons running)
    {
        const double teams = static_cast<double>(std::max<std::size_t>(1, w.L.teams.size()));
        add("cap", "Restructures per team a season", avg([&](const Json& s) { return s.at("churn").value("restructure", 0) / teams; }), 0.3, 3.0);
        add("cap", "AI June-1 designations a season", avg([](const Json& s) { return s.at("cap").value("june1", 0.0); }), 1, 15);
        std::map<std::string, int> run;
        int hell = 0;
        for (const Json* s : snaps) {
            std::set<std::string> now;
            if (s->at("cap").contains("tight"))
                for (const auto& id : s->at("cap").at("tight")) now.insert(id.get<std::string>());
            for (const auto& t : w.L.teams) {
                run[t.id] = now.count(t.id) ? run[t.id] + 1 : 0;
                hell += run[t.id] == 3;
            }
        }
        add("cap", "Teams in cap hell (room under 2 % three seasons running)", hell, 0, 2, -1e18, 6);
    }
    // #45 (A11 soak): top deals' guaranteed share at signing by position value (placeholders to source), market resets
    {
        auto tierAvg = [&](const char* t) {
            std::vector<double> v;
            for (const Json* s : snaps)
                if (s->at("cap").contains("topGuarPct") && s->at("cap").at("topGuarPct").at(t).get<double>() >= 0) v.push_back(s->at("cap").at("topGuarPct").at(t).get<double>());
            return v.empty() ? 0.0 : mean(v);
        };
        add("contracts", "Top deals' guaranteed share at signing, QB (%)", tierAvg("qb"), 75, 85);
        add("contracts", "Top deals' guaranteed share at signing, premium positions (%)", tierAvg("premium"), 60, 70);
        add("contracts", "Top deals' guaranteed share at signing, other positions (%)", tierAvg("other"), 45, 55);
        add("contracts", "Market resets a season (a position's biggest deal new)", avg([](const Json& s) { return s.at("cap").value("resets", 0.0); }), 2, 8);
        // #45 A4 / A6 (targets to source; placeholders)
        add("contracts", "Deals with an incentive or escalator (%)", avg([](const Json& s) { return s.at("cap").value("betPct", 0.0); }), 3, 30);
        add("contracts", "Escalators earned a season", avg([](const Json& s) { return s.at("churn").value("escalator_earned", 0.0); }), 1, 60);
        add("contracts", "Role terms broken a season", avg([](const Json& s) { return s.at("churn").value("role_broken", 0.0); }), 1, 10);
        // #40 A5: verbal agreements that fell through (of all verbals), visits declined (of all invitations)
        {
            int fell = 0, verbals = 0;
            for (const auto& t : w.log) fell += t.kind == "verbal_fell_through";
            for (const auto& s : w.faLog) verbals += s.how == "verbal agreement";
            add("fa", "Verbal agreements that fell through (%)", fell + verbals ? 100.0 * fell / (fell + verbals) : 0.0, 1, 10);
        }
        add("fa", "Undrafted bonus budgets used (share, mean)", avg([](const Json& s) { const double v = s.at("cap").value("udfaBudgetUsed", -1.0); return v < 0 ? 0.0 : v; }), 0.6, 1.0);
        add("churn", "Holdouts lasting into the season", avg([](const Json& s) { return s.at("cap").value("holdoutsIntoSeason", 0.0); }), 0, 2, -1e18, 6);
        add("contracts", "A very-high-tax team's cost for the same free agent (ratio to a no-tax team)", avg([](const Json& s) { return s.at("cap").value("taxCostRatio", 1.0); }), 1.0, 1.06);
        add("churn", "Practice-squad players poached a season", avg([](const Json& s) { return s.at("churn").value("poach", 0.0); }), 1, 40);
        add("contracts", "No-trade clauses in force", avg([](const Json& s) { return s.at("cap").value("noTradeClauses", 0.0); }), 1, 40);
        // #40 pay cuts: a fairly paid starter gives (almost) nothing away; asking him must not be a free discount
        add("contracts", "Pay cut a fairly paid starter would take (mean, % of the pay left on his deal)", avg([](const Json& s) { return s.at("cap").value("fairStarterCutPct", 0.0); }), 0, 1, -1e18, 2.5);
        add("contracts", "Pay cut a fairly paid starter would take (largest, % of the pay left on his deal)", avg([](const Json& s) { return s.at("cap").value("fairStarterCutMax", 0.0); }), 0, 2, -1e18, 5);
        add("contracts", "Fairly paid starters who would give back 1 % or more (%)", avg([](const Json& s) { return s.at("cap").value("fairStarterCut1Pct", 0.0); }), 0, 10, -1e18, 25);
        // #72 contract grades
        if (snaps.back()->contains("grades")) {
            auto G = [&](const char* k) { return avg([k](const Json& s) { return s.contains("grades") ? s.at("grades").value(k, 0.0) : 0.0; }); };
            add("grades", "Signing grades in the B-C range (%)", G("pctB") + G("pctC"), 50, 85);
            add("grades", "Signing grades A (%)", G("pctA"), 3, 25);
            add("grades", "Signing grades D or F (%)", G("pctD") + G("pctF"), 2, 25);
            const Json& last = snaps.back()->at("grades");
            if (last.value("locked", 0.0) >= 30) {
                add("grades", "Media right at signing (within two steps of the final grade, %)", last.value("mediaRightPct", 0.0), 45, 70);
                add("grades", "Big deals ending C+ or worse (%)", last.value("bigBadPct", 0.0), 20, 60);
                if (last.value("staffRightHiPct", 0.0) > 0 && last.value("staffRightLoPct", 0.0) > 0)
                    add("grades", "Staff right at signing: strong cap managers over weak (points)", last.value("staffRightHiPct", 0.0) - last.value("staffRightLoPct", 0.0), 0, 40);
            }
            if (last.value("gmWithRecords", 0.0) >= 8) add("grades", "GM records spread (sd of mean final step)", last.value("gmSpread", 0.0), 0.3, 3.0);
        }
        // #12 roster management
        if (snaps.back()->contains("depth")) {
            add("depth", "Auto starter changes per team a season, incumbent healthy", avg([](const Json& s) { return s.contains("depth") ? s.at("depth").value("autoChangesPerTeam", 0.0) : 0.0; }), 0, 3, -1e18, 8);
            add("depth", "Starting slots empty at the season's end", avg([](const Json& s) { return s.contains("depth") ? s.at("depth").value("emptyStartingSlots", 0.0) : 0.0; }), 0, 0, -1e18, 0.5);
        }
        // #42 agents
        if (snaps.back()->contains("agents")) {
            auto A = [&](const char* k) { return avg([k](const Json& s) { return s.contains("agents") ? s.at("agents").value(k, 0.0) : 0.0; }); };
            add("agents", "Stars (82+) at the big agencies (%)", A("starsBigPct"), 50, 90);
            add("agents", "Clients per agent, most", A("clientsMax"), 15, 60);
            add("agents", "Clients per agent, big-agency mean over independent mean (ratio)", A("clientsIndependentMean") > 0 ? A("clientsBigMean") / A("clientsIndependentMean") : 0.0, 1.1, 5.0);
            add("agents", "Opening inflation, quick agents (%)", A("inflation_quick"), -2, 8);
            add("agents", "Opening inflation, fair agents (%)", A("inflation_fair"), 3, 13);
            add("agents", "Opening inflation, tough agents (%)", A("inflation_tough"), 12, 28);
            add("agents", "GM-agent relationships at Neutral (%)", A("neutralPct"), 50, 90);
            add("agents", "Close agents per team", A("closePerTeam"), 0.2, 6);
            add("agents", "Hostile agents per team", A("hostilePerTeam"), 0.0, 4);
            double hold = 0, hard = 0, share = 0;
            for (const Json* s : snaps)
                if (s->contains("agents")) { hold += s->at("agents").value("holdouts", 0.0); hard += s->at("agents").value("holdoutsHardliner", 0.0); share += s->at("agents").value("hardlinerClientShare", 0.0); }
            share /= std::max<std::size_t>(1, snaps.size());
            if (hold >= 5 && share > 0) add("agents", "Holdouts with a hardline agent, over his share of clients (ratio)", hard / hold / share, 1.2, 10);
            const Json& last = snaps.back()->at("agents");
            if (last.value("leaksHonest", 0.0) >= 5 && last.value("leaks", 0.0) - last.value("leaksHonest", 0.0) >= 5) {
                const double honest = last.value("leaksHonestAccurate", 0.0) / last.value("leaksHonest", 1.0);
                const double others = (last.value("leaksAccurate", 0.0) - last.value("leaksHonestAccurate", 0.0)) / (last.value("leaks", 0.0) - last.value("leaksHonest", 0.0));
                add("agents", "Accurate agent leaks: honest agents (%)", 100.0 * honest, 60, 100);
                add("agents", "Accurate agent leaks: honest over the rest (points)", 100.0 * (honest - others), 5, 60);
            }
        }
        // #65 agency business (targets: the proposal's, all placeholders to source)
        if (snaps.back()->contains("agency")) {
            auto B = [&](const char* k) { return avg([k](const Json& s) { return s.contains("agency") ? s.at("agency").value(k, 0.0) : 0.0; }); };
            std::vector<double> fr;
            for (const Json* s : snaps)
                if (s->contains("agency") && s->at("agency").value("firstRoundBigPct", -1.0) >= 0) fr.push_back(s->at("agency").value("firstRoundBigPct", 0.0));
            if (!fr.empty()) add("agency", "First-round picks signed by big agencies (%)", mean(fr), 60, 80);
            std::vector<double> sw, big;
            for (const Json* s : snaps)
                if (s->contains("agency") && s->at("agency").value("switches", 0.0) > 0) {
                    sw.push_back(s->at("agency").value("switchPct", 0.0));
                    big.push_back(s->at("agency").value("switchBeforeBigPct", 0.0));
                }
            if (!sw.empty()) {
                add("agency", "Players switching agents a season (%)", mean(sw), 4, 6);
                add("agency", "Agent switches before a big contract (%)", mean(big), 50, 100);
            }
            const Json& last = snaps.back()->at("agency");
            add("agency", "Agencies running (big agencies)", last.value("agencies", 0.0), 4, 6);
            add("agency", "Clients held by the biggest agency (%)", last.value("biggestSharePct", 0.0), 0, 40, -1e18, 50);
            if (sw.size() >= 1) {
                add("agency", "Packages offered a season, league-wide", B("bundles"), 1, 10);
                if (B("bundles") > 0) add("agency", "Packages that are discounts (%)", 100.0 * B("bundlesDiscount") / B("bundles"), 60, 100);
                add("agency", "Leverage packages a season", B("bundlesLeverage"), 0, 3);
            }
            if (last.value("statementTalks", 0.0) >= 10) add("agency", "Statement deals: switched players' opening asks over similar players' (points)", last.value("statementOverPts", 0.0), 0.5, 6);
        }
        // #54 Plan mode
        if (snaps.back()->contains("plan")) {
            const Json& P = snaps.back()->at("plan");
            if (P.value("checks", 0.0) >= 1) {
                add("plan", "Plan vs reality: probes whose made-real cap differs from the plan", P.value("mismatch", 0.0), 0, 0, 0, 0);
                add("plan", "Delegated lines reported without a reason", P.value("noReason", 0.0), 0, 0, 0, 0);
                add("plan", "Delegated deals over your guarantee limit", P.value("overLimit", 0.0), 0, 0, 0, 0);
            }
            if (P.value("compForecast", 0.0) >= 10) {
                // forecast picks that were awarded (the forecast is per team: it can't see the league's yearly total cut)
                add("plan", "Comp-pick forecast (at the league year): forecast picks awarded (%)", 100.0 * P.value("compHits", 0.0) / P.value("compForecast", 1.0), 75, 100);
                // awarded picks the plan had forecast (no surprises)
                if (P.value("compAwarded", 0.0) >= 10)
                    add("plan", "Comp-pick forecast: awarded picks that were forecast (%)", 100.0 * P.value("compHits", 0.0) / P.value("compAwarded", 1.0), 90, 100);
            }
        }
        // #125 GM hot seat: totals over the window (first snapshot to last)
        if (snaps.size() >= 2 && snaps.back()->contains("hotSeat") && snaps.front()->contains("hotSeat")) {
            const Json& A = snaps.front()->at("hotSeat");
            const Json& B = snaps.back()->at("hotSeat");
            auto d = [&](const std::string& k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            if (d("days") > 0) add("hotseat", "AI GMs on the hot seat, a regular-season day (league mean)", d("teamDays") / d("days"), 1, 6, 0, 12);
            add("hotseat", "Most AI GMs on the hot seat at once", B.value("max", 0.0), 0, 10, 0, 16);
            const double rolls = d("roll_all_in") + d("roll_hold_steady") + d("roll_play_safe") + d("roll_reset");
            if (rolls >= 10) {
                add("hotseat", "Hot-seat responses: All in (%)", 100.0 * d("roll_all_in") / rolls, 20, 45);
                add("hotseat", "Hot-seat responses: Hold steady (%)", 100.0 * d("roll_hold_steady") / rolls, 40, 70);
                add("hotseat", "Hot-seat responses: Play it safe (%)", 100.0 * d("roll_play_safe") / rolls, 5, 25);
                add("hotseat", "Hot-seat responses: the reset into a Rebuild (%)", 100.0 * d("roll_reset") / rolls, 0, 10, 0, 25);
            }
            const double nA = d("all_in_n"), nS = d("hold_steady_n");
            if (nA >= 5 && nS >= 5) {
                add("hotseat", "All-in GMs' deadline buys less Hold-steady GMs' (a GM-season)", d("all_in_buys") / nA - d("hold_steady_buys") / nS, 0, 100);
                add("hotseat", "All-in GMs' first- and second-round picks held less Hold-steady GMs'", d("all_in_picks") / nA - d("hold_steady_picks") / nS, -100, 0);
            }
            if (d("all_in_nextN") >= 5 && d("hold_steady_nextN") >= 5)
                add("hotseat", "All-in teams' next-season win share less Hold-steady teams' (desperation costs)",
                    d("all_in_nextSum") / d("all_in_nextN") - d("hold_steady_nextSum") / d("hold_steady_nextN"), -0.3, 0.02);
            // the AI's trades already leave about 5 % without one (2026-12-06, levers off: 2-7 % a seed); fail at 3x that
            if (d("teamSeasons") > 0)
                add("hotseat", "AI team-seasons with no first- or second-round pick held (%)", 100.0 * d("stripped") / d("teamSeasons"), 0, 8, 0, 15);
        }
        // #58 poaching and roster games: totals over the window (first snapshot to last)
        if (snaps.size() >= 2 && snaps.back()->contains("rosterGames") && snaps.front()->contains("rosterGames")) {
            const Json& A = snaps.front()->at("rosterGames");
            const Json& B = snaps.back()->at("rosterGames");
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double seasons = static_cast<double>(snaps.size() - 1);
            add("roster", "Poaching offers a season (league)", d("offers") / seasons, 10, 60);
            if (d("kept") + d("taken") >= 10) {
                add("roster", "Poaching offers where he stayed (%)", 100.0 * d("kept") / (d("kept") + d("taken")), 10, 45);
                if (d("kept") >= 5) add("roster", "Kept by a promotion, of those who stayed (%)", 100.0 * d("keptPromoted") / d("kept"), 50, 100);
            }
            if (d("cutdownClaims") >= 10) add("roster", "Cut-down claims by top-half teams with a need (%)", 100.0 * d("cutdownTopNeed") / d("cutdownClaims"), 60, 100);
            if (d("stashReturned") + d("stashLost") >= 10)
                add("roster", "Stashed cuts who cleared and came back (%)", 100.0 * d("stashReturned") / (d("stashReturned") + d("stashLost")), 50, 95);
            add("roster", "Stashes a season (league)", d("stashes") / seasons, 50, 200);
            add("roster", "Blocking waiver claims a season (league)", d("blockClaims") / seasons, 0, 5, 0, 15);
            // #58 A3 (Rob 2026-12-02): the blocker guesses, so some blocks are wasted (the rival never wanted him)
            if (d("blockClaims") >= 5) add("roster", "Blocking claims wasted: the rival never wanted him (%)", 100.0 * d("blockWasted") / d("blockClaims"), 5, 80, 0, 100);
        }
        // #81 in-season free agents and tryouts over the window
        if (snaps.size() >= 2 && snaps.back()->contains("faPool") && snaps.front()->contains("faPool")) {
            const Json& A = snaps.front()->at("faPool");
            const Json& B = snaps.back()->at("faPool");
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double seasons = static_cast<double>(snaps.size() - 1);
            const double teams = std::max(1.0, B.value("teams", 32.0));
            add("fapool", "In-season signings from the pool per team a season", d("inSeason") / seasons / teams, 2, 25);
            const double wk = d("weeksHurt") + d("weeksCalm");
            if (wk > 0) add("fapool", "Tryouts per team a week", d("tryouts") / wk, 0.2, 4, 0, 4.01);
            if (d("weeksHurt") > 0 && d("weeksCalm") > 0 && d("tryCalm") > 0)
                add("fapool", "Tryouts after an injury over a quiet week (ratio)", (d("tryHurt") / d("weeksHurt")) / (d("tryCalm") / d("weeksCalm")), 1.5, 50);
            if (d("rustSignN") >= 10) add("fapool", "Rust when signed in season (0-1)", d("rustSignSum") / d("rustSignN"), 0.3, 1.0);
            if (d("rustAfterN") >= 10) add("fapool", "Rust three weeks after an in-season signing (0-1)", d("rustAfterSum") / d("rustAfterN"), 0, 0.25, 0, 0.5);
            add("fapool", "Veterans retiring unsigned a season (league)", d("retired") / seasons, 3, 80);
            if (d("retired") >= 5) add("fapool", "Of them aged 31+ (%)", 100.0 * d("retired31") / d("retired"), 60, 100);
            const double fills = d("shortSigned") + d("shortPromoted");
            if (fills >= 10) add("fapool", "Short-roster fills by practice-squad promotion (%)", 100.0 * d("shortPromoted") / fills, 25, 85);
            if (d("shortSigned") >= 10) add("fapool", "Short-roster signings off the emergency list (%)", 100.0 * d("shortFromList") / d("shortSigned"), 70, 100);
            if (d("futuresTeams") > 0) add("fapool", "Futures deals per team", d("futures") / d("futuresTeams"), 5, 12);
            if (d("futures") >= 10) add("fapool", "Futures deals from the pool, not the team's own squad (%)", 100.0 * d("futuresPool") / d("futures"), 5, 60);
        }
        // roster cover over the window (Rob 2026-12-08; targets from real 2022-25 transaction logs, the methodology's section 11)
        if (snaps.size() >= 2 && snaps.back()->contains("cover") && snaps.front()->contains("cover")) {
            const Json& A = snaps.front()->at("cover");
            const Json& B = snaps.back()->at("cover");
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double seasons = static_cast<double>(snaps.size() - 1);
            const double teams = std::max(1.0, B.value("teams", 32.0));
            if (d("dressedGames") > 0) {
                add("cover", "Team-games dressing 47-48 (%)", 100.0 * d("dressedFull") / d("dressedGames"), 98, 100);
                add("cover", "Team-games dressing 45 or fewer (%)", 100.0 * d("dressedThin") / d("dressedGames"), 0, 0.5, 0, 2);
            }
            if (d("teamGames") > 0) add("cover", "Elevations a team-game", d("elevations") / d("teamGames"), 1.2, 1.6);
            add("cover", "Practice-squad promotions to the 53 a team a season", d("promoted") / seasons / teams, 3, 9);
            add("cover", "IR placements in season a team", d("irPlaced") / seasons / teams, 10, 20);
            add("cover", "Signings to the 53 from outside in season a team", d("signed") / seasons / teams, 2, 10);
            if (d("heldWeeks") > 0) add("cover", "Injured players held on the 53 a team-week", d("heldPlayers") / d("heldWeeks"), 1.5, 4);
            add("cover", "Camp bodies a team a camp", d("campBodies") / seasons / teams, 3, 12);
        }
        // #107 team discipline over the window (register rows; targets are the proposal's, "a handful" read as 2-8: placeholder (#107))
        if (snaps.size() >= 2 && snaps.back()->contains("discipline") && snaps.front()->contains("discipline")) {
            const Json& A = snaps.front()->at("discipline");
            const Json& B = snaps.back()->at("discipline");
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double teamSeasons = d("teamSeasons");
            if (teamSeasons > 0) {
                add("discipline", "Team-code infractions a team a season", d("infractions") / teamSeasons, 2, 8, 0.5, 15);
                add("discipline", "Starter benchings (team discipline) a team a season", d("starterBenchings") / teamSeasons, 0, 3, 0, 6);
            }
            if (d("infractions") >= 20) add("discipline", "Infractions by low-professionalism players (8 or less, %)", 100.0 * d("lowProf") / d("infractions"), 50, 100, 30, 100);
            if (d("followerSeasons") >= 3) add("discipline", "Buy-in change over a season, code-followers", d("followerBuyIn") / d("followerSeasons"), 0, 100, -5, 100);
            if (d("patternSeasons") >= 3) add("discipline", "Buy-in change over a season, double-standard patterns", d("patternBuyIn") / d("patternSeasons"), -100, 0, -100, 5);
        }
        // #80 team direction over the window
        if (snaps.size() >= 2 && snaps.back()->contains("direction") && snaps.front()->contains("direction")) {
            double winNowMax = 0, blowMax = 0, kinds = 0, seasons = 0;
            for (const Json* sn : snaps) {
                if (!sn->contains("direction")) continue;
                const Json& m = sn->at("direction").at("mix");
                winNowMax = std::max(winNowMax, m.value("win_now", 0.0));
                blowMax = std::max(blowMax, m.value("blow_it_up", 0.0));
                kinds += static_cast<double>(m.size());
                ++seasons;
            }
            add("direction", "Most AI teams on Win now in a season", winNowMax, 0, 3, 0, 5);
            add("direction", "Most AI teams on Blow it up in a season", blowMax, 0, 3, 0, 5);
            add("direction", "Directions in use a season (of 5)", seasons ? kinds / seasons : 0.0, 3.5, 5);
            const Json& A = snaps.front()->at("direction");
            const Json& B = snaps.back()->at("direction");
            const double teams = std::max(1.0, B.value("teams", 32.0));
            const double yrs = static_cast<double>(snaps.size() - 1);
            add("direction", "Direction changes per AI team a season", (B.value("changes", 0.0) - A.value("changes", 0.0)) / yrs / teams, 0.1, 1.0, 0, 2);
            add("direction", "Flip-flops (a second change in a league year) per team a season", (B.value("flips", 0.0) - A.value("flips", 0.0)) / yrs / teams, 0, 0.1, 0, 0.3);
            // trades by direction: deadline deals from sellers (Rebuild / Blow it up) to buyers (Win now / Contending), and
            // future firsts traded away by direction (per team-season on it)
            double deadline = 0, sellerToBuyer = 0;
            std::map<std::string, double> firsts, teamSeasons;
            std::map<std::string, int> roundOf;
            for (const auto& pk : w.picks) roundOf[pk.id] = pk.round;
            for (std::size_t i = 1; i < snaps.size(); ++i) {
                const Json& by = snaps[i - 1]->at("direction").at("byTeam");
                for (auto it = by.begin(); it != by.end(); ++it) teamSeasons[it.value().get<std::string>()] += 1;
                const int d0 = snaps[i - 1]->at("direction").value("day", 0), d1 = snaps[i]->at("direction").value("day", 0);
                for (const auto& tr : w.trades) {
                    if (tr.day < d0 || tr.day >= d1) continue;
                    if (tr.kind == "deadline") {
                        ++deadline;
                        const std::string& sd = tr.toDirection; const std::string& bd = tr.fromDirection; // the seller receives the offer (t.to); directions on the day
                        sellerToBuyer += (sd == "rebuild" || sd == "blow_it_up") && (bd == "win_now" || bd == "contending");
                    }
                    for (const auto& id : tr.fromPicks) firsts[tr.fromDirection] += roundOf.count(id) && roundOf.at(id) == 1;
                    for (const auto& id : tr.toPicks) firsts[tr.toDirection] += roundOf.count(id) && roundOf.at(id) == 1;
                }
            }
            if (deadline >= 5) add("direction", "Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%)", 100.0 * sellerToBuyer / deadline, 50, 100);
            auto rate = [&](const char* d) { return teamSeasons[d] > 0 ? firsts[d] / teamSeasons[d] : 0.0; };
            double others = 0;
            for (const char* d : {"contending", "retool", "rebuild", "blow_it_up"}) others = std::max(others, rate(d));
            if (teamSeasons["win_now"] >= 2) add("direction", "Future firsts traded away per team-season: Win now over the next-highest direction (ratio)", others > 0 ? rate("win_now") / others : (rate("win_now") > 0 ? 9.0 : 1.0), 1.0, 1e9);
        }
        // queue 20 nagging injuries over the window (aggravation and nagging together: no endless loop)
        if (snaps.size() >= 2 && snaps.back()->contains("nagging") && snaps.front()->contains("nagging")) {
            const Json& A = snaps.front()->at("nagging");
            const Json& B = snaps.back()->at("nagging");
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            if (d("minorMod") >= 20) add("nagging", "Minor / Moderate injuries rolled nagging (%)", 100.0 * d("rolled") / d("minorMod"), 3, 40, 0, 60);
            if (d("spellsPlayed") >= 5 && d("spellsRested") >= 5) {
                // per game he was first expected out: a played-through spell should run longer than a rested one
                const double played = d("gamesPlayed") / std::max(1.0, d("startPlayed")), rested = d("gamesRested") / std::max(1.0, d("startRested"));
                add("nagging", "Nagging spell length per expected game, played through / rested (ratio)", rested > 0 ? played / rested : 0.0, 1.05, 3, 0.8, 1e18);
            }
            if (d("spellsPlayed") >= 5) add("nagging", "Extra games a nagging injury added when played on (mean)", d("extensions") / d("spellsPlayed"), 0.2, 3, 0, 6);
            if (d("rolled") >= 10) add("nagging", "Nagging injuries that turned into an aggravation (%)", 100.0 * d("aggravated") / d("rolled"), 0, 30, 0, 60);
            add("nagging", "Longest Minor / Moderate spell (his team's games, whole run)", B.value("longest", 0.0), 0, 12, 0, 20);
        }
        // #5 relationships over the window
        if (snaps.size() >= 2 && snaps.back()->contains("relations") && snaps.front()->contains("relations")) {
            const Json& A = snaps.front()->at("relations");
            const Json& B = snaps.back()->at("relations");
            const double seasons = static_cast<double>(snaps.size() - 1);
            const double teams = std::max(1.0, B.value("teams", 32.0));
            add("relations", "Practice fights per team a season", (B.value("fights", 0.0) - A.value("fights", 0.0)) / seasons / teams, 3, 6, 0, 15);
            add("relations", "Escalated fights per team a season", (B.value("escalations", 0.0) - A.value("escalations", 0.0)) / seasons / teams, 0, 1, 0, 3);
            add("relations", "Notable good ties per player", avg([](const Json& s) { return s.contains("relations") ? s.at("relations").value("goodPerPlayer", 0.0) : 0.0; }), 1.5, 3);
            add("relations", "Notable bad ties per player", avg([](const Json& s) { return s.contains("relations") ? s.at("relations").value("badPerPlayer", 0.0) : 0.0; }), 0.3, 1);
            add("relations", "Hostile pairs per roster", avg([](const Json& s) { return s.contains("relations") ? s.at("relations").value("hostilePerRoster", 0.0) : 0.0; }), 0, 3, 0, 8);
            add("relations", "Hostile pairs sharing a social group per roster", avg([](const Json& s) { return s.contains("relations") ? s.at("relations").value("hostileSameGroup", 0.0) : 0.0; }), 0, 0.3, 0, 2);
            add("relations", "Agents' ties with front offices, mean strength (0 = all Neutral)", avg([](const Json& s) { return s.contains("relations") ? s.at("relations").value("agentAbs", 0.0) : 0.0; }), 0, 30, 0, 60);
        }
        // #87 the room's measures
        if (snaps.size() >= 2 && snaps.back()->contains("room") && snaps.front()->contains("room")) {
            const Json& A = snaps.front()->at("room");
            const Json& B = snaps.back()->at("room");
            const double seasons = static_cast<double>(snaps.size() - 1);
            auto RM = [](const char* k) { return [k](const Json& s) { return s.contains("room") ? s.at("room").value(k, 0.0) : 0.0; }; };
            add("room", "Team leaders per team", avg(RM("leadersPerTeam")), 1.2, 2.6, 0.3, 3);
            add("room", "Rookies who are Team leaders", avg(RM("rookieLeaders")), 0, 0, 0, 0);
            add("room", "Teams with one Team leader or none (%)", avg(RM("fewLeadersShare")), 5, 35, 0, 70);
            add("room", "Team leaders aged 26-32 (%)", avg(RM("leaderAges2632")), 55, 100, 30, 100);
            add("room", "Team leaders who are stars, QBs or 4+ season veterans (%)", avg(RM("leaderStarsQbVets")), 70, 100, 40, 100);
            add("room", "Toxic rooms a season (league)", (B.value("toxic", 0.0) - A.value("toxic", 0.0)) / seasons, 1, 2, 0, 8);
            add("room", "Electric rooms a season (league)", (B.value("electric", 0.0) - A.value("electric", 0.0)) / seasons, 1, 2, 0, 8);
            add("room", "Chemistry share, high-continuity teams minus low", avg([](const Json& s) {
                    if (!s.contains("room")) return 0.0;
                    const double h = s.at("room").value("chemHighCont", -1.0), l = s.at("room").value("chemLowCont", -1.0);
                    return h < 0 || l < 0 ? 0.0 : h - l; }), 0.08, 0.5);
            add("room", "Room measures' points a game, best team minus worst", avg(RM("pointsSpread")), 2, 7, 0, 12);
            add("room", "Players Happy (%)", avg(RM("level_happy")), 15, 35);
            add("room", "Players Content (%)", avg(RM("level_content")), 35, 55);
            add("room", "Players Unsettled (%)", avg(RM("level_unsettled")), 10, 26);
            add("room", "Players Unhappy (%)", avg(RM("level_unhappy")), 4, 14);
            add("room", "Players Checked out (%)", avg(RM("level_checked_out")), 1, 6);
        }
        // #7 promises over the window
        if (snaps.size() >= 2 && snaps.back()->contains("promises7") && snaps.front()->contains("promises7")) {
            const Json& A = snaps.front()->at("promises7");
            const Json& B = snaps.back()->at("promises7");
            const double seasons = static_cast<double>(snaps.size() - 1), teams = std::max<double>(1, w.L.teams.size());
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            add("promises", "Promises made per team a season", d("made") / seasons / teams, 0.5, 6);
            add("promises", "Kept (% of judged)", 100.0 * d("kept") / std::max(1.0, d("kept") + d("broken") + d("broken_met") + d("missed")), 55, 95);
            add("promises", "Broken after he met it (% of met conditional promises)", 100.0 * d("broken_met") / std::max(1.0, d("conditionalMet")), 0, 5, 0, 25);
            add("promises", "Conditional promises met (%)", d("conditional") > 0 ? 100.0 * d("conditionalMet") / d("conditional") : 50.0, 40, 60);
            add("promises", "Credibility, lowest team (now)", B.value("credMin", 0.0), 15, 70, 1, 100);
            add("promises", "Credibility, highest team (now)", B.value("credMax", 0.0), 50, 99, 0, 100);
        }
        // #88 talks and meetings over the window
        if (snaps.size() >= 2 && snaps.back()->contains("talks88") && snaps.front()->contains("talks88")) {
            const Json& A = snaps.front()->at("talks88");
            const Json& B = snaps.back()->at("talks88");
            const double seasons = static_cast<double>(snaps.size() - 1), teams = std::max<double>(1, w.L.teams.size());
            auto d = [&](const std::string& k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            add("talks", "One-on-ones per team a week", d("offered") / seasons / teams / 18.0, 1, 3, 0, 8);
            for (const char* a : {"reassure", "explain", "praise", "challenge", "promise"})
                if (d(a) >= 20) add("talks", std::string("Lands (%): ") + a, 100.0 * d(std::string(a) + "_land") / d(a), 40, 70, 15, 95);
            add("talks", "Team meetings per team a season", d("meetings") / seasons / teams, 1, 6, 0, 15);
        }
        // #126 betting odds over the window (register rows; targets are the proposal's own)
        if (snaps.size() >= 2 && snaps.back()->contains("odds126") && snaps.front()->contains("odds126")) {
            const Json& A = snaps.front()->at("odds126");
            const Json& B = snaps.back()->at("odds126");
            auto d = [&](const std::string& k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double g = d("games");
            if (g >= 50) {
                const double mean = d("missSum") / g;
                add("odds", "Closing spread vs result: average miss (points)", d("missAbs") / g, 10, 11);
                add("odds", "Closing spread vs result: sd of the miss (points)", std::sqrt(std::max(0.0, d("missSq") / g - mean * mean)), 12, 14);
                if (d("favGames") > 0) add("odds", "Favourites win (%)", 100.0 * d("favWins") / d("favGames"), 63, 70);
                const double decided = d("ats_home") + d("ats_away");
                if (decided > 0) add("odds", "Home side covers (% of decided)", 100.0 * d("ats_home") / decided, 45, 55);
                // no team far off over the window except by luck: the furthest team inside 2.5 luck sd's (50 / sqrt(games))
                double worst = 0, perTeam = 0;
                for (const auto& t : w.L.teams) {
                    const double tg = d("team_" + t.id + "_g");
                    if (tg <= 0) continue;
                    perTeam += tg / static_cast<double>(w.L.teams.size());
                    worst = std::max(worst, std::fabs(100.0 * d("team_" + t.id + "_c") / tg - 50.0));
                }
                if (perTeam > 0) add("odds", "Team furthest from 50 % against the spread (points)", worst, 0, 2.5 * 50.0 / std::sqrt(perTeam));
                add("odds", "Lines moving over 3 points in a week without a starting QB (%)", 100.0 * d("bigMoveNoQb") / g, 0, 1);
                add("odds", "Mean move, opener to close (points)", d("moveSum") / g, 0, 3);
            }
            if (d("wtTeams") > 0) add("odds", "Preseason win totals: average miss (wins)", d("wtMissAbs") / d("wtTeams"), 2, 3);
        }
        // #8 mentoring and drift over the window
        if (snaps.size() >= 2 && snaps.back()->contains("mentoring8") && snaps.front()->contains("mentoring8")) {
            const Json& A = snaps.front()->at("mentoring8");
            const Json& B = snaps.back()->at("mentoring8");
            auto MG = [](const char* k) { return [k](const Json& s) { return s.contains("mentoring8") ? s.at("mentoring8").value(k, 0.0) : 0.0; }; };
            add("mentoring", "Young players with a mentor, AI teams (%)", avg(MG("mentoredShare")), 40, 70, 10, 95);
            add("mentoring", "League work ethic mean, change over the window", B.value("workEthic", 0.0) - A.value("workEthic", 0.0), -0.5, 0.5, -1.5, 1.5);
            add("mentoring", "League professionalism mean, change over the window", B.value("professionalism", 0.0) - A.value("professionalism", 0.0), -0.5, 0.5, -1.5, 1.5);
            add("mentoring", "Trait drifts past their season limit", avg(MG("overLimit")), 0, 0, 0, 0);
            add("mentoring", "Season drift used, share of the limit at week 1 (%)", avg(MG("limitUsed")), 0, 60);
        }
        // #6 upside and escalation over the window
        if (snaps.size() >= 2 && snaps.back()->contains("esc6") && snaps.front()->contains("esc6")) {
            const Json& A = snaps.front()->at("esc6");
            const Json& B = snaps.back()->at("esc6");
            const double seasons = static_cast<double>(snaps.size() - 1), teams = std::max<double>(1, w.L.teams.size());
            auto d = [&](const char* k) { return (B.value(k, 0.0) - A.value(k, 0.0)) / seasons / teams; };
            add("escalation", "Minor breaks per team a season", d("break_minor"), 4, 8, 0, 20);
            add("escalation", "Major breaks per team a season", d("break_major"), 1, 3, 0, 8);
            add("escalation", "Extreme breaks per team a season", d("break_extreme"), 0, 0.5, 0, 2);
            const double breaks = d("break_minor") + d("break_major") + d("break_extreme");
            add("escalation", "Breaks by a player who broke in the last 6 weeks (%)", breaks > 0 ? 100.0 * d("break_repeat") / breaks : 0.0, 0, 15, 0, 40);
            add("escalation", "Good events per team a season", d("good"), 2, 5, 0, 12);
            add("escalation", "Ultimatums per team a season", d("ultimatum"), 0, 1, 0, 3);
            add("escalation", "Holdouts turned public trade demands (league a season)", d("trade_demand") * teams, 0, 4, 0, 15);
        }
        // #56 players' posts, #121 fans' voice and #122 community work (20-soak-register: built 2026-12-11, not yet run;
        // the bands are the proposals' own words, the FAIL bounds placeholders)
        if (snaps.size() >= 2 && snaps.back()->contains("voices") && snaps.front()->contains("voices")) {
            const Json& A = snaps.front()->at("voices");
            const Json& B = snaps.back()->at("voices");
            const double seasons = static_cast<double>(snaps.size() - 1), teams = std::max<double>(1, w.L.teams.size());
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double tw = std::max(1.0, d("team_weeks")), posts = d("posts_in_season");
            add("posts", "Posts a team-week in season", posts / tw, 2, 5, 0.5, 12);
            add("posts", "Negative or cryptic posts (% of in-season posts)", posts > 0 ? 100.0 * d("neg_in_season") / posts : 0.0, 10, 20, 0, 40);
            add("posts", "Negative posts with no traceable reason", d("neg_untraced"), 0, 0, 0, 0);
            add("posts", "Fan-confidence movement from posts (% of all movement)", d("fan_move_abs") > 0 ? 100.0 * d("post_fan_abs") / d("fan_move_abs") : 0.0, 0, 15, 0, 35);
            add("fans", "Fan lines a team-week", d("fan_lines") / tw, 1, 4, 0.1, 10);
            add("fans", "Fan lines with no notable mood move", d("fan_lines_untraced"), 0, 0, 0, 0);
            add("fans", "Community events per team a season", (d("community_player") + d("community_programme_events")) / seasons / teams, 2, 6, 0.5, 12);
            add("fans", "Teams holding the Community club identity", avg([](const Json& x) { return x.contains("voices") ? x.at("voices").value("communityClubTeams", 0.0) : 0.0; }), 1, 6, 0, 12);
            add("fans", "Goodwill (% of fan-confidence drops)", d("fan_drop") > 0 ? 100.0 * d("goodwill_saved") / d("fan_drop") : 0.0, 0, 10, 0, 25);
        }
        // #41 approval groups
        if (snaps.size() >= 2 && snaps.back()->contains("approval41")) {
            auto AP = [](const char* k) { return [k](const Json& s) { return s.contains("approval41") ? s.at("approval41").value(k, 0.0) : 0.0; }; };
            for (const char* g : {"players", "staff", "media"}) {
                const std::string k = std::string(g) + "Words";
                add("approval", std::string("Words in use league-wide: ") + g + " (of 5)", avg([k](const Json& s) { return s.contains("approval41") ? s.at("approval41").value(k, 0.0) : 0.0; }), 3, 5, 1, 5);
            }
            add("approval", "Teams whose Players word differs from buy-in's (%)", avg(AP("playersVsBuyIn")), 15, 60);
        }
        // #82 injured-list choices over the window
        if (snaps.size() >= 2 && snaps.back()->contains("injuredList") && snaps.front()->contains("injuredList")) {
            const Json& A = snaps.front()->at("injuredList");
            const Json& B = snaps.back()->at("injuredList");
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double seasons = static_cast<double>(snaps.size() - 1);
            const double teams = std::max(1.0, B.value("teams", 32.0));
            add("injuredlist", "Return designations per team a season", d("designations") / seasons / teams, 1, 8, 0, 8.01);
            if (d("designations") >= 10) add("injuredlist", "Practice windows that ran out (%)", 100.0 * d("expired") / d("designations"), 0, 30);
            if (d("placements") >= 10) add("injuredlist", "IR placements where he'd have been back inside the minimum (doctor's read off, %)", 100.0 * d("trueShort") / d("placements"), 0, 20);
            add("injuredlist", "IR placements refused (not hurt long enough) a season (league)", d("blocked") / seasons, 0, 5);
            add("injuredlist", "Camp-list (PUP / NFI) placements per team at the cut-down", d("campLists") / seasons / teams, 0.1, 3);
        }
        // #61 three-team deals over the window
        if (snaps.size() >= 2 && snaps.back()->contains("threeTeam") && snaps.front()->contains("threeTeam")) {
            const Json& A = snaps.front()->at("threeTeam");
            const Json& B = snaps.back()->at("threeTeam");
            auto d = [&](const char* k) { return B.value(k, 0.0) - A.value(k, 0.0); };
            const double seasons = static_cast<double>(snaps.size() - 1);
            add("trades3", "Three-team deals a season (league)", d("deals") / seasons, 0.2, 3, 0, 6);
            if (d("deals") >= 3) {
                add("trades3", "Three-team deals made for salary or assets (%)", 100.0 * (d("salary") + d("asset")) / d("deals"), 90, 100);
                add("trades3", "Three-team deals a team took at a loss in its own view (%)", 100.0 * d("losing") / d("deals"), 0, 5, 0, 20);
            }
        }
        // #44 GM philosophy
        if (snaps.back()->contains("gm")) {
            auto G = [&](const char* k) { return avg([k](const Json& s) { return s.contains("gm") ? s.at("gm").value(k, 0.0) : 0.0; }); };
            add("gm", "GMs labelled Balanced (%)", G("balancedPct"), 10, 30);
            add("gm", "The most common label (% of GMs)", G("topLabelPct"), 5, 25);
            add("gm", "GMs whose labels changed a season", G("labelChanges"), 0.5, 6);
            const double hi = G("sliderHighShare"), lo = G("sliderLowShare");
            add("gm", "Cap share of a group where the GM's slider is high, over low (ratio)", lo > 0 ? hi / lo : 0.0, 1.05, 3.0);
            const Json& last = snaps.back()->at("gm");
            const double hires = last.value("hcHires", 0.0);
            if (hires >= 3) add("gm", "Head coach hires matching a strong GM scheme preference (%)", 100.0 * last.value("hcMatches", 0.0) / hires, 50, 100);
            double hp = 0, hr = 0, lp = 0, lr = 0;
            for (const Json* s : snaps)
                if (s->contains("gm")) { hp += s->at("gm").value("charHiGmPicks", 0.0); hr += s->at("gm").value("charHiGmRisk", 0.0); lp += s->at("gm").value("charLoGmPicks", 0.0); lr += s->at("gm").value("charLoGmRisk", 0.0); }
            if (hp >= 20 && lp >= 20) add("gm", "Character-risk picks: high-professionalism GMs over low (ratio)", lr > 0 ? (hr / hp) / (lr / lp) : 1.0, 0.0, 0.95);
            // diagnostic (Rob 2026-11-23: does a strict GM see the risk?): of risk picks, the drafting staff's character
            // read and how many it showed as a risk at all (a penalty above 0); informational ranges
            for (const char* band : {"early", "late"}) {
                const std::string b = band;
                const double n = last.value("charDiag_" + b + "Picks", 0.0);
                if (n < 5) continue;
                const std::string when = b == "early" ? "rounds 1-2" : "rounds 3-7";
                add("gm", "Character-risk picks, " + when + ": the staff's character read at the pick (%)", last.value("charDiag_" + b + "Known", 0.0) / n, 0, 100);
                add("gm", "Character-risk picks, " + when + ": shown as a risk (penalty above 0, %)", 100.0 * last.value("charDiag_" + b + "Seen", 0.0) / n, 0, 100);
                add("gm", "Character-risk picks, " + when + ": mean penalty (board points)", last.value("charDiag_" + b + "Cost", 0.0) / n, 0, 100);
            }
        }
        add("fa", "Visits declined (%)", avg([](const Json& s) {
                const double v = s.at("churn").value("visit", 0.0), d = s.at("churn").value("visit_declined", 0.0);
                return v + d > 0 ? 100.0 * d / (v + d) : 0.0;
            }), 10, 50);
    }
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
    // #62 Part D (trade-logic review targets)
    {
        std::vector<double> pt, pk;
        for (const Json* sn : snaps) {
            if (!sn->contains("churn")) continue;
            pt.push_back(sn->at("churn").value("playerTrades", 0.0));
            pk.push_back(sn->at("churn").value("pickTrades", 0.0));
        }
        auto cv = [](const std::vector<double>& v) {
            if (v.size() < 2) return 0.0;
            double m = 0, s = 0;
            for (double x : v) m += x;
            m /= static_cast<double>(v.size());
            for (double x : v) s += (x - m) * (x - m);
            return m > 0 ? std::sqrt(s / static_cast<double>(v.size() - 1)) / m : 0.0;
        };
        if (pt.size() >= 3) {
            add("trades62", "Player trades: season-to-season spread (coefficient of variation)", cv(pt), 0, 0.25, 0, 0.5);
            add("trades62", "Pick trades vary by season (coefficient of variation; 0 = a fixed count)", cv(pk), 0.03, 0.4);
        }
        add("trades62", "Pick trades on draft day (% of pick trades)", 100.0 * avg([](const Json& s) { return s.at("churn").value("draftDayPickTrades", 0.0); }) /
                                                                       std::max(1.0, avg([](const Json& s) { return s.at("churn").value("pickTrades", 0.0); })), 50, 100);
        add("trades62", "Deadline deals a season", avg([](const Json& s) { return s.at("churn").value("deadlineDeals", 0.0); }), 6, 12, 0, 25);
        // (watch only until the targets are re-sourced: the #62 review's open question 4)
        add("trades62", "Blockbusters a season (a first or a top-10 player at his position moving)", avg([](const Json& s) { return s.at("churn").value("blockbusters", 0.0); }), 3, 8);
        add("trades62", "Stars traded a season (top 5 at his position)", avg([](const Json& s) { return s.at("churn").value("starsTraded", 0.0); }), 0, 3);
        const double tt = avg([](const Json& s) { return s.at("churn").value("twoTeamTrades", 0.0); });
        const double chance = w.L.teams.size() > 1 ? (static_cast<double>(w.L.teams.size()) / std::max<std::size_t>(1, w.L.divisions.size()) - 1.0) / (static_cast<double>(w.L.teams.size()) - 1.0) : 0.0;
        if (tt > 0 && chance > 0)
            add("trades62", "Trades within a division against chance (ratio; under 1 = rarer)", avg([](const Json& s) { return s.at("churn").value("divisionTrades", 0.0); }) / tt / chance, 0, 0.9, 0, 1.5);
        if (snaps.size() >= 2) {
            const Json& A = snaps.front()->at("churn");
            const Json& B = snaps.back()->at("churn");
            const double ls = B.value("longShots", 0.0) - A.value("longShots", 0.0);
            if (ls >= 5) add("trades62", "Teams under 10 % playoff odds that sell on deadline day (%)", 100.0 * (B.value("longShotSellers", 0.0) - A.value("longShotSellers", 0.0)) / ls, 50, 90);
        }
    }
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
            // #127 (placeholder fail bands): every theme picked by some teams each year, none above about 30 %
            add("practice", "Camp theme: the most-picked theme's share of teams (%)", pavg("campThemeTopPct"), 0, 30, -1e18, 45);
            add("practice", "Camp themes no team picked, a season", pavg("campThemesUnpicked"), 0, 0, -1e18, 3);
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
            // only measurable when the league has both kinds of reader (a run can draw no weak readers at all)
            if (navg("reports", "bandWeakN") >= 20 && navg("reports", "bandStrongN") >= 20) {
                add("reports", "Own-player band at season end: weak reader minus strong (points)", navg("reports", "bandWeak") - navg("reports", "bandStrong"), 0.2, 5, -0.5, 8);
                add("reports", "Shown-grade error: weak reader minus strong", navg("reports", "gradeErrWeak") - navg("reports", "gradeErrStrong"), 0.5, 6, 0, 10);
            }
            add("reports", "Practice-report holders chronically overloaded (150 %+)", navg("reports", "overloadedHolders"), 0, 0, -1e18, 3);
            add("reports", "Weekly notes flagged notable (%)", navg("reports", "notablePct"), 10, 50, 2, 80);
        }
    }
    // ---- FS10: the fog (#25, #36 soak checks)
    {
        std::vector<const Json*> fr;
        for (const auto& [y, r] : w.fogReports) fr.push_back(&r);
        auto favg = [&](const char* part, auto get) {
            std::vector<double> v;
            bool first = true;
            for (const Json* r : fr)
                if (r->contains(part)) {
                    // the franchise's first draft had only its last weeks of scouting: skip it when there are others
                    if (first && std::string(part) == "draft" && fr.size() > 2) { first = false; continue; }
                    first = false;
                    v.push_back(get(r->at(part)));
                }
            return v.empty() ? -1.0 : mean(v);
        };
        auto teamsAvg = [&](const char* k) {
            return favg("draft", [&](const Json& d) { double s = 0; for (const auto& [t, x] : d.at("teams").items()) s += x.value(k, 0.0); return s / std::max<std::size_t>(1, d.at("teams").size()); });
        };
        auto teamsMax = [&](const char* k) {
            return favg("draft", [&](const Json& d) { double s = 0; for (const auto& [t, x] : d.at("teams").items()) s = std::max(s, x.value(k, 0.0)); return s; });
        };
        if (favg("draft", [](const Json&) { return 1.0; }) > 0) {
            const double scale = 384.0 / std::max(1.0, favg("draft", [](const Json& d) { return d.value("classSize", 384.0); })); // targets are for a ~384 class
            add("fog", "Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384)", teamsAvg("deep") * scale, 35, 65, 10, 120);
            add("fog", "Coverage by draft day: fundamental (50-75 %), a team (~120)", teamsAvg("fundamental") * scale, 90, 150, 40, 220);
            add("fog", "Coverage by draft day: light (25-50 %), a team (~140)", teamsAvg("light") * scale, 105, 175, 40, 260);
            add("fog", "Coverage by draft day: floor only (under 25 %), a team (~75)", teamsAvg("floor") * scale, 50, 110, 0, 220);
            for (int k = 0; k < 3; ++k) {
                const char* tr[3] = {"football", "character", "medical"};
                const double r1t[3] = {80, 50, 70}, d3t[3] = {40, 15, 50};
                add("fog", std::string("Round-1 prospects' ") + tr[k] + " % at the draft (about " + std::to_string(static_cast<int>(r1t[k])) + ")",
                    favg("draft", [&](const Json& d) { return d.at("r1")[static_cast<std::size_t>(k)].get<double>(); }), r1t[k] - 12, r1t[k] + 12);
                add("fog", std::string("Day-3 prospects' ") + tr[k] + " % at the draft (about " + std::to_string(static_cast<int>(d3t[k])) + ")",
                    favg("draft", [&](const Json& d) { return d.at("day3")[static_cast<std::size_t>(k)].get<double>(); }), d3t[k] - 10, d3t[k] + 12);
            }
            add("fog", "Strong notes found on prospects at 75 %+ (%; about 90 with an average scout)", favg("draft", [](const Json& d) { return d.value("strongNotesFoundPct", 0.0); }), 80, 97);
            add("fog", "Wrong notes, share of notes found (%; about 3)", favg("draft", [](const Json& d) { return d.value("wrongNotesPct", 0.0); }), 1, 6, -1e18, 15);
            add("fog", "Interviews used, most by one team (cap 45)", teamsMax("interviews"), 35, 45, -1e18, 45);
            add("fog", "Visits used, most by one team (cap 30)", teamsMax("visits"), 25, 30, -1e18, 30);
        }
        auto wk = [&](const char* when, int i, const char* k) { return favg(when, [&](const Json& x) { return x.at(k)[static_cast<std::size_t>(i)].get<double>(); }); };
        if (wk("seasonEnd", 3, "exactPct") >= 0) {
            add("fog", "Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90)", wk("week4", 3, "exactPct"), 60, 90, 20, 100);
            add("fog", "Own year-4+ players (a season+ with you) exact by season end (%; about 100)", wk("seasonEnd", 3, "exactPct"), 90, 100, 60, 100);
            add("fog", "Own players in years 2-3 exact at season end (%; never)", (wk("seasonEnd", 1, "exactPct") + wk("seasonEnd", 2, "exactPct")) / 2, 0, 0, -1e18, 0);
            add("fog", "Rookies' half-width at season end (+/-3-8)", favg("seasonEnd", [](const Json& x) { return x.value("rookieHalfWidth", 0.0); }), 3, 8);
            add("fog", "Year-2 half-width at season end, a season+ with you (+/-2-3)", wk("seasonEnd", 1, "halfWidth"), 2, 3.2);
            add("fog", "Year-3 half-width at season end, a season+ with you (+/-1-2)", wk("seasonEnd", 2, "halfWidth"), 1, 2.2);
        }
        // AV9 (#9, #10 soak checks)
        if (const Json V = av_report(w); V.value("seasons", 0.0) > 0) {
            add("ai", "Top-3 % players traded for a package whose two best assets are under half of him", V.at("starFloorBroken").get<double>(), 0, 0, -1e18, 3);
            if (V.at("haulAccepted").get<double>() >= 0) add("ai", "Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21)", V.at("haulAccepted").get<double>(), 0.35, 0.65, 0.1, 0.95);
            if (V.contains("haulByLean") && V.contains("haulByPicks")) {
                const Json& L = V.at("haulByLean");
                const Json& P = V.at("haulByPicks");
                const double gap = std::max(std::abs(L[1].get<double>() - L[0].get<double>()), std::abs(P[1].get<double>() - P[0].get<double>()));
                add("ai", "Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points)", gap, 10, 70, 0, 100);
            }
            if (V.at("valueTruthRank").get<double>() > -1) add("ai", "AI trade values vs truth, rank correlation (fog works, not random)", V.at("valueTruthRank").get<double>(), 0.6, 0.98, 0.3, 1.0);
            if (V.at("lowOddsSellingPct").get<double>() >= 0) add("ai", "Teams under 10 % playoff odds at the deadline that sell (%)", V.at("lowOddsSellingPct").get<double>(), 50, 100, 10, 100);
            add("ai", "Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season", V.at("youngStarsSoldByLosers").get<double>(), 0, 2, -1e18, 6);
            if (V.at("top10ReachedPct").get<double>() >= 0) add("ai", "Top-10 QB / WR / CB / Edge / LT reaching free agency (%)", V.at("top10ReachedPct").get<double>(), 0, 5, -1e18, 20);
            for (const char* g : {"QB", "WR", "CB", "Edge", "LT"})
                if (V.at("top10ReachedPctBy").contains(g))
                    add("ai", std::string("Top-10 ") + g + " reaching free agency (%)", V.at("top10ReachedPctBy").at(g).get<double>(), 0, 5, -1e18, 30);
            if (V.at("askDropAt3Weeks").get<double>() >= 0) add("ai", "Unsigned veterans' asks after 3 weeks: down from the opening (%)", V.at("askDropAt3Weeks").get<double>(), 20, 40, 5, 70);
            if (V.at("nearMinimumPct").get<double>() >= 0) add("ai", "FA signings at or near the minimum (%)", V.at("nearMinimumPct").get<double>(), 25, 35, 5, 70);
            if (V.at("faSpendPctByFifth").size() == 5)
                add("ai", "FA spend, share of room: spends fifth minus thrifty fifth (points)", V.at("faSpendPctByFifth")[4].get<double>() - V.at("faSpendPctByFifth")[0].get<double>(), 15, 1e18, -1e18, 1e18);
            if (V.at("tradesByAggressiveFifth").size() == 5)
                add("ai", "Trades a season: aggressive fifth minus cautious fifth", V.at("tradesByAggressiveFifth")[4].get<double>() - V.at("tradesByAggressiveFifth")[0].get<double>(), 0.3, 1e18, -1e18, 1e18);
            add("league", "Deadline-day trades", V.at("deadlineDayTrades").get<double>(), 6, 10, 0, 30);
            add("league", "AI in-season signings and claims per team a season", V.at("inSeasonAddsPerTeam").get<double>(), 8, 20, 2, 40);
            add("league", "Moves with a reason code (%)", V.at("movesWithReasonPct").get<double>(), 99.9, 100, 90, 100);
            if (V.at("headlinesPerWeek").get<double>() >= 0) add("league", "Headlines a week in season", V.at("headlinesPerWeek").get<double>(), 6, 10, 1, 25);
            add("league", "Headlines naming a low-profile player (public profile under a starter's)", V.at("lowProfileHeadlines").get<double>(), 0, 0, -1e18, 50);
            // #94: designations are chances, honest for every team
            if (V.at("reportQPlayedPct").get<double>() >= 0) add("league", "Questionable players who play (%)", V.at("reportQPlayedPct").get<double>(), 65, 75, 45, 90);
            if (V.at("reportDPlayedPct").get<double>() >= 0) add("league", "Doubtful players who play (%)", V.at("reportDPlayedPct").get<double>(), 20, 30, 5, 50);
            add("league", "Out players who play (never)", V.at("reportOutPlayed").get<double>(), 0, 0, -1e18, 0);
            if (V.at("reportPoorOffPct").get<double>() >= 0) add("league", "Designations a step off, poor doctor (Diagnosis 7 or less, %)", V.at("reportPoorOffPct").get<double>(), 15, 20, 5, 35);
            if (V.at("reportGoodOffPct").get<double>() >= 0) add("league", "Designations a step off, good doctor (Diagnosis 14 or more, %)", V.at("reportGoodOffPct").get<double>(), 0, 5, -1e18, 12);
            // #95 coach tendencies: about 1 in 6 coaches at each end of each; players' aggression not drifting to an end;
            // practice fatigue from coaching about as before (the old traits' league mean, measured on main: oldFatigue)
            for (auto it = V.at("coachEndsPct").begin(); it != V.at("coachEndsPct").end(); ++it) {
                const std::string label = w.pd.tendencies[static_cast<std::size_t>(w.pd.tendency(it.key()))].label;
                add("staff", "Coaches at the low end of " + label + " (5 or less, %)", it.value()[0].get<double>(), 11, 22, 5, 35);
                add("staff", "Coaches at the high end of " + label + " (16 or more, %)", it.value()[1].get<double>(), 11, 22, 5, 35);
            }
            if (V.at("playerAggressionFirst").get<double>() >= 0)
                add("league", "Players' mean aggression, last season minus first", V.at("playerAggressionLast").get<double>() - V.at("playerAggressionFirst").get<double>(), -0.5, 0.5, -1.5, 1.5);
            // #13 staff loop (proposal 13's soak checks)
            if (V.contains("staff") && V.at("staff").contains("perYear")) {
                const Json& S = V.at("staff");
                auto py = [&](const char* k) { return S.at("perYear").value(k, 0.0); };
                add("staff", "Head coach changes a year", py("hcChanges"), 4, 8, 1, 14);
                add("staff", "Coordinator changes a year", py("coordChanges"), 15, 30, 5, 45);
                add("staff", "Mean head coach age", S.value("hcAge", -1.0), 50, 56, 45, 62);
                if (S.value("firstTimeHcAge", -1.0) > 0) add("staff", "First-time head coaches' mean age", S.value("firstTimeHcAge", -1.0), 42, 48, 38, 54);
                add("staff", "Head coaches who were pro players, last season (%)", S.value("hcProPctLast", -1.0), 20, 40, 5, 60);
                for (auto it = S.at("fitDrift").begin(); it != S.at("fitDrift").end(); ++it)
                    if (it.key() == "Head coach" || it.key() == "Offensive coordinator" || it.key() == "Defensive coordinator" || it.key() == "Position coach")
                        add("staff", "Mean role fit drift a season: " + it.key(), it.value().get<double>(), -0.05, 0.05, -0.15, 0.15);
                add("staff", "Pool top-ups (generated fill) a year", py("topUps"), 0, 10, -1e18, 30);
                add("staff", "Inflow: retired players a year", py("inflow:retiredPlayers"), 10, 20, 3, 35);
                add("staff", "Inflow: college coaches a year", py("inflow:college"), 25, 35, 15, 45);
                add("staff", "Inflow: young entrants a year", py("inflow:young"), 25, 35, 15, 45);
                for (auto it = S.at("payRatio").begin(); it != S.at("payRatio").end(); ++it)
                    add("staff", "Mean salary vs the table's typical: " + it.key() + " (x)", it.value().get<double>(), 0.8, 1.2, 0.6, 1.4);
                add("staff", "Clubs over the football staff budget (most in a season)", S.value("overBudgetMax", 0.0), 0, 0, -1e18, 0.5);
                add("staff", "Seats short of a club's staff list (most in a season)", S.value("shortSeatsMax", 0.0), 0, 0, -1e18, 0.5);
                add("staff", "Staff-hire picks awarded a year (clubs)", py("staffHirePicks"), 2, 8, 0, 15);
                add("staff", "People in the staff pool (mean)", S.value("pool", 0.0), 60, 250, 10, 600);
            }
            // #16 your career (proposal 16's soak checks)
            if (V.contains("seat") && V.at("seat").contains("perYear")) {
                const Json& S = V.at("seat");
                auto py = [&](const char* k) { return S.at("perYear").value(k, 0.0); };
                add("seat", "Seats opened a year (fired + retired + not renewed + left)", py("seatsOpened"), 3, 9, 1, 15);
                add("seat", "Warnings before every firing (%)", S.value("warnedPct", 100.0), 99.999, 100.001, 99.999, 100.001);
                if (S.value("retreadPct", -1.0) >= 0) add("seat", "New GMs who held a seat before (%)", S.value("retreadPct", -1.0), 20, 45, 5, 70);
                if (S.value("promotedPct", -1.0) >= 0) add("seat", "New GMs promoted from assistant GM or director (%)", S.value("promotedPct", -1.0), 40, 70, 15, 90);
                if (S.value("tenure", -1.0) >= 0) add("seat", "Mean GM tenure (seasons, terms that ended)", S.value("tenure", -1.0), 4.5, 8, 2.5, 11);
                if (S.value("rehiredPct", -1.0) >= 0) add("seat", "Fired GMs rehired within two cycles (%)", S.value("rehiredPct", -1.0), 25, 50, 5, 75);
                add("seat", "Seats left with an interim past the combine (most in a season)", S.value("pastCombineMax", 0.0), 0, 0, -1e18, 0.5);
                if (S.value("proxyInterviewedPct", -1.0) >= 0) {
                    add("seat", "User proxy: interviewed in the cycle he was fired (%)", S.value("proxyInterviewedPct", -1.0), 95, 100.001, 80, 100.001);
                    add("seat", "User proxy: hired within two cycles (%)", S.value("proxyHiredPct", -1.0), 99.999, 100.001, 95, 100.001);
                }
                if (S.value("carriedPct", -1.0) >= 0) add("seat", "A moved GM's club runs his philosophy (%)", S.value("carriedPct", -1.0), 99.999, 100.001, 90, 100.001);
                add("seat", "Final warnings a year", py("finalWarnings"), 0, 6, -1e18, 15);
                // #15 the owner model (group 9 M1; the brief's soak checks)
                auto pct = [&](const char* num, const char* den) { return py(den) > 0 ? 100.0 * py(num) / py(den) : -1.0; };
                if (py("firings") > 0) {
                    add("owner", "Mean GM tenure at firing (seasons)", py("owner:firedTenure") / py("firings"), 3, 6, 1.5, 9);
                    add("owner", "Firings where the worst area was not Winning (%)", pct("owner:firedWorstNotWinning", "firings"), 10, 35, 0, 60);
                    add("owner", "GMs fired in their first season (% of firings)", pct("owner:firedFirstSeason", "firings"), 0, 5, -1e18, 15);
                }
                if (py("owner:labels") > 0) {
                    add("owner", "End-of-season overall: Very high (%)", pct("owner:label:Very high", "owner:labels"), 5, 15, 1, 30);
                    add("owner", "End-of-season overall: High (%)", pct("owner:label:High", "owner:labels"), 20, 35, 10, 50);
                    add("owner", "End-of-season overall: Neutral (%)", pct("owner:label:Neutral", "owner:labels"), 30, 45, 15, 60);
                    add("owner", "End-of-season overall: Low (%)", pct("owner:label:Low", "owner:labels"), 10, 20, 3, 35);
                    add("owner", "End-of-season overall: Very low (%)", pct("owner:label:Very low", "owner:labels"), 3, 10, 0, 20);
                }
                if (py("owner:expN") > 0) {
                    add("owner", "Expectation accuracy: mean |wins - band middle|", py("owner:expAbs") / py("owner:expN"), 0, 2.5, -1e18, 3.5);
                    add("owner", "Teams above their band (%)", pct("owner:expAbove", "owner:expN"), 25, 45, 10, 60);
                    add("owner", "Teams in their band (%)", pct("owner:expIn", "owner:expN"), 15, 35, 5, 50);
                    add("owner", "Teams below their band (%)", pct("owner:expBelow", "owner:expN"), 30, 50, 15, 65);
                }
                if (py("owner:swapAsked") > 0) add("owner", "Swaps accepted (%)", pct("owner:swapAccepted", "owner:swapAsked"), 35, 60, 15, 80);
                if (py("owner:cultureN") > 0) add("owner", "Culture goals met (%)", pct("owner:cultureMet", "owner:cultureN"), 40, 65, 20, 85);
                add("owner", "Emergency meetings a season", py("owner:meetings"), 4, 10, 1, 18);
                add("owner", "Area meetings a season (one area Very low, overall not Low)", py("owner:areaMeetings"), 0, 8, -1e18, 16);
                // #49 the budget (group 9 M2)
                if (py("budget:seasons") > 0) {
                    const double teams = 32.0;
                    add("budget", "Big signing bonuses (3 %+ of the cap) a club, a season", py("budget:bigBonus") / teams, 1, 2, 0.2, 4);
                    double mx = 0;
                    for (auto it = S.at("perYear").begin(); it != S.at("perYear").end(); ++it)
                        if (it.key().rfind("budget:bigBonus:", 0) == 0) mx = std::max(mx, it.value().get<double>());
                    add("budget", "Big signing bonuses, the busiest club a season", mx, 0, 4, -1e18, 6);
                    if (py("budget:afterTitleN") > 0) add("budget", "Budget after a title (% on last year)", py("budget:afterTitleSum") / py("budget:afterTitleN"), 4, 12, -2, 20);
                    if (py("budget:afterLosingN") > 0) add("budget", "Budget after a losing season (% on last year)", py("budget:afterLosingSum") / py("budget:afterLosingN"), -9, -1, -15, 5);
                    add("budget", "Richest club's total / poorest's", py("budget:spread") / py("budget:seasons"), 1.0, 2.0, 1.0, 3.0);
                    add("budget", "Areas under their floor at the letter (a season)", py("budget:underFloor"), 0, 0, -1e18, 2);
                    add("budget", "Biggest carry-over, in level-4 projects", py("budget:carryProjects") / py("budget:seasons"), 0, 1, -1e18, 2);
                    add("budget", "Owner covers a short Staff area (a season, league)", py("budget:ownerCoveredSeat"), 0, 12, -1e18, 40);
                }
                // #49 B7 sponsors (group 9 M3)
                if (py("sponsor:choices") > 0) {
                    add("sponsor", "Sponsor choices: the safe offer (%)", pct("sponsor:safe", "sponsor:choices"), 20, 60, 5, 85);
                    add("sponsor", "Sponsor choices: none taken (%)", pct("sponsor:none", "sponsor:choices"), 0, 5, -1e18, 15);
                    add("sponsor", "Sponsor money a club, a season ($M)", py("sponsor:moneyM") / 32.0, 4, 20, 1, 35);
                    int kinds = 0;
                    for (auto it = S.at("perYear").begin(); it != S.at("perYear").end(); ++it) kinds += it.key().rfind("sponsor:took:", 0) == 0 && it.value().get<double>() > 0;
                    add("sponsor", "Offer types taken over the run (of 21)", kinds, 15, 21, 10, 21);
                    if (py("sponsor:fanHits") > 0)
                        add("sponsor", "A fan hit's cost over its seasons (2027 $M)", py("sponsor:fanCostM") / py("sponsor:fanHits"), 8, 40, 2, 60);
                }
                // #78 facilities (group 9 M4)
                if (py("fac:parts") > 0) {
                    static const char* kWords[] = {"Outdated", "Basic", "Good", "Excellent", "State of the art"};
                    for (int lv = 1; lv <= 5; ++lv)
                        add("facilities", std::string("Parts at ") + kWords[lv - 1] + " (%)", pct(("fac:word:" + std::to_string(lv)).c_str(), "fac:parts"), 3, 45, 0.5, 70);
                    if (py("fac:meanN") > 0) add("facilities", "League mean level (1-5; Good = 3)", py("fac:mean") / py("fac:meanN"), 2.6, 3.6, 2.0, 4.2);
                    if (py("fac:poorN") > 0) add("facilities", "Poor-market clubs with half their parts Good or better (%)", pct("fac:poorGood", "fac:poorN"), 30, 100, 10, 100);
                    if (py("fac:winGapN") > 0) add("facilities", "Win share, best 8 facilities minus worst 8 (points)", 100.0 * py("fac:winGap") / py("fac:winGapN"), 0, 15, -15, 25);
                    add("facilities", "Clubs overspent on Facilities at the new year (a season)", py("fac:overspent"), 0, 0, -1e18, 2);
                    add("facilities", "Upgrades a club, a season", py("fac:upgrades") / 32.0, 0.5, 3, 0.1, 5);
                    add("facilities", "Renovations a club, a season", py("fac:renovations") / 32.0, 1, 8, 0.2, 12);
                    add("facilities", "Parts that aged a step, a club a season", py("fac:aged") / 32.0, 0.5, 6, -1e18, 10);
                    add("facilities", "Upkeep a club, a season (2027 $M)", py("fac:upkeepM") / 32.0, 20, 45, 10, 60);
                }
                // group 10 M1: the league timeline (one of each calendar event a league year; no rule changes until #18's votes)
                add("timeline", "Annual meetings a season", py("tl:annual_meeting"), 0.9, 1.1, 0.8, 1.2);
                add("timeline", "Cap projections (December) a season", py("tl:cap_projection"), 0.9, 1.1, 0.8, 1.2);
                add("timeline", "Cap days a season", py("tl:cap_day"), 0.9, 1.1, 0.8, 1.2);
                add("timeline", "Black Mondays a season", py("tl:black_monday"), 0.9, 1.1, 0.8, 1.2);
                add("timeline", "New league years with rule changes in force (a season; #18's votes)", py("tl:rules_in_force"), 0, 1, -1e18, 1.001);
                // group 10 M2 (#17): how the cap grows. The model alone over 50 seasons x 20 seeds (its shape), then this league
                if (w.businessData.contains("capEconomy") && w.capEco.ready) {
                    const Json& CE = w.businessData.at("capEconomy");
                    std::vector<double> gs;
                    int flat = 0, big = 0, third = 0, repeats = 0, pairs = 0, falls = 0;
                    std::set<std::string> cats;
                    std::vector<int> lens;
                    for (int seed = 1; seed <= 20; ++seed) {
                        const auto run = cap_model_run(CE, static_cast<std::uint64_t>(seed) * 7919u, 50, &lens);
                        for (std::size_t i = 0; i < run.size(); ++i) {
                            gs.push_back(run[i].growth);
                            flat += run[i].type == "flat";
                            big += run[i].type == "big";
                            falls += run[i].growth < 0;
                            if (!run[i].tvCategory.empty()) cats.insert(run[i].tvCategory);
                            if (i >= 2 && run[i].type != "normal" && run[i].type == run[i - 1].type && run[i].type == run[i - 2].type) ++third;
                            if (i >= 1) {
                                ++pairs;
                                repeats += std::lround(run[i].growth * 1000) == std::lround(run[i - 1].growth * 1000);
                            }
                        }
                    }
                    double m = 0, v = 0;
                    for (double g : gs) m += g;
                    m /= static_cast<double>(gs.size());
                    for (double g : gs) v += (g - m) * (g - m);
                    const double sd = std::sqrt(v / static_cast<double>(gs.size()));
                    const double n = static_cast<double>(gs.size());
                    add("cap", "Model: mean cap growth (%, 50 seasons x 20 seeds)", 100 * m, 5, 7, 4, 8);
                    add("cap", "Model: growth's standard deviation (points)", 100 * sd, 3, 5, 2, 7);
                    add("cap", "Model: flat years (%)", 100 * flat / n, 10, 20, 5, 30);
                    add("cap", "Model: big years (%)", 100 * big / n, 15, 25, 8, 35);
                    add("cap", "Model: a 3rd flat or big year in a row (% of seasons)", 100 * third / n, 0, 2.5, -1e18, 6);
                    add("cap", "Model: seasons the cap fell", falls, 0, 0, -1e18, 0);
                    add("cap", "Model: back-to-back seasons with the same growth to 0.1 % (% of pairs)", 100.0 * repeats / std::max(1, pairs), 0, 3, -1e18, 10);
                    int lmin = 99, lmax = 0;
                    double lsum = 0;
                    for (int l : lens) { lmin = std::min(lmin, l); lmax = std::max(lmax, l); lsum += l; }
                    if (!lens.empty()) {
                        add("cap", "Model: TV deal length, mean seasons (5-11 each)", lsum / static_cast<double>(lens.size()), 7, 9, 5, 11);
                        add("cap", "Model: TV deals outside 5-11 seasons", (lmin < 5) + (lmax > 11), 0, 0, -1e18, 0);
                    }
                    add("cap", "Model: TV jump categories seen (of 4)", static_cast<double>(cats.size()), 4, 4, 3, 4);
                    // this league's run
                    int fell = 0, seasons = 0;
                    double runSum = 0;
                    for (auto it = w.capBySeason.begin(); it != w.capBySeason.end(); ++it) {
                        auto nx = std::next(it);
                        if (nx == w.capBySeason.end()) break;
                        fell += nx->second < it->second;
                        runSum += static_cast<double>(nx->second) / static_cast<double>(it->second) - 1.0;
                        ++seasons;
                    }
                    add("cap", "League: seasons the cap fell", fell, 0, 0, -1e18, 0);
                    if (seasons > 0) add("cap", "League: mean cap growth over the run (%)", 100.0 * runSum / seasons, 3.5, 9, 0, 15);
                    add("cap", "League: TV deals signed a season", py("tl:tv_deal"), 0.05, 0.25, -1e18, 0.5);
                    add("cap", "League: teams short of the cash floor, a 4-season block", 4.0 * py("capFloorMiss"), 0, 2, -1e18, 6);
                    if (py("cap:flatTeams") > 0 && py("cap:otherTeams") > 0)
                        add("cap", "League: front-load moves a team, flat year ahead / otherwise", (py("cap:flatMoves") / py("cap:flatTeams")) / std::max(1e-9, py("cap:otherMoves") / py("cap:otherTeams")), 1.0, 10, 0.5, 1e18);
                    if (py("cap:seasonBeforeJump") > 0 && py("cap:seasonAfterJump") > 0)
                        add("cap", "League: core extensions in the season before a TV jump / the season after", (py("cap:coreExtBefore") / py("cap:seasonBeforeJump")) / std::max(1e-9, py("cap:coreExtAfter") / py("cap:seasonAfterJump")), 1.0, 10, 0.5, 1e18);
                }
                // group 10 M3 (#83): the league office. The ruling model alone (strict vs lenient, the range used), then this league
                if (w.office.ready) {
                    const Json& O = w.dir.cached("league/office.json");
                    auto model = [&](int strict, std::map<int, int>* lengths) {
                        Rng r(8300 + static_cast<std::uint64_t>(strict), 1);
                        double sum = 0;
                        for (int i = 0; i < 2000; ++i) {
                            RulingInput in;
                            in.kind = "conduct";
                            in.strictness = strict;
                            in.consistency = 10;
                            const RulingOutcome o = office_ruling(O, in, r);
                            sum += o.games;
                            if (lengths) (*lengths)[o.games]++;
                        }
                        return sum / 2000.0;
                    };
                    std::map<int, int> lens;
                    const double lenient = model(4, nullptr), strict = model(17, nullptr);
                    model(10, &lens);
                    int least = 2000;
                    for (int g = 1; g <= 3; ++g) least = std::min(least, lens.count(g) ? lens.at(g) : 0);
                    add("office", "Model: conduct games, a strict commissioner (17) over a lenient one (4)", strict / std::max(1e-9, lenient), 1.3, 3, 1.05, 1e18);
                    add("office", "Model: the least-used conduct length (1-3 games) at an even-handed one (% of rulings)", 100.0 * least / 2000.0, 10, 60, 3, 1e18);
                    // the band: Rob's rates over this league's professionalism spread (about 80 a season, near 3 % of rostered players)
                    add("office", "League incidents a season", py("office:incidents"), 30, 110, 10, 170);
                    if (py("office:expected") > 0) add("office", "League incidents over the professionalism curve's expectation", py("office:incidents") / py("office:expected"), 0.8, 1.2, 0.6, 1.5);
                    add("office", "League incidents by players at professionalism 18+", py("office:incidents18"), 0, 0, -1e18, 0);
                    if (py("office:incidents") > 0) add("office", "League incidents in the offseason (%)", 100.0 * py("office:offseasonIncidents") / py("office:incidents"), 30, 60, 15, 75);
                    const double c1 = py("office:conductGames1"), c2 = py("office:conductGames2"), c3 = py("office:conductGames3"), cn = c1 + c2 + c3;
                    // one commissioner may skip an end of the range (a strict one rarely gives 1 game): watched, never failed; the
                    // model row above checks the spread
                    if (cn > 0) add("office", "Conduct suspensions this run: the least-used length of 1-3 games (% of them)", 100.0 * std::min({c1, c2, c3}) / cn, 10, 60, -1e18, 1e18);
                    const double nSeasons = static_cast<double>(std::max<std::size_t>(1, w.history.size()));
                    if (py("office:conductStrictN") * nSeasons >= 10 && py("office:conductLenientN") * nSeasons >= 10)
                        add("office", "Conduct games: strict eras (11+) over lenient (10 or less)", (py("office:conductStrictGames") / py("office:conductStrictN")) / std::max(1e-9, py("office:conductLenientGames") / py("office:conductLenientN")), 1.1, 3, 0.95, 1e18);
                    add("office", "New commissioners a season", py("office:newCommissioner"), 0, 0.2, -1e18, 0.5);
                    add("office", "Owners' votes on the commissioner a season", py("office:votes"), 0, 0.15, -1e18, 0.4);
                    if (py("office:approvalN") > 0) add("office", "Owners' approval of the commissioner, mean (0-100)", py("office:approvalSum") / py("office:approvalN"), 35, 80, 20, 95);
                }
                // group 10 M5 (#84): the spring league. Returns, starters and late bloomers are counted at the next new
                // league year, so a run's first season shows none; short runs watch them only.
                if (w.spring.ready) {
                    const bool longRun = w.history.size() >= 10;
                    const double perSpring = py("spring:seasons") > 0 ? 1.0 / py("spring:seasons") : 0.0;
                    if (perSpring > 0) {
                        // rosters of 48 plus those who replace players an FLA team signs (a real spring team uses 55-60 a season)
                        add("spring", "Spring league players who played a game, a spring (8 rosters of 48 plus replacements)", py("spring:players") * perSpring, 250, 480, 120, 560);
                        add("spring", "Spring players signed by FLA teams during the spring", py("spring:signedDuring") * perSpring, 5, 60, -1e18, 1e18);
                    }
                    add("spring", "Spring players back in the FLA a season (signed and played, or on a roster)", py("spring:returns"), 20, 100, longRun ? 2 : -1e18, longRun ? 150 : 1e18);
                    add("spring", "Spring players who became FLA starters within 3 seasons, a season", py("spring:starters"), 0.5, 8, longRun ? 0.1 : -1e18, longRun ? 20 : 1e18);
                    add("spring", "Late bloomers from the spring league a decade", 10.0 * py("spring:bloomers"), 2, 10, longRun ? 0.5 : -1e18, longRun ? 25 : 1e18);
                }
                // group 10 M6 (#23): identities. Every slot wears exactly one identity every season of the run (history
                // and the almanac stay continuous); every shipped and pool name passes the name check; AI rebrands about
                // one every 10-15 seasons; a rebrand (the soak's, in year 3 by default) dips hardcore fans, who come
                // back within 2-3 seasons, and sells new jerseys.
                if (w.brand.ready) {
                    const bool longRun = w.history.size() >= 10;
                    int gaps = 0;
                    for (const auto& t : w.L.teams)
                        for (const auto& s : w.history) {
                            int n = 0;
                            for (const auto& e : w.brand.teams.at(t.id).eras) n += e.from <= s.season && (e.to == 0 || s.season <= e.to);
                            gaps += n != 1;
                        }
                    add("brand", "Slot-seasons without exactly one identity (history continuous)", gaps, 0, 0, -1e18, 0);
                    add("brand", "Shipped and pool team names failing the name check", static_cast<double>(name_check(w.dir).size()), 0, 0, -1e18, 0);
                    add("brand", "AI rebrands a decade (unveiled)", 10.0 * py("brand:aiUnveiled"), 0.3, 2, -1e18, longRun ? 5 : 1e18);
                    for (const auto& v : w.brand.watch) {
                        const std::string who = " (" + w.L.team(v.team).fullName + ", " + std::to_string(v.season) + ")";
                        if (v.hardcoreGap.count(v.season))
                            add("brand", "Rebrand: hardcore satisfaction vs the league, its first season, change from before" + who,
                                v.hardcoreGap.at(v.season) - v.hardcoreGap0, -20, -2, -1e18, 1e18);
                        if (v.hardcoreGap.count(v.season + 2))
                            add("brand", "Rebrand: hardcore satisfaction vs the league, 3rd season, change from before (recovered)" + who,
                                v.hardcoreGap.at(v.season + 2) - v.hardcoreGap0, -5, 5, -12, 12);
                        if (v.merchRatio0 > 0 && v.merchRatio.count(v.season))
                            add("brand", "Rebrand: merchandise vs the league, its first season over the season before" + who,
                                v.merchRatio.at(v.season) / v.merchRatio0, 1.03, 1.35, -1e18, 1e18);
                    }
                }
                // #132 the schedule review (proposal 132's soak checks; bands marked placeholder are to tune)
                if (py("sch:seasons") > 0) {
                    const double seasons = py("sch:seasons");
                    const int cap = w.L.schedule.slots.is_object() ? w.L.schedule.slots.value("primetimeCap", 5) : 5;
                    add("schedule", "Teams not playing a division rival twice (a season)", py("sch:divTwiceBad"), 0, 0, -1e18, 0);
                    add("schedule", "Teams off the home split (9 / 8 alternating by conference; a season)", py("sch:nineEightBad"), 0, 0, -1e18, 0);
                    add("schedule", "Teams without a division game in weeks 1-2 or the last two (a season)", py("sch:divEdgeBad"), 0, 0, -1e18, 0);
                    add("schedule", "Road-block problems: European trips not in blocks (a season)", py("sch:roadBlockBad"), 0, 0, -1e18, 0);
                    add("schedule", "Seasons the solver fell short of a schedule rule (%)", 100.0 * py("sch:shortfall") / seasons, 0, 0, -1e18, 0);
                    add("schedule", "Thursday games, most a team plays (mean over seasons)", py("sch:thursdayMax") / seasons, 0, 1, -1e18, 1);
                    add("schedule", "Second Thursdays or road Thursdays after a road game (a season)", py("sch:thursdayBad"), 0, 0, -1e18, 0);
                    add("schedule", "Primetime games over the cap (a season)", py("sch:primetimeBad"), 0, 0, -1e18, 0);
                    add("schedule", "Primetime games, most a team (mean over seasons; placeholder band)", py("sch:primetimeMax") / seasons, 3, cap, -1e18, cap);
                    add("schedule", "Primetime games, fewest a team (mean over seasons; placeholder band)", py("sch:primetimeMin") / seasons, 0, 3, -1e18, 1e18);
                    add("schedule", "Short weeks, most a team (mean over seasons; placeholder band)", py("sch:shortWeeksMax") / seasons, 0, 2, -1e18, 4);
                    add("schedule", "Rest differential spread across teams, days (max - min; placeholder band)", py("sch:restSpread") / seasons, 0, 14, -1e18, 28);
                    if (py("sch:sosSeasons") > 0)
                        add("schedule", "Strength of schedule spread, last season's win share (max - min; placeholder band)", py("sch:sosSpread") / py("sch:sosSeasons"), 0.05, 0.3, -1e18, 0.45);
                    add("schedule", "Teams flagged by the fairness report (a season; placeholder band)", py("sch:flagged") / seasons, 0, 4, -1e18, 10);
                    add("schedule", "Flex moves into Sunday night a season", py("sch:flex") / seasons, 0, 4, -1e18, 8);
                }
                // the rotation's cycles: every own-conference division over 3 seasons, every other-conference division over 4
                {
                    std::vector<const Schedule*> rot;
                    for (const auto& s : w.history)
                        if (s.schedule.method == "rotation") rot.push_back(&s.schedule);
                    for (int span : {3, 4}) {
                        const std::string kind = span == 3 ? "conference_rotation" : "interconference_rotation";
                        if (static_cast<int>(rot.size()) < span) continue;
                        double missing = 0;
                        int windows = 0;
                        for (std::size_t i = 0; i + static_cast<std::size_t>(span) <= rot.size(); ++i, ++windows)
                            for (const auto& t : w.L.teams) {
                                std::set<std::string> met;
                                for (int k = 0; k < span; ++k)
                                    for (const Game* g : rot[i + static_cast<std::size_t>(k)]->games_of(t.id))
                                        if (g->kind == kind) met.insert(w.L.team(g->home == t.id ? g->away : g->home).divisionId);
                                missing += static_cast<int>(met.size()) < span ? 1 : 0;
                            }
                        add("schedule", span == 3 ? "Teams missing an own-conference division over 3 seasons (a window)" : "Teams missing an other-conference division over 4 seasons (a window)",
                            windows ? missing / windows : 0.0, 0, 0, -1e18, 0);
                    }
                }
                // #103 / #106 (register #101): the league news's budget moves and ribbon cuttings a season
                {
                    const bool longRun = w.history.size() >= 10;
                    if (py("budget:seasons") > 0) add("news", "Owner budget news a season (#103)", py("news:budget"), 3, 6, longRun ? 1 : -1e18, 1e18);
                    add("news", "Ribbon-cutting news a season (#106)", py("news:ribbon"), 3, 8, longRun ? 1 : -1e18, longRun ? 12 : 1e18);
                }
                // #86 (register #86): settled trades judged in hindsight; the GMs' ties they moved
                if (w.tradeHistory.settled > 0) {
                    const TradeHistoryState& th = w.tradeHistory;
                    add("trades", "Lopsided settled trades, share (#86: a minority, under about 20 %; placeholder)", static_cast<double>(th.lopsided) / th.settled, 0, 0.2, -1e18, 0.35);
                    std::size_t all = 0, burned = 0;
                    for (const auto& [k, t] : w.ties)
                        for (const auto& r : t.lasting) {
                            ++all;
                            burned += r.kind == "trade_fleeced";
                        }
                    if (all > 0) add("trades", "Tie reasons from lopsided trades, share of all (#86: a small share; placeholder under 2 %)", static_cast<double>(burned) / all, 0, 0.02, -1e18, 0.05);
                }
                // #104 / #105 (register #104): new stadiums, relocations, budgets during builds, season-ticket renewals
                if (w.stadiums.ready) {
                    const bool longRun = w.history.size() >= 10;
                    const double seasons = static_cast<double>(std::max<std::size_t>(1, w.history.size()));
                    add("stadium", "New stadiums announced a decade (about one every 2-3 seasons)", 10.0 * py("stadium:announced"), 3.3, 5, longRun ? 1 : -1e18, longRun ? 9 : 1e18);
                    add("stadium", "Relocations this run (a few in a long save at most)", py("reloc:moves") * seasons, 0, 3, -1e18, 6);
                    add("stadium", "Your team moved by its owner", py("reloc:yoursOwner") * seasons, 0, 0, -1e18, 0);
                    if (py("stadium:buildLetters") > 0) {
                        add("stadium", "Budgets during builds: every ceiling's cut (%)", 100.0 * py("stadium:buildCeilingCut") / py("stadium:buildLetters"), 4, 15, 0, 25);
                        add("stadium", "Budgets during builds: Players ceiling's room over its floor (2027 $M)", py("stadium:buildPlayersRoomM") / py("stadium:buildLetters"), 5, 1e18, 0.5, 1e18);
                    }
                    if (py("st:teams") > 0) add("tickets", "Season-ticket renewal, league mean (%)", 100.0 * py("st:renewSum") / py("st:teams"), 80, 95, 60, 99);
                    if (py("st:badN") > 0) {
                        const double hc = 100.0 * py("st:badHardcore") / py("st:badN"), fw = 100.0 * py("st:badFairweather") / py("st:badN");
                        add("tickets", "Season-ticket renewal in a bad year: hardcore (%)", hc, 90, 100, 80, 100);
                        add("tickets", "Season-ticket renewal in a bad year: fair-weather (%)", fw, 40, 80, 20, 90);
                        add("tickets", "Season-ticket renewal in a bad year: hardcore over fair-weather (points)", hc - fw, 10, 50, 5, 1e18);
                    }
                    if (py("st:teams") > 0) add("tickets", "Clubs with a waiting list (%)", 100.0 * py("st:waitingTeams") / py("st:teams"), 15, 70, 0, 100);
                }
                // group 10 M4 (#18): the committee, schedule changes, scheme trends, dynasties
                if (w.committee.ready) {
                    const std::size_t nS = w.history.size();
                    const bool longRun = nS >= 10; // short runs: watched only (a few meetings)
                    if (py("cm:publish") > 0) add("committee", "Proposals drafted a year", py("cm:drafted") / py("cm:publish"), 2, 4, 1, 5);
                    add("committee", "Changes passed a decade", 10.0 * py("cm:passed"), 3, 8, longRun ? 0.5 : -1e18, longRun ? 14 : 1e18);
                    if (py("cm:meetings") > 0) add("committee", "Annual meetings with no change passed (%)", 100.0 * py("cm:noPass") / py("cm:meetings"), 10, 90, -1e18, 1e18);
                    add("committee", "Flip-backs within 5 seasons (per 30 seasons)", 30.0 * py("cm:flipBack"), 0, 1, -1e18, 2);
                    if (py("cm:ppgSeasons") > 0) {
                        add("committee", "League scoring, points a team-game", py("cm:ppgSum") / py("cm:ppgSeasons"), 20, 26, 17, 29);
                        add("committee", "Seasons with league scoring outside 20-26 (%)", 100.0 * py("cm:ppgOut") / py("cm:ppgSeasons"), 0, 20, -1e18, 50);
                        add("committee", "Regular-season ties a season", py("cm:ties") / py("cm:ppgSeasons"), 0, 3, -1e18, 6);
                    }
                    add("committee", "International games a season", py("cm:intl"), 0, 4, -1e18, 8);
                    add("committee", "International games breaking the road-block rule (#132)", py("cm:travelBad"), 0, 0, -1e18, 0);
                    // scheme families by season (the State of the League's counts)
                    std::vector<std::pair<int, std::map<std::string, int>>> shares;
                    std::map<int, std::string> champOff;
                    for (const auto& [s, j] : w.committee.schemeSeasons) {
                        if (!j.contains("offence")) continue;
                        std::map<std::string, int> m;
                        for (const auto& [f, x] : j.at("offence").items()) m[f] = x.value("teams", 0);
                        shares.push_back({s, m});
                        if (j.contains("champOff")) champOff[s] = j.at("champOff").get<std::string>();
                    }
                    if (!shares.empty()) {
                        const double teams = static_cast<double>(w.L.teams.size());
                        int streak = 0, longHeld = 0, thin = 0;
                        std::string held;
                        double topSum = 0;
                        for (const auto& [s, m] : shares) {
                            auto top = std::max_element(m.begin(), m.end(), [](const auto& a, const auto& b) { return a.second < b.second; });
                            topSum += top->second / teams;
                            if (top->second / teams > 0.5) {
                                streak = top->first == held ? streak + 1 : 1;
                                held = top->first;
                                if (streak > 5) ++longHeld;
                            } else streak = 0, held.clear();
                            int big = 0;
                            for (const auto& [f, n] : m) big += n >= 3;
                            thin += big < 3;
                        }
                        add("schemes", "Largest offensive family's share, mean (%)", 100.0 * topSum / shares.size(), 20, 45, 10, 60);
                        add("schemes", "Seasons an offensive family held 50 %+ past its 5th straight season", longHeld, 0, 0, -1e18, 2);
                        if (teams >= 24) add("schemes", "Seasons with fewer than 3 offensive families at 3+ clubs (%)", 100.0 * thin / shares.size(), 0, 0, -1e18, 10);
                        double rise = 0;
                        int rn = 0;
                        for (const auto& [s, f] : champOff) {
                            const auto at = [&](int season) -> double {
                                for (const auto& [x, m] : shares)
                                    if (x == season) return m.count(f) ? m.at(f) / teams : 0.0;
                                return -1;
                            };
                            const double a = at(s), b = at(s + 3);
                            if (a >= 0 && b >= 0) { rise += 100.0 * (b - a); ++rn; }
                        }
                        if (rn) add("schemes", "Champion's offensive family: share 3 seasons later minus at the title (points)", rise / rn, 0, 15, -1e18, 1e18);
                    }
                    // #123 scheme eras (long saves: judged from 20 seasons, watched below)
                    {
                        const std::vector<SchemeEra> eras = all_eras(w);
                        const std::vector<EraSeason> rows = era_seasons(w);
                        const bool eraRun = rows.size() >= 20;
                        int detected = 0, closed = 0;
                        double len = 0;
                        for (const auto& e : eras) {
                            if (e.seeded) continue;
                            ++detected;
                            if (e.to) { ++closed; len += e.to - e.from + 1; }
                        }
                        if (!rows.empty()) add("eras", "Eras a 50 seasons (save's own)", 50.0 * detected / rows.size(), 3, 1e18, rows.size() >= 50 ? 1 : -1e18, 1e18);
                        if (closed) add("eras", "Era length, seasons (ended eras)", len / closed, 5, 15, eraRun ? 3 : -1e18, eraRun ? 25 : 1e18);
                        int run = 0, longest = 0;
                        std::string held;
                        for (const auto& r : rows) {
                            std::string top;
                            for (const auto* m : {&r.offence, &r.defence})
                                for (const auto& [f, x] : *m)
                                    if (x > 0.5) top = (m == &r.offence ? "o:" : "d:") + f;
                            run = !top.empty() && top == held ? run + 1 : top.empty() ? 0 : 1;
                            held = top;
                            longest = std::max(longest, run);
                        }
                        if (!rows.empty()) add("eras", "Longest run of one family above 50 % of the clubs (seasons)", longest, 0, 10, -1e18, 15);
                        // the era index's centre in every era (and transition year) with sim stats
                        double worst = 0;
                        bool any = false;
                        for (const char* stat : {"pass_yards", "rush_yards", "rec_yards", "sacks"})
                            for (const auto& [id, m] : era_index_centres(w, stat)) { worst = std::max(worst, std::abs(m - 100.0)); any = true; }
                        if (any) add("eras", "Era index: largest gap of an era's mean from 100 (pass, rush, receiving yards, sacks)", worst, 0, 5, -1e18, 15);
                    }
                    // dynasties (#18 section 9; targets with #20)
                    if (!w.history.empty()) {
                        int run = 0, longest = 0;
                        std::string prev;
                        std::map<std::string, int> titles;
                        for (const auto& h : w.history) {
                            const std::string& c = h.bracket.champion;
                            if (c.empty()) continue;
                            titles[c]++;
                            run = c == prev ? run + 1 : 1;
                            prev = c;
                            longest = std::max(longest, run);
                        }
                        int most = 0;
                        for (const auto& [t, n] : titles) most = std::max(most, n);
                        add("dynasty", "Longest run of titles by one club", longest, 1, 3, -1e18, 5);
                        if (nS >= 10) add("dynasty", "Titles by the most successful club (% of seasons)", 100.0 * most / nS, 5, 30, -1e18, 50);
                    }
                }
                add("seat", "Executives of the Year named (a season)", py("eoyNamed"), 1, 1, 0.999, 1.001);
            }
            // #71 one person page
            if (V.contains("people")) {
                const Json& P = V.at("people");
                add("people", "Quick cards that build, every person (%)", P.value("cardsPct", -1.0), 99.999, 100.001, 99.999, 100.001);
                add("people", "Full pages that build, an even sample (%)", P.value("pagesPct", -1.0), 99.999, 100.001, 99.999, 100.001);
                if (P.value("retiredKeptPct", -1.0) >= 0) add("people", "Retired players who keep a page (%)", P.value("retiredKeptPct", -1.0), 99.999, 100.001, 99.999, 100.001);
            }
            // #119 the Hall of Fame (proposal 119's soak checks; read straight from the hall)
            if (const Json H = hall_soak_report(w); H.value("votes", 0) > 0) {
                add("hall", "Inducted a season (0-4, about 2)", H.value("perYear", -1.0), 1, 3, 0, 4);
                add("hall", "Most inducted in one season (at most 4)", H.value("maxYear", 0.0), 0, 4, -1e18, 4.001);
                if (H.value("longCareerOneIn", -1.0) > 0) add("hall", "Long-career players per one inducted (about 200)", H.value("longCareerOneIn", -1.0), 100, 400, 30, 2000);
                if (H.value("longServingGmsInductedPct", -1.0) >= 0)
                    add("hall", "Long-serving GMs (10+ seasons) inducted (%; not every one)", H.value("longServingGmsInductedPct", -1.0), 0, 60, -1e18, 99.999);
                if (H.value("contributorsTitlesAwardsIn", -1.0) >= 0 && H.value("contributorsTitlesAwardsOut", -1.0) >= 0)
                    add("hall", "Contributors' titles + Executive of the Year, inducted minus not (titles and awards dominate)",
                        H.value("contributorsTitlesAwardsIn", 0.0) - H.value("contributorsTitlesAwardsOut", 0.0), 1, 1e18, 0, 1e18);
                // no position shut out over 30 seasons (judged only once 30 votes have run)
                if (H.value("votes", 0) >= 30) {
                    int shut = 0;
                    for (const char* g : {"QB", "RB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S"}) shut += H.at("playersByGroup").value(g, 0) == 0;
                    add("hall", "Position groups with no inductee over 30+ seasons", shut, 0, 0, -1e18, 0.5);
                }
            }
            // #99 the "just hired" start (soak over many starts: seat counts keyed by the start's season)
            {
                double starts = 0, openings = 0, offered = 0, offers = 0, weaker = 0, interviews = 0;
                for (const auto& [season, m] : w.seatSoak) {
                    auto g = [&](const char* k) { return m.count(k) ? m.at(k) : 0.0; };
                    starts += g("jhStarts"); openings += g("jhOpenings"); offered += g("jhOffered"); offers += g("jhOffers"); weaker += g("jhOffersWeaker");
                    interviews += g("jhInterviews");
                }
                if (starts > 0) {
                    add("seat", "Just hired: openings on Black Monday (3+)", openings / starts, 3, 1e18, 3, 1e18);
                    add("seat", "Just hired: interviews in the first cycle (2+)", interviews / starts, 2, 1e18, 2, 1e18);
                    add("seat", "Just hired: starts with an offer in the first cycle (%)", 100.0 * offered / starts, 99.999, 100.001, 99.999, 100.001);
                    if (offers > 0) add("seat", "Just hired: offers from the weaker half of the league (%; skews weak)", 100.0 * weaker / offers, 55, 100.001, 40, 100.001);
                }
            }
            if (V.at("coachFatigueMult").get<double>() >= 0) {
                const double old = w.dir.cached("players/tendencies.json").at("coaches").value("oldFatigue", 1.0);
                add("league", "Practice fatigue from coaching, league mean (x)", V.at("coachFatigueMult").get<double>(), old * 0.99, old * 1.01, old * 0.97, old * 1.03);
            }
            add("league", "Needs filled twice in one week, in season (a season)", V.at("doubleFillsPerSeason").get<double>(), 0, 10, -1e18, 200);
        }
        // Answers (#9 section 3; Rob's soak check): the AI reads players at its GM's quantile of the band
        if (const Json A = acquisition_report(w); A.value("seasons", 0) > 0) {
            add("fog", "Waiver claims a season (about 230)", A.at("claimsPerSeason").get<double>(), 180, 280, 60, 600);
            add("fog", "Trades a season (about 90)", A.at("tradesPerSeason").get<double>(), 75, 110, 30, 200);
            add("fog", "Claimed or traded-for players worse than the acquiring team's read (%)", A.at("worsePct").get<double>(), 30, 60, 5, 85);
            const Json& ag = A.at("byGm").at("aggressive");
            const Json& ca = A.at("byGm").at("cautious");
            add("fog", "Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers)",
                ag.at("claimsPerTeamSeason").get<double>() + ag.at("tradedForPerTeamSeason").get<double>() - ca.at("claimsPerTeamSeason").get<double>() -
                    ca.at("tradedForPerTeamSeason").get<double>(), 0.5, 1e18, -1e18, 1e18);
            add("fog", "Worse than the read (%): aggressive fifth minus cautious fifth (more misses)", ag.at("worsePct").get<double>() - ca.at("worsePct").get<double>(), 5, 1e18, -1e18, 1e18);
        }
        // Answers 5: do the likelihood words come true? (week-9 predictions against what happened)
        for (const char* kind : {"market", "declare"}) {
            const std::string key = std::string(kind) + "Outcome";
            double pred = 0, hit = 0, hiN = 0, hiHit = 0, loN = 0, loHit = 0;
            int n = 0;
            for (const Json* r : fr)
                if (r->contains(key))
                    for (const auto& x : r->at(key)) {
                        const double c = x[0].get<double>();
                        const int o = x[1].get<int>();
                        pred += c;
                        hit += o;
                        ++n;
                        if (c >= 0.65) { ++hiN; hiHit += o; }
                        if (c < 0.35) { ++loN; loHit += o; }
                    }
            if (n < 20) continue;
            const std::string what = std::string(kind) == "market" ? "Reaching the market" : "Declaring";
            add("fog", what + ": mean chance shown minus the share that happened (points)", 100.0 * (pred - hit) / n, -8, 8, -25, 25);
            if (hiN >= 5 && loN >= 5)
                add("fog", what + ": Likely-or-more come true minus Unlikely-or-less (points)", 100.0 * (hiHit / hiN - loHit / loN), 40, 100, 10, 100);
        }
        if (favg("reopen", [](const Json&) { return 1.0; }) > 0) {
            add("fog", "Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+)", favg("reopen", [](const Json& x) { return x.value("meanError", 0.0); }), 2, 6, 1, 1e18);
            add("fog", "Narrowest own potential band (never exact: 4+)", favg("reopen", [](const Json& x) { return x.value("narrowestPotential", 0.0); }), 4, 30, 4, 1e18);
        }
    }
    add("health", "Mean overall of rostered players", avg([](const Json& s) { return s.at("meanOverall").get<double>(); }), 60, 72);
    add("health", "Rostered players rated 90+", avg([](const Json& s) { return s.at("n90").get<double>(); }), 20, 80);
    // ---- the progression rebuild (#2 sections 5, 8, 11; progression.md section 12; #33; #3)
    {
        std::vector<const Json*> cr;
        for (const auto& [y, r] : w.classReports) cr.push_back(&r);
        auto cavg = [&](auto get) { std::vector<double> v; for (const Json* r : cr) v.push_back(get(*r)); return mean(v); };
        auto bandv = [&](const char* b, const char* k) { return cavg([&](const Json& r) { return r.at("bands").contains(b) ? r.at("bands").at(b).value(k, 0.0) : 0.0; }); };
        auto outc = [&](const char* b, const char* k) { return cavg([&](const Json& r) { return r.at("bands").contains(b) ? r.at("bands").at(b).at("outcomesPct").value(k, 0.0) : 0.0; }); };
        if (!cr.empty()) {
            add("draft", "Rookie overall, round 1 (median; #2 about 69, arrivals 60-79)", bandv("r1", "overallMedian"), 66, 72, 58, 80);
            add("draft", "Rookie overall potential, round 1 (median; about 84)", bandv("r1", "potentialMedian"), 81, 87, 75, 92);
            add("draft", "Rookie overall, rounds 2-3 (median; about 62)", bandv("r2-3", "overallMedian"), 59, 65, 53, 70);
            add("draft", "Rookie overall, rounds 4-7 (median; about 56)", bandv("r4-7", "overallMedian"), 53, 59, 47, 64);
            add("draft", "Undrafted overall (median; about 50)", bandv("undrafted", "overallMedian"), 47, 53, 40, 58);
            add("development", "Arrives within 6 of potential, % of a class (about 20)", outc("all", "goodNow"), 15, 25);
            add("development", "Room 15+, % of a class (about 25)", outc("all", "goodLater"), 20, 30);
            add("development", "Room 3 or less, % of a class (about 5)", outc("all", "flat"), 2, 8);
            add("development", "Most growth after year 3 (back-loaded timing), % (about 10)", outc("all", "lateBloomer"), 6, 14);
            add("development", "Peak ends 2+ years before his position's base, % (about 10)", outc("all", "earlyFade"), 6, 14);
            add("development", "Peak ends 2+ years after his position's base, % (about 10)", outc("all", "longShelf"), 6, 14);
            for (const char* b : {"r1", "r4-7"}) // the development measures within the round bands (test measures, never labels on players): talent and development unlinked
                for (const char* k : {"earlyFade", "longShelf"}) // (timing leans later with room by design, so it isn't one)
                    add("development", std::string(k == std::string("earlyFade") ? "Peak ends 2+ years early" : "Peak ends 2+ years late") + ", " + b + " minus the class (points)", outc(b, k) - outc("all", k), -8, 8);
            add("development", "A 95+ rating on a sub-75 overall, a class (about 1-2)", cavg([](const Json& r) { return r.value("rareOnLow", 0.0); }), 0.5, 4);
            add("draft", "Bodies outside their position's limits, a class", cavg([](const Json& r) { return r.value("bodyBreaks", 0.0); }), 0, 0, -1e18, 0);
            add("draft", "International share of a class (%; 3.5 in 2027, +0.5 a decade)", cavg([](const Json& r) { return r.value("internationalPct", 0.0); }), 2, 7);
            add("draft", "Juniors, % of a class (28)", cavg([](const Json& r) { return r.value("juniorsPct", 0.0); }), 24, 32);
            // class strength: modest overall, aggressive by group
            std::vector<double> cz, gz;
            for (const Json* r : cr) { // in talent points: the class's mean against each group's mean within it
                const double cm = r->value("classMean", 0.0);
                cz.push_back(cm);
                if (r->contains("groupMean"))
                    for (auto it = r->at("groupMean").begin(); it != r->at("groupMean").end(); ++it) gz.push_back(it.value().get<double>() - cm);
            }
            auto sd = [](const std::vector<double>& v) { const double m = mean(v); double s = 0; for (double x : v) s += (x - m) * (x - m); return v.size() > 1 ? std::sqrt(s / (v.size() - 1)) : 0.0; };
            if (cr.size() >= 3) add("draft", "Group talent spread within a class over the class-to-class spread (groups swing more)", sd(gz) / std::max(0.05, sd(cz)), 1.5, 10);
        }
    }
    // ---- #38 the consensus, #109 the draft report and mocks, #76 grades, #111 the scouting review (register rows)
    {
        std::vector<const Json*> cc;
        for (const auto& [y, j] : w.consensusChecks) cc.push_back(&j);
        auto ccavg = [&](auto get) { std::vector<double> v; for (const Json* j : cc) v.push_back(get(*j)); return mean(v); };
        auto band = [](const Json& j, const char* when, std::size_t i) {
            return j.contains(when) && j.at(when).contains("all") && j.at(when).at("all").size() > i ? j.at(when).at("all")[i].get<double>() : 0.0;
        };
        if (!cc.empty()) {
            add("consensus", "Draft-day consensus within 2 places of the truth (%; table 20)", ccavg([&](const Json& j) { return band(j, "draft", 0); }), 14, 26, 8, 35);
            add("consensus", "Draft-day consensus 41+ places off (%; table 6)", ccavg([&](const Json& j) { return band(j, "draft", 5); }), 3, 9, 0, 15);
            add("consensus", "August consensus within 2 places (%; table 8)", ccavg([&](const Json& j) { return band(j, "august", 0); }), 5, 11, 2, 16);
            add("consensus", "Consensus top 32 matching the true top 32, draft minus August (learns: > 0)",
                ccavg([](const Json& j) { return j.at("draft").value("top32Overlap", 0.0) - j.at("august").value("top32Overlap", 0.0); }), 0.5, 32, -1e18, 1e18);
            const double risers = ccavg([](const Json& j) { return j.value("combineRisers30", 0.0); });
            if (risers > 0)
                add("consensus", "Combine risers of 30+ places who are worse than their new rank (%; mostly)",
                    100.0 * ccavg([](const Json& j) { return j.value("combineRisersWorse", 0.0); }) / risers, 50, 100, 30, 100);
        }
        std::vector<const Json*> dr;
        for (const auto& [y, j] : w.draftReports) dr.push_back(&j);
        auto dravg = [&](const char* k) { std::vector<double> v; for (const Json* j : dr) v.push_back(j->value(k, 0.0)); return mean(v); };
        if (!dr.empty()) {
            add("draft AI", "First-round picks at a top-4 need (%; about 80-85)", dravg("needHitPct"), 75, 90, 60, 98);
            add("draft AI", "Teams doubling up a position in one draft (%; about 20-30)", dravg("doubledTeamsPct"), 15, 35, 5, 50);
            add("draft AI", "Picks matching the consensus board's spot (%; about 80)", dravg("consensusMatchPct"), 70, 90, 55, 97);
            add("draft AI", "QBs taken onto a young starter in rounds 1-2, a draft (rare)", dravg("qbOntoSettled"), 0, 1, -1e18, 3);
            add("draft AI", "QB successors a draft (about one every 3)", dravg("qbSuccessors"), 0.2, 0.6, 0, 1.5);
            add("draft AI", "Odd picks a draft (short list)", [&] { std::vector<double> v; for (const Json* j : dr) v.push_back(j->contains("oddPicks") ? static_cast<double>(j->at("oddPicks").size()) : 0.0); return mean(v); }(), 0, 5, -1e18, 12);
        }
        std::vector<double> right, exact;
        for (const auto& [y, ms] : w.mocks)
            for (const auto& m : ms)
                if (m.right >= 0) { right.push_back(m.right); exact.push_back(m.exact); }
        if (!right.empty()) {
            add("draft AI", "Mock first-rounders right, last mock (about 22-28 of 32)", mean(right), 22, 28, 15, 32);
            add("draft AI", "Mock picks exact, last mock (about 8-14)", mean(exact), 8, 14, 3, 20);
        }
        std::vector<double> h, cstep;
        std::set<std::string> nightLetters;
        for (const auto& g : w.pickGrades) {
            if (g.locked && !g.grade3.empty()) h.push_back(grade_step(w, g.grade3) - grade_step(w, "C"));
            for (const auto& n : g.night) nightLetters.insert(n.letter);
        }
        if (!h.empty()) add("draft grades", "Locked 3-year pick grades, mean steps from C (centred: 0)", mean(h), -1, 1, -2.5, 2.5);
        if (!w.pickGrades.empty()) add("draft grades", "Draft-night letters in use (spread)", static_cast<double>(nightLetters.size()), 6, 20, 3, 20);
        std::vector<const Json*> sr;
        for (const auto& [y, j] : w.scoutReviewStats) sr.push_back(&j);
        auto sravg = [&](const char* k) { std::vector<double> v; for (const Json* j : sr) if (j->value(k, 0.0) != 0.0 || std::string(k) == "letGoPerClub") v.push_back(j->value(k, 0.0)); return v.empty() ? 0.0 : mean(v); };
        if (!sr.empty()) {
            add("scouting", "Scouts let go a club a season (0-2)", sravg("letGoPerClub"), 0, 2, 0, 3);
            if (sravg("hitVsJudgingCorr") != 0.0) add("scouting", "Scout hit rate against his judging, correlation (tracks the rating)", sravg("hitVsJudgingCorr"), 0.2, 1, 0, 1);
            if (sravg("payTopToBottom") != 0.0) add("scouting", "Pay of the top quarter of scouts over the bottom quarter (earn more: > 1)", sravg("payTopToBottom"), 1.05, 2, 0.95, 3);
        }
        const auto P = [](const Json& s, const char* k) { return s.value("progression", Json::object()).value(k, 0.0); };
        add("stars", "Rostered players 85+", avg([&](const Json& s) { return P(s, "stars85"); }), 50, 200);
        add("stars", "Rostered players above potential + 3 (never)", avg([&](const Json& s) { return P(s, "abovePotentialPlus3"); }), 0, 0, -1e18, 0.5);
        add("stars", "Rostered 27+ within 2 of their potential (%)", avg([&](const Json& s) { return P(s, "reachedPotentialPct27"); }), 40, 85);
        const std::map<std::string, std::pair<double, double>> starTarget{{"QB", {1.2, 1.5}}, {"RB", {1.2, 1.5}}, {"WR", {1.1, 1.4}}, {"TE", {0.5, 0.9}}, {"OL", {0.8, 1.2}},
                                                                          {"Edge", {0.8, 1.2}}, {"LB", {0.5, 0.9}}, {"CB", {0.8, 1.2}}, {"S", {0.65, 1.05}}};
        for (const auto& [g, rng] : starTarget)
            add("stars", g + " share of 85+ players / roster share (position-tiers.md)",
                avg([&](const Json& s) { return s.value("progression", Json::object()).value("starShare", Json::object()).value(g, 0.0); }), rng.first, rng.second);
        add("injuries", "Players still owed injury points at week 1", avg([&](const Json& s) { return P(s, "owedPlayers"); }), 20, 400);
        add("injuries", "Lasting potential damage a season, league-wide", avg([&](const Json& s) { return P(s, "potentialLosses"); }), 5, 120);
        const auto S = [](const Json& s, const char* k) { return s.value("progression", Json::object()).value("schemes", Json::object()).value(k, 0.0); };
        add("schemes", "Team scheme knowledge, offence (mean, 1-20)", avg([&](const Json& s) { return S(s, "offenceMean"); }), 9, 16);
        add("schemes", "Team scheme knowledge, defence (mean, 1-20)", avg([&](const Json& s) { return S(s, "defenceMean"); }), 9, 16);
        add("schemes", "Expert players in their team's scheme (%; rare outside long-tenured staffs)", avg([&](const Json& s) { return S(s, "expertPct"); }), 1, 20);
        // outliers per 10 seasons (#2 section 5), from everything seen so far, scaled to 32 teams and 10 seasons
        if (!w.seasonSnapshots.empty()) {
            const Json& last = w.seasonSnapshots.back().value("progression", Json::object()).value("outliersSoFar", Json::object());
            const double scale = 10.0 / std::max<std::size_t>(1, w.seasonSnapshots.size()) * 32.0 / std::max<std::size_t>(1, w.L.teams.size());
            add("outliers", "Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4)", last.value("eliteMid30s", 0.0) * scale, 2, 4);
            add("outliers", "Elite (85+) by 22, per 10 seasons (3-5)", last.value("eliteBy22", 0.0) * scale, 3, 5);
            add("outliers", "Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6)", last.value("bloomerFromNowhere", 0.0) * scale, 3, 6);
            add("outliers", "Early cliff (an 80+ player finished by 27), per 10 seasons (3-5)", last.value("earlyCliff", 0.0) * scale, 3, 5);
        }
    }    // equilibrium: the trend over the window (least-squares slope a season)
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
    append_cuts_sense_rows(w, out); // #114 AI roster cuts (group "cuts"), #115 AI sense audit areas 1-8 (group "sense")
    return out;
}

} // namespace fmgmt
