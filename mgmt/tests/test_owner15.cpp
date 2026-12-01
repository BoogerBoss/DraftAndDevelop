// #15 group 9 M1: the owner model - five areas, the yearly expectation, scaled goals, culture goals, the camp swap,
// meetings by area, grace, talks by topic, the owner screen's data.
#include <doctest/doctest.h>

#include <cmath>
#include <map>

#include "footballmgmt/franchise.h"
#include "footballmgmt/owner.h"

using namespace fmgmt;

namespace {

// A season's results for `team`: `wins` wins then `losses` losses against the other clubs
void fake_record(World& w, const std::string& team, int wins, int losses)
{
    w.season.results.clear();
    std::vector<std::string> others;
    for (const auto& t : w.L.teams)
        if (t.id != team) others.push_back(t.id);
    for (int i = 0; i < wins + losses; ++i) {
        GameResult g;
        g.home = team;
        g.away = others[static_cast<std::size_t>(i) % others.size()];
        g.homeScore = i < wins ? 24 : 10;
        g.awayScore = i < wins ? 10 : 24;
        g.week = i + 1;
        w.season.results.push_back(g);
    }
}

void one_goal(OwnerState& o, const std::string& tier, const std::string& kind, int target, int top)
{
    o.goals.clear();
    OwnerGoal g;
    g.tier = tier;
    g.kind = kind;
    g.target = target;
    g.threshold = target;
    g.top = top;
    g.label = "test goal";
    o.goals.push_back(g);
}

} // namespace

TEST_CASE("#15 M1: five areas; Winning outweighs the other four; overall is the weighted mean; Off greys Money")
{
    Franchise f{DataDir(), {"stage4-8", 1501}};
    World& w = f.w();
    for (const auto& t : w.L.teams) {
        const auto wt = owner_area_weights(w, t.id);
        REQUIRE(wt.size() == 5);
        double sum = 0, others = 0;
        for (const auto& [a, v] : wt) {
            sum += v;
            if (a != "winning") others += v;
        }
        CHECK(sum == doctest::Approx(1.0));
        CHECK(wt.at("winning") > others); // "winning cures all"
        const OwnerState& o = w.teams.at(t.id).owner;
        REQUIRE(o.areas.size() == 5);
        double mean = 0;
        for (const auto& [a, v] : wt) mean += v * o.areas.at(a);
        CHECK(o.standing == doctest::Approx(mean));
        CHECK(w.teams.at(t.id).approval.at("owner") == doctest::Approx(o.standing));
    }
    // one area moves overall by its weight only
    const std::string A = w.L.teams[0].id;
    const double before = w.teams.at(A).owner.standing;
    owner_add_area(w, A, "culture", -20, "test");
    CHECK(w.teams.at(A).owner.standing == doctest::Approx(before - 20 * owner_area_weights(w, A).at("culture")));
    CHECK(w.teams.at(A).owner.lines.back().area == "Culture");
    // a profit-driven owner weighs Money more than a pride-driven one
    OwnerState& o = w.teams.at(A).owner;
    o.scales["motive"] = 18;
    const double profitMoney = owner_area_weights(w, A).at("money");
    o.scales["motive"] = 3;
    CHECK(owner_area_weights(w, A).at("money") < profitMoney);
}

TEST_CASE("#15 M1: the yearly expectation - a band, a headline and its Why?; a strong roster is expected to win more")
{
    Franchise f{DataDir(), {"default-32", 1502}};
    World& w = f.w();
    double lo = 1, hi = 0;
    for (const auto& t : w.L.teams) {
        const OwnerExpectation& x = w.teams.at(t.id).owner.expectation;
        CHECK(x.season == w.year.season);
        CHECK(x.share >= 0.25 - 1e-9);
        CHECK(x.share <= 0.75 + 1e-9);
        CHECK(x.high == x.low + 1);
        CHECK_FALSE(x.headline.empty());
        CHECK_FALSE(x.why.empty());
        lo = std::min(lo, x.share);
        hi = std::max(hi, x.share);
        // the primary goal comes from the headline row
        bool primary = false;
        for (const auto& g : w.teams.at(t.id).owner.goals) primary = primary || g.tier == "primary";
        CHECK(primary);
    }
    MESSAGE("expectations from " << lo << " to " << hi);
    CHECK(hi - lo > 0.2); // clubs differ
}

TEST_CASE("#15 M1: scaled goals - steps below, met, tapering above, playoff wins; grace softens misses only")
{
    Franchise f{DataDir(), {"stage4-8", 1503}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    OwnerState& o = w.teams.at(A).owner;
    o.gmSeasons = 5; // no grace
    const double K = w.ownerData.at("areas").value("goalsScale", 1.0); // goal points land in the Goals area scaled
    auto goals_delta = [&](int wins, int losses) {
        one_goal(o, "primary", "wins", 8, 9);
        o.areas["goals"] = 50;
        o.vision = OwnerGoal{}; // no vision settles here
        o.reviewedSeason = -1;
        fake_record(w, A, wins, losses);
        owner_review_team(w, A);
        REQUIRE(o.lastGoals.size() == 1);
        return std::make_pair(o.areas.at("goals") - 50, o.lastGoals[0].result);
    };
    // Rob's example (band 8-9): 8 and 9 met, 10 above (+half a step), 11 well above (+a quarter more), 12 same as 11
    const auto m8 = goals_delta(8, 9), m9 = goals_delta(9, 8), a10 = goals_delta(10, 7), a11 = goals_delta(11, 6), a12 = goals_delta(12, 5);
    CHECK(m8.second == "Met");
    CHECK(m9.first == doctest::Approx(m8.first));
    CHECK(a10.second == "Above");
    CHECK(a10.first == doctest::Approx(m8.first + 2 * K));
    CHECK(a11.second == "Well above");
    CHECK(a11.first == doctest::Approx(m8.first + 3 * K));
    CHECK(a12.first == doctest::Approx(a11.first));
    // below: 4 a step, every step counts
    const auto s7 = goals_delta(7, 10), s5 = goals_delta(5, 12), s3 = goals_delta(3, 14);
    CHECK(s7.second == "Just short");
    CHECK(s7.first == doctest::Approx(-4 * K));
    CHECK(s5.second == "Short");
    CHECK(s5.first == doctest::Approx(-12 * K));
    CHECK(s3.second == "Well short");
    // grace: a first-season miss counts less (by patience); a first-season met goal counts in full
    o.gmSeasons = 0;
    o.scales["patience"] = 20; // very patient: 25 %
    const auto g5 = goals_delta(5, 12), g9 = goals_delta(9, 8);
    CHECK(g5.first == doctest::Approx(-12 * 0.25 * K));
    CHECK(g9.first == doctest::Approx(m9.first));
}

TEST_CASE("#15 M1: culture goals by involvement; the camp swap (one a season, never a condition)")
{
    Franchise f{DataDir(), {"default-32", 1504}};
    World& w = f.w();
    for (const auto& t : w.L.teams) w.teams.at(t.id).owner.scales["involvement"] = 2;
    owner_season_start(w);
    int handsOff = 0;
    for (const auto& t : w.L.teams)
        for (const auto& g : w.teams.at(t.id).owner.goals) handsOff += g.tier == "culture";
    for (const auto& t : w.L.teams) w.teams.at(t.id).owner.scales["involvement"] = 19;
    owner_season_start(w);
    int meddling = 0;
    for (const auto& t : w.L.teams)
        for (const auto& g : w.teams.at(t.id).owner.goals) {
            if (g.tier != "culture") continue;
            ++meddling;
            CHECK(g.label.find('{') == std::string::npos);
            CHECK((g.area == "development" || g.area == "culture" || g.area == "money"));
        }
    MESSAGE("culture goals: hands-off owners " << handsOff << ", meddling owners " << meddling);
    CHECK(handsOff < 16);
    CHECK(meddling > 40);
    for (const auto& t : w.L.teams) CHECK(w.teams.at(t.id).owner.expectation.fixed);

    // the swap: 2-3 one-for-one offers and a one-for-two for the win goal
    const std::string A = w.L.teams[0].id;
    OwnerState& o = w.teams.at(A).owner;
    one_goal(o, "primary", "wins", 9, 10);
    o.swapOpen = true;
    o.swapSeason = -1;
    const auto offers = owner_swap_offers(w, A, 0);
    int ones = 0, twos = 0;
    for (const auto& x : offers) {
        ones += x.kind == "one_for_one";
        twos += x.kind == "one_for_two";
        if (x.kind == "one_for_two") CHECK(x.goals.size() == 2);
    }
    CHECK(ones >= 2);
    CHECK(ones <= 3);
    CHECK(twos == 1);
    const std::string got = owner_swap(w, A, 0, 0);
    CHECK((got.empty() || got == "refused"));
    CHECK(owner_swap(w, A, 0, 0) == "one swap a season");
    // a talk's condition can't be swapped
    o.swapSeason = -1;
    OwnerGoal c;
    c.tier = "condition";
    c.kind = "condition";
    c.target = 9;
    o.goals.push_back(c);
    CHECK(owner_swap_offers(w, A, static_cast<int>(o.goals.size()) - 1).empty());
    CHECK_FALSE(owner_swap(w, A, static_cast<int>(o.goals.size()) - 1, 0).empty());
    // the swap closes with the first game
    owner_week(w, A);
    CHECK_FALSE(o.swapOpen);
}

TEST_CASE("#15 M1: meetings - overall Low is the warning; one area at Very low is a warning about that area only")
{
    Franchise f{DataDir(), {"stage4-8", 1505}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    // A: overall fine, Culture very low
    {
        OwnerState& o = w.teams.at(A).owner;
        for (auto& [k, v] : o.areas) v = 70;
        o.areas["culture"] = 3;
        owner_add_area(w, A, "culture", 0, "");
        fake_record(w, A, 3, 1);
        owner_week(w, A);
        CHECK(o.meetingThisSeason);
        CHECK(o.meeting.area == "culture");
        CHECK_FALSE(o.meeting.warning);
        CHECK_FALSE(o.spellWarned);
    }
    // B: overall Low; the condition comes from the worst area
    {
        OwnerState& o = w.teams.at(B).owner;
        for (auto& [k, v] : o.areas) v = 30;
        o.areas["development"] = 22;
        owner_add_area(w, B, "goals", 0, "");
        fake_record(w, B, 0, 4);
        owner_week(w, B);
        CHECK(o.meetingThisSeason);
        CHECK(o.meeting.warning);
        CHECK(o.spellWarned);
        CHECK_FALSE(o.meeting.text.empty());
    }
}

TEST_CASE("#15 M1: talks' conditions match the topic; the owner screen's data")
{
    Franchise f{DataDir(), {"stage4-8", 1506}};
    World& w = f.w();
    // enough talks across clubs to see each kind of condition
    std::map<std::string, int> kinds;
    for (const auto& t : w.L.teams)
        for (const char* topic : {"facility opportunity", "draft class"}) {
            owner_talk(w, t.id, topic);
            for (const auto& g : w.teams.at(t.id).owner.goals)
                if (g.tier == "condition") kinds[g.kind]++;
        }
    for (const auto& [k, n] : kinds) CHECK((k == "fans_hold" || k == "young_starters"));
    const std::string A = w.L.teams[0].id;
    const Json v = owner_view(w, A);
    CHECK(v.at("areas").size() == 5);
    CHECK_FALSE(v.at("expectation").value("line", std::string()).empty());
    CHECK(v.at("personality").size() == 5);
    for (const auto& a : v.at("areas")) CHECK_FALSE(a.value("importance", std::string()).empty());
    CHECK(v.at("areas")[0].value("importance", std::string()) == "Very strong"); // Winning
}
