// The rookie scale by league size (FA-opening cap room, Rob 2026-11-25): a pick is priced at its 32-team equivalent, so
// an 8-team league's rookies cost what a 32-team league's do and its teams reach free agency with room.
#include <doctest/doctest.h>

#include "footballmgmt/contracts.h"
#include "footballmgmt/franchise.h"

using namespace fmgmt;

TEST_CASE("rookie scale by league size: a pick is priced at its 32-team equivalent (the 8-team league's FA-opening room)")
{
    Franchise small{DataDir(), {"stage4-8", 2027}};
    Franchise full{DataDir(), {"default-32", 2027}};
    CHECK(rookie_scale_pick(full.w(), 1) == 1);
    CHECK(rookie_scale_pick(full.w(), 33) == 33); // a 32-team league is unchanged
    CHECK(rookie_scale_pick(full.w(), 257) == 257);
    CHECK(rookie_scale_pick(small.w(), 1) == 1);
    CHECK(rookie_scale_pick(small.w(), 9) == 33); // 8 teams: the second round's first pick
    CHECK(rookie_scale_pick(small.w(), 56) == 221);
    // so an 8-team team's seven picks cost about what a 32-team team's seven do, not a first-rounder each
    const Player& p = small.w().st.players.front();
    const Contract last = rookie_contract(small.w(), p, small.w().L.teams[0].id, 7, 56, 2027);
    CHECK(last.total_value() < rookie_scale(small.w(), 64, 2027).first);
}

TEST_CASE("rookie raise cap: a year lifted to a projected minimum stays legal when the projection later drops (the 2045 soak case)")
{
    // A late pick signed while next season's cap is projected high (a TV-deal jump): his year two is lifted to that
    // year's minimum, a raise above 25 % of year one - legal, the minimum sets it. When the projection is revised down
    // the year sits above the new minimum; it must still count as a minimum year, not a 25 % breach.
    Franchise f{DataDir(), {"default-32", 2027}};
    World& w = f.w();
    REQUIRE(w.figures.minimumGrowsWithCap);
    const int s = w.year.season;
    const Money now = league_cap(w, s);
    w.capBySeason[s + 1] = now * 3 / 2;
    const Player& p = w.st.players.front();
    const Contract rk = rookie_contract(w, p, w.L.teams[0].id, 7, 250, s);
    REQUIRE(rk.years.size() >= 2);
    CHECK(rk.years[1].atMinimum);
    CHECK(rk.years[1].base - rk.years[0].base > rk.years[0].base / 4); // above the 25 % cap, set by the minimum
    CHECK(check_contract_shape(w, rk).empty());
    w.capBySeason[s + 1] = now * 29 / 20; // the projection drops: year two is now above the minimum
    CHECK(rk.years[1].base > minimum_salary(w, 1, s + 1));
    CHECK(check_contract_shape(w, rk).empty());
}
