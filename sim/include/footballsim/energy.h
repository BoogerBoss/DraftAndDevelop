#pragma once

// In-game energy (Rob 2026-11-20; docs/design/proposals/32-rust-fatigue-wear.md section 1;
// docs/rulebook.md section 25). Every number is a placeholder to tune.
//
// Each player has energy 0..100, live in the game. A play he's on the field for costs what he did
// on it (as the sim measured it: how far he moved, how far at a sprint, how long he was in a block
// or a grip), scaled by his stamina; between plays he gets some back - more on the sideline, less
// as his game workload builds. Below 80 his ratings drop: physical most, technical and mental a
// little. The coaches rotate tired players out and toward each slot's planned share of the snaps.

#include <array>

#include "footballsim/drill.h"
#include "footballsim/passplay.h"
#include "footballsim/scalar.h"

namespace fsim {

struct EnergyRules {
    bool on = true;
    // Cost of a play (before the stamina scale): standing there, every metre he moved, every metre at
    // a sprint (over 6 m/s) past the first 20, every second in a block or a grip.
    // (T: a receiver's normal snap about 3.6, a lineman's 4.0, a deep route 10, a 75-yard run 31 -
    // the proposal's 3.5 / 6 / 25-35.)
    Scalar base_cost = Scalar(0.8);
    Scalar per_metre = Scalar(0.14);
    Scalar per_fast_metre = Scalar(0.45);
    Scalar fast_free = 20;
    Scalar per_engaged_s = Scalar(1.1);
    // Recovery each play (before the stamina and workload scales): on the field between snaps (a
    // hurry-up: less), on the sideline (every play, the opponent's too: kicks included), a timeout
    // or the two-minute warning, between quarters.
    Scalar field_recovery = Scalar(0.5); // Rob 2026-12-03: more movement in energy through the game (was 2.5, 1, 5; sideline 0.8 -> 1.2 the same day: dips, then he recovers)
    Scalar hurry_recovery = Scalar(0.2);
    Scalar bench_recovery = Scalar(1.2);
    Scalar timeout_recovery = 4;
    Scalar quarter_recovery = 6;
    // Game workload slows recovery: x (1 - slow x workload / capacity), never below the floor;
    // capacity = base + stamina / 99 x per_stamina. Halftime clears a third of it and takes him most
    // of the way back to his kickoff level.
    Scalar workload_slow = Scalar(0.4);
    Scalar workload_floor = Scalar(0.6);
    Scalar capacity_base = 120;
    Scalar capacity_stamina = 120;
    Scalar halftime_clear = Scalar(1.0 / 3.0);
    Scalar halftime_back = Scalar(0.9);
    // Low stamina softened (Rob 2026-12-03): below soft_from, each point of stamina (and of recovery) under it counts
    // soft_k of a point - in what a play costs, how fast he gets it back and his workload capacity. 75 and up as rated.
    Scalar soft_from = 75;
    Scalar soft_k = Scalar(0.35);
    // Effects below this energy, rating points per energy point under it.
    Scalar effect_from = 80;
    Scalar physical = Scalar(0.3);
    Scalar technical = Scalar(0.1);
    Scalar mental = Scalar(0.1);
    // Substitutions (normal rotation): out below, back in at. Offensive linemen (Rob 2026-11-20): only
    // when spent - out below ol_out_at, back at ol_back_at - and never for a planned share. QBs never.
    Scalar out_at = 72;
    Scalar back_at = 88;
    Scalar ol_out_at = 50;
    Scalar ol_back_at = 70;
    // The back seven (corners, safeties, linebackers; Rob 2026-12-03 with the slower recovery): they play through being
    // tired - out below back7_out_at, back at back7_back_at - so they keep their 85-100% of the snaps.
    Scalar back7_out_at = 50;
    Scalar back7_back_at = 65;
    // Planned shares of the snaps (proposal #32 placeholders): a starter rotates out for a snap when
    // he's above his slot's share so far and his backup is fresh.
    Scalar share_rb = Scalar(0.62);
    Scalar share_wr = Scalar(0.90);
    Scalar share_edge = Scalar(0.80);
    Scalar share_dt = Scalar(0.68);
    Scalar share_lb = Scalar(0.93);
    Scalar share_db = Scalar(0.97);
    Scalar fresh = 85; // a backup this fresh can take a rotation snap
    // Kickoff energy from fatigue (0..1) and the cap from wear (0..1): min(100 - 30 F, 100 - 20 W).
    Scalar kickoff_fatigue = 30;
    Scalar wear_cap = 20;
};

// A play's cost for a player with this stamina (0..100).
Scalar play_cost(const BodyEffort& e, int stamina, const EnergyRules& r);
// How much of a recovery amount he gets back: stamina and the game's workload so far.
Scalar recovery_scale(int stamina, int recovery, Scalar workload, const EnergyRules& r); // #89 C: recovery sets the rate, stamina the capacity
Scalar workload_capacity(int stamina, const EnergyRules& r);
// His ratings for this snap at this energy (nothing changes at effect_from or above).
void tire(SkillRatings& s, Scalar energy, const EnergyRules& r);
void tire(LinemanRatings& s, Scalar energy, const EnergyRules& r);
void tire(QbRatings& s, Scalar energy, const EnergyRules& r);
// The word for it (09 6g: states show as words): fresh 90+, good 80-90, tired 60-80, exhausted.
const char* energy_word(Scalar energy);

} // namespace fsim
