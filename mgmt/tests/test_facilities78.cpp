#include <doctest/doctest.h>

#include "footballmgmt/budget.h"
#include "footballmgmt/facilities.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

// #78 facilities (group 9 M4)

TEST_CASE("facilities78: groups and parts, the old five types migrate, the effects read the old way at Good")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.front().id;
    const auto& fs = w.teams.at(team).facilities;
    CHECK(fs.size() == w.facilityData.at("subs").size());
    CHECK(fs.size() >= 30);
    for (const auto& [part, fa] : fs) {
        CHECK(fa.level >= 1);
        CHECK(fa.level <= 5);
        CHECK(fa.project.empty());
    }
    // migration: a league from before #78 keeps each old type's level on the part it became
    auto& mine = w.teams.at(team).facilities;
    mine.clear();
    mine["training"].level = 5;
    mine["medical"].level = 1;
    mine["film"].level = 4;
    mine["strength"].level = 2;
    mine["amenities"].level = 5;
    init_facilities(w);
    CHECK(facility_part_level(w, team, "practice_field") == 5);
    CHECK(facility_part_level(w, team, "medical_centre") == 1);
    CHECK(facility_part_level(w, team, "team_rooms") == 4);
    CHECK(facility_part_level(w, team, "weight_room") == 2);
    CHECK(facility_part_level(w, team, "locker_room") == 5);
    CHECK(facility_part_level(w, team, "luxury_boxes") == 5);
    CHECK_FALSE(w.teams.at(team).facilities.count("training"));
    // every part at Good: the old readers see the old middle (no change from before #78)
    for (auto& [part, fa] : w.teams.at(team).facilities) fa.level = 3;
    CHECK(facility_effect(w, team, "training") == doctest::Approx(0.0));
    CHECK(facility_effect(w, team, "medical") == doctest::Approx(0.0));
    CHECK(facility_effect(w, team, "film") == doctest::Approx(1.0));
    CHECK(facility_effect(w, team, "strength") == doctest::Approx(0.9));
    CHECK(facility_effect(w, team, "amenities") == doctest::Approx(0.0));
    // F3: each step does less than the one before it at the top
    auto dev = [&](int lv) { w.teams.at(team).facilities.at("practice_field").level = lv; return facility_effect(w, team, "training"); };
    CHECK(dev(4) - dev(3) > dev(5) - dev(4));
    CHECK(dev(5) > dev(4));
    CHECK(dev(1) < dev(2));
    CHECK(facility_value(w, team, "fans", "family") == doctest::Approx(0.0)); // Good is the middle: no effect either way
    for (auto& [part, fa] : w.teams.at(team).facilities) fa.level = 5;
    CHECK(facility_value(w, team, "fans", "family") > 0.0);
}

TEST_CASE("facilities78: projects go one step at a time, dearer each step, paid over the build; renovation and ageing")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.back().id;
    auto& fs = w.teams.at(team).facilities;
    for (auto& [part, fa] : fs) fa.level = 3;
    // plenty of room in Facilities for the test
    w.teams.at(team).business.budget["facilities"] = 500;
    w.teams.at(team).business.ceiling["facilities"] = 500;
    const FacilityQuote q3 = facility_quote(w, team, "medical_centre", false);
    fs.at("medical_centre").level = 4;
    const FacilityQuote q4 = facility_quote(w, team, "medical_centre", false);
    fs.at("medical_centre").level = 3;
    REQUIRE(q3.ok);
    CHECK(q4.costM > q3.costM);
    CHECK(q4.weeks >= q3.weeks);
    CHECK(facility_quote(w, team, "restrooms", false).weeks < q3.weeks); // a small part builds faster
    CHECK_FALSE(buy_facility_level(w, team, "medical_centre", 5).empty()); // no jumps
    const double before = facilities_committed_m(w, team);
    REQUIRE(facility_upgrade(w, team, "medical_centre").empty());
    CHECK(facilities_committed_m(w, team) > before);           // this year's share is committed now
    CHECK(facility_part_level(w, team, "medical_centre") == 3); // works at its old level while built
    CHECK_FALSE(facility_upgrade(w, team, "medical_centre").empty()); // one project per part
    const Json v = facilities_view(w, team);
    bool up = false;
    for (const auto& g : v.at("groups"))
        for (const auto& p : g.at("parts"))
            if (p.at("id") == "medical_centre") up = p.at("arrow") == "up";
    CHECK(up);
    const Facility& m = fs.at("medical_centre");
    const int ready = m.readyDay;
    const double cost = m.costM;
    double spent0 = m.spentM;
    for (; w.today <= ready; ++w.today) facilities_daily(w);
    CHECK(facility_part_level(w, team, "medical_centre") == 4);
    CHECK(fs.at("medical_centre").project.empty());
    CHECK(fs.at("medical_centre").spentM - spent0 == doctest::Approx(cost).epsilon(0.001)); // paid in full, over the build
    // ageing: a step every ageYears since the last upgrade or renovation, never below the lowest
    const int ad = static_cast<int>(365.25 * w.facilityData.value("ageYears", 5) + 0.5);
    fs.at("medical_centre").clockDay = w.today - ad;
    fs.at("restrooms").level = 1;
    fs.at("restrooms").clockDay = w.today - ad;
    facilities_year_start(w);
    CHECK(facility_part_level(w, team, "medical_centre") == 3);
    CHECK(facility_part_level(w, team, "restrooms") == 1);
    // the arrow warns a year ahead; a renovation resets the clock
    fs.at("parking").level = 3;
    fs.at("parking").clockDay = w.today - ad + 100;
    bool down = false;
    const Json v2 = facilities_view(w, team);
    for (const auto& g : v2.at("groups"))
        for (const auto& p : g.at("parts"))
            if (p.at("id") == "parking") down = p.at("arrow") == "down";
    CHECK(down);
    REQUIRE(facility_renovate(w, team, "parking").empty());
    const FacilityQuote r = facility_quote(w, team, "medical_centre", true);
    CHECK(r.costM < q3.costM / 4); // renovating is the cheap reset
    for (int d = 0; d < 7 * 4; ++d, ++w.today) facilities_daily(w);
    CHECK(fs.at("parking").clockDay > w.today - 30);
    CHECK(facility_part_level(w, team, "parking") == 3);
}

TEST_CASE("facilities78: upkeep committed first and higher each step; ranks; your club's cash line")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    const std::string team = w.L.teams.front().id;
    auto& fs = w.teams.at(team).facilities;
    // clocks reset: no part ages in this test
    for (auto& [part, fa] : fs) { fa.level = 3; fa.clockDay = w.today; }
    facilities_year_start(w);
    const double good = facilities_committed_m(w, team);
    CHECK(good > 15);
    for (auto& [part, fa] : fs) { fa.level = 4; fa.clockDay = w.today; }
    facilities_year_start(w);
    CHECK(facilities_committed_m(w, team) > good);
    // ranks: the best club is 1, a club at the bottom of everything is last
    for (const auto& t : w.L.teams)
        if (t.id != team)
            for (auto& [part, fa] : w.teams.at(t.id).facilities) fa.level = 2;
    CHECK(facilities_rank(w, team) == 1);
    CHECK(facilities_rank(w, w.L.teams.back().id) > 1);
    CHECK(facilities_rank(w, team, "medical_centre") == 1);
    const Json v = facilities_view(w, team);
    CHECK(v.at("word") == "Excellent");
    CHECK(v.at("groups").size() == 4);
    // your club: a project bigger than Facilities' free money gets the line; nothing starts
    w.userTeam = team;
    w.teams.at(team).business.budget["facilities"] = facilities_committed_m(w, team) + 0.5;
    const std::string err = facility_upgrade(w, team, "practice_field");
    CHECK(err.find("Facilities") != std::string::npos);
    CHECK(fs.at("practice_field").project.empty());
}
