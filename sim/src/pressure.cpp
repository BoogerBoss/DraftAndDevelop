// Phase A6 (docs/research/football-philosophy/13-deep-pa-protection-pressure.md 5, 7, 8): the
// pre-snap hot and sight routes, the Tex stunt with the line's pass-off, and the Mike creeper.
//
//  Hot:     the count (protect.cpp) leaves a rusher unaccounted and the QB knew the side: once that
//           side's blitzer is through the line unblocked, he throws the sight receiver. A receiver
//           whose key blitzes converts to his sight route (a quick slant, 30 deg off the line to about 4 yd).
//  Tex:     the defensive tackle crashes out into the offensive tackle, the end jabs upfield, then
//           loops inside behind him; when the end crosses between the two blockers they roll to
//           pass him off - clean (they exchange), late, or free (nobody has him).
//  Creeper: Cover 3 with the Mike through the B gap and the end on his side dropping into the
//           hook / curl window: four rushers, seven in coverage, a dropper in the hot window.

#include "footballsim/passplay.h"

#include <algorithm>
#include <cmath>

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}

void set_input(std::vector<BodyInput>& frame, BodyId id, Input in)
{
    bool found = false;
    for (BodyInput& bi : frame) {
        if (bi.id == id) {
            bi.input = in;
            found = true;
        }
    }
    if (!found) frame.push_back({id, in});
}

} // namespace

void PassPlay::setup_pressure()
{
    // The Tex stunt: on the side away from the back with chance 1.3 / 2.3 (13 7.3: the likely man
    // side). The looper waits 0.40 - 0.15 x get-off (speed stands in) before he loops.
    if (setup_.stunt && !setup_.creeper) {
        const Scalar away = w_.body(receivers_[4]).pos.y >= 0 ? Scalar(-1) : Scalar(1);
        stunt_side_ = static_cast<int>(w_.rng().next_unit() < Scalar(1.3) / Scalar(2.3) ? away : -away);
        // A full slide's backside end is the back's: a game there plays on the slide side instead
        // (not built: a stunt against the back).
        if (full_slide() && back_pair_ >= 0 && stunt_side_ == -slide_) stunt_side_ = slide_;
        // stunt_dt_ is the penetrator, stunt_de_ the looper: Tex the tackle penetrates and the end
        // loops; E-T the other way round.
        const int tackle = stunt_side_ > 0 ? 1 : 2, end = stunt_side_ > 0 ? 0 : 3;
        const bool et = setup_.stunt_kind == StuntKind::ET;
        stunt_dt_ = et ? end : tackle;
        stunt_de_ = et ? tackle : end;
        // A twist: the stunt side's tackle crashes across, the other tackle loops.
        if (setup_.stunt_kind == StuntKind::Twist) stunt_de_ = stunt_side_ > 0 ? 2 : 1;
        // E-T: the end rushes as an inside man - straight through the tackle's inside shoulder, the
        // hand fight deciding it (T: steered inside with the tackle's hands on him he went through
        // the B gap untouched - 11.7% sacks against Tex's 6.6%; steered only until hands locked, as
        // an edge rusher he arced back outside and never got inside).
        if (et) {
            const std::size_t ke = std::size_t(end);
            const int bo = pair_ol_[ke];
            pairs_[ke] = std::make_unique<RushPair>(w_, ol_[std::size_t(bo)], dl_[ke], setup_.line[std::size_t(bo)], setup_.rush[ke], RushStyle::Power,
                                                    Vec2{0, -static_cast<Scalar>(stunt_side_)}, false);
        }
        stunt_loop_t_ = Scalar(0.40) - Scalar(0.15) * unit(setup_.rush[std::size_t(stunt_de_)].speed);
        report_.stunt = true;
    }
    // The creeper's dropping end (the Mike's side): no hands with the tackle; he sells a rush step,
    // then drops to the hook / curl window (7 yd deep, 5 yd out).
    auto drop = [&](int k, const Role& r) {
        drop_[std::size_t(k)] = true;
        drop_role_[std::size_t(k)] = r;
        pairs_[std::size_t(k)]->set_inactive();
        // A full slide's back had him: he's free - his check, then his route.
        if (k == back_pair_) {
            back_pair_ = -1;
            back_blocking_ = false;
        }
    };
    if (setup_.creeper && (setup_.coverage == Coverage::Cover3 || setup_.coverage == Coverage::Cover3Match)) {
        // The hook / curl window: 7 yd deep, 5 out (between 1 and 10 out, carrying to 9).
        Role r;
        r.job = Job::Hook;
        r.side = lean_;
        r.landmark = Vec2{yards(7), lean_ * yards(5)};
        r.y_min = min(lean_ * yards(1), lean_ * yards(10));
        r.y_max = max(lean_ * yards(1), lean_ * yards(10));
        r.carry = yards(9);
        drop(lean_ > 0 ? 0 : 3, r);
        report_.creeper = true;
        report_.rushers = 4; // three linemen and the Mike
    }
    // The zone exchange (coverage.cpp chose who): the edge takes the blitzer's zone (the blitzer
    // was counted; the edge isn't rushing).
    if (exchange_dl_ >= 0) {
        drop(exchange_dl_, exchange_role_);
        --report_.rushers;
    }
}

// Inputs that override the pairs' (after line_inputs): the stunt's paths, the dropper, a man
// blocker whose man dropped.
void PassPlay::pressure_inputs(std::vector<BodyInput>& frame)
{
    const Scalar t = w_.time();
    const Vec2 qb = w_.body(qb_).pos;
    if (stunt_side_ != 0) {
        const Scalar s = static_cast<Scalar>(stunt_side_);
        const BodyId dt = dl_[std::size_t(stunt_dt_)], de = dl_[std::size_t(stunt_de_)];
        const bool et = setup_.stunt_kind == StuntKind::ET;
        // The penetrator: Tex, the tackle into the offensive tackle's inside shoulder; E-T, the end
        // into the B gap at the guard's outside shoulder - at the line until the loop, occupying the
        // guard and the tackle.
        if (!stunt_looped_ && !w_.link_between(pairs_[std::size_t(stunt_dt_)]->blocker(), dt)) {
            const Body& b = w_.body(dt);
            // (T: the research then sends him upfield-outside to (-1.5, 3.6); here that handed him a
            // free lane behind the tackle, so he stays on the tackle's inside shoulder at the line.)
            const bool twist = setup_.stunt_kind == StuntKind::Twist;
            // A twist: across the centre to the far A gap.
            const Vec2 aim = twist ? Vec2{0, -s * yards(0.8)} : Vec2{0, s * yards(et ? 1.9 : 2.7)};
            set_input(frame, dt, Input::from_stick(steer_to(b.pos, aim, Scalar(0.3)), kButtonSprint));
        }
        // The looper: two jab steps upfield; on a failed pass-off, flat inside behind the penetrator
        // through the B gap, then at the QB - until a blocker has him again.
        const bool looper_held = w_.link_between(pairs_[std::size_t(stunt_de_)]->blocker(), de) != kNoLink;
        if (!looper_held && (!stunt_looped_ || looper_free_)) {
            const Body& b = w_.body(de);
            Vec2 aim;
            if (setup_.stunt_kind == StuntKind::Twist) {
                // The looper: a jab at his guard, then flat behind the crashing tackle to the near A
                // gap on the stunt side (a yard into the backfield), then at the QB.
                if (t < stunt_loop_t_) aim = Vec2{yards(0.3), dl_start_y_[std::size_t(stunt_de_)]};
                else if (!stunt_turned_ && b.pos.y * s < yards(0.6)) aim = Vec2{-yards(1.0), s * yards(1.0)};
                else {
                    stunt_turned_ = true;
                    aim = qb;
                }
            } else if (et) {
                // E-T: the tackle jabs at the guard, then loops outside behind the crashing end (a yard
                // and a bit into the backfield, round the pile) and turns up at the QB once he's
                // half a metre outside him. (T: looping at 0.3 yd he ran into the pile; looping on to
                // 4 yd took him 1.5 s.)
                const Scalar end_y = w_.body(dt).pos.y * s;
                if (t < stunt_loop_t_) aim = Vec2{yards(0.3), s * yards(1.0)};
                else if (!stunt_turned_ && b.pos.y * s < end_y + Scalar(0.5)) aim = Vec2{-yards(1.3), s * (end_y + Scalar(1.2))};
                else {
                    stunt_turned_ = true;
                    aim = qb;
                }
            } else if (t < stunt_loop_t_) aim = Vec2{yards(0.3), s * yards(4.1)};
            else if (b.pos.y * s > yards(2.2) + Scalar(0.3)) aim = Vec2{-yards(0.3), s * yards(2.2)};
            else aim = qb;
            set_input(frame, de, Input::from_stick(steer_to(b.pos, aim, Scalar(0.3)), kButtonSprint));
        }
    }
    for (int k = 0; k < 4; ++k) {
        if (!dropping(k)) continue;
        // A rusher in coverage (Rob 2026-11-20): a sell step (0.2 s, to the line; a stand-up outside
        // linebacker opens straight away), then to his zone's landmark at 85% speed. There - or from
        // 1 s - he plays the zone: the receiver nearest his landmark inside his band (2 yd either side)
        // and short of his carry depth, he walls him - a yard on the QB's side of him - else he sits on
        // the landmark. He can't carry deeper than his carry (a lineman's drop).
        const Role& rl = drop_role_[std::size_t(k)];
        const BodyId id = dl_[std::size_t(k)];
        const Body& b = w_.body(id);
        const bool standup = abs(dl_start_y_[std::size_t(k)]) >= Scalar(4.6) && setup_.front == Front::Odd;
        Vec2 aim = rl.landmark;
        Scalar speed = Scalar(0.85);
        if (t < Scalar(0.2) && !standup) {
            aim = Vec2{Scalar(0.3), b.pos.y};
            speed = 1;
        } else if (length(b.pos - rl.landmark) < yards(2.5) || t >= Scalar(1.0)) {
            Scalar best = yards(7);
            const Scalar deep = max(rl.carry, rl.landmark.x) + yards(1);
            for (BodyId r : receivers_) {
                const Vec2 rp = w_.body(r).pos;
                if (rp.y < rl.y_min - yards(2) || rp.y > rl.y_max + yards(2) || rp.x > deep || rp.x < -yards(1)) continue;
                const Scalar d = length(rp - rl.landmark);
                if (d < best) {
                    best = d;
                    aim = rp + normalized_or(qb - rp, {-1, 0}) * Scalar(1.0);
                }
            }
            aim.x = min(aim.x, deep);
            speed = Scalar(0.9);
        }
        set_input(frame, id, Input::from_stick(steer_to(b.pos, aim, Scalar(0.5)) * speed, kButtonSprint));
        // His blocker's man dropped (13 4.3 man rule): he helps inside - between the QB and the
        // nearest rusher to him - unless he's picked up a blitzer (pressure_after_step).
        const BodyId bl = pairs_[std::size_t(k)]->blocker();
        bool on_one = false;
        for (const Pickup& pk : pickups_) on_one = on_one || pk.pair->blocker() == bl;
        if (on_one || bl == receivers_[4]) continue;
        const Body& me = w_.body(bl);
        // His man dropped: he looks for the unblocked man first - outside him if anyone's coming
        // from there (the exchange's blitzer off the edge), else the nearest; then he helps inside.
        // (T: helping the nearest rusher - the tackle inside him - the edge blitzer came free.)
        Vec2 threat = qb + Vec2{yards(2), 0};
        Scalar near = 1e9;
        const Scalar out = me.pos.y >= 0 ? Scalar(1) : Scalar(-1);
        for (BodyId r : rush_bodies()) {
            const Body& rb = w_.body(r);
            if (rb.is_down() || held_by_blocker(r)) continue;
            const Scalar d = length(rb.pos - me.pos) - (rb.pos.y * out > me.pos.y * out ? yards(4) : 0);
            if (d < near && rb.pos.x < yards(8)) {
                near = d;
                threat = rb.pos;
            }
        }
        if (near > 1e8)
            for (BodyId r : rush_bodies()) {
                const Scalar d = length(w_.body(r).pos - me.pos);
                if (d < near) {
                    near = d;
                    threat = w_.body(r).pos;
                }
            }
        const Vec2 to_t = threat - qb;
        // In his lane: between the QB and him, 1.5-4 yd in front of the QB (T: going to meet him
        // where he was, the tackle ran upfield and the exchange blitzer came past him inside).
        const Vec2 spot = qb + normalized_or(to_t, {1, 0}) * clamp(length(to_t) - Scalar(1.1), yards(1.5), yards(4));
        set_input(frame, bl, Input::from_stick(steer_to(me.pos, spot, Scalar(0.5)), kButtonSprint));
    }
}

void PassPlay::pressure_after_step()
{
    const int tick = static_cast<int>(w_.tick());
    const Scalar t = w_.time();
    if (stunt_side_ != 0 && !stunt_passed_) {
        const std::size_t kt = std::size_t(stunt_dt_), ke = std::size_t(stunt_de_);
        const BodyId dt = dl_[kt], de = dl_[ke];
        const BodyId guard = pairs_[kt]->blocker(), tackle = pairs_[ke]->blocker();
        // The pick: the penetrator on both blockers at once for 4+ ticks.
        if (length(w_.body(dt).pos - w_.body(guard).pos) < Scalar(1.05) && length(w_.body(dt).pos - w_.body(tackle).pos) < Scalar(1.05)) {
            if ((stunt_pick_ticks_ += w_.step_ticks()) >= 4) stunt_pick_ = true;
        }
        // The pass-off (13 7.2), rolled as the end starts his loop.
        //  Clean: the line absorbs it - everyone keeps a man (T: the research swaps the two blockers;
        //         swapping hands mid-rush in our physics leaked a rusher every way we tried).
        //  Late:  the end loops free inside for 0.15-0.30 s, then his tackle reaches him again.
        //  Free:  he's loose until the free blocker (the centre in Jet, the slide guard) gets within
        //         1.5 yd of him.
        if (!stunt_looped_ && t >= stunt_loop_t_) {
            stunt_looped_ = true;
            const bool zone = (half_slide() || full_slide()) && slide_ == stunt_side_;
            Scalar base = zone ? Scalar(0.80) : Scalar(0.50); // both zone (the slide side) / both man
            // A twist comes across the centre, who sees it all (T: at 0.65 / 0.80 every rush twisting
            // took sacks from 5.5% to 8.9%, Tex's 6.9%): 0.75, 0.88 when the centre zones.
            if (setup_.stunt_kind == StuntKind::Twist) base = (half_slide() || full_slide()) ? Scalar(0.88) : Scalar(0.75);
            const int gi = pair_ol_[kt], ti = pair_ol_[ke];
            // (#92: seeing the stunt is the blockers' play recognition - anticipation until it's sent)
            const Scalar ant = Scalar(0.5) * (unit(setup_.line[std::size_t(gi)].recog_r()) + unit(setup_.line[std::size_t(ti)].recog_r()));
            const Scalar p = clamp(base + Scalar(0.30) * (ant - Scalar(0.70)) - Scalar(0.25) * (unit(setup_.rush[ke].speed) - Scalar(0.70)) -
                                       (stunt_pick_ ? Scalar(0.15) : Scalar(0)),
                                   Scalar(0.10), Scalar(0.95));
            if (w_.rng().next_unit() < p) {
                report_.passoff = 1;
                stunt_passed_ = true;
            } else {
                const bool late = w_.rng().next_unit() < Scalar(0.6);
                report_.passoff = late ? 2 : 3;
                const LinkId l = w_.link_between(tackle, de);
                if (l != kNoLink) w_.remove_link(l);
                pairs_[ke]->set_inactive();
                looper_free_ = true;
                stunt_swap_tick_ = late ? tick + 9 + static_cast<int>(w_.rng().next_below(10)) : 1 << 30;
                // E-T: nobody inside can net a looper going outside; free, his guard (or the tackle
                // he looped round) gets back to him 0.45-0.65 s later.
                if (setup_.stunt_kind == StuntKind::ET && !late) stunt_swap_tick_ = tick + 27 + static_cast<int>(w_.rng().next_below(12));
            }
        }
    }
    if (looper_free_) {
        const std::size_t ke = std::size_t(stunt_de_);
        const BodyId de = dl_[ke];
        bool helper_busy = false;
        for (const Pickup& pk : pickups_) helper_busy = helper_busy || pk.pair->blocker() == ol_[std::size_t(helper_ol_)];
        const BodyId net = ol_[std::size_t(helper_ol_)];
        if (!helper_busy && length(w_.body(net).pos - w_.body(de).pos) < yards(1.5)) {
            // The free blocker takes him (13 7.2: "the centre as a net").
            pairs_[ke] = std::make_unique<RushPair>(w_, net, de, setup_.line[std::size_t(helper_ol_)], setup_.rush[ke], RushStyle::Power,
                                                    Vec2{0, static_cast<Scalar>(stunt_side_)}, false);
            pairs_[ke]->set_expecting();
            pair_ol_[ke] = helper_ol_;
            looper_free_ = false;
            stunt_passed_ = true;
        } else if (tick >= stunt_swap_tick_) {
            // His tackle gets back to him, reaching (hands from 2 m).
            pairs_[ke]->set_inactive(false);
            pairs_[ke]->set_expecting();
            looper_free_ = false;
            stunt_passed_ = true;
        }
    }
    // A man blocker whose man dropped (13 4.3): after his lag + 6 ticks he picks up any unblocked
    // blitzer passing within 1.5 yd of him.
    for (int kd = 0; kd < 4; ++kd) {
        if (!dropping(kd) || pairs_[std::size_t(kd)]->blocker() == receivers_[4]) continue;
        const BodyId bl = pairs_[std::size_t(kd)]->blocker();
        int bi = 0;
        for (int k = 0; k < 5; ++k)
            if (ol_[std::size_t(k)] == bl) bi = k;
        const int lag = 3 + static_cast<int>(std::lround(9 * (1 - unit(setup_.line[std::size_t(bi)].anticipation))));
        bool on_one = false;
        for (const Pickup& pk : pickups_) on_one = on_one || pk.pair->blocker() == bl;
        if (!on_one && tick >= 12 + lag + 6) {
            for (int i = 0; i < 7; ++i) {
                if (roles_[std::size_t(i)].job != Job::Blitz) continue;
                bool held = false;
                for (const Pickup& pk : pickups_) held = held || (pk.defender == i && w_.link_between(pk.pair->blocker(), pk.pair->rusher()) != kNoLink);
                if (held) continue;
                if (length(seen(defenders_[std::size_t(i)], lag) - w_.body(bl).pos) < yards(1.5)) {
                    // Take him off whoever was coming for him and block him.
                    for (std::size_t k = 0; k < pickups_.size(); ++k)
                        if (pickups_[k].defender == i) {
                            pickups_.erase(pickups_.begin() + std::ptrdiff_t(k));
                            break;
                        }
                    pick_up(bl, i, false);
                    break;
                }
            }
        }
    }
    // The pre-snap hot's trigger: a hot-side blitzer through the line with nobody on him.
    if (hot_side_ != 0 && hot_declared_tick_ < 0) {
        for (int i = 0; i < 7; ++i) {
            if (roles_[std::size_t(i)].job != Job::Blitz || picked_up_by(i) >= 0) continue;
            const Vec2 p = w_.body(defenders_[std::size_t(i)]).pos;
            if (p.x < yards(0.5) && p.y * static_cast<Scalar>(hot_side_) > -yards(1)) {
                hot_declared_tick_ = tick;
                hot_blitzer_ = i;
            }
        }
    }
}

// Sight routes (13 5.2): a receiver whose key - a defender lined up over him, within 4 yd across -
// blitzes converts to a quick slant (2 yd, then 30 deg off the line to about 4 yd deep), if he reads it (0.5 + 0.45 x anticipation),
// before 0.6 s and while he's shallower than 5 yd.
void PassPlay::sight_routes()
{
    const Scalar t = w_.time();
    if (t >= Scalar(0.6)) return;
    for (int i = 0; i < 4; ++i) {
        const std::size_t u = std::size_t(i);
        if (sight_rolled_[u]) continue;
        const Body& r = w_.body(receivers_[u]);
        if (r.pos.x - start_[u].x > yards(5)) continue;
        const int lag = 3 + static_cast<int>(std::lround(8 * (1 - unit(setup_.receivers[u].anticipation)))) + 6;
        for (int d = 0; d < 7; ++d) {
            if (roles_[std::size_t(d)].job != Job::Blitz) continue;
            if (abs(snap_def_[std::size_t(d)].y - start_[u].y) > yards(4)) continue;
            if (seen_vel(defenders_[std::size_t(d)], lag).x > -Scalar(2)) continue; // not coming at the line (2 m/s) as he sees it yet
            sight_rolled_[u] = true;
            if (rng01() < Scalar(0.5) + Scalar(0.45) * unit(setup_.receivers[u].anticipation)) {
                const Scalar in = start_[u].y >= 0 ? Scalar(-1) : Scalar(1);
                Vec2 a = start_[u] + Vec2{yards(2), 0}, b = start_[u] + Vec2{yards(4.3), in * yards(4)}; // 30 deg off the line (#167)
                paths_[u] = {a, b};
                waypoint_[u] = r.pos.x >= a.x - Scalar(1) ? 1 : 0;
                report_.sight_converted = true;
            }
            break;
        }
    }
}

// The pre-snap hot throw (13 5.2): from 0.35 s, once the hot-side blitzer is through the line and
// nobody's picked him up for 0.25 s; window bar 0.9 - 0.4 x decisions m, chance 0.3 + 0.4 x
// decisions per tick.
bool PassPlay::presnap_hot()
{
    if (!qb_knows_hot_ || hot_rcv_ < 0 || hot_declared_tick_ < 0) return false;
    const int tick = static_cast<int>(w_.tick());
    if (w_.time() < Scalar(0.35) || tick < hot_declared_tick_ + 15) return false;
    // Still free (blitzer_free): a blitzer picked up a moment after he crossed the line isn't the
    // hot any more.
    if (hot_blitzer_ >= 0 && !blitzer_free(hot_blitzer_)) return false;
    const Scalar d = unit(setup_.qb.presnap_r()); // (#89 one owner, Rob 2026-12-02: pre-snap: he knew the hot)
    const int i = hot_rcv_;
    if (window_of(i) < Scalar(0.9) - Scalar(0.4) * d || w_.body(receivers_[std::size_t(i)]).pos.x < yards(1)) return false;
    if (rng01() >= w_.chance(Scalar(0.3) + Scalar(0.4) * d)) return false;
    set_eyes(w_.body(receivers_[std::size_t(i)]).pos);
    report_.throw_reason = ThrowReason::Hot;
    report_.hot_thrown = true;
    throw_to(i, ThrowType::Bullet);
    return true;
}

} // namespace fsim
