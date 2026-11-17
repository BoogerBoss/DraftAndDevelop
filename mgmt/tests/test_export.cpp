#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/export.h"

using namespace fmgmt;

namespace {

ReportOptions quick(const std::string& config, std::uint64_t seed)
{
    ReportOptions o;
    o.config = config;
    o.seed = seed;
    o.fogTeams = 2;
    o.soakSeasons = 3;
    return o;
}

std::uint64_t files_hash(const std::map<std::string, OJson>& files)
{
    std::uint64_t h = Rng::hash("export");
    for (const auto& [name, doc] : files) {
        h = Rng::hash(name, h);
        h = Rng::hash(dump_json(doc), h);
    }
    return h;
}

const LeagueReport& report32()
{
    static const LeagueReport r = build_league_report(DataDir(), quick("default-32", 2027));
    return r;
}

} // namespace

TEST_CASE("export: same seed gives byte-identical JSON; another seed differs")
{
    const auto a = export_json(report32());
    const auto b = export_json(build_league_report(DataDir(), quick("default-32", 2027)));
    const auto c = export_json(build_league_report(DataDir(), quick("default-32", 2028)));
    CHECK(files_hash(a) == files_hash(b));
    CHECK(files_hash(a) != files_hash(c));
}

TEST_CASE("export: exporting never changes the true model")
{
    const LeagueReport& r = report32();
    const auto before = truth_hash(r.state.players);
    export_json(r);
    export_json(r);
    CHECK(truth_hash(r.state.players) == before);
}

TEST_CASE("export: every file has its meta, required keys and valid references")
{
    const auto files = export_json(report32());
    for (const char* f : {"league.json", "schedule.json", "season.json", "players.json", "boards.json", "development.json", "staff.json"}) REQUIRE(files.count(f));
    int knowledge = 0;
    for (const auto& [name, doc] : files) {
        REQUIRE(doc.contains("meta"));
        CHECK(doc["meta"]["schemaVersion"] == kSchemaVersion);
        CHECK(doc["meta"]["sample"] == false);
        CHECK(doc["meta"]["seed"] == 2027);
        CHECK(doc["meta"]["config"] == "default-32");
        knowledge += name.rfind("knowledge/", 0) == 0;
    }
    CHECK(knowledge == 32);

    std::set<std::string> teams, players, staff, games, cities;
    for (const auto& t : files.at("league.json")["teams"]) teams.insert(t["id"].get<std::string>());
    for (const auto& c : files.at("league.json")["cities"]) cities.insert(c["id"].get<std::string>());
    for (const auto& p : files.at("players.json")["players"]) players.insert(p["id"].get<std::string>());
    for (const auto& s : files.at("staff.json")["staff"]) staff.insert(s["id"].get<std::string>());
    for (const auto& g : files.at("schedule.json")["games"]) games.insert(g["id"].get<std::string>());
    CHECK(teams.size() == 32);
    for (const auto& t : files.at("league.json")["teams"]) {
        CHECK(teams.count(t["rivalId"].get<std::string>()));
        CHECK(cities.count(t["cityId"].get<std::string>()));
    }
    for (const auto& r : files.at("season.json")["results"]) CHECK(games.count(r["gameId"].get<std::string>()));
    CHECK(teams.count(files.at("season.json")["playoffs"]["champion"].get<std::string>()));
    for (const auto& p : files.at("players.json")["players"])
        if (!p["teamId"].is_null()) CHECK(teams.count(p["teamId"].get<std::string>()));
    for (const auto& a : files.at("staff.json")["assignments"]) {
        CHECK(staff.count(a["scoutId"].get<std::string>()));
        CHECK(players.count(a["playerId"].get<std::string>()));
    }
    for (const auto& b : files.at("boards.json")["consensus"]) CHECK(players.count(b["playerId"].get<std::string>()));
    // fog files: known ids, no truth fields, verdicts only from 25 %
    static const std::set<std::string> truth = {"ratings", "hidden", "tendencies", "personality", "overall", "potential", "prospectType", "developmentArchetype", "ages", "bias"};
    for (const auto& [name, doc] : files) {
        if (name.rfind("knowledge/", 0) != 0) continue;
        for (const auto& e : doc["players"]) {
            CHECK(players.count(e["playerId"].get<std::string>()));
            if (!e["scoutId"].is_null()) CHECK(staff.count(e["scoutId"].get<std::string>()));
            for (auto it = e.begin(); it != e.end(); ++it) CHECK_FALSE(truth.count(it.key()));
            if (e["pctScouted"].get<int>() < 25) CHECK(e["verdict"].is_null());
        }
    }
    // the letter scale travels with the data
    CHECK(files.at("players.json")["letterScale"].size() == 13);
}

TEST_CASE("export: the 8-team league exports through the same code")
{
    const auto files = export_json(build_league_report(DataDir(), quick("stage4-8", 9)));
    CHECK(files.at("league.json")["teams"].size() == 8);
    CHECK(files.at("schedule.json")["weeks"] == 14);
    CHECK(files.at("schedule.json")["byes"].empty());
}
