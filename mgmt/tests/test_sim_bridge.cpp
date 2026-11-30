// The sim bridge (ui-prototype milestone 2): management's games played by the sim.
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/sim_bridge.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 7101}};
    World& w = f.w();
    Lab() { build_all_depth_charts(w); }
};

GameRequest req(const World& w, const std::string& home, const std::string& away, std::uint64_t seed, bool playoff = false)
{
    return {"T-" + home + "-" + away, w.year.season, playoff ? 0 : 1, home, away, false, playoff, !playoff, seed};
}

} // namespace

TEST_CASE("sim bridge: the depth chart's starters fill the sim's slots, each once")
{
    Lab L;
    const std::string team = L.w.L.teams[0].id;
    SimLineup lineup;
    const fsim::Team t = build_sim_team(L.w, team, lineup);
    const auto& chart = L.w.teams.at(team).depth.chart;
    // management's adapter (sim_team.h): the first healthy man on the chart (roster, or an elevated practice-squad player)
    auto fit = [&](const std::string& id) {
        const Player* p = L.w.player(id);
        return p && p->teamId == team && (p->status == Status::Roster || (p->status == Status::PracticeSquad && L.w.files.at(id).elevated)) &&
               !L.w.injured(*p);
    };
    auto first = [&](const char* pkg, const char* slot) {
        for (const auto& id : chart.at(pkg).at(slot))
            if (fit(id)) return id;
        return std::string();
    };
    CHECK(lineup[fsim::kPersonQB] == first("base_off", "QB"));
    CHECK(lineup[fsim::kPersonLine + 0] == first("base_off", "LT"));
    CHECK(!lineup[fsim::kPersonDefender + 0].empty());
    // nobody in two starting slots (the returner may also start elsewhere)
    std::set<std::string> seen;
    for (int p = 0; p < fsim::kPeople; ++p) {
        const std::string& id = lineup[static_cast<std::size_t>(p)];
        if (id.empty() || p == fsim::kPersonRET) continue;
        CHECK_MESSAGE(seen.insert(id).second, "twice: " << id << " at " << fsim::person_name(p));
        CHECK(L.w.player(id)->teamId == team);
    }
    // ratings came across: the QB's arm is his arm strength
    const Player* qb = L.w.player(lineup[fsim::kPersonQB]);
    CHECK(std::abs(t.qb.arm - qb->rating_i(L.w.pd.rating("arm_strength"))) <= 12);
    CHECK(t.qb.weight == doctest::Approx(qb->body.weightLb * 0.4536).epsilon(0.01));
}

TEST_CASE("sim bridge: a game is deterministic from its seed, fast and full differ")
{
    Lab L;
    const std::string a = L.w.L.teams[0].id, b = L.w.L.teams[1].id;
    const SimBoxScore g1 = play_sim_game(L.w, req(L.w, a, b, 42), true);
    const SimBoxScore g2 = play_sim_game(L.w, req(L.w, a, b, 42), true);
    CHECK(g1.hash == g2.hash);
    CHECK(g1.score == g2.score);
    const SimBoxScore full = play_sim_game(L.w, req(L.w, a, b, 42), false);
    CHECK(full.fast == false);
    // the box score adds up: quarters to the final, the QB carries the team's passing
    for (std::size_t s = 0; s < 2; ++s) {
        int sum = 0;
        for (int q : g1.quarters[s]) sum += q;
        CHECK(sum == g1.score[s]);
        bool qb = false;
        for (const auto& pl : g1.players[s])
            if (pl.slot == fsim::person_name(fsim::kPersonQB)) { qb = true; CHECK(pl.passAtt == g1.stats[s].pass_att); CHECK(pl.snaps > 30); }
        CHECK(qb);
    }
}

TEST_CASE("sim bridge: a playoff game never ends tied")
{
    Lab L;
    const std::string a = L.w.L.teams[2].id, b = L.w.L.teams[3].id;
    for (std::uint64_t seed = 1; seed <= 12; ++seed) {
        const SimBoxScore g = play_sim_game(L.w, req(L.w, a, b, seed, true), true);
        CHECK(g.score[0] != g.score[1]);
        CHECK(!g.tieBroken); // the sim's own overtime decides it, not the bridge
    }
}

TEST_CASE("sim bridge: each player's stat line, and the lines add up to the team's")
{
    Lab L;
    const std::string a = L.w.L.teams[0].id, b = L.w.L.teams[1].id;
    for (std::uint64_t seed : {3u, 11u, 29u}) {
        const SimBoxScore g = play_sim_game(L.w, req(L.w, a, b, seed), true);
        for (std::size_t s = 0; s < 2; ++s) {
            const fsim::TeamStats& t = g.stats[s];
            fsim::StatLine sum;
            for (const auto& pl : g.players[s]) {
                add_stat_line(sum, pl.line);
                CHECK(pl.passAtt == pl.line.pass_att);
                CHECK(pl.passYards == pl.line.pass_yards);
            }
            CHECK(sum.pass_att == t.pass_att);
            CHECK(sum.completions == t.completions);
            CHECK(sum.pass_yards == t.pass_yards);
            CHECK(sum.rec_yards == t.pass_yards); // every completion's yards go to a receiver
            CHECK(sum.receptions == t.completions);
            CHECK(sum.rush_yards == t.rush_yards);
            CHECK(sum.rush_att == t.rush_att);
            CHECK(sum.fg_made == t.fg_made);
            CHECK(sum.punts == t.punts);
            CHECK(sum.tackles + sum.assists > 20); // the defence tackled someone
        }
    }
}

TEST_CASE("sim bridge: the engine plays a whole regular season and keeps every box score")
{
    Lab L;
    SimEngine e;
    e.install(L.w);
    L.f.run_until(L.w.year.weekGames.back() + 1);
    const auto& res = L.w.season.results;
    REQUIRE(!res.empty());
    CHECK(e.gamesPlayed == static_cast<int>(res.size()));
    long points = 0;
    for (const auto& r : res) {
        const SimBoxScore* b = e.box(r.gameId);
        REQUIRE(b);
        CHECK(b->score[0] == r.homeScore);
        CHECK(b->score[1] == r.awayScore);
        CHECK(r.homeTd == b->stats[0].touchdowns);
        points += r.homeScore + r.awayScore;
    }
    const double perTeam = static_cast<double>(points) / (2.0 * static_cast<double>(res.size()));
    CHECK(perTeam > 12);
    CHECK(perTeam < 35);
    // player stats were gathered: the season's rushing yards, player by player, add up to the box scores' team totals
    CHECK(!e.seasonStats.empty());
    long teamRush = 0, playerRush = 0;
    // (a slot a team couldn't fill plays with a stand-in: the box score's "stand-ins" row, kept out of season stats)
    for (const auto& [id, b] : e.boxes) {
        teamRush += b.stats[0].rush_yards + b.stats[1].rush_yards;
        for (const auto& side : b.players)
            for (const auto& pl : side)
                if (pl.playerId.empty()) {
                    CHECK(pl.slot == "stand-ins");
                    playerRush += pl.line.rush_yards;
                }
    }
    for (const auto& [id, seasons] : e.seasonStats)
        for (const auto& [season, ss] : seasons) {
            playerRush += ss.line.rush_yards;
            CHECK(!ss.team.empty());
        }
    CHECK(playerRush == teamRush);
    SimEngine::uninstall(L.w);
    CHECK(!L.w.gameEngine);
}

// #110 C8: the commentary booth's feed - real names, public background, season memory.
#include "footballcall/broadcast.h"
#include "footballmgmt/booth_feed.h"

TEST_CASE("booth feed: real names and public background; the booth says them; season memory")
{
    Lab L;
    const std::string home = L.w.L.teams[0].id, away = L.w.L.teams[1].id;
    const SimMatch m = prepare_sim_match(L.w, req(L.w, home, away, 31), false);
    fcall::BoothInfo info = booth_info(L.w, m);
    CHECK(info.team[0] == L.w.L.team(home).name);
    const Player* qb = L.w.player(m.lineups[0][fsim::kPersonQB]);
    REQUIRE(qb != nullptr);
    CHECK(info.full_name(0, fsim::kPersonQB) == qb->name());
    CHECK(info.last_name(0, fsim::kPersonQB) == qb->last);
    fcall::Facts f;
    fcall::Tokens t;
    info.background(0, fsim::kPersonQB, f, t);
    CHECK(f["rookie"] == (qb->yearsPro == 0 ? 1 : 0));
    CHECK(f["years_pro"] == qb->yearsPro);
    CHECK(f["career_td"] == -1); // no engine: unknown
    if (!qb->college.empty()) CHECK(t["college"] == qb->college);
    // Nothing hidden: no rating, potential or personality crosses (only these keys).
    const std::set<std::string> allowed = {"rookie", "years_pro", "draft_round", "pro_bowls", "contract_year", "revenge", "career_td",
                                           "career_pass_td", "rep_deep_thrower", "rep_scrambler", "rep_ball_hawk"};
    for (const auto& [k, v] : f) CHECK_MESSAGE(allowed.count(k) == 1, k);
    // Season memory lives in the World.
    CHECK_FALSE(info.said_this_season(0, fsim::kPersonQB, "background"));
    info.mark_said(0, fsim::kPersonQB, "background");
    CHECK(info.said_this_season(0, fsim::kPersonQB, "background"));
    // A called game names real players.
    const fcall::RuleSet rules = fcall::load_rules();
    REQUIRE(rules.errors().empty());
    const fcall::Broadcast b = fcall::broadcast_game(m.setup, rules, booth_info(L.w, m));
    bool named = false;
    for (const fcall::Line& l : b.booth->lines()) named = named || l.text.find(qb->last) != std::string::npos;
    CHECK(named);
}

// #110 C3 stories: the stories management hands the booth - each team's season, the matchup, a player's season line.
TEST_CASE("booth feed: each team's season, the matchup and a quarterback's season line")
{
    Lab L;
    World& w = L.w;
    const std::string home = w.L.teams[0].id, away = w.L.teams[1].id;
    std::string third;
    for (const Team& t : w.L.teams)
        if (t.id != home && t.id != away) {
            third = t.id;
            break;
        }
    const int season = w.year.season;
    w.season.results.clear();
    // Week 1: the visitors win here 27-20. Then home beat the third team twice (2-1, two straight); the visitors lose to it.
    w.season.results.push_back({"g1", 1, home, away, 20, 27, 2, 3});
    w.season.results.push_back({"g2", 2, home, third, 24, 10, 3, 1});
    w.season.results.push_back({"g3", 3, third, away, 30, 13, 4, 1});
    w.season.results.push_back({"g4", 4, third, home, 3, 31, 0, 4});
    SimEngine engine;
    const SimMatch m = prepare_sim_match(w, req(w, home, away, 41), false);
    const Player* qb = w.player(m.lineups[0][fsim::kPersonQB]);
    REQUIRE(qb != nullptr);
    SimSeasonStats& st = engine.seasonStats[qb->id][season];
    st.games = 4;
    st.line.pass_yards = 1012;
    st.line.pass_td = 7;
    st.line.ints_thrown = 2;
    const fcall::BoothInfo info = booth_info(w, m, &engine);
    const fcall::Facts& h = info.season[0].facts;
    CHECK(h.at("wins") == 2);
    CHECK(h.at("losses") == 1);
    CHECK(h.at("games") == 3);
    CHECK(h.at("streak") == 2);
    CHECK(h.at("last_result") == 1);
    CHECK(h.at("last_pf") == 31);
    CHECK(h.at("last_pa") == 3);
    CHECK(h.at("last_home") == 0);
    CHECK(info.season[0].tokens.at("last_opponent") == w.L.team(third).name);
    CHECK(h.at("div_rank") >= 1);
    const fcall::Facts& a = info.season[1].facts;
    CHECK(a.at("wins") == 1);
    CHECK(a.at("losses") == 1);
    CHECK(a.at("streak") == -1);
    // The matchup from the home side: one meeting, the visitors won it 27-20 this season.
    const fcall::Facts& mf = info.matchup.facts;
    CHECK(mf.at("meetings") == 1);
    CHECK(mf.at("away_wins") == 1);
    CHECK(mf.at("last") == 1);
    CHECK(mf.at("last_home_won") == 0);
    CHECK(mf.at("last_home_score") == 20);
    CHECK(mf.at("last_away_score") == 27);
    CHECK(mf.at("last_ago") == 0);
    CHECK(mf.at("streak") == -1);
    CHECK(mf.at("division") == (w.L.same_division(home, away) ? 1 : 0));
    // The quarterback's season line rides on his background; the snapshot keeps it all.
    fcall::Facts f;
    fcall::Tokens t;
    info.background(0, fsim::kPersonQB, f, t);
    CHECK(f["season_games"] == 4);
    CHECK(f["season_pass_yds"] == 1012);
    const fcall::BoothInfo snap = booth_snapshot(w, m, &engine, nullptr);
    CHECK(snap.season[0].facts.at("wins") == 2);
    CHECK(snap.matchup.facts.at("last_away_score") == 27);
    // A called game tells the stories with the real names.
    const fcall::RuleSet rules = fcall::load_rules();
    REQUIRE(rules.errors().empty());
    const fcall::Broadcast b = fcall::broadcast_game(m.setup, rules, booth_info(w, m, &engine));
    bool intro = false, rematch = false;
    for (const fcall::Line& l : b.booth->lines()) {
        intro = intro || (l.rule.rfind("story.qb", 0) == 0 && l.text.find(qb->last) != std::string::npos &&
                          l.text.find("over a thousand yards, seven touchdowns and two interceptions") != std::string::npos);
        rematch = rematch || l.rule == "story.match.rematch_lost";
    }
    CHECK(intro);
    CHECK(rematch);
    w.season.results.clear();
}

// #110 group 2: who's missing from this week's injury report (notable: a regular starter), who's playing hurt, and
// the roster firsts on a player's background: a debut, a first start, a new team (signed or traded), a new deal, a
// high draft pick.
TEST_CASE("booth feed: the injury report's missing starters, playing hurt and roster firsts")
{
    Lab L;
    World& w = L.w;
    const std::string home = w.L.teams[0].id, away = w.L.teams[1].id, third = w.L.teams[2].id;
    const int season = w.year.season;
    w.season.results.clear();
    w.season.results.push_back({"g1", 1, home, third, 20, 10, 2, 1});
    w.season.results.push_back({"g2", 2, third, home, 13, 17, 1, 2});
    SimEngine engine;
    const SimMatch m = prepare_sim_match(w, req(w, home, away, 43), false);
    std::set<std::string> playing(m.lineups[0].begin(), m.lineups[0].end());
    playing.insert(m.specialists[0][0]);
    playing.insert(m.specialists[0][1]);
    // A home player not dressed today who has started both games, out with an ankle; a bench player not notable.
    const Player* starter = nullptr;
    const Player* bench = nullptr;
    for (const Player* p : w.on_team(home, Status::Roster))
        if (!playing.count(p->id) && p->group != "ST") {
            if (!starter) starter = p;
            else if (!bench) bench = p;
        }
    REQUIRE(starter != nullptr);
    REQUIRE(bench != nullptr);
    for (const Player* p : {starter, bench}) {
        w.file(p->id).seasons.clear();
        w.file(p->id).proBowls = 0;
    }
    w.file(starter->id).line(season, home).gamesStarted = 2;
    // Playing hurt: the home quarterback, questionable with a hamstring.
    const Player* qb = w.player(m.lineups[0][fsim::kPersonQB]);
    REQUIRE(qb != nullptr);
    InjuryReportWeek rep;
    rep.season = season;
    rep.week = 1;
    rep.lines.push_back({});
    rep.lines.back().playerId = starter->id;
    rep.lines.back().bodyPart = "ankle";
    rep.lines.back().designation = "Out";
    rep.lines.back().timeline = "Week to week";
    rep.lines.push_back({});
    rep.lines.back().playerId = bench->id;
    rep.lines.back().bodyPart = "knee";
    rep.lines.back().designation = "Out";
    rep.lines.push_back({});
    rep.lines.back().playerId = qb->id;
    rep.lines.back().bodyPart = "hamstring";
    rep.lines.back().designation = "Questionable";
    w.teams.at(home).injuryReports = {rep};
    // Roster firsts on the away side's receivers: a debut (and so a first start), a signing from the third team, a
    // trade from it, a new deal this week, this year's third overall pick.
    std::array<const Player*, 5> r{};
    for (int i = 0; i < 5; ++i) {
        r[std::size_t(i)] = w.player(m.lineups[1][std::size_t(fsim::kPersonReceiver + i)]);
        REQUIRE(r[std::size_t(i)] != nullptr);
        PlayerFile& f = w.file(r[std::size_t(i)]->id);
        f.seasons.clear();
        f.priorSeasons = 1; // a veteran: no debut
        f.draftRound = 0;
        f.line(season - 1, away).gamesActive = 16; // here last season
    }
    w.file(r[0]->id).priorSeasons = 0;
    w.file(r[0]->id).seasons.clear();
    for (int i : {1, 2}) {
        PlayerFile& f = w.file(r[std::size_t(i)]->id);
        f.seasons.clear();
        f.line(season - 1, third).gamesActive = 16;
    }
    TradeRecord tr;
    tr.day = w.today;
    tr.from = third;
    tr.to = away;
    tr.fromPlayers = {r[2]->id};
    w.trades.push_back(tr);
    w.log_tx(away, "extension", r[3]->id, "Extension");
    PlayerFile& pick = w.file(r[4]->id);
    pick.draftRound = 1;
    pick.draftPick = 3;
    pick.draftYear = season;

    const fcall::BoothInfo info = booth_info(w, m, &engine);
    REQUIRE(info.missing[0].size() == 1); // the starter; the bench player isn't notable; the quarterback is playing
    const fcall::BoothInfo::Story& out = info.missing[0][0];
    CHECK(out.tokens.at("out_name") == starter->name());
    CHECK(out.tokens.at("out_injury") == "an ankle injury");
    CHECK(out.tokens.at("out_role").rfind("their starting ", 0) == 0);
    CHECK(out.facts.at("out_rank") == 1);
    CHECK(out.facts.at("out_timeline") == 1);
    CHECK(info.missing[1].empty());
    auto bg = [&](int side, int person) {
        fcall::Facts f;
        fcall::Tokens t;
        info.background(side, person, f, t);
        return std::make_pair(f, t);
    };
    const auto q = bg(0, fsim::kPersonQB);
    CHECK(q.first.at("inj_status") == 1);
    CHECK(q.second.at("inj_injury") == "a hamstring injury");
    const auto d = bg(1, fsim::kPersonReceiver);
    CHECK(d.first.at("debut") == 1);
    CHECK(d.first.at("first_start") == 1);
    const auto s1 = bg(1, fsim::kPersonReceiver + 1);
    CHECK(s1.first.at("new_team") == 2);
    CHECK(s1.second.at("old_team") == w.L.team(third).name);
    CHECK(s1.first.count("debut") == 0);
    const auto s2 = bg(1, fsim::kPersonReceiver + 2);
    CHECK(s2.first.at("new_team") == 1);
    const auto s3 = bg(1, fsim::kPersonReceiver + 3);
    CHECK(s3.first.at("new_deal") == 1);
    CHECK(s3.first.count("new_team") == 0); // here last season
    const auto s4 = bg(1, fsim::kPersonReceiver + 4);
    CHECK(s4.first.at("draft_pick") == 3);
    CHECK(s4.second.at("pick_words") == "the third overall pick in this year's draft");
    // The snapshot carries the missing list; a called game tells it before kickoff.
    const fcall::BoothInfo snap = booth_snapshot(w, m, &engine, nullptr);
    REQUIRE(snap.missing[0].size() == 1);
    const fcall::RuleSet rules = fcall::load_rules();
    const fcall::Broadcast b = fcall::broadcast_game(m.setup, rules, snap);
    bool told = false;
    for (const fcall::Line& l : b.booth->lines()) told = told || (l.snap == -1 && l.text.find(starter->name()) != std::string::npos);
    CHECK(told);
    w.season.results.clear();
}
