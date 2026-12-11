// #114 AI roster cuts check and #115 AI sense audit: the report's pure pieces (odd shapes at the cut-down,
// worst-to-first divisions, a new head coach's background, team spreads).
#include <doctest/doctest.h>

#include <algorithm>

#include "footballmgmt/sense_soak.h"

using namespace fmgmt;

namespace {

bool has(const std::vector<std::string>& v, const std::string& s)
{
    return std::any_of(v.begin(), v.end(), [&](const std::string& x) { return x.find(s) != std::string::npos; });
}

std::map<std::string, int> mins() { return {{"QB", 2}, {"RB", 3}, {"FB", 1}, {"WR", 5}, {"OL", 8}, {"LB", 4}, {"ST", 3}}; }

} // namespace

TEST_CASE("#114 odd shapes at the cut-down: 1 or 4+ QBs, two healthy kickers, a missing specialist, a group at its minimum")
{
    ShapeCount s;
    s.groups = {{"QB", 3}, {"RB", 4}, {"FB", 1}, {"WR", 6}, {"OL", 9}, {"LB", 5}, {"ST", 3}};
    s.k = s.kHealthy = s.p = s.ls = 1;
    CHECK(shape_odd_moves(s, mins()).empty()); // a normal 53 (one fullback, one of each specialist: not odd)

    s.groups["QB"] = 1;
    CHECK(has(shape_odd_moves(s, mins()), "1 QB"));
    s.groups["QB"] = 4;
    CHECK(has(shape_odd_moves(s, mins()), "4 QBs"));
    s.groups["QB"] = 2;
    CHECK(has(shape_odd_moves(s, mins()), "QB at its minimum"));

    s.groups["QB"] = 3;
    s.k = 2;
    CHECK(shape_odd_moves(s, mins()).empty()); // a second kicker who is hurt is not odd
    s.kHealthy = 2;
    CHECK(has(shape_odd_moves(s, mins()), "2 healthy kickers"));
    s.k = s.kHealthy = 1;
    s.ls = 0;
    CHECK(has(shape_odd_moves(s, mins()), "no long snapper"));
    s.ls = 1;
    s.groups["OL"] = 8;
    const auto o = shape_odd_moves(s, mins());
    CHECK(o.size() == 1);
    CHECK(has(o, "OL at its minimum (8)"));
}

TEST_CASE("#115 area 6: worst-to-first counts a division's last-place team that won it the next season")
{
    const std::map<std::string, std::string> div{{"A", "d1"}, {"B", "d1"}, {"C", "d1"}, {"D", "d1"}, {"E", "d2"}, {"F", "d2"}, {"G", "d2"}, {"H", "d2"}};
    const std::map<std::string, int> prev{{"A", 1}, {"B", 2}, {"C", 3}, {"D", 4}, {"E", 1}, {"F", 2}, {"G", 3}, {"H", 4}};
    std::map<std::string, int> now{{"A", 2}, {"B", 3}, {"C", 4}, {"D", 1}, {"E", 1}, {"F", 2}, {"G", 3}, {"H", 4}};
    CHECK(worst_to_first(div, prev, now) == 1); // D: 4th to 1st
    now = {{"A", 1}, {"B", 2}, {"C", 3}, {"D", 4}, {"E", 2}, {"F", 3}, {"G", 4}, {"H", 1}};
    CHECK(worst_to_first(div, prev, now) == 1); // H
    now = prev;
    CHECK(worst_to_first(div, prev, now) == 0);
}

TEST_CASE("#115 area 8: a new head coach's background is a former head coach, else his last job's coordinator side")
{
    auto job = [](const std::string& role) { CareerJob j; j.role = role; return j; };
    CHECK(hire_background({job("Position coach"), job("Head coach"), job("Offensive coordinator"), job("Head coach")}) == "head coach");
    CHECK(hire_background({job("Position coach"), job("Offensive coordinator"), job("Head coach")}) == "offensive coordinator");
    CHECK(hire_background({job("Defensive coordinator"), job("Head coach")}) == "defensive coordinator");
    CHECK(hire_background({job("Special teams coordinator"), job("Head coach")}) == "other");
    CHECK(hire_background({job("Head coach")}) == "other"); // a first job: nothing before it
    CHECK(hire_background({}) == "other");
}

TEST_CASE("#114 / #115 team spread: min, 10th, median, 90th, max")
{
    std::vector<double> v;
    for (int i = 1; i <= 11; ++i) v.push_back(i);
    const Json s = team_spread(v);
    CHECK(s.at("n").get<int>() == 11);
    CHECK(s.at("min").get<double>() == doctest::Approx(1));
    CHECK(s.at("p10").get<double>() == doctest::Approx(2));
    CHECK(s.at("median").get<double>() == doctest::Approx(6));
    CHECK(s.at("p90").get<double>() == doctest::Approx(10));
    CHECK(s.at("max").get<double>() == doctest::Approx(11));
    CHECK(team_spread({}).at("n").get<int>() == 0);
    CHECK_FALSE(team_spread({}).contains("median"));
}
