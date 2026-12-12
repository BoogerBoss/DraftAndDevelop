// #104 new stadiums and relocation. See stadium.h, rulebook 64 and data/league/stadiums.json.
#include "footballmgmt/stadium.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <set>

#include "footballmgmt/brand.h"
#include "footballmgmt/business.h"
#include "footballmgmt/facilities.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/season_tickets.h"
#include "footballmgmt/seat.h"

namespace fmgmt {

namespace {

const Json& SJ(const World& w) { return w.dir.cached("league/stadiums.json"); }
const Json& NS(const World& w) { return SJ(w).at("newStadium"); }
const Json& RL(const World& w) { return SJ(w).at("relocation"); }

double scale_of(const World& w, const std::string& team, const char* k)
{
    const auto& s = w.teams.at(team).owner.scales;
    auto it = s.find(k);
    return it == s.end() ? 10.5 : it->second;
}

bool you(const World& w, const std::string& team) { return !w.userTeam.empty() && team == w.userTeam; }

Team* team_mut(World& w, const std::string& id)
{
    for (auto& t : w.st.league.teams)
        if (t.id == id) return &t;
    return nullptr;
}

TeamStadium& ts_of(World& w, const std::string& team) { return w.stadiums.teams[team]; }

std::vector<std::string> stadium_parts(const World& w)
{
    std::vector<std::string> out;
    const Json& subs = w.facilityData.at("subs");
    for (auto it = subs.begin(); it != subs.end(); ++it)
        if (it.value().value("group", std::string()) == "stadium") out.push_back(it.key());
    return out;
}

// The stadium group's league rank (1 = best) by its parts' mean level
int stadium_rank(const World& w, const std::string& team)
{
    const auto parts = stadium_parts(w);
    auto mean = [&](const std::string& id) {
        double s = 0;
        for (const auto& p : parts) s += facility_part_level(w, id, p);
        return parts.empty() ? 3.0 : s / parts.size();
    };
    const double mine = mean(team);
    int r = 1;
    for (const auto& t : w.L.teams) r += mean(t.id) > mine + 1e-9;
    return r;
}

// How far a new stadium beats the old (0-1): the owner's spending style and the market (his wealth's stand-in)
double quality(const World& w, const std::string& team)
{
    const double sp = std::clamp((scale_of(w, team, "spending") - 1.0) / 19.0, 0.0, 1.0);
    const double mk = std::clamp((w.L.city_of(team).marketIndex - 1) / 4.0, 0.0, 1.0);
    return std::clamp(NS(w).value("qualitySpending", 0.6) * sp + NS(w).value("qualityMarket", 0.4) * mk, 0.0, 1.0);
}

void news(World& w, const std::string& team, const std::string& kind, const std::string& text, const std::string& tier)
{
    NewsItem n;
    n.day = w.today;
    n.team = team;
    n.kind = kind;
    n.headline = text;
    n.tier = tier;
    w.news.push_back(n);
}

std::string thousands(double v)
{
    const long long n = std::llround(v);
    std::string s = std::to_string(n), out;
    int c = 0;
    for (auto it = s.rbegin(); it != s.rend(); ++it) {
        if (c && c % 3 == 0) out.insert(out.begin(), ',');
        out.insert(out.begin(), *it);
        ++c;
    }
    return out;
}

City city_from(const Json& c)
{
    City x;
    x.id = c.value("id", "");
    x.name = c.value("name", "");
    x.country = c.value("country", "");
    x.region = c.value("region", "north_america");
    x.lat = c.value("lat", 0.0);
    x.lon = c.value("lon", 0.0);
    x.utcOffset = c.value("utcOffset", 0);
    x.altitudeM = c.value("altitudeM", 0);
    x.climate = c.value("climate", "");
    x.cold = c.value("cold", false);
    x.decemberHighC = c.value("decemberHighC", 10);
    x.market = c.value("market", "M");
    x.marketIndex = std::clamp(c.value("marketIndex", 3), 1, 5);
    x.tax = c.value("tax", "medium");
    return x;
}

// Every city a club could move to, with its new stadium's name: the relocation list, then any data city unused here
std::vector<std::pair<City, std::string>> candidates(const World& w, const std::string& mover = "")
{
    std::set<std::string> used;
    for (const auto& t : w.L.teams) used.insert(t.cityId);
    for (const auto& r : w.stadiums.relocations)
        if (r.team != mover && !r.done && !(r.voted && !r.passed)) used.insert(r.toCity); // another pending move holds its city
    std::vector<std::pair<City, std::string>> out;
    std::set<std::string> seen;
    for (const auto& c : SJ(w).at("cities")) {
        const City x = city_from(c);
        if (x.id.empty() || used.count(x.id) || !seen.insert(x.id).second) continue;
        out.push_back({x, c.value("stadiumName", x.name + " Stadium")});
    }
    for (const auto& c : w.dir.cached("league/cities.json").at("cities")) {
        const City x = city_from(c);
        if (x.id.empty() || used.count(x.id) || !seen.insert(x.id).second) continue;
        out.push_back({x, x.name + " Stadium"});
    }
    return out;
}

std::string announce(World& w, const std::string& team, int season, Rng& r)
{
    TeamStadium& s = ts_of(w, team);
    if (s.buildOpens >= 0) return "a new stadium is already being built";
    const Json& N = NS(w);
    s.buildFrom = season;
    s.buildOpens = season + r.range(N.at("buildYears")[0].get<int>(), N.at("buildYears")[1].get<int>());
    s.publicMoney = r.chance(N.value("publicMoney", 0.5));
    const Json& pays = N.at("ownerPays").at(s.publicMoney ? "public" : "private");
    s.ownerPays = r.uniform(pays[0].get<double>(), pays[1].get<double>());
    s.moneyGoal = r.chance(N.value("moneyGoal", 0.5));
    const Team& t = w.L.team(team);
    const std::string deal = s.publicMoney ? "the city puts in public money" : "privately financed";
    const std::string text = t.city + "'s owner will build a new stadium for the " + t.name + ", opening for the " + std::to_string(s.buildOpens) + " season (" + deal +
                             "); they play at " + t.stadium.name + " until then";
    news(w, team, "stadium", text, "headline");
    // the owner's decision reaches you as a letter (a to-do): no say, no talk
    league_event(w, "stadium_announced", text, {{"team", team}, {"opens", s.buildOpens}, {"publicMoney", s.publicMoney}, {"ownerPays", std::round(s.ownerPays * 100) / 100}});
    s.history.push_back(std::to_string(season) + ": a new stadium announced, opening " + std::to_string(s.buildOpens) + " (" + deal + ")");
    seat_count(w, "stadium:announced");
    if (you(w, team)) seat_count(w, "stadium:announcedYours");
    // Q5 (#106): the groundbreaking line
    if (w.facilityData.contains("ribbon") && w.facilityData.at("ribbon").value("groundbreaking", true))
        news(w, team, "facility", "Groundbreaking in " + t.city + ": work begins on the " + t.name + "' new stadium", "feed");
    return "";
}

void open_stadium(World& w, const std::string& team, int season)
{
    TeamStadium& s = ts_of(w, team);
    const Json& N = NS(w);
    Rng r = w.rng("stadium/open/" + team + "/" + std::to_string(season));
    const double q = quality(w, team);
    // every stadium part rolls upward: one step at least, up to maxExtraSteps more by quality
    auto& fs = w.teams.at(team).facilities;
    for (const auto& part : stadium_parts(w)) {
        auto it = fs.find(part);
        if (it == fs.end()) continue;
        Facility& f = it->second;
        const int steps = 1 + static_cast<int>(std::floor(r.unit() * (1.0 + N.value("maxExtraSteps", 3) * q)));
        f.level = std::clamp(f.level + steps, 1, 5);
        f.project.clear(); // a project in the old building ends with it
        f.target = 0;
        f.costM = f.paidM = 0;
        f.startDay = f.readyDay = -1;
        f.clockDay = w.today;
    }
    Team* t = team_mut(w, team);
    std::string roofLine;
    if (t) {
        const Json& C = N.at("capacity");
        const double share = C.value("low", -0.05) + (C.value("high", 0.15) - C.value("low", -0.05)) * (0.5 * q + 0.5 * r.unit());
        const int old = t->stadium.capacity > 0 ? t->stadium.capacity : 65000;
        const int hi = std::max(C.value("max", 90000), old);
        t->stadium.capacity = std::clamp(static_cast<int>(std::lround(old * (1.0 + share) / 100.0)) * 100, C.value("min", 50000), hi);
        // the roof can change (the one time it does, #78)
        const Json& order = N.at("roofOrder");
        int at = -1;
        for (std::size_t i = 0; i < order.size(); ++i)
            if (order[i].get<std::string>() == t->stadium.roof) at = static_cast<int>(i);
        const double chance = N.value("roofChance", 0.25) + q * N.value("roofQuality", 0.35) + (w.L.city_of(team).cold ? N.value("roofCold", 0.2) : 0.0);
        if (at >= 0 && at + 1 < static_cast<int>(order.size()) && r.chance(chance)) {
            t->stadium.roof = order[static_cast<std::size_t>(at + 1)].get<std::string>();
            roofLine = "; a new " + t->stadium.roof + " roof";
        }
    }
    // Rob 2026-12-11: the new building gets a new name (naming rights or a local name; never the old one)
    std::string oldStadium;
    if (t && N.contains("naming")) {
        const Json& NM = N.at("naming");
        oldStadium = t->stadium.name;
        const bool dome = t->stadium.roof == "dome" || t->stadium.roof == "retractable";
        const bool sponsor = r.chance(NM.value("sponsorChance", 0.7));
        const Json& names = w.dir.cached("business/sponsors.json").at("names");
        for (int tries = 0; tries < 8; ++tries) {
            std::string name;
            if (sponsor) {
                const Json& suf = NM.at("sponsorSuffix");
                name = names.at("first")[r.below(static_cast<int>(names.at("first").size()))].get<std::string>() + " " +
                       names.at("second")[r.below(static_cast<int>(names.at("second").size()))].get<std::string>() + " " +
                       (dome ? NM.value("domeSuffix", std::string("Dome")) : suf[r.below(static_cast<int>(suf.size()))].get<std::string>());
            } else {
                const Json& suf = NM.at("localSuffix");
                name = w.L.city_of(team).name + " " + (dome ? NM.value("domeSuffix", std::string("Dome")) : suf[r.below(static_cast<int>(suf.size()))].get<std::string>());
            }
            if (name != oldStadium) {
                t->stadium.name = name;
                t->stadium.naming = sponsor ? "sponsor" : "local";
                break;
            }
        }
        if (t->stadium.name == oldStadium) oldStadium.clear();
    }
    s.opened = season;
    s.bumpSeason = season;
    const bool pub = s.publicMoney;
    const double paid = s.ownerPays;
    s.buildFrom = s.buildOpens = -1;
    s.moneyGoal = false;
    // he may set a new budget style (#49): looser when the city paid, tighter when he paid most of it
    std::string style;
    if (r.chance(N.value("styleChance", 0.5))) {
        const int k = r.range(N.at("styleSteps")[0].get<int>(), N.at("styleSteps")[1].get<int>());
        const int dir = !pub && paid >= 0.7 ? -1 : 1;
        auto& sc = w.teams.at(team).owner.scales;
        const int before = sc.count("spending") ? sc.at("spending") : 10;
        sc["spending"] = std::clamp(before + dir * k, 1, 20);
        style = dir > 0 ? "; the owner loosens the purse strings with the new building's money" : "; the owner tightens the budget to pay for it";
        seat_count(w, dir > 0 ? "stadium:styleLooser" : "stadium:styleTighter");
    }
    const Team& tt = w.L.team(team);
    const std::string text = "Ribbon cut: the " + tt.fullName + " open their new stadium, " + tt.stadium.name + " (" + thousands(tt.stadium.capacity) + " seats" + roofLine + ")" + (oldStadium.empty() ? std::string() : ", replacing " + oldStadium) + style;
    news(w, team, "stadium", text, "headline");
    league_event(w, "stadium_opened", text, {{"team", team}, {"capacity", tt.stadium.capacity}, {"roof", tt.stadium.roof}});
    s.history.push_back(std::to_string(season) + ": the new stadium opened (" + thousands(tt.stadium.capacity) + " seats, " + tt.stadium.roof + ")");
    seat_count(w, "stadium:opened");
}

void move_club(World& w, Relocation& rel, int season)
{
    const auto cands = candidates(w, rel.team);
    const std::pair<City, std::string>* to = nullptr;
    for (const auto& c : cands)
        if (c.first.id == rel.toCity) to = &c;
    if (!to) {
        // the city was taken in the meantime: the move falls through
        rel.done = true;
        rel.passed = false;
        return;
    }
    Team* t = team_mut(w, rel.team);
    if (!t) return;
    const std::string oldName = t->fullName;
    const std::string oldCity = t->city;
    const City city = to->first;
    const std::string stadiumName = to->second;
    w.st.league.add_city(city);
    t->cityId = city.id;
    Rng r = w.rng("stadium/move/" + rel.team + "/" + std::to_string(season));
    const Json& R = RL(w);
    brand_relocate(w, rel.team, city.name, stadiumName, season, r.chance(R.value("rebrand", 0.5)));
    // the old city's fans are lost; the new city's start fresh, mostly casual
    std::map<std::string, double> mix;
    for (const auto& [k, v] : R.at("mix").items()) mix[k] = v.get<double>();
    business_relocated(w, rel.team, R.value("fanBaseShare", 0.5), mix);
    BusinessState& b = w.teams.at(rel.team).business;
    b.tickets.season = -1; // season-ticket holders start fresh (the spring sells the new city's first base)
    b.tickets.holders.clear();
    b.tickets.waiting.clear();
    TeamStadium& s = ts_of(w, rel.team);
    s.history.push_back(std::to_string(season) + ": moved from " + oldCity + " to " + city.name + (rel.commissioner ? " (Commissioner mode)" : ""));
    // usually a new stadium comes with it (a build under way opens with the move)
    if (s.buildOpens >= 0 || r.chance(R.value("newStadium", 0.8))) open_stadium(w, rel.team, season);
    else {
        s.opened = season; // an existing venue in the new city, new to the club
        s.bumpSeason = -1;
    }
    rel.done = true;
    const std::string text = "The " + oldName + " move: they are now the " + w.L.team(rel.team).fullName + ", playing at " + w.L.team(rel.team).stadium.name +
                             (rel.commissioner ? " (moved by the commissioner)" : "");
    news(w, rel.team, "relocation", text, "headline");
    league_event(w, "relocated", text, {{"team", rel.team}, {"from", oldCity}, {"to", city.name}, {"commissioner", rel.commissioner}});
    seat_count(w, "reloc:moves");
    if (you(w, rel.team)) seat_count(w, rel.commissioner ? "reloc:yoursCommissioner" : "reloc:yoursOwner");
}

void ensure(World& w)
{
    if (!w.stadiums.ready) stadium_init(w);
}

} // namespace

void stadium_init(World& w)
{
    if (w.stadiums.ready) return;
    const Json& N = NS(w);
    for (const auto& t : w.L.teams) {
        Rng r(w.seed ^ Rng::hash("stadium-age/" + t.id), 23);
        TeamStadium& s = w.stadiums.teams[t.id];
        s.opened = w.year.season - r.range(N.at("openedAgo")[0].get<int>(), N.at("openedAgo")[1].get<int>());
    }
    w.stadiums.ready = true;
}

void stadium_new_league_year(World& w, int season)
{
    ensure(w);
    // 1. moves passed at last league year's annual meeting (your owner never moves you: a club you now run stays)
    for (auto& rel : w.stadiums.relocations) {
        if (rel.done || !rel.passed || rel.season >= season) continue;
        if (you(w, rel.team) && !rel.commissioner) {
            rel.done = true;
            rel.passed = false;
            continue;
        }
        move_club(w, rel, season);
    }
    // 2. stadiums due open
    for (const auto& t : w.L.teams) {
        const TeamStadium& s = ts_of(w, t.id);
        if (s.buildOpens >= 0 && s.buildOpens <= season) open_stadium(w, t.id, season);
    }
    // 3. the owners' new builds: weights by age, stadium rank, spending style and market, sharing the league's chance
    const Json& N = NS(w);
    const int teams = static_cast<int>(w.L.teams.size());
    std::vector<std::pair<std::string, double>> weights;
    double total = 0;
    for (const auto& t : w.L.teams) {
        const TeamStadium& s = ts_of(w, t.id);
        const int age = season - s.opened;
        if (s.buildOpens >= 0 || age < N.value("minAge", 20)) continue;
        const double ageF = std::min(N.value("ageCap", 2.0), (age - N.value("minAge", 20) + 1.0) / N.value("ageScale", 25.0));
        const double rankF = N.value("rankWeight", 1.0) * stadium_rank(w, t.id) / std::max(1, teams);
        const double spendF = std::max(0.1, 1.0 + N.value("spendingWeight", 0.5) * (scale_of(w, t.id, "spending") - 10.5) / 9.5);
        const double marketF = std::max(0.1, 1.0 + N.value("marketWeight", 0.15) * (w.L.city_of(t.id).marketIndex - 3));
        const double wt = std::max(0.0, ageF * rankF * spendF * marketF);
        if (wt <= 0) continue;
        weights.push_back({t.id, wt});
        total += wt;
    }
    if (total > 0) {
        Rng r = w.rng("stadium/new/" + std::to_string(season));
        for (const auto& [id, wt] : weights)
            if (r.chance(std::min(0.9, N.value("perSeason", 0.4) * wt / total))) announce(w, id, season, r);
    }
    // 4. builds under way: some owners add a money goal (#15) each build year
    for (const auto& t : w.L.teams) {
        const TeamStadium& s = ts_of(w, t.id);
        if (s.buildOpens < 0 || !s.moneyGoal) continue;
        OwnerState& o = w.teams.at(t.id).owner;
        bool has = false;
        for (const auto& g : o.goals) has = has || g.kind == "profit";
        if (has || business_layer(w) == "off") continue;
        OwnerGoal g;
        g.tier = "secondary";
        g.kind = "profit";
        g.label = "Turn a profit while the new stadium is built";
        o.goals.push_back(g);
        seat_count(w, "stadium:moneyGoals");
    }
    // 5. AI relocation filings: an old stadium, a weak market (or cold fans), a restless owner; rare, never yours
    const Json& R = RL(w);
    bool pending = false;
    int lastMove = -1000;
    for (const auto& rel : w.stadiums.relocations) {
        pending = pending || (!rel.done && !(rel.voted && !rel.passed));
        if (rel.done && rel.passed) lastMove = std::max(lastMove, rel.season);
    }
    if (pending || season - lastMove < R.value("gapSeasons", 8)) return;
    const auto cands = candidates(w);
    if (cands.empty()) return;
    Rng r = w.rng("stadium/relocate/" + std::to_string(season));
    for (const auto& t : w.L.teams) {
        if (you(w, t.id)) continue;
        const TeamStadium& s = ts_of(w, t.id);
        if (season - s.opened < R.value("minAge", 25) || s.buildOpens >= 0) continue;
        const bool weak = w.L.city_of(t.id).marketIndex <= R.value("marketMax", 2) || w.teams.at(t.id).business.confidence < R.value("confidenceMax", 45.0);
        if (!weak || scale_of(w, t.id, "patience") > R.value("patienceMax", 8)) continue;
        if (!r.chance(R.value("chance", 0.03))) continue;
        const City& to = cands[static_cast<std::size_t>(r.below(static_cast<int>(cands.size())))].first;
        Relocation rel;
        rel.team = t.id;
        rel.fromCity = t.cityId;
        rel.toCity = to.id;
        rel.filed = w.today;
        rel.season = season;
        const std::string toName = to.name;
        w.stadiums.relocations.push_back(rel);
        const std::string text = t.fullName + "'s owner asks the league to move the club to " + toName + ": the owners vote at the annual meeting";
        news(w, t.id, "relocation", text, "headline");
        league_event(w, "relocation_filed", text, {{"team", t.id}, {"to", toName}});
        seat_count(w, "reloc:filed");
        break; // one a year at most
    }
}

void stadium_annual_meeting(World& w)
{
    ensure(w);
    const Json& R = RL(w);
    const Json& V = R.at("vote");
    const int teams = static_cast<int>(w.L.teams.size());
    const int need = static_cast<int>(std::ceil(R.value("majority", 0.75) * teams));
    for (auto& rel : w.stadiums.relocations) {
        if (rel.voted || rel.done || rel.season != w.year.season) continue;
        // the target city (held by this filing: read it from the data again)
        City to;
        bool found = false;
        for (const auto& c : SJ(w).at("cities"))
            if (c.value("id", "") == rel.toCity) { to = city_from(c); found = true; }
        if (!found)
            for (const auto& c : w.dir.cached("league/cities.json").at("cities"))
                if (c.value("id", "") == rel.toCity) { to = city_from(c); found = true; }
        Rng r = w.rng("stadium/vote/" + rel.team);
        const double mood = r.gauss(0.0, V.value("mood", 0.3));
        rel.yes = 0;
        for (const auto& t : w.L.teams) {
            bool yes = t.id == rel.team;
            if (!yes) {
                double s = V.value("base", 0.6) + mood + r.gauss(0.0, V.value("noise", 0.45));
                if (found) {
                    const City& mine = w.L.city_of(t.id);
                    if (haversine_km(mine.lat, mine.lon, to.lat, to.lon) <= V.value("nearKm", 400.0)) s += V.value("near", -0.8);
                }
                yes = s > 0;
            }
            rel.yes += yes;
        }
        rel.need = need;
        rel.voted = true;
        rel.passed = found && rel.yes >= need;
        const Team& t = w.L.team(rel.team);
        const std::string toName = found ? to.name : rel.toCity;
        const std::string text = rel.passed ? "The owners approve the " + t.fullName + "' move to " + toName + " (" + std::to_string(rel.yes) + " of " + std::to_string(teams) +
                                                  "); they move at the next league year"
                                            : "The owners turn down the " + t.fullName + "' move to " + toName + " (" + std::to_string(rel.yes) + " of " + std::to_string(teams) +
                                                  ", " + std::to_string(need) + " needed)";
        news(w, rel.team, "relocation", text, "headline");
        league_event(w, "relocation_vote", text, {{"team", rel.team}, {"to", toName}, {"yes", rel.yes}, {"need", need}, {"passed", rel.passed}});
        seat_count(w, "reloc:votes");
        if (rel.passed) seat_count(w, "reloc:passed");
    }
}

bool stadium_building(const World& w, const std::string& team)
{
    const auto it = w.stadiums.teams.find(team);
    return it != w.stadiums.teams.end() && it->second.buildOpens >= 0;
}

double stadium_ceiling_mult(const World& w, const std::string& team)
{
    const auto it = w.stadiums.teams.find(team);
    if (it == w.stadiums.teams.end() || it->second.buildOpens < 0) return 1.0;
    return std::clamp(1.0 - NS(w).value("ceilingCut", 0.15) * it->second.ownerPays, 0.5, 1.0);
}

double stadium_fan_term(const World& w, const std::string& team, const std::string& type)
{
    (void)type; // every fan type alike
    const auto it = w.stadiums.teams.find(team);
    if (it == w.stadiums.teams.end() || it->second.bumpSeason < 0) return 0.0;
    const int k = w.year.season - it->second.bumpSeason;
    const Json& bump = NS(w).at("fanBump");
    if (k < 0 || k >= static_cast<int>(bump.size())) return 0.0;
    return bump[static_cast<std::size_t>(k)].get<double>();
}

std::string stadium_announce(World& w, const std::string& team, int season)
{
    ensure(w);
    if (!w.teams.count(team)) return "unknown team " + team;
    Rng r = w.rng("stadium/forced/" + team);
    return announce(w, team, season, r);
}

std::vector<std::string> relocation_cities(const World& w)
{
    std::vector<std::string> out;
    for (const auto& c : candidates(w)) out.push_back(c.first.id);
    return out;
}

std::string commissioner_relocate(World& w, const std::string& team, const std::string& cityId)
{
    ensure(w);
    if (w.L.team_index(team) < 0) return "unknown team " + team;
    bool ok = false;
    for (const auto& c : candidates(w)) ok = ok || c.first.id == cityId;
    if (!ok) return "no free city '" + cityId + "' to move to (see relocation_cities)";
    Relocation rel;
    rel.team = team;
    rel.fromCity = w.L.team(team).cityId;
    rel.toCity = cityId;
    rel.filed = w.today;
    rel.season = w.year.season;
    rel.voted = rel.passed = rel.commissioner = true;
    rel.need = rel.yes = 0;
    w.stadiums.relocations.push_back(rel);
    w.committee.commissionerMode = true; // the save's permanent badge (09 7a)
    move_club(w, w.stadiums.relocations.back(), w.year.season);
    return w.stadiums.relocations.back().passed ? "" : "the move fell through";
}

Json stadium_view(const World& w, const std::string& team)
{
    Json v = Json::object();
    const Team& t = w.L.team(team);
    v["name"] = t.stadium.name;
    v["city"] = t.city;
    v["capacity"] = t.stadium.capacity;
    v["roof"] = t.stadium.roof;
    v["surface"] = t.stadium.surface;
    const auto it = w.stadiums.teams.find(team);
    if (it != w.stadiums.teams.end()) {
        const TeamStadium& s = it->second;
        v["opened"] = s.opened;
        v["age"] = w.year.season - s.opened;
        if (s.buildOpens >= 0) {
            // other clubs' budgets aren't public: his share in words
            const std::string share = s.ownerPays >= 0.8 ? "nearly all of it" : s.ownerPays >= 0.6 ? "most of it" : s.ownerPays >= 0.4 ? "about half" : "the smaller part";
            v["build"] = {{"announced", s.buildFrom}, {"opens", s.buildOpens}, {"publicMoney", s.publicMoney}, {"ownerPays", share}, {"moneyGoal", s.moneyGoal}};
            if (you(w, team)) v["build"]["budgetCeilings"] = "every budget area's ceiling is " + std::to_string(static_cast<int>(std::lround(100.0 * (1.0 - stadium_ceiling_mult(w, team))))) + "% lower until it opens";
        }
        v["history"] = s.history;
    }
    Json moves = Json::array();
    for (const auto& r : w.stadiums.relocations)
        if (r.team == team)
            moves.push_back({{"season", r.season}, {"from", r.fromCity}, {"to", r.toCity}, {"voted", r.voted}, {"passed", r.passed}, {"done", r.done}, {"yes", r.yes}, {"need", r.need},
                             {"commissioner", r.commissioner}});
    v["relocations"] = moves;
    return v;
}

} // namespace fmgmt
