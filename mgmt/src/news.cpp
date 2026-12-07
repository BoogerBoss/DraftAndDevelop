#include "footballmgmt/news.h"
#include "footballmgmt/hot_seat.h"

#include <algorithm>
#include <cmath>
#include <map>

#include "footballmgmt/audit.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/ladders.h"

namespace fmgmt {

namespace {

const Json& R(const World& w) { return w.reasonData; }

std::string tname(const World& w, const std::string& id) { return id.empty() || !w.teams.count(id) ? std::string("") : w.L.team(id).fullName; }

std::string record_of(const World& w, const std::string& team)
{
    int won = 0, lost = 0, tied = 0;
    for (const auto& g : w.season.results) {
        if (g.home != team && g.away != team) continue;
        const int mine = g.home == team ? g.homeScore : g.awayScore, theirs = g.home == team ? g.awayScore : g.homeScore;
        (mine > theirs ? won : mine < theirs ? lost : tied)++;
    }
    return std::to_string(won) + "-" + std::to_string(lost) + (tied ? "-" + std::to_string(tied) : "");
}

void fill(std::string& s, const std::string& key, const std::string& v)
{
    for (std::size_t at = s.find(key); at != std::string::npos; at = s.find(key, at + v.size())) s.replace(at, key.size(), v);
}

} // namespace

double public_profile(const World& w, const Player& p)
{
    const Json& P = R(w).at("publicProfile");
    double s = 0;
    const int season = cap_season(w);
    if (auto c = w.contracts.find(p.id); c != w.contracts.end()) {
        const Money cap = league_cap(w, season);
        if (cap > 0) s += P.value("perCapPercent", 1.0) * 100.0 * static_cast<double>(cap_hit(w, c->second, season)) / static_cast<double>(cap);
    }
    if (auto f = w.files.find(p.id); f != w.files.end()) {
        s += P.value("proBowl", 2.5) * std::min(f->second.proBowls, P.value("proBowlMax", 6));
        s += P.value("allPro", 4.0) * std::min(f->second.allPros, P.value("allProMax", 4));
        if (const SeasonLine* l = f->second.line_of(w.year.season - 1); l && l->gamesStarted >= P.value("starterGames", 8)) s += P.value("starter", 4.0);
        if (p.yearsPro == 0 && f->second.draftRound == 1) s += P.value("firstRound", 4.0);
        else if (p.yearsPro == 0 && f->second.draftRound == 2) s += P.value("secondRound", 2.0);
    }
    if (p.group == "QB") s += P.value("qb", 2.0);
    return s;
}

void describe_transaction(const World& w, Transaction& t)
{
    if (w.reasonData.is_null() || !w.reasonData.contains("map")) return;
    const Json& J = R(w);
    for (const auto& m : J.at("map")) {
        if (m.at("kind").get<std::string>() != t.kind) continue;
        if (m.contains("detail") && t.detail.find(m.at("detail").get<std::string>()) == std::string::npos) continue;
        t.reason = m.at("reason").get<std::string>();
        break;
    }
    if (t.reason.empty()) t.reason = J.value("default", "routine");
    // a signing after his ask fell far is a bargain (#10 section 3)
    if (t.kind == "sign" && t.reason == "fill_need")
        if (auto a = w.faAsk.find(t.playerId); a != w.faAsk.end() && a->second <= J.value("bargainAsk", 0.85)) t.reason = "bargain";
    // in season, a signing or claim covers an injury when the group's starter is out
    const Player* p = t.playerId.empty() ? nullptr : w.player(t.playerId);
    const std::string need = p && w.teams.count(t.teamId) ? need_reason(w, t.teamId, p->group) : "";
    if ((t.kind == "sign" || t.kind == "claim") && need.rfind("starting ", 0) == 0) t.reason = "injury_cover";
    if (w.teams.count(t.teamId)) t.decider = gm_of(w, t.teamId);
    // the lean that tipped it: the reason's scale when the GM sits at its end (#10 section 3)
    const Json& codes = J.at("codes");
    const Json code = codes.contains(t.reason) ? codes.at(t.reason) : Json::object();
    if (code.contains("lean") && w.teams.count(t.teamId)) {
        const Json& L = code.at("lean");
        const int v = w.teams.at(t.teamId).philosophy.get(L.at("scale").get<std::string>());
        if ((L.contains("from") && v >= L.at("from").get<int>()) || (L.contains("to") && v <= L.at("to").get<int>())) t.lean = L.value("label", L.at("scale").get<std::string>());
    }
    // #125: a GM on the hot seat's trades and signings carry his response (debug)
    if ((t.kind == "trade" || t.kind == "trade_acquire" || t.kind == "sign") && w.teams.count(t.teamId) && hot_seat_scale(w, t.teamId) > 0) {
        const std::string r = hot_seat_response(w, t.teamId);
        if (r == "all_in") t.lean = "All in";
        else if (r == "play_safe") t.lean = "Playing it safe";
    }
    // the debug why: the reason code and the lean (or the GM's label) that tipped it, in words
    t.why = t.reason;
    if (!t.lean.empty() && J.at("leanPhrases").contains(t.lean)) t.why += ": " + J.at("leanPhrases").at(t.lean).get<std::string>();
    else if (code.contains("labelPhrases") && w.teams.count(t.teamId)) // #44 A5: a line per GM label
        for (const auto& l : w.teams.at(t.teamId).philosophy.labels)
            if (code.at("labelPhrases").contains(l)) { t.why += ": " + code.at("labelPhrases").at(l).get<std::string>(); break; }
    // the public line: the facts only (the fog, Rob 2026-12-06: no GM's lean, label or hot seat)
    std::string line = code.value("line", std::string());
    if (line.empty()) return;
    fill(line, "{team}", tname(w, t.teamId));
    fill(line, "{other}", tname(w, t.otherTeamId));
    fill(line, "{player}", p ? p->name() : "");
    fill(line, "{pos}", p ? p->position : "");
    fill(line, "{record}", w.teams.count(t.teamId) ? record_of(w, t.teamId) : "");
    fill(line, "{need}", need.empty() ? code.value("noNeed", std::string("depth")) : need);
    fill(line, "{detail}", t.detail);
    t.line = line;
}

void add_rumour(World& w, const std::string& team, const std::string& playerId, const std::string& kind, double chance, const std::string& text, const std::string& otherTeam)
{
    const Json& L = R(w).at("rumours").at("leak");
    const double leak = L.value(kind, 0.2) * (w.regular_or_playoffs() ? 1.0 : R(w).at("rumours").value("offseasonBoost", 1.3));
    Rng r = w.rng("rumour/" + team + "/" + playerId + "/" + kind + "/" + std::to_string(w.rumours.size()));
    if (!r.chance(std::clamp(leak, 0.0, 1.0))) return;
    Rumour x;
    x.day = w.today;
    x.team = team;
    x.otherTeam = otherTeam;
    x.playerId = playerId;
    x.kind = kind;
    x.chance = chance;
    x.word = label_for(w, "likelihood", chance, "0-1");
    x.text = text + ": " + x.word;
    w.rumours.push_back(x);
    const int keep = R(w).at("rumours").value("keep", 400);
    if (static_cast<int>(w.rumours.size()) > keep * 2) w.rumours.erase(w.rumours.begin(), w.rumours.end() - keep);
}

void rumour_week(World& w)
{
    const Json& K = R(w).at("rumours").at("chance");
    for (const auto& t : w.L.teams) {
        const RosterAudit& a = roster_audit(w, t.id);
        for (const auto& id : a.surplus)
            if (const Player* p = w.player(id)) add_rumour(w, t.id, id, "shopping", K.value("shopping", 0.4), t.fullName + " shopping " + p->position + " " + p->name());
        if (!w.regular_or_playoffs())
            for (const auto& id : a.deadWeight)
                if (const Player* p = w.player(id)) add_rumour(w, t.id, id, "cut_candidate", K.value("cutCandidate", 0.5), p->name() + " could be cut by " + t.fullName);
    }
}

void power_rankings_week(World& w, int week)
{
    const Json& P = R(w).at("powerRankings");
    struct Row { std::string team; double score; std::string blurb; };
    std::vector<Row> rows;
    std::map<std::string, double> winPct;
    std::map<std::string, int> played;
    for (const auto& t : w.L.teams) {
        int won = 0, games = 0;
        for (const auto& g : w.season.results)
            if (g.home == t.id || g.away == t.id) { ++games; won += (g.home == t.id ? g.homeScore > g.awayScore : g.awayScore > g.homeScore); }
        winPct[t.id] = games ? static_cast<double>(won) / games : 0.5;
        played[t.id] = games;
    }
    // the public view of rosters (league mean for scale)
    std::map<std::string, double> roster;
    double rosterMean = 0;
    for (const auto& t : w.L.teams) {
        std::vector<double> v;
        for (const Player* p : w.on_team(t.id, Status::Roster)) v.push_back(public_profile(w, *p));
        std::sort(v.rbegin(), v.rend());
        double s = 0;
        for (std::size_t i = 0; i < v.size() && i < 24; ++i) s += v[i];
        roster[t.id] = s;
        rosterMean += s / w.L.teams.size();
    }
    // last season's finish for the fading preseason expectation
    std::map<std::string, double> expect;
    if (!w.history.empty())
        for (const auto& t : w.L.teams) {
            int won = 0, games = 0;
            for (const auto& g : w.history.back().results)
                if (g.home == t.id || g.away == t.id) { ++games; won += (g.home == t.id ? g.homeScore > g.awayScore : g.awayScore > g.homeScore); }
            expect[t.id] = games ? static_cast<double>(won) / games : 0.5;
        }
    const double fade = std::max(0.0, 1.0 - week / P.value("expectationWeeks", 8.0));
    for (const auto& t : w.L.teams) {
        double pd = 0, sos = 0, form = 0;
        int n = 0, last = 0;
        std::vector<const GameResult*> mine;
        for (const auto& g : w.season.results)
            if (g.home == t.id || g.away == t.id) mine.push_back(&g);
        for (const GameResult* g : mine) {
            const bool home = g->home == t.id;
            pd += home ? g->homeScore - g->awayScore : g->awayScore - g->homeScore;
            sos += winPct[home ? g->away : g->home];
            ++n;
        }
        for (auto it = mine.rbegin(); it != mine.rend() && last < 3; ++it, ++last) {
            const GameResult* g = *it;
            form += (g->home == t.id ? g->homeScore > g->awayScore : g->awayScore > g->homeScore);
        }
        const double rec = winPct[t.id], pdg = n ? pd / n : 0.0, s = n ? sos / n : 0.5, fm = last ? form / last : 0.5;
        const double rv = rosterMean > 0 ? roster[t.id] / rosterMean - 1.0 : 0.0;
        Rng r = w.rng("power/" + t.id + "/" + std::to_string(week));
        double score = P.value("record", 0.45) * rec + P.value("pointDiff", 0.15) * std::clamp(pdg / 14.0, -1.0, 1.0) + P.value("schedule", 0.1) * (s - 0.5) +
                       P.value("roster", 0.15) * rv + P.value("form", 0.1) * (fm - 0.5) + P.value("expectation", 0.3) * fade * ((expect.count(t.id) ? expect.at(t.id) : 0.5) - 0.5) +
                       r.gauss(0.0, P.value("narrativeSd", 0.02));
        // a team on a run jumps a little too far (the narrative lean)
        if (!mine.empty()) {
            const GameResult* g = mine.back();
            score += ((g->home == t.id ? g->homeScore > g->awayScore : g->awayScore > g->homeScore) ? 1.0 : -1.0) * P.value("lastGame", 0.01);
        }
        // the blurb: the team's biggest headline this week, else its record
        std::string blurb = record_of(w, t.id);
        for (auto it = w.news.rbegin(); it != w.news.rend() && it->day >= w.today - 7; ++it)
            if (it->team == t.id && it->tier == "headline") { blurb = it->headline; break; }
        rows.push_back({t.id, score, blurb});
    }
    std::stable_sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.score > b.score; });
    PowerWeek pw;
    pw.season = w.year.season;
    pw.week = week;
    std::map<std::string, int> prev;
    if (!w.powerRankings.empty() && w.powerRankings.back().season == w.year.season)
        for (const auto& x : w.powerRankings.back().rows) prev[x.team] = x.rank;
    for (std::size_t i = 0; i < rows.size(); ++i)
        pw.rows.push_back({rows[i].team, static_cast<int>(i) + 1, prev.count(rows[i].team) ? prev.at(rows[i].team) : 0, rows[i].score, rows[i].blurb});
    w.powerRankings.push_back(pw);
    if (w.powerRankings.size() > 60) w.powerRankings.erase(w.powerRankings.begin());
}

} // namespace fmgmt
