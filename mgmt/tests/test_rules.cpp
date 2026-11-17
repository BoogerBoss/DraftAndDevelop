#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/rules.h"

using namespace fmgmt;

TEST_CASE("rules: both presets load and validate")
{
    DataDir dir;
    const auto presets = rule_presets(dir);
    CHECK(std::find(presets.begin(), presets.end(), "classic-pro") != presets.end());
    CHECK(std::find(presets.begin(), presets.end(), "modern-pro") != presets.end());
    for (const auto& id : presets) {
        const Rules r = load_rules(dir, id);
        CHECK(r.id == id);
        CHECK(!r.name.empty());
    }
}

TEST_CASE("rules: classic pro holds the agreed league defaults")
{
    const Rules r = load_rules(DataDir(), "classic-pro");
    CHECK(r.leagueAndCap.seasonGames == 16);
    CHECK(r.leagueAndCap.playoffTeams == 12);
    CHECK(r.leagueAndCap.playoffByes == 2);
    CHECK(r.leagueAndCap.preseasonGames == 4);
    CHECK(r.leagueAndCap.tradeDeadlineWeek == 8);
    CHECK(r.roster.rosterSize == 53);
    CHECK(r.downsAndField.downs == 4);
    CHECK(r.downsAndField.hashMarkWidthFeet == doctest::Approx(18.5));
    CHECK(r.downsAndField.spotOfFoul == "pro");
    CHECK(r.catchAndPassing.feetInBounds == 2);
    CHECK(r.catchAndPassing.downByContactRequired);
    CHECK(r.kicking.kickoffStyle == KickoffStyle::Classic);
    CHECK(r.kicking.kickoffTouchbackYardLine == 25);
    REQUIRE(r.penalty("facemask") != nullptr);
    CHECK(r.penalty("facemask")->yards == 15);
    CHECK_FALSE(r.penalty("hip_drop_tackle")->enabled);
    CHECK(r.sliders.gameplay.size() >= 8);
}

TEST_CASE("rules: modern pro extends classic and changes only what it lists")
{
    DataDir dir;
    const Rules c = load_rules(dir, "classic-pro");
    const Rules m = load_rules(dir, "modern-pro");
    CHECK(m.kicking.kickoffStyle == KickoffStyle::Modern);
    CHECK(m.kicking.kickoffTouchbackYardLine == 35);
    CHECK(m.overtime.regularSeasonFormat == OvertimeFormat::BothPossess);
    CHECK(m.penalty("hip_drop_tackle")->enabled);
    CHECK(m.penalty("hip_drop_tackle")->yards == 15); // inherited inside the overridden penalty
    CHECK(m.timing.quarterMinutes == c.timing.quarterMinutes);
    const auto diff = rules_diff(c, m);
    CHECK(diff.size() >= 8);
    CHECK(diff.size() <= 14);
}

TEST_CASE("rules: overrides apply on top of a preset")
{
    const Json over = Json::parse(R"({"leagueAndCap": {"seasonGames": 14, "playoffTeams": 4, "playoffByes": 0}})");
    const Rules r = load_rules(DataDir(), "classic-pro", over);
    CHECK(r.leagueAndCap.seasonGames == 14);
    CHECK(r.leagueAndCap.playoffTeams == 4);
    CHECK(r.leagueAndCap.playoffByes == 0);
}

TEST_CASE("rules: validation lists every bad value, unknown key and bad option")
{
    DataDir dir;
    Json j = dir.load_with_extends("rules/classic-pro.json");
    j["timing"]["quarterMinutes"] = 0;
    j["downsAndField"]["downs"] = 9;
    j["overtime"]["playoffFormat"] = "penalty_kicks";
    j["kicking"]["kickoffYardLne"] = 30; // typo
    j["roster"]["gameDayActives"] = 60;
    try {
        parse_rules(j, "broken");
        FAIL("expected a DataError");
    } catch (const DataError& e) {
        const std::string msg = e.what();
        CHECK(msg.find("quarterMinutes") != std::string::npos);
        CHECK(msg.find("downs") != std::string::npos);
        CHECK(msg.find("penalty_kicks") != std::string::npos);
        CHECK(msg.find("kickoffYardLne: unknown setting") != std::string::npos);
        CHECK(msg.find("gameDayActives") != std::string::npos);
    }
}
