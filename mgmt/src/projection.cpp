#include "footballmgmt/analytics.h"
#include "footballmgmt/projection.h"
#include "footballmgmt/gm_philosophy.h"
#include "footballmgmt/tendencies.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

#include "footballmgmt/contracts.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/likelihood.h"
#include "footballmgmt/schemes.h"

namespace fmgmt {

namespace {

const Json& P(const World& w) { return w.valuationData.at("projection"); }

// The position's public curve: projected peak start, peak end and cliff (areaAges weighted; the cliff range's middle).
struct Curve { double peakStart = 26, peakEnd = 30, cliff = 33, decline = 1.0; };

Curve curve_of(const World& w, const Player& p)
{
    Curve c;
    const GroupDef& g = w.pd.group(p.group);
    const Json& aw = P(w).at("areaWeights");
    const Json& ew = P(w).contains("endWeights") ? P(w).at("endWeights") : aw;
    double ws = 0, we = 0, s0 = 0, s1 = 0;
    for (std::size_t a = 0; a < 3; ++a) {
        if (g.areaAges[a][1] <= 0) continue;
        const double k = a < aw.size() ? aw[a].get<double>() : 0.0, ke = a < ew.size() ? ew[a].get<double>() : 0.0;
        ws += k;
        we += ke;
        s0 += k * g.areaAges[a][0];
        s1 += ke * g.areaAges[a][1];
    }
    if (ws > 0) c.peakStart = s0 / ws;
    if (we > 0) c.peakEnd = s1 / we;
    std::array<int, 2> cl = g.cliff;
    if (auto it = g.roleAges.find(p.position); it != g.roleAges.end()) cl = it->second.cliff;
    c.cliff = (cl[0] + cl[1]) / 2.0;
    c.decline = g.declineMultiplier;
    return c;
}

// The stamp that refreshes a cached projection: the day, where he is, his contract and his injury.
struct Entry {
    int day = -1;
    std::string teamId, contractId;
    int injuryGames = 0;
    int overall = -1, age = -1; // a changed player (development, a test's copy) refreshes it
    Projection proj;
};

// Looked up only, never walked, so a hash table (the order can't reach a result)
std::map<std::uint64_t, std::unordered_map<std::string, Entry>>& cache()
{
    static std::map<std::uint64_t, std::unordered_map<std::string, Entry>> c;
    return c;
}

Projection build(const World& w, const std::string& team, const Player& p)
{
    const Json& J = P(w);
    Projection out;
    out.team = team;
    out.playerId = p.id;
    const Belief b = believed(w, team, p);
    const Curve cv = curve_of(w, p);
    // his role overall here: the belief plus how his grades fit this team's schemes
    double fit = 0;
    if (!team.empty() && w.teams.count(team) && !w.teams.at(team).roleSnaps.empty()) fit = w.schemes.fitWeight * gm_fit_weight(w, team) * (scheme_fit(w, team, p) - p.overall); // #44 A4: a strong scheme lean weights fit more
    double r = b.overall + fit + style_fit_points(w, team, p); // #74 A7: his style against the team's schemes
    // AV6 (#9 section 9) the analytics scale: how far the view moves with production (last season's per-snap output
    // against what his rating predicts) rather than the scouts' eye; analytics GMs also read steeper age curves
    const Json& A = w.valuationData.at("value").at("analytics");
    const double an = w.teams.count(team) ? (w.teams.at(team).philosophy.get("analytics") - 10) / 10.0 : 0.0;
    // #14 B9: with the sim's numbers (an analytics season), the signal blends box-score production (scale 1) with
    // Skill metrics and WAR (scale 20) by the GM's analytics scale; without them, the placeholder production line
    double signal = 0;
    bool have = analytics_value_signal(w, team, p, signal);
    if (!have)
        if (const auto fl = w.files.find(p.id); fl != w.files.end())
            if (const SeasonLine* l = fl->second.line_of(w.year.season - 1); l && l->gamesActive >= A.value("minGames", 4) && l->snaps > 1) {
                signal = std::clamp(l->production / l->snaps - (p.overall - 50) / 25.0, -1.0, 1.0);
                have = true;
            }
    if (have) r += std::clamp(A.value("productionBase", 0.5) + A.value("productionPerScale", 0.5) * an, 0.0, 1.0) * A.value("productionPoints", 3.0) * signal;
    const double steeper = 1.0 + A.value("agePerScale", 0.3) * an;
    const double pot = std::max(b.potential + fit, r);
    const int first = horizon_first_season(w);
    const int n = J.value("seasons", 4);
    const auto c = w.contracts.find(p.id);
    const Contract* con = c == w.contracts.end() || p.teamId.empty() ? nullptr : &c->second;
    // on waivers his contract waits in waivedContracts (a claim takes it on)
    if (!con && p.status == Status::Waivers)
        if (auto wc = w.waivedContracts.find(p.id); wc != w.waivedContracts.end()) con = &wc->second;
    const int lastReal = con ? con->last_real_season() : first - 1;
    const auto f = w.files.find(p.id);
    const int accrued = f == w.files.end() ? 0 : f->second.accrued;
    const Json& K = J.at("keep");
    double ufaKeep = -1;
    double grown = 0; // growth so far (for the band)
    for (int y = 0; y < n; ++y) {
        SeasonProjection sp;
        sp.season = first + y;
        sp.age = p.age + y;
        if (y > 0) {
            // growth toward the believed potential on the position's public curve, then decline
            const double a = sp.age;
            const double gap = std::max(0.0, pot - r);
            double step = 0;
            // before the peak he closes the gap evenly by the peak's start (at least growthShare of it a season)
            if (a < cv.peakStart) step = gap * std::max(J.at("growthShare").get<double>(), 1.0 / std::max(1.0, cv.peakStart - (a - 1)));
            else if (a <= cv.peakEnd) step = gap * J.at("peakGrowthShare").get<double>();
            if (a > cv.peakEnd) step -= J.at("declinePerYear").get<double>() * cv.decline * steeper;
            if (a >= cv.cliff) step -= J.at("cliffPerYear").get<double>() * steeper;
            r += step;
            if (step > 0) grown += step;
        }
        sp.median = r;
        const double band = J.at("bandPerYear").get<double>() * y;
        const double potPart = y > 0 && sp.age <= cv.peakEnd ? J.at("potentialShare").get<double>() * b.potentialSd * std::min(1.0, y / 2.0) : 0.0;
        double sd2 = b.overallSd * b.overallSd + band * band + potPart * potPart;
        if (f != w.files.end() && f->second.reinjuryUntil > w.today) sd2 += std::pow(J.at("reinjuryWiden").get<double>(), 2);
        sp.sd = std::sqrt(sd2);
        // health: this season, the games he is expected to miss (the middle of the range the team sees)
        if (y == 0 && f != w.files.end() && f->second.injuryGames > 0) {
            const double seen = f->second.injuryHi > 0 ? (f->second.injuryLo + f->second.injuryHi) / 2.0 : f->second.injuryGames;
            const double weeks = J.value("regularWeeks", 18);
            const int left = w.regular_or_playoffs() ? std::max(1, static_cast<int>(weeks) - w.current_week() + 1) : static_cast<int>(weeks);
            sp.games = std::clamp(1.0 - seen / left, 0.0, 1.0);
        }
        // who controls him that season
        if (!con) {
            sp.control = "none";
            sp.keep = 0;
        } else if (const ContractYear* cy = con->year(sp.season); cy && sp.season <= lastReal && !cy->isVoid) {
            sp.control = cy->option ? "option" : "contract";
            sp.keep = cy->option ? K.at("option").get<double>() : 1.0;
            sp.capHit = cap_hit(w, *con, sp.season);
        } else {
            const int acc = accrued + (sp.season - first);
            if (acc < 3) { sp.control = "erfa"; sp.keep = K.at("erfa").get<double>(); }
            else if (acc == 3 && sp.season == lastReal + 1) { sp.control = "rfa"; sp.keep = K.at("rfa").get<double>(); }
            else {
                sp.control = "ufa";
                if (ufaKeep < 0) {
                    // his own team reads its risk of leaving; any other team a base chance
                    if (p.teamId == team) ufaKeep = 1.0 - leave_risk(w, team, p).chance;
                    else ufaKeep = K.at("ufaBase").get<double>();
                    sp.keep = ufaKeep;
                } else {
                    ufaKeep *= K.at("ufaDecay").get<double>();
                    sp.keep = ufaKeep;
                }
            }
        }
        out.seasons.push_back(sp);
    }
    (void)grown;
    return out;
}

} // namespace

double SeasonProjection::at(double q) const { return median + sd * normal_quantile(std::clamp(q, 0.001, 0.999)); }

int horizon_first_season(const World& w) { return w.year.season; }

void projection_forget(std::uint64_t serial) { cache().erase(serial); }

const Projection& project(const World& w, const std::string& team, const Player& p)
{
    auto& all = cache();
    if (all.size() > 8 && !all.count(w.serial)) all.erase(all.begin());
    auto& mine = all[w.serial];
    static thread_local std::string key; // built in place: no allocation a lookup
    key.assign(team);
    key += '|';
    key += p.id;
    auto found = mine.find(key);
    if (found == mine.end()) found = mine.emplace(key, Entry{}).first;
    Entry& e = found->second;
    const auto c = w.contracts.find(p.id);
    const std::string cid = c == w.contracts.end() ? "" : c->second.id;
    const auto f = w.files.find(p.id);
    const int inj = f == w.files.end() ? 0 : f->second.injuryGames;
    if (e.day != w.today || e.teamId != p.teamId || e.contractId != cid || e.injuryGames != inj || e.overall != p.overall || e.age != p.age) {
        e.proj = build(w, team, p);
        e.day = w.today;
        e.teamId = p.teamId;
        e.contractId = cid;
        e.injuryGames = inj;
        e.overall = p.overall;
        e.age = p.age;
    }
    return e.proj;
}

ProjectedDepth project_depth(const World& w, const std::string& team, double minKeep)
{
    ProjectedDepth d;
    const int n = P(w).value("seasons", 4);
    d.seasons.resize(static_cast<std::size_t>(n));
    std::vector<const Player*> mine = w.on_team(team, Status::Roster);
    for (const Player* p : w.on_team(team, Status::Reserve)) mine.push_back(p);
    for (const Player* p : mine) {
        const Projection& pr = project(w, team, *p);
        for (int y = 0; y < n && y < static_cast<int>(pr.seasons.size()); ++y) {
            const SeasonProjection& sp = pr.seasons[static_cast<std::size_t>(y)];
            if (sp.keep < minKeep) continue;
            d.seasons[static_cast<std::size_t>(y)][p->group].push_back({p->id, sp.median, sp.keep, sp.games});
        }
    }
    for (auto& season : d.seasons)
        for (auto& [g, v] : season)
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.overall != b.overall ? a.overall > b.overall : a.playerId < b.playerId; });
    return d;
}

} // namespace fmgmt
