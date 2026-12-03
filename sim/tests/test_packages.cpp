// Defensive packages and the flexed tight end (Rob 2026-11-20; rulebook section 30).
#include <doctest/doctest.h>

#include "footballsim/game.h"
#include "footballsim/passplay.h"
#include "play_ids.h"

using namespace fsim;

namespace {

PassReport snap(int personnel, DefPackage pk, int te_side = 1, bool flex = false)
{
    PassSetup s;
    s.full_line = true;
    s.play = play_id("slant_flat");
    s.coverage = Coverage::Cover3;
    s.personnel = personnel;
    s.te_side = te_side;
    s.package = pk;
    s.te_flex = flex;
    s.seed = 4711;
    PassPlay p(s);
    return p.run();
}

} // namespace

TEST_CASE("the nickel: the linebacker over the tight end (the Sam), the nickel corner over the slot")
{
    // (#34 step 2b: the linebacker goes to the tight end's side; it was always slot 3, the right.)
    const PassReport left = snap(11, DefPackage::Nickel, 1);   // tight end left: the linebacker in 2
    const PassReport right = snap(11, DefPackage::Nickel, -1); // tight end right: the linebacker in 3
    CHECK(left.package == DefPackage::Nickel);
    CHECK(left.nickel_lb_left);
    CHECK(left.linebackers[2]);
    CHECK(!left.linebackers[3]);
    CHECK(left.roles[15 + 2] == SnapRole::Sam);
    CHECK(left.roles[15 + 3] == SnapRole::Nickel);
    CHECK(!right.nickel_lb_left);
    CHECK(right.linebackers[3]);
    CHECK(right.roles[15 + 2] == SnapRole::Nickel);
    CHECK(right.roles[15 + 3] == SnapRole::Sam);
    CHECK(left.roles[15 + 4] == SnapRole::Mike);
}

TEST_CASE("the dime and the big nickel")
{
    const PassReport dime = snap(10, DefPackage::Dime);
    CHECK(!dime.linebackers[2]);
    CHECK(!dime.linebackers[3]);
    CHECK(dime.roles[15 + 2] == SnapRole::Nickel);
    CHECK(dime.roles[15 + 3] == SnapRole::Dime);
    const PassReport big = snap(12, DefPackage::BigNickel);
    const int lb = big.nickel_lb_left ? 2 : 3;
    CHECK(big.linebackers[std::size_t(lb)]);
    CHECK(big.roles[std::size_t(15 + 5 - lb)] == SnapRole::BigNickel);
}

TEST_CASE("no package call: the old rule - base against two tight ends, else two defensive backs (the dime)")
{
    const PassReport heavy = snap(12, DefPackage::Auto);
    CHECK(heavy.package == DefPackage::Base);
    CHECK(heavy.linebackers[2]);
    CHECK(heavy.linebackers[3]);
    const PassReport eleven = snap(11, DefPackage::Auto);
    CHECK(eleven.package == DefPackage::Dime);
    CHECK(eleven.roles[15 + 3] == SnapRole::Dime);
}

TEST_CASE("the flexed tight end lines up in the slot, reported as a flex TE")
{
    const PassReport flex = snap(11, DefPackage::Nickel, 1, true);
    const PassReport inl = snap(11, DefPackage::Nickel, 1, false);
    CHECK(flex.te_flex);
    CHECK(flex.roles[1 + 1] == SnapRole::FlexTE); // receiver 1: the tight end when te_side is +1
    CHECK(inl.roles[1 + 1] == SnapRole::TightEnd);
    CHECK(!inl.te_flex);
}

TEST_CASE("games: the coordinator matches packages to personnel - mostly nickel, the dime on 3rd and long" * doctest::test_suite("slow"))
{
    std::array<int, kDefPackageCount> all{}, lng{};
    int flex = 0, plays = 0;
    for (int g = 0; g < 30; ++g) {
        GameSetup gs;
        gs.seed = 6100 + std::uint64_t(g);
        Game game(gs);
        game.play_all();
        for (const TeamStats& st : game.stats()) {
            for (int k = 0; k < kDefPackageCount; ++k) {
                all[std::size_t(k)] += st.def_packages[std::size_t(k)];
                lng[std::size_t(k)] += st.def_packages_long[std::size_t(k)];
            }
            flex += st.te_flex_snaps;
            plays += st.plays;
        }
    }
    int n = 0, nl = 0;
    for (int k = 0; k < kDefPackageCount; ++k) {
        n += all[std::size_t(k)];
        nl += lng[std::size_t(k)];
    }
    auto share = [&](DefPackage p) { return double(all[std::size_t(p)]) / n; };
    const double dime_long = double(lng[std::size_t(DefPackage::Dime)]) / nl;
    MESSAGE("base " << share(DefPackage::Base) << ", nickel " << share(DefPackage::Nickel) << ", dime " << share(DefPackage::Dime) << ", big nickel "
                    << share(DefPackage::BigNickel) << "; dime on 3rd and 7+ " << dime_long << "; flexed tight end on " << double(flex) / plays
                    << " of snaps");
    CHECK(all[std::size_t(DefPackage::Auto)] <= n / 50); // the 2-point tries keep the old rule
    CHECK(share(DefPackage::Nickel) > 0.45);
    CHECK(share(DefPackage::Base) > 0.12);
    CHECK(share(DefPackage::Base) < 0.35);
    CHECK(share(DefPackage::Dime) > 0.06);
    CHECK(share(DefPackage::Dime) < 0.20);
    CHECK(dime_long > 0.30);
}

TEST_CASE("the big nickel's snaps are the sixth defensive back's")
{
    // Every snap a big nickel: the man in defender slot 3 (the sixth DB) gets the big nickel's snaps.
    GameSetup gs;
    gs.seed = 6200;
    for (auto& row : gs.rules.package_mix) row = {0, 0, 0, 1};
    gs.rules.package_dime_long = 1;
    gs.rules.package_dime_two_minute = 1;
    gs.rules.injuries.on = false; // (a role test: a hurt sixth DB's snaps go to his stand-in)
    Game game(gs);
    game.play_all();
    int big = 0, nickel = 0;
    for (int t = 0; t < 2; ++t) {
        const PlayerLoad& sixth = game.load(t, kPersonDefender + 3);
        big += sixth.role_snaps[std::size_t(SnapRole::BigNickel)];
        nickel += game.load(t, kPersonDefender + 2).role_snaps[std::size_t(SnapRole::BigNickel)];
    }
    MESSAGE("big nickel snaps: the sixth DB " << big << ", the nickel corner " << nickel);
    CHECK(big > 70); // one game's defensive snaps, less his rest (93 with the 2026-11-22 off-day table; 76 after the swings)
    CHECK(nickel == 0);
}
