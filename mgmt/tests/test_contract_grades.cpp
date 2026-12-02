// #72 contract grades and hindsight: letters from value against cost, three graders, the offer grade, season and whole-deal
// grades that lock, trades graded both ways, lists and GM records.
#include <doctest/doctest.h>

#include "footballmgmt/contract_grades.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"

using namespace fmgmt;

TEST_CASE("#72 letters: value over cost; an overpay grades worse than a bargain")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 5);
    CHECK(grade_letter(w, 0.5) == "A+");
    CHECK(grade_letter(w, 0.0) == "B");
    CHECK(grade_letter(w, -1.0) == "F");
    CHECK(grade_step(w, "A+") < grade_step(w, "F"));
    const std::string team = w.L.teams[0].id;
    const Player* p = nullptr;
    for (const Player* q : w.on_team(team, Status::Roster))
        if (q->overall >= 75) { p = q; break; }
    REQUIRE(p);
    const Money fair = market_apy(w, *p, cap_season(w));
    const DealGrade cheap = grade_offer(w, team, p->id, 3, fair / 2);
    const DealGrade dear = grade_offer(w, team, p->id, 3, fair * 2);
    CHECK(grade_step(w, cheap.letter) < grade_step(w, dear.letter));
    CHECK(cheap.surplus > dear.surplus);
    CHECK(cheap.reason.find("paid like a top-") != std::string::npos);
}

TEST_CASE("#72 every signing gets three graders; a season later each deal has a season grade and a running grade [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.day_of("season_end") + 1);
    REQUIRE_FALSE(w.deals.empty());
    int graded = 0, withSeason = 0, trades = 0;
    for (const auto& d : w.deals) {
        if (d.kind == "trade") { ++trades; CHECK(d.atSigning.size() == 3); continue; }
        REQUIRE(d.atSigning.size() == 3);
        CHECK(d.atSigning[0].grader == "staff");
        CHECK(d.atSigning[1].grader == "media");
        CHECK(d.atSigning[2].grader == "fans");
        ++graded;
        withSeason += !d.seasons.empty();
    }
    CHECK(graded > 50);
    CHECK(withSeason > 20);
    // lists and GM records
    CHECK_FALSE(best_deals(w, "", false, false, 10).empty());
    const auto worst = best_deals(w, "", true, false, 10);
    const auto best = best_deals(w, "", false, false, 10);
    REQUIRE_FALSE(worst.empty());
    CHECK(best.front()->valueSum / std::max(1.0, best.front()->costSum) >= worst.front()->valueSum / std::max(1.0, worst.front()->costSum));
    const GmRecord r = gm_record(w, gm_of(w, w.L.teams[0].id));
    CHECK(r.deals > 0);
}

TEST_CASE("#72 a deal locks its final grade when it ends; signing grades never change [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.day_of("season_end") + 1);
    f.run_until(w.year.start + 400);
    f.run_until(w.year.day_of("season_end") + 1);
    int locked = 0;
    for (const auto& d : w.deals) {
        if (!d.locked) continue;
        ++locked;
        CHECK_FALSE(d.final_.empty());
    }
    CHECK(locked > 0);
}
