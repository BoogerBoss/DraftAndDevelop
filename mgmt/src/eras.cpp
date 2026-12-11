#include "footballmgmt/eras.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <tuple>
#include <set>

#include "footballmgmt/analytics_types.h"
#include "footballmgmt/league_timeline.h"

namespace fmgmt {

namespace {

const Json& EJ(const World& w) { return w.dir.cached("league/eras.json"); }
const Json& SJ(const World& w) { return w.dir.cached("schemes/schemes.json"); }

const char* kStyle[] = {"passRate", "points", "playAction", "manRate"};

std::string replace_all(std::string t, const std::string& what, const std::string& with)
{
    for (std::size_t p = t.find(what); p != std::string::npos; p = t.find(what, p + with.size())) t.replace(p, what.size(), with);
    return t;
}

// A family's entry in schemes.json (offence list or defensiveFamilies), or nullptr.
const Json* family_entry(const Json& schemes, const std::string& side, const std::string& fam)
{
    const char* list = side == "offence" ? "offence" : "defensiveFamilies";
    if (!schemes.contains(list)) return nullptr;
    for (const auto& f : schemes.at(list))
        if (f.value("id", "") == fam) return &f;
    return nullptr;
}

std::string family_label(const Json& schemes, const std::string& side, const std::string& fam)
{
    const Json* f = family_entry(schemes, side, fam);
    return f ? f->value("label", fam) : fam;
}

std::string short_label(const Json& settings, const Json& schemes, const std::string& side, const std::string& fam)
{
    const Json& sh = settings.at("names").value("short", Json::object());
    if (sh.contains(fam)) return sh.at(fam).get<std::string>();
    return family_label(schemes, side, fam);
}

std::pair<std::string, std::string> split_key(const std::string& key)
{
    const auto c = key.find(':');
    if (c == std::string::npos) return {key, ""};
    return {key.substr(0, c), key.substr(c + 1)};
}

// A defensive family's man rate: its coverage's (schemes.json coverages), else 0.25.
double family_man_rate(const Json& schemes, const std::string& fam)
{
    const Json* f = family_entry(schemes, "defence", fam);
    const std::string cov = f ? f->value("coverage", "") : "";
    if (schemes.contains("coverage"))
        for (const auto& c : schemes.at("coverage"))
            if (c.value("id", "") == cov) return c.value("manRate", 0.25);
    return 0.25;
}

int pc_index(const std::string& name)
{
    for (int i = 0; i < kPlayerCounts; ++i)
        if (name == player_count_name(i)) return i;
    return -1;
}

const Json* stat_def(const World& w, const std::string& stat)
{
    for (const auto& s : EJ(w).at("index").at("stats"))
        if (s.value("id", "") == stat) return &s;
    return nullptr;
}

// The era index's working set: the eras and the qualifying means by (stat, era span) once each.
struct IndexCtx {
    const World& w;
    std::vector<SchemeEra> eras;
    std::map<std::string, double> means; // "stat@from@to" -> mean per game
    explicit IndexCtx(const World& world) : w(world), eras(all_eras(world)) {}

    // the seasons whose league average is his season's: its era's seasons, a transition year alone
    std::pair<int, int> span(int season) const
    {
        const SchemeEra* e = era_of_season(eras, season);
        if (!e) return {season, season};
        return {e->from, e->to ? e->to : 1 << 30};
    }

    // his per-game number if he qualifies (-1 if not)
    double per_game(const PCounts& c, const Json& def) const
    {
        const int gi = static_cast<int>(PC::games);
        const double games = c[static_cast<std::size_t>(gi)];
        if (games < EJ(w).at("index").value("minGames", 6) || games <= 0) return -1;
        const int q = pc_index(def.value("qualify", "games")), k = pc_index(def.value("id", ""));
        if (q < 0 || k < 0) return -1;
        if (c[static_cast<std::size_t>(q)] / games < def.value("minPerGame", 0.0)) return -1;
        return c[static_cast<std::size_t>(k)] / games;
    }

    double mean(const Json& def, std::pair<int, int> sp)
    {
        const std::string id = def.value("id", "") + "@" + std::to_string(sp.first) + "@" + std::to_string(sp.second);
        if (auto it = means.find(id); it != means.end()) return it->second;
        double sum = 0;
        int n = 0;
        for (auto it = w.analytics.players.lower_bound(sp.first); it != w.analytics.players.end() && it->first <= sp.second; ++it) {
            for (const auto& [pid, ps] : it->second) {
                const double v = per_game(ps.c, def);
                if (v >= 0) { sum += v; ++n; }
            }
        }
        return means[id] = n ? sum / n : -1;
    }

    double index(const std::string& pid, int season, const Json& def)
    {
        auto it = w.analytics.players.find(season);
        if (it == w.analytics.players.end()) return -1;
        auto p = it->second.find(pid);
        if (p == it->second.end()) return -1;
        const double v = per_game(p->second.c, def);
        if (v < 0) return -1;
        const double m = mean(def, span(season));
        return m > 0 ? 100.0 * v / m : -1;
    }
};

double games_of(const World& w, const std::string& pid, int season)
{
    auto it = w.analytics.players.find(season);
    if (it == w.analytics.players.end()) return 0;
    auto p = it->second.find(pid);
    return p == it->second.end() ? 0 : p->second.c[static_cast<std::size_t>(PC::games)];
}

// A coach in a role at a team in a season (his career's job, or his current one).
const Staff* coach_in(const World& w, const std::string& team, const std::string& role, int season)
{
    for (const auto& s : w.st.staff) {
        for (const auto& j : s.career)
            if (j.role == role && j.team == team && j.from <= season && (j.to == 0 || j.to >= season)) return &s;
    }
    if (season == w.year.season)
        for (const auto& s : w.st.staff)
            if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

const SeasonResult* result_of(const World& w, int season)
{
    for (const auto& h : w.history)
        if (h.season == season) return &h;
    return nullptr;
}

// A club's family on a side in a season ("" = not recorded).
std::string family_of(const World& w, const std::string& team, int season, bool offence)
{
    auto it = w.committee.schemeSeasons.find(season);
    if (it == w.committee.schemeSeasons.end() || !it->second.contains("teams") || !it->second.at("teams").contains(team)) return "";
    return it->second.at("teams").at(team)[offence ? 0 : 1].get<std::string>();
}

} // namespace

// ---------------------------------------------------------------- naming

std::string era_name(const Json& settings, const Json& schemes, const std::string& key, bool* plural)
{
    const auto [kind, rest] = split_key(key);
    const Json& N = settings.at("names");
    Json t;
    std::string label;
    if (kind == "offence" || kind == "defence") {
        t = N.at(kind);
        label = short_label(settings, schemes, kind, rest);
    } else {
        t = N.at("style").value(rest, Json{{"text", rest}, {"plural", false}});
    }
    if (plural) *plural = t.value("plural", true);
    return replace_all(t.value("text", key), "{label}", label);
}

std::string era_title(const SchemeEra& e)
{
    std::string n = e.name;
    if (!n.empty()) n[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(n[0])));
    return n + " (" + std::to_string(e.from) + "-" + (e.to ? std::to_string(e.to) : std::string(" ")) + ")";
}

// ---------------------------------------------------------------- detection

std::vector<SchemeEra> detect_eras(const Json& settings, const Json& schemes, const std::vector<EraSeason>& rows, const std::string& running, int runningFrom)
{
    std::vector<SchemeEra> out;
    if (rows.empty()) return out;
    const Json& D = settings.at("detect");
    const double share = D.value("familyShare", 0.35);
    const int hold = D.value("holdSeasons", 4), fade = D.value("fadeSeasons", 2);
    const int baseN = D.value("baselineSeasons", 8), baseMin = D.value("baselineMin", 4);
    const auto make = [&](const std::string& key, int from, int to, double baseline) {
        SchemeEra e;
        e.key = key;
        e.from = from;
        e.to = to;
        e.baseline = baseline;
        e.name = era_name(settings, schemes, key, &e.plural);
        e.carried = key == running && from == runningFrom && !running.empty();
        out.push_back(e);
    };
    // the family keys, sorted (a stable order: the result is sorted again below)
    std::set<std::string> keys;
    for (const auto& r : rows) {
        for (const auto& [f, x] : r.offence) keys.insert("offence:" + f);
        for (const auto& [f, x] : r.defence) keys.insert("defence:" + f);
    }
    if (!running.empty() && running.rfind("style:", 0) != 0) keys.insert(running);
    for (const auto& key : keys) {
        const auto [side, fam] = split_key(key);
        bool open = key == running;
        int start = runningFrom, last = rows.front().season - 1, miss = 0, runLen = 0, runStart = 0, prev = rows.front().season - 1;
        for (const auto& r : rows) {
            if (r.season != prev + 1) runLen = 0; // a gap breaks a run
            prev = r.season;
            const auto& m = side == "offence" ? r.offence : r.defence;
            const bool cond = m.count(fam) && m.at(fam) > share;
            if (open) {
                if (cond) { last = r.season; miss = 0; }
                else if (++miss >= fade) { make(key, start, last, 0); open = false; runLen = 0; }
            } else if (cond) {
                if (runLen++ == 0) runStart = r.season;
                if (runLen >= hold) { open = true; start = runStart; last = r.season; miss = 0; }
            } else runLen = 0;
        }
        if (open) make(key, start, 0, 0);
    }
    // style: each number clearly away from its mean over the seasons before the run, the same way, holdSeasons+ seasons
    const Json& ST = settings.value("style", Json::object());
    for (const char* metric : kStyle) {
        if (!ST.contains(metric)) continue;
        const double shift = ST.at(metric).value("shift", 1.0);
        for (int dir : {1, -1}) {
            const std::string key = std::string("style:") + metric + (dir > 0 ? "+" : "-");
            const auto val = [&](std::size_t i, double& x) {
                auto it = rows[i].style.find(metric);
                if (it == rows[i].style.end()) return false;
                x = it->second;
                return true;
            };
            const auto cond = [&](std::size_t i, double B) {
                double x = 0;
                return val(i, x) && (x - B) * dir >= shift - 1e-12;
            };
            bool open = false;
            double B = 0;
            int start = 0, last = 0, miss = 0;
            for (std::size_t i = 0; i < rows.size(); ++i) {
                if (open) {
                    if (cond(i, B)) { last = rows[i].season; miss = 0; }
                    else if (++miss >= fade) { make(key, start, last, B); open = false; }
                    continue;
                }
                if (i + static_cast<std::size_t>(hold) > rows.size()) break;
                double sum = 0;
                int n = 0;
                for (std::size_t k = i > static_cast<std::size_t>(baseN) ? i - baseN : 0; k < i; ++k) {
                    double x = 0;
                    if (val(k, x)) { sum += x; ++n; }
                }
                if (n < baseMin) continue;
                const double b = sum / n;
                bool all = true;
                for (int k = 0; k < hold && all; ++k) all = cond(i + k, b) && rows[i + k].season == rows[i].season + k;
                if (!all) continue;
                open = true;
                B = b;
                start = rows[i].season;
                last = rows[i + hold - 1].season;
                miss = 0;
                i += hold - 1;
            }
            if (open) make(key, start, 0, B);
        }
    }
    // a style shift that starts inside a family era is that era's
    if (!D.value("styleInsideFamily", false)) {
        std::vector<SchemeEra> fams;
        for (const auto& e : out)
            if (e.key.rfind("style:", 0) != 0) fams.push_back(e);
        out.erase(std::remove_if(out.begin(), out.end(),
                                 [&](const SchemeEra& e) {
                                     if (e.key.rfind("style:", 0) != 0) return false;
                                     for (const auto& f : fams)
                                         if (e.from >= f.from && (f.to == 0 || e.from <= f.to)) return true;
                                     return false;
                                 }),
                  out.end());
    }
    std::stable_sort(out.begin(), out.end(), [](const SchemeEra& a, const SchemeEra& b) { return a.from != b.from ? a.from < b.from : a.key < b.key; });
    return out;
}

// ---------------------------------------------------------------- the league's seasons

std::vector<EraSeason> era_seasons(const World& w)
{
    std::vector<EraSeason> rows;
    const Json& S = SJ(w);
    std::map<std::string, std::pair<double, double>> tend; // offence family -> pass rate, play-action
    for (const auto& f : S.value("offence", Json::array())) {
        const Json t = f.value("tendencies", Json::object());
        tend[f.value("id", "")] = {t.value("passRate", 0.55), t.value("playAction", 0.2)};
    }
    for (const auto& [season, j] : w.committee.schemeSeasons) {
        const SeasonResult* sr = result_of(w, season);
        if (!sr || !j.contains("teams") || j.at("teams").empty()) continue; // finished seasons only
        EraSeason r;
        r.season = season;
        const double n = static_cast<double>(j.at("teams").size());
        double pass = 0, pa = 0, man = 0;
        for (const auto& [team, fam] : j.at("teams").items()) {
            const std::string o = fam[0].get<std::string>(), d = fam[1].get<std::string>();
            r.offence[o] += 1.0 / n;
            r.defence[d] += 1.0 / n;
            const auto t = tend.count(o) ? tend.at(o) : std::make_pair(0.55, 0.2);
            pass += t.first / n;
            pa += t.second / n;
            man += family_man_rate(S, d) / n;
        }
        long long pts = 0, g = 0;
        for (const auto& x : sr->results) { pts += x.homeScore + x.awayScore; g += 2; }
        if (g) r.style["points"] = static_cast<double>(pts) / g;
        // the sim's counts when it played the season, else the scheme mix's tendencies
        double op = 0, orun = 0, opa = 0;
        if (auto a = w.analytics.teams.find(season); a != w.analytics.teams.end())
            for (const auto& [t, ts] : a->second) {
                op += at(ts.c, TC::off_pass);
                orun += at(ts.c, TC::off_run);
                opa += at(ts.c, TC::play_action);
            }
        r.style["passRate"] = op + orun > 0 ? op / (op + orun) : pass;
        r.style["playAction"] = op > 0 ? opa / op : pa;
        r.style["manRate"] = man;
        rows.push_back(std::move(r));
    }
    return rows;
}

std::vector<SchemeEra> all_eras(const World& w)
{
    const Json& E = EJ(w);
    const Json& S = SJ(w);
    const Json H = E.value("setHistory", Json::object());
    const std::string current = H.value("current", "transition");
    std::string running;
    int runningFrom = 0;
    std::vector<SchemeEra> out;
    for (const auto& x : H.value("eras", Json::array())) {
        SchemeEra e;
        e.key = x.value("key", "");
        e.from = x.value("from", 0);
        e.to = x.value("to", Json()).is_number() ? x.at("to").get<int>() : 0;
        e.seeded = true;
        const auto [side, fam] = split_key(e.key);
        e.name = replace_all(x.value("name", e.key), "{label}", side == "offence" || side == "defence" ? short_label(E, S, side, fam) : fam);
        e.plural = x.value("plural", true);
        // the set history's last era still running carries on into the save (a family era; detected below)
        if (e.key == current && e.to == 0 && e.key.rfind("style:", 0) != 0) { running = e.key; runningFrom = e.from; continue; }
        if (e.to == 0) continue; // a running style era can't carry on (no baseline): the league starts in transition
        out.push_back(e);
    }
    for (auto& e : detect_eras(E, S, era_seasons(w), running, runningFrom)) {
        if (e.carried) // keep the set history's own name for the era it carries on
            for (const auto& x : H.value("eras", Json::array()))
                if (x.value("key", "") == e.key && x.value("from", 0) == e.from) {
                    const auto [side, fam] = split_key(e.key);
                    e.name = replace_all(x.value("name", e.name), "{label}", short_label(E, S, side, fam));
                    e.plural = x.value("plural", e.plural);
                }
        out.push_back(e);
    }
    return out;
}

const SchemeEra* era_of_season(const std::vector<SchemeEra>& eras, int season)
{
    const SchemeEra* best = nullptr;
    for (const auto& e : eras)
        if (e.from <= season && (e.to == 0 || e.to >= season) && (!best || e.from < best->from)) best = &e;
    return best;
}

// ---------------------------------------------------------------- news

void eras_season_end(World& w)
{
    const Json& N = EJ(w).at("news");
    for (const auto& e : all_eras(w)) {
        if (e.seeded) continue; // the set history's eras: already history
        const std::string id = e.key + "@" + std::to_string(e.from);
        const Json data = {{"key", e.key}, {"from", e.from}, {"to", e.to}, {"group", N.value("group", "results_awards")}, {"title", era_title(e)}};
        auto it = w.erasKnown.find(id);
        if (it == w.erasKnown.end()) {
            // a new era (the set history's running era carried on was named long ago: no start line)
            if (!e.carried)
                league_event(w, "era", replace_all(replace_all(N.value("start", "{era}"), "{era}", e.name), "{from}", std::to_string(e.from)), data);
            it = w.erasKnown.emplace(id, 0).first; // started (and perhaps ended) since the last read: the end line below
        }
        if (it->second == 0 && e.to != 0) {
            it->second = e.to;
            std::string t = replace_all(replace_all(N.value("end", "{era}"), "{era}", e.name), "{be}", e.plural ? "are" : "is");
            const std::string at = replace_all(replace_all(N.value("endAt", ""), "{from}", std::to_string(e.from)), "{to}", std::to_string(e.to));
            if (!at.empty()) t += " " + at;
            league_event(w, "era", t, data);
        }
    }
}

// ---------------------------------------------------------------- the era index

double era_index(const World& w, const std::string& playerId, int season, const std::string& stat)
{
    const Json* def = stat_def(w, stat);
    if (!def) return -1;
    IndexCtx ctx(w);
    return ctx.index(playerId, season, *def);
}

namespace {

Json index_card(IndexCtx& ctx, const std::string& pid, int from = 0, int to = 1 << 30)
{
    const World& w = ctx.w;
    Json seasons = Json::object(), career = Json::object(), labels = Json::object();
    std::map<std::string, std::pair<double, double>> acc; // stat -> sum index x games, games
    for (const auto& [season, players] : w.analytics.players) {
        if (season < from || season > to || !players.count(pid)) continue;
        Json row = Json::object();
        for (const auto& def : EJ(w).at("index").at("stats")) {
            const double x = ctx.index(pid, season, def);
            if (x < 0) continue;
            const std::string id = def.value("id", "");
            row[id] = std::round(x);
            const double g = games_of(w, pid, season);
            acc[id].first += x * g;
            acc[id].second += g;
        }
        if (!row.empty()) seasons[std::to_string(season)] = row;
    }
    for (const auto& [id, a] : acc)
        if (a.second > 0) career[id] = std::round(a.first / a.second);
    for (const auto& def : EJ(w).at("index").at("stats")) labels[def.value("id", "")] = def.value("label", "");
    return {{"seasons", seasons}, {"career", career}, {"labels", labels}};
}

} // namespace

Json era_index_card(const World& w, const std::string& playerId)
{
    IndexCtx ctx(w);
    Json c = index_card(ctx, playerId);
    c["note"] = "100 = his era's league average (120 = 20 % better); the sim's box scores only";
    return c;
}

std::map<std::string, double> era_index_centres(const World& w, const std::string& stat)
{
    std::map<std::string, double> out;
    const Json* def = stat_def(w, stat);
    if (!def) return out;
    IndexCtx ctx(w);
    std::map<std::string, std::pair<double, int>> acc;
    for (const auto& [season, players] : w.analytics.players) {
        const SchemeEra* e = era_of_season(ctx.eras, season);
        const std::string id = e ? e->key + "@" + std::to_string(e->from) : "transition@" + std::to_string(season);
        for (const auto& [pid, ps] : players) {
            const double x = ctx.index(pid, season, *def);
            if (x < 0) continue;
            acc[id].first += x;
            acc[id].second += 1;
        }
    }
    for (const auto& [id, a] : acc)
        if (a.second > 0) out[id] = a.first / a.second;
    return out;
}

// ---------------------------------------------------------------- the almanac's Eras page

Json era_view(const World& w)
{
    const Json& E = EJ(w);
    const Json& S = SJ(w);
    const Json& P = E.value("page", Json::object());
    IndexCtx ctx(w);
    const std::vector<SchemeEra>& eras = ctx.eras;
    const std::vector<EraSeason> rows = era_seasons(w);
    Json j;
    j["setHistory"] = {{"mixByDecade", E.value("setHistory", Json::object()).value("mixByDecade", Json::object())},
                       {"current", E.value("setHistory", Json::object()).value("current", "transition")}};
    // the timeline, season by season
    Json tl = Json::array();
    for (const auto& r : rows) {
        Json running = Json::array();
        for (const auto& e : eras)
            if (e.from <= r.season && (e.to == 0 || e.to >= r.season)) running.push_back(e.key);
        Json x = {{"season", r.season}, {"offence", r.offence}, {"defence", r.defence}, {"style", r.style}, {"eras", running}, {"transition", running.empty()}};
        if (!w.userTeam.empty()) {
            const std::string o = family_of(w, w.userTeam, r.season, true), d = family_of(w, w.userTeam, r.season, false);
            if (!o.empty()) x["you"] = {{"offence", o}, {"defence", d}};
        }
        if (const SeasonResult* sr = result_of(w, r.season)) x["champion"] = sr->bracket.champion;
        tl.push_back(x);
    }
    j["timeline"] = tl;
    // each era
    const Json& entries = w.dir.cached("league/committee.json").value("entries", Json::array());
    const int minSeason = rows.empty() ? 1 << 30 : rows.front().season, maxSeason = rows.empty() ? -1 : rows.back().season;
    Json list = Json::array();
    for (const auto& e : eras) {
        const auto [kind, rest] = split_key(e.key);
        const bool family = kind == "offence" || kind == "defence";
        const bool off = kind != "defence";
        Json v = {{"key", e.key}, {"kind", family ? kind : std::string("style")}, {"name", e.name}, {"title", era_title(e)},
                  {"from", e.from}, {"to", e.to}, {"running", e.to == 0}, {"seeded", e.seeded}};
        if (family) v["family"] = {{"id", rest}, {"label", family_label(S, kind, rest)}};
        const int a = std::max(e.from, minSeason), b = std::min(e.to ? e.to : maxSeason, maxSeason);
        // champions, defining teams
        Json champs = Json::array();
        std::map<std::string, std::array<double, 3>> rec; // team -> wins, games, seasons in it
        int seasonsIn = 0;
        for (int s = a; s <= b; ++s) {
            const SeasonResult* sr = result_of(w, s);
            if (!sr) continue;
            ++seasonsIn;
            if (!sr->bracket.champion.empty())
                champs.push_back({{"season", s}, {"team", sr->bracket.champion}, {"offence", family_of(w, sr->bracket.champion, s, true)},
                                  {"defence", family_of(w, sr->bracket.champion, s, false)}});
            for (const auto& t : sr->standings.teams) {
                if (family && family_of(w, t.teamId, s, off) != rest) continue;
                auto& r = rec[t.teamId];
                r[0] += t.w + 0.5 * t.t;
                r[1] += t.w + t.l + t.t;
                r[2] += 1;
            }
        }
        v["champions"] = champs;
        std::vector<std::pair<double, std::string>> teams;
        for (const auto& [t, r] : rec)
            if (r[1] > 0 && r[2] >= P.value("minShareOfSeasons", 0.5) * seasonsIn) teams.push_back({r[0] / r[1], t});
        std::sort(teams.begin(), teams.end(), [](const auto& x, const auto& y) { return x.first != y.first ? x.first > y.first : x.second < y.second; });
        if (teams.size() > static_cast<std::size_t>(P.value("definingTeams", 3))) teams.resize(static_cast<std::size_t>(P.value("definingTeams", 3)));
        Json defining = Json::array(), coaches = Json::array();
        std::set<std::string> seenCoach;
        for (const auto& [ws, t] : teams) {
            defining.push_back({{"team", t}, {"winShare", std::round(ws * 1000) / 1000}, {"seasons", static_cast<int>(rec.at(t)[2])}});
            // the coaches who led it: the head coach and (a family era) the side's coordinator, by seasons in charge
            std::vector<std::string> roles = {"Head coach"};
            if (family) roles.push_back(off ? "Offensive coordinator" : "Defensive coordinator");
            for (const auto& role : roles) {
                std::map<std::string, int> by;
                for (int s = a; s <= b; ++s)
                    if (!family || family_of(w, t, s, off) == rest)
                        if (const Staff* c = coach_in(w, t, role, s)) by[c->id]++;
                for (const auto& [id, n] : by) {
                    if (seenCoach.count(id + role)) continue;
                    seenCoach.insert(id + role);
                    const Staff* c = nullptr;
                    for (const auto& s : w.st.staff)
                        if (s.id == id) c = &s;
                    coaches.push_back({{"id", id}, {"name", c ? c->name() : id}, {"role", role}, {"team", t}, {"seasons", n}});
                }
            }
        }
        v["definingTeams"] = defining;
        v["coaches"] = coaches;
        // the rule changes inside it (#18)
        Json rules = Json::array();
        for (const auto& ch : w.committee.changes)
            if (ch.effective >= e.from && (e.to == 0 || ch.effective <= e.to)) {
                std::string name = ch.entry;
                for (const auto& en : entries)
                    if (en.value("id", "") == ch.entry) name = en.value("name", ch.entry);
                rules.push_back({{"entry", ch.entry}, {"name", name}, {"effective", ch.effective}});
            }
        v["ruleChanges"] = rules;
        // the stars of its style: honours on the era's clubs (a family era: while they ran it), with their era index
        std::vector<std::tuple<int, std::string, std::string>> stars; // score, id, team
        for (const auto& [pid, f] : w.files) {
            int score = 0;
            std::map<std::string, int> teamsOf;
            for (const auto& sl : f.seasons) {
                if (sl.season < a || sl.season > b) continue;
                if (family && family_of(w, sl.teamId, sl.season, off) != rest) continue;
                const int sc = 2 * (sl.allPro > 0) + (sl.proBowl > 0 && sl.allPro == 0);
                score += sc;
                if (sc) teamsOf[sl.teamId] += sc;
            }
            if (score <= 0) continue;
            std::string team;
            int bestN = 0;
            for (const auto& [t, n] : teamsOf)
                if (n > bestN) { bestN = n; team = t; }
            stars.push_back({score, pid, team});
        }
        std::sort(stars.begin(), stars.end(), [](const auto& x, const auto& y) { return std::get<0>(x) != std::get<0>(y) ? std::get<0>(x) > std::get<0>(y) : std::get<1>(x) < std::get<1>(y); });
        if (stars.size() > static_cast<std::size_t>(P.value("stars", 5))) stars.resize(static_cast<std::size_t>(P.value("stars", 5)));
        Json sj = Json::array();
        for (const auto& [score, pid, team] : stars) {
            const Player* p = w.player(pid);
            Json x = {{"id", pid}, {"name", p ? p->name() : pid}, {"team", team}, {"honours", score}};
            const Json card = index_card(ctx, pid, a, b);
            if (!card.at("career").empty()) x["eraIndex"] = card.at("career");
            sj.push_back(x);
        }
        v["stars"] = sj;
        // your seasons on the same line
        if (!w.userTeam.empty() && seasonsIn > 0) {
            std::map<std::string, int> mine;
            for (int s = a; s <= b; ++s) {
                const std::string f = family_of(w, w.userTeam, s, off);
                if (!f.empty()) mine[f]++;
            }
            if (!mine.empty()) {
                auto top = std::max_element(mine.begin(), mine.end(), [](const auto& x, const auto& y) { return x.second < y.second; });
                const Json& Y = E.value("yourLine", Json::object());
                const std::string tpl = !family ? Y.value("during", "You ran {yours} during {era}")
                                        : top->first == rest ? Y.value("with", "You ran {yours} with {era}")
                                                             : Y.value("against", "You ran {yours} against {era}");
                v["yourLine"] = replace_all(replace_all(tpl, "{yours}", short_label(E, S, off ? "offence" : "defence", top->first)), "{era}", e.name);
            }
        }
        list.push_back(v);
    }
    j["eras"] = list;
    return j;
}

} // namespace fmgmt
