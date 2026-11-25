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
