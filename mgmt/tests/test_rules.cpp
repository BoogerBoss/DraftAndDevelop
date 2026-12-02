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
    CHECK(r.sliders.officialErrorRate == doctest::Approx(1.0));
}

TEST_CASE("rules: catch-up items from the pro rules review are in the data with pro defaults")
{
    DataDir dir;
    const Rules c = load_rules(dir, "classic-pro");
    const Rules m = load_rules(dir, "modern-pro");
    // roster numbers (A1, section B)
    CHECK(c.roster.gameDayActives == 48);
    CHECK(c.roster.gameDayActivesWithoutEightOffensiveLinemen == 47);
    CHECK(m.roster.emergencyThirdQuarterback);
    CHECK(c.roster.offseasonRosterSize == 90);
    CHECK(c.roster.practiceSquadSize == 16);
    CHECK(c.roster.practiceSquadVeterans == 6);
    CHECK(c.roster.practiceSquadInternationalSlot == 1);
    CHECK(c.roster.practiceSquadProtected == 4);
    CHECK(c.roster.practiceSquadProtectionScope == "week"); // #12 (Rob 2026-11-21): the pro weekly rule
    CHECK(c.roster.elevationsPerGame == 2);
    CHECK(c.roster.injuredReserveMinGames == 4);
    CHECK(c.roster.injuredReserveReturns == 8);
    CHECK(c.roster.injuredReservePlayoffReturns == 2);
    CHECK(c.roster.injuredReservePracticeWindowDays == 21);
    CHECK(c.roster.accruedSeasonGames == 6);
    CHECK(c.waivers.draftOrderThroughWeek == 3);
    CHECK(c.waivers.claimPeriodHours == 24);
    // cap (A4, A5, A6)
    CHECK(c.leagueAndCap.offseasonCapRule == OffseasonCapRule::Top51);
    CHECK(c.leagueAndCap.top51Count == 51);
    CHECK_FALSE(c.leagueAndCap.offseasonOverCapWindow);
    CHECK(c.leagueAndCap.capAmount == 325000000);
    CHECK(c.leagueAndCap.capFloorPercent == doctest::Approx(90.0));
    CHECK(c.leagueAndCap.capGrowthModel == "revenue"); // #17 (the league-wide 95 % line is gone)
    CHECK(c.leagueAndCap.maxContractYears == 0);
    CHECK(c.leagueAndCap.tradeFutureDrafts == 3); // A3
    CHECK(c.leagueAndCap.playoffReseed);
    // challenges (A8)
    CHECK(m.replay.extraChallengeAfterSuccesses == 1);
    CHECK(m.replay.maxChallenges == 3);
    CHECK(m.replay.lostChallengeCostsTimeout);
    // 2026 rulebook additions (4b)
    CHECK(c.penalty("tripping")->yards == 15);
    CHECK(c.group("kickDetail")["fairCatchOnKickoffs"].get<bool>());
    CHECK(c.group("kickDetail")["touchbacks"]["inAirOrGoalpost"] == 35);
    CHECK(c.group("kickDetail")["touchbacks"]["shortOrOutOfBoundsYardsFromKickSpot"] == 25);
    CHECK(c.group("overtimeDetail")["regularSeasonHardCap"].get<bool>());
    CHECK(c.group("clock")["runoffFromTwoMinuteWarning"].get<bool>());
    CHECK(c.group("clock")["injuryAfterTwoMinuteWarning"]["chargesOwnTimeoutFirst"].get<bool>());
    CHECK(c.group("passingDetail")["ineligibleDownfieldYards"] == 1);
    CHECK(c.roster.jerseyRanges.at("QB").front() == std::pair<int, int>{0, 19});
    CHECK(c.penalties.size() >= 55);
    // sliders (X2): the official error rate can only be lowered
    Json up = Json::parse(R"({"sliders": {"officialErrorRate": 1.5}})");
    CHECK_THROWS_AS(load_rules(dir, "classic-pro", up), DataError);
    Json down = Json::parse(R"({"sliders": {"officialErrorRate": 0.4, "injuryRate": 1.5}})");
    CHECK(load_rules(dir, "classic-pro", down).sliders.officialErrorRate == doctest::Approx(0.4));
}

TEST_CASE("rules: the penalty catalogue follows the enforcement model")
{
    const Rules r = load_rules(DataDir(), "modern-pro");
    CHECK(check_penalty_model(r).empty());
    int lod = 0;
    for (const auto& p : r.penalties) lod += p.lossOfDown;
    CHECK(lod == 7); // exactly seven loss-of-down fouls
    CHECK(r.penalty("defensive_holding")->autoFirstDown);
    CHECK_FALSE(r.penalty("offside")->autoFirstDown);
    CHECK_FALSE(r.penalty("running_into_the_kicker")->autoFirstDown);
    CHECK(r.penalty("intentional_grounding")->lossOfDown);
    // breaking the model is caught when the rules load
    DataDir dir;
    Json j = dir.load_with_extends("rules/classic-pro.json");
    j["penalties"]["defensive_holding"]["autoFirstDown"] = false;
    j["penalties"]["offensive_holding"]["lossOfDown"] = true;
    try {
        parse_rules(j, "broken", dir.load("rules/schema/settings.json"));
        FAIL("expected a DataError");
    } catch (const DataError& e) {
        const std::string msg = e.what();
        CHECK(msg.find("defensive_holding.autoFirstDown") != std::string::npos);
        CHECK(msg.find("offensive_holding.lossOfDown") != std::string::npos);
    }
}

TEST_CASE("rules: sim-only groups are checked against the data schema")
{
    DataDir dir;
    Json j = dir.load_with_extends("rules/classic-pro.json");
    j["clock"]["fieldGoalMaxSeconds"] = 99;
    j["kickDetail"]["onside"]["allowedWhen"] = "whenever";
    j["overtimeDetail"]["timeoutz"] = 2;
    j["replayDetail"].erase("standard");
    try {
        parse_rules(j, "broken", dir.load("rules/schema/settings.json"));
        FAIL("expected a DataError");
    } catch (const DataError& e) {
        const std::string msg = e.what();
        CHECK(msg.find("clock.fieldGoalMaxSeconds") != std::string::npos);
        CHECK(msg.find("whenever") != std::string::npos);
        CHECK(msg.find("overtimeDetail.timeoutz: unknown setting") != std::string::npos);
        CHECK(msg.find("replayDetail.standard: missing") != std::string::npos);
    }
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
    CHECK(diff.size() <= 18);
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
