# 11 · Deep pass, area 2: fronts, gap fits and the run-blocking engine

Written 2026-11-17 for the play sim (`docs/rulebook.md` §§2, 16, 17, 18; `sim/src/passplay.cpp`,
`sim/src/drill.cpp`). Builds on the broad notes [05-defence-fronts](05-defence-fronts.md),
[02-run-game](02-run-game.md) and [09-counters](09-counters.md) §2 / §9.1. Read only; nothing in the sim
or rulebook has changed. Every number is a default to tune. **Source tags:** *R* = real-world source
(listed at the end), *C* = coaching-standard (clinic material, common to most rooms), *est* = my
estimate, *sim* = how the code does it today.

---

## 0. Summary

1. **Why runs are stuffed 9.6% (NFL 15–20%)** (`docs/tuning-running.txt`, all ratings 75): the
   defence has no assigned gaps (box players take the *nearest* gap), the DL have no gap at all, nobody
   is unblocked by design (the backside DE is held by a man-protection pair), the four OL-DL pairs are
   fixed man blocks, a DL who wins goes at the back "straight" and lands on the wrong side of the play,
   and the back reads "most room" instead of a key. Yards before contact are 2.67 (NFL ~1.5). Yards a
   carry (4.50) are already on target. So this fix moves **where** yards are lost or gained, not how
   many are gained overall.
2. **The design** has three layers, each data on top of one shared mechanism:
   - **Front:** a named table of slots → technique, depth, stance, gap (or two gaps), set to the strength
     call from area 1. Eight fronts: even, over, under, tite, mint, bear, okie (odd 3-4), wide-9.
   - **Fit:** the front's gaps plus the coverage shell's run roles (force, alley, cutback, the plus-one
     from a rotated safety), with spill or box as a team setting. Every run gap has exactly one owner, or
     is a named **bubble** with a late owner.
   - **Run-blocking engine:** at the snap each blocker is classified covered / uncovered against the
     *actual* DL positions, then the concept's rule list resolves him to a **named block type** (base,
     reach, scoop, down, double/combo, climb, pull-kick, pull-log, wrap, trap, arc, insert, cut-off,
     block-back, lead, pass-set/ride). Each block type has its own resolution roll and timings. The DL's
     win roll (rulebook §16) becomes a per-block-type table. The back's read is a **key** plus patience,
     not "most room" alone.
3. **The run concepts are data:** aiming point, depth, mesh time, read key, cut rules, rule list per
   blocker, who is left unblocked, failure points. Ten concepts: inside zone, outside zone, split zone,
   duo, power, counter, trap, iso, toss (pin-and-pull), draw.
4. **Targets:** stuffs (≤ 0 yd) 15–17% vs even / over / under in sub personnel, ~23–24% vs bear,
   ~22% vs run blitz; yards before / after contact ~1.5 / ~2.9; YPC 4.4–4.5 vs even / under in sub
   (the sim's 11-personnel world); DL run-stop win rate ~30%; explosive (10+) 9–13%.
5. **Build order** starts with **assigned gaps for the existing even front plus the existing inside
   zone** (step 1: no new blocking, no new personnel), then the covered/uncovered resolver with combos
   (step 2), the back's key read (step 3), more fronts and slants (step 4), outside zone with "reached"
   (step 5), duo and two-gap (step 6), TE / H blocks (step 7, needs area 1), pullers (step 8) and draw
   (step 9). Every step has a test and a target.

---

## 1. Interfaces

### 1.1 What this area needs from the others

| From | Item | Used for |
|---|---|---|
| Area 1 | Offensive formation: each eligible player's (x, y), which players are **attached** (TE inline, wing within 2 yd of the EMOL), backs' depth and offset, under centre / gun / pistol | blocker list, gap count, EMOL, aiming points |
| Area 1 | **Strength call** `strength ∈ {+1, −1}` (+1 = offense's left, the sim's +y) and the rule used (TE side → field → back side → defensive call) | which way each front is set |
| Area 1 | Defensive package and the player in each front slot (DL1..DL5, Sam / Mike / Will, nickel, safeties) | who plays each technique |
| Area 1 | LB and secondary alignment adjustments to formation (apex width, walk-ups, rotation side) | final pre-snap spots; this area gives only the front's **default** LB spots |
| Area 3 | Coverage call and **shell family** (single-high rotated, single-high man, two-high zone, quarters, two-man, zero) and which safety rotates where | force / alley / cutback owners and the plus-one |
| Area 4 | Blitzers and their gaps, simulated pressure (a DL who drops), run stunts | gap exchanges (§4.6) and who owns a gap |
| Area 4 | Protection rules | the draw's pass set (§8.10) |

### 1.2 What this area gives

| To | Item |
|---|---|
| Sim (defence) | per defender a `RunFit { gap, side, twoGap, role, technique, depth, stance, spillOrBox }` |
| Sim (offence) | per blocker a `BlockAssignment { type, target, partner, releaseRule, landmark }`, recomputed only where the rule says (§6.3) |
| Sim (back) | per concept `{ aim, depth, mesh, track, readKey, cuts, press }` |
| Area 3 | which coverage defenders have a run job and their read lag (proposal in §4.4) |
| Area 4 | the gap each DL vacates on a slant / stunt; who replaces |
| Logs / tuning | front name, box count, light box flag, stuff cause (§10.3), concept, YBC / YAC |

### 1.3 Assumed from area 1 (until its file lands)
- TE inline at y = s × 4.6 (1.5 yd split off the tackle at 3.1), x = −0.8. Wing at (−1.2, s × 5.6).
- Under-centre QB at (−1, 0); under-centre RB at (−7, 0); pistol QB (−4, 0), RB (−7, 0); gun as today
  (QB −5, 0; RB −5, ∓1.5). FB / H at (−4.5, 0) or offset (−4.5, ±1.5).
- Strength: TE side; with no TE or two TEs, the field side; with no hash yet (rulebook §1), the
  defence's **lean** (the existing 50/50 roll). The back's side breaks a tie only on a "back" call.
- Defensive packages: base 4-3 (4 DL, 3 LB, 4 DB), 3-4 base (3 DL, 4 LB), nickel 4-2-5, dime 4-1-6
  (the sim's current one: DE DT DT DE + D4 Mike + D0–D3, D5, D6).

### 1.4 Assumed from area 3 / area 4
- Shell family names as in §4.1. Rotation timing: a spinning safety starts at the snap.
- A blitzer owns the gap his path goes through (rulebook §10 already: "a blitzer runs to his gap").

---

## 2. Coordinates, gaps and techniques

### 2.1 Conventions (the sim's)
- x = yards downfield from the line (negative = backfield); y = yards across, **+ = the offense's left**.
  Code is in metres (`kMetresPerYard` = 0.9144). All tables below are yards.
- **s** = strength side (+1 or −1). **p** = play side of a run (+1 left, −1 right): sign of the aim.
- Writing "y = s × 2.0" means 2.0 yd from the centre toward strength.
- OL today: x −0.7, y 0 / ±1.5 / ±3.1 (code: −0.6 m; 0, ±1.4, ±2.8 m).

### 2.2 Gaps (area 2 owns the names)

| Gap | Between | Centre y (no TE that side) | Centre y (TE that side) |
|---|---|---|---|
| A | C and G | ±0.75 | ±0.75 |
| B | G and T | ±2.3 | ±2.3 |
| C | T and TE (or outside T) | ±3.9 | ±3.85 |
| D | outside TE / wing | — | ±5.4 (±6.4 with a wing: "E", treated as D+contain) |

- **Strong / weak:** A_S, B_S, C_S, D_S on the strength side; A_W, B_W, C_W on the weak side.
- **Play side / back side:** the same gaps named relative to p, used by the blocking and the back:
  PS-A, PS-B, PS-C, PS-D, BS-A, BS-B, BS-C.
- **Gap count:** 6 with no TE (2x2, 3x1 with no TE); 7 with one TE; 8 with two. A QB read adds +1
  (the QB is a runner). A FB or H adds a blocker, not a gap.
- Change from today (sim): gap centres 0.75 / 2.2 / 3.6 → **0.75 / 2.3 / 3.9** (the old C centre sat
  inside the DE at 4.3).

### 2.3 Technique table (area 2 owns the numbers)

Stance depth x is the down hand / front foot. "Shade" = one shoulder (~0.45–0.5 yd) off the blocker's
centre. One-gap gap is the default; a two-gap player (§5) owns both gaps listed.

| Tech | Where | y (no TE) | y (TE that side) | x (one-gap) | x (two-gap / read) | One-gap gap | Two-gap |
|---|---|---|---|---|---|---|---|
| 0 | head-up C | 0 | 0 | 0.8 | 1.1 | A to the call side | A_S + A_W |
| 1 (shade) | C's shoulder | ±0.5 | ±0.5 | 0.7 | — | A his side | — |
| 2i | G's inside shoulder | ±1.15 | ±1.15 | 0.7 | — | A his side | — |
| 2 | head-up G | ±1.5 | ±1.5 | 0.8 | 1.0 | B (call) | A + B |
| 3 | G's outside shoulder | ±2.0 | ±2.0 | 0.7 | — | B | — |
| 4i | T's inside shoulder | ±2.7 | ±2.7 | 0.8 | 1.0 | B | (B + "squeeze C") |
| 4 | head-up T | ±3.1 | ±3.1 | 0.8 | 1.0 | C (call) | B + C |
| 5 | T's outside shoulder | ±3.65 | ±3.65 | 0.8 | — | C | — |
| ghost 7 / wide 5 | no TE: 1.2 outside T | ±4.3 | — | 0.8 | — | C + contain | — |
| 6i / 7 | TE's inside shoulder | — | ±4.2 | 0.8 | — | C | — |
| 6 | head-up TE | — | ±4.6 | 1.0 | 1.1 | D (call) | C + D |
| 9 | TE's outside shoulder | ±5.1 (as if a TE) | ±5.1 | 1.0 (stand-up) | — | D + contain | — |
| wide 9 | 1.5–2 yd outside the last man | ±6.0 | ±6.3 | 1.2, body angled 30° in | — | D / C + contain, rush first | — |

Sources: 05 §1.1 (R/C); y values *est* from shoulder width; depths C/est. **Today:** DTs at ±0.87
(between 1 and 2i), DEs at ±4.27 (ghost 7), x 0.77.

**Linebacker techniques** (area 1 adjusts to formation; these are the front's defaults):

| LB tech | y | x | Note |
|---|---|---|---|
| 0 / 10 (stack C, or C's shoulder) | 0 / ±0.5 | 5.0 | Mike in a 1-LB box (sim today: (5, 0)) |
| 20 / 30 (stack G / G's outside) | ±1.5 / ±2.0 | 4.5 | two-LB boxes |
| 40 (stack T) | ±3.1 | 4.5 | bear |
| 50 (outside T) | ±3.8 | 4.5 | over Will |
| 60 / Sam apex | TE ±4.6, or halfway T–#2 | 4.0–5.0 | Sam over TE; apex is area 1's |
| mug (A gap) | ±0.75 | 1.5 | pressure looks (area 4) |

---

## 3. Front library

### 3.1 Data shape

```jsonc
{ "id": "over", "family": "even", "setTo": "strength",       // strength | weak | field | back | call
  "needs": { "dl": 4, "onBall": 4, "offBall": 2 },            // minimum bodies; else not callable
  "slots": [ // role, tech, side (S/W), stance, gap, twoGap
    { "slot": "E_S", "tech": "5",  "side": "S", "stance": "hand", "gap": "C_S" },
    { "slot": "T_S", "tech": "3",  "side": "S", "stance": "hand", "gap": "B_S" },
    { "slot": "T_W", "tech": "1",  "side": "W", "stance": "hand", "gap": "A_W" },
    { "slot": "E_W", "tech": "5",  "side": "W", "stance": "hand", "gap": "C_W" },
    { "slot": "MIKE", "lbTech": "10", "side": "S", "gap": "A_S" },
    { "slot": "WILL", "lbTech": "50", "side": "W", "gap": "B_W" } ],
  "openGaps": ["D_S"],              // left for the coverage (Sam / apex / rotated safety)
  "tags": { "spacing": "even", "bGapsClosedByDL": 1 } }
```

`setTo` is read against the strength call from area 1. "Mirror" means swap S and W. With no TE the
same front works; techniques that need a TE fall back by the table in §2.3 (6i/7 → ghost 7, 9 → 9 as
if a TE).

### 3.2 The fronts (strength = S; one-gap unless marked)

| Front | E_S | T_S / N | T_W | E_W | Off-ball (default) | DL-closed gaps | Open (bubbles) |
|---|---|---|---|---|---|---|---|
| **Even** (sim today) | 5 / ghost 7: C_S | 2i: A_S | 2i: A_W | 5 / ghost 7: C_W | Mike 0 (1-LB) or Mike 20_S + Will 20_W | A_S A_W C_S C_W | B_S B_W (+D_S with TE) |
| **Even-3** (both 3-tech, "wide") | 5: C_S | 3: B_S | 3: B_W | 5: C_W | Mike 0 / two 10s | B_S B_W C_S C_W | A_S A_W |
| **Over** | 5 (7 with TE): C_S | 3: B_S | 1: A_W | 5: C_W | Mike 10_S: A_S; Will 50_W: B_W; Sam (if base) 60/apex: D_S | A_W B_S C_S C_W | A_S B_W D_S |
| **Under** | Sam on the ball at 9 (TE) / 5: C_S then D_S | 1: A_S | 3: B_W | wide 5 / ghost 7: C_W | Mike 30_S: B_S; Will 10_W: A_W | A_S B_W C_S C_W (+D_S) | B_S A_W |
| **Tite** (odd, 4i-0-4i) | 7 (TE) / 5: C_S | N 0: two-gap A_S+A_W (or one-gap A to call) | 4i_W: B_W; 4i_S: B_S | 5 / ghost 7: C_W | two ILBs 30s: free / fold (fill the A the nose doesn't take, then C) | A A B B C C | D_S (to the apex / safety) |
| **Mint** (tite in nickel) | edge / OLB at 5 or 7: C_S | N 0 (A_S+A_W two-gap, read) | 4i both: B_S B_W | E_W 5: C_W | Mike 0–10 free; nickel apex: D_S / force | same as tite | D_S |
| **Bear** (46 look) | Sam / OLB at 9 (TE) or 5: C_S → D_S | N 0: A (call) or two-gap | 3_S: B_S; 3_W: B_W | 5: C_W | Mike 0, Will 40_W (C_W help); SS rotated to 40_S / C_S | A B B C C (+D_S) | one A (Mike) |
| **Okie (odd 3-4, two-gap)** | OLB 9/7: C_S/D_S + contain | N 0: two-gap A_S+A_W | DE 4 (head-up T) two-gap B_W+C_W; DE_S 4: B_S+C_S | OLB 9/7_W: contain | ILBs 20s/30s: free, flow and fill | all, by control | none until a DL is beaten |
| **Wide-9** | wide 9: D/C + contain, rush first | 3: B_S | 1: A_W | wide 9: C_W + contain | Mike 10_S: A_S; Will 30_W: B_W; Sam/apex: C_S (fold) | A_W B_S + edges | C_S C_W behind the edges (LBs fold) |

Notes:
- **Bear** needs five on the ball (three interior + two edges). In a 4-DL package the fifth is a LB
  walked to the 9 (strength) or the nose comes from a DE sliding to 0 and a LB to 5 weak. Not callable
  from the dime (sim today) unless a safety walks down (area 1 decides).
- **Mint / tite** in the current 4-DL package: the two DTs play 4i, a DE slides to 0 (nose), the other
  DE plays 5 weak, and the strong C/D goes to the apex (nickel) walked to 7/9 depth 2.5.
- **Okie** two-gap DL: alignment x 1.0–1.1 (off the ball to read).
- Default x for off-ball LBs: 4.5 (two LBs), 5.0 (one LB). A shooter (rulebook §2 *shoots gaps*) may
  align 0.5 yd tighter.

### 3.3 Setting the front to strength (who moves where)

| Front | setTo default | With no TE (2x2) | 3x1 / trips (no TE) | Two TEs |
|---|---|---|---|---|
| Even / Even-3 | symmetric; Mike shades 0.5 to strength | same | same | same |
| Over | strength (3-tech to the TE) | to the field / lean | to the **back's side** (the run strength) | to the call side |
| Under | strength (3-tech away from the TE) | to the field / lean | **away** from the back's side | call side |
| Tite / Mint | symmetric; nose's one-gap A to strength; apex to the trips side | lean | trips | both edges 7 |
| Bear | symmetric interior; Sam / SS to the TE | lean | trips | both edges at 6/9 |
| Okie | symmetric | same | same | same |
| Wide-9 | 3-tech to the TE | lean | back's side | 3 to call |

Two clear football reasons drive the over/under split: over puts the 3-tech (the penetrator) where the
offense can most easily run power at it (09 §2.2: power vs over 4.28 vs 3.52 vs under, PFF 2016–21), so
defences set it to the side the offense wants to run; under puts it away from the TE so the TE can't
down-block it. The "back's side" rule for no-TE sets is *C/est* (offset-back side = run strength).

### 3.4 Front call (with the coverage)
Per 05 §5.1 (unchanged): front weight = `frontMenu[package][front]` × situation × compatibility. Add:
- **Personnel gate:** a front is callable only if the package fills `needs`.
- **Shell compatibility multipliers** (est): two-high (C2, C4, Palms, 2-Man) × tite / mint 1.5, bear
  0.3; single-high rotated (C3, C3 Match, C1) × over / under 1.2, bear 1.3 on short yardage; Cover 0 and
  fire zone use the front their blitz paths were written for (area 4).
- **Movement:** with the front, roll `slantRate` (§5.4).

---

## 4. Gap assignment and run-fit roles

### 4.1 Shell families (mapped onto the sim's ten calls)

| Family | Sim calls | Plus-one in the box? | Force (each side) | Alley | Cutback |
|---|---|---|---|---|---|
| **1H-R** single-high, safety rotated down | Cover 3, 3 Match, fire zone | yes: the rotated safety (D6 today, at (9, −6)) | curl-flat / sky player (D2 / D3 today) | rotated safety on his side; post safety (D5) late on the other | post safety (deep, late) + backside LB |
| **1H-M** single-high man | Cover 1, Cover 1 robber | robber (D6) as alley; Mike (man on the back) as a gap | EMOL (contain), then the man defender whose receiver blocks him | robber | free safety (late) |
| **2H-Z** two-high zone | Cover 2, Tampa 2 | no | hard-flat corner (cloud) | hook-curl (nickel) inside-out, then the half safety (late) | backside hook / half safety |
| **2H-Q** quarters | Cover 4, Palms | no, but the safeties are run-first | apex (nickel) | **quarters safety** (fast) | backside quarters safety |
| **2H-M** two-man | 2-Man | no | EMOL | half safety (late) | none until the backside half safety |
| **0** zero | Cover 0 | everyone has a gap | blitzing edge | none | none |

Sources: 05 §3.2 (R/C), rulebook §3 for the sim's spots.

### 4.2 The assignment rule (replaces "nearest gap", rulebook §17)

Run at the snap, once per play, in this order:
1. **Front slots** take their gaps from §3.2 (DL and on-ball edges; LBs if the front names them).
2. **Blitzers** own their blitz gap (area 4). If a blitzer's gap is already a DL's, that DL **exchanges**
   one gap away from the blitzer (a slant of one, §5.4) — the blitz path wins.
3. **Box players without a front gap** (Mike in a one-LB box, hook / middle-hole / Tampa Mike / robber /
   man-on-the-back, a rotated safety) take the **open gaps** in this order: the open gap to the call side
   nearest the ball first, then outward; each player takes the open gap closest to his spot (cost =
   |y − gap y| + 0.5 × (x − 4) for depth), cheapest pairs first. Ties go to strength.
4. **Coverage run roles** (force, alley, cutback) from §4.1 for each side; these players own no gap.
5. **Check soundness:** any gap with no owner is a **bubble**. A bubble is assigned to the **alley**
   player on its side (late owner: he fills it after his run-read lag, §4.4). If that side has no alley
   (2-Man, Cover 0, fire zone weak side), the bubble stays empty: that is the defence's designed weakness.
6. **Log the box count:** defenders at the snap with x ≤ 7 and |y| ≤ (outermost OL / TE |y|) + 2.0
   (2x2 no TE: |y| ≤ 5.1). Light box = ≤ 6.

Area-1 note: the sim's Cover 3 rotated safety sits at y −6, just outside the 5.1 box limit; with area
1's alignment rules he should rotate to y ≈ s' × 4.0 (s' = rotation side), x 7–8, so he counts.

### 4.3 Worked: the even front (sim today) × every sim call (build step 1)

Defence: DE (+4.3), DT (+0.87 → 1.15), DT (−1.15), DE (−4.3); D4 Mike (5, 0). Gaps 6 (no TE).
"L" = +y (offense's left), "R" = −y. Lean side = λ.

| Call | A_L | A_R | B_L | B_R | C_L | C_R | Force L / R | Alley | Cutback | Box |
|---|---|---|---|---|---|---|---|---|---|---|
| Cover 3 / 3 Match | DT | DT | Mike | D6 (rotated, R) | DE | DE | D2 / D3 (curl-flat) | D6 R; D5 L (late) | D5 | 6 (with D6 at y −4) |
| Fire zone | DT→B exchange if Mike's blitz A is his side | DT | Mike (blitz A, λ) → B_λ goes to D6 | D6 | DE | DE | D2 / D3 | D5 (late) | none fast | 6 |
| Cover 1 | DT | DT | Mike (man on RB: takes B to the back's side; flips with the back's offset) | D6 robber (other B) | DE | DE | DE contain, then D2/D3 when their man blocks | D6 | D5 | 6 |
| Cover 1 robber blitz | DT | DT | Mike | D6 (blitz at y 2.5 × −λ) | DE | DE | DE, then D2/D3 | none fast; D5 late | D5 | 6 |
| Cover 2 | DT | DT | Mike (to λ) | **bubble** → D3 / D2 hook-curl on that side | DE | DE | D0 / D1 hard flat | hook-curl (D2 / D3), then half safety | half safety | 5 |
| Tampa 2 | as Cover 2; Mike bails later (Tampa lag) | | | | | | D0 / D1 | as C2 | as C2 | 5 |
| Cover 4 / Palms | DT | DT | Mike (to λ) | **bubble** → quarters safety (D5/D6) on that side | DE | DE | D2 / D3 apex | quarters safety each side | backside quarters safety | 5 |
| 2-Man | DT | DT | Mike (back's side) | **bubble, no owner** | DE | DE | DE contain | half safety (late) | — | 5 |
| Cover 0 | DT (exchange to B if D5's A is his side) | DT | D5 blitz A_λ → DT_λ to B_λ | Mike (man on RB) fills B on the other side | DE | DE (D6 off the edge at y 5.5 on −λ is contain / force outside him) | DE_λ / D6 | none | none | 7 |

That table is the first thing to build (§11, step 1): it changes only who owns which gap and how the
safety roles fill, and makes the sim's existing even front sound or knowingly unsound by call.

### 4.4 Run-read lag changes (proposal to area 3; rulebook §2 table)
- **Quarters / palms safety:** today 0.8 + 0.5 × (1 − pr) (pass first). Real quarters safeties are the
  run-first alley players, keyed on #2: if #2 blocks or releases inside flat, he reads run at
  **0.45 + 0.3 × (1 − pr)**; otherwise the old lag (R: 05 §3.2, MatchQuarters).
- **Rotating / spinning safety** (two-high shown, one-high played): starts toward his rotation spot at
  the snap at 60% speed (the "jog", 05 §5.8), reads run with the deep-half lag.
- **DL:** no read lag for one-gap (they play the blocker's helmet); two-gap DL read the ball after
  0.25 s (§5.2).

### 4.5 Fit behaviours (what each role does once he has read run)

| Role | Before the back commits | Commit trigger | After |
|---|---|---|---|
| **One-gap DL** | attack his gap through the blocker's half on that side (block-type roll, §6.5) | — | win = into the back's track (§6.7); lose = the block's outcome |
| **Gap LB / box player** (one-gap) | downhill to his gap, x = +1 (stays home) or −1 (shooter, today's rule), y = gap centre | back within 1.5 yd of his gap laterally, or back across the line (today) | pursuit (rulebook §18) |
| **Fast-flow LB** (vs outside zone: the playside LB) | shuffle playside at x 2.5–3.5, over the top of the reach blocks, staying 1 yd inside the force | back plants (lateral speed drops below 50%) | downhill on the cut |
| **Free / fold LB** (two-gap fronts, tite ILBs) | read the back's track 0.2 s, then fill the first open gap on that side | the back's track crosses a gap | fill it |
| **Cutback** (backside LB) | shuffle, hold the backside gap he owns (BS-A or BS-B) | the back passes the centre line toward the play side **and** x > 0, or 1.0 s | pursue inside-out, never past the ball (no over-run, §9.3) |
| **Force** | squeeze to 1 yd outside the outermost blocker, x 1–2, outside arm free | ball outside the last blocker | turn it in; never be kicked or reached inside the ball |
| **Alley** | to a point 1 yd inside the force, 3–4 deep | ball declares a side | fill inside-out between the force and the box |
| **Spill player** (EMOL / LB on a spill call) | attack the kick-out / lead blocker's inside half, low | blocker within 1.5 yd | wrong-arm: closes the hole, ball bounces to force / alley |
| **Box / squeeze player** | take on the blocker with the outside arm free | as above | squeeze the hole 0.5–1.0 yd, ball stays inside to the LBs |
| **Backside DE / EMOL** (unblocked by design) | slow-play: 1 yd inside his spot at x 0, shoulders square (QB threat) | the back hands off and his track is away | chase flat down the line (x 0 to −1) |

Team setting `runFitStyle` = spill | box | mixed (mixed = "spill the first puller, box the second", the
common NFL default; R: 02 §9). A spill team's EMOL spills; its playside LB boxes the wrap.

### 4.6 Gap exchanges (blitz, slant, puller)
- **Blitzer through a DL's gap:** the DL shifts one gap away (outside if possible).
- **Slant / angle:** the DL's gap shifts one in the slant direction; the LB whose gap the DL slanted
  *into* **replaces** the gap the DL left (one gap back), 0.15 s late (05 §5.5).
- **Puller:** the defender across from a pulling lineman (or the backside LB) follows the pull: the
  backside LB's gap becomes "replace the puller's vacated gap" after his read lag + 0.15 s; a LB with
  high play recognition reads the pull (§8.5 follow chance).

### 4.7 Fit tables for the other fronts (generic slots)

Slots: **Sam / Mike / Will** (LBs), **N** (nickel / apex), **RS** (rotated safety), **FS** (post),
**SS/FS 2H** (two-high safeties), **CB**. One-high = 1H-R unless noted; two-high = 2H-Q unless noted.
11 personnel with one TE to strength (7 gaps); with no TE, drop D_S.

| Front | Shell | A_S | A_W | B_S | B_W | C_S | C_W | D_S | Force S / W | Alley | Cutback |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Over (4-2-5) | 1H-R | Mike | T_W(1) | T_S(3) | Will | E_S | E_W | RS (to strength) | N / CB-or-curl-flat W | FS late | Will / FS |
| Over (4-2-5) | 2H-Q | Mike | T_W | T_S | Will | E_S | E_W | **bubble → SS (alley)** | N / N_W | SS / FS | backside safety |
| Under (4-2-5) | 1H-R | T_S(1) | Will | Mike | T_W(3) | E_S | E_W | RS | RS→N S / N W | FS | Will |
| Under | 2H-Q | T_S | Will | Mike | T_W | E_S | E_W | bubble → SS | N / N | safeties | backside safety |
| Tite (3-4 / 5-man surface) | 2H-Q | N (call side, one-gap) | ILB_W (fold) | 4i_S | 4i_W | Edge_S | Edge_W | apex N or bubble → SS | Edge_S (squeeze) → apex / Edge_W | SS (plus-one late) | ILB_W fallback |
| Tite, two-gap nose | 2H-Q | N | N | 4i | 4i | Edge | Edge | apex | as above | ILBs **free**: one fills, one cuts back | |
| Mint (4-2-5 nickel) | 2H-Q | N (two-gap) | N | 4i_S | 4i_W | OLB_S | E_W | nickel / bubble → SS | nickel / E_W contain | SS | Mike fallback |
| Bear (4-3 + SS) | 1H-R | N or Mike | N or Mike | 3_S | 3_W | Sam/OLB_S | E_W | SS (40 → D) or Sam | Sam / E_W | Will over C_W | FS |
| Bear | 0 / pressure | all gaps by blitz paths | | | | | | | blitzing edges | — | — |
| Okie (two-gap) | 1H-R | N | N | DE_S | DE_W | DE_S | DE_W | OLB_S | OLB_S / OLB_W | RS | ILB backside, FS |
| Wide-9 (4-2-5) | 1H-R | Mike | T_W(1) | T_S(3) | Will (or fold to C_W) | **Sam / apex fold** | **Will fold** | E_S (contain) | E_S / E_W (rush, contain) | RS | FS |

Rules of thumb these tables encode (C): two-high fronts get their seventh fitter late (the safety as
alley or the bubble owner), which is why they stop the run worse by box count but better by spacing
(tite closes both B gaps with DL, so the LB fits are the A and the D); single-high gets an eighth man
early. Bear covers C and both guards, so there is no uncovered interior lineman to combo or pull without
leaving a DL free.

---

## 5. One-gap vs two-gap, and line movement

### 5.1 One-gap technique (default; rulebook §16 roll)
1. **Get-off:** first step at the snap into his gap, aimed at the blocker's half on the gap side.
   Time to contact = physics; a `get_off` rating (design draft, new) shortens his first-step delay:
   delay = 0.10 − 0.08 × get_off s (est), and today's run fire-off (blockers lock from 2.3 m in the
   first 0.35 s) stays.
2. **Roll at hands-lock** by block type (§6.5).
3. **Win:** penetration aims into the back's track (§6.7). **Lose:** the block's outcome (held,
   reached, washed, doubled).
4. **Rush:** a one-gap DL is already rushing; no pass-rush delay.

### 5.2 Two-gap technique (rules)
- **Alignment:** head-up (0, 2, 4, 6), x 1.0–1.1.
- **Read:** 0.00–0.25 s: step and lock out (hands first). He gets no penetration roll in this window.
- **Control roll** at hands-lock: control chance = clamp(0.55 + 0.5 × e_anchor − 0.25 × doubled, 0.15,
  0.9), where e_anchor = 0.5 × (anchor_d − strength_b) + 0.5 × (technique_d − technique_b) (anchor falls
  back to strength until it exists). Sources: 05 §5.4 (est).
  - **Controlled:** the blocker gets **no drive** (today's held DL drives at 45%; a controlled DL is
    at 0 net displacement either way). He counts as occupying **both** of his gaps: in the back's room
    score he is seen at 1× distance for both lanes (not 2× as a blocked man).
  - **Not controlled:** he plays as a held one-gap DL (45% drive), and the gap away from his lean is
    open.
- **Shed:** after the back commits (track within 1.5 yd of one of his gaps, x > −2) he sheds to that
  side after 0.35 + 0.45 × (1 − block_shedding) s (0.35–0.8), chance 0.35 + 0.5 × e_shed (between 5%
  and 75%). No cutback penalty: he sheds to the side the ball is on.
- **Penetration:** × 0.35 of the one-gap chance (he rarely makes a TFL).
- **Pass rush:** starts 0.3 s late (he read first); est 05 §3.1.
- **Who two-gaps:** front slot flag `twoGap` × the scheme's `gapStyle` (one / two / hybrid: only the
  nose). A one-gap scheme calling okie plays it one-gap (by call side).

### 5.3 Why it matters vs combos
A two-gapper beaten by nobody (controlled) "saves" a defender: in okie the ILBs are free, so a six-man
box fits seven gaps. Against a double team he loses control more often (−0.25), which is why duo and IZ
doubles are the answer to a two-gap nose, and why the two-gap nose needs `anchor`.

### 5.4 Slants and angles (line movement at the snap)

| Call | Who moves | Move | Gap change | Who replaces |
|---|---|---|---|---|
| Slant S / slant W | every DL | 1 gap toward S / W, first step at 45° | each gap +1 that way | backside LB replaces the gap the backside DL left (+0.15 s) |
| Pinch | both edges | 1 gap inside (C → B) | C gaps open | the force / apex squeezes to C |
| Angle (one DL) | named DL | 1 gap | that DL's gap | the LB on that side exchanges |
| Loop | a DL | 2 gaps outside | | LB exchange; 0.3 s late |
| Even-to-odd ("walk / solid") | both DTs | 2i → 4i or 3 → 4i, plus the weak DE to 0 if called | closes the B gaps post-snap | LBs to the A gaps |

Rate per front call: `slantRate` (scheme table 05 §4.1: 0.05–0.15; est league 10–20% of early downs).
Effects (05 §5.5, est):
- **Run toward the slant:** defender's edge +0.10 and penetration ×1.4 against **man/gap blocks** (the
  blocker stepped to where the DL was); only +0.04 / ×1.15 against **zone** blocks (zone blocks a gap,
  so it absorbs movement — the reason IZ is "good vs slants", 02 §2a).
- **Run away from the slant:** the backside DL are out of their gaps: cutback lanes gain 1 yd of room;
  the replacing LB is 0.15 s late.
- **Pass:** slants are the run version of a stunt; area 4 owns pass stunts.

---

## 6. The run-blocking engine

### 6.1 Overview (per run play)
1. **At the snap:** list blockers (OL, TE, wing, FB/H) and defenders. Classify (§6.2).
2. **Resolve** each blocker's rule list (from the concept, §8) to a `BlockAssignment` (§6.3).
3. **Each tick:** move blockers toward their landmark / target by block type; lock hands on contact;
   roll once per hands-lock by block type (§6.5); manage combos (§6.6), pulls (§6.8).
4. **Unblocked by design:** list them, with what the concept does about them (read, ignore, out-run).

### 6.2 Covered / uncovered classification
At the snap (positions as they are, so shifts and pre-snap movement count):
- **On-ball defenders:** x ≤ 2.0 yd.
- Each on-ball defender belongs to the **nearest blocker** by |dy| (blockers = OL + attached TE).
- A blocker is **covered** if an on-ball defender is within 0.65 yd of him laterally; **shade** =
  playside if (y_d − y_b) × p > 0.15, backside if < −0.15, else **head-up**.
- **Playside-gap defender:** an on-ball defender between him and the next playside blocker (or, for
  the end blocker, within 1.5 yd outside him).
- **Uncovered:** neither of the above.
- **Second level:** defenders 2.0 < x ≤ 7, |y| ≤ outermost blocker + 1.5, numbered from the play
  side: **PS-LB** (first playside of the centre), **BS-LB**, and the **Mike** (nearest the centre).
- **EMOL:** the outermost on-ball defender each side (who gets kicked, reached, read or logged).

### 6.3 Rule language (resolved per blocker, first match wins)

Each concept gives each position (BST, BSG, C, PSG, PST, PSTE, H/FB) an ordered list:

| Rule token | Matches when | Resolves to |
|---|---|---|
| `covered` | a DL on him (any shade) or in his playside gap | his DL; type from the concept (`base`, `reach`, `zone`) |
| `playsideGap` | a DL in his playside gap | that DL |
| `uncoveredCombo` | uncovered and the next playside blocker is covered head-up / backside shade | `double` with that blocker on that DL, climb target = PS-LB (or BS-LB per call) |
| `scoop` | uncovered, his playside neighbour's DL is playside shaded | `scoop` that DL; neighbour climbs |
| `insideGap` / `gap` | a DL in his inside gap (toward the centre) | `down` |
| `down` | a DL on the next inside blocker | `down` |
| `backer` | — | `climb` to the named LB (PS-LB / Mike / BS-LB) |
| `blockBack` | — | the defender in the backside gap he is protecting (the puller's vacated gap) |
| `cutoff` | — | `cutoff`: step to his playside gap, hinge, block anything crossing it |
| `pin` | DL on him head-up or inside shade | `down` (pin) |
| `pull:kick` / `pull:wrap` / `pull:trap` / `pull:lead` | — | puller with that landmark (§6.8) |
| `arc`, `insert`, `slice`, `lead` | — | H / TE / FB blocks in space (§6.4) |
| `passSet:ride` | — | draw (§8.10) |

**Recompute rule:** zone tokens (`covered`, `uncoveredCombo`, `scoop`, `cutoff`) are **gap** rules:
they re-target to whoever is in the gap at hands-lock (this absorbs slants). Man / gap tokens (`down`,
`pin`, `base`, `pull:*`, `lead`) are **man** rules: the target is fixed at the snap.

### 6.4 Block types: what each does

| Block | Movement / landmark | Typical user |
|---|---|---|
| **base** (drive) | at the DL's near number, drive him straight back | duo, iso, power playside |
| **zone** (IZ covered) | playside step, aim at the DL's playside half, drive | IZ |
| **reach** | lateral bucket step 0.5 yd playside, aim to get the helmet across the DL's playside shoulder | OZ, toss backside of pins |
| **scoop** (overtake) | flat playside, take over a playside-shaded DL from the neighbour, who climbs | OZ, IZ backside |
| **down** (pin) | 45° inside step, helmet on the DL's **near (playside) hip**, seal him inside | power, counter, toss |
| **double / combo** | two blockers hip to hip on one DL, vertical push; one releases (§6.6) | IZ, duo, power (double the 3) |
| **climb** | to the target LB's playside number, x +3 to +5 | all |
| **cutoff / hinge** | flat step to his playside gap, then hinge (turn his back to the line) to stop backside penetration and pursuit | zone and gap backside |
| **block back** | protect the gap a puller left (C on power) | power, counter |
| **pull-kick** | flat pull at x −1.6, landmark the EMOL's inside shoulder, drive him outward | counter (G), power (H/FB), trap (to the first DL past C) |
| **pull-log** | same pull; if the EMOL squeezed, seal him **inside**, ball goes outside | toss, counter vs spill |
| **pull-wrap** | pull, turn up 1 yd outside the down block, block the first LB showing in a 3-yd window | power (G), counter (T or H) |
| **trap** | short pull, kick the unblocked DL from the side | trap |
| **arc** | TE / H releases outside, blocks force or alley in space | zone read, split RPO, toss |
| **insert / slice** | H across behind the line to the backside EMOL (kick / log), or up into a LB | split zone, iso |
| **lead** | FB to the PS-LB through the aiming gap | iso |
| **stalk / crack** | WR on his DB (stalk, today) or inside on the apex / safety (crack) | all / toss crack |
| **pass-set ride** | pass set 0.5 s, then push the rusher the way he is going | draw |

### 6.5 Resolution by block type (replaces the single §16 roll)

Defender edge (as today): **e = 0.5 × (technique_d − technique_b) + 0.5 × (strength_d − strength_b)**
(r = rating / 100). New ratings plug in when they exist (design draft 02-people.md): the blocker's
*run block power / technique / footwork* replace strength / technique / footwork; the defender's
*anchor* (vs base, double, down), *block shedding* (late shed), *get-off* (penetration on reach / slant).
Until then: anchor → strength, block shedding → technique, get-off → speed (est fallbacks).

Outcome probabilities (clamped 2–50% each, held = the rest):

| Block type | Penetration (in the track by the mesh) | Late shed (0.4–1.2 s) | Reached / sealed | Washed (driven 1.5+ yd) | Notes |
|---|---|---|---|---|---|
| base vs head-up | 0.18 + 0.5e | 0.20 + 0.5e | — | 0.10 − 0.3e (out of his gap downfield) | |
| zone (IZ, covered) | 0.20 + 0.5e | 0.20 + 0.5e | — | 0.08 | |
| reach vs backside shade | 0.06 + 0.4e | 0.18 + 0.5e | 0.45 − 0.5e_f | — | e_f = footwork_b − get_off_d edge |
| reach vs head-up | 0.16 + 0.5e | 0.20 + 0.5e | 0.30 − 0.5e_f | — | |
| reach vs playside shade | 0.28 + 0.5e | 0.20 + 0.5e | 0.15 − 0.5e_f | — | the classic OZ TFL (02 §2b) |
| scoop | 0.15 + 0.5e | 0.20 + 0.5e | 0.30 − 0.5e_f | — | backside |
| down (angle) | 0.10 + 0.4e | 0.15 + 0.5e | — | 0.25 − 0.4e (washed inside) | the angle helps the blocker; DL **squeeze** = held 0.5 yd inside |
| cutoff (backside) | 0.16 + 0.5e | 0.25 + 0.5e (chases from behind) | — | — | backside penetration is a big stuff source |
| block back (C on a backside 1 / 2i) | 0.28 + 0.5e | 0.20 + 0.5e | — | — | the classic power TFL (02 §4a) |
| double / combo (before release) | 0.04 + 0.25e2 ("split") | — | — | 0.35 − 0.5e2 (driven 1.5–2.5 yd) | e2 below; see §6.6 |
| single after the combo release | 0.05 + 0.3e | 0.12 + 0.5e | — | — | the remaining blocker has leverage |
| pull-kick vs EMOL | — | — | kicked 0.50 − 0.5e_k | — | see §6.8 for the full table |

Sources: shapes C; numbers **est**, chosen so that at even ratings the DL's mix stays near the
ESPN run-stop win rate (~30%, rulebook §16) once doubles (fewer wins) and reaches (more wins) are
averaged by concept. **Two-gap** DL use §5.2 instead. **Slant** adjustments from §5.4 add to e.

### 6.6 Double teams and combos (timed climb)
- **Double edge:** e2 = (anchor_d) − mean(strength of both blockers) + 0.5 × (technique_d − mean
  technique) − 0.15 (two bodies). So an average DL is about −0.15 against an average double.
- **DL under a double:** split (penetration) 0.04 + 0.25 × e2 (≈0% at even, up to ~12% for an elite
  anchor); **driven** 0.35 − 0.5 × e2 (moved 1.5–2.5 yd back at 0.8 m/s while both are on); else he
  **holds** (no ground either way). A two-gapper's control chance drops 0.25.
- **Release (who climbs and when):** the release window opens once the DL is **controlled** (both
  blockers linked for 0.25 s) and no earlier than **0.30 s**. Then each tick:
  - the climber releases when the target LB is within **2.0 yd** of the combo's playside landmark
    (IZ, OZ) or **1.5 yd** (duo), **or** the LB has "declared" (moved 0.5 yd laterally or downhill);
  - forced release at **0.60 s** (IZ), **0.50 s** (OZ), **0.90 s** (duo, power double on the 3);
  - **who climbs:** LB flowing playside over the top → the playside blocker climbs; LB filling inside /
    backside → the backside blocker climbs; LB sitting → the backside blocker climbs at the forced time.
- **Combo timing skill:** the climb trigger is seen with the blocker's anticipation lag (rulebook §16:
  3 + 9 × (1 − anticipation) ticks). Early-release error: with chance 0.10 × (1 − anticipation) he
  leaves at 0.15–0.25 s, before control → the DL gets a fresh single roll at e + 0.15 (he splits).
  Late: the LB is unblocked to the fit.
- **Climb success:** the climber "walls" the LB if he reaches him within 1.15 m on the ball side
  (today's walled-off rule and shed roll, rulebook §17; a lineman wall uses hold 0.6 instead of the
  stalk's 0.45).
- Sources: C (coaching consensus: the LB's movement triggers the climb, not a count; control the down
  defender first; leaving early lets the DL split: USA Football, Xs&Os Labs, Football Nation USA);
  timings est.

### 6.7 Penetration lands in the track (fix for rulebook §20)
A DL (or LB) who wins penetration:
- **Before the handoff:** aims at the **mesh point** (the back's spot at handoff, predicted from the
  concept's mesh time and track), not at the back's current spot. Arriving there before the ball =
  he disrupts the mesh: the back must bend around him (−1.5 yd lateral) or is tackled.
- **After the handoff:** pursuit intercept on the carrier with lead 0.3 s (rulebook §18).
- A penetrator more than 3.0 yd from the track at the moment he is free is "wrong side": he chases.
  This geometric rule is what makes **the DL's gap matter** (the play-side 3-tech kills IZ; a backside
  2i who beats the block-back kills power).

### 6.8 Pullers, kick vs log, wrap, trap

**Path:** first step flat (open hip), path at x = −1.6 (0.9 yd behind the line's heels), speed 0.85 ×
top until 1 yd before the turn-up point, then square up. Est (no public tracking timings found).
Landmarks:

| Puller | Landmark | Time to reach it at average speed (est) |
|---|---|---|
| Kick (G on counter, FB on power) | EMOL's inside shoulder (y_EMOL − p × 0.4), x = 0 | 0.9–1.2 s for a guard over 4–5 yd |
| Wrap (G on power, T on counter) | turn up 1 yd outside the last down block, then first LB in a 3-yd window | 1.1–1.4 s |
| Trap (G) | the first DL past the centre on the play side, his near hip | 0.5–0.7 s |
| Lead (FB on iso) | PS-LB's inside number through the aiming gap | 0.9–1.1 s from 4.5 yd deep |

**Kick vs log** (decided when the puller is within 2 yd of the EMOL; R/C: "see his inside number:
kick; see his outside number: log", coaching documents; Football Nation USA):
- EMOL has **squeezed** (his y × p < the last down-blocker's y × p + 1.0) **or** he is **spilling**
  (attacking the puller's inside half) → **log**: block him inward; the back's aim shifts **outside**
  the log (+2.5 yd).
- Otherwise → **kick**: drive him outward; the hole is inside the kick.

**Kick contest:** e_k = 0.5 × (technique_E − technique_P) + 0.5 × (strength_E − strength_P) − 0.10
(the puller's momentum). Defender technique choice from the fit call (spill / box):

| EMOL technique | Kicked (hole as designed) | Stalemate (hole 1 yd narrower) | EMOL wins |
|---|---|---|---|
| Box (outside arm free) | 0.55 − 0.5e_k | 0.30 | rest: squeezes, hole closed 1.5 yd; ball must go inside to the LBs |
| Spill (wrong-arm) | logged automatically if he got inside; else 0.45 − 0.5e_k | 0.20 | rest: puller stopped at the line (a "pile"); the wrap is blocked by the pile; **ball bounces** outside → force / alley |

**Wrap:** the wrap blocker walls the first LB in his window (lineman wall, hold 0.6). If no LB shows
in 0.4 s after he turns up, he climbs to the alley player.

**Trap read:** the trapped DL feels no block. He **squeezes / wrong-arms** (closes inside, meets the
trapper at the line) with chance 0.25 + 0.5 × play_recognition − 0.3 × shoots_gaps (tendency);
otherwise he is 1–2 yd upfield and the trap has e − 0.20 on him (an easy kick). Squeezed trap = 45%
stuff (est).

**The vacated gap:** the puller's gap is covered by the block-back (power) or the hinge (counter);
any DL in it at the snap who is not blocked is a free penetrator into the back's track (the main gap-run
stuff, 02 §4a).

### 6.9 Who is unblocked by design

| Concept | Unblocked | What handles him |
|---|---|---|
| Inside zone (no TE / H) | backside EMOL | QB keep threat (slow-play) or nothing; read if zone read |
| Outside zone | backside EMOL | out-run (he chases); boot threat (area 4 later) |
| Split zone | none backside (H slices him) | — |
| Duo | none in a 6-7 man box; the 8th box defender | the back reads the Mike; a free hitter is a stuff source |
| Power | backside EMOL | out-run; he chases from behind |
| Counter GT | backside EMOL | the backside H / RB hinges (GH: the BST stays home) |
| Trap | the trapped DL (on purpose, until the trap), backside EMOL | trap block |
| Iso | none in a 7-man box | — |
| Toss / pin-pull | backside EMOL and backside DL past the cut-offs | speed |
| Draw | nobody (ride rushers past) | the rushers' upfield momentum |

When the box has more defenders than blockers + reads, the extras are **free hitters** — logged as such
(the "unblocked defender" stuff cause, 02 §10).

---

## 7. The back: track, mesh, press and cuts

### 7.1 Data per concept (§8): `aim` (y, yd from the C, × p), `depth` (gun 5 / pistol 7 / under 7),
`offset`, `mesh` (s), `track` (path shape: downhill / flat-then-downhill / counter step / delayed),
`press` (default press point), `readKey`, `cuts` (allowed: bang / bend / bounce / in / out),
`cutbackAllowed`.

### 7.2 Press and patience
- **Press point:** he runs his track at the aim until x_press = −(1.0 + 0.8 × patience) yd from the
  line on zone (IZ: −1.0 to −1.8; R/C: "press to ~1 yd from the line"), −0.5 on gap runs (he follows
  the puller to the line).
- **Throttle while pressing** (rulebook §20: AI backs always sprint): speed = (0.70 + 0.30 ×
  (1 − patience)) × top until the press point, then full sprint through the hole.
- **Decision:** at the press point (or earlier if the key shows clearly: the key's state has held for
  0.2 s) he commits to one lane. **One cut** on OZ: a second cut costs a stop (speed × 0.5).
- Patience = the design draft's *Patience* tendency (runners). Until it exists: 0.5 for all.

### 7.3 The key read (layered on today's room score)
Keep the existing lane scoring (room + misread − not-designed − distance), and add a **read bonus**:
+1.5 m to the lane the key says. The back sees the key correctly with chance 0.55 + 0.45 × vision; a
wrong read gives the bonus to a random other legal lane. This makes vision count twice (key and room),
the fix rulebook §2 asks for ("30 and 99 vision gain about the same").

Key states (measured with the back's reaction lag at the decision tick):

| Key state | Definition (geometry) |
|---|---|
| **sealed inside / reached** | the key's y × p is inside his blocker's y × p (the blocker got his head across) |
| **stretched / widening** | the key moved ≥ 0.75 yd playside since the snap, still engaged |
| **held** | within 0.75 yd of his snap y, engaged |
| **penetrated** | free and x < 0 |
| **crashed** (unblocked key) | moved ≥ 1 yd inside toward the mesh |
| **kicked** (gap) | the kick-out block's contact point is outside the aim |
| **logged / spilled** | the puller sealed the EMOL inside, or the EMOL wrong-armed |
| **Mike fills A / widens / sits** | Mike's lateral move ≥ 0.5 yd toward the A gap / away / neither |

### 7.4 Cut outcomes
- **Bang:** the designed lane (aim).
- **Bend:** backside, aim − 2.5 (IZ: BS-A / BS-B), aim − 4 to − 6 (OZ: cut back across the centre).
- **Bounce:** playside, aim + 2.5 (IZ) / outside the EMOL (OZ, toss: aim + 2.5 to + 4).
- **In / out** (gap runs): inside the kick-out (aim) / outside the log (aim + 2.5).
- Rulebook §17 already scores lanes at 0, ±2.5, ±5; the key bonus picks among them.

---

## 8. Run concepts as data

Common: p = play side; positions named BST BSG C PSG PST PSTE H FB. Mesh times from the snap.
Usage shares from 02 §12 (R: PFF 2022, SIS 2023; est where marked).

### 8.1 Inside zone (exists: "Inside zone left / right", aim ±1.5, mesh 0.35)
- **Aim** +1.5 (PSG's outside leg); gun 5 yd deep, offset 1.5 away; **mesh** 0.35 s; track downhill.
- **Rules:** PST, PSG, C, BSG: `[covered → zone, uncoveredCombo (eyes PS-LB / Mike), scoop, backer]`;
  BST: `[playsideGap → zone, cutoff]`; PSTE `[covered → zone, combo with PST → Sam/apex]`.
- **Key:** first DL playside of the centre. reached / sealed → **bang** (+1.5); stretched / widening →
  **bend** (−1.0 to −2.5); held with the edge crashing inside → **bounce** (+4, rare).
- **Unblocked:** backside EMOL (slow-play).
- **Failure points:** playside 3-tech penetrates the zone block (the mesh is in his gap); backside EMOL
  crashes flat (kills the bend); the combo releases early (DL splits); tite / mint (4i-0-4i, no
  uncovered blocker to combo, cutback squeezed); bear.
- **Vs even (sim today), IZ right (p = −1):** RT vs DE ghost 7 (playside shade) → zone; RG vs the
  right 2i (backside shade on RG) → covered: zone; C uncovered → combo with RG on the 2i, climb to the
  Mike; LG: the left 2i sits in the left A gap, which is LG's playside gap on a play right → zone
  him; LT: no DL in his playside gap → `cutoff`; **left DE
  unblocked** (slow-play). So: one double (C + RG), Mike climbed, LT hinges. Today all four DL are man
  blocked and the C climbs; that is the first change in step 2.

### 8.2 Outside zone (exists: aim ±4, mesh 0.4)
- **Aim** +4 (PST's outside hip, no TE) / +5.4 (TE, "tight") / +6.5 ("wide", numbers late); mesh 0.40;
  track flat-ish 3–4 steps, then downhill.
- **Rules:** playside OL + TE: `[covered → reach, uncovered → scoop / run with the outside man (combo
  OZ, release 0.5), backer]`; BSG / BST: `[cutoff]`. H may `arc` to the force.
- **Key:** EMOL (playside). reached / pinned → **bounce** outside the tackle's block; widening / held up
  → **bang** inside him (C / B); front side clogged → **bend** (BS-A, −1 to −3). Decide by x = −1 to 0;
  **one cut**.
- **"Reached" outcome:** a reach win seals the DL inside: he is out of his gap for every lane outside
  him; he may still reach-tackle (rulebook §17 "from a block") only if the back passes inside him.
- **Failure points:** the EMOL sets a hard edge (outside arm free) and the back cuts too early into
  traffic; a playside-shade 3-tech beats the reach (penetration in the track, the classic OZ TFL); the
  backside DE / LB chase flat; slant toward the play (the reach is impossible); tite / okie head-up
  tackles can't be reached.
- Stuffs by concept est 19–22% (02 §10); explosive share highest of the runs (R: Fantasy Points
  2021–24, relative).

### 8.3 Split zone (needs H / TE: area 1)
- IZ rules for the OL; **H:** `slice` across behind the C to the backside EMOL: kick if he is outside
  his landmark, log if he squeezed (§6.8 rule). Back: IZ track and key; the bend now has a lead.
- **Unblocked:** none on the backside. Failure: the EMOL spills the slice (wrong-arm) with a LB fitting
  the bend; a crashing EMOL beats the slice to the mesh.

### 8.4 Duo
- **Aim** +0.75 (PS-A, centre's hip); mesh 0.35; downhill, no lateral step.
- **Rules:** two vertical doubles on the interior DL: `[covered head-up / inside → base, double with
  the uncovered neighbour (release at LB within 1.5 yd or 0.9 s)]`; PST / PSTE `base` on the EMOL;
  BST `base` the backside DE (no one left unblocked in a 6–7 box). H / FB `lead` to the PS-LB if there.
- **Key:** Mike. fills A → **bounce** to B (+2.3); widens → **bang** A; over-pursues → **bend**.
- **Failure points:** an 8th box defender (free hitter), a DL splitting the double, bear (no doubles).
  SIS 2023: 43.5% success, the best of any concept (R); 3.71 YPC (PFF 2020–22).

### 8.5 Power (needs a kicker: FB / H / TE; gun version kicks with the H)
- **Aim** +2.5 (B / C, outside hip of the PSG–PST); under centre 4–5 yd deep at the mesh; **mesh**
  0.45 s; track: lateral 1 step, then downhill **following the pulling guard**.
- **Rules:** PSTE `[insideGap → down, backer]`; PST `[insideGap → down (double the 3 with PSG), backer]`;
  PSG `[insideGap → down / double the 3, then climb to the BS-LB]`; C `[blockBack]`; BSG `pull:wrap`
  (PS-LB / Mike); BST `[hinge: protect BS-B then BS-C]`; FB / H `pull:kick` the EMOL.
- **Key:** the kick-out. kicked → **in** (+2.5); spilled / logged → **out**, bounce outside the wrap
  (+5).
- **LB keys:** a LB reads the pull (follows the guard) with chance 0.35 + 0.55 × play_recognition
  after his run-read lag; the backside LB replaces the vacated gap.
- **Failure points:** a backside 1 / 2i beats the C's block-back (free penetrator); spill fits run the
  bounce down; slant away (down blocks miss, §5.4); under front (the 3-tech is away). Power vs over 4.28
  vs under 3.52 YPC (PFF 2016–21, TE sets).

### 8.6 Counter (GT and GH)
- **Aim** +2.5; mesh **0.50**; track: **counter step** — the first 0.25 s goes 1 yd away from the play,
  then downhill behind the pullers.
- **Rules:** PSTE / PST / PSG `[insideGap → down, backer]`; C `[blockBack]`; BSG `pull:kick` the EMOL;
  GT: BST `pull:wrap`, backside H / RB-side hinge; GH: BST `[hinge]`, H `pull:wrap` from the backside.
- **Key:** the first puller's kick: kick → in; EMOL squeezed / spilled → log → out.
- **Misdirection:** a LB with play recognition r takes a 0.2 s false step toward the counter step
  with chance 0.45 × (1 − r) (est; 02 §12). The backside LB must not chase it.
- **Failure:** as power, plus backside pressure through the BST's vacated gap (GT). Usage 4–8% est.

### 8.7 Trap
- **Aim** +0.5 (C's playside hip); mesh **0.25 s**; straight downhill.
- **Rules:** PSG and C **skip** the playside 1 / 3 and climb to LBs (`backer`); PST `[down to the next
  LB / Sam]`; BSG `pull:trap` the first DL past the C; BST `[hinge / block back]`; TE base the EMOL.
- **Key:** the trap block — cut off its inside hip.
- **Failure:** the trapped DL reads it and squeezes (§6.8: ~45% stuff when he does); stunts. Usage
  1–3% est. Best vs one-gap penetrators (wide-9 3-techs, high *shoots gaps*).

### 8.8 Iso (needs a FB / H)
- **Aim** +1.5 (PS-B / A); mesh 0.40; downhill.
- **Rules:** OL `base` man-on; the uncovered C combos the nose to the BS-LB; FB `lead` to the PS-LB;
  TE base the EMOL.
- **Key:** FB vs LB: LB spills (takes the FB with his inside shoulder) → ball goes **outside** the FB;
  LB boxes (outside arm) → ball stays **inside**.
- **Failure:** 8-man box (the free hitter); a spill LB with a safety fitting outside.

### 8.9 Toss / pin-and-pull
- **Aim** +7 (1 yd outside the TE) / +6 with no TE; **toss** at 0.20 s (pitch, ball in the air 0.3 s);
  track: flat to the numbers, then downhill off the first puller.
- **Rules (from the TE inward):** each playside blocker: `[pin if covered head-up / inside shade, else
  pull]`; the first puller `pull:kick/log` the force; the second puller `pull:wrap` to the alley; BSG /
  BST `cutoff`; WRs `stalk` (or `crack` the force, then a puller replaces on the corner).
- **Key:** the first puller: kick → **in**; log → **out**. No cutback.
- **Failure:** fast force (rolled-down safety, 1H-R), backside penetration (slow play), a pinned DL who
  flattens down the line, wide-9 edges (pin impossible).

### 8.10 Draw
- **Aim** +0.75 (A); **handoff 0.9 s** (delayed); the back pass-sets 0.5 s, then takes the ball.
- **Rules:** OL `passSet:ride` 0.5 s, then push each rusher the way he is going (inside rusher inside,
  edge upfield and out); the C or a guard releases to the Mike at 0.6 s.
- **Key:** the DTs' charge — go to the side the line opened.
- **Effect needed:** the box players read run later — **pass-show delay**: add 0.30 s to every box
  player's run-read lag (they key the OL's pass set) (est).
- **Failure:** run blitz / mug looks (defenders already near the line), stunts across the draw lane.
  5.95 YPC 2020–22 is selection-inflated (PFF): called in pass situations.

### 8.11 Concept table (data defaults)

| Concept | Aim | Mesh (s) | Read key | Cuts | Press x | Default mix (11, gun, no TE) | Mix with TE / FB (area 1) |
|---|---|---|---|---|---|---|---|
| inside_zone | +1.5 | 0.35 | 1st DL PS of C | bang / bend / bounce | −1.0 to −1.8 | 0.35 | 0.25 |
| outside_zone | +4 / +5.4 / +6.5 | 0.40 | PS EMOL | bounce / bang / bend, one cut | −1.0 to 0 | 0.20 | 0.20 |
| split_zone | +1.5 | 0.35 | as IZ | as IZ | as IZ | — | 0.05 |
| duo | +0.75 | 0.35 | Mike | bang / bounce / bend | −0.8 | 0.18 | 0.15 |
| power | +2.5 | 0.45 | kick-out | in / out | −0.5 | 0.03 (H kicks, else none) | 0.07 |
| counter (GT / GH) | +2.5 | 0.50 | 1st puller | in / out | −0.5 | 0.08 (GT, RB counter step) | 0.06 |
| trap | +0.5 | 0.25 | trap block | inside hip | — | 0.03 | 0.02 |
| iso | +1.5 | 0.40 | FB vs LB | in / out | −0.5 | — | 0.03 |
| toss (pin-pull) | +6 / +7 | 0.20 (toss) | 1st puller | in / out, no cutback | — | 0.06 | 0.06 |
| draw | +0.75 | 0.90 | DT charge | open side | — | 0.07 | 0.03 |
| (jet, QB runs, RPO tags: later; area 1 / 3) | | | | | | | 0.08 |

Sources: aims and reads C (02 §§2–6; aiming point conventions vary by staff, e.g. OZ "outside foot of
the TE", IZ "PSG's outside leg"); mix 02 §12 (R: PFF 2022 usage; adapted est for no-TE sets).

---

## 9. Backside pursuit, cutback, the "reached" outcome

### 9.1 Backside DE / EMOL
- **Unblocked (IZ, OZ, power):** slow-play for the QB threat: hold at (0, y_snap − p × 1.0) until the
  handoff + 0.15 s; then chase flat (x 0 to −1) at full speed toward the carrier's intercept.
- **Crash** instead (straight at the mesh) with chance 0.15 + 0.5 × shoots_gaps − 0.3 × QB run threat
  (QB run threat = 0 today; zone read later): kills the bend; a crash on a zone read → the QB keeps.
- **Cut off / hinged:** the cutoff roll (§6.5); a late shed = he chases from behind.

### 9.2 Backside LB (cutback player)
Hold his gap (BS-A or BS-B) at x +1 until the back passes the centre line toward p **and** x > 0, or
1.0 s. Then pursue inside-out, staying **behind** the ball laterally (his y × p ≤ ball y × p − 0.5).

### 9.3 Over-pursuit (the cutback's food)
A pursuer who is more than 1.0 yd **ahead** of the ball laterally (y × p > ball y × p + 1.0) when the
back plants to bend is out of the play for 0.4 s (the plant and turn). Chance a pursuer over-runs on a
flow read = 0.35 × (1 − play_recognition) + 0.2 × aggression (tendency, design draft). Disciplined
(scheme discipline rating, later) halves it. That's the "bend" reward.

### 9.4 "Reached" (formal)
A DL is **reached** when his blocker's centre is playside of his centre by ≥ 0.3 yd while engaged
(geometric; the reach roll decides whether that happens). Effects: (a) he is out of his gap: the lanes
outside him lose him in the room score; (b) a bounce outside him is "open" unless the force is there;
(c) he can't make a tackle outside him except the existing reach-from-a-block arm tackle; (d) logged as
"reached" in the DL's run-stop stats (a loss).

---

## 10. Targets, logging and tuning

### 10.1 Targets (what to measure, against what)

| Measure | Target | Source |
|---|---|---|
| Stuff rate (≤ 0 yd), all runs | 15–20% (16–17 at a neutral mix) | R: PFF 2025 via MatchQuarters; Sharp team range 13–23% |
| Stuffs vs even / over, sub | ~16.0% (base 16.8%) | R (same) |
| Stuffs vs under, sub | ~15.3% (base 15.9%) | R |
| Stuffs vs bear | ~23–24% | R |
| Stuffs vs run blitz (5+ rushers) | ~22% | R: MatchQuarters 2025 |
| Stuffs vs tite / mint | 16–19% (inside runs 18–20, perimeter 13–15) | est (no public split) |
| YPC vs even / over (sub / base) | 4.52 / 3.65 | R |
| YPC vs under (sub / base) | 4.43 / 3.97 | R |
| YPC vs bear (sub / base) | 3.58 / 3.08 | R |
| YPC, all (sim's 11-personnel world) | 4.2–4.6 (now 4.50, OK) | rulebook / tuning-running |
| Yards before contact | ~1.5 (1.4–1.7; nickel vs 11 on early downs 1.69, dime 2.40) | R: PFF 2018–20; derived 02 §10 |
| Yards after contact | ~2.9 (2.94, 2024) | R: PFF |
| DL run-stop win rate | ~30% | R: ESPN |
| 10+ yd runs / 15+ yd | 9–13% / ~3.4% | R: tuning target; PFF 2024 derived |
| Average tackle depth | ~4.1 static, ~3.7 vs blitz | R: MatchQuarters |
| Light box (≤ 6) share | ~70%+ in the sim's 11-only world (league 58%) | R/est (05 §4.1) |
| Stuffs by concept | OZ / toss 19–22, power / counter 17–19, IZ 15–17, duo 13–15, trap ~18, draw ~12 | est (02 §10) |
| Concept mix (offense default) | §8.11 | R/est |
| Run vs front interaction | the 09 §9.1 signs should **emerge** (e.g. IZ worse vs tite / bear, gap better vs tite, OZ worse vs bear) at ≤ ±0.5 YPC | 09 (L/M) |

### 10.2 Tuning knobs (in order of leverage)
1. Penetration bases in §6.5 (whole-table scale factor `penScale`, default 1.0).
2. Backside EMOL crash / slow-play (§9.1).
3. Combo release timings (§6.6) and early-release error.
4. Press point / throttle (§7.2): moves YBC down without changing YPC much.
5. Bubble-owner lag (§4.2 step 5, §4.4).

### 10.3 Stuff cause logging (add to `docs/tuning-running.txt`)
Each run ending ≤ 0 yd gets one cause, by who touched first and how he got there:
`penetration_ps` (playside DL win), `penetration_bs` (backside / block-back / cutoff loss), `unblocked`
(free hitter or design-unblocked), `edge_spill` (bounce run down by force / alley), `lb_fill` (LB in the
right gap at the line), `back_error` (misread). Targets (02 §10, est): 35–40 / 25 / 20 / 15 / 5%.
Also log per run: front, shell family, box count, concept, key read result, cut, YBC (x at first
contact), YAC.

---

## 11. Build order (each step testable)

**Step 0 — instrumentation.** Stuff causes (§10.3), box count, front name ("even" only), YBC/YAC
already exist. *Test:* the report prints them; current baselines recorded.

**Step 1 — assigned gaps for the existing even front + existing inside zone.**
- DL get gaps (DE: C, DT: A) and a fit role; box players get gaps by §4.2 / §4.3 (not nearest gap);
  coverage run roles (force, alley, cutback, bubble owner) by the call; gap centres 0.75 / 2.3 / 3.9;
  quarters safety run-read change (§4.4).
- Penetration lands in the track (§6.7). Blocking unchanged (four man pairs + C climbs).
- *Tests:* unit — for each of the ten calls the gap table equals §4.3 (deterministic); every gap has an
  owner or is a listed bubble. Sim — 200 reps × call: stuff rate rises (expect 12–14%), YBC falls
  (expect ~2.2); C4 / 2-Man show the bubble (more 5+ yd runs to the bubble side).

**Step 2 — the covered / uncovered resolver + IZ blocking rules.**
- §6.2 classification and §6.3 rules for IZ only; block types `zone`, `double` (timed climb, §6.6),
  `climb`, `cutoff`; backside DE unblocked with slow-play / crash (§9.1). Replaces the fixed man pairs on
  runs (pass plays keep them).
- *Tests:* unit — vs even, IZ right resolves to "RT zone DE, RG + C double on the 2i → Mike, LG zone
  2i, LT cutoff, left DE unblocked" (and the mirror); release time distribution (median 0.4–0.5 s);
  early release ~2–3% at anticipation 75. Sim — IZ stuffs 15–17%, YBC ~1.7.

**Step 3 — the back's key read and patience** (§7) for IZ, then for OZ / dive.
- *Tests:* bang / bend / bounce split on IZ ≈ 60 / 30 / 10 (est); vision 30 vs 99 now differ by ≥ 0.4
  YPC; YBC ~1.5, YAC ~2.9.

**Step 4 — front library and slants** (§3, §5.4): over, under, even-3, wide-9, mint in the current
dime package (bear / okie / tite wait for area 1's packages); front call per §3.4; slant / angle with
gap exchanges and LB replace.
- *Tests:* unit — alignment spots match §2.3 (mirrored by strength); every front × call sound or with
  listed bubbles. Sim — stuffs by front within ±2 pts of §10.1; over vs under YPC gap appears.

**Step 5 — outside zone engine:** `reach`, `scoop`, the "reached" outcome, OZ combos (run with the
outside man), one-cut rule, EMOL key, force / alley behaviour (§4.5).
- *Tests:* OZ stuffs 19–22%, explosive share highest of the runs; reach success vs playside shade
  < vs backside shade.

**Step 6 — duo and two-gap:** vertical doubles with the late release; two-gap control / shed (§5.2);
`anchor` and `block_shedding` added to `LinemanRatings`.
- *Tests:* duo stuffs 13–15% and best success rate; a two-gap nose with anchor 90 vs 60 changes duo
  YPC by ≥ 0.3; mint front vs IZ worse than even.

**Step 7 — TE / H / FB blocks** (needs area 1 personnel): D gap, `arc`, `slice`, `insert`, `lead`;
split zone, iso; tite / bear / okie with base packages.
- *Tests:* gap count 7 with a TE; bear stuffs ~23%; split zone bend YPC > IZ bend.

**Step 8 — pullers:** pull path, kick / log / wrap / trap (§6.8), down / block-back / hinge; power,
counter (counter step and LB false step), trap, toss; spill / box team setting; LB pull read.
- *Tests:* gap runs better vs tite than zone runs (sign of 09 §9.1); spill teams: fewer inside yards,
  more bounces and more 10+ runs allowed; trap vs high *shoots gaps* DL better than vs readers.

**Step 9 — draw** (pass-set ride, pass-show read delay) and run-pressure calls with area 4.
- *Tests:* draw YPC high on 3rd-and-long vs dime, poor vs blitz; run blitz stuffs ~22% with more 10+.

**Step 10 — tuning pass** against §10.1 with the stuff-cause mix.

---

## 12. Failure modes and how to detect them

| Failure | Symptom | Detect | Fix |
|---|---|---|---|
| Penetration always at the mesh | stuffs 25%+, mostly `penetration_ps`, YBC < 1 | stuff causes; penetrations reaching the mesh > 15% of runs | lower `penScale`; only DL whose gap is within 3 yd of the track aim at the mesh |
| Backside DE kills every bend | bend YPC < 2; `penetration_bs`/`unblocked` > 35% | per-cut YPC | slow-play time; crash chance |
| Combos never release (LB free) or always early (DL splits) | LB tackles at 2–3 yd on most runs / splits > 5% | release-time histogram, split rate | release triggers, anticipation error |
| The back always bounces (human or AI) | OZ bounce > 40%, 10+ runs > 15% | per-cut usage | force player behaviour; one-cut cost; bounce exploit check (09 §10.3) |
| A front with an unowned gap that no one punishes | stuffs high everywhere | unit soundness check per front × call | the bubble rule must assign the alley player or list it |
| Defence "knows" the play | slants always toward the run | slant direction vs run direction correlation (should be ~0) | slants rolled before the offense's call, from tendencies only (decision 19) |
| Double counting box effects | light boxes give +1 YPC | YPC by box count vs the PFF caveat (box follows personnel) | let box count emerge; never add a modifier by box count |
| Two-gap DL become walls | okie / mint stuff > 25%, YPC < 3 | per-front table | control cap 0.9; double −0.25; shed delay |
| Pullers collide / pile in the backfield | gap-run TFL "pile" > 10% | pile log (puller stopped behind x −1) | pull path depth; trap/kick landmarks re-aim at contact |
| Reached DL still tackles | OZ bounce stuffed by the reached man | `reached` defenders credited with tackles | enforce §9.4 (c) |
| Vision still flat | 30 vs 99 vision ±0.1 YPC | vision sweep | key-read bonus size |
| Determinism | replay hash mismatch | existing hash test | hash the new per-play state (fits, assignments, rolls), as `gap_y_` and `shoot_` are today |
| Runs into Cover 0 still 2.4 YPC | — | per-call table | expected (7 vs 5 + free hitters); the fix is area 3 / 4 checks (no-huddle audible to a pass), not the engine |

---

## 13. Data: tunables with defaults

| Name | Default | Source |
|---|---|---|
| gap centres A / B / C / D | 0.75 / 2.3 / 3.9 (3.85 with TE) / 5.4 | C/est |
| technique y, x | §2.3 | C/est |
| box limits | x ≤ 7, |y| ≤ outermost blocker + 2.0 | est (05 §5.3) |
| covered threshold / shade threshold | 0.65 / 0.15 yd | est (02 §12: 1.2 yd window) |
| on-ball limit | x ≤ 2.0 | est |
| DL get-off delay | 0.10 − 0.08 × get_off s | est |
| penetration / shed / reached / washed bases | §6.5 | est (tuned to ~30% DL win) |
| double edge offset | −0.15 | est |
| combo: control time, earliest, LB trigger, forced (IZ / OZ / duo) | 0.25 s, 0.30 s, 2.0 / 2.0 / 1.5 yd, 0.60 / 0.50 / 0.90 s | C/est |
| early-release error | 0.10 × (1 − anticipation) | est |
| two-gap: read window, control base, double penalty, shed delay, pen factor, rush delay | 0.25 s, 0.55, −0.25, 0.35–0.8 s, ×0.35, 0.3 s | 05 §5.4 (est) |
| slant edge / pen factor (man-gap; zone) | +0.10 / ×1.4; +0.04 / ×1.15 | 05 §5.5 (est) |
| LB replace delay | 0.15 s | 05 (est) |
| pull depth, speed | x −1.6, 0.85 × top | est |
| kick vs log squeeze margin | 1.0 yd | C/est |
| kick contest momentum bonus | −0.10 to e_k | est |
| trap read | 0.25 + 0.5 pr − 0.3 shoots | est |
| LB pull read | 0.35 + 0.55 pr | est |
| counter false step | 0.45 × (1 − pr), 0.2 s | est |
| press point (zone / gap) | −(1.0 + 0.8 patience) / −0.5 | C/est |
| press throttle | 0.70 + 0.30 × (1 − patience) | est |
| key read accuracy, bonus | 0.55 + 0.45 vision, +1.5 m | est |
| backside DE slow-play hold; crash chance | handoff + 0.15 s; 0.15 + 0.5 shoots − 0.3 qbThreat | est |
| over-run chance | 0.35 (1 − pr) + 0.2 aggression | est |
| draw pass-show read delay | +0.30 s | est |
| quarters safety run read (#2 blocks / in) | 0.45 + 0.3 (1 − pr) | C (05 §3.2) / est |
| spinning safety speed before read | 60% | 05 §5.8 (est) |
| mental-error wrong gap | 0.04 × (1 − pr) × fronts/4 | 05 §5.7 (est) |

**New ratings needed** (names from `docs/design/02-people.md`): DL `anchor`, `block_shedding`,
`get_off`, `double_teams` (resisting doubles; can feed e2), `play_recognition` on `LinemanRatings`;
OL `run block power / technique / footwork` (today's strength / technique / footwork), `lead block`
(pulls, FB), `blocking in space` (arc, climb walls); RB `patience`, `bounce` tendencies; team / DC
`runFitStyle`, `gapStyle`, `slantRate`, `frontMenu`.

---

## 14. Assumed from other areas
- **Area 1:** TE / wing / FB spots (§1.3), the strength rule, package names (base 4-3, 3-4, nickel,
  dime), who fills each front slot, LB and secondary alignment adjustments (apex width, rotation side
  and spot: proposed rotated safety at y ≈ ±4, x 7–8 so he counts in the box).
- **Area 3:** shell families (§4.1) as the coverage names group them; rotation timing; the quarters
  safety's run key (§4.4) is a proposal for them to accept.
- **Area 4:** blitz paths own gaps; run stunts (gap exchanges) use §4.6; the draw's pass set uses the
  protection's man rules for 0.5 s; play-action bite uses this file's run-read lags as the base.

---

## Sources
- 05-defence-fronts.md, 02-run-game.md, 09-counters.md (this folder): fronts, techniques, gap fits,
  fronts data, concept usage and YPC, stuff and contact norms (their sources apply).
- https://www.matchquarters.com/p/front-families-nfl-run-defense-data-mechanics — PFF 2025: YPC, EPA,
  TFL + no gain by front family, base vs sub.
- https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots
  — run blitz negative-play rate, tackle depth.
- https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season — 2.94 yards after contact (2024).
- https://www.pff.com/news/fantasy-football-finding-an-edge-in-offensive-run-concepts-2023 — concept usage
  and YPC 2020–22.
- https://www.pff.com/news/nfl-how-to-attack-even-fronts-in-the-running-game — power / counter vs over
  and under; OZ to the 1-tech side.
- https://www.fantasypoints.com/nfl/articles/2025/statistically-significant-rushing-scheme-fits — OZ /
  IZ / gap "stuff" and explosive shares 2021–24 (their stuff definition is broader than ≤ 0 yd; used
  only as relative).
- https://www.nbcsports.com/fantasy/football/news/24-stats-to-know-from-the-2024-nfl-regular-season —
  stuff rate, YBC and YAC as team rush metrics (2024).
- https://www.footballnationusa.com/post/what-is-a-combo-block-how-two-linemen-create-movement-and-climb
  — combo climb triggered by the LB and first-level control, not a count.
- https://blogs.usafootball.com/blog/1295/building-an-offensive-line-inside-zone-fundamentals and
  https://www.xandolabs.com/?p=21795 — IZ combos, leaving the double early lets the DL split.
- https://gridironstrategies.com/article/offensive-line-drill-reinforces-proper-zone-blocking-techniques
  — LB reactions (run through, scrape, hang) and who comes off.
- https://www.viqtorysports.com/complete-outside-zone-guide-tutorial/ and
  https://scoutingacademy.com/itp-glossary-bang/ (bend, bounce) — OZ aiming points and the bang / bend /
  bounce read.
- https://www.viqtorysports.com/how-to-coach-the-two-gap-technique/ and
  https://dlineexamples.substack.com/p/how-uga-teaches-1-and-2-gap-techniques — two-gap lock, peek, shed.
- https://blogs.usafootball.com/blog/678/defensive-line-techniques — defeating double teams.
- https://www.footballnationusa.com/post/what-is-a-kick-out-block-how-pullers-widen-the-edge and
  https://www.scribd.com/document/88672440/Blocking-the-One-Back-Power-Game — kick vs log by the
  defender's leverage; spill.
- https://jonsvec.substack.com/p/power-run-fits and https://jonsvec.substack.com/p/box-vs-spill — spill /
  box, power fits.
- https://blogs.usafootball.com/blog/7253/the-tite-front-why-defenses-are-tightening-down-the-interior-of-their-defense
  and https://blogs.usafootball.com/blog/7458/attacking-the-tite-front-with-inside-zone — tite gap
  ownership (4i B gaps, overhangs C), free LBs, the difficulty of doubling the nose.
- https://trumedianetworks.com/analytics-news/run-better — pulling linemen EPA (NGS-based).
- https://global.espn.com/nfl/story/_/id/29813062/introducing-new-nfl-run-blocking-run-stopping-stats-how-run-block-win-rate-run-stop-win-rate-work
  — run stop win rate.
- Sim: `docs/rulebook.md` §§1, 2, 3, 16, 17, 18, 20; `docs/tuning-running.txt` (baseline: 4.50 YPC, 2.67
  YBC, 9.6% stuffed); `sim/src/passplay.cpp` (`gap_y_`, `shoot_`, `run_book`, `run_direction`,
  `line_inputs`); `sim/src/drill.cpp` (`RushPair::engage` run roll, `run_block_input`).
