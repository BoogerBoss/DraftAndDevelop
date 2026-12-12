#include "footballsim/passplay.h"
#include "footballsim/curve.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "footballsim/hash.h"
#include "footballsim/physics.h"
#include "footballsim/playbook.h"
#include "footballsim/tackledrill.h"

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

// Fronts (section 16, *Fronts*; Rob 2026-11-19). A slant's first step: flat at 1 m/s, into the
// gap 1.45 m over (T).
// Batted balls at the line (#89 T2-16): his arm's reach to the side, his hands' height (2.2 m + 1.0 m x jumping reach),
// the chance at full reach.
constexpr Scalar kBatSide = Scalar(0.9);
constexpr Scalar kBatReach0 = Scalar(2.2);
constexpr Scalar kBatReachK = Scalar(1.0);
constexpr Scalar kBatWindow = Scalar(1.0); // how far under his top reach before the chance is full (m)
constexpr Scalar kBat = Scalar(0.33);
constexpr Scalar kBatScale = Scalar(1.0); // #184 item 6: the S-curve's overall size (needs tuning: 3.3% of throws batted at 1.0, NFL 1.5-2%)
// The ride toward the sideline (#89 T3-29; PassPlay::pin_lean).
constexpr Scalar kPinLean = Scalar(0.5), kPinFrom = Scalar(6), kPinStop = Scalar(1.5);
constexpr Scalar kSlantStep = Scalar(1.0);
constexpr Scalar kSlantGap = Scalar(1.45);
// The goal-line front's gap charge: everyone fires low into a gap (T: +0.05 converted 66.6% of 3rd-and-1
// runs from 12 personnel, the even front 68.5%; +0.12 63.0%, NFL 3rd-and-1 runs about 63-65%).
constexpr Scalar kGapCharge = Scalar(0.12);
// The even front, the alignment the line was tuned on (m across: left end, left tackle, right
// tackle, right end).
constexpr Scalar kEvenY[4] = {3.9, 0.8, -0.8, -3.9};
// A tight end or fullback staying in releases into his route if no blitzer has come by then (s).
constexpr Scalar kStayRelease = Scalar(1.0);
// The ball is carried this far ahead of a running carrier's hips (m; as the fall's 0.3, contact.cpp).
constexpr Scalar kBallAhead = Scalar(0.3);
constexpr Scalar kSackFumble = Scalar(0.08);   // strip-sacks: about 8% of sacks fumble (more after a long hold)
constexpr Scalar kBehindContest = Scalar(0.5);  // QB realism Q6: a catch behind the line: the contest x this
constexpr Scalar kBounce = Scalar(1.0);     // m of lane room per unit of the bounce lean (#74)
constexpr Scalar kHunterLate = Scalar(0.8); // s at 100: how long a sack hunter rushes upfield on a run before he plays it (#74)
constexpr Scalar kSlideNear = Scalar(3); // yd: an AI QB on a scramble gives himself up with a defender this close (Rob 2026-11-22)
// The slip screen: the linemen on the back's side let their men go this long after the snap (s; T).
constexpr Scalar kScreenRelease = Scalar(0.9);

Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}

// The QB's drop (rulebook 12, "Drop"): to his spot and stopped on it - full speed until his legs must brake to stop
// there (kArriveBrake of their push), then easing in, as a real drop plants at its depth. (It was steer_to's 1 m
// slow-down: from 4-5 m/s he ran about 1.1 m past his depth and came back up.)
constexpr Scalar kArriveBrake = Scalar(0.9);
Vec2 steer_arrive(const Body& b, Vec2 to, bool sprint)
{
    const Vec2 d = to - b.pos;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    const Scalar top = (sprint ? b.params.sprint_speed : b.params.max_speed) * b.speed_scale;
    const Scalar brake = kArriveBrake * b.params.max_drive_force / b.params.mass;
    return d / dist * min(Scalar(1), sqrt(2 * brake * dist) / top);
}

constexpr Scalar kSideline = Scalar(24.38); // half of 53 1/3 yards
constexpr Scalar kToeTap = Scalar(0.5);     // how far past the sideline a receiver can reach a ball and still get his feet down (m, about 1/2 yd)
constexpr Scalar kReach = Scalar(1.15);     // horizontal catch radius: arms, a lean, a dive
// The catch roll's base (+ 0.05 x hands, less the costs). (Kept at 0.94 with the blocker rule, Rob 2026-11-29: 300 games
// 66.1% complete, 7.19 yards an attempt.)
constexpr Scalar kCatchBase = Scalar(0.94);
constexpr Scalar kCatchShift = Scalar(0.0275); // #184 item 136: at 75 (5% drop) today's 0.9775 clean ball; needs tuning (an open, on-target short ball held 88%, the rule 90%+)
// #184 items 27, 147: the high point's edge, from the margin in inches (+: the receiver above): x(1 - 0.054 x k x m / (1 +
// |m| / 20)) - about 2.5 points of a contested ball an inch, tapering - within x0.3 to x1.7.
Scalar high_point(Scalar margin_in, Scalar k) { return clamp(1 - Scalar(0.054) * k * margin_in / (1 + abs(margin_in) / 20), Scalar(0.3), Scalar(1.7)); }
constexpr Scalar kMaxCatchHeight = Scalar(2.6);
constexpr int kReleaseTicks = 15; // at 75 release speed (#89 B: 15 - 16 x (release speed - 0.75) ticks, at least 6)
constexpr Scalar kOlY[5] = {Scalar(2.8), Scalar(1.4), Scalar(0), Scalar(-1.4), Scalar(-2.8)}; // the line's spots across (m) // a quarter second from deciding to throw to the ball coming out
constexpr Scalar kMinCatchHeight = Scalar(0.2);


// Route shape in yards: (downfield, outward), outward = toward the receiver's own sideline.
std::vector<Vec2> route_shape(Route r, Scalar depth = 0)
{
    // A play may set the route's depth (Routes Bible: depths are typical; the break, its angle and what he does after
    // it carry to the play's depth). d = the play's depth, or the route's typical one; every point below moves with it.
    const Scalar t = route_typical_depth(r);
    const Scalar d = depth > 0 && t > 0 ? depth : t;
    switch (r) {
    case Route::Go: return {{40, 0}};
    case Route::Slant: return {{d, 0}, {d + 2, -3.5}, {d + 12, -21}}; // a 4.5-yd stem, then 30 deg off the line, held past the catch (6.5 deep, 3.5 in; Routes Bible, Slant)
    case Route::Out: return {{d, 0}, {d, 8}, {d, 25}}; // a quick out: square at 5 (Routes Bible, Out; was 7)
    case Route::Dig: return {{d, 0}, {d, -14}, {d, -30}};
    case Route::Post: return {{d, 0}, {d + 18, -18}}; // breaks 45 deg off the line toward the goal post and keeps stretching (Routes Bible, Rob 2026-12-04)
    case Route::Corner: return {{d, 0}, {d + 7, 7}, {d + 18, 18}}; // 45 deg toward the front pylon, caught 14-20, on to the sideline (Routes Bible, Corner; was (28, 10))
    case Route::Curl: return {{d, 0}, {d - 2, -2}}; // back at 45 deg (Routes Bible, Curl; was (10, -1.5), about 53)
    case Route::Hitch: return {{d, 0}, {d - 1, 0}};
    case Route::Flat: return {{d / 3, 4}, {d * 5 / 6, 12}, {d, 25}}; // capped at 3 deep (Routes Bible, Flat; was 3 then 4)
    case Route::Seam: return {{40, -1.5}};
    case Route::Drag: // the inside release to 3 below the play's depth (half of it at 4 and under), climbing about 9 deg to the
        // play's depth (1-6, its own 6), then flat across (Routes Bible, Drag: drag and shallow are one route; Mesh's shallow is a
        // drag at 5, the old shallow's path, so Mesh's two drags still pass a yard apart)
        return {{d <= 4 ? d / 2 : d - 3, -1}, {d, -20}, {d, -35}};
    case Route::DeepDig: return {{d, 0}, {d, -14}, {d, -30}}; // Dagger's dig, under the seam (12 6.8)
    case Route::Option: return {{6, 0}};            // the break is decided at 5 yards (convert_routes)
    case Route::StickNod: return {{d, 0}, {d + 1, 1}, {d + 31, 1.5}};       // the stick's stem, a nod outside, up the seam
    case Route::Bubble: return {{-0.7, 2}, {0, 5}, {3, 12}, {6, 25}};    // a step back and out behind the line, then upfield
    case Route::Stalk: return {{1, 0}};               // he blocks (receiver_ai)
    case Route::Screen: return {{1.5, 3}, {3, 4.5}, {3, 5.5}};        // the slip from 5 yd deep: to 2 yd behind the line outside his tackle, and settle
    case Route::Swing: return {{0.5, 3}, {1.5, 7}, {2.5, 10}, {3, 12}}; // from beside the QB (5 yd deep): out and around to 2 yd behind the line, 12 yd wide, and settle (a short throw)
    }
    return {{10, 0}};
}

// (The receivers' pre-snap spots are the play's formation: data/plays/formations.json, #138.)
// Deep balls (Rob 2026-11-18; T): the hard part is the placement and the coverage, not catching
// it once it's there. Placement error beyond 20 m grows with the square (weight); the catch loses
// only a little per metre of air beyond 15 m (open, on target: held about 90% deep, 94% short);
// adjusting to a deep ball and catching it contested cost more than on a short one.
constexpr Scalar kDeepPlace = Scalar(6);     // (QB realism Q4: 12 -> 6, deep completions toward the NFL's ~40%)
constexpr Scalar kDeepLow = Scalar(0.4);      // QB realism Q4: the deep error's accuracy curve below 75 ...
constexpr Scalar kDeepHigh = Scalar(3.0);     // ... and above it (the short and medium error keep 4.5)
constexpr Scalar kDeepDrop = Scalar(0.001);
constexpr Scalar kDeepDropMax = Scalar(0.03);
constexpr Scalar kDeepAdjust = Scalar(1.6);     // a deep ball he has to adjust to: x this on the adjustment penalty
constexpr Scalar kDeepContest = Scalar(1.8);    // ... and contested: x this on the contest penalty
constexpr Scalar kDeepContestMax = Scalar(0.7);
// A defender at the ball first (Rob 2026-11-18; T): interception and breakup chances x placed^2,
// placed = 1 - how far the ball's flight passes from him / reach.
// #34 fix pass: x0.75 (0.015, 0.08) once the QB's unseen-help picks came in, keeping the league's rate.
constexpr Scalar kDefIntBase = Scalar(0.011);
constexpr Scalar kDefIntBs = Scalar(0.06);
constexpr Scalar kDefPbuBase = Scalar(0.08);
constexpr Scalar kDefPbuBs = Scalar(0.18);
// The catch costs this share of his velocity, from an easy catch to the hardest (Rob 2026-11-18; T: a
// flat 0.4 left 5.5 yards after the catch, NFL ~5.1; a flat 0.55 gave 5.3).
constexpr Scalar kCatchSlowEasy = Scalar(0.35);
constexpr Scalar kCatchSlowHard = Scalar(0.95);
constexpr Scalar kTipInt = Scalar(0.045); // a contested ball off the receiver's hands, picked by the nearest defender (#34: was 0.06, x0.75 with the other picks)
// Ball hawk (#74): his choice on a ball he can play - the pick (x this) or the swat (x(2 - this)); half the
// common lean, 0.6 at 0 to 1.4 at 100. His ball skills decide whether it works.
inline Scalar hawk(int t100) { return Scalar(0.6) + Scalar(0.8) * Scalar(t100) / 100; }
// #89 E: the moving throw. Over kMovingThrow m/s his feet are moving; the cost grows to full at kMovingFull.
constexpr Scalar kMovingThrow = Scalar(0.5), kMovingFull = Scalar(5);
constexpr Scalar kMovingPlace = Scalar(0.25), kMovingPlaceK = Scalar(1.0); // placement x(1 + m x (0.25 - 1.0 x (r - 0.75)))
// Heat (rulebook 14, Rob 2026-12-04): each rusher's proximity to the QB from kHeatFar (none) to kHeatFull (all), x
// kHeatEngaged while a blocker has him, x kHeatSide when he isn't in front of the QB (downfield of him). Felt heat =
// heat x (1 - kHeatPocket x (pocket presence - 0.75) / 0.2): x0.5 at 95, x1.5 at 55. It costs placement x(1 + felt x
// kHeatPlace x (1 - 2 x (throw under pressure - 0.75))), velocity x(1 - felt x kHeatVelo x (1.5 - arm)), and the read
// engine's pressure comes on at felt heat kHeatPanic + kHeatPanicK x (progressions - 0.75).
constexpr Scalar kHeatFar = Scalar(3 * 0.9144), kHeatFull = Scalar(1 * 0.9144), kHeatEngaged = Scalar(0.5), kHeatSide = Scalar(0.5);
constexpr Scalar kHeatPocket = Scalar(0.5), kHeatPlace = Scalar(0.6), kHeatVelo = Scalar(0.12), kHeatPanic = Scalar(0.5), kHeatPanicK = Scalar(0.8);
constexpr Scalar kMovingVelo = Scalar(0.08), kMovingVeloK = Scalar(0.2);   // velocity x(1 - m x (0.08 - 0.2 x (r - 0.75)))
// #89 F: the QB's play fake: seconds a biter stays fooled per unit of rating around 75 (the rush half as much).
constexpr Scalar kPlayFake = Scalar(0.4), kPlayFakeRush = Scalar(0.5);
// #98: the play-action bite from the gun, as a share of the bite under centre: normal and light personnel / heavy.
constexpr Scalar kPaGunLight = Scalar(0.25), kPaGunHeavy = Scalar(0.75);
// #112 break and drive, the finish: a zone defender on the receiver as the ball gets there plays the ball (the swat,
// his pass breakups) or the man (the hit, his hit power), the hit with chance kHitTry + kHitLean x (hit or wrap - 0.5)
// (0.2 at 0, 0.5 at 50, 0.8 at 100). The hit's odds are the swat's with hit power in place of breakups.
constexpr Scalar kHitTry = Scalar(0.5), kHitLean = Scalar(0.6);
// #89 G: scheme discipline. Under 75 a player busts his assignment with chance kBust x (75 - r) / 35 a play (8% at
// 40, 3.4% at 60, none at 75 and up); a busted route breaks at kBustCut of its stem, a busted fit takes the gap
// kBustGap off his own (away from the hole), a busted end stays on the boot's fake kBustContain s longer.
constexpr Scalar kBust = Scalar(0.08), kBustCut = Scalar(0.65), kBustGap = Scalar(3.5), kBustContain = Scalar(1.0);
// #184 item 48: on a continuous curve, 0.1 / 0.2 / 1 / 3% an assignment at 99 / 75 / 50 / 30 (was kBust x (75 - r) / 35,
// none at 75 and up).
Scalar bust_odds(int scheme) { return rating_curve(scheme, Scalar(0.001), Scalar(0.002), Scalar(0.01), Scalar(0.03)); }
// #89 H: the pre-snap calls. Under 75 the Mike (the front: defenders 0-4) or the safeties (the back end: 0-3, 5,
// 6) miss the call with chance kAlignErr x (75 - pre-snap) / 35 (15% at 40, 6.4% at 60, none at 75 and up); one
// defender in that group lines up kAlignOff yd off his spot across (and a yard deeper).
constexpr Scalar kAlignErr = Scalar(0.15), kAlignOff = Scalar(2.5);
// #89 I: a loafing player plays at kLoaf of his speed and drive, with no hustle (no finishing).
constexpr Scalar kLoaf = Scalar(0.85);
// #89 17: spectacular catch on the acrobatic ball (off target, adjusted to): its costs x(1 - kAcrobatic x (r - 0.75)).
constexpr Scalar kAcrobatic = Scalar(1.2);
// #89 T2-16: at the catch point the receiver's jumping reach against the closest defender's (h = the difference,
// -1..1): the defender's breakup and pick x(1 - kJumpEdge x h), the contest's cost to the catch x(1 - kJumpEdge x h),
// each at least x0.3.
constexpr Scalar kJumpEdge = Scalar(1.0);
constexpr Scalar kJumpSwat = Scalar(2.0); // ... the swat itself x(1 - kJumpSwat x h) (Rob 2026-12-02)
// #89 T2-26/27: a blocker downfield finishes his block - its hold x(1 + kFinish x (hustle - 0.75)), at least 0.5 -
// and a receiver's block in space holds x(1 + kSpace x (blocking in space - 0.6)) and never lets him go with
// chance + kSpaceNever x (blocking in space - 0.6) (0.6: the sim's default blocking, so an unsent one plays as before).
constexpr Scalar kFinish = Scalar(0.8);
constexpr Scalar kSpace = Scalar(1.0);
constexpr Scalar kSpaceNever = Scalar(0.15);
constexpr Scalar kSpaceGrip = Scalar(0.5);
constexpr Scalar kSpaceDrive = Scalar(0.6);
constexpr Scalar kJumpInt = Scalar(0.2);  // #34 fix pass: a jumped throw is picked 0.25 of the time at ball skills 75
constexpr Scalar kJumpPbu = Scalar(0.2);  // ... and knocked down 0.25
constexpr Scalar kBlindInt = Scalar(4);  // #34 fix pass: a defender the QB didn't see picks it this many times as often
constexpr Scalar kPlaceAway = Scalar(0.6); // #34 fix pass: the most an accurate QB leads it away from the nearest defender (m)
// Great throws (Rob 2026-12-02): a contest's cost to the catch and the defender's swat x(1 - kPlaceTight x (placement - 0.75)),
// between x0.5 and x1.5 - a good passer's tight-window ball is caught more and swatted less.
constexpr Scalar kPlaceTight = Scalar(1.0);
constexpr Scalar kRouteWindow = Scalar(2.5); // #34 round 2: a short throw's contest, less for a route runner
constexpr Scalar kStrideCatch = Scalar(2.5); // #34 round 2: the catch's slowdown, less for a route runner
constexpr Scalar kCoverWindow = Scalar(3.0); // #34 round 2: the contest, more for a good cover man
constexpr int kBackPickup = 5; // #34 round 4: the back's pickup ratings over his blocking
constexpr Scalar kTeRouteShare = Scalar(0.5); // #34 round 3: a tight end gets this share of the two above

} // namespace

std::vector<Vec2> route_path(Route r, Scalar depth) { return route_shape(r, depth); }

Scalar scheme_bust_odds(int scheme) { return bust_odds(scheme); }

// ---------------------------------------------------------------------------------------------
BodyParams skill_params(const SkillRatings& r)
{
    BodyParams p;
    p.mass = r.weight;
    p.radius = Scalar(0.33);
    // #184 item 10: top speed from his 40, one scale for everyone (was 7.8 + 2 x speed).
    p.sprint_speed = top_speed_of(r.speed);
    p.max_speed = p.sprint_speed - Scalar(1.5);
    // #184 items 11, 13: the push running free from acceleration alone, set to his 10-yard split (was weight x (6.5 + 3 x
    // speed), scaled by acceleration against his position's mean). Unsent acceleration: his speed rating.
    p.max_drive_force = r.weight * free_accel(r.acceleration < 0 ? r.speed : r.acceleration, p.sprint_speed);
    p.traction = Scalar(1.1);
    p.turn_rate = 10 + 6 * unit(r.routes_avg_r()); // (#89 C: the three route depths' mean)
    p.accel_scale = 1; // (#184 item 13: acceleration sets the push itself, above)
    p.quickness_scale = quickness_scale(r.quickness);          // #184 item 15
    p.cod_scale = cod_scale_of(r.change_of_direction);     // #184 item 17
    apply_body_size(p, r.body, Scalar(73), r.weight); // a skill player's average height (management's groups, 73 in)
    p.base_width = balance_base(r.balance);           // #184 items 18, 22
    p.contact_drive_force = contact_push(r.weight, r.card.get(Rating::Strength, 75)); // #184 item 23
    return p;
}

// The QB as a ball carrier (a keep, a sneak, a scramble): the stand-ins below, or his own ball-carrying ratings from the
// full card when they're sent (#92, Rob 2026-12-02).
static void qb_carries(SkillRatings& q, const RatingCard& c)
{
    q.break_tackle = c.get(Rating::BreakTackle, q.break_tackle);
    q.ball_security = c.get(Rating::BallSecurity, q.ball_security);
    q.leg_drive = c.get(Rating::LegDrive, q.leg_drive);
    q.stiff_arm = c.get(Rating::StiffArm, q.stiff_arm);
    q.balance = c.get(Rating::Balance, q.balance);
    q.vision = c.get(Rating::Vision, q.vision);
    q.spin = c.get(Rating::Spin, q.spin);
    q.dead_leg = c.get(Rating::DeadLeg, q.dead_leg);
    q.jump_cut = c.get(Rating::JumpCut, q.jump_cut);
    q.hurdle = c.get(Rating::Hurdle, q.hurdle);
    q.stop_go = c.get(Rating::StopAndGo, q.stop_go);
    if (c.has(Rating::Spin) || c.has(Rating::JumpCut))
        q.elusiveness = (c.get(Rating::Spin, q.elusiveness) + c.get(Rating::DeadLeg, q.elusiveness) + c.get(Rating::JumpCut, q.elusiveness) +
                         c.get(Rating::Hurdle, q.elusiveness) + c.get(Rating::StopAndGo, q.elusiveness)) / 5;
}

BodyParams qb_params(const QbRatings& r)
{
    BodyParams p;
    p.mass = r.weight;
    p.radius = Scalar(0.35);
    // His speed (the full card, #92, Rob 2026-12-02): 7.8 m/s at 70 (as for every QB before), 4 m/s across the
    // scale - a 90 scrambler 8.6, a 55 statue 7.2. Unsent: 7.8.
    p.sprint_speed = top_speed_of(r.card.get(Rating::Speed, 70)); // #184 item 10 (unsent 70: 8.8 m/s)
    p.max_speed = p.sprint_speed - Scalar(2.3);
    p.max_drive_force = r.weight * free_accel(r.acceleration < 0 ? r.card.get(Rating::Speed, 70) : r.acceleration, p.sprint_speed); // #184 item 13 (was 650 N)
    p.traction = Scalar(1.1);
    p.accel_scale = 1;                                 // #184 item 13
    p.quickness_scale = quickness_scale(r.quickness);      // #184 item 15
    p.cod_scale = cod_scale_of(r.change_of_direction); // #184 item 17
    apply_body_size(p, r.body, Scalar(75), r.weight); // the QB group's average height, 75 in
    p.base_width = balance_base(r.card.get(Rating::Balance, 75));                     // #184 items 18, 22
    p.contact_drive_force = contact_push(r.weight, r.card.get(Rating::Strength, 75)); // #184 item 23
    return p;
}

const char* to_string(Route r)
{
    static const char* names[] = {"go", "slant", "out", "dig", "post", "corner", "curl", "hitch", "flat", "seam", "drag", "deep dig",
                  "option", "stick-nod", "bubble", "stalk", "screen", "swing"};
    return names[static_cast<int>(r)];
}

const char* to_string(Cover1Call c)
{
    return c == Cover1Call::Rat ? "rat" : "robber";
}

const char* to_string(Cover3Call c)
{
    return c == Cover3Call::Sky ? "sky" : c == Cover3Call::Cloud ? "cloud" : "buzz";
}

const char* to_string(Cover0Call c)
{
    switch (c) {
    case Cover0Call::Safeties: return "safeties";
    case Cover0Call::DoubleA: return "double A";
    case Cover0Call::NickelEdge: return "nickel edge";
    }
    return "?";
}

const char* to_string(CallSide s)
{
    return s == CallSide::Weak ? "weak" : "strong";
}

const char* to_string(Coverage c)
{
    switch (c) {
    case Coverage::Cover1: return "cover 1 (man)";
    case Coverage::Cover2: return "cover 2 (zone)";
    case Coverage::Cover3: return "cover 3 (zone)";
    case Coverage::Cover3Match: return "cover 3 match";
    case Coverage::Tampa2: return "tampa 2";
    case Coverage::Cover4: return "cover 4 (quarters)";
    case Coverage::Palms: return "palms (2-read)";
    case Coverage::Man2: return "2-man";
    case Coverage::Cover0: return "cover 0 (blitz)";
    case Coverage::FireZone: return "fire zone";
    case Coverage::Cover6: return "cover 6 (split)";
    }
    return "?";
}

const char* to_string(Foul f)
{
    static const char* names[] = {"none", "false start", "offside", "offensive holding", "defensive holding", "illegal contact",
                  "pass interference", "offensive pass interference"};
    return names[static_cast<int>(f)];
}

Scalar foul_proneness(int discipline)
{
    const Scalar loose = clamp(Scalar(100 - discipline) / 25, 0, 4);
    return std::pow(static_cast<double>(loose), 1.3);
}

const char* to_string(Front f)
{
    switch (f) {
    case Front::Even: return "even";
    case Front::Over: return "over";
    case Front::Under: return "under";
    case Front::Wide: return "wide 9";
    case Front::GoalLine: return "goal line";
    case Front::Odd: return "odd";
    }
    return "?";
}

const char* to_string(StuntKind k)
{
    switch (k) {
    case StuntKind::Tex: return "Tex";
    case StuntKind::ET: return "E-T";
    case StuntKind::Twist: return "twist";
    }
    return "?";
}

const char* to_string(RunCheck c)
{
    switch (c) {
    case RunCheck::None: return "none";
    case RunCheck::Flip: return "flipped away";
    case RunCheck::Bounce: return "bounced outside";
    case RunCheck::Pass: return "checked to a pass";
    }
    return "?";
}

const char* to_string(StuffCause c)
{
    switch (c) {
    case StuffCause::None: return "-";
    case StuffCause::PenetrationPlayside: return "penetration (playside)";
    case StuffCause::PenetrationBackside: return "penetration (backside)";
    case StuffCause::Unblocked: return "unblocked";
    case StuffCause::EdgeSpill: return "edge / spill";
    case StuffCause::LinebackerFill: return "LB fill";
    case StuffCause::BackError: return "back's misread";
    }
    return "?";
}

const char* to_string(Drop d)
{
    switch (d) {
    case Drop::Quick: return "quick";
    case Drop::Rhythm: return "rhythm";
    case Drop::Deep: return "deep";
    }
    return "?";
}

// Pass timing step 4 (2026-11-23; reports/NFL pass play timing.md): the sets moved toward the coaching timings
// (release 1.2-1.5 / 1.8-2.4 / 2.6-3.0 s with the hitch, kHitch); were 0.65 / 0.95 / 1.35 and 0.85 / 1.30 / 1.70.
constexpr Scalar kSetGun[3] = {0.8, 1.2, 1.6}; // quick / rhythm / deep sets from the gun (s)
constexpr Scalar kSetUc[3] = {1.0, 1.5, 1.95};  // ... from under centre
Scalar drop_set_time(Drop d) { return d == Drop::Quick ? kSetGun[0] : d == Drop::Rhythm ? kSetGun[1] : kSetGun[2]; }
Scalar drop_set_time_uc(Drop d) { return d == Drop::Quick ? kSetUc[0] : d == Drop::Rhythm ? kSetUc[1] : kSetUc[2]; }
// Rulebook 12 "Stopping on the spot": yards past drop_depth the AI QB sets - where the old steering's overrun
// carried him (measured 0.47 / 1.22 m on rhythm / deep drops), kept so the rush meets the pocket it was tuned on.
// Your drop (rulebook 38): a push on the stick past this takes him over from the auto drop.
constexpr Scalar kTakeStick = Scalar(0.35);
Scalar drop_carry(Drop d) { return d == Drop::Quick ? Scalar(0) : d == Drop::Rhythm ? Scalar(0.5) : Scalar(1.3); }
Scalar drop_depth(Drop d) { return d == Drop::Quick ? Scalar(6) : d == Drop::Rhythm ? Scalar(7) : Scalar(8.5); } // T: research 6 / 7.5 / 9

const char* to_string(ThrowReason r)
{
    switch (r) {
    case ThrowReason::None: return "-";
    case ThrowReason::Read: return "read";
    case ThrowReason::Hot: return "hot";
    case ThrowReason::Pressure: return "pressure";
    case ThrowReason::Clock: return "clock";
    case ThrowReason::Checkdown: return "checkdown";
    }
    return "?";
}

const char* to_string(PressureSource p)
{
    switch (p) {
    case PressureSource::None: return "-";
    case PressureSource::LineWin: return "lineman beat his block";
    case PressureSource::UnblockedBlitz: return "unblocked blitzer";
    case PressureSource::BlitzBeatPickup: return "blitzer beat his pickup";
    }
    return "?";
}

const char* to_string(PassOutcome o)
{
    switch (o) {
    case PassOutcome::InProgress: return "in progress";
    case PassOutcome::Complete: return "complete";
    case PassOutcome::Incomplete: return "incomplete";
    case PassOutcome::Interception: return "interception";
    case PassOutcome::Sack: return "coverage sack";
    case PassOutcome::Run: return "run";
    }
    return "?";
}

// playbook() and run_book() are the play library (#138, playbook.cpp: data/plays/library.json).

int pick_run(Scalar u)
{
    const auto& book = run_book();
    Scalar total = 0;
    for (const RunConcept& r : book) total += r.weight;
    Scalar acc = 0;
    for (std::size_t i = 0; i < book.size(); ++i) {
        acc += book[i].weight / total;
        if (u < acc) return static_cast<int>(i);
    }
    return static_cast<int>(book.size()) - 1;
}

int mirror_run(int run)
{
    const auto& book = run_book();
    if (run < 0 || run >= int(book.size())) return run;
    const RunConcept& r = book[std::size_t(run)];
    for (std::size_t i = 0; i < book.size(); ++i)
        if (book[i].scheme == r.scheme && book[i].hole_y == -r.hole_y && int(i) != run) return int(i);
    return run;
}

int run_of(RunScheme scheme, int side)
{
    const auto& book = run_book();
    for (std::size_t i = 0; i < book.size(); ++i)
        if (book[i].scheme == scheme && book[i].hole_y * Scalar(side) > 0) return int(i);
    return -1;
}

// ---------------------------------------------------------------------------------------------
// #89 D: on a designed run every blocker plays his run set (run block footwork, technique and power); on a pass,
// the pass set. Unsupplied run ratings leave the pass set in place.
static PassSetup blocking_set(const PassSetup& in)
{
    if (in.run < 0) return in;
    PassSetup s = in;
    for (LinemanRatings& r : s.line) r = r.for_run();
    s.te_block = s.te_block.for_run();
    s.fb_block = s.fb_block.for_run();
    return s;
}

PassPlay::PassPlay(const PassSetup& setup) : setup_(blocking_set(setup)), w_(setup.seed)
{
    w_.set_step(setup.step_ticks, setup.substeps);
    w_.set_engage_arm(setup.engage_arm);
    w_.set_read_ahead(setup.read_ahead);
    w_.set_hold_scale(setup.hold_scale);
    report_.run_check = setup.run_check;
    report_.front = setup.front;
    report_.slant = setup.slant;
    // Shotgun; a sneak is from under center (1.4 yd deep: the centre's body is in front of him).
    const bool sneak = setup.sneak && setup.run >= 0 && setup.full_line;
    uc_ = setup.under_center && setup.run < 0 && setup.full_line && !setup.classic_qb && setup.play >= 0 &&
          playbook()[static_cast<std::size_t>(setup.play)].set_time <= 0;
    report_.under_center = uc_;
    roll_effort();
    qb_ = w_.add_body(Side::Offense, qb_params(setup.qb), {-yards(sneak || uc_ ? 1.4 : 5), 0}, {1, 0});
    report_.sneak = sneak;
    // On a designed run the back lines up on the side away from the hole and takes the handoff
    // running across the QB's face (the usual shotgun zone mesh).
    // 11 personnel: a tight end in-line, 1.4 yd outside his tackle (Rob 2026-11-18).
    if (setup.personnel >= 11 && setup.full_line) {
        te_ = setup.te_side > 0 ? 1 : 2;
        if (setup.personnel == 12 || setup.personnel == 13) te2_ = 3 - te_;
        if (setup.personnel == 21 || setup.personnel == 22) fb_ = 3 - te_;
        if (setup.personnel == 13 || setup.personnel == 22) wing_ = setup.te_side > 0 ? 0 : 3; // the #1 on his side
    }
    // The flexed tight end (Rob 2026-11-20; rulebook section 30): he lines up in the slot and plays it -
    // a slot's routes and stalk blocks, a tight end's frame; not in-line, so no Seven or Max.
    if (setup.te_flex && setup.personnel == 11 && te_ >= 0) {
        flex_ = te_;
        te_ = -1;
        report_.te_flex = true;
    }
    // The back's side on a pass (#34 round 3, T): away from the tight end; with none, by the seed.
    // (He always stood on the right: the right side had a pickup and a chip next to it, the left end
    // got 25% more pressure, and a 99 right tackle was worth a quarter of a 99 left tackle.)
    if (setup.full_line) back_side_ = setup.personnel >= 11 ? -Scalar(setup.te_side > 0 ? 1 : -1) : (((setup.seed >> 13) & 1) != 0 ? Scalar(1) : Scalar(-1));
    // The defence's package (Rob 2026-11-18; T): against 12 and 21 the base defence - linebackers
    // in place of both nickels (defender 2 faces receiver 1, defender 3 receiver 2). Against 11 a
    // big nickel stays over the tight end. (T: a linebacker there too - the nickel package - took
    // 11 personnel to 3.7 a carry and 5.7 yards a dropback, 19 points a game.)
    // Packages (Rob 2026-11-20; rulebook section 30): the call picks one; without a call the old rule
    // (base against heavy sets, else two defensive backs in 2 and 3 - the dime).
    DefPackage pk = setup.package;
    if (pk == DefPackage::Auto) pk = (te2_ >= 0 || fb_ >= 0) ? DefPackage::Base : DefPackage::Dime;
    report_.package = pk;
    const SkillRatings sixth_db = setup_.defenders[3];
    if (pk == DefPackage::Base) {
        for (int k : {2, 3}) {
            lb_[std::size_t(k)] = true;
            setup_.defenders[std::size_t(k)] = setup_.backers[std::size_t(k - 2)];
        }
    } else if (pk == DefPackage::Nickel || pk == DefPackage::BigNickel) {
        // The linebacker's side (#34 step 2b): over an in-line tight end; away from a flexed one (the
        // nickel or big nickel takes him); with neither, by the play's seed. (It was always the right
        // slot, so the left side always had the extra defensive back: the QB read right 60-70% of
        // the time and the left #1 was thrown to a third as often as the right.)
        const bool lb_left = te_ >= 0 ? setup.te_side > 0 : flex_ >= 0 ? setup.te_side < 0 : ((setup.seed >> 11) & 1) != 0;
        const SkillRatings nickel_db = pk == DefPackage::BigNickel ? sixth_db : setup_.defenders[2]; // the third safety plays the nickel's spot
        big_nickel_ = pk == DefPackage::BigNickel;
        const int lb = lb_left ? 2 : 3;
        nickel_slot_ = 5 - lb;
        lb_[std::size_t(lb)] = true;
        setup_.defenders[std::size_t(lb)] = setup_.backers[1];
        setup_.defenders[std::size_t(nickel_slot_)] = nickel_db;
        report_.nickel_lb_left = lb_left;
    }
    for (int k = 0; k < 7; ++k) report_.linebackers[std::size_t(k)] = lb_[std::size_t(k)];
    // A concept designed to one side is run to the star (#34 round 2): if the other side's #1 is clearly
    // the better receiver (quality by more than 0.05), the routes and the read are mirrored - A's route
    // to Y, B's to X - and the read starts on his side. (T: designed left, dagger's deep dig and its first
    // read always went to receiver A: a 99 on the right gained a third of what a 99 on the left did.)
    {
        const PassConcept& c = pass_concept();
        if (c.side != 0 && !c.te_concept && setup.run < 0) {
            const int mine = c.side > 0 ? 0 : 3, other = c.side > 0 ? 3 : 0;
            mirror_ = receiver_quality(other) > receiver_quality(mine) + Scalar(0.05);
            star_side_ = abs(receiver_quality(other) - receiver_quality(mine)) > Scalar(0.05); // a clear star: his side, not the look (step 5)
        }
    }
    auto spot_of = [&](int i) {
        // The play's formation (#138, data/plays/formations.json); personnel spots are given with the tight end left.
        const Formation& fm = setup.run >= 0 ? play_library().formation_of_run(setup.run) : play_library().formation_of_pass(setup.play);
        auto te_sided = [&](Vec2 v) { return Vec2{v.x, setup.te_side > 0 ? v.y : -v.y}; };
        Vec2 p = fm.spots[std::size_t(i)];
        if (i == te_) p = te_sided(fm.inline_te);
        if (i == te2_) p = te_sided(fm.second_te);
        if (i == fb_) p = te_sided(fm.fullback);   // offset behind the guard
        if (i == wing_) p = te_sided(fm.wing);     // a yard off, outside the tight end
        if (i == 4 && setup.run < 0) p.y = Scalar(1.5) * back_side_;
        if (i == 4 && setup.run >= 0) {
            // The back lines up away from the hole (he takes it across the QB's face) - except on
            // counter, where he's on the play side and his counter step is the fake.
            const RunConcept& rb = run_book()[static_cast<std::size_t>(setup.run) % run_book().size()];
            const Scalar side = rb.hole_y >= 0 ? Scalar(1) : Scalar(-1);
            p.y = (rb.scheme == RunScheme::Counter ? Scalar(1.5) : Scalar(-1.5)) * side;
        }
        return p * kMetresPerYard;
    };
    for (int i = 0; i < 5; ++i) {
        const Vec2 spot = spot_of(i);
        SkillRatings sr = setup.receivers[std::size_t(i)];
        if (inline_te(i) || i == wing_ || i == flex_) sr.weight = setup.te_block.weight; // a tight end's frame
        if (i == fb_) sr.weight = setup.fb_block.weight;
        BodyParams bp = skill_params(sr);
        // Width while standing: a wide receiver x0.95 (the back, tight ends and the fullback as they are).
        if (setup.width_by_group && i != 4 && !inline_te(i) && i != wing_ && i != flex_ && i != fb_) bp.radius *= kWidthWide;
        receivers_[std::size_t(i)] = w_.add_body(Side::Offense, effort(bp, i), spot, {1, 0});
        build_path(i, spot);
    }

    // Defence: two corners, two nickels, a linebacker, two safeties. Spots and jobs by coverage.
    for (int i = 0; i < 5; ++i) start_[std::size_t(i)] = spot_of(i);
    Vec2 spots[7];
    setup_coverage(spots);
    // The goal-line front (section 16, *Fronts*): the box walks up a yard and a half to fill the C
    // gaps the line leaves (no closer than 2.5 yd).
    if (setup.full_line && setup.front == Front::GoalLine) {
        for (Vec2& p : spots)
            if (p.x <= 7 && abs(p.y) <= Scalar(6)) p.x = max(p.x - Scalar(1.5), Scalar(2.5));
    }
    if (setup.full_line) shift_box(spots);
    if (setup.full_line) misalign(spots);
    if (setup.run < 0) freelance_pass(spots);
    for (int i = 0; i < 7; ++i) {
        BodyParams bp = skill_params(setup_.defenders[std::size_t(i)]);
        // Width while standing: the corners (slots 0, 1) and the nickels (2, 3 when not a linebacker or the big nickel's
        // third safety) x0.95.
        const bool wide_db = i < 2 || ((i == 2 || i == 3) && !lb_[std::size_t(i)] && !(i == 2 && report_.package == DefPackage::BigNickel));
        if (setup_.width_by_group && wide_db) bp.radius *= kWidthWide;
        defenders_[std::size_t(i)] = w_.add_body(Side::Defense, effort(bp, 5 + i), spots[i] * kMetresPerYard, {-1, 0});
    }
    // A timed blitz (T; Rob 2026-11-18): a blitzer creeps and times the snap count, so he's
    // already moving at the snap toward his gap, with chance 0.45 + 0.5 x anticipation (0.83 at
    // 75); otherwise he's flat-footed. From depth (over 5.5 yd: the Cover 1 robber) at 2.5 + 3 x
    // anticipation m/s (4.75 at 75); walked up already (Cover 0, fire zone: 4.5-5 yd) a shorter
    // run-up, 0.5 + 2 x anticipation m/s (2.0 at 75). (Standing still, the robber reached the line
    // from 6 yd at 1.0-1.1 s; timed, 0.82 s on average, 0.66 at anticipation 95.)
    if (setup.full_line) {
        for (int i = 0; i < 7; ++i) {
            const Role& r = roles_[std::size_t(i)];
            if (r.job != Job::Blitz) continue;
            const Scalar a = unit(setup_.defenders[std::size_t(i)].trigger);
            if (w_.rng().next_unit() >= Scalar(0.45) + Scalar(0.5) * a) continue;
            const Body& b = w_.body(defenders_[std::size_t(i)]);
            const Vec2 dir = normalized_or(Vec2{Scalar(0.2), r.landmark.y} - b.pos, {-1, 0});
            const bool deep = b.pos.x > yards(5.5);
            w_.set_velocity(defenders_[std::size_t(i)], dir * (deep ? Scalar(2.5) + Scalar(3) * a : Scalar(0.5) + Scalar(2) * a));
        }
    }

    if (setup.full_line) {
        // Offensive line just off the ball, LT on the left (+y); four rushers across from them.
        const Scalar ol_y[5] = {2.8, 1.4, 0, -1.4, -2.8};
        for (int i = 0; i < 5; ++i) {
            BodyParams bp = body_params_from(setup_.line[std::size_t(i)]);
            if (setup_.width_by_group) bp.radius *= kWidthLine; // width while standing: linemen x1.1
            ol_[std::size_t(i)] = w_.add_body(Side::Offense, effort(bp, 12 + i), {-0.6, ol_y[i]}, {1, 0});
        }
        // The front (section 16, *Fronts*): where each lineman lines up across (m; 0 the left end,
        // 1 the left tackle, 2 the right tackle, 3 the right end).
        // Against a tight end the end on his side stays put: on the tight end's inside shoulder (a 7
        // technique). (T: aligned outside him, a 9, the tackle's reach got harder and the slot's
        // stalk block on the nickel was lost: 3.5 a carry from 11 personnel.)
        Scalar dl_y[4];
        front_y(setup.front, dl_y);
        for (int i = 0; i < 4; ++i) dl_start_y_[std::size_t(i)] = dl_y[i];
        for (int i = 0; i < 4; ++i) {
            BodyParams bp = body_params_from(setup.rush[std::size_t(i)]);
            if (setup.width_by_group) bp.radius *= kWidthLine; // width while standing: linemen x1.1
            dl_[std::size_t(i)] = w_.add_body(Side::Defense, effort(bp, 17 + i), {0.7, dl_y[i]}, {-1, 0});
            // A slant: his first step is flat into the next gap over.
            if (setup.slant != 0) w_.set_velocity(dl_[std::size_t(i)], Vec2{0, Scalar(setup.slant) * kSlantStep});
        }
        // Man protection: tackles on the ends, guards on the tackles, the center helps. Gap runs
        // assign their own blocks (down blocks, the centre blocking back, pullers).
        if (setup.run >= 0) {
            declare_protection(true); // the Mike callout: the line blocks a run off it too
            const RunConcept& rcg = run_book()[static_cast<std::size_t>(setup.run) % run_book().size()];
            scheme_ = rcg.scheme;
            if (rcg.scheme == RunScheme::Power || rcg.scheme == RunScheme::Counter || rcg.scheme == RunScheme::Trap) plan_gap_blocks(rcg);
        } else if (!setup.classic_qb) {
            declare_protection(); // the count, the Mike, the slide (13 4.2)
        }
        for (int i = 0; i < 4; ++i) {
            const Vec2 outside{0, dl_y[i] > 0 ? Scalar(1) : Scalar(-1)};
            // In the goal-line front the ends are in the B gaps, inside the tackles: they rush
            // straight through like tackles.
            const bool edge = (i == 0 || i == 3) && setup.front != Front::GoalLine;
            const std::size_t bo = std::size_t(pair_ol_[std::size_t(i)]);
            if (bo == 6) {
// A full slide: the back blocks the backside end (a back against an end: he loses
// most of them - 13 4.4).
const SkillRatings& rb = setup.receivers[4];
LinemanRatings br = LinemanRatings::overall(55, rb.weight);
br.strength = std::max(30, rb.break_tackle - 20);
br.technique = std::max(30, rb.card.get(Rating::PassBlockTechnique, rb.blocking) + kBackPickup); // #184 item 37: his pass-block technique (was anticipation - 20)
br.trigger = rb.trigger;
br.speed = rb.speed;
pairs_.push_back(std::make_unique<RushPair>(w_, receivers_[4], dl_[std::size_t(i)], br, setup.rush[std::size_t(i)],
                                            edge ? RushStyle::Balanced : RushStyle::Power, outside, edge));
pairs_.back()->set_expecting(); // he's coming from the backfield to meet him: hands from 2 m
continue;
            }
            pairs_.push_back(std::make_unique<RushPair>(w_, ol_[bo], dl_[std::size_t(i)], setup_.line[bo], setup.rush[std::size_t(i)],
                                        edge ? RushStyle::Balanced : RushStyle::Power, outside, edge));
            // The tackle sets to the end's width (section 16, *Fronts*; T): an end lined up wider than
            // the even front's (or slanting out) gets a kick step with him - 0.8 m/s back and 1 m/s out
            // per 1.1 m of extra width. (T: without it the wide 9 got home first on 48% of dropbacks,
            // a weak-side end 0.3 m wider 11%; the even front's ends 0.6%. Any faster and the wide
            // end never won.)
            Scalar extra = abs(dl_y[i]) - kEvenY[0];
            if (Scalar(setup.slant) * outside.y > 0) extra += kSlantGap; // the end slanting out: he kicks with him
            if (setup.run < 0 && edge && extra > 0) w_.set_velocity(ol_[bo], Vec2{-Scalar(0.8), outside.y * extra / Scalar(1.1)});
        }
        if (setup_.pass_clock < 8) setup_.pass_clock = 8; // the rush is the clock now
        if (setup.run >= 0) {
            for (auto& p : pairs_) p->set_run(true);
            const RunConcept& rcz = run_book()[static_cast<std::size_t>(setup.run) % run_book().size()];
            if (gap_scheme_) setup_gap_pairs();
            front_run_edges(dl_y);
            if (rcz.scheme == RunScheme::InsideZone) { // inside zone (the dive stays man-blocked)
// Inside zone vs the even front: play side p = sign of the aim.
zone_scheme_ = true;
const bool left = rcz.hole_y >= 0;
double_pair_ = left ? 1 : 2;                   // the play-side tackle (2i)
const int off = left ? 3 : 0;                  // the backside end: unblocked
pair_off_[std::size_t(off)] = true;
pairs_[std::size_t(off)]->set_cutoff();
cutoff_ol_ = left ? 4 : 0;                     // the backside tackle
pairs_[std::size_t(double_pair_)]->set_double(setup_.line[2]);
center_released_ = false;
if (w_.rng().next_unit() < Scalar(0.1) * (1 - unit(setup_.line[2].trigger)))
    early_release_tick_ = 9 + static_cast<int>(w_.rng().next_below(7)); // leaves at 0.15-0.25 s
// The end slow-plays a yard inside his spot for the QB threat, or crashes the mesh.
end_crash_ = w_.rng().next_unit() < Scalar(0.4); // 11 9.1: 0.15 + 0.5 x shoots gaps (0.5) - 0.3 x QB run threat (none yet)
const Scalar ey = dl_y[off]; // metres
end_spot_y_ = ey - (ey > 0 ? 1 : -1) * yards(1);
            }
            setup_te_run();
        }
    }
    if (setup.run >= 0) setup_option();

    trail_.resize(w_.bodies().size());
    for (const Body& b : w_.bodies()) trail_[b.id].fill(b.pos);
    eye_spot_ = start_eyes();
    eye_trail_.fill(eye_spot_);
    // A good quarterback holds the middle safety with his eyes before he opens to his first read.
    look_off_ = w_.rng().next_unit() < Scalar(0.2) + Scalar(0.6) * unit(setup.qb.trigger_r()); // (#89 one owner, Rob 2026-12-02: anticipation)
    report_.rushers = setup.full_line && setup.run < 0 ? 4 : 0;
    for (int i = 0; i < 7; ++i) {
        if (roles_[std::size_t(i)].job == Job::Blitz && setup.run < 0) ++report_.rushers;
    }
    start_mike_ = w_.body(defenders_[setup.run >= 0 && mike_ >= 0 ? std::size_t(mike_) : 4]).pos; // a run: the declared Mike
    // The back's key: inside zone reads the first lineman play side of the centre (the play-side
    // tackle), outside zone the play-side end. He sees it right with chance 0.55 + 0.45 x vision.
    if (setup.run < 0 && setup.full_line && !setup.classic_qb) setup_pressure(); // stunt, creeper, hot count
    if (setup.run >= 0 && setup.full_line) {
        const Scalar aim = run_book()[static_cast<std::size_t>(setup.run) % run_book().size()].hole_y;
        if (scheme_ == RunScheme::InsideZone) key_dl_ = aim >= 0 ? 1 : 2;
        else if (scheme_ == RunScheme::OutsideZone) key_dl_ = aim >= 0 ? 0 : 3;
        key_seen_right_ = w_.rng().next_unit() < rating_curve(setup.receivers[4].vision, Scalar(0.92), Scalar(0.84), Scalar(0.72), Scalar(0.60)); // #184 item 119
        key_wrong_lane_ = 1 + static_cast<int>(w_.rng().next_below(2)); // a random other lane (bend or bounce)
    }
    center_sees_ = 3 + reaction_lag(setup_.line[2].trigger); // #184 item 33 (3 ticks fixed on top)
    // Run recognition, counted from the snap: on a designed run each defender plays his pass job
    // until he reads run off his keys (the line's first step, the back, his receiver blocking him) -
    // box players first, flat players next, deep players last (they must not bite on a play-action
    // fake). Play recognition shortens it. Once he's read it he fills (see defender_ai).
    run_seen_.fill(0);
    if (setup.run >= 0) {
        for (int i = 0; i < 7; ++i) {
            const Job j = roles_[std::size_t(i)].job;
            const Scalar pr = unit(setup_.defenders[std::size_t(i)].reading_offense);
            Scalar base = Scalar(0.55), spread = Scalar(0.3);// curl-flat players
            if (j == Job::Hook || j == Job::MiddleHole || j == Job::TampaMike || j == Job::Robber || j == Job::Apex ||
j == Job::BracketIn || (j == Job::Man && man_[std::size_t(i)] == 4)) {
base = Scalar(0.3);                                          // the box: read the line, fill
spread = Scalar(0.25);
            } else if (j == Job::Blitz) {
base = Scalar(0.6);                                          // a blitzer rushes the passer until he sees the handoff
spread = Scalar(0.3);
            } else if (j == Job::Man) {
base = Scalar(0.55);                                         // man: eyes on his receiver, who runs him off first
spread = Scalar(0.35);
            } else if (j == Job::HardFlat) {
base = Scalar(0.45);                                         // his receiver blocks him / the squat corner's force read
spread = Scalar(0.3);
            } else if (j == Job::DeepHalf) {
base = Scalar(0.6);                                          // two-high safety: the alley player
spread = Scalar(0.35);
            } else if (j == Job::QuarterSafety || j == Job::PalmsSafety) {
base = Scalar(j == Job::QuarterSafety ? 0.6 : 0.45);                                         // quarters safety: run-first, keyed on #2 blocking
spread = Scalar(0.3);
            } else if (j == Job::DeepThird || j == Job::PostSafety || j == Job::FreeSafety || j == Job::QuarterCorner ||
       j == Job::PalmsCorner || j == Job::BracketOver) {
base = Scalar(0.8);                                          // deep: pass first
spread = Scalar(0.5);
            }
            // Aggression (Rob 2026-11-19; rulebook section 23): the impulsive commit sooner (x0.8 at
            // 100), the patient wait to confirm (x1.2 at 0) - on a real run he's there first, on
            // play-action he's fooled longer (below).
            const Scalar ag = unit(setup_.defenders[std::size_t(i)].aggression);
            // #184 item 40: the box reads run 0.25 / 0.35 / 0.50 / 0.65 s at 99 / 75 / 50 / 30 play recognition; the other
            // jobs keep their offsets from the box (base - 0.3) and their spread.
            const int prr = setup_.defenders[std::size_t(i)].reading_offense;
            const Scalar read_t = rating_curve(prr, Scalar(0.25), Scalar(0.35), Scalar(0.50), Scalar(0.65)) + (base - Scalar(0.3)) + (spread - Scalar(0.25)) * (1 - pr);
            run_seen_[std::size_t(i)] = static_cast<int>(std::lround(max(Scalar(0.1), read_t) * (Scalar(1.2) - Scalar(0.4) * ag) * kTicksPerSecond));
        }
    }
    assign_run_fits();
    // #184 items 77, 79, 111: the QB's swings this play.
    heat_swing_ = (2 * rng01() - 1) * Scalar(0.15);
    lane_judge_ = 1 + (2 * rng01() - 1) * rating_curve(setup_.qb.pocket, Scalar(0.10), Scalar(0.20), Scalar(0.35), Scalar(0.50));
    sell_swing_ = (2 * rng01() - 1) * Scalar(0.05);
    // Play-action (Rob 2026-11-18; T): the defenders who key the backfield bite on the fake - the
    // box (hook, middle hole, Tampa Mike, robber, apex, curl-flat, the man on the back) and the
    // run-first safeties (quarters, palms). He reads it as a run at his run-recognition time (as on
    // a designed run) and sees the pass 0.1 + 0.6 x (1 - play recognition) s after the fake ends
    // (0.25 s at 75). Man defenders on a receiver and deep players don't bite.
    if (setup.run < 0 && setup.full_line && pass_concept().fake > 0) {
        pa_hole_y_ = (te_ >= 0 && setup.te_side > 0) || te_ < 0 ? -yards(1.5) : yards(1.5); // away from the tight end
        if (pass_concept().boot) {
            // The boot: the fake is the outside zone toward the tight end, the QB rolls the other way.
            pa_hole_y_ = -pa_hole_y_ * 2;
            boot_y_ = (pa_hole_y_ > 0 ? -1 : 1) * yards(5); // 5 yd across, away from the fake
        }
        // The rush reads the fake (Rob 2026-11-19; T): with the line firing out to sell the run for
        // the length of the fake, each defensive lineman plays run - squeezing toward the mesh at 45%
        // drive, no rush moves - until he reads pass, 0.3 + 0.35 x (1 - anticipation) s + 0.15 s for
        // the line's sell (0.54 s at 75).
        // #89 F: his play fake sells it longer: + kPlayFake x (play fake - 0.75) s on every read of it (+0.1 s at
        // 99, -0.14 s at 40).
        // #184 item 111: +0.12 / 0 / -0.10 / -0.18 s at 99 / 75 / 50 / 30 play fake, with a swing this play.
        const Scalar fake_sell = rating_curve(setup.qb.play_fake_r(), Scalar(0.12), Scalar(0), Scalar(-0.10), Scalar(-0.18), false) + sell_swing_;
        for (int k = 0; k < 4; ++k) {
            // #184 item 40: the rush reads pass 0.40 / 0.55 / 0.70 / 0.85 s by play recognition (the line's sell in it).
            const Scalar read = rating_curve(setup.rush[std::size_t(k)].reading_defense_r(), Scalar(0.40), Scalar(0.55), Scalar(0.70), Scalar(0.85)) + kPlayFakeRush * fake_sell;
            pa_read_tick_[std::size_t(k)] = static_cast<int>(std::lround(read * kTicksPerSecond));
        }
        // #98 the alignment (Rob 2026-11-30; docs/research/play-action-and-fakes-evidence.md): under centre the QB turns
        // his back and the mesh looks like the real run - the full bite; from the gun the bite (from his read of run
        // to his read of pass) is kPaGunLight of it in normal and light personnel, kPaGunHeavy with two tight ends or
        // two backs (the heavy look sells the run by itself).
        const int backs = setup.personnel / 10, tes = setup.personnel % 10;
        align_full_ = uc_ ? Scalar(1) : (backs >= 2 || tes >= 2) ? kPaGunHeavy : kPaGunLight;
        const Scalar align = align_full_ * setup.pa_bite;
        report_.pa_align = align;
        for (int i = 0; i < 7; ++i) {
            const std::size_t u = std::size_t(i);
            const Job j = roles_[u].job;
            const bool box = j == Job::Hook || j == Job::MiddleHole || j == Job::TampaMike || j == Job::Robber || j == Job::Apex ||
             j == Job::CurlFlat || (j == Job::Man && man_[u] == 4);
            const bool safety = j == Job::QuarterSafety || j == Job::PalmsSafety;
            if (!box && !safety) continue;
            const Scalar pr = unit(setup_.defenders[u].reading_offense);
            // Aggression (section 23): the impulsive bite sooner and stay fooled 0.2 s longer at 100
            // (0.2 s less at 0).
            const Scalar ag = unit(setup_.defenders[u].aggression);
            // #184 item 40: the box reads the run 0.25 / 0.35 / 0.50 / 0.65 s (a safety 0.15 s later); fooled 0.1 / 0.25 /
            // 0.5 / 0.7 s past the fake's end.
            const int prr = setup_.defenders[u].reading_offense;
            const Scalar from = (rating_curve(prr, Scalar(0.25), Scalar(0.35), Scalar(0.50), Scalar(0.65)) + (box ? Scalar(0) : Scalar(0.15))) * (Scalar(1.2) - Scalar(0.4) * ag);
            Scalar to = pass_concept().fake + rating_curve(prr, Scalar(0.1), Scalar(0.25), Scalar(0.5), Scalar(0.7)) + Scalar(0.1) * (ag - Scalar(0.5)) + fake_sell;
            if (to <= from) continue;
            // #184 item 52: the heavy look's (and under centre's) extra bite over the light gun x (1 - his play recognition).
            const Scalar my_align = (align_full_ > kPaGunLight ? kPaGunLight + (align_full_ - kPaGunLight) * (1 - pr) : align_full_) * setup.pa_bite;
            to = from + (to - from) * my_align; // #98: the alignment (from the gun, a shorter bite)
            if (to - from < kTickDt) continue;
            pa_bite_from_[u] = static_cast<int>(std::lround(from * kTicksPerSecond));
            pa_bite_to_[u] = static_cast<int>(std::lround(to * kTicksPerSecond));
        }
    }
    if (gap_scheme_) gap_pull_reads();
    // #184 item 55: each receiver reads the coverage pre-snap (man or zone, press or off, the shell) right 90 / 70 / 45 /
    // 25% by pre-snap; a disguised shell makes it wrong more often (x(1 - 0.3 x disguise quality)).
    for (std::size_t i = 0; i < 5; ++i)
        presnap_right_[i] = rng01() < rating_curve(setup_.receivers[i].presnap_r(), Scalar(0.90), Scalar(0.70), Scalar(0.45), Scalar(0.25)) *
                                          (disguised_ ? 1 - Scalar(0.3) * clamp(setup_.disguise_quality, Scalar(0), Scalar(1)) : Scalar(1));
    // #184 item 56: the back IDs his blitzer pre-snap 90 / 70 / 45 / 25% by pre-snap.
    back_ids_ = rng01() < rating_curve(setup_.receivers[4].presnap_r(), Scalar(0.90), Scalar(0.70), Scalar(0.45), Scalar(0.25));
    // #184 item 41: a free blocker sees the blitzer with chance 98 / 92 / 80 / 65% by play recognition (placeholders).
    for (std::size_t o = 0; o < 5; ++o)
        sees_blitz_[o] = rng01() < rating_curve(setup_.line[o].reading_defense_r(), Scalar(0.98), Scalar(0.92), Scalar(0.80), Scalar(0.65));
    roll_busts();
    for (int i = 0; i < 5; ++i) // #184 item 152: turn rate by his route's own depth (was the three depths' mean)
        w_.set_turn_rate(receivers_[std::size_t(i)], 10 + 6 * unit(setup_.receivers[std::size_t(i)].routes_r(route_class(i))));
    // #89 I: a freelancer on a run shoots a gap off his fit (boom or bust): the next gap over, either way.
    if (setup.run >= 0)
        for (int u = 0; u < 7; ++u)
            if (freelance_[std::size_t(u)] && fit_[std::size_t(u)] == RunFit::Gap) {
// #184 item 49: minor - he cheats half a gap (was: shot the next gap over).
gap_y_[std::size_t(u)] += (((setup_.seed >> (u + 3)) & 1) ? Scalar(1) : Scalar(-1)) * yards(0.9);
            }
    back_start_ = w_.body(receivers_[4]).pos;
    // Box count at the snap (logging): defenders within 7 yards deep and 5.1 across.
    if (setup.full_line) {
        for (const Body& b : w_.bodies()) {
            if (b.side == Side::Defense && b.pos.x <= yards(7) && abs(b.pos.y) <= yards(5.1)) ++report_.box_count;
        }
    }

    // The read engine's pre-snap read (shell, side, first read). No automatic 3rd-down stretch to the
    // sticks (Rob 2026-12-05); a per-route pre-play / pre-snap toggle replaces it (#174, not built).
    if (setup.run < 0 && !setup.classic_qb) presnap_read();
    if (setup.run < 0 && setup.full_line && !setup.classic_qb) setup_stay_in_and_motion();
    tag_roles();
    if (setup.run < 0 && !setup.classic_qb) setup_screen();

    ball_.state = BallState::Held;
    ball_.holder = qb_;
    ball_.pos = {w_.body(qb_).pos, Scalar(1.2)};
}

const PassConcept& PassPlay::pass_concept() const
{
    const auto& book = playbook();
    return book[static_cast<std::size_t>(setup_.play) % book.size()];
}

BodyId PassPlay::human_body() const { return phase_ == PlayPhase::AfterCatch ? carrier_ : qb_; }

PassReport PassPlay::run()
{
    while (!over()) step(nullptr);
    for (std::size_t k = 0; k < 4 && k < pairs_.size(); ++k)
        if (pairs_[k] && pairs_[k]->rusher() == dl_[k]) report_.shed_at[k] = pairs_[k]->shed_time();
    return report_;
}

Scalar PassPlay::normal()
{
    Scalar s = 0;
    for (int i = 0; i < 4; ++i) s += rng01();
    return (s - 2) * Scalar(1.7320508);
}

Vec2 PassPlay::seen(BodyId id, int lag) const
{
    return w_.read_trail(trail_[id], trail_pos_, lag);
}

int PassPlay::defender_lag(int i) const
{
    // #34 fix pass: 5.5 - 16 x (anticipation - 0.75) ticks, at least 1 - 1.7 at 99, 7.9 at 60 (was 3 + 10 x
    // (1 - anticipation): 3.1 / 5.5 / 7).
    // #184 item 33: one reaction lag (0.03 / 0.12 / 0.25 / 0.35 s at 99 / 75 / 50 / 30).
    return reaction_lag(setup_.defenders[std::size_t(i)].trigger);
}

// Nearest defender to where the receiver is heading over the next moment.
Scalar PassPlay::separation_of(int i) const
{
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const Vec2 soon = r.pos + r.vel * Scalar(0.3);
    Scalar best = 1e9;
    for (BodyId d : defenders_) best = min(best, length(w_.body(d).pos - soon));
    for (int k = 0; k < 4; ++k)
        if (dropping(k)) best = min(best, length(w_.body(dl_[std::size_t(k)]).pos - soon)); // a rusher in coverage covers too
    return best;
}

// On a blind step (#34 fix pass): the defender nearest the lane from the QB to where receiver i is
// heading (its last two thirds, within 5.5 yd), not counting i's own nearest man, whom he's
// watching - the robber, the hook dropper, the safety driving on it.
BodyId PassPlay::unseen_for(int i) const
{
    if (!blind_ || i < 0) return kNoBody;
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const Vec2 qb = w_.body(qb_).pos, spot = predict_route(i, Scalar(0.8));
    BodyId cover = kNoBody, out = kNoBody;
    Scalar dc = 1e9, best = yards(5.5);
    for (BodyId d : defenders_) {
        const Scalar dd = length(w_.body(d).pos - r.pos);
        if (dd < dc) {
            dc = dd;
            cover = d;
        }
    }
    const Vec2 lane = spot - qb;
    for (BodyId d : defenders_) {
        const Body& b = w_.body(d);
        if (d == cover || b.is_down() || b.pos.x < 0) continue; // rushers aren't help
        const Scalar u = clamp(dot(b.pos - qb, lane) / max(length_sq(lane), Scalar(1e-6)), Scalar(0.33), Scalar(1));
        const Scalar off = length(qb + lane * u - b.pos);
        if (off < best) {
            best = off;
            out = d;
        }
    }
    return out;
}

Scalar PassPlay::separation_seen(int i) const
{
    const BodyId unseen = unseen_for(i);
    if (unseen == kNoBody) return separation_of(i);
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const Vec2 soon = r.pos + r.vel * Scalar(0.3);
    Scalar best = 1e9;
    for (BodyId d : defenders_)
        if (d != unseen) best = min(best, length(w_.body(d).pos - soon));
    for (int k = 0; k < 4; ++k)
        if (dropping(k)) best = min(best, length(w_.body(dl_[std::size_t(k)]).pos - soon));
    return best;
}

// Where receiver i will be after t seconds if he keeps running his route.
Vec2 PassPlay::predict_route(int i, Scalar t) const
{
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const auto& path = paths_[std::size_t(i)];
    Scalar budget = max(length(r.vel), Scalar(0.85) * r.params.sprint_speed) * t;
    Vec2 at = r.pos;
    for (std::size_t k = static_cast<std::size_t>(waypoint_[std::size_t(i)]); k < path.size(); ++k) {
        const Scalar seg = length(path[k] - at);
        if (seg >= budget) return at + normalized_or(path[k] - at, {1, 0}) * budget;
        budget -= seg;
        at = path[k];
    }
    return at; // settled at the end of the route
}

// ---------------------------------------------------------------------------------------------
void PassPlay::step(const Input* human, const Input* defence)
{
    if (over()) return;
    human_now_ = human != nullptr;
    std::vector<BodyInput> frame;

    // Quarterback (finishing a throwing motion first).
    if (phase_ == PlayPhase::Dropback && release_ticks_ > 0 && (release_ticks_ = std::max(0, release_ticks_ - w_.step_ticks())) == 0) release();
    Input qb_in;
    if (phase_ == PlayPhase::Dropback && release_ticks_ > 0) {
        // Set and throwing: no new decisions until the ball is out.
        // #184 item 110: the arm comes forward in the windup's last 40%; a free rusher reaching arm's length then hits the
        // throw (before it, it stays a sack).
        if (!hit_throw_ && release_ticks_ * 10 <= release_total_ * 4 && setup_.full_line && nearest_free_rusher() < kContactRadius * 2 + Scalar(0.6))
            hit_throw_ = true;
    } else if (phase_ == PlayPhase::Dropback && is_run()) {
        qb_in = run_qb_ai();
    } else if (phase_ == PlayPhase::Dropback && !setup_.classic_qb && w_.time() < snap_time()) {
        // The snap is on its way back to him: nothing to do yet (a button held now is the hike).
        if (human) {
            prev_buttons_ = human->buttons;
            human_seen_ = true;
        }
    } else if (phase_ == PlayPhase::Dropback) {
        if (human) {
            // Your drop (Rob 2026-12-03): he takes the play's drop on his own until you push the stick; from then
            // on he goes where you steer him.
            if (!took_stick_ && length(human->move()) > kTakeStick) took_stick_ = true;
            qb_in = took_stick_ ? Input::from_stick(human->move(), human->buttons & kButtonSprint) : human_drop();
            // A button still held from snapping the ball isn't a throw: only a new press counts.
            const std::uint16_t pressed = human_seen_ ? static_cast<std::uint16_t>(human->buttons & ~prev_buttons_) : std::uint16_t(0);
            human_seen_ = true;
            prev_buttons_ = human->buttons;
            for (int i = 0; i < 5; ++i) {
if (pressed & kReceiverButtons[i]) {
    const ThrowType type = human->held(kButtonSprint) ? ThrowType::Lob
        : human->held(kButtonSixth)                        ? ThrowType::Touch
                                                           : ThrowType::Bullet;
    throw_to(i, type);
    break;
}
            }
        } else {
            qb_in = qb_ai();
        }
    }
    if (carrier_ == qb_ && contact_) {
        // A scrambling QB is a ball carrier like any other; a sneak goes straight ahead.
        const std::vector<BodyId> defs(defenders_.begin(), defenders_.end());
        Vec2 stick = report_.sneak ? Vec2{1, 0} : open_field_run(w_, carrier_, defs, contact_.get(), &field_misread_);
        // A zone-read keep: out the backside, to 7 yd across, until he's past the line.
        const Body& qbb = w_.body(qb_);
        if (report_.qb_keep && qbb.pos.x < yards(1)) stick = normalized_or(Vec2{yards(1), keep_side_ * yards(8)} - qbb.pos, {1, 0});
        qb_in = contact_->carrier_input(human, stick);
    }
    frame.push_back({qb_, qb_in});

    convert_routes();
    for (int i = 0; i < 5; ++i) {
        const BodyId id = receivers_[std::size_t(i)];
        Input in;
        if (id == carrier_ && contact_) {
            const std::vector<BodyId> defs(defenders_.begin(), defenders_.end());
            const Vec2 ai = is_run() && i == 4 ? run_direction() : open_field_run(w_, carrier_, defs, contact_.get(), &field_misread_);
            in = contact_->carrier_input(human, ai);
        } else if (is_run() && i == 4 && (phase_ == PlayPhase::Dropback || report_.qb_keep)) {
            // (A zone-read keep: he carries out the fake through the hole - T: stopping at the mesh he
            // stood in the QB's way.)
            in = report_.qb_keep ? Input::from_stick(steer_to(w_.body(id).pos, {yards(3), w_.body(id).pos.y}, Scalar(0.5)), kButtonSprint) : run_back_ai();
        } else if (i == 4 && pass_concept().fake > 0 && phase_ == PlayPhase::Dropback && w_.time() < pass_concept().fake + Scalar(0.15)) {
            // Play-action: the back carries out the fake through the mesh toward the hole.
            in = Input::from_stick(steer_to(w_.body(id).pos, {yards(1), pa_hole_y_}, Scalar(0.5)), kButtonSprint);
        } else if (i == 4 && !back_blocking_ && phase_ == PlayPhase::Dropback && w_.time() < back_release_) {
            // Check-release (13 4.4): he sets beside the QB on the man side, scanning, until his release.
            const Vec2 q = w_.body(qb_).pos;
            in = Input::from_stick(steer_to(w_.body(id).pos, q + Vec2{Scalar(0.6), -static_cast<Scalar>(slide_) * yards(1)}, Scalar(0.5)));
        } else if (i == 4 && back_blocking_ && phase_ == PlayPhase::Dropback) {
            for (const Pickup& pk : pickups_) {
if (pk.back) in = pk.pair->blocker_input(w_.body(qb_).pos);
            }
        } else {
            in = receiver_ai(i);
            pin_lean(i, in);
        }
        frame.push_back({id, in});
    }
    if (contact_) {
        contact_->tackler_inputs(frame);
        // A zone-read keep: the end who crashed has committed to the back - he carries on after him
        // for 0.6 s before he can turn (T: turning at once he ran the QB down: -3.6 a keep).
        if (report_.qb_keep && end_crash_ && static_cast<int>(w_.tick()) < keep_fooled_until_) {
            for (int k = 0; k < 4; ++k) {
if (!pair_off_[std::size_t(k)]) continue;
const Body& de = w_.body(dl_[std::size_t(k)]);
// He overshoots inside: through where the back was, 2 yd on.
const Vec2 rb = w_.body(receivers_[4]).pos - Vec2{0, keep_side_ * yards(2)};
for (BodyInput& bi : frame)
    if (bi.id == dl_[std::size_t(k)]) bi.input = Input::from_stick(steer_to(de.pos, rb, Scalar(0.3)), kButtonSprint);
            }
        }
        // Defenders who haven't read run yet keep going where their pass job was taking them. Box
        // defenders who have read it fit their gap first: they hold it, a yard and a half deep,
        // until the back commits to it (within 1.5 yards of it across) or crosses the line - only
        // then do they pursue. Pick the right gap and nobody's there; pick a filled one and he's
        // stuffed.
        const Body& bc = w_.body(carrier_);
        // The unblocked end keeps slow-playing for 0.25 s after the handoff (unless he crashed; T: 11 9.1 says 0.15, but our back reaches the hole later).
        for (std::size_t k = 0; k < 4 && zone_scheme_ && !end_crash_; ++k) {
            if (!pair_off_[k] || pairs_[k]->engaged() || w_.time() > report_.time_to_throw + Scalar(0.25)) continue;
            const BodyId id = dl_[k];
            const Body& de = w_.body(id);
            for (BodyInput& bi : frame) {
if (bi.id == id && !de.is_down()) bi.input = Input::from_stick(steer_to(de.pos, {0, end_spot_y_}, Scalar(0.3)), kButtonSprint);
            }
        }
        for (int i = 0; i < 7 && is_run(); ++i) {
            const BodyId id = defenders_[std::size_t(i)];
            const Body& d = w_.body(id);
            if (d.is_down()) continue;
            Vec2 to;
            const std::size_t u = std::size_t(i);
            if (static_cast<int>(w_.tick()) < run_seen_[u]) {
to = prev_target_[u];
            } else if (fit_[u] == RunFit::Gap) {
const Scalar gy = gap_y_[u];
if (bc.pos.x > yards(0.5) || abs(bc.pos.y - gy) < yards(1.5)) continue; // the back committed: pursue
// A blitzer comes through his gap into the backfield; a shooter attacks a yard into
// it; one who stays home sits a yard deep.
to = {roles_[u].job == Job::Blitz ? -yards(4) : (shoot_[u] ? -yards(1) : yards(1)), gy};
            } else if (fit_[u] == RunFit::Force) {
// Squeeze to a yard outside the last blocker, outside arm free, until the ball
// comes outside or crosses the line - then turn it in.
if (bc.pos.x > yards(0.5) || bc.pos.y * fit_side_[u] > yards(3.5)) continue;
to = {yards(1.5), fit_side_[u] * yards(4.6)};
            } else if (fit_[u] == RunFit::Alley) {
// A yard inside the force, 3-4 deep, until the ball declares a side.
if (bc.pos.x > yards(0.5) || bc.pos.y * fit_side_[u] > yards(1.5)) continue;
to = {yards(3.5), fit_side_[u] * yards(3.6)};
            } else {
continue;
            }
            for (BodyInput& bi : frame) {
if (bi.id == id) bi.input = Input::from_stick(steer_to(d.pos, to, Scalar(0.5)), kButtonSprint);
            }
        }
    } else {
        if (setup_.full_line && !is_run() && phase_ == PlayPhase::Dropback && !line_released_) protection();
        read_coverage();
        man_technique();
        assign_zone_matches();
        for (int i = 0; i < 7; ++i) frame.push_back({defenders_[std::size_t(i)], defender_ai(i)});
        // The mug look's bailers (Rob 2026-11-20; R: 13 8.2): a show step - half a yard forward for
        // 0.2 s - then they drop to their jobs.
        for (int i = 0; i < 7 && phase_ == PlayPhase::Dropback && w_.time() < Scalar(0.2); ++i) {
            const std::size_t u = std::size_t(i);
            if (!mug_[u] || roles_[u].job == Job::Blitz) continue;
            for (BodyInput& bi : frame)
if (bi.id == defenders_[u]) bi.input = Input::from_stick(Vec2{-1, 0} * Scalar(0.6));
        }
        // Play-action: a defender who bit plays the run - two yards downhill toward the fake -
        // until he sees the pass (pa_bite_).
        const int tk = static_cast<int>(w_.tick());
        for (int i = 0; i < 7 && phase_ == PlayPhase::Dropback; ++i) {
            const std::size_t u = std::size_t(i);
            if (pa_bite_to_[u] == 0 || tk < pa_bite_from_[u] || tk >= pa_bite_to_[u]) continue;
            const Body& d = w_.body(defenders_[u]);
            const Vec2 to{max(yards(1.5), d.pos.x - yards(2)), d.pos.y + (pa_hole_y_ - d.pos.y) * Scalar(0.3)};
            for (BodyInput& bi : frame)
if (bi.id == defenders_[u]) bi.input = Input::from_stick(steer_to(d.pos, to, Scalar(0.4)), kButtonSprint);
        }
        if (phase_ == PlayPhase::Dropback) pump_inputs(frame); // #98
    }
    if (setup_.full_line) line_inputs(frame);
    if (setup_.full_line && !is_run() && phase_ == PlayPhase::Dropback && !line_released_) {
        pressure_inputs(frame);
        stay_in_inputs(frame);
        chip_inputs(frame);
        help_inputs(frame);
    }
    if (setup_.full_line && !is_run() && !line_released_) screen_inputs(frame);
    if (defence && user_def_ != kNoBody) user_defence(*defence, frame); // (last: the last input for a body wins)

    w_.step(frame);
    if (contact_) contact_->after_step();
    if (setup_.full_line && !line_released_) {
        for (std::size_t k = 0; k < pairs_.size(); ++k) {
            if (pairs_[k]->after_step(w_.time()) == RushPair::Event::Hold) {
report_.holding = true;
if (setup_.fouls && rng01() < setup_.foul_rates.pass_holding_called)
    flag_offense(Foul::OffensiveHolding, k < 4 ? (pair_ol_[k] == 5 ? 5 + std::max(0, te_) : pair_ol_[k]) : -1);
            }
        }
        if (gap_scheme_) gap_contests();
        for (auto& sp : seal_pair_)
            if (sp) sp->after_step(w_.time());
        if (!is_run() && phase_ == PlayPhase::Dropback) pressure_after_step();
        for (auto& pk : pickups_) {
            if (pk.pair->after_step(w_.time()) == RushPair::Event::Hold) {
report_.holding = true;
if (setup_.fouls && rng01() < setup_.foul_rates.pass_holding_called) flag_offense(Foul::OffensiveHolding, pk.back ? 5 + 4 : 2);
            }
        }
    }
    if (setup_.fouls) check_fouls();
    // (Fast mode: the ball still moves a tick at a time, so a catch window isn't stepped over.)
    for (int k = 0; k < w_.step_ticks() && phase_ == PlayPhase::BallInAir; ++k) {
        step_ball(ball_);
        resolve_ball();
    }
    // The mesh: the back takes it once he's on the QB and the mesh time has come.
    if (is_run() && phase_ == PlayPhase::Dropback && report_.sneak && w_.time() >= Scalar(0.1)) {
        // The sneak: the QB keeps it behind the centre (a QB's carry ratings as a scramble's, his
        // own weight; he leans in: balance 80).
        report_.run = true;
        report_.time_to_throw = w_.time();
        SkillRatings q;
        q.weight = setup_.qb.weight;
        q.seeks_contact = setup_.qb.seeks_contact; // (#74: the QB's own, on his carries)
        q.elusiveness = 40;
        q.break_tackle = 55;
        q.ball_security = 75;
        q.leg_drive = 70;
        q.balance = 75; // #184 item 21: his own (the card, below), not a fixed 80
        q.reach_for_it = 90;
        qb_carries(q, setup_.qb.card);
        start_carry(qb_, q);
    }
    if (is_run() && phase_ == PlayPhase::Dropback && !option_read_ && (rpo_rcv_ >= 0 || setup_.zone_read) &&
        w_.time() >= run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()].mesh_time)
        option_mesh();
    if (is_run() && phase_ == PlayPhase::Dropback && !report_.rpo_throw) { // (an RPO pulled: he's winding up to throw)
        const RunConcept& rcn = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
        const Body& rb = w_.body(receivers_[4]);
        if (w_.time() >= rcn.mesh_time && (length(rb.pos - w_.body(qb_).pos) < Scalar(1.6) || w_.time() > rcn.mesh_time + Scalar(0.4))) {
            report_.run = true;
            report_.target = 4;
            report_.time_to_throw = w_.time();
            start_carry(receivers_[4], setup_.receivers[4]);
        }
    }
    after_step();
    log_events();
}

// Second-level blocks (the center climbing, receivers stalking): a back-seven defender
// with a blocker on him, between him and the ball, is walled off until he sheds (a
// ratings roll the first time he's caught: most get off in 0.5-1.5 s (T: 0.3-1.0 left too few long runs); about one in twelve never does,
// and he can still reach out of it for an arm tackle as the back goes by). Before the
// handoff only a pickup holds (run_pickups: someone coming through the line).
void PassPlay::second_level_walls()
{
    const Vec2 ball = w_.body(contact_ ? carrier_ : receivers_[4]).pos;
    const int tick = static_cast<int>(w_.tick());
    for (int i = 0; i < 7; ++i) {
        bool picked = false;
        for (int t : pickup_) picked = picked || t == i;
        if (!contact_ && !picked) continue;
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        bool on = false;
        BodyId by = kNoBody;
        auto check = [&](BodyId bid) {
            const Body& b = w_.body(bid);
            if (b.is_down() || length(b.pos - d.pos) > Scalar(1.15)) return;
            if (dot(normalized_or(ball - d.pos, {-1, 0}), b.pos - d.pos) > 0) {
on = true;
by = bid;
            }
        };
        int via = -1; // the pickup lineman who has him
        for (int o = 0; o < 5; ++o) {
            if (pickup_[std::size_t(o)] != i || !pickup_on(o) || beat_pickup_[std::size_t(i)]) continue;
            check(ol_[std::size_t(o)]);
            if (on && via < 0) via = o;
        }
        if (contact_ && !is_run()) {
            // A screen (Rob 2026-11-19): the stalking receivers and the linemen escorting it.
            for (int k = 0; k < 5; ++k)
if (stalk_[std::size_t(k)]) check(receivers_[std::size_t(k)]);
            for (int o = 0; o < 5; ++o)
if (escort_[std::size_t(o)]) check(ol_[std::size_t(o)]);
        } else if (contact_) {
            if (!gap_scheme_) check(ol_[2]);
            if (cutoff_ol_ >= 0) check(ol_[std::size_t(cutoff_ol_)]);
            for (int c : climbers_)
if (c >= 0) check(ol_[std::size_t(c)]);
            for (int q = 0; q < puller_count_; ++q) {
const Puller& pl = pullers_[std::size_t(q)];
if (pl.kind == PullKind::Wrap && pl.up && !piled_) check(ol_[std::size_t(pl.ol)]);
            }
            for (int k = 0; k < 4; ++k) check(receivers_[std::size_t(k)]);
        }
        // #89 T2-26/27: who has him - a lineman (his hustle finishes it) or a receiver (his blocking in space).
        int rk = -1, lo = via;
        for (int k = 0; k < 5; ++k)
            if (receivers_[std::size_t(k)] == by) rk = k;
        for (int o = 0; o < 5 && lo < 0; ++o)
            if (ol_[std::size_t(o)] == by) lo = o;
        const Scalar space = rk >= 0 ? unit(setup_.receivers[std::size_t(rk)].blocking) - Scalar(0.6) : Scalar(0);
        auto& until = walled_until_[std::size_t(i)];
        if (on && !walled_rolled_[std::size_t(i)]) {
            walled_rolled_[std::size_t(i)] = true;
            const SkillRatings& dr = setup_.defenders[std::size_t(i)];
            const Scalar t = unit(dr.block_shedding);
            const int mot = lo >= 0 ? setup_.line[std::size_t(lo)].motor : rk >= 0 ? setup_.receivers[std::size_t(rk)].motor : 15;
            const Scalar fin = max(Scalar(0.5), 1 + kFinish * (motor_h(mot) - Scalar(0.75)));
            if (via >= 0) {
// A lineman's pickup is a contest (Rob 2026-11-18). The defender slips it -
// dips under, rips past - with chance 0.03 + 0.04 x his speed at the line
// (m/s: a timed blitz's momentum) + 0.6 x (his speed and block shedding,
// averaged, - the lineman's footwork and technique, averaged), between 3%
// and 70%: about 0.25 for a timed robber at 5.5 m/s, 0.11 for a linebacker
// filling at 2 m/s, at even ratings (T: 0.05 + 0.06 per m/s let 40% of
// robbers through; at 0.4 x the ratings moved it only 11-14 points
// between extremes).
// Shoots gaps is a tendency (how often he tries), not a skill: it's not in
// the roll. Slipped, no pickup holds him again. Otherwise the lineman has
// him: 1.0-2.5 s, never free with chance 0.15 - 0.15 x (block shedding -
// 0.75), and a tighter hold than a stalk block (he can't reach out of it
// as easily).
const LinemanRatings& lr = setup_.line[std::size_t(via)];
const Scalar coming = max(Scalar(0), -d.vel.x);
const Scalar edge = Scalar(0.5) * (unit(dr.card.get(Rating::SpeedRush, 75)) + unit(dr.block_shedding)) - Scalar(0.5) * (unit(lr.footwork) + unit(lr.technique)); // (#184 item 11: speed rush, was speed)
const Scalar p_slip = clamp(Scalar(0.03) + Scalar(0.04) * coming + Scalar(0.6) * edge, Scalar(0.03), Scalar(0.7));
if (rng01() < p_slip) {
    beat_pickup_[std::size_t(i)] = true;
    until = tick;
} else {
    lineman_hold_[std::size_t(i)] = true;
    until = rng01() < Scalar(0.15) - Scalar(0.15) * (t - Scalar(0.75)) ? tick + 600 : tick + static_cast<int>(std::lround(fin * (60 + rng01() * 90)));
}
            } else {
until = rng01() < Scalar(0.08) - Scalar(0.15) * (t - Scalar(0.75)) + kSpaceNever * space
            ? tick + 600
            : tick + static_cast<int>(std::lround(fin * max(Scalar(0.4), 1 + kSpace * space) * (30 + rng01() * 60)));
            }
        }
        const bool held = on && tick < until;
        // A stalk block on a linebacker or safety is looser than a lineman's hands.
        // #89 T2-27: a receiver's block in space holds tighter (or looser) by his blocking in space - his grip on the
        // tackle reach x(0.45 + kSpaceGrip x (r - 0.6)), the defender's drive x(0.4 - kSpaceDrive x (r - 0.6)).
        const Scalar grip = lineman_hold_[std::size_t(i)] ? Scalar(0.6) : clamp(Scalar(0.45) + kSpaceGrip * space, Scalar(0.15), Scalar(0.75));
        if (contact_) contact_->set_blocked(defenders_[std::size_t(i)], held, grip, by);
        if (held) w_.set_modifiers(defenders_[std::size_t(i)], clamp(Scalar(0.4) - kSpaceDrive * space, Scalar(0.15), Scalar(0.7)), 0, 1);
    }
}

// Screens (Rob 2026-11-19; rulebook section 13, *Screens*). The bubble: the receivers on a Stalk
// route block the man over them from the snap; the screen's receiver is the bubble on the side the
// QB picked (the numbers: fewer underneath defenders), never a tight end's side. The back's slip
// screen: the line pass-sets, then at kScreenRelease the guard, centre and tackle on his side let
// their men go and release to lead it.
void PassPlay::setup_screen()
{
    const PassConcept& c = pass_concept();
    bool screen = false;
    for (int i = 0; i < 5; ++i) {
        const Route rt = route_of(i);
        stalk_[std::size_t(i)] = rt == Route::Stalk;
        screen = screen || rt == Route::Bubble || rt == Route::Screen;
    }
    if (!screen) return;
    if (route_of(4) == Route::Screen) {
        screen_rcv_ = 4;
        const Scalar side = start_[4].y >= 0 ? Scalar(1) : Scalar(-1);
        const int os[3] = {side > 0 ? 0 : 4, side > 0 ? 1 : 3, 2};
        for (int k = 0; k < 3; ++k) {
            escort_[std::size_t(os[k])] = true;
            // In front of the catch, stacked outward and downfield (yards).
            escort_spot_[os[k]] = Vec2{yards(Scalar(0.5) + Scalar(1.5) * Scalar(k)), side * yards(Scalar(6.5) - Scalar(1.5) * Scalar(k))};
        }
        report_.screen = 2;
        back_release_ = 0; // he slips out at once: no check, no blitz pickup (T: checking first he got to his spot after the ball)
        return;
    }
    // The bubble: #2 on the read side; a tight end there stalks instead, so the QB goes the other way.
    if (inline_te(read_receiver(1))) read_side_ = -read_side_;
    screen_rcv_ = read_receiver(1);
    (void)c;
    report_.screen = 1;
}

// The slip screen's linemen (setup_screen): from kScreenRelease, still on the dropback, each lets
// his man go and runs to his spot in front of the back; after the catch he leads - the nearest
// defender in front of the ball (the walls hold them, second_level_walls).
void PassPlay::screen_inputs(std::vector<BodyInput>& frame)
{
    if (screen_rcv_ != 4) return;
    const Scalar t = w_.time();
    if (t < kScreenRelease) return;
    auto set_in = [&](BodyId id, Input in) { // every entry for him (a blocker can have two: his pair's and a pickup's)
        bool found = false;
        for (BodyInput& bi : frame)
            if (bi.id == id) {
bi.input = in;
found = true;
            }
        if (!found) frame.push_back({id, in});
    };
    for (int o = 0; o < 5; ++o) {
        if (!escort_[std::size_t(o)]) continue;
        const BodyId me = ol_[std::size_t(o)];
        // Let his man go (once).
        for (auto& p : pairs_) {
            if (p->blocker() != me || p->inactive()) continue;
            const LinkId l = w_.link_between(me, p->rusher());
            if (l != kNoLink) w_.remove_link(l);
            p->set_inactive();
            // He lets him by and gets out: a clean first step toward his spot (T: still tangled with his
            // man he made 0.4-0.8 m by the throw).
            w_.set_velocity(me, normalized_or(escort_spot_[o] - w_.body(me).pos, {0, 1}) * Scalar(3));
        }
        const Body& mb = w_.body(me);
        Vec2 to = escort_spot_[o];
        if (contact_) {
            const Vec2 ball = w_.body(carrier_).pos;
            Scalar best = yards(8);
            for (BodyId d : defenders_) {
const Body& db = w_.body(d);
if (db.is_down() || db.pos.x < ball.x - yards(1)) continue;
const Scalar dd = length(db.pos - ball);
if (dd < best) {
    best = dd;
    to = db.pos + normalized_or(ball - db.pos, {-1, 0}) * Scalar(0.8);
}
            }
        }
        set_in(me, Input::from_stick(steer_to(mb.pos, to, Scalar(0.4)), kButtonSprint));
    }
}

// Options on inside zone (Rob 2026-11-19; rulebook section 17, *Options*). The RPO: the backside
// slot (a tight end's side: the other slot) runs a bubble, his #1 stalks, and the key is the
// defender nearest a spot 5 yd deep, two thirds of the way out to him - the overhang or apex who
// has to choose between the run and the bubble.
void PassPlay::setup_option()
{
    if (setup_.run < 0 || !setup_.full_line || scheme_ != RunScheme::InsideZone) return;
    const Scalar hole = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()].hole_y;
    if (setup_.rpo) {
        int r = hole >= 0 ? 2 : 1; // the backside slot
        if (inline_te(r) || r == fb_) r = 3 - r;
        if (inline_te(r) || r == fb_) return;
        rpo_rcv_ = r;
        screen_rcv_ = r;
        auto& path = paths_[std::size_t(r)];
        path.clear();
        const Vec2 spot = start_[std::size_t(r)];
        const Scalar outward = spot.y >= 0 ? 1 : -1;
        for (Vec2 p : route_shape(Route::Bubble)) path.push_back(spot + Vec2{p.x, p.y * outward} * kMetresPerYard);
        waypoint_[std::size_t(r)] = 0;
        const Vec2 look{yards(5), spot.y * Scalar(2) / 3};
        Scalar best = 1e9;
        for (int k = 0; k < 7; ++k) {
            const Vec2 d = w_.body(defenders_[std::size_t(k)]).pos;
            if (d.x > yards(9)) continue;
            if (length(d - look) < best) {
best = length(d - look);
rpo_key_ = k;
            }
        }
        if (rpo_key_ >= 0) rpo_key_start_ = w_.body(defenders_[std::size_t(rpo_key_)]).pos;
    }
    keep_side_ = hole >= 0 ? Scalar(-1) : Scalar(1);
}

// The mesh read (option plays): he reads it right with chance 0.6 + 0.35 x his reads. RPO: the key
// fits the run - half a yard inside where he was, or coming downhill faster than 1 m/s - and he
// throws the bubble; otherwise he hands it off. Zone read: the unblocked backside end crashes -
// within 2.5 yd of the back, or a yard inside his spot - and he keeps it, out the backside;
// otherwise he gives it.
bool PassPlay::option_mesh()
{
    option_read_ = true;
    const bool right = rng01() < Scalar(0.36) + Scalar(0.545) * unit(setup_.qb.reading_defense_r()); // #184 item 75: 90 / 77 / 63 / 52% // (#89 one owner, Rob 2026-12-02: coverage recognition)
    if (rpo_rcv_ >= 0 && rpo_key_ >= 0) {
        const Body& k = w_.body(defenders_[std::size_t(rpo_key_)]);
        const Scalar in = (abs(rpo_key_start_.y) - abs(k.pos.y));
        const bool fits = in > yards(0.5) || k.vel.x < -1 || rpo_key_start_.x - k.pos.x > yards(0.7);
        if (fits == right) {
            report_.rpo_throw = true;
            throw_to(rpo_rcv_, ThrowType::Bullet);
            return true;
        }
        return false;
    }
    if (setup_.zone_read) {
        int end = -1;
        for (int k = 0; k < 4; ++k)
            if (pair_off_[std::size_t(k)]) end = k;
        if (end < 0) return false;
        const Body& e = w_.body(dl_[std::size_t(end)]);
        // What the end is doing: crashing the mesh or slow-playing (passplay end_crash_); the
        // read's accuracy is the QB's (T: reading his position or speed instead, the slow-play's step
        // inside looked like a crash - kept on 60-88% of snaps and lost 1.6-2.6 a keep).
        (void)e;
        const bool crash = end_crash_;
        if (crash == right) {
            report_.qb_keep = true;
            report_.run = true;
            keep_fooled_until_ = static_cast<int>(w_.tick()) + kTicksPerSecond * 6 / 10;
            report_.time_to_throw = w_.time();
            SkillRatings q;
            q.weight = setup_.qb.weight;
            q.seeks_contact = setup_.qb.seeks_contact; // (#74: the QB's own, on his carries)
            q.elusiveness = 60;
            q.break_tackle = 50;
            q.ball_security = 65;
            qb_carries(q, setup_.qb.card);
            start_carry(qb_, q);
            // The end who crashed has committed to the back: no try at the QB for 0.6 s. The QB was riding
            // the mesh: he pulls it already moving, 4 m/s out the backside (T: from a standstill he made
            // 2-3 m/s by the time the end turned: -1.8 a keep).
            if (end_crash_ && contact_) contact_->hold_off(dl_[std::size_t(end)], kTicksPerSecond * 6 / 10);
            w_.set_velocity(qb_, normalized_or(Vec2{Scalar(0.4), keep_side_}, {0, 1}) * Scalar(4));
            return true;
        }
    }
    return false;
}

// Your QB's drop (rulebook 38, "Your drop"): as the AI's - he rides a play-action fake with the back, rolls out on a
// bootleg, or drops straight back to the play's set depth (drop_depth + drop_carry) and stands there. No pocket
// moves: sliding, climbing and escaping are yours, with the stick.
Input PassPlay::human_drop()
{
    const PassConcept& c = pass_concept();
    const Body& q = w_.body(qb_);
    const Scalar t = w_.time();
    if (c.fake > 0 && t < c.fake) {
        const Body& rb = w_.body(receivers_[4]);
        return Input::from_stick(steer_to(q.pos, rb.pos + rb.vel * Scalar(0.15), Scalar(0.6)));
    }
    const bool boot = boot_y_ != 0 && t >= c.fake;
    const Vec2 drop = boot ? Vec2{-yards(6), boot_y_} : Vec2{-yards(drop_depth(c.drop) + drop_carry(c.drop)), 0};
    if (!dropped_ && length(drop - q.pos) < Scalar(0.3)) dropped_ = true;
    if (dropped_) return Input{}; // set: he stands in the pocket
    return Input::from_stick(steer_arrive(q, drop, boot), boot ? kButtonSprint : kButtonNone);
}

Input PassPlay::pocket_move(Scalar depth_yards)
{
    const Body& q = w_.body(qb_);
    const Scalar t = w_.time();
    Vec2 drop{-yards(depth_yards), 0};
    // A bootleg: after the fake he rolls out to 6 yd deep, 5 across.
    const bool boot = boot_y_ != 0 && t >= pass_concept().fake;
    if (boot) drop = {-yards(6), boot_y_};
    // In the pocket: slide away from the nearest free rusher, step up if the edge closes.
    Scalar heat = 1e9;
    if (setup_.full_line) {
        for (BodyId d : rush_bodies()) {
            const Body& r = w_.body(d);
            if (r.is_down()) continue;
            const Scalar dist = length(r.pos - q.pos);
            heat = min(heat, dist);
            if (dist < 4 && t > Scalar(0.6)) drop += normalized_or(q.pos - r.pos, {-1, 0}) * min(Scalar(1.5), (4 - dist) * Scalar(0.6));
        }
        // #89 B (pocket presence, Rob): under 75 he bails backwards from the rush instead of sliding within the
        // pocket, 4 x (0.75 - pocket presence) yd deeper (1.4 yd at 40) once anyone is within 4 m.
        // #184 item 79: 0.3 / 0.6 / 1.0 / 1.6 yd deeper, continuous (was none at 75 and up).
        if (heat < 4 && t > Scalar(0.6) && !setup_.classic_qb) drop.x -= yards(rating_curve(setup_.qb.pocket, Scalar(0.3), Scalar(0.6), Scalar(1.0), Scalar(1.6)));
        const Scalar wide = boot ? yards(7) : Scalar(3);
        drop.y = clamp(drop.y, -wide, wide);
        drop.x = clamp(drop.x, -yards(10), -yards(kPocketFloor));
    }
    const bool rolling = boot && length(drop - q.pos) > Scalar(1.5);
    const bool sprint = heat < 3 || rolling;
    // Braking into the drop's spot the first time; after that (slides, hitches, the roll) as before.
    if (!dropped_ && length(drop - q.pos) < Scalar(0.3)) dropped_ = true;
    const Vec2 stick = dropped_ ? steer_to(q.pos, drop, 1.0) : steer_arrive(q, drop, sprint);
    return Input::from_stick(stick, sprint ? kButtonSprint : kButtonNone);
}

Input PassPlay::qb_ai()
{
    if (!setup_.classic_qb) return read_qb_ai();
    const Body& q = w_.body(qb_);
    const Scalar t = w_.time();
    const Input move = pocket_move(7);
    // Behind a line the drop matches the concept (three-step quick game to five-step); 7-on-7
    // works the quick game.
    const Scalar read_at = setup_.full_line ? pass_concept().read_at : Scalar(0.9);
    const PassConcept& cpt = pass_concept();
    // His eyes: on the drop he holds the middle (look-off) or stares at his first read.
    if (t < read_at) {
        const Vec2 first = w_.body(receivers_[std::size_t(cpt.progression[0])]).pos;
        if (setup_.eyes != EyesStart::Auto) set_eyes(start_eyes());
        else set_eyes(look_off_ ? Vec2{yards(16), -first.y * Scalar(0.4)} : first);
    } else {
        set_eyes(w_.body(receivers_[std::size_t(cpt.progression[read_index_ % 5])]).pos);
    }
    // Hot: a blitzer coming free. Get it out now to whoever's open (sight adjustment), before the
    // drop is even finished. A blitzer with a blocker on the way to him who hasn't beaten him
    // isn't free (T: counting him free until hands landed made a timed fire-zone blitzer a hot
    // throw on 69% of snaps, was 39%).
    if (setup_.full_line && t > Scalar(0.45)) {
        Scalar free_blitz = 1e9;
        for (int i = 0; i < 7; ++i) {
            const BodyId b = defenders_[std::size_t(i)];
            if (blitzer_free(i))
free_blitz = min(free_blitz, length(w_.body(b).pos - q.pos));
        }
        if (free_blitz < yards(5)) {
            int best = -1;
            Scalar best_sep = 0;
            for (int i = 0; i < 5; ++i) {
if (blocking(i)) continue;
const Scalar sp = window_of(i);
if (sp > best_sep && (route_ready(i) || w_.body(receivers_[std::size_t(i)]).pos.x > yards(3))) {
    best_sep = sp;
    best = i;
}
            }
            const Scalar needed = Scalar(1.2) - Scalar(0.5) * unit(setup_.qb.presnap_r()); // (#89 one owner, Rob 2026-12-02: pre-snap: the hot)
            if (best >= 0 && best_sep > needed && rng01() < w_.chance(Scalar(0.15) + Scalar(0.25) * unit(setup_.qb.presnap_r()))) {
set_eyes(w_.body(receivers_[std::size_t(best)]).pos);
report_.throw_reason = ThrowReason::Hot;
throw_to(best, ThrowType::Bullet);
return move;
            }
        }
    }
    if (t < read_at) return move;

    // Pressure (#184 item 90: the one pressure branch, pressure_mode, folded in from here).
    if (pressure_mode(nullptr)) return move;

    const Scalar d = unit(setup_.qb.progressions_r()); // (#89 one owner, Rob 2026-12-02: progressions: judging each window)
    const PassConcept& c = pass_concept();

    // Opening the read: the coverage tells him which side to start on. If his second read is
    // clearly more open than his first when the drop ends, he starts there (misjudged by poor
    // decision-makers).
    // His judgement of a window is never exact: each read carries its own error (a normal spread
    // of 0.5 m for a perfect decision-maker, 1.3 m for a poor one, centred half a spread on the
    // cautious side), rolled when he comes to it.
    // That's what makes him pick different receivers against the same look.
    const Scalar judge = Scalar(0.5) + Scalar(0.8) * (1 - d);
    if (!read_opened_) {
        read_opened_ = true;
        // About a quarter of the time he liked the other side before the snap and opens there.
        const Scalar edge = window_of(c.progression[1]) - window_of(c.progression[0]) + normal() * judge * Scalar(1.4);
        if (edge > Scalar(1.0) || rng01() < Scalar(0.25)) read_index_ = 1;
        read_noise_ = (normal() - Scalar(0.5)) * judge; // centred a little cautious: misjudging shuffles who he throws to, it doesn't make him braver
    }

    // Behind a line he wants a clearly open man early and takes tighter windows as the play goes
    // on; in 7-on-7 (no rush) he works the quick game. Poor decision-makers misjudge windows.
    const Scalar open_needed = (setup_.full_line
                    ? clamp(Scalar(2.8) - Scalar(0.9) * (t - read_at), Scalar(0.9), Scalar(2.8))
                    : clamp(Scalar(2.2) - Scalar(0.25) * (t - Scalar(0.9)), Scalar(1.2), Scalar(2.2)))
        - Scalar(0.6) * (1 - d);
    const int look = c.progression[read_index_ % 5];
    if (blocking(look)) {
        ++read_index_; // the back stayed in to block: next read
        return move;
    }
    // On 3rd and 4th down he's looking for the sticks: a catch short of the line to gain needs a
    // clearly bigger window early - it's his checkdown, taken later in the play.
    Scalar sticks_extra = 0;
    if (setup_.down >= 3 && setup_.to_go >= 3 && t < read_at + Scalar(1.2) &&
        predict_route(look, Scalar(0.8)).x < yards(static_cast<Scalar>(setup_.to_go) - 1))
        sticks_extra = Scalar(1.0);
    if (route_ready(look) && window_of(look) + read_noise_ >= open_needed + sticks_extra) {
        report_.throw_reason = ThrowReason::Read;
        report_.read_step = read_index_;
        throw_to(look, ThrowType::Bullet);
        return move;
    }
    const int read_len = static_cast<int>(std::lround((setup_.full_line ? Scalar(0.55) - Scalar(0.25) * d : Scalar(0.45) - Scalar(0.25) * d) * kTicksPerSecond));
    if ((read_ticks_ += w_.step_ticks()) >= read_len) {
        read_ticks_ = 0;
        ++read_index_;
        read_noise_ = (normal() - Scalar(0.5)) * judge; // centred a little cautious: misjudging shuffles who he throws to, it doesn't make him braver
    }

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
        else throw_to(c.progression[0], ThrowType::Bullet, true);
    }
    return move;
}

void PassPlay::throw_to(int target, ThrowType type, bool throw_away)
{
    if (phase_ != PlayPhase::Dropback || release_ticks_ > 0) return;
    // The throwing motion: the ball comes out after the windup (a rusher can still get there).
    pending_target_ = target;
    pending_type_ = type;
    pending_away_ = throw_away;
    // The windup gives it away: his eyes and shoulders turn to the target.
    if (!throw_away) set_eyes(w_.body(receivers_[std::size_t(target)]).pos);
    release_ticks_ = std::max(6, static_cast<int>(std::lround(kReleaseTicks - 16 * (unit(setup_.qb.release_r()) - Scalar(0.75)))));
    release_total_ = release_ticks_;
    hit_throw_ = false;
}

void PassPlay::release()
{
    const int target = pending_target_;
    ThrowType type = pending_type_;
    const bool throw_away = pending_away_;
    if (phase_ != PlayPhase::Dropback) return;
    const Body& q = w_.body(qb_);
    const Vec3 from{q.pos, release_height(q.params)}; // #184 item 3: shoulder height + 0.8 x arm (was 1.9 m for everyone)
    // #89 E, the moving throw: above kMovingThrow his feet are moving (a drift counts); how much grows with his
    // speed, full at kMovingFull. It costs placement and velocity, less for a good thrower on the run.
    report_.throw_speed = length(q.vel);
    report_.moving_throw = report_.throw_speed > kMovingThrow;
    const Scalar moving = clamp((report_.throw_speed - kMovingThrow) / (kMovingFull - kMovingThrow), Scalar(0), Scalar(1));
    const Scalar on_run = unit(setup_.qb.on_run_r());
    // Heat (rulebook 14): no clean step into it - velocity x(1 - felt x kHeatVelo x (1.5 - arm)); a big arm still flicks it.
    const Scalar felt = felt_heat();
    report_.throw_heat = heat();
    report_.throw_felt = felt;
    // #184 item 96: top ball speed 0.25 mph a point, 62 mph (27.7 m/s) at 99 - 56 at 75, 50 at 50, 45 at 30.
    const Scalar top_mph = Scalar(62) - Scalar(0.25) * static_cast<Scalar>(99 - setup_.qb.arm);
    const Scalar arm = top_mph * Scalar(0.44704) * (1 - moving * max(Scalar(0), kMovingVelo - kMovingVeloK * (on_run - Scalar(0.75))))
                       * (1 - felt * kHeatVelo * (Scalar(1.5) - unit(setup_.qb.arm)))
                       // #184 item 110: hit as he throws - ball speed -20 / 27 / 33 / 38% by throw under pressure.
                       * (hit_throw_ ? 1 - rating_curve(setup_.qb.under_pressure_r(), Scalar(0.20), Scalar(0.27), Scalar(0.33), Scalar(0.38)) : Scalar(1));
    report_.hit_throw = hit_throw_;
    // #184 item 99: a bullet's speed by distance - about 80% of his top at 5 yd, full by 20 yd (the user's ball buttons
    // pick the type; this is the bullet's).
    auto speed_for = [&](Vec2 at) {
        if (type != ThrowType::Bullet) return arm;
        const Scalar yd = length(at - w_.body(qb_).pos) / kMetresPerYard;
        return arm * (Scalar(0.8) + Scalar(0.2) * clamp((yd - 5) / 15, Scalar(0), Scalar(1)));
    };

    // Under a defender in the throwing lane? Put air under it.
    if (type == ThrowType::Bullet && !throw_away) {
        const Vec2 r = w_.body(receivers_[std::size_t(target)]).pos;
        for (BodyId d : defenders_) {
            if (d == unseen_for(target)) continue; // the help he didn't see (#34 fix pass): no air put under it for him
            const Vec2 p = w_.body(d).pos;
            const Vec2 lane = r - q.pos;
            const Scalar along = dot(p - q.pos, lane) / max(Scalar(1e-6), length_sq(lane));
            if (along > Scalar(0.35) && along < Scalar(0.85) && abs(cross(normalized_or(lane, {1, 0}), p - q.pos)) < Scalar(1.5)) {
type = ThrowType::Touch;
            }
        }
    }

    Vec2 aim;
    ThrowSolution sol;
    if (throw_away) {
        const Vec2 r = w_.body(receivers_[std::size_t(target)]).pos;
        aim = {yards(4), (r.y >= 0 ? 1 : -1) * (kSideline + 3)};
        // Over everyone's head (1 m above the highest catch): a throwaway is never caught.
        sol = solve_throw(from, {aim, kMaxCatchHeight + Scalar(1)}, arm, ThrowType::Bullet, kPassDrag);
    } else {
        // Lead him: where will he be when it gets there? Iterate on the flight time.
        Scalar t = Scalar(0.8);
        for (int k = 0; k < 4; ++k) {
            aim = predict_route(target, t);
            sol = solve_throw(from, {aim, kCatchHeight}, speed_for(aim), type, kPassDrag);
            t = sol.time;
        }
        // His accuracy for this throw (QB realism step 3; 12 section 9): short under 9 m (10 yd) past the
        // line, medium 9-18 m, deep from 18 m (20 yd), blended over 2 m either side of each boundary.
        const Scalar accuracy = [&] {
            const QbRatings& q = setup_.qb;
            const Scalar x = aim.x;
            const auto blend = [](Scalar a, Scalar b, Scalar u) { return a + (b - a) * clamp(u, 0, 1); };
            const Scalar s = unit(q.acc_short_r()), m = unit(q.acc_medium_r()), d = unit(q.acc_deep_r());
            return x < Scalar(13.5) ? blend(s, m, (x - 7) / 4) : blend(m, d, (x - 16) / 4);
        }();
        // Great throws are the QB's (Rob 2026-12-02, #14 B4): his placement into a tight window - the accuracy for this
        // throw and his timing (anticipation) - sets how much a contest costs the catch and how often the defender gets a
        // hand to it (kPlaceTight, at the catch point).
        throw_place_ = accuracy; // #184 item 105: accuracy alone (trigger's share dropped)
        // Ball placement (#34 fix pass): he puts it on the receiver's far side from the nearest
        // defender at the catch (where that man will be halfway through the flight), by up to
        // kPlaceAway x 2 x (accuracy - 0.5) m - 0.3 m at 75, 0.6 at 99 - less the farther the man
        // is (nothing past 2.5 m).
        {
            const Scalar acc = accuracy;
            BodyId near = kNoBody;
            Scalar nd = Scalar(2.5);
            for (BodyId d : defenders_) {
const Body& b = w_.body(d);
if (b.is_down()) continue;
const Scalar dd = length(b.pos + b.vel * (sol.time * Scalar(0.5)) - aim);
if (dd < nd) {
    nd = dd;
    near = d;
}
            }
            if (near != kNoBody) {
const Body& b = w_.body(near);
const Vec2 away = normalized_or(aim - (b.pos + b.vel * (sol.time * Scalar(0.5))), {1, 0});
aim += away * (rating_curve(static_cast<int>(std::lround(acc * 100)), Scalar(0.6), Scalar(0.45), Scalar(0.25), Scalar(0.1)) * (1 - nd / Scalar(2.5))); // #184 item 104
sol = solve_throw(from, {aim, kCatchHeight}, speed_for(aim), type, kPassDrag);
            }
        }
        // Placement error: grows with distance, worse for poor accuracy and for air under it. #34 fix
        // pass: accuracy's share is 0.37 x e^(-4.5 x (accuracy - 0.75)) - 0.37 at 75 as before, 0.12 at
        // 99, 0.73 at 60 (was 0.12 + (1 - accuracy): 0.13 to 0.52).
        const Scalar dist = length(aim - q.pos);
        const Scalar deep = max(Scalar(0), dist - 20) / 30; // deep balls are harder to place: beyond 20 m the error grows with the square
        // QB realism follow-up (Rob 2026-11-22, Q4): the deep part of the error has its own accuracy curve,
        // gentler (e^(-k x (accuracy - 0.75)), k = kDeepLow below 75, kDeepHigh above), so a poor QB's deep balls are hard but not
        // hopeless and an elite one's aren't automatic.
        const Scalar e_acc = std::exp(Scalar(-4.5) * (accuracy - Scalar(0.75)));
        const Scalar e_deep = std::exp(-(accuracy >= Scalar(0.75) ? kDeepHigh : kDeepLow) * (accuracy - Scalar(0.75)));
        const Scalar sigma = Scalar(0.37) * (e_acc * (Scalar(0.4) + dist / 30) + e_deep * kDeepPlace * deep * deep)
            * (type == ThrowType::Lob ? Scalar(1.2) : (type == ThrowType::Touch ? Scalar(1.1) : Scalar(1)))
            // Heat (rulebook 14, Rob 2026-12-04; was x1.6 with a free rusher within 2.5 m, #34 / #89 B): x(1 + felt x
            // kHeatPlace x (1 - 2 x (throw under pressure - 0.75))) - the pocket crowding him, blocked men too.
            // #184 item 109: x1.2 / 1.45 / 1.75 / 2.0 at full felt heat by throw under pressure, continuous.
            * (1 + felt * rating_curve(setup_.qb.under_pressure_r(), Scalar(0.2), Scalar(0.45), Scalar(0.75), Scalar(1.0)))
            // #184 item 110: hit as he throws, the miss x2.0 / 2.4 / 2.8 / 3.2.
            * (hit_throw_ ? rating_curve(setup_.qb.under_pressure_r(), Scalar(2.0), Scalar(2.4), Scalar(2.8), Scalar(3.2)) : Scalar(1))
            // On the move (#89 E; was x(1.3 - 0.3 x accuracy) on an escape only, 12 7.1): x(1 + moving x (0.25 -
            // 1.0 x (throw on the run - 0.75))) - at full speed x1.25 at 75, x1.01 at 99, x1.6 at 40.
            // #184 item 106: x1.08 / 1.2 / 1.4 / 1.6 at full speed by throw on the run, continuous; item 107: x0.7 moving
            // toward the target, 1.0 across, 1.4 away, x1.2 more moving toward his off-hand side (across his body).
            * (1 + moving * (rating_curve(setup_.qb.on_run_r(), Scalar(1.08), Scalar(1.2), Scalar(1.4), Scalar(1.6)) - 1) * run_dir_k(aim));
        intended_ = aim;
        const Vec2 dir = normalized_or(aim - q.pos, {1, 0});
        // #184 item 103 (marked for tuning): the miss in 3D, random every way - long-short / wide / high-low shares by
        // ball: bullet 0.6 / 0.7 / 1.0, touch 0.9 / 0.7 / 0.7, lob 1.0 / 0.7 / 0.4 (was 1.0 / 0.7 on the ground).
        const Scalar s_long = type == ThrowType::Bullet ? Scalar(0.6) : type == ThrowType::Touch ? Scalar(0.9) : Scalar(1.0);
        const Scalar s_high = type == ThrowType::Bullet ? Scalar(1.0) : type == ThrowType::Touch ? Scalar(0.7) : Scalar(0.4);
        aim += dir * (normal() * sigma * s_long) + perp(dir) * (normal() * sigma * Scalar(0.7));
        const Scalar aim_z = clamp(kCatchHeight + normal() * sigma * s_high, Scalar(0.3), kMaxCatchHeight + Scalar(0.6));
        report_.miss = length(aim - intended_);
        report_.miss_high = aim_z - kCatchHeight;
        sol = solve_throw(from, {aim, aim_z}, speed_for(aim), type, kPassDrag);
    }

    // A screen thrown: the line keeps blocking (Rob 2026-11-19; T: with every block let go at the
    // throw, the linemen ran the bubble down behind the line - 58-76% of its first tackles).
    screen_thrown_ = screen_rcv_ >= 0 && target == screen_rcv_ && !throw_away;
    if (setup_.full_line && !line_released_ && !screen_thrown_) {
        line_released_ = true;
        for (auto& p : pairs_) {
            const LinkId l = w_.link_between(p->blocker(), p->rusher());
            if (l != kNoLink) w_.remove_link(l);
        }
        for (auto& pk : pickups_) {
            const LinkId l = w_.link_between(pk.pair->blocker(), pk.pair->rusher());
            if (l != kNoLink) w_.remove_link(l);
        }
    }
    set_eyes(throw_away ? aim : intended_);

    ball_.state = BallState::InFlight;
    ball_.holder = kNoBody;
    ball_.pos = from;
    throw_from_ = {from.x, from.y};
    ball_.vel = sol.velocity;
    ball_.drag = kPassDrag; // #184 item 97
    Scalar arrive_t = 0;
    // #184 item 103: he meets it at the height it was thrown to (high or low), within his reach.
    if (!ball_arrival(ball_, throw_away ? kCatchHeight : clamp(kCatchHeight + report_.miss_high, Scalar(0.5), kMaxCatchHeight), ball_target_, arrive_t)) ball_target_ = {aim, 0};
    phase_ = PlayPhase::BallInAir;
    throw_tick_ = static_cast<int>(w_.tick());
    report_.target = target;
    report_.intended = throw_away ? -1 : target;
    jumper_ = throw_away ? kNoBody : unseen_for(target);
    report_.blind = jumper_ != kNoBody;
    // The help he didn't see (#34 fix pass) was reading his eyes: if he can get to the ball's lane
    // (its last 80%) by the time it passes there (0.85 of his top speed, from 0.6 m away, 0.15 s of
    // grace), he gets a play on it there (resolve_ball).
    jump_ticks_ = -1;
    if (jumper_ != kNoBody && arrive_t > 0) {
        const Body& j = w_.body(jumper_);
        const Vec2 a = throw_from_, b{ball_target_.x, ball_target_.y};
        const Scalar u = clamp(dot(j.pos - a, b - a) / max(length_sq(b - a), Scalar(1e-6)), Scalar(0.2), Scalar(1));
        const Scalar tb = u * arrive_t;
        const Scalar td = max(Scalar(0), length(a + (b - a) * u - j.pos) - Scalar(0.6)) / (Scalar(0.85) * j.params.sprint_speed);
        if (td <= tb + Scalar(0.15)) jump_ticks_ = std::max(1, static_cast<int>(std::lround(tb * kTicksPerSecond)));
    }
    report_.time_to_throw = w_.time();
    report_.target_busted = target >= 0 && target < 5 && bust_on_[std::size_t(target)];
    report_.throw_depth = ball_target_.x / kMetresPerYard; // where it was aimed, past the line
    report_.separation = separation_of(target);
    {
        const Body& tr = w_.body(receivers_[std::size_t(target)]);
        Scalar bd = 1e9;
        for (int k = 0; k < 7; ++k) {
            const Scalar dd = length(w_.body(defenders_[std::size_t(k)]).pos - (tr.pos + tr.vel * Scalar(0.3)));
            if (dd < bd) {
bd = dd;
report_.covered_by = k;
            }
        }
        // The plain distance now, as NFL tracking measures it (pass timing 2026-11-23).
        Scalar now = 1e9;
        for (BodyId d : defenders_) now = min(now, length(w_.body(d).pos - tr.pos));
        for (int k = 0; k < 4; ++k)
            if (dropping(k)) now = min(now, length(w_.body(dl_[std::size_t(k)]).pos - tr.pos));
        report_.separation_now = now;
    }
    report_.thrown_away = throw_away;
    // #110: the throw as it came out, the route it went to, and the moment.
    report_.throw_type = type;
    report_.route = throw_away || target < 0 || target >= 5 ? -1 : static_cast<int>(route_of(target));
    report_.catch_y = ball_target_.y;
    add_event(throw_away ? PlayEventKind::Throwaway : PlayEventKind::Throw, qb_,
              throw_away || target < 0 || target >= 5 ? kNoBody : receivers_[std::size_t(target)], {ball_target_.x, ball_target_.y},
              static_cast<int>(type));
    // Batted at the line (#89 T2-16, jumping reach): a rusher still on his feet whom the throw passes within arm's
    // reach (0.9 m to the side), 1 to 8 m out from the release, gets his hands up. He can reach as high as 2.2 m +
    // 1.0 m x his jumping reach (against his position: 2.95 m at 75); a throw passing lower than that is batted with
    // chance kBat x (1 - how far to his side / 0.9) x (how far under his reach / 1 m, at most 1), x0.6 while a
    // blocker is still on him (a lineman within 1.1 m). Placeholder numbers, tuned to about 1.5-2% of throws (NFL).
    for (int k = 0; k < 4 && !throw_away && phase_ != PlayPhase::Over; ++k) {
        if (dropping(k)) continue;
        const Body& rb = w_.body(dl_[std::size_t(k)]);
        if (rb.is_down()) continue;
        const Vec2 a = throw_from_;
        const Vec2 h{ball_.vel.x, ball_.vel.y};
        const Scalar vh = length(h);
        if (vh < Scalar(1)) continue;
        const Vec2 dir = h / vh;
        const Scalar along = dot(rb.pos - a, dir);
        if (along < Scalar(1) || along > Scalar(8)) continue;
        // #184 item 4: his arm sets the lane's width (was 0.9 m for everyone).
        const Scalar side = abs(cross(rb.pos - a, dir));
        const Scalar lane = rb.params.arm + Scalar(0.1);
        if (side > lane) continue;
        const Scalar t = along / vh;
        const Scalar z = ball_pos_at(ball_, t).z;
        bool held = false; // (the blocks are let go at the throw: a lineman still on him)
        for (BodyId o : ol_)
            if (o != kNoBody && length(w_.body(o).pos - rb.pos) < Scalar(1.1)) held = true;
        // #184 item 5 (tendencies, not rules): he gets his hands up - stalled on his block or too far to get home (over 3
        // m from the QB), usually (80%); a clean path, usually keeps rushing (25%); x how early and reliably he reads the
        // wind-up (reading the offense, #184 item 38: 95 / 85 / 70 / 55%). Late hands reach half his jump. (Going up costs rush: the pump fake's
        // business, Offense: Protection.)
        const LinemanRatings& lr = setup_.rush[std::size_t(k)];
        const bool far = length(rb.pos - w_.body(qb_).pos) > 3;
        if (rng01() >= (held || far ? Scalar(0.8) : Scalar(0.25))) continue;
        const bool on_time = rng01() < rating_curve(lr.reading_offense_r(), Scalar(0.95), Scalar(0.85), Scalar(0.70), Scalar(0.55));
        // #184 item 6: an S-curve on the gap (his top reach - the ball's height there): near 0 well over his hands, 25% at
        // 12 cm under, near 50% at most; less off to his side, with a blocker on him, with late hands. Placeholders, tuned
        // to about 1.5-2% of throws at the end.
        const Scalar reach = top_reach(rb.params, lr.jump_r(), on_time ? Scalar(1) : Scalar(0.5));
        const Scalar gap = reach - z;
        const Scalar s_curve = Scalar(0.5) / (1 + std::exp(-(gap - Scalar(0.12)) / Scalar(0.08)));
        const Scalar p = s_curve * (1 - side / lane) * (held ? Scalar(0.6) : Scalar(1)) * kBatScale;
        if (rng01() < p) {
            report_.broken_up = true;
            report_.tipped = true;
            report_.batted = true;
            report_.ball_play = 4;
            report_.pbu_by = 7 + k;
            end(PassOutcome::Incomplete);
        }
    }
    // A dropped lineman in the lane (13 8.2): a throw passing within 1 m of him in the first 30% of
    // its flight is tipped with chance 0.25.
    for (int k = 0; k < 4 && !throw_away && phase_ != PlayPhase::Over; ++k) {
        if (!dropping(k)) continue;
        const Vec2 a = throw_from_, b{ball_target_.x, ball_target_.y};
        const Vec2 d = w_.body(dl_[std::size_t(k)]).pos;
        const Scalar u = clamp(dot(d - a, b - a) / max(length_sq(b - a), Scalar(1e-6)), Scalar(0), Scalar(0.3));
        // (The full card, #92: x(0.5 + his zone coverage), 0.25 at 50 and unsent - as before.)
        if (length(a + (b - a) * u - d) < Scalar(1.0) && rng01() < Scalar(0.25) * (Scalar(0.5) + unit(setup_.rush[std::size_t(k)].card.get(Rating::ZoneCoverage, 50)))) {
            report_.broken_up = true;
            report_.tipped = true;
            report_.ball_play = 4;
            report_.pbu_by = 7 + k;
            end(PassOutcome::Incomplete);
        }
    }
}

// The squeeze toward the sideline (#89 T3-29): a man defender who's won the downfield contest from the receiver's inside
// rides him toward his sideline - the receiver's stick leans kPinLean outward while he's outside the numbers' side of the
// hash (kPinFrom from the middle) and more than kPinStop from the sideline. Within kPinZone of it he's pinned
// (coverage.cpp).
void PassPlay::pin_lean(int i, Input& in) const
{
    const int by = squeeze_by_[std::size_t(i)];
    if (by < 0 || phase_ != PlayPhase::Dropback) return;
    const Vec2 st = in.move();
    const Scalar len = length(st);
    if (len < Scalar(0.3)) return;
    const Vec2 r = w_.body(receivers_[std::size_t(i)]).pos, d = w_.body(defenders_[std::size_t(by)]).pos;
    if (abs(r.y) < kPinFrom || abs(r.y) > kSideline - kPinStop || abs(d.y) >= abs(r.y) || d.y * r.y < 0) return;
    const Vec2 lean = normalized_or(st + Vec2{0, (r.y > 0 ? 1 : -1) * kPinLean}, st) * len;
    in = Input::from_stick(lean, in.buttons);
}

Input PassPlay::receiver_ai(int i)
{
    const BodyId id = receivers_[std::size_t(i)];
    const Body& r = w_.body(id);
    if ((is_run() && i != 4 && i != rpo_rcv_) || stalk_[std::size_t(i)]) {
        // Stalk block: get between the nearest defender and the ball, square him up. (A screen's
        // stalker: the ball is the screen's receiver until the catch.)
        const Vec2 ball = w_.body(carrier_ != kNoBody ? carrier_ : screen_rcv_ >= 0 ? receivers_[std::size_t(screen_rcv_)] : receivers_[4]).pos;
        Vec2 man = r.pos + Vec2{yards(5), 0};
        Scalar best = 1e9;
        // A tight end or the fullback leads the man he seals (seal_target, te_seal).
        const int seal = seals_[std::size_t(i)] && !seal_done_[std::size_t(i)] ? seal_target(i) : -1;
        // A screen's stalker takes the defender nearest the screen's receiver, not just the man
        // over him (T: on his own corner, the man over the slot was free: 57% of bubbles lost yards).
        const bool screen_block = !is_run() && stalk_[std::size_t(i)] && screen_rcv_ >= 0;
        const Vec2 from = screen_block ? w_.body(receivers_[std::size_t(screen_rcv_)]).pos : r.pos;
        for (int k = 0; k < 7; ++k) {
            const BodyId d = defenders_[std::size_t(k)];
            if (seal >= 0 && k != seal) continue;
            if (screen_block && (w_.body(d).pos.x > yards(9) || w_.body(d).pos.y * from.y < 0)) continue; // his side, underneath
            const Scalar dd = length(w_.body(d).pos - from);
            if (dd < best) {
best = dd;
// The tight end leads his man by 0.4 s (T: aimed at where the force player was, he
// ran outside him as he squeezed and the force slipped underneath).
man = w_.body(d).pos + (seals_[std::size_t(i)] ? w_.body(d).vel * Scalar(0.4) : Vec2{});
            }
        }
        const Vec2 spot = man + normalized_or(ball - man, {-1, 0}) * Scalar(0.8);
        return Input::from_stick(steer_to(r.pos, spot, Scalar(0.5)), best > yards(3) || seals_[std::size_t(i)] ? kButtonSprint : kButtonNone);
    }
    int& wp = waypoint_[std::size_t(i)];
    // #89 G: a busted route - at kBustCut of his stem he breaks: he runs the route that much short from there on,
    // while the QB (paths_) still expects the drawn depth.
    if (bust_route_[std::size_t(i)] && !bust_on_[std::size_t(i)] && wp == 0 && paths_[std::size_t(i)].size() > 1 && phase_ == PlayPhase::Dropback) {
        const auto& drawn = paths_[std::size_t(i)];
        const Scalar stem = drawn[0].x - start_[std::size_t(i)].x;
        if (r.pos.x - start_[std::size_t(i)].x >= kBustCut * stem) {
            const Scalar back = drawn[0].x - r.pos.x;
            bust_paths_[std::size_t(i)] = drawn;
            for (Vec2& p : bust_paths_[std::size_t(i)]) p.x -= back;
            bust_on_[std::size_t(i)] = true;
        }
    }
    const auto& path = bust_on_[std::size_t(i)] ? bust_paths_[std::size_t(i)] : paths_[std::size_t(i)];
    const Scalar rr = unit(setup_.receivers[std::size_t(i)].routes_r(route_class_of((i))));

    // Ball in the air near him: go get it (after a short read).
    if (phase_ == PlayPhase::BallInAir) {
        const Scalar aw = unit(setup_.receivers[std::size_t(i)].trigger);
        const int react = i == report_.target ? 3 : 3 + static_cast<int>(std::lround(8 * (1 - aw)));
        const Vec2 spot{ball_target_.x, ball_target_.y};
        // He can only adjust a couple of yards from where his route takes him: a ball thrown well
        // off his path is gone.
        Vec3 at;
        Scalar left = 0;
        const bool lands = ball_arrival(ball_, kCatchHeight, at, left);
        const Vec2 on_route = predict_route(i, lands ? left : Scalar(0.5));
        // On a deep ball (over 15 m in the air) his ball tracking decides it instead of his
        // anticipation (Rob 2026-11-18).
        const bool deep_ball = length(spot - throw_from_) > Scalar(15);
        const Scalar adjust = deep_ball ? unit(setup_.receivers[std::size_t(i)].ball_tracking) : aw;
        const bool reachable = length(spot - on_route) < Scalar(2) + Scalar(1.5) * adjust;
        bool& going = tracking_[std::size_t(i)];
        if (static_cast<int>(w_.tick()) - throw_tick_ >= react && (going || reachable) && length(spot - r.pos) < Scalar(8)) {
            // Once he's gone for it he stays on it, and he gets there under control: full speed
            // while it's far, braking so he arrives at the spot instead of running through it.
            going = true;
            w_.set_modifiers(id, 1, 0, 1);
            const Vec2 d = spot - r.pos;
            const Scalar dist = length(d);
            const Scalar brake = Scalar(0.6) * r.params.max_drive_force / r.params.mass;
            const Scalar want = max(min(r.params.sprint_speed, sqrt(2 * brake * dist)), lands ? dist / max(left, Scalar(0.05)) : Scalar(0));
            return Input::from_stick(dist > Scalar(0.05) ? d / dist * min(Scalar(1), want / r.params.sprint_speed) : Vec2{}, kButtonSprint);
        }
    }
    if (phase_ == PlayPhase::AfterCatch || phase_ == PlayPhase::Over) {
        w_.set_modifiers(id, 1, 0, 1);
        return Input::from_stick(r.vel * Scalar(0.05)); // ease up
    }

    // An in-line tight end releases outside the end shaded on his inside shoulder before he runs
    // his route (T: straight up his stem he ran through the end and pushed him into the tackle's
    // block: 23% sacks from 11 personnel, 5% from the spread).
    // Once: a route that stays at the line (a flat) mustn't send him back to it (T: it did - the flat
    // was thrown to him 0.2% of the time, the slot's 18%).
    if (inline_te(i) && r.pos.x >= yards(1)) released_[std::size_t(i)] = true;
    if (inline_te(i) && phase_ == PlayPhase::Dropback && !released_[std::size_t(i)]) {
        const Scalar out = start_[std::size_t(i)].y >= 0 ? Scalar(1) : Scalar(-1);
        const Vec2 rel{yards(1.3), start_[std::size_t(i)].y + out * yards(1.3)};
        return Input::from_stick(steer_to(r.pos, rel, Scalar(0.3)), kButtonSprint);
    }
    while (wp < static_cast<int>(path.size()) && length(path[std::size_t(wp)] - r.pos) < Scalar(1.0)) ++wp;
    if (wp >= static_cast<int>(path.size())) {
        // Route done: settle and face the QB (curl, hitch) or keep running (extension).
        w_.set_modifiers(id, 1, 0, 1);
        return Input{};
    }
    const Vec2 to_wp = path[std::size_t(wp)] - r.pos;
    const Scalar dist = length(to_wp);
    const bool last = wp + 1 == static_cast<int>(path.size());

    // Speed allowed into the break: a gentle bend is taken at full speed, a curl or hitch
    // (turning back) needs the hips sunk first. Sharp route runners carry more speed in.
    Scalar turn_cos = 1;
    if (!last) {
        turn_cos = dot(normalized_or(to_wp, {1, 0}), normalized_or(path[std::size_t(wp) + 1] - path[std::size_t(wp)], {1, 0}));
    } else {
        turn_cos = -1; // stop on the spot
    }
    const Scalar top = r.params.sprint_speed;
    const Scalar break_speed = top * clamp(Scalar(0.25) + Scalar(0.75) * turn_cos + Scalar(0.25) * rr, Scalar(0.1), Scalar(1));
    const Scalar decel = r.params.max_drive_force / r.params.mass * Scalar(0.8);
    // (Fast mode: brake for where he'll be after the step's extra ticks - section 29; T: without it
    // he overran his curl and the curl's catches came 1.3 yards deeper.)
    const Scalar brake_ahead = static_cast<Scalar>(w_.step_ticks() - 1) * kTickDt;
    const Scalar allowed = sqrt(break_speed * break_speed + 2 * decel * (brake_ahead > 0 ? max(Scalar(0), dist - length(r.vel) * brake_ahead) : dist));

    // Plant and cut harder near the break.
    const bool cutting = !last && dist < Scalar(2.0);
    w_.set_modifiers(id, cutting ? 1 + Scalar(0.6) * rr : 1, 0, 1);
    Vec2 dir = normalized_or(to_wp, {1, 0});
    // Don't run into people: curve around anyone standing in the path just ahead.
    for (const Body& o : w_.bodies()) {
        if (o.id == id || o.is_down()) continue;
        const Vec2 rel = o.pos - r.pos;
        const Scalar ahead = dot(rel, dir);
        if (ahead <= 0 || ahead > Scalar(2.2)) continue;
        const Scalar lateral = cross(dir, rel);
        if (abs(lateral) > Scalar(1.1)) continue;
        const Scalar side = lateral >= 0 ? Scalar(-1) : Scalar(1); // go the other way
        dir += perp(dir) * (side * (Scalar(1.1) - abs(lateral)) * Scalar(0.9));
    }
    dir = normalized_or(dir, normalized_or(to_wp, {1, 0}));
    return Input::from_stick(dir * min(Scalar(1), allowed / top), kButtonSprint);
}

// How open he'll still be when the ball gets there: defenders close while it's in the air, so a
// deep window has to be wider than a short one. (#34 step 2b tried letting a man trailing a deep
// receiver close slower: it opened the seams, not the outside, and sacks fell to 2.0 a game.)
Scalar PassPlay::window_of(int i) const
{
    const Vec2 qb = w_.body(qb_).pos;
    const Scalar flight = length(predict_route(i, Scalar(0.8)) - qb) / 20; // rough seconds in the air
    return separation_seen(i) - Scalar(1.8) * flight;
}

Scalar PassPlay::throw_distance(int i) const
{
    return length(predict_route(i, Scalar(0.8)) - w_.body(qb_).pos);
}

// The QB counts a receiver as ready once he's out of his break (or deep on a vertical).
bool PassPlay::route_ready(int i) const
{
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const int wp = waypoint_[std::size_t(i)];
    const auto& path = paths_[std::size_t(i)];
    if (r.pos.x > yards(12)) return true;
    // A screen is thrown as he gets moving (Rob 2026-11-19; T: waiting for the bubble's first turn
    // threw it at 0.95 s).
    const Route rt = route_of(i);
    if ((rt == Route::Bubble || rt == Route::Screen) && w_.time() > Scalar(0.2)) return true;
    if (wp < 1) return false;
    if (wp >= static_cast<int>(path.size())) return true;
    const Scalar speed = length(r.vel);
    return speed < 2 || dot(r.vel / speed, normalized_or(path[std::size_t(wp)] - r.pos, {1, 0})) > Scalar(0.6);
}

// ---------------------------------------------------------------------------------------------
// Who gets the ball? Everyone within reach gets one chance, nearest first: defenders can pick
// it or knock it away, receivers catch or drop (worse when contested and on hard throws).
constexpr Scalar kSqueezeAt = Scalar(0.8), kSqueezeReach = Scalar(3); // the downfield contest at the catch point (#89 T3-28/29)
// The sideline pin at the catch point (#89 T3-29): a pinned receiver's catch chance - kPinCatch x how far the ball comes
// down into the last 9 yd to the sideline (0 at 9 yd in, full from 3 yd in): no room to get his feet down.
constexpr Scalar kPinCatch = Scalar(0.25), kPinRoom = Scalar(9 * 0.9144), kPinFull = Scalar(3 * 0.9144);
constexpr int kPinRecent = 150; // ticks: a squeeze won this recently before the throw still has him ridden
constexpr Scalar kPinOver = Scalar(0.5); // m: his man no more than this outside him (on top of him counts)
Scalar PassPlay::place_tight() const { return clamp(1 - kPlaceTight * (throw_place_ - Scalar(0.75)), Scalar(0.5), Scalar(1.5)); }

void PassPlay::resolve_ball()
{
    // A jumped throw (#34 fix pass): the unseen help defender meets it in its lane - picked with
    // chance kJumpInt x (0.5 + ball skills), knocked down with kJumpPbu x (0.5 + ball skills).
    if (jump_ticks_ > 0 && --jump_ticks_ == 0 && !w_.body(jumper_).is_down() && !(user_live_ && jumper_ == user_def_)) { // (a user's defender plays it himself)
        const auto k = static_cast<std::size_t>(std::find(defenders_.begin(), defenders_.end(), jumper_) - defenders_.begin());
        const Scalar bs = k < 7 ? unit(setup_.defenders[k].int_r()) : Scalar(0.3); // #89 C: interceptions
        const Scalar bp = k < 7 ? unit(setup_.defenders[k].pbu_r()) : Scalar(0.3); // ... and breakups
        const Scalar roll = rng01();
        if (roll < kJumpInt * (Scalar(0.5) + bs)) {
            report_.ball_play = 5;
            report_.intercepted_by = k < 7 ? int(k) : -1;
            end(PassOutcome::Interception);
            return;
        }
        if (roll < kJumpInt * (Scalar(0.5) + bs) + kJumpPbu * (Scalar(0.5) + bp)) {
            report_.ball_play = 5;
            report_.broken_up = true;
            report_.pbu_by = k < 7 ? int(k) : -1;
            end(PassOutcome::Incomplete);
            return;
        }
    }
    // Separation at the catch point (pass timing 2026-11-23; NFL Next Gen Stats measure it here): the
    // target's nearest defender when the ball first comes within his reach, or lands.
    if (report_.separation_catch < 0 && report_.target >= 0 && !report_.thrown_away) {
        const Body& tr = w_.body(receivers_[std::size_t(report_.target)]);
        if (ball_.pos.z <= 0 || length(Vec2{ball_.pos.x, ball_.pos.y} - tr.pos) < kReach) {
            Scalar now = 1e9;
            for (BodyId d : defenders_) now = min(now, length(w_.body(d).pos - tr.pos));
            for (int k = 0; k < 4; ++k)
if (dropping(k)) now = min(now, length(w_.body(dl_[std::size_t(k)]).pos - tr.pos));
            report_.separation_catch = now;
        }
    }
    if (ball_.pos.z <= 0) {
        end(PassOutcome::Incomplete);
        return;
    }
    if (ball_.pos.z < kMinCatchHeight) return; // (above: each man's own top reach, below - #184 items 2, 147)

    struct Chance {
        BodyId id;
        Scalar dist;
    };
    std::vector<Chance> chances;
    for (const Body& b : w_.bodies()) {
        if (b.id == qb_ || b.is_down() || tried_[b.id]) continue;
        // Only the five eligible receivers can catch it for the offense; linemen can't.
        const Scalar dh_raw = length(Vec2{ball_.pos.x, ball_.pos.y} - b.pos);
        if (dh_raw >= kReach + b.params.arm_extra) continue; // #184 item 9: an inch of arm over the average, an inch of reach
        if (ball_.pos.z > reach_top(b.id)) continue;         // #184 items 2, 147: above his top reach he can't touch it (yet)
        Scalar dh = dh_raw; // (the order: nearest first, a teammate it wasn't thrown to after everyone else)
        if (b.side == Side::Offense) {
            const auto it = std::find(receivers_.begin(), receivers_.end(), b.id);
            if (it == receivers_.end()) continue;
            // Rob 2026-11-29: a man blocking (kept in, picking up a blitzer, stalking on a screen) doesn't catch it,
            // and the ball is his who it was thrown to: a teammate within reach gets a try only if he can't (it
            // reaches him first otherwise: the back caught about 20% of bubbles thrown to the slot).
            const int ri = static_cast<int>(it - receivers_.begin());
            if (blocking(ri) || stalk_[std::size_t(ri)]) continue;
            if (ri != report_.target) dh += kReach;
        }
        chances.push_back({b.id, dh});
    }
    std::stable_sort(chances.begin(), chances.end(), [](const Chance& a, const Chance& b) { return a.dist < b.dist; });

    const Scalar ball_speed = length(ball_.vel);
    for (const Chance& ch : chances) {
        if (report_.thrown_away) break; // thrown high and out of bounds on purpose: nobody gets a hand on it
        tried_[ch.id] = true;
        const Body& b = w_.body(ch.id);
        if (b.side == Side::Defense) {
            const auto di = static_cast<std::size_t>(std::find(defenders_.begin(), defenders_.end(), ch.id) - defenders_.begin());
            const std::size_t lk = di < 7 ? 0 : std::size_t(std::find(dl_.begin(), dl_.end(), ch.id) - dl_.begin()); // (a dropped lineman: his card, #92)
            const RatingCard* lc = di < 7 || lk >= 4 ? nullptr : &setup_.rush[lk].card;
            const Scalar bs = di < 7 ? unit(setup_.defenders[di].int_r()) : unit(lc ? lc->get(Rating::Interceptions, 30) : 30); // a rusher getting a hand on it (#89 C: picks...
            const Scalar bp = di < 7 ? unit(setup_.defenders[di].pbu_r()) : unit(lc ? lc->get(Rating::PassBreakups, 30) : 30); // ... and breakups apart)
            // How well he's placed: how close the ball's flight passes him - he may meet it on its
            // way, undercutting the route, not where it comes down (Rob 2026-11-18). It was his
            // distance on the first tick it came within reach (always near the edge of it). T: by the
            // landing spot, interceptions fell to 1.4% of attempts.
            const Vec2 bdir = normalized_or(Vec2{ball_.vel.x, ball_.vel.y}, {1, 0});
            const Vec2 rel = b.pos - Vec2{ball_.pos.x, ball_.pos.y};
            const Scalar off_path = abs(rel.x * bdir.y - rel.y * bdir.x);
            const Scalar placed = 1 - clamp(off_path / kReach, Scalar(0), Scalar(1));
            // The help defender the QB didn't see (#34 fix pass) was reading his eyes: x kBlindInt.
            // Ball hawk (#74): x the hawk on the pick, x(2 - the hawk) on the swat (0.6 / 1.4 at 0, 1.4 / 0.6 at 100).
            const Scalar hk = di < 7 ? hawk(setup_.defenders[di].ball_hawk) : Scalar(1);
            Scalar u_int = 1, u_pbu = 1;
            user_ball(ch.id, u_int, u_pbu); // the user's Y / A (rulebook 38)
            const Scalar p_int = (kDefIntBase + kDefIntBs * bs) * placed * placed * (ch.id == jumper_ ? kBlindInt : Scalar(1)) * hk * u_int;
            const Scalar p_pbu = (kDefPbuBase + kDefPbuBs * bp) * placed * placed * (2 - hk) * u_pbu;
            const Scalar roll = rng01();
            if (roll < p_int) {
report_.ball_play = 1;
if (di < 7) report_.intercepted_by = int(di);
else {
    const auto li = std::find(dl_.begin(), dl_.end(), ch.id) - dl_.begin();
    report_.intercepted_by = li < 4 ? 7 + int(li) : -1; // a dropped lineman: 7-10
}
end(PassOutcome::Interception);
return;
            }
            if (roll < p_int + p_pbu) {
report_.ball_play = 1;
report_.broken_up = true;
if (di < 7) report_.pbu_by = int(di);
else {
    const auto li = std::find(dl_.begin(), dl_.end(), ch.id) - dl_.begin();
    report_.pbu_by = li < 4 ? 7 + int(li) : -1;
}
end(PassOutcome::Incomplete);
return;
            }
        } else {
            const auto ri = static_cast<std::size_t>(std::find(receivers_.begin(), receivers_.end(), ch.id) - receivers_.begin());
            // Defenders at the catch point play the hands: everyone within 2 m contests it, the
            // closest gets a swipe at the ball first.
            Scalar contest = 0, best_bs = 0, closest = 1e9;
            std::size_t closest_k = 7;
            for (std::size_t k = 0; k < 7; ++k) {
const Body& d = w_.body(defenders_[k]);
if (d.is_down()) continue;
Scalar dd = length(d.pos - b.pos);
// #89 T3-28/29: the man who has him squeezed as the ball arrives is in phase at the catch point - he
// plays it from kSqueezeAt m if he's within kSqueezeReach.
if (int(k) == squeeze_by_[ri] && dd < kSqueezeReach) dd = min(dd, kSqueezeAt);
if (dd >= Scalar(2) + d.params.arm_extra) continue; // #184 item 9: the breakup reach, by his arm
const Scalar bs = unit(setup_.defenders[k].pbu_r()); // #89 C: contesting the catch is a breakup skill
contest += (2 - dd) / 2;
best_bs = max(best_bs, bs);
if (dd < closest) {
    closest = dd;
    closest_k = k;
}
            }
            for (int k = 0; k < 4; ++k) {
if (!dropping(k)) continue;
const Body& d = w_.body(dl_[std::size_t(k)]);
const Scalar dd = length(d.pos - b.pos);
if (d.is_down() || dd >= Scalar(2)) continue;
contest += (2 - dd) / 2; // a rusher in coverage (a lineman's hands: no swipe of his own here)
best_bs = max(best_bs, Scalar(0.3));
            }
            // The catch window (#34 round 2, Rob 2026-11-20): on a short throw (under 15 m of air) a
            // route runner's break leaves the defenders less of the ball, and on any throw a good cover
            // man is right on it - the contest x max(0.3, 1 - 2.5 x (his route running - 0.75) [short
            // throws only] + 3.0 x (the closest defender's man coverage - 0.75)).
            // A tight end (in-line, flexed or a wing) gets kTeRouteShare of the route runner's part (#34
            // round 3, Rob: the window is a wide receiver's skill, less a tight end's).
            const Scalar route_share = inline_te(int(ri)) || int(ri) == flex_ || int(ri) == wing_ ? kTeRouteShare : Scalar(1);
            {
Scalar f = 1;
if (length(b.pos - throw_from_) < 15) f -= route_share * kRouteWindow * (unit(setup_.receivers[ri].routes_r(route_class(int(ri)))) - Scalar(0.75));
// #112 break and drive: a zone defender (no man, no match lock) who drove on it contests it by his zone
// coverage; a man or locked defender by his man coverage.
Scalar man_k = 1;
if (closest_k < 7) {
    const bool zone_c = roles_[closest_k].job != Job::Man && roles_[closest_k].job != Job::Blitz && lock_[closest_k] < 0;
    const SkillRatings& cd = setup_.defenders[closest_k];
    if (zone_c) f += kCoverWindow * (unit(cd.zone_r()) - Scalar(0.75));
    else man_k = std::exp(Scalar(1.2) * (unit(cd.man_coverage) - Scalar(0.75))); // #184 item 69: x1.33 / 1 / 0.74 / 0.58, no floor on it
}
contest *= max(Scalar(0.3), f) * man_k;
            }
            // Behind the line (QB realism Q6, Rob 2026-11-22): a screen or swing is caught with the defence
            // coming up from in front - he catches it and is tackled - so the contest x kBehindContest. (T:
            // with the downfield contest, swings were broken up 40% of the time with the back 5 m clear.)
            if (ball_target_.x < 0) contest *= kBehindContest;
            const bool contested = contest > 0;
            report_.contested = report_.contested || contested;
            // Pass interference (rulebook 21): a defender within 1 m of the target as the ball gets
            // there. He may have played through the receiver (DPI if it falls incomplete), or the
            // receiver pushed off him or the throw followed a rub (OPI).
            const bool tangled = setup_.fouls && static_cast<int>(ri) == report_.target && closest_k < 7 && closest < Scalar(1.0);
            bool dpi_roll = false;
            if (tangled) {
const Scalar opi = setup_.foul_rates.opi * foul_proneness(setup_.receivers[ri].penalties) + (report_.picks > 0 ? setup_.foul_rates.opi_rub : 0);
if (rng01() < opi) flag_offense(Foul::OffensivePI, 5 + static_cast<int>(ri));
dpi_roll = rng01() < setup_.foul_rates.dpi * foul_proneness(setup_.defenders[closest_k].penalties);
            }
            auto flag_dpi = [&]() {
if (!dpi_roll) return;
flag_defense(Foul::DefensivePI, static_cast<int>(closest_k));
report_.def_foul_x = max(Scalar(1), ball_target_.x / kMetresPerYard);
            };
            // #184 items 27, 147: who goes higher, by geometry - the receiver's top reach against the closest defender's, in
            // inches; about 2.5 points of a contested ball an inch of margin, tapering (was the jump ratings' difference).
            const Scalar r_top = reach_top(ch.id);
            Scalar over = 1;
            if (closest_k < 7) over = high_point((r_top - reach_top(defenders_[closest_k])) / Scalar(0.0254), Scalar(1));
            // #184 item 148: every defender within reach acts, in arrival order (the closest first, below); the others here.
            int crowd = 0;
            for (std::size_t k = 0; k < 7; ++k) {
                if (k == closest_k) continue;
                const Body& d = w_.body(defenders_[k]);
                if (!d.is_down() && length(d.pos - b.pos) < Scalar(2) + d.params.arm_extra) ++crowd;
            }
            if (closest_k < 7 && ball_.pos.z > reach_top(defenders_[closest_k])) closest_k = 7; // over his hands: no play on it
            if (closest_k < 7) {
const Scalar weight = (2 - closest) / 2;
const Scalar bs = unit(setup_.defenders[closest_k].pbu_r()); // #89 C: the swat reads breakups...
const Scalar bi = unit(setup_.defenders[closest_k].int_r()); // ... the pick, interceptions
const Scalar hk = hawk(setup_.defenders[closest_k].ball_hawk); // ball hawk (#74), as above
Scalar u_int = 1, u_pbu = 1;
user_ball(defenders_[closest_k], u_int, u_pbu); // the user's Y / A (rulebook 38)
const Scalar p_int = weight > Scalar(0.5) ? weight * Scalar(0.053) * bi * (defenders_[closest_k] == jumper_ ? kBlindInt : Scalar(1)) * hk * u_int : Scalar(0);
// #112 the finish: a zone defender (not the one you control) goes for the hit instead of the ball by his
// hit or wrap tendency; the hit reads his hit power where the swat reads breakups.
const std::size_t ck = closest_k;
const bool zone_d = roles_[ck].job != Job::Man && roles_[ck].job != Job::Blitz && lock_[ck] < 0 && !(defenders_[ck] == user_def_ && user_live_) && ball_target_.x >= 0;
// Yours (rulebook 38): A hits him, by the same odds (user_hit's timing in place of the swat's).
const Scalar u_hit = user_hit(defenders_[ck]);
if (u_hit > 0) u_pbu = u_hit;
// #184 item 142: every defender picks - play the ball, break it up or hit - weighted by phase (in phase: on his hip or
// in front), his ball hawk, hit or wrap, closing speed and the situation (no hit on a ball behind the line). Yours keeps
// your buttons. The zone defender's old hit roll is part of it.
const SkillRatings& cdr = setup_.defenders[ck];
const Body& cdb = w_.body(defenders_[ck]);
const Vec2 bdir2 = normalized_or(Vec2{ball_.vel.x, ball_.vel.y}, {1, 0});
const bool in_phase = dot(cdb.pos - b.pos, bdir2) > Scalar(-0.3);
const Scalar closing_d = max(Scalar(0), dot(cdb.vel - b.vel, normalized_or(b.pos - cdb.pos, {1, 0})));
int option = 1; // 0 the ball, 1 break it up, 2 the hit
bool hit = u_hit > 0;
if (hit) option = 2;
else if (defenders_[ck] == user_def_ && user_live_) option = u_int > u_pbu ? 0 : 1;
else {
    const Scalar w_ball = hk * (in_phase ? Scalar(1.0) : Scalar(0.45));
    const Scalar w_break = (2 - hk) * Scalar(0.9);
    const Scalar w_hit = ball_target_.x < 0 ? Scalar(0)
                       : (zone_d ? Scalar(1) : Scalar(0.35)) * clamp(kHitTry + kHitLean * (unit(cdr.hit_or_wrap) - Scalar(0.5)), Scalar(0), Scalar(1)) * 2
                             * (closing_d > 3 ? Scalar(1.3) : Scalar(0.7));
    const Scalar roll_o = rng01() * (w_ball + w_break + w_hit);
    option = roll_o < w_ball ? 0 : roll_o < w_ball + w_break ? 1 : 2;
    hit = option == 2;
}
if (hit) report_.zone_hits = 1;
const Scalar skill = hit ? unit(cdr.hit_power) : bs;
// #34 fix pass: the receiver fights for it - x(1 - 1.2 x (his ball skills - 0.75)).
const Scalar p_pbu = (2 - hk) * weight * (Scalar(0.08) + Scalar(0.3) * skill) * (1 - Scalar(1.2) * (unit(setup_.receivers[ri].traffic_r()) - Scalar(0.75))) * u_pbu; // (#89 17: catch in traffic) // T: 0.1 + 0.35: passes defensed 12.1% of attempts, NFL ~11
const Scalar roll = rng01();
// #184 item 147: the swat reads the high point harder than the pick (both reaching, the swat against acrobatic catch).
const Scalar over_pbu = hit ? over : high_point((r_top - reach_top(defenders_[ck])) / Scalar(0.0254), Scalar(2)) * place_tight();
// #184 items 142, 144: the hit's jolt - closing speed along the line between them x his share of the weight, x1.2 unseen
// (from behind or his blind side); knocks it loose on a smooth curve of the jolt against catch in traffic.
Scalar p_hit = 0;
if (hit) {
    const Scalar md = cdb.params.mass, mr = b.params.mass;
    const bool unseen = dot(b.facing, cdb.pos - b.pos) < 0;
    const Scalar jolt = closing_d * md / (md + mr) * (unseen ? Scalar(1.2) : Scalar(1));
    p_hit = Scalar(0.55) / (1 + std::exp(-(jolt - Scalar(3) + Scalar(4) * (unit(setup_.receivers[ri].traffic_r()) - Scalar(0.75))) / Scalar(0.7))) * u_pbu;
}
// #184 item 142: break it up's form by position - the swat in phase (answered by acrobatic catch), through the hands
// from behind (answered by catch in traffic).
const Scalar answer = in_phase ? 1 - Scalar(1.2) * (unit(setup_.receivers[ri].acrobatic_catch) - Scalar(0.75))
                               : 1 - Scalar(1.2) * (unit(setup_.receivers[ri].traffic_r()) - Scalar(0.75));
const Scalar p_int_o = option == 0 ? p_int * over * Scalar(1.6) : Scalar(0);
const Scalar p_pbu_o = option == 1 ? p_pbu / max(Scalar(0.2), 1 - Scalar(1.2) * (unit(setup_.receivers[ri].traffic_r()) - Scalar(0.75))) * max(Scalar(0.2), answer) * over_pbu * Scalar(1.15)
                     : option == 2 ? p_hit
                                   : Scalar(0);
if (roll < p_int_o) {
    report_.ball_play = 2;
    report_.intercepted_by = int(closest_k);
    end(PassOutcome::Interception);
    return;
}
if (!(roll < p_int_o + p_pbu_o)) {
    // #184 item 143: a missed pick - lunged, off balance 0.8 s (no tackle from him); a failed break-up - his next tackle
    // wraps x0.5 and misses +0.10. The hit is the tackle.
    if (option == 0) fail_lunge_[ck] = true;
    if (option == 1) fail_pbu_[ck] = true;
}
if (roll < p_int_o + p_pbu_o) {
    report_.ball_play = hit ? 6 : 2;
    report_.broken_up = true;
    report_.pbu_by = int(closest_k);
    if (hit) report_.hit_loose_by = int(closest_k);
    flag_dpi();
    end(PassOutcome::Incomplete);
    return;
}
            }
            // Longer throws are harder to catch: over the shoulder, in traffic, a harder ball.
            const Scalar air = length(b.pos - throw_from_);
            // Ball tracking (Rob 2026-11-18): on a deep ball (over 15 m) the distance and adjustment
            // penalties scale by 1 + 2.2 x (0.75 - ball tracking) - 0.47 at 99, 1.55 at 50, 1 at 75 (#34 step 2b: was
            // 1.6 x - 0.6 at 99, 1.4 at 50).
            const Scalar track = air > 15 ? Scalar(1) + Scalar(2.2) * (Scalar(0.75) - unit(setup_.receivers[ri].ball_tracking)) : Scalar(1);
            // How well it's placed for him: where the ball comes down against where he is (Rob
            // 2026-11-18). (It was the distance on the first tick the ball came within his reach -
            // always the edge of it - so nearly every catch paid the whole awkward-ball penalty:
            // a routine uncontested catch was held 88% of the time.)
            // (Final tuning 2026-12-09: how far off the ball's flight he stands, as the defenders' placement and the edge of
            // reach below - by the landing spot it was his distance the first tick it came within reach, always near the edge,
            // and a hard catch kept more speed than an easy one.)
            const Vec2 pdir = normalized_or(Vec2{ball_.vel.x, ball_.vel.y}, {1, 0});
            const Vec2 prel = b.pos - Vec2{ball_.pos.x, ball_.pos.y};
            const Scalar placed = 1 - clamp(abs(prel.x * pdir.y - prel.y * pdir.x) / kReach, Scalar(0), Scalar(1));
            // Goes over the middle (#74): in traffic between the numbers (within 10 yd of the middle) he goes up
            // for it - the contest's cost x(2 - L) - or shies from it, L = 0.6 at 0 to 1.4 at 100; off his hands
            // there a tip is x L more likely (he got his hands to it). His hands and ball skills set the base.
            const bool middle = abs(ball_target_.y) < yards(10);
            const Scalar Lm = middle ? Scalar(0.8) + Scalar(0.4) * unit(setup_.receivers[ri].over_middle) /* 0.8-1.2 (0.6-1.4 until evening the ends) */ : Scalar(1);
            const Scalar mid_brave = 2 - Lm;
            // #89 17: once catch in traffic is sent, spectacular catch (ball skills) narrows to the acrobatic ball:
            // the off-target and adjust costs x(1 - kAcrobatic x (ball skills - 0.75)).
            // (#184 item 145: catch in traffic no longer falls back to ball skills, so this always applies.)
            const Scalar acro = max(Scalar(0.2), 1 - kAcrobatic * (unit(setup_.receivers[ri].acrobatic_catch) - Scalar(0.75)));
            // #184 item 146: the edge of reach - a continuous catch chance by how far off his body (of his reach), 92 / 84 /
            // 72 / 60% at half reach and 70 / 45 / 25 / 12% at full extension by acrobatic catch; full inside a quarter.
            // (Final tuning: measured as how far off the ball's flight he stands, as the defenders' placement - by the landing
            // spot it was his distance the first tick it came within reach, always near the edge: drops were 16% of attempts.)
            const Vec2 fdir = normalized_or(Vec2{ball_.vel.x, ball_.vel.y}, {1, 0});
            const Vec2 frel = b.pos - Vec2{ball_.pos.x, ball_.pos.y};
            // ... or, if less, how far from where it comes down he'll be when it gets there (he's still closing on it).
            const Scalar fh = max(Scalar(1), length(Vec2{ball_.vel.x, ball_.vel.y}));
            const Scalar f_t = length(Vec2{ball_target_.x, ball_target_.y} - Vec2{ball_.pos.x, ball_.pos.y}) / fh;
            const Scalar f_pred = length(Vec2{ball_target_.x, ball_target_.y} - (b.pos + b.vel * f_t));
            const Scalar f_off = clamp(min(abs(frel.x * fdir.y - frel.y * fdir.x), f_pred) / (kReach + b.params.arm_extra), Scalar(0), Scalar(1));
            const int ac = setup_.receivers[ri].acrobatic_catch;
            const Scalar at_half = rating_curve(ac, Scalar(0.92), Scalar(0.84), Scalar(0.72), Scalar(0.60));
            const Scalar at_full = rating_curve(ac, Scalar(0.70), Scalar(0.45), Scalar(0.25), Scalar(0.12));
            const Scalar edge_k = f_off <= Scalar(0.25) ? Scalar(1)
                                : f_off <= Scalar(0.5) ? 1 + (at_half - 1) * (f_off - Scalar(0.25)) / Scalar(0.25)
                                                       : at_half + (at_full - at_half) * (f_off - Scalar(0.5)) / Scalar(0.5);
            // The sideline pin (#89 T3-29): his man rode him (won the squeeze within kPinRecent ticks of the throw), is on
            // his inside or on top of him (kPinOver) within kSqueezeReach at the catch, the ball coming down within kPinRoom of his sideline - no room
            // to get his feet down.
            Scalar pin_cost = 0;
            if (const int by = rode_by_[ri]; by >= 0 && throw_tick_ - rode_tick_[ri] <= kPinRecent) {
                const Body& pd = w_.body(defenders_[std::size_t(by)]);
                const Scalar dy = pd.pos.y, ry = ball_target_.y;
                const Scalar room = clamp((abs(ry) - (kSideline - kPinRoom)) / (kPinRoom - kPinFull), Scalar(0), Scalar(1));
                if (room > 0 && abs(dy) < abs(ry) + kPinOver && dy * ry >= 0 && length(pd.pos - b.pos) < kSqueezeReach) {
                    report_.pinned = true;
                    pin_cost = kPinCatch * room;
                }
            }
            // #184 item 136: the clean-ball drop, continuous by catching - 2 / 5 / 9 / 14% at 99 / 75 / 50 / 30 - with the base
            // shift kept so a 75 holds today's clean ball until the final tuning re-sets it for the completion rate.
            const Scalar p = (1 - rating_curve(setup_.receivers[ri].catching, Scalar(0.02), Scalar(0.05), Scalar(0.09), Scalar(0.14)) + kCatchShift) * edge_k
- Scalar(0.05) * Scalar(crowd) // #184 item 148: a second man crowding the high point
- pin_cost
- min(air > 15 ? kDeepContestMax : Scalar(0.5), place_tight() * over * contest * mid_brave * max(Scalar(0.03), Scalar(0.18) + Scalar(0.3) * best_bs - Scalar(0.35) * (unit(setup_.receivers[ri].traffic_r()) - Scalar(0.75))) * (air > 15 ? kDeepContest : Scalar(1)))
- track * min(kDeepDropMax, kDeepDrop * max(Scalar(0), air - 15))
- (ball_speed > 24 ? Scalar(0.025) : Scalar(0)) // a true fastball (T: at 21 m/s nearly every throw paid it); (the off-target cost: edge_k, #184 item 146)
// A ball he had to adjust to (behind him, away from his path) is harder to hold.
- acro * track * (air > 15 ? kDeepAdjust : Scalar(1)) * min(Scalar(0.3), Scalar(0.09) * max(Scalar(0), length(Vec2{ball_target_.x, ball_target_.y} - intended_) - Scalar(0.6)));
            // Out of bounds (rulebook 15): he's past the sideline, or the ball comes down more than kToeTap past it - he
            // can't catch it with his feet in: incomplete (the roll still drawn, so the play's other numbers don't move).
            // #184 item 149: the toe tap - a ball coming down at the line (within a yard inside it to kToeTap past it), both
            // feet in by acrobatic catch, 95 / 85 / 70 / 55%.
            bool out_of_bounds = abs(b.pos.y) > kSideline || abs(ball_target_.y) > kSideline + kToeTap;
            if (!out_of_bounds && abs(ball_target_.y) > kSideline - Scalar(0.9) && rng01() >= rating_curve(ac, Scalar(0.95), Scalar(0.85), Scalar(0.70), Scalar(0.55)))
                out_of_bounds = true;
            if (rng01() < p && !out_of_bounds) {
report_.air_yards = b.pos.x / kMetresPerYard;
// The catch costs speed by how hard it was (Rob 2026-11-18): an easy ball in stride
// costs little; reaching for it, adjusting to a ball off target, one thrown behind
// him or one fought for in traffic costs a lot. difficulty = 0.45 x (1 - placed) +
// 0.25 x (off target / 2 m) + 0.3 if it's behind him + 0.35 x contest, 0..1; he loses
// kCatchSlowEasy..kCatchSlowHard of his velocity.
{
    const Vec2 land{ball_target_.x, ball_target_.y};
    const Scalar off_t = min(Scalar(1), length(land - intended_) / 2);
    const bool behind = length(b.vel) > 1 && dot(normalized_or(b.vel, {1, 0}), land - b.pos) < Scalar(-0.3);
    const Scalar diff = clamp(Scalar(0.45) * (1 - placed) + Scalar(0.25) * off_t + (behind ? Scalar(0.3) : Scalar(0)) +
                                  Scalar(0.35) * min(Scalar(1), contest),
                              Scalar(0), Scalar(1));
    // In stride (#34 round 2): a route runner catches it on the move - the difficulty x max(0,
    // 1 - 2.5 x (route running - 0.75)), so he keeps more of his speed into the run after it.
    const Scalar stride = max(Scalar(0), 1 - route_share * kStrideCatch * (unit(setup_.receivers[ri].routes_r(route_class(int(ri)))) - Scalar(0.75))); // #184 items 151, 154: continuous
    const Scalar diff_r = clamp(diff * stride, Scalar(0), Scalar(1));
    report_.catch_difficulty = diff_r;
    w_.apply_impulse(ch.id, -b.vel * ((kCatchSlowEasy + (kCatchSlowHard - kCatchSlowEasy) * diff_r) * b.params.mass), false);
}
// Caught by someone other than the man it was thrown to (any eligible within reach can): official
// scoring credits the catch, and the target, to him; his route, and the coverage on him at the catch
// (the nearest defender).
if (static_cast<int>(ri) != report_.target) {
    report_.target = static_cast<int>(ri);
    report_.route = static_cast<int>(route_of(static_cast<int>(ri)));
    Scalar near = 1e9;
    for (int k = 0; k < 7; ++k) {
        const Scalar dd = length(w_.body(defenders_[std::size_t(k)]).pos - b.pos);
        if (dd < near) {
            near = dd;
            report_.covered_by = k;
        }
    }
    report_.separation_catch = near;
}
start_carry(ch.id, setup_.receivers[ri]);
user_hit_after(ch.id); // your A hit didn't knock it loose (#112)
return;
            }
            // Uncontested: a drop if it was a catchable ball, otherwise just a difficult catch not
            // made (deep over the shoulder, well off target, at the edge of his reach).
            const Scalar off = length(Vec2{ball_target_.x, ball_target_.y} - intended_);
            if (out_of_bounds) { // out of bounds: nobody's catch, no drop (the pass interference still stands)
                if (contested) flag_dpi();
                end(PassOutcome::Incomplete);
                return;
            }
            if (contested) {
// Off his hands in traffic: the nearest defender may catch the ricochet (Rob
// 2026-11-18; T): chance kTipInt x (0.5 + ball skills) x how close he is (NFL: about
// a sixth of interceptions come off tipped balls).
if (closest_k < 7) {
    const Scalar w = (2 - closest) / 2;
    Scalar u_int = 1, u_pbu = 1;
    user_ball(defenders_[closest_k], u_int, u_pbu); // a user's swat (A) never catches the ricochet (rulebook 38)
    // #184 item 148: the tip pick about doubles with two there (0.045 -> about 0.10).
    if (u_int > 0 && rng01() < kTipInt * (crowd > 0 ? Scalar(2.2) : Scalar(1)) * (Scalar(0.5) + unit(setup_.defenders[closest_k].int_r())) * w * Lm * Lm) { // (#89 C: interceptions) // (x L twice: evening the ends, Rob 2026-11-22 - going up in traffic gets picked)
        report_.ball_play = 4;
        report_.intercepted_by = int(closest_k);
        report_.tipped = true;
        end(PassOutcome::Interception);
        return;
    }
}
report_.broken_up = true;
report_.ball_play = 3;
            }
            else if (air < 25 && off < Scalar(1.2)) report_.dropped = true;
            if (contested) flag_dpi();
            else if (!report_.dropped) report_.difficult = true; // (it was both: a drop was also counted as a difficult catch)
            end(PassOutcome::Incomplete);
            return;
        }
    }
}

// Someone has the ball and is running with it (a catch or a handoff): the contact system takes
// over the defence. Technique speed limits from coverage end here.
int PassPlay::route_class(int i) const
{
    const auto& path = paths_[std::size_t(i)];
    if (path.empty()) return route_depth(route_of(i));
    const Scalar brk = (path.size() > 1 ? path[0].x : path.back().x) - start_[std::size_t(i)].x;
    const Scalar yd = brk / kMetresPerYard;
    return yd < 10 ? 0 : yd < 20 ? 1 : 2;
}

Scalar PassPlay::reach_top(BodyId id) const
{
    const Body& b = w_.body(id);
    auto timing = [](int t) { return rating_curve(t, Scalar(0.95), Scalar(0.85), Scalar(0.70), Scalar(0.55)); };
    for (std::size_t i = 0; i < 5; ++i)
        if (receivers_[i] == id) return top_reach(b.params, setup_.receivers[i].jump_r(), timing(setup_.receivers[i].ball_tracking));
    for (std::size_t k = 0; k < 7; ++k)
        if (defenders_[k] == id) return top_reach(b.params, setup_.defenders[k].jump_r(), timing(setup_.defenders[k].ball_tracking));
    for (std::size_t k = 0; k < 4; ++k)
        if (dl_[k] == id) return top_reach(b.params, setup_.rush[k].jump_r(), timing(setup_.rush[k].reading_offense_r()));
    return standing_reach(b.params);
}

// #184 item 81: each slide, step up or escape, his eyes drop 10 / 25 / 45 / 65% (pocket presence): his read is lost
// for 0.3-0.6 s, then he restarts it.
void PassPlay::eyes_drop()
{
    if (eyes_down_until_ >= w_.time()) return;
    if (rng01() >= rating_curve(setup_.qb.pocket, Scalar(0.10), Scalar(0.25), Scalar(0.45), Scalar(0.65))) return;
    eyes_down_until_ = w_.time() + Scalar(0.3) + Scalar(0.3) * rng01();
    ++report_.eyes_dropped;
}

Scalar PassPlay::run_dir_k(Vec2 aim) const
{
    const Body& q = w_.body(qb_);
    const Scalar v = length(q.vel);
    if (v < Scalar(0.5)) return 1;
    const Vec2 mv = q.vel / v, to = normalized_or(aim - q.pos, {1, 0});
    const Scalar c = dot(mv, to);
    Scalar k = c >= 0 ? 1 - Scalar(0.3) * c : 1 - Scalar(0.4) * c;
    if (mv.y * Scalar(setup_.qb.hand) > Scalar(0.3)) k *= Scalar(1.2); // toward his off-hand side (a right-hander's left, +y)
    return k;
}

bool PassPlay::unfelt(BodyId id)
{
    if (id >= unfelt_.size()) return false;
    if (unfelt_[id] == 0) {
        const Body& q = w_.body(qb_);
        const Body& b = w_.body(id);
        const bool behind = b.pos.x < q.pos.x;
        const bool blind = (b.pos.y - q.pos.y) * Scalar(setup_.qb.hand) > 0; // a right-hander's blind side is his left (+y)
        const Scalar p = rating_curve(setup_.qb.pocket, Scalar(0.08), Scalar(0.15), Scalar(0.25), Scalar(0.40)) * (behind || blind ? 2 : 1);
        unfelt_[id] = rng01() < p ? 2 : 1;
    }
    return unfelt_[id] == 2;
}

void PassPlay::start_carry(BodyId carrier, const SkillRatings& rr)
{
    carrier_ = carrier;
    carrier_seek_ = rr.seeks_contact; // (#74: steps out near the sideline when he avoids contact)
    ball_.state = BallState::Held;
    ball_.holder = carrier;
    phase_ = PlayPhase::AfterCatch;
    // After a catch everyone sees the ball at once (run reads were set at the snap).
    if (!is_run()) run_seen_.fill(0);
    for (BodyId d : defenders_) w_.set_speed_scale(d, 1);
    for (BodyId r : receivers_) w_.set_speed_scale(r, 1);
    std::vector<std::pair<BodyId, TacklerRatings>> tacklers;
    for (std::size_t k = 0; k < 7; ++k) {
        const SkillRatings& dr = setup_.defenders[k];
        tacklers.emplace_back(defenders_[k], TacklerRatings{dr.tackling, dr.pursuit, dr.hit_power, dr.willingness, dr.motor, dr.hit_or_wrap, dr.aggression, dr.reading_offense,
                                                            dr.card.get(Rating::Strength, 75)});
    }
    if (setup_.full_line) {
        for (std::size_t k = 0; k < 4; ++k) {
            const LinemanRatings& lr = setup_.rush[k];
            tacklers.emplace_back(dl_[k], TacklerRatings{lr.tackle_r(), lr.pursuit, lr.card.get(Rating::HitPower, 75), 60, lr.motor}); // linemen take him on square (#92: tackling; #184 item 23: his hit power, was strength)
            tacklers.back().second.strength = lr.strength;
        }
    }
    contact_ = std::make_unique<ContactSystem>(w_, carrier_,
                               CarrierRatings{rr.elusiveness, rr.break_tackle, rr.ball_security, rr.leg_drive, rr.balance, rr.reach_for_it, rr.seeks_contact, rr.stiff_arm,
                                                              rr.spin, rr.dead_leg, rr.jump_cut, rr.hurdle, rr.stop_go, rr.quickness, rr.vision, rr.card.get(Rating::Strength, 75)},
                               tacklers, yards(setup_.yards_to_goal), is_run() ? 0 : kTicksPerSecond * 3 / 10);
    if (setup_.to_go > 0) contact_->set_line_to_gain(yards(Scalar(setup_.to_go)));
    for (std::size_t k = 0; k < 7; ++k) { // #184 item 143: what his failed play on the ball costs his tackle
        if (fail_lunge_[k]) contact_->delay(defenders_[k], kTicksPerSecond * 8 / 10);
        if (fail_pbu_[k]) contact_->weaken(defenders_[k]);
    }
    {
        // #184 item 121: once a play, each defender's spot (the lane spread), closing speed (0.05 / 0.15 / 0.25 / 0.35 s)
        // and, from the side or behind, missed (1 / 5 / 15 / 25%), by his vision. Marked for tuning (yards after the catch).
        const Scalar sp = rating_curve(rr.vision, Scalar(0.35), Scalar(0.9), Scalar(1.5), Scalar(2.0));
        const Scalar st = rating_curve(rr.vision, Scalar(0.05), Scalar(0.15), Scalar(0.25), Scalar(0.35));
        const Scalar miss = rating_curve(rr.vision, Scalar(0.01), Scalar(0.05), Scalar(0.15), Scalar(0.25));
        for (std::size_t i = 0; i < 32; ++i) {
            field_misread_.dy[i] = normal() * sp;
            field_misread_.dt[i] = normal() * st;
            field_misread_.unseen[i] = rng01() < miss;
        }
    }
    // Backs and wide receivers juke whenever they see the chance (Rob 2026-12-05, rulebook 18); not the QB, a tight end
    // or the fullback.
    for (int i = 0; i < 5; ++i)
        if (receivers_[std::size_t(i)] == carrier_)
            contact_->set_juker(i != te_ && i != te2_ && i != wing_ && i != flex_ && i != fb_);
}

// ---------------------------------------------------------------------------------------------
// Run fits (docs/research/football-philosophy/11 4.2-4.3), once at the snap of a designed run:
//  1. the line owns gaps: ends the C gaps, tackles the A gaps;
//  2. a blitzer owns his blitz gap (a tackle whose A gap it is steps out to the B gap);
//  3. box players (linebackers in the box, robber, bracket-in, the man on the back) take the open
//     gaps, cheapest first: |y - gap| + 0.5 x (depth - 4) yards, ties to strength (the lean);
//  4. force and alley players come from the coverage call;
//  5. a gap nobody owns (a bubble) goes to the alley player on that side, who fills it late; with no
//     alley that side it stays open - the defence's designed weakness.
// The front's alignment (m across, the left end first). Strength is the tight end's side (the
// left with none): Over puts the 3-technique there, Under on the weak side with the strong end
// tightened to a 5. (Standard 4-3 alignments; the yards T.)
void PassPlay::front_y(Front f, Scalar out[4]) const
{
    // Strong side left (+y); mirrored for a tight end on the right.
    Scalar b[4] = {kEvenY[0], kEvenY[1], kEvenY[2], kEvenY[3]};
    switch (f) {
    case Front::Even: break;
    case Front::Over: b[0] = 3.9; b[1] = 2.0; b[2] = -0.6; b[3] = -4.2; break;     // 3-tech strong, 1-tech weak
    case Front::Under: b[0] = 3.5; b[1] = 0.6; b[2] = -2.0; b[3] = -4.2; break;    // 1-tech strong, 3-tech weak
    case Front::Wide: b[0] = 5.0; b[1] = 2.0; b[2] = -2.0; b[3] = -5.0; break;     // two 3-techs, wide 9s
    case Front::GoalLine: b[0] = 2.1; b[1] = 0.69; b[2] = -0.69; b[3] = -2.1; break; // A and B gaps
    case Front::Odd: b[0] = 5.0; b[1] = 2.4; b[2] = 0.0; b[3] = -3.0; break;          // OLB, 4i, nose, 5-tech
    }
    const bool right = te_ >= 0 && setup_.te_side < 0;
    for (int i = 0; i < 4; ++i) out[i] = right ? -b[3 - i] : b[i];
}

// The box linebackers shift with the front (Rob 2026-11-20; section 16, *Fronts*): each off-ball
// defender in the box (within 6 yd deep and 3 across, not a blitzer) moves toward the open gap
// nearest the one he'd have had against the even front - 70% of the way, at most 1.2 yd. Against the
// even front nobody moves. Gaps: A, B and C each side (yards 0.75, 2.3, 3.9); each lineman owns the
// one nearest where he lines up, ends first (as the run fits).
void PassPlay::shift_box(Vec2 (&spots)[7]) const
{
    if (setup_.front == Front::Even || setup_.front == Front::GoalLine) return;
    const Scalar G[6] = {Scalar(0.75), -Scalar(0.75), Scalar(2.3), -Scalar(2.3), Scalar(3.9), -Scalar(3.9)};
    auto open_gaps = [&](Front f, bool open[6]) {
        Scalar y[4];
        front_y(f, y);
        for (int g = 0; g < 6; ++g) open[g] = true;
        for (int k : {0, 3, 1, 2}) {
            const Scalar yy = (y[k] + Scalar(setup_.slant) * kSlantGap) / kMetresPerYard;
            int best = -1;
            Scalar bd = 1e9;
            for (int g = 0; g < 6; ++g)
if (open[g] && abs(G[g] - yy) < bd) {
    bd = abs(G[g] - yy);
    best = g;
}
            if (best >= 0) open[best] = false;
        }
    };
    bool even_open[6], now_open[6];
    open_gaps(Front::Even, even_open);
    open_gaps(setup_.front, now_open);
    auto nearest = [&](const bool open[6], Scalar y) {
        int best = -1;
        Scalar bd = 1e9;
        for (int g = 0; g < 6; ++g)
            if (open[g] && abs(G[g] - y) < bd) {
bd = abs(G[g] - y);
best = g;
            }
        return best;
    };
    for (int i = 0; i < 7; ++i) {
        Vec2& p = spots[i];
        // (T: out to 4.5 yd it moved the man over a tight end off him - the QB's run check then read
        // him as an extra man in the box.)
        if (roles_[std::size_t(i)].job == Job::Blitz || p.x > 6 || abs(p.y) > Scalar(3)) continue;
        const int home = nearest(even_open, p.y);
        if (home < 0) continue;
        const int now = nearest(now_open, G[home]);
        if (now < 0) continue;
        p.y += clamp((G[now] - G[home]) * Scalar(0.7), -Scalar(1.2), Scalar(1.2));
    }
}

// A run's leverage against the front (section 16, *Fronts*; T), added to each defender's edge in
// the run rolls:
//  - alignment: moved toward the play side from where the even front had him, the blocker has to
//    reach him (+0.08 per 1.2 m, at most 0.08 either way); moved away, the angle is the blocker's;
//  - the goal-line gap charge: +0.12 (everyone fires low into a gap);
//  - a slant toward the play side +0.10 (he's across the blocker's face into the hole), away -0.08
//    (he's run himself out of it).
void PassPlay::front_run_edges(const Scalar dl_y[4])
{
    const Scalar aim = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()].hole_y;
    const Scalar p = aim >= 0 ? Scalar(1) : Scalar(-1);
    for (int k = 0; k < 4; ++k) {
        Scalar e = Scalar(0.08) * clamp((dl_y[k] - kEvenY[k]) * p / Scalar(1.2), Scalar(-1), Scalar(1));
        if (setup_.front == Front::GoalLine) e += kGapCharge;
        if (setup_.slant != 0) e += Scalar(setup_.slant) * p > 0 ? Scalar(0.10) : -Scalar(0.08);
        pairs_[std::size_t(k)]->add_run_edge(e);
    }
}

void PassPlay::assign_run_fits()
{
    gap_y_.fill(Scalar(1000));
    fit_.fill(RunFit::None);
    fit_side_.fill(0);
    shoot_.fill(false);
    // A L/R, B L/R, C L/R - and a D gap a yard outside each in-line tight end (Rob 2026-11-19: the
    // gap a tight end makes; the defence has to fit it, so heavy sets stretch it).
    Scalar G[8] = {yards(0.75), -yards(0.75), yards(2.3), -yards(2.3), yards(3.9), -yards(3.9), 0, 0};
    int ng = 6;
    for (int t : {te_, te2_}) {
        if (t < 0 || !setup_.full_line) continue;
        const Scalar ty = w_.body(receivers_[std::size_t(t)]).pos.y;
        G[ng++] = ty + (ty >= 0 ? Scalar(1) : Scalar(-1)) * yards(1.0);
    }
    // 1. The line's gaps from the front (section 16, *Fronts*): each lineman owns the gap nearest
    //    where he lines up - the next one over if the line slants - ends first.
    int owner[8] = {1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000}; // 100+k = lineman k, 1000 = open, else a defender
    for (int k : {0, 3, 1, 2}) {
        const Scalar y = dl_start_y_[std::size_t(k)] + Scalar(setup_.slant) * kSlantGap;
        int best = -1;
        Scalar bd = 1e9;
        for (int g = 0; g < ng; ++g) {
            if (owner[g] != 1000) continue;
            if (abs(G[g] - y) < bd) {
bd = abs(G[g] - y);
best = g;
            }
        }
        owner[best] = 100 + k;
        dl_gap_y_[std::size_t(k)] = G[best];
    }
    if (setup_.run < 0) return;
    auto nearest_gap = [&](Scalar y, bool open_only) {
        int best = -1;
        Scalar bd = 1e9;
        for (int g = 0; g < ng; ++g) {
            if (open_only && owner[g] != 1000) continue;
            if (abs(G[g] - y) < bd) {
bd = abs(G[g] - y);
best = g;
            }
        }
        return best;
    };
    // 2. Blitzers.
    for (int i = 0; i < 7; ++i) {
        const std::size_t u = std::size_t(i);
        if (roles_[u].job != Job::Blitz) continue;
        const Scalar y = roles_[u].landmark.y;
        if (abs(y) > yards(4.6)) { // off the edge: he's the force on that side
            fit_[u] = RunFit::Force;
            fit_side_[u] = y >= 0 ? Scalar(1) : Scalar(-1);
            continue;
        }
        int g = nearest_gap(y, false);
        if (owner[g] >= 100 && owner[g] < 1000) {
            // A lineman's gap: he exchanges one gap outward (A -> B, same side).
            const int k = owner[g] - 100;
            const int out = g < 2 ? g + 2 : g;
            if (out != g && owner[out] == 1000) {
owner[out] = owner[g];
dl_gap_y_[std::size_t(k)] = G[out];
            }
        } else if (owner[g] != 1000) {
            g = nearest_gap(y, true);
            if (g < 0) continue;
        }
        owner[g] = i;
        fit_[u] = RunFit::Gap;
        gap_y_[u] = G[g];
    }
    // 3. Box players take the open gaps, cheapest first.
    struct Pair {
        Scalar cost;
        int d, g;
    };
    std::vector<Pair> pairs;
    for (int i = 0; i < 7; ++i) {
        const std::size_t u = std::size_t(i);
        const Job j = roles_[u].job;
        const bool man_on_back = j == Job::Man && man_[u] == 4;
        const bool box = (j == Job::Hook && abs(roles_[u].landmark.y) <= yards(5)) || j == Job::MiddleHole || j == Job::TampaMike ||
         j == Job::Robber || j == Job::BracketIn || man_on_back;
        if (!box || fit_[u] != RunFit::None) continue;
        const Vec2 at = w_.body(defenders_[u]).pos;
        const Scalar y = man_on_back ? w_.body(receivers_[4]).pos.y : at.y; // the man on the back plays the back's side
        for (int g = 0; g < ng; ++g) {
            if (owner[g] != 1000) continue;
            Scalar cost = abs(y - G[g]) / kMetresPerYard + Scalar(0.5) * (at.x / kMetresPerYard - 4);
            if (G[g] * lean_ < 0) cost += Scalar(0.01); // ties go to strength
            pairs.push_back({cost, i, g});
        }
    }
    std::stable_sort(pairs.begin(), pairs.end(), [](const Pair& a, const Pair& b) { return a.cost < b.cost; });
    for (const Pair& p : pairs) {
        const std::size_t u = std::size_t(p.d);
        if (fit_[u] != RunFit::None || owner[p.g] != 1000) continue;
        owner[p.g] = p.d;
        fit_[u] = RunFit::Gap;
        gap_y_[u] = G[p.g];
        // Shoots gaps: boom or bust, about 40% of snaps at an average tendency.
        shoot_[u] = w_.rng().next_unit() < Scalar(0.15) + Scalar(0.5) * unit(setup_.defenders[u].shoots_gaps);
    }
    // 4. Force and alley from the coverage call (11 4.1).
    auto give = [&](int i, RunFit f, Scalar side) {
        const std::size_t u = std::size_t(i);
        if (fit_[u] != RunFit::None) return;
        fit_[u] = f;
        fit_side_[u] = side;
    };
    switch (setup_.coverage) {
    case Coverage::Cover3:
    case Coverage::Cover3Match: {
        // By the variant (docs/defensive-variants.md 4.3): Buzz - the slot defenders force; Sky - the
        // rotated safety forces on his side; Cloud - the squat corner forces, the rotated safety (his deep
        // third) is the alley, late; the slot defender inside him fits the box.
        const Scalar s = rot_;
        const int ns = s > 0 ? 2 : 3, no = 5 - ns, cs = s > 0 ? 0 : 1;
        if (setup_.cover3 == Cover3Call::Sky) {
            give(6, RunFit::Force, s);
        } else if (setup_.cover3 == Cover3Call::Cloud) {
            give(cs, RunFit::Force, s);
            give(6, RunFit::Alley, s);
        } else {
            give(ns, RunFit::Force, s);
        }
        give(no, RunFit::Force, -s);
        break;
    }
    case Coverage::FireZone:
        give(2, RunFit::Force, 1);
        give(3, RunFit::Force, -1);
        break;
    case Coverage::Cover2:
    case Coverage::Tampa2:
        give(0, RunFit::Force, 1);
        give(1, RunFit::Force, -1);
        give(2, RunFit::Alley, 1);
        give(3, RunFit::Alley, -1);
        break;
    case Coverage::Cover4:
    case Coverage::Palms:
        give(2, RunFit::Force, 1);
        give(3, RunFit::Force, -1);
        give(5, RunFit::Alley, 1);
        give(6, RunFit::Alley, -1);
        break;
    case Coverage::Man2:
        give(5, RunFit::Alley, 1);
        give(6, RunFit::Alley, -1);
        break;
    case Coverage::Cover6: {
        // Quarters side: the apex forces, the quarters safety is the alley; half side as Cover 2 - the
        // squat corner forces, the hook-curl player is the alley.
        const Scalar q = rot_;
        const int nq = q > 0 ? 2 : 3, cq = q > 0 ? 0 : 1, sq = q > 0 ? 5 : 6;
        give(nq, RunFit::Force, q);
        give(sq, RunFit::Alley, q);
        give(1 - cq, RunFit::Force, -q);
        give(5 - nq, RunFit::Alley, -q);
        break;
    }
    default: break; // Cover 1 / Cover 0: the ends contain, the man defenders come when their man blocks
    }
    // 5. Bubbles to the alley player on that side (he fills them late). In 2-Man the half safeties
    // are only late support: the bubble stays open (11 4.3).
    for (int g = 0; g < ng && setup_.coverage != Coverage::Man2; ++g) {
        if (owner[g] != 1000) continue;
        const Scalar side = G[g] > 0 ? Scalar(1) : Scalar(-1);
        for (int i = 0; i < 7; ++i) {
            const std::size_t u = std::size_t(i);
            if (fit_[u] == RunFit::Alley && fit_side_[u] == side) {
fit_[u] = RunFit::Gap;
gap_y_[u] = G[g];
owner[g] = i;
break;
            }
        }
    }
}

// Run blocking off the Mike callout (Rob 2026-11-18). The line declares the Mike before a run as
// it does for a pass (declare_protection(true): the same count, the same wrong-call roll). The
// centre climbs to the declared Mike. The free blockers - the centre when he isn't doubling (or as
// he comes off it), the inside-zone cutoff tackle, the gap runs' climbers - own the gaps around
// their spot (the centre both A and B gaps, 2.6 yd either side; the others 2 yd). From 3 + 9 x
// (1 - anticipation) ticks after the snap a free blocker takes the first off-ball defender coming
// into his gaps - at the line (inside 1.5 yd) or charging it (inside 4 yd, closing faster than
// 2 m/s) - and stays on him. Nobody knows who's blitzing: a blitzer is picked up because he came
// through a free blocker's gaps; one who comes where there's no free blocker (power's backside, the
// pulled guard's gap) or a wrong Mike call leaves free, is free.
// A receiver's route waypoints in field metres, from his spot (the constructor; again when the QB
// flips a designed-side concept at the snap).
void PassPlay::build_path(int i, Vec2 spot)
{
    const Scalar outward = spot.y >= 0 ? 1 : -1;
    auto& path = paths_[std::size_t(i)];
    path.clear();
    // Route depths count from the line: a back's flat or drag gets past the line of scrimmage
    // after its first step instead of running out its whole shape in the backfield.
    bool first = true;
    const Route rt = route_of(i);
    for (Vec2 p : route_shape(rt, depth_of(i))) {
        Vec2 at = spot + Vec2{p.x, p.y * outward} * kMetresPerYard;
        if (!first && spot.x < -yards(2) && rt != Route::Screen && rt != Route::Swing) at.x = max(at.x, yards(p.x - 1)); // (a screen and a swing stay behind the line)
        path.push_back(at);
        first = false;
    }
    for (Vec2& p : path) {
        p.y = clamp(p.y, -kSideline + 3, kSideline - 3);  // stay in bounds
        p.x = min(p.x, yards(setup_.yards_to_goal + 9)); // and short of the end line
    }
}

Route PassPlay::route_of(int i) const
{
    const PassConcept& c = pass_concept();
    if (c.te_concept) {
        if (i == fb_) return Route::Flat;
        // By the tight end's side (in 10 personnel the left slot is the Y).
        const bool left = te_ < 0 || setup_.te_side > 0;
        return c.routes[static_cast<std::size_t>(left || i == 4 ? i : 3 - i)];
    }
    if (i == fb_) return Route::Flat; // the fullback leaks to the flat on his side
    return i == te_ && c.te_route >= 0 ? static_cast<Route>(c.te_route) : c.routes[static_cast<std::size_t>(mirror_ && i < 4 ? 3 - i : i)];
}

std::uint8_t PassPlay::drawn_of(int i) const
{
    const PassConcept& c = pass_concept();
    if (i < 0 || i > 4 || i == fb_) return 0;
    if (c.te_concept) {
        const bool left = te_ < 0 || setup_.te_side > 0;
        return c.drawn[static_cast<std::size_t>(left || i == 4 ? i : 3 - i)];
    }
    if (i == te_ && c.te_route >= 0) return 0;
    return c.drawn[static_cast<std::size_t>(mirror_ && i < 4 ? 3 - i : i)];
}

Scalar PassPlay::depth_of(int i) const
{
    const PassConcept& c = pass_concept();
    if (i == fb_) return 0;
    if (c.te_concept) {
        const bool left = te_ < 0 || setup_.te_side > 0;
        return c.depth[static_cast<std::size_t>(left || i == 4 ? i : 3 - i)];
    }
    if (i == te_ && c.te_route >= 0) return 0;
    return c.depth[static_cast<std::size_t>(mirror_ && i < 4 ? 3 - i : i)];
}

const LinemanRatings& PassPlay::pair_blocker(std::size_t k) const
{
    return pair_ol_[k] == 5 ? setup_.te_block : setup_.line[std::size_t(pair_ol_[k])];
}

// The tight ends and the fullback on a designed run (11 / 12 / 21 personnel; Rob 2026-11-18): the
// extra blockers. A tight end seals the nearest second-level defender outside him like the slot
// receiver he replaced, but with a lineman's block (the pickup contest, his footwork and
// technique); the fullback leads through the hole onto the second-level defender nearest it.
void PassPlay::setup_te_run()
{
    if (te_ < 0 || setup_.run < 0 || !setup_.full_line) return;
    // Each tight end seals the second-level man outside him, a lineman's block (see the walls); the
    // fullback leads through the hole (seal_target). (T: a tight end blocking the end instead - his
    // tackle free to climb - ran worse: 11 personnel 3.8 a carry; 12 personnel 2.4-3.8.)
    for (int i : {te_, te2_, fb_, wing_})
        if (i >= 0) seals_[std::size_t(i)] = true;
    // The tight end's lead (#89 T2-23; an insert, the H-back's iso): with two tight ends and no fullback, on an inside
    // zone, power or the dive, the tight end on the side away from the hole leads through it onto the linebacker
    // filling it, as a fullback does - his lead block. (Outside zone, counter and trap keep both sealing.)
    const RunConcept& rc = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
    if (fb_ < 0 && te2_ >= 0 && (rc.scheme == RunScheme::InsideZone || rc.scheme == RunScheme::Power || rc.scheme == RunScheme::Dive)) {
        for (int t : {te_, te2_})
            if (t >= 0 && start_[std::size_t(t)].y * rc.hole_y < 0) te_lead_ = t;
        report_.te_lead = te_lead_ >= 0;
    }
}

// A tight end's man (Rob 2026-11-18; T): the nearest defender outside him (wider than a yard
// inside his spot) within 8 yd, else the nearest; nobody another blocker already has. (T: going for the nearest he climbed to the
// Mike the centre had and left the Cover 3 force free: 43% of the first tackles.)
int PassPlay::seal_target(int i) const
{
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const Scalar ts = start_[std::size_t(i)].y >= 0 ? Scalar(1) : Scalar(-1);
    auto taken = [&](int k) {
        for (int o = 0; o < 5; ++o)
            if (o != i && seal_def_[std::size_t(o)] == k) return true;
        return false;
    };
    // The fullback's lead (21 personnel; Rob 2026-11-18) - and a tight end's insert (#89 T2-23): the second-level
    // defender nearest the hole (a yard past the line at the hole), within 8 yd - the linebacker filling it.
    if (i == fb_ || i == te_lead_) {
        const Vec2 hole{yards(1), yards(run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()].hole_y)};
        int best = -1;
        Scalar bd = 1e9;
        for (int k = 0; k < 7; ++k) {
            const Body& d = w_.body(defenders_[std::size_t(k)]);
            if (d.is_down() || d.pos.x > yards(8) || taken(k)) continue;
            const Scalar dd = length(d.pos - hole);
            if (dd < bd) {
bd = dd;
best = k;
            }
        }
        return best;
    }
    int seal = -1, near = -1;
    Scalar sb = 1e9, nb = 1e9;
    for (int k = 0; k < 7; ++k) {
        const Body& d = w_.body(defenders_[std::size_t(k)]);
        if (d.is_down() || taken(k)) continue;
        const Scalar dd = length(d.pos - r.pos);
        if (dd < nb) {
            nb = dd;
            near = k;
        }
        if (d.pos.x > yards(8)) continue;
        // Nearest defender outside him (T: preferring the force player sent him to the Cover 2
        // corner, whom the wide receiver blocks, and left the nickel free).
        const bool outside = d.pos.y * ts > r.pos.y * ts - yards(1);
        if (!outside) continue;
        const Scalar key = dd;
        if (key < sb) {
            sb = key;
            seal = k;
        }
    }
    return seal >= 0 ? seal : near;
}

// The play-side tight end's seal is a real block (a hand-fight pair, as a lineman's): he leads his
// man by 0.4 s and, within 1.6 m of him, the pickup contest decides it - the defender slips it
// (chance as section 16's contest, the tight end's footwork and technique), or the hands lock and
// he's held until a late shed: 0.15 + 0.5 x (his block shedding - the tight end's footwork and
// technique, averaged) of them get off, 0.4-1.2 s after. (T: as a geometric wall like a receiver's
// stalk the force player slid inside him the next tick: 11 personnel ran 3.8 a carry, 10
// personnel 4.1.)
void PassPlay::te_seal(std::vector<BodyInput>& frame)
{
    if (!contact_) return;
    auto set_in = [&](BodyId id, Input in) {
        for (BodyInput& bi : frame)
            if (bi.id == id) {
bi.input = in;
return;
            }
        frame.push_back({id, in});
    };
    const Vec2 ball = w_.body(carrier_).pos;
    for (int i = 0; i < 5; ++i) {
        const std::size_t u = std::size_t(i);
        if (!seals_[u]) continue;
        const BodyId te = receivers_[u];
        const Body& tb = w_.body(te);
        if (tb.is_down()) continue;
        const LinemanRatings& tr = i == fb_ ? setup_.fb_block : setup_.te_block;
        if (seal_pair_[u]) {
            set_in(te, seal_pair_[u]->run_block_input(ball));
            const BodyId did = defenders_[std::size_t(seal_def_[u])];
            if (seal_pair_[u]->engaged()) set_in(did, seal_pair_[u]->rusher_input(nullptr, ball));
            contact_->set_blocked(did, seal_pair_[u]->engaged(), Scalar(0.6), te);
            continue;
        }
        if (seal_done_[u]) continue; // he lost his man: a receiver's stalk from here (receiver_ai)
        const int k = seal_target(i);
        if (k < 0) continue;
        const Body& d = w_.body(defenders_[std::size_t(k)]);
        if (length(d.pos - tb.pos) > Scalar(1.6)) continue; // still getting there (receiver_ai leads him)
        const SkillRatings& dr = setup_.defenders[std::size_t(k)];
        // #89 T2-23: the fullback's lead - and a tight end's insert - reads his lead block (unsent: footwork and
        // technique, as a seal does).
        const Scalar mine = (i == fb_ || i == te_lead_) && tr.lead_block >= 0 ? unit(tr.lead_block) : Scalar(0.5) * (unit(tr.footwork) + unit(tr.technique));
        const Scalar edge = Scalar(0.5) * (unit(dr.card.get(Rating::SpeedRush, 75)) + unit(dr.block_shedding)) - mine; // (#184 item 11)
        const Scalar p_slip = clamp(Scalar(0.03) + Scalar(0.04) * max(Scalar(0), -d.vel.x) + Scalar(0.6) * edge, Scalar(0.03), Scalar(0.7));
        if (rng01() < p_slip) {
            seal_done_[u] = true;
            beat_pickup_[std::size_t(k)] = true;
            continue;
        }
        LinemanRatings rr = LinemanRatings::overall(60, dr.weight);
        rr.speed = dr.speed;
        // #184 item 23: taking on the block with his own strength, shedding and anchor (the stand-ins at 15 under are
        // gone; unsent, 75). Mass at contact (his weight) still counts.
        rr.strength = dr.card.get(Rating::Strength, 75);
        rr.technique = dr.block_shedding;
        rr.block_shedding = dr.block_shedding;
        rr.anchor = dr.card.get(Rating::Anchor, 75);
        rr.trigger = dr.trigger;
        rr.reading_offense = dr.reading_offense;
        rr.pursuit = dr.pursuit;
        const Scalar ts = start_[u].y >= 0 ? Scalar(1) : Scalar(-1);
        seal_pair_[u] = std::make_unique<RushPair>(w_, te, defenders_[std::size_t(k)], tr, rr, RushStyle::Power, Vec2{0, ts}, false);
        seal_pair_[u]->set_run(true);
        const Scalar shed = clamp(Scalar(0.15) + Scalar(0.5) * edge, Scalar(0.02), Scalar(0.6));
        seal_pair_[u]->set_run_roll(Scalar(0), Scalar(0), shed);
        seal_def_[u] = k;
    }
}

// A late read: chance 0.12 + 0.4 x (1 - anticipation), 0.22 at 75 (T: at 0.1 + 0.35 and 0.25 s
// late every zone pickup still got there, 98-99%).
bool PassPlay::late_read(int ol)
{
    return rng01() < Scalar(0.12) + Scalar(0.4) * (1 - unit(setup_.line[std::size_t(ol)].trigger));
}

void PassPlay::run_pickups()
{
    if (!is_run() || !setup_.full_line) return;
    const int tick = static_cast<int>(w_.tick());
    // The exchange (zone runs and the dive): a guard whose read has come due hands his tackle to
    // the centre - hip to hip on the double already, or stepping over - and takes the man coming
    // through his B gap. The tackle gets a fresh roll against the centre (as when a double
    // releases: penetration 0.05 + 0.3e, late shed 0.12 + 0.5e).
    for (int o : {1, 3}) {
        const int k = exchange_pair_[std::size_t(o)];
        if (k < 0 || !pickup_on(o)) continue;
        exchange_pair_[std::size_t(o)] = -1;
        if (center_on_pair_) continue;
        const LinkId l = w_.link_between(ol_[std::size_t(o)], dl_[std::size_t(k)]);
        if (l != kNoLink) w_.remove_link(l);
        pairs_[std::size_t(k)] = std::make_unique<RushPair>(w_, ol_[2], dl_[std::size_t(k)], setup_.line[2], setup_.rush[std::size_t(k)],
                                            RushStyle::Power, Vec2{0, k < 2 ? Scalar(1) : Scalar(-1)}, false);
        pairs_[std::size_t(k)]->set_run(true);
        pairs_[std::size_t(k)]->set_run_roll(Scalar(0.05), Scalar(0.3), Scalar(0.12));
        pairs_[std::size_t(k)]->set_expecting();
        pair_ol_[std::size_t(k)] = 2;
        center_on_pair_ = true;
        center_released_ = true;
        if (pickup_[2] >= 0) pickup_[2] = -1; // he was climbing to the Mike: the Mike goes free
    }
    if (!gap_scheme_ && !center_on_pair_) {
        for (int s : {1, -1}) {
            const int g = s > 0 ? 1 : 3;
            if (pickup_[std::size_t(g)] >= 0 || pickup_on(2)) continue;
            if (zone_scheme_ && cutoff_ol_ >= 0 && kOlY[cutoff_ol_] * Scalar(s) > 0) continue; // the cutoff tackle's side
            if (tick < reaction_lag(setup_.line[std::size_t(g)].trigger)) continue;
            int k = -1;
            for (std::size_t q = 0; q < pairs_.size(); ++q)
if (pair_ol_[q] == g && !pair_off_[q]) k = int(q);
            if (k < 0) continue;
            const Body& me = w_.body(ol_[std::size_t(g)]);
            int best = -1;
            Scalar bd = 1e9;
            for (int i = 0; i < 7; ++i) {
bool taken = false;
for (int t : pickup_) taken = taken || t == i;
const Body& d = w_.body(defenders_[std::size_t(i)]);
const Scalar side_y = d.pos.y * Scalar(s);
if (taken || d.is_down() || side_y < yards(1.5) || side_y > yards(3.2) || d.pos.x < me.pos.x - 1) continue;
if (!(d.pos.x < yards(1.5) || (d.pos.x < yards(4) && d.vel.x < -2))) continue;
const Scalar dd = length(d.pos - me.pos);
if (dd < bd) {
    bd = dd;
    best = i;
}
            }
            if (best < 0) continue;
            pickup_[std::size_t(g)] = best;
            pickup_from_[std::size_t(g)] = late_read(g) ? tick + 24 : tick;
            exchange_pair_[std::size_t(g)] = k;
            break; // one exchange: the centre can only take one tackle
        }
    }
    int cand[4];
    int nc = 0;
    if (cutoff_ol_ >= 0) cand[nc++] = cutoff_ol_;
    if (!gap_scheme_ && !center_on_pair_) cand[nc++] = 2;
    for (int c : climbers_)
        if (c >= 0 && nc < 4) cand[nc++] = c;
    // Power and trap: the backside tackle hinges on the end, but his rule is inside gap first.
    int hinge_ol = -1, hinge_pair = -1;
    if (gap_scheme_ && scheme_ != RunScheme::Counter && !hinge_checked_) {
        hinge_ol = run_side_ > 0 ? 4 : 0;
        for (std::size_t q = 0; q < pairs_.size(); ++q)
            if (pair_ol_[q] == hinge_ol && !pair_off_[q]) hinge_pair = int(q);
        if (hinge_pair >= 0 && nc < 4) cand[nc++] = hinge_ol;
    }
    for (int k = 0; k < nc; ++k) {
        const int o = cand[k];
        const bool hinge = o == hinge_ol && hinge_pair >= 0;
        if (pickup_[std::size_t(o)] >= 0) continue;
        if (tick < reaction_lag(setup_.line[std::size_t(o)].trigger)) continue;
        const Body& me = w_.body(ol_[std::size_t(o)]);
        if (me.is_down()) continue;
        bool busy = false; // the cutoff tackle once he's picked up the end
        for (std::size_t q = 0; q < pairs_.size(); ++q)
            if (pair_off_[q] && pairs_[q]->blocker() == ol_[std::size_t(o)] && pairs_[q]->engaged()) busy = true;
        if (busy) continue;
        const Scalar reach = o == 2 && !gap_scheme_ ? yards(2.6) : yards(2);
        int best = -1;
        Scalar bd = 1e9;
        for (int i = 0; i < 7; ++i) {
            bool taken = false;
            for (int t : pickup_) taken = taken || t == i;
            const Body& d = w_.body(defenders_[std::size_t(i)]);
            if (taken || d.is_down() || abs(d.pos.y - kOlY[o]) > reach || d.pos.x < me.pos.x - 1) continue;
            if (hinge && abs(d.pos.y) > abs(kOlY[o]) + Scalar(0.3)) continue; // the hinge: his inside gap only
            const bool at_line = d.pos.x < yards(1.5);
            // (The hinge tackle's eyes start inside: he reads a box defender coming downhill at
            // his inside gap from 6 yd, 1.5 m/s - T: at the others' 4 yd he came off the end too
            // late to get back inside.)
            const bool charging = hinge ? d.pos.x < yards(6) && d.vel.x < Scalar(-1.5) : d.pos.x < yards(4) && d.vel.x < -2;
            if (!at_line && !charging) continue;
            const Scalar dd = length(d.pos - me.pos);
            if (dd < bd) {
bd = dd;
best = i;
            }
        }
        if (best < 0) continue;
        const Scalar ant = unit(setup_.line[std::size_t(o)].trigger);
        if (hinge) {
            // Already on the end: he comes off him for the man in his inside gap with chance
            // 0.5 + 0.4 x anticipation (0.8 at 75), once; the end goes free, chasing from behind.
            hinge_checked_ = true;
            if (rng01() >= Scalar(0.5) + Scalar(0.4) * ant) continue;
            RushPair& hp = *pairs_[std::size_t(hinge_pair)];
            const LinkId l = w_.link_between(hp.blocker(), hp.rusher());
            if (l != kNoLink) w_.remove_link(l);
            hp.set_inactive();
            pair_off_[std::size_t(hinge_pair)] = true;
            pickup_[std::size_t(o)] = best;
            continue;
        }
        // A late read (late_read: chance 0.12 + 0.4 x (1 - anticipation), 0.22 at 75): he sees him 0.4 s
        // later and keeps doing what he was doing until then.
        if (bust_ol_[std::size_t(o)]) continue; // #89 G: a missed assignment - he never comes off for him
        pickup_[std::size_t(o)] = best;
        pickup_from_[std::size_t(o)] = late_read(o) ? tick + 24 : tick;
    }
}

// Why a run went nowhere (11 10.3): by who got to him first and how he got there.
void PassPlay::log_stuff()
{
    if (report_.yards > 0) return;
    const ContactStats& t = report_.tackling;
    const BodyId ft = t.first_tackler;
    const Scalar y = t.first_attempt_y;
    if (misread_) {
        report_.stuff_cause = StuffCause::BackError;
        return;
    }
    for (std::size_t k = 0; k < 4 && setup_.full_line; ++k) {
        if (dl_[k] != ft) continue;
        if (pair_off_[k] && pairs_[k]->shed_time() < 0) {
            report_.stuff_cause = StuffCause::Unblocked; // the end left unblocked by design, never picked up
            return;
        }
        const Scalar play_side = hole_y_ != 0 ? hole_y_ : Scalar(1);
        report_.stuff_cause = dl_gap_y_[k] * play_side > 0 ? StuffCause::PenetrationPlayside : StuffCause::PenetrationBackside;
        return;
    }
    if (abs(y) > yards(4.2)) {
        report_.stuff_cause = StuffCause::EdgeSpill;
        return;
    }
    for (std::size_t i = 0; i < 7; ++i) {
        if (defenders_[i] != ft) continue;
        report_.stuff_cause = fit_[i] == RunFit::Gap && roles_[i].job != Job::Blitz && abs(y - gap_y_[i]) < yards(1.5)
                  ? StuffCause::LinebackerFill
                  : StuffCause::Unblocked;
        return;
    }
    report_.stuff_cause = StuffCause::Unblocked;
}

// The QB scrambles: the blocks let go, the defence sees it at once, and he's a ball carrier (a
// quarterback's carrying ratings until QBs have their own: less elusive and strong than a back).
void PassPlay::scramble()
{
    report_.run = true;
    report_.scramble = true;
    report_.target = -1;
    report_.time_to_throw = w_.time();
    if (setup_.full_line && !line_released_) {
        line_released_ = true;
        for (auto& p : pairs_) {
            const LinkId l = w_.link_between(p->blocker(), p->rusher());
            if (l != kNoLink) w_.remove_link(l);
        }
        for (auto& pk : pickups_) {
            const LinkId l = w_.link_between(pk.pair->blocker(), pk.pair->rusher());
            if (l != kNoLink) w_.remove_link(l);
        }
    }
    SkillRatings q;
    q.weight = setup_.qb.weight;
    q.seeks_contact = setup_.qb.seeks_contact; // (#74: the QB's own, on his carries)
    q.elusiveness = 60;
    q.break_tackle = 50;
    q.ball_security = 65;
    qb_carries(q, setup_.qb.card);
    start_carry(qb_, q);
}

// ---------------------------------------------------------------------------------------------
// Runs. The QB opens to the back and meets him at the mesh point; the back aims at his hole,
// reads it at the handoff, and once past the line runs like any carrier.
Input PassPlay::run_qb_ai()
{
    // Step to meet the back on his path.
    const Body& q = w_.body(qb_);
    const Body& rb = w_.body(receivers_[4]);
    const Vec2 mesh = rb.pos + rb.vel * Scalar(0.15);
    return Input::from_stick(steer_to(q.pos, mesh, Scalar(0.6)));
}

Input PassPlay::run_back_ai()
{
    const RunConcept& rcn = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
    const Body& rb = w_.body(receivers_[4]);
    // Straight at the hole from the snap (the QB meets him on the way); outside zone aims wider.
    // Counter: the first 0.25 s is a counter step, a yard away from the play (11 8.6).
    if (scheme_ == RunScheme::Counter && w_.time() < Scalar(0.25))
        return Input::from_stick(steer_to(rb.pos, {back_start_.x, back_start_.y - Scalar(run_side_) * yards(1)}, Scalar(0.3)), kButtonSprint);
    const Vec2 hole{yards(1), yards(rcn.hole_y)};
    return Input::from_stick(steer_to(rb.pos, hole, Scalar(0.5)), kButtonSprint);
}

// The carrier on a run: read the hole from the handoff until he reaches the line (the designed
// gap or one either side, or a bounce or cutback on outside zone - whichever is least crowded),
// staying on his lane unless another is clearly better; get through it, then run like any carrier.
Vec2 PassPlay::run_direction()
{
    const Body& c = w_.body(carrier_);
    const int tick = static_cast<int>(w_.tick());
    // Press point (11 7.2): he runs his track until x = -(1.0 + 0.8 x patience) yards, then commits
    // to one lane. Patience is his tendency (#74; Rob 2026-11-22: 0.5 for everyone until then; 10 plays as before).
    const Scalar patience = unit(setup_.receivers[4].patience);
    const Scalar press_x = gap_scheme_ ? -yards(0.5) : -yards(1 + Scalar(0.8) * patience); // gap runs: he follows the puller to the line
    if (c.pos.x >= press_x) committed_ = true;
    if (!hole_read_ || (!committed_ && tick >= hole_tick_)) {
        const bool first_read = !hole_read_;
        hole_read_ = true;
        hole_tick_ = tick + 6;
        const RunConcept& rcn = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
        const bool wide = scheme_ == RunScheme::OutsideZone;
        Scalar best = -1e9;
        const Scalar current = hole_y_;
        Scalar best_truth = -1e9, chosen_truth = -1e9;
        // Vision: he misjudges each lane's room by his own amount for the whole play (a normal
        // spread of 0.3 m for elite vision, 2.0 m for poor) - so a poor reader runs into crowded
        // gaps. Cutback lanes (5 yards either way) on inside runs are seen in proportion to vision.
        const Scalar vis = unit(setup_.receivers[4].vision);
        if (first_read) {
            const Scalar spread = rating_curve(setup_.receivers[4].vision, Scalar(0.35), Scalar(0.9), Scalar(1.5), Scalar(2.0)); // #184 item 119
            for (Scalar& m : hole_misread_) m = normal() * spread;
        }
        // The key says a lane: sealed / reached or held -> the designed hole; widening (moved 0.75
        // yd play side) -> cut back; penetrated (free in the backfield) -> away from him. A misread
        // sends him to another lane. Lane offsets: 0 designed, 1 = -2.5, 2 = +2.5, 3 = -5, 4 = +5.
        int key_lane = -1;
        if (key_dl_ >= 0) {
            const Scalar ps = rcn.hole_y >= 0 ? Scalar(1) : Scalar(-1);
            const std::size_t k = std::size_t(key_dl_);
            const Body& key = w_.body(dl_[k]);
            const Scalar snap_y[4] = {Scalar(3.9), Scalar(0.8), Scalar(-0.8), Scalar(-3.9)};
            const bool engaged = pairs_[k]->engaged();
            const Scalar bend = ps > 0 ? 1 : 2, bounce = ps > 0 ? 2 : 1;  // lane indices
            if (!engaged && key.pos.x < 0) key_lane = int(bend);              // penetrated: get away from him
            else if ((key.pos.y - snap_y[k]) * ps > yards(0.75)) key_lane = wide ? int(bend) : int(bend); // widening: cut back / up
            else if (wide && (w_.body(pairs_[k]->blocker()).pos.y - key.pos.y) * ps > 0) key_lane = int(bounce); // reached: outside
            else key_lane = 0;                                                 // sealed or held: the hole
            if (!key_seen_right_) key_lane = key_lane == 0 ? key_wrong_lane_ : 0;
        }
        // Gap runs (11 8.5-8.7): the key is the kick-out - kicked: in (the designed hole); logged:
        // out (2.5 yd outside); piled up: bounce (5 yd outside). Power has no kicker: the play-side
        // tackle's base block on the end is the key (the end squeezed inside him: out).
        const Scalar gps = Scalar(run_side_);
        if (gap_scheme_) {
            int key = gap_key_;
            if (scheme_ == RunScheme::Power && emol_ >= 0) {
const Scalar snap_y = emol_ == 0 ? Scalar(3.9) : Scalar(-3.9);
if (w_.body(dl_[std::size_t(emol_)]).pos.y * gps < snap_y * gps - yards(0.75)) key = 1;
            }
            const int out = gps > 0 ? 2 : 1, bounce = gps > 0 ? 4 : 3;
            key_lane = key == 0 ? 0 : key == 1 ? out : bounce;
            if (!key_seen_right_) key_lane = key_lane == 0 ? out : 0;
        }
        int lane = -1;
        for (Scalar dy : {Scalar(0), Scalar(-2.5), Scalar(2.5), Scalar(-5), Scalar(5)}) {
            ++lane;
            if (gap_scheme_ && dy * gps < 0) continue; // gap runs: in or out, no cutback
            if (abs(dy) > 3 && !wide && !gap_scheme_ && vis < Scalar(0.6)) continue; // only outside zone bounces that far, or a back who sees the cutback
            const Scalar y = yards(rcn.hole_y + dy);
            // How much room: the closest defender to the hole at the line (blocked ones count half).
            Scalar room = 1e9;
            auto look = [&](BodyId id, bool line) {
const Body& d = w_.body(id);
if (d.is_down()) return;
Scalar dist = length(d.pos - Vec2{yards(1), y});
bool blocked = false;
if (line) {
    for (BodyId o : ol_) blocked = blocked || w_.link_between(o, id) != kNoLink;
}
if (blocked) dist *= 2;
room = min(room, dist);
            };
            for (BodyId d : defenders_) look(d, false);
            if (setup_.full_line) {
for (BodyId d : dl_) look(d, true);
            }
            // The designed hole gets the benefit of the doubt, the lane he's on is kept unless
            // another is clearly better, and a lane far across costs time to get to.
            Scalar score = room + hole_misread_[std::size_t(lane)];
            Scalar truth = room;
            if (lane == key_lane) score += Scalar(1.5); // what his key told him
            if (dy != 0) score -= Scalar(1.0);
            // Bounce (#74): a lane outside the hole (toward the sideline he's running to) is worth kBounce
            // x (the lean - 1) m more to him - +0.8 m at 20, -0.8 at 1; his vision and speed decide if it works.
            {
const Scalar side = gap_scheme_ ? gps : (rcn.hole_y >= 0 ? Scalar(1) : Scalar(-1));
if (dy * side > 0) score += kBounce * (tendency_lean(setup_.receivers[4].bounce) - 1);
            }
            if (abs(dy) > 3 && !wide && !gap_scheme_) score -= Scalar(3) * (1 - vis); // the inside cutback: seen by backs with vision
            if (!first_read && abs(y - current) < Scalar(0.1)) score += Scalar(0.8);
            score -= Scalar(0.15) * abs(y - c.pos.y);
            truth += score - room - hole_misread_[std::size_t(lane)]; // the same lane without his misread
            if (score > best) {
best = score;
hole_y_ = y;
chosen_truth = truth;
            }
            best_truth = max(best_truth, truth);
        }
        misread_ = chosen_truth < best_truth - Scalar(0.3); // his vision put him in a worse lane than the roomiest
        {
            const Scalar side = gap_scheme_ ? gps : (rcn.hole_y >= 0 ? Scalar(1) : Scalar(-1));
            report_.bounced = (hole_y_ - yards(rcn.hole_y)) * side > yards(1); // outside the designed hole (#74 style stat)
        }
    }
    Vec2 dir;
    Scalar throttle = 1;
    if (c.pos.x < yards(1.5)) {
        const Vec2 to = Vec2{yards(2), hole_y_} - c.pos;
        dir = normalized_or(to + Vec2{Scalar(0.6), 0}, {1, 0});
        // Patient on his track: (0.70 + 0.30 x (1 - patience)) of full speed until the press point.
        if (!committed_) throttle = Scalar(0.7) + Scalar(0.3) * (1 - patience);
        // Gap runs: he follows his lead puller (11 8.5), staying a yard and a half behind him until
        // the puller has met his man (a kick or trap) or turned up into the hole (a wrap).
        if (gap_scheme_ && puller_count_ > 0) {
            const Puller& lead = pullers_[0];
            const Body& pb = w_.body(ol_[std::size_t(lead.ol)]);
            const bool there = lead.kind == PullKind::Wrap ? lead.up : lead.contested;
            if (!there && c.pos.x > pb.pos.x - yards(1.5)) throttle = min(throttle, lead.kind == PullKind::Wrap ? Scalar(0.75) : Scalar(0.5)); // T
        }
    } else {
        std::vector<BodyId> defs(defenders_.begin(), defenders_.end());
        if (setup_.full_line) defs.insert(defs.end(), dl_.begin(), dl_.end());
        dir = open_field_run(w_, carrier_, defs, contact_.get(), &field_misread_);
    }
    // Find the crease: curve around anyone (blockers included) standing in the path just ahead.
    const Vec2 base = dir;
    for (const Body& o : w_.bodies()) {
        if (o.id == carrier_ || o.is_down()) continue;
        const Vec2 rel = o.pos - c.pos;
        const Scalar ahead = dot(rel, base);
        if (ahead <= 0 || ahead > Scalar(2.0)) continue;
        const Scalar lateral = cross(base, rel);
        if (abs(lateral) > Scalar(1.0)) continue;
        const Scalar side = lateral >= 0 ? Scalar(-1) : Scalar(1);
        dir += perp(base) * (side * (Scalar(1.0) - abs(lateral)) * Scalar(0.8));
    }
    return normalized_or(dir, base) * throttle;
}

// Live-ball fouls (rulebook 21), checked every tick of a game play:
//  - run holding: a run blocker whose man just beat him grabs him (chance run_holding x his
//    proneness); the defender is held another 0.3 s;
//  - holding / illegal contact downfield: once a receiver is past 5 yd while the QB is still in the
//    pocket and the ball not out, the defender who was on him (within 1 m) and gets beaten (more than
//    1.8 m off him) grabs him with chance coverage_holding x proneness; the receiver loses speed.
void PassPlay::check_fouls()
{
    const FoulRates& fr = setup_.foul_rates;
    const int tick = static_cast<int>(w_.tick());
    if (is_run() && setup_.full_line && !line_released_) {
        for (std::size_t k = 0; k < pairs_.size() && k < 4; ++k) {
            RushPair& p = *pairs_[k];
            if (run_hold_checked_[k] || p.inactive() || !p.run_beaten()) continue;
            run_hold_checked_[k] = true;
            if (!p.engaged()) continue;
            const LinemanRatings& br = pair_blocker(k);
            if (rng01() < fr.run_holding * foul_proneness(br.penalties)) {
flag_offense(Foul::OffensiveHolding, pair_ol_[k] == 5 ? 5 + std::max(0, te_) : pair_ol_[k]);
report_.holding = true;
p.decide_run(tick + 18);
            }
        }
    }
    if (is_run() || phase_ != PlayPhase::Dropback || report_.escaped || carrier_ == qb_) return;
    for (int i = 0; i < 5; ++i) {
        const std::size_t u = std::size_t(i);
        if (cov_checked_[u]) continue;
        const Body& r = w_.body(receivers_[u]);
        if (r.pos.x < yards(5)) continue;
        if (cov_close_[u] < 0) {
            for (int k = 0; k < 7; ++k) {
if (length(w_.body(defenders_[std::size_t(k)]).pos - r.pos) < Scalar(1.0)) {
    cov_close_[u] = k;
    break;
}
            }
            continue;
        }
        const std::size_t k = std::size_t(cov_close_[u]);
        if (length(w_.body(defenders_[k]).pos - r.pos) < Scalar(1.8)) continue;
        cov_checked_[u] = true;
        if (rng01() < fr.coverage_holding * foul_proneness(setup_.defenders[k].penalties)) {
            flag_defense(rng01() < fr.illegal_contact_share ? Foul::IllegalContact : Foul::DefensiveHolding, static_cast<int>(k));
            w_.apply_impulse(receivers_[u], -r.vel * (Scalar(0.35) * r.params.mass), false);
        }
    }
}

const char* to_string(SnapRole r)
{
    static const char* const names[kSnapRoleCount] = {"QB", "HB", "third-down back", "goal-line back", "fullback", "boundary WR", "slot WR",
                                      "tight end", "LT", "LG", "C", "RG", "RT", "nose", "tackle", "left end", "right end",
                                      "edge", "stand-up OLB", "Mike", "Sam", "Will", "outside corner", "nickel",
                                      "single-high safety", "two-high safety", "box safety", "dime", "big nickel", "flex TE",
                                      "kickoff coverage", "kick return blocker", "gunner", "punt coverage",
                                      "personal protector", "vise", "punt return blocker", "kick returner",
                                      "punt returner"};
    const int i = static_cast<int>(r);
    return i >= 0 && i < kSnapRoleCount ? names[i] : "?";
}

const char* to_string(DefPackage p)
{
    static const char* const names[kDefPackageCount] = {"auto", "base", "nickel", "dime", "big nickel"};
    const int i = static_cast<int>(p);
    return i >= 0 && i < kDefPackageCount ? names[i] : "?";
}

// Snaps per role (Rob 2026-11-20; proposal #26): the role each player lines up in at the snap.
void PassPlay::tag_roles()
{
    auto& R = report_.roles;
    R[0] = SnapRole::QB;
    for (int i = 0; i < 5; ++i) {
        SnapRole r = (i == 0 || i == 3) ? SnapRole::Boundary : SnapRole::Slot;
        if (i == 4) {
            r = SnapRole::HB;
            if (setup_.down >= 3 && setup_.to_go >= 7) r = SnapRole::ThirdDownBack;
            if (setup_.yards_to_goal <= 3) r = SnapRole::GoalLineBack;
        }
        if (i == fb_) r = SnapRole::Fullback;
        if (i == te_ || i == te2_ || i == wing_) r = SnapRole::TightEnd;
        if (i == flex_) r = SnapRole::FlexTE;
        R[std::size_t(1 + i)] = r;
    }
    const SnapRole line[5] = {SnapRole::LT, SnapRole::LG, SnapRole::C, SnapRole::RG, SnapRole::RT};
    for (int i = 0; i < 5; ++i) R[std::size_t(6 + i)] = line[i];
    for (int k = 0; k < 4; ++k) {
        const Scalar y = setup_.full_line ? dl_start_y_[std::size_t(k)] : kEvenY[k];
        const Scalar ay = abs(y);
        SnapRole r = ay < Scalar(0.7) ? SnapRole::Nose : ay <= Scalar(2.6) ? SnapRole::Tackle : (y > 0 ? SnapRole::LeftEnd : SnapRole::RightEnd);
        if (ay >= Scalar(4.6)) r = setup_.front == Front::Odd ? SnapRole::StandUpOLB : SnapRole::Edge;
        R[std::size_t(11 + k)] = r;
    }
    const bool strong_left = !(te_ >= 0 && setup_.te_side < 0);
    for (int k = 0; k < 7; ++k) {
        SnapRole r = SnapRole::Box;
        const Job j = roles_[std::size_t(k)].job;
        if (k < 2) r = SnapRole::Outside;
        else if (k < 4 && lb_[std::size_t(k)]) r = ((k == 2) == strong_left) ? SnapRole::Sam : SnapRole::Will;
        else if (k == nickel_slot_) r = big_nickel_ ? SnapRole::BigNickel : SnapRole::Nickel;
        else if (k == 3) r = SnapRole::Dime; // the sixth defensive back
        else if (k == 4) r = SnapRole::Mike;
        else if (j == Job::FreeSafety || j == Job::PostSafety) r = SnapRole::SingleHigh;
        else if (j == Job::DeepHalf || j == Job::QuarterSafety || j == Job::PalmsSafety || j == Job::BracketOver || j == Job::DeepThird) r = SnapRole::TwoHigh;
        R[std::size_t(15 + k)] = r;
    }
}

// Energy (Rob 2026-11-20): each player's distance, distance at a sprint, time in a block or grip,
// engagements and falls this tick.
void PassPlay::track_effort()
{
    std::array<bool, 32> linked{};
    for (const Link& l : w_.links()) {
        if (l.a < 32) linked[l.a] = true;
        if (l.b < 32) linked[l.b] = true;
    }
    std::array<int, 32> fell{};
    for (const Event& e : w_.events())
        if (e.type == EventType::Fell && e.body < 32) ++fell[e.body];
    auto add = [&](int slot, BodyId id) {
        BodyEffort& ef = report_.effort[std::size_t(slot)];
        const Body& b = w_.body(id);
        const Scalar v = length(b.vel);
        ef.metres += v * w_.dt();
        if (v > 6) ef.fast_metres += v * w_.dt();
        if (linked[id]) ef.engaged += w_.dt();
        if (linked[id] && !linked_prev_[std::size_t(slot)]) ++ef.engagements;
        linked_prev_[std::size_t(slot)] = linked[id];
        ef.falls += fell[id];
        // #93: a jolt - his velocity changed by more than his own legs can do this step. One hit runs from the first
        // tick over kEffortHit to the first tick back under it; its peak is what counts.
        const std::size_t si = std::size_t(slot);
        if (static_cast<int>(w_.tick()) <= w_.step_ticks()) vel_prev_[si] = b.vel; // (the first step: motion isn't a hit)
        const Scalar dv = max(Scalar(0), length(b.vel - vel_prev_[si]) - kEffortLegs * Scalar(w_.step_ticks()));
        vel_prev_[si] = b.vel;
        if (dv > kEffortHit) jolt_run_[si] = max(jolt_run_[si], dv);
        else if (jolt_run_[si] > 0) {
            ++ef.hits;
            ef.jolt = max(ef.jolt, jolt_run_[si]);
            ef.impact += (jolt_run_[si] / kEffortJoltRef) * (jolt_run_[si] / kEffortJoltRef);
            jolt_run_[si] = 0;
        }
    };
    add(0, qb_);
    for (int i = 0; i < 5; ++i) add(1 + i, receivers_[std::size_t(i)]);
    if (setup_.full_line) {
        for (int i = 0; i < 5; ++i) add(6 + i, ol_[std::size_t(i)]);
        for (int i = 0; i < 4; ++i) add(11 + i, dl_[std::size_t(i)]);
    }
    for (int i = 0; i < 7; ++i) add(15 + i, defenders_[std::size_t(i)]);
}

void PassPlay::after_step()
{
    track_effort();
    // One entry a tick (fast mode: the ticks a step covers, in a straight line from the last), so
    // what players see "n ticks ago" means the same in both modes.
    const int st = w_.step_ticks();
    for (int k = 1; k <= st; ++k) {
        for (const Body& b : w_.bodies()) {
            const Vec2 last = seen(b.id, 0);
            trail_[b.id][static_cast<std::size_t>(trail_pos_)] = k == st ? b.pos : last + (b.pos - last) * (Scalar(1) / static_cast<Scalar>(st - k + 1));
        }
        eye_trail_[static_cast<std::size_t>(trail_pos_)] = eye_spot_;
        trail_pos_ = (trail_pos_ + 1) % 32;
    }

    if (phase_ == PlayPhase::Dropback) {
        ball_.pos = {w_.body(qb_).pos, Scalar(1.2)};
        // The gun snap in flight: from the centre's hands to the QB's.
        if (!is_run() && !setup_.classic_qb && w_.time() < snap_time()) {
            const Scalar f = w_.time() / snap_time();
            const Vec2 c{Scalar(-0.4), 0};
            ball_.pos = {c + (w_.body(qb_).pos - c) * f, Scalar(0.4) + Scalar(0.8) * f};
        }
        // Past the line of scrimmage without throwing: he's running with it now.
        if (!is_run() && release_ticks_ == 0 && w_.body(qb_).pos.x > yards(0.5)) {
            scramble();
            return;
        }
        if (setup_.full_line && !is_run()) check_rush();
        if (setup_.full_line && !is_run() && !over()) sample_pocket();
        if (!over() && w_.time() >= setup_.pass_clock) end(PassOutcome::Sack);
        return;
    }
    if (phase_ != PlayPhase::AfterCatch) return;

    const Body& c = w_.body(carrier_);
    ball_.pos = {c.pos, Scalar(1.1)};
    if (!c.is_down()) carrier_vel_ = c.vel;
    // The ball breaking the plane (Rob 2026-11-19): carried 0.3 m ahead of his hips while he's going
    // forward. (T: his hips had to cross - and a fall that carried the ball over was spotted on the
    // goal line with no score: runs from the 1 scored 20%.)
    if (c.pos.x + (c.vel.x > Scalar(0.5) ? kBallAhead : Scalar(0)) >= yards(setup_.yards_to_goal)) {
        report_.touchdown = true;
        end(PassOutcome::Complete);
        return;
    }
    // Player capsules Part 3 (review 2, S5): out when a part of him touches the ground out of bounds - his feet upright, any
    // part of him lying flat (not his shadow passing the line in the air). Down in bounds first, he stays in.
    const Scalar landed_y = c.lying() ? max(abs(c.shadow_a().y), abs(c.shadow_b().y)) + c.shadow_radius() : abs(c.pos.y);
    if (landed_y > kSideline) {
        report_.out_of_bounds = true;
        end(PassOutcome::Complete);
        return;
    }
    // The slide (Rob 2026-11-22: scrambles at the league average): an AI QB on a scramble, a yard past
    // the line, gives himself up when a defender closes within kSlideNear - down where he is, no hit.
    // Seeks contact (#74): he slides with the defender kSlideNear x (1 - 0.66 x 2 (t - 0.5)) away - 5 yd
    // for the QB who avoids every hit, 1 yd for the one who takes them.
    if (report_.scramble && carrier_ == qb_ && !human_now_ && c.pos.x > yards(1)) {
        const Scalar slide_near = kSlideNear * (1 - Scalar(0.33) * 2 * (unit(setup_.qb.seeks_contact) - Scalar(0.5))); // (0.66 until evening the ends: 5 / 1 yd made the ends 1 point apart)
        for (BodyId d : defenders_) {
            const Body& b = w_.body(d);
            if (!b.is_down() && length(b.pos - c.pos) < yards(slide_near)) {
report_.slid = true;
w_.slide_down(qb_); // player capsules Part 2: feet first along his run (down where it started)
end(PassOutcome::Complete);
return;
            }
        }
    }
    // Stepping out (#74 seeks contact, below 10): an AI carrier within 2 yd of the sideline with a defender
    // closing within 2.5 yd goes out of bounds rather than take the hit - every 0.1 s, chance 0.6 x (0.5 -
    // t) (0.3 at 0). From 10 up he fights for the yards, as before.
    if (carrier_seek_ < 50 && !human_now_ && abs(c.pos.y) > kSideline - yards(2) && !c.is_down() && w_.tick() % 6 == 0) {
        bool near = false;
        for (BodyId d : defenders_) near = near || (!w_.body(d).is_down() && length(w_.body(d).pos - c.pos) < yards(2.5));
        if (near && rng01() < Scalar(0.6) * (Scalar(0.5) - unit(carrier_seek_))) {
            report_.out_of_bounds = true;
            report_.stepped_out = true;
            end(PassOutcome::Complete);
            return;
        }
    }
    if (report_.run && report_.contact_yards < 0 && contact_ && contact_->stats().attempts > 0)
        report_.contact_yards = c.pos.x / kMetresPerYard;
    if (contact_ && contact_->over()) {
        report_.fumbled = contact_->stats().fumbled;
        report_.defense_recovered = contact_->stats().defense_recovered;
        // Forward progress is the ball, not his hips: the fall forward (contact.cpp finish_fall:
        // the collision's momentum, his balance, the grips, reaching for the line).
        if (!report_.fumbled) fall_x_ = contact_->stats().fall;
        if (!report_.fumbled && c.spot().x + fall_x_ >= yards(setup_.yards_to_goal)) report_.touchdown = true; // down across the plane
        end(PassOutcome::Complete); // tackled (or fumbled)
        return;
    }
    if (w_.time() > 15) end(PassOutcome::Complete);
}

// ---------------------------------------------------------------------------------------------
// Play events and the play's description (#110 layers A and B). Called once a step, after it: compares the play
// with what it saw last step and records each new moment from the report's own fields, so the events and the
// report always agree. The description fields are kept in fast mode too; the events only in full mode.
void PassPlay::add_event(PlayEventKind k, BodyId actor, BodyId other, Vec2 at, int value, int side)
{
    if (w_.step_ticks() > 1) return; // fast mode: nobody watches
    events_.push_back({static_cast<std::int32_t>(w_.tick()), k, static_cast<std::int8_t>(side), actor, other, at, static_cast<std::int16_t>(value)});
}

void PassPlay::log_events()
{
    // A defender slot 0-6 or a rusher 7-10 (interceptions, breakups, tackles) to his body.
    auto slot_body = [&](int who) -> BodyId {
        if (who >= 0 && who < 7) return defenders_[std::size_t(who)];
        if (who >= 7 && who < 11) return dl_[std::size_t(who - 7)];
        return kNoBody;
    };
    // pressure_by / sacked_by: 0-3 a down lineman, 4-10 a defender.
    auto rush_body = [&](int who) -> BodyId {
        if (who >= 0 && who < 4) return dl_[std::size_t(who)];
        if (who >= 4 && who < 11) return defenders_[std::size_t(who - 4)];
        return kNoBody;
    };
    const Vec2 qbp = w_.body(qb_).pos;
    if (!seen_.snap) {
        seen_.snap = true;
        add_event(PlayEventKind::Snap, qb_, kNoBody, {0, 0});
    }
    const Scalar fake_t = is_run() ? Scalar(0) : pass_concept().fake;
    if (!seen_.fake && fake_t > 0 && w_.time() >= fake_t * Scalar(0.5)) { // the middle of the fake
        seen_.fake = true;
        add_event(PlayEventKind::PlayFake, qb_, receivers_[4], qbp);
    }
    if (!seen_.pressure && report_.pressured) {
        seen_.pressure = true;
        const BodyId r = rush_body(report_.pressure_by);
        add_event(PlayEventKind::Pressure, r, qb_, r != kNoBody ? w_.body(r).pos : qbp);
    }
    if (!seen_.unblocked && report_.unblocked) {
        seen_.unblocked = true;
        add_event(PlayEventKind::Unblocked, kNoBody, qb_, qbp);
    }
    if (!seen_.off_flag && report_.off_foul != Foul::None) {
        seen_.off_flag = true;
        add_event(PlayEventKind::Flag, kNoBody, kNoBody, {ball_.pos.x, ball_.pos.y}, static_cast<int>(report_.off_foul), 0);
    }
    if (!seen_.def_flag && report_.def_foul != Foul::None) {
        seen_.def_flag = true;
        add_event(PlayEventKind::Flag, kNoBody, kNoBody, {ball_.pos.x, ball_.pos.y}, static_cast<int>(report_.def_foul), 1);
    }
    // Someone has it: a catch, a handoff, the QB's keep or his scramble.
    if (!seen_.carry && carrier_ != kNoBody) {
        seen_.carry = true;
        const Vec2 at = w_.body(carrier_).pos;
        if (throw_tick_ >= 0 && carrier_ != qb_) {
            report_.catch_y = at.y;
            add_event(PlayEventKind::Catch, carrier_, slot_body(report_.covered_by), at, report_.contested ? 1 : 0);
        } else if (report_.scramble) {
            add_event(PlayEventKind::Scramble, qb_, kNoBody, at);
        } else if (carrier_ == qb_) {
            add_event(PlayEventKind::Keep, qb_, kNoBody, at);
        } else {
            add_event(PlayEventKind::Handoff, qb_, carrier_, at);
        }
    }
    if (carrier_ != kNoBody && seen_.carry) {
        const Body& c = w_.body(carrier_);
        if (contact_) seen_.contact.step(*contact_, w_, w_.step_ticks() > 1 ? nullptr : &events_);
        // Where a run or scramble crossed the line of scrimmage (designed runs start behind it).
        if (!seen_.crossed && report_.run && c.pos.x + fall_x_ >= 0) {
            seen_.crossed = true;
            report_.crossed = true;
            report_.cross_y = c.pos.y;
        }
        const Scalar ahead = c.pos.x + fall_x_;
        if (!seen_.first_down && setup_.to_go > 0 && (ahead >= yards(Scalar(setup_.to_go)) || report_.touchdown)) {
            seen_.first_down = true;
            report_.first_down_at = yards(Scalar(setup_.to_go));
            add_event(PlayEventKind::FirstDown, carrier_, kNoBody, c.pos);
        }
        // yards_to_goal is from the line of scrimmage to the goal: midfield is 50 short of the goal, the red zone 20.
        if (!seen_.midfield && setup_.yards_to_goal > 50 && ahead >= yards(setup_.yards_to_goal - 50)) {
            seen_.midfield = true;
            add_event(PlayEventKind::Midfield, carrier_, kNoBody, c.pos);
        }
        if (!seen_.red_zone && setup_.yards_to_goal > 20 && ahead >= yards(setup_.yards_to_goal - 20)) {
            seen_.red_zone = true;
            add_event(PlayEventKind::RedZone, carrier_, kNoBody, c.pos);
        }
    }
    if (phase_ != PlayPhase::Over || seen_.over) return;
    seen_.over = true;
    // The ending, from what end() recorded.
    const BodyId target = report_.target >= 0 && report_.target < 5 && !report_.run ? receivers_[std::size_t(report_.target)] : kNoBody;
    const Vec2 ball_at{ball_.pos.x, ball_.pos.y};
    switch (report_.outcome) {
    case PassOutcome::Sack:
        add_event(PlayEventKind::Sack, rush_body(report_.sacked_by), qb_, qbp);
        if (report_.fumbled) {
            add_event(PlayEventKind::Fumble, slot_body(report_.ff_by), qb_, qbp);
            add_event(PlayEventKind::Recovery, kNoBody, kNoBody, qbp, report_.defense_recovered ? 1 : 0);
        }
        break;
    case PassOutcome::Interception:
        report_.catch_y = ball_target_.y;
        add_event(PlayEventKind::Interception, slot_body(report_.intercepted_by), target, {ball_target_.x, ball_target_.y});
        break;
    case PassOutcome::Incomplete: {
        const Vec2 at{ball_target_.x, ball_target_.y};
        if (report_.tipped) add_event(PlayEventKind::Tipped, slot_body(report_.pbu_by), target, ball_at);
        else if (report_.dropped) add_event(PlayEventKind::Drop, target, kNoBody, at);
        else if (report_.broken_up) add_event(PlayEventKind::BreakUp, slot_body(report_.pbu_by), target, at);
        else add_event(PlayEventKind::Incomplete, target, kNoBody, at);
        break;
    }
    case PassOutcome::Complete:
    case PassOutcome::Run: {
        const Vec2 at = carrier_ != kNoBody ? w_.body(carrier_).pos : ball_at;
        if (report_.fumbled) {
            add_event(PlayEventKind::Fumble, slot_body(report_.ff_by), carrier_, at);
            add_event(PlayEventKind::Recovery, kNoBody, kNoBody, at, report_.defense_recovered ? 1 : 0);
        } else if (report_.touchdown) {
            add_event(PlayEventKind::Touchdown, carrier_, kNoBody, at);
        } else if (report_.slid) {
            add_event(PlayEventKind::Slide, carrier_, kNoBody, at);
        } else if (report_.out_of_bounds) {
            add_event(PlayEventKind::OutOfBounds, carrier_, kNoBody, at);
        } else {
            add_event(PlayEventKind::Tackle, slot_body(report_.tackle_by), slot_body(report_.assist_by), at);
        }
        break;
    }
    default: break;
    }
    report_.moves = seen_.contact.move_kind;
    report_.moves_won = seen_.contact.move_won;
    add_event(PlayEventKind::PlayOver, kNoBody, kNoBody, ball_at, static_cast<int>(std::clamp(std::lround(report_.yards * 10), -32000L, 32000L)));
}

std::unique_ptr<PassPlay> PassPlay::clone() const
{
    auto c = std::make_unique<PassPlay>(*this);
    for (auto& p : c->pairs_)
        if (p) p->rebind(c->w_);
    for (auto& p : c->seal_pair_)
        if (p) p->rebind(c->w_);
    for (auto& p : c->pickups_)
        if (p.pair) p.pair->rebind(c->w_);
    if (c->contact_) c->contact_->rebind(c->w_);
    return c;
}

void PassPlay::end(PassOutcome o)
{
    // (#14 A1) the eligibles who ran a route: a pass, not kept in to block
    if (!is_run())
        for (int i = 0; i < 5; ++i)
            if (!blocking(i)) report_.route_mask = std::uint8_t(report_.route_mask | (1u << i));
    if (o == PassOutcome::Complete && report_.run) o = PassOutcome::Run;
    report_.outcome = o;
    report_.end_time = w_.time();
    if (o == PassOutcome::Run && report_.contact_yards < 0) report_.contact_yards = min(w_.body(carrier_).spot().x / kMetresPerYard, setup_.yards_to_goal);
    if (o == PassOutcome::Complete || o == PassOutcome::Run) report_.yards = min((w_.body(carrier_).spot().x + fall_x_) / kMetresPerYard, setup_.yards_to_goal);
    // He crossed the line to gain but gave the ground back on his own (not driven back: forward progress keeps that):
    // the spot is short, so no first down - the event called as he crossed comes back out (2026-12-02).
    if ((o == PassOutcome::Complete || o == PassOutcome::Run) && seen_.first_down && !report_.touchdown && !report_.fumbled &&
        report_.yards < Scalar(setup_.to_go) - Scalar(1e-4)) {
        seen_.first_down = false;
        report_.first_down_at = -1;
        events_.erase(std::remove_if(events_.begin(), events_.end(), [](const PlayEvent& e) { return e.kind == PlayEventKind::FirstDown; }), events_.end());
    }
    if (contact_) {
        report_.tackling = contact_->stats();
        // Who missed, who forced it (#74 style stats): body ids to defender slots.
        auto slot_of = [&](BodyId id) { const auto it = std::find(defenders_.begin(), defenders_.end(), id); return it == defenders_.end() ? -1 : int(it - defenders_.begin()); };
        for (int m = 0; m < std::min(8, report_.tackling.misses); ++m) {
            const int k = slot_of(report_.tackling.missed_by[std::size_t(m)]);
            if (k >= 0 && k < 7) ++report_.def_missed[std::size_t(k)];
        }
        if (report_.tackling.fumble_by != kNoBody) report_.ff_by = slot_of(report_.tackling.fumble_by);
        // The tackle and the assist (per-player stats): a defender's slot, or 7-10 a rusher.
        auto who = [&](BodyId id) {
            if (id == kNoBody) return -1;
            if (const int k = slot_of(id); k >= 0) return k;
            const auto it = std::find(dl_.begin(), dl_.end(), id);
            return it == dl_.end() ? -1 : 7 + int(it - dl_.begin());
        };
        if (!report_.touchdown && o != PassOutcome::Sack) {
            report_.tackle_by = who(report_.tackling.tackle_by);
            report_.assist_by = who(report_.tackling.assist_by);
        }
    }
    if (o == PassOutcome::Run && !report_.scramble) log_stuff();
    if (o == PassOutcome::Sack) report_.yards = w_.body(qb_).spot().x / kMetresPerYard;
    report_.scramble_sacked = o == PassOutcome::Sack && scramble_;
    if (o != PassOutcome::Complete && o != PassOutcome::Run) ball_.state = BallState::Dead;
    if (setup_.full_line && !is_run()) {
        // Who blocked (13 4.5: the five-man share): the line, the back if he blocked, anyone kept
        // in who picked someone up.
        int n = 5 + (back_blocking_ ? 1 : 0);
        for (int sp : stay_pick_) n += sp >= 0 ? 1 : 0;
        report_.blockers = n;
    }
    phase_ = PlayPhase::Over;
}

// Distance from the QB to the closest rusher who isn't locked up with a blocker.
Scalar PassPlay::nearest_rusher() const
{
    Scalar best = 1e9;
    if (!setup_.full_line) return best;
    for (BodyId id : rush_bodies()) {
        const Body& r = w_.body(id);
        if (!r.is_down()) best = min(best, length(r.pos - w_.body(qb_).pos));
    }
    return best;
}

Scalar PassPlay::heat() const
{
    if (!setup_.full_line) return 0;
    const Body& q = w_.body(qb_);
    Scalar cool = 1;
    for (BodyId id : rush_bodies()) {
        const Body& r = w_.body(id);
        if (r.is_down()) continue;
        Scalar h = clamp((kHeatFar - length(r.pos - q.pos)) / (kHeatFar - kHeatFull), Scalar(0), Scalar(1));
        if (h <= 0) continue;
        if (held_by_blocker(id)) h *= kHeatEngaged;
        if (r.pos.x <= q.pos.x) h *= kHeatSide;
        cool *= 1 - h;
    }
    return 1 - cool;
}

Scalar PassPlay::felt_heat() const
{
    // #184 item 77: x0.6 / 1.0 / 1.6 / 2.1 at 99 / 75 / 50 / 30 pocket presence, continuous, with a swing this play.
    (void)kHeatPocket;
    const Scalar k = rating_curve(setup_.qb.pocket, Scalar(0.6), Scalar(1.0), Scalar(1.6), Scalar(2.1)) * (1 + heat_swing_);
    return min(Scalar(1), heat() * k);
}

bool PassPlay::heat_panic() const
{
    (void)kHeatPanicK; // #184 item 77: no progressions term (pocket presence owns it, in felt heat)
    return setup_.full_line && felt_heat() >= kHeatPanic;
}

Scalar PassPlay::nearest_free_rusher() const
{
    Scalar best = 1e9;
    if (!setup_.full_line) return best;
    for (BodyId id : rush_bodies()) {
        const Body& r = w_.body(id);
        if (r.is_down() || held_by_blocker(id)) continue;
        best = min(best, length(r.pos - w_.body(qb_).pos));
    }
    return best;
}

// Logging the pocket: each down lineman's depth at 1.5 s and 2.5 s (the first step at or past each).
void PassPlay::sample_pocket()
{
    const Scalar t = w_.time(), dt = static_cast<Scalar>(w_.step_ticks()) / kTicksPerSecond;
    for (int at = 0; at < 2; ++at) {
        const Scalar mark = at == 0 ? Scalar(1.5) : Scalar(2.5);
        if (t < mark - Scalar(1e-4) || t - dt >= mark - Scalar(1e-4)) continue;
        for (int k = 0; k < 4 && k < static_cast<int>(dl_.size()); ++k) {
            const BodyId id = dl_[std::size_t(k)];
            const Scalar depth = -w_.body(id).pos.x / yards(1);
            if (at == 0) {
report_.rush_depth_15[std::size_t(k)] = depth;
            } else {
report_.rush_depth_25[std::size_t(k)] = depth;
report_.rush_held_25[std::size_t(k)] = held_by_blocker(id);
// (#14 A1) who held him: read only, the play doesn't change
for (int b = 0; b < 5; ++b)
    if (w_.link_between(ol_[std::size_t(b)], id) != kNoLink) report_.rush_blocker_25[std::size_t(k)] = std::int8_t(b);
for (int b = 0; b < 5 && report_.rush_blocker_25[std::size_t(k)] < 0; ++b)
    if (b < static_cast<int>(receivers_.size()) && w_.link_between(receivers_[std::size_t(b)], id) != kNoLink)
        report_.rush_blocker_25[std::size_t(k)] = std::int8_t(5 + b);
            }
        }
    }
}

// The rush while the QB holds the ball: pressure, and the sack when a rusher gets home.
void PassPlay::check_rush()
{
    const Body& q = w_.body(qb_);
    std::vector<BodyId> rushers = rush_bodies();
    // The user's defender, taken over, is a rusher wherever he goes (rulebook 38).
    if (user_live_ && setup_.full_line && std::find(rushers.begin(), rushers.end(), user_def_) == rushers.end()) rushers.push_back(user_def_);
    for (BodyId d : rushers) {
        const Body& r = w_.body(d);
        if (r.is_down()) continue;
        const Scalar dist = length(r.pos - q.pos);
        // (Pass timing rework: not once he has taken off to scramble - a tackle he runs past isn't pass-rush
        // pressure; that was 39% of the tackles' pressures.)
        if (dist < yards(2) && !report_.pressured && !scramble_) {
            report_.pressured = true;
            report_.pressure_time = w_.time();
            report_.pressure_source = PressureSource::LineWin;
            report_.pressure_engaged = held_by_blocker(d);
            report_.pressure_qb_depth = -q.pos.x / yards(1);
            report_.pressure_rusher_depth = -r.pos.x / yards(1);
            report_.pressure_running = scramble_ || escape_;
            for (int k = 0; k < 4; ++k)
if (dl_[std::size_t(k)] == d) report_.pressure_by = k;
            for (int i = 0; i < 7; ++i)
if (defenders_[std::size_t(i)] == d) report_.pressure_by = 4 + i;
            for (int i = 0; i < 7; ++i) {
if (defenders_[std::size_t(i)] != d) continue;
report_.pressure_source = picked_up_by(i) >= 0 ? PressureSource::BlitzBeatPickup : PressureSource::UnblockedBlitz;
            }
        }
        const bool engaged = held_by_blocker(d);
        if (!engaged && dist < 2 * kContactRadius + Scalar(0.6)) { // arms out: he's got him (one contact size for everyone: player capsules S1)
            if (slips_sack(d)) continue; // he slips it (12 7.3)
            sack_by(d);
            return;
        }
    }
}

// The sack: credit, the QB down, the strip-sack roll.
void PassPlay::sack_by(BodyId d)
{
    for (int k = 0; k < 4; ++k)
        if (dl_[std::size_t(k)] == d) report_.sacked_by = k;
    for (int i = 0; i < 7; ++i)
        if (defenders_[std::size_t(i)] == d) report_.sacked_by = 4 + i;
    for (const Pickup& pk : pickups_)
        if (pk.pair->rusher() == d) report_.sack_pickup = (pk.pair->shed_time() >= 0 ? 2 : 1) + (pk.back ? 2 : 0);
    w_.knock_down(qb_);
    // The strip-sack (Rob 2026-11-22, evening the ends): kSackFumble x (0.6 + 0.8 x how long he held it,
    // 2 s to 4 s after the snap) - the QB who holds it pays; half the loose balls go to the defence.
    {
        const Scalar held = clamp((w_.time() - 2) / 2, Scalar(0), Scalar(1));
        // #184 item 118: against his ball security (the fumble curve).
        if (rng01() < kSackFumble * (Scalar(0.6) + Scalar(0.8) * held) * fumble_curve(setup_.qb.card.get(Rating::BallSecurity, 75))) {
            report_.fumbled = true;
            report_.defense_recovered = rng01() < Scalar(0.5);
            if (report_.sacked_by >= 4) report_.ff_by = report_.sacked_by - 4;
        }
    }
    end(PassOutcome::Sack);
}

// The line: four blocker/rusher pairs, the center helping inside; at the throw everyone lets go
// and the rushers chase the ball.
// Under centre (QB realism step 2): the rushers and the line play to the launch point - his set spot -
// while he's still dropping to it, not to where he is (T: aimed at him 1-5 yd deep, the ends turned
// inside at once and 22-31% of the non-play-action drops were sacks, 7% from the gun).
Vec2 PassPlay::launch_point() const
{
    const Vec2 q = w_.body(qb_).pos;
    if (!uc_ || phase_ != PlayPhase::Dropback || boot_y_ != 0) return q;
    const Scalar set = -yards(drop_depth(pass_concept().drop));
    return q.x > set ? Vec2{set, q.y} : q;
}

void PassPlay::line_inputs(std::vector<BodyInput>& frame)
{
    // On a run the line blocks for the back the whole play: each blocker stays between his man
    // and the ball, and a defender who's still engaged fights the block (his pursuit input from
    // the contact system is overridden while hands are on).
    const Vec2 qb = is_run() ? w_.body(receivers_[4]).pos : launch_point();
    if (is_run()) {
        // Zone blocking: until the back is through the line, each blocker works to the side of his
        // man that faces the hole (playside), not wherever the back happens to be.
        const RunConcept& rcn = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
        const Vec2 lane = qb.x < yards(1) ? Vec2{qb.x, hole_read_ ? hole_y_ : yards(rcn.hole_y)} : qb;
        const int tick_now = static_cast<int>(w_.tick());
        const Scalar ps = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()].hole_y >= 0 ? Scalar(1) : Scalar(-1);
        for (std::size_t k = 0; k < pairs_.size(); ++k) {
            auto& p = pairs_[k];
            if (pair_off_[k] && !p->engaged()) {
// The backside tackle cuts off: a flat step into his play-side gap, then hinge.
const Body& bt = w_.body(p->blocker());
if (cutoff_ol_ >= 0)
    frame.push_back({p->blocker(), Input::from_stick(steer_to(bt.pos, {Scalar(-0.3), kOlY[cutoff_ol_] + ps * yards(0.9)}, Scalar(0.3)), kButtonSprint)});
// The unblocked end: slow-play a yard inside his spot (or crash the mesh) until the
// handoff; after it the tackling system chases (overridden below for 0.15 s).
if (!contact_) {
    const Body& de = w_.body(p->rusher());
    const RunConcept& rce = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
    const Body& rbb = w_.body(receivers_[4]);
    const Vec2 mesh = rbb.pos + rbb.vel * max(Scalar(0), rce.mesh_time - w_.time());
    const Vec2 spot = end_crash_ ? mesh : Vec2{0, end_spot_y_};
    frame.push_back({p->rusher(), Input::from_stick(steer_to(de.pos, spot, Scalar(0.3)), kButtonSprint)});
}
continue;
            }
            if (contact_ && (!pair_off_[k] || p->engaged())) {
// How well the blocker has him: technique and strength, his against the defender's.
const LinemanRatings& br = pair_blocker(k);
const LinemanRatings& rr = setup_.rush[k];
const Scalar edge = Scalar(0.5) * (strength_moment(br.technique, br.strength) - strength_moment(rr.shed_r(), rr.strength)); // (#92: his shed; #184 item 24)
contact_->set_blocked(p->rusher(), p->engaged(), clamp(Scalar(0.6) + edge, 0, 1), p->blocker());
            }
            // A puller on his way: gap_line_inputs. A blocker who's been beaten is still in the way
            // while his man clears him, then he's lost him and stops walling him off with his body
            // (T: 0.2 s; with no let-go nobody ever got into the backfield on inside zone).
            if (p->run_beaten(12) && !p->engaged()) frame.push_back({p->blocker(), Input{}});
            else if (!(p->late() && !p->engaged())) frame.push_back({p->blocker(), p->run_block_input(lane)});
            // A lineman who wins before the handoff aims at the mesh point (where the back will take
            // it), not at the back's spot now; after it the tackling system chases the carrier.
            Vec2 aim_at = qb;
            if (!contact_) {
const RunConcept& rc2 = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
const Body& rbb = w_.body(receivers_[4]);
aim_at = rbb.pos + rbb.vel * max(Scalar(0), rc2.mesh_time - w_.time());
// Goes for sack (#74): the sack hunter's first steps are a pass rush - upfield at the
// QB's launch spot on his side - for kHunterLate x (tendency - 0.5) x 2 s, before he
// plays the run (his gap opens behind him). The disciplined one plays it at once.
if (k < 4) {
    const Scalar gs = unit(setup_.rush[k].goes_for_sack) - Scalar(0.5);
    if (gs > 0 && w_.time() < kHunterLate * 2 * gs) {
        const Body& de = w_.body(p->rusher());
        aim_at = {-yards(7), de.pos.y};
    }
}
            }
            if (p->engaged() || !contact_) frame.push_back({p->rusher(), p->rusher_input(nullptr, aim_at)});
        }
        run_pickups();
        const Body& cn = w_.body(ol_[2]);
        if (gap_scheme_) {
            gap_line_inputs(frame);
            goto second_level;
        }
        if (center_on_pair_) goto second_level; // he took a tackle in an exchange: the pair blocks him
        if (zone_scheme_ && !center_released_) {
            // On the double, hip to hip with the guard on the play-side tackle. He climbs when the
            // (declared) Mike gets within 2 yards of the combo or declares (moves half a yard), at
            // 0.60 s at the latest (no earlier than 0.30 s) - or too early, by mistake - or at once
            // when someone comes through his gaps (run_pickups).
            const Body& dt = w_.body(dl_[std::size_t(double_pair_)]);
            const Body& mike = w_.body(defenders_[mike_ >= 0 ? std::size_t(mike_) : 4]);
            const Vec2 combo = dt.pos + Vec2{yards(1), ps * yards(1)};
            const bool declared = length(mike.pos - start_mike_) > yards(0.5);
            const bool go = pickup_on(2) || (early_release_tick_ >= 0 && tick_now >= early_release_tick_) ||
            (tick_now >= 18 && (length(mike.pos - combo) < yards(2) || declared || tick_now >= 36));
            if (go) {
center_released_ = true;
pairs_[std::size_t(double_pair_)]->release_double(early_release_tick_ >= 0 && tick_now < 18 ? Scalar(0.15) : Scalar(0));
            } else {
frame.push_back({ol_[2], Input::from_stick(steer_to(cn.pos, dt.pos + Vec2{Scalar(-0.55), -ps * Scalar(0.45)}, Scalar(0.3)), kButtonSprint)});
goto second_level;
            }
        }
        {
        // The uncovered lineman climbs to the declared Mike (anyone coming through his gaps first:
        // run_pickups); with the Mike behind him or down, the nearest defender in front. Once he's
        // on the Mike he stays on him.
        const int mk = mike_ >= 0 ? mike_ : 4;
        const Body& m = w_.body(defenders_[std::size_t(mk)]);
        Vec2 to = cn.pos + Vec2{yards(3), 0};
        bool mike_taken = false;
        for (int t : pickup_) mike_taken = mike_taken || t == mk;
        // (T: holding him at the line until the Mike declares or 0.6 s, to meet a B-gap blitzer
        // there, made outside zone worse - 1.6 a carry against the robber blitz, 3.2 without it.)
        if (!m.is_down() && !mike_taken && m.pos.x > cn.pos.x - Scalar(1)) {
            to = m.pos;
            if (length(m.pos - cn.pos) < Scalar(1.3) && pickup_[2] < 0) pickup_[2] = mk;
        } else {
            Scalar best = 1e9;
            for (int i = 0; i < 7; ++i) {
const Body& d = w_.body(defenders_[std::size_t(i)]);
const Scalar dd = length(d.pos - cn.pos);
if (dd < best && d.pos.x > cn.pos.x - Scalar(1)) {
    best = dd;
    to = d.pos;
}
            }
        }
        frame.push_back({ol_[2], Input::from_stick(steer_to(cn.pos, to, Scalar(0.4)), kButtonSprint)}); // up to the second level
        }
    second_level:
        if (!gap_scheme_) climber_inputs(frame); // a tackle the tight end freed (gap runs: gap_line_inputs)

        te_seal(frame);

        // Pickups (run_pickups): he steps up to cut his man off (halfway between him and the gap
        // he's coming at), then squares up between him and the ball.
        for (int o = 0; o < 5; ++o) {
            const int pd = pickup_[std::size_t(o)];
            if (pd < 0 || !pickup_on(o)) continue;
            const BodyId me = ol_[std::size_t(o)];
            const Body& mb = w_.body(me);
            const Body& bz = w_.body(defenders_[std::size_t(pd)]);
            if (!mb.is_down()) {
const Vec2 ball = w_.body(contact_ ? carrier_ : receivers_[4]).pos;
const Vec2 on = bz.pos + normalized_or(ball - bz.pos, {-1, 0}) * Scalar(0.6);
const Vec2 gap{Scalar(-0.2), gap_y_[std::size_t(pd)] < Scalar(100) ? gap_y_[std::size_t(pd)] : bz.pos.y};
const Vec2 to = length(bz.pos - mb.pos) < yards(2.5) ? on : (bz.pos + gap) * Scalar(0.5);
const Input in = Input::from_stick(steer_to(mb.pos, to, Scalar(0.3)), kButtonSprint);
bool found = false;
for (BodyInput& bi : frame) {
    if (bi.id == me) {
        bi.input = in;
        found = true;
    }
}
if (!found) frame.push_back({me, in});
            }
        }

        second_level_walls();
        return;
    }
    if (contact_) {
        // After a screen's catch the line still has its men: each blocker stays between his man
        // and the ball; a rusher still in a block is held (he can reach out as the carrier passes).
        const Vec2 ball = w_.body(carrier_).pos;
        for (int o = 0; o < 5; ++o) {
            if (escort_[std::size_t(o)]) continue;
            Input in;
            for (auto& p : pairs_)
if (screen_thrown_ && p->blocker() == ol_[std::size_t(o)] && p->engaged()) in = p->run_block_input(ball);
            frame.push_back({ol_[std::size_t(o)], in});
        }
        if (screen_thrown_)
            for (auto& p : pairs_) contact_->set_blocked(p->rusher(), p->engaged(), Scalar(0.6), p->blocker());
        second_level_walls(); // a screen's blockers
        return; // the rushers are tacklers now (in the contact system)
    }
    if (line_released_) {
        const Vec2 spot{ball_target_.x, ball_target_.y};
        for (BodyId b : ol_) frame.push_back({b, Input{}});
        // To the ball, at the effort his hustle gives a play going away from him (Rob 2026-11-20):
        // 0.55 + 0.6 x hustle of a sprint, at most all of it (all at 75, 0.85 at 50).
        for (int k = 0; k < 4; ++k) {
            const BodyId d = dl_[std::size_t(k)];
            const Scalar e = min(Scalar(1), Scalar(0.70) + Scalar(0.30) * motor_h(setup_.rush[std::size_t(k)].motor)); // #184 item 64: continuous
            frame.push_back({d, Input::from_stick(steer_to(w_.body(d).pos, spot, Scalar(1)) * e, e >= 1 ? kButtonSprint : kButtonNone)});
        }
        return;
    }
    // Play-action (Rob 2026-11-19): each rusher plays the run fake until he reads pass
    // (pa_read_tick_; the line's sell is in his read time - T: the line firing out for the fake and
    // then setting left it out of position, 58% sacks on PA cross).
    const int tick_now = static_cast<int>(w_.tick());
    for (std::size_t k = 0; k < pairs_.size(); ++k) {
        auto& p = pairs_[k];
        if (k < 4) p->set_run_read(pass_concept().fake > 0 && tick_now < pa_read_tick_[k]);
        frame.push_back({p->rusher(), p->rusher_input(nullptr, qb)});
        frame.push_back({p->blocker(), p->blocker_input(qb)});
    }
    // Center: on a blitzer he's picked up; otherwise sit between the QB and the more dangerous of
    // the two inside rushers.
    bool helper_on_one = false;
    for (const Pickup& pk : pickups_) {
        if (pk.back) continue;
        frame.push_back({pk.pair->blocker(), pk.pair->blocker_input(qb)});
        helper_on_one = helper_on_one || pk.pair->blocker() == ol_[std::size_t(helper_ol_)];
    }
    extra_free_inputs(frame);
    if (helper_on_one) return;
    // The free blocker (the centre in Jet, the slide guard in a half slide) helps inside.
    const Body& c = w_.body(ol_[std::size_t(helper_ol_)]);
    const Body& a = w_.body(dl_[1]);
    const Body& b = w_.body(dl_[2]);
    const Body& threat = length(a.pos - qb) < length(b.pos - qb) ? a : b;
    const Vec2 to_t = threat.pos - qb;
    const Vec2 spot = qb + normalized_or(to_t, {1, 0}) * max(yards(1.5), length(to_t) - Scalar(1.1));
    frame.push_back({ol_[std::size_t(helper_ol_)], Input::from_stick(steer_to(c.pos, spot, Scalar(0.5)))});
}

// ---------------------------------------------------------------------------------------------
// Pressure packages (docs/coverage-next.md item 3). Blitzers run their gap, then at the QB.
// Protection by rule: the center takes the first blitzer inside once he sees him; the back checks
// before he releases and stays in for anyone still coming. A blitzer nobody picks up is a free
// rusher - the QB has to get it out hot. A man defender whose man stays in to block joins the rush
// (green dog).

std::vector<BodyId> PassPlay::rush_bodies() const
{
    std::vector<BodyId> out;
    if (!setup_.full_line) return out;
    for (int k = 0; k < 4; ++k)
        if (!dropping(k)) out.push_back(dl_[std::size_t(k)]); // a rusher in coverage isn't rushing
    for (int i = 0; i < 7; ++i) {
        if (roles_[std::size_t(i)].job == Job::Blitz) out.push_back(defenders_[std::size_t(i)]);
    }
    return out;
}

bool PassPlay::held_by_blocker(BodyId rusher) const
{
    for (BodyId b : ol_) {
        if (w_.link_between(b, rusher) != kNoLink) return true;
    }
    // The back, or a tight end or fullback kept in (Rob 2026-11-20: a blitzer the tight end had
    // picked up still counted as unblocked - a sack when he was held next to the QB).
    for (BodyId b : receivers_)
        if (w_.link_between(b, rusher) != kNoLink) return true;
    return false;
}

// A blitzer coming free (the hot throw's trigger): not in a block, not down, and his assigned
// blocker isn't right there in front of him (within 1.5 m, between him and the QB) about to take
// him. (T: counting him free until hands landed made a timed fire-zone blitzer the hot on 69% of
// snaps, was 39%; counting any assigned one as covered left the ones who ran around their blocker
// unseen: 43% sacks.)
bool PassPlay::blitzer_free(int i) const
{
    if (roles_[std::size_t(i)].job != Job::Blitz) return false;
    const BodyId b = defenders_[std::size_t(i)];
    const Body& d = w_.body(b);
    if (held_by_blocker(b) || d.is_down()) return false;
    const Vec2 to_qb = w_.body(qb_).pos - d.pos;
    for (const Pickup& pk : pickups_) {
        if (pk.defender != i) continue;
        const Vec2 bp = w_.body(pk.pair->blocker()).pos - d.pos;
        if (length(bp) < Scalar(1.5) && dot(bp, to_qb) > 0) return false;
    }
    return true;
}

// Seven / Max (Rob 2026-11-20): a blitzer coming from outside a kept-in tight end or fullback who
// hasn't got anyone yet is his, not the back's - the back starts 4-5 yd inside and loses the race
// to the edge. (T: the back taking the Cover 0 edge blitzer, the tight end beside him released into
// his route at 1 s and the blitzer came free.)
bool PassPlay::kept_in_edge(Vec2 at) const
{
    for (int i = 0; i < 4; ++i) {
        const std::size_t u = std::size_t(i);
        if (!stay_in_[u] || stay_pick_[u] >= 0 || w_.time() >= Scalar(1.0)) continue;
        bool busy = false;
        for (const Pickup& pk : pickups_) busy = busy || pk.pair->blocker() == receivers_[u];
        if (busy) continue;
        const Vec2 me = w_.body(receivers_[u]).pos;
        if (at.y * me.y > 0 && abs(at.y) >= abs(me.y) - yards(1)) return true;
        // His assigned man (the count's): his, wherever he comes from.
        const int a = stay_assign_[u];
        if (a >= 0 && length(w_.body(defenders_[std::size_t(a)]).pos - at) < yards(1.5)) return true;
    }
    return false;
}

int PassPlay::picked_up_by(int defender) const
{
    for (const Pickup& pk : pickups_) {
        if (pk.defender == defender) return pk.back ? 5 : 2;
    }
    return -1;
}

// Who stays in to block, and the motion (Rob 2026-11-19; section 22). PassSetup::stay_in 1: on a
// dropback that isn't the quick game, the fullback (21, 22) - else the second in-line tight end (12,
// 13) - stays in to block unless he's the first read; the count's hot is off (he's the sixth
// blocker). The AI doesn't use it yet (T). Motion (10 and 11 personnel): the slot away from the
// tight end (the right slot in 10) motions; the QB knows man or zone from it.
void PassPlay::setup_stay_in_and_motion()
{
    const PassConcept& c = pass_concept();
    // He stays in unless he's the first read (T: only when the read never used him, nobody ever
    // did - he stands in a slot's place, which every read uses); the QB skips a step that's only
    // his (read_qb_ai). The AI doesn't keep anyone in yet (T, 12 and 21, 40 reps x 6 concepts:
    // Cover 3 10.4 -> 8.8 yards a dropback; Cover 0 sacks 18.8% -> 28.3% - he'd have been the hot,
    // and the sacks come from the line, not the edge).
    auto first_read = [&](int i) { return c.step_count > 0 && read_receiver(c.steps[0].a) == i; };
    const bool want = setup_.stay_in == 1;
    // Seven and Max (Rob 2026-11-20): the tight end stays in on his edge; Max keeps the fullback (or
    // the second tight end) in too. In Max they stay in even when one is the first read - the
    // protection is the call and the QB has Max's own read (read_qb_ai). (T: kept out when he was the
    // first read, Max against Cover 0 put 7-8 rushers on 6 blockers - 39.7% sacks.) In Seven a
    // first-read tight end runs his route (T: kept in, Seven had no read for it - 7.3% sacks, 5.3%
    // this way).
    const bool seven = prot_ == Protection::SevenL || prot_ == Protection::SevenR || prot_ == Protection::MaxL || prot_ == Protection::MaxR;
    const bool max = prot_ == Protection::MaxL || prot_ == Protection::MaxR;
    if (seven && te_ >= 0 && (max || !first_read(te_))) stay_in_[std::size_t(te_)] = true;
    if (max) {
        if (fb_ >= 0) stay_in_[std::size_t(fb_)] = true;
        else if (te2_ >= 0) stay_in_[std::size_t(te2_)] = true;
    }
    if (seven) {
        // The count already took the extra blockers off (declare_protection): the hot stands.
        for (bool b : stay_in_) report_.stayed_in += b ? 1 : 0;
        // The hot receiver kept in to block isn't hot.
        if (hot_rcv_ >= 0 && stay_in_[std::size_t(hot_rcv_)]) {
            hot_side_ = 0;
            hot_rcv_ = -1;
            qb_knows_hot_ = false;
            report_.hot_expected = false;
        }
    }
    if (want && !seven && c.drop != Drop::Quick) {
        if (fb_ >= 0 && !first_read(fb_)) stay_in_[std::size_t(fb_)] = true;
        else if (te2_ >= 0 && !first_read(te2_)) stay_in_[std::size_t(te2_)] = true;
        for (bool b : stay_in_) report_.stayed_in += b ? 1 : 0;
        if (report_.stayed_in > 0) {
            // He's the sixth blocker the count wanted: no hot (he'd have been the hot receiver).
            hot_side_ = 0;
            hot_rcv_ = -1;
            qb_knows_hot_ = false;
            report_.hot_expected = false;
        }
    }
    if (setup_.motion && (setup_.personnel == 10 || setup_.personnel == 11)) {
        // A short motion, set by the snap: what it buys is the look - a man defender travels with
        // him, a zone bumps over. (T: still moving at the snap - 3 m/s across, or 1 upfield and
        // 0.8 across - his route, built from a standing start, lost 0.4-0.5 yards a dropback.)
        motion_ = te_ >= 0 ? 3 - te_ : 2;
        mz_done_ = true;
        man_read_ = setup_.coverage == Coverage::Cover1 || setup_.coverage == Coverage::Man2 || setup_.coverage == Coverage::Cover0; // as qbread's man_call
        report_.motion = true;
    }
}

// A tight end or fullback staying in (section 22): he takes the first blitzer coming off his edge
// (outside the guard on his side, inside 3 yd of the line) once he sees him (lag 3 + 9 x (1 -
// anticipation) ticks); nobody by 1 s, he releases into his route.
void PassPlay::stay_in_inputs(std::vector<BodyInput>& frame)
{
    const Vec2 qb = w_.body(qb_).pos;
    for (int i = 0; i < 5; ++i) {
        const std::size_t u = std::size_t(i);
        if (!stay_in_[u]) continue;
        const BodyId me = receivers_[u];
        const Body& mb = w_.body(me);
        if (mb.is_down()) continue;
        const LinemanRatings& br = i == fb_ ? setup_.fb_block : setup_.te_block;
        const Scalar s = start_[u].y >= 0 ? Scalar(1) : Scalar(-1);
        Input in;
        bool have = false;
        for (const Pickup& pk : pickups_)
            if (pk.pair->blocker() == me) {
in = pk.pair->blocker_input(qb);
have = true;
            }
        // His man from the count (Seven / Max): the moment he comes (a rusher inside 4 yd of the line),
        // he's his - no scan lag; he's been watching him since the snap.
        if (!have && stay_pick_[u] < 0) {
            const int a = stay_assign_[u];
            if (a >= 0 && roles_[std::size_t(a)].job == Job::Blitz && picked_up_by(a) < 0 && !w_.body(defenders_[std::size_t(a)]).is_down() &&
w_.body(defenders_[std::size_t(a)]).pos.x < yards(4)) {
pick_up(me, a, false, &br);
stay_pick_[u] = a;
            }
        }
        if (!have && stay_pick_[u] < 0) {
            const int lag = reaction_lag(br.trigger);
            for (int d = 0; d < 7 && stay_pick_[u] < 0; ++d) {
if (roles_[std::size_t(d)].job != Job::Blitz || picked_up_by(d) >= 0) continue;
const Vec2 at = seen(defenders_[std::size_t(d)], lag);
// The fullback, offset behind the guard, takes the first one on his side, inside or
// out (13 4.3, Max: "first from your side"); an in-line tight end his edge.
// In Seven or Max the tight end takes anyone on his half (the line has the rest of
// the count; T: on his edge only, the late green dogs came through untouched).
const bool seven = prot_ == Protection::SevenL || prot_ == Protection::SevenR || prot_ == Protection::MaxL || prot_ == Protection::MaxR;
const Scalar inside = i == fb_ ? -yards(0.5) : seven ? yards(0.5) : yards(1.5);
if (at.y * s > inside && at.x < yards(3)) {
    pick_up(me, d, false, &br);
    stay_pick_[u] = d;
}
            }
        }
        // Nobody coming yet (Rob 2026-11-20): he helps on the end on his side as he goes by - one
        // shove on his hip (as the chip: about 1500 N for 6 ticks) between 0.15 and 0.8 s.
        if (!have && stay_pick_[u] < 0 && !stay_helped_[u] && w_.time() >= Scalar(0.15) && w_.time() < Scalar(0.8)) {
            const BodyId de = dl_[s > 0 ? 0 : 3];
            const Body& db = w_.body(de);
            if (!db.is_down() && length(db.pos - mb.pos) < Scalar(1.2) && w_.link_between(me, de) == kNoLink) {
stay_helped_[u] = true;
stay_help_until_[u] = static_cast<int>(w_.tick()) + 6;
stay_help_de_[u] = s > 0 ? 0 : 3;
            }
        }
        if (static_cast<int>(w_.tick()) < stay_help_until_[u]) w_.apply_force(dl_[std::size_t(stay_help_de_[u])], kChipShove(s));
        // Someone still coming at the QB on his side, unaccounted (a late green dog): he waits for
        // him, to 2 s at most.
        bool coming = false;
        for (int d = 0; d < 7 && w_.time() < Scalar(2.0); ++d) {
            if (roles_[std::size_t(d)].job != Job::Blitz || picked_up_by(d) >= 0) continue;
            const Body& db = w_.body(defenders_[std::size_t(d)]);
            if (!db.is_down() && db.pos.y * s > -yards(1) && length(db.pos - qb) < yards(8) && dot(db.vel, qb - db.pos) > 0) coming = true;
        }
        if (!have && stay_pick_[u] < 0 && w_.time() >= kStayRelease && !coming) {
            // Nobody came: he releases into his route (the check-release).
            stay_in_[u] = false;
            continue;
        }
        if (!have) {
            // He sets just behind where he lined up, out of his tackle's way, scanning. (T: setting
            // between the end and the QB to help, he crowded the tackle's block - 18% sacks from 12
            // personnel, 4.5% with him running his route.)
            in = Input::from_stick(steer_to(mb.pos, Vec2{min(start_[u].x, -yards(1.5)), start_[u].y}, Scalar(0.5)));
        }
        bool found = false;
        for (BodyInput& bi : frame)
            if (bi.id == me) {
bi.input = in;
found = true;
            }
        if (!found) frame.push_back({me, in});
    }
}

// #89 G: each player's bust, rolled once at the snap on its own stream (so the play's other draws don't move):
// 5 receivers, 5 linemen, 7 defenders, 4 rushers, always 21 draws. A bust only counts where he has that
// assignment this play.
// #98 the pump fake (Rob 2026-11-29/30; docs/design/proposals/98-player-intelligence.md, the fooling model): off a
// read he saw covered by a defender sitting on it (within kPumpSit), the AI QB pumps at it with chance kPumpRate,
// once a play, and holds the ball kPumpTime. Its victims: the defender on that route (the nearest one, or the man
// defender on that receiver) and the deep safety nearest it (deep middle, deep half, quarters / palms safeties).
// Man defenders and match players locked on another receiver never bite (eyes on their man); blitzers don't.
// Each victim commits kPumpReact x (1.2 - 0.4 x aggression) s after it (aggression is when he commits) and plays
// the throw for kPumpFool0 + kPumpFoolK x (1 - play recognition) + the QB's play fake (kPlayFake x (fake - 0.75), as
// play-action) + kPumpHawk x (ball hawk - 0.5) (he sees a pick) + kPumpAgg x (aggression - 0.5) s - 0.20 s at 75.
constexpr Scalar kPumpRate = Scalar(0.5), kPumpTime = Scalar(0.3), kPumpSit = yards(Scalar(2.5));
constexpr Scalar kPumpReact = Scalar(0.12), kPumpFool0 = Scalar(0.05), kPumpFoolK = Scalar(0.6), kPumpHawk = Scalar(0.1), kPumpAgg = Scalar(0.1);
bool PassPlay::pump_fake(int k)
{
    if (pump_done_ || k < 0 || k > 4 || blocking(k) || phase_ != PlayPhase::Dropback) return false;
    const Vec2 rp = w_.body(receivers_[std::size_t(k)]).pos;
    if (rp.x < yards(2)) return false; // nothing to sell at the line
    int on = -1;
    Scalar on_d = kPumpSit;
    for (int u = 0; u < 7; ++u) {
        const std::size_t i = std::size_t(u);
        if (roles_[i].job == Job::Blitz) continue;
        const Scalar d = length(w_.body(defenders_[i]).pos - rp);
        if (d < on_d) { on_d = d; on = u; }
    }
    if (on < 0) return false; // nobody sitting on it: nothing to pump at
    // #184 item 113: (a) a zone sitter, not a man defender; (c) another receiver deeper than the pump target to go to;
    // (d) under his breaking point, with time for it (no free rusher within 3 yd). Then a chance by progressions
    // (x(0.5 + progressions) of kPumpRate; scaled at the final tuning to 3-5% of dropbacks).
    if (roles_[std::size_t(on)].job == Job::Man || lock_[std::size_t(on)] == k) return false;
    bool deeper = false;
    for (int j = 0; j < 5; ++j)
        if (j != k && !blocking(j) && w_.body(receivers_[std::size_t(j)]).pos.x > rp.x + yards(3)) deeper = true;
    if (!deeper || heat_panic() || nearest_free_rusher() < yards(3)) return false;
    pump_done_ = true;        // (one look at it a play, pumped or not)
    if (kPumpRate <= 0 || rng01() >= kPumpRate * (Scalar(0.5) + unit(setup_.qb.progressions_r()))) return false;
    const int now = static_cast<int>(w_.tick());
    pump_rcv_ = k;
    pump_until_ = now + static_cast<int>(std::lround(kPumpTime * kTicksPerSecond));
    report_.pumped = true;
    report_.pump_target = k;
    // The deep safety nearest the route (across the field), deeper than the receiver.
    int deep = -1;
    Scalar deep_d = 1e9;
    for (int u = 0; u < 7; ++u) {
        const Job j = roles_[std::size_t(u)].job;
        if (j != Job::PostSafety && j != Job::FreeSafety && j != Job::DeepHalf && j != Job::QuarterSafety && j != Job::PalmsSafety) continue;
        const Vec2 dp = w_.body(defenders_[std::size_t(u)]).pos;
        if (dp.x <= rp.x || abs(dp.y - rp.y) >= deep_d) continue;
        deep_d = abs(dp.y - rp.y);
        deep = u;
    }
    const Scalar sell = rating_curve(setup_.qb.play_fake_r(), Scalar(0.12), Scalar(0), Scalar(-0.10), Scalar(-0.18), false) + sell_swing_; // #184 item 111
    // #184 item 112: its victims are every zone defender whose zone holds or borders the target (his landmark within 12
    // yd of it), eyes on the QB, and the deep safety nearest it; man defenders don't move.
    std::vector<int> victims{on, deep};
    for (int u = 0; u < 7; ++u) {
        const Job j = roles_[std::size_t(u)].job;
        if (u == on || u == deep || j == Job::Man || j == Job::Blitz || lock_[std::size_t(u)] >= 0) continue;
        if (length(anchor(u, 0) - rp) < yards(12)) victims.push_back(u);
    }
    for (int u : victims) {
        if (u < 0 || (u == deep && deep == on)) continue;
        const std::size_t i = std::size_t(u);
        if (defenders_[i] == user_def_) continue;                      // the user plays his own eyes
        if (roles_[i].job == Job::Man || (lock_[i] >= 0 && lock_[i] != k)) continue; // eyes on his man (#184 item 112: man defenders don't move)
        const SkillRatings& d = setup_.defenders[i];
        const Scalar pr = unit(d.reading_offense), ag = unit(d.aggression), hk = unit(d.ball_hawk);
        const Scalar from = kPumpReact * (Scalar(1.2) - Scalar(0.4) * ag);
        const Scalar len = kPumpFool0 + kPumpFoolK * (1 - pr) + sell + kPumpHawk * (hk - Scalar(0.5)) + kPumpAgg * (ag - Scalar(0.5));
        if (len <= 0) continue;
        pump_from_[i] = now + static_cast<int>(std::lround(from * kTicksPerSecond));
        pump_to_[i] = pump_from_[i] + std::max(1, static_cast<int>(std::lround(len * kTicksPerSecond)));
        ++report_.pump_bit;
        report_.pump_fooled += len;
    }
    return true;
}

// The pump's biters break on the throw they saw: full speed at where the receiver will be.
void PassPlay::pump_inputs(std::vector<BodyInput>& frame)
{
    if (pump_rcv_ < 0) return;
    const int tk = static_cast<int>(w_.tick());
    const Body& r = w_.body(receivers_[std::size_t(pump_rcv_)]);
    for (int u = 0; u < 7; ++u) {
        const std::size_t i = std::size_t(u);
        if (pump_to_[i] == 0 || tk < pump_from_[i] || tk >= pump_to_[i]) continue;
        const Body& d = w_.body(defenders_[i]);
        const Vec2 to = r.pos + r.vel * Scalar(0.25);
        for (BodyInput& bi : frame)
            if (bi.id == defenders_[i]) bi.input = Input::from_stick(steer_to(d.pos, to, Scalar(0.3)), kButtonSprint);
    }
}

void PassPlay::roll_busts()
{
    Pcg32 b(setup_.seed * 0xD1B54A32D192ED03ULL + 0x632BE59BD9B4E019ULL, 0x8CB92BA72F3D8DD7ULL);
    auto roll = [&]() { return static_cast<Scalar>(b.next_u32()) / Scalar(4294967296.0); };
    const bool run = setup_.run >= 0;
    for (int i = 0; i < 5; ++i) {
        const bool bust = roll() < bust_odds(setup_.receivers[std::size_t(i)].scheme_r());
        const auto& path = paths_[std::size_t(i)];
        if (bust && !run && path.size() > 1 && path[0].x - start_[std::size_t(i)].x >= yards(5)) {
            bust_route_[std::size_t(i)] = true;
            ++report_.busts;
        }
    }
    for (int o = 0; o < 5; ++o)
        if (roll() < bust_odds(setup_.line[std::size_t(o)].scheme_r()) && setup_.full_line) {
            bust_ol_[std::size_t(o)] = true;
            ++report_.busts;
        }
    for (int u = 0; u < 7; ++u)
        if (roll() < bust_odds(setup_.defenders[std::size_t(u)].scheme_r()) && run && fit_[std::size_t(u)] == RunFit::Gap) {
            const Scalar hole = yards(run_book()[std::size_t(setup_.run)].hole_y);
            gap_y_[std::size_t(u)] += (gap_y_[std::size_t(u)] >= hole ? Scalar(1) : Scalar(-1)) * yards(kBustGap);
            ++report_.busts;
        }
    for (int k = 0; k < 4; ++k)
        if (roll() < bust_odds(setup_.rush[std::size_t(k)].scheme_r()) && boot_y_ != 0 && (k == 0 || k == 3) && k < int(dl_.size()) &&
            w_.body(dl_[std::size_t(k)]).pos.y * boot_y_ > 0) {
            pa_read_tick_[std::size_t(k)] += static_cast<int>(std::lround(kBustContain * kTicksPerSecond));
            ++report_.busts;
        }
    // #184 item 47: precision every play - a small error on each assignment by scheme discipline, even from -e to +e:
    // a route's depth and spacing at the break 0.2 / 0.5 / 1.0 / 1.5 yd, a zone landmark 0.5 / 1 / 2 / 3 yd, a run fit
    // off his gap 0.2 / 0.5 / 1.0 / 1.5 yd. (A blocker's aiming point waits: the block engine aims at the man.)
    auto spread = [&](Scalar e) { return (2 * roll() - 1) * e; };
    for (int i = 0; i < 5; ++i) {
        const Scalar e = yards(rating_curve(setup_.receivers[std::size_t(i)].scheme_r(), Scalar(0.2), Scalar(0.5), Scalar(1.0), Scalar(1.5)));
        const Scalar dx = spread(e), dy = spread(e);
        if (run || bust_route_[std::size_t(i)]) continue;
        auto& path = paths_[std::size_t(i)];
        for (std::size_t p = 0; p < path.size(); ++p) {
            if (p == 0 && path.size() > 1) path[p].x += dx; // the break's depth
            if (p >= 1 || path.size() == 1) { path[p].x += dx; path[p].y += dy; }
        }
    }
    for (int u = 0; u < 7; ++u) {
        const int sr = setup_.defenders[std::size_t(u)].scheme_r();
        const Scalar ez = yards(rating_curve(sr, Scalar(0.5), Scalar(1.0), Scalar(2.0), Scalar(3.0)));
        landmark_err_[std::size_t(u)] += Vec2{spread(ez), spread(ez)};
        const Scalar ef = yards(rating_curve(sr, Scalar(0.2), Scalar(0.5), Scalar(1.0), Scalar(1.5)));
        const Scalar fy = spread(ef);
        if (run && fit_[std::size_t(u)] == RunFit::Gap) {
            gap_y_[std::size_t(u)] += fy;
            fit_err_[std::size_t(u)] = fy;
        }
    }
}

// #89 H: a missed pre-snap call, on its own stream (always 6 draws: the Mike's roll, who and which way; the safeties'
// the same), so the play's other draws don't move.
void PassPlay::misalign(Vec2 (&spots)[7])
{
    Pcg32 b(setup_.seed * 0x9FB21C651E98DF25ULL + 0x2545F4914F6CDD1DULL, 0xDA942042E4DD58B5ULL);
    auto roll = [&]() { return static_cast<Scalar>(b.next_u32()) / Scalar(4294967296.0); };
    auto odds = [](int r) { return rating_curve(r, Scalar(0.005), Scalar(0.02), Scalar(0.08), Scalar(0.15)); }; // #184 item 60: continuous
    const int mike = setup_.defenders[4].presnap_r();
    const int safeties = (setup_.defenders[5].presnap_r() + setup_.defenders[6].presnap_r()) / 2;
    const int front[5] = {0, 1, 2, 3, 4}, back[6] = {0, 1, 2, 3, 5, 6};
    for (int call = 0; call < 2; ++call) {
        const bool miss = roll() < odds(call == 0 ? mike : safeties);
        const Scalar who = roll(), way = roll();
        if (!miss) continue;
        const int k = call == 0 ? front[std::min(4, int(who * 5))] : back[std::min(5, int(who * 6))];
        spots[k].y += (way < Scalar(0.5) ? Scalar(-1) : Scalar(1)) * kAlignOff;
        spots[k].x += 1;
        ++report_.align_errors;
        report_.misaligned = k;
    }
}

// #89 I: loafing and freelancing, rolled once before the snap on a stream of its own (21 + 7 draws, always).
void PassPlay::roll_effort()
{
    Pcg32 b(setup_.seed * 0xBF58476D1CE4E5B9ULL + 0x94D049BB133111EBULL, 0x2127599BF4325C37ULL);
    auto roll = [&]() { return static_cast<Scalar>(b.next_u32()) / Scalar(4294967296.0); };
    auto loafs = [&](int pct) { return roll() * 100 < Scalar(pct); };
    for (int i = 0; i < 5; ++i) loaf_[std::size_t(i)] = loafs(setup_.receivers[std::size_t(i)].loaf);
    for (int i = 0; i < 7; ++i) loaf_[std::size_t(5 + i)] = loafs(setup_.defenders[std::size_t(i)].loaf);
    for (int i = 0; i < 5; ++i) loaf_[std::size_t(12 + i)] = loafs(setup_.line[std::size_t(i)].loaf);
    for (int i = 0; i < 4; ++i) loaf_[std::size_t(17 + i)] = loafs(setup_.rush[std::size_t(i)].loaf);
    // #184 item 49: freelancing from scheme discipline - 0.5 / 2 / 6 / 10% a play (x his personality tilt when management
    // sends it; the buy-in `freelance` field is no longer read).
    for (int i = 0; i < 7; ++i)
        freelance_[std::size_t(i)] = roll() < rating_curve(setup_.defenders[std::size_t(i)].scheme_r(), Scalar(0.005), Scalar(0.02), Scalar(0.06), Scalar(0.10));
    // No finishing: his hustle is gone for the play.
    for (int i = 0; i < 5; ++i)
        if (loaf_[std::size_t(i)]) setup_.receivers[std::size_t(i)].motor = 0;
    for (int i = 0; i < 7; ++i)
        if (loaf_[std::size_t(5 + i)]) setup_.defenders[std::size_t(i)].motor = 0;
    for (int i = 0; i < 5; ++i)
        if (loaf_[std::size_t(12 + i)]) setup_.line[std::size_t(i)].motor = 0;
    for (int i = 0; i < 4; ++i)
        if (loaf_[std::size_t(17 + i)]) setup_.rush[std::size_t(i)].motor = 0;
    for (bool l : loaf_) report_.loafs += l ? 1 : 0;
}

BodyParams PassPlay::effort(BodyParams p, int who) const
{
    if (!loaf_[std::size_t(who)]) return p;
    p.sprint_speed *= kLoaf;
    p.max_drive_force *= kLoaf;
    return p;
}

// #89 I: a freelancer in an underneath zone on a pass leaves it to jump the route nearest him: he plays that receiver
// man, going for the ball (ball hawk and aggression at the top for the play).
void PassPlay::freelance_pass(const Vec2 (&spots)[7])
{
    for (int u = 0; u < 7; ++u) {
        if (!freelance_[std::size_t(u)]) continue;
        const Job j = roles_[std::size_t(u)].job;
        // Underneath zones only: a deep defender who leaves his zone is a different call (and the deep help is gone).
        if (j != Job::CurlFlat && j != Job::Hook && j != Job::HardFlat && j != Job::MiddleHole && j != Job::TampaMike && j != Job::Apex &&
            j != Job::Robber)
            continue;
        const Vec2 me = spots[u] * kMetresPerYard;
        int best = -1;
        Scalar bd = 1e9;
        for (int k = 0; k < 4; ++k) {
            const Scalar d = length(start_[std::size_t(k)] - me);
            if (d < bd) {
bd = d;
best = k;
            }
        }
        if (best < 0) continue;
        // #184 item 49: minor - he cheats a step (1 yd) toward the nearest route, in his zone (was: jumped it, man).
        landmark_err_[std::size_t(u)] += normalized_or(start_[std::size_t(best)] - me, {0, 0}) * yards(1);
        ++report_.freelancers;
    }
}

bool PassPlay::ol_busted(BodyId b) const
{
    for (std::size_t o = 0; o < ol_.size() && o < 5; ++o)
        if (ol_[o] == b) return bust_ol_[o];
    return false;
}

std::vector<PassPlay::PickupView> PassPlay::pickup_views() const
{
    std::vector<PickupView> v;
    for (const Pickup& pk : pickups_) v.push_back({pk.pair->blocker(), pk.back, pk.pair->blocker_ratings()});
    return v;
}

void PassPlay::pick_up(BodyId blocker, int defender, bool back, const LinemanRatings* ratings)
{
    if (ol_busted(blocker)) return; // #89 G: a missed assignment - he doesn't pick the blitzer up
    const SkillRatings& dr = setup_.defenders[std::size_t(defender)];
    // A linebacker or safety as a rusher: quick, lighter, less hand technique than a lineman.
    LinemanRatings rr = LinemanRatings::overall(60, dr.weight);
    rr.speed = dr.speed;
    // (The full card, #92: his own strength and pass-rush ratings when they're sent - his strength 15 under a lineman's
    // scale, as the stand-in was; otherwise the stand-ins.)
    const RatingCard& dc = dr.card;
    rr.strength = dc.get(Rating::Strength, 75); // #184 item 23: his own strength (was 15 under, or a hit power stand-in)
    rr.technique = dc.get(Rating::TechniqueRush, 55);
    rr.power_moves = std::max(30, dc.get(Rating::PowerRush, dr.hit_power - 10));
    rr.finesse_moves = dc.get(Rating::TechniqueRush, 60);
    rr.footwork = dc.get(Rating::GetOff, rr.footwork);
    rr.speed_rush = dc.get(Rating::SpeedRush, -1);
    rr.trigger = dr.trigger;
    rr.reading_offense = dr.reading_offense;
    rr.pursuit = dr.pursuit;
    // The blocker's own ratings (audit F20, 2026-12-09: every lineman's pickup without a ratings pointer - the slide's free
    // man, the half-slide guard, the BOB and Jet center, a man blocker whose man dropped - played with the center's).
    std::size_t slot = 2;
    for (std::size_t o = 0; o < ol_.size() && o < 5; ++o)
        if (ol_[o] == blocker) slot = o;
    LinemanRatings br = ratings ? *ratings : setup_.line[slot];
    if (back) {
        // The back in pass protection: willing, but no lineman. His blocking sets his hands and his
        // strength (#34 round 4, T: it was break tackle - 20 and anticipation - 20, 55 each at 75, and
        // blitzers beating the back or a lineman's pickup made 33% of all sacks; NFL blitzers about 12%).
        const SkillRatings& rb = setup_.receivers[4];
        br = LinemanRatings::overall(55, rb.weight);
        br.technique = std::max(30, rb.blocking + kBackPickup);
        // (The full card, #92, Rob 2026-12-02: his own pass-block ratings and strength when they're sent.)
        const RatingCard& bc = rb.card;
        // #184 item 23: his own strength (was (strength + pass block power) / 2 + 5); pass block power is his power.
        br.strength = bc.get(Rating::Strength, 75);
        if (bc.has(Rating::PassBlockTechnique)) br.technique = std::max(30, bc.get(Rating::PassBlockTechnique, 55) + kBackPickup);
        if (bc.has(Rating::PassBlockFootwork)) br.footwork = std::max(30, bc.get(Rating::PassBlockFootwork, 55) + kBackPickup);
        if (bc.has(Rating::PassBlockPower)) br.power_moves = bc.get(Rating::PassBlockPower, br.power_moves);
        br.finesse_moves = (br.footwork + br.technique) / 2;
        br.trigger = rb.trigger;
        br.speed = rb.speed;
        back_blocking_ = true;
    }
    const BodyId did = defenders_[std::size_t(defender)];
    const Vec2 outside{0, w_.body(did).pos.y >= 0 ? Scalar(1) : Scalar(-1)};
    pickups_.push_back({std::make_unique<RushPair>(w_, blocker, did, br, rr, RushStyle::Power, outside, false), defender, back});
}

void PassPlay::protection()
{
    const int tick = static_cast<int>(w_.tick());
    const Scalar t = w_.time();
    const Body& rb = w_.body(receivers_[4]);
    // Green dog: a man defender whose man stayed in to block rushes too - the back, or (Rob
    // 2026-11-20) half the time a tight end or fullback kept in, once he's seen him set (0.4 s);
    // otherwise he stays on him (T: always rushing, Max gave up 9.3% sacks against the half
    // slide's 5.8% from the same personnel).
    if (t >= Scalar(0.4) && !green_rolled_) {
        green_rolled_ = true;
        for (int i = 0; i < 7; ++i) {
            const int m = man_[std::size_t(i)];
            if (roles_[std::size_t(i)].job == Job::Man && m >= 0 && m < 4 && stay_in_[std::size_t(m)] && rng01() < Scalar(0.5)) {
Role& r = roles_[std::size_t(i)];
r.job = Job::Blitz;
r.landmark = {0, w_.body(defenders_[std::size_t(i)]).pos.y};
man_[std::size_t(i)] = -1;
w_.set_speed_scale(defenders_[std::size_t(i)], 1);
++report_.rushers;
            }
        }
    }
    if (back_blocking_) {
        for (int i = 0; i < 7; ++i) {
            if (roles_[std::size_t(i)].job == Job::Man && man_[std::size_t(i)] == 4) {
Role& r = roles_[std::size_t(i)];
r.job = Job::Blitz;
r.landmark = {0, w_.body(defenders_[std::size_t(i)]).pos.y};
man_[std::size_t(i)] = -1;
w_.set_speed_scale(defenders_[std::size_t(i)], 1);
++report_.rushers;
            }
        }
    }
    if (half_slide()) {
        half_slide_pickups();
        return;
    }
    if (full_slide()) {
        slide_pickups();
        return;
    }
    if (prot_ == Protection::BOB) {
        bob_pickups();
        return;
    }
    auto picked = [&](int i) {
        for (const Pickup& pk : pickups_) {
            if (pk.defender == i) return true;
        }
        return false;
    };
    bool center_busy = false;
    for (const Pickup& pk : pickups_) center_busy = center_busy || pk.pair->blocker() == ol_[2];
    // Most dangerous first: closest to the QB.
    int order[7] = {0, 1, 2, 3, 4, 5, 6};
    const Vec2 qb = w_.body(qb_).pos;
    std::stable_sort(order, order + 7, [&](int a, int b) {
        return length(w_.body(defenders_[std::size_t(a)]).pos - qb) < length(w_.body(defenders_[std::size_t(b)]).pos - qb);
    });
    for (int i : order) {
        if (roles_[std::size_t(i)].job != Job::Blitz || picked(i)) continue;
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        if (d.is_down()) continue;
        const Vec2 seen_at = seen(defenders_[std::size_t(i)], 4);
        // The center: an inside blitzer crossing the line of scrimmage, once he's had time to see him.
        const bool inside = abs(seen_at.y) < yards(3.5);
        if (!center_busy && inside && tick >= center_sees_ && seen_at.x < yards(3)) {
            pick_up(ol_[2], i, false);
            center_busy = true;
            continue;
        }
        // The back checks (about a third of a second) before he releases: a blitzer committed to
        // the line that the center can't take, he stays in.
        if (!back_blocking_ && screen_rcv_ != 4 && t >= Scalar(0.3) && t < Scalar(0.9) && rb.pos.x < 0 && seen_at.x < yards(3) && (!inside || center_busy)) {
            pick_up(receivers_[4], i, true);
            continue;
        }
        // Coming free and nobody left to take him.
        if (seen_at.x < yards(1)) report_.unblocked = true;
    }
}

Input PassPlay::blitz_input(int i)
{
    const BodyId id = defenders_[std::size_t(i)];
    const Vec2 qb = w_.body(qb_).pos;
    for (const Pickup& pk : pickups_) {
        if (pk.defender == i) return pk.pair->rusher_input(nullptr, qb);
    }
    // His lane: to the gap, then straight at the QB.
    const Body& d = w_.body(id);
    const Role& r = roles_[std::size_t(i)];
    const Vec2 to = d.pos.x > Scalar(0.6) ? Vec2{Scalar(0.2), r.landmark.y} : qb;
    return Input::from_stick(normalized_or(to - d.pos, {-1, 0}), kButtonSprint);
}

const char* to_string(EyesStart e)
{
    switch (e) {
    case EyesStart::Auto: return "auto";
    case EyesStart::Left: return "left";
    case EyesStart::Middle: return "middle";
    case EyesStart::Right: return "right";
    }
    return "?";
}

Vec2 PassPlay::start_eyes() const
{
    const Scalar x = yards(15);
    switch (setup_.eyes) {
    case EyesStart::Left: return {x, yards(14)};
    case EyesStart::Right: return {x, -yards(14)};
    default: return {x, 0};
    }
}

Vec2 PassPlay::seen_eyes(int lag) const
{
    const int n = static_cast<int>(eye_trail_.size());
    return eye_trail_[static_cast<std::size_t>(((trail_pos_ - 1 - lag) % n + n) % n)];
}

std::uint64_t PassPlay::hash() const
{
    Hasher h;
    h.add_u64(w_.state_hash());
    h.add_u8(static_cast<std::uint8_t>(ball_.state));
    h.add_u16(ball_.holder);
    h.add(ball_.pos);
    h.add(ball_.vel);
    h.add(ball_target_);
    h.add(intended_);
    h.add_u8(static_cast<std::uint8_t>(phase_));
    h.add_u16(carrier_);
    h.add_u32(static_cast<std::uint32_t>(throw_tick_ + 1));
    h.add_u32(static_cast<std::uint32_t>(read_index_));
    h.add_u8(read_opened_ ? 1 : 0);
    h.add_u8(static_cast<std::uint8_t>(shell_read_));
    h.add_u8(static_cast<std::uint8_t>(read_side_ + 1));
    h.add_u8(static_cast<std::uint8_t>(step_));
    h.add_u8(static_cast<std::uint8_t>(steps_used_));
    h.add_u8(man_read_ ? 1 : 0);
    h.add_u8(fooled_ ? 1 : 0);
    for (bool m : mug_) h.add_u8(m ? 1 : 0);
    for (bool m : drop_) h.add_u8(m ? 1 : 0);
    for (int i = 0; i < 5; ++i) {
        h.add_u8(converted_[std::size_t(i)]);
        h.add_u8(static_cast<std::uint8_t>(rcv_mz_[std::size_t(i)] | (rcv_man_[std::size_t(i)] ? 4 : 0)));
    }
    h.add(read_noise_);
    h.add(hole_y_);
    for (int u : walled_until_) h.add_u32(static_cast<std::uint32_t>(u));
    for (bool b : walled_rolled_) h.add_u8(b ? 1 : 0);
    for (int t : run_seen_) h.add_u32(static_cast<std::uint32_t>(t));
    for (Scalar g : gap_y_) h.add(g);
    for (bool b : shoot_) h.add_u8(b ? 1 : 0);
    for (RunFit f : fit_) h.add_u8(static_cast<std::uint8_t>(f));
    for (Scalar v : fit_side_) h.add(v);
    for (Scalar v : dl_gap_y_) h.add(v);
    h.add(boot_y_);
    h.add_u8(misread_ ? 1 : 0);
    h.add_u8(zone_scheme_ ? 1 : 0);
    for (bool b : pair_off_) h.add_u8(b ? 1 : 0);
    h.add_u8(center_released_ ? 1 : 0);
    for (int t : pickup_) h.add_u32(static_cast<std::uint32_t>(t + 1));
    for (int v : seal_def_) h.add_u32(static_cast<std::uint32_t>(v + 1));
    for (bool b : seal_done_) h.add_u8(b ? 1 : 0);
    for (auto& sp : seal_pair_)
        if (sp) sp->hash_into(h);
    for (int t : pickup_from_) h.add_u32(static_cast<std::uint32_t>(t));
    h.add_u8(hinge_checked_ ? 1 : 0);
    for (int k : exchange_pair_) h.add_u32(static_cast<std::uint32_t>(k + 1));
    h.add_u8(center_on_pair_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(te_ + 1));
    h.add_u32(static_cast<std::uint32_t>(te2_ + 1));
    h.add_u32(static_cast<std::uint32_t>(fb_ + 1));
    h.add_u32(static_cast<std::uint32_t>(wing_ + 1));
    h.add_u32(static_cast<std::uint32_t>(te_lead_ + 1));
    h.add_u32(static_cast<std::uint32_t>(motion_ + 1));
    for (int v : stay_pick_) h.add_u32(static_cast<std::uint32_t>(v + 1));
    for (int v : stay_assign_) h.add_u32(static_cast<std::uint32_t>(v + 1));
    for (bool v : stay_in_) h.add_u8(v ? 1 : 0);
    for (bool v : stalk_) h.add_u8(v ? 1 : 0);
    for (bool v : escort_) h.add_u8(v ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(screen_rcv_ + 1));
    h.add_u32(static_cast<std::uint32_t>(rpo_rcv_ + 1));
    h.add_u32(static_cast<std::uint32_t>(rpo_key_ + 1));
    h.add_u8(screen_thrown_ ? 1 : 0);
    h.add_u8(option_read_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(keep_fooled_until_));
    if (pump_rcv_ >= 0) { // #98 (only once he's pumped: earlier hashes unchanged)
        h.add_u32(static_cast<std::uint32_t>(pump_rcv_));
        h.add_u32(static_cast<std::uint32_t>(pump_until_));
        for (int v : pump_to_) h.add_u32(static_cast<std::uint32_t>(v));
    }
    for (bool b : lb_) h.add_u8(b ? 1 : 0);
    for (bool b : seals_) h.add_u8(b ? 1 : 0);
    for (bool b : released_) h.add_u8(b ? 1 : 0);
    for (int v : pa_bite_to_) h.add_u32(static_cast<std::uint32_t>(v));
    for (bool v : bust_route_) h.add_u8(v ? 1 : 0); // #89 G
    for (bool v : bust_ol_) h.add_u8(v ? 1 : 0);
    for (bool b : beat_pickup_) h.add_u8(b ? 1 : 0);
    for (bool b : lineman_hold_) h.add_u8(b ? 1 : 0);
    h.add_u8(end_crash_ ? 1 : 0);
    h.add_u8(committed_ ? 1 : 0);
    h.add_u8(static_cast<std::uint8_t>(prot_));
    h.add_u8(static_cast<std::uint8_t>((escape_ ? 1 : 0) | (scramble_ ? 2 : 0)));
    h.add_u8(static_cast<std::uint8_t>((stunt_looped_ ? 1 : 0) | (stunt_passed_ ? 2 : 0) | (looper_free_ ? 4 : 0) | (qb_knows_hot_ ? 8 : 0)));
    h.add_u32(static_cast<std::uint32_t>(hot_declared_tick_ + 1));
    h.add_u32(static_cast<std::uint32_t>(hot_blitzer_ + 1));
    h.add_u8(static_cast<std::uint8_t>(slide_ + 1));
    h.add_u8(static_cast<std::uint8_t>(mike_ + 1));
    h.add_u8(static_cast<std::uint8_t>(gap_key_ | (log_ ? 4 : 0) | (piled_ ? 8 : 0) | (spill_ ? 16 : 0) | (trap_squeeze_ ? 32 : 0)));
    for (int q = 0; q < puller_count_; ++q) {
        h.add_u8(pullers_[std::size_t(q)].up ? 1 : 0);
        h.add_u8(static_cast<std::uint8_t>(pullers_[std::size_t(q)].lb + 1));
        h.add_u8(pullers_[std::size_t(q)].contested ? 1 : 0);
    }
    h.add_u8(key_seen_right_ ? 1 : 0);
    h.add_u8(hole_read_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(hole_tick_));
    for (Scalar m : hole_misread_) h.add(m);
    h.add_u32(static_cast<std::uint32_t>(read_ticks_));
    h.add_u32(static_cast<std::uint32_t>(release_ticks_));
    h.add_u32(static_cast<std::uint32_t>(pending_target_ + 1));
    h.add_u8(static_cast<std::uint8_t>(pending_type_));
    h.add_u8(pending_away_ ? 1 : 0);
    h.add_u16(prev_buttons_);
    h.add_u8(human_seen_ ? 1 : 0);
    h.add_u8(took_stick_ ? 1 : 0);
    h.add_u32(static_cast<std::uint32_t>(user_def_));
    h.add_u8(static_cast<std::uint8_t>((user_live_ ? 1 : 0) | (user_seen_ ? 2 : 0)));
    h.add_u32(static_cast<std::uint32_t>(user_wait_until_));
    h.add_u16(user_prev_buttons_);
    h.add_u32(static_cast<std::uint32_t>(user_ball_tick_ + 1));
    h.add_u8(user_ball_kind_);
    for (int v : hand_late_until_) h.add_u32(static_cast<std::uint32_t>(v));
    for (int v : hand_bust_until_) h.add_u32(static_cast<std::uint32_t>(v));
    for (int v : hand_bust_k_) h.add_u32(static_cast<std::uint32_t>(v + 1));
    for (int v : hand_cool_) h.add_u32(static_cast<std::uint32_t>(v));
    for (int wp : waypoint_) h.add_u32(static_cast<std::uint32_t>(wp));
    for (int m : zone_match_) h.add_u32(static_cast<std::uint32_t>(m + 1));
    for (int m : lock_) h.add_u32(static_cast<std::uint32_t>(m + 1));
    for (Vec2 v : prev_target_) h.add(v);
    for (Vec2 v : target_vel_) h.add(v);
    for (Release r : read_) h.add_u8(static_cast<std::uint8_t>(r));
    for (const ManTech& m : man_tech_) {
        h.add_u8(static_cast<std::uint8_t>((m.press ? 1 : 0) | (m.contested ? 2 : 0)));
        h.add_u8(static_cast<std::uint8_t>(m.phase));
        h.add_u32(static_cast<std::uint32_t>(m.phase_until));
        h.add_u32(static_cast<std::uint32_t>(m.slow_until));
        h.add_u32(static_cast<std::uint32_t>(m.break_tick + 1));
        h.add_u32(static_cast<std::uint32_t>(m.react_until + 1));
        h.add(m.react_from);
        h.add(m.react_vel);
        h.add(m.dir);
        h.add(m.cushion0);
    }
    for (int j : jam_until_) h.add_u32(static_cast<std::uint32_t>(j));
    for (bool t : tried_) h.add_u8(t ? 1 : 0);
    for (bool t : tracking_) h.add_u8(t ? 1 : 0);
    for (const auto& tr : trail_) {
        for (Vec2 p : tr) h.add(p);
    }
    h.add_u32(static_cast<std::uint32_t>(trail_pos_));
    h.add_u8(static_cast<std::uint8_t>(report_.outcome));
    h.add(report_.yards);
    if (contact_) contact_->hash_into(h);
    for (const auto& p : pairs_) p->hash_into(h);
    h.add_u8(line_released_ ? 1 : 0);
    h.add_u8(report_.pressured ? 1 : 0);
    h.add_u8(report_.scramble ? 1 : 0);
    for (const Pickup& pk : pickups_) {
        pk.pair->hash_into(h);
        h.add_u8(static_cast<std::uint8_t>(pk.defender));
        h.add_u8(pk.back ? 1 : 0);
    }
    h.add_u8(back_blocking_ ? 1 : 0);
    h.add(eye_spot_);
    for (Vec2 e : eye_trail_) h.add(e);
    h.add_u8(look_off_ ? 1 : 0);
    for (const Role& r : roles_) h.add_u8(static_cast<std::uint8_t>(r.job));
    for (const ManTech& m : man_tech_) {
        h.add_u32(static_cast<std::uint32_t>(m.rub_side + 1));
        h.add_u32(static_cast<std::uint32_t>(m.rub_until));
        h.add_u32(static_cast<std::uint32_t>(m.rub_look_until));
        h.add_u32(static_cast<std::uint32_t>(m.pick_until));
    }
    h.add_u32(static_cast<std::uint32_t>(report_.picks));
    h.add_u32(static_cast<std::uint32_t>(report_.off_foul));
    h.add_u32(static_cast<std::uint32_t>(report_.def_foul));
    return h.value();
}


// What the QB sees at the line before a run (Rob 2026-11-18; game.cpp checks the call off it).
LineLook PassPlay::line_look() const
{
    LineLook look;
    int mike = -1, left = 0, right = 0;
    Scalar widest = -1, widest_y = 0, mike_y = 1e9;
    bool deep = false;
    // The tight ends (in-line and the wing): the man over one has a blocker.
    Scalar te_ys[3] = {Scalar(1e9), Scalar(1e9), Scalar(1e9)};
    {
        int n = 0;
        for (int t : {te_, te2_, wing_})
            if (t >= 0) te_ys[n++] = w_.body(receivers_[std::size_t(t)]).pos.y;
    }
    std::array<bool, 7> up{};
    for (int i = 0; i < 7; ++i) {
        const Vec2 p = w_.body(defenders_[std::size_t(i)]).pos;
        if (p.x > yards(10.5)) deep = true;
        if (p.x > yards(6.5) || abs(p.y) > yards(7)) continue;
        if (abs(p.y - te_ys[0]) < yards(1) || abs(p.y - te_ys[1]) < yards(1) || abs(p.y - te_ys[2]) < yards(1))
            continue; // the man over a tight end (his shade: 0.7 yd): he has a blocker
        // The base package's linebacker - or (section 30) the nickel corner in man on the fullback - the
        // extra blocker has him.
        const bool on_fb = fb_ >= 0 && roles_[std::size_t(i)].job == Job::Man && man_[std::size_t(i)] == fb_;
        if ((lb_[std::size_t(i)] || on_fb) && roles_[std::size_t(i)].job != Job::Blitz) continue;
        up[std::size_t(i)] = true;
        if (abs(p.y) < mike_y) {
            mike_y = abs(p.y);
            mike = i;
        }
    }
    for (int i = 0; i < 7; ++i) {
        if (!up[std::size_t(i)] || i == mike) continue;
        const Scalar y = w_.body(defenders_[std::size_t(i)]).pos.y;
        ++look.extra;
        if (y >= 0) ++left;
        else ++right;
        if (abs(y) > widest) {
            widest = abs(y);
            widest_y = y;
        }
    }
    look.zero = !deep;
    look.side = left > right ? 1 : right > left ? -1 : look.extra > 0 ? (widest_y >= 0 ? 1 : -1) : 0;
    return look;
}

} // namespace fsim
