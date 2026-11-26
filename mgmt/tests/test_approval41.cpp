// #41 Approval groups as readings (group 7 G7): players = buy-in's "you" line, staff = the staff's ties with you
// (3 / 2 / 1), media = fading event reasons; Why? lines; no new numbers.
#include <doctest/doctest.h>

#include "footballmgmt/culture.h"
#include "footballmgmt/franchise.h"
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
        f.run_until(w.year.weekGames[2]);
        team = w.L.teams[0].id;
    }
};

} // namespace

TEST_CASE("#41 players reads what the room thinks of you, not of the coach")
{
    Lab L;
    const std::string dm = decision_maker(L.w, L.team);
    for (const Player* p : L.w.on_team(L.team, Status::Roster)) tie_reason(L.w, p->id, dm, "test", -60, "cut his friend");
    approval_week(L.w, L.team);
    const double players = L.w.teams.at(L.team).approval.at("players");
    CHECK(players < 40);
    bool cause = false;
    for (const auto& [c, v] : approval_why(L.w, L.team, "players")) cause = cause || (c.find("cut his friend") != std::string::npos && v < 0);
    CHECK(cause);
}

TEST_CASE("#41 staff reads the staff's ties with you; firing a colleague costs with everyone left")
{
    Lab L;
    approval_week(L.w, L.team);
    const double before = L.w.teams.at(L.team).approval.at("staff");
    L.w.firings.push_back({L.w.year.season, L.w.today, L.team, "Offensive coordinator", "test"});
    approval_week(L.w, L.team);
    CHECK(L.w.teams.at(L.team).approval.at("staff") < before);
}

TEST_CASE("#41 media is fading reasons: an incident lowers it, and it recovers as the reason fades")
{
    Lab L;
    approval_week(L.w, L.team);
    const double base = L.w.teams.at(L.team).approval.at("media");
    media_reason(L.w, L.team, -10, "test", 4);
    approval_week(L.w, L.team);
    const double hit = L.w.teams.at(L.team).approval.at("media");
    CHECK(hit < base - 5);
    L.w.today += 7 * 5;
    approval_week(L.w, L.team);
    CHECK(L.w.teams.at(L.team).approval.at("media") > hit + 5);
}
