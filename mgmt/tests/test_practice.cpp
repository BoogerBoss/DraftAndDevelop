// MG25: practice weeks, limits, rust, individual training / retraining, offseason programme, camp (Topic 4 B).
#include <doctest/doctest.h>

#include "footballmgmt/franchise.h"
#include "footballmgmt/practice.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2525}};
    World& w = f.w();
    std::string A = w.L.teams[0].id;
};

} // namespace

TEST_CASE("practice: plans follow the rules' full-pads limits; the AI rests a tired team")
{
    Lab L;
    const auto plan = plan_practice_week(L.w, L.A, 1);
    CHECK(plan.size() == 6);
    CHECK(check_practice_plan(L.w, L.A, plan, 1).empty());
    // the season cap: once used up, a plan with full pads is refused and the AI drops them
    L.w.teams.at(L.A).fullPadsUsed = L.w.rules.practice.seasonFullPads;
    CHECK_FALSE(check_practice_plan(L.w, L.A, {{"full_pads", "normal", "opponent_prep"}}, 3).empty());
    for (const auto& d : plan_practice_week(L.w, L.A, 3)) CHECK(d.type != "full_pads");
    CHECK_FALSE(check_practice_plan(L.w, L.A, {{"scrimmage", "normal", ""}}, 3).empty());
    // a tired team gets a recovery week
    for (Player* p : L.w.on_team(L.A, Status::Roster)) L.w.file(p->id).fatigue = 0.9;
    bool rest = false;
    for (const auto& d : plan_practice_week(L.w, L.A, 4)) rest = rest || d.type == "film";
    CHECK(rest);
}

TEST_CASE("practice: a week builds fatigue and growth, wears rust off in pads, installs the plan")
{
    Lab L;
    Player* p = L.w.on_team(L.A, Status::Roster).front();
    L.w.file(p->id).rust = 0.6;
    practice_week(L.w, L.A, 1);
    const PlayerFile& f = L.w.files.at(p->id);
    CHECK(f.rust < 0.6);
    CHECK(f.practiceUnits > 0);
    CHECK(f.contactUnits >= 1); // the typical week has a full-pads day
    REQUIRE(L.w.teams.at(L.A).practiceLog.size() == 1);
    CHECK(L.w.teams.at(L.A).practiceLog.back().install > 0);
    CHECK(L.w.teams.at(L.A).fullPadsUsed == 1);
    // rust dips technical ratings only (ratings, not outcomes)
    L.w.file(p->id).rust = 1.0;
    int tech = -1, phys = -1;
    for (std::size_t i = 0; i < L.w.pd.ratings.size(); ++i) {
        if (tech < 0 && L.w.pd.ratings[i].area == Area::Technical) tech = static_cast<int>(i);
        if (phys < 0 && L.w.pd.ratings[i].area == Area::Physical) phys = static_cast<int>(i);
    }
    CHECK(rusted_rating(L.w, *p, tech) < p->ratings[static_cast<std::size_t>(tech)]);
    CHECK(rusted_rating(L.w, *p, phys) == p->ratings[static_cast<std::size_t>(phys)]);
    // idle without pads gathers rust; game snaps clear it
    L.w.file(p->id).rust = 0;
    L.w.file(p->id).paddedThisWeek = false;
    rust_after_game(L.w, L.A, {});
    CHECK(L.w.files.at(p->id).rust > 0);
    rust_after_game(L.w, L.A, {{p->id, 1.0}});
    CHECK(L.w.files.at(p->id).rust == doctest::Approx(0.0).epsilon(0.01));
}

TEST_CASE("practice: individual training and retraining, quality from the position coach and coordinator")
{
    Lab L;
    ai_individual_training(L.w);
    int focus = 0, retrain = 0;
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        focus += !L.w.files.at(p->id).trainFocus.empty();
        retrain += !L.w.files.at(p->id).retrainRole.empty();
        const double q = individual_quality(L.w, L.A, *p);
        CHECK(q >= 0);
        CHECK(q <= 1);
    }
    MESSAGE("individual focus " << focus << ", retraining " << retrain);
    CHECK(focus + retrain > 0);
    CHECK(focus + retrain <= L.w.practiceData.at("individual").at("maxPerTeam").get<int>());
}

TEST_CASE("practice: a season of practice, the offseason programme and camp leave their marks")
{
    Franchise f{DataDir(), {"stage4-8", 2626}};
    f.run_league_year();
    const World& w = f.w();
    int programme = 0, logged = 0;
    for (const auto& [id, pf] : w.files) programme += !pf.offseasonFocus.empty();
    for (const auto& t : w.L.teams) {
        logged += static_cast<int>(w.teams.at(t.id).practiceLog.size());
        CHECK(w.teams.at(t.id).fullPadsUsed <= w.rules.practice.seasonFullPads);
    }
    MESSAGE("offseason programmes " << programme << ", practice weeks logged " << logged);
    CHECK(programme > 100);
    CHECK(logged >= static_cast<int>(w.L.teams.size() * w.year.weekGames.size()) - 8); // every team, every game week (byes aside)
}
