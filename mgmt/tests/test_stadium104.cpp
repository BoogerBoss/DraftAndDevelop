#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/brand.h"
#include "footballmgmt/budget.h"
#include "footballmgmt/business.h"
#include "footballmgmt/facilities.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/season_tickets.h"
#include "footballmgmt/stadium.h"

using namespace fmgmt;

// #103 owner budget news, #104 new stadiums and relocation, #105 season tickets, #106 ribbon-cutting news
// (proposals 101-small-extras.md and 104-stadium-and-season-tickets.md; rulebook 64)

namespace {

double total(const std::map<std::string, double>& m)
{
    double s = 0;
    for (const auto& [k, v] : m) s += v;
    return s;
}

int news_of(const World& w, const std::string& kind, const std::string& team = "")
{
    int n = 0;
    for (const auto& x : w.news) n += x.kind == kind && (team.empty() || x.team == team);
    return n;
}

} // namespace

TEST_CASE("season tickets105: holders live with the fan types, the base is their sum, inside the seats")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    for (const auto& t : w.L.teams) {
        const SeasonTicketState& s = w.teams.at(t.id).business.tickets;
        REQUIRE(s.season == w.year.season);
        CHECK(total(s.holders) > 0);
        CHECK(total(s.holders) <= s.seats + 1e-6);
        CHECK(season_ticket_holders(w, t.id) == doctest::Approx(total(s.holders)));
        CHECK(s.holders.at("international") == doctest::Approx(0.0)); // holder share 0
        CHECK(s.holders.at("hardcore") > s.holders.at("casual"));        // 60 % of a type against 5 %
        CHECK(s.tierPrice.at("club") == doctest::Approx(1.0));           // the staff keep premium tiers at the reference
    }
    const Json v = season_tickets_view(w, w.L.teams.front().id);
    CHECK(v.at("setBy") == "business staff");
    CHECK(v.at("holders").get<long long>() > 0);
    CHECK(v.at("byType").size() == 7);
    CHECK(v.at("tiers").size() == 4);
    CHECK(v.at("revenueM").get<double>() >= 0);
}

TEST_CASE("season tickets105: spring renewals by mood - hardcore hold through a bad year, fair-weather and family drop; the list refills")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.front().id;
    BusinessState& b = w.teams.at(team).business;
    SeasonTicketState& s = b.tickets;
    // a miserable year: every fan type unhappy
    for (auto& [k, v] : b.sat) v = 20;
    const double before = total(s.holders);
    s.waiting["hardcore"] = 50000; // a long list waiting for any seat
    season_tickets_spring(w, s.season + 1);
    CHECK(s.renewRate.at("hardcore") >= 0.9);
    CHECK(s.renewRate.at("fairweather") < s.renewRate.at("hardcore") - 0.1);
    CHECK(s.renewRate.at("corporate") < s.renewRate.at("hardcore"));
    CHECK(s.before == doctest::Approx(before));
    CHECK(s.lapsed > 0);
    CHECK(s.fromList > 0);                                   // lapsed seats go to the list first
    CHECK(total(s.holders) == doctest::Approx(s.seats).epsilon(0.001)); // a long list keeps the base full through a bad year
    CHECK(s.waiting.at("hardcore") < 50000);
    // a price rise: family are the most price-sensitive
    for (auto& [k, v] : b.sat) v = 55;
    s.lastPrice = b.seasonPrice / 1.25;
    season_tickets_spring(w, s.season + 1);
    CHECK(s.renewRate.at("family") < s.renewRate.at("core"));
    CHECK(s.renewRate.at("family") < s.renewRate.at("hardcore"));
    // no list and a bad spring: seats go unsold and the view shows the risk
    for (auto& [k, v] : s.waiting) v = 0;
    for (auto& [k, v] : b.sat) v = 5;
    s.lastPrice = b.seasonPrice / 1.5;
    b.confidence = 5;
    season_tickets_spring(w, s.season + 1);
    const Json v = season_tickets_view(w, team);
    if (s.unsold >= 1.0 && s.renewed / s.before < 0.85) CHECK(v.at("risk").get<std::string>().find("Business risk") != std::string::npos);
}

TEST_CASE("season tickets105: holders fill the gate at the season price; you can take the prices over, by tier")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.front().id, other = w.L.teams.back().id;
    BusinessState& b = w.teams.at(team).business;
    const double held = season_ticket_holders(w, team);
    REQUIRE(held > 0);
    business_home_game(w, team, other, false);
    CHECK(b.gates.back().attendance >= std::min(held, general_seats(w, team)) - 1.0);
    // take over, then set a premium tier: the suites earn differently at another price
    const double suites0 = b.gates.back().suitesM;
    CHECK(season_tickets_take_over(w, team, true).empty());
    CHECK_FALSE(season_tickets_take_over(w, team, true).empty()); // already yours
    CHECK(season_ticket_price(w, team, "club", 1.6).empty());
    CHECK(season_tier_price(w, team, "club") == doctest::Approx(1.6));
    business_home_game(w, team, other, false);
    CHECK(b.gates.back().suitesM != doctest::Approx(suites0));
    CHECK_FALSE(season_ticket_price(w, team, "platinum", 1.2).empty());
    CHECK_FALSE(season_ticket_price(w, team, "club", 9.0).empty());
    // the standard tier is the season price: set before the season it applies at once; in the season it waits
    if (!w.year.weekGames.empty() && w.today < w.year.weekGames.front()) {
        CHECK(season_ticket_price(w, team, "standard", 1.3).empty());
        CHECK(b.seasonPrice == doctest::Approx(1.3));
        double mine = 0;
        CHECK(season_tickets_user_price(w, team, &mine));
        CHECK(mine == doctest::Approx(1.3));
        const int today = w.today;
        w.today = w.year.weekGames.front() + 1;
        CHECK_FALSE(season_ticket_price(w, team, "standard", 1.1).empty());
        w.today = today;
    }
    CHECK(season_tickets_view(w, team).at("setBy") == "you");
    // handed back: the staff keep the premium tiers at the reference again
    CHECK(season_tickets_take_over(w, team, false).empty());
    CHECK(season_tier_price(w, team, "club") == doctest::Approx(1.0));
    CHECK_FALSE(season_tickets_user_price(w, team, nullptr));
}

TEST_CASE("stadium104: the owner dictates a new stadium - news and a letter, tighter ceilings, the parts wait for it")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    REQUIRE(w.stadiums.ready);
    const std::string team = w.L.teams.front().id;
    for (const auto& t : w.L.teams) CHECK(w.stadiums.teams.at(t.id).opened <= w.year.season - 2);
    BusinessState& b = w.teams.at(team).business;
    const double revenue = b.letterRevenueM;
    const int season = w.year.season;
    budget_letter(w, team, revenue, season);
    const auto before = b.ceiling;
    CHECK(stadium_ceiling_mult(w, team) == doctest::Approx(1.0));
    REQUIRE(stadium_announce(w, team, season).empty());
    CHECK(stadium_building(w, team));
    CHECK_FALSE(stadium_announce(w, team, season).empty()); // one build at a time
    const TeamStadium& s = w.stadiums.teams.at(team);
    CHECK(s.buildOpens - s.buildFrom >= 3);
    CHECK(s.buildOpens - s.buildFrom <= 4);
    CHECK(stadium_ceiling_mult(w, team) < 1.0);
    CHECK(stadium_ceiling_mult(w, team) >= 0.85 - 1e-9);
    budget_letter(w, team, revenue, season);
    CHECK(b.ceiling.at("facilities") < before.at("facilities"));
    CHECK(b.ceiling.at("staff") <= before.at("staff"));
    CHECK(b.ceiling.at("players") >= b.floor.at("players")); // never under the cash floor's need
    CHECK(news_of(w, "stadium", team) == 1);
    CHECK(league_events(w, -1, "stadium_announced").size() == 1);
    CHECK_FALSE(facility_quote(w, team, "seat_quality", false).ok);  // stadium parts come with the new stadium
    const bool otherParts = facility_quote(w, team, "practice_field", false).ok || facility_part_level(w, team, "practice_field") == 5;
    CHECK(otherParts); // other groups' parts build as before
    const Json v = stadium_view(w, team);
    CHECK(v.at("build").at("opens").get<int>() == s.buildOpens);
}

TEST_CASE("stadium104: on opening every stadium part rolls upward, the capacity moves, the fans get a fading bump")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.back().id;
    REQUIRE(stadium_announce(w, team, w.year.season).empty());
    std::map<std::string, int> levels;
    for (const auto& [part, fa] : w.teams.at(team).facilities)
        if (w.facilityData.at("subs").at(part).value("group", "") == "stadium") levels[part] = fa.level;
    REQUIRE_FALSE(levels.empty());
    const int opens = w.stadiums.teams.at(team).buildOpens;
    stadium_new_league_year(w, opens);
    CHECK_FALSE(stadium_building(w, team));
    for (const auto& [part, lv] : levels) CHECK(facility_part_level(w, team, part) >= std::min(5, lv + 1));
    const int cap = w.L.team(team).stadium.capacity;
    CHECK(cap >= 50000);
    CHECK(w.stadiums.teams.at(team).opened == opens);
    CHECK(league_events(w, -1, "stadium_opened").size() == 1);
    // the bump: the opening season, fading over three (fanBump 8, 5, 2)
    TeamStadium& s = w.stadiums.teams.at(team);
    s.bumpSeason = w.year.season;
    CHECK(stadium_fan_term(w, team, "hardcore") == doctest::Approx(8.0));
    s.bumpSeason = w.year.season - 2;
    CHECK(stadium_fan_term(w, team, "casual") == doctest::Approx(2.0));
    s.bumpSeason = w.year.season - 3;
    CHECK(stadium_fan_term(w, team, "casual") == doctest::Approx(0.0));
}

TEST_CASE("stadium104: relocation - the owners' vote, the move keeps the club and starts the fans fresh; never your owner")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const auto cities = relocation_cities(w);
    REQUIRE_FALSE(cities.empty());
    for (const auto& c : cities)
        for (const auto& t : w.L.teams) CHECK(t.cityId != c);
    const std::string mover = w.L.teams[3].id, mine = w.L.teams[5].id;
    // the owners vote at the annual meeting: 3/4 needed
    Relocation rel;
    rel.team = mover;
    rel.fromCity = w.L.team(mover).cityId;
    rel.toCity = cities.front();
    rel.season = w.year.season;
    w.stadiums.relocations.push_back(rel);
    stadium_annual_meeting(w);
    const Relocation& voted = w.stadiums.relocations.back();
    CHECK(voted.voted);
    CHECK(voted.need == 24);
    CHECK(voted.yes >= 1);
    CHECK(voted.passed == (voted.yes >= 24));
    CHECK(news_of(w, "relocation", mover) == 1);
    // passed: the move happens at the next league year
    w.stadiums.relocations.back().passed = true;
    const double fansBefore = w.teams.at(mover).business.fanBaseK;
    const std::string nameBefore = w.L.team(mover).name;
    stadium_new_league_year(w, w.year.season + 1);
    CHECK(w.L.team(mover).cityId == cities.front());
    CHECK(w.L.city_of(mover).id == cities.front());
    CHECK(w.stadiums.relocations.back().done);
    CHECK(w.L.team(mover).name == nameBefore); // the name may change later (a rebrand on draft day), never at once
    CHECK(w.brand.teams.at(mover).eras.back().how == "relocation");
    CHECK(w.brand.teams.at(mover).eras.back().from == w.year.season + 1);
    const BusinessState& b = w.teams.at(mover).business;
    CHECK(b.mix.at("casual") > b.mix.at("hardcore")); // the new city's fans: mostly casual
    CHECK(b.tickets.season == -1);                     // holders start fresh at the spring
    (void)fansBefore;
    // your owner never moves you: a passed filing for the club you run is dropped
    w.userTeam = mine;
    Relocation r2;
    r2.team = mine;
    r2.toCity = relocation_cities(w).front();
    r2.season = w.year.season;
    r2.voted = r2.passed = true;
    w.stadiums.relocations.push_back(r2);
    const std::string cityBefore = w.L.team(mine).cityId;
    stadium_new_league_year(w, w.year.season + 2);
    CHECK(w.L.team(mine).cityId == cityBefore);
    CHECK_FALSE(w.stadiums.relocations.back().passed);
}

TEST_CASE("stadium104: Commissioner mode moves any club now, yours included, with an owner's move's results")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.front().id;
    w.userTeam = team;
    CHECK_FALSE(commissioner_relocate(w, team, "no-such-city").empty());
    CHECK_FALSE(commissioner_relocate(w, team, w.L.teams.back().cityId).empty()); // a city in use
    const std::string city = relocation_cities(w).front();
    CHECK(commissioner_relocate(w, team, city).empty());
    CHECK(w.L.team(team).cityId == city);
    CHECK(w.committee.commissionerMode);
    CHECK(w.stadiums.relocations.back().commissioner);
    CHECK(league_events(w, -1, "relocated").size() == 1);
    // the city is taken now
    const auto left = relocation_cities(w);
    CHECK(std::find(left.begin(), left.end(), city) == left.end());
}

TEST_CASE("budget news103: the biggest moves against the league's, in words with a reason, a few a season")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const int season = w.year.season;
    for (const auto& t : w.L.teams) {
        BusinessState& b = w.teams.at(t.id).business;
        b.letterSeason = season;
        b.prevTotalM = 100;
        b.lastTotalM = 100;
    }
    const std::string up = w.L.teams[1].id, down = w.L.teams[2].id;
    w.teams.at(up).business.lastTotalM = 130;
    w.teams.at(down).business.lastTotalM = 75;
    w.teams.at(w.L.teams[4].id).business.lastTotalM = 104; // under the threshold: no story
    const std::size_t n0 = w.news.size();
    budget_news(w, season);
    CHECK(news_of(w, "budget") == 2);
    for (std::size_t i = n0; i < w.news.size(); ++i) {
        const NewsItem& n = w.news[i];
        CHECK(n.headline.find('$') == std::string::npos); // words, not numbers
        if (n.team == up) CHECK(n.headline.find("bigger budget") != std::string::npos);
        if (n.team == down) CHECK(n.headline.find("tightens the purse strings") != std::string::npos);
    }
    // only the biggest few make it
    for (std::size_t i = 0; i < 12; ++i) w.teams.at(w.L.teams[i].id).business.lastTotalM = 140 + static_cast<double>(i);
    budget_news(w, season);
    CHECK(news_of(w, "budget") == 2 + 6);
    CHECK(w.stadiums.budgetNews.at(season) == 6);
}

TEST_CASE("ribbon106: a big project's opening makes the news; a small one doesn't; groundbreaking for a big stadium project")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.front().id;
    auto& fs = w.teams.at(team).facilities;
    for (auto& [part, fa] : fs) { fa.level = 3; fa.clockDay = w.today; }
    w.teams.at(team).business.budget["facilities"] = 500;
    w.teams.at(team).business.ceiling["facilities"] = 500;
    // a small one: restrooms 3 -> 4
    REQUIRE(facility_upgrade(w, team, "restrooms").empty());
    // a big one: club seating 4 -> 5 (a large stadium part's top step)
    fs.at("club_seating").level = 4;
    REQUIRE(facility_upgrade(w, team, "club_seating").empty());
    CHECK(news_of(w, "facility", team) == 1); // the groundbreaking line
    const int ready = std::max(fs.at("restrooms").readyDay, fs.at("club_seating").readyDay);
    for (; w.today <= ready; ++w.today) facilities_daily(w);
    CHECK(facility_part_level(w, team, "club_seating") == 5);
    int ribbons = 0;
    for (const auto& n : w.news) ribbons += n.kind == "facility" && n.team == team && n.headline.find("Ribbon cut") != std::string::npos;
    CHECK(ribbons == 1);
}
