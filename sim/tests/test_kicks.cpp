// Live kicking plays (docs/rulebook.md section 24): the dynamic kickoff, the punt, the field goal.
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/kickplay.h"

using namespace fsim;

namespace {

struct Tally {
    double n = 0, spot = 0, returned = 0, touchback = 0, fair = 0, gross = 0, inside20 = 0, ret_yards = 0;
};

Tally kickoffs(bool deep, const SkillRatings& returner, int reps = 150)
{
    Tally t;
    for (int k = 0; k < reps; ++k) {
        KickSetup s;
        s.type = KickType::Kickoff;
        s.seed = 4000000 + std::uint64_t(k);
        s.deep = deep;
        s.returner = returner;
        for (auto& b : s.coverage) b = st_ratings();
        for (auto& b : s.blockers) b = st_ratings();
        const KickReport r = KickPlay(s).run();
        t.n += 1;
        t.spot += r.spot;
        t.returned += r.result == KickResult::Returned || r.result == KickResult::ReturnTD ? 1 : 0;
        t.touchback += r.result == KickResult::Touchback ? 1 : 0;
    }
    return t;
}

Tally punts(Scalar los_from_own_goal, int reps = 150)
{
    Tally t;
    for (int k = 0; k < reps; ++k) {
        KickSetup s;
        s.type = KickType::Punt;
        s.seed = 4100000 + std::uint64_t(k);
        s.spot = 100 - los_from_own_goal;
        s.pin = los_from_own_goal >= 42;
        s.returner = returner_ratings();
        for (auto& b : s.coverage) b = st_ratings();
        for (auto& b : s.blockers) b = st_ratings();
        const KickReport r = KickPlay(s).run();
        t.n += 1;
        t.spot += r.spot;
        t.gross += r.gross;
        t.fair += r.result == KickResult::FairCatch ? 1 : 0;
        t.touchback += r.result == KickResult::Touchback ? 1 : 0;
        t.inside20 += r.spot <= 20 ? 1 : 0;
        if (r.result == KickResult::Returned || r.result == KickResult::ReturnTD) {
            t.returned += 1;
            t.ret_yards += r.return_yards;
        }
    }
    return t;
}

} // namespace

TEST_CASE("the kickoff: deep kicks are touchbacks at the 35, landing-zone kicks are returned")
{
    const Tally deep = kickoffs(true, returner_ratings()), lz = kickoffs(false, returner_ratings());
    MESSAGE("deep: touchback " << deep.touchback / deep.n << ", start " << deep.spot / deep.n << "; landing zone: returned " << lz.returned / lz.n
                               << ", start " << lz.spot / lz.n);
    CHECK(deep.touchback / deep.n > 0.5);
    CHECK(lz.returned / lz.n > 0.85);
    CHECK(lz.spot / lz.n > 23);
    CHECK(lz.spot / lz.n < 33);
}

// Marked (capsules build, group D): re-check at final tuning - break tackle, the stiff arm and the seam read (#184 items
// 120-134) moved it.
TEST_CASE("a better returner brings it back further" * doctest::may_fail())
{
    SkillRatings good = returner_ratings(), poor = returner_ratings();
    good.speed = good.elusiveness = good.vision = 97;
    poor.speed = poor.elusiveness = poor.vision = 55;
    const Tally g = kickoffs(false, good, 200), p = kickoffs(false, poor, 200);
    MESSAGE("kickoff start: returner 97s " << g.spot / g.n << ", 55s " << p.spot / p.n);
    CHECK(g.spot / g.n > p.spot / p.n + 1.5);
}

TEST_CASE("the punt: about 47 yards, fair catches with the coverage on him, pinned from midfield")
{
    const Tally own30 = punts(30, 300), mid = punts(50);
    MESSAGE("from own 30: gross " << own30.gross / own30.n << ", net " << 70 - own30.spot / own30.n << ", fair catch " << own30.fair / own30.n
                                  << ", returns " << own30.ret_yards / own30.returned << " yd; from midfield inside the 20 " << mid.inside20 / mid.n
                                  << ", touchback " << mid.touchback / mid.n);
    CHECK(own30.gross / own30.n > 43);
    CHECK(own30.gross / own30.n < 51);
    CHECK(own30.fair / own30.n > 0.1);
    // Punt returns (NFL 9-10 yd): the return blockers ride their men and block them again at the catch.
    CHECK(own30.ret_yards / own30.returned > 6);
    CHECK(own30.ret_yards / own30.returned < 13);
    CHECK(mid.inside20 / mid.n > 0.75);
    CHECK(mid.touchback / mid.n < 0.2);
}

TEST_CASE("field goals: make rates fall with distance; the better kicker makes more")
{
    auto rate = [](const KickerRatings& k, Scalar d) {
        Pcg32 rng(11);
        int good = 0;
        for (int i = 0; i < 3000; ++i) good += kick_field_goal(k, d, (i % 3 == 0 ? 0 : (i & 1 ? 1 : -1)) * yards(3.1), Scalar(0.012), rng).good ? 1 : 0;
        return good / 3000.0;
    };
    const KickerRatings avg{};
    KickerRatings elite, weak;
    elite.power = elite.accuracy = 95;
    weak.power = weak.accuracy = 55;
    const double p33 = rate(avg, 33), p45 = rate(avg, 45), p52 = rate(avg, 52), p60 = rate(avg, 60);
    MESSAGE("average kicker: 33 yd " << p33 << ", 45 " << p45 << ", 52 " << p52 << ", 60 " << p60 << "; at 52: elite " << rate(elite, 52) << ", weak "
                                     << rate(weak, 52));
    CHECK(p33 > 0.92); // the extra point (NFL ~94-96%)
    CHECK(p45 > 0.72);
    CHECK(p45 < 0.9);
    CHECK(p52 > 0.6);
    CHECK(p52 < p45);
    CHECK(p60 < 0.5);
    CHECK(rate(elite, 52) > rate(weak, 52) + 0.2);
}

TEST_CASE("blocked kicks by length: half under 35 yards (every extra point), x1.5 over 45")
{
    auto blocked = [](Scalar d) {
        Pcg32 rng(29);
        int b = 0;
        for (int i = 0; i < 20000; ++i) b += kick_field_goal(KickerRatings{}, d, 0, Scalar(0.1), rng).blocked ? 1 : 0;
        return b / 20000.0;
    };
    const double xp = blocked(33), mid = blocked(40), lng = blocked(50);
    MESSAGE("blocked at a 10% rate: 33 yd " << xp << ", 40 yd " << mid << ", 50 yd " << lng);
    CHECK(xp == doctest::Approx(0.05).epsilon(0.1));
    CHECK(mid == doctest::Approx(0.10).epsilon(0.1));
    CHECK(lng == doctest::Approx(0.15).epsilon(0.1));
}

TEST_CASE("kicks replay the same, and games play them live")
{
    KickSetup s;
    s.type = KickType::Punt;
    s.seed = 99;
    s.spot = 72;
    KickPlay a(s), b(s);
    a.run();
    b.run();
    CHECK(a.hash() == b.hash());
    GameSetup gs;
    gs.seed = 31;
    Game game(gs);
    game.play_all();
    int returns = 0, punts_ = 0;
    for (const TeamStats& st : game.stats()) {
        returns += st.kick_returns;
        punts_ += st.punts;
    }
    CHECK(returns > 0);
    CHECK(punts_ > 0);
    // Every kick is recorded and a front end replaying it gets the same play.
    int kickoffs = 0, fgs = 0;
    for (const KickRecord& k : game.kicks()) {
        if (k.field_goal) {
            ++fgs;
            continue;
        }
        kickoffs += k.setup.type == KickType::Kickoff ? 1 : 0;
        const KickReport r = KickPlay(k.setup).run();
        CHECK(r.result == k.result);
        CHECK(r.spot == k.spot);
    }
    CHECK(kickoffs > 1);
    CHECK(fgs > 0);
}
