#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "footballmgmt/data.h"
#include "footballmgmt/rules.h"
#include "footballmgmt/save_fwd.h"

namespace fmgmt {

// League structure (design Topic 1): cities, teams, stadiums, alignment, travel tiers. Loaded from
// data/league/ for one configuration (data/league/configs/<id>.json). The 8-team stage-4 league is
// just another configuration of the same code.

struct City {
    std::string id, name, country, region; // region: north_america | europe
    double lat = 0, lon = 0;
    int utcOffset = 0;
    int altitudeM = 0;
    std::string climate;
    bool cold = false;
    int decemberHighC = 10;
    std::string market;  // L | M | S (design)
    int marketIndex = 3; // 1 small - 5 huge
    std::string tax;     // none | low | medium | high | very_high (#45 A8)
};

struct Stadium {
    std::string name, naming, roof, surface;
    int capacity = 0;
};

// #23 (group 10 M6): a team is a slot (the franchise: id, city, founding year, rival, character line `identity`, the
// stadium's build) wearing an identity (name, fullName, colours, logo, the stadium's local name, the logo concept).
// The team id is the slot id. A save's identities by season are World::brand (brand.h).
struct Team {
    std::string id, cityId, city, name, fullName, primary, secondary, logoConcept, identity, rivalId;
    std::string logo; // a mark from data/league/logos.json
    int founded = 0;
    Stadium stadium;
    std::string conferenceId, divisionId; // from the configuration
    bool rivalFromData = true;            // false when the data rival is not in this league (a division mate stands in)
};

struct Division {
    std::string id, name, conferenceId;
    std::vector<std::string> teams; // in data order
};

struct Conference {
    std::string id, name;
    std::vector<std::string> divisions; // division ids in data order
};

struct TravelTier {
    std::string id, name;
    std::optional<int> maxKm; // empty = no upper limit
    double homeEdgePoints = 0;
};

struct ScheduleSettings {
    Json formula;                // the rotation formula (parts + requirements)
    int byesPerTeam = 1;
    int byeWindowFirst = 1, byeWindowLast = 17;
    int maxByesPerWeek = 6;
    // #132: division games open and close the season (weeks 1..open and the last `close` weeks)
    int divisionOpenWeeks = 2, divisionCloseWeeks = 2;
    // #132 Q7 road blocks (replace the old no-back-to-back-transatlantic rule): see data/league/schedule.json
    int northAmericaTrip = 2, europeSwingMin = 2, europeSwingMax = 3, maxTripGames = 3;
    bool byeAfterTrip = true;   // a team on a road block takes its bye right after the trip when it can
    Json slots, flex, fairness; // #132 Q2 slots, Q4 flex, Q5 fairness (the data blocks, read where used)
    int maxConsecutiveAway = 3;
    bool avoidBackToBackRematch = true;
    int searchIterations = 400000;
    int searchRestarts = 20;
};

struct League {
    // identity
    std::string name, shortName, championship, championshipSite;
    std::vector<std::string> playoffRoundNames; // counted back from the conference final
    int founded = 1946;
    int firstSeason = 2027;
    // configuration
    std::string configId, configName, configDescription;
    Rules rules;
    ScheduleSettings schedule;
    std::vector<City> cities;            // only the cities of this league's teams, in team order
    std::vector<Team> teams;             // in alignment order (conference, division, team)
    std::vector<Conference> conferences;
    std::vector<Division> divisions;     // in alignment order
    std::vector<TravelTier> travelTiers;
    double baseHomeEdgePoints = 1.0;

    int team_count() const { return static_cast<int>(teams.size()); }
    int team_index(const std::string& id) const;  // -1 if unknown
    const Team& team(const std::string& id) const;
    const City& city(const std::string& id) const;
    const City& city_of(const std::string& teamId) const { return city(team(teamId).cityId); }
    const Division& division(const std::string& id) const;
    const Conference& conference(const std::string& id) const;
    bool same_division(const std::string& a, const std::string& b) const { return team(a).divisionId == team(b).divisionId; }
    bool same_conference(const std::string& a, const std::string& b) const { return team(a).conferenceId == team(b).conferenceId; }

    // Great-circle distance between two teams' cities, km.
    double distance_km(const std::string& teamA, const std::string& teamB) const;
    // Travel tier for a one-way trip of `km`.
    const TravelTier& tier_for(double km) const;
    // True when a trip between the two teams' cities crosses the Atlantic (regions differ and one is Europe).
    bool transatlantic(const std::string& teamA, const std::string& teamB) const;
    // Playoff seeds per conference, from the rules.
    int seeds_per_conference() const { return rules.leagueAndCap.playoffTeams / static_cast<int>(conferences.size()); }
    // #104 relocation: a city joins the league's list (no-op when it is there already); then a team's cityId may name it.
    void add_city(const City& c);

private:
    friend League load_league_config(const DataDir& dir, const Json& cfg);
    template <class, class> friend struct saveio::Io; // M1 saves write the indexes too
    std::map<std::string, int> teamIndex_, cityIndex_, divisionIndex_, conferenceIndex_;
};

// Loads and validates a league configuration (cities, teams, alignment, rules preset + overrides,
// travel tiers, schedule settings). Throws DataError listing every problem.
League load_league(const DataDir& dir, const std::string& configId);
// Same, from a configuration given as JSON (the shape of data/league/configs/*.json). Used by tests and
// later by the new-league setup screen.
League load_league_config(const DataDir& dir, const Json& cfg);

// Ids of every configuration in data/league/configs/, sorted.
std::vector<std::string> league_configs(const DataDir& dir);

double haversine_km(double lat1, double lon1, double lat2, double lon2);

} // namespace fmgmt
