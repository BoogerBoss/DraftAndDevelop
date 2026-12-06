// Special-teams units (backlog #48; docs/rulebook.md section 24): the depth chart, each man's own
// ratings, snaps and energy per unit role, the coordinator, fakes and return fouls.
#include <doctest/doctest.h>

#include <algorithm>
#include <set>

#include "footballsim/game.h"
#include "footballsim/kickplay.h"

using namespace fsim;

namespace {

bool is_starter(int p)
{
    return p == kPersonTE || p == kPersonDefender + 0 || p == kPersonDefender + 1 || p == kPersonDefender + 2 || p == kPersonDefender + 4 ||
           p == kPersonDefender + 5 || p == kPersonDefender + 6 || p == kPersonReceiver + 0 || p == kPersonReceiver + 3 || p == kPersonReceiver + 4;
}

} // namespace

TEST_CASE("the default special-teams depth chart: ten different men a unit, starters capped, the fastest as gunners")
{
    Team t;
    t.st_core[1].speed = 97; // a burner among the aces (the first 5 of the core)
    const SpecialTeamsDepth d = default_st_depth(t, 2);
    CHECK(d.set);
    CHECK(d.kick_returner == kPersonRET);
    for (const auto* unit : {&d.kickoff, &d.kick_return, &d.punt, &d.punt_return}) {
        std::set<int> seen(unit->begin(), unit->end());
        CHECK(seen.size() == 10);
        int starters = 0;
        for (int p : *unit) {
            CHECK(p != kPersonRET);
            CHECK(p != kPersonQB);
            CHECK((p < kPersonLine || p >= kPersonDefender)); // no linemen
            starters += is_starter(p) ? 1 : 0;
        }
        CHECK(starters <= 2);
    }
    CHECK((d.punt[0] == kPersonST0 + 1 || d.punt[1] == kPersonST0 + 1)); // the burner is a gunner
    // The aces are on every unit.
    for (const auto* unit : {&d.kickoff, &d.kick_return, &d.punt, &d.punt_return})
        for (int a = 0; a < t.st_aces; ++a) CHECK(std::find(unit->begin(), unit->end(), kPersonST0 + a) != unit->end());
}

TEST_CASE("each man on a unit plays with his own ratings: a poor core makes worse coverage" * doctest::test_suite("slow"))
{
    // The same kicks, a strong and a weak core on the kicking team: the weak one gives up more.
    auto kick_returns = [](int core) {
        double yards = 0, n = 0;
        for (int g = 0; g < 300; ++g) { // (150 until Cover 6 moved the games' kicks: the gap sat at the bar)
            GameSetup gs;
            gs.seed = 70000 + std::uint64_t(g);
            // The kicking team's units fixed to its default chart (the core on them), then the core's
            // ratings changed - the same men, better or worse. (Left to the default, a weak core is just
            // left off the units: the bench and the backers cover instead.)
            gs.teams[0].st_depth = default_st_depth(gs.teams[0]);
            for (SkillRatings& r : gs.teams[0].st_core) r.speed = r.tackling = r.pursuit = r.block_shedding = core;
            Game game(gs);
            game.play_all();
            for (const KickRecord& k : game.kicks()) {
                // Kickoffs only: a punt's fair catch picks which ones are returned (a strong coverage gets more fair
                // catches and the returns left are the roomy ones).
                if (k.field_goal || k.kicking != 0 || k.setup.type != KickType::Kickoff) continue;
                // Each kickoff ten times on other seeds (#34 the back: ~480 returns an arm left the
                // difference within its noise, about 0.6 yd).
                for (int rep = 0; rep < 10; ++rep) {
                    KickSetup ks = k.setup;
                    ks.seed += std::uint64_t(rep) * 7777ULL;
                    const KickReport r = KickPlay(ks).run();
                    if (r.result == KickResult::Returned || r.result == KickResult::ReturnTD) {
                        yards += r.return_yards;
                        n += 1;
                    }
                }
            }
        }
        return yards / n;
    };
    const double strong = kick_returns(95), weak = kick_returns(50);
    MESSAGE("return yards against a 95 core " << strong << ", a 50 core " << weak);
    CHECK(weak > strong + 0.7); // (1.0 until the league-average scrambles moved the kicks: 0.98, at the bar; noise ~0.6)
}

TEST_CASE("units snap and tire: special teamers get unit snaps in their roles, kicks cost energy")
{
    GameSetup gs;
    gs.seed = 818;
    Game game(gs);
    game.play_all();
    int core_snaps = 0, gunner = 0, cover = 0, returner = 0;
    for (int t = 0; t < 2; ++t) {
        for (int k = 0; k < 8; ++k) {
            const PlayerLoad& pl = game.load(t, kPersonST0 + k);
            core_snaps += pl.snaps;
            gunner += pl.role_snaps[std::size_t(SnapRole::Gunner)];
            cover += pl.role_snaps[std::size_t(SnapRole::KickCover)];
        }
        returner += game.load(t, kPersonRET).role_snaps[std::size_t(SnapRole::KickReturner)] + game.load(t, kPersonRET).role_snaps[std::size_t(SnapRole::PuntReturner)];
    }
    MESSAGE("core snaps " << core_snaps << " (gunner " << gunner << ", kickoff cover " << cover << "), returner " << returner);
    CHECK(core_snaps > 0);
    CHECK(gunner > 0);
    CHECK(cover > 0);
    CHECK(returner > 0);
    CHECK(game.stats()[0].st_snaps > 0);
    CHECK(game.load(0, kPersonST0).workload > 0);
}

TEST_CASE("the special teams coordinator: a strong one's returns go further than a weak one's" * doctest::test_suite("slow"))
{
    auto returns = [](int coach) {
        double yards = 0, n = 0;
        for (int k = 0; k < 3000; ++k) { // (#34 the back: at 600 the difference was within its noise)
            KickSetup s;
            s.type = KickType::Kickoff;
            s.seed = 50000 + std::uint64_t(k);
            for (auto& c : s.coverage) c = st_ratings();
            for (auto& b : s.blockers) b = st_ratings();
            s.returner = returner_ratings();
            s.return_coach = Scalar(coach) / 100;
            const KickReport r = KickPlay(s).run();
            if (r.result == KickResult::Returned || r.result == KickResult::ReturnTD) {
                yards += r.return_yards;
                n += 1;
            }
        }
        return yards / n;
    };
    const double good = returns(100), poor = returns(0);
    MESSAGE("kick returns: return coach 100 " << good << " yd, 0 " << poor);
    // +0.57 before the tackle rework; +0.32 after (10,000 kicks; +0.45 with the AI's dives off): the dive catches a
    // returner the coach's lanes sprang (Rob 2026-12-05).
    CHECK(good > poor + 0.25);
}

TEST_CASE("fakes and return fouls happen, rarely" * doctest::test_suite("slow"))
{
    int fakes = 0, made = 0, fouls = 0;
    for (int g = 0; g < 400; ++g) {
        GameSetup gs;
        gs.seed = 92000 + std::uint64_t(g);
        Game game(gs);
        game.play_all();
        for (int t = 0; t < 2; ++t) {
            fakes += game.stats()[std::size_t(t)].fakes;
            made += game.stats()[std::size_t(t)].fakes_made;
            fouls += game.stats()[std::size_t(t)].st_fouls;
        }
    }
    MESSAGE("400 games: fakes " << fakes << " (" << made << " made), return fouls " << fouls);
    CHECK(fakes > 0);
    CHECK(fakes < 80); // well under one a team-game
    CHECK(made > 0);
    CHECK(fouls > 0);
    CHECK(fouls < 400);
}
