// Group 10 M5: #84 the spring league (spring_league.h).
#include "footballmgmt/spring_league.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <set>

#include "footballmgmt/dates.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/scoutjobs.h"
#include "footballmgmt/seat.h"

namespace fmgmt {

namespace {

const Json& SP(const World& w) { return w.dir.cached("league/spring.json"); }
bool enabled(const World& w) { return SP(w).value("enabled", true); }
const Json& RES(const World& w) { return SP(w).at("results"); }

// [[x, y], ...]: y at x, linear between, the end values outside.
double table_at(const Json& t, double x)
{
    if (t.empty()) return 0;
    if (x <= t.front()[0].get<double>()) return t.front()[1].get<double>();
    for (std::size_t i = 1; i < t.size(); ++i) {
        const double x0 = t[i - 1][0], y0 = t[i - 1][1], x1 = t[i][0], y1 = t[i][1];
        if (x <= x1) return y0 + (y1 - y0) * (x - x0) / std::max(1e-9, x1 - x0);
    }
    return t.back()[1].get<double>();
}

int poisson(Rng& r, double mean)
{
    if (mean <= 0) return 0;
    const double l = std::exp(-mean);
    double p = 1;
    int k = 0;
    do {
        ++k;
        p *= r.unit();
    } while (p > l && k < 50);
    return k - 1;
}

int binomial(Rng& r, int n, double p)
{
    int k = 0;
    for (int i = 0; i < n; ++i) k += r.chance(p);
    return k;
}

// Which of a group's weights a draw lands on (weights in a fixed order).
std::size_t pick_weighted(Rng& r, const std::vector<double>& wts)
{
    double sum = 0;
    for (double x : wts) sum += x;
    double u = r.unit() * sum;
    for (std::size_t i = 0; i < wts.size(); ++i) {
        if (u < wts[i]) return i;
        u -= wts[i];
    }
    return wts.empty() ? 0 : wts.size() - 1;
}

KeyedNoise noise(const World& w) { return KeyedNoise{w.seed ^ Rng::hash("spring")}; }

// A spring team's depth chart: each group's healthy free agents on its roster, best overall first.
using Depth = std::map<std::string, std::vector<Player*>>;
Depth depth_of(World& w, const std::string& team)
{
    Depth d;
    const auto it = w.spring.rosters.find(team);
    if (it == w.spring.rosters.end()) return d;
    for (const auto& id : it->second) {
        Player* p = w.player(id);
        if (!p || p->status != Status::FreeAgent || w.injured(*p)) continue;
        d[p->group].push_back(p);
    }
    for (auto& [g, v] : d)
        std::stable_sort(v.begin(), v.end(), [](const Player* a, const Player* b) { return a->overall != b->overall ? a->overall > b->overall : a->id < b->id; });
    return d;
}

std::map<std::string, std::vector<int>> starters_of(const World& w, const Depth& d)
{
    std::map<std::string, std::vector<int>> s;
    for (auto it = SP(w).at("starters").begin(); it != SP(w).at("starters").end(); ++it) {
        const int n = it.value().get<int>();
        auto& v = s[it.key()];
        const auto g = d.find(it.key());
        for (int i = 0; i < n && g != d.end() && i < static_cast<int>(g->second.size()); ++i) v.push_back(g->second[static_cast<std::size_t>(i)]->overall);
    }
    return s;
}

// The mean of a group's first n starters; a missing starter counts as `missing`.
double unit_mean(const std::map<std::string, std::vector<int>>& s, std::initializer_list<std::pair<const char*, int>> groups, double missing = 40)
{
    double sum = 0;
    int n = 0;
    for (const auto& [g, k] : groups) {
        const auto it = s.find(g);
        for (int i = 0; i < k; ++i) {
            sum += it != s.end() && i < static_cast<int>(it->second.size()) ? it->second[static_cast<std::size_t>(i)] : missing;
            ++n;
        }
    }
    return n > 0 ? sum / n : missing;
}

SpringStatLine& line(World& w, const Player& p, const std::string& team)
{
    auto& v = w.spring.stats[p.id];
    if (v.empty() || v.back().season != w.spring.season) {
        SpringStatLine l;
        l.season = w.spring.season;
        l.team = team;
        v.push_back(l);
    }
    v.back().team = team;
    return v.back();
}

bool on_spring_roster(const World& w, const std::string& id)
{
    for (const auto& [t, ids] : w.spring.rosters)
        if (std::find(ids.begin(), ids.end(), id) != ids.end()) return true;
    return false;
}

// The day he became a free agent: his last departure in the transaction log this past year, else the new league year
// for a player on a team last season, else long ago.
void init_free_since(World& w)
{
    w.spring.freeSince.clear();
    const int ly = w.year.day_of("league_year");
    static const std::set<std::string> leaving = {"release", "release_ps", "waive", "undrafted_unsigned", "cut", "released"};
    std::map<std::string, int> last;
    for (auto it = w.log.rbegin(); it != w.log.rend(); ++it) {
        if (it->day < ly - 365) break;
        if (it->playerId.empty() || !leaving.count(it->kind) || last.count(it->playerId)) continue;
        last[it->playerId] = it->day;
    }
    for (const auto& p : w.st.players) {
        if (p.status != Status::FreeAgent) continue;
        int since = ly - 120;
        if (const auto f = w.files.find(p.id); f != w.files.end())
            for (const auto& s : f->second.seasons)
                if (s.season == w.year.season - 1 && s.gamesOnPay > 0) since = ly;
        if (const auto l = last.find(p.id); l != last.end()) since = l->second; // his latest departure
        w.spring.freeSince[p.id] = since;
    }
}

void keep_free_since(World& w)
{
    for (const auto& p : w.st.players) {
        if (p.status == Status::FreeAgent) {
            if (!w.spring.freeSince.count(p.id)) w.spring.freeSince[p.id] = w.today;
        } else {
            w.spring.freeSince.erase(p.id);
        }
    }
}

// Players who left (signed by an FLA team, retired) come off; then the free agents who'd go join, best first.
void signing_pass(World& w)
{
    const Json& S = SP(w);
    const auto teams = spring_teams(w);
    for (auto& [team, ids] : w.spring.rosters) {
        std::vector<std::string> keep;
        for (const auto& id : ids) {
            Player* p = w.player(id);
            if (p && p->status == Status::FreeAgent) {
                keep.push_back(id);
                continue;
            }
            if (p && on_team(*p, p->teamId) && !p->teamId.empty()) {
                NewsItem n;
                n.day = w.today;
                n.team = p->teamId;
                n.kind = "spring";
                n.playerId = id;
                n.headline = p->name() + " leaves the " + spring_team_name(w, team) + " for " + w.L.team(p->teamId).name;
                w.news.push_back(n);
                seat_count(w, "spring:signedDuring");
                if (auto a = w.spring.alumni.find(id); a != w.spring.alumni.end()) a->second.returned = true;
            }
        }
        ids = keep;
    }
    keep_free_since(w);
    const Json& R = S.at("roster");
    const int maxAge = S.value("maxAge", 33);
    std::vector<Player*> cands;
    for (auto& p : w.st.players) {
        if (p.status != Status::FreeAgent || p.age > maxAge || w.injured(p) || !R.contains(p.group)) continue;
        if (p.group == "ST" && p.position != "K" && p.position != "P") continue;
        if (w.spring.declined.count(p.id) || on_spring_roster(w, p.id)) continue;
        const auto fs = w.spring.freeSince.find(p.id);
        if (fs == w.spring.freeSince.end() || w.today - fs->second < spring_wait_days(w, p)) continue;
        cands.push_back(&p);
    }
    std::stable_sort(cands.begin(), cands.end(), [](const Player* a, const Player* b) { return a->overall != b->overall ? a->overall > b->overall : a->id < b->id; });
    const KeyedNoise kn = noise(w);
    for (Player* p : cands) {
        if (!spring_would_go(w, *p)) {
            w.spring.declined.insert(p->id);
            continue;
        }
        // where he'd start: the earliest spot at his group, then the emptiest group, then a fixed draw
        const SpringTeam* best = nullptr;
        std::array<double, 3> bestKey{1e9, 1e9, 1e9};
        for (const auto& t : teams) {
            const auto& ids = w.spring.rosters[t.id];
            int same = 0, ahead = 0, samePos = 0;
            for (const auto& id : ids) {
                const Player* q = w.player(id);
                if (!q || q->group != p->group) continue;
                ++same;
                samePos += q->position == p->position;
                ahead += q->overall > p->overall;
            }
            if (same >= R.at(p->group).get<int>()) continue;
            if (p->group == "ST" && samePos >= 1) continue; // one kicker and one punter
            const std::array<double, 3> key{static_cast<double>(ahead), static_cast<double>(same), kn.unit(t.id + "/" + p->id)};
            if (key < bestKey) {
                bestKey = key;
                best = &t;
            }
        }
        if (!best) continue;
        w.spring.rosters[best->id].push_back(p->id);
        SpringAlum& a = w.spring.alumni[p->id];
        if (a.firstSeason == 0) {
            a.firstSeason = w.spring.season;
            a.overallAtSpring = p->overall;
            a.ageAtSpring = p->age;
        }
        a.lastSeason = w.spring.season;
    }
}

struct TeamGame {
    int score = 0, td = 0, fg = 0, fga = 0, xp = 0;
};

// One side's offence against the other's defence: the score and every stat line.
TeamGame play_side(World& w, Rng& r, const std::string& offTeam, Depth& off, const std::string& defTeam, Depth& def, double offRating, double defRating, bool home)
{
    const Json& M = RES(w);
    TeamGame g;
    const double diff = offRating - defRating;
    const double teamNoise = r.gauss(0, M.value("teamGameSd", 0.04));
    const double pTd = std::clamp(M.value("tdChance", 0.19) + M.value("tdPerPoint", 0.012) * diff + teamNoise + (home ? M.value("homeEdge", 0.01) : 0.0), 0.03, 0.5);
    const double pFg = std::clamp(M.value("fgChance", 0.13) + M.value("fgPerPoint", 0.002) * diff, 0.03, 0.3);
    const double miss = M.value("fgMissRate", 0.15);
    for (int d = 0; d < M.value("drives", 11); ++d) {
        const double u = r.unit();
        if (u < pTd) ++g.td;
        else if (u < pTd + pFg) { ++g.fg; ++g.fga; }
        else if (u < pTd + pFg + pFg * miss) ++g.fga;
    }
    g.xp = binomial(r, g.td, M.value("xp", 0.95));
    g.score = 6 * g.td + g.xp + 3 * g.fg;

    auto at = [](Depth& d, const char* grp, std::size_t i) -> Player* {
        const auto it = d.find(grp);
        return it != d.end() && i < it->second.size() ? it->second[i] : nullptr;
    };
    auto L = [&](Player* p, const std::string& team) -> SpringStatLine* { return p ? &line(w, *p, team) : nullptr; };
    Player* qb = at(off, "QB", 0);
    const double qbOv = qb ? qb->overall : 40.0;
    const auto ds = starters_of(w, def);
    const double cover = unit_mean(ds, {{"CB", 3}, {"S", 2}});
    const double front = unit_mean(ds, {{"DL", 2}, {"Edge", 2}});
    const auto os = starters_of(w, off);
    const double runUnit = (unit_mean(os, {{"RB", 1}}) + unit_mean(os, {{"OL", 5}})) / 2.0;

    // passing
    const int passTd = binomial(r, g.td, M.value("passTdShare", 0.6));
    const int rushTd = g.td - passTd;
    const int att = std::max(15, static_cast<int>(std::lround(r.gauss(M.value("passAtt", 31.0), M.value("passAttSd", 5.0)))));
    const double pct = std::clamp(M.value("completion", 0.6) + M.value("completionPerPoint", 0.004) * (qbOv - cover) + r.gauss(0, M.value("completionSd", 0.05)), 0.35, 0.8);
    const int comp = std::max(passTd, static_cast<int>(std::lround(att * pct)));
    const double ypc = std::max(5.0, M.value("yardsPerCompletion", 10.8) + M.value("ypcPerPoint", 0.06) * diff + r.gauss(0, M.value("ypcSd", 1.5)));
    const int passYds = static_cast<int>(std::lround(comp * ypc));
    const int ints = poisson(r, std::max(0.1, M.value("interceptions", 0.9) + M.value("intPerPoint", -0.015) * (qbOv - cover)));
    if (SpringStatLine* l = L(qb, offTeam)) {
        l->passAtt += att;
        l->passComp += comp;
        l->passYds += passYds;
        l->passTd += passTd;
        l->passInt += ints;
    }
    // receivers: completions and touchdown catches by target share
    const Json& T = M.at("targets");
    std::vector<Player*> slots = {at(off, "WR", 0), at(off, "WR", 1), at(off, "WR", 2), at(off, "TE", 0), at(off, "RB", 0), nullptr};
    for (std::size_t i : {std::size_t(3), std::size_t(1), std::size_t(0)}) // the other target: WR4, TE2, RB2
        if (!slots[5]) slots[5] = i == 3 ? at(off, "WR", 3) : i == 1 ? at(off, "TE", 1) : at(off, "RB", 1);
    const std::vector<double> tw = {T.value("WR1", 0.27), T.value("WR2", 0.21), T.value("WR3", 0.15), T.value("TE1", 0.17), T.value("RB1", 0.12), T.value("other", 0.08)};
    std::vector<int> rec(slots.size(), 0), tds(slots.size(), 0);
    for (int c = 0; c < comp; ++c) rec[pick_weighted(r, tw)]++;
    for (int c = 0; c < passTd; ++c) tds[pick_weighted(r, tw)]++;
    int yardsLeft = passYds;
    for (std::size_t i = 0; i < slots.size(); ++i) {
        SpringStatLine* l = L(slots[i], offTeam);
        if (!l) continue;
        const int y = i + 1 == slots.size() ? yardsLeft : static_cast<int>(std::lround(static_cast<double>(passYds) * rec[i] / std::max(1, comp)));
        l->rec += rec[i];
        l->recYds += y;
        l->recTd += tds[i];
        yardsLeft -= y;
    }
    // running
    const int carries = std::max(10, static_cast<int>(std::lround(r.gauss(M.value("carries", 25.0), M.value("carriesSd", 4.0)))));
    const double ypr = std::max(1.5, M.value("yardsPerCarry", 4.1) + M.value("yprPerPoint", 0.03) * (runUnit - front) + r.gauss(0, M.value("yprSd", 0.8)));
    const Json& C = M.at("carryShare");
    const std::vector<Player*> backs = {at(off, "RB", 0), at(off, "RB", 1), qb};
    const std::vector<double> cw = {C.value("RB1", 0.68), C.value("RB2", 0.22), C.value("QB1", 0.1)};
    std::vector<int> car(3, 0), rtd(3, 0);
    for (int c = 0; c < carries; ++c) car[pick_weighted(r, cw)]++;
    for (int c = 0; c < rushTd; ++c) rtd[pick_weighted(r, cw)]++;
    for (std::size_t i = 0; i < backs.size(); ++i)
        if (SpringStatLine* l = L(backs[i], offTeam)) {
            l->rushAtt += car[i];
            l->rushYds += static_cast<int>(std::lround(car[i] * ypr + r.gauss(0, 2.0 * std::sqrt(static_cast<double>(car[i])))));
            l->rushTd += rtd[i];
        }
    // the defence: tackles, sacks, interceptions by group share, then one of that group's starters
    const Json& St = SP(w).at("starters");
    auto starter = [&](const std::string& grp) -> Player* {
        const auto it = def.find(grp);
        if (it == def.end() || it->second.empty()) return nullptr;
        const int n = std::min<int>(static_cast<int>(it->second.size()), St.value(grp, 1));
        return it->second[static_cast<std::size_t>(r.below(n))];
    };
    auto spread = [&](const Json& shares, int count, auto&& add) {
        std::vector<std::string> gs;
        std::vector<double> ws;
        for (auto it = shares.begin(); it != shares.end(); ++it) {
            gs.push_back(it.key());
            ws.push_back(it.value().get<double>());
        }
        for (int k = 0; k < count; ++k)
            if (Player* p = starter(gs[pick_weighted(r, ws)])) add(line(w, *p, defTeam));
    };
    spread(M.at("tackles"), comp + carries - g.td, [](SpringStatLine& l) { l.tackles++; });
    spread(M.at("sackShare"), poisson(r, M.value("sacks", 2.2)), [](SpringStatLine& l) { l.sacks += 1; });
    spread(M.at("intShare"), ints, [](SpringStatLine& l) { l.ints++; });
    // the kicker
    if (const auto it = off.find("ST"); it != off.end())
        for (Player* k : it->second)
            if (k->position == "K") {
                SpringStatLine& l = line(w, *k, offTeam);
                l.fgm += g.fg;
                l.fga += g.fga;
                break;
            }
    return g;
}

double off_rating(const World& w, const Depth& d) { return spring_offence(w, starters_of(w, d)); }
double def_rating(const World& w, const Depth& d) { return spring_defence(w, starters_of(w, d)); }

// Games played, starts and the reps (growth like an FLA backup's) for everyone on a team this week.
void appearances(World& w, const std::string& team, Depth& d)
{
    const Json& S = SP(w);
    const double rep = S.value("repShare", 0.35), backup = S.value("backupShare", 0.25);
    for (auto& [grp, v] : d) {
        const int n = S.at("starters").value(grp, 0);
        for (std::size_t i = 0; i < v.size(); ++i) {
            Player& p = *v[i];
            SpringStatLine& l = line(w, p, team);
            l.gp++;
            const bool starts = static_cast<int>(i) < n;
            l.gs += starts;
            const std::string role = p.bestRole.empty() ? p.position : p.bestRole;
            w.file(p.id).devGame[role] += rep * (starts ? 1.0 : backup);
        }
    }
}

// How good a week was, for the news (yards / 100 and touchdowns / 2, defensive plays).
double week_score(const SpringStatLine& now, const SpringStatLine& before)
{
    return (now.passYds - before.passYds) / 250.0 + (now.passTd - before.passTd) * 0.5 + (now.rushYds - before.rushYds) / 100.0 + (now.recYds - before.recYds) / 100.0 +
           (now.rushTd - before.rushTd + now.recTd - before.recTd) * 0.5 + (now.sacks - before.sacks) * 0.7 + (now.ints - before.ints) * 0.8;
}

void play_game(World& w, SpringGame& g)
{
    Depth home = depth_of(w, g.home), away = depth_of(w, g.away);
    // a week's lines before the game (the news compares)
    std::map<std::string, SpringStatLine> before;
    for (const Depth* d : {&home, &away})
        for (const auto& [grp, v] : *d)
            for (const Player* p : v) {
                const SpringStatLine* l = spring_line(w, p->id, w.spring.season);
                before[p->id] = l ? *l : SpringStatLine{};
            }
    appearances(w, g.home, home);
    appearances(w, g.away, away);
    Rng r = w.rng("spring/game/" + g.home + "/" + g.away);
    const double hOff = off_rating(w, home), hDef = def_rating(w, home), aOff = off_rating(w, away), aDef = def_rating(w, away);
    const TeamGame h = play_side(w, r, g.home, home, g.away, away, hOff, aDef, true);
    const TeamGame a = play_side(w, r, g.away, away, g.home, home, aOff, hDef, false);
    g.homeScore = h.score;
    g.awayScore = a.score;
    if (g.playoff && g.homeScore == g.awayScore) (r.chance(0.5) ? g.homeScore : g.awayScore) += 3; // overtime: a field goal
    // a former first-rounder's good week is news, once a spring
    const double good = SP(w).value("newsGoodWeek", 1.5);
    for (const auto& [id, b] : before) {
        const SpringStatLine* l = spring_line(w, id, w.spring.season);
        const auto f = w.files.find(id);
        if (!l || f == w.files.end() || f->second.draftRound != 1 || week_score(*l, b) < good) continue;
        const std::string key = std::to_string(w.spring.season) + "|" + id;
        if (w.spring.newsDone.count(key)) continue;
        w.spring.newsDone.insert(key);
        const Player* p = w.player(id);
        NewsItem n;
        n.day = w.today;
        n.kind = "spring";
        n.playerId = id;
        n.tier = "headline";
        n.headline = "Former first-rounder " + (p ? p->name() : id) + " is tearing up the spring league with the " + spring_team_name(w, l->team);
        w.news.push_back(n);
    }
}

struct Standing {
    std::string team;
    int w = 0, l = 0, t = 0, pf = 0, pa = 0;
    double pct() const { return (w + 0.5 * t) / std::max(1, w + l + t); }
};
std::vector<Standing> standings(const World& w)
{
    std::map<std::string, Standing> m;
    for (const auto& t : spring_teams(w)) m[t.id].team = t.id;
    for (const auto& g : w.spring.games) {
        if (g.playoff || g.homeScore < 0) continue;
        Standing& h = m[g.home];
        Standing& a = m[g.away];
        h.pf += g.homeScore; h.pa += g.awayScore;
        a.pf += g.awayScore; a.pa += g.homeScore;
        if (g.homeScore > g.awayScore) { h.w++; a.l++; }
        else if (g.homeScore < g.awayScore) { a.w++; h.l++; }
        else { h.t++; a.t++; }
    }
    std::vector<Standing> v;
    for (auto& [id, s] : m) v.push_back(s);
    std::stable_sort(v.begin(), v.end(), [](const Standing& a, const Standing& b) {
        if (a.pct() != b.pct()) return a.pct() > b.pct();
        if (a.pf - a.pa != b.pf - b.pa) return a.pf - a.pa > b.pf - b.pa;
        return a.team < b.team;
    });
    return v;
}

// The regular season: each pair once (the circle method), then the first rounds again with home and away swapped.
void make_schedule(World& w)
{
    const auto teams = spring_teams(w);
    const auto days = spring_game_days(w);
    const int weeks = SP(w).value("regularWeeks", 10);
    std::vector<std::string> ids;
    for (const auto& t : teams) ids.push_back(t.id);
    if (ids.size() % 2) ids.push_back(""); // a bye
    const int n = static_cast<int>(ids.size()), rounds = std::max(1, n - 1);
    w.spring.games.clear();
    for (int wk = 0; wk < weeks && wk < static_cast<int>(days.size()); ++wk) {
        const int round = wk % rounds;
        const bool swap = (wk / rounds) % 2 == 1;
        std::vector<std::string> o = ids;
        std::rotate(o.begin() + 1, o.begin() + 1 + (n - 1 - round) % std::max(1, n - 1), o.end());
        for (int i = 0; i < n / 2; ++i) {
            std::string h = o[static_cast<std::size_t>(i)], a = o[static_cast<std::size_t>(n - 1 - i)];
            if (h.empty() || a.empty()) continue;
            if ((i + round) % 2 == 1) std::swap(h, a);
            if (swap) std::swap(h, a);
            SpringGame g;
            g.day = days[static_cast<std::size_t>(wk)];
            g.week = wk + 1;
            g.home = h;
            g.away = a;
            w.spring.games.push_back(g);
        }
    }
}

// After the regular season: the semi-finals (1 v 4, 2 v 3); after them, the final (the better seed at home).
void add_playoff_round(World& w, int week, int day)
{
    std::vector<SpringGame> round;
    const int playoffTeams = SP(w).value("playoffTeams", 4);
    const auto st = standings(w);
    auto seed = [&](const std::string& t) {
        for (std::size_t i = 0; i < st.size(); ++i)
            if (st[i].team == t) return static_cast<int>(i);
        return 99;
    };
    std::vector<std::string> in;
    const int regular = SP(w).value("regularWeeks", 10);
    if (week == regular + 1) {
        for (int i = 0; i < playoffTeams && i < static_cast<int>(st.size()); ++i) in.push_back(st[static_cast<std::size_t>(i)].team);
    } else {
        for (const auto& g : w.spring.games)
            if (g.playoff && g.week == week - 1) in.push_back(g.homeScore > g.awayScore ? g.home : g.away);
        std::stable_sort(in.begin(), in.end(), [&](const std::string& a, const std::string& b) { return seed(a) < seed(b); });
    }
    const int n = static_cast<int>(in.size());
    for (int i = 0; i < n / 2; ++i) {
        SpringGame g;
        g.day = day;
        g.week = week;
        g.playoff = true;
        g.home = in[static_cast<std::size_t>(i)];
        g.away = in[static_cast<std::size_t>(n - 1 - i)];
        w.spring.games.push_back(g);
    }
}

int playoff_weeks(const World& w)
{
    int k = 0;
    for (int n = SP(w).value("playoffTeams", 4); n > 1; n /= 2) ++k;
    return k;
}

void open_spring(World& w)
{
    SpringLeague& s = w.spring;
    s.ready = true;
    s.season = w.year.season;
    s.rosters.clear();
    s.games.clear();
    s.declined.clear();
    for (const auto& t : spring_teams(w)) s.rosters[t.id];
    init_free_since(w);
    make_schedule(w);
    signing_pass(w);
    league_event(w, "spring_league", SP(w).value("name", std::string("The spring league")) + ": rosters form; games from " + iso_date(spring_game_days(w).front()));
}

void close_spring(World& w)
{
    SpringLeague& s = w.spring;
    const SpringGame* final = nullptr;
    for (const auto& g : s.games)
        if (g.playoff && (!final || g.week > final->week)) final = &g;
    if (final && final->homeScore >= 0) {
        const std::string champ = final->homeScore > final->awayScore ? final->home : final->away;
        s.champions[s.season] = champ;
        const std::string name = spring_team_name(w, champ);
        league_event(w, "spring_league", name + " win the " + SP(w).value("name", std::string("spring league")) + " final");
        NewsItem n;
        n.day = w.today;
        n.kind = "spring";
        n.headline = name + " win the " + SP(w).value("name", std::string("spring league")) + " championship";
        w.news.push_back(n);
    }
    int played = 0;
    for (const auto& [id, lines] : s.stats)
        if (!lines.empty() && lines.back().season == s.season && lines.back().gp > 0) ++played;
    seat_count(w, "spring:players", played);
    seat_count(w, "spring:seasons");
    s.rosters.clear(); // the unsigned stay in the pool, with this spring's tape
    s.declined.clear();
    s.freeSince.clear();
}

} // namespace

std::vector<SpringTeam> spring_teams(const World& w)
{
    std::vector<SpringTeam> out;
    if (!enabled(w)) return out;
    std::set<std::string> fla;
    for (const auto& t : w.L.teams) fla.insert(t.city);
    const int n = SP(w).value("teams", 8);
    for (const auto& c : SP(w).at("candidates")) {
        if (static_cast<int>(out.size()) >= n) break;
        if (fla.count(c.at("city").get<std::string>())) continue;
        out.push_back({c.at("id"), c.at("city"), c.at("name"), c.value("region", std::string()), c.value("market", std::string("S"))});
    }
    return out;
}

std::string spring_team_name(const World& w, const std::string& id)
{
    for (const auto& t : spring_teams(w))
        if (t.id == id) return t.city + " " + t.name;
    return id;
}

int spring_open_day(const World& w) { return w.year.day_of("league_year") + SP(w).value("openDays", 7); }

std::vector<int> spring_game_days(const World& w)
{
    std::vector<int> d;
    const int kick = w.year.day_of("league_year") + SP(w).value("kickoffDays", 14);
    const int weeks = SP(w).value("regularWeeks", 10) + playoff_weeks(w);
    for (int k = 0; k < weeks; ++k) d.push_back(kick + 7 * k);
    return d;
}

int spring_wait_days(const World& w, const Player& p)
{
    const Json& S = SP(w);
    const double ambition = p.personality.empty() ? 10.0 : p.personality[static_cast<std::size_t>(w.pd.trait("financial_ambition"))];
    const double days = S.value("minUnsignedDays", 21) + S.value("waitPerPoint", 4.0) * std::max(0.0, p.overall - S.value("fringeOverall", 62.0)) +
                        S.value("ambitionDays", 14.0) * std::clamp((ambition - 10.0) / 10.0, 0.0, 1.0);
    return static_cast<int>(std::lround(days));
}

bool spring_would_go(const World& w, const Player& p)
{
    const Json& S = SP(w);
    if (p.age > S.value("maxAge", 33)) return false;
    return noise(w).unit("go/" + std::to_string(w.year.season) + "/" + p.id) < table_at(S.at("goByAge"), p.age);
}

std::string spring_team_of(const World& w, const std::string& playerId)
{
    for (const auto& [t, ids] : w.spring.rosters)
        if (std::find(ids.begin(), ids.end(), playerId) != ids.end()) return t;
    return "";
}

const SpringStatLine* spring_line(const World& w, const std::string& playerId, int season)
{
    const auto it = w.spring.stats.find(playerId);
    if (it == w.spring.stats.end()) return nullptr;
    for (const auto& l : it->second)
        if (l.season == season) return &l;
    return nullptr;
}

int spring_games_this_year(const World& w, const Player& p)
{
    if (w.spring.stats.empty()) return 0;
    const SpringStatLine* l = spring_line(w, p.id, w.year.season);
    return l ? l->gp : 0;
}

double spring_offence(const World& w, const std::map<std::string, std::vector<int>>& s)
{
    const Json& O = RES(w).at("offence");
    return O.value("QB", 0.3) * unit_mean(s, {{"QB", 1}}) + O.value("OL", 0.25) * unit_mean(s, {{"OL", 5}}) +
           O.value("receivers", 0.25) * unit_mean(s, {{"WR", 3}, {"TE", 1}}) + O.value("RB", 0.2) * unit_mean(s, {{"RB", 1}});
}

double spring_defence(const World& w, const std::map<std::string, std::vector<int>>& s)
{
    const Json& D = RES(w).at("defence");
    return D.value("front", 0.35) * unit_mean(s, {{"DL", 2}, {"Edge", 2}}) + D.value("LB", 0.25) * unit_mean(s, {{"LB", 3}}) +
           D.value("secondary", 0.4) * unit_mean(s, {{"CB", 3}, {"S", 2}});
}

void spring_daily(World& w)
{
    if (!enabled(w) || spring_teams(w).size() < 2) return;
    if (w.today == spring_open_day(w)) {
        // no spring without the players for it: a new save starts with no free agents (its first offseason has none)
        int pool = 0;
        for (const auto& p : w.st.players) pool += p.status == Status::FreeAgent && p.age <= SP(w).value("maxAge", 33);
        if (pool >= SP(w).value("minPoolAtOpen", 150)) open_spring(w);
        return;
    }
    if (!w.spring.ready || w.spring.season != w.year.season) return;
    const auto days = spring_game_days(w);
    if (w.today < days.front() - 1 || w.today > days.back() + 1) return;
    if (w.today == days.back() + 1) {
        close_spring(w);
        return;
    }
    const int regular = SP(w).value("regularWeeks", 10);
    for (std::size_t k = 0; k < days.size(); ++k) {
        const int week = static_cast<int>(k) + 1;
        if (w.today == days[k] - 1) signing_pass(w);
        if (w.today != days[k]) continue;
        if (week > regular) add_playoff_round(w, week, days[k]);
        for (auto& g : w.spring.games)
            if (g.week == week && g.homeScore < 0) play_game(w, g);
        // AI teams put a pro scout on the league (the user's team chooses its own jobs)
        if (week == SP(w).value("aiScoutWeek", 4))
            for (const auto& t : w.L.teams) {
                if (t.id == w.userTeam || team_scouts(w, t.id, false).empty()) continue;
                ScoutJob job;
                job.type = "spring";
                job.focus = "tape";
                job.automatic = true;
                create_scout_job(w, t.id, job);
            }
    }
}

void spring_new_league_year(World& w)
{
    if (!enabled(w)) return;
    const Json& S = SP(w);
    const int starts = S.value("starterStarts", 8), gain = S.value("bloomGain", 8), bloomAge = S.value("bloomMinAge", 24);
    const int window = S.value("bloomWindow", 3);
    const int last = w.year.season - 1;
    // a late bloom is growth beyond the ordinary: this season's snapshot of every player's age and overall, and the
    // league's mean gain since an earlier snapshot by the age then (players who are still in the league)
    auto& snaps = w.spring.ageSnaps;
    for (const auto& p : w.st.players)
        if (p.status != Status::Retired && p.status != Status::DraftProspect) snaps[w.year.season][p.id] = {p.age, p.overall};
    while (!snaps.empty() && snaps.begin()->first < w.year.season - window) snaps.erase(snaps.begin());
    std::map<int, std::map<int, std::pair<double, int>>> typical; // snapshot season -> age then -> (gain sum, n)
    for (const auto& [season, m] : snaps) {
        if (season == w.year.season) continue;
        auto& t = typical[season];
        for (const auto& [id, ao] : m)
            if (const Player* q = w.player(id); q && q->status != Status::Retired) {
                t[ao.first].first += q->overall - ao.second;
                ++t[ao.first].second;
            }
    }
    const auto typical_gain = [&](int season, int age) {
        const auto s = typical.find(season);
        if (s == typical.end()) return 0.0;
        const auto a = s->second.find(age);
        return a == s->second.end() || a->second.second == 0 ? 0.0 : a->second.first / a->second.second;
    };
    std::vector<std::string> gone;
    for (auto& [id, a] : w.spring.alumni) {
        const Player* p = w.player(id);
        if (!p || p->status == Status::Retired) {
            gone.push_back(id);
            continue;
        }
        const auto f = w.files.find(id);
        bool playedLast = false, startedIn3 = false, startedEver = false, startedBefore = false;
        if (f != w.files.end())
            for (const auto& s : f->second.seasons) {
                if (s.teamId.empty()) continue;
                // "became" a starter: a veteran who started before he was cut and went to the spring doesn't count
                if (s.season < a.firstSeason) {
                    startedBefore = startedBefore || s.gamesStarted >= starts;
                    continue;
                }
                playedLast = playedLast || (s.season == last && a.lastSeason == last && s.gamesActive > 0);
                startedIn3 = startedIn3 || (s.season <= a.firstSeason + 2 && s.gamesStarted >= starts);
                startedEver = startedEver || s.gamesStarted >= starts;
            }
        if (a.lastSeason == last && (playedLast || (on_team(*p, p->teamId) && !p->teamId.empty()))) {
            a.returned = true;
            seat_count(w, "spring:returns");
        }
        if (!a.starter && !startedBefore && startedIn3) {
            a.starter = true;
            seat_count(w, "spring:starters");
        }
        // a late bloomer (rulebook 49): within `bloomWindow` seasons of his spring he starts and is `bloomGain` better
        // than at it beyond what a typical player of his age gained over the same seasons (no snapshot yet: none)
        const bool inWindow = w.year.season - a.firstSeason <= window && snaps.count(a.firstSeason) && a.firstSeason < w.year.season;
        if (!a.bloomer && !startedBefore && startedIn3 && inWindow && a.ageAtSpring >= bloomAge &&
            p->overall - a.overallAtSpring >= gain + typical_gain(a.firstSeason, a.ageAtSpring)) {
            a.bloomer = true;
            seat_count(w, "spring:bloomers");
        }
    }
    for (const auto& id : gone) w.spring.alumni.erase(id);
}

Json spring_view(const World& w, const std::string& team)
{
    Json j = Json::object();
    const Json& S = SP(w);
    j["enabled"] = enabled(w);
    j["name"] = S.value("name", std::string());
    j["short"] = S.value("short", std::string());
    j["season"] = w.spring.season;
    Json teams = Json::array();
    for (const auto& t : spring_teams(w)) {
        Json x = {{"id", t.id}, {"city", t.city}, {"name", t.name}, {"region", t.region}, {"market", t.market}};
        const auto r = w.spring.rosters.find(t.id);
        x["roster"] = r == w.spring.rosters.end() ? Json::array() : Json(r->second);
        teams.push_back(x);
    }
    j["teams"] = teams;
    Json st = Json::array();
    for (const auto& s : standings(w)) st.push_back({{"team", s.team}, {"w", s.w}, {"l", s.l}, {"t", s.t}, {"pf", s.pf}, {"pa", s.pa}});
    j["standings"] = st;
    Json games = Json::array();
    for (const auto& g : w.spring.games)
        games.push_back({{"day", g.day}, {"week", g.week}, {"home", g.home}, {"away", g.away}, {"homeScore", g.homeScore}, {"awayScore", g.awayScore}, {"playoff", g.playoff}});
    j["games"] = games;
    Json champs = Json::object();
    for (const auto& [season, t] : w.spring.champions) champs[std::to_string(season)] = t;
    j["champions"] = champs;
    // leaders this spring
    std::vector<std::pair<std::string, const SpringStatLine*>> lines;
    for (const auto& [id, v] : w.spring.stats)
        if (!v.empty() && v.back().season == w.spring.season) lines.push_back({id, &v.back()});
    auto leaders = [&](const char* key, auto&& val) {
        std::vector<std::pair<double, std::string>> v;
        for (const auto& [id, l] : lines)
            if (val(*l) > 0) v.push_back({-static_cast<double>(val(*l)), id});
        std::sort(v.begin(), v.end());
        Json out = Json::array();
        for (std::size_t i = 0; i < v.size() && i < 5; ++i) out.push_back({{"playerId", v[i].second}, {"value", -v[i].first}});
        j["leaders"][key] = out;
    };
    j["leaders"] = Json::object();
    leaders("passYds", [](const SpringStatLine& l) { return static_cast<double>(l.passYds); });
    leaders("rushYds", [](const SpringStatLine& l) { return static_cast<double>(l.rushYds); });
    leaders("recYds", [](const SpringStatLine& l) { return static_cast<double>(l.recYds); });
    leaders("sacks", [](const SpringStatLine& l) { return l.sacks; });
    leaders("ints", [](const SpringStatLine& l) { return static_cast<double>(l.ints); });
    leaders("tackles", [](const SpringStatLine& l) { return static_cast<double>(l.tackles); });
    // the top FLA prospects: this spring's players still unsigned, by the team's read of them
    std::vector<std::pair<double, const Player*>> top;
    for (const auto& [id, l] : lines) {
        const Player* p = w.player(id);
        if (!p || p->status != Status::FreeAgent) continue;
        const double ov = team.empty() ? p->overall : believed(w, team, *p).overall;
        top.push_back({-ov, p});
    }
    std::stable_sort(top.begin(), top.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first < b.first : a.second->id < b.second->id; });
    Json tp = Json::array();
    for (std::size_t i = 0; i < top.size() && i < 15; ++i) {
        const Player& p = *top[i].second;
        tp.push_back({{"playerId", p.id}, {"name", p.name()}, {"group", p.group}, {"age", p.age}, {"overall", std::lround(-top[i].first)}, {"team", spring_team_of(w, p.id)}});
    }
    j["topProspects"] = tp;
    // every line this spring (the player pages show a player's lines over the years: playerLines)
    Json pl = Json::object();
    for (const auto& [id, l] : lines)
        pl[id] = {{"team", l->team}, {"gp", l->gp}, {"gs", l->gs}, {"passAtt", l->passAtt}, {"passComp", l->passComp}, {"passYds", l->passYds}, {"passTd", l->passTd},
                  {"passInt", l->passInt}, {"rushAtt", l->rushAtt}, {"rushYds", l->rushYds}, {"rushTd", l->rushTd}, {"rec", l->rec}, {"recYds", l->recYds},
                  {"recTd", l->recTd}, {"tackles", l->tackles}, {"sacks", l->sacks}, {"ints", l->ints}, {"fgm", l->fgm}, {"fga", l->fga}};
    j["lines"] = pl;
    return j;
}

} // namespace fmgmt
