// #6 Locker-room upside and escalation (group 7 G6): tiers against a personal threshold, venting, a cool-off in odds,
// causes that need leaders behind them, answers, the holdout ladder, good events for happy players.
#include <doctest/doctest.h>

#include "footballmgmt/escalation.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/story.h"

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

TEST_CASE("#6 the threshold shifts with ego; a break vents the grievances behind it")
{
    Lab L;
    Player* p = L.w.on_team(L.team, Status::Roster)[2];
    const int ego = L.w.pd.trait("ego");
    p->personality[static_cast<std::size_t>(ego)] = 10;
    CHECK(break_tier(L.w, *p, 8.0).empty());
    CHECK(break_tier(L.w, *p, 9.5) == "minor");
    CHECK(break_tier(L.w, *p, 14.0) == "major");
    CHECK(break_tier(L.w, *p, 19.5) == "major");
    CHECK(break_tier(L.w, *p, 20.0) == "extreme"); // audit F3: person-bible extreme 20+ (was 22)
    p->personality[static_cast<std::size_t>(ego)] = 18; // a big ego breaks sooner
    CHECK(break_tier(L.w, *p, 8.0) == "minor");
    // pile on grievances until he breaks; the pressure behind it is vented afterwards
    for (int i = 0; i < 6; ++i) add_mood_reason(L.w, p->id, "promise_broken", "test");
    const double before = boiling_point(L.w, *p);
    REQUIRE(before >= 9);
    int weeks = 0;
    while (L.w.files.at(p->id).lastBreakDay < 0 && weeks < 30) { escalation_week(L.w, L.team, 1.0); L.w.today += 7; ++weeks; }
    REQUIRE(L.w.files.at(p->id).lastBreakDay >= 0);
    CHECK(boiling_point(L.w, *p) < before * 0.6);
    CHECK(pressure_word(L.w, L.team, *p).size() > 0);
}

TEST_CASE("#6 a cause needs a Team leader or two Locker room voices behind it to reach an ultimatum; answers land on the joiners")
{
    Lab L;
    // a Team leader in his contract year (Pay him), with the room behind him
    Player* lead = nullptr;
    for (Player* p : L.w.on_team(L.team, Status::Roster))
        if (tier_of(L.w, L.team, p->id) == "leader") { lead = p; break; }
    if (!lead) return; // (a room with no leader this season)
    for (Player* p : L.w.on_team(L.team, Status::Roster)) tie_reason(L.w, p->id, lead->id, "test", 60, "test");
    add_mood_reason(L.w, lead->id, "underpaid", "test");
    for (int k = 0; k < 6; ++k) { escalation_week(L.w, L.team, 1.0); L.w.today += 7; }
    std::string key;
    double clout = 0;
    for (const auto& [k, c] : L.w.teams.at(L.team).locker.causes)
        if (c.subject == lead->id && c.clout > clout) { clout = c.clout; key = k; }
    REQUIRE_FALSE(key.empty());
    CHECK(clout >= 0.15); // the room rallies behind its leader
    const CauseState c = L.w.teams.at(L.team).locker.causes.at(key);
    REQUIRE_FALSE(c.joiners.empty());
    const std::string j = c.joiners.front() == lead->id && c.joiners.size() > 1 ? c.joiners[1] : c.joiners.front();
    const double before = tie_score(L.w, j, decision_maker(L.w, L.team));
    answer_cause(L.w, L.team, key, "refuse");
    CHECK(tie_score(L.w, j, decision_maker(L.w, L.team)) < before); // refusing costs you with the joiners
    CHECK(L.w.teams.at(L.team).locker.causes.at(key).answeredDay == L.w.today);
}

TEST_CASE("#6 a season: breaks, good events and causes happen at sensible rates [slow]")
{
    Franchise f{DataDir(), {"stage4-8", 2027}};
    World& w = f.w();
    f.run_until(w.year.weekGames.back());
    MESSAGE("minor " << w.soakEsc["break_minor"] << ", major " << w.soakEsc["break_major"] << ", extreme " << w.soakEsc["break_extreme"] << ", good " << w.soakEsc["good"]
                     << ", ultimatums " << w.soakEsc["ultimatum"] << ", demands " << w.soakEsc["trade_demand"]);
    CHECK(w.soakEsc["break_extreme"] <= w.soakEsc["break_minor"] + w.soakEsc["break_major"] + 1);
}
