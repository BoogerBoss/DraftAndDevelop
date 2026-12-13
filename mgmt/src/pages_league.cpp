// League's pages (plan step 6, batch 4): Standings, Schedule and results, Stats, Advanced, News. Moved from the UI
// prototype's screens (tools/proto: standings_screen, schedule, dh_stats, dh_advanced, news).

#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <set>
#include <tuple>

#include "footballmgmt/analytics.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/sim_bridge.h"
#include "footballmgmt/standings.h"
#include "pages_stats.h"

namespace fmgmt::ui::pg {

// The standings by conference and division (compact: your division only, record and pct), then the playoffs.
void standings_blocks(const GameSession& s, Page& p, bool compact)
{
    const World& w = s.w();
    const std::string me = s.team();
    const Standings st = s.standings_now();
    for (const auto& conf : w.L.conferences) {
        if (!compact) p.blocks.push_back(text_block(conf.name, {}));
        for (const auto& div : w.L.divisions) {
            if (div.conferenceId != conf.id) continue;
            if (compact && std::find(div.teams.begin(), div.teams.end(), me) == div.teams.end()) continue;
            Block t = table_block("", {col(div.name, compact ? 260.f : 320.f), col("W-L-T", 90, true), col("Pct", 80, true)});
            if (!compact)
                for (const char* c : {"PF", "PA", "Div", "Conf", "Seed"}) t.cols.push_back(col(c, 80, true));
            std::vector<const TeamRecord*> rows;
            for (const auto& r : st.teams)
                if (std::find(div.teams.begin(), div.teams.end(), r.teamId) != div.teams.end()) rows.push_back(&r);
            std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->divRank && b->divRank ? a->divRank < b->divRank : a->pct() > b->pct(); });
            for (const TeamRecord* r : rows) {
                const bool mine = r->teamId == me;
                std::vector<Cell> row{team_cell(w, r->teamId, "", mine ? Tone::Accent : Tone::Plain, mine), cell(fmt("%d-%d-%d", r->w, r->l, r->t)), cell(fmt("%.3f", r->pct()))};
                if (!compact) {
                    row.push_back(cell(std::to_string(r->pf)));
                    row.push_back(cell(std::to_string(r->pa)));
                    row.push_back(cell(fmt("%d-%d", r->divW, r->divL)));
                    row.push_back(cell(fmt("%d-%d", r->confW, r->confL)));
                    row.push_back(cell(r->seed ? std::to_string(r->seed) : ""));
                }
                for (auto& c : row) c.mark = mine;
                t.rows.push_back(row);
            }
            p.blocks.push_back(t);
        }
    }
    if (!compact && !w.history.empty() && w.history.back().season == w.year.season && w.history.back().complete) {
        const auto& b = w.history.back().bracket;
        Block t = text_block("Playoffs", {});
        for (const auto& r : b.rounds) {
            t.text.push_back(span(r.name, Tone::Accent, true));
            for (const auto& g : r.games) t.text.push_back(span(fmt("%s %d at %s %d", team_name(w, g.away).c_str(), g.awayScore, team_name(w, g.home).c_str(), g.homeScore)));
        }
        if (!b.champion.empty()) t.text.push_back(span("Champion: " + team_name(w, b.champion), Tone::Accent, true));
        p.blocks.push_back(t);
    }
}

namespace {

// ---- shared bits

// A box score opened from a list (arg box): Back, then the box. True when it was shown.
bool box_view(const GameSession& s, Page& p, const PageArgs& a)
{
    const std::string box = arg(a, "box");
    if (box.empty() || !s.engine().box(box)) return false;
    p.blocks.push_back(buttons_block({{"Back", "arg:box="}}));
    box_score_blocks(s, box, p);
    p.face = {{"Back", "arg:box="}};
    return true;
}

// The season row (C4: the default season, older ones, Career where it counts). Returns the season; career set when
// Career is picked.
int season_bar(const GameSession& s, Page& p, const PageArgs& a, bool careerOption, bool* career = nullptr)
{
    const World& w = s.w();
    const auto seasons = hub_seasons(w);
    const int def = hub_default_season(w);
    const std::string pick = arg(a, "season");
    const bool car = careerOption && pick == "career";
    int season = def;
    if (!car && !pick.empty()) {
        const int y = arg_int(a, "season", def);
        if (std::find(seasons.begin(), seasons.end(), y) != seasons.end()) season = y;
    }
    if (career) *career = car;
    if (seasons.empty()) return season;
    std::vector<Button> bs;
    for (std::size_t i = 0; i < seasons.size() && i < 6; ++i) bs.push_back({std::to_string(seasons[i]), fmt("arg:season=%d", seasons[i]), !car && seasons[i] == season});
    if (careerOption) bs.push_back({"Career", "arg:season=career", car});
    p.blocks.push_back(buttons_block(bs));
    const int now = seasons.front();
    if (season != now && !car && pick.empty())
        p.blocks.push_back(text_block("", {span(fmt("Last season's numbers: %d has %d game%s in (this season shows from its week %d).", now, hub_games_in(w, now),
                                                    hub_games_in(w, now) == 1 ? "" : "s", kHubOpenGames),
                                                Tone::Accent)}));
    return season;
}

} // namespace

// The team picker: < name > through the league (arg team; yours by default). Shared with the History page (M6).
std::string team_bar(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    std::string team = arg(a, "team", s.team());
    const auto& ts = w.L.teams;
    std::size_t i = 0;
    while (i < ts.size() && ts[i].id != team) ++i;
    if (i == ts.size()) {
        team = s.team();
        i = 0;
        while (i < ts.size() && ts[i].id != team) ++i;
    }
    const std::size_t n = ts.size();
    const std::string prev = ts[(i + n - 1) % n].id, next = ts[(i + 1) % n].id;
    Block badge = table_block("", {col("")}); // M7: the team's logo and name above the picker
    badge.header = false;
    Cell tc = team_cell(w, team, "", Tone::Plain, true);
    badge.rows.push_back({tc});
    badge.rowHeight = 40;
    p.blocks.push_back(badge);
    p.blocks.push_back(buttons_block({{"<", "arg:team=" + prev}, {team_name(w, team), "", true}, {">", "arg:team=" + next}, {"Yours", "arg:team=", team == s.team()}}));
    p.face = {{"Previous team", "arg:team=" + prev}, {"Next team", "arg:team=" + next}};
    return team;
}

namespace {

Button toggle(const std::string& label, const PageArgs& a, const std::string& key)
{
    const bool on = arg(a, key) == "1";
    return {label, "arg:" + key + "=" + (on ? "" : "1"), on};
}

Block muted(const std::string& t) { return text_block("", {span(t, Tone::Muted)}); }

std::string ordinal(int n)
{
    const int t = n % 100;
    const char* suf = (t >= 11 && t <= 13) ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return std::to_string(n) + suf;
}

Tone pct_tone(float pct, bool style) { return style ? Tone::Accent : pct >= 67 ? Tone::Good : pct <= 33 ? Tone::Bad : Tone::Warn; }

// A percentile cell: the bar and its number (an empty track below the sample).
Cell pct_cell(float pct, bool style)
{
    Cell c = cell(pct >= 0 ? fmt("%.0f", pct) : "", Tone::Muted);
    c.bar = pct >= 0 ? std::clamp(pct, 2.f, 100.f) / 100.0 : 0.0;
    c.barTone = pct_tone(pct, style);
    return c;
}

std::string split_label(const std::string& k)
{
    static const std::map<std::string, std::string> L = {
        {"home", "Home"}, {"away", "Away"}, {"q1", "1st quarter"}, {"q2", "2nd quarter"}, {"q3", "3rd quarter"}, {"q4", "4th quarter"},
        {"ot", "Overtime"}, {"d1", "1st down"}, {"d2", "2nd down"}, {"d3", "3rd down"}, {"d4", "4th down"}, {"redzone", "Red zone"},
        {"3rd:short", "3rd and short (1-3)"}, {"3rd:mid", "3rd and medium (4-6)"}, {"3rd:long", "3rd and long (7+)"},
        {"win", "In wins"}, {"loss", "In losses"}};
    if (const auto it = L.find(k); it != L.end()) return it->second;
    if (k.rfind("vs:", 0) == 0) return "vs " + k.substr(3);
    return k;
}

int split_order(const std::string& k)
{
    static const std::vector<std::string> o = {"home", "away", "q1", "q2", "q3", "q4", "ot", "d1", "d2", "d3", "d4", "3rd:short", "3rd:mid", "3rd:long", "redzone", "win", "loss"};
    const auto it = std::find(o.begin(), o.end(), k);
    return it == o.end() ? 100 : static_cast<int>(it - o.begin());
}

// ---- Standings, Schedule and results, News

void standings(const GameSession& s, Page& p)
{
    p.blocks.push_back(text_block("", {span("Standings", Tone::Plain, true), span("Division leaders first; seeds once the season has them.", Tone::Muted)}));
    standings_blocks(s, p, false);
}

void schedule(const GameSession& s, Page& p, const PageArgs& a)
{
    if (box_view(s, p, a)) return;
    const World& w = s.w();
    const int weeks = static_cast<int>(w.year.weekGames.size());
    p.blocks.push_back(text_block("", {span("Schedule and results", Tone::Plain, true)}));
    if (weeks == 0) {
        p.blocks.push_back(muted("No schedule yet."));
        return;
    }
    const int now = std::max(1, w.current_week());
    const int wk = std::clamp(arg_int(a, "week", now), 1, weeks);
    p.blocks.push_back(buttons_block({{"<", fmt("arg:week=%d", std::max(1, wk - 1)), false, wk > 1},
                                      {fmt("Week %d", wk), "", true},
                                      {">", fmt("arg:week=%d", std::min(weeks, wk + 1)), false, wk < weeks},
                                      {"This week", fmt("arg:week=%d", now), wk == now},
                                      {date_label(w.year.weekGames[static_cast<std::size_t>(wk - 1)]), ""}}));
    p.face = {{"Previous week", fmt("arg:week=%d", std::max(1, wk - 1))}, {"Next week", fmt("arg:week=%d", std::min(weeks, wk + 1))}};
    Block t = table_block("", {col("Away", 0), col("", 60, true), col("Home", 0), col("", 60, true), col("", 140)});
    t.empty = "No games this week.";
    for (const auto& g : w.season.schedule.games) {
        if (g.week != wk) continue;
        const GameResult* r = nullptr;
        for (const auto& x : w.season.results)
            if (x.gameId == g.id) r = &x;
        const bool ours = g.home == s.team() || g.away == s.team();
        const Tone tn = ours ? Tone::Accent : Tone::Plain;
        Cell box;
        if (r && s.engine().box(g.id)) box.buttons = {{"Box score", "arg:box=" + g.id}};
        std::vector<Cell> row{team_cell(w, g.away, "", tn, ours), cell(r ? std::to_string(r->awayScore) : "", tn, r && r->awayScore > r->homeScore),
                              team_cell(w, g.home, "at ", tn, ours), cell(r ? std::to_string(r->homeScore) : "", tn, r && r->homeScore > r->awayScore), box};
        for (auto& c : row) c.mark = ours;
        t.rows.push_back(row);
    }
    p.blocks.push_back(t);
}

void news(const GameSession& s, Page& p, const PageArgs& a)
{
    // M5 (roadmap 2026-12-12): the league's news through your filters (#118, remembered): groups, one team, your
    // division, your shortlists, who you follow; rumours carry their likelihood word; search by name
    const World& w = s.w();
    const NewsPrefs& np = s.news_prefs();
    p.blocks.push_back(text_block("", {span("News", Tone::Plain, true), span("Newest first; headlines lit. Your filters are remembered.", Tone::Muted)}));
    std::vector<Button> g{{"Everything", act({"news", "reset"}), np.groups.empty() && np.team.empty() && !np.myDivision && !np.shortlists && !np.following}};
    for (const auto& x : news_groups(w)) g.push_back({x.label, act({"news", "group", x.id}), np.groups.count(x.id) > 0});
    p.blocks.push_back(buttons_block(g, "Kinds"));
    p.blocks.push_back(buttons_block({{"Your team only", act({"news", "team", np.team == s.team() ? "" : s.team()}), np.team == s.team()},
                                      {"Your division", act({"news", "division", np.myDivision ? "0" : "1"}), np.myDivision},
                                      {"Your shortlists", act({"news", "shortlists", np.shortlists ? "0" : "1"}), np.shortlists},
                                      {"Who you follow", act({"news", "following", np.following ? "0" : "1"}), np.following}},
                                     "Whose"));
    const std::string q = arg(a, "q");
    if (!q.empty()) {
        Block h = table_block("Search: " + q, {col("Found"), col("", 0)});
        for (const auto& x : s.search(q)) h.rows.push_back({cell(x.text), cell(x.group, Tone::Muted)});
        h.empty = "Nothing found.";
        p.blocks.push_back(h);
    }
    Block t = table_block("", {col("Date", 130), col("Team", 70), col("Headline", 0)});
    t.empty = "No news through these filters.";
    for (const auto& it : s.news(200)) {
        const bool head = it.tier == "headline";
        t.rows.push_back({cell(date_label(it.day), Tone::Muted), cell(it.team, it.team == s.team() ? Tone::Accent : Tone::Plain),
                          cell((it.rumour ? "Rumour (" + it.word + "): " : "") + it.headline, it.rumour ? Tone::Muted : head ? Tone::Accent : Tone::Plain, head)});
    }
    p.blocks.push_back(t);
}

// ---- Stats (C1/C2): Leaders, Team stats, Splits, Game logs, Records, Box scores

void leaders(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    p.blocks.push_back(muted("League leaders from the sim's games. Rates need half the leader's volume to qualify."));
    bool career = false;
    const int season = season_bar(s, p, a, true, &career);
    const bool mine = arg(a, "mine") == "1", po = arg(a, "po") == "1";
    p.blocks.push_back(buttons_block({toggle("Your team only", a, "mine"), toggle("Playoffs too", a, "po")}));
    std::map<std::string, std::pair<std::string, fsim::StatLine>> tot;
    for (const auto& [id, b] : s.engine().boxes) {
        if ((!career && b.season != season) || (b.playoff && !po)) continue;
        for (std::size_t side = 0; side < 2; ++side)
            for (const auto& pl : b.players[side]) {
                if (pl.playerId.empty()) continue;
                auto& t = tot[pl.playerId];
                t.first = side == 0 ? b.home : b.away;
                add_stat_line(t.second, pl.line);
            }
    }
    if (tot.empty()) {
        p.blocks.push_back(muted("No sim games yet."));
        return;
    }
    p.side = 0.5f;
    int k = 0;
    for (const auto& c : leader_cats()) {
        int most = 0;
        if (c.volume)
            for (const auto& [id, t] : tot) most = std::max(most, c.volume(t.second));
        std::vector<std::tuple<double, std::string, std::string>> list;
        for (const auto& [id, t] : tot) {
            if (mine && t.first != s.team()) continue;
            if (c.volume && (c.volume(t.second) == 0 || c.volume(t.second) * 2 < most)) continue;
            const double v = c.value(t.second);
            if (v > 0) list.push_back({v, id, t.first});
        }
        std::stable_sort(list.begin(), list.end(), [](const auto& x, const auto& y) { return std::get<0>(x) > std::get<0>(y); });
        Block t = table_block(c.name, {col("#", 34, true), col("Player", 0), col("Team", 60), col("", 70, true)}, k % 2);
        t.empty = "-";
        for (std::size_t i = 0; i < list.size() && i < 10; ++i) {
            const auto& [v, id, team] = list[i];
            const bool ours = team == s.team();
            t.rows.push_back({cell(std::to_string(i + 1), Tone::Muted), player_cell(w, id, true), cell(team, ours ? Tone::Accent : Tone::Muted),
                              cell(c.decimal ? fmt("%.1f", v) : fmt("%.0f", v), Tone::Plain, true)});
        }
        p.blocks.push_back(t);
        ++k;
    }
}

void team_stats(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    p.blocks.push_back(muted("Team stats from the sim's games, a game each; the league rank under each (1st = best)."));
    const int season = season_bar(s, p, a, false);
    const bool po = arg(a, "po") == "1";
    struct T {
        int g = 0, w = 0, l = 0, t = 0, pf = 0, pa = 0, yds = 0, pass = 0, rush = 0, allowed = 0, to = 0, take = 0, third = 0, thirdAtt = 0, pen = 0;
        double top = 0;
    };
    std::map<std::string, T> by;
    for (const auto& [id, b] : s.engine().boxes) {
        if (b.season != season || (b.playoff && !po)) continue;
        for (std::size_t side = 0; side < 2; ++side) {
            const auto& us_ = b.stats[side];
            const auto& op = b.stats[1 - side];
            T& t = by[side == 0 ? b.home : b.away];
            t.g++;
            const int us = b.score[side], them = b.score[1 - side];
            (us > them ? t.w : us < them ? t.l : t.t)++;
            t.pf += us;
            t.pa += them;
            t.pass += us_.pass_yards;
            t.rush += us_.rush_yards;
            t.yds += us_.pass_yards + us_.rush_yards;
            t.allowed += op.pass_yards + op.rush_yards;
            t.to += us_.interceptions + us_.fumbles_lost;
            t.take += op.interceptions + op.fumbles_lost;
            t.third += us_.third_conv;
            t.thirdAtt += us_.third_att;
            t.pen += us_.penalty_yards;
            t.top += static_cast<double>(us_.possession_time);
        }
    }
    struct C {
        const char* head;
        bool low;
        double (*v)(const T&);
        const char* f;
    };
    static const C cols[] = {
        {"Pts/G", false, [](const T& t) { return double(t.pf) / t.g; }, "%.1f"},
        {"Allowed", true, [](const T& t) { return double(t.pa) / t.g; }, "%.1f"},
        {"Yds/G", false, [](const T& t) { return double(t.yds) / t.g; }, "%.1f"},
        {"Pass", false, [](const T& t) { return double(t.pass) / t.g; }, "%.1f"},
        {"Rush", false, [](const T& t) { return double(t.rush) / t.g; }, "%.1f"},
        {"Yds allowed", true, [](const T& t) { return double(t.allowed) / t.g; }, "%.1f"},
        {"Giveaways", true, [](const T& t) { return double(t.to); }, "%.0f"},
        {"Takeaways", false, [](const T& t) { return double(t.take); }, "%.0f"},
        {"3rd down", false, [](const T& t) { return t.thirdAtt ? 100.0 * t.third / t.thirdAtt : 0.0; }, "%.0f%%"},
        {"Pen yds/G", true, [](const T& t) { return double(t.pen) / t.g; }, "%.1f"},
        {"TOP/G", false, [](const T& t) { return t.top / t.g / 60.0; }, "%.1f"},
    };
    constexpr int nc = static_cast<int>(sizeof cols / sizeof cols[0]);
    const int sortBy = std::clamp(arg_int(a, "sort", 0), 0, nc - 1);
    std::vector<Button> sb{toggle("Playoffs too", a, "po")};
    for (int c = 0; c < nc; ++c) sb.push_back({cols[c].head, fmt("arg:sort=%d", c), c == sortBy});
    p.blocks.push_back(buttons_block(sb, "Sort by"));
    p.face = {{"Sort: previous", fmt("arg:sort=%d", (sortBy + nc - 1) % nc)}, {"Sort: next", fmt("arg:sort=%d", (sortBy + 1) % nc)}};
    if (by.empty()) {
        p.blocks.push_back(muted("No sim games yet."));
        return;
    }
    std::vector<std::pair<std::string, T>> rows(by.begin(), by.end());
    std::map<std::string, std::array<int, nc>> rank;
    for (int c = 0; c < nc; ++c) {
        std::vector<std::pair<double, std::string>> v;
        for (const auto& [team, t] : rows) v.push_back({cols[c].low ? -cols[c].v(t) : cols[c].v(t), team});
        std::stable_sort(v.begin(), v.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
        for (std::size_t i = 0; i < v.size(); ++i) rank[v[i].second][static_cast<std::size_t>(c)] = static_cast<int>(i) + 1;
    }
    std::stable_sort(rows.begin(), rows.end(), [&](const auto& x, const auto& y) { return rank[x.first][static_cast<std::size_t>(sortBy)] < rank[y.first][static_cast<std::size_t>(sortBy)]; });
    Block t = table_block("", {col("Team", 0), col("Record", 70, true)});
    for (int c = 0; c < nc; ++c) t.cols.push_back(col(cols[c].head, 96, true));
    const int nTeams = static_cast<int>(rows.size());
    for (const auto& [team, x] : rows) {
        const bool ours = team == s.team();
        std::vector<Cell> row{team_cell(w, team, "", ours ? Tone::Accent : Tone::Plain, ours), cell(x.t ? fmt("%d-%d-%d", x.w, x.l, x.t) : fmt("%d-%d", x.w, x.l))};
        for (int c = 0; c < nc; ++c) {
            const int r = rank[team][static_cast<std::size_t>(c)];
            Cell v = cell(fmt(cols[c].f, cols[c].v(x)), Tone::Plain, c == sortBy);
            v.lines.push_back(span(ordinal(r), r <= 8 ? Tone::Good : r > nTeams - 8 ? Tone::Bad : Tone::Muted));
            row.push_back(v);
        }
        for (auto& c : row) c.mark = ours;
        t.rows.push_back(row);
    }
    p.blocks.push_back(t);
}

void splits(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const int season = season_bar(s, p, a, false);
    const std::string team = team_bar(s, p, a);
    const auto ts = w.analytics.teams.find(season);
    if (ts == w.analytics.teams.end() || !ts->second.count(team)) {
        p.blocks.push_back(muted(fmt("No sim games for this team in %d.", season)));
        return;
    }
    p.blocks.push_back(muted("The offence by situation, regular season. EPA = expected points added a play; success = a play that keeps the drive on schedule. "
                             "Rank: EPA a play against the league's same split (1 = best)."));
    const auto& mine = ts->second.at(team).splits;
    std::vector<std::string> keys;
    for (const auto& [k, sp] : mine) keys.push_back(k);
    std::stable_sort(keys.begin(), keys.end(), [](const std::string& x, const std::string& y) {
        const int i = split_order(x), j = split_order(y);
        return i != j ? i < j : x < y;
    });
    Block t = table_block("", {col("Split", 0), col("Plays", 70, true), col("Yds/play", 90, true), col("EPA/play", 90, true), col("Rank", 100, true), col("Success", 90, true),
                               col("1st downs", 90, true), col("TD", 60, true)});
    for (const auto& k : keys) {
        const AnSplit& sp = mine.at(k);
        if (sp.plays <= 0) continue;
        const double epa = sp.epa / sp.plays;
        int rank = 1, of = 0;
        for (const auto& [tid, x] : ts->second)
            if (const auto it = x.splits.find(k); it != x.splits.end() && it->second.plays > 0) {
                ++of;
                rank += it->second.epa / it->second.plays > epa;
            }
        t.rows.push_back({cell(split_label(k)), cell(fmt("%.0f", sp.plays)), cell(fmt("%.1f", sp.yards / sp.plays)), cell(fmt("%+.2f", epa), epa >= 0 ? Tone::Good : Tone::Bad),
                          cell(k.rfind("vs:", 0) == 0 ? "-" : fmt("%d of %d", rank, of), Tone::Muted), cell(fmt("%.0f%%", 100.0 * sp.success / sp.plays)),
                          cell(fmt("%.0f", sp.firsts)), cell(fmt("%.0f", sp.tds))});
    }
    p.blocks.push_back(t);
}

void game_logs(const GameSession& s, Page& p, const PageArgs& a)
{
    if (box_view(s, p, a)) return;
    const World& w = s.w();
    const int season = season_bar(s, p, a, false);
    const std::string team = team_bar(s, p, a);
    p.blocks.push_back(muted("A player's game log is on his page. Choose a week for its box score."));
    const auto ts = w.analytics.teams.find(season);
    if (ts == w.analytics.teams.end() || !ts->second.count(team) || ts->second.at(team).log.empty()) {
        p.blocks.push_back(muted(fmt("No game log for this team in %d (logs are kept for this season and last).", season)));
        return;
    }
    Block t = table_block("", {col("Week", 100), col("Opponent", 0), col("Result", 90), col("Plays", 60, true), col("Pass %", 70, true), col("Off EPA/play", 100, true),
                               col("Success", 80, true), col("Def EPA/play", 100, true), col("3rd conv", 90, true), col("Giveaways", 90, true), col("Takeaways", 90, true)});
    for (const AnTeamGame& g : ts->second.at(team).log) {
        const TCounts& c = g.c;
        std::string boxId;
        for (const auto& [id, b] : s.engine().boxes)
            if (b.season == season && (g.week == 0 ? b.playoff : (!b.playoff && b.week == g.week)) &&
                ((b.home == team && b.away == g.opp) || (b.away == team && b.home == g.opp)))
                boxId = id;
        const std::string wkName = g.week ? fmt("Wk %d", g.week) : std::string("PO");
        Cell wk = cell(boxId.empty() ? wkName : "");
        if (!boxId.empty()) {
            wk.lines.clear();
            wk.buttons = {{wkName, "arg:box=" + boxId}};
        }
        const char* r = g.pointsFor > g.pointsAgainst ? "W" : g.pointsFor < g.pointsAgainst ? "L" : "T";
        const double op = at(c, TC::off_plays), dp = at(c, TC::def_plays), pr = at(c, TC::off_pass) + at(c, TC::off_run);
        t.rows.push_back({wk, cell(fmt("%s %s", g.home ? "vs" : "at", g.opp.c_str())),
                          cell(fmt("%s %d-%d", r, g.pointsFor, g.pointsAgainst), *r == 'W' ? Tone::Good : *r == 'L' ? Tone::Bad : Tone::Muted), cell(fmt("%.0f", op)),
                          cell(fmt("%.0f%%", pr > 0 ? 100.0 * at(c, TC::off_pass) / pr : 0.0)),
                          cell(fmt("%+.2f", op > 0 ? at(c, TC::off_epa) / op : 0.0), at(c, TC::off_epa) >= 0 ? Tone::Good : Tone::Bad),
                          cell(fmt("%.0f%%", op > 0 ? 100.0 * at(c, TC::off_success) / op : 0.0)),
                          cell(fmt("%+.2f", dp > 0 ? at(c, TC::def_epa) / dp : 0.0), at(c, TC::def_epa) <= 0 ? Tone::Good : Tone::Bad),
                          cell(fmt("%.0f of %.0f", at(c, TC::third_conv), at(c, TC::d3_n))), cell(fmt("%.0f", at(c, TC::turnovers))), cell(fmt("%.0f", at(c, TC::takeaways)))});
    }
    p.blocks.push_back(t);
}

void records(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const bool game = arg(a, "game") == "1", mine = arg(a, "mine") == "1";
    p.blocks.push_back(buttons_block({{"Season", "arg:game=", !game}, {"Single game", "arg:game=1", game}, toggle("Your team only", a, "mine")}));
    p.face = {{game ? "Season records" : "Single-game records", std::string("arg:game=") + (game ? "" : "1")}};
    p.blocks.push_back(muted(game ? "Single-game bests from the games the league keeps logs for (this season and last)."
                                  : "Season bests over every season played in the sim (playoffs included)."));
    const auto rec = hub_records(w, game, mine ? s.team() : "");
    if (rec.empty()) {
        p.blocks.push_back(muted("No sim games yet."));
        return;
    }
    Block t = table_block("", {col("Record", 260), col("Value", 80, true), col("Player", 0), col("Season", 120)});
    if (game) t.cols.push_back(col("Game", 170));
    for (const HubRecord& r : rec) {
        std::vector<Cell> row{cell(r.stat, Tone::Accent), cell(fmt("%.0f", r.value), Tone::Plain, true), player_cell(w, r.playerId, true), cell(fmt("%d %s", r.season, r.team.c_str()))};
        if (game) row.push_back(cell(fmt("%s vs %s", r.week ? fmt("Wk %d", r.week).c_str() : "Playoffs", r.opp.c_str())));
        t.rows.push_back(row);
    }
    p.blocks.push_back(t);
}

void box_scores(const GameSession& s, Page& p, const PageArgs& a)
{
    if (box_view(s, p, a)) return;
    const World& w = s.w();
    const int season = season_bar(s, p, a, false);
    std::set<int> weeks;
    bool playoffs = false;
    for (const auto& [id, b] : s.engine().boxes)
        if (b.season == season) {
            if (b.playoff) playoffs = true;
            else weeks.insert(b.week);
        }
    if (weeks.empty() && !playoffs) {
        p.blocks.push_back(muted(fmt("No sim games in %d.", season)));
        return;
    }
    int wk = arg(a, "week") == "po" ? 0 : arg_int(a, "week", weeks.empty() ? 0 : *weeks.rbegin());
    if (wk != 0 && !weeks.count(wk)) wk = weeks.empty() ? 0 : *weeks.rbegin();
    std::vector<int> list(weeks.begin(), weeks.end());
    if (playoffs) list.push_back(0);
    const std::ptrdiff_t here = std::find(list.begin(), list.end(), wk) - list.begin();
    auto week_arg = [&](std::ptrdiff_t i) {
        const int x = list[static_cast<std::size_t>(std::clamp<std::ptrdiff_t>(i, 0, static_cast<std::ptrdiff_t>(list.size()) - 1))];
        return x ? fmt("arg:week=%d", x) : std::string("arg:week=po");
    };
    p.blocks.push_back(buttons_block({{"<", week_arg(here - 1), false, here > 0}, {wk ? fmt("Week %d", wk) : "Playoffs", "", true},
                                      {">", week_arg(here + 1), false, here + 1 < static_cast<std::ptrdiff_t>(list.size())}}));
    p.face = {{"Previous week", week_arg(here - 1)}, {"Next week", week_arg(here + 1)}};
    Block t = table_block("", {col("Away", 0), col("", 60, true), col("Home", 0), col("", 60, true), col("", 140)});
    for (const auto& [id, b] : s.engine().boxes) {
        if (b.season != season || (wk == 0 ? !b.playoff : (b.playoff || b.week != wk))) continue;
        const bool ours = b.home == s.team() || b.away == s.team();
        const Tone tn = ours ? Tone::Accent : Tone::Plain;
        Cell box;
        box.buttons = {{"Box score", "arg:box=" + id}};
        std::vector<Cell> row{team_cell(w, b.away, "", tn, ours), cell(std::to_string(b.score[1]), tn, b.score[1] > b.score[0]), team_cell(w, b.home, "at ", tn, ours),
                              cell(std::to_string(b.score[0]), tn, b.score[0] > b.score[1]), box};
        for (auto& c : row) c.mark = ours;
        t.rows.push_back(row);
    }
    p.blocks.push_back(t);
}

void stats(const GameSession& s, Page& p, const PageArgs& a)
{
    static const std::vector<std::string> tabsL = {"Leaders", "Team stats", "Splits", "Game logs", "Records", "Box scores"};
    std::string tab = arg(a, "tab", "Leaders");
    if (std::find(tabsL.begin(), tabsL.end(), tab) == tabsL.end()) tab = "Leaders";
    p.blocks.push_back(text_block("", {span("Stats", Tone::Plain, true)}));
    p.blocks.push_back(tabs("tab", tabsL, tab));
    if (tab == "Leaders") leaders(s, p, a);
    else if (tab == "Team stats") team_stats(s, p, a);
    else if (tab == "Splits") splits(s, p, a);
    else if (tab == "Game logs") game_logs(s, p, a);
    else if (tab == "Records") records(s, p, a);
    else box_scores(s, p, a);
}

// ---- Advanced (C1/C3): Player card, Team dashboard, Leaderboards, Tidbits

// A card block: each metric's value, percentile bar, rank and band.
Block card_block(const World& w, const std::string& title, const std::vector<std::pair<std::size_t, std::string>>& rows, const AnPercentiles& P)
{
    const auto& defs = an_metrics(w);
    Block t = table_block(title, {col("Metric", 0), col("Value", 90, true), col("Percentile", 150), col("Rank", 130), col("Band", 110)});
    t.empty = "-";
    for (const auto& [mi, id] : rows) {
        const MetricDef& m = defs[mi];
        const float v = P.val.at(id)[mi], pct = P.pct.at(id)[mi];
        const bool small = pct < 0;
        const Tone band = m.band == "Skill" ? Tone::Accent : m.band == "Luck" ? Tone::Warn : Tone::Plain;
        t.rows.push_back({cell(m.name, small ? Tone::Muted : Tone::Plain), cell(an_format(m, v), small ? Tone::Muted : Tone::Plain), pct_cell(pct, m.better == "style"),
                          cell(small ? "small sample" : fmt("%s of %d", ordinal(P.rank.at(id)[mi]).c_str(), P.of.at(id)[mi]), Tone::Muted), cell(m.band, band)});
    }
    return t;
}

void player_cards(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const int season = season_bar(s, p, a, false);
    const std::string team = team_bar(s, p, a);
    static const std::vector<std::string> order = {"QB", "RB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S", "K", "P", ""};
    auto gi = [&](const std::string& id) { return static_cast<int>(std::find(order.begin(), order.end(), an_group_of(w, id)) - order.begin()); };
    std::vector<std::pair<float, std::string>> list;
    if (const auto ps = w.analytics.players.find(season); ps != w.analytics.players.end())
        for (const auto& [id, pl] : ps->second)
            if (pl.team == team) list.push_back({at(pl.c, PC::snaps), id});
    std::sort(list.begin(), list.end(), [&](const auto& x, const auto& y) {
        const int i = gi(x.second), j = gi(y.second);
        return i != j ? i < j : x.first != y.first ? x.first > y.first : x.second < y.second;
    });
    if (list.empty()) {
        p.blocks.push_back(muted(fmt("No numbers for this team in %d.", season)));
        return;
    }
    std::string id = arg(a, "player");
    if (id.empty() || std::none_of(list.begin(), list.end(), [&](const auto& x) { return x.second == id; })) id = list.front().second;
    // the players, in the side column
    p.side = 0.3f;
    Block pick = table_block("Players", {col("", 0)}, 1);
    for (const auto& [snaps, pid] : list) {
        const Player* pl = w.player(pid);
        if (!pl) continue;
        const std::string g = an_group_of(w, pid);
        Cell c = cell(pl->name(), pid == id ? Tone::Accent : Tone::Plain, pid == id);
        c.group = g.empty() ? pl->position : g;
        c.action = "arg:player=" + pid;
        c.mark = pid == id;
        pick.rows.push_back({c});
    }
    p.blocks.push_back(pick);
    // the card
    const Player* pl = w.player(id);
    const AnPercentiles P = hub_percentiles(w, season);
    const auto& defs = an_metrics(w);
    const std::string group = an_group_of(w, id);
    p.blocks.push_back(text_block("", {span(pl ? pl->name() : id, Tone::Accent, true),
                                       span(fmt("%s · ranked with %s · %d", pl ? pl->position.c_str() : "", group.empty() ? "no group (not ranked)" : group.c_str(), season), Tone::Muted)}));
    const auto pv = P.val.find(id);
    if (pv == P.val.end()) {
        p.blocks.push_back(muted(fmt("No numbers for him in %d.", season)));
        return;
    }
    std::map<std::string, std::vector<std::pair<std::size_t, std::string>>> blocks;
    for (std::size_t mi = 0; mi < defs.size() && mi < pv->second.size(); ++mi) {
        if (defs[mi].team || std::isnan(pv->second[mi])) continue;
        blocks[hub_block(defs[mi], P.pct.at(id)[mi] >= 0)].push_back({mi, id});
    }
    for (const auto& b : hub_player_blocks()) p.blocks.push_back(card_block(w, b, blocks[b], P));
    // his tidbits
    Block tb = text_block("Tidbits", {});
    if (director_quality(w, s.team()) < 0) tb.text.push_back(span("No director of analytics: no tidbits (every number above is still here).", Tone::Muted));
    else {
        int n = 0;
        if (season == w.analytics.now.season)
            for (const Tidbit& t : player_tidbits(w, s.team(), id)) {
                tb.text.push_back(span("[" + t.tag + "] " + t.text));
                ++n;
            }
        for (const Tidbit* t : hub_tidbits(w, s.team(), "", id)) {
            if (n >= 5) break;
            if (t->season != season) continue;
            tb.text.push_back(span(fmt("[%s] %s (%d week %d)", t->tag.c_str(), t->text.c_str(), t->season, t->week)));
            ++n;
        }
        if (n == 0) tb.text.push_back(span("Your director has nothing on him yet.", Tone::Muted));
    }
    p.blocks.push_back(tb);
}

void team_dashboard(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const int season = season_bar(s, p, a, false);
    const std::string team = team_bar(s, p, a);
    const AnPercentiles P = hub_percentiles(w, season);
    const std::string id = "team:" + team;
    const auto pv = P.val.find(id);
    if (pv == P.val.end()) {
        p.blocks.push_back(muted(fmt("No numbers for this team in %d.", season)));
        return;
    }
    p.blocks.push_back(text_block("", {span(team_name(w, team), Tone::Accent, true), span(fmt("%d · ranked against all %zu teams", season, w.L.teams.size()), Tone::Muted)}));
    const auto& defs = an_metrics(w);
    std::map<std::string, std::vector<std::pair<std::size_t, std::string>>> blocks;
    for (std::size_t mi = 0; mi < defs.size() && mi < pv->second.size(); ++mi)
        if (defs[mi].team && !std::isnan(pv->second[mi])) blocks[hub_block(defs[mi], true)].push_back({mi, id});
    for (const auto& b : hub_team_blocks()) p.blocks.push_back(card_block(w, b, blocks[b], P));
}

void leaderboards(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const auto& defs = an_metrics(w);
    if (defs.empty()) return;
    const int season = season_bar(s, p, a, false);
    const int nm = static_cast<int>(defs.size());
    const int mi = std::clamp(arg_int(a, "metric", 0), 0, nm - 1);
    const MetricDef& m = defs[static_cast<std::size_t>(mi)];
    // the metric: its group's pills (each opens the group's first metric), then < name > through the catalogue
    std::vector<Button> groups;
    for (int i = 0; i < nm; ++i) {
        const auto& d = defs[static_cast<std::size_t>(i)];
        if (std::none_of(groups.begin(), groups.end(), [&](const Button& b) { return b.label == d.group; })) groups.push_back({d.group, fmt("arg:metric=%d;group=", i), d.group == m.group});
    }
    p.blocks.push_back(buttons_block(groups));
    const std::string prevM = fmt("arg:metric=%d;group=", (mi + nm - 1) % nm), nextM = fmt("arg:metric=%d;group=", (mi + 1) % nm);
    p.blocks.push_back(buttons_block({{"<", prevM}, {m.name, "", true}, {">", nextM}}));
    p.face = {{"Previous metric", prevM}, {"Next metric", nextM}};
    const std::string group = arg(a, "group");
    std::vector<Button> opts;
    if (!m.team) {
        opts.push_back({"All", "arg:group=", group.empty()});
        for (const auto& g : m.who) opts.push_back({g, "arg:group=" + g, g == group});
    }
    opts.push_back(toggle("Small samples", a, "small"));
    opts.push_back(toggle("Your team only", a, "mine"));
    p.blocks.push_back(buttons_block(opts));
    p.blocks.push_back(muted(fmt("%s · %s · %s is better · ranked from %.0f %s%s", m.group.c_str(), m.band.c_str(),
                                 m.better == "style" ? "neither (a style)" : m.better == "low" ? "lower" : "higher", m.threshold, m.sample.c_str(),
                                 m.team ? "" : " · players rank within their position group")));
    auto rows = hub_leaderboard(w, hub_percentiles(w, season), m, season, group, arg(a, "small") == "1");
    if (arg(a, "mine") == "1") rows.erase(std::remove_if(rows.begin(), rows.end(), [&](const HubRow& r) { return r.team != s.team(); }), rows.end());
    if (rows.empty()) {
        p.blocks.push_back(muted("Nobody has the sample yet (Small samples shows who's close)."));
        return;
    }
    Block t = table_block("", {col("#", 40, true), col(m.team ? "Team" : "Player", 0), col("Team", 70), col("Group", 70), col("Value", 100, true),
                               col("Percentile (in his group)", 200), col("Sample", 110, true)});
    int place = 0;
    for (std::size_t i = 0; i < rows.size() && i < 100; ++i) {
        const HubRow& r = rows[i];
        const bool ours = r.team == s.team();
        std::vector<Cell> row{cell(r.qualified ? std::to_string(++place) : "-", Tone::Muted),
                              m.team ? team_cell(w, r.team, "", ours ? Tone::Accent : Tone::Plain, ours) : player_cell(w, r.id, true),
                              cell(r.team, ours ? Tone::Accent : Tone::Muted), cell(r.group, Tone::Muted), cell(an_format(m, r.value), r.qualified ? Tone::Plain : Tone::Muted),
                              pct_cell(r.pct, m.better == "style"), cell(fmt("%.0f / %.0f", r.sample, m.threshold), r.qualified ? Tone::Muted : Tone::Bad)};
        for (auto& c : row) c.mark = ours;
        t.rows.push_back(row);
    }
    p.blocks.push_back(t);
}

void tidbits(const GameSession& s, Page& p, const PageArgs& a)
{
    const World& w = s.w();
    const std::string me = s.team();
    const std::string team = arg(a, "team"), tag = arg(a, "tag");
    // the team: Any, or < name > through the league
    const auto& ts = w.L.teams;
    const std::size_t n = ts.size();
    std::size_t i = 0;
    while (i < n && ts[i].id != team) ++i;
    const std::string prev = i == n ? ts[n - 1].id : i == 0 ? std::string() : ts[i - 1].id, next = i == n ? ts[0].id : i + 1 == n ? std::string() : ts[i + 1].id;
    p.blocks.push_back(buttons_block({{"<", "arg:team=" + prev}, {team.empty() ? "Any team" : team_name(w, team), "", true}, {">", "arg:team=" + next}, {"Any team", "arg:team=", team.empty()}}));
    p.face = {{"Previous team", "arg:team=" + prev}, {"Next team", "arg:team=" + next}};
    std::vector<Button> tags{{"Any tag", "arg:tag=", tag.empty()}};
    for (const char* t : {"Game plan", "Self-scout", "Scouting", "Contract", "Regression"}) tags.push_back({t, std::string("arg:tag=") + t, tag == t});
    p.blocks.push_back(buttons_block(tags));
    const double q = director_quality(w, me);
    if (q < 0) p.blocks.push_back(text_block("", {span("No director of analytics: only the writer's public numbers below (hire a director for report tidbits).", Tone::Accent)}));
    else p.blocks.push_back(muted(fmt("Your director's report tidbits (his quality %.0f %%) and the analytics writer's public ones.", 100 * q)));
    Block t = table_block("", {col("When", 110), col("Tag", 110), col("From", 130), col("On", 240), col("Tidbit", 0)});
    t.empty = "None.";
    int shown = 0;
    for (const Tidbit* x : hub_tidbits(w, me, team, "", tag)) {
        if (++shown > 150) break;
        const bool isTeam = x->subject.rfind("team:", 0) == 0;
        t.rows.push_back({cell(fmt("%d wk %d", x->season, x->week), Tone::Muted), cell(x->tag, Tone::Accent),
                          cell(x->where == "writer" ? "The writer" : x->where == "opponent" ? "Opponent rpt" : x->where == "practice" ? "Practice rpt" : "Your director", Tone::Muted),
                          isTeam ? team_cell(w, x->subject.substr(5)) : player_cell(w, x->subject, true), cell(x->text)});
    }
    p.blocks.push_back(t);
}

void advanced(const GameSession& s, Page& p, const PageArgs& a)
{
    static const std::vector<std::string> tabsL = {"Player card", "Team dashboard", "Leaderboards", "Tidbits"};
    std::string tab = arg(a, "tab", "Player card");
    if (std::find(tabsL.begin(), tabsL.end(), tab) == tabsL.end()) tab = "Player card";
    p.blocks.push_back(text_block("", {span("Advanced", Tone::Plain, true)}));
    p.blocks.push_back(tabs("tab", tabsL, tab));
    if (!s.w().analytics.on) {
        p.blocks.push_back(muted("No sim games yet: the advanced numbers start with the first game."));
        return;
    }
    if (tab == "Player card") player_cards(s, p, a);
    else if (tab == "Team dashboard") team_dashboard(s, p, a);
    else if (tab == "Leaderboards") leaderboards(s, p, a);
    else tidbits(s, p, a);
}

} // namespace

bool league_page(const GameSession& s, Page& p, const PageArgs& a)
{
    if (p.section != "League") return false;
    if (p.screen == "Standings") standings(s, p);
    else if (p.screen == "Schedule and results") schedule(s, p, a);
    else if (p.screen == "Stats") stats(s, p, a);
    else if (p.screen == "Advanced") advanced(s, p, a);
    else if (p.screen == "News") news(s, p, a);
    else return false;
    return true;
}

// League's pages read, except the news filters (M5: remembered, journalled).
bool league_act(GameSession& s, const std::string&, const std::vector<std::string>& f, std::string& msg)
{
    if (f[0] != "news" || f.size() < 2) return false;
    NewsPrefs np = s.news_prefs();
    if (f[1] == "reset") {
        msg = s.reset_news().empty() ? "Showing everything" : "Not now";
        return true;
    }
    if (f.size() < 3) return false;
    if (f[1] == "group") {
        if (np.groups.count(f[2])) np.groups.erase(f[2]);
        else np.groups.insert(f[2]);
    } else if (f[1] == "team") np.team = f[2];
    else if (f[1] == "division") np.myDivision = f[2] == "1";
    else if (f[1] == "shortlists") np.shortlists = f[2] == "1";
    else if (f[1] == "following") np.following = f[2] == "1";
    else return false;
    const std::string err = s.set_news_filters(np);
    msg = err.empty() ? "Filters set" : err;
    return true;
}

} // namespace fmgmt::ui::pg
