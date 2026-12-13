# Rulebook: how the sim plays football

What the sim actually does, rule by rule, with the numbers as they are in the code. This is
the as-built rulebook. The research behind it is in `reports/` (what NFL teams do); this file
says which parts the sim uses and how. Game rules (clock, downs, scoring, kicks) are data in
`fsim::Rules` (`sim/include/footballsim/game.h`) and are only summarised here.

**Keep it current.** Every new or changed sim rule gets its entry here in the same change, with
the numbers as coded (see CLAUDE.md, working agreement).

Conventions:
- Field: x = yards downfield from the line of scrimmage (negative = backfield), y = yards
  across, + = the offense's left. The offense attacks +x. Positions in yards, times in seconds
  (60 ticks = 1 s). The code works in metres; this book converts.
- Ratings are 0-100; "r" in a formula means rating / 100 (so 75 -> 0.75).
- **Source:** *R* = taken from the research (report named), *T* = a sim choice tuned against
  the NFL numbers in `docs/tuning-*.txt`, *S* = a simplification we know is not the full rule.
- Code pointers: `coverage.cpp` = `sim/src/coverage.cpp`, `passplay.cpp` = `sim/src/passplay.cpp`,
  `contact.cpp`, `drill.cpp` (line play), `game.cpp`.

Contents: 1 Personnel and numbering · 2 Seeing and reacting · 3 Coverage calls · 4 Zone rules ·
5 Match reads · 6 Deep players · 7 Man technique · 8 Rubs · 9 Brackets · 10 Pressure and
protection · 11 The QB's eyes · 12 Defensive call sheet · 13 Offense: routes and concepts ·
14 Offense: the quarterback · 15 The catch · 16 Line play · 17 Runs · 18 Tackling ·
19 Game management · 20 Not built yet · 21 Penalties · 22 Personnel · 23 Consistency ·
24 Kicking plays · 25 Energy · 26 Resilience and the coaches' minds · 27 Snaps per role ·
28 Coaching on game day · 29 Fast mode · 30 Defensive packages and the flexed tight end ·
31 Position impact: the #34 fix pass · 32 Tendencies · 33 Ratings index (every rating and where it is read) ·
34 Scheme discipline (busts) · 35 The defence's pre-snap calls · 36 Loafing and freelancing · 37 User defence ·
38 User defence · 39 Movement · 40 Player intelligence · 41 Coverage actions · 42 In-game injuries · 43 Momentum ·
44 The play library · 45 The 3D game's clock · 46 Rules from the league · 47 How the cap grows · 48 The league office ·
49 Changes between seasons · 50 The spring league · 51 League identity.

---

## 1. Personnel and numbering

| | Who | Pre-snap spot (x, y) |
|---|---|---|
| Offense | QB | (-5, 0) shotgun |
| | A: left #1 | (-0.5, 19) |
| | B: left #2 (slot) | (-1, 9) |
| | X: right #2 (slot) | (-1, -9) |
| | Y: right #1 | (-0.5, -19) |
| | RB | (-5, -1.5); 11-on-11 passes: (-5, ±1.5), away from the tight end (none: by the seed; #34 round 3) |
| | Line LT LG C RG RT (11-on-11) | x -0.7, y 3.1 / 1.5 / 0 / -1.5 / -3.1 |
| Defense | D0 left corner, D1 right corner | set by the call |
| | D2 left nickel, D3 right nickel | |
| | D4 Mike linebacker | |
| | D5 left safety, D6 right safety | |
| | Rush DE DT DT DE (11-on-11) | x 0.8, y 4.3 / 0.9 / -0.9 / -4.3 |

- **Receiver numbering** (R, zone defender rules): counted from the outside in on each side:
  A and Y are #1, B and X are #2, the back is #3 to whichever side he is on. The table is 10
  personnel (2x2, one back); 11, 12 and 21 put tight ends and a fullback in the slots' places and
  the defence brings linebackers for D2 / D3 against 12 and 21 (section 22).
- **Lean**: each play the defense rolls a lean, left or right, 50/50. It decides the post
  safety's 60/40 shade, the Tampa Mike's opening side and which side blitzes come from.

## 2. Seeing and reacting

**The ratings behind it** (names follow the agreed ratings draft, `docs/design/02-people.md`):
- **Anticipation** (was "awareness"): how fast a player reacts to what he sees. It sets his
  reaction lag, man-coverage reads and break reactions, spotting a rub, how fast he sees the throw,
  a receiver's adjustment to the ball, and a blocker's read of a rush move.
- **Play recognition:** reading what the offense is doing. Today: how fast he reads run (below).
  Later: play-action, screens, concepts.
- **Pursuit:** angles chasing the ball carrier (section 18).
- **Shoots gaps** (a tendency, not a rating; design draft): shoots his gap for a play in the
  backfield, versus stays home and reads. Each snap a box defender shoots with chance
  0.15 + 0.5 x tendency (about 40% at the middle); see section 17.
- **Vision** (ball carriers): how well a back reads the holes (section 17). *Weak so far:* 30 and
  99 vision gain about the same, because linebackers converge on whatever lane he picks.
- **Hustle** (Rob 2026-11-17; built 2026-11-20, `hustle` on every player, 0-100): effort, the helper
  for pursuit. Pursuit sets the angle; hustle decides whether he runs 50 yards to make the play or
  jogs in that direction.
  - **Chasing a play going away from him** (every tackler after the catch or handoff, kick coverage
    too): with the carrier more than 6 m off and moving away from him at more than 0.3 of his speed,
    he keeps sprinting for 0.2 + 2.5 x hustle^2 s (0.4 s at 30, 0.8 at 50, 1.6 at 75, 2.5 at 95), then
    eases to 0.4 + 0.5 x hustle of his sprint until the play comes back toward him. (T: at 0.4 + 4 h^2 s
    and 0.45 + 0.4 h nearly every chase ended first - hustle 30 and 95 played the same.)
  - **The rushers after the throw** run to the ball at 0.55 + 0.6 x hustle of a sprint (all of it from
    75 up; 0.85 at 50).
  - Tired players hustle less: it's in energy's mental group (section 25), and in the off-day and
    clutch groups (section 23).
  - Measured (T): chasing a carrier from 8 m behind for 3 s, a hustle-20 defender ends 19 m back, a
    99 7.5 m. Every defender at 30: runs 4.63 a carry (4.51 at 75, 4.50 at 95), yards after the catch
    5.9 (5.6). 800 games at the default 75: 21.4 points, 4.16 a carry.

- **Reaction lag** (T): a defender sees everyone where they were 5.5 - 16 x (anticipation - 0.75)
  ticks ago, at least 1 (0.03 s at 99, 0.09 s at 75, 0.13 s at 60; #34 fix pass, section 31 - it was
  3 + 10 x (1 - anticipation)). Every read below uses what he sees, not where players are.
- **Release read** (R, zone defender rules): a receiver's release is *unknown* until he has
  gained 5 yards or 40 ticks (0.67 s) have passed. Then:
  - *Out*: moving toward his sideline faster than 0.8 x his downfield speed.
  - *Under*: moving inside at that rate, or coming back.
  - *Vertical*: otherwise, if still moving downfield.
  - A receiver who has settled (under 1.5 m/s) reads vertical past 8 yards, under otherwise.
- **Going deep**: past a given depth, moving downfield over 2 m/s and mostly vertical
  (downfield speed > 1.2 x lateral speed).
- **Threat lead** (T): deep players judge a vertical by where he will be in 0.6 s.
- **Run recognition** (T; R: run/pass keys): on a designed run each back-seven defender keeps
  playing his pass job (heading where his drop was taking him) until he reads run off his keys
  (the line's first step, the back, his receiver blocking him). That's this long after the
  **snap**:

  | Defender | Reads run after |
  |---|---|
  | Box: hook, middle hole, Tampa Mike, robber, apex, bracket-in, man on the back | 0.3 + 0.25 x (1 - play recognition) s |
  | Hard-flat corner (force) | 0.45 + 0.3 x (1 - play recognition) |
  | Blitzer (rushing the passer until he sees the handoff; T: at the box's 0.3 the Cover 1 robber blitz held runs to 2.0 yd a carry, research ~3.7) | 0.6 + 0.3 x (1 - play recognition) |
  | Man on a receiver (eyes on his man, who releases before he blocks; T: at 0.45 Cover 1 runs made 3.4 a carry with 4% of 10+, research ~3.9) | 0.55 + 0.35 x (1 - play recognition) |
  | Curl-flat | 0.55 + 0.3 x (1 - play recognition) |
  | Deep half (the two-high alley player) | 0.6 + 0.35 x (1 - play recognition) |
  | Quarters safety (run-first, keyed on #2 blocking; R: 11 4.4; T: at 0.45 Cover 4 runs made 3.7 a carry with 3% of 10+) | 0.6 + 0.3 x (1 - play recognition) |
  | Palms safety | 0.45 + 0.3 x (1 - play recognition) |
  | Deep third, post / free safety, quarters / palms corners, bracket-over | 0.8 + 0.5 x (1 - play recognition) |

  - **Fit:** a defender who reads run goes to his run fit (section 17): his gap, the force or alley
    spot; one with no fit attacks toward the back's track (flat players and man defenders to about
    3 yd, deep players to 6).
  - After a catch everyone reacts at once.

## 3. Coverage calls

Eleven calls (Cover 6 / 8 since 2026-11-21). Pre-snap spots are (x, y) in yards; "landmark" is where a zone drop goes; "band" is
the lateral area he owns; "carry" is how deep he runs with a vertical before handing it on.

**Disguise** (R, coverage review): a single-high call (Cover 1, 3, 3 Match, fire zone) shows
two-high, with both safeties at (13, ±9), on a share of snaps. The share is 30% by default
(`PassSetup::disguise`, the coordinator's disguise dial). They rotate at the snap.
- **Two-high shown single-high** (Rob 2026-11-20): Cover 2, Tampa 2, quarters, palms and 2-Man show
  one safety in the middle (13, 2 x lean) and the other down in the box at (8, -4 x lean), both
  running to their halves at the snap - on 0.5 x the disguise share (15% at the default). The safety
  rotating up from 8 yd is late to his half: it costs the defence about 0.2 yards a dropback against
  Cover 2 / 4 when it doesn't fool the QB. (T: 0.6 x with the other disguises, 2.9 sacks a team a game.)
- **The mug look** (Rob 2026-11-20; R: 13 8.1-8.2): defenders walked up into the A gaps at 1.5 yd
  showing pressure - a **single mug** (one, the Mike, head up on the centre or in the lean-side A
  gap) or a **double mug** (two, at ±1.0). What it is depends on the call - the protection's count
  can't tell:
  - Cover 3 / 3 Match: single - the Mike, who bails; double - the Mike and the hook player on the
    rotation side (Buzz: the box safety; Sky, Cloud: the slot defender there), both bail to their hooks.
  - Fire zone: single - the Mike, who blitzes the lean-side A gap; double - plus the weak safety, who
    bails to the middle hook.
  - Cover 0: single - an A-gap blitzer, rushing; double - plus the other A-gap blitzer (double A), else
    the man on the back (he rushes when the back stays in).
  - Cover 2, Tampa 2, quarters, palms: single only - the Mike, bailing.
  - A bailer takes a show step at the snap (half a yard forward for 0.2 s), then drops to his job.
  - Measured (T; 11-on-11 tuner, every eligible call mugged, yards a dropback / sacks): fire zone 8.3 /
    5.0% (9.8 / 4.0% without), Cover 0 4.3 / 7.1% (5.3 / 11.5%: the A-gap safety is picked up more,
    but the QB's hot comes sooner), Cover 3 7.3 / 1.9% (7.1 / 2.1%), Cover 2 6.5 (5.8): it pays with
    pressure behind it and costs a little when everyone bails. The QB's run check reads the mugs as
    walked-up pressure (section 17) - checking out of runs against a bail is the disguise working.
- **Press-bail** (Rob 2026-11-20): Cover 3 / 3 Match corners show press on #1 (a yard off, half a yard
  inside) and bail to their thirds at the snap: no jam, and a deep third played from the line. With
  one safety deep and both #1s pressed, the QB sometimes guesses man before the snap (the press
  alert, section 14: 35-80% by his decisions).
- **Call sheet** (T): the mug on 10% of Cover 0 and fire-zone calls and 5% of the other zone calls,
  press-bail on 10% of Cover 3 / 3 Match - all x the disguise dial / 30; no mug inside the 5 or with a
  creeper. Of the mugs, double on 70% of the Cover 0 / fire-zone ones and half the Cover 3 / 3 Match
  ones; the two-high calls mug single. (T: mugs at 15% / 8% gave 21.2 points and 2.88 sacks a team a
  game.) Tuner: `--mug` (every eligible call double-mugs), `--single-mug`.

### Cover 1 (man free) and Cover 1 robber blitz
| Defender | Spot | Job |
|---|---|---|
| D0 / D1 | press (1 yd) 40% of snaps, else 7.5 off; shaded 0.7 outside | man on A / Y |
| D2 / D3 | press 20%, else 6.5 off; shaded 0.7 outside | man on B / X |
| D4 | (5, 0) | man on RB |
| D5 | (13, 0) | free safety: landmark (16, 0), band ±14 |
| D6 | (8, -2) | robber: landmark (9, 0), band ±8, carry 12, never deeper than 10 |

- *Robber blitz* tag (`PassSetup::blitz`): D6 blitzes instead, from (6, 3 x opposite of the
  lean) through the gap at y = 2.5 on that side.
- Outside shade funnels receivers inside to the help (R, man technique).

### 2-Man (man under, two deep)
- Same man pairs as Cover 1. Corners press 40% or sit 6 off; nickels press 20% or sit 6.5 off.
  Everyone shades 0.5 inside and plays **trail**.
- D5 / D6 align at (13, ±9) and play deep halves: landmark (17, ±10.5), band -1..26 / -26..1.

### Cover 0 (all-out pressure)
No deep help (docs/defensive-variants.md 4.1, Rob 2026-11-21: Cover 0 means nobody deep, not who
rushes). The corners man the #1s; the call says who rushes besides the four down linemen; whoever is
left mans up the slots and the back, by preference (the left slot: D2, D5, D4, D6, D3; the right: D3,
D6, D4, D5, D2; the back: D4, D6, D5, D2, D3). Corners and nickels press 50%, else 6 off (corners) or 5
off (everyone else), shaded **0.7 inside**, because with no help you take away the inside (R, man
technique). The man on the back sits at (5, 0).

| Variant | Who rushes | From |
|---|---|---|
| **Safeties** | D5 through the A gap, D6 off the edge (y = 5.5) on the other side | (4.5, 2 on the lean side), (5, 6) |
| **Double A** | The Mike and a second linebacker through both A gaps (y = ±0.9); the second is the linebacker over the tight end, else the other one; with no linebacker in the slots (dime), D5 | (4.5, ±1.5) |
| **Nickel edge** | A slot defender off the edge (y = 5.5) on the call's side - a defensive back if one's there - and the Mike through the A gap on that side: an overload | (4.5, 7), (4.5, 1.5) |

- Six rush; seven if the back stays in to block: whoever has the back rushes the moment the back sets
  (green dog, section 10) and covers him if he releases - the "hug" the research describes, so the
  research's all-out (seven) call is every Cover 0 against a back who blocks. (T: a separate all-out
  call with the Mike walked up to the line got home on 5.5% of snaps against 35% - the count saw him
  and the QB threw hot - so it isn't a call.)
- **Man alignment on a back or a lineman** (Cover 0, Cover 1, 2-Man; Rob 2026-11-20): nobody lines
  up on the offence's side of the ball. The man on a fullback (or anyone 1.5+ yd off the line) isn't
  pressed - he sits at linebacker depth, 4 yd off the ball at least - and nobody is closer than half a
  yard. (T: pressed a yard off the fullback, the Cover 0 defender started inside the offensive line
  and came free on every snap.)

### Cover 3 and Cover 3 Match
Three deep, four under, the box safety (D6) rotated toward side **s** (+1 left), the side the call
names (docs/defensive-variants.md 4.3, Rob 2026-11-21). Until then he always came down on the right.
- **The side:** *strong* - the tight end's side (in-line, flexed or wing); with no tight end, the side
  whose two receivers are clearly better (receiver quality, by more than 0.02; a tie goes by the play's
  lean). *Weak* - the other way. (Field and boundary need a hash spot: the sim snaps from the middle.)
- **Everyone but the variant's three:** the corners deep thirds (spot (7.5, ±19), landmark (15, ±16.2),
  band 6..26), the slot defenders curl-flat (spot (5, ±10), landmark (12, ±16), band 8..27, carry 11, Match
  15), the Mike the hook away from s (landmark (10, -4s), band to 1 yd past the middle, carry 12), D5 the
  post safety (spot (13, -2s), landmark (19, 0), band ±12).

| Variant | Box safety D6 | The slot defender on side s | The corner on side s | Run force on side s |
|---|---|---|---|---|
| **Buzz** | (8, 4s): hook on side s, landmark (10, 4s) | curl-flat | deep third | the slot defender |
| **Sky** | (8, 8s): curl-flat on side s, landmark (12, 16s) | hook on side s, landmark (10, 4s) | deep third | the safety |
| **Cloud** | (10, 9s): deep third on side s, landmark (15, 16.2s) | hook-curl from the box, landmark (10, 5s), carry 11 | squats in the flat: (4, 19.7s), hard flat, landmark (6, 18s), carry 10 | the corner; the safety is the alley, late |

- Disguised (section 3), both safeties show (13, ±9), D6 on side s. On the weak side the run force is
  the slot defender there in every variant.
- The Mike creeper (below) makes side s's hook player (Buzz: D6; Sky, Cloud: the slot defender) the
  middle hook.
- Measured (T, 11 personnel, outside zone toward a strong Sky rotation): see section 12.

### Fire zone (five rush, three under, three deep)
- Cover 3 behind it: corners in deep thirds, D5 the post safety.
- D2 / D3 seam-flat (curl-flat rules, carry 13).
- D6 rotates down from (9, -4) to the middle hook: landmark (10, 0), band ±10, carry 12.
- D4 (the Mike) blitzes the A gap on the lean side from (4.5, 1.5).

### Cover 2 and Tampa 2
| Defender | Spot | Job | Landmark | Band | Carry |
|---|---|---|---|---|---|
| D0 / D1 | (4, ±19.7) | hard flat (squat) | (6, ±18) | 10..27 | 10 |
| D2 / D3 | (5, ±8.5) | hook-curl | (11, ±10.5) | 2..17 | 11 |
| D4 | (5, 0) | middle hole (Cover 2) | (10, 0) | ±7 | 11 |
| D4 | (5, 0) | Tampa Mike (Tampa 2) | (12, 0) | ±7 | 20 |
| D5 / D6 | (14, ±10) | deep half | (18, ±10.5); Tampa (18, ±15) | Cover 2 -1..26; Tampa 3..26 | - |

Cover 2 safeties work from the hashes (10.5); Tampa safeties from the top of the numbers (15),
because the Mike takes the deep middle (R, zone defender rules).

### Cover 4 (quarters) and Palms (2-read)
| Defender | Spot | Job | Landmark | Band | Carry |
|---|---|---|---|---|---|
| D0 / D1 | (8, ±19.5); Palms (7, ±19.5) | quarters corner / palms corner | (14, ±16) | 8..26 | - |
| D2 / D3 | (5, ±9.5) | apex | (8, ±13) | 6..26 | 8 |
| D4 | (5, 0) | hook | (9, 0) | ±9 | 12 |
| D5 / D6 | (11, ±7) | quarters safety / palms safety | (13, ±7) | -2..20 | - |

### Cover 6 and Cover 8 (split field)
Quarters on side q, Cover 2 on the other (docs/defensive-variants.md 4.6, Rob 2026-11-21). q is the call's side
(section 12): strong - **Cover 6** (quarter-quarter-half); weak - **Cover 8** (half-quarter-quarter). Shown as a
two-high shell, both safeties at (12.5, ±9) - the shell doesn't tip which side is which.

| Side | Defender | Spot | Job | Landmark | Band | Carry |
|---|---|---|---|---|---|---|
| quarters | corner | (8, 19.5q) | quarters corner (MOD on #1) | (14, 16q) | 8..26 | - |
| quarters | slot defender | (5, 9.5q) | apex | (8, 13q) | 6..26 | 8 |
| quarters | safety | (12.5, 9q) | quarters safety (reads #2) | (13, 7q) | -2..20 | - |
| - | D4 | (5, 0) | hook | (9, 0) | ±9 | 12 |
| half | corner | (4, 19.7) | hard flat (squats) | (6, 18) | 10..27 | 10 |
| half | slot defender | (5, 8.5) | hook-curl | (11, 10.5) | 2..17 | 11 |
| half | safety | (12.5, 9) | deep half | (18, 10.5) | -1..26 | - |

- Run fits: the apex forces and the quarters safety is the alley on the quarters side; on the half side the
  squat corner forces and the hook-curl player is the alley.
- Match reads as quarters (the hook carries the back through to the flat; receivers read a lock as man).
- Measured (smash, 10 personnel, 600 reps): to the half side 11.3 yards a pass (the honey hole between the
  squat corner and the half safety), to the quarters side 3.1. The QB read the quarters side two times in
  three: the squat corner keeps him off the half side. (T: with the quarters safety lined up tighter he read
  it 19 times in 20 - the shell gave the call away.)

## 4. Zone rules (underneath players)

Sources: R (zone defender rules), with T on the distances.

- **At the line (first 0.5 s):**
  - A hard-flat corner sits on #1's outside shoulder, 1 yd off, and turns him inside.
  - An apex player walls #2's inside release from 1.5 yd off.
  - A curl-flat player reroutes #2 if he is within 2 yd.
- **Stay on the stem:** curl-flat and apex players stay on #2 until his release reads, 4.5 yd
  over the top (never closer than 5 yd for curl-flat, 4 for apex). Curl-flat shades outside,
  apex inside.
- **Drop first:** before 0.6 s every underneath zone player goes to his landmark.
- **Hook to curl:** when #2 to his side releases out, a side hook player's spot moves out to
  10 yd wide (wall #2, then hook-to-curl).
- **Hard flat:** the first of #2 or #3 to show out to the flat, while shallower than 8 yd, gets
  driven on (a *drive* lock). If he has already sunk past 10 yd he doesn't come back for it. With
  no flat threat he sinks under #1, 6-12 yd deep, inside the numbers.
- **Curl-flat:** checked in this order.
  1. *Smash rule:* #2 vertical and #1 sitting short (under, shallower than 8): he takes #1, as
     man (*drive*) in the match call or *soft* in spot-drop.
  2. *Carry:* #2 vertical or going deep past 3 yd, while shallower than the carry depth: he runs
     with him, under and outside.
  3. *Flat:* otherwise the first of #2 or #3 out to the flat (shallower than 8): *soft* in
     spot-drop, *drive* in the match call.
- **Hook:** matches #3 to his side (the back for a middle hook) once the release reads, while
  shallower than his carry depth, if vertical or under. In the match calls (Cover 3 Match,
  Quarters, Palms) he also takes him out to the flat. Plays him under and inside.
- **Apex:** walls #2, never carries him; mans the first of #2 or #3 out to the flat (drive).
- **Tampa Mike:** runs with an inside vertical (within 10 yd of the middle, going deep past
  5 yd) to 20 yd, preferring his lean side. Otherwise he settles at 12 (never past 13), opened
  3 yd to his lean side.
- **Matching the rest:** zone players without a lock share the remaining receivers:
  - **Eligible pairs:** the receiver is inside his band (±3 yd, shifted if his spot moved; #112: ±(3 + 4 x (zone
    coverage - 0.75)) yd, at least 0.5 - 3.96 at 99, 2 at 50, his reach past his landmarks; his spot is held to the
    same band),
    between 6 yd behind the line and 15 yd deep, and not a vertical past his carry depth.
  - **Cost:** 0.7 x distance from his spot + 0.3 x distance from him, minus 2 yd if it's the
    receiver he had last tick (stickiness).
  - **Assignment:** cheapest pairs first, one receiver each.
- **Where a matched zone player sits:** between the receiver and the QB (0.7 m toward the QB,
  0.4 m inside), at least this deep relative to him, but never past his landmark depth:

  | Job | Depth relative to the receiver |
  |---|---|
  | Default | 1 yd deeper |
  | Curl-flat on a shallow route (under 7 yd) | 2.5 yd deeper |
  | Hard flat | 0.5 yd deeper |
  | Apex | 1.5 yd deeper |
  | Middle hole, robber, Tampa Mike, bracket-in | level, no gap |

  Each gap x(1 + 2.4 x (0.75 - zone coverage)), at least 0 (#89 A): 0.42 at 99, 1.6 at 50 - not for the curl-flat and
  apex players since #112 (their leverage rules set where they sit; section 41). (Tried and
  dropped: a poor zone player dropping short of his landmark, or late out of his stance - both made the
  defence *better*: an underneath player near the line chokes the short game, and the QB doesn't punish
  the space behind him. Logged for the pass-timing work.)
- **Nobody to cover:** he sits on his spot, leaning 30% toward the nearest receiver, and drifts
  toward the QB's eyes (section 11).
- **Depth caps:** middle hole, robber and bracket-in 10 yd; Tampa Mike 13; everyone else 15.
- **3rd and 4th down, 3 or more to go** (T): a matched zone player squeezes any receiver short of
  the line to gain, sitting no more than half a yard deeper than him, so the catch gets tackled
  short.

## 5. Match reads (who locks on whom)

R (zone defender rules: quarters and palms); the read is the defender's own, with his lag.
- **Quarters corner (MOD):** man on #1 while he's unknown, vertical, or out past 9 yd; once he
  breaks short or inside, the corner zones off to his deep quarter.
- **Quarters safety:** #2 vertical past 7 yd: lock him, over the top. #2 out or under: he looks
  to #1 and robs #1's inside break past 8 yd.
- **Palms:** the corner reads #2's release once, and the call is fixed from then on:
  - Out: the corner traps #2 (drive) and the safety caps #1.
  - Vertical: the corner stays on #1 and the safety locks #2.
  - Inside: the corner stays on #1 and the safety helps deep.
- **Lock positions** (where a locked defender aims, relative to his man as he sees him):

  | Lock | Position |
  |---|---|
  | Carry outside / inside | 0.3 m under, 0.5 m outside or inside, 0.25 s lead |
  | Over the top | 6 yd cushion shrinking 0.6 yd per yd gained, never under 1.5 yd; 0.6 m inside; 0.3 s lead |
  | Drive (flat) | 0.35 s lead, 0.6 m toward the QB, 0.3 m inside |
  | Soft | 2.5 yd over, 1 yd inside: the catch is conceded, not the yards after it |

## 6. Deep players

R (zone defender rules), T on the numbers. Deep players never lock before the throw; they stay
deeper than the deepest threat in their area.
- **Deep third:** threats are receivers between 7 yd from the middle and the sideline, past
  9 yd or going deep past 5.
  - **Depth:** at least 2 yd beyond the leading threat, never shallower than 12.
  - **Two threats:** he splits them 75/25 toward the outside one, staying between 6 yd from the
    middle and the sideline. The post safety owns the seam.
  - **Before anyone threatens deep (pass timing 2026-11-23):** he keeps a cushion over #1 instead
    of bailing straight to 12. The cushion is 7 yd at the snap and shrinks by 0.6 yd for every yard
    #1 runs, down to 2 yd. His depth is #1's depth, plus 0.6 s of #1's speed downfield, plus the
    cushion. It is never less than 7 yd and never deeper than his landmark. Across the field, he sits
    halfway between his landmark and #1.
  - **Driving on a short break (same pass):** from 0.4 s, if #1 has broken short he drives on him,
    aiming 1 yd over the spot where #1 will be in 0.35 s. A short break means #1 is:
    - at least 7 yd from the middle, and 3 to 12 yd deep;
    - and either stopped (slower than 1.5 m/s), coming back (an out, hitch or curl), or moving
      more across than downfield without cutting inside.

    He doesn't drive if another receiver threatens the outside of his third: someone at least
    12 yd from the middle who is past 9 yd deep or going deep. Smash's corner route is one, so he
    leaves the hitch for it. A seam inside him isn't one, because the post safety and the curl-flat
    player own it.
  - **Why:** receivers were 5.6 yd from the nearest defender when the ball arrived against Cover 3
    (Next Gen Stats measures about 3 yd league-wide). The out route was 8.5 yd. With this rule
    the out is 4.7, Cover 3 is 4.5, and Outs fell from 8.65 to 6.38 yards a dropback.
- **Post safety:** threats are receivers within 13 yd of the middle, past 12 or going deep
  past 9.
  - **Depth:** at least 18, and 3 beyond the leading threat.
  - **One seam carried underneath:** he takes the other one.
  - **Two uncarried seams:** he splits them 60/40 on his lean, within 6 of the middle.
    Against spot-drop four verticals one seam is open by design.
  - **No threats:** he sits on his landmark, 1.8 yd to his lean side.
  - **Eyes:** he leans toward the QB's eyes (section 11).
- **Deep half:** threats are receivers from just inside his inner edge to the sideline, past
  14 or going deep past 8.
  - **Depth:** at least 18, and 2.5 beyond the leading threat.
  - **Two threats:** split 55/45 toward the outside one (80/20 when the Tampa Mike runs under
    the inside one), between the hash and the top of the numbers.
- **Free safety (Cover 1):** threats are receivers within 14 yd of the middle, past 12 or going
  deep past 9, that nobody is locked on.
  - **Position:** at least 16 deep and 3 beyond the leading threat, shaded 40% toward him,
    within 6 of the middle. He never declares early.
  - **Eyes:** he leans toward the QB's eyes.
- **Quarters / palms players not locked:** zone off to the deep quarter, over the deepest threat
  in it: at least 12 deep and 2 beyond him.
- **Breaking on the ball:** once a defender sees the throw (his lag + 3 ticks) he breaks for the
  landing spot if he can get within 4 m of it by the time it arrives. A zone defender (not locked on a man)
  takes 3 - 12 x (zone coverage - 0.75) ticks instead of 3, at least 0 (#89 A: 0 at 99, 6 at 50).

## 7. Man technique

R (man coverage technique), parameters T against measured separation.
- **Press jam:** one contest when the receiver comes within 1.6 m (from tick 4); none by tick
  40 means the jam is over.
  - **Whiff:** chance = 0.25 - 0.21 x press + 0.4 x (release - 0.75), kept between 2% and 50%
    (#34 fix pass: release x0.4, was x0.2).
    The defender is beaten off the line, at 40% speed for 18 + 12 x (1 - press) ticks.
  - **Win:** the receiver is held up (5% speed) for 16 x edge - 7 ticks (at least 1), where
    edge = press - 0.5 x (release - 0.75), kept between 0 and 1. The defender opens as he releases.
- **Off-man phases:**
  1. *Read* steps: 18 + 12 x (1 - anticipation) ticks.
  2. *Pedal*: backing up at 0.5 + 0.15 x coverage footwork of full speed (#89 A; was man coverage).
  3. *Hip turn*: when the cushion is down to 3.5 yd, or the receiver is past 7 yd at 85% of his
     top speed. It takes 33 - 36 x (flip hips - 0.75) ticks (42 at 60, 33 at 75, 24 at 99; #34
     fix pass - it was 48 - 20 x man coverage; #89 A: flip hips, was man coverage) at half speed.
  4. *Run.*
- **Cushion** (off man): starts at his alignment depth and shrinks 0.7 yd per yd the receiver
  gains, never under 0.6 m. A route that goes flat or settles (flat, out, hitch, curl, drag)
  makes him plant and drive (cushion 0.6 m).
  - **Shade:** 0.6 m outside in Cover 1 and under an in/out bracket; 0.5 m inside otherwise
    (Cover 0 and 2-Man).
- **Trail:** a yard under the receiver x(1 + (0.75 - man coverage)), between 0.6 and 1.4 (#89 A: how
  close he trails is his man coverage; 0.76 yd at 99, 1.25 at 50), half a yard inside. From an off alignment he
  holds his depth until the receiver gets to him.
- **Breaks:** when his man's direction swings more than 30 degrees (at over 2.5 m/s), he keeps
  running the old line for his reaction time before he plants:
  - **Reaction time:** 5.5 - 24 x (anticipation - 0.75) + 16 x (route running - 0.75) ticks (#34 fix
    pass; it was 16 - 14 x anticipation + 6 x (route running - 0.75)). Route running here is the
    receiver's rating for the depth of the route he's running (#89 C; see section 13).
  - **Wasted bucket step:** an extra 7 ticks, at chance 0.2 - 1.0 x (coverage footwork - 0.75) + 0.6 x
    (route running - 0.75), between 3% and 50% (#34 fix pass; it was 0.2 - 0.6 x (man coverage -
    0.75), between 3% and 45%; #89 A: coverage footwork, was man coverage).
  - **Break toward his leverage side:** the reaction is halved, because he's already on that track.
- **The downfield contest** (#89 T3-28/29: the defender's route squeeze against the receiver's hand fighting).
  A man defender running with his man on a vertical fights him for the track every 0.5 s. That means in his run
  phase, past his reaction to any break, within 1.6 m of him and not more than 1 m behind, with the receiver going
  downfield at 70% of his top speed or more.
  - **The odds:** he wins with chance 0.4 + 1.5 x (route squeeze - 0.75) - 1.5 x (hand fighting - 0.75), between
    5% and 90%.
  - **A win:** the receiver's top speed is capped at 0.93 of the defender's until the next contest, a break, or the
    two coming apart. A cap still on as the ball goes up holds to the catch point, where that defender plays the
    ball from 0.8 m if he's within 3 m.
  - **Unsent:** a defender whose route squeeze isn't sent never contests (as before); a receiver's hand fighting
    unsent is 75.
  - **What it does:** it keeps a faster receiver from running away from his man. With even speeds it changes
    little, because the defender mirrors his man and slows with him.
  - **Measured** (test, four verticals against Cover 1, 2-Man and Cover 0, receivers at speed 97 against corners
    at 72; squeeze / hands 40 / 95 against 95 / 40): 16.5 against 15.7 yards an attempt; contests won 0.24 against
    4.3 a play. The QB mostly throws to the man who isn't squeezed, so separation at the throw barely moves.
- **The sideline pin** (#89 T3-29; Rob 2026-12-02). A man defender who's won the contest from his receiver's inside
  rides him toward his sideline: the receiver's stick leans 0.5 outward while he's more than 6 m from the middle and
  more than 1.5 m from the sideline (`PassPlay::pin_lean`). Within 9 yd of the sideline, with the defender inside or
  on top of him (up to 0.5 m outside), the squeeze caps him at 0.88 of the defender's speed (not 0.93). At the catch
  point the pin costs the catch: his man won the squeeze within 2.5 s before the throw, is within 3 m and inside or
  on top of him, and the ball comes down within 9 yd of the sideline: the catch chance - 0.25 x how deep into those
  9 yd (full from 3 yd in) - no room to get his feet down (`PassReport::pinned`). A corner playing outside leverage
  (Cover 1's) doesn't pin: he's not inside. Measured (test, four verticals against Cover 1, 2-Man and Cover 0):
  route squeeze 40 / 95, throws to a pinned receiver 0.2 / 1.0%, a third of them caught; the contest test's yards an
  attempt 16.6 against 14.8 (was 16.5 / 15.7 before the ride).

## 8. Rubs and mesh against man

R (man coverage technique: rubs), numbers T. `PassPlay::rubs`.
- **The read:** each man defender looks for his man's path crossing another receiver's within
  1.5 yd in the next 0.6 s (only paths that cross, not parallel ones, and only within 8 yd).
  - **Spotting it:** chance 35% + 50% x anticipation. If he sees it he takes his path **over** the
    crossing (corners, 1.5 yd deeper) or **under** it (everyone else, 1.5 yd shallower) for
    40 ticks.
  - He looks again after 45 ticks.
- **The pick:** another receiver right in his path to his man (within 1.6 m ahead, 0.75 m
  either side) means one roll.
  - **Chance:** 20% if he read the crossing, 55% if not, minus 0.3 x (man coverage - 0.75),
    between 5% and 80%.
  - **Picked:** he's at 40% speed for 14-24 ticks. One roll per 40 ticks.
- Zone defenders are never picked (they pass crossers off).
- **Mesh routes:** the two drags (at 6 and 5) cross a yard apart (section 13).

## 9. Brackets

R (coverage review), numbers T. A tag on Cover 1 and 2-Man (`PassSetup::bracket` = receiver).
- **Outside receiver (#1), over/under:** his corner presses (1 yd, 0.5 inside) and plays trail.
  A safety caps him: it aims over the top at least 3 yd beyond him and never comes under 12 yd.
  - **Cover 1:** the free safety cheats over before the snap to (13, 9 toward him), so the
    middle is open.
  - **2-Man:** the half safety to his side caps him and the other safety takes the deep middle.
- **Slot or back in Cover 1, in/out:** his man takes outside leverage; the robber becomes
  *bracket-in*.
  - **Alignment:** 2.5 yd inside of him, 8 deep.
  - **Read:** he sits on his inside breaks (under and inside) while the receiver isn't
    releasing out and is shallower than 14.
- The call sheet chooses the target (section 12).

## 10. Pressure and protection

R (coverage review: pressure packages), numbers T. 11-on-11 only. In 7-on-7 a blitzer spies the
middle as a robber instead.
- **Blitz lane:** a blitzer runs to his gap at the line, then straight at the QB.
- **Timed blitz** (T; Rob 2026-11-18): a blitzer creeps and times the snap count: with chance
  0.45 + 0.5 x anticipation (0.83 at 75) he's already moving toward his gap at the snap;
  otherwise he's flat-footed.
  - From depth (over 5.5 yd: the Cover 1 robber): 2.5 + 3 x anticipation m/s (4.75 at 75). The
    robber gets within a yard of the line in 0.81 s on average (0.66 at anticipation 95, 1.0 at
    40; was 1.0-1.1 s from a standstill).
  - Walked up already (Cover 0, fire zone: 4.5-5 yd): a shorter run-up, 0.5 + 2 x anticipation
    m/s (2.0 at 75). (T: 1.5 + 2 x anticipation drew the QB's hot throw sooner and cost fire-zone
    sacks, 3.5% to 2.1%, with the hot trigger as it was.)
  - 11-on-11 passing (400 reps): sacks 5.2% of dropbacks (was 4.9), Cover 0 12.9% (was 9.8), fire
    zone 4.0% (was 3.5). The robber blitz against passes: sacks 7.1% (9.1 standing), 4.9 yards a
    play (4.5).
- **The count** (R: 13 4.2; `protect.cpp`), before the snap on the shown alignment (read engine
  passes; the classic QB always plays Jet):
  - **Potential rushers:** the four down linemen, plus off-ball defenders within 6 yd deep and 6 yd
    across (the box), plus anyone within 2 yd of the line wider than 6 yd.
  - **The Mike:** five linemen own the four down and one more - the off-ball threat with the lowest
    |y| + 0.3 x depth, a yard better on the side with more threats. (Cover 2, 3, 4: the middle
    linebacker.)
  - **The slide:** toward the side with more threats (a threat within half a yard of the middle counts
    for neither side); a tie goes to the Mike's side, and a Mike in the middle sends it away from the
    back, who has the man side (#34 round 3, T: the middle counted as left, so 57% of slides went left).
  - **Wrong calls:** chance 0.30 x (1 - the centre's pre-snap) x the look (#89 C: pre-snap, was
    anticipation - which it plays as until sent) (0.5 against four down
    and one off-ball linebacker, 1.5 against a mug, three off-ball threats on one side or a
    disguised shell, 1.0 otherwise). A QB with better decisions re-rolls with his own; his call
    stands if it's clean. A wrong call names the next Mike or flips the slide (even chance). The
    declaration rolls on its own random stream, so a Jet play is the play it always was.
  - **Runs** make the same callout (the Mike and the wrong-call roll only) and block off it
    (section 16, *Run blocking off the Mike*).
- **The protection** (R: 13 4.3-4.5; the choice T): **Jet** for the quick game and whenever the box
  shows at most one off-ball threat (five linemen absorb five rushers); otherwise a **half slide**
  toward the count's side. (The research half-slides every dropback where the back has a route;
  against our even front that took the four-man rush's pressure from about 40% to 22%.)
- **Jet** (today's protection, unchanged):
  - **Center:** the four linemen block the four rushers one-on-one; the center helps.
    - **What he takes:** the first inside blitzer, within 3.5 yd of the middle and shallower
      than 3 yd.
    - **When:** once he can see him, after 6 + 12 x (1 - anticipation) ticks.
  - **Back:** checks for 0.3 s before releasing. Between 0.3 and 0.9 s, still in the backfield,
    he stays in for a blitzer coming inside 3 yd that the center can't take (outside, or the
    center is busy).
  - Most dangerous blitzer first: closest to the QB.
- **Half slide** (R: 13 4.3; to side s):
  - The centre blocks the slide-side tackle (he shades the centre: the slide-side A gap), the
    slide-side tackle the end; the man-side guard and tackle block their men.
  - **The slide-side guard** is the free zone blocker: he takes the first blitzer into the
    slide-side A / B gaps (from half a yard across the middle to 3.5 yd out, shallower than 3 yd)
    once he reads it, after 3 + 9 x (1 - anticipation) ticks (a zone blocker isn't late); until then
    he helps inside as the centre does in Jet.
  - **The back** checks: he sets beside the QB on the man side (a yard across, 0.6 m in front)
    until 0.6 s, and takes the first man-side blitzer (half a yard into the slide side at most)
    who's inside 1.5 yd of the line - or charging it: inside 4 yd and closing faster than 2 m/s (T:
    with the line alone the Cover 0 edge blitzer, 5 yd deep, came after the back had left) - as he
    sees him (lag 3 + 10 x (1 - anticipation) ticks), from 0.15 s. Then he runs his route from where
    he is.
  - Against Cover 0 (R: 13, the Zero table) the slide takes the A-gap safety, the back the edge
    safety, and the Mike - manned on the back - sees him block and rushes free inside (the green
    dog: the QB's hot). Seven rush against six; a rusher comes free on 65% of Cover 0 snaps (was
    83%; the research's 35-55% is for a six-man rush).
  - Anyone else coming is unaccounted (the QB's: hot). An edge blitzer outside the slide is one.
- **The protection menu** (Rob 2026-11-20; R: 13 2.1, 4.3-4.5; `protect.cpp`). Games call from the
  whole menu (`Rules::protection_menu`); with it off, Auto is Jet or the half slide as above.
  - **Full slide** (toward a side): every lineman zones the gap on his slide-side shoulder and owns
    the first down lineman in it; a second lineman in the same gap goes to the next man back. The
    backside end - outside the backside tackle - is the back's, unless the backside tackle's own gap
    is empty: then the tackle takes the end and the back checks the backside edge (the first
    backside blitzer to declare, until 0.6 s). The linemen left with nobody are free zone blockers:
    each picks up the first blitzer into his gap (half a yard either side; he sees him 4 + 12 x (0.70 - his play
    recognition) ticks late, at least 1 - 4 at 70 as before, 8 at 40, 1 at 99; the half slide's helper and BOB's
    centre the same; #92), the first also helps
    inside as the half slide's guard does, the second sits on the inside of the nearest rusher. A
    back on an end blocks with the back's pickup ratings and reaches for him from 2 m. (T: the back
    on the end against a plain four-man rush gave up 20% sacks; the tackle taking him when his gap
    is empty brought it to the half slide's level.) A stunt toward the back's side plays on the
    slide side instead (not built: a game against the back).
  - **BOB** (big on big): the four down linemen man-blocked as in Jet; the centre on the declared
    Mike if he rushes (else, after his read and 6 ticks more, any blitzer passing within 1.5 yd of
    him); the back scans both sides, closest to the QB first, for the first blitzer to declare (at
    the line or charging it), until 0.6 s.
  - **Seven:** a half slide with the tight end kept in on his edge - he takes any blitzer on his half
    (outside half a yard) inside 3 yd of the line. **Max:** Seven plus the fullback (or the second
    tight end) - the fullback takes the first blitzer on his side, inside or out. They stay in even
    when one is the concept's first read (the protection is the call; the QB skips their steps).
    Each absorbs the next threat on his side in the hot count, and that threat is his man (Rob
    2026-11-20): he takes him the moment he comes inside 4 yd of the line, with no scan lag, and the
    back leaves him alone - as he does any blitzer coming from outside a kept-in man who hasn't got
    anyone yet (the back starts 4-5 yd inside and lost that race to the edge).
  - **Max's read** (Rob 2026-11-20): with two kept in, the two or three routes left are a shot. From
    0.1 s after the set he reads them deepest first and throws the first whose window passes (before
    the concept's steps). Against a zero look (nobody deep) he takes a window 0.5 m tighter - no help
    over the top - and throws a man 8+ yd downfield with a 1 m step on his defender without waiting
    for the break (the go); and at 0.4 s after the set he throws it up anyway to the route 5+ yd
    downfield with the best window - a contested ball, nobody over the top to take it away.
  - **Max against Cover 0** (Rob 2026-11-20: it should be even or better there; 2-Man beating it is
    right). T, 11-on-11 tuner, 21 personnel, every concept forced into Max:

    | | Sacks vs Cover 0 | Yards a pass attempt vs Cover 0 |
    |---|---|---|
    | Before | 39.7% | - |
    | Kept in when first read; fullback's man off the line | 36.7% | - |
    | Max's read | 33.9% | 6.0 |
    | The go; the count's man for each kept-in blocker | 32.5% | 5.5 |
    | Double teams; thrown up at the set + 0.4 s | 8.5% | 7.9 |
    | Half slide, same personnel (for comparison, before double teams) | 21.1% | 4.1 |

    At that point it was still behind the half slide: nearly every rusher was picked up, but the
    QB waited for the routes' breaks and the sack came first. (T: keeping the back in to 1.4 s made it
    worse, 46%: his man joins the rush.) Then (same day) double teams and the throw-it-up rule: 8.5%
    sacks against Cover 0 (table below).
  - **Kept-in blockers** (all of them, Rob 2026-11-20): with nobody coming between 0.15 and 0.8 s
    they give the end on their side one shove as he passes (within 1.2 m: about 1500 N back upfield
    and a little wider, 6 ticks); they release at 1 s unless a blitzer is still coming at the QB on
    their side (then they wait, to 2 s). A man defender whose man stays in rushes half the time
    (green dog), decided at 0.4 s; the other half he stays on him. (T: always rushing, Max gave up
    9.3% sacks against the half slide's 5.8% from the same personnel.) The back's man still always
    rushes.
  - **Tags:** *scan* - the back stays in looking until 0.9 s (not 0.6). *Chip* - the back aims at the
    man-side edge rusher's outside hip (round his tackle, not through him) and, reaching him within
    1.2 m before 1.1 s, shoves him back upfield (as the kept-in help), then runs his route from
    there; a blitzer declaring first, he blocks him instead. (T: the research's 0.7 s window - from
    the gun spot the back never got there; pushed inward, the chip cut the end's corner for him.)
  - **The call** (AI, T): the quick game, screens, play-action and a box with at most one off-ball
    threat keep Jet / the half slide. Otherwise weights: half slide 1; Seven 0.45 on a deep drop
    with a tight end (0.15 other drops); Max 0.2 on deep drops with a fullback or second tight end;
    full slide 0.6 when the count shows three or more threats on a side (toward them), else 0.08 +
    0.3 x the mismatch toward the edge who needs the help (#34 step 4: an edge's need is his rush
    average - speed, finesse, power, technique - over his tackle's pass-block average - strength,
    footwork, technique, anticipation; the mismatch is min(1, the gap between the two sides' needs /
    24), the slide toward the bigger need if it's over 0.2; it was 0.3 toward a rusher rated 85+
    whoever blocked him); BOB 0.25 (0.05 against an overload).
    Against a zero look (nobody deeper than 10.5 yd) Seven x0.2 and Max x2 (Rob 2026-11-20: Max is
    an answer to all-out pressure now, with its own read; it was x0.2). Scan on 15% of the rest
    (30% on 3rd and 7+); chip on 0.04 + 0.5 x the mismatch, on the side that needs it (#34 step 4: a
    99 end over a 75 tackle draws it half the time, and a 99 tackle sends it to the other side; it was
    50% against a rusher rated 85+, else 4%). The calls roll on the
    protection's own stream.
  - **Double teams** (Rob 2026-11-20; `help_inputs`): a spare blocker - the free guard or centre (a
    full slide's second free man too) with no man of his own, a tight end or fullback kept in with
    nobody coming by 0.6 s - helps. Unless a blitzer nobody has is within 6 yd of him (then he stays
    ready for him), each tick he goes to the most dangerous rusher near him (within 1.8 yd for a
    lineman, who doesn't leave his post; 2.5 for a kept-in man; closest to the QB and inside 7 yd of
    him; one helper a rusher) and sets on the QB's side of him. Within 1.3 m, with a teammate's hands
    on that rusher, it's a double team: the teammate's hand fight (section 16) gets +0.25 to his
    counter of the rusher's move, his drive x (1.1 + 0.25 x the helper's strength / 100) and base
    x 1.25, and the rusher's drive x 0.85.
    - **The rusher's double teams** (#89 T2-21): a gate, not an average - under a double his power rush (the bull
      rush and long arm: their wind-up, the counter roll, the push) counts only up to his double teams, and his
      drive is x (0.85 + 0.6 x (double teams - 0.75)), at least 0.5, in place of the flat 0.85. A 95 power rusher
      with double teams 40 plays as a 40 once he's doubled. On a run the combo's roll (e2, section 16's run
      blocking) adds 0.5 x (double teams - 0.75). Unsent: no gate, 0.85, nothing on the run (as before).
      Measured (all four rushers power rush 95, every play, Cover 1 / 2 / 3 / 4): pressured 16.8% of dropbacks at
      double teams 40, 22.0% at 99 (sacks the same, 2.7%); designed runs 4.85 / 4.84 yards a carry - small, as
      planned: a combo is one block in a run.
    - T: Max (21 personnel) pressure 13.4% -> 10.2%, Cover 1 sacks 4.6% -> 4.0%. Tried and dropped:
      a push on the rusher instead (no effect); the spare taking over a rusher who'd beaten his man
      (a fresh hand fight against the spare - Cover 1 sacks 4.6% -> 8.5%).
    - Seven: a tight end who's the concept's first read runs his route (T: kept in with no read
      built for it, Seven gave up 7.3% sacks; 5.3% this way). Max keeps both in.
  - **Measured** (T; 11-on-11 tuner, 40 reps x concept x coverage, every dropback forced; Rob
    2026-11-20, with double teams and Max's read; the scan and chip rows are from before):

    | Protection | Personnel | Pressure | Sacks | Yards a dropback | Sacks vs Cover 0 |
    |---|---|---|---|---|---|
    | Half slide | 10 | 15.8% | 4.2% | 6.46 | 11.5% |
    | Full slide | 10 | 17.7% | 4.9% | 6.75 | 15.4% |
    | BOB | 10 | 15.2% | 3.3% | 6.33 | 6.2% |
    | Half slide + scan (before) | 10 | 22.6% | 4.7% | 6.01 | - |
    | Half slide + chip (before) | 10 | 25.4% | 5.1% | 6.35 | - |
    | Seven | 11 | 16.6% | 5.3% | 6.48 | 19.6% |
    | Max | 21 | 6.9% | 3.2% | 6.47 | 8.5% |

    Max against Cover 0: 41% completions, 7.2 yards an attempt, 12% of snaps 20+ yards - the
    one-on-ones thrown up; it still loses to 2-Man (11% sacks, 8 yards an attempt on 55%: two deep
    halves over tight man). The chip cut Cover 0 sacks (7.9% against 12.2%) and cost against man
    (Cover 1 3.3% against 1.2%: the back's route comes late). 400 games: 2.49 sacks per team, 22.0
    points, 7.11 yards a pass attempt. The five-man share (only the line blocked) is about 90% of
    dropbacks (research 70%+).
- **The hot count** (R: 13 4.2 step 6, 5.1-5.2; `protect.cpp`, `pressure.cpp`): the off-ball threats
  the protection doesn't absorb - in Jet everyone past the Mike; in a half slide also the first
  slide-side threat inside 3.5 yd (the free guard) and the first man-side one (the back). If one is
  left, his side is hot and that side's slot (B or X) is the hot receiver. The QB knows it with
  chance 0.55 + 0.4 x decisions.
  - **Pre-snap hot throw:** once a hot-side blitzer is through the line (inside half a yard) with
    nobody on him for 0.25 s - and he's still free when the QB would throw (*free blitzer*, below)
    - from 0.35 s, the QB throws the hot receiver if he's past 1 yd and his
    window is over 0.9 - 0.4 x pre-snap m, with chance 0.3 + 0.4 x pre-snap per tick.
  - **Sight routes:** a receiver whose key - a blitzer lined up within 4 yd across of him - is
    coming at the line faster than 2 m/s as he sees it (his lag + 6 ticks) converts, before 0.6 s and
    while he's shallower than 5 yd, with chance 0.5 + 0.45 x anticipation: a quick slant, (2, 0) then
    (4.3, 4 inside), settling there - the break 30 deg off the line (Rob 2026-12-04, #167; was (5.5, 4), about
    41 deg; the slant-flat research wants 30-45 deg off the line so a fast defender can't undercut it).
  - The reactive hot (below) still covers rushers nobody counted.
- **A man blocker whose man drops** (R: 13 4.3; any rusher in coverage): he looks for the unblocked
  man - one coming from outside him first (the zone exchange's blitzer), else the nearest - and sets
  in his lane, between him and the QB, 1.5-4 yd in front of the QB (Rob 2026-11-20; T: going to meet
  him where he was, the tackle ran upfield and the blitzer came past him inside); after his read lag
  + 6 ticks he picks up any blitzer passing within 1.5 yd of him (taking him off whoever was coming
  for him). More than one lineman can be on a blitzer pickup at once.
- **Tex stunt** (R: 13 7.1-7.2; the pass-off model T): on one side - away from the back with chance
  1.3 / 2.3.
  - The defensive tackle crashes into the offensive tackle's inside shoulder at the line (steered
    until hands lock); the end takes two jab steps upfield (to 0.3 yd, 4.1 out) until
    t_loop = 0.40 - 0.15 x his speed.
  - **The pick:** the tackle within 1.05 m of both blockers for 4+ ticks.
  - **The pass-off** rolls at t_loop: clean with 0.80 (the slide side of a half slide: both zone) or
    0.50 (man: Jet or the man side) + 0.30 x (the two blockers' mean play recognition - 0.70; #92, Rob 2026-12-02:
    seeing the stunt - anticipation until it's sent, which keeps reacting to the rusher's moves) - 0.25 x
    (the end's speed - 0.70) - 0.15 if picked, clamped 0.10-0.95. Clean: the line absorbs it, everyone
    keeps his man (#92 test: a Tex stunt passed off clean 37% / 54% at the line's play recognition 40 / 99) (T: the
    research swaps the two blockers; swapping hands mid-rush in our physics
    leaked a rusher every way we tried). Otherwise 60% **late** - the end loops free inside (through
    the B gap at 0.3 yd behind the line, 2.2 out, then at the QB) for 0.15-0.30 s, then his tackle
    reaches for him again (hands from 2 m) - and 40% **free**: loose until the free blocker (the
    centre in Jet, the slide guard) is within 1.5 yd of him.
  - **E-T** (Rob 2026-11-19; the paths T): the other way round - the end crashes inside, aiming
    at the B gap (the guard's outside shoulder, 1.9 yd) until hands lock, and rushes as an inside
    man - straight through the tackle's inside shoulder, the hand fight deciding it; the tackle
    jabs at the guard (0.3, 1.0 yd) until t_loop, then loops outside behind the end - 1.3 yd into
    the backfield, round the pile, aiming 1.2 m outside him - and turns up at the QB once he's half
    a metre outside him. The pass-off rolls as for Tex. Late: the guard gets back to him 0.15-0.30 s
    later; free: nobody inside can net a man looping outside, so the guard gets back to him
    0.45-0.65 s later. (T: steered inside with the tackle's hands on him, the end went through the
    B gap untouched - sacks 11.7% of dropbacks against Tex's 6.6% and no stunt's 3.9%; steered
    only until hands locked as an edge rusher, he arced back outside.) Measured (Cover 2 / 3 /
    Match / Tampa 2, 9 concepts): no stunt 3.9% sacks, Tex 6.6%, E-T 4.4%; the end gets more than
    0.8 yd inside his spot on about 60% of them.
  - Measured: stunting every four-man rush, clean 51% (slide side 79%, man side 48%), pressure and
    sacks about level with no stunt (clean ones cost the end's jab; late and free ones pressure 44%
    and 52%). The research expects +6 points of pressure and +2 of sacks on stunt snaps.
  - **Twist** (T-T; Rob 2026-11-20): the stunt side's tackle crashes across the centre at the far A
    gap (0.8 yd the other side) until hands lock; the other tackle jabs at his guard until t_loop,
    then loops flat behind him to the near A gap on the stunt side (a yard into the backfield, a yard
    across) and turns up at the QB. The pass-off rolls as for Tex with base 0.75 (0.88 when the
    centre zones: a half or full slide) - the centre sees it all. (T: at 0.65 / 0.80 twisting every
    four-man rush took sacks from 5.5% to 8.9%, Tex's 6.9%.) Measured (11 personnel, every four-man
    rush twisting): sacks 7.9% (none 5.5%, Tex 6.9%; research +1.5 to +3), clean 79%.
- **Rushers in coverage** (Rob 2026-11-20: exotic pressure needs rushers who can take coverage;
  `pressure.cpp`). Any of the four rushers can be given an underneath zone (its landmark, band and
  carry depth). He sells a rush step (0.2 s to the line; a stand-up outside linebacker opens
  straight away), then runs to his landmark at 85% speed. There - or from 1 s - he plays the zone at
  90%: the receiver nearest his landmark inside his band (2 yd either side) and no deeper than his
  carry + 1 yd, he walls - a yard on the QB's side of him - else he sits on the landmark; never
  deeper than his carry. He isn't a rusher (no pressure, sacks or rush count); he counts in the QB's
  windows; a throw passing within 1 m of him in the first 30% of its flight is tipped (incomplete)
  with chance 0.25; within 2 m of a catch he contests it (a lineman's hands: ball skills 0.3), and
  the ball passing within reach gives him the usual defender's chance at it. After the throw he runs
  to the ball like the other rushers. His blocker follows the man rule above. Passes only: on a run
  the call is off.
- **Mike creeper** (R: 13 8.1-8.2; Cover 3 / 3 Match only): the Mike rushes the lean-side B gap (2.3
  yd) from (4.5, 1.5), the weak hook takes the middle, and the lean-side end drops (a rusher in
  coverage) into the hook / curl window: landmark 7 yd deep and 5 out, band 1-10 yd out, carry 9.
  Four rushers. Measured against plain Cover 3: pressure lower, sacks about level, the offense better
  (9.8 vs 8.3 yards per attempt: he covers his window less well than the hook he replaces).
- **Zone exchange** (Rob 2026-11-20; `Exotic::ZoneExchange`): the edge on the call's side - the lean
  side, or in the odd front the stand-up outside linebacker (always the left) - drops into the zone of
  the underneath defender on his side (slot 2 left, 3 right: a curl-flat, hook-curl or apex), who
  shows his coverage and blitzes off the edge, aiming a yard outside where the end lined up. The rush
  count stays the same (four on Cover 3 / 2, five on the fire zone); the protection sees the wrong
  man come. Not with a creeper. Tuner: `--exchange`.
  - Measured (T; 11-on-11 tuner, every eligible call exchanged; sacks / yards a dropback, plain call
    in brackets): Cover 3 6.5% / 6.4 (1.7% / 7.8), 3 Match 6.7% / 5.9 (1.7% / 6.1), Cover 2 6.7% / 7.0
    (8.8% / 5.8), Tampa 2 2.7% / 7.3 (6.5% / 7.3), fire zone 5.0% / 7.6 (4.6% / 9.5). The QB throws
    sooner (1.73-1.79 s against 2.02-2.32). (T: with the tackle helping inside instead of looking
    outside, 9-11% sacks.)
- **Pickups** use the same hand fight as the line (section 16). As a rusher, a blitzer has his
  speed, strength = (hit power + tackling) / 2 - 15, technique 55, power moves = hit power - 10,
  finesse 60. As a blocker, the back has strength = (break tackle + blocking) / 2 + 5 and technique =
  blocking + 5, both at least 30 (#34 round 4, T: it was break tackle - 20 and anticipation - 20, 55
  each at 75; his blocking now counts - the third-down back's pass blocking).
  A lineman picks a blitzer up with his own ratings (audit F20, 2026-12-09: the slide's free man, the half-slide
  guard, the BOB and Jet center and a man blocker whose man dropped all blocked with the center's). Measured at batch
  end.
- **Green dog:** a man defender whose man stays in to block joins the rush.
- **Free rusher:** a blitzer nobody picks up reaches the line unblocked (counted in tuning).
- **Hot throw:** after 0.45 s, a free blitzer within 5 yd of the QB triggers the hot check.
  **Free blitzer:** not in a block, not down, and his assigned blocker isn't within 1.5 m of him
  between him and the QB, about to take him (T, Rob 2026-11-18: counting him free until hands
  landed made a timed fire-zone blitzer the hot on 69% of snaps, was 39%; counting any assigned
  one as covered hid the ones who ran around their blocker: 43% sacks). The pre-snap hot uses the
  same test when it's time to throw.
- **Sack:** an unblocked rusher (linemen and blitzers) within arm's reach of the QB (0.6 m
  beyond touching). *Pressure* = any rusher within 2 yd while the QB is in the pocket - not once he
  has taken off to scramble (pass timing rework: a tackle he runs past isn't pass-rush pressure; a
  third of the old count, 39% of the tackles' pressures, was that).
- *S:* on runs a blitzer is picked up only if he comes through a free blocker's gaps (section
  16, *Run blocking off the Mike*); otherwise he goes straight at the backfield.

## 11. The QB's eyes

R (zone defender rules: eye rules), numbers T.
- The eyes are a spot on the field. Defenders see it with their own lag.
- **AI QB:**
  - **On his drop:** he holds the middle (a look-off) with chance 20% + 60% x anticipation;
    otherwise he stares at his first read.
  - **Reading:** his eyes go to the step's primary receiver (the high route of a high-low, the
    outside route of an out-in: that's what pulls the key), then to whoever the key picks.
- **Human QB** (Rob's call, 2026-11-17: steering the eyes live is too fiddly):
  - Picks before the snap where his eyes start: left, middle or right (`PassSetup::eyes`).
    That's a spot 15 deep, at 14 left, the middle or 14 right.
  - They stay there until he starts a throw.
  - A pre-snap choice also overrides the AI's drop.
- **The windup:** for everyone, the eyes go to the target when the throwing motion starts
  (the release time before the ball is out: 0.25 s at 75 release speed).
- **Who reads them:**
  - **Post or free safety:** shifts 35% of the way toward the eyes, at most 4 yd, when they are
    more than 6 yd downfield.
  - **Underneath zone player with nobody to cover:** drifts 35% of the way toward them, at most
    3 yd, when they are within 12 yd of his spot.
  - **How far he follows them** (#98, Rob 2026-11-30; section 40): both the share and the cap above are
    multiplied by 1 + 2 x (0.75 - play recognition), kept within x0.4 to x1.7. That is x0.52 at 99 (a sharp
    safety stays home), x1 at 75 (as before), x1.7 at 40 (a raw one drifts). How fast he sees the eyes is still
    his lag (anticipation).

## 12. Defensive call sheet

`Game::setup_for_next` (game.cpp). Base mix (R, coverage review, mapped onto our calls):

| C1 | C2 | C3 | C3 Match | Tampa 2 | C4 | Palms | 2-Man | C0 | Fire zone | C6 / C8 |
|---|---|---|---|---|---|---|---|---|---|---|
| .21 | .08 | .18 | .08 | .04 | .11 | .05 | .03 | .04 | .11 | .07 |

(Cover 6 / 8 came in on 2026-11-21 at .07, taken from quarters (.15) and palms (.08): the quarters family was .23
against the NFL's 14-16%.)

About a quarter of snaps bring five or more rushers at league-average dials (NFL ~26%): fire
zones, Cover 0, and the Cover 1 robber blitz.

- **Situations:**

  | Situation | Adjustment |
  |---|---|
  | 3rd/4th and 3-10 (the pressure down) | Cover 0 x1.5, fire zone x1.5, Cover 1 x1.2 |
  | 3rd/4th and 3 or less | Cover 1 x1.8, 2-Man x1.5, Cover 0 x2 |
  | 3rd/4th and 7 or more | Cover 1 x0.8, Cover 0 x0.5, fire zone x1.5; Cover 2, Quarters, Palms, 2-Man, Tampa 2, Cover 6 x1.5 |
  | Red zone (inside the 20) | Cover 1 x1.6, 2-Man x1.4, Cover 0 x1.5 (x2.5 inside the 5) |
  | Two-minute defense (end of a half, offense behind) | Cover 0 x0.2, fire zone x0.5; Cover 2, Quarters, Tampa 2, Cover 6 x1.6 |
- **Coordinator dials** (`Team::dc`, 0-100, 50 = league average):

  | Dial | Effect |
  |---|---|
  | Aggression | Cover 0 and fire zone weights x (0.3 + 1.4 x r) |
  | Man lean | Cover 1, 2-Man and Cover 0 weights x (0.5 + r) |
  | Disguise | the disguise share |
  | Bracket | chance of bracketing (below) |
  | Odd front (Rob 2026-11-20) | the odd front's share x (r / 50): 15% of early-down snaps at 50 |
  | Slant | the slant rate x (r / 50) |
- **Robber blitz:** 45% of Cover 1 calls (60% on 3rd and 3-10) x the aggression factor (never in
  two-minute).
- **Bracket:** in Cover 1 (no blitz) or 2-Man, if the offense's best receiver beats the
  average of the other three by 4 or more, with chance 0.8 x bracket dial.
  "Best" = (speed + route running + hands) / 3.
- **Personnel** (section 22): against an in-line tight end (11) two-high shells x0.85 and Cover
  1 / 3 / 3 Match x1.1; against 12 or 21 (base defence) x0.7 and x1.2; against four wide (10) x1.3
  and x0.9.
- **Cover 1's variants** (#34 round 4, Rob 2026-11-21: play calls, not a rule; T), on every Cover 1
  call but the robber blitz:
  - **Robber:** the box safety robs the middle at 9 yd; a linebacker has the tight end (the Mike has
    the back).
  - **Rat:** the box safety has the in-line tight end in man (5 yd off, inside shade) - with none, the
    back, from 8 yd - and the linebacker who had him is the rat, sitting in the low middle at 6 yd (carrying
    crossers to 8).
  - **The choice:** Rat on 35% of calls, x(1 + 1.5 x tilt x (0.5 + play calling / 100)), 10-90%. The
    tilt: who the linebacker would cover (the in-line tight end, else the back: speed, route running and
    hands averaged) against the linebacker (speed, man coverage, play recognition), compared with the same
    matchup between two average teams, / 15 (-1..1). The call shows in the play-by-play.
  - Measured (20 games each): Rat on 85% of Cover 1 calls against a star tight end, 35% against an
    average one, 10% against a weak one.
  - More variants for every defensive call are still to come (Rob; docs/defensive-variants.md).
- **Cover 3's variants and side** (docs/defensive-variants.md 4.3, Rob 2026-11-21; T), on every Cover 3 /
  3 Match call: Buzz 40%, Sky 35%, Cloud 25%, then:
  - Cloud keeps the box safety high (a seven-man box): x0.5 on run downs (1st and 2nd and 10 or less,
    3rd and 2 or less);
  - the run threat k (below; 0 when the run game is weak): Sky x(1 + 0.6 k), Cloud x(1 - 0.5 k);
  - a star outside receiver (4+ better than the other three, as the bracket reads him): Cloud x(1 + 0.5
    x (0.5 + play calling / 100)), rotated to his side;
  - the side: strong, weak on 25% x(1 - 0.5 k) of Buzz and Sky calls (and of Cloud calls with no star).
  - The play-by-play names it: `[cover 3 (zone), sky, strong]`.
  - Measured (30 games): Buzz 46%, Sky 37%, Cloud 17%, weak 25% of Cover 3 calls. Outside zone (11
    personnel, 400 runs each) at a strong Sky rotation 3.4 a carry, away from it 5.4, at the strength
    when the rotation went weak 6.0. Against 11 personnel on the run-down mix, Cover 3 gives up 5.5 a
    carry (5.25 when the safety always came down on the right): rotating to the tight end leaves the
    weak side to the nickel. Cloud keeps the box safety high: 6.8 a carry from 11 when it rotates strong.
- **Cover 6 or 8** (docs/defensive-variants.md 4.6; T): quarters to the strength (Cover 6) on 65%, away (Cover 8)
  on 35% x(1 - 0.5 k) (a run threat keeps the run-first quarters safety on the tight end's side). Against a
  star outside receiver (as the bracket reads him) the quarters side goes to him - corner and safety both
  on him - with chance 0.2 + 0.6 x play calling / 100. Play-by-play: `[cover 6 (quarter-quarter-half)]`,
  `[cover 8 (half-quarter-quarter)]`. Measured (30 games): 5.7% of passing snaps (NFL ~8%; the situation
  and personnel scales move it), Cover 8 on 38% of them. League (400 games, even teams): 23.6 points (22.7
  before Cover 6), 7.42 yards a pass attempt (7.18), 4.16 yards a carry, 2.55 sacks. The position grid after it:
  a 99 safety +1.1 points a game (+0.5 before the variants), a 99 nickel +1.9 (+1.7).
- **Cover 0's variants** (docs/defensive-variants.md 4.1; T): safeties 50%, double A 25%, nickel edge
  25%, each x(1 + tilt x (0.5 + play calling / 100)) for its matchup (at least x0.1): double A against
  the offense's centre, nickel edge against its weaker tackle, tilt = (an average lineman - him) / 15
  (pass blocking: strength, technique, anticipation, footwork; -1..1). The nickel edge comes at the
  weaker tackle when the tackles differ by 3 or more, else from the weak side. Play-by-play: `[cover 0
  (blitz), double A]`, `[cover 0 (blitz), nickel edge, weak]`.
  - Measured (11-on-11, 200 reps of smash each): sacks safeties 35%, double A 25%, nickel edge 33%
    (Cover 1 1%); rushers 7, 7, 6.3 (the nickel edge's safety on the back covers him when he releases). In
    30 games: safeties 45%, double A 28%, nickel edge 27% of Cover 0 calls.
  - League (400 games, even teams, after both): 22.7 points, 4.18 yards a carry (4.14 before), 2.65 sacks
    (2.53), 7.18 yards a pass attempt.
- **The run threat** (#34 the back, Rob 2026-11-21; T): a strong run game draws a safety into the box.
  Single-high (Cover 1, 3, 3 Match) x(1 + 0.8 k) and two-high (2, Tampa 2, 4, Palms, 2-Man, 6) x(1 - 0.5
  k), each at least x0.2. k = threat x situation x coordinator:
  - threat: 0.6 x (the offense's starting back's speed, elusiveness, break tackle, trucking and vision,
    averaged, - 75) / 20, plus after 8 carries 0.4 x (this game's yards a carry - 4.3) / 2 (each
    part -1..1; a weak run game makes it negative: more two-high);
  - situation: 1 on 1st / 2nd and 10 or less and 3rd and 2 or less, 0.3 on 3rd and 5+, else 0.6;
  - the coordinator: 0.5 + play calling / 100 (1 at 50).
  - Measured (30 games a back): single-high on 65% of snaps against a 95 back, 52% against 75, 35%
    against 55; a 75 back's runs make 4.70 a carry against single-high, 4.92 against two-high.
- **Front** (Rob 2026-11-19; section 16, *Fronts*; mix T): inside the 3, or 3rd / 4th and 1, the
  goal-line front on 70%; 3rd / 4th and 7+ and the two-minute drill wide 9 30%, even 50%, over and
  under 10% each (T: wide 9 at 45% - 3rd-and-long sacks 11.9% against it, 6.3% against the even
  front: its two 3-techniques beat the guards in game situations); otherwise even 30%, over 35%,
  under 25%, wide 9 10%. A slant on 15% of the other snaps on 1st and 2nd down, 8% later, either way.
  Then (Rob 2026-11-20) the odd front on 15% of the non-goal-line snaps (6% on passing downs) x the
  coordinator's odd-front dial / 50, and the slant rate x his slant dial / 50.
- **Stunt kinds** (Rob 2026-11-20): E-T 35%, the twist 15%, Tex 50% of the stunts. (T: twists on 20%
  made 2.80 sacks a team a game, 2.77 at 15%.)
- Decision 19: only what a coordinator can know (down, distance, field, clock, score,
  personnel). No reading the offense's call.

## 13. Offense: routes and concepts

Route shapes, in yards from the receiver's spot. Downfield first; across is + toward his own
sideline. The back's depths count from the line.

**A play sets a route's depth** (Routes Bible: depths are typical; Rob 2026-12-05 approved the plan): the assignment's
`"depth"` moves the whole route by the difference from its typical depth, so the break, its angle and what he does
after it carry to the play's depth (an out at 8 is square at 8). The typical depths: slant 4.5, out 5, hitch 6, curl, dig,
post and corner 12, deep dig 15, stick-nod 5; the flat's and the drag's depth is their level (flat 3, capped; drag 1-6,
its own 6). The go, seam, option, screens and swing have none to set (the checker refuses one), nor yet the back (his
routes count from where he lines up; the conversion to the line comes first). Outside a route's usual range (slant 3-6,
out 3-8, hitch 5-8, curl / dig / post / corner 10-15, deep dig 14-18, flat 1-3, drag 1-6, stick-nod 4-6) the checker
notes it; a play may go there. The play card draws the play's depth. A named `"variant"` and a drawn `"option"` on a
route other than the option are read but refused by the checker until built (B steps 2-4). Measured at batch end.

| Route | Waypoints |
|---|---|
| Go | (40, 0) |
| Seam | (40, -1.5) |
| Slant | (4.5, 0) → (6.5, -3.5) → (16.5, -21): a 4.5-yd stem, then 30 deg off the line, the catch at 6.5 deep and 3.5 inside, and the 30 deg line held past the catch spot; after the catch he turns upfield as any carrier does (Rob 2026-12-04, Routes Bible `docs/design/routes-bible.md`, Slant; was (3, 0) → (6.5, -6) → (11, -16) → (12, -30), a 3-yd stem then flattening. Not built yet: the fat-then-skinny variant and the sit-vs-zone option. Measured at batch end) |
| Out | (5, 0) → (5, 8) → (5, 25): a quick out, square at 5 (Routes Bible (`docs/design/routes-bible.md`), Rob 2026-12-04; was 7, and this row still said 10). Measured at batch end |
| Dig | (12, 0) → (12, -14) → (12, -30) |
| Post | (12, 0) → (30, -18): a 12-yd stem, then 45 deg off the line toward the goal post, still stretching the field vertically (Rob 2026-12-04, Routes Bible `docs/design/routes-bible.md`, Post; was (32, -12), about 59 deg off the line). From a wide slot the 45 path crosses toward the far hash. Measured at batch end |
| Corner | (12, 0) → (19, 7) → (30, 18): 45 deg toward the front pylon, caught 14-20, on to the sideline (Routes Bible (`docs/design/routes-bible.md`), Rob 2026-12-04; was (28, 10)). Measured at batch end |
| Curl | (12, 0) → (10, -2): back at 45 deg (Routes Bible (`docs/design/routes-bible.md`), Rob 2026-12-04; was (10, -1.5), about 53 deg). Measured at batch end |
| Hitch | (6, 0) → (5, 0) |
| Flat | (1, 4) → (2.5, 12) → (3, 25): capped at 3 deep (Routes Bible (`docs/design/routes-bible.md`), Rob 2026-12-04; was 3, climbing to 4). Measured at batch end |
| Drag | (R, -1) → (D, -20) → (D, -35), D the play's depth (1-6; its own 6), R = D - 3 (D / 2 at 4 and under): the inside release, a 9 deg climb, then flat across (at 5 the old shallow's path, so Mesh's drags pass a yard apart). Drag and shallow are one route (Routes Bible (`docs/design/routes-bible.md`), Rob 2026-12-04): Mesh's shallow is a drag at 5 (was its own route, (2, -1) → (5, -20) → (5, -35)). At 1-3 deep the QB wants 0.8 m more window (T) until the drag is a yard past the far tackle: behind the line's bodies the throw works poorly, so it's rarer, never ruled out. A play sets the depth on the assignment (`"depth": 5`; any route's, above). Measured at batch end |
| Deep dig | (15, 0) → (15, -14) → (15, -30): Dagger's dig, under the seam (R: 12 6.8) |

Routes stay 3 m inside the sidelines and short of the end line.

- **Route conversions** (R: 12 3.2-3.4; read engine only - the classic QB keeps fixed routes;
  `routes.cpp`). The QB knows them (they share the read), so his lead follows the new route.
  - **Drawn decisions only** (person-bible, Pre-snap, Locked 2026-12-07; audit F6, 2026-12-09): the drag's and the
    dig's sit, the match-call recheck and Dagger / Mesh's flip at the line happen only when the play draws them (the
    play library's `"option": ["sit"]` on a drag, dig or deep dig, `["recheck"]` on any route; no field for the flip
    yet). No play draws them yet, so today they're off: those routes run as drawn and the concepts keep their side.
    Measured at batch end.
  - **Man or zone:** each receiver reads it at 0.7 s or 5 yd: man if a man defender has him;
    against a match call (3 Match, quarters, palms) a defender locked on him by 1.2 s flips it to
    man (only when the play draws the recheck, above). Wrong with chance 0.10 + 0.32 x (0.75 - coverage recognition), at least 2% (#89 A: 21% at 40,
    10% at 75 as before, 2% at 99; was 0.25 - 0.20 x route running).
  - **Settling against zone** (#89 A): every slide away from an underneath defender below (option, curl,
    hitch) is x(1 + 2 x (coverage recognition - 0.75)), at least 0: 1.48 at 99, 0.5 at 50.
  - **Drag vs zone** (when drawn, above): once a yard past the middle, 4+ yd downfield, with nobody within 4
    yd: he settles there (stopping takes his braking distance). Vs man: runs through.
  - **Dig / deep dig vs zone against two-high** (when drawn, above): 17 yd across from his spot with nobody within 4 yd:
    he sits (in the hole past the hook, in front of the safety). One-high or man: runs through.
  - **Curl / hitch vs zone:** coming out of the stem, the settle point slides up to 2 yd (curl) /
    1.5 yd (hitch) away from the nearest underneath defender within 4 yd (x the settling factor above).
  - **Seam read** at 10 yd: zero or man, run through. One-high: if the post safety is 3+ yd to the
    other side, bend to the post (30, -8). Two-high: capped (a defender within 3 yd over the top and
    one 3+ yd underneath) sit at 13; otherwise split - aim halfway between the middle of the two
    safeties and his side's safety.
  - **Corner:** none - it runs as drawn (Rob 2026-12-04, #129: a route converts only when the play draws the option; was flatten
    vs two-high to (16.5, 8), push vs one-high to (24, 10)).
  - **3rd and 4th down:** none - routes run as drawn (Rob 2026-12-05). The old automatic stretch (3+ to go: hitch
    max(6, to go + 1) up to 9, curl max(12, to go + 2) up to 15, dig max(12, to go + 1) up to 15) is off; a
    per-route pre-play / pre-snap toggle replaces it (QB Pre-snap Bible, #174, not built). The QB's own sticks
    deferral (section 12) stays. Measured at batch end.

| Concept | A | B | X | Y | RB | Classic read order | Reads from |
|---|---|---|---|---|---|---|---|
| Four verticals | go | seam | seam | go | flat | B X A Y RB | 1.5 s |
| Slant-flat | slant | flat | flat | slant | hitch | A Y B X RB | 0.9 |
| Smash | hitch | corner | corner | hitch | flat | B X A Y RB | 1.3 |
| Dagger | deep dig | seam | drag | curl | flat | A X B Y RB (#167; was A B Y X RB) | 1.6 |
| Curl-flat | curl | flat | flat | curl | drag | A Y B X RB | 1.2 |
| Mesh | post | drag | drag at 5 | corner | flat | B X Y A RB | 1.2 |
| Y-option (by the tight end's side) | go (#1 his side) | **option** (the Y) | drag (#2 away) | dig (#1 away) | flat | Y, #1 away, #1 his side, #2 away, RB | 1.3 |
| Stick-nod (by the tight end's side) | hitch (#1 his side) | **stick-nod** (the Y) | seam (#2 away) | post (#1 away) | flat | Y, #1 away, #1 his side, RB, #2 away | 1.6 |
| PA cross (by the tight end's side) | post (#1 his side) | dig (the Y's cross at 12) | drag (#2 away) | go (#1 away) | flat after the fake | #1 his side, Y, RB, #2 away, #1 away | 2.0 |
| Boot (by the tight end's side) | deep dig (the over, #1 his side) | drag (the Y, across) | flat (#2 away) | go (#1 away) | flat after the fake | #1 his side, #2 away, Y, RB, #1 away | 2.0 |
| Outs (#34 step 2b) | out (7 yd) | seam | seam | out (7 yd) | flat | A Y B X RB | 1.3 |

- **Outs** (#34 step 2b; T): both #1s run 7-yard outs, the #2s run the seams to hold the safeties,
  the back the flat. Read: the out on his side (from 1.2 s to 1.9), the seam on his side (1.8-2.4),
  the out away (1.7-2.5); the back from 2.4 s. (The playbook had no concept whose first read was an
  outside receiver's intermediate route; the out was 10 yards and nothing ran it.)

- **Tight-end concepts** (Rob 2026-11-18; section 22): routes and the read go by the tight end's
  side - #1 there, the Y (him), #2 away, #1 away, the back - and the read starts on his side. In 10
  personnel the left slot is the Y. (The classic QB's read order is written for a Y on the left.)
  - **Option** (T): a 6-yard stem; at 5 yards he breaks. Against man: away from his man's leverage
    - out if the defender is inside him, in if outside - flat across at 6 yards. Against zone: he
    sits, sliding up to 2 yards away from the nearest underneath defender.
  - **Stick-nod:** the stick's stem to 5 yards, a nod a yard outside at 6, then up the seam.
  - **Play-action** (`PassConcept::fake`; Rob 2026-11-18; T): the QB and the back fake an inside
    zone away from the tight end for 0.55 s - the QB rides the back to the mesh, eyes on him; the
    back runs the fake toward the hole (a yard past the line, 1.5 yd across) until 0.7 s, then his
    route from there - and the QB drops after it (his set, and the read, 0.55 s later).
    - **The bite:** the defenders who key the backfield - hook, middle hole, Tampa Mike, robber,
      apex, curl-flat, the man on the back, and the quarters / palms safeties - read run at their
      run-recognition time (box 0.3 + 0.25 x (1 - play recognition) s; those safeties 0.45 + 0.3 x)
      and play it - two yards downhill, drifting toward the fake - until 0.1 + 0.6 x (1 - play
      recognition) s after the fake ends (0.8 s at 75). Man defenders on a receiver and deep players
      don't bite. Measured: the Cover 3 hooks are a yard shallower at 0.85 s (7.7 yd vs 8.7 on a
      dropback); the bite is worth about 0.6 yards a dropback to PA cross (10.4 vs 9.8 without).
    - **The alignment** (#98, Rob 2026-11-30; `docs/research/play-action-and-fakes-evidence.md`): under centre
      the QB turns his back and the mesh looks like the real run, so the bite above is the full bite. From the
      gun the bite (from his read of run to his read of pass) is **a quarter** as long in 10 and 11 personnel,
      and **three quarters** with two tight ends or two backs (12, 21, 13, 22: the heavy look sells the run by
      itself). The rush's read below is the line's sell and isn't changed. Measured (section 40).
    - **His play fake** (#89 F): every read of the fake - the biters' and the rush's below - lasts
      0.4 x (play fake - 0.75) s longer (+0.1 s at 99, -0.14 s at 40); the rush's half that. Until sent
      every QB fakes as a 75. Measured (PA cross and the boot, Cover 1/2/3/4): play fake 40, 9.0 yards
      an attempt and 67% completed; 99, 11.2 and 74%.
    - **The rush plays the fake** (Rob 2026-11-19; T): each defensive lineman reads run off the
      fake and the line, and plays it - squeezing toward the mesh at 45% drive, no rush moves -
      until he reads pass at 0.3 + 0.35 x (1 - anticipation) s + 0.15 s for the line's sell (0.54 s
      at 75), + 0.2 x (the QB's play fake - 0.75) s (#89 F). The line itself pass-sets as usual. (T: the line firing out to sell the run for the
      length of the fake, then setting, left it out of position - PA cross sacked on 58% of
      dropbacks.) The rushers are about half a metre shallower at 0.9 s than on a straight drop.
      PA cross (11 personnel, every coverage): 8.74 yards a dropback, sacks 11.5%, pressure 50%
      (8.22, 13.0% and 62% without it).
    - **The bootleg** (`PassConcept::boot`; Rob 2026-11-19): the fake is the outside zone toward
      the tight end (the back runs at 3 yd across), and after it the QB rolls out the other way -
      sprinting to 6 yd deep and 5 yd across (the pocket's slide room widened to 7 yd that side).
      The flood to the boot side: #1 there clears deep (go), #2 there runs the flat, the tight end
      drags across under it, and #1 on his side runs the over (the 15-yard deep dig across). Read:
      the flat (1.7-2.4 s), then the over (2.3-3.0), then the drag (2.2-3.4); the back after 3.0.
      (T: reading the over first, 5.5 yards a dropback and 11.8% sacks: he waited on it with the
      boot-side end closing.) Measured (11 personnel, every coverage): 5.8 yards a dropback, 71%
      complete, sacks 4.0%, pressure 22%, thrown at 2.1 s.

The read engine's steps per concept are in section 14.

- **Route running:** the speed a receiver carries into a break depends on how sharp the turn is
  and his route running: 0.25 + 0.75 x cos(turn) + 0.25 x route, times his top speed. He brakes
  at 0.8 x his drive. Near a break (within 2 m) he cuts harder: drive x (1 + 0.6 x route).
- **Routes by depth** (#89 C): a receiver has short, medium and deep route ratings. Each route reads
  its depth: **medium** = out, dig, curl; **deep** = go, post, corner, seam, deep dig, stick-nod;
  **short** = the rest (slant, flat, hitch, stick, whip, drag, swing, screen...). The depth's rating is
  read in the cut above, the cover man's reaction at the break (section 7), the window the throw
  needs and how hard the catch is (section 15). His turn rate and the QB's judgement of him (section
  14, *Playing to his receivers*) read the three's mean. Until sent, each plays as route running.
  Measured against man (route running barely moves zone): short routes 40 / 99, completion 61% / 65%
  over every play; deep routes 40 / 99 on four verticals, 14.7 / 15.5 yd an attempt.
- **Avoiding bodies:** receivers curve around anyone standing within 2.2 m ahead and 1.1 m
  either side.
- **Offensive call sheet** (R: docs/research/football-philosophy/08-calling-situations.md 12.1-12.2):
  - **Pass rate by situation:**

    | Down | Pass rate |
    |---|---|
    | 1st | 50%; 62% at 15+ to go; 42% backed up (own 10 or worse) |
    | 2nd | 40% at 1-3 to go, 52% at 4-6, 61% at 7-10, 68% at 11+ |
    | 3rd | 35% at 1, 55% at 2, 87% at 3-6, 93% at 7-10, 88% at 11+ |
    | 4th (going for it) | 40% at 1, 70% at 2-3, 92% at 4+ |
    | Red zone, 1st/2nd down | 53% (opp 20-11), 50% (opp 10-6), 45% (opp 5-1) |
  - **Score and clock** (1st and 2nd down): trailing by 9+ in the 4th 85%; trailing late (last 5
    min) 80%; last 2 min of a half, not leading, 75% (2nd quarter) / 90% (4th); leading by 1-8 in
    the last 5 min (four-minute offense) 30%; leading by 9+ in the 4th 35%. Second half: leading by
    17+ -10 points, trailing by 17+ +12 points.
  - **The play-caller's run <-> pass tendency** (#95, section 28; replaced the head coach's aggression
    here 2026-11-26): in neutral situations only (1st and 2nd down with none of the score-and-clock
    lines above), +8 points of pass rate at 20 (pass first), -8 at 1 (run first), none at 10.
  - **Concepts by distance** (#34 step 2b; T): 3 or less to go: slant-flat x2, curl-flat, mesh,
    smash x2. 7 or more: four verticals, smash x2, dagger, mesh, curl-flat, outs x2. Otherwise
    slant-flat x2, smash x2, dagger, curl-flat, mesh, outs x2 (four verticals only on long
    distances). From 12 and 21 personnel outs joins verticals, slant-flat and dagger. (The concepts
    whose first reads are the outside receivers count twice: with each concept once and verticals
    everywhere, outside receivers drew 22% of targets, NFL ~36%.) With a tight end (11 personnel) Y-option
    joins at 6 or less to go, stick-nod - a shot - at 4 or more but only on 30% of those calls (T:
    every time it was eligible, 7.8 yards a pass attempt in games), PA cross on 1st and 2nd
    down at 4 or more to go (NFL: play-action about 25% of early-down dropbacks), and the boot on
    1st and 2nd down at 3 or more to go. From 12 and 21 (section 22) the boot joins PA cross on
    early downs and in short yardage.

### Screens

Rob 2026-11-19 (`Route::Bubble`, `Stalk`, `Screen`; `PassPlay::setup_screen`, `screen_inputs`,
`second_level_walls`).

- **The bubble** (concept "Bubble"): both slots bubble - a step back and out behind the line (0.7
  yd back, 2 out), then flat out to 5 and upfield; both #1s and the back **stalk** (no route: each
  blocks the defender on his side nearest the bubble, underneath, inside 9 yd - T: on his own
  corner the man over the slot was free and 57% of bubbles lost yards; the back in the flat ran
  under the throw and caught it 4 yd deep). The QB picks the side with the numbers (fewer underneath
  defenders: the side choice, section 14), never a tight end's side (he stalks), and throws it as he
  catches the snap (set at 0.4 s; the route counts as ready once the receiver is moving).
- **The back's slip screen** (concept "RB screen"): the receivers clear out deep, the back slips out
  at once (no check, no blitz pickup) to 2 yd behind the line outside his tackle and settles; the
  line pass-sets, then at 0.9 s the guard, centre and tackle on his side let their men go - a 3 m/s
  first step out - and lead it: to spots in front of the catch (0.5-3.5 yd downfield, 6.5-3.5 yd
  out), then after the catch onto the nearest defender in front of the ball. The QB sells the deep
  drop and dumps it at 1.1 s (T: at the drop's 1.35 s the rushers let go got there first: 7.7%
  sacks).
- **The line holds on a screen:** when the ball goes to a screen the blocks don't let go at the
  throw (T: with every block let go the linemen ran the bubble down behind the line - 58-76% of its
  first tackles); after the catch a lineman still on his man keeps him (he can reach out as the
  carrier passes), and the stalkers and escorts wall defenders off like a run's second-level blocks
  (section 16).
- **Measured** (every coverage, 30 reps): the bubble 2.8-2.9 yards a play, 73-76% complete, thrown at
  0.7 s, 25-28% for a loss, 14-15% for 10+ - by coverage from 9.7 against Cover 4 and 8.0 against
  Palms to about 0 against Cover 2, Tampa 2 and the fire zone (the squat corner and the flat
  defender sit on it). The RB screen 3.3-3.9 a play, 82-85% complete, thrown at 1.4 s, sacks about
  1%. (NFL screens about 5 a play: these are low-risk, low-yield.)
- **In games:** the bubble joins 80% of the early-down pass menus at 3 or more to go, the RB screen 80% of
  the 1st- and 2nd-and-7+ menus (QB realism follow-up, Rob 2026-11-22: more throws behind the line; was half,
  and the RB screen on 2nd down only. T: in every eligible menu they cost 1.3 points a game for 0.8 more points
  of share; at 80%, throws behind the line are 7.1% of attempts, caught 75% (NFL ~78.5%), and the league scores
  21.8 points, 7.06 yards a pass attempt. With the back's swing (below) the share is 13.9%.
- **The back's swing** (QB realism Q6, Rob 2026-11-22; `Route::Swing`): in four verticals, Smash, Dagger, Mesh,
  Y-option and stick-nod the back runs a swing instead of a flat - out and around from beside the QB to 2 yd
  behind the line, 12 yd wide, and settles there; it's his concept's checkdown as the flat was. A catch behind the
  line (a swing or a screen) pays the catch contest x0.5: the defence comes up from in front, so he catches it
  and is tackled (T: with the downfield contest, swings were broken up 40% of the time with the back 5 m clear;
  drifting the swing on to the sideline made the throw longer and no better; a swing open from 0.6 s after the
  set took throws behind the line to 29% of attempts and yards an attempt to 6.4). Measured (`tune --qbrealism
  300`, average QB): throws behind the line 13.9% of attempts (was 7.1%; NFL est. 15-20%), caught 83% (NFL
  ~78.5%); league (400 games) 22.2 points, 7.19 yards a pass attempt, 68.1% completions (just over the 62-68
  range: more short throws).

## 14. Offense: the quarterback (AI)

R: docs/research/football-philosophy/12-deep-qb-reads.md (sections 2, 5, 6, 7.4, 8); numbers est.
there unless marked T. Code: `qbread.cpp` (the read engine) and `PassPlay::qb_ai` (passplay.cpp).
- **The split ratings** (QB realism step 3, 2026-11-22; R: 12 9; names as `docs/design/02-people.md`).
  Each one, until management supplies it, is his **decisions** (the mental ones) or his **accuracy**
  (the three accuracies), so at 75 everything plays as before (400 games: identical). Below, "r" is
  the rating named / 100.

  | Rating | What it drives here |
  |---|---|
  | **Pre-snap** | spotting a disguise (0.05 + 0.40 r ...), the side his read starts on, guessing press, the hot and Mike calls with the line (protection), checking a run away from an overload |
  | **Play recognition** | seeing the rotation after the snap (0.15 + 0.35 (1 - r) s; never, 0.10 (1 - r)), the switch to the new read, man or zone (decided at 0.5 + 0.3 (1 - r) s, wrong 0.20 - 0.15 r) |
  | **Progressions** | how late he sees the field (2 + 8 (1 - r) ticks), time per read (0.55 - 0.25 r s), the switch to the next read (0.30 - 0.15 r s), how many reads he gets to (2 + 2 r, rounded) |
  | **Anticipation** | throwing before the break: up to 0.30 r s early |
  | **Decisions** | no longer read on the field (#89 one owner, Rob 2026-12-02): management's mean of the four mental ratings, the stand-in for any of them not supplied. Its jobs, each to one owner: |
  | ... to **progressions** | misjudging a window (the judging error, 0.7 + 1.6 x (0.75 - r) m; the classic QB's spread) |
  | ... to **coverage recognition** | missing the help (the blind step, kBlindRate x (1 - r)^2), the read option's give or keep |
  | ... to **pre-snap** | 3rd-down sticks, the early hot and the pre-snap hot throw (bar 0.9 - 0.4 r m, chance 0.3 + 0.4 r) |
  | ... to **anticipation** | looking off the safety on his drop (20% + 60% x r) |
  | ... to **pocket presence** | the pressure throw's bar (good QBs don't force it), the throwaway (classic and read engine) |
  | **Short / medium / deep accuracy** | placement error and placing it away from the defender, by where the throw is aimed: short under 9 m (10 yd) past the line, medium 9-18 m, deep from 18 m (20 yd), blended over 2 m either side of each boundary (from 7 to 11 m and from 16 to 20 m) |

  Measured (one owner, 2026-12-02; `tune --paired 400 --pairedmin 60000`, 75 -> 95, points a game, each mental rating
  moving decisions a quarter as management does): coverage recognition +1.5, progressions +0.9, anticipation +0.6,
  pre-snap +0.3 (unclear), all four +2.2 (+3.1 when decisions held them all); pocket presence +0.4. 400 AI games:
  22.1 points (22.9 before), the rest of the card as before.
  Part 2 (release speed, throw under pressure, throw on the run, break sack, play fake) comes later
  the same way; until then pocket presence and accuracy stand in as before.
  - Measured (the #34 grid's probe, one rating at 60 / 99, the rest 75, 2,000 fast-mode games a cell,
    points a game against even teams; standard error about 0.3): judgement -2.49 / +2.18, short
    accuracy -1.58 / +0.24, medium -0.28 / +0.34, deep -1.50 / +1.53; pre-snap, recognition,
    progressions and anticipation all within the noise of 0 (also in the full engine at 40 / 99,
    800 games). Each does change plays (20 against 99: 30-262 plays in 520 come out differently), but
    with half the throws going to the first read at about 2 s, reading faster or further barely pays
    yet. The whole QB: -6.63 / +5.24.
- **The first read, covered reads and his star** (QB realism follow-up, Rob 2026-11-22, Q2-Q3; `qbread.cpp`):
  - **The primary taken away:** on his first read, when it's a timing read (a straight progression, a
    one-on-one, or a key read whose key didn't fire, so he's on the clock), he needs the man 0.6 m more open,
    as the defence disguises who takes the primary away. A key that fired is thrown as before (T: the bar
    on key reads killed Smash's corner against Cover 2).
  - **Seeing it covered:** on a timing read, once its time has come and his man is within 0.8 m, he moves on
    after 0.1 + 0.8 x (1 - progressions) s instead of waiting for the route to close.
  - **His star:** an outside receiver (A or Y) better than every other receiver on a route by 0.10 of quality
    gets a look on the first read wherever the concept starts: if his window passes (without the first-read
    bar), the ball goes to him.
  - Measured (`tune --qbstats 300`): first-read throws 54 -> 49%, second 17 -> 19%, third 7 -> 9%; time to throw
    2.2 s (unchanged: the pocket collapses before a later read pays - a 1.2 m bar gave 2.31 s with sacks at 8.6%
    and throwaways 6.6%). A 99 WR1 draws 29% of targets (was 20%; real WR1s 23-30%); the grid at 99 (full engine,
    3,000 games): QB +4.04, WR1 +1.49, WR2 +1.82, TE +1.31, back +1.38. Progressions are still worth about 0
    (40 / 99: within the noise). Applying the two rules to fired key reads too made a slow processor cost a
    point a game, but it broke the key reads; making the defence really take the primary away is coverage
    work (a faster read by the defender nearest the primary did nothing: T, 3-5 ticks).
- **The QB's tendencies** (#74, approved 2026-11-22; tendencies step 2). What he chooses, never how well.
  They come in on 1-20 (10 = neither end) and the sim reads them on 0-100: `tendency_100` maps 1 -> 0,
  10 -> 50, 20 -> 100, straight lines between. At 10 the throws-deep and aggression rules play as before; scramble and throw away were raised to the NFL average at 10 (below).
  The **lean** of a tendency t (0-100) is x(0.2 + 1.6 t/100): x0.2 at 1, x1 at 10, x1.8 at 20.
  - **Aggression** (as before, section 23): the window he'll throw into, 0.2 m tighter at 20, 0.2 m wider
    at 1.
  - **Throws deep:** the checkdown waits 1.5 + 1.6 x (t/100 - 0.5) s after the set (0.7 s at 1, 2.3 at
    20), and the deep (20+ yd) window bar is 1.6 - 1.4 x (t/100 - 0.5) m (2.3 at 1, 0.9 at 20) (Rob 2026-12-02, #14 B4:
    his style has to repeat season to season - 0.8 and 0.6 before; `tune --stability`: his deep-throw rate's r 0.30 ->
    0.61, 3rd-down throws short of the sticks 0.43 -> 0.62). His deep
    accuracy and arm decide whether it works.
  - **Scramble:** the scramble lean scales the per-check chance; above and below 10 the early look (once his
    first read is gone) scales again with the tendency, x(t/100). The full rule is under "The pocket" below.
    Speed (a QB speed rating isn't built: 70 for all) and pocket presence decide whether it works.
  - **Throw away:** the lean scales every throwaway chance (under "The pocket" below).
  - **At 10 (Rob 2026-11-22):** a tendency-10 QB scrambles and throws it away at about the NFL average:
    scrambles 4.5% of dropbacks (NFL 4.5-6), throwaways 4.6% (NFL 3-5); see "The pocket" below.
  - Measured (`tune --qbstats 400 --probe ID --te T`, the home QB's tendency at 1 / 20, the rest 10;
    the value is the grid probe, 2,000 fast-mode games, points a game, give or take about 0.3):

    | Tendency at 1 / 20 | What moves | Value |
    |---|---|---|
    | Throws deep | depth of target 7.1 / 9.0 yd; 63.7 / 61.8% complete; interceptions 2.0 / 2.5% of attempts; 7.10 / 7.45 yards an attempt | -0.68 / -0.04 |
    | Scramble | scrambles 0.3 / 7.2% of dropbacks; sacks 6.2 / 8.1% (more scrambles run down behind the line) | +0.13 / -0.32 |
    | Throw away | throwaways 1.7 / 6.4%; sacks 8.2 / 7.4%; 65.2 / 61.8% complete | +0.64 / -0.33 |
    | Aggression | depth 7.7 / 8.2 yd; throwaways 5.5 / 4.1%; interceptions 2.3 / 2.6% | -0.57 / +0.10 |

- **The gun snap** (T, est.): the ball takes 0.30 s to reach him. Until then he stands and can't
  throw (a button held then is the hike). Time to throw counts from the snap. (Runs and the classic
  QB don't wait yet.)
- **Drop** (R: 12 4.1-4.2; depths T): by concept - **quick** (slant-flat) to 6 yd, set at 0.8 s;
  **rhythm** (smash, curl-flat, mesh, Dagger) to 7 yd, 1.2 s; **deep** (four verticals) to 8.5 yd,
  1.6 s (Dagger was deep until Rob 2026-12-04, #167: the research's Dagger is a 5-step under centre, about 3 steps
  from the gun - the rhythm drop from either; deep from the gun is a 5-step, set 9.8 yd back) (the research's 7.5 / 9 yd took pressure down to 23%). He reads from the set; in 7-on-7
  at 0.9 s. (Pass timing step 4, 2026-11-23: the sets moved toward the coaching timings - release
  1.2-1.6 / 1.8-2.5 / 2.6-3.0 s, `reports/NFL pass play timing.md`; they were 0.65 / 0.95 / 1.35. T: deep
  sets of 1.9 s (2.25 under centre) took the average throw to 9.6 yd past the line, NFL 7.5-8.)
  - **Stopping on the spot** (2026-11-28, from the QB's drawn drop): the AI QB runs his drop at
    full speed until his legs must brake to stop on the spot (90% of his drive force: from 4.5 m/s
    about 1.7 m out), then eases in, as a real drop plants at its depth (within 2 cm in the test).
    Only the first arrival; his later moves in the pocket (slides, hitches, the roll) steer as
    before. Before, he slowed only in the last metre and ran past his depth (0.47 m on rhythm drops,
    1.22 m on deep ones, still moving 3-4 m/s) and came back up. The spot he stops on is where that
    overrun used to take him (`drop_carry`: quick +0, rhythm +0.5, deep +1.3 yd - sets at 6 /
    7.5 / 9.8 yd; the deepest pocket target goes 9 -> 10 yd), so the rush meets the pocket it was
    tuned on. T (1000 games, before -> after): points 22.6 -> 22.5, pass att 36.0 -> 36.0, sacks
    2.14 -> 2.04 a team-game (5.7% of dropbacks, was 6.0), scrambles 4.0 -> 4.1%, pressure 25.2 ->
    21.4% (he no longer walks back up toward the rushers). Stopping at the bare 6 / 7 / 8.5 yd
    took sacks to 1.93 and scrambles to 2.7%. Tried and dropped: planting at the deep spot and then
    hitching up to the bare depth before his first read (the old overrun's walk back up) - the even and
    wide 9 sack rates came out the same (5720 dropbacks each: 3.4% / 6.35% against braking only's 3.5% /
    6.6%), but the average QB's throws dropped (completion 65.6 -> 62.0%, throwaways 4.1 -> 5.9% in the QB
    realism test). With the braking the wide 9 sacks x1.87 the even front's rate (x1.58 before: the even
    front's sacks fell 3.8 -> 3.5%, the wide 9's 6.0 -> 6.6%).
  - **The hitch** (pass timing step 4): on a rhythm or deep drop behind a line his first read
    starts 0.25 s after the set (`kHitch`): the ball comes out off the hitch, not as the back foot
    lands. The set itself (and what counts from it: checkdown, throwaway) is unchanged. On rhythm and deep drops each move to the next read is a **hitch**: a yard up. Behind
  a line he slides away from rushers within 4 m (after 0.6 s), up to 1.5 m, staying within 3 m of
  the middle and 4-9 yd deep. The classic QB keeps a 7-yd drop and the concept's "reads from".
- **Under centre** (QB realism step 2, 2026-11-21; R: 12 4.1, times est.): a pass can be taken
  from the centre's hands instead of the gun. He lines up 1.4 yd deep, has the ball 0.10 s after
  the snap and drops to the same depths as from the gun, set later: the quick drop is a 3-step
  (1.0 s), rhythm a 5-step (1.5 s), deep a 7-step (1.95 s; were 0.85 / 1.30 / 1.70 until pass timing
  step 4). With a play fake the drop after the
  fake is 0.15 s shorter (he turns his back to the line for the fake): PA from under centre sets
  at 0.55 + 1.35 = 1.90 s (gun 1.75; 1.70 / 1.50 before pass timing step 4). The back lines up where he does in the gun (not behind him at
  7 yd yet). The bubble and the RB screen (their own set times) and designed runs stay in the gun.
  - **The launch point:** on an under-centre drop the rushers and the line play to his set spot
    (straight back at the drop's depth) until he gets there, not to where he is (T: aimed at him
    while he was 1-5 yd deep, the ends turned inside at once and 22-31% of the non-play-action
    drops were sacks, against 7% from the gun; with the launch point 6.4% against 7.0%).
  - **The call** (game.cpp; `Rules::under_center_rate`): share of passes by personnel 10 / 11 / 12 /
    21 / 13 / 22: 2 / 12 / 40 / 50 / 55 / 65%; play-action x3 (at most 85%); 3rd or 4th and 4+
    x0.25; 2 or fewer to go x1.5; the last two minutes of a half x0.15. Never with a flexed tight
    end. Est. from the NFL's ~20% of dropbacks from under centre, most of them play-action.
  - Measured (T; `tune --qbstats 400`): under centre on 17.5% of dropbacks, on 48% of play-action;
    time to throw 2.40 s from under centre, 2.23 s from the gun; sacks 6.4% / 7.0% of dropbacks.
- **Anticipation** (R: 12 4.3): he can throw a receiver who'll be out of his break within
  0.30 x decisions s, judging the window at the break point: defenders carried along their run
  (at most 0.4 s), minus 1.8 m per second until the ball gets there.

### Before the snap: the shell, the side, the first read

- **The shell** (12 2.2), from where the back seven stand at the snap: nobody 10.5 yd or deeper =
  **zero**; two deep, one 4+ yd left of the middle and one 4+ yd right = **two-high**; otherwise
  **one-high**. Honest looks always read right (Cover 2, Tampa 2, quarters, palms, 2-Man two-high;
  Cover 1, Cover 3, 3 Match, fire zone one-high; Cover 0 zero).
- **Disguise** (12 2.3): a single-high call shown two-high (section 3, 30% of single-high calls) -
  or a two-high call shown single-high (15%) - fools him unless he spots it, chance 0.05 + 0.40 x r
  (disguise quality fixed at average until the coordinator has a dial): 0.17 at 30, 0.37 at 80, 0.45
  at 99.
- **The press alert** (Rob 2026-11-20): his pre-snap man / zone guess (which branch the first read
  takes) is man against no safety deep, and sometimes against one deep with both #1s pressed (a
  defender within 2 yd of each at the snap): on 0.35 + 0.45 x decisions of those looks (T: 35% at 0,
  82% at 100), so it isn't a sure thing either way - Cover 3's press-bail fools him only when he
  bites. He re-reads man or zone after the snap as before.
- **The side** (12 2.6): symmetric concepts start on the side that scores higher:
  - -1 per underneath defender (under 10 yd deep) more than 4 yd to that side;
  - one-high: +0.8 if the post safety is shaded 2+ yd the other way; +0.4 if the rotated-down
    safety (7-10.5 yd deep) is on the other side;
  - +0.6 x the concept's preference: Smash - two-high, the narrower half safety; one-high, a
    corner off more than 6 yd. Curl-flat - two-high, -1 against a hard-flat corner (5.5 yd or
    shallower). Four verticals - one-high, away from the post's shade; two-high, the wider half
    safety;
  - plus noise, normal with spread 0.2 + 0.6 x (1 - r). Ties go left.
  - Dagger is designed to the left, Mesh to the right (the corner side). No flips yet.
- **The first read** is the first step's primary receiver (below). The play art shows it: the debug
  view's "Read:" line and the pre-snap HUD in Unreal (concept, side, read, first read, the shell he
  sees).
- **3rd and 4th down** with 3+ to go: with chance 0.35 + 0.45 x r he looks past short routes early
  (below).

### After the snap: keys, steps, the window

- **He sees defenders a moment late:** 2 + 8 x (1 - r) ticks (12 5.1).
- **Man or zone** (12 3.2): at 0.5 + 0.3 x (1 - r) s he decides (Cover 1, 2-Man, Cover 0 are man),
  wrong with chance 0.20 - 0.15 x r. Until then he guesses man only against a zero shell. Mesh
  reads different steps against each.
- **Re-identifying a disguise** (12 2.8): once a pre-snap deep defender has moved 3 yd, he sees
  the real shell 0.15 + 0.35 x (1 - r) s later (never, with chance 0.10 x (1 - r)). Still in his
  drop: he re-picks the side and loses 0.1 s. Mid-read: the current step restarts after a switch.
- **Keys** (12 5.2), by where defenders stand (he can't see jobs), skipping anyone rushing (past
  the line): **flat** = the underneath defender nearest (4, 15 yd to the step's side); **curl**
  nearest (9, 13); **hook** nearest (8, 5); **Mike** nearest (8, 0) - nobody within 10 yd of the
  spot means the key is gone; **post** = the deepest within 8 yd of the middle and 12+ deep;
  **half safety** = the deepest on that side, 10+ deep; **#1's man** = the defender nearest #1 at
  the snap.
- **Steps** run in order. Each has the earliest time each of its receivers can be thrown, a commit
  time (no answer from the key by then: the step's default, if it has one) and a close time. A step
  lasts at least 0.55 - 0.25 x r s; moving to the next costs 0.30 - 0.15 x r s. He uses at most
  2 + round(2 x r) steps (4 at 75+), then only his checkdown. A step with no answer and no default
  after its commit time passes at once.
- **Step types** (12 5.3-5.8):
  - **High-low** (one key, a high route and a low route): depth = (key's depth - low catch depth)
    / (high - low). **Sinks** (depth 0.55+, or dropping faster than 1.5 m/s, or within 3 yd of the
    high route's catch): throw low. **Squats** (depth 0.30 or less, not dropping faster than
    0.5 m/s, within 4 yd of the low route): throw high. On the curl key, **widening** with the flat
    (moving out faster than 1 m/s, or 2+ yd outside the curl) also means the curl. Key gone: high.
  - **Out-in** (one key, an outside and an inside route): unless the key **widens** (past 55% of
    the way from the inside route's catch to the outside one's, or moving out faster than 1 m/s),
    the outside route; if he widens, the inside one. Against man: the better window.
  - **Vertical** (two seams): against man or zero, the better window. One-high: if the post leans
    2+ yd or moves 1+ m/s, the seam away from him; if he's held in the middle, a seam nobody
    underneath is carrying (within 3 yd across, not 2+ yd under him). Two-high: a seam on the side
    of a wide half safety (9+ yd from the middle) with nobody within 3 yd over the top and nobody
    within 2 yd of him (the Tampa Mike carrying it).
  - **Seam** (one vertical, from 10 yd): two-high, nobody under him (the hook within 3 yd) or over
    the top (within 4 yd, or anyone within 2); one-high, the post shaded 3+ yd the other way or
    moving away 1+ m/s; man / zero, yes.
  - **Lane dig** (Dagger): the hook carried the seam (11+ yd deep, or within 3 yd of the seam past
    10), or nobody is in the lane where the dig will be caught (a second's run across): no
    defender 10+ deep within 3 yd of that spot, or within 5 and not 2+ yd over the top of it.
  - **Go routes:** man / zero, the better window; one-high, the go whose corner is trailing (1+ yd
    under him); two-high, the hole shot only if that half safety is inside the hash (3.1 yd of the
    middle).
  - **Iso:** the better window of two. **Progression:** one receiver.
- **The concepts' steps** (slots: #1 / #2 on the read's side, #2 / #1 away, the back; times in
  s from the snap):

  | Concept | Steps | Checkdown |
  |---|---|---|
  | Four verticals | vertical on the post / halves: the two seams (1.7-2.3); go routes (2.2, commit 2.3, close 2.7) | RB from 2.5 |
  | Slant-flat | out-in on the flat key: #2 flat / #1 slant (0.95-1.7); the same away (1.6-2.0) (Rob 2026-12-04, #172: held longer for the 4.5-yd slant stem; was 0.95-1.45, 1.4-1.8, the RB from 1.6. Opening the slant later measured worse: the zone closes under it. Measured at batch end) | RB from 1.8 |
  | Smash | high-low on the flat key: #2 corner (from 1.75) / #1 hitch (from 1.05), hitch by default at 1.5, close 2.4; the other hitch (1.6-2.0) | RB from 2.0 |
  | Dagger | high-low on the hook: A deep dig (from 1.9) / X drag (from 1.7), the drag by default at 2.4, close 2.6; seam: the slot's seam (2.0-2.8), the clear-out thrown only when the seam read finds the safety gone; Y curl (2.4-3.1) (Rob 2026-12-04, #167, from the Dagger research: the dig is primary, the drag under it off the hook, the seam a clear-out; Rob chose this over the literal order (lane dig, drag, curl, seam last), which measured 5.6 yd a dropback against this one's 6.9; was seam (1.6-2.0), lane dig (1.9-2.9), Y curl (2.4-3.1), the drag a checkdown. Measured at batch end) | RB from 2.7 (T: the research's 2.4; our dig breaks about 0.3 s later than its estimate) |
  | Curl-flat | high-low on the curl key: #1 curl (from 1.6) / #2 flat (from 1.0), flat by default at 2.2, close 2.5; the same away (default 2.4, close 2.7) | RB drag |
  | Mesh vs zone | high-low on the flat key: Y corner / RB flat (1.8-2.3); iso: the crossers (1.6-2.4); seam: A post (2.0-2.8) | RB from 2.2 |
  | Mesh vs man | iso: the crossers (1.4-1.9); progression: Y corner (1.9-2.4) | RB from 2.2 |
  | Y-option | progression: the Y's option (1.45-2.1); #1 away dig (2.0-2.7); #1 his side go (2.3-2.9) | RB, then #2 away drag, from 2.4 |
  | Stick-nod | seam: the Y's nod (2.0-2.7); #1 away post (2.3-3.0) | RB, then #1 his side hitch, from 2.6 |
  | PA cross | progression: the Y's cross (2.4-3.1; T: a 15-yard deep dig broke at 2.6 s and was thrown into the hook, 13% caught); #1 his side post (2.6-3.3); #2 away drag (2.8-3.4) | RB from 3.0 |

- **The window decides whether now** (12 7.4): a receiver out of his break is thrown to when his
  window (his separation where he'll be in 0.3 s, minus 1.8 m per second the ball is in the air at
  20 m/s) plus his judging error is at least the bar: **1.2 m** under 10 yd of air, **1.4 m** 10-19,
  **1.6 m** 20+, 0.3 m lower under pressure (heat past his bar, below; was a free rusher within 2 yd). The judging error is rolled per step:
  normal, spread 0.7 + 1.6 x (0.75 - r), at least 0.25 (0.32 m at 99, 0.7 at 75, 0.94 at 60; #34 fix
  pass, section 31 - it was 0.5 + 0.8 x (1 - r)), centred half a spread on the cautious side. A veto
  keeps the step alive until it closes.
- **Playing to his receivers** (#34 fix pass, section 31): a receiver's quality is the mean of his
  route running, release, speed, hands and ball skills. Picking the read's side, each side scores
  4 x (its better receiver's quality - 0.75) on top of the coverage reasons (a 99 receiver: +0.96,
  more than the concept's own side preference; step 2b, was 2.5). The window bar is 1.6 x (quality - 0.75) m lower
  for him (0.38 m at 99, 0.24 m higher at 60; step 2b, was 1.2): he trusts the star to win it covered. (A first version
  also scored the corner on that side; reading away from a good corner before the snap then cost
  nothing with even receivers and left the corner worth nothing, so the corner has to be beaten in the
  window instead.)
- **Not seeing the help** (#34 fix pass, section 31): each step is blind with chance 2 x (1 - r)^2
  (12.5% at 75, 32% at 60, none at 99). On a blind step, for each receiver he judges he misses the
  defender nearest that throwing lane (its last two thirds, within 5.5 yd; not the receiver's own
  nearest man) - the robber, the hook dropper, the safety driving on it: his windows are judged
  without that man and no air is put under the throw for him. Thrown that way, the man was reading
  his eyes: he breaks on the ball as it leaves the hand and runs at the lane. If he can reach the
  ball's lane (its last 80%, at 0.85 of his top speed, from 0.6 m away, with 0.15 s to spare) by the
  time it passes there, he gets a play on it there: intercepted with chance 0.2 x (0.5 +
  interceptions), knocked down 0.2 x (0.5 + pass breakups) (a quarter each at 75; #89 C); otherwise his chances at the
  ball and at the catch point are interceptions x4. In games about 5% of a 75 QB's throws are blind
  ones and 18% of those are picked.
- **The checkdown** (12 5.10) isn't eligible until 1.5 s after the set (#34 step 2b; it was 1.1, and the
  back drew 26% of targets, NFL ~19%) (the research's 0.9 + 0.4 x a throws-
  deep tendency of 0.5) and its own "from" time, unless his steps are done. Then he takes it if its
  window passes the bar.
- **3rd and 4th down** (12 8.2): if he's looking past short routes, for 0.6 s after the drop a catch
  more than a yard short of the line to gain gives way to the step's other route if that one gets
  there; otherwise the short one needs a 1 m bigger window.
- **Pressure** (his felt heat past 0.5 + 0.8 x (progressions - 0.75), below; was an unblocked rusher within 2 yd): the step's receiver if his window passes;
  otherwise his best window if over 0.9 + 0.6 x r m; otherwise, with a rusher within 1.6 + 1.2 x
  (pocket presence - 0.75) m (1.89 at 99, 1.42 at 60: the calm one gets rid of it sooner), the
  throwaway roll (below).
- **The pocket** (R: 12 7.1-7.3; `pocket.cpp`). **Pocket presence** is its own rating
  (`QbRatings::pocket`, #34 fix pass; management's `pocket_presence`, which fed decisions before). Rob's
  definition (#89): he feels the rush and picks the right move - step up, slide or leave - moving where his line
  can protect him and leaving by the right lane; a poor one bails backwards or runs into the crowd. Under 75
  (#89 B; nothing changes at 75 and up except feeling the rush sooner):
  - **Bailing:** once a rusher is within 4 m, his slide target is 4 x (0.75 - pocket presence) yd deeper
    (1.4 yd at 40) - backwards into the edge rush instead of within the pocket.
  - **The wrong way out:** when he escapes, with chance 1.2 x (0.75 - pocket presence) (0.42 at 40) he
    bails backwards and away (45 degrees back) instead of taking the first open lane.
  - **Misjudged lanes:** a scramble lane needs only x(1 - (0.75 - pocket presence)) of the room (0.65 at 40),
    so he takes off into the crowd.
  Ratings he doesn't have yet - throw on the run, break sack, speed, the scramble and throw-away
  tendencies - are decisions, accuracy or league average 0.5 as noted:
  - **Step up:** an end outside the tackle (2.8 m out) level with or behind him (within a yard) and
    no rusher within 3 yd in front: after 0.25 - 0.15 x pocket presence s he moves a yard and a half up
    (not past 5 yd from the line) at 60% speed, still reading. (Pass timing rework: it was 2 yd of room
    and 4 yd from the line - he climbed into the tackles.)
  - **The pocket's floor:** sliding away from a rusher or stepping up never takes him shallower than
    5 yd (was 4); his hitches on later reads not shallower than 6 yd (was 5.5).
  - **Escape:** after 0.6 s, an unblocked rusher within 2 + 2 x (pocket presence - 0.75) yd (#89 B: he feels
    it sooner: 2.5 yd at 99, 2 at 75, 1.3 at 40) closing faster than 2 m/s, and a lane -
    lateral away from him, then 45 degrees forward-away, forward, forward-toward, lateral toward - with
    no rusher within 3 yd in a 60-degree sector: he sprints out that way (staying 1.5 yd behind the
    line, inside 18 yd), still reading; his placement error is x(1.3 - 0.3 x accuracy).
  - **Scramble** (Rob 2026-11-22: at tendency 10 he scrambles at the NFL average): checked every 0.1 s
    after the set. **When:** his reads are done, he's escaped, or it's man with nobody underneath (1-10
    yd deep) within 7 yd of the middle - or, the "early look", from 0.6 s after the set (about when his
    first read is gone; by the clock, not his read steps, so fast mode plays it the same; from the set
    if he reads man). **The lane:** nobody within 2.5 yd of the point 5 yd ahead along his lane and
    nobody within 2 yd of the point 2.5 yd ahead (T: with only the far point, 2% of dropbacks were
    scrambles run down behind the line), and no rusher, blocked or not, within 3 yd of him. **The chance** per
    check: 0.2 x the scramble lean (section 14, "The QB's tendencies") x (0.5 + 0.25 speed), x the
    tendency (0-1, 0.5 at 10) on the early look, x1.6 against man (the backs are turned). Downhill - half a yard
    past the line he's a ball carrier. (Pass timing rework: the 0.2 was 0.6. Once the interior held, the
    lane 5 yd ahead was open far more often - the walked-back line had been closing it - and scrambles
    went 5.0% -> 9.9% of dropbacks; at 0.2 they're 4.5-4.9%, the league average again.)
  - **The slide:** an AI QB on a scramble, a yard past the line, gives himself up (down where he is, no
    hit) when a defender closes within 3 yd (T: without it a scramble made 13 yards, NFL 7-8). A human
    QB isn't made to slide. The "seeks contact" tendency will move this (tendencies step 4).
  - **Throwaway:** every 0.1 s (T: the research's per-tick roll threw away nearly every long hold within
    a few hundredths) with chance 1.3 x (0.06 + 0.15 x pocket presence) x the throw-away lean, when: a rusher
    is within 1.6 m and nobody is past the pressure bar; or his reads are done and it's 2 s since the
    set; or (Rob 2026-11-22) it's 1.2 s since the set and a free rusher is within 3.5 yd - the pocket
    closing with nothing there. To the sideline past the receiver nearest it, out of bounds and over
    everyone's head (1 m above the highest catch). Nobody within 10 yd of the spot, he's inside the tackle box and
    under pressure: intentional grounding, called (2026-12-09, #184 item 94: loss of down and 10 yd - "#184 group H" below).
  - **Slipping a sack:** a rusher who gets to arm's reach - one roll per rusher - misses him with
    chance 0.05 + 0.20 x 1.5 + 0.6 x (pocket presence - 0.75) + 0.8 x (**break sack** - 0.75; #89 T2-24, unsent
    75), at least 0.03 (0.35 at 75, 0.49 at pocket presence 99, 0.26 at 60; break sack 99 alone 0.54, 50 alone 0.15; measured, every play, Cover 0 / 1 / 2 / 3: sacks 7.0% of dropbacks at break sack 40, 3.9% at 99; #34 fix pass; 0.7 before the league-average scrambles, 1.3 after, 1.5 after QB realism Q2's
    later reads, re-centring sacks to
    2.63 a game); he's free of that rusher for 0.5 s and escapes.
  - **The strip-sack** (Rob 2026-11-22, evening the ends): a sack knocks the ball loose with chance 0.08 x (0.6 +
    0.8 x how long he held it, 2 s to 4 s after the snap: 4.8% on a quick sack, 11.2% after 4 s); the defence
    recovers half (forced by the sacker if he's a defender). League: lost fumbles 0.31 -> 0.40 a team a game,
    turnovers 1.12 (NFL 1.0-1.5).
- **Hot** (section 10): a free blitzer within 5 yd after 0.45 s - the best window over
  1.2 - 0.5 x r among the current step's receivers, his checkdowns and the count's hot receiver
  (out of the break or 2 yd downfield), with chance 0.15 + 0.25 x r per tick. (Pass timing step 4,
  2026-11-23: + the hot receiver, and 2 yd, not 3. With the longer drops blitzers made a third of all
  sacks at 1.9 s; against Cover 0 a blitzer's sack ended 19.7% of dropbacks, now 10.4%.)
- **Clock:** 0.35 s before the pass clock ends he throws to the best separation over 1 m, or
  throws it away. The pass clock is 4 s in 7-on-7 and 8 s behind a line.

- **How the pocket plays** (full games, `tune --qbstats 400`, 2026-11-22): of all dropbacks, sacks 7.7%
  (2.1% of them scrambles run down behind the line; NFL ~6.5-7), scrambles 4.5% (NFL 4.5-6) at 7.3
  yards each (NFL 7-8; 94% end in a slide), throwaways 4.6% (NFL 3-5): 16.9% together (NFL ~16%).
  League (400 games): 21.8 points (23.1 before), 2.69 sacks a team, 4.22 yards a carry (scrambles count
  as carries, as in the NFL), 7.13 yards a pass attempt, 65.2% completions. Time to throw is still 2.2 s
  (NFL 2.8).

### Throwing (both QBs)

- **Release:** the throw takes 15 - 16 x (release speed - 0.75) ticks, at least 6, from deciding to the ball coming
  out (#89 B: 0.25 s at 75 as before, 0.18 s at 99, 0.34 s at 40).
- **Scramble:** a QB who carries the ball more than half a yard past the line of scrimmage
  without throwing becomes a ball carrier: the blocks let go, every defender sees it at once,
  and it's logged and counted as a QB run (carrying ratings for now: elusiveness 60, break
  tackle 50, ball security 65). The AI QB scrambles by the pocket rules above.
- **Human QB:** a receiver button counts only when newly pressed; one still held from snapping
  the ball (A) on the play's first tick is ignored, so the hike never throws.
- **Your drop** (Rob 2026-12-03; `PassPlay::human_drop`): when you play the QB he takes the play's drop on his own
  after the snap, as the AI QB does: he rides a play-action fake with the back, rolls out on a bootleg (6 yd deep,
  to the boot side), or drops straight back to the play's set depth (drop depth + carry: 6 / 7.5 / 9.8 yd for quick /
  rhythm / deep) and stands there. He makes no pocket moves of his own. Push the stick past 0.35 at any point and
  he's yours for the rest of the play (sliding, climbing, scrambling); throwing never takes him over. Before this
  he stood at the snap spot unless you pulled him back. Measured: the test only (he sets within 10% of the depth;
  a push at 0.5 s takes him over).
- **Throw types:**
  - **Bullet** by default; a defender in the lane (35-85% of the way, within 1.5 m) makes it a
    touch throw.
  - **Human:** tap = bullet, hold LT = touch, hold RT = lob.
- **Lead:** he aims where the receiver's route takes him at the ball's arrival time.
- **Ball placement** (#34 fix pass, section 31): he puts it on the receiver's far side from the
  nearest defender at the catch (that man's spot halfway through the flight, if within 2.5 m), by up
  to 0.6 x 2 x (accuracy - 0.5) m (0.3 m at 75, 0.6 at 99), less the farther the man is.
- **Placement error:** the aim is off by a random amount with spread
  sigma = 0.37 x [e^(-4.5 x (accuracy - 0.75)) x (0.4 + distance / 30) + e^(-k x (accuracy - 0.75)) x 6 x
  ((distance - 20) / 30)^2] m, k = 0.4 below 75 and 3.0 above (QB realism Q4, Rob 2026-11-22: the deep term had
  the same steep curve and weight 12; a poor QB's deep balls were caught 10%, the league's 29%) -
  the last term only beyond 20 m (Rob 2026-11-18; T): deep balls are hard to place. Accuracy's share
  is 0.37 at 75 as before, 0.12 at 99, 0.73 at 60 (#34 fix pass; it was 0.12 + (1 - accuracy): 0.13
  to 0.52). Deep balls (20+ yd past the line, `tune --qbrealism 300`, after the read changes below): caught 37%
  for an average QB (NFL 39.6%,
  PFF 2025), 23% for a poor one (60 in everything; real ~25-30% - even a flat curve below 75 gives 23%: his reads
  and pocket cost the rest), 50% for an elite one (90; the best real deep passers ~47-49%).
  - **Throw type:** x1.1 for a touch throw, x1.2 for a lob.
  - **Heat** (Rob 2026-12-04; replaces x(1.6 - 1.2 x (throw under pressure - 0.75)) with a free rusher within
    2.5 m): x(1 + felt heat x 0.6 x (1 - 2 x (throw under pressure - 0.75))), at least x(1 + 0.12 x felt). See
    **Heat** below. (The history that follows is the old on/off rule's.)
    Its effect is small: pressured throws complete 62% at 30 and 65% at 99 (same plays). A wider spread on the
    placement (2.0 instead of 1.2) moved that only to 2.7 points, so the scatter seldom decides a pressured
    catch; a bigger effect would need pressure to change the throw itself (hit as he throws, a short-armed ball).
  - **The moving throw** (#89 E): a throw with his feet moving - over 0.5 m/s as the ball comes out, so a
    drift counts. How much grows with his speed: m = (speed - 0.5) / 4.5, up to 1 at 5 m/s. Placement
    x(1 + m x (0.25 - 1.0 x (throw on the run - 0.75))) - at full speed x1.25 at 75, x1.01 at 99, x1.6 at
    40; velocity x(1 - m x (0.08 - 0.2 x (throw on the run - 0.75))) - 8% slower at 75, 3% at 99, 15% at
    40. It replaces the escape-only x(1.3 - 0.3 x accuracy). Until sent, throw on the run plays as his
    accuracy. The same rule applies to a human QB in Unreal. Today 42% of throws come out on the move
    (8% at 0.5-1 m/s, 17% at 1-2, 6% at 2-3, 10% at 3-5: quick throws off the drop and escapes). A 99
    completes 74.9% of his moving throws, a 40 72.5% (every play, Cover 1/2/3, fire zone): as with throw
    under pressure, placement seldom decides the catch. Since the QB brakes into his drop spot (12,
    "Stopping on the spot") fewer throws come out of a drop still moving fast: 74.7% / 74.0% (about +1
    point in a sample four times the size, +1.7 before). Where it does show: thrown above 2 m/s, a 40
    puts the ball 0.43 m off the spot he meant on average, a 99 0.31 m (the test checks this).
  - **Shape:** the across-the-line error is 0.7 x the downfield error.
- **Arm:** ball speed 16 + 10 x arm m/s.

### The classic QB (`PassSetup::classic_qb`, tuner `--classic`)

The QB before the read engine, kept for A/B tuning. T throughout.
- **Opening side:** when his drop ends he starts on his second read if it looks clearly more
  open (by more than 1 m, judged with 1.4 x his judging error) than his first, and in any case
  about a quarter of the time.
- **Throw rule:** he reads the concept's fixed read order (section 13), (0.55 - 0.25 x r) s per
  read behind a line ((0.45 - 0.25 x r) in 7-on-7), and throws to the current read once he's out
  of his break and his window plus his judging error is at least the bar:
  - behind a line 2.8 m - 0.9 per second since the read started, between 0.9 and 2.8;
  - in 7-on-7 2.2 m - 0.25 per s after 0.9 s, between 1.2 and 2.2;
  - both lower by 0.6 x (1 - r).
  - **The sticks:** on 3rd and 4th down with 3 or more to go, a read whose catch point would be
    more than a yard short of the line to gain needs a window 1 m bigger until 1.2 s into his
    reads.
- **Pressure, hot, clock:** as above, but the hot throw can go to anyone.

### How it plays (11-on-11 tuner, 400 reps x concept x coverage; docs/tuning-eleven.txt)

| | Read engine (A2 + A5) | Classic |
|---|---|---|
| Completion / yards per attempt (all calls) | 64% / 7.5 | 62% / 7.8 |
| On the NFL coverage mix | 65% / 7.2, sacks 6.0% | 64% / 7.5, sacks 4.7% |
| Sacks / pressure (all calls) | 8.1% / 33% | 6.1% / 29% |
| Time to throw | 2.04 s | 2.19 s |
| Dagger: completion, air yards per catch | 59%, 8.8 | 58%, 7.4 |
| Mesh: completion, air yards per catch | 64%, 3.4 | 78%, 3.9 |

- Full games (200 AI-vs-AI, docs/tuning-game.txt): 18.9 points per team (22.4 with the classic QB
  and zone runs only), 6.7 yards per attempt, 3.0 sacks, 3rd down 41%.
- Disguise: fooled on 8% of snaps; no time-to-throw cost yet (the research expects +0.1-0.2 s).
- **Time to throw by concept** (11-on-11 tuner, against the research's window for the drop): four
  verticals 2.70 s and Dagger 2.64 (deep, 2.5-3.2); Mesh 2.11, curl-flat 2.00, Smash 1.95 (rhythm,
  2.0-2.7); slant-flat 1.31 (quick, 1.4-2.0; was 0.95 - the later quick set, the 3-yd slant stem and
  the slant read opening at 0.95 s; slants are caught at about 7 yd, the research's 5-8, so we stopped
  short of the window). Overall 2.10 s against the NFL's 2.81: with every concept in its window
  this book would still average about 2.4 - the rest is play-action, longer concepts (deep crossers,
  floods) and long holds, which the book doesn't have yet.
- Known gaps: Mesh's air yards still trail;
  Smash against Cover 2 and curls against Cover 3 are still below the research's cells.

### Heat: pressure from proximity (Rob 2026-12-04)

`PassPlay::heat`, `felt_heat`, `heat_panic`. Pressure comes from how close rushers are to the QB, not how far a
blocker is pushed: a guard driven straight back into the QB crowds him; one pushed 4 yd wide doesn't. It replaces
the old on/off rule (a free rusher within 2.5 m for accuracy, 2 yd for the read engine), which ignored every
rusher still engaged with a blocker.
- **The field:** each rusher on his feet gives heat from 0 at 3 yd to 1 at 1 yd (straight line between), x0.5
  while a blocker has him, x0.5 again when he's level with or behind the QB rather than in front. Combined as
  1 - (1 - h1)(1 - h2)..., so two close men are worse than one, never above 1.
- **Felt heat** = heat x (1 - 0.5 x (pocket presence - 0.75) / 0.2): x0.5 at 95, x1.5 at 55 (within 0.25-1.75).
  Pocket presence also moves him away from it (the pocket moves above), so it cuts felt heat by more than half.
- **What it costs** (all at the release): placement spread x(1 + felt x 0.6 x (1 - 2 x (throw under pressure -
  0.75))); velocity x(1 - felt x 0.12 x (1.5 - arm)) - no clean step, a big arm still flicks it; the read engine's
  pressure (the panic throw, the lowered window bar) comes on at felt heat 0.5 + 0.8 x (progressions - 0.75).
- **Tuning** (all to be tuned): 3 yd / 1 yd, engaged x0.5, beside or behind x0.5, pocket presence x0.5 at 95,
  placement 0.6, velocity 0.12, panic 0.5 + 0.8.
- **Measured** (test, 11 personnel, Cover 1 and 3, every play): the heat at the throw is 0.15 behind a line at 40,
  0.05 behind one at 95; placement miss 0.59 m against 0.42 m. Behind the line at 40, pocket presence 95 feels
  0.05 against 0.15 at 75. League (400 games): 64.6% complete (64.0 before), 6.91 yards an attempt (7.11), sacks
  2.05 (2.09) - the average game barely moves; the spread between lines is the change.

### #184 group H: the quarterback (capsules build, 2026-12-09)

Every number marked for the final tuning (measured at batch end); ratings at 99 / 75 / 50 / 30 run straight between.

- **The breaking point is pocket presence's** (item 77): felt heat x0.6 / 1.0 / 1.6 / 2.1, continuous, with a swing
  of about +-0.15 a play; the breaking point no longer reads progressions.
- **Feeling the rush** (item 78): the 2 + 2 x (pocket presence - 0.75) yd stays, +-0.5 yd a rusher; a rusher he
  doesn't feel at all 8 / 15 / 25 / 40% (twice for one behind him or on his blind side - the side away from his
  throwing hand, item 108: right-handed until management sends it); a rusher he didn't feel slips x0.6.
- **No flat tops** (item 79): escaping the wrong way 8 / 15 / 30 / 50%; bailing deeper 0.3 / 0.6 / 1.0 / 1.6 yd; the
  scramble lane misjudged +-10 / 20 / 35 / 50% of the room either way (once a play).
- **Under fire** (item 82): he throws to a man with 1.6 / 1.35 / 1.0 / 0.75 m of window, +-0.3 m each time.
- **Reads** (items 84-87): the window miss centred on the true window (the spread as before); trigger's reaction lag
  in place of the eye lag; time on a read 0.30 / 0.40 / 0.55 / 0.70 s, switching 0.15 / 0.22 / 0.32 / 0.42 s; he
  reaches his last drawn read 90 / 75 / 50 / 30% of plays, else he stops at an earlier one (then the checkdown).
- **Intentional grounding** (items 94, 95): called on a throw-away under pressure (at his breaking point) with no
  eligible receiver within 10 yd of where it lands, inside the tackle box (outside it, the throw-away reaches the
  line: legal); loss of down and 10 yd from the previous spot (half the distance near the goal), at the spot if
  further back; from his own end zone a safety. (It was logged only.)
- **The radar scale** (item 96): top ball speed 62 / 56 / 50 / 45 mph at 99 / 75 / 50 / 30 (0.25 mph a point; was 16
  + 10 x arm m/s, 58 mph at 99). **A bullet by distance** (item 99): about 80% of his top at 5 yd, full by 20 yd.
- **Placement** (items 104-109): leading it away from the defender 0.6 / 0.45 / 0.25 / 0.1 m; a tight window's
  placement is accuracy alone; on the run the miss x1.08 / 1.2 / 1.4 / 1.6 at full speed, x0.7 moving toward the
  target, 1.0 across, 1.4 away, x1.2 more moving toward his off-hand side; heat x1.2 / 1.45 / 1.75 / 2.0 at full
  felt heat by throw under pressure.
- **Hit as he throws** (item 110): a free rusher reaching arm's length in the windup's last 40% (the arm coming
  forward) hits the throw: the miss x2.0 / 2.4 / 2.8 / 3.2, ball speed -20 / 27 / 33 / 38% by throw under pressure;
  before that it stays a sack.
- **The sell** (item 111): +0.12 / 0 / -0.10 / -0.18 s by play fake, +-0.05 s a play; the rush's half stays.
- **The rated slide** (item 80): the smallest move that works, right 90 / 80 / 65 / 50% by pocket presence (a roll
  every 0.3 s); wrong is too small (he holds 0.3 s, or steps up late) or too big (he bails early, back and away, or
  escapes when a step up would do), or with the front not clear he climbs into the interior rush.
- **Eyes downfield while moving** (item 81): each slide, step up or escape, his eyes drop 10 / 25 / 45 / 65%: his read is
  lost for 0.3-0.6 s, then he restarts it.
- **Locks on** (item 88): on his first read 5 / 12 / 25 / 40% he stays 0.3-0.6 s past its time; the defence's
  eye-follow x1.5 while he stares; then he forces it (half the time, a man there) or moves on late.
- **Leaves a read early** (item 89): on a timing read 5 / 10 / 20 / 30% he moves on 0.1 s before it opens; the next
  read starts late by the switch time.
- **Pressure mode** (items 90-93, one branch for both QBs): in at his breaking point; out once the felt heat stays
  under 0.35 for 0.3 s (in the pocket he restarts his read; out of it, never back to the drawn reads). Ordered looks:
  the current read (bar 0.3 m easier), the hot, the checkdowns, then his side nearest first, then the other; each look
  costs the switch time and carries the window miss. No throw by the end of the looks, or a free rusher within
  1.6 + 1.2 x (pocket presence - 0.75) m: one pick - extend (if the lane looks open, by speed and the scramble lean),
  throw it away (low if it would be grounding, by the throw-away lean) or eat it - right 90 / 80 / 65 / 50% by pocket
  presence. (The old "anyone clearly open, else away" branches, the classic QB's included, are gone.)
- **Air drag** (item 97): a pass carries linear drag 0.03/s; max-effort range 80 / 66 / 53 / 43 yd at arm 99 / 75 /
  50 / 30. Kicks fly without it.
- **Knowing his arm** (item 100): a read past his game range (70 / 56 / 43 / 33 yd) is passed over; misjudged 5 / 10 /
  20 / 30% of plays by progressions, x(0.6 + 0.8 x throws deep).
- **The miss in 3D** (item 103): random every way, long-short / wide / high-low shares bullet 0.6 / 0.7 / 1.0, touch
  0.9 / 0.7 / 0.7, lob 1.0 / 0.7 / 0.4; the receiver meets it at the height it was thrown to (within his reach).
- **The pump** (items 112, 113): only at a zone sitter, with a receiver deeper than the target to go to, under his
  breaking point and no free rusher within 3 yd; x(0.5 + progressions) of the old rate (to be scaled to 3-5% of
  dropbacks). Its victims: every zone defender whose landmark is within 12 yd of the target, and the deep safety; man
  defenders don't move.
- Not built: **98** (the ball picked from the moment needs the routes' allowed-ball field, which the concepts don't
  carry yet); **101, 102** wait for the final tuning.

## 15. The catch

`PassPlay::resolve_ball`. T throughout.
- **Who gets a chance:** everyone within reach (1.15 m) of the ball, between 0.2 and 2.6 m
  high, nearest first, once each. Only the five eligible receivers can catch for the offense. On a
  throwaway nobody does (it's thrown high and out of bounds).
- **In bounds** (2026-12-04): a receiver past the sideline, or a ball coming down more than half a yard past it, can't
  be caught with his feet in: incomplete, no drop and no tipped interception (a pass interference still stands). It
  showed once the sideline pin (section 7) played in every game: a pinned receiver caught a ball about a yard out of
  bounds and it counted. Measured at batch end.
- **Blockers don't catch it, and it's his who it was thrown to** (Rob 2026-11-29): an eligible who is blocking (kept
  in, picking up a blitzer, stalking on a screen) never gets a try, and a teammate it wasn't thrown to only gets one
  after everyone else within reach (in practice: when the man it was thrown to isn't there). Before, the nearest
  went first: the back caught about 20% of bubbles thrown to the slot, and a teammate's failed try ended the play.
  Measured (300 games, `--game 300`): 66.0% -> 66.1% complete, 6.95 -> 7.19 yards an attempt, interceptions 0.86 ->
  0.88 a team-game; `--qbstats 400`: target shares outside WR 37.7%, slot 16.9%, tight end 19.4%, back 20.6%
  (completions by someone it wasn't thrown to remain when the ball misses its man and lands by a teammate).
- **Who gets the credit** (Rob 2026-11-29, official scoring): a completion is the catcher's - his catch, his yards,
  his target - even when the ball was thrown to someone else (any eligible within reach can catch it, nearest first).
  The receiver it was thrown to is kept as the play's *intended* receiver; an incompletion or interception stays
  his target. The coverage on a catcher who wasn't the intended man is the defender nearest him at the catch. (It
  used to credit the man it was thrown to.) Measured (`--qbstats 400`): about 15% of catches are made by someone
  other than the man it was thrown to, mostly the back: target shares outside WR 40.2% -> 37.5%, slot 17.3% ->
  15.0%, tight end 19.8% -> 19.3%, back 17.0% -> 22.9% (his catch rate 76.7% -> 82.7%, 4.0 -> 2.9 yards a
  target); passing unchanged (63.4% complete, 7.10 yards an attempt).
- **Breakups and interceptions apart** (#89 C): a defender's ball skills below are two ratings -
  every pick chance reads **interceptions**, every knockdown and the contest at the catch point read
  **pass breakups**. Until sent, both play as ball skills. Measured (every play, Cover 1 / 2 / 3 / 4):
  interceptions 99 for every defender: picks 1.6% -> 1.9% of attempts; breakups 99: incompletions
  31.2% -> 32.7%, picks unchanged.
- **Defender at the ball first** (Rob 2026-11-18; T): interception (0.011 + 0.06 x interceptions) x
  placed^2; breakup (0.08 + 0.18 x pass breakups) x placed^2, where placed = 1 - how far the ball's
  flight passes from him / reach - he can meet it on its way, undercutting the route. (It was 1 -
  his distance on the first tick it came within reach, always near the edge: 0.03 + 0.25 / 0.15 +
  0.35 x a placement near 0. By where the ball comes down instead, interceptions fell to 1.4%; by
  the flight with the old rates they rose to 5.5%, passes defensed 23%.)
- **Catch in traffic and spectacular catch** (#89 T2-17): the fight for a contested ball (the receiver's part of
  the swipe and of the contest cost below) reads **catch in traffic**. Once that's sent, **spectacular catch** (the
  sim's ball skills) narrows to the acrobatic ball: the placement and adjust costs below x (1 - 1.2 x (spectacular
  catch - 0.75)), at least 0.2. Unsent, ball skills does both as before. Measured (every play, Cover 1 / 2 / 3 /
  2-Man, the QB's accuracy 55): contested completion 38% at catch in traffic 40, 53% at 99; all throws 55.5% at
  spectacular catch 40, 60.8% at 99, and contested ones only 40% / 50% (the off-target contested balls). In games (one
  receiver +20, 4000 paired games): catch in traffic moves completion (t 5.9); spectacular catch alone doesn't
  show at game level (t 0.2) - off-target balls to one receiver are too few.
- **Jumping reach** (#89 T2-16): who gets his hands higher at the catch point. h = the receiver's jumping reach -
  the closest defender's (within 2 m); the defender's pick chance (the swipe below) and the contest's cost to the
  catch are each x max(0.3, 1 - h), his swat (the breakup) x max(0.3, 1 - 2h) - the long, high-jumping defender gets
  his hand to it (Rob 2026-12-02; a hit at the man stays on the pick's). Unsent: 75 for everyone (h = 0, as before). Measured (contested
  throws, every play, Cover 1 / 2 / 3 / 2-Man): completion 40% with the receivers at 45 against defenders at 90,
  53% even, 69% at 90 against 45.
- **Batted at the line** (#89 T2-16, Rob 2026-12-02; `PassPlay` after the throw, `kBat*`). A rusher still on his
  feet (not dropped into coverage) whom the throw passes within arm's reach - 0.9 m to his side, 1 to 8 m out from
  the release - gets his hands up. His hands reach 2.2 m + 1.0 m x his jumping reach (a lineman's is sent against
  his position, 75 = his position's average: 2.95 m); the ball's height as it passes him is its flight's. Chance
  0.33 x (1 - how far to his side / 0.9 m) x (how far under his reach / 1 m, at most 1), x0.6 with a lineman still
  on him (within 1.1 m). Batted: incomplete, his breakup (`PassReport::batted`, also tipped; `TeamStats::batted`).
  A dropped lineman's tip in the lane (section 10) is apart. Measured (test, every concept, Cover 1 / 2 / 3, the
  four rushers' jumping reach 40 / 75 / 99): 0.9 / 1.6 / 1.9% of throws. Games (600 AI games): 0.67 a team-game batted at the line, 1.9% of attempts (NFL about 1.5-2%); passes defensed
  4.58 a team-game (breakups 3.74, picks 0.84; NFL about 4.5; 400 AI games).
- **Receiver at the ball:**
  - **Contest:** every defender within 2 m contests it (the sum x the catch window of section 31's round 2: less for a route runner on a short throw, more for a good cover man - his man coverage, or, a zone defender, his zone coverage: section 41). The closest gets a swipe first:
    breakup weight x (0.08 + 0.3 x pass breakups) x (1 - 1.2 x (the receiver's catch in traffic - 0.75))
    (T: 0.1 + 0.35 made passes defensed 12%; the receiver's share is the #34 fix pass). A zone defender may go for
    the hit instead (section 41): the same odds with his hit power in place of pass breakups;
    interception 0.053 x weight x interceptions if within 1 m. weight = (2 - his distance) / 2.
  - **The QB's placement** (Rob 2026-12-02, #14 B4: a great throw is the QB's own act): placement = 0.7 x his accuracy
    for the throw (by its depth) + 0.3 x anticipation; the contest's cost to the catch and the closest man's swat are
    x(1 - 1.0 x (placement - 0.75)), between x0.5 and x1.5 (a defender's hit stays as it was). Contested balls caught
    (test, every concept, Cover 1 / 2 / 3 / 4): 38% at accuracy and anticipation 55, 58% at 95; `tune --stability`:
    great throws' r 0.21 -> 0.47. 400 AI games: 22.4 points, 64.5% complete, 7.04 yards an attempt (as before).
  - **Tipped ball** (T): a contested catch he doesn't make can come off his hands to the nearest
    defender: interception with chance 0.045 x (0.5 + interceptions) x weight.
  - (#34 fix pass: these three interception chances are x0.75 of what they were - 0.015 + 0.08,
    0.07, 0.06 - since the QB's blind throws (section 14) now make a share of the picks; the league
    rate holds at about 2.4% of attempts, and it spreads by the QB: 3.9% at decisions 60, 1.8% at 99 - the blind
    throws are coverage recognition's now, 2026-12-02.)
  - **Catch chance:** 0.94 + 0.05 x hands, minus:
    - Contest: contest x (0.18 + 0.3 x the best contester's pass breakups - 0.35 x (his own catch
      in traffic - 0.75), at least 0.03; his share is the #34 fix pass) x the QB's placement (below), up to 0.5 (contest = the
      sum of (2 - distance) / 2 over defenders within 2 m); on a ball over 15 m in the air x1.8, up
      to 0.7. (T: 0.15 + 0.25, up to 0.45: 67.1% complete and 7.59 yards an attempt in games.)
    - Distance: 0.001 per m of air beyond 15 m, at most 0.03.
    - A fastball over 24 m/s: 0.025 (T: at 21 m/s nearly every throw paid it).
    - Placement for him: up to 0.07 x (1 - placed)^2, placed = 1 - (where the ball comes down to
      where he is) / reach. (It was the distance on the first tick the ball came within reach -
      always the edge of it - so every catch paid nearly all 0.07.)
    - A ball he had to adjust to: 0.09 per m off target beyond 0.6 m, at most 0.3; on a ball over
      15 m x1.6.
    - **Ball tracking** (`SkillRatings::ball_tracking`): on a ball over 15 m the distance and
      adjustment penalties are scaled by 1 + 2.2 x (0.75 - ball tracking): 0.47 at 99, 1 at 75, 1.55
      at 50 (#34 step 2b; it was 1.6 x - 0.6 / 1 / 1.4). Deep balls caught: 33% at ball tracking 50,
      43% at 95.
  - **The deep ball** (Rob 2026-11-18): its difficulty is the placement (above, section 14) and
    the coverage, not catching it once it's there.

    | Throws of 20+ air yards | Ball tracking 50 | 75 | 95 | NFL |
    |---|---|---|---|---|
    | Caught, all | 30% | 35% | 41% | ~37% |
    | He got to it uncontested: held | 67% | 73% | 78% | |
    | Contested: caught | 27% | 32% | 37% | |
    | Open and on target (within 1 m of the aim): held | ~90% | ~90% | ~90% | ~90% |

    Open and on target, short (under 20 yards): held 92-94%. (T: before, a wide-open on-target deep
    ball was held 60% of the time at 75 and 48% at 50 - a flat 0.013 per metre beyond 15 m whether
    anyone was near or not; routine short catches 88%.) Throws of 30+ are intercepted 4.5%.
- **Not caught:**

  | Situation | Counted as |
  |---|---|
  | Contested | broken up (`ball_play` 3); nobody touched it (the tuner's "contested"; a swat is the defender's swipe above) |
  | Uncontested, air under 25 m, off target under 1.2 m | drop |
  | Uncontested, otherwise | difficult catch not made |
- **Interceptions and passes defensed** (11-on-11, every concept and coverage, ball skills 75):
  interceptions 2.0-2.4% of attempts (NFL ~2.3; 0-9 yards 1.7-2.1%, 10-19 2.0-2.2%, 20+ 3.4-4.4%),
  about a sixth of them off tipped balls (NFL about the same); passes defensed - interceptions and
  balls a defender touched - 11-12% (NFL ~11). All defenders at ball skills 50: INT 1.9%, passes
  defensed 8.8%; at 95: 2.9% and 12.8%. Games: 0.89 interceptions a team-game (NFL ~0.8-0.85).
  `PassReport::ball_play` says how it was played: 1 a defender at the ball first, 2 the swipe at
  the catch point, 3 a contested catch not made, 4 a tipped ball.
- **Adjusting:** a receiver only goes for a ball landing within 2 + 1.5 x anticipation m of where
  his route takes him - on a deep ball (over 15 m) 2 + 1.5 x ball tracking - and within 8 m of him.
- **The catch costs speed by how hard it was** (Rob 2026-11-18): difficulty = 0.45 x (1 - placed)
  + 0.25 x (off target / 2 m, at most 1) + 0.3 if the ball is behind him (against his direction of
  travel) + 0.35 x contest (at most 1), between 0 and 1; he loses 0.35 + 0.6 x difficulty of his
  velocity (35% on an easy ball in stride, 95% on the hardest), then 0.3 s of half drive while he
  tucks it. Mean difficulty 0.32; yards after the catch: easy catches (under 0.2) 5.8-6.3, hard
  (0.6+) 2.9-3.4. (T: a flat 40% left 5.5 yards after the catch, NFL ~5.1; a flat 55% gave 5.3.)

### #184 group E: reach, the air and the catch (capsules build, 2026-12-09)

Every number marked for the final tuning (measured at batch end); ratings at 99 / 75 / 50 / 30 run straight between.

- **Reach from the body** (items 2, 3, 27, 28): shoulder height 0.82 x his height; standing reach shoulder height +
  his arm; his jump (jumping - 9) / 2 inches (45 in at 99, 33 at 75); top reach standing reach + his jump x how well he
  times it (ball tracking 95 / 85 / 70 / 55%; a dropped lineman's anticipation). A ball above a man's top reach he
  can't touch (the old 2.6 m catch ceiling for everyone is gone). The QB releases at shoulder height + 0.8 x his arm
  (about 7 ft 4 in for a 6'3" QB; was 1.9 m, about 6 ft 3 in, for everyone).
- **Reach outward from arm length** (item 9): each inch of arm over his group's average adds an inch to the catch
  radius (1.15 m), the tackle attempt's reach (0.9 m beyond touching) and the breakup reach at the catch point (2 m).
  Block engagements and the jam stay at one distance.
- **Batted balls** (items 4-6): a rusher on his feet 1-8 m out whom the throw passes within his arm (+4 in) to the
  side. He gets his hands up 80% of the time when stalled on his block or more than about 3 yd from the QB, 25% with a
  clean path; on time by anticipation (95 / 85 / 70 / 55%), late hands reach half his jump. The chance: an S-curve on
  the gap (his top reach - the ball's height there), 0.5 / (1 + e^(-(gap - 0.12 m) / 0.08 m)) - 25% at 12 cm under -
  x (1 - his side offset / the lane) x0.6 with a blocker on him. Needs tuning (3.3% of attempts batted, NFL
  1.5-2%; on the tuning list). Measured 3.2% of attempts in the step's 20 games
  (target 1.5-2%, calibrated at the end).
- **The kick block's leap** (item 27): the two best top reaches on the line against an average lineman's (about 130
  in), x0.06 an inch, within x0.4-2.
- **Jumping tires** (item 29) with the physical ratings.
- **The clean-ball drop** (item 136): 2 / 5 / 9 / 14% at 99 / 75 / 50 / 30 catching, a base shift keeping a 75 at
  the old clean ball until the final tuning.
- **The edge of reach** (item 146): the catch chance x by how far off his body the ball comes (of his reach): full
  inside a quarter, 92 / 84 / 72 / 60% at half reach, 70 / 45 / 25 / 12% at full extension, by acrobatic catch
  (replaces the old 0.07 x (1 - placed)^2 cost). "How far off his body" is how far off the ball's flight he stands
  (final tuning 2026-12-09; it was his distance from the landing spot the first tick the ball came within reach,
  always near the edge: drops were 16% of attempts). 40 games after it: 63.3% complete.
- **The high point** (items 27, 147): the receiver's top reach against the closest defender's, in inches: the
  defender's pick x(1 - 0.054 x m / (1 + |m| / 20)), the swat x(1 - 0.108 x m / (1 + |m| / 20)), within x0.3-1.7
  (about 2.5 points of a contested ball an inch, tapering; was the jump ratings' difference).
- **The defender's three options** (items 142-144): the closest defender picks play the ball (weighted by his ball
  hawk, x1.0 in phase, x0.45 from behind), break it up ((2 - hawk) x 0.9) or hit (his hit-or-wrap lean x2, a zone
  defender x1, a man defender x0.35, x1.3 closing over 3 m/s, none behind the line). The pick x1.6 when chosen; the
  break-up's form: the swat in phase (answered by acrobatic catch), through the hands from behind (answered by catch
  in traffic). The hit's jolt: closing speed along the line between them x his share of their weight, x1.2 unseen;
  knocks it loose 0.55 / (1 + e^(-(jolt - 3 + 4 x (catch in traffic - 0.75)) / 0.7)). Your buttons keep their timing.
  **Failed attempts:** a missed pick - no tackle from him for 0.8 s; a failed break-up - his next tackle wraps x0.5
  and misses +0.10.
- **Catch in traffic** (item 145): unsent it's 75 (no ball-skills fallback).
- **Two or more there** (item 148): each other defender within reach takes 5 points off the catch; the tip pick x2.2
  with two there (about 0.10).
- **The toe tap** (item 149): a ball coming down within a yard inside the sideline (or up to 1/2 yd past it), both
  feet in by acrobatic catch 95 / 85 / 70 / 55%.

## 16. Line play

`RushPair` (drill.cpp). HANDOFF decision 20: physics moves them, ratings rolls decide.
- **The interior grip** (#34 round 4, T; sourced: docs/research/position-profiles-and-pressure.md B):
  in pass protection an interior pair's hands (not the ends' and tackles', not on runs) are 1.6 times
  as hard to tear free from - inside, help on both shoulders, no room for a move. Before, on even teams
  interior rushers beat their block within 2.5 s on 27.6% of rushes and the ends on 29%; ESPN's pass
  rush win rate is about 10% inside and 16-22% on the edge. Now 9.5% inside, 29% on the edge.
- **The ratings line play reads** (#34 step 4, section 31): every lineman rating that sets his body and
  his hand fight - strength, footwork, technique, balance, anticipation, speed, power and finesse moves
  - is read at 75 + 0.6 x (rating - 75) **above 75 only** (`line_play_ratings`; discipline isn't; #34
  round 2, Rob: a poor lineman keeps his full cost). And strength's drive
  force is 1137.5 + 300 x (strength - 0.75) N (it was 650 + 650 x strength, 1137.5 at 75). Both leave
  75 as it was and flatten the curve: one rating tier swung the one-on-one from a quarter of the reps
  to 70%.
- **Hands lock** on contact within 1.05 m. On runs the blocker fires off and locks from 2.3 m
  in the first 0.35 s.
- **Pass rush:**
  - **Rusher:** edge rushers arc around the blocker, never deeper than the QB; interior rushers
    go straight through.
  - **The speed rush** (#89 T2-22): an edge's arc and bend read **speed rush** - his drive on the arc (hands not
    on yet, no move) x (1 + 0.6 x (speed rush - 0.75)), and the hand fight when they meet tilts his way by 0.6 x
    (speed rush - 0.75) (it's blocker technique - rusher technique +- 0.3). The moves (swim, spin, long arm) keep
    technique rush and power rush. Speed rush above 75 is pulled toward 75 like the other line ratings
    (kLineSpread). Unsent: 75 (every arc the same). Measured (both ends, every play, Cover 1 / 2 / 3 / 4): sacks
    1.5% of dropbacks at speed rush 40, 2.3% at 75, 3.5% at 99.
  - **Moves:** bull rush, swim, spin and long arm, chosen by style. A rusher reads the blocker's
    cues (hands out, leaning): a cue adds weight to the move that beats it, and he may jump on
    it early.
  - **Blocker:** kick-slides to stay between the rusher (as he saw him) and the QB, an arm's
    length off (0.95 m). **Inside he holds his ground** (pass timing rework, 2026-11-23): the arm's
    length is how close he comes to meet his man, never a gap he backs off to keep - an interior
    blocker steers no further from his man than he already is (the felt distance, no lag), so he
    mirrors sideways and gives ground only when he's pushed. The edge blocker keeps his kick-slide.
    (T: backing off to 0.95 m while the hands held 0.9 m, and a spin put the bodies 0.8 m apart,
    walked the line back on its own: a guard gave 1.9 yd/s at even ratings, 4.4 yd by 2.5 s.)
  - **The anchor** (interior pass blockers): driven back toward the QB by the hands on him, a
    blocker's legs hold more than they push - up to x1.5 his drive force (kAnchor 0.5), the full
    bonus once he's giving ground at 0.3 m/s, never more than his traction allows. Only straight
    back: a swim or rip slipping past, or a stunt's crash riding him sideways, beats a planted
    blocker as before. Not on the edge (T: there it took the end's wins - the drill's rusher 30% ->
    8% at even ratings - and left the tackles 59% of the pressure) and not on runs. (Physics: with
    equal pushes and no anchor, a pair kept sliding at the speed the first hit gave it.)
    `tune --pocketlab N` plays the head-up guard against a tackle in a 2i: the guard's depth at 2.5 s
    is 2.2 yd at 75 vs 75 (was 4.4), 3.1 for a 60 guard against a 90 tackle, 1.6 for 90 against 60.
  - **His anchor rating** (2026-11-23; the card's *Anchor* since #89 D - it read the cards' *pass block
    power* before): the bonus is 0.5 + (anchor - 75)/100, so
    x1.25 at 50, x1.5 at 75, x1.64 at 99 (line play pulls a 99 to 89). Above 75 it also lifts his
    traction cap by the same amount (x1.14 at 99): at 75 the x1.5 already meets his grip on the turf,
    so without it a great anchor gained nothing. Not below 75 (T: a cap there too took a 60 guard 4.1
    yd deep against a 90 tackle, the old walk-back). Guard against a power rusher, everything else
    75, depth at 2.5 s: anchor 50 2.45 yd, 75 1.97, 99 1.79 (test_drill). Tired or a backup, it drops
    like his technique.
  - Reads moves after his anticipation lag and counters them: chance 0.3375 + 0.8 x
    (technique - 0.75) - 0.8 x (the move's skill - 0.75), +0.25 under a double, between 5% and 95%
    (#34 step 4; it was 0.3 + 0.45 x technique - 1.2 x (skill - 0.5): a 99 rusher's move was
    countered 5% of the time - the floor - by a 75 blocker, a 99 blocker countered a 75 rusher 45%).
    When the counter would be a punch (a swim in its windup, a long arm), + 0.8 x (his power - 0.75)
    (#89 D).
  - **Punches:** when he wins the first hand fight, and at random while nothing is happening (1.2% per
    tick), he punches: the rusher is pushed back with 1,300 N x (1 + 1.6 x (his power - 0.75)) for 5
    ticks (#89 D: x1.38 at 99, x0.44 at 40; it was a flat 1,300 N).
  - **Pass and run sets** (#89 D): a blocker has a pass set (pass block footwork, technique and power)
    and a run set (run block footwork, technique and power). A pass play reads the pass set, a designed
    run the run set - his footwork, technique and power above and in the run rolls below. Power is the
    punch on a pass and the drive on a run. Until the run set is sent, a run plays the pass set.
    Measured, the whole line: pass block power 40 / 99, pressured on 17.4% / 15.8% of dropbacks, sacked
    2.8% / 2.1%; run block power 40 / 75 / 99, 3.5 / 4.6 / 5.1 yards a carry (run book, Cover 1/2/3).
- **Holding:** when a rusher tears free, the beaten blocker grabs him with chance
  0.12 x (1 - discipline)^1.3. In a game the officials flag half of these grabs (section 21).
- **At the throw:** all blocks let go; rushers chase the landing spot.
- **Run blocking (zone):**
  - **Fit:** until the back is through the line, each blocker works to the side of his man that
    faces the hole (playside); after that, the side the ball is on. He drives through his man.
  - **The defender's block shedding** (#92, Rob 2026-12-02): every run-block contest reads the defensive lineman's
    **block shedding** where it read his technique - the win roll and the double below, a run's hand fight, how firmly
    an engaged defender is held as the carrier passes, and a puller's block; his pass rush keeps technique. Unsent:
    technique, as before. Yards a carry against four rushers at block shedding 40 / 99: 5.6 / 3.8 (test).
  - **Win roll:** one roll when hands lock, edge = half technique difference + half the hold
    difference (defender minus blocker) - 0.5 x (the blocker's run block power - 0.75) (#89 D: his
    drive; also in the double's e2, with the two blockers' mean, and in the roll after a double). His **hold** is half his strength and half his **anchor**
    rating (the cards' *Anchor*; 2026-11-23); the blocker's is his strength. With anchor equal to
    strength it's the old strength difference. The same hold replaces his strength in the double's
    e2 and in the roll after a double releases. (Two defensive tackles at anchor 40 / 75 / 99, the
    rest 75: 4.99 / 4.69 / 4.55 yards a carry on the run book, test_personnel.)

    | Outcome | Chance | When he's free |
    |---|---|---|
    | Penetration (in the backfield before the handoff) | 0.26 + 0.5 x edge, between 2% and 45% | 0.1-0.3 s after the hands lock |
    | Late shed | 0.16 + 0.5 x edge, between 2% and 50% | 0.4-1.2 s after, x the blocker's finish (below) |
    | Held | the rest | never |

    At even ratings that's about 26% / 16% / 58%, near the NFL's ~30% run-stop win rate for
    defensive linemen (T: 22% / 20% stuffed 13.9% of runs on the call mix, research 15-20; the same
    wins with more of them in the backfield stuff 15.0%).
  - **The beaten blocker lets go:** 0.2 s after his man gets off (T), the blocker stops fitting on
    him, so his body no longer walls him off. Before this a winner stayed stuck behind the man he
    beat: no lineman ever got into the backfield on inside zone, and inside zone was stuffed 3%.
  - **No rush moves on runs:** the roll alone decides whether he gets off (moves drop the hands,
    which bypassed it).
  - **Held:** a defender who loses the roll drives at 45% while engaged; off the block he's back to
    full drive, with a burst (130% for 0.5 s) right after he wins.
  - **Penetration lands in the track** (R: 11 6.7): before the handoff a lineman aims at the mesh
    point (where the back will take it), not at the back's spot now.
  - **Inside zone scheme** (R: 11 6.2-6.6, 8.1; even front): the play-side tackle zones the end,
    the play-side guard and the centre **double** the play-side defensive tackle, the backside guard
    zones the other defensive tackle, the backside tackle **cuts off**, the backside end is
    **unblocked by design**. The dive and outside zone keep the four man blocks (the centre climbs).
    - **Double:** e2 = his hold - the pair's mean strength + half (his technique - theirs) - 0.15. He
      splits it (penetration) with chance 0.04 + 0.25 x e2; otherwise held.
    - **The climb:** the centre leaves when the Mike gets within 2 yd of the combo or declares
      (moves half a yard), never before 0.30 s, at 0.60 s at the latest; or by mistake at 0.15-0.25
      s with chance 0.10 x (1 - anticipation). Then a fresh single-block roll: penetration 0.05 +
      0.3e, late shed 0.12 + 0.5e (+0.15 to e if he left early).
    - **Cutoff:** the backside tackle steps flat into his play-side gap and hinges. He only picks
      the end up if the end comes across him toward the ball; then the cutoff roll: penetration
      0.16 + 0.5e, late shed 0.25 + 0.5e.
    - **The unblocked end:** slow-plays a yard inside his spot at the line until 0.25 s after the
      handoff (T: the research says 0.15; our back reaches the hole later), then chases; or, with
      chance 0.4 (R: 0.15 + 0.5 x shoots gaps, no QB keep threat yet), crashes at the mesh.
  - **Run blocking off the Mike** (Rob 2026-11-18; `run_pickups`): before a run the line makes the
    same Mike callout as for a pass (section 10, *The count*: the same Mike, the same wrong-call
    roll; no protection or hot follows). Nobody knows who's blitzing.
    - **The uncovered lineman** (the centre, when he isn't doubling, or once he comes off the
      double) climbs to the **declared** Mike and stays on him once he's within 1.3 m. With the
      Mike behind him or down, the nearest defender in front. On inside zone the double releases
      on the declared Mike's movement (*The climb* above).
    - **Free blockers own gaps:** the centre (zone runs and the dive) the A and B gaps, 2.6 yd
      either side of his spot; the inside-zone cutoff tackle and the gap runs' climbers 2 yd either
      side of theirs. From 3 + 9 x (1 - anticipation) ticks after the snap, a free blocker takes the
      first off-ball defender coming into his gaps - at the line (inside 1.5 yd) or charging it
      (inside 4 yd, closing faster than 2 m/s) - and stays on him. A centre still on the inside-zone
      double comes off it for him.
    - **Late reads** (T): each pickup is read late with chance 0.12 + 0.4 x (1 - anticipation)
      (0.22 at 75); he acts on it 0.4 s later and keeps doing what he was doing until then. (At
      0.1 + 0.35 and 0.25 s late every zone pickup still got there, 98-99%.)
    - **The exchange** (zone runs and the dive; R: zone rules, the guard takes the B gap): a man
      coming into a B gap (1.5-3.2 yd out; not the inside-zone cutoff tackle's side) is the guard's.
      The guard hands his defensive tackle to the centre - hip to hip on the double already, or
      stepping over - and takes him (same read lag and late read as above). The tackle gets a fresh
      roll against the centre, as when a double releases (penetration 0.05 + 0.3e, late shed 0.12
      + 0.5e); the centre no longer climbs, so the Mike goes free. One exchange a play. (T: before
      it the centre had to get around the guard and tackle to a play-side B-gap blitzer and got
      him 3-12% of the time.)
    - **The hinge** (power, trap; R: hinge rule, inside gap first): the backside tackle on the
      backside end reads his inside gap from the snap - a box defender coming downhill at it from
      6 yd at 1.5 m/s (T: at the others' 4 yd he came off the end too late to get back inside). He
      comes off the end for him with chance 0.5 + 0.4 x anticipation (0.8 at 75), once a play;
      the end goes free, chasing from behind.
    - **The pickup:** he steps up to cut his man off (aiming halfway between him and the gap he's
      coming at), then squares up between him and the ball. His block walls him off like any
      second-level block (below) - and, unlike the others, before the handoff too.
    - **The pickup contest** (Rob 2026-11-18; numbers T): when the lineman first gets to him, the
      defender slips the block - dips under, rips past - with chance 0.03 + 0.04 x his speed at
      the line (m/s: a timed blitz's momentum) + 0.6 x (his speed and **block shedding**, averaged,
      - the lineman's **footwork** and **technique**, averaged), between 3% and 70%: about 0.25 for
      a timed robber at 5.5 m/s, 0.11 for a linebacker filling at 2 m/s, at even ratings. Shoots
      gaps is a tendency (how often he tries), not a skill, so it's not in the roll. Slipped, no
      pickup holds him again. Otherwise the lineman has him: held 1.0-2.5 s (never free with
      chance 0.15 - 0.15 x (block shedding - 0.75)) with a lineman's grip (0.6, as a defensive
      lineman in a block; a stalk block is 0.45), so he can't reach out for the tackle as easily.
      (T: 0.05 + 0.06 per m/s let 40% of robbers through; at 0.4 x the ratings moved it only 11-14
      points between extremes.) Measured (robber blitz, zone runs and the dive): speed 95 / block
      shedding 90 picked up 54%, 55 / 50 78%; the line's footwork and technique 95 picks him up
      74%, 45 53%.
    - **Who goes free:** a blitzer coming where no free blocker is - counter's backside (both
      backside linemen pull), the gap a puller left - or one read late, or one the free blocker
      can't reach in time, or anyone a wrong Mike call leaves out.
    - Against the Cover 1 robber blitz (600 reps per run, B gap from 6 yd, timed), picked up
      (where: yards past the line; slipped: he beat the pickup and got into the backfield):

      | Run | Play side | Backside |
      |---|---|---|
      | Inside zone | 65-70% at +1.3; slipped 12-15% | 73-75% at +1.2 (cutoff tackle) |
      | Outside zone | 64-66% at +1.2; slipped 24-26% | 61-65% (the centre); slipped 35-39% |
      | Dive | 67%; slipped 20% | 61%; slipped 14% |
      | Power | 93-95% at -0.7 (in the backfield first 90%+) | 50-55% (hinge) |
      | Counter | 64-70% at +1.6 (the climber); slipped 8-11% | 0% (both backside linemen pull) |
      | Trap | 73-75% at +1.8 (the climber); slipped 5-8% | 62-66% (hinge) |

      A robber who slips the climber on counter reads the run (section 3) and plays the ball
      rather than running on into the backfield, so he meets the back near the line more often
      than behind it. Picked up he still makes many first tackles where he's in the hole (play-side
      outside zone 69-72%, trap 36-37%, inside zone 22%).

      All runs make 2.5 a carry against it (2.3 before any of this). Outside zone play side is
      the worst (0.6-0.8), trap 1.6-1.9. The count is the defence's: a sixth blocker (tight end,
      fullback) or a QB keep read is the answer, not built yet. (T: holding the centre at the line
      until the Mike declares or 0.6 s made outside zone worse, 1.6 a carry, and cost it 0.5 a
      carry against plain Cover 1. A version where the line knew the blitz before the snap,
      7a6f35f, blocked the blitzer 86-94% but held runs to 2.3: the Mike went free instead.)
    - Without a blitz the hinge also comes off for a linebacker filling his inside gap: trap is
      stuffed 20% (was 18%).
  - **Gap runs with pullers** (R: 11 6.4-6.9, 8.5-8.7; Phase A 4b, Rob 2026-11-17; `gaprun.cpp`).
    PST / PSG / C / BSG / BST = play-side tackle and guard, centre, backside guard and tackle.

    | | Play-side end | Play-side tackle | Backside tackle | Backside end | Pullers | Climbs |
    |---|---|---|---|---|---|---|
    | Power | PST base | PSG down | C blocks back | BST hinge | BSG wraps | - |
    | Counter | BSG kicks / logs | PSG down | C blocks back | unblocked | BSG kicks, BST wraps | PST |
    | Trap | PST base | **trapped** by the BSG | C blocks back | BST hinge | BSG traps | PSG |

    - **Rolls by block type** (R: 11 6.5; penetration / late shed, e as above): base 0.18 + 0.5e /
      0.20 + 0.5e; down 0.10 + 0.4e / 0.10 + 0.5e (T: the research's late shed is 0.15); block back
      0.15 + 0.5e / 0.15 + 0.5e (T: the research's 0.28 / 0.20 is against a 3-technique across the
      gap; our tackles shade the centre); hinge 0.16 + 0.5e / 0.25 + 0.5e.
    - **The backside end** (T): on power and trap the backside tackle hinges on him from the snap
      (the research leaves him unblocked to be out-run, but our pursuit takes perfect angles); on
      counter he's unblocked (the tackle pulls): he holds his spot at the line until the handoff,
      then chases.
    - **The pull** (R: 11 6.8): a flat pull a yard behind the line (x = -1.6 m) at full speed (T:
      the research's 85% got the guard to the end at 1.5 s, not 0.9-1.2), steering against his own
      momentum on the lateral leg (he aims 0.25 s of his velocity short), then square up 1.5 yd
      before the landmark. A second puller (counter's tackle) runs 0.8 m deeper.
      - **Kick and trap drive him out** (R: 11, the pull-kick block): once on him, the kicker (and the
        trapper) drives his man out and up - toward the sideline, (0.5, 1) - instead of straight
        downfield like the other run blocks.
      - **Wrap:** turns up at the designed hole, then walls the first linebacker within 3 yd of it
        and 0-6 yd deep (a lineman's wall, section 16); nobody there 0.4 s after turning up: the
        nearest play-side defender (the alley).
      - **Kick:** into the end's inside half (hands lock inside 1.05 m). **Trap:** into the trapped
        tackle's inside half.
    - **The end against a puller** (R: 11 4.5, 6.8): he spills (wrong-arms) or boxes, half and half
      (T, until the coordinator has the dial). Until the puller meets him he plays it at the line:
      box = squeeze a yard inside his spot; spill = attack the puller's inside half. He only leaves
      it to tackle a back within 2.5 yd.
    - **Kick or log**, decided when the puller is within 2 yd: the end squeezed inside the play-side
      guard + 1 yd, or he's spilling and already inside the puller: **log** (seal him in; the back
      goes 2.5 yd outside). Otherwise the contest when hands meet, e_k = his edge - 0.10:
      - box: kicked 0.55 - 0.5e_k (held), stalemate 0.30 (he gets off 0.6-1.0 s later), else he
        squeezes the hole shut (off at once);
      - spill: kicked 0.45 - 0.5e_k, stalemate 0.20, else a pile at the line: the wrap is stuck in
        it and the back bounces 5 yd outside.
    - **The trapped tackle** feels no block: he squeezes into the line (a yard inside) with chance
      0.25 + 0.5 x anticipation - 0.15 (anticipation stands in for play recognition; shoots gaps 0.5),
      otherwise he comes 1.5 yd upfield. Squeezed: he wins the trap 45% of the time (off at once).
      Upfield: the down block's roll with his edge - 0.20 (an easy kick).
    - **Linebackers read the pull** (R: 11 8.5): each box linebacker follows it with chance
      0.35 + 0.55 x play recognition (#184 item 40 rules a 50 misfits 1 run in 3; today 37.5%: on the tuning list) - a play-side one to the hole, a backside one to the gap the
      guard left. Counter: a linebacker misreads the counter step (0.2 s late) with chance
      0.45 x (1 - play recognition).

### Fronts

Rob 2026-11-19 (`PassSetup::front`, `slant`; `PassPlay::front_y`, `front_run_edges`). Four down
linemen in every front; *strength* is the tight end's side (the left with none). Across in metres
(the offensive line is at 0, ±1.4, ±2.8; the even front is the one everything above was tuned on):

| Front | Strong end | Strong tackle | Weak tackle | Weak end | Gaps (end / tackle / tackle / end) |
|---|---|---|---|---|---|
| Even | 3.9 | 0.8 (2i) | 0.8 (2i) | 3.9 | C / A / A / C |
| Over | 3.9 | 2.0 (3-technique) | 0.6 (1) | 4.2 | C / B / A / C |
| Under | 3.5 (5) | 0.6 (1) | 2.0 (3-technique) | 4.2 | C / A / B / C |
| Wide 9 | 5.0 | 2.0 | 2.0 | 5.0 | C / B / B / C |
| Goal line | 2.1 | 0.69 | 0.69 | 2.1 | B / A / A / B |
| Odd (Rob 2026-11-20) | 5.0 (stand-up OLB) | 2.4 (4i) | 0 (nose) | 3.0 (5-technique) | C / B / A / C |

- **Gaps:** each lineman owns the gap nearest where he lines up (ends first; section 17's run fits),
  and the box players take the open ones - against the wide 9 the A gaps, against the goal line
  the C gaps.
- **The goal-line front:** the box walks up a yard and a half (no closer than 2.5 yd), and
  everyone fires low into a gap: +0.12 to each lineman's edge in the run rolls (T). On passes the
  ends rush straight through like tackles. (T: +0.05 converted 66.6% of 3rd-and-1 runs from 12
  personnel against the even front's 68.5%; +0.12 63.0%.)
- **Leverage on runs** (T): each lineman's edge in the run rolls + 0.08 per 1.2 m he lines up
  toward the play side from where the even front had him (at most ±0.08): the blocker has to
  reach him; lined up away from it, the angle is the blocker's.
- **Slants:** the whole line steps flat into the next gap over at the snap (1 m/s; its gaps move
  1.45 m that way, so a box player takes the gap it left). On runs +0.10 to the edge going toward
  the play side, -0.08 going away. On passes the tackle on the side an end slants out kicks with
  him (below).
- **The tackle sets to the end's width** (T): an end lined up wider than the even front's - or
  slanting out - gets a kick step with him at the snap: 0.8 m/s back and 1 m/s out per 1.1 m of
  extra width. (T: without it the wide 9 was first to the QB on 48% of dropbacks and sacked him on
  29%, a weak-side end 0.3 m wider got there on 11% - the even front's ends 0.6%: the edge rush is
  all or nothing on width. At 3 m/s the wide end never got there.)
- **A slide-side 3-technique:** in a half slide the guard blocks him and the centre is the free
  zone blocker (section 10).
- **Measured** (T; 11 personnel, every coverage, 12 reps: designed runs / dropbacks):

  | Front | Runs a carry | Stuffed | 10+ | Pass yards a play | Pressure | Sacks |
  |---|---|---|---|---|---|---|
  | Even | 4.47 | 16.4% | 12.3% | 7.41 | 38% | 6.8% |
  | Over | 4.33 | 19.5% | 9.4% | 7.26 | 36% | 6.3% |
  | Under | 4.31 | 20.0% | 9.7% | 6.94 | 36% | 5.6% |
  | Wide 9 | 4.08 | 19.5% | 9.5% | 6.57 | 38% | 6.3% |
  | Goal line | 5.04 | 23.8% | 16.4% | 6.60 | 34% | 3.1% |
  | Even, slanting | 4.19-4.28 | 20% | 9-10% | 6.2-6.9 | 39-40% | 6.9-7.2% |

  A slant into the run: 3.6-3.9 a carry; away from it 4.4-5.1. 3rd and 1 from 12 personnel:
  converted 63% against the goal-line front, 68.5% against the even front, 71-72% against the others.
  The goal-line front is boom or bust: more stuffs and more 10+ runs (the C gaps belong to walked-up
  linebackers).
- **The odd front** (Rob 2026-11-20; a 3-4 look): a stand-up outside linebacker wide on the strong
  side (he rushes from there as an edge rusher with that end's ratings; the tackle kick-slides to his
  width as against the wide 9), a 4i on the strong tackle's inside shoulder (the guard has him - in a
  half slide he's the slide-side 3-technique), a nose head-up on the centre and a 5-technique outside
  the weak tackle. The open gaps are the weak side's A and B; the box takes them. Not built: the
  outside linebacker dropping into coverage, a second stand-up rusher.
- **The box shifts with the front** (Rob 2026-11-20): each off-ball defender in the box (within 6 yd
  deep and 3 yd across, not a blitzer) moves toward the open gap nearest the one he'd have had
  against the even front - 70% of the way, at most 1.2 yd (the Mike about 1.1 yd weak against Over
  and the odd front, none against Under, where the open gap is his). Same on runs and passes (the
  defence doesn't know which). (T: out to 4.5 yd across it moved the man over a tight end off him and
  the QB's run check read him as an extra man in the box.)
- **Measured** (T; run tuner, 11 personnel, 40 reps x run x coverage; pass tuner 30 reps):

  | Front | Runs a carry | Stuffed | 10+ | Pass yards a play | Pressure | Sacks |
  |---|---|---|---|---|---|---|
  | Even | 4.72 | 18.2% | 13.7% | 7.5 | 29.6% | 5.5% |
  | Over | 3.98 | 20.3% | 9.3% | | | |
  | Under | 4.24 | 21.3% | 10.2% | | | |
  | Odd | 4.31 | 23.6% | 11.7% | 6.7 | 23.6% | 5.1% |

  The box shift is worth 0.0-0.15 a carry to the defence (Over 3.98 against 3.98 unshifted, Under 4.24
  against 4.39, odd 4.31 against 4.42). The odd front stops runs better than the even front and rushes
  less (one fewer hand in the dirt inside).
- **In games:** the call sheet's mix (section 12).

## 17. Runs

`passplay.cpp` (`run_back_ai`, `run_direction`, `line_inputs`). T throughout.
- **The check at the line** (Rob 2026-11-18; `Game::setup_for_next`, `PassPlay::line_look`): on a
  run the AI called, the QB counts second-level defenders walked up into the box - within 6.5 yd of
  the line and 7 yd of the ball - beyond the Mike (the one nearest the middle), the man over a tight
  end (within a yard of him) and a base-package linebacker. The side they overload is the side
  with more of them; a tie goes to the widest one (the edge blitzer). Nobody deeper than 10.5 yd
  is Cover 0. He sees the extra man with chance 0.5 + 0.45 x decisions (0.84 at 75), and then:

  | Look | Check |
  |---|---|
  | 3 or more to go, outside the 3, not protecting a 4th-quarter lead, and a heavy look - nobody deep, or two or more extra men walked up (Rob 2026-11-19) | **to a pass: four verticals** - go routes against man with nobody (or one safety) deep |
  | Otherwise, Cover 0 (nobody deep) | bounce: the outside zone away from the overload |
  | Otherwise, the run going at the overload | flip: the same run the other way (the dive: inside zone away) |

  Why four verticals (T, 11 personnel, 80 reps per concept): against Cover 0 it made 6.5 yards a
  play (sacks 12%), Y-option 5.8, slant-flat -0.5 (39% sacks: the quick game's hot reads don't
  beat zero in the sim); against the robber blitz 6.1, slant-flat 4.0; runs into either 2.4-2.6.
  (T: checking to a pass against every look - the single robber too - turned 2.3 runs a team a
  game into passes: 22.2 carries a game, NFL 25-29.) In 90 games: 103 checks to a pass, 4.6 yards
  a play; 225 run checks (flips and bounces), 4.0 a carry; runs into the pressure he didn't check
  1.7 (58). A human's own call isn't checked. Logged as `PassReport::run_check` (`RunCheck::Pass`).
  - Measured before the check (T, 3,000 reps each): against the robber blitz runs toward him 1.85
    a carry, away 2.79; against Cover 0 toward the edge blitzer 0.9, away 3.8, the outside zone
    away 7.5.
  - In 300 games (before heavy personnel): Cover 0 runs 2.31 -> 4.80 a carry, the robber blitz 2.24
    -> 2.72, all runs 3.85 -> 3.93. Checked runs make 4.85 a carry against 1.3 for runs into the
    pressure he missed. With heavy personnel in (section 22) Cover 0 runs are 3.8 a carry, the
    robber blitz 2.6.
- **Plays:**

  | Run | Aiming point (yards from the center, + = left) | Handoff from |
  |---|---|---|
  | Inside zone left | 1.5 | 0.35 s |
  | Inside zone right | -1.5 | 0.35 s |
  | Outside zone left | 4 (the tackle's outside hip) | 0.4 s |
  | Outside zone right | -4 | 0.4 s |
  | Dive | -0.8 | 0.3 s |
  | Power left / right | +/-2.5 (B gap) | 0.45 s |
  | Counter left / right | +/-3.0 (T: the C gap, the spot the play-side tackle leaves when he climbs; at the research's 2.5 the back ran past the kicked end within arm's reach: 39% stuffed, 2.7 yd a carry) | 0.5 s |
  | Trap left / right | +/-0.5 (the centre's play-side hip) | 0.25 s |
- **Options on inside zone** (Rob 2026-11-19; `PassSetup::zone_read`, `rpo`; `PassPlay::option_mesh`):
  the QB reads at the mesh (inside zone's handoff time, 0.35 s) and reads it right with chance 0.6 +
  0.35 x decisions (0.88 at 80).
  - **Zone read:** the key is the unblocked backside end - crashing the mesh or slow-playing (section
    16, *The unblocked end*). He crashes: the QB keeps it out the backside (to 1 yd past the line, 8
    yd across, then open field), pulling it already moving at 4 m/s; the end, committed to the back,
    carries on through where the back was for 0.6 s (no tackle try); the back carries out the fake
    through the hole. He slow-plays: the QB gives it. (T: reading the end's position or speed, the
    slow-play's yard inside read as a crash - kept 60-88%, -1.6 to -2.6 a keep; with the end turning
    at once and the QB from a standstill, keeps lost 1.8.) The end still crashes 40% of the time
    (the research's formula has a QB run threat that isn't rated yet).
  - **RPO** (inside zone with a bubble tag): the backside slot (the other one if it's a tight end)
    runs the bubble, his #1 stalks; the key is the defender nearest a spot 5 yd deep, two thirds of
    the way out to the slot (the overhang or apex). If he fits the run - half a yard inside where he
    was, coming downhill faster than 1 m/s, or 0.7 yd closer to the line - the QB pulls it and throws
    the bubble (the line keeps run-blocking); otherwise he hands off. A throw counts as a pass.
  - Measured (inside zone left and right, every coverage, 40 reps): plain inside zone 4.3-4.5 a carry;
    zone read 4.7-4.8 (kept 40% for 4.8-4.9); RPO 6.4 a play (thrown 48-49%: 9.3 yards, 86%
    complete; handed off 3.6). NFL RPOs about 6 a play.
  - **In games:** inside-zone calls from 10 and 11 personnel are RPOs 30% of the time and zone reads on
    25% of the rest.
- **The QB sneak** (`PassSetup::sneak`; Rob 2026-11-19): from under center (the QB 1.4 yd deep, the
  centre's body in front of him), the line blocking the dive, he keeps it 0.1 s after the snap and
  goes straight ahead (carry ratings: elusiveness 40, break tackle 55, ball security 75, trucking
  70, balance 80, reach for it 90; his own weight). Called on half the runs at 3rd / 4th and 1 and
  a yard from the goal line (NFL: about 80% converted, most teams' first answer at a yard).
  Measured (12 personnel, 4 coverages): 3rd and 1 converted 73-76% (48% against the goal-line
  front), from the 1 scored 69-71% (44% against it).
- **The call mix** (R: 11 8.11 adapted to one back and no tight end; gap runs 40%, Rob via the
  design session): inside zone 30%, outside zone 20%, dive 10%, power 15%, counter 15%, trap 10%,
  split evenly left and right.
- **Alignment:** the back lines up 5 yd deep, 1.5 yd to the side away from the hole, and takes
  the handoff running across the QB's face (the usual shotgun zone mesh). On counter he lines up
  on the play side: his first 0.25 s is a counter step a yard away from the play (the fake).
- **The mesh:** the QB steps to meet the back on his path. The handoff happens once the back is
  within 1.6 m of the QB after the handoff time, or 0.4 s later regardless.
- **Press and patience** (R: 11 7.2): he runs his track at (0.70 + 0.30 x (1 - patience)) of full
  speed until his press point, x = -(1.0 + 0.8 x patience) yd, then sprints. Patience is his tendency
  (`SkillRatings::patience`, section 32; 0.5 at 10: 85% speed, press at -1.4 yd; 1: 100%, -1.0 yd; 20:
  70%, -1.8 yd - slower, so he commits later and reads longer). Gap runs press at -0.5 yd (he follows
  the puller to the line), and until his lead puller has met his man (kick, trap) or turned up
  (wrap) he stays a yard and a half behind him: 50% speed behind a kicker, 75% behind a wrap (T).
- **Reading the hole:** from the handoff until his press point (re-read every 0.1 s; then he's
  committed), the back picks the designed hole or one 2.5 yd either side. On outside zone he also
  considers a bounce or cutback 5 yd either side; on inside runs a back with vision over 60 sees
  those cutbacks too.
  - **Key read** (R: 11 7.3): inside zone reads the play-side defensive tackle, outside zone the
    play-side end. Sealed or held: the designed hole; widening (moved 0.75 yd play side): cut back;
    reached on outside zone: bounce; penetrated (free behind the line): away from him. That lane
    gets +1.5 m. He reads it right with chance 0.55 + 0.45 x vision; a misread sends the bonus to
    another lane. (Vision 30 vs 99 on zone runs: 3.85 vs 4.12 yd per carry.)
  - **Gap runs** (R: 11 8.5-8.7): in or out, never a cutback. The key is the kick-out: kicked, in
    (the designed hole); logged, out (2.5 yd outside); piled up, bounce (5 yd outside). Power has no
    kicker, so its key is the play-side tackle's base block: the end squeezed 0.75 yd inside his
    spot, out. Trap: in. He reads it right with chance 0.55 + 0.45 x vision.
  - **Room:** for each hole, the distance from the hole (at 1 yd) to the closest defender.
    Blocked linemen count at double distance.
  - **Score:** room, plus his misread of that lane, minus 1 m for not being the designed hole,
    plus 0.8 m for the lane he's already on, minus 0.15 x how far across it is from him, minus
    3 x (1 - vision) m for an inside cutback, plus the key's 1.5 m. Highest score wins.
  - **Misread** (vision): each lane gets a fixed error for the play, a normal spread of
    0.3 + 2.4 x (1 - vision) m.
- **Run fits** (R: 11 4.1-4.5), assigned once at the snap. Gaps: A 0.75 yd either side of the
  centre, B 2.3, C 3.9 - and a **D gap** a yard outside each in-line tight end (Rob 2026-11-19:
  the gap a tight end makes; the defence has to fit it, so heavy sets stretch it). Measured (T,
  every run, 40 reps per coverage): 12 personnel against Cover 1 3.59 -> 4.04 a carry, Cover 3
  4.38 -> 4.65, Cover 4 2.99 -> 3.09, Palms 5.33 -> 5.48; 11 personnel within the noise. In games
  12 personnel 3.69 -> 3.90 a carry, 21 3.62 -> 3.76.
  1. **The line** owns gaps: each lineman the one nearest where he lines up (section 16,
     *Fronts*) - in the even front the ends the C gaps, the tackles the A gaps; a wide 9 or an end
     slanting out on a tight end's side can take the D gap.
  2. **A blitzer** owns his blitz gap; a tackle whose A gap it is steps out to the B gap. A blitzer
     off the edge (wider than 4.6 yd) is the force on his side.
  3. **Box players** (a hook within 5 yd of the middle, middle hole, Tampa Mike, robber,
     bracket-in, the man on the back - who plays the back's side) take the open gaps, cheapest first:
     |y - gap| + 0.5 x (depth - 4) yd, ties to the strength (lean) side.
  4. **Force and alley** by call: Cover 3 / 3 Match / fire zone: curl-flat players force; Cover 2 /
     Tampa 2: hard-flat corners force, hook-curl players alley; Quarters / Palms: apexes force,
     quarters safeties alley; 2-Man: half safeties alley (late); Cover 1 / 0: the ends contain.
  5. **Bubbles:** a gap nobody owns goes to the alley player on that side, who fills it late. In
     2-Man it stays open (the call's designed weakness).
  - **Force:** squeezes to (1.5, 4.6 yd outside) and turns the ball in once it comes outside 3.5 yd
    or crosses the line. **Alley:** sits at (3.5, 3.6 yd) until the ball declares a side.
  - The Cover 3 rotated safety lines up at (8, -4) so he's in the box.
  - **Holding the gap:** once he has read run he holds his gap 1 yd deep, or, if he's shooting it
    this snap, a yard into the backfield. A blitzer comes through his to 4 yd deep (where the QB would be; T: he waited 1.5 yd deep as a
    spy) and doesn't stop there.
  - **Pursuing:** he only chases once the back commits to within 1.5 yd of his gap or crosses
    the line. Pick the right gap and nobody's there; pick a filled one and he's stuffed.
- **Running:**
  - **Through the line:** the back aims through his hole until 1.5 yd past the line.
  - **After that:** he runs like any ball carrier (open-field run).
  - **Throughout:** he curves around anyone within 2 m ahead and 1 m either side.
- **Second level:**
  - **Center:** climbs to the declared Mike (section 16, *Run blocking off the Mike*).
  - **Receivers:** stalk-block the nearest defender, between him and the ball.
  - **Walled off:** a back-seven defender with a blocker within 1.15 m, on the ball side, is
    walled off. Only after the handoff, except a pickup's block (from the snap).
  - **Shed roll** (once): never gets off with chance 0.08 - 0.15 x (block shedding - 0.75); otherwise
    sheds after 0.5-1.5 s (T: at 0.3-1.0 only 8% of carries went 10+, NFL 9-13).
  - **While walled:** 40% drive.
  - **Finishing and blocking in space** (#89 T2-26/27): a blocker's **hustle** finishes the block - the run
    block's late shed (section 16) comes x (1 + 1.0 x (hustle - 0.75)) later and a wall's shed (above) x (1 + 0.8 x
    (hustle - 0.75)), at least x0.5: he keeps driving his feet. A receiver's wall reads his **blocking in space**:
    the defender's drive while walled 0.4 - 0.6 x (blocking - 0.6) (0.15-0.7), the hold on his reach 0.45 + 0.5 x
    (blocking - 0.6) (0.15-0.75), the shed x (1 + (blocking - 0.6)) and never off + 0.15 x (blocking - 0.6). 0.6
    is the sim's default blocking in space, so a default player plays as before. Measured (every designed run,
    Cover 1 / 2 / 3): the line's hustle 40 / 75 / 99: 4.46 / 4.67 / 4.78 yards a carry; the receivers' blocking in
    space 30 / 95: 4.56 / 4.87. The bubble screen doesn't move with it (1.33 / 1.34 / 1.34 yards an attempt at
    30 / 60 / 95, and low: a finding to look at - its stalkers seldom wall the man who makes the tackle).
- **A defender still in a block** (lineman or walled) can't square up and tackle. He gets one
  reach per pass of the back, when the back comes within 0.6 m of touching him (reset once the
  back is 1.4 m away).
  - **Chance:** 0.1 + 0.35 x (1 - hold) + 0.3 x (tackling - 0.5), plus 0.2 if the back passes
    on the side away from the blocker; between 2% and 75%.
  - **Hold:** for a lineman, 0.6 + half the technique difference + half the strength difference
    (blocker minus defender), kept between 0 and 1; a stalk block holds at 0.45.
  - **The attempt:** an arm tackle at best (no wrap), with 15% more miss chance.

## 18. Tackling

`ContactSystem` (contact.cpp). T against NFL missed-tackle and yards-after-contact rates.
- **Pursuit:** intercept course from where the carrier was seen
  3 + 8 x (1 - pursuit) ticks ago, leading at most 1.5 s. Pursuit is the player's own pursuit
  rating (linebackers, DBs and linemen alike).
- **Breaking down:** decided once per play, chance 0.35 + 0.65 x tackling - 0.3 x (aggression - 0.5) (Rob
  2026-12-05: aggression is the chance to come in hot; 0.69 at aggression 100 and tackling 75, 0.99 at 0). A tackler who
  breaks down chops his feet from 3.5 m out when the carrier is heading at him (60-100% speed), and arrives **under
  control** when he's squarely in front (below).
- **Attempt range:** within 0.9 m of touching. Beyond 0.45 m it's a lunge.
- **The carrier's and the tackler's shares** (#34 step 3, section 31): below, every term in the
  tackler's tackling is x1.3, around 75, so even ratings play the same ("k" = 1.3). The carrier's
  terms ("c") are back to full, c = 1 (#34 the back, Rob 2026-11-21: step 3's 0.4 flattened every
  carrier, returners too).
- **Miss chance:** -0.125 + c x 0.35 x (E - 0.75) - k x 0.35 x (tackling - 0.75), between
  the floor and 92% (it was -0.14 until the 2026-12-05 re-centre, below), with these added. **E** is the move he's
  making: the juke he threw, the spin while he's spinning, else 0.75 - **no move, no juke** (Rob 2026-12-05; until
  then every attempt read the juke its situation called for, moving or not). **The floor** (#89 13-15)
  moves with the two men: 2% + 0.1 x (c x (E - 0.75) - k x (tackling - 0.75)), kept 0.5%-6% (2% at even
  ratings). **The jukes apart** (#89 T3-32) - the juke the situation calls for:
  - a tackler going low: **hurdle**. Whether he goes low is rolled once a play from his willingness (0.5 - (willingness
    - 30) / 40: half the time at 30, always at 10, never from 50; Rob 2026-12-05 - it was his willingness under 30,
    a tendency the carrier couldn't see);
  - one from the side or behind (more than 60 degrees off the carrier's heading): **stop and go**, letting him
    overrun it;
  - one in front, the carrier under 6 m/s: **jump cut**; at speed: **dead leg**.

  **Moves are chosen** (Rob 2026-12-05): the AI carrier throws the juke the tackler calls for with chance 0.45 + 0.5 x
  **vision** (0.83 at 75, 0.93 at 95, 0.73 at 55); misread, one of the other three - it reads its own rating and
  keeps 0.4 of the juke's bonus. The human carrier gets the right one for now (planned: a button for each move,
  details to come). The AI makes a move each tick a tackler closes inside 2.8 m with chance 0.08 in front (the mix
  below), and from the side or behind - only when that man is gaining over 1.5 m/s inside 2 m, so the move has upside
  - with chance 0.04: the juke (stop and go, by vision) 75%, the spin 25%. Unsent, each juke is elusiveness (as
  before).

  **The juke chance** (Rob 2026-12-05: "backs and WRs should juke whenever they see the chance"): a back or wide
  receiver with the ball (not the QB, a tight end or the fullback) gets one look at each tackler's approach, about 0.2 s
  before the man can strike: past the line of scrimmage (behind it the run's own cuts steer him), one free tackler
  closing in front, nobody else free within 3 m of him - that's a chance. He **sees** it with chance 0.4 + 0.6 x
  vision (0.85 at 75, 0.97 at 95, 0.73 at 55) and jukes; a power runner takes the man on instead with chance (seeks
  contact - 50) / 50 (never at 50 and under, 0.6 at 80, always at 100): the stiff arm 2/3, the truck 1/3. A **false chance** (a second man inside 3 m)
  fools a poor reader: he jukes into it with chance 1.6 x (0.75 - vision) - 0.72 at 30, none from 75 up. The juke's
  cut goes downhill now (sideways 1, forward 1; it was forward 0.35 - with the juke chance that cost 0.16 yards a
  carry) and makes a man under control miss 0.2 more (was 0.12). Kick returners stay on the old mix for now: with the
  juke chance kickoffs came back to the 36 instead of the 27 (coverage arrives flat out, every man a chance), to be
  tuned with returns. Management still sends elusiveness as the five's average, read for a
  kick returner's danger and the back's quality. Measured: the jukes' worth is in the rework's Measured entry below (with no move, no juke and before the juke chance
  they were worth under 0.1 yards a carry from 40 to 99; with it, 0.45, as when every tackle read them). The jump cut moves nothing: a tackler near the line arrives under control
  and the miss chance sits at its 2% floor, so how elusive the carrier is doesn't show. Its natural home is the cut in
  the hole, with the movement ratings (#89 13-15): since then the floor moves with the juke (above), and once agility
  is sent the jump cut reads jump cut + (agility - 75) / 2 (agility against his position, section 39). Measured at
  +20 for one back over 4,000 games, both still move his yards a carry by under 0.03 (t under 1): the jump cut decides
  few tackles.
- **Which juke it was** (animation step 3, 2026-11-25): the juke under way keeps the situation it was picked for
  (`ContactSystem::juke_kind()`: dead leg, jump cut, hurdle, stop and go), so the game can show a hurdle as a jump.
  It's a read-out only: the same choice as above, picked once as the juke starts, and nothing in the sim reads it.

  | Situation | Added to the miss chance |
  |---|---|
  | Out of control | +0.08 x his recognition's cost (below) |
  | Closing over 6 m/s | +0.05 |
  | Juke in front (from the side or behind: the stop and go only) | (+0.2 under control, +0.2 + 0.33 x the recognition cost out of control; 0.12 before the juke chance) x (1 + 3 x (the juke - 0.75)), within x0.1-2 (x1.6 at 95, x0.4 at 55); the wrong juke x0.4 |
  | Spin | +0.12 |
  | Stiff-arm in front | +0.10 x sa (below) |
  | Carrier's dive (for the line) | -0.10 |
  | Lunge | +0.22 per m |
  | From a block | +0.15 |
  | The tackler's dive | +0.05 (on top of the lunge) |
  | The tackle he went for | big hit +0.05, wrap-up -0.05 |

  **Under control** (Rob 2026-12-05): slower than 75% of his sprint, closing under 3 m/s, or he broke down and is
  squarely in front (it was only the first two - head-on, nearly every tackler counted as out of control, so
  breaking down decided little). **What arriving out of control costs** is his **play recognition**: x clamp(1 + 2.5
  x (0.75 - recognition), 0.3, 1.7) - x0.5 at 95, x1.5 at 55. (Aggression no longer adds misses: it was +-0.04 at 100
  / 0.) **Hit or wrap picks the tackle** (Rob 2026-12-05): each attempt he goes for the big hit with chance hit or
  wrap / 100, else the wrap-up; the type carries the odds - the old ends: big hit +0.05 misses, -0.10 wraps, a big
  hit's fumble chance x1.8; wrap-up -0.05, +0.10, x0.2. Out of a block or on a dive it's neither. His tackling decides
  how well he executes either.

  A miss leaves him 36 ticks to recover.
- **The AI dive** (Rob 2026-12-05; the user's is rulebook 38): the tackler lays out within 2 m of touching
  (`kDiveReach`). **Changed 2026-12-09 (player capsules Part 4): the geometry decides.** At launch he aims at the
  carrier's spot when he'd get there, turned at most 15 degrees from where he's going, plus an aim error (sd 0.12 rad,
  about 7 degrees, x(1 + 0.75 - tackling), within x0.5-1.6); he flies 0.5 s at his speed (at least 3 m/s), tipping
  flat. If his hands reach the carrier in flight (a tackle attempt's reach, plus his arm over the average) the tackle
  roll decides it - never a wrap (at the ankles, an arm tackle whose trip roll is 0.25 lower); else he lands flat
  where the flight ends. A carrier who cuts, stops or speeds up mid-dive makes him miss; one who runs into the path is
  hit. The old extra 0.05 miss is gone. The report splits dives by whether the carrier cut (`dive_cut`,
  `dive_cut_hits`). Starting values, the aim error to be calibrated at the final tuning to today's hit rate against a
  straight runner; measured at batch end.
  - **His last chance:** the nearest free tackler to the carrier, the carrier in full flight (over 6 m/s), running
    away from him (over 3 m/s straight away) and he isn't gaining - or the carrier inside 5 yd of the goal line and
    he isn't squarely in front. One look: he dives with chance 0.12 + 0.6 x (recognition - 0.75) + 0.4 x
    (aggression - 0.5), within 0.05-0.9.
  - **Misjudged:** still gaining, once an approach: 0.003 + 0.2 x (0.75 - recognition, if under) + 0.08 x
    (aggression - 0.5), within 0-0.2.
  - Never the user's tackler (`ContactSystem::set_human`, every tick of user defence): he dives with the button.
  - Measured (test): a chase he's losing, 300 each - recognition 95 and aggression 90 dive 115 times (105 got hands
    on him), 40 and 10 12; the pursuit drill (a chaser who'll catch him), misjudged dives 16 / 20 in 400.
- **Measured** (the rework with the juke chance, against the old tackling on the same tree, Rob 2026-12-05):
  `tune --qbstats 300`: 7.07 yards an attempt (6.97 before), designed runs 4.66 yards a carry (4.45), yards before
  contact 2.55 (2.69), tackles missed 9.6% of attempts (5.4%), forced fumbles 0.85 a game (1.02), AI dives 2.3 a
  team-game (80% got hands on him), carrier moves 36.8 a team-game (25.5), AI jukes 24.3 (19% the wrong one), tackles
  tried into a live juke 11.9, juke chances 13.9 (84% seen). The card (`--game 400`): 21.6 points a team-game (21.1),
  3rd-down conversions 38.9%, 4.15 yards a carry (3.94), kickoffs returned to the 27.6, lost fumbles 0.33 (0.40).
  Paired (75 -> 95): the five jukes +0.72 points a game (t 3.8; +0.25 yards a play) - before the juke chance unclear,
  under 0.3; vision unclear in the paired mix, +0.45 yards a carry on zone runs (test: vision 30 / 99, 4.03 / 4.48). Tests:
  one man head on, a juker jukes 263 times in 300 reps (the old mix 43); vision 30 sees 60% of his chances and jukes
  159 times into a second man, 99 sees 99% and never does. Slow tests: all four jukes 40 / 99 4.48 / 4.94 yards a
  carry, dead leg 4.48 / 4.94, stop and go 4.73 / 4.71 (the side moves that call for it are rare); a busted fit +0.10
  (the back jukes the lone man it leaves); the returns coach +0.39 on kickoffs (+0.57 before: the AI's dive catches a
  returner his lanes sprang).
  40 and 99 is tackled identically; a human's juke at 2.6 m makes a head-on tackler miss 0.5% at jukes 40, 27% at
  99; wrong jukes 37% at vision 30, 7% at 99; with a juke thrown at a head-on tackler, misses 12% patient
  (recognition 40), 30% aggressive (40), 16% aggressive (95). The re-centre: the base -0.14 -> -0.125; AI dives
  were first 8 a team-game and cost 0.45 yards a carry, before the last-chance and nearest-man rules.
- **Wrap or arm tackle:** wrap chance 0.65 + k x 0.5 x (tackling - 0.75) - c x 0.3 x (break tackle -
  0.75), between 5% and 95% (it was 0.5 + 0.5 x tackling - 0.3 x break tackle), adjusted:

  | Situation | Wrap chance |
  |---|---|
  | From the side | +0.1 |
  | From behind | -0.05 |
  | Stiff-arm | -0.25 x sa |
  | Spin | -0.2 |
  | Truck | -0.15 x carrier mass / tackler mass x (0.25 + leg drive) |
- **The grip** is a spring between them:
  - **Wrap:** stiffness 20000, breaks at 2700 + 2800 x tackling N.
  - **Arm:** stiffness 10000, breaks at 1600 + 1200 x tackling N.
- **The collision:** velocities pulled toward their shared momentum: 0.45 + 0.3 x hit power on
  a wrap, 0.3 on an arm tackle.
- **Big hit:** a wrap closing over 4 m/s. Fumble chance
  (0.003 + 0.02 x (1 - ball security)) x closing speed / 6 x (0.6 + 0.8 x hit power). The
  nearest player recovers.
- **Carrier:**
  - **Strength:** base x (1.1375 + c x 0.25 x (leg drive - 0.75)) and drive x (1.1 + c x 0.2 x
    (leg drive - 0.75)) (it was 0.95 + 0.25 x / 0.95 + 0.2 x break tackle). The truck move: drive 1.2 + 0.3 x leg
    drive, base 1.2 + 0.4 x leg drive.
  - **Juke:** the stick sideways 1, forward 1 (forward 0.35 until the juke chance, 2026-12-05); drive 2.35 + c x
    (elusiveness - 0.75), traction 1.675 + c x 0.5 x (elusiveness - 0.75) while it's active (it was 1.6 + elusiveness, 1.3 + 0.5 x elusiveness). Elusiveness here is the juke he
    threw (#89 T3-32; the AI's read by vision, above).
    Each tackler wrapped on him cuts his base to 72%.
  - **Spin out of an arm tackle:** chance 0.3 + c x 0.5 x (spin - 0.75) - k x 0.5 x (tackling -
    0.75), between 5% and 80%.
  - **Stiff-arm:** shoves tacklers in front within 1.6 m, with 900 + 900 x stiff arm N.
  - **The power moves apart** (#89 T2-25): **break tackle** keeps the wrap chance and the grips (it breaks the
    off-centre and arm tackles); **leg drive** (the card's, the sim's old trucking) is the legs churning through
    contact, the truck move and the pile; **stiff arm** is the stiff-arm's shove, and its miss and wrap help x sa =
    1 + 1.5 x (stiff arm - 0.75), at least 0.2. Unsent, stiff arm and the churn play as break tackle and the pile
    as trucking (sa = 1), as before. Measured (the back, every designed run, seeks contact 80): yards a carry 4.67
    at leg drive 40, 5.13 at 99; stiff arm 4.99 / 5.15; break tackle 4.79 / 5.23 (base 5.06).
- **Down:** knocked down by physics (balance), or forward progress: wrapped and under 1 m/s for
  0.75 s.
- **Grips resolve** (Rob 2026-11-18; T): a tackle doesn't drag on.
  - **Arm tackle:** 0.5 s after the grip he's pulled down with chance 0.72 + k x 0.3 x (tackling -
    0.75) - c x 0.3 x (break tackle - 0.75), +0.2 with another tackler on him; otherwise he tears free (the tackler 0.5 s
    to recover). (T: held until physics or a pile settled it, a receiver caught deep dragged an
    arm tackle from behind 10-15 yards; at 0.55 he tore free 45% of the time.)
  - **Wrap:** 0.6 s on, down with chance 0.75 + k x 0.3 x (tackling - 0.75) - c x 0.3 x (break
    tackle - 0.75), +0.15 with
    another tackler on him; else rolled again every 0.4 s.
  - **Balance** (Rob 2026-11-18): the wrap's chance - c x 0.35 x (balance - 0.75), the arm
    tackle's - c x 0.3 x (balance - 0.75): he keeps his feet and keeps driving. (Trucking's push on
    the pile, below, is unchanged by step 3.)
  - Measured: yards after the first tackle attempt - deep catches (20+) 8.9 -> 6.8-8.2, short
    catches 2.6 -> 2.3, designed runs 2.47 -> 2.43. The open-field tackling tuner is unchanged
    within noise.
- **Falling forward** (Rob 2026-11-18; `ContactSystem::finish_fall`): the spot is the ball, not
  his hips. The tackle is a collision:
  - **The pile, measured the tick he goes down** (Rob 2026-11-19: "if two people tackle him he
    shouldn't be able to fall forward"): his downfield momentum, weight x speed x (1 + 0.6 x
    (trucking - 0.75)), plus everyone still holding him: each adds his weight and his own downfield
    momentum - moving upfield into him, x the drive 0.6 + 0.4 x hit power + 0.4 x (willingness -
    0.5); from behind or the side he's carried along. A holder who isn't behind him (more than
    0.3 m back and moving downfield) also drives his legs: 2 m/s x (drive - 0.7) of his weight
    against the pile. Its speed is momentum / weight. If nobody holds him any more (a big hit
    knocked him down, a grip tore), the collision as it was when they grabbed him.
  - **Gang tackle:** two or more holding him, at least one not behind him - the fall past the
    0.3 m is cut to 0.4 of it (T: a quarter took 3rd-and-1-2 runs to 65%; 0.4 keeps them at 65% in
    games with the goal-line front and the sneak, and gives back about 0.05 a carry).
  - **How well the grips stop the fall:** a wrap 0.3 + 0.4 x tackling + 0.6 x (willingness - 0.5)
    (0 to 1; the strongest grip counts), an arm tackle 0.1.
  - **The fall:** 0.3 m (the ball is carried ahead of him) + 0.75 m per m/s of the pile's speed x
    (1 - 0.6 x the stop) x (0.6 + 0.6 x balance), at most 2 m. Stopped in a pile (forward progress)
    or downed with no grip (a dive, a shove), only the 0.3; going backward, none. (T: the first
    version - the pile at the first grip, half his own speed, 0.6 m - converted 72% of 3rd-and-1-2
    runs, 22% of them only by the fall.)
  - **Reach for it** (tendency, 0-100): if the fall leaves the ball within a yard short of the
    line to gain or the goal line, he stretches with chance 0.8 x the tendency: up to 0.5 m more,
    and the ball comes out with chance 0.004 + 0.016 x (1 - ball security).
  - New ratings (design 02's list): **trucking** and **balance** (carriers, default 75);
    tendencies **reach for it** (carriers) and **willingness** (tacklers: square and head-on <->
    at the ankles), default 50; defensive linemen tackle at willingness 60, with their **tackling** (#92, Rob
    2026-12-02; technique until it's sent) and strength as hit power. Yards a carry against four rushers at
    tackling 40 / 99: 5.2 / 4.0 (test).
  - Measured (T, designed runs from 11 personnel, all coverages): yards after the first tackle
    attempt 2.07 before falling forward, 2.3 now (NFL ~2.9); the fall 0.8 yd - 0.89 with one
    tackler on him, 0.49 in a gang tackle. An average back (95 kg, 75s) 2.3 after contact; a power
    back (108 kg, trucking 95, balance 90) 2.75; a scat back (86 kg, trucking 45, balance 60) 2.05.
    Trucking 40 -> 99 adds 0.14 yd to the fall, balance 40 -> 99 0.13 yd after contact; ankle
    tacklers (willingness 5) let him fall 0.14 yd further than square hitters (willingness and hit
    power 95). On 3rd and 2 a back who always reaches converts 65% against 62%. Run tuner (call
    mix, all coverages) 4.49 a carry.
  - 400 games: 3.93 yards a carry (3.69 with no fall, 4.20 with the first version), 21.8 points,
    first downs 18.6, touchdowns 2.47, punts 3.65; passes 7.56 yards an attempt; 3rd downs 41.9%
    (3rd-and-1-2 64.7%, NFL 63; 3-6 52.2%, NFL 47 - passes, not the fall).
  - Presentation: falling forward past the ball's 0.3 m carry, the tackled carrier's ragdoll goes
    downfield at least 1.5 + 1.5 m/s per m of fall (keeping the hit's sideways speed); otherwise as
    below.
- **The hit drives the pile** (Rob 2026-11-29: "when a player is hit he falls straight down, he is not
  pushed in the direction of the tackle's momentum"; `ContactSystem::attempt`, `tackler_inputs`; T):
  - **The shock:** a wrap closing faster than 3 m/s takes the carrier's legs for a moment: shock
    (closing - 3) / 5 (at most 1) x (0.4 + 0.6 x hit power) x (1.2 - 0.6 x balance); his drive x
    (1 - shock), easing back to full over 0.4 s. (An arm tackle doesn't.)
  - **Driving through:** a tackler with hold of him drives along the line he hit on, turned back
    toward the line of scrimmage: head-on straight back, from the side back and across, so the pile
    goes where the hit sent it. From behind he sits back and rides him down, as before. (Before: every
    tackler sat back toward the line of scrimmage, so a hit from the side lost its sideways push and
    every pile stalled where they met.)
  - **Forward progress** (NFL rule): the ball is spotted at least at the furthest point he reached
    while a defender had hold of him; driven back, he gets those yards back (`ContactStats::
    driven_back`). Falling forward past it still counts (above).
  - T (one head-on tackler, 12 reps): the pile at the fall 0.2-1.1 m/s before, now 0.6-2.1 m/s,
    backward or across. 400 drill reps a layout: yards after contact 3.40 -> 3.17, missed + broken
    28.9 -> 27.5%. 1000 games: 4.07 -> 3.99 yards a carry (NFL 4.2-4.6, short before and after),
    3rd-and-1-2 65.9 -> 66.5% (NFL 63), points 23.3 -> 23.1. Drill test (200 head-on reps): hit
    power 99 drives him back on 86% of wraps, 10 on 65%; from an angle 63% go down knocked across.
- **Falling with the hit** (Rob 2026-11-29: "when a player is hit he falls straight down, he is not
  pushed in the direction of the tackle's momentum"; `World::fall_momentum`; presentation only): the
  tick anyone goes down - tackled, knocked over by a block or a shove, a dive - the sim records the
  way he was going: his momentum plus that of everyone holding him at that moment, over their weight
  (a heavier man coming the other way drives him back; caught from behind he goes on downfield; hit
  from the side he goes sideways). The sim stops him where he fell, and the ball is spotted by
  forward progress (above): this sets how the fall is drawn; the pile's motion before it is the
  sim's (the hit drives the pile, above).
  **Changed 2026-12-09 (player capsules, Part 2; proposals/player-capsules.md):** the sim no longer stops him where
  he fell. His body **slides on with that momentum, in any direction**, braked at 28 m/s² (today's stopping feel: a
  sprint of 8 m/s stops in about 1.1 m) and is an obstacle where it lies. The ball is still spotted from **where he
  went down** (`Body::fell_at` / `spot()`: forward progress, the fall forward and the reach, above), never where his
  body slides to; a carrier down untouched and touched later is spotted where he lies when touched. Measured at
  batch end.
- **Every player a capsule** (2026-12-09, player capsules Part 1; proposals/player-capsules.md): each body is a
  capsule with a tilt, as long as his height (management's card; unsent: 73 in for a skill player, 75 for a QB, 76.5
  for a lineman), as wide as his shoulders (unsent: 20 in at 100 kg, an inch more a 25 kg), 11 in thick lying flat
  (an inch more a 30 kg). Standing (tilt 0) his shadow on the turf is exactly his old circle (radius 0.33 skill, 0.35
  QB, 0.4 lineman). Going down he tips flat over 0.45 s along the way he fell (hips at his position, head that way),
  and his shadow becomes his whole length; two men on the ground overlap (a body stack). He gets up where his hips
  are. Starting values, tunable (Ball Carrying and Tackling, Person Bible).
- **Width while standing** (2026-12-09, player capsules, review 1 M6; marked for tuning, measured at batch end): the
  upright circle by position group, for space only - linemen x1.1 (0.44 m), wide receivers, corners and nickels x0.95
  (0.31 m), everyone else as before. Every contact decision (reaching, grabbing, sacking, blocking) uses the one
  contact size, 0.35 m. Measured alone (40 games, `tune --game 40` vs `--no-width`): 4.44 vs 4.29 yards a carry,
  1.76 vs 1.59 sacks, completions 48.0% vs 47.5%. Per-player width waits for the Person Bible.
- **Stepping over bodies, body stacks, the hurdle** (2026-12-09, player capsules Part 3; starting values, Ball Carrying
  and Tackling rules them; measured at batch end). One man lying flat is below a knee (his thickness, about 11 in,
  under the knee, 0.28 x height): everyone - runners, pursuers, blockers, rushers, receivers, the QB - steps over him.
  While his feet cross it he's held to 2/3 of his top speed, cuts and turns half as sharply, and a new crossing may
  trip him: 2% x (speed / top)^2, x(1 + 2 x (0.75 - balance)) and x(2 - change of direction), a trip a stumble, a
  fall one time in four. Two or more lying across each other are a body stack, above the knee: a wall - he bumps off
  it, loses the speed into it, keeps the speed along it, and the AI carrier steers around one ahead. A man still
  falling or getting up is an ordinary player. **The hurdle:** a carrier with a single body square in his path within
  1.5 m (the AI above 3/4 of his top speed; the human on either juke button, until #178's hurdle button) is in the air
  0.4 s: no slowing, no trip, no stumble; a tackle attempt on him then reads his break tackle halved. A body stack
  can't be hurdled. **Down by contact:** a trip that stays a stumble isn't down; tripping over a defender and falling
  counts as the defender's touch; over his own man, down only if a defender touches him (rulebook 7's rule).
- **Out of bounds by a landed part** (Part 2, review 2 S5): out when a part of him touches the ground out of bounds -
  his feet standing, any part of him lying flat (not his shadow passing over the line as he falls). Down in bounds
  first, he stays down in bounds when his body slides out.
- **The QB slide** (Part 2): the AI QB's slide lays his capsule out feet first along his run, sliding on; down where it
  started (the rule as before).
- **One contact size for everyone** (Rob 2026-12-09, player capsules review 2 S1: size gives no edge in contact):
  every contact decision measures from centre to centre less two **0.35 m** contact radii, whatever his circle: the
  tackle attempt's reach and the juke's look, a lunge from the edge of reach, the dive's range and "is a teammate
  closer", a blocked defender's free arm, who is touching a carrier on the ground (any part of a carrier lying flat),
  the free rusher's sack reach, and the user's dives. Linemen's circles are 0.4 m, so a lineman's sack and tackle
  reach is about 2 in shorter than before; a skill player's (0.33) about an inch longer. Block engagement was already centre to
  centre (unchanged). Measured at batch end.
  *Carried through the hit (Unreal, presentation only; Rob 2026-11-30: "a complete and blatant stop of
  momentum").* The sim takes about half the carrier's speed on the tick he's grabbed (the collision)
  and has him down about 0.2 s later, so drawn as the sim has him, a sprinting back stopped dead. From
  the grab on - held, in a tackle clip, or going down - his drawn body's speed only comes down at
  28 m/s² (a full sprint of 8 m/s to nothing in 0.29 s, about 1.1 m), and the drawn body runs ahead of
  the sim's by the difference (at most 1.3 m; Rob 2026-11-30: 20 m/s² and 1.8 m were "a little too much movement"). Everyone holding him, and the
  tackler in the tackle clip with him, moves with him. The ragdoll starts at that speed, where the
  drawn body is; the get-up eases him back over the spot the sim has him. A man who's up and free
  closes any gap as he moves (half his speed goes into it, at least 0.25 m/s), never by sliding back
  standing still. (Before: the drawn body was always on the sim's, so the run stopped on the grab and
  only the fall's own momentum, mostly spent by then, carried him.)
  *The tackle clip starts at the grab* (Rob 2026-11-30: "they slow down and wander for a second then
  the animation kicks in"): while the carrier is held, a copy of the play runs on up to 1.5 s to see
  when the sim puts him down, and the two-man tackle clip starts on the grab, paced (0.7-1.4x) so its
  fall lands on the sim's. A struggle longer than the slowest pace covers plays the hit at full pace,
  then holds the two wrapped up (0.12x) until the fall is close enough to pace. (Before: the game waited
  until the fall was within about 0.8 s, and the tackle drill had no look-ahead at all, so there the
  clip only started once he was down.) T, tackle drill in slow motion, 7 reps: every clip started at
  the grab, none at the fall.
  *Pace* (Rob 2026-11-30: "is the animation slow compared to the running?"): the tackle clips were
  recorded at a jog, the tackler at about 3.9 m/s into a man standing still. So the carrier's own run
  fades into his half over the lead-in and reaches it at the hit, instead of his legs stopping into
  the clip's standing pose. Once he's down, the rest of the clip plays at his drawn speed over 4.5 m/s,
  between 1.2x and 1.7x. Each player's team circle stays under his drawn body (under his hips in a tackle
  clip, a fall, on the ground and getting up), not on the sim's spot.
  *The hit's push* (Rob 2026-11-30: "the player being hit still isn't pushed anywhere, he falls straight
  down, even though the defender is flying in"): from the hit on, each half of the tackle clip moves
  as the recording does, on top of the sim's spot and the run's carry. The man hit is driven about 0.85 m
  (0.6 of the recording's 1.4 m, Rob: "a little too much movement") the way the tackler was going as he
  got hold: the recording's push is turned from its tackler's run-in to the game's tackler's direction. The tackler travels with him, plus a quarter of his own recorded travel
  past him (Rob 2026-11-30: "the tackler goes right through the ball carrier, not slowing down at all
  through contact": the recordings' tackler flies about 2 m past a man standing still), so he lands on
  him, not beyond him.
  *Which side he's hit from*: the tackle clip (front, back, left, right) is picked from the way the
  tackler was coming as he got hold, not from where he stands then (by then the sim has squared the two up,
  so he nearly always stood in front, and every tackle played the front clip); if that clip can't be lined
  up from where the two are, the side he stands on.
  *Tackle variants* (Rob 2026-11-30; `art/tackle/make_tackle_variants.py`, both halves changed together): each
  of the four recorded tackles comes in six versions (24 in all). A **mirror** swaps left and right: from
  the left becomes from the right, a head-on one comes off the other shoulder. A **big hit** plays 1.3x
  faster past the hit; the man hit is driven 1.35x as far, his upper body snapping back up to 14°. A
  **drag-down** plays at 0.8x past the hit; both men travel 0.55x as far, and the man hit folds forward
  up to 10°. Then the mirrors of those two. The sim's big hits always play a big-hit version, its arm
  tackles a drag-down; every other tackle plays the original or its mirror, by chance (seeded per game,
  passing over the last three picks). Only versions that can be lined up from where the two are drawn
  are picked: a mirror puts the tackler on the other shoulder, so of the pair, the one on his side.
  *Down together* (Rob 2026-11-30: "the end of the tackle animation the player immediately is standing
  again but should remain on the ground"): a tackler whose half of the clip goes down, with the man he
  tackled down, stays down when the clip ends even though the sim has him on his feet (the play's
  over). He lies limp for 1 s, then gets up. A limp body slides freely for the fall itself (0.25 s),
  then the turf damps it (speed down by about 1/e every 0.25 s: from 5 m/s, about 1.2 m more). (Rob:
  "limp bodies carry speed too long"; before, they slid on for several metres.) When the clip
  hands him to the ragdoll, he goes limp still moving at the push's speed as well as the run's. A man
  the sim keeps on his feet stays where the push left him as the clip blends out, and closes the gap as
  he moves, like the run's carry (Rob 2026-11-30, "heads and arms glitching": sliding the push back
  out in 0.2 s spun a diving tackler 2-3 m backward). (Before: the clips' own movement was
  thrown away, so the hit looked like a fall on the spot.) T, one AI game (71 tackled carriers): going on downfield 36, driven
  back 21, knocked sideways 46, a dead stop none.
- **AI carrier moves:** a tackler closing in front within 2.8 m gives an 8% chance per tick of a
  move: juke 45%, spin 10%, stiff-arm 30%, truck 15%, the same for every carrier, so each rating
  only helps its own moves (#34 the back, T). (It was a switch - elusiveness at least break tackle:
  juke 60%, spin 15%, stiff-arm 25%; else truck 45%, stiff-arm 40%, juke 15% - and at even ratings
  the power mix ran 0.28 yd a carry better: lowering a back's elusiveness by one point gained 0.8
  points a game. Juke 50% / truck 10% made the back's value flat at the top; truck 30% / stiff-arm
  30% ran 11 personnel 0.85 yd a carry over 12 against Cover 3.) He dives for the goal line when he can get there: within 1.3 m of it (a 0.2 s
  lunge and the ball ahead of him), going forward faster than 1 m/s, a tackler within 3 m (Rob
  2026-11-19; T: from 2.5 m out, at the 1 he dove behind his own line into the pile - runs from
  the 1 scored 20% and lost yards 30-47%).
- **The touchdown** (Rob 2026-11-19): the ball breaking the plane - on his feet the ball is 0.3 m
  ahead of his hips while he's going forward; tackled, his fall (above) counts. (T: his hips had to
  cross, and a fall that carried the ball over was spotted on the goal line with no score.) Runs
  from the 1 (12 personnel, 4 coverages): scored 71%, lost yards 21%; from the 2 56-65%; NFL from
  the 1 about 55-60%.
- **Down by contact** (Rob 2026-11-29: "the play shouldn't end until I am touched by a defender even if I
  dive"; NFL rule): a ball carrier on the ground is down only if a defender put him there. At the moment he goes
  down he's down if a defender has hold of him, had hold of him in the last 0.5 s, stopped his forward progress, or
  is touching him (the gap between their bodies 0.15 m or less). Otherwise - a dive in the open, tripping over his
  own blocker - he lies there and the play goes on: he's down where a defender comes within 0.5 m of him on the
  ground (that defender gets the tackle), or he gets up after 1.5 s (every body's get-up time) and plays on. Nobody
  tries to tackle a man on the ground; the touch is enough. (Before, the dive ended the run where he landed,
  touched or not.) Measured: diving at a tackler 1.8 m away he was down where he landed on 18 of 20 (the tackler
  got hands on him in the dive); runs from the 1 score 70% (lost yards 21%), as before; 400 games: points 22.7,
  yards a carry 4.09, completion 66.0%, against 22.5, 4.04 and 66.3% in 1000 games before.
- **Human carrier controls** (Rob, 2026-11-17): right stick left / right jukes to the runner's
  left / right, right stick up trucks (keyboard Z / C, V); A stiff-arm, B spin, X dive. He jogs
  (his cruising speed, 1.5 m/s under his sprint) unless RT (Shift) is held; AI carriers always
  sprint. In the sim
  they are input bits (`kButtonJukeLeft`, `kButtonJukeRight`, `kButtonTruck`; A/B/X as
  primary/secondary/tertiary), so replays stay exact.

### #184 groups C and D: body contact and carrying the ball (capsules build, 2026-12-09)

Built from the Locked rulings in `docs/design/proposals/184-code-changes.md`; every number marked for the final tuning
(measured at batch end). Ratings at 99 / 75 / 50 / 30 run straight between those points and carry on past them - no
flat tops, no zero floors.

- **Balance sets every body's base** (items 18, 22): base = 0.6 + 0.9 x balance / 100 (1.05 at 50, 1.49 at 99), for
  skill players, QBs and linemen alike (was 0.8 + 0.5 x balance, linemen only), so a 99 out-stays a 50 across a
  typical weight gap.
- **Staying up while held is balance's alone** (item 19): the wrap's knock-down roll -0.65 x (balance - 0.75), the
  arm tackle's -0.6 x (balance - 0.75); break tackle left both (it owns tearing free, below). The QB sneak reads his own
  balance (item 21; was a fixed 80).
- **Strength is the push with hands on** (item 23): with a hand on him or his on a man, his top push is weight x 8.75 x
  (1 + 0.6 x (strength - 0.75)) N (875 N for a 100 kg 75); running free, the old push. The stand-ins went: a
  linebacker or safety takes on a block with his own strength, shedding and anchor (was 15 under), the back picking
  up a rusher with his own strength, a lineman tackling with his hit power.
- **Strength scales the moment, never wins it alone** (item 24): in the run-block engagement, the double team, the
  release, the pulling guard and the blocked defender, each man's technique (or shedding) x (1 + 1.33 x (strength -
  0.75)), the edge 0.5 x the difference (at 75 the old spread). (Was half technique, half strength added.)
- **The collision at the engagement** (item 25): +0.1 x (the rusher's momentum into the blocker - the blocker's into
  him) / their weight, per m/s - a climbing guard beats a standing linebacker; a linebacker filling downhill stops the
  guard in the hole.
- **No squeeze on strength** (item 26): the line's rating squeeze no longer touches strength.
- **Tearing out of an arm tackle** (item 122): a tear-free roll first - 50 / 30 / 18 / 10% at 99 / 75 / 50 / 30 break
  tackle x the tackler's top-heavy tackling (x0.40 / 1.0 / 1.3 / 1.6) x0.5 with a second tackler on him - else
  balance's knock-down roll; neither, he's still held and it's rolled again 0.5 s on. **Out of a wrap** (item 123, new):
  6 / 3 / 1.5 / 0.5% at each wrap roll, same scale.
- **Momentum and time with the ball** (item 124): tearing free and break tackle's wrap-to-arm term x (0.25 + 0.75 x
  min(1, speed / (0.55 x top speed))) x (0.4 + 0.6 x min(1, time with the ball / 0.6 s)).
- **Tackle attempts in space and in traffic** (item 125): counted apart (traffic: another defender within about 3
  yd, or the ball caught under 0.3 s ago).
- **The pile push** (items 126-127): while held he keeps pushing - 0.5 m/s of pile speed x his strength x leg drive
  (even at 75 against one tackler of drive 0.9), against each holder's strength x drive x weight; the pile's leg-drive
  factor is steeper, 1.2 (x1.29 / 1.0 / 0.70 / 0.46 at 99 / 75 / 50 / 30; was 0.6).
- **The stiff arm** (items 130-133): one factor, 1 + 1.5 x (stiff arm - 0.75), drives the miss, the wrap and the
  shove; it works on a tackler up to level with him (was more than a little in front); the shove 1,575 N x (1 +
  strength - 0.75) x the factor (a 75 / 75 carrier: the old 1,575 N); its reach 1.6 m + his arm over his group's
  average; the miss and wrap help x clamp(1.4 - 0.4 x closing momentum / 400 kg m/s, 0.6, 1.4).
- **The move mix leans to his best moves** (item 134): each share (juke, spin, stiff arm, truck) x (1 + its rating -
  0.75), rescaled; seeks contact kept. The take-on (stiff arm 2/3, truck 1/3) leans by stiff arm against leg drive.
  From the side or behind: juke 0.6, spin 0.2, stiff arm 0.2 (was juke 0.75, spin 0.25), leaned the same way.
- **Vision's curves** (item 119): the back's zone key read right 92 / 84 / 72 / 60%; the lane misjudgment +-0.35 /
  0.9 / 1.5 / 2.0 m; the juke chance seen 92 / 82 / 68 / 55%; the right juke 90 / 80 / 68 / 58%; the false chance 5 /
  15 / 40 / 65%. **The returner's seams** (item 120): each coverer's spot across misjudged once a play by the lane
  spread. **After the catch** (item 121): once a play, each defender's spot (the lane spread) and closing speed (0.05
  / 0.15 / 0.25 / 0.35 s early or late) misjudged, and a man from the side or behind missed 1 / 5 / 15 / 25%.
- **Fumbles** (items 116-118): every fumble roll x the ball-security curve (about one fumble per 400 / 130 / 70 / 40
  touches at 99 / 75 / 50 / 30): the big hit, the reach and the strip sack (now against the QB's ball security).
  **The punch-out** (new): a second man getting hands on a held carrier goes for the ball half the time, 3% x the
  curve x (0.25 + his tackling).
- **The slip contest** (items 114-115): the QB slips a sack 50 / 35 / 20 / 10% at 99 / 75 / 50 / 30 break sack x the
  rusher's top-heavy tackling; pocket presence no longer adds to it (it picks what he does after). The x0.6 for a
  rusher he didn't feel comes with item 78.

## 19. Game management

Data in `Rules` (game.h); decisions in game.cpp. T.
- **Downs at the goal line** (bug fix 2026-12-12, the week 10 booth review): a carry or catch that reaches the goal line
  without a touchdown is spotted at the 1, and only the yards to the 1 count for the down. In goal to go the line to
  gain is the goal line, so such a play is the next down at the 1, never a first down (it was: a 6-yard run on second
  and goal at the 6 made first and goal at the 1). Measured at batch end.
- **Head coach** (`Team::hc`, 0-100, 50 = league average; R: 08 12.6): *aggression* shifts
  preferences (4th downs, 2-point tries; the pass rate moved to the play-caller's run <-> pass tendency,
  section 28); *game management* shifts accuracy. The league
  tables below already include an average coach's mistakes, so only a rating below 50 adds errors:
  chance 0.25 x (1 - GM)^1.5 - 0.088 (about 9% at 0, none at 50+). An error picks the conventional
  option (kick instead of going for it; the wrong side of the 2-point chart).
- **Fourth down:**
  - **Go probability** (R: 08 12.3, est.; neutral score, by ball position and yards to go):

    | Ball on | 1 | 2 | 3 | 4-5 | 6-9 | 10+ |
    |---|---|---|---|---|---|---|
    | Own 1-20 | .10 | .03 | .02 | .01 | 0 | 0 |
    | Own 21-34 | .45 | .20 | .10 | .04 | .01 | 0 |
    | Own 35-49 | .70 | .45 | .25 | .10 | .03 | .01 |
    | Opp 50-40 | .88 | .70 | .50 | .30 | .10 | .03 |
    | Opp 39-30 | .88 | .70 | .55 | .35 | .15 | .05 |
    | Opp 29-10 | .75 | .50 | .30 | .12 | .03 | .01 |
    | Opp 9-1 | .78 (T: raised from .65) | .45 | .30 | .15 | .05 | .02 |
  - **Aggression:** multiplies the odds: x2.0 at 100, x0.45 at 0.
  - **Late game:** leading in the last 5 min halves it (except 4th-and-1 near midfield); trailing
    by more than 3 late, or trailing in the last 2 min with a field goal over 55 yd, always goes.
  - **Not going:** field goal if 57 yd or shorter (line of scrimmage + 17), otherwise punt.
  - Results (200 games): 4th-and-1 go rate 72% (NFL ~71%), about 29 tries per team-season (NFL
    24-26).
- **Kneel:** leading in the 4th with the clock running, when the downs left can burn the clock
  (40 s each, minus 40 per defensive timeout).
- **Kicks** are live plays (section 24) except the onside kick:
  - **Onside:** declared by a team down 1-16 in the last 3 min of the 4th; recovered 7% (NFL 5-9%);
    ball at the 45 either way.
  - **Kickoffs:** 28% aimed through the end zone (`Rules::kickoff_deep_rate`), the rest into the
    landing zone. **Punts:** from his own 42 on (`Rules::punt_pin_from`) he aims inside the 10.
  - **Field goals and extra points** (the extra point a 33-yard kick) are kicked live from the hash
    (a third from the middle); blocked 1.2% (`Rules::fg_block_rate`) x the kick's length - x0.5 under 35 yd, every
    extra point (a short kick gets up fast; Rob 2026-12-02), x1.5 from 46 - x the block unit's leap
    (#89 T2-16): 1 + 3 x (the mean jumping reach of the defence's two best jumpers on the line - 0.75), between
    x0.4 and x2 (x1 at 75, x1.6 at 95, x0.4 at 55 and under; `kick_block_factor`). Punt blocks stay at their flat
    rate (speed off the edge, not the leap). Measured (400 AI games, even teams, with the length rule): field goals
    blocked 1.3% of 1409 (NFL about 1.5-2%; 18 blocks, within the noise - 1.7% of 2078 before the short-kick half),
    extra points 0.7% (about 0.7%; 1.4% before), punts 0.5% (about 0.4%). The 57-yard limit above and the make table in Rules (now only the
    decision's guide) stay.
- **Two-point tries** (R: 07 4.4, 08 6): the 4th-quarter chart by margin after the touchdown: go
  when down 2 or 5 or up 1, 5 or 12; down 8 at 45% (+35 points x aggression); otherwise kick (4%).
  Earlier in the game 6% of touchdowns (x(1 + 1.5a) for aggressive coaches, x(1 - 0.7a)
  conservative). The try is a real play from the 2: pass 73% (slant-flat, curl-flat, mesh, smash),
  run 27%, against Cover 1 (60%), Cover 0 or Cover 3 Match. Results: 10.5% of touchdowns, 49% made
  (NFL ~10%, ~48%).
- **Clock:** 38 s between snaps normally (with the play itself, about 41 s per running-clock
  snap; about 64 scrimmage snaps per team, NFL 60-66), 14 in a hurry-up, 39 when burning clock.
  Hurry-up: the 4th quarter's last 5 min not ahead, the 2nd quarter's last 2; burning clock: the 4th
  quarter's last 5 min ahead; otherwise the play-caller's tempo (section 28) picks the pace.
  - Out of bounds stops it only in the last 2 min of the 2nd and the last 5 min of the 4th.
  - Two-minute warning, three timeouts per half, a 10-minute overtime (two timeouts each; both teams get the ball,
    then the next score wins; still tied at its end, a tie).
  - **Playoff overtime** (2026-11-25, the UI review): a playoff game can't end tied. 15-minute periods until someone
    wins. Both teams get the ball, then the next score wins. Each pair of periods works like a half: 3 timeouts
    each, the two-minute warning in its second period, and a coin toss and a kickoff to start it (OT1, OT3, ...).
    Measured (test, 400 fast-mode games): 33 playoff overtimes, one to a second period, no ties; the same seeds as
    regular-season games: 21 overtimes, 2 ties.

## 20. Not built yet

- **Game balance** (Rob 2026-11-19; 400 games, docs/tuning-game.txt). After fronts, play-action,
  13 / 22, motion and the pass check the offense fell to 18.8 points, 3.78 a carry, 3.19 sacks,
  2.01 touchdowns. The tuning pass fixed the goal line (the ball breaking the plane, the dive only
  when it gets there, the QB sneak), the E-T stunt (11.7% sacks -> 4.4%), the pass check (heavy
  looks only), the tight end / fullback blocking defaults (72) and the gang tackle (0.4). Now:
  22.1 points, 2.51 touchdowns, 2.71 sacks, 7.30 yards a pass attempt, 3rd downs 40.0% - in range.
  Still short: 4.08 yards a carry (4.2-4.6; heavy sets 3.6-3.7, Cover 1 and Cover 4 3.4-3.5), 23.6
  carries a game (25-29), 17.6 first downs (18-21), 3rd-and-3-6 51% (47).
  - **The run game, diagnosed** (Rob 2026-11-19; T): the run tuner (11 personnel, even front, every
    coverage alike) makes 4.49 a carry, games 4.08. The gap is by coverage, not by situation: in
    the tuner, runs make 3.5 a carry against Cover 1 (the robber and the safety down: eight in the
    box) and 4.3 against Cover 4, against 5.6 against Cover 3 and 5.7 against Palms, and the call
    sheet plays Cover 1 (with and without the robber blitz) against 27% of runs. Against Cover 1 and
    Cover 4 the corners make 20-60% of the first tackles on outside zone, power and counter, 2.6-4.5
    yards downfield (they're the force: Cover 4's by the call, Cover 1's off their man's stalk
    block). From 12 personnel the back gains 1.4 yards before contact against 11's 2.0 (the base
    linebackers line up in the box) - the extra gap a tight end makes (the D gap) isn't in the
    defence's run fits, so heavy sets don't stretch it. Defensive linemen make 52-66% of first
    tackles on runs (NFL about 30% of run tackles), yet the tuner's stuff rate (16.8%) and yards
    are in range. Tried and left out: a lower late-shed rate for linemen (0.16 -> 0.10: games
    unchanged at 4.08), a longer stalk block for receivers (0.5-1.5 -> 0.7-1.8 s: +0.03 a carry,
    the 11 / 12 gap wider, the pursuit and vision rating effects weaker). Next: the D gap in run
    fits and the force against heavy sets, and Cover 1's corners off a stalk.
  - **Built and measured** (Rob 2026-11-19): the D gap stays (above, section 17). Two more were
    tried and left out: the force squeezing a yard and a half outside the tight end instead of at
    4.6 yd made runs worse (11 personnel against Cover 3 5.64 -> 5.16, Palms 5.74 -> 5.16; 12
    against Palms 5.33 -> 4.39); the corners containing - outside and 3 yd in front of the ball
    until it's past the line - against Cover 1 / 4, Palms and 2-Man was a wash (Cover 1 3.48 ->
    3.42; Palms up, Cover 4 from 12 down). 400 games: 4.10 a carry (4.08), 21.7 points, 2.43
    touchdowns, 2.77 sacks.
  - **Where it really sits:** runs against Cover 1 make 3.1-3.5 a carry, about the NFL's figure
    against eight-man boxes (about 3.5), and the call sheet plays Cover 1 against 27% of runs, near
    the NFL's rate of eight-man boxes. Against the other coverages runs are at or above the NFL's.
    So the per-look numbers look right and the game sits 0.1-0.2 low because the neutral run (the
    tuner, 4.49) is calibrated to the NFL's whole-season average, which already includes the
    loaded boxes, heavy sets and short yardage. The fix that's left is calibration - aiming the
    tuner's neutral run at about 4.7 - not a missing rule.
- **Defense:**
  - Hustle (section 2, built 2026-11-20): effort on the backside before the ball declares (today he
    plays his fit at full speed), loafing in coverage.
  - AI ball carriers always sprint (Rob, 2026-11-17: revisit). A real back throttles: patience
    behind his blocks, setting up a cut, then bursting through the hole; and he tires. Likely tied
    to vision, stamina and the run read (section 17), and to hustle on the defensive side.
  - Switch or banjo calls against crossers.
  - Opponent tendencies on the call sheet.
  - Fronts (section 16, *Fronts*; the odd front, the box shift, the twist and the front and slant
    dials built Rob 2026-11-20): the odd front's outside linebacker dropping, two stand-up rushers
    (Tite / bear looks), games by the end and the outside linebacker. Runs into the robber blitz still make about 2.6 yd: the QB flips them away from the
    robber (section 17), but nothing blocks him.
  - Gap runs (section 16): the tight-end and fullback versions (H-back kick-out, fullback lead) wait
    for personnel (Phase B). Power runs 3.9 yards per carry, trap 3.4, counter 4.3 (30% stuffed, 12% of
    carries 10+: the boom-or-bust run; NFL power about 4.0-4.3). Inside zone is stuffed only 3%
    (NFL about 17%). The end's spill / box choice is a coin flip until
    the coordinator has the dial.
  - The zone exchange (Rob 2026-11-20; placeholders until checked against real rates): 15% of
    odd-front snaps (the outside linebacker drops), 10% of fire zones, 3% of Cover 3 / 3 Match - the
    last two x the aggression dial; not with a creeper or in the two-minute drill. 400 games: 21.7
    points, 2.83 sacks a team (T: at 20% / 6%, 2.96 sacks and 20.7 points).
  - The call sheet's pressure: a Mike creeper on 10.4% of Cover 3 / 3 Match calls (26% sims x 40%
    creepers; x1.5 on 2nd down and 3rd-and-3-to-7; x the aggression dial), a Tex stunt on 18% of
    four-man rushes (x1.5 on 3rd and 7+, x1.3 in the two-minute drill, x0.5 on 1st and 10), 40% of
    them E-T (section 10); twists, mugs and the zone exchange are built (sections 3, 10). The other
    sims (drop eight, both ends dropping, a tackle dropping to the hook), overloads and the
    pressure-style dial are next (13 step 5).
  - Protections (section 10 has the menu, Rob 2026-11-20): the zone blocker's roll to an edge rusher,
    a full slide's back against a stunt, the TE chip, the pair pool
    (a blocker passing his man off), and the pre-snap hot count with sight routes (13 steps 2-5).
    Against Cover 0 a rusher still comes free on 83% of snaps (the green dog or the edge; the
    research's target is 35-55%); with the hot count and sight routes Cover 0 sacks are 9.6% (were
    13.2%; target 8-10%). The QB throws his pre-snap hot on about a fifth of the snaps he expected
    it (target 50-70%). Full games: 3.4 sacks per team (NFL 2.2-2.8) - the call sheet blitzes and
    stunts more on 3rd and long than the tuner's mix, and the QB doesn't move in the pocket yet.
  - Disguise (section 3 has the mug look, press-bail and two-high shown single-high; Rob 2026-11-20):
    a disguise-quality dial (how late the rotation shows), the safety rotation timed to the snap count,
    the mug's late landmark (2 yd shallower for 1.2 s), RatCreeper / FireEdge / Overload5 / TwoHighFire.
    800 games after all three: 21.7 points, 2.84 sacks a team (a hair over 2.8), 7.16 yards a pass.
- **Offense:**
  - More formations and personnel (tight ends, two backs).
  - Motion.
  - Screens beyond the bubble and the slip (tunnel, jailbreak, the tight-end screen), RPOs beyond the bubble tag (glance, stick, the QB run threat as a rating), sight adjustments beyond the hot throw.
  - The QB read engine (section 14) still lacks: receivers' scramble drill when the QB escapes,
    flips of asymmetric concepts, pre-snap alerts (zero check, press alert),
    the split QB ratings, more route conversions (slant-sit, out throttle, option routes, wheels),
    the new concepts (stick, snag, spacing, flood, levels, mills, drive, shallow, Y-option, switch),
    and a designated hot by protection count (Phase A6 and 12 11). Runs don't wait for the gun snap.
  - Third downs convert 41.3% (400 games; NFL 37-41%; 43.4% before the tight end, 42.0% before
    Cover 0 and fire-zone blitzers were timed). Fire zone gives up 10 yards a throw (YAC 9): its
    underneath droppers sit at 10-12 yd (curl-flat 12, hook 10), so the hot throw into the
    blitzer's vacated area at 5-6 yd is open and runs; timed blitzers draw that hot more often.
    Left as is (Rob 2026-11-18): the space the hot zones leave is the fire zone's gamble.
    3rd-and-3-to-6 is 33% of third downs (NFL 27) and converts 52% (NFL 47); 3rd-and-1-2 converts
    66.5% (NFL 63) - no short-yardage fronts yet. Sacks 2.09 a game (target 2.2-2.8; 2.35 before
    the tight end - partly noise).
  - Runs (run tuner, call mix): 4.3 yards per carry, 15.0% stuffed, 10.0% of carries 10+ (NFL 9-13).
    Inside zone is stuffed 10% (research 15-17). In full games runs make 3.9 a carry (4.1 between
    the 20s; 1.6 goal-to-go). The Cover 1 robber blitz still holds runs to about 2.5 a carry
    (research ~3.7; play-side outside zone 0.7-0.8): five blockers against six in the box with no tight end,
    and the line only picks a blitzer up when he comes through a free blocker's gaps (section 16,
    *Run blocking off the Mike*: 80-100% of the time, counter's backside never; picked up he
    still makes many tackles). Cover 0 runs make 2.8, fire zone 4.4. 2-Man runs make 5.3 (27% of them 10+), its open bubble.
  - (Before the let-go and the spot rule) Runs were stuffed about 7% of the time. Cause found then: yards
    after contact are about the same whatever the hit, so a back met a yard behind the line still
    falls forward for a gain. Hits in the backfield (from the side or behind, by a penetrator)
    should end shorter; that's the tackling model's job next.
  - AI backs throttle only before their press point (patience: section 32).
- **Controls:**
  - Strafing (Rob, 2026-11-17): a hold button to move while keeping the body facing one way
    (shuffle, slide, backpedal) instead of turning to run where the stick points. For a ball
    carrier staying square to the line or setting up a cut, a QB sliding in the pocket, and a
    defender mirroring. In the sim it would be an input bit that holds the body's facing while
    the legs move (sideways and backward movement capped below full speed).
- **Football rules:**
  - Personnel (section 22): the offense's own goal-line sets (three tight ends in-line, jumbo
    packages), play-action beyond PA
    cross and the boot (the line physically selling the run - it costs the pass set today; the
    naked boot with the end unblocked; throwing on the run less accurately), the AI keeping a tight end or the
    fullback in to block (built, not worth it yet), motion with a running start (jet, orbit),
    checks to a pass at the line. Deep catches still gain about 8 yards after the first tackle attempt (short
    catches and runs about 2.5; NFL yards after the catch on 20+ air yards ~4): one defender near
    the catch, and if he misses or is beaten the next is far away - often in the middle of the field,
    where NFL deep balls are more often down the sideline; the defence's
    personnel and alignment adjustments beyond the call sheet (the slot defender over the tight
    end stays where his coverage puts him).
  - Penalties beyond section 21's seven (delay of game, illegal formation and motion, roughing,
    unnecessary roughness, face mask, kick fouls), the 10-second runoff, declining to keep the
    clock running, and fouls by the defence after the ball is caught. Officials' errors.
  - Contact rules 11b beyond the flags: the continuous jam inside 5 yards (receiver in front,
    release when level) - today one jam at the line - and illegal contact once the QB leaves the
    pocket is not called at all (the restriction just ends).
  - Kicking plays beyond section 24: kick-return schemes (pulls, doubles, reverses), punt-block and
    punt-safe modes, fakes, penalties on kicks, weather and wind.

## 21. Penalties

Fouls come from the players (penalty discipline: the hidden penalty proneness reversed, 75 average,
linemen's and skill players'; the sim's `penalties`, called `discipline` until #89 G so it never mixes with
scheme discipline, section 34), the game enforces them (yardage in `Rules`, game.h), and the offended team chooses.
**Proneness** = ((100 - discipline) / 25)^1.3: 1 at 75, 0.3 at 90, 2.5 at 50. Counts are tuned to
the NFL's 2024 accepted penalties per team-game (R: nflpenalties.com, all-penalties 2024; these
seven kinds are 4.1 of the 6.4 a team is flagged for).
Management sends penalty proneness (1-20) as discipline **1 -> 95, 10.5 -> 75, 20 -> 50**, straight between (person-bible,
Penalty proneness, Locked 2026-11-30 #91; audit F1, 2026-12-09: it sent 100 - 5 x proneness, so its average was 47.5
and every franchise game ran about x2.6 the tuned flags). Measured at batch end.

| Foul | When | Enforcement | Chance (proneness 1) | NFL / sim per team-game |
|---|---|---|---|---|
| False start | before the snap | 5 yd back, replay the down | 1.9% of snaps x the line's average proneness; the visitors x1.15, home x0.85 | 1.24 / 1.28 |
| Offside (offside, encroachment, neutral zone) | before the snap | 5 yd up; a first down only if it gains the distance | 0.62% of snaps x the defensive line's average proneness; x2.5 on 3rd or 4th and 1-2 (the hard count) | 0.52 / 0.57 |
| Offensive holding, pass | a pass blocker grabs a rusher who tore free (0.12 x (1 - discipline)^1.3, section 16) | 10 yd back from the previous spot, replay the down | flagged on half the grabs (T: every grab flagged gave 2.4x the NFL count) | 1.24 / 1.34 (both kinds) |
| Offensive holding, run | a run blocker whose man just beat him (the roll's shed time) and still has hands on him | as above | 2.6% x his proneness; the defender is held 0.3 s longer | (above) |
| Defensive holding / illegal contact | a pass, the QB still in the pocket and the ball not out: a receiver past 5 yd separates (over 1.8 m) from the defender who was on him (within 1 m) | 5 yd + automatic first down | 4.2% x the defender's proneness, once per receiver per play; 25% of them illegal contact; the receiver loses 35% of his speed | 0.32 / 0.35 and 0.10 / 0.11 |
| Defensive pass interference | the target with a defender within 1 m as the ball arrives, and the pass not caught (broken up or contested incomplete) | spot foul (at the ball's target, at least 1 yd past the line; in the end zone, at the 1) + automatic first down | 13.5% x the defender's proneness | 0.55 / 0.49 |
| Offensive pass interference | the target with a defender within 1 m as the ball arrives (caught or not) | 10 yd back from the previous spot, replay the down | 2% x the receiver's proneness, + 6% if a rub picked a man defender on the play | 0.13 / 0.12 |

- **Half the distance:** no penalty moves the ball more than half the way to the goal line.
- **Accepted:** the play doesn't count (no stats, no down, not a 3rd-down attempt); the play's time
  comes off; an incomplete pass stops the clock. Pre-snap fouls are dead balls: nothing comes off.
- **Accept or decline** (T; the head coach's game-management settings can own it later): the
  offended team takes whichever leaves the offense better or worse off by a simple value: field
  position counts a point a yard, each down used -3, each yard to go -0.8, 4th down -20 more (a
  punt is coming), a turnover on downs -80, a score +1000 and a turnover -1000. So a defensive foul
  is declined on a touchdown or a longer gain with a first down, and accepted on an interception;
  holding is declined on an interception or an incompletion on 3rd down.
- **Both sides fouled:** offsetting, the down is replayed.
- **First downs by penalty** count in first downs (NFL practice): about 1.1 per team-game.
- Fouls are only called in games (`PassSetup::fouls`); drills and the tuners play without officials.
- 2-point tries are played without fouls.

## 22. Personnel: tight ends, the fullback and the base defence

Rob 2026-11-18. `PassSetup::personnel`: **10** = four receivers and a back (the 2x2 spread);
**11** = an in-line **tight end** in place of a slot receiver - receiver 1 (`te_side` +1, left)
or 2 (-1, right); **12** = a second in-line tight end in the other slot's place, on the other
side; **21** = a **fullback** in the other slot's place, offset 2.5 yd off the ball and 2 yd
across on the side away from the tight end (behind the guard). Blocking ratings `te_block` (a
lineman's set; default 72 across, 115 kg - the tight ends play at that weight) and `fb_block`
(72 across, 112 kg). Receiving ratings are the slot's. (T, 2026-11-19: at 65 / 62 - below the
league-average 75 the rest of the default team plays at, against base linebackers at 78 - heavy
sets ran 3.1-3.7 a carry in games against 11's 4.2; 72 / 72 gave about +0.1 a carry overall.)

- **The defence's package:** against 12 and 21 the **base defence** - a linebacker
  (`PassSetup::backers`, `Team::backers`; default speed 70, 106 kg, tackling, block shedding and
  hit power 78, man coverage and press 62) in place of each nickel (D2, D3). In zone calls he lines
  up in the box, 4.5 yd deep and 4 yd across (quarters' apex 6.5 across, the overhang), and drops
  to his zone from there; in man he's on his man (the tight end, the fullback). He reads run like
  the zone player he is (section 17's run recognition). Against 11 (before section 30's packages)
  two defensive backs stayed in D2 and D3 - in package terms the dime. (T: reading run like the Mike, in 0.3 s, he ran down runs from 12 at 3.75 a carry
  against Cover 3; like his zone 4.1. A linebacker against 11 too - the nickel package - took 11
  personnel to 3.7 a carry and 5.7 yards a dropback, 19 points a game.)

- **Alignment:** on the line (half a yard off), 4.4 yd from the centre - 1.4 yd outside his
  tackle. The end on his side stays put, on the tight end's inside shoulder (a 7 technique). (T:
  aligned outside him, a 9, the tackle's reach got harder: 3.5 a carry from 11 personnel.)
- **Runs:** whichever side the run goes, each tight end seals the edge like the slot receiver he
  replaced, but with a lineman's block: his man is the nearest defender outside him (wider than a
  yard inside his spot) within 8 yd that no other tight end or fullback has, else the nearest; he
  leads him by 0.4 s. (T: blocking the end on his side instead - his tackle free to climb - ran
  worse: 3.8 a carry from 11; from 12, with either tight end on the end, 2.4-3.8.)
- **The fullback on runs:** he leads through the hole onto the second-level defender nearest it (a
  yard past the line at the hole, within 8 yd) and blocks him the same way - the lead, the pickup
  contest with his footwork and technique, the hands locking. On passes he runs to the flat on his
  side.
  - **Lead block** (#89 T2-23): his side of that contest (and the late shed) reads his **lead block** in place
    of the mean of his footwork and technique. Unsent: that mean, as before. Measured (21 personnel, every
    designed run, Cover 1 / 2 / 3): 4.13 yards a carry at lead block 40, 4.25 at 99 - one block in the run.
  - **A tight end's insert** (#89 T2-23; Rob 2026-12-02). With two tight ends and no fullback (12, 13 personnel), on
    an inside zone, power or the dive, the tight end on the side away from the hole leads through it onto the
    linebacker filling it, the fullback's way, reading his lead block. Outside zone, counter and trap keep both
    sealing (above). Measured (the tuner, `--running --personnel N`, 300 reps a cell): 12 personnel 3.85 -> 3.88 a
    carry with the insert, 13 personnel 4.04 -> 4.07 (neutral, as a lead block should be at even ratings); the test,
    12 personnel, every designed run: 4.16 a carry at lead block 40, 4.30 at 99.
- **The block:** Within 1.6 m of him the pickup contest (section 16)
  decides it with his footwork and technique - the defender slips it, or the hands lock (a real
  block, the line's hand fight) and he's held until a late shed: 0.15 + 0.5 x (his block shedding
  - the tight end's footwork and technique, averaged) of them get off, 0.4-1.2 s after. (T: as a
  receiver's geometric stalk wall the squeezing force player slid inside him the next tick: 3.8 a
  carry; going for the nearest defender he doubled the Mike with the centre and left the Cover 3
  force free, 43% of first tackles; preferring the force player sent him to the Cover 2 corner the
  wide receiver blocks.)
- **Passes** (Rob 2026-11-18): his routes (`route_of`) are the slot's where a tight end runs them
  too - the seam (four verticals, dagger), the corner (smash), the drag and shallow (mesh, dagger) -
  but in the quick game the slot's flat becomes **the stick** (6 yards, settling at 5: slant-flat,
  curl-flat; `PassConcept::te_route`). He releases outside first: until he's a yard past the line
  (once) he steers outside the end (T: straight up his stem he ran through the end into the
  tackle's block, 23% sacks from 11 personnel, 5% from 10; while the release came back whenever a
  route stayed at the line, his flat was thrown 0.2% of the time). The read's windows for his
  short routes (stick, flat, drag, shallow) open and close 0.25 s later than a slot's (T: on
  slant-flat's 0.95-1.45 s window his stick was thrown 0.7% of the time; shifting his seams and
  corners too got them thrown later and more open, 13.7 yards a target).
  - Measured (all concepts and coverages): he's targeted on 18% of throws (NFL tight ends ~18-20%),
    caught 58% for 11.1 yards a target (NFL ~70%, ~7.5) - the four-verticals seam is 35% of that
    concept's throws to him (51% caught, 19 yards a target); the curl-flat stick 18% of that
    concept's (76% caught, 5.3 yards); the smash corner 41% caught. Passes from 11 personnel: 7.3
    yards a dropback (10: 7.2), sacks 4.6-4.8%.
  - **Tight-end concepts** (section 13): Y-option and stick-nod.
    - Y-option (11 personnel, all coverages): he gets 25-26% of the concept's throws, caught 77-80%,
      for 7.7-8.6 yards a target (NFL tight ends ~70%, ~7.5).
    - Stick-nod: 54% of the concept's throws to him, caught 62%, 22.6 yards a target - and 15.4
      yards a dropback (four verticals 14.8): against Cover 3 the hook carries him to 12 yards,
      the post safety takes the other seam, and the nod is alone (76% caught, 31 yards). Two seams
      against one post safety is Cover 3's real weakness. (Measured before deep balls got harder
      to catch and tackles stopped dragging, section 15 / 18: in the 11-on-11 tuner stick-nod is
      now 41% complete, 7.4 yards an attempt; four verticals 42%, 11.1.)
      In the 11-on-11 tuner (10 personnel) it's sacked 14% of the time (the deep drop).
    - PA cross: he's thrown to on 73-77% of its throws, caught 69%, 13 yards a target; the concept
      makes 10.4 yards a dropback from 11 personnel (NFL play-action ~8.5 a pass), 68% complete and
      6.9% sacks in the 11-on-11 tuner; against Cover 2 / 3 the cross behind the bitten hooks is
      the big play (16-22 a dropback).
    - 400 games with all three: 7.59 yards a pass attempt (target 6.5-7.5; 7.20 before the
      concepts), sacks 2.32, 3rd downs 42.3%, points 22.6. After the deep-ball and tackle fixes
      (Rob 2026-11-18): 7.12 yards an attempt, 62.7% complete, 3rd downs 39.3%, sacks 2.50,
      points 21.0, 3.87 yards a carry. After open balls stopped being dropped (section 15): about
      67% complete, 7.5 yards an attempt (at the top of 6.5-7.5), 3rd downs about 42%. After the
      contest and catch-speed tuning (Rob 2026-11-18): 66.0% complete, 7.24 yards an attempt, 3rd
      downs 40.8% (1-2 to go still 68.9%, 3-6 51.0% - no short-yardage fronts), 0.84
      interceptions, first downs 17.7, points 21.0.
- **In games** (`Rules::personnel_mix`, `personnel_long`, `personnel_short`; NFL 2024: 11 ~60%,
  12 ~22%, 21 ~6%, 13 / 22 ~4%, 10 a few percent, more on 3rd and long), the tight end on either
  side at random:

  | Situation | 10 | 11 | 12 | 21 | 13 | 22 |
  |---|---|---|---|---|---|---|
  | Normal | 7% | 61% | 22% | 7% | 1.5% | 1.5% |
  | 3rd / 4th and 7+ | 45% | 50% | 5% | - | - | - |
  | Short yardage (3rd / 4th and 1-2, or inside the 3) | - | 20% | 35% | 20% | 12% | 13% |

  The run chance scales by personnel (`Rules::personnel_run`): x0.55 from 10, 0.95 from 11, 1.15
  from 12, 1.3 from 21, 1.4 from 13, 1.45 from 22 (T: NFL 2024 about 47% runs from 12, 55% from 21;
  in games 15% from 10, 36% from 11, 48% from 12, 54% from 21). From 12, 21, 13 and 22 the pass menu drops the concepts built on a
  slot receiver (smash, curl-flat, mesh: 2.2-3.9 yards a dropback with a blocker in his place) for
  four verticals, slant-flat, dagger, Y-option (6 or less to go), play-action twice over on early
  downs and in short yardage, and stick-nod now and then. The call sheet knows the personnel
  (section 12); 13 and 22 count as heavy sets everywhere 12 and 21 do (the base defence, the call
  sheet, the pass menu).
- **13 and 22** (Rob 2026-11-19): a **wing** tight end - a yard off the line, 5.8 yd across
  (1.4 yd outside the in-line tight end) - in the place of the #1 receiver on the tight end's side.
  13 = 12 plus the wing, 22 = 21 plus the wing. He has a tight end's frame and blocking ratings;
  on runs he seals like the in-line tight ends; on passes he runs the #1's route. The run check
  (section 17) doesn't count the man over any tight end, the wing included. Measured (Cover 3, 20
  reps x every run): 12 5.17 a carry, 21 5.23, 13 5.21, 22 5.53; across every coverage 13 4.11, 22
  3.95 (12 3.98, 21 3.77).
- **Staying in to block** (`PassSetup::stay_in`; Rob 2026-11-19): on a dropback that isn't the
  quick game the fullback - else the second in-line tight end - stays in unless he's the first
  read. He sets just behind where he lined up (out of his tackle's way), takes the first blitzer
  coming off his edge (outside the guard on his side, inside 3 yd of the line) once he sees him
  (lag 3 + 9 x (1 - anticipation) ticks), and if nobody's come by 1 s he releases into his route (the
  check-release). He's not a target until then; the QB skips a read step that's only his; the
  count's hot is off (he's the sixth blocker).
  - **The AI doesn't use it yet** (T, 12 and 21, 40 reps x 6 concepts): it costs more than it
    saves - Cover 3 10.4 -> 8.8 yards a dropback, Cover 0 sacks 18.8% -> 28.3%. The man staying in
    is the slot-side hot receiver the QB beats the blitz with, and the sim's sacks come from the
    defensive tackles beating the guards, which a sixth blocker on the edge doesn't touch. (Setting
    between the end and the QB to help, he crowded the tackle: 18% sacks from 12 personnel.)
- **Motion** (`PassSetup::motion`, `Rules::motion_rate`; Rob 2026-11-19): on half of the
  dropbacks from 10 and 11 personnel the slot away from the tight end (the right slot in 10) goes in
  a short motion, set by the snap. What it buys is the look: a man defender travels with him, a zone
  bumps over, and the QB knows man or zone before the snap (his read engine's man / zone call is
  made, and right). (T: a running start at the snap - 3 m/s across and 1.5 upfield, or 1 and 0.8 -
  cost 0.4-0.5 yards a dropback: his route is built from a standing start.) Measured (11 personnel,
  every coverage, concepts 0-5): 7.12 yards a dropback with it, 7.01 without.
- **Measured, heavy sets** (Rob 2026-11-18):
  - Against Cover 3 (all runs, 1,300 reps each): 11 4.7 a carry, 12 4.1, 21 4.5 (10 4.6). NFL 12
    personnel runs ~0.2-0.3 below 11: two-tight-end runs are about 0.3 short - a known gap.
    Against Cover 4 heavy runs make 2.5-3.2 (quarters was already the hardest call to run on:
    10 personnel 3.7).
  - 400 games: 11 runs 4.0-4.1 a carry, 12 3.2-3.3, 21 2.9-3.2 (heavy sets carry most of the
    short-yardage and goal-line runs); all runs 3.69 (3.93 with the run check alone), goal-to-go
    runs 1.4. Passes 7.29 yards an attempt (12 personnel 6.2-6.6 a dropback, 21 4.5-4.8: the
    fullback's flat), 3rd downs 39.4%, 3rd-and-1-2 63.4% (NFL 63%; 66-69% with 11 against the
    nickel), punts 4.0, points 20.0 (21.2 before).
- **Measured** (all coverages, 600-1,500 reps a cell): runs 4.36 yards a carry from 11 personnel
  vs 4.14 from 10 (toward the tight end 4.58, away 4.06 - no longer so: 2026-11-24, after #89 D, 4.65 toward and
  4.71 away in test_personnel, 4.72 / 4.71 with his block power at 75; a follow-up); 10+ runs 11.8% vs 10.1%; stuffed 17.6% vs
  17.3%. Against Cover 2 / Tampa 2 a run toward him makes 5.8 (he seals the alley player; the
  defence doesn't roll a safety down for personnel beyond the call sheet). Against the robber blitz
  2.5 either way. Passes: sacks 4.4-4.8% (10 personnel 4.7-5.0), 7.1 yards a play; he's targeted on
  14-15% of throws (NFL tight ends ~18-20%), caught 55% for 12.3 yards a target - slot routes up the
  seam, not a tight end's.
- **400 games:** 3.99 yards a carry (3.91 before), 3rd downs 41.3% (43.4%), 3rd-and-1-2 66.5%
  (70.7%), sacks 2.09 a game (2.35).

### #184 group F: reads and the mind (capsules build, 2026-12-09)

Every number marked for the final tuning (measured at batch end); ratings at 99 / 75 / 50 / 30 run straight between.

- **One reaction lag** (item 33, anticipation - to be renamed trigger): 0.03 / 0.12 / 0.25 / 0.35 s for every reaction
  read - defenders, pass blockers on a move, free blockers on a blitzer, the back's pickup, receivers on the hot read,
  the centre; fixed delays stay on top (the centre's 3 ticks, the hot read's 6). Was 0.05-0.12 s across the scale.
- **The man break** (item 34): the read steps before the pedal are 14 ticks + his lag; the plant and drive is
  coverage footwork against route running (anticipation's extra term out).
- **Decisions cut** (item 36): the QB's unsent mental splits play as 75. **Stand-ins out** (item 37): a back's
  pass-block technique is his own; zone coverage and the line's pre-snap play 75 unsent; the trap read is the trapped
  lineman's play recognition (item 42).
- **Steep reads** (item 40, play recognition): the box reads run 0.25 / 0.35 / 0.50 / 0.65 s (other jobs keep their
  offsets); the rush reads pass 0.40 / 0.55 / 0.70 / 0.85 s; fooled 0.1 / 0.25 / 0.5 / 0.7 s past a fake's end.
  **The heavy look** (item 52): its (and under centre's) extra bite over the light gun x (1 - play recognition).
- **Blockers recognise, then react** (item 41): the slide's free blocker sees the blitzer 98 / 92 / 80 / 65% (play
  recognition, once a play; placeholders), when by anticipation's lag; the helper's timing is anticipation's.
- **Reading the carrier is pursuit's** (item 43): what arriving hot costs and the dive's read.
- **Precision every play** (item 47, scheme discipline), an even error from -e to +e: a route's depth and spacing
  at the break 0.2 / 0.5 / 1.0 / 1.5 yd, a zone landmark 0.5 / 1 / 2 / 3 yd, a run fit off his gap 0.2 / 0.5 / 1.0 /
  1.5 yd. **Busts** (item 48): 0.1 / 0.2 / 1 / 3% an assignment (was none at 75 and up). **Freelancing** (item 49):
  0.5 / 2 / 6 / 10% a play, minor - the underneath defender cheats a yard toward the nearest route, the run
  freelancer half a gap. **The contain choice** (item 50): the inside move (for the sack) 2 / 6 / 15 / 25% x goes for
  sack (x2 at 100, x0.5 at 0; was 20% x the lean).
- **Pre-snap** (items 53-60): a run call checks to a pass only on a drawn check (the run book draws none yet, so no
  pass checks); the run flip 95 / 85 / 65 / 45%, runs with a mirror only; each receiver reads the coverage right 90 /
  70 / 45 / 25% (less against a disguise) - right, he plays it from the snap; wrong, the wrong branch until his read
  after the snap; the back IDs his blitzer 90 / 70 / 45 / 25% and skips half his lag; the QB knows the hot's live 95 /
  85 / 65 / 45%; the disguise read 55 / 35 / 15 / 5% at an average disguise; the centre's call wrong 1 / 8 / 15 / 22%
  against a hard look; the defensive call missed 0.5 / 2 / 8 / 15%.
- **Leadership** (items 61, 62): momentum's dip x (1 - 0.5 x (leadership - 10) / 10), resilience out of it; a leader's
  big play boosts from 10, full at 20.
- **Motor** (items 64, 65): the lineman to the ball 0.70 + 0.30 x motor of a sprint (continuous); the run-block finish
  no longer reads it.

### #184 group G: coverage and routes (capsules build, 2026-12-09)

Every number marked for the final tuning (measured at batch end).

- **The miss** (item 67, man coverage): every man defender aims at the call's ideal spot - trailing, 3/4 yd under on
  the inside hip (was 0.6-1.4 yd by man coverage); off man, the call's cushion and shade - plus a miss in a random
  direction, on average 0.1 / 0.3 / 0.55 / 0.8 yd at 99 / 75 / 50 / 30, rolled at the release and at each break, eased
  in over about 0.3 s. A miss toward the receiver is an overrun (level or past), never tighter than the ideal; at
  least 0.7 m between them.
- **Rubs** (item 68): the read is play recognition's; the pick 0.55 (0.2 read) - 0.6 x (man coverage - 0.75), 5-80%.
- **The catch window** (item 69): the man defender's part x e^(1.2 x (man coverage - 0.75)) - x1.33 / 1 / 0.74 / 0.58,
  no floor on it (the zone part as before).
- **Man or zone, one curve** (item 73): the QB and the catchers wrong 5 / 10 / 20 / 32%; the QB's call at 0.5 + 0.6 x
  (1 - his reads) s. **A wrong pre-snap branch** (item 76): read right after the snap, he switches 0.2 s later.
- **Missing the help** (item 74): 0.04 + 1.85 x (1 - his reads)^2, x(0.5 + throws deep), at most 1.
- **The option read** (item 75): 0.36 + 0.545 x his reads (90 / 77 / 63 / 52%).
- **Route depth by the break as drawn** (item 151): under 10 / 10-19 / 20+ yd picks short / medium / deep routes;
  **turn rate** from that rating (item 152); **the defender's reaction to route running dormant** (item 153: its
  terms x0, a constant to switch on); **catching in stride continuous** (item 154: no flat bottom).
- **The release** (item 157): one five-outcome contest when a presser meets him - corner beaten / clean / solid /
  jammed / rerouted, by his release against a 75 presser (shifted a point per point of press over 75): 15 / 14 / 45 /
  22 / 4% at 99, 4 / 7 / 40 / 37 / 12 at 75, 0.8 / 3 / 30 / 46 / 20 at 50, 0.3 / 1 / 22 / 48 / 29 at 30; held 0 / 0
  / 0.1 / 0.3 / 0.4 s; beaten, the corner is turned around (a 2-4 yd head start, as before). Measured over 300 plays
  of Cover 1: at 99, 13 / 15 / 48 / 20 / 4%; at 30, 0.3 / 0.3 / 20 / 53 / 27%.

## 23. Consistency

Rob 2026-11-19 (design proposal #31, docs/design/proposals/31-consistency.md; `Game::roll_form`, `Game::snap_conditions`, `Rules`). No luck
setting: what happens comes from the ratings plus seeded draws, and the same game replays the same.
Every number is a placeholder to tune.

- **The traits:** every player has three hidden ratings, 1-20 (10 = average) - **consistency**,
  **concentration** and **clutch** - and defenders and the QB an **aggression** tendency, 0-100
  (50 = neither). Per-rep noise (a throw, a cut, a block, a catch) is the same for everyone;
  consistency doesn't touch it.
- **Off days** (game form): once per player per game, at kickoff, on its own seeded stream (the
  game's seed), consistency decides whether he has an off day. His ratings are his ceiling - he
  plays to them or below, never above.

  | Consistency | Off-day chance | Drop (rating points) |
  |---|---|---|
  | 20 | 5% | 1-2 |
  | 10 | 30% | 1-4 |
  | 1 | 50% | 2-6 |

  Straight lines between. The drop applies for the whole game to his technical and mental
  ratings (receivers and backs: route running, hands, the reads, ball skills and tracking, the
  carrier's moves, vision, ball security; defenders: tackling, block shedding, hit power,
  pursuit, coverage, press; linemen: footwork, technique, anticipation, pursuit, the rush moves;
  the QB: accuracy and decisions). Speed, strength, balance, size, tendencies and the hidden
  ratings don't move. The tight end's and fullback's blocking sets roll their own. Chances raised 2026-11-22
  (Rob: less forgiving; were 35% at 1 and 20% at 10, drops unchanged). Measured (200
  games per band): consistency 20 5.3% of players a game (mean drop 1.5), 10 29.9% (2.5), 1 49.5%
  (4.0). At the default (all 10) a game has about 15 off days among its 50 players (was 10).
  League numbers against the old table (400 games, same seeds): points 23.3 -> 23.1, yards a
  carry 4.12 -> 4.21, yards a pass attempt 7.45 -> 7.36, sacks 2.51 -> 2.62, 3rd downs 41.5% ->
  41.3%: within the noise, so no re-centring.
- **Lapses: cut** (2026-12-09, #184 items 138-139, concentration cut 2026-12-08): no per-snap lapse; the zone hand-off
  no longer reads concentration (its rate is the old one at 10). The coach's blunder still reads it until the
  Situational Football Bible rules it (item 140). Before:
  **Lapses:** each snap, each player lapses with chance by concentration - 1.2% at 1, 0.4% at 10,
  0.1% at 20 (straight lines between), on their own stream (the play calls don't move). A lapse is a
  late reaction on that snap: his anticipation and play recognition (a QB's decisions) down 40
  points, a receiver's hands down 20. Measured: about 0.10 lapses a snap at the default (14 a game,
  both sides); concentration 1 0.29 a snap, 20 0.02. Low energy and rust will raise them when #32
  is built.
- **Clutch in big moments** (Rob 2026-11-19, design #31: renamed from composure and made
  two-sided): the 4th quarter's last 5 minutes within 8 points, overtime, and every snap of a
  playoff game (`GameSetup::playoff`). Each player's technical and mental ratings move by (clutch -
  10.5) / 9.5 x 5 points on those snaps (`Rules::clutch_shift`): -5 at clutch 1, 0 at 10-11 (rounded),
  +5 at 20. The clutch player is genuinely better when it matters - the one deliberate exception to
  "his ratings are his ceiling"; off days and lapses stay one-sided. League numbers with it on (all
  10): 21.4 points, 4.16 yards a carry, 2.61 sacks, 2.39 touchdowns - unchanged.
- **The order on game day:** true rating -> (position proficiency, scheme, rust, morale: not built)
  -> the off day -> clutch and lapses on the snap -> (in-game energy: not built).
- **Aggression** (02 P2: impulsive <-> patient; it adds no luck of its own - it sets how early and how
  fully he commits to his read):
  - Defenders read run at x(1.2 - 0.4 x aggression) of their run-recognition time (x0.8 at 100,
    x1.2 at 0), and on play-action bite from that much sooner and stay fooled 0.05 s longer at 100
    (0.05 s less at 0).
  - The QB takes windows 0.2 m tighter at 100 and waits for them 0.2 m wider at 0.
  - Measured (all defenders at 100 / 0; 40 reps): designed runs 3.70 / 4.56 a carry; PA cross 13.4
    / 8.7 yards a play. (T: staying fooled 0.2 s longer at 100 put the late-recovering hooks in the
    deep cross's window - 3.9 yards a play, 40% complete - so the bite's extension is small.)
- **League numbers with consistency on** (400 games, all traits at their defaults): 22.4 points,
  4.16 yards a carry, 7.30 yards a pass attempt, 2.74 sacks, 2.51 touchdowns, 3rd downs 39.7% - the
  same as without it within the noise, so no re-centring was needed: the tuning targets hold with
  off days on.

## 24. Kicking plays

Rob 2026-11-19 (`KickPlay`, `kick_field_goal`; research docs/research/football-philosophy/
07-special-teams.md 1-4, 9). Played on the field with 22 players: the kicking team tackles, the
return team blocks and carries. Ratings: the kicker's and punter's `KickerRatings` (power and
accuracy: the kicker's kick power and kick accuracy, the punter's own punt power and punt accuracy; a punt's hang
from the punter's two together - no hang rating, person-bible Punt power, audit F5 2026-12-09), the returner (`Team::returner`: speed 88, elusiveness 82, vision 80, hands 80 by
default - a specialist; person `kPersonRET`), and **the units, each man with his own ratings**
(backlog #48, below).

- **The units** (backlog #48; R: docs/research/special-teams-numbers.md): a special-teams depth chart
  (`Team::st_depth`: kickoff, kick return, punt, punt return - ten men each by Person - and the
  returners) fills every unit; each man plays with his own ratings at his energy. Management sets it;
  unset, `default_st_depth` fills it slot by slot with the best man for the slot among those not yet
  on that unit: coverage by 0.35 speed + 0.3 tackling + 0.2 pursuit + 0.15 block shedding, a punt's
  gunners ([0], [1]) by 0.55 speed + 0.25 tackling + 0.2 shedding, its personal protector ([9]) and
  the return blockers by 0.6 blocking + 0.25 speed + 0.15 shedding, the punt return's vises by 0.4
  blocking + 0.4 speed + 0.2 press. The pool: the **special-teams core** (`Team::st_core`, 8 backups,
  persons `kPersonST0` + k; default speed 80, tackling 72, shedding 68, blocking 70), the bench, the
  base linebackers, the sixth defensive back, the slot receivers; then starters (the tight end, the
  safeties, the nickel, the corners, the Mike, the outside receivers, the back), at most
  `Rules::st_starters` (2) on a unit. Linemen and the QB aren't on the units.
  - **Aces and the rotation** (overnight queue): the first `Team::st_aces` (5) of the core are aces -
    +0.1 on their score in the default chart, so they're on every unit; at each kick a core man who
    isn't an ace and is below `energy.out_at` gives his place to the freshest core man not on that unit
    (5 fresher at least).
- **Snaps and energy:** each kick is a snap for every man on the units, in his role (`SnapRole`:
  kickoff coverage, kick return blocker, gunner, punt coverage, personal protector, vise, punt return
  blocker, kick / punt returner); it costs a coverer a 36 m run (30 at a sprint) and a blocker 22 m and
  a block (`Rules::st_effort_*`). Everyone rests the kick first. `TeamStats::st_snaps` counts kicks.
- **The special teams coordinator** (`CoachingContext::st_coach`, 0-100, 50 average): every block in
  space gets + 0.45 x (the return team's coordinator - the kicking team's) / 100 on its edge (a 100
  against a 0: +0.45, as 45 rating points of blocking; overnight queue Q3 - 0.8 made a 98 coordinator
  +1.6 points a game, now about +0.5); a return team's foul is x(1.5 - its coordinator
  / 100); an onside kick's recovery x(0.7 + 0.6 x the kicking team's / 100); a fake works with x(0.8 +
  0.4 x / 100).
- **Return fouls** (holding, a block in the back): on 3% of returns x(1.5 - coordinator / 100), 10
  yards back from where the return ended, at least the 5. (No sourced rate - illegal blocks above the
  waist were 54 in 2024, 1.7 a team-season; T: 0.18 a team-game.)
- **Fakes** (rolls, like the onside kick; the fake's own play isn't built): on 4th and 5 or less, a
  punt from the own 30 to the opponent's 35 is a fake 2.5% of the time and a field goal inside 40 yd
  1.2% (x the head coach's aggression odds; not leading late); it works with chance 0.55 x (0.8 +
  0.4 x coordinator / 100) - the first down and 0-7 more yards; stopped - the ball at the spot plus 0-2
  yards. (Research: about 0.8% of punt plays are fakes; no league success rate found. T: 0.38 a
  team-season, 56% made.)

- **The dynamic kickoff:** kicked from the kicking team's 35; ten coverers across the receivers' 40
  (evenly from 20 yd one side to 20 the other); five blockers on their 35, four on their 30, a
  second man up at the 18, the returner at the 3. Everyone but the returner is frozen until the ball
  comes down or he touches it.
  - **The kick** (T): through the end zone - landing 3 yd deep to 1 yd out (+-(1 + 3 x (1 - power))),
    hang 3.9 s - or into the landing zone, landing at the 7 (sd 2.5 + 5 x (1 - accuracy)), hang
    3.7 s; toward a numbers, 6 yd either side (sd 3 + 6 x (1 - accuracy)).
  - **Where it comes down:** in the end zone in the air - a touchback, the 35; beyond the 20 or out
    of bounds - the 40; in the landing zone and not caught - it rolls back 3 m/s, he picks it up; if
    it rolls into the end zone - the 20.
  - **Blocks:** each front blocker takes his man by count (both lines sorted across the field) and
    at the release has his hands on him if he's within 6 yd (the lines start 5 yd apart); the
    second man leads the returner onto the nearest coverer nobody has.
- **The punt** (spread punt): the gunners split 22 yd, the five linemen, two wings and the
  personal protector; the punter 14 yd deep. Snap 0.8 s, the kick at 2.05 s (the snap's time reads the long
  snap, below). Blocked 0.4% (a roll).
  - **The kick** (T): for distance, gross 43.5 + 5 x power (sd 3.5 + 3 x (1 - accuracy)), hang
    0.075 x gross + 0.3 + 0.8 x hang, hang = (power + accuracy) / 2 (4.2-4.5 s); from his own 42 on, pinned - aimed at the 8 (sd 3
    + 5 x (1 - accuracy)), hang 4.3 s. Directional: 8 yd to one side.
  - **Coverage:** the gunners go at the snap, downfield in their lanes, then straight at the catch
    (T: chasing the ball in the punter's hands, they ran back toward him for 2.5 s; in their wide
    lanes they got there 13 yd short); the rest at the kick, in lanes that squeeze as they close.
  - **The second level** (backlog #48): the personal protector and one wing ([8], [9]) trail the
    wave by 12 yards until the ball's caught, and the return team doesn't block them again at the return
    (they're too deep to reach). (A kickoff's coverage is frozen until the release, so it has none.)
  - **The return team:** a vise on each gunner (a 0.2-0.7 s jam), the line holding up the man
    across to 0.3 s after the kick; then each rides his man down the field, working between him and
    the returner, and blocks him again once he's within 10 yd of the returner and 0.5 s off the jam -
    a running block from the side, held 0.5-1.5 s plus 0.7 s per point of edge (backlog #48, T: with
    the second level reblocked, 3.2% of punt returns went for touchdowns, NFL ~1.8%; 0.25-1.0 s cut
    returns to 6.3 yd).
  - **Placement** (overnight queue Q2; T): pinned (from his own 42 on), he aims for the coffin corner on
    35% of them - a sideline, 1 yd in (sd 1.5 + 3 x (1 - accuracy)); for distance, away from a
    dangerous returner - the sideline 3 yd in (sd 3 + 5 x (1 - accuracy)) - with chance 0.05 + 0.4 x
    min(1, 4 x (danger - 0.75)), danger = (his speed + elusiveness + vision) / 300. A ball landing out
    of bounds is out there.
  - **The bounce:** it bounces on toward the goal line at U(2, 10) m/s for distance (U(0.5, 6) pinned),
    up to 30% of that to one side, slowing 3.5 m/s a second; it can roll out of bounds (out at that
    spot) or into the end zone (a touchback). (It was 4.5 / 1.5 m/s straight on.)
    (T: a coverer could be blocked only once, so the jam used it up and the blockers ran beside the
    coverage to the catch without touching it - 2.6 yd a return. Peeling back to a wall in front of
    the catch never worked: starting shoulder to shoulder with the coverage, they never got ahead of
    it. The second block from 12-15 yd out came off before the returner got there - 6.7-7.9 yd a
    return; held as long as a kickoff block, 1 punt in 37 went back for a touchdown.)
  - **The returner:** lets it go if it'll land inside his 7 or out of bounds (it bounces on, above,
    and is downed where it stops or a coverer gets to it; into the end zone - the 20); calls a fair
    catch when the nearest coverer would be on him within 0.55 s of the catch (8.5 m/s); otherwise
    catches it and returns it. (Overnight queue, T: inside his 10 and 0.7 s - with the placement, 19%
    of punts were downed and 38% fair-caught, NFL 11.5% / 27%.)
- **The return** (both): a muff with chance 0.01 + 0.03 x (1 - returns) (twice that on a bouncing
  ball; #89 T3-31: his returns rating, hands until it's sent) - the kicking team's if a coverer is within 3 yd. Then the tackling of section 18. He runs at
  the widest seam among the coverers in the next 15 yd, steering around the free coverers within 6 m in front of him, not the
  blocked ones. The kicker trails as the last man.
- **Your return** (Rob 2026-12-04; `KickPlay::step(human)`; docs/design/proposals/live-kick-returns.md): a human can
  play the returner. The AI drives him (to the ball, its let-go and fair-catch calls, the return) until the stick goes
  past 0.3; from then on he's yours for the rest of the play, and the AI's let-go and fair-catch calls are off.
  - **Before the catch:** the stick moves him (jogging; RT sprints). The catch is automatic when he's under it (as the
    AI's: the ball below 2.2 m within 1.2 m of him), and the muff chance is the same.
  - **Y** on a punt while the ball is in the air: a fair catch (the coverage pulls up 4 yd short, as for the AI's).
    Nothing on a kickoff.
  - **After the catch:** the ball carrier's controls (section 18: the stick, RT sprint, the jukes, truck, stiff arm,
    spin, dive).
  - **X** with the ball in your own end zone: a knee, a touchback (a kickoff at the 35, a punt at the 20). Downed in
    the end zone any other way (tackled, out of bounds) once he's yours is a touchback too. (The AI never takes a ball
    there: it lets a kick into the end zone go.)
  - **In a game** (`Game::set_live_kick`, `GameSetup::live_kicks`): a front end runs the next call on a copy of the
    game, plays the kick the copy makes to you live, and hands the result to the game by kick number (checked by its
    seed); the game takes it in place of playing its own and keeps your inputs with the kick (`KickRecord::human`), so
    it replays exactly. No input at all is the AI's play exactly (tested), so the AI's kicks are unchanged.
- **Blocks in space:** a blocker within 2 m of his man, not behind him, gets his hands on him - a
  hands link as the line's (12000 N/m, torn free beyond 2200 + 1500 x edge N; edge = his blocking -
  the coverer's block shedding + the coordinators' term above) - held 1.0-2.5 s (a kickoff's 0.5 s
  longer; backlog #48, T: kick returns were 20.6 yd, NFL 25.9) plus 0.7 s per point of edge, never let go with
  chance 0.06 + 0.1 x edge; held, the coverer drives at 40% and can only reach out for an arm tackle.
  (T: as a wall that held only while the blocker stayed square in front, a coverer slid off him in a
  tick: kick returns ended at the 24 whatever the hold.)
- **The field goal** (and the extra point, a 33-yard kick): launched from the hold 7 yd behind the
  line at 36 degrees and 21.8 + 4 x power m/s (sd 0.6), aimed from the hash at the middle of the
  uprights with a line error of (1.25 + 1.6 x (1 - accuracy)) x (0.5 + distance / 40 m) degrees, x
  (1 + hash offset / 20 yd); good if it crosses the end line between the uprights (18.5 ft) and over
  the bar (10 ft).
- **The long snap** (#89 T3-30; the long snapper's long snap, r): the same snapper on punts, field goals and
  extra points. Unsent (-1) it plays as 75, which is exactly the rule before it was wired. A snapper on the chart
  who also starts (it falls back to a lineman or tight end) still snaps.
  - **Time to the punter:** 0.8 + 0.4 x (0.75 - r) s: a 99 0.70 s, a 50 0.90 s. The kick comes 1.25 s after it.
  - **The block odds** (punts and field goals) x clamp(1 + 2 x (0.75 - r), 0.5, 2): a 99 x0.52, a 50 x1.5, a 40 x1.7.
  - **A bad snap:** chance 0.03 x max(0, 0.75 - r) a kick: a 50 one in 133, a 40 one in 95, 75 and up never. On a
    punt, one in five is smothered before he gets it off (as a block, recovered 8 yd behind the line); the rest are
    kicked 0.7 s late, 6 yd shorter and 0.4 s lower. On a field goal or extra point, the hold never gets down
    four times in ten (no kick, a miss); otherwise the kick's line error is x1.8.
  - **Measured** (test, 4,000 punts a snapper, the block rate raised to 2% so it shows): blocked 3.8% / 2.1% / 1.0%
    at 40 / 75 / 99, bad snaps 1.0% / 0 / 0; field goals from 40 yd made 91.9% / 93.0% / 94.2%.
- **Measured** (T; the default ratings):

  | | Sim | NFL |
  |---|---|---|
  | Kickoff, landing zone: returned / start | 93% / the 28 | 74% returned, start ~29 |
  | Kickoff, deep: touchback | 65% | - |
  | Kickoff start, returner 97s vs 55s | the 28.9 vs 25.7 | - |
  | Punt from own 30: gross / net / fair catch | 46.9 / 42.1 / 31% | 47.5 / 41-42 / 25-30% |
  | Punt return (returned punts, 1000 from own 30) | 8.1 yd; 20+ yd 6%, TD 1.7% | 9-10 yd; TD ~1% |
  | Punt from midfield: inside the 20 / touchback | 99% / 2% | ~40% inside 20 overall |
  | Field goals: 33 / 45 / 52 / 60 yd | 97% / 82% / 70% / 33% | ~95% / 77-80% / ~72% / ~50% (few tries) |
  | Field goal at 52, elite (95s) vs weak (55s) kicker | 81% vs 57% | - |

  400 games: 22.1 points, field goals 85.1% (NFL 84-88%), kickoff returns start at the 27.2 (NFL ~29),
  punt net 40.8 (NFL 41-42).
- **Measured against the NFL** (backlog #48; `tune --kicks 600`, even teams; NFL 2025 from
  docs/research/special-teams-numbers.md):

  | | Sim | NFL 2025 |
  |---|---|---|
  | Kickoffs returned / touchback | 78.7% / 20.5% | 74.5% / 20.7% |
  | Start after a kickoff | the 29.8 | the 31.0 |
  | Kick return / 40+ / TDs | 22.0 yd / 4.3% / none (the longest 59) | 25.9 yd / 4.2% / 6 a season (0.3% of returns) |
  | Punts returned / fair caught | 50.1% / 28.7% | 43% / 27% |
  | Punts downed / out of bounds / touchback | 11.1% / 6.3% / 2.9% | 11.5% / 10.7% / 7.7% |
  | Gross / net | 45.4 / 40.8 | 47.4 / 41.4 |
  | Punt return / 20+ / 40+ / TD | 7.8 yd / 5.9% / 2.7% / 2.0% of returns | 10.2 yd / 9.4% / 3.6% / 15 a season (~1.8%) |
  | Blocked punts | 0.33% | 0.47% (9 of 1,924) |
  | Onside recovered | 3-8% (75 tries a 400-game run) | 9.6% (52 tries, 2025) |

- **Short of the NFL:** punt returns are still short in the middle (0-9 yd 89%, 10-19 5%; the NFL's
  average of 10.2 needs more 10-19 yd returns - no published breakdown; step 3's softer carrier ratings
  took most of an elite returner's edge over a coverer); touchbacks 2.9% against 7.7%; no kick-return
  touchdowns - the pursuit catches every breakaway by about 55 yards (coverers at speed 80 against a
  returner at 88 over 90 yards). Not built: kick-return schemes, punt-block and punt-safe modes, the
  fake's own play (a roll), penalties on the kicking team, the field-goal / extra-point unit as players (the
  field goal is the kicker's flight; the long snapper is a rating, not a body), wind.

## 25. In-game energy and the rotation

Rob 2026-11-20; R: docs/design/proposals/32-rust-fatigue-wear.md section 1 (every number a
placeholder; the design's numbers, T where measured). `energy.h`, `Game::prepare_snap`,
`Game::energy_play`; `Rules::energy`.
- **Energy:** 0-100 per player, live in the game. At kickoff min(100 - 30 x fatigue, 100 - 20 x
  wear) - fatigue and wear (0..1) come from management (`Team::fatigue`, `wear`, by person; 0 until
  it sends them); the second is his cap all game.
- **What a play costs** (as the sim measured it: `PassReport::effort`): 0.8 + 0.14 per metre he
  moved + 0.45 per metre at a sprint (over 6 m/s) past the first 20 + 1.1 per second in a block or a
  grip, x (1.35 - 0.7 x stamina / 99). At stamina 50: standing 0.8, a lineman's snap about 4, a deep
  route about 10, a 75-yard run about 31 (the proposal: 1 / 3.5 / 6 / 25-35). (T: at 0.5 / 0.1 / 0.35
  / 1.2 a receiver's average snap cost 2.1 and nobody's energy went under 86 in a game.) Every cost
  adds to his game workload.
- **Recovery** after every play, x (0.8 + 0.4 x stamina / 99) x (1 - 0.4 x workload / capacity, at
  least 0.6), capacity = 120 + 120 x stamina / 99. Changed 2026-12-09 (#184 items 31-32, the recovery cut): the rate
  reads stamina (x1.20 at 99, x1.10 at 75, x1.0 at 50); the recovery rating is no longer read. To be calibrated at
  the final tuning so stamina's cost and refill together keep about the old 99-against-50 gap; measured at batch end.
  (Before: x (0.6 + 0.8 x recovery / 99).) Measured:
  a line at recovery 40 bottoms out at 87 energy in a game, at 99 at 90:
  - on the field, between snaps: +2.5 (+1 in a hurry-up: the clock's test - 4th quarter, last 5
    minutes, not ahead; or the 2nd quarter's last 2; or the play-caller's tempo, section 28);
  - off the field (every play, the opponent's too): +5; a kick is a play with everyone off (the kick
    units themselves aren't tracked yet);
  - a timeout or the two-minute warning +4; the end of the 1st and 3rd quarter (and before overtime) +6;
  - halftime: 90% of the way back to his kickoff level, and a third of his workload cleared.
  - Never above his cap.
- **Effects** below 80, per point under it: physical ratings -0.3 (speed, hit power, trucking,
  breaking tackles, balance; a lineman's strength, speed, balance, footwork; a QB's arm), technical
  -0.1 (route running, hands, coverage, press and release, tackling, shedding, elusiveness, ball
  skills, blocking, ball security; a lineman's technique and moves; a QB's accuracy), mental -0.1
  (anticipation, play recognition, vision, pursuit; a lineman's reads; a QB's decisions). Applied to
  the ratings for each snap. Words (for display): fresh 90+, good 80-90, tired 60-80, exhausted.
- **The bench and the rotation:** one backup per rotating group (`Team::bench`): a back, a receiver,
  an edge rusher, an interior lineman, a defensive back, a linebacker (each the default starter less 7
  points). Before each snap each backup takes at most one slot in his group: the tiredest starter
  below 72 (or already out) if the backup is 10 fresher - that starter stays out until he's back to
  88 - else the starter furthest over his slot's planned share of the snaps, if the backup is at 85+.
  Planned shares: back 62%, receivers 90%, ends 80%, tackles 68%, linebackers 93%, defensive backs
  97%. QBs never come out.
- **The backs** (#34 the back, Rob 2026-11-21; T): the starting back's planned share comes from his
  stamina - 62% + 1.2 points per stamina point over 75, 35-95% (a 99-stamina bell cow took 90% of
  the snaps and 92% of the carries in 12 games, a 60-stamina back 44%) - or management's
  `Team::rb_share`. On 3rd and 5+ the pass-down back plays: the bench back if his 0.4 x hands + 0.3
  x route running + 0.3 x blocking is more than 3 over the starter's (or `Team::third_down_back`
  says so), if he's above 72 energy. Each man's carries and catches are counted (`PlayerLoad::
  carries`, `catches`) for management's wear and injury odds (#32): more touches, more wear - odds,
  not a cap.
- **The swing lineman** (Rob 2026-11-20): one backup offensive lineman (the default lineman less 7).
  He comes in only for a spent lineman - the tiredest under 50, if he's 10 fresher - who sits until
  he's back to 70; no planned share, so a normal line plays every snap. (T: 6 games with every
  lineman at stamina 1 and kicking off at 70: the swing man played 167 snaps - one backup can rest
  only one at a time. 6 games with one left tackle at stamina 1 kicking off at 70: the swing man took
  40 of his snaps and his lowest energy went from 45 to 52.)
- **Reported** (`Game::load`): each person's energy, kickoff level, cap, lowest, workload, game load
  (workload / 400), snaps, engagements (hands locked on him or by him) and falls; each unit's snaps.
- **Measured** (T; 400 games, all stamina 75; share of the unit's snaps / lowest energy / game load):

  | | Snaps | Lowest | Load | Proposal |
  |---|---|---|---|---|
  | QB | 100% | 97 | 0.14 | 100% |
  | Centre | 100% | 92 | 0.26 | 100% |
  | Receiver (A) | 89% | 80 | 0.40 | WR1 85-95% |
  | Back | 62% | 90 | 0.23 | RB1 55-70% |
  | End / tackle | 80% / 68% | 87 / 90 | 0.34 / 0.31 | edge 75-85%, DL 60-75% |
  | Corner / safety | 96% / 97% | 78 / 86 | 0.41 / 0.32 | 95%+ |
  | Mike | 92% | 87 | 0.29 | LB 85-100% |

  A corner with stamina 30 bottoms out about 58 in a game, with 95 about 84. Games are unchanged: 21.6
  points, 2.76 sacks, 4.14 yards a carry. Energy matters in long drives, the hurry-up and after long
  runs; a normal snap costs about what the time between snaps gives back.
- **Review note** (Rob 2026-11-20): accepted for now - energy shouldn't be a big problem for a player
  who isn't fatigued or worn. The costs and recovery may need tuning once it's played.
- **Injuries** (#93, section 42): a tired man is hurt more - his injury chance x (1 + (80 - energy) / 40) below 80.
- **Not built:** the kick units' energy, the rotation dial per group (keep fresh / normal / grind: out at 82 / 72 / 60,
  back at 92 / 88 / 85) and snap limits, a second backup per group, heat and altitude. (The backup QB came with #93.)

## 26. Resilience and the coaches' minds

Rob 2026-11-20; R: docs/design/proposals/27-traits-alignment.md (resilience, consistency,
concentration, clutch for players and coaches). Every number a placeholder.
- **Resilience after a mistake** (players; personality, 1..20, `resilience`): after his own
  interception (the QB), drop (the target) or fumble (whoever had it: the QB on a sack, scramble,
  sneak or keep; the catcher after a catch; else the back) his technical and mental ratings (the
  off-day groups, section 23; a QB's accuracy and decisions) drop 6 points at resilience 1, 3 at 10,
  0 at 20 (straight lines between) for his next 4 snaps on the field. One-sided: nobody plays better
  after a mistake. In 400 games about 2.8 dips a team a game.
- **Play-calling** (Rob 2026-11-20; `HeadCoach::play_calling` calls the offence,
  `Coordinator::play_calling` the defence; 0-100, 50 = league average): below 50, now and then a call
  that ignores the situation - 0.25 x (1 - pc)^1.5 - 0.25 x 0.5^1.5 per call (0 at 50 and above: the
  league's tables already hold an average caller's): on offence run or pass at even odds and the
  concept from the six everyday ones whatever the distance; on defence the league's base coverage mix
  with no situation, personnel or dial adjustments. At 10, 24% of calls. Its own random stream.
- **A play-caller's resilience:** after a costly call - his offence threw an interception or lost a
  fumble; his defence gave up a touchdown or a play of 20+ yards - his play-calling drops by twice the
  players' table (12 points at resilience 1, 6 at 10, 0 at 20) for his next 3 calls. In 400 games
  about 7 play-caller dips and 0.3 situation-blind calls a team a game at the defaults.
- **The coaches' minds on game day** (Rob 2026-11-20; #27: the players' hidden traits, shared by the
  head coach and the offensive and defensive coordinators, 1..20; the play-caller's own for his calls -
  section 28 says who calls):
  - **Consistency - an off game:** rolled at kickoff on the players' off-day table (section 23: 30% at
    10, 50% at 1, 5% at 20; 1-6 points), x2 on his play-calling and (the head coach) game management
    for the game. One-sided.
  - **Clutch - big moments** (the players' test: a playoff game, overtime, the 4th quarter's last 5
    minutes within 8): both move by (clutch - 10.5) / 9.5 x 5 x 2 points - up to 10 either way. Like
    every play-calling and game-management effect, only a rating below 50 makes mistakes, so a lift
    shows only on a below-average coach. (T: playoff games at play-calling 45: 322 situation-blind
    calls in 30 games at clutch 1, 5 at 20.)
  - **Concentration - a blunder at a key moment:** in a big moment each decision point is a blunder
    with chance 4% at concentration 1, 1% at 10, 0.2% at 20 (straight lines between): a fourth-down
    call against the chart (the less likely of go or kick), a timeout wasted before a snap (it stops
    the clock and gives everyone a timeout's rest), or slow to the line in the hurry-up (the clock runs
    as in a huddle). Each is a line in the play-by-play. (T: 40 games, concentration 1: 12 blunders, 20:
    none.)
  - The off game and clutch move his play-calling (calls that ignore the situation) and the head
    coach's game management (the 2-point chart and fourth-down errors, section 19).
  - 400 games at the defaults: 0.7 situation-blind calls a team a game; points 21.7, sacks 2.75.
  - Not built: coaches' off games shown anywhere but the API (`Game::coach_off`, `coach_off_seat`);
    challenges.

## 27. Snaps per role

Rob 2026-11-20; R: docs/design/proposals/26-proficiency-position-or-role.md (the roles inside the
positions). Each play tags the role every player lined up in (`PassReport::roles`, `SnapRole`) and
the game counts each person's snaps by role (`PlayerLoad::role_snaps`), so management doesn't have
to estimate them from the depth chart.
- **Offence:** QB; the back - HB, third-down back (3rd / 4th and 7+), goal-line back (inside the 3);
  receivers - boundary (#1, outside), slot, tight end (in-line or wing: 11, 12, 13, 22), fullback
  (21, 22); LT, LG, C, RG, RT.
- **The front** (by where he lines up across): nose (within 0.7 m of the centre: the 1-technique, the
  odd front's nose), tackle (to 2.6 m: 2i, 3-technique, 4i), left / right end, edge (4.6 m or wider:
  the wide 9), the odd front's stand-up outside linebacker.
- **The back seven:** outside corners; the nickels - or in base (12, 21, 13, 22) the Sam (the
  linebacker on the tight end's side) and the Will; the Mike; safeties single-high (free or post
  safety), two-high (a deep half, a quarter, palms, the bracket's cap) or box (down: robber, hook,
  blitz, man).
- Measured (400 games): receiver B 40% slot, 56% tight end, 4% fullback; the back 86% HB, 12%
  third-down, 2% goal line; the left end 78% end, 12% wide-9 edge, 7% stand-up OLB; the free safety
  63% single-high, 33% two-high. The packages' roles (dime, big nickel, the nickel's Sam / Will, the
  flexed tight end) are section 30's. Not built: the gadget.

## 28. Coaching on game day

Rob 2026-11-20; R: docs/handoffs/sim-integration-notes.md 3.7 (management's game-day staff spec).
`CoachingContext` on each team (game.h), filled by management at kickoff (staff ratings 1..20 x 5:
0..100, 50 average); the sim never reads management's headers. Every number here is a placeholder
until tuned. Coaches never change a player's ratings: they shape the calls, the plan and the decisions.
- **Who calls the plays:** the offensive coordinator (`Team::oc`) calls the offence and the defensive
  coordinator (`Team::dc`) the defence, unless the head coach takes a side (`hc_calls_offence`,
  `hc_calls_defence`). The caller's play calling and mind traits (section 26) are the ones that count:
  his off game, his clutch, his resilience after a costly call. The head coach always has game
  management (fourth downs, the 2-point chart, timeouts, the hurry-up's pace; section 19) and the
  blunders.
- **The play-caller's rating today:** play calling x his scheme knowledge's factor (0.7 + 0.3 x P / 17,
  P 1..20: x1.0 at 17, x1.05 at 20, x0.72 at 1), x his workload (0.6 + 0.4 x effectiveness, where
  effectiveness is capacity / load, at most 1), less his off game, plus or minus his clutch in a big
  moment. The head coach's game management takes the same workload stretch.
- **Poor calls** (section 26): below 50, a call that ignores the situation, as before.
- **Good calls:** above 50, a call goes at the opponent's weakness or the situation's best with chance
  0.30 x (rating - 50) / 50 per call (27% at 95), on the coaches' own random stream.
  - Offence: at the defence's lean - its coordinator's man dial 55+ (man beaters: slant-flat, mesh,
    Y-option) or 45 and below (zone beaters: smash, dagger, curl-flat, stick-nod) - from the concepts
    that fit the down; a neutral defence, no change. (T: against a man dial of 90, man beaters went
    from 32% of pass calls at caller 50 to 50% at 100.)
  - Defence: the situation's favourites more so - every coverage weight to the power 1.5 before the draw.
- **The game plan and install:** the plan holder's (Offence or Defence + Game preparation) / 2 per side;
  edge = (plan - 50) / 50.
  - Busts: each player's lapse chance (section 23) x (1 - 0.3 x edge) for his side (T: 0.069 lapses a
    snap at plan 100, 0.124 at 0).
  - Pre-snap reads: the QB's chance to spot a disguised shell (section 14) is 0.05 + 0.40 x decisions x
    (1.3 - 0.6 x the defence's disguise quality) + 0.10 x the offence's edge, where the disguise quality
    is 0.5 + 0.5 x the defence's edge. (T, Cover 3 shown two-high: fooled 64% on average plans, 73%
    against a plan of 100, 56% for an offence with a plan of 100.)
- **The situational plan:** on 3rd and 4th down and in the red zone (the 20 and in), the plan's rating
  is the situational duty holder's Offence / Defence; with nobody on that duty (-1) the plan holder
  covers it at 75% of his rating.
- **Influence:** each side's penalties (false starts and offside; pass and run holding, OPI; coverage
  holding and DPI) x (1 - 0.10 x edge), the edge from 0.6 x the head coach's influence + 0.4 x that
  side's position coach's. (T: 3.4 penalties a team a game with every influence at 100, 4.0 at 0; at
  0.15 it was 3.1 and 4.3 - more than "slightly".) Loafing and freelancing are played since #89 I (section 36) from odds management sends; until it does, influence touches only penalties.
- **Coach tendencies** (#95, Part S, 2026-11-26; `CoachTendencies tend` on `hc`, `oc`, `dc`; 1..20 as
  management keeps them, 10 = neither end and exactly as before). What a coach chooses, never how well.
  The side's play-caller's count (the head coach's when he takes the side). Placeholders until tuned.
  - **From management** (`apply_coaching`, sim_coaching.h): the offence's caller's run <-> pass and tempo, the
    defence's caller's run <-> pass, the head coach's patience and trick plays, onto whichever seat calls each side.
    Until 2026-12-02 only aggression was sent, so every play-caller played 10 in management's games (#14 B4 item 7).
    Measured (`anfit --soak 8`, seed 2027, year to year, same club): early-down pass rate 0.32 -> 0.44, plays a game
    0.02 -> 0.29, defenders in the box 0.27 -> 0.43. Personnel shares, play-action and 4th-down rates have no
    coach input yet (unchanged).
  - **Aggression:** the head coach's `aggression` (0..100) is his aggression tendency through
    `tendency_100` (1 -> 0, 10 -> 50, 20 -> 100): 4th downs, 2-point tries, fakes (section 19). It no
    longer moves the pass rate.
  - **Run <-> pass** (`pass_first`, 1 run first, 20 pass first). Calling the offence: in neutral
    situations (1st and 2nd down, no score-and-clock override, section 13) the pass rate moves
    0.08 x (t - 10) / 10 above 10 and / 9 below: up to 8 points either way. Calling the defence: built
    to stop the run (1) weighs the run threat 0.6 higher (the box safety comes down more: single-high
    calls x(1 + 0.8 k), two-high x(1 - 0.5 k), Sky over Cloud), built to stop the pass (20) 0.6 lower.
  - **Tempo** (1 huddle and use the clock, 20 hurry-up). Calling the offence, outside the late-game paces
    (section 19: the two-minute drill and protecting a lead still decide), each snap's pace: above 10 the
    hurry-up (14 s, less energy back) on 0.4 x (t - 10) / 10 of snaps, below 10 burning the clock (39 s)
    on 0.4 x (10 - t) / 9. One roll a play on its own random stream, so a tempo of 10 rolls nothing.
  - **Patience** and **trick plays** are accepted and read nothing yet (in-game plan changes with #97;
    gadgets with #47). **Coaching style** is management's (practice, fit, team talks).
  - Measured: (T; `tune --coachsoak 400`, `docs/tuning-coachtendencies.txt`: 400 games with each team's run <-> pass, tempo, aggression and defensive lean rolled about 1 in 6 at each end, against the same seeds all at 10) - neutral run share 50% / 44% / 38% for run-first (1-5) / middle / pass-first (16-20) callers; hurry-up share of snaps 15% / 19% / 35% and burning the clock 25% / 7% / 4% by tempo; 4th-down go rate 16% / 21% / 23% by aggression; the box 5.58 / 5.53 / 5.49 by the defensive lean. League neutral run share and 4th-down go rate unchanged (43.7% -> 43.6%, 20.0% -> 20.2%), but snaps +2.6 and points +1.0 a team a game: the hurry-up end saves 24 s a snap, the burn end costs 1 s (39 against 38), so a spread league plays faster than an all-10 one. Rob accepted that (2026-11-26): real hurry-up teams run more snaps and score more. All at 10: 200 AI games identical to before.
- **Shared duties** (management): up to three coaches on a duty; the sim gets their average.
- **Measured** (T; 400 games, the home team's whole staff - play calling, game management, plans,
  situational, influence - at one value, the away team's at 50): staff 100: home wins 55.8%, margin
  +1.4 points a game; staff 0: 47.5%, -0.8; both at 50: 47.5%, -0.6 (the noise is about 2.5%). A poor
  staff costs less than a great one gains: a situation-blind call costs little in the sim. Defaults
  unchanged: 21.3 points, 2.72 sacks. Tuner: `--staff N`.
- **Not built:** (special teams coordinator effects: built, section 24, backlog #48); recommend_play's playbook weighting (the sim's call
  sheet stands in); a defence reading an offence's tendencies (predictability, self-scouting); challenges;
  onside-kick calls; loafing and freelancing.


## 29. Fast mode

Rob 2026-11-20 (HANDOFF decision 25; docs/handoffs/sim-fastmode-impact-packages.md A). Games nobody
watches - other teams' games, generated history - run through the same engine in a **fast mode**
(`GameSetup::fast`, `FastMode` in game.h). Everything that decides football is unchanged: the play
calls, coverage, the QB's reads, line play's dice, tackling, coaching, energy, injuries. Off by
default; anything watched or played runs the full engine.
- **The coarser step:** the play logic decides once every 2 ticks instead of every tick (`step_ticks`
  2); the physics moves the 2 ticks in one pass (`substeps` 1; 2 passes kept the physics exact but
  bought nothing in the match and cost a third of the speed). Time still counts in ticks: a deadline
  ("from 0.4 s") is met on the step that reaches it.
  - Per-tick counters count the step's ticks; a chance rolled every tick is rolled once a step at
    1 - (1 - p)^2 (the hot throw, the throw-it-away under pressure, the presnap hot, a carrier's move,
    a rusher jumping a cue, a blocker's stray punch).
  - What players "see n ticks ago" still means ticks: the position trails keep one entry a tick (the
    step's two in a straight line), and so do the rusher's and the ball carrier's.
  - The ball and the kicked ball still move a tick at a time (a catch window isn't stepped over).
  - Exact-tick events take the step that covers them (the spin's hand drop).
- **Calibration** (each a `FastMode` setting, measured with `tune --fastcheck`):
  - *The engagement replay and arm* (`engage_arm` 0.065 m; 0.055 until the pass-block anchor, 2026-11-23, when fast mode got 1.6 points more pressure on reps - 0.08 left it 1.3 short in games): a block is checked once a step, so the step
    is replayed a tick at a time (both players in a straight line) and the hands go on at the tick
    they'd have met, at that tick's distance - and a pass block's arm is 0.065 m longer (retest 2026-11-20, after the #34 fix pass: 0.09 left fast mode 2 points short of the full engine's pressure; 0.04 matched pressure but scored 1.5 points less). (T: checking
    only where the step ended, fast mode gave up 5 points more pressure; the replay alone, 3.5 - the
    coarser hand fight lets an engaged rusher sink into the pocket. An arm scaled by the closing speed
    fixed dropbacks but not play-action, where the rushers play the fake and close slowly.)
  - *Read-ahead* (`read_ahead` 0.9; 0.65 until 2026-11-22, then 0.85, then 0.9 after the back's swing): a decision held for a step reaches the field half a step late on
    average, so everyone reads the field 0.9 of a tick nearer now (between two trail entries). (T: 0
    left the defence reacting late - play-action +0.7 yards a play; a whole tick made man coverage too
    sharp - Cover 1 -1.3 yards a dropback.)
  - *Holding* (`hold_scale` 1.4; 1.8 before the 2026-11-20 retest, when it drew 10% more penalties than the full engine): with the longer arm the hand fight tears free less often, so the grab
    at a tear-free is 1.8 times likelier (T: pass holding 3.3% of dropbacks full, 1.8% fast at 1, 3.0%
    at 1.8).
  - *Scrambles* (`scramble_scale` 0.65, 2026-11-22): the QB's scramble chance x0.65 in fast mode. His early look
    (from 0.6 s after the set) found an open lane 30% more often on the coarser step (full 4.6% of dropbacks, fast
    6.0%; with the early look off they matched); with it, and read-ahead 0.85 (0.65 left fast mode +0.5 yards a
    dropback after the easier deep balls), the three named seed sets match again.
  - *Braking ahead*: a receiver settling at the end of his route and a tackler breaking down brake for
    where they'll be after the step's extra tick (T: without it the curl's catches came 1.3 yards
    deeper).
- **Speed** (this machine): one core - full 9.9 games a second, fast 17.0 (x1.7; this morning's engine
  5.9). The full engine got 1.7 times faster too: contacts are only checked between players within
  reach of touching (the same pairs in the same order - identical results, checked game by game). On
  every core (the tuner, 32 threads): full about 110 games a second, fast about 190 - a 272-game season
  in under 2 seconds.
- **How it was checked** (`tune --fastcheck 400 --reps 20 --seeds N`; `docs/tuning-fastmode.txt`):
  - *"Matches"*, written before the calibration (the per-call threshold refined once for the number of
    tests, below): the same seeds in both modes; games - 13 league metrics per team-game (points,
    plays, yards a play, sacks, pressure, completion %, yards an attempt, yards a carry, explosive
    plays, turnovers, penalties, 3rd-down %, red-zone TD %): every mean within 3 standard errors of
    the difference, at most 2 of the 13 past 2, and a Kolmogorov-Smirnov test of each distribution's
    shape at the 0.1% level; per call - the 11-on-11 pass plays by protection, by coverage,
    play-action and screens, and the designed runs by coverage: pressure, sacks and yards within 3.5
    standard errors (the all-snaps rows 3); three independent seed sets must all pass.
  - *Refined:* the per-call rows were first judged at 3, but that is about 90 tests a run - a true
    match fails one run in five. 3.5 (and the shape test at 0.1% rather than 1%) is the same 1-2%
    false alarm as the game metrics.
  - *Result:* passes on 4 of 5 independent seed sets (0, 9000000, 13000000, 17000000); the fifth
    (5000000, one of the three named) has 3 game metrics past 2 standard errors and none past 3. So by
    the rule as written it does **not** fully pass. What's left is a small lean, the same sign on every
    set: fast mode's passing game is about 1.5% hot (+0.1 yards an attempt, +1 point of 3rd-down rate
    a game) - bubble screens about a yard a catch better (the catch comes about a yard further
    downfield; cause not found), boots 2.5 points more sacks (3.2% against 5.7%), dropbacks about even. Everything else
    (pressure, sacks, runs, penalties, turnovers, red zone, explosives, the protection table) is
    level within its noise.
- **Ratings, not just averages** (T; the position impact grid, proposal #34): a 99 left tackle against
  an even team is worth +0.35 points a game in fast mode and +2.28 in the full engine (4,000 / 2,000
  games); a 99 outside corner +0.68 against +1.46. The QB (+3.5 / +4.0), the back (+4.1 / +4.1) and
  the left end (+5.0 / +5.4) agree. After the packages (section 30), 3,000 games a cell: the left
  tackle +0.71 fast / +1.24 full, the corner +0.73 / +0.26, the left end +5.33 / +4.49, the QB +3.65 /
  +3.73, the back +3.81 / +3.38 - mostly within the noise. So fast mode matches the league but may
  blunt the offensive line's ratings (likely the longer arm at engagement, which helps every blocker
  alike); the impact grid runs on the full engine for that reason.
  - After section 30's packages the same lean (`--fastcheck`, seeds 0: yards a play +0.17, pressure
    -1.1 points - not a match; seeds 9000000: matches).
- **Not built:** dice-only line play (decision 25's other half: line results from a ratings roll with
  no hand-fight physics). The coarse step gave the speed; the line's logic and its share of the
  physics are about a quarter of a game's time, so dice-only line play would add at most about 25%
  and needs its own validation. Management can also run league games on every core today (each game
  is its own deterministic sim).


## 30. Defensive packages and the flexed tight end

Rob 2026-11-20 (docs/handoffs/sim-fastmode-impact-packages.md C; R: docs/research/football-philosophy/
04-formations-personnel.md 5 and 8.3 - PFF 2018-20 and 2023-25 package rates). `PassSetup::package`
(`DefPackage`), played in defender slots 2 and 3 (the other five - two corners, the Mike, two safeties -
are always on):

| Package | Slot 2 | Slot 3 | Snap roles |
|---|---|---|---|
| Base (4-3) | a linebacker (`Team::backers[0]`) | a linebacker (`backers[1]`) | Sam (the tight end's side) / Will |
| Nickel (4-2-5) | the nickel corner (`defenders[2]`) or the linebacker | the linebacker (`backers[1]`) or the nickel corner | nickel; the linebacker is the Sam |
| Dime (4-1-6) | the nickel corner | the sixth defensive back (`defenders[3]`) | nickel, dime |
| Big nickel | the third safety (the sixth defensive back, `defenders[3]`) or the linebacker | the linebacker (`backers[1]`) or the third safety | big nickel; the linebacker is the Sam |

- **The nickel's linebacker side** (#34 step 2b): the linebacker lines up over an in-line tight end
  (slot 2 when he's left, 3 right), away from a flexed one (the nickel or big nickel takes him), and
  with no tight end (10 personnel) on a side from the play's seed; the nickel (or the third safety)
  takes the other slot (`PassReport::nickel_lb_left`). (It was always slot 3, the right: the left
  side always had the extra defensive back, the QB read right 60-70% of the time and the left #1
  drew a third of the right #1's targets.)

- A linebacker in slot 2 or 3 plays as section 22's base linebacker (in the box in zone calls, reads
  run like his zone, the base package's rules). The big nickel plays the nickel's coverage jobs with a
  safety's ratings. Without a package call (`Auto`, the tuners' harnesses and the 2-point try) the old
  rule stands: base against 12 / 21 / 13 / 22, else two defensive backs - the dime.
- **The call** (the defensive coordinator, `Rules::package_mix`; R, PFF): base / nickel / dime / big
  nickel shares by the offence's personnel - 10: 0 / 60 / 40 / 0%; 11: 4 / 85 / 9 / 2%; 12: 55 / 30 / 0 /
  15%; 21: 60 / 30 / 0 / 10%; 13: 75 / 0 / 0 / 25%; 22: all base (no goal-line or short-yardage
  defence yet). The dime x3 on 3rd and 4th and 7+ (R: dime on 43% of 3rd-and-7-10) and x2 in the two-
  minute drill; the big nickel x3 against a flexed tight end (R: a safety on the move tight end).
  - T: at 14% dime against 11 (the research's overall rate, 3rd and long included) games had 15% dime
    against the NFL's ~10%; 9% is its early-down rate (13%), the 3rd-and-long multiplier on top.
- **Measured** (400 games, `docs/tuning-game.txt`): base 21.2%, nickel 60.8%, big nickel 5.8%, dime 12.2%
  (NFL 2023-25: base 21-30%, nickel 59-67% with the big nickel, dime 9.4-9.9%); on 3rd and 7+ the dime
  41.9%, nickel 51.2% (NFL: dime 43% of 3rd-and-7-10).
  - The league: 20.8 points a team (22.0 before), 4.01 yards a carry (4.13), 6.87 an
    attempt (7.11), sacks 2.77 (2.49), 3rd downs 38.6% (38.9%), touchdowns 2.30 (2.46). A linebacker in the nickel (instead of
    the old second defensive back against 11) stops runs better and his blitzes come from the box -
    points are now 0.2 under the 21-24 target. Not retuned: the packages are the research's; what to
    give back is Rob's call (review).
  - A man defender on the fullback isn't an extra man walked up for the run check (section 17), as a
    base linebacker wasn't (T: the nickel corner in man on the fullback from 21 personnel had the QB
    checking runs against quiet looks).
- **Who plays them** (management's depth chart fills the slots): the nickel's linebacker is backer 1;
  the sixth defensive back (`defenders[3]`) plays the dime and the big nickel. Snaps per role (section
  27) count dime, big nickel and Sam / Will in the nickel for the man who played them.
- **The flexed tight end** (`PassSetup::te_flex`, `Rules::te_flex_rate`): from 11 personnel, the tight
  end lines up in the slot (detached) on 15% of snaps, 40% on 3rd and 4th and 4+ (draft estimates). He
  plays the slot - its routes, its stalk blocks on runs - with a tight end's frame; he's not in-line,
  so no Seven or Max protection and no in-line seal. Snap role: flex TE. Defences answer with the big
  nickel (above). Measured (400 games): flexed on 11.0% of all snaps.
- **Not built:** the gadget (a receiver used on jet sweeps, reverses and end-arounds needs those run
  plays first - the run book has none); goal-line and short-yardage defences; the coverage call
  doesn't know the package yet (a dime calls the same mix as a nickel); a coordinator's small-ball /
  big-on-big dial.

## 31. Position impact: the #34 fix pass

Proposal #34 (approved 2026-11-20) measures what one player is worth: two even teams (every rating
75), one slot of one team set to 60, 90 or 99, the same games played with and without him on the
full engine (`tune --impact`; docs/reports/position-impact.md). The first run had the order wrong
(the ends above the QB, the back nearly level with him, corners near nothing). The fix pass changes
how the sim uses a position - never an overall or the role weights - in Rob's order: the QB, then
separation, then the back, then the line, re-running the grid after each. Targets are #34's watch
items, judged on order against real wins above replacement and pay. Every rule below also has its
entry in the section it belongs to.

### Step 1: the quarterback
- **Pocket presence** is its own rating (`QbRatings::pocket`; management's `pocket_presence`, which
  fed decisions before). It sets: slipping a sack (0.15 + 0.6 x (pocket - 0.75)), the accuracy
  penalty with a man in his face (x(1.6 - 1.2 x (pocket - 0.75))), how soon he throws it away under
  pressure (rusher within 1.6 + 1.2 x (pocket - 0.75) m) and how soon he steps up (section 14).
- **Decisions:** the judging error spreads wider for a poor reader (0.7 + 1.6 x (0.75 - r), at
  least 0.25), and a step can be **blind** (chance 2 x (1 - r)^2): he misses the help defender in a
  throwing lane, who then jumps the throw (section 14).
- **Accuracy:** ball placement away from the nearest defender (up to 0.6 m at 99) and a steeper
  error curve (0.37 x e^(-4.5 x (accuracy - 0.75)); section 14).
- **Interceptions:** the other interception chances are x0.75 (section 15), so the league holds at
  about 2.4% of attempts and the spread is the QB's.
- Measured (2,000 paired games, full engine; points a game against an even team): QB 99 +6.5 (was
  +3.7), 60 -7.3 (was -2.5). By rating at 99 / 60: accuracy +3.5 / -4.1, decisions +1.8 / -2.7,
  pocket +0.9 / 0.0, arm +0.3 / -1.4. Per play (decisions 60 / 75 / 99): interceptions 3.9 / 2.4 /
  1.8% of attempts; pocket presence 60 / 75 / 99: sacks 7.6 / 7.0 / 6.0% of dropbacks. League (400
  games, the default teams): points 21.8 (20.8 before), 0.81 interceptions and 2.55 sacks a team.

### Step 2: separation (receivers and the secondary)
- **The QB plays to his receivers** (section 14): the read side leans to his better receiver (4 x
  (quality - 0.75)); the window bar is 1.6 x (quality - 0.75) m lower for a better receiver (quality:
  route running, release, speed, hands, ball skills). A 99 WR1 draws 23% of the throws (NFL top WR1s
  23-30%: Justin Jefferson 29.8%, Drake London 28.3% in 2024), 16.5% at 75.
- **Contested catches** (section 15): the receiver's ball skills against the defender's.
- **Man technique** (section 7): route running x16 on the cover man's reaction (was x6) and on the
  bucket step; release x0.4 against the press (was x0.2); the hip turn 33 - 36 x (man coverage -
  0.75) ticks; the break reaction and every defender's reaction lag spread wider with anticipation
  (section 2). Unchanged at 75.

### Step 2b: where the passes go
- **Real target shares** (by position, NFL): wide receivers usually about 59.5% of all targets
  (57.9% in 2025, their lowest since 2017; CBS Sports, Dave Richard's 2026 receiver tiers); tight
  ends 23.8% in 2025, the highest on record, about 20-21% before; backs the rest, about 18-20%. Wide
  receivers run 37-42% of their routes and draw about 42% of their targets from the slot (PFF, "The
  rise of the NFL slot receiver", 2016: slot routes from under 33% in 2009 to nearly 37% in 2015;
  42.1% slot target rate, Yahoo Sports' top slot receivers), so outside receivers draw about 35-40%
  of all targets. A top WR1 draws 23-30% (Jefferson 29.8%, London 28.3% in 2024; Malik Nabers led
  the league as a rookie). By personnel and down: heavier sets give the tight ends and backs more,
  3rd down gives the back's checkdown and the slot more (no single sourced table; the sim's mix by
  personnel is in docs/reports/position-impact.md's step 2b note).
- **The sim (400 games, even teams):** A (left #1) 16.3%, Y (right #1) 17.7% - outside 34% - the
  slots and tight ends (B, X) 43.6%, the back 22.4%. Before: outside 22%, slots 52%, back 26%.
- **What changed:** the nickel's linebacker side (section 30), the outs concept and the concept mix
  (section 13), the checkdown waits 1.5 s after the set (section 14), and **the tight end is a player**
  (`Team::tight_end`, person `kPersonTE`): he plays the tight end's slot - receiver 1 when he lines up
  left, receiver 2 right - in every personnel with a tight end, with his own receiving ratings
  (default: speed 70, 114 kg); `te_block` stays his blocking. (Before, whichever of receivers 1 and 2
  stood at tight end was "the tight end", so no tight end could be rated or valued.)
- Tried and dropped: a 1.2 m window bar for 20+ air yards (outside targets up 3 points, but sacks
  fell to 1.9 a game and interceptions rose to 1.05); letting a man trailing a deep receiver close
  slower on the ball (it opened the seams, not the outside; sacks 2.0).
- League (400 games, default teams): 21.1 points, 66.9% complete, 7.07 yards an attempt, 2.69 sacks,
  0.82 interceptions a team.

### Step 3: the back
- **Measured first** (2,000 paired games, 99 against 75): his whole rating set +4.0 a game; the
  power ratings (break tackle, trucking, balance) +2.0, speed +1.3, elusiveness +0.5, vision and his
  receiving about 0. A 99 back made 5.0 yards a carry against 4.0 (real elite backs gain about half a
  yard a carry over expected).
- **The change** (section 18): in the tackling model every carrier term is x0.4 of what it was and
  every tackler term x1.3, around 75 (even ratings play the same; the open-field tackling tuner is
  unchanged at 75). Trucking's push on the pile stays as it was (a test checks that trucking alone
  moves it; the brief named the broken tackles and elusiveness).
- **After:** a 99 back +2.2 a game (4.7 a carry), a 60 back -1.5. What's left is mostly his speed
  (+1.35 alone), a physical rating every player shares, which the pass left alone.
- League (400 games): 22.0 points, 4.07 a carry.

### The back, again (Rob 2026-11-21: small in the middle, big at the top)
- Rob: a top back has a big impact, so elusiveness isn't cut. Step 3's carrier share (0.4) is undone.
- **Measured first:** a back with 60 elusiveness ran better than a 75 (+0.90 a game), and 99 was only
  +0.53. The AI's move menu was a switch on elusiveness against break tackle, and at even ratings the
  power menu was worth 0.28 yd a carry more. Lowering elusiveness by one point gained +0.81.
- **The change** (section 18): one move mix for every carrier. Every rating now helps only its own
  moves: elusiveness -0.21 / +0.93 at 60 / 99, power -0.86 / +1.43 (3,000 games, the in-between mix).
- **Gang tackling** (Rob's item 2): tried - each free tackler within 3 m took 0.06 off the miss and
  added 0.06 to the wrap. It cut a 99 back (+2.32 -> +1.79) and left a 60 back as he was (-2.45),
  the opposite of the shape Rob wants, so it isn't in.
- **Usage** (section 2, the backs) and **the run threat** (section 12).
- **Not solved:** kick-return touchdowns and the middle of punt returns. Step 3 wasn't their cause
  (returns didn't move with the carrier share back): 71% of the kick returns that go 40+ yards end with
  a coverer level or in front, cutting him off at an angle; a faster returner (94) or a lighter ball
  cost (2%) only made 40+ returns more common (9%; NFL 4.2%), still no touchdowns.

### Round 4 (Rob, 2026-11-21: elite profiles, the pressure split, a real bench back)
- **The grid's profiles** (tools/tune; backlog #57's first numbers): a slot's skills go to the level,
  its speed only to its position's sourced profile - the combine 40 tiers in
  docs/research/position-profiles-and-pressure.md, converted at v x (the 40's gap) / (the average 40 -
  0.9 s), 0.02 m/s a rating point:

  | Slot | Default | Profile at 99 | Profile at 60 |
  |---|---|---|---|
  | Wide receivers | 75 | 92 | 70 |
  | Tight end | 70 | 82 | 63 |
  | Back | 75 | 84 | 63 |
  | Corners, nickel | 75 | 85 | 72 |
  | Safeties | 75 | 87 | 71 |
  | Mike | 75 | 92 | 68 |
  | Sam / Will | 70 | 87 | 63 |
  | Tackles (linemen's speed scale) | 50 | 64 | 45 |
  | Guards, centre | 75 | 91 | 73 |
  | Interior tackles | 75 | 86 | 72 |
  | Ends | 83 | 97 | 78 |

  Strength, the QB, the kickers and the special teamers keep the level (no sourced tiers).
- **The back's replacement test:** a cell at a real bench back - skills 68 (the sim's backups are 7
  under), speed 63 (the backup tier).
- **Cover 1 Robber and Rat** (section 12; it replaced a first version that sent the safety by a rating
  rule) and **the interior grip** (section 16). The back's
  pickup uses his blocking (section 13, pickups).
- **The pressure split, measured** (even teams; NFL from PFF 2017): the ends now make about 34% of the
  sacks, interior linemen about 27%, blitzers 38% (NFL about 58 / 30 / 12). Of all sacks, 28% are a
  blitzer whose assigned pickup never got hands on him. The next step is the pickups' timing and
  the ends turning their wins (29% of rushes) into pressure. The interior is now right.

### Step 4: the line
- **Measured first:** a 99 left end was worth +4.7 (5.4 sacks a game against a 75 tackle; real
  elite edge rushers add about half a sack a game), a 99 tackle about +1 (a 60 tackle -2.6). The
  one-on-one drill was a cliff: an average blocker lost 25% of reps to an average rusher and 70% to
  one a single tier better. Single ratings: a 99-strength end alone was +3.6 and 4.3 sacks - in a
  push a small force edge wins nearly every rep, and a pass blocker only needs to stall, so the
  rusher gains far more from it than the blocker.
- **The changes** (section 16; all the same at 75): the counter weighs technique and the move's
  skill equally; line play reads its ratings at 75 + 0.6 x (rating - 75); strength's force spread
  300 N per unit (was 650); the chip and the full slide go to the edge with the bigger mismatch over
  his tackle (a great tackle sends the help to the other side). One-on-one, a 99 end against a 75
  tackle now wins 49% of reps (61% before), a 99 tackle against a 75 end loses 10.5%.
- **Calibration:** the flatter line gave 2.9 sacks a game; the QB's slip chance at arm's reach is
  0.19 at 75 (the break-sack stand-in 0.5 -> 0.7; section 14). Holding (discipline) isn't flattened.
- League (400 games): 21.9 points, 2.76 sacks, 4.01 a carry, 7.14 a pass.

### Round 2 (Rob's answers, 2026-11-20)
- **The line flattened only at the top** (section 16): ratings above 75 read at 75 + 0.6 x (rating -
  75), below 75 at full spread. A 60 left tackle costs 2.6 points a game again (1.9 after step 4).
- **Short routes** (section 15): on a throw under 15 m of air the contest is x max(0.3, 1 - 2.5 x (the
  receiver's route running - 0.75) + 3.0 x (the closest defender's man coverage - 0.75)) - on deeper
  throws the defender's term only; and a route runner catches it in stride - the catch's difficulty
  (which sets the speed it costs him) x (1 - 2.5 x (route running - 0.75)).
- **The star's side** (section 14): a concept designed to one side (dagger, mesh) is mirrored - routes
  and read - when the other side's #1 is the better receiver by more than 0.05 of quality. (Designed
  left, dagger's deep dig always went to receiver A: a 99 WR2 was worth a third of a 99 WR1.)
  **QB realism step 5 (2026-11-22): both sides by the look.** When neither #1 is clearly better, Dagger
  and Mesh are read like the symmetric concepts (section 14's side score: underneath defenders, the
  post shaded away, the down safety, his better receiver, the noise), plus a lean of 1.0 to the side
  they're drawn for; if the score picks the other side he flips them at the line (only when the play draws the flip:
audit F6, 2026-12-09 - no play does yet, so they keep their drawn side and he reads them there) - routes and read,
  A's route to Y and B's to X - before anyone moves (and the 3rd-down sticks adjustment is redone). Not
  in 7-on-7 or for the classic QB. (T: with no lean, by the look alone, flips cost Dagger and Mesh
  0.4-0.5 yards a dropback and the league 0.8 points a game; with a lean of 0.5 a flipped Dagger made a
  yard less than a drawn one. The drawn side has the formation's strength - the tight end's side - on
  its side, which a flip doesn't move.) Measured (400 games): flipped on about a fifth of their calls;
  Dagger 5.30 yards a dropback (5.50 before), Mesh 6.03 (6.02); a 99 #1 on the other side gets it 40
  times in 40; league 22.0 points, 2.70 sacks.
- The back's speed is left alone (Rob: breakaway runs are real); the gap to the receivers closes from
  their side. League (400 games): 21.8 points, 2.77 sacks, 7.17 a pass.

### Round 3 (Rob, 2026-11-21: the tight end and the right tackle)
- **The tight end's window** (section 15): a tight end (in-line, flexed or a wing) gets 0.5 of the
  route runner's part of the catch window and of the in-stride catch; wide receivers and the back keep
  all of it. (Round 2 made a 99 tight end +2.9 a game, over half the QB.)
- **The right tackle** (section 1, the count): on a pass the back always stood on the QB's right, so
  the right side had a pickup and a chip next to it. The left end drew 25% more pressure than the
  right on even teams, a 60 left tackle gave up 4.4 sacks a game against a 60 right tackle's 4.0, and
  a 99 right tackle was worth a quarter of a 99 left tackle. Now the back lines up away from the tight
  end (10 personnel: by the seed), and a defender in the middle no longer counts as the left side's
  threat. Even teams: pressure from each end 2.3% / 2.4% of dropbacks; a 60 left / right tackle 4.16 /
  4.18 sacks a game.

## 32. Tendencies (#74)

Approved by Rob 2026-11-22; R: docs/design/proposals/74-qb-styles.md (A2's table). **Ratings are how well;
tendencies are what he chooses.** A tendency never adds quality: it changes his choices and the spread of
outcomes, and his ratings decide whether the choice works. Tendencies come in on 1-20 (10 = neither end) and the
sim reads them on 0-100 (`tendency.h`: `tendency_100` maps 1 -> 0, 10 -> 50, 20 -> 100; the common **lean** is
x(0.2 + 1.6 t/100), x0.2 at 1, x1 at 10, x1.8 at 20). At 10 every rule below plays as before (400-game league:
identical). The QB's four are in section 14 ("The QB's tendencies"); aggression, shoots gaps, willingness, reach
for it and patience were read before #74 (sections 17, 18, 23).

**The defence** (tendencies step 3, 2026-11-22). Measured with `tune --qbstats 400 --probe ID --te T`: the whole
home defence (or its four rushers) at 1 / 20, the rest 10, counting the away offence against it; the value is
the grid probe (2,000 fast-mode games, points a game for the side that has it, give or take 0.2-0.4):

- **Ball hawk** (`SkillRatings::ball_hawk`; defenders): on a ball he can play - undercutting it in the air or at
  the catch - the pick chance x the hawk and the swat chance x(2 - the hawk); the hawk is half the common lean,
  0.6 at 1 to 1.4 at 20 (`hawk()`). His ball skills set both chances.
- **Hit or wrap** (`hit_or_wrap`; tacklers): picks the tackle (Rob 2026-12-05, section 18) - the big hit with chance
  t/100, else the wrap-up; the big hit misses +0.05, wraps -0.10 and its fumble chance is x1.8, the wrap-up -0.05,
  +0.10, x0.2 (the old ends: it was +0.10 h on the miss, -0.20 h on the wrap, x(1 + 1.6 h), h = t/100 - 0.5 - the
  same on average). His tackling and hit power still set the base chances.
- **Goes for sack** (`LinemanRatings::goes_for_sack`; rushers): an edge rusher's arc is 1.3 m outside his man
  x(1 + 0.2 h) (the hunter's wide speed rush), and a hunter bends up to 2 m x 2h deeper than the QB (he can run
  past him); his moves go inside 20% x the lean of the time (4% at 1, 36% at 20); and on a designed run a hunter
  rushes upfield, at the QB's launch spot on his side, for 0.8 s x 2h before he plays the run. A disciplined
  rusher (below 10) keeps a tighter lane and plays the run at once.

| Whole unit at 1 / 20 | What moves | Value |
|---|---|---|
| Ball hawk | interceptions 2.2 / 3.0% of attempts; broken up 19.5 / 16.8%; completions 61.9 / 63.7%; 20+ yd completions 8.9 / 9.2% | -0.25 / -0.01 |
| Hit or wrap | tackles missed 3.4 / 6.2% of attempts; forced fumbles 0.17 / 0.55 a game; 20+ yd completions 8.6 / 10.2% | -0.25 / -0.81 |
| Goes for sack | sacks 6.6 / 9.3% of dropbacks (2.81 / 3.39 a game); scrambles 5.2 / 4.3%; yards a carry against 4.30 / 4.37 | -0.32 / -0.22 |

(T: a tighter arc for the hunter took sacks *down* - the wide arc is the speed rush that beats the tackle - so the
hunter got the wide one; a 0.3 arc lean put sacks at 12% of dropbacks, too wide a spread.)

**Carriers, receivers and returners** (tendencies step 4, 2026-11-22). L = 0.6 + 0.8 t/100 (0.6 at 1, 1.4 at 20)
where a "half lean" is named:
- **Seeks contact** (`seeks_contact`; every carrier, the QB on his own carries): the AI carrier's move mix -
  juke 0.45 x(2 - L), spin 0.10, stiff-arm 0.30 x L, truck 0.15 x L, rescaled to 1; a big hit's fumble chance
  x(1 + 1.2 (t/100 - 0.5)) (x1.6 at 20, x0.4 at 1: he fights for yards and exposes the ball); below 10, an AI
  carrier within 2 yd of the sideline with a defender within 2.5 yd steps out of bounds - every 0.1 s with
  chance 0.6 x (0.5 - t/100) (0.3 at 1); and the AI QB's slide on a scramble comes with a defender 3 yd x(1 -
  1.32 (t/100 - 0.5)) away (5 yd at 1, 1 yd at 20). His break tackle, trucking and ball security decide how it goes.
- **Goes over the middle** (`over_middle`; receivers): a contested catch within 10 yd of the middle pays the
  contest's cost x(2 - L) - he goes up for it, or shies from the hit - and a tip off his hands there is x L as
  likely. His hands and ball skills set the base.
- **Bounce** (`bounce`; the back): in his lane read, a lane outside the hole (toward the sideline he's running
  to) is worth 1.0 m x (the lean - 1) more (+0.8 m at 20, -0.8 at 1). His vision (the misread) and speed decide
  whether it's there.
- **Fair catch** (`fair_catch`; punt returners): he calls it with the nearest coverer 0.55 s x the lean from the
  catch (0.11 s at 1, 0.99 at 20). **How well he judges it** reads his returns rating (#89 T3-31): on each punt he
  misjudges how soon the coverage gets there by a normal error of sd 0.8 x (1 - returns) s (a 50 0.4 s, a 95 0.04 s;
  unsent, none). A poor judge fair-catches punts he could have run back and runs some into the coverage. Measured
  (test, 6,000 punts from the 35): fair catches 29% of the punts he gets to at 35, 16% at 95 (16% unsent); lost muffs
  stay rare (a muff is only lost with a coverer within 3 yd): 4 against 1 in 6,000.

| At 1 / 20 (the rest 10) | What moves | Value |
|---|---|---|
| The back seeks contact | yards a carry 4.43 / 4.58; steps out 0.71 / 0 a game; turnovers 1.09 / 1.22 a game | -0.39 / -0.21 |
| The receivers (and TE) seek contact | step out 2.7 / 0 a game; yards a pass attempt 7.15 / 7.40 | -0.79 / -0.05 |
| The QB seeks contact | yards per scramble 5.4 / 11.7 | -0.65 / +0.40 |
| Receivers over the middle | completions 62.5 / 64.3%; yards a pass attempt 7.27 / 7.59; broken up 18.1 / 16.7% | -0.20 / +0.33 |
| The back bounces | runs taken outside the hole 23 / 39%; yards a carry 4.40 / 4.74; yards before contact 2.55 / 2.87 | -0.74 / +0.07 |
| The returner fair-catches | fair catches 12 / 58% of punts; taking over at the 24.9 / 23.3 | -0.62 / -0.30 |

**The game plan's dials** (#74 A5; tendencies step 5, 2026-11-22; `Team::plan`, `GamePlanDials`). Each unit's
tendencies are moved by its dial, -3..+3 points on 1..20 (`tendency_shift`: back to 1..20, moved, kept to 1..20,
and back; a dial of 0 leaves a tendency exactly as it was), once at kickoff on the game-day ratings. Management
will send each player's own effective lean (his coachability, the game-plan coach's game preparation, the odd
freelancer); until then a dial applies straight to every player in the unit.
- **QB - Play it safe (-) <-> Take shots (+):** throws deep, aggression and scramble +dial; throw away -dial.
- **Defence - Disciplined (-) <-> Gamble (+):** every defender's and base linebacker's aggression, ball hawk and
  shoots gaps, and the four rushers' goes for sack, +dial.
- **Carriers - Protect the ball (-) <-> Fight for yards (+):** every receiver's, the tight end's and the back's
  reach for it and seeks contact, and the QB's seeks contact, +dial.
- **Returners - Safe (-) <-> Take chances (+):** the returner's fair catch -dial.

Measured (one team's dial at -3 / +3, the other 0; 400 games; the value is the grid probe, 2,000 fast-mode games):

| Dial at -3 / +3 | What moves | Value |
|---|---|---|
| QB | depth of target 7.4 / 8.4 yd; scrambles 3.3 / 6.3%; throwaways 5.5 / 4.3%; sacks 6.6 / 8.2% of dropbacks | -0.22 / -0.48 |
| Defence (against it) | forced fumbles 0.36 / 0.48 a game; interceptions 2.3 / 2.5%; broken up 18.9 / 17.6%; yards a carry 4.76 / 4.42 | -1.07 / -0.31 |
| Carriers | stepped out 1.7 / 0 a game; forced fumbles against them 0.39 / 0.52 a game; scramble yards 6.8 / 8.3 | -0.69 / -0.19 |
| Returners | fair catches 37 / 22% of punts | -0.26 / -0.16 |

Situation defaults (protect a lead, the two-minute drill) and the coordinators setting the dials from the opponent
report are management's (#74 A5); the sim takes the dial values it's given for the whole game.

**Style stats** (#74 A6; tendencies step 6, 2026-11-22; `Game::style(team, person)`, `StyleLine`): per player per
game, counted from the plays (they change nothing on the field). Management's box score and season export read
them; `tune --game 1 --log` prints them after the final score.
- **The QB:** dropbacks; throws (not throwaways or scrambles), their total depth of target and time to throw (for
  the averages); scrambles; throwaways.
- **Defenders:** targets with him the nearest defender to the target at the throw (`covered_by`), 20+ yd
  completions among them (big plays allowed), interceptions (a dropped lineman's too), missed tackles (every
  whiff, credited to the man who whiffed), forced fumbles (the tackler whose hit knocked it out).
- **The back:** designed carries, yards before contact, carries taken outside the hole (`bounced`: more than a
  yard outside the designed hole, toward the sideline he ran to).
- **The returner:** punts fielded or fair-caught (not those let go), fair catches.

**Per-player stats** (2026-11-25; the UI review's box score and player pages, #14's data hub; `Game::player_line(team,
person)`, `StatLine`): each man's box-score line for the game, credited from each play's report at the same point
the team's stats are (after a flag that wipes the play out; not on a two-point try), so a team's lines add up to its
totals. The kicker and punter aren't on the game-day roster's people, so their lines are separate
(`Game::kicker_line(team)`, `punter_line(team)`); returns go on the returner's own line.
- **The QB:** attempts (throwaways count, as the team's), completions, yards, touchdowns, interceptions thrown, sacks
  taken and their yards. A kneel is his carry for -1.
- **Rushing:** the carrier's attempts, yards and touchdowns: the QB on a scramble, keep or sneak, else the back.
- **Receiving:** targets (throws at him, not throwaways), catches, yards, touchdowns; lost fumbles go to the carrier.
- **The defence:**
  - **Tackles:** the tackle and the assist are the first two still holding the carrier as he goes down; with nobody
    holding him (a big hit, a torn grip), the last man to get hands on him has the tackle. None on a touchdown, out of
    bounds or a sack (the sack is the rusher's).
  - **Sacks, pressures and picks:** sacks; pressures (the rusher who got within 2 yd first); interceptions.
  - **Pass breakups:** the defender who knocked the ball down, a dropped lineman's tip included. A contested ball
    nobody touched isn't one.
  - **Missed tackles and forced fumbles.**
- **Snaps:** each man's offensive or defensive snaps.
- **Kicking** (2026-11-25): field goals attempted and made, in all and by distance (0-19, 20-29, 30-39, 40-49, 50+, the
  NFL box score's bands), the longest made; extra points attempted and made. A blocked kick, or a bad snap that never
  gets a kick away, is a missed attempt, as in the team's count. The distance is the line of scrimmage + 17.
- **Punting** (2026-11-25): punts; gross yards (the line of scrimmage to where it came down; 0 for a blocked punt); net
  yards (the line to where the receivers take over, as the team's net; a return touchdown is -(100 - line)); the
  longest; inside the 20 (taken over at their 19 or closer, not a touchback, a muff or a return touchdown);
  touchbacks; blocked.
- **Returns** (2026-11-25): the returner's kickoff and punt returns (a kick he fielded and ran back, touchdowns
  included), the yards of the run after the catch (before any return-team flag) and touchdowns; his fair catches.
  A muff the kicking team recovers isn't a return. Tackles on the kick units aren't in the lines yet.

**The play record** (2026-11-25; #14 Part A1, docs/handoffs/analytics-hub-brief.md; `Game::plays()`, `PlayRecord`):
one record per snap, in order, filled where the stat lines are credited, so for every game the records add up to the
lines and the team's totals (a test checks it). It's 104 bytes a snap, ints only, about 17 KB a game. It records the
sim's own facts; the models and metrics on top are Management's.
- **Kinds:**
  - a pass (throwaways and interceptions included), a designed run, a scramble, a sack, a kneel;
  - a punt, a field goal, an extra point, the two-point try, a kickoff, an onside kick;
  - a fake punt or field goal (a roll: yards and the first down only);
  - "no play" (a false start or offside: the flag only).
  - A spike is a kind, but the sim doesn't call one yet.
- **The situation** before the snap: quarter, clock, offence, down, distance, yard line, both scores and timeouts.
  The *next* situation is the following record's.
- **The call:**
  - personnel; the pass or run called; under centre, play-action, motion;
  - box count, rushers sent, blitz (5+);
  - the coverage with its family: man (Cover 1, 2-Man, Cover 0) or zone; shell 0 (no deep safety), 1 (single-high:
    Cover 1, 3, 3 Match, fire zone) or 2 (two-high).
- **People** (Person ids):
  - passer, intended receiver, ball carrier;
  - tackler and assist, the defender covering the target, the first pressurer, sacker, interceptor, forced fumble,
    pass breakup;
  - kicker or punter, returner;
  - the five eligibles, and which of them ran a route (not kept in to block).
- **Pass detail:** where the ball came down past the line, time to throw, separation at the throw and at the catch,
  the read he threw on, yards after the catch; pressured, contested, dropped, thrown away, a blind throw.
- **Run detail:**
  - yards before and after first contact; missed tackles (with the first three missers); bounced outside;
  - stuffed (no gain or a loss).
- **The line** (a dropback still going at 2.5 s): for each down rusher, who was blocking him then and whether he had
  beaten his block by 2.5 s; each lineman still holding a rusher then.
- **The result:** yards, first down, touchdown, turnover, safety.
  - **A flag:** the foul, on which team, accepted or declined. An accepted flag's play isn't counted, and neither
    are the two-point try's stats.
- **Kicks:** distance (a punt's is the gross), made or blocked, the punt's net, inside the 20, touchback, the
  result, the return's yards.

**The soak** (tendencies step 7, 2026-11-22; `tune --soak N [--soak-games G]`, docs/tuning-tendencies.txt): every
player on both teams gets random tendencies (10 + a bell-curve roll, sd about 3, kept to 1..20), ratings all 75;
N home teams play G games each. 320 x 10: QBs' depth of target 6.1-9.6 yd (10th-90th 7.2-8.7; real starters
~6.5-9.5); by quartile of the tendency, scrambles 2.7 -> 5.9% of dropbacks, throwaways 3.5 -> 5.5%, depth of
target 7.5 -> 8.4 yd, interceptions 2.3 -> 2.5% (throws deep + aggression), the defence's interceptions 2.50 ->
2.70% (ball hawk), missed tackles 4.25 -> 4.63% and forced fumbles 0.38 -> 0.41 a game (hit or wrap); the points
margin moves less than a point a game with any of them. With random tendencies the league scores 20.9 points a
team (22.0 with every tendency at 10): the low ends of several tendencies cost more than the high ends gain.

**Patience** (Rob 2026-11-22; `SkillRatings::patience`; the back): it was a fixed 0.5 in his press (section 17,
"Press and patience"); now it's his tendency, 10 playing as before (the league identical). Patient (20): he runs
his track at 70% speed and commits 1.8 yd behind the line, later in time, so he reads longer; downhill (1): full
speed, committing 1.0 yd behind it. His vision decides how good the longer read is (the misread spread). Not on
the carriers' dial (that dial is "fight for yards", reach for it and seeks contact; patience is how he reads).
Measured (the back at 1 / 20, 400 games): yards a carry 4.62 / 4.34, yards before contact 2.70 / 2.63; value
+0.17 / -0.11 points a game (grid probe, 2,000 games; give or take 0.35). In the sim the downhill back gains more:
the read rarely finds more than the track already had.

**Evening the ends** (Rob 2026-11-22, tendencies review question 3: each tendency's two ends of similar value;
give the weak end its real payoff where there is one). Each tendency at 1 / 20, the rest 10 (grid probe, fast
mode, 2,000 games; points a game, about +-0.35 each), before -> after:

| | Change | Before | After |
|---|---|---|---|
| QB throws deep | the help defender he doesn't see: x(0.5 + throws deep) - a checkdown QB misses it half as often, a gunslinger half again as often | -1.30 / +0.89 | -0.80 / +0.05 |
| Defenders' aggression | a tackle's miss chance +-0.04 at 100 / 0 - the patient one arrives under control (Rob 2026-12-05: now how often he breaks down, section 18) | -1.07 / +0.43 | -0.73 / -0.17 |
| QB throw away | the strip-sack (pocket, above) is the holder's cost; the lean halved (x0.6 to x1.4); and a QB above 10 won't force a pressured throw (the bar +1.2 m x (throw away - 0.5)) | +0.93 / -0.30 | +0.35 / -0.20 |
| Over the middle | the contested catch x0.8 to x1.2 (was 0.6 to 1.4); a tip in traffic x L twice | -0.44 / +0.79 | -0.22 / +0.37 |
| QB seeks contact | the slide 4 yd at 1, 2 yd at 20 (was 5 / 1) | -0.42 / +0.59 | -0.26 / +0.29 |
| Goes for sack | the edge arc x(1 +- 0.05) (was 0.1) | -0.93 / -0.28 | -0.78 / -0.18 |
| Dials: QB / defence / carriers | (from the above) | -0.34 / +0.53; -0.97 / +0.31; -0.72 / +0.31 | -0.20 / +0.17; -0.56 / +0.46; -0.49 / +0.36 |

The back's bounce (+0.06 / +0.08) and receivers seeking contact (-0.48 / -0.31) were already even after the
swings and screens. Several tendencies now cost a little at *both* ends (aggression, goes for sack, receivers
seeking contact): the sim is tuned around 10. With random tendencies for everyone (`tune --soak 320`) the league
scores 21.3 points a team against 22.1 at 10 - re-centre once management seeds real tendencies (Rob's plan).

---

## 33. Ratings index (#89)

Every player rating, what it means (Rob's definitions, #89 appendix), and where the sim reads it. **Updated in the
same commit as each wiring step** (plan: `docs/handoffs/sim-ratings-wiring-plan.md`). Steps: 0 and A-I are Tier 1,
"T2-n" and "T3-n" are the plan's Tier 2 and 3 items. Ratings reach the sim through
`mgmt/include/footballmgmt/sim_team.h`; "blended" means averaged with other ratings there, so the rating counts but
not on its own.

**#184 names (2026-12-09).** The sim now uses management's rating names; older entries in this rulebook keep the old
words, read them as the new:

| Old name | Now | What changed beyond the name |
|---|---|---|
| agility | quickness (item 14) | - |
| jumping reach | jumping (item 7) | - |
| anticipation | trigger (item 46) | - |
| play recognition | reading the offense (item 71) | - |
| coverage recognition, finding space | reading the defense (item 71) | the QB's post-snap read and a blocker's pickup read (stunts, blitzers) are reading the defense (items 71-72) |
| a rusher's anticipation | his own reading the offense (item 38) | his jump at a pass reads it (batted balls); unsent, his trigger as before. A blitzing defender brings his own |
| trucking | leg drive (item 129) | one rating: the truck move, churning through contact and the pile (unsent leg drive used to churn as break tackle) |
| hands | catching (item 137) | - |
| ball skills | acrobatic catch (item 150) | the stand-ins (breakups, interceptions unsent) still read it |
| hustle (0-99) | motor, a 1-20 trait (item 64) | read as motor / 20 (20 / 15 / 10 / 6 play as the old 99 / 75 / 50 / 30); a trait, so tiring, an off day and momentum no longer lower it; a loafed snap still sets it to nothing |
| leadership, recovery, hustle, finding space | off the rating card (items 63, 64, 71) | leadership and motor are traits; recovery was cut |

Also from management's side: the hidden trait healing is now named **recovery**; the sim's recovery rating falls back
on stamina. **Concentration** is cut from players (coaches keep their own; the sim card keeps the key until item 140
lands). The sim's card uses management's keys directly (`sim_team.h` no longer translates). Measured at batch end.

| # | Rating | Meaning | In the sim |
|---|---|---|---|
| 1 | Speed | Top speed | Read: everyone's top speed (14, 16, 17, 18, 24) |
| 2 | Acceleration | Burst to top speed | Read in 39: everyone's push the way he's going, running free (#89 13-15). No longer blended into rushers' speed |
| 3 | Agility | Quick feet in tight spaces at low speed: a jump cut in the hole, a stutter at the line, mirroring a release, a pocket side step, a DT's lateral step | Read in 39: everyone's sideways and braking push at low speed (#89 13-15) |
| 4 | Change of direction | Turning hard at full speed: a cutback, a deep out, a safety reversing, a returner zig-zagging | Read in 39: everyone's sideways and braking push at full speed (#89 13-15) |
| 5 | Balance | Staying up in contact | Read in 16, 18 |
| 6 | Strength | Raw power everywhere | Read in 16, 17, 18 |
| 7 | Jumping reach | High balls, breakups at the catch point, batted balls, kick blocks | Read in 15: the catch point and batted balls at the line (a lineman's against his position); in 19: field goal and extra point blocks (#89 T2-16) |
| 8 | Stamina | What a play costs him in energy | Read in 25 |
| 9 | Toughness | Less wear per hit; plays through an in-game injury | Management (wear, injuries) and the game (#93, section 42): no longer moves his injury chance (184 item 30, 2026-12-09); the dip when he plays hurt, x(1.25 - 0.75 x toughness / 99) |
| 10 | Recovery | Energy back between plays (in game) and through the week | Management (weekly). In game: read in 25 (the rate energy comes back between plays) |
| 11 | Anticipation | Reacting before it develops | Read in 2, 10, 14, 16; alone for everyone since #89 C (the defenders' play recognition and the linemen's pre-snap are their own) |
| 12 | Play recognition | Diagnosing the play: run or pass keys, play action, screens | Read in 2, 14 (play-action bite), 16, 17; 11 and 40 (how far he follows the QB's eyes, how long a pump fools him; #98). No QB job since #89 B (coverage recognition took his post-snap read) |
| 13 | Scheme discipline | Follows the play design: run fits, contain, staying home, route depth, no busts | Read in 34 (busts, under 75) |
| 14 | Pre-snap | Everything before the snap: the QB's read, the centre's calls, the Mike's and safeties' calls | QB: read in 14. Centre: read in 10 (the protection call, #89 C). The Mike and the safeties: read in 35 (alignment, #89 H) |
| 15 | Leadership | Management voices; on the field, momentum swings | Management (voices) and the game (#90, section 43): a swing against him moves his ratings up to half as much (at 20); the plays he makes push the meter up to x1.2 (from 12) |
| 16 | Hustle | Effort, motor | Read in 2 (chasing a play going away) and 17 (finishing a block: the late shed and the wall; #89 T2-26) |
| 17 | Arm strength | Throw speed | Read in 14 |
| 18 | Short accuracy | Placement under 10 yd | Read in 14 |
| 19 | Medium accuracy | Placement 10-19 yd | Read in 14 |
| 20 | Deep accuracy | Placement 20+ yd | Read in 14 |
| 21 | Throw on the run | Accuracy with his feet moving, any throw | Read in 14 (the moving throw: placement and velocity) |
| 22 | Throw under pressure | Accuracy with a rusher on him or hit as he throws | Read in 14 (the pressure factor on placement) |
| 23 | Play fake | How long play action fools defenders; how well pump fakes work | Read in 14 (how long the play-action bite and the rush's read last) and 40 (how long a pump fools its biters, #98) |
| 24 | Break sack | Shaking a rusher with a hand on him | Read in 14: the slip roll at arm's reach (#89 T2-24) |
| 25 | Release speed | Time from decision to ball out | Read in 14 (the release) |
| 26 | Pocket presence | Feels the rush and picks the right move: step up, slide or leave, toward his protection, by the right lane | Read in 14 (the pocket: step up, escape, bailing, lanes; the pressure throwaway). Still slipping a sack until break sack (#89 T2-24) |
| 27 | Progressions | How well he works his reads: first, second, third, checkdown, on time, in order, no locking on | Read in 14 |
| 28 | Ball security | Fumbles | Read in 18 |
| 29 | Vision | Reading holes | Read in 17; returners blended with returns (24) |
| 30 | Break tackle | Breaking through off-centre and arm tackles | Read in 18: the wrap chance and the grips (#89 T2-25) |
| 31 | Leg drive | Falls forward, pushes the pile | Read in 18: the pile, the truck move, legs through contact (#89 T2-25) |
| 32 | Stiff arm | The stiff-arm move | Read in 18: the shove and its miss and wrap help (#89 T2-25) |
| 33-37 | Spin, dead leg, jump cut, hurdle, stop and go | Each its own move | Read in 18 by situation (#89 T3-32): the spin while spinning; a tackler going low the hurdle, from the side or behind stop and go, in front the jump cut (slow) or dead leg (at speed). Their average is still elusiveness (24, the back's quality). The jump cut moves nothing yet (18) |
| 38 | Catching | Hands | Read in 15 |
| 39 | Catch in traffic | Every non-spectacular catch with a hit coming | Read in 15: the contested catch and the swipe (#89 T2-17) |
| 40 | Spectacular catch | Acrobatic and off-target catches | Read in 15: the placement and adjust costs (#89 T2-17) |
| 41 | Ball tracking | Adjusting to the deep ball | Read in 15 |
| 42-44 | Short, medium, deep routes | At each depth: sharp breaks, efficient routes, creating separation | Read in 7, 13, 15: each route reads its depth (#89 C); the mean in 13 and 14 |
| 45 | Release | Beating the press jam | Read in 7 |
| 46 | Hand fighting | The receiver against route squeeze downfield | Read in 7: the downfield contest (#89 T3-28) |
| 47 | Coverage recognition | Reading the coverage (man or zone, one or two high, rotations, disguises) and adjusting: catchers' option branches and zone windows; the QB's post-snap read | Catchers: read in 13 (the man-or-zone read, settling against zone). QB: read in 14 (his post-snap read: man or zone, the rotation; `recognition`) |
| 48 | Pass block power | The punch: stopping the rush early, knocking him off his path | Read in 16 (the punch's force, the punch counter; #89 D) |
| 49-50 | Pass block technique, footwork | Pass protection | Read in 16 on pass plays (#89 D) |
| 51 | Run block power | Driving a defender off the ball | Read in 16, 17 on designed runs (the win roll's drive, the punch; #89 D) |
| 52-53 | Run block technique, footwork | Run blocking | Read in 16, 17 on designed runs (#89 D) |
| 54 | Lead block | The fullback or tight end leading through the hole | Read in 22: the fullback's lead and a tight end's insert (#89 T2-23) |
| 55 | Blocking in space | Stalk blocks, return blocks | Read in 17 (a receiver's wall on runs and screens; #89 T2-27) and 24 |
| 56 | Speed rush | Speed and bend | Read in 16: the edge's arc and the corner (#89 T2-22) |
| 57 | Power rush | Power moves | Read in 16 |
| 58 | Technique rush | Hands and moves | Read in 16 (the swim and spin alone since #89 T2-22; was averaged with speed rush) |
| 59 | Get-off | The rusher's first step | Read in 16 |
| 60 | Double teams | Holding up against two blockers; a gate on power rush against a double | Read in 10 (the gate under a pass double) and 16 (the run combo) (#89 T2-21) |
| 61 | Block shedding | Getting off blocks | Read in 16, 17, 24 |
| 62 | Tackling | Making the tackle | Read in 18 |
| 63 | Hit power | Big hits, forced fumbles | Read in 18; 41 (a zone defender's hit at the catch, #112) |
| 64 | Pursuit | Angles to the carrier | Read in 2, 18 |
| 65 | Anchor | Not getting pushed back (pad level, base, sinking the hips) | Defensive linemen: read in 16 (the hold). Blockers: read in 16 (the pass-block anchor; #89 D) |
| 66 | Man coverage | Positioning and trail in man | Read in 7 (the trail distance) and 8 (rubs) |
| 67 | Zone coverage | Zone depth and landmarks, handing off routes, breaking on throws in his zone | Read in 4 (how tight he sits under a route; how far past his area he reaches - his landmarks), 6 (breaking on the throw) and 15 / 41 (a zone defender contests the catch by it, #112). Hand-offs: a lapse on one picks the man up late, by concentration and zone coverage (section 41) |
| 68 | Press | The jam | Read in 7 |
| 69 | Coverage footwork | The defender's technique: backpedal, transitions, breaking on routes | Read in 7 (the pedal, the bucket step) |
| 70 | Flip hips | Turning to run with verticals and double moves | Read in 7 (the hip turn) |
| 71 | Pass breakups | The breakup chance | Read in 14, 15 (every knockdown and the contest at the catch point) |
| 72 | Interceptions | The pick chance | Read in 14, 15 (every pick chance) |
| 73 | Route squeeze | Pinning a receiver to the sideline, capping his speed | Read in 7: the downfield contest, capping a vertical's speed at 0.93 of the defender's, and the sideline pin (0.88, the ride outward, the catch's cost; #89 T3-29) |
| 74 | Kick power | Distance | Read in 24 |
| 75 | Kick accuracy | Accuracy | Read in 24 |
| 76 | Punt power | Distance | Read in 24 |
| 77 | Punt accuracy | Placement | Read in 24 |
| 78 | Long snap | Operation time, the odd bad snap | Read in 24: the snap's time, the block odds, bad snaps (#89 T3-30) |
| 79 | Returns | Fielding cleanly, the fair-catch decision | Read in 24 (the muff) and 32 (judging the fair catch) (#89 T3-31; it was averaged into the returner's vision and elusiveness, which are now his own) |

**The full card** (#92, Rob 2026-12-02: "all players should have all ratings"). Every player in the sim carries all
79 on-field ratings (`RatingCard`, `sim/include/footballsim/card.h`, generated from `data/players/ratings.json` by
`tools/tune/gen_card.py`); management sends all of them for every player (`full_card`, the movement ratings against his
position as everywhere). His kind's own fields (above) stay what his usual jobs read; the card is read when he does
another position's job, and falls back to what the sim played before when a rating isn't sent:

| Who, doing what | Reads from his card | Before (and unsent) |
|---|---|---|
| A linebacker or defensive back blitzing, engaged by a blocker | power rush, technique rush (his moves and hands), speed rush, get-off, strength - 15 | power = hit power - 10, moves 60, hands 55, strength (hit power + tackling) / 2 - 15 |
| A linebacker or safety taking on a lead or seal block | strength - 15, anchor - 15 | strength (hit power + block shedding) / 2 - 15, no anchor of his own |
| The back picking up a blitzer | (strength + pass block power) / 2 + 5, pass block technique + 5, pass block footwork + 5, the punch | strength (break tackle + blocking in space) / 2 + 5, technique blocking in space + 5 |
| The QB carrying it (a keep, a sneak, a scramble) | break tackle, ball security, trucking (leg drive), stiff arm, balance, vision, the five jukes | elusiveness 40-60, break tackle 50-55, ball security 65-75, trucking 70, balance 80 |
| The QB running | speed: top speed 7.8 + 4 x (speed - 0.70) m/s (8.6 at 90, 7.2 at 55); the scramble chance's speed term 0.25 + (speed - 0.70) | every QB 7.8 m/s (speed 70) |
| A dropped lineman in the throwing lane | the tip x(0.5 + zone coverage); a hand on the ball: his interceptions and pass breakups | tip 0.25; picks and breakups 30 |

The card tires, has off days and lapses, plays hurt, rides momentum and steps down for a backup as his fields do (by
area: physical, technical, mental). Measured (test, each rating 40 / 99 or as shown): QB speed 50 / 95 scrambles 10.6 /
14.0% of dropbacks; the back's pass blocking, pressure against Cover 0 and fire zones 18.0 / 17.6%; blitzers' rush 17.3 /
18.6%; the QB's ball carrying 5.9 / 6.0 yards a scramble; defenders' strength and anchor 4.74 / 4.73 yards a carry.

**Default teams** (2026-12-04, `fill_unsent`, game.cpp). Management sends every rating. A team built without it (the
sim's default teams: the tuner's tests, Play Now, the 3D modes) used to leave about 40 of them blank, and a blank
plays as its old fallback: a route depth as route running, a QB's reads as his decisions, a juke as elusiveness.
Four blanks switched a feature off: route squeeze (no downfield contest on a vertical, so hand fighting was never
read), the stiff arm, the movement ratings (acceleration, agility, change of direction) and returns (the returner
judged every fair catch perfectly). Now every game fills each blank at the start (`GameSetup::fill_unsent`, on by
default): with the value it already plays as, and the four, double teams and the long snap at 75, the position's
average. A rating that is sent is never touched. Management turns it off, so a franchise game plays exactly what
it sent. The full card (the cross-position ratings above) is not filled: a blank there keeps playing as before.
Measured at batch end.

**Tendencies** (section 32) are what a player chooses, not how well. Since #89 step 0, management sends every one the
sim plays: aggression, shoots gaps, reach for it, willingness, throws deep, scramble, throw away, ball hawk, hit or
wrap, seeks contact, bounce, patience, fair catch, over the middle and goes for sack (its high end reads "Hunts
sacks").

## 34. Scheme discipline (busts)

#89 step G, 2026-11-24 (`roll_busts`, passplay.cpp). **Scheme discipline** is following the play's design. Under 75
a player can bust his assignment: chance 0.08 x (75 - scheme discipline) / 35 a play (8% at 40, 3.4% at 60), none at
75 and up, so an unsent rating (75) changes nothing. Each player rolls once at the snap, on a stream of its own (the
play's other random draws don't move); a bust only counts where he has that assignment on the play
(`PassReport::busts`).

- **A route cut short** (receivers, a route whose stem is 5+ yd): at 65% of the stem he breaks and runs the rest of
  the route that much short. The QB still expects the drawn depth (his read and his throw use the drawn route).
- **A missed assignment** (the line): he doesn't pick up a blitzer into his gap on a pass, or come off for his man
  at the second level on a run.
- **A run fit out of its gap** (defenders with a gap fit on a designed run): he fills 3.5 yd off his gap, away from
  the hole.
- **Contain lost on a boot** (an end on the boot side): he stays on the run fake 1 s longer.
- There are no reverses in the playbook yet, so nobody can leave home on one.

**Measured** (scheme 30 against 75, the rest 75): the defence's gap fits, 4.57 -> 4.73 yards a carry (run book,
Cover 1/2/3). Passes, receivers and line at 30, 1,434 busts in 2,080 dropbacks, yet 6.06 -> 6.05 net yards a
dropback: the QB sees a route broken short and throws elsewhere (40 of 1,961 throws went to one; 62% completed
against 70%), and a missed pickup only matters against a blitz. Whether a pass bust should hurt more (a timing
throw to the drawn spot, a blown base block freeing his rusher) is a design call
(docs/handoffs/sim-ratings-wiring-plan.md).

## 35. The defence's pre-snap calls

#89 step H, 2026-11-24 (`misalign`, passplay.cpp). The **Mike** (defender 4) makes the front's call, the **safeties**
(5 and 6, their mean) the back end's. Under 75 each call is missed with chance 0.15 x (75 - pre-snap) / 35 a play (15%
at 40, 6.4% at 60), none at 75 and up, so an unsent rating changes nothing. A missed call lines up one defender in
that group wrong (the Mike's: defenders 0-4; the safeties': 0-3, 5, 6): 2.5 yd off his spot across and a yard
deeper. He then plays his job from there. Rolled once before the snap on a stream of its own (`PassReport::
align_errors`, `misaligned`).

- A missed check against motion isn't built: motion today only tells the QB man or zone (section 22); no defender
  adjusts to it, so there is no check to miss.
- **Measured** (every play, Cover 1/2/3/4): the Mike and safeties at 20, a defender lined up wrong on 46% of plays,
  7.71 -> 7.94 yards an attempt against them.

## 36. Loafing and freelancing

#89 step I, 2026-11-24 (`roll_effort`, passplay.cpp). Not ratings: per-player odds a play (percent) that management
sends from its morale and buy-in systems (`SkillRatings::loaf` / `freelance`, `LinemanRatings::loaf`). At 0 (the
default, and until management sends them) nothing changes. Rolled once before the snap on a stream of its own
(`PassReport::loafs`, `freelancers`).

- **Loafing** (anyone but the QB): the play at x0.85 of his top speed and drive force, and no hustle (no finishing).
  The whole line loafing every play: pressured on 30% of dropbacks instead of 15%.
- **Freelancing** (defenders only, v1): he plays his own read instead of the call. (#184 67: management's buy-in odds
  for it are cut; a freelancing tilt from ego and coachability waits for the sim's item 49, so nothing sends it.)
  - **On a pass**, a defender in an underneath zone (curl-flat, hook, hard flat, middle hole, Tampa Mike, apex,
    robber) leaves it for the receiver nearest him and plays him man, going for the ball (ball hawk and aggression
    at the top for the play). Deep defenders don't freelance (that would be a different call). Every underneath
    zone defender freelancing every play (Cover 2/3/4): 8.4 -> 10.2 yards an attempt against them.
  - **On a run**, a defender with a gap fit shoots the next gap over (either way) - boom or bust.

## 37. What the sim records (#110: play events and the play's description)

Not a rule: nothing here changes a play. Each play records what happened, for the commentary, the debug view and
analytics (proposal #110, layers A and B). Source: `events.h`, `PassPlay::log_events`, `KickPlay::log_events`.

- **Events** (full mode only; a fast-mode play keeps none): the moments of a play in order, each with its tick, who,
  and where. Snap, play fake (the middle of the fake), handoff, the QB's keep, pressure (the first rusher within 2 yd),
  an unblocked blitzer, a scramble, the throw (with its type: bullet, touch, lob) or a throwaway, the catch (by the
  man who caught it) or how it fell incomplete (incomplete, drop, breakup, tipped), an interception, a sack, first
  contact, each missed and broken tackle, each move (juke, spin, stiff-arm...), crossing the line to gain, midfield
  and the defence's 20, a fumble and who recovered, out of bounds, a slide, the tackle (and the assist), a
  touchdown, each flag, and the whistle (with the gain). Kicks: the kick, the returner fielding it, then the
  touchback, fair catch, downed, out of bounds, muff, block, return touchdown or the tackle.
- **The play's description** (every play, fast mode too; on the snap record): the target's route, the throw type and
  why he threw, where across the field it was caught or came down, where a run crossed the line of scrimmage, where
  the carrier reached the line to gain, and his first three moves with which of them won (a tackler missed him or
  he tore out of a grip during it).
- **Who caught it:** the catch event, the snap record's target and the stats all name the man who caught it; the
  record's *intended* is the man it was thrown to (section 15, "Who gets the credit").

## 38. User defence

Rob 2026-11-29 (`userdef.cpp`; `PassPlay::control_defender`, `step(human, defence)`; `ContactSystem::dive`).
In the full game you play the Home team both ways: on Away's snaps you play one defender. The AI
coordinator still makes the call (shown before the snap); everything is decided by the same rolls the
AI defenders get, with the user's input as one more factor. *S* throughout: Rob's design, not research.

- **Who.** Any of the eleven: the back seven or the four rushers. Pre-snap the default is the middle
  linebacker (the back-seven man nearest 4.5 yd deep in the middle); after that the last man you
  picked. B alone moves to the next defender in line (left to right as the defence looks at the
  offence); B with the left stick held moves to the nearest defender that way (within about 66° of
  the stick, nearest first, angle weighting distance x (2 - cos)).
- **Autopilot until you take him.** He plays his own job (zone, man, gap, rush) until the stick
  moves past a quarter of its throw or you press X, Y or A. From then on he's yours for the snap and
  his job is left undone - nobody rotates to cover it. Left alone all snap, the play is exactly the
  AI's (tested: same yards, same outcome).
- **Switching in play.** B switches to the defender nearest the ball (the landing spot while it's in
  the air, else whoever has it; not someone on the ground). The new man plays his job for the
  **switch delay** before the stick can take him - time to find him on screen. Settings: off, 0.15,
  0.3 (default), 0.5 s; D-pad up/down before a defensive snap, or `-FootballSwitchDelay=<s>`.
- **Moving.** The stick drives him with the same movement rules as everyone (RT sprints). While he
  has hands on the carrier the tackle plays out as the sim has it (the stick doesn't pull him off);
  gathering himself after a whiff or being shed he moves at half pace, as the AI does; on the ground
  nothing moves him.
- **Tackling.** Automatic in reach, the section 18 attempt (same reach, same rolls, same ratings: a
  bad angle or flying in at full speed misses as it would for the AI).
- **The dive (X).** At the carrier (changed 2026-12-09, player capsules Part 4, review 2 S6): he leaves his feet the
  way he's going (the user's aim) plus the same aim error as the AI's dive (section 18), and flies 0.5 s at his speed
  (at least 3 m/s), tipping flat. If his hands reach the carrier in flight (a tackle attempt's reach, 0.9 m beyond
  touching plus his arm over the average) it's a section 18 attempt, an ankle tackle at best; else he lands flat where
  the flight ends (section 16's get-up time). The old extra 0.05 miss (`kDiveMiss`) is gone. At the QB in his drop (not held by a blocker): within 2.0 m he brings him down with
  chance 1 - 0.3 x the gap (m), 0.3 to 0.95 - a sack as section 10 credits it - else he's on the
  ground. A user's defender who has been taken over is a pass rusher wherever he goes: getting to the
  QB unblocked is a sack or pressure as for any rusher.
- **The ball (Y pick, X swat, A hit him; #112, Rob 2026-12-01).** With the ball in the air X is the swat, not the
  dive (X dives again once it's caught or down). A press with the ball in the air stays good for 0.5 s. When the ball
  reaches him (the section 15 rolls - the throw's path past him, or the contest at the catch point when he's the
  nearest defender):

  | His input | Interception chance | Breakup chance |
  |---|---|---|
  | Y in time (go for the pick) | x 1.8 | x 0.5 |
  | X in time (swat it) | none (a ricochet off the receiver neither) | x 1.6 |
  | A in time (hit the receiver) | none; nothing as the ball passes him | knocked loose x 1.6, by his **hit power** in place of pass breakups (section 41's hit) |
  | pressed earlier than 0.5 s (went up too soon) | none | x 0.5 (a hit: by hit power) |
  | never pressed | x 1.0 (as the AI) | x 1.0 |

  A hit (A) plays the man, not the ball: it only counts in the contest at the catch, when he's the nearest
  defender to the receiver. **A hit that didn't knock it loose:** within 2 m of the receiver as the ball got there
  he stays on his feet and gathers at half pace for 0.5 s (a whiffed tackle's, `ContactSystem::hold_off`); further
  out, up to a dive's reach (2.0 m beyond touching), he lunged and is on the ground (section 16's get-up time);
  further still the press did nothing. (`PassReport::user_hit_missed` 1 / 2.)

  Test (a scripted user running at the landing spot, tapping every 0.2 s, 897 throws each): picks by him none
  pressed 8, Y 18, X 0, A 0; breakups 50, 25, 76, A none; knocked loose by A's hit 59 (138 whiffed on his feet, 50
  lunges on the ground). Every defender's hit power 40 against 99: 47 against 73 knocked loose.
- **Replays.** The user's input is part of the per-tick inputs; the same seed and inputs replay to
  the same hash (tested). The look-ahead copy of the play holds the user's input as it holds the QB's.
- **Not built yet:** choosing the defensive call yourself, rush-move buttons for a user lineman (the
  stick only), special teams.

## 39. Movement: acceleration, agility, change of direction (#89 13-15)

### #184 group B: one scale from the combine drills (capsules build, 2026-12-09; replaces the scales below)

Every number marked for the final tuning (measured at batch end).

- **Speed** (item 10): one scale for everyone, linemen included. His 40 is 4.22 s at 99, +0.0195 s a point (4.69 s at
  75, 5.17 at 50); top speed from it, 10.0 m/s (22.4 mph) at 4.22 s, 9.1 at 4.67, 7.8 (17.4 mph) at 5.25, straight
  between: 22.4 mph at 99, 20.1 at 75, 17.8 at 50. A lineman's speed is no longer on a scale of its own (an average
  lineman, about 58, runs about a 5.0 s 40); the line's pull toward 75 no longer reads speed, acceleration,
  quickness or change of direction (item 12).
- **Acceleration** (item 13): running free his push is set so 10 yards from a stand take his 10-yard split - 1.40 s at
  99, +0.01 s a point (1.64 at 75, 1.89 at 50; measured 1.43 / 1.63 / 1.88 for a back) - the same for every position
  (it was his speed's push, x his acceleration against his position's mean). Unsent, his speed rating stands in. In a
  block, hands on, his strength rules (section 18, group C's contact push; a lineman's 1,137.5 N at 75 as before).
- **Quickness** (agility, item 15) and **change of direction** (item 17): from the short shuttle (3.81 s at 99, +0.02 s
  a point) and the 3-cone (6.42 s at 99, +0.1 s per 3 points): the sideways push x (a 75's time / his)^2 - x1.27 at
  99, x0.80 at 50 for quickness, about the same for change of direction. The jump cut no longer blends quickness in
  (item 16): quickness acts in the physics.
- **Speed out of the stand-ins** (item 11): the robber's pickup reads speed rush and block shedding; a man-coverage
  defender's grade drops speed (its four other parts).
- **Note:** management still sends the movement ratings against his position (below); the one scale is the sim's.
  Whether management should send them raw now is the management session's (listed in the build log).

Every player's legs push toward the speed and direction he wants, at most his drive force (strength, leverage and
his cleats, section 16). Running free - no hands on him, nobody's hands on his - the three movement ratings shape
that limit by direction (`World::free_running_force`):

- **Acceleration**: the push the way he's going (from a stand, the way he faces). Getting to speed.
- **Agility**: the push sideways or braking, at low speed. A juke's side step, a stutter, mirroring a release, a
  pocket side step, a tackle's lateral step.
- **Change of direction**: the push sideways or braking, at full speed. A cut, a cutback, a deep out, a safety
  turning. Agility owns the sideways push up to 40% of his sprint speed, change of direction from 85%, blended between.

Each rating is a scale on its part of the push: **1 + 0.57 x (rating - 75) / 100** (99: x1.137, 75: x1, 50: x0.857),
never more than his cleats hold. In a block (hands on him, or his on someone) none of them counts: that push is
strength, and the rush's first step stays get-off. Everyone reads them, linemen included (a pull, a mirror before
the hands, a lateral step); the linemen's pull toward 75 above 75 (section 16) applies to them as to speed.

**As is (#184, 2026-12-09).** Management now sends every movement rating as it is (acceleration, quickness - was
agility - change of direction and jumping): Part 12's rolls put the position differences into the ratings themselves.
*Before #184:* management sent each movement rating against his position across the league: 75 + (his
rating - the mean over every rostered player in his group, worked out for each game). An average corner, guard or
quarterback moves exactly as before; (`positions.json`'s starter means were tried first: they sit 7-16 points above
the rosters, unevenly by group - corners furthest - which made every defence slower than its offence, +2 points a
team-game); a 99 and a 50 at the same position stay 49 points apart (Rob: about 0.15 s on 10 yards). The differences
between positions stay where they were: a skill player's push off the mark from his speed (6.5 + 3 x speed m/s per
kg), a lineman's from his strength. A rusher's speed is no longer averaged with acceleration (acceleration is its own).

**What it measures** (`test_movement_ratings.cpp`, a 95 kg back at speed 75):

| | 99 | 75 | 50 |
|---|---|---|---|
| 10 yards from a stand (acceleration) | 1.45 s | 1.52 s | 1.60 s |
| Out of a 90-degree cut at full speed, back to 90% speed (change of direction) | 1.22 s | - | 1.57 s |
| Side step out of a jog, 0.3 s (agility) | 0.43 m | - | 0.36 m |

The width: Rob asked for about 0.15 s on 10 yards between a 99 and a 50 at a position. The research
(`docs/research/measurables-by-position.md`) puts the rating scale at 1 point per 0.01 s on the split, which would
be 0.49 s for 49 points - but that scale is across positions (a 50 is slower than an average lineman), and the
sim's speed rating is already about 2.7 times narrower than its research scale on the 40 (0.36 s against 0.98 s),
which puts the matching acceleration width at about 0.18 s. Kept at 0.15 s.

Not supplied (-1), or 75: the body moves exactly as before. They tire as speed does (section 25), and off days
leave them alone, like speed. Agility also folds into the jump cut (section 18).

**In a league** (`mgmt/tests/test_movement_league.cpp`: default-32, 256 games played twice on the same seeds, with
and without the three): points 22.26 / 22.28 a team-game, yards a carry 4.37 / 4.46, sacks 2.32 / 2.60 a team-game
(6.3% / 7.1% of dropbacks), completion 66.3% / 65.0%, yards an attempt 7.36 / 7.26, separation at the throw 5.44 /
5.46 yd - all inside the NFL ranges. **One player at +20** (`docs/tuning-ratingeffect.txt`, 4,000 games): a back's
acceleration +0.09 yards a carry (t 4.1), his change of direction +0.06 (t 2.7), a corner's acceleration -0.07
opponent yards an attempt (t 2.0); every receiver's change of direction +0.14 to +0.31 yards an attempt, both ends'
acceleration +0.13 sacks (unit rows). A back's agility moves his yards by +0.02 (t 0.7): few tackles turn on the
low-speed step.

## 40. Player intelligence: look-offs, the play-action alignment, pump fakes (#98)

`docs/design/proposals/98-player-intelligence.md` (approved 2026-11-29; the look-off and alignment points
2026-11-30). One fooling model for every deception. A trick shows a defender a false look for a short time; how long
he is fooled comes from his reading rating against the trickster's skill. Aggression is when he commits, not how
much he bites. The first three pieces are built:

- **Look-offs** (section 11): the QB's anticipation sets how often he looks off on his drop (20% + 60% x
  anticipation; decisions until 2026-12-02). How far a defender follows his eyes now reads the defender's **play recognition**: x(1 + 2 x (0.75 -
  play recognition)), within x0.4 to x1.7, on both the share (35% at 75) and the cap (4 yd deep, 3 yd underneath).
  Measured (`test_player_intelligence.cpp`, Cover 3, the QB's eyes held left vs right on his drop, 40 reps): the post
  safety's drift between the two at 0.9 s is 4.1 yd at play recognition 40, 2.6 yd at 75, 1.4 yd at 99.
- **The play-action alignment** (section 14): the full bite under centre; from the gun a quarter of it in 10 and 11
  personnel, three quarters in heavy personnel (two tight ends or two backs). Measured:
  - The Cover 3 hooks at 1.0 s on PA cross: 7.6 yd deep under centre, 8.4 from the gun (60 reps).
  - What the bite is worth, `tune --pacheck 300`: PA cross and the boot against every coverage, 300 reps a cell,
    the bite as designed and with none on the same seeds (yards a dropback, sacks in; standard error 0.10-0.19):

    | | bite | none | lift |
    |---|---|---|---|
    | under centre, 11 personnel | 8.13 | 7.68 | +0.45 |
    | the gun, 11 personnel | 7.67 | 7.45 | +0.22 |
    | under centre, 12 personnel | 8.01 | 8.60 | -0.60 |
    | the gun, 12 personnel | 7.24 | 8.43 | -1.19 |

    Under centre the bite's lift is about 2x the gun's in 11 personnel (a second run at 200 reps: 3.8x). Single cells
    swing by up to 10 yards between runs: one defender a step off sends the whole play another way.
  - **Against the research** (`docs/tuning-pacheck.txt`, the same check against the straight dropbacks - every concept
    without a fake or its own set time - from the same alignment, personnel and coverages): play-action makes
    **less** than a straight dropback, -1.35 yards under centre and -0.83 from the gun in 11 personnel, about -2 in
    12 (the research: +2.5 and +0.5 in 11, NFL 2019). Looked into (2026-12-01):
    - **The bite is the right size.** The biters (box, curl-flat, quarters safety) are 1.3-1.7 yd closer to the line
      than on a straight drop from 1.0 s, still 0.7-2.5 yd at 2.5 s, and they flow toward the fake; NFL tracking puts
      the linebacker's bite toward an outside-zone fake at 1.07 yd downhill and 2.29 yd sideways. A longer bite
      would buy yards (x3: PA cross 9.0 -> 11.2 yards an attempt, the boot 6.5 -> 13.3) but bite further than the
      tracking data, so it stays.
    - **The two play-action concepts are where it's lost.** PA cross: when the tight end's cross isn't the throw, the
      outside routes are caught 11-20% of the time and the back's checkdown makes about 3 yards. In 12 personnel the
      cross runs toward the fake side, into the biters' flow: with the bite he's thrown to more (77% of the play vs
      58%), earlier, and makes 4.5 yards after the catch instead of 8.5. The boot: the bite opens its short
      routes early and the QB takes them (5.5 yards) instead of the deep over (15-17).
    - **Straight dropbacks gain about a yard more from under centre** than from the gun in this check (9.48 vs 8.50
      in 11 personnel); the research has them about equal.
    These are route and concept design (a design call), not the fooling model.
  - In games (`tune --qbstats 400`, even teams): play-action 15.3% of dropbacks (under centre on 49% of them); its
    lift over the straight dropbacks, all situations, +0.92 yards a dropback (+0.83 before; soak target about +1).
    The AI never calls play-action on 3rd or 4th and 7+, so "no gain on 3rd and long" can't be seen in games. The
    split by alignment in games mixes in where each is called (under centre's straight dropbacks average 7.3 yards,
    the gun's 6.1).
- **Pump fakes** (new; the AI QB; a human QB's pump needs a controller button, not built): when the QB moves off a
  read he saw covered (section 14's covered rule), with a defender within 2.5 yd of that receiver, a read still to
  come and no free rusher within 2 yd, he pumps at it with chance 50%, once a play (one look a play: a pass on that
  roll is final). The next read waits for the pump: he holds the ball 0.3 s, his eyes on that receiver.
  - **Its victims:** the nearest defender to that receiver (zone or man), and the deep safety nearest across the
    field and deeper than him (post, free, deep half, quarters or palms safety). A man defender or match player
    locked on **another** receiver never bites (his eyes are on his man); nor does a blitzer, or the defender you
    control.
  - **Each victim** commits 0.12 x (1.2 - 0.4 x aggression) s after the pump (the impulsive sooner), then plays
    the throw - full speed at where the receiver will be in 0.25 s - for 0.05 + 0.6 x (1 - play recognition) + the
    QB's play fake (0.4 x (play fake - 0.75), as play-action) + 0.1 x (ball hawk - 0.5) (he sees a pick) + 0.1 x
    (aggression - 0.5) s: 0.20 s at 75 across the board.
  - Measured: pumps on 2.9% of dropbacks in games, 1.6 biters a pump, 0.21 s fooled each, 5.97 yards a pumped
    dropback (they come off covered reads; the average dropback 6.3). With every defender's play recognition at 40,
    a biter is fooled 0.41 s, at 99 0.06 s; the QB's play fake 40 0.06 s, 99 0.30 s (Cover 2 / 3 / 4, 10 reps a
    play). Rating effect (`docs/tuning-ratingeffect.txt`, 2,000 games): the QB's play fake +20 lengthens a pump biter's
    fooled time by +0.046 s (t 12.8); it still doesn't move his yards an attempt over a season of games (t -0.1).
- Not built yet from #98: screens and RPOs beyond the bubble, double moves, hard counts, the line's hard / soft sell,
  disguise and simulated pressures, belief tallies for trick plays, players noticing tells, the scouting notes.

## 41. Coverage actions: zone landmarks, hand-offs, break and drive (#112)

`docs/design/proposals/112-coverage-actions.md` (approved 2026-11-30). This step makes zone coverage fully read and
gives every zone defender break and drive's finish. A zone defender here: not in man, not a blitzer, not locked on a
receiver by a match read. Every change plays as before at a zone coverage of 75.

- **Landmarks** (section 4): how far past his area's edge he reaches for a receiver - 3 + 4 x (zone coverage - 0.75)
  yd, at least 0.5 (was 3 for everyone): 3.96 at 99, 2 at 50. Not for the curl-flat and apex players (below).
- **Curl-flat and apex keep their leverage** (Rob asked for every position checked, 2026-12-01): those two play by
  section 4's leverage rules (over the top of #2's stem; walling #2). The generic pieces - how tight he sits (#89 A)
  and how far he reaches - pulled a good one off them: the slot defender at zone coverage 95 against 55 gave up +0.45
  yards a dropback as Cover 3's curl-flat, +0.32 in Cover 3 Match, +0.51 as Cover 4's apex. For them both stay fixed
  (the 75 values); they still read zone coverage at the catch and on the break.
- **Hand-offs** (Rob 2026-12-01): a receiver leaving one zone defender's area for the next one's (a crosser, a drag,
  a dig) is passed on - the zone matching gives him to the new man. The pair can get it wrong through the two rolls a
  communication rule has (the proposal's Q4), no new one:
  - **late** (a lapse): the new man picks him up 0.3 s late (a step behind - he holds his spot first), chance 0.10 x
    the concentration curve (x3 at 1, x1 at 10, x0.25 at 20: the game's lapse curve, section 26) x (1 + 2 x (0.75 -
    his zone coverage)), at least 0: 10% at concentration 10 and zone 75, 1% at 20 and 90, 42% at 1 and 55;
  - **bust** (the passer's scheme discipline under 75, #89 G's bust_odds: 8% at 40, 3.4% at 60): the passer doesn't
    let him go - both take him for 1 s and the passer's own area is left open.
  A receiver passed isn't rolled again for 0.75 s (a match that flickers rolls once). Never on the defender you
  control: your choices are his communication (proposal point 6). `PassReport::handoffs`, `handoff_late`,
  `handoff_bust`.
  *First tried and taken out (2026-12-01):* hand-offs as how hard he holds the receiver he has against the next one
  into his area (2 x (1 + 2 x (0.75 - zone coverage)) yd off that pairing): a poor zone Mike holding on made Cover 4
  *better* (48.8% complete against 59.6% with a good one), since in a matching coverage holding on is right. The
  hand-off now never holds a man longer by rating; a lapse makes the new man late, a bust leaves both on him.
- **Break and drive:** the break (section 6: 3 - 12 x (zone coverage - 0.75) ticks after he sees the throw, his lag
  set by anticipation) and the drive at full speed were already built. New: at the catch a zone defender **contests
  it by his zone coverage** (section 15's catch window, + 3.0 x (zone coverage - 0.75); it read his man coverage,
  whatever he was playing).
- **The finish:** the closest zone defender at the catch plays the ball (the swat, by his pass breakups) or the man
  (the hit, by his **hit power**, with the same odds), the hit with chance 0.5 + 0.6 x (hit or wrap - 0.5): 0.2 at
  0, 0.8 at 100. A hit that lands knocks it loose (an incompletion, `PassReport::ball_play` 6). The defender you
  control doesn't hit on his own: in 3D A hits and X swats (rulebook 38).
- **Why the contest** (tested 2026-12-01): landmarks, the hand-off, how tight he sits and the break each move the play
  by about 0.2 yards an attempt at most, even made two to three times stronger (every defender at 50 against 99;
  `tune --eleven --zone N`): the AI QB reads the windows, so a tighter or looser zone moves which receiver he throws
  to and when, not what he gets. At the catch the QB can't adapt.

**Measured:**
- `test_coverage_actions.cpp` (zone calls, 24 reps a play): every defender's zone coverage 50: 69.7% complete, 9.9
  yards an attempt; 99: 62.5%, 8.4. Hits tried 3% of plays at hit or wrap 0, 14% at 100; knocked loose 7% of tries at
  hit power 40, 12% at 99.
- Passing drill (`tune --eleven --reps 60 --zone N`, 11 personnel, every coverage): zone coverage 55: 64.5% complete,
  7.8 yards an attempt; 95: 61.0%, 6.9.
- Rating effect (`docs/tuning-ratingeffect.txt`, 4,000 games, +20; single row / group row): all seven defenders' zone
  coverage -0.19 opponent yards an attempt (t 5.9); a safety -0.08 (t 5.7), both -0.14 (t 6.4); the Mike -0.00 (the
  score moves, mt 2.1), the Mike and the base linebackers -0.05 (t 1.8; the score, mt 3.1); a corner -0.03 (t 1.4),
  all three -0.06 (t 2.0, margin 1.4: just short). The corners are mostly the deep-third and flat players, rarely the
  closest at a catch over the middle. Hit power +20 for the whole defence moves the score (+0.45 margin, t 2.1), not
  opponent completion (t 1.4).
- In a league (`mgmt/tests/test_movement_league.cpp`, "zone coverage league check": default-32, 256 games each way,
  every defender's zone coverage set to his man coverage as the before): points 22.43 / 22.41 a team-game, yards a
  carry 4.58 / 4.52, completion 64.5% / 65.2%, yards an attempt 7.37 / 7.23, sacks 2.72 / 2.68. Linebackers' and
  safeties' zone ratings sit 9-10 points above their man ratings on the rosters; the league numbers barely move.
- Fast mode (`tune --fastcheck 400 --reps 20`): matches (0 checks failed).
- **Every position checked** (each of the seven defenders alone at zone coverage 95 against 55, in Cover 2, Tampa 2,
  Cover 3, Cover 3 Match, Cover 4, Palms, Cover 6, the fire zone and Cover 1; 100 reps a play on paired seeds, yards a
  dropback): after the curl-flat and apex fix, none of the 63 is worse by 2 standard errors; 21 are better by more
  (the biggest: the hook beside the Mike in Cover 2 -1.0, Tampa 2 -1.7, Cover 6 -0.8; the Mike in Cover 3 -0.7 and
  the fire zone -0.7; the deep-half safeties in Tampa 2 -0.6 / -0.7), the rest within noise (Palms and Cover 1 barely
  read it: those defenders are matched or in man).
- **The Mike at the catch** (60 reps a play, his zone coverage 55 -> 95): he's the nearest defender on 19% of
  attempts in Cover 2 (the middle hole: often outside the 2 m contest, 90% -> 86% caught on him), 9% in Tampa 2 (66%
  -> 62%, 9.1 -> 6.9 yards an attempt on him), 13% in Cover 3 (94% -> 87%, 9.7 -> 7.5) and Cover 3 Match (81% -> 71%,
  10.2 -> 8.0), 14-16% in Cover 4 (91% -> 83%; the whole defence 62.8% complete either way).
- Hand-offs (`test_coverage_actions.cpp`, Cover 2 / 3 / Tampa 2 / 3 Match, 24 reps a play): 0.83 hand-offs a play;
  late on 1.2% of them with every defender's concentration 20 and zone coverage 90, 42% at 1 and 55; busted never at
  scheme 90, 8.0% at 40. Completion 65.9% (sharp) against 72.0% (lapsing, with the poorer zone rating) and 66.2%
  (busting).
- Not built from #112 yet: the named coverage rules (motion, collisions, stack and bunch, Cover 1 hand-offs,
  match-quarters checks, cut / wall / push, spy, peel, plaster, red-zone match, mesh under-over), coverage tags, and
  your rule shown before the snap in 3D.

## 42. In-game injuries (#93)

`docs/design/proposals/93-in-game-injuries.md` (approved 2026-11-29); `sim/src/injury.cpp`, `InjuryRules` and
`GameInjury` in game.h. An injury now happens **on a play**, to the man in that contact, and the game reacts. The sim
decides only the game: management (#33) still decides what it was and how long he's out. Every number a placeholder.
*S*: the proposal; the rates and mixes from `data/health/health.json` (#33's research).

- **The force** (`BodyEffort`): each tick, a man's **jolt** is how much his velocity changed beyond what his own legs
  can do (0.25 m/s a tick). A hit runs from the first tick over 1.5 m/s to the first under it; its peak counts. His
  play's contact load is the sum over his hits of (jolt / 4 m/s)^2, + 0.35 a fall, + 0.08 an engagement.
- **The chance**, each man on the field after each scrimmage play: 1 - exp(-L), L = his risk x toughness x tired x
  (0.0041 x contact load + 0.0097 x his sprint metres (over 6 m/s) / 100).
  - **Toughness:** no longer moves the chance (changed 2026-12-09, #184 item 30: injury proneness, his risk, owns it;
    the base is re-tuned to about 2.6 a team-game at the final tuning). Before: x(1 + 1.2 x (0.75 - toughness / 99)).
  - **His risk** (`injury_risk`, from management): fatigue, wear, rust (#32's injury weight), a re-injury window and
    the team's prevention staff. The position's risk is not in it: it comes from what each position does on the
    field.
  - **Tired** (#32): x(1 + (80 - energy) / 40) below 80.
- **What it was:** a contact injury takes its body area from #33's contact shares (knee 13, ankle 13.5, a bruise 16,
  shoulder 4.5, hand 4.5, back 3.3, hip pointer 3, torso 2.9, neck 2, foot 1.7, arm 1.2; the head 7 only from a hit
  over 2 m/s); a non-contact one (the sprint's share) from the hamstring and quad 15, groin 5.5, calf and Achilles 3.6,
  foot 0.4. Then the class from that area's mix of #33's tiers (Minor: up to 1 game; Moderate: 2-3; Serious and up);
  a head is always a concussion.
- **The tent** (proposal point 4):
  - Minor: **probable**, back after 4-14 plays.
  - Moderate: **questionable**: the doctor's read after 18-36 plays, cleared half the time.
  - Serious and up, every concussion: **out for the game**.
  - Going back in (point 5): the head coach sends him with chance 0.85 (Minor) / 0.55 (Moderate) + 0.25 x
    (aggression - 50) / 50.
- **Playing hurt:** the ratings the injury touches drop 4 (Minor) / 8 (Moderate) points x (1.25 - 0.75 x toughness /
  99). A leg (thigh, knee, lower leg, ankle, foot): speed, the movement ratings, route running, elusiveness, pursuit,
  man coverage, break tackle (a lineman's footwork and speed; a QB's pocket presence, throw on the run and movement).
  The upper body (shoulder, arm, hand): hands, tackling, shedding, hit power, press, release, blocking, ball security
  (a lineman's strength, technique, power and finesse moves and anchor; a QB's arm and accuracy). The trunk (neck,
  torso, back, hip, a bruise): half of both. Each split that stands in for one of those drops with it when
  supplied: the route depths, coverage footwork, flip hips, the five jukes, returns, throw under pressure (fixed
  2026-12-02: a hurt man's supplied splits had played at full).
- **Aggravation** (point 5b): each snap he plays hurt, #33's chance a game (0.2 Minor, 0.35 Moderate) / 62. If it hits:
  out for the game; management adds #33's setback.
- **The next man in** (rulebook 25's rotation): the group's bench man; then the next group over or the special-teams
  core (receivers and backs; defensive backs and linebackers; ends and tackles for each other); the backup QB
  (`Team::backup_qb`, person `kPersonQB2`) for the QB. The tight end hurt: the receiver in his slot plays it, with
  his own blocking (his card's blocking ratings, else his blocking rating; audit F21, 2026-12-09: it was the tight end's
  less 10). Nobody healthy left (a second QB hurt, a second lineman): the hurt man plays on. The kick units
  swap a hurt man for the freshest healthy core or bench man.
- **What you see:** the game log's lines ("Injured on the play: ... (knee), questionable to return", "... is back in,
  playing hurt", "... won't return", "Aggravated: ..."), shown in 3D as a pop-up for 5 s. `Game::injuries()`.
- **Management** (`ScoreLine::injuries`, `inflict_game_injury`): each injury the sim played is recorded as it happened:
  the type drawn from #33's table limited to that body area (a bruise: the thigh, shoulder or forearm bruise), the games out limited to the
  class the game played it as, an in-game aggravation adds #33's setback. Illness, which no play causes, still rolls
  after the game at its share (3 of #33's 101). Games management plays without the sim (the placeholder) keep the old
  roll after the game.
- **Measured** (`tune --game 600`, even teams): 2.62 injuries a team-game (management's 2.6, illness aside), 73% from
  contact; by unit a team-game QB 0.02, receivers and backs 0.87, line 0.35, rushers 0.39, defensive backs 0.64,
  linebackers 0.35 (the NFL's position rates give 31 / 15 / 15 / 27 / 9 / 3%; the sim 33 / 13 / 15 / 24 / 13 / 1%);
  classes minor 59%, moderate 22%, serious 14%, concussion 6%; half come back in hurt, 4% of those aggravate it; the
  backup QB plays in 1.8% of team-games. Toughness 40 against 99 for everyone: 3.5 against 1.9 injuries a team-game.
- **Not built:** injuries on kicks (the units' efforts are placeholders), a third QB, the doctor's diagnosis fogging
  the read, your own return call when you hold game-day decisions (the head coach decides), the medical tent scene.
- **Which ratings an injury lowers** (#184 item 55, Rob 2026-12-11; `data/health/health.json` `primary` / `secondary`):
  every type names the ratings it costs, both for the loss at Serious or worse and for the playing-hurt dip (Minor 4,
  Moderate 8 x the toughness factor, secondary ones half). Concussion: trigger and reading the offense; illness:
  stamina; knee bruise: acceleration, change of direction; low ankle sprain: quickness, change of direction; hip
  pointer: speed, acceleration; ribs: strength. The old "contusion / minor knock" (no body part, 16 of the 101 shares)
  is split into a thigh bruise (7; speed, acceleration), a shoulder bruise (5; strength) and a forearm bruise (4;
  catching, ball security), so the sim's hits on those areas find them. Measured at batch end.
- **No playing through a concussion** (fix 2026-12-12): between games a concussed player is never eligible to play
  hurt, whatever its tier (a 1-game concussion is Minor, which other injuries play through freely). He plays again
  once healed, as the game already sends every concussion out for the game.

## 43. Momentum (#90)

`docs/design/proposals/90-momentum.md` (approved 2026-11-29); `sim/src/momentum.cpp`, `MomentumRules` in game.h. One
meter a game, -100 (the away team rolling) to +100 (home). Small and by odds. Every number a placeholder; the level cuts
set so the level shares come out as the proposal's targets. *S*: the proposal.

- **What moves it:** each play's events, base points to the side that made the play:
  - offence: a successful play +2 (40% of the distance on 1st, 60% on 2nd, a conversion on 3rd and 4th), a 3rd-down
    conversion +4, a 4th-down conversion +8, a big play +8 (a catch of 20-39, a run of 15-39), a huge play +10 (40+,
    instead), a touchdown +10, a field goal +4 (+6 from 50), a 2-point try +5, a long scoring drive (10+ plays or 6+
    minutes) +6;
  - defence: a failed play +1, a sack +5, a tackle for loss +3, a run stuffed for 0 +2, "not even close" +2 (5+ to go,
    a run or catch under a quarter of it, 1 yard or less after contact or the catch), a big hit +5 (a tackle that jolts
    the carrier over 6.5 m/s: about 2 a game), a breakup on 3rd down +3, a three-and-out +6, a takeaway +15, a defensive
    touchdown +20 more, a safety +12, a 4th-down stop +12 (a goal-line stand inside the 5 +15);
  - special teams: a long return (40+) +8, a return touchdown +15, a blocked kick +15, an onside kick recovered +12, a
    fake converted +10;
  - mistakes (to the other side): a drop +3, a defensive flag that gives a 3rd or 4th down a fresh set +5, a pre-snap
    flag on 3rd or 4th down or in the red zone +3, a missed field goal or extra point +5.
- **Multipliers:** x0.9 to the meter; the crowd (a side's good plays x1.25 at home, x0.9 away; its mistakes x0.8 at home,
  x1.2 away; x the crowd, 0..1; a neutral site none); close and late (the 4th quarter within 8, up to x1.5 at the end;
  overtime x1.5); a blowout (21+) x0.4; the trailing side's good plays x1.15; a leader's play (the catch, the carry,
  the sack, the pick, the tackle) up to x1.2 at leadership 20, from 12.
- **Hard to hold at the top:** a push outward x(1 - 0.75 x |meter| / 100); every snap it fades by 3% + 15% x
  (|meter| / 100)^2 (3% near the middle, 18% at the top); halftime halves it.
- **Levels** by |meter|: 11 / 20 / 27 / 34 / 41 for levels 1-5 (Stirring, Building, Rolling, Surging, On fire).
- **What a level does** (point 5): L rating points, up with it, down against it, on hustle, play recognition,
  anticipation, pre-snap, scheme discipline, vision, hands and tackling (a QB's decisions and mental ratings, pocket
  presence, throw under pressure; a lineman's hustle, anticipation, footwork, technique, power, scheme discipline; the
  kicker's accuracy). Against it also: lapses x(1 + 0.15 x L) and the side's live-ball fouls x(1 + 0.05 x L) (never
  cleaner than he is). Never physical ratings.
- **Who feels it less** (point 6), each man: x(1 - 0.3 x (consistency - 10) / 10) both ways; against him also x(1 - 0.5
  x (leadership - 10) / 10, from 10 up) x(1 - 0.3 x (resilience - 10) / 10), at least x0.3. Clutch is out of it.
- **A timeout** (point 7): the side it's against at level 3 or more, with 2 or more timeouts, not in a half's last two
  minutes, calls one with chance 0.08 a snap; the meter goes to the middle of the level below.
- **Home-field advantage** (point 8): only the crowd, through the meter, and the visitors' false starts (section 21).
  Management sends the crowd as the stadium's atmosphere / 75 (0.8 with the business layer off).
- **What you see:** 3D shows a momentum line under the scoreboard (who it's with, the level's word, a bar). Each play
  record carries the level and meter before the snap (`PlayRecord::momentum`, `meter`; the swings chart).
- **Measured** (`tune --game 600`): snaps at levels 0-5 40.0 / 26.4 / 16.3 / 9.7 / 5.1 / 2.5% (targets 40 / 25 / 17 /
  10 / 6 / 2); home teams win 54.6% (53-56), by 1.53 points (1.5-2); big hits 2.25 a game; momentum timeouts 1.3 a game. A man at leadership 20 moves
  0.56 points a level against him, 1.0 with it (tested).
- **Not built:** the crowd's sound and animation, celebrations, the swings chart and analytics screens; personal and
  unsportsmanlike fouls (the sim has none yet); your own momentum timeout (the head coach calls it).

## 44. The play library (#138)

The offense's plays are data, not C++: `data/plays/library.json` (the plays) and `data/plays/formations.json` (where
each player lines up). The format, field by field, is in `data/plays/README.md`. Code: `sim/src/playbook.cpp`
(`playbook.h`); the sim's playbook (`playbook()`) and run book (`run_book()`) are the loaded library.

- **What a play holds:** an id, a name and a concept family; its formation and personnel; each eligible's assignment
  (a route, an option route's branches, or a block) and the in-line tight end's route; the drop and read timing; the
  QB's read (side, the read steps of section 14, the classic QB's order, the checkdowns); play-action (the fake's length,
  a bootleg, the look); a protection call; motion or a shift; hot and sight routes; a second play for a two-play call;
  tags (situations, the keys it fakes). A run holds its scheme, hole, mesh time and its share of run calls.
- **Milestone 1 (built): the port.** The 13 pass concepts (four verticals, slant-flat, smash, dagger, curl-flat, mesh,
  Y-option, stick-nod, PA cross, boot, bubble, RB screen, outs) and the 11 runs (inside and outside zone, the dive,
  power, counter, trap, each to both sides) moved from the C++ tables into the file **unchanged**: every number is the
  one in the old table (sections 13, 14 and 17 still describe them), and the formation's spots are the old receiver
  spots (section 22's personnel moves included). Same plays, same results: the tests and replay hashes are unchanged and
  `tune --game 400` prints the same numbers. (*S*: the port, nothing new.)
- **Plays by id:** code and tests name a play by its id, never its place in the list; the checker makes sure every id
  the sim names is in the library. Until the play caller (section 19) names its plays by id too (the play-calling work,
  #97), it still picks pass plays by their place, so the first 13 stay where they are (the checker holds them there).
- **Loading:** once, the first time a play is needed, from the repo's `data/` (a packaged game from its staged
  `FootballData`, or `-FootballData=<dir>`). A file with problems stops the sim with a list of every problem (the play,
  the field, what's wrong); unknown fields count, so typos are caught.
- **The playbook checker** (`tune --playcheck`, and a test): every formation legal in every personnel the sim lines up
  (seven on the line, an eligible on each end, nobody past the ball, the back in the backfield); every eligible assigned;
  the classic QB's read order names all five once; each read step names the right number of receivers, opens before it
  closes, and never reads a blocker; the back's routes (swing, screen) only on the back; a bootleg has its fake; ids
  unique; a second play exists; tags from the known lists; runs to a side with a positive mesh and weight. Notes (worth
  a look, not errors): routes the read engine never looks at (decoys and clear-outs, such as smash's corner away), runs
  without a mirror.
- **Empty for now** (in the format, not yet played): motion, play-action looks, protection calls, hot and sight routes,
  second plays, situation and false-key tags, option-route branches, the line's blocks. **Later milestones:** the new
  tags and their behaviour (#129 option routes, #130 motion and two-play calls, #131 play-action looks and drops, #134 cut
  blocks, #135 false keys, #136 protection calls), then the stock playbooks of about 100 plays per offensive scheme, read
  by both the sim and management, with the checker reporting each playbook's rates against its scheme's targets.

## 45. The 3D game's clock: short quarters and the user's timeout

Games you play in 3D (Play Now, and a franchise game played in 3D) use short quarters; games the sim plays on its own
keep 15 minutes, so season stats stay real. Code: `Rules::short_quarters`, `Rules::time_scale`, `Game::call_timeout`
(`game.h`, `game.cpp`, `momentum.cpp`).

- **Short quarters** (Rob 2026-12-03: 2 minutes, the Settings default; 1, 2, 3, 5, 8 or 15 to pick). `short_quarters(s,
  runoff)` sets the quarter to `s` seconds, overtime in the same proportion (10 min x s/900; a playoff's 15-minute
  periods too), and the time between snaps an accelerated clock's: `runoff` seconds at a normal pace (huddle), the
  hurry-up and milking in the 15-minute game's proportion (14/38 and 39/38 of it). The play itself still takes its own
  time off the clock (at least 2 s).
- **The runoff:** 8 s (`kShortQuarterRunoff`; the real 38 s would end a 2-minute quarter in three plays). Measured, 24
  AI games of 2-minute quarters: **29.8 offensive snaps a team**, 12 kicks a game, 8.4 points a team (6 s: 33.9 snaps;
  9 s: 28.4; 12 s: 24.7). Rob's target: 25-35. (*T*; held as a morning question.)
- **Situational times scale with the quarter** (`time_scale() = quarter_seconds / 900`, exactly 1 at 15 minutes, so a
  normal game is unchanged - `tune --game 6` prints the same numbers before and after): the two-minute warning (2:00 of
  15:00 -> 0:16 of a 2-minute quarter), out of bounds stopping the clock (the last 2:00 of the half, 5:00 of the game),
  the late-game hurry-up, milking and the defence's timeouts (the last 5:00 / 3:00 / 2:00), the kneel-down's burn (40 s a
  down -> 40 x the milking runoff / 39), the play-caller's late-game choices (section 19), the big-moment and clutch
  window, and momentum's late-game weight and long-drive time (section 43). (*S*: a short game is a scaled-down long one.)
- **The user's timeout** (the pause menu, before the snap): one of the team's timeouts, the clock stopped, and the time
  run off since the last play given back - it counts as called the moment the play ended. Two in a row: the second
  gives nothing back (the clock was already stopped). None left: refused. The game log notes "<team> timeout" as for
  the AI's. (*S*: a real timeout is called some seconds after the whistle.)
- **The user's fourth-down call** (the call screen on your fourth downs: go for it, punt, or a field goal;
  `Game::set_fourth_call`): no chart and no fake - go plays the down, punt punts, field goal kicks from wherever the ball
  is (the kick is played live, so a long one mostly misses; the chart only tries from 57 yards in). A pre-snap foul that
  repeats the down keeps your call. A fourth down the sim reaches by itself (a kneel on third) stays the chart's.
  (*S*.)
- **The user's defensive call** (the call screen on defence: Cover 3, Cover 1, Cover 1 robber blitz, fire zone, Cover 2,
  Tampa 2, Cover 4, Cover 0; `Game::call_defense`): the coverage (and Cover 1's robber blitz) in place of the AI's for
  the snap; the call's variant and side stay the AI's, and the game log keeps the AI's call as it noted it. (*S*.)
- **Between plays in 3D** (presentation, not the sim): after the whistle the players pull up; the offense breaks the
  huddle and jogs to the line (about 1.5 s); the play clock shows 25 s and runs in real time (Settings: play clock on /
  off). The AI snaps by it - with 19 left when hurrying (behind late in a half), 2 when milking (ahead late in the
  game), else 9; on defence A tells it you're set (it snaps now). Your offense: at 0 it snaps with whatever is called
  (held question: a delay-of-game flag instead). The sim's clock is the accelerated runoff above, whatever the real
  wait. (*T*: the pace numbers.)
- Tests: `test_short_quarters.cpp` (the helper, snaps per team in 25-35 over 24 games, the warning in every 2nd and
  4th at 0:16 or less, 15-minute times unchanged, the timeout, the fourth-down call each way and Auto unchanged).

## 46. Rules from the league (group 10 M1)

Until group 10 every league game played the engine's own default rules (`fsim::Rules`), whatever the league's preset
said. Now management hands each game its season's rules (`sim_bridge.cpp` `sim_rules`, called in
`prepare_sim_match`). It starts from the engine's defaults and sets the keys below; with the shipped presets (Classic
pro, Modern pro) every one equals the engine's default, so today's games are unchanged (a test plays a game both ways
and compares it snap for snap). Only keys the engine reads can be put to a vote (#18 section 5); the list is
`league_timeline.cpp` `engine_rules` and lands in the export (`franchise.json` `leagueTimeline.engineRules`).

**Read by the engine (votable):**

| League setting | Engine field | Default |
|---|---|---|
| `timing.quarterMinutes` | `quarter_seconds` (x 60) | 15 min |
| `timing.twoMinuteWarning` | `two_minute_warning` (120 s or none) | on |
| `timing.timeoutsPerHalf` | `timeouts_per_half` | 3 |
| `overtime.lengthMinutes` | `overtime_seconds` (x 60) | 10 min |
| `overtime.playoffLengthMinutes` | `playoff_overtime_seconds` (x 60) | 15 min |
| `downsAndField.yardsToGain` | `first_down_yards` | 10 |
| `downsAndField.puntTouchbackYardLine` | `punt_touchback` | 20 |
| `scoring.touchdown` / `fieldGoal` / `safety` / `pointAfter` / `twoPoint` | `touchdown_points` / `field_goal_points` / `safety_points` / `extra_point_points` / `two_point_points` | 6 / 3 / 2 / 1 / 2 |
| `scoring.twoPointYardLine` | `two_point_from` | 2 |
| `penalties.false_start.yards` / `offside` / `offensive_holding` / `defensive_holding` / `offensive_pass_interference` | `false_start_yards` / `offside_yards` / `holding_yards` / `defensive_holding_yards` / `opi_yards` | 5 / 5 / 10 / 5 / 10 |
| `leagueAndCap.seasonGames` | not the engine: the schedule | 16 (Modern pro 17) |
| `leagueAndCap.preseasonGames` / `playoffTeams` / `playoffByes` / `internationalGames` | not the engine: the calendar, the bracket, the schedule (rule 42) | 4 / 12 / 2 / 0 |

**Not read by the engine (not votable):**
- `timing.playClockSeconds`: the engine has a `play_clock` field but nothing reads it (no delay of game).
- `kicking.kickoffTouchbackYardLine`: the engine always plays the modern kickoff (touchback at the 35). **Classic pro
  says the 25**, so a Classic league's kickoffs don't follow its preset. Left as it is: changing it would change
  every Classic game.
- `overtime.regularSeasonFormat` / `playoffFormat`: the engine's overtime is always both-possess (Classic pro says
  modified first possession).
- `kicking.patSnapYardLine`: the engine reads a make rate, not the kick's distance.
- `kicking.onsideKick`, `downsAndField.downs`: not read.

**Rules by season:** a rule change is dated. It waits until its season's new league year, then applies over the
rules in force (the same merge as a preset's `extends`), before that season's schedule is made. The history keeps
each season's rules (`rules_for_season`).

## 47. How the cap grows (group 10 M2, #17)

Management, not the game engine: the league's salary cap each season, its TV deal, and the cash floor. Numbers are
data (`data/business/business.json` `capEconomy`; the rule `leagueAndCap.capGrowthModel`), all placeholders to tune.

**Each season's cap** = last season's x (1 + growth), rounded to $0.1M, never lower than last season's.
Growth = base growth + local term + TV jump, never below 0.

| Part | Rule |
|---|---|
| Year type | Flat 15 % (base 0-2 %), Normal 65 % (3-6 %), Big 20 % (7-10 %); last season's type x1.5, then renormalised (streaks are odds, no guard). Base drawn evenly in the band |
| Local term | (last season's league local revenue growth - the price index's growth) x 0.3, within +-1.5 points. Local = every club's revenue less TV |
| TV jump | Only in a new TV deal's first season, in full (no phase-in) |
| Fixed model (Custom only) | `capGrowthPercent` (6 %) every season, no jumps; locks at save start |

**The price index** replaces the flat 6 % a year: it grows by each season's base growth, and every money figure
(tickets, concessions, suites, merchandise, budgets, facilities, sponsors, TV) reads it. TV money also rises by each
new deal's jump x 1.3 (TV is about three quarters of league revenue, so revenue rises with the cap). Seasons not yet
announced project at the expected base growth (4.8 %). Before the save: 6 % a year.

**The TV deal.** One national deal. At the save's start it has 1-8 seasons left (drawn per save). A deal lasts 5-11
seasons (weights 1, 2, 4, 5, 4, 2, 1 for 5..11). Talks open at the start of the league year before its last season;
it is signed on a drawn day between 1 October and the day before cap day. The next deal's jump: Disappointing 0-3 %
(5 %), Modest 4-8 % (35 %), Solid 9-15 % (40 %), Blockbuster 16-28 % (20 %). The odds move one step up (30 % of
each category's weight to the next) when league fan confidence over the last 3 seasons is 62+, when international
fans are 8 %+ of the fan mix, and with 18+ games a season; one step down when confidence is under 45. The jump lands
on the cap of the new deal's first season (so it's known at least a year ahead).

**Timing (pro).**
- **10 December:** next season's year type and base growth are drawn (hidden). The league publishes a range: last
  cap x (1 + the type's band + any TV jump +-1.5 points). Each club's staff narrow it by the best cap management of
  its GM, assistant GM and president of business operations: a third of the range at 20, the whole range at 1, with
  a small off-centre error (0.12 x the range at 1, none at 20).
- **Cap day (18 days before the new league year, late February):** the cap is set exactly, with its year type.
- Nothing further ahead is fixed. `league_cap` for a season not announced = the December range's midpoint, or the
  last cap grown at the expected base growth (plus a signed deal's jump, or the expected jump of about 11 % where a
  deal is due to start).
- All of it runs whatever the business layer is (Off included).
- **Minimum salaries follow the cap**, so a season not yet announced has a projected minimum that moves with the
  projection. A rookie deal's yearly raise is capped at 25 % of year one, but a year lifted to its season's minimum when
  signed is exempt (as in the pro rule: a raise up to the minimum is always allowed) and stays exempt when the
  projection later drops below it. Found in the M4 20-season soak: a pre-December projection with a TV jump, revised
  down on 10 December 2045, made 91 days of 2045 rookies' second years look like 25 % breaches. The same check runs at
  signing, so before the fix a draft held ahead of a TV jump refused most late-round deals (2031 in a 5-season run:
  147 of 262 picks signed); now every pick signs.

**Clubs planning.** A club plans next season with its staff's range: a cautious GM (aggression 1) at the low end, an
aggressive one (20) at the midpoint, in between by aggression. Next season's re-sign budget (`next_cap_budget`) and
the cap planner's later seasons read it. New contracts' yearly raises are the projected cap growth over the deal's
years (0-15 %), so a deal's share of the cap stays about steady. Outlook words from the staff's midpoint growth:
flat below 2.5 %, big from 7 % (or a TV jump next season).
- Flat year ahead: front-load with all the spare room (`flatUseShare` 1.0 instead of 0.8); later seasons' tighter
  caps make the cap planner price restructures and void years worse.
- Big year or TV jump ahead (next season, or a jump the season after): core extensions are 1.5x as likely.
- Players: before a TV jump in the next two seasons, financial ambition 12+ asks a year shorter; before a projected
  flat year, ambition 9 or less asks a year longer.
- Tags: an AI club tags a star only while the tag is at most a multiple of his market value in its eyes: 1.6x for a
  premium star (top-12 QB, WR, CB, Edge or LT under the age limit), 1.25x for another (Rob's rule of 2026-11-21, now
  applied), as well as fitting next season's room. A repeat tag grows 20 % then 44 % a year (and the count follows the
  player through trades) while the cap grows about 5 %, so the second or third tag is usually where the club deals or
  lets him go. Your own tags are yours to make.

**The cash floor.** 90 % of the block's caps, paid in cash (blocks 2024-26, 2027-30, 2031-34, then 4 years each).
There's no league-wide line any more (the 95 % league minimum is removed). At a new block, a club short of the last
block's floor pays the shortfall to its players; **the owner pays it, outside the budget** (it lands in that season's
operations), and the GM's Money standing drops 2 points a point of the block's caps short (at least 1, at most 12).
In the block's last season an AI club that would miss front-loads the gap into that season. The tracker (export and
your to-do): cash paid in the block so far, this season's cash (paid and still due), the floor, the yearly spend still
needed, and a word by pace: On track (100 %+ of the floor's share to date), Behind (93 %+), Short. A to-do comes at
each new league year in a block's last two seasons when you're not On track.

## 48. The league office (group 10 M3, #83)

Source: `docs/design/proposals/83-league-office.md` (Rob 2026-11-27, 2026-11-30). Code: `league_office.cpp`, the rolls
in `culture.cpp`. Data: `data/league/office.json`.

**The commissioner.** One person runs the league office: a name, an age, a personality like any person, and two
leanings shown as words. **Strictness** 1-20 (very lenient, lenient, even-handed, strict, very strict) and
**Consistency** 1-20, his mind's consistency (erratic, unpredictable, fairly consistent, consistent, very
consistent). At the save's start he is 50-68 and has been in office up to 12 seasons. He changes only when he
retires (at an age drawn 70-77) or the owners vote him out; a new commissioner is news.

**Who gets in trouble.** Each week every rostered player may have a league incident, with chance base rate x the
professionalism curve:

| Professionalism | 1 | 3 | 5 | 7 | 10 | 12 | 15 | 17 | 18-20 |
|---|---|---|---|---|---|---|---|---|---|
| Odds x | 36 | 20 | 10 | 5 | 1.3 | 0.9 | 0.4 | 0.1 | 0 |

Smooth between the points (log-linear; 16 is x0.2). 18 and 19 are 0, not a sliver, so no 18+ player ever has an
incident. Base rates a player-week: conduct (a minor arrest) 0.0125 %, recreational 0.02 %, performance-enhancing
0.0075 %. After each game for the teams that played; in offseason weeks (the weekly tick outside the regular season
and playoffs) for every team at half those rates. A professionalism-1 player averages about 0.5 incidents a season,
a 10 about 0.02. Team conduct fines (late, missed meeting, missed practice) are 0.15 % a player-week on the same curve,
after games only (in-season and preseason). Who commits a flagrant foul (a quarter of teams a game) is picked by the
same curve, so a 20 never does.

**Rulings.** Each incident is investigated for 14 days, then the commissioner rules. Where it lands in the offence's
range (0 its bottom, 1 its top): 0.15 for a strictness of 1 up to 0.85 for 20, plus 0.2 for each earlier league
incident (at most 0.4), plus up to 0.2 for how public the player is (his public profile from contract, honours and
starting role: #55's media heat isn't built), plus noise with an sd from 0.35 (consistency 1) to 0.05 (20).
- Conduct: 1-3 games, a third of the range each.
- Performance-enhancing: the policy's ladder by offence, 6, 10 then 17 games (fixed; the commissioner doesn't move it).
- Recreational: the treatment programme and a fine of $25,000-$75,000.
- **No appeals**: a ruling is final (the old 30 % appeal that cut a game is gone).
Every ruling is news with a quote from him; a ruling on one of your players is a to-do.

**The owners' approval** (0-100, starts about 62): a ruling more than 0.3 away from where the owners expected it (his
point without the noise) costs 1.5 (3 on a high-profile player); each new league year it drifts a quarter of the way
back to 60, loses 6 when league revenue grew less than the price index, and 2 a season beyond 12 in office.
**The owners' vote** comes at the annual meeting only when approval is under 25, at most once every 3 seasons. Each
owner votes to remove him with chance 0.5 + (25 - approval) / 30 (+0.15 for a profit-driven owner while revenue
falls); 3/4 of the owners (24 of 32) remove him. If he survives, approval +12.

**The ballot (for #18's votes).** He puts the top 3 proposals on the ballot by how strongly the league's numbers call
for them; a strict commissioner leans toward player-safety items (+0.3 at 20, -0.3 at 1), and each gets his stance:
supports, neutral or opposes.

**Where you see it.** The export's `leagueOffice`: the commissioner, his two words, the owners' approval word, the
recent rulings (with the quote) and each commissioner's era (seasons, rulings, mean conduct games).

## 49. Changes between seasons (group 10 M4, #18)

The league changes its own rules a little each year, by a vote of the owners. Data: `data/league/committee.json`
(the catalogue, triggers, the vote), `data/league/international-sites.json`, `data/schemes/schemes.json` `counters`.

**The calendar.** At the combine (mid-February) the competition committee publishes its proposals (a to-do). The
owners vote at the annual meeting (late March, 17 days into the new league year). A passed change takes effect the
season after the vote: voted in March 2029, in force for the 2030 season (rule 39: it waits for its new league year).

**What can be voted.** Only rules the engine or the schedule reads (rule 39). A rule the engine ignores would change
nothing, so it stays off until the engine reads it. Never voted: the cap and every contract rule, sliders. Today's
catalogue:

| Item | Steps | Pushes scoring | AI value (analytics GMs at once, old-school a season later) |
|---|---|---|---|
| Two-point tries from the 1 | 2 -> 1 | up (+0.25 points a team-game) | RB +1 %, TE +0.5 % |
| Defensive holding / illegal contact | 5 -> 10 yards | up (+0.6) | CB -2 %, WR +1.5 %, S -0.5 % |
| Offensive pass interference | 10 -> 15 yards | down (-0.3) | WR -1 %, CB +0.5 % |
| Punt touchbacks | the 20 -> the 25 | up (+0.3) | P -3 % |
| Regular-season overtime | 10 -> 15 minutes | - (fewer ties) | - |
| One more regular-season game | +1 game, -1 preseason game; at most 20 | - | - |
| Playoff field | 12 teams, 2 byes -> 14 teams, 1 bye a conference | - | - |
| International games | 0 -> 2 a season | - | - |

Each item can also be proposed back a step (a repeal), except the last three (owners never give back revenue).

**Where proposals come from.** Each item gets a strength each year:
- 0.2 routine interest, plus a little noise (sd 0.1);
- **scoring**: league points a team-game over the last two seasons against 23 (band 20-26): every 3 points below adds
  1 to the items that raise scoring (and to repeals of those that lower it); above, the other way;
- **overtime**: ties a season (two-season mean) / 1.5;
- **the extra game**: +0.8, and **only while TV talks are open** (rule 40); other revenue items +0.35;
- a narrowly failed item (missed by under a tenth of the clubs) comes back next year +0.3 stronger.

2-4 items are drafted a year (those at 0.25 or more first); the commissioner puts the top 3 on the ballot and takes a
stance on each (rule 41: supports at 0.65 or more, opposes at 0.35 or less).

**Waits.** A failed item waits 2 years (a narrow fail: none). A changed item (either way) isn't proposed again for 5
seasons, so nothing flips straight back.

**The vote.** 3/4 of the clubs (24 of 32). An AI club votes yes when this is above 0:
- -0.3 (every change starts behind), + 0.35 x the trigger strength (at most 2), + the room's mood on that proposal
  (shared by every club, sd 0.3), + its own noise (sd 0.45);
- the commissioner's stance: +0.35 supports, -0.35 opposes;
- scoring items: 0.06 per point of its own scoring lean (its games' points last season over the league's) and 0.04
  per point of its head coach's Aggression above 10.5, in the item's direction; other items half the Aggression term;
- revenue items: +0.35, +0.08 per point of its owner's motive toward Profit;
- a dynasty (2 titles in 4 seasons): every other club leans 0.5 against what the dynasty does best (its own lean),
  the dynasty 0.5 the other way.

Your club: your Yes / No (`committee_cast`); if you don't vote, your staff vote as an AI club would.

**Override (Commissioner mode).** You can reverse a vote of this league year (`committee_override`): force a failed
change in or keep a passed one out. The save switches to Commissioner mode for good (`commissionerMode` in the export).

**Schedule changes.**
- 18 or more games bring a second bye (the bye window widens to the season's 3rd-last week).
- A longer season starts a week earlier for every week its playoffs would otherwise reach the season's end (a
  20-game season opens a week or two early); the preseason loses a game with each extra game.
- **International games:** each season's games go to North American clubs (the European clubs' home games are
  international already): volunteers first (an AI club volunteers 15 % of the time, more with a profit owner), then
  the clubs that hosted longest ago; no club hosts twice in 4 seasons. The game is one of the host's home games after
  week 1 (never a Thursday game), at a neutral city with no league team (Mexico City, Dublin, Frankfurt, Berlin,
  Barcelona, Sao Paulo). A placement that would break a schedule rule that held before it is refused (#132: the road
  blocks of section 64 replaced the old "no transatlantic trips in consecutive games"; a game abroad is a road game for
  both clubs). A game in Europe moves to Sunday early (never primetime abroad). No home
  edge; the host's gate is paid as the league's fee; both clubs' international fans grow (the fan model's abroad game).
  A club may refuse once in 4 seasons with a reason; the league moves the game to the next club.
  (The 11v11 engine still gives the host its home side; a neutral-site flag is the sim session's work.)

**League scoring in the placeholder engine.** Without the 11v11 sim, league scoring drifts by era (each season
0.85 x last season's drift + a normal step, sd 0.5) and each change in force moves it by its points estimate. Overtime
ties scale with overtime's length (10 minutes = the data's 12 %). With the sim, the rules themselves play.

**AI value after a change.** A passed change nudges AI value by position (table above): GMs at analytics 11+ at the
announcement, the rest from the next league year. After its first season the league's measured scoring change
(against the season before) rescales the nudge (measured / expected, 0-2).

**Scheme trends.**
- Each season the clubs' offensive and defensive families, their wins and the champion's are kept.
- Hot: a family's win share over the last two seasons minus 0.5, the champion's games counted twice. A new head
  coach's scheme pick (and a new coach's main family) is weighted x exp(3 x hot), between 1/3 and 3.
- Counters: when an offensive family passes 35 % of the clubs, its counters (schemes.json) get x exp(1.5 x
  (share - 35 %) / 15 %), at most e^2.
- It fades by itself: the two-season window moves on.

**The coaching carousel.**
- A club's read of a coordinator or head-coach candidate adds 3 x hot of his main family.
- Fashion: the profiles (offence / defence / other; under 45 or not) of head coaches hired in the last 3 seasons who
  won 55 % since or a title; a head-coach candidate adds 1.5 x his profile's share, and asks x (1 + 0.15 x share).
- A champion's head coach, coordinators and position coaches: +1 in every club's read (asked for first).

**The State of the League report** (after the awards, once a year, FYI): scoring and ties, the changes in force with
their measured effect, next season's changes, scheme shares and wins, the carousel's line ("5 of 7 head coach hires
came from offence"), the cap outlook, next season's games, playoff field and international games. The export's
`committee`: proposals and votes (each club's vote), changes, the trends, the reports and the almanac's eras (runs of
seasons with the same voted rules).

## 50. The spring league (group 10 M5, #84)

Source: `docs/design/proposals/84-other-leagues.md` (Rob 2026-11-28). Code: `spring_league.cpp`; the tape floor in
`knowledge.cpp`, the pro scout's job in `scoutjobs.cpp`. Data: `data/league/spring.json` (every number a placeholder).

**The league.** One fictional spring league, **Continental Spring Football** (CSF): 8 teams in US cities without an
FLA team, the first 8 of a data list whose city no FLA team uses (San Antonio Marshals, Orlando Tides, Birmingham
Furnace, Memphis Bluffs, Oklahoma City Rustlers, Salt Lake City Summit, Portland Loggers, Columbus Ironclads in the
default league). It runs inside the FLA offseason:
- rosters form a week after the new league year (free agency opens);
- games start two weeks after it, one a week: 10 regular weeks (each pair once, then the first three rounds again
  with home and away swapped), then semi-finals (1 v 4, 2 v 3 by win %, then point difference) and the final (the
  better seed at home);
- the final is about 13 weeks before the FLA's week 1. A tied playoff game goes to the side that kicks a field goal
  (a coin flip).
- no spring in a year with fewer than 150 free agents aged 33 or under when rosters would form: a new save starts with
  no free agents, so its first spring is skipped and the league starts in the second offseason.

**Results only** (no 11v11 sim). Each team-game, an offence rating (QB 30 %, OL 25 %, receivers 25 %, RB 20 %) meets
the other side's defence rating (front 35 %, linebackers 25 %, secondary 40 %); a unit is the mean overall of its
starters (QB 1, RB 1, WR 3, TE 1, OL 5, DL 2, Edge 2, LB 3, CB 3, S 2; a missing starter counts as 40). Over 11
drives each scores a touchdown with chance 19 % + 1.2 % a point of rating edge (+1 % at home, a team-game swing of
sd 4 %), else a field goal with 13 % (+0.2 % a point); extra points 95 %. Stat lines follow from the ratings and the
role: about 31 passes at 60 % (+0.4 % a point of QB over the secondary), 10.8 yards a catch, 0.9 interceptions; 25
carries at 4.1 yards (RB and line over the front); catches by target share (WR1 27 %, WR2 21 %, WR3 15 %, TE 17 %, RB
12 %, the rest 8 %), carries RB1 68 %, RB2 22 %, QB 10 %; 60 % of touchdowns are passes; tackles, 2.2 sacks a game and
the interceptions go to the defence's starters by group share.

**Who goes.** Unsigned free agents aged 33 or under (undrafted rookies, players cut from FLA rosters, veterans whose
deal ran out), once they have waited for an FLA deal:
- he waits 21 days unsigned, plus 4 days a point of overall above 62 (a better player still hopes for an FLA deal),
  plus up to 14 days by his financial ambition;
- then he goes with his age's chance, once a spring: 90 % at 22, 85 % at 25, 70 % at 27, 45 % at 29, 25 % at 31,
  10 % at 33 (young players go to play; old ones don't);
- the best go first, each to the team where he'd start: the earliest spot on its depth chart at his group, then the
  team with the fewest at his group. A team carries up to 48 (QB 3, RB 3, WR 6, TE 3, OL 8, DL 5, Edge 4, LB 5, CB 5,
  S 4, a kicker and a punter). Nobody allocates players there (yours go by their own choice).
- The signing pass runs when rosters form and the day before each week's games.

**Leaving for the FLA.** His spring deal lets him leave any time: he stays a free agent, so any FLA team can sign him
through normal free agency (#40, #81). Only the undrafted-day roster fill (AI teams topping up to 90 with camp bodies) leaves
spring players alone until the final. He comes off the spring roster at the next weekly pass, and it is news. After
the final the rosters are cleared; the unsigned stay in the pool with this spring's tape (for camp, the cut-down and
in-season needs).

**Growth.** A spring game counts toward growth like an FLA backup's: a starter's game is 35 % of an FLA starter's game
for the ratings of his role, a backup's a quarter of that. Playing also slows a veteran's decline (the activity
factor). This is where late bloomers come from (his development dials).

**Tape.** Every team's football % on a spring player this league year is at least 30 + 2 a game he played, up to 50
(as FLA tape does, #25). A pro scout can be put on the spring league (scout job `spring`): over 1-2 weeks he adds
about 6 football % on its regular starters and 1 on the rest, with the job's focus split and note rolls. AI teams
with a pro scout put one on it in week 4; their GM's philosophy and needs then decide whom to sign, as for any free
agent (#44).

**News.** A former first-rounder with a big week ("tearing up the spring league"), once a spring; each player who
leaves for an FLA team; the champion.

**Where you see it.** The export's `springLeague` (the Other leagues page): the league and its teams with rosters,
standings, results (with dates), leaders (passing, rushing and receiving yards, sacks, interceptions, tackles), the
top FLA prospects (this spring's unsigned players by your scouts' read), champions, and this spring's line for every
player; the timeline has the spring's opening and final.

**Soak (#20 register #84).** Players back in the FLA a season (on a roster, or played in the FLA season after his
spring); spring players who become starters (8+ FLA starts in a season) within 3 seasons of their first spring, never
having started before it; late bloomers a decade: 24 or older at the spring, never a starter before it, and within 3 seasons
of it an FLA starter who is 8+ overall better than in his spring beyond what a typical player of his age gained over
the same seasons (Rob 2026-12-03; before, any later gain counted, so ordinary growth over many seasons read as a
bloom: 31 a decade in 20 seasons). The typical gain is measured in the run: each new league year snapshots every
player's age and overall, and the league's mean change since a snapshot, by the age then, is the yardstick
(`bloomWindow` 3 in `spring.json`). Counted at each new league year.

## 51. League identity: slots, identities and rebrands (group 10 M6, #23)

Source: `docs/design/proposals/23-league-identity.md` (approved 2026-11-27, Rob's answers), the group 9-10 build brief
M6. Code: `mgmt/src/brand.cpp`; data: `data/league/teams.json`, `logos.json`, `identity-pool.json`,
`name-blocklist.json`, the `rebrand` block of `data/business/business.json`. Every number is a placeholder to tune.

**The slot is the franchise.** `teams.json` now has two lists. A **slot** is the place in the league: id (the team id
the league configurations put in divisions), city, founding year, rival slot, the club's character line and the
stadium's build (naming, roof, surface, capacity). An **identity** is its costume: name, full name, colours, a logo
from the library, the stadium's local name and the logo concept. Each slot starts a save with one identity. The save
keeps every slot's identities by season (the original one counts from the founding year). History, standings, records,
the division, the rival, the fans and the place data stay with the slot whatever it is called, so the almanac is
continuous and shows the identity worn each season.

**Logos.** 42 two-colour placeholder marks (`logos.json`, a 100 x 100 SVG each, drawn in a team's primary and
secondary colours). Every shipped team has one. Your own image is an editors / mods feature (later).

**Build your own team (setup, 09 7b step 4).** Pick any slot; type your own city name (a label: the slot's climate,
market, tax and location stay the slot's); a name; primary and secondary colours; a library logo; the stadium's local
name; a logo concept (optional). Checks: colours must be `#RRGGBB`; primary and secondary at least 100 apart (RGB
distance); the pair at least 100 from every division mate's pair (primary to primary plus secondary to secondary; the
shipped divisions' closest pair is 139); the logo must be in the library. A typed name is never blocked. **History**:
Continue (default: the slot's past is yours, the old identity shown as "formerly the ...") or Relaunch (your team
page counts from your first season; the slot's past stays in the almanac under the old identity). Display only.
**Generate fresh**: your team's players and staff come from a different random stream (your team only). The built
team inherits everything else: division, schedule, rival, owner, cap books, fans, stadium, market, founding year. No
fan reaction at setup: the new identity is the premise of the save. The build is part of the save's options.

**Rebrand (in a save).** Your decision (no owner talk). Started from the season's end (the `season_end` event) to the
draft; one waiting at a time; cancel any time before draft day. **Unveiled on draft day** and worn from the coming
season. Changes the name, colours, logo and concept, never the city, history or the stadium's name. Same colour and
logo checks as a built team. **Cost**: $8M at 2027 prices times the league price index (#17), paid by the owner on
draft day, outside your three budget areas: it lands in the season's operating costs. A **throwback** (restore one of
the team's former identities) costs half.

**Fans** (satisfaction points at the unveiling; each fades in a straight line to nothing over 900 days, about 2.5
seasons, through the fans' satisfaction targets, so the fans come back as it fades):

| Fan type | Rebrand | Throwback |
|---|---|---|
| Hardcore | -(10 + extra) | +6 |
| Core | -(6 + half the extra) | +2 |
| Casual | +5 | +2 |
| Family | +3 | +1 |
| International | +5 | +2 |

Extra = 0.2 a season the old identity was worn (up to 40 seasons) + 1.5 a title won under it (up to 6). Hardcore and
core dips are 1.5 times bigger when the team changed identity within the last 5 seasons, and softened by the
marketing director (times 1 - 2 x his role term, held within 0.6-1.2). Fairweather and corporate fans don't react.
The Brand view gives the forecast in words (strong dislike, dislike, mild dislike, indifferent, mild approval,
approval).

**Merchandise.** The new-jersey bump: merchandise sales times 1.12 the season it is unveiled for and 1.06 the next; a
throwback 1.06 and 1.03.

**AI rebrands.** At each season's end a 0.08 chance league-wide (about one every 12 seasons) that one AI club (not
yours) whose identity is 15 or more seasons old starts one, unveiled next draft day: a name for its city from the
hand-made pool (`identity-pool.json`, two a city) that it hasn't worn and no club wears now. Same costs and fan rules.
News and a timeline entry for every unveiling; a to-do ("New identity unveiled") for yours.

**Names (#23 section 4).** Every shipped name (the FLA's 32, the spring league's candidates, the AI pool) is checked
against the real-team blocklist (`name-blocklist.json`: current NFL, NBA, MLB, NHL, MLS, WNBA, NWSL, CFL and UFL
nicknames, compared without case or a trailing "s") and against each other (no two shipped names alike). London Swans
is kept on purpose (design 01: the AFL's Sydney Swans, outside these leagues). Names you type are never blocked.

**Owner's own payments (fix).** A missed cash floor (#17) was added to the season's operating costs just before the
line that replaces them, so it never reached the books; it now does, with the rebrand cost.

**Soak (#20 register #23).** The league soak's first team rebrands in year 3 (`league --rebrand-year N`, 0 = none).
Rows: slot-seasons without exactly one identity (0); shipped and pool names failing the check (0); AI rebrands a
decade (0.3-2); for each rebrand, the team's hardcore satisfaction against the league's mean in its first season
(change from the day before: -20 to -2), in its third (-5 to 5: recovered), and its merchandise against the league's
the first season over the season before (1.03-1.35).

## 52. Pay cuts, taking less and the renegotiation window (#40, Rob 2026-12-01)

**The renegotiation window.** The old week-10 block is gone: in-season reworks (raise, guarantees, pay cut) and
restructures used to stop after week 10. They now follow the pro rule, so a deal's terms can change up to the season's
last regular-season game. After that game, this season's terms are set until the new league year starts
(`contracts.cpp` `season_terms_lock`). Extensions, whose new money starts next season, are not held by it. Unchanged:
a rookie deal is locked until after his 3rd season's last regular-season game, and a raise comes only 12 months after
the last one (a deal's first renegotiation can come any time).

**What he expects to keep.** Under contract, a player won't take less than he expects to keep of his deal. For each
real year (not void, not an undecided option):
- his guaranteed money;
- plus the rest x his chance of not being cut;
- plus, for the chance he is cut, the rest's fallback: what he'd sign for elsewhere, his market value x 0.9, but never
  more than the rest.

The fallback is a reading of Rob's "a depth player with a real cut risk takes a cut near his market value": a player
who'd be cut can still sign elsewhere, so he never goes much below his market.

His chance of not being cut (`negotiation.json` `payCut.stay`) comes from his place in his position group on the
roster:
- a starter (fewer better players than the group's starters): 0.95;
- a first backup: 0.8;
- deeper: 0.6.

When he's paid over his market value, it falls by 0.6 x (1 - market / pay). It is held between 0.05 and 0.98.

**A pay cut needs his yes.** A pay cut is a Rework: no new years and nothing added, the same cut taken off each real
year's base from this season (never below the minimum salary or that year's guaranteed money). He accepts the largest
cut that leaves his pay over the years left at or above what he expects to keep (`acceptable_pay_cut`). He refuses a
bigger one ("he won't take that cut: he expects to keep about $X a year"). A fully guaranteed player refuses any cut.
If he refuses, the team keeps him at his pay or cuts him.

**Taking less in an Extension.** An Extension may pay less than his current deal. His ask is floored so that its money
over the years it replaces is at least what he expects to keep of them; the years it adds stay at his ask. The floor
shows as the ask reason "current_deal".

**Being asked stings.** A pay cut, or an extension offer under his current pay, is a mood reason, "Asked to take
less": -3, fading over 12 weeks, scaled by how much money matters to him. Its size:
- 0.3 of full when the new pay is at or above his market value (plainly fair);
- full when it is 25% or more under his market, in a straight line between;
- times 1 + 0.04 x (financial ambition - 10).

Ego and the other personality traits act as on every bad reason. His agent hears it (relationship -4,
`pay_cut_asked`). A refusal of an offer more than 15% under what he expects to keep is also a lowball (-8). One sting a
week: the rounds of one talk are one request.

**The AI asks too.** The cap planner prices "ask for a pay cut" for every veteran deal (not rookie, tag or practice
squad):
- the cut is the one the team reads he'd take, from its own read of his rating, so he can say no;
- at least $250K a year;
- priced as the cap room it frees over four seasons, less 1 value point for his mood.

When a team needs room, it competes with restructures, releases and trades by price per dollar freed. A refusal
crosses it off for that search. Dead weight at the new league year (a release the planner would make) is asked to take less
first: a yes keeps him at the new pay, and a no releases him as before.

**Your side.** Plan mode's rework move takes a pay cut (its amount). The game session has the commands too (Rob
2026-12-09): a rework (a raise, added guarantees, a pay cut) and a restructure (base into bonus, with void years),
each checked against the rules above (his Contract tab says which kinds are allowed and why not), recorded so a save
replays them. The transaction log has `pay_cut` and `pay_cut_refused`.

**No free discount (Rob 2026-12-05).** A starter paid at or under his market loses almost nothing by staying: if he's cut, he signs elsewhere for about 90 % of his market. So his 95 % chance to stay is worth only about half a percent of his pay, not 5 %. A test checks that a starter at his market takes under 1 %. The soak measures it every season for every fairly paid starter (his deal pays, on average over its years left, at or under his market). It measures what he would give back, as a share of the pay left on his deal: the mean (ok up to 1 %), the largest (ok up to 2 %), and the share who would give back 1 % or more (ok up to 10 %). A back-loaded deal that is cheap this season but over market later is not fairly paid, and a cut there is fair game.

**Measured** (4 seeds x 5 seasons, 2026-12-05): the AI asks about 18 players a season league-wide (seasons 2-5; none in the first, before deals sour). About 10 take the cut (3-18 a season) and 8 refuse (4-14). Releases are about 320 a season and restructures about 28. All management tests pass (563).

## 53. Surplus value (#14 D3, Rob 2026-12-01 and 2026-12-05)

What a player has been worth on the field this season, in dollars, against what he costs. It is measured from the
season so far, not projected (the forward-looking figure is your staff's, on the contract grade, #72). Every player
under contract has one, on every club; plays and contracts are public, so there is no fog. It is recomputed in the
weekly analytics pass, after the games. Source: `mgmt/src/analytics.cpp` (`analytics_surplus`), settings
`data/analytics/analytics.json` `surplus`.

**The price of a win.** The league's pay above the minimum salary (every player under contract: his cap hit less the
minimum salary for his credited seasons, never below zero), times the share of the regular season played (each
club's games over 17, averaged), divided by the league's total WAR so far. A club of minimum-salary players is about
replacement level, so the money above the minimum is what buys wins.

**His surplus.** His WAR this season times the price of a win, less his cap hit times the share of the season his
club has played. A game's figure is that divided by his club's games. A player who hasn't played (injured, a backup)
has a surplus of minus his cap hit so far.

**The league adds up below zero.** Every player's cap hit is counted in full, but only the part above the minimum buys
wins, so the league's total surplus is about minus the minimum-salary part of every cap hit.

**Where it shows.** The data hub's "Surplus value" metric (in the Value block beside WAR, in $M), with WAR's range in
dollars, a game's figure and the price of a win. The team page sums the roster: the total, its rank in the league,
the best and the worst value. The AI does not use it to decide anything (its valuation stays #9's and #72's).

**Checks.** A test (`#14 D3`, slow): the price of a win is set, every rostered player under contract has a figure,
productive rookie and undrafted deals (WAR over 0.1 six weeks in; over 0.3 a season in the soak) average more surplus than the 40 richest contracts, and the team view and the
hub's dollar format work. The analytics soak (`anfit --soak`): the price of a win as a share of that season's cap in a placeholder band of 6-25 % (about 10 % in the first season: $31M of a $325M cap),
team surplus against wins (correlation 0.3 or more), and rookie deals beating the richest.

**Measured** (2026-12-05): six weeks into a season the price of a win is about $31.5M; productive rookie deals average +$4.4M so far, the 40 richest contracts -$3.2M. The analytics soak's first season: $31.1M a win (10 % of the cap), team surplus against wins 0.96, the league's total -$2.0B. Its eighth: $65.8M (14 % of a grown cap), 0.92, -$3.1B; productive rookie deals beat the richest by $70.6M a player. Analytics soak 0 FAIL.

## 54. Blocking waiver claims (#58 A3, Rob 2026-12-02)

A team sometimes claims a waived player mainly to keep him from a division rival just behind it in the claim order.
It never knows whether that rival will claim him: it **guesses**, from what any staff could see.

- **When it can block:** he's cheap (this season's pay at most 1.3 x the minimum salary), the next team in the claim
  order is in its division, its GM's competitiveness is above 10, and the guess (below) reads **Likely** or better
  (0.65, the likelihood ladder's "Likely" cut). Then it claims with a chance of 0.15 x (competitiveness - 10) / 10.
  One blocking claim a club a day.
- **The guess** (every value in it is the **blocker's own read**, of him and of the rival's players; the rival's
  healthy depth and injuries are public):
  - **Rival short of its minimum at his position:** it takes anyone worth the claim margin, so the guess is the chance
    his value after his contract's cost clears that margin (twice the margin at a position the rival filled in the last
    7 days). The read is unsure by the blocker's scouting band on him plus 3 overall points.
  - **Rival with full depth there:** 0.11 / (1 + e^-((his value after cost - the rival's weakest there - the margin - 2) / 4)),
    so never above 11 %. Fitted to the cut-down (2026-12-06, 65,800 blocker-rival-player pairs): a rival with full
    depth claimed 0.5-10 % of the time however good he read from outside (it knows its own players better than any
    outsider and values an outside cut lower); a rival short there claimed every time.
  - So "Likely" means a rival visibly short at his position. Calibration at the cut-down: guesses under 10 % came true
    1.8 % of the time, 10-20 % 11 %, the "Likely" ones 100 %.
- **No team's real claim is read** to decide a block, the human team's included. So real threats from rivals with
  full depth are always missed, and a block is wasted when the blocker misreads him or the rival never wanted him.
- **Soak:** blocking claims a season, league-wide, 0-5 (fail above 15); the share wasted 5-80 % once there are 5 or
  more blocks.
- Settings: `data/roster/roster_games.json` `claims` (`likelyAt`, `guessNoise`, `fullCap`, `fullMid`, `fullScale`, `block`, `cheapMax`).

**Measured** (2026-12-06, 4 seeds x 5 seasons): 0.5-1.25 blocking claims a season league-wide (before the guess was
fitted, reading the rival's want from outside values: 1.75-4.5 a season, about 70 % wasted). Wasted: 2 of the 5 blocks
in the one seed with 5 or more; the other seeds had too few to judge.

**Your seat in the game (Rob 2026-12-09).** Fired, you're out of work: nothing of your old club holds for you (no
game-day check-in or chart hold, its trades, game plans and roster calls are its interim's), and its head coach takes
the chart and the 48. Continue stops the morning after an owner's interview, a job offer or an approach comes to you
("Your career"; each has a deadline). You express interest in openings, answer the owner's questions, take an offer
(at your price or up to 10 % under) or turn it down, answer an approach (listen, decline, decline publicly), sit a
cycle out or retire. Hired, the game follows you to the new club: your chart there as its staff left it, and your 48
at its check-ins (unless you'd handed those to the head coach). All recorded so a save replays them.

## 55. GMs on the hot seat (#125, Rob 2026-12-02)

An AI GM whose owner standing falls to **Low** (below 40) or **Very low** (below 20) feels pressure, and it changes
his moves. Your team never feels it (you feel it yourself, and your delegated GM follows your direction), but the
rebuild rule at the end applies to you too.

- **Pressure:** 0.5 at Low, 1.0 at Very low, plus 0.25 in the last season of his contract (at most 1). It's gone the
  day his standing is back to Neutral (40 or more) or he's fired; a new GM starts clean.
- **His response,** rolled the day pressure starts and again at the season review if it lasts into a new season:

  | Response | Base odds | Who leans to it (each 0-1, averaged) |
  |---|---|---|
  | All in | 30 % | competitiveness, ego, the aggressive scale, age (45 to 65) |
  | Hold steady | 55 % | professionalism, resilience, security (2 or more seasons left on his deal; else 0.3) |
  | Play it safe | 15 % | low ego, cautious, young |

  Each base odd is multiplied by e^(2 x (his lean to it - 0.5)), so a fierce competitor rolls All in more often. How far
  he goes is his **scale = pressure x (0.5 + 0.5 x his lean to the response he rolled)**, 0-1.
- **The reset** (rare): before rolling, a GM whose roster the staff would rebuild (their suggested direction is
  Rebuild or Blow it up), whose owner's patience is 12 or more, in his first 2 seasons, and not already rebuilding,
  declares a **Rebuild** with a chance of 0.4. Then Rebuild's horizon alone moves his value (no levers, no win-now lean).
- **What each response moves** (full size, x his scale):

  | Lever | All in | Hold steady | Play it safe |
  |---|---|---|---|
  | Horizon (#9) | all the way to Win now's 60/25/10/5 | a quarter of the way | a quarter of the way |
  | Risk quantile (how he reads a player he doesn't know well) | +0.15: prices the upside | none | -0.15: prices the downside |
  | His own draft picks' trade value | x (1 - 0.3) | x (1 - 0.05) | x (1 + 0.1): he keeps them |
  | Trade-call odds (weekly calls and depth trades) | x (1 + 0.6); a deadline buyer | none | x (1 - 0.5) |

  Nothing else changes: he still values players by his own read, and his owner still approves big deals.
- **What you see:** nothing directly; his owner's standing is private. His moves' public lines are the facts (section
  56); the debug view's why line carries "all in: a GM on the hot seat pushing for this season" or "playing it safe: a
  GM on the hot seat". The hot seat reaches the news only through leaks (#15).
- **A rebuild declared under pressure buys less patience (you too):** a declared Rebuild or Blow it up makes losing
  cost the owner's standing less (losing's shortfall x 0.6 for Rebuild, x 0.5 for Blow it up, for 2 or 3 seasons).
  Declared at Low, only half that relief counts (Rebuild: x 0.8); at Very low a quarter (x 0.9). The share is fixed
  the day it's declared; recovering later doesn't buy it back. Fans' patience is unchanged.
- **Soak** (placeholders): AI GMs on the hot seat a regular-season day 1-6 (fail above 12), most at once 0-10; the
  responses All in 20-45 %, Hold steady 40-70 %, Play it safe 5-25 %, the reset 0-10 %; All-in GMs make more deadline
  buys and hold fewer first- and second-round picks than Hold-steady ones; their next season's win share is lower
  (-0.3 to +0.02); AI team-seasons with no first- or second-round pick held 0-8 % (fail above 15; the AI's trades
  already leave about 5 % without one, hot seat or not).
- Settings: `data/ai/hot_seat.json`.

**Measured** (2026-12-06, 4 seeds x 5 seasons): AI GMs on the hot seat 5.7-7.6 a regular-season day, 10-13 at most
(with the levers off, 5.2-6.8: owner standing alone puts more GMs there than the placeholder 1-6); responses All in
24-33 %, Hold steady 48-60 %, Play it safe 11-28 %, no resets in 174 rolls; team-seasons with no first- or second-round
pick 2.3-5.5 % (levers off 2.3-7.0 %). Too few GM-seasons in a 5-season run to judge All in against Hold steady (deadline
buys -1.0 and -0.8 a GM-season on the two seeds with enough, picks held -3.1 and +0.4, next-season win share +0.08 on
one): unjudged; a 20-season soak should.

## 56. What a front office can see, and the debug view (Rob 2026-12-06)

The rule: a screen you play from shows only what a real front office could know. Why the AI decided something is
debug information, kept for tracking and tuning, and never shown on a player screen. The League Report Viewer (the
export) is the debug view: it shows the truth beside each fogged value.

- **Moves (#10):** every transaction gets a public line built from facts only: who, what, the position, the team's
  record and its visible need ("<team> release J. Smith (LB): cap space"). The real reason code, the deciding GM, the lean
  that tipped it (a philosophy scale at its end, a GM label's phrase, or the hot-seat response) and a why line in words
  are debug fields. Your own moves' lines no longer carry your GM's personality phrase. A team's real direction (and
  the hot-seat roll) is in the log for the debug view only; the public sees the media's read of the direction.
- **Another club's GM (person page):** his background and mentor are public. His labels and theme ("Gambler",
  "Builds in the trenches") show once his record shows them: 8 deals or more on his record as a GM. His scales and how
  they drift never leave his club. Your own GM shows everything.
- **Another club's staff (person page):** their personality is "Not known" unless your decision maker has dealt with
  them (any tie); your own staff's is shown.
- **A player's market chance (#5 likelihood):** the age his GM lets players go at comes from that GM's ruthlessness
  only when you can read it (your own club, or once his record shows his style); otherwise a middle GM is assumed.
- **The cut-down screen (#12, #58):** the claim chance, the teams that might claim him and the come-back chance if he
  clears are your staff's estimates: your read of him against your read of each other team's weakest healthy player
  at his group (the same idea as a blocking claim's guess, section 54). The real come-back odds (which use the other
  teams' own reads) still decide what happens. The debug view lists the real come-back chance and the teams that would
  really claim him beside the estimates.
- **The prototype's league page:** other teams' injuries show the published injury report (the designation or the
  public timeline: "Out 4-6 weeks"), not their doctors' range; your own show your doctors' range. Notable means a big
  public profile (pay, honours, starts), never a rating. The week's transactions show the public lines.
- Three-team trade verdicts with every team's own valuation appear only in the debug view.
- Settings: `data/ai/philosophies.json` publicRead.revealDeals (8); `data/ai/reasons.json` (the public lines; the lean
  and label phrases feed only the why line).

## 57. Bad contracts in trades (#146, Rob 2026-12-07)

Before this, a player's pay entered his trade value only as a multiplier (at most 0.4 to 1.6 times what he brings on
the field), so no contract could make him worth less than nothing and any bad deal could be given away for free.

- **The burden:** when a team weighs a trade, each player in it whose cap hit is over **1.3 x his market value** (what
  he'd earn as a free agent today) carries a burden: the overpay in each of the next four seasons, priced in cap
  dollars at that team's cap pressure for the season (the cap planner's price, 0.67 value points per $1 million in
  base-season dollars, x the pressure, never below 0.5 even for a team with lots of room).
- The team **taking** him counts the burden against the deal; the team **sending** him counts it as relief. Below 1.3 x
  his market, the old multiplier alone prices the contract, so fair and slightly rich deals trade as before.
- A dump refused for this reason says so: "his contract costs more than he brings: add something to take it on". A
  sweetener (a pick or a player) that covers the burden gets it done, as in real cap dumps.
- The AI's own cap dumps already escalate (no pick, a late pick, its best pick, then the forced dump the league
  requires for compliance); they now need the sweetener more often.
- Measured (probe): a 32-year-old 86 on 4 x $73 million (three times his market, two years guaranteed) is refused for
  free (worth 36 to the taker, burden 56) and taken with a first-round pick attached. Measured (4 seeds x 5 seasons, against the same run before #146): trades a year 100-111 (before 103-112), player trades 61-72 (65-72), deadline deals 12-16 a season (12-19), cap dumps 3-11 a season (2-16); trade values against the truth r 0.67-0.71 (0.65-0.72); no new FAILs.
- Settings: `data/ai/valuation.json` trades.contractBurden (from 1.3, pressureMin 0.5).

## 58. The trade carousel: the new-year fog reset and the recently acquired premium (Rob 2026-12-07)

Before this, a player who improved over the offseason was read near last season's overall by his own team (its read
leans that way until practice narrows it, so an offseason change stays hidden) but at this season's overall by every
other team. His owner sold him cheap; the buyer's read reopened the moment he arrived, leaned on last year too, and it
sold him on. A 27-year-old guard who went from 85 to 90 was traded 10 times in five months for about two first-round
picks each time (owners read him at 84-87, everyone else at 89-92).

- **The new-year reset:** at the new league year every team's read of another team's player resets as well: its
  centre leans toward **last season's overall** (the same lean as his own team's band), so an offseason jump or drop is
  hidden from everyone until it shows on the field. From the **offseason programme** (phase 1, April 6), after free
  agency's rush, it is also **1.5 x** as wide as it ended last season.
- Both fade with **his snaps this season** (in games' worth: a full game is 1): half gone after 4, gone after **8**.
  Preseason snaps count (section 59), and so does a joint practice, for the partner team only: each joint day it
  practised against him counts **0.5** for that team's read. His own team still learns first: its read narrows with
  every practice and game it sees, from camp on.
- **Your screens too:** your scouting view of another team's player (his overall band and rating letters) resets the
  same way: leaning toward last season's overall, and 1.5 x as wide from the offseason programme, until he plays, so
  you can't see an offseason jump the AI can't.
- **Why the wider read waits:** free agency opens with the league year, and a read widened from that day cut the
  bidding for its top signings from 1.87 teams a player to 1.6 (1.8 with the lean alone).
- **The recently acquired premium:** a team asks **1.5 x** his value for a player it traded for on the day he arrives,
  fading evenly to his plain value after **8 weeks** (56 days). It's part of the asking price, so it holds in every
  AI trade and in offers you make for him.
- Measured (4 seeds x 5 seasons, against the same run before): players traded 3 or more times in a league year 4-10 a league (before 8-12), the most any one player moved in a year 6 (before 10); trades a year 103-116 (100-111), deadline deals 11-15 a season (12-16), blockbusters 30-35 a season and top-5 players traded 11-13 (unchanged: the carousel wasn't what made those); trade values against the truth r 0.67-0.73; no new FAILs.
- Settings: `data/health/health.json` seasonBands (othersLean 1.0, othersWiden 0.5, othersRevealSnaps 8,
  othersWidenFrom offseason_phase1); `data/practice/practice.json` joint revealPerDay 0.5; `data/trades/trades.json` recentlyAcquired (premium 0.5, fadeDays 56).

## 59. Preseason games (Rob 2026-12-07)

Management now plays the league's preseason games on the calendar's preseason dates (16 days before the opener, then a
week apart, as many as the league's settings say). Before this the dates were on the calendar but no games were played.
A preseason week runs like a regular game week: the game plays (the same quick engine as other teams' regular-season
games), snaps go down the depth chart, players get hurt, and morale, fans and the gate feel the result, scaled down.
The results don't count for anything else.

- **The Preseason plan:** Continue stops on the offseason programme's first day (April 6). From the new league year
  to the end of that day you book your joint practices (up to 2, hosting at most one) and your preseason games (any
  opponent, any week, home or away) with whoever you want: the other club doesn't refuse, even a head coach who won't
  work with yours. You can also say no joint practices this year, or hand the plan to the head coach. At the end of
  that day the head coaches book everything else: their clubs' joint practices (never with a club that made its own
  plan), then the games around the picks. If you didn't touch your joint practices your head coach books them; the
  weeks you left open are filled the same way as everyone's.
- **How the head coaches book:** joint-practice partners play each other the week of their practices (the first
  preseason game after their last joint day). The others pair up one week at a time, by what the clubs prefer: no
  rematches; outside the division; the other conference a little; coaches who get on, and not ones who don't; and not
  too far to travel. Home games split evenly (every club plays 8 home and 8 away in the regular season, Rob
  2026-12-08); with an odd count, every other club gets the extra home game, swapping each season.
- **Who plays:** the depth chart (section 60) as on a regular game day. The snaps follow a plan by tier:
  starters (first on any chart line), second string (second on one), and the rest. With **4 games**, starters play
  15 / 30 / 50 / 0 % of games 1-4, the second string 45 / 40 / 30 / 50 %, and the rest 40 / 30 / 20 / 50 %. With
  **3 games**, starters play 15 / 40 / 0 %. In the joint-practice week a team **rests its starters** (their share goes
  to the second string). Measured on one league: starters averaged 0.76 games of snaps, the second string 1.8, the
  rest 1.3.
- **The score:** each side's strength is its lineup by the truth, weighted by the snap plan (the starters' lineup, the
  lineup without starters, the rest's lineup). A tie stands.
- **What the snaps do:** they clear rust and count as game exposure for his own staff's read. Each player's preseason
  snaps and production are kept for the season. They open other teams' reads (section 58).
- **Injuries:** the regular rate per team-game (injuriesPerTeamPerGame, with the injury sliders and the team's
  prevention), landing on whoever played, weighted by snaps. Measured: 2.5 a team-game (regular 2.6).
- **Morale:** a win or loss gives every healthy rostered player the regular win/loss mood reason at **0.2** of its size.
  A tie gives none.
- **Fans:** each side's fans react to the result as to a regular game, at **0.2** of the move.
- **The gate:** the home team takes ticket and concession money (no suites). The crowd is what a regular-season game
  would draw at the season price, less **0-5 %** (a random draw). Season-ticket holders (**75 %** of the crowd) pay
  the full season price for it, and single tickets sell at **0.8** of it. So the average ticket is 0.95 of the season
  price. The money goes into the season's books, and the game is listed with the gates, marked preseason. It doesn't
  count as a sellout for the booth. Measured: crowds of 57,000-75,000 at 89-96 % of the bowl (excluding suites).
- **Scouting:** playing a team scouts part of its roster, as in a regular game.
- **Not yet:** your preseason games are simmed, not played in 3D. The camp theme (#127) will join the Preseason plan
  when it's built.
- Settings: `data/practice/practice.json` preseason (snapPlans, restStartersJointWeek, effects morale 0.2 / fans 0.2,
  gate seasonTicketShare 0.75 / singleGamePrice 0.8 / attendanceDrop 0-0.05, injuryScale 1.0, schedule noise 1 /
  rematch 5 / division 2 / otherConference 0.3 / liked 0.4 / hostile 1 / perThousandKm 0.25); joint practices: the
  rules' practice settings (2 partners, host 1, 2 days each, travel tier national).

## 60. The depth chart: one chart, yours or the head coach's (Rob 2026-12-07)

Before this the chart was only built on regular-season game days and at the cut-down: empty in a new league until
then, and last season's (with players who'd left) all offseason, while camp practice groups, joint-practice scouting,
promises, the locker room and scheme fit read it.

- **One chart from league creation:** every club's chart is built when the league is created and kept from then on.
- **A head coach's chart** (every AI club, and yours when you hand it over) follows every move: it's rebuilt the
  day the roster changes (a signing, release, trade, call-up) or the playbook does, and on game days as before. An
  injury isn't a move: between games an injured starter keeps his place on the chart; the game day's chart plays
  whoever is healthy.
- **Your chart** is yours from the day you take the team: it keeps your order. A player who leaves the team (released,
  traded, retired) leaves a **blank spot**, a hole; nobody moves up and nobody new is added (a signing or a draft pick
  is on it only when you put him there). Injured players stay where you put them.
- **Game days:** the head coach covers your holes and your injured for that game only (your order first; an
  unavailable player's place goes to the next one). After the game your chart is back as you left it, holes and all.
- **The holes warning:** a to-do each time your starting spots' holes grow ("fill them, or the head coach takes the
  chart"). Taking the staff's word, or delegating the to-do, hands the chart to the head coach. You can take it back
  any time; it's yours again as it stands.
- **Mandatory every game day (Rob 2026-12-08):** while any starting spot is empty, Continue holds on each of your game
  days (preseason, regular season, the playoff day once you're seeded) until you fill them or hand the chart over.
- **Starter changes** (the soak's count of a head coach replacing a healthy starter) count in the regular season only,
  and a starter's job is decided on game days: between games the chart shows who'd start, but the job (the
  incumbent a challenger must beat by the margin) changes only when a game's chart is picked.
- **Known issue (parked, Rob 2026-12-08):** counted over a whole regular season, head coaches replace a healthy
  starter about 13 times a team (the soak's target is 0-3; the old 2.8 had only counted the offseason before week 1).
  Measured: 12.7-13.4 a team a season, 4 seeds x 5 seasons. The target or the head coaches' patience is to be decided.

## 61. Roster cover: dressing a full 48 through injuries (Rob 2026-12-08)

The methodology is `docs/design/roster-injury-methodology.md` (Rob's answers in its section 14). Numbers are
`data/roster/policy.json` "cover" (placeholders, tuned on the soak). Before this a player out 1-3 games (too short for
IR) held a spot on the 53, so the roster looked full and nobody was signed, and elevations only came when a group fell
under its minimum: a few short injuries left a team dressing 44-46.

- **The ladder, by the doctor's read of games out:** day-to-day (Questionable, Doubtful) and 1-3 games: keep him on
  the 53 and cover with elevations. 4 or more: IR as before (#82), and the spot is filled. Injured players are never
  released to make room.
- **Elevations (game day, before the readiness roll; the real deadline is the day before, so a game-day scratch isn't
  replaced):** each man counts by the doctor's odds: healthy 1, Questionable 0.7, Doubtful 0.25, Out 0. Up to 2 a
  game, 3 a player a season (the rules). First a group under its minimum (2 QB, 8 OL, 5 DL, 5 CB...), then while
  the expected healthy count is under 49 (48 + a cushion of 1), the best fit: value, plus 4 a body a group is under
  its minimum + 1; then any practice-squad player worth 2 more than the 48th of the expected actives (counting those
  at 50 %+ to play) comes up over a healthy scratch. Real teams elevate about 1.4 a game, short or not.
- **A lasting hole (the Tuesday after a game):** a group short of healthy players for a 3rd game running (2 covered
  already), with 2 or more out 2+ games, or with no practice-squad player left to elevate (all at 3), gets a player
  for the season: his own practice squad first (a promotion), else the best free agent worth a spot (52). Room: the
  least valuable healthy player (value decides; it already counts a young player's upside, Rob Q3), never from a
  group at its minimum; one who'd clear waivers is stashed for the practice squad (#58).
- **Room for an IR return** and for a group minimum also comes from the least valuable healthy player, never the hurt.
- **Practice squads restock** (AI clubs, daily in season): below 16, the best young free agent (27 and under), with a
  bonus of 6 where the squad is under its keep count (QB 1, OL 2, DL 1, Edge 1, LB 1, CB 1, S 1, WR 1); only with cap
  room for next week's squad pay, the new man included.
- **Camp bodies** (AI clubs, every 3 days from camp to the cut-down): a group with fewer healthy players than it needs
  to practise (QB 3, RB 4, WR 8, TE 4, OL 12, DL 7, Edge 5, LB 6, CB 8, S 6) signs the best young free agent there
  (28 and under; with nobody left in the pool, a street free agent: a fringe player of 23-26, made like the undrafted
  pool's, 2 below its mean); with the 90 full, the least valuable healthy player of a group 3+ over its count goes.
- **Lost starters and trades:** no special rule (Rob Q4): the roster audit counts a player's expected games this
  season, so a starter out for the year raises the team's need there and trade interest follows it.
- **Your team (Rob 2026-12-09):** your staff's IR calls and lasting-hole fills wait for you as decisions on the to-do
  list. "IR or keep" (the doctor's read and the cost: the spot opens for at least 4 games, a return designation if he's
  back): IR, or keep him on the 53 (not asked again for that injury). A lasting hole: up to 3 choices (your practice
  squad's best there, then free agents worth a spot, the staff's pick first) and who'd go to make room; pick one, or
  none. Accept takes the staff's call; no answer by your next game day, the staff make it (the open decision stops
  Continue the day before, so you see it). Hand it to the staff and they make every one from then on (take it back
  any time). Group minimums (a team with too few players at a group, hurt or not), practice-squad restocks and camp
  bodies stay the staff's. Your game-day 48 and elevations are yours at the check-in (below) unless you've handed them
  to the head coach.
- **The game-day check-in (Rob 2026-12-08):** on the morning of each of your regular-season games the doctor's
  report comes out (Questionable, Doubtful, Out; the practice week isn't moved) and Continue holds ("Game-day
  check-in") until you set your actives. The staff propose 48 (their elevations included, up to 2 from the practice
  squad); you take them as they are, change them, or hand the actives to the head coach for good (take them back any
  time). Your list is checked: your own 53 and practice squad only, nobody the report has Out, 48 at most (47 without
  8 offensive linemen), elevations within 2 a game and 3 a player a season. The game-day readiness roll still comes
  after it, so a player you dress can still be a late scratch. Your chart on game day picks only from your actives.
  Game day's holds come in order (the chart's holes, then your 48); once both are cleared the day's stop is game day
  again (play the game, or let the sim), never played past.
  The playoffs are one day for the whole bracket, so the head coach sets those actives; the chart hold still applies.
  An AI club's morning runs the same way with no hold.
- **Soak checks** (real 2022-25 transaction logs; elevations counted from two full weekends, the rest estimates):
  team-games dressing 47-48 98-100 %; 45 or fewer under 0.5 %; elevations 1.2-1.6 a team-game; practice-squad
  promotions 3-9 a team a season; IR placements in season 10-20; outside signings to the 53 2-10; injured players held
  on the 53 1.5-4 a team-week; camp bodies 3-12 a team. Measured (4 seeds x 5 seasons, 2026-12-08): dressing 47-48
  99.9-100 %, 45 or fewer 0-0.1 %; elevations 1.48-1.58 a team-game; promotions 7.5-8.2; IR placements 7.9-8.1
  (under the real 12-18: the injury model makes too few long injuries; watch); outside signings 5.3-6.1; injured held
  2.0-2.1 a team-week; camp bodies 4.4-4.7.

## 62. Person generation (#184, person-bible Part 12; built 2026-12-09)

Management (`mgmt/src/progression.cpp` `roll_body_on`, `roll_development`; data `data/players/person-rolls.json`).
Every number here is from Part 12; "placeholder" ones are marked there.

- **Body groups.** The position groups, with OL split into **tackles** (made at LT or RT) and **guard/centers** (LG,
  RG, C); a player keeps the body group he was made at (a body-fit convert takes his new group's). Staff have their own
  curve.
- **Height:** each body group's average and spread, with limits set group by group (QB 75.0 in, spread 1.5, 70-80;
  tackle 77.5, 1.0, 74-81; guard/center 75.0, 1.1, 72-78; staff 70.0, 2.8, 65-80; the rest in the data). The tail
  roll: 93.5 % the normal spread, 6 % x1.6, 0.5 % x2.2; a roll past a limit lands on it.
- **Weight:** centre = the body group's average + 6 lb an inch of height over its height average; spread x0.85; tails
  6 % x1.8, 0.5 % x2.6; the group's limits (QB 215 lb, RB 210, tackle 310, guard/center 315, DL 300, LB 235, CB 195,
  S 205, staff 200 lb spread 28, 140-330).
- **Arm:** + 0.45 in an inch of height, spread x0.85, no tails, to the nearest 1/8 in (tackle 34 1/2, guard/center
  33 1/2). **Hand:** + 0.3 hand spreads a height spread, to the nearest 1/8 in (staff 9 in, 7 3/4-10 1/2).
- **Throwing hand:** 1 in 10 left (placeholder), set at creation. Shown "Throws: R / L". Not sent to the sim yet
  (no field).
- **Staff:** rolled on the staff curves; a former player keeps his playing body. Shown on staff pages.
- **Physical rolls** (speed, acceleration, quickness, change of direction, balance, strength, jumping, stamina,
  toughness, and arm strength): a bell curve around his body group's **typical**, spread = (elite - typical) / 1.96
  (stamina and toughness: (99 - typical) / 3.09; arm strength: the listed spread), + (level + talent + 8 - 75) x 0.55
  (the light talent lift as before), squeezed x0.5 past the position's **elite**, clamped 0-99 (specialists: speed
  36-76, acceleration 48-86, quickness 52-90, change of direction 55-90, jumping 55-90). Potentials keep to the same
  limits. Body links on the centre: speed -1.5 and quickness -1.5 a 10 lb, acceleration -1, change of direction -1.5
  a 10 lb and -1 an inch of height, strength +3, stamina -1 (over his body group's weight average); jumping,
  balance, toughness, arm strength none.
- **Other links:** hands +2 ball security, +1 catching an inch over his body group's average; arm length +4 press an
  inch (#184 115, marked for tuning); the technical weight links (hit power, leg drive, anchor, run and pass block
  power) stay. Height no longer moves jumping, press or catch in traffic; arm length no longer moves pass breakups,
  block shedding or pass block technique.
- **Drills** (combine, pro day, private workout: one reading per player with a small wobble; your own players
  exact): the 40 (4.22 s at 99, +0.0195 s a point, +/-0.03), the 10-yard split (1.40, +0.01, +/-0.02), the short
  shuttle (3.81, +0.02, +/-0.04; quickness), the 3-cone (6.42, +0.033, +/-0.05; change of direction), the bench
  (strength - 56 reps, a rep fewer an inch of arm over his group's average, +/-1), the vertical ((jumping - 9) / 2 in,
  +/-1), the broad jump (44 + 0.6 x jumping + 0.35 x acceleration in: a corner about 124, a lineman about 105, +/-2),
  the radar gun (62 mph at 99, -0.25 a point, +/-1); height +/-1/4 in, weight +/-2 lb, arm and hand +/-1/8 in. Shown
  on the player page (feet and inches, e.g. 6'3" (75 in)) and beside each rating.
- **Leadership** (a 1-20 trait): centre 10 (Captain 16, Mentor 15), spread 3, the shared tails, pulls per point from
  10.5: professionalism +0.15, competitiveness, work ethic, resilience +0.10, ego -0.10 (above 10.5), coachability,
  loyalty +0.05. Drifts with the other traits (mentoring.json). Its readers on 1-20: the room's voice x0.6 at 5 or
  less to x1.4 at 19+, mentoring 5 to 19, a players-only meeting from 14, a retired player's coaching chance x2 at
  15+, and his share of position-coach jobs weighted by leadership and seasons (no gate). Sent to the sim as is.
- **Motor** (was hustle; a 1-20 trait): rolled with the personality (Grinder and Competitor 16); drifts with the
  traits; sent to the sim's 0-99 hustle as (motor - 1) x 99 / 19 x his buy-in on the day (x0.80 at the worst to
  x1.10 at the best). Read from tape (notes on the football track).
- **Buy-in on the field:** scheme discipline -8 to +2 points (worst to best; not sent yet), motor's multiplier
  (above); toughness no longer moves.
- **Recovery** (the hidden trait, was healing) clears fatigue and wear: nightly 0.0952 x (0.7 + 0.6 x (recovery - 1)
  / 19), weekly wear 0.01428 x the same (the old rates x1.19, so the league's average clearing stays).
- **Tendency seeding:** weight pushes seeks contact only (+1 a 10 lb over his body group's average); speed pushes
  scramble and bounce only; height none.
- **Scout lines** (`data/fog/scout-lines.json`): through the scout's estimate, five bands a rating - +3 to 5, +6,
  elite, -3 to 5, -6 - against his position's typical (the physical rolls; elite = the roll's elite) or his group's
  league average (mental and technical; elite = the group's top 2.5 %). Only ratings his role weights (physical:
  all); the 6 furthest out are kept. "Big hands" / "Small hands" at 3/4 in over or under his group's average.
  "Pure speed" and "Sees the game early" are gone; "Long and physical" stays. Character notes for leadership; tape
  notes for motor. The scouts' size bias reads height and weight together.
- **Measured** at batch end.

## 63. Batch-end measurements: player capsules and #184's sim items (2026-12-09)

The "measured at batch end" entries for the capsule build (sections 17-18, 2.x of Part 3's bodies, width) and #184's
sim items (every number still marked for the final tuning). Branch capsules/build at 0b22900 (main merged in) against
main at 4d5dc61, the same tuner on both. All ratings 75, even teams. Nothing here was tuned: the numbers marked for
tuning wait for Rob's yes on each proposal.

| Measure | NFL target | main | capsules + #184 |
|---|---|---|---|
| Games (`tune --game 100`): points a team | 21-24 | 21.6 | 23.5 |
| yards a carry | 4.2-4.6 | 4.10 | 4.47 |
| rush attempts / pass attempts | 25-29 / 31-36 | 23.7 / 36.0 | 25.3 / 36.4 |
| completion / yards an attempt | 62-68% / 6.5-7.5 | 67.0% / 6.79 | 63.6% / 6.79 |
| sacks a team | 2.2-2.8 | 1.68 | 1.44 |
| turnovers | 1.0-1.5 | 1.15 | 1.38 |
| first downs / 3rd-down conversion | 18-21 / 37-41% | 15.7 / 37.6% | 16.2 / 41.2% |
| punts / field goals made | 3.3-4.0 / 84-88% | 4.47 / 87.8% | 4.17 / 89.6% |
| 11-on-11 passes (`--eleven --reps 400`): pressure / sacks of dropbacks | 30-35% / 6-7% | 18.3% / 3.4% | 31.5% / 10.2% |
| completion / yards an attempt / interceptions (coverage mix) | 60-70% / 6.5-8.5 / 1.5-3.5% | 62.7% / 6.8 / 1.7% | 60.5% / 7.0 / 2.0% |
| Runs (`--running --reps 400`): yards a carry / stuffed / 10+ | 4.2-4.6 / 15-20% / 9-13% | 4.78 / 16.8% / 11.3% | 4.22 / 15.2% / 9.0% |
| Open-field tackling (`--tackling --reps 400`): missed + broken | 10-20% | 25.7% | 28.0% |
| yards after contact / fumbles a touch | 1.5-3.5 / 0.5-2% | 3.00 / 0.9% | 4.89 / 1.6% |
| one tackler head-on: broken / yards after contact | - | 23.6% / 6.4 | 33.9% / 9.4 |

7-on-7 passes (`--passing`): 64.0% complete, 8.0 yards an attempt, 2.2% intercepted (in range). Separation by
coverage: `--separation --reps 200` (no target).

Read with it: the capsule build's tackling is softer head-on (more broken tackles, more yards after the first
contact) - the dive's aim and the contact size are the proposal's own calibrations (still to do, on the capsule
session's list). Pressure came into range and sacks over it in 11-on-11, while games still sack too little: the
pass-rush proposals decide it. The slow set at this point: 70 of 84 pass; the 14 are #184 rating effects waiting on
tuning proposals, QB realism's sacks (failing on main too), and three (the bell cow's share, scheme discipline's busts
and freelancing) that moved with the tuning undone on 2026-12-09 (catch shift, batted balls, the pull read).

## 64. The schedule (#132 schedule review, built 2026-12-11)

Management (`mgmt/src/schedule.cpp`, `data/league/schedule.json`). Numbers marked placeholder are to tune; measured at
batch end.

**Opponents (the formula, 16-20 games, 2 conferences x 4 divisions x 4 teams).**
- Division rivals twice (6); one own-conference division in full on a 3-year cycle (4); one other-conference division
  in full on a 4-year cycle (4); the same-finish teams of the two other own-conference divisions (2).
- **17th game:** the same-finish team of the other-conference division the club plays in full two years on. Home and
  away 9 / 8: the first conference hosts the 17th game in even league years (counted from the first season), the second
  in odd ones.
- **Games 18-20** (#18's votes; judgement call, the proposal named no rule): same-finish games against the other
  conference's two divisions still unplayed (one and three years on), then the opposite-finish team of the 17th game's
  division. The 3- and 4-year cycles are unchanged.
- Other league shapes: the balanced generator (division twice, the rest spread evenly).

**Weeks.**
- One bye (two at 18+ games, #18) in weeks 5-14; at most 6 clubs on a bye a week.
- **Weeks 1-2 and the last two weeks are division games for every club** (Rob: always). Hard for the formula; the
  balanced generator only tries.
- **European road blocks** (replace "no back-to-back transatlantic away trips"). A trip is a run of road games in
  consecutive weeks on the far side of the Atlantic; a bye or a game at home ends it. A North American club's European
  club road games come in blocks of 2 back to back (one left over when it has an odd number); a European club's North
  American road games come in swings of 2-3; no trip is longer than 3 games (international games included). Hard for the
  formula; custom leagues (balanced generator) are held only to the length caps.
- A division back from a road block takes its bye right after it where it can; otherwise the whole division rests the
  same week (soft).
- Soft: road trips at most 3 games, no rematch two weeks running, the holiday hosts at home in the holiday week.
- The solver keeps the best schedule that meets the base rules (games, no clashes, byes); a road block or division week
  it can't meet is reported (`check_schedule`, the soak's "fell short" row), never a crash.

**Game days and slots** (all placeholder). The sim plays every game of a week on its game day; the slot bills it,
sets rest days and the short-week preset.
- Thursday night: one game a week (not the last week); a holiday week (week 12) gives the two traditional hosts (DET,
  DAL) a Thursday day game when they are home. A club plays at most **one Thursday game** (holiday included), never a
  road Thursday straight after a road game, never a Thursday after Monday night or a trip abroad, never in Europe. A
  club off a bye isn't paired with one on a short week where avoidable.
- Sunday night: one game; Monday night: one (two in week 1); late-season Saturdays: 2 games in each of the last 3 weeks.
- **Primetime** (Thursday, Sunday night, Monday night) by draw: market (1-5) + last season's finish (4 - place) +
  2 for rivals + 1 for a division game + a 0-3 random draw; at most **6 a club** (Rob 2026-12-12: 6 for now, to be
  decided in the Calendar and Weekly Flow Bible; was 5). The holiday game counts as primetime (Rob 2026-12-11). Games in
  Europe are Sunday early, never primetime.
- The rest: Sunday early, or late when the home club sits 2+ hours west of the visitor; otherwise 35 % late.
- Rest days: Thursday -3, Saturday -1, Sunday 0, Monday +1 from the week's Sunday.

**Short week.** A Thursday game straight after last week's game takes the `short_week` practice preset (placeholder:
recovery, two walkthrough days, Thursday-Friday off, no pads).

**Travel ("where he flew from").** The travel penalty and the practice week's travel load use the leg the club flies
to the game: from home; or, inside a road block, only the hop from the last game's city (no transatlantic flight).
The transatlantic flight is paid once a trip, on the flight out (it stands for the flight home too). A home game never
travels (fix: a European club's home game against a North American club used to load its practice week with an
intercontinental travel day).

**Flex (late season).** From 7 weeks before the end, 2 weeks ahead, the league moves a better Sunday afternoon game
into Sunday night when its two clubs' win share beats the current game's by 0.15 (both under the primetime cap, not in
Europe); once a week.

**Release day.** Mid-May (May 13, placeholder): the schedule's news (primetime games, international games, the opener;
your club's toughest stretch and any club whose draw is far out of line). Before it the opponents are known, the dates
aren't (the UI shows the opponents only).

**The fairness report** (`schedule_fairness`; the league tool's season report, the franchise export's
`scheduleFairness`, the release news): per club the strength of schedule (opponents' win share last season), the rest
differential (days of rest vs the opponent, summed), short weeks (5 days' rest or fewer), primetime and Thursday games,
miles (every flight, out and home), trips abroad, the toughest 4-game stretch. Flags (placeholder): rest differential
6+ days, 3+ short weeks, more than 6 primetime games, strength of schedule or miles 2 sd out of line.

## 65. Stadiums, relocation, season tickets and business news (#103-#106, built 2026-12-11)

Source: `docs/design/proposals/104-stadium-and-season-tickets.md` (#104, #105, approved 2026-12-01 with Rob's scope and
Q1-Q7) and `101-small-extras.md` (#103, #106, approved 2026-12-01, Q3-Q5). Code: `mgmt/src/stadium.cpp`,
`season_tickets.cpp`, `budget.cpp` (`budget_news`), `facilities.cpp` (the ribbon), hooks in `business.cpp`; data:
`data/league/stadiums.json`, the `seasonTickets` and `budgetNews` blocks of `data/business/business.json`, the `ribbon`
block of `data/facilities/facilities.json`. Every number is a placeholder to tune (#103-#106) except the proposals' own
(holder shares, about one new stadium every 2-3 seasons, 3-4 build years, the 3/4 vote, about 10 % budget moves, 3-6
budget stories and 3-8 ribbon cuttings a season). Measured at batch end.

**A new stadium (#104).** The owner dictates it: no goals talk, no budget ask, no say for you. Each stadium has an age
(at the save's start rolled 2-50 seasons). At each new league year (before the facilities' upkeep and the owner's
letter) every club with no build under way and a stadium 20+ seasons old gets a weight: age ((age - 20 + 1) / 25, at
most 2) x the stadium group's league rank (rank / teams: the worst highest) x (1 + 0.5 x (spending - 10.5) / 9.5) x
(1 + 0.15 x (market - 3)); the league's chance of 0.4 a season is shared by weight (about one new stadium every 2.5
seasons). An announced stadium opens 3 or 4 league years later; the club plays in the old one until then. The city
deal is flavour: public money half the time; the owner pays 30-60 % of it with public money, 70-100 % without. News (a
headline), a groundbreaking line, and a letter to you (a to-do) when it is yours.
- **During the build:** every budget area's ceiling (#49: Players, Staff, Facilities) x (1 - 0.15 x his share); floors
  stay (the Players floor still covers the cash floor). Half the owners add a profit goal ("Turn a profit while the new
  stadium is built", #15) each build year when they have none. Stadium parts take no projects ("its parts come with
  it").
- **On opening:** every stadium part (#78) rolls upward 1 + floor(u x (1 + 3 x quality)) steps (at most State of the
  art), its project ends and its ageing clock restarts. Quality = 0.6 x his spending scale (0-1) + 0.4 x the market
  (0-1) (there is no owner wealth: the market stands in for it). Capacity moves by -5 % to +15 % (by quality and a
  roll), rounded to 100, held at 50,000 or more (and at most 90,000 or the old capacity if larger). The roof may step
  up open -> canopy -> dome -> retractable with chance 0.25 + 0.35 x quality (+ 0.2 in a cold city). Every fan type's
  satisfaction target gets +8 the opening season, +5 the next, +2 the third. With chance 0.5 his budget style
  (spending scale) moves 1-2: looser after public money, tighter when he paid 70 %+ privately. The new stadium gets a
  new name (Rob 2026-12-11, review M7): with chance 0.7 naming rights ("<sponsor name> Stadium / Field / Park"), otherwise
  "<city> Stadium / Field / Memorial Stadium"; a dome or retractable roof is a "Dome"; never the old name; the headline says
  what it replaces. Placeholders (#104). A headline and, for yours, a to-do.

**Relocation (#104).** AI clubs only. At a new league year an AI club with a stadium 25+ seasons old, in a market of 2
or less or with fan confidence under 45, and an owner of patience 8 or less files to move with chance 0.03 (one filing
a year at most; none while one is pending or within 8 seasons of the league's last move), to a free city
(`stadiums.json`'s ten, or any data city no club uses). The owners vote at the annual meeting: 3/4 of them (24 of 32);
each yes when 0.6 + the room's mood (sd 0.3) + noise (sd 0.45), - 0.8 for a city within 400 km of his own, > 0; the
mover always yes. A passed move happens at the next new league year: the club keeps its id, history and records; a new
identity era in the new city (name, colours and logo stay; the stadium takes the new city's stadium name); half the
time an AI rebrand from the pool starts for draft day (#23); the old city's fans are lost: the fan base starts at half
a normal one for the new market, mostly casual (casual 48 %, fair-weather 15 %, core 12 %, family 12 %, corporate 7 %,
hardcore 4 %, international 2 %), drifting each season toward the city's own mix; satisfaction and confidence start at
55; season-ticket holders start fresh. A new stadium opens with it 80 % of the time (a build under way opens with the
move). Your owner never moves you: a passed filing for the club you run is dropped. **Commissioner mode**
(`commissioner_relocate`, journalled): any club, yours included, any time, to a free city, at once, with the same
results; the save becomes Commissioner mode. Divisions stay as they are (no realignment).

**Season tickets (#105).** Each fan type has a holder share: hardcore 60 %, core 35 %, corporate 30 %, family 20 %,
fair-weather 10 %, casual 5 %, international none. 75 % of the general seats are sold as season tickets. Demand each
spring = those seats x (ticket demand at the market reference / the priority's fill rate) x (standard price) ^ -0.8,
split over the types by mix x holder share; the base is the sum of every type's holders. At the new league year (after
the season price is set) each type renews: base + sat x (satisfaction - 50) / 50 + win x (last season's win share -
0.5) - price x (the standard price's rise), within 30-99 %:

| Type | base | sat | win | price |
|---|---|---|---|---|
| Hardcore | 0.95 | 0.03 | 0.04 | 0.15 |
| Core | 0.90 | 0.06 | 0.15 | 0.40 |
| Family | 0.86 | 0.06 | 0.15 | 1.20 |
| Fair-weather | 0.78 | 0.10 | 0.60 | 0.70 |
| Corporate | 0.86 | 0.06 | 0.35 | 0.70 |
| Casual | 0.75 | 0.08 | 0.30 | 0.80 |
| International | 0.70 | 0.08 | 0.20 | 0.80 |

Lapsed seats go back on sale: the waiting list first (by its type mix), then this spring's new demand; demand left
over joins the list, and each type's names on the list stay with that type's renewal rate (so a winning club in a
small stadium keeps a full base through a bad year). Fewer seats than holders (a smaller stadium) trims holders
evenly. At every regular-season home game the holders come and pay the season price; single games sell the rest at
the game's price (playoff and preseason gates as before). **Seat tiers:** standard (the season price), club, loge and
luxury (the premium seats, split 60 / 25 / 15 %; each sells at the suites' price per seat x its price index, demand x
index ^ -1.2, at most every seat). The business staff set them by default (standard: the season price for the
priority's fill, as before; premium: the reference 1.0, as before #105); you can take them over (and hand them back);
the standard price is set outside the regular season (before the first game it applies at once; after the last game
from the next league year), every tier within 0.85-2.0. With the business layer off the staff handle it unseen (no
renewals in the model). The view: holders (total and by type), seats, renewal rate, waiting list, the spring's
lapsed / from the list / new sales, this season's season-ticket revenue, the tier prices, who sets them, and the risk
line ("Business risk: N holders lost ...") when renewals fall under 85 % with seats unsold. No seat licences.

**Owner budget news (#103).** After every owner's letter at the new league year, each club's total against last
year's over the league's mean change (prices and revenue growth out); a move of 10 %+ is a story, the biggest 6 a
season only, in words, never numbers: "Harbor's owner hands his GM a bigger budget after the title run" / "... tightens
the purse strings after a losing season and falling attendance". His reasons, up to two, from #49's drivers: the title
run, a winning or losing season, revenue against the league's (5 %+), attendance down 3+ points of fill, last year's
carry-over or an advance being repaid (3 %+ of the total), a stadium build. Your own club like anyone's.

**Ribbon cutting (#106).** When an upgrade opens, a story if it is big (its step's base cost in the top third of every
part's step costs) or it lifts its group's word: "Ribbon cut in Harbor: a new medical centre opens (State of the art);
Harbor's training facilities now rank among the league's best" (top 1/8 of the league in that group) or "... are now
Excellent". At most 8 a season league-wide, yours always. A groundbreaking line when a big stadium project starts
(Q5), and for every new stadium. No new effect: what #78 does on opening stays as built.

**Soak (#20 register #101, #104).** Owner budget news a season (3-6); ribbon-cutting news a season (3-8); new
stadiums announced a decade (3.3-5); relocations in the run (0-3) and your team moved by its owner (0); during builds
every ceiling's cut (4-15 %) and the Players ceiling's room over its floor (5+ $M at 2027 prices); season-ticket
renewal, the league mean (80-95 %), in a bad year (under 40 % wins) hardcore (90 %+) and fair-weather (40-80 %), and
hardcore over fair-weather (10+ points); clubs with a waiting list (15-70 %).

## 66. Betting odds (#126, Rob 2026-12-02)

One fictional sportsbook (**Gold Coast Sportsbook**, an invented name) is the league's only market. It reads public
information only and never true ratings, so it can be wrong for the same reasons the media are. Nothing in the game
bets, and **nothing reads the odds back**: no rating, morale, sim, AI decision or other system moves with them (Q7; the
odds' news items are all feed-tier, never headlines, because the power rankings' blurbs read headlines). Settings:
`data/odds/odds.json`; every number there is a **placeholder (#126)** (the proposal gives only the soak targets).

- **The league setting:** `sliders.bettingLines` in the rules (on by default). Off: no lines, futures, live odds or
  mentions; every reader returns nothing.
- **The book's points rating:** each team's offence and defence in points a game against the league mean. A new season
  keeps 0.6 of last season's and adds the public roster view (the top 24 public profiles, as the power rankings read
  them): 12 points per +100 % of the league mean, split evenly. With no rating yet (a new league), last season's point
  differential a game x 0.35 stands in. Centred on 0 each season. After each game it moves by 0.12 of the scoring
  miss against the closing expectation (each side's points capped at 21 off).
- **A game's line** (the spread is the home side's number; half points): expected points for each side = the league's
  mean points a team (this season's once two weeks are played, else last season's, else 22) + its offence - the other's
  defence +/- half the edge - its missing starters. The edge: the placeholder model's home edge (base + travel tier +
  altitude), the away team's travel fatigue (`travel_penalty` x 0.55 points), +0.5 to a team off its bye. Spread =
  the expected margin's negative (+ public money's shade), total = the sum (+ the forecast). Win chance from the
  spread: a normal curve with sd 13.5; the moneyline splits a 4.5 % margin over both sides, rounded to 5.
- **Missing starters:** a regular starter is one who started half his team's games this season (after 3 games), else
  8+ starts last season; a new league uses the published chart's base-package starters. His worth: by position, QB
  5.5, WR / Edge 0.7, CB 0.6, RB / TE / OL / DL 0.5, LB / S 0.4, K 0.3, FB 0.2, P 0.1, LS 0, others 0.4; plus 0.04 per
  public-profile point (at most +1). Only the starting QB (most starts) counts at QB. Offence groups cost points scored,
  the rest points allowed. The chance he sits: Out 1, Doubtful 0.75, Questionable 0.25; suspended 1; on Monday an
  injured starter whose seen range starts at 1+ games 1, a shorter one 0.5; Friday a starting QB not first on the chart
  is benched (1).
- **The week:** the **opener** on the Monday before the game (week 1: six days before). **Wednesday, Thursday and
  Friday** the injury report after each practice (and late news: suspensions, a public QB benching) moves it;
  **Saturday** the forecast and public money; the **closing line** at kick-off. Each move keeps a one-line why: "Moved
  from Skyline -3 to Skyline -4.5: Freedom QB J. Smith listed Questionable". The week's moves are worked out on game day
  (the injury report itself is built on game day in this code), dated to their day. A week's move of 2.5 points or
  more makes the news feed.
- **Weather** (management has no forecast; a simple one from city climate): open-air stadiums only (domes and
  retractable roofs never). Snow (December to February, cold cities) 15 %, else rain 15 %, else wind 10 %; freezing
  (December to February, a December high of 2 C or less) when nothing worse. Totals: snow -3, wind -2.5, rain -1.5,
  freezing -1. The rules' weather slider off: none. Only the book reads the forecast; the game's own weather doesn't
  follow it.
- **Public money:** the share on the home side = 0.5 + 0.04 per market-index step (above 3) + 0.04 per win above 1.5
  in the last 3, each team's against the other's, + 0.06 toward the favourite + noise (sd 0.04), 0.15-0.85. A side with
  62 % or more gets a half-point shade ("the public is on the Skyline (68 % of bets)").
- **Graded the Monday after:** who covered, over / under, the closing line kept on the result. Each team's record
  against the spread and over / under per season. A closing underdog of 7+ points who wins makes the feed.
- **Live odds in game:** a moneyline from a win probability (`live_moneyline`; the 3D game's `front_live_moneyline`),
  for #14's public win probability (the booth's stand-in until #14's model is built).
- **Futures:** opened with week 1's lines, moved each Monday and after the regular season, graded at the season's end.
  2000 simulated seasons from the book's rating (each team's level may sit sd 2.5 from it over a full season, less as
  games are played; games sd 13.5; division winners by wins; playoff seeds division winners first, byes, the best seed
  hosts the worst, reseeded; a neutral final). The preseason win total is the projection to the half win (-110 both
  ways); title and division odds carry a 25 % hold. Shown beside the experts' preseason picks: **#55's reporters aren't
  built, so that column is empty**. Award futures: not built (management has no season awards yet).
- **Where it shows:** schedule cards, the preview and the slate (`odds.h` `line_text` / `line_json`, `GameSession::line
  / slate / futures / ats`, `NextGame::line`, the front's `FrontGame::line`, `FrontView::slate`, `matchupLine`,
  `FrontMatch::line`), the prototype's Schedule (a Line column, the moves on hover) and League > Futures. The booth,
  reporters (#55) and fans (#121) don't mention it yet (fans speak only when a mood moves notably).
- **Soak** (register #126; the proposal's targets): closing spreads' average miss 10-11, sd 12-14; favourites win 63-70
  %; home covers 45-55 % of decided games; the team furthest from 50 % against the spread inside 2.5 luck sd's; lines
  moving over 3 points without a starting QB 0-1 % and the mean move 0-3 (our reading of "a few points at most");
  preseason win totals miss by 2-3 wins. Measured at batch end.
- Tests: `mgmt/tests/test_odds126.cpp`.

## 67. The agency business (#65, built 2026-12-11)

Builds on #42's agents (about 120 agents, five agencies). Agents compete for clients the way teams compete for players.
It reaches you only as news, the Agent page, the agents list and packages in your talks: nothing to manage. Code:
`mgmt/src/agency.cpp` (`agency.h`); settings `data/contracts/agency.json`. The proposal's own numbers are the 5-day
notice, the +3 % statement ask, the 2-4 % package discount and the soak targets; **every other number is a placeholder
(#65)**, to tune against the soak. Measured at batch end.

**Agencies are records.** Each agency keeps its founding season, its strength, its clients and agents at each season's
end (the trend on the agents list) and its history (hired, left, joined, started, folded, merged). An agent keeps his
own moves. Every agent now has a school and a home region (a US state or a country) for recruiting ties; an agent who
was a player has his own.

**A1 Recruiting prospects.** A prospect has no agent until he declares: the upcoming class has declared; the class
after it declares at the underclassmen's deadline (January, before the combine). That day every declared prospect
without an agent is pitched:
- an agent pitches 2 + work ethic x 0.4 / 4 + 0.4 per agent at his agency prospects (rounded, at least 1);
- agency agents go first, best (Negotiation + Relationships) first, each picking at random among the best 3 x his
  pitches still under 6 pitches (the consensus board's order);
- independents pitch prospects they have a tie with first, then the ones with the fewest pitches (passed over);
- a prospect nobody pitched picks among the independents.

He picks one by odds, exp(score / 0.6), where the score is:
- track record x 1.6: his agency's (an independent's own) first-round picks (1), second-round picks (0.5) in the last
  3 drafts and big deals (ranked top 10 at the position when signed, 1 each) in the last 3 seasons, against the
  league's best (0..1);
- Relationships: 0.6 x (rating - 10) / 10; reputation: 0.4 x (career seasons / 20, at most 1, + 0.25 for a former
  player);
- ties: same school +1.0, same region +0.6, a former player from his school +0.5, the same surname (family) +1.5;
- his personality (each (trait - 10.5) / 4.5): ego and financial ambition (their mean) x 0.6 x track record (the
  biggest deals); loyalty x 0.5 when there's a tie; professionalism x the agent's professionalism x 0.4 (the honest
  name).

Target: agencies sign about 70 % of first-round picks.

**A2 Switching agents.** Rolled on the first of each month for every player in the league (not prospects). His odds a
season are 0.01 plus each reason that applies:
- a poor deal: his latest signing (last 2 seasons) graded by the media at a log value-to-cost score of 0.25 or more
  (#72): +0.05 ("unhappy with his last deal");
- left unsigned: a free agent of 70+ still unsigned 30 days into the market: +0.08;
- his agent is Hostile with the team he wants to stay with (on its roster, mood 0+, his deal ending this league year or
  next): +0.06;
- a rival's pitch is A3, his agent leaving or retiring A4.

Then x (1 + 0.35 x (10.5 - loyalty) / 4.5 + 0.3 x (financial ambition - 10.5) / 4.5), at least 0.2; loyalty 16+
x 0.3. Timing: before a big contract (a 70+ player whose deal ends this league year or next, or a 70+ free agent)
x 2.5, otherwise x 0.6. Held to 0.95; a month is 1 - (1 - odds)^(1/12). The new agent is drawn by the recruiting
odds over every other agent, an agency's agents +0.6 x his (ego + financial ambition) lean when he leans that way.

The switch takes effect after **5 days' notice**. During it he can't sign: he won't talk (his ask says "changing
agents: he can't sign until ..."), free agency skips him and a signing is refused. When it ends the switch is news
("X switches agents before a big contract: A to B"); his relationship with your team is unchanged and the new agent's
with your GM is his own (#42). **Statement deal:** the new agent's first opening ask for him is + 0.03 x (his
financial ambition / 10), until the client's next deal. Target: 4-6 % of players a season, most before a big contract.

**A3 Poaching.** On the first of each month an agent tries with chance (attempts / 12): attempts = 1.5 x (1 +
(competitiveness - 10.5) / 9 + (financial ambition - 10.5) / 9 - (professionalism - 10.5) / 9), at least 0, x 1.4 at
an agency. His target is another agent's client who is rising (25 or younger, 65+, potential 5+ above) or heading into
a big contract, weighted by (overall - 50)^2. It works with logistic(poacher's score - holder's score - 1.5), the
holder helped by the player's loyalty (0.5 x (loyalty - 10.5) / 4.5) and an agency (+0.5) and hurt by the player's
switch reasons (10 x their sum). A success is a switch ("a rival's pitch") with its notice. Fallout: the loser's
grudge against the poacher, 30 x (1 + ((resilience + ego) / 2 - 10.5) / 9), fading a third a season; at 15+ he
shops each free-agent client to 2 more teams when the rival has a free agent at the same group (bidding harder
against him).

**A4 Agencies grow, shrink, start and fold** (season end, after #42's careers):
- strength = the clients' share of the league's contract money + 1.0 x its share of early picks (rounds 1-2) in the
  last 3 drafts;
- hiring: each agency, strongest first, with chance 0.3 x (its strength / the mean, at most 1.5), hires the best
  independent with 8+ clients and Negotiation 12+ (by clients x Negotiation); he says yes with 0.6 + (financial
  ambition - ego) / 40. His clients come with him;
- leaving: (0.02, + 0.1 when passed over: his agency hired this season, or his list is under half its mean while his
  Negotiation is at its mean or better) x ego / 10. Each client follows him with 0.6 + 0.04 x (loyalty - 10.5) - 0.3 x
  (the agency's track record - 0.5), held to 0.05..0.95; the rest stay with the agency (another of its agents by the
  odds). A new hire doesn't leave in his first season;
- starting: an independent with 12+ clients and (financial ambition + ego) / 2 of 13+ starts his own agency with
  0.15 a season ("<surname> Sports Management" and the like);
- folding: an agency founded before this season with under 12 clients folds; each agent joins the strongest other
  agency with 0.5, else goes independent;
- merging: the two weakest agencies, both under 0.5 x the mean strength, merge with 0.05 a season;
- a retiring agent (#42 careers): the newcomer takes his seat at the agency (if it still runs); his clients go to the
  agency's other agents by the odds, 0.3 of them choosing again among everyone; an independent's clients choose again.

Agency moves are news (always in the feed). Target: about 4-6 agencies over 20 seasons, none holding most of the
league.

**A5 Packages.** In the re-signing window (the negotiating window to the new league year) and free agency's active
period, an agent with two or more clients in one team's talks (its free-agency offers, its own players' talks this
league year) may offer a package, rolled once a pair a window:
- a discount for doing both: chance 0.08 (x 2.5 when he's Good or Close with the team and loyal 12+); 2-4 % of the
  pair's value. Accepted, both players value that team's offers x 1 / (1 - the discount) until both sign there
  (done), one signs elsewhere (broken) or the window ends;
- leverage: a tough or hardline agent whose star (82+) is in the talks ties a lesser free-agent client (under 70) to
  him with chance 0.12: "take him too". Accepted, the team puts in an offer for the lesser client at his market price.
  Refused, he follows through with 0.6 x (resilience + ego) / 20: the star values that team's offers x 0.95 until he
  signs.

Your team answers within 3 days (no answer = declined; declining a fair package costs nothing). AI teams take every
discount, and a leverage package when they have a need at the lesser client's group and the room for both. Target:
a few a season league-wide, most of them discounts.

**A6 What you know.** Public: client lists, switches and agency moves (news), the agent's agency history. Through your
business side (your own player, or an agent your front office knows, #42 A7): why a player switched, the reason on a
player's notice, and a rival agent's pitch to one of your players (heard with 0.25, x 2 when you know the agent).

**Views.** Agent page, Clients tab: client history (gained, lost, why) and agency history. Player page, Contract tab:
his agent and since when, a notice period, a rival pitch you heard. The agents list (`agencies_view`): each agency's
agents, clients and trend (growing, steady, shrinking, new), the independents, the agencies gone. Packages:
`GameSession::bundle_offers` / `bundles` / `bundle_answer` (journalled), `Front::bundle_answer`. Export:
`franchise-agencies.json`.

**Not built:** #101's follow bell (switches and agency moves as FYI alerts) waits for #101; #118's news filters wait for
#118 (the news kinds are `agent_switch` and `agency_move`). The notice blocks free-agency and negotiated signings; the
other signing paths (minimum deals, the practice squad, waiver claims) don't check it.

## 68. Team discipline: the code of conduct's fines and benchings (#107, approved 2026-12-01)

The proposal is `docs/design/proposals/107-team-discipline.md`. Numbers are `data/locker/discipline.json` (every one a
placeholder to tune; the ones the proposal didn't give are marked "placeholder (#107)" there). Within-team only: arrests,
substances, flagrant fouls and suspensions stay with the league office (section 48). Code: `mgmt/src/discipline.cpp`.

- **The code (one row per infraction; 1st, 2nd, 3rd+ offence this season).** The league's usual code is the
  proposal's 1st-offence column with the 2nd and 3rd filled by its own ladder, x2 then x3 and the benching a step longer
  each time (Rob 2026-12-11, review L11): late $5,000 / $10,000 + 1 quarter / $15,000 + 2 quarters; missed meeting
  $15,000 / $30,000 + 1 quarter / $45,000 + 2 quarters; missed practice $25,000 + 2 quarters / $50,000 + 3 quarters /
  $75,000 + 1 game; missed treatment or rehab $10,000 / $20,000 + 1 quarter / $30,000 + 2 quarters; curfew $10,000 /
  $20,000 + 1 quarter / $30,000 + 2 quarters; failed conditioning test (camp) $5,000 a day until passed; conduct
  detrimental to the team $25,000 + 1 game / $50,000 + 2 games / $75,000 + 3 games; a post against the team (only under
  Locked down) $10,000 / $20,000 + 1 quarter / $30,000 + 2 quarters (placeholder). Weight clauses are dropped (person Bible): the camp test is conditioning only, and nothing
  fines a missed weight. A fine runs $0 to the team maximum ($100,000, placeholder; the CBA's schedule to check); a
  benching none, 1-3 quarters, or whole games (up to 4; 4 quarters count as a game).
- **The head coach writes it** at the new league year by his coaching style: fines x (1 + 0.05 x (style - 10.5)); a
  Taskmaster (style 16+, or the Taskmaster trait) adds a benching step to every cell that benches, a Player's coach
  (5 or less) takes one off. Steps: none, 1, 2, 3 quarters, 1, 2, 3, 4 games. You take it, edit any cell, refill a
  row's repeat columns from the ladder (x2 then x3 the 1st fine, the benching a step longer each column), set the
  social media line (Open, Careful (default), Locked down; one line for the team, #56's: the same setting drives the
  posts) or hand it back to him (the social line stays as set). Your code carries over as next year's draft. **Announced
  at camp and fixed for the season** (the social line too).
- **The strictness word:** the code's weight (fine / $10,000 + quarters, a game 4, over every cell) against the usual
  code's, x the social line (Open 0.95, Careful 1, Locked down 1.1): under 0.85 Lenient, under 1.15 Standard, under
  1.5 Strict, else Iron-fisted. The staff's read: "your captains will like it; 3 players will chafe".
- **Every player's standing reason from the code** (announced at camp; mood "The team's code", 1.5 x): (level - 1,
  within +-1) x (standards pull - leash pull), each (average - 10) / 10 - standards: professionalism, work ethic,
  competitiveness; leash: ego and 20 - coachability. x1.5 for a starter; resilience shrinks it (x (1 - 0.03 x
  (resilience - 10))). It spreads through ties as other mood reasons do.
- **Who breaks it (weekly, after each team's game):** #83's base rate (0.15 % a player-week) x the professionalism
  curve, x deterrence (1 - 0.3 x (level - 1) x (20 - professionalism) / 19, within 0.6-1.4): a strict code deters
  mostly the low-professionalism players. The kind by weight: late 35, missed meeting 20, curfew 15 (only after a road
  game), missed practice 10, missed treatment 10 (only a hurt player), conduct 5. A post against the team is not drawn here:
  under Locked down, each negative or cryptic post a player makes (#56) opens a case on the code's post row. At camp
  whoever reported out of shape fails the conditioning test: 3 days (a little) or 7 (out of shape) at $5,000 a day.
  #5's escalated practice fights and #6's walk-outs are conduct detrimental, on the code's line (the walk-out's old
  $50,000 to the team's cash is unchanged).
- **A case** is his nth of that kind this season; the counts reset at the new league year. **Your team:** a decision
  card ("QB Marcus Webb: missed practice (2nd this season). The code says $50,000 and 1 game.") with the head coach's
  advice. Stick to the code (accept; also what happens when nobody answers by your next game day), take the head
  coach's call, or adjust: a fine from $0 to the maximum and a benching, with a reason - first time in years (true
  only for his first offence with nothing in the two seasons before), a family matter (true in 10 % of cases, hidden),
  he's done this before (true for a repeat), no reason. Hand the cards to the head coach, or tell him to apply the
  code without asking (no card). **AI clubs and delegated cards:** the head coach sticks to the code 75 % of the time;
  otherwise a Player's coach goes easier (fine x0.5, a benching step off), a Taskmaster harder (x1.5, a step on), a
  balanced one either way; a Player's coach (8 or less) goes easy on his favourites (a leader or voice, or a Good tie
  with him) 30 % more often.
- **What a decision moves:** a fine is the "fined" mood reason as before (x1.5 for a high-ego player, 14+, under a
  Strict or Iron-fisted code; x0.5 for a professional player, 14+, held to the code). A benching is "Benched by the
  team" (-3, 6 weeks), x1.5 for a starter, x1.5 high-ego. Going easier than the code: his tie with you +3; harder -3.
  The room: sticking to the code (or harder on a repeat) is +0.15 buy-in; harder on a first offence -0.3; a Team
  leader or voice held to a benching +0.6 ("the code applies to everyone"). Going easier upsets professional players:
  "Standards slipping" (-0.8) for every teammate whose professionalism, work ethic and competitiveness average 13+,
  x (average - 12) / 4, x1.5 if he's a starter, x1.5 a repeat, x0.3 for a high-ego teammate, x0.4 with a reason that
  fits. You overrule the head coach's advice: "overruled" on his morale (-1, 8 weeks).
- **The double standard:** each decision against the team's earlier cases of the same infraction at the same offence
  number (this season and last), each relative to its own code line (severity: fine / $10,000 + quarters). Softer
  on a higher-standing player (Team leaders > Locker room voices > Core players > Low sway) is favouritism, harsher on
  a lower-standing one scapegoating, when the gap is over 0.5 and the softer case had no fitting reason. Size = the
  gap x (1 + 0.5 x (standing gap - 1)). The player who got the harsher deal: "A double standard" (-2 x size) and -15
  on his tie with you, -5 toward the favoured player; his social group and players at his standing -1 x size ("rules
  are for the backups here"); professional players "Standards slipping" x0.5 x size; every player -0.8 x size on his
  tie with you, fading over a season. 3+ cases this season and last are a pattern: x1.5, remembered 2 seasons, and a
  locker voice says it out loud. Repeat offenders treated harder than first-timers and the code's own ladder don't count.
- **Benchings are served** from his team's next regular-season game: whole games through the game-day depth chart
  (he's dressed but off the chart; his backup starts; the chart's usual fallback). **Quarter benchings are recorded
  and felt, but not yet served on the field** (the sim hook, #107 point 6, isn't built). A benching left at the
  season's end is dropped at the new league year. Benchings are public (the news feed); fines stay internal.
- **Not an incident** (Rob 2026-12-12): a team discipline case (every infraction here, the camp conditioning test,
  walking out, a practice fight, a post against the team) doesn't count as an incident. Only league incidents (rule
  above: arrests and failed tests) count against the owner's Culture (-3 each), the media ("A player incident" -4),
  the owner's Culture conditions and the clean-record goals. Before this, every team case counted too.
- **Fog and history:** your players' cases are exact; his history follows him ("Fined 4 times; benched 1 game in 3
  seasons"), and another team sees only his benchings.
- **Not built:** quarter benchings on the field (sim hook); the media panel's question about a benching (#55) and a
  high-ego player's public complaint (#56); the head coach's discipline record on his review; a pattern tipping The Room
  to Tense beyond what the buy-in cost does by itself.
- **Soak checks** (#20 register; the league soak's "discipline" rows): infractions a team a season 2-8 (the
  proposal's "a handful", placeholder); of them by low-professionalism players (8 or less) 50 %+; starter benchings
  0-3 a team a season; buy-in over a season level or higher for code-followers, lower for double-standard patterns.
  Measured at batch end.
## 69. Camp theme on game day (#127, built 2026-12-11)

Management's camp theme (`docs/design/progression.md` 8c) changes what the sim plays with in **regular-season weeks
1-4 only** (game days of weeks 1 to 4, the week-4 game included; nothing in preseason, nothing from week 5). The sim
itself is unchanged: the bridge (`mgmt/include/footballmgmt/sim_team.h`, `Reader::r`) adds the team's theme delta to
every rating it reads for that player, kept 0-99, the way scheme discipline already carries buy-in and scheme learning.
"O" lifts offensive players (QB RB FB WR TE OL), "D" defensive ones (DL Edge LB CB S), "all" everyone.

| Theme | Weeks 1-4 on the field |
|---|---|
| Ground and pound | O +5 vision, run block power, run block technique, run block footwork; D +5 block shedding, anchor |
| Red zone | O +5 leg drive, catch in traffic; D +5 tackling, pass breakups |
| Drop back pass | O +5 progressions; D +3 man coverage, +3 zone coverage |
| Turnover battle | O +5 ball security, throw under pressure, short accuracy; D +5 interceptions, hit power |
| The You You Could Be (its cost) | all -5 reading the offense, -5 reading the defense |
| Business as usual | all +5 scheme discipline, reading the offense, reading the defense; penalties about 10 % less likely: the discipline sent becomes 100 - (100 - d) x 0.9^(1/1.3), so the sim's foul chance ((100 - d)^1.3, `foul_proneness`) falls by 10 % |
| Conditioning | the in-game injury risk sent x 0.85 (placeholder, #127) and injury proneness -3 where management reads it (games out, nagging) |

The other themes (Install, 1 on 1s, Marathon not a race) act in management only. Conditioning's stamina recovery +10 %
is not built: the sim no longer reads a recovery rating. Every number is the proposal's starting number (to be set by
the paired test, #116); measured at batch end.

## 70. Scheme eras (#123, built 2026-12-11)

Management names the league's long swings; nothing here changes how the schemes move (#18's trends, rule 49, move them).
Data: `data/league/eras.json`; code: `mgmt/include/footballmgmt/eras.h`. Every number is the proposal's placeholder;
those it doesn't give are marked "placeholder (#123)" in the data.

**What makes an era** (checked after the awards each season, over every finished season of the save):
- a scheme family above 35 % of the clubs (offence or defence) for 4 straight seasons or more; or
- the league's style clearly moved for 4+ seasons: a style number at least its shift away from its mean over the 8
  seasons before the run (at least 4 of them needed), the same way, every season. Shifts: pass rate 3 points, points a
  team-game 2, play-action share 3 points, man rate 4 points. Pass rate and play-action come from the sim's team counts
  when it played the season, else from the clubs' scheme tendencies (schemes.json); man rate from the defensive
  families' coverages (the sim doesn't count man and zone); points from the season's results.
- It starts at the run's first season. It ends when the shift fades: after 2 straight seasons without it (one off
  season doesn't end it), at its last season with it. Two eras can run at once (an offence and a defence family).
- A style shift that starts inside a family era is that era's, not its own.
- Seasons with no era running are transition years.

**Names** (the media, from templates): offence "the {family} years" (the Air Raid years), defence "the {family} decade"
(the two-high decade), style "the passing boom" / "the ground-game revival", "the shootout years" / "the defensive
grind", "the play-action years" / "the straight drop-back years", "the man-coverage years" / "the zone years". Shown with
its span: "The Air Raid years (2031-2039)", running "(2031- )".

**News**: on the league timeline (kind `era`, #118's Results and awards group) the season an era is detected
("Analysts have a name for it: the Air Raid years (since 2031).") and the season it is seen to end ("Analysts call it:
the Air Raid years are over. It ran 2031-2039.").

**The almanac's Eras page** (`era_view`, the export's `schemeEras`): season by season the family shares, the style
numbers, the champion, the eras running (or transition) and your club's families; per era its champions, its defining
teams (best win share among the clubs in it at least half its seasons, top 3), their head coaches and (a family era) the
side's coordinators, the rule changes in force inside it (rule 49), its stars (All-Pro 2, Pro Bowl 1 on the era's clubs
while they ran it, top 5, with their era index) and your line ("You ran wide zone against the Air Raid years").

**Era index** (100 = his era's league average, 120 = 20 % better): his number a game over the mean of the qualifying
player-seasons of his season's era (a transition year: that season alone). A season qualifies at 6+ games and a floor a
game: passing yards and TDs 14 attempts, rushing yards and TDs 6 carries, receiving yards and receptions 3 targets, sacks
5 rush snaps (25+ looks), interceptions 15 coverage snaps. Career: the qualifying seasons' indexes weighted by games. On
the person page's Stats tab (`eraIndex`). The sim's box scores only: the placeholder engine keeps no player stats.

**The set history's eras**: FLA 1946-2026 ships seven named eras and its scheme mix by decade (placeholders until the
set history itself is made, 01 #23). The league starts in today's mix, in transition (`current`: a family era's key
instead carries that era on into the save until its shift fades).

**Not built**: records pages and the Hall of Fame (they read the index when built); coaching trees for coaches (#16's
trees are executives'); era rates for the sim (#141's motion and blitz by era, #147's caller table by era) are the sim's
calibration card. Measured at batch end.

## 71. Season in review (#124, built 2026-12-11)

Nothing is simulated: a tabbed page read from what the season recorded. Data: `data/league/season_review.json`; code:
`mgmt/include/footballmgmt/season_review.h`. The proposal gives three numbers (3 upsets, 3 breakouts, 3 disappointments,
"at least one per side of the ball"); every other number is marked "placeholder (#124)" in the data.

**When and where**: built the day after the awards (year.json `season_review`, 28 days before the new league year) and
kept for the almanac's season page (`World::seasonReviews`, every season). A headline goes in the news (kind
`season_review`, "The 2031 season in review: Boston Harbor on top", #118's Results and awards group) and on the league
timeline; the session stops the next morning (stop "Season in review") with an FYI to-do. The proto's League > Season
review shows it (season picker = the almanac's seasons), the export's `seasonReviews`, the front's `FrontView::review`.

**The tabs**, in order, a section with nothing in it left out, a tab with no sections left out:
1. **Your team** (first; a team picker reads any club's season the same way): your record, division finish and points;
   against expectation; the playoffs (seed and how it ended); your stand-outs (top 3 WAR on the club, its all-league
   picks); breakouts and disappointments (yours of the league's); your best and worst moves (2 each, #72 season grades);
   your rookies (3); records and milestones set by your players; the questions for next season: expiring stars (deals
   ending this season with an honour or WAR above 0, top 3), the cap (room under next season's cap as it stands), the
   draft spot (your place in each round of next year's draft, and who holds your first-round pick if it's gone).
2. **The season**: the champion's story (the record; the turning point = its longest run of straight wins, 3+, with the
   record before it; the playoff run; the final); stand-out teams (the 3 biggest win totals above expectation, the
   champion, the best offence and defence by EPA a play, by points a game without the sim's games); the highest-scoring
   game (regular season and playoffs); the biggest upsets (the 3 lowest closing-line win chances that won, under 40 %;
   #126's closing line, betting lines on only).
3. **Players**: stand-out players (top 6 by WAR, at least 1 a side of the ball, then every all-league pick; without WAR
   the all-league picks alone); breakouts and disappointments (the 3 biggest WAR rises and falls on last season, at least
   0.5; a disappointment had 1.0+ WAR last season); the rookie class (top 5 by #76's measured value this season, with the
   media's draft-night grade and the running hindsight grade).
4. **Coaches and front offices**: stand-out coaches (2 head coaches by wins above expectation; 2 coordinators a side by
   their unit's rise in rank on last season, 3+ places, by EPA a play or points a game); the best hire at each major
   position (head coach, offensive and defensive coordinator, GM: a first-season hire whose season beat expectation by
   the most, a coordinator by his unit's rise); #16's Executive of the Year; best and worst moves (3 each, #72 season
   grades: a steal produced more than it cost, a miss less).
5. **Records and milestones**: league records (single-season player records in ten box-score stats and career records,
   from the sim's counts once 3 seasons are recorded, "counted since" the first; club seasons from the results: most
   points, fewest allowed, most wins, once 3 seasons are in the books); club records (a club's single-season best by one
   of its players); milestones (career marks crossed this season: passing yards every 10,000, passing TDs every 100,
   rushing and receiving yards 5,000 / 10,000 / 15,000, catches 500 / 1,000, sacks 50 / 100 / 150, interceptions 25 /
   50, games 100-250, a head coach's wins every 50).
6. **Farewells**: retirements of note (10+ seasons or any Pro Bowl or all-league honour; head coaches with 5+ seasons in
   the job; 8 at most), read again whenever the page opens, so the league year's retirements join it; the Hall of Fame
   class elected in that season's vote (#119).
7. **Trends**: scheme shares and eras (#123: the era the season belongs to, eras that ended, the top four families a
   side); stand-out schemes (#18's measure: the 2 best families a side by win share, 2+ clubs; families that gained or
   lost 2+ clubs on last season); the style numbers (pass rate, points a team-game, play-action share, man rate, beside
   last season); next year's rules (the State of the League report's changes coming and this season's measured; the new
   ballot is published at the combine).
8. **Predictions**: left out (below).

**Expectation** (a team's preseason expectation in wins): #126's preseason win total with betting lines on; otherwise last
season's win share times this season's games (the power rankings' own preseason read); none in the league's first
season with lines off.

**Blurbs**: facts only, from the card's own numbers ("5.2 WAR; 4,300 passing yards, 33 TD, 9 INT", "12-5 against 7.5
expected wins (the book's preseason win total): +4.5"). Never a true rating: WAR and EPA (#14), results, honours, #72 and
#76's recorded grades, closing lines, scheme seasons, eras, careers and the Hall of Fame's vote.

**Not built** (each listed on the page): #55's national voices' bylines on the blurbs and every team's beat writer's
verdict (the reporters as people don't exist yet); the game of the year (every game's win-probability swing isn't
stored); the biggest upsets with betting lines off (no stored pre-game win chance); the media's preseason picks, graded
(the Predictions tab: #55's experts' picks are empty); breakouts and coaches against a preseason player or unit
expectation (none recorded: last season stands in). Measured at batch end.

## 72. Following people and teams (#101, Rob 2026-12-01)

The bell sits on every person page (players, coaches, scouts, executives, business staff) and every team page. Follow
is yours only: nothing in the league reads it. Settings: `data/story/follow.json`.

- **Alerts** arrive as FYI items on your to-do list (kind `follow`), linked to his page (or the club's), after each
  day; a follow counts from the day you follow.
- **Only public news.** An alert reads only public records: the transaction kinds the league reports (follow.json
  `person` and `team`), the news feed, rumours (with #63's likelihood word), the media's read of a club's direction
  (#80; the real direction stays private) and the head-of-football interview lists (a search's interviews are filed
  with the league). Private records never alert: a coach's raise request, a promise, a private interview, an expiring
  decision, a mentor flag.
- **A followed person:** released or waived, out of contract, claimed, traded, signed, re-signed or extended, tagged,
  hurt or back from the list, retires, a public trade request or holdout; staff: available (fired, let go, his deal
  ended), a new job or promotion (hired, agreed to join, a player turned coach), interviewed for a head-of-football
  job, interim, extended, retires; discipline, honours, agent moves (#65); a rumour naming him (the trade block:
  "shopped"; a cut rumour; free-agent interest; his agent's talk; talks stalled); a news item naming him.
- **A followed team:** its trades (draft-day trades included); signings of a player with a public profile of 4+ (#10's
  feed line) and big re-signings (5.5+, #10's headline line); cuts of a starter (profile 4+, #10's starter line); staff
  firings and hires; a new head coach or GM (a hire into those roles); its direction changing in the media's read; the
  news items about the club. One alert per transaction, even with both clubs (or the player and his club) followed.
- **"Remind me about him in X days"** (7, 14, 30, 60 offered; the prototype's button is 14): follows him and raises a
  reminder on the day.
- **The shortlist setting:** "tell me about everyone on my shortlists": everyone on your shortlists alerts as if
  followed, from the day it goes on. Coach shortlists aren't built yet (09: they stay with Staff -> Hiring); when they
  are, their staff ids alert the same way.
- **Where it shows:** `GameSession::follow / unfollow / follow_remind / follow_shortlists` (journalled), `follows`,
  `follow_alerts`; the front's `follow`, `unfollow`, `follow_shortlists`, `FrontView::following`; the prototype's bell on
  player pages and the staff chart, and League > Following (who you follow, a team picker, the shortlist setting, the
  latest alerts).
- **Soak** (register, #101-#106): no alert fires for something that wasn't public. Measured at batch end.
- Tests: `mgmt/tests/test_follow101.cpp`.

## 73. Comparing staff (#102, Rob 2026-12-01)

Compare takes **two people of the same kind**: coach with coach (staff.json `duties.coachRoles`: head coach,
coordinators, position, QC and strength coaches), scout with scout (director of player personnel, college and pro
scouts), executive with executive (GM, assistant GM, director of analytics, director of team operations), medical with
medical, business with business (`data/staff/compare.json`). Different kinds can't be compared. Two at a time, from any
staff table (the prototype's staff chart: any club's staff, tick two).

- **Rows are what their pages already show, fogged the same way** (the #71 page as your club sees it): role, club, age,
  reputation word, the fit for his job (a number for your own staff, the quality word for others), personality word
  ("Not known" without a tie), your tie; the ratings his role reads (primary and secondary of either man's role: numbers
  for your own, words for others); traits, coaching style (his tendencies' words) and, for coaches, the two scheme
  families he knows best; his latest three jobs (with their notes: unit ranks, "fired"); executives' seats (record,
  playoff trips, titles) and #72's deal record; scouts' track record (#111's hit rate and percentile for your own, the
  market's line for others); the contract's end, the salary (your own only) and the asking price (his market value for
  his job).
- **The better side** of each row is picked out where one is better: ratings and fit by their shown word (a number is
  put on the word scale, so nothing finer than the words shows), reputation, seat record, big-deal rate, track record;
  a lower asking price is the better side.
- Where it shows: `compare_staff` (follow.h), `GameSession::compare`, the front's `compare` (`FrontView::compare`), the
  prototype's staff chart.
- Tests: `mgmt/tests/test_follow101.cpp`.

## 74. Transaction history and trade history between clubs (#86, Rob 2026-12-01)

No new list: the existing Transaction log, with filters; a team page's Transactions tab is the log opened on the club.
Settings: `data/league/transactions.json`.

- **Types** (the type filter): trades (deals, draft-day trades), signings, re-signings and extensions (restructures
  too), tags (and tenders, the fifth-year option), releases (and cleared waivers), waiver claims, practice-squad moves,
  IR (and its returns), draft picks, staff hires and firings. A kind in a type is public: every club's log shows it. A
  kind in no type (a promise, a raise request, an expiring decision, depth and plan changes ...) is the club's own
  business: only your own club's log shows it, under "Other".
- **Other filters:** the other club (trades, waiver claims, players signed from or lost to a club), the GM (the head of
  football in the club's seat that day, from the seat records), the season, picks only.
- **One row a deal:** its players' and picks' own lines fold into it. Each side: what it gave, its GM that day, #72's
  three signing grades (staff, media, fans) and the hindsight whole-deal grade (running until the deal is over: #72
  follows traded players for three seasons). The winner is picked out when the two sides' grades are more than 1 step
  apart (A+ = 0 .. F = 10); within 1 step it's even.
  **Picks count** (fix 2026-12-12): a traded pick counts in the hindsight grade as the player it is used on (his
  seasons, at the club that drafted him); a pick not yet used counts nothing. Before, picks were left out, so a trade
  with picks in it read as one side all gain and the other all loss (the soak's 80 % lopsided).- **Two clubs:** "6 trades: Harbor ahead in 3, Ridgeport in 2, 1 even. 4 trades with Dale Ruiz: he's won 3" (the record
  against the other club's current head of football), and on the trade screen one line under their name: "3 trades
  with this GM, you won 1, he won 2".
- **It feeds the GMs' ties (#5 / #63), by odds,** once a trade is settled (both sides' grades final), judged once at
  season end after #72's grades:
  - **Clearly lopsided** (6+ steps apart, about two letter grades): with a 50 % chance the losing GM drops a step with
    the winner's (-25 on the tie, fading over 3 seasons) and asks a little more in their next talks: +0.05 on his
    acceptance margin against that club while the same two men sit in the seats, fading to nothing over 3 seasons
    ("not again"). The winner gets nothing extra.
  - **Even and good for both** (within 1 step, both B- or better): both ties up +3, fading over 3 seasons.
  - AI GMs read their history with each other the same way, so a GM who keeps getting fleeced by one rival trades with
    him less. **Your own feelings are yours:** you are never the losing side of a tie or an ask, and nothing stops you
    trading with anyone.
  - Every number above except the 3 seasons is a **placeholder (#86)**.
- Where it shows: `transaction_rows`, `trades_between`, `trade_summary`, `trade_screen_line` (tx_history.h);
  `GameSession::transactions / trades_summary / trade_history_line`; the front's `transactions` (`FrontView::transactions`,
  `tradeSummary`); the prototype's Transactions > Transaction log (club, type, other club, season, picks only; the
  summary and the trade screen's line).
- **Soak** (register): lopsided trades a minority (under 20 % of settled trades, placeholder); ties dropped by trades a
  small share of all tie changes; no pair of AI GMs stops trading for one deal (`World::tradeHistory` counts settled,
  lopsided, drops and nudges). Measured at batch end.
- Tests: `mgmt/tests/test_tx_history86.cpp`.

## 75. News filters and search (#118, Rob 2026-12-01)

Your view of League -> News; nothing in the league reads it. Settings: `data/story/news_groups.json`.

- **Ten groups**, each with its kinds inside (tick a group; a kind may be ticked on its own):
  - Trades: trades, trade requests, trade rumours (shopping).
  - Signings and contracts: signings, extensions, holdouts and hold-ins, #72's deal grades and deals that turned,
    agency moves (#65: `agent_switch`, `agency_move`), free-agent interest, holdout, stalled-talks and agents' rumours.
  - Cuts and waivers: releases, waivers, claims, cut rumours.
  - Injuries.
  - Draft: risers and fallers, draft grades, the redraft.
  - Staff: hot-seat and job-interest rumours (staff hires and firings aren't feed news yet; they're in the Transaction
    log's staff type).
  - Discipline: league rulings (#83), team benchings (#107 `discipline_bench`), joint-practice brawls.
  - Business and facilities: owner budgets (#103), stadiums and relocations (#104), facilities, ribbon-cuttings and
    groundbreakings (#106), rebrands and identities.
  - Voices: player posts (#56), fans (#121), community work (#122), analysts' hot takes, cryptic-post rumours.
  - Results and awards: stories, champions, retirements, the Hall of Fame and your send-off, analytics notes, the book's
    odds (#126), the schedule release (#132), the spring league, the daily round-ups.
  Rumours sit with their topic and carry #63's likelihood word. A kind not listed yet is placed by its name's start
  (`hof_` results, `staff_` staff, `draft` draft, `trade` trades ...), else in Results and awards: the list grows and
  nothing is lost.
- **Filters:** groups, one team (my team), my division, my shortlists, and **Following** (#101: only news about people
  and teams you follow). **Remembered** between visits (journalled, so a save keeps them), with **Reset** (show
  everything; the muting stays).
- **"Keep out of my headlines":** muted groups still fill the feed, but take no slot on the Home card, the Monday recap
  or tickers. Your own team's news is never muted.
- **Search:** one box over people (players, staff, the retired, seeded Hall of Fame members), teams, news (and rumours),
  the Transaction log (public rows, your own club's too) and History (a season by its year or its champion). Results
  grouped (people, teams, news, transactions, seasons), 12 a group, each linked. Public information only.
- Where it shows: `news_feed`, `headline_news`, `news_search` (news_filters.h); `GameSession::news / headlines /
  set_news_filters / reset_news / mute_headlines / search`; the front's `news_filter`, `news_reset`, `news_mute`,
  `search` (`FrontView::news`, `headlines`, `newsGroups`, `searchResults`); the prototype's League > News (search box,
  groups, Following, Reset, the muting) and the recap's headlines.
- Tests: `mgmt/tests/test_news_filters118.cpp`.
