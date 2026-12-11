// #124 Season in review: see season_review.h.
#include "footballmgmt/season_review.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <map>
#include <set>
#include <tuple>

#include "footballmgmt/analytics.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/eras.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/odds.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

// ---------------------------------------------------------------- pure pieces

std::vector<double> marks_crossed(double before, double after, const std::vector<double>& marks)
{
    std::vector<double> out;
    for (double m : marks)
        if (before < m && m <= after) out.push_back(m);
    std::sort(out.begin(), out.end());
    return out;
}

std::vector<ReviewGame> biggest_upsets(std::vector<ReviewGame> games, double under, int n)
{
    games.erase(std::remove_if(games.begin(), games.end(), [&](const ReviewGame& g) { return g.winnerChance < 0 || g.winnerChance >= under; }), games.end());
    std::stable_sort(games.begin(), games.end(), [](const ReviewGame& a, const ReviewGame& b) {
        return a.winnerChance != b.winnerChance ? a.winnerChance < b.winnerChance : a.week < b.week;
    });
    if (n >= 0 && static_cast<int>(games.size()) > n) games.resize(static_cast<std::size_t>(n));
    return games;
}

std::pair<int, int> longest_win_streak(const std::vector<bool>& wins)
{
    int best = 0, at = -1, run = 0;
    for (std::size_t i = 0; i < wins.size(); ++i) {
        run = wins[i] ? run + 1 : 0;
        if (run > best) { best = run; at = static_cast<int>(i) - run + 1; }
    }
    return {best, best ? at : -1};
}

namespace {

const Json& RJ(const World& w) { return w.dir.cached("league/season_review.json"); }
int iv(const Json& j, const char* sec, const char* k, int d) { return j.contains(sec) ? j.at(sec).value(k, d) : d; }
double dv(const Json& j, const char* sec, const char* k, double d) { return j.contains(sec) ? j.at(sec).value(k, d) : d; }

std::string fmt(const char* f, double v)
{
    char b[64];
    std::snprintf(b, sizeof b, f, v);
    return b;
}
// 4312 -> "4,312"
std::string thousands(double v)
{
    const long long n = std::llround(v);
    std::string s = std::to_string(n < 0 ? -n : n);
    for (int i = static_cast<int>(s.size()) - 3; i > 0; i -= 3) s.insert(static_cast<std::size_t>(i), ",");
    return (n < 0 ? "-" : "") + s;
}
std::string ordinal(int n)
{
    const int m = n % 100;
    const char* suf = (m >= 11 && m <= 13) ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return std::to_string(n) + suf;
}
std::string money_m(Money m) { return fmt("$%.1fM", static_cast<double>(m) / 1e6); }

std::string tname(const World& w, const std::string& id)
{
    if (id.empty()) return "";
    for (const auto& t : w.L.teams)
        if (t.id == id) return t.fullName;
    return id;
}
std::string pname(const World& w, const std::string& id)
{
    if (const Player* p = w.player(id)) return p->name();
    if (const RetiredPerson* r = retired_person(w, id)) return r->name();
    return id;
}
std::string ppos(const World& w, const std::string& id)
{
    if (const Player* p = w.player(id)) return p->position;
    if (const RetiredPerson* r = retired_person(w, id)) return r->position;
    return "";
}
std::string staff_name(const World& w, const std::string& id)
{
    if (id == "you") return w.you.name;
    if (const Staff* s = find_staff(w, id)) return s->first + " " + s->last;
    if (const RetiredPerson* r = retired_person(w, id)) return r->name();
    return id;
}

const SeasonResult* season_of(const World& w, int s)
{
    for (auto it = w.history.rbegin(); it != w.history.rend(); ++it)
        if (it->season == s) return &*it;
    return nullptr;
}
const TeamRecord* rec_of(const SeasonResult& sr, const std::string& team)
{
    for (const auto& r : sr.standings.teams)
        if (r.teamId == team) return &r;
    return nullptr;
}
std::string record_text(const TeamRecord& r) { return std::to_string(r.w) + "-" + std::to_string(r.l) + (r.t ? "-" + std::to_string(r.t) : ""); }

OJson link(const char* kind, const std::string& id) { return {{"kind", kind}, {"id", id}}; }
OJson card(const std::string& title, const std::string& blurb, OJson links = OJson::array())
{
    return {{"title", title}, {"blurb", blurb}, {"links", std::move(links)}};
}
OJson section(const std::string& id, const std::string& title, OJson cards = OJson::array(), const std::string& note = "")
{
    OJson s = {{"id", id}, {"title", title}, {"cards", std::move(cards)}};
    if (!note.empty()) s["note"] = note;
    return s;
}
void add_section(OJson& tab, OJson sec)
{
    if (!sec.at("cards").empty()) tab["sections"].push_back(std::move(sec));
}
OJson tab(const std::string& id, const std::string& title) { return {{"id", id}, {"title", title}, {"sections", OJson::array()}}; }

// ---------------------------------------------------------------- the season's facts

// A team's games in a season, in week order (regular season).
struct TeamGame {
    int week = 0, pf = 0, pa = 0;
    std::string opp, gameId;
    bool home = false;
};
std::vector<TeamGame> games_of(const SeasonResult& sr, const std::string& team)
{
    std::vector<TeamGame> v;
    for (const auto& g : sr.results)
        if (g.home == team || g.away == team) {
            const bool h = g.home == team;
            v.push_back({g.week, h ? g.homeScore : g.awayScore, h ? g.awayScore : g.homeScore, h ? g.away : g.home, g.gameId, h});
        }
    std::stable_sort(v.begin(), v.end(), [](const TeamGame& a, const TeamGame& b) { return a.week < b.week; });
    return v;
}

// The preseason expectation in wins: #126's preseason win total with betting on, else last season's pace (the power
// rankings' own preseason read); -1 none (the league's first season with lines off).
struct Expect {
    double wins = -1;
    std::string source;
};
Expect expected_wins(const World& w, const SeasonResult& sr, const std::string& team)
{
    const TeamRecord* r = rec_of(sr, team);
    const int games = r ? r->w + r->l + r->t : 0;
    if (odds_on(w))
        if (const FuturesBoard* B = futures(w, sr.season))
            for (const auto& row : B->rows)
                if (row.team == team && row.winTotal > 0) return {row.winTotal, "the book's preseason win total"};
    if (const SeasonResult* prev = season_of(w, sr.season - 1))
        if (const TeamRecord* p = rec_of(*prev, team); p && p->w + p->l + p->t > 0)
            return {(p->w + 0.5 * p->t) / (p->w + p->l + p->t) * games, "last season's pace"};
    return {};
}

bool epa_season(const World& w, int s)
{
    const auto it = w.analytics.teams.find(s);
    if (it == w.analytics.teams.end()) return false;
    for (const auto& [t, ts] : it->second)
        if (at(ts.c, TC::off_plays) > 0) return true;
    return false;
}
// A unit's number for a season (higher = better): EPA a play with the analytics, else points a game.
bool unit_value(const World& w, int s, const std::string& team, bool offence, bool epa, double& v)
{
    if (epa) {
        const auto it = w.analytics.teams.find(s);
        if (it == w.analytics.teams.end()) return false;
        const auto t = it->second.find(team);
        if (t == it->second.end()) return false;
        const float plays = at(t->second.c, offence ? TC::off_plays : TC::def_plays);
        if (plays <= 0) return false;
        v = offence ? at(t->second.c, TC::off_epa) / plays : -at(t->second.c, TC::def_epa) / plays;
        return true;
    }
    const SeasonResult* sr = season_of(w, s);
    const TeamRecord* r = sr ? rec_of(*sr, team) : nullptr;
    const int g = r ? r->w + r->l + r->t : 0;
    if (!g) return false;
    v = offence ? static_cast<double>(r->pf) / g : -static_cast<double>(r->pa) / g;
    return true;
}
std::map<std::string, int> unit_ranks(const World& w, int s, bool offence, bool epa, std::map<std::string, double>* values = nullptr)
{
    std::vector<std::pair<double, std::string>> v;
    for (const auto& t : w.L.teams) {
        double x = 0;
        if (unit_value(w, s, t.id, offence, epa, x)) v.push_back({x, t.id});
    }
    std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::map<std::string, int> out;
    for (std::size_t i = 0; i < v.size(); ++i) {
        out[v[i].second] = static_cast<int>(i) + 1;
        if (values) (*values)[v[i].second] = v[i].first;
    }
    return out;
}

// Who held a coaching role at a club in a season (the latest to start it), from the staff's careers.
struct Holder {
    std::string id, name;
    int from = -1;
};
Holder coach_of(const World& w, const std::string& team, const std::string& role, int season)
{
    Holder h;
    auto look = [&](const std::string& id, const std::string& name, const std::vector<CareerJob>& career) {
        for (const auto& j : career)
            if (j.role == role && j.team == team && j.from <= season && (j.to == 0 || j.to >= season) && j.from > h.from) h = {id, name, j.from};
    };
    for (const auto& s : w.st.staff) look(s.id, s.first + " " + s.last, s.career);
    for (const auto& r : w.retiredPeople)
        if (r.kind == "staff") look(r.id, r.name(), r.career);
    return h;
}
// The club's head of football (#16's seat terms).
Holder gm_of_season(const World& w, const std::string& team, int season)
{
    Holder h;
    for (const auto& t : w.seatTerms)
        if (t.team == team && t.from <= season && (t.to == 0 || t.to >= season) && t.from > h.from) h = {t.person, staff_name(w, t.person), t.from};
    return h;
}

// ---------------------------------------------------------------- players

bool offence_group(const std::string& g) { return g == "QB" || g == "RB" || g == "WR" || g == "TE" || g == "OL"; }
bool defence_group(const std::string& g) { return g == "DL" || g == "Edge" || g == "LB" || g == "CB" || g == "S"; }

const AnPlayerSeason* an_season(const World& w, int s, const std::string& id)
{
    const auto it = w.analytics.players.find(s);
    if (it == w.analytics.players.end()) return nullptr;
    const auto p = it->second.find(id);
    return p == it->second.end() ? nullptr : &p->second;
}
std::string team_in(const World& w, int s, const std::string& id)
{
    if (const AnPlayerSeason* a = an_season(w, s, id); a && !a->team.empty()) return a->team;
    if (const auto f = w.files.find(id); f != w.files.end())
        if (const SeasonLine* l = f->second.line_of(s); l && !l->teamId.empty()) return l->teamId;
    if (const Player* p = w.player(id)) return p->teamId;
    return "";
}
std::string group_of(const World& w, const std::string& id)
{
    const std::string g = an_group_of(w, id);
    if (!g.empty()) return g;
    if (const RetiredPerson* r = retired_person(w, id)) return r->group;
    return "";
}
// The stat line a card shows, by group, from the season's counts.
std::string stat_line(const World& w, int s, const std::string& id)
{
    const AnPlayerSeason* a = an_season(w, s, id);
    if (!a) return "";
    const PCounts& c = a->c;
    const std::string g = group_of(w, id);
    auto n = [&](PC k) { return static_cast<double>(at(c, k)); };
    if (g == "QB") return thousands(n(PC::pass_yards)) + " passing yards, " + thousands(n(PC::pass_td)) + " TD, " + thousands(n(PC::ints_thrown)) + " INT";
    if (g == "RB") return thousands(n(PC::rush_yards)) + " rushing yards, " + thousands(n(PC::rush_td)) + " TD";
    if (g == "WR" || g == "TE") return thousands(n(PC::receptions)) + " catches, " + thousands(n(PC::rec_yards)) + " yards, " + thousands(n(PC::rec_td)) + " TD";
    if (g == "DL" || g == "Edge" || g == "LB") return fmt("%.1f sacks, ", n(PC::sacks)) + thousands(n(PC::tackles)) + " tackles";
    if (g == "CB" || g == "S") return thousands(n(PC::interceptions)) + " interceptions, " + thousands(n(PC::pass_breakups)) + " breakups";
    if (g == "K") return thousands(n(PC::fg_made)) + " of " + thousands(n(PC::fg_att)) + " field goals";
    if (g == "OL") return thousands(n(PC::sacks_allowed)) + " sacks allowed in " + thousands(n(PC::games)) + " games";
    return "";
}
std::string with_line(const std::string& head, const std::string& line) { return line.empty() ? head : head + "; " + line; }

struct PCard {
    std::string id, team;
    OJson card;
};
OJson player_card(const World& w, int s, const std::string& id, const std::string& head)
{
    const std::string team = team_in(w, s, id);
    OJson links = OJson::array({link("player", id)});
    if (!team.empty()) links.push_back(link("team", team));
    OJson c = card(ppos(w, id) + " " + pname(w, id) + (team.empty() ? "" : ", " + tname(w, team)), with_line(head, stat_line(w, s, id)), std::move(links));
    c["player"] = id;
    c["team"] = team;
    return c;
}
OJson filter_team(const OJson& cards, const std::string& team, int most)
{
    OJson out = OJson::array();
    for (const auto& c : cards)
        if (c.value("team", "") == team && (most < 0 || static_cast<int>(out.size()) < most)) out.push_back(c);
    return out;
}

struct PlayerSections {
    OJson standOuts = OJson::array(), allLeague = OJson::array(), breakouts = OJson::array(), disappointments = OJson::array(), rookies = OJson::array();
    std::map<std::string, double> war;
    bool hasWar = false;
};
PlayerSections player_sections(const World& w, int s)
{
    const Json& R = RJ(w);
    PlayerSections P;
    const auto wit = w.analytics.war.find(s);
    if (wit != w.analytics.war.end() && !wit->second.empty()) {
        P.hasWar = true;
        for (const auto& [id, v] : wit->second) P.war[id] = v;
    }
    // stand-outs by WAR, at least perSide a side of the ball
    if (P.hasWar) {
        std::vector<std::pair<double, std::string>> v;
        for (const auto& [id, x] : P.war) v.push_back({x, id});
        std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
        const int n = iv(R, "players", "standOuts", 6), per = iv(R, "players", "perSide", 1);
        std::vector<std::string> pick;
        for (std::size_t i = 0; i < v.size() && static_cast<int>(pick.size()) < n; ++i) pick.push_back(v[i].second);
        for (int side = 0; side < 2; ++side) {
            auto onSide = [&](const std::string& id) { return side == 0 ? offence_group(group_of(w, id)) : defence_group(group_of(w, id)); };
            int have = 0;
            for (const auto& id : pick) have += onSide(id);
            for (std::size_t i = 0; i < v.size() && have < per; ++i)
                if (onSide(v[i].second) && std::find(pick.begin(), pick.end(), v[i].second) == pick.end()) { pick.push_back(v[i].second); ++have; }
        }
        for (const auto& id : pick) P.standOuts.push_back(player_card(w, s, id, fmt("%.1f WAR", P.war[id])));
        // every player's WAR card for the team tabs (the top few a team)
    }
    // the award winners: the all-league ballot (management's honours)
    std::vector<std::string> ids;
    for (const auto& [id, f] : w.files)
        if (const SeasonLine* l = f.line_of(s); l && l->allPro) ids.push_back(id);
    std::sort(ids.begin(), ids.end());
    for (const auto& id : ids) {
        OJson c = player_card(w, s, id, P.hasWar && P.war.count(id) ? fmt("All-league; %.1f WAR", P.war[id]) : "All-league");
        P.allLeague.push_back(std::move(c));
    }
    // breakouts and disappointments: the biggest WAR rises and falls on last season
    const auto prev = w.analytics.war.find(s - 1);
    if (P.hasWar && prev != w.analytics.war.end() && !prev->second.empty()) {
        const double atLeast = dv(R, "players", "moveAtLeast", 0.5), from = dv(R, "players", "disappointmentFrom", 1.0);
        std::vector<std::pair<double, std::string>> up, down;
        for (const auto& [id, x] : P.war) {
            const auto p = prev->second.find(id);
            if (p == prev->second.end()) continue;
            const double d = x - p->second;
            if (d >= atLeast) up.push_back({d, id});
            if (d <= -atLeast && p->second >= from) down.push_back({d, id});
        }
        auto order = [](std::vector<std::pair<double, std::string>>& v, bool rise) {
            std::stable_sort(v.begin(), v.end(), [&](const auto& a, const auto& b) { return a.first != b.first ? (rise ? a.first > b.first : a.first < b.first) : a.second < b.second; });
        };
        order(up, true);
        order(down, false);
        for (const auto& [d, id] : up) P.breakouts.push_back(player_card(w, s, id, fmt("%.1f WAR", P.war[id]) + fmt(", up from %.1f", prev->second.at(id))));
        for (const auto& [d, id] : down) P.disappointments.push_back(player_card(w, s, id, fmt("%.1f WAR", P.war[id]) + fmt(", down from %.1f", prev->second.at(id))));
    }
    // the rookie class: #76's measured value this season, with draft night beside it
    std::vector<const PickGrade*> rk;
    for (const auto& pg : w.pickGrades)
        if (pg.year == s && pg.seasons.count(s)) rk.push_back(&pg);
    std::stable_sort(rk.begin(), rk.end(), [&](const PickGrade* a, const PickGrade* b) {
        return a->seasons.at(s) != b->seasons.at(s) ? a->seasons.at(s) > b->seasons.at(s) : a->playerId < b->playerId;
    });
    for (const PickGrade* pg : rk) {
        if (pg->seasons.at(s) <= 0) continue;
        std::string head = pg->number ? "Round " + std::to_string(pg->round) + ", pick " + std::to_string(pg->number) : std::string("Undrafted");
        head += fmt(": worth %.1f %% of the cap this season", 100.0 * pg->seasons.at(s));
        for (const auto& ng : pg->night)
            if (ng.grader == "media" && !ng.letter.empty()) head += "; draft night: the media's " + ng.letter;
        if (!pg->career.empty()) head += "; so far: " + pg->career;
        if (P.hasWar && P.war.count(pg->playerId)) head += fmt("; %.1f WAR", P.war[pg->playerId]);
        OJson c = player_card(w, s, pg->playerId, head);
        if (c.value("team", "").empty() || c.value("team", "") != pg->team) c["team"] = pg->team; // the drafting club's rookie
        P.rookies.push_back(std::move(c));
    }
    return P;
}
OJson top_n(const OJson& cards, int n)
{
    OJson out = OJson::array();
    for (const auto& c : cards)
        if (static_cast<int>(out.size()) < n) out.push_back(c);
    return out;
}

// ---------------------------------------------------------------- records and milestones

// Career totals of one count through a season (the analytics' seasons; they begin with the save).
double career_through(const World& w, const std::string& id, PC k, int through)
{
    double t = 0;
    for (const auto& [s, m] : w.analytics.players) {
        if (s > through) break;
        const auto p = m.find(id);
        if (p != m.end()) t += at(p->second.c, k);
    }
    return t;
}
int count_index(const std::string& stat)
{
    for (int i = 0; i < kPlayerCounts; ++i)
        if (stat == player_count_name(i)) return i;
    return -1;
}
int recorded_before(const World& w, int s)
{
    int n = 0;
    for (const auto& [x, m] : w.analytics.players) n += x < s && !m.empty();
    return n;
}

struct RecordCards {
    OJson league = OJson::array();                  // league records (single season, career, club seasons)
    std::map<std::string, OJson> club;              // team -> the club's single-season player records
    OJson milestones = OJson::array();
};
RecordCards records(const World& w, const SeasonResult& sr)
{
    const Json& R = RJ(w);
    const int s = sr.season;
    RecordCards out;
    const Json& RS = R.value("records", Json::object());
    const int minSeasons = RS.value("minSeasons", 3);
    const auto cur = w.analytics.players.find(s);
    const bool playerRecords = cur != w.analytics.players.end() && recorded_before(w, s) >= minSeasons;
    int firstRecorded = 0;
    for (const auto& [x, m] : w.analytics.players)
        if (!m.empty()) { firstRecorded = x; break; }
    if (playerRecords) {
        const Json stats = RS.value("stats", Json::object());
        for (auto it = stats.begin(); it != stats.end(); ++it) {
            const int k = count_index(it.key());
            if (k < 0) continue;
            const PC pc = static_cast<PC>(k);
            const std::string label = it.value().get<std::string>();
            // the best before this season, league-wide and by club
            double best = 0;
            std::string bestId;
            int bestSeason = 0;
            std::map<std::string, std::tuple<double, std::string, int>> clubBest;
            for (const auto& [x, m] : w.analytics.players) {
                if (x >= s) break;
                for (const auto& [id, a] : m) {
                    const double v = at(a.c, pc);
                    if (v > best) { best = v; bestId = id; bestSeason = x; }
                    auto& cb = clubBest[a.team];
                    if (v > std::get<0>(cb)) cb = {v, id, x};
                }
            }
            double top = 0;
            std::string topId;
            std::map<std::string, std::pair<double, std::string>> clubTop;
            for (const auto& [id, a] : cur->second) {
                const double v = at(a.c, pc);
                if (v > top || (v == top && id < topId)) { top = v; topId = id; }
                auto& ct = clubTop[a.team];
                if (v > ct.first) ct = {v, id};
            }
            if (top > best && best > 0)
                out.league.push_back(player_card(w, s, topId, "League record: " + thousands(top) + " " + label + " in a season (the old mark " + thousands(best) + ", " +
                                                                   pname(w, bestId) + " in " + std::to_string(bestSeason) + ")"));
            for (const auto& [team, ct] : clubTop) {
                if (team.empty()) continue;
                const auto cb = clubBest.find(team);
                const double old = cb == clubBest.end() ? 0.0 : std::get<0>(cb->second);
                if (ct.first > old && old > 0)
                    out.club[team].push_back(player_card(w, s, ct.second, "Club record: " + thousands(ct.first) + " " + label + " in a season for " + tname(w, team) + " (the old mark " +
                                                                              thousands(old) + ", " + pname(w, std::get<1>(cb->second)) + " in " + std::to_string(std::get<2>(cb->second)) + ")"));
            }
        }
        // career records: a new leader in a career total
        for (const auto& st : RS.value("career", Json::array())) {
            const int k = count_index(st.get<std::string>());
            if (k < 0) continue;
            const PC pc = static_cast<PC>(k);
            const std::string label = RS.at("stats").value(st.get<std::string>(), st.get<std::string>());
            std::map<std::string, double> before, after;
            for (const auto& [x, m] : w.analytics.players) {
                if (x > s) break;
                for (const auto& [id, a] : m) {
                    if (x < s) before[id] += at(a.c, pc);
                    after[id] += at(a.c, pc);
                }
            }
            auto lead = [](const std::map<std::string, double>& m) {
                std::pair<double, std::string> b{0.0, ""};
                for (const auto& [id, v] : m)
                    if (v > b.first) b = {v, id};
                return b;
            };
            const auto ob = lead(before), nb = lead(after);
            if (!nb.second.empty() && nb.second != ob.second && nb.first > ob.first && ob.first > 0)
                out.league.push_back(player_card(w, s, nb.second, "Career record: " + thousands(nb.first) + " " + label + " (passing " + pname(w, ob.second) + "'s " + thousands(ob.first) +
                                                                      "; counted since " + std::to_string(firstRecorded) + ")"));
        }
    }
    // club seasons from the results: most points, fewest allowed, most wins (records since the league began)
    int prior = 0;
    for (const auto& h : w.history) prior += h.season < s;
    if (prior >= minSeasons) {
        struct Best { double v = 0; std::string team; int season = 0; bool set = false; };
        Best pf, pa, wins;
        for (const auto& h : w.history) {
            if (h.season >= s) continue;
            for (const auto& r : h.standings.teams) {
                if (!pf.set || r.pf > pf.v) pf = {static_cast<double>(r.pf), r.teamId, h.season, true};
                if (r.w + r.l + r.t > 0 && (!pa.set || r.pa < pa.v)) pa = {static_cast<double>(r.pa), r.teamId, h.season, true};
                if (!wins.set || r.w > wins.v) wins = {static_cast<double>(r.w), r.teamId, h.season, true};
            }
        }
        for (const auto& r : sr.standings.teams) {
            auto cardFor = [&](const std::string& what, double v, const Best& b) {
                OJson c = card(tname(w, r.teamId), "League record: " + thousands(v) + " " + what + " in a season (the old mark " + thousands(b.v) + ", " + tname(w, b.team) + " in " +
                                                       std::to_string(b.season) + ")",
                               OJson::array({link("team", r.teamId)}));
                c["team"] = r.teamId;
                out.league.push_back(std::move(c));
            };
            if (pf.set && r.pf > pf.v) cardFor("points scored", r.pf, pf);
            if (pa.set && r.w + r.l + r.t > 0 && r.pa < pa.v) cardFor("points allowed (fewest)", r.pa, pa);
            if (wins.set && r.w > wins.v) cardFor("wins", r.w, wins);
        }
    }
    // milestones: career marks reached this season
    const Json& M = R.value("milestones", Json::object());
    if (cur != w.analytics.players.end())
        for (const auto& [id, a] : cur->second) {
            for (auto it = M.begin(); it != M.end(); ++it) {
                const int k = count_index(it.key());
                if (k < 0) continue;
                const PC pc = static_cast<PC>(k);
                const double after = career_through(w, id, pc, s), before = after - at(a.c, pc);
                const auto marks = marks_crossed(before, after, it.value().get<std::vector<double>>());
                if (marks.empty()) continue;
                const std::string label = RS.value("stats", Json::object()).value(it.key(), it.key());
                out.milestones.push_back(player_card(w, s, id, "Passed " + thousands(marks.back()) + " career " + label + " (" + thousands(after) + "; counted since " +
                                                                   std::to_string(firstRecorded) + ")"));
            }
        }
    if (M.contains("games"))
        for (const auto& [id, f] : w.files) {
            const SeasonLine* l = f.line_of(s);
            if (!l || l->gamesActive <= 0) continue;
            int after = 0;
            for (const auto& x : f.seasons)
                if (x.season <= s) after += x.gamesActive;
            const auto marks = marks_crossed(after - l->gamesActive, after, M.at("games").get<std::vector<double>>());
            if (!marks.empty()) out.milestones.push_back(player_card(w, s, id, "Played his " + ordinal(static_cast<int>(marks.back())) + " game (" + std::to_string(after) + " in all)"));
        }
    if (M.contains("coachWins"))
        for (const auto& t : w.L.teams) {
            const Holder hc = coach_of(w, t.id, "Head coach", s);
            if (hc.id.empty()) continue;
            const Staff* st = find_staff(w, hc.id);
            const RetiredPerson* rp = st ? nullptr : retired_person(w, hc.id);
            const std::vector<CareerJob>* career = st ? &st->career : rp ? &rp->career : nullptr;
            if (!career) continue;
            int before = 0, now = 0;
            for (const auto& j : *career) {
                if (j.role != "Head coach" || j.team.empty()) continue;
                for (const auto& h : w.history) {
                    if (h.season < j.from || (j.to != 0 && h.season > j.to) || h.season > s) continue;
                    const TeamRecord* r = rec_of(h, j.team);
                    if (!r) continue;
                    if (h.season < s) before += r->w;
                    else if (j.team == t.id) now += r->w;
                }
            }
            const auto marks = marks_crossed(before, before + now, M.at("coachWins").get<std::vector<double>>());
            if (marks.empty()) continue;
            OJson c = card("Head coach " + hc.name + ", " + t.fullName, "Reached " + thousands(marks.back()) + " wins as a head coach (" + std::to_string(before + now) + ")",
                           OJson::array({link("staff", hc.id), link("team", t.id)}));
            c["team"] = t.id;
            out.milestones.push_back(std::move(c));
        }
    return out;
}

// ---------------------------------------------------------------- moves (#72)

OJson move_card(const World& w, const DealRecord& d, int s)
{
    const auto& sg = d.seasons.at(s);
    std::string what;
    if (d.kind == "trade") {
        std::string in;
        for (const auto& id : d.playersIn) in += (in.empty() ? "" : ", ") + pname(w, id);
        what = "Trade with " + tname(w, d.otherTeam) + (in.empty() ? "" : ": got " + in);
    } else
        what = ppos(w, d.playerId) + " " + pname(w, d.playerId) + ": " + d.kind + " deal, " + money_m(d.apy) + " a year";
    OJson links = OJson::array({link("team", d.team), link("deal", std::to_string(d.id))});
    if (!d.playerId.empty()) links.push_back(link("player", d.playerId));
    OJson c = card(tname(w, d.team), what + "; this season's grade " + sg.first + (d.running.empty() ? "" : ", the whole deal so far " + d.running), std::move(links));
    c["team"] = d.team;
    c["deal"] = d.id;
    return c;
}
std::vector<const DealRecord*> season_deals(const World& w, int s, const std::string& team, bool worst)
{
    std::vector<const DealRecord*> v;
    for (const auto& d : w.deals)
        if ((team.empty() || d.team == team) && d.seasons.count(s)) v.push_back(&d);
    std::stable_sort(v.begin(), v.end(), [&](const DealRecord* a, const DealRecord* b) {
        const double x = a->seasons.at(s).second, y = b->seasons.at(s).second;
        return x != y ? (worst ? x < y : x > y) : a->id < b->id;
    });
    return v;
}
OJson moves(const World& w, int s, const std::string& team, bool worst, int n)
{
    OJson out = OJson::array();
    for (const DealRecord* d : season_deals(w, s, team, worst)) {
        if (static_cast<int>(out.size()) >= n) break;
        const double r = d->seasons.at(s).second;
        if (worst ? r >= 0 : r <= 0) break; // a steal pays more than it costs; a miss less
        out.push_back(move_card(w, *d, s));
    }
    return out;
}

// ---------------------------------------------------------------- schemes

const Json* family_entry(const World& w, bool offence, const std::string& fam)
{
    const Json& S = w.dir.cached("schemes/schemes.json");
    const char* list = offence ? "offence" : "defensiveFamilies";
    if (!S.contains(list)) return nullptr;
    for (const auto& f : S.at(list))
        if (f.value("id", "") == fam) return &f;
    return nullptr;
}
std::string family_label(const World& w, bool offence, const std::string& fam)
{
    const Json* f = family_entry(w, offence, fam);
    return f ? f->value("label", fam) : fam;
}
std::map<std::string, int> family_clubs(const World& w, int s, bool offence)
{
    std::map<std::string, int> m;
    const auto it = w.committee.schemeSeasons.find(s);
    if (it == w.committee.schemeSeasons.end() || !it->second.contains("teams")) return m;
    for (auto t = it->second.at("teams").begin(); t != it->second.at("teams").end(); ++t)
        if (t.value().is_array() && t.value().size() >= 2) m[t.value()[offence ? 0 : 1].get<std::string>()]++;
    return m;
}

// ---------------------------------------------------------------- tabs

OJson season_tab(const World& w, const SeasonResult& sr, const PlayerSections&)
{
    const Json& R = RJ(w);
    const int s = sr.season;
    OJson T = tab("season", "The season");
    const std::string champ = sr.bracket.champion;
    // the champion's story: record, turning point, playoff run, the final
    if (!champ.empty()) {
        OJson cards = OJson::array();
        const OJson tl = OJson::array({link("team", champ)});
        if (const TeamRecord* r = rec_of(sr, champ)) {
            std::string b = record_text(*r) + ", " + ordinal(r->divRank) + " in the division";
            if (r->seed) b += ", the " + ordinal(r->seed) + " seed";
            b += "; " + thousands(r->pf) + " points for, " + thousands(r->pa) + " against";
            cards.push_back(card("The record", b, tl));
        }
        const auto gs = games_of(sr, champ);
        std::vector<bool> wins;
        for (const auto& g : gs) wins.push_back(g.pf > g.pa);
        const auto [len, from] = longest_win_streak(wins);
        if (len >= iv(R, "teams", "streakFrom", 3) && from >= 0) {
            const auto& a = gs[static_cast<std::size_t>(from)];
            const auto& b = gs[static_cast<std::size_t>(from + len - 1)];
            std::string bl = std::to_string(len) + " straight wins from week " + std::to_string(a.week) + " to week " + std::to_string(b.week);
            if (from > 0) {
                int wn = 0, ln = 0;
                for (int i = 0; i < from; ++i) (wins[static_cast<std::size_t>(i)] ? wn : ln)++;
                bl += ", from " + std::to_string(wn) + "-" + std::to_string(ln);
            }
            bl += ", starting " + std::string(a.home ? "against " : "at ") + tname(w, a.opp) + " (" + std::to_string(a.pf) + "-" + std::to_string(a.pa) + ")";
            cards.push_back(card("The turning point", bl, tl));
        }
        std::string run;
        const PlayoffGame* fin = nullptr;
        for (const auto& rd : sr.bracket.rounds)
            for (const auto& g : rd.games) {
                if (g.home != champ && g.away != champ) continue;
                if (rd.conference.empty()) { fin = &g; continue; }
                const bool h = g.home == champ;
                run += (run.empty() ? "" : "; ") + rd.name + ": " + (h ? std::to_string(g.homeScore) + "-" + std::to_string(g.awayScore) + " over " + tname(w, g.away)
                                                                    : std::to_string(g.awayScore) + "-" + std::to_string(g.homeScore) + " at " + tname(w, g.home));
            }
        if (!run.empty()) cards.push_back(card("The playoff run", run, tl));
        if (fin) {
            const bool h = fin->home == champ;
            const std::string opp = h ? fin->away : fin->home;
            cards.push_back(card("The final", tname(w, champ) + " " + std::to_string(h ? fin->homeScore : fin->awayScore) + ", " + tname(w, opp) + " " +
                                                  std::to_string(h ? fin->awayScore : fin->homeScore) + (fin->site.empty() ? "" : " (" + fin->site + ")"),
                                 OJson::array({link("team", champ), link("team", opp)})));
        }
        add_section(T, section("champion", "The champion's story: " + tname(w, champ), cards));
    }
    // stand-out teams: against expectation, the champion, the best units
    {
        OJson cards = OJson::array();
        std::vector<std::tuple<double, std::string, Expect>> v;
        for (const auto& r : sr.standings.teams) {
            const Expect e = expected_wins(w, sr, r.teamId);
            if (e.wins >= 0) v.push_back({r.w + 0.5 * r.t - e.wins, r.teamId, e});
        }
        std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return std::get<0>(a) != std::get<0>(b) ? std::get<0>(a) > std::get<0>(b) : std::get<1>(a) < std::get<1>(b); });
        for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < iv(R, "teams", "standOuts", 3); ++i) {
            const auto& [d, team, e] = v[i];
            if (d <= 0) break;
            OJson c = card(tname(w, team), record_text(*rec_of(sr, team)) + fmt(" against %.1f expected wins (", e.wins) + e.source + fmt("): %+.1f", d), OJson::array({link("team", team)}));
            c["team"] = team;
            cards.push_back(std::move(c));
        }
        if (!champ.empty()) cards.push_back(card(tname(w, champ), "Won the " + w.L.championship, OJson::array({link("team", champ)})));
        const bool epa = epa_season(w, s);
        for (int side = 0; side < 2; ++side) {
            std::map<std::string, double> vals;
            const auto ranks = unit_ranks(w, s, side == 0, epa, &vals);
            for (const auto& [team, rk] : ranks)
                if (rk == 1) {
                    std::string b = side == 0 ? "The best offence" : "The best defence";
                    b += epa ? fmt(" by EPA: %+.3f a play", side == 0 ? vals[team] : -vals[team]) : fmt(" by points: %.1f a game", side == 0 ? vals[team] : -vals[team]);
                    cards.push_back(card(tname(w, team), b, OJson::array({link("team", team)})));
                }
        }
        add_section(T, section("teams", "Stand-out teams", cards));
    }
    // the highest-scoring game (regular season and playoffs)
    {
        int most = -1;
        std::string title, blurb, home, away;
        for (const auto& g : sr.results)
            if (g.homeScore + g.awayScore > most) {
                most = g.homeScore + g.awayScore;
                home = g.home;
                away = g.away;
                title = "Week " + std::to_string(g.week);
                blurb = tname(w, g.away) + " " + std::to_string(g.awayScore) + " at " + tname(w, g.home) + " " + std::to_string(g.homeScore);
            }
        for (const auto& rd : sr.bracket.rounds)
            for (const auto& g : rd.games)
                if (g.homeScore + g.awayScore > most) {
                    most = g.homeScore + g.awayScore;
                    home = g.home;
                    away = g.away;
                    title = rd.name;
                    blurb = tname(w, g.away) + " " + std::to_string(g.awayScore) + " at " + tname(w, g.home) + " " + std::to_string(g.homeScore);
                }
        if (most > 0) add_section(T, section("highest_scoring", "The highest-scoring game", OJson::array({card(title, blurb + ": " + std::to_string(most) + " points",
                                                                                                                    OJson::array({link("team", away), link("team", home)}))})));
    }
    // the biggest upsets: #126's closing line (betting on); off, there is no stored pre-game win chance (see notBuilt)
    if (odds_on(w)) {
        std::vector<ReviewGame> games;
        for (const auto& g : sr.results) {
            if (g.homeScore == g.awayScore || g.gameId.empty()) continue;
            const bool hw = g.homeScore > g.awayScore;
            ReviewGame r{g.gameId, hw ? g.home : g.away, hw ? g.away : g.home, hw ? g.homeScore : g.awayScore, hw ? g.awayScore : g.homeScore, g.week, -1};
            r.winnerChance = closing_win_chance(w, g.gameId, r.winner, s);
            games.push_back(r);
        }
        OJson cards = OJson::array();
        for (const auto& u : biggest_upsets(games, dv(R, "teams", "upsetUnder", 0.4), iv(R, "teams", "upsets", 3)))
            cards.push_back(card("Week " + std::to_string(u.week) + ": " + tname(w, u.winner),
                                 fmt("Won at %.0f %% on the closing line: ", 100.0 * u.winnerChance) + tname(w, u.winner) + " " + std::to_string(u.winnerScore) + ", " + tname(w, u.loser) + " " +
                                     std::to_string(u.loserScore),
                                 OJson::array({link("game", u.gameId), link("team", u.winner), link("team", u.loser)})));
        add_section(T, section("upsets", "Biggest upsets", cards));
    }
    return T;
}

OJson players_tab(const World& w, const PlayerSections& P)
{
    const Json& R = RJ(w);
    OJson T = tab("players", "Players");
    OJson so = P.standOuts;
    for (const auto& c : P.allLeague) {
        bool listed = false;
        for (const auto& x : so) listed = listed || x.value("player", "") == c.value("player", "");
        if (!listed) so.push_back(c);
    }
    add_section(T, section("standouts", "Stand-out players", so, P.hasWar ? "" : "the award winners (no WAR without the sim's games)"));
    add_section(T, section("breakouts", "Breakouts", top_n(P.breakouts, iv(R, "players", "breakouts", 3))));
    add_section(T, section("disappointments", "Disappointments", top_n(P.disappointments, iv(R, "players", "disappointments", 3))));
    add_section(T, section("rookies", "The rookie class", top_n(P.rookies, iv(R, "players", "rookies", 5))));
    return T;
}

OJson coaches_tab(const World& w, const SeasonResult& sr)
{
    const Json& R = RJ(w);
    const int s = sr.season;
    OJson T = tab("coaches", "Coaches and front offices");
    const bool epa = epa_season(w, s) && epa_season(w, s - 1);
    const bool hasPrev = season_of(w, s - 1) != nullptr;
    std::map<std::string, int> offNow, offPrev, defNow, defPrev;
    if (hasPrev) {
        offNow = unit_ranks(w, s, true, epa);
        offPrev = unit_ranks(w, s - 1, true, epa);
        defNow = unit_ranks(w, s, false, epa);
        defPrev = unit_ranks(w, s - 1, false, epa);
    }
    const std::string measure = epa ? "EPA a play" : "points a game";
    // stand-out coaches: head coaches by wins over expectation; coordinators by their unit's rise in rank on last season
    {
        OJson cards = OJson::array();
        std::vector<std::tuple<double, std::string, Holder, Expect>> hcs;
        for (const auto& t : w.L.teams) {
            const Holder h = coach_of(w, t.id, "Head coach", s);
            const TeamRecord* r = rec_of(sr, t.id);
            const Expect e = expected_wins(w, sr, t.id);
            if (h.id.empty() || !r || e.wins < 0) continue;
            hcs.push_back({r->w + 0.5 * r->t - e.wins, t.id, h, e});
        }
        std::stable_sort(hcs.begin(), hcs.end(), [](const auto& a, const auto& b) { return std::get<0>(a) != std::get<0>(b) ? std::get<0>(a) > std::get<0>(b) : std::get<1>(a) < std::get<1>(b); });
        for (std::size_t i = 0; i < hcs.size() && static_cast<int>(i) < iv(R, "coaches", "headCoaches", 2); ++i) {
            const auto& [d, team, h, e] = hcs[i];
            if (d <= 0) break;
            OJson c = card("Head coach " + h.name + ", " + tname(w, team), record_text(*rec_of(sr, team)) + fmt(" against %.1f expected (", e.wins) + e.source + fmt("): %+.1f wins", d),
                           OJson::array({link("staff", h.id), link("team", team)}));
            c["team"] = team;
            cards.push_back(std::move(c));
        }
        for (int side = 0; side < 2 && hasPrev; ++side) {
            const auto& now = side == 0 ? offNow : defNow;
            const auto& prev = side == 0 ? offPrev : defPrev;
            const std::string role = side == 0 ? "Offensive coordinator" : "Defensive coordinator";
            std::vector<std::tuple<int, std::string, Holder>> v;
            for (const auto& [team, rk] : now) {
                const auto p = prev.find(team);
                const Holder h = coach_of(w, team, role, s);
                if (p == prev.end() || h.id.empty()) continue;
                if (p->second - rk >= iv(R, "coaches", "rankRiseFrom", 3)) v.push_back({p->second - rk, team, h});
            }
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return std::get<0>(a) != std::get<0>(b) ? std::get<0>(a) > std::get<0>(b) : std::get<1>(a) < std::get<1>(b); });
            for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < iv(R, "coaches", "coordinators", 2); ++i) {
                const auto& [rise, team, h] = v[i];
                OJson c = card(role + " " + h.name + ", " + tname(w, team),
                               std::string(side == 0 ? "The offence" : "The defence") + " ranked " + ordinal(now.at(team)) + " by " + measure + ", up from " + ordinal(prev.at(team)),
                               OJson::array({link("staff", h.id), link("team", team)}));
                c["team"] = team;
                cards.push_back(std::move(c));
            }
        }
        add_section(T, section("standout_coaches", "Stand-out coaches", cards, "the unit's rise on last season stands in for its preseason expectation (none recorded)"));
    }
    // the best hire at each major staff position: this season's new hires, by how far the first season beat expectation
    {
        OJson cards = OJson::array();
        for (const char* role : {"Head coach", "Offensive coordinator", "Defensive coordinator", "General manager"}) {
            const std::string r = role;
            double best = 0;
            OJson pick;
            for (const auto& t : w.L.teams) {
                const Holder h = r == "General manager" ? gm_of_season(w, t.id, s) : coach_of(w, t.id, r, s);
                if (h.id.empty() || h.from != s) continue;
                double score = 0;
                std::string why;
                if (r == "Head coach" || r == "General manager") {
                    const Expect e = expected_wins(w, sr, t.id);
                    const TeamRecord* rec = rec_of(sr, t.id);
                    if (e.wins < 0 || !rec) continue;
                    score = rec->w + 0.5 * rec->t - e.wins;
                    why = "First season: " + record_text(*rec) + fmt(" against %.1f expected (", e.wins) + e.source + ")";
                } else {
                    const bool off = r == "Offensive coordinator";
                    const auto& now = off ? offNow : defNow;
                    const auto& prev = off ? offPrev : defPrev;
                    if (!now.count(t.id) || !prev.count(t.id)) continue;
                    score = prev.at(t.id) - now.at(t.id);
                    why = std::string("First season: the ") + (off ? "offence" : "defence") + " " + ordinal(now.at(t.id)) + " by " + measure + ", from " + ordinal(prev.at(t.id));
                }
                if (score > best) {
                    best = score;
                    pick = card(r + ": " + h.name + ", " + t.fullName, why, OJson::array({link(h.id == "you" ? "you" : "staff", h.id), link("team", t.id)}));
                    pick["team"] = t.id;
                }
            }
            if (!pick.is_null()) cards.push_back(pick);
        }
        add_section(T, section("best_hires", "The best hire at each major staff position", cards));
    }
    // #16's executive of the year
    if (const auto it = w.execOfYear.find(s); it != w.execOfYear.end()) {
        std::string team;
        for (const auto& t : w.seatTerms)
            if (t.person == it->second && t.from <= s && (t.to == 0 || t.to >= s)) team = t.team;
        OJson c = card(staff_name(w, it->second) + (team.empty() ? "" : ", " + tname(w, team)), "Executive of the Year (the media's vote)",
                       OJson::array({link(it->second == "you" ? "you" : "staff", it->second)}));
        if (!team.empty()) c["team"] = team;
        add_section(T, section("exec_of_year", "Executive of the Year", OJson::array({c})));
    }
    const int n = iv(R, "coaches", "moves", 3);
    add_section(T, section("best_moves", "Best moves", moves(w, s, "", false, n), "#72's season grades: what each move produced against what it cost"));
    add_section(T, section("worst_moves", "Worst moves", moves(w, s, "", true, n), "#72's season grades"));
    return T;
}

OJson records_tab(const RecordCards& rc)
{
    OJson T = tab("records", "Records and milestones");
    OJson club = OJson::array();
    for (const auto& [team, cards] : rc.club)
        for (const auto& c : cards) club.push_back(c);
    add_section(T, section("records", "Records set", rc.league));
    add_section(T, section("club_records", "Club records", club));
    add_section(T, section("milestones", "Milestones", rc.milestones));
    return T;
}

OJson farewells_tab(const World& w, int s)
{
    const Json& R = RJ(w);
    OJson T = tab("farewells", "Farewells");
    struct F { int honours = 0, seasons = 0; const RetiredPerson* r = nullptr; };
    std::vector<F> v;
    for (const auto& r : w.retiredPeople) {
        if (r.season != s) continue;
        F f;
        f.r = &r;
        if (r.kind == "player") {
            if (const auto it = w.files.find(r.id); it != w.files.end()) f.honours = it->second.proBowls + it->second.allPros;
            f.seasons = r.seasonsPlayed;
            if (f.seasons < iv(R, "farewells", "seasonsFrom", 10) && f.honours < iv(R, "farewells", "honoursFrom", 1)) continue;
        } else {
            for (const auto& j : r.career)
                if (j.role == "Head coach") f.seasons += (j.to ? j.to : s) - j.from + 1;
            if (f.seasons < iv(R, "farewells", "coachSeasonsFrom", 5)) continue;
        }
        v.push_back(f);
    }
    std::stable_sort(v.begin(), v.end(), [](const F& a, const F& b) { return a.honours != b.honours ? a.honours > b.honours : a.seasons > b.seasons; });
    OJson cards = OJson::array();
    for (const auto& f : v) {
        if (static_cast<int>(cards.size()) >= iv(R, "farewells", "most", 8)) break;
        const RetiredPerson& r = *f.r;
        std::string b;
        if (r.kind == "player") {
            b = std::to_string(f.seasons) + " seasons";
            if (const auto it = w.files.find(r.id); it != w.files.end()) {
                if (it->second.proBowls) b += ", " + std::to_string(it->second.proBowls) + " Pro Bowl" + (it->second.proBowls == 1 ? "" : "s");
                if (it->second.allPros) b += ", " + std::to_string(it->second.allPros) + " all-league";
            }
        } else
            b = std::to_string(f.seasons) + " seasons as a head coach";
        b += "; retired at " + std::to_string(r.age);
        OJson c = card((r.kind == "player" ? r.position + " " : r.role + " ") + r.name() + (r.lastTeam.empty() ? "" : ", " + tname(w, r.lastTeam)), b,
                       OJson::array({link(r.kind == "player" ? "player" : "staff", r.id)}));
        c["team"] = r.lastTeam;
        cards.push_back(std::move(c));
    }
    add_section(T, section("retirements", "Retirements of note", cards, "the league year's retirements join this tab when they're announced"));
    OJson hof = OJson::array();
    for (const auto& vt : w.hall.votes) {
        if (vt.season != s) continue;
        for (const auto& f : vt.finalists)
            if (f.elected)
                hof.push_back(card(f.name + " (" + f.route + ")", fmt("Elected with %.0f %% of the ballots", 100.0 * f.share) + "; class of " + std::to_string(vt.classYear),
                                   OJson::array({link("person", f.person)})));
    }
    add_section(T, section("hall_of_fame", "The Hall of Fame class", hof));
    return T;
}

OJson trends_tab(const World& w, int s)
{
    OJson T = tab("trends", "Trends");
    // scheme shares and eras (#123)
    {
        OJson cards = OJson::array();
        const auto eras = all_eras(w);
        if (const SchemeEra* e = era_of_season(eras, s)) cards.push_back(card(era_title(*e), "The era this season belongs to"));
        else cards.push_back(card("Transition years", "No scheme era runs this season"));
        for (const auto& e : eras) {
            if (e.seeded) continue;
            if (e.to == s) cards.push_back(card(era_title(e), "Ended this season"));
        }
        const int clubs = static_cast<int>(w.L.teams.size());
        for (int side = 0; side < 2; ++side) {
            const auto m = family_clubs(w, s, side == 0);
            if (m.empty()) continue;
            std::vector<std::pair<int, std::string>> v;
            for (const auto& [f, n] : m) v.push_back({n, f});
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            std::string b;
            for (std::size_t i = 0; i < v.size() && i < 4; ++i)
                b += (b.empty() ? "" : ", ") + family_label(w, side == 0, v[i].second) + fmt(" %.0f %%", 100.0 * v[i].first / std::max(1, clubs));
            cards.push_back(card(side == 0 ? "Offences" : "Defences", b));
        }
        add_section(T, section("eras", "Scheme shares and eras", cards));
    }
    // stand-out schemes (#18 section 7's measure: win share by family) and any that rose or fell
    {
        const Json& R = RJ(w);
        OJson cards = OJson::array();
        const auto it = w.committee.schemeSeasons.find(s);
        for (int side = 0; side < 2 && it != w.committee.schemeSeasons.end(); ++side) {
            const char* key = side == 0 ? "offence" : "defence";
            if (!it->second.contains(key)) continue;
            std::vector<std::tuple<double, std::string, int>> v;
            for (auto f = it->second.at(key).begin(); f != it->second.at(key).end(); ++f) {
                const int teams = f.value().value("teams", 0), games = f.value().value("games", 0);
                if (teams >= iv(R, "schemes", "minTeams", 2) && games > 0) v.push_back({f.value().value("wins", 0.0) / games, f.key(), teams});
            }
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return std::get<0>(a) != std::get<0>(b) ? std::get<0>(a) > std::get<0>(b) : std::get<1>(a) < std::get<1>(b); });
            for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < iv(R, "schemes", "best", 2); ++i) {
                const auto& [ws, fam, teams] = v[i];
                cards.push_back(card(family_label(w, side == 0, fam) + (side == 0 ? " (offence)" : " (defence)"), fmt("%.3f win share", ws) + " across " + std::to_string(teams) + " clubs"));
            }
        }
        for (int side = 0; side < 2; ++side) {
            const auto now = family_clubs(w, s, side == 0), prev = family_clubs(w, s - 1, side == 0);
            if (prev.empty()) continue;
            std::set<std::string> fams;
            for (const auto& [f, n] : now) fams.insert(f);
            for (const auto& [f, n] : prev) fams.insert(f);
            for (const auto& f : fams) {
                const int a = now.count(f) ? now.at(f) : 0, b = prev.count(f) ? prev.at(f) : 0;
                if (std::abs(a - b) >= iv(R, "schemes", "shareMove", 2))
                    cards.push_back(card(family_label(w, side == 0, f) + (side == 0 ? " (offence)" : " (defence)"),
                                         std::string(a > b ? "Rose" : "Fell") + ": " + std::to_string(a) + " clubs, from " + std::to_string(b)));
            }
        }
        add_section(T, section("schemes", "Stand-out schemes", cards, "#18's measure: each family's win share this season"));
    }
    // the style numbers (#123's era rows)
    {
        OJson cards = OJson::array();
        const auto rows = era_seasons(w);
        const EraSeason* now = nullptr;
        const EraSeason* prev = nullptr;
        for (const auto& r : rows) {
            if (r.season == s) now = &r;
            if (r.season == s - 1) prev = &r;
        }
        if (now) {
            const std::pair<const char*, const char*> lab[] = {{"passRate", "Pass rate"}, {"points", "Points a team-game"}, {"playAction", "Play-action share"}, {"manRate", "Man coverage rate"}};
            for (const auto& [k, l] : lab) {
                const auto it = now->style.find(k);
                if (it == now->style.end()) continue;
                const bool pct = std::string(k) != "points";
                std::string b = pct ? fmt("%.1f %%", 100.0 * it->second) : fmt("%.1f", it->second);
                if (prev && prev->style.count(k)) b += pct ? fmt(" (last season %.1f %%)", 100.0 * prev->style.at(k)) : fmt(" (last season %.1f)", prev->style.at(k));
                cards.push_back(card(l, b));
            }
        }
        add_section(T, section("style", "The style numbers", cards));
    }
    // next year's rules (#18): the State of the League report's changes coming and this season's measured
    {
        OJson cards = OJson::array();
        if (const auto it = w.committee.reports.find(s); it != w.committee.reports.end()) {
            for (const auto& c : it->second.value("comingNextSeason", Json::array()))
                cards.push_back(card(c.value("name", ""), "In force from " + std::to_string(c.value("from", s + 1))));
            for (const auto& c : it->second.value("changesInForce", Json::array()))
                cards.push_back(card(c.value("name", ""), fmt("In force this season: %+.1f points a team-game measured", c.value("measured", 0.0)) +
                                                               fmt(" (expected %+.1f)", c.value("expected", 0.0))));
        }
        add_section(T, section("rules", "Next year's rules", cards, "the committee's new ballot is published at the combine"));
    }
    return T;
}

// The Your team tab for one club.
OJson your_team_tab(const World& w, const SeasonResult& sr, const std::string& team, const PlayerSections& P, const RecordCards& rc)
{
    const Json& R = RJ(w);
    const int s = sr.season, n = iv(R, "players", "yourTeam", 3);
    OJson T = tab("your_team", tname(w, team));
    T["team"] = team;
    // your season: record and finish against expectation, the playoffs
    if (const TeamRecord* r = rec_of(sr, team)) {
        OJson cards = OJson::array();
        std::string b = record_text(*r) + ", " + ordinal(r->divRank) + " in the division; " + thousands(r->pf) + " points for, " + thousands(r->pa) + " against";
        cards.push_back(card("The record", b, OJson::array({link("team", team)})));
        const Expect e = expected_wins(w, sr, team);
        if (e.wins >= 0) cards.push_back(card("Against expectation", fmt("%.1f expected wins (", e.wins) + e.source + fmt("): %+.1f", r->w + 0.5 * r->t - e.wins)));
        std::string po = r->seed ? "The " + ordinal(r->seed) + " seed" : std::string("Missed the playoffs");
        if (r->seed) {
            std::string last;
            for (const auto& rd : sr.bracket.rounds)
                for (const auto& g : rd.games)
                    if (g.home == team || g.away == team) {
                        const bool won = g.winner == team;
                        last = won ? (rd.conference.empty() ? "won the " + w.L.championship : "won in the " + rd.name) : "lost in the " + rd.name + " to " + tname(w, g.winner);
                    }
            if (!last.empty()) po += "; " + last;
        }
        cards.push_back(card("The playoffs", po));
        add_section(T, section("season", "Your season", cards));
    }
    // stand-outs: the club's top WAR, its all-league picks
    {
        OJson cards = OJson::array();
        if (P.hasWar) {
            std::vector<std::pair<double, std::string>> v;
            for (const auto& [id, x] : P.war)
                if (team_in(w, s, id) == team) v.push_back({x, id});
            std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
            for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < n; ++i) cards.push_back(player_card(w, s, v[i].second, fmt("%.1f WAR", v[i].first)));
        }
        for (const auto& c : filter_team(P.allLeague, team, -1)) {
            bool listed = false;
            for (const auto& x : cards) listed = listed || x.value("player", "") == c.value("player", "");
            if (!listed) cards.push_back(c);
        }
        add_section(T, section("standouts", "Your stand-outs", cards));
    }
    add_section(T, section("breakouts", "Breakouts", filter_team(P.breakouts, team, n)));
    add_section(T, section("disappointments", "Disappointments", filter_team(P.disappointments, team, n)));
    add_section(T, section("best_moves", "Your best moves", moves(w, s, team, false, 2), "#72's season grades"));
    add_section(T, section("worst_moves", "Your worst moves", moves(w, s, team, true, 2), "#72's season grades"));
    add_section(T, section("rookies", "Your rookies", filter_team(P.rookies, team, n)));
    {
        OJson cards = filter_team(rc.league, team, -1);
        if (const auto it = rc.club.find(team); it != rc.club.end())
            for (const auto& c : it->second) cards.push_back(c);
        for (const auto& c : filter_team(rc.milestones, team, -1)) cards.push_back(c);
        add_section(T, section("records", "Records and milestones", cards));
    }
    // the questions for next season: expiring stars, the cap, the draft spot
    {
        OJson cards = OJson::array();
        std::vector<std::pair<double, std::string>> exp;
        for (const auto& [id, c] : w.contracts) {
            if (c.teamId != team || c.last_real_season() != s) continue;
            const auto f = w.files.find(id);
            const SeasonLine* l = f == w.files.end() ? nullptr : f->second.line_of(s);
            const bool honoured = l && (l->proBowl || l->allPro);
            const double war = P.war.count(id) ? P.war.at(id) : 0.0;
            if (honoured || war > 0) exp.push_back({(honoured ? 100.0 : 0.0) + war, id});
        }
        std::stable_sort(exp.begin(), exp.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
        std::string stars;
        OJson links = OJson::array();
        for (std::size_t i = 0; i < exp.size() && static_cast<int>(i) < iv(R, "questions", "expiringStars", 3); ++i) {
            stars += (stars.empty() ? "" : ", ") + ppos(w, exp[i].second) + " " + pname(w, exp[i].second) + (P.war.count(exp[i].second) ? fmt(" (%.1f WAR)", P.war.at(exp[i].second)) : "");
            links.push_back(link("player", exp[i].second));
        }
        if (!stars.empty()) cards.push_back(card("Expiring stars", stars + ": their deals end this season", links));
        if (const Money cap = league_cap(w, s + 1); cap > 0)
            cards.push_back(card("The cap", money_m(cap_room(w, team, s + 1)) + " of room under next season's " + money_m(cap) + " cap, as it stands"));
        for (std::size_t i = 0; i < w.lastDraftOrder.size(); ++i)
            if (w.lastDraftOrder[i] == team) {
                std::string b = "Pick " + std::to_string(i + 1) + " in each round of the " + std::to_string(s + 1) + " draft";
                for (const auto& pk : w.picks)
                    if (pk.year == s + 1 && pk.round == 1 && pk.original == team && !pk.comp && pk.owner != team) b += "; the first-round pick belongs to " + tname(w, pk.owner);
                cards.push_back(card("The draft spot", b));
            }
        add_section(T, section("questions", "The questions for next season", cards));
    }
    return T;
}

const char* kNotBuilt[] = {
    "the national voices' bylines on the blurbs and every team's beat writer's verdict (#55's reporters as people are not built)",
    "the game of the year (every game's win-probability swing is not stored)",
    "the media's preseason picks, graded (the Predictions tab; #55's experts' picks are empty)",
    "breakouts and disappointments against expectation (only the rise and fall on last season: no preseason player expectation is recorded)",
    "stand-out coaches against their unit's preseason expectation (none is recorded: the unit's rank on last season stands in)",
};

} // namespace

// ---------------------------------------------------------------- the review

OJson season_review_build(const World& w, int season)
{
    const SeasonResult* sr = season_of(w, season);
    if (!sr) return OJson();
    const PlayerSections P = player_sections(w, season);
    const RecordCards rc = records(w, *sr);
    OJson page = {{"season", season}, {"title", "The " + std::to_string(season) + " season in review"}, {"champion", sr->bracket.champion}, {"day", w.today}};
    page["tabs"] = OJson::array({season_tab(w, *sr, P), players_tab(w, P), coaches_tab(w, *sr), records_tab(rc), farewells_tab(w, season), trends_tab(w, season),
                                 tab("predictions", "Predictions")});
    OJson teams = OJson::object(), picker = OJson::array();
    for (const auto& t : w.L.teams) {
        teams[t.id] = your_team_tab(w, *sr, t.id, P, rc);
        picker.push_back({{"id", t.id}, {"name", t.fullName}});
    }
    page["teams"] = std::move(teams);
    page["picker"] = std::move(picker);
    page["notBuilt"] = OJson::array();
    for (const char* n : kNotBuilt) page["notBuilt"].push_back(n);
    if (!odds_on(w)) page["notBuilt"].push_back("the biggest upsets with betting lines off (#14's pre-game win chance is not stored for each game)");
    if (!odds_on(w)) page["sources"]["expectation"] = "last season's pace (betting lines are off)";
    else page["sources"]["expectation"] = "the book's preseason win totals (#126)";
    return page;
}

void season_review_day(World& w)
{
    if (w.history.empty()) return;
    const SeasonResult& sr = w.history.back();
    if (w.seasonReviews.count(sr.season)) return;
    w.seasonReviews[sr.season] = season_review_build(w, sr.season);
    const Json& N = RJ(w).value("news", Json::object());
    std::string h = N.value("headline", "The {season} season in review");
    auto rep = [&](const std::string& what, const std::string& with) {
        for (std::size_t p = h.find(what); p != std::string::npos; p = h.find(what, p + with.size())) h.replace(p, what.size(), with);
    };
    rep("{season}", std::to_string(sr.season));
    rep("{champion}", tname(w, sr.bracket.champion));
    NewsItem n;
    n.day = w.today;
    n.team = sr.bracket.champion;
    n.kind = "season_review";
    n.headline = h;
    n.tier = "headline";
    w.news.push_back(n);
    league_event(w, "season_review", h, {{"season", sr.season}, {"group", N.value("group", "results_awards")}, {"link", "season_review"}});
}

OJson season_review_view(const World& w, int season, const std::string& team)
{
    if (w.seasonReviews.empty()) return OJson();
    const auto it = season ? w.seasonReviews.find(season) : std::prev(w.seasonReviews.end());
    if (it == w.seasonReviews.end() || it->second.is_null()) return OJson();
    const OJson& R = it->second;
    std::string tm = team.empty() ? w.userTeam : team;
    if (!R.at("teams").contains(tm)) tm = R.at("teams").empty() ? std::string() : R.at("teams").begin().key();
    OJson v = {{"season", R.at("season")}, {"title", R.at("title")}, {"champion", R.at("champion")}, {"team", tm}, {"yours", !tm.empty() && tm == w.userTeam}};
    v["picker"] = R.at("picker");
    OJson tabs = OJson::array();
    if (!tm.empty()) {
        OJson yt = R.at("teams").at(tm);
        if (tm == w.userTeam) yt["title"] = "Your team";
        if (!yt.at("sections").empty()) tabs.push_back(std::move(yt));
    }
    for (const auto& t : R.at("tabs")) {
        // the Farewells tab is read again: the league year's retirements join it once announced
        const OJson x = t.value("id", "") == "farewells" ? farewells_tab(w, R.value("season", 0)) : t;
        if (!x.at("sections").empty()) tabs.push_back(x);
    }
    v["tabs"] = std::move(tabs);
    v["notBuilt"] = R.at("notBuilt");
    v["sources"] = R.value("sources", OJson::object());
    return v;
}

std::vector<int> season_review_seasons(const World& w)
{
    std::vector<int> v;
    for (const auto& [s, r] : w.seasonReviews)
        if (!r.is_null()) v.push_back(s);
    return v;
}

} // namespace fmgmt
