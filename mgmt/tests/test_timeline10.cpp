// Group 10 M1: the league timeline, rules by season, the rules handed to the game engine, and save versions.
#include <doctest/doctest.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/rules.h"
#include "footballmgmt/schedule.h"
#include "footballmgmt/sim_bridge.h"

using namespace fmgmt;

namespace {

void same_as_engine(const fsim::Rules& a)
{
    const fsim::Rules d;
    CHECK(a.quarter_seconds == d.quarter_seconds);
    CHECK(a.two_minute_warning == d.two_minute_warning);
    CHECK(a.timeouts_per_half == d.timeouts_per_half);
    CHECK(a.overtime_seconds == d.overtime_seconds);
    CHECK(a.playoff_overtime_seconds == d.playoff_overtime_seconds);
    CHECK(a.first_down_yards == d.first_down_yards);
    CHECK(a.punt_touchback == d.punt_touchback);
    CHECK(a.touchdown_points == d.touchdown_points);
    CHECK(a.field_goal_points == d.field_goal_points);
    CHECK(a.safety_points == d.safety_points);
    CHECK(a.extra_point_points == d.extra_point_points);
    CHECK(a.two_point_points == d.two_point_points);
    CHECK(a.two_point_from == d.two_point_from);
    CHECK(a.false_start_yards == d.false_start_yards);
    CHECK(a.offside_yards == d.offside_yards);
    CHECK(a.holding_yards == d.holding_yards);
    CHECK(a.defensive_holding_yards == d.defensive_holding_yards);
    CHECK(a.opi_yards == d.opi_yards);
}

std::uint64_t play(const SimMatch& m)
{
    fsim::Game game(m.setup);
    SimGameTracker t(game);
    sim_rest_of_game(game, t);
    return finish_sim_match(m, game, t).hash;
}

std::string temp_file(const char* name) { return (std::filesystem::temp_directory_path() / name).string(); }

} // namespace

TEST_CASE("timeline10: the shipped presets hand the engine exactly its own defaults (today's games don't change)")
{
    same_as_engine(sim_rules(load_rules(DataDir(), "classic-pro")));
    same_as_engine(sim_rules(load_rules(DataDir(), "modern-pro")));

    Franchise f(DataDir(), {"stage4-8", 7101});
    World& w = f.w();
    build_all_depth_charts(w);
    const std::string a = w.L.teams[0].id, b = w.L.teams[1].id;
    const GameRequest g{"T", w.year.season, 1, a, b, false, false, true, 42};
    const SimMatch m = prepare_sim_match(w, g, true);
    SimMatch d = m;
    d.setup.rules = fsim::Rules{};
    CHECK(play(m) == play(d)); // the same game, snap for snap
}

TEST_CASE("timeline10: a changed rule reaches the engine; the engine-read list is what can be voted")
{
    Rules r = load_rules(DataDir(), "classic-pro", Json{{"scoring", {{"touchdown", 7}, {"twoPointYardLine", 3}}},
                                                        {"timing", {{"timeoutsPerHalf", 2}}},
                                                        {"penalties", {{"offensive_holding", {{"yards", 15}}}}}});
    const fsim::Rules s = sim_rules(r);
    CHECK(s.touchdown_points == 7);
    CHECK(s.two_point_from == fsim::Scalar(3));
    CHECK(s.timeouts_per_half == 2);
    CHECK(s.holding_yards == 15);
    CHECK(rule_votable("scoring.touchdown"));
    CHECK(rule_votable("leagueAndCap.seasonGames"));
    CHECK_FALSE(rule_votable("timing.playClockSeconds")); // the engine has no play clock
    CHECK_FALSE(rule_votable("kicking.kickoffTouchbackYardLine"));
    CHECK_FALSE(rule_votable("leagueAndCap.capAmount")); // never voted
    // every listed key is a real setting
    const Json raw = load_rules(DataDir(), "classic-pro").raw;
    for (const auto& e : engine_rules()) {
        const Json* at = &raw;
        std::string k = e.key;
        for (std::size_t dot; (dot = k.find('.')) != std::string::npos; k = k.substr(dot + 1)) {
            REQUIRE_MESSAGE(at->contains(k.substr(0, dot)), e.key);
            at = &at->at(k.substr(0, dot));
        }
        CHECK_MESSAGE(at->contains(k), e.key);
    }
}

TEST_CASE("timeline10: Modern pro plays 17 games; a league's schedule follows its season's games")
{
    CHECK(load_rules(DataDir(), "classic-pro").leagueAndCap.seasonGames == 16);
    CHECK(load_rules(DataDir(), "modern-pro").leagueAndCap.seasonGames == 17);
}

TEST_CASE("timeline10: a rule change waits for its season, then takes effect at the new league year and the schedule follows")
{
    Franchise f(DataDir(), {"stage4-8", 7102});
    World& w = f.w();
    const int s = w.year.season;
    const int G = w.rules.leagueAndCap.seasonGames; // the 8-team league's season
    REQUIRE(G != 17);
    // refused: this season, an unknown setting, too many games
    CHECK_FALSE(schedule_rule_change(w, s, Json{{"scoring", {{"touchdown", 7}}}}, "").empty());
    CHECK_FALSE(schedule_rule_change(w, s + 1, Json{{"scoring", {{"touchdon", 7}}}}, "").empty());
    CHECK_FALSE(schedule_rule_change(w, s + 1, Json{{"leagueAndCap", {{"seasonGames", 21}}}}, "").empty());
    CHECK(w.rulesPatches.empty());
    // passed for next season
    REQUIRE(schedule_rule_change(w, s + 1, Json{{"leagueAndCap", {{"seasonGames", 17}}}}, "test").empty());
    REQUIRE(schedule_rule_change(w, s + 1, Json{{"scoring", {{"touchdown", 7}}}}, "test").empty()); // merges with the first
    CHECK(w.rules.leagueAndCap.seasonGames == G); // not yet
    CHECK(rules_for_season(w, s).leagueAndCap.seasonGames == G);
    CHECK(rules_for_season(w, s + 1).leagueAndCap.seasonGames == 17);
    CHECK(rules_for_season(w, s + 1).scoring.touchdown == 7);
    CHECK(pending_rule_changes(w).size() == 1);
    CHECK(league_events(w, -1, "rule_change").size() == 2);
    // the new league year: in force
    rules_new_league_year(w, s + 1);
    CHECK(w.rules.leagueAndCap.seasonGames == 17);
    CHECK(w.rules.scoring.touchdown == 7);
    CHECK(sim_rules(w.rules).touchdown_points == 7);
    REQUIRE(w.rulesChanged.count(s + 1));
    CHECK(w.rulesChanged.at(s + 1).size() == 2);
    CHECK(league_events(w, s + 1, "rules_in_force").size() == 1);
    CHECK(rules_for_season(w, s).leagueAndCap.seasonGames == G); // history keeps the old season
    Rng rng(1);
    const Schedule sch = make_schedule(w.L, s + 1, {}, rng);
    std::map<std::string, int> games;
    for (const auto& g : sch.games) {
        ++games[g.home];
        ++games[g.away];
    }
    for (const auto& t : w.L.teams) CHECK(games[t.id] == 17);
    // the export carries it
    const Json v = timeline_view(w);
    CHECK(v.at("rulesChanged").contains(std::to_string(s + 1)));
    CHECK(v.at("engineRules").size() == engine_rules().size());
}

TEST_CASE("timeline10: the calendar's league days are on the timeline in order (annual meeting, December projection, cap day) [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 7103});
    World& w = f.w();
    const int meeting = w.year.day_of("annual_meeting"), dec = w.year.day_of("december_projection"), capDay = w.year.day_of("cap_day");
    CHECK(meeting > w.year.start);
    CHECK(meeting < w.year.day_of("draft"));
    CHECK(dec > w.year.opener);
    CHECK(dec < capDay);
    CHECK(capDay < w.year.day_of("combine"));
    CHECK(capDay < w.year.nextStart);
    f.run_until(capDay + 1);
    CHECK(league_events(w, w.year.season, "annual_meeting").size() == 1);
    CHECK(league_events(w, w.year.season, "cap_projection").size() == 1);
    CHECK(league_events(w, w.year.season, "black_monday").size() == 1);
    const auto cd = league_events(w, w.year.season, "cap_day");
    REQUIRE(cd.size() == 1);
    CHECK(cd[0]->day == capDay);
    CHECK(cd[0]->data.at("cap").get<Money>() > 0);
    // date order
    const auto all = league_events(w, w.year.season);
    for (std::size_t i = 1; i < all.size(); ++i) CHECK(all[i - 1]->day <= all[i]->day);
}

TEST_CASE("timeline10: saves are versioned - a save from a build whose league data differs is refused")
{
    SessionOptions o;
    o.config = "stage4-8";
    o.seed = 7104;
    GameSession s(o);
    s.advance();
    const std::string path = temp_file("fsim_save_v1.json");
    REQUIRE(s.save(path).empty());
    // M1: a whole-World save carries its build's schema (every saved struct's fields); another schema is refused
    std::string err;
    CHECK(GameSession::load(path, err));
    CHECK(err.empty());
    std::string bytes;
    {
        std::ifstream in(path, std::ios::binary);
        std::stringstream ss;
        ss << in.rdbuf();
        bytes = ss.str();
    }
    const auto at = bytes.find(save_schema());
    REQUIRE(at != std::string::npos);
    bytes[at] = bytes[at] == '0' ? '1' : '0';
    {
        std::ofstream out(path, std::ios::binary | std::ios::trunc);
        out << bytes;
    }
    CHECK_FALSE(GameSession::load(path, err));
    CHECK(err.find("another version") != std::string::npos);
    std::remove(path.c_str());
}
