#include "footballmgmt/league.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <regex>
#include <set>

namespace fmgmt {

double haversine_km(double lat1, double lon1, double lat2, double lon2)
{
    constexpr double kRad = 3.14159265358979323846 / 180.0;
    const double dlat = (lat2 - lat1) * kRad, dlon = (lon2 - lon1) * kRad;
    const double h = std::sin(dlat / 2) * std::sin(dlat / 2) + std::cos(lat1 * kRad) * std::cos(lat2 * kRad) * std::sin(dlon / 2) * std::sin(dlon / 2);
    return 6371.0 * 2.0 * std::asin(std::sqrt(h));
}

int League::team_index(const std::string& id) const
{
    auto it = teamIndex_.find(id);
    return it == teamIndex_.end() ? -1 : it->second;
}

const Team& League::team(const std::string& id) const
{
    auto it = teamIndex_.find(id);
    if (it == teamIndex_.end()) throw DataError("unknown team id '" + id + "'");
    return teams[static_cast<std::size_t>(it->second)];
}

const City& League::city(const std::string& id) const
{
    auto it = cityIndex_.find(id);
    if (it == cityIndex_.end()) throw DataError("unknown city id '" + id + "'");
    return cities[static_cast<std::size_t>(it->second)];
}

const Division& League::division(const std::string& id) const
{
    auto it = divisionIndex_.find(id);
    if (it == divisionIndex_.end()) throw DataError("unknown division id '" + id + "'");
    return divisions[static_cast<std::size_t>(it->second)];
}

const Conference& League::conference(const std::string& id) const
{
    auto it = conferenceIndex_.find(id);
    if (it == conferenceIndex_.end()) throw DataError("unknown conference id '" + id + "'");
    return conferences[static_cast<std::size_t>(it->second)];
}

void League::add_city(const City& c)
{
    if (cityIndex_.count(c.id)) return;
    cityIndex_[c.id] = static_cast<int>(cities.size());
    cities.push_back(c);
}

double League::distance_km(const std::string& a, const std::string& b) const
{
    const City& x = city_of(a);
    const City& y = city_of(b);
    return haversine_km(x.lat, x.lon, y.lat, y.lon);
}

const TravelTier& League::tier_for(double km) const
{
    for (const auto& t : travelTiers)
        if (!t.maxKm || km <= *t.maxKm) return t;
    return travelTiers.back();
}

bool League::transatlantic(const std::string& a, const std::string& b) const
{
    const std::string& ra = city_of(a).region;
    const std::string& rb = city_of(b).region;
    return ra != rb && (ra == "europe" || rb == "europe");
}

std::vector<std::string> league_configs(const DataDir& dir)
{
    std::vector<std::string> out;
    for (const auto& e : std::filesystem::directory_iterator(dir.path("league/configs")))
        if (e.path().extension() == ".json") out.push_back(e.path().stem().string());
    std::sort(out.begin(), out.end());
    return out;
}

League load_league(const DataDir& dir, const std::string& configId)
{
    if (!dir.exists("league/configs/" + configId + ".json")) {
        std::string list;
        for (const auto& c : league_configs(dir)) list += (list.empty() ? "" : ", ") + c;
        throw DataError("unknown league configuration '" + configId + "' (have: " + list + ")");
    }
    const Json cfg = dir.load("league/configs/" + configId + ".json");
    if (cfg.value("id", "") != configId) throw DataError("config file '" + configId + "' has id '" + cfg.value("id", "") + "'");
    return load_league_config(dir, cfg);
}

League load_league_config(const DataDir& dir, const Json& cfg)
{
    const std::string configId = cfg.value("id", "custom");
    League L;
    Problems p("league configuration '" + configId + "'");

    // League identity
    {
        const Json j = dir.load("league/league.json");
        L.name = get_str(j, "name", p);
        L.shortName = get_str(j, "shortName", p);
        L.founded = get_int(j, "founded", p, 1946);
        L.firstSeason = get_int(j, "firstSeason", p, 2027);
        L.championship = get_str(j, "championship", p);
        L.championshipSite = get_str(j, "championshipSite", p);
        for (const auto& r : j.value("playoffRoundNames", Json::array())) L.playoffRoundNames.push_back(r.get<std::string>());
        if (L.playoffRoundNames.empty()) p.add("league.json: playoffRoundNames missing");
    }

    L.configId = get_str(cfg, "id", p, configId);
    L.configName = get_str(cfg, "name", p);
    L.configDescription = cfg.value("description", "");

    // Rules: preset + overrides
    try {
        L.rules = load_rules(dir, get_str(cfg, "rules", p, "classic-pro"), cfg.value("rulesOverrides", Json::object()));
    } catch (const DataError& e) {
        p.add(e.what());
    }

    // All cities and teams in the data (the configuration picks some)
    std::map<std::string, City> allCities;
    const Json citiesJson = dir.load("league/cities.json");
    for (const auto& c : citiesJson.at("cities")) {
        Problems cp("city");
        City x;
        x.id = get_str(c, "id", cp);
        x.name = get_str(c, "name", cp);
        x.country = get_str(c, "country", cp);
        x.region = get_str(c, "region", cp);
        x.lat = get_num(c, "lat", cp);
        x.lon = get_num(c, "lon", cp);
        x.utcOffset = get_int(c, "utcOffset", cp);
        x.altitudeM = get_int(c, "altitudeM", cp);
        x.climate = get_str(c, "climate", cp);
        x.cold = get_bool(c, "cold", cp);
        x.decemberHighC = get_int(c, "decemberHighC", cp);
        x.market = get_str(c, "market", cp);
        x.marketIndex = get_int(c, "marketIndex", cp);
        x.tax = get_str(c, "tax", cp);
        if (x.region != "north_america" && x.region != "europe") cp.add("region must be north_america or europe");
        if (x.lat < -90 || x.lat > 90 || x.lon < -180 || x.lon > 180) cp.add("lat / lon out of range");
        if (x.market != "L" && x.market != "M" && x.market != "S") cp.add("market must be L, M or S");
        if (x.marketIndex < 1 || x.marketIndex > 5) cp.add("marketIndex must be 1–5");
        if (x.tax != "none" && x.tax != "low" && x.tax != "medium" && x.tax != "high" && x.tax != "very_high") cp.add("tax must be none, low, medium, high or very_high"); // #45 A8
        if (x.utcOffset < -12 || x.utcOffset > 14) cp.add("utcOffset out of range");
        for (const auto& m : cp.list()) p.add("city " + x.id + ": " + m);
        if (allCities.count(x.id)) p.add("city " + x.id + " defined twice");
        allCities[x.id] = x;
    }
    std::map<std::string, Team> allTeams;
    static const std::regex hex("^#[0-9A-Fa-f]{6}$");
    // #23 (group 10 M6): slots (the franchise) and identities (the costume), one identity a slot at the start
    const Json teamsJson = dir.load("league/teams.json");
    for (const auto& t : teamsJson.at("slots")) {
        Problems tp("team");
        Team x;
        x.id = get_str(t, "id", tp);
        x.cityId = get_str(t, "cityId", tp);
        x.city = get_str(t, "city", tp);
        x.founded = get_int(t, "founded", tp);
        x.rivalId = get_str(t, "rivalId", tp);
        x.identity = get_str(t, "character", tp);
        if (t.contains("stadium")) {
            const Json& s = t["stadium"];
            x.stadium.naming = get_str(s, "naming", tp);
            x.stadium.roof = get_str(s, "roof", tp);
            x.stadium.surface = get_str(s, "surface", tp);
            x.stadium.capacity = get_int(s, "capacity", tp);
            const auto& st = x.stadium;
            if (st.naming != "local" && st.naming != "sponsor") tp.add("stadium.naming must be local or sponsor");
            if (st.roof != "open" && st.roof != "canopy" && st.roof != "retractable" && st.roof != "dome") tp.add("stadium.roof must be open, canopy, retractable or dome");
            if (st.surface != "grass" && st.surface != "hybrid" && st.surface != "turf") tp.add("stadium.surface must be grass, hybrid or turf");
            if (st.capacity < 10000 || st.capacity > 150000) tp.add("stadium.capacity out of range");
        } else {
            tp.add("missing stadium");
        }
        if (x.founded < 1900 || x.founded > 2100) tp.add("founded year out of range");
        if (!allCities.count(x.cityId)) tp.add("unknown city '" + x.cityId + "'");
        for (const auto& m : tp.list()) p.add("team " + x.id + ": " + m);
        if (allTeams.count(x.id)) p.add("team " + x.id + " defined twice");
        allTeams[x.id] = x;
    }
    std::set<std::string> dressed;
    for (const auto& t : teamsJson.at("identities")) {
        Problems tp("identity");
        const std::string slot = get_str(t, "slot", tp);
        if (!allTeams.count(slot)) { p.add("identity for unknown slot '" + slot + "'"); continue; }
        if (!dressed.insert(slot).second) { p.add("slot " + slot + " has two identities"); continue; }
        Team& x = allTeams[slot];
        x.name = get_str(t, "name", tp);
        x.fullName = get_str(t, "fullName", tp);
        x.primary = get_str(t, "primary", tp);
        x.secondary = get_str(t, "secondary", tp);
        x.logo = t.value("logo", "");
        x.logoConcept = t.value("concept", "");
        x.stadium.name = get_str(t, "stadiumName", tp);
        if (!std::regex_match(x.primary, hex) || !std::regex_match(x.secondary, hex)) tp.add("colours must be #RRGGBB");
        for (const auto& m : tp.list()) p.add("team " + slot + ": " + m);
    }
    for (const auto& [id, t] : allTeams)
        if (!dressed.count(id)) p.add("slot " + id + " has no identity");
    for (const auto& [id, t] : allTeams)
        if (!allTeams.count(t.rivalId)) p.add("team " + id + ": rival '" + t.rivalId + "' is not a team");

    // Alignment
    std::set<std::string> placed;
    if (!cfg.contains("conferences") || cfg["conferences"].empty()) p.add("no conferences");
    for (const auto& c : cfg.value("conferences", Json::array())) {
        Conference conf;
        conf.id = get_str(c, "id", p);
        conf.name = get_str(c, "name", p);
        for (const auto& d : c.value("divisions", Json::array())) {
            Division div;
            div.id = get_str(d, "id", p);
            div.name = get_str(d, "name", p);
            div.conferenceId = conf.id;
            for (const auto& tid : d.value("teams", Json::array())) {
                const std::string id = tid.get<std::string>();
                if (!allTeams.count(id)) { p.add("division " + div.id + ": unknown team '" + id + "'"); continue; }
                if (!placed.insert(id).second) { p.add("team " + id + " is in more than one division"); continue; }
                Team t = allTeams[id];
                t.conferenceId = conf.id;
                t.divisionId = div.id;
                div.teams.push_back(id);
                L.teams.push_back(t);
            }
            if (div.teams.size() < 2) p.add("division " + div.id + " has fewer than 2 teams");
            conf.divisions.push_back(div.id);
            L.divisions.push_back(div);
        }
        if (conf.divisions.empty()) p.add("conference " + conf.id + " has no divisions");
        L.conferences.push_back(conf);
    }
    const int n = static_cast<int>(L.teams.size());
    if (n < 4 || n > 40) p.add("league size " + std::to_string(n) + " outside 4–40");

    // Indexes, cities used, rivals inside the league
    for (int i = 0; i < n; ++i) L.teamIndex_[L.teams[static_cast<std::size_t>(i)].id] = i;
    for (int i = 0; i < static_cast<int>(L.divisions.size()); ++i) {
        if (L.divisionIndex_.count(L.divisions[static_cast<std::size_t>(i)].id)) p.add("division id used twice: " + L.divisions[static_cast<std::size_t>(i)].id);
        L.divisionIndex_[L.divisions[static_cast<std::size_t>(i)].id] = i;
    }
    for (int i = 0; i < static_cast<int>(L.conferences.size()); ++i) L.conferenceIndex_[L.conferences[static_cast<std::size_t>(i)].id] = i;
    for (auto& t : L.teams) {
        if (!L.cityIndex_.count(t.cityId) && allCities.count(t.cityId)) {
            L.cityIndex_[t.cityId] = static_cast<int>(L.cities.size());
            L.cities.push_back(allCities[t.cityId]);
        }
        if (!L.teamIndex_.count(t.rivalId)) {
            // The data rival is not in this league (small configurations): the next division mate stands in.
            const Division& d = L.divisions[static_cast<std::size_t>(L.divisionIndex_[t.divisionId])];
            for (const auto& mate : d.teams)
                if (mate != t.id) { t.rivalId = mate; break; }
            t.rivalFromData = false;
        }
    }

    // Travel tiers
    {
        const Json j = dir.load("league/travel-tiers.json");
        L.baseHomeEdgePoints = get_num(j, "baseHomeEdgePoints", p, 1.0);
        int last = -1;
        for (const auto& t : j.value("tiers", Json::array())) {
            TravelTier tt;
            tt.id = get_str(t, "id", p);
            tt.name = get_str(t, "name", p);
            if (t.contains("maxKm") && !t["maxKm"].is_null()) tt.maxKm = t["maxKm"].get<int>();
            tt.homeEdgePoints = get_num(t, "homeEdgePoints", p);
            if (!L.travelTiers.empty() && !L.travelTiers.back().maxKm) p.add("travel tier " + tt.id + " comes after the open-ended tier");
            if (tt.maxKm && *tt.maxKm <= last) p.add("travel tiers must be in increasing distance");
            if (tt.maxKm) last = *tt.maxKm;
            L.travelTiers.push_back(tt);
        }
        if (L.travelTiers.empty() || L.travelTiers.back().maxKm) p.add("travel tiers need a last tier with maxKm null");
    }

    // Schedule settings (+ config overrides)
    {
        Json s = dir.load("league/schedule.json");
        if (cfg.contains("scheduleOverrides")) deep_merge(s, cfg["scheduleOverrides"]);
        auto& S = L.schedule;
        S.formula = s.value("formula", Json::object());
        S.byesPerTeam = get_int(s, "byesPerTeam", p, 1);
        if (s.contains("byeWindow") && s["byeWindow"].is_array() && s["byeWindow"].size() == 2) {
            S.byeWindowFirst = s["byeWindow"][0].get<int>();
            S.byeWindowLast = s["byeWindow"][1].get<int>();
        } else {
            p.add("schedule.byeWindow must be [first, last]");
        }
        S.maxByesPerWeek = get_int(s, "maxByesPerWeek", p, 6);
        S.divisionOpenWeeks = s.value("divisionOpenWeeks", 2);
        S.divisionCloseWeeks = s.value("divisionCloseWeeks", 2);
        if (s.contains("roadBlocks")) {
            const Json& rb = s["roadBlocks"];
            S.northAmericaTrip = rb.value("northAmericaTrip", 2);
            S.europeSwingMin = rb.value("europeSwingMin", 2);
            S.europeSwingMax = rb.value("europeSwingMax", 3);
            S.maxTripGames = rb.value("maxTripGames", 3);
        }
        S.byeAfterTrip = s.value("byeAfterTrip", true);
        S.slots = s.value("slots", Json::object());
        S.flex = s.value("flex", Json::object());
        S.fairness = s.value("fairness", Json::object());
        if (S.northAmericaTrip < 1 || S.europeSwingMin < 1 || S.europeSwingMax < S.europeSwingMin || S.maxTripGames < S.europeSwingMax)
            p.add("schedule.roadBlocks: trips need 1 <= europeSwingMin <= europeSwingMax <= maxTripGames");
        S.maxConsecutiveAway = get_int(s, "maxConsecutiveAway", p, 3);
        S.avoidBackToBackRematch = s.value("avoidBackToBackRematch", true);
        S.searchIterations = get_int(s, "searchIterations", p, 400000);
        S.searchRestarts = get_int(s, "searchRestarts", p, 20);
        if (S.byesPerTeam < 0 || S.byesPerTeam > 4) p.add("schedule.byesPerTeam must be 0–4");
        const int weeks = L.rules.leagueAndCap.seasonGames + S.byesPerTeam;
        if (S.byeWindowFirst < 1 || S.byeWindowLast > weeks || S.byeWindowFirst > S.byeWindowLast) p.add("schedule.byeWindow outside the season's weeks");
    }

    // Playoff shape fits the alignment
    if (!L.conferences.empty()) {
        const auto& lc = L.rules.leagueAndCap;
        const int confs = static_cast<int>(L.conferences.size());
        if (lc.playoffTeams % confs != 0) p.add("playoffTeams must split evenly between conferences");
        const int seeds = lc.playoffTeams / confs;
        for (const auto& c : L.conferences) {
            int teamsIn = 0;
            for (const auto& d : c.divisions) teamsIn += static_cast<int>(L.divisions[static_cast<std::size_t>(L.divisionIndex_[d])].teams.size());
            if (seeds < static_cast<int>(c.divisions.size())) p.add("conference " + c.id + ": fewer playoff seeds than divisions (every division winner gets a seed)");
            if (seeds > teamsIn) p.add("conference " + c.id + ": more playoff seeds than teams");
        }
        if (lc.playoffByes >= seeds) p.add("playoffByes must be smaller than the seeds per conference");
        if ((seeds - lc.playoffByes) % 2 != 0) p.add("seeds minus byes must be even (first-round pairs)");
        const int survivors = lc.playoffByes + (seeds - lc.playoffByes) / 2;
        if (survivors < 1 || (survivors & (survivors - 1)) != 0) p.add("after the first playoff round the teams left per conference must be 1, 2, 4 or 8");
    }

    p.throw_if_any();
    return L;
}

} // namespace fmgmt
