#include "footballmgmt/booth_feed.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <set>

#include "footballmgmt/culture.h"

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
    info.background = [wp, mc, ids, season, engine](int side, int person, fcall::Facts& f, fcall::Tokens& t) {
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
            for (const char* topic : {"first_td", "contract_year", "background"})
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
