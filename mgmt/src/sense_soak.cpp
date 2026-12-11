#include "footballmgmt/sense_soak.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "footballmgmt/contracts.h"
#include "footballmgmt/roster.h"

// #114 AI roster cuts check and #115 AI sense audit (areas 1-8). Targets: docs/design/proposals/114-ai-roster-cuts.md
// and 115-ai-sense-audit.md (research: docs/research/ai-roster-cuts.md, ai-sense-front-office.md). Every target here is
// the proposal's first-pass number; a row outside it is a finding for Rob (tuning goes to him first), not a fix.

namespace fmgmt {

namespace {

constexpr std::size_t kOddMax = 400; // odd moves kept per season (the report lists them all; a runaway can't grow the save)

double r2(double x) { return std::round(x * 100.0) / 100.0; }

double mean_of(const std::vector<double>& v)
{
    if (v.empty()) return -1.0;
    double s = 0;
    for (double x : v) s += x;
    return s / static_cast<double>(v.size());
}

double median_of(std::vector<double> v)
{
    if (v.empty()) return -1.0;
    std::sort(v.begin(), v.end());
    const std::size_t n = v.size();
    return n % 2 ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

Json& rec(World& w, const char* part)
{
    Json& s = w.avStats[std::to_string(w.year.season)];
    if (!s.is_object()) s = Json::object();
    if (!s.contains(part) || !s.at(part).is_object()) s[part] = Json::object();
    return s[part];
}

void bump(Json& j, const std::string& k, double by = 1.0) { j[k] = j.value(k, 0.0) + by; }

void odd(Json& r, const std::string& team, const std::string& what, const std::string& why)
{
    if (!r.contains("odd")) r["odd"] = Json::array();
    if (r["odd"].size() >= kOddMax) { bump(r, "oddDropped"); return; }
    r["odd"].push_back({{"team", team}, {"what", what}, {"why", why}});
}

bool ai_team(const World& w, const std::string& team) { return !team.empty() && w.teams.count(team) && team != w.userTeam; }

std::string pname(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    return p ? p->name() + " (" + p->position + ")" : id;
}

const PlayerFile* file_of(const World& w, const std::string& id)
{
    auto it = w.files.find(id);
    return it == w.files.end() ? nullptr : &it->second;
}

// the starting quarterback on the base offence chart
std::string qb1(const World& w, const std::string& team)
{
    const auto& chart = w.teams.at(team).depth.chart;
    auto it = chart.find("base_off");
    if (it == chart.end()) return "";
    for (const auto& [slot, ids] : it->second)
        if (!ids.empty())
            if (const Player* p = w.player(ids.front()); p && p->group == "QB") return p->id;
    return "";
}

// a team's record before a day (regular-season results so far)
struct Rec { int w = 0, l = 0, t = 0; double pct() const { const int g = w + l + t; return g ? (w + 0.5 * t) / g : 0.0; } int games() const { return w + l + t; } };
Rec record_before(const World& w, const std::string& team, int day)
{
    Rec r;
    for (const auto& g : w.season.results) {
        if (g.home != team && g.away != team) continue;
        if (g.week < 1 || g.week > static_cast<int>(w.year.weekGames.size()) || w.year.weekGames[static_cast<std::size_t>(g.week - 1)] >= day) continue;
        const int mine = g.home == team ? g.homeScore : g.awayScore, theirs = g.home == team ? g.awayScore : g.homeScore;
        (mine > theirs ? r.w : mine < theirs ? r.l : r.t)++;
    }
    return r;
}

const SeasonResult* season_result(const World& w, int season)
{
    for (const auto& s : w.history)
        if (s.season == season) return &s;
    return nullptr;
}

std::string pos_key(const Player& p) { return p.group == "OL" ? (p.position == "LT" || p.position == "RT" ? "OT" : "IOL") : p.group; }

// a player's rank at his position among rostered players (1 = best), specialists 999
int rank_at(const World& w, const Player& p)
{
    if (p.group == "ST") return 999;
    const std::string k = pos_key(p);
    int r = 1;
    for (const auto& q : w.st.players)
        if (q.status == Status::Roster && q.id != p.id && q.group != "ST" && pos_key(q) == k && q.overall > p.overall) ++r;
    return r;
}

void add_row(std::vector<SoakCheck>& out, const std::string& group, const std::string& check, double value, double okMin, double okMax,
             double failMin = -1e18, double failMax = 1e18)
{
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
}

// every season's record of one part, oldest first
std::vector<std::pair<int, const Json*>> parts(const World& w, const char* part)
{
    std::vector<std::pair<int, const Json*>> v;
    for (auto it = w.avStats.begin(); it != w.avStats.end(); ++it) {
        if (!it.value().is_object() || !it.value().contains(part)) continue;
        int s = 0;
        try { s = std::stoi(it.key()); } catch (...) { continue; }
        v.push_back({s, &it.value().at(part)});
    }
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    return v;
}

// per-team values of `key` (an object team -> number) pooled into each team's mean over the seasons
std::vector<double> team_means(const std::vector<std::pair<int, const Json*>>& P, const char* key)
{
    std::map<std::string, std::vector<double>> by;
    for (const auto& [s, j] : P)
        if (j->contains(key) && j->at(key).is_object())
            for (auto it = j->at(key).begin(); it != j->at(key).end(); ++it)
                if (it.value().is_number()) by[it.key()].push_back(it.value().get<double>());
    std::vector<double> out;
    for (const auto& [t, v] : by) out.push_back(mean_of(v));
    return out;
}

// every per-team value of `key` over all seasons (team-seasons)
std::vector<double> team_seasons(const std::vector<std::pair<int, const Json*>>& P, const char* key)
{
    std::vector<double> out;
    for (const auto& [s, j] : P)
        if (j->contains(key) && j->at(key).is_object())
            for (auto it = j->at(key).begin(); it != j->at(key).end(); ++it)
                if (it.value().is_number()) out.push_back(it.value().get<double>());
    return out;
}

double sum_of(const std::vector<std::pair<int, const Json*>>& P, const char* key)
{
    double v = 0;
    for (const auto& [s, j] : P) v += j->value(key, 0.0);
    return v;
}

double per_season(const std::vector<std::pair<int, const Json*>>& P, const char* key, const char* needs = nullptr)
{
    double v = 0;
    int n = 0;
    for (const auto& [s, j] : P)
        if (!needs || j->contains(needs)) { v += j->value(key, 0.0); ++n; }
    return n ? v / n : -1.0;
}

double pct(double a, double b) { return b > 0 ? 100.0 * a / b : -1.0; }

Json odd_list(const std::vector<std::pair<int, const Json*>>& P)
{
    Json out = Json::array();
    for (const auto& [s, j] : P)
        if (j->contains("odd"))
            for (const auto& o : j->at("odd")) {
                Json x = o;
                x["season"] = s;
                out.push_back(x);
            }
    return out;
}

} // namespace

// ------------------------------------------------------------------ pure helpers

std::vector<std::string> shape_odd_moves(const ShapeCount& s, const std::map<std::string, int>& minimums)
{
    std::vector<std::string> out;
    const int qb = s.groups.count("QB") ? s.groups.at("QB") : 0;
    if (qb <= 1) out.push_back(std::to_string(qb) + " QB on the 53");
    if (qb >= 4) out.push_back(std::to_string(qb) + " QBs on the 53");
    if (s.kHealthy >= 2) out.push_back(std::to_string(s.kHealthy) + " healthy kickers");
    if (s.k == 0) out.push_back("no kicker");
    if (s.p == 0) out.push_back("no punter");
    if (s.ls == 0) out.push_back("no long snapper");
    for (const auto& [g, mn] : minimums) {
        if (g == "FB" || g == "ST") continue;
        const int n = s.groups.count(g) ? s.groups.at(g) : 0;
        if (n == mn) out.push_back(g + " at its minimum (" + std::to_string(n) + ")");
    }
    return out;
}

int worst_to_first(const std::map<std::string, std::string>& divisionOf, const std::map<std::string, int>& prevRank, const std::map<std::string, int>& nowRank)
{
    std::map<std::string, int> last; // division -> its last place (the most teams ranked)
    for (const auto& [t, d] : divisionOf)
        if (auto it = prevRank.find(t); it != prevRank.end()) last[d] = std::max(last[d], it->second);
    int n = 0;
    for (const auto& [t, d] : divisionOf) {
        const auto p = prevRank.find(t), q = nowRank.find(t);
        if (p != prevRank.end() && q != nowRank.end() && p->second == last[d] && last[d] > 1 && q->second == 1) ++n;
    }
    return n;
}

std::string hire_background(const std::vector<CareerJob>& career)
{
    if (career.empty()) return "other";
    for (std::size_t i = 0; i + 1 < career.size(); ++i)
        if (career[i].role == "Head coach") return "head coach";
    if (career.size() >= 2) {
        const std::string& r = career[career.size() - 2].role;
        if (r == "Offensive coordinator") return "offensive coordinator";
        if (r == "Defensive coordinator") return "defensive coordinator";
    }
    return "other";
}

Json team_spread(std::vector<double> v)
{
    Json j;
    j["n"] = static_cast<int>(v.size());
    if (v.empty()) return j;
    std::sort(v.begin(), v.end());
    auto q = [&](double f) { return r2(v[static_cast<std::size_t>(std::clamp(f * static_cast<double>(v.size() - 1) + 0.5, 0.0, static_cast<double>(v.size() - 1)))]); };
    j["min"] = r2(v.front());
    j["p10"] = q(0.1);
    j["median"] = r2(median_of(v));
    j["p90"] = q(0.9);
    j["max"] = r2(v.back());
    return j;
}

// ------------------------------------------------------------------ the hooks

void cuts_after_cutdown(World& w)
{
    const World& cw = w;
    const int s = w.year.season;
    Json& C = rec(w, "cuts");
    C["day"] = w.today;
    // this season's draft picks, by round; and those cut today (the cut-down's own moves)
    Json drafted = Json::object(), cut = Json::object();
    for (const auto& [id, f] : cw.files)
        if (f.draftYear == s && f.draftRound >= 1 && !f.draftedBy.empty()) bump(drafted, std::to_string(f.draftRound));
    std::set<std::string> teamsCutting;
    int recentCut = 0;
    for (const auto& t : cw.log) {
        if (t.day != w.today || (t.kind != "waive" && t.kind != "release") || t.detail.rfind("cut-down", 0) != 0 || !ai_team(cw, t.teamId)) continue;
        const PlayerFile* f = file_of(cw, t.playerId);
        if (!f || f->draftRound < 1) continue;
        if (f->draftYear == s) {
            bump(cut, std::to_string(f->draftRound));
            teamsCutting.insert(t.teamId);
        } else if (f->draftYear >= s - 2 && f->draftRound <= 3 && f->draftedBy == t.teamId) { // #114 point 3: a recent high pick, his own
            ++recentCut;
            odd(C, t.teamId, "cut a recent round-" + std::to_string(f->draftRound) + " pick (" + std::to_string(f->draftYear) + "): " + pname(cw, t.playerId), t.why.empty() ? t.reason : t.why);
        }
    }
    C["drafted"] = drafted;
    C["picksCut"] = cut;
    C["teamsCuttingPicks"] = static_cast<int>(teamsCutting.size());
    C["recentHighPicksCut"] = recentCut;
    // the 53s: shape by group, specialists, undrafted rookies kept; odd shapes
    Json shape = Json::object(), udfa = Json::object(), qbs = Json::object();
    int aiTeams = 0, oneQb = 0, fourQb = 0, twoK = 0;
    for (const auto& tm : cw.L.teams) {
        if (!ai_team(cw, tm.id)) continue;
        ++aiTeams;
        ShapeCount sc;
        int und = 0, off = 0, def = 0;
        for (const Player* p : cw.on_team(tm.id, Status::Roster)) {
            ++sc.groups[p->group];
            if (p->group == "ST") {
                if (p->position == "K") { ++sc.k; sc.kHealthy += !cw.injured(*p); }
                else if (p->position == "P") ++sc.p;
                else if (p->position == "LS") ++sc.ls;
            }
            if (p->group == "QB" || p->group == "RB" || p->group == "FB" || p->group == "WR" || p->group == "TE" || p->group == "OL") ++off;
            else if (p->group != "ST") ++def;
            if (p->yearsPro == 0)
                if (const PlayerFile* f = file_of(cw, p->id); f && f->draftRound == 0) ++und;
        }
        Json g = Json::object();
        for (const auto& [k, n] : sc.groups) g[k] = n;
        g["K"] = sc.k;
        g["P"] = sc.p;
        g["LS"] = sc.ls;
        g["offence"] = off;
        g["defence"] = def;
        shape[tm.id] = g;
        udfa[tm.id] = und;
        qbs[tm.id] = sc.groups["QB"];
        oneQb += sc.groups["QB"] <= 1;
        fourQb += sc.groups["QB"] >= 4;
        twoK += sc.kHealthy >= 2;
        for (const auto& o : shape_odd_moves(sc, cw.policy.minimumByGroup))
            odd(C, tm.id, o, "the cut-down keeps the highest values and holds every group at its minimum; no position ranges yet (#114 point 2)");
    }
    C["shape"] = shape;
    C["udfaKept"] = udfa;
    C["qbs"] = qbs;
    C["aiTeams"] = aiTeams;
    C["teamsOneQb"] = oneQb;
    C["teamsFourQb"] = fourQb;
    C["teamsTwoK"] = twoK;
    // stashes made today, and the claims of stashes counted so far (the waiver day reads the difference)
    int stashes = 0;
    for (const auto& [id, team] : cw.stashes) stashes += ai_team(cw, team);
    C["stashes"] = stashes;
    C["stashClaimedBefore"] = cw.stashClaimed;
}

void cuts_after_waivers(World& w)
{
    const World& cw = w;
    Json& C = rec(w, "cuts");
    if (!C.contains("day")) return; // the league began after this season's cut-down
    const int from = C.at("day").get<int>();
    const auto order = waiver_order(cw);
    std::map<std::string, int> at;
    for (std::size_t i = 0; i < order.size(); ++i) at[order[i]] = static_cast<int>(i);
    Json claims = Json::object();
    int total = 0, topQuarter = 0, topHalf = 0;
    for (const auto& t : cw.log) {
        if (t.day < from || t.kind != "claim" || !ai_team(cw, t.teamId)) continue;
        ++total;
        bump(claims, t.teamId);
        const int i = at.count(t.teamId) ? at.at(t.teamId) : 99;
        topQuarter += i < static_cast<int>(order.size()) / 4;
        topHalf += i < static_cast<int>(order.size()) / 2;
    }
    for (const auto& tm : cw.L.teams)
        if (ai_team(cw, tm.id) && !claims.contains(tm.id)) claims[tm.id] = 0;
    C["claims"] = claims;
    C["claimsTotal"] = total;
    C["claimsTopQuarter"] = topQuarter;
    C["claimsTopHalf"] = topHalf;
    C["stashesLost"] = cw.stashClaimed - C.value("stashClaimedBefore", cw.stashClaimed);
    // practice squads filled with the team's own cuts
    int ps = 0, own = 0;
    for (const auto& tm : cw.L.teams) {
        if (!ai_team(cw, tm.id)) continue;
        for (const Player* p : cw.on_team(tm.id, Status::PracticeSquad)) {
            ++ps;
            if (const PlayerFile* f = file_of(cw, p->id); f && f->lastTeam == tm.id) ++own;
        }
    }
    C["psPlayers"] = ps;
    C["psOwnCuts"] = own;
}

void sense_game_day(World& w, const std::set<std::string>& playing)
{
    const World& cw = w;
    Json& S = rec(w, "sense");
    for (const auto& team : playing) {
        if (!ai_team(cw, team)) continue;
        bump(S, "teamGames");
        // healthy players dressed by group: the 53's healthy, plus elevated practice-squad players
        std::map<std::string, int> healthy, spec;
        auto count = [&](const Player& p) {
            ++healthy[p.group];
            if (p.group == "ST") ++spec[p.position];
        };
        for (const Player* p : cw.on_team(team, Status::Roster))
            if (!cw.injured(*p)) count(*p);
        for (const Player* p : cw.on_team(team, Status::PracticeSquad))
            if (const PlayerFile* f = file_of(cw, p->id); f && f->elevated && !cw.injured(*p)) count(*p);
        std::string shortOf;
        for (const auto& [g, mn] : cw.policy.minimumByGroup) {
            if (g == "ST") continue;
            if (healthy[g] < mn) shortOf += (shortOf.empty() ? "" : ", ") + g + " " + std::to_string(healthy[g]) + " of " + std::to_string(mn);
        }
        for (const char* sp : {"K", "P", "LS"})
            if (spec[sp] < 1) shortOf += (shortOf.empty() ? "" : ", ") + std::string("no healthy ") + sp;
        if (!shortOf.empty()) {
            bump(S, "teamGamesShort");
            odd(S, team, "game day, week " + std::to_string(cw.current_week()) + ": below the group minimum (" + shortOf + ")",
                "elevations and signings did not cover it (roster cover, rulebook roster rules)");
        }
        // starting slots with no healthy player listed (an injured starter's spot not filled this week)
        const auto& chart = cw.teams.at(team).depth.chart;
        for (const char* pk : {"base_off", "base_def"})
            if (auto it = chart.find(pk); it != chart.end())
                for (const auto& [slot, ids] : it->second) {
                    bump(S, "startSlots");
                    bool ok = false;
                    for (const auto& id : ids)
                        if (const Player* p = cw.player(id); p && p->teamId == team && !cw.injured(*p)) { ok = true; break; }
                    if (!ok) bump(S, "startSlotsEmpty");
                }
    }
}

void sense_week1(World& w)
{
    const World& cw = w;
    const int s = w.year.season, cs = cap_season(cw);
    Json& S = rec(w, "sense");
    Json& C = rec(w, "cuts");
    const double cap = static_cast<double>(std::max<Money>(1, league_cap(cw, cs)));
    // area 1: the new free-agent money (the market's signings this league year), signings, cap room at week 1
    std::map<std::string, double> money;
    std::map<std::string, int> signings;
    for (const auto& f : cw.faLog)
        if (f.day >= cw.year.start && ai_team(cw, f.team)) { money[f.team] += static_cast<double>(f.apy); ++signings[f.team]; }
    Json faMoney = Json::object(), faSign = Json::object(), room = Json::object(), dead = Json::object();
    Json overCap = Json::array();
    for (const auto& tm : cw.L.teams) {
        if (!ai_team(cw, tm.id)) continue;
        faMoney[tm.id] = r2(100.0 * money[tm.id] / cap);
        faSign[tm.id] = signings[tm.id];
        const Money lim = cap_limit(cw, tm.id, cs), used = team_cap_used(cw, tm.id, cs);
        room[tm.id] = r2(100.0 * static_cast<double>(lim - used) / cap);
        if (used > lim) overCap.push_back(tm.id);
        dead[tm.id] = lim > 0 ? r2(100.0 * static_cast<double>(cw.teams.at(tm.id).cap.dead_in(cs)) / static_cast<double>(lim)) : 0.0; // area 5
    }
    S["faMoneyPct"] = faMoney;
    S["faSignings"] = faSign;
    S["capRoomPct"] = room;
    S["deadPct"] = dead;
    S["overCap"] = overCap;
    // area 5 odd: over the cap at week 1 two seasons running
    if (auto prev = cw.avStats.find(std::to_string(s - 1)); prev != cw.avStats.end() && prev->contains("sense") && prev->at("sense").contains("overCap"))
        for (const auto& t : overCap)
            for (const auto& u : prev->at("sense").at("overCap"))
                if (t == u) odd(S, t.get<std::string>(), "over the cap at week 1 two seasons running", "cap compliance did not get under (ai_cap_compliance)");
    // the starting QBs; area 1 odd: starter money for a second QB behind a young starter (25 or under)
    std::vector<double> startApy;
    Json qbStart = Json::object();
    for (const auto& tm : cw.L.teams) {
        if (!ai_team(cw, tm.id)) continue;
        const std::string q = qb1(cw, tm.id);
        qbStart[tm.id] = q;
        if (auto c = cw.contracts.find(q); !q.empty() && c != cw.contracts.end()) startApy.push_back(static_cast<double>(c->second.apy()));
    }
    S["qb1"] = qbStart;
    const double starterMoney = median_of(startApy);
    if (starterMoney > 0)
        for (const auto& tm : cw.L.teams) {
            if (!ai_team(cw, tm.id)) continue;
            const Player* q = cw.player(qbStart.value(tm.id, std::string()));
            if (!q || q->age > 25) continue;
            for (const Player* p : cw.on_team(tm.id, Status::Roster)) {
                if (p->group != "QB" || p->id == q->id) continue;
                if (auto c = cw.contracts.find(p->id); c != cw.contracts.end() && static_cast<double>(c->second.apy()) >= starterMoney) {
                    char b[64];
                    std::snprintf(b, sizeof b, " at $%.1fM a year", static_cast<double>(c->second.apy()) / 1e6);
                    odd(S, tm.id, "starter money for a backup QB " + pname(cw, p->id) + b + " behind a young starter " + pname(cw, q->id) + ", " + std::to_string(q->age),
                        c->second.signedDay >= cw.year.start ? "signed this league year (" + c->second.kind + ")" : "an older deal (" + c->second.kind + ")");
                }
            }
        }
    // area 4: rookie QBs picked 1-3 and 4-12 who start week 1
    int top3 = 0, top3Start = 0, mid = 0, midStart = 0;
    for (const auto& r : cw.draftHistory) {
        if (r.year != s || r.number < 1 || r.number > 12) continue;
        const Player* p = cw.player(r.playerId);
        if (!p || p->group != "QB" || p->teamId.empty() || !w.teams.count(p->teamId)) continue;
        const bool starts = qb1(cw, p->teamId) == p->id;
        if (r.number <= 3) { ++top3; top3Start += starts; }
        else { ++mid; midStart += starts; }
    }
    S["rookieQbTop3"] = top3;
    S["rookieQbTop3Start"] = top3Start;
    S["rookieQb4to12"] = mid;
    S["rookieQb4to12Start"] = midStart;
    // area 2 odd: a young (27 or under) top-5 player at his position who left in free agency while his team had the
    // room (its room at week 1 over his new deal's APY)
    for (const auto& c : cw.cfa) {
        if (c.season != s || !ai_team(cw, c.fromTeam)) continue;
        const Player* p = cw.player(c.playerId);
        if (!p || p->age > 27 || rank_at(cw, *p) > 5) continue;
        const double r = room.value(c.fromTeam, 0.0) / 100.0 * cap;
        if (r > static_cast<double>(c.apy))
            odd(S, c.fromTeam, "let a young top-5 " + pos_key(*p) + " walk with the room to keep him: " + pname(cw, c.playerId) + " to " + c.toTeam,
                cw.teams.at(c.fromTeam).expiringDecisions.count(c.playerId) ? "expiring decision: " + cw.teams.at(c.fromTeam).expiringDecisions.at(c.playerId) : "no expiring decision on record");
    }
    // #114: the 53 kept from last season's week 1 (same team)
    Json roster = Json::object();
    int kept = 0, before = 0;
    const Json* prev = nullptr;
    if (auto it = cw.avStats.find(std::to_string(s - 1)); it != cw.avStats.end() && it->contains("cuts") && it->at("cuts").contains("roster53")) prev = &it->at("cuts").at("roster53");
    for (const auto& tm : cw.L.teams) {
        if (!ai_team(cw, tm.id)) continue;
        Json ids = Json::array();
        std::set<std::string> now;
        for (const Player* p : cw.on_team(tm.id, Status::Roster)) { ids.push_back(p->id); now.insert(p->id); }
        roster[tm.id] = ids;
        if (prev && prev->contains(tm.id))
            for (const auto& id : prev->at(tm.id)) { ++before; kept += now.count(id.get<std::string>()) > 0; }
    }
    C["roster53"] = roster;
    if (before > 0) { C["keptFrom"] = before; C["kept"] = kept; }
    // only the latest season's ids are needed
    if (auto it = w.avStats.find(std::to_string(s - 1)); it != w.avStats.end() && it->contains("cuts")) (*it)["cuts"].erase("roster53");
}

void sense_season_end(World& w)
{
    const World& cw = w;
    const int s = w.year.season;
    Json& S = rec(w, "sense");
    Json& C = rec(w, "cuts");
    // the last season end (this league year's moves come after); kept in that season's own "sense" record, since
    // every top-level avStats entry must be a season object (av_soak.cpp reads each one with value())
    int since = -1;
    if (auto prev = cw.avStats.find(std::to_string(s - 1)); prev != cw.avStats.end() && prev->is_object() && prev->contains("sense"))
        since = prev->at("sense").value("seasonEndDay", -1);
    S["seasonEndDay"] = w.today;
    const int opener = cw.year.weekGames.empty() ? cw.year.opener : cw.year.weekGames.front();
    const int lastRegular = cw.year.weekGames.empty() ? cw.today : cw.year.weekGames.back();
    std::map<std::string, int> pickNo;
    for (const auto& r : cw.draftHistory) pickNo[r.playerId] = r.number;

    // #114 in season: players used, elevations, IR placements
    Json used = Json::object(), elev = Json::object(), ir = Json::object();
    {
        std::map<std::string, std::set<std::string>> by;
        for (const auto& [id, f] : cw.files)
            for (const auto& l : f.seasons)
                if (l.season == s && l.gamesActive > 0 && ai_team(cw, l.teamId)) by[l.teamId].insert(id);
        for (const auto& tm : cw.L.teams)
            if (ai_team(cw, tm.id)) { used[tm.id] = static_cast<int>(by[tm.id].size()); elev[tm.id] = 0; ir[tm.id] = 0; }
        for (const auto& t : cw.log) {
            if (t.day <= since || t.day < opener || !ai_team(cw, t.teamId)) continue;
            if (t.kind == "elevate") elev[t.teamId] = elev[t.teamId].get<int>() + 1;
            else if (t.kind == "reserve_injured_reserve") ir[t.teamId] = ir[t.teamId].get<int>() + 1;
        }
    }
    C["playersUsed"] = used;
    C["elevations"] = elev;
    C["irPlacements"] = ir;

    // area 2: tags, fifth-year options (by pick band; running backs apart), extensions of own draft picks by year
    int tags = 0;
    Json opt = Json::object();
    std::vector<double> extYears;
    int extQb3 = 0, extQb = 0;
    for (const auto& t : cw.log) {
        if (t.day <= since || !ai_team(cw, t.teamId)) continue;
        if (t.kind.rfind("tag_", 0) == 0 && t.detail.rfind("$", 0) == 0) ++tags;
        if (t.kind == "fifth_year_option") {
            const bool yes = t.detail.rfind("exercised", 0) == 0;
            const int n = pickNo.count(t.playerId) ? pickNo.at(t.playerId) : 0;
            const Player* p = cw.player(t.playerId);
            const std::string band = n >= 1 && n <= 10 ? "1-10" : n <= 25 ? "11-25" : "26-32";
            for (const std::string& k : {std::string("all"), band, std::string(p && p->group == "RB" ? "RB" : "")}) {
                if (k.empty()) continue;
                bump(opt, k + ":n");
                if (yes) bump(opt, k + ":yes");
            }
        }
        if (t.kind == "extension" || t.kind == "core_extension" || t.kind == "room_extension" || t.kind == "tag_extension") {
            const PlayerFile* f = file_of(cw, t.playerId);
            const Player* p = cw.player(t.playerId);
            if (!f || !p || f->draftedBy != t.teamId || f->draftYear <= 0) continue;
            const int yrs = std::max(0, s - f->draftYear); // full seasons played by this league year
            extYears.push_back(yrs);
            if (p->group == "QB") { ++extQb; extQb3 += yrs == 3; }
        }
    }
    S["tags"] = tags;
    S["fifthYear"] = opt;
    Json ey = Json::object();
    for (double y : extYears) bump(ey, y <= 2 ? "2-" : y == 3 ? "3" : "4+");
    S["ownPickExtensionsByYear"] = ey;
    S["ownPickQbExtensions"] = extQb;
    S["ownPickQbExtensionsYear3"] = extQb3;

    // area 3 and 6: in-season player trades, the sides' records on the day; odd: a .600+ team selling a starter for
    // picks alone, a .300-or-worse team buying a veteran
    std::vector<double> sellers, buyers;
    int inSeason = 0;
    for (const auto& tr : cw.trades) {
        if (tr.day <= since || tr.day < opener || tr.day > cw.year.tradeDeadline || tr.kind == "picks") continue;
        ++inSeason;
        struct Side { const std::string* team; const std::vector<std::string>* gave; const std::vector<std::string>* got; const std::vector<std::string>* gotPicks; };
        for (const Side& sd : {Side{&tr.from, &tr.fromPlayers, &tr.toPlayers, &tr.toPicks}, Side{&tr.to, &tr.toPlayers, &tr.fromPlayers, &tr.fromPicks}}) {
            if (!ai_team(cw, *sd.team)) continue;
            const Rec r = record_before(cw, *sd.team, tr.day);
            const bool sells = !sd.gave->empty() && sd.got->empty();
            const bool buys = !sd.got->empty() && sd.gave->empty();
            if (sells) sellers.push_back(r.pct());
            if (buys) buyers.push_back(r.pct());
            const std::string recStr = std::to_string(r.w) + "-" + std::to_string(r.l) + (r.t ? "-" + std::to_string(r.t) : "");
            std::string why = "trade (" + tr.kind + "); direction " + (sd.team == &tr.from ? tr.fromDirection : tr.toDirection);
            if (sells && r.games() >= 4 && r.pct() >= 0.6)
                for (const auto& id : *sd.gave) {
                    const PlayerFile* f = file_of(cw, id);
                    const SeasonLine* l = nullptr;
                    if (f)
                        for (const auto& x : f->seasons)
                            if (x.season == s && x.teamId == *sd.team) l = &x;
                    if (l && l->gamesStarted * 2 >= r.games())
                        odd(S, *sd.team, "a " + recStr + " team traded a starter " + pname(cw, id) + " for picks alone", why);
                }
            if (buys && r.games() >= 6 && r.pct() <= 0.3)
                for (const auto& id : *sd.got)
                    if (const Player* p = cw.player(id); p && p->age >= 28)
                        odd(S, *sd.team, "a " + recStr + " team bought a veteran " + pname(cw, id) + ", " + std::to_string(p->age) + ", for picks", why);
        }
    }
    S["inSeasonTrades"] = inSeason;
    S["sellerPct"] = sellers.empty() ? -1.0 : r2(median_of(sellers));
    S["buyerPct"] = buyers.empty() ? -1.0 : r2(median_of(buyers));
    {
        int s3 = 0, b6 = 0;
        for (double x : sellers) s3 += x <= 0.3 + 1e-9;
        for (double x : buyers) b6 += x >= 0.6 - 1e-9;
        S["sellers"] = static_cast<int>(sellers.size());
        S["sellersAt300"] = s3;
        S["buyers"] = static_cast<int>(buyers.size());
        S["buyersAt600"] = b6;
    }

    // area 4: week-1 QBs benched for play (healthy, still on the team, no longer the starter at the season's end)
    if (S.contains("qb1"))
        for (auto it = S.at("qb1").begin(); it != S.at("qb1").end(); ++it) {
            const std::string team = it.key(), id = it.value().get<std::string>();
            const Player* p = cw.player(id);
            if (!p || p->teamId != team || p->status != Status::Roster || cw.injured(*p)) continue;
            if (qb1(cw, team) != id) bump(S, "qbBenched");
        }
    // area 4 odd: a clearly better (5+ overall) healthy player at the same position who started no game all season
    // while on the team the whole season
    for (const auto& tm : cw.L.teams) {
        if (!ai_team(cw, tm.id)) continue;
        std::map<std::string, int> starterOvr; // position -> the lowest starter's overall there (started half the games)
        const int teamGames = record_before(cw, tm.id, lastRegular + 1).games();
        for (const Player* p : cw.on_team(tm.id, Status::Roster)) {
            const PlayerFile* f = file_of(cw, p->id);
            if (!f) continue;
            for (const auto& l : f->seasons)
                if (l.season == s && l.teamId == tm.id && teamGames > 0 && l.gamesStarted * 2 >= teamGames) {
                    auto [x, fresh] = starterOvr.emplace(p->position, p->overall);
                    if (!fresh) x->second = std::min(x->second, p->overall);
                }
        }
        for (const Player* p : cw.on_team(tm.id, Status::Roster)) {
            if (cw.injured(*p) || p->group == "ST") continue;
            const PlayerFile* f = file_of(cw, p->id);
            if (!f || f->tradedInDay >= opener) continue;
            const SeasonLine* l = nullptr;
            for (const auto& x : f->seasons)
                if (x.season == s && x.teamId == tm.id) l = &x;
            if (!l || l->gamesStarted > 0) continue;
            if (auto it = starterOvr.find(p->position); it != starterOvr.end() && p->overall >= it->second + 5 && p->yearsPro > 0) {
                bump(S, "betterSat");
                odd(S, tm.id, "a clearly better healthy " + p->position + " sat all season: " + pname(cw, p->id) + ", " + std::to_string(p->overall) + " vs a " + std::to_string(it->second) + " starter",
                    f->injuryGames > 0 || !f->injuryPart.empty() ? "hurt for part of it" : "the depth chart's own grade (staff noise, development, fit)");
            }
        }
    }

    // area 6: new playoff teams, worst-to-first divisions
    const SeasonResult* now = season_result(cw, s);
    const SeasonResult* was = season_result(cw, s - 1);
    if (now && was) {
        std::set<std::string> prevSeeds;
        for (const auto& r : was->standings.teams) if (r.seed > 0) prevSeeds.insert(r.teamId);
        int fresh = 0;
        for (const auto& r : now->standings.teams) fresh += r.seed > 0 && !prevSeeds.count(r.teamId);
        S["newPlayoffTeams"] = fresh;
        std::map<std::string, std::string> div;
        std::map<std::string, int> a, b;
        for (const auto& tm : cw.L.teams) div[tm.id] = tm.divisionId;
        for (const auto& r : was->standings.teams) a[r.teamId] = r.divRank;
        for (const auto& r : now->standings.teams) b[r.teamId] = r.divRank;
        S["worstToFirst"] = worst_to_first(div, a, b);
    }

    // area 8: head coach and GM firings (tenure, one-and-done, in season), new head coaches' backgrounds,
    // coordinator hires; odd: firing a coach after a winning season
    std::vector<double> tenure;
    int hcFired = 0, gmFired = 0, inSeason8 = 0, coordHires = 0;
    Json bg = Json::object();
    for (const auto& t : cw.log) {
        if (t.day <= since || !ai_team(cw, t.teamId)) continue;
        const bool hc = t.kind == "hc_fired" || (t.kind == "staff_fired" && t.detail.rfind("Head coach:", 0) == 0);
        if (t.kind == "gm_fired") ++gmFired;
        if (t.kind == "staff_hired" && (t.detail.rfind("Offensive coordinator (", 0) == 0 || t.detail.rfind("Defensive coordinator (", 0) == 0)) ++coordHires;
        if (t.kind == "staff_hired" && t.detail.rfind("Head coach (", 0) == 0)
            for (const auto& st : cw.st.staff)
                if (st.id == t.playerId) { bump(bg, hire_background(st.career)); break; }
        if (!hc) continue;
        ++hcFired;
        inSeason8 += t.day >= opener && t.day <= lastRegular;
        // his tenure: the fired man's head-coach job at this club (by id, else the last one that ended this year)
        int from = -1;
        for (const auto& st : cw.st.staff) {
            if (!t.playerId.empty() && st.id != t.playerId) continue;
            for (const auto& j : st.career)
                if (j.team == t.teamId && j.role == "Head coach" && (!t.playerId.empty() || (j.to >= s && j.to <= s + 1 && !(st.teamId == t.teamId && st.role == "Head coach"))))
                    from = std::max(from, j.from);
        }
        // seasons coached: an offseason firing (before this season's opener) ends after last season
        if (from > 0) tenure.push_back(std::max(1, (t.day < opener ? s - 1 : s) - from + 1));
        // the record he was fired on: this season's, or last season's for an offseason firing
        Rec r;
        if (t.day >= opener) r = record_before(cw, t.teamId, t.day + 1);
        else if (was)
            for (const auto& x : was->standings.teams)
                if (x.teamId == t.teamId) { r.w = x.w; r.l = x.l; r.t = x.t; }
        if (r.w > r.l)
            odd(S, t.teamId, "fired the head coach after a winning record (" + std::to_string(r.w) + "-" + std::to_string(r.l) + ")",
                t.detail.empty() ? t.why : t.detail);
    }
    S["hcFired"] = hcFired;
    S["gmFired"] = gmFired;
    S["hcFiredInSeason"] = inSeason8;
    S["coordHires"] = coordHires;
    Json tj = Json::array();
    for (double x : tenure) tj.push_back(x);
    S["hcFiredTenure"] = tj;
    S["hcHireBackground"] = bg;
}

// ------------------------------------------------------------------ the reports

Json cuts_report(const World& w)
{
    const auto P = parts(w, "cuts");
    std::vector<SoakCheck> rows;
    Json out;
    int seasons = 0;
    for (const auto& [s, j] : P) seasons += j->contains("shape");
    out["seasons"] = seasons;
    if (seasons == 0) { out["rows"] = Json::array(); out["odd"] = Json::array(); return out; }
    // roster shape: league means per group, and each team's (spread)
    std::map<std::string, std::vector<double>> byGroup;
    std::map<std::string, std::map<std::string, std::vector<double>>> teamGroup;
    for (const auto& [s, j] : P)
        if (j->contains("shape"))
            for (auto it = j->at("shape").begin(); it != j->at("shape").end(); ++it)
                for (auto g = it.value().begin(); g != it.value().end(); ++g) {
                    byGroup[g.key()].push_back(g.value().get<double>());
                    teamGroup[g.key()][it.key()].push_back(g.value().get<double>());
                }
    Json shape = Json::object();
    for (const auto& [g, v] : byGroup) {
        std::vector<double> tm;
        for (const auto& [t, x] : teamGroup[g]) tm.push_back(mean_of(x));
        Json e = team_spread(tm);
        e["mean"] = r2(mean_of(v));
        shape[g] = e;
    }
    out["shape"] = shape;
    auto gm = [&](const char* g) { return byGroup.count(g) ? mean_of(byGroup.at(g)) : -1.0; };
    add_row(rows, "cuts", "#114 QBs on the 53 at the cut-down (league mean; about 2.4)", gm("QB"), 2.2, 2.6, 1.8, 3.2);
    add_row(rows, "cuts", "#114 Teams with 1 QB at the cut-down, a season (none)", per_season(P, "teamsOneQb", "shape"), 0, 0, -1e18, 1);
    add_row(rows, "cuts", "#114 Teams with 4+ QBs at the cut-down, a season (about 1)", per_season(P, "teamsFourQb", "shape"), 0, 2, -1e18, 5);
    add_row(rows, "cuts", "#114 Teams with two healthy kickers at the cut-down, a season (none)", per_season(P, "teamsTwoK", "shape"), 0, 0, -1e18, 2);
    add_row(rows, "cuts", "#114 OL on the 53 (league mean; about 9)", gm("OL"), 8.5, 9.5, 8, 11);
    add_row(rows, "cuts", "#114 WR on the 53 (league mean; about 6)", gm("WR"), 5.5, 6.5, 5, 8);
    add_row(rows, "cuts", "#114 Offence on the 53 (league mean; about 25)", gm("offence"), 24, 26, 22, 28);
    add_row(rows, "cuts", "#114 Defence on the 53 (league mean; about 25)", gm("defence"), 24, 26, 22, 28);
    // draft picks cut at final cuts by round
    std::map<int, double> drafted, cut;
    for (const auto& [s, j] : P) {
        if (!j->contains("picksCut")) continue;
        for (auto it = j->at("drafted").begin(); it != j->at("drafted").end(); ++it) drafted[std::stoi(it.key())] += it.value().get<double>();
        for (auto it = j->at("picksCut").begin(); it != j->at("picksCut").end(); ++it) cut[std::stoi(it.key())] += it.value().get<double>();
    }
    Json byRound = Json::object();
    for (const auto& [r, n] : drafted) byRound[std::to_string(r)] = {{"drafted", n}, {"cut", cut[r]}, {"cutPct", r2(pct(cut[r], n))}};
    out["picksCutByRound"] = byRound;
    double early = 0, earlyN = 0;
    for (int r = 1; r <= 4; ++r) { early += cut[r]; earlyN += drafted[r]; }
    add_row(rows, "cuts", "#114 Picks cut at the cut-down, rounds 1-4 (%; almost never)", pct(early, earlyN), 0, 2, -1e18, 6);
    add_row(rows, "cuts", "#114 Picks cut at the cut-down, round 6 (%; about 15)", pct(cut[6], drafted[6]), 10, 20, 3, 35);
    add_row(rows, "cuts", "#114 Picks cut at the cut-down, round 7 (%; about 25)", pct(cut[7], drafted[7]), 18, 32, 8, 50);
    double allCut = 0;
    for (const auto& [r, n] : cut) allCut += n;
    add_row(rows, "cuts", "#114 Picks cut at the cut-down a season (15-25)", allCut / seasons, 15, 25, 5, 45);
    {
        const double ai = per_season(P, "aiTeams", "shape");
        add_row(rows, "cuts", "#114 Teams cutting none of their picks (%; over half)", ai > 0 ? 100.0 * (1.0 - per_season(P, "teamsCuttingPicks", "shape") / ai) : -1.0, 50, 100, 25, 100);
    }
    add_row(rows, "cuts", "#114 Recent round 1-3 picks (last two drafts) cut at the cut-down, a season (about 3-6)", per_season(P, "recentHighPicksCut", "shape"), 3, 6, 0, 15);
    add_row(rows, "cuts", "#114 Undrafted rookies on the 53 per team (1.5-2)", mean_of(team_seasons(P, "udfaKept")), 1.5, 2, 0.5, 4);
    // claims, stashes, practice squads
    add_row(rows, "cuts", "#114 Claims at the cut-down, a season (25-35)", per_season(P, "claimsTotal", "claims"), 25, 35, 8, 70);
    add_row(rows, "cuts", "#114 Cut-down claims by the top quarter of the waiver order (%; most at the top)", pct(sum_of(P, "claimsTopQuarter"), sum_of(P, "claimsTotal")), 40, 100, 20, 100);
    {
        Json cs = team_spread(team_means(P, "claims"));
        out["claimsPerTeam"] = cs;
        if (cs.contains("max")) add_row(rows, "cuts", "#114 Most cut-down claims by one team, mean over seasons (top of the order about 3-6)", cs.at("max").get<double>(), 3, 6, 1, 12);
    }
    add_row(rows, "cuts", "#114 Stashes lost to claims at the cut-down (% of stashes)", pct(sum_of(P, "stashesLost"), sum_of(P, "stashes")), 0, 30, -1e18, 60);
    add_row(rows, "cuts", "#114 Practice squads filled with own cuts (%; 70-85)", pct(sum_of(P, "psOwnCuts"), sum_of(P, "psPlayers")), 70, 85, 40, 100);
    // in season and the next year
    add_row(rows, "cuts", "#114 Players used per team a season (60-75)", mean_of(team_seasons(P, "playersUsed")), 60, 75, 50, 90);
    out["playersUsedPerTeam"] = team_spread(team_means(P, "playersUsed"));
    out["elevationsPerTeam"] = team_spread(team_means(P, "elevations"));
    out["irPerTeam"] = team_spread(team_means(P, "irPlacements"));
    add_row(rows, "cuts", "#114 Elevations per team a season (measured; #81's ranges)", mean_of(team_seasons(P, "elevations")), 0, 1e18);
    add_row(rows, "cuts", "#114 IR placements per team a season (measured; #81's ranges)", mean_of(team_seasons(P, "irPlacements")), 0, 1e18);
    add_row(rows, "cuts", "#114 Week-1 53 kept into next year's week-1 53, same team (%; about 70)", pct(sum_of(P, "kept"), sum_of(P, "keptFrom")), 62, 78, 45, 90);
    // the odd-moves list (its length a season)
    Json o = odd_list(P);
    out["odd"] = o;
    add_row(rows, "cuts", "#114 Odd moves a season (short; every entry with its reason)", static_cast<double>(o.size()) / seasons, 0, 15, -1e18, 60);
    Json r = Json::array();
    for (const auto& c : rows) r.push_back({{"group", c.group}, {"check", c.check}, {"target", c.target}, {"value", c.value}, {"verdict", c.verdict}});
    out["rows"] = r;
    return out;
}

Json sense_report(const World& w)
{
    const auto P = parts(w, "sense");
    std::vector<SoakCheck> rows;
    Json out;
    int seasons = 0, ends = 0;
    for (const auto& [s, j] : P) { seasons += j->contains("faMoneyPct"); ends += j->contains("hcFired"); }
    out["seasons"] = seasons;
    out["seasonEnds"] = ends;
    if (seasons == 0 && ends == 0) { out["rows"] = Json::array(); out["odd"] = Json::array(); return out; }
    // area 1 free agency
    {
        const auto money = team_seasons(P, "faMoneyPct"), sign = team_seasons(P, "faSignings"), room = team_seasons(P, "capRoomPct");
        add_row(rows, "sense", "#115 1 New free-agent money per team, % of the cap (about 19; most 15-26)", median_of(money), 15, 26, 5, 40);
        add_row(rows, "sense", "#115 1 Free-agent signings per team (median 13; 10-24)", median_of(sign), 10, 24, 4, 40);
        add_row(rows, "sense", "#115 1 Cap room at week 1 per team, % of the cap (median; about 6-9)", median_of(room), 6, 9, 1, 20);
        int under2 = 0;
        for (double x : room) under2 += x < 2.0;
        add_row(rows, "sense", "#115 1 Teams with room under 2 % at week 1, a season (3-4)", seasons ? static_cast<double>(under2) / seasons : -1.0, 3, 4, 0, 12);
        double over = 0;
        for (const auto& [s, j] : P) over += j->contains("overCap") ? static_cast<double>(j->at("overCap").size()) : 0.0;
        add_row(rows, "sense", "#115 1 Teams over the cap at week 1, a season (none)", seasons ? over / seasons : -1.0, 0, 0, -1e18, 0.5);
        out["faMoneyPct"] = team_spread(team_means(P, "faMoneyPct"));
        out["faSignings"] = team_spread(team_means(P, "faSignings"));
        out["capRoomPct"] = team_spread(team_means(P, "capRoomPct"));
    }
    // area 2 re-signings, tags, extensions
    {
        add_row(rows, "sense", "#115 2 Franchise and transition tags a year (2-9)", per_season(P, "tags", "hcFired"), 2, 9, 0, 16);
        Json opt = Json::object();
        for (const auto& [s, j] : P)
            if (j->contains("fifthYear"))
                for (auto it = j->at("fifthYear").begin(); it != j->at("fifthYear").end(); ++it) bump(opt, it.key(), it.value().get<double>());
        auto rate = [&](const std::string& k) { return pct(opt.value(k + ":yes", 0.0), opt.value(k + ":n", 0.0)); };
        out["fifthYear"] = opt;
        if (opt.value("all:n", 0.0) > 0) add_row(rows, "sense", "#115 2 Fifth-year options exercised (%; about 57)", rate("all"), 47, 67, 25, 90);
        if (opt.value("1-10:n", 0.0) > 0) add_row(rows, "sense", "#115 2 Fifth-year options exercised, picks 1-10 (%; about 75)", rate("1-10"), 62, 88, 35, 100);
        if (opt.value("26-32:n", 0.0) > 0) add_row(rows, "sense", "#115 2 Fifth-year options exercised, picks 26-32 (%; about 25)", rate("26-32"), 12, 38, 0, 65);
        if (opt.value("RB:n", 0.0) > 0) add_row(rows, "sense", "#115 2 Fifth-year options exercised, running backs (%; the lowest)", rate("RB"), 0, rate("all") >= 0 ? rate("all") : 100);
        Json ey = Json::object();
        for (const auto& [s, j] : P)
            if (j->contains("ownPickExtensionsByYear"))
                for (auto it = j->at("ownPickExtensionsByYear").begin(); it != j->at("ownPickExtensionsByYear").end(); ++it) bump(ey, it.key(), it.value().get<double>());
        out["ownPickExtensionsByYear"] = ey;
        const double eAll = ey.value("2-", 0.0) + ey.value("3", 0.0) + ey.value("4+", 0.0);
        if (eAll > 0) add_row(rows, "sense", "#115 2 Own draft picks extended after year 3 (% of own-pick extensions; the usual time)", pct(ey.value("3", 0.0), eAll), 35, 70, 10, 100);
        if (sum_of(P, "ownPickQbExtensions") > 0)
            add_row(rows, "sense", "#115 2 Own drafted QBs extended after year 3 (%; QBs mostly then)", pct(sum_of(P, "ownPickQbExtensionsYear3"), sum_of(P, "ownPickQbExtensions")), 50, 100, 20, 100);
    }
    // area 3 trades
    {
        add_row(rows, "sense", "#115 3 In-season player trades a year (about 25)", per_season(P, "inSeasonTrades", "hcFired"), 18, 32, 5, 60);
        std::vector<double> sp, bp;
        for (const auto& [s, j] : P) {
            if (j->value("sellerPct", -1.0) >= 0) sp.push_back(j->value("sellerPct", -1.0));
            if (j->value("buyerPct", -1.0) >= 0) bp.push_back(j->value("buyerPct", -1.0));
        }
        if (sum_of(P, "sellers") > 0) add_row(rows, "sense", "#115 3 In-season sellers at .300 or worse (%; mostly)", pct(sum_of(P, "sellersAt300"), sum_of(P, "sellers")), 50, 100, 20, 100);
        if (sum_of(P, "buyers") > 0) add_row(rows, "sense", "#115 3 In-season buyers at .600 or better (%; mostly)", pct(sum_of(P, "buyersAt600"), sum_of(P, "buyers")), 50, 100, 20, 100);
        out["sellerPctMedian"] = r2(median_of(sp));
        out["buyerPctMedian"] = r2(median_of(bp));
    }
    // area 4 depth charts
    {
        if (sum_of(P, "rookieQbTop3") > 0)
            add_row(rows, "sense", "#115 4 Rookie QBs picked 1-3 starting week 1 (%; about 70)", pct(sum_of(P, "rookieQbTop3Start"), sum_of(P, "rookieQbTop3")), 55, 85, 25, 100);
        if (sum_of(P, "rookieQb4to12") > 0)
            add_row(rows, "sense", "#115 4 Rookie QBs picked 4-12 starting week 1 (%; about 17)", pct(sum_of(P, "rookieQb4to12Start"), sum_of(P, "rookieQb4to12")), 5, 30, 0, 60);
        add_row(rows, "sense", "#115 4 Week-1 QBs benched for play a season (healthy, still there; 5-7)", per_season(P, "qbBenched", "hcFired"), 5, 7, 1, 14);
        add_row(rows, "sense", "#115 4 Clearly better healthy players who sat all season, a season (rare; each with a reason)", per_season(P, "betterSat", "hcFired"), 0, 5, -1e18, 20);
    }
    // area 5 cap health
    {
        const auto dead = team_seasons(P, "deadPct");
        add_row(rows, "sense", "#115 5 Dead money per team at week 1, % of the cap (median; about 15)", median_of(dead), 10, 20, 3, 35);
        int over25 = 0;
        for (double x : dead) over25 += x > 25.0;
        add_row(rows, "sense", "#115 5 Teams above 25 % dead money at week 1, a season (6-9)", seasons ? static_cast<double>(over25) / seasons : -1.0, 6, 9, 1, 18);
        // styles: each team's mean dead share, highest over lowest (about 3x apart), and how stable a team's is (the
        // season-to-season correlation of a team's dead share)
        const auto tm = team_means(P, "deadPct");
        Json sp = team_spread(tm);
        out["deadPct"] = sp;
        if (sp.contains("p10") && sp.at("p10").get<double>() > 0)
            add_row(rows, "sense", "#115 5 Cap styles differ: 90th over 10th percentile team's mean dead share (about 3x)", sp.at("p90").get<double>() / sp.at("p10").get<double>(), 2, 4.5, 1.2, 10);
        std::vector<std::pair<double, double>> pairs;
        for (std::size_t i = 1; i < P.size(); ++i) {
            const Json* a = P[i - 1].second;
            const Json* b = P[i].second;
            if (P[i].first != P[i - 1].first + 1 || !a->contains("deadPct") || !b->contains("deadPct")) continue;
            for (auto it = b->at("deadPct").begin(); it != b->at("deadPct").end(); ++it)
                if (a->at("deadPct").contains(it.key())) pairs.push_back({a->at("deadPct").at(it.key()).get<double>(), it.value().get<double>()});
        }
        if (pairs.size() >= 10) {
            double mx = 0, my = 0;
            for (const auto& [x, y] : pairs) { mx += x; my += y; }
            mx /= pairs.size();
            my /= pairs.size();
            double sxy = 0, sxx = 0, syy = 0;
            for (const auto& [x, y] : pairs) { sxy += (x - mx) * (y - my); sxx += (x - mx) * (x - mx); syy += (y - my) * (y - my); }
            add_row(rows, "sense", "#115 5 Cap styles stable: a team's dead share season to season (r)", sxx > 0 && syy > 0 ? sxy / std::sqrt(sxx * syy) : 0.0, 0.3, 0.9, 0, 1);
        }
    }
    // area 6 direction
    {
        std::vector<double> fresh, w2f;
        for (const auto& [s, j] : P) {
            if (j->contains("newPlayoffTeams")) fresh.push_back(j->at("newPlayoffTeams").get<double>());
            if (j->contains("worstToFirst")) w2f.push_back(j->at("worstToFirst").get<double>());
        }
        if (!fresh.empty()) add_row(rows, "sense", "#115 6 New playoff teams a season (4+)", mean_of(fresh), 4, 8, 2, 11);
        if (!w2f.empty()) add_row(rows, "sense", "#115 6 Worst-to-first divisions a season (about 1; #20 R3 0.5-1.5)", mean_of(w2f), 0.5, 1.5, 0, 3);
    }
    // area 7 in-season replacements
    {
        add_row(rows, "sense", "#115 7 Team game days with a group below its minimum (%; almost never)", pct(sum_of(P, "teamGamesShort"), sum_of(P, "teamGames")), 0, 1, -1e18, 5);
        add_row(rows, "sense", "#115 7 Base starting slots with no healthy player listed on game day (%; filled the same week)", pct(sum_of(P, "startSlotsEmpty"), sum_of(P, "startSlots")), 0, 0.5, -1e18, 3);
    }
    // area 8 staff
    {
        add_row(rows, "sense", "#115 8 Head coach firings a season (about 6; 4-8)", per_season(P, "hcFired", "hcFired"), 4, 8, 1, 14);
        add_row(rows, "sense", "#115 8 GM firings a season (about 4)", per_season(P, "gmFired", "hcFired"), 2, 6, 0, 12);
        add_row(rows, "sense", "#115 8 In-season head coach firings a season (interims; 2-3)", per_season(P, "hcFiredInSeason", "hcFired"), 2, 3, 0, 8);
        std::vector<double> ten;
        for (const auto& [s, j] : P)
            if (j->contains("hcFiredTenure"))
                for (const auto& x : j->at("hcFiredTenure")) ten.push_back(x.get<double>());
        if (!ten.empty()) {
            int two = 0, one = 0;
            for (double x : ten) { two += x <= 2; one += x <= 1; }
            add_row(rows, "sense", "#115 8 Fired head coaches within two seasons (%; about 25)", pct(two, static_cast<double>(ten.size())), 15, 35, 3, 60);
            add_row(rows, "sense", "#115 8 One-and-done head coaches a season (about 1)", ends ? static_cast<double>(one) / ends : -1.0, 0.5, 1.5, 0, 4);
        }
        Json bg = Json::object();
        for (const auto& [s, j] : P)
            if (j->contains("hcHireBackground"))
                for (auto it = j->at("hcHireBackground").begin(); it != j->at("hcHireBackground").end(); ++it) bump(bg, it.key(), it.value().get<double>());
        out["hcHireBackground"] = bg;
        double hires = 0;
        for (auto it = bg.begin(); it != bg.end(); ++it) hires += it.value().get<double>();
        if (hires > 0)
            for (const char* k : {"head coach", "offensive coordinator", "defensive coordinator"})
                add_row(rows, "sense", std::string("#115 8 New head coaches who were a former ") + k + " (%; about a third)", pct(bg.value(k, 0.0), hires), 20, 45, 5, 70);
        if (w.L.team_count() > 0)
            add_row(rows, "sense", "#115 8 Coordinator (offence and defence) jobs changing hands a year (%; about half)",
                    pct(per_season(P, "coordHires", "hcFired"), 2.0 * w.L.team_count()), 35, 65, 10, 90);
    }
    Json o = odd_list(P);
    out["odd"] = o;
    add_row(rows, "sense", "#115 Odd moves a season, areas 1-8 (short; every entry with its reason)", static_cast<double>(o.size()) / std::max(1, std::max(seasons, ends)), 0, 15, -1e18, 60);
    Json r = Json::array();
    for (const auto& c : rows) r.push_back({{"group", c.group}, {"check", c.check}, {"target", c.target}, {"value", c.value}, {"verdict", c.verdict}});
    out["rows"] = r;
    return out;
}

void append_cuts_sense_rows(const World& w, std::vector<SoakCheck>& out)
{
    for (const Json& R : {cuts_report(w), sense_report(w)})
        for (const auto& r : R.at("rows")) {
            SoakCheck c;
            c.group = r.at("group").get<std::string>();
            c.check = r.at("check").get<std::string>();
            c.target = r.at("target").get<std::string>();
            c.value = r.at("value").get<double>();
            c.verdict = r.at("verdict").get<std::string>();
            out.push_back(c);
        }
}

} // namespace fmgmt
