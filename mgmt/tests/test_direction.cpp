// #80 team direction: the five directions' weights replace the lean; AI teams pick with the extremes rare; your
// direction and its staff suggestion; the hooks (depth chart, owner, fans, mood, deadline); flip-flopping noticed.
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/depth.h"
#include "footballmgmt/direction.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/valuation.h"

using namespace fmgmt;

TEST_CASE("#80 every AI team has a direction from day one; the extremes are rare")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 2);
    std::map<std::string, int> n;
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        INFO(t.id);
        CHECK(is_direction(w, tf.direction));
        CHECK(is_direction(w, tf.directionRead));
        ++n[tf.direction];
    }
    CHECK(n["win_now"] <= 3);
    CHECK(n["blow_it_up"] <= 3);
    CHECK(n.size() >= 3); // a mix
}

TEST_CASE("#80 the direction's horizon weights replace the lean: Win now values this season, Blow it up the future")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 2);
    const std::string team = w.L.teams[0].id;
    REQUIRE(set_direction(w, team, "win_now").empty());
    const auto now = horizon_weights(w, team);
    REQUIRE(set_direction(w, team, "blow_it_up").empty());
    const auto later = horizon_weights(w, team);
    CHECK(now[0] + now[1] > later[0] + later[1] + 0.3);
    CHECK(later[3] > now[3]);
    // a young prospect is worth relatively more to the Blow it up team than a veteran is
    const Player* young = nullptr;
    const Player* vet = nullptr;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        if (!young || p->age < young->age) young = p;
        if (p->age >= 30 && (!vet || p->overall > vet->overall)) vet = p;
    }
    REQUIRE(young);
    REQUIRE(vet);
    const double blowRatio = w.value(*young, team) - w.value(*vet, team);
    REQUIRE(set_direction(w, team, "win_now").empty());
    w.new_serial(); // (value caches by day and serial)
    const double winRatio = w.value(*young, team) - w.value(*vet, team);
    CHECK(blowRatio > winRatio);
    CHECK(!set_direction(w, team, "tank").empty());
}

TEST_CASE("#80 your direction: the staff suggest one with a reason; flip-flopping is noticed")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    w.userTeam = w.L.teams[2].id;
    f.run_until(w.year.start + 2);
    const std::string me = w.userTeam;
    CHECK(w.teams.at(me).direction.empty()); // the AI doesn't pick yours
    const DirectionSuggestion s = suggest_direction(w, me);
    CHECK(is_direction(w, s.id));
    CHECK(s.reason.find(':') != std::string::npos);
    const int flips = w.directionFlipFlops;
    REQUIRE(set_direction(w, me, "contending").empty()); // the first: no change counted
    REQUIRE(set_direction(w, me, "retool").empty());     // one change: fine
    CHECK(w.directionFlipFlops == flips);
    const double standing = w.teams.at(me).owner.standing;
    REQUIRE(set_direction(w, me, "contending").empty()); // back again: "no plan"
    CHECK(w.directionFlipFlops == flips + 1);
    CHECK(w.teams.at(me).owner.standing < standing);
    CHECK(w.teams.at(me).directionRead == "contending"); // yours is public
}

TEST_CASE("#80 hooks: a declared rebuild buys the owner's patience, costs veterans' mood, starts young players, sells at the deadline")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[1] - 3);
    const std::string team = w.L.teams[3].id;
    REQUIRE(set_direction(w, team, "contending").empty());
    const double contend = direction_loss_scale(w, team);
    CHECK(direction_buyer(w, team));
    REQUIRE(set_direction(w, team, "rebuild").empty());
    CHECK(direction_loss_scale(w, team) < contend);
    CHECK(direction_fan_shield(w, team) < 1.0);
    CHECK(direction_seller(w, team));
    CHECK(!direction_buyer(w, team));
    // veterans got the rebuild reason, young players theirs
    int vets = 0, young = 0;
    for (const Player* p : w.on_team(team, Status::Roster))
        for (const auto& r : w.file(p->id).mood) {
            vets += r.kind == "direction_vet";
            young += r.kind == "direction_young";
        }
    CHECK(vets > 0);
    CHECK(young > 0);
    // a young player gets the start bonus, a veteran doesn't
    for (const Player* p : w.on_team(team, Status::Roster)) {
        if (p->age <= 25) CHECK(direction_young_bonus(w, team, *p) > 0);
        if (p->age >= 26) CHECK(direction_young_bonus(w, team, *p) == 0);
    }
    build_depth_chart(w, team);
}
