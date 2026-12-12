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

TEST_CASE("sim bridge: every player carries the full rating card (#92, Rob 2026-12-02)")
{
    Lab L;
    const std::string team = L.w.L.teams[0].id;
    SimLineup lineup;
    const fsim::Team t = build_sim_team(L.w, team, lineup);
    auto full = [](const fsim::RatingCard& c) {
        int n = 0;
        for (int i = 0; i < fsim::kRatingCount; ++i) n += c.has(static_cast<fsim::Rating>(i));
        return n;
    };
    // A QB, a receiver, a lineman, a rusher and a defender: every on-field rating, whatever his position. The sim's card
    // keys are management's names (#184); a card key management doesn't rate (concentration, cut from players) stays
    // unsent.
    int rated = 0;
    for (int i = 0; i < fsim::kRatingCount; ++i) {
        try {
            (void)L.w.pd.rating(fsim::rating_key(static_cast<fsim::Rating>(i)));
            ++rated;
        } catch (const DataError&) {
        }
    }
    CHECK(rated >= fsim::kRatingCount - 2);
    CHECK(full(t.qb.card) == rated);
    CHECK(full(t.receivers[0].card) == rated);
    CHECK(full(t.line[0].card) == rated);
    CHECK(full(t.rush[0].card) == rated);
    CHECK(full(t.defenders[0].card) == rated);
    // The card is his card: an edge's zone coverage and a guard's catching are his own ratings.
    const Player* edge = L.w.player(lineup[fsim::kPersonRush]);
    CHECK(t.rush[0].card.get(fsim::Rating::ZoneCoverage, -1) == edge->rating_i(L.w.pd.rating("zone_coverage")));
    const Player* lg = L.w.player(lineup[fsim::kPersonLine + 1]);
    CHECK(t.line[1].card.get(fsim::Rating::Catching, -1) == lg->rating_i(L.w.pd.rating("catching")));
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

TEST_CASE("sim bridge: the engine plays a whole regular season and keeps every box score [slow]")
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

// Jersey numbers (#110: the referee's "number seventy-four"): dealt from the league's ranges, one a man per team.
#include "footballmgmt/jersey.h"

TEST_CASE("jersey numbers: every man one, none shared on a team, inside his position's ranges, the same each call")
{
    Lab L;
    for (int ti = 0; ti < 4; ++ti) {
        const std::string team = L.w.L.teams[std::size_t(ti)].id;
        const std::map<std::string, int> nums = jersey_numbers(L.w, team);
        CHECK(nums == jersey_numbers(L.w, team));
        CHECK(nums.size() >= L.w.on_team(team, Status::Roster).size());
        std::set<int> seen;
        for (const auto& [id, n] : nums) {
            CHECK_MESSAGE(seen.insert(n).second, team << " shares number " << n);
            const Player* p = L.w.player(id);
            REQUIRE(p != nullptr);
            if (p->group == "QB") CHECK(n <= 19);
            if (p->group == "OL") CHECK((n >= 50 && n <= 79));
            if (p->group == "CB" || p->group == "S") CHECK(n <= 49);
        }
    }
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
    CHECK(f["has_jersey"] == 1);
    CHECK(f["jersey"] == jersey_numbers(L.w, home).at(qb->id));
    if (!qb->college.empty()) CHECK(t["college"] == qb->college);
    // Nothing hidden: no rating, potential or personality crosses (only these keys).
    const std::set<std::string> allowed = {"has_jersey", "jersey", "rookie", "years_pro", "draft_round", "pro_bowls", "contract_year", "revenge", "career_td",
                                           "career_pass_td", "rep_deep_thrower", "rep_scrambler", "rep_ball_hawk",
                                           // public too (#110 groups 2-5): roster firsts, the injury report, league leaders, ties
                                           "debut", "first_start", "new_team", "inj_status", "new_deal", "draft_pick", "draft_ago",
                                           "lg_rank_pass_yds", "lg_rank_pass_td", "lg_rank_rush_yds", "lg_rank_rec_yds", "lg_rank_sacks",
                                           "lg_rank_picks", "hometown_game", "tie_kind", "tie_ago",
                                           // the game log (box scores) and the public injury reports
                                           "games_logged", "best_rush_yds", "best_rec_yds", "best_pass_yds", "best_sacks", "best_catches",
                                           "back_games",
                                           // the media guide (age, seasons), the film's labels, and his interview voice (what he
                                           // says, never the label: README "What the booth may know")
                                           "age", "season_nth", "years_team", "one_team", "rep_checkdown", "rep_bouncer", "voice",
                                           // his listed size (public), big or small for his position
                                           "height_in", "weight_lb", "size_kind"};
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

// Around the league in progress (#110 group 4): the scoreboard's finals carry their points by quarter, and the booth
// snapshot hands them on with the teams and which side is the division rival.
TEST_CASE("booth feed: scores elsewhere carry their quarters")
{
    Lab L;
    World& w = L.w;
    const std::string home = w.L.teams[0].id, away = w.L.teams[1].id;
    std::string x, y;
    for (const Team& t : w.L.teams)
        if (t.id != home && t.id != away) {
            if (x.empty()) x = t.id;
            else if (y.empty()) y = t.id;
        }
    SimEngine engine;
    engine.board = std::make_shared<Scoreboard>();
    Scoreboard::Final fin{"GX", x, y, 17, 10};
    fin.quarters[0] = {7, 3, 0, 7, 0};
    fin.quarters[1] = {0, 10, 0, 0, 0};
    engine.board->add(fin);
    const SimMatch m = prepare_sim_match(w, req(w, home, away, 61), false);
    const fcall::BoothInfo info = booth_snapshot(w, m, &engine, std::make_shared<std::vector<std::string>>());
    REQUIRE(info.elsewhere);
    const auto games = info.elsewhere();
    REQUIRE(games.size() == 1);
    const auto& g = games[0];
    CHECK(g.facts.at("hq1") == 7);
    CHECK(g.facts.at("hq2") == 3);
    CHECK(g.facts.at("aq2") == 10);
    CHECK(g.tokens.at("home_team") == w.L.team(x).name);
    CHECK(g.tokens.at("away_team") == w.L.team(y).name);
    if (g.facts.at("rival_side") >= 0) CHECK((g.facts.count("rival_home") == 1 && g.facts.count("rival_away") == 1));
}

// Rob's note 2026-12-03 (player colour): age and seasons from the media guide; the film's labels against the league's
// tape; his interview voice from the shown personality label, only for a man in his third season or later, and never
// the label itself in a token.
TEST_CASE("booth feed: age, career, the film's style labels and the interview voice")
{
    Lab L;
    World& w = L.w;
    const std::string home = w.L.teams[0].id, away = w.L.teams[1].id;
    const int season = w.year.season;
    const SimMatch m0 = prepare_sim_match(w, req(w, home, away, 51), false);
    const std::string qbId = m0.lineups[0][fsim::kPersonQB], rbId = m0.lineups[0][(fsim::kPersonReceiver + 4)];
    // The league's tape: twelve passers and twelve backs; ours throws the shortest and bounces the most.
    int n = 0;
    for (const Player& p : w.st.players) {
        if (n >= 12) break;
        if (p.id == qbId || p.id == rbId) continue;
        StyleStats& s = w.file(p.id).style[season];
        s.throws = 200;
        s.throwDepth = 200 * (8.0 + n * 0.3);
        s.carries = 100;
        s.outsideRuns = 10 + n;
        ++n;
    }
    {
        StyleStats& q = w.file(qbId).style[season];
        q.throws = 200;
        q.throwDepth = 200 * 5.0;
        StyleStats& r = w.file(rbId).style[season];
        r.carries = 100;
        r.outsideRuns = 45;
    }
    Player* qb = w.player(qbId);
    REQUIRE(qb != nullptr);
    qb->age = 33;
    qb->yearsPro = 10;
    qb->yearsWithTeam = 10;
    qb->personalityArchetype = "Hothead";
    qb->body.heightIn = 77;
    qb->body.weightLb = 250;
    const SimMatch m = prepare_sim_match(w, req(w, home, away, 51), false);
    const fcall::BoothInfo info = booth_info(w, m);
    fcall::Facts f, rf;
    fcall::Tokens t, rt;
    info.background(0, fsim::kPersonQB, f, t);
    info.background(0, (fsim::kPersonReceiver + 4), rf, rt);
    CHECK(f["age"] == 33);
    CHECK(t["age_words"] == "thirty-three");
    CHECK(f["season_nth"] == 11);
    CHECK(t["season_words"] == "eleventh");
    CHECK(f["years_team"] == 11);
    CHECK(f["one_team"] == 1);
    CHECK(f["rep_checkdown"] == 1);
    CHECK(rf["rep_bouncer"] == 1);
    CHECK(f["voice"] == 6);
    // his size as a broadcast says it; a 6-5, 250 quarterback is big for his position
    CHECK(f["height_in"] == 77);
    CHECK(f["weight_lb"] == 250);
    CHECK(t["size_words"] == "six-five, two-fifty");
    CHECK(f["size_kind"] == 1);
    for (const auto& [k, v] : t) CHECK_MESSAGE(v.find("Hothead") == std::string::npos, k);
    // a second-year man: no voice yet; a label with nothing a camera would catch: none either
    qb->yearsPro = 1;
    fcall::Facts g;
    fcall::Tokens gt;
    booth_info(w, m).background(0, fsim::kPersonQB, g, gt);
    CHECK(g.count("voice") == 0);
    qb->yearsPro = 10;
    qb->personalityArchetype = "Mercenary";
    fcall::Facts h;
    fcall::Tokens ht;
    booth_info(w, m).background(0, fsim::kPersonQB, h, ht);
    CHECK(h.count("voice") == 0);
    // the spoken forms: six-foot, two-oh-five; six-one, two thirty-eight; a small quarterback
    qb->body.heightIn = 72;
    qb->body.weightLb = 205;
    fcall::Facts k;
    fcall::Tokens kt;
    booth_info(w, m).background(0, fsim::kPersonQB, k, kt);
    CHECK(kt["size_words"] == "six-foot, two-oh-five");
    CHECK(k["size_kind"] == 2);
    qb->body.heightIn = 73;
    qb->body.weightLb = 238;
    fcall::Facts k2;
    fcall::Tokens kt2;
    booth_info(w, m).background(0, fsim::kPersonQB, k2, kt2);
    CHECK(kt2["size_words"] == "six-one, two thirty-eight");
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
        // the earlier meeting, told before kickoff or with the record (Rob 2026-12-01: the series behind the record)
        rematch = rematch || ((l.rule == "story.match.rematch_lost" || l.rule == "story.season.series.met_lost" ||
                               l.rule == "story.match.heated.last") &&
                              l.text.find("twenty-seven to twenty") != std::string::npos);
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
    // His stand-in (review 2026-12-02, "who replaces him?"): a man in today's starting slots from his group who isn't a
    // regular starter. Every such man but the first has started both games; the first never has.
    std::string standIn;
    for (int person = 0; person < fsim::kPeople; ++person) {
        if (person > fsim::kPersonBacker + 1 && person != fsim::kPersonTE) continue;
        const Player* c = w.player(m.lineups[0][std::size_t(person)]);
        if (!c || c->group != starter->group) continue;
        w.file(c->id).seasons.clear();
        if (standIn.empty()) standIn = c->id;
        else w.file(c->id).line(season, home).gamesStarted = 2;
    }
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
    REQUIRE(!standIn.empty()); // (his group has starting slots)
    {
        REQUIRE(out.facts.count("has_out_sub"));
        CHECK(out.tokens.at("out_sub") == w.player(standIn)->name());
        CHECK(out.facts.at("out_sub_first") == 1); // no starts anywhere
    }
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
    // by his full name or his surname (off the field it's about half and half, Rob 2026-12-03)
    const std::string full = starter->name(), surname = full.substr(full.rfind(' ') + 1);
    for (const fcall::Line& l : b.booth->lines()) told = told || (l.snap == -1 && l.text.find(surname) != std::string::npos);
    CHECK(told);
    w.season.results.clear();
}

// #110 groups 3-5: the race (clinching and elimination, certain whatever else happens), the league's ranks from the box
// scores, the place, and the day's other scores from the engine's board.
TEST_CASE("booth feed: the race, the league's ranks, the place and scores from elsewhere")
{
    Lab L;
    World& w = L.w;
    const std::string home = w.L.teams[0].id;
    std::vector<std::string> mates, others;
    for (const Team& t : w.L.teams)
        if (t.id != home) (w.L.same_division(t.id, home) ? mates : others).push_back(t.id);
    REQUIRE(mates.size() >= 1);
    REQUIRE(others.size() >= 5 + mates.size());
    const std::string away = mates[0];
    const int season = w.year.season;
    // Three weeks. Home and away (division mates) won both games; the rest of the division lost both. Week 3 today.
    w.season.results.clear();
    std::size_t k = 0;
    auto beat = [&](const std::string& a, const std::string& b, int week) { w.season.results.push_back({"r" + std::to_string(k++), week, a, b, 24, 10, 3, 1}); };
    for (int wk : {1, 2}) {
        beat(home, others[std::size_t(wk)], wk);
        beat(away, others[std::size_t(2 + wk)], wk);
        for (std::size_t i = 1; i < mates.size(); ++i) beat(others[5 + i], mates[i], wk);
    }
    w.season.schedule.games.clear();
    std::vector<std::string> rest;
    for (const Team& t : w.L.teams)
        if (t.id != home && t.id != away) rest.push_back(t.id);
    w.season.schedule.games.push_back({"T3", 3, home, away});
    for (std::size_t i = 0; i + 1 < rest.size(); i += 2) w.season.schedule.games.push_back({"W3-" + std::to_string(i), 3, rest[i], rest[i + 1]});
    // Box scores: home ran for 200 a game three times; two other teams 50.
    SimEngine engine;
    for (int i = 0; i < 3; ++i) {
        SimBoxScore b;
        b.gameId = "B" + std::to_string(i);
        b.home = home;
        b.away = others[0];
        b.season = season;
        b.score = {24, 10};
        b.stats[0].rush_yards = 200;
        b.stats[1].rush_yards = 50;
        engine.boxes[b.gameId] = b;
        b.gameId = "C" + std::to_string(i);
        b.home = others[1];
        b.away = others[2];
        b.stats[0].rush_yards = 50;
        engine.boxes[b.gameId] = b;
    }
    const GameRequest r{"T3", season, 3, home, away, false, false, true, 47};
    const SimMatch m = prepare_sim_match(w, r, false);
    const fcall::BoothInfo info = booth_info(w, m, &engine);
    const fcall::Facts& h = info.season[0].facts;
    CHECK(h.at("clinch_div_if_win") == 1); // 3 wins; nobody else in the division can reach 3
    CHECK(h.at("div_clinched") == 0);
    CHECK(h.at("elim_div_if_loss") == 1);  // a loss and the away side has 3, more than home can reach
    CHECK(h.at("div_out") == 0);
    CHECK(info.season[1].facts.at("clinch_div_if_win") == 1);
    CHECK(h.at("rank_rush") == 1);
    CHECK(h.at("low_rush") == 4); // the best of four teams with games
    CHECK(info.season[0].tokens.at("rush_pg_words") == "about two hundred yards a game");
    CHECK(info.season[0].tokens.at("rank_rush_nth") == "first");
    CHECK(info.season[1].facts.count("rank_rush") == 0); // no games in the box scores
    // The place: the home stadium, the time zones between the cities.
    const Team& ht = w.L.team(home);
    CHECK(info.place.tokens.at("stadium") == ht.stadium.name);
    CHECK(info.place.facts.at("tz_diff") == std::abs(w.L.city_of(home).utcOffset - w.L.city_of(away).utcOffset));
    // Scores from elsewhere: a game a division team lost (the visitors here, as if from another day's board); our own
    // game is left out.
    engine.board = std::make_shared<Scoreboard>();
    engine.board->add({"W3-x", others[3], away, 27, 13});
    engine.board->add({"T3", home, away, 10, 7});
    const fcall::BoothInfo snap = booth_snapshot(w, m, &engine, nullptr);
    REQUIRE(snap.elsewhere);
    const std::vector<fcall::BoothInfo::Story> games = snap.elsewhere();
    REQUIRE(games.size() == 1);
    CHECK(games[0].facts.at("rival_side") == 0);
    CHECK(games[0].facts.at("rival_lost") == 1);
    CHECK(games[0].tokens.at("loser") == w.L.team(away).name);
    CHECK(games[0].tokens.at("final_score") == "twenty-seven to thirteen");
    w.season.results.clear();
}

// #110: a player's game log (his best game this season, from the box scores) and back from an injury (out on the public
// reports of the weeks just before).
TEST_CASE("booth feed: season highs from the game log, back from an injury")
{
    Lab L;
    World& w = L.w;
    const std::string home = w.L.teams[0].id, away = w.L.teams[1].id;
    const int season = w.year.season;
    w.season.schedule.games.clear();
    w.season.schedule.games.push_back({"T3", 3, home, away});
    const GameRequest r{"T3", season, 3, home, away, false, false, true, 47};
    const SimMatch m = prepare_sim_match(w, r, false);
    const std::string qb = m.lineups[0][std::size_t(fsim::kPersonQB)];
    const std::string wr = m.lineups[0][std::size_t(fsim::kPersonReceiver)];
    REQUIRE(!qb.empty());
    REQUIRE(!wr.empty());
    SimEngine engine;
    const int yards[] = {180, 265, 220};
    for (int i = 0; i < 3; ++i) {
        SimBoxScore b;
        b.gameId = "G" + std::to_string(i);
        b.home = home;
        b.away = away;
        b.season = season;
        b.week = i + 1;
        SimPlayerLine pl;
        pl.playerId = qb;
        pl.snaps = 60;
        pl.line.pass_yards = yards[i];
        b.players[0].push_back(pl);
        engine.boxes[b.gameId] = b;
    }
    SimBoxScore old;
    old.gameId = "OLD";
    old.season = season - 1;
    SimPlayerLine big;
    big.playerId = qb;
    big.snaps = 60;
    big.line.pass_yards = 450; // last season: not this season's log
    old.players[0].push_back(big);
    engine.boxes[old.gameId] = old;
    // The receiver was out the last two weeks with a hamstring (the public reports); week 0 he played through it.
    auto& reps = w.teams.at(home).injuryReports;
    reps.clear();
    for (int wk : {1, 2}) {
        InjuryReportWeek rw;
        rw.season = season;
        rw.week = wk;
        InjuryReportLine l;
        l.playerId = wr;
        l.bodyPart = "hamstring";
        l.designation = "Out";
        l.played = false;
        rw.lines.push_back(l);
        reps.push_back(rw);
    }
    const fcall::BoothInfo info = booth_info(w, m, &engine);
    fcall::Facts f;
    fcall::Tokens t;
    info.background(0, fsim::kPersonQB, f, t);
    CHECK(f["games_logged"] == 3);
    CHECK(f["best_pass_yds"] == 265);
    fcall::Facts g;
    fcall::Tokens u;
    info.background(0, fsim::kPersonReceiver, g, u);
    CHECK(g["back_games"] == 2);
    CHECK(u["back_words"] == "after missing two games with a hamstring injury");
    // He played in week 2 after all: only week 1's absence, and that's not the week just before.
    reps[1].lines[0].played = true;
    const fcall::BoothInfo again = booth_info(w, m, &engine);
    fcall::Facts h;
    fcall::Tokens v;
    again.background(0, fsim::kPersonReceiver, h, v);
    CHECK(h.count("back_games") == 0);
}

// Fog (booth plan 1c; decision 24: the booth knows only what's public). The same match, the same plays, told twice:
// once from the real World, once from a copy whose every player rating, potential, hidden trait, personality trait,
// tendency and development roll - and every staff rating and hidden trait - has been reversed. What's shown stays:
// names, bodies, stats, results, the shown personality label. Everything booth_feed.cpp hands the booth, and every
// fact bag the booth then queries, must be identical: if a fact read hidden data, the copy would tell it differently.
#include <sstream>

#include "footballmgmt/plan_mode.h"

namespace {

void scramble_hidden(World& w)
{
    for (Player& p : w.st.players) {
        for (double& x : p.ratings) x = 99.0 - x;
        for (double& x : p.pot) x = 99.0 - x;
        for (int& x : p.hidden) x = 21 - x;
        for (int& x : p.personality) x = 21 - x;
        for (int& x : p.tendencies) x = 99 - x;
        for (auto& [k, v] : p.proficiency) v = 101 - v;
        for (auto& [k, s] : p.schemes) s.value = 21.0 - s.value, s.peak = 21.0 - s.peak;
        p.talent = -p.talent;
        p.room = 22.0 - p.room;
        p.natShare = 1.0 - p.natShare;
        p.cliffAge = p.cliffAge > 0 ? 60 - p.cliffAge : 0;
        p.readability = 1.0 - p.readability;
        p.overall = 99 - p.overall;
        p.overallPotential = 99 - p.overallPotential;
        for (auto& [k, v] : p.roleOverall) v = 99 - v;
        p.archetype = "Scrambled";
        p.prevOverall = p.prevOverall >= 0 ? 99 - p.prevOverall : -1;
    }
    for (Staff& s : w.st.staff) {
        for (int& x : s.ratings) x = 21 - x;
        for (int& x : s.personality) x = 21 - x;
        for (int& x : s.tendencies) x = 21 - x;
        for (auto& [k, v] : s.mind) v = 21 - v;
        for (auto& [k, v] : s.roleFit) v = 21.0 - v;
        for (auto& [k, v] : s.groups) v = 21.0 - v;
        for (double& x : s.exact) x = 21.0 - x;
        s.potential = 21 - s.potential;
        s.biases.clear();
    }
}

// Everything the booth can learn from a BoothInfo, as text (names, stories, every man's background, elsewhere).
std::string booth_feed_view(const fcall::BoothInfo& info)
{
    std::ostringstream o;
    auto bag = [&](const char* what, const fcall::Facts& f, const fcall::Tokens& t) {
        o << what << ':';
        for (const auto& [k, v] : f) o << ' ' << k << '=' << v;
        o << " |";
        for (const auto& [k, v] : t) o << ' ' << k << '=' << v;
        o << '\n';
    };
    o << info.team[0] << ' ' << info.team[1] << ' ' << info.city[0] << ' ' << info.city[1] << '\n';
    for (int s = 0; s < 2; ++s) {
        bag("season", info.season[std::size_t(s)].facts, info.season[std::size_t(s)].tokens);
        for (const auto& m : info.missing[std::size_t(s)]) bag("missing", m.facts, m.tokens);
        for (int p = 0; p < fsim::kPeople; ++p) {
            fcall::Facts f;
            fcall::Tokens t;
            if (info.background) info.background(s, p, f, t);
            o << (info.full_name ? info.full_name(s, p) : std::string()) << ' ';
            bag("person", f, t);
        }
    }
    bag("matchup", info.matchup.facts, info.matchup.tokens);
    bag("place", info.place.facts, info.place.tokens);
    if (info.elsewhere)
        for (const auto& g : info.elsewhere()) bag("elsewhere", g.facts, g.tokens);
    return o.str();
}

} // namespace

TEST_CASE("booth feed: fog - no fact the booth hears depends on a rating or a hidden trait (booth plan 1c) [slow]")
{
    Lab L;
    World& w = L.w;
    SimEngine engine;
    engine.install(w);
    L.f.run_until(w.year.weekGames.at(2) - 1); // two weeks played: box scores, ranks, records, the injury report
    const Game* g = nullptr;
    for (const auto& sg : w.season.schedule.games)
        if (sg.week == 3) {
            g = &sg;
            break;
        }
    REQUIRE(g != nullptr);
    const SimMatch m = prepare_sim_match(w, {g->id, w.year.season, 3, g->home, g->away, g->neutral, false, false, 4242}, false);
    World hidden = plan_copy(w);
    scramble_hidden(hidden);
    // the scramble reached the copy (and not the real World)
    REQUIRE(!w.st.players.empty());
    CHECK(hidden.st.players[0].ratings != w.st.players[0].ratings);
    CHECK(hidden.player(w.st.players[0].id)->ratings == hidden.st.players[0].ratings);

    const fcall::BoothInfo real = booth_snapshot(w, m, &engine, std::make_shared<std::vector<std::string>>());
    const fcall::BoothInfo copy = booth_snapshot(hidden, m, &engine, std::make_shared<std::vector<std::string>>());
    // 1. What booth_feed.cpp hands over
    const std::string a = booth_feed_view(real), b = booth_feed_view(copy);
    CHECK(a.size() > 2000); // it told something (names, seasons, backgrounds)
    if (a != b) {
        std::istringstream ia(a), ib(b);
        std::string la, lb;
        while (std::getline(ia, la) && std::getline(ib, lb))
            if (la != lb) {
                FAIL_CHECK("booth_feed differs:\n  real:   " << la << "\n  hidden: " << lb);
                break;
            }
    }
    // 2. Every fact bag the booth queries over the whole game (the same plays: the same SimMatch), and every line
    const fcall::RuleSet rules = fcall::load_rules();
    REQUIRE(rules.errors().empty());
    using Bags = std::vector<std::pair<std::string, fcall::Facts>>;
    auto told = [&](fcall::BoothInfo info, Bags& bags) {
        info.query_log = [&bags](const std::string& e, const fcall::Facts& f) { bags.push_back({e, f}); };
        const fcall::Broadcast br = fcall::broadcast_game(m.setup, rules, info);
        std::vector<std::string> lines;
        for (const fcall::Line& l : br.booth->lines()) lines.push_back(l.text);
        return lines;
    };
    Bags qa, qb;
    const std::vector<std::string> ta = told(real, qa), tb = told(copy, qb);
    CHECK(qa.size() > 300);
    REQUIRE(qa.size() == qb.size());
    for (std::size_t i = 0; i < qa.size(); ++i)
        if (qa[i] != qb[i]) {
            std::string diff;
            for (const auto& [k, v] : qa[i].second) {
                const auto it = qb[i].second.find(k);
                if (it == qb[i].second.end() || it->second != v) diff += " " + k;
            }
            FAIL_CHECK("query " << i << " (" << qa[i].first << ") differs:" << diff);
            break;
        }
    CHECK(ta == tb);
}

TEST_CASE("a game left partway is finished from where it stands, never replayed from the kickoff (audit F8)")
{
    // The 3D match left at midway through the 3rd: the engine hands back its game as it stands and the sim plays on
    // (sim_rest_of_game). The plays already made stay, the score only grows from there, and the result is exactly
    // the one playing on would have given - leaving can't buy a better one.
    fsim::GameSetup gs;
    gs.seed = 18008;
    gs.fast.on = true;
    fsim::Game left(gs), on(gs);
    SimGameTracker tl(left), to(on);
    auto midway_q3 = [](const fsim::Game& g) { return g.state().quarter > 3 || (g.state().quarter == 3 && g.state().clock <= 450); };
    for (int guard = 0; guard < 400 && !left.over() && !midway_q3(left); ++guard) {
        left.play_next();
        tl.observe(left);
    }
    REQUIRE_FALSE(left.over());
    const std::array<int, 2> at = left.state().score;
    const std::size_t played = left.plays().size();
    const int snaps_home = left.stats()[0].pass_att + left.stats()[0].rush_att;
    const std::array<std::array<int, 5>, 2> halves = tl.quarters();
    sim_rest_of_game(left, tl);
    for (int guard = 0; guard < 400 && !on.over(); ++guard) {
        on.play_next();
        to.observe(on);
    }
    REQUIRE(left.over());
    MESSAGE("left at " << at[0] << "-" << at[1] << " after " << played << " snaps; final " << left.state().score[0] << "-"
                       << left.state().score[1]);
    CHECK(left.state().score[0] >= at[0]);
    CHECK(left.state().score[1] >= at[1]);
    CHECK(left.plays().size() > played);
    CHECK(left.stats()[0].pass_att + left.stats()[0].rush_att > snaps_home); // the box keeps what was played and adds the rest
    for (int side : {0, 1})
        for (int q : {0, 1}) CHECK(tl.quarters()[std::size_t(side)][std::size_t(q)] == halves[std::size_t(side)][std::size_t(q)]);
    CHECK(left.hash() == on.hash()); // the same game as playing on
}

#include "footballmgmt/sim_team.h"
TEST_CASE("penalty proneness reaches the sim as the bible's discipline: 1 -> 95, 10.5 -> 75, 20 -> 50 (audit F1)")
{
    using sim_team_detail::penalty_discipline;
    CHECK(penalty_discipline(1) == 95);
    CHECK(penalty_discipline(10.5) == 75);
    CHECK(penalty_discipline(20) == 50);
    CHECK(penalty_discipline(10) == 76);
    CHECK(penalty_discipline(11) == 74);
    for (int x = 1; x < 20; ++x) CHECK(penalty_discipline(x) >= penalty_discipline(x + 1)); // more prone, less disciplined
    // the sim's curve then spans about x0.12 to x2.46 the average player's flags
    CHECK(double(fsim::foul_proneness(95)) == doctest::Approx(0.12).epsilon(0.1));
    CHECK(double(fsim::foul_proneness(75)) == doctest::Approx(1.0));
    CHECK(double(fsim::foul_proneness(50)) == doctest::Approx(2.46).epsilon(0.02));
}

TEST_CASE("punts read the punter's punt ratings, field goals and kickoffs the kicker's (audit F5: no hang rating)")
{
    Lab L;
    Player* p = L.w.on_team(L.w.L.teams[0].id, Status::Roster)[0];
    auto set = [&](const char* key, double v) { p->ratings[std::size_t(L.w.pd.rating(key))] = v; };
    set("punt_power", 95);
    set("punt_accuracy", 90);
    set("kick_power", 40);
    set("kick_accuracy", 45);
    const fsim::KickerRatings pr = sim_team_detail::punter(L.w, *p), kr = sim_team_detail::kicker(L.w, *p);
    CHECK(pr.power == 95);
    CHECK(pr.accuracy == 90);
    CHECK(kr.power == 40);
    CHECK(kr.accuracy == 45);
    // in a game, a strong punter with weak kick ratings still punts long; the kicker's ratings don't move his punts
    auto gross = [](int pw, int acc, int kpw) {
        int n = 0, yards = 0;
        for (std::uint64_t seed = 4242; seed < 4272; ++seed) {
            fsim::GameSetup gs;
            gs.seed = seed;
            gs.fast.on = true;
            for (auto& t : gs.teams) {
                t.punter.power = pw;
                t.punter.accuracy = acc;
                t.kicker.power = t.kicker.accuracy = kpw;
            }
            fsim::Game g(gs);
            g.play_all();
            for (int side : {0, 1}) {
                n += g.punter_line(side).punts;
                yards += g.punter_line(side).punt_yards;
            }
        }
        return n ? double(yards) / n : 0.0;
    };
    const double strong = gross(95, 90, 40), weak = gross(40, 45, 40), strong_kicker = gross(95, 90, 95);
    MESSAGE("gross a punt: punter 95/90 " << strong << " yd, 40/45 " << weak << " yd; 95/90 with a 95 kicker " << strong_kicker);
    // (power 95 vs 40 is worth 5 x 0.55 = 2.75 yd on an open-field punt, less with the pinned ones; 30 games a side)
    CHECK(strong > weak + 1);
    CHECK(std::abs(strong_kicker - strong) < 1.5); // the kicker's ratings aren't the punter's
}

TEST_CASE("M2 the game plan's pass rate and the play-caller's lean call the offence together: a pass-first plan throws more, a run-first caller pulls it back [slow]")
{
    // Rob 2026-12-12: the plan and the play-caller's own run <-> pass lean combine ("so it can fight it or add to it")
    Lab L;
    const std::string a = L.w.L.teams[0].id, b = L.w.L.teams[1].id;
    const int ix = L.w.pd.tendency("run_pass");
    REQUIRE(ix >= 0);
    auto lean = [&](int v) { // the offence's caller (the coordinator; the head coach when he calls it) leans v
        for (auto& st : L.w.st.staff)
            if (st.teamId == a && (st.role == "Offensive coordinator" || st.role == "Head coach") && static_cast<std::size_t>(ix) < st.tendencies.size())
                st.tendencies[static_cast<std::size_t>(ix)] = v;
    };
    auto share = [&](double rate) {
        GamePlan gp;
        gp.season = L.w.year.season;
        gp.passRate = rate;
        auto& plans = L.w.teams.at(a).plans;
        plans.clear();
        plans.push_back(gp);
        int pass = 0, run = 0;
        for (std::uint64_t seed = 1; seed <= 16; ++seed) {
            const SimBoxScore g = play_sim_game(L.w, req(L.w, a, b, seed), true);
            pass += g.stats[0].pass_att + g.stats[0].sacks;
            run += g.stats[0].rush_att;
        }
        return double(pass) / double(pass + run);
    };
    lean(10); // a neutral caller: the plan alone moves it
    const double hi = share(0.70), mid = share(kPlanNeutralPassRate), lo = share(0.40);
    // the same neutral plan: a run-first caller (4) runs more, a pass-first one (16) throws more (his lean on top)
    lean(4);
    const double runCaller = share(kPlanNeutralPassRate);
    lean(16);
    const double passCaller = share(kPlanNeutralPassRate);
    MESSAGE("pass share over 16 games, neutral caller: plan 0.70 -> " << hi << ", 0.55 -> " << mid << ", 0.40 -> " << lo
            << "; plan 0.55 with a run-first caller (4) -> " << runCaller << ", a pass-first one (16) -> " << passCaller);
    CHECK(hi > mid);
    CHECK(mid > lo);
    CHECK(hi - lo > 0.06);
    CHECK(runCaller < mid);
    CHECK(passCaller > mid);
}
