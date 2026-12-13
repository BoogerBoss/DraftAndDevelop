#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "footballmgmt/generator.h"
#include "footballmgmt/league.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

// A whole league in one place: structure, every person, and the season it is in. Built by
// generate_league (one seed -> one league). The fog (what each team believes) is kept apart in
// fog.h / leaguegen's Knowledge, never inside these structs.
struct LeagueState {
    League league;
    std::uint64_t seed = 0;
    int season = 2027;
    std::vector<Player> players;  // rosters, practice squads, free agents, draft prospects (retired ones are removed)
    std::vector<Staff> staff;     // team staff (stage 4-5 roles), when generated
    std::map<std::string, double> teamQuality; // the generator's team talent offset
    int nextPlayerId = 1, nextStaffId = 1;
    int draftClassYear = 0; // when classes are generated ahead (franchise): draft_class() is this year's only
    // #23 (group 10 M6): "Build your own team" at setup - the build (brand.h) and the slot's shipped identity it replaced
    Json build;
    Team builtFrom;

    std::vector<const Player*> team_players(const std::string& teamId, bool includePracticeSquad = true) const;
    std::vector<const Player*> draft_class() const;
    const Player* player(const std::string& id) const;
    Player* player(const std::string& id);
};

struct LeagueGenOptions {
    std::string config = "default-32";
    std::uint64_t seed = 2027;
    // #23 (group 10 M6): Build your own team (brand.h apply_build): {"slot", "city", "name", "primary", "secondary",
    // "logo", "stadiumName", "concept", "history": continue | relaunch, "fresh": bool}; null = none
    Json build = Json();
    // M7 new-league setup (09-ui-flow 7b): the rules preset ("" = the configuration's own) and the league preset
    // ("" = the configuration's season format; classic | modern, settings.h)
    std::string rules, leaguePreset;
};

// Builds a full league: 32 (or 8) teams with 53-man rosters + practice squads, staff, and the draft
// class for the next draft.
LeagueState generate_league(const DataDir& dir, const LeagueGenOptions& opt, const PlayerDefs& defs, const GeneratorData& gen);
// Adds every team's staff (stage 4-5 roles) to a generated league.
void add_staff(LeagueState& st, const StaffDefs& sd, const PlayerDefs& defs, const GeneratorData& gen, const FogSettings& fs);

// Depth chart: per position group, the team's players best first (by overall).
std::map<std::string, std::vector<const Player*>> depth_chart(const LeagueState& st, const std::string& teamId);
// Share of snaps (0-1) each player of a team gets this season, from the depth chart.
std::map<std::string, double> snap_shares(const LeagueState& st, const GeneratorData& gen, const std::string& teamId);
// Team strength for placeholder results: mean overall of the starters minus 75.
std::map<std::string, double> team_strength(const LeagueState& st, const GeneratorData& gen);

} // namespace fmgmt
