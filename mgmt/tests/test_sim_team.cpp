// The team adapter (sim_team.h; mgmt queue item 1): a management team into the sim's Team, a league game into
// GameSetup (fast mode when nobody watches).
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <set>

#include "footballmgmt/depth.h"
#include "footballmgmt/duties.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/sim_team.h"
#include "footballmgmt/tendencies.h"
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
// #89 13-15: a movement rating as the bridge sends it, against the league's rostered players at his position
int moved(const World& w, const Player& p, const char* key)
{
    double sum = 0;
    int n = 0;
    for (const auto& t : w.L.teams)
        for (const Player* q : w.on_team(t.id, Status::Roster))
            if (q->group == p.group) {
                sum += rating(w, *q, key);
                ++n;
            }
    return std::clamp(static_cast<int>(std::lround(75 + rating(w, p, key) - sum / n)), 0, 100);
}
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
    CHECK(t.qb.recognition == [&] { try { return rating(L.w, *qb, "coverage_recognition"); } catch (const DataError&) { return rating(L.w, *qb, "play_recognition"); } }());
    CHECK(t.qb.under_pressure == rating(L.w, *qb, "throw_under_pressure"));
    CHECK(t.qb.release_speed == rating(L.w, *qb, "release_speed"));
    CHECK(t.qb.on_run == rating(L.w, *qb, "throw_on_run"));
    CHECK(t.qb.play_fake == rating(L.w, *qb, "play_fake"));
    CHECK(t.qb.break_sack == rating(L.w, *qb, "break_sack")); // #89 T2-24
    // #89 13-15: the movement ratings against his position's starter mean (75 = an average QB's)
    CHECK(t.qb.acceleration == moved(L.w, *qb, "acceleration"));
    CHECK(t.qb.agility == moved(L.w, *qb, "agility"));
    CHECK(t.qb.change_of_direction == moved(L.w, *qb, "change_of_direction"));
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

TEST_CASE("Sim hookups: the tendencies the sim plays come from the cards (#89 step 0)")
{
    SimLab L;
    fsim::Team t;
    const SimRoster r = fill_sim_team(L.w, L.A, t);
    auto tend = [&](const std::string& id, const char* key) {
        const Player* p = L.w.player(id);
        REQUIRE(p);
        // tendencies are 1-20 on the card (#74); the bridge sends them on the sim's 0-100 after the game plan's lean
        return fsim::tendency_100(effective_tendency(L.w, L.A, *p, key));
    };
    const std::string& back = r.person[fsim::kPersonReceiver + 4];
    CHECK(t.receivers[4].patience == tend(back, "patience"));
    CHECK(t.receivers[4].bounce == tend(back, "bounce"));
    CHECK(t.receivers[4].seeks_contact == tend(back, "seeks_contact"));
    CHECK(t.receivers[4].stiff_arm == rating(L.w, *L.w.player(back), "stiff_arm")); // #89 T2-25
    CHECK(t.receivers[4].leg_drive == rating(L.w, *L.w.player(back), "trucking"));
    CHECK(t.receivers[2].over_middle == tend(r.person[fsim::kPersonReceiver + 2], "over_the_middle"));
    const std::string& corner = r.person[fsim::kPersonDefender];
    CHECK(t.defenders[0].ball_hawk == tend(corner, "ball_hawk"));
    CHECK(t.defenders[0].hit_or_wrap == tend(corner, "hit_or_wrap"));
    CHECK(t.rush[0].goes_for_sack == tend(r.person[fsim::kPersonRush], "goes_for_sack"));
    CHECK(t.rush[0].speed_rush == rating(L.w, *L.w.player(r.person[fsim::kPersonRush]), "speed_rush")); // #89 T2-22
    CHECK(t.rush[0].double_teams == rating(L.w, *L.w.player(r.person[fsim::kPersonRush]), "double_teams")); // #89 T2-21
    CHECK(t.rush[0].acceleration == moved(L.w, *L.w.player(r.person[fsim::kPersonRush]), "acceleration")); // #89 13-15
    CHECK(t.rush[0].speed == rating(L.w, *L.w.player(r.person[fsim::kPersonRush]), "speed")); // (no longer averaged with it)
    CHECK(t.rush[0].finesse_moves == rating(L.w, *L.w.player(r.person[fsim::kPersonRush]), "technique_rush"));
    CHECK(t.qb.seeks_contact == tend(r.person[fsim::kPersonQB], "seeks_contact"));
    CHECK(t.returner.fair_catch == tend(r.person[fsim::kPersonRET], "fair_catch"));
    CHECK(t.returner.returns == rating(L.w, *L.w.player(r.person[fsim::kPersonRET]), "returns")); // #89 T3-31
    // #89 A: the coverage ratings alone
    const Player* cb = L.w.player(corner);
    CHECK(t.defenders[0].zone_coverage == rating(L.w, *cb, "zone_coverage"));
    CHECK(t.defenders[0].coverage_footwork == rating(L.w, *cb, "coverage_footwork"));
    CHECK(t.defenders[0].flip_hips == rating(L.w, *cb, "flip_hips"));
    const Player* x = L.w.player(r.person[fsim::kPersonReceiver + 2]);
    CHECK(t.receivers[2].coverage_recognition == [&] { try { return rating(L.w, *x, "coverage_recognition"); } catch (const DataError&) { return rating(L.w, *x, "finding_space"); } }());
    CHECK(t.receivers[2].anticipation == rating(L.w, *x, "anticipation"));
    // #89 C: routes by depth, breakups and picks apart, recovery, anticipation alone, the line's pre-snap
    CHECK(t.receivers[2].short_routes == rating(L.w, *x, "short_routes"));
    CHECK(t.receivers[2].deep_routes == rating(L.w, *x, "deep_routes"));
    CHECK(t.receivers[2].recovery == rating(L.w, *x, "recovery"));
    CHECK(t.defenders[0].pass_breakups == rating(L.w, *cb, "pass_breakups"));
    CHECK(t.defenders[0].interceptions == rating(L.w, *cb, "interceptions"));
    CHECK(t.defenders[0].anticipation == rating(L.w, *cb, "anticipation"));
    CHECK(t.receivers[2].pass_breakups == -1);
    CHECK(t.receivers[2].catch_traffic == rating(L.w, *x, "catch_in_traffic")); // #89 T2-17
    CHECK(t.receivers[2].jumping_reach == rating(L.w, *x, "jumping_reach")); // #89 T2-16
    CHECK(t.defenders[0].jumping_reach == rating(L.w, *cb, "jumping_reach"));
    CHECK(t.defenders[0].catch_traffic == -1);
    CHECK(t.defenders[0].route_squeeze == rating(L.w, *cb, "route_squeeze")); // #89 T3-28/29
    CHECK(t.receivers[2].hand_fighting == rating(L.w, *x, "hand_fighting"));
    CHECK(t.receivers[2].route_squeeze == -1);
    CHECK(t.receivers[2].dead_leg == rating(L.w, *x, "dead_leg")); // #89 T3-32
    CHECK(t.receivers[2].stop_go == rating(L.w, *x, "stop_and_go"));
    // the cards' defensive backs are "CB" and "S": the bench has one (the old "DB" check found nobody)
    REQUIRE(!r.person[fsim::kPersonBenchDB].empty());
    const std::string& bench_db = L.w.player(r.person[fsim::kPersonBenchDB])->group;
    CHECK((bench_db == "CB" || bench_db == "S"));
    const Player* c = L.w.player(r.person[fsim::kPersonLine + 2]);
    CHECK(t.line[2].presnap == rating(L.w, *c, "pre_snap"));
    CHECK(t.line[2].anticipation == rating(L.w, *c, "anticipation"));
    CHECK(t.line[2].recovery == rating(L.w, *c, "recovery"));
    // #89 D: the pass set, the run set, the card's Anchor
    CHECK(t.line[2].footwork == rating(L.w, *c, "pass_block_footwork"));
    CHECK(t.line[2].technique == rating(L.w, *c, "pass_block_technique"));
    CHECK(t.line[2].power_moves == rating(L.w, *c, "pass_block_power"));
    CHECK(t.line[2].run_footwork == rating(L.w, *c, "run_block_footwork"));
    CHECK(t.line[2].run_technique == rating(L.w, *c, "run_block_technique"));
    CHECK(t.line[2].run_power == rating(L.w, *c, "run_block_power"));
    CHECK(t.line[2].anchor == rating(L.w, *c, "anchor"));
    // #89 G: scheme discipline
    CHECK(t.line[2].scheme == rating(L.w, *c, "scheme_discipline"));
    CHECK(t.line[2].lead_block == rating(L.w, *c, "lead_block")); // #89 T2-23 (sent for every blocker; the fullback's is read)
    CHECK(t.defenders[0].scheme == rating(L.w, *cb, "scheme_discipline"));
    CHECK(t.defenders[0].presnap == rating(L.w, *cb, "pre_snap")); // #89 H (read for the Mike and the safeties)
    // a league's worth of cards: not everyone at the midpoint any more
    int off_mid = 0;
    for (const auto& d : t.defenders) off_mid += d.ball_hawk != 50;
    CHECK(off_mid > 0);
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
    // the long snapper's long snap (#89 T3-30)
    const Player* ls = chart_first(L.w, L.A, "special", "LS");
    REQUIRE(ls);
    CHECK(t.long_snap == rating(L.w, *ls, "long_snap"));
    // the special-teams coordinator: the special-teams duty's rating x 5 (was 50 for everyone)
    const double st = duty_rating(L.w, L.A, "special_teams");
    CHECK(coaching_record(L.w, L.A).specialTeams == doctest::Approx(st < 0 ? 10.0 : st));
    CHECK(t.coaching.st_coach == sim_coaching_detail::x5(st < 0 ? 10.0 : st));
}

TEST_CASE("Sim hookups: a KR chart of starters only still sends a returner, the best non-starter WR, CB or RB by returns")
{
    SimLab L;
    fsim::Team t0;
    const SimRoster r0 = fill_sim_team(L.w, L.A, t0);
    // the KR chart: three starters (the QB, the centre, the first corner)
    L.w.teams.at(L.A).depth.chart["special"]["KR"] = {r0.person[fsim::kPersonQB], r0.person[fsim::kPersonLine + 2], r0.person[fsim::kPersonDefender]};
    fsim::Team t;
    const SimRoster r = fill_sim_team(L.w, L.A, t);
    REQUIRE(!r.person[fsim::kPersonRET].empty());
    const Player* ret = L.w.player(r.person[fsim::kPersonRET]);
    REQUIRE(ret);
    CHECK((ret->group == "WR" || ret->group == "CB" || ret->group == "RB"));
    std::set<std::string> starters;
    for (int i = 0; i <= fsim::kPersonBacker + 1; ++i) starters.insert(r.person[static_cast<std::size_t>(i)]);
    CHECK(!starters.count(ret->id));
    // no healthy non-starter WR, CB or RB returns better
    for (const Player* p : L.w.on_team(L.A, Status::Roster)) {
        if (starters.count(p->id) || L.w.injured(*p) || !(p->group == "WR" || p->group == "CB" || p->group == "RB")) continue;
        CHECK(rating(L.w, *p, "returns") <= rating(L.w, *ret, "returns"));
    }
    std::set<std::string> seen;
    for (const auto& id : r.person)
        if (!id.empty()) CHECK(seen.insert(id).second);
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
