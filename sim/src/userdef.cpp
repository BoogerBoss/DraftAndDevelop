// User defence (rulebook 38): a human drives one defender. The stick takes him over from his job;
// B switches to the defender nearest the ball; X dives; with the ball in the air Y goes for the
// pick, X swats it and A hits the receiver (#112). Everything is decided by the same rolls the AI defenders get, with the user's
// timing as one more factor.
#include <algorithm>
#include <cmath>

#include "footballsim/contact.h"
#include "footballsim/passplay.h"

namespace fsim {

namespace {
constexpr Scalar kTakeStick = Scalar(0.25); // stick past this takes him over
// The ball buttons (rulebook 38): a press counts for kUserBallWindow ticks (0.5 s); timed, Y (the pick)
// x kUserPickInt on the interception and x kUserPickPbu on the breakup, X (the swat) no pick and
// x kUserSwatPbu on the breakup, A (the hit, #112) no pick and x kUserHitPbu on the knock-loose, which reads his
// hit power where the swat reads breakups (the AI's hit at the catch). Pressed earlier than that he went up too soon: no pick, breakup x
// kUserEarlyPbu. Never pressed, he plays it as the AI would (x kUserNoPress).
constexpr int kUserBallWindow = 30;
constexpr Scalar kUserPickInt = Scalar(1.8);
constexpr Scalar kUserPickPbu = Scalar(0.5);
constexpr Scalar kUserSwatPbu = Scalar(1.6);
constexpr Scalar kUserEarlyPbu = Scalar(0.5);
constexpr Scalar kUserNoPress = Scalar(1.0);
constexpr Scalar kUserHitPbu = Scalar(1.6);
// A hit that didn't knock it loose (#112): within kUserHitReach m of the receiver as the ball got there he stays on his
// feet and gathers at half pace for kUserHitWhiff ticks (a whiffed tackle's); further out, up to a dive's reach (kDiveReach
// m beyond touching), he lunged at him and is on the ground; further still the press did nothing.
constexpr Scalar kUserHitReach = Scalar(2.0);
constexpr int kUserHitWhiff = 30;
// A dive at the QB in his drop: from `gap` m beyond touching he brings him down with chance
// 1 - kDiveQbFall x gap, between kDiveQbMin and kDiveQbMax; otherwise he's on the ground.
constexpr Scalar kDiveQbFall = Scalar(0.3);
constexpr Scalar kDiveQbMin = Scalar(0.3);
constexpr Scalar kDiveQbMax = Scalar(0.95);
} // namespace

void PassPlay::control_defender(BodyId id, Scalar takeover)
{
    const bool ok = id < w_.bodies().size() && w_.body(id).side == Side::Defense;
    user_def_ = ok ? id : kNoBody;
    takeover_ticks_ = static_cast<int>(std::lround(max(Scalar(0), takeover) * kTicksPerSecond));
    user_live_ = false;
    user_wait_until_ = 0;
}

std::vector<BodyId> PassPlay::defence_bodies() const
{
    std::vector<BodyId> out(defenders_.begin(), defenders_.end());
    if (setup_.full_line) out.insert(out.end(), dl_.begin(), dl_.end());
    std::stable_sort(out.begin(), out.end(), [&](BodyId a, BodyId b) {
        const Scalar ya = w_.body(a).pos.y, yb = w_.body(b).pos.y;
        return ya != yb ? ya < yb : a < b;
    });
    return out;
}

BodyId PassPlay::next_defender(BodyId from, int step) const
{
    const std::vector<BodyId> all = defence_bodies();
    if (all.empty()) return from;
    const auto it = std::find(all.begin(), all.end(), from);
    if (it == all.end()) return all.front();
    const int n = static_cast<int>(all.size());
    const int at = static_cast<int>(it - all.begin());
    return all[std::size_t(((at + step) % n + n) % n)];
}

BodyId PassPlay::defender_toward(BodyId from, Vec2 dir) const
{
    if (from >= w_.bodies().size()) return from;
    const Vec2 d = normalized_or(dir, {});
    if (length(d) < Scalar(0.5)) return from;
    const Vec2 at = w_.body(from).pos;
    BodyId best = from;
    Scalar best_score = 1e9;
    for (BodyId id : defence_bodies()) {
        if (id == from) continue;
        const Vec2 v = w_.body(id).pos - at;
        const Scalar dist = length(v);
        if (dist < Scalar(0.1)) continue;
        const Scalar c = dot(v / dist, d);
        if (c < Scalar(0.4)) continue; // not that way
        const Scalar score = dist * (2 - c);
        if (score < best_score) {
            best_score = score;
            best = id;
        }
    }
    return best;
}

BodyId PassPlay::default_user_defender() const
{
    // The middle linebacker: the back-seven defender nearest 4.5 yd deep in the middle.
    BodyId best = kNoBody;
    Scalar best_score = 1e9;
    for (BodyId id : defenders_) {
        const Vec2 p = w_.body(id).pos;
        const Scalar score = abs(p.y) + abs(p.x - yards(4.5));
        if (score < best_score) {
            best_score = score;
            best = id;
        }
    }
    return best;
}

BodyId PassPlay::nearest_to_ball(BodyId except) const
{
    Vec2 spot{ball_.pos.x, ball_.pos.y};
    if (phase_ == PlayPhase::BallInAir) spot = {ball_target_.x, ball_target_.y};
    else if (ball_.holder != kNoBody) spot = w_.body(ball_.holder).pos;
    BodyId best = except;
    Scalar best_d = 1e9;
    for (BodyId id : defence_bodies()) {
        const Body& b = w_.body(id);
        if (id == except || b.is_down()) continue;
        const Scalar dd = length(b.pos - spot);
        if (dd < best_d) {
            best_d = dd;
            best = id;
        }
    }
    return best;
}

void PassPlay::user_defence(const Input& in, std::vector<BodyInput>& frame)
{
    const int tick = static_cast<int>(w_.tick());
    // A button already held on his first tick (the snap) isn't a press.
    const std::uint16_t pressed = user_seen_ ? static_cast<std::uint16_t>(in.buttons & ~user_prev_buttons_) : std::uint16_t(0);
    user_seen_ = true;
    user_prev_buttons_ = in.buttons;

    if (pressed & kButtonSecondary) {
        const BodyId to = nearest_to_ball(user_def_);
        if (to != user_def_) {
            user_def_ = to;
            user_live_ = false;
            user_wait_until_ = tick + takeover_ticks_;
        }
    }
    if (tick < user_wait_until_) return; // finding him: he's still on autopilot

    const std::uint16_t acts = static_cast<std::uint16_t>(pressed & (kButtonPrimary | kButtonTertiary | kButtonFourth));
    if (!user_live_ && (length(in.move()) > kTakeStick || acts)) user_live_ = true;
    if (!user_live_) return;

    const bool in_air = phase_ == PlayPhase::BallInAir;
    if (in_air && (pressed & (kButtonPrimary | kButtonTertiary | kButtonFourth))) {
        user_ball_tick_ = tick;
        user_ball_kind_ = (pressed & kButtonFourth) ? 1 : (pressed & kButtonTertiary) ? 2 : 3;
    }
    if (!in_air && (pressed & kButtonTertiary)) user_dive(); // (with the ball in the air X is the swat)
    if (contact_) contact_->set_human(user_def_); // he dives with the button only (rulebook 18: the AI dive skips him)
    const Body& b = w_.body(user_def_);
    // On the ground, or holding on to the carrier: the tackle plays out as the sim has it.
    if (b.is_down() || (contact_ && contact_->gripping(user_def_))) return;
    // Gathering himself after a whiff or being shed: half pace (the AI's).
    const Scalar pace = contact_ && contact_->recovering(user_def_) ? Scalar(0.5) : Scalar(1);
    frame.push_back({user_def_, Input::from_stick(in.move() * pace, static_cast<std::uint16_t>(in.buttons & kButtonSprint))});
}

void PassPlay::user_dive()
{
    if (contact_) {
        if (!contact_->over()) contact_->dive(user_def_);
        return;
    }
    const Body& d = w_.body(user_def_);
    if (d.is_down()) return;
    if (phase_ == PlayPhase::Dropback && !is_run() && setup_.full_line && !held_by_blocker(user_def_)) {
        const Body& q = w_.body(qb_);
        const Scalar gap = length(d.pos - q.pos) - (d.params.radius + q.params.radius);
        if (gap <= kDiveReach) {
            if (rng01() < clamp(1 - kDiveQbFall * max(Scalar(0), gap), kDiveQbMin, kDiveQbMax)) {
                sack_by(user_def_);
                return;
            }
        }
    }
    w_.knock_down(user_def_); // laid out at nothing, or missed him
}

void PassPlay::user_ball(BodyId id, Scalar& f_int, Scalar& f_pbu) const
{
    f_int = 1;
    f_pbu = 1;
    if (id != user_def_ || !user_live_) return;
    if (user_ball_tick_ < 0) {
        f_int = f_pbu = kUserNoPress;
        return;
    }
    if (static_cast<int>(w_.tick()) - user_ball_tick_ > kUserBallWindow) {
        f_int = 0;
        f_pbu = kUserEarlyPbu;
        return;
    }
    if (user_ball_kind_ == 3) { // going for the man, not the ball: no play on it as it passes him (user_hit at the catch)
        f_int = f_pbu = 0;
        return;
    }
    if (user_ball_kind_ == 1) {
        f_int = kUserPickInt;
        f_pbu = kUserPickPbu;
    } else {
        f_int = 0;
        f_pbu = kUserSwatPbu;
    }
}

Scalar PassPlay::user_hit(BodyId id) const
{
    if (id != user_def_ || !user_live_ || user_ball_kind_ != 3 || user_ball_tick_ < 0) return 0;
    return static_cast<int>(w_.tick()) - user_ball_tick_ > kUserBallWindow ? kUserEarlyPbu : kUserHitPbu;
}

void PassPlay::user_hit_after(BodyId receiver)
{
    if (user_def_ == kNoBody || !user_live_ || user_ball_kind_ != 3 || user_ball_tick_ < 0) return;
    user_ball_kind_ = 0; // spent
    const Body& d = w_.body(user_def_);
    if (d.is_down()) return;
    const Body& r = w_.body(receiver);
    const Scalar dist = length(d.pos - r.pos);
    if (dist < kUserHitReach) {
        if (contact_) contact_->hold_off(user_def_, kUserHitWhiff);
        report_.user_hit_missed = 1;
    } else if (dist - (d.params.radius + r.params.radius) <= kDiveReach) {
        w_.knock_down(user_def_);
        report_.user_hit_missed = 2;
    }
}

} // namespace fsim
