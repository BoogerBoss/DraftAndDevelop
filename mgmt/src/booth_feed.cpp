#include "footballmgmt/booth_feed.h"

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
        const Meeting* lastGame = nullptr;
        for (const Meeting& g : all) {
            if (g.season != season || (g.home != id && g.away != id)) continue;
            const int mine = g.home == id ? g.hs : g.as, theirs = g.home == id ? g.as : g.hs;
            const int r = mine > theirs ? 1 : mine < theirs ? -1 : 0;
            if (!g.playoff) {
                wins += r > 0;
                losses += r < 0;
                ties += r == 0;
            }
            streak = r == 0 ? 0 : (r > 0 ? (streak > 0 ? streak + 1 : 1) : (streak < 0 ? streak - 1 : -1));
            lastGame = &g;
        }
        f["wins"] = wins;
        f["losses"] = losses;
        f["ties"] = ties;
        f["games"] = wins + losses + ties;
        f["streak"] = streak;
        f["week"] = m.request.week;
        if (lastGame) {
            const bool home = lastGame->home == id;
            const int pf = home ? lastGame->hs : lastGame->as, pa = home ? lastGame->as : lastGame->hs;
            f["last_result"] = pf > pa ? 1 : pf < pa ? -1 : 0.5;
            f["last_pf"] = pf;
            f["last_pa"] = pa;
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
    const Meeting* lastMeet = nullptr;
    for (const Meeting& g : all) {
        const bool fwd = g.home == ids[0] && g.away == ids[1], rev = g.home == ids[1] && g.away == ids[0];
        if (!fwd && !rev) continue;
        ++meetings;
        const int h = fwd ? g.hs : g.as, a = fwd ? g.as : g.hs; // (from today's home team's side)
        const int r = h > a ? 1 : h < a ? -1 : 0;
        hw += r > 0;
        aw += r < 0;
        streak = r == 0 ? 0 : (r > 0 ? (streak > 0 ? streak + 1 : 1) : (streak < 0 ? streak - 1 : -1));
        lastMeet = &g;
    }
    mf["meetings"] = meetings;
    mf["home_wins"] = hw;
    mf["away_wins"] = aw;
    mf["streak"] = streak;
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
    stories(w, m, info);
    missing(w, m, engine, info);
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
    info.background = [wp, mc, ids, season, engine, shares](int side, int person, fcall::Facts& f, fcall::Tokens& t) {
        const Player* p = who(*wp, mc, side, person);
        if (!p) return;
        World& W = *wp;
        const PlayerFile& file = W.file(p->id);
        f["rookie"] = p->yearsPro == 0;
        f["years_pro"] = p->yearsPro;
        f["draft_round"] = file.draftRound;
        f["pro_bowls"] = file.proBowls;
        if (!p->college.empty()) t["college"] = p->college;
        if (!p->hometown.empty()) t["hometown"] = p->hometown;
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
            f["career_td"] = td;
            f["career_pass_td"] = ptd;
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
            }
        if (person == fsim::kPersonQB) {
            if (st.throws >= 120 && st.throwDepth / st.throws >= 9.5) f["rep_deep_thrower"] = 1;
            if (st.dropbacks >= 150 && double(st.scrambles) / st.dropbacks >= 0.07) f["rep_scrambler"] = 1;
        }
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
            for (const char* topic : {"first_td", "contract_year", "background", "new_team", "new_deal", "draft_pick", "debut", "first_start"})
                if (const auto it = w.boothSaid.find(pl->id + "|" + topic); it != w.boothSaid.end() && it->second == season) x.said.insert(topic);
        }
    fcall::BoothInfo info = live; // the teams, the seed, playoff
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
    return info;
}

void apply_booth_said(World& w, const std::vector<std::string>& said)
{
    for (const std::string& k : said) w.boothSaid[k] = w.year.season;
}

} // namespace fmgmt
