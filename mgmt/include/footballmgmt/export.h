#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/scouting.h"
#include "footballmgmt/season.h"
#include "footballmgmt/soak.h"

namespace fmgmt {

// The report JSON export (viewer contract, docs/reports/json/SCHEMA.md, schema version 1). The export
// is the only place truth and fog sit side by side: players.json / staff.json hold the truth,
// knowledge/<team>.json only what that team believes.

constexpr int kSchemaVersion = 2; // 2: compact preferences + preferenceDefs (MG15)

// Everything one report run produces, in one place (built by build_league_report).
struct LeagueReport {
    // definitions
    PlayerDefs playerDefs;
    GeneratorData gen;
    DevSettings dev;
    FogSettings fog;
    StaffDefs staffDefs;
    // the league and its season
    LeagueState state;
    SeasonResult season;
    std::vector<GuardrailCheck> classChecks;
    // scouting
    std::vector<BoardEntry> publicBoard;
    std::vector<ScoutAssignment> assignments;
    std::vector<TeamKnowledge> knowledge; // every team, league order
    std::vector<std::string> fullFogTeams;
    // development soak
    SoakResult soak;
    std::string phase = "Season end";
};

struct ReportOptions {
    std::string config = "default-32";
    std::uint64_t seed = 2027;
    int fogTeams = 3;       // teams with full per-rating fog (the rest: summary only)
    int soakSeasons = 10;
};

// One seed -> the whole league, its first season, scouting and the development soak.
LeagueReport build_league_report(const DataDir& dir, const ReportOptions& opt);

// The JSON files (relative path -> document), in a fixed order.
std::map<std::string, OJson> export_json(const LeagueReport& r);
// Compact, deterministic text for a document (UTF-8; floats as shortest round-trip).
std::string dump_json(const OJson& doc);
// Writes every file under `dir` (creates folders). Returns the total size in bytes.
std::size_t write_json_files(const std::string& dir, const std::map<std::string, OJson>& files);

} // namespace fmgmt
