#pragma once

#include "footballsim/card.h"
#include <array>
#include <memory>
#include <string>
#include <cstdint>
#include <vector>

#include "footballsim/ball.h"
#include "footballsim/contact.h"
#include "footballsim/drill.h"
#include "footballsim/events.h"
#include "footballsim/owned.h"
#include "footballsim/world.h"

namespace fsim {

// Ratings are 0..100.
struct SkillRatings {
    int speed = 75;
    int route_running = 75; // sharpness of cuts
    int catching = 75;         // catching
    int trigger = 75;  // how fast he reacts to what he sees: breaks, crossers, the throw, the ball in the air
    int reading_offense = 75; // reads the play: run or pass (later play-action, screens, concepts)
    int pursuit = 75;       // angles chasing the ball carrier
    int motor = 15;         // effort (#184 item 64: a 1-20 trait, was hustle 0-99): how long he keeps sprinting after a play going away
    // Tendencies (playstyle, not better or worse; docs/design/02-people.md), 0..100:
    int shoots_gaps = 50;   // shoots his gap for a play in the backfield <-> stays home and reads
    int acrobatic_catch = 75;   // contested catches, breakups, interceptions
    int ball_tracking = 75; // receivers: finding and adjusting to the deep ball (design 02 receiving)
    Scalar weight = 92;     // kg
    BodySize body;          // #184 item 1: height, arm length, shoulders (-1 unsent)
    // With the ball (stage 2 contact)
    int elusiveness = 75;
    int break_tackle = 75;  // shrugs off arm tackles, stiff-arm
    int leg_drive = 75;     // leg drive (#184 item 129, was trucking): the truck move, churning through contact, the pile
    int balance = 75;       // stays up through a grip, falls forward instead of being spun down
    int reach_for_it = 50;  // tendency: stretches the ball out for the line to gain (fumble risk) <-> covers it up
    int willingness = 50;   // tendency (tacklers): takes him on head-on and square <-> tackles at the ankles
    int vision = 75;        // runs: how well he reads the holes (misjudges crowded lanes less)
    int ball_security = 75;
    // Tackling (defenders)
    int tackling = 75;
    int block_shedding = 75; // getting off a block: beating a lineman's pickup, shedding a stalk block (design 02 run defence)
    int hit_power = 75;
    // Man coverage (defensive backs): mirroring and transitions (hip turn, extra steps at the
    // break), and the jam at the line (press vs the receiver's release).
    int man_coverage = 75;
    int press = 75;
    int release = 75; // receivers: getting off the line against a press jam
    // #89 step A (rulebook 4, 7, 13 and 33). -1 = not supplied: each plays as the rating it was split from, so
    // nothing moves until management sends it. Read them through the accessors below.
    int zone_coverage = -1;        // zone depth and landmarks, sitting under a route, breaking on a throw in his zone
    int coverage_footwork = -1;    // the defender's technique: the pedal, transitions, the plant at the break
    int flip_hips = -1;            // turning to run with a vertical or a double move
    int reading_defense = -1; // catchers: reading man or zone and adjusting (option branches, settling in windows)
    int zone_r() const { return zone_coverage < 0 ? 75 : zone_coverage; } // #184 item 37: no anticipation stand-in
    int footwork_r() const { return coverage_footwork < 0 ? man_coverage : coverage_footwork; }
    int flip_r() const { return flip_hips < 0 ? man_coverage : flip_hips; }
    int reading_defense_r() const { return reading_defense < 0 ? route_running : reading_defense; }
    // #89 step G: scheme discipline - following the play's design (the drawn route depth, his run fit). Under 75
    // he can bust (busts_odds). -1 = not supplied: 75, no busts (as before).
    int scheme = -1;
    int scheme_r() const { return scheme < 0 ? 75 : scheme; }
    // #89 step H: pre-snap - the Mike's and the safeties' calls (alignment). -1 = not supplied: 75, no errors.
    int presnap = -1;
    int presnap_r() const { return presnap < 0 ? 75 : presnap; }
    // #89 step I: the odds (percent a play, from management's morale and buy-in) that he loafs - the play at
    // x0.85 speed and drive, no finishing - or, a defender, freelances - plays his own read, not the call. 0: never.
    int loaf = 0, freelance = 0;
    // #89 step C: routes by depth (short under 10 yd, medium 10-19, deep), the defender's breakups and picks apart,
    // and in-game recovery (energy back between plays). -1 = not supplied: route running, ball skills, stamina.
    int short_routes = -1, medium_routes = -1, deep_routes = -1;
    int pass_breakups = -1, interceptions = -1;
    int recovery = -1;
    int routes_r(int depth) const // 0 short, 1 medium, 2 deep
    {
        const int v = depth == 0 ? short_routes : depth == 1 ? medium_routes : deep_routes;
        return v < 0 ? route_running : v;
    }
    int routes_avg_r() const { return (routes_r(0) + routes_r(1) + routes_r(2)) / 3; }
    int pbu_r() const { return pass_breakups < 0 ? acrobatic_catch : pass_breakups; }
    int int_r() const { return interceptions < 0 ? acrobatic_catch : interceptions; }
    int recovery_r() const { return recovery < 0 ? stamina : recovery; }
    // #89 tier 2 (17): catch in traffic - holding on with a defender closing, fighting him for it. Once it's sent,
    // ball skills (the card's spectacular catch) narrows to acrobatic, off-target balls. -1 = not supplied: ball
    // skills does both, as before.
    int catch_traffic = -1;
    int traffic_r() const { return catch_traffic < 0 ? 75 : catch_traffic; } // #184 item 145: no ball-skills fallback
    // #89 tier 2 (25): the carrier's stiff arm and leg drive (the card's, was trucking) apart; -1 = not supplied
    // (CarrierRatings, contact.h, says what each falls back to).
    int stiff_arm = -1;
    // #89 tier 2 (16): jumping reach - how high he gets his hands at the catch point (the contested ball, the
    // breakup, the high-point pick). -1 = not supplied: 75 (everyone the same height, as before).
    int jumping = -1;
    int jump_r() const { return jumping < 0 ? 75 : jumping; }
    // #89 tier 3 (31): returns - fielding a kick cleanly and judging the fair catch. -1 = not supplied: the muff odds
    // read hands and he judges the coverage perfectly, as before.
    int returns = -1;
    int returns_r() const { return returns < 0 ? catching : returns; }
    // #89 tier 3 (28, 29): the downfield contest on a vertical. A man defender's route squeeze (riding him, pinning him
    // to the sideline) against the receiver's hand fighting (keeping the hands off, staying on his track). -1 = not
    // supplied: a defender's - no contest (as before); a receiver's - 75.
    int route_squeeze = -1, hand_fighting = -1;
    int hand_r() const { return hand_fighting < 0 ? 75 : hand_fighting; }
    // #89 tier 3 (32): the five jukes apart (CarrierRatings, contact.h); -1 = not supplied: elusiveness.
    int spin = -1, dead_leg = -1, jump_cut = -1, hurdle = -1, stop_go = -1;
    // #89 13-15: the movement ratings (rulebook 33): getting to speed, a sideways step at low speed, a cut at full
    // speed. -1 = not supplied: as before (his speed rating carries his push off the mark; no cut is better or worse).
    int acceleration = -1, quickness = -1, change_of_direction = -1;
    template <class F> void each_movement(F f) { for (int* v : {&acceleration, &quickness, &change_of_direction}) if (*v >= 0) f(*v); }
    template <class F> void each_physical_split(F f)
    {
        if (stiff_arm >= 0) f(stiff_arm);
    }
    // The supplied splits (technical / mental), for tiring, off days and backups.
    template <class F> void each_technical_split(F f)
    {
        for (int* v : {&zone_coverage, &coverage_footwork, &flip_hips, &short_routes, &medium_routes, &deep_routes, &pass_breakups, &interceptions, &catch_traffic, &jumping, &returns, &route_squeeze, &hand_fighting, &spin, &dead_leg, &jump_cut, &hurdle, &stop_go})
            if (*v >= 0) f(*v);
    }
    template <class F> void each_mental_split(F f) { if (reading_defense >= 0) f(reading_defense); }
    int penalties = 75; // penalty proneness, reversed (high = clean): grabbing a man who beat him, pushing off (hidden;
                        // #89 G: was "discipline", renamed so it never mixes with scheme discipline)
    int blocking = 60;   // blocking in space (design 02): a kick returner's blockers, receivers' stalk blocks (kicks only, for now)
    // Consistency (Rob 2026-11-19; docs/design/proposals/31, docs/rulebook.md section 23). Hidden,
    // 1..20, 10 = average: how often he has an off day (Game), how often he lapses on a snap, and
    // clutch - better or worse in big moments (the one rating that can lift him above his ratings).
    int consistency = 10;
    int concentration = 10;
    int clutch = 10;
    // Tendency (0..100): impulsive - commits early and all-out on his first read <-> patient - waits
    // to confirm. It magnifies a right or wrong read; it isn't better or worse.
    int aggression = 50;
    // #74 tendencies (0..100, 50 = neither end; tendency_100() converts 1..20). What he chooses, never how well.
    int ball_hawk = 50;   // defenders: goes for the pick or the strip <-> the safe swat, staying on top
    int hit_or_wrap = 50; // tacklers: the big hit (forced fumbles, more misses) <-> the secure wrap-up
    int seeks_contact = 50; // carriers: lowers the shoulder and fights for yards <-> avoids the hit, steps out
    int over_middle = 50;   // receivers: goes up for the ball in traffic over the middle <-> shies from the contact
    int bounce = 50;        // runners: bounces it outside <-> takes what's there inside
    int patience = 50;      // runners: waits for the hole, reading his track <-> hits it downhill now
    int fair_catch = 50;    // returners: fair-catches it <-> returns everything
    int stamina = 75; // in-game energy (energy.h): what a play costs him, how fast he gets it back
    int resilience = 10; // personality, 1..20 (#27): how little his own mistake costs him on the next snaps
    // #93 / #90 (Game): toughness 0..99 lowers his in-game injury chance and the dip when he plays hurt; leadership
    // (personality 1..20) - a swing against him hurts him less, and the plays he makes move the momentum more;
    // injury_risk - management's weight for how likely he is to get hurt (fatigue, wear, rust, proneness, a re-injury
    // window; 1 = average).
    int toughness = 75;
    int leadership = 10;
    Scalar injury_risk = 1;
    RatingCard card; // the full card (card.h, Rob 2026-12-02): every on-field rating, for a job outside his kind's own fields
};

// A linebacker's ratings (the base package's Sam and Will; Rob 2026-11-18): heavier and stronger
// at the point of attack than the nickel he replaces, slower in space and in man coverage.
inline SkillRatings linebacker_ratings()
{
    SkillRatings r;
    r.speed = 70;
    r.weight = 106;
    r.tackling = 78;
    r.block_shedding = 78;
    r.hit_power = 78;
    r.man_coverage = 62;
    r.press = 62;
    r.acrobatic_catch = 62;
    r.catching = 60;
    return r;
}

// A tight end's receiving ratings (#34 step 2b): a big target, a step slower than a receiver.
inline SkillRatings tight_end_ratings()
{
    SkillRatings r;
    r.speed = 70;
    r.weight = 114;
    return r;
}

// Tendencies: tendency_100() and tendency_lean() are in footballsim/tendency.h (via drill.h).

struct QbRatings {
    int arm = 80;       // throw speed
    int accuracy = 80;  // ball placement
    int decisions = 80; // CUT (#184 item 36): no longer read; management still sends it (its file) - the splits below play 75 unsent
    int pocket = 80;    // pocket presence (Rob, #89): feels the rush and picks the move - step up, slide or leave, toward his protection, by the right lane
    // The split (QB realism step 3; research 12 section 9; names as docs/design/02-people.md). -1 = not
    // supplied: the mental ones play as 75 (#184 item 36: decisions cut), the accuracies as accuracy, so nothing moves until
    // management sends them. Read them through the accessors below.
    int presnap = -1;      // pre-snap: the shell and disguise, the side, alerts, the hot and Mike calls
    int reading_defense = -1;  // play recognition: seeing the rotation after the snap, man or zone
    int progressions = -1; // processing speed: how late he sees, time per read, how many reads he gets to
    int trigger = -1; // throwing before the break
    int acc_short = -1, acc_medium = -1, acc_deep = -1; // placement under 10 yd past the line, 10-19, 20+
    // #89 step B. -1 = not supplied: under pressure plays as pocket presence (its old job), release speed as 75.
    int under_pressure = -1; // throw under pressure: accuracy with a rusher on him
    int release_speed = -1;  // time from decision to ball out
    int under_pressure_r() const { return under_pressure < 0 ? pocket : under_pressure; }
    int release_r() const { return release_speed < 0 ? 75 : release_speed; }
    // #89 step E: throw on the run - placement and velocity with his feet moving (any throw above 0.5 m/s, so a
    // drift counts). -1 = not supplied: plays as his accuracy (the old escape rule's rating).
    int on_run = -1;
    int on_run_r() const { return on_run < 0 ? accuracy : on_run; }
    // #89 step F: play fake - how long the defenders keying the backfield (and the rush) stay fooled by his
    // play-action fake. -1 = not supplied: plays as 75 (every QB's fake was the same).
    int play_fake = -1;
    int play_fake_r() const { return play_fake < 0 ? 75 : play_fake; }
    // #89 tier 2 (24): break sack - shaking a rusher who has a hand on him (the slip roll at arm's reach).
    // -1 = not supplied: 75 (every QB slipped at the same odds, his pocket presence aside).
    int break_sack = -1;
    int break_sack_r() const { return break_sack < 0 ? 75 : break_sack; }
    // #89 13-15: the movement ratings (rulebook 33; SkillRatings). -1 = not supplied: as before.
    int acceleration = -1, quickness = -1, change_of_direction = -1;
    template <class F> void each_movement(F f) { for (int* v : {&acceleration, &quickness, &change_of_direction}) if (*v >= 0) f(*v); }
    int presnap_r() const { return presnap < 0 ? 75 : presnap; }
    int reading_defense_r() const { return reading_defense < 0 ? 75 : reading_defense; }
    int progressions_r() const { return progressions < 0 ? 75 : progressions; }
    int trigger_r() const { return trigger < 0 ? 75 : trigger; }
    int acc_short_r() const { return acc_short < 0 ? accuracy : acc_short; }
    int acc_medium_r() const { return acc_medium < 0 ? accuracy : acc_medium; }
    int acc_deep_r() const { return acc_deep < 0 ? accuracy : acc_deep; }
    // Every mental rating / every accuracy at once (the supplied splits too): off days, lapses, tiring.
    template <class F> void each_mental(F f) { for (int* v : {&presnap, &reading_defense, &progressions, &trigger}) if (*v >= 0) f(*v); }
    template <class F> void each_accuracy(F f) { for (int* v : {&accuracy, &acc_short, &acc_medium, &acc_deep, &under_pressure, &release_speed, &on_run, &break_sack}) if (*v >= 0) f(*v); }
    int consistency = 10, concentration = 10, clutch = 10; // hidden, 1..20 (as SkillRatings)
    int aggression = 50; // tendency: how tight a window he'll throw into (impulsive) <-> waits for it open
    int hand = 1;        // #184 item 108: his throwing hand, 1 right (default until sent), -1 left; his blind side is the other
    // The QB's other tendencies (#74; 0..100 here, 50 = neither end; tendency_100() converts 1..20).
    // What he chooses, never how well: his ratings decide whether it works.
    int throws_deep = 50; // looks deep longer before the checkdown <-> checks it down early
    int scramble = 50;    // takes off when the lane opens <-> stays in the pocket
    int throw_away = 50;  // throws it away <-> holds it for a play (and takes the sack)
    int seeks_contact = 50; // on a scramble: takes the hit for the extra yards <-> slides early
    int stamina = 75;    // in-game energy (energy.h)
    int recovery = -1;   // #89 C: energy back between plays (-1: stamina)
    int recovery_r() const { return recovery < 0 ? stamina : recovery; }
    int resilience = 10; // personality, 1..20 (#27)
    int toughness = 75, leadership = 10; // #93 / #90 (as SkillRatings)
    Scalar injury_risk = 1;
    Scalar weight = 102;
    BodySize body; // #184 item 1
    RatingCard card; // the full card (card.h, Rob 2026-12-02): every on-field rating, for a job outside his kind's own fields
};

BodyParams skill_params(const SkillRatings& r);
BodyParams qb_params(const QbRatings& r);

// Option: a 6-yard stem, then away from his man's leverage (man) or a sit in the window (zone).
// StickNod: the stick's stem and a nod outside at 5-6 yards, then up the seam.
// Screens (Rob 2026-11-19): Bubble - the slot drifts back and out for a throw behind the line;
// Stalk - no route, he blocks the man over him; Screen - the back's slip screen behind the line.
// Swing (QB realism Q6, Rob 2026-11-22): the back arcs out from beside the QB to the flat and stays behind the line
// (caught 1-3 yd behind it), then turns upfield.
enum class Route : std::uint8_t { Go, Slant, Out, Dig, Post, Corner, Curl, Hitch, Flat, Seam, Drag, DeepDig, Option, StickNod, Bubble, Stalk, Screen, Swing };
const char* to_string(Route r);
// A route's shape in yards from where he lines up: points (downfield, outward), outward = toward his own sideline. The
// path the receiver runs (route_shape in passplay.cpp); the play-call screen's diagrams draw it too.
std::vector<Vec2> route_path(Route r, Scalar depth = 0); // depth: the play's depth for the route (yd; 0 = its own)
// The depth a play sets for a route moves (Routes Bible: a play may set its own depth), in yards: the stem or break
// for most, the level for the flat (its cap) and the drag. 0: the route has no depth to set (the verticals, the
// option, the screens and the back's swing).
inline Scalar route_typical_depth(Route r)
{
    switch (r) {
    case Route::Slant: return Scalar(4.5);
    case Route::Out: return Scalar(5);
    case Route::Dig:
    case Route::Post:
    case Route::Corner:
    case Route::Curl: return Scalar(12);
    case Route::Hitch: return Scalar(6);
    case Route::Flat: return Scalar(3);
    case Route::Drag: return Scalar(6);
    case Route::DeepDig: return Scalar(15);
    case Route::StickNod: return Scalar(5);
    default: return 0;
    }
}
// A route's depth for the receiver's route ratings (#89 C): 0 short (under 10 yd), 1 medium (10-19), 2 deep.
inline int route_depth(Route r)
{
    switch (r) {
    case Route::Out:
    case Route::Dig:
    case Route::Curl: return 1;
    case Route::Go:
    case Route::Post:
    case Route::Corner:
    case Route::Seam:
    case Route::DeepDig:
    case Route::StickNod: return 2;
    default: return 0;
    }
}

// The coverage call. Rules per defender follow reports/NFL zone defender rules.md.
//  Cover1      man under a free safety, with a robber
//  Cover2      two deep halves, squat (hard-flat) corners, a middle-hole linebacker
//  Cover3      spot-drop thirds: curl-flat players carry a seam to 11 yards, then pass it on
//  Cover3Match Rip/Liz-style: curl-flat players man up a vertical #2 to 15 yards
//  Tampa2      Cover 2 with the Mike running the deep middle (tempo drop)
//  Cover4      Quarters: safeties read #2, corners play #1 vertical (MOD)
//  Palms       2-Read: the corner reads #2 - out, he traps it and the safety caps #1
//  Man2        2-Man: man underneath in trail technique, two deep halves over the top
//  Cover0      man everywhere, no deep help, both safeties blitz (six rush): corners play inside
//              leverage and never trail
//  FireZone    five rush (the Mike blitzes), three under (seam-flat, hook, seam-flat), three deep
// Man technique (press, pedal, hip turn, break reaction, trail) follows
// reports/NFL man coverage technique.md. Pressure packages, brackets, rubs and the QB's eyes follow
// docs/coverage-next.md.
// Cover6 (docs/defensive-variants.md 4.6): split field - quarters on the call's side, Cover 2 on the
// other (strong: Cover 6; weak: Cover 8).
enum class Coverage : std::uint8_t { Cover1, Cover2, Cover3, Cover3Match, Tampa2, Cover4, Palms, Man2, Cover0, FireZone, Cover6 };
inline constexpr int kCoverageCount = 11;
const char* to_string(Coverage c);
// Cover 1's variants (#34 round 4, Rob 2026-11-21): who plays the middle and who has the tight end (or,
// with none, the back). Robber: the box safety robs the middle at 9 yd, a linebacker has the man. Rat:
// the linebacker sits in the low middle at 6 yd, the box safety has the man.
enum class Cover1Call : std::uint8_t { Robber, Rat };
const char* to_string(Cover1Call c);
// Cover 3's variants (docs/defensive-variants.md 4.3, Rob 2026-11-21): who plays the curl-flat on the
// rotation side. Buzz: the box safety drops to the hook there, the slot defender has the curl-flat. Sky:
// the box safety has the curl-flat (and the run force), the slot defender drops to the hook. Cloud: that
// side's corner squats in the flat (the force), the box safety takes his deep third.
enum class Cover3Call : std::uint8_t { Buzz, Sky, Cloud };
const char* to_string(Cover3Call c);
// Cover 0's variants (docs/defensive-variants.md 4.1): who rushes besides the four down linemen.
// Safeties: both safeties (A gap and edge). DoubleA: the Mike and a second linebacker in the A gaps (with
// no second linebacker, a safety), the safeties cover. NickelEdge: a nickel off the edge plus the Mike in
// the A gap on his side. (In every one the man on the back rushes the moment the back stays in to block
// and covers him if he releases - the hug, as the green dog: so Safeties already sends seven against a
// back who blocks, and there's no separate all-out call.)
enum class Cover0Call : std::uint8_t { Safeties, DoubleA, NickelEdge };
const char* to_string(Cover0Call c);
// The side a lopsided call leans to (docs/defensive-variants.md 2): Strong - the tight end's side (with
// none, the better pair of receivers); Weak - the other side. (Field and boundary need a hash spot; the
// sim snaps from the middle of the field.)
enum class CallSide : std::uint8_t { Strong, Weak };
const char* to_string(CallSide s);

// One defender's job in the call.
enum class Job : std::uint8_t {
    Man, FreeSafety, Robber,                                // cover 1
    DeepThird, PostSafety, CurlFlat, Hook,                  // cover 3
    DeepHalf, HardFlat, MiddleHole, TampaMike,              // cover 2 / tampa 2
    QuarterCorner, QuarterSafety, Apex, PalmsCorner, PalmsSafety, // quarters / palms
    Blitz,                                                  // rushes the QB through his gap
    BracketOver, BracketIn,                                 // help on the bracketed receiver
};
const char* to_string(Job j);

// How a receiver's release reads to a defender: unknown until 5 yards or 4 steps (40 ticks).
enum class Release : std::uint8_t { Unknown, Vertical, Out, Under };

// The QB's read engine (docs/research/football-philosophy/12 2, 5, 6).
// The shell the QB sees: two deep safeties (open), one (closed), none (zero).
enum class Shell : std::uint8_t { Closed, Open, Zero };
const char* to_string(Shell s);
// How a read step picks its receiver (12 5.3-5.9):
//  HighLow     one key between a high route (a) and a low route (b): he sinks -> low, squats -> high
//  OutIn       one key between an outside route (a) and an inside route (b): he widens -> inside, else outside
//  Vertical    two seams (a, b) against the safeties: the one away from the post's lean, or the open half
//  Seam        one vertical (a): thrown if nothing is under it and nothing over the top (open) or the post is away (closed)
//  LaneDig     a deep dig (a) under a seam (b): thrown if the key carried the seam or the dig lane is empty
//  Iso         the better window of two (a, b): man beaters, crossers
//  Progression one receiver (a)
//  GoRoute     two go routes (a, b): vs one-high the one whose corner is trailing, vs two-high the
//              hole shot only if that half safety is inside the hash; vs man the better window
enum class ReadType : std::uint8_t { HighLow, OutIn, Vertical, Seam, LaneDig, Iso, Progression, GoRoute };
// Keys by geometry (12 5.2: the QB can't see jobs): the defender nearest a spot on the step's side.
enum class ReadKey : std::uint8_t { None, Flat, Curl, Hook, Mike, Cb1, Post, SafetyS };
// One step of a concept's read. Receivers are slots relative to the side the read starts on
// (0 = #1 on that side, 1 = #2 on that side, 2 = #2 away, 3 = #1 away, 4 = the back).
struct ReadStep {
    ReadType type = ReadType::Progression;
    ReadKey key = ReadKey::None;
    int a = -1, b = -1;
    Scalar open_a = 0, open_b = 0; // s from the snap: earliest throw to a, to b
    Scalar commit = 9;             // the key never said by now: take the default
    Scalar close = 9;              // the step has passed
    int default_to = -1;           // slot taken at commit, -1 none
    int key_side = 1;              // +1 the read's side, -1 the other side
    int branch = 3;                // 1 vs zone, 2 vs man (his man/zone read), 3 both
};
// The QB's drop (12 4.1, from the gun): quick (1-step, set 6 yd deep at 0.8 s), rhythm (3-step,
// 7 yd at 1.2 s), deep (5-step, 8.5 yd at 1.6 s) - drop_set_time / drop_depth (pass timing step 4). The read engine
// reads from the set; the classic QB keeps the concept's read_at and a 7-yard drop.
enum class Drop : std::uint8_t { Quick, Rhythm, Deep };
const char* to_string(Drop d);
Scalar drop_set_time(Drop d);  // s, from the gun
// Under centre (QB realism step 2, research 12 4.1): the same drops as 3-, 5- and 7-step drops from the
// centre's hands, set later - quick 1.0 s, rhythm 1.5, deep 1.95; with a play fake the drop after it
// is 0.15 s shorter (the turn to the back is part of it: PA rhythm 0.55 + 1.35 = 1.90).
Scalar drop_set_time_uc(Drop d);  // s
Scalar drop_depth(Drop d);     // yards behind the line
Scalar drop_carry(Drop d);     // yards past drop_depth the AI QB actually sets (rulebook 12, "Stopping on the spot")
// The pocket's floor (pass timing rework, yd): sliding away from a rusher or stepping up never takes him
// shallower than kPocketFloor, and his hitches on later reads not shallower than kHitchFloor. (At 4 and
// 5.5 he climbed into the tackles: half the interior pressures came with him inside 5.5 yd.)
inline constexpr Scalar kPocketFloor = Scalar(5.0);
inline constexpr Scalar kHitchFloor = Scalar(6.0);
// The shotgun snap reaches the QB this long after the snap (s; T, est.): with the read engine he
// can't drop or throw before he has it.
inline constexpr Scalar kGunSnapTime = Scalar(0.30);
// Under centre the exchange is hand to hand: he has it this long after the snap (s; T, est.).
inline constexpr Scalar kUcSnapTime = Scalar(0.10);
// How the side's chosen before the snap (12 2.6): the concept's own preference by shell.
enum class SidePref : std::uint8_t { None, Smash, CurlFlat, Verticals };

// A play's drawn options for a route (PassConcept::drawn; the play library's "option" names "sit", "recheck").
inline constexpr std::uint8_t kDrawnSit = 1;
inline constexpr std::uint8_t kDrawnRecheck = 2;

// A pass concept: one route per receiver (A, B, X, Y, RB) and the QB's read order.
struct PassConcept {
    const char* name;
    Route routes[5];
    int progression[5];           // the classic QB's read order (PassSetup::classic_qb)
    Scalar read_at = Scalar(1.5); // behind a line: when the drop ends and he starts reading (3-step ~0.9 s, 5-step ~1.5 s)
    // The read engine: the side (0 = his choice by the look, +1 / -1 designed), the steps in order,
    // the checkdowns (gated, 12 5.10) and the play art's line.
    int side = 0;
    SidePref pref = SidePref::None;
    Drop drop = Drop::Rhythm;
    std::array<ReadStep, 6> steps{};
    int step_count = 0;
    std::array<int, 2> checkdown{-1, -1};
    Scalar checkdown_from = 0;
    const char* read_text = "";
    // 11 personnel: the route the in-line tight end runs in place of his slot's (Route as int; -1
    // the slot's own). A flat from in-line is too slow for the quick game: he runs the stick.
    int te_route = -1;
    // A play's depth for each slot's route (yd; 0 = the route's own; Routes Bible: a play may set its depth; what it
    // moves: route_typical_depth).
    std::array<Scalar, 5> depth{};
    // Drawn options (person-bible, Pre-snap, Locked 2026-12-07: players make only the decisions drawn into the play;
    // audit F6), by slot as `depth`: kDrawnSit (the drag's sit in a zone window, the dig's sit vs two-high zone) and
    // kDrawnRecheck (the man / zone recheck at 1.2 s against a match call). Off unless the play draws it.
    std::array<std::uint8_t, 5> drawn{};
    // Dagger and Mesh go to the side he picked at the line - flipped if that isn't the side drawn - only when drawn
    // (F6; no play draws it yet: the concept keeps its drawn side).
    bool drawn_flip = false;
    // A tight-end concept (Rob 2026-11-18): routes[] and the read are by the tight end's side - slot 0
    // #1 on his side, 1 the Y (him; in 10 personnel the left slot), 2 #2 away, 3 #1 away, 4 the back -
    // and the read starts on his side.
    bool te_concept = false;
    // Play-action (Rob 2026-11-18): the QB and the back fake an inside zone away from the tight end
    // for this long (s) before the drop; box defenders who read it bite (PassPlay::pa_bite_).
    Scalar fake = 0;
    // A bootleg (Rob 2026-11-19): the fake goes toward the tight end (outside zone) and the QB rolls
    // out the other way after it, to 6 yd deep and 5 yd across.
    bool boot = false;
    // When he's set and starts his read (s), if not the drop's (Rob 2026-11-19: a bubble is caught and
    // thrown at once).
    Scalar set_time = 0;
};
const std::vector<PassConcept>& playbook();

// A designed run: the back takes the handoff and heads for a hole (yards across from the
// centre, + = left), then reads it: he may bounce a gap either way if it's clogged.
// The blocking scheme (docs/research/football-philosophy/11 6, 8): zone (inside / outside), the
// man-blocked dive, and the gap runs with pulling linemen - power (the backside guard wraps),
// counter (the backside guard kicks out the end, the backside tackle wraps), trap (a lineman
// left unblocked on purpose and trapped by the backside guard).
enum class RunScheme : std::uint8_t { InsideZone, OutsideZone, Dive, Power, Counter, Trap };
struct RunConcept {
    const char* name;
    Scalar hole_y;    // yards
    Scalar mesh_time; // s: when the handoff can happen
    RunScheme scheme = RunScheme::Dive;
    Scalar weight = 0; // share of the offense's run calls
};
const std::vector<RunConcept>& run_book();
// A run call from the mix (u uniform in [0, 1)).
int pick_run(Scalar u);
// The same run to the other side (Inside zone left <-> right, ...); the dive has none (itself).
int mirror_run(int run);
// The run of this scheme to a side (+1 left), -1 if the book has none.
int run_of(RunScheme scheme, int side);

// What the QB sees at the line on a called run (Rob 2026-11-18): second-level defenders walked
// up into the box (within 6.5 yd of the line and 7 yd of the ball) beyond the Mike and the man
// over a tight end, the side they overload (+1 left; a tie goes to the widest of them, the edge
// blitzer), and an empty deep middle (nobody deeper than 10.5 yd: Cover 0).
struct LineLook {
    int extra = 0;
    int side = 0;
    bool zero = false;
};
// A run check (game.cpp): Flip turns the run away from the overload, Bounce checks to the outside
// zone away from it (Cover 0: no safety behind).
enum class RunCheck : std::uint8_t { None, Flip, Bounce, Pass };
const char* to_string(RunCheck c);

// The defensive line's front (Rob 2026-11-19; docs/rulebook.md section 16, *Fronts*). Four down
// linemen; "strength" is the tight end's side (the left with no tight end).
//  Even:     ends wide (outside the tackles), both tackles shading the centre (A gaps).
//  Over:     the strong-side tackle a 3-technique (outside the guard: B gap), the weak one a 1.
//  Under:    the weak-side tackle a 3-technique, the strong one a 1, the strong end tighter (a 5).
//  Wide:     pass-rush front: both tackles 3-techniques, the ends a yard wider (wide 9s).
//  GoalLine: gap charge: tackles in the A gaps, ends in the B gaps, everyone firing low.
//  Odd:      (Rob 2026-11-20) a 3-4 look: a stand-up outside linebacker wide on the strong side, a 4i
//            (inside shoulder of the strong tackle), a nose on the centre and a 5-technique (outside
//            shoulder of the weak tackle).
enum class Front : std::uint8_t { Even, Over, Under, Wide, GoalLine, Odd };
constexpr int kFrontCount = 6;
const char* to_string(Front f);
// A four-man game on one side: Tex (the tackle crashes out, the end loops inside) or ET (the end
// crashes inside, the tackle loops outside); Twist (Rob 2026-11-20): the two tackles - one crashes
// across the centre to the far A gap, the other loops behind him to the near one.
enum class StuntKind : std::uint8_t { Tex, ET, Twist };
const char* to_string(StuntKind k);

// Where the QB starts his eyes, chosen before the snap. A human QB's eyes stay there until he
// starts his throw (then they go to his target); the AI uses it for his drop instead of his own
// choice, then reads his progression as usual. Auto: the AI decides; a human looks middle.
enum class EyesStart : std::uint8_t { Auto, Left, Middle, Right };
// The mug look (Rob 2026-11-20): nobody walked up, one (single mug) or two (double mug) in the A gaps.
enum class MugLook : std::uint8_t { None, Single, Double };
// Exotic pressure (Rob 2026-11-20): a rusher takes coverage. ZoneExchange - the edge (in the odd front
// the stand-up outside linebacker) drops into the underneath zone on his side and the defender who
// had it blitzes off the edge in his place; the count stays the same, the protection sees the
// wrong man come.
enum class Exotic : std::uint8_t { None, ZoneExchange };
const char* to_string(EyesStart e);

// Pass protection (docs/research/football-philosophy/13 2.1, 4): Jet (five man blocks, the centre
// free for the first inside blitzer, the back checking), or a half slide left / right (the centre
// and the slide side zone, the man side blocks man, the back scans the man side). Auto: Jet for
// the quick game, otherwise a half slide toward the side the centre's count says.
// Rob 2026-11-20 (rulebook section 10): Slide - all five zone one way, the back takes the backside
// end; BOB (big on big) - the line man on the four down, the centre on the Mike, the back scans both
// sides; Seven - a half slide with the tight end in on his edge; Max - Seven plus the fullback (or
// the second tight end) in, two or three routes.
enum class Protection : std::uint8_t { Auto, Jet, HalfSlideL, HalfSlideR, SlideL, SlideR, BOB, SevenL, SevenR, MaxL, MaxR };
constexpr int kProtectionCount = 11;
const char* to_string(Protection p);
Vec2 kChipShove(Scalar side); // the chip's (and a kept-in blocker's help) shove on an end on that side

enum class PassOutcome : std::uint8_t { InProgress, Complete, Incomplete, Interception, Sack, Run };

// Logging (docs/research/football-philosophy/11 10.3, 12, 13): why a run was stuffed, why the QB
// threw when he did, and where pressure came from.
// Fouls (docs/rulebook.md section 21). Pre-snap fouls (false start, offside) are the game's; the
// play reports the live-ball ones it saw.
enum class Foul : std::uint8_t { None, FalseStart, Offside, OffensiveHolding, DefensiveHolding, IllegalContact, DefensivePI, OffensivePI };
constexpr int kFoulCount = 8;
const char* to_string(Foul f);

// How often players foul during a play, at discipline 75 (a rating's proneness is
// ((1 - discipline) / 0.25)^1.3: 1 at 75, about 0.3 at 90, 2.5 at 50). Tuned to NFL 2024 counts.
struct FoulRates {
    Scalar pass_holding_called = Scalar(0.5); // a pass blocker's grab (RushPair: 0.12 x (1 - discipline)^1.3 at a tear-free) gets flagged
    Scalar run_holding = Scalar(0.026);      // a run blocker beaten by his man grabs him (and is flagged)
    Scalar coverage_holding = Scalar(0.042); // a defender beaten downfield (past 5 yd) grabs: holding or illegal contact
    Scalar illegal_contact_share = Scalar(0.25);
    Scalar dpi = Scalar(0.135);              // a defender within 1 m of the target at the ball, the pass not caught
    Scalar opi = Scalar(0.02);               // the target with a defender within 1 m at the ball
    Scalar opi_rub = Scalar(0.06);           // a pass thrown after a rub picked a man defender
};
Scalar foul_proneness(int discipline);

enum class StuffCause : std::uint8_t { None, PenetrationPlayside, PenetrationBackside, Unblocked, EdgeSpill, LinebackerFill, BackError };
enum class ThrowReason : std::uint8_t { None, Read, Hot, Pressure, Clock, Checkdown };
enum class PressureSource : std::uint8_t { None, LineWin, UnblockedBlitz, BlitzBeatPickup };
const char* to_string(StuffCause c);
const char* to_string(ThrowReason r);
const char* to_string(PressureSource p);
const char* to_string(PassOutcome o);

enum class PlayPhase : std::uint8_t { Dropback, BallInAir, AfterCatch, Over };

// What one player did on a play, as the sim measured it (energy.h, Rob 2026-11-20): how far he moved,
// how far at a sprint (over 6 m/s), how long he was in a block or a grip (s), how many times hands
// locked on him or by him, how many times he went down.
struct BodyEffort {
    Scalar metres = 0;
    Scalar fast_metres = 0;
    Scalar engaged = 0;
    int engagements = 0;
    int falls = 0;
    // #93: the hits he took - a jolt is the change in his velocity in one tick beyond what his own legs can do
    // (kEffortLegs m/s a tick); a hit is a jolt over kEffortHit (counted once per contact), `jolt` the play's hardest
    // and `impact` the sum over his hits of (jolt / kEffortJoltRef)^2 (the injury chance's contact load).
    Scalar jolt = 0;
    int hits = 0;
    Scalar impact = 0;
};
constexpr Scalar kEffortLegs = Scalar(0.25), kEffortHit = Scalar(1.5), kEffortJoltRef = Scalar(4);
// The players in a play's effort: 0 the QB, 1-5 the receivers (4 the back), 6-10 the line, 11-14 the
// rushers, 15-21 the defenders.
constexpr int kEffortSlots = 22;

// The role a player lined up in on a snap (Rob 2026-11-20; proposal #26: the management roles, so
// snaps train the right position). Back: HB, third-down back (3rd / 4th and 7+), goal-line back
// (inside the 3); receivers: boundary (#1 outside), slot, an in-line or wing tight end, the fullback;
// the five line spots; the front: nose (within 0.7 m of the centre), 3-technique / 2i tackle, left
// and right ends, a wide-9 edge, the odd front's stand-up outside linebacker; the Mike, Sam (the base
// linebacker on the tight end's side) and Will; outside corners and nickels; safeties single-high
// (the middle of the field), two-high (a half or a quarter) or box (down: robber, hook, blitz, man).
enum class SnapRole : std::uint8_t {
    QB, HB, ThirdDownBack, GoalLineBack, Fullback, Boundary, Slot, TightEnd,
    LT, LG, C, RG, RT, Nose, Tackle, LeftEnd, RightEnd, Edge, StandUpOLB,
    Mike, Sam, Will, Outside, Nickel, SingleHigh, TwoHigh, Box,
    Dime, BigNickel, FlexTE, // (Rob 2026-11-20; rulebook section 30)
    // Special teams (backlog #48; rulebook section 24): the units' roles, a snap each kick.
    KickCover, KickReturnBlock, Gunner, PuntCover, PersonalProtector, Vise, PuntReturnBlock, KickReturner, PuntReturner,
};
constexpr int kSnapRoleCount = 39;

// The defence's personnel package (Rob 2026-11-20; rulebook section 30). Defender slots 2 and 3:
//  Base       linebackers in both (Team::backers: Sam and Will by the tight end's side)
//  Nickel     the nickel corner in 2, a linebacker in 3 (backer 1: Sam or Will by the tight end's side)
//  Dime       the nickel in 2, the sixth defensive back in 3 (Team::defenders[3])
//  BigNickel  the third safety in 2 (the sixth defensive back, Team::defenders[3]), a linebacker in 3
//  Auto       the old rule (no package call): base against 12 / 21 / 13 / 22, else the dime
enum class DefPackage : std::uint8_t { Auto, Base, Nickel, Dime, BigNickel };
constexpr int kDefPackageCount = 5;
const char* to_string(DefPackage p);
const char* to_string(SnapRole r);

struct PassReport {
    PassOutcome outcome = PassOutcome::InProgress;
    bool touchdown = false;
    bool dropped = false;
    bool difficult = false;        // uncontested, but not a catchable ball (not counted as a drop)
    bool broken_up = false;
    bool contested = false;
    int squeezes = 0; // #89 T3-28/29: downfield contests a man defender won (tuning)
    bool pinned = false; // #89 T3-29: the receiver was pinned to the sideline at the catch point
    int handoffs = 0, handoff_late = 0, handoff_bust = 0; // #112: zone hand-offs, picked up late (a lapse), busted (both on him)
    // How the ball was played (Rob 2026-11-18): 1 a defender got to it first, 2 a defender's swipe at
    // the catch point, 3 a contested catch not made (nobody touched it), 4 a tipped ball, 5 a jumped
    // throw (the help defender the QB didn't see, #34), 6 a zone defender's hit at the catch knocked it
    // loose (#112). 0 otherwise.
    int ball_play = 0;
    Scalar catch_difficulty = -1; // how hard the catch was, 0..1 (sets the speed it cost him)
    bool thrown_away = false;
    // Receiver index 0..4: the receiver thrown to - and on a completion, the man who caught it (official scoring: any
    // eligible within reach of the ball can catch it, not only the one it was thrown to; rulebook 37).
    int target = -1;
    int intended = -1;             // the receiver it was thrown to (0..4), -1 none (a throwaway, a run)
    Scalar time_to_throw = -1;     // s
    Scalar throw_speed = 0;        // the QB's speed as the ball comes out, m/s (#89 E: a moving throw)
    bool moving_throw = false;     // ... over kMovingThrow (0.5 m/s): throw on the run applies
    Scalar miss = 0;               // how far the throw was aimed off the spot he meant (m; placement error)
    Scalar throw_heat = 0, throw_felt = 0; // heat at the release (rulebook 14): the field, and what it cost him (x pocket presence)
    int busts = 0;                 // #89 G: assignments busted this play (a route cut short, a fit out of its gap, contain
                                   // lost on a boot, a lineman's missed pickup)
    bool target_busted = false;    // ... the receiver thrown to had broken his route short
    int align_errors = 0;          // #89 H: defenders lined up wrong (a missed call by the Mike or the safeties)
    std::array<int, 5> release_outcome{}; // #184 item 157: 1 beaten (the corner) / 2 clean / 3 solid / 4 jammed / 5 rerouted; 0 no press
    int loafs = 0, freelancers = 0; // #89 I: players loafing this play; defenders freelancing
    int misaligned = -1;           // ... the last one (defender index)
    Scalar separation = -1;        // m: target's nearest defender at the throw (to where he'll be in 0.3 s)
    Scalar separation_now = -1;    // m: ... the plain distance at the throw
    Scalar separation_catch = -1;  // m: ... when the ball reaches him (or lands): NFL Next Gen Stats' separation
    int covered_by = -1;           // ... who that was (defender slot 0-6; -1 a dropped lineman or nobody)
    int intercepted_by = -1;       // who picked it off: defender slot 0-6, or 7-10 a rusher (#74 style stats)
    std::array<std::uint8_t, 7> def_missed{}; // missed tackles by defender slot (#74 style stats)
    int ff_by = -1;                // the defender slot whose hit forced a fumble, -1 none or a lineman
    // Per-player stats: who made the tackle and the assist on the carrier (defender slot 0-6, a rusher 7-10, -1
    // none: out of bounds, a touchdown, a sack - that's sacked_by), and who broke up the pass (0-6, 7-10 a dropped
    // lineman's tip; -1 none: a contested ball nobody touched isn't a breakup).
    int tackle_by = -1, assist_by = -1, pbu_by = -1;
    Scalar air_yards = 0;          // where it was caught, past the line
    Scalar throw_depth = 0;        // where the throw was aimed (yards past the line; throwaways included)
    Scalar yards = 0;              // net gain on the play
    Scalar end_time = 0;
    bool fumbled = false;
    bool defense_recovered = false;
    bool pressured = false;        // a rusher got within 2 yards of the QB before the throw
    bool blind = false;            // he threw with a help defender unseen (#34 fix pass)
    bool nickel_lb_left = false;   // nickel / big nickel: the linebacker in slot 2 (left), the defensive back in 3
    bool run = false;              // a designed run or a QB scramble (outcome Run)
    bool scramble = false;         // the QB ran past the line of scrimmage instead of throwing
    bool mirrored = false;         // a designed-side concept (Dagger, Mesh) run to the other side (step 5: by the look at the snap)
    bool bounced = false;          // a designed run taken outside its hole (the lane he committed to; #74 style stat)
    bool stepped_out = false;      // the carrier stepped out of bounds rather than take the hit (#74 seeks contact)
    bool slid = false;             // a scrambling QB gave himself up (slid or stepped out) before the hit
    bool scramble_sacked = false;  // he took off to scramble but was brought down behind the line (a sack)
    bool out_of_bounds = false;    // the carrier went out (stops the game clock)
    Scalar contact_yards = -1;     // runs: yards gained before first contact
    Scalar pressure_time = -1;
    int pressure_by = -1;          // who got there: 0-3 a down lineman, 4-10 a defender (4 + slot)
    bool pressure_engaged = false; // ... still in a blocker's hands at the time
    // The pocket (pass timing rework): each down lineman's depth behind the line (yd; 0-3 as pressure_by) at
    // 1.5 s and 2.5 s while the QB still holds the ball, -99 if the ball was gone; and was he still engaged.
    std::array<Scalar, 4> rush_depth_15{-99, -99, -99, -99};
    std::array<Scalar, 4> rush_depth_25{-99, -99, -99, -99};
    std::array<bool, 4> rush_held_25{};
    std::array<std::int8_t, 4> rush_blocker_25{-1, -1, -1, -1}; // ... who held him then: line slot 0-4, 5 + an eligible, -1 none (#14 A1)
    std::uint8_t route_mask = 0;   // eligibles (bit = receiver slot) who ran a route on a pass, not kept in to block (#14 A1)
    Scalar pressure_qb_depth = 0, pressure_rusher_depth = 0; // ... and at the pressure, the QB's and the rusher's (yd)
    bool pressure_running = false; // ... he had already escaped the pocket or taken off to scramble
    bool holding = false;          // an offensive lineman grabbed a beaten rusher
    Foul off_foul = Foul::None;    // a live-ball foul by the offense (holding, OPI), flagged
    Foul def_foul = Foul::None;    // ... by the defence (holding, illegal contact, DPI)
    Scalar def_foul_x = 0;         // DPI: the spot, yards past the line of scrimmage
    // Who was flagged (the booth names him, Rob 2026-12-02): the offense's as rush_blocker_25 (line slot 0-4, 5 + an
    // eligible), the defence's as intercepted_by (0-6 a defender, 7 + a down lineman); -1 not known.
    int off_foul_by = -1, def_foul_by = -1;
    int rushers = 0;               // pass rushers: four, or more on a blitz
    bool unblocked = false;        // a blitzer came through untouched (nobody picked him up)
    int picks = 0;                 // man defenders knocked off their man by traffic (rubs)
    ContactStats tackling;         // after the catch
    // Logging.
    StuffCause stuff_cause = StuffCause::None; // runs for no gain or a loss
    int box_count = 0;             // defenders in the box at the snap (x <= 7 yd, |y| <= 5.1 yd)
    int read_step = -1;            // which step of the progression he threw on (0 = first read)
    int read_branch = 0;           // read engine: 1 the key's trigger fired, 2 the step's default, 3 single-receiver step
    Shell shell_seen = Shell::Closed; // the shell he read before the snap
    bool disguised = false;        // the defence showed a disguised shell
    MugLook mugged = MugLook::None; // ... showed A-gap pressure: a single or a double mug
    bool press_bail = false;       // ... showed press and bailed (Cover 3)
    bool man_guess = false;        // the QB's pre-snap man / zone guess was man
    bool fooled = false;           // a disguise fooled him before the snap
    Scalar reid_time = -1;         // when he re-identified the played shell (s), -1 never needed / never did
    Protection protection = Protection::Jet; // the protection played
    bool scan = false;             // the back's scan tag: he stays in looking until 0.9 s (not 0.6)
    bool chip = false;             // the back's chip tag: he chips the edge rusher on his way out
    bool chipped = false;          // ... and landed it
    int blockers = 5;              // who blocked: the line, plus the back and anyone kept in
    int declared_mike = -1;        // the defender the centre named as the Mike, -1 none
    int slide = 0;                 // the count's slide side (+1 left)
    bool declare_error = false;    // the Mike or the slide was called wrong
    // Phase A6 (13 5, 7, 8): the hot count, the Tex stunt, the Mike creeper.
    bool hot_expected = false;     // the count left a rusher unaccounted and the QB knew the hot side
    bool hot_thrown = false;       // he threw his pre-snap hot
    bool motion = false;           // a receiver was in motion at the snap (the QB knew man or zone)
    DefPackage package = DefPackage::Auto; // the defence's package as played (Base / Nickel / Dime / BigNickel)
    bool te_flex = false;          // the tight end was flexed into the slot
    bool under_center = false;     // the pass was from under centre (QB realism step 2)
    Scalar pa_align = 0;           // #98: play-action's bite share for the alignment (1 under centre; 0 = no fake)
    bool pumped = false;           // #98: the QB pump-faked (at pump_target)
    int pump_target = -1;          // ... the receiver he pumped at
    int pump_bit = 0;              // ... how many defenders bit on it
    Scalar pump_fooled = 0;        // ... their seconds fooled, summed
    int hit_loose_by = -1;         // #112: the zone defender whose hit at the catch knocked it loose (defender index)
    int zone_hits = 0;             // #112: hits tried at the catch by a zone defender (0 or 1)
    int user_hit_missed = 0;       // #112: your A hit didn't knock it loose - 1 on your feet, 2 lunged onto the ground
    Cover1Call cover1 = Cover1Call::Robber; // Cover 1's variant played (#34 round 4)
    Cover3Call cover3 = Cover3Call::Buzz;   // Cover 3 / 3 Match's variant played
    Cover0Call cover0 = Cover0Call::Safeties; // Cover 0's variant played
    int strong = 0;                // the formation's strength as the defence read it (+1 left, -1 right)
    int rotate = 0;                // the side the call leaned to (+1 left, -1 right; 0 none)
    int sacked_by = -1;            // who made the sack: 0-3 a down lineman, 4-10 a defender (4 + slot)
    int sack_pickup = 0;           // a blitzer's sack: his pickup 1 never got hands on him, 2 he shed it (+2: the back's); 0 none (tuning)
    std::array<Scalar, 4> shed_at{-1, -1, -1, -1}; // when each down lineman first beat his block (s; -1 never; tuning, run() only)
    int stayed_in = 0;             // tight ends or fullbacks kept in to block at the snap (section 22)
    int screen = 0;                // a screen: 1 the bubble, 2 the back's slip screen
    bool qb_keep = false;          // a zone read: the QB kept it
    bool rpo_throw = false;        // an RPO: the QB pulled it and threw the bubble
    bool sneak = false;            // a QB sneak
    bool sight_converted = false;  // a receiver ran his sight route
    bool stunt = false;            // the defence ran a stunt (PassSetup::stunt_kind)
    Front front = Front::Even;     // the front played
    int slant = 0;                 // the line's slant (+1 left)
    int passoff = 0;               // the line's pass-off of the looper: 0 none, 1 clean, 2 late, 3 free
    bool creeper = false;          // a Mike creeper (an end dropped)
    bool exchange = false;         // a zone exchange: a rusher dropped, an underneath defender blitzed
    int doubles = 0;               // ticks a spare blocker was doubling a rusher (/ 60: seconds of help)
    bool tipped = false;           // a dropped lineman tipped the pass
    bool te_lead = false;          // #89 T2-23: a tight end led through the hole (an insert)
    bool batted = false;           // a rusher batted it down at the line (#89 T2-16; tipped is set too)
    // The pocket (12 7): he escaped it, slipped a sack, threw it away with nobody near (grounding: logged only).
    bool escaped = false;
    bool sack_avoided = false;
    bool locked_on = false;     // #184 item 88: he locked on to his first read
    int eyes_dropped = 0;       // #184 item 81: times his eyes dropped while he moved
    std::uint8_t pressure_pick = 0; // #184 item 93: 0 none, 1 extended, 2 threw it away, 3 ate it
    Scalar miss_high = 0;       // #184 item 103: the miss's height off the chest (m, + high)
    bool hit_throw = false;     // #184 item 110: a rusher hit him as his arm came forward
    bool grounding = false;     // #184 item 94: intentional grounding called (loss of down, 10 yd or the spot)
    Scalar grounding_back = 0;  // ... the passer's depth behind the line at the throw (yd)
    ThrowReason throw_reason = ThrowReason::None;
    RunCheck run_check = RunCheck::None; // the QB checked the called run at the line
    PressureSource pressure_source = PressureSource::None;
    std::array<BodyEffort, kEffortSlots> effort{}; // what each player did (energy)
    std::array<bool, 7> linebackers{};             // defender slots played by the base linebackers (2 / 3: backers 0 / 1)
    std::array<SnapRole, kEffortSlots> roles{};    // the role each player lined up in (snaps per role)
    // The play described (#110 layer B), filled in full and fast mode alike.
    ThrowType throw_type = ThrowType::Bullet; // the throw as it came out (a bullet he put air under is a touch)
    int route = -1;                // the target's route at the throw (Route), -1 none (a throwaway, a run)
    Scalar catch_y = 0;            // m across from the field's middle (+ the offense's left) where it was caught, or came down
    Scalar cross_y = 0;            // a run or scramble: m across where the carrier crossed the line of scrimmage
    bool crossed = false;          // ... he got back to the line
    Scalar first_down_at = -1;     // m past the line where the carrier crossed the line to gain, -1 he didn't
    std::array<std::int8_t, 3> moves{-1, -1, -1}; // the carrier's first three moves (CarrierMove), -1 none
    std::array<bool, 3> moves_won{}; // ... a tackler missed him or he tore out of a grip during it
};

struct PassSetup {
    int step_ticks = 1, substeps = 1; // fast mode (rulebook section 29; World::set_step): ticks a step, physics passes a step
    Scalar engage_arm = 0;            // ... and its engagement arm (m; FastMode::engage_arm)
    Scalar read_ahead = 0;            // ... and its read-ahead (FastMode::read_ahead)
    Scalar hold_scale = 1;            // ... and its hold scale (FastMode::hold_scale)
    Scalar scramble_scale = 1;        // ... and its scramble scale (FastMode::scramble_scale)
    Scalar pa_bite = 1;               // tuning (#98 `tune --pacheck`): the play-action bite x this (1 = as designed, 0 = none)
    int play = 0;                  // index into playbook()
    int run = -1;                  // index into run_book(): a designed run instead of a pass
    Coverage coverage = Coverage::Cover3;
    QbRatings qb;
    std::array<SkillRatings, 5> receivers{};
    std::array<SkillRatings, 7> defenders{};
    std::uint64_t seed = 1;
    Scalar pass_clock = 4;         // 7-on-7: no rush, the QB must throw within this
    Scalar yards_to_goal = 65;
    // The call's tags (the defensive play caller sets them):
    int bracket = -1;              // receiver to double (Cover 1 / 2-Man), -1 none
    Cover1Call cover1 = Cover1Call::Robber; // Cover 1's variant (#34 round 4)
    Cover3Call cover3 = Cover3Call::Buzz;   // Cover 3 / 3 Match's variant (docs/defensive-variants.md)
    Cover0Call cover0 = Cover0Call::Safeties; // Cover 0's variant
    CallSide side = CallSide::Strong;       // the side the call leans to (Cover 3's rotation, Cover 0's nickel edge, Cover 6's quarters side)
    bool blitz = false;            // Cover 1: the robber blitzes (five rush)
    RunCheck run_check = RunCheck::None; // the offense's check at the line (logged; run already holds the new call)
    // Offensive personnel (Rob 2026-11-18): 10 = four receivers and a back (2x2 spread); 11 = a
    // tight end in-line on side te_side (+1 left: he replaces receiver 1; -1 right: receiver 2);
    // 12 = a second tight end in-line on the other side (the other slot); 21 = a fullback in the
    // other slot's place, offset behind the guard on the side away from the tight end. 13 = 12 plus
    // a wing tight end (a yard off the line outside the tight end) in the #1's place on his side;
    // 22 = 21 plus that wing (Rob 2026-11-19).
    int personnel = 10;
    // The defence's package (rulebook section 30); Auto = the old rule.
    DefPackage package = DefPackage::Auto;
    // 11 personnel: the tight end flexed out into the slot (a detached Y, rulebook section 30) instead
    // of in-line.
    bool te_flex = false;
    // Under centre (QB realism step 2; passes only): the QB takes the snap from the centre 1.4 yd deep
    // and drops (3 / 5 / 7 steps) instead of catching the shotgun snap 5 yd deep. Designed runs and
    // concepts with their own set time (the bubble, the RB screen) stay in the gun.
    bool under_center = false;
    // Pre-snap motion (Rob 2026-11-19; 10 and 11 personnel, passes): the slot away from the tight
    // end (the right slot in 10) is in motion at the snap.
    bool motion = false;
    // A QB sneak (Rob 2026-11-19; run must be the dive): under center, the QB keeps it straight
    // ahead behind the centre a tenth of a second after the snap.
    bool sneak = false;
    // Option plays on inside zone (Rob 2026-11-19; rulebook section 17, *Options*): zone_read - the
    // QB reads the backside end at the mesh and keeps it if he crashes; rpo - a bubble tag on the
    // backside slot, and the QB reads the defender over him: if he fits the run, the QB throws it.
    bool zone_read = false;
    bool rpo = false;
    int lapses = 0;                // consistency (Game): players who lapsed on this snap (logged; their ratings carry it)
    bool big_moment = false;       // consistency (Game): clutch applied to this snap
    // A tight end or fullback staying in to block on a dropback (section 22): -1 the AI's rule (only
    // against an all-out pressure look: nobody deep), 0 never, 1 whenever he isn't the first read.
    int stay_in = -1;
    int te_side = -1;
    LinemanRatings te_block = LinemanRatings::overall(72, 115); // the tight ends as blockers (and their weight)
    LinemanRatings fb_block = LinemanRatings::overall(72, 112); // the fullback as a blocker (and his weight)
    // The defence matches personnel: a linebacker replaces the nickel across from a tight end or a
    // fullback (11: nickel, 12 / 21: base). backers[0] is the left one (defender 2), [1] the right (3).
    std::array<SkillRatings, 2> backers{linebacker_ratings(), linebacker_ratings()};
    Scalar disguise = Scalar(0.3); // chance a single-high call shows two-high before the snap (a two-high call shows single-high: x0.5)
    // More disguise (Rob 2026-11-20): the mug look - a single mug (the Mike alone) or a double mug
    // (two) walked up into the A gaps showing pressure; who comes depends on the call (coverage.cpp);
    // press_bail - Cover 3's corners show press and bail to their thirds at the snap.
    MugLook mug = MugLook::None;
    Exotic exotic = Exotic::None;  // a rusher in coverage (passes only: on a run the call is off)
    // Coaching (Game; section 28): the offence's game plan edge on the QB's chance to spot a disguise,
    // and the defence's disguise quality (0..1, 0.5 average) from its plan.
    Scalar plan_presnap = 0;
    Scalar disguise_quality = Scalar(0.5);
    bool press_bail = false;
    EyesStart eyes = EyesStart::Auto; // the offense's pre-snap choice: where the QB starts his eyes
    bool classic_qb = false;       // the old QB (fixed progression, falling window bar) instead of the read engine
    Protection protection = Protection::Auto;
    // The offense's protection menu (Rob 2026-11-20): with Auto, the AI calls from every protection
    // (Slide, BOB, Seven, Max and the scan and chip tags) by the look, the concept and the situation;
    // off, Auto is Jet or the half slide only.
    bool protection_menu = false;
    bool width_by_group = true;    // width while standing (player capsules): the upright circle by position group
    int scan = -1;                 // the back's scan tag: -1 the AI's call, 0 no, 1 yes
    int chip = -1;                 // the back's chip tag: -1 the AI's call, 0 no, 1 yes
    // Four-man rush games and simulated pressure (13 7, 8; the call sheet sets them):
    bool stunt = false;            // a four-man game on one side (stunt_kind)
    StuntKind stunt_kind = StuntKind::Tex;
    Front front = Front::Even;     // the line's alignment
    int slant = 0;                 // the line slants a gap at the snap: +1 toward the left (+y), -1 right, 0 none
    bool creeper = false;          // Cover 3 / 3 Match only: the Mike rushes the B gap, the end on his side drops
    int down = 0;                  // the situation (0 = unknown, e.g. drills): down and yards to go
    int to_go = 0;
    bool fouls = false;            // officials on the field: players can foul (games; off in drills and tuners)
    FoulRates foul_rates;

    // 11-on-11 (stage 3): a five-man line (LT LG C RG RT) against a four-man rush (DE DT DT DE).
    // The pass clock is then only a safety net; the rush decides how long the QB has.
    bool full_line = false;
    std::array<LinemanRatings, 5> line{LinemanRatings::tackle(75), LinemanRatings::overall(75, 142), LinemanRatings::overall(75, 138),
                                       LinemanRatings::overall(75, 142), LinemanRatings::tackle(75)};
    std::array<LinemanRatings, 4> rush{LinemanRatings::edge_rusher(75), LinemanRatings::overall(75, 135),
                                       LinemanRatings::overall(75, 135), LinemanRatings::edge_rusher(75)};
};

// #89 G: the chance a player busts his assignment this play by his scheme discipline (passplay.cpp).
Scalar scheme_bust_odds(int scheme);

// Build stage 1: one 7-on-7 passing play (QB + 5 receivers vs 7 defenders, no line). The
// offense attacks +x from a line of scrimmage at x = 0. Receivers run their routes, defenders
// play man or zone off what they *see* (with a reaction lag set by anticipation), the QB reads his
// progression (or the human taps a receiver's button), the 3D ball flies, and the sim decides
// catch, drop, breakup or interception, then the run after the catch until he's tackled (the
// stage 2 contact system: misses, arm tackles, wraps, broken tackles, hits, fumbles).
//
// Human controls: before the throw you are the QB (stick moves in the pocket; A/B/X/Y/RB
// throws to that receiver: tap = bullet, hold LT (kButtonSixth) = touch, hold RT (Sprint) = lob;
// his eyes start where he chose before the snap - PassSetup::eyes - and stay there until he
// starts his throw; defenders read them). After a catch you drive the carrier.
class PassPlay {
public:
    explicit PassPlay(const PassSetup& setup);
    // A copy of the play as it stands (the presentation's look-ahead: runs it a moment ahead to learn each body's
    // path; the copy never feeds back). Same state, same random stream: given the same inputs it plays on exactly.
    std::unique_ptr<PassPlay> clone() const;

    // `human` drives the offence (the QB, then the carrier); `defence` drives the user's defender
    // (control_defender; rulebook 38).
    void step(const Input* human = nullptr, const Input* defence = nullptr);
    PassReport run();

    // User defence (rulebook 38). A human drives one defender - any of the eleven: the back seven or
    // the four rushers - picked before the first step. Until he touches the stick (or presses dive or
    // a ball button) the defender plays his own job (autopilot); from then on he's the human's for the
    // snap and his job is left undone. In play, B switches to the defender nearest the ball; for
    // `takeover` seconds after a switch the stick doesn't take him yet (0: at once) - time to find
    // him. X dives at the ball carrier (or the QB in his drop); with the ball in the air Y goes for
    // the interception, X swats it and A hits the receiver as it gets there (#112). RT sprints.
    void control_defender(BodyId id, Scalar takeover = 0);
    BodyId user_defender() const { return user_def_; }
    bool user_live() const { return user_live_; }
    bool user_waiting() const { return user_def_ != kNoBody && static_cast<int>(w_.tick()) < user_wait_until_; }
    // Picking him (front ends, pre-snap): the eleven defenders left to right as the defence looks
    // at the offence (-y first), the next one in that line, the nearest in a direction (field
    // coordinates) from `from`, and the default - the middle linebacker.
    std::vector<BodyId> defence_bodies() const;
    BodyId next_defender(BodyId from, int step = 1) const;
    BodyId defender_toward(BodyId from, Vec2 dir) const;
    BodyId default_user_defender() const;
    // The defender nearest the ball (the landing spot while it's in the air, else whoever has it),
    // not `except` and not on the ground; `except` if there's nobody else.
    BodyId nearest_to_ball(BodyId except) const;

    bool over() const { return phase_ == PlayPhase::Over; }
    PlayPhase phase() const { return phase_; }
    const PassReport& report() const { return report_; }
    // The play's moments so far, in order (#110 layer A; events.h). Empty in fast mode.
    const std::vector<PlayEvent>& events() const { return events_; }
    // Receiver i's man-or-zone read (#89 A, tests): 1 man, 0 zone, -1 not read yet.
    int receiver_read(int i) const { return rcv_mz_[std::size_t(i)] ? (rcv_man_[std::size_t(i)] ? 1 : 0) : -1; }
    const PassSetup& setup() const { return setup_; }
    const PassConcept& pass_concept() const;

    const World& world() const { return w_; }
    const Ball& ball() const { return ball_; }
    // The tackled carrier's fall forward (m, the ball ahead of his hips; 0 until he's down) and who
    // he is - presentation pitches his body forward by it.
    Scalar fall_forward() const { return fall_x_; }
    BodyId carrier() const { return carrier_; }
    const ContactSystem* contact() const { return contact_.get(); }
    BodyId qb() const { return qb_; }
    BodyId receiver(int i) const { return receivers_[static_cast<std::size_t>(i)]; }
    BodyId defender(int i) const { return defenders_[static_cast<std::size_t>(i)]; }
    bool full_line() const { return setup_.full_line; }
    // Receiver the defender is on right now (a man or match lock, else his zone match), -1 none.
    int zone_match(int defender) const;
    Job job(int defender) const { return roles_[static_cast<std::size_t>(defender)].job; }
    int man_of(int defender) const { return man_[static_cast<std::size_t>(defender)]; } // his man in a man call, -1 none
    // Where a defender is heading before the throw (debug views).
    Vec2 coverage_target(int defender) const;
    // Nearest defender to where receiver i is heading (m): how open he is.
    Scalar separation(int i) const { return separation_of(i); }
    BodyId lineman(int i) const { return ol_[static_cast<std::size_t>(i)]; }
    // The blitz pickups standing now (tests): who blocks, the back or not, and the ratings he blocks with.
    struct PickupView { BodyId blocker; bool back; LinemanRatings ratings; };
    std::vector<PickupView> pickup_views() const;
    int tight_end() const { return te_; } // receiver index of the in-line tight end, -1 none
    int second_tight_end() const { return te2_; } // 12 personnel: the other in-line tight end
    int fullback() const { return fb_; }          // 21 / 22 personnel: the fullback's receiver index
    int wing() const { return wing_; }            // 13 / 22 personnel: the wing tight end's receiver index
    int flexed_tight_end() const { return flex_; } // 11 personnel, flexed: the tight end's receiver index in the slot
    bool stays_in(int i) const { return stay_in_[static_cast<std::size_t>(i)]; } // blocking on a pass
    // Not a target: the back picking up a blitzer, or a tight end / fullback staying in.
    bool blocking(int i) const { return (i == 4 && back_blocking_) || (i >= 0 && i < 5 && stay_in_[static_cast<std::size_t>(i)]); }
    bool kept_in_edge(Vec2 at) const; // a free kept-in tight end / fullback owns this blitzer (outside him, on his side)
    int motion() const { return motion_; }        // the receiver in motion, -1 none
    bool linebacker(int d) const { return d >= 0 && d < 7 && lb_[std::size_t(d)]; } // a base-package linebacker in a nickel's place
    // The route receiver i runs (the concept's, or the tight end's substitute).
    Route route_of(int i) const;
    Scalar depth_of(int i) const; // the play's depth for his route (yd; 0 = the route's own)
    std::uint8_t drawn_of(int i) const; // the play's drawn options for his route (kDrawnSit, kDrawnRecheck; F6)
    void build_path(int i, Vec2 spot);
    BodyId rusher(int i) const { return dl_[static_cast<std::size_t>(i)]; }
    // The body a human drives right now: the QB, then the ball carrier.
    BodyId human_body() const;
    // Where the ball is coming down (valid while it's in the air).
    Vec3 ball_target() const { return ball_target_; }
    Vec2 intended() const { return intended_; } // where the QB meant to put it (before placement error)
    bool throwing() const { return release_ticks_ > 0; } // in the throwing motion
    // For the game's QB animation (read only): ticks until the ball leaves his hand (0: not throwing), and whether
    // this snap is from under centre (his 3 / 5 / 7-step drop) rather than the gun.
    int release_ticks() const { return release_ticks_; }
    bool under_center() const { return uc_; }
    // What the QB sees of receiver i right now (calibration and AI): out of his break yet,
    // the window he'll have when the ball arrives (m), and how far the throw would be (m).
    bool ready(int i) const { return route_ready(i); }
    Scalar window(int i) const { return window_of(i); }
    Scalar throw_distance(int i) const;
    // Where the QB is looking (a spot on the field): the AI's current read, a human's pre-snap choice.
    Vec2 eye_spot() const { return eye_spot_; }
    // The read engine's pre-snap plan (play art): the designated first read (receiver index, -1 on
    // a run or the classic QB), the side (+1 left), the shell he sees and a one-line description.
    int first_read() const { return first_read_; }
    // The protection (13 4): the call, the Mike the centre named (defender index), the slide side.
    Protection protection_call() const { return prot_; }
    int declared_mike() const { return mike_; }
    int slide_side() const { return slide_; }
    int stunt_side() const { return stunt_side_; } // the Tex stunt's side (+1 left), 0 none
    // Gap runs: how the kick resolved - bits 0-1 the back's key (0 in, 1 out, 2 bounce), 4 logged,
    // 8 piled up, 16 the end spilled (debug views and tuning).
    int gap_read() const { return gap_key_ | (log_ ? 4 : 0) | (piled_ ? 8 : 0) | (spill_ ? 16 : 0); }
    int read_side() const { return read_side_; }
    Shell shell_read() const { return shell_read_; }
    LineLook line_look() const;
    std::string read_plan() const;
    // A back-seven defender rushing the QB on this play (blitz), and who picked him up (-1 nobody,
    // 0..4 = lineman, 5 = the back).
    bool blitzing(int defender) const { return roles_[static_cast<std::size_t>(defender)].job == Job::Blitz; }
    int picked_up_by(int defender) const;
    bool blitzer_free(int i) const;
    // Runs: a back-seven defender's fit (0 none, 1 gap, 2 force, 3 alley) and his gap (yards across;
    // only for a gap fit), assigned at the snap.
    int run_fit(int defender) const { return static_cast<int>(fit_[static_cast<std::size_t>(defender)]); }
    // His assigned gap (his aim less this play's precision error, #184 item 47).
    Scalar run_gap(int defender) const { return (gap_y_[static_cast<std::size_t>(defender)] - fit_err_[static_cast<std::size_t>(defender)]) / kMetresPerYard; }
    std::array<Scalar, 7> fit_err_{}; // #184 item 47: his run fit's error this play

    std::uint64_t hash() const;

private:
    // #110: records this step's moments (events_, full mode only) and the play's description (report_, always).
    void log_events();
    void add_event(PlayEventKind k, BodyId actor, BodyId other, Vec2 at, int value = 0, int side = -1);
    enum class Leverage : std::uint8_t { None, Cushion, UnderOutside, UnderInside, Over, Drive, Soft, Trail };
    // A man defender's technique state (reports/NFL man coverage technique.md).
    enum class ManPhase : std::uint8_t { Read, Pedal, Turn, Run };
    struct ManTech {
        bool press = false;      // aligned in press
        Scalar cushion0 = 0;     // depth off his man at the snap (m)
        bool contested = false;  // the jam has been decided
        ManPhase phase = ManPhase::Read;
        int phase_until = 0;     // tick the current transition ends
        int slow_until = 0;      // whiffed the jam: beaten off the line until this tick
        int break_tick = -1;     // when he saw his man break
        int react_until = -1;    // still running the old line until this tick
        Vec2 react_from, react_vel; // the line he's still on
        Vec2 dir;                // his man's heading as he last read it
        // #184 item 67: his miss off the call's ideal spot - rolled at the release and at each break, eased in over 0.3 s.
        Vec2 miss_to, miss_now;
        bool miss_rolled = false;
        // Rubs: traffic between him and his man.
        int rub_side = 0;        // +1 going over the crossing (deeper), -1 under, 0 no read
        int rub_until = 0;       // the over/under path lasts until this tick
        int rub_look_until = 0;  // already looked for crossers (seen or missed) until this tick
        int pick_until = 0;      // already rolled against this traffic until this tick
        bool bracketed = false;  // his man is doubled: play trail / outside, the help has the rest
    };
    struct Role {
        Job job = Job::Man;
        Scalar side = 0;       // +1 left (+y), -1 right, 0 middle
        Vec2 landmark;         // where his drop takes him (m)
        Scalar y_min = 0, y_max = 0;
        Scalar carry = 0;      // depth (m) to which he'll carry a vertical before handing it on
    };

    Input qb_ai();
    Input pocket_move(Scalar depth_yards);
    bool dropped_ = false; // the AI QB has reached his drop's spot (pocket_move brakes into it the first time)
    Input human_drop();    // your QB's drop until you take the stick (rulebook 38, "Your drop")
    bool took_stick_ = false; // you've moved the stick since the snap: the drop is yours from here
    // The read engine (qbread.cpp).
    Input read_qb_ai();
    void presnap_read();
    int read_receiver(int slot) const;
    int read_key(ReadKey k, int side, int lag) const;
    Vec2 catch_spot(int i) const;
    int step_choice(const ReadStep& s, int lag, bool& trigger);
    bool read_veto(int i, Scalar extra);
    void reidentify(Scalar t, Scalar set);
    void start_step(Scalar at);
    bool uc_ = false;                  // under centre this play (a pass with no set time of its own)
    Scalar snap_time() const { return uc_ ? kUcSnapTime : kGunSnapTime; }
    Vec2 launch_point() const; // where the rush and the line play to (his set spot on an under-centre drop)
    Scalar set_time(const PassConcept& c) const; // when the drop ends and he reads, the fake included
    // Route conversions (routes.cpp, 12 3.2-3.4).
    void convert_routes();
    void routes_to_sticks();
    Scalar time_to_break(int i) const;
    std::array<std::uint8_t, 5> converted_{}; // conversions done per receiver
    std::array<std::uint8_t, 5> rcv_mz_{};    // his man / zone read: 0 not yet, 1 read, 2 re-checked
    std::array<bool, 5> rcv_man_{};
    int choose_side();
    Input receiver_ai(int i);
    void pin_lean(int i, Input& in) const; // #89 T3-29: the squeeze rides him toward his sideline
    Scalar place_tight() const;            // the QB's placement against a contest (kPlaceTight)
    Input defender_ai(int i);
    void setup_coverage(Vec2 (&spots)[7]);
    void read_coverage();
    void man_technique();
    void assign_zone_matches();
    Vec2 lock_target(int i, int lag) const;
    Scalar eye_follow(int i) const; // #98: how far he follows the QB's eyes, by play recognition (x1 at 75)
    Scalar zone_slack(int i) const; // #112: how far past his area's edge a zone player reaches (m)
    static bool zone_leverage_job(Job j); // #112: curl-flat and apex - leverage rules, not the generic zone pieces
    Vec2 deep_target(int i, int lag) const;
    Vec2 zone_target(int i, int lag) const;
    Vec2 anchor(int i, int lag) const;               // a zone player's landmark as the routes declare (+ his error, #184 item 47)
    Vec2 anchor_raw(int i, int lag) const;
    std::array<Vec2, 7> landmark_err_{};             // #184 items 47, 49: his landmark's error this play, and a freelancer's cheat
    int number(Scalar side, int n, int lag) const; // receiver index of #n to a side, -1 none
    Scalar side_of(int k, int lag) const;           // which side receiver k counts on
    Release stem(int k, int lag) const;
    bool going_deep(int k, int lag, Scalar depth) const;
    Vec2 seen_vel(BodyId id, int lag) const;
    void throw_to(int target, ThrowType type, bool throw_away = false);
    void release();
    void resolve_ball();
    void after_step();
    void check_fouls();             // live-ball fouls this tick (holding downfield, run holding)
    void flag_offense(Foul f, int by = -1)
    {
        if (report_.off_foul == Foul::None) report_.off_foul = f, report_.off_foul_by = by;
    }
    void flag_defense(Foul f, int by = -1)
    {
        if (report_.def_foul == Foul::None) report_.def_foul = f, report_.def_foul_by = by;
    }
    void end(PassOutcome o);
    Scalar separation_of(int i) const;
    Scalar separation_seen(int i) const; // separation_of as the QB judges it: without a defender he didn't see
    BodyId unseen_for(int i) const;      // on a blind step, the help defender in receiver i's lane he misses
    Scalar receiver_quality(int i) const; // #34: getting open and winning the ball, 0..1 (qbread.cpp)
    Scalar edge_need(int k) const;        // #34 step 4: edge rusher k's mismatch over his tackle (protect.cpp)
    Scalar corner_quality(int d) const;   // #34: a cover man's, 0..1
    Scalar window_of(int i) const;
    bool route_ready(int i) const;
    void line_inputs(std::vector<BodyInput>& frame);
    void protection();
    void pick_up(BodyId blocker, int defender, bool back, const LinemanRatings* ratings = nullptr);
    void stay_in_inputs(std::vector<BodyInput>& frame); // the tight end or fullback staying in to block
    void setup_stay_in_and_motion();
    void second_level_walls();           // blockers walling off back-seven defenders (runs, screens)
    void setup_screen();                 // screens and RPOs (Rob 2026-11-19)
    void screen_inputs(std::vector<BodyInput>& frame);
    std::array<bool, 5> stalk_{};        // a receiver stalk-blocking on a pass (a screen)
    std::array<bool, 5> escort_{};       // a lineman released to lead a screen
    int screen_rcv_ = -1;                // the screen's receiver (the bubble on the read side, the back)
    bool screen_thrown_ = false;         // the ball went to the screen: the line holds its blocks
    int rpo_rcv_ = -1;                   // an RPO's bubble receiver
    int rpo_key_ = -1;                   // ... and the defender the QB reads (the one over him)
    Vec2 rpo_key_start_;
    bool option_read_ = false;           // the mesh read is done
    Scalar keep_side_ = 0;               // a QB keep: the side he takes it (the backside)
    int keep_fooled_until_ = 0;          // ... and the crashing end is still on the back until then (tick)
    void setup_option();
    bool option_mesh();                  // at the mesh: true if the QB kept it or threw
    Vec2 escort_spot_[5];
    bool held_by_blocker(BodyId rusher) const;
    std::vector<BodyId> rush_bodies() const;
    Input blitz_input(int i);
    void set_eyes(Vec2 spot) { eye_spot_ = spot; }
    Vec2 seen_eyes(int lag) const;
    void rubs(int i, int k, int lag);
    void squeeze(int i, int k, const ManTech& m, int tick); // #89 T3-28/29
    bool is_run() const { return setup_.run >= 0; }
    Input run_qb_ai();
    Input run_back_ai();
    Vec2 run_direction();
    void start_carry(BodyId carrier, const SkillRatings& rr);
    // #184 items 2, 28: a man's top reach at the catch point - standing reach + his jump x his timing (ball tracking: 95
    // / 85 / 70 / 55%; a dropped lineman's anticipation).
    Scalar reach_top(BodyId id) const;
    std::array<bool, 7> fail_lunge_{}, fail_pbu_{}; // #184 item 143: a missed pick / a failed break-up this play
    void scramble();
    void check_rush();
    void sample_pocket();
    Scalar nearest_free_rusher() const;
    Scalar nearest_rusher() const;      // any rusher on his feet, blocked or not (the pocket closing; Rob 2026-11-22)
    // Heat (rulebook 14, "Heat", Rob 2026-12-04): how crowded the QB is, 0..1, from every rusher's proximity - from
    // kHeatFar in to kHeatFull, half for a man still engaged with a blocker, half again beside or behind him - combined
    // as 1 - product(1 - h). heat() is the field; felt_heat() is what it costs him (x his pocket presence: half at 95).
    Scalar heat() const;
    Scalar felt_heat() const;
    bool heat_panic() const;            // the read engine's pressure: felt heat past his progressions' bar
    Vec2 predict_route(int i, Scalar t) const;
    Vec2 seen(BodyId id, int lag) const;
    int defender_lag(int i) const;
    Scalar rng01() { return w_.rng().next_unit(); }
    Scalar normal();

    PassSetup setup_;
    World w_;
    Ball ball_;
    BodyId qb_ = 0;
    std::array<BodyId, 5> receivers_{};
    std::array<BodyId, 7> defenders_{};
    std::array<std::vector<Vec2>, 5> paths_;   // route waypoints per receiver
    std::array<int, 5> waypoint_{};
    std::array<int, 7> man_{};                  // man assignment (receiver index), -1 = zone
    std::array<Role, 7> roles_{};
    std::array<int, 7> lock_{};                 // receiver he's locked on by his read (man/match), -1
    std::array<Leverage, 7> lever_{};
    std::array<Release, 7> read_{};             // latched read of his key (palms)
    std::array<int, 7> zone_match_{};           // zone defender -> receiver he's matched on, -1 none
    std::array<int, 7> prev_lock_{};            // last tick's locks and zone matches: reads stick
    std::array<Leverage, 7> prev_lever_{};
    std::array<int, 7> prev_match_{};
    // #112 hand-offs: a receiver passed from one zone defender to the next. Late: the new man picks him up from this
    // tick; bust: the passer keeps him (to hand_bust_until_, receiver hand_bust_k_) and his own area goes empty;
    // hand_cool_: a receiver's next hand-off rolls from this tick (a match that flickers rolls once).
    std::array<int, 7> hand_late_until_{};
    std::array<int, 7> hand_bust_until_{};
    std::array<int, 7> hand_bust_k_{};
    std::array<int, 5> hand_cool_{};
    void roll_handoffs();
    std::array<Vec2, 7> prev_target_{};         // where each defender was heading last tick
    std::array<Vec2, 7> target_vel_{};          // and how fast that spot is moving (smoothed)
    std::array<Vec2, 5> start_{};               // receivers' pre-snap spots (m)
    Scalar lean_ = 1;                           // cover 3 post safety's 60/40 lean
    Scalar strong_ = 1;                         // the formation's strength (+1 left), as the defence reads it
    Scalar rot_ = -1;                           // the side the call leans to (+1 left)
    bool disguised_ = false;                    // single-high call shown as two-high pre-snap
    std::array<bool, 7> mug_{};                 // walked up into an A gap showing pressure (the mug look)
    std::array<ManTech, 7> man_tech_{};
    std::array<int, 5> jam_until_{};            // receiver held up at the line until this tick
    std::array<int, 5> squeeze_by_{-1, -1, -1, -1, -1}; // #89 T3-28/29: the man defender who has him squeezed (-1 none)
    std::array<bool, 5> pinned_{};                      // #89 T3-29: ... squeezed against the sideline (the pin)
    std::array<int, 5> rode_by_{-1, -1, -1, -1, -1};    // #89 T3-29: the last man to win the squeeze on him ...
    std::array<int, 5> rode_tick_{};                    // ... and when
    std::array<int, 5> squeeze_roll_{};         // ... and the tick of the next contest
    std::array<bool, 32> tried_{};              // body already had his chance at this ball
    std::array<bool, 5> tracking_{};            // receiver has gone for the ball in the air
    std::array<BodyId, 5> ol_{};
    std::array<BodyId, 4> dl_{};
    std::vector<Owned<RushPair>> pairs_;
    bool line_released_ = false;                // blocks let go at the throw
    // Everyone's position over the last half second, for reaction lag.
    std::vector<std::array<Vec2, 32>> trail_;
    int trail_pos_ = 0;

    PlayPhase phase_ = PlayPhase::Dropback;
    BodyId carrier_ = kNoBody;
    Vec3 ball_target_;
    Vec2 throw_from_;                           // where the ball left the QB's hand
    Vec2 intended_;                             // where the QB meant to put it (before placement error)
    int throw_tick_ = -1;
    int read_index_ = 0;   // QB AI: which progression receiver he's looking at
    int read_ticks_ = 0;   // and for how long
    bool read_opened_ = false; // chose which side to start his reads on
    // Read engine state.
    Shell shell_shown_ = Shell::Closed, shell_played_ = Shell::Closed, shell_read_ = Shell::Closed;
    int read_side_ = 1;          // +1: the read starts on the left (A/B) side
    int first_read_ = -1;
    int star_ = -1;              // his star receiver this play (QB realism Q3), -1 none
    Scalar covered_seen_ = -1;   // when he first saw this read open-time pass with no window (QB realism Q2)
    int covered_rcv_ = -1;       // ... the receiver he saw covered (#98: the one he may pump at)
    bool fooled_ = false;        // reading the shown shell of a disguise
    bool never_reid_ = false;    // ... and won't see the rotation
    Scalar move_time_ = -1;      // when a pre-snap deep defender had moved 3 yd (the rotation)
    bool man_read_ = false;      // his man/zone read
    bool mz_done_ = false;
    int step_ = 0;               // current step
    int steps_used_ = 0;
    Scalar step_start_ = 0;      // the step starts (after the switch)
    Scalar step_noise_ = 0;      // his misjudgement of windows on this step (m)
    bool mirror_ = false;        // a designed-side concept run to the other side's star (#34 round 2)
    bool star_side_ = false;     // one #1 is clearly the better receiver: the designed-side concept goes to him whatever the look
    int nickel_slot_ = 2;        // the nickel package's defensive back: slot 2 or 3 (#34 step 2b)
    bool blind_ = false;         // this step he misses the help in a receiver's throwing lane (#34 fix pass: decisions)
    BodyId jumper_ = kNoBody;    // ... and he was still unseen when the ball went: he jumps the throw
    int jump_ticks_ = -1;        // ball ticks until the ball passes where he meets its lane (-1: he can't)
    Scalar set_delay_ = 0;       // re-scored the side late in the drop
    bool sticks_defer_ = false;  // 3rd / 4th down: he looks past short steps early
    std::array<int, 2> cb1_{-1, -1}; // the defender over #1, left and right, at the snap
    std::array<Vec2, 7> snap_def_{}; // defenders' pre-snap spots
    Scalar read_noise_ = 0;    // his misjudgement of the current read's window (m)
    Scalar hole_y_ = 0;        // runs: the hole the back has chosen (m)
    bool hole_read_ = false;
    int hole_tick_ = 0;        // next re-read of the hole
    std::array<Scalar, 5> hole_misread_{}; // his misjudgement of each lane's room this play (m)
    std::array<int, 7> walled_until_{};  // runs: back-seven defender held up by a block until this tick (0 = free)
    std::array<bool, 7> walled_rolled_{};
    std::array<bool, 4> run_hold_checked_{}; // runs: this pair's beaten blocker has had his chance to grab
    std::array<int, 5> cov_close_{-1, -1, -1, -1, -1}; // the defender who was on each receiver downfield (-1 none)
    std::array<bool, 5> cov_checked_{};     // ... and has had his chance to grab him once beaten
    std::array<int, 7> run_seen_{};      // runs: tick each back-seven defender recognises the run (until then he plays pass)
    std::array<Scalar, 7> gap_y_{};      // runs: the gap a defender fits (m across), or a sentinel if none
    // Run fits (docs/research/football-philosophy/11 4.2-4.5): each back-seven defender's job against
    // the run, assigned at the snap from the front and the coverage call.
    enum class RunFit : std::uint8_t { None, Gap, Force, Alley };
    std::array<RunFit, 7> fit_{};
    std::array<Scalar, 7> fit_side_{};   // force / alley: which side (+1 left)
    std::array<Scalar, 4> dl_gap_y_{};   // the line's gaps (m)
    bool misread_ = false;               // the back's last hole choice wasn't the roomiest lane
    // Inside zone blocking (11 6.2-6.6, 8.1): covered linemen zone their man, the centre doubles the
    // play-side tackle with the guard and climbs, the backside tackle cuts off, the backside end is
    // unblocked by design (slow-play, or a crash at the mesh).
    bool zone_scheme_ = false;
    std::array<bool, 4> pair_off_{};     // this pair's lineman is unblocked (the backside end)
    int double_pair_ = -1;               // the pair the centre doubles
    bool center_released_ = true;        // the centre has climbed off the double
    int early_release_tick_ = -1;        // the centre leaves before the double controls him (an error)
    int cutoff_ol_ = -1;                 // the backside tackle cutting off
    int te_ = -1;                        // the tight end's receiver index (11 personnel), -1 none
    int te2_ = -1;                       // 12 personnel: the second tight end
    Scalar back_side_ = -1;              // the back's side on a pass (+1 left; #34 round 3)
    int fb_ = -1;                        // 21 / 22 personnel: the fullback
    int wing_ = -1;                      // 13 / 22 personnel: the wing tight end (in the #1's place on his side)
    int te_lead_ = -1;                   // #89 T2-23: the tight end inserting through the hole on a run (-1 none)
    Scalar throw_place_ = Scalar(0.75);  // the QB's placement on this throw: 0.7 x his accuracy there + 0.3 x anticipation (Rob 2026-12-02)
    int flex_ = -1;                      // 11 personnel, flexed: the tight end in the slot (not in-line: te_ is -1)
    bool big_nickel_ = false;            // defender 2 is the big nickel (a third safety)
    std::array<bool, 5> stay_in_{};      // a tight end or the fullback staying in to block on a pass
    std::array<int, 5> stay_pick_{-1, -1, -1, -1, -1}; // ... and the blitzer he's picked up
    std::array<int, 5> stay_assign_{-1, -1, -1, -1, -1}; // Seven / Max: the threat the count gave him (his man if he comes)
    bool green_rolled_ = false;          // the man defenders on kept-in blockers have decided (rush or stay)
    std::array<bool, 5> stay_helped_{};  // ... he's given his help on the end (one shove)
    std::array<int, 5> stay_help_until_{};
    std::array<int, 5> stay_help_de_{};
    int motion_ = -1;                    // the receiver in motion at the snap
    std::array<bool, 7> lb_{};           // defenders playing as base-package linebackers
    bool inline_te(int i) const { return i >= 0 && (i == te_ || i == te2_); }
    std::array<bool, 5> seals_{};        // runs: this tight end / fullback blocks a second-level man (seal or lead)
    std::array<bool, 5> released_{};     // passes: an in-line tight end is past his outside release
    std::array<int, 7> pa_bite_from_{};   // play-action: when each defender bites on the fake (tick)
    std::array<int, 7> pa_bite_to_{};     // ... and sees it's a pass (tick); 0 = he doesn't bite
    Scalar pa_hole_y_ = 0;               // play-action: where the fake goes (m across)
    std::array<int, 4> pa_read_tick_{};  // play-action: when each defensive lineman reads pass (tick)
    // #98 the pump fake (pump_fake): once a play; the QB's pump lasts until pump_until_ (tick), at pump_rcv_; the
    // defenders who bite play the throw from pump_from_ to pump_to_ (ticks; 0 = he doesn't bite).
    bool pump_done_ = false;
    int pump_rcv_ = -1, pump_until_ = 0;
    std::array<int, 7> pump_from_{}, pump_to_{};
    bool pump_fake(int k);               // the QB pumps at receiver k (if he will): sets the victims; true = he pumped
    void pump_inputs(std::vector<BodyInput>& frame); // the biters break on the faked throw
    // #89 G: this play's busts (rolled once, on their own stream - roll_busts).
    std::array<bool, 5> bust_route_{};   // a receiver who breaks his route short
    // #184 item 151: his route's depth class by the break's actual depth as drawn - under 10 / 10-19 / 20+ yd (0 / 1 / 2).
    int route_class(int i) const;
    int route_class_of(int i) const { return route_class(i); }
    std::array<int, 5> switch_at_{-1, -1, -1, -1, -1}; // #184 item 76: a wrong pre-snap branch switches at this tick
    std::array<bool, 5> switch_to_{};
    std::array<bool, 5> presnap_right_{}, presnap_wrong_set_{}; // #184 item 55: each receiver's pre-snap coverage read
    bool back_ids_ = false;
    // #184 group H: the QB's per-play rolls.
    // #184 items 81, 88, 89: his eyes this play.
    int lock_state_ = 0;         // item 88: 0 not rolled, 1 no lock, 2 will lock, 3 staring (until lock_until_)
    Scalar lock_until_ = 0;
    int early_step_ = -1;        // item 89: the read he leaves early (-1 none rolled yet for this read)
    bool early_now_ = false;
    Scalar eyes_down_until_ = -1; // item 81: his eyes dropped while moving
    bool staring() const { return lock_state_ == 3; }
    void eyes_drop();
    // #184 items 90-93: pressure mode.
    bool in_pressure_ = false;
    bool pressure_picked_ = false;
    Scalar calm_since_ = -1, look_at_ = 0;
    std::array<int, 8> looks_{};
    int n_looks_ = 0, look_i_ = 0, cur_look_end_ = 0;
    int slide_next_ = 0, slide_hold_ = -1, climb_until_ = -1; // #184 item 80: the rated slide
    int arm_judge_ = 0;        // #184 item 100: 0 not rolled, 1 knows his arm, 2 misjudges it this play
    int release_total_ = 0;    // item 110: the windup's length this throw
    bool hit_throw_ = false;   // item 110: hit as the arm came forward
    Scalar heat_swing_ = 0;    // item 77: his felt heat's swing this play (about +-0.15)
    Scalar lane_judge_ = 1;    // item 79: his scramble lane's misjudgment this play (+-10 / 20 / 35 / 50% of the room)
    Scalar sell_swing_ = 0;    // item 111: the fake's swing this play (+-0.05 s)
    int max_steps_ = -1;       // item 87: how many reads he gets to this play (rolled at the first read)
    std::array<std::int8_t, 64> unfelt_{}; // item 78: 0 not rolled, 1 felt, 2 he doesn't feel this rusher (by body id)
    bool unfelt(BodyId id);
    Scalar run_dir_k(Vec2 aim) const; // #184 item 107: the direction he's moving against the throw // #184 item 56: the back IDs his blitzer pre-snap (half his lag skipped)
    Scalar align_full_ = 1; // #184 item 52: the alignment's bite before play recognition
    std::array<bool, 5> bust_ol_{};      // a lineman who misses his pickup
    std::array<bool, 5> sees_blitz_{true, true, true, true, true}; // #184 item 41: the slide's free blocker sees the blitzer (play recognition, once)
    std::array<bool, 5> bust_on_{};      // ... and has broken it short: he runs bust_paths_ (the QB still reads paths_)
    std::array<std::vector<Vec2>, 5> bust_paths_;
    void roll_busts();
    void misalign(Vec2 (&spots)[7]);
    // #89 I: who loafs (receivers 0-4, defenders 5-11, line 12-16, rush 17-20) and who freelances, this play.
    std::array<bool, 21> loaf_{};
    std::array<bool, 7> freelance_{};
    void roll_effort();
    void freelance_pass(const Vec2 (&spots)[7]);
    BodyParams effort(BodyParams p, int who) const;
    bool ol_busted(BodyId b) const;
    Scalar boot_y_ = 0;                  // a bootleg: where the QB rolls out to (m across), 0 none
    std::array<bool, 5> seal_done_{};    // ... he lost his man (slipped): a receiver's stalk from there
    std::array<Owned<RushPair>, 5> seal_pair_; // ... his block once hands lock
    std::array<int, 5> seal_def_{-1, -1, -1, -1, -1};
    std::array<Scalar, 4> dl_start_y_{}; // where each defensive lineman lined up across (m)
    void front_y(Front f, Scalar out[4]) const;  // the front's alignment across (m), strength from the tight end
    void shift_box(Vec2 (&spots)[7]) const;      // the box linebackers shift with the front (yards)
    void front_run_edges(const Scalar dl_y[4]);  // a run's leverage against the front and the slant
    bool end_crash_ = false;             // the unblocked end crashes the mesh instead of slow-playing
    Scalar end_spot_y_ = 0;              // his slow-play spot
    Vec2 start_mike_;                    // where the Mike lined up (has he declared?)
    // The back's key read (11 7.2-7.3): which lane the key defender says, whether he reads it right.
    int key_dl_ = -1;                    // the key: a lineman (index into dl_), -1 none
    bool key_seen_right_ = true;
    int key_wrong_lane_ = 0;             // the lane a misread sends him to (offset index)
    bool committed_ = false;             // he's past his press point: one lane, no more re-reads
    void assign_run_fits();
    void run_pickups();
    bool late_read(int ol);
    void log_stuff();
    // Gap runs (gaprun.cpp; 11 6.8, 8.5-8.7): power, counter, trap with today's five linemen.
    enum class PullKind : std::uint8_t { Wrap, Kick, Trap };
    struct Puller {
        int ol = -1;                     // which lineman pulls
        PullKind kind = PullKind::Wrap;
        int pair = -1;                   // kick / trap: his pair (the defender he blocks)
        bool up = false;                 // turned up into the hole
        int up_tick = -1;
        int lb = -1;                     // wrap: the linebacker he's on
        bool contested = false;          // kick / trap: hands met, the contest is rolled
    };
    bool gap_scheme_ = false;
    RunScheme scheme_ = RunScheme::Dive;
    int run_side_ = 1;                   // +1: the play goes left
    std::array<int, 4> pair_ol_{0, 1, 3, 4}; // the lineman on each defensive lineman
    std::array<Puller, 2> pullers_{};
    int puller_count_ = 0;
    std::array<int, 2> climbers_{-1, -1}; // linemen climbing to linebackers
    std::array<int, 5> pickup_from_{};   // the tick he acts on it (a late read: 0.25 s after he saw him)
    bool hinge_checked_ = false;         // power / trap: the hinge tackle has looked inside (once)
    std::array<int, 5> exchange_pair_{-1, -1, -1, -1, -1}; // a guard's pending exchange: the pair he hands the centre
    bool center_on_pair_ = false;        // the centre took a tackle in an exchange
    std::array<bool, 7> beat_pickup_{};      // runs: he beat his pickup's block (no pickup holds him again)
    std::array<bool, 7> lineman_hold_{}; // runs: a pickup lineman won the contest and has him
    bool pickup_on(int o) const { return pickup_[std::size_t(o)] >= 0 && static_cast<int>(w_.tick()) >= pickup_from_[std::size_t(o)]; }
    std::array<int, 5> pickup_{-1, -1, -1, -1, -1}; // runs: the defender each free lineman has taken (in his gaps, or the Mike he climbed onto)
    int emol_ = -1;                      // the play-side end (index into dl_)
    bool spill_ = false;                 // he spills the puller (wrong-arm) instead of boxing
    bool log_ = false;                   // the kick became a log: the ball goes outside him
    bool piled_ = false;                 // the kick-out piled up: the wrap is blocked, the ball bounces
    int gap_key_ = 0;                    // the back's key: 0 in (the designed hole), 1 out (+2.5 yd), 2 bounce (+5)
    bool trap_squeeze_ = false;          // the trapped lineman read it and squeezed
    Vec2 back_start_;
    void plan_gap_blocks(const RunConcept& rc);
    void setup_gap_pairs();
    void gap_pull_reads();
    void gap_line_inputs(std::vector<BodyInput>& frame);
    void climber_inputs(std::vector<BodyInput>& frame);
    void setup_te_run();
    int seal_target(int i) const;
    void te_seal(std::vector<BodyInput>& frame);
    const LinemanRatings& pair_blocker(std::size_t k) const; // a pair's blocker's ratings (pair_ol_ 5 = the tight end)
    void gap_contests();
    // Pass protection (protect.cpp).
    Protection prot_ = Protection::Jet;
    int slide_ = 0;
    int mike_ = -1;
    int helper_ol_ = 2;                  // the free blocker (the centre in Jet, the slide guard in a half slide)
    int helper_sees_ = 0;
    Scalar back_release_ = 0;            // the back checks (pass sets) until then
    void declare_protection(bool run = false); // run: the Mike callout only
    bool half_slide() const;                     // a half slide, Seven or Max (the half-slide line)
    bool full_slide() const { return prot_ == Protection::SlideL || prot_ == Protection::SlideR; }
    void half_slide_pickups();
    Protection call_protection(int threats, const int per_side[2], int slide, Scalar u); // the AI's call (protection_menu)
    void slide_pickups();                // a full slide's free zone blockers
    void bob_pickups();                  // BOB: the centre on the Mike, the back scanning both sides
    void extra_free_inputs(std::vector<BodyInput>& frame); // a full slide's second free blocker
    void chip_inputs(std::vector<BodyInput>& frame);
    void help_inputs(std::vector<BodyInput>& frame); // spare blockers double-team and catch (protect.cpp)
    std::array<int, 11> helping_{-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1}; // per rusher (0-3 the line, 4-10 defenders): the spare on him
    int back_pair_ = -1;                 // a full slide: the pair the back blocks (the backside end)
    std::array<int, 2> free_ol_{-1, -1}; // a full slide's free zone blockers (the first is helper_ol_)
    bool scan_ = false;
    int chip_side_ = 0;                  // the chip's side (+1 left), 0 none
    int chip_de_ = -1;                   // ... the end he chips (index into dl_)
    bool chip_done_ = false;             // landed or given up
    int chip_force_until_ = -1;          // the chip's shove on the end lasts until this tick
    // Phase A6 (pressure.cpp).
    // The pocket (pocket.cpp).
    Input pocket_ai(Input move, Scalar set, bool steps_done);
    bool maybe_throw_away(bool force = false);
    bool away_would_ground() const;
    bool lane_open(Vec2 spot, Vec2 mid) const; // #184 item 95: would a throw-away now be intentional grounding?
    bool pressure_mode(const ReadStep* cur); // #184 items 90-93: the pressure branch (both QBs); true: he acted or holds
    bool slips_sack(BodyId rusher);
    bool escape_ = false, scramble_ = false;
    Vec2 escape_dir_, scramble_dir_;
    int step_up_tick_ = -1;
    Vec2 carrier_vel_;   // the carrier's last velocity on his feet (where a tackled back falls)
    Scalar fall_x_ = 0;  // the spot is the ball, ahead of his hips when he goes down forward (ContactStats::fall)
    BodyId slipped_ = kNoBody;
    int slipped_until_ = 0;
    std::array<bool, 32> sack_rolled_{};
    std::array<bool, kEffortSlots> linked_prev_{}; // energy: in a block or grip last tick
    std::array<Vec2, kEffortSlots> vel_prev_{};     // #93: each player's velocity last step (his jolts)
    std::array<Scalar, kEffortSlots> jolt_run_{};   // #93: the hit under way (its peak so far; 0 = none)
    void track_effort();
    void tag_roles();                               // report_.roles, at the snap
    void setup_pressure();
    void pressure_inputs(std::vector<BodyInput>& frame);
    void pressure_after_step();
    void sight_routes();
    bool presnap_hot();
    int stunt_side_ = 0, stunt_dt_ = -1, stunt_de_ = -1;
    Scalar stunt_loop_t_ = 0;
    bool stunt_looped_ = false, stunt_passed_ = false, stunt_pick_ = false, stunt_turned_ = false;
    int stunt_pick_ticks_ = 0, stunt_swap_tick_ = -1;
    bool looper_free_ = false;
    // Rushers in coverage (Rob 2026-11-20): the creeper's end, a zone exchange's edge - any of the
    // four can take an underneath zone (pressure.cpp).
    std::array<bool, 4> drop_{};
    std::array<Role, 4> drop_role_{};
    int exchange_dl_ = -1, exchange_def_ = -1; // the zone exchange: the rusher who drops, the defender who blitzes
    Role exchange_role_{};
    bool dropping(int k) const { return k >= 0 && k < 4 && drop_[static_cast<std::size_t>(k)]; }
    int hot_side_ = 0, hot_rcv_ = -1;    // the count's hot side and the hot receiver
    bool qb_knows_hot_ = false;
    int hot_declared_tick_ = -1;         // a hot-side blitzer crossed the line unblocked
    int hot_blitzer_ = -1;               // ... which one
    std::array<bool, 5> sight_rolled_{};
    std::array<bool, 7> shoot_{};        // runs: this snap he shoots his gap (into the backfield) instead of sitting
    int release_ticks_ = 0; // throwing motion under way: ticks until the ball comes out
    int pending_target_ = -1;
    ThrowType pending_type_ = ThrowType::Bullet;
    bool pending_away_ = false;
    std::uint16_t prev_buttons_ = 0;
    int carrier_seek_ = 50;      // the carrier's seeks-contact tendency (#74)
    bool human_now_ = false;     // a human is driving this tick (the AI QB's slide doesn't apply)
    bool human_seen_ = false;    // a button already held on the human's first tick (the snap) isn't a press
    // User defence (rulebook 38).
    BodyId user_def_ = kNoBody;
    bool user_live_ = false;       // the human has taken him over (his job is dropped)
    int user_wait_until_ = 0;      // after a switch: the stick takes him from this tick
    int takeover_ticks_ = 0;
    std::uint16_t user_prev_buttons_ = 0;
    bool user_seen_ = false;       // buttons held on the first tick (the snap) aren't presses
    int user_ball_tick_ = -1;      // the last ball-button press while the ball was in the air
    std::uint8_t user_ball_kind_ = 0; // 1 pick (Y), 2 swat (X), 3 hit (A, #112)
    void user_defence(const Input& in, std::vector<BodyInput>& frame);
    void user_dive();
    void user_ball(BodyId id, Scalar& f_int, Scalar& f_pbu) const;
    Scalar user_hit(BodyId id) const;    // #112: his A at the catch - the knock-loose factor, 0 if he isn't hitting
    void user_hit_after(BodyId receiver); // #112: his hit didn't knock it loose - on his feet, or on the ground from a lunge
    void sack_by(BodyId d);
    Owned<ContactSystem> contact_; // after the catch
    FieldMisread field_misread_;         // #184 item 121: the carrier's misjudgement of each defender this play
    // #110 play events: the list, and what log_events has already seen.
    std::vector<PlayEvent> events_;
    struct EventSeen {
        bool snap = false, fake = false, pressure = false, unblocked = false, off_flag = false, def_flag = false;
        bool carry = false, first_down = false, midfield = false, red_zone = false, crossed = false, over = false;
        ContactWatch contact;
    } seen_;
    // Blitz pickups: the center or the back on a blitzing defender.
    struct Pickup {
        Owned<RushPair> pair;
        int defender;
        bool back;
    };
    std::vector<Pickup> pickups_;
    bool back_blocking_ = false;
    int center_sees_ = 0;                       // tick the center can first react to a blitzer
    // The QB's eyes, and where they were over the last half second (defenders read them late).
    Vec2 eye_spot_;
    std::array<Vec2, 32> eye_trail_{};
    bool look_off_ = false;                     // AI: holds the safety with his eyes before his first read
    Vec2 start_eyes() const;                    // the pre-snap choice as a spot on the field
    PassReport report_;
};

} // namespace fsim
