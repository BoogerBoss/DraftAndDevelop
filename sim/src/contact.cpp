#include "footballsim/contact.h"
#include "footballsim/curve.h"

#include <algorithm>
#include <cmath>

#include "footballsim/physics.h"

namespace fsim {

namespace {

// #34 fix pass step 3 (Rob 2026-11-20): the carrier's ratings move the contact odds by kCarrierSoft of
// what they did, the tackler's by kTacklerWeight - the same at even ratings (75). #34 the back (Rob
// 2026-11-21): the carrier's share is back to full (0.4 flattened every carrier, returners too).
constexpr Scalar kCarrierSoft = Scalar(1.0);
constexpr Scalar kTacklerWeight = Scalar(1.3);
constexpr Scalar kFloorSpread = Scalar(0.1); // #89 13-15: the miss floor's move with the carrier's juke and the tackling
constexpr Scalar kPilePush = Scalar(0.5); // #184 item 126: m/s of pile speed his legs are worth at 75 / 75
constexpr Scalar kPunchOut = Scalar(0.03); // #184 item 117: a second man's punch at the ball against a 75 (x the fumble curve)
constexpr Scalar kStiffArm = Scalar(1.5); // #89 T2-25: the stiff arm's help x(1 + 1.5 x (stiff arm - 0.75))
constexpr Scalar kK(double v) { return static_cast<Scalar>(v); }


Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

// How hard a head-on tackler drives into the pile (falling forward): 0.6 + 0.4 x hit power + 0.4
// x (willingness - 0.5).
// Hit or wrap (#74), at the ends (0 or 100): misses +-this, wraps -+this, forced fumbles x(1 +- this).
constexpr Scalar kHitMiss = Scalar(0.05);
constexpr Scalar kHitWrap = Scalar(0.10);
constexpr Scalar kHitFumble = Scalar(0.8);
constexpr Scalar kSeekFumble = Scalar(0.6); // seeks contact (#74): a big hit's fumble chance x(1 +- this) at 100 / 0
// Rob 2026-12-05 (rulebook 18): aggression is the chance to overrun, not the overrun - the all-out tackler (100)
// breaks down kAggHot less often (0: kAggHot more), so he arrives hot; play recognition decides what arriving hot costs:
// the out-of-control misses x clamp(1 + kRecHot x (0.75 - recognition), kRecHotMin, kRecHotMax) - x0.5 at 95, x1.5 at 55.
constexpr Scalar kAggHot = Scalar(0.15);
constexpr Scalar kRecHot = Scalar(2.5), kRecHotMin = Scalar(0.3), kRecHotMax = Scalar(1.7);
Scalar hot_cost(const TacklerRatings& r) { return clamp(1 + kRecHot * (Scalar(0.75) - unit(r.pursuit)), kRecHotMin, kRecHotMax); } // #184 item 43: pursuit
// Moves are chosen (Rob 2026-12-05): the AI carrier reads the right juke with chance kReadJuke + kReadJukeV x vision
// (0.83 at 75, 0.93 at 95, 0.73 at 55); the wrong one keeps kWrongJuke of the juke's bonus against the man in front.
constexpr Scalar kReadJuke = Scalar(0.45), kReadJukeV = Scalar(0.5), kWrongJuke = Scalar(0.4);
// The AI carrier's move: each tick a tackler closes within 2.8 m, chance kMoveChance (was 0.08 when his elusiveness
// counted without a move; moves are now the only way it counts - Rob 2026-12-05).
// The miss chance's base (Rob 2026-12-05 re-centre: -0.14 -> -0.125 once breaking down meant under control and
// elusiveness counted only through moves).
constexpr Scalar kMissBase = Scalar(-0.125);
constexpr Scalar kMoveChance = Scalar(0.08), kMoveSide = Scalar(0.04), kMoveSideGain = Scalar(1.5); // (from the side or behind: kMoveSide)
// The juke chance (Rob 2026-12-05: backs and receivers juke whenever they see the chance): past the line of scrimmage
// (behind it the run's own cuts steer him), one free tackler closing in front, kChanceLead s from his strike, no other free tackler within kChanceClear m of the carrier. He sees it with chance
// kSeeChance + kSeeChanceV x vision (0.85 at 75, 0.97 at 95, 0.73 at 55); a power runner takes him on instead with
// chance (seeks contact - 50) / 50 (never at 50 and under, 0.6 at 80, always at 100): the stiff arm 2/3, the truck 1/3. A false chance (a second man inside
// kChanceClear) fools a poor reader: he jukes into it with chance kFalseChance x (0.75 - vision), none from 75 up (0.72 at 30).
constexpr Scalar kChanceLead = Scalar(0.2), kChanceClear = Scalar(3), kSeeChance = Scalar(0.4), kSeeChanceV = Scalar(0.6);
constexpr Scalar kFalseChance = Scalar(1.6);
constexpr Scalar kJukeCalm = Scalar(0.2); // the juke's miss bonus on a man under control (0.12 until the juke chance, Rob 2026-12-05)
constexpr Scalar kJukeHot = Scalar(0.33); // ... and the extra on one out of control, x his recognition's cost
constexpr Scalar kJukeFwd = Scalar(1.0); // the juke's cut: sideways 1, forward this (0.35 until the juke chance, Rob 2026-12-05)
constexpr Scalar kJukeSkill = Scalar(3.0); // the juke's bonus x clamp(1 + this x (its rating - 0.75), 0.1, 2): x1.72 at 99, x1.6 at 95, x0.4 at 55, x0.1 at 40
// The AI dive (rulebook 18): within kDiveReach, the carrier in full flight (over kDiveFlight m/s), running away from
// him (over kDiveAway m/s) and he isn't
// gaining (closing under kDiveGain m/s), or the carrier
// inside kDiveGoal of the goal line with the tackler not squarely in front - his last chance: he lays out with chance
// kDiveLast + kDiveRec x (recognition - 0.75) + kDiveAgg x (aggression - 0.5) (0.05-0.9). Still gaining, he may
// misjudge one, once an approach: kDiveEarly + kDiveEarlyRec x (0.75 - recognition, if under) + kDiveEarlyAgg x
// (aggression - 0.5) (0-0.2). Only the nearest free man; one look at each an approach.
constexpr Scalar kDiveGain = Scalar(0), kDiveAway = Scalar(3), kDiveFlight = Scalar(6), kDiveGoal = Scalar(5 * 0.9144);
constexpr Scalar kDiveLast = Scalar(0.12), kDiveRec = Scalar(0.6), kDiveAgg = Scalar(0.4);
constexpr Scalar kAnkleTrip = Scalar(0.25); // a dive's grip is at the ankles: the trip roll 0.25 lower (0.47 at even ratings)
constexpr Scalar kDiveEarly = Scalar(0.003), kDiveEarlyRec = Scalar(0.2), kDiveEarlyAgg = Scalar(0.08);
Scalar drive_of(const TacklerRatings& r) { return Scalar(0.6) + Scalar(0.4) * unit(r.hit_power) + Scalar(0.4) * (unit(r.willingness) - Scalar(0.5)); }

// Falling forward: m of fall per m/s of the pile's speed, and what a gang tackle leaves of it.
// (T: 0.6 m with the pile measured at the first grip and half his own speed made 72% of 3rd-and-
// 1-2 runs; the pile at the down and 0.75 / 0.25 make 65%, NFL 63%.)
constexpr Scalar kFallPerSpeed = Scalar(0.75);
// The hit drives the pile (rulebook 18): a wrap closing faster than kShockFrom m/s takes his legs - shock
// (closing - kShockFrom) / kShockSpan (at most 1) x (0.4 + 0.6 x hit power) x (1.2 - 0.6 x balance), easing off over
// kShockTime; his drive x (1 - shock) meanwhile.
constexpr Scalar kShockFrom = Scalar(3);
constexpr Scalar kShockSpan = Scalar(5);
constexpr int kShockTicks = kTicksPerSecond * 4 / 10;
constexpr Scalar kGangFall = Scalar(0.4);
// A tackler in front of him holding on drives his legs: m/s against the pile per point of drive
// over 0.7 (an average tackler 0.4 m/s, a square hard hitter 0.9, an ankle tackler none).
constexpr Scalar kLegDrive = Scalar(2);

struct MoveTimingC {
    int windup;
    int active;
    int recovery;
};

MoveTimingC timing(CarrierMove m)
{
    switch (m) {
    case CarrierMove::Juke: return {3, 12, 20};
    case CarrierMove::Spin: return {4, 18, 20};
    case CarrierMove::StiffArm: return {2, 24, 15};
    case CarrierMove::Truck: return {3, 18, 15};
    case CarrierMove::Dive: return {2, 10, 0};
    case CarrierMove::None: break;
    }
    return {0, 0, 0};
}

constexpr Scalar kAttemptMargin = Scalar(0.9); // reach beyond touching: arms out, a lunge or a dive
// Down by contact: a defender touching him (gap between bodies) as he goes down, or reaching a hand to him on the
// ground; and how long a grip counts as the contact that put him down after it's gone.
constexpr Scalar kTouchFalling = Scalar(0.15), kTouchGrounded = Scalar(0.5);
constexpr int kTouchMemory = kTicksPerSecond / 2;
constexpr Scalar kCloseMargin = Scalar(0.45);  // inside this it's a square-up tackle, beyond it a lunge
constexpr Scalar kBlockReach = Scalar(0.6);    // a blocked defender's free arm

} // namespace

const char* to_string(CarrierMove m)
{
    switch (m) {
    case CarrierMove::None: return "none";
    case CarrierMove::Juke: return "juke";
    case CarrierMove::Spin: return "spin";
    case CarrierMove::StiffArm: return "stiff-arm";
    case CarrierMove::Truck: return "truck";
    case CarrierMove::Dive: return "dive";
    }
    return "?";
}

ContactSystem::ContactSystem(World& w, BodyId carrier, const CarrierRatings& carrier_ratings,
                             const std::vector<std::pair<BodyId, TacklerRatings>>& tacklers, Scalar goal_x, int secure_ticks)
    : w_(&w), carrier_(carrier), cr_(carrier_ratings), goal_x_(goal_x), secure_ticks_(secure_ticks)
{
    for (const auto& [id, r] : tacklers) {
        Tackler t;
        t.id = id;
        t.r = r;
        // He breaks down on his tackling; the aggressive one comes in hot more often (Rob 2026-12-05).
        t.breaks_down = w_->rng().next_unit() < Scalar(0.35) + Scalar(0.65) * unit(r.tackling) - 2 * kAggHot * (unit(r.aggression) - Scalar(0.5));
        // Willingness: the ankle tackler goes low - half the time at 30, always at 10, never from 50 (the hurdle's cue).
        t.goes_low = w_->rng().next_unit() < clamp(Scalar(0.5) - (static_cast<Scalar>(r.willingness) - 30) / 40, Scalar(0), Scalar(1));
        tacklers_.push_back(t);
    }
    trail_.fill(w_->body(carrier_).pos);
    w_->set_speed_scale(carrier_, Scalar(0.95)); // ball in his arm costs a step
    born_tick_ = w_->tick();
}

Scalar ContactSystem::break_k() const
{
    const Body& c = w_->body(carrier_);
    const Scalar top = max(Scalar(1), max(c.params.max_speed, c.params.sprint_speed));
    const Scalar held = static_cast<Scalar>(w_->tick() - born_tick_) / kTicksPerSecond;
    return (Scalar(0.25) + Scalar(0.75) * min(Scalar(1), length(c.vel) / (Scalar(0.55) * top))) *
           (Scalar(0.4) + Scalar(0.6) * min(Scalar(1), held / Scalar(0.6)));
}

// #184 items 122-123 (break tackle, Locked 2026-12-08; marked for tuning): an arm tackle 50 / 30 / 18 / 10% at 99 / 75 / 50
// / 30 break tackle, a wrap 6 / 3 / 1.5 / 0.5%; x the tackler's top-heavy tackling (x0.40 / 1.0 / 1.3 / 1.6), x0.5 with a
// second tackler on him, x his momentum and time with the ball (item 124).
Scalar ContactSystem::tear_free(const Tackler& t, int others, bool arm) const
{
    const Scalar base = arm ? rating_curve(cr_.break_tackle, Scalar(0.5), Scalar(0.3), Scalar(0.18), Scalar(0.1))
                            : rating_curve(cr_.break_tackle, Scalar(0.06), Scalar(0.03), Scalar(0.015), Scalar(0.005));
    return base * top_heavy(t.r.tackling, Scalar(3.8), Scalar(1.05)) * (others > 0 ? Scalar(0.5) : Scalar(1)) * break_k();
}

void ContactSystem::fumble_now(BodyId by)
{
    const Body& c = w_->body(carrier_);
    stats_.fumbled = true;
    stats_.fumble_by = by;
    Scalar best = 1e9;
    for (const Body& b : w_->bodies()) {
        if (b.id == carrier_ || b.is_down()) continue;
        const Scalar dd = length(b.pos - c.pos);
        if (dd < best) {
            best = dd;
            stats_.defense_recovered = b.side == Side::Defense;
        }
    }
    stats_.down_x = c.pos.x;
}

int ContactSystem::wrapped_by() const
{
    int n = 0;
    for (const Tackler& t : tacklers_) n += t.link != kNoLink ? 1 : 0;
    return n;
}

Vec2 ContactSystem::seen_carrier(int lag) const
{
    return w_->read_trail(trail_, trail_pos_, lag);
}

Vec2 ContactSystem::forward() const
{
    const Body& c = w_->body(carrier_);
    return length_sq(c.vel) > Scalar(0.25) ? normalized_or(c.vel, c.facing) : c.facing;
}

Scalar ContactSystem::move_progress() const
{
    if (move_ == CarrierMove::None) return 0;
    const MoveTimingC t = timing(move_);
    const int total = t.windup + t.active + t.recovery;
    return total > 0 ? clamp(static_cast<Scalar>(move_tick_) / static_cast<Scalar>(total), 0, 1) : 0;
}

bool ContactSystem::move_active() const
{
    if (move_ == CarrierMove::None) return false;
    const MoveTimingC t = timing(move_);
    return move_tick_ >= t.windup && move_tick_ < t.windup + t.active;
}

void ContactSystem::start_move(CarrierMove m, int side)
{
    if (move_ != CarrierMove::None || move_cooldown_ > 0 || m == CarrierMove::None) return;
    move_ = m;
    move_tick_ = 0;
    move_side_ = side;
    ++stats_.moves;
    if (m == CarrierMove::Dive) dive_ticks_ = timing(m).windup + timing(m).active;
}

// #89 T3-32: the juke a situation calls for, and the card rating it reads: over a tackler going low (goes_low: what
// he's doing, from his willingness - Rob 2026-12-05) the hurdle; one coming from the side or behind (not within kStopFront of straight ahead) the
// stop-and-go, letting him overrun it; one in front, under kJumpCutSpeed m/s the jump cut, at speed the dead leg.
constexpr Scalar kStopFront = Scalar(0.5), kJumpCutSpeed = Scalar(6);
JukeKind ContactSystem::juke_kind_for(const Tackler* t) const
{
    const Body& c = w_->body(carrier_);
    if (t) {
        const Body& b = w_->body(t->id);
        if (t->goes_low) return JukeKind::Hurdle;
        if (dot(normalized_or(b.pos - c.pos, forward()), normalized_or(c.vel, forward())) < kStopFront) return JukeKind::StopGo;
    }
    return length(c.vel) < kJumpCutSpeed ? JukeKind::JumpCut : JukeKind::DeadLeg;
}
int ContactSystem::juke_rating(JukeKind k) const
{
    switch (k) {
    case JukeKind::Hurdle: return cr_.hurdle_r();
    case JukeKind::StopGo: return cr_.stop_go_r();
    case JukeKind::JumpCut: return cr_.jump_cut_r();
    case JukeKind::DeadLeg: break;
    }
    return cr_.dead_leg_r();
}
int ContactSystem::juke_rating(const Tackler* t) const { return juke_rating(juke_kind_for(t)); }

// ---------------------------------------------------------------------------------------------
Input ContactSystem::carrier_input(const Input* human, Vec2 ai_stick)
{
    const Body& c = w_->body(carrier_);
    const Vec2 fwd = forward();

    // Nearest free tackler, for move choice and juke direction.
    const Tackler* nearest = nullptr;
    Scalar nearest_d = 1e9;
    for (const Tackler& t : tacklers_) {
        const Body& b = w_->body(t.id);
        if (b.is_down() || t.link != kNoLink) continue;
        const Scalar d = length(b.pos - c.pos);
        if (d < nearest_d) {
            nearest_d = d;
            nearest = &t;
        }
    }
    const int away_side = nearest && cross(fwd, w_->body(nearest->id).pos - c.pos) > 0 ? -1 : 1;

    Vec2 stick = ai_stick;
    // The hurdle (Part 3, starting rule): a single body square in his path within 1.5 m - the AI above 3/4 of his top
    // speed; the human on either juke button (stubbed there until #178's hurdle button). Never a body stack.
    bool hurdle_now = false;
    {
        bool stack = false;
        if (c.air_ticks == 0 && !c.is_down() && w_->body_in_path(carrier_, Scalar(1.5), stack) != kNoBody && !stack) {
            if (human) hurdle_now = !first_input_ && (human->buttons & ~prev_buttons_ & (kButtonJukeLeft | kButtonJukeRight)) != 0;
            else hurdle_now = length(c.vel) > Scalar(0.75) * c.params.sprint_speed;
        }
        if (hurdle_now) {
            w_->start_hurdle(carrier_);
            ++stats_.hurdles;
        }
    }
    if (human) {
        stick = human->move();
        const std::uint16_t pressed = first_input_ || hurdle_now ? std::uint16_t(0) : static_cast<std::uint16_t>(human->buttons & ~prev_buttons_);
        prev_buttons_ = human->buttons;
        const Scalar lateral = cross(fwd, stick);
        const int side = abs(lateral) > Scalar(0.3) ? (lateral > 0 ? 1 : -1) : away_side;
        if (pressed & kButtonJukeLeft) start_move(CarrierMove::Juke, 1);       // to his left
        else if (pressed & kButtonJukeRight) start_move(CarrierMove::Juke, -1); // to his right
        else if (pressed & kButtonTruck) start_move(CarrierMove::Truck, side);
        else if (pressed & kButtonPrimary) start_move(CarrierMove::StiffArm, side);
        else if (pressed & kButtonSecondary) start_move(CarrierMove::Spin, side);
        else if (pressed & kButtonTertiary) start_move(CarrierMove::Dive, side);
    } else if (nearest && move_ == CarrierMove::None && move_cooldown_ == 0) {
        // AI: a tackler closing in front of him, about to strike: pick a move that suits him.
        const Body& t = w_->body(nearest->id);
        const Vec2 to_t = t.pos - c.pos;
        const bool in_front = dot(normalized_or(to_t, fwd), fwd) > Scalar(0.2);
        const bool closing = dot(t.vel - c.vel, -normalized_or(to_t, fwd)) > 1;
        // The dive for the goal line: only when it can get there - 1.3 m (a 0.2 s lunge plus the
        // ball ahead of him) and going forward (Rob 2026-11-19; T: from 2.5 m, at the 1 a back dove
        // behind his own line into the pile, and runs from the 1 lost yards 30-47% of the time).
        if (goal_x_ - c.pos.x < Scalar(1.3) && c.vel.x > 1 && nearest_d < 3) {
            start_move(CarrierMove::Dive, away_side);
        } else if (juker_ && c.pos.x > 0 && in_front && closing && !nearest->chance_rolled // (past the line: x 0 is the snap's)
                   && (nearest_d - 2 * kContactRadius - kAttemptMargin)
                          <= kChanceLead * dot(t.vel - c.vel, -normalized_or(to_t, fwd))) {
            // The juke chance (above): looked at once an approach.
            const_cast<Tackler*>(nearest)->chance_rolled = true;
            bool alone = true;
            for (const Tackler& o : tacklers_) {
                if (&o == nearest || o.link != kNoLink) continue;
                const Body& ob = w_->body(o.id);
                if (!ob.is_down() && length(ob.pos - c.pos) < kChanceClear) alone = false;
            }
            bool go = false;
            if (alone) {
                ++stats_.chances;
                if (rng01() < rating_curve(cr_.vision, Scalar(0.92), Scalar(0.82), Scalar(0.68), Scalar(0.55))) { // #184 item 119
                    ++stats_.chances_seen;
                    go = true;
                }
            } else if (rng01() < rating_curve(cr_.vision, Scalar(0.05), Scalar(0.15), Scalar(0.40), Scalar(0.65))) { // #184 item 119
                ++stats_.false_chances;
                go = true;
            }
            if (go) {
                if (rng01() < max(Scalar(0), (static_cast<Scalar>(cr_.seeks_contact) - 50) / 50)) {
                    // #184 item 134: stiff arm 2/3, truck 1/3, each x (1 + its rating - 0.75)
                    const Scalar wa = Scalar(2) / 3 * (Scalar(0.25) + unit(cr_.stiff_r())), wt = Scalar(1) / 3 * (Scalar(0.25) + unit(cr_.churn_r()));
                    start_move(rng01() * (wa + wt) < wa ? CarrierMove::StiffArm : CarrierMove::Truck, away_side); // lowers the shoulder
                }
                else
                    start_move(CarrierMove::Juke, away_side);
            }
        } else if (!in_front && dot(t.vel - c.vel, -normalized_or(to_t, fwd)) > kMoveSideGain && nearest_d < Scalar(2.0)
                   && rng01() < w_->chance(kMoveSide)) {
            // From the side or behind (Rob 2026-12-05, moves are chosen): only when he's about to be caught (the man
            // gaining over kMoveSideGain m/s, inside 2 m) - no power move: the stop-and-go lets him overrun it (the
            // juke, picked by vision), or the spin out of his reach. (Earlier, the cut cost more speed than it saved.)
            // #184 items 131, 134: up to level with him the stiff arm works too - juke 0.6, spin 0.2, stiff arm 0.2 (from
            // 0.75 / 0.25), each x (1 + its rating - 0.75). Marked for tuning.
            const Scalar wj = Scalar(0.6) * (Scalar(0.25) + unit(cr_.stop_go_r())), ws = Scalar(0.2) * (Scalar(0.25) + unit(cr_.spin_r()));
            const Scalar wa = Scalar(0.2) * (Scalar(0.25) + unit(cr_.stiff_r()));
            const Scalar roll = rng01() * (wj + ws + wa);
            start_move(roll < wj ? CarrierMove::Juke : roll < wj + ws ? CarrierMove::Spin : CarrierMove::StiffArm, away_side);
        } else if (in_front && closing && nearest_d < Scalar(2.8) && rng01() < w_->chance(kMoveChance)) {
            // One mix for every carrier (#34 the back, T): juke 0.45, spin 0.1, stiff-arm 0.3, truck 0.15.
            // Each rating now only helps its own moves. (It was a switch - elusiveness at least break
            // tackle: juke 0.6, spin 0.15, stiff-arm 0.25; else truck 0.45, stiff-arm 0.4, juke 0.15 - and
            // at even ratings the power mix ran 0.28 yd a carry better, so a less elusive back ran better.
            // Juke 0.5 / truck 0.1 made the back's value flat at the top; truck 0.3 / stiff-arm 0.3 ran 11
            // personnel 0.85 yd a carry over 12 against Cover 3 - the guard is 0.7.)
            // Seeks contact (#74): the juke's share x(2 - L) and the truck's and stiff-arm's x L, L = 0.6 at 0
            // to 1.4 at 100 (the mix rescaled to 1); at 50 the mix above.
            Scalar roll = rng01();
            {
                // #184 item 134: each share x (1 + (its rating - 0.75)), rescaled; seeks contact kept.
                const Scalar L = Scalar(0.6) + Scalar(0.8) * unit(cr_.seeks_contact);
                const Scalar wj = Scalar(0.45) * (2 - L) * (Scalar(0.25) + unit(cr_.elusiveness)), ws = Scalar(0.10) * (Scalar(0.25) + unit(cr_.spin_r()));
                const Scalar wa = Scalar(0.30) * L * (Scalar(0.25) + unit(cr_.stiff_r())), wt = Scalar(0.15) * L * (Scalar(0.25) + unit(cr_.churn_r()));
                const Scalar tot = wj + ws + wa + wt;
                // Map onto the fixed thresholds below: juke / spin / stiff-arm / truck.
                roll = roll * tot;
                roll = roll < wj ? roll / wj * Scalar(0.45)
                     : roll < wj + ws ? Scalar(0.45) + (roll - wj) / ws * Scalar(0.10)
                     : roll < wj + ws + wa ? Scalar(0.55) + (roll - wj - ws) / wa * Scalar(0.30)
                                           : Scalar(0.85) + (roll - wj - ws - wa) / wt * Scalar(0.15);
            }
            const CarrierMove m = roll < Scalar(0.45) ? CarrierMove::Juke
                                : roll < Scalar(0.55) ? CarrierMove::Spin
                                : roll < Scalar(0.85) ? CarrierMove::StiffArm
                                                      : CarrierMove::Truck;
            start_move(m, away_side);
        }
    }
    first_input_ = false;
    if (move_ == CarrierMove::Juke && move_tick_ == 0) { // #89 T3-32
        // Moves are chosen (Rob 2026-12-05): the juke the tackler calls for; the AI reads it with his vision, and
        // misread throws one of the other three. (The human's buttons will pick it - for now he gets the right one.)
        juke_kind_ = juke_kind_for(nearest);
        juke_right_ = true;
        if (!human) {
            ++stats_.jukes;
            if (rng01() >= rating_curve(cr_.vision, Scalar(0.90), Scalar(0.80), Scalar(0.68), Scalar(0.58))) { // #184 item 119
                const int k = static_cast<int>(rng01() * 3) % 3;
                juke_kind_ = static_cast<JukeKind>((static_cast<int>(juke_kind_) + 1 + k) % 4);
                juke_right_ = false;
                ++stats_.wrong_jukes;
            }
        }
        juke_r_ = juke_rating(juke_kind_);
    }

    // Move force patterns, plus legs wrapped up.
    Scalar drive = 1, pad = 0, base = 1, traction = 1;
    if (move_ != CarrierMove::None) {
        const bool active = move_active();
        switch (move_) {
        case CarrierMove::Juke:
            if (active) {
                stick = normalized_or(perp(fwd) * static_cast<Scalar>(move_side_) + fwd * kJukeFwd, fwd);
                // (#34 step 3: x kCarrierSoft around 75 - was 1.6 + elusiveness, 1.3 + 0.5 x elusiveness.)
                // (#89 T3-32: the juke's own rating, juke_r_ - elusiveness when not sent.)
                drive = Scalar(2.35) + kCarrierSoft * (unit(juke_r_) - Scalar(0.75));
                traction = Scalar(1.675) + kCarrierSoft * Scalar(0.5) * (unit(juke_r_) - Scalar(0.75));
            }
            break;
        case CarrierMove::Spin:
            if (active) drive = Scalar(0.85);
            break;
        case CarrierMove::StiffArm:
            break;
        case CarrierMove::Truck:
            if (active) {
                pad = Scalar(-0.45);
                drive = Scalar(1.2) + Scalar(0.3) * unit(cr_.churn_r()); // (#89 T2-25: leg drive)
                base = Scalar(1.2) + Scalar(0.4) * unit(cr_.churn_r());
                stick = fwd;
            }
            break;
        case CarrierMove::Dive:
            stick = fwd;
            drive = Scalar(1.5);
            break;
        case CarrierMove::None: break;
        }
        const MoveTimingC t = timing(move_);
        if ((move_tick_ += w_->step_ticks()) >= t.windup + t.active + t.recovery) {
            move_ = CarrierMove::None;
            move_cooldown_ = 10;
        }
    } else if (move_cooldown_ > 0) {
        move_cooldown_ = std::max(0, move_cooldown_ - w_->step_ticks());
    }
    // Just caught it: the ball gets tucked before he's back to full drive.
    if (secure_ticks_ > 0) {
        secure_ticks_ = std::max(0, secure_ticks_ - w_->step_ticks());
        drive *= Scalar(0.5);
    }
    // A strong runner keeps his feet and his legs churning through contact (yards after contact);
    // each tackler wrapped around his legs makes him easier to put down.
    // #34 step 3: x(1.1375 + 0.12 x (break tackle - 0.75)) and x(1.1 + 0.1 x ...) - the same at 75, half
    // the spread (it was 0.95 + 0.25 x / 0.95 + 0.2 x break tackle).
    const Scalar bt = unit(cr_.churn_r()) - Scalar(0.75); // (#89 T2-25: leg drive, once sent)
    base *= kK(1.1375) + kCarrierSoft * Scalar(0.25) * bt;
    drive *= kK(1.1) + kCarrierSoft * Scalar(0.2) * bt;
    // A hard hit took his legs (rulebook 18): they come back over kShockTime.
    if (shock_ticks_ > 0) drive *= 1 - shock_ * static_cast<Scalar>(shock_ticks_) / static_cast<Scalar>(kShockTicks);
    base *= std::pow(Scalar(0.72), static_cast<Scalar>(wrapped_by()));
    w_->set_modifiers(carrier_, drive, pad, base, traction);
    // A human carrier jogs unless he holds sprint (RT); the AI always runs flat out.
    const bool sprint = human ? human->held(kButtonSprint) : true;
    return Input::from_stick(stick, sprint ? kButtonSprint : kButtonNone);
}

// ---------------------------------------------------------------------------------------------
void ContactSystem::tackler_inputs(std::vector<BodyInput>& out)
{
    const Body& c = w_->body(carrier_);
    for (Tackler& t : tacklers_) {
        const Body& d = w_->body(t.id);
        if (d.is_down()) {
            out.push_back({t.id, Input{}});
            continue;
        }
        if (t.link != kNoLink) {
            // Wrapped up: drive him back along the line he hit on (rulebook 18, "The hit drives the pile") - head-on
            // straight back, from the side back and across; from behind, sit back and ride him down.
            w_->set_modifiers(t.id, t.arm ? Scalar(1.0) : Scalar(1.3), Scalar(-0.2), Scalar(1.2));
            const Vec2 line = dot(t.hit_dir, forward()) > Scalar(0.3) ? -forward() : normalized_or(t.hit_dir - forward(), -forward());
            out.push_back({t.id, Input::from_stick(line, kButtonSprint)});
            continue;
        }
        w_->set_modifiers(t.id, 1, 0, 1);
        if (t.cooldown > 0) {
            t.cooldown = std::max(0, t.cooldown - w_->step_ticks());
            out.push_back({t.id, Input::from_stick(normalized_or(c.pos - d.pos, {1, 0}) * Scalar(0.5))});
            continue;
        }

        // Pursuit: intercept where he'll be, from what was seen a moment ago.
        const int lag = 3 + static_cast<int>(std::lround(8 * (1 - unit(t.r.pursuit))));
        const Vec2 cp = seen_carrier(lag);
        const Vec2 cv = (cp - seen_carrier(lag + 4)) / (4 * kTickDt);
        const Vec2 rel = cp - d.pos;
        const Scalar s = d.params.sprint_speed;
        const Scalar a = dot(cv, cv) - s * s;
        const Scalar b = 2 * dot(cv, rel);
        const Scalar cc = dot(rel, rel);
        Scalar tt = length(rel) / s;
        if (abs(a) > Scalar(1e-6)) {
            const Scalar disc = b * b - 4 * a * cc;
            if (disc >= 0) {
                const Scalar r1 = (-b - sqrt(disc)) / (2 * a);
                const Scalar r2 = (-b + sqrt(disc)) / (2 * a);
                const Scalar best = r1 > 0 ? (r2 > 0 ? min(r1, r2) : r1) : r2;
                if (best > 0) tt = best;
            }
        }
        const Vec2 aim = cp + cv * min(tt, Scalar(1.5));
        Vec2 stick = normalized_or(aim - d.pos, {1, 0});

        // Hustle (Rob 2026-11-20; rulebook section 2): with the carrier running away from him -
        // more than 6 m off and moving away at more than 0.3 of his speed - he keeps sprinting for
        // 0.2 + 2.5 x hustle^2 s (1.6 s at 75, 0.8 at 50, 2.5 at 95), then eases to 0.4 + 0.5 x hustle
        // of his sprint until the play comes back toward him. Pursuit stays the angle. (T: at 0.4 + 4 h^2
        // and 0.45 + 0.4 h nearly every chase ended first: hustle 30 and 95 played the same.)
        {
            const Vec2 away = c.pos - d.pos;
            const Scalar gap = length(away);
            const bool running_away = gap > 6 && dot(c.vel, normalized_or(away, {1, 0})) > Scalar(0.3) * length(c.vel) && length(c.vel) > 3;
            if (running_away) ++t.trailing;
            else {
                t.trailing = 0;
                t.eased = false;
            }
            const Scalar h = motor_h(t.r.motor);
            if (t.trailing > static_cast<int>(std::lround((Scalar(0.2) + Scalar(2.5) * h * h) * kTicksPerSecond))) t.eased = true;
            if (t.eased) {
                out.push_back({t.id, Input::from_stick(stick * (Scalar(0.4) + Scalar(0.5) * h))});
                continue;
            }
        }

        // Break down under control as he closes on you: chop the feet from about 5 m out.
        // (Fast mode: braking for where they'll be after the step's extra ticks - section 29.)
        const Scalar ahead = static_cast<Scalar>(w_->step_ticks() - 1) * kTickDt;
        const Scalar dist = length(c.pos - d.pos) - (ahead > 0 ? max(Scalar(0), -dot(c.vel - d.vel, normalized_or(c.pos - d.pos, {1, 0}))) * ahead : Scalar(0));
        // Only when he's heading right at you; if he's crossing your face, keep attacking the angle.
        const bool coming_at = length(c.vel) > 1 && dot(normalized_or(c.vel, {1, 0}), normalized_or(d.pos - c.pos, {1, 0})) > Scalar(0.75);
        if (t.breaks_down && coming_at && dist < Scalar(3.5)) stick *= clamp(Scalar(0.6) + Scalar(0.12) * (dist - 1), Scalar(0.6), Scalar(1));
        out.push_back({t.id, Input::from_stick(stick, kButtonSprint)});
    }
}

// The contact itself: miss, arm tackle or wrap, rolled from who's doing what.
void ContactSystem::attempt(Tackler& t, bool from_block)
{
    const Body& c = w_->body(carrier_);
    const Body& d = w_->body(t.id);
    const Vec2 fwd = forward();
    const Vec2 to_t = normalized_or(d.pos - c.pos, fwd);
    const Scalar front = dot(fwd, to_t); // +1 head on, -1 from behind
    const Scalar closing = dot(d.vel - c.vel, -to_t);
    // Under control: slow, not closing much, or he broke down squarely in front of him (aggression decides how often he
    // doesn't - Rob 2026-12-05; a man attacking the angle from the side stays as fast as he is).
    const bool controlled = length(d.vel) < Scalar(0.75) * d.params.sprint_speed || closing < 3 || (t.breaks_down && front > Scalar(0.5));
    const Scalar T = unit(t.r.tackling);
    const bool active = move_active();
    // No move, no juke (Rob 2026-12-05): his elusiveness counts only through the move he's making - the juke he threw
    // (juke_r_, picked at its start) or the spin. Running straight, it's the tackler, the angle and the speeds.
    const bool juking = active && move_ == CarrierMove::Juke, spinning = active && move_ == CarrierMove::Spin;
    const Scalar E = juking ? unit(juke_r_) : spinning ? unit(cr_.spin_r()) : Scalar(0.75);
    const Scalar hot = hot_cost(t.r); // what arriving out of control costs him: his play recognition
    // Hit or wrap picks the tackle (Rob 2026-12-05): he goes for the big hit with chance hit or wrap / 100, else the
    // wrap-up; the type carries the odds (+-0.5: the old ends). Out of a block or on a dive it's neither.
    const bool typed = !from_block && !diving_;
    const bool hit_try = typed && rng01() < unit(t.r.hit_or_wrap);
    if (hit_try) ++stats_.hit_tries;
    const Scalar hw = typed ? (hit_try ? Scalar(0.5) : Scalar(-0.5)) : Scalar(0);
    // Part 3: in the air on a hurdle he's much easier to bring down - break tackle as if halved.
    const Scalar S = unit(c.air_ticks > 0 ? cr_.break_tackle / 2 : cr_.break_tackle);
    if (c.air_ticks > 0) ++stats_.air_tackles;

    ++stats_.attempts;
    if (from_block) ++stats_.from_block;
    {
        bool traffic = w_->tick() - born_tick_ < static_cast<std::uint64_t>(kTicksPerSecond * 3 / 10);
        for (const Tackler& o : tacklers_)
            if (&o != &t && !w_->body(o.id).is_down() && length(w_->body(o.id).pos - c.pos) < 3) traffic = true;
        (traffic ? stats_.attempts_traffic : stats_.attempts_space)++;
    }
    if (stats_.first_tackler == kNoBody) {
        stats_.first_tackler = t.id;
        stats_.first_attempt_y = c.pos.y;
    }

    // Calibrated so evenly rated players miss or break about 15% of attempts (NFL 10-20%).
    // #34 step 3: the carrier's share x kCarrierSoft, the tackler's x kTacklerWeight (the same at even
    // ratings; it was 0.35 x E - 0.35 x T).
    Scalar p_miss = kMissBase + kCarrierSoft * Scalar(0.35) * (E - Scalar(0.75)) - kTacklerWeight * Scalar(0.35) * (T - Scalar(0.75)) + (controlled ? Scalar(0) : Scalar(0.08) * hot)
        + (closing > 6 ? Scalar(0.05) : Scalar(0));
    // The juke against the man in front: +0.12, +0.45 on one arriving out of control (the extra x his recognition's
    // cost); the wrong juke keeps kWrongJuke of it.
    // The move is the skill (Rob 2026-12-05): the bonus x clamp(1 + kJukeSkill x (juke - 0.75), 0.1, 2).
    // (In front any juke; from the side or behind only the stop-and-go works - he lets him run past.)
    if (juking && (front > 0 || juke_kind_ == JukeKind::StopGo)) {
        ++stats_.juked_tries;
        p_miss += (controlled ? kJukeCalm : kJukeCalm + kJukeHot * hot) * (juke_right_ ? Scalar(1) : kWrongJuke)
                * clamp(1 + kJukeSkill * (unit(juke_r_) - Scalar(0.75)), Scalar(0.1), Scalar(2));
    }
    if (spinning) p_miss += Scalar(0.12);
    // #89 T2-25: the stiff arm's help x sa = 1 + 1.5 x (stiff arm - 0.75), at least 0.2, once it's sent (unsent: 1).
    // #184 item 130: one factor (his stiff arm; unsent, break tackle) for the miss, the wrap and the shove. Item 131: up to
    // level with him (front >= 0). Item 133: x clamp(1.4 - 0.4 x p / 400, 0.6, 1.4), p the tackler's closing momentum.
    const Scalar sa = max(Scalar(0.2), 1 + kStiffArm * (unit(cr_.stiff_r()) - Scalar(0.75)));
    const Scalar sa_close = clamp(Scalar(1.4) - Scalar(0.4) * d.params.mass * max(Scalar(0), closing) / 400, Scalar(0.6), Scalar(1.4));
    if (active && move_ == CarrierMove::StiffArm && front >= 0) p_miss += Scalar(0.1) * sa * sa_close;
    if (move_ == CarrierMove::Dive) p_miss -= Scalar(0.1);
    // A lunge from the edge of his reach misses more than a square-up tackle.
    const Scalar reach_used = length(d.pos - c.pos) - (2 * kContactRadius + kCloseMargin);
    if (reach_used > 0) p_miss += Scalar(0.22) * reach_used;
    if (from_block) p_miss += Scalar(0.15); // one arm free, body turned the wrong way
    // (A dive's extra miss chance is gone, player capsules Part 4: the aim error and the flight decide it.)
    // The tackle he went for (hw above): the big hit misses kHitMiss more, the wrap-up kHitMiss less; his tackling
    // (T, above) decides how well he executes either. (Aggression no longer adds misses: it's how often he arrives hot.)
    p_miss += 2 * kHitMiss * hw;
    // The floor moves with the two men (#89 13-15, rulebook 18): a tackler arriving under control near the line sits
    // at it, so a flat 2% hid the carrier's juke there. 2% at even ratings, +-kFloorSpread x the gap, 0.5% to 6%.
    const Scalar floor = clamp(Scalar(0.02) + kFloorSpread * (kCarrierSoft * (E - Scalar(0.75)) - kTacklerWeight * (T - Scalar(0.75))),
                               Scalar(0.005), Scalar(0.06));
    if (t.weakened) p_miss += Scalar(0.10); // #184 item 143: after a failed break-up
    p_miss = clamp(p_miss, floor, Scalar(0.92));

    if (rng01() < p_miss) {
        if (stats_.misses < 8) stats_.missed_by[std::size_t(stats_.misses)] = t.id;
        ++stats_.misses;
        t.cooldown = 36; // overran it, gathering himself
        return;
    }

    // #184 item 124: break tackle's wrap-to-arm term x his momentum and time with the ball.
    Scalar p_wrap = Scalar(0.65) + kTacklerWeight * Scalar(0.5) * (T - Scalar(0.75)) - kCarrierSoft * Scalar(0.3) * (S - Scalar(0.75)) * break_k() + (abs(front) < Scalar(0.5) ? Scalar(0.1) : Scalar(0))
        - (front < Scalar(-0.3) ? Scalar(0.05) : Scalar(0));
    p_wrap -= 2 * kHitWrap * hw; // the hitter arrives to hit, not to wrap
    if (active && move_ == CarrierMove::StiffArm && front >= 0) p_wrap -= Scalar(0.25) * sa * sa_close; // #184 items 130-133
    if (active && move_ == CarrierMove::Spin) p_wrap -= Scalar(0.2);
    if (active && move_ == CarrierMove::Truck) p_wrap -= Scalar(0.15) * c.params.mass / d.params.mass * (Scalar(0.25) + unit(cr_.pile_r()));
    if (t.weakened) p_wrap *= Scalar(0.5);
    t.weakened = false;
    p_wrap = clamp(p_wrap, Scalar(0.05), Scalar(0.95));
    const bool wrap = !from_block && !diving_ && rng01() < p_wrap; // out of a block, or laid out (an ankle tackle), it's an arm at best

    // The grip starts where they are (no spring snap), and doesn't jerk on the separation speed.
    LinkParams lp;
    lp.rest_length = length(d.pos - c.pos);
    if (wrap) {
        lp.stiffness = 20000;
        lp.damping = 600;
        lp.break_force = 2700 + 2800 * T;
    } else {
        lp.stiffness = 10000;
        lp.damping = 300;
        lp.break_force = 1600 + 1200 * T;
    }
    // The collision for falling forward (Rob 2026-11-18): the first grip starts a pile carrying his
    // forward momentum (weight x speed downfield, x 1 + 0.6 x (trucking - 0.75)); each tackler adds
    // his weight and his own downfield momentum - head-on that's against him, scaled by how hard
    // he drives into it (0.6 + 0.4 x hit power + 0.4 x (willingness - 0.5)); from behind or the
    // side he's carried along.
    const bool first_grip = wrapped_by() == 0;
    const LinkId l = w_->add_link(t.id, carrier_, lp);
    if (l == kNoLink) return;
    {
        const Scalar vc = max(Scalar(0), c.vel.x), vt = d.vel.x;
        if (first_grip) {
            pile_p_ = c.params.mass * vc * (1 + Scalar(1.2) * (unit(cr_.pile_r()) - Scalar(0.75))) /* #184 item 127 */;
            pile_m_ = c.params.mass;
            grip_stop_ = 0;
        }
        pile_p_ += d.params.mass * (vt < 0 ? vt * drive_of(t.r) : vt);
        pile_m_ += d.params.mass;
        // A square wrap at the waist stops the fall; an arm or an ankle tackle doesn't.
        const Scalar stop = wrap ? clamp(Scalar(0.3) + Scalar(0.4) * unit(t.r.tackling) + Scalar(0.6) * (unit(t.r.willingness) - Scalar(0.5)), Scalar(0), Scalar(1))
                                 : Scalar(0.1);
        grip_stop_ = max(grip_stop_, stop);
    }
    t.link = l;
    t.arm = !wrap;
    t.ankle = diving_;
    t.hit_dir = normalized_or(d.vel, normalized_or(c.pos - d.pos, -fwd)); // before the collision below
    if (wrap && closing > kShockFrom) {
        const Scalar sh = min(Scalar(1), (closing - kShockFrom) / kShockSpan) * (Scalar(0.4) + Scalar(0.6) * unit(t.r.hit_power))
            * (Scalar(1.2) - Scalar(0.6) * unit(cr_.balance));
        if (sh > shock_ * static_cast<Scalar>(shock_ticks_) / static_cast<Scalar>(kShockTicks)) {
            shock_ = clamp(sh, Scalar(0), Scalar(1));
            shock_ticks_ = kShockTicks;
        }
    }
    stats_.last_grip = t.id;
    (wrap ? stats_.wraps : stats_.arm_tackles)++;
    // #184 item 117 (ball security, Locked 2026-12-08; marked for tuning): a second man on a held carrier may go for the
    // ball - half the time - kPunchOut x the fumble curve x (1 + his tackling - 0.75). The Tackling Bible refines who tries.
    if (!first_grip && !stats_.fumbled && rng01() < Scalar(0.5)) {
        ++stats_.punch_tries;
        if (rng01() < kPunchOut * fumble_curve(cr_.ball_security) * (Scalar(0.25) + unit(t.r.tackling))) fumble_now(t.id);
    }
    if (stats_.first_contact_x < -1e8) stats_.first_contact_x = c.pos.x;

    // The grab is the collision: the two bodies' velocities are pulled toward their shared
    // momentum (fully-ish on a wrap, partly on an arm tackle). The shock of it drains the
    // carrier's balance: arriving fast head-on is a big hit; catching him from behind isn't.
    {
        const Scalar mc = c.params.mass, mt = d.params.mass;
        const Vec2 v_common = (c.vel * mc + d.vel * mt) / (mc + mt);
        const Scalar k = wrap ? Scalar(0.45) + Scalar(0.3) * unit(t.r.hit_power) : Scalar(0.3);
        const Vec2 dv_c = (v_common - c.vel) * k;
        const Vec2 dv_t = (v_common - d.vel) * k;
        w_->apply_impulse(carrier_, dv_c * mc);
        w_->apply_impulse(t.id, dv_t * mt);
    }
    if (wrap && closing > Scalar(4)) {
        ++stats_.big_hits;
        const Scalar p_fumble = (Scalar(0.008) * fumble_curve(cr_.ball_security)) // #184 item 116 (was 0.003 + 0.02 x (1 - bs))
            * (closing / 6) * (Scalar(0.6) + Scalar(0.8) * unit(t.r.hit_power)) * (1 + 2 * kHitFumble * hw) // the hitter goes for the ball (#74)
            * (1 + 2 * kSeekFumble * (unit(cr_.seeks_contact) - Scalar(0.5))); // the carrier who fights for yards exposes it (#74)
        if (rng01() < p_fumble) {
            stats_.fumbled = true;
            stats_.fumble_by = t.id;
            // Whoever's closest scoops it up.
            Scalar best = 1e9;
            for (const Body& b : w_->bodies()) {
                if (b.id == carrier_ || b.is_down()) continue;
                const Scalar dd = length(b.pos - c.pos);
                if (dd < best) {
                    best = dd;
                    stats_.defense_recovered = b.side == Side::Defense;
                }
            }
            stats_.down_x = c.pos.x;
        }
    }
}

bool ContactSystem::dive(BodyId id)
{
    for (Tackler& t : tacklers_) {
        if (t.id != id) continue;
        const Body& d = w_->body(id);
        if (d.is_down() || t.link != kNoLink || t.blocked || over()) return false;
        // Part 4 (review 2, S6): the user's aim (the way he's going) plus the same aim error; flight decides it.
        if (t.flying || d.fly_ticks > 0) return false;
        ++stats_.dives;
        launch_dive(t, true);
        return false;
    }
    return false;
}

// A dive (the user's button or the AI's last chance; player capsules Part 4): he leaves his feet aimed (plus the aim
// error) and flies; if his hands reach the carrier in flight the tackle roll decides it (an ankle tackle at best), else he
// lands flat where the flight ends.
void ContactSystem::dive_at(Tackler& t) { launch_dive(t, false); }

namespace {
Vec2 rotate_by(Vec2 v, Scalar a) { return {v.x * cos(a) - v.y * sin(a), v.x * sin(a) + v.y * cos(a)}; }
} // namespace

void ContactSystem::launch_dive(Tackler& t, bool user)
{
    const Body& d = w_->body(t.id);
    const Body& c = w_->body(carrier_);
    const Scalar sp = max(Scalar(3), length(d.vel));
    Vec2 head = length_sq(d.vel) > Scalar(0.25) ? normalized_or(d.vel, d.facing) : d.facing;
    if (!user) {
        // At the carrier's spot when he'd get there, turned at most kDiveTurn from where he's going.
        const Scalar th = length(c.pos - d.pos) / sp;
        const Vec2 want = normalized_or(c.pos + c.vel * th - d.pos, head);
        const Scalar ang = atan2(cross(head, want), dot(head, want));
        head = rotate_by(head, clamp(ang, -kDiveTurn, kDiveTurn));
    }
    Scalar n = 0;
    for (int k = 0; k < 4; ++k) n += rng01();
    n = (n - 2) * Scalar(1.7320508);
    const Scalar sd = kDiveAim * clamp(1 + (Scalar(0.75) - unit(t.r.tackling)), Scalar(0.5), Scalar(1.6));
    head = rotate_by(head, n * sd);
    t.flying = true;
    t.launch_cvel = c.vel;
    w_->start_flight(t.id, head * sp, kDiveFlightTime);
}

// The carrier changed course since the launch: turned 20 degrees or more, or his speed changed by a third.
bool ContactSystem::carrier_cut(const Tackler& t) const
{
    const Vec2 v = w_->body(carrier_).vel;
    const Scalar s0 = length(t.launch_cvel), s1 = length(v);
    if (abs(s1 - s0) > max(Scalar(1), s0) / 3) return true;
    return s0 > Scalar(0.5) && s1 > Scalar(0.5) && dot(t.launch_cvel / s0, v / s1) < Scalar(0.94);
}

// The AI dive (rulebook 18, Rob 2026-12-05): see kDiveLast above.
bool ContactSystem::want_dive(Tackler& t, Scalar gap)
{
    const Body& c = w_->body(carrier_);
    const Body& d = w_->body(t.id);
    const Vec2 to_c = normalized_or(c.pos - d.pos, {1, 0});
    const Scalar gaining = dot(d.vel - c.vel, to_c); // m/s he closes on him
    const bool squarely_in_front = dot(forward(), -to_c) > Scalar(0.3);
    const bool at_goal = goal_x_ - c.pos.x < kDiveGoal && !squarely_in_front;
    // Getting away: running away from him (faster than kDiveAway m/s straight away) and he isn't gaining - a back
    // cutting across his face or running at him isn't a last chance.
    const bool away = length(c.vel) > kDiveFlight && dot(c.vel, to_c) > kDiveAway && gaining < kDiveGain;
    const bool last = away || at_goal;
    // Only the nearest free man: with a teammate closer (in front of him above all) it's that man's tackle.
    for (const Tackler& o : tacklers_) {
        if (&o == &t || o.link != kNoLink || o.blocked || o.cooldown > 0) continue;
        const Body& b = w_->body(o.id);
        if (b.is_down()) continue;
        const Scalar go = length(b.pos - c.pos) - (2 * kContactRadius);
        if (go < gap) return false;
    }
    const Scalar rec = unit(t.r.pursuit), agg = unit(t.r.aggression); // #184 item 43: reading the carrier is pursuit
    Tackler& m = t;
    if (last) {
        if (m.dive_rolled) return false;
        m.dive_rolled = true;
        return rng01() < clamp(kDiveLast + kDiveRec * (rec - Scalar(0.75)) + kDiveAgg * (agg - Scalar(0.5)), Scalar(0.05), Scalar(0.9));
    }
    if (m.early_rolled) return false;
    m.early_rolled = true;
    early_ = true;
    return rng01() < clamp(kDiveEarly + kDiveEarlyRec * max(Scalar(0), Scalar(0.75) - rec) + kDiveEarlyAgg * (agg - Scalar(0.5)), Scalar(0), Scalar(0.2));
}

void ContactSystem::delay(BodyId id, int ticks)
{
    for (Tackler& t : tacklers_)
        if (t.id == id) t.cooldown = std::max(t.cooldown, ticks);
}

void ContactSystem::weaken(BodyId id)
{
    for (Tackler& t : tacklers_)
        if (t.id == id) t.weakened = true;
}

bool ContactSystem::gripping(BodyId id) const
{
    for (const Tackler& t : tacklers_)
        if (t.id == id) return t.link != kNoLink;
    return false;
}

bool ContactSystem::recovering(BodyId id) const
{
    for (const Tackler& t : tacklers_)
        if (t.id == id) return t.cooldown > 0;
    return false;
}

void ContactSystem::set_blocked(BodyId id, bool blocked, Scalar hold, BodyId blocker)
{
    for (Tackler& t : tacklers_) {
        if (t.id != id) continue;
        t.blocked = blocked;
        t.hold = clamp(hold, 0, 1);
        t.blocker = blocker;
    }
}

void ContactSystem::after_step()
{
    const Body& c = w_->body(carrier_);
    // One entry a tick (fast mode: in a straight line from the last).
    for (int k = 1, st = w_->step_ticks(); k <= st; ++k) {
        const Vec2 last = seen_carrier(0);
        trail_[static_cast<std::size_t>(trail_pos_)] = k == st ? c.pos : last + (c.pos - last) * (Scalar(1) / static_cast<Scalar>(st - k + 1));
        trail_pos_ = (trail_pos_ + 1) % static_cast<int>(trail_.size());
    }
    if (over()) return;
    shock_ticks_ = std::max(0, shock_ticks_ - w_->step_ticks());
    // Forward progress (rulebook 18): the furthest he got while a defender had hold of him.
    if (!c.is_down() && wrapped_by() > 0) progress_x_ = max(progress_x_, c.pos.x);
    if (!c.is_down()) {
        last_vx_ = c.vel.x;
        // The pile now: his momentum (x trucking) and everyone holding him - head-on, driving into
        // him; from behind or the side, carried along.
        Scalar p = c.params.mass * max(Scalar(0), c.vel.x) * (1 + Scalar(1.2) * (unit(cr_.pile_r()) - Scalar(0.75))) /* #184 item 127 */;
        Scalar m = c.params.mass;
        live_n_ = live_front_ = 0;
        for (const Tackler& t : tacklers_) {
            if (t.link == kNoLink) continue;
            const Body& d = w_->body(t.id);
            p += d.params.mass * (d.vel.x < 0 ? d.vel.x * drive_of(t.r) : d.vel.x);
            m += d.params.mass;
            ++live_n_;
            if (!(d.pos.x < c.pos.x - Scalar(0.3) && d.vel.x > Scalar(0.5))) {
                ++live_front_;
                // In front of him he keeps driving his legs: square and hard more, at the ankles not at all.
                p -= d.params.mass * kLegDrive * max(Scalar(0), drive_of(t.r) - Scalar(0.7));
            }
        }
        // #184 item 126 (leg drive, Locked 2026-12-08; marked for tuning): held, he keeps pushing - his strength x leg drive
        // x his weight against each holder's strength x drive and weight (even at 75 against one 0.9-drive tackler).
        if (live_n_ > 0) {
            p += kPilePush * c.params.mass * unit(cr_.strength) * unit(cr_.pile_r()) / Scalar(0.5625);
            for (const Tackler& t : tacklers_)
                if (t.link != kNoLink) p -= kPilePush * w_->body(t.id).params.mass * unit(t.r.strength) / Scalar(0.75) * drive_of(t.r) / Scalar(0.9);
        }
        live_v_ = p / m;
    }

    // Grips torn free or released.
    for (const Event& e : w_->events()) {
        if (e.type != EventType::LinkBroken && e.type != EventType::LinkReleased) continue;
        for (Tackler& t : tacklers_) {
            if (t.link != e.link) continue;
            if (e.type == EventType::LinkBroken) {
                ++stats_.broken;
                t.cooldown = 30;
            }
            t.link = kNoLink;
        }
    }
    for (Tackler& t : tacklers_) {
        if (t.link != kNoLink && !w_->find_link(t.link)) t.link = kNoLink;
    }

    // An arm tackle doesn't drag on (Rob 2026-11-18; T): 0.5 s after the grip it's decided - he's
    // pulled down (tripped, hauled down: 0.72 + 0.3 x (tackling - break tackle), +0.2 with another
    // tackler on him) or he tears free. (T: held until physics or a pile settled it, a receiver
    // caught deep dragged an arm tackle from behind 10-15 yards: 11 yards after the catch on
    // throws of 20+, NFL ~3.5; at 0.55 he tore free 45% of the time and ran on to the next man.)
    // A wrap doesn't either (T): 0.6 s on, he's brought down with chance 0.75 + 0.3 x (tackling -
    // break tackle), +0.15 with another tackler on him, else rolled again every 0.4 s - a strong back
    // can still carry a tackler a few yards. (T: one wrap from behind on a deep receiver at speed
    // ran 8.9 yards after the first attempt, short catches and runs 2.5.)
    for (Tackler& t : tacklers_) {
        if (t.link == kNoLink || t.arm) continue;
        if ((t.arm_ticks += w_->step_ticks()) < kTicksPerSecond * 6 / 10) continue;
        t.arm_ticks = kTicksPerSecond * 2 / 10; // the next roll 0.4 s later
        int others = 0;
        for (const Tackler& o : tacklers_) others += &o != &t && o.link != kNoLink;
        if (rng01() < tear_free(t, others, false)) { // #184 item 123: out of a wrap (today never)
            w_->remove_link(t.link);
            t.link = kNoLink;
            t.cooldown = 30;
            ++stats_.broken;
            ++stats_.tear_free;
            continue;
        }
        // Balance (Rob 2026-11-18): -0.35 x (balance - 0.75) - he keeps his feet and keeps driving.
        // #184 item 19: staying up while held is balance's alone (break tackle owns tearing free); its weight is the two
        // terms' sum (0.3 + 0.35), so the roll's spread holds. Marked for tuning.
        const Scalar p_down = clamp(Scalar(0.75) + kTacklerWeight * Scalar(0.3) * (unit(t.r.tackling) - Scalar(0.75))
                                        + (others > 0 ? Scalar(0.15) : Scalar(0)) - kCarrierSoft * Scalar(0.65) * (unit(cr_.balance) - Scalar(0.75)),
                                    Scalar(0.3), Scalar(0.97));
        if (rng01() < p_down) w_->knock_down(carrier_);
    }
    for (Tackler& t : tacklers_) {
        if (t.link == kNoLink || !t.arm) {
            if (t.link == kNoLink) t.arm_ticks = 0;
            continue;
        }
        if ((t.arm_ticks += w_->step_ticks()) < kTicksPerSecond / 2) continue;
        t.arm_ticks = 0;
        int others = 0;
        for (const Tackler& o : tacklers_) others += &o != &t && o.link != kNoLink;
        const Scalar p_down = clamp(Scalar(0.72) + kTacklerWeight * Scalar(0.3) * (unit(t.r.tackling) - Scalar(0.75))
                                        + (others > 0 ? Scalar(0.2) : Scalar(0)) - kCarrierSoft * Scalar(0.6) * (unit(cr_.balance) - Scalar(0.75)) // #184 item 19
                                        - (t.ankle ? kAnkleTrip : Scalar(0)),
                                    Scalar(0.15), Scalar(0.9));
        // #184 item 122: a tear-free roll first (break tackle), else balance's knock-down roll; neither, still held - rolled
        // again 0.5 s on.
        if (rng01() < tear_free(t, others, true)) {
            w_->remove_link(t.link);
            t.link = kNoLink;
            t.cooldown = 30;
            ++stats_.broken;
            ++stats_.tear_free;
        } else if (rng01() < p_down) {
            w_->knock_down(carrier_);
        }
    }

    // Spin out of arm tackles: one roll per tackler per spin, elusiveness against tackling.
    if (move_active() && move_ == CarrierMove::Spin) {
        for (Tackler& t : tacklers_) {
            if (t.link == kNoLink || !t.arm || t.spin_checked) continue;
            t.spin_checked = true;
            const Scalar p_free = clamp(Scalar(0.3) + kCarrierSoft * Scalar(0.5) * (unit(cr_.spin_r()) - Scalar(0.75)) - kTacklerWeight * Scalar(0.5) * (unit(t.r.tackling) - Scalar(0.75)),
                                        Scalar(0.05), Scalar(0.8));
            if (rng01() < p_free) {
                w_->remove_link(t.link);
                t.link = kNoLink;
                t.cooldown = 30;
                ++stats_.broken;
            }
        }
    } else {
        for (Tackler& t : tacklers_) t.spin_checked = false;
    }

    // Stiff-arm shoves away whoever's in front, inside arm's reach.
    if (move_active() && move_ == CarrierMove::StiffArm) {
        for (const Tackler& t : tacklers_) {
            const Body& d = w_->body(t.id);
            const Vec2 to_t = d.pos - c.pos;
            // #184 items 130-132: reach 1.6 m + his arm over his group's average; up to level with him; the shove 1,575 N x
            // strength x the stiff-arm factor (a 75 / 75 carrier: today's 1,575 N).
            if (!d.is_down() && length(to_t) < Scalar(1.6) + c.params.arm_extra && dot(normalized_or(to_t, {}), forward()) >= 0) {
                const Scalar sa = max(Scalar(0.2), 1 + kStiffArm * (unit(cr_.stiff_r()) - Scalar(0.75)));
                w_->apply_force(t.id, normalized_or(to_t, {1, 0}) * (Scalar(1575) * (1 + (unit(cr_.strength) - Scalar(0.75))) * sa));
            }
        }
    }

    // Dives in flight (Part 4): his hands reach as far as a tackle attempt (item 9: the reach plus his arm over the
    // average); reaching the carrier, the tackle roll (an ankle tackle at best). Landed without, he's down where he is.
    for (Tackler& t : tacklers_) {
        if (!t.flying) continue;
        const Body& d = w_->body(t.id);
        const bool cut = carrier_cut(t);
        if (d.fly_ticks == 0) { // landed (or held on)
            t.flying = false;
            if (t.link == kNoLink && cut) ++stats_.dive_cut;
            continue;
        }
        if (c.is_down() || t.link != kNoLink || t.cooldown > 0) continue;
        if (length(d.pos - c.pos) - 2 * kContactRadius > kAttemptMargin + d.params.arm_extra) continue;
        diving_ = true;
        ++stats_.dive_attempts;
        attempt(t);
        diving_ = false;
        if (cut) ++stats_.dive_cut;
        if (t.link != kNoLink) {
            ++stats_.dive_hits;
            if (cut) ++stats_.dive_cut_hits;
            w_->end_flight(t.id);
            t.flying = false;
        } else {
            t.cooldown = 120; // missed: he flies on and lands
        }
        if (stats_.fumbled) return;
    }

    // New attempts (not on a man on the ground: a touch is enough there, below).
    for (Tackler& t : tacklers_) {
        if (c.is_down()) break;
        const Body& d = w_->body(t.id);
        if (t.flying || d.fly_ticks > 0) continue;
        if (d.is_down() || t.cooldown > 0 || t.link != kNoLink) continue;
        const Scalar gap = length(d.pos - c.pos) - (2 * kContactRadius);
        if (t.blocked) {
            // Still in a block: one chance per pass to reach out an arm as he goes by.
            if (gap > kBlockReach + Scalar(0.8)) t.reach_rolled = false;
            if (gap > kBlockReach || t.reach_rolled) continue;
            t.reach_rolled = true;
            bool free_side = true;
            if (t.blocker != kNoBody) {
                const Vec2 to_b = w_->body(t.blocker).pos - d.pos;
                free_side = dot(normalized_or(c.pos - d.pos, {1, 0}), normalized_or(to_b, {1, 0})) < 0;
            }
            const Scalar p_reach = clamp(Scalar(0.1) + Scalar(0.35) * (1 - t.hold) + Scalar(0.3) * (unit(t.r.tackling) - Scalar(0.5))
                                             + (free_side ? Scalar(0.2) : Scalar(0)),
                                         Scalar(0.02), Scalar(0.75));
            if (rng01() < p_reach) attempt(t, true);
        } else {
            t.reach_rolled = false;
            if (gap > 6) t.chance_rolled = false; // well away: his next approach is a new juke chance
            if (gap <= kAttemptMargin + d.params.arm_extra) attempt(t); // #184 item 9: his arm over the average
            else if (!t.human && gap <= kDiveReach) {
                early_ = false;
                if (want_dive(t, gap)) {
                    ++stats_.dives;
                    if (early_) ++stats_.early_dives;
                    dive_at(t); // (hits counted in flight)
                }
            } else if (gap > kDiveReach + 1) {
                t.dive_rolled = t.early_rolled = false; // out of range: the next approach is a new one
            }
        }
        if (stats_.fumbled) return;
    }

    // Forward progress: wrapped up and stopped in a pile for half a second, he's down.
    if (wrapped_by() > 0 && length(c.vel) < 1) {
        if ((stall_ticks_ += w_->step_ticks()) >= kTicksPerSecond * 3 / 4) {
            stalled_ = true;
            w_->knock_down(carrier_);
        }
    } else {
        stall_ticks_ = 0;
    }

    // The dive: lay out and land.
    if (dive_ticks_ > 0 && (dive_ticks_ = std::max(0, dive_ticks_ - w_->step_ticks())) == 0) w_->knock_down(carrier_);

    // Down by contact (rulebook 7): on the ground he's down only if a defender put him there - one has hold of him, had
    // in the last half second, or is touching him as he lands. Untouched (a dive in the open, tripping over his own
    // blocker) he's down where a defender touches him on the ground; up first, he plays on.
    since_touch_ = wrapped_by() > 0 ? 0 : std::min(since_touch_ + w_->step_ticks(), 1 << 20);
    if (!c.is_down()) {
        grounded_ = false;
    } else if (!grounded_ && !stalled_ && since_touch_ > kTouchMemory && touching(kTouchFalling) == kNoBody
               && !(c.tripped_over != kNoBody && w_->body(c.tripped_over).side != c.side)) { // (Part 3: tripped over a defender and down: his touch)
        grounded_ = true;
    }
    BodyId toucher = kNoBody;
    if (grounded_ && c.is_down()) {
        toucher = touching(kTouchGrounded);
        if (toucher == kNoBody) return;
        grounded_ = false;
    }

    if (c.is_down()) {
        down_ = true;
        // Where he went down (player capsules, Part 2: his body slides on, the ball doesn't); down later by a touch
        // on the ground, where he is then.
        stats_.down_x = toucher != kNoBody ? c.pos.x : c.fell_at.x;
        if (toucher != kNoBody) stats_.tackle_by = toucher;
        // Who made the tackle (per-player stats): the first two still on him, else the last to grab him.
        for (const Tackler& t : tacklers_) {
            if (t.link == kNoLink) continue;
            if (stats_.tackle_by == kNoBody) stats_.tackle_by = t.id;
            else if (stats_.assist_by == kNoBody) stats_.assist_by = t.id;
        }
        if (stats_.tackle_by == kNoBody) stats_.tackle_by = stats_.last_grip;
        finish_fall();
    }
}

BodyId ContactSystem::touching(Scalar reach) const
{
    const Body& c = w_->body(carrier_);
    for (const Tackler& t : tacklers_) {
        const Body& d = w_->body(t.id);
        // Any part of him (a carrier lying flat is his whole length: player capsules, Part 2), at the one contact size.
        Vec2 on_d, on_c;
        const Scalar dd = sqrt(closest_points(d.pos, d.pos, c.shadow_a(), c.shadow_b(), on_d, on_c));
        if (dd - (2 * kContactRadius) <= reach) return t.id;
    }
    return kNoBody;
}

// Falling forward (Rob 2026-11-18, the pile at the down 2026-11-19; T): the ball goes down ahead of
// his hips by 0.3 m plus 0.75 m per m/s the pile is still moving downfield the tick he goes down -
// the momentum of him and everyone holding him over their weight - times (1 - 0.6 x how well the
// grips stop him) and (0.75 + 0.45 x balance); a gang tackle (two or more on him, one not behind
// him) leaves a quarter of that; at most 2 m. Stopped in a pile (forward progress), or no
// grip at all (a dive, a shove down), only the 0.3. Reach for it: if that leaves the ball within a
// yard of the line to gain or the goal line, he stretches for it with chance 0.8 x the tendency -
// up to 0.5 m more, and the ball comes out with chance 0.004 + 0.016 x (1 - ball security).
void ContactSystem::finish_fall()
{
    const Body& c = w_->body(carrier_);
    const Scalar at_x = stats_.down_x; // where he went down (Part 2), not where his body slid
    Scalar fall = Scalar(0.3);
    stats_.pile = live_n_;
    if (!stalled_ && pile_m_ > 0) {
        // Still held: the pile as it was the tick he went down. Nobody holding him (a big hit
        // knocked him down, a grip just tore): the collision as it was when they grabbed him.
        const Scalar v = max(Scalar(0), live_n_ > 0 ? live_v_ : pile_p_ / pile_m_);
        Scalar f = kFallPerSpeed * v * (1 - Scalar(0.6) * grip_stop_) * (Scalar(0.6) + Scalar(0.6) * unit(cr_.balance));
        // A gang tackle: two or more on him, one of them in front - his forward progress is stopped.
        if (live_n_ >= 2 && live_front_ >= 1) f *= kGangFall;
        fall += f;
    }
    if (last_vx_ < Scalar(-0.5)) fall = 0; // going backward: the ball is at his hips
    fall = min(fall, Scalar(2));
    // Driven back while held: the ball goes where his forward progress was stopped (NFL rule; rulebook 18).
    if (progress_x_ > at_x + fall) {
        stats_.driven_back = progress_x_ - (at_x + fall);
        fall = progress_x_ - at_x;
    }
    const Scalar target = min(line_x_, goal_x_);
    const Scalar short_by = target - (at_x + fall);
    if (short_by > 0 && short_by < kMetresPerYard && rng01() < Scalar(0.8) * unit(cr_.reach_for_it)) {
        stats_.reached = true;
        fall += min(Scalar(0.5) + c.params.arm_extra, short_by + Scalar(0.05)); // player capsules Part 7: the stretch, by his arm over the average
        if (rng01() < Scalar(0.008) * fumble_curve(cr_.ball_security)) { // #184 item 116 (was 0.004 + 0.016 x (1 - bs))
            stats_.fumbled = true;
            Scalar best = 1e9;
            for (const Body& b : w_->bodies()) {
                if (b.id == carrier_) continue;
                const Scalar dd = length(b.pos - c.pos);
                if (dd < best) {
                    best = dd;
                    stats_.defense_recovered = b.side == Side::Defense;
                }
            }
        }
    }
    stats_.fall = fall;
}

void ContactSystem::hash_into(Hasher& h) const
{
    h.add_u16(carrier_);
    for (const Tackler& t : tacklers_) {
        h.add_u16(t.id);
        h.add_u8(t.breaks_down ? 1 : 0);
        h.add_u32(static_cast<std::uint32_t>(t.cooldown));
        h.add_u32(t.link);
        h.add_u8(static_cast<std::uint8_t>((t.arm ? 1 : 0) | (t.ankle ? 2 : 0)));
        h.add_u8(t.spin_checked ? 1 : 0);
        h.add_u8(t.blocked ? 1 : 0);
        h.add_u8(t.reach_rolled ? 1 : 0);
        h.add_u8(static_cast<std::uint8_t>((t.goes_low ? 1 : 0) | (t.human ? 2 : 0) | (t.dive_rolled ? 4 : 0) | (t.early_rolled ? 8 : 0) | (t.chance_rolled ? 16 : 0)));
        h.add_u32(static_cast<std::uint32_t>(t.arm_ticks));
        h.add_u32(static_cast<std::uint32_t>(t.hit_ticks));
        h.add(t.hit_dir);
    }
    h.add_u8(static_cast<std::uint8_t>(move_));
    for (int v : {move_tick_, move_side_, move_cooldown_, dive_ticks_, stall_ticks_, secure_ticks_, trail_pos_}) h.add_u32(static_cast<std::uint32_t>(v));
    h.add_u8(first_input_ ? 1 : 0);
    h.add_u8(juke_right_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(juke_r_));
    h.add_u16(prev_buttons_);
    for (Vec2 p : trail_) h.add(p);
    h.add_u8(down_ ? 1 : 0);
    h.add_u8(grounded_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(since_touch_));
    h.add_u32(static_cast<std::uint32_t>(stats_.attempts));
    h.add_u32(static_cast<std::uint32_t>(stats_.misses));
    h.add_u8(juker_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(stats_.broken));
    h.add_u8(stats_.fumbled ? 1 : 0);
    h.add(pile_p_);
    h.add(shock_);
    h.add_u32(static_cast<std::uint32_t>(shock_ticks_));
    h.add(progress_x_);
    h.add(pile_m_);
    h.add(live_v_);
    h.add_u32(static_cast<std::uint32_t>(live_n_ * 16 + live_front_));
    h.add(grip_stop_);
    h.add(last_vx_);
    h.add(stats_.fall);
    h.add_u8(stalled_ ? 1 : 0);
}

} // namespace fsim
