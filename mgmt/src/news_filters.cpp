#include "footballmgmt/news_filters.h"

#include <algorithm>
#include <cctype>

#include "footballmgmt/follow.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/tx_history.h"

namespace fmgmt {

namespace {

const Json& G(const World& w) { return w.dir.cached("story/news_groups.json"); }

bool has_team(const World& w, const std::string& id)
{
    for (const auto& t : w.L.teams)
        if (t.id == id) return true;
    return false;
}

std::string lower(std::string s)
{
    for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool on_your_shortlists(const World& w, const std::string& playerId)
{
    if (playerId.empty() || w.userTeam.empty()) return false;
    for (const auto& l : w.shortlists)
        if (l.team == w.userTeam)
            for (const auto& e : l.entries)
                if (e.playerId == playerId) return true;
    return false;
}

} // namespace

std::vector<NewsGroup> news_groups(const World& w)
{
    std::vector<NewsGroup> v;
    for (const auto& g : G(w).at("groups")) {
        NewsGroup n;
        n.id = g.at("id").get<std::string>();
        n.label = g.at("label").get<std::string>();
        for (const auto& k : g.at("kinds")) n.kinds.push_back(k.get<std::string>());
        v.push_back(n);
    }
    return v;
}

std::string news_group_of(const World& w, const std::string& kind)
{
    const Json& D = G(w);
    for (const auto& g : D.at("groups"))
        for (const auto& k : g.at("kinds"))
            if (k.get<std::string>() == kind) return g.at("id").get<std::string>();
    // not listed yet: the longest matching name start
    std::string best, group;
    for (const auto& [prefix, g] : D.at("prefixes").items())
        if (kind.rfind(prefix, 0) == 0 && prefix.size() > best.size()) {
            best = prefix;
            group = g.get<std::string>();
        }
    return group.empty() ? D.value("fallback", std::string("results")) : group;
}

bool news_passes(const World& w, const NewsPrefs& p, const NewsRow& row)
{
    if (!p.groups.empty() || !p.kinds.empty()) {
        const bool byGroup = p.groups.count(row.group) > 0;
        const bool byKind = p.kinds.count(row.kind) > 0;
        if (!byGroup && !byKind) return false;
    }
    if (!p.team.empty() && row.team != p.team) return false;
    if (p.myDivision) {
        if (w.userTeam.empty() || row.team.empty() || !has_team(w, row.team)) return false;
        if (w.L.team(row.team).divisionId != w.L.team(w.userTeam).divisionId) return false;
    }
    if (p.shortlists && !on_your_shortlists(w, row.playerId)) return false;
    if (p.following) {
        const auto people = followed_people(w);
        const auto teams = followed_teams(w);
        if (!(people.count(row.playerId) && !row.playerId.empty()) && !teams.count(row.team)) return false;
    }
    return true;
}

std::vector<NewsRow> news_feed(const World& w, const NewsPrefs& prefs, std::size_t max)
{
    // the news and the rumours merged newest first (each list is in day order)
    std::vector<NewsRow> out;
    auto n = w.news.rbegin();
    auto r = w.rumours.rbegin();
    while (out.size() < max && (n != w.news.rend() || r != w.rumours.rend())) {
        NewsRow row;
        if (r == w.rumours.rend() || (n != w.news.rend() && n->day >= r->day)) {
            row.day = n->day;
            row.team = n->team;
            row.kind = n->kind;
            row.playerId = n->playerId;
            row.headline = n->headline;
            row.tier = n->tier;
            ++n;
        } else {
            row.day = r->day;
            row.team = r->team;
            row.kind = "rumour:" + r->kind;
            row.playerId = r->playerId;
            row.headline = r->text;
            row.tier = "feed";
            row.word = r->word;
            row.rumour = true;
            ++r;
        }
        row.group = news_group_of(w, row.kind);
        if (news_passes(w, prefs, row)) out.push_back(row);
    }
    return out;
}

std::vector<NewsRow> headline_news(const World& w, const NewsPrefs& prefs, int sinceDay, std::size_t max)
{
    std::vector<NewsRow> out;
    for (auto it = w.news.rbegin(); it != w.news.rend() && it->day >= sinceDay && out.size() < max; ++it) {
        if (it->tier != "headline") continue;
        const std::string group = news_group_of(w, it->kind);
        const bool yours = !w.userTeam.empty() && it->team == w.userTeam;
        if (prefs.muted.count(group) && !yours) continue;
        out.push_back({it->day, it->team, it->kind, group, it->playerId, it->headline, it->tier, "", false});
    }
    return out;
}

std::string set_news_prefs(World& w, const NewsPrefs& prefs)
{
    std::set<std::string> ids;
    for (const auto& g : news_groups(w)) ids.insert(g.id);
    for (const auto* set : {&prefs.groups, &prefs.muted})
        for (const auto& g : *set)
            if (!ids.count(g)) return "unknown news group: " + g;
    if (!prefs.team.empty() && !has_team(w, prefs.team)) return "unknown team: " + prefs.team;
    w.newsPrefs = prefs;
    return "";
}

void reset_news_filters(World& w)
{
    const std::set<std::string> muted = w.newsPrefs.muted;
    w.newsPrefs = NewsPrefs();
    w.newsPrefs.muted = muted;
}

std::string set_headline_mute(World& w, const std::vector<std::string>& groups)
{
    NewsPrefs p = w.newsPrefs;
    p.muted = std::set<std::string>(groups.begin(), groups.end());
    return set_news_prefs(w, p);
}

std::vector<SearchHit> news_search(const World& w, const std::string& query, const std::string& viewer)
{
    std::vector<SearchHit> out;
    const std::string q = lower(query);
    if (q.size() < 2) return out;
    const std::size_t cap = static_cast<std::size_t>(G(w).value("searchMax", 12));
    auto has = [&](const std::string& s) { return lower(s).find(q) != std::string::npos; };
    std::map<std::string, std::size_t> count;
    auto add = [&](const std::string& group, const std::string& id, const std::string& text, int day) {
        if (count[group] >= cap) return;
        ++count[group];
        out.push_back({group, id, text, day});
    };
    // people: players, staff, the retired, Hall of Fame members (public names)
    for (const auto& p : w.st.players)
        if (p.status != Status::Retired && has(p.name())) add("people", p.id, p.position + " " + p.name() + (p.teamId.empty() ? "" : ", " + p.teamId), -1);
    for (const auto& s : w.st.staff)
        if (has(s.name())) add("people", s.id, s.role + " " + s.name() + (s.teamId.empty() ? "" : ", " + s.teamId), -1);
    for (const auto& r : w.retiredPeople)
        if (has(r.name())) add("people", r.id, r.name() + " (retired " + std::to_string(r.season) + ")", -1);
    for (const auto& m : w.hall.members)
        if (m.seeded && has(m.name)) add("people", "", m.name + ", Hall of Fame class of " + std::to_string(m.classYear), -1);
    // teams
    for (const auto& t : w.L.teams)
        if (has(t.fullName) || has(t.city) || has(t.name) || lower(t.id) == q) add("teams", t.id, t.fullName, -1);
    // news (the feed and rumours, public)
    for (auto it = w.news.rbegin(); it != w.news.rend(); ++it)
        if (has(it->headline)) add("news", it->playerId, it->headline, it->day);
    for (auto it = w.rumours.rbegin(); it != w.rumours.rend(); ++it)
        if (has(it->text)) add("news", it->playerId, it->text, it->day);
    // transactions (public rows; your own club's too), by line, player or team name
    TxFilter f;
    f.viewer = viewer;
    f.max = 5000;
    for (const TxRow& r : transaction_rows(w, f)) {
        if (count["transactions"] >= cap) break;
        const Player* p = r.playerId.empty() ? nullptr : w.player(r.playerId);
        const std::string who = p ? p->name() : "";
        std::string teams = r.team + " " + r.other;
        for (const auto& t : w.L.teams)
            if (t.id == r.team || t.id == r.other) teams += " " + t.fullName;
        if (has(r.line) || has(who) || has(teams)) add("transactions", r.playerId, (who.empty() ? "" : who + ": ") + r.team + " " + r.kind + (r.line.empty() ? "" : " (" + r.line + ")"), r.day);
    }
    // seasons: a year, or a champion's name
    for (const auto& s : w.history) {
        const std::string champ = s.bracket.champion;
        std::string champName = champ;
        for (const auto& t : w.L.teams)
            if (t.id == champ) champName = t.fullName;
        if (std::to_string(s.season) == q || (!champ.empty() && has(champName)))
            add("seasons", champ, std::to_string(s.season) + " season" + (champ.empty() ? "" : ": " + champName + " champions"), -1);
    }
    return out;
}

} // namespace fmgmt
