// The quarterback's read engine (docs/research/football-philosophy/12-deep-qb-reads.md, build step 1).
//
// Before the snap he reads the shell (two-high, one-high, zero) off the safeties' spots - a
// disguise can fool him - and picks the side his read starts on from the look. After the snap
// each concept's read is a list of steps: a key defender (picked by where he stands, not by his
// job) tells him which of two routes to throw (high-low, out-in, the seams against the safeties),
// and the window decides whether now (the veto). The checkdown waits its turn. A rotation he
// missed before the snap is caught a little later and costs him time.
//
// The classic QB (fixed progression, falling window bar) stays behind PassSetup::classic_qb.

#include "footballsim/curve.h"
#include "footballsim/passplay.h"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <string>

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }
Scalar sgn(Scalar v) { return v >= 0 ? Scalar(1) : Scalar(-1); }
Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}
constexpr const char* kSlotName[5] = {"A", "B", "X", "Y", "RB"};

Shell played_shell(Coverage c)
{
    switch (c) {
    case Coverage::Cover2:
    case Coverage::Tampa2:
    case Coverage::Cover4:
    case Coverage::Palms:
    case Coverage::Cover6:
    case Coverage::Man2: return Shell::Open;
    case Coverage::Cover0: return Shell::Zero;
    default: return Shell::Closed;
    }
}

bool man_call(Coverage c) { return c == Coverage::Cover1 || c == Coverage::Man2 || c == Coverage::Cover0; }

} // namespace

const char* to_string(Shell s)
{
    switch (s) {
    case Shell::Closed: return "one-high";
    case Shell::Open: return "two-high";
    case Shell::Zero: return "zero";
    }
    return "?";
}

// #34 fix pass: the chance a step's help defender goes unseen, x (1 - his reads)^2 (12.5% of steps at 75).
constexpr Scalar kBlindRate = Scalar(2.0);
// #34 fix pass, step 2: the QB plays to his receivers' quality.
constexpr Scalar kDesignSide = Scalar(1.0); // step 5: Dagger and Mesh lean this much to their drawn side
constexpr Scalar kMatchup = Scalar(4.0); // the read side: x (his better receiver's quality - 0.75)
constexpr Scalar kFirstBar = Scalar(0.6);      // QB realism Q2: the first read's extra window bar (m)
constexpr Scalar kCoveredWindow = Scalar(0.8); // QB realism Q2: a window this tight is "covered" (m)
constexpr Scalar kSeeCovered = Scalar(0.8);    // QB realism Q2: s x (1 - progressions) to see a read is covered and move on (+0.1)
constexpr Scalar kStarGap = Scalar(0.10);      // QB realism Q3: how much better (quality) a receiver must be to be his star
constexpr Scalar kTrust = Scalar(1.6);   // the window bar: - x (receiver quality - 0.75) m
constexpr Scalar kHotDepth = Scalar(2.0); // pass timing step 4: a hot candidate this far past the line will do (yd; was 3)
constexpr Scalar kHitch = Scalar(0.25);       // pass timing step 4: rhythm / deep drops throw the first read off a hitch this long after the set (s)
constexpr Scalar kCheckdownWait = Scalar(1.5); // #34 step 2b: the checkdown waits this long after the set (s; was 1.1)
constexpr Scalar kDeepLook = Scalar(1.6);      // #74: throws deep moves that wait by up to 0.8 s either way (research 0.4 x r; est. wider; 0.8 until Rob 2026-12-02: style must repeat)
constexpr Scalar kDeepBar = Scalar(1.6); // the window bar for 20+ air yards (#34 step 2b tried 1.2: sacks fell to 1.9 a game)
constexpr Scalar kDeepTakes = Scalar(1.4); // #74: throws deep takes a deep window up to 0.7 m tighter (at 100) or waits 0.7 m wider (at 0) (0.6 until 2026-12-02)
constexpr Scalar kAwayLate = Scalar(1.2); // s after the set: from here a closing pocket can mean a throwaway (Rob 2026-11-22)
constexpr Scalar kAwayNear = Scalar(3.5); // yd: ...a free rusher this close

// How good a receiver is at getting open and winning the ball, as his QB knows him (#34 fix pass):
// the mean of route running, release, speed, hands and ball skills, 0..1.
Scalar PassPlay::receiver_quality(int i) const
{
    const SkillRatings& r = setup_.receivers[std::size_t(i)];
    return (unit(r.routes_avg_r()) + unit(r.release) + unit(r.speed) + unit(r.catching) + unit(r.acrobatic_catch)) / 5;
}

// ... and a cover man: man coverage, press, speed, anticipation and ball skills.
Scalar PassPlay::corner_quality(int d) const
{
    const SkillRatings& r = setup_.defenders[std::size_t(d)];
    return (unit(r.man_coverage) + unit(r.press) + unit(r.trigger) + Scalar(0.5) * (unit(r.pbu_r()) + unit(r.int_r()))) / 4; // (#184 item 11: speed out)
}

// Slot (relative to the read's side) -> receiver index.
int PassPlay::read_receiver(int slot) const
{
    if (slot < 0) return -1;
    if (slot == 4 || read_side_ > 0) return slot;
    return 3 - slot;
}

// Where a route is caught: its break (first turn), or 15 yards up a vertical; never deeper than
// 18 yards past the line.
Vec2 PassPlay::catch_spot(int i) const
{
    const auto& path = paths_[std::size_t(i)];
    const Vec2 st = start_[std::size_t(i)];
    Vec2 p = path.size() >= 2 ? path[1] : st + normalized_or(path[0] - st, {1, 0}) * yards(15);
    p.x = min(p.x, yards(18));
    return p;
}

// The key defender for a step, as he sees him (12 5.2). Underneath keys are the defender nearest a
// spot (no one within 10 yards of it: vacated); Post is the deepest near the middle; SafetyS the
// deepest on the side. Rushers (past the line) don't count.
int PassPlay::read_key(ReadKey k, int side, int lag) const
{
    if (k == ReadKey::None) return -1;
    if (k == ReadKey::Cb1) return cb1_[side > 0 ? 0 : 1];
    const Scalar S = static_cast<Scalar>(side);
    Vec2 aim;
    switch (k) {
    case ReadKey::Flat: aim = Vec2{4, 15 * S} * kMetresPerYard; break;
    case ReadKey::Curl: aim = Vec2{9, 13 * S} * kMetresPerYard; break;
    case ReadKey::Hook: aim = Vec2{8, 5 * S} * kMetresPerYard; break;
    case ReadKey::Mike: aim = Vec2{8, 0}; aim = aim * kMetresPerYard; break;
    default: break;
    }
    int best = -1;
    Scalar best_v = 1e9;
    for (int i = 0; i < 7; ++i) {
        const Vec2 p = seen(defenders_[std::size_t(i)], lag);
        if (p.x < yards(1)) continue;
        Scalar v = 0;
        if (k == ReadKey::Post) {
            if (p.x < yards(12) || abs(p.y) > yards(8)) continue;
            v = -p.x;
        } else if (k == ReadKey::SafetyS) {
            if (p.x < yards(10) || p.y * S <= 0) continue;
            v = -p.x;
        } else {
            if (p.x >= yards(10)) continue;
            v = length(p - aim);
            if (v > yards(10)) continue;
        }
        if (v < best_v) {
            best_v = v;
            best = i;
        }
    }
    return best;
}

// Which receiver the step says, -1 = hold. trigger: the key decided it (not the default).
int PassPlay::step_choice(const ReadStep& s, int lag, bool& trigger)
{
    trigger = false;
    const Scalar t = w_.time();
    const int a = read_receiver(s.a), b = read_receiver(s.b);
    const int kside = read_side_ * s.key_side;
    const Scalar S = static_cast<Scalar>(kside);
    const int key = read_key(s.key, kside, lag);
    auto better = [&](int x, int y) {
        if (x < 0) return y;
        if (y < 0) return x;
        return window_of(x) >= window_of(y) ? x : y;
    };
    auto by_default = [&]() { return t >= s.commit ? read_receiver(s.default_to) : -1; };
    auto pos = [&](int i) { return w_.body(receivers_[std::size_t(i)]).pos; };

    switch (s.type) {
    case ReadType::Progression: trigger = true; return a;
    case ReadType::Iso: trigger = true; return better(a, b);

    case ReadType::HighLow: {
        // 12 5.3: s = where the key is between the low route's depth (0) and the high's (1).
        if (key < 0) { trigger = true; return a; } // nobody there: throw high
        const Vec2 K = seen(defenders_[std::size_t(key)], lag), Kv = seen_vel(defenders_[std::size_t(key)], lag);
        const Vec2 H = catch_spot(a), L = catch_spot(b);
        const Scalar depth = (K.x - L.x) / max(yards(1), H.x - L.x);
        const bool sink = depth >= Scalar(0.55) || Kv.x > Scalar(1.5) || length(K - H) <= yards(3);
        const bool squat = depth <= Scalar(0.30) && Kv.x <= Scalar(0.5) && min(length(K - L), length(K - pos(b))) <= yards(4);
        // The curl defender widening with the flat (moving out, or already outside the curl)
        // leaves the curl (12 6.7).
        const bool widen = s.key == ReadKey::Curl && (Kv.y * S > Scalar(1.0) || (K.y - H.y) * S > yards(2));
        if (widen) { trigger = true; return a; }
        if (sink) { trigger = true; return b; }
        if (squat) { trigger = true; return a; }
        return by_default();
    }

    case ReadType::OutIn: {
        // 12 5.5: out-in - unless the key widens, the outside route; if he widens, the inside one.
        // Against man: the better of the two.
        if (man_read_) { trigger = true; return better(a, b); }
        if (key < 0) { trigger = true; return a; }
        const Vec2 K = seen(defenders_[std::size_t(key)], lag), Kv = seen_vel(defenders_[std::size_t(key)], lag);
        const Vec2 O = catch_spot(a), I = catch_spot(b);
        const Scalar u = (K.y * S - I.y * S) / max(yards(1), (O.y - I.y) * S);
        const bool widen = u >= Scalar(0.55) || Kv.y * S > Scalar(1.0);
        trigger = true;
        return widen ? b : a;
    }

    case ReadType::Vertical: {
        // 12 5.8: two seams against the safeties.
        if (shell_read_ == Shell::Zero || man_read_) { trigger = true; return better(a, b); }
        const Vec2 pa = pos(a), pb = pos(b);
        if (shell_read_ == Shell::Closed) {
            const int p = read_key(ReadKey::Post, 1, lag);
            if (p < 0) { trigger = true; return better(a, b); }
            const Vec2 P = seen(defenders_[std::size_t(p)], lag), Pv = seen_vel(defenders_[std::size_t(p)], lag);
            const Scalar dy = P.y - (pa.y + pb.y) / 2;
            if (abs(dy) >= yards(2) || abs(Pv.y) >= 1) {
                // He leans or moves: the seam on the other side.
                const Scalar lean = abs(dy) >= yards(2) ? sgn(dy) : sgn(Pv.y);
                trigger = true;
                return (pa.y - pb.y) * lean < 0 ? a : b;
            }
            // Held in the middle by the eyes: the seam nobody underneath is carrying.
            int pick = -1;
            for (int rcv : {a, b}) {
                const Vec2 rp = pos(rcv);
                bool carried = false;
                for (int d = 0; d < 7; ++d) {
                    if (d == p) continue;
                    const Vec2 q = seen(defenders_[std::size_t(d)], lag);
                    if (q.x >= yards(1) && abs(q.y - rp.y) <= yards(3) && q.x > rp.x - yards(2) && q.x < rp.x + yards(4)) carried = true;
                }
                if (!carried) pick = better(pick, rcv);
            }
            if (pick >= 0) trigger = true;
            return pick >= 0 ? pick : by_default();
        }
        // Two-high: the seam on the side of the wider half safety, with nobody over the top.
        int pick = -1;
        for (int rcv : {a, b}) {
            const Vec2 rp = pos(rcv);
            const int sf = read_key(ReadKey::SafetyS, rp.y >= 0 ? 1 : -1, lag);
            const bool wide = sf < 0 || abs(seen(defenders_[std::size_t(sf)], lag).y) >= yards(9);
            bool over = false;
            for (int d = 0; d < 7; ++d) {
                const Vec2 q = seen(defenders_[std::size_t(d)], lag);
                if (q.x >= rp.x && length(q - rp) <= yards(3)) over = true;
                if (length(q - rp) <= yards(2)) over = true; // carried (the Tampa Mike running the seam)
            }
            if (wide && !over) pick = better(pick, rcv);
        }
        if (pick >= 0) trigger = true;
        return pick >= 0 ? pick : by_default();
    }

    case ReadType::Seam: {
        // 12 6.8 step 1: one vertical. Two-high: nobody under him (the hook) and nobody over the
        // top. One-high: the post safety is shaded or moving away from him.
        if (shell_read_ == Shell::Zero || man_read_) { trigger = true; return a; }
        const Vec2 rp = pos(a);
        if (rp.x < yards(10)) return -1; // not up the field yet
        if (shell_read_ == Shell::Open) {
            bool under = false, over = false;
            const int h = read_key(ReadKey::Hook, rp.y >= 0 ? 1 : -1, lag);
            if (h >= 0) {
                const Vec2 q = seen(defenders_[std::size_t(h)], lag);
                under = length(q - rp) <= yards(3) && q.x < rp.x;
            }
            for (int d = 0; d < 7; ++d) {
                const Vec2 q = seen(defenders_[std::size_t(d)], lag);
                if (q.x >= rp.x && length(q - rp) <= yards(4)) over = true;
                if (length(q - rp) <= yards(2)) over = true; // carried
            }
            if (!under && !over) { trigger = true; return a; }
            return by_default();
        }
        const int p = read_key(ReadKey::Post, 1, lag);
        if (p < 0) { trigger = true; return a; }
        const Vec2 P = seen(defenders_[std::size_t(p)], lag), Pv = seen_vel(defenders_[std::size_t(p)], lag);
        const Scalar my_side = sgn(rp.y);
        if (P.y * my_side <= -yards(3) || Pv.y * my_side <= -1) { trigger = true; return a; }
        return by_default();
    }

    case ReadType::GoRoute: {
        // 12 6.15 step 2: vs man / zero the better go; one-high the go whose corner is trailing
        // (a yard or more under him); two-high the hole shot only if that half safety is inside
        // the hash (3 yards of the middle).
        if (shell_read_ == Shell::Zero || man_read_) { trigger = true; return better(a, b); }
        int pick = -1;
        for (int rcv : {a, b}) {
            const Vec2 rp = pos(rcv);
            const int side = rp.y >= 0 ? 1 : -1;
            bool ok = false;
            if (shell_read_ == Shell::Closed) {
                const int cb = cb1_[side > 0 ? 0 : 1];
                ok = cb >= 0 && seen(defenders_[std::size_t(cb)], lag).x < rp.x - yards(1);
            } else {
                const int sf = read_key(ReadKey::SafetyS, side, lag);
                ok = sf < 0 || abs(seen(defenders_[std::size_t(sf)], lag).y) < yards(3.1);
            }
            if (ok) pick = better(pick, rcv);
        }
        if (pick >= 0) trigger = true;
        return pick >= 0 ? pick : by_default();
    }

    case ReadType::LaneDig: {
        // 12 6.8 step 2: the hook carried the seam, or nobody sits in the dig's lane (11-17 yards).
        const Vec2 sp = pos(b);
        bool carried = key < 0;
        if (key >= 0) {
            const Vec2 q = seen(defenders_[std::size_t(key)], lag);
            carried = q.x >= yards(11) || (length(q - sp) <= yards(3) && sp.x > yards(10));
        }
        // The lane is where the dig will be caught (a second's run across the field), not where it
        // breaks: a defender within 3 yards of that spot, or within 5 and not 2 yards over the top
        // of it, sits in it.
        const Vec2 catch_at = predict_route(a, Scalar(0.25) + throw_distance(a) / 20);
        bool lane_empty = true;
        for (int d = 0; d < 7; ++d) {
            if (carried && d == key) continue;
            const Vec2 q = seen(defenders_[std::size_t(d)], lag);
            const Scalar dd = length(q - catch_at);
            if (q.x >= yards(10) && (dd <= yards(3) || (dd <= yards(5) && q.x < catch_at.x + yards(2)))) lane_empty = false;
        }
        if (lane_empty) { trigger = true; return a; }
        return by_default();
    }
    }
    return -1;
}

// The window decides whether now (12 7.4): his judgement of the window against a bar by air
// distance - 1.2 m short (under 10 yards), 1.4 m intermediate, 1.6 m deep - lowered 0.3 m with a
// rusher on him.
// The window decides whether now (12 7.4): his judgement of the window against a bar by air
// distance - 1.2 m short (under 10 yards), 1.4 m intermediate, 1.6 m deep - lowered 0.3 m with a
// rusher on him.
// The low drag (Routes Bible, Drag): T, a guess - past the far tackle (2.8 m off the ball) by a yard.
constexpr Scalar kLowDragBar = Scalar(0.8), kFarTackleClear = Scalar(2.8 + 0.9144);
bool PassPlay::read_veto(int i, Scalar extra)
{
    if (i < 0 || blocking(i)) return false;
    const Scalar air = throw_distance(i) / kMetresPerYard;
    // #184 item 100 (marked for tuning): knowing his arm - a read past his game range (about 10 yd short of his
    // max-effort range: 70 / 56 / 43 / 33 yd at arm 99 / 75 / 50 / 30) is passed over; misjudged (thrown anyway) 5 / 10 /
    // 20 / 30% of plays by progressions, x(0.6 + 0.8 x throws deep).
    if (air > rating_curve(setup_.qb.arm, Scalar(70), Scalar(56), Scalar(43), Scalar(33))) {
        if (arm_judge_ == 0)
            arm_judge_ = rng01() < rating_curve(setup_.qb.progressions_r(), Scalar(0.05), Scalar(0.10), Scalar(0.20), Scalar(0.30)) *
                                        (Scalar(0.6) + Scalar(0.8) * unit(setup_.qb.throws_deep))
                             ? 2 : 1;
        if (arm_judge_ == 1) return false;
    }
    Scalar bar = air < 10 ? Scalar(1.2) : air < 20 ? Scalar(1.4) : kDeepBar - kDeepTakes * (unit(setup_.qb.throws_deep) - Scalar(0.5)); // (#74: throws deep)
    if (heat_panic()) bar -= Scalar(0.3); // (rulebook 14: heat, was a free rusher within 2 yd)
    // Aggression (Rob 2026-11-19; rulebook section 23): the impulsive QB takes a window 0.2 m tighter
    // at 100, the patient one waits for it 0.2 m wider at 0 - more big throws and more contested
    // balls; accuracy and his reads decide how often it works.
    bar -= Scalar(0.4) * (unit(setup_.qb.aggression) - Scalar(0.5));
    // Trust (#34 fix pass): he gives a better receiver a tighter window - kTrust x (quality - 0.75)
    // m (0.29 m at 99, -0.18 at 60): the star wins it even covered.
    bar -= kTrust * (receiver_quality(i) - Scalar(0.75));
    // A low drag (Routes Bible, Drag; Rob 2026-12-04): at 1-3 deep, still behind the line's bodies, the throw works poorly,
    // so he usually waits until the drag clears the far tackle - kLowDragBar m more until then (rarer, never ruled out).
    if (route_of(i) == Route::Drag && depth_of(i) > 0 && depth_of(i) <= 3) {
        const Scalar out = start_[std::size_t(i)].y >= 0 ? Scalar(1) : Scalar(-1);
        if (w_.body(receivers_[std::size_t(i)]).pos.y * out > -kFarTackleClear) bar += kLowDragBar;
    }
    if (!route_ready(i)) {
        // Anticipation (12 4.3): he can throw a receiver who'll be out of his break within
        // lead = 0.30 x anticipation s (QbRatings::trigger_r), judging the window where the break
        // takes him: defenders carried along their run until then, minus 1.8 m per second until
        // the ball arrives.
        const Scalar lead = Scalar(0.30) * unit(setup_.qb.trigger_r());
        const Scalar ttb = time_to_break(i);
        if (ttb < 0 || ttb > lead) return false;
        const int lag = reaction_lag(setup_.qb.trigger_r()); // #184 item 85: trigger owns his reaction
        const Vec2 brk = paths_[std::size_t(i)][0];
        Scalar sep = 1e9;
        for (BodyId d : defenders_)
            if (d != unseen_for(i)) sep = min(sep, length(seen(d, lag) + seen_vel(d, lag) * min(ttb, Scalar(0.4)) - brk));
        const Scalar flight = length(brk - w_.body(qb_).pos) / 20;
        return sep - Scalar(1.8) * (ttb + flight) + step_noise_ >= bar + extra;
    }
    return window_of(i) + step_noise_ >= bar + extra;
}

void PassPlay::start_step(Scalar at)
{
    step_start_ = at;
    covered_seen_ = -1; // (QB realism Q2: a new read, not yet seen covered)
    covered_rcv_ = -1;
    const Scalar r = unit(setup_.qb.progressions_r()); // (#89 one owner, Rob 2026-12-02: progressions: judging the window; the help
    // he misses is coverage recognition's, below)
    // His judging error for this step (12 7.4): N(-0.5 s, s). #34 fix pass: s = 0.7 + 1.6 x (0.75 -
    // decisions), at least 0.25 - 0.32 m at 99, 0.7 at 75 (as before), 0.94 at 60 (was 0.5 + 0.8 x
    // (1 - decisions): 0.51 to 0.82, too flat for the QB to lead the position values).
    const Scalar sigma = max(Scalar(0.25), Scalar(0.7) + Scalar(1.6) * (Scalar(0.75) - r));
    step_noise_ = normal() * sigma; // #184 item 84: centred on the true window (was shifted 0.5 sigma one way)
    // He doesn't see the help (#34 fix pass): with chance kBlindRate x (1 - his reads)^2 this step
    // is blind - for each receiver he judges, he misses the help defender in that throwing lane
    // (unseen_for) and judges the window as if that man weren't there.
    // Evening the ends (Rob 2026-11-22, tendencies Q3): a checkdown QB (throws deep 0) misses the help half as
    // often, a gunslinger (100) half again as often - x(0.5 + throws deep).
    const Scalar rc = unit(setup_.qb.reading_defense_r());
    // #184 item 74: 0.04 + 1.85 x (1 - r)^2 (never zero), x(0.5 + throws deep), at most 1.
    (void)kBlindRate;
    const Scalar p_blind = min(Scalar(1), (Scalar(0.04) + Scalar(1.85) * (1 - rc) * (1 - rc)) * (Scalar(0.5) + unit(setup_.qb.throws_deep)));
    blind_ = p_blind > 0 && rng01() < p_blind; // (no roll at 100: a perfect reader)
}

// The side his read starts on (12 2.6): fewer underneath defenders, the post safety shaded away,
// the side the rotated-down safety isn't on, and the concept's own preference; noisy for a poor
// pre-snap reader.
int PassPlay::choose_side()
{
    const PassConcept& c = pass_concept();
    // A designed-side concept (Dagger, Mesh) is read like the symmetric ones (QB realism step 5): the
    // side scored below is the side it's run to (presnap_read flips the routes). Not in 7-on-7 or for
    // the classic QB.
    if (c.side != 0 && (!setup_.full_line || setup_.classic_qb || star_side_)) return mirror_ ? -c.side : c.side;
    // No flip drawn (audit F6, drawn decisions only): the routes stay on their drawn side and he reads them there.
    if (c.side != 0 && !c.drawn_flip) return mirror_ ? -c.side : c.side;
    if (c.te_concept) return te_ < 0 || setup_.te_side > 0 ? 1 : -1; // his side (10 personnel: the left slot is the Y)
    const Scalar r = unit(setup_.qb.presnap_r());
    // The deep players and the down safety, as they stand.
    int post = -1, down = -1, half[2] = {-1, -1};
    for (int i = 0; i < 7; ++i) {
        const Vec2 p = w_.body(defenders_[std::size_t(i)]).pos;
        if (p.x >= yards(12) && abs(p.y) <= yards(8) && (post < 0 || p.x > w_.body(defenders_[std::size_t(post)]).pos.x)) post = i;
        if (p.x >= yards(7) && p.x < yards(10.5) && abs(p.y) <= yards(9)) down = i;
        if (p.x >= yards(10)) {
            const int k = p.y >= 0 ? 0 : 1;
            if (half[k] < 0 || p.x > w_.body(defenders_[std::size_t(half[k])]).pos.x) half[k] = i;
        }
    }
    auto at = [&](int i) { return w_.body(defenders_[std::size_t(i)]).pos; };
    Scalar score[2];
    for (int k = 0; k < 2; ++k) {
        const Scalar S = k == 0 ? Scalar(1) : Scalar(-1);
        Scalar sc = 0;
        for (int i = 0; i < 7; ++i) {
            const Vec2 p = at(i);
            if (p.x < yards(10) && p.y * S > yards(4)) sc -= 1; // underneath defenders on his side
        }
        if (shell_read_ == Shell::Closed) {
            if (post >= 0 && at(post).y * S <= -yards(2)) sc += Scalar(0.8); // the post is shaded away
            if (down >= 0 && at(down).y * S < 0) sc += Scalar(0.4);          // the down safety is the other side
        }
        Scalar pref = 0;
        const int cb = cb1_[std::size_t(k)];
        switch (c.pref) {
        case SidePref::Smash:
            // Two-high: the side whose half safety is narrower (room outside him for the corner
            // route); one-high: the softer corner (hitch vs a bail).
            if (shell_read_ == Shell::Open && half[0] >= 0 && half[1] >= 0) {
                const Scalar mine = abs(at(half[k]).y), other = abs(at(half[1 - k]).y);
                if (mine < other - yards(0.5)) pref = 1;
            } else if (shell_read_ == Shell::Closed && cb >= 0 && at(cb).x > yards(6)) pref = 1;
            break;
        case SidePref::CurlFlat:
            if (shell_read_ == Shell::Open && cb >= 0 && at(cb).x <= yards(5.5)) pref = -1; // a hard-flat corner
            break;
        case SidePref::Verticals:
            if (shell_read_ == Shell::Closed && post >= 0 && at(post).y * S < -yards(0.5)) pref = 1;
            if (shell_read_ == Shell::Open && half[0] >= 0 && half[1] >= 0 && abs(at(half[k]).y) > abs(at(half[1 - k]).y) + yards(0.5)) pref = 1;
            break;
        case SidePref::None: break;
        }
        sc += Scalar(0.6) * pref;
        // A designed-side concept leans to the side it was drawn for (step 5; T: with no lean, flipping by
        // the look alone cost Dagger and Mesh 0.4-0.5 yards a dropback and the league 0.8 points a game).
        if (c.side != 0 && Scalar(c.side) == S) sc += kDesignSide;
        // The matchup (#34 fix pass): his better receiver on this side (A or B left, X or Y right) -
        // kMatchup x (that receiver's quality - 0.75). (Not the corner's: reading away from a good
        // corner pre-snap cost nothing with even receivers and left him worth nothing; the window
        // still has to beat him.)
        {
            Scalar best = -1;
            for (int i : {k == 0 ? 0 : 3, k == 0 ? 1 : 2})
                if (!blocking(i)) best = max(best, receiver_quality(i));
            if (best >= 0) sc += kMatchup * (best - Scalar(0.75));
        }
        sc += normal() * (Scalar(0.2) + Scalar(0.6) * (1 - r)); // noise N(0, 0.2 + 0.6 (1 - r))
        score[k] = sc;
    }
    return score[0] >= score[1] ? 1 : -1;
}

// At the snap: the shell from the safeties' spots, the disguise check, the side, the first read.
void PassPlay::presnap_read()
{
    const Scalar pre = unit(setup_.qb.presnap_r()), rec = unit(setup_.qb.reading_defense_r());
    int deep = 0, left = 0, right = 0;
    for (int i = 0; i < 7; ++i) {
        const Vec2 p = w_.body(defenders_[std::size_t(i)]).pos;
        snap_def_[std::size_t(i)] = p;
        if (p.x < yards(10.5)) continue;
        ++deep;
        if (p.y >= yards(4)) ++left;
        else if (p.y <= -yards(4)) ++right;
    }
    shell_shown_ = deep == 0 ? Shell::Zero : (deep >= 2 && left >= 1 && right >= 1) ? Shell::Open : Shell::Closed;
    shell_played_ = played_shell(setup_.coverage);
    shell_read_ = shell_shown_;
    report_.disguised = disguised_ && shell_shown_ != shell_played_;
    if (disguised_ && shell_shown_ != shell_played_) {
        // 12 2.3: p = 0.05 + 0.40 x pre-snap x (1.3 - 0.6 x disguise quality) - the quality from the
        // defence's game plan, plus the offence's plan edge (section 28).
        const Scalar dq = clamp(setup_.disguise_quality, 0, 1);
        // #184 item 58: 55 / 35 / 15 / 5% at an average disguise (x(1.3 - 0.6 x quality): x1 at 0.5).
        (void)pre;
        const Scalar p_detect = clamp(rating_curve(setup_.qb.presnap_r(), Scalar(0.55), Scalar(0.35), Scalar(0.15), Scalar(0.05)) * (Scalar(1.3) - Scalar(0.6) * dq) + setup_.plan_presnap, Scalar(0.01), Scalar(0.8));
        if (rng01() < p_detect) {
            shell_read_ = shell_played_;
        } else {
            fooled_ = true;
            report_.fooled = true;
            never_reid_ = rng01() < Scalar(0.10) * (1 - rec);
        }
    }
    report_.shell_seen = shell_read_;
    // The man over each #1 (nearest defender to his spot).
    for (int k = 0; k < 2; ++k) {
        const Vec2 rs = start_[std::size_t(k == 0 ? 0 : 3)];
        Scalar best = 1e9;
        for (int i = 0; i < 7; ++i) {
            const Scalar d = length(snap_def_[std::size_t(i)] - rs);
            if (d < best) {
                best = d;
                cb1_[std::size_t(k)] = i;
            }
        }
    }
    read_side_ = choose_side();
    // QB realism step 5: Dagger and Mesh go to the side he picked - if that's not the side the routes
    // were drawn for, he flips them at the line (A's route to Y, B's to X) before anyone moves. Only when the play
    // draws the flip (F6, person-bible Pre-snap: drawn decisions only); otherwise the concept keeps its drawn side.
    {
        const PassConcept& pc = pass_concept();
        if (pc.side != 0 && !pc.te_concept && setup_.full_line && !setup_.classic_qb) {
            const bool flip = read_side_ != pc.side;
            if (pc.drawn_flip && flip != mirror_) {
                mirror_ = flip;
                for (int i = 0; i < 4; ++i) build_path(i, start_[std::size_t(i)]);
            }
            report_.mirrored = mirror_; // (the star's side, section 14, still mirrors it before the snap)
        }
    }
    sticks_defer_ = setup_.down >= 3 && setup_.to_go >= 3 && rng01() < Scalar(0.35) + Scalar(0.45) * pre; // (#89 one owner, Rob 2026-12-02: pre-snap - the down and distance at the line)
    // His guess until he sees them move: man against no safety deep - or (Rob 2026-11-20, the press
    // alert) sometimes against one deep with both #1s pressed (within 2 yd of them at the snap): on
    // 0.35 + 0.45 x pre-snap of those looks (35% to 80%), so press-bail can't count on him biting.
    bool press_look = true;
    for (int k = 0; k < 2; ++k) {
        const int cb = cb1_[std::size_t(k)];
        press_look = press_look && cb >= 0 && length(snap_def_[std::size_t(cb)] - start_[std::size_t(k == 0 ? 0 : 3)]) < yards(2);
    }
    const bool press_guess = press_look && shell_read_ == Shell::Closed && rng01() < Scalar(0.35) + Scalar(0.45) * pre;
    man_read_ = shell_read_ == Shell::Zero || press_guess;
    report_.man_guess = man_read_;
    const PassConcept& c = pass_concept();
    for (int k = 0; k < c.step_count; ++k) {
        if (c.steps[std::size_t(k)].branch & (man_read_ ? 2 : 1)) {
            first_read_ = read_receiver(c.steps[std::size_t(k)].a);
            break;
        }
    }
    // His star (QB realism Q3): an outside receiver (A or Y) better than every other receiver on a route by
    // kStarGap of quality. Not in 7-on-7 or for the classic QB.
    star_ = -1;
    if (setup_.full_line && !setup_.classic_qb) {
        for (int s : {0, 3}) {
            if (blocking(s)) continue;
            bool clear = true;
            for (int i = 0; i < 5; ++i)
                if (i != s && !blocking(i) && receiver_quality(i) > receiver_quality(s) - kStarGap) clear = false;
            if (clear) star_ = s;
        }
    }
    // The hitch (pass timing step 4): on a rhythm or deep drop the first read is thrown off the hitch,
    // kHitch s after the set, not as the back foot lands.
    const bool hitch = setup_.full_line && c.set_time <= 0 && c.drop != Drop::Quick;
    start_step(set_time(c) + (hitch ? kHitch : Scalar(0)));
}

// 12 2.8: fooled by a disguise, he sees the rotation 0.15 + 0.35 x (1 - recognition) s after a
// pre-snap deep defender has moved 3 yards (one in ten poor readers never does).
void PassPlay::reidentify(Scalar t, Scalar set)
{
    if (!fooled_ || never_reid_) return;
    const Scalar r = unit(setup_.qb.reading_defense_r());
    if (move_time_ < 0) {
        for (int i = 0; i < 7; ++i) {
            const Vec2 s = snap_def_[std::size_t(i)];
            if (s.x >= yards(10.5) && length(w_.body(defenders_[std::size_t(i)]).pos - s) >= yards(3)) {
                move_time_ = t;
                break;
            }
        }
        if (move_time_ < 0) return;
    }
    if (t < move_time_ + Scalar(0.15) + Scalar(0.35) * (1 - r)) return;
    fooled_ = false;
    shell_read_ = shell_played_;
    report_.reid_time = t;
    if (t < set) {
        // Still in his drop: re-pick the side; it costs a tenth.
        if (step_ == 0) read_side_ = choose_side();
        set_delay_ += Scalar(0.10);
        start_step(set + Scalar(0.10));
    } else {
        // Mid-read: restart the current step on the right shell after a switch.
        start_step(t + rating_curve(setup_.qb.progressions_r(), Scalar(0.15), Scalar(0.22), Scalar(0.32), Scalar(0.42))); // #184 item 86
        (void)r;
    }
}

Scalar PassPlay::set_time(const PassConcept& c) const
{
    if (!setup_.full_line) return Scalar(0.9) + c.fake;
    if (c.set_time > 0) return c.set_time + c.fake;
    if (uc_) return drop_set_time_uc(c.drop) - (c.fake > 0 ? Scalar(0.15) : Scalar(0)) + c.fake;
    return drop_set_time(c.drop) + c.fake;
}

Input PassPlay::read_qb_ai()
{
    const PassConcept& c = pass_concept();
    // The drop (12 4.1-4.2): his set depth, and a hitch (a yard up) each time he moves to the next
    // read on a rhythm or deep drop.
    const Scalar hitch = c.drop == Drop::Quick ? Scalar(0) : static_cast<Scalar>(steps_used_);
    Input move = pocket_move(max(kHitchFloor, drop_depth(c.drop) + drop_carry(c.drop) - hitch));
    const Scalar t = w_.time();
    const Scalar r = unit(setup_.qb.presnap_r()), pr = unit(setup_.qb.progressions_r()), rec = unit(setup_.qb.reading_defense_r()); // (#89 one owner, Rob 2026-12-02: r: pre-snap, the hot)
    const Scalar set = set_time(c) + set_delay_;
    // Play-action: he rides the fake with the back (meets him at the mesh, eyes on him) before he
    // drops.
    if (c.fake > 0 && t < c.fake) {
        const Body& q = w_.body(qb_);
        const Body& rb = w_.body(receivers_[4]);
        set_eyes(rb.pos);
        return Input::from_stick(steer_to(q.pos, rb.pos + rb.vel * Scalar(0.15), Scalar(0.6)));
    }
    const int lag = reaction_lag(setup_.qb.trigger_r()); // #184 item 85: trigger's lag (the eye lag cut)
    const Scalar pk = unit(setup_.qb.pocket) - Scalar(0.75); // pocket presence (#34 fix pass)

    reidentify(t, set);
    // Man or zone (12 3.2; #184 item 73): decided at 0.5 + 0.6 x (1 - r) s, wrong 5 / 10 / 20 / 32% at 99 / 75 / 50 / 30.
    if (!mz_done_ && t >= Scalar(0.5) + Scalar(0.6) * (1 - rec)) {
        mz_done_ = true;
        man_read_ = man_call(setup_.coverage);
        if (rng01() < rating_curve(setup_.qb.reading_defense_r(), Scalar(0.05), Scalar(0.10), Scalar(0.20), Scalar(0.32))) man_read_ = !man_read_;
    }
    // A step that's only a blocker's (a tight end or fullback staying in, section 22) is skipped.
    auto blocker_step = [&](const ReadStep& s) { return blocking(read_receiver(s.a)) && (s.b < 0 || blocking(read_receiver(s.b))); };
    while (step_ < c.step_count && (!(c.steps[std::size_t(step_)].branch & (man_read_ ? 2 : 1)) || blocker_step(c.steps[std::size_t(step_)]))) ++step_;
    // #184 item 87: he reaches his last drawn read 90 / 75 / 50 / 30% of plays; short of it he stops at an even pick of the
    // earlier ones (then the checkdown).
    if (max_steps_ < 0) {
        max_steps_ = c.step_count;
        if (c.step_count > 1 && rng01() >= rating_curve(setup_.qb.progressions_r(), Scalar(0.90), Scalar(0.75), Scalar(0.50), Scalar(0.30)))
            max_steps_ = 1 + static_cast<int>(rng01() * Scalar(c.step_count - 1));
    }
    const int max_steps = max_steps_;
    const bool steps_done = step_ >= c.step_count || steps_used_ >= max_steps;
    const ReadStep* cur = steps_done ? nullptr : &c.steps[std::size_t(step_)];
    move = pocket_ai(move, set, steps_done); // step up, escape, scramble (12 7.1-7.2)
    if (scramble_) return move;
    auto pos = [&](int i) { return w_.body(receivers_[std::size_t(i)]).pos; };

    // His eyes: on the drop he holds the middle (look-off) or looks at his first read; then on the
    // step's primary (the high route of a high-low) until the key decides.
    if (t < set) {
        if (setup_.eyes != EyesStart::Auto) set_eyes(start_eyes());
        else if (cur) {
            const Vec2 first = pos(read_receiver(cur->a));
            set_eyes(look_off_ ? Vec2{yards(16), -first.y * Scalar(0.4)} : first);
        }
    } else if (cur) {
        set_eyes(pos(read_receiver(cur->a)));
    } else if (c.checkdown[0] >= 0) {
        set_eyes(pos(read_receiver(c.checkdown[0])));
    }
    if (pump_rcv_ >= 0 && static_cast<int>(w_.tick()) < pump_until_) set_eyes(pos(pump_rcv_)); // #98: mid-pump

    // The pre-snap hot (13 5.2): he knew the count left one unaccounted; once that side's blitzer
    // is through unblocked, the sight receiver.
    if (presnap_hot()) return move;
    // Hot (12 8.1): a blitzer coming free nobody declared. Today's rule, but only to the receivers
    // of the step he's on and his checkdowns.
    if (setup_.full_line && t > Scalar(0.45)) {
        Scalar free_blitz = 1e9;
        for (int i = 0; i < 7; ++i) {
            const BodyId b = defenders_[std::size_t(i)];
            if (blitzer_free(i)) free_blitz = min(free_blitz, length(w_.body(b).pos - w_.body(qb_).pos));
        }
        if (free_blitz < yards(5)) {
            // (Pass timing step 4: + the count's hot receiver, wherever the step is, and a man 2 yd past
            // the line will do - on the longer drops the free blitzer got home at 1.9 s, a third of all sacks.)
            int cands[5] = {-1, -1, read_receiver(c.checkdown[0]), read_receiver(c.checkdown[1]), hot_rcv_};
            if (cur) {
                cands[0] = read_receiver(cur->a);
                cands[1] = read_receiver(cur->b);
            }
            int best = -1;
            Scalar best_sep = 0;
            for (int i : cands) {
                if (i < 0 || blocking(i)) continue;
                const Scalar sp = window_of(i);
                if (sp > best_sep && (route_ready(i) || pos(i).x > yards(kHotDepth))) {
                    best_sep = sp;
                    best = i;
                }
            }
            const Scalar needed = Scalar(1.2) - Scalar(0.5) * r;
            if (best >= 0 && best_sep > needed && rng01() < w_.chance(Scalar(0.15) + Scalar(0.25) * r)) {
                set_eyes(pos(best));
                report_.throw_reason = ThrowReason::Hot;
                throw_to(best, ThrowType::Bullet);
                return move;
            }
        }
    }
    if (t < set) return move;

    // Pressure (12 7.4; #184 items 90-93): pressure_mode - in at his breaking point, out once it's calm.
    if (pressure_mode(cur)) return move;

    // An in-line tight end's routes come open 0.25 s after a slot's (his outside release, his
    // weight): the step's windows for him shift by that much (T: on slant-flat's 0.95-1.45 s window
    // his stick was thrown 0.7% of the time, a slot's flat 18%).
    // Short routes only: a seam or corner is timed by its depth (T: shifting those too got the seam
    // thrown later and more open - 13.7 yards a target, 7.9 a dropback from 11 personnel).
    auto te_late = [&](int rcv) {
        if (!inline_te(rcv)) return Scalar(0);
        const Route rt = route_of(rcv);
        return rt == Route::Hitch || rt == Route::Flat || rt == Route::Drag ? Scalar(0.25) : Scalar(0);
    };
    // Max protection's read (Rob 2026-11-20): with two kept in to block (Max), the two or three
    // routes left are a shot - he reads them deepest first and throws to the first whose window
    // passes, from the set on; the concept's steps (built for five) come after. Against Cover 0 the
    // eight blockers buy the time and no safety helps the one-on-ones. (T: on the concept's steps -
    // the blockers' skipped - Max against Cover 0 was coverage sacks.)
    if (report_.stayed_in >= 2 && t >= set + Scalar(0.1)) {
        int order[5] = {-1, -1, -1, -1, -1}, n = 0;
        for (int i = 0; i < 5; ++i)
            if (!blocking(i) && i != 4) order[n++] = i;
        std::stable_sort(order, order + n, [&](int a, int b) { return catch_spot(a).x > catch_spot(b).x; });
        // Nobody deep (a zero look): no help over the top - he gives his man a shot one-on-one,
        // taking a window 0.5 m tighter.
        const Scalar shot = shell_read_ == Shell::Zero ? -Scalar(0.5) : Scalar(0);
        for (int k = 0; k < n; ++k) {
            const int i = order[k];
            // On a zero look he needn't wait for the break: a man 8+ yd downfield with a step on his
            // defender (1 m) is thrown now - the go (T: waiting for the dig's break at 15 yd, the
            // sack came first).
            const bool go = shot < 0 && pos(i).x > yards(8) && window_of(i) + step_noise_ >= Scalar(1.0);
            if ((route_ready(i) && read_veto(i, shot)) || go) {
                set_eyes(pos(i));
                report_.throw_reason = ThrowReason::Read;
                report_.read_step = steps_used_;
                throw_to(i, ThrowType::Bullet);
                return move;
            }
        }
        // Against all-out pressure (a zero look) he doesn't wait for a window: at the top of his drop
        // plus 0.4 s he throws it up to the better one-on-one downfield (5+ yd) - no safety to take
        // it away; it's a contested ball. (T: holding it for a window, Max against Cover 0 was 33%
        // coverage sacks with every rusher blocked.)
        if (shot < 0 && t >= set + Scalar(0.4)) {
            int best = -1;
            Scalar best_w = -1e9;
            for (int k = 0; k < n; ++k) {
                const int i = order[k];
                if (pos(i).x < yards(5)) continue;
                const Scalar w = window_of(i);
                if (w > best_w) {
                    best_w = w;
                    best = i;
                }
            }
            if (best >= 0) {
                set_eyes(pos(best));
                report_.throw_reason = ThrowReason::Read;
                report_.read_step = steps_used_;
                throw_to(best, ThrowType::Bullet);
                return move;
            }
        }
    }
    // His star (QB realism Q3, Rob 2026-11-22): a receiver clearly better than the rest (quality at least
    // kStarGap over every other non-blocker) gets a look on the first read wherever the concept starts -
    // if his window passes (without the first-read bar), the ball goes to him.
    if (star_ >= 0 && steps_used_ == 0 && t >= set + Scalar(0.2) && route_ready(star_) && read_veto(star_, 0)) {
        set_eyes(pos(star_));
        report_.throw_reason = ThrowReason::Read;
        report_.read_step = 0;
        throw_to(star_, ThrowType::Bullet);
        return move;
    }
    // #184 item 81: his eyes are down - no read until they're back, then he restarts this one.
    if (eyes_down_until_ >= 0 && t < eyes_down_until_) return move;
    if (eyes_down_until_ >= 0) {
        eyes_down_until_ = -1;
        if (cur) start_step(t);
    }
    // The step: the key picks the receiver, the window says whether now.
    if (cur && t >= step_start_) {
        bool trig = false;
        const int ch = step_choice(*cur, lag, trig);
        if (ch >= 0) {
            set_eyes(pos(ch));
            const Scalar open = (ch == read_receiver(cur->b) ? cur->open_b : cur->open_a) + te_late(ch);
            // 3rd / 4th down (12 8.2): early on he looks past a catch short of the sticks - to the
            // step's other route if that one gets there, else the short one needs a clearly bigger
            // window.
            Scalar extra = 0;
            int pick = ch;
            Scalar pick_open = open;
            const Scalar sticks = yards(static_cast<Scalar>(setup_.to_go) - 1);
            if (sticks_defer_ && t < set + Scalar(0.6) && catch_spot(ch).x < sticks) {
                const int other = ch == read_receiver(cur->a) ? read_receiver(cur->b) : read_receiver(cur->a);
                if (other >= 0 && catch_spot(other).x >= sticks) {
                    pick = other;
                    pick_open = (other == read_receiver(cur->b) ? cur->open_b : cur->open_a) + te_late(other);
                } else {
                    extra = 1;
                }
            }
            if (pick != ch && t >= pick_open && read_veto(pick, 0)) {
                report_.throw_reason = ThrowReason::Read;
                report_.read_step = steps_used_;
                report_.read_branch = 2;
                throw_to(pick, ThrowType::Bullet);
                return move;
            }
            // The primary is taken away (QB realism Q2, Rob 2026-11-22): on his first read, a timing read (a
            // straight progression or a one-on-one, not a key read) and not his star, he needs the man clearly
            // open - kFirstBar m more - as the
            // defence disguises who takes the primary; otherwise his progressions carry him on. A key read
            // throws off the defender's movement, before the window shows (T: the bar killed Smash's corner).
            const bool timing_read = cur->type == ReadType::Progression || cur->type == ReadType::Iso || !trig; // (a key that didn't fire: he's on the clock)
            const Scalar first_bar = steps_used_ == 0 && timing_read && ch != star_ ? kFirstBar : Scalar(0);
            if (t >= open && read_veto(ch, extra + first_bar)) {
                report_.throw_reason = ThrowReason::Read;
                report_.read_step = steps_used_;
                report_.read_branch = (cur->type == ReadType::Progression || cur->type == ReadType::Iso) ? 3 : trig ? 1 : 2;
                throw_to(ch, ThrowType::Bullet);
                return move;
            }
            // Covered (QB realism Q2; timing reads only, as above): the read's time has come and his man is on him (window under
            // kCoveredWindow m) - he sees it
            // and moves on after kSeeCovered x (1 - progressions) + 0.1 s, not waiting for the route to close.
            if (timing_read && t >= open && covered_seen_ < 0 && window_of(ch) < kCoveredWindow) {
                covered_seen_ = t;
                covered_rcv_ = ch;
            }
        }
        const Scalar step_len = rating_curve(setup_.qb.progressions_r(), Scalar(0.30), Scalar(0.40), Scalar(0.55), Scalar(0.70)); // #184 item 86
        // Nothing there by the commit and no default: he's off it now (12 5.9).
        const bool nothing = ch < 0 && cur->default_to < 0 && t >= cur->commit;
        const Scalar close = cur->close + max(te_late(read_receiver(cur->a)), te_late(read_receiver(cur->b)));
        const bool seen_covered = covered_seen_ >= 0 && t >= covered_seen_ + Scalar(0.1) + kSeeCovered * (1 - pr);
        // #184 item 89: on a timing read, 5 / 10 / 20 / 30% he moves on just before it opens (0.1 s before) - the next read
        // starts late by the switch time.
        if (early_step_ != steps_used_) {
            early_step_ = steps_used_;
            early_now_ = cur->type != ReadType::Progression && cur->type != ReadType::Iso &&
                         rng01() < rating_curve(setup_.qb.progressions_r(), Scalar(0.05), Scalar(0.10), Scalar(0.20), Scalar(0.30));
        }
        const Scalar open_t = cur->open_a + te_late(read_receiver(cur->a));
        const bool leaves_early = early_now_ && ch >= 0 && t >= open_t - Scalar(0.1) && t < open_t;
        bool move_on = nothing || seen_covered || t >= max(close, step_start_ + step_len) || leaves_early;
        // #184 item 88: on his first read, 5 / 12 / 25 / 40% he locks on - stays 0.3-0.6 s past its time (covered or
        // closed), the defence's eyes following him the while; then he forces it (half the time, a man there) or moves on.
        if (move_on && steps_used_ == 0 && !leaves_early) {
            if (lock_state_ == 0)
                lock_state_ = rng01() < rating_curve(setup_.qb.progressions_r(), Scalar(0.05), Scalar(0.12), Scalar(0.25), Scalar(0.40)) ? 2 : 1;
            if (lock_state_ == 2) {
                lock_state_ = 3;
                lock_until_ = t + Scalar(0.3) + Scalar(0.3) * rng01();
                report_.locked_on = true;
            }
            if (lock_state_ == 3 && t < lock_until_) move_on = false;
            else if (lock_state_ == 3) {
                lock_state_ = 1;
                if (ch >= 0 && rng01() < Scalar(0.5)) {
                    report_.throw_reason = ThrowReason::Read;
                    report_.read_step = steps_used_;
                    throw_to(ch, ThrowType::Bullet);
                    return move;
                }
            }
        }
        if (move_on) {
            // #98 the pump: off a read he saw covered, with a read still to come and no rusher on him, he may pump at
            // it (pump_fake) - the next read waits until the pump is done.
            const bool more = step_ + 1 < c.step_count && steps_used_ + 1 < max_steps;
            Scalar next = t + rating_curve(setup_.qb.progressions_r(), Scalar(0.15), Scalar(0.22), Scalar(0.32), Scalar(0.42)); // #184 item 86
            if (leaves_early) next += rating_curve(setup_.qb.progressions_r(), Scalar(0.15), Scalar(0.22), Scalar(0.32), Scalar(0.42)); // #184 item 89
            if (seen_covered && more && covered_rcv_ >= 0 && pump_fake(covered_rcv_))
                next = max(next, static_cast<Scalar>(pump_until_) * kTickDt + Scalar(0.05));
            ++step_;
            ++steps_used_;
            start_step(next); // the switch to the next read
        }
    }

    // The checkdown (12 5.10): not before kCheckdownWait + kDeepLook x (throws deep - 0.5) s after the
    // set (0.7 s at 0, 1.5 at 50, 2.3 at 100; #74), or once
    // his steps are done.
    if (c.checkdown[0] >= 0 && (steps_done || t >= max(c.checkdown_from, set + kCheckdownWait + kDeepLook * (unit(setup_.qb.throws_deep) - Scalar(0.5))))) {
        int best = -1;
        for (int k = 0; k < 2; ++k) {
            const int i = read_receiver(c.checkdown[std::size_t(k)]);
            if (i >= 0 && read_veto(i, 0) && (best < 0 || window_of(i) > window_of(best))) best = i;
        }
        if (best >= 0) {
            report_.throw_reason = ThrowReason::Checkdown;
            report_.read_step = steps_used_;
            throw_to(best, ThrowType::Bullet);
            return move;
        }
    }
    // Nothing there (12 7.3; Rob 2026-11-22: throwaways at the league average): his reads are done 2 s
    // after the set, or from kAwayLate after it the pocket is closing (a free rusher within kAwayNear) -
    // throw it away.
    if (((steps_done && t >= set + Scalar(2.0)) || (t >= set + kAwayLate && setup_.full_line && nearest_free_rusher() < yards(kAwayNear))) && maybe_throw_away()) return move;

    // Clock running out: best look, or throw it away.
    if (t >= setup_.pass_clock - Scalar(0.35)) {
        int best = -1;
        Scalar best_sep = 0;
        for (int i = 0; i < 5; ++i) {
            const Scalar s = separation_of(i);
            if (route_ready(i) && s > best_sep && !blocking(i)) {
                best_sep = s;
                best = i;
            }
        }
        report_.throw_reason = ThrowReason::Clock;
        if (best >= 0 && best_sep > Scalar(1.0)) throw_to(best, ThrowType::Bullet);
        else throw_to(first_read_ >= 0 ? first_read_ : 0, ThrowType::Bullet, true);
    }
    return move;
}

std::string PassPlay::read_plan() const
{
    if (is_run() || setup_.classic_qb || first_read_ < 0) return std::string();
    const PassConcept& c = pass_concept();
    std::string s = std::string(c.name) + ", " + (read_side_ > 0 ? "left" : "right") + ": " + c.read_text;
    s += std::string(" - first read ") + kSlotName[first_read_] + " (sees " + to_string(shell_read_) + ")";
    return s;
}

// #184 items 90-93 (Passing Scheme Bible Part 4; every number marked for tuning): the QB under pressure, one branch for
// both QBs. In at his breaking point (heat_panic); out once the felt heat stays under 0.35 for 0.3 s - in the pocket he
// restarts the read he was on, out of it he never goes back to the drawn reads (the scramble drill, #173, will own that).
// In it, ordered looks, not a perfect scan: the current read (its bar 0.3 m easier), the hot, the checkdowns, then his
// side nearest first, then the other side; each look costs the switch time and carries the window miss. Nothing there:
// one weighted pick - extend (a scramble lane), throw it away (not if it would be grounding) or eat it - right 90 / 80 /
// 65 / 50% by pocket presence.
bool PassPlay::pressure_mode(const ReadStep* cur)
{
    const Scalar t = w_.time();
    if (!in_pressure_) {
        if (!heat_panic()) return false;
        in_pressure_ = true;
        pressure_picked_ = false;
        calm_since_ = -1;
        // The looks.
        n_looks_ = 0;
        auto add = [&](int k) {
            if (k < 0 || k > 4 || blocking(k) || n_looks_ >= 8) return;
            for (int j = 0; j < n_looks_; ++j)
                if (looks_[std::size_t(j)] == k) return;
            looks_[std::size_t(n_looks_++)] = k;
        };
        if (cur) {
            add(read_receiver(cur->a));
            add(read_receiver(cur->b));
        }
        cur_look_end_ = n_looks_;
        add(hot_rcv_);
        const PassConcept& c = pass_concept();
        add(read_receiver(c.checkdown[0]));
        add(read_receiver(c.checkdown[1]));
        const Vec2 qp = w_.body(qb_).pos;
        const Scalar side = escape_ ? (escape_dir_.y >= 0 ? Scalar(1) : Scalar(-1)) : (qp.y >= 0 ? Scalar(1) : Scalar(-1));
        int order[5] = {0, 1, 2, 3, 4};
        auto key = [&](int k) {
            const Scalar y = w_.body(receivers_[std::size_t(k)]).pos.y;
            return (y * side >= 0 ? Scalar(0) : Scalar(1000)) + abs(y - qp.y);
        };
        std::stable_sort(order, order + 5, [&](int x, int y) { return key(x) < key(y); });
        for (int k : order) add(k);
        look_i_ = 0;
        look_at_ = t;
    } else if (felt_heat() < Scalar(0.35)) {
        if (calm_since_ < 0) calm_since_ = t;
        if (t >= calm_since_ + Scalar(0.3)) {
            in_pressure_ = false;
            if (cur && !escape_ && !scramble_) start_step(t); // back to the read he was on
            return false;
        }
    } else {
        calm_since_ = -1;
    }
    if (pressure_picked_) return true; // he picked: eating it (or on his way)
    // Out of time: a free rusher about to arrive (1.6 + 1.2 x (pocket presence - 0.75) m, the old throw-away trigger) cuts
    // the looks short - straight to the pick.
    const bool now = nearest_free_rusher() < Scalar(1.6) + Scalar(1.2) * (unit(setup_.qb.pocket) - Scalar(0.75));
    if (t < look_at_ && !now) return true; // switching
    const Scalar pr = unit(setup_.qb.progressions_r());
    while (look_i_ < n_looks_ && !now) {
        const int k = looks_[std::size_t(look_i_)];
        const Vec2 kp = w_.body(receivers_[std::size_t(k)]).pos;
        set_eyes(kp);
        const bool ready = route_ready(k) || kp.x > yards(kHotDepth);
        const Scalar sigma = max(Scalar(0.25), Scalar(0.7) + Scalar(1.6) * (Scalar(0.75) - pr));
        Scalar bar = rating_curve(setup_.qb.pocket, Scalar(1.6), Scalar(1.35), Scalar(1.0), Scalar(0.75)) + (2 * rng01() - 1) * Scalar(0.3) +
                     Scalar(1.2) * max(Scalar(0), unit(setup_.qb.throw_away) - Scalar(0.5)); // (#184 item 82; the throw-away lean's raise)
        if (look_i_ < cur_look_end_) bar -= Scalar(0.3);
        ++look_i_;
        look_at_ = t + rating_curve(setup_.qb.progressions_r(), Scalar(0.15), Scalar(0.22), Scalar(0.32), Scalar(0.42));
        if (ready && window_of(k) + normal() * sigma > bar) {
            report_.throw_reason = ThrowReason::Pressure;
            throw_to(k, ThrowType::Bullet);
            return true;
        }
        return true; // the next look waits the switch time
    }
    // Nothing there: the pick (item 93).
    pressure_picked_ = true;
    const Body& q = w_.body(qb_);
    const Vec2 dir = escape_ ? normalized_or(escape_dir_ + Vec2{1, 0}, {1, 0}) : Vec2{1, 0};
    const Vec2 spot = q.pos + dir * yards(5), mid = q.pos + dir * yards(2.5);
    const bool lane = lane_open(spot, mid);
    const Scalar spd = unit(setup_.qb.card.get(Rating::Speed, 70));
    const Scalar v[3] = {
        (lane ? Scalar(1) : Scalar(0.1)) * (Scalar(0.4) + spd) * tendency_lean(setup_.qb.scramble), // extend
        (away_would_ground() ? Scalar(0.15) : Scalar(0.9)) * (Scalar(0.6) + Scalar(0.8) * unit(setup_.qb.throw_away)), // throw it away
        Scalar(0.35),                                                                                // eat it
    };
    int pick = v[0] >= v[1] && v[0] >= v[2] ? 0 : v[1] >= v[2] ? 1 : 2;
    if (rng01() >= rating_curve(setup_.qb.pocket, Scalar(0.90), Scalar(0.80), Scalar(0.65), Scalar(0.50)))
        pick = (pick + 1 + (rng01() < Scalar(0.5) ? 1 : 0)) % 3; // the wrong one
    report_.pressure_pick = std::uint8_t(pick + 1);
    if (pick == 0) {
        scramble_ = true;
        scramble_dir_ = dir;
    } else if (pick == 1) {
        maybe_throw_away(true);
    }
    return true;
}

} // namespace fsim
