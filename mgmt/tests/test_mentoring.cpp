// #8 Mentoring and the personality drift limits (group 7 G5).
#include <doctest/doctest.h>

#include <cmath>

#include "footballmgmt/franchise.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mentoring.h"
#include "footballmgmt/relations.h"

using namespace fmgmt;

namespace {

struct Lab {
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    std::string team;
    Player* mentor = nullptr;
    Player* mentee = nullptr;
    Lab()
    {
        f.run_until(w.year.weekGames[1] - 3);
        team = w.L.teams[0].id;
        for (Player* e : w.on_team(team, Status::Roster)) {
            if (!can_mentee(w, *e)) continue;
            for (Player* m : w.on_team(team, Status::Roster))
                if (can_mentor(w, *m, *e) && mentoring_room(w, *m) == mentoring_room(w, *e) && !mentoring_room(w, *e).empty()) { mentor = m; mentee = e; break; }
            if (mentor) break;
        }
    }
};

} // namespace

TEST_CASE("#8 dilution, not caps: each extra mentee dilutes; a Hostile pair can't be assigned")
{
    Lab L;
    REQUIRE(L.mentor);
    L.w.teams.at(L.team).locker.mentorOf.clear();
    REQUIRE(set_mentor(L.w, L.team, L.mentee->id, L.mentor->id).empty());
    CHECK(mentor_dilution(L.w, L.team, L.mentor->id) == doctest::Approx(1.0));
    int extra = 0;
    for (Player* e : L.w.on_team(L.team, Status::Roster))
        if (e != L.mentee && can_mentee(L.w, *e) && can_mentor(L.w, *L.mentor, *e) && extra < 2) { REQUIRE(set_mentor(L.w, L.team, e->id, L.mentor->id).empty()); ++extra; }
    if (extra == 2) CHECK(mentor_dilution(L.w, L.team, L.mentor->id) == doctest::Approx(0.8));
    tie_reason(L.w, L.mentee->id, L.mentor->id, "test", -90, "test");
    CHECK_FALSE(can_mentor(L.w, *L.mentor, *L.mentee));
}

TEST_CASE("#8 M10 growth leans on what the mentor knows: up to x1.1, less when the mentee rates near him")
{
    Lab L;
    REQUIRE(L.mentor);
    L.w.teams.at(L.team).locker.mentorOf.clear();
    REQUIRE(set_mentor(L.w, L.team, L.mentee->id, L.mentor->id).empty());
    const double mult = mentoring_mental_mult(L.w, *L.mentee);
    CHECK(mult >= 1.0);
    CHECK(mult <= 1.1 + 1e-9);
    const int keep = L.mentee->overall;
    L.mentee->overall = L.mentor->overall + 5; // he rates above his mentor: the growth factor's floor
    const double low = mentoring_mental_mult(L.w, *L.mentee);
    L.mentee->overall = L.mentor->overall - 15;
    const double high = mentoring_mental_mult(L.w, *L.mentee);
    L.mentee->overall = keep;
    CHECK(low < high);
}

TEST_CASE("#8 M11 drift: a season's personality drift stays inside the limit for his age, and a mentee drifts toward his mentor")
{
    Lab L;
    REQUIRE(L.mentor);
    const int we = L.w.pd.trait("work_ethic");
    L.mentor->personality[static_cast<std::size_t>(we)] = 20;
    L.mentee->personality[static_cast<std::size_t>(we)] = 5;
    L.w.teams.at(L.team).locker.mentorOf.clear();
    REQUIRE(set_mentor(L.w, L.team, L.mentee->id, L.mentor->id).empty());
    mentoring_new_league_year(L.w);
    for (int k = 0; k < 52; ++k) mentoring_week(L.w);
    const auto& f = L.w.files.at(L.mentee->id);
    REQUIRE(f.traitSeason.size() > static_cast<std::size_t>(we));
    CHECK(f.traitSeason[static_cast<std::size_t>(we)] > 0);
    CHECK(f.traitSeason[static_cast<std::size_t>(we)] <= drift_limit(L.w, L.mentee->age) + 1e-9);
    for (const auto& [id, pf] : L.w.files)
        if (const Player* p = L.w.player(id))
            for (double d : pf.traitSeason) CHECK(std::abs(d) <= drift_limit(L.w, p->age) + 1e-9);
    CHECK(drift_limit(L.w, 21) == doctest::Approx(1.25));
    CHECK(drift_limit(L.w, 31) == doctest::Approx(0.05));
}

TEST_CASE("#8 a season: head coaches assign mentors at the cut-down, by the same rules for every team")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    f.run_until(w.year.weekGames[2]);
    int pairs = 0, young = 0;
    for (const auto& t : w.L.teams) {
        pairs += static_cast<int>(w.teams.at(t.id).locker.mentorOf.size());
        for (const Player* p : w.on_team(t.id, Status::Roster)) young += can_mentee(w, *p) && !mentoring_room(w, *p).empty();
    }
    MESSAGE("mentoring pairs " << pairs << " for " << young << " young players");
    CHECK(pairs > 0);
}
