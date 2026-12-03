#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "footballsim/energy.h"
#include "footballsim/kickplay.h"
#include "footballsim/passplay.h"
#include "footballsim/rng.h"

namespace fsim {

// Every rule the game uses is data (HANDOFF decision 22). Defaults follow the pro rules.
// #93 in-game injuries (docs/design/proposals/93-in-game-injuries.md; rulebook section 42). Every number a placeholder
// to tune. Each man on the field after each scrimmage play: chance 1 - exp(-L) of an injury, L = injury_risk x
// toughness x (contact x his contact load + sprint x his sprint metres / 100); his contact load is the sum over the
// hits he took of (jolt / 4 m/s)^2 + fall x his falls + engage x his engagements (BodyEffort). Toughness: x(1 +
// tough_k x (0.75 - toughness / 99)). Set so the league's rate stays management's 2.6 a team-game (illness aside).
// The body area from the mechanism (a hit or fall: contact_area; a sprint: sprint_area; weights from
// data/health/health.json's type shares), a head only from a hit over concussion_jolt; then the class from that area's
// tier mix (class_share: Minor, Moderate, the rest Serious and up - a head is always a concussion).
enum class BodyArea : std::uint8_t { Head, Neck, Shoulder, Arm, Hand, Torso, Back, Hip, Thigh, Knee, LowerLeg, Ankle, Foot, Bruise };
constexpr int kBodyAreaCount = 14;
const char* to_string(BodyArea a); // management's part names ("head", "lower leg", ...; a bruise is "any")
enum class InjuryClass : std::uint8_t { Minor, Moderate, Serious, Concussion };
const char* to_string(InjuryClass c);
struct InjuryRules {
    bool on = true;
    Scalar contact = Scalar(0.0041), fall = Scalar(0.35), engage = Scalar(0.08), sprint = Scalar(0.0097);
    Scalar tough_k = Scalar(1.2);
    Scalar concussion_jolt = Scalar(2);
    // Area weights (BodyArea order). Contact: concussion 7 (only over concussion_jolt), neck 2, shoulder 4.5, arm and
    // elbow 1.2, hand 4.5, chest, ribs and core 2.9, back and spine 3.3, hip pointer 3, knee 13, ankle 13.5, foot and toe
    // 1.7, a bruise 16. A sprint: the hamstring and quad 15, groin 5.5, calf and Achilles 3.6, the foot 0.4.
    std::array<Scalar, kBodyAreaCount> contact_area{Scalar(7), Scalar(2), Scalar(4.5), Scalar(1.2), Scalar(4.5), Scalar(2.9), Scalar(3.3),
                                                     Scalar(3), Scalar(0), Scalar(13), Scalar(0), Scalar(13.5), Scalar(1.7), Scalar(16)};
    std::array<Scalar, kBodyAreaCount> sprint_area{Scalar(0), Scalar(0), Scalar(0), Scalar(0), Scalar(0), Scalar(0), Scalar(0),
                                                    Scalar(5.5), Scalar(15), Scalar(0), Scalar(3.6), Scalar(0), Scalar(0.4), Scalar(0)};
    // The class by area (Minor, Moderate; the rest Serious and up), from health.json's games-out tiers.
    std::array<std::array<Scalar, 2>, kBodyAreaCount> class_share{{{Scalar(0), Scalar(0)},       // head: always a concussion
                                                                   {Scalar(0.95), Scalar(0)},    // neck
                                                                   {Scalar(0.41), Scalar(0.32)}, // shoulder
                                                                   {Scalar(0.3), Scalar(0.4)},   // arm and elbow
                                                                   {Scalar(0.75), Scalar(0.25)}, // hand
                                                                   {Scalar(0.5), Scalar(0.25)},  // torso
                                                                   {Scalar(0.8), Scalar(0.14)},  // back
                                                                   {Scalar(0.74), Scalar(0.26)}, // hip
                                                                   {Scalar(0.48), Scalar(0.37)}, // thigh
                                                                   {Scalar(0.48), Scalar(0.24)}, // knee
                                                                   {Scalar(0.46), Scalar(0.21)}, // lower leg
                                                                   {Scalar(0.5), Scalar(0.31)},  // ankle
                                                                   {Scalar(0.3), Scalar(0.2)},   // foot
                                                                   {Scalar(1), Scalar(0)}}};     // a bruise
    // The medical tent (proposal point 4): a Minor is back after minor_out game plays (a range); a Moderate gets the
    // doctor's read after moderate_read plays, cleared with chance moderate_cleared; Serious and up and every
    // concussion are out for the game. Going back in (point 5): the head coach sends him with chance return_minor /
    // return_moderate + return_aggr x (aggression - 50) / 50.
    std::array<int, 2> minor_out{4, 14};
    std::array<int, 2> moderate_read{18, 36};
    Scalar moderate_cleared = Scalar(0.5);
    Scalar return_minor = Scalar(0.85), return_moderate = Scalar(0.55), return_aggr = Scalar(0.25);
    // Playing hurt: the ratings his injury touches down by dip (Minor, Moderate) x (1.25 - 0.75 x toughness / 99)
    // points - a leg: speed and the movement ratings and his moving skills; an upper body: hands, blocking, tackling and
    // strength; a trunk (neck, torso, back, hip): half of both. Aggravation (point 5b): #33's chance a game (aggravate:
    // Minor, Moderate) spread over snaps_per_game snaps, rolled each snap he plays hurt.
    std::array<int, 2> dip{4, 8};
    std::array<Scalar, 2> aggravate{Scalar(0.2), Scalar(0.35)};
    Scalar snaps_per_game = 62;
};

// #90 momentum (docs/design/proposals/90-momentum.md; rulebook section 43). Every number a placeholder to tune. One
// meter a game, -100 (away rolling) to +100 (home rolling). Each play's events push it (points to the side that made
// the play, or to the other side for a mistake; the tables in momentum.cpp) x scale, x the crowd (a side's good plays
// x(1 + home_good x crowd) at home, x(1 - away_good x crowd) away; its mistakes x(1 - home_bad x crowd) at home,
// x(1 + away_bad x crowd) away), x the score and the clock (close and late up to x close_late; a blowout x blowout;
// the trailing side's good plays x trailing) and x the leader who made it (up to x leader at leadership 20, from 12).
// A push outward counts x(1 - outward x |meter| / 100); every snap it fades by fade_mid + fade_top x (|meter| / 100)^2;
// halftime takes it halfway back. Levels by |meter| (cuts); a level L moves the listed ratings L points (with it up,
// against it down), each man's share: with it x(1 - steady x (consistency - 10) / 10); against it also x(1 - lead x
// (leadership - 10) / 10) x(1 - resist x (resilience - 10) / 10), the product at least floor. Against it: lapses
// x(1 + lapse_k x level) and the side's live-ball fouls x(1 + foul_k x level). A timeout (the side it's against, level
// 3 and up, with timeout_chance a snap while it keeps one) knocks it back one level.
struct MomentumRules {
    bool on = true;
    Scalar scale = Scalar(0.9);
    Scalar home_good = Scalar(0.25), away_good = Scalar(0.10), home_bad = Scalar(0.20), away_bad = Scalar(0.20);
    Scalar close_late = Scalar(1.5), blowout = Scalar(0.4), trailing = Scalar(1.15);
    Scalar leader = Scalar(0.2);
    Scalar outward = Scalar(0.75), fade_mid = Scalar(0.03), fade_top = Scalar(0.15);
    std::array<Scalar, 5> cuts{Scalar(11), Scalar(20), Scalar(27), Scalar(34), Scalar(41)};
    Scalar steady = Scalar(0.3), lead = Scalar(0.5), resist = Scalar(0.3), floor = Scalar(0.3);
    Scalar lapse_k = Scalar(0.15), foul_k = Scalar(0.05);
    Scalar timeout_chance = Scalar(0.08);
    Scalar big_hit_jolt = Scalar(6.5); // a tackle that jolts the carrier this hard (m/s) is a big hit
};

// In-game play-calling intelligence (#97, docs/design/proposals/97-play-calling-intelligence.md; rulebook section 28,
// *The notebook*). Each team's play-callers keep a notebook during the game (Game::notebook): what the other side
// does by situation and what's working for them, and act on it. Every number is a placeholder until tuned.
// Situations (buckets): 0 1st down, 1 2nd and 6 or less, 2 2nd and 7+, 3 3rd / 4th and 3 or less, 4 3rd / 4th and 4+.
// - A read's confidence: n / (n + need) from n snaps seen, need = read_need x (1.5 - play calling / 100) (
//   10 at 50, 5 at 100, 15 at 0); in the second half x (1 - half_need x game plan / 100) (the halftime film session).
// - A lean: (the share seen - the league's) x confidence / lean_scale, -1..1.
// - Acting on the read: the offence's good call (section 28) goes at the defence's man / zone lean blended from the
//   preset dial (1 - confidence) and today's read (confidence); the defence acts on its run / pass read with the
//   good call's chance (its own roll) and moves the run threat k by box_read x the lean. In the second half both
//   sides also act on calls at half_act x (0.5 + 0.5 x plan edge) + analytics_act x analytics / 100 (the halftime
//   update: the game plan's holder and the analytics report).
// - What works: each concept (pass plays, run schemes; coverages for the defence) keeps its success today against
//   works_prior snaps of league-average success (x the patience factor), and its weight in the draw goes
//   x(1 + gain x (rate - league) / league) (works_gain above, drop_gain below x the impatience), x (0.5 + play
//   calling / 100), between weight_min and weight_max. Run <-> pass in neutral situations: the pass rate moves
//   runpass_gain x (pass success - run success), at most runpass_max; a failing run game's side x the impatience.
// - Patience (#95): the factor f = 0.4 at 1 (goes now) .. 1 at 10 .. 2 at 20 (waits): priors x f (a patient caller
//   needs more snaps to believe it), the dropping side x 1 / f.
// - Breaking tendencies: on early downs, when his own run / pass share in this situation is break_at or more off the
//   league's and plainly so (n 4+, the gap break_z standard errors or more: not a streak), he calls the other thing with chance break_rate x (play calling - 50) / 50 (+ innovator_break
//   with the Innovator trait); a defence the same with its blitz and man shares.
// - Late-game and 4th-down reads: a defence that has seen this offence go on 4th today plays the goal-line front
//   on fourth_goal_line of 4th-and-2-or-less snaps (0.7 at 3rd / 4th and 1 otherwise); an offence that has seen
//   blitzes in this situation: the QB's chance to know the hot side + hot_gain x confidence x (blitz share -
//   league), at most hot_max.
struct NotebookRules {
    bool on = true;
    Scalar read_need = 10, half_need = Scalar(0.5), lean_scale = Scalar(0.30);
    Scalar half_act = Scalar(0.25), analytics_act = Scalar(0.05), box_read = Scalar(1.5);
    Scalar works_prior = 4, works_gain = Scalar(1.0), drop_gain = Scalar(1.0), weight_min = Scalar(0.3), weight_max = Scalar(2.0);
    Scalar runpass_gain = Scalar(0.8), runpass_max = Scalar(0.15);
    Scalar break_at = Scalar(0.12), break_z = Scalar(1.5), break_rate = Scalar(0.25), innovator_break = Scalar(0.10);
    Scalar fourth_goal_line = Scalar(0.9);
    Scalar hot_gain = Scalar(1.0), hot_max = Scalar(0.2);
    // The league's shares by situation (measured with the notebook off, `tune --notebook 400`, 2026-12-02): man
    // calls, 5+ rushers; success rates (1st down 40% of the distance, 2nd 60%, 3rd / 4th all of it).
    std::array<Scalar, 5> league_man{Scalar(0.307), Scalar(0.319), Scalar(0.302), Scalar(0.491), Scalar(0.246)};
    std::array<Scalar, 5> league_blitz{Scalar(0.151), Scalar(0.150), Scalar(0.164), Scalar(0.200), Scalar(0.265)};
    Scalar league_run_success = Scalar(0.438), league_pass_success = Scalar(0.447);
};

struct Rules {
    int quarters = 4;
    Scalar quarter_seconds = 900;
    Scalar overtime_seconds = 600;          // one period; both teams get a possession
    // A playoff game (GameSetup::playoff) can't end tied: 15-minute periods until someone wins. Both teams get a
    // possession, then the next score wins; 3 timeouts each for every two periods, the two-minute warning in the
    // second of each pair, and a coin toss and a kickoff to start each pair.
    Scalar playoff_overtime_seconds = 900;
    Scalar play_clock = 40;
    Scalar two_minute_warning = 120;        // clock stops at this time left in the 2nd and 4th (0 = none)
    Scalar oob_stops_clock_q2 = 120;        // out of bounds stops the clock inside this much of the 2nd...
    Scalar oob_stops_clock_q4 = 300;        // ...and of the 4th; otherwise it restarts on the spot
    int timeouts_per_half = 3;
    int first_down_yards = 10;
    // Kickoffs (2025+ dynamic kickoff, docs/research/football-philosophy/07-special-teams.md):
    // touchback to the 35 about 20%, returned about 74% (start about the 29, a fat tail: 4% go 40+
    // yards, 0.4% all the way), short or out of bounds 2.5% (ball at the 40), a lost muff 0.8%.
    int kickoff_touchback = 35;
    Scalar kickoff_touchback_rate = Scalar(0.20);
    Scalar kickoff_return_start = 29;       // average start after a return
    Scalar kickoff_return_spread = 7;       // its standard deviation
    Scalar kickoff_long_return = Scalar(0.04);
    Scalar kickoff_return_td = Scalar(0.004);
    Scalar kickoff_short_rate = Scalar(0.025);
    int kickoff_short_start = 40;
    Scalar kickoff_muff_lost = Scalar(0.008);
    Scalar onside_recovery = Scalar(0.07);  // declared onside kick recovered by the kicking team
    // Live kicks (Rob 2026-11-19): the share of kickoffs aimed through the end zone (the rest into
    // the landing zone), the field-goal block rate (research 07 4.2: about 1-2%), and the punt's
    // pin line - from here (yards from his own goal) the punter aims inside the 10.
    Scalar kickoff_deep_rate = Scalar(0.28);
    Scalar fg_block_rate = Scalar(0.012);
    int punt_pin_from = 42;
    int punt_touchback = 20;
    int safety_free_kick_start = 35;
    int touchdown_points = 6;
    int extra_point_points = 1;
    Scalar extra_point_make = Scalar(0.95);
    int two_point_points = 2;
    Scalar two_point_from = 2;              // yards from the goal line
    int field_goal_points = 3;
    int safety_points = 2;
    // Field goal make rate by kick distance (yards): piecewise linear between these points.
    std::array<Scalar, 6> fg_distance{20, 30, 40, 50, 55, 63};
    std::array<Scalar, 6> fg_make{Scalar(0.99), Scalar(0.955), Scalar(0.86), Scalar(0.745), Scalar(0.69), Scalar(0.4)}; // 40-49 ~78%, 50+ ~72%
    Scalar punt_gross = Scalar(47.5);       // yards, average (net comes out about 41-42)
    Scalar punt_gross_spread = 5;           // standard deviation
    Scalar punt_fair_catch = Scalar(0.27);  // of punts that land in the field of play
    Scalar punt_downed = Scalar(0.18);      // downed or out of bounds
    Scalar punt_return_avg = Scalar(9.5);
    Scalar punt_return_spread = 6;
    Scalar punt_return_td = Scalar(0.005);
    Scalar punt_blocked = Scalar(0.004);
    // Special teams (backlog #48): at most this many starters on a unit in the default depth chart;
    // what a kick costs the men on the units (a coverer's sprint downfield, a blocker's run and block).
    int st_starters = 2;
    // Fakes (backlog #48; rulebook section 24): a called fake on this share of punts and short field
    // goals (4th and 5 or less, own 30 to the opponent's 35 for a punt, inside 40 yd for a field goal;
    // not leading late), x the head coach's aggression odds; it works with st_fake_success x (0.8 + 0.4 x
    // the coordinator / 100). (Research: about 0.8% of punt plays are fakes - 177 in ~22,000; no league
    // success rate found - Detroit made 9 of 11, 2021-24; T.)
    Scalar st_fake_punt = Scalar(0.025), st_fake_fg = Scalar(0.012), st_fake_success = Scalar(0.55);
    // A return team's foul (holding, a block in the back) on this share of returns, x (1.5 - its
    // coordinator / 100): 10 yards back from where the return ended, at least the 5. (No sourced
    // rate - illegal blocks above the waist were 54 in 2024, 1.7 a team-season; T, an estimate.)
    Scalar st_return_foul = Scalar(0.03);
    BodyEffort st_effort_cover{36, 30, Scalar(0.4), 1, 0};
    BodyEffort st_effort_block{22, 12, Scalar(1.0), 1, 0};
    // Time between snaps while the clock runs (s): normal pace, hurry-up, and burning clock.
    Scalar huddle_runoff = 38;
    Scalar hurry_runoff = 14;
    Scalar milk_runoff = 39;
    // Penalties (docs/rulebook.md section 21). Yardage by the NFL rulebook; how often by the
    // players' discipline (foul_proneness: 1 at 75). Defaults tuned to NFL 2024 accepted counts.
    bool penalties = true;
    int false_start_yards = 5;
    int offside_yards = 5;                  // offside, encroachment, neutral zone infraction
    int holding_yards = 10;                 // offensive holding, from the previous spot
    int defensive_holding_yards = 5;        // defensive holding and illegal contact: + automatic first down
    int opi_yards = 10;                     // offensive pass interference, from the previous spot
    Scalar false_start_rate = Scalar(0.019); // per snap, at the line's average proneness 1
    Scalar false_start_away = Scalar(1.15);  // crowd noise: the visitors' line (home x 0.85)
    Scalar offside_rate = Scalar(0.0062);    // per snap, at the defensive line's average proneness 1
    Scalar hard_count = Scalar(2.5);         // 3rd or 4th and 1-2: the hard count draws the defence offside
    // Offensive personnel (Rob 2026-11-18; 13 and 22 2026-11-19): shares of 10, 11, 12, 21, 13 and
    // 22 on a normal down, on 3rd and 4th and 7+, and in short yardage (3rd and 4th and 1-2, or
    // inside the 3). NFL 2024: 11 ~60%, 12 ~22%, 21 ~6%, 13 / 22 ~4% (most of them in short yardage
    // and at the goal line), 10 a few percent (more on 3rd and long).
    std::array<Scalar, 6> personnel_mix{Scalar(0.07), Scalar(0.61), Scalar(0.22), Scalar(0.07), Scalar(0.015), Scalar(0.015)};
    std::array<Scalar, 6> personnel_long{Scalar(0.45), Scalar(0.50), Scalar(0.05), Scalar(0), Scalar(0), Scalar(0)};
    std::array<Scalar, 6> personnel_short{Scalar(0), Scalar(0.2), Scalar(0.35), Scalar(0.2), Scalar(0.12), Scalar(0.13)};
    // Run share by personnel: the call's run chance x 0.55 (10), 0.95 (11), 1.15 (12), 1.3 (21),
    // 1.4 (13), 1.45 (22) (T: NFL 2024 runs about 47% from 12, 55% from 21; at 1.3 / 1.45 it was 53% /
    // 62%; 13 and 22 run about 60-65%).
    std::array<Scalar, 6> personnel_run{Scalar(0.55), Scalar(0.95), Scalar(1.15), Scalar(1.3), Scalar(1.4), Scalar(1.45)};
    // Pre-snap motion on dropbacks from 10 and 11 personnel (Rob 2026-11-19; NFL 2024: motion at or
    // before the snap on well over half of snaps).
    Scalar motion_rate = Scalar(0.5);
    // The defence's package against each offensive personnel (Rob 2026-11-20; rulebook section 30;
    // R: docs/research/football-philosophy/04-formations-personnel.md 5.3 and 8.3 - PFF 2018-20 and
    // 2023-25): shares of base, nickel, dime and big nickel against 10, 11, 12, 21, 13 and 22. On 3rd
    // and 4th and 7+ the dime x package_dime_long (R: dime on 43% of 3rd-and-7-10), in the two-minute
    // drill x package_dime_two_minute; against a flexed tight end the big nickel x package_flex_big
    // (R: a big nickel or a safety on the move tight end). Draft values. (T: the research's 14% dime
    // against 11 - its overall rate, 3rd and long included - gave 15% dime in games, NFL ~10%; 9%, the
    // early-down rate, with the 3rd-and-long multiplier on top.)
    std::array<std::array<Scalar, 4>, 6> package_mix{{{Scalar(0), Scalar(0.60), Scalar(0.40), Scalar(0)},
                                                      {Scalar(0.04), Scalar(0.85), Scalar(0.09), Scalar(0.02)},
                                                      {Scalar(0.55), Scalar(0.30), Scalar(0), Scalar(0.15)},
                                                      {Scalar(0.60), Scalar(0.30), Scalar(0), Scalar(0.10)},
                                                      {Scalar(0.75), Scalar(0), Scalar(0), Scalar(0.25)},
                                                      {Scalar(1), Scalar(0), Scalar(0), Scalar(0)}}};
    Scalar package_dime_long = Scalar(3);
    Scalar package_dime_two_minute = Scalar(2);
    Scalar package_flex_big = Scalar(3);
    // The flexed tight end (Rob 2026-11-20; rulebook section 30): from 11 personnel he's in the slot on
    // this share of snaps - early downs, and 3rd and 4th and 4+ (a passing down). Draft estimates.
    Scalar te_flex_rate = Scalar(0.15);
    Scalar te_flex_rate_passing = Scalar(0.40);
    // Under centre (QB realism step 2; rulebook section 12): the share of passes taken from under centre,
    // by personnel (10, 11, 12, 21, 13, 22), then scaled: play-action x3 (capped at 0.85), 3rd / 4th
    // and 4+ to go x0.25, 2 or fewer to go x1.5, the two-minute drill x0.15. Est. from the NFL's ~20% of
    // dropbacks from under centre, most of them play-action, mostly from heavy sets.
    std::array<Scalar, 6> under_center_rate{Scalar(0.02), Scalar(0.12), Scalar(0.40), Scalar(0.50), Scalar(0.55), Scalar(0.65)};
    // Consistency (Rob 2026-11-19; proposal #31; docs/rulebook.md section 23). Every number a
    // placeholder to tune. Off days: one roll per player per game from consistency (1, 10, 20 -
    // interpolated between), a drop in rating points to his technical and mental ratings for the game.
    // Chance 50% / 30% / 5% (Rob 2026-11-22: less forgiving; was 35% / 20% / 5%).
    std::array<Scalar, 3> off_day_chance{Scalar(0.50), Scalar(0.30), Scalar(0.05)};
    std::array<int, 3> off_day_min{2, 1, 1};
    std::array<int, 3> off_day_max{6, 4, 2};
    // Lapses: per player per snap from concentration (1, 10, 20); a lapse is a late reaction on that
    // snap - his reads (anticipation, play recognition; a QB's decisions) down this many points, a
    // receiver's hands too.
    std::array<Scalar, 3> lapse_rate{Scalar(0.012), Scalar(0.004), Scalar(0.001)};
    int lapse_read_drop = 40;
    int lapse_hands_drop = 20;
    // Big moments (the 4th quarter's last 5 minutes within 8 points, overtime, a playoff game): his
    // technical and mental ratings move by (clutch - 10.5) / 9.5 x this many points - up for the
    // clutch, down for the rest (Rob 2026-11-19, design #31: two-sided).
    Scalar clutch_shift = Scalar(5);
    FoulRates fouls;                         // live-ball fouls in the play (passplay.h)
    // The offense's protection calls (Rob 2026-11-20): the whole menu (slide, BOB, Seven, Max, scan
    // and chip) or only Jet and the half slide.
    bool protection_menu = true;
    EnergyRules energy;                      // in-game energy and the rotation (energy.h)
    // Resilience (Rob 2026-11-20; proposal #27; rulebook section 26): after his own interception,
    // fumble or drop a player's technical and mental ratings drop this many points (resilience 1, 10,
    // 20 - interpolated) for his next resilience_snaps snaps; one-sided. A play-caller after a costly
    // call (his offence turns it over; his defence gives up a touchdown or 20+ yards) dips the same
    // way for his next coach_dip_calls calls, x coach_scale on his 0-100 dials.
    std::array<Scalar, 3> resilience_dip{Scalar(6), Scalar(3), Scalar(0)};
    int resilience_snaps = 4;
    int coach_dip_calls = 3;
    Scalar coach_scale = 2;
    // The coaches' minds on game day (Rob 2026-11-20; #27; section 26): consistency - an off game, rolled
    // as the players' off days (off_day_*) and x coach_scale on his play-calling and game management;
    // clutch - in big moments both move by (clutch - 10.5) / 9.5 x clutch_shift x coach_scale;
    // concentration - in a big moment each decision point (a fourth down, a snap, the hurry-up's pace)
    // is a blunder with this chance (concentration 1, 10, 20).
    std::array<Scalar, 3> coach_blunder{Scalar(0.04), Scalar(0.01), Scalar(0.002)};
    // Coaching on game day (Rob 2026-11-20; docs/handoffs/sim-integration-notes.md 3.7; section 28).
    // All placeholders until tuned. A play-caller above 50 makes a good call (the opponent's weakness,
    // the situation's best calls) with chance good_call x (rating - 50) / 50 per call. The game plan
    // (0..100, 50 average; edge = (plan - 50) / 50): busts (lapses) x (1 - plan_lapse x edge) for that
    // side, the QB's chance to spot a disguise + plan_presnap x edge, the defence's disguise quality
    // 0.5 + 0.5 x edge. Nobody on the situational duty: the plan holder covers it at situational_cover
    // of his rating. Influence: the side's penalties x (1 - influence_fouls x edge), edge from
    // 0.6 x the head coach + 0.4 x the position coach.
    Scalar good_call = Scalar(0.30);
    // #97 tuning (Rob 2026-12-03; section 45): an offence's good call picks, from the concepts that fit the down, the
    // one worth the most expected points against the coverage mix it expects (the concept value table, measured by
    // `tune --conceptvalue`; the mix from the league's, the scouting of the coordinator's dials and today's film).
    // Off: section 28's man / zone beaters.
    bool good_call_value = true;
    Scalar plan_lapse = Scalar(0.30);
    Scalar plan_presnap = Scalar(0.10);
    Scalar situational_cover = Scalar(0.75);
    Scalar influence_fouls = Scalar(0.10);
    InjuryRules injuries; // #93 (above)
    MomentumRules momentum; // #90 (above)
    NotebookRules notebook; // #97 (above)
};

// A coach's tendencies (#95, docs/design/proposals/95-coaching-style.md; rulebook section 28): what he
// chooses, never how well. 1..20 as management keeps them; 10 = neither end and plays exactly as a
// coach without them. The head coach's aggression is HeadCoach::aggression (filled with tendency_100).
struct CoachTendencies {
    int pass_first = 10;  // Run first (1) <-> pass first (20). Calling the offence: the neutral run share, up to
                          // ~8 points either way. Calling the defence: 1 built to stop the run (more in the box),
                          // 20 built to stop the pass (more in coverage)
    int tempo = 10;       // Huddle and use the clock (1) <-> hurry-up (20): calling the offence, his neutral pace -
                          // up to 40% of snaps burning the clock (1) or in the hurry-up (20)
    int patience = 10;    // waits (20) <-> goes now (1): in-game plan changes (#97): how fast he drops what fails
                          // (Rules::notebook; rulebook 28, *The notebook*)
    int trick_plays = 10; // loves gadgets (20) <-> never (1): read with #47 (nothing yet)
    int style = 10;       // Player's coach (1) <-> Taskmaster (20): management only (practice, fit, talks)
    bool innovator = false; // the Innovator trait (#97): breaks his own tendencies more (Rules::notebook.innovator_break)
};

// The defensive coordinator's personality (docs/coverage-next.md item 4, option B): it scales the
// call sheet. 50 is a league-average coordinator on every dial.
struct Coordinator {
    int play_calling = 50; // how sound his calls are (Rob 2026-11-20): below 50 now and then a call that ignores the situation
    // Mind traits (#27; 1..20, 10 = average): consistency (an off game), concentration (a blunder in a
    // key moment), clutch (big moments, both ways), resilience (after a costly call).
    int consistency = 10, concentration = 10, clutch = 10, resilience = 10;
    int aggression = 50; // blitz rate: Cover 0, fire zones, Cover 1 robber blitz
    int man_lean = 50;   // man calls (Cover 1, 2-Man, Cover 0) against zone
    int disguise = 30;   // % of single-high calls shown as two-high before the snap
    int bracket = 50;    // how readily he doubles the offense's best receiver in man
    int odd_front = 50;  // the odd front (a 3-4 look): 15% of early-down snaps at 50, 0-30% (Rob 2026-11-20)
    int slant = 50;      // how often the line slants: x (slant / 50)
    CoachTendencies tend; // #95: his run <-> pass lean moves the box when he calls the defence
};

// The offensive coordinator (Rob 2026-11-20; staff roles, docs/handoffs/sim-integration-notes.md
// 3.7): he calls the offence unless the head coach does (CoachingContext::hc_calls_offence).
struct OffCoordinator {
    int play_calling = 50; // how sound his calls are: below 50 now and then one that ignores the situation, above 50 good calls
    int consistency = 10, concentration = 10, clutch = 10, resilience = 10; // mind traits (#27), as the coordinator's
    CoachTendencies tend; // #95: his run <-> pass balance and pace when he calls the offence
};

// Coaching on game day (Rob 2026-11-20; docs/handoffs/sim-integration-notes.md 3.7; rulebook section
// 28): what management's staff hands the sim at kickoff, filled outside sim/ (staff ratings 1..20 x 5:
// 0..100, 50 = average). Coaches never change a player's ratings - they shape the calls, the plan and
// the decisions. The duty ratings here are already effective ones (management averages a shared duty
// and stretches an overloaded coach); the play-callers' play calling and the head coach's game
// management come from hc / oc / dc and are stretched here by their coach's effectiveness.
struct CoachingContext {
    bool hc_calls_offence = false, hc_calls_defence = false; // the head coach takes a side's play calling
    // Workload (capacity / load, at most 1): a rating x (0.6 + 0.4 x effectiveness).
    Scalar effect_hc = 1, effect_oc = 1, effect_dc = 1;
    // The play-callers' scheme knowledge (1..20): their calling x (0.7 + 0.3 x P / 17) (x1.0 at 17).
    int scheme_off = 17, scheme_def = 17;
    // Game plan and install: the plan holder's (Offence or Defence + Game preparation) / 2.
    int plan_off = 50, plan_def = 50;
    // The situational plan (3rd down, short yardage, the red zone): the duty holder's Offence /
    // Defence; -1 nobody - the plan holder covers it at Rules::situational_cover.
    int situational_off = 50, situational_def = 50;
    // Influence (discipline): the head coach, the offensive and defensive position coaches.
    int influence_hc = 50, influence_off = 50, influence_def = 50;
    // The special teams coordinator (backlog #48), 0-100, 50 = league average: his units' discipline
    // (penalties on returns), the return scheme (how well the blocks hold) and the coverage's lanes.
    int st_coach = 50;
    // The analytics director's halftime report (#97, #14): 0-100, -1 none (no analytics department or report).
    int analytics = -1;
};

// The head coach's two dials (docs/research/football-philosophy/08-calling-situations.md 12.6):
// aggression shifts preferences (4th downs, 2-point tries), game management shifts accuracy (how often a
// late-game or 4th-down decision is a typical coaching error). 50 = league average. The pass rate moved off
// aggression onto the play-caller's run <-> pass tendency (#95).
struct HeadCoach {
    int aggression = 50; // 0..100: management fills it from his 1..20 aggression tendency (tendency_100)
    int game_management = 50;
    int play_calling = 50; // he calls the offence (Rob 2026-11-20): below 50 now and then a call that ignores the situation
    int consistency = 10, concentration = 10, clutch = 10, resilience = 10; // mind traits (#27), as the coordinator's
    CoachTendencies tend; // #95: read when he calls a side
};

// A special teamer's default ratings (core coverage and return-unit players: backup linebackers,
// safeties, receivers): quick, sound tacklers, decent blockers in space.
inline SkillRatings st_ratings()
{
    SkillRatings r;
    r.speed = 80;
    r.tackling = 72;
    r.block_shedding = 68;
    r.pursuit = 75;
    r.blocking = 70;
    r.weight = 100;
    return r;
}
// The special-teams depth chart (backlog #48; docs/rulebook.md section 24): who is on each unit, by
// slot, as Person numbers (any skill player: receivers, the tight end, the back, defenders, backers,
// the bench, the core, the returner). Kickoff and punt coverage: [0], [1] the gunners on a punt, [9]
// the punt's personal protector. Returns: [0], [1] the punt's vises (on the gunners), the rest the
// front line and wall. set = false: the game fills it (default_st_depth).
struct SpecialTeamsDepth {
    bool set = false;
    std::array<int, 10> kickoff{}, kick_return{}, punt{}, punt_return{};
    int kick_returner = -1, punt_returner = -1;
};

// A returner's: fast, elusive, sure-handed.
inline SkillRatings returner_ratings()
{
    SkillRatings r;
    r.speed = 88;
    r.elusiveness = 82;
    r.vision = 80;
    r.hands = 80;
    r.weight = 90;
    return r;
}

// A backup: the starter's ratings less d points (skills, speed, reads).
inline SkillRatings backup_of(SkillRatings r, int d = 7)
{
    for (int* v : {&r.speed, &r.route_running, &r.hands, &r.anticipation, &r.play_recognition, &r.pursuit, &r.elusiveness, &r.break_tackle,
                   &r.vision, &r.tackling, &r.block_shedding, &r.hit_power, &r.man_coverage, &r.press, &r.release, &r.ball_skills})
        *v -= d;
    r.each_technical_split([&](int& v) { v -= d; });
    r.each_mental_split([&](int& v) { v -= d; });
    r.each_physical_split([&](int& v) { v -= d; });
    return r;
}
inline QbRatings backup_of(QbRatings r, int d = 7)
{
    for (int* v : {&r.arm, &r.accuracy, &r.pocket}) *v -= d; // (decisions is in each_mental: it was lowered twice)
    r.each_mental([&](int& v) { v -= d; });
    r.each_accuracy([&](int& v) { v -= d; });
    return r;
}
inline LinemanRatings backup_of(LinemanRatings r, int d = 7)
{
    for (int* v : {&r.strength, &r.footwork, &r.technique, &r.anticipation, &r.speed, &r.power_moves, &r.finesse_moves, &r.anchor}) *v -= d;
    r.each_mental_split([&](int& v) { v -= d; });
    r.each_run_split([&](int& v) { v -= d; });
    return r;
}

// The bench (Rob 2026-11-20; energy): one backup per rotating group - a back, a receiver, an edge
// rusher, an interior lineman, a defensive back and a linebacker - and a swing offensive lineman, who
// comes in only for a spent lineman (Rules::energy.ol_out_at). QBs never come out.
struct Bench {
    LinemanRatings ol = backup_of(LinemanRatings::overall(75, 140));
    SkillRatings rb = backup_of(SkillRatings{});
    SkillRatings wr = backup_of(SkillRatings{});
    LinemanRatings edge = backup_of(LinemanRatings::edge_rusher(75));
    LinemanRatings tackle = backup_of(LinemanRatings::overall(75, 135));
    SkillRatings db = backup_of(SkillRatings{});
    SkillRatings lb = backup_of(linebacker_ratings());
};

// The people on a team's game-day roster, for energy and snap counts: the starters by slot, then
// the bench.
enum Person : int {
    kPersonQB = 0,
    kPersonReceiver = 1,  // 1-5: receivers A, B, X, Y and the back
    kPersonLine = 6,      // 6-10: LT LG C RG RT
    kPersonRush = 11,     // 11-14: the four rushers, left to right
    kPersonDefender = 15, // 15-21: the seven defenders
    kPersonBacker = 22,   // 22-23: the base linebackers
    kPersonBenchRB = 24,
    kPersonBenchWR,
    kPersonBenchEdge,
    kPersonBenchDT,
    kPersonBenchDB,
    kPersonBenchLB,
    kPersonBenchOL, // the swing lineman
    kPersonTE,      // the tight end (#34 step 2b): in the tight end's slot (receiver 1 or 2) whenever one is on the field
    kPersonRET,     // the returner (special teams, backlog #48)
    kPersonQB2,     // the backup quarterback (#93): in when the starter is hurt
    kPersonST0,     // ... the special-teams core: 8 backups who play mostly on the units (Team::st_core)
    kPeople = kPersonST0 + 8
};
std::string person_name(int person);

// The league's call table (game.cpp): the pass rate for a situation before the play-caller's own lean; neutral
// says no score-and-clock override applied (1st and 2nd down). The notebook (#97) reads tendencies against it.
Scalar call_table_pass(int quarter, Scalar clock, int down, int dist, int yardline, int lead, bool& neutral);
// #97 the notebook's situation for a down and distance (NotebookRules: 0..4), and a count from one of its per-concept
// vectors (0 past its end).
int notebook_bucket(int down, int dist);
int notebook_at(const std::vector<int>& v, int k);

struct Team;
// The default special-teams depth chart (backlog #48; rulebook section 24): each slot's best man by
// its needs - coverage (speed, tackling, pursuit, shedding), gunner (speed first), return blocker
// (blocking in space, speed), vise (blocking, speed, press) - from the core, the bench, the backers,
// the sixth defensive back and the slot receivers first; at most Rules::st_starters starters a unit.
SpecialTeamsDepth default_st_depth(const Team& t, int max_starters = 2);

// The game plan's dials (#74 A5; tendencies step 5): each unit's tendencies moved this many points on
// 1..20 for the game, -3..+3 (0 = as they are). Management will send each player's effective lean (his
// coachability, the game-plan coach's preparation); until then the dial applies straight to every player.
struct GamePlanDials {
    int qb = 0;        // Play it safe (-) <-> Take shots (+): throws deep, aggression, scramble up; throw away down
    int defence = 0;   // Disciplined (-) <-> Gamble (+): aggression, ball hawk, shoots gaps, goes for sack
    int carriers = 0;  // Protect the ball (-) <-> Fight for yards (+): reach for it, seeks contact
    int returners = 0; // Safe (-) <-> Take chances (+): fair catch down
};

struct Team {
    std::string name = "Team";
    HeadCoach hc;
    OffCoordinator oc;
    Coordinator dc;
    CoachingContext coaching; // game-day staff effects (section 28)
    QbRatings qb;
    std::array<SkillRatings, 5> receivers{};
    // The tight end (#34 step 2b): his receiving and carrying ratings. He plays the tight end's slot
    // (receiver 1 with the tight end left, receiver 2 right) in every personnel with one; te_block
    // is his blocking (and the second tight end's in 12 personnel, who is the slot's receiver).
    SkillRatings tight_end = tight_end_ratings();
    LinemanRatings te_block = LinemanRatings::overall(72, 115); // the tight ends as blockers (11 / 12 personnel: receiver 1 or 2)
    LinemanRatings fb_block = LinemanRatings::overall(72, 112); // the fullback as a blocker (21 personnel)
    std::array<SkillRatings, 2> backers{linebacker_ratings(), linebacker_ratings()}; // base-package linebackers (Sam / Will)
    std::array<SkillRatings, 7> defenders{};
    std::array<LinemanRatings, 5> line{LinemanRatings::tackle(75), LinemanRatings::overall(75, 142), LinemanRatings::overall(75, 138),
                                       LinemanRatings::overall(75, 142), LinemanRatings::tackle(75)};
    std::array<LinemanRatings, 4> rush{LinemanRatings::edge_rusher(75), LinemanRatings::overall(75, 135),
                                       LinemanRatings::overall(75, 135), LinemanRatings::edge_rusher(75)};
    // Special teams (Rob 2026-11-19; live kicks, docs/rulebook.md section 24): the specialists, the
    // returner (a specialist too: fast and elusive) and the units.
    KickerRatings kicker;
    KickerRatings punter;
    int long_snap = -1; // the long snapper's long snap (#89 T3-30; -1 = not supplied, plays as 75)
    SkillRatings returner = returner_ratings();
    QbRatings backup_qb = backup_of(QbRatings{}, 10); // #93: the backup quarterback (kPersonQB2)
    GamePlanDials plan; // the game plan's dials (above)
    // The special-teams core (backlog #48): eight backups - linebackers, safeties, receivers - who
    // play mostly on the units (persons kPersonST0 + k). Each man on a unit plays with his own ratings.
    std::array<SkillRatings, 8> st_core{st_ratings(), st_ratings(), st_ratings(), st_ratings(), st_ratings(), st_ratings(), st_ratings(), st_ratings()};
    // The aces (overnight queue Q4): the first st_aces of the core are on almost every unit (the default
    // chart picks them first); the rest of the core rotate in when a man on a unit is tired.
    int st_aces = 5;
    // The backs' usage (#34 the back, Rob 2026-11-21; management's depth chart): the starter's planned
    // share of the back's snaps in percent (-1: from his stamina - Rules::energy.share_rb at 75, +1.2
    // points per stamina point, 35-95%: a high-stamina bell cow takes nearly every carry), and who plays
    // passing downs (3rd and 5+): -1 the better pass-down back (hands, routes, blocking; the bench back
    // by more than 3), 0 the starter, 1 the bench back.
    int rb_share = -1;
    int third_down_back = -1;
    // Who fills each unit (management's special-teams depth chart; unset: default_st_depth fills it).
    SpecialTeamsDepth st_depth;
    Bench bench;
    // From management (proposal #32 sections 2-3), by Person, 0..1: fatigue (days) sets his kickoff
    // energy, wear (a season) caps it.
    std::array<Scalar, kPeople> fatigue{};
    std::array<Scalar, kPeople> wear{};
};

// One player's game, for management (energy, wear, snaps): his energy now, at kickoff and his lowest;
// his game workload (the sum of what his plays cost) and game load (workload / 400: a full-time
// starter about 0.3); his snaps and contacts (engagements: hands locked on him or by him; falls).
// Style stats (#74 A6; tendencies step 6): what his tendencies show on the field, per player per game,
// for the box score and the season export (management's). Indexed like PlayerLoad (Person).
struct StyleLine {
    // The QB: his dropbacks, throws (not throwaways), their total depth (yd past the line) and time to
    // throw (s), scrambles and throwaways.
    int dropbacks = 0, throws = 0, scrambles = 0, throwaways = 0;
    Scalar throw_depth = 0, time_to_throw = 0;
    // Defenders: missed tackles, forced fumbles, interceptions, completions of 20+ yd with him the nearest
    // defender to the target at the throw, and throws at his man (the same "nearest").
    int missed_tackles = 0, forced_fumbles = 0, interceptions = 0, big_plays_allowed = 0, targets_allowed = 0;
    // Runners: designed carries, their yards before contact, and the ones he took outside the hole.
    int carries = 0, outside_runs = 0;
    Scalar before_contact = 0;
    // Returners: punts he fielded or fair-caught (not the ones let go), and the fair catches.
    int punts_fielded = 0, fair_catches = 0;
};

// One player's box-score line for a game (per-player stats; the UI review's box score and player pages, #14's data
// hub): credited from each play's PassReport at the same point the team's TeamStats are, so a team's lines add up
// to its totals (passing, rushing, receiving, sacks, interceptions). Not on a play a penalty wipes out, nor on a
// two-point try. Indexed like PlayerLoad (Person). The kicker and the punter aren't people on that roster, so their
// lines are Game::kicker_line / punter_line; returns go on the returner's own line.
constexpr int kFgBands = 5; // field goals by distance: 0-19, 20-29, 30-39, 40-49, 50+ (the NFL box score's)
int fg_band(int distance);
struct StatLine {
    // Passing (the QB): attempts (throwaways count, as the team's), completions, yards, touchdowns, interceptions
    // thrown; sacks taken and the yards lost.
    int pass_att = 0, completions = 0, pass_yards = 0, pass_td = 0, ints_thrown = 0, sacked = 0, sack_yards = 0;
    // Rushing: designed runs, keeps, sneaks and scrambles.
    int rush_att = 0, rush_yards = 0, rush_td = 0;
    // Receiving: targets (throws at him, not throwaways), catches, yards, touchdowns.
    int targets = 0, receptions = 0, rec_yards = 0, rec_td = 0;
    int fumbles_lost = 0; // the ball carrier's (or the receiver's, after the catch)
    // Defence: tackles (solo and the assist apart), sacks, pressures (the rusher who got there first), pass
    // breakups, interceptions, missed tackles, forced fumbles.
    int tackles = 0, assists = 0, sacks = 0, pressures = 0, pass_breakups = 0, interceptions = 0, missed_tackles = 0, forced_fumbles = 0;
    int snaps = 0; // offence or defence snaps (PlayerLoad's, the same count)
    // Kicking (the kicker's line): field goals attempted and made, by distance band (fg_band) and in all, the
    // longest made; extra points. A blocked kick or a bad snap with no kick is an attempt, as the team's.
    int fg_att = 0, fg_made = 0, fg_long = 0, xp_att = 0, xp_made = 0;
    std::array<int, kFgBands> fg_att_by{}, fg_made_by{};
    // Punting (the punter's line): punts, gross yards (the line to where it came down), net yards (the line to
    // where the receivers took over, as the team's punt_net_sum), the longest, inside the 20 (taken over at their
    // 19 or closer, not on a return touchdown or a muff), touchbacks, blocked.
    int punts = 0, punt_yards = 0, punt_net = 0, punt_long = 0, punts_in20 = 0, punt_touchbacks = 0, punts_blocked = 0;
    // Returns (the returner's line): kickoff and punt returns (a fielded kick run back, touchdowns too), their
    // yards (the run after the catch) and touchdowns; fair catches.
    int kick_ret = 0, kick_ret_yards = 0, kick_ret_td = 0, punt_ret = 0, punt_ret_yards = 0, punt_ret_td = 0, fair_catches = 0;
};

// The structured play record (#14 Part A1, docs/handoffs/analytics-hub-brief.md): one per snap, in order, filled where
// the StatLines are credited, so the two agree. Compact (ints, no strings): sizeof is reported by the test. People
// are Person ids (-1 none); kKickerPerson / kPunterPerson stand for the kicker and the punter (their lines are
// kicker_line / punter_line). Yards and seconds in tenths (x10) where a fraction matters.
enum class PlayKind : std::uint8_t {
    Pass,       // a dropback that ended in a throw (throwaways and interceptions included)
    Run,        // a designed run (the back, or the QB's keep or sneak)
    Scramble,   // the QB ran past the line instead of throwing
    Sack,
    Kneel,
    Spike,      // (not called by the sim yet)
    Punt,
    FieldGoal,
    ExtraPoint,
    TwoPoint,   // the try played from the 2 (its pass or run detail filled as a scrimmage play's)
    Kickoff,
    Onside,
    Fake,       // a called fake punt or field goal (a roll: yards and the first down only)
    NoPlay,     // a pre-snap flag (false start, offside): the penalty fields only
};
constexpr int kPlayKindCount = 14;
const char* to_string(PlayKind k);
constexpr std::int8_t kKickerPerson = -2, kPunterPerson = -3;

struct PlayRecord {
    // Situation before the snap. offense: 0 home, 1 away. Clock in tenths of a second left in the quarter.
    std::uint8_t quarter = 0, offense = 0, down = 0, distance = 0, yardline = 0, timeouts_off = 0, timeouts_def = 0;
    std::uint8_t score_off = 0, score_def = 0;
    std::int16_t clock = 0;
    // The play: kind; personnel (10, 11, 12, 13, 21, 22); the playbook (pass) or run book (run) index, -1 none; the
    // defence's box count, rushers sent, blitz (5+); the coverage (Coverage) with its family: man, shell (0 zero
    // deep, 1 single-high, 2 two-high).
    PlayKind kind = PlayKind::Pass;
    std::uint8_t personnel = 0, box = 0, rushers = 0, coverage = 0, shell = 0;
    std::int8_t play_id = -1, run_id = -1;
    bool blitz = false, man = false, under_center = false, play_action = false, motion = false;
    // People (Person ids): the passer, the target (the man who caught a completion; see intended), the ball carrier (rusher or catcher), the tackle and the
    // assist, the defender covering the target, the first pressurer, the sacker, the interceptor, the forced
    // fumble, the pass breakup, the kicker (kKickerPerson / kPunterPerson) and the returner.
    std::int8_t passer = -1, target = -1, carrier = -1, tackler = -1, assist = -1, covered_by = -1, pressurer = -1, sacker = -1;
    std::int8_t interceptor = -1, forced_fumble = -1, breakup = -1, kicker = -1, returner = -1;
    std::array<std::int8_t, 5> eligible{-1, -1, -1, -1, -1}; // the five eligible (receiver slots A, B, X, Y, the back)
    std::uint8_t routes = 0;                                 // bit i: eligible i ran a route (a pass play)
    // Pass detail: air yards (caught or aimed: where it came down), time to throw (tenths of s), separation at the
    // throw and at the catch (tenths of yd, -1 none), the read he threw on (0 first, -1 none), yards after the catch.
    std::int16_t air_yards = 0, time_to_throw = -1, sep_throw = -1, sep_catch = -1, yac = 0;
    std::int8_t read_step = -1;
    bool pressured = false, contested = false, dropped = false, throwaway = false, blind = false, completed = false;
    // The play described (#110 layer B): the target's route (Route, -1 none), the throw (ThrowType, -1 none) and why
    // he threw (ThrowReason); across the field (tenths of a yard from the middle, + the offense's left) where it was
    // caught or came down, and where a run crossed the line of scrimmage (crossed: he got back to it); where the carrier
    // crossed the line to gain (tenths of a yard past the line, -1 he didn't); his first three moves (CarrierMove, -1
    // none) and which won (bit i: a tackler missed him or he tore out of a grip during move i).
    std::int8_t route = -1, throw_type = -1;
    std::int8_t intended = -1; // the receiver it was thrown to (Person; target is the man who caught a completion)
    std::uint8_t throw_reason = 0, moves_won = 0;
    std::int16_t catch_y = 0, cross_y = 0, first_down_at = -1;
    bool crossed = false;
    std::array<std::int8_t, 3> moves{-1, -1, -1};
    // Run detail: yards before and after first contact (tenths), missed tackles and the first three missers
    // (Person), bounced outside, stuffed (no gain or a loss).
    std::int16_t before_contact = 0, after_contact = 0;
    std::uint8_t missed = 0;
    std::array<std::int8_t, 3> missed_by{-1, -1, -1};
    bool bounced = false, stuffed = false;
    // The line (dropbacks that reached 2.5 s): for each down rusher, the blocker on him then (line slot 0-4, 5+ an
    // eligible, -1 none) and whether he had beaten his block by then; each lineman still holding a rusher then (bit i).
    bool line_25 = false;
    std::array<std::int8_t, 4> rush_blocker{-1, -1, -1, -1};
    std::uint8_t rush_beat = 0, line_held = 0;
    // Result: net yards (the stats' figure; a kneel -1), first down, touchdown, turnover (pick, lost fumble, a muff
    // the kickers recover), safety. A flag: the foul (Foul), on which team (0 home, 1 away, -1 none), accepted
    // (the play's stats don't count: `counted` false) or declined.
    std::int16_t yards = 0;
    bool first_down = false, touchdown = false, turnover = false, safety = false;
    bool big_hit = false;      // #90: the tackle jolted the carrier over MomentumRules::big_hit_jolt
    std::int8_t momentum = 0;  // #90: the momentum level before the snap (-5 away rolling .. +5 home rolling)
    std::int8_t meter = 0;     // #90: the meter before the snap (-100..100; the swings chart)
    std::uint8_t foul = 0;
    std::int8_t foul_team = -1;
    std::int8_t foul_by = -1; // the man flagged (Person on foul_team; -1 not known or offsetting)
    bool foul_accepted = false, counted = true;
    // The next snap's situation (the following record's, filled when it starts; 0 for the game's last).
    std::uint8_t next_offense = 0, next_down = 0, next_distance = 0, next_yardline = 0;
    // Kicks: the distance (field goal and extra point: yards; punt: gross), made (or the onside recovered), blocked,
    // the punt's net, inside the 20, a touchback, the result (KickResult), the return's yards.
    std::uint8_t kick_distance = 0, kick_result = 0;
    std::int8_t kick_net = 0;
    std::int16_t return_yards = 0;
    bool made = false, blocked = false, inside20 = false, touchback = false;
};

struct PlayerLoad {
    Scalar energy = 100, kickoff = 100, cap = 100, low = 100, workload = 0;
    int snaps = 0, engagements = 0, falls = 0;
    int carries = 0, catches = 0; // touches (#34 the back): designed runs he carried, passes he caught - for wear
    bool out = false; // rotated out tired, until he's back to Rules::energy.back_at
    // #93: 0 healthy; 1 hurt, in the tent until play `hurt_until`; 2 out for the game; 3 back in, playing hurt. `injury`:
    // his entry in Game::injuries() (the last one).
    int hurt = 0, hurt_until = 0, injury = -1;
    std::array<int, kSnapRoleCount> role_snaps{}; // his snaps by the role he lined up in (proposal #26)
    Scalar game_load() const { return workload / 400; }
};

// Fast mode (HANDOFF decision 25; rulebook section 29): for games nobody watches. The same engine
// and the same decisions, made once every `step_ticks` ticks instead of every tick, with the
// physics in `substeps` passes a step.
struct FastMode {
    bool on = false;
    int step_ticks = 2;
    int substeps = 1;
    // Calibration (section 29; each measured with tools/tune --fastcheck):
    // - engage_arm: a pass block's hands go on at the tick the pair would have met (the step
    //   replayed a tick at a time), with an arm this many metres longer - the coarser hand fight
    //   otherwise lets an engaged rusher sink into the pocket (T: 0 gave fast mode 3.5 points more
    //   pressure; an arm scaled by the closing speed fixed dropbacks but not play-action, where the
    //   rushers play the fake and close slowly - its sacks stayed 1.5 points high).
    // - read_ahead: a decision held for a step reaches the field half a step late on average, so
    //   every player reads the field this many of the step's extra ticks nearer now (T: 0 left the
    //   defence reacting late - play-action +0.7 yards a play; a whole tick made man coverage too
    //   sharp - Cover 1 -1.3 yards a dropback; 0.65 passed 4 of 5 seed sets, 0.5 3 of 5; 2026-11-22: 0.85,
    //   with scramble_scale 0.65, passes the three named sets - 0.65 left fast mode +0.5 yards a dropback
    //   after the deep-ball change).
    // - hold_scale: with longer arms the hand fight tears free less often, so a grab at a tear-free
    //   is this much likelier (T: pass holding 3.3% of dropbacks full, 1.8% fast at 1).
    Scalar engage_arm = Scalar(0.065); // (0.055 until the pass-block anchor, 2026-11-23: fast mode then got 1.6 points more pressure on reps)
    Scalar read_ahead = Scalar(0.9); // (0.65 until 2026-11-22: the easier deep balls left fast mode +0.5 yards a dropback; 0.85, then 0.9 after the swings)
    Scalar hold_scale = Scalar(1.4);
    // - scramble_scale (2026-11-22): the QB's scramble chance x this - his early look (from 0.6 s after the set)
    //   finds an open lane 30% more often on the coarser step (T: full 4.6%, fast 6.0% of dropbacks; the early
    //   look off, they matched; 0.75 left it 0.6 points high, 0.65 matches).
    Scalar scramble_scale = Scalar(0.65);
};

// #89 T2-16: a field goal or extra point block's factor from the defence's line: 1 + 3 x (the mean jumping reach of its
// two best jumpers - 0.75), between 0.4 and 2 (1 at 75).
Scalar kick_block_factor(const std::array<LinemanRatings, 4>& rush);

struct GameSetup {
    Rules rules;
    std::array<Team, 2> teams;   // 0 = home, 1 = away
    std::uint64_t seed = 1;
    bool playoff = false;        // a playoff game: every snap is a big moment (clutch)
    // #90: the home crowd, 0..1 (management: the stadium's home-field advantage - fans, size, noise, the stakes); a
    // neutral site has none.
    Scalar crowd = 1;
    bool neutral = false;
    FastMode fast;               // off: the full engine (anything watched or played)
};

// One player's off day in a game (Rules::off_day_*): which team, who, and how many points.
// #93: an injury on a play, for management (who, when, the body area and the force) and what the game did with it.
struct GameInjury {
    int team = 0, person = 0;
    int play = 0; // the snap (the game's play count at the time; 1 = the first)
    int quarter = 1;
    Scalar clock = 0;
    BodyArea area = BodyArea::Bruise;
    InjuryClass severity = InjuryClass::Minor;
    Scalar force = 0;     // his hardest jolt on the play (m/s); 0 = a sprint (non-contact)
    bool contact = true;
    bool returned = false, aggravated = false;
    int hurt_snaps = 0;   // snaps he played hurt after it
};

struct OffDay {
    int team;
    std::string who; // "qb", "receiver 2", "line 0", "defender 5", "rush 1", "backer 0", "te", "fb"
    int drop;
};

struct TeamStats {
    int points = 0, plays = 0;
    int pass_att = 0, completions = 0, pass_yards = 0, interceptions = 0, sacks = 0, sack_yards = 0;
    int rush_att = 0, rush_yards = 0;
    int first_downs = 0, third_att = 0, third_conv = 0, fourth_att = 0, fourth_conv = 0;
    int punts = 0, fg_att = 0, fg_made = 0, fumbles_lost = 0, touchdowns = 0, drives = 0;
    // Situational detail (tuning): 4th downs faced and gone for (all; 4th-and-1; 4th-and-1 in the
    // opponent's half), 2-point tries, kick and punt results, 3rd downs by distance (1-2, 3-6, 7-10, 11+).
    int fourth_faced = 0, fourth_go = 0, fourth1_faced = 0, fourth1_go = 0, fourth1_opp_faced = 0, fourth1_opp_go = 0;
    int two_pt_att = 0, two_pt_made = 0, onside_att = 0, onside_rec = 0;
    int kick_returns = 0, kick_return_start_sum = 0, punt_net_sum = 0;
    int fakes = 0, fakes_made = 0, st_fouls = 0; // called fakes and the ones that got the first down; return-team fouls (backlog #48)
    int st_snaps = 0; // kicks with the units on the field (kickoffs and punts, either side; backlog #48)
    std::array<int, 4> third_by_dist_att{}, third_by_dist_conv{};
    // Penalties against this team (accepted), by type (Foul), their yards, and first downs the
    // offense got from the other side's penalties (they count in first_downs too).
    int penalties = 0, penalty_yards = 0, declined = 0, penalty_first_downs = 0;
    std::array<int, kFoulCount> fouls{};
    int off_days = 0, lapses = 0; // consistency: players having an off day this game; lapses on its snaps (both sides of the ball)
    int hurry_snaps = 0, burn_snaps = 0; // snaps followed by the hurry-up / by burning the clock (any reason; #95)
    int dips = 0, coach_dips = 0, poor_calls = 0; // resilience dips (players, play-callers); calls that ignored the situation
    int coach_off = 0, blunders = 0;  // the head coach's off game (points) and his blunders (section 26)
    int good_calls = 0;               // play calls that went at the opponent's weakness or the situation's best (section 28)
    // Packages (section 30), counted for the defence: snaps in each DefPackage, and on 3rd / 4th and 7+;
    // and the offence's snaps with the tight end flexed.
    std::array<int, kDefPackageCount> def_packages{}, def_packages_long{};
    int te_flex_snaps = 0;
    Scalar possession_time = 0;
    int injuries = 0, injury_returns = 0, aggravated = 0; // #93: in-game injuries, men back playing hurt, aggravated
    int batted = 0; // #89 T2-16: passes this defence batted down at the line
    int pumps = 0, pump_bites = 0; // #98: this offence's pump fakes and the defenders who bit on them
    Scalar pump_fooled = 0;        // ... their seconds fooled, summed
    // #97 the notebook: calls that acted on today's read (either side), calls that broke the caller's own tendency,
    // snaps the QB went in alert to the hot side from the read.
    int read_calls = 0, breaks = 0, hot_reads = 0;
};

// #97: what a team's play-callers have seen today (Game::notebook; Rules::notebook). Situation buckets as
// NotebookRules says (5); personnel by personnel_slot (6).
struct Notebook {
    // The other side's offence: snaps, passes and the league's expected passes (the call table for the situation
    // and personnel), by situation and by personnel; its goes on 4th down.
    std::array<int, 5> off_snaps{}, off_passes{};
    std::array<Scalar, 5> off_expect{};
    std::array<int, 6> pers_snaps{}, pers_passes{};
    std::array<Scalar, 6> pers_expect{};
    int fourth_goes = 0;
    // The other side's defence by situation: snaps, man calls, 5+ rushers; all situations.
    std::array<int, 5> def_snaps{}, def_man{}, def_blitz{};
    int def_all = 0, def_all_man = 0;
    Scalar def_all_expect_man = 0;
    // Its coverage calls over the game (Coverage order), and the share of each the scouting expected (snap by snap).
    std::array<int, 11> def_cov{};
    std::array<Scalar, 11> def_cov_expect{};
    // Own success today (counted plays): pass concepts by playbook index, runs by RunScheme, coverages; and the run
    // and pass totals. att / ok.
    std::vector<int> pass_att, pass_ok, run_att, run_ok;
    std::array<int, 11> cov_snaps{}, cov_stops{};
    int runs = 0, runs_ok = 0, passes = 0, passes_ok = 0;
};

// Where the game stands before a snap.
struct GameState {
    int quarter = 1;              // 5 = overtime
    Scalar clock = 900;           // seconds left in the quarter
    int offense = 0;              // team index with the ball
    int down = 1, distance = 10;
    int yardline = 25;            // yards from the offense's own goal line (1..99)
    std::array<int, 2> score{};
    std::array<int, 2> timeouts{};
    bool clock_running = false;
    bool warned = false;          // two-minute warning given this half
    bool over = false;
};

// One snap, as the play-by-play shows it.
struct PlayLog {
    int quarter;
    Scalar clock;
    int offense, down, distance, yardline;
    std::string text;
};

// A kick as the game played it, for a front end to show: a kickoff or punt replays exactly with
// KickPlay(setup) (deterministic); a field goal or extra point is the ball's flight (fg). Onside
// kicks are still rolls and aren't recorded.
struct KickRecord {
    bool field_goal = false;   // a field goal or extra point (setup unused)
    bool extra_point = false;
    KickSetup setup;
    FieldGoalResult fg;
    Scalar fg_distance = 0;    // yards (line of scrimmage + 17)
    Scalar fg_hash = 0;        // m, the hold's y
    int kicking = 0;           // the kicking team
    GameState before;          // the situation as it was kicked
    std::size_t log_begin = 0; // the play-by-play lines from here on describe it
    KickResult result = KickResult::Returned; // a kickoff's or punt's, as the game played it
    Scalar spot = 0;
};

// A whole game, AI against AI (or driven one snap at a time by a front end: setup_for_next()
// gives the play to simulate, apply() feeds the result back). Deterministic from the seed.
class Game {
public:
    explicit Game(const GameSetup& setup);

    bool over() const { return state_.over; }
    // A snap is waiting to be played (setup_for_next set one up; apply takes it).
    bool pending() const { return pending_valid_; }
    const GameState& state() const { return state_; }
    const std::array<TeamStats, 2>& stats() const { return stats_; }
    const std::vector<PlayLog>& log() const { return log_; }
    // Every kick so far (kickoffs, punts, field goals, extra points), in order.
    const std::vector<KickRecord>& kicks() const { return kicks_; }
    // Consistency: who has an off day this game, and the game-day ratings (the teams' ratings with
    // the off days taken off).
    const std::vector<OffDay>& off_days() const { return off_days_; }
    // Energy and snaps (Rob 2026-11-20): each person's game so far (Person index), and how many snaps
    // each team's offense and defence have played.
    const PlayerLoad& load(int team, int person) const { return load_[std::size_t(team)][std::size_t(person)]; }
    const StyleLine& style(int team, int person) const { return style_[std::size_t(team)][std::size_t(person)]; } // #74 style stats
    const StatLine& player_line(int team, int person) const { return line_[std::size_t(team)][std::size_t(person)]; } // per-player stats
    const StatLine& kicker_line(int team) const { return spec_line_[std::size_t(team)][0]; } // field goals, extra points
    const StatLine& punter_line(int team) const { return spec_line_[std::size_t(team)][1]; } // punts
    const std::vector<PlayRecord>& plays() const { return plays_; } // one per snap (#14 A1)
    const std::vector<GameInjury>& injuries() const { return injuries_; } // #93: every injury so far, in order
    const Notebook& notebook(int team) const { return notebook_[std::size_t(team)]; } // #97: what its callers have seen today
    // #97 the reads as the team's callers hold them now (for the staff's tidbits): its defence's run (+1) / pass (-1)
    // lean on the other offence in a situation and personnel, and its offence's man (+1) / zone (-1) lean on the
    // other defence (today's read only, by its confidence). -1..1.
    Scalar read_run_lean(int team, int down, int dist, int personnel) const { return run_read(team, notebook_bucket(down, dist), personnel); }
    Scalar read_man_lean(int team, int down, int dist) const { return offense_lean(team, notebook_bucket(down, dist), 0); }
    // The coverage mix this team's offence expects in that situation (Coverage order, sums to 1): scouting and film.
    std::array<Scalar, 11> read_coverage(int team, int down, int dist) const { return expected_coverage(team, notebook_bucket(down, dist), true); }
    // #90 momentum: the meter (-100 away rolling .. +100 home rolling), its level (-5..5), a team's level (+ with it),
    // and how many snaps have been played at each level (index level + 5).
    Scalar momentum() const { return meter_; }
    int momentum_level() const;
    int team_level(int team) const { return team == 0 ? momentum_level() : -momentum_level(); }
    const std::array<int, 11>& level_snaps() const { return level_snaps_; }
    int momentum_timeouts(int team) const { return mom_timeouts_[std::size_t(team)]; }
    // The coaches' off games (section 26): points off the head coach's (head) or the coordinator's dials today, 0 none.
    int coach_off(int team, bool head) const { return coach_off_[std::size_t(team)][head ? 0 : 2]; }
    // 0 the head coach, 1 the offensive coordinator, 2 the defensive coordinator.
    int coach_off_seat(int team, int seat) const { return coach_off_[std::size_t(team)][std::size_t(seat)]; }
    // Who calls this side's plays (a seat), and the game plan's rating for this side now (section 28).
    int caller_seat(int team, bool offense) const;
    int plan_rating(int team, bool offense) const;
    int unit_snaps(int team, bool offense) const { return unit_snaps_[std::size_t(team)][offense ? 0 : 1]; }
    const Team& game_day(int team) const { return day_[static_cast<std::size_t>(team)]; }
    const Rules& rules() const { return setup_.rules; }

    // The next scrimmage play: calls made by both play callers, ratings, field position.
    PassSetup setup_for_next();
    // A front end's own offensive call (a human picking the play): replaces the play, run and the
    // QB's eyes in the pending call from setup_for_next() and returns the updated setup. play is
    // an index into playbook() (used when run < 0), run an index into run_book() or -1.
    PassSetup call_offense(int play, int run, EyesStart eyes);
    // Apply a finished play (from setup_for_next()). Handles fourth downs, kicks, scores, the
    // clock, quarters and the end of the game. setup_for_next() may resolve kicks itself first.
    void apply(const PassReport& report);
    // Play the next snap AI vs AI.
    void play_next();
    // Play to the end.
    void play_all();

    std::uint64_t hash() const;

private:
    bool fourth_down_kick();        // decided to punt or kick: resolved here
    bool presnap_foul();            // a false start or offside before the snap: enforced here
    bool live_foul(const PassReport& rep, Scalar elapsed); // a flag on the play: true if accepted (enforced)
    void enforce_offense(int team, Foul f, int yards);           // yards back from the previous spot, replay the down
    void enforce_defense(int team, Foul f, int to_yardline, bool first_down); // ball to the yard line, maybe a first down
    bool coach_errs(int team);      // a game-management error on this decision
    Scalar aggression(int team) const { return (Scalar(setup_.teams[std::size_t(team)].hc.aggression) - 50) / 50; }
    void try_after_touchdown();
    void punt();
    void kickoff(int receiving);
    void turnover(int new_offense, int new_yardline);
    void score_touchdown();
    void end_play(Scalar elapsed, bool stop_clock);
    void advance_quarter();
    void note(const std::string& s);
    Scalar u01() { return rng_.next_unit(); }
    // Roughly normal, mean 0, sd 1 (sum of four uniforms: deterministic and cheap).
    Scalar gaussian() { return (u01() + u01() + u01() + u01() - 2) * Scalar(1.7320508); }

    GameSetup setup_;
    GameState state_;
    std::array<TeamStats, 2> stats_{};
    std::vector<PlayLog> log_;
    std::vector<KickRecord> kicks_;
    void record_kick(const KickSetup& ks, int kicking);
    // Special teams (backlog #48): the units from the depth charts into a kick, then their snaps and energy.
    SkillRatings person_skill(int team, int person) const;
    void st_units(KickSetup& ks, int kicking);
    void st_after_kick();
    int st_return_foul(int receiving, int start);
    std::array<int, 10> st_cover_{}, st_block_{};
    int st_kicking_ = 0, st_returner_ = -1;
    bool st_punt_ = false;
    void record_field_goal(const FieldGoalResult& fg, Scalar distance, Scalar hash, bool extra_point);
    Pcg32 rng_;
    std::array<Team, 2> day_;          // game-day ratings: the teams with the off days applied
    std::vector<OffDay> off_days_;
    Pcg32 lapse_rng_;                  // lapses and nothing else (its own stream: the calls don't move)
    void roll_form();                  // the off days, once at kickoff
    void snap_conditions(PassSetup& s, int offense); // clutch and lapses for this snap
    // Energy (energy.h): who plays this snap (the rotation), their ratings at their energy; the
    // play's cost and everyone's recovery after it; rests (kicks, timeouts, quarters) and halftime.
    struct Lineup {
        int qb = kPersonQB;
        std::array<int, 5> rec{}, line{};
        std::array<int, 4> rush{};
        std::array<int, 7> def{};
        std::array<int, 2> backers{};
    };
    void prepare_snap(PassSetup& s, int offense);
    void energy_play(const PassReport& rep, bool hurry);
    void count_snaps(const PassReport& rep); // snaps and snaps per role (with energy or without)
    int def_person(const PassReport& rep, int k) const; // who played defender slot k (section 30)
    void energy_rest(Scalar amount);
    void energy_halftime();
    int stamina_of(int team, int person) const;
    int recovery_of(int team, int person) const; // #89 C: energy back between plays (stamina until supplied)
    std::array<std::array<PlayerLoad, kPeople>, 2> load_{};
    std::array<std::array<StyleLine, kPeople>, 2> style_{};
    std::array<std::array<StatLine, kPeople>, 2> line_{}; // per-player stats
    std::array<std::array<StatLine, 2>, 2> spec_line_{};  // [team][0 the kicker, 1 the punter]
    void credit_field_goal(int team, const FieldGoalResult& fg, int distance, bool extra_point);
    void credit_return(int receiving, const KickReport& kr, bool punt);
    std::vector<PlayRecord> plays_; // #14 A1
    std::size_t begin_record(PlayKind kind, int offense = -1); // the situation now (offense: the kicking team for a kickoff); its index
    void record_snap(PlayRecord& p, const PassReport& rep, const PassSetup& s, int gained);
    void credit_players(const PassReport& rep, int gained); // per-player stats for a play that stands
    void style_play(const PassReport& rep); // the style stats for this play (#74)
    // Resilience (section 26): each person's dip - snaps left and points - and each play-caller's
    // ([team][0 the head coach on offence, 1 the coordinator on defence]: calls left and points).
    std::array<std::array<int, kPeople>, 2> dip_snaps_{}, dip_pts_{};
    std::array<std::array<int, 2>, 2> coach_dip_calls_{}, coach_dip_pts_{};
    Pcg32 coach_rng_;                  // the coaches' mind traits (its own stream: the calls don't move)
    // The play-caller's neutral pace (#95): 1 hurry-up, -1 burning the clock, 0 normal; rolled once a
    // play (its own stream) and kept for the clock and energy.
    Pcg32 pace_rng_;
    long pace_key_ = -1;
    int pace_now_ = 0;
    int neutral_pace(int team);
    const CoachTendencies& caller_tend(int team, bool offense) const;
    int resilience_of(int team, int person) const;
    void resilience_after(const PassReport& rep);
    bool poor_call(int team, bool offense);
    // Fast mode: the step on a play's setup (section 29).
    template <class S> void fast_step(S& s) const
    {
        if (!setup_.fast.on) return;
        s.step_ticks = setup_.fast.step_ticks;
        s.substeps = setup_.fast.substeps;
        s.engage_arm = setup_.fast.engage_arm;
        s.read_ahead = setup_.fast.read_ahead;
        s.hold_scale = setup_.fast.hold_scale;
        if constexpr (requires { s.scramble_scale; }) s.scramble_scale = setup_.fast.scramble_scale; // (passes only)
    }
    // The coaches' minds (section 26): the off games (points, [team][seat: 0 head coach, 1 offensive
    // coordinator, 2 defensive coordinator]), a big moment for this team, his effective rating today
    // (workload, off game, clutch), and a blunder roll.
    std::array<std::array<int, 3>, 2> coach_off_{};
    bool big_moment(int team) const;
    int coach_today(int team, int seat, int rating) const;
    bool good_call(int team, bool offense);
    bool situational() const; // 3rd / 4th down, short yardage or the red zone (section 28)
    bool blunder(int team, const char* what);
    std::array<std::array<int, 2>, 2> unit_snaps_{}; // [team][0 offense, 1 defence]
    Lineup off_lineup_, def_lineup_;
    int lineup_offense_ = 0;
    PassSetup pending_;
    bool pending_valid_ = false;
    int first_half_receiver_ = 0;
    std::array<bool, 2> ot_possessed_{};
    int play_count_ = 0;
    // #93 in-game injuries: its own stream (the calls don't move), the list, notes for the log after the play.
    Pcg32 injury_rng_;
    std::vector<GameInjury> injuries_;
    std::vector<std::string> injury_notes_;
    void injuries_after(const PassReport& rep);
    void apply_play(const PassReport& rep);    // apply's body (apply adds the injury lines after it)
    void tent_check();                         // before a snap: the tent's calls on the men who are due
    bool unavailable(int team, int person) const;
    template <class R> void hurt_dip(int team, int person, R& r) const;
    // #90 momentum (momentum.cpp).
    Scalar meter_ = 0;
    std::size_t mom_seen_ = 0;        // plays_ already read
    int drive_team_ = -1, drive_plays_ = 0;
    Scalar drive_start_ = 0;          // game seconds when the drive began
    bool mom_second_half_ = false;
    std::array<int, 11> level_snaps_{};
    std::array<int, 2> mom_timeouts_{};
    Pcg32 mom_rng_;                   // the momentum timeouts (its own stream)
    void momentum_update();           // reads the new play records and pushes the meter
    void momentum_push(int side, Scalar points, bool mistake, int leader, int lead_before, int quarter, Scalar clock);
    void momentum_timeout();          // before a snap: the side it's against may call one
    int leadership_of(int team, int person) const;
    template <class R> void momentum_shift(int team, R& r) const;
    void momentum_snap(PassSetup& s, int offense);
    KickerRatings kicker_now(int team) const; // #90: the kicker, his accuracy at the momentum
    // #97 the notebook (notebook.cpp).
    std::array<Notebook, 2> notebook_{};
    std::size_t nb_seen_ = 0;          // plays_ already read
    Pcg32 read_rng_;                   // the notebook's rolls (its own stream)
    void notebook_update();            // reads the new play records into both notebooks
    int caller_today(int team, bool offense) const; // the caller's play calling today (no dips)
    Scalar read_confidence(int team, bool offense, int n) const;
    bool acts_on_read(int team, bool offense, bool good); // a read call: the good call's chance (good) + the second-half update
    std::array<Scalar, 11> expected_coverage(int team, int bucket, bool film) const; // #97: the coverage mix expected
    int best_concept(const std::vector<int>& pool, int dist, const std::array<Scalar, 11>& mix) const; // -1 none valued
    Scalar offense_lean(int team, int bucket, int preset) const; // the man (+) / zone (-) lean to call at
    Scalar run_read(int team, int bucket, int personnel) const;  // the defence's run (+) / pass (-) lean
    Scalar patience_factor(int team, bool offense) const;
    Scalar works_weight(int team, bool offense, int att, int ok, Scalar league) const;
    Scalar runpass_shift(int team) const;            // the pass rate's move from today's success (neutral situations)
    int break_run_pass(int team, int bucket);        // +1 call a pass, -1 call a run, 0 no break
    bool break_pressure(int team, int bucket, int& man_break); // a defence breaks its blitz (true) / man (+1 / -1) lean
    Scalar hot_read(int team, int bucket) const;     // the QB's hot-side alert from the read
};

} // namespace fsim
