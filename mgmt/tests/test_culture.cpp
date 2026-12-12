// MG29: discipline, meetings, approval, earned identity and rivalries (Topic 5 C-D, S5-S8, L6, L8).
#include <doctest/doctest.h>

#include <map>

#include "footballmgmt/culture.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/mood.h"

using namespace fmgmt;

namespace {

int count_kind(const World& w, const std::string& k)
{
    int n = 0;
    for (const auto& t : w.log) n += t.kind == k;
    return n;
}

} // namespace

TEST_CASE("culture: a league year brings conduct fines, league rulings, meetings, approval, identity and rivalries [slow]")
{
    Franchise f{DataDir(), {"default-32", 2929}};
    f.run_league_year();
    World& w = f.w();
    MESSAGE("conduct fines " << count_kind(w, "conduct_fine") << ", league incidents " << count_kind(w, "league_incident") << ", rulings " << count_kind(w, "league_ruling")
                             << ", flagrant fines " << count_kind(w, "flagrant_fine") << ", camp meetings " << count_kind(w, "meeting") << ", exit interviews "
                             << count_kind(w, "exit_interview") << ", identities " << count_kind(w, "identity"));
    CHECK(count_kind(w, "conduct_fine") > 0);
    CHECK(count_kind(w, "flagrant_fine") > 20);
    CHECK(count_kind(w, "meeting") == 32);
    CHECK(count_kind(w, "exit_interview") >= 32 * 2); // the captains still on the active roster, and the unhappy
    for (const auto& t : w.L.teams) {
        const TeamFile& tf = w.teams.at(t.id);
        CHECK_FALSE(tf.campTone.empty());
        for (const char* g : {"owner", "staff", "players", "fans", "media"}) {
            REQUIRE(tf.approval.count(g));
            CHECK(tf.approval.at(g) >= 0);
            CHECK(tf.approval.at(g) <= 100);
            CHECK_FALSE(approval_label(w, tf.approval.at(g)).empty());
        }
        CHECK(tf.identity.size() == 11); // culture.json identity.list: ten, and #122's Community club
    }
    // rivalries: the data rivals start high; games between teams raise it
    int hot = 0;
    for (const auto& [k, v] : w.rivalries) hot += v >= 50;
    MESSAGE("rivalries 50+: " << hot << " of " << w.rivalries.size());
    CHECK(hot > 0);
}

TEST_CASE("culture: a suspended player is unavailable and serves his games")
{
    Franchise f{DataDir(), {"stage4-8", 3131}};
    World& w = f.w();
    Player* p = w.on_team(w.L.teams[0].id, Status::Roster).front();
    PlayerFile& pf = w.file(p->id);
    pf.pendingIncident = "ped";
    pf.rulingDay = w.today;
    league_discipline_daily(w);
    CHECK(pf.suspendedGames >= 5);
    CHECK(w.injured(*p)); // unavailable
    CHECK(pf.pedOffences == 1);
    CHECK(mood_score(w, p->id) < 0);
}

TEST_CASE("culture: identity labels grow with fit; the camp tone scales how losses land")
{
    Franchise f{DataDir(), {"stage4-8", 3232}};
    World& w = f.w();
    const std::string A = w.L.teams[0].id;
    w.teams.at(A).identity["draft_built"] = 70;
    const auto id = team_identity(w, A);
    CHECK(id.first == "Built through the draft");
    CHECK(id.second == "defining");
    w.teams.at(A).campTone = "championship_or_bust";
    CHECK(tone_mult(w, A, false) > tone_mult(w, A, true));
    w.teams.at(A).campTone = "development_year";
    CHECK(tone_mult(w, A, false) < 1.0);
}
