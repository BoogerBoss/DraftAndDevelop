#include "footballmgmt/odds.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>

#include "footballmgmt/health.h"
#include "footballmgmt/news.h"

namespace fmgmt {

namespace {

const Json& OD(const World& w) { return w.dir.cached("odds/odds.json"); }

double phi(double z) { return 0.5 * std::erfc(-z / std::sqrt(2.0)); }

std::string key_of(int season, const std::string& gameId) { return std::to_string(season) + "/" + gameId; }

std::string nick(const World& w, const std::string& id) { return w.L.team(id).name; }

std::string num_text(double x)
{
    char b[32];
    if (std::fabs(x - std::round(x)) < 1e-9) std::snprintf(b, sizeof b, "%.0f", x);
    else std::snprintf(b, sizeof b, "%.1f", x);
    return b;
}

std::string ml_text(int ml) { return ml > 0 ? "+" + std::to_string(ml) : std::to_string(ml); }

// "Skyline -3.5" (the favourite and his number), "pick'em" at 0
std::string spread_text(const World& w, const std::string& home, const std::string& away, double homeSpread)
{
    if (std::fabs(homeSpread) < 1e-9) return "pick'em";
    return homeSpread < 0 ? nick(w, home) + " -" + num_text(-homeSpread) : nick(w, away) + " -" + num_text(homeSpread);
}

int round_to(double v, int step) { return static_cast<int>(std::lround(v / step)) * step; }

// American odds for a chance that already carries the book's margin
int american(double implied)
{
    implied = std::clamp(implied, 0.0005, 0.995);
    if (implied >= 0.5) {
        const double v = 100.0 * implied / (1.0 - implied);
        return -std::max(100, round_to(v, v < 1000 ? 5 : 50));
    }
    const double v = 100.0 * (1.0 - implied) / implied;
    return std::max(100, round_to(v, v < 1000 ? 5 : v < 10000 ? 50 : 500));
}

int team_games(const World& w, const std::string& team)
{
    int n = 0;
    for (const auto& g : w.season.results) n += g.home == team || g.away == team;
    return n;
}

bool played_in_week(const World& w, const std::string& team, int week)
{
    for (const auto& g : w.season.schedule.games)
        if (g.week == week && (g.home == team || g.away == team)) return true;
    return false;
}

double league_mean_points(const World& w)
{
    auto mean_of = [](const std::vector<GameResult>& rs) {
        double s = 0;
        for (const auto& g : rs) s += 0.5 * (g.homeScore + g.awayScore);
        return rs.empty() ? 0.0 : s / static_cast<double>(rs.size());
    };
    if (w.season.results.size() >= w.L.teams.size()) return mean_of(w.season.results); // two weeks' worth
    if (!w.history.empty() && !w.history.back().results.empty()) return mean_of(w.history.back().results);
    return OD(w).at("line").value("leagueMeanPoints", 22.0);
}

// the public roster view: the top N public profiles on the roster (as the media's power rankings, #10 section 7)
std::map<std::string, double> roster_view(const World& w)
{
    const int top = OD(w).at("rating").value("rosterTop", 24);
    std::map<std::string, double> out;
    for (const auto& t : w.L.teams) {
        std::vector<double> v;
        for (const Player* p : w.on_team(t.id, Status::Roster)) v.push_back(public_profile(w, *p));
        std::sort(v.rbegin(), v.rend());
        double s = 0;
        for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < top; ++i) s += v[i];
        out[t.id] = s;
    }
    return out;
}

// the book's rating carried into a new season: last season's kept in part, the public roster view, a first read from
// last season's point differential when the book has no rating yet
void carry_rating(World& w)
{
    OddsState& O = w.odds;
    if (O.ratingSeason == w.year.season) return;
    const Json& R = OD(w).at("rating");
    const auto roster = roster_view(w);
    double mean = 0;
    for (const auto& [t, v] : roster) mean += v / static_cast<double>(std::max<std::size_t>(1, roster.size()));
    const bool have = !O.off.empty();
    std::map<std::string, double> lastPd;
    if (!have && !w.history.empty()) {
        std::map<std::string, int> games;
        for (const auto& g : w.history.back().results) {
            lastPd[g.home] += g.homeScore - g.awayScore;
            lastPd[g.away] += g.awayScore - g.homeScore;
            games[g.home]++;
            games[g.away]++;
        }
        for (auto& [t, v] : lastPd) v /= std::max(1, games[t]);
    }
    const double carry = R.value("carry", 0.6), pdCarry = R.value("lastSeasonPdCarry", 0.35), perShare = R.value("rosterPointsPerShare", 12.0);
    std::map<std::string, double> off, def;
    for (const auto& t : w.L.teams) {
        double o = have ? carry * (O.off.count(t.id) ? O.off.at(t.id) : 0.0) : 0.0;
        double d = have ? carry * (O.def.count(t.id) ? O.def.at(t.id) : 0.0) : 0.0;
        if (!have && lastPd.count(t.id)) {
            o += pdCarry * lastPd.at(t.id) / 2;
            d += pdCarry * lastPd.at(t.id) / 2;
        }
        const double rp = mean > 0 ? (roster.at(t.id) / mean - 1.0) * perShare : 0.0;
        off[t.id] = o + rp / 2;
        def[t.id] = d + rp / 2;
    }
    // centred on the league mean
    double mo = 0, md = 0;
    for (const auto& t : w.L.teams) { mo += off[t.id]; md += def[t.id]; }
    mo /= static_cast<double>(std::max<std::size_t>(1, w.L.teams.size()));
    md /= static_cast<double>(std::max<std::size_t>(1, w.L.teams.size()));
    for (const auto& t : w.L.teams) { off[t.id] -= mo; def[t.id] -= md; }
    O.off = off;
    O.def = def;
    O.ratingSeason = w.year.season;
}

double rating(const std::map<std::string, double>& m, const std::string& t)
{
    const auto it = m.find(t);
    return it == m.end() ? 0.0 : it->second;
}

// ---------------------------------------------------------------- availability (injuries and late news)

struct Absence {
    std::string playerId, why, kind; // kind: injury | news
    double weight = 0, miss = 0;
    bool offence = true, qb = false;
};
struct Avail {
    double off = 0, def = 0;            // points lost: scored (offence), allowed (defence)
    std::vector<Absence> rows;          // every regular starter
};

double starter_weight(const World& w, const Player& p)
{
    const Json& I = OD(w).at("injury");
    const Json& SP = I.at("starterPoints");
    double base = SP.contains(p.position) ? SP.at(p.position).get<double>() : SP.contains(p.group) ? SP.at(p.group).get<double>() : I.value("defaultPoints", 0.4);
    return base + std::min(I.value("profileBonusMax", 1.0), I.value("profileBonus", 0.04) * public_profile(w, p));
}

bool offence_group(const World& w, const std::string& group)
{
    for (const auto& g : OD(w).at("injury").at("offence"))
        if (g.get<std::string>() == group) return true;
    return false;
}

std::string chart_qb(const World& w, const std::string& team); // below

// The team's regular starters as the public sees them: this season's starts once the team has played a few games,
// else last season's; with no season lines at all (a new league), the published depth chart's base packages.
std::vector<const Player*> regular_starters(const World& w, const std::string& team, const Player*& qb)
{
    const Json& I = OD(w).at("injury");
    const int games = team_games(w, team);
    const bool thisSeason = games >= I.value("minGamesThisSeason", 3);
    std::vector<const Player*> out;
    qb = nullptr;
    int qbStarts = -1;
    for (Status s : {Status::Roster, Status::Reserve})
        for (const Player* p : w.on_team(team, s)) {
            const auto f = w.files.find(p->id);
            if (f == w.files.end()) continue;
            const SeasonLine* l = f->second.line_of(thisSeason ? w.year.season : w.year.season - 1);
            const int starts = l ? l->gamesStarted : 0;
            const bool reg = thisSeason ? starts >= I.value("starterShare", 0.5) * games && starts > 0 : starts >= I.value("lastSeasonStarts", 8);
            if (!reg) continue;
            out.push_back(p);
            if (p->group == "QB" && starts > qbStarts) { qb = p; qbStarts = starts; }
        }
    if (out.empty()) { // a new league: the published chart's first names in the base packages
        const auto& chart = w.teams.at(team).depth.chart;
        std::set<std::string> seen;
        for (const auto& [pkg, slots] : chart) {
            if (pkg.rfind("base", 0) != 0) continue;
            for (const auto& [slot, ids] : slots)
                if (!ids.empty() && seen.insert(ids.front()).second)
                    if (const Player* p = w.player(ids.front()); p && p->teamId == team) {
                        out.push_back(p);
                        if (p->group == "QB" && !qb) qb = p;
                    }
        }
    }
    if (!qb) // no quarterback with a starter's starts: the published chart's first
        if (const Player* p = w.player(chart_qb(w, team)); p && p->teamId == team) {
            qb = p;
            if (std::find(out.begin(), out.end(), p) == out.end()) out.push_back(p);
        }
    std::sort(out.begin(), out.end(), [](const Player* a, const Player* b) { return a->id < b->id; });
    return out;
}

// the chart's first quarterback (a public benching shows here)
std::string chart_qb(const World& w, const std::string& team)
{
    const auto& chart = w.teams.at(team).depth.chart;
    for (const auto& [pkg, slots] : chart) {
        if (pkg.rfind("base", 0) != 0) continue;
        for (const auto& [slot, ids] : slots)
            if (!ids.empty())
                if (const Player* p = w.player(ids.front()); p && p->group == "QB") return p->id;
    }
    return "";
}

// read < 0: Monday's opener (the reserve lists, last week's published timelines, suspensions); 0..2: the injury report
// after Wednesday's, Thursday's and Friday's practice (Friday also reads a public benching)
Avail availability(const World& w, const std::string& team, int week, int read)
{
    const Json& I = OD(w).at("injury");
    const Json& M = I.at("miss");
    Avail a;
    const InjuryReportWeek* rep = nullptr;
    if (read >= 0)
        for (const auto& r : w.teams.at(team).injuryReports)
            if (r.season == w.year.season && r.week == week) rep = &r;
    const Player* qb = nullptr;
    const auto starters = regular_starters(w, team, qb);
    const std::string chartQb = read == 2 ? chart_qb(w, team) : "";
    for (const Player* p : starters) {
        const PlayerFile& f = w.files.at(p->id);
        Absence x;
        x.playerId = p->id;
        x.weight = starter_weight(w, *p);
        x.offence = offence_group(w, p->group);
        x.qb = p == qb;
        x.kind = "injury";
        if (p->group == "QB" && p != qb) x.weight = 0; // the backup: his absence isn't priced
        const InjuryReportLine* line = nullptr;
        if (rep)
            for (const auto& l : rep->lines)
                if (l.playerId == p->id) line = &l;
        if (f.suspendedGames > 0) {
            x.miss = 1;
            x.why = "suspended";
            x.kind = "news";
        } else if (read < 0) {
            if (w.injured(*p)) {
                x.miss = f.injuryLo >= 1 ? I.value("openerOutAtLo", 1.0) : I.value("openerShortMiss", 0.5);
                x.why = "hurt";
            }
        } else if (line) {
            const std::string& d = line->days[static_cast<std::size_t>(std::clamp(read, 0, 2))];
            if (!d.empty()) {
                x.miss = M.value(d, 0.0);
                x.why = d == "Out" ? "ruled out" : "listed " + d;
            }
        } else if (w.injured(*p)) {
            x.miss = 1;
            x.why = "out";
        }
        if (x.qb && x.miss <= 0 && !chartQb.empty() && chartQb != p->id) {
            x.miss = 1;
            x.why = "benched";
            x.kind = "news";
        }
        (x.offence ? a.off : a.def) += x.weight * x.miss;
        a.rows.push_back(x);
    }
    return a;
}

// ---------------------------------------------------------------- the line

struct Model {
    double eh = 0, ea = 0;
};

Model model(const World& w, const GameLine& L, const Avail& ah, const Avail& aa)
{
    const Json& LN = OD(w).at("line");
    const double mean = league_mean_points(w);
    double edge = 0;
    if (!L.neutral) {
        edge = home_edge_points(w.L, w.placeholder, L.home, L.away, false) + travel_penalty(w, L.home, L.away) * LN.value("travelPointsPerStrength", 0.55);
    }
    const double bye = LN.value("restByePoints", 0.5);
    if (L.week > 1) {
        if (!played_in_week(w, L.home, L.week - 1)) edge += bye;
        if (!played_in_week(w, L.away, L.week - 1)) edge -= bye;
    }
    const auto& O = w.odds;
    Model m;
    m.eh = mean + rating(O.off, L.home) - rating(O.def, L.away) + edge / 2 - ah.off + aa.def;
    m.ea = mean + rating(O.off, L.away) - rating(O.def, L.home) - edge / 2 - aa.off + ah.def;
    m.eh = std::max(3.0, m.eh);
    m.ea = std::max(3.0, m.ea);
    return m;
}

void price(const World& w, GameLine& L)
{
    L.homeChance = spread_win_chance(w, L.spread);
    const auto [h, a] = moneyline_from_chance(L.homeChance, odds_vig(w));
    L.mlHome = h;
    L.mlAway = a;
}

// sets the line from the model; true when the posted numbers changed
bool reprice(const World& w, GameLine& L, const Avail& ah, const Avail& aa)
{
    const Model m = model(w, L, ah, aa);
    L.expHome = m.eh;
    L.expAway = m.ea;
    const double s = formatted_half(-(m.eh - m.ea) + L.shade), t = formatted_half(m.eh + m.ea + L.weatherTotal);
    const bool changed = s != L.spread || t != L.total;
    L.spread = s;
    L.total = t;
    price(w, L);
    return changed;
}

void set_miss(GameLine& L, const Avail& ah, const Avail& aa)
{
    L.miss.clear();
    for (const Avail* a : {&ah, &aa})
        for (const auto& x : a->rows)
            if (x.miss > 0) L.miss[x.playerId] = x.miss;
}

std::string move_text(const World& w, const GameLine& L, double s0, double t0, const std::string& why)
{
    std::string out;
    if (s0 != L.spread) {
        out = "Moved from " + spread_text(w, L.home, L.away, s0) + " to " + spread_text(w, L.home, L.away, L.spread);
        if (t0 != L.total) out += ", total " + num_text(t0) + " to " + num_text(L.total);
    } else {
        out = "Total from " + num_text(t0) + " to " + num_text(L.total);
    }
    return out + ": " + why;
}

void add_move(const World& w, GameLine& L, int day, const std::string& kind, double s0, double t0, const std::string& why, bool qb = false)
{
    LineMove m;
    m.day = day;
    m.kind = kind;
    m.spreadFrom = s0;
    m.spreadTo = L.spread;
    m.totalFrom = t0;
    m.totalTo = L.total;
    m.why = move_text(w, L, s0, t0, why);
    m.qb = qb;
    L.moves.push_back(m);
}

GameLine& open_line(World& w, const Game& g)
{
    carry_rating(w);
    GameLine L;
    L.gameId = g.id;
    L.season = w.year.season;
    L.week = g.week;
    L.home = g.home;
    L.away = g.away;
    L.neutral = g.neutral;
    L.openDay = w.today;
    const Avail ah = availability(w, g.home, g.week, -1), aa = availability(w, g.away, g.week, -1);
    reprice(w, L, ah, aa);
    set_miss(L, ah, aa);
    L.openSpread = L.spread;
    L.openTotal = L.total;
    LineMove m;
    m.day = w.today;
    m.kind = "open";
    m.spreadFrom = m.spreadTo = L.spread;
    m.totalFrom = m.totalTo = L.total;
    m.why = "Opened " + spread_text(w, L.home, L.away, L.spread) + ", total " + num_text(L.total);
    L.moves.push_back(m);
    return w.odds.lines[key_of(L.season, g.id)] = L;
}

// the biggest change in who's expected to play, for a move's why
std::pair<std::string, bool> top_change(const World& w, const GameLine& L, const Avail& ah, const Avail& aa, std::string& kind)
{
    double best = 0;
    std::string why;
    bool qb = false;
    kind = "injury";
    for (const Avail* a : {&ah, &aa})
        for (const auto& x : a->rows) {
            const auto it = L.miss.find(x.playerId);
            const double before = it == L.miss.end() ? 0.0 : it->second;
            const double d = x.weight * std::fabs(x.miss - before);
            if (d <= best + 1e-9) continue;
            const Player* p = w.player(x.playerId);
            if (!p) continue;
            best = d;
            const std::string who = nick(w, p->teamId) + " " + p->position + " " + p->name();
            if (x.miss < before) why = who + (x.miss <= 0 ? " off the injury report" : " upgraded, " + x.why);
            else why = who + " " + x.why;
            qb = x.qb;
            kind = x.kind;
        }
    return {why, qb};
}

struct Forecast {
    std::string word;
    double total = 0;
};

Forecast forecast(const World& w, const GameLine& L, int gameDay)
{
    Forecast f;
    if (!w.rules.sliders.weather) return f;
    const Json& W = OD(w).at("weather");
    const Team& t = w.L.team(L.home);
    for (const auto& r : W.at("indoors"))
        if (r.get<std::string>() == t.stadium.roof) return f;
    const City& c = w.L.city_of(L.home);
    const int month = civil(gameDay).month;
    auto in_months = [&](const Json& j) {
        if (!j.contains("months")) return true;
        for (const auto& m : j.at("months"))
            if (m.get<int>() == month) return true;
        return false;
    };
    Rng r = w.rng("odds/weather/" + L.gameId);
    const Json& snow = W.at("snow");
    const Json& rain = W.at("rain");
    const Json& wind = W.at("wind");
    const Json& cold = W.at("cold");
    if (in_months(snow) && (!snow.value("coldOnly", true) || c.cold) && r.chance(snow.value("chance", 0.0))) f = {snow.value("word", std::string("Snow")), snow.value("total", 0.0)};
    else if (r.chance(rain.value("chance", 0.0))) f = {rain.value("word", std::string("Rain")), rain.value("total", 0.0)};
    else if (r.chance(wind.value("chance", 0.0))) f = {wind.value("word", std::string("Wind")), wind.value("total", 0.0)};
    if (in_months(cold) && c.decemberHighC <= cold.value("highCAtMost", 2) && cold.value("total", 0.0) < f.total) f = {cold.value("word", std::string("Cold")), cold.value("total", 0.0)};
    return f;
}

double popularity(const World& w, const std::string& team)
{
    const Json& P = OD(w).at("public");
    int won = 0, n = 0;
    for (auto it = w.season.results.rbegin(); it != w.season.results.rend() && n < 3; ++it) {
        if (it->home != team && it->away != team) continue;
        ++n;
        won += it->home == team ? it->homeScore > it->awayScore : it->awayScore > it->homeScore;
    }
    return P.value("market", 0.04) * (w.L.city_of(team).marketIndex - 3) + (n ? P.value("streak", 0.04) * (won - 1.5) : 0.0);
}

void post(World& w, const std::string& team, const std::string& headline, const std::string& tier, const std::string& why = "")
{
    NewsItem n;
    n.day = w.today;
    n.team = team;
    n.kind = "odds";
    n.headline = headline;
    n.tier = tier;
    n.why = why;
    w.news.push_back(n);
}

int open_day_of(const World& w, int week)
{
    const auto& g = w.year.weekGames;
    if (week < 1 || week > static_cast<int>(g.size())) return -1;
    return week == 1 ? g.front() - 6 : g[static_cast<std::size_t>(week - 2)] + 1;
}

// ---------------------------------------------------------------- grading

void grade_line(World& w, GameLine& L, const GameResult& r)
{
    const Json& N = OD(w).at("news");
    L.graded = true;
    L.homeScore = r.homeScore;
    L.awayScore = r.awayScore;
    const int margin = r.homeScore - r.awayScore;
    const double cover = margin + L.spread;
    L.ats = cover > 0 ? "home" : cover < 0 ? "away" : "push";
    const double pts = r.homeScore + r.awayScore;
    L.ou = pts > L.total ? "over" : pts < L.total ? "under" : "push";
    // the rating learns from the miss against the closing expectation (injuries and edges already in it)
    const Json& R = OD(w).at("rating");
    const double k = R.value("k", 0.12), cap = R.value("missCap", 21.0);
    const double eh = std::clamp(r.homeScore - L.expHome, -cap, cap), ea = std::clamp(r.awayScore - L.expAway, -cap, cap);
    w.odds.off[L.home] += k * eh;
    w.odds.def[L.away] -= k * eh;
    w.odds.off[L.away] += k * ea;
    w.odds.def[L.home] -= k * ea;
    // soak (#126 rows)
    auto& S = w.odds.soak;
    const double miss = margin + L.spread; // the result against the line, points
    S["games"] += 1;
    S["missAbs"] += std::fabs(miss);
    S["missSum"] += miss;
    S["missSq"] += miss * miss;
    if (L.spread != 0 && margin != 0) {
        S["favGames"] += 1;
        S["favWins"] += (L.spread < 0) == (margin > 0);
    }
    S[std::string("ats_") + L.ats] += 1;
    S[std::string("ou_") + L.ou] += 1;
    for (const std::string& t : {L.home, L.away}) {
        S["team_" + t + "_g"] += L.ats != "push";
        S["team_" + t + "_c"] += L.ats == (t == L.home ? "home" : "away");
    }
    const double moved = std::fabs(L.spread - L.openSpread);
    bool qb = false;
    for (const auto& m : L.moves) qb = qb || m.qb;
    S["moveSum"] += moved;
    if (moved > 3.0) S[qb ? "bigMoveQb" : "bigMoveNoQb"] += 1;
    // an upset worth a line in the feed
    const std::string fav = favourite(L);
    const double dogBy = std::fabs(L.spread);
    if (!fav.empty() && margin != 0 && dogBy >= N.value("upsetFeedAt", 7.0) && ((margin > 0) != (fav == L.home))) {
        const std::string dog = fav == L.home ? L.away : L.home;
        const int ds = dog == L.home ? r.homeScore : r.awayScore, fs = dog == L.home ? r.awayScore : r.homeScore;
        post(w, dog, "Upset: the " + w.L.team(dog).fullName + ", " + num_text(dogBy) + "-point underdogs, beat the " + w.L.team(fav).fullName + " " +
                         std::to_string(ds) + "-" + std::to_string(fs),
             "feed", L.moves.empty() ? "" : L.moves.back().why);
    }
}

// ---------------------------------------------------------------- futures

void run_futures(World& w, FuturesBoard& B, bool opening)
{
    const Json& F = OD(w).at("futures");
    const Json& LN = OD(w).at("line");
    const int sims = std::max(1, F.value("sims", 2000));
    const double hold = F.value("hold", 0.25), sd = LN.value("marginSd", 13.5);
    const std::size_t n = w.L.teams.size();
    std::vector<std::string> ids;
    std::map<std::string, std::size_t> ix;
    for (const auto& t : w.L.teams) { ix[t.id] = ids.size(); ids.push_back(t.id); }
    std::vector<double> net(n);
    for (std::size_t i = 0; i < n; ++i) net[i] = rating(w.odds.off, ids[i]) + rating(w.odds.def, ids[i]);
    std::vector<std::vector<double>> edge(n, std::vector<double>(n, 0.0));
    for (std::size_t h = 0; h < n; ++h)
        for (std::size_t a = 0; a < n; ++a)
            if (h != a) edge[h][a] = home_edge_points(w.L, w.placeholder, ids[h], ids[a], false) + travel_penalty(w, ids[h], ids[a]) * LN.value("travelPointsPerStrength", 0.55);
    // played games stand; the rest are simulated
    std::vector<double> wins0(n, 0.0);
    std::set<std::string> done;
    for (const auto& r : w.season.results) {
        done.insert(r.gameId);
        const std::size_t h = ix.at(r.home), a = ix.at(r.away);
        if (r.homeScore > r.awayScore) wins0[h] += 1;
        else if (r.awayScore > r.homeScore) wins0[a] += 1;
        else { wins0[h] += 0.5; wins0[a] += 0.5; }
    }
    struct G { std::size_t h, a; double m; };
    std::vector<G> rest;
    for (const auto& g : w.season.schedule.games)
        if (!done.count(g.id)) rest.push_back({ix.at(g.home), ix.at(g.away), net[ix.at(g.home)] - net[ix.at(g.away)] + (g.neutral ? 0.0 : edge[ix.at(g.home)][ix.at(g.away)])});
    const std::size_t total = w.season.schedule.games.size();
    const double shockSd = F.value("ratingSd", 2.5) * std::sqrt(total ? static_cast<double>(rest.size()) / static_cast<double>(total) : 0.0);
    const int seeds = std::max(1, w.L.seeds_per_conference());
    const int byes = std::max(0, w.rules.leagueAndCap.playoffByes / std::max<int>(1, static_cast<int>(w.L.conferences.size())));
    std::vector<double> winSum(n, 0.0), divWin(n, 0.0), title(n, 0.0);
    Rng r = w.rng("odds/futures/" + std::to_string(w.year.season));
    std::vector<double> shock(n), wins(n);
    for (int s = 0; s < sims; ++s) {
        for (std::size_t i = 0; i < n; ++i) shock[i] = r.gauss(0.0, shockSd);
        wins = wins0;
        for (const G& g : rest) wins[g.m + shock[g.h] - shock[g.a] + r.gauss(0.0, sd) > 0 ? g.h : g.a] += 1;
        std::vector<double> key(n);
        for (std::size_t i = 0; i < n; ++i) { winSum[i] += wins[i]; key[i] = wins[i] + 1e-3 * r.unit(); }
        auto play = [&](std::size_t h, std::size_t a, bool neutral) {
            return net[h] + shock[h] - net[a] - shock[a] + (neutral ? 0.0 : edge[h][a]) + r.gauss(0.0, sd) > 0 ? h : a;
        };
        std::vector<std::size_t> champs;
        for (const auto& c : w.L.conferences) {
            std::vector<std::size_t> winners, others;
            for (const auto& dv : c.divisions) {
                std::size_t best = n;
                for (const auto& t : w.L.division(dv).teams)
                    if (best == n || key[ix.at(t)] > key[best]) best = ix.at(t);
                if (best < n) { winners.push_back(best); divWin[best] += 1; }
            }
            for (const auto& dv : c.divisions)
                for (const auto& t : w.L.division(dv).teams)
                    if (std::find(winners.begin(), winners.end(), ix.at(t)) == winners.end()) others.push_back(ix.at(t));
            auto by = [&](std::size_t a, std::size_t b) { return key[a] > key[b]; };
            std::sort(winners.begin(), winners.end(), by);
            std::sort(others.begin(), others.end(), by);
            std::vector<std::size_t> field = winners;
            if (!w.rules.leagueAndCap.divisionWinnersGuaranteedTopSeeds) { field.insert(field.end(), others.begin(), others.end()); std::sort(field.begin(), field.end(), by); }
            else field.insert(field.end(), others.begin(), others.end());
            if (static_cast<int>(field.size()) > seeds) field.resize(static_cast<std::size_t>(seeds));
            // the bracket: byes, then the best remaining seed hosts the worst, reseeded each round
            bool first = true;
            while (field.size() > 1) {
                std::vector<std::size_t> next, playing = field;
                if (first && byes > 0 && static_cast<int>(field.size()) > byes) {
                    next.assign(field.begin(), field.begin() + byes);
                    playing.assign(field.begin() + byes, field.end());
                }
                first = false;
                while (playing.size() >= 2) {
                    const std::size_t hi = playing.front(), lo = playing.back();
                    next.push_back(play(hi, lo, false));
                    playing.erase(playing.begin());
                    playing.pop_back();
                }
                if (!playing.empty()) next.push_back(playing.front());
                std::vector<std::size_t> ordered;
                for (std::size_t t : field)
                    if (std::find(next.begin(), next.end(), t) != next.end()) ordered.push_back(t);
                field = ordered;
            }
            if (!field.empty()) champs.push_back(field.front());
        }
        while (champs.size() > 1) {
            const std::size_t a = champs[0], b = champs[1];
            champs.erase(champs.begin(), champs.begin() + 2);
            champs.insert(champs.begin(), play(a, b, true));
        }
        if (!champs.empty()) title[champs.front()] += 1;
    }
    if (B.rows.empty())
        for (const auto& t : w.L.teams) { FutureRow row; row.team = t.id; B.rows.push_back(row); }
    const int juice = F.value("winTotalJuice", -110);
    for (auto& row : B.rows) {
        const std::size_t i = ix.at(row.team);
        row.projWins = winSum[i] / sims;
        row.titleChance = title[i] / sims;
        row.divChance = divWin[i] / sims;
        row.titleOdds = futures_odds(row.titleChance, hold);
        row.divOdds = futures_odds(row.divChance, hold);
        if (opening) {
            row.winTotal = formatted_half(row.projWins);
            row.overMl = row.underMl = juice;
            row.projWinsOpen = row.projWins;
            row.titleChanceOpen = row.titleChance;
            row.divChanceOpen = row.divChance;
            row.titleOddsOpen = row.titleOdds;
            row.divOddsOpen = row.divOdds;
        }
    }
    B.updatedDay = w.today;
}

void open_futures(World& w)
{
    carry_rating(w);
    FuturesBoard& B = w.odds.futures[w.year.season];
    B.season = w.year.season;
    B.openDay = w.today;
    run_futures(w, B, true);
    const FutureRow* fav = nullptr;
    for (const auto& r : B.rows)
        if (!fav || r.titleChance > fav->titleChance) fav = &r;
    if (fav)
        post(w, fav->team, book_name(w) + " opens its futures: the " + w.L.team(fav->team).fullName + " favourites to win the " + w.L.championship + " at " +
                               ml_text(fav->titleOdds) + ", win total " + num_text(fav->winTotal),
             "feed");
}

void grade_futures(World& w, FuturesBoard& B)
{
    B.graded = true;
    B.champion = w.season.bracket.champion;
    for (const auto& t : w.season.standings.teams)
        if (t.divRank == 1) B.divisionWinners[w.L.team(t.teamId).divisionId] = t.teamId;
    double miss = 0;
    for (auto& row : B.rows) {
        int won = 0;
        for (const auto& g : w.season.results)
            if (g.home == row.team || g.away == row.team) won += g.home == row.team ? g.homeScore > g.awayScore : g.awayScore > g.homeScore;
        row.wins = won;
        row.winTotalResult = won > row.winTotal ? "over" : won < row.winTotal ? "under" : "push";
        (row.winTotalResult == "over" ? B.overs : row.winTotalResult == "under" ? B.unders : B.pushes)++;
        row.wonTitle = row.team == B.champion;
        row.wonDivision = B.divisionWinners.count(w.L.team(row.team).divisionId) && B.divisionWinners.at(w.L.team(row.team).divisionId) == row.team;
        miss += std::fabs(won - row.winTotal);
    }
    B.winTotalMiss = B.rows.empty() ? 0.0 : miss / static_cast<double>(B.rows.size());
    auto& S = w.odds.soak;
    S["wtTeams"] += static_cast<double>(B.rows.size());
    S["wtMissAbs"] += miss;
    S["futuresSeasons"] += 1;
    // #55's experts' picks are graded here once the reporters exist (B.experts stays empty until then)
    for (const auto& row : B.rows)
        if (row.wonTitle)
            post(w, row.team, "The " + w.L.team(row.team).fullName + " won the " + w.L.championship + " at " + ml_text(row.titleOddsOpen) + " preseason odds",
                 "feed");
    post(w, "", book_name(w) + "'s preseason win totals: " + std::to_string(B.overs) + " went over, " + std::to_string(B.unders) + " under; off by " + num_text(std::round(B.winTotalMiss * 10) / 10) + " wins a team",
         "feed");
}

} // namespace

// ---------------------------------------------------------------- public

bool odds_on(const World& w) { return w.rules.sliders.bettingLines; }

const std::string& book_name(const World& w)
{
    static const std::string none;
    const Json& j = OD(w);
    return j.contains("book") ? j.at("book").get_ref<const std::string&>() : none;
}

double odds_vig(const World& w) { return OD(w).at("line").value("vig", 0.045); }

double formatted_half(double x)
{
    const double r = std::round(x * 2.0) / 2.0;
    return r == 0.0 ? 0.0 : r; // no -0
}

std::pair<int, int> moneyline_from_chance(double homeChance, double vig)
{
    homeChance = std::clamp(homeChance, 0.001, 0.999);
    return {american(homeChance + vig / 2), american(1.0 - homeChance + vig / 2)};
}

double chance_from_moneyline(int ml)
{
    if (ml == 0) return 0.5;
    return ml < 0 ? -ml / (100.0 - ml) : 100.0 / (100.0 + ml);
}

int futures_odds(double chance, double hold) { return american(std::max(0.0005, chance * (1.0 + hold))); }

double spread_win_chance(const World& w, double homeSpread) { return phi(-homeSpread / OD(w).at("line").value("marginSd", 13.5)); }

LiveOdds live_moneyline(double homeWinProb, double vig)
{
    LiveOdds o;
    o.on = true;
    const auto [h, a] = moneyline_from_chance(homeWinProb, vig);
    o.home = h;
    o.away = a;
    o.text = "ML " + ml_text(h) + " / " + ml_text(a);
    return o;
}

LiveOdds live_moneyline(const World& w, double homeWinProb)
{
    if (!odds_on(w)) return {};
    return live_moneyline(homeWinProb, odds_vig(w));
}

void odds_daily(World& w)
{
    if (!odds_on(w)) return;
    const int season = w.year.season;
    // grade finished games (the Monday after)
    const std::string prefix = std::to_string(season) + "/";
    std::map<std::string, const GameResult*> byId;
    bool any = false;
    for (auto it = w.odds.lines.lower_bound(prefix); it != w.odds.lines.end() && it->first.rfind(prefix, 0) == 0; ++it)
        any = any || (it->second.closed && !it->second.graded);
    if (any) {
        for (const auto& r : w.season.results) byId[r.gameId] = &r;
        for (auto it = w.odds.lines.lower_bound(prefix); it != w.odds.lines.end() && it->first.rfind(prefix, 0) == 0; ++it) {
            GameLine& L = it->second;
            if (!L.closed || L.graded) continue;
            if (const auto r = byId.find(L.gameId); r != byId.end()) grade_line(w, L, *r->second);
        }
    }
    // the opener: Monday of the game's week
    const int weeks = static_cast<int>(w.year.weekGames.size());
    for (int k = 1; k <= weeks; ++k) {
        if (open_day_of(w, k) != w.today) continue;
        for (const auto& g : w.season.schedule.games)
            if (g.week == k && !w.odds.lines.count(key_of(season, g.id))) open_line(w, g);
        if (k == 1 && !w.odds.futures.count(season)) open_futures(w);
        else if (w.odds.futures.count(season)) run_futures(w, w.odds.futures.at(season), false);
    }
    // the futures after the last regular-season week (the playoff field set), and graded at the season's end
    if (weeks > 0 && w.today == w.year.weekGames.back() + 1 && w.odds.futures.count(season)) run_futures(w, w.odds.futures.at(season), false);
    if (w.season.complete && w.odds.futures.count(season) && !w.odds.futures.at(season).graded) grade_futures(w, w.odds.futures.at(season));
}

void odds_kickoff(World& w, int week)
{
    if (!odds_on(w)) return;
    const Json& P = OD(w).at("public");
    const Json& N = OD(w).at("news");
    const int gd = w.today;
    for (const auto& g : w.season.schedule.games) {
        if (g.week != week) continue;
        const std::string k = key_of(w.year.season, g.id);
        if (!w.odds.lines.count(k)) open_line(w, g); // a league that started mid-week: the line opens late
        GameLine& L = w.odds.lines.at(k);
        if (L.closed) continue;
        // Wednesday to Friday: the injury report after each practice (Friday also a public benching); late news
        Avail ah, aa;
        for (int read = 0; read < 3; ++read) {
            ah = availability(w, g.home, week, read);
            aa = availability(w, g.away, week, read);
            std::string kind;
            const auto [why, qb] = top_change(w, L, ah, aa, kind);
            const double s0 = L.spread, t0 = L.total;
            if (reprice(w, L, ah, aa)) add_move(w, L, gd - 4 + read, kind, s0, t0, why.empty() ? std::string("the injury report") : why, qb);
            set_miss(L, ah, aa);
        }
        // Saturday: the forecast
        const Forecast f = forecast(w, L, gd);
        if (f.total != 0) {
            L.weather = f.word;
            L.weatherTotal = f.total;
            const double s0 = L.spread, t0 = L.total;
            if (reprice(w, L, ah, aa)) add_move(w, L, gd - 1, "weather", s0, t0, f.word);
        }
        // the week's money: popular teams draw lopsided betting; the book shades about half a point their way
        {
            Rng r = w.rng("odds/public/" + g.id);
            const std::string fav = favourite(L);
            double share = 0.5 + popularity(w, g.home) - popularity(w, g.away) + (fav.empty() ? 0.0 : (fav == g.home ? 1.0 : -1.0) * P.value("favourite", 0.06)) +
                           r.gauss(0.0, P.value("noiseSd", 0.04));
            share = std::clamp(share, 0.15, 0.85);
            L.publicHome = share;
            const double at = P.value("shadeAt", 0.62), sh = P.value("shade", 0.5);
            const double want = share >= at ? -sh : share <= 1.0 - at ? sh : 0.0;
            if (want != L.shade) {
                L.shade = want;
                const double s0 = L.spread, t0 = L.total;
                const std::string side = share >= 0.5 ? g.home : g.away;
                char pct[16];
                std::snprintf(pct, sizeof pct, "%.0f", 100.0 * std::max(share, 1.0 - share));
                if (reprice(w, L, ah, aa)) add_move(w, L, gd - 1, "public", s0, t0, "the public is on the " + nick(w, side) + " (" + pct + " % of bets)");
            }
        }
        // kick-off: the closing line
        reprice(w, L, ah, aa);
        L.closed = true;
        L.closeDay = gd;
        const double moved = std::fabs(L.spread - L.openSpread);
        if (moved >= N.value("moveAtLeast", 2.5)) {
            std::string why;
            for (auto it = L.moves.rbegin(); it != L.moves.rend() && why.empty(); ++it)
                if (it->kind != "open" && it->spreadFrom != it->spreadTo) why = it->why;
            post(w, favourite(L).empty() ? g.home : favourite(L), "Line move: " + w.L.team(g.away).fullName + " at " + w.L.team(g.home).fullName + " closes " +
                     spread_text(w, L.home, L.away, L.spread) + " (opened " + spread_text(w, L.home, L.away, L.openSpread) + ")",
                 "feed", why);
        }
    }
}

const GameLine* game_line(const World& w, const std::string& gameId, int season)
{
    if (!odds_on(w)) return nullptr;
    const auto it = w.odds.lines.find(key_of(season ? season : w.year.season, gameId));
    return it == w.odds.lines.end() ? nullptr : &it->second;
}

std::vector<const GameLine*> slate(const World& w, int week)
{
    std::vector<const GameLine*> out;
    if (!odds_on(w)) return out;
    for (const auto& g : w.season.schedule.games)
        if (g.week == week)
            if (const GameLine* l = game_line(w, g.id)) out.push_back(l);
    return out;
}

std::string favourite(const GameLine& l) { return l.spread < 0 ? l.home : l.spread > 0 ? l.away : std::string(); }

std::string line_text(const World& w, const GameLine& l)
{
    if (!odds_on(w)) return "";
    // the moneyline in the spread's order: the favourite's first (a pick'em: away, then home)
    const bool homeFirst = l.spread < 0;
    return spread_text(w, l.home, l.away, l.spread) + " · O/U " + num_text(l.total) + " · ML " + ml_text(homeFirst ? l.mlHome : l.mlAway) + " / " +
           ml_text(homeFirst ? l.mlAway : l.mlHome);
}

std::string line_open_text(const World& w, const GameLine& l)
{
    if (!odds_on(w) || (l.openSpread == l.spread && l.openTotal == l.total)) return "";
    std::string s = "opened " + spread_text(w, l.home, l.away, l.openSpread);
    if (l.openTotal != l.total) s += ", O/U " + num_text(l.openTotal);
    return s;
}

std::string line_result_text(const World& w, const GameLine& l)
{
    if (!odds_on(w) || !l.graded) return "";
    const std::string cov = l.ats == "push" ? "push" : nick(w, l.ats == "home" ? l.home : l.away) + " covered";
    return "Closed " + spread_text(w, l.home, l.away, l.spread) + " · " + cov + " · " + (l.ou == "push" ? std::string("total push") : l.ou);
}

AtsRecord ats_record(const World& w, const std::string& team, int season)
{
    AtsRecord a;
    if (!odds_on(w)) return a;
    const std::string prefix = std::to_string(season ? season : w.year.season) + "/";
    for (auto it = w.odds.lines.lower_bound(prefix); it != w.odds.lines.end() && it->first.rfind(prefix, 0) == 0; ++it) {
        const GameLine& l = it->second;
        if (!l.graded || (l.home != team && l.away != team)) continue;
        if (l.ats == "push") ++a.pushes;
        else if (l.ats == (l.home == team ? "home" : "away")) ++a.covers;
        else ++a.fails;
        (l.ou == "over" ? a.overs : l.ou == "under" ? a.unders : a.ouPushes)++;
    }
    return a;
}

const FuturesBoard* futures(const World& w, int season)
{
    if (!odds_on(w)) return nullptr;
    const auto it = w.odds.futures.find(season ? season : w.year.season);
    return it == w.odds.futures.end() ? nullptr : &it->second;
}

double closing_win_chance(const World& w, const std::string& gameId, const std::string& team, int season)
{
    const GameLine* l = game_line(w, gameId, season);
    if (!l || !l->closed) return -1.0;
    return team == l->home ? l->homeChance : team == l->away ? 1.0 - l->homeChance : -1.0;
}

OJson line_json(const World& w, const GameLine& l)
{
    OJson j;
    j["gameId"] = l.gameId;
    j["season"] = l.season;
    j["week"] = l.week;
    j["home"] = l.home;
    j["away"] = l.away;
    j["favourite"] = favourite(l);
    j["spread"] = l.spread; // the home side's number
    j["total"] = l.total;
    j["mlHome"] = l.mlHome;
    j["mlAway"] = l.mlAway;
    j["homeChance"] = l.homeChance;
    j["text"] = line_text(w, l);
    j["openSpread"] = l.openSpread;
    j["openTotal"] = l.openTotal;
    j["openText"] = line_open_text(w, l);
    j["publicHome"] = l.publicHome;
    j["weather"] = l.weather;
    OJson mv = OJson::array();
    for (const auto& m : l.moves) mv.push_back({{"date", iso_date(m.day)}, {"kind", m.kind}, {"spreadFrom", m.spreadFrom}, {"spreadTo", m.spreadTo}, {"totalFrom", m.totalFrom}, {"totalTo", m.totalTo}, {"why", m.why}});
    j["moves"] = mv;
    j["closed"] = l.closed;
    if (l.graded) {
        j["result"] = {{"home", l.homeScore}, {"away", l.awayScore}, {"ats", l.ats}, {"ou", l.ou}, {"text", line_result_text(w, l)}};
    }
    return j;
}

OJson futures_json(const World& w, int season)
{
    OJson j;
    const FuturesBoard* B = futures(w, season);
    if (!B) return j;
    j["book"] = book_name(w);
    j["season"] = B->season;
    j["opened"] = iso_date(B->openDay);
    j["updated"] = iso_date(B->updatedDay);
    OJson rows = OJson::array();
    for (const auto& r : B->rows) {
        OJson x;
        x["team"] = r.team;
        x["winTotal"] = r.winTotal;
        x["over"] = r.overMl;
        x["under"] = r.underMl;
        x["projWins"] = std::round(r.projWins * 10) / 10;
        x["titleOddsOpen"] = r.titleOddsOpen;
        x["titleOdds"] = r.titleOdds;
        x["divisionOddsOpen"] = r.divOddsOpen;
        x["divisionOdds"] = r.divOdds;
        if (B->graded) {
            x["wins"] = r.wins;
            x["winTotalResult"] = r.winTotalResult;
            x["wonTitle"] = r.wonTitle;
            x["wonDivision"] = r.wonDivision;
        }
        rows.push_back(x);
    }
    j["rows"] = rows;
    OJson ex = OJson::array();
    for (const auto& e : B->experts) ex.push_back({{"expert", e.expert}, {"kind", e.kind}, {"team", e.team}, {"right", e.right}});
    j["experts"] = ex;
    j["expertsNote"] = B->experts.empty() ? "the media's preseason picks (#55) aren't built yet" : "";
    if (B->graded) j["grade"] = {{"champion", B->champion}, {"winTotalMiss", B->winTotalMiss}, {"overs", B->overs}, {"unders", B->unders}, {"pushes", B->pushes}};
    return j;
}

std::pair<double, double> book_rating(const World& w, const std::string& team) { return {rating(w.odds.off, team), rating(w.odds.def, team)}; }

} // namespace fmgmt
