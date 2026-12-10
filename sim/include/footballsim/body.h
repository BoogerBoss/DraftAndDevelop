#pragma once

#include <cstdint>

#include "footballsim/vec.h"

namespace fsim {

using BodyId = std::uint16_t;
inline constexpr BodyId kNoBody = 0xffff;

enum class Side : std::uint8_t { Offense, Defense };

enum class Posture : std::uint8_t {
    Upright,
    Stumbling, // balance low: drive force cut until it recovers
    Fallen,    // on the ground: no drive, immovable obstacle, gets up after get_up_time
};

// His measured size from management's card (#184 sim item 1, the height and arm length entries; Locked 2026-12-06),
// in inches as the card shows them. -1 = not sent: his kind's average (BodyParams below), and every reach "over his
// group's average" is zero, so nothing moves until management sends them. arm_avg is his position group's average
// arm, sent with his own, since reach is measured against it. shoulders (player capsules, Part 1; Not set, to rule in
// the Person Bible) is his width: -1 = from his weight.
struct BodySize {
    Scalar height = -1;    // in
    Scalar arm = -1;       // in
    Scalar arm_avg = -1;   // in, his group's average
    Scalar shoulders = -1; // in
    Scalar hand = -1;      // in, his hand span (#184 Unreal item 4: the picture draws his hands to it; the sim reads nothing)
};

// Physical traits of a body (HANDOFF section 5.1). Later these are derived from ratings:
// strength -> max_drive_force, footwork x surface -> traction, technique -> pad_level,
// balance -> base_width.
struct BodyParams {
    Scalar mass = 100;                  // kg
    Scalar radius = Scalar(0.35);       // m
    Scalar max_speed = Scalar(7.5);     // m/s, cruising
    Scalar sprint_speed = Scalar(9.0);  // m/s, with sprint held
    Scalar max_drive_force = 650;       // N, strongest push/accel force the legs can make
    Scalar traction = Scalar(0.8);      // friction coefficient mu: caps ground force at mu*m*g
    Scalar pad_level = Scalar(0.5);     // 0 = low (best leverage) .. 1 = high (worst)
    Scalar base_width = 1;              // balance: scales the force needed to unbalance
    Scalar turn_rate = 12;              // rad/s
    Scalar get_up_time = Scalar(1.5);   // s on the ground after a fall
    // The movement ratings (#89 13-15, rulebook 33), as scales on the legs' push while he runs free (no hands on
    // him): acceleration the push the way he's going (getting to speed); agility (at low speed) and change of
    // direction (at full speed) the push sideways or braking (a lateral step, a cut). 1 = as before (75, or the
    // rating not supplied). movement_scale() turns a rating into one.
    Scalar accel_scale = 1;
    Scalar quickness_scale = 1;
    Scalar cod_scale = 1;
    // His capsule (player capsules, Part 1): length his height, width his shoulders, thickness lying down and the step
    // height he can step over. `radius` above stays his upright circle (space); contact decisions use the one fixed
    // kContactRadius for everyone (Part 1, S1). arm_extra: his arm length over his group's average, m (0 unsent):
    // every reach adds it (#184 item 9).
    Scalar height = Scalar(1.85);      // m
    Scalar shoulders = Scalar(0.51);   // m (about 20 in)
    Scalar thickness = Scalar(0.28);   // m lying flat (about 11 in)
    Scalar step_height = Scalar(0.52); // m (28% of his height)
    Scalar arm_extra = 0;              // m
    Scalar arm = Scalar(0.84);         // m, his arm length (#184 items 2-4: reach and release from the body; about 33 in)
    Scalar hand_in = Scalar(9.5);      // in, his hand span (presentation only: the picture's hands; unsent 9.5)
    // #184 item 23: his push with hands on him or his on a man (blocks, the pile, shoves), from strength. 0 = as
    // max_drive_force (running free and in contact the same, as before).
    Scalar contact_drive_force = 0;    // N
};

// #184 items 18 and 22 (balance, Locked 2026-12-07): every body's base from his balance, wider than before (was
// 0.8 + 0.5 x balance, linemen only) so a 99 out-stays a 50 across a typical weight gap. Marked for tuning.
inline Scalar balance_base(int balance)
{
    const Scalar u = static_cast<Scalar>(balance < 0 ? 75 : (balance > 100 ? 100 : balance)) / 100;
    return Scalar(0.6) + Scalar(0.9) * u;
}
// #184 item 24 (strength, Locked 2026-12-07): strength scales the moment's rating, never adds alone. A rating (0..100)
// as the moment's size, x his strength's scale (1 at 75, kStrengthScale a whole rating unit). Marked for tuning.
inline constexpr Scalar kStrengthScale = Scalar(1.33);
inline Scalar strength_moment(int rating, int strength)
{
    const auto u = [](int v) { return static_cast<Scalar>(v < 0 ? 75 : (v > 100 ? 100 : v)) / 100; };
    return u(rating) * (1 + kStrengthScale * (u(strength) - Scalar(0.75)));
}
// #184 item 23: a skill player's or QB's push and grip in contact from his strength (linemen already: drill.cpp), N:
// his weight x 8.75 at strength 75 (today's push off the mark at 75 speed), +-60% a whole strength unit.
inline Scalar contact_push(Scalar weight_kg, int strength)
{
    const Scalar u = static_cast<Scalar>(strength < 0 ? 75 : (strength > 100 ? 100 : strength)) / 100;
    return weight_kg * Scalar(8.75) * (1 + Scalar(0.6) * (u - Scalar(0.75)));
}

// One size for every contact decision (player capsules, Part 1; Rob 2026-12-09, review 2 S1): size gives no edge in
// reaching, grabbing, sacking or blocking. Starting value: 0.35 m, today's circle for most players.
inline constexpr Scalar kContactRadius = Scalar(0.35);

// Width while standing (player capsules, "Width while standing", review 1 M6; marked for tuning): the upright circle by
// position group, for space only (contact decisions use kContactRadius) - linemen x1.1, receivers and corners (and the
// nickels) x0.95, everyone else x1.0. Per-player width waits for the Person Bible.
inline constexpr Scalar kWidthLine = Scalar(1.1), kWidthWide = Scalar(0.95);

// #184 items 2, 3, 27 (height, arm length, jumping; Locked 2026-12-06/07): reach from the body. Shoulder height 0.82 x his
// height; standing reach shoulder height + arm; his jump (rating - 9) / 2 inches (99 = 45 in, 75 = 33 in); top reach
// standing + his jump x how well he times it (item 28: ball tracking). The QB's release: shoulder height + 0.8 x arm.
inline Scalar jump_inches(int jumping) { return (static_cast<Scalar>(jumping < 9 ? (jumping < 0 ? 75 : 9) : jumping) - 9) / 2; }
inline Scalar standing_reach(const BodyParams& p) { return Scalar(0.82) * p.height + p.arm; }
inline Scalar top_reach(const BodyParams& p, int jumping, Scalar timing) { return standing_reach(p) + jump_inches(jumping) * Scalar(0.0254) * timing; }
inline Scalar release_height(const BodyParams& p) { return Scalar(0.82) * p.height + Scalar(0.8) * p.arm; }
// Two players' contact gap: centre to centre less two contact radii (the same for everyone).
inline Scalar contact_gap(Scalar centre_dist) { return centre_dist - 2 * kContactRadius; }

// His capsule's sizes from his card (player capsules, Part 1; starting values, Not set: to rule in the Person Bible).
// Unsent height: `avg_height_in`, his kind's average. Shoulders unsent: from his weight (about 20 in at 100 kg).
void apply_body_size(BodyParams& p, const BodySize& s, Scalar avg_height_in, Scalar weight_kg);

// A movement rating (0..100) as a push scale: 1 at 75, +-kMovementSpread a whole rating unit (99 -> 1.137,
// 50 -> 0.857: a skill player's 10-yard time about 0.15 s apart, rulebook 33). -1 = not supplied: 1.
inline constexpr Scalar kMovementSpread = Scalar(0.57);
inline Scalar movement_scale(int rating)
{
    if (rating < 0) return 1;
    const Scalar u = static_cast<Scalar>(rating < 0 ? 0 : (rating > 100 ? 100 : rating)) / 100;
    return 1 + kMovementSpread * (u - Scalar(0.75));
}

// #184 group B (speed, acceleration, quickness, change of direction; Locked 2026-12-06/07): one absolute scale for
// everyone, from the combine times (placeholders, marked for tuning).
// Item 10: his 40 is 4.22 s at 99, +0.0195 s a point; top speed 10.0 m/s at 4.22, 9.1 at 4.67, 7.8 at 5.25 (straight
// between): 10.0 at 99, 9.0 at 75, 8.0 at 50, 7.1 at 30.
inline Scalar forty_time(int speed)
{
    const int r = speed < 0 ? 75 : (speed > 120 ? 120 : speed);
    return Scalar(4.22) + Scalar(0.0195) * static_cast<Scalar>(99 - r);
}
inline Scalar top_speed_of(int speed) { return 10 - (forty_time(speed) - Scalar(4.22)) * Scalar(2.136); }
// Item 13: his 10-yard split 1.40 s at 99, +0.01 s a point; the push running free set so 10 yd from a stand, pushing at
// it until his top speed, take his split: a = top / (2 x (split - 10 yd / top)).
inline Scalar free_accel(int acceleration, Scalar top)
{
    const int r = acceleration < 0 ? 75 : (acceleration > 120 ? 120 : acceleration);
    const Scalar split = Scalar(1.40) + Scalar(0.01) * static_cast<Scalar>(99 - r);
    const Scalar slack = split - Scalar(9.144) / top;
    return top / (2 * (slack > Scalar(0.15) ? slack : Scalar(0.15)));
}
// Items 15, 17: quickness on the short shuttle (3.81 s at 99, +0.02 a point) and change of direction on the 3-cone
// (6.42 s at 99, +3 points a 0.1 s): the cut push x (a 75's time / his)^2 (x1.27 at 99, x0.80 at 50). Unsent: 1.
inline Scalar quickness_scale(int q)
{
    if (q < 0) return 1;
    const Scalar t = Scalar(3.81) + Scalar(0.02) * static_cast<Scalar>(99 - (q > 120 ? 120 : q));
    return (Scalar(4.29) / t) * (Scalar(4.29) / t);
}
inline Scalar cod_scale_of(int c)
{
    if (c < 0) return 1;
    const Scalar t = Scalar(6.42) + static_cast<Scalar>(99 - (c > 120 ? 120 : c)) / 30;
    return (Scalar(7.22) / t) * (Scalar(7.22) / t);
}

// One player on the field: a 2D body. Position and velocity are on the field plane;
// facing is a unit vector.
struct Body {
    BodyId id = 0;
    Side side = Side::Offense;
    BodyParams params;
    Vec2 pos;
    Vec2 vel;
    Vec2 facing{1, 0};

    // Temporary technique modifiers set by moves and counters (bull rush, anchor, ...).
    Scalar drive_scale = 1; // x max drive force
    Scalar pad_shift = 0;   // added to pad_level (negative = lower pads)
    Scalar base_scale = 1;  // x base_width
    Scalar traction_scale = 1; // x traction (a juke plants harder)
    Scalar speed_scale = 1;    // x top speed (carrying the ball costs a step)
    // Eccentric strength (pass timing rework, 2026-11-23): legs braking resist harder than they push. While the
    // hands on him drive him back along anchor_dir (the way to the QB) the most his legs can push is x (1 + anchor
    // x the speed he is giving ground at that way / kAnchorSpeed, up to 1). 0 = none (set each tick by a pass block).
    // Capped by his grip on the turf x anchor_grip (a better anchor sits lower and wider: 1 at anchor rating 75).
    Scalar anchor = 0;
    Scalar anchor_grip = 1;
    Vec2 anchor_dir{-1, 0};

    Posture posture = Posture::Upright;
    Scalar stability = 1;            // balance reserve, 0..1
    std::uint32_t fallen_ticks = 0;  // ticks spent on the ground
    // The way he went down (rulebook 18, "Falling with the hit"): his momentum and that of everyone holding him the tick
    // he fell, over their weight, m/s. Presentation only (the fall's direction and speed); the sim leaves him where he
    // fell and the ball is spotted by forward progress.
    Vec2 fall_vel;
    // His capsule (player capsules, Parts 1-2): tilt 0 upright .. 1 flat, lying along lie_dir (unit; his head that
    // way, his hips at pos). The shadow on the turf is a segment of half-length tilt x (height/2 - its radius) along
    // lie_dir, with a radius from his upright circle (params.radius) to half his shoulders as he tips.
    Scalar tilt = 0;
    Vec2 lie_dir{1, 0};
    Vec2 fell_at; // where he was the tick he went down: the ball is spotted from here, not where his body slides to
    // Part 3: crossing a body below his knee this tick (stepping over it: slower, cutting less, may trip), and whose.
    bool over_body = false, was_over = false;
    BodyId over_id = kNoBody;
    BodyId tripped_over = kNoBody; // the body he tripped over and fell on (down by contact reads its side)
    std::uint32_t air_ticks = 0;   // in the air: a hurdle (Part 3)
    std::uint32_t fly_ticks = 0;   // a diver's flight (Part 4): off his feet, flying on at vel, tipping flat
    Scalar fly_time = 0;           // the flight's length (s), for the tip

    // Forces from the last tick (state, so presentation and the debug view can show them).
    Vec2 drive_force;     // what the legs pushed with
    Vec2 external_force;  // links + contacts acting on this body

    bool is_down() const { return posture == Posture::Fallen; }
    // Where the ball is spotted from: down, where he went down (his body slides on: Part 2); up, where he is.
    Vec2 spot() const { return is_down() ? fell_at : pos; }
    // The shadow's radius and half-length now (Part 1). Upright: params.radius and 0, exactly today's circle.
    Scalar shadow_radius() const { return params.radius + (Scalar(0.5) * params.shoulders - params.radius) * tilt; }
    Scalar shadow_half() const
    {
        const Scalar h = Scalar(0.5) * params.height - Scalar(0.5) * params.shoulders;
        return h > 0 ? h * tilt : Scalar(0);
    }
    Vec2 shadow_a() const { return pos - lie_dir * shadow_half(); } // his feet's end
    Vec2 shadow_b() const { return pos + lie_dir * shadow_half(); } // his head's end
    // The capsule's top above the turf (Part 1): his height upright, his thickness flat.
    Scalar top() const { return params.height + (params.thickness - params.height) * tilt; }
    // Lying flat, landed (Part 3: a body to step over or a wall; out of bounds by a landed part).
    bool lying() const { return is_down() && tilt >= Scalar(0.99); }
};

// The closest points between two segments (p1-q1, p2-q2): the capsule test's core (Part 1). Returns the squared
// distance; c1, c2 the points.
Scalar closest_points(Vec2 p1, Vec2 q1, Vec2 p2, Vec2 q2, Vec2& c1, Vec2& c2);

} // namespace fsim
