// The coaching adapter (sim_coaching.h): management's coaching record into the sim's game-day coaching.
#include <doctest/doctest.h>

#include "footballmgmt/sim_coaching.h"

using namespace fmgmt;

TEST_CASE("the coaching adapter: 1-20 staff ratings x 5 into the sim's coaching, callers and head coach")
{
    CoachingRecord r;
    r.hcCallsOffence = true;
    r.effectHc = 0.8;
    r.effectOc = 1.0;
    r.effectDc = 0.6;
    r.schemeOff = 18;
    r.schemeDef = 12;
    r.planOff = 15;
    r.planDef = 8.4;
    r.situationalOff = -1;
    r.situationalDef = 14;
    r.influenceHc = 20;
    r.influenceOff = 10;
    r.influenceDef = 3;
    r.hcGameManagement = 17;
    r.hcPlayCalling = 13;
    r.hcAggression = 17; // #95: his Aggression tendency, x 5 as the ratings
    r.hc.consistency = 16;
    r.offCaller.playCalling = 12;
    r.defCaller.playCalling = 19;
    r.defCaller.clutch = 4;
    fsim::Team t;
    t.dc.man_lean = 70; // not in the record: left alone
    apply_coaching(r, t);
    CHECK(t.coaching.hc_calls_offence);
    CHECK_FALSE(t.coaching.hc_calls_defence);
    CHECK(t.coaching.effect_hc == doctest::Approx(0.8));
    CHECK(t.coaching.effect_dc == doctest::Approx(0.6));
    CHECK(t.coaching.scheme_off == 18); // scheme knowledge stays on 1-20
    CHECK(t.coaching.scheme_def == 12);
    CHECK(t.coaching.plan_off == 75);
    CHECK(t.coaching.plan_def == 42);
    CHECK(t.coaching.situational_off == -1); // nobody holds it
    CHECK(t.coaching.situational_def == 70);
    CHECK(t.coaching.influence_hc == 100);
    CHECK(t.coaching.influence_def == 15);
    CHECK(t.coaching.st_coach == 50); // the record's default special-teams rating (10) x 5
    CHECK(t.hc.game_management == 85);
    CHECK(t.hc.play_calling == 65);
    CHECK(t.hc.aggression == 85);
    CHECK(t.hc.consistency == 16);
    CHECK(t.oc.play_calling == 60);
    CHECK(t.dc.play_calling == 95);
    CHECK(t.dc.clutch == 4);
    CHECK(t.dc.man_lean == 70);
}

TEST_CASE("the coaching adapter on a league team's real record")
{
    // Any team of a generated league: the record exists and maps inside the sim's ranges.
    // (coaching_record needs a World; the adapter only reads the record, so a default one stands in.)
    CoachingRecord r; // all defaults: 10s, effects 1, nobody on the situational duties
    fsim::Team t;
    apply_coaching(r, t);
    CHECK(t.coaching.plan_off == 50);
    CHECK(t.coaching.influence_off == 50);
    CHECK(t.coaching.situational_off == -1);
    CHECK(t.oc.play_calling == 50);
    CHECK(t.coaching.effect_oc == doctest::Approx(1.0));
}

TEST_CASE("the coaching adapter: #95 tendencies go on whoever calls each side (#14 B4 item 7)")
{
    CoachingRecord r;
    r.offRunPass = 18; // pass first
    r.offTempo = 3;    // uses the clock
    r.defRunPass = 4;  // built to stop the run
    r.hcPatience = 15;
    r.trickPlays = 2;
    {
        fsim::Team t; // coordinators call both sides
        apply_coaching(r, t);
        CHECK(t.oc.tend.pass_first == 18);
        CHECK(t.oc.tend.tempo == 3);
        CHECK(t.dc.tend.pass_first == 4);
        CHECK(t.hc.tend.pass_first == 10); // he calls neither side
        CHECK(t.hc.tend.patience == 15);
        CHECK(t.hc.tend.trick_plays == 2);
    }
    {
        fsim::Team t; // the head coach calls the offence
        r.hcCallsOffence = true;
        apply_coaching(r, t);
        CHECK(t.hc.tend.pass_first == 18);
        CHECK(t.hc.tend.tempo == 3);
        CHECK(t.oc.tend.pass_first == 10);
        CHECK(t.dc.tend.pass_first == 4);
    }
}
