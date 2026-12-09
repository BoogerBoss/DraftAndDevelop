// Pass coverage: who each defender plays, by the call. The rules follow the research in
// reports/NFL defensive coverage review.md and reports/NFL zone defender rules.md:
//
//  - Receivers are numbered from the outside in on each side (#1, #2; the back is #3 to the side
//    he releases). A release reads "unknown" until 5 yards or 4 steps (40 ticks), then vertical,
//    out or under.
//  - Underneath zone players drop to a landmark first, then wall, carry or pass off by their job.
//    A carry turns into a man "lock" on that receiver until the job's hand-off depth.
//  - Deep players stay deeper than the deepest threat in their zone and only break on the throw.
//  - Match reads (quarters, palms, cover 3 match) are locks too: who a defender is on comes from
//    his key's release, read with his own reaction lag.
//
// Everything is decided from what each defender *sees* (positions delayed by his anticipation), in
// fixed defender order, so it stays deterministic.
#include "footballsim/curve.h"
#include "footballsim/passplay.h"
#include "footballsim/physics.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>

#include "footballsim/ball.h"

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

// Steer to a spot that is itself moving at `spot_vel`: match its motion and close the gap no faster
// than the legs can brake from (so a deep player doesn't overrun his landmark).
Vec2 steer_track(const Body& b, Vec2 spot, Vec2 spot_vel)
{
    const Scalar top = b.params.sprint_speed;
    const Scalar brake = Scalar(0.6) * b.params.max_drive_force / b.params.mass;
    const Vec2 d = spot - b.pos;
    const Scalar dist = length(d);
    Vec2 want = spot_vel;
    if (dist > Scalar(0.05)) want += d / dist * min(top, sqrt(2 * brake * dist));
    return clamp_length(want / top, Scalar(1));
}

constexpr Scalar kSideline = Scalar(24.38);   // half of 53 1/3 yards
constexpr Scalar kHash = yards(Scalar(3.08));   // NFL hashes: 70'9" in from each sideline
constexpr Scalar kNumbers = yards(Scalar(17.67)); // top of the numbers: 9 yards in from the sideline
constexpr int kClassifyTicks = 40;              // about 4 steps
// #98 look-offs: the eye lean (eye_follow).
constexpr Scalar kEyeLean = Scalar(0.35), kEyeFollowK = Scalar(2.0), kEyeFollowMin = Scalar(0.4), kEyeFollowMax = Scalar(1.7);
constexpr Scalar kThirdCushion = Scalar(7);     // the deep-third corner's cushion over #1 at the snap (yd)
constexpr Scalar kThirdDrive = Scalar(12);      // ... he drives on #1's short break at this depth or less (yd)
constexpr Scalar kZoneGap = Scalar(2.4);        // #89 A: zone coverage's pull on how far over a route he sits
constexpr Scalar kZoneBreak = Scalar(12);       // #89 A: zone coverage's ticks on the break on a throw in his zone
// #112 landmarks: how far past his area's edge a zone player reaches for a receiver - kZoneSlack + kZoneReach x (zone
// coverage - 0.75) yd (3 at 75, 3.96 at 99, 2 at 50). (Tried and dropped, 2026-12-01: hand-offs as how hard he holds the
// receiver he has, 2 x (1 + 2 x (0.75 - zone coverage)) yd - a poor zone Mike holding on made Cover 4 better, 48.8%
// complete against 59.6% with a good one: in a matching coverage holding on is right. Hand-offs come with #112's named
// rules.)
constexpr Scalar kZoneSlack = Scalar(3), kZoneReach = Scalar(4);
// #112 hand-offs: a receiver leaving one zone defender's area for the next one's (a crosser, a drag, a dig) is passed on.
// The pair can get it wrong through the two rolls a communication rule has (proposal Q4), no new one:
// - late (a lapse, concentration): the new man picks him up kHandLateTicks late (a step behind), chance kHandLate x
//   the concentration curve (x3 at 1, x1 at 10, x0.25 at 20, the game's lapse curve) x (1 + kHandZone x (0.75 - his
//   zone coverage)), at least 0;
// - bust (the passer's scheme discipline, under 75: bust_odds): the passer doesn't let him go - both take him for
//   kHandBustTicks and the passer's own area is left open.
// Once a receiver's been passed he isn't rolled again for kHandCool ticks (a match that flickers rolls once). Not on
// the defender you control (your choices are his communication).
constexpr Scalar kHandLate = Scalar(0.10), kHandZone = Scalar(2);
constexpr int kHandLateTicks = 18, kHandBustTicks = 60, kHandCool = 45;
Scalar conc_curve(int c)
{
    const Scalar x = clamp(Scalar(c), Scalar(1), Scalar(20));
    return x <= 10 ? Scalar(3) - Scalar(2) * (x - 1) / 9 : Scalar(1) - Scalar(0.75) * (x - 10) / 10;
}

bool deep_job(Job j)
{
    switch (j) {
    case Job::FreeSafety:
    case Job::DeepThird:
    case Job::PostSafety:
    case Job::DeepHalf:
    case Job::QuarterCorner:
    case Job::QuarterSafety:
    case Job::PalmsCorner:
    case Job::PalmsSafety: return true;
    default: return false;
    }
}

} // namespace

const char* to_string(Job j)
{
    static const char* names[] = {"man",        "free safety", "robber",      "deep third",   "post safety", "curl-flat",
                                  "hook",       "deep half",   "hard flat",   "middle hole",  "tampa mike",  "quarters corner",
                                  "quarters safety", "apex",   "palms corner", "palms safety", "blitz",
                                  "bracket over", "bracket in"};
    return names[static_cast<int>(j)];
}

// ---------------------------------------------------------------------------------------------
// Alignment and jobs. Defenders: 0 left corner, 1 right corner, 2 left nickel, 3 right nickel,
// 4 Mike, 5 left safety, 6 right safety. Receivers: A (left #1), B (left #2), X (right #2),
// Y (right #1), RB (#3 to the side he releases).
void PassPlay::setup_coverage(Vec2 (&spots)[7])
{
    const Vec2 base[7] = {{6, 19}, {6, -19}, {5, 9}, {5, -9}, {5, 0}, {13, 5}, {13, -5}};
    for (int i = 0; i < 7; ++i) spots[i] = base[i];
    man_.fill(-1);
    auto role = [](Job job, Scalar side, Scalar lx, Scalar ly, Scalar y0, Scalar y1, Scalar carry = 0) {
        Role r;
        r.job = job;
        r.side = side;
        r.landmark = Vec2{lx, ly} * kMetresPerYard;
        r.y_min = y0 * kMetresPerYard;
        r.y_max = y1 * kMetresPerYard;
        r.carry = carry * kMetresPerYard;
        return r;
    };
    // Single-high calls are disguised as two-high about 30% of the time (the earlier report's
    // ~30% gap between the shell shown and the coverage played); the safeties rotate at the snap.
    lean_ = rng01() < Scalar(0.5) ? Scalar(1) : Scalar(-1);
    // The formation's strength (docs/defensive-variants.md 2): the tight end's side (in-line, flexed or
    // wing: te_side); with none, the side whose two receivers are clearly better (a tie: the lean).
    // The call's side: the strength, or the other way on a weak call.
    if (setup_.personnel >= 11 && setup_.full_line) {
        strong_ = setup_.te_side > 0 ? Scalar(1) : Scalar(-1);
    } else {
        const Scalar l = receiver_quality(0) + receiver_quality(1), r = receiver_quality(2) + receiver_quality(3);
        strong_ = l > r + Scalar(0.02) ? Scalar(1) : r > l + Scalar(0.02) ? Scalar(-1) : lean_;
    }
    rot_ = setup_.side == CallSide::Weak ? -strong_ : strong_;
    report_.strong = int(strong_);
    const Scalar disguise_roll = rng01();
    disguised_ = disguise_roll < setup_.disguise;
    // A two-high call shown as single-high (Rob 2026-11-20): one safety in the middle, the other
    // rotated down into the box, both to their halves at the snap - on 0.5 x the disguise rate.
    const bool two_high = setup_.coverage == Coverage::Cover2 || setup_.coverage == Coverage::Tampa2 || setup_.coverage == Coverage::Cover4 ||
                          setup_.coverage == Coverage::Palms || setup_.coverage == Coverage::Man2 || setup_.coverage == Coverage::Cover6;
    if (two_high) disguised_ = disguise_roll < Scalar(0.5) * setup_.disguise;
    // A blitzer's lane: through the gap at (0, gap_y) yards, then at the QB. In 7-on-7 there's no
    // line to blitz through: he spies the middle as a robber instead.
    auto blitz = [&](int i, Scalar gap_y, Vec2 spot) {
        spots[i] = spot;
        roles_[std::size_t(i)] = setup_.full_line ? role(Job::Blitz, gap_y >= 0 ? 1 : -1, 0, gap_y, gap_y - 1, gap_y + 1)
                                                  : role(Job::Robber, 0, 8, 0, -8, 8, 12);
    };

    switch (setup_.coverage) {
    case Coverage::Cover0: {
        // Everyone on a man, no help (docs/defensive-variants.md 4.1): the corners on the #1s, press or 6
        // off with inside leverage (no help means take away the inside, never trail); the call says who
        // else comes besides the four down linemen, and whoever is left mans up the slots and the back.
        //  Safeties: both safeties - one through the A gap, one off the edge.
        //  DoubleA: the Mike and a second linebacker (the one over the tight end, else the other; with
        //   none, the left safety) through both A gaps; the safeties cover.
        //  NickelEdge: a nickel off the edge on the call's side (a defensive back if one's there) and the
        //   Mike through the A gap on that side - an overload; the safeties cover.
        // Whoever has the back rushes once the back stays in to block (protection(): the hug / green dog).
        const Cover0Call v = setup_.cover0;
        report_.cover0 = v;
        int r0 = 5, r1 = 6;
        Scalar g0 = lean_ * Scalar(1), g1 = -lean_ * Scalar(5.5);
        Vec2 a0{4.5, lean_ * Scalar(2)}, a1{5, -lean_ * Scalar(6)};
        if (v == Cover0Call::DoubleA) {
            int second = -1;
            if (lb_[2] && lb_[3]) second = te_ >= 0 && setup_.te_side < 0 ? 3 : 2;
            else if (lb_[2]) second = 2;
            else if (lb_[3]) second = 3;
            else second = 5;
            r0 = 4;
            r1 = second;
            const Scalar s1 = second == 3 ? Scalar(-1) : second == 2 ? Scalar(1) : -lean_;
            g0 = -s1 * Scalar(0.9);
            g1 = s1 * Scalar(0.9);
            a0 = {4.5, -s1 * Scalar(1.5)};
            a1 = {4.5, s1 * Scalar(1.5)};
        } else if (v == Cover0Call::NickelEdge) {
            const Scalar s = rot_;
            int n = s > 0 ? 2 : 3;
            if (lb_[std::size_t(n)] && !lb_[std::size_t(5 - n)]) n = 5 - n; // the defensive back, if he's on the other side
            const Scalar ns = n == 2 ? Scalar(1) : Scalar(-1);
            r0 = 4;
            r1 = n;
            g0 = ns * Scalar(1);
            g1 = ns * Scalar(5.5);
            a0 = {4.5, ns * Scalar(1.5)};
            a1 = {4.5, ns * Scalar(7)};
            report_.rotate = int(ns);
        }
        // Who covers whom: the corners on the #1s, then the slots and the back from whoever is left,
        // each by a preference order (the man on his side first).
        man_ = {0, 3, -1, -1, -1, -1, -1};
        const int pref[3][5] = {{2, 5, 4, 6, 3}, {3, 6, 4, 5, 2}, {4, 6, 5, 2, 3}};
        const int recv[3] = {1, 2, 4};
        for (int q = 0; q < 3; ++q)
            for (int i : pref[q]) {
                if (i == r0 || i == r1 || man_[std::size_t(i)] >= 0) continue;
                man_[std::size_t(i)] = recv[q];
                break;
            }
        for (int i = 0; i < 7; ++i) {
            const int k = man_[std::size_t(i)];
            if (k < 0) continue;
            roles_[std::size_t(i)] = role(Job::Man, 0, 0, 0, 0, 0);
            const Vec2 rs = start_[std::size_t(k)] / kMetresPerYard;
            const Scalar out = rs.y >= 0 ? Scalar(1) : Scalar(-1);
            ManTech& m = man_tech_[std::size_t(i)];
            m.press = i < 4 && k != 4 ? rng01() < Scalar(0.5) : false;
            const Scalar depth = m.press ? Scalar(1) : (i < 2 ? Scalar(6) : Scalar(5));
            spots[i] = k == 4 ? Vec2{5, 0} : Vec2{rs.x + depth, rs.y - out * Scalar(0.7)};
            m.cushion0 = yards(spots[i].x - rs.x);
            m.phase = m.press ? ManPhase::Run : ManPhase::Read;
        }
        blitz(r0, g0, a0);
        blitz(r1, g1, a1);
        break;
    }
    case Coverage::FireZone: {
        // Cover 3 behind it, the Mike through the A gap; the weak safety rotates down to the hook
        // (three under: seam-flat, hook, seam-flat; three deep).
        spots[0] = {7.5, 19};
        spots[1] = {7.5, -19};
        spots[2] = {5, 10};
        spots[3] = {5, -10};
        spots[5] = disguised_ ? Vec2{13, 9} : Vec2{13, 2};
        spots[6] = disguised_ ? Vec2{13, -9} : Vec2{9, -4};
        roles_[0] = role(Job::DeepThird, 1, 15, 16.2, 6, 26);
        roles_[1] = role(Job::DeepThird, -1, 15, -16.2, -26, -6);
        roles_[2] = role(Job::CurlFlat, 1, 12, 16, 8, 27, 13);
        roles_[3] = role(Job::CurlFlat, -1, 12, -16, -27, -8, 13);
        roles_[6] = role(Job::Hook, 0, 10, 0, -10, 10, 12);
        roles_[5] = role(Job::PostSafety, 0, 19, 0, -12, 12);
        blitz(4, lean_ * Scalar(1), {4.5, lean_ * Scalar(1.5)});
        break;
    }
    case Coverage::Cover1:
    case Coverage::Man2: {
        // Man: corners on #1, nickels on the slots, the Mike on the back. Corners press about 40%
        // of the time (NGS: 30-50% for outside corners), nickels about 20%. Cover 1 plays from an
        // outside shade (funnel inside to the help) 7-8 yards off; 2-Man presses or sits 5-7 off
        // and trails, with two deep halves over the top.
        const bool two = setup_.coverage == Coverage::Man2;
        man_ = {0, 3, 1, 2, 4, -1, -1};
        for (int i = 0; i < 5; ++i) {
            roles_[std::size_t(i)] = role(Job::Man, 0, 0, 0, 0, 0);
            const int k = man_[std::size_t(i)];
            const Vec2 rs = start_[std::size_t(k)] / kMetresPerYard;
            const Scalar out = rs.y >= 0 ? Scalar(1) : Scalar(-1);
            ManTech& m = man_tech_[std::size_t(i)];
            m.press = i < 2 ? rng01() < Scalar(0.4) : (i < 4 ? rng01() < Scalar(0.2) : false);
            const Scalar off = i < 2 ? (two ? Scalar(6) : Scalar(7.5)) : (i < 4 ? Scalar(6.5) : Scalar(5));
            const Scalar depth = m.press ? Scalar(1) : off;
            const Scalar shade = i == 4 ? Scalar(0) : (two ? -out * Scalar(0.5) : out * Scalar(0.7));
            spots[i] = {rs.x + depth, rs.y + shade};
            if (i == 4) spots[i] = {5, 0};
            m.cushion0 = yards(spots[i].x - rs.x);
            m.phase = m.press || two ? ManPhase::Run : ManPhase::Read;
        }
        if (two) {
            spots[5] = {13, 9};
            spots[6] = {13, -9};
            roles_[5] = role(Job::DeepHalf, 1, 17, 10.5, -1, 26);
            roles_[6] = role(Job::DeepHalf, -1, 17, -10.5, -26, 1);
            break;
        }
        spots[5] = disguised_ ? Vec2{13, 9} : Vec2{13, 0};
        spots[6] = disguised_ ? Vec2{13, -9} : Vec2{8, -2};
        roles_[5] = role(Job::FreeSafety, 0, 16, 0, -14, 14);
        roles_[6] = role(Job::Robber, 0, 9, 0, -8, 8, 12);
        // Cover 1 robber blitz: five rush, still a free safety over the top.
        if (setup_.blitz) blitz(6, -lean_ * Scalar(2.5), {6, -lean_ * Scalar(3)});
        // Cover 1 Rat (#34 round 4, Rob 2026-11-21): the box safety takes the in-line tight end in man (off 5
        // yd, inside shade) - with none, the back - and the linebacker who had him is the rat, sitting in the
        // low middle (6 yd, carrying crossers to 8).
        if (!setup_.blitz && setup_.cover1 == Cover1Call::Rat) {
            int lb = -1, man = -1;
            for (int i = 2; i < 4 && te_ >= 0; ++i)
                if (man_[std::size_t(i)] == te_) {
                    lb = i;
                    man = te_;
                }
            if (lb < 0) {
                lb = 4;
                man = man_[4];
            }
            if (man >= 0) {
                man_[std::size_t(6)] = man;
                man_[std::size_t(lb)] = -1;
                roles_[6] = role(Job::Man, 0, 0, 0, 0, 0);
                roles_[std::size_t(lb)] = role(Job::Robber, 0, 6, 0, -6, 6, 8);
                const Vec2 rs = start_[std::size_t(man)] / kMetresPerYard;
                const Scalar out = rs.y >= 0 ? Scalar(1) : Scalar(-1);
                spots[6] = man == 4 ? Vec2{8, rs.y} : Vec2{rs.x + 5, rs.y - out * Scalar(0.7)}; // on the back: from the robber's depth
                ManTech& m = man_tech_[6];
                m = ManTech{};
                m.cushion0 = yards(spots[6].x - rs.x);
                m.phase = ManPhase::Read;
                report_.cover1 = Cover1Call::Rat;
            }
        }
        break;
    }
    case Coverage::Cover3:
    case Coverage::Cover3Match: {
        // Three deep, four under, the box safety rotated down on the call's side s (docs/defensive-
        // variants.md 4.3; the strength by default). The variant says who has what on that side:
        //  Buzz: the box safety drops to the hook on side s, the slot defenders have the curl-flats;
        //  Sky: the box safety has the curl-flat on side s (and the run force), that side's slot
        //   defender drops to the hook;
        //  Cloud: side s's corner squats in the flat (the force), the box safety takes his deep third
        //   (the alley, late) and the slot defender there plays the hook-curl from the box.
        // The Mike has the hook away from s; the other safety is the post safety.
        const Scalar carry = setup_.coverage == Coverage::Cover3Match ? 15 : 11;
        const Scalar s = rot_;
        const Cover3Call v = setup_.cover3;
        report_.cover3 = v;
        report_.rotate = int(s);
        const int ns = s > 0 ? 2 : 3; // the slot defender on the rotation side
        const int cs = s > 0 ? 0 : 1; // the corner on the rotation side
        auto hook = [&](Scalar h) { return role(Job::Hook, h, 10, h * 4, h > 0 ? -1 : -10, h > 0 ? 10 : 1, 12); };
        spots[0] = {7.5, 19};
        spots[1] = {7.5, -19};
        spots[2] = {5, 10};
        spots[3] = {5, -10};
        spots[5] = disguised_ ? Vec2{13, -s * 9} : Vec2{13, -s * 2};
        roles_[0] = role(Job::DeepThird, 1, 15, 16.2, 6, 26);
        roles_[1] = role(Job::DeepThird, -1, 15, -16.2, -26, -6);
        roles_[2] = role(Job::CurlFlat, 1, 12, 16, 8, 27, carry);
        roles_[3] = role(Job::CurlFlat, -1, 12, -16, -27, -8, carry);
        roles_[4] = hook(-s);
        roles_[5] = role(Job::PostSafety, 0, 19, 0, -12, 12);
        int hooker = 6; // the hook player on side s (the creeper's middle hook)
        if (v == Cover3Call::Sky) {
            roles_[6] = role(Job::CurlFlat, s, 12, s * 16, s > 0 ? 8 : -27, s > 0 ? 27 : -8, carry);
            roles_[std::size_t(ns)] = hook(s);
            spots[6] = disguised_ ? Vec2{13, s * 9} : Vec2{8, s * 8};
            hooker = ns;
        } else if (v == Cover3Call::Cloud) {
            roles_[std::size_t(cs)] = role(Job::HardFlat, s, 6, s * 18, s > 0 ? 10 : -27, s > 0 ? 27 : -10, 10);
            spots[cs] = {4, s * Scalar(19.7)};
            roles_[6] = role(Job::DeepThird, s, 15, s * 16.2, s > 0 ? 6 : -26, s > 0 ? 26 : -6);
            roles_[std::size_t(ns)] = role(Job::Hook, s, 10, s * 5, s > 0 ? 0 : -15, s > 0 ? 15 : 0, 11); // hook-curl, from the box
            spots[6] = disguised_ ? Vec2{13, s * 9} : Vec2{10, s * 9};
            hooker = ns;
        } else {
            roles_[6] = hook(s);
            spots[6] = disguised_ ? Vec2{13, s * 9} : Vec2{8, s * 4}; // rotated down into the box (11 4.2)
        }
        if (setup_.creeper && setup_.full_line) {
            // Mike creeper (13 8.1): the Mike rushes through the lean-side B gap, side s's hook player
            // takes the middle; the lean-side end drops into the hook / curl window (pressure.cpp).
            blitz(4, lean_ * Scalar(2.3), {4.5, lean_ * Scalar(1.5)});
            roles_[std::size_t(hooker)] = role(Job::Hook, 0, 10, 0, -10, 10, 12);
        }
        break;
    }
    case Coverage::Cover2:
    case Coverage::Tampa2: {
        const bool tampa = setup_.coverage == Coverage::Tampa2;
        spots[0] = {4, 19.7};
        spots[1] = {4, -19.7};
        spots[2] = {5, 8.5};
        spots[3] = {5, -8.5};
        spots[5] = {14, 10};
        spots[6] = {14, -10};
        roles_[0] = role(Job::HardFlat, 1, 6, 18, 10, 27, 10);
        roles_[1] = role(Job::HardFlat, -1, 6, -18, -27, -10, 10);
        roles_[2] = role(Job::Hook, 1, 11, 10.5, 2, 17, 11);   // hook-curl: hash to numbers
        roles_[3] = role(Job::Hook, -1, 11, -10.5, -17, -2, 11);
        roles_[4] = tampa ? role(Job::TampaMike, 0, 12, 0, -7, 7, 20) : role(Job::MiddleHole, 0, 10, 0, -7, 7, 11);
        roles_[5] = role(Job::DeepHalf, 1, 18, tampa ? 15 : 10.5, tampa ? 3 : -1, 26);
        roles_[6] = role(Job::DeepHalf, -1, 18, tampa ? -15 : -10.5, -26, tampa ? -3 : 1);
        break;
    }
    case Coverage::Cover6: {
        // Split field (docs/defensive-variants.md 4.6): quarters on side q, Cover 2 on the other. q is
        // the call's side - strong: Cover 6 (quarter-quarter-half), weak: Cover 8 (half-quarter-quarter).
        //  Quarters side: the corner reads #1 (MOD), the slot defender is the apex, the safety reads #2.
        //  Half side: the corner squats in the flat, the slot defender plays the hook-curl, the safety a
        //  deep half. The Mike has the middle hook. Both safeties show the same two-high shell.
        const Scalar q = rot_, h = -q;
        report_.rotate = int(q);
        const int cq = q > 0 ? 0 : 1, ch = 1 - cq;
        const int nq = q > 0 ? 2 : 3, nh = 5 - nq;
        const int sq = q > 0 ? 5 : 6, sh = 11 - sq;
        spots[cq] = {8, q * Scalar(19.5)};
        spots[ch] = {4, h * Scalar(19.7)};
        spots[nq] = {5, q * Scalar(9.5)};
        spots[nh] = {5, h * Scalar(8.5)};
        spots[4] = {5, 0};
        spots[sq] = {Scalar(12.5), q * 9}; // the same shell both sides: the safeties don't tip the split
        spots[sh] = {Scalar(12.5), h * 9};
        roles_[std::size_t(cq)] = role(Job::QuarterCorner, q, 14, q * 16, q > 0 ? 8 : -26, q > 0 ? 26 : -8);
        roles_[std::size_t(nq)] = role(Job::Apex, q, 8, q * 13, q > 0 ? 6 : -26, q > 0 ? 26 : -6, 8);
        roles_[std::size_t(sq)] = role(Job::QuarterSafety, q, 13, q * 7, q > 0 ? -2 : -20, q > 0 ? 20 : 2);
        roles_[std::size_t(ch)] = role(Job::HardFlat, h, 6, h * 18, h > 0 ? 10 : -27, h > 0 ? 27 : -10, 10);
        roles_[std::size_t(nh)] = role(Job::Hook, h, 11, h * Scalar(10.5), h > 0 ? 2 : -17, h > 0 ? 17 : -2, 11); // hook-curl
        roles_[std::size_t(sh)] = role(Job::DeepHalf, h, 18, h * Scalar(10.5), h > 0 ? -1 : -26, h > 0 ? 26 : 1);
        roles_[4] = role(Job::Hook, 0, 9, 0, -9, 9, 12);
        break;
    }
    case Coverage::Cover4:
    case Coverage::Palms: {
        const bool palms = setup_.coverage == Coverage::Palms;
        spots[0] = {palms ? 7.0 : 8.0, 19.5};
        spots[1] = {palms ? 7.0 : 8.0, -19.5};
        spots[2] = {5, 9.5};
        spots[3] = {5, -9.5};
        spots[4] = {5, 0};
        spots[5] = {11, 7};
        spots[6] = {11, -7};
        roles_[0] = role(palms ? Job::PalmsCorner : Job::QuarterCorner, 1, 14, 16, 8, 26);
        roles_[1] = role(palms ? Job::PalmsCorner : Job::QuarterCorner, -1, 14, -16, -26, -8);
        roles_[2] = role(Job::Apex, 1, 8, 13, 6, 26, 8);
        roles_[3] = role(Job::Apex, -1, 8, -13, -26, -6, 8);
        roles_[4] = role(Job::Hook, 0, 9, 0, -9, 9, 12);
        roles_[5] = role(palms ? Job::PalmsSafety : Job::QuarterSafety, 1, 13, 7, -2, 20);
        roles_[6] = role(palms ? Job::PalmsSafety : Job::QuarterSafety, -1, 13, -7, -20, 2);
        break;
    }
    }

    // A base-package linebacker (Rob 2026-11-18; T) lines up in the box over the tight end or on the
    // fullback's side, 4.5 yd deep and 4 yd across (quarters' apex 6.5 across, the overhang), and
    // drops to his zone from there; in man he's on his man already. He reads run like the zone
    // player he is (T: reading it like the Mike, 0.3 s, he ran down runs from 12 personnel at 3.75
    // a carry against Cover 3; like his zone, 4.1 - 10 personnel 4.55, 11 4.3, 21 4.4).
    for (int k : {2, 3}) {
        if (!lb_[std::size_t(k)]) continue;
        const Job j = roles_[std::size_t(k)].job;
        if (j == Job::Man || j == Job::Blitz) continue;
        const Scalar wide = j == Job::Apex ? Scalar(6.5) : Scalar(4); // quarters' apex: the overhang outside the tight end
        spots[k] = {4.5, k == 2 ? wide : -wide};
    }

    // Bracket: double one receiver (docs/coverage-next.md item 2). Outside (#1): over/under - his
    // man plays trail underneath and a safety caps him. Slot or back in Cover 1: in/out - his man
    // takes outside leverage and the robber sits on his inside breaks.
    const int bk = setup_.bracket;
    if (bk >= 0 && bk < 5 && (setup_.coverage == Coverage::Cover1 || setup_.coverage == Coverage::Man2)) {
        int mine = -1;
        for (int i = 0; i < 7; ++i) mine = man_[std::size_t(i)] == bk ? i : mine;
        const bool outside = bk == 0 || bk == 3;
        const Scalar bside = start_[std::size_t(bk)].y >= 0 ? Scalar(1) : Scalar(-1);
        if (mine >= 0) {
            ManTech& m = man_tech_[std::size_t(mine)];
            m.bracketed = true;
            if (outside || setup_.coverage == Coverage::Man2) {
                // With a safety over the top he can press and trail: get hands on him, ride his hip.
                const Vec2 rs = start_[std::size_t(bk)] / kMetresPerYard;
                m.press = true;
                spots[mine] = {rs.x + 1, rs.y - bside * Scalar(0.5)};
                m.cushion0 = yards(1);
                m.phase = ManPhase::Run;
            }
        }
        if (setup_.coverage == Coverage::Man2) {
            // The half safety to his side caps him; the other takes the deep middle.
            const int cap = bside > 0 ? 5 : 6, other = bside > 0 ? 6 : 5;
            roles_[std::size_t(cap)] = role(Job::BracketOver, bside, 16, bside * 10, -26, 26);
            roles_[std::size_t(other)] = role(Job::FreeSafety, 0, 16, 0, -14, 14);
            spots[other] = {13, bside * -3};
        } else if (outside || roles_[6].job != Job::Robber) {
            // The free safety cheats toward him and caps him: the middle of the field is open now.
            roles_[5] = role(Job::BracketOver, bside, 16, bside * 12, -26, 26);
            spots[5] = {13, bside * (outside ? 9 : 5)};
        } else {
            roles_[6] = role(Job::BracketIn, bside, 9, start_[std::size_t(bk)].y / kMetresPerYard - bside * 2, -14, 14, 14);
            spots[6] = {8, start_[std::size_t(bk)].y / kMetresPerYard - bside * 2.5};
        }
    }

    // Man alignment on a man in the backfield or on the line (Rob 2026-11-20): never on the offence's
    // side of the ball. A fullback (or anyone 1.5+ yd off the line) can't be pressed - his man sits
    // at linebacker depth, 4 yd off the ball at least; nobody lines up closer than half a yard. (T: pressed
    // a yard off the fullback, the Cover 0 defender started inside the line and came free every time.)
    for (int i = 0; i < 7; ++i) {
        const int k = man_[std::size_t(i)];
        if (k < 0 || roles_[std::size_t(i)].job != Job::Man) continue;
        const Vec2 rs = start_[std::size_t(k)] / kMetresPerYard;
        ManTech& m = man_tech_[std::size_t(i)];
        if (rs.x < Scalar(-1.5)) {
            if (m.press) m.phase = ManPhase::Read;
            m.press = false;
            spots[i].x = max(spots[i].x, Scalar(4));
        }
        spots[i].x = max(spots[i].x, Scalar(0.5));
        m.cushion0 = yards(spots[i].x - rs.x);
    }
    // The zone exchange (Rob 2026-11-20; passes): the edge on the call's side - the lean side, or the
    // odd front's stand-up outside linebacker - drops into the underneath zone of the defender on his
    // side (slot 2 left, 3 right: a curl-flat, hook-curl or apex), who shows his coverage and blitzes
    // off the edge (a yard outside where the end lined up). Not with a creeper or in 7-on-7.
    exchange_dl_ = exchange_def_ = -1;
    if (setup_.exotic == Exotic::ZoneExchange && setup_.full_line && setup_.run < 0 && !setup_.creeper) {
        const Scalar side = setup_.front == Front::Odd ? Scalar(1) : lean_;
        const int j = side > 0 ? 2 : 3;
        const Job jj = roles_[std::size_t(j)].job;
        if (jj == Job::CurlFlat || jj == Job::Hook || jj == Job::Apex) {
            exchange_role_ = roles_[std::size_t(j)];
            exchange_dl_ = side > 0 ? 0 : 3;
            exchange_def_ = j;
            blitz(j, side * Scalar(6), spots[j]);
            report_.exchange = true;
        }
    }
    // A two-high call shown as single-high: the safety on the lean side sits in the middle, the
    // other is down in the box at 8 yd (as Cover 3's rotated safety).
    if (two_high && disguised_) {
        spots[5] = {13, lean_ * Scalar(2)};
        spots[6] = {8, -lean_ * Scalar(4)};
    }
    // The mug look (Rob 2026-11-20; R: 13 8.1-8.2): defenders walked up into the A gaps at 1.5 yd
    // showing pressure - one (a single mug) or two (a double mug). What comes from it depends on the
    // call - the protection can't tell:
    //  Cover 3 / 3 Match: single - the Mike bails; double - the Mike and the weak hook, both bail;
    //  the fire zone: single - the Mike, who blitzes; double - plus the weak safety, who bails;
    //  Cover 0: single - the A-gap safety, rushing; double - plus the Mike (on the back);
    //  the two-high calls: single only - the Mike, bailing.
    // A bailing mug takes a show step at the snap (half a yard forward, 0.2 s), then drops.
    mug_.fill(false);
    if (setup_.mug != MugLook::None && setup_.full_line && !setup_.creeper) {
        const bool two = setup_.mug == MugLook::Double;
        auto mug_at = [&](int i, Scalar s) {
            spots[i] = {1.5, s * Scalar(1.0)};
            mug_[std::size_t(i)] = true;
        };
        switch (setup_.coverage) {
        case Coverage::Cover3:
        case Coverage::Cover3Match:
            mug_at(4, two ? lean_ : Scalar(0));
            if (two)
                for (int i : {6, 2, 3}) // the hook player on the rotation side (Buzz: the box safety; Sky / Cloud: the slot defender)
                    if (roles_[std::size_t(i)].job == Job::Hook) {
                        mug_at(i, -lean_);
                        break;
                    }
            break;
        case Coverage::FireZone:
            mug_at(4, lean_);
            if (two) mug_at(6, -lean_);
            break;
        case Coverage::Cover0: {
            // Single: an A-gap blitzer; double: the other A-gap blitzer, else the man on the back.
            int first = -1, second = -1;
            for (int i : {5, 4, 6, 2, 3})
                if (roles_[std::size_t(i)].job == Job::Blitz && abs(roles_[std::size_t(i)].landmark.y) < yards(2)) {
                    if (first < 0) first = i;
                    else if (second < 0) second = i;
                }
            for (int i = 0; i < 7; ++i)
                if (second < 0 && i != first && man_[std::size_t(i)] == 4) second = i;
            auto gap_side = [&](int i) {
                const Scalar y = roles_[std::size_t(i)].landmark.y;
                return y > 0 ? Scalar(1) : y < 0 ? Scalar(-1) : lean_;
            };
            const Scalar fs = first >= 0 ? gap_side(first) : lean_;
            if (first >= 0) mug_at(first, fs);
            if (two && second >= 0) mug_at(second, roles_[std::size_t(second)].job == Job::Blitz ? gap_side(second) : -fs);
            break;
        }
        case Coverage::Cover2:
        case Coverage::Tampa2:
        case Coverage::Cover4:
        case Coverage::Palms:
        case Coverage::Cover6:
            mug_at(4, Scalar(0));
            break;
        default: break;
        }
        int n = 0;
        for (bool m : mug_) n += m ? 1 : 0;
        report_.mugged = n >= 2 ? MugLook::Double : n == 1 ? MugLook::Single : MugLook::None;
    }
    // Press-bail: Cover 3's corners show press on #1 (a yard off, inside shade) and bail to their
    // thirds at the snap.
    if (setup_.press_bail && (setup_.coverage == Coverage::Cover3 || setup_.coverage == Coverage::Cover3Match)) {
        for (int i = 0; i < 2; ++i) {
            const Vec2 rs = start_[std::size_t(i == 0 ? 0 : 3)] / kMetresPerYard;
            spots[i] = {rs.x + 1, rs.y - (rs.y >= 0 ? Scalar(0.5) : Scalar(-0.5))};
        }
        report_.press_bail = true;
    }

    lock_.fill(-1);
    lever_.fill(Leverage::None);
    read_.fill(Release::Unknown);
    zone_match_.fill(-1);
    jam_until_.fill(0);
}

int PassPlay::zone_match(int defender) const
{
    const auto d = static_cast<std::size_t>(defender);
    return lock_[d] >= 0 ? lock_[d] : zone_match_[d];
}

// ---------------------------------------------------------------------------------------------
// Reading receivers.
Vec2 PassPlay::seen_vel(BodyId id, int lag) const { return (seen(id, lag) - seen(id, lag + 4)) / (4 * kTickDt); }

Scalar PassPlay::side_of(int k, int lag) const
{
    if (k < 2) return 1;
    if (k < 4) return -1;
    return seen(receivers_[4], lag).y >= 0 ? Scalar(1) : Scalar(-1); // the back: where he is
}

int PassPlay::number(Scalar side, int n, int lag) const
{
    if (n == 1) return side > 0 ? 0 : 3;
    if (n == 2) return side > 0 ? 1 : 2;
    if (side_of(4, lag) == side || side == 0) return 4;
    return -1;
}

Release PassPlay::stem(int k, int lag) const
{
    const BodyId rid = receivers_[std::size_t(k)];
    const Vec2 p = seen(rid, lag);
    const Vec2 v = seen_vel(rid, lag);
    const Scalar gained = p.x - start_[std::size_t(k)].x;
    if (gained < yards(5) && static_cast<int>(w_.tick()) - lag < kClassifyTicks) return Release::Unknown;
    const Scalar out = k == 4 ? side_of(4, lag) : (start_[std::size_t(k)].y >= 0 ? Scalar(1) : Scalar(-1));
    const Scalar speed = length(v);
    if (speed < Scalar(1.5)) return p.x > yards(8) ? Release::Vertical : Release::Under; // settled
    const Scalar lateral = v.y * out;
    if (lateral > Scalar(0.8) * v.x) return Release::Out;
    if (-lateral > Scalar(0.8) * v.x) return Release::Under;
    return v.x > 0 ? Release::Vertical : Release::Under;
}

// Past `depth` and still running downfield.
bool PassPlay::going_deep(int k, int lag, Scalar depth) const
{
    const BodyId rid = receivers_[std::size_t(k)];
    const Vec2 p = seen(rid, lag);
    const Vec2 v = seen_vel(rid, lag);
    return p.x >= depth && v.x > 2 && v.x > Scalar(1.2) * abs(v.y);
}

// ---------------------------------------------------------------------------------------------
// The reads: each tick, who is locked on whom. Underneath players first (a seam they carry is
// one the post safety doesn't need to), then the deep players.
void PassPlay::read_coverage()
{
    prev_lock_ = lock_;
    prev_lever_ = lever_;
    prev_match_ = zone_match_;
    lock_.fill(-1);
    lever_.fill(Leverage::None);
    auto taken = [&](int k) {
        for (int j = 0; j < 7; ++j) {
            if (lock_[std::size_t(j)] == k) return true;
        }
        return false;
    };
    // Was he on k last tick with this kind of lock (a carry is not a flat assignment)?
    auto had = [&](int i, int k, std::initializer_list<Leverage> kinds) {
        if (prev_lock_[std::size_t(i)] != k) return false;
        for (Leverage l : kinds) if (prev_lever_[std::size_t(i)] == l) return true;
        return false;
    };
    auto lock = [&](int i, int k, Leverage l) {
        if (k < 0) return;
        lock_[std::size_t(i)] = k;
        lever_[std::size_t(i)] = l;
    };

    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i < 7; ++i) {
            const Role& r = roles_[std::size_t(i)];
            if (r.job == Job::Man) {
                // Trail in 2-Man, and under an over-the-top bracket; otherwise off-man cushion.
                const int k = man_[std::size_t(i)];
                const bool capped = man_tech_[std::size_t(i)].bracketed && (k == 0 || k == 3 || setup_.coverage == Coverage::Man2);
                if (pass == 0) lock(i, k, setup_.coverage == Coverage::Man2 || capped ? Leverage::Trail : Leverage::Cushion);
                continue;
            }
            if (r.job == Job::Blitz) continue;
            if (r.job == Job::BracketOver || r.job == Job::BracketIn) {
                if (pass != 0) continue;
                // Help on the doubled man (sharing him with his man defender).
                const int k = setup_.bracket;
                const int lag = defender_lag(i);
                if (r.job == Job::BracketOver) {
                    lock(i, k, Leverage::Over);
                } else {
                    const Release rel = stem(k, lag);
                    if (rel != Release::Out && seen(receivers_[std::size_t(k)], lag).x < yards(14)) lock(i, k, Leverage::UnderInside);
                }
                continue;
            }
            if (deep_job(r.job) != (pass == 1)) continue;
            const int lag = defender_lag(i);
            const Body& d = w_.body(defenders_[std::size_t(i)]);
            const int n1 = number(r.side, 1, lag), n2 = number(r.side, 2, lag), n3 = number(r.side, 3, lag);

            switch (r.job) {
            case Job::HardFlat: {
                // Flat first: the first receiver to show to the flat on his side gets driven on,
                // unless he has already sunk too deep to get there.
                if (d.pos.x > yards(10)) break;
                for (int k : {n2, n3}) {
                    if (k < 0 || taken(k)) continue;
                    const Vec2 p = seen(receivers_[std::size_t(k)], lag);
                    if (stem(k, lag) == Release::Out && p.x < yards(8)) {
                        lock(i, k, Leverage::Drive);
                        break;
                    }
                }
                break;
            }
            case Job::CurlFlat: {
                // Carry #2 up the seam (outside-under) to the hand-off depth. In the match call
                // he also mans #2 to the flat; on an inside break ("under") he lets him go.
                if (n2 < 0 || taken(n2)) break;
                const Vec2 p = seen(receivers_[std::size_t(n2)], lag);
                const Release rel = stem(n2, lag);
                const bool match = r.carry > yards(12);
                const bool carrying = had(i, n2, {Leverage::UnderOutside}) && rel != Release::Under;
                // Smash: #1 sits short while #2 runs the corner - leave #2 to the corner and hunt #1
                // (man in the match call, soft in spot-drop: curl first, the hitch is conceded).
                if (n1 >= 0 && !taken(n1) && rel == Release::Vertical && stem(n1, lag) == Release::Under &&
                    seen(receivers_[std::size_t(n1)], lag).x < yards(8)) {
                    lock(i, n1, match ? Leverage::Drive : Leverage::Soft);
                    break;
                }
                if ((carrying || rel == Release::Vertical || going_deep(n2, lag, yards(3))) && p.x < r.carry) {
                    lock(i, n2, Leverage::UnderOutside);
                    break;
                }
                // Not carrying: he's the flat player. The first of #2/#3 to show to the flat is
                // his - softly in spot-drop (stay over it, rally on the catch), man in the match.
                for (int k : {n2, n3}) {
                    if (k < 0 || taken(k)) continue;
                    if ((had(i, k, {Leverage::Soft, Leverage::Drive}) || stem(k, lag) == Release::Out) && seen(receivers_[std::size_t(k)], lag).x < yards(8)) {
                        lock(i, k, match ? Leverage::Drive : Leverage::Soft);
                        break;
                    }
                }
                break;
            }
            case Job::Hook: {
                // Match #3 (the back) to his side through his vertical or crossing release. In
                // the match calls he also carries him through to the flat ("final 3 through");
                // in spot-drop zone a back in the flat belongs to the flat player.
                const int k = r.side == 0 ? 4 : n3;
                if (k < 0 || taken(k)) break;
                const Vec2 p = seen(receivers_[std::size_t(k)], lag);
                const Release rel = stem(k, lag);
                const bool kept = had(i, k, {Leverage::UnderInside});
                const bool match = setup_.coverage == Coverage::Cover3Match || setup_.coverage == Coverage::Cover4 ||
                                   setup_.coverage == Coverage::Palms || setup_.coverage == Coverage::Cover6;
                if (rel != Release::Unknown && p.x < r.carry &&
                    (kept || rel == Release::Vertical || rel == Release::Under || (match && rel == Release::Out)))
                    lock(i, k, Leverage::UnderInside);
                break;
            }
            case Job::TampaMike: {
                // Tempo drop: run with an inside vertical that threatens the deep middle (inside
                // trail) to safety depth; otherwise settle at 12 and rob.
                // He opens to one side (his lean) and runs with the inside vertical there.
                int best = -1;
                Scalar best_score = -1e9;
                for (int k = 0; k < 5; ++k) {
                    if (taken(k)) continue;
                    const Vec2 p = seen(receivers_[std::size_t(k)], lag);
                    const bool kept = had(i, k, {Leverage::UnderInside}) && abs(p.y) < yards(12);
                    if (!(kept || (abs(p.y) < yards(10) && going_deep(k, lag, yards(5)))) || p.x >= r.carry) continue;
                    const Scalar score = (kept ? yards(100) : 0) + p.x + (p.y * lean_ > 0 ? yards(4) : 0);
                    if (score > best_score) {
                        best = k;
                        best_score = score;
                    }
                }
                lock(i, best, Leverage::UnderInside);
                break;
            }
            case Job::Apex: {
                // Wall #2, don't carry him; man the first receiver to the flat (#2 or #3).
                for (int k : {n2, n3}) {
                    if (k < 0 || taken(k)) continue;
                    if ((had(i, k, {Leverage::Soft, Leverage::Drive}) || stem(k, lag) == Release::Out) && seen(receivers_[std::size_t(k)], lag).x < yards(8)) {
                        lock(i, k, Leverage::Drive);
                        break;
                    }
                }
                break;
            }
            case Job::QuarterCorner: {
                // MOD: man on #1 while he's vertical; once he breaks short or inside, zone off to
                // the deep quarter.
                const Release rel = stem(n1, lag);
                const Vec2 p = seen(receivers_[std::size_t(n1)], lag);
                if (!taken(n1) && (rel == Release::Unknown || rel == Release::Vertical || (rel == Release::Out && p.x > yards(9))))
                    lock(i, n1, Leverage::Over);
                break;
            }
            case Job::QuarterSafety: {
                // #2 vertical past 7 yards: lock him. #2 out or under: eyes to #1 and rob his
                // inside break.
                if (n2 >= 0 && !taken(n2) && (had(i, n2, {Leverage::Over}) || going_deep(n2, lag, yards(7)))) {
                    lock(i, n2, Leverage::Over);
                } else if (n2 >= 0 && stem(n2, lag) != Release::Unknown && !taken(n1) && stem(n1, lag) == Release::Under &&
                           seen(receivers_[std::size_t(n1)], lag).x > yards(8)) {
                    lock(i, n1, Leverage::Over);
                }
                break;
            }
            case Job::PalmsCorner:
            case Job::PalmsSafety: {
                // The corner reads #2 at 4 steps / 5 yards and the call is fixed from then on:
                // out -> corner traps #2, safety caps #1; vertical -> corner stays on #1, safety
                // locks #2; inside -> corner on #1, safety helps deep and robs #1 inside.
                Release& rd = read_[std::size_t(i)];
                if (rd == Release::Unknown && n2 >= 0) rd = stem(n2, lag);
                const bool corner = r.job == Job::PalmsCorner;
                if (corner) {
                    if (rd == Release::Out && !taken(n2)) lock(i, n2, Leverage::Drive);
                    else if (!taken(n1)) lock(i, n1, Leverage::Over);
                } else {
                    if (rd == Release::Out && !taken(n1)) lock(i, n1, Leverage::Over);
                    else if (rd == Release::Vertical && !taken(n2)) lock(i, n2, Leverage::Over);
                }
                break;
            }
            default: break;
            }
        }
    }
}

// A zone player's spot as the routes declare: a hook player expands to the curl when #2 to his
// side goes to the flat (wall #2, then hook-to-curl); the curl-flat player judges his area from
// between the curl and the flat.
constexpr Scalar kRouteReact = 0; // #184 item 153: 1 switches route running's share of the defender's reaction back on

Vec2 PassPlay::anchor(int i, int lag) const { return anchor_raw(i, lag) + landmark_err_[std::size_t(i)]; }

Vec2 PassPlay::anchor_raw(int i, int lag) const
{
    const Role& z = roles_[std::size_t(i)];
    if (z.job == Job::CurlFlat) return {yards(8), z.side * yards(18)};
    if (z.job == Job::Hook && z.side != 0) {
        const int k2 = number(z.side, 2, lag);
        if (k2 >= 0 && stem(k2, lag) == Release::Out) return {z.landmark.x, z.side * yards(10)};
    }
    return z.landmark;
}

// ---------------------------------------------------------------------------------------------
// The downfield contest's constants (#89 T3-28/29; PassPlay::squeeze, below).
constexpr Scalar kSqueezeCap = Scalar(0.93), kSqueezeNear = Scalar(1.6), kSqueezeVertical = Scalar(0.7), kSqueezeBase = Scalar(0.4), kSqueezeSlope = Scalar(1.5);
constexpr int kSqueezeEvery = 30;
// The sideline pin (#89 T3-29): a squeeze won with the receiver within kPinZone of his sideline and the defender on his
// inside pins him there - no room to stack or fade: his speed cap tightens to kPinCap (the catch point's cost: passplay.cpp).
constexpr Scalar kPinZone = Scalar(9 * 0.9144), kPinCap = Scalar(0.88), kPinSideline = Scalar(24.38);

// Man technique, each tick before the throw: the jam at the line, the pedal and the hip turn, and
// the reaction to the break. These are what cost a man defender ground (reports/NFL man coverage
// technique.md, parameters graded C and tuned against the measured separation).
void PassPlay::man_technique()
{
    const int tick = static_cast<int>(w_.tick());
    if (phase_ != PlayPhase::Dropback) {
        for (int i = 0; i < 7; ++i) w_.set_speed_scale(defenders_[std::size_t(i)], 1);
        for (int k = 0; k < 5; ++k) {
            if (jam_until_[std::size_t(k)] > 0) w_.set_speed_scale(receivers_[std::size_t(k)], 1);
        }
        jam_until_.fill(0);
        // A receiver squeezed as the ball goes up stays squeezed to the catch point (the hand fight goes on); the
        // catch (start_carry) frees everyone.
        if (phase_ == PlayPhase::BallInAir) return;
        for (int k = 0; k < 5; ++k)
            if (squeeze_by_[std::size_t(k)] >= 0) w_.set_speed_scale(receivers_[std::size_t(k)], 1);
        squeeze_by_.fill(-1);
        pinned_.fill(false);
        return;
    }
    for (int i = 0; i < 7; ++i) {
        if (roles_[std::size_t(i)].job != Job::Man || lock_[std::size_t(i)] < 0) continue;
        ManTech& m = man_tech_[std::size_t(i)];
        const int k = lock_[std::size_t(i)];
        const BodyId did = defenders_[std::size_t(i)], rid = receivers_[std::size_t(k)];
        const Body& d = w_.body(did);
        const Body& r = w_.body(rid);
        const SkillRatings& dr = setup_.defenders[std::size_t(i)];
        const SkillRatings& rr = setup_.receivers[std::size_t(k)];
        const Scalar aw = unit(dr.anticipation), route = unit(rr.routes_r(route_class(k))); // #89 C: his route's depth
        const Scalar fw = unit(dr.footwork_r()), flip = unit(dr.flip_r()); // #89 A: split from man coverage
        const Scalar rel = unit(rr.release);
        const int lag = defender_lag(i);
        // #34 fix pass: 33 - 36 x (flip hips - 0.75) ticks - 42 poor (60), 33 average, 24 elite (was 48 - 20 x mc: 36 / 33 / 28).
        // #89 A: flip hips (was man coverage).
        const int turn_ticks = static_cast<int>(std::lround(33 - 36 * (flip - Scalar(0.75))));
        // #184 item 67: the miss - a random direction, on average 0.1 / 0.3 / 0.55 / 0.8 yd by man coverage, re-rolled at
        // the release and at each break; he eases to it over about 0.3 s.
        auto roll_miss = [&]() {
            const Scalar avg = yards(rating_curve(dr.man_coverage, Scalar(0.1), Scalar(0.3), Scalar(0.55), Scalar(0.8)));
            const Scalar ang = rng01() * Scalar(6.2831853), mag = avg * (Scalar(0.5) + rng01());
            m.miss_to = Vec2{std::cos(ang), std::sin(ang)} * mag;
        };
        if (!m.miss_rolled) {
            m.miss_rolled = true;
            roll_miss();
        }
        m.miss_now += (m.miss_to - m.miss_now) * (Scalar(1) / 18);

        // The jam: one contest when the release reaches him. A win holds the receiver up (about
        // half a yard at 1.5 s for an average corner, 1.3 for an elite one); a whiff leaves the
        // defender turned around for 0.3-0.5 s - a 2-4 yard head start.
        if (m.press && !m.contested) {
            if (length(r.pos - d.pos) < Scalar(1.6) && tick >= 4) {
                m.contested = true;
                const Scalar pr = unit(dr.press);
                // #184 item 157: one five-outcome contest - corner beaten / clean / solid / jammed / rerouted - by his release
                // against a 75 presser (15 / 14 / 45 / 22 / 4% at 99 ... 0.3 / 1 / 22 / 48 / 29 at 30), shifted by the
                // presser (his press over 75 off the release); delays 0 / 0 / 0.1 / 0.3 / 0.4 s; the whiff keeps its 2-4
                // yd head start.
                const int eff = rr.release - (dr.press - 75);
                const Scalar pb = rating_curve(eff, Scalar(0.15), Scalar(0.04), Scalar(0.008), Scalar(0.003));
                const Scalar pc = rating_curve(eff, Scalar(0.14), Scalar(0.07), Scalar(0.03), Scalar(0.01));
                const Scalar ps = rating_curve(eff, Scalar(0.45), Scalar(0.40), Scalar(0.30), Scalar(0.22));
                const Scalar pj = rating_curve(eff, Scalar(0.22), Scalar(0.37), Scalar(0.46), Scalar(0.48));
                const Scalar pre_ = rating_curve(eff, Scalar(0.04), Scalar(0.12), Scalar(0.20), Scalar(0.29));
                const Scalar roll_r = rng01() * (pb + pc + ps + pj + pre_);
                (void)rel;
                if (roll_r < pb) {
                    m.slow_until = tick + 18 + static_cast<int>(std::lround(12 * (1 - pr)));
                    report_.release_outcome[std::size_t(k)] = 1;
                } else {
                    const int out_k = roll_r < pb + pc ? 2 : roll_r < pb + pc + ps ? 3 : roll_r < pb + pc + ps + pj ? 4 : 5;
                    const int delay = out_k == 2 ? 0 : out_k == 3 ? 6 : out_k == 4 ? 18 : 24;
                    report_.release_outcome[std::size_t(k)] = out_k;
                    if (delay > 0) jam_until_[std::size_t(k)] = tick + delay;
                    m.phase = ManPhase::Turn;
                    m.phase_until = tick + turn_ticks / 2; // opens with the release
                }
            } else if (tick > 40) {
                m.contested = true; // never got hands on him
            }
        }

        // Off man: read steps, then a pedal at 60% of his speed, then the hip turn when the
        // cushion breaks (3.5 yards) or the receiver is past 7 yards at speed.
        const Vec2 rp = seen(rid, lag);
        const Vec2 rv = seen_vel(rid, lag);
        const Scalar gap = d.pos.x - rp.x;
        const Scalar gained = rp.x - start_[std::size_t(k)].x;
        switch (m.phase) {
        case ManPhase::Read:
            if (tick >= 14 + reaction_lag_u(aw)) m.phase = ManPhase::Pedal; // #184 item 34: fixed 14 ticks + his lag
            break;
        case ManPhase::Pedal:
            if (gap <= yards(3.5) || (gained > yards(7) && length(rv) > Scalar(0.85) * r.params.sprint_speed)) {
                m.phase = ManPhase::Turn;
                m.phase_until = tick + turn_ticks;
            }
            break;
        case ManPhase::Turn:
            if (tick >= m.phase_until) m.phase = ManPhase::Run;
            break;
        case ManPhase::Run: break;
        }

        // The break: when his man's heading swings more than 30 degrees, he keeps running the old
        // line for his reaction time (plus a wasted step now and then) before he plants and drives.
        const Scalar speed = length(rv);
        if (tick >= m.react_until && speed > Scalar(2.5)) {
            const Vec2 now = rv / speed;
            if (length(m.dir) > Scalar(0.5) && dot(now, m.dir) < Scalar(0.866)) {
                // With his perception lag this totals about 17 ticks for a poor cover man, 12 for an
                // average one and 6 for an elite one (report: 21 / 15 / 9 including the plant).
                // #34 fix pass: route running x16 ticks (was x6) and it forces the bucket step too.
                // #34 fix pass: 5.5 - 24 x (anticipation - 0.75) + 16 x (his route running - 0.75) (was
                // 16 - 14 x anticipation + 6 x (route - 0.75)); the bucket step 0.2 - 1.0 x (coverage footwork -
                // 0.75) + 0.6 x (route - 0.75) (#89 A: footwork, was man coverage).
                // #184 item 34: read once (the lag above); the plant and drive is coverage footwork against route running.
                // #184 item 153: route running's terms dormant (kRouteReact 0; the code kept to switch on).
                int react = static_cast<int>(std::lround(Scalar(5.5) - 24 * (fw - Scalar(0.75)) + 16 * kRouteReact * (route - Scalar(0.75))));
                if (rng01() < clamp(Scalar(0.2) - Scalar(1.0) * (fw - Scalar(0.75)) + Scalar(0.6) * kRouteReact * (route - Scalar(0.75)), Scalar(0.03), Scalar(0.5))) react += 7; // bucket step
                // A break toward the side he's shading (inside for trail, outside for a Cover 1
                // corner) runs into his leverage: he's already on that track.
                const Scalar toward = (d.pos.y - rp.y) * now.y;
                if (toward > 0) react /= 2;
                m.break_tick = tick;
                m.react_until = tick + std::max(react, 2);
                m.react_from = rp;
                m.react_vel = m.dir * speed;
                roll_miss(); // #184 item 67: a new miss at each break
            } else {
                m.dir = now;
            }
        }

        rubs(i, k, lag);
        squeeze(i, k, m, tick);

        // Speed: pedalling and turning are slower than running; driving forward is full speed.
        Scalar scale = 1;
        const bool backward = d.vel.x > Scalar(0.5);
        if ((m.phase == ManPhase::Read || m.phase == ManPhase::Pedal) && backward) scale = Scalar(0.5) + Scalar(0.15) * fw; // #89 A: footwork
        if (m.phase == ManPhase::Turn) scale = Scalar(0.5);
        if (tick < m.slow_until) scale = Scalar(0.4);
        w_.set_speed_scale(did, scale);
    }
    // The squeeze (#89 T3-28/29): while the man defender wins it, the receiver runs no faster than kSqueezeCap of him.
    for (int k = 0; k < 5; ++k) {
        const int by = squeeze_by_[std::size_t(k)];
        pinned_[std::size_t(k)] = false;
        if (by < 0 || jam_until_[std::size_t(k)] > 0) continue;
        const Body& d = w_.body(defenders_[std::size_t(by)]);
        const Body& r = w_.body(receivers_[std::size_t(k)]);
        const bool pin = abs(r.pos.y) > kPinSideline - kPinZone && abs(d.pos.y) < abs(r.pos.y) && d.pos.y * r.pos.y >= 0; // inside him, his side
        pinned_[std::size_t(k)] = pin;
        w_.set_speed_scale(receivers_[std::size_t(k)], min(Scalar(1), (pin ? kPinCap : kSqueezeCap) * d.params.sprint_speed / r.params.sprint_speed));
    }
    for (int k = 0; k < 5; ++k) {
        if (jam_until_[std::size_t(k)] == 0) continue;
        const bool held = tick < jam_until_[std::size_t(k)];
        w_.set_speed_scale(receivers_[std::size_t(k)], held ? Scalar(0.05) : Scalar(1)); // hands on him: held up
        if (!held) jam_until_[std::size_t(k)] = 0;
    }
}

// The downfield contest (#89 T3-28/29; rulebook 7): a man defender running with his man on a vertical - in his Run phase,
// within kSqueezeNear m of him, not more than 1 m behind, the receiver going downfield at kSqueezeVertical of his top
// speed - fights him for the track every kSqueezeEvery ticks. He wins with chance kSqueezeBase + kSqueezeSlope x
// (route squeeze - 0.75) - kSqueezeSlope x (the receiver's hand fighting - 0.75), within 0.05-0.9; won, the receiver's
// top speed is capped at kSqueezeCap of the defender's speed now (riding him costs him a step; at least 4 m/s) until the next contest, the break, the throw or the two come apart. A
// defender whose route squeeze isn't supplied never contests (as before).
void PassPlay::squeeze(int i, int k, const ManTech& m, int tick)
{
    const SkillRatings& dr = setup_.defenders[std::size_t(i)];
    int& by = squeeze_by_[std::size_t(k)];
    if (dr.route_squeeze < 0) {
        if (by == i) {
            by = -1;
            w_.set_speed_scale(receivers_[std::size_t(k)], 1);
        }
        return;
    }
    const Body& d = w_.body(defenders_[std::size_t(i)]);
    const Body& r = w_.body(receivers_[std::size_t(k)]);
    const bool on = m.phase == ManPhase::Run && tick >= m.react_until && length(r.pos - d.pos) < kSqueezeNear && d.pos.x > r.pos.x - 1 &&
                    r.vel.x > kSqueezeVertical * r.params.sprint_speed;
    if (!on) {
        if (by == i) {
            by = -1;
            w_.set_speed_scale(receivers_[std::size_t(k)], 1);
        }
        return;
    }
    if (by >= 0 && by != i) return; // another man has him
    if (tick < squeeze_roll_[std::size_t(k)]) return;
    squeeze_roll_[std::size_t(k)] = tick + kSqueezeEvery;
    const Scalar p = clamp(kSqueezeBase + kSqueezeSlope * (unit(dr.route_squeeze) - Scalar(0.75)) - kSqueezeSlope * (unit(setup_.receivers[std::size_t(k)].hand_r()) - Scalar(0.75)),
                           Scalar(0.05), Scalar(0.9));
    if (rng01() < p) {
        by = i;
        ++report_.squeezes;
        rode_by_[std::size_t(k)] = i; // (#89 T3-29: the pin reads it)
        rode_tick_[std::size_t(k)] = tick;
    } else if (by == i) {
        by = -1;
        w_.set_speed_scale(receivers_[std::size_t(k)], 1);
    }
}

// Zone defenders without a lock divide the receivers in their areas: every (defender, receiver)
// pair where the receiver is in the defender's lane and depth band, best pairs first, one each.
void PassPlay::assign_zone_matches()
{
    zone_match_.fill(-1);
    struct Pair {
        Scalar cost;
        int d, r;
    };
    std::array<bool, 5> taken{};
    for (int i = 0; i < 7; ++i) {
        if (lock_[std::size_t(i)] >= 0) taken[std::size_t(lock_[std::size_t(i)])] = true;
    }
    const int tick = static_cast<int>(w_.tick());
    std::vector<Pair> pairs;
    for (int i = 0; i < 7; ++i) {
        const Role& z = roles_[std::size_t(i)];
        if (z.job == Job::Man || deep_job(z.job) || lock_[std::size_t(i)] >= 0) continue;
        if (tick < hand_bust_until_[std::size_t(i)]) { // #112: a busted hand-off - he's still on the man he should have passed
            zone_match_[std::size_t(i)] = hand_bust_k_[std::size_t(i)];
            continue;
        }
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        const int lag = defender_lag(i);
        const Vec2 home = anchor(i, lag);
        const Scalar widen = home.y - z.landmark.y; // how far his area has shifted
        const Scalar slack = zone_slack(i);
        for (int k = 0; k < 5; ++k) {
            if (taken[std::size_t(k)]) continue;
            const BodyId rid = receivers_[std::size_t(k)];
            const Vec2 rp = seen(rid, lag);
            const Vec2 rv = seen_vel(rid, lag);
            if (rp.y < z.y_min + min(widen, Scalar(0)) - slack || rp.y > z.y_max + max(widen, Scalar(0)) + slack) continue;
            if (rp.x < -yards(6) || rp.x > yards(15)) continue; // a swing behind the line counts too
            // A vertical past his hand-off depth belongs to the deep players.
            const bool vertical = rv.x > Scalar(5) && abs(rv.y) < rv.x;
            if (vertical && rp.x > z.carry) continue;
            // Who's in the heart of your area matters more than who's nearest you.
            Scalar cost = Scalar(0.7) * length(rp - home) + Scalar(0.3) * length(rp - d.pos);
            if (prev_match_[std::size_t(i)] == k) cost -= yards(2); // stay with your man unless it's clearly wrong
            pairs.push_back({cost, i, k});
        }
    }
    std::stable_sort(pairs.begin(), pairs.end(), [](const Pair& a, const Pair& b) { return a.cost < b.cost; });
    for (const Pair& p : pairs) {
        if (zone_match_[std::size_t(p.d)] >= 0 || taken[std::size_t(p.r)]) continue;
        zone_match_[std::size_t(p.d)] = p.r;
        taken[std::size_t(p.r)] = true;
    }
    roll_handoffs();
}

void PassPlay::roll_handoffs()
{
    const int tick = static_cast<int>(w_.tick());
    for (int i = 0; i < 7; ++i) {
        const int k = zone_match_[std::size_t(i)];
        if (k < 0 || prev_match_[std::size_t(i)] == k || tick < hand_cool_[std::size_t(k)]) continue;
        // Who had him: a zone defender (no lock now) whose match he was last tick.
        int j = -1;
        for (int q = 0; q < 7; ++q)
            if (q != i && prev_match_[std::size_t(q)] == k && lock_[std::size_t(q)] < 0 && zone_match_[std::size_t(q)] != k) j = q;
        if (j < 0) continue;
        hand_cool_[std::size_t(k)] = tick + kHandCool;
        ++report_.handoffs;
        const bool mine_i = user_live_ && defenders_[std::size_t(i)] == user_def_, mine_j = user_live_ && defenders_[std::size_t(j)] == user_def_;
        const SkillRatings& ri = setup_.defenders[std::size_t(i)];
        const SkillRatings& rj = setup_.defenders[std::size_t(j)];
        if (!mine_j && rng01() < scheme_bust_odds(rj.scheme_r())) {
            hand_bust_until_[std::size_t(j)] = tick + kHandBustTicks;
            hand_bust_k_[std::size_t(j)] = k;
            zone_match_[std::size_t(j)] = k;
            ++report_.handoff_bust;
        }
        // #184 item 139: concentration no longer read (kHandLate is the rate it gave at 10).
        if (!mine_i && rng01() < kHandLate * max(Scalar(0), 1 + kHandZone * (Scalar(0.75) - unit(ri.zone_r())))) {
            hand_late_until_[std::size_t(i)] = tick + kHandLateTicks;
            ++report_.handoff_late;
        }
    }
}

// ---------------------------------------------------------------------------------------------
// Where each defender wants to be.
Vec2 PassPlay::lock_target(int i, int lag) const
{
    const int k = lock_[std::size_t(i)];
    const BodyId rid = receivers_[std::size_t(k)];
    Vec2 p = seen(rid, lag);
    Vec2 v = seen_vel(rid, lag);
    const Scalar out = p.y >= 0 ? Scalar(1) : Scalar(-1); // toward his sideline
    // A man defender who hasn't reacted to the break yet is still playing the old line.
    const ManTech& m = man_tech_[std::size_t(i)];
    const int tick = static_cast<int>(w_.tick());
    if (roles_[std::size_t(i)].job == Job::Man && tick < m.react_until && m.break_tick >= 0) {
        p = m.react_from + m.react_vel * (static_cast<Scalar>(tick - m.break_tick) * kTickDt);
        v = m.react_vel;
    }
    // Through a rub: over the crossing (deeper) or under it, until he's past the traffic.
    Vec2 rub_offset;
    if (roles_[std::size_t(i)].job == Job::Man && m.rub_side != 0 && tick < m.rub_until) rub_offset = {static_cast<Scalar>(m.rub_side) * yards(1.5), 0};
    switch (lever_[std::size_t(i)]) {
    case Leverage::Cushion: {
        // Off man: a cushion that shrinks as the receiver eats it up. Cover 1 shades outside and
        // funnels him inside to the help.
        const Scalar c0 = max(m.cushion0, yards(1.5));
        Scalar cushion = clamp(c0 - Scalar(0.7) * (p.x - start_[std::size_t(k)].x), Scalar(0.6), c0);
        // A route that has gone flat or come back (flat, out, hitch, curl, drag): plant and drive.
        if (length(v) > Scalar(1) && v.x < Scalar(0.6) * abs(v.y) && p.x < yards(12)) cushion = Scalar(0.6);
        if (length(v) <= Scalar(1) && p.x - start_[std::size_t(k)].x > yards(2)) cushion = Scalar(0.6);
        // Outside shade in Cover 1 (funnel to the help) and under an in/out bracket; inside
        // everywhere else (Cover 0 has no help: take the inside away).
        const bool outside = (setup_.coverage == Coverage::Cover1 && k != 4) || m.bracketed;
        const Scalar shade = outside ? out * Scalar(0.6) : -out * Scalar(0.5);
        // #184 item 67: his miss; toward the receiver it's an overrun (level or past), never tighter than the ideal.
        Vec2 miss = m.miss_now;
        if (miss.x < 0) miss.x -= cushion;
        Vec2 t = p + v * Scalar(0.25) + Vec2{cushion, shade} + miss + rub_offset;
        if (length(t - p) < Scalar(0.7)) t = p + normalized_or(t - p, {1, 0}) * Scalar(0.7);
        return t;
    }
    case Leverage::Trail: {
        // Trail: a yard under him (toward the line) on his inside hip, so in-breakers run into him;
        // the safety owns over the top.
        // From an off alignment he holds his depth and lets the receiver come to him first.
        // #89 A: how close he trails is his man coverage: x(1 + 1 x (0.75 - man coverage)) of a yard, 0.6-1.4.
        // #184 item 67: one ideal for the call - 3/4 yd under on his inside hip - and his miss off it (was the trail depth by
        // man coverage); a miss toward the receiver puts him level or past, never tighter; at least 0.7 m between them.
        const Scalar under = yards(0.75);
        Vec2 miss = m.miss_now;
        if (miss.x > 0) miss.x += under;
        Vec2 t = p + v * Scalar(0.25) + Vec2{-under, -out * yards(0.5)} + miss;
        if (length(t - p) < Scalar(0.7)) t = p + normalized_or(t - p, {-1, 0}) * Scalar(0.7);
        t.x = max(t.x, start_[std::size_t(k)].x + m.cushion0 - yards(2));
        return t + rub_offset;
    }
    case Leverage::UnderOutside: return p + v * Scalar(0.25) + Vec2{Scalar(-0.3), out * Scalar(0.5)};
    case Leverage::UnderInside: return p + v * Scalar(0.25) + Vec2{Scalar(-0.3), -out * Scalar(0.5)};
    case Leverage::Over: {
        // On top and inside; the cushion closes as he runs, but never under a yard and a half.
        const Scalar cushion = clamp(yards(6) - Scalar(0.6) * (p.x - start_[std::size_t(k)].x), yards(1.5), yards(6));
        Vec2 t = p + v * Scalar(0.3) + Vec2{cushion, -out * Scalar(0.6)};
        // The safety capping a bracket stays over the top: never comes down under 12 yards, and
        // sits on top of him (not inside: the corner underneath has the inside).
        if (roles_[std::size_t(i)].job == Job::BracketOver) {
            t = p + v * Scalar(0.4) + Vec2{max(cushion, yards(3)), 0};
            t.x = max(t.x, yards(12));
        }
        return t;
    }
    case Leverage::Drive: {
        const Vec2 qb = w_.body(qb_).pos;
        return p + v * Scalar(0.35) + normalized_or(qb - p, {-1, 0}) * Scalar(0.6) + Vec2{0, -out * Scalar(0.3)};
    }
    case Leverage::Soft: {
        // Over the top and inside of a shallow route, a few yards off: the catch is conceded,
        // the yards after it aren't.
        return p + v * Scalar(0.3) + Vec2{yards(2.5), -out * yards(1)};
    }
    case Leverage::None: break;
    }
    return p;
}

// #98 look-offs (Rob 2026-11-30): a defender reading the QB's eyes moves kEyeLean of the way toward where he looks
// (at most 4 yd deep, 3 yd underneath), times this: 1 + kEyeFollowK x (0.75 - play recognition), within
// [kEyeFollowMin, kEyeFollowMax] - x0.52 at 99 (a sharp safety stays home), x1.7 at 40 (a raw one drifts). Was a
// fixed 0.35 for everyone (= 75 now).
Scalar PassPlay::eye_follow(int i) const
{
    const Scalar pr = unit(setup_.defenders[std::size_t(i)].play_recognition);
    // #184 item 88: while he stares a read down, the eye-follow x1.5 (placeholder).
    return clamp(Scalar(1) + kEyeFollowK * (Scalar(0.75) - pr), kEyeFollowMin, kEyeFollowMax) * (staring() ? Scalar(1.5) : Scalar(1));
}

// #112: the curl-flat and apex players play by leverage rules (section 4: over the top of #2's stem, walling #2); the
// generic zone pieces - how tight he sits, how far he reaches - pulled a good one off them (the slot defender at 95
// against 55: Cover 3 +0.45 yards a dropback, Cover 4 +0.51), so for them those stay fixed.
bool PassPlay::zone_leverage_job(Job j) { return j == Job::CurlFlat || j == Job::Apex; }

// #112 landmarks: how far past his area's edge he reaches (kZoneSlack + kZoneReach x (zone coverage - 0.75) yd).
Scalar PassPlay::zone_slack(int i) const
{
    if (zone_leverage_job(roles_[std::size_t(i)].job)) return yards(kZoneSlack); // (#112: his leverage rules, as the gap)
    return yards(max(Scalar(0.5), kZoneSlack + kZoneReach * (unit(setup_.defenders[std::size_t(i)].zone_r()) - Scalar(0.75))));
}

// Deep players: deeper than the deepest threat in the zone, positioned between threats by rule.
Vec2 PassPlay::deep_target(int i, int lag) const
{
    const Role& r = roles_[std::size_t(i)];
    struct Threat {
        Vec2 p;     // where he is (as seen)
        Scalar lead; // where he'll be in half a second: deep players bail early enough to stay on top
        int k;
    };
    // Receivers inside the band [y0, y1] that are past `from` or running deep past `vertical_at`.
    auto threats = [&](Scalar y0, Scalar y1, Scalar from, Scalar vertical_at, bool skip_locked) {
        std::vector<Threat> out;
        for (int k = 0; k < 5; ++k) {
            if (skip_locked) {
                bool carried = false;
                for (int j = 0; j < 7; ++j) carried = carried || (j != i && lock_[std::size_t(j)] == k);
                if (carried) continue;
            }
            const Vec2 p = seen(receivers_[std::size_t(k)], lag);
            if (p.y < y0 || p.y > y1) continue;
            const Scalar vx = seen_vel(receivers_[std::size_t(k)], lag).x;
            if (p.x >= from || going_deep(k, lag, vertical_at)) out.push_back({p, p.x + max(vx, Scalar(0)) * Scalar(0.6), k});
        }
        std::stable_sort(out.begin(), out.end(), [](const Threat& a, const Threat& b) { return a.p.x > b.p.x; });
        return out;
    };
    const Scalar s = r.side;
    // The middle-of-the-field safety reads the quarterback: he leans toward where he's looking
    // (what a look-off exploits).
    // #98: how far he follows them reads his play recognition (eye_follow: x1 at 75).
    const Scalar follow = eye_follow(i);
    auto eye_lean = [&](Vec2 tgt) {
        const Vec2 eyes = seen_eyes(lag);
        if (eyes.x > yards(6)) tgt.y += clamp((eyes.y - tgt.y) * kEyeLean * follow, -yards(4) * follow, yards(4) * follow);
        return tgt;
    };

    switch (r.job) {
    case Job::DeepThird: {
        // Everything vertical in his third: split two verticals favouring #1 (the outside one),
        // funnel inside breaks to the post safety (his lane stops at the seam).
        // Depth comes from every vertical in or near his third (a #2 stem that may break out to
        // the corner included); width favours #1, since the post safety owns the seam.
        // Pass timing (2026-11-23; reports/NFL zone defender rules.md, the Cover 3 corner): he keeps a
        // cushion over #1 - kThirdCushion at the snap, closing to 2 yd as #1 runs at him - instead of
        // bailing straight to 12 yd; and he drives on #1's short break (an out, hitch or curl at
        // kThirdDrive yd or less) when no other vertical threatens the outside of his third.
        const int k1 = number(s, 1, lag);
        if (k1 >= 0 && w_.time() > Scalar(0.4)) {
            const Vec2 p = seen(receivers_[std::size_t(k1)], lag);
            const Vec2 v = seen_vel(receivers_[std::size_t(k1)], lag);
            const Scalar sp = length(v);
            const bool short_break = s * p.y >= yards(7) && p.x >= yards(3) && p.x <= yards(kThirdDrive) &&
                                     (sp < Scalar(1.5) || v.x < -Scalar(0.5) || (v.x < Scalar(0.6) * abs(v.y) && v.y * s > -Scalar(0.5)));
            bool other = false;
            for (int k = 0; k < 5; ++k) {
                if (k == k1) continue;
                const Vec2 q = seen(receivers_[std::size_t(k)], lag);
                other = other || (s * q.y >= yards(12) && (q.x >= yards(9) || going_deep(k, lag, yards(5))));
            }
            if (short_break && !other) return p + v * Scalar(0.35) + Vec2{yards(1), 0};
        }
        const auto th = s > 0 ? threats(yards(7), kSideline, yards(9), yards(5), false)
                              : threats(-kSideline, -yards(7), yards(9), yards(5), false);
        if (th.empty()) {
            // Nobody deep yet: keep the cushion over #1 (he is the vertical threat until he isn't).
            if (k1 < 0) return r.landmark;
            const Vec2 p = seen(receivers_[std::size_t(k1)], lag);
            const Scalar run = max(Scalar(0), p.x - start_[std::size_t(k1)].x);
            const Scalar cushion = clamp(yards(kThirdCushion) - Scalar(0.6) * run, yards(2), yards(kThirdCushion));
            const Scalar vx = max(seen_vel(receivers_[std::size_t(k1)], lag).x, Scalar(0));
            const Scalar depth = min(max(p.x + vx * Scalar(0.6) + cushion, yards(7)), r.landmark.x);
            return {depth, r.landmark.y + (p.y - r.landmark.y) * Scalar(0.5)};
        }
        Vec2 tgt{max(th[0].lead + yards(2), yards(12)), th[0].p.y};
        if (th.size() >= 2) {
            const Vec2 outer = abs(th[0].p.y) > abs(th[1].p.y) ? th[0].p : th[1].p;
            const Vec2 inner = abs(th[0].p.y) > abs(th[1].p.y) ? th[1].p : th[0].p;
            tgt.y = Scalar(0.75) * outer.y + Scalar(0.25) * inner.y;
        }
        tgt.y = s > 0 ? clamp(tgt.y, yards(6), kSideline - 1) : clamp(tgt.y, -kSideline + 1, -yards(6));
        return tgt;
    }
    case Job::PostSafety: {
        // Middle third, leaning 60/40 to one seam. With one seam carried underneath he takes the
        // other; with both carried he's over the top of both; with neither (spot-drop against
        // four verticals) he stays between them on his lean and one of them is open by design.
        const auto all = threats(-yards(13), yards(13), yards(12), yards(9), false);
        const auto free = threats(-yards(13), yards(13), yards(12), yards(9), true);
        const Scalar lean_y = lean_ * yards(1.8);
        if (all.empty()) return eye_lean({r.landmark.x, lean_y});
        Vec2 tgt{max(yards(18), all[0].lead + yards(3)), clamp(all[0].p.y, -yards(10), yards(10))};
        if (free.size() == 1 && all.size() >= 2) {
            tgt.y = clamp(free[0].p.y, -yards(10), yards(10)); // take the uncarried seam
        } else if (all.size() >= 2) {
            const Vec2 a = all[0].p, b = all[1].p;
            const bool a_lean = a.y * lean_ >= b.y * lean_;
            const Vec2 on = a_lean ? a : b, off = a_lean ? b : a;
            tgt.y = clamp(Scalar(0.6) * on.y + Scalar(0.4) * off.y, -yards(6), yards(6));
        }
        return eye_lean(tgt);
    }
    case Job::DeepHalf: {
        // Deep half: over a single threat, split two (biased to #1 outside), work 15 -> 18,
        // between the hash and the top of the numbers.
        const Scalar inner = s > 0 ? r.y_min : r.y_max; // the edge toward the middle
        // A seam the Tampa Mike runs with still counts: the Mike is under it, the safety over it.
        const auto th = s > 0 ? threats(inner - yards(1), kSideline, yards(14), yards(8), false)
                              : threats(-kSideline, inner + yards(1), yards(14), yards(8), false);
        Vec2 tgt = r.landmark;
        if (!th.empty()) {
            tgt = {max(yards(18), th[0].lead + yards(2.5)), th[0].p.y};
            if (th.size() >= 2) {
                const Vec2 outer = abs(th[0].p.y) > abs(th[1].p.y) ? th[0].p : th[1].p;
                const Vec2 innr = abs(th[0].p.y) > abs(th[1].p.y) ? th[1].p : th[0].p;
                // With the Tampa Mike running under the inner one, he favours the outside go.
                bool mike_under = false;
                const int inner_k = abs(th[0].p.y) > abs(th[1].p.y) ? th[1].k : th[0].k;
                for (int j = 0; j < 7; ++j)
                    mike_under = mike_under || (roles_[std::size_t(j)].job == Job::TampaMike && lock_[std::size_t(j)] == inner_k);
                const Scalar w_out = mike_under ? Scalar(0.8) : Scalar(0.55);
                tgt.y = w_out * outer.y + (1 - w_out) * innr.y;
                tgt.y = s > 0 ? clamp(tgt.y, kHash, kNumbers) : clamp(tgt.y, -kNumbers, -kHash);
            }
        }
        tgt.y = clamp(tgt.y, r.y_min, r.y_max);
        // Work from the alignment toward 18 over the first second rather than bailing flat out.
        return tgt;
    }
    case Job::FreeSafety: {
        // Lone post: never declares before the throw; drifts toward the deepest inside threat.
        const auto th = threats(-yards(14), yards(14), yards(12), yards(9), true);
        if (th.empty()) return eye_lean(r.landmark);
        return eye_lean({max(yards(16), th[0].lead + yards(3)), clamp(Scalar(0.4) * th[0].p.y, -yards(6), yards(6))});
    }
    case Job::QuarterCorner:
    case Job::QuarterSafety:
    case Job::PalmsCorner:
    case Job::PalmsSafety: {
        // Not locked: zone off to his deep quarter, over the deepest threat in it.
        const Scalar y0 = s > 0 ? (r.job == Job::QuarterCorner || r.job == Job::PalmsCorner ? yards(8) : -yards(2)) : -kSideline;
        const Scalar y1 = s > 0 ? kSideline : (r.job == Job::QuarterCorner || r.job == Job::PalmsCorner ? -yards(8) : yards(2));
        const auto th = threats(y0, y1, yards(12), yards(8), true);
        if (th.empty()) return r.landmark;
        return {max(yards(12), th[0].lead + yards(2)), clamp(th[0].p.y, y0, y1)};
    }
    default: break;
    }
    return r.landmark;
}

// Underneath zone players without a lock.
Vec2 PassPlay::zone_target(int i, int lag) const
{
    const Role& z = roles_[std::size_t(i)];
    const Scalar t = w_.time();
    const Scalar s = z.side;
    const Vec2 qb = w_.body(qb_).pos;

    // At the line: the hard-flat corner sits on #1's outside shoulder and turns him inside; the
    // apex walls #2's inside release; the curl-flat player reroutes #2 if he's within reach.
    if (t < Scalar(0.5)) {
        if (z.job == Job::HardFlat) {
            const Vec2 p = seen(receivers_[std::size_t(number(s, 1, lag))], lag);
            if (p.x < yards(5)) return p + Vec2{yards(1), s * Scalar(0.5)};
        } else if (z.job == Job::Apex) {
            const Vec2 p = seen(receivers_[std::size_t(number(s, 2, lag))], lag);
            return p + Vec2{yards(1.5), -s * Scalar(0.5)};
        } else if (z.job == Job::CurlFlat) {
            const Vec2 p = seen(receivers_[std::size_t(number(s, 2, lag))], lag);
            const Body& d = w_.body(defenders_[std::size_t(i)]);
            if (length(p - d.pos) < yards(2)) return p + Vec2{yards(1), s * Scalar(0.4)};
        }
    }
    // Curl-flat and apex players stay on #2's stem (outside / inside shade) until it reads.
    if (z.job == Job::CurlFlat || z.job == Job::Apex) {
        const int k2 = number(s, 2, lag);
        if (stem(k2, lag) == Release::Unknown) {
            const Vec2 p = seen(receivers_[std::size_t(k2)], lag);
            // Gain depth on the stem: never come up into him.
            return {max(p.x + yards(4.5), z.job == Job::CurlFlat ? yards(5) : yards(4)), p.y + (z.job == Job::CurlFlat ? s : -s) * yards(1)};
        }
    }
    if (t < Scalar(0.6)) return z.landmark; // the drop comes first: get to your spot

    Vec2 target;
    // #112: a hand-off picked up late - he holds his spot a step longer before he goes to the man.
    if (static_cast<int>(w_.tick()) < hand_late_until_[std::size_t(i)]) return prev_target_[std::size_t(i)];
    const int pick = zone_match_[std::size_t(i)];
    if (pick >= 0) {
        // Sit on the route between him and the QB, inside, without giving up depth: a soft flat
        // player stays well over a shallow route (he gives up the catch, then tackles).
        const Vec2 pp = seen(receivers_[std::size_t(pick)], lag);
        const Scalar inside = pp.y >= 0 ? Scalar(-0.4) : Scalar(0.4);
        target = pp + normalized_or(qb - pp, {-1, 0}) * Scalar(0.7) + Vec2{0, inside};
        Scalar gap = yards(1);
        if (z.job == Job::CurlFlat && pp.x < yards(7)) gap = yards(2.5);
        if (z.job == Job::HardFlat) gap = yards(0.5);
        if (z.job == Job::Apex) gap = yards(1.5);
        if (z.job == Job::MiddleHole || z.job == Job::Robber || z.job == Job::TampaMike || z.job == Job::BracketIn) gap = 0;
        // #89 A: how tight he sits under it is his zone coverage: x(1 + 2.4 x (0.75 - zone coverage)), at least 0.
        // #112: not the curl-flat and apex players - their leverage rules (over the top of #2's stem, walling #2) set
        // where they sit, and a tighter good one gave up more yards (zone_leverage_job).
        if (!zone_leverage_job(z.job)) gap *= max(Scalar(0), 1 + kZoneGap * (Scalar(0.75) - unit(setup_.defenders[std::size_t(i)].zone_r())));
        // 3rd and 4th down: squeeze anything short of the line to gain - sit on it, tackle it short.
        if (setup_.down >= 3 && setup_.to_go >= 3 && pp.x < yards(static_cast<Scalar>(setup_.to_go))) gap = min(gap, yards(0.5));
        target.x = max(target.x, min(z.landmark.x, pp.x + gap));
    } else if (z.job == Job::HardFlat) {
        // No flat threat: shuffle, pivot and sink under #1 toward 10-12 yards, inside the numbers.
        const Vec2 p = seen(receivers_[std::size_t(number(s, 1, lag))], lag);
        target = {clamp(p.x - yards(1), yards(6), yards(12)), s * (kNumbers - yards(1.5)) + (p.y - s * (kNumbers - yards(1.5))) * Scalar(0.5)};
    } else {
        // Nobody to take: sit in the landmark, leaning toward the nearest receiver.
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        const Vec2 home = z.job == Job::Hook ? anchor(i, lag) : z.landmark;
        Vec2 nearest_pos = home;
        Scalar nearest = 1e9;
        for (int k = 0; k < 5; ++k) {
            const Vec2 rp = seen(receivers_[std::size_t(k)], lag);
            if (length(rp - d.pos) < nearest) {
                nearest = length(rp - d.pos);
                nearest_pos = rp;
            }
        }
        target = home + (nearest_pos - home) * Scalar(0.3);
        // Nobody in his area: he plays the quarterback's eyes, drifting toward where he's looking.
        const Vec2 eyes = seen_eyes(lag);
        // (#98: as far as his play recognition lets him - eye_follow.)
        const Scalar follow = eye_follow(i);
        if (eyes.x > 0 && abs(eyes.y - home.y) < yards(12)) target.y += clamp((eyes.y - target.y) * kEyeLean * follow, -yards(3) * follow, yards(3) * follow);
    }
    // The plain middle-hole player lives at 10 yards: completions 3-5 yards behind him are the
    // price of Cover 2 (the Tampa Mike's deeper drop is what closes it).
    if (z.job == Job::TampaMike && pick < 0) target.y = lean_ * yards(3); // opening to his side
    const Scalar cap = z.job == Job::MiddleHole || z.job == Job::Robber || z.job == Job::BracketIn ? yards(10) : (z.job == Job::TampaMike ? yards(13) : yards(15));
    target.x = min(target.x, cap);
    const Scalar widen = anchor(i, lag).y - z.landmark.y;
    const Scalar slack = zone_slack(i);
    target.y = clamp(target.y, z.y_min + min(widen, Scalar(0)) - slack, z.y_max + max(widen, Scalar(0)) + slack);
    return target;
}

Vec2 PassPlay::coverage_target(int i) const
{
    const int lag = defender_lag(i);
    if (lock_[std::size_t(i)] >= 0) return lock_target(i, lag);
    if (roles_[std::size_t(i)].job == Job::Blitz) {
        const Role& r = roles_[std::size_t(i)];
        if (phase_ == PlayPhase::BallInAir) return {ball_target_.x, ball_target_.y}; // chase it down
        const Vec2 qb = seen(qb_, lag);
        return w_.body(defenders_[std::size_t(i)]).pos.x > yards(1) ? Vec2{Scalar(0.3), r.landmark.y} : qb;
    }
    if (roles_[std::size_t(i)].job == Job::BracketOver) return deep_target(i, lag); // not locked yet: sit deep
    if (deep_job(roles_[std::size_t(i)].job)) return deep_target(i, lag);
    return zone_target(i, lag);
}

Input PassPlay::defender_ai(int i)
{
    const BodyId id = defenders_[std::size_t(i)];
    const Body& d = w_.body(id);
    const int lag = defender_lag(i);

    if (phase_ == PlayPhase::AfterCatch) {
        // Pursue the carrier with a lead.
        const Body& c = w_.body(carrier_);
        const Scalar dist = length(c.pos - d.pos);
        const Vec2 aim = seen(carrier_, lag) + c.vel * min(Scalar(0.8), dist / 9);
        return Input::from_stick(steer_to(d.pos, aim, Scalar(0.3)), kButtonSprint);
    }
    if (phase_ == PlayPhase::Over) return Input{};
    if (roles_[std::size_t(i)].job == Job::Blitz && phase_ == PlayPhase::Dropback) return blitz_input(i);
    // A designed run he has read before the handoff: go to his fit - his gap (a shooter a yard into
    // the backfield, otherwise a yard deep), the force or alley spot - or, with no fit, toward the
    // back's track at the depth his job allows.
    if (is_run() && phase_ == PlayPhase::Dropback && static_cast<int>(w_.tick()) >= run_seen_[std::size_t(i)]) {
        const std::size_t u = std::size_t(i);
        Vec2 spot{};
        bool fitted = true;
        if (fit_[u] == RunFit::Gap) spot = {shoot_[u] ? -yards(1) : yards(1), gap_y_[u]};
        else if (fit_[u] == RunFit::Force) spot = {yards(1.5), fit_side_[u] * yards(4.6)};
        else if (fit_[u] == RunFit::Alley) spot = {yards(3.5), fit_side_[u] * yards(3.6)};
        else fitted = false;
        if (fitted) {
            prev_target_[u] = spot;
            return Input::from_stick(steer_to(d.pos, spot, Scalar(0.4)), kButtonSprint);
        }
        const Vec2 rb = seen(receivers_[4], lag);
        const Vec2 rv = seen_vel(receivers_[4], lag);
        // Box players fill at the line; flat players and man defenders come to about 3 yards;
        // deep players come down only to alley depth (6 yards) - they're the last line.
        const Job j = roles_[std::size_t(i)].job;
        const Scalar depth = deep_job(j) || j == Job::BracketOver ? yards(6)
                             : (j == Job::CurlFlat || j == Job::HardFlat || (j == Job::Man && man_[std::size_t(i)] != 4)) ? yards(3) : yards(1);
        const Vec2 fill{max(depth, min(d.pos.x, yards(3))), rb.y + rv.y * Scalar(0.5)};
        prev_target_[std::size_t(i)] = fill;
        return Input::from_stick(steer_to(d.pos, fill, Scalar(0.4)), kButtonSprint);
    }

    // Break on the ball once he's seen the throw, if he can get there. A help defender the QB didn't
    // see (#34 fix pass) was reading his eyes: he breaks as it leaves the hand, from farther.
    const bool jumper = defenders_[std::size_t(i)] == jumper_;
    if (jumper && phase_ == PlayPhase::BallInAir) {
        // He undercuts it: the earliest point of the ball's path (in reach of his hands' height)
        // he can get to before it does.
        for (Scalar t = Scalar(0.05); t < Scalar(3); t += Scalar(0.05)) {
            const Vec3 p = ball_pos_at(ball_, t);
            if (p.z < Scalar(0.2)) break;
            if (p.z > Scalar(2.6) || p.x < yards(1)) continue;
            const Vec2 at{p.x, p.y};
            if (length(at - d.pos) - Scalar(0.6) <= d.params.sprint_speed * Scalar(0.85) * t) {
                return Input::from_stick(steer_to(d.pos, at, Scalar(0.2)), kButtonSprint);
            }
        }
    }
    // #89 A: a zone defender's break on the throw takes 3 - 12 x (zone coverage - 0.75) ticks after he sees it (at
    // least 0: 0 at 99, 7 at 40); man and locked defenders keep 3.
    const bool zone_player = roles_[std::size_t(i)].job != Job::Man && lock_[std::size_t(i)] < 0;
    const int brk = zone_player ? std::max(0, static_cast<int>(std::lround(3 - kZoneBreak * (unit(setup_.defenders[std::size_t(i)].zone_r()) - Scalar(0.75))))) : 3;
    if (phase_ == PlayPhase::BallInAir && (jumper || static_cast<int>(w_.tick()) - throw_tick_ >= lag + brk)) {
        const Vec2 spot{ball_target_.x, ball_target_.y};
        Vec3 at;
        Scalar left = 0;
        if (ball_arrival(ball_, kCatchHeight, at, left) && length(spot - d.pos) < d.params.sprint_speed * left + (jumper ? Scalar(7) : Scalar(4))) {
            return Input::from_stick(steer_to(d.pos, spot, Scalar(0.4)), kButtonSprint);
        }
    }

    const Vec2 target = coverage_target(i);
    // How fast the spot moves (smoothed; a new read that jumps it is not a velocity).
    const auto u = static_cast<std::size_t>(i);
    if (w_.tick() > 1) {
        const Vec2 jump = (target - prev_target_[u]) / w_.dt();
        const Vec2 v = length(jump) > d.params.sprint_speed * Scalar(1.5) ? target_vel_[u] : jump;
        if (w_.step_ticks() == 1) target_vel_[u] = target_vel_[u] * Scalar(0.8) + v * Scalar(0.2);
        else target_vel_[u] = target_vel_[u] * (1 - w_.chance(Scalar(0.2))) + v * w_.chance(Scalar(0.2)); // fast mode: the same smoothing in time
    }
    prev_target_[u] = target;
    return Input::from_stick(steer_track(d, target, target_vel_[u]), kButtonSprint);
}

// ---------------------------------------------------------------------------------------------
// Rubs and mesh against man (docs/coverage-next.md item 1, option B). A man defender who sees two
// routes about to cross picks a path through it: corners go over the crossing (deeper), everyone
// else under. Missing the read, or not getting clear of the traffic in time, risks being picked:
// when another receiver is right in his path to his man, one roll decides whether he's knocked off
// his line (physics moves them; the roll says who comes out of the collision clean).
void PassPlay::rubs(int i, int k, int lag)
{
    ManTech& m = man_tech_[std::size_t(i)];
    const int tick = static_cast<int>(w_.tick());
    const Body& d = w_.body(defenders_[std::size_t(i)]);
    const Scalar aw = unit(setup_.defenders[std::size_t(i)].anticipation);
    const Scalar mc = unit(setup_.defenders[std::size_t(i)].man_coverage);
    const Vec2 rp = seen(receivers_[std::size_t(k)], lag);
    const Vec2 rv = seen_vel(receivers_[std::size_t(k)], lag);

    // The read: will his man's path cross another receiver's in the next half second?
    if (tick >= m.rub_look_until && length(rv) > Scalar(2)) {
        for (int j = 0; j < 5; ++j) {
            if (j == k) continue;
            const Vec2 jp = seen(receivers_[std::size_t(j)], lag);
            const Vec2 jv = seen_vel(receivers_[std::size_t(j)], lag);
            if (length(jv) < Scalar(2) || length(jp - rp) > yards(8)) continue;
            const bool crossing = dot(normalized_or(rv, {1, 0}), normalized_or(jv, {1, 0})) < Scalar(0.3);
            Scalar closest = 1e9;
            for (Scalar t = Scalar(0.1); t <= Scalar(0.61); t += Scalar(0.1)) closest = min(closest, length((rp + rv * t) - (jp + jv * t)));
            if (!crossing || closest > yards(1.5)) continue;
            m.rub_look_until = tick + 45;
            if (rng01() < Scalar(0.35) + Scalar(0.5) * unit(setup_.defenders[std::size_t(i)].play_recognition)) { // #184 item 68: play recognition
                m.rub_side = i < 2 ? 1 : -1;
                m.rub_until = tick + 40;
            }
            break;
        }
    }

    // The traffic: another receiver right in his path to his man.
    const Vec2 to_m = rp - d.pos;
    const Scalar dist = length(to_m);
    if (dist < Scalar(0.6) || tick < m.pick_until) return;
    const Vec2 dir = to_m / dist;
    for (int j = 0; j < 5; ++j) {
        if (j == k) continue;
        const Body& o = w_.body(receivers_[std::size_t(j)]);
        if (o.is_down()) continue;
        const Vec2 rel = o.pos - d.pos;
        const Scalar along = dot(rel, dir);
        if (along <= 0 || along > min(dist, Scalar(1.6)) || abs(cross(dir, rel)) > Scalar(0.75)) continue;
        m.pick_until = tick + 40;
        const bool read_it = m.rub_side != 0 && tick < m.rub_until;
        const Scalar p_pick = clamp((read_it ? Scalar(0.2) : Scalar(0.55)) - Scalar(0.6) * (mc - Scalar(0.75)), Scalar(0.05), Scalar(0.8)); // #184 item 68: steeper
        if (rng01() < p_pick) {
            m.slow_until = std::max(m.slow_until, tick + 14 + static_cast<int>(std::lround(rng01() * 10)));
            ++report_.picks;
        }
        break;
    }
}

} // namespace fsim
