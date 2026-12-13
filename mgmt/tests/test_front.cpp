// The front (front.h): the narrow door for a game engine. Commands queue to its worker; snapshots are copies.
#include <doctest/doctest.h>

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <optional>
#include <thread>

#include "footballmgmt/front.h"
#include "footballmgmt/data.h"
#include "footballsim/passplay.h"

using namespace fmgmt;

namespace {

// Waits until the worker has nothing queued (or a minute passes).
FrontView settle(const Front& f)
{
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    for (;;) {
        FrontView v = f.snapshot();
        if (!v.busy || std::chrono::steady_clock::now() > until) return v;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

// Game day's holds through their to-dos: the chart's holes to the head coach, then the staff's 48 at the check-in;
// then today's stop is game day again
FrontView take_staff_48(Front& f, FrontView v)
{
    for (int round = 0; round < 3; ++round) {
        bool took = false;
        for (const auto& t : v.todos)
            if (t.kind == "depth_holes" || t.kind == "actives" || t.kind == "discipline") { // (a discipline card holds game day: stick to the code)
                f.todo_accept(t.id);
                v = settle(f);
                took = true;
                break;
            }
        // the staff pop-up (Rob 2026-12-12): their fix this once, from the pop-up's own button
        if (!took && !v.popups.empty()) {
            f.page_act(v.popups.front().buttons.front().action);
            v = settle(f);
            took = true;
        }
        if (!took) break;
    }
    return v;
}

} // namespace

TEST_CASE("front: build a league, pick a team, Continue to game day and the recap")
{
    Front f;
    CHECK_FALSE(f.snapshot().ready);
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = 7301;
    f.new_league(o);
    CHECK(f.snapshot().busy); // queued: busy at once
    FrontView v = settle(f);
    REQUIRE(v.ready);
    CHECK(v.error.empty());
    CHECK(v.teams.size() == 8);
    CHECK_FALSE(v.chosen);

    f.advance(); // before a pick: refused, reported, nothing breaks
    v = settle(f);
    CHECK_FALSE(v.error.empty());

    const std::string pick = v.teams[2].id;
    f.choose_team(pick);
    v = settle(f);
    CHECK(v.chosen);
    CHECK(v.error.empty());
    CHECK(v.teamName == v.teams[2].name);
    CHECK_FALSE(v.nextStop.empty());

    // Continue until your first game has been played
    int guard = 0;
    while (v.lastGame.empty() && guard++ < 20) {
        const int before = v.version;
        f.advance();
        v = settle(f);
        CHECK(v.version > before);
        CHECK(v.error.empty());
        v = take_staff_48(f, v);
    }
    CHECK_FALSE(v.lastGame.empty());
    CHECK_FALSE(v.scores.empty());
    bool ours = false;
    for (const auto& g : v.scores) ours = ours || g.ours;
    CHECK(ours);
    CHECK(v.division.size() >= 2);
    CHECK_FALSE(v.record.empty());
}

TEST_CASE("front: destroying it while a Continue runs returns promptly")
{
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = 7302;
    auto f = std::make_unique<Front>();
    f->new_league(o);
    FrontView v = settle(*f);
    REQUIRE(v.ready);
    f->choose_team(v.teams[0].id);
    settle(*f);
    f->advance();
    f->advance();
    const auto a = std::chrono::steady_clock::now();
    f.reset();
    CHECK(std::chrono::duration<double>(std::chrono::steady_clock::now() - a).count() < 20.0);
}

namespace {

// Waits for the match to come out (or a minute).
std::shared_ptr<const FrontMatch> wait_match(Front& f)
{
    const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(60);
    while (std::chrono::steady_clock::now() < until) {
        if (auto m = f.take_match()) return m;
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    return nullptr;
}

FrontView to_game_day(Front& f, std::uint64_t seed)
{
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = seed;
    f.new_league(o);
    FrontView v = settle(f);
    f.choose_team(v.teams[1].id);
    v = settle(f);
    for (int guard = 0; !v.canPlay && guard < 20; ++guard) {
        f.advance();
        v = settle(f);
        v = take_staff_48(f, v);
    }
    return v;
}

} // namespace

TEST_CASE("front: game day hands your game to the engine; the finished game is the league's result")
{
    Front f;
    FrontView v = to_game_day(f, 7303);
    REQUIRE(v.canPlay);
    CHECK(v.matchup.rfind("Week ", 0) == 0);
    CHECK_FALSE(f.take_match()); // nothing out before play_game

    f.play_game();
    auto m = wait_match(f);
    REQUIRE(m);
    CHECK_FALSE(f.take_match()); // handed out once
    CHECK(f.snapshot().playing);
    CHECK_FALSE(m->setup.fast.on); // a game you play is full mode
    CHECK(m->setup.teams[static_cast<std::size_t>(m->you)].name == v.teamName);
    CHECK(m->title == v.matchup);

    // The engine's loop: snap by snap with the AI's calls, the tracker watching (as the 3D director does)
    fsim::Game game(m->setup);
    SimGameTracker t(game);
    for (int guard = 0; guard < 400 && !game.over(); ++guard) {
        const fsim::PassSetup s = game.setup_for_next();
        t.observe(game);
        if (game.over() || !game.pending()) continue;
        game.apply(fsim::PassPlay(s).run());
        t.observe(game);
    }
    REQUIRE(game.over());
    int q0 = 0, q1 = 0;
    for (int q = 0; q < 5; ++q) {
        q0 += t.quarters()[0][static_cast<std::size_t>(q)];
        q1 += t.quarters()[1][static_cast<std::size_t>(q)];
    }
    CHECK(q0 == game.state().score[0]); // every point counted in some quarter
    CHECK(q1 == game.state().score[1]);
    f.finish_match(game, t);
    v = settle(f);
    CHECK(v.error.empty());
    CHECK_FALSE(v.playing);
    CHECK_FALSE(v.canPlay); // the Continue went on past game day
    REQUIRE_FALSE(v.lastGame.empty());
    // the league kept the score you played (a tie the regular season allows stays a tie)
    const std::string home = std::to_string(game.state().score[0]), away = std::to_string(game.state().score[1]);
    CHECK(v.lastGame.find(m->away + " " + away + " at " + m->home + " " + home) != std::string::npos);
}

TEST_CASE("front: a match the engine gives up on is simmed; closing mid-match returns [slow]")
{
    {
        Front f;
        FrontView v = to_game_day(f, 7304);
        REQUIRE(v.canPlay);
        f.play_game();
        auto m = wait_match(f);
        REQUIRE(m);
        f.cancel_match();
        v = settle(f);
        CHECK(v.error.empty());
        CHECK_FALSE(v.lastGame.empty());
    }
    auto f = std::make_unique<Front>();
    FrontView v = to_game_day(*f, 7305);
    REQUIRE(v.canPlay);
    f->play_game();
    REQUIRE(wait_match(*f));
    const auto t0 = std::chrono::steady_clock::now();
    f.reset(); // the match is out: closing sims it and ends the day
    CHECK(std::chrono::steady_clock::now() - t0 < std::chrono::seconds(20));
}

TEST_CASE("front: the data folder can be named (a packaged game's copy); a wrong one is reported")
{
    {
        Front f;
        FrontOptions o;
        o.config = "stage4-8";
        o.seed = 7306;
        o.dataDir = DataDir::default_root(); // the same folder, named
        f.new_league(o);
        const FrontView v = settle(f);
        CHECK(v.ready);
        CHECK(v.error.empty());
        CHECK(v.teams.size() == 8);
    }
    Front f;
    FrontOptions o;
    o.config = "stage4-8";
    o.dataDir = DataDir::default_root() + "/no-such-folder";
    f.new_league(o);
    const FrontView v = settle(f);
    CHECK_FALSE(v.ready);
    CHECK(v.error.find("no league data") != std::string::npos);
}

TEST_CASE("front: the screens' views, Continue a day at a time, game day and Sim the game [slow]")
{
    Front f;
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = 7305;
    f.new_league(o);
    FrontView v = settle(f);
    REQUIRE(v.ready);
    CHECK_FALSE(v.screens); // nothing to show before the pick
    f.choose_team(v.teams[0].id);
    v = settle(f);
    REQUIRE(v.chosen);
    REQUIRE(v.screens);
    CHECK(v.shell.teamId == v.teams[0].id);
    CHECK(v.home.practice.size() == 7);
    CHECK(v.team.top.section == "Team");
    CHECK(v.league.top.section == "League");
    CHECK(v.business.sample);

    // a day at a time to Continue's stop: each step moves the calendar one day, the last lands on the stop
    std::string day = v.shell.dateLine;
    int steps = 0;
    v.stepAtStop = false;
    while (!v.stepAtStop && steps < 400) {
        f.step_day();
        v = settle(f);
        REQUIRE(v.error.empty());
        ++steps;
        CHECK(v.shell.dateLine != day); // a step always moves a day (the start stop is behind us)
        day = v.shell.dateLine;
        REQUIRE_FALSE(v.lastSim.empty());
        CHECK(v.lastSim.front().rfind(std::to_string(steps) + (steps == 1 ? " day: " : " days: "), 0) == 0);
    }
    CHECK(v.stepAtStop);
    CHECK(steps < 400);
    CHECK(v.shell.stopKind != "None");
    CHECK(!v.shell.stopScreen.screen.empty());

    // Go to game day, then Sim the game: the week's game is played
    int guard = 0;
    while (v.home.game.hasGame && !v.home.game.gameDay && guard++ < 30) { // (it stops at each staff pop-up on the way: their fix once)
        f.go_to_game_day();
        v = settle(f);
        REQUIRE(v.error.empty());
        v = take_staff_48(f, v);
    }
    v = take_staff_48(f, v);
    REQUIRE(v.home.game.hasGame);
    CHECK(v.home.game.gameDay);
    CHECK(v.canPlay);
    const int week = v.home.game.week;
    f.sim_game();
    v = settle(f);
    CHECK(v.error.empty());
    CHECK(v.lastGame.rfind("Week " + std::to_string(week) + ":", 0) == 0);
    CHECK(v.home.game.week != week);
}

TEST_CASE("front: save and load - the save lists, the Saves page loads it, the league comes back where it was")
{
    namespace fs = std::filesystem;
    const fs::path dir = fs::temp_directory_path() / "fmgmt_front_saves_test";
    std::error_code ec;
    fs::remove_all(dir, ec);
    std::string date, team;
    {
        Front f;
        f.set_saves_dir(dir.generic_string());
        FrontOptions o;
        o.config = "stage4-8";
        o.seed = 7311;
        f.new_league(o);
        FrontView v = settle(f);
        REQUIRE(v.ready);
        CHECK(v.saves.empty());
        f.save("too soon"); // no team yet: refused
        v = settle(f);
        CHECK_FALSE(v.error.empty());
        f.choose_team(v.teams[1].id);
        settle(f);
        f.advance();
        v = settle(f);
        REQUIRE(v.error.empty());
        // the Saves page: Save as <team date>
        f.open_page("Home", "Saves");
        v = settle(f);
        REQUIRE(v.page.screen == "Saves");
        std::string saveAct;
        for (const auto& b : v.page.blocks)
            for (const auto& x : b.buttons)
                if (x.action.rfind("save\t", 0) == 0) saveAct = x.action;
        REQUIRE(!saveAct.empty());
        f.page_act(saveAct);
        v = settle(f);
        CHECK(v.error.empty());
        CHECK(v.pageNote.rfind("Saved: ", 0) == 0);
        // M1: yours and the autosave Continue left at the stop
        REQUIRE(v.saves.size() == 2);
        const ui::SaveRow& mine = v.saves[0].name.rfind("Autosave", 0) == 0 ? v.saves[1] : v.saves[0];
        CHECK(mine.name.rfind("Autosave", 0) != 0);
        CHECK(mine.ok);
        CHECK(mine.team == v.teamName);
        CHECK(!mine.teamId.empty());
        CHECK(mine.summary.find(" in the ") != std::string::npos); // "Preseason · 0-0, 1st in the Capital"
        date = v.date;
        team = v.teamName;
    }
    Front f;
    f.set_saves_dir(dir.generic_string());
    FrontView v = settle(f);
    CHECK_FALSE(v.ready);
    REQUIRE(v.saves.size() == 2); // the start screen's load list: yours and the autosave
    f.load_game(v.saves[0].name.rfind("Autosave", 0) == 0 ? v.saves[1].path : v.saves[0].path);
    v = settle(f);
    CHECK(v.error.empty());
    CHECK(v.ready);
    CHECK(v.chosen);
    CHECK(v.screens);
    CHECK(v.loads == 1);
    CHECK(v.date == date);
    CHECK(v.teamName == team);
    f.load_game((dir / "missing.json").generic_string());
    v = settle(f);
    CHECK(v.error.find("Load failed") != std::string::npos);
    CHECK(v.teamName == team); // the league on screen stays
    fs::remove_all(dir, ec);
}

TEST_CASE("front: closing while a save loads returns soon")
{
    namespace fs = std::filesystem;
    const fs::path dir = fs::temp_directory_path() / "fmgmt_front_quitload_test";
    std::error_code ec;
    fs::remove_all(dir, ec);
    {
        Front f;
        f.set_saves_dir(dir.generic_string());
        FrontOptions o;
        o.config = "stage4-8";
        o.seed = 7317;
        f.new_league(o);
        FrontView v = settle(f);
        REQUIRE(v.ready);
        f.choose_team(v.teams[0].id);
        settle(f);
        for (int i = 0; i < 6; ++i) {
            f.advance();
            settle(f);
        }
        f.save("Long");
        v = settle(f);
        // and the autosaves: three slots in rotation (Rob 2026-12-12), six stops filled all three
        int autos = 0;
        for (const auto& r : v.saves) autos += r.name.rfind("Autosave", 0) == 0;
        CHECK(autos == 3);
        REQUIRE(v.saves.size() == 4);
    }
    std::string path;
    {
        Front f;
        f.set_saves_dir(dir.generic_string());
        for (const auto& r : settle(f).saves)
            if (r.name == "Long") path = r.path;
        REQUIRE(!path.empty());
    }
    const auto t0 = std::chrono::steady_clock::now();
    double closed = 0;
    {
        std::optional<Front> f;
        f.emplace();
        f->load_game(path);
        std::this_thread::sleep_for(std::chrono::milliseconds(300)); // (M1: a whole-World load may be done by now)
        const auto c0 = std::chrono::steady_clock::now();
        f.reset(); // the game closing
        closed = std::chrono::duration<double>(std::chrono::steady_clock::now() - c0).count();
    }
    MESSAGE("closing mid-load took " << closed << " s; a full load " << std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
    CHECK(closed < 2.0);
    fs::remove_all(dir, ec);
}

TEST_CASE("front: the leagues to start, every team's detail, read without building a league")
{
    std::string err;
    const auto ls = league_choices("", err);
    CHECK(err.empty());
    REQUIRE(ls.size() >= 2);
    CHECK(ls[0].id == "default-32");  // biggest first
    CHECK(ls[0].teams.size() == 32);
    CHECK(ls[0].divisions == 8);
    CHECK(ls[0].divisionNames.size() == 8);
    CHECK(ls[0].games == 16);
    CHECK(ls[0].playoffTeams == 12);
    CHECK(ls[0].deadlineWeek == 8);
    CHECK(ls[0].reach == "North America and Europe");
    const FrontLeagueChoice* small = nullptr;
    for (const auto& l : ls)
        if (l.id == "stage4-8") small = &l;
    REQUIRE(small);
    CHECK(small->teams.size() == 8);
    CHECK(small->games == 14);
    CHECK(small->playoffTeams == 4);
    CHECK(small->deadlineWeek == 7);
    for (const auto& t : ls[0].teams) {
        CAPTURE(t.id);
        CHECK(!t.name.empty());
        CHECK(t.primary.size() == 7);
        CHECK(!t.stadium.empty());
        CHECK(t.capacity > 0);
        CHECK(t.founded > 1800);
        CHECK(!t.rival.empty());
        CHECK(!t.division.empty());
    }
    std::string bad;
    CHECK(league_choices("Z:/no/such/folder", bad).empty());
    CHECK(!bad.empty());
}

TEST_CASE("M2 watch: your game through the sim, played back - the scoreboard, drives, play-by-play and the booth agree with the box score [slow]")
{
    Front f;
    FrontOptions o;
    o.config = "stage4-8";
    o.seed = 7333;
    f.new_league(o);
    FrontView v = settle(f);
    REQUIRE(v.ready);
    f.choose_team(v.teams[0].id);
    v = settle(f);
    int guard = 0;
    while (v.lastGame.empty() && v.replayId == 0 && guard++ < 80) {
        if (v.home.game.hasGame && v.home.game.week >= 1) {
            f.watch_game();
            v = settle(f);
            for (int k = 0; k < 30 && !v.error.empty(); ++k) { // held on the way (a pop-up, the game day's holds): answer, again
                v = take_staff_48(f, v);
                f.watch_game();
                v = settle(f);
            }
            REQUIRE_MESSAGE(v.error.empty(), v.error);
            break;
        }
        f.advance();
        v = settle(f);
    }
    REQUIRE(v.replayId == 1);
    REQUIRE(v.replay);
    const GameReplay& r = *v.replay;
    MESSAGE(r.title << ": " << r.abbr[1] << " " << r.final[1] << " at " << r.abbr[0] << " " << r.final[0] << ", " << r.plays.size() << " plays, "
                    << r.drives.size() << " drives, " << r.lines.size() << " booth lines; last game: " << v.lastGame);
    CHECK(r.plays.size() > 100);
    CHECK(r.drives.size() >= 16);
    CHECK(r.lines.size() > 100);
    CHECK(r.plays.back().score == r.final);
    CHECK(v.lastGame.find(std::to_string(r.final[0])) != std::string::npos);
    CHECK(v.lastGame.find(std::to_string(r.final[1])) != std::string::npos);
    // scores only go up, and only on a scoring play
    for (size_t i = 1; i < r.plays.size(); ++i) {
        CHECK(r.plays[i].score[0] >= r.plays[i - 1].score[0]);
        CHECK(r.plays[i].score[1] >= r.plays[i - 1].score[1]);
        CHECK((r.plays[i].score != r.plays[i - 1].score) == r.plays[i].scoring);
    }
    int tds = 0;
    for (const auto& d : r.drives) {
        CHECK(!d.result.empty());
        CHECK(d.lastPlay >= d.firstPlay);
        tds += d.result == "Touchdown";
    }
    // the scoring summary at the final: its points add up to the final score, in order, each with its words
    std::array<int, 2> summed{};
    int lastPlay = -1;
    for (const auto& sc : scoring_summary(r)) {
        CHECK(sc.points > 0);
        CHECK(sc.play > lastPlay - 1);
        CHECK(!sc.text.empty());
        lastPlay = sc.play;
        summed[static_cast<std::size_t>(sc.team)] += sc.points;
        CHECK(sc.score == summed);
    }
    CHECK(summed == r.final);
    MESSAGE("scoring summary: " << scoring_summary(r).size() << " scores");
    // every play has words; booth lines point at real plays
    for (const auto& p : r.plays) CHECK(!p.text.empty());
    for (const auto& l : r.lines) CHECK(l.play < int(r.plays.size()));
    // a sample, for reading
    if (const char* out = std::getenv("FMGMT_REPLAY_DUMP")) {
        std::ofstream f2(out);
        for (const auto& d : r.drives)
            f2 << "DRIVE " << r.abbr[size_t(d.team)] << " Q" << d.quarter << " from " << d.start << ": " << d.plays << " plays, " << d.yards << " yds, "
               << d.seconds / 60 << ":" << d.seconds % 60 << " - " << d.result << "\n";
        for (size_t i = 0; i < r.plays.size(); ++i) {
            const auto& p = r.plays[i];
            f2 << "Q" << p.quarter << " " << int(p.clock) / 60 << ":" << int(p.clock) % 60 << " [" << p.score[1] << "-" << p.score[0] << "] " << p.situation << " | " << p.text << "\n";
            for (int k = p.boothFirst; k < p.boothEnd; ++k) f2 << "      " << r.lines[size_t(k)].who << ": " << r.lines[size_t(k)].text << "\n";
        }
    }
    (void)tds;
}
