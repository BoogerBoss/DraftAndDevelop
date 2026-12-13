// M6 the League History screen's reads. See almanac.h.
#include "footballmgmt/almanac.h"

#include <algorithm>
#include <map>
#include <set>

#include "footballmgmt/analytics.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

// single-game marks kept per stat (the book shows the top ten; a later season can only push lines out)
constexpr std::size_t kKeep = 10;

const SeasonResult* season_of(const World& w, int season)
{
    for (const auto& h : w.history)
        if (h.season == season) return &h;
    return nullptr;
}

// the finished seasons, plus this one's regular season while it's under way (its results count as they come)
std::vector<const SeasonResult*> seasons_with_results(const World& w)
{
    std::vector<const SeasonResult*> v;
    for (const auto& h : w.history) v.push_back(&h);
    if (!season_of(w, w.season.season) && !w.season.results.empty()) v.push_back(&w.season);
    return v;
}

// ties keep the earlier line (season, then week, then holder): the first to set a mark holds it
bool mark_before(const AlmanacMark& a, const AlmanacMark& b)
{
    if (a.value != b.value) return a.value > b.value;
    if (a.season != b.season) return a.season < b.season;
    if (a.week != b.week) return (a.week ? a.week : 99) < (b.week ? b.week : 99);
    return a.holder < b.holder;
}

void keep_top(std::vector<AlmanacMark>& v, std::size_t n)
{
    std::stable_sort(v.begin(), v.end(), mark_before);
    if (v.size() > n) v.resize(n);
}

std::string playoff_round_lost(const SeasonResult& h, const std::string& team)
{
    std::string last;
    for (const auto& r : h.bracket.rounds)
        for (const auto& g : r.games)
            if (g.home == team || g.away == team) {
                if (g.winner != team) return "Lost the " + r.name;
                last = r.name;
            }
    if (!last.empty() && h.bracket.champion == team) return "Champions";
    return last.empty() ? "" : "Won the " + last;
}

} // namespace

const std::vector<AlmanacStat>& almanac_stats()
{
    static const std::vector<AlmanacStat> v = {
        {"Passing yards", static_cast<int>(PC::pass_yards)},   {"Passing touchdowns", static_cast<int>(PC::pass_td)},
        {"Completions", static_cast<int>(PC::completions)},    {"Rushing yards", static_cast<int>(PC::rush_yards)},
        {"Rushing touchdowns", static_cast<int>(PC::rush_td)}, {"Receptions", static_cast<int>(PC::receptions)},
        {"Receiving yards", static_cast<int>(PC::rec_yards)},  {"Receiving touchdowns", static_cast<int>(PC::rec_td)},
        {"Tackles", static_cast<int>(PC::tackles)},            {"Sacks", static_cast<int>(PC::sacks)},
        {"Interceptions", static_cast<int>(PC::interceptions)}, {"Forced fumbles", static_cast<int>(PC::forced_fumbles)},
        {"Field goals made", static_cast<int>(PC::fg_made)},   {"Return touchdowns", static_cast<int>(PC::ret_td)},
    };
    return v;
}

std::string almanac_name(const World& w, const std::string& id)
{
    if (id == "you") return w.you.name;
    if (const Player* p = w.player(id)) return p->name();
    if (const Staff* s = find_staff(w, id)) return s->name();
    if (const RetiredPerson* r = retired_person(w, id)) return r->name();
    return id;
}

// ---------------------------------------------------------------- the record book

namespace {

// one season's single games from its logs (players), for one stat
void game_lines(const World& w, int season, int stat, const std::string& team, std::vector<AlmanacMark>& out)
{
    const auto ss = w.analytics.players.find(season);
    if (ss == w.analytics.players.end()) return;
    const auto& st = almanac_stats()[static_cast<std::size_t>(stat)];
    for (const auto& [id, ps] : ss->second)
        for (const AnGameRow& g : ps.log) {
            if (!team.empty() && g.team != team) continue;
            const double v = g.c[static_cast<std::size_t>(st.count)];
            if (v <= 0) continue;
            AlmanacMark m;
            m.stat = st.name;
            m.holder = id;
            m.team = g.team;
            m.opp = g.opp;
            m.season = season;
            m.week = g.week;
            m.value = v;
            out.push_back(m);
        }
}

} // namespace

void almanac_fold_season(World& w, int season)
{
    if (season <= w.gameMarksThrough) return;
    for (std::size_t k = 0; k < almanac_stats().size(); ++k) {
        std::vector<AlmanacMark> v;
        game_lines(w, season, static_cast<int>(k), "", v);
        // per club too, so a club's book keeps its own best games when the league's top ten moves on
        std::map<std::string, std::vector<AlmanacMark>> byTeam;
        for (const auto& m : v) byTeam[m.team].push_back(m);
        std::vector<AlmanacMark> keep = v;
        keep_top(keep, kKeep);
        for (auto& [t, tv] : byTeam) {
            keep_top(tv, 3);
            keep.insert(keep.end(), tv.begin(), tv.end());
        }
        for (const auto& m : keep) {
            GameMark g;
            g.stat = m.stat;
            g.playerId = m.holder;
            g.team = m.team;
            g.opp = m.opp;
            g.season = m.season;
            g.week = m.week;
            g.value = m.value;
            const bool dup = std::any_of(w.gameMarks.begin(), w.gameMarks.end(), [&](const GameMark& x) {
                return x.stat == g.stat && x.playerId == g.playerId && x.season == g.season && x.week == g.week && x.team == g.team;
            });
            if (!dup) w.gameMarks.push_back(g);
        }
    }
    w.gameMarksThrough = season;
}

std::vector<AlmanacMark> almanac_player_marks(const World& w, const std::string& scope, int stat, const std::string& team, int n)
{
    std::vector<AlmanacMark> out;
    const auto& stats = almanac_stats();
    for (std::size_t k = 0; k < stats.size(); ++k) {
        if (stat >= 0 && static_cast<int>(k) != stat) continue;
        const auto& st = stats[k];
        const std::size_t ci = static_cast<std::size_t>(st.count);
        std::vector<AlmanacMark> v;
        if (scope == "game") {
            for (const GameMark& g : w.gameMarks) {
                if (g.stat != st.name || (!team.empty() && g.team != team)) continue;
                v.push_back({g.stat, g.playerId, g.team, g.opp, g.season, g.week, 0, g.value, true});
            }
            for (const auto& [season, m] : w.analytics.players)
                if (season > w.gameMarksThrough) game_lines(w, season, static_cast<int>(k), team, v);
        } else if (scope == "season") {
            for (const auto& [season, m] : w.analytics.players)
                for (const auto& [id, ps] : m) {
                    if (!team.empty() && ps.team != team) continue;
                    const double x = ps.c[ci];
                    if (x > 0) v.push_back({st.name, id, ps.team, "", season, 0, 0, x, true});
                }
        } else { // career: every season's counts (at one club when `team` is given)
            std::map<std::string, AlmanacMark> sum;
            for (const auto& [season, m] : w.analytics.players)
                for (const auto& [id, ps] : m) {
                    if (!team.empty() && ps.team != team) continue;
                    const double x = ps.c[ci];
                    if (x <= 0) continue;
                    AlmanacMark& a = sum[id];
                    a.stat = st.name;
                    a.holder = id;
                    a.team = ps.team;
                    a.season = season;
                    a.value += x;
                    a.seasons++;
                }
            for (auto& [id, a] : sum) v.push_back(a);
        }
        keep_top(v, stat >= 0 ? static_cast<std::size_t>(std::max(1, n)) : 1);
        out.insert(out.end(), v.begin(), v.end());
    }
    return out;
}

std::vector<AlmanacMark> almanac_team_marks(const World& w, const std::string& scope, const std::string& team)
{
    std::vector<AlmanacMark> out;
    auto best = [&](const char* stat, std::vector<AlmanacMark> v) {
        for (auto& m : v) m.stat = stat;
        keep_top(v, 1);
        out.insert(out.end(), v.begin(), v.end());
    };
    const auto seasons = seasons_with_results(w);
    if (scope == "game") {
        std::vector<AlmanacMark> pts, margin, combined;
        for (const SeasonResult* h : seasons) {
            auto add = [&](const std::string& t, const std::string& o, int f, int a, int week) {
                if (!team.empty() && t != team) return;
                pts.push_back({"", t, t, o, h->season, week, 0, static_cast<double>(f), false});
                if (f > a) margin.push_back({"", t, t, o, h->season, week, 0, static_cast<double>(f - a), false});
            };
            auto game = [&](const std::string& home, const std::string& away, int hs, int as, int week) {
                add(home, away, hs, as, week);
                add(away, home, as, hs, week);
                if (team.empty() || home == team || away == team)
                    combined.push_back({"", home, home, away, h->season, week, 0, static_cast<double>(hs + as), false});
            };
            for (const auto& g : h->results) game(g.home, g.away, g.homeScore, g.awayScore, g.week);
            for (const auto& r : h->bracket.rounds)
                for (const auto& g : r.games) game(g.home, g.away, g.homeScore, g.awayScore, 0);
        }
        best("Most points in a game", pts);
        best("Widest winning margin", margin);
        best("Most points in a game, both teams", combined);
    } else if (scope == "season") {
        std::vector<AlmanacMark> wins, pf, pa, diff;
        for (const SeasonResult* h : seasons) {
            if (!h->complete) continue;
            for (const auto& r : h->standings.teams) {
                if (!team.empty() && r.teamId != team) continue;
                const std::string rec = r.record();
                wins.push_back({"", r.teamId, r.teamId, rec, h->season, 0, 0, static_cast<double>(r.w), false});
                pf.push_back({"", r.teamId, r.teamId, rec, h->season, 0, 0, static_cast<double>(r.pf), false});
                pa.push_back({"", r.teamId, r.teamId, rec, h->season, 0, 0, static_cast<double>(-r.pa), false});
                diff.push_back({"", r.teamId, r.teamId, rec, h->season, 0, 0, static_cast<double>(r.pf - r.pa), false});
            }
        }
        best("Most wins in a season", wins);
        best("Most points in a season", pf);
        best("Fewest points allowed in a season", pa);
        for (auto& m : out)
            if (m.value < 0) m.value = -m.value;
        best("Best point difference in a season", diff);
    } else { // all time: titles, playoff trips, wins (finished seasons)
        std::map<std::string, AlmanacMark> titles, trips, wins;
        for (const SeasonResult* h : seasons) {
            if (!h->complete) continue;
            for (const auto& r : h->standings.teams) {
                if (!team.empty() && r.teamId != team) continue;
                auto bump = [&](std::map<std::string, AlmanacMark>& m, double by) {
                    AlmanacMark& a = m[r.teamId];
                    a.holder = a.team = r.teamId;
                    a.player = false;
                    a.season = h->season;
                    a.value += by;
                    a.seasons++;
                };
                bump(wins, r.w);
                if (r.seed) bump(trips, 1);
                if (h->bracket.champion == r.teamId) bump(titles, 1);
            }
        }
        auto list = [](const std::map<std::string, AlmanacMark>& m) {
            std::vector<AlmanacMark> v;
            for (const auto& [k, a] : m) v.push_back(a);
            return v;
        };
        best("Most titles", list(titles));
        best("Most playoff trips", list(trips));
        best("Most wins", list(wins));
    }
    return out;
}

// ---------------------------------------------------------------- season by season

std::vector<AlmanacSeason> almanac_seasons(const World& w)
{
    std::vector<AlmanacSeason> out;
    // honours by season, read once from the players' files
    std::map<int, std::vector<std::string>> allLeague;
    std::map<int, int> proBowls;
    for (const auto& [id, f] : w.files)
        for (const auto& l : f.seasons) {
            if (l.allPro > 0) allLeague[l.season].push_back(id);
            if (l.proBowl > 0) proBowls[l.season]++;
        }
    for (auto it = w.history.rbegin(); it != w.history.rend(); ++it) {
        const SeasonResult& h = *it;
        if (!h.complete) continue;
        AlmanacSeason s;
        s.season = h.season;
        s.champion = h.bracket.champion;
        if (!h.bracket.rounds.empty() && !h.bracket.rounds.back().games.empty()) {
            const PlayoffGame& f = h.bracket.rounds.back().games.back();
            s.runnerUp = f.winner == f.home ? f.away : f.home;
            const int a = std::max(f.homeScore, f.awayScore), b = std::min(f.homeScore, f.awayScore);
            s.finalScore = std::to_string(a) + "-" + std::to_string(b);
        }
        const TeamRecord* top = nullptr;
        for (const auto& r : h.standings.teams)
            if (!top || r.pct() > top->pct() || (r.pct() == top->pct() && r.pf - r.pa > top->pf - top->pa)) top = &r;
        if (top) {
            s.bestTeam = top->teamId;
            s.bestRecord = top->record();
        }
        if (const auto e = w.execOfYear.find(h.season); e != w.execOfYear.end()) s.execOfYear = e->second;
        if (const auto a = allLeague.find(h.season); a != allLeague.end()) s.allLeague = a->second;
        if (const auto p = proBowls.find(h.season); p != proBowls.end()) s.proBowls = p->second;
        for (const auto& m : w.hall.members) s.hallClass += m.voteSeason == h.season;
        s.review = w.seasonReviews.count(h.season) && !w.seasonReviews.at(h.season).is_null();
        out.push_back(s);
    }
    return out;
}

// ---------------------------------------------------------------- a club's history

namespace {

// head-coach jobs from every coach's career (still working or retired)
std::vector<AlmanacTenure> coach_jobs(const World& w, const std::string& team, const std::string& role)
{
    std::vector<AlmanacTenure> v;
    auto scan = [&](const std::string& id, const std::vector<CareerJob>& career, bool working) {
        for (std::size_t i = 0; i < career.size(); ++i) {
            const CareerJob& j = career[i];
            if (j.team != team || j.role != role) continue;
            AlmanacTenure t;
            t.person = id;
            t.role = role;
            t.from = j.from;
            t.to = working && i + 1 == career.size() ? j.to : (j.to ? j.to : j.from);
            v.push_back(t);
        }
    };
    for (const auto& s : w.st.staff) scan(s.id, s.career, true);
    for (const auto& r : w.retiredPeople)
        if (r.kind == "staff") scan(r.id, r.career, false);
    return v;
}

} // namespace

std::vector<AlmanacTenure> almanac_tenures(const World& w, const std::string& team, const std::string& role)
{
    std::vector<AlmanacTenure> v;
    if (role == "General manager") {
        for (const auto& t : w.seatTerms) {
            if (t.team != team) continue;
            AlmanacTenure a;
            a.person = t.person;
            a.role = role;
            a.from = t.from;
            a.to = t.to;
            a.wins = t.wins;
            a.losses = t.losses;
            a.ties = t.ties;
            a.titles = t.titles;
            v.push_back(a);
        }
    } else {
        v = coach_jobs(w, team, role);
        // the record under him: the club's finished seasons inside his years
        for (auto& t : v)
            for (const auto& h : w.history) {
                if (!h.complete || h.season < t.from || (t.to && h.season > t.to)) continue;
                for (const auto& r : h.standings.teams)
                    if (r.teamId == team) {
                        t.wins += r.w;
                        t.losses += r.l;
                        t.ties += r.t;
                    }
                t.titles += h.bracket.champion == team;
            }
    }
    std::stable_sort(v.begin(), v.end(), [](const AlmanacTenure& a, const AlmanacTenure& b) { return a.from > b.from; });
    return v;
}

std::vector<AlmanacTeamSeason> almanac_team_seasons(const World& w, const std::string& team)
{
    std::vector<AlmanacTeamSeason> out;
    const auto hcs = almanac_tenures(w, team, "Head coach");
    const auto gms = almanac_tenures(w, team, "General manager");
    auto who = [](const std::vector<AlmanacTenure>& v, int season) {
        for (const auto& t : v) // newest first: the one who finished the season
            if (t.from <= season && (t.to == 0 || t.to >= season)) return t.person;
        return std::string();
    };
    for (auto it = w.history.rbegin(); it != w.history.rend(); ++it) {
        const SeasonResult& h = *it;
        if (!h.complete) continue;
        for (const auto& r : h.standings.teams) {
            if (r.teamId != team) continue;
            AlmanacTeamSeason s;
            s.season = h.season;
            s.record = r.record();
            s.wins = r.w;
            s.losses = r.l;
            s.ties = r.t;
            const std::string& div = w.L.team(team).divisionId;
            s.finish = std::to_string(r.divRank) + (r.divRank == 1 ? "st" : r.divRank == 2 ? "nd" : r.divRank == 3 ? "rd" : "th") + " in the " + w.L.division(div).name;
            s.playoff = r.seed > 0;
            s.divisionTitle = r.divRank == 1;
            s.champion = h.bracket.champion == team;
            s.playoffs = s.playoff ? playoff_round_lost(h, team) : "";
            // the sim's record of who coached the last game; else his coaching job
            std::string hc;
            if (const auto ts = w.analytics.teams.find(h.season); ts != w.analytics.teams.end())
                if (const auto t = ts->second.find(team); t != ts->second.end()) hc = t->second.headCoach;
            s.headCoach = hc.empty() ? who(hcs, h.season) : hc;
            s.gm = who(gms, h.season);
            out.push_back(s);
        }
    }
    return out;
}

std::vector<AlmanacPick> almanac_draft(const World& w, const std::string& team, int minRound)
{
    std::vector<AlmanacPick> out;
    for (auto it = w.draftHistory.rbegin(); it != w.draftHistory.rend(); ++it) {
        const DraftRecord& d = *it;
        if (d.team != team || (minRound > 0 && d.round > minRound)) continue;
        AlmanacPick p;
        p.year = d.year;
        p.round = d.round;
        p.number = d.number;
        p.playerId = d.playerId;
        if (const Player* pl = w.player(d.playerId)) {
            p.position = pl->position;
            p.stillHere = pl->teamId == team && pl->status != Status::Retired;
        } else if (const RetiredPerson* r = retired_person(w, d.playerId)) p.position = r->position;
        if (const auto f = w.files.find(d.playerId); f != w.files.end())
            for (const auto& l : f->second.seasons) {
                if (l.gamesActive <= 0 && l.gamesStarted <= 0) continue;
                p.seasons++;
                p.starts += l.gamesStarted;
                p.proBowls += l.proBowl > 0;
                p.allLeague += l.allPro > 0;
            }
        out.push_back(p);
    }
    return out;
}

} // namespace fmgmt

// ---------------------------------------------------------------- the soak (M6: the history reads like a real league)

namespace fmgmt {

namespace {
SoakCheck check(const char* group, const std::string& name, double v, double lo, double hi, const std::string& target, double failLo = -1e18, double failHi = 1e18)
{
    SoakCheck c;
    c.group = group;
    c.check = name;
    c.value = v;
    c.okMin = lo;
    c.okMax = hi;
    c.failMin = failLo;
    c.failMax = failHi;
    c.target = target;
    c.verdict = v < failLo || v > failHi ? "FAIL" : v < lo || v > hi ? "watch" : "ok";
    return c;
}

double record_value(const World& w, const std::string& scope, const char* stat)
{
    const auto& st = almanac_stats();
    for (std::size_t k = 0; k < st.size(); ++k)
        if (std::string(st[k].name) == stat) {
            const auto m = almanac_player_marks(w, scope, static_cast<int>(k), "", 1);
            return m.empty() ? 0.0 : m.front().value;
        }
    return 0;
}
} // namespace

std::vector<SoakCheck> history_sanity(const World& w)
{
    std::vector<SoakCheck> out;
    const auto seasons = almanac_seasons(w);
    const int n = static_cast<int>(seasons.size());
    if (n == 0) return out;
    // champions spread around (placeholder bands: over 20 seasons a real league crowns about 12-14 clubs, none more than 5 times)
    std::map<std::string, int> titles;
    int missing = 0, reviews = 0, noAllLeague = 0;
    for (const auto& s : seasons) {
        if (s.champion.empty()) ++missing;
        else titles[s.champion]++;
        reviews += s.review;
        noAllLeague += s.allLeague.empty();
    }
    int most = 0;
    for (const auto& [t, k] : titles) most = std::max(most, k);
    out.push_back(check("history", "Seasons without a champion", missing, 0, 0, "0", -1, 0.5));
    out.push_back(check("history", "Seasons without a season in review", n - reviews, 0, 0, "0", -1, 0.5));
    out.push_back(check("history", "Seasons without an All-League team", noAllLeague, 0, 0, "0", -1, 0.5));
    if (n >= 5) {
        out.push_back(check("history", "Distinct champions, share of seasons (placeholder: about 0.6-0.7 in a real league)", static_cast<double>(titles.size()) / n, 0.45, 0.9, "0.45-0.9", 0.25));
        out.push_back(check("history", "Most titles by one club, share of seasons (placeholder: about 0.25 at most)", static_cast<double>(most) / n, 0, 0.3, "0-0.3", -1, 0.5));
    }
    // records from the sim's counts (placeholder bands around a modern pro league's book)
    if (!w.analytics.players.empty()) {
        out.push_back(check("records", "Season record, passing yards", record_value(w, "season", "Passing yards"), 4500, 6500, "4500-6500", 3000, 9000));
        out.push_back(check("records", "Season record, rushing yards", record_value(w, "season", "Rushing yards"), 1600, 2500, "1600-2500", 1000, 3500));
        out.push_back(check("records", "Season record, receiving yards", record_value(w, "season", "Receiving yards"), 1500, 2300, "1500-2300", 1000, 3200));
        out.push_back(check("records", "Season record, sacks", record_value(w, "season", "Sacks"), 15, 28, "15-28", 8, 40));
        out.push_back(check("records", "Season record, interceptions", record_value(w, "season", "Interceptions"), 9, 16, "9-16", 5, 25));
        out.push_back(check("records", "Single-game record, passing yards", record_value(w, "game", "Passing yards"), 400, 650, "400-650", 250, 900));
        out.push_back(check("records", "Single-game record, rushing yards", record_value(w, "game", "Rushing yards"), 200, 320, "200-320", 120, 450));
        out.push_back(check("records", "Single-game record, receiving yards", record_value(w, "game", "Receiving yards"), 200, 340, "200-340", 120, 450));
        const auto team = almanac_team_marks(w, "season", "");
        for (const auto& m : team)
            if (m.stat == "Most points in a season") out.push_back(check("records", "Season record, team points", m.value, 480, 650, "480-650", 350, 800));
    }
    // the hall: inductees with real careers (in the save: the seeded classes don't count)
    int inN = 0, inReal = 0;
    for (const auto& m : w.hall.members) {
        if (m.seeded || m.byCommissioner || m.route != "player") continue;
        ++inN;
        int seasonsPlayed = 0, starts = 0, honours = 0;
        if (const auto f = w.files.find(m.person); f != w.files.end())
            for (const auto& l : f->second.seasons) {
                seasonsPlayed += l.gamesActive > 0;
                starts += l.gamesStarted;
                honours += 2 * (l.allPro > 0) + (l.proBowl > 0);
            }
        inReal += seasonsPlayed >= 6 && starts >= 64 && honours >= 3;
    }
    if (inN > 0) out.push_back(check("hall", "Player inductees with a real career (6+ seasons, 64+ starts, honours), share", static_cast<double>(inReal) / inN, 0.9, 1, "0.9-1", 0.6));
    return out;
}

} // namespace fmgmt
