// #74 tendencies, management side: 1-20, seeded as odds (never from ratings), about one player in four against type,
// style labels from tendencies only, drift of at most a step, the game plan's lean by coachability and preparation,
// scheme fit by style.
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/franchise.h"
#include "footballmgmt/tendencies.h"

using namespace fmgmt;

TEST_CASE("#74 A1-A3 tendencies are 1-20, seeded from personality and body; about one in four against type")
{
    Franchise f(DataDir(), {"default-32", 2027});
    const World& w = f.w();
    const Json& T = w.dir.cached("players/tendencies.json");
    int players = 0, against = 0;
    double boldHi = 0, boldLo = 0;
    int nHi = 0, nLo = 0;
    const int comp = w.pd.trait("competitiveness"), ego = w.pd.trait("ego"), agg = w.pd.tendency("aggression");
    for (const auto& p : w.st.players) {
        if (p.status != Status::Roster) continue;
        for (int t : p.tendencies) { CHECK(t >= 1); CHECK(t <= 20); }
        CHECK_FALSE(p.bg.collegeScheme.empty());
        ++players;
        against += against_type(w.pd, T, p);
        const int bold = p.personality[static_cast<std::size_t>(comp)] + p.personality[static_cast<std::size_t>(ego)];
        if (bold >= 30) { boldHi += p.tendencies[static_cast<std::size_t>(agg)]; ++nHi; }
        if (bold <= 14) { boldLo += p.tendencies[static_cast<std::size_t>(agg)]; ++nLo; }
    }
    REQUIRE(nHi > 10);
    REQUIRE(nLo > 10);
    CHECK(boldHi / nHi > boldLo / nLo + 2.0);
    const double share = static_cast<double>(against) / players;
    MESSAGE("against type: " << share);
    CHECK(share > 0.12);
    CHECK(share < 0.40);
}

TEST_CASE("#74 never from ratings: the same personality and body give the same lean whatever his skill")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    const World& w = f.w();
    const Json& T = w.dir.cached("players/tendencies.json");
    Player p;
    for (const auto& q : w.st.players)
        if (q.group == "QB" && q.status == Status::Roster) { p = q; break; }
    REQUIRE_FALSE(p.id.empty());
    Player skilled = p;
    const int spd = w.pd.rating("speed");
    for (std::size_t r = 0; r < skilled.ratings.size(); ++r)
        if (static_cast<int>(r) != spd) skilled.ratings[r] = 99; // every skill rating maxed (speed is his body)
    for (std::size_t i = 0; i < w.pd.tendencies.size(); ++i)
        CHECK(tendency_lean(w.pd, T, p, static_cast<int>(i)) == doctest::Approx(tendency_lean(w.pd, T, skilled, static_cast<int>(i))));
}

TEST_CASE("#74 A6 style labels from tendencies only")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    const World& w = f.w();
    const Json& T = w.dir.cached("players/tendencies.json");
    std::vector<int> t(w.pd.tendencies.size(), 10);
    CHECK(style_label(w.pd, T, "QB", t) == "Pocket passer");
    t[static_cast<std::size_t>(w.pd.tendency("throws_deep"))] = 18;
    t[static_cast<std::size_t>(w.pd.tendency("aggression"))] = 15;
    CHECK(style_label(w.pd, T, "QB", t) == "Gunslinger");
    std::vector<int> s(w.pd.tendencies.size(), 10);
    s[static_cast<std::size_t>(w.pd.tendency("scramble"))] = 19;
    CHECK(style_label(w.pd, T, "QB", s) == "Scrambler");
}

TEST_CASE("#74 A5 the game plan's lean: a coachable player under a great preparer follows further")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    Player* qb = nullptr;
    for (auto& p : w.st.players)
        if (p.teamId == team && p.group == "QB" && p.status == Status::Roster) { qb = &p; break; }
    REQUIRE(qb);
    const int i = w.pd.tendency("throws_deep");
    qb->tendencies[static_cast<std::size_t>(i)] = 10;
    w.teams.at(team).planDials.qb = 3;
    const int coach = w.pd.trait("coachability"), ego = w.pd.trait("ego");
    qb->personality[static_cast<std::size_t>(ego)] = 10;
    qb->personality[static_cast<std::size_t>(coach)] = 20;
    const int follows = effective_tendency(w, team, *qb, "throws_deep");
    qb->personality[static_cast<std::size_t>(coach)] = 1;
    const int resists = effective_tendency(w, team, *qb, "throws_deep");
    CHECK(follows > resists);
    CHECK(follows <= 13);
    CHECK(resists >= 10);
    // throw away moves the other way under "Take shots"
    qb->personality[static_cast<std::size_t>(coach)] = 20;
    qb->tendencies[static_cast<std::size_t>(w.pd.tendency("throw_away"))] = 10;
    CHECK(effective_tendency(w, team, *qb, "throw_away") < 10);
    w.teams.at(team).planDials.qb = 0;
    CHECK(effective_tendency(w, team, *qb, "throws_deep") == 10);
}

TEST_CASE("#74 A4 drift: at most one step a season")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    std::map<std::string, std::vector<int>> before;
    for (const auto& p : w.st.players) before[p.id] = p.tendencies;
    tendencies_season_end(w);
    int moved = 0;
    for (const auto& p : w.st.players) {
        auto it = before.find(p.id);
        if (it == before.end() || it->second.size() != p.tendencies.size()) continue;
        for (std::size_t i = 0; i < p.tendencies.size(); ++i) {
            CHECK(std::abs(p.tendencies[i] - it->second[i]) <= 1);
            moved += p.tendencies[i] != it->second[i];
        }
    }
    CHECK(moved > 0);
}

TEST_CASE("#74 A7 scheme fit by style: an Air Raid team values a deep thrower more")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    const std::string team = w.L.teams[0].id;
    w.teams.at(team).offScheme = "air_raid";
    Player* qb = nullptr;
    for (auto& p : w.st.players)
        if (p.teamId == team && p.group == "QB" && p.status == Status::Roster) { qb = &p; break; }
    REQUIRE(qb);
    qb->tendencies[static_cast<std::size_t>(w.pd.tendency("throws_deep"))] = 18;
    const double deep = style_fit_points(w, team, *qb);
    qb->tendencies[static_cast<std::size_t>(w.pd.tendency("throws_deep"))] = 3;
    const double check = style_fit_points(w, team, *qb);
    CHECK(deep > check);
}
