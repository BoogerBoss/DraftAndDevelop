#include "footballsim/curve.h"
#include "footballsim/drill.h"

#include <algorithm>
#include <cmath>

#include "footballsim/hash.h"
#include "footballsim/physics.h"

namespace fsim {

namespace {

constexpr Scalar kCounterK = Scalar(0.8);        // #34 step 4: the counter's weight on technique and on the move's skill
constexpr Scalar kPunchK = Scalar(0.8);          // #89 D: pass block power's weight on a punch counter (as technique's)
constexpr Scalar kPunchPop = Scalar(1.6);         // #89 D: power's weight on the punch's force (x1.38 at 99, x0.44 at 40)
constexpr Scalar kSpeedArc = Scalar(0.6);    // #89 T2-22: the edge's drive on his arc x(1 + 0.6 x (speed rush - 0.75))
constexpr Scalar kSpeedCorner = Scalar(0.6); // #89 T2-22: ... and the hand fight at the corner - 0.6 x (speed rush - 0.75)
constexpr Scalar kRunDrive = Scalar(0.5);
constexpr Scalar kFinishRun = Scalar(1.0); // #89 T2-26: hustle on the run block's late shed
constexpr Scalar kDoubleRun = Scalar(0.5);  // #89 T2-21: double teams on a run combo's roll, + 0.5 x (r - 0.75)
constexpr Scalar kDoublePass = Scalar(0.6); // #89 T2-21: the rusher's drive under a pass double x(0.85 + 0.6 x (r - 0.75))        // #89 D: run block power's weight on a run block's roll (as strength's)
constexpr Scalar kCounterBase = Scalar(0.3375);  // #34 step 4: the counter at even ratings
constexpr Scalar kInteriorGrip = Scalar(1.6);
constexpr Scalar kAnchor = Scalar(0.5);     // a pass blocker's braking strength over his push inside (Body::anchor), at anchor 75
constexpr Scalar kAnchorSpread = Scalar(1.0); // ... + this x (anchor - 75)/100: x1.25 at 50, x1.64 at 99 (line play pulls 99 to 89)
constexpr Scalar kAnchorGrip = Scalar(1.0);   // above 75, his grip cap x (1 + this x (anchor - 75)/100): at 75 the x1.5 already meets his grip
constexpr Scalar kStrengthSpread = Scalar(300); // #34 step 4: a lineman's drive force per unit of strength (N; was 650)
constexpr Scalar kLineSpread = Scalar(0.6);     // #34 step 4: line play reads ratings at 75 + this x (rating - 75)


Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

// A defender holding the point against a run block: his strength and his anchor, half each (the same as
// strength alone when they match).
// The anchor in the run engage (final tuning 2026-12-09): #184 item 24's rewrite (each moment's rating scaled by
// strength) dropped the old hold term, strength and anchor half each, and with it the anchor rating from runs (40 / 75 /
// 99 anchor tackles gave up the same yards to the hundredth). Back as his anchor scaled by his strength, centred on 75.
constexpr Scalar kRunAnchor = Scalar(0.5);

Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.03)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}

constexpr Scalar kEngageDistance = Scalar(1.05);
constexpr Scalar kPunchForce = 1300;
constexpr int kPunchTicks = 5;
constexpr int kHandsOutTicks = 20;
constexpr Scalar kStaggerForce = 1500;
constexpr Scalar kLungeForce = 1600;

} // namespace

// ---------------------------------------------------------------------------------------------
LinemanRatings LinemanRatings::overall(int value, Scalar weight)
{
    LinemanRatings r;
    r.strength = r.footwork = r.technique = r.balance = r.anticipation = r.pursuit = r.speed = value;
    r.power_moves = r.finesse_moves = r.penalties = r.anchor = value;
    r.weight = weight;
    return r;
}

namespace {
int rating(int v) { return v < 0 ? 0 : (v > 99 ? 99 : v); }
} // namespace

LinemanRatings LinemanRatings::tackle(int value)
{
    LinemanRatings r = overall(value, 145);
    r.speed = rating(value - 25);
    return r;
}

LinemanRatings LinemanRatings::edge_rusher(int value)
{
    LinemanRatings r = overall(value, 118);
    r.speed = rating(value + 8);
    r.strength = rating(value - 5);
    r.anchor = r.strength; // lighter: holds the point no better than he's strong
    r.penalties = 70;
    return r;
}

// #34 step 4: the line play reads a lineman's ratings pulled toward 75 by kLineSpread - the same at 75,
// a flatter curve. (A rating tier swung the one-on-one from 25% rusher wins to 70%: with an elite end
// adding 2.6 sacks a game and a great tackle unable to do better than "almost never beaten", the ends
// were worth as much as the QB.)
LinemanRatings line_play_ratings(const LinemanRatings& in)
{
    LinemanRatings r = in;
    // (#34 round 2, Rob 2026-11-20: above 75 only - a poor lineman keeps his full cost.)
    // (#184 items 12, 13, 15, 17, 26: no squeeze on speed, acceleration, quickness, change of direction or strength.)
    for (int* v : {&r.footwork, &r.technique, &r.balance, &r.anticipation, &r.power_moves, &r.finesse_moves, &r.anchor, &r.speed_rush, &r.double_teams,
                   &r.tackling, &r.block_shedding})
        if (*v > 75) *v = static_cast<int>(std::lround(75 + kLineSpread * Scalar(*v - 75)));
    return r;
}

BodyParams body_params_from(const LinemanRatings& in)
{
    const LinemanRatings r = line_play_ratings(in);
    BodyParams p;
    p.mass = r.weight;
    p.radius = Scalar(0.4);
    // #34 step 4: 1137.5 + kStrengthSpread x (strength - 0.75) N - the same at 75 (it was 650 + 650 x
    // strength). In a push even a small edge wins nearly every rep, and a blocker only needs to stall: a
    // 99-strength end was +3.6 points a game and 4.3 sacks against a 75 tackle.
    // In blocks strength rules (#184 item 13): his push with hands on is this (item 23's contact push).
    p.contact_drive_force = Scalar(1137.5) + kStrengthSpread * (unit(r.strength) - Scalar(0.75));
    p.traction = Scalar(0.9) + Scalar(0.4) * unit(r.footwork); // cleats on turf
    p.pad_level = Scalar(0.8) - Scalar(0.6) * unit(r.technique);
    p.base_width = balance_base(r.balance); // #184 items 18, 22 (was 0.8 + 0.5 x balance)
    // #184 item 10: one top-speed scale (was 4.5 + 2 x speed, +1 sprinting); item 13: running free, his push from
    // acceleration (unsent: his speed rating).
    p.sprint_speed = top_speed_of(r.speed);
    p.max_speed = p.sprint_speed - 1;
    p.max_drive_force = r.weight * free_accel(r.acceleration < 0 ? r.speed : r.acceleration, p.sprint_speed);
    p.turn_rate = 6 + 8 * unit(r.footwork);
    p.accel_scale = 1;                                 // #184 item 13
    p.agility_scale = quickness_scale(r.agility);      // #184 item 15
    p.cod_scale = cod_scale_of(r.change_of_direction); // #184 item 17
    apply_body_size(p, in.body, Scalar(76.5), in.weight); // a lineman's average height (OL 77, DL 76 in)
    return p;
}

bool rusher_won(DrillOutcome o)
{
    return o == DrillOutcome::Sack || o == DrillOutcome::Pressure || o == DrillOutcome::BlockerDown
        || o == DrillOutcome::Hold;
}

const char* to_string(DrillOutcome o)
{
    switch (o) {
    case DrillOutcome::InProgress: return "in progress";
    case DrillOutcome::Sack: return "sack";
    case DrillOutcome::Pressure: return "pressure";
    case DrillOutcome::BlockerDown: return "blocker down";
    case DrillOutcome::Hold: return "holding";
    case DrillOutcome::Stalemate: return "stalemate";
    case DrillOutcome::Pancake: return "pancake";
    }
    return "?";
}

const char* to_string(RushMove m)
{
    switch (m) {
    case RushMove::None: return "none";
    case RushMove::BullRush: return "bull rush";
    case RushMove::Swim: return "swim";
    case RushMove::Spin: return "spin";
    case RushMove::LongArm: return "long arm";
    }
    return "?";
}

const char* to_string(Counter c)
{
    switch (c) {
    case Counter::None: return "none";
    case Counter::Anchor: return "anchor";
    case Counter::Punch: return "punch";
    case Counter::Mirror: return "mirror";
    case Counter::StaySquare: return "stay square";
    }
    return "?";
}

MoveTiming move_timing(RushMove m)
{
    switch (m) {
    case RushMove::BullRush: return {6, 36, 12};
    case RushMove::Swim: return {9, 21, 15};
    case RushMove::Spin: return {6, 27, 18};
    case RushMove::LongArm: return {6, 48, 12};
    case RushMove::None: break;
    }
    return {0, 0, 0};
}

// #89 T2-26: a blocker's hustle finishes the run block - the defender's late shed comes x(1 + kFinishRun x (hustle -
// 0.75)) later (at least x0.5): he keeps driving his feet through it.
int RushPair::finish_ticks(int t) const
{
    // #184 item 65: no hustle in it - the hold and the shed come from the run-block ratings against block shedding.
    (void)kFinishRun;
    return t;
}

Scalar RushPair::power_now() const
{
    const Scalar p = unit(rr_.power_moves);
    return pass_help_ && rr_.double_teams >= 0 ? min(p, unit(rr_.double_teams)) : p;
}

MoveTiming RushPair::timing(RushMove m) const
{
    MoveTiming t = move_timing(m);
    const bool power = m == RushMove::BullRush || m == RushMove::LongArm;
    const Scalar skill = power ? power_now() : unit(rr_.finesse_moves);
    t.windup = static_cast<int>(max(Scalar(2), std::round(static_cast<Scalar>(t.windup) * (Scalar(1.3) - Scalar(0.6) * skill))));
    return t;
}

// ---------------------------------------------------------------------------------------------
RushPair::RushPair(World& w, BodyId blocker, BodyId rusher, const LinemanRatings& blocker_ratings,
                   const LinemanRatings& rusher_ratings, RushStyle style, Vec2 outside, bool edge)
    : w_(&w), blocker_(blocker), rusher_(rusher), br_(line_play_ratings(blocker_ratings)), rr_(line_play_ratings(rusher_ratings)), style_(style), outside_(outside),
      edge_(edge)
{
    rusher_trail_.fill(w_->body(rusher_).pos);
    blocker_prev_ = w_->body(blocker_).pos;
}

constexpr Scalar kCollisionEdge = Scalar(0.1); // #184 item 25: engagement edge per m/s of momentum over weight

Scalar RushPair::collision_edge() const
{
    const Body& b = w_->body(blocker_);
    const Body& r = w_->body(rusher_);
    const Vec2 r_to_b = normalized_or(b.pos - r.pos, {-1, 0});
    const Scalar pr = r.params.mass * max(Scalar(0), dot(r.vel, r_to_b));
    const Scalar pb = b.params.mass * max(Scalar(0), dot(b.vel, -r_to_b));
    return kCollisionEdge * (pr - pb) / (r.params.mass + b.params.mass);
}

Scalar RushPair::blocker_lean() const
{
    const Body& b = w_->body(blocker_);
    const Body& r = w_->body(rusher_);
    const Scalar most = max_drive_force(b, true); // (his push in a block: strength, #184 items 13, 23)
    if (most <= 0) return 0;
    const Vec2 to_rusher = normalized_or(r.pos - b.pos, {1, 0});
    return clamp(dot(b.drive_force, to_rusher) / most, 0, 1);
}

Input RushPair::rusher_input(const Input* human, Vec2 qb)
{
    Input rusher_in;
    if (human) {
        rusher_in = *human;
        const std::uint16_t pressed = static_cast<std::uint16_t>(human->buttons & ~prev_buttons_);
        prev_buttons_ = human->buttons;
        if (engaged() && move_.move == RushMove::None && stagger_ticks_ == 0) {
            // Stick toward the middle of the field picks the inside shoulder.
            const int side = dot(human->move(), outside_) < Scalar(-0.4) ? -1 : 1;
            if (pressed & kButtonPrimary) start_move(human->held(kButtonSprint) ? RushMove::LongArm : RushMove::BullRush, side);
            else if (pressed & kButtonSecondary) start_move(RushMove::Swim, side);
            else if (pressed & kButtonTertiary) start_move(RushMove::Spin, side);
        }
    } else {
        rusher_in = ai_rusher_input(qb);
    }
    const Input out = apply_move(rusher_in, qb);
    // Run block (decision 20: physics moves them, a ratings roll decides the block): a defender
    // the roll says is held can't drive through his man; one who wins gets off at his shed tick.
    if (run_ && engaged()) {
        const int tick = static_cast<int>(w_->tick());
        if (run_shed_tick_ >= 0 && tick >= run_shed_tick_) {
            const LinkId l = w_->link_between(blocker_, rusher_);
            if (l != kNoLink) w_->remove_link(l);
            no_link_ticks_ = 90; // he's off it and gone
        } else {
            w_->set_modifiers(rusher_, Scalar(0.45), 0, 1);
        }
    } else if (run_) {
        // Off the block (or never on it): full drive again - the held 45% must not linger. A
        // lineman who just won comes out of it moving: a burst for half a second.
        const int tick = static_cast<int>(w_->tick());
        const bool burst = run_shed_tick_ >= 0 && tick >= run_shed_tick_ && tick < run_shed_tick_ + 30;
        w_->set_modifiers(rusher_, burst ? Scalar(1.3) : Scalar(1), 0, 1);
    }
    return out;
}
constexpr Scalar kArcLean = Scalar(0.05); // #74 goes for sack: the edge arc 1.43 m outside at 100, 1.17 m at 0 (1.3 at 50; 0.1 until evening the ends)
constexpr Scalar kOverrun = Scalar(2.0); // ... and the hunter (above 50) bends up to this much deeper than the QB at 100


// ---------------------------------------------------------------------------------------------
// AI rusher: an edge rusher arcs around the edge until the hands lock; an interior rusher goes
// straight through his man. Then push for the QB and mix in moves, biased by style and by the
// cues the blocker gives away.
Input RushPair::ai_rusher_input(Vec2 qb)
{
    const Body& r = w_->body(rusher_);
    const Body& b = w_->body(blocker_);
    if (run_read_) return Input::from_stick(normalized_or(qb - r.pos, {-1, 0}) * Scalar(0.45)); // playing the fake: no moves
    Vec2 stick;
    if (run_) {
        stick = normalized_or(qb - r.pos, {-1, 0}); // qb = the ball carrier on a run
    } else if (!engaged() && edge_) {
        const bool level_with_blocker = r.pos.x < b.pos.x - Scalar(0.2);
        // Goes for sack (#74): the sack hunter takes the wide, fast arc (the speed rush) and may run past the
        // QB (the lane behind him opens); the disciplined one keeps his lane tight - 1.3 m outside his man
        // x(1 + kArcLean x (tendency - 0.5) x 2), and the hunter bends up to kOverrun m deeper than the QB.
        const Scalar gs = unit(rr_.goes_for_sack) - Scalar(0.5);
        const Scalar arc = Scalar(1.3) * (1 + kArcLean * 2 * gs);
        Vec2 target = level_with_blocker ? qb : b.pos + outside_ * arc - Vec2{Scalar(0.8), 0};
        // Bend to the QB: never arc deeper than him.
        target.x = max(target.x, qb.x + Scalar(0.3) - kOverrun * 2 * max(Scalar(0), gs));
        stick = normalized_or(target - r.pos, {-1, 0});
    } else {
        stick = normalized_or(qb - r.pos, {-1, 0});
    }

    if (move_cooldown_ > 0) move_cooldown_ = std::max(0, move_cooldown_ - w_->step_ticks());
    const bool cue_hands = blocker_hands_out();
    const bool cue_lean = blocker_lean() > Scalar(0.6);
    // A sharp rusher jumps on a cue even before his planned next move.
    const bool jump_on_cue = (cue_hands || cue_lean) && move_cooldown_ < 20
        && rng01() < w_->chance(Scalar(0.08) * (Scalar(0.5) + unit(rr_.technique)));
    // On a run he never uses rush moves: whether he gets off the block is the run-block roll alone
    // (engage()), so the moves (which drop the hands) would bypass it.
    const bool run_gate = !run_;
    if (run_gate && engaged() && move_.move == RushMove::None && stagger_ticks_ == 0 && (move_cooldown_ == 0 || jump_on_cue)) {
        Scalar wb = 25, ws = 25, wsp = 25, wl = 25;
        if (style_ == RushStyle::Power) { wb = 45; wl = 35; wsp = 10; ws = 10; }
        if (style_ == RushStyle::Finesse) { ws = 45; wsp = 25; wb = 15; wl = 15; }
        if (cue_hands) ws += 30;
        if (cue_lean) wsp += 35;
        Scalar pick = rng01() * (wb + ws + wsp + wl);
        RushMove m = RushMove::BullRush;
        if ((pick -= wb) < 0) m = RushMove::BullRush;
        else if ((pick -= ws) < 0) m = RushMove::Swim;
        else if ((pick -= wsp) < 0) m = RushMove::Spin;
        else m = RushMove::LongArm;
        // Goes for sack (#74): the outside move keeps his rush lane (contain); the inside move is the
        // short way to the QB and opens the edge behind him - 20% inside x the lean (4% at 0, 36% at 100).
        // #184 item 50: inside (off his contain, for the sack) with chance from scheme discipline - 2 / 6 / 15 / 25% at
        // 99 / 75 / 50 / 30 - x his goes-for-sack tendency (x2 at 100, x0.5 at 0).
        const Scalar p_in = rating_curve(rr_.scheme_r(), Scalar(0.02), Scalar(0.06), Scalar(0.15), Scalar(0.25)) * std::pow(Scalar(2), 2 * (unit(rr_.goes_for_sack) - Scalar(0.5)));
        start_move(m, rng01() < Scalar(1) - p_in ? 1 : -1);
    }
    return Input::from_stick(stick, kButtonSprint);
}

// AI blocker: kick-slide to stay on the line from the QB to the rusher, an arm's length in
// front of him, shaded a touch outside; never retreat into the QB's lap.
Input RushPair::blocker_input(Vec2 qb) const
{
    const Body& b = w_->body(blocker_);
    // React to where the rusher was `lag` ticks ago (0.1-0.3 s by anticipation); on a mirror he's on it.
    const int lag = active_counter() == Counter::Mirror ? 0 : reaction_lag(br_.anticipation);
    const Vec2 seen = w_->read_trail(rusher_trail_, trail_pos_, lag);
    const Vec2 to_r = seen - qb;
    const Scalar d = length(to_r);
    // Hold the ground he has (pass timing rework): an arm's length (0.95 m) is how close he comes to meet
    // the rusher, never a gap he backs off to keep - he steers no further from his man than he already
    // is, so he gives ground only when he's pushed (the anchor decides how much). Backing off to 0.95 m
    // while the hands held 0.9 and a spin put the bodies 0.8 apart walked the line back at 1.9 yd/s.
    const Scalar gap = min(Scalar(0.95), length(w_->body(rusher_).pos - b.pos)); // (felt, not seen: no lag)
    Vec2 spot = qb + normalized_or(to_r, {1, 0}) * max(yards(1.5), d - gap);
    spot += outside_ * Scalar(0.2);
    const bool hurry = length(spot - b.pos) > Scalar(0.8) || active_counter() == Counter::Mirror;
    return Input::from_stick(steer_to(b.pos, spot, Scalar(0.4)), hurry ? kButtonSprint : kButtonNone);
}

Input RushPair::run_block_input(Vec2 carrier) const
{
    const Body& b = w_->body(blocker_);
    const int lag = reaction_lag(br_.anticipation);
    const int n = static_cast<int>(rusher_trail_.size());
    const Vec2 seen = rusher_trail_[static_cast<std::size_t>(((trail_pos_ - 1 - lag) % n + n) % n)];
    // Fit on the side of him the ball is on (his body between the defender and the lane), then
    // drive through him downfield.
    const Scalar side = carrier.y >= seen.y ? Scalar(1) : Scalar(-1);
    const Vec2 spot = seen + Vec2{Scalar(-0.55), side * Scalar(0.35)} + drive_ * Scalar(0.6);
    return Input::from_stick(steer_to(b.pos, spot, Scalar(0.3)), kButtonSprint);
}

// ---------------------------------------------------------------------------------------------
void RushPair::start_move(RushMove m, int side)
{
    move_ = {};
    move_.move = m;
    move_.side = side;
    const Scalar aw = unit(br_.anticipation);
    move_.read_tick = static_cast<int>(std::lround((Scalar(0.34) - Scalar(0.2) * aw) * kTicksPerSecond))
        + static_cast<int>(w_->rng().next_below(4));
    ++moves_;
}

// The blocker has seen enough to react. Which counter he can use depends on how early he read
// it; whether it works depends on his technique against the rusher's skill with that move.
void RushPair::read_move()
{
    move_.read = true;
    if (blocker_hands_out()) return; // hands still extended from his own punch: nothing to counter with

    const MoveTiming t = timing(move_.move);
    const bool power = move_.move == RushMove::BullRush || move_.move == RushMove::LongArm;
    const Scalar skill = power ? power_now() : unit(rr_.finesse_moves); // (#89 T2-21: the gate under a double)
    // A double team (pass_help_): a second pair of hands - +0.25 to the counter.
    // #34 step 4: technique and the move's skill weigh the same, kCounterK each around 75 (0.34 at even
    // ratings, as before). It was 0.3 + 0.45 x technique - 1.2 x (skill - 0.5): a 99 rusher's move was
    // countered 5% of the time by a 75 blocker (the floor) while a 99 blocker countered a 75 rusher 45%.
    // Which counter the timing allows comes first (no roll), then the one roll: a punch (#89 D: pass block power)
    // adds kPunchK x (power - 0.75) to it.
    const int k = move_.tick;
    Counter c = Counter::None;
    switch (move_.move) {
    case RushMove::BullRush:
        if (k < t.windup + t.active / 2) c = Counter::Anchor;
        break;
    case RushMove::Swim:
        if (k < t.windup) c = Counter::Punch;
        else if (k < t.windup + t.active / 2) c = Counter::Mirror;
        break;
    case RushMove::Spin:
        if (k <= t.windup + 2) c = Counter::StaySquare;
        break;
    case RushMove::LongArm:
        if (k < t.windup + t.active / 2) c = Counter::Punch;
        break;
    case RushMove::None: break;
    }
    const Scalar punch = c == Counter::Punch ? kPunchK * (unit(br_.power_moves) - Scalar(0.75)) : Scalar(0);
    const Scalar p = clamp(kCounterBase + kCounterK * (unit(br_.technique) - Scalar(0.75)) - kCounterK * (skill - Scalar(0.75)) + punch +
                               (pass_help_ ? Scalar(0.25) : 0),
                           Scalar(0.05), Scalar(0.95));
    if (rng01() >= p) return;
    if (c == Counter::None) return;
    move_.counter = c;
    counter_ = c;
    counter_ticks_ = t.windup + t.active - k;
    ++moves_countered_;
}

// Turn the current move into force patterns: technique modifiers, hand changes, forces, and
// stick overrides. Returns the rusher's input for this tick.
Input RushPair::apply_move(Input in, Vec2 qb)
{
    const Body& r = w_->body(rusher_);
    const Body& b = w_->body(blocker_);
    Scalar r_drive = 1, r_pad = 0, r_base = 1;
    Scalar b_drive = 1, b_pad = 0, b_base = 1;
    LinkParams hands = hands_;
    bool end_move = false;

    if (move_.move != RushMove::None) {
        if (!move_.read && move_.tick >= move_.read_tick) read_move();
        const MoveTiming t = timing(move_.move);
        const int k = move_.tick;
        const bool active = k >= t.windup && k < t.windup + t.active;
        const Scalar power = power_now();
        const Scalar finesse = unit(rr_.finesse_moves);
        const Vec2 to_qb = normalized_or(qb - r.pos, {-1, 0});

        switch (move_.move) {
        case RushMove::BullRush:
            if (active) {
                r_drive = Scalar(1.05) + Scalar(0.45) * power;
                r_pad = Scalar(-0.3);
                in = Input::from_stick(normalized_or(b.pos - r.pos, to_qb), kButtonSprint);
            }
            break;
        case RushMove::Swim:
            if (move_.counter == Counter::Punch) {
                stagger_ticks_ = 8;
                hands_out_ticks_ = kHandsOutTicks;
                end_move = true;
            } else if (active) {
                hands.stiffness *= Scalar(0.3);
                hands.break_force *= move_.counter == Counter::Mirror ? Scalar(0.75) : Scalar(0.42) - Scalar(0.32) * finesse;
                r_drive = Scalar(0.9) + Scalar(0.6) * finesse;
                const Vec2 dir = normalized_or(outside_ * static_cast<Scalar>(move_.side) + to_qb * Scalar(0.6), to_qb);
                in = Input::from_stick(dir, kButtonSprint);
            }
            break;
        case RushMove::Spin:
            if (k <= t.windup && k + w_->step_ticks() > t.windup) { // (fast mode: the step that covers it)
                const LinkId l = w_->link_between(blocker_, rusher_);
                if (move_.counter == Counter::StaySquare) {
                    spin_wasted_ = true;
                    no_link_ticks_ = 6;
                } else {
                    spin_wasted_ = false;
                    no_link_ticks_ = t.active + 6;
                    if (blocker_lean() > Scalar(0.55)) {
                        // He was leaning on you: take the support away and he falls into it.
                        lunge_ticks_ = 12;
                        lunge_dir_ = normalized_or(r.pos - b.pos, {1, 0});
                    }
                }
                if (l != kNoLink) w_->remove_link(l);
            }
            if (active) {
                const Vec2 behind = b.pos + normalized_or(qb - b.pos, {-1, 0}) * Scalar(0.9)
                    + outside_ * (Scalar(0.4) * static_cast<Scalar>(move_.side));
                r_drive = spin_wasted_ ? Scalar(0.6) : Scalar(0.9) + Scalar(0.6) * finesse;
                in = Input::from_stick(normalized_or(behind - r.pos, to_qb), kButtonSprint);
            }
            break;
        case RushMove::LongArm:
            if (move_.counter == Counter::Punch) {
                stagger_ticks_ = 6;
                hands_out_ticks_ = kHandsOutTicks;
                end_move = true;
            } else if (active) {
                hands.rest_length = Scalar(1.2);
                hands.stiffness *= Scalar(1.6);
                hands.break_force *= 2;
                r_drive = Scalar(1.1) + Scalar(0.2) * power;
                in = Input::from_stick(normalized_or(b.pos - r.pos, to_qb), kButtonSprint);
            }
            break;
        case RushMove::None: break;
        }

        if ((move_.tick += w_->step_ticks()) >= t.windup + t.active + t.recovery) end_move = true;
        if (end_move) {
            move_ = {};
            move_cooldown_ = 15 + static_cast<int>(w_->rng().next_below(30));
        }
    }

    if (counter_ticks_ > 0) {
        counter_ticks_ = std::max(0, counter_ticks_ - w_->step_ticks());
        if (counter_ == Counter::Anchor) {
            b_drive = Scalar(1.25);
            b_pad = Scalar(-0.25);
            b_base = Scalar(1.35);
        } else if (counter_ == Counter::Mirror) {
            b_drive = Scalar(1.15);
        } else if (counter_ == Counter::StaySquare) {
            b_base = Scalar(1.2);
        }
    }

    if (stagger_ticks_ > 0) {
        stagger_ticks_ = std::max(0, stagger_ticks_ - w_->step_ticks());
        w_->apply_force(rusher_, normalized_or(r.pos - b.pos, {1, 0}) * kStaggerForce);
    }
    if (punch_ticks_ > 0) {
        punch_ticks_ = std::max(0, punch_ticks_ - w_->step_ticks());
        // #89 D: the punch's pop reads his power (pass block power on a pass, run block power on a run).
        w_->apply_force(rusher_, normalized_or(r.pos - b.pos, {1, 0}) * (kPunchForce * (1 + kPunchPop * (unit(br_.power_moves) - Scalar(0.75)))));
    }
    if (lunge_ticks_ > 0) {
        lunge_ticks_ = std::max(0, lunge_ticks_ - w_->step_ticks());
        w_->apply_force(blocker_, lunge_dir_ * kLungeForce);
    }
    if (hands_out_ticks_ > 0) hands_out_ticks_ = std::max(0, hands_out_ticks_ - w_->step_ticks());
    if (no_link_ticks_ > 0) no_link_ticks_ = std::max(0, no_link_ticks_ - w_->step_ticks());

    // A double team (Rob 2026-11-20): two bodies on him - the blocker's drive x (1.1 + 0.25 x the
    // helper's strength) and base x 1.25, the rusher's drive x 0.85.
    // #89 T2-22: the speed rush - an edge on his arc, hands not on yet, gets there faster.
    if (edge_ && !run_ && !engaged() && move_.move == RushMove::None) r_drive *= 1 + kSpeedArc * (unit(rr_.speed_rush_r()) - Scalar(0.75));
    if (pass_help_) {
        b_drive *= Scalar(1.1) + Scalar(0.25) * help_strength_;
        b_base *= Scalar(1.25);
        r_drive *= rr_.double_teams < 0 ? Scalar(0.85) : max(Scalar(0.5), Scalar(0.85) + kDoublePass * (unit(rr_.double_teams) - Scalar(0.75)));
    }
    w_->set_modifiers(rusher_, r_drive, r_pad, r_base);
    w_->set_modifiers(blocker_, b_drive, b_pad, b_base);
    // Pass-block anchoring (pass timing rework): a set blocker driven back sits down on it - braking, his legs
    // hold kAnchor more than they push (World::drive_and_move). Without it equal pushes kept a pair sliding
    // toward the QB at the speed the first hit gave it (even ratings: the guard gave 1.9 yd/s). Inside only: on the
    // edge, on an island in his kick-slide, it took the end's wins (drill, even ratings: 30% -> 8%) and left the tackles
    // 59% of the pressure.
    // His anchor rating sets how hard (x1.25 at 50, x1.5 at 75, x1.64 at 99) and how far past his grip on the turf
    // (x1 up to 75, x1.14 at 99: at 75 the x1.5 already meets the grip, so without it a great anchor gained nothing; below
    // 75 a cap too took a 60 guard 4 yd deep against a 90 tackle, the old walk-back).
    const Scalar ar = unit(br_.anchor) - Scalar(0.75);
    w_->set_anchor(blocker_, run_ || edge_ ? 0 : max(Scalar(0), kAnchor + kAnchorSpread * ar), qb - b.pos, Scalar(1) + kAnchorGrip * max(Scalar(0), ar));
    // The interior grip (#34 round 4, T): inside, in a phone booth with help on both shoulders, the hands
    // are harder to tear free from - break force x kInteriorGrip. (Even teams: interior rushers beat their
    // block within 2.5 s on 27.6% of rushes and the ends on 29%; ESPN's win rate is about 10% for
    // interior linemen, 16-22% for edges.)
    if (!edge_ && !run_) hands.break_force *= kInteriorGrip;
    const LinkId l = w_->link_between(blocker_, rusher_);
    if (l != kNoLink) w_->set_link_params(l, hands);
    return in;
}

// Hands lock on contact. The better technician wins the first hand fight (with some luck) and
// gets inside hands; if that's the blocker, he lands a punch.
void RushPair::engage(Scalar at)
{
    if (run_ && !run_rolled_) {
        run_rolled_ = true;
        // Defender's technique and strength against the blocker's. Some win at the snap and are in
        // the backfield before the handoff (penetration: the tackle for loss); more get off later,
        // 0.3-1.0 s after the hands lock.
        // #89 D: the blocker's run block power drives him off the ball: - kRunDrive x (power - 0.75).
        // #184 item 24: his shedding against the blocker's technique, each scaled by its man's strength (was half
        // technique, half strength added); x0.5 keeps the old spread at 75. Plus the collision (item 25).
        const Scalar edge = Scalar(0.5) * (strength_moment(rr_.shed_r(), rr_.strength) - strength_moment(br_.technique, br_.strength)) + kRunAnchor * (strength_moment(rr_.anchor, rr_.strength) - Scalar(0.75)) -
                            kRunDrive * (unit(br_.power_moves) - Scalar(0.75)) + run_edge_ + collision_edge(); // (#92: block shedding, was technique)
        if (double_) {
            // Under a double: e2 = his strength against the pair's average, half his technique
            // against theirs, minus 0.15 for two bodies (about -0.15 at even ratings). He splits it
            // with chance 0.04 + 0.25 x e2; otherwise he's held until the helper climbs.
            // #184 item 24: his technique against the pair's, each scaled by its man's strength (was strength added).
            const Scalar e2 = strength_moment(rr_.technique, rr_.strength) + kRunAnchor * (strength_moment(rr_.anchor, rr_.strength) - Scalar(0.75))
                              - Scalar(0.5) * (strength_moment(br_.technique, br_.strength) + strength_moment(helper_.technique, helper_.strength)) - Scalar(0.15) -
                              kRunDrive * (Scalar(0.5) * (unit(br_.power_moves) + unit(helper_.power_moves)) - Scalar(0.75)) + run_edge_ +
                              kDoubleRun * (unit(rr_.double_r()) - Scalar(0.75)); // (#89 T2-21)
            const Scalar p_split = clamp(Scalar(0.04) + Scalar(0.25) * e2, Scalar(0), Scalar(0.5));
            if (w_->rng().next_unit() < p_split) run_shed_tick_ = static_cast<int>(w_->tick()) + 6 + static_cast<int>(w_->rng().next_below(12));
            goto hands;
        }
        {
        Scalar p_pen = clamp((cutoff_ ? Scalar(0.16) : Scalar(0.26)) + Scalar(0.5) * edge, Scalar(0.02), Scalar(0.45));
        Scalar p_shed = clamp((cutoff_ ? Scalar(0.25) : Scalar(0.16)) + Scalar(0.5) * edge, Scalar(0.02), Scalar(0.5));
        if (custom_roll_) {
            p_pen = clamp(roll_pen_ + roll_pen_e_ * edge, Scalar(0.02), Scalar(0.5));
            p_shed = clamp(roll_shed_ + Scalar(0.5) * edge, Scalar(0.02), Scalar(0.5));
        }
        const Scalar roll = w_->rng().next_unit();
        if (roll < p_pen) run_shed_tick_ = static_cast<int>(w_->tick()) + 6 + static_cast<int>(w_->rng().next_below(12));
        else if (roll < p_pen + p_shed) run_shed_tick_ = static_cast<int>(w_->tick()) + finish_ticks(24 + static_cast<int>(w_->rng().next_below(48)));
        }
    }
hands:
    Scalar edge = unit(br_.technique) - unit(run_ ? rr_.shed_r() : rr_.technique) + w_->rng().next_range(-0.3, 0.3); // (#92: a run's hands read his shed)
    // #89 T2-22: an edge's speed rush gets to the corner before the tackle's hands: the fight there tilts his way.
    if (edge_ && !run_) edge -= kSpeedCorner * (unit(rr_.speed_rush_r()) - Scalar(0.75));
    hands_ = LinkParams{};
    hands_.stiffness = edge > 0 ? 26000 : 15000;
    // Grip strength: who's stronger, who won the hand fight.
    const Scalar strength_edge = unit(br_.strength) - unit(rr_.strength);
    hands_.break_force = max(Scalar(1200), 2500 + 1500 * strength_edge + (edge > 0 ? 500 : 0));
    // Hands go on at whatever distance they meet (a run block engages from further away).
    hands_.rest_length = max(hands_.rest_length, at);
    if (expecting_) hands_.rest_length = min(hands_.rest_length, max(kEngageDistance, expect_rest_cap_));
    if (w_->add_link(blocker_, rusher_, hands_) == kNoLink) return;
    expecting_ = false;
    if (edge > 0 && move_.move == RushMove::None) {
        punch_ticks_ = kPunchTicks;
        hands_out_ticks_ = kHandsOutTicks;
    }
    if (move_cooldown_ == 0) move_cooldown_ = 10 + static_cast<int>(w_->rng().next_below(25));
}

// The helper climbs off the double: a fresh roll against the one blocker left, who has the
// leverage now (penetration 0.05 + 0.3e, late shed 0.12 + 0.5e); a helper who left before the
// defender was controlled gives him +0.15.
void RushPair::release_double(Scalar early_bonus)
{
    if (!double_) return;
    double_ = false;
    if (run_shed_tick_ >= 0) return; // already split it
    const Scalar edge = Scalar(0.5) * (strength_moment(rr_.shed_r(), rr_.strength) - strength_moment(br_.technique, br_.strength)) + kRunAnchor * (strength_moment(rr_.anchor, rr_.strength) - Scalar(0.75)) -
                        kRunDrive * (unit(br_.power_moves) - Scalar(0.75)) + early_bonus + run_edge_; // (#92: block shedding; #184 item 24)
    const Scalar p_pen = clamp(Scalar(0.05) + Scalar(0.3) * edge, Scalar(0.02), Scalar(0.45));
    const Scalar p_shed = clamp(Scalar(0.12) + Scalar(0.5) * edge, Scalar(0.02), Scalar(0.5));
    const Scalar roll = w_->rng().next_unit();
    if (roll < p_pen) run_shed_tick_ = static_cast<int>(w_->tick()) + 6 + static_cast<int>(w_->rng().next_below(12));
    else if (roll < p_pen + p_shed) run_shed_tick_ = static_cast<int>(w_->tick()) + finish_ticks(24 + static_cast<int>(w_->rng().next_below(48)));
}

RushPair::Event RushPair::after_step(Scalar t)
{
    const Body& r = w_->body(rusher_);
    const Body& b = w_->body(blocker_);
    const Vec2 r0 = w_->read_trail(rusher_trail_, trail_pos_, 0), b0 = blocker_prev_; // where the step started (fast mode)
    blocker_prev_ = b.pos;
    for (int k = 1, st = w_->step_ticks(); k <= st; ++k) { // one entry a tick (fast mode: a straight line)
        const int n = static_cast<int>(rusher_trail_.size());
        const Vec2 last = rusher_trail_[static_cast<std::size_t>(((trail_pos_ - 1) % n + n) % n)];
        rusher_trail_[static_cast<std::size_t>(trail_pos_)] = k == st ? r.pos : last + (r.pos - last) * (Scalar(1) / static_cast<Scalar>(st - k + 1));
        trail_pos_ = (trail_pos_ + 1) % n;
    }

    for (const fsim::Event& e : w_->events()) {
        if (e.type != EventType::LinkBroken) continue;
        const bool ours = (e.body == blocker_ && e.other == rusher_) || (e.body == rusher_ && e.other == blocker_);
        if (!ours) continue;
        // Torn free: a shed. A beaten blocker may grab him.
        if (shed_time_ < 0) shed_time_ = t;
        winning_move_ = move_.move;
        no_link_ticks_ = 30;
        const Scalar hold_chance = Scalar(0.12) * std::pow(1 - unit(br_.penalties), Scalar(1.3)) * w_->hold_scale();
        if (rng01() < hold_chance) return Event::Hold;
    }

    // A blocker drawn into a random punch while nothing's happening.
    if (engaged() && move_.move == RushMove::None && hands_out_ticks_ == 0 && rng01() < w_->chance(Scalar(0.012))) {
        punch_ticks_ = kPunchTicks;
        hands_out_ticks_ = kHandsOutTicks;
    }

    // On a run the line fires off the ball: hands on at the snap from further away.
    const Scalar reach = run_ && t < Scalar(0.35) && !cutoff_ && !late_ ? Scalar(2.3) : expecting_ ? Scalar(2.0) : kEngageDistance;
    // A cutoff only picks him up if he comes across the blocker toward the ball (a slow-playing
    // end outside him is left alone).
    const bool crossing = !cutoff_ || dot(r.pos - b.pos, outside_) < Scalar(0.1);
    if (!inactive_ && !engaged() && no_link_ticks_ == 0 && !r.is_down() && !b.is_down() && crossing) {
        // Fast mode (section 29): the step is replayed a tick at a time (both in a straight line) and
        // the hands go on at the first tick they'd have met, at that tick's distance - as the full
        // engine would. (T: checking only where the step ended, the hands went on closer - a shorter
        // arm - and fast mode gave up 5 points more pressure.)
        Scalar meet = -1;
        const int st = w_->step_ticks();
        for (int k = 1; k <= st && meet < 0; ++k) {
            const Scalar f = static_cast<Scalar>(k) / static_cast<Scalar>(st);
            const Scalar d = k == st ? length(r.pos - b.pos) : length((r0 + (r.pos - r0) * f) - (b0 + (b.pos - b0) * f));
            if (d < reach) meet = d;
        }
        // ... and a pass block's arm is longer by FastMode::engage_arm: the hand fight's coarser
        // physics and decisions otherwise let an engaged rusher sink into the pocket (T: section 29).
        if (meet >= 0 && !run_) meet += w_->engage_arm();
        if (meet >= 0) engage(meet);
    }
    return shed_time_ == t ? Event::Shed : Event::None;
}

void RushPair::hash_into(Hasher& h) const
{
    h.add_u16(blocker_);
    h.add_u16(rusher_);
    h.add_u8(pass_help_ ? 1 : 0);
    h.add_u8(static_cast<std::uint8_t>(move_.move));
    h.add_u32(static_cast<std::uint32_t>(move_.tick));
    h.add_u32(static_cast<std::uint32_t>(move_.side + 1));
    h.add_u32(static_cast<std::uint32_t>(move_.read_tick + 1));
    h.add_u8(move_.read ? 1 : 0);
    h.add_u8(static_cast<std::uint8_t>(move_.counter));
    h.add(hands_.rest_length);
    h.add(hands_.stiffness);
    h.add(hands_.break_force);
    for (int v : {move_cooldown_, counter_ticks_, hands_out_ticks_, punch_ticks_, stagger_ticks_, lunge_ticks_, no_link_ticks_}) {
        h.add_u32(static_cast<std::uint32_t>(v));
    }
    h.add_u8(static_cast<std::uint8_t>(counter_));
    h.add(lunge_dir_);
    h.add_u8(spin_wasted_ ? 1 : 0);
    h.add_u8(run_ ? 1 : 0);
    h.add_u8(run_read_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(run_shed_tick_ + 1));
    h.add_u8(run_rolled_ ? 1 : 0);
    h.add(run_edge_);
    h.add_u8(double_ ? 1 : 0);
    h.add_u8(cutoff_ ? 1 : 0);
    h.add_u8(static_cast<std::uint8_t>((late_ ? 1 : 0) | (inactive_ ? 2 : 0) | (custom_roll_ ? 4 : 0) | (expecting_ ? 8 : 0)));
    h.add_u16(prev_buttons_);
    for (Vec2 p : rusher_trail_) h.add(p);
    h.add_u32(static_cast<std::uint32_t>(trail_pos_));
    h.add_u32(static_cast<std::uint32_t>(moves_));
    h.add_u32(static_cast<std::uint32_t>(moves_countered_));
    h.add(shed_time_);
}

// ---------------------------------------------------------------------------------------------
PassRushDrill::PassRushDrill(const DrillSetup& setup) : setup_(setup), w_(setup.seed)
{
    // Right tackle in a two-point stance; edge rusher outside his shoulder, a yard off the ball.
    qb_ = {-setup.qb_depth, 0};
    blocker_ = w_.add_body(Side::Offense, body_params_from(setup.blocker), {-yards(1), -yards(2.8)}, {1, 0});
    rusher_ = w_.add_body(Side::Defense, body_params_from(setup.rusher), {yards(0.6), -yards(4.0)}, {-1, 0});
    pair_ = std::make_unique<RushPair>(w_, blocker_, rusher_, setup.blocker, setup.rusher, setup.style, Vec2{0, -1}, true);
}

DrillReport PassRushDrill::run()
{
    while (!over()) step(nullptr);
    return report_;
}

void PassRushDrill::step(const Input* human)
{
    if (over()) return;
    const Input rusher_in = pair_->rusher_input(human, qb_);
    const Input blocker_in = pair_->blocker_input(qb_);
    const BodyInput frame[2] = {{blocker_, blocker_in}, {rusher_, rusher_in}};
    w_.step(frame);

    const Scalar t = w_.time();
    if (pair_->after_step(t) == RushPair::Event::Hold) {
        finish(DrillOutcome::Hold);
        return;
    }

    const Body& r = w_.body(rusher_);
    const Body& b = w_.body(blocker_);
    if (b.is_down()) blocker_was_down_ = true;
    const Scalar to_qb = length(r.pos - qb_);
    if (r.is_down()) {
        finish(DrillOutcome::Pancake);
    } else if (to_qb < Scalar(1.0)) {
        if (report_.pressure_time < 0) report_.pressure_time = t;
        finish(DrillOutcome::Sack);
    } else {
        // Pressure: free within 2 yards of the QB, or the blocker driven back into his lap.
        const bool collapsed = engaged() && length(b.pos - qb_) < yards(1.75);
        if ((to_qb < yards(2) || collapsed) && report_.pressure_time < 0) report_.pressure_time = t;
        if (t >= setup_.time_limit) {
            finish(report_.pressure_time >= 0 ? DrillOutcome::Pressure
                   : blocker_was_down_       ? DrillOutcome::BlockerDown
                                             : DrillOutcome::Stalemate);
        }
    }
}

void PassRushDrill::finish(DrillOutcome o)
{
    report_.outcome = o;
    report_.end_time = w_.time();
    report_.moves = pair_->moves();
    report_.moves_countered = pair_->moves_countered();
    report_.shed_time = pair_->shed_time();
    report_.winning_move = pair_->winning_move();
    if (rusher_won(o) && report_.winning_move == RushMove::None) report_.winning_move = pair_->move().move;
}

std::uint64_t PassRushDrill::hash() const
{
    Hasher h;
    h.add_u64(w_.state_hash());
    pair_->hash_into(h);
    h.add_u8(blocker_was_down_ ? 1 : 0);
    h.add_u8(static_cast<std::uint8_t>(report_.outcome));
    h.add(report_.pressure_time);
    return h.value();
}

} // namespace fsim
