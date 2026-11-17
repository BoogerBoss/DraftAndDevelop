# 10. Deep pass, area 1: formations, alignment and personnel matching (2026-11-17)

Implementation-ready rules for the play sim, built on the broad notes `04-formations-personnel.md` (main),
`01-offence-systems.md`, `06-coverage-pressure.md` (alignment and disguise) and `09-counters.md`
(personnel matchups), and on `docs/rulebook.md` / `sim/src` as they stand today. Brief: `DEEP-BRIEF.md`.

Tags: **[src]** sourced number (sources at the end or in the broad note named); **[est]** estimate or coaching
convention, not a published number; **[sim]** a value that already exists in the sim code / rulebook;
**S** a simplification we know is not the full rule.

---

## 0. Summary

1. **One coordinate frame, anchored on the ball.** Keep the sim's frame (x = yards downfield from the line of
   scrimmage, y = yards across, + = the offence's left) with the **origin on the ball**, and add one new per-play
   number, `ball_y` (the ball's position across the field: 0 in the middle, ±3.08 on the hashes). Sidelines,
   hashes and numbers become per-play values computed from `ball_y`. Every formation spot is written relative to
   the ball, with **landmark rules** (sideline, numbers, tackle, TE) for the splits, so one formation serves all
   field positions. (§2)
2. **Personnel is a label; the formation is a spot list.** Eight offensive groups (11, 12, 13, 21, 22, 10,
   empty, jumbo 6-OL) map to the existing `depth.json` slots. A **starter library of 24 formations** gives exact
   spots for gun / pistol / under centre, 2x2, 3x1, trey, bunch, stack, empty, nub, wing, I, offset I, split,
   heavy, goal line and jumbo, plus split rules (normal, condensed, nasty, plus) by hash. (§3, §4)
3. **Every formation passes a legality check** before the snap: 7+ on the line, 4 or fewer backs, ends
   eligible, covered players ineligible, eligible numbers or a report, one man in motion not moving forward at
   the snap, everyone set 1.0 s after a shift. AI formations are legal by construction; the check is a guard.
   (§5)
4. **Motion and shifts** are a short pre-snap phase (up to 3 s): eight motion types with paths, speeds and
   timing, and a defined "tell" packet for the QB read (area 3): did a defender travel, did the zone bump, did
   the safeties spin, did strength change. (§6)
5. **Defence: packages are bodies, coverage slots are jobs.** Seven packages (base 4-3, base 3-4, nickel, big
   nickel, dime, dollar, goal line / heavy). Alignment resolves the package's back-seven into the **seven
   coverage slots the sim already uses (D0-D6)**, so `coverage.cpp` keeps working at step 1. (§7)
6. **Personnel matching with real rates:** 5+ DBs vs 11 on 95.6 % of snaps; vs 12 and 21 about 60/40
   base/sub; dime 43 % on 3rd-and-7-to-10. Tables are by situation, chosen **before** the defence sees the
   formation (substitution happens off the personnel announcement), so formation answers are alignment checks,
   not package changes. (§8)
7. **Alignment rules:** pass strength and run strength (six call options), receiver numbering, corner /
   overhang / LB / safety spots by coverage family as formulas of the receivers' spots, trips checks
   (Sky, Mable, Solo, Poach, Stubbie, robber-to-#3), bunch (box, in/out, man levels), stack, empty, nub, and the
   motion answers (lock, switch, bump, spin, re-declare). (§9, §10)
8. **Substitution / no-huddle lock:** the defence may change package only if the offence changed personnel
   or huddled; under tempo with the same eleven the defence is locked and its call menu shrinks. (§11)
9. **Build order** starts with TE + FB, 12 and 21 personnel against a base 4-3 that aligns by strength, and
   ends with tempo and shifts. Each step has its own test. (§13)

---

## 1. Interfaces

### 1.1 What area 1 gives the others

| To | What | Shape (proposed) |
|---|---|---|
| All | Coordinate convention, field landmarks per play | §2: `FieldFrame { ball_y, side_left, side_right, hash_left, hash_right, numbers_top_left, ... }` |
| All | Personnel and package names | §3.1, §7.1 enums `Personnel`, `DefPackage` |
| Area 2 (fronts, run engine) | Offensive spots of the line, TE / wing / FB; **run strength**; the gap count from the formation (6 with no TE, 7 with one TE or wing, 8 with two, one per side); box defenders and box count; LB depths and stacks before the front call; motion / shift events | `Alignment { run_strength, pass_strength, gaps, box[], box_count }` |
| Area 2 | Which off-ball players are "walked down" on an attached TE (overhang rule §9.4) so the front can put them on the line or in a stack | `overhang_mode` per side: Apex / WalkDown / Box / Wide |
| Area 3 (QB reads, coverage) | Receiver numbering per side (#1, #2, #3, #4), coverage-slot assignment D0-D6 with spots, the **shell shown**, the motion tell packet | `Numbering { side, n } -> receiver`, `MotionTell` (§6.6) |
| Area 3 | Formation tags the concept tables need: strength side, 2x2 / 3x1 / empty, condensed, QB alignment (UC / gun / pistol) | `FormationTags` |
| Area 4 (PA, protection, pressure) | Who is in the backfield and where (RB, FB, H), TE attached or not (six- or seven-man protection), under centre or gun (drop and play-action fake), motion at the snap | same `Formation` record |
| Play calling (area 6 later) | Personnel mix, formation mix, motion rates per scheme; the defence's personnel response table | §8, §12 data tables |

### 1.2 What area 1 needs from the others

| From | What |
|---|---|
| Area 2 | DL technique table (0, 1, 2i, 2, 3, 4i, 4, 5, 6, 7, 9, wide 9) and front names (even / over / under / tite / bear / okie / wide 9). Area 1 only says **which side is strong** and **which off-ball player walks down**; the DL spots come from area 2. |
| Area 2 | Force / alley / cutback roles per coverage: area 1 assigns who is the overhang and the safety spots, area 2 decides their run fits. |
| Area 3 | Shell names (two-high, single-high, man, pressure) and coverage-family names matching rulebook §3 (Cover 0, 1, 2, 3, 3 Match, Tampa 2, 4, Palms, 2-Man, fire zone; later Cover 6, Cloud); routes addressed by **(side, number)**, not by person; the QB's man/zone belief (it consumes `MotionTell`). |
| Area 4 | Protection rules that use the TE / FB / H spots; pressure and stunt names for blitzers coming from my alignments; the play-action bite (motion at the snap feeds it). |

### 1.3 Assumed from other areas (until their files land)
- **Area 2:** technique y values from `05-defence-fronts.md` §1.1 (0 → 0, 1 → ±0.5, 2i → ±1.2, 2 → ±1.5,
  3 → ±2.0, 4i → ±2.7, 4 → ±3.1, 5 → ±3.7, 6 → over the TE, 7 → inside shoulder of TE (±4.3 with no TE), 9 →
  outside shoulder of TE (±5.3), wide 9 → ±6 to ±7). LB stacks named by technique at 4.5-5.5 yd ("30" over the
  guard, "40" over the tackle, "50" outside the tackle). Gap centres A ±0.75, B ±2.3, C ±3.9, D ±5.5 with a TE.
- **Area 3:** coverage calls stay the ten in rulebook §3; Cover 6 (quarter-quarter-half) arrives later and uses
  the quarters rules on one side, Cover 2 on the other. Shell names "MOFO" (two-high) and "MOFC" (one-high).
- **Area 4:** "slide", "man", "6-man (TE in)", "7-man (TE + back in)", "max"; "sim pressure", "fire zone", "creeper".

---

## 2. The formation coordinate convention

### 2.1 Frame (unchanged from the sim, with one addition)
- **Origin:** the ball, at the snap. x = 0 is the line of scrimmage (the sim does not model the 11-inch neutral
  zone; offence stands at x < 0, defence at x > 0). **S**
- **x:** yards downfield, + toward the defence. **y:** yards across, **+ = the offence's left** (rulebook
  conventions). Code works in metres (`yards()` helper, `kMetresPerYard`); this file uses yards.
- **Sides:** `s = +1` left, `s = −1` right. Every formation is written for a **strong side** `S`
  (default left) and mirrored by multiplying y by −1.
- **New per-play value:** `ball_y`, the ball's position across the field in field coordinates (yards from the
  middle of the field, + = offence's left). Today the sim implicitly has `ball_y = 0`.

### 2.2 Field landmarks, from the ball

| Landmark | Field position (from middle) | From the ball, side s |
|---|---|---|
| Sideline | 26.67 | `side(s) = 26.67 − s·ball_y` |
| Hash | 3.08 (NFL: 70 ft 9 in from each sideline) [sim: `kHash` in coverage.cpp] | `hash(s) = 3.08 − s·ball_y` (negative if the ball is outside that hash) |
| Top of the numbers | 17.67 (9 yd inside the sideline) [sim: `kNumbers`] | `numTop(s) = side(s) − 9` |
| Bottom of the numbers | 19.67 (7 yd inside the sideline) | `numBot(s) = side(s) − 7` |
| Route limit | 3 m (3.3 yd) inside the sideline [sim: routes clamp] | `side(s) − 3.3` |

- **Field side / boundary:** the side with more room. `field = sign(−ball_y)` when `|ball_y| > 0.5`; in the
  middle there is no boundary (the defence's call picks; §9.1).
- **Ball spot (rule):** a play that ends between the hashes is spotted where it ended; outside them, on the
  nearer hash: `ball_y(next) = clamp(end_y_field, −3.08, +3.08)` [src: NFL rule, inbounds spot]. After a
  touchback, kickoff or fair catch the ball goes to the middle **S** (the offence may choose the spot on a try or
  after a fair catch; not modelled).
- **Implementation note:** keep all play code ball-relative. Replace the constant `kSideline` in passplay.cpp,
  coverage.cpp, tackledrill.cpp with the two per-play values `side(+1)` and `side(−1)`, and convert `kHash` /
  `kNumbers` (measured from the field middle today) with `y_ball = y_field − ball_y`.

### 2.3 Line of scrimmage bands (who is "on the line")
NFL rule: a lineman is on the line when his helmet breaks the plane of the snapper's waistline; a back has his
head behind the waistline of the nearest lineman (in practice at least 1 yard off) [src: NFL Rule 7-5; video
rulebook]. Sim bands:

| Status | x band (yd) | Notes |
|---|---|---|
| On the line | −0.9 ≤ x ≤ −0.3 | OL bodies sit at −0.66 [sim], receivers on the line at −0.6 (rulebook has −0.5) |
| Back (off the ball) | x ≤ −1.0 | sim slots at −1.0 [sim]; library uses −1.2 to stay clear of the boundary |
| Illegal grey zone | −1.0 < x < −0.9 | the legality check moves the player to −0.6 or −1.2 |
| Under-centre QB | x = −1.2, y = 0 | the only back allowed directly behind the centre inside 1 yd of him |

### 2.4 Fixed spots (offence, yards)

| Spot | x | y | Source |
|---|---|---|---|
| C | −0.66 | 0 | [sim] |
| LG / RG | −0.66 | ±1.5 | [sim] code 1.4 m = 1.53 yd |
| LT / RT | −0.66 | ±3.1 | [sim] code 2.8 m = 3.06 yd |
| 6th OL ("tackle over" / jumbo) | −0.66 | ±4.6 | inline TE spot [est] |
| TE inline (Y) | −0.6 | ±4.6 | 1.5 yd outside the tackle, as the OL splits [est]; matches area 2's 6-tech |
| Wing off the tackle (no TE) | −1.2 | ±4.4 | 1 yd outside and 1 yd behind the tackle [est] |
| Wing off the TE | −1.2 | ±5.8 | [est] |
| Sniffer / H-back (off ball, tight) | −1.5 | ±3.8 | outside hip of the tackle [est] |
| Flexed TE (detached "F"/"U") | −1.2 | slot rule (§4.2) | [est] |
| QB under centre | −1.2 | 0 | [est] |
| QB pistol | −4.0 | 0 | [src: 04 §2.1] |
| QB shotgun | −5.0 | 0 | [sim] |
| RB gun offset | −5.0 | ±1.5 | [sim] (side away from the run hole on runs, rulebook §17) |
| RB pistol | −7.0 | 0 | [est] |
| RB single back under centre ("ace") | −7.0 | 0 | [est] |
| I-form FB / TB | −4.5 / −7.0 | 0 / 0 | [est] |
| Offset-I FB | −4.5 | ±1.5 (behind the guard) | [est] |
| Split backs ("pro") | −5.0 | ±2.0 each | [est] |
| Gun split ("pony") | −5.0 | ±1.8 each side of the QB | [est] |

Minimum spacing between any two offensive bodies: 1.0 yd centre to centre (except QB–C under centre and a stack,
1.2 yd deep) [est]; this keeps the physics from starting in contact.

---

## 3. Offensive personnel

### 3.1 Groups and slots
Notation: first digit backs (RB + FB), second digit TEs, WRs = 5 − both. Slots are `data/roster/depth.json`
names; roles are its `positions.json` roles.

| Id | Label | Eligible slots (5) | Notes |
|---|---|---|---|
| `p11` | 11 | WR1, WR2, SLOT, TE, RB | the league's base (about 58 %) |
| `p12` | 12 | WR1, WR2, TE, TE2, RB | TE inline "Y" + move "U/F" |
| `p13` | 13 | WR1, TE, TE2, TE3, RB | two inline + one move TE |
| `p21` | 21 | WR1, WR2, TE, FB, RB | FB or H-back as the second back |
| `p22` | 22 | WR1, TE, TE2, FB, RB | short yardage / power |
| `p10` | 10 | WR1, WR2, SLOT, SLOT2, RB | the sim's current set |
| `pEmpty` | empty (from 10, 11 or 12) | the group's five, all split out | empty is a formation of another group; scheme data tracks it as its own share |
| `pJumbo` | 6-OL (jumbo, "11*/12*/13*") | OL6 reports eligible and replaces a TE or WR | OL6 role "Tackle eligible" |
| `pGoal` | goal line (13 + FB, "23") | TE, TE2, TE3, FB, RB | `goal_line_off` in depth.json |

Labels for routes and blocking (offence-side letters): **X** split end (on the line, usually boundary / away from
the TE), **Z** flanker (off the ball, usually TE side), **H / slot**, **Y** inline TE, **U / F** move TE,
**FB**, **RB**. *Note:* the sim's receiver indices A, B, X, Y, RB are **positions** (left #1, left #2, right #2,
right #1, back) and clash with these letters. Proposal: keep five receiver indices, but have concepts address them
by `(side, number)` (area 3) and use X/Z/Y/U/H/FB only as personnel roles.

### 3.2 Run / pass by personnel (target, used by the call sheet, not by formation code)

| Group | Run rate | Source |
|---|---|---|
| 10 | 20 % | PFF 2018-20 [src] |
| 11 | 29 % | PFF 2018-20 [src] (2024 Packers 41 % high [src]) |
| 12 | 48 % | PFF [src] |
| 21 | 52 % | PFF [src] |
| 13 | 65 % | [est] |
| 22 | 70 % | [est] |
| jumbo 6-OL | 73 % run, 22 % play-action, 5 % dropback | PFF 2025 [src] |
| pistol (any group) | 64 % run (35.7 % pass) | 2023 [src] |

---

## 4. Starter formation library

### 4.1 How a formation is stored

```
struct FormationSpot {
  Slot     slot;          // QB, LT..RT, WR1, WR2, SLOT, TE, TE2, TE3, FB, RB, OL6
  Anchor   anchor;        // Ball | Tackle | EndMan | Sideline | Receiver(slot) | Fixed
  Rule     split;         // Fixed, Normal, Condensed, Nasty, Plus, SlotOf(n), TripsOf(n), BunchPoint, BunchIn, BunchOut, StackBack
  float    x;             // depth (yd), negative
  int      side;          // +1 strong, -1 weak, 0 middle (mirrored when the formation is flipped)
  bool     on_line;       // declared; the legality check verifies it from x
};
struct Formation {
  const char* name; Personnel personnel; QbAlign qb;   // UnderCenter | Shotgun | Pistol
  Distribution dist;                                   // 2x2, 3x1, 3x1 nub, 2x1 (one TE side), 3x2 empty, 4x1 empty, heavy
  bool condensed;  FormationSpot spots[11];
};
```

Spot resolution order: line → TE / wing → backs → #1s (split rule) → #2 / #3 (relative to the end man and #1) →
clamp to `side(s) − 3.3` and to the 1.0 yd spacing → legality check (§5).

### 4.2 Split rules (yards from the ball, side s)

"End man" `E(s)` = |y| of the widest on-line OL / TE / OL6 on that side (3.1 with no TE, 4.6 with an inline TE).
`Wide(s) = side(s)`, the ball-to-sideline distance on that side.

| Rule | |y| for the player | Middle of field (Wide 26.67) | Ball on the far hash (field side, Wide 29.75) | Ball on the near hash (boundary, Wide 23.59) | Source |
|---|---|---|---|---|---|
| **Normal #1** | field or middle: `clamp(Wide − 8, 14, 20)`; boundary: `max(Wide − 7, 14)` but ≥ 6 from the sideline | 18.7 (sim 19) | 20.0 | 16.6 | clinic convention: boundary "bottom of the numbers", field "top of the numbers" or tighter [src: coaching clinics via search; est] |
| **Plus / wide #1** (isolate X, clear room inside) | `Wide − 6`, ≤ 22 | 20.7 | 22 | 17.6 | [est] |
| **Condensed #1** ("reduced") | `min(11, Wide − 8)` | 11 | 11 | 11 | inside the numbers, ~2-3 yd outside the far hash [est]; league formation width fell 28.1 → 21.7 yd 2016-2026 [src: Defector] |
| **Nasty** (crack / tight split) | `E + 3.5` | 6.6 (7.9 with a TE) | same | same | [est] |
| **Slot #2 (2x2)** | `E + max(4, 0.4·(y1 − E))` | 9.4 (sim 9) | 10.0 | 8.5 | [est, fits sim] |
| **Slot #2 condensed** | `E + 3` | 6.1 | | | [est] |
| **Trips #1** | Normal #1 − 1 | 17.7 | 19.0 | 15.6 | trips #1 a yard tighter than normal [src: coaching playbook via search] |
| **Trips #2** | `E + 0.55·(y1 − E)` | 11.1 | | | [est] |
| **Trips #3** | `E + 0.25·(y1 − E)` (detached); if the TE is #3 he stays inline at 4.6 ("trey") | 6.7 | | | [est] |
| **Bunch point** | `E + 4.5` (on the line, x −0.6) | 7.6 | | | bunch spacing about 1-2 yd [src: 04 §2.2] |
| **Bunch outside / inside** | point ± 1.3, x −1.7 | 8.9 / 6.3 | | | [est] |
| **Stack back** | front man's y + 0.5 (outward), x = front x − 1.5 | | | | [est] |

Rules:
- The **backside X in 3x1** uses Normal (or Plus when the play tags "iso X"). The field-side receiver is never
  more than 20 yd from the ball so routes keep their timing; the boundary #1 stays ≥ 6 yd from the sideline.
- Hash effect on 2x2: the formation is not mirrored by the hash; the strong side follows the call (the play
  caller tags "field" or "boundary" strength, default field 60 % / boundary 40 % [est]).
- **Condensed** (formation flag) applies Condensed #1 and Slot condensed to every detached receiver. League
  condensed rate: 11 % of snaps in 2016 [src], far higher now (Seahawks 54 % in 2025, Texans ~27 plays a game in
  2024 [src]); default 25 % [est].

### 4.3 The library (strong side = left, +y; ball in the middle, normal splits)
Spots are (x, y). OL always at their fixed spots (§2.4). "L" = on the line.

**Gun / pistol, 11 and 10 personnel** (on line = L)

| # | Name | Group | QB | Eligibles (x, y) | Why / notes |
|---|---|---|---|---|---|
| F01 | Gun Doubles | 10 | gun | WR1 L (−0.6, 18.7); SLOT (−1.2, 9.4); SLOT2 (−1.2, −9.4); WR2 L (−0.6, −18.7); RB (−5, −1.5) | the sim's current formation |
| F02 | Gun Doubles Y-flex | 11 | gun | WR1 L (−0.6, 18.7); SLOT (−1.2, 9.4); TE (−1.2, −10.1); WR2 L (−0.6, −18.7); RB (−5, 1.5) | TE detached as #2; no attached TE |
| F03 | Gun Doubles Y (2x1 + TE) | 11 | gun | Z L (−0.6, 18.7); SLOT (−1.2, 9.4); TE L (−0.6, −4.6); X (−1.2, −18.7); RB (−5, 1.5) | **X is off the ball so the TE is the right end and eligible**; a WR on the line outside an inline TE covers him (the classic mistake; legality rule 6) |
| F04 | Gun Trips | 11 | gun | Z L (−0.6, 17.7); SLOT (−1.2, 11.1); TE (−1.2, 6.7); X L (−0.6, −18.7); RB (−5, −1.5) | RB to the single side |
| F05 | Gun Trey (3x1 Y) | 11 | gun | Z (−1.2, 17.7); SLOT (−1.2, 11.1); TE L (−0.6, 4.6); X L (−0.6, −18.7); RB (−5, −1.5) | TE is #3 inline, Z off so the TE is not covered |
| F06 | Gun Trips Nub | 12 | gun | Z L (−0.6, 17.7); U (−1.2, 11.1); X (−1.2, 6.7); Y L (−0.6, −4.6); RB (−5, 1.5) | nub TE alone backside = run strength there |
| F07 | Gun Bunch | 11 | gun | TE L point (−0.6, 7.6); Z (−1.7, 8.9); SLOT (−1.7, 6.3); X L (−0.6, −18.7); RB (−5, −1.5) | man beater; 3rd down / red zone |
| F08 | Gun Stack | 11 | gun | Z L (−0.6, 14); SLOT (−2.1, 14.5); TE L (−0.6, −4.6); X (−1.2, −18.7); RB (−5, 1.5) | stack vs press |
| F09 | Gun Empty 3x2 | 10 / 11 / 12 | gun | Z L (−0.6, 17.7); SLOT (−1.2, 11.1); RB (−1.2, 6.7); TE (−1.2, −9.4); X L (−0.6, −18.7) | back split out as #3; nobody to protect |
| F10 | Gun Empty Quads (4x1) | 10 / 11 | gun | Z L (−0.6, 18.7); SLOT (−1.2, 13.5); TE (−1.2, 9); RB (−1.2, 5.5); X L (−0.6, −18.7) | rare [est 1 %] |
| F11 | Pistol Doubles Y | 11 | pistol | Z L (−0.6, 18.7); SLOT (−1.2, 9.4); TE L (−0.6, −4.6); X (−1.2, −18.7); RB (−7, 0) | run-leaning; centred back hides the run side |
| F12 | Gun Condensed Y | 11 | gun | F03 with Z L (−0.6, 11); SLOT (−1.2, 6.1); X (−1.2, −11) | condensed splits |

**Under centre and two-back sets**

| # | Name | Group | QB | Eligibles (x, y) | Notes |
|---|---|---|---|---|---|
| F13 | Ace Twin TE | 12 | UC | Y L (−0.6, 4.6); Z (−1.2, 18.7); U L (−0.6, −4.6); X (−1.2, −18.7); RB (−7, 0) | both WRs off so both TEs are ends |
| F14 | Ace Wing ("deuce") | 12 | UC | Y L (−0.6, 4.6); U wing (−1.2, 5.8); Z (−1.2, 18.7); X L (−0.6, −18.7); RB (−7, 0) | two TEs to one side; Y is the left end |
| F15 | Gun Y-off 12 | 12 | gun | Y L (−0.6, 4.6); Z (−1.2, 18.7); U (−1.2, −9.4); X L (−0.6, −18.7); RB (−5, −1.5) | one TE attached, one flexed |
| F16 | I-Pro | 21 | UC | Y L (−0.6, 4.6); Z (−1.2, 18.7); X L (−0.6, −18.7); FB (−4.5, 0); RB (−7, 0) | |
| F17 | Offset I strong / weak | 21 | UC | F16 with FB (−4.5, +1.5) strong or (−4.5, −1.5) weak | FB offset breaks run-strength ties |
| F18 | Split backs ("pro") | 21 | UC | Y L (−0.6, 4.6); Z (−1.2, 18.7); X L (−0.6, −18.7); FB (−5, 2); RB (−5, −2) | |
| F19 | Gun Sniffer | 21 | gun | Z L (−0.6, 18.7); FB / H (−1.5, 3.8); Y L (−0.6, −4.6); X (−1.2, −18.7); RB (−5, −1.5) | H off the ball at the tackle's hip (wham, arc, split zone) |
| F20 | Pistol Wing | 21 | pistol | Y L (−0.6, 4.6); FB wing (−1.2, 5.8); Z (−1.2, 18.7); X L (−0.6, −18.7); RB (−7, 0) | |

**Heavy, goal line and jumbo**

| # | Name | Group | QB | Eligibles (x, y) | Notes |
|---|---|---|---|---|---|
| F21 | Heavy Ace | 13 | UC | Y L (−0.6, 4.6); F wing (−1.2, 5.8); U L (−0.6, −4.6); X (−1.2, −18.7); RB (−7, 0) | X off so U is the right end |
| F22 | Tight 13 | 13 | UC (or gun, RB (−5, 1.5)) | Y L (−0.6, 4.6); F (−1.2, 7.5); U L (−0.6, −4.6); X (−1.2, −11); RB (−7, 0) | condensed |
| F23 | Jumbo I | 22 | UC | Y L (−0.6, 4.6); U L (−0.6, −4.6); X (−1.2, −11); FB (−4.5, 0); RB (−7, 0) | |
| F24 | Goal-line I | goal (13 + FB) | UC | Y L (−0.6, 4.6); F wing (−1.2, 5.8); U L (−0.6, −4.6); FB (−4.5, 0); RB (−7, 0) | optional OL splits 1.3 yd **S** |
| F25 | Jumbo 6-OL (tackle over) | jumbo | UC or pistol | OL6 L (−0.66, 4.6) reports eligible; Y L (−0.6, −4.6); Z (−1.2, 18.7); X (−1.2, −18.7); RB (−7, 0) | 6 OL + Y on the line = 7 |

Library rule for writers: on each side **exactly one player is the end**; every other on-line player on that side
is an ineligible lineman. If a TE should be eligible he must be the end (WR outside him off the ball), or he must
be off the ball himself (wing / flex).

Canonical spot list for the code table (same as the tables above). Strong =
left. All OL fixed. "on" = on the line.

```
F01 GunDoubles10   gun  WR1 on(-0.6,18.7) SLOT(-1.2,9.4) SLOT2(-1.2,-9.4) WR2 on(-0.6,-18.7) RB(-5,-1.5)
F02 GunDoublesYflex11 gun WR1 on(-0.6,18.7) SLOT(-1.2,9.4) TE(-1.2,-10.1) WR2 on(-0.6,-18.7) RB(-5,1.5)
F03 GunDoublesY11  gun  Z on(-0.6,18.7) SLOT(-1.2,9.4) TE on(-0.6,-4.6) X(-1.2,-18.7) RB(-5,1.5)
F04 GunTrips11     gun  Z on(-0.6,17.7) SLOT(-1.2,11.1) TE(-1.2,6.7) X on(-0.6,-18.7) RB(-5,-1.5)
F05 GunTrey11      gun  Z(-1.2,17.7) SLOT(-1.2,11.1) TE on(-0.6,4.6) X on(-0.6,-18.7) RB(-5,-1.5)
F06 GunTripsNub12  gun  Z on(-0.6,17.7) U(-1.2,11.1) X(-1.2,6.7) Y on(-0.6,-4.6) RB(-5,1.5)
F07 GunBunch11     gun  TE on(-0.6,7.6) Z(-1.7,8.9) SLOT(-1.7,6.3) X on(-0.6,-18.7) RB(-5,-1.5)
F08 GunStack11     gun  Z on(-0.6,14) SLOT(-2.1,14.5) TE on(-0.6,-4.6) X(-1.2,-18.7) RB(-5,1.5)
F09 GunEmpty3x2    gun  Z on(-0.6,17.7) SLOT(-1.2,11.1) RB(-1.2,6.7) TE(-1.2,-9.4) X on(-0.6,-18.7)
F10 GunEmptyQuads  gun  Z on(-0.6,18.7) SLOT(-1.2,13.5) TE(-1.2,9) RB(-1.2,5.5) X on(-0.6,-18.7)
F11 PistolDoublesY pist Z on(-0.6,18.7) SLOT(-1.2,9.4) TE on(-0.6,-4.6) X(-1.2,-18.7) RB(-7,0)
F12 GunCondensedY  gun  F03 with Z on(-0.6,11) SLOT(-1.2,6.1) X(-1.2,-11)
F13 AceTwinTE12    uc   Y on(-0.6,4.6) Z(-1.2,18.7) U on(-0.6,-4.6) X(-1.2,-18.7) RB(-7,0)
F14 AceWing12      uc   Y on(-0.6,4.6) U(-1.2,5.8) Z(-1.2,18.7) X on(-0.6,-18.7) RB(-7,0)
F15 GunYoff12      gun  Y on(-0.6,4.6) Z(-1.2,18.7) U(-1.2,-9.4) X on(-0.6,-18.7) RB(-5,-1.5)
F16 IPro21         uc   Y on(-0.6,4.6) Z(-1.2,18.7) X on(-0.6,-18.7) FB(-4.5,0) RB(-7,0)
F17 OffsetI21      uc   F16 with FB(-4.5,+1.5) strong | (-4.5,-1.5) weak
F18 SplitPro21     uc   Y on(-0.6,4.6) Z(-1.2,18.7) X on(-0.6,-18.7) FB(-5,2) RB(-5,-2)
F19 GunSniffer21   gun  Z on(-0.6,18.7) FB(-1.5,3.8) Y on(-0.6,-4.6) X(-1.2,-18.7) RB(-5,-1.5)
F20 PistolWing21   pist Y on(-0.6,4.6) FB(-1.2,5.8) Z(-1.2,18.7) X on(-0.6,-18.7) RB(-7,0)
F21 HeavyAce13     uc   Y on(-0.6,4.6) F(-1.2,5.8) U on(-0.6,-4.6) X(-1.2,-18.7) RB(-7,0)
F22 Tight13        uc   Y on(-0.6,4.6) F(-1.2,7.5) U on(-0.6,-4.6) X(-1.2,-11) RB(-7,0)
F23 JumboI22       uc   Y on(-0.6,4.6) U on(-0.6,-4.6) X(-1.2,-11) FB(-4.5,0) RB(-7,0)
F24 GoalLineI      uc   Y on(-0.6,4.6) F(-1.2,5.8) U on(-0.6,-4.6) FB(-4.5,0) RB(-7,0)
F25 Jumbo6OL       uc   OL6 on(-0.66,4.6) Y on(-0.6,-4.6) Z(-1.2,18.7) X(-1.2,-18.7) RB(-7,0)
```

Each line: 5 OL + the "on" players = 7 on the line (F09/F10: 5 OL + 2 = 7; F25: 6 OL + Y = 7). Splits are written
for the middle of the field; the split rules (§4.2) recompute #1/#2/#3 for the hash and the condensed flag.

### 4.4 Formation mix by personnel (defaults, scheme data)

| Group | Formations and weights [est, anchored on 04 §2] |
|---|---|
| 10 | F01 .60, F09 .25, F10 .05, F04-style trips .10 |
| 11 | F03 .22, F02 .10, F04 .15, F05 .15, F07 .07, F08 .05, F09 .08, F11 .06, F12 .12 |
| 12 | F13 .25, F14 .20, F15 .20, F06 .12, F22-style 2x1 .08, F09 (empty) .05, F16 with U as FB .10 |
| 13 | F21 .45, F22 .40, F06 with 3rd TE .15 |
| 21 | F16 .25, F17 .25, F18 .05, F19 .25, F20 .15, empty .05 |
| 22 | F23 .70, F17-style with 2 TE .30 |
| jumbo | F25 .80, F23-style with OL6 .20 |
| goal | F24 1.0 |

QB alignment: league 2025 about 35 % under centre, 5 % pistol, 60 % gun [src: 04 §2.1]; under-centre share is per
formation (F13, F14, F16-F18, F21-F25 default UC; F11, F20 pistol; others gun) and the scheme's `underCenter` dial
reweights formations to hit its target.

---

## 5. Legal formation checks

Run on the formation **as set** (after any shift) and again at the snap for motion. AI formations are legal by
construction; the check guards hand-built plays and the human's formation editor. A failed check at the snap is a
foul (5 yd) only when `Rules::presnap_fouls` is on; otherwise the play is refused and logged as a bug.

| # | Check | Rule (sim) | Foul | Source |
|---|---|---|---|---|
| 1 | Seven on the line | count players with x in the on-line band ≥ 7 | illegal formation, 5 yd | NFL Rule 7-5-1 [src] |
| 2 | At most four backs | players with x ≤ −1.0 ≤ 4 (11 − 7) | illegal formation | [src] |
| 3 | No grey zone | nobody with −1.0 < x < −0.9 (except the UC QB, who is at −1.2) | illegal formation | **S** |
| 4 | Ends | on each side, the on-line player with the largest |y| is the **end** | — | [src] |
| 5 | Eligibles | eligible = the two ends + every back, except a **T-formation QB** (under centre) | — | [src: NFL Rule 8-1] |
| 6 | Covered player | an on-line player who is not an end is ineligible, whatever his number; he may not be a route target and may not go downfield more than 1 yd before a forward pass crosses the line | ineligible downfield (area 3/4), illegal touching | [src] |
| 7 | Numbers | eligible spots must hold eligible numbers (1-49, 80-89 since 2021); a 50-79 number in an eligible spot must have **reported eligible** this snap (jumbo OL6); a reported player must line up eligible | illegal formation | [src: 2021 jersey rule] |
| 8 | Five ineligible linemen | at least five of the on-line players wear 50-79 (or are reported ineligible) | illegal formation | [src] |
| 9 | Shift set | after two or more players move, all 11 must be stationary together for **≥ 1.0 s** before the snap | illegal shift, 5 yd | NFL Rule 7-4 [src] |
| 10 | One in motion | at the snap at most one player moving (speed > 0.3 m/s) | illegal shift / motion | [src] |
| 11 | Motion man is a back | the moving player has x ≤ −1.0 at the snap | illegal motion | [src] |
| 12 | Not toward the line | the motion man's velocity toward the defence at the snap ≤ 0.2 m/s (parallel or backward) | illegal motion | [src] |
| 13 | Under-centre QB motion | if the UC QB moves, he must stop for 1.0 s before another player moves | illegal shift | [src: NFL video rulebook] |
| 14 | Defence onside | every defender x ≥ +0.3 (sim DL at +0.77) at the snap | offside / encroachment | **S** |
| 15 | Spacing | no two bodies within 1.0 yd (stack 1.2 deep) | — (setup error) | [est] |

Notes:
- A player who **moves from the line to the backfield** and stops is part of a shift (rule 9); if he keeps
  moving he is the motion man (rules 10-12).
- Ball outside the hash is not possible; the sim does not model the offence choosing the spot on a try.
- Real foul rates for planning `presnap_fouls` (later): false starts are by far the most common pre-snap foul;
  illegal formation / shift / motion together are rare (well under one per team-game) [est]. Tie them to a
  **discipline** rating when penalties beyond holding are built (rulebook §20).

---

## 6. Motion and shifts

### 6.1 The pre-snap phase
The sim starts at the snap today. Add a **pre-snap phase** of up to 3.0 s (`t` from −T to 0):
1. **Set** (t = −T): everyone at formation spots. Defence aligns to the formation (§9).
2. **Shift** (optional, `t ∈ [−T, −T + 1.2]`): 2+ players move to a second formation's spots at 70 % of top speed
   [est], then everyone sets. Snap no earlier than 1.0 s after the last shifter stops (rule 9). Defence re-aligns
   to the new formation (strength re-declared) with each defender's reaction lag (rulebook §2).
3. **Motion** (optional): one player runs a motion path (§6.2). Defence answers (§10).
4. **Snap** (t = 0) at the **snap trigger** for that motion type (when the motion man reaches his snap point).

Cost: the phase is kinematic for the offence (paths are known) and uses the normal defender steering for the
defence, so it is cheap; it uses the sim RNG and stays deterministic.

### 6.2 Motion types

Speeds are fractions of the player's top speed. "Snap point" = where he is when the ball is snapped.

| Type | Who | Path (strong = left, starting spot → snap point) | Speed | Snap trigger | Rate of motion snaps [est] | What it is for |
|---|---|---|---|---|---|---|
| **Across / zip** (motion and set) | Z, SLOT, TE, H | across the formation to a new detached spot on the other side (e.g. slot (−1.2, 9.4) → (−1.2, −6.7) making 3x1); stops ≥ 0.3 s before the snap | 0.55 | 0.3-1.0 s after he sets | .30 | changes strength and numbering; man / zone tell |
| **Across at the snap** ("fly-by") | SLOT, Z | same line, still moving at the snap at y about 0 to −3 | 0.65 | when he crosses y = 0 (± 1 yd), at x = −1.5 | .08 | release with speed, leverage flip |
| **Jet** | Z, SLOT | flat, at x = −1.5 for gun (−1.0 UC), from his spot toward the ball and past it | 0.95 | when he is 2.0 yd from the ball's y (gun mesh at the QB) | .18 | sweep threat, LB eye test, flat release |
| **Orbit** | SLOT, Z | goes behind the QB (x = −6.5 gun / −3 UC) the other way, loops toward his own side | 0.85 | when he is behind the QB (|y| < 1) | .07 | reverse-flow threat, screen |
| **Short / tip / cheat** | WR, TE | 2-4 yd toward the ball to a condensed / nasty spot, sets | 0.4 | 0.5 s after he sets | .18 | crack and stack angles, condensed |
| **Return / yo-yo** | SLOT, Z | starts across, reverses at the ball, returns toward his side | 0.6 | when back at his side's slot spot or still moving out | .04 | beats switch / bump |
| **Exit / empty** | RB | from the backfield out to #3 (−1.2, 6.7) or wider | 0.6 | when set or at the snap | .07 | empty; LB on RB must walk out |
| **In-to-block ("bomber", wham)** | WR, TE, FB | from a detached spot into the box (to (−1.2, ±4.4) wing, or across behind the line for a wham / arc) | 0.55 | at the snap, just before reaching his landmark | .08 | run blocker angle |

Duration: motion lasts 0.8-2.5 s (pre-snap 3.0 s cap) [est].

### 6.3 Shift types (two or more players)
| Shift | Example | Rate of shift snaps [est] |
|---|---|---|
| Re-set the strength | TE and Z both flip sides (F03 → mirrored F03) | .30 |
| Heavy to spread | 12 Ace (F13) → empty (F09-style) | .20 |
| Spread to heavy | WRs in to condensed / nasty, wing in | .25 |
| Backfield re-set | I-form → offset / split | .25 |

Shift-to-tempo: snap as soon as rule 9 allows (1.0 s set) to beat a defence that waits for the final look [src: 04
§3.5].

### 6.4 Motion selection (offence data)
- Motion or shift on a snap: `motion.rate` (league 2025: 63.9 % [src: PFF]; 2-minute 41 %, 1st quarter 72 %
  [src]).
- Of those, motion at the snap: `atSnapRate` / `rate` ≈ 0.25/0.62 = 0.40 [src trend: 22 % of snaps at the snap in
  2023, est 25 % now].
- Shift share of motion snaps: 0.25 [est].
- Type weights: §6.2 last column (scheme data). Screens use motion on 75 %+ [src].
- No motion in the last 2 min of a half when the clock runs and the offence trails (hurry-up), except exit [est].

### 6.5 What motion tells the QB (offence's read)
Defined by the defensive answer (§10), measured by the sim, read by the QB with his own perception.

| Observation (sim measures it during motion) | Definition | Real meaning |
|---|---|---|
| **Travel** | a defender's y moved ≥ 60 % of the motion man's y change, he crossed the ball's y with him, and stayed within 4 yd of him laterally | man (lock); a zone bump by a safety can look like it |
| **Bump** | two or more defenders on the gaining side moved 1-4 yd laterally toward the motion and nobody travelled | zone |
| **Spin / rotation** | a safety's depth changed by ≥ 3 yd during the motion (one down, one up) | single-high rotation coming; the shown shell was a disguise |
| **No reaction to a jet** | no defender moved > 1 yd | pre-set zone (backside defender has the jet) |
| **Strength change** | pass strength flipped (§9.1) | numbering changed; check the defence's re-count |
| **Leverage** | the motion man's defender's inside / outside shade relative to him at the snap | release and route choice (area 3) |

### 6.6 Interface: the motion tell packet (to area 3)

```
struct MotionTell {
  bool  had_motion;   bool travel; int travel_by;   // defender index or -1
  bool  bump;  bool spin;  bool strength_flip;
  float p_man_after;    // the QB's man belief after the motion (below)
};
```
Belief update [est; ESPN found the motion edge three times larger vs man, +0.12 vs +0.04 EPA, src]:
- Prior `p_man` from the shown shell: single-high 0.40, two-high 0.15 (league man rate about 25-28 % of snaps,
  more from single-high) [est].
- Likelihoods: P(travel | man) = 0.85 (lock teams; switch teams 0.30), P(travel | zone) = 0.10; P(bump | zone) =
  0.75, P(bump | man) = 0.15.
- The QB **perceives** the event with chance `0.55 + 0.4 · decisions` (rating / 100); if he misses it the belief
  stays at the prior. Bayes update otherwise.
- Disguise counters it: a man team with `switch` (§10.2) or a zone team using a safety to travel (looks like
  lock) feeds the wrong likelihoods by design.

---

## 7. Defensive packages

### 7.1 Packages (bodies) and their back-seven slots

| Id | Label | DL / LB / DB | Players (depth.json slots) | Who fills the 7 back-seven roles |
|---|---|---|---|---|
| `base43` | Base 4-3 | 4 / 3 / 4 | DE1 DE2 DT1 DT2 / SAM MIKE WILL / CB1 CB2 FS SS | SAM, MIKE, WILL, CB1, CB2, FS, SS |
| `base34` | Base 3-4 | 3 (+2 OLB on the line) / 2 ILB / 4 | DE DT(NT) DE + OLB OLB / MIKE WILL / CB1 CB2 FS SS | MIKE, WILL, CB1, CB2, FS, SS + 1 OLB who drops (call) — the other OLB is a front player |
| `nickel` | Nickel 4-2-5 | 4 / 2 / 5 | DE DE DT DT / MIKE WILL / CB1 CB2 NCB FS SS | NCB, MIKE, WILL, CB1, CB2, FS, SS |
| `bignickel` | Big nickel 4-2-5 | 4 / 2 / 5 (3 S) | as nickel, NCB slot filled by a safety (role "Big nickel") | as nickel |
| `dime` | Dime 4-1-6 | 4 / 1 / 6 | DE DE DT DT / MIKE (sub LB) / CB1 CB2 NCB DIME FS SS | NCB, DIME, MIKE, CB1, CB2, FS, SS — **the sim's current set** |
| `dollar` | Dollar 3-1-7 / 4-0-7 | 3-4 / 0-1 / 7 | Hail Mary and end-of-half | 7 DBs |
| `heavy` | Short yardage 4-4-3 / 5-3-3 | 4-5 / 3-4 / 3 | `short_yardage_def` | 3 LB, 1 S in box, CB1 CB2, FS |
| `goalline` | Goal line 5-3-3 / 6-2-3 | 5-6 / 2-3 / 3 | `goal_line_def` | LBs, CB1 CB2, SS |

A 3-4 with the OLBs standing on the line and a 4-3 Under with the Sam on the line both give a five-man surface;
which players are on the line is area 2's front call. Area 1 only says which back-seven players **may** walk down.

### 7.2 Mapping to the seven coverage slots (D0-D6)
`coverage.cpp` assigns jobs to D0-D6 by side: D0 left corner, D1 right corner, D2 left overhang, D3 right
overhang, D4 middle (Mike), D5 left safety, D6 right safety. Alignment fills them by **side after strength**, so
existing coverage code runs unchanged at step 1:

| Slot | dime (today) | nickel | base 4-3 | base 3-4 | big nickel |
|---|---|---|---|---|---|
| Overhang, strong side (D2 or D3) | NCB | NCB | SAM | dropping OLB or WILL | big-nickel S |
| Overhang, weak side | DIME | WILL | WILL | WILL | WILL |
| D4 middle | MIKE | MIKE | MIKE | MIKE | MIKE |
| Corners | CB1 to the field (or to the X when shadowing), CB2 | | | | |
| Safeties | FS weak / middle, SS strong (or by field / boundary: §9.1) | | | | |

The nickel's second LB (WILL) as the weak overhang plays from a box depth (§9.4 "Box" mode) when there is no
detached #2 weak. A base 4-3 vs a 4-wide set puts the SAM on a slot: allowed (a **check**, §8.4), with his ratings.

### 7.3 Package rates (targets)

| Season | Base | Nickel (incl. big nickel) | Dime | Source |
|---|---|---|---|---|
| 2023 | 20.5-21.2 % | 67.2 % | 9.9 % | NGS / PFF [src] |
| 2024 | 22.7-23.5 % | 65.2 % | 9.9 % | PFF / MatchQuarters [src] |
| 2025 | 27-29.7 % | 59-61 % | 9.4 % | PFF / NFL.com / MatchQuarters [src] |
| Sim default target | **26-30 %** | **58-62 %** | **9-11 %** | heavy / goal line 2-3 %, dollar < 0.5 % [est] |

Big nickel: no reliable public league rate (search found only conflicting low-quality figures). Default 4-6 % of
snaps, mostly vs 12 and 21 [est]; Fangio / Lions-type DCs 10-15 % [est].

---

## 8. Personnel matching

### 8.1 Order of decisions (real procedure)
1. Offence picks **personnel** (play caller) and sends it in; the sideline signals the grouping.
2. If the offence substituted (or huddled; §11), the defence picks its **package** from the table below, using
   only personnel, down, distance, field zone, clock and score (rulebook §12, decision 19).
3. Offence breaks the huddle into a **formation**; the defence **aligns** (strength, numbering, checks). Package
   can no longer change.
4. Coverage and front calls (areas 2 and 3) may be filtered by formation (e.g. a check to a trips rule).

### 8.2 Response table: early downs (1st and 2nd, between the 20s)
Shares of defensive package. Sources: PFF 2018-20 and NFL.com 2025 [src] for the anchored cells; the rest [est].

| Offence | base | nickel | big nickel | dime | heavy / GL | Anchor |
|---|---|---|---|---|---|---|
| 11 | .05 | .82 | .03 | .10 | 0 | 5+ DB vs 11 on 95.6 % of all snaps 2025 [src]; dime 13 % vs 11 on early downs 2018-20 [src] |
| 10 | 0 | .65 | 0 | .35 | 0 | 60/40 conventional / unconventional [src] |
| empty (any) | .02 (check) | .60 | 0 | .38 | 0 | [est] |
| 12 | .60 | .28 | .12 | 0 | 0 | 60/40 base / sub [src]; 2024 Eagles 44.9 % base [src] |
| 21 | .65 | .27 | .08 | 0 | 0 | 60/40 [src]; base vs 21 worth 0.14 EPA [src] |
| 13 | .75 | .05 | .15 | 0 | .05 | [est] |
| 22 | .55 | 0 | .10 | 0 | .35 | [est] |
| jumbo | .45 | 0 | .10 | 0 | .45 | [est] |
| goal line | .10 | 0 | 0 | 0 | .90 | [est] |

### 8.3 Situation overrides (replace the early-down row)

| Situation | vs 11 / 10 / empty | vs 12 / 21 | vs 13 / 22 / jumbo / goal | Source |
|---|---|---|---|---|
| 3rd/4th and 1-2 | base .08, nickel .80, dime .02, heavy .10 | base .55, heavy .35, nickel .10 | heavy / GL .70, base .30 | [est] |
| 3rd/4th and 3-6 | nickel .70, dime .30 | nickel .60, base .30, big nickel .10 | base .60, heavy .25, nickel .15 | [est] |
| 3rd/4th and 7-10 | nickel .55, dime .43, dollar .02 | nickel .70, dime .20, base .10 | base .50, nickel .50 | dime 43 % on 3rd-and-7-10 [src: PFF] |
| 3rd/4th and 11+ | dime .60, nickel .35, dollar .05 | nickel .55, dime .40, base .05 | nickel .70, base .30 | [est] |
| Goal to go inside the 3 | nickel .40, base .30, GL .30 | GL .60, base .40 | GL .90, base .10 | [est] |
| Two-minute (offence trailing, last 2 min of half) | nickel .45, dime .50, dollar .05 | nickel .70, dime .30 | nickel .50, base .50 | dime ×2 [src: 04 §8.3, est] |
| Hail Mary (≤ 5 s, 40+ yd to go) | dollar .80, dime .20 | | | [est] |

### 8.4 Coordinator dials (scale the rows, then renormalise)
- `smallBall` (0-100, 50 = league): base share × (1.6 − 1.2·r), moved into nickel (2025 Seahawks nickel on
  77.8 % of snaps vs offensive heavy packages; no other team above 60.5 % [src]).
- `matchBig` (0-100): nickel → base / big nickel × (0.4 + 1.2·r) (2025 Lions base 82.3 % on 1st downs [src]).
- `dimeLean` (0-100): dime × (0.5 + r) on 3rd and long.
- **Formation checks** (alignment, not packages): base on the field vs a detached formation → the SAM / WILL plays
  the slot with overhang rules and the safety takes the back ("check"; 04 §5.4); dime vs heavy → no change, the
  dime plays the box overhang with walk-down rules (and pays in the run game: the "nickel tax" ~0.1 EPA per rush
  in 2025 [src]).

### 8.5 Expected league result (check the arithmetic after tuning)
With 2025 offence mix (11 .58, 12 .22, 13 .055, 21 .06, 22 .03, 10/empty .03, jumbo .02) and the early-down table,
base ≈ 0.58·.05 + .22·.60 + .055·.75 + .06·.65 + .03·.55 + .02·.45 ≈ **0.267** before 3rd-down overrides (which
move 3-5 points from nickel to dime). Dime ≈ 0.58·(0.75·.10 + 0.25·0.38) + 0.03·0.36 ≈ **0.11**. Nickel ≈ the rest
(**0.60**). Matches §7.3.

---

## 9. Defensive alignment rules

### 9.1 Strength calls

**Pass strength** (coverage): options in `DefAlign.passStrength`:

| Option | Rule (in order; first that decides) | Default users [est] |
|---|---|---|
| `receivers` (default) | side with more eligible receivers **detached or attached, not counting the back** → 2x2 tie: TE side (attached TE counts as the run side, detached TE counts as a receiver) → field → the back's offset side → the call's lean | most defences (≈ 60 %) |
| `field` | field side always (secondary), front by the TE | quarters / field-boundary teams (≈ 25 %) |
| `boundary` | boundary side (used to put the rover / SS to the short side) | rare (≈ 5 %) |
| `te` | TE side; no TE → `receivers` | old 4-3 teams (≈ 5 %) |
| `back` | the back's offset side (gun RB) | rare |
| `lean` | the existing 50/50 roll (rulebook §1) | test only |

A 3x1 always sets pass strength to the 3 side under every option except `field` / `boundary`, which keep the
secondary to the field and **must** use a trips check (§9.6) when trips is into the boundary.

**Run strength** (front, area 2 consumes it): attached TE side (inline or wing) → two TEs: the side with the wing,
then the side with two attached → no TE: the back's offset side (FB offset, or gun RB's side) → field → pass
strength. Pistol / I with a centred back and no TE: field.

**Re-declaring:** strength is recomputed (a) after a shift, (b) when an across or exit motion **sets**, (c) when an
at-snap motion crosses the ball's y (counts to the side he is going to). Run strength (the front) is **not**
re-declared on motion (DL can't re-set); only on a shift with ≥ 1.5 s between the last shifter stopping and the
snap [est]. LBs re-declare (bump, §10).

### 9.2 Receiver numbering
- Per side, eligible receivers (§5 rule 5, not the QB) sorted by |y| descending: #1, #2, #3, #4. The back(s) in
  the backfield (x ≤ −3) are numbered last, to the side they are offset to; a centred back (I, pistol, ace) counts
  to the **pass-strength side** pre-snap and to the side he releases post-snap (as rulebook §1 / `side_of`).
- Ties: within 0.5 yd of |y| (stack), the shallower player gets the outer number; within a bunch, sort by |y|.
- An inline TE counts as a receiver (#2 or #3); a wing / sniffer too. A covered on-line player is never numbered.
- The FB in the I is #3 or #4 to the strength (before the RB).
- Numbering is recomputed on every strength re-declare. A defender who has not yet seen it (his reaction lag) keeps
  the old number: that lag is where motion busts come from.

### 9.3 Box and gap count (shared with area 2)
- **Box:** defenders with 0 < x ≤ 8 and |y| ≤ E_strong/weak + 2 (E = that side's end man; minimum 5) at the snap
  [est; similar to the 5-yd / 7-yd box in 05 §5.3]. Log `box_count` every snap.
- **Gaps** from the formation: 6 with no attached TE; +1 per attached TE or wing per side (max 1 per side); a QB
  read adds one (area 2).
- Targets: light box (≤ 6) on about 58 % of snaps [src: 00]; mean box count by personnel vs 11 ≈ 6.2, vs 12 ≈ 6.8,
  vs 21 / 13 ≈ 7.1, vs 22 / jumbo ≈ 7.6 [est].

### 9.4 Overhang modes (the D2 / D3 slot, each side)

| Mode | When (that side's #2) | Spot (zone calls) | Man calls |
|---|---|---|---|
| **Apex** | #2 detached and `y2 − E ≤ 8` | x 5, y = midway between #2 and the end man (E + (y2 − E)/2) | on #2: press 20 % or 6.5 off, 0.7 outside shade [sim] |
| **Wide apex** ("box count wins") | #2 detached and `y2 − E > 8` | x 5.5, y = E + 5 | as above |
| **Walk-down** | #2 attached (inline TE or wing) | front decides (area 2): on the line at 9 tech (x 1, y = y_TE + 0.7) or stack (x 4, y = y_TE) | on the TE: x 3, y = y_TE + 0.5 |
| **Box** | no #2 that side (single receiver, nub) | x 4.5-5, y = E + 1 ("50" over the tackle's outside) | on the back if the call gives him the RB |
| **Over #3** (trips, empty) | detached #3 that side | apex between #3 and #2: x 5, y = (y2 + y3)/2 | on #3 |
| **Bunch / stack** | §9.7 | | |

Today's sim spots (D2/D3 at (5, ±9.5) apex in Cover 4, (5, ±10) curl-flat in Cover 3, (5, ±8.5) Cover 2) are the
Apex row against slots at ±9.

### 9.5 Corners, LBs and safeties by coverage family (2x2; #1 at y1, #2 at y2, end man E)

| Player | Cover 2 / Tampa 2 | Cover 3 / 3 Match / fire zone | Cover 4 / Palms / (Cover 6 later) | Cover 1 / 2-Man / Cover 0 |
|---|---|---|---|---|
| Corner | x 5 (sim 4), y = y1 + 1 outside | x 7.5, y = y1 + 0.5; vs condensed #1 (|y1| < 13): x 7, y = y1 + 2 | x 7.5 (Palms 7), y = y1 + 0.5 | press 1 yd (40 % C1 / 50 % C0) or off 7.5 (C1) / 6 (2-Man, C0); shade 0.7 out (C1), 0.5 in (2-Man), 0.7 in (C0) [sim] |
| Overhangs | §9.4 mode, x 5 | §9.4, x 5 (curl-flat) | §9.4, x 5 (apex) | on #2 |
| Mike | x 5, y 0 (Tampa: same) | x 5, y = 1 toward run strength | x 5, y 0 | on the back: x 5, y = back's side 1 |
| Will (nickel / base 2nd LB) | x 4.5, y = ±2 weak (30 over the weak guard) | same | same | on the back / RB rule |
| Sam (base, TE side) | walk-down on the TE or apex | same | same | on the TE |
| Safeties | x 13-14, y = s·clamp(y2 + 1, hash(s) + 1, numTop(s) − 3) — sim (14, ±10) | post: x 13, y = 2 toward pass strength; down safety (buzz) x 8-9, y = 3 inside #2 weak — sim (9, −6) | x 10-11, y = s·clamp(y2 − 2, 3.5, hash(s) + 6) — sim (11, ±7) | C1: FS (13, 0), robber (8.5, 2 toward pass strength) — sim (13, 0), (8, −2); 2-Man: as Cover 2; C0: both in the box per pressure call |

Shown shell (disguise, area 3 owns the rotation): two-high look = both safeties at x 13, y = ±max(hash + 6, 9)
[sim (13, ±9)]; one-high look = post at (13, 2), down safety at (8.5, y2 − 3).

### 9.6 Trips (3x1) checks
Slots below: CB-S / CB-W (trips-side / backside corner), OH-S / OH-W (overhangs), M, SS (trips-side safety), FS
(backside safety). The defence picks the check from its data (`DefAlign.trips[family]`) when the formation is 3x1
(including trey and nub trips); with `field` strength and trips into the boundary the check is mandatory.

| Family | Check | Alignment (trips to the left, #1 y1, #2 y2, #3 y3) | Who has #3 vertical | Default share [est] |
|---|---|---|---|---|
| Cover 3 | **Sky** | SS rotates down to curl-flat: x 8, y = y2 (outside #2); OH-S to hook / seam: apex #2-#3; M to middle hook over #3 (x 5, y = y3 − 2); OH-W (Will) weak hook: x 5, y = −2; FS post (13, y3/2 toward trips) | OH-S carries to 12, then the post | .45 |
| Cover 3 | **Buzz / Seattle** (sim today) | OH-S curl-flat on #2; SS buzz to hook (x 8, y = y3 − 1); M middle hook; Will weak curl | the hook player | .35 |
| Cover 3 | **Mable** | CB-W man on the backside X; trips side Cover 3 rules with FS shading to trips (x 13, y = y3); CB-S deep third | FS | .20 |
| Cover 4 / Palms | **Solo** | CB-W man on X (no help unless #3 stays in); FS (x 11, y = −(hash(−1) + 1)) reads #3: vertical → takes him; else helps on X; trips side quarters on #1 / #2; OH-S walls #3 | FS | .50 |
| Cover 4 | **Poach** | FS at (11, −1) "poaches" #3 vertical from the backside; CB-W man on X with outside leverage | FS | .25 |
| Cover 4 | **Stubbie** | CB-S man on #1; SS and OH-S play palms over #2 / #3; FS deep middle-weak; CB-W quarter on X | SS / OH-S | .25 |
| Cover 2 / Tampa | **Trips 2** | OH-S walls #2; M widens to apex #3 (x 5, y = y3 − 1) and carries him (Tampa runs with him to 20); Will to the middle hole; safeties halves shaded 2 to trips | M | .60 |
| Cover 2 | **Check to Cover 3 Sky / Solo** | per the family above | | .40 |
| Cover 1 | **Robber to #3** | CB-S #1, OH-S #2, SS man on #3 (x 6, y = y3 + 0.7), M on the back, FS (13, y3/3); OH-W has no #2 on his side, so he becomes the robber (8.5, 1 toward trips) | SS (man) | .55 |
| Cover 1 | **Bump** | OH-W slides to #3 (travels pre-snap, man), robber stays | OH-W | .30 |
| Cover 1 | **Lurk (M on #3)** | M man on #3, robber takes the back ("rat") | M | .15 |
| 2-Man | same man pairing as Cover 1 "robber to #3" without the robber; safeties halves shaded 3 to trips | | | |
| Cover 0 | #3 → SS or the weak overhang (bump); the back → M or a green-dog rusher | | | |
| Fire zone | three under: seam-flat trips side apex #2/#3, hook over #3 (x 5, y = y3 − 2), seam-flat weak over the tackle / back | | hook carries to 12, then the post | |

Bust guard (the defence's own check): after numbering, every eligible receiver must have **one** primary owner in man
calls and one underneath zone "match candidate" within 8 yd laterally in zone calls; if not, the alignment function
returns an `unaccounted` receiver and logs it. Target: unaccounted < 2 % of snaps in 3x1, < 5 % after across motion
[est].

### 9.7 Bunch and stack rules (`DefAlign.bunch`)

| Rule | Defenders | Alignment (bunch point at y_b, wings y_b ± 1.3) | Post-snap rule (area 3 implements; release reads from rulebook §2) | Default [est] |
|---|---|---|---|---|
| **Box / triangle** (zone, 4 defenders) | CB-S, OH-S, SS, M | CB-S x 6, y = y_b + 3; OH-S x 4, y = y_b − 2.5; SS x 9, y = y_b + 1; M x 5, y = y_b − 4 | CB: first out deep; OH-S: first out short (flat); SS: first in deep; M: first in short | .40 |
| **In / out** (2 defenders + a third) | CB-S out, OH-S in | CB-S x 5, y = y_b + 2.5; OH-S x 5, y = y_b − 2.5; SS over the top x 10 | out-man takes the first outside release, in-man the first inside; the third (SS) takes the vertical left over | .30 |
| **Man levels** | 3 man defenders | depths 1 (press the point), 3.5, 6, all 1.5 outside their man | pure man, levels avoid picks | .20 |
| **Bingo** | box rules, CB locks #1 if he stays outside | as box | | .10 |

Stack (two receivers): `in/out`: CB x 6, y = y_front + 1 (outside) takes the first outside release; OH x 5,
y = y_front − 1.5 takes the first inside release; both vertical → CB the outer, OH the inner. Man teams vs a stack
use the same in/out exchange (a **banjo**; area 3's switch rule when built) at 70 % or lock with the press man on the
front receiver at 30 % [est].

### 9.8 Other formations

| Formation | Rule |
|---|---|
| **Empty 3x2** | trips rules to the 3 side; 2x2 rules to the 2 side; M aligns at (5.5, 0) over the ball, plays the hole or spies; the "back" job (man on RB) moves to the #3 owner; defence knows no back can block (area 4: pressure with 5+ is cheap) |
| **Empty 4x1** | as 3x1 plus #4: M (or the weak overhang, bumped) takes #4 at apex |
| **Nub (TE alone)** | the nub side is run strength; CB on that side aligns 3 yd outside the TE, x 5 ("cloud ready") or 7 deep in Cover 3; the overhang walks down (§9.4) |
| **Heavy / goal line** | corners on the TEs / wings at x 1-3, y outside shade; safeties at x 5-6 (box); man or Cover 0 / 2-Man inside the 5 (rulebook §12 already raises C0/C1 in the red zone) |
| **Two TEs attached (12 ace)** | both overhangs walk down; base: Sam strong, Will weak at x 4.5 over the weak TE; one safety rotates down (single-high) on 60 % [est] (8th man) |
| **I-form / offset I** | Mike aligns over the FB's side (x 5, y = 1 toward the FB offset); run strength = TE side, FB offset breaks ties |
| **Under centre** | no alignment change; the call sheet's single-high weight × 1.15 and LB depth +0.5 (PA discipline) [est] |
| **Condensed** | corners align 2 yd outside condensed #1s at 6-7 (they must defend the outside break with no sideline help); overhangs apex inside; box count +0.3 on average [est; Defector ties tight formations to more 5-man fronts / blitz, src] |

---

## 10. Defensive answers to motion

### 10.1 Options (`DefAlign.motion`)

| Answer | Coverage | Rule | Default [est] |
|---|---|---|---|
| **Lock (run)** | man calls | the man defender travels with the motion man: mirrors his y with his reaction lag, keeps his depth (press: 1 yd off and inside; off: his cushion), crosses behind the line of defenders | man teams .75 |
| **Switch / trade** | man calls | when the motion man crosses within 2 yd of another receiver, the two defenders exchange men; the defender who started on the motion man stays home | man teams .25 |
| **Bump** | zone and match | every defender on the gaining side moves one receiver outward (overhang → new #2's apex, M → over #3, OH-W slides into the box); the losing side's overhang slides in to box mode | zone teams .70 |
| **Spin (rock-and-roll)** | single-high calls and disguised two-high | when pass strength flips, the safety to the **new** strong side goes down (to x 8-9) and the other goes to the post (x 13-15) | zone .30 when strength flips |
| **Re-declare** | all | pass strength and numbering recomputed (§9.1); front not re-set | always |
| **Ignore (pre-set)** | zone vs jet / orbit at the snap | nobody moves pre-snap; the **jet defender** (`jetDefender`: backside safety / nickel / backside LB) owns the sweep; LBs keep the cutback | zone vs at-snap jets .80 |
| **Check / kill** | two-high calls | when across motion makes 3x1, check to the trips rule (§9.6) | quarters teams .80 |

### 10.2 Timing (who moves when)
- Every defender reacts to what he **sees**, with the rulebook §2 reaction lag (3 + 10·(1 − anticipation) ticks).
- Bump and lock happen during the motion; a defender travelling runs at 0.7-0.9 of top speed, enough to keep up
  with a 0.55-speed across motion [est].
- **At-snap motion** (jet, orbit, fly-by): zone defenders do not bump pre-snap (no time); the post-snap rules and
  the jet defender handle it; man defenders lock and **chase** (start the play behind; the receiver keeps his speed
  advantage: no jam roll for at-snap motion, rulebook §7 press gets "whiff" automatically) [est; matches 09 §5:
  motion at the snap gives a free release].
- **Spin timing** (`snapTiming` dial, 0-100): spin starts when the motion man crosses the ball's y; at 0 the
  safeties move at once (tips the coverage early), at 100 they hold until the snap and rotate at 1.0 of their speed
  after it (protects the look; costs ~1.0-1.5 s to reach a 10-12 yd landmark [src: 06 §2.3]). Default 50 → start
  at the later of crossing + 0.4 s or snap − 0.4 s.
- **Return motion** vs switch: if the motion man reverses after a switch has fired, the switched defenders
  re-switch with chance `0.5 + 0.4·anticipation`; otherwise both stay on their new men and one receiver is
  **unaccounted** (a bust) [est; the KC return-motion example in 04 §3.4].
- **Exit motion** (RB to empty): the defender with the back (M in man) walks out to him (lock) or the overhang on
  that side bumps to the new #3 (zone).
- **In-to-block**: man defender follows into the box; zone ignores (box count +1 for the offence's blockers).

### 10.3 Motion answer by coverage (defaults)

| Call | Across (sets) | Across at the snap | Jet / orbit | Short | Exit |
|---|---|---|---|---|---|
| Cover 1 / 2-Man / Cover 0 | lock .75 / switch .25 | lock (chase) | lock (chase), robber is jet defender | lock | lock (M) |
| Cover 3 / 3 Match | bump + spin .30 if strength flips | bump at snap only for the hook | ignore, backside S jet defender | re-apex | bump |
| Fire zone | bump | ignore | ignore | re-apex | bump |
| Cover 2 / Tampa | bump | ignore | ignore, backside overhang jet defender | re-apex | bump |
| Cover 4 / Palms | bump + check to trips rule | ignore | ignore, backside S | re-apex | bump |

Real anchors: man-coverage share 22.6 % of snaps in 2025 [src: PFF trends]; quarters 17.2 % of pass plays 2025
[src: NFL.com]; the best defences vs motion in 2023 (KC, BAL) rotated **at** the snap [src: The Ringer].

---

## 11. Substitution and the no-huddle lock

Rule: if the offence substitutes, the officials hold the snap until the defence has had a chance to respond; if it
does not, it can snap at will and the defence plays whoever is on the field [src: NFL rule; 04 §4.3].

Sim rules:
1. **Offence substituted** (any personnel change from the previous snap): defence picks a package (§8).
2. **Offence huddled without substituting** (`huddle_runoff` 38 s, rulebook §19): defence may still change package
   (it has time); default it keeps the package unless the table's top choice differs by ≥ 0.25 share [est].
3. **No-huddle with the same personnel** (`hurry_runoff` 14 s, or any snap with < 20 s of runoff): defence is
   **locked** in its package. Its call menu shrinks: disguise × 0.5, simulated pressure / stunts × 0.5, front
   changes limited to its base front for the package [src: 09 §8 mechanism; est factors].
4. **Muddle / sugar huddle** (line up fast, look to the sideline): counts as no-huddle for the defence's package
   (it is locked) but the offence may change the play (the QB "check-with-me").
5. **Mismatch under tempo:** a heavy-personnel offence going empty vs a locked base defence → base uses the check
   alignment (§8.4); a 10-personnel offence vs a locked heavy package → same.
6. **Rates:** league no-huddle 9-12 % of snaps (2023 9.0 %, 2024 12.1 %, 2025 9.9 % [src: PFF]); most of it in
   two-minute; tempo teams up to ~60 % [src, verify].
7. **Guard against exploits:** the human cannot sub and snap faster than the defence's response window (the umpire
   rule). A defence that is locked in a bad package for 3+ consecutive snaps may call a timeout (DC game-management
   rating; area 6 later).

---

## 12. Data tables (defaults; every number tunable)

### 12.1 Offence scheme entry (extends `schemes.json`)

| Field | Default (league) | Source |
|---|---|---|
| personnel 11 / 12 / 13 / 21 / 22 / 10 / empty / jumbo | .58 / .22 / .055 / .06 / .03 / .02 / .02 / .02 (jumbo overlaps; renormalise) | [src: 04 §1.2, 2025] |
| qb underCenter / pistol / gun | .35 / .05 / .60 | [src 2025] |
| dist 2x2 / 3x1 / heavy-tight / empty / bunch-stack tag | .35 / .35 / .15 / .07 / .12 | [est, 04 §2.2] |
| condensedRate | .25 | [est; 11 % in 2016, src] |
| motion.rate (motion or shift) | .62 | [src 63.9 % 2025] |
| motion.atSnapRate | .25 | [src 22 % 2023, trend] |
| motion.shiftShare (of motion snaps) | .25 | [est] |
| motion.types across / fly-by / jet / orbit / short / return / exit / toBlock | .30 / .08 / .18 / .07 / .18 / .04 / .07 / .08 | [est] |
| strongSideField (2x2 call: field vs boundary) | .60 | [est] |
| noHuddleRate | .10 | [src] |

Family presets from 04 §8.2 (west_coast, air_raid, spread, power_run, zone_run) apply unchanged.

### 12.2 Defence scheme entry

| Field | Default | Source |
|---|---|---|
| personnelResponse | §8.2 / §8.3 tables | mixed |
| dials smallBall / matchBig / dimeLean | 50 / 50 / 50 | |
| passStrength | `receivers` | [est] |
| trips per family | Cover 3: sky .45 buzz .35 mable .20; Cover 4: solo .50 poach .25 stubbie .25; Cover 2: trips2 .60 check .40; Cover 1: robber3 .55 bump .30 lurk .15 | [est] |
| bunch | box .40 inout .30 levels .20 bingo .10 | [est] |
| motion man answer | lock .75 / switch .25 | [est] |
| motion zone answer | bump .70 / spin .30 (on strength flip) | [est] |
| snapTiming | 50 | |
| jetDefender | backside safety | [est] |
| shadow (CB1 travels to the best WR) | 0 (off); 15 % of man snaps for a team with an 85+ corner | [est; 06 §7] |

### 12.3 Geometry constants (code)

| Constant | Value (yd) | Source |
|---|---|---|
| Field half-width | 26.67 | rule |
| Hash from the middle | 3.08 | rule [sim] |
| Numbers top / bottom from the sideline | 9 / 7 | rule [sim top] |
| On-line band | −0.9 to −0.3 | **S** |
| Back threshold | ≤ −1.0 | rule |
| Library off-ball depth | −1.2 | [est] |
| TE inline / wing / sniffer offsets | §2.4 | [est] |
| Minimum body spacing | 1.0 | [est] |
| Shift set time | 1.0 s | rule |
| Front re-set after shift | 1.5 s | [est] |
| Pre-snap phase cap | 3.0 s | [est] |
| Motion "travel" threshold | 60 % of displacement, within 4 yd | [est] |

---

## 13. Build order (each step testable on its own)

1. **TE + FB, 12 and 21 personnel, matching base defence.**
   - Add slots TE, TE2, FB to `PassSetup` (receivers stay 5 eligible; a blocking TE/FB is one of them). Formations
     F13 (Ace twin TE), F16 (I-Pro), F17 (offset I), F14 (ace wing) from §4.3; ball still in the middle.
   - Defence package `base43`: SAM, MIKE, WILL into D2/D4/D3 by side; corners and safeties unchanged; overhang
     modes Apex / Walk-down / Box (§9.4) so the SAM sits on the TE. Run strength = TE side (§9.1) replaces the lean
     for the front.
   - Legality check rules 1-8 (static).
   - Area 2 hooks: TE and FB as blockers in zone runs (lead on iso) — reuse rulebook §16-17 machinery.
   - **Test:** every library formation passes; F03-style "WR on the line outside the TE" fails rule 6; box count vs
     12 Ace ≥ 7 on ≥ 60 % of base snaps; 21 vs base run stuff rate higher than 21 vs dime by ≥ 3 points; no
     receiver unaccounted in 2x2.
2. **Field position and hash.** `ball_y`, per-play sidelines / numbers, split rules (§4.2), spot rule. **Test:**
   boundary #1 never closer than 6 yd to the sideline; route clamping unchanged; completion rate to the boundary
   side within 3 points of the field side for outs / hitches (real: outs to the boundary complete more [est]).
3. **Strength and alignment for 11 personnel; nickel.** F02-F05, F11, F12; `nickel` package; pass strength
   options; numbering with TE; Apex rules vs detached TE; safety formulas (§9.5) replace fixed y. **Test:** sim
   spots for 2x2 10-personnel reproduce today's rulebook §3 spots within 0.5 yd (regression); 3x1 numbering
   correct.
4. **Trips checks and under centre / pistol QB.** §9.6 checks; QB spot −1.2 / −4 (area 3/4 give the drops and the
   under-centre mesh). **Test:** unaccounted < 2 % vs 3x1; trips #3 vertical completion vs Cover 3 Sky near the
   2x2 seam rate (no exploit, ±5 points).
5. **Personnel matching and the call sheet's personnel pick.** §8 tables and dials, offence personnel mix (§12.1)
   and formation mix (§4.4). **Test:** package shares hit §7.3 within ±3 points over 20 simulated seasons;
   5+ DB vs 11 ≥ 93 %.
6. **Motion (across, jet, short, exit) and defensive answers** (lock, bump, spin, ignore, re-declare), pre-snap
   phase, `MotionTell` for area 3. **Test:** travel seen on ≥ 70 % of man-call motion snaps and ≤ 15 % of zone;
   motion EPA edge vs man ≥ 2× vs zone (real 0.12 vs 0.04).
7. **Heavy: 13, 22, jumbo 6-OL, goal line;** packages `heavy`, `goalline`, `bignickel`. **Test:** run rates by
   personnel (§3.2) within ±5 points; 6-OL runs 70-76 %.
8. **Empty, 10, dime, bunch, stack, nub.** **Test:** dime on 3rd-and-7-10 ≈ 43 %; bunch vs man pick rate higher
   than 2x2 (rulebook §8 rubs) without bunch completion above +10 points vs the 2x2 rate.
9. **Shifts, return / orbit / fly-by motion, switch.** **Test:** return motion busts a switch at 15-30 % [est];
   shift-to-tempo snaps at 1.0-1.3 s after set.
10. **Tempo and the substitution lock** (§11). **Test:** locked package mismatches appear only on no-huddle
    snaps; no-huddle 9-12 %.

---

## 14. Tuning targets (measure per run, over ≥ 20 seasons of AI games unless noted)

| Measure | Target | Source |
|---|---|---|
| Personnel 11 / 12 / 13 / 21 / 22 / 10+empty / 6-OL | 56-60 / 20-24 / 4-7 / 5-7 / 2-4 / 2-5 / 2-5 % | [src: 2025] |
| 2+ TE snaps | 30-34 % | [src: Sharp 33 % 2025] |
| Under centre / pistol / gun | 33-37 / 4-6 / 58-62 % | [src] |
| Play-action share of under-centre dropbacks | ≥ 70 % (area 4) | [src: 75 %+ wk 1 2026] |
| Formation 2x2 / 3x1 / heavy-tight / empty | 30-40 / 30-40 / 12-18 / 5-9 % | [est] |
| Empty share of dropbacks | 12-15 % | [src: SIS 14.3 % 2020] |
| Condensed | 20-30 % | [est] |
| Motion or shift | 60-66 %; 1st quarter ~72 %, two-minute ~41 % | [src] |
| Motion at the snap | 20-27 % | [src trend] |
| Completion with motion vs without | +3 to +6 points (real 64.9 vs 59.7) | [src] |
| Motion EPA edge vs man / vs zone | ~0.12 / ~0.04 per play (ratio ≥ 2) | [src: ESPN] |
| Base / nickel / dime / heavy | 26-30 / 58-62 / 9-11 / 2-3 % | [src 2025] |
| 5+ DBs vs 11 | 93-97 % | [src 95.6 %] |
| Base vs 12 / vs 21 | 55-65 % / 58-70 % | [src: 60/40] |
| Dime on 3rd and 7-10 | 38-48 % | [src 43 %] |
| Light box (≤ 6) | 55-60 % of snaps | [src] |
| EPA, 21 vs base minus 21 vs sub | ≈ −0.14 (sub worse for the defence) | [src: PFF] |
| EPA, 11 vs dime minus vs nickel (early downs) | ≈ −0.06 | [src: PFF] |
| Run rate by personnel | §3.2 ±5 points | [src] |
| Unaccounted receivers (busts) | < 2 % of 3x1 snaps; 3-6 % after strength-flipping motion | [est] |
| Illegal formations from AI | 0 | — |
| No-huddle | 9-12 % | [src] |

---

## 15. Failure modes (and how to detect them)

| Failure | What it looks like | Detect / fix |
|---|---|---|
| **Covered TE** | an inline TE targeted while a WR is on the line outside him | legality rule 6 on every snap; library lint at load |
| **Label-matching exploit** | offence flexes 12 into empty vs base and throws on LBs every snap | log EPA by (personnel, formation, package); the base "check" alignment (§8.4) must hold the pass EPA within +0.15 of nickel vs the same set; flag > +0.3 over 500 snaps (00 §4 tier 3 rule) |
| **Small-ball exploit** | 13 / 22 runs vs nickel / dime gain > +0.2 EPA | box count and run stuff rate by package; area 2's walk-down overhang must make nickel pay ~0.1/rush, not more |
| **Tempo lock abuse** | the human subs into 13, then no-huddles every snap vs dime | lock applies only if the defence was **already** in that package when the offence didn't sub; offence subbing always unlocks |
| **Motion strength flip busts too often** | across motion → open receiver > 10 % of snaps | unaccounted log; raise re-declare lag only via anticipation, not dice |
| **Motion never matters** | travel / bump packet ignored, same EPA with and without motion | check the QB belief update (area 3) and the at-snap free release |
| **Strength flip by the hash** | 2x2 strong side swings every play with `field` and the front never sees the TE | run strength always from the TE first (§9.1) |
| **Splits out of bounds / clipped routes** | field-side #1 at 22 yd + an out route clamped at the sideline | split cap 20, route clamp check; log clamped routes |
| **Overlapping bodies at the snap** | physics starts in contact (instant hands lock) | spacing rule 15; assert in debug builds |
| **Defender offside** | walked-down Sam at x < 0.3 | rule 14 clamp |
| **Trips into the boundary with field strength** | backside safety over nothing, trips side 3-on-2 | mandatory trips check (§9.1) |
| **Base vs empty with no check** | LB 1-on-1 with a WR every snap | the check alignment; log the EPA of base-vs-empty |
| **Determinism** | replays diverge after motion | all pre-snap rolls from the play's RNG; the pre-snap phase is in the hash |
| **Personnel diversity dead** | AI always 11 or always the top formation | variety floor: each formation in a scheme's list ≥ 3 % of its personnel group's snaps [est] |

---

## 16. Sources

Broad notes (same folder): `04-formations-personnel.md` (all personnel, formation, motion, tempo and package rates,
with their sources: PFF, NFL.com / NGS, ESPN, Sharp, SIS, SumerSports, StatsBomb, MatchQuarters, The Ringer,
Defector), `06-coverage-pressure.md` (disguise, rotations, shadow), `09-counters.md` (personnel EPA matrix, motion,
tempo), `05-defence-fronts.md` (technique and gap tables assumed from area 2), `01-offence-systems.md`. Sim:
`docs/rulebook.md`, `sim/src/passplay.cpp`, `sim/src/coverage.cpp`, `sim/include/footballsim/passplay.h`,
`data/roster/depth.json` (topics worktree).

New in this pass:
- [NFL Video Rulebook: Illegal Formation](https://operations.nfl.com/learn-the-game/nfl-basics/rookies-guide/nfl-video-rulebook/illegal-formation/) — seven on the line, five-yard foul.
- [NFL Video Rulebook: Illegal Shift](https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/illegal-shift) — set after a shift, T-formation QB motion.
- [NFL Video Rulebook: Pre-snap fouls](https://edge-operations.nfl.com/the-rules/nfl-video-rulebook/pre-snap-fouls).
- [Motion (gridiron football), Wikipedia](https://en.wikipedia.org/wiki/Motion_(gridiron_football)) — one man in motion, backs only, not toward the line.
- [Giants.com: 2021 rule changes, jersey numbers](https://giants.com/news/nfl-rule-changes-for-2021-jersey-number-expansion-overtime-preseason-schedule) — eligible 1-49 / 80-89, OL 50-79.
- [Coaches Insider: stacking wide receivers](https://coachesinsider.com/football/stacking-wide-receivers-and-pass-concepts/) and receiver-split playbook material found via search (boundary "bottom of the numbers", field from the hash, trips #1 a yard inside) — split conventions, paraphrased.
- [Queer Football Breakdowns: a pro-style formation system](https://queerfootballbreakdowns.substack.com/p/a-pro-style-formation-system) — formation naming conventions.
- [PFF: five schematic trends of 2025](https://www.pff.com/news/nfl-is-evolving-five-schematic-trends-that-have-shaped-the-2025-season) — man 22.6 %, base 29.6 %.
- [NFL.com: the coverage taking the NFL by storm](https://www.nfl.com/_amp/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm) — quarters 17.2 % of pass plays.
- [CBS Sports: schematic shifts 2025](https://www.cbssports.com/nfl/news/schematic-shifts-defining-first-quarter-2025-nfl-season-reminiscent-of-early-2000s) — trips-side LB out of the box to keep four over three.
- [Football Film Room: defending trips bunch](https://footballfilmroom.substack.com/p/defending-trips-bunch) — man levels vs releases.
- [Defector: formations are getting tighter](https://defector.com/blitzing-is-more-common-because-formations-are-becoming-tighter) — formation width, five-man fronts.

Not found (left as estimates): league rates for trips checks (Solo / Poach / Sky), big-nickel share, lock vs switch
share, bunch-rule shares, shift rate. Whether 2026 rule changes touched pre-snap motion was not confirmed by search;
the rules above use the long-standing motion rule (one man, a back, not moving forward at the snap).
