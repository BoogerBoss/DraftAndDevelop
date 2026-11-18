# 12 — Deep pass, area 3: the QB read model per concept (implementation-ready)

Written 2026-11-17 for the play sim. Builds on `03-pass-game.md` (main), `06-coverage-pressure.md` (shells,
disguise, rotation) and `09-counters.md` (pass vs coverage), against `docs/rulebook.md` §§ 1, 3–6, 10, 11,
13, 14, 15 and the code in `sim/src/passplay.cpp` (`qb_ai`, `window_of`, `route_ready`, `receiver_ai`,
`route_shape`, `playbook`) and `sim/src/coverage.cpp` (`setup_coverage`, disguise, lean). Tuning numbers
quoted from `docs/tuning-eleven.txt`, `docs/tuning-passing.txt` and `docs/tuning-game.txt`.

Conventions are the rulebook's: **x** = yards downfield from the line (negative = backfield), **y** = yards
across, **+ = the offence's left**; route waypoints are **(downfield, outward)** in yards from the receiver's
spot, outward = toward his own sideline; times in seconds from the snap (60 ticks = 1 s); ratings 0–100 and
**r** = rating / 100. Receivers: **A** left #1 (index 0), **B** left #2 (1), **X** right #2 (2), **Y** right #1
(3), **RB** (4). Defenders D0–D6 as in rulebook §1. "Est." marks a number with no public source.

---

## 0. Summary

**What is wrong today.** The AI QB (`qb_ai`) reads *receivers*, not *defenders*. After a concept-specific
`read_at` (0.9–1.6 s) he walks a fixed progression and throws to the current read when that receiver is
out of his break and his **separation window** (nearest defender in 0.3 s, minus 1.8 m per second of flight)
clears a **bar that falls** from 2.8 m at 0.9 m/s. His opening side is the second read if it already looks
more open, else **random 25 %**. He never looks at the shell, so disguise costs the defence (worse spots)
but never fools him. Results that follow from this:
- 7-on-7: **Dagger 86 % / 4.2 air yd per catch, Mesh 89 % / 2.5** — the short guy is always "most open" at
  the moment the bar is lowest. Four verticals vs Cover 3 is 6.0 YPA (should be a top cell) while vs Tampa 2
  it is 38.6.
- 11-on-11: **time to throw 2.20 s** (NFL 2.81), Mesh 1.58 s, Slant-flat 1.63 s; no scrambles (the AI QB never
  leaves the pocket); drop always to 7 yd.

**What this file specifies.**
1. A **pre-snap model**: classify the **shown shell** (Closed / Open / Zero) from defender spots, read
   leverage and box count, detect disguise with a rating-scaled chance, choose the **concept side** by a
   scored rule, set **alerts** (hot, zero check, press alert). Post-snap he **re-identifies** the played shell
   when the rotating safety moves, after a recognition lag; a wrong pre-snap read costs a restart.
2. A **route library** (22 routes) with stems, break depths and angles, break times, and **conversion rules**
   vs man / zone / one-high / two-high / press, hanging off one **man-zone classifier**.
3. **Drop types** (quick / rhythm / deep / play-action / boot / screen) with gun and under-centre depths and
   set times, tied to route depth; hitch rules.
4. **Read types as decision rules** (high-low, low-high, horizontal out-in / in-out, triangle, isolation,
   vertical-on-safety, timed progression, checkdown) with **key defenders identified by geometry** (not by
   their hidden job) and numeric triggers, written **per concept** for the sim's six concepts and the
   17-concept core set.
5. The **separation window kept as a veto** (it decides *whether now*, the key decides *who*), with the
   checkdown **gated** behind the read steps — the direct fix for Dagger and Mesh.
6. **Pocket rules**: slide (have), step up, escape, scramble (target 5.5 % of dropbacks), throwaway,
   sack-avoid.
7. A weaker, rating-scaled **sticks** rule plus "route to the sticks" depth adjustment on 3rd down.
8. **Split QB ratings** mapped to the design draft's names (pre-snap, play recognition, progressions,
   anticipation, short / medium / deep accuracy, pocket presence, throw on the run, under pressure, release),
   with `decisions` as the stand-in until the split lands.
9. **Targets**, a per-concept × coverage outcome matrix, a **build order** that starts with "key-defender read
   for the six existing concepts + pre-snap shell read", and failure modes.

---

## 1. Interfaces

### 1.1 What this part needs from the others

| From | What | Used for | Fallback today |
|---|---|---|---|
| Area 1 (formations) | Formation spots, receiver numbering (#1/#2/#3 per side, outside-in), strength call, which receivers are eligible / in the backfield, alignment rules for the secondary | concept side (`S`), route spots, key geometry | 2x2: A/Y #1, B/X #2, RB #3 to his side (rulebook §1) |
| Area 1 | Under centre vs gun vs pistol per play | drop table (§4) | gun only (QB at (−5, 0)) |
| Area 2 (fronts) | Box count definition and front name; which back-seven defenders are mugged / walked up | pre-snap threat count (§2.5) | §2.5 geometric box |
| Area 4 (protection) | Protection name and size (5 / 6 / 7 / max), slide direction, RB job (block / check-release / chip / route), which rusher is "QB's" (unaccounted) | hot designation (§2.6), RB in progression or not | today: 4 OL 1-on-1 + centre help + RB checks 0.3–0.9 s (§10) |
| Area 4 | Play-action fake: fake duration, QB back-turned time, bite per defender | PA drop (§4), deep crosser concept (§6.17) | none |
| Area 4 | Pressure / sim-pressure call names, dropping linemen | threat count lies (§2.5), hot | blitz only |
| Coverage (as built) | Defender pre-snap spots, rotation at the snap, `disguised_`, `lean_` | shell read, re-ID | `setup_coverage` |

### 1.2 What this part gives to the others

| To | What |
|---|---|
| All | **Shell names**: `Closed` (one-high, MOFC), `Open` (two-high, MOFO), `Zero` (no deep player). **Coverage family** of each call (table §2.1). |
| All | **Route names, depths and conversions** (§3), **drop names and set times** (§4), **read-type names** (§5). |
| Area 4 | Concept's **minimum protection** and **ball-out window**, hot receiver and sight route per concept; "zero check" request (RB stays in). |
| Area 4 | QB's **back-turned interval** on PA drops (defenders read his eyes / the ball) and set point. |
| Defence (eyes, rulebook §11) | **Eye target** each tick: the current step's key area (high-low: the high route first), look-off on the drop. |
| Play caller (area of 08 / 09) | Per-concept `preferVs` / `avoidVs` by shell; per-down concept lists; check-with-me pairs (§2.7). |
| Tuning | Logged per snap: shown shell, QB's pre-snap shell, re-ID time, side chosen, step that fired, trigger branch, vetoes, checkdown used, scramble / throwaway cause. |

---

## 2. Pre-snap model

### 2.1 Shell names and the ten calls

| Call (`Coverage`) | Shown shell (no disguise) | Played shell | Family | Read-relevant note |
|---|---|---|---|---|
| Cover1 | Closed | Closed | man | robber D6 at (8, −2): low-hole defender over the middle |
| Cover2 | Open | Open | zone | hard-flat corners at 4 yd: squat corners |
| Cover3 | Closed | Closed | zone | spot-drop; D6 rotated at (9, −6) |
| Cover3Match | Closed | Closed | match | curl-flats carry #2 vertical to 15 |
| Tampa2 | Open | Open (middle carried) | zone | Mike runs the middle seam to 20 |
| Cover4 | Open | Open | match | safeties read #2 at (11, ±7) |
| Palms | Open | Open | match | corner reads #2 out |
| Man2 | Open | Open | man | trail technique underneath |
| Cover0 | Zero | Zero | man | both safeties blitz |
| FireZone | Closed | Closed | zone (3 under) | Mike blitzes |
| any single-high call, disguised | **Open** at (13, ±9) | Closed after rotation | — | `PassSetup::disguise` 30 % today |

Area 06 §10.1 proposes closed-to-open disguise (show one-high, play two-high, about 12 % of two-high calls).
The model below handles both directions without change, because the QB reads the **shown** spots.

### 2.2 Classifying the shown shell (geometry, from spots the QB sees at the snap)

Let *deep* defenders = back-seven defenders with **x ≥ 10.5 yd** at the snap (QB sees true spots pre-snap:
there is no lag before the snap, defenders are static).

| Rule (in order) | Shell |
|---|---|
| No deep defender | `Zero` |
| Two deep defenders, one with y ≥ +4 and one with y ≤ −4 | `Open` |
| Exactly one deep defender, or two on the same side of the middle, or one within 4 yd of the middle | `Closed` |

Check against the sim's spots: Cover 2 (14, ±10) → Open; Quarters / Palms (11, ±7) → Open; 2-Man (13, ±9) →
Open; disguised (13, ±9) → Open; Cover 1 (13, 0) + (8, −2) → Closed; Cover 3 (13, 2) + (9, −6) → Closed;
fire zone (13, 2) + (9, −4) → Closed; Cover 0 (4.5, 2) + (5, −6) → Zero. All correct for an undisguised look.
(Threshold 10.5 is a sim choice: the NGS league-average pre-snap safety depth is 12.0 yd in 2025 and the
sim's rotated-down safety sits at 8–9.)

**Shell tells (secondary, for disguise detection §2.3):** a two-high safety deeper than 14 or narrower than 7
from the middle reads as a "true" half safety; one at 12–13 with the corners at 7–8 deep and outside shade
(Cover 3 corners) is the classic rotation look. The sim's disguise spots (13, ±9) with corners at 7.5 off is
exactly that tell.

### 2.3 Disguise detection (scaled by the QB's pre-snap rating)

The QB's **pre-snap shell** = shown shell, except when the shown shell is a disguise and he spots the tell:

```
p_detect = clamp( 0.05 + 0.40 * r_presnap * (1.3 - 0.6 * q_disguise) , 0.02, 0.50 )
q_disguise = defence's disguise quality, 0..1 (DC disguise dial r; until it exists use 0.5)
```

| QB pre-snap | p_detect vs average disguise (q 0.5) | Source |
|---|---|---|
| 40 | 0.21 | est. |
| 60 | 0.29 | est. |
| 80 | 0.37 | est. |
| 99 | 0.45 | est. |

A detected disguise sets the pre-snap shell to the played shell. There is **no misread of an undisguised
shell** (the spots are honest; misreads come from disguise only). League context: disguise on about 30 % of
snaps (06 §2.2); a QB who detects ~30 % of them is fooled on ~20 % of snaps (est.).

Early rotation (area 06 `rotation_timing` = cadence) makes the shell read the **played** shell automatically
(the spots have moved before the snap).

### 2.4 Leverage read (per receiver)

For each eligible receiver, his **over defender** = the nearest back-seven defender within 8 yd laterally and
shallower than 10 yd at the snap (none → "uncovered", a hot / alert flag). Record:

| Field | Definition | Values |
|---|---|---|
| depth | over defender's x − receiver's x | press ≤ 2 yd · off 2–6 · soft > 6 |
| shade | (defender y − receiver y) × outward sign | outside ≥ +0.5 yd · head-up within ±0.5 · inside ≤ −0.5 |
| cushion | depth in metres | used by hitch / quick-out triggers |

Used for: quick-game side choice (§2.6), press alert (hitch / quick out → fade or back shoulder), option-route
expectation (QB and receiver both pre-set the likely break), Y-option and switch triggers.

### 2.5 Box count and rush threat count

| Count | Definition (sim coordinates) | Use |
|---|---|---|
| Box | defenders with x ≤ 7 yd and \|y\| ≤ 5 yd (including DL) | run check (area 2 owns) |
| **Rush threats** | DL + back-seven defenders with x ≤ 5.5 yd and \|y\| ≤ 7 yd who are not the over defender of a receiver outside them | hot designation |
| Protected | area 4: OL count + RB if his job is block / check-release + TE if blocking | |

Sim check: Cover 0 shows 4 DL + Mike (5, 0) + D5 (4.5, 2) + D6 (5, −6) = **7 threats** vs 6 protected → hot.
Cover 1, Cover 3, quarters show 5 threats (DL + Mike) → no alert. Fire zone shows 5 (the Mike is the fifth and
is accounted for by the centre) → no alert, which is correct: the fire zone is a *disguised* pressure.

### 2.6 Choosing the side / concept half

Every concept has a **side `S`** (+1 left, −1 right) for its primary read; symmetric 2x2 concepts (slant-flat,
smash, curl-flat, four verticals, stick, snag, spacing) can run their primary read either way; asymmetric
ones (dagger, mesh, flood, mills, levels, drive, Y-option, switch, deep crosser) have a **designed side** and a
**mirror flag** (the play caller or the QB can flip it pre-snap, the way "check-with-me" / "flip" works).

**Side score** (for each candidate side, higher is better):

```
score(S) = 1.0 * (routes in the concept half on S - underneath defenders on S)
         + 0.8 * shade_away(S)                       // post safety shaded to the other side >= 2 yd (Closed)
         + 0.6 * pref(concept, preSnapShell, S)      // per-concept table below (+1 / 0 / -1)
         + 0.5 * leverage_fit(concept, S)            // §2.4: the key route's over defender has the leverage the route beats
         + 0.4 * rotation_side(S)                    // Closed: side the down safety is NOT on (+1)
         + noise,   noise ~ N(0, 0.2 + 0.6 * (1 - r_presnap))
underneath defenders on S = back-seven defenders with x < 10 yd and y*S > 4 yd
```

Pick the higher score. Ties → the field side (wide side), then the lean-free left. Weights are estimates; the
point is that the choice is **driven by the look** and **noisy for a poor pre-snap QB** (σ 0.8 at 0, 0.32 at
80), so the defence cannot predict it perfectly and disguise moves it.

`leverage_fit` examples: slant vs outside shade or off ≥ 5 yd = +1, slant vs press with inside shade = −1;
hitch vs soft (> 6 yd) = +1, vs press = −1; corner route vs inside shade = +1; flat vs a defender inside the
flat route's start = +1.

### 2.7 Alerts and checks (pre-snap)

Each fires at most once per snap; rolls use `r_presnap`.

| Alert | Trigger | Action | Chance he makes it |
|---|---|---|---|
| **Hot** | rush threats > protected | designate the hot receiver = #2 on the side of the most threats outside the protection; he runs his **sight route** (§3.3) if his over defender blitzes | always declared; the hot *throw* uses §8.2 |
| **Zero check** | shell `Zero` **and** rush threats ≥ 6 | if the concept's ball-out window ends after 2.2 s: switch to the play's check concept (default Slant-flat both sides) **and** keep the RB in to block | 0.30 + 0.60 × r_presnap |
| **Press alert** | a #1 in press (≤ 2 yd), no deep defender within 6 yd laterally of his go path (Zero, or Closed with post safety shaded away ≥ 5 yd) | his route becomes **fade** (back-shoulder allowed); the QB looks there first for 0.3 s after the set ("peek") | 0.20 + 0.50 × r_presnap |
| **Check-with-me** | the play is called with two concepts (one for Closed, one for Open) | play the concept that matches the pre-snap shell | always |
| **Flip** | asymmetric concept, `score(mirror) − score(designed) > 1.0` | mirror the concept | 0.5 × r_presnap |
| Run check | box ≤ 5 vs Open shell (area 2 / 08 own the run side) | interface only: offer to the run model | — |

### 2.8 Post-snap re-identification (how disguise and rotation fool him)

At the snap the QB starts with his **pre-snap shell**. He re-identifies the **played shell** at

```
t_reid = t_move + lag_rec,   lag_rec = 0.15 + 0.35 * (1 - r_recognition)   [est.]
t_move = first tick a pre-snap deep defender is >= 3 yd from his pre-snap spot, or deeper/shallower by 3 yd
          (none moves -> the shell was honest; nothing to re-ID)
```

With the sim's rotation (safety from (13, ±9) toward (13, 2) or (9, −6)), `t_move` ≈ 0.4–0.5 s, so `t_reid`
≈ 0.6 s (elite) to 1.0 s (poor). If the re-ID'd shell differs from what he is reading against:
- **Before his read starts** (quick concepts often, rhythm concepts mostly): he re-scores the side (§2.6) with
  the played shell and starts there; cost **0.10 s** of set delay (est.).
- **After his read started**: he restarts the read on the correct-shell branch: the current step's timer
  resets and he pays **t_switch** (§5.9) once. Steps already passed stay passed.
- **Re-ID never happens** with probability 0.10 × (1 − r_recognition) (est.): he plays the whole snap on the
  wrong shell (the "fooled" outcome: e.g. four verticals "split" rule against a rotated Cover 3).

Expected effect to verify (06 §10.2): disguised snaps show **+0.10 to +0.20 s time to throw** and lower EPA;
quick throws to the rotation side are more open. If disguise shows no effect, the read is not using the shell.

---

## 3. Route definitions

### 3.1 Shape table

Waypoints in yards, **(downfield, outward)** from the receiver's spot (back: downfield from the line, as now).
Break time = when an average receiver (speed 75, route 75) reaches the break, est. from
`t_break ≈ 0.35 + depth / 8.5` s (accelerating start, about 8.5 yd/s average); the catch window opens 0.15–0.3 s
later for sharp breaks.

| Route | Waypoints | Stem / break | Break at (s, est.) | Catch depth | Sim today |
|---|---|---|---|---|---|
| **Go / fade** | (40, 0), held 2 yd inside the numbers (y ≥ 3 m from sideline) | vertical, outside release vs press | — (ready at 12 yd) | 15–40 | Go |
| **Seam** | (40, −1.5) on the hash side of his spot; **seam read** §3.4 | vertical | — | 15–25 | Seam |
| **Bender** (seam variant) | (12, −1) → read: (30, −8) vs Closed with post safety away; else (30, −1.5) | vertical, 15° bend | 1.7 | 15–25 | new |
| **Slant** | (2, 0) → (7, −5) → (11, −16) → (12, −30) | 2-yd stem (3 steps), 45° in | 0.55 | 5–8 | Slant (keep) |
| **Quick out** | (5, 0) → (5, 6) → (4.5, 25) | 5-yd stem, 90° out, flatten slightly back | 0.95 | 4–6 | new |
| **Out** | (10, 0) → (10, 8) → (10, 25) | 10-yd stem, 90° | 1.55 | 10 | Out (keep) |
| **Hitch** | (6, 0) → (5, 0) | 6-yd stem, stop, back 1 | 1.05 | 5 | Hitch (keep) |
| **Stick** (option) | (6, 0) → (6, 1) then §3.3 | 6-yd stem, turn out to face QB | 1.05 | 6 | new |
| **Spot / snag** | (5, −1) → (6, −3) settle | 5-yd stem, settle 2–3 inside | 0.95 | 5–6 | new |
| **Curl** | (12, 0) → (10, −1.5) | 12-yd stem, back 2 at 30° inside | 1.75 | 10–11 | Curl (keep) |
| **Comeback** | (15, 0) → (13, 3) | 15-yd stem, back 2 toward the sideline at 45° | 2.1 | 13 | new |
| **In** (levels short) | (5, 0) → (5, −20) | 5-yd stem, 90° in | 0.95 | 5 | new |
| **Dig** | (12, 0) → (12, −14) → (12, −30) | 12-yd stem, 90° in | 1.75 | 12 | Dig (keep) |
| **Deep dig** (dagger) | (15, 0) → (15, −14) → (15, −30) | 15-yd stem, 90° in | 2.1 | 15 | new (Dagger needs it) |
| **Post** | (12, 0) → (32, −12) | 12-yd stem, 30° in (toward the far goalpost) | 1.75 | 18–30 | Post (keep) |
| **Corner** | (12, 0) → (28, 10); **flatten / push** §3.4 | 12-yd stem, 45° out | 1.75 | 16–22 | Corner (keep) |
| **Sail** (deep out) | (12, 0) → (15, 6) → (16, 25) | 12-yd stem, 70° out, climbing to 15–16 | 1.75 | 15 | new |
| **Flat / arrow** | (1, 4) → (3, 12) → (4, 25) | release flat, 1-yd stem | 0.4 | 3–4 | Flat (keep) |
| **Drag** | (3, −1) → (6, −20) → (6, −35) | climbs to 6 crossing | 0.45 | 5–6 | Drag (keep) |
| **Shallow** | (2, −1) → (5, −20) → (5, −35) | a yard under the drag | 0.4 | 3–5 | Shallow (keep; set 2–3 yd for Drive / Shallow concepts: (2, −1) → (3, −20) → (3, −35)) |
| **Over** (deep crosser, PA) | (8, −1) → (14, −15) → (20, −35) | stem 8, climb across to 18–22 at the far numbers | 1.3 (start of cross) | 18–22 | new |
| **Wheel** (#2 or RB) | (1, 4) → (4, 10) → (40, 12) | flat stem, turn up the sideline at the numbers | 0.9 (turn up) | 15–30 | new |
| **Option** (Y-option) | (6, 0) then §3.3 option rules | 6-yd stem past the underneath defender | 1.05 | 6–7 | new |
| **Check-release** (RB) | block-check until his protection job clears (area 4), then (4, 0) over the ball, sit and face | sit 4 yd over the centre, 2 yd to his side | 0.9–1.3 | 3–4 | RB "Hitch" today |
| **Swing** (RB) | (−1, 4) → (0, 12) → (2, 25) | bow out behind the line | 0.5 | 0–2 | new |

All routes keep the existing limits (3 m inside the sideline, short of the end line). Route running, braking
and body avoidance stay as rulebook §13.

### 3.2 The man-zone classifier (one per receiver, and one for the QB)

**Receiver** (rulebook §2 "release read" style): at **t_c = 0.7 s** or 5 yd gained, look at the nearest defender
within 4 yd who was within 6 yd of him at the snap.
- **Man** if, over the last 0.3 s, that defender's velocity heading is within 35° of the receiver's and the gap
  has not grown by more than 1.5 m since the snap.
- **Zone** otherwise (he is dropping to a spot, or turned to the QB, or passed him off).
- **Misread chance** 0.25 − 0.20 × r_route_running (until a *finding space* rating exists; design draft 02).
- Re-check at **1.2 s** for match coverage (Cover 3 Match, Quarters, Palms look man after the pattern match:
  if the defender matched him only after the release, a second check at 1.2 s can flip zone → man).

**QB:** the same test on the **key defenders of his first step** at
`t_mz = 0.5 + 0.3 × (1 − r_recognition)` s; misread chance 0.20 − 0.15 × r_recognition. Concepts with man /
zone branches (Mesh, Y-option, Switch, Drive, Shallow) take the branch from this.

A **QB-receiver disagreement** (one says man, the other zone) on an option route: the QB throws where his own
read says the receiver will be; the ball goes to empty grass → `difficult catch not made` or an interception
chance (handled by the existing catch code: the receiver adjusts only within 2 + 1.5 × anticipation m).

### 3.3 Conversion rules per route

| Route | vs zone | vs off man | vs press man | One-high / two-high | 3rd down |
|---|---|---|---|---|---|
| Hitch | settle; shift up to 1.5 yd laterally away from the nearest underneath defender | come back 1 yd to the ball at the break | press alert → **fade** (§2.7) | — | stem = max(6, to_go + 1), at most 9 |
| Stick | sit in the window, face the QB, 1–2 yd outside his spot | defender **inside** → pivot **out** (6, +4); **outside** → pivot **in** (6, −4) | stick-nod (go) only if tagged | — | stem = max(6, to_go + 1), at most 9 |
| Option / spot | sit in the window between the two nearest underneath defenders (midpoint, ±1.5 yd) | inside leverage → out (6, +6, flatten); outside → in (6, −6, flatten); head-up and cushion > 3 m → sit; head-up press → in | as off man, after the release | — | stem = max(6, to_go + 1), at most 9 |
| Slant | **slant-sit**: if a hook defender is within 3 yd of the slant path ahead, settle in the window short of him at 6–7 | run through | fight across: (inside release) — if the press defender has inside shade, release outside first (+1 yd), then break | — | no change |
| Quick out / out | throttle (half speed) after the break if a flat defender is within 4 yd ahead under the route; turn up the sideline vs a squat corner | break flat away from leverage | stem 1 yd inside first ("speed cut" not needed vs press: just flatter) | — | stem = max(design, to_go + 1), out at most 12 |
| Curl | settle in the window: lateral shift up to 2 yd away from the nearest underneath defender | come back 2 yd at 45° | — | — | stem = max(12, to_go + 2), at most 15 |
| Dig / deep dig | **sit** in the hole behind the hook and in front of the safety (stop at the first point past the hook where no defender is within 4 yd) | **run through** (keep crossing) | — | Open: sit; Closed: run through behind the hook | stem = max(design, to_go + 1) |
| Drag / shallow | **throttle**: settle in the first window past the far hook defender (no defender within 4 yd), face the QB | **run through**, accelerate away (no throttle) | — | — | — |
| Seam | split the hook players; stay on the hash (§3.4) | stack the defender: outside release vs inside shade and vice versa | — | §3.4 seam read | — |
| Go / fade | stay 2 yd inside the numbers | stack on top | back-shoulder throw allowed when the defender trails on top (§6 throw types) | vs Cover 2 the hole shot at 18–22 between corner and safety is the target spot | — |
| Post | — | stem outside 1 yd, break in | — | Open: split the safeties (aim between them); Closed: skinny (15° bend) only when the post safety is ≥ 5 yd away | — |
| Corner | — | inside leverage → break at 45°; outside leverage → convert to a post (the "corner-post" is a tag, not default) | — | **flatten** vs Open: break 30°, catch at 15–18 under the half safety; **push** vs Closed: break 50° to 22+ to clear the curl-flat | — |
| Sail | flatten under the deep third / half (stay at 15–16) | — | — | — | — |
| Flat / swing / wheel | settle 1 yd short of the sideline / in the window | run through | — | wheel turns up only vs man or when the flat defender is inside of him at 0.9 s, else stays flat | — |
| Over | throttle in the void between the hook and the deep defender over him (18–22) | run through to the far numbers | — | — | — |

**Sight routes** (hot, §2.7): the hot receiver whose over defender **blitzes** (moving toward the line > 2 m/s
at 0.3 s plus his own anticipation lag) converts: #2 → slant (2, 0) → (5, −4) → settle at 5–6; #1 → slant.
Throw expected on the break (≈ 0.6 s).

### 3.4 Seam read and corner read (the one-high / two-high conversions)

**Seam read** (B and X on four verticals; B on Dagger). At 10 yd (≈ 1.5 s):
- **Closed** (post safety in the middle third): stay on the hash; if the post safety's y has moved ≥ 3 yd to
  the *other* seam, bend to the post (**bender**: (30, −8) relative to the spot).
- **Open**: "split" — aim at the middle of the gap between the two deep defenders; if a deep defender is
  within 3 yd **over the top** and an underneath defender is ≥ 3 yd under him (he is capped and the hook is
  deep), **sit at 13** facing the QB (the Air Raid "seam sit", est. rule).
- **Zero**: run through, stack the man (outside release vs inside shade).

**Corner read:** flatten vs Open, push vs Closed (table above); the receiver uses his **own** shell read = the
QB's pre-snap shell (they share the call; est.: receivers re-ID with the QB's lag + 0.1 s).

---

## 4. Drops and timing

### 4.1 Drop table

QB starts at (−5, 0) in the gun, (−1, 0) under centre. **Set** = back foot hits at the set depth; reads start
at set (rhythm rule: the throw to step 1 leaves as the route breaks).

| Drop | Gun | Under centre | Set depth (x) | Set time gun / UC (s, est.) | Ball-out window (s, est.) | Routes it times with |
|---|---|---|---|---|---|---|
| **Quick** | 1-step / catch-and-throw | 3-step | −6 | 0.45 / 0.85 | 1.4–2.0 | slant, quick out, hitch, stick, spot, flat, sight, fade (back shoulder) |
| **Rhythm** | 3-step | 5-step | −7.5 | 0.95 / 1.30 | 2.0–2.7 | curl, out, dig 12, corner, in, drag/shallow, option, levels |
| **Deep** | 5-step | 7-step | −9 | 1.35 / 1.70 | 2.5–3.2 | deep dig, sail, comeback, post, seams (four verts), mills |
| **Play-action** | gun mesh fake + set | fake + turn (area 4) | −7.5 (gun) / −8 (UC) | 1.40 / 1.70 (fake 0.6–0.8 inside) | 2.7–3.4 | over, post, dig, yankee |
| **Boot** | — | fake + boot | −8, ±8 to the boot side | 1.9 on the move | 2.5–3.1 | over, flat, clear |
| **Screen drift** | drift | drift | −9 to −10 | — | 1.4–2.2 | swing, screens |

Sources: PFF drop-depth bands (4–6 / 7–8 / 9+ yd = 3 / 5 / 7-step from under centre, 1 / 3 / 5 from the gun);
coaching guides: 1-step for routes within about 5 yd with the ball out before the receiver turns, 3-step for
5–7 yd, hitch for 8+. Times are estimates built from step counts and the 2.81 s league time to throw.

**Sim today:** drop to −7 always (2 yd from the gun spot, done by about 0.5 s) and `read_at` per concept (0.9 to
1.6 s). Map: `read_at` becomes **set time**, set by the concept's drop; drop depth becomes the set depth.

### 4.2 Hitch and reset

- **Hitch:** moving from one read step to the next on a rhythm or deep drop, the QB steps up 1 yd (x + 1),
  taking `t_switch` (§5.9). He can throw from the end of the hitch, not during it.
- **Reset:** a re-ID side switch (§2.8), an escape (§7.2) or a step-up (§7.1) resets the feet: +0.15 s before
  the next throw (est.), unless r_pocket_presence ≥ 80 (then +0.08).
- **Release:** the windup stays 15 ticks (0.25 s); with a split *release speed* rating: 12 + 6 × (1 − r) ticks.

### 4.3 Anticipation (throwing before the break)

A step's receiver becomes **throwable** at `t_break − lead`, where

```
lead = 0.30 * r_anticipation  s   (0 to 0.30 s)   [est.]
```

before he is out of his break (`route_ready` today). On an anticipation throw the window is judged at the
**arrival point and time** (where the route takes him after release + flight), not his separation now.
A low-anticipation QB waits for `route_ready` and then the window: that is the "late throw" (+0.3–0.5 s, 03
§2.3) and costs window closure at 1.8 m per s.

---

## 5. Read types as decision rules

### 5.1 Perception

The QB sees defenders **with a lag**: `lag_qb = 2 + 8 × (1 − r_progressions)` ticks (0.03–0.17 s), using the
existing `seen()` trail. All key positions and velocities below are as **seen**. `v_down` = downfield speed
(+ = deeper), `v_out` = speed toward the concept-side sideline.

### 5.2 Keys by geometry (the QB cannot see jobs)

A key is chosen **when its step starts** (it can change if the defence rotates). "Underneath" = x < 10 yd.
"Concept side" = y × S > 0.

| Key | Definition | Typical job in the sim |
|---|---|---|
| `FLAT` | underneath defender nearest to (4, S × 15) | hard-flat corner (C2), curl-flat (C3), apex (C4) |
| `CURL` | underneath defender nearest to (9, S × 13) | curl-flat, apex |
| `HOOK` | underneath defender nearest to (8, S × 5) | hook, nickel in C2 |
| `MIKE` | underneath defender nearest to (8, 0) | Mike / middle hole / robber |
| `CB1` | the defender over #1 on S at the snap | corner |
| `POST` | deepest defender within 8 yd of the middle (x ≥ 12) | post / free safety, Tampa Mike once deep |
| `SAFETY_S` | deepest defender on S (x ≥ 10) | half / quarters safety |
| `MAN(r)` | the defender whose classifier (§3.2) followed receiver r | man defender |

If no defender qualifies (empty area), the key is **vacated**: the step's "throw high / in" branch is taken
if the window veto passes.

### 5.3 High-low (one defender, two routes at different depths)

Key K between a **high** route H and a **low** route L on the same side.

```
s = (K.x - L.catch.x) / max(1, H.catch.x - L.catch.x)        // 0 at the low route's depth, 1 at the high
sink  = s >= 0.55  or  K.v_down > 1.5 m/s
squat = s <= 0.30  and K.v_down <= 0.5 m/s  and  dist(K, L.path) <= 4 yd
if sink  -> throw L (low)
if squat -> throw H (high)
else hold until the step's close time; then take the step's default (usually L), or the next step
```

Read **from the high route first with the eyes** (eyes on the high receiver's area until the trigger; that is
what pulls a post or curl defender, rulebook §11). High-low concepts: smash (on `FLAT` / `CB1`), curl-flat (on
`CURL`), flood (on `FLAT`), levels / drive / shallow (on `HOOK` or `MIKE`), mills (on `SAFETY_S`), yankee (on
`POST`), dagger step 2 (on `HOOK`).

### 5.4 Low-high

Same geometry, but the **low route is read first** (eyes low) and is thrown on the first non-sink look:
`throw L unless sink`; if sink → H (if its window passes at its timing) else next step. Used where the low
route is the primary (snag vs Closed, Y-cross style crossers vs zone). Low-high gets the ball out earlier
and shorter; high-low gets more air yards. This is a per-concept choice (`readType`).

### 5.5 Horizontal stretch (out-in / in-out)

Key K between an **outside** route O and an **inside** route I at about the same depth.

```
u = (K.y*S - I.catch.y*S) / max(1, (O.catch.y - I.catch.y)*S)   // 0 at the inside route, 1 at the outside
widen = u >= 0.55  or  K.v_out > 1.0 m/s
stay  = u <= 0.35  and K.v_out <= 0.3 m/s
out-in (read the outside first): if not widen -> throw O; if widen -> throw I
in-out (read the inside first):  if not stay  -> throw I; if stay  -> throw O
```

Out-in: slant-flat (`FLAT` over the flat: stay inside → flat, widen → slant), stick (flat → stick), curl-flat
alternate. In-out: spacing (`HOOK`), snag vs Closed (spot → flat on `CURL`).

### 5.6 Triangle

Two keys, two reads in a fixed order: **high-low on K1**, then **horizontal on K2** for the two low routes.
Snag vs Open: K1 = `CB1`/`FLAT` with corner (high) vs flat (low); if K1 sinks, K2 = `HOOK` with spot (in)
vs flat (out).

### 5.7 Isolation / matchup

Receiver R against `MAN(R)` (or his over defender pre-snap if the classifier hasn't run):
- Option routes: the receiver breaks per §3.3; the QB throws **on the break** if
  `|lateral offset of the defender toward the break side| ≥ 0.8 m` (he is on the far hip) or the window veto
  passes, whichever first.
- Fade vs press: throw at 1.0–1.3 s if the receiver has won the release (`jam_until` past and defender
  trailing ≥ 0.8 m) — back-shoulder if the defender is on top (aim 1.5 m back toward the line from the lead
  point, `ThrowType::Touch`).
- Slant vs man: throw on the break if the defender is outside (shade + trail).

### 5.8 Vertical stretch on the safeties

Two seams (or seam + go) against `POST` (Closed) or the two halves (Open):

```
Closed: at t = seam passes 12 yd (≈1.7 s):
    dy = POST.y - midpoint(seamL, seamR).y;   moving = POST.v_y
    if |dy| >= 2 yd or |moving| >= 1.0 m/s -> throw the seam AWAY from his lean / motion
    else -> eyes held him (look-off): throw the seam whose underneath carrier is >= 2 yd under him
Open: throw the seam whose side has the WIDER safety (|y| >= 9 at 1.8 s) and no defender within 3 yd over the top;
      Tampa: the Mike carrying a seam within 2 yd counts as "over the top" on that seam
Zero: the seam (or go) whose man is trailing >= 1 m
```

### 5.9 Timed progression and step timing

A concept's read is an ordered list of **steps**. Each step:

| Field | Meaning |
|---|---|
| `type` | high_low / low_high / out_in / in_out / triangle / iso / vertical / progression / checkdown |
| `key`, `routes` | the key (or keys) and the receivers it chooses between |
| `open` | earliest time the step may throw (s from snap); default = max(set time, earliest break − lead) |
| `close` | latest time the step may throw; after it the step is passed |
| `default` | branch taken at `close` if the key never committed (or none → next step) |

**Time per step** (when no trigger and no veto fires): `close − open`, defaulting to
`0.55 − 0.25 × r_progressions` s (today's per-read time). Moving to the next step costs
`t_switch = 0.30 − 0.15 × r_progressions` s (a hitch on rhythm / deep drops). A **progression** step is a single
receiver: throw if the veto passes inside his window.

**Steps a QB can use:** `max_steps = 2 + round(2 × r_progressions)` (2 at 25, 3 at 50–74, 4 at 75+) before he
goes straight to the checkdown step (est.; a poor QB never reaches his third read).

### 5.10 Checkdown gating (the Dagger / Mesh fix)

The concept's **checkdown** step (RB check-release, a drag, a flat that is not part of a high-low) is **not
eligible** until **either** all read steps have passed **or** `t ≥ set + t_cd`, with

```
t_cd = 0.9 + 0.4 * r_throws_deep - 0.3 * pressure_now     s after the set   [est.]
```

and never before the RB's (or drag's) route is out. Under pressure (§7) the checkdown becomes eligible
immediately. Today the drag / flat is "in the progression" and has the best separation exactly when the bar
is lowest, so it wins; gating it makes the intended level get thrown when its key says so.

---

## 6. Per-concept reads

Notation: routes per sim slot **A / B / X / Y / RB**; `S` = concept side (+1 = A/B side); "concept #1/#2" = the
receivers on S. Each concept lists drop, steps (with `open`–`close` in s from the snap, for the gun at
average ratings), conversions that matter, and the expected shape vs coverage. Steps use the keys and rules
of §5; every throw passes the **veto** (§7.4).

### 6.1 Slant-flat (sim concept, keep routes)

| | |
|---|---|
| Routes | A slant · B flat · X flat · Y slant · RB check-release (replaces Hitch) |
| Drop | Quick (gun 1-step), set 0.45 |
| Side | §2.6; `pref`: Closed +1 on the side away from the rotated-down safety; press with inside shade on #1 → −1 |
| Step 1 | `out_in` on `FLAT` (S): flat (#2) vs slant (#1). Open 0.55, close 1.15. Man (QB classifier says man, or K's velocity follows the flat): slant if `MAN(#1)` is outside or trailing ≥ 0.8 m, else flat. |
| Step 2 | the same read on −S, open 1.15, close 1.5 (only if `max_steps` ≥ 3) |
| Checkdown | RB at 4 yd over the ball, from 1.3 |
| Expect | Good vs C1, C3, C3M, C0, fire zone; poor vs C2 (squat corner takes the flat, hook walls the slant) and 2-Man. Ball out 1.0–1.6. |

### 6.2 Stick

| | |
|---|---|
| Routes (S = left) | A go (clear) · B stick 6 (option §3.3) · RB flat to S (crossing; starts 0.15 s late) · backside X hitch, Y slant |
| Drop | Quick, set 0.45 |
| Side | to the side with fewer underneath defenders; `pref` Closed +1, Open 0; vs Open with a hard-flat corner on S: −1 |
| Step 1 | `out_in` on `FLAT` (S): RB flat (outside) vs stick (inside). Open 0.9 (RB past #2's spot), close 1.5 |
| Step 2 | backside slant (Y) progression, open 1.5, close 1.9 |
| 3rd down | stick depth = max(6, to_go + 1), at most 9 |
| Expect | Best vs C3 and C4; fine vs man (stick converts away from leverage); weaker vs C2 (squat corner). 3rd-and-medium staple. |

### 6.3 Snag (triangle)

| | |
|---|---|
| Routes (S = left) | A spot / snag (5–6 settle inside) · B corner (flatten / push) · RB flat to S · backside Y fade (iso, press alert) · X hitch |
| Drop | Quick + hitch (gun 1-step + 1), set 0.6 |
| Closed | `in_out` (low-high style) on `CURL`: spot (inside) → flat. Open 0.95, close 1.6. Corner only if the curl defender widened and the corner's window vs the deep third passes (step 2, open 1.7–2.2). |
| Open | `triangle`: K1 = `CB1` / `FLAT` high-low corner vs flat (open 1.7, close 2.2; squat → corner, sink → flat); else K2 = `HOOK` in-out spot vs flat. |
| Expect | Good vs C3 and C2 (corner over a squat corner); weak vs C1 unless the spot converts vs man. Red-zone strong. |

### 6.4 Spacing

| | |
|---|---|
| Routes | A hitch 5 · B spot at 6 (sit at the hash) · X spot at 6 · Y hitch 5 · RB check-release sit at 4 over the ball |
| Drop | Quick, set 0.45; all sits convert (sit in window vs zone; option rules vs man) |
| Side | the side where `routes − underneath defenders` is larger (4 receivers vs 3–4 underneath zone defenders) |
| Step 1 | `in_out` on `HOOK` (S): B/X spot vs #1 hitch. Open 1.0, close 1.5 |
| Step 2 | `in_out` on −S, open 1.5, close 1.9 |
| Checkdown | RB sit, from 1.6 |
| Expect | Good vs C3 / C4; weak vs man (needs option conversions to work; man = sit routes are covered tight). |

### 6.5 Smash (sim concept, keep routes)

| | |
|---|---|
| Routes | A hitch · B corner · X corner · Y hitch · RB flat |
| Drop | Rhythm (gun 3-step), set 0.95 |
| Side | `pref`: Open +1 to the side whose half safety is **narrower** (closer to the middle, so more room for the corner route outside him); Closed: side with the softer corner (cushion > 6) +1 (hitch vs bail) |
| Step 1 | `high_low` on `FLAT` (with `CB1` as fallback key): corner (B / X, flatten vs Open, push vs Closed) vs hitch (#1). Eyes on the corner. Hitch open 1.05–1.5; corner open 1.75–2.4. Sink → hitch; squat → corner. Default at 1.5: hitch. |
| Step 2 | the other side's hitch (progression), open 1.6, close 2.0 |
| Checkdown | RB flat from 2.0 |
| Expect | Best vs C2 / Tampa 2 (squat corner high-lowed); hitch open vs C4 / C3 bail corners; poor vs Palms (corner traps #2) and vs C1 (hitch vs off man rallies, corner contested). |

### 6.6 Flood / sail

| | |
|---|---|
| Routes (S = left) | A go (clear the corner) · B sail (12 → 15–16 at the sideline) · RB flat to S (third level) · backside X dig 12 · Y post |
| Drop | Rhythm + hitch (gun 3-step + 1), set 0.95, hitch at 1.6 |
| Side | `pref` Closed +1, Open 0 (vs C2 attack the side whose half safety is narrow); vs C4 −1 |
| Step 1 | `high_low` on `FLAT` / `CURL`: sail (high) vs flat (low). Open: flat 1.0+, sail 1.9–2.5. Sink (K under the sail) → flat; squat on the flat → sail. |
| Step 2 | backside dig (X), open 2.3, close 2.8 |
| Expect | Best vs C3 (two defenders, three routes); good vs C2; weak vs C4 / man. PA and boot version: §6.17. |

### 6.7 Curl-flat (sim concept, keep routes)

| | |
|---|---|
| Routes | A curl · B flat · X flat · Y curl · RB drag (keep; it is the checkdown) |
| Drop | Rhythm (gun 3-step), set 0.95 |
| Side | `pref` Closed +1; Open −1 on the side with a hard-flat corner (4 yd) |
| Step 1 | `high_low` on `CURL` (S): curl (#1, settle in window) vs flat (#2). Curl open 1.6 (lead allowed), close 2.2; flat open 1.0. Sink under the curl (s ≥ 0.55 or within 3 yd of the curl) → flat; widen / squat on the flat → curl. Default at 2.2: flat. |
| Step 2 | other side, same read, open 2.2, close 2.6 |
| Checkdown | RB drag, gated (§5.10) |
| Expect | Good vs C3 (curl-flat player alone with two routes); weak vs C2 (hook walls the curl, corner squats the flat) and vs man (curl needs separation). |

### 6.8 Dagger (sim concept; route fix)

| | |
|---|---|
| Routes (designed S = left) | A **deep dig 15** (fix: today Dig at 12) · B seam (seam read §3.4) · X drag · Y curl · RB check-release / flat |
| Drop | Deep (gun 5-step), set 1.35 |
| Side | designed left; flip if §2.7 flip fires |
| Step 1 | `vertical` / seam: throw B's seam if **Open** and `HOOK` is not within 3 yd under B at 12 yd and no deep defender within 4 yd over the top, **or** Closed and `POST` shaded ≥ 3 yd away from B or moving away ≥ 1 m/s. Open 1.6, close 2.0. |
| Step 2 | `high_low` on `HOOK` (S, the defender who took the seam): if he carried the seam (x ≥ 11 or within 3 yd of B past 10) or the dig lane (x 11–17, y between 0 and the dig's catch point) is empty → **dig** (A). If a defender sits at 11–17 in the lane → step 3. Open 2.1 (lead allowed from 1.9), close 2.6. |
| Step 3 | Y curl (progression), open 2.4, close 2.8 |
| Checkdown | RB, then X drag: **gated** until 2.4 or all steps passed (§5.10) |
| Expect | Target vs zone 10–14 air yd per catch, completion 55–65 %; strong vs C3, Tampa 2 (hook vacated), C2 (seam split); weak vs Palms / C4 (safety reads #2 vertical, dig driven on), C0 (time). Today: 86–92 % at 4.2 air (7-on-7). |

### 6.9 Mills (post-dig)

| | |
|---|---|
| Routes (S = left) | A post (12 stem, 30°) · B dig 12 (in under the post) · backside Y dig / X curl · RB check-release |
| Drop | Deep (gun 5-step), set 1.35 |
| Side | `pref` Open +1 (the quarters beater), Closed 0, vs C2 / Tampa −1 |
| Step 1 | `high_low` on `SAFETY_S` (Open) or `POST` (Closed): K comes down / flat-foots on #2 (x ≤ 12 or v_down ≤ 0, moving toward the dig) → **post**; K stays deep (x ≥ 13 and v_down > 0.5) → **dig**. Dig open 1.9, post 2.2–2.8. |
| Step 2 | backside dig / curl, open 2.6, close 3.0 |
| Expect | Best vs C4 (safety jumps #2's in), good vs C3; weak vs C2 / Tampa (half safety caps the post, Mike walls the dig). |

### 6.10 Levels

| | |
|---|---|
| Routes (S = left) | B in 5 (under) · A dig 12 (over) · backside Y go, X seam · RB check-release |
| Drop | Rhythm, set 0.95 |
| Step 1 | `high_low` on `HOOK` (S) / `MIKE`: K drops to ≥ 9 or works under the dig → **in** (short); K sits / jumps the in (≤ 7, moving forward) → **dig**. In open 1.0; dig 1.8–2.4. |
| Step 2 | backside seam (vs Open) / go (vs press alert), open 2.2, close 2.7 |
| Man | in-breakers vs outside leverage: B in if `MAN(B)` outside; else A dig run-through |
| Expect | Strong vs C3 / C4 (one hook); weak vs man without rubs. |

### 6.11 Drive

| | |
|---|---|
| Routes (S = left) | B shallow 2–3 (crossing right) · A dig 12 (over the shallow) · backside Y go, X clear (seam) · RB check-release to S |
| Drop | Rhythm, set 0.95 |
| Step 1 zone | `high_low` on `MIKE`: K drops / widens with the dig (x ≥ 8 or moving into the dig lane) → **shallow** (throttles in the first window past the far hook); K comes up on the shallow (x ≤ 6, moving toward it) → **dig**. Dig open 1.8–2.4; shallow from 1.2. |
| Step 1 man | shallow runs through: throw when `MAN(B)` trails ≥ 1.2 m (rub traffic helps), from 1.2; else A dig vs outside leverage |
| Expect | Strong vs C1, C3, man; weak vs Tampa 2 (Mike runs the middle, hooks wall). |

### 6.12 Shallow (Air Raid)

| | |
|---|---|
| Routes | A go · B shallow 3 (crossing right) · X dig/sit at 10–12 (crossing left, sits over the ball vs zone) · Y go · RB swing to the right |
| Drop | Rhythm, set 0.95 |
| Step 1 | `high_low` on `MIKE`: dig/sit (X) first (eyes), shallow (B) under. Mike comes up → dig; Mike drops → shallow. Open 1.3 (shallow) / 1.8–2.4 (dig). |
| Step 2 | RB swing, gated until 2.2 |
| Expect | as Drive; better vs man with rub traffic. |

### 6.13 Mesh (sim concept, keep routes; fix the read)

| | |
|---|---|
| Routes | A post · B drag (6) · X shallow (5) · Y corner · RB flat (to his side, = Y side) |
| Drop | Rhythm (gun 3-step), set 0.95 |
| Branch | QB classifier (§3.2) on `MAN(B)` / `MAN(X)` at `t_mz` |
| Man | Step 1 `iso`: the **crosser coming out of the mesh** with the larger trail distance (his man picked or trailing ≥ 1.2 m); throw when he reaches the far hash (≈ 1.4–1.8), veto applies. Step 2 Y corner vs `MAN(Y)` inside leverage (open 1.9, close 2.4). Checkdown RB flat from 2.2. |
| Zone | Step 1 `high_low` on `FLAT` (Y side): corner (high) vs RB flat (low) — open 1.8–2.3. Step 2: crossers **sit** in the first window past the far hook (§3.3), throw the sitter whose window is larger, open 1.6, close 2.4. Step 3 A post vs `POST` moved ≥ 3 yd away. |
| Expect | Target completion 65–75 %, 4.5–7 air yd per catch; best vs C1, C0, 2-Man, C3M; weaker vs C2 / Tampa (hooks wall the crossers). Today: 89 % at 2.5 air (7-on-7), 1.58 s (11-on-11). |

### 6.14 Y-option (isolation)

| | |
|---|---|
| Routes (S = left) | B **option** (§3.3) · A go (clear) · X seam · Y go · RB check-release |
| Drop | Quick + hitch (gun 1-step + 1), set 0.6 |
| Step 1 | `iso` on `MAN(B)` (man) or on the two underneath defenders around him (zone: sit in window). Throw on the break (open 1.1, close 1.7). Press alert on A or Y overrides with a 0.3 s peek first. |
| Step 2 | seam (X) vs Open split / Closed away from `POST`, open 1.8, close 2.3 |
| Checkdown | RB, from 1.8 |
| Expect | Strong vs C1 (slot vs nickel / robber) and 2-Man; vs zone a sit route (moderate). |

### 6.15 Four verticals (sim concept, keep routes; add seam reads)

| | |
|---|---|
| Routes | A go · B seam (seam read) · X seam (seam read) · Y go · RB check-release (replaces Flat; flat after the check) |
| Drop | Deep (gun 5-step), set 1.35; needs the RB in on a 6-man protection (area 4) |
| Side | pre-snap: Closed → the seam away from `POST`'s shade (`lean_` shows as 1.8 yd); Open → the side whose half safety is wider |
| Step 1 | `vertical` (§5.8) on `POST` / halves, open 1.7, close 2.3. Eyes: **look-off** (hold the middle) with chance 0.2 + 0.6 × r_progressions, then throw the seam away. |
| Step 2 | #1 go on the side where `CB1` is trailing or (vs Cover 2) the hole shot at 18–22 if the half safety is inside the hash at 2.0; open 2.2, close 2.7 |
| Step 3 | seam-sit (vs Open, §3.4) progression, open 2.3, close 2.8 |
| Checkdown | RB, gated to 2.5 |
| Expect | vs C3 one of the best cells (four verticals vs three deep, the hooks / curl-flats must carry seams); vs Tampa 2 middling (Mike carries a seam); vs C4 / Palms / 2-Man poor; vs C0 boom-bust. Today vs C3 6.0 YPA (7-on-7) and vs Tampa 38.6 — both wrong. |

### 6.16 Switch

| | |
|---|---|
| Routes (S = left) | A slant (inside release) · B wheel (behind A's release, outside) · backside slant-flat (X flat, Y slant) · RB check-release |
| Drop | Quick + hitch, set 0.6 |
| Branch | man / zone (classifier) |
| Man | `iso` on `MAN(B)`: he trails behind A's release (≥ 1.5 m behind B at 1.4) → wheel (open 1.6, close 2.2, touch throw); else slant (A) vs `MAN(A)` widened. |
| Zone | `high_low` on `FLAT` / `CURL`: K carries the wheel (outside, sinks) → slant (sits vs a hook in the lane); K stays inside on the slant → wheel (veto vs the deep third). |
| Expect | Strong vs press man and C3 corners who read #1; weak vs banjo / match (when banjo exists, area 06 §10.4). |

### 6.17 Deep crosser off play-action ("Over" / Yankee)

| | |
|---|---|
| Routes | A post · Y **over** (18–22 at the far numbers) · B and X: under routes (drag at 6 left-to-right, flat) as checkdowns, or blockers when area 4 adds 7-man protection · RB fake, then check-release |
| Drop | **Play-action** (gun mesh fake or UC fake + turn), set 1.4 gun / 1.7 UC; QB's back turned (UC) 0.6–0.9 s |
| Needs | area 4 bite model: box / hook / robber defenders hold run fits for `fake × (1 − play recognition)` |
| Step 1 | `high_low` on `POST` (Closed) or `SAFETY_S` to the over's side (Open): K carries the post (stays ≥ 15 near the middle, moving with A) → **over**; K jumps the over (moves toward its path, or x ≤ 15) → **post**. Open 2.3, close 3.0. |
| Step 2 | under routes / RB check, gated to 2.8 |
| Expect | Best vs C1, C3, C4 (safety bites on run); weak vs C2 and C0 (sacks). 20+ yd crossers complete about 55 % (PFF 2025), the most efficient deep throw. |

### 6.18 Concept data entry (extends `PassConcept`)

```cpp
enum class Drop : uint8_t { Quick, Rhythm, Deep, PlayAction, Boot, Screen };
enum class ReadType : uint8_t { HighLow, LowHigh, OutIn, InOut, Triangle, Iso, Vertical, Progression, Checkdown };
enum class Key : uint8_t { None, Flat, Curl, Hook, Mike, Cb1, Post, SafetyS, ManOf };
enum class Shell : uint8_t { Closed, Open, Zero };

struct ReadStep {
    ReadType type;
    Key key, key2 = Key::None;          // key2: triangle
    int8_t hi_or_out, lo_or_in;         // receiver slots (0..4), relative to side: resolved at the snap
    float open, close;                  // s from the snap (gun, average ratings); scaled by drop
    int8_t default_to = -1;             // slot at close, -1 = next step
    uint8_t shells = 0b111;             // which pre-/post-snap shells this step belongs to (Closed/Open/Zero)
    uint8_t coverage_branch = 0b11;     // man / zone (classifier)
};
struct PassConcept {
    const char* name;
    Route routes[5];
    Drop drop;
    int8_t side = 0;                    // +1 / -1 designed side, 0 = symmetric (choose by §2.6)
    std::array<int8_t, 3> pref;         // side preference by shell (Closed, Open, Zero), -1..+1
    std::vector<ReadStep> steps;        // in order; the checkdown step last
    float ball_out_lo, ball_out_hi;     // §4.1, for tuning logs
    uint8_t min_protection = 5;         // area 4
    int8_t hot_slot = -1;               // designed hot / sight receiver, -1 = by rule
};
```

`progression[5]` and `read_at` are replaced by `steps` and `drop`. Keep the old fields during the change so
the old QB can run behind a flag for A/B tuning.

---

## 7. Safety check, pocket, scramble, throwaway

### 7.1 Pocket movement

| Move | Trigger | Action |
|---|---|---|
| **Slide** (have) | rusher within 4 m after 0.6 s | up to 1.5 m away, within 3 m of the middle |
| **Step up** | an edge rusher (y beyond the tackle) level with or deeper than the QB (x_r ≤ x_qb + 1 yd), and no rusher within 2 yd in front of the QB | move to (x_qb + 1.5 yd, y_qb) at 60 % speed; keeps reading; timing: within `0.25 − 0.15 × r_pocket` s of the trigger |
| **Escape** | a rusher within 2.0 yd closing > 2 m/s, **and** an open lane: a 60° sector (lateral or forward) with no rusher within 3 yd | leave the pocket at sprint toward the lane; reads continue **on the move** with only receivers on that side (scramble drill), placement error × (1.3 − 0.3 × r_throw_on_run) |

Scramble drill for receivers (when the QB escapes): routes deeper than 12 yd on the escape side come back
toward the QB's line (aim 4 yd shallower, moving toward his side); shallow routes run away toward the
sideline he is rolling to; backside deep routes cross to the escape side behind the coverage (est. rules,
the usual coaching rule set).

### 7.2 Scramble (run past the line)

Evaluated every 0.1 s **after** the read steps are exhausted (or step 1 has passed and the QB has escaped):

```
lane_open  = no defender within 5 yd of the point 5 yd ahead of the QB along his best lane (toward the line)
p_scramble = (0.10 + 0.30 * tend_scramble) * (0.5 + speed_factor)  per check    [est.]
speed_factor = clamp((qb_speed - 60)/40, 0, 1)
```

Then the existing rule takes over (more than half a yard past the line → ball carrier). **Two-man coverage
bonus**: when the QB classifier says man and no underneath defender is within 7 yd of the middle (2-Man,
Cover 1 with the robber on a crosser), `lane_open` is checked from step 1 onwards (QB scrambles vs man are
the 2-Man killer, 09 §3.2). Target: **5.5 % of dropbacks** league (4.5–6 %), mobile QBs 10–15 %;
scramble yards about 7 per run (est.; PFF quotes about 7–8 for good scramblers).

### 7.3 Throwaway and sack avoidance

- **Throwaway** (replaces the pressure throwaway and the clock throwaway): when a rusher is within 1.6 m and
  no receiver passes the pressure veto, or when the checkdown step has passed with no throw and
  `t ≥ set + 2.0`: throw away with chance per tick `0.06 + 0.3 × tend_throw_away × r_decisions`; aim at the
  sideline beyond the receiver nearest that sideline. If no receiver is within 10 yd of the aim point and the
  QB is inside the tackle box, log **intentional grounding** (rule not built: log only).
- **Sack avoidance:** when a rusher reaches arm's reach, one roll: escape with chance
  `0.05 + 0.20 × r_break_sack` (est.), the QB is free for 0.5 s (then the next rusher). Target: sacks on 19–21 %
  of pressures (Trapsheet / Sharp 2024); with pressure 30 %, sacks 6.5–7.5 % of dropbacks.

### 7.4 The window as a veto (how the old model survives)

The trigger chooses **who**; the window decides **whether now**. A chosen receiver is thrown to only if

```
window(R) + noise >= bar_veto
window(R)  = today's window_of: separation in 0.3 s minus 1.8 m per s of flight;
             on an anticipation throw (§4.3) the separation is measured at the arrival point
noise      ~ N(-0.5 σ, σ),  σ = 0.5 + 0.8 * (1 - r_decisions)     (today's judging error, kept)
bar_veto   = 1.2 m (short, < 10 yd air) / 1.4 m (10-19) / 1.6 m (20+)
             - 0.5 * (tend_aggression - 0.5)         // aggressive QBs take tighter windows
             - 0.3 * pressure_now                    // a rusher within 2 yd
```

(These are lower than today's 2.8 m starting bar because the key already picked the right man; today's
falling bar existed to stop him throwing the first open receiver too early.) A veto keeps the step alive
until its `close` — he may throw later in the step if the window opens — then the step passes.

**Pressure throw** (have): a rusher within 2 yd → the current step's chosen receiver if the veto passes;
else any receiver whose window clears `0.9 + 0.6 × r_decisions` (today's rule); else throwaway (§7.3) or
take the sack. **Hot** (§8.2) and **clock** (keep: 0.35 s before the pass clock) unchanged otherwise.

---

## 8. Hot throws, sticks and third down

### 8.1 Hot and sight (needs area 4's protection count)

- **Designed hot**: the concept's `hot_slot` or §2.7's rule. If his over defender blitzes, the receiver runs
  his **sight route** (§3.3) and the QB throws **on the break** (~0.6 s) if the window veto (short bar) passes,
  no anticipation required (he knew pre-snap).
- **Undeclared free rusher** (the protection count lied: a simulated pressure, a fire zone): keep today's
  generic hot (after 0.45 s, free blitzer within 5 yd → best window among routes out of their break or past
  3 yd, threshold 1.2 − 0.5 × decisions, chance 0.15 + 0.25 × decisions per tick), but restrict it to
  receivers in the **current step plus the hot / checkdown**. That keeps the "hot vs fire zone" picture
  without letting it override the read on every blitz.

### 8.2 Sticks logic (3rd and 4th down, 3 or more to go)

Today: any read whose catch point is more than a yard short needs a 1 m bigger window until 1.2 s into the
reads — every QB, a hard rule, and it makes the AI **better than NFL QBs** at throwing past the sticks.

New rule:
1. **Routes to the sticks** (§3.3 "3rd down" column): sit / option / curl / hitch / stick / dig depths rise
   to `to_go + 1` within their caps. This is real coaching and is applied by the receivers, not the QB.
2. **The QB defers short steps** with probability `p_sticks = 0.35 + 0.45 × r_decisions` (est.; 0.65 at 67,
   0.8 at 100): steps whose receivers' catch depth is below `to_go − 1` move behind the first step that
   reaches the line to gain, until `t ≥ set + 0.6` s. With `1 − p_sticks` he reads the concept as designed
   (that is the "failed completion" share: 26.9 % of completions in 2024, FTN).
3. No change to the veto: a deferred short step comes back with the same bar.
4. Concept choice by distance is the call sheet's (08 / 09); this file supplies the concept list:
   3rd-and-1–2 slant-flat, stick, Y-option, mesh, snag; 3–6 stick, snag, spacing, Y-option, mesh, slant-flat,
   drive, levels; 7–10 dagger, flood, smash, levels, mills, drive, curl-flat; 11+ dagger, flood, four verticals,
   plus screens / draws as "give-up" calls (area 08).

Targets by bucket (§10).

---

## 9. Split QB ratings

Names follow `docs/design/02-people.md` (visible ratings: "pre-snap (QB reads / audibles)", "progressions",
anticipation, play recognition, short / medium / deep accuracy, throw on the run, throw under pressure,
release speed, pocket presence, break sack, play fake, arm strength; tendencies: aggression, throws deep,
scramble, throw away). Until the split exists every QB mental rating = `decisions`.

| Rating | Drives | Formula (r = rating / 100) | Source |
|---|---|---|---|
| **Pre-snap** | disguise detection, side-choice noise, alerts | §2.3, §2.6 (σ = 0.2 + 0.6 (1 − r)), §2.7 | est. |
| **Play recognition** | post-snap re-ID lag, man/zone classifier | `lag_rec = 0.15 + 0.35 (1 − r)`; misread 0.20 − 0.15 r | est. |
| **Progressions** (processing speed) | QB perception lag, time per step, step switch, steps usable | `lag_qb = 2 + 8 (1 − r)` ticks; step `0.55 − 0.25 r` s; `t_switch = 0.30 − 0.15 r`; `max_steps = 2 + round(2 r)` | today's per-read time; rest est. |
| **Anticipation** | throw before the break | `lead = 0.30 r` s; window judged at arrival | est. |
| **Decisions** (kept as the judgement rating) | window misjudge σ, pressure bar, sticks deferral, throwaway | σ = 0.5 + 0.8 (1 − r) (today); §7.3, §8.2 | have / est. |
| **Short accuracy** (< 10 yd air) | placement σ | `σ = (0.12 + (1 − r_acc)) × (0.4 + d / 30)` with r_acc interpolated by distance: short at ≤ 9 m, medium at 9–18 m, deep at ≥ 18 m (linear blend 2 m either side) | today's formula |
| **Medium accuracy** (10–19) | | | |
| **Deep accuracy** (20+) | | | |
| **Arm strength** | ball speed `16 + 10 r` m/s (have); deep throw range | have |
| **Release speed** | windup `12 + 6 (1 − r)` ticks (today 15) | est. |
| **Throw under pressure** | pressure multiplier on σ: `1.3 + 0.6 (1 − r)` (today 1.6 flat) | est. |
| **Throw on the run** | escape / boot multiplier `1.3 − 0.3 r` | est. |
| **Pocket presence** | step-up timing, slide start (today 0.6 s → `0.75 − 0.3 r`), reset cost | est. |
| **Break sack** | §7.3 escape roll | est. |
| **Play fake** | area 4 bite model | area 4 |
| Tendency **aggression** | veto bar −0.5 × (t − 0.5) m | est. |
| Tendency **throws deep** | checkdown gate `t_cd` (+0.4 r s) | est. |
| Tendency **scramble** | §7.2 | est. |
| Tendency **throw away** | §7.3 | est. |

Speed for scrambles: today `qb_params` fixes sprint 7.8 m/s; a QB speed rating (shared skill rating) feeds
`speed_factor`.

---

## 10. Test and tuning targets

### 10.1 League targets (11-on-11, all ratings 75, NFL coverage mix)

| Metric | Target | Today (sim) | Source |
|---|---|---|---|
| Time to throw (attempts) | 2.75–2.85 s | 2.20 s | NGS / PFF 2024: 2.81 |
| aDOT (intended air yards) | 7.4–8.0 | 7.6 air per *catch* (not comparable; log intended) | NGS 2024: 7.65 |
| Completion | 64–67 % | 63.8 % | 65.3 % (2024) |
| Completion by depth: behind LOS / 0–9 / 10–19 / 20+ | 80–86 / 72–78 / 55–62 / 37–42 % | not logged | 20+: PFF 38.8–39.6 %; rest est. (03 §1) |
| Deep share (20+ air) | 9–12 % of attempts | not logged | PFF: under 12 % six straight years |
| Quick passes (< 2.5 s, NGS "quick") | 45–55 % of attempts (est.) | most | NGS defines quick < 2.5 s |
| Sack rate | 6.5–7.5 % of dropbacks | 6.4 % | 6.87 % (2024) |
| Pressure | 28–32 % | 30.1 % | FTN 30.1 % |
| Sacks per pressure | 19–21 % | ~21 % | Trapsheet 18.7 %, Sharp 21.1 % |
| Scramble rate | 4.5–6.0 % of dropbacks | 0 % | 5.5 % (2024) |
| Throwaways | 3–5 % of dropbacks (est.) | 1.1 % | est. |
| Interceptions | 2.0–2.6 % of attempts | 2.4 % | ~2.2 % |
| 3rd down 1–2 / 3–6 / 7–10 / 11+ | 60–65 / 44–49 / 32–36 / 14–18 % | 43.8 % overall | PFF buckets 62.8 / 46.8 / 34.4 / 16.3 |
| 3rd down overall | 37–41 % | 43.8 % | |
| Disguised vs honest snaps | TTT +0.10–0.20 s, EPA lower | no effect | 06 §10.2 (est.) |
| Side choice | ≥ 70 % of quick-game throws to the side `score` preferred; the rest noise / re-ID | random 25 % | design |

### 10.2 Read-engine health metrics (log per concept)

| Metric | Healthy range (est.) | Why |
|---|---|---|
| Share of throws from step 1 | 45–65 % | below → triggers never fire; above → defence can't take step 1 away |
| Checkdown share | 12–25 % of a concept's throws (35 % max for curl-flat) | today's Dagger / Mesh ~90 % short |
| Trigger branch split on a high-low (high vs low) | between 25/75 and 75/25 vs each coverage, and **shifting** with coverage | a branch fixed at 0 or 100 % means the key is wrong |
| Veto rate on the chosen receiver | 15–40 % | too high: bar too strict; too low: veto is decoration |
| Re-ID restarts | about the disguise rate × (1 − p_detect) | |
| Hold to `close` (no commit) | < 30 % of steps | keys stuck at the midpoint |

### 10.3 Concept × coverage targets (11-on-11, yards per dropback, sacks included; est.)

Built from the signs in 09 §9.3 on per-concept baselines (expected sign of concept vs call minus concept vs
all). Test: 2,000+ snaps per cell; **signs** must match on every M-grade cell and on ≥ 2/3 of the L cells;
magnitudes ±1.0 YPA are fine. Completion % in brackets.

| Concept (base YPA / comp / air per catch) | C1 | C2 | C3 | C3M | T2 | C4 | Palms | 2-Man | C0 | Fire |
|---|---|---|---|---|---|---|---|---|---|---|
| Four verticals (8.5 / 45–52 % / 15–19) | 8.5 | 9.5 | **10.5** | 7.5 | 8.5 | 7.0 | 7.0 | 6.0 | 9.5 ± 3 | 9.5 |
| Slant-flat (6.2 / 68–74 % / 4–6) | 7.0 | 5.5 | 7.0 | 7.0 | 6.2 | 7.0 | 6.2 | 5.5 | 8.0 | 7.0 |
| Smash (7.5 / 58–64 % / 9–12) | 6.5 | **9.5** | 8.5 | 7.5 | 8.5 | 7.5 | 6.5 | 6.5 | 7.5 | 7.5 |
| Dagger (8.0 / 55–65 % / 10–13) | 9.0 | 9.0 | 9.0 | 8.0 | **10.0** | 9.0 | 8.0 | 8.0 | 6.5 | 9.0 |
| Curl-flat (6.0 / 64–70 % / 6–8) | 5.2 | 5.2 | 7.0 | 6.0 | 6.0 | 7.0 | 7.0 | 5.2 | 6.0 | 6.0 |
| Mesh (6.8 / 65–75 % / 4.5–7) | **8.5** | 6.0 | 6.8 | 7.6 | 6.0 | 6.8 | 6.8 | 7.6 | 7.6 | 6.8 |

Specific fixes to check first:
- **Dagger**: completion 55–68 % (today 69 % / 7-on-7 86 %), air yd per catch 9–13 vs zone (today 8.7 / 4.2);
  dig targeted on ≥ 30 % of its throws vs C3; worse vs Palms / C4 than vs C3 by ≥ 1 YPA.
- **Mesh**: air yd per catch 4.5–7 (today 4.0 / 2.5); C1 is its best man cell; completion ≤ 78 %.
- **Four verticals**: vs C3 among the top 3 coverages for the concept and ≥ 9 YPA; vs Tampa 2 ≤ 10 YPA (today
  20.8 in 11-on-11, 38.6 in 7-on-7); vs C4 / Palms / 2-Man the bottom three.
- **Curl-flat**: C3 better than C2 by ≥ 1 YPA; flat share 40–60 % (today mostly flat).
- **Smash**: C2 the best cell; Palms and C1 the worst.

### 10.4 Third down by bucket (game sim)

Log, per bucket, the 3rd-down share and conversion. Targets: share 1–2 yd about 22 %, 3–6 about 30 %, 7–10
about 28 %, 11+ about 20 % (est.); conversion as §10.1. The read model alone moves the in-bucket rates (sticks
deferral, routes to the sticks, scrambles, throwaways); the share comes from early downs (run stuffs, area 2).

---

## 11. Build order

Each step is testable on its own with the existing 7-on-7 and 11-on-11 matrices.

1. **Key-defender read for the six existing concepts + pre-snap shell read.**
   - `Shell` classification from spots (§2.2), disguise detection with `decisions` as pre-snap (§2.3), side
     score (§2.6) replacing the random 25 %, re-ID on rotation (§2.8).
   - Keys by geometry (§5.2), high-low / out-in / vertical / iso rules (§5.3–5.8), steps with open / close,
     the **veto** (§7.4) and **checkdown gating** (§5.10), for Slant-flat, Smash, Dagger, Curl-flat, Mesh,
     Four verticals (§6). Dagger's dig at 15 (one route add).
   - Keep the old `qb_ai` behind a flag. **Tests:** Dagger and Mesh air yd per catch into range; Four verticals
     vs C3 / Tampa 2 order fixed; health metrics §10.2; disguised snaps measurably worse.
2. **Drops and timing** (§4): set depth and time by drop, hitch, anticipation lead. **Test:** TTT toward 2.8,
   quick share 45–55 %, sack rate holds 6.5–7.5 %.
3. **Route conversions** (§3.2–3.4): receiver classifier; sit-in-window vs zone; drag / shallow throttle;
   seam read; corner flatten / push; routes to the sticks. **Test:** Mesh vs zone sits get thrown; Four verts
   vs C4 seam-sit; curl completion up vs C3.
4. **Pocket**: step up, escape, scramble, throwaway, sack avoidance (§7.1–7.3). **Test:** scramble 4.5–6 %,
   throwaways 3–5 %, sacks per pressure 19–21 %.
5. **New concepts as data**: stick, snag, spacing, flood, levels, mills, drive, shallow, Y-option, switch
   (§6.2–6.16). Each is a routes + steps entry; run the same matrices.
6. **Hot / sight and the zero check** (§2.7, §8.1), once area 4's protection count exists. **Test:** Cover 0
   sacks fall from 14 % toward 8–10 %; hot completion high, short.
7. **Sticks logic** (§8.2) and the **split ratings** (§9). **Test:** third-down buckets.
8. **Deep crosser off play-action** (§6.17) with area 4's bite model and under-centre drops.

---

## 12. Failure modes and how to detect them

| Failure | Symptom | Detect / guard |
|---|---|---|
| Checkdown dominance returns | concept air yd per catch < 5 on a dropback concept | checkdown share > 25 %; gate time `t_cd` too short |
| Keys never commit | most steps hold to `close` and take the default | hold rate > 30 %; widen sink / squat thresholds or check the key geometry picks the right defender (log key job) |
| Wrong key picked | branch split stuck (e.g. smash always hitch vs C2) | log the key's actual job per coverage; expect `FLAT` = hard-flat corner in C2, curl-flat in C3 |
| Deterministic side choice | the defence (or a human) always knows where the throw goes | side entropy per concept × shell ≥ 0.5 bits; keep the noise term |
| Disguise exploit (human vs AI) | a human DC disguising every snap destroys the AI QB | cap: the AI re-IDs by `t_reid` ≤ 1.0 s for recognition ≥ 50; watch EPA vs disguised snaps (−0.1 to −0.2 is real; more is an exploit) |
| AI QB exploited by a "midpoint" key | a defender who sits at the midpoint forever freezes the read | `close` always ends the step; the default branch is the safe low route |
| Throwing into vetoed windows | INT rate > 3 % | veto applied on every non-forced throw; forced throws only via pressure rule |
| Anticipation throws to a converted route | QB throws the in, receiver went out (classifier mismatch) | log mismatches; target 3–8 % of option throws (est.) |
| Scramble loop | QB runs sideways behind the line for seconds | scramble only toward the line; escape lasts until a throw, a run past the line or 1.5 s, then throwaway / sack |
| Hot overrides everything | short completions spike vs every blitz | restrict the generic hot to current step + hot + checkdown |
| Sticks rule causes sacks | 3rd-and-long sack rate > 12 % | deferral ends at `set + 0.6` s; under pressure the checkdown is always eligible |
| 7-on-7 and 11-on-11 diverge | read tuned in 7-on-7 breaks with a rush | 7-on-7 uses the same steps; only the pass clock (4 s) differs — no separate bar |
| Concept × coverage cell blows past +0.3 EPA over 500+ snaps | an exploit | fix the mechanism (key, route conversion, coverage rule), never add a modifier (09 §10) |

---

## 13. Assumed from other areas

**Assumed from area 1 (formations):** receiver numbering #1/#2/#3 per side outside-in as in rulebook §1; the
concept side `S` maps to the strength call's terms ("to / away from the strength") once strength exists; gun
QB at (−5, 0), under centre at (−1, 0); the 2x2 slots remain A / B / X / Y / RB; concepts like snag, flood and
switch prefer 3x1 / bunch / stack, which area 1 adds — until then they run from 2x2 as written.

**Assumed from area 2 (fronts):** box = defenders within 7 yd of the line and 5 yd of the middle (§2.5) unless
area 2 defines it; "mugged" A-gap players count as rush threats.

**Assumed from area 4 (protection / PA / pressure):** protection sizes 5 (all routes) / 6 (RB in, "half-slide"
or the current centre-help scheme) / 7 / max; the RB's job per concept (block / check-release / route); the
QB is responsible for the unaccounted rusher (hot); the play-action bite model `fake × (1 − play recognition)`;
PA drop times in §4.1 are placeholders until area 4's fake timing lands; simulated pressure makes the threat
count lie (by design).

**Shared names this file owns:** shells `Closed` / `Open` / `Zero`; drops `Quick` / `Rhythm` / `Deep` /
`PlayAction` / `Boot` / `Screen`; read types `HighLow`, `LowHigh`, `OutIn`, `InOut`, `Triangle`, `Iso`,
`Vertical`, `Progression`, `Checkdown`; keys `FLAT`, `CURL`, `HOOK`, `MIKE`, `CB1`, `POST`, `SAFETY_S`, `MAN(r)`;
route names in §3.1.

---

## 14. Data tables (tunable defaults)

| Parameter | Default | Range to tune | Source |
|---|---|---|---|
| Deep defender depth for shell | 10.5 yd | 10–12 | est. (NGS mean safety depth 12.0, 2025) |
| Open shell min lateral | ±4 yd each side | 3–6 | est. |
| p_detect disguise | 0.05 + 0.40 r × (1.3 − 0.6 q) | 0.02–0.5 | est. |
| Side-score weights | 1.0 / 0.8 / 0.6 / 0.5 / 0.4 | ±50 % | est. |
| Side noise σ | 0.2 + 0.6 (1 − r_presnap) | | est. |
| Zero check chance | 0.30 + 0.60 r | | est. |
| Press alert chance | 0.20 + 0.50 r | | est. |
| Re-ID lag | 0.15 + 0.35 (1 − r_rec) s | | est. (06 §10.1 proposed 0.25 + 0.35 (1 − d) from snap) |
| Re-ID trigger displacement | 3 yd | 2–4 | est. |
| Never re-ID | 0.10 (1 − r_rec) | | est. |
| Receiver classifier time | 0.7 s / 5 yd; re-check 1.2 s | | rulebook §2 release read |
| Classifier heading / gap | 35° / 1.5 m | | 03 §7.2 |
| QB lag | 2 + 8 (1 − r_prog) ticks | | est. (defenders: 3 + 10 (1 − ant)) |
| High-low sink / squat | s ≥ 0.55 or v_down > 1.5 / s ≤ 0.30 and v_down ≤ 0.5 and within 4 yd | | est. |
| Horizontal widen / stay | u ≥ 0.55 or v_out > 1.0 / u ≤ 0.35 and v_out ≤ 0.3 | | est. |
| Vertical: safety lean | 2 yd or 1.0 m/s | | est. |
| Anticipation lead | 0.30 r s | 0.2–0.4 | est. |
| Step time | 0.55 − 0.25 r s | | today |
| Step switch | 0.30 − 0.15 r s | | est. |
| Max steps | 2 + round(2 r) | | est. |
| Checkdown gate | 0.9 + 0.4 tend_deep − 0.3 pressure s after set | 0.6–1.4 | est. |
| Veto bar short / medium / deep | 1.2 / 1.4 / 1.6 m | ±0.4 | est. (today 2.8 → 0.9 falling) |
| Aggression on the bar | −0.5 (t − 0.5) m | | est. |
| Set depth quick / rhythm / deep | −6 / −7.5 / −9 yd | | PFF drop bands |
| Set time gun quick / rhythm / deep | 0.45 / 0.95 / 1.35 s | ±0.15 | est. |
| Set time UC quick / rhythm / deep | 0.85 / 1.30 / 1.70 s | ±0.15 | est. |
| Hitch | 1 yd forward, `t_switch` | | coaching consensus |
| Step up | 1.5 yd at 60 % speed | | est. |
| Escape | rusher within 2 yd closing > 2 m/s, 60° lane free of rushers within 3 yd | | est. |
| Scramble chance per 0.1 s | (0.10 + 0.30 t) (0.5 + speed) | | est., tune to 5.5 % |
| Throwaway per tick | 0.06 + 0.3 t × r_dec | | est., tune to 3–5 % |
| Sack escape | 0.05 + 0.20 r_break_sack | | est., tune to 19–21 % sacks / pressure |
| Sticks deferral | 0.35 + 0.45 r_dec, until set + 0.6 s | | est., tune to 3rd-down buckets |
| Routes to the sticks | depth = max(design, to_go + 1), cap design + 3 | | coaching consensus |

---

## 15. Sources

Broad notes (same folder): `03-pass-game.md` (concepts, timing, conversions, protection, targets),
`06-coverage-pressure.md` (shells, disguise rates, rotation types and timing, 10.1 QB shell read),
`09-counters.md` (concept × coverage signs §9.3, family × coverage §9.2), `00-summary.md`.
Sim: `docs/rulebook.md`; `sim/src/passplay.cpp`, `sim/src/coverage.cpp`, `sim/include/footballsim/passplay.h`;
`docs/tuning-eleven.txt`, `docs/tuning-passing.txt`, `docs/tuning-game.txt`; ratings names from
`docs/design/02-people.md`.

Web (this pass, paraphrased):
- https://www.viqtorysports.com/3-5-7-step-drops/ — drop steps tied to route depth: 1-step for routes within
  about 5 yd (ball out before the receiver turns), 3-step for 5–7 yd, hitch for 8+; gun keeps quick timing with a
  1-step.
- https://www.viqtorysports.com/?p=34609 — 1- and 3-step drops from the shotgun.
- https://www.sharpfootballanalysis.com/analysis/how-drop-depth-affects-our-view-of-quarterbacks — SIS drop type
  vs throw depth and pressure (pressure rising from 0/1-step to 5-step drops).
- https://www.4for4.com/2024/preseason/understanding-nfl-next-gen-stats-2024 — NGS definitions (quick pass
  under 2.5 s, in rhythm 2.5–4, extended 4+; expected completion uses target depth).
- https://ftnfantasy.com/nfl/bo-nix-leads-nfl-in-failed-completions-2024 — failed completion rate 26.9 % (2024).
- https://www.pff.com/news/nfl-deep-ball-analysis-more-efficient — deep share under 12 %, deep completion 39.6 %,
  deep crossers 54.9 % (2025).
- https://www.pff.com/news/nfl-top-offenses-third-down-2024 — 3rd-and-11+ 16.4 % (2024).
- https://www.sharpfootballanalysis.com/analysis/nfl-teams-throw-past-sticks-third-down/ — throws past the sticks
  convert more; 3rd-down buckets.
- https://www.pff.com/news/nfl-data-study-components-quarterback-play-scrambling — scrambling as a QB component
  (yards per scramble about 7–8 for good scramblers).
- https://www.cbssports.com/nfl/news/nfl-qbs-scrambling-at-a-historical-rate-commanders-rookie-jayden-daniels-making-impact-in-running-game
  — scramble rate rising (early-2024 sample).
- https://www.pff.com/news/nfl-top-quarterbacks-time-to-throw-2024 — time-to-throw splits under / over 2.5 s.
- Coaching rules for stick, snag, Y-option, seam reads, smash, mills, yankee: the clinic and glossary links in
  `03-pass-game.md` §15 (Throw Deep Publishing glossary, Weekly Spiral, Emory Wilhite on Y-stick, the Patriots
  option-route explainer).

**Not found publicly (estimates in this file):** completion by depth for 0–9 and 10–19 in 2024; the 3rd-down
distance mix by bucket; league throwaway rate; league yards per scramble; all set times and ball-out windows;
all trigger thresholds and rating formulas (sim choices to tune against §10).
