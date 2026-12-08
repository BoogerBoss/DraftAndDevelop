#include "footballmgmt/soak.h"

#include <algorithm>
#include <cmath>
#include <set>

namespace fmgmt {

namespace {

double median(std::vector<double> v)
{
    if (v.empty()) return 0;
    std::sort(v.begin(), v.end());
    const std::size_t n = v.size();
    return n % 2 ? v[n / 2] : (v[n / 2 - 1] + v[n / 2]) / 2.0;
}

SoakYear year_of(const PlayerDefs& d, const Player& p, int season, double share)
{
    SoakYear y;
    y.season = season;
    y.age = p.age;
    y.overall = round1(role_overall(d, p, p.bestRole));
    y.physical = round1(area_score(d, p, Area::Physical));
    y.technical = round1(area_score(d, p, Area::Technical));
    y.mental = round1(area_score(d, p, Area::Mental));
    y.snaps = roundi(share * 1100);
    return y;
}

// A placeholder for team roster decisions (Topic 3): current ability, plus room to grow, minus age.
double roster_value(const PlayerDefs& d, const Player& p)
{
    return p.overall + 0.5 * std::max(0, p.potential(d) - p.overall) - 1.1 * std::max(0, p.age - 28);
}

void rebuild_roster(LeagueState& st, const PlayerDefs& d, const GeneratorData& gen, PlayerGenerator& pg, Rng& rng, const std::string& team, int& released)
{
    auto value = [&](const Player* p) { return roster_value(d, *p); };
    std::map<std::string, std::vector<Player*>> byGroup;
    for (auto& p : st.players)
        if (p.teamId == team && (p.status == Status::Roster || p.status == Status::PracticeSquad)) byGroup[p.group].push_back(&p);
    std::set<Player*> keep;
    for (auto& [g, list] : byGroup) {
        if (g == "ST") {
            for (const auto& role : gen.specialistRoles) {
                Player* best = nullptr;
                for (Player* p : list)
                    if (!keep.count(p) && (!best || p->roleOverall.at(role) > best->roleOverall.at(role))) best = p;
                if (best) keep.insert(best);
            }
            continue;
        }
        std::stable_sort(list.begin(), list.end(), [&](const Player* a, const Player* b) { return value(a) > value(b); });
        const int n = gen.rosterShape.count(g) ? gen.rosterShape.at(g) : 0;
        for (int i = 0; i < n && i < static_cast<int>(list.size()); ++i) keep.insert(list[static_cast<std::size_t>(i)]);
    }
    // Practice squad: the best young players left over; everyone else is released.
    std::vector<Player*> rest;
    for (auto& [g, list] : byGroup)
        for (Player* p : list)
            if (!keep.count(p)) rest.push_back(p);
    std::stable_sort(rest.begin(), rest.end(), [&](const Player* a, const Player* b) { return a->potential(d) > b->potential(d); });
    int ps = 0;
    for (Player* p : rest) {
        if (ps < gen.practiceSquadSize && p->age <= 26) { p->status = Status::PracticeSquad; ++ps; }
        else { p->status = Status::FreeAgent; p->teamId.clear(); p->yearsWithTeam = 0; ++released; }
    }
    for (Player* p : keep) p->status = Status::Roster;
    // Fill any hole in the roster shape from the free agents.
    std::map<std::string, int> have;
    for (Player* p : keep) have[p->group]++;
    for (const auto& [g, n] : gen.rosterShape) {
        while (have[g] < n) {
            Player* best = nullptr;
            for (auto& p : st.players)
                if (p.status == Status::FreeAgent && p.group == g && (!best || roster_value(d, p) > roster_value(d, *best))) best = &p;
            if (!best) {
                // nobody left to sign: a replacement-level player walks in (placeholder for Topic 3 FA)
                PlayerSpec s;
                s.group = g;
                s.role = g == "ST" ? gen.specialistRoles.front() : gen.depthRoles.at(g).front();
                s.targetOverall = rng.gauss(gen.depthMean - 3, gen.depthSd);
                s.age = rng.range(23, 27);
                s.status = Status::FreeAgent;
                s.season = st.season;
                st.players.push_back(pg.make(s, rng));
                best = &st.players.back();
            }
            best->status = Status::Roster;
            best->teamId = team;
            best->yearsWithTeam = 0;
            have[g]++;
        }
    }
}

} // namespace

SpreadRow spread_of(const std::string& key, std::vector<double> v)
{
    SpreadRow r;
    r.key = key;
    r.n = static_cast<int>(v.size());
    if (v.empty()) return r;
    std::sort(v.begin(), v.end());
    auto q = [&](double f) { const double i = (v.size() - 1) * f; const auto lo = static_cast<std::size_t>(i); const double fr = i - lo; return lo + 1 < v.size() ? v[lo] * (1 - fr) + v[lo + 1] * fr : v[lo]; };
    r.p10 = round1(q(0.1));
    r.median = round1(q(0.5));
    r.p90 = round1(q(0.9));
    r.max = round1(v.back());
    double m = 0;
    for (double x : v) m += x;
    r.mean = round1(m / v.size());
    return r;
}

SoakResult run_soak(const DataDir& dir, LeagueState st, const PlayerDefs& d, const GeneratorData& gen, const DevSettings& dev, const SoakOptions& opt)
{
    SoakResult R;
    Rng root(st.seed ^ Rng::hash("soak"));
    const League& L = st.league;
    const Tiebreakers tb = load_tiebreakers(dir);
    const PlaceholderModel model = load_placeholder_model(dir);
    PlayerGenerator pg(d, gen);
    pg.next_id = st.nextPlayerId;
    pg.note(st.players);

    // Who is tracked: the first draft class plus an even sample of roster players.
    std::vector<std::string> ids;
    std::vector<const Player*> roster;
    for (const auto& p : st.players) {
        if (p.status == Status::DraftProspect) ids.push_back(p.id);
        else if (p.status == Status::Roster) roster.push_back(&p);
    }
    const std::size_t step = std::max<std::size_t>(1, roster.size() / static_cast<std::size_t>(std::max(1, opt.trackRosterSample)));
    for (std::size_t i = 0; i < roster.size() && static_cast<int>(ids.size()) < static_cast<int>(st.draft_class().size()) + opt.trackRosterSample; i += step) ids.push_back(roster[i]->id);
    std::map<std::string, std::size_t> tIndex;
    for (const auto& id : ids) {
        const Player* p = st.player(id);
        SoakTracked t;
        t.playerId = id;
        t.name = p->name();
        t.group = p->group;
        t.developmentArchetype = hindsight_words(d, *p);
        t.startStatus = to_string(p->status);
        tIndex[id] = R.tracked.size();
        R.tracked.push_back(t);
    }
    std::map<std::string, int> retiredAge; // tracked players who left: their age when they retired

    std::map<std::string, std::vector<double>> retireAges; // group -> ages (and "all")
    std::vector<double> leftAges;                          // unsigned players leaving the league
    auto class_stats = [&](int year, const std::vector<const Player*>& cls) {
        std::vector<double> ov;
        int hp = 0;
        for (const Player* p : cls) { ov.push_back(p->overall); hp += p->potential(d) >= 85; }
        SpreadRow row = spread_of(std::to_string(year), ov);
        std::sort(ov.begin(), ov.end(), std::greater<>());
        double top = 0;
        const std::size_t k = std::min<std::size_t>(32, ov.size());
        for (std::size_t i = 0; i < k; ++i) top += ov[i];
        row.mean = round1(top / std::max<std::size_t>(1, k));
        R.review.draftClasses.push_back(row);
        R.review.draftClassHighPotential.push_back(hp);
    };
    class_stats(st.season + 1, st.draft_class());

    std::map<std::string, int> lastFinish;
    double firstMean = 0;
    std::vector<double> retireShare;
    for (int s = 0; s < opt.seasons; ++s) {
        const int season = st.season;
        R.seasons.push_back(season);
        Rng yr = root.fork("season/" + std::to_string(season));
        // playing time
        std::map<std::string, double> share;
        for (const auto& t : L.teams)
            for (const auto& [id, sh] : snap_shares(st, gen, t.id)) share[id] = sh;
        for (const auto& p : st.players)
            if (p.status == Status::DraftProspect) share[p.id] = 0.7; // college season
        // the season itself
        const auto strength = team_strength(st, gen);
        const SeasonResult sr = play_full_season(L, tb, model, season, lastFinish, strength, st.seed);
        lastFinish = sr.standings.division_finish();
        for (const auto& t : sr.standings.teams) {
            if (!t.divRankStep.empty()) { R.review.tiebreakerSteps[t.divRankStep]++; R.review.tiesDecided++; }
            if (!t.seedStep.empty()) { R.review.tiebreakerSteps[t.seedStep]++; R.review.tiesDecided++; }
        }
        SoakSeason ss;
        ss.season = season;
        ss.champion = sr.bracket.champion;
        double sumO = 0, sumA = 0;
        for (const auto& p : st.players)
            if (p.status == Status::Roster) { sumO += p.overall; sumA += p.age; ss.players++; ss.elite += p.overall >= 90; }
        ss.meanOverall = round1(sumO / std::max(1, ss.players));
        ss.meanAge = round1(sumA / std::max(1, ss.players));
        if (s == 1) firstMean = ss.meanOverall; // the first season with a draft class in (the first snapshot is the generated rosters alone)
        // record the tracked players at the start of this season
        for (auto& t : R.tracked) {
            const Player* p = st.player(t.playerId);
            if (!p) {
                SoakYear y;
                y.season = season;
                y.age = ++retiredAge[t.playerId];
                y.retired = true;
                t.years.push_back(y);
                continue;
            }
            t.years.push_back(year_of(d, *p, season, share.count(p->id) ? share[p->id] : 0.0));
        }
        // offseason: development, retirement, aging
        for (auto& p : st.players) {
            p.prevOverall = p.overall;
            if (p.status == Status::DraftProspect) { Rng cr = yr.fork("college/" + p.id); college_year(d, gen.prog, p, cr); }
            else develop_season_standard(d, gen.prog, p, share.count(p.id) ? share[p.id] : 0.0, p.status == Status::FreeAgent);
        }
        int retired = 0;
        std::vector<Player> keep;
        for (auto& p : st.players) {
            if (p.status != Status::DraftProspect && yr.chance(retirement_chance(d, dev, p, p.status == Status::FreeAgent))) {
                if (tIndex.count(p.id)) retiredAge[p.id] = p.age;
                if (p.status == Status::FreeAgent) {
                    ++ss.leftLeague;
                    leftAges.push_back(p.age);
                } else {
                    if (p.status == Status::Roster) ++retired;
                    retireAges[p.group].push_back(p.age);
                    retireAges["all"].push_back(p.age);
                }
                continue;
            }
            keep.push_back(std::move(p));
        }
        st.players = std::move(keep);
        ss.retirements = retired;
        retireShare.push_back(static_cast<double>(retired) / std::max(1, ss.players));
        for (auto& p : st.players) {
            p.age++;
            if (p.status != Status::DraftProspect) p.yearsPro++;
            if (!p.teamId.empty()) p.yearsWithTeam++;
        }
        // placeholder draft: worst record picks first, best available by a public value
        std::vector<std::string> order;
        for (const auto& t : L.teams) order.push_back(t.id);
        std::stable_sort(order.begin(), order.end(), [&](const std::string& a, const std::string& b) {
            const auto& ra = sr.standings.of(a);
            const auto& rb = sr.standings.of(b);
            if (ra.pct() != rb.pct()) return ra.pct() < rb.pct();
            return ra.pf - ra.pa < rb.pf - rb.pa;
        });
        std::vector<std::pair<double, Player*>> board;
        for (auto& p : st.players)
            if (p.status == Status::DraftProspect) board.push_back({draft_value(d, p, p.overall, p.potential(d)) + yr.gauss(0, 3), &p});
        std::stable_sort(board.begin(), board.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        std::size_t next = 0;
        for (int round = 0; round < 7; ++round)
            for (const auto& t : order) {
                if (next >= board.size()) break;
                Player* p = board[next++].second;
                p->status = Status::Roster;
                p->teamId = t;
                p->yearsPro = 0;
                p->yearsWithTeam = 0;
                p->draftYear = season + 1;
                ss.drafted++;
            }
        for (; next < board.size(); ++next) board[next].second->status = Status::FreeAgent;
        Rng rr = yr.fork("rosters");
        for (const auto& t : L.teams) rebuild_roster(st, d, gen, pg, rr, t.id, ss.released);
        // next year's class
        Rng cr = yr.fork("class");
        auto cls = pg.draft_class(L.team_count(), season + 1, cr);
        {
            std::vector<const Player*> cp;
            for (const auto& p : cls) cp.push_back(&p);
            class_stats(season + 2, cp);
        }
        st.players.insert(st.players.end(), cls.begin(), cls.end());
        st.season++;
        R.perSeason.push_back(ss);
    }

    // review numbers at the end of the soak
    {
        std::map<std::string, std::vector<double>> byGroup;
        for (const auto& p : st.players)
            if (p.status == Status::Roster) byGroup[p.group].push_back(p.overall);
        for (const auto& g : d.groupOrder)
            if (byGroup.count(g)) R.review.overallByGroup.push_back(spread_of(g, byGroup[g]));
        R.review.retirementAgeByGroup.push_back(spread_of("all", retireAges["all"]));
        R.review.leftLeagueAge = spread_of("unsigned, left the league", leftAges);
        for (const auto& g : d.groupOrder)
            if (retireAges.count(g)) R.review.retirementAgeByGroup.push_back(spread_of(g, retireAges[g]));
        std::map<std::string, std::vector<double>> peaks;
        for (const auto& t : R.tracked) {
            int seen = 0, bestAge = 0;
            double best = -1;
            for (const auto& y : t.years)
                if (!y.retired) {
                    ++seen;
                    if (y.overall > best) { best = y.overall; bestAge = y.age; }
                }
            if (seen >= 6) { peaks[t.group].push_back(bestAge); peaks["all"].push_back(bestAge); }
        }
        R.review.peakAgeByGroup.push_back(spread_of("all", peaks["all"]));
        for (const auto& g : d.groupOrder)
            if (peaks.count(g)) R.review.peakAgeByGroup.push_back(spread_of(g, peaks[g]));
    }

    // The early-decline guardrail player, on the same seasons.
    {
        Player gp;
        const auto curve = guardrail_curve(d, dev, gen.prog, opt.seasons - 1, &gp);
        SoakTracked t;
        t.playerId = "GUARDRAIL";
        t.name = "Guardrail test (99 acceleration rookie)";
        t.group = "WR";
        t.developmentArchetype = "the standard curve";
        t.startStatus = "test";
        t.guardrail = true;
        // replay to record every year's areas
        Player p;
        guardrail_curve(d, dev, gen.prog, 0, &p);
        for (int s = 0; s < opt.seasons; ++s) {
            SoakYear y = year_of(d, p, R.seasons[static_cast<std::size_t>(s)], 0.85);
            y.acceleration = round1(curve[static_cast<std::size_t>(s)]);
            t.years.push_back(y);
            develop_season_standard(d, gen.prog, p, 0.85, false);
            p.age++;
        }
        R.tracked.push_back(t);
    }

    // ---- stat-sanity checks
    auto add = [&](const std::string& c, double v, double lo, double hi) { R.sanity.push_back({c, std::round(v * 100) / 100, lo, hi, v >= lo && v <= hi}); };
    {
        const auto& g = R.tracked.back();
        const int idx = dev.guardrailCheckAge - dev.guardrailStartAge;
        const double at = idx < static_cast<int>(g.years.size()) && g.years[static_cast<std::size_t>(idx)].acceleration ? *g.years[static_cast<std::size_t>(idx)].acceleration : 0.0;
        add("Guardrail: 99-acceleration rookie at age " + std::to_string(dev.guardrailCheckAge), at, dev.guardrailMin, 99);
    }
    double lastMean = 0, lastAge = 0;
    int lastPlayers = 0, lastElite = 0;
    for (const auto& p : st.players)
        if (p.status == Status::Roster) { lastMean += p.overall; lastAge += p.age; ++lastPlayers; lastElite += p.overall >= 90; }
    lastMean /= std::max(1, lastPlayers);
    lastAge /= std::max(1, lastPlayers);
    add("League mean overall: change over the soak (active rosters)", lastMean - firstMean, -3, 3);
    add("Share of active players rated 90+ at the end", static_cast<double>(lastElite) / std::max(1, lastPlayers), 0.003, 0.06);
    add("Mean age of active players at the end", lastAge, 25, 28.5);
    {
        std::vector<double> change;
        for (const auto& t : R.tracked)
            if (!t.guardrail && t.startStatus == "draft_prospect" && t.years.size() > 4 && !t.years[4].retired) change.push_back(t.years[4].overall - t.years[0].overall);
        add("First draft class: median overall gain over 4 years", median(change), 4, 18);
    }
    {
        double m = 0;
        for (double x : retireShare) m += x;
        add("Retirements per season (share of active players)", m / std::max<std::size_t>(1, retireShare.size()), 0.04, 0.16);
    }
    {
        bool ok = true;
        for (const auto& p : st.players)
            for (double r : p.ratings) ok = ok && r >= 0 && r <= 99;
        add("Every rating inside 0-99 at the end (1 = yes)", ok ? 1 : 0, 1, 1);
    }
    {
        std::map<int, std::vector<double>> phys, tech;
        for (const auto& t : R.tracked) {
            if (t.guardrail) continue;
            for (const auto& y : t.years)
                if (!y.retired) { phys[y.age].push_back(y.physical); tech[y.age].push_back(y.technical); }
        }
        auto peak = [](const std::map<int, std::vector<double>>& m) {
            int best = 0;
            double bv = -1;
            for (const auto& [age, v] : m)
                if (v.size() >= 10 && median(v) > bv) { bv = median(v); best = age; }
            return best;
        };
        add("Technical peaks later than physical (years, tracked medians)", peak(tech) - peak(phys), 1, 16); // weekly model: technique grows longest; survivors skew the old ages
    }
    {
        // year-over-year change of the same players: young ones grow, old ones decline (no survivor bias)
        std::vector<double> young, old;
        for (const auto& t : R.tracked) {
            if (t.guardrail) continue;
            for (std::size_t i = 1; i < t.years.size(); ++i) {
                const auto& a = t.years[i - 1];
                const auto& b = t.years[i];
                if (a.retired || b.retired) continue;
                if (a.age >= 21 && a.age <= 23) young.push_back(b.overall - a.overall);
                if (a.age >= 32) old.push_back(b.overall - a.overall);
            }
        }
        add("Median yearly overall change, ages 21-23 (tracked)", median(young), 1, 8);
        add("Median yearly overall change, ages 32+ (tracked)", median(old), -8, -0.5);
    }
    {
        int minRoster = 99;
        for (const auto& t : L.teams) minRoster = std::min<int>(minRoster, static_cast<int>(st.team_players(t.id, false).size()));
        add("Smallest active roster at the end", minRoster, 53, 53);
    }
    return R;
}

} // namespace fmgmt
