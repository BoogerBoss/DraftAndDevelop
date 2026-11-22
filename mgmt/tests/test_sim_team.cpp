// The team adapter (sim_team.h; mgmt queue item 1): a management team into the sim's Team, a league game into
// GameSetup (fast mode when nobody watches).
#include <doctest/doctest.h>

#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/sim_team.h"
#include "footballsim/game.h"

using namespace fmgmt;

namespace {
struct SimLab {
    Franchise f{DataDir(), {"stage4-8", 2828}};
    World& w = f.w();
    std::string A = w.L.teams[0].id, B = w.L.teams[1].id;
    SimLab() { build_all_depth_charts(w); }
};
int rating(const World& w, const Player& p, const char* key) { return p.rating_i(w.pd.rating(key)); }
const Player* chart_first(const World& w, const std::string& team, const char* package, const char* slot)
{
    for (const auto& id : w.teams.at(team).depth.chart.at(package).at(slot)) {
        const Player* p = w.player(id);
        if (p && !w.injured(*p)) return p;
    }
    return nullptr;
}
} // namespace

TEST_CASE("Sim hookups: the QB with pocket presence and the realism split, the tight end as a player, every person once")
{
    SimLab L;
    fsim::Team t;
    const SimRoster r = fill_sim_team(L.w, L.A, t);
    // the QB: the chart's QB, pocket presence and the split read straight from his true ratings
    const Player* qb = L.w.player(r.person[fsim::kPersonQB]);
    REQUIRE(qb);
    CHECK(qb->id == chart_first(L.w, L.A, "base_off", "QB")->id);
    CHECK(t.qb.pocket == rating(L.w, *qb, "pocket_presence"));
    CHECK(t.qb.presnap == rating(L.w, *qb, "pre_snap"));
    CHECK(t.qb.recognition == rating(L.w, *qb, "play_recognition"));
    CHECK(t.qb.progressions == rating(L.w, *qb, "progressions"));
    CHECK(t.qb.anticipation == rating(L.w, *qb, "anticipation"));
    CHECK(t.qb.acc_short == rating(L.w, *qb, "short_accuracy"));
    CHECK(t.qb.acc_deep == rating(L.w, *qb, "deep_accuracy"));
    CHECK(t.qb.arm == rating(L.w, *qb, "arm_strength"));
    // the tight end: TE1 as kPersonTE, his catching as hands, his blocking as te_block
    const Player* te = L.w.player(r.person[fsim::kPersonTE]);
    REQUIRE(te);
    CHECK(te->id == chart_first(L.w, L.A, "base_off", "TE")->id);
    CHECK(t.tight_end.hands == rating(L.w, *te, "catching"));
    CHECK(t.te_block.strength == rating(L.w, *te, "strength"));
    // the defence: the Mike in defender 4, the nickel corner in 2, the dime's sixth back in 3
    CHECK(r.person[fsim::kPersonDefender + 4] == chart_first(L.w, L.A, "nickel", "MIKE")->id);
    CHECK(r.person[fsim::kPersonDefender + 2] == chart_first(L.w, L.A, "nickel", "NCB")->id);
    // nobody twice, every starter filled
    std::set<std::string> seen;
    for (const auto& id : r.person)
        if (!id.empty()) CHECK(seen.insert(id).second);
    for (int i = 0; i <= fsim::kPersonBacker + 1; ++i) CHECK_FALSE(r.person[static_cast<std::size_t>(i)].empty());
    CHECK(!r.person[fsim::kPersonRET].empty());
    for (int k = 0; k < 8; ++k) CHECK_FALSE(r.person[static_cast<std::size_t>(fsim::kPersonST0 + k)].empty());
}

TEST_CASE("Sim hookups: an injured starter sits, the special-teams chart and the special-teams coach come from management")
{
    SimLab L;
    const Player* qb = chart_first(L.w, L.A, "base_off", "QB");
    REQUIRE(qb);
    L.w.file(qb->id).injuryGames = 3;
    fsim::Team t;
    const SimRoster r = fill_sim_team(L.w, L.A, t);
    CHECK(r.person[fsim::kPersonQB] != qb->id);
    // the special-teams depth chart is management's (set), every slot a person the sim knows
    CHECK(t.st_depth.set);
    for (const auto* unit : {&t.st_depth.kickoff, &t.st_depth.kick_return, &t.st_depth.punt, &t.st_depth.punt_return})
        for (int p : *unit) CHECK((p >= 0 && p < fsim::kPeople));
    CHECK((t.st_depth.kick_returner >= 0 && t.st_depth.kick_returner < fsim::kPeople));
    // the special-teams coordinator: the special-teams duty's rating x 5 (was 50 for everyone)
    const double st = duty_rating(L.w, L.A, "special_teams");
    CHECK(coaching_record(L.w, L.A).specialTeams == doctest::Approx(st < 0 ? 10.0 : st));
    CHECK(t.coaching.st_coach == sim_coaching_detail::x5(st < 0 ? 10.0 : st));
}

TEST_CASE("Sim hookups: a league game nobody watches runs in fast mode, the same game every time; a watched one in full")
{
    SimLab L;
    const LeagueGame unwatched = league_game_setup(L.w, L.A, L.B, 77, false);
    CHECK(unwatched.setup.fast.on);
    CHECK_FALSE(league_game_setup(L.w, L.A, L.B, 77, true).setup.fast.on);
    fsim::Game g1(unwatched.setup), g2(league_game_setup(L.w, L.A, L.B, 77, false).setup);
    g1.play_all();
    g2.play_all();
    CHECK(g1.over());
    CHECK(g1.state().score == g2.state().score);
    CHECK(g1.stats()[0].plays == g2.stats()[0].plays);
    CHECK(g1.stats()[0].plays + g1.stats()[1].plays > 100);
    // snaps come back by player: the QB played every offensive snap
    CHECK(g1.load(0, fsim::kPersonQB).snaps > 40);
}
