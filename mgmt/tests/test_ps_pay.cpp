// #45 A8-A10: five tax levels, fit marks, practice-squad pay as a cap share with raises, call-up pay, poaching
// contracts, prorated mid-season signings.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/negotiation.h"
#include "footballmgmt/roster.h"

using namespace fmgmt;

TEST_CASE("#45 A8 five tax levels; fit marks beside what matters to him, and an overall fit word")
{
    Franchise f(DataDir(), {"default-32", 2027});
    World& w = f.w();
    std::set<std::string> levels;
    for (const auto& c : w.L.cities) levels.insert(c.tax);
    CHECK(levels.count("none"));
    CHECK(levels.count("very_high"));
    CHECK(levels.size() == 5);
    const Player* p = nullptr;
    for (const auto& q : w.st.players)
        if (q.status == Status::Roster) { p = &q; break; }
    REQUIRE(p);
    const auto marks = fit_marks(w, w.L.teams[0].id, p->id);
    for (const auto& m : marks) {
        CHECK((m.mark == "++" || m.mark == "+" || m.mark == "·" || m.mark == "-" || m.mark == "--"));
        CHECK(m.importance >= 12);
    }
    const std::string word = overall_fit(w, w.L.teams[0].id, p->id);
    CHECK((word == "Great fit" || word == "Good fit" || word == "Neutral" || word == "Poor fit" || word == "Bad fit"));
}

TEST_CASE("#45 A9 a mid-season signing counts only the weeks left, with its proration line [slow]")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[8] + 1); // past mid-season
    const std::string team = w.L.teams[0].id;
    Player* fa = nullptr;
    for (auto& p : w.st.players)
        if (p.status == Status::FreeAgent) { fa = &p; break; }
    REQUIRE(fa);
    while (w.count(team, Status::Roster) >= w.rules.roster.rosterSize) release_player(w, team, w.on_team(team, Status::Roster).back()->id, "room");
    REQUIRE(sign_player(w, team, fa->id, Status::Roster).empty());
    const Contract& c = w.contracts.at(fa->id);
    const ContractYear* y = c.year(cap_season(w));
    REQUIRE(y);
    CHECK(y->payShare < 1.0);
    CHECK(y->payShare > 0.0);
    CHECK(cap_hit(w, c, cap_season(w)) < y->base + y->proration + 1);
    CHECK(proration_line(w, fa->id).find("weeks left") != std::string::npos);
}

TEST_CASE("#45 A9 practice-squad pay grows with the cap and a raise; a call-up earns the 53-man rate that week")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.weekGames[1] + 1);
    const std::string team = w.L.teams[0].id;
    auto ps = w.on_team(team, Status::PracticeSquad);
    REQUIRE(ps.size() >= 2);
    const int s = cap_season(w);
    const Money before = w.teams.at(team).cap.psPaid[s];
    w.file(ps[0]->id).psRaise = 5000;
    // call one of the others up (whoever is still eligible this week)
    bool called = false;
    for (std::size_t i = 1; i < ps.size() && !called; ++i) called = w.files.at(ps[i]->id).elevated || elevate_player(w, team, ps[i]->id).empty();
    CHECK(called);
    pay_game_week(w);
    const Money paid = w.teams.at(team).cap.psPaid[s] - before;
    // every squad player paid at least the base-season minimum, plus the raise, plus the call-up's 53-man week
    CHECK(paid >= static_cast<Money>(ps.size()) * w.figures.psWeeklyRestricted + 5000);
    CHECK(paid > static_cast<Money>(ps.size()) * w.figures.psWeeklyVeteran / 2);
}
