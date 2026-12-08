#pragma once

// The coaching adapter (docs/handoffs/sim-integration-notes.md 3.7; sim brief 2026-11-20): management's
// per-team coaching record (duties.h, staff ratings 1-20) into the sim's game-day coaching
// (fsim::CoachingContext and the head coach / coordinators on fsim::Team, 0-100 with 50 average). It
// lives on the management side so the sim stays free of management code; call it wherever a league game
// is set up, once per team, before the game starts. Header-only: it only fills plain structs.

#include <algorithm>
#include <cmath>

#include "footballmgmt/duties.h"
#include "footballsim/game.h"

namespace fmgmt {

namespace sim_coaching_detail {
// A 1-20 staff rating on the sim's 0-100 scale (x 5).
inline int x5(double v) { return std::clamp(static_cast<int>(std::lround(v * 5)), 0, 100); }
// A 1-20 trait as the sim keeps it (1-20).
inline int trait(double v) { return std::clamp(static_cast<int>(std::lround(v)), 1, 20); }
} // namespace sim_coaching_detail

// Fill team's game-day coaching from management's record. What the record doesn't carry stays as it is
// on the team: the defensive coordinator's call dials (aggression, man lean, disguise, ...). The head coach's
// aggression is his #95 Aggression tendency (1-20 x 5, as the ratings: 10, neither end, is the sim's 50). The special teams coordinator (CoachingContext::st_coach) is the special-teams duty's
// rating x 5 (queue 1).
inline void apply_coaching(const CoachingRecord& r, fsim::Team& team)
{
    using namespace sim_coaching_detail;
    fsim::CoachingContext& c = team.coaching;
    c.hc_calls_offence = r.hcCallsOffence;
    c.hc_calls_defence = r.hcCallsDefence;
    c.effect_hc = static_cast<fsim::Scalar>(std::clamp(r.effectHc, 0.0, 1.0));
    c.effect_oc = static_cast<fsim::Scalar>(std::clamp(r.effectOc, 0.0, 1.0));
    c.effect_dc = static_cast<fsim::Scalar>(std::clamp(r.effectDc, 0.0, 1.0));
    c.scheme_off = trait(r.schemeOff); // the sim keeps scheme knowledge on 1-20
    c.scheme_def = trait(r.schemeDef);
    c.plan_off = x5(r.planOff);
    c.st_coach = x5(r.specialTeams);
    c.plan_def = x5(r.planDef);
    c.situational_off = r.situationalOff < 0 ? -1 : x5(r.situationalOff); // -1: nobody holds it (the sim's own cover)
    c.situational_def = r.situationalDef < 0 ? -1 : x5(r.situationalDef);
    c.influence_hc = x5(r.influenceHc);
    c.influence_off = x5(r.influenceOff);
    c.influence_def = x5(r.influenceDef);
    // The head coach: game management and play calling (unstretched; the sim stretches them by effect_hc),
    // his mind traits.
    team.hc.game_management = x5(r.hcGameManagement);
    team.hc.aggression = x5(r.hcAggression);
    team.hc.play_calling = x5(r.hcPlayCalling);
    team.hc.consistency = trait(r.hc.consistency);
    team.hc.concentration = trait(r.hc.concentration);
    team.hc.clutch = trait(r.hc.clutch);
    team.hc.resilience = trait(r.hc.resilience);
    // Whoever calls each side (the coordinator, or another coach - the sim reads the side's caller from oc /
    // dc unless the head coach takes it).
    team.oc.play_calling = x5(r.offCaller.playCalling);
    team.oc.consistency = trait(r.offCaller.consistency);
    team.oc.concentration = trait(r.offCaller.concentration);
    team.oc.clutch = trait(r.offCaller.clutch);
    team.oc.resilience = trait(r.offCaller.resilience);
    team.dc.play_calling = x5(r.defCaller.playCalling);
    team.dc.consistency = trait(r.defCaller.consistency);
    team.dc.concentration = trait(r.defCaller.concentration);
    team.dc.clutch = trait(r.defCaller.clutch);
    team.dc.resilience = trait(r.defCaller.resilience);
    // #95 tendencies (1-20, the sim's scale): the sim reads the calling seat's (Game::caller_tend), so they go on
    // whoever calls each side - the head coach when he takes it. Offence: run <-> pass and tempo; defence: its
    // caller's run <-> pass (the box). Patience and trick plays are the head coach's (the sim reads neither yet).
    // Until 2026-12-02 only aggression was sent, so every play-caller played 10 (#14 B4 item 7).
    fsim::CoachTendencies& off = r.hcCallsOffence ? team.hc.tend : team.oc.tend;
    off.pass_first = trait(r.offRunPass);
    off.tempo = trait(r.offTempo);
    fsim::CoachTendencies& def = r.hcCallsDefence ? team.hc.tend : team.dc.tend;
    def.pass_first = trait(r.defRunPass);
    team.hc.tend.patience = trait(r.hcPatience);
    team.hc.tend.trick_plays = trait(r.trickPlays);
}

} // namespace fmgmt
