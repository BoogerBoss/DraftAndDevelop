#include "footballmgmt/booth_feed.h"
#include "footballmgmt/jersey.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <set>

#include "footballmgmt/culture.h"
#include "footballmgmt/depth.h"

#include "footballcall/words.h"

namespace fmgmt {

namespace {
// The player in a sim person's place: the lineup, or the kicker / punter (not sim people).
const Player* who(const World& w, const SimMatch& m, int side, int person)
{
    std::string id;
    if (person == fsim::kKickerPerson) id = m.specialists[std::size_t(side)][0];
    else if (person == fsim::kPunterPerson) id = m.specialists[std::size_t(side)][1];
    else if (person >= 0 && person < fsim::kPeople) id = m.lineups[std::size_t(side)][std::size_t(person)];
    return id.empty() ? nullptr : w.player(id);
}

// A game between two teams, in the order played: the regular season, then its playoffs.
struct Meeting {
    int season = 0;
    bool playoff = false;
    std::string home, away;
    int hs = 0, as = 0;
};
std::vector<Meeting> games_of(const World& w, int from_season)
{
    std::vector<Meeting> out;
    auto season = [&](const SeasonResult& r) {
        if (r.season < from_season) return;
        for (const GameResult& g : r.results) out.push_back({r.season, false, g.home, g.away, g.homeScore, g.awayScore});
        for (const PlayoffRound& rd : r.bracket.rounds)
            for (const PlayoffGame& g : rd.games)
                if (!g.winner.empty()) out.push_back({r.season, true, g.home, g.away, g.homeScore, g.awayScore});
    };
    for (const SeasonResult& r : w.history) season(r);
    season(w.season);
    return out;
}

// Each team's season so far and the matchup (#110 C3 stories): public, from the results and standings.
void stories(World& w, const SimMatch& m, fcall::BoothInfo& info)
{
    const int season = w.year.season;
    const std::array<std::string, 2> ids = {m.request.home, m.request.away};
    const std::vector<Meeting> all = games_of(w, season - 3);
    const Standings now = compute_standings(w.L, w.season.results, w.tiebreakers, w.seed ^ Rng::hash("coin/" + std::to_string(season)));
    const SeasonResult* last = nullptr;
    for (const SeasonResult& r : w.history)
        if (r.season == season - 1) last = &r;
    for (std::size_t s = 0; s < 2; ++s) {
        const std::string& id = ids[s];
        fcall::Facts& f = info.season[s].facts;
        fcall::Tokens& t = info.season[s].tokens;
        int wins = 0, losses = 0, ties = 0, streak = 0;
        // What the record is made of (#110, Rob 2026-11-30 "so what?"): points for and against, home and road, one-score
        // games (8 points or fewer), the result before the last one.
        int pf = 0, pa = 0, hw = 0, hl = 0, hg = 0, rw = 0, rl = 0, rg = 0, cw = 0, cl = 0, cg = 0;
        double prev = 0, lastR = 0;
        const Meeting* lastGame = nullptr;
        for (const Meeting& g : all) {
            if (g.season != season || (g.home != id && g.away != id)) continue;
            const int mine = g.home == id ? g.hs : g.as, theirs = g.home == id ? g.as : g.hs;
            const int r = mine > theirs ? 1 : mine < theirs ? -1 : 0;
            if (!g.playoff) {
                wins += r > 0;
                losses += r < 0;
                ties += r == 0;
                pf += mine;
                pa += theirs;
                const bool home = g.home == id;
                (home ? hg : rg) += 1;
                if (r > 0) (home ? hw : rw) += 1;
                if (r < 0) (home ? hl : rl) += 1;
                if (std::abs(mine - theirs) <= 8) {
                    ++cg;
                    cw += r > 0;
                    cl += r < 0;
                }
            }
            streak = r == 0 ? 0 : (r > 0 ? (streak > 0 ? streak + 1 : 1) : (streak < 0 ? streak - 1 : -1));
            prev = lastR;
            lastR = r == 0 ? 0.5 : r;
            lastGame = &g;
        }
        f["point_diff"] = pf - pa;
        f["diff_abs"] = std::abs(pf - pa);
        f["games_over"] = wins - losses;
        f["home_wins"] = hw;
        f["home_losses"] = hl;
        f["home_games"] = hg;
        f["road_wins"] = rw;
        f["road_losses"] = rl;
        f["road_games"] = rg;
        f["close_wins"] = cw;
        f["close_losses"] = cl;
        f["close_games"] = cg;
        f["prev_result"] = prev; // the game before the last (1 won, -1 lost, 0.5 tied, 0 none)
        if (pf != pa) t["diff_words"] = fcall::number_words(std::abs(pf - pa)) + " points";
        if (hg > 0) t["home_record"] = fcall::record_words(hw, hl, hg - hw - hl);
        if (rg > 0) t["road_record"] = fcall::record_words(rw, rl, rg - rw - rl);
        if (cg > 0) t["close_record"] = fcall::record_words(cw, cl, cg - cw - cl);
        f["wins"] = wins;
        f["losses"] = losses;
        f["ties"] = ties;
        f["games"] = wins + losses + ties;
        f["streak"] = streak;
        f["week"] = m.request.week;
        if (lastGame) {
            const bool home = lastGame->home == id;
            const int lpf = home ? lastGame->hs : lastGame->as, lpa = home ? lastGame->as : lastGame->hs;
            f["last_result"] = lpf > lpa ? 1 : lpf < lpa ? -1 : 0.5;
            f["last_pf"] = lpf;
            f["last_pa"] = lpa;
            f["last_home"] = home;
            t["last_opponent"] = w.L.team(home ? lastGame->away : lastGame->home).name;
        }
        // Where they stand: the division place and games back, the seed if the season ended today.
        if (wins + losses + ties > 0) {
            const TeamRecord& r = now.of(id);
            f["div_rank"] = r.divRank;
            f["seed"] = r.seed;
            double best = -1e9;
            for (const TeamRecord& o : now.teams)
                if (w.L.same_division(o.teamId, id)) best = std::max(best, (o.w - o.l) / 2.0);
            f["games_back"] = std::max(0.0, best - (r.w - r.l) / 2.0);
        }
        if (last) {
            const TeamRecord& r = last->standings.of(id);
            f["last_season_wins"] = r.w;
            f["last_season_losses"] = r.l;
            f["last_season_games"] = r.w + r.l + r.t;
            t["last_season_record"] = fcall::record_words(r.w, r.l, r.t);
            f["last_season_playoff"] = r.seed > 0;
            f["champion"] = last->bracket.champion == id;
        }
    }
    // The matchup, from the home team's side.
    fcall::Facts& mf = info.matchup.facts;
    const Team& home = w.L.team(ids[0]);
    const Team& away = w.L.team(ids[1]);
    mf["division"] = w.L.same_division(ids[0], ids[1]);
    mf["rival"] = home.rivalId == ids[1] || away.rivalId == ids[0];
    mf["rivalry"] = std::round(rivalry(w, ids[0], ids[1]));
    int meetings = 0, hw = 0, aw = 0, streak = 0;
    int sm = 0, shw = 0, saw = 0, lm = 0, lhw = 0, law = 0; // this season's meetings, last season's (Rob 2026-12-01: more why)
    const Meeting* lastMeet = nullptr;
    for (const Meeting& g : all) {
        const bool fwd = g.home == ids[0] && g.away == ids[1], rev = g.home == ids[1] && g.away == ids[0];
        if (!fwd && !rev) continue;
        ++meetings;
        const int h = fwd ? g.hs : g.as, a = fwd ? g.as : g.hs; // (from today's home team's side)
        const int r = h > a ? 1 : h < a ? -1 : 0;
        hw += r > 0;
        aw += r < 0;
        if (g.season == season) ++sm, shw += r > 0, saw += r < 0;
        if (g.season == season - 1) ++lm, lhw += r > 0, law += r < 0;
        streak = r == 0 ? 0 : (r > 0 ? (streak > 0 ? streak + 1 : 1) : (streak < 0 ? streak - 1 : -1));
        lastMeet = &g;
    }
    mf["meetings"] = meetings;
    mf["home_wins"] = hw;
    mf["away_wins"] = aw;
    mf["streak"] = streak;
    mf["season_meetings"] = sm;
    mf["season_home_wins"] = shw;
    mf["season_away_wins"] = saw;
    mf["ls_meetings"] = lm;
    mf["ls_home_wins"] = lhw;
    mf["ls_away_wins"] = law;
    if (lastMeet) {
        const bool fwd = lastMeet->home == ids[0];
        const int h = fwd ? lastMeet->hs : lastMeet->as, a = fwd ? lastMeet->as : lastMeet->hs;
        mf["last"] = 1;
        mf["last_home_won"] = h > a ? 1 : h < a ? 0 : 0.5;
        mf["last_home_score"] = h;
        mf["last_away_score"] = a;
        mf["last_ago"] = season - lastMeet->season;
        mf["last_playoff"] = lastMeet->playoff;
    }
}

std::string round_words(int round)
{
    static const char* const r[] = {"", "first", "second", "third", "fourth", "fifth", "sixth", "seventh"};
    return round >= 1 && round <= 7 ? std::string(r[round]) + "-round pick" : std::string();
}

// The position group as the booth's number (BoothInfo::missing out_group) and his position in words.
int group_code(const Player& p)
{
    static const std::map<std::string, int> g = {{"QB", 1}, {"RB", 2}, {"FB", 2}, {"WR", 3}, {"TE", 4}, {"OL", 5},
                                                 {"DL", 6}, {"Edge", 6}, {"LB", 7}, {"CB", 8}, {"S", 9},  {"ST", 10}};
    const auto it = g.find(p.group);
    return it == g.end() ? 0 : it->second;
}
std::string position_words(const Player& p)
{
    static const std::map<std::string, std::string> pos = {{"LT", "left tackle"}, {"LG", "left guard"}, {"C", "center"},
                                                           {"RG", "right guard"}, {"RT", "right tackle"}, {"K", "kicker"},
                                                           {"P", "punter"}, {"NT", "nose tackle"}, {"DT", "defensive tackle"}};
    if (const auto it = pos.find(p.position); it != pos.end()) return it->second;
    static const std::map<std::string, std::string> grp = {{"QB", "quarterback"}, {"RB", "running back"}, {"FB", "fullback"},
                                                           {"WR", "receiver"}, {"TE", "tight end"}, {"OL", "offensive lineman"},
                                                           {"DL", "defensive lineman"}, {"Edge", "edge rusher"}, {"LB", "linebacker"}, {"CB", "cornerback"},
                                                           {"S", "safety"}, {"ST", "specialist"}};
    const auto it = grp.find(p.group);
    return it == grp.end() ? std::string("starter") : it->second;
}

// "a hamstring injury", "an ankle injury" (the report's body part).
std::string injury_words(std::string part)
{
    std::replace(part.begin(), part.end(), '_', ' ');
    if (part.empty() || part == "any") return "an injury"; // ("any": a knock, no one part)
    return std::string(std::string("aeiou").find(part[0]) != std::string::npos ? "an " : "a ") + part + " injury";
}

// This week's public injury report for a team (the Friday designations; built on game day before kickoff), or none.
const InjuryReportWeek* report_of(const World& w, const std::string& team, int week)
{
    const auto it = w.teams.find(team);
    if (it == w.teams.end() || it->second.injuryReports.empty()) return nullptr;
    const InjuryReportWeek& r = it->second.injuryReports.back();
    if (r.season != w.year.season || week <= 0 || r.week != week) return nullptr; // (none in the playoffs: no new reports)
    return &r;
}
const InjuryReportLine* report_line(const InjuryReportWeek* r, const std::string& id)
{
    if (r)
        for (const InjuryReportLine& l : r->lines)
            if (l.playerId == id) return &l;
    return nullptr;
}

// Who's missing (#110 group 2): each team's notable players on this week's report who aren't playing. Notable is
// public: a team leader in his group's stat (the box scores), a Pro Bowler, or a regular starter (games started).
void missing(const World& w, const SimMatch& m, const SimEngine* engine, fcall::BoothInfo& info)
{
    const int season = w.year.season;
    for (std::size_t s = 0; s < 2; ++s) {
        const std::string& id = s == 0 ? m.request.home : m.request.away;
        const InjuryReportWeek* rep = report_of(w, id, m.request.week);
        if (!rep) continue;
        std::set<std::string> playing(m.lineups[s].begin(), m.lineups[s].end());
        playing.insert(m.specialists[s][0]);
        playing.insert(m.specialists[s][1]);
        int teamGames = 0;
        for (const GameResult& g : w.season.results) teamGames += g.home == id || g.away == id;
        // The team's leaders this season: passing, rushing, receiving yards, sacks, interceptions.
        std::array<std::pair<std::string, int>, 5> lead{};
        if (engine)
            for (const auto& [pid, years] : engine->seasonStats) {
                const auto y = years.find(season);
                if (y == years.end() || y->second.team != id) continue;
                const fsim::StatLine& l = y->second.line;
                const int v[5] = {l.pass_yards, l.rush_yards, l.rec_yards, int(l.sacks), l.interceptions};
                for (std::size_t k = 0; k < 5; ++k)
                    if (v[k] > lead[k].second) lead[k] = {pid, v[k]};
            }
        // Games started: this season for this team, last season, and in his career (the files are public).
        auto starts = [&](const std::string& pid, int& now, int& last, int& career) {
            now = last = career = 0;
            const auto it = w.files.find(pid);
            if (it == w.files.end()) return;
            for (const SeasonLine& sl : it->second.seasons) {
                if (sl.season == season && sl.teamId == id) now += sl.gamesStarted;
                if (sl.season == season - 1) last += sl.gamesStarted;
                career += sl.gamesStarted;
            }
        };
        auto regular = [&](const std::string& pid) {
            int now, last, career;
            starts(pid, now, last, career);
            return teamGames > 0 ? now >= std::max(1, (teamGames + 1) / 2) : last >= 8;
        };
        // Who starts in a missing man's place (review 2026-12-02: "who replaces him?"): a man in today's starting
        // slots from his group who isn't a regular starter, the same position first, then the fewest starts.
        auto stand_in = [&](const Player& out) -> const Player* {
            const Player* best = nullptr;
            int bestKey = 0;
            for (int person = 0; person < fsim::kPeople; ++person) {
                if (person > fsim::kPersonBacker + 1 && person != fsim::kPersonTE) continue; // (the starters' slots)
                const std::string& pid = m.lineups[s][std::size_t(person)];
                const Player* c = pid.empty() ? nullptr : w.player(pid);
                if (!c || c->id == out.id || group_code(*c) != group_code(out) || regular(c->id)) continue;
                int now, last, career;
                starts(c->id, now, last, career);
                const int key = (c->position == out.position ? 0 : c->group == out.group ? 1000 : 2000) + now;
                if (!best || key < bestKey) {
                    best = c;
                    bestKey = key;
                }
            }
            return best;
        };
        struct Out {
            int rank, group;
            fcall::BoothInfo::Story story;
        };
        std::vector<Out> outs;
        for (const InjuryReportLine& l : rep->lines) {
            if (playing.count(l.playerId)) continue;
            const Player* p = w.player(l.playerId);
            if (!p || p->teamId != id) continue;
            static const PlayerFile none;
            const auto fit = w.files.find(p->id);
            const PlayerFile& f = fit == w.files.end() ? none : fit->second;
            const int group = group_code(*p);
            // Weeks already out in a row before this one (a long absence is old news after a few weeks).
            int weeksOut = 0;
            const auto& reps = w.teams.at(id).injuryReports;
            for (std::size_t i = reps.size() - 1; i-- > 0;) {
                const InjuryReportLine* x = report_line(&reps[i], p->id);
                if (!x || x->played) break;
                ++weeksOut;
            }
            if (weeksOut >= 3) continue;
            const int leaderStat = group == 1 ? 0 : group == 2 ? 1 : (group == 3 || group == 4) ? 2 : (group == 6 || group == 7) ? 3
                                 : (group == 8 || group == 9)                       ? 4
                                                                                    : -1;
            static const int floor[5] = {300, 150, 150, 2, 2};
            const bool leader = leaderStat >= 0 && lead[std::size_t(leaderStat)].first == p->id && lead[std::size_t(leaderStat)].second >= floor[leaderStat];
            int started = 0, lastStarted = 0;
            for (const SeasonLine& sl : f.seasons) {
                if (sl.season == season && sl.teamId == id) started += sl.gamesStarted;
                if (sl.season == season - 1) lastStarted += sl.gamesStarted;
            }
            const bool starter = teamGames > 0 ? started >= std::max(1, (teamGames + 1) / 2) : lastStarted >= 8;
            const int rank = leader || f.proBowls > 0 ? 2 : (starter || (group == 1 && started > 0)) ? 1 : 0;
            if (rank == 0) continue;
            Out o{rank, group, {}};
            fcall::Facts& x = o.story.facts;
            fcall::Tokens& t = o.story.tokens;
            x["out_rank"] = rank;
            x["out_group"] = group;
            x["out_leader"] = leader;
            x["out_pro_bowl"] = f.proBowls > 0;
            x["out_weeks"] = weeksOut;
            const std::string tl = l.timeline;
            x["out_timeline"] = tl.empty() ? 0 : tl.rfind("Season", 0) == 0 ? 3 : tl.rfind("Week to week", 0) == 0 ? 1 : 2;
            t["out_name"] = p->name();
            t["out_last"] = p->last;
            const std::string pos = position_words(*p);
            t["out_pos"] = pos;
            static const char* const leadWords[5] = {"their starting quarterback", "their leading rusher", "their leading receiver",
                                                     "their sack leader", "their leader in interceptions"};
            t["out_role"] = leader ? std::string(leadWords[leaderStat]) : f.proBowls > 0 ? "their Pro Bowl " + pos : "their starting " + pos;
            t["out_injury"] = injury_words(l.bodyPart);
            t["out_timeline_words"] = x["out_timeline"] == 3 ? "for the season" : x["out_timeline"] == 1 ? "week to week" : "for a few weeks";
            if (const Player* sub = stand_in(*p)) {
                int now, last, career;
                starts(sub->id, now, last, career);
                x["has_out_sub"] = 1;
                x["out_sub_first"] = career == 0; // his first start in the league
                t["out_sub"] = sub->name();
            }
            outs.push_back(std::move(o));
        }
        std::stable_sort(outs.begin(), outs.end(), [](const Out& a, const Out& b) {
            if (a.rank != b.rank) return a.rank > b.rank;
            return (a.group == 1) > (b.group == 1); // a quarterback first
        });
        for (std::size_t i = 0; i < outs.size() && i < 3; ++i) info.missing[s].push_back(std::move(outs[i].story));
    }
}
} // namespace

// "about a hundred and forty yards a game" (to the nearest 5), "about twenty-eight points a game".
std::string per_game_words(double v, const char* unit)
{
    const int n = v >= 20 ? int(std::lround(v / 5.0)) * 5 : int(std::lround(v));
    std::string s = fcall::number_words(n);
    if (s.rfind("one hundred", 0) == 0) s = "a" + s.substr(3);
    return "about " + s + " " + unit + " a game";
}

// The league's ranks from this season's box scores, the media's power rankings, the head coach, the bye, and the
// race (#110 groups 3-5). Public: results, box scores, rankings, the staff list, the schedule.
void league_stories(const World& w, const SimMatch& m, const SimEngine* engine, fcall::BoothInfo& info)
{
    const int season = w.year.season;
    const int week = m.request.week;
    const std::array<std::string, 2> ids = {m.request.home, m.request.away};
    // Ranks: per team, per game.
    struct Unit {
        int games = 0;
        double pf = 0, pa = 0, rush = 0, rushDef = 0, pass = 0, passDef = 0, sacks = 0, takeaways = 0;
    };
    std::map<std::string, Unit> u;
    if (engine)
        for (const auto& [gid, b] : engine->boxes) {
            if (b.season != season || b.playoff) continue;
            for (int s = 0; s < 2; ++s) {
                Unit& x = u[s == 0 ? b.home : b.away];
                const fsim::TeamStats& me = b.stats[std::size_t(s)];
                const fsim::TeamStats& op = b.stats[std::size_t(1 - s)];
                ++x.games;
                x.pf += b.score[std::size_t(s)];
                x.pa += b.score[std::size_t(1 - s)];
                x.rush += me.rush_yards;
                x.rushDef += op.rush_yards;
                x.pass += me.pass_yards;
                x.passDef += op.pass_yards;
                x.sacks += op.sacks;
                x.takeaways += op.interceptions + op.fumbles_lost;
            }
        }
    using Get = double (*)(const Unit&);
    struct RankDef {
        const char* name;
        Get get;
        bool high; // higher is better
        const char* unit;
    };
    static const RankDef defs[] = {
        {"scoring", [](const Unit& x) { return x.pf / x.games; }, true, "points"},
        {"scoring_def", [](const Unit& x) { return x.pa / x.games; }, false, "points"},
        {"rush", [](const Unit& x) { return x.rush / x.games; }, true, "yards"},
        {"rush_def", [](const Unit& x) { return x.rushDef / x.games; }, false, "yards"},
        {"pass", [](const Unit& x) { return x.pass / x.games; }, true, "yards"},
        {"pass_def", [](const Unit& x) { return x.passDef / x.games; }, false, "yards"},
        {"sacks", [](const Unit& x) { return x.sacks; }, true, nullptr},
        {"takeaways", [](const Unit& x) { return x.takeaways; }, true, nullptr},
    };
    static const char* const valueName[] = {"ppg", "papg", "rush_pg", "rush_def_pg", "pass_pg", "pass_def_pg", "sacks", "takeaways"};
    // The schedule: games left (today's included), the week before.
    std::map<std::string, int> left;
    std::map<std::string, int> prevWeek;
    for (const auto& g : w.season.schedule.games)
        for (const std::string& t : {g.home, g.away}) {
            if (g.week >= week) ++left[t];
            else if (g.week < week) prevWeek[t] = std::max(prevWeek[t], g.week);
        }
    // Points in the standings (a tie is half a win).
    std::map<std::string, double> pts;
    for (const GameResult& g : w.season.results) {
        const double h = g.homeScore > g.awayScore ? 1 : g.homeScore < g.awayScore ? 0 : 0.5;
        pts[g.home] += h;
        pts[g.away] += 1 - h;
    }
    const PowerWeek* power = nullptr;
    for (const PowerWeek& p : w.powerRankings)
        if (p.season == season && (!power || p.week >= power->week)) power = &p;
    for (std::size_t s = 0; s < 2; ++s) {
        const std::string& id = ids[s];
        const std::string& opp = ids[1 - s];
        fcall::Facts& f = info.season[s].facts;
        fcall::Tokens& t = info.season[s].tokens;
        // Ranks (3+ games).
        if (u.count(id) && u.at(id).games >= 3) {
            const Unit& me = u.at(id);
            f["team_count"] = double(u.size());
            for (std::size_t k = 0; k < std::size(defs); ++k) {
                const double v = defs[k].get(me);
                int rank = 1;
                for (const auto& [oid, o] : u)
                    if (oid != id && o.games > 0) {
                        const double ov = defs[k].get(o);
                        rank += defs[k].high ? ov > v : ov < v;
                    }
                f[std::string("rank_") + defs[k].name] = rank;
                int worse = 1; // from the bottom: 1 the worst
                for (const auto& [oid, o] : u)
                    if (oid != id && o.games > 0) {
                        const double ov = defs[k].get(o);
                        worse += defs[k].high ? ov < v : ov > v;
                    }
                f[std::string("low_") + defs[k].name] = worse;
                f[valueName[k]] = v;
                t[std::string("rank_") + defs[k].name + "_nth"] = fcall::ordinal_words(rank);
                t[std::string(valueName[k]) + "_words"] = defs[k].unit ? per_game_words(v, defs[k].unit) : fcall::number_words(int(std::lround(v)));
            }
        }
        if (power)
            for (const PowerRow& r : power->rows)
                if (r.team == id) {
                    f["power_rank"] = r.rank;
                    f["power_prev"] = r.prev;
                    if (r.prev > 0) f["power_move"] = r.prev - r.rank; // + climbed
                    t["power_nth"] = fcall::ordinal_words(r.rank);
                }
        // The head coach.
        for (const Staff& st : w.st.staff)
            if (st.teamId == id && st.role == "Head coach") {
                t["coach"] = st.name();
                f["coach_known"] = 1;
                t["coach_last"] = st.last;
                f["coach_side"] = st.side == "offence" ? 1 : st.side == "defence" ? 2 : 0;
                for (const FiringRecord& fr : w.firings)
                    if (fr.team == id && fr.role == "Head coach" && fr.season >= season - 1) f["coach_new"] = 1;
                break;
            }
        // Rest: no game last week.
        if (week > 1 && prevWeek.count(id) && prevWeek.at(id) <= week - 2) f["off_bye"] = 1;
        // The race (the regular season; ties in the standings and tiebreakers leave a case out, never in).
        if (m.request.playoff || week <= 0) continue;
        const Team& me = w.L.team(id);
        const double p = pts[id];
        auto most = [&](const std::string& o, bool oppLoses) { return pts[o] + left[o] - (o == opp && oppLoses ? 1 : 0); };
        bool divIfWin = true, divNow = true, divOut = false, elimIfLoss = false;
        int berthIfWin = 0, berthNow = 0;
        for (const Team& o : w.L.teams) {
            if (o.id == id) continue;
            if (o.conferenceId == me.conferenceId) {
                berthIfWin += most(o.id, true) >= p + 1;
                berthNow += most(o.id, false) >= p;
            }
            if (o.divisionId != me.divisionId) continue;
            divIfWin = divIfWin && most(o.id, true) < p + 1;
            divNow = divNow && most(o.id, false) < p;
            divOut = divOut || pts[o.id] > p + left[id];
            elimIfLoss = elimIfLoss || pts[o.id] + (o.id == opp ? 1 : 0) > p + left[id] - 1;
        }
        int divisionsInConf = 0;
        for (const Division& d : w.L.divisions) divisionsInConf += d.conferenceId == me.conferenceId;
        const int wildcards = w.L.seeds_per_conference() - divisionsInConf;
        f["div_clinched"] = divNow;
        f["div_out"] = divOut;
        f["clinch_div_if_win"] = !divNow && divIfWin;
        f["elim_div_if_loss"] = !divOut && elimIfLoss;
        if (wildcards > 0) {
            f["berth_clinched"] = divNow || berthNow <= wildcards;
            f["clinch_berth_if_win"] = !(divNow || berthNow <= wildcards) && (divIfWin || berthIfWin <= wildcards);
        }
    }
    // The place.
    const Team& home = w.L.team(ids[0]);
    fcall::Facts& pf = info.place.facts;
    fcall::Tokens& pt = info.place.tokens;
    const Stadium& sd = home.stadium;
    pf["roof"] = sd.roof == "dome" ? 2 : sd.roof == "retractable" ? 3 : sd.roof == "canopy" ? 4 : 1;
    pf["surface"] = sd.surface == "turf" ? 2 : sd.surface == "hybrid" ? 3 : 1;
    pf["capacity"] = sd.capacity;
    if (!sd.name.empty()) pt["stadium"] = sd.name;
    pf["named"] = !sd.name.empty();
    pt["surface_words"] = sd.surface == "turf" ? "artificial turf" : sd.surface == "hybrid" ? "a hybrid grass surface" : "natural grass";
    pf["neutral"] = m.request.neutral;
    if (!m.request.neutral) {
        const City& hc = w.L.city_of(ids[0]);
        const City& ac = w.L.city_of(ids[1]);
        pf["altitude"] = hc.altitudeM;
        pf["high_altitude"] = hc.altitudeM >= w.placeholder.altitudeThresholdM;
        pf["travel_km"] = std::round(w.L.distance_km(ids[0], ids[1]));
        pf["tz_diff"] = std::abs(hc.utcOffset - ac.utcOffset);
        pf["transatlantic"] = w.L.transatlantic(ids[0], ids[1]);
        const auto tf = w.teams.find(ids[0]);
        if (tf != w.teams.end() && !m.request.playoff) {
            double att = 0, cap = 0;
            for (const GateRecord& g : tf->second.business.gates)
                if (!g.playoff && !g.preseason) att += g.attendance, cap += g.capacity;
            if (cap > 0 && att >= 0.98 * cap) pf["sellout"] = 1;
        }
    }
}

// His size as a broadcast says it: "six-five", "six-foot"; "two-fifty", "two thirty-eight", "one ninety-five".
static std::string height_words(int inches)
{
    const int ft = inches / 12, in = inches % 12;
    return in == 0 ? fcall::number_words(ft) + "-foot" : fcall::number_words(ft) + "-" + fcall::number_words(in);
}

static std::string weight_words(int lb)
{
    const int h = lb / 100, rest = lb % 100;
    if (rest == 0) return fcall::number_words(h) + " hundred";
    if (rest < 10) return fcall::number_words(h) + "-oh-" + fcall::number_words(rest);
    if (rest % 10 == 0) return fcall::number_words(h) + "-" + fcall::number_words(rest);
    return fcall::number_words(h) + " " + fcall::number_words(rest);
}

// Booth plan 4b: each rule's last airing this season, in weeks before `week` (the season memory holds
// "rule|<id>|w<week>" -> season; a rule heard in several weeks keeps the latest).
static std::map<std::string, int> rule_memory(const World& w, int week)
{
    std::map<std::string, int> ago;
    const std::string prefix = "rule|";
    for (auto it = w.boothSaid.lower_bound(prefix); it != w.boothSaid.end() && it->first.compare(0, prefix.size(), prefix) == 0; ++it) {
        if (it->second != w.year.season) continue;
        const std::size_t bar = it->first.rfind("|w");
        if (bar == std::string::npos || bar <= prefix.size()) continue;
        const int k = std::atoi(it->first.c_str() + bar + 2);
        if (k <= 0 || k >= week) continue;
        const std::string id = it->first.substr(prefix.size(), bar - prefix.size());
        const auto [at, fresh] = ago.emplace(id, week - k);
        if (!fresh) at->second = std::min(at->second, week - k);
    }
    return ago;
}
static std::string rule_key(const std::string& id, int week) { return "rule|" + id + "|w" + std::to_string(week); }

fcall::BoothInfo booth_info(World& w, const SimMatch& m, const SimEngine* engine)
{
    fcall::BoothInfo info;
    const std::array<std::string, 2> ids = {m.request.home, m.request.away};
    for (std::size_t s = 0; s < 2; ++s) {
        const Team& t = w.L.team(ids[s]);
        info.team[s] = t.name;
        info.city[s] = t.city;
    }
    info.playoff = m.request.playoff;
    info.seed = m.setup.seed;
    if (!w.L.name.empty()) {
        info.league = w.L.name; // (data/league/league.json)
        info.analyst_bio = "who played eleven seasons at linebacker in the " + w.L.name;
    }
    stories(w, m, info);
    missing(w, m, engine, info);
    league_stories(w, m, engine, info);
    const SimMatch mc = m; // (copied into the callbacks: the match may not outlive the booth)
    World* wp = &w;
    info.full_name = [wp, mc](int side, int person) {
        const Player* p = who(*wp, mc, side, person);
        return p ? p->name() : std::string();
    };
    info.last_name = [wp, mc](int side, int person) {
        const Player* p = who(*wp, mc, side, person);
        return p ? p->last : std::string();
    };
    const int season = w.year.season;
    // Today's snap shares (a start is half the snaps or more, as management credits it after the game).
    const std::array<std::map<std::string, double>, 2> shares = {snap_shares(w, ids[0]), snap_shares(w, ids[1])};
    // The league leaders (#110 group 3): every player's place in the league this season, per stat (3+ games).
    using Ranks = std::map<std::string, std::map<std::string, int>>; // stat -> player -> rank
    auto leaders = std::make_shared<Ranks>();
    if (engine) {
        static const char* const stat[] = {"pass_yds", "pass_td", "rush_yds", "rec_yds", "sacks", "picks"};
        std::map<std::string, std::vector<std::pair<double, std::string>>> all;
        for (const auto& [pid, years] : engine->seasonStats) {
            const auto y = years.find(season);
            if (y == years.end() || y->second.games < 3) continue;
            const fsim::StatLine& l = y->second.line;
            const double v[] = {double(l.pass_yards), double(l.pass_td), double(l.rush_yards), double(l.rec_yards), double(l.sacks), double(l.interceptions)};
            for (std::size_t k = 0; k < 6; ++k)
                if (v[k] > 0) all[stat[k]].push_back({v[k], pid});
        }
        for (auto& [k, list] : all) {
            std::sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
            for (std::size_t i = 0; i < list.size(); ++i) {
                int rank = 1;
                while (rank - 1 < int(i) && list[std::size_t(rank - 1)].first > list[i].first) ++rank;
                (*leaders)[k][list[i].second] = rank;
            }
        }
    }
    // Game logs (#110): each player's best game this season so far, from the season's earlier box scores.
    struct Log {
        int games = 0, rush = 0, rec = 0, pass = 0, sacks = 0, catches = 0;
    };
    auto logs = std::make_shared<std::map<std::string, Log>>();
    if (engine)
        for (const auto& [gid, b] : engine->boxes) {
            if (b.season != season || gid == m.request.id) continue;
            for (const auto& side : b.players)
                for (const SimPlayerLine& pl : side) {
                    if (pl.playerId.empty() || pl.snaps <= 0) continue;
                    Log& g = (*logs)[pl.playerId];
                    ++g.games;
                    g.rush = std::max(g.rush, pl.line.rush_yards);
                    g.rec = std::max(g.rec, pl.line.rec_yards);
                    g.pass = std::max(g.pass, pl.line.pass_yards);
                    g.sacks = std::max(g.sacks, pl.line.sacks);
                    g.catches = std::max(g.catches, pl.line.receptions);
                }
        }
    const std::string homeCity = w.L.team(ids[0]).city;
    const bool neutral = m.request.neutral;
    // Jersey numbers (the referee's "number seventy-four"), dealt from the league's ranges (jersey.h).
    auto numbers = std::make_shared<std::array<std::map<std::string, int>, 2>>();
    for (int s = 0; s < 2; ++s) (*numbers)[std::size_t(s)] = jersey_numbers(w, ids[std::size_t(s)]);
    // The league's film on style (#110, Rob's note 2026-12-03): this season and last, what a quarterback's throws and a back's
    // runs have looked like next to everybody else's. The bottom fifth of the throw depths is a check-down passer; the top
    // fifth of the share of runs bounced outside is a runner who looks for the edge (public: anybody can watch the tape).
    struct StyleCuts {
        double depth = -1, bounce = 2;
    };
    auto cuts = std::make_shared<StyleCuts>();
    {
        std::vector<double> depths, bounces;
        for (const auto& [id, file] : w.files) {
            int throws = 0, carries = 0, outside = 0;
            double depth = 0;
            for (const auto& [yr, s] : file.style)
                if (yr >= season - 1 && yr <= season) {
                    throws += s.throws;
                    depth += s.throwDepth;
                    carries += s.carries;
                    outside += s.outsideRuns;
                }
            if (throws >= 120) depths.push_back(depth / throws);
            if (carries >= 60) bounces.push_back(double(outside) / carries);
        }
        auto at = [](std::vector<double>& v, double q) {
            std::sort(v.begin(), v.end());
            return v[std::min(v.size() - 1, std::size_t(q * double(v.size())))];
        };
        if (depths.size() >= 8) cuts->depth = at(depths, 0.2);
        if (bounces.size() >= 8) cuts->bounce = at(bounces, 0.8);
    }
    // Size against his position group (the league's rostered players): big is a body-mass score (height and weight in
    // standard deviations, averaged) of +1.2 or more, small -1.2 or less (about the top and bottom tenth).
    struct GroupSize {
        double h = 0, w = 0, hsd = 1, wsd = 1;
    };
    auto sizes = std::make_shared<std::map<std::string, GroupSize>>();
    {
        std::map<std::string, std::vector<std::pair<double, double>>> by;
        for (const Player& p : w.st.players)
            if (!p.teamId.empty() && p.status == Status::Roster) by[p.group].push_back({double(p.body.heightIn), double(p.body.weightLb)});
        for (const auto& [g, v] : by) {
            if (v.size() < 10) continue;
            GroupSize z;
            for (const auto& [h, wt] : v) z.h += h, z.w += wt;
            z.h /= double(v.size());
            z.w /= double(v.size());
            double vh = 0, vw = 0;
            for (const auto& [h, wt] : v) vh += (h - z.h) * (h - z.h), vw += (wt - z.w) * (wt - z.w);
            z.hsd = std::max(0.5, std::sqrt(vh / double(v.size())));
            z.wsd = std::max(3.0, std::sqrt(vw / double(v.size())));
            (*sizes)[g] = z;
        }
    }
    info.background = [wp, mc, ids, season, engine, shares, leaders, logs, homeCity, neutral, numbers, cuts, sizes](int side, int person, fcall::Facts& f, fcall::Tokens& t) {
        const Player* p = who(*wp, mc, side, person);
        if (!p) return;
        World& W = *wp;
        const PlayerFile& file = W.file(p->id);
        // His position group, for the analyst's breakdown ("the safety bit on the fake").
        static const std::pair<const char*, const char*> kGroups[] = {{"CB", "cornerback"}, {"S", "safety"}, {"LB", "linebacker"}, {"DL", "defensive lineman"}};
        for (int g = 0; g < 4; ++g)
            if (p->group == kGroups[g].first) {
                f["pos_group"] = g + 1;
                t["pos_words"] = kGroups[g].second;
            }
        {
            const auto& nums = (*numbers)[std::size_t(side)];
            const auto it = nums.find(p->id);
            if (it != nums.end()) {
                f["has_jersey"] = 1;
                f["jersey"] = it->second;
            }
        }
        f["rookie"] = p->yearsPro == 0;
        f["years_pro"] = p->yearsPro;
        // Age and career (public: the media guide). His season in the league and with this team, counting this one.
        f["age"] = p->age;
        t["age_words"] = fcall::number_words(p->age);
        f["season_nth"] = p->yearsPro + 1;
        t["season_words"] = fcall::ordinal_words(p->yearsPro + 1);
        f["years_team"] = p->yearsWithTeam + 1;
        t["team_years_words"] = fcall::ordinal_words(p->yearsWithTeam + 1);
        f["one_team"] = p->yearsPro >= 4 && p->yearsWithTeam >= p->yearsPro;
        // His size (public: the roster's listed height and weight), and big or small for his position.
        f["height_in"] = p->body.heightIn;
        f["weight_lb"] = p->body.weightLb;
        t["height_words"] = height_words(p->body.heightIn);
        t["weight_words"] = weight_words(p->body.weightLb);
        t["size_words"] = height_words(p->body.heightIn) + ", " + weight_words(p->body.weightLb);
        if (const auto g = sizes->find(p->group); g != sizes->end()) {
            const double z = ((p->body.heightIn - g->second.h) / g->second.hsd + (p->body.weightLb - g->second.w) / g->second.wsd) / 2.0;
            if (z >= 1.2) f["size_kind"] = 1;
            else if (z <= -1.2) f["size_kind"] = 2;
        }
        // His voice in interviews (#110 fog: never the label itself, only what he says): the shown personality
        // label, for a man the media has known two seasons or more. 1 the leader (Captain), 2 the worker
        // (Professional, Grinder), 3 the competitor, 4 the mentor, 5 the showman (Diva, Free spirit), 6 the fiery one
        // (Hothead); the rest (Steady, Mercenary, Coaster, Locker-room cancer) say nothing a camera would catch.
        if (p->yearsPro >= 2) {
            static const std::pair<const char*, int> kVoice[] = {{"Captain", 1}, {"Professional", 2}, {"Grinder", 2}, {"Competitor", 3},
                                                                 {"Mentor", 4}, {"Diva", 5}, {"Free spirit", 5}, {"Hothead", 6}};
            for (const auto& [name, v] : kVoice)
                if (p->personalityArchetype == name) f["voice"] = v;
        }
        f["draft_round"] = file.draftRound;
        f["pro_bowls"] = file.proBowls;
        if (!p->college.empty()) t["college"] = p->college;
        if (!p->hometown.empty()) t["hometown"] = p->hometown;
        // A hometown game (#110 group 5): he grew up in the city the game is in.
        if (!neutral && !homeCity.empty() && p->hometown.rfind(homeCity, 0) == 0 &&
            (p->hometown.size() == homeCity.size() || p->hometown[homeCity.size()] == ','))
            f["hometown_game"] = 1;
        // Ties to a man on the other side: former teammates (the same team, the same season, the last three seasons),
        // or college teammates (the same school, drafted within three years of each other).
        {
            const World& Wc = *wp;
            int bestKind = 0, bestAgo = 99;
            for (std::size_t q = 0; q < mc.lineups[std::size_t(1 - side)].size() && q < std::size_t(fsim::kPersonBacker); ++q) {
                const Player* o = Wc.player(mc.lineups[std::size_t(1 - side)][q]);
                if (!o || o->id == p->id) continue;
                const auto ofit = Wc.files.find(o->id);
                const auto mfit = Wc.files.find(p->id);
                if (ofit != Wc.files.end() && mfit != Wc.files.end())
                    for (const SeasonLine& a : mfit->second.seasons)
                        for (const SeasonLine& b : ofit->second.seasons)
                            if (a.season == b.season && a.teamId == b.teamId && a.teamId != ids[0] && a.teamId != ids[1] && a.season >= season - 3 && a.season < season &&
                                a.gamesActive > 0 && b.gamesActive > 0 && season - a.season < bestAgo) {
                                bestKind = 1;
                                bestAgo = season - a.season;
                                t["tie_name"] = o->name();
                                t["tie_team"] = Wc.L.team(a.teamId).name;
                            }
                if (bestKind == 0 && !p->college.empty() && p->college == o->college && p->draftYear > 0 && o->draftYear > 0 &&
                    std::abs(p->draftYear - o->draftYear) <= 3) {
                    bestKind = 2;
                    t["tie_name"] = o->name();
                    t["tie_college"] = p->college;
                }
            }
            if (bestKind > 0) {
                f["tie_kind"] = bestKind;
                if (bestKind == 1) f["tie_ago"] = bestAgo;
            }
        }
        if (file.draftRound >= 1) t["draft_words"] = "a " + round_words(file.draftRound);
        else if (file.draftYear > 0 || p->yearsPro > 0) t["draft_words"] = "undrafted";
        // A contract year: his deal ends this season (public).
        if (const auto c = W.contracts.find(p->id); c != W.contracts.end()) {
            const Contract& k = c->second;
            if (!k.years.empty() && k.years.back().season == season) f["contract_year"] = 1;
        }
        // Roster firsts and the injury report (#110 group 2), all public.
        {
            int games = 0, starts = 0, here = 0;
            bool hereLast = false;
            const SeasonLine* other = nullptr;
            for (const SeasonLine& l : file.seasons) {
                games += l.gamesActive;
                starts += l.gamesStarted;
                if (l.teamId == p->teamId) {
                    if (l.season == season) here += l.gamesActive;
                    if (l.season == season - 1 && l.gamesActive > 0) hereLast = true;
                } else if (l.season >= season - 1 && l.gamesActive > 0 && (!other || l.season >= other->season)) {
                    other = &l;
                }
            }
            const bool veteran = file.priorSeasons > 0;
            if (!veteran && games == 0) f["debut"] = 1;
            const auto sh = shares[std::size_t(side)].find(p->id);
            if (!veteran && starts == 0 && person >= 0 && person < fsim::kPersonBacker && sh != shares[std::size_t(side)].end() && sh->second >= 0.5)
                f["first_start"] = 1;
            if (other && here == 0 && !hereLast) {
                int via = 2; // signed (or claimed)
                for (const TradeRecord& tr : W.trades) {
                    const bool in = (tr.to == p->teamId && std::count(tr.fromPlayers.begin(), tr.fromPlayers.end(), p->id) > 0) ||
                                    (tr.from == p->teamId && std::count(tr.toPlayers.begin(), tr.toPlayers.end(), p->id) > 0);
                    if (in && W.today - tr.day <= 300) via = 1;
                }
                f["new_team"] = via;
                t["old_team"] = W.L.team(other->teamId).name;
            }
            if (file.draftRound == 1 && file.draftPick > 0 && file.draftYear > 0 && season - file.draftYear <= 1) {
                const int ago = season - file.draftYear;
                f["draft_pick"] = file.draftPick;
                f["draft_ago"] = ago;
                t["pick_words"] = "the " + fcall::ordinal_words(file.draftPick) + " overall pick" + (ago == 0 ? " in this year's draft" : " a year ago");
            }
            for (auto it = W.log.rbegin(); it != W.log.rend() && W.today - it->day <= 10; ++it)
                if (it->playerId == p->id && it->kind.find("extension") != std::string::npos) {
                    f["new_deal"] = 1;
                    break;
                }
            // Back from an injury (#110): out on the public reports of the weeks just before this one (he didn't play).
            if (mc.request.week > 0)
                if (const auto ti = W.teams.find(p->teamId); ti != W.teams.end()) {
                    const auto& reps = ti->second.injuryReports;
                    int out = 0, expect = mc.request.week - 1;
                    std::string part;
                    for (auto r = reps.rbegin(); r != reps.rend(); ++r) {
                        if (r->season != season || r->week >= mc.request.week) continue;
                        if (r->week < expect - 1) break; // (a bye week has no report; a longer gap ends the run)
                        const InjuryReportLine* x = report_line(&*r, p->id);
                        if (!x || x->played) break;
                        if (out == 0) part = x->bodyPart;
                        ++out;
                        expect = r->week - 1;
                    }
                    if (out > 0) {
                        f["back_games"] = out;
                        t["back_words"] = "after missing " + (out == 1 ? std::string("last week") : fcall::number_words(out) + " games") + " with " +
                                          injury_words(part);
                    }
                }
            if (const InjuryReportLine* l = report_line(report_of(W, p->teamId, mc.request.week), p->id)) {
                if (l->designation == "Questionable" || l->designation == "Doubtful") {
                    f["inj_status"] = l->designation == "Doubtful" ? 2 : 1;
                    t["inj_injury"] = injury_words(l->bodyPart);
                }
            }
        }
        // Revenge: he played for the other team in the last three seasons.
        const std::string& other = ids[std::size_t(1 - side)];
        for (const SeasonLine& l : file.seasons)
            if (l.teamId == other && l.season >= season - 3 && l.season < season + 1 && p->teamId != other) f["revenge"] = 1;
        // Career touchdowns before this game, from the sim's box scores (unknown without the engine).
        f["career_td"] = -1;
        f["career_pass_td"] = -1;
        if (engine) {
            int td = 0, ptd = 0;
            if (const auto it = engine->seasonStats.find(p->id); it != engine->seasonStats.end())
                for (const auto& [yr, s] : it->second) {
                    td += s.line.rush_td + s.line.rec_td;
                    ptd += s.line.pass_td;
                }
            // (only a career that began in the league's own seasons is known in full)
            f["career_td"] = file.priorSeasons > 0 ? -1 : td;
            f["career_pass_td"] = file.priorSeasons > 0 ? -1 : ptd;
            for (const auto& [k, ranks] : *leaders)
                if (const auto it = ranks.find(p->id); it != ranks.end()) f["lg_rank_" + k] = it->second;
            if (const auto it = logs->find(p->id); it != logs->end()) {
                f["games_logged"] = it->second.games;
                f["best_rush_yds"] = it->second.rush;
                f["best_rec_yds"] = it->second.rec;
                f["best_pass_yds"] = it->second.pass;
                f["best_sacks"] = it->second.sacks;
                f["best_catches"] = it->second.catches;
            }
            // His season so far and last season (#110 C3 stories).
            if (const auto it = engine->seasonStats.find(p->id); it != engine->seasonStats.end()) {
                if (const auto y = it->second.find(season); y != it->second.end()) {
                    const fsim::StatLine& l = y->second.line;
                    f["season_games"] = y->second.games;
                    f["season_att"] = l.pass_att;
                    f["season_comp"] = l.completions;
                    f["season_pass_yds"] = l.pass_yards;
                    f["season_pass_td"] = l.pass_td;
                    f["season_int"] = l.ints_thrown;
                    f["season_rush"] = l.rush_att;
                    f["season_rush_yds"] = l.rush_yards;
                    f["season_rush_td"] = l.rush_td;
                    f["season_rec"] = l.receptions;
                    f["season_rec_yds"] = l.rec_yards;
                    f["season_rec_td"] = l.rec_td;
                    f["season_sacks"] = l.sacks;
                    f["season_picks"] = l.interceptions;
                    f["season_tackles"] = l.tackles;
                    f["season_fg_att"] = l.fg_att;
                    f["season_fg_made"] = l.fg_made;
                    f["season_fg_long"] = l.fg_long;
                    f["season_fg50_att"] = l.fg_att_by[4];
                    f["season_fg50_made"] = l.fg_made_by[4];
                }
                if (const auto y = it->second.find(season - 1); y != it->second.end()) {
                    const fsim::StatLine& l = y->second.line;
                    f["last_games"] = y->second.games;
                    f["last_pass_yds"] = l.pass_yards;
                    f["last_pass_td"] = l.pass_td;
                    f["last_int"] = l.ints_thrown;
                    f["last_rush_yds"] = l.rush_yards;
                    f["last_rec"] = l.receptions;
                    f["last_rec_yds"] = l.rec_yards;
                    f["last_sacks"] = l.sacks;
                }
            }
        }
        // Reputation from what he has visibly done (#74 style stats, this season and last).
        StyleStats st;
        for (const auto& [yr, s] : file.style)
            if (yr >= season - 1) {
                st.dropbacks += s.dropbacks;
                st.throws += s.throws;
                st.scrambles += s.scrambles;
                st.throwDepth += s.throwDepth;
                st.interceptions += s.interceptions;
                st.games += s.games;
                st.carries += s.carries;
                st.outsideRuns += s.outsideRuns;
            }
        if (person == fsim::kPersonQB) {
            if (st.throws >= 120 && st.throwDepth / st.throws >= 9.5) f["rep_deep_thrower"] = 1;
            if (st.dropbacks >= 150 && double(st.scrambles) / st.dropbacks >= 0.07) f["rep_scrambler"] = 1;
            if (st.throws >= 120 && cuts->depth > 0 && st.throwDepth / st.throws <= cuts->depth) f["rep_checkdown"] = 1;
        }
        if (st.carries >= 60 && double(st.outsideRuns) / st.carries >= cuts->bounce) f["rep_bouncer"] = 1;
        if (st.games >= 8 && st.interceptions >= 4) f["rep_ball_hawk"] = 1;
    };
    info.said_this_season = [wp, mc, season](int side, int person, const std::string& topic) {
        const Player* p = who(*wp, mc, side, person);
        if (!p) return false;
        const auto it = wp->boothSaid.find(p->id + "|" + topic);
        return it != wp->boothSaid.end() && it->second == season;
    };
    info.mark_said = [wp, mc, season](int side, int person, const std::string& topic) {
        const Player* p = who(*wp, mc, side, person);
        if (p) wp->boothSaid[p->id + "|" + topic] = season;
    };
    const int week = m.request.week; // 0 in the playoffs: no rule memory there
    info.rule_heard_ago = [wp, week](const std::string& rule) {
        if (week <= 0) return -1;
        const auto ago = rule_memory(*wp, week);
        const auto it = ago.find(rule);
        return it == ago.end() ? -1 : it->second;
    };
    info.mark_rule_heard = [wp, season, week](const std::string& rule) {
        if (week > 0) wp->boothSaid[rule_key(rule, week)] = season;
    };
    return info;
}

fcall::BoothInfo booth_snapshot(World& w, const SimMatch& m, const SimEngine* engine, std::shared_ptr<std::vector<std::string>> said)
{
    const fcall::BoothInfo live = booth_info(w, m, engine);
    struct Person {
        std::string full, last, id;
        fcall::Facts facts;
        fcall::Tokens tokens;
        std::set<std::string> said; // topics already told this season
    };
    auto people = std::make_shared<std::map<std::pair<int, int>, Person>>();
    const int season = w.year.season;
    for (int side = 0; side < 2; ++side)
        for (int p = fsim::kPunterPerson; p < fsim::kPeople; ++p) {
            const Player* pl = who(w, m, side, p);
            if (!pl) continue;
            Person& x = (*people)[{side, p}];
            x.full = pl->name();
            x.last = pl->last;
            x.id = pl->id;
            live.background(side, p, x.facts, x.tokens);
            for (const char* topic : {"first_td", "contract_year", "background", "new_team", "new_deal", "draft_pick", "debut", "first_start", "hometown"})
                if (const auto it = w.boothSaid.find(pl->id + "|" + topic); it != w.boothSaid.end() && it->second == season) x.said.insert(topic);
        }
    fcall::BoothInfo info = live; // the teams, the seed, playoff
    // Scores from elsewhere (#110 group 4): the day's other games as they finish on the engine's pool.
    if (engine && engine->board) {
        struct Side {
            std::string name, division, conference;
        };
        auto teams = std::make_shared<std::map<std::string, Side>>();
        for (const Team& t : w.L.teams) (*teams)[t.id] = {t.name, t.divisionId, t.conferenceId};
        const std::shared_ptr<Scoreboard> board = engine->board;
        const std::array<std::string, 2> ours = {m.request.home, m.request.away};
        const std::string ourGame = m.request.id;
        info.elsewhere = [board, teams, ours, ourGame]() {
            std::vector<fcall::BoothInfo::Story> out;
            for (const Scoreboard::Final& g : board->finals()) {
                if (g.gameId == ourGame || !teams->count(g.home) || !teams->count(g.away)) continue;
                const Side& h = teams->at(g.home);
                const Side& a = teams->at(g.away);
                fcall::BoothInfo::Story st;
                const bool tie = g.homeScore == g.awayScore;
                const bool homeWon = g.homeScore > g.awayScore;
                const Side& win = homeWon ? h : a;
                const Side& lose = homeWon ? a : h;
                st.facts["tie"] = tie;
                st.facts["margin"] = std::abs(g.homeScore - g.awayScore);
                st.facts["rival_side"] = -1;
                for (int s = 0; s < 2; ++s) {
                    const Side& me = teams->at(ours[std::size_t(s)]);
                    if (me.conference == h.conference || me.conference == a.conference) st.facts["same_conf"] = 1;
                    if (st.facts["rival_side"] >= 0) continue;
                    const bool hr = h.division == me.division, ar = a.division == me.division;
                    if (!hr && !ar) continue;
                    st.facts["rival_side"] = s;
                    st.tokens["rival_team"] = me.name;
                    // The division team that lost (if one did): good news for ours.
                    st.facts["rival_lost"] = !tie && lose.division == me.division && !(win.division == me.division);
                }
                // its points by quarter (the booth tells it in progress at our breaks: the day's games kick off
                // together), and which side of it is the division rival's
                for (int q = 0; q < 5; ++q) {
                    st.facts["hq" + std::to_string(q + 1)] = g.quarters[0][std::size_t(q)];
                    st.facts["aq" + std::to_string(q + 1)] = g.quarters[1][std::size_t(q)];
                }
                if (st.facts["rival_side"] >= 0) {
                    const Side& me = teams->at(ours[std::size_t(st.facts["rival_side"])]);
                    st.facts["rival_home"] = h.division == me.division;
                    st.facts["rival_away"] = a.division == me.division;
                }
                st.tokens["home_team"] = h.name;
                st.tokens["away_team"] = a.name;
                st.tokens["game_id"] = g.gameId;
                st.tokens["winner"] = win.name;
                st.tokens["loser"] = lose.name;
                st.tokens["final_score"] = fcall::score_words(std::max(g.homeScore, g.awayScore), std::min(g.homeScore, g.awayScore));
                if (tie) {
                    st.tokens["winner"] = h.name;
                    st.tokens["loser"] = a.name;
                }
                out.push_back(std::move(st));
            }
            return out;
        };
    }
    auto find = [people](int side, int p) -> const Person* {
        const auto it = people->find({side, p});
        return it == people->end() ? nullptr : &it->second;
    };
    info.full_name = [find](int side, int p) { const Person* x = find(side, p); return x ? x->full : std::string(); };
    info.last_name = [find](int side, int p) { const Person* x = find(side, p); return x ? x->last : std::string(); };
    info.background = [find](int side, int p, fcall::Facts& f, fcall::Tokens& t) {
        if (const Person* x = find(side, p)) {
            for (const auto& [k, v] : x->facts) f[k] = v;
            for (const auto& [k, v] : x->tokens) t[k] = v;
        }
    };
    info.said_this_season = [find](int side, int p, const std::string& topic) { const Person* x = find(side, p); return x && x->said.count(topic) > 0; };
    info.mark_said = [people, said](int side, int p, const std::string& topic) {
        const auto it = people->find({side, p});
        if (it == people->end()) return;
        it->second.said.insert(topic);
        if (said) said->push_back(it->second.id + "|" + topic);
    };
    // booth plan 4b: the rules' last airings, copied now; a rule heard goes into `said` like any season mark
    const int week = m.request.week;
    auto ruleAgo = std::make_shared<const std::map<std::string, int>>(week > 0 ? rule_memory(w, week) : std::map<std::string, int>{});
    info.rule_heard_ago = [ruleAgo](const std::string& rule) {
        const auto it = ruleAgo->find(rule);
        return it == ruleAgo->end() ? -1 : it->second;
    };
    info.mark_rule_heard = [said, week](const std::string& rule) {
        if (said && week > 0) said->push_back(rule_key(rule, week));
    };
    return info;
}

void apply_booth_said(World& w, const std::vector<std::string>& said)
{
    for (const std::string& k : said) w.boothSaid[k] = w.year.season;
}

} // namespace fmgmt
