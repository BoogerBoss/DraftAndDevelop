// Pass protection (docs/research/football-philosophy/13 4.1-4.6; Phase A3): the count, the Mike,
// the slide, Jet and the half slide.
#include <doctest/doctest.h>

#include <string>

#include "footballsim/passplay.h"

using namespace fsim;

namespace {

PassSetup eleven(int play, Coverage cov, std::uint64_t seed)
{
    PassSetup s;
    s.play = play;
    s.coverage = cov;
    s.full_line = true;
    s.seed = seed;
    s.disguise = 0;
    return s;
}

constexpr int kSmash = 2; // a rhythm concept (not the quick game)

} // namespace

TEST_CASE("the centre names the Mike: the middle linebacker against four down")
{
    for (Coverage cov : {Coverage::Cover3, Coverage::Cover2, Coverage::Cover4}) {
        PassSetup s = eleven(kSmash, cov, 3);
        s.line[2].anticipation = 100; // no declaration errors
        s.qb.decisions = 100;
        PassPlay p(s);
        MESSAGE(std::string(to_string(cov)) << ": Mike = defender " << p.declared_mike() << " (" << std::string(to_string(p.job(p.declared_mike())))
                                            << "), slide " << p.slide_side() << ", " << std::string(to_string(p.protection_call())));
        CHECK(p.declared_mike() == 4);
        CHECK_FALSE(p.report().declare_error);
    }
}

TEST_CASE("a poor pre-snap centre gets the call wrong more often (a sharp QB fixes some)")
{
    auto errors = [](int center, int qb) {
        int n = 0;
        for (int i = 0; i < 400; ++i) {
            PassSetup s = eleven(kSmash, Coverage::Cover0, 100 + std::uint64_t(i));
            s.line[2].anticipation = center;
            s.qb.decisions = qb;
            if (PassPlay(s).report().declare_error) ++n;
        }
        return n;
    };
    const int poor = errors(0, 0), poor_sharp_qb = errors(0, 100), sharp = errors(100, 0);
    MESSAGE("declaration errors /400 vs cover 0: centre 0 " << poor << ", with a 100 QB " << poor_sharp_qb << ", centre 100 " << sharp);
    CHECK(poor > 40);
    CHECK(poor_sharp_qb < poor / 3);
    CHECK(sharp == 0);
}

TEST_CASE("Jet keeps the guards on the tackles; the half slide puts the centre on the slide-side tackle")
{
    auto blocker_of_left_tackle = [](Protection prot) {
        PassSetup s = eleven(kSmash, Coverage::Cover3, 9);
        s.protection = prot;
        PassPlay p(s);
        while (p.world().time() < Scalar(0.4)) p.step();
        for (int k = 0; k < 5; ++k)
            if (p.world().link_between(p.lineman(k), p.rusher(1)) != kNoLink) return k;
        return -1;
    };
    CHECK(blocker_of_left_tackle(Protection::Jet) == 1);        // the left guard
    CHECK(blocker_of_left_tackle(Protection::HalfSlideL) == 2); // the centre
}

TEST_CASE("in a half slide the back checks the man side before he releases; in Jet he's out at the snap")
{
    auto back_x = [](Protection prot) {
        PassSetup s = eleven(kSmash, Coverage::Cover3, 21);
        s.protection = prot;
        PassPlay p(s);
        const Vec2 start = p.world().body(p.receiver(4)).pos;
        const Input hold{}; // a QB who doesn't throw: the back's route runs
        while (p.world().time() < Scalar(0.9) && p.phase() == PlayPhase::Dropback) p.step(&hold);
        return double(length(p.world().body(p.receiver(4)).pos - start) / kMetresPerYard);
    };
    const double jet = back_x(Protection::Jet), slide = back_x(Protection::HalfSlideR);
    MESSAGE("the back's travel by 0.9 s (a flat route): jet " << jet << " yd, half slide " << slide << " yd");
    CHECK(jet > slide + 1.0);
}

TEST_CASE("the count picks the protection: Jet against five potential rushers, a half slide against six or more")
{
    int jet = 0, slide = 0;
    for (int i = 0; i < 40; ++i) {
        if (PassPlay(eleven(kSmash, Coverage::Cover3, 500 + std::uint64_t(i))).protection_call() == Protection::Jet) ++jet;
        const Protection p0 = PassPlay(eleven(kSmash, Coverage::Cover0, 500 + std::uint64_t(i))).protection_call();
        if (p0 == Protection::HalfSlideL || p0 == Protection::HalfSlideR) ++slide;
    }
    MESSAGE("cover 3: jet " << jet << "/40; cover 0: half slide " << slide << "/40");
    CHECK(slide == 40);
    // The quick game is always Jet.
    CHECK(PassPlay(eleven(1, Coverage::Cover0, 7)).protection_call() == Protection::Jet);
}

TEST_CASE("protection is deterministic")
{
    for (Protection prot : {Protection::Jet, Protection::HalfSlideL, Protection::HalfSlideR}) {
        PassSetup s = eleven(kSmash, Coverage::FireZone, 44);
        s.protection = prot;
        PassPlay a(s), b(s);
        a.run();
        b.run();
        CHECK(a.hash() == b.hash());
    }
}
