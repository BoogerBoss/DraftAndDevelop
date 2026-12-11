#include <doctest/doctest.h>

#include <algorithm>
#include <set>

#include "footballmgmt/contract_grades.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/draft_grades.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

// #76 draft grades and hindsight (proposals/76-draft-grades.md).

TEST_CASE("draft grades (#76): the slot curve falls with the pick; undrafted expects least; hindsight is centred on C")
{
    Franchise f(DataDir(), {"stage4-8", 76});
    const World& w = f.w();
    for (int n = 2; n <= 260; ++n) CHECK(slot_expected(w, n) <= slot_expected(w, n - 1));
    CHECK(slot_expected(w, 0) < slot_expected(w, 224));
    const double e = slot_expected(w, 100);
    CHECK(hindsight_letter(w, e, e) == "C");
    CHECK(hindsight_letter(w, e * 20, e) == "A+");  // a 5th-rounder who became a starter
    CHECK(hindsight_letter(w, 0, slot_expected(w, 5)) == "F"); // a top pick who never played
    CHECK(grade_step(w, hindsight_letter(w, e * 2, e)) < grade_step(w, "C"));
}

TEST_CASE("draft grades (#76): draft night - a big reach grades below a steal; the media's hot take swings further")
{
    Franchise f(DataDir(), {"default-32", 761});
    const World& w = f.w();
    const auto cls = current_class(w);
    REQUIRE_FALSE(cls.empty());
    DraftRecord reach;
    reach.year = w.upcoming_draft_year();
    reach.team = w.L.teams[0].id;
    reach.playerId = cls.front()->id;
    reach.number = 5;
    reach.round = 1;
    reach.consensusRank = 100;
    DraftRecord steal = reach;
    steal.number = 60;
    steal.round = 2;
    steal.consensusRank = 10;
    const NightGrade a = grade_pick_for(w, reach, "media", ""), b = grade_pick_for(w, steal, "media", "");
    CHECK(grade_step(w, a.letter) > grade_step(w, b.letter));
    CHECK(a.reason.find("reach") != std::string::npos);
    CHECK(b.reason.find("steal") != std::string::npos);
    const NightGrade fans = grade_pick_for(w, reach, "fans", "");
    CHECK(std::abs(a.score) >= std::abs(fans.score) - 0.07); // the media's x hotTake
}

TEST_CASE("draft grades (#76): a class locks after its third season - the 3-year grade, the redraft, the scouts' reads settle")
{
    Franchise f(DataDir(), {"stage4-8", 762});
    World& w = f.w();
    const int s = w.year.season, ly = s - 2;
    // two players already in the league stand in for a class three seasons on: a 7th-rounder and an undrafted one
    std::vector<const Player*> pros;
    for (const auto& p : w.st.players)
        if (p.status == Status::Roster) pros.push_back(&p);
    REQUIRE(pros.size() >= 2);
    PickGrade late;
    late.year = ly;
    late.number = 200;
    late.round = 7;
    late.team = pros[0]->teamId;
    late.playerId = pros[0]->id;
    late.group = pros[0]->group;
    late.expected = slot_expected(w, 200);
    late.value3 = late.expected * 10; // he became a starter
    late.valueAll = late.value3;
    w.pickGrades.push_back(late);
    PickGrade udfa = late;
    udfa.number = 0;
    udfa.round = 8;
    udfa.playerId = pros[1]->id;
    udfa.expected = slot_expected(w, 0);
    udfa.value3 = udfa.valueAll = 0;
    w.pickGrades.push_back(udfa);
    ScoutRead r;
    r.year = ly;
    r.team = late.team;
    r.scoutId = "scout-x";
    r.playerId = late.playerId;
    r.group = late.group;
    r.round = 1; // he read him a first-rounder
    w.scoutReads.push_back(r);
    draft_grades_season_end(w);
    const PickGrade* g = pick_grade_of(w, late.playerId);
    REQUIRE(g);
    CHECK(g->locked);
    CHECK(grade_step(w, g->grade3) <= grade_step(w, "A-"));
    CHECK_FALSE(g->career.empty());
    CHECK(draft_line(w, late.playerId).find("round 7, pick 200") != std::string::npos);
    const auto rd = redraft(w, ly);
    REQUIRE(rd.size() == 2u);
    CHECK(rd.front() == late.playerId);
    REQUIRE(w.scoutReads.size() == 1u);
    CHECK(w.scoutReads[0].settled);
    CHECK(w.scoutReads[0].became >= 1);
    const ScoutHindsight h = scout_hindsight(w, "scout-x");
    CHECK(h.settled == 1);
    CHECK(gm_draft_record(w, late.gm).hitsByRound.size() <= 1u);
}

TEST_CASE("draft grades (#76) [slow]: a draft night and its first season - every pick graded, media rounds 1-3, classes, the undrafted, season values")
{
    Franchise f(DataDir(), {"default-32", 763});
    World& w = f.w();
    const int year = w.upcoming_draft_year();
    w.userTeam = w.L.teams[5].id; // your staff grade every pick; your fans your class
    f.run_league_year();
    int picks = 0, media = 0, you = 0;
    for (const auto& pg : w.pickGrades) {
        if (pg.year != year || pg.number == 0) continue;
        ++picks;
        REQUIRE_FALSE(pg.night.empty());
        CHECK(pg.night[0].grader == "staff");
        bool m = false, y = false;
        for (const auto& g : pg.night) { m = m || g.grader == "media"; y = y || g.grader == "you"; }
        CHECK(m == (pg.round <= 3));
        you += y;
        media += m;
        CHECK(pg.expected > 0);
        CHECK(pg.seasons.count(year)); // the first season's value is in
    }
    CHECK(picks >= 7 * 32);
    CHECK(media > 0);
    CHECK(you > 0);
    int classes = 0;
    for (const auto& cg : w.classGrades)
        if (cg.year == year) {
            ++classes;
            bool fans = false;
            for (const auto& g : cg.night) fans = fans || g.grader == "fans";
            CHECK(fans == (cg.team == w.userTeam));
        }
    CHECK(classes > 25);
    int undrafted = 0;
    for (const auto& pg : w.pickGrades) undrafted += pg.year == year && pg.number == 0;
    CHECK(undrafted > 0); // graded against "undrafted", for the team that signed them
    // the draft-night letters spread (not all B)
    std::set<std::string> letters;
    for (const auto& pg : w.pickGrades)
        if (pg.year == year)
            for (const auto& g : pg.night) letters.insert(g.letter);
    CHECK(letters.size() >= 5u);
    CHECK(team_classes(w, w.userTeam).size() == 1u);
}
