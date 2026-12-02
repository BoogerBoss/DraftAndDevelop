// The data hub's reads (#14 Part C; hub.h).
#include "footballmgmt/hub.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/world.h"

namespace fmgmt {

std::vector<int> hub_seasons(const World& w)
{
    std::vector<int> out;
    for (const auto& [s, m] : w.analytics.teams)
        if (!m.empty()) out.push_back(s);
    for (const auto& [s, m] : w.analytics.players)
        if (!m.empty() && std::find(out.begin(), out.end(), s) == out.end()) out.push_back(s);
    std::sort(out.rbegin(), out.rend());
    return out;
}

int hub_games_in(const World& w, int season)
{
    const auto it = w.analytics.teams.find(season);
    if (it == w.analytics.teams.end() || it->second.empty()) return 0;
    std::vector<int> g;
    for (const auto& [id, t] : it->second) g.push_back(static_cast<int>(std::lround(at(t.c, TC::games))));
    std::sort(g.begin(), g.end());
    return g[g.size() / 2];
}

int hub_default_season(const World& w)
{
    const std::vector<int> seasons = hub_seasons(w);
    if (seasons.empty()) return w.year.season;
    const int now = std::max(w.year.season, seasons.front());
    if (hub_games_in(w, now) >= kHubOpenGames) return now;
    for (int s : seasons)
        if (s < now && hub_games_in(w, s) > 0) return s; // last season's numbers while this one fills in
    return seasons.front();
}

AnPercentiles hub_percentiles(const World& w, int season)
{
    if (w.analytics.now.season == season && !w.analytics.now.pct.empty()) return w.analytics.now;
    return analytics_percentiles_of(w, season, -1);
}

std::string hub_block(const MetricDef& m, bool qualified)
{
    if (m.team) return m.group == "Coaching" ? "Coaching" : m.band == "Luck" ? "Luck" : m.better == "style" ? "Tendencies" : "Efficiency";
    if (!qualified) return "Small sample";
    return m.id == "war" ? "Value" : m.better == "style" ? "Style" : "Efficiency";
}

const std::vector<std::string>& hub_player_blocks()
{
    static const std::vector<std::string> b = {"Style", "Efficiency", "Value", "Small sample"};
    return b;
}

const std::vector<std::string>& hub_team_blocks()
{
    static const std::vector<std::string> b = {"Efficiency", "Tendencies", "Luck", "Coaching"};
    return b;
}

std::vector<HubRow> hub_leaderboard(const World& w, const AnPercentiles& P, const MetricDef& m, int season,
                                    const std::string& group, bool unqualified)
{
    const int mi = an_metric_index(w, m.id);
    std::vector<HubRow> rows;
    if (mi < 0) return rows;
    const std::size_t k = static_cast<std::size_t>(mi);
    const auto ps = w.analytics.players.find(season);
    const auto ts = w.analytics.teams.find(season);
    for (const auto& [id, vals] : P.val) {
        if (k >= vals.size() || std::isnan(vals[k])) continue;
        HubRow r;
        r.id = id;
        r.value = vals[k];
        r.pct = P.pct.at(id)[k];
        r.rank = P.rank.at(id)[k];
        r.of = P.of.at(id)[k];
        r.qualified = r.pct >= 0;
        if (m.team) {
            if (id.rfind("team:", 0) != 0) continue;
            r.team = id.substr(5);
            r.group = "team";
            if (ts != w.analytics.teams.end())
                if (const auto t = ts->second.find(r.team); t != ts->second.end()) r.sample = an_team_metric(w, m, t->second.c, r.team, season).sample;
        } else {
            if (id.rfind("team:", 0) == 0) continue;
            r.group = an_group_of(w, id);
            if (std::find(m.who.begin(), m.who.end(), r.group) == m.who.end()) continue;
            if (!group.empty() && r.group != group) continue;
            if (ps != w.analytics.players.end())
                if (const auto p = ps->second.find(id); p != ps->second.end()) {
                    r.team = p->second.team;
                    r.sample = an_player_metric(w, m, p->second.c, id, season).sample;
                }
        }
        if (!r.qualified && !unqualified) continue;
        rows.push_back(std::move(r));
    }
    // qualified first: by rank across groups (the percentile, then the value), then the rest by their sample
    const bool high = m.better != "low";
    std::stable_sort(rows.begin(), rows.end(), [&](const HubRow& a, const HubRow& b) {
        if (a.qualified != b.qualified) return a.qualified;
        if (!a.qualified) return a.sample > b.sample;
        if (a.value != b.value) return high ? a.value > b.value : a.value < b.value;
        return a.id < b.id;
    });
    return rows;
}

PCounts hub_career(const World& w, const std::string& playerId)
{
    PCounts c{};
    for (const auto& [s, m] : w.analytics.players)
        if (const auto it = m.find(playerId); it != m.end())
            for (std::size_t i = 0; i < c.size(); ++i) c[i] += it->second.c[i];
    return c;
}

std::vector<int> hub_player_seasons(const World& w, const std::string& playerId)
{
    std::vector<int> out;
    for (const auto& [s, m] : w.analytics.players)
        if (m.count(playerId)) out.push_back(s);
    return out;
}

namespace {

struct RecordStat {
    const char* name;
    PC count;
};
const std::vector<RecordStat>& record_stats()
{
    static const std::vector<RecordStat> v = {
        {"Passing yards", PC::pass_yards}, {"Passing touchdowns", PC::pass_td}, {"Completions", PC::completions},
        {"Rushing yards", PC::rush_yards}, {"Rushing touchdowns", PC::rush_td}, {"Receiving yards", PC::rec_yards},
        {"Receptions", PC::receptions}, {"Receiving touchdowns", PC::rec_td}, {"Tackles", PC::tackles},
        {"Sacks", PC::sacks}, {"Interceptions", PC::interceptions}, {"Field goals made", PC::fg_made},
    };
    return v;
}

} // namespace

std::vector<HubRecord> hub_records(const World& w, bool game, const std::string& team)
{
    std::vector<HubRecord> out;
    for (const RecordStat& st : record_stats()) {
        HubRecord best;
        best.stat = st.name;
        best.game = game;
        // ties keep the first (the earliest season, then the earliest week, then the player id)
        for (const auto& [season, m] : w.analytics.players)
            for (const auto& [id, ps] : m) {
                if (!game) {
                    if (!team.empty() && ps.team != team) continue;
                    const double v = at(ps.c, st.count);
                    if (v > best.value) best = {st.name, false, id, ps.team, season, 0, "", v};
                    continue;
                }
                for (const AnGameRow& g : ps.log) {
                    if (!team.empty() && g.team != team) continue;
                    const double v = at(g.c, st.count);
                    if (v > best.value) best = {st.name, true, id, g.team, season, g.week, g.opp, v};
                }
            }
        if (best.value > 0) out.push_back(best);
    }
    return out;
}

std::string hub_subject_team(const World& w, const std::string& subject)
{
    if (subject.rfind("team:", 0) == 0) return subject.substr(5);
    const Player* p = w.player(subject);
    return p ? p->teamId : "";
}

std::vector<const Tidbit*> hub_tidbits(const World& w, const std::string& viewer, const std::string& subjectTeam,
                                       const std::string& subject, const std::string& tag)
{
    std::vector<const Tidbit*> out;
    for (const Tidbit& t : w.analytics.tidbits) {
        if (!(t.team == viewer || (t.team.empty() && t.where == "writer"))) continue; // another club's reports are its own
        if (!subject.empty() && t.subject != subject) continue;
        if (!tag.empty() && t.tag != tag) continue;
        if (!subjectTeam.empty() && hub_subject_team(w, t.subject) != subjectTeam) continue;
        out.push_back(&t);
    }
    std::stable_sort(out.begin(), out.end(), [](const Tidbit* a, const Tidbit* b) {
        return a->season != b->season ? a->season > b->season : a->week > b->week;
    });
    return out;
}

std::vector<const Tidbit*> hub_report(const World& w, const std::string& viewer, const std::string& where,
                                      const std::string& subjectTeam, int* week)
{
    // the newest (season, week) with any of this report's tidbits
    int bestSeason = -1, bestWeek = -1;
    for (const Tidbit& t : w.analytics.tidbits) {
        if (t.team != viewer || t.where != where) continue;
        if (!subjectTeam.empty() && hub_subject_team(w, t.subject) != subjectTeam) continue;
        if (t.season > bestSeason || (t.season == bestSeason && t.week > bestWeek)) {
            bestSeason = t.season;
            bestWeek = t.week;
        }
    }
    std::vector<const Tidbit*> out;
    if (week) *week = bestWeek < 0 ? 0 : bestWeek;
    if (bestSeason < 0) return out;
    for (const Tidbit& t : w.analytics.tidbits)
        if (t.team == viewer && t.where == where && t.season == bestSeason && t.week == bestWeek &&
            (subjectTeam.empty() || hub_subject_team(w, t.subject) == subjectTeam))
            out.push_back(&t);
    return out;
}

namespace {

int count_index(const std::string& name)
{
    for (int i = 0; i < kPlayerCounts; ++i)
        if (name == player_count_name(i)) return i;
    return -1;
}

} // namespace

const std::vector<HubStat>& hub_stats(const World& w)
{
    static std::vector<HubStat> out;
    static std::size_t forDefs = static_cast<std::size_t>(-1);
    if (forDefs == an_metrics(w).size()) return out;
    out.clear();
    static const std::vector<std::pair<const char*, const char*>> box = {
        {"pass_yards", "Passing yards"}, {"pass_td", "Passing touchdowns"}, {"ints_thrown", "Interceptions thrown"},
        {"rush_yards", "Rushing yards"}, {"rush_td", "Rushing touchdowns"}, {"receptions", "Receptions"},
        {"rec_yards", "Receiving yards"}, {"rec_td", "Receiving touchdowns"}, {"tackles", "Tackles"}, {"sacks", "Sacks"},
        {"pressures", "Pressures"}, {"interceptions", "Interceptions"}, {"pass_breakups", "Passes broken up"},
        {"fg_made", "Field goals made"}, {"games", "Games"}, {"snaps", "Snaps"}};
    for (const auto& [k, n] : box) out.push_back({std::string("c:") + k, n, "Box score", false, k == std::string("ints_thrown")});
    for (const MetricDef& m : an_metrics(w))
        if (!m.team) out.push_back({"m:" + m.id, m.name, m.group, true, m.better == "low"});
    forDefs = an_metrics(w).size();
    return out;
}

bool hub_stat_value(const World& w, const AnPercentiles& P, int season, const std::string& playerId, const std::string& key,
                    double& value, float& pct)
{
    pct = -1;
    if (key.rfind("m:", 0) == 0) {
        const int mi = an_metric_index(w, key.substr(2));
        const auto it = P.val.find(playerId);
        if (mi < 0 || it == P.val.end()) return false;
        const float v = it->second[static_cast<std::size_t>(mi)];
        if (std::isnan(v)) return false;
        value = v;
        pct = P.pct.at(playerId)[static_cast<std::size_t>(mi)];
        return true;
    }
    if (key.rfind("c:", 0) == 0) {
        const int ci = count_index(key.substr(2));
        const auto ps = w.analytics.players.find(season);
        if (ci < 0 || ps == w.analytics.players.end()) return false;
        const auto it = ps->second.find(playerId);
        if (it == ps->second.end()) return false;
        value = it->second.c[static_cast<std::size_t>(ci)];
        return true;
    }
    return false;
}

bool hub_passes(const World& w, const AnPercentiles& P, int season, const std::string& playerId, const HubFilter& f)
{
    if (!f.on()) return true;
    double v = 0;
    float pct = -1;
    if (!hub_stat_value(w, P, season, playerId, f.key, v, pct)) return false;
    if (f.minPct >= 0) return pct >= f.minPct;
    return f.atMost ? v <= f.min : v >= f.min;
}

} // namespace fmgmt
