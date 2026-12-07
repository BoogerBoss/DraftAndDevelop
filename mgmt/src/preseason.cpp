#include "footballmgmt/preseason.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <set>

#include "footballmgmt/business.h"
#include "footballmgmt/culture.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/health.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

const Json& PS(const World& w) { return w.practiceData.at("preseason"); }

int poisson_draw(Rng& r, double lambda)
{
    if (lambda <= 0) return 0;
    const double L = std::exp(-lambda);
    int k = 0;
    double p = 1.0;
    do {
        ++k;
        p *= r.unit();
    } while (p > L && k < 50);
    return k - 1;
}

// The plan's shares [starters, second string, the rest] for preseason game `week` (1-based) of `count`.
std::array<double, 3> plan_for(const World& w, int week, int count)
{
    const Json& plans = PS(w).at("snapPlans");
    const std::string key = std::to_string(count);
    std::array<double, 3> out{0.25, 0.45, 0.35};
    if (plans.contains(key)) {
        const Json& p = plans.at(key)[static_cast<std::size_t>(std::clamp(week, 1, count) - 1)];
        for (std::size_t i = 0; i < 3; ++i) out[i] = p[i].get<double>();
    } else if (week == count) out = {0.0, 0.55, 0.5}; // any other count: starters sit the last one
    return out;
}

// A team rests its starters the week it practised with its opponent (the real reason clubs hold joint practices).
bool rests_starters(const World& w, const PreseasonGame& g) { return g.joint && PS(w).value("restStartersJointWeek", true); }

std::array<double, 3> team_plan(const World& w, const PreseasonGame& g)
{
    std::array<double, 3> p = plan_for(w, g.week, static_cast<int>(w.year.preseasonGames.size()));
    if (rests_starters(w, g)) { p[1] += p[0]; p[0] = 0.0; }
    return p;
}

// The lineup's strength by the truth: each group's best `starters` overalls among `players` (45 for a missing body),
// averaged, on the same scale as the regular season's chart strength.
double lineup_strength(const World& w, const std::vector<const Player*>& players)
{
    std::map<std::string, std::vector<double>> by;
    for (const Player* p : players) by[p->group].push_back(p->overall);
    double sum = 0;
    int n = 0;
    for (const auto& [g, st] : w.gen.starters) {
        if (g == "ST") continue;
        auto it = by.find(g);
        std::vector<double> v = it == by.end() ? std::vector<double>{} : it->second;
        std::sort(v.rbegin(), v.rend());
        for (int i = 0; i < st; ++i) { sum += i < static_cast<int>(v.size()) ? v[static_cast<std::size_t>(i)] : 45.0; ++n; }
    }
    return n ? sum / n : 60.0;
}

// The healthy roster by practice group (0 starters, 1 second string, 2 the rest).
std::array<std::vector<const Player*>, 3> tiers_of(const World& w, const std::string& team)
{
    std::array<std::vector<const Player*>, 3> t;
    for (const Player* p : w.on_team(team, Status::Roster))
        if (!w.injured(*p)) t[static_cast<std::size_t>(std::clamp(practice_group(w, team, p->id), 0, 2))].push_back(p);
    return t;
}

double team_strength(const World& w, const std::string& team, const std::array<double, 3>& plan)
{
    const auto t = tiers_of(w, team);
    std::vector<const Player*> all, noFirst, rest;
    for (int k = 0; k < 3; ++k)
        for (const Player* p : t[static_cast<std::size_t>(k)]) {
            all.push_back(p);
            if (k >= 1) noFirst.push_back(p);
            if (k >= 2) rest.push_back(p);
        }
    const double s[3] = {lineup_strength(w, all), lineup_strength(w, noFirst), lineup_strength(w, rest)};
    double num = 0, den = 0;
    for (std::size_t k = 0; k < 3; ++k) { num += plan[k] * s[k]; den += plan[k]; }
    return den > 0 ? num / den : s[1];
}

PlayerFile& pre_line(World& w, const std::string& id)
{
    PlayerFile& f = w.file(id);
    if (f.preSeason != w.year.season) { f.preSeason = w.year.season; f.preGames = 0; f.preSnaps = 0; f.preProduction = 0; }
    return f;
}

// The snaps, production, rust and the read this game gives each player who played.
std::map<std::string, double> record_preseason(World& w, const std::string& team, const PreseasonGame& g)
{
    const auto plan = team_plan(w, g);
    const auto t = tiers_of(w, team);
    std::map<std::string, double> shares;
    Rng r = w.rng("preseason-production/" + team);
    for (std::size_t k = 0; k < 3; ++k)
        for (const Player* p : t[k]) {
            const double sh = std::min(1.0, plan[k]);
            if (sh <= 0) continue;
            shares[p->id] = sh;
            PlayerFile& f = pre_line(w, p->id);
            ++f.preGames;
            f.preSnaps += sh;
            f.preProduction += sh * ((p->overall - 50) / 25.0 + r.gauss(0, 0.35));
        }
    rust_after_game(w, team, shares); // game snaps clear rust (and set this week's exposure for the staff's read)
    return shares;
}

// Injuries in a preseason game: the regular rate a team-game, on whoever plays, weighted by snaps.
void preseason_injuries(World& w, const std::string& team, const std::map<std::string, double>& shares)
{
    if (!w.rules.sliders.injuries || shares.empty()) return;
    Rng r = w.rng("preseason-injury/" + team);
    const int n = poisson_draw(r, w.policy.injuriesPerTeamPerGame * w.rules.sliders.injuryRate * prevention_mult(w, team) * PS(w).value("injuryScale", 1.0));
    std::vector<std::string> ids;
    std::vector<double> pw;
    for (const auto& [id, sh] : shares) {
        ids.push_back(id);
        pw.push_back(sh * injury_pick_weight(w, *w.player(id), w.files.at(id)));
    }
    for (int k = 0; k < n; ++k) {
        const std::string& id = ids[static_cast<std::size_t>(r.weighted(pw))];
        if (!w.injured(*w.player(id))) inflict_injury(w, team, id, "injury", r);
    }
}

} // namespace

void preseason_schedule(World& w)
{
    w.preseason.clear();
    w.preseasonSeason = w.year.season;
    const int count = static_cast<int>(w.year.preseasonGames.size());
    if (count == 0) return;
    const Json& S = PS(w).at("schedule");
    std::vector<std::string> teams;
    for (const auto& t : w.L.teams) teams.push_back(t.id);
    // home targets: a team with fewer regular-season home games gets more preseason home games
    std::map<std::string, int> regularHome, homeTarget, homeHave;
    for (const auto& g : w.season.schedule.games)
        if (!g.neutral) ++regularHome[g.home];
    {
        std::vector<std::pair<int, std::string>> byHome;
        for (const auto& t : teams) byHome.push_back({regularHome[t], t});
        std::stable_sort(byHome.begin(), byHome.end());
        const int lo = count / 2, extra = count % 2; // an odd count: the half with fewer home games gets the extra
        for (std::size_t i = 0; i < byHome.size(); ++i) homeTarget[byHome[i].second] = lo + (extra && i < byHome.size() / 2 ? 1 : 0);
    }
    std::map<std::string, std::set<std::string>> met;
    std::map<std::pair<std::string, int>, bool> busy; // (team, week)
    auto add = [&](const std::string& a, const std::string& b, int week, bool joint) {
        // the team further below its home target hosts
        const int needA = homeTarget[a] - homeHave[a], needB = homeTarget[b] - homeHave[b];
        const bool aHome = needA != needB ? needA > needB : (Rng::hash(a + b + std::to_string(w.year.season)) & 1u);
        PreseasonGame g;
        g.week = week;
        g.day = w.year.preseasonGames[static_cast<std::size_t>(week - 1)];
        g.home = aHome ? a : b;
        g.away = aHome ? b : a;
        g.joint = joint;
        g.id = "S" + std::to_string(w.year.season) + "-" + std::to_string(week) + "-" + g.home + "-" + g.away;
        ++homeHave[g.home];
        met[a].insert(b);
        met[b].insert(a);
        busy[{a, week}] = busy[{b, week}] = true;
        w.preseason.push_back(g);
    };
    // 1. joint-practice partners meet in the week of their practices (the first preseason game after the last joint day)
    const int campStart = w.year.day_of("camp");
    for (const auto& a : teams)
        for (const auto& jb : w.teams.at(a).joint) {
            if (!jb.host || jb.days.empty()) continue; // once a pair, by the host
            const int lastDay = campStart + jb.days.back();
            int week = 0;
            for (int k = 0; k < count && !week; ++k)
                if (w.year.preseasonGames[static_cast<std::size_t>(k)] >= lastDay) week = k + 1;
            if (!week || busy[{a, week}] || busy[{jb.partner, week}] || met[a].count(jb.partner)) continue;
            add(a, jb.partner, week, true);
        }
    // 2. the rest pair up week by week: each club asks for the partner it likes best (outside the division, the other
    // conference, coaches who get on, not too far, not met yet), in a seeded order
    for (int week = 1; week <= count; ++week) {
        // a greedy pass can leave the last two clubs with only a rematch: try other orders (up to 20) before allowing one
        std::vector<std::pair<std::string, std::string>> pairs;
        for (int attempt = 0; attempt < 20; ++attempt) {
            Rng r = w.rng("preseason-schedule/" + std::to_string(week) + (attempt ? "/" + std::to_string(attempt) : ""));
            std::vector<std::string> order = teams;
            r.shuffle(order);
            std::set<std::string> taken;
            for (const auto& t : teams)
                if (busy[{t, week}]) taken.insert(t);
            pairs.clear();
            bool rematch = false;
            for (const auto& a : order) {
                if (taken.count(a)) continue;
                std::string best;
                double bestScore = -1e18;
                for (const auto& b : teams) {
                    if (b == a || taken.count(b)) continue;
                    double s = r.unit() * S.value("noise", 1.0);
                    if (met[a].count(b)) s -= S.value("rematch", 5.0);
                    if (w.L.same_division(a, b)) s -= S.value("division", 2.0);
                    if (!w.L.same_conference(a, b)) s += S.value("otherConference", 0.3);
                    const std::string rel = head_coach_relation(w, a, b);
                    if (rel == "liked") s += S.value("liked", 0.4);
                    if (rel == "hostile") s -= S.value("hostile", 1.0);
                    s -= S.value("perThousandKm", 0.25) * w.L.distance_km(a, b) / 1000.0;
                    if (s > bestScore) { bestScore = s; best = b; }
                }
                if (best.empty()) continue;
                rematch = rematch || met[a].count(best);
                taken.insert(a);
                taken.insert(best);
                pairs.push_back({a, best});
            }
            if (!rematch) break;
        }
        for (const auto& [a, b] : pairs) add(a, b, week, false);
    }
    std::stable_sort(w.preseason.begin(), w.preseason.end(), [](const PreseasonGame& x, const PreseasonGame& y) { return x.week < y.week; });
    for (const auto& g : w.preseason)
        w.log_tx(g.home, "preseason_game", "", "Preseason week " + std::to_string(g.week) + ": hosts " + w.L.team(g.away).name + (g.joint ? " (joint-practice partners)" : ""), g.away);
}

void play_preseason_if_due(World& w)
{
    if (w.preseasonSeason != w.year.season) return;
    const Json& E = PS(w).at("effects");
    for (auto& g : w.preseason) {
        if (g.played || g.day != w.today) continue;
        // game day sets a chart, as a regular one does (the snap plan reads it); it's the preseason's only, so the
        // regular season's incumbents, starter changes and opening chart are put back as they were afterwards
        std::map<std::string, TeamDepth> keptDepth;
        std::map<std::string, int> keptChanges;
        for (const std::string* side : {&g.home, &g.away}) {
            keptDepth[*side] = w.teams.at(*side).depth;
            auto& season = w.depthAutoChanges[w.year.season];
            keptChanges[*side] = season.count(*side) ? season.at(*side) : -1;
            build_depth_chart(w, *side);
        }
        const auto plan = team_plan(w, g);
        std::map<std::string, double> strength{{g.home, team_strength(w, g.home, plan)}, {g.away, team_strength(w, g.away, plan)}};
        Rng r(w.seed ^ Rng::hash("pregame/" + g.id), Rng::hash(g.id) | 1u);
        const ScoreLine sc = placeholder_score(w.L, w.placeholder, strength, g.home, g.away, false, true, r); // no overtime: a tie stands
        g.homeScore = sc.home;
        g.awayScore = sc.away;
        g.played = true;
        for (const std::string* side : {&g.home, &g.away}) {
            const auto shares = record_preseason(w, *side, g);
            preseason_injuries(w, *side, shares);
            // morale: the win or loss lands at effects.morale of a regular game's (ties: nothing)
            const int mine = *side == g.home ? g.homeScore : g.awayScore, theirs = *side == g.home ? g.awayScore : g.homeScore;
            if (mine != theirs) {
                const bool won = mine > theirs;
                for (Player* p : w.on_team(*side, Status::Roster))
                    if (!w.injured(*p)) add_mood_reason(w, p->id, won ? "win" : "loss", won ? "a preseason win" : "a preseason loss", E.value("morale", 0.2) * tone_mult(w, *side, won));
            }
            GameResult res{g.id, g.week, g.home, g.away, g.homeScore, g.awayScore};
            fans_preseason_game(w, *side, res, E.value("fans", 0.2));
        }
        for (const auto& [team, d] : keptDepth) {
            w.teams.at(team).depth = d;
            auto& season = w.depthAutoChanges[w.year.season];
            if (keptChanges[team] < 0) season.erase(team);
            else season[team] = keptChanges[team];
        }
        business_preseason_gate(w, g.home, g.away);
        scouting_after_game(w, g.home, g.away); // playing a team scouts part of its roster
        w.log_tx(g.home, "preseason_result", "", "Preseason: " + w.L.team(g.home).name + " " + std::to_string(g.homeScore) + ", " + w.L.team(g.away).name + " " + std::to_string(g.awayScore), g.away);
    }
}

double preseason_snaps(const World& w, const Player& p)
{
    const auto f = w.files.find(p.id);
    return f == w.files.end() || f->second.preSeason != w.year.season ? 0.0 : f->second.preSnaps;
}

double preseason_share(const World& w, const std::string& team, const std::string& playerId, int week)
{
    const PreseasonGame* g = preseason_game_of(w, team, week);
    if (!g) return 0.0;
    const auto plan = team_plan(w, *g);
    return std::min(1.0, plan[static_cast<std::size_t>(std::clamp(practice_group(w, team, playerId), 0, 2))]);
}

const PreseasonGame* preseason_game_of(const World& w, const std::string& team, int week)
{
    if (w.preseasonSeason != w.year.season) return nullptr;
    for (const auto& g : w.preseason)
        if (g.week == week && (g.home == team || g.away == team)) return &g;
    return nullptr;
}

} // namespace fmgmt
