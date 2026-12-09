// #87 The room's measures (group 7 G2): chemistry from pairs, buy-in from #5's ties, voices by standing, the Room's
// build-up, the sim hooks, and Part E's points budget.
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/depth.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    std::string team;
    Lab()
    {
        f.run_until(w.year.weekGames[1] - 3);
        team = w.L.teams[0].id;
    }
};

} // namespace

TEST_CASE("#87 A1 the growth curve: steep, continuity pays, backups who only practise grow slowly")
{
    Lab L;
    auto ros = L.w.on_team(L.team, Status::Roster);
    REQUIRE(ros.size() > 4);
    const std::string a = ros[0]->id, b = ros[1]->id;
    LockerRoom& R = L.w.teams.at(L.team).locker;
    L.w.pairGames.erase(a < b ? a + "|" + b : b + "|" + a);
    // practice only, three seasons and this year's camp: about 40-50 %
    R.since[a] = R.since[b] = L.w.today - 3 * 365;
    const double backups = pair_share(L.w, L.team, a, b);
    CHECK(backups > 0.3);
    CHECK(backups < 0.6);
    // starters a full season: about 70 %; two: about 85 %; four: all of it
    R.since[a] = R.since[b] = L.w.today - 365 + 10;
    L.w.pairGames[a < b ? a + "|" + b : b + "|" + a] = {17, L.w.today};
    const double one = pair_share(L.w, L.team, a, b);
    CHECK(one > 0.6);
    CHECK(one < 0.8);
    R.since[a] = R.since[b] = L.w.today - 4 * 365;
    L.w.pairGames[a < b ? a + "|" + b : b + "|" + a] = {4 * 17, L.w.today};
    CHECK(pair_share(L.w, L.team, a, b) > 0.97);
    // a new man: nothing yet
    R.since[a] = L.w.today;
    L.w.pairGames.erase(a < b ? a + "|" + b : b + "|" + a);
    CHECK(pair_share(L.w, L.team, a, b) < 0.05);
}

TEST_CASE("#87 A3 a group turned over reads New or Poor; its players' ratings change runs from about -5 to +3")
{
    Lab L;
    build_all_depth_charts(L.w);
    LockerRoom& R = L.w.teams.at(L.team).locker;
    // everyone on the line just arrived
    std::vector<std::string> line;
    for (const auto& [slot, ids] : L.w.teams.at(L.team).depth.chart.at("base_off"))
        if ((slot == "LT" || slot == "LG" || slot == "C" || slot == "RG" || slot == "RT") && !ids.empty()) line.push_back(ids.front());
    REQUIRE(line.size() == 5);
    for (const auto& id : line) R.since[id] = L.w.today;
    for (auto it = L.w.pairGames.begin(); it != L.w.pairGames.end();) {
        bool hit = false;
        for (const auto& id : line) hit = hit || it->first.find(id) != std::string::npos;
        it = hit ? L.w.pairGames.erase(it) : std::next(it);
    }
    for (const auto& g : chemistry_groups(L.w, L.team))
        if (g.id == "line") {
            const std::string word = chemistry_word(L.w, g.share, g.fresh);
            MESSAGE("line " << g.share << " " << word);
            CHECK((word == "New" || word == "Poor"));
        }
    const double d = chemistry_rating_delta(L.w, L.team, *L.w.player(line[0]));
    CHECK(d < -3);
    CHECK(d >= -5);
}

TEST_CASE("#87 B buy-in reads his ties with the head coach and you; P41's coaching pull and freelancing follow it")
{
    Lab L;
    auto ros = L.w.on_team(L.team, Status::Roster);
    Player& p = *ros[5];
    const std::string dm = decision_maker(L.w, L.team);
    std::string hc;
    for (const auto& s : L.w.st.staff)
        if (s.teamId == L.team && s.role == "Head coach") hc = s.id;
    REQUIRE_FALSE(hc.empty());
    L.w.ties.erase(p.id + "|" + hc);
    L.w.ties.erase(p.id + "|" + dm);
    CHECK(player_buy_in_score(L.w, p) == doctest::Approx(0));
    CHECK(coaching_buy_in_factor(L.w, p) == doctest::Approx(1.0));
    CHECK(freelance_odds(L.w, p) == doctest::Approx(0));
    tie_reason(L.w, p.id, hc, "test", -80, "thinks he's clueless");
    tie_reason(L.w, p.id, dm, "test", -80, "cut his friend");
    CHECK(player_buy_in_score(L.w, p) < -50);
    CHECK(coaching_buy_in_factor(L.w, p) < 0.7);
    CHECK(freelance_odds(L.w, p) > 0.5);
    CHECK(buy_in_rating_delta(L.w, p) < 0);
    // loafing: morale, never at professionalism 14+
    p.personality[static_cast<std::size_t>(L.w.pd.trait("professionalism"))] = 16;
    for (int i = 0; i < 8; ++i) add_mood_reason(L.w, p.id, "promise_broken", "test");
    CHECK(loaf_odds(L.w, p) == doctest::Approx(0));
}

TEST_CASE("#87 C voices: tiers by thresholds, at most three Team leaders, never a rookie")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    f.run_until(w.year.weekGames[3]);
    int leaders = 0, rookieLeaders = 0, teams = 0, fewLeaders = 0;
    for (const auto& t : w.L.teams) {
        ++teams;
        locker_tiers(w, t.id);
        int n = 0;
        for (const Player* p : w.on_team(t.id, Status::Roster))
            if (tier_of(w, t.id, p->id) == "leader") {
                ++n;
                rookieLeaders += p->yearsPro <= 0;
            }
        CHECK(n <= 3);
        leaders += n;
        fewLeaders += n <= 1;
    }
    MESSAGE("leaders " << leaders << " over " << teams << " teams; teams with one or none " << fewLeaders);
    CHECK(rookieLeaders == 0);
    CHECK(leaders > 0);
}

TEST_CASE("#87 D the Room: an extreme takes weeks of both measures past the line, and it's sticky")
{
    Lab L;
    LockerRoom& R = L.w.teams.at(L.team).locker;
    R.atmosphere = "Calm";
    R.extremeWeeks = 0;
    const std::string dm = decision_maker(L.w, L.team);
    std::string hc;
    for (const auto& s : L.w.st.staff)
        if (s.teamId == L.team && s.role == "Head coach") hc = s.id;
    for (const Player* p : L.w.on_team(L.team, Status::Roster)) {
        tie_reason(L.w, p->id, dm, "test", -90, "test");
        tie_reason(L.w, p->id, hc, "test", -90, "test");
        for (int i = 0; i < 6; ++i) add_mood_reason(L.w, p->id, "promise_broken", "test");
    }
    room_week(L.w, L.team);
    CHECK(R.atmosphere != "Toxic"); // one bad week is not enough
    int weeks = 1;
    while (R.atmosphere != "Toxic" && weeks < 12) { room_week(L.w, L.team); ++weeks; }
    CHECK(R.atmosphere == "Toxic");
    CHECK(weeks >= 6);
    CHECK(room_reason_scale(L.w, L.team, -1.0) == doctest::Approx(2.0)); // inside Toxic bad news counts double
    // audit F2 (person-bible, The room): Toxic costs about 6-8 points a game, Electric adds 2-3
    CHECK(room_points(L.w, L.team) == doctest::Approx(-7));
    R.atmosphere = "Electric";
    CHECK(room_points(L.w, L.team) == doctest::Approx(2.5));
    R.atmosphere = "Calm";
    CHECK(room_points(L.w, L.team) == doctest::Approx(0));
}

TEST_CASE("#87 E the points budget: chemistry about -2 to +1 a side, buy-in about -3 to +1")
{
    Lab L;
    const double pps = L.w.placeholder.pointsPerStrength;
    (void)pps;
    const Json& P = L.w.roomData.at("pairs").at("points");
    const double chemWorst = P.at("offence")[0].get<double>() + P.at("defence")[0].get<double>();
    const double chemBest = P.at("offence")[1].get<double>() + P.at("defence")[1].get<double>();
    CHECK(chemWorst == doctest::Approx(-4)); // a brand-new team
    CHECK(chemBest == doctest::Approx(2));
    // buy-in at its extremes, measured through the functions the games use
    const std::string dm = decision_maker(L.w, L.team);
    std::string hc;
    for (const auto& s : L.w.st.staff)
        if (s.teamId == L.team && s.role == "Head coach") hc = s.id;
    for (const Player* p : L.w.on_team(L.team, Status::Roster)) {
        L.w.ties.erase(p->id + "|" + dm);
        L.w.ties.erase(p->id + "|" + hc);
        tie_reason(L.w, p->id, dm, "test", -100, "test");
        tie_reason(L.w, p->id, hc, "test", -100, "test");
    }
    CHECK(buy_in_points(L.w, L.team) == doctest::Approx(-3));
    for (const Player* p : L.w.on_team(L.team, Status::Roster)) {
        L.w.ties.erase(p->id + "|" + dm);
        L.w.ties.erase(p->id + "|" + hc);
        tie_reason(L.w, p->id, dm, "test", 100, "test");
        tie_reason(L.w, p->id, hc, "test", 100, "test");
    }
    CHECK(buy_in_points(L.w, L.team) == doctest::Approx(1));
}

TEST_CASE("#87 a season: groups gel, buy-in moves with results, the room has words [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    f.run_until(w.year.weekGames.back());
    int words = 0;
    for (const auto& t : w.L.teams) {
        const auto g = chemistry_groups(w, t.id);
        CHECK(g.size() == 9);
        for (const auto& c : g) words += !chemistry_word(w, c.share, c.fresh).empty();
        CHECK_FALSE(w.teams.at(t.id).locker.atmosphere.empty());
        const double s = chemistry_strength(w, t.id);
        CHECK(std::abs(s * w.placeholder.pointsPerStrength) < 8.0);
    }
    CHECK(words > 0);
}
