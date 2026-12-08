// #125 GM hot seat: pressure from owner standing, a response rolled by personality, each response a scaled shift of
// the value levers (horizon, risk, own picks, trade activity), back to normal at Neutral, and a Rebuild declared under
// pressure buying less patience (for you too).
#include <doctest/doctest.h>

#include "footballmgmt/direction.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/hot_seat.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/trades.h"
#include "footballmgmt/valuation.h"

using namespace fmgmt;

TEST_CASE("#125 pressure comes from owner standing: Low half, Very low full, none at Neutral or for your team")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 2);
    const std::string team = w.L.teams[0].id;
    auto& o = w.teams.at(team).owner;
    o.standing = 50;
    CHECK(hot_seat_pressure(w, team) == doctest::Approx(0.0));
    o.standing = 30;
    CHECK(hot_seat_pressure(w, team) >= 0.5 - 1e-9);
    CHECK(hot_seat_pressure(w, team) <= 0.75 + 1e-9);
    o.standing = 10;
    CHECK(hot_seat_pressure(w, team) == doctest::Approx(1.0));
    w.userTeam = team;
    CHECK(hot_seat_pressure(w, team) == doctest::Approx(0.0));
}

TEST_CASE("#125 a GM under pressure rolls a response; back at Neutral it's gone")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 2);
    for (const auto& t : w.L.teams) w.teams.at(t.id).owner.standing = 10;
    hot_seat_daily(w);
    int rolled = 0;
    for (const auto& t : w.L.teams) {
        const std::string r = hot_seat_response(w, t.id);
        CHECK((r == "all_in" || r == "hold_steady" || r == "play_safe" || r == "reset"));
        rolled += !r.empty();
        if (r != "reset" && !r.empty()) {
            CHECK(w.teams.at(t.id).hotSeat.lean >= 0.5 - 1e-9);
            CHECK(w.teams.at(t.id).hotSeat.lean <= 1.0 + 1e-9);
        }
    }
    CHECK(rolled == static_cast<int>(w.L.teams.size()));
    int n = 0;
    for (const auto& [k, v] : w.hotSeatRolls) n += v;
    CHECK(n == rolled);
    const std::string team = w.L.teams[1].id;
    w.teams.at(team).owner.standing = 50;
    hot_seat_daily(w);
    CHECK(hot_seat_response(w, team).empty());
    CHECK(hot_seat_horizon_pull(w, team) == doctest::Approx(0.0));
}

TEST_CASE("#125 each response moves the levers its own way, scaled by pressure x lean")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 2);
    const std::string team = w.L.teams[2].id;
    TeamFile& t = w.teams.at(team);
    // a pick of his own
    const DraftPick* own = nullptr;
    for (const auto& pk : w.picks)
        if (pk.owner == team && pk.usedOn.empty() && pk.round == 1) { own = &pk; break; }
    REQUIRE(own);
    const auto wt0 = horizon_weights(w, team);
    const double q0 = risk_quantile(w, team), pick0 = pick_trade_value(w, team, *own);
    CHECK(hot_seat_activity(w, team) == doctest::Approx(1.0));

    t.hotSeat.gm = gm_of(w, team);
    t.hotSeat.response = "all_in";
    t.hotSeat.lean = 1.0;
    t.hotSeat.pressure = 1.0;
    const auto wtA = horizon_weights(w, team);
    CHECK(hot_seat_horizon_pull(w, team) == doctest::Approx(1.0));
    CHECK(wtA[3] < wt0[3]); // the far future counts less
    CHECK(risk_quantile(w, team) == doctest::Approx(std::clamp(q0 + 0.15, 0.02, 0.98)));
    CHECK(pick_trade_value(w, team, *own) == doctest::Approx(pick0 * 0.7).epsilon(0.02));
    CHECK(hot_seat_activity(w, team) == doctest::Approx(1.6));
    CHECK(hot_seat_buyer(w, team));

    // half the pressure, half the shift
    t.hotSeat.pressure = 0.5;
    CHECK(hot_seat_horizon_pull(w, team) == doctest::Approx(0.5));
    CHECK(hot_seat_activity(w, team) == doctest::Approx(1.3));

    t.hotSeat.response = "play_safe";
    t.hotSeat.pressure = 1.0;
    CHECK(hot_seat_horizon_pull(w, team) == doctest::Approx(0.25));
    CHECK(risk_quantile(w, team) == doctest::Approx(std::clamp(q0 - 0.15, 0.02, 0.98)));
    CHECK(pick_trade_value(w, team, *own) == doctest::Approx(pick0 * 1.1).epsilon(0.02));
    CHECK(hot_seat_activity(w, team) == doctest::Approx(0.5));
    CHECK(!hot_seat_buyer(w, team));

    t.hotSeat.response = "hold_steady";
    CHECK(hot_seat_horizon_pull(w, team) == doctest::Approx(0.25));
    CHECK(risk_quantile(w, team) == doctest::Approx(q0));
    CHECK(hot_seat_activity(w, team) == doctest::Approx(1.0));

    // the reset: Rebuild's horizon alone, no win-now lean
    t.hotSeat.response = "reset";
    CHECK(hot_seat_horizon_pull(w, team) == doctest::Approx(0.0));
    CHECK(pick_trade_value(w, team, *own) == doctest::Approx(pick0).epsilon(0.02));
}

TEST_CASE("#125 Q6 a Rebuild declared under pressure buys less patience (your team too)")
{
    Franchise f(DataDir(), {"stage4-8", 2027});
    World& w = f.w();
    f.run_until(w.year.start + 2);
    const std::string a = w.L.teams[3].id, b = w.L.teams[4].id, c = w.L.teams[5].id;
    w.userTeam = c;
    REQUIRE(set_direction(w, a, "retool").empty());
    REQUIRE(set_direction(w, b, "retool").empty());
    REQUIRE(set_direction(w, c, "retool").empty());
    w.teams.at(a).owner.standing = 50; // Neutral: full patience
    w.teams.at(b).owner.standing = 30; // Low: half
    w.teams.at(c).owner.standing = 10; // Very low, and yours: a quarter
    REQUIRE(set_direction(w, a, "rebuild").empty());
    REQUIRE(set_direction(w, b, "rebuild").empty());
    REQUIRE(set_direction(w, c, "rebuild").empty());
    const double full = direction_loss_scale(w, a);
    CHECK(full < 1.0);
    CHECK(direction_loss_scale(w, b) == doctest::Approx(1.0 + (full - 1.0) * 0.5));
    CHECK(direction_loss_scale(w, c) == doctest::Approx(1.0 + (full - 1.0) * 0.25));
    // recovering later doesn't buy it back: the share is fixed when declared
    w.teams.at(b).owner.standing = 70;
    CHECK(direction_loss_scale(w, b) == doctest::Approx(1.0 + (full - 1.0) * 0.5));
}
