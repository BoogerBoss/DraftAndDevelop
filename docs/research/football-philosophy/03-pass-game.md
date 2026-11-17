# 03 — The pass game (modern pro, 2015+)

Researcher slice: pass concepts, QB reads, timing, protections, route conversions, and the league numbers
behind them. Written 2026-11-17 against `rulebook.md` sections 10, 11, 13, 14 and 15 (as built) and the
tuning files `docs/tuning-game.txt` and `docs/tuning-passing.txt`.

**Summary.** The modern pro passing game is built from about two dozen concept families. Each one sets up
one read: either a **high-low** on one defender (smash, flood, yankee, drive), a **horizontal stretch**
(curl-flat, stick, spacing), a **triangle** (snag, stick with a back), a **vertical stretch** on the
safeties (four verticals, dagger), or a **one-on-one / isolation** win against man (slant, Y-option,
fade, switch). The QB picks a side before the snap from the safety shell (one high vs two high) and the
leverage of the defenders over the concept. After the snap he reads **one key defender** at a time, on a
clock set by his drop: quick game is out by about 2.0–2.4 s after the snap, dropback by 2.6–3.2 s,
play-action shots by 3.0–3.5 s (estimates from step timing; league mean time to throw is 2.81 s in
2024). The league has drifted toward two-high defense (about 42% of snaps, 2024), shorter throws (aDOT
about 7.7 yd), more motion (61%), more play-action (about 25%) and more screens (11% of dropbacks), with
sack rate near 7% and scrambles about 5.5% of dropbacks. The sim today has six concepts from one 2x2 set,
a fixed 7-yard drop, a window-bar QB that reads receivers rather than defenders, no route conversions,
one protection (four linemen one-on-one plus center help and a checking back), no play-action, no
screens and no scramble. The highest-value additions are (1) **key-defender reads with triggers** per
concept, (2) **route conversion rules vs man/zone and vs one-high/two-high**, (3) **drop and timing tied
to the concept**, (4) **sticks-aware third-down defense and QB behaviour** (third downs convert 43.8%
vs NFL 37–41%), and (5) **protection calls and play-action**.

---

## 1. League baselines (numbers to tune against)

| Metric | Value | Year | Source |
|---|---|---|---|
| Time to throw (league mean) | 2.70 / 2.73 / 2.76 / 2.79 / **2.81** / 2.86 s | 2020–2025 | PFF (TTT trend article) |
| Time to throw (NGS) | 2.64 (2016) → 2.80 (2023) → 2.81 (2024) | 2016–2024 | Rotowire table (NGS) |
| aDOT / intended air yards | 8.37 (2016) → 7.79 (2023) → **7.65** (2024) | | Rotowire (NGS) |
| aDOT (PFF definition) | about 8.2, flat for five years; about 9.0 early 2010s | 2025 | PFF deep-ball article |
| Completion % (all) | 65.3% | 2024 | Rotowire |
| Sack rate (sacks / dropbacks) | 6.87% (Rotowire) or 7.8% (FTN, different denominator) | 2024 | Rotowire; FTN |
| Pressure rate | 30.1% of dropbacks (28.5% in 2023); median team 31.3% | 2024 | FTN |
| Sacks per pressure | about 19–21% | 2024 | Trapsheet (18.7%); Sharp (21.1%) |
| Scramble rate (scrambles / dropbacks) | 3.3% (2016) → 5.1% (2023) → **5.5%** (2024) | | Rotowire |
| Dropbacks ending outside the pocket | 16.4% (2020) → 17.5% (2023) | | 33rd Team (TruMedia) |
| Motion at the snap or before | 61.4% of snaps | 2024 | Rotowire |
| Two-high shell | 41.9% (2024); 1-high 53.4% | 2024 | Rotowire (NGS) |
| Two-high on pass attempts (NGS, by post-snap look) | 63% (2024) vs 44% (2019) | 2024 | NFL.com Extra Point (via search) — definition differs |
| Play-action rate | 23.1% → 24.8% (Sharp); 23.4 / 24.9 / 25.7% (PFF) | 2023 / 2024 / 2025 | Sharp; PFF |
| Play-action efficiency | EPA/play +0.054 with PA vs −0.031 without; YPA 7.76 vs 6.72 | 2025 | PFF |
| PA from under center | 8.5 YPA, 5.6% TD rate | 2024 | Sharp |
| Under-center pass rate | 28.7% → 30.3% | 2023 → 2024 | Sharp |
| Screen rate | **11.0% of dropbacks** (third straight year > 10%) | 2024 | PFF |
| Screen efficiency | −0.08 EPA/dropback vs +0.05 non-screen; vs blitz −0.15 vs +0.02; completion 86.0% vs 62.5% | 2024 | PFF |
| Screen explosiveness | EPA > +1 on 14.8% of screens vs 27.1% of other dropbacks; EPA < −1 on 14.1% vs 19.4% | 2024 | PFF |
| Passes at or behind the LOS | 22.9% of attempts, −0.23 EPA/att (2022–23) | 2023 | Sharp |
| Deep (20+ air yd) rate | under 12% of attempts, six straight years | 2025 | PFF |
| Deep completion % | 38.8% (2022); 39.6% (2025, PFF-era high) | | PFF |
| Deep crossers 20+ | 54.9% completion (2025); deep seams 47.1%; deep corners under 38% | 2025 | PFF |
| Five-man protection share | > 70% of dropbacks every season since 2018 | 2018–21 | PFF |
| Pressure vs five-man protection | about 40% of snaps (3 of 4 seasons) | 2018–21 | PFF |
| EPA/dropback vs 4-or-fewer rushers vs 5+ | +0.21 vs −0.39 (one season sample, year unclear; treat as illustrative) | ? | Sharp |
| Best defensive rush count | exactly five (DVOA 4.2%) vs four 6.8%, six+ 7.0% | ? | FTN |
| Drop depth vs throw depth | under center: 3-step 8.3 yd, 5-step 11.5, 7-step 13.3 aDOT; pressure 30% on 3-step vs 40% on 5-step | 2018–19 | Sharp (SIS) |
| Failed completion rate | 26.9% (2024), 27.6% (2023) | | FTN |

**Completion % by depth (estimates — not found in a single public 2024 table):** behind the line about
80–86% (screens 86.0% per PFF), 0–9 air yd about 72–76%, 10–19 about 55–60%, 20+ about 38–40% (PFF,
sourced). Use these as tuning bands until someone computes them from nflfastR play-by-play.

**Third down by distance:**

| To go | Conversion | Source / year |
|---|---|---|
| 1–2 | 62.8% (2019: 65% on 2 or less) | PFF figure cited by local TV (year unstated; 11+ matches PFF's 2024 16.4%) |
| 3–6 | 46.8% (2019: 39% on 5–7) | same |
| 7–10 | 34.4% | same |
| 11+ | 16.3–16.4% (2024, worst since 2013; average gain 6.25 yd) | PFF 2024 |
| Pass-only by yard (old baseline) | 1: 51%, 3: 46%, 5: 42%, 7: 37%, 10: 30%, 13: 22%, 15: 17% (smoothed) | Football Perspective, 2012 (pre-2015, use only for shape) |
| Average yards to go on 3rd | 7.3 (vs 10 on 1st, 8.1 on 2nd) | PFF, 2017 |

Distribution of third-down distance (**estimate**, from memory of nflfastR splits, verify): roughly 1–2 yd
22%, 3–6 yd 30%, 7–10 yd 28%, 11+ 20%. The sim's problem (section 11 below) is partly the distribution
(too few 3rd-and-long) and partly conversion within each bucket.

Team examples: Rams 2024 play-action 30.7% and motion 74.4% (second in both); Tampa Bay 2024 screens 17.0%
of dropbacks (4th) and best third-and-long (7–10+) at 36.4%; Detroit / Tampa / Arizona each over +0.2 EPA
per screen in 2024; Shanahan 49ers the archetype for PA crossers and yankee.

---

## 2. The framework: how a concept attacks a coverage

### 2.1 The five read types (what the QB is actually reading)

| Type | Picture | Key defender | Rule |
|---|---|---|---|
| **High-low (vertical stretch of one man)** | two routes at different depths in one defender's area | the defender between them (Cover 2 corner on smash; flat or hook player on flood; safety on post-dig) | he sinks → throw low; he squats / jumps low → throw high |
| **Horizontal stretch** | two or three routes at one depth, spaced 5–8 yd apart | the underneath zone player in between (curl-flat, hook) | he widens → throw inside; he stays inside → throw outside |
| **Triangle** | three routes (deep-ish corner, spot, flat) on one side | two defenders (the flat and the hook / corner) | combine high-low and horizontal: read corner high-low first, then flat-spot horizontal |
| **Vertical stretch of the safeties** | three or four vertical routes vs two or three deep players | the post safety (1-high) or both halves (2-high) | throw the seam opposite the post safety's leverage; vs 2-high, split them |
| **Isolation / man beater** | one receiver vs his defender's leverage | the man defender over him | break away from his leverage; throw on the break or back shoulder |

### 2.2 Pre-snap: shell and leverage (what decides the side)

- **One-high (MOFC: Cover 1, 3, 3 match, fire zones, Cover 0 has no high player):** the middle of the
  field is closed. Attack the **seams and the outside thirds horizontally** (curl-flat, flood, stick),
  **seam-dig / dagger** behind the hook, and **man beaters** (slant, option, mesh, switch, rubs).
  Four verticals beats Cover 3 (four verticals vs three deep).
- **Two-high (MOFO: Cover 2, Tampa 2, Quarters, Palms, 2-Man, Cover 6):** the deep middle is open but
  corners and safeties cap the outside. Attack **the hole between the safeties** (seams split, post vs
  Cover 2, dig in front of quarters safeties), **the corner-safety void** on the sideline (smash corner,
  sail / flood vs Cover 2), **quick game in front of soft corners** (hitches, stick vs quarters), and **run
  the ball** into the lighter box (two-high usually means six in the box).
- **Leverage of the man over the slot** (inside / outside / head-up, depth) picks the option-route break
  and which side a quick-game concept goes to: throw to the side where the flat defender is inside or deep.
- **Count the box:** more rushers threatening than blockers → hot or sight-adjust, or slide the
  protection.
- Practical rule for an AI QB: before the snap choose the **concept side** (when the play is a two-sided
  call, e.g. smash one side and curl-flat the other) from a table: shell → preferred half. This is the
  "opening side" the sim now rolls at 25% at random.

### 2.3 Timing: drop depth is tied to route depth

| Drop (under center / gun) | QB depth at the top | Ball out (after snap) | Routes it times with |
|---|---|---|---|
| Quick: 3-step / 1-step or catch-and-throw from the gun | 5–6 yd | 1.6–2.2 s (est.) | slant, hitch 5–6 yd, quick out, stick, snag spot, flat, fade (back shoulder) |
| Rhythm: 5-step / 3-step from gun | 7–8 yd | 2.3–2.8 s (est.) | curl 12, out 10–12, dig 12–15, corner 12, seam read, levels |
| Deep: 7-step / 5-step from gun | 9–10 yd | 2.9–3.3 s (est.) | deep dig 18, deep out / comeback 15–18, post 15+, sail |
| Play-action (fake + turn) | 7–9 yd, often off-centre (boot) | 2.8–3.6 s (est.) | crossers 15–20, posts, yankee, boot flat / over |
| Screen | drifts back 7–9 yd | 1.4–2.2 s, receiver behind LOS | RB / slip / tunnel / bubble |

Sources: PFF drop-depth bands (4–6 yd = 3-step / 1 step from gun; 7–8 yd = 5-step / 3 from gun; 9+ = 7-step
/ 5 from gun); SIS via Sharp for depth of throw by drop. Times are estimates built from step counts plus
the 2.81 s mean and are the numbers a first version can use.

**Rhythm rule:** the throw should leave as the receiver comes out of his break (quick and rhythm game),
not after he is open. A QB with high **anticipation / processing** throws at "back foot hits" if the key
says so; a weak one waits to see separation, which adds about 0.3–0.5 s (est.) and shrinks windows.
Hitch-ups: on a rhythm drop the QB hitches once (about 0.3 s) per extra read.

---

## 3. Quick game (three-step / gun one-step)

Coordinates below use the rulebook's route convention: (downfield, across) yd from the receiver's spot,
across + toward his own sideline. Depths are NFL norms.

### 3.1 Slant-flat (and "Tare")
- **Identity:** man beater and Cover 3 flat-defender conflict. #1 slant, #2 flat (arrow). Usually paired
  with a backside quick concept (hitch, fade, slant).
- **Routes:** #1 slant: 1–3 steps vertical (2 yd) then 45° in, catch at 5–7 yd inside. #2 arrow/flat:
  (1, +2) → (4, +10) to the numbers at 4–5 yd.
- **Read:** horizontal on the curl-flat / apex defender: he widens with the flat → slant; he sinks
  under the slant → flat. Vs man: slant vs outside leverage, flat vs inside leverage or a slow nickel.
- **vs 1-high:** strong (Cover 3 flat player alone vs two routes; Cover 1 slant vs off corner).
- **vs 2-high:** weaker. Cover 2 corner squats the flat, the hook / Tampa Mike walls the slant; vs
  quarters the safety robs the slant from depth. Throw the slant only if the hook is deep.
- **Man conversion:** slant vs press with inside leverage → fade or "slant-stutter-go" only as a tagged
  adjustment; the default slant fights across the face (route running vs press technique).
- **Ball out:** 1.6–2.0 s.

### 3.2 Stick (Y-stick, stick-nod)
- **Routes:** #1 fade or "clear" (vertical, take the corner off); #2 (or Y) stick at 5–6 yd: release
  vertical, plant, turn out to face the QB at 6 yd, 1–2 yd outside his spot; #3 (back or slot) flat /
  arrow to 3–4 yd at the numbers.
- **Read:** horizontal on the flat defender (outside-in): flat open (defender stays inside) → flat;
  flat defender widens → stick. Some teach "flat to stick" as one read.
- **Stick conversion (option):** vs zone sit in the window and face the QB; vs man with inside leverage
  break out (pivot / out at 6 yd); with outside leverage break in (pivot in); vs press → stick-nod
  (fake stick, go vertical) as a tag.
- **vs 1-high:** best vs Cover 3 (flat player can't cover two). Good vs Cover 4 (soft underneath).
- **vs 2-high:** Cover 2 squat corner takes the flat → stick if the hook is slow to widen; marginal.
- **Ball out:** 1.8–2.2 s. A third-and-medium staple (5–6 yd routes on 3rd-and-5 must be run to the sticks).

### 3.3 Snag (triangle)
- **Routes:** #1 snag / spot: release 5 yd, settle at 5–6 yd 2–3 yd inside his spot (sit in the window
  between hook and curl); #2 corner at 10–12 yd breaking to the pylon (flag), catch 15–18 yd near the
  sideline; #3 / RB flat to the numbers.
- **Read:** one-high: snag (spot) → flat (horizontal on the curl-flat defender). Two-high: corner → flat
  → spot (high-low on the squat corner first, as in smash).
- **Strengths:** triangle stresses two defenders; good in red zone (corner to the back pylon).
- **vs man:** spot conversion — break away from leverage (like option); corner vs inside leverage.

### 3.4 Spacing
- **Routes:** four or five receivers settle at 5–6 yd, about 5–6 yd apart across the field (hitches,
  sits), sometimes a corner on top.
- **Read:** inside-out horizontal on the underneath droppers (find the zone defender who has to choose
  between two).
- **vs zone:** good vs Cover 3 / 4 (four or five vs three or four underneath). **vs man:** weak unless the
  sits convert to options.

### 3.5 Hitches / "all hitch" / hitch-seam
- **Routes:** #1 hitch at 5–6 yd (sim: (6,0) → (5,0)), stop and come back 1 yd facing the QB. Seam
  tag on #2 vs one-high.
- **Read:** pre-snap leverage: off corner (7+ yd cushion) → throw the hitch on the plant. Vs press →
  fade (hitch converts to fade vs press; back-shoulder throw).
- **vs 2-high:** good vs soft quarters and Cover 2 if the corner bails (cloud). **vs 1-high:** good vs
  Cover 3 bailing corners.

### 3.6 Quick game general
- Protection: 5- or 6-man quick (often "jet" / turbo / aggressive set: OL attack at the line to get
  hands down); the QB is hot vs any free rusher by design (ball is out before he arrives).
- Pressure rate on 3-step drops 30% vs 40% on 5-step (SIS 2018–19).

---

## 4. Dropback concepts

### 4.1 Smash
- **Routes:** #1 hitch 5–6 yd; #2 corner: 10–12 yd vertical, break 45° to the sideline/pylon, catch at
  15–20 yd outside the numbers. Often paired with a backside dig / post.
- **Read:** high-low on the flat / Cover 2 corner: corner sinks with the corner route → hitch; corner squats
  the hitch → corner (throw over the corner, under the half safety).
- **vs 2-high:** the Cover 2 beater. Vs quarters the safety takes the #2 corner (match) → hitch open
  under. vs Palms the corner traps the corner route.
- **vs 1-high:** hitch vs off corner; corner route vs Cover 3 corner is a contested one-on-one
  (Cover 3 corner is deep outside).
- **Man:** corner vs inside-leveraged nickel; hitch vs off-man.
- **Ball out:** hitch 2.0–2.3 s, corner 2.6–2.9 s.

### 4.2 Flood / sail (three levels)
- **Routes:** #1 vertical clear (go / fade, take the corner deep); #2 sail (deep out): 10–12 yd vertical,
  break to the sideline at 12–15 yd (or a corner); #3 (RB, TE or slot) flat at 2–5 yd.
- **Read:** high-low on the flat / curl-flat defender: sail → flat (some read clear → sail → flat).
- **vs 1-high:** Cover 3 has two defenders (corner, flat) on that side for three routes → the sail
  sits between. Strong.
- **vs 2-high:** vs Cover 2 the sail is behind a squat corner and in front of the half safety if the
  safety is wide on the clear; vs quarters the corner may carry the vertical and the safety takes #2 —
  harder. Vs Cover 6 attack the quarters side.
- Often from boot / play action (the boot flood is the base PA throw, section 5).

### 4.3 Curl-flat
- **Routes:** #1 curl 12 yd back to 10–11 (sim: (12,0) → (10,−1.5)); #2 flat. Backside dig/drag.
- **Read:** horizontal on the curl-flat defender: he widens → curl; he sinks under the curl → flat.
- **vs 1-high:** good vs Cover 3 (the flat defender is alone). **vs 2-high:** curl into a Cover 2 hook
  player's wall and the corner squats the flat — poor; vs quarters the curl is under a reading safety —
  moderate. **vs man:** poor; the curl needs separation at the break.

### 4.4 Dagger (seam-dig)
- **Routes:** #2 seam / clear at the hash, vertical through 15+ yd to occupy the hook and post safety;
  #1 dig: 15–18 yd vertical, square in under the vacated hook. Backside: drag or check.
- **Read:** seam (if MOF open or the safety is outside) → dig → checkdown (high-low on the hook / post
  defender).
- **vs 1-high:** strong vs Cover 3 (seam pulls the hook, dig behind it). **vs 2-high:** seam splits Cover
  2; vs quarters the safety reads #2 vertical and the dig is driven on → weaker; Palms / 2-read are the
  dagger killers (the corner and safety both trap the dig).

### 4.5 Mills (post-dig) and "Dino"
- **Routes:** #1 post at 12–15 yd (or "skinny post"); #2 dig at 10–12 yd under it.
- **Read:** high-low on the deep safety (vs quarters: safety reads #2 — if #2 goes in, safety jumps it
  → post behind; if safety stays deep → dig).
- **The quarters beater.** Also good vs Cover 3 (post between corner and FS when FS jumps the dig). Weak vs
  Cover 2 / Tampa 2 if the Mike carries #2 inside and the half safety caps the post.

### 4.6 Levels (and "Indy")
- **Routes:** two in-breaking routes on the same side at different depths (5–6 yd "in" and 10–12 yd dig),
  plus a clear.
- **Read:** high-low on the hook / Mike: Mike drops to the deep in → throw the short; Mike sits → the deep.
- **Strong vs zone (single linebacker over the middle).** vs man: in-breakers vs outside leverage.

### 4.7 Drive / shallow cross
- **Drive (WCO / Shanahan / McVay):** shallow (2–3 yd drag) from one side, dig at 12 yd above it from
  the same side or the other.
- **Shallow (Air Raid):** shallow cross by #2 at 3 yd under a dig / sit by the other side's #2 at 10–12
  (the "dig" sits in the window vs zone), both #1s clearing deep.
- **Read:** high-low on the Mike / hook player (look the dig first, drop to the shallow). Vs man: the
  shallow runs away from his defender across the field (the crosser beats man).
- **vs 1-high:** strong (one middle hook). **vs 2-high:** Tampa 2 Mike runs to the middle and Cover 2
  hooks wall the dig — weaker; vs 2-man the crossers are the right call (rub traffic, man under).
- **Rules:** the shallow runs through vs man (no throttle) and sits/throttles in the first open window
  past the ball vs zone ("settle in grass"). Must stay under the LB depth (2–4 yd).

### 4.8 Mesh
- **Routes:** two shallow crosses at 5–6 yd that cross within an arm of each other (one runs over the
  other's helmet / under at 4–5 yd; sim has drag 6 and shallow 5); a "sit" or corner at 10–12 yd
  (the sim's mesh uses a post and a corner); RB flat / wheel.
- **Read:** vs man, the crossers rub; throw the receiver coming free on the side away from the rub. Vs
  zone, the crossers sit in windows on the far side of the hook defenders; corner high-low on the flat.
- **Strongest vs man (Cover 1, Cover 0) and in the red zone.**

### 4.9 Y-option / choice routes (isolation)
- **Routes:** Y (TE or slot) releases to 5–6 yd (past the underneath defender's depth) with the defender
  over him; everyone else clears away (often a 3x1 with the iso on the single side, or the "Y-iso" in a
  2x2 with outside receivers going deep).
- **Option rules:** vs man inside leverage → break out (to 6 yd, flatten to the sideline); outside
  leverage → break in; head-up → shake (fake one way, break the other) or sit if the defender is soft;
  vs zone → sit in the window between two defenders and face the QB; never break into a defender.
- **Read:** QB throws on the receiver's break after he sees the defender commit; requires QB-WR timing
  (same read). Strong vs Cover 1 and 2-man (in the slot vs a LB or safety); vs zone it's a
  sit route.
- Choice routes generalise this for a #1 or #3 (e.g. RB "option" from the backfield vs a LB: in or out at
  5–6 yd).

### 4.10 Four verticals
- **Routes:** #1s go at the numbers (stay outside, 2–4 yd off the sideline at depth: sim's 3 m sideline
  margin is about right); #2s seams on the hashes.
- **Seam rules:** vs 1-high: stay on the hash, "read" the post safety — throw the seam away from his
  shade / leverage (a "bender" can break to the post if the safety goes to the other seam). vs 2-high:
  split the safeties, stay on the hash or bend inside away from the half safety ("divide" rule). Some
  teams let #2 convert to a "sit" at 12–15 vs a deep-dropping hook vs Cover 2 / quarters.
- **Read:** seam to seam (pick side pre-snap from the safety's shade), then #1 go (back shoulder vs
  press-man), then RB checkdown.
- **vs 1-high:** best vs Cover 3 (four vertical threats vs three deep; seams vs the hooks / curl-flats
  who have to carry them). **vs 2-high:** Cover 2 / Tampa 2 middle hole if the Mike is slow; quarters
  matches all four verticals (worst).
- **Ball out:** 2.5–3.0 s; needs a 6-man protection.

### 4.11 Switch (and "wheel")
- **Routes:** #1 and #2 swap: #2 runs the vertical/wheel outside, #1 runs a slant or go inside (#1
  releases inside, #2 crosses outside behind or in front).
- **Read:** vs press-man / Cover 3 corners that "read #1": the switch makes the defender read the wrong
  receiver; man defenders get rubbed. Vs Cover 3 match / quarters, the switch tests the "pass off" rule.
- Strong vs man and match zones that don't handle the switch ("banjo" not built in the sim).

### 4.12 Other dropback names worth knowing (one line each)
- **Hank / Curls with a 3rd-level clear:** spacing at 10–12 yd.
- **Sail-smash, "Pin," "Spot":** variations above.
- **Dig-seam "Bang 8":** post-corner.
- **Choice / Under:** see 4.9.
- **Y-cross (Air Raid):** Y runs a 15–18 yd deep crosser across the formation behind the hook, with a
  post and a flat on the side it runs to (a flood with a crosser as the middle level). 2015+ staple for
  third and long and PA.

---

## 5. Play-action

- **Identity:** use the run fake to pull linebackers (and robbing safeties) forward and open the
  intermediate middle and the deep crossers. Value is highest **when the defense must respect the run**,
  but analytics (Baldwin et al.) found PA works regardless of run *efficiency* — run *frequency* and
  personnel / formation (looking like the run) matter more. Under-center PA is the most efficient
  (8.5 YPA, 2024, Sharp).
- **League:** about 25% of dropbacks (2024); PA EPA +0.054 vs −0.031 non-PA (2025, PFF); YPA 7.76 vs
  6.72. TTT on PA is longer (est. 3.0–3.3 s) and pressure rates are similar or higher (the QB's back is
  turned); sacks on PA are costly.
- **Defensive effect a sim must model:** box and hook defenders (and robber / fill safeties) take a step
  or more toward the line when they read run. Today the sim has **run recognition times** (rulebook §2:
  box 0.3–0.55 s, curl-flat 0.55–0.85, deep thirds 0.8–1.3); PA is the inverse: on a PA pass each
  defender *believes run* until he reads pass. Proposed: a PA play triggers the defender's run-fit move
  for `fakeTime x (1 - playRecognition)` seconds (e.g. 0.6–1.0 s for box players, 0.3–0.6 for
  safeties), then he re-reads pass and resumes his drop from where he is. Linebackers who bit are 3–5 yd
  short of their hook depth at 1.5 s (est.).

### 5.1 Boot / naked
- **Action:** outside-zone fake one way; QB boots the other way outside the tackle at 7–9 yd depth and
  throws on the run. Naked = no blocker with him (the backside end is unblocked; QB must beat him or
  throw fast). "Boot" usually has a pulling guard or TE to block the end.
- **Routes (boot flood):** backside TE or slot "drag / over" across the formation at 8–12 yd climbing to
  15 (the "over"); a flat by the FB / TE to the boot side at 2–5 yd; #1 to the boot side clears (go /
  comeback / corner).
- **Read:** high-low on the boot-side flat defender: over (deep cross) → flat → run (QB keep). Throws are
  on the move: accuracy penalty for throwing on the run (est. 1.2–1.4x placement error).
- **Strong vs** run-aggressive defenses, man (crossers), 1-high single-hook. **Weak vs** a disciplined
  backside end ("contain" defender) and two-high with a deep-zone defender above the over.

### 5.2 Deep crossers / "over" / "heavy" PA
- A 15–20 yd crosser behind the linebackers (who stepped up), usually with a post or clear on top and a
  backside dig. 2025: 20+ yd crossers completed at 54.9% (PFF) — the most efficient deep throw.

### 5.3 Yankee (post + deep over, "burner")
- **Routes:** #1 one side: post (15+ yd, break to the far hash / middle). #1 (or Z in motion) the other
  side: deep over / crosser at 18–22 yd running under the post. Everyone else blocks (7–8-man protection).
- **Read:** high-low on the post safety: he jumps the over → post; he carries the post → over. Then
  checkdown / run.
- **vs 1-high:** the classic single-high beater (one safety, two deep routes, linebackers bit on the
  fake). **vs quarters:** the over runs into space behind the run-fitting safety. **vs Cover 2:** less
  good (two safeties).
- **Ball out:** 3.0–3.5 s; needs max protection.

### 5.4 Leak
- **Routes:** a TE or FB fakes a block (often the backside of the run), then releases across the
  formation behind the linebackers or into the flat on the far side (goal-line favourite). QB
  bootlegs or sets and throws late (about 2.5–3.0 s).
- Works because the man defender on the TE reads "block → run" and comes up; man coverage is most
  exposed.

### 5.5 RPO (one line; owned by the run-game researcher)
- Run with a pre-snap or post-snap read on a conflict defender; if he plays run, throw (glance, bubble,
  slant). RPOs count as "passes" only when thrown.

---

## 6. Screens

League: 11.0% of dropbacks (2024), −0.08 EPA, 86% completion, few explosives; screens are not better vs
the blitz (−0.15). Best teams (DET, TB, ARI) over +0.2 EPA/screen — screen quality is very
team-dependent, which makes it a good **coordinator / scheme dial**.

| Screen | Who | Mechanics | Beats | Loses to |
|---|---|---|---|---|
| **RB (slow) screen** | RB; 3 OL release | OL pass-set 1–2 counts (1.0–1.3 s), let rushers by, release flat to the side: C, G, T to blocks on LB / CB / S. RB fakes a block / checks, slides 3–5 yd outside behind the line. QB drifts back 9–10 yd to pull the rush, then lofts over it. | aggressive upfield rushes, 5+ rushers who get past, man on the RB by a slow LB | spies, a DE who reads screen (stays home), zone with a hook/flat player near the RB |
| **Slip screen** | RB or TE; 2 OL | TE/RB fakes a block on the edge then slips behind the DE into the flat. | edge rush, run-heavy fronts | |
| **Bubble** | slot WR | slot bows back and out (1–2 yd behind LOS, catch at the numbers), #1 stalk-blocks the corner. Often the "free" RPO tag vs a light box. | a numbers advantage outside (2 blockers vs 1–2 defenders), off coverage | press corners, an apex player who reads it |
| **Now / smoke / hitch screen** | #1 WR | quick catch at the LOS on the snap; #2 blocks the corner. | off corners (7+ yd cushion) | press |
| **Tunnel / jailbreak** | WR (often #2) | WR steps up then back inside behind the line; OL release outside immediately (tackles and guards to the alley), receiver catches inside behind them and runs up the tunnel. | blitz with man (defenders run with no help), soft zone | a defense that plays it inside-out with a spy / robber |
| **Middle (center) screen** | RB | center and guards release up to LBs after a quick set | Tampa 2 / LBs dropping deep | |

**Sim mechanics needed:** OL "release" state (stop pass-blocking at a time, run to a landmark, block the
first defender in their area), receiver catch behind the line, a QB drift / loft throw over the rush,
and defenders reading screen (play recognition).

---

## 7. Sight adjustments, hot routes, option routes and route conversions

### 7.1 Sight adjustments and hot routes
- **Hot (protection-based):** when the defense shows more rushers than the protection has blockers, the
  QB knows one rusher is unblocked; he must throw before that rusher arrives (about 1.0–1.3 s, est.).
  The hot receiver is whoever is "uncovered" by the blitz: the receiver whose man blitzed, or a
  designated hot (often the slot or TE on a quick in/slant or "sight" route).
- **Sight adjustment (route-based):** receivers who see a blitz from their side (their defender or the
  apex defender blitzing) convert their route to a quick "sight" route (slant, seam, in at 3–5 yd) and
  look for the ball immediately. QB and receiver must see the same thing (anticipation / recognition
  for both).
- **Pre-snap hot (audible):** the QB checks a receiver to a quick route (slant, fade, hitch) vs press
  with no help, or a "kill" between two plays (call two, choose one from the shell).
- **Today the sim** has a generic hot throw (rulebook §10): after 0.45 s, a free blitzer within 5 yd of
  the QB triggers a throw to the best window among receivers out of their break or past 3 yd. Missing:
  the receivers don't change routes; the QB doesn't know before the snap; no hot is designed.

### 7.2 Conversion rules vs man / zone (the core table for receivers)

| Route | vs zone | vs man (off) | vs man (press) | vs 1-high / 2-high |
|---|---|---|---|---|
| Hitch / curl | sit in the window between droppers, face QB, work 1–2 yd away from the nearest defender | come back to the ball at the break | convert to fade / back shoulder (if tagged) | — |
| Slant | settle in the window between hook and curl-flat if a hook is in the lane ("slant-sit") | run through, keep defender on the back | win the release inside, then fight across his face | — |
| Out / speed out | throttle and turn up if a flat defender undercuts | break away from leverage, run to the sideline | stem inside to sell, break flat | — |
| Dig / in | sit in the hole behind the hook, in front of the safety | run through (keep running across) | — | vs 2-high the dig sits; vs 1-high the dig runs through behind the hook |
| Crosser / drag / shallow | throttle / sit in the first window past the hook ("find grass") | run through, accelerate away | — | — |
| Seam | split the hook players, stay on the hash | outside or inside release to stack the defender | — | 1-high: read FS, throw away from him; 2-high: split the safeties ("bend" or stay) |
| Go / fade | stay outside, stack the defender; option-heavy teams let it settle at 12–15 vs a corner bailing deep (estimate) | — | back-shoulder vs a defender trailing on top | vs Cover 2 the corner squats → hole shot in the sideline void |
| Post | aim at the far goalpost vs one-high only if the FS is cheated; vs 2-high "split the safeties" | stem outside, break in | — | vs Cover 2: post splits the safeties; vs quarters: post vs a safety who jumped #2 |
| Option / choice (Y-option, stick, spot) | sit in the window | break away from leverage (in vs outside leverage, out vs inside) | — | — |
| Corner | flatten under a deep half safety vs Cover 2 (catch at 15–18) | vs inside leverage break out | — | vs 1-high Cover 3: "push" deeper (corner is over the top) |

**How a receiver "knows" zone vs man in a sim:** after the release window (about 0.7 s, like the
defenders' release read), classify his defender as **man** if the nearest defender's velocity has
followed him (correlation over 0.5 s, e.g. heading within 30° of his own, and the gap has not grown more
than 1.5 m) and **zone** otherwise. Error rolled by route running / anticipation (a misread = wrong
conversion; QB with high decisions reads it right and throws where the receiver went; a QB-WR mismatch
is an interception chance). This is how option routes, crossers throttling and seam reads all hang off
one classifier. Flag: deeper pass needed for match coverages (Cover 3 match / quarters look like man
after the pattern-match point).

---

## 8. Protection

### 8.1 Protection families
| Family | Blockers | Mechanics | When |
|---|---|---|---|
| **5-man (empty / quick, "jet" / "60")** | 5 OL | BOB / man or half slide; QB responsible for the 6th rusher (hot) | quick game, empty, 2-minute |
| **6-man half slide ("scat" / "64-style", WCO base)** | 5 OL + RB | center declares slide direction (usually toward the Mike or the 5th rusher); C + G + T on the slide side zone-block gaps; backside G + T man (BOB) on the two down linemen; RB takes the first LB from the backside ("dual read": Mike to Will, inside-out), releases if neither comes | base dropback |
| **6-man full slide** | 5 OL + RB | all five slide one way; RB blocks the edge rusher on the other side (or the first threat outside the tackle) | vs an elite edge on one side / wide-9 |
| **6-man man / BOB ("big on big, back on backer")** | 5 OL + RB | OL on DL, RB on the most dangerous LB | vs even fronts with two LBs |
| **7-man (TE + RB)** | 5 OL + TE + RB | TE takes the edge (or chips), RB the LB; three routes | PA shots, long developing |
| **Max protect (8)** | 5 OL + TE + RB + FB/2nd TE | two-route concepts (yankee, deep post-dig) | shots, vs heavy pressure |
| **Chip-release** | RB / TE | chip the DE for 0.3–0.6 s on the way out (knock him off line), then run a route (flat / checkdown) | elite edge rushers |

- **Five-man share:** > 70% of dropbacks since 2018 (PFF; this counts protections where the back releases
  without blocking). Pressure vs five-man about 40% (PFF). Defenses beat it with five-man pressures, sims
  (four-man rush from unexpected spots) and twists; the best defensive results come from exactly five
  rushers (FTN DVOA).
- **Who's responsible for what (rule of thumb):** OL = all down linemen and the most dangerous
  linebacker(s) to the slide side; RB = the first linebacker / safety from the backside who rushes,
  inside-out; QB = anyone beyond that (hot / sight). **"Most dangerous"** = the inside-most threat to
  the QB first (inside rushers are faster to the spot).
- **Mike ID:** the center (or QB) names the "Mike" pre-snap; the protection counts from him. A sim needs
  this point to slide toward the most-likely 5th rusher (e.g. the side with more pressure looks).

### 8.2 What the sim has now (§10) vs what's needed
- Has: the four linemen block four rushers one-on-one; the center helps and picks the first inside
  blitzer (within 3.5 yd of the middle); the back checks for 0.3–0.9 s then releases. Hot throw after
  0.45 s. That is a hybrid of BOB + a center-slide, with the back as a dual-read.
- Needs (in order):
  1. **Slide direction** (center + one side zone, the other side man) and a backside RB responsibility;
     blitzers to the slide side are picked up by the line, to the far side by the back.
  2. **Protection size per play** (5 / 6 / 7 / max) tied to the concept's route count, with the TE
     (formation work) and chip-release.
  3. **Designed hot / sight routes** (receivers converting when their man blitzes).
  4. Pressure **from sims and twists** (owned by the defensive researcher) — for passing, the key is the
     interaction: slide away from the 5th rusher → free rusher → hot.

---

## 9. The QB's progression model (what an AI QB actually does)

### 9.1 Pre-snap
1. Identify the shell (MOFO / MOFC) and the leverage over the concept side(s). Rating: **recognition /
   decisions**. Error: misidentify a disguised shell with probability tied to disguise vs recognition.
2. Choose the side / concept (two-sided calls) from a per-concept rule (e.g. "smash vs two-high, curl-
   flat vs one-high").
3. Count the box vs the protection; set the slide, identify the Mike, declare the hot. Optional: check to
   a run vs a light box (two-high) or a quick throw vs press with no safety help (kill / audible).

### 9.2 Post-snap: key-defender reads with triggers
A concept's read is a list of steps. Each step names the **key defender** (by job, not by number:
"the flat defender to the concept side", "the post safety", "the hook player inside the concept") and a
**trigger**:

```
step: { key: "flat defender, concept side",
        throw_high_if: key.depth > 6 yd or key velocity downfield > 1.5 m/s  -> receiver: corner
        throw_low_if:  key.depth < 4 yd and key is within 3 yd of the low route -> receiver: hitch
        read_at: drop_end (rhythm) ; hold_until: +0.4 s }
```

- The window check (rulebook §14) stays as a **safety check** on the chosen receiver (don't throw into a
  closing window); the trigger chooses *who*, the window decides *whether now*.
- **Eyes:** the eyes go to the key defender's area (high-low reads look at the high route first), which
  feeds the defenders' eye reads (§11). Look-offs: hold the safety with the eyes, then throw to the other
  side (decisions rating).
- **Timing:** each step has a time window anchored to the drop (back foot). If the trigger doesn't fire
  in the window, move to the next step (hitch up 0.3 s). Late in the down: checkdown, scramble, or throw
  away.
- **Progression families:**
  - *Half-field read* (most quick and dropback concepts): one side, 2–3 receivers, one key.
  - *Full-field progression* (WCO, Shanahan): 1 → 2 → 3 → checkdown across the field, each a timing
    step (deep → intermediate → check).
  - *Peek / alert:* a pre-snap "alert" shot (e.g. a go vs press-man with no help) the QB looks to first
    for 0.3 s, then the base concept.

### 9.3 After the read: pocket, pressure, scramble
- **Pocket movement** (have: slide 1.5 m away); add: **step up** vs edge pressure (move forward 1–2 yd
  into the pocket when an edge rusher is level with the QB), **escape** (leave the pocket when a rusher
  is inside 2 yd and a lane exists), **scramble** (run past the LOS when the lane is open and no receiver
  is open: 5.5% of NFL dropbacks in 2024; more for mobile QBs; scramble yards per attempt about 7–8, est.),
  and **scramble drill** for receivers (deep routes come back to the QB's side, shallow ones run away to
  the sideline the QB is rolling toward).
- **Throwaway** (have), **sack avoidance** (pocket presence rating; sacks per pressure ~19–21% league;
  "sacks are a QB stat, pressure a blocking stat" — Trapsheet / Patton analysis).
- **Under pressure:** placement error up (have: x1.6 within 2.5 m), and a pressured QB throws earlier
  and shorter (have partly).

---

## 10. Concept library for the sim (first version)

Routes are listed by receiver slot in the sim's 2x2 (A left #1, B left #2, X right #2, Y right #1, RB).
"Key" names the defender the QB reads. Times count from the snap. Depths are NFL norms; the sim's current
route shapes are a fine start where they match.

| Concept | Concept side routes | Backside | RB | Drop / out by | Read (key → triggers) | Best vs | Worst vs |
|---|---|---|---|---|---|---|---|
| Slant-flat | #1 slant (5–7 yd), #2 arrow to 4 yd | slant-flat or hitches | check / flat | quick, 1.7–2.0 s | curl-flat/apex: widens → slant, sinks → flat | C1, C3, C0 | C2, Tampa 2 |
| Stick | #1 clear, #2 stick 6 yd (option), RB/#3 flat | hitch or slant | flat to concept side | quick, 1.9–2.2 | flat defender: inside → flat, widens → stick | C3, C4 | C2 |
| Snag | #1 snag/spot 5–6, #2 corner 12→18, RB flat | iso fade | flat | quick+, 2.0–2.6 | 2-high: corner high-low on flat CB; 1-high: spot vs flat | C3, C2 | C1 (unless spot converts) |
| Spacing | 4–5 sits at 5–6 yd | — | sit | quick, 2.0 | inside-out horizontal on droppers | C3, C4 | man |
| All hitch | #1s hitch 6, #2s seam vs 1-high / hitch vs 2-high | — | check | quick, 1.8 | pre-snap cushion | off-coverage | press |
| Smash | #1 hitch 6, #2 corner 12→18 | dig or post | flat / check | rhythm, 2.2–2.8 | flat CB: sinks → hitch, squats → corner | C2, Tampa 2, C4 (hitch) | Palms, C3 corner over |
| Flood / sail | #1 go, #2 sail 12–15 out, #3/RB flat | dig / post | flat (3rd level) | rhythm-deep, 2.6–3.0 | flat defender: sail → flat | C3, C2 | C4, man |
| Curl-flat | #1 curl 12→10, #2 flat | dig | drag | rhythm, 2.3 | curl-flat: widens → curl, sinks → flat | C3 | C2, man |
| Dagger | #2 seam, #1 dig 15–18 | drag / curl | check | rhythm-deep, 2.6–3.0 | hook / post: seam if MOF open → dig → check | C3, C1, C2 | Palms, C4 |
| Mills (post-dig) | #1 post 12–15, #2 dig 10–12 | sit | check | rhythm-deep, 2.6–3.0 | safety over #2: jumps dig → post, stays → dig | C4, C3 | C2, Tampa 2 |
| Levels | #2 in 5–6, #1 dig 12 | go | check | rhythm, 2.4 | hook / Mike: deep → short, sits → deep | C3, C4 | man (unless rubs) |
| Drive | #2 shallow 3 yd, dig 12 from the other side | go / post | check | rhythm, 2.3–2.6 | Mike: drops → shallow, sits → dig | C1, C3, man | Tampa 2 |
| Shallow (Air Raid) | #2 shallow 3, opposite #2 sit/dig 10–12, #1s clear | — | swing | rhythm, 2.3–2.6 | Mike high-low | man, C3 | Tampa 2 |
| Mesh | two crossers at 5–6 that rub, sit/corner 10–12 | — | flat / wheel | rhythm, 2.0–2.5 | vs man: crosser leaving the rub; vs zone: sit vs hook | C1, C0, 2-man | C2 (if hooks wall) |
| Y-option | Y option at 5–6 (iso), outsides clear | go | check | quick+, 2.0–2.4 | man over Y: leverage → break away; zone → sit | C1, 2-man | — |
| Four verticals | #1 go at numbers, #2 seam on hash (read FS) | same | check / flat | deep, 2.6–3.0 | post safety's leverage → opposite seam; 2-high: split | C3, C1 (seams vs LBs) | C4, Palms |
| Switch | #2 wheel / go outside, #1 slant / go inside | slant-flat | check | quick-rhythm | press defender's choice | press man, C3 | banjo / match |
| Yankee (PA) | post one side, deep over 18–22 other side | — | block | PA, 3.0–3.5 | post safety: jumps over → post; carries post → over | C1, C3, C4 | C2 |
| Boot flood (PA) | backside TE over 8→15, FB/TE flat, #1 clear | — | fake | boot, 2.6–3.0 on the move | boot-side flat defender: over → flat → run | run-heavy D, man | contain end, C2 |
| Leak (PA) | TE fake block then cross / flat away | — | fake | PA, 2.6–3.0 | man defender on TE bites | man | — |
| RB screen | 3 OL release at 1.1 s | WRs block / clear | screen | drift, 1.8–2.2 | (read the DE: if he stays, throw away / alt) | blitz-heavy upfield rush | spy, zone near RB |
| Bubble / now | slot bubble or #1 now | — | block | 0.8–1.2 | numbers / leverage pre-snap | off coverage, light outside | press |
| Tunnel / jailbreak | WR inside, OL release outside at the snap | — | block | 1.2–1.6 | — | man blitz | robber / spy |

**Expected directions vs the sim's current 7-on-7 matrix** (`docs/tuning-passing.txt`, yards per dropback):
- Four verticals: 6.0 vs Cover 3 should be one of the *best* cells (seams vs three deep), and 38.6 vs
  Tampa 2 is far too high (NFL Tampa 2 Mike runs the middle seam). 1.2 vs quarters is right in direction.
- Slant-flat: 13.6 / 13.8 vs Cover 3 / 3 Match is too high for a 5-yd concept (NFL quick game is
  about 5–7 YPA); good direction though.
- Mesh: 1.6 vs Cover 3 and 3.4 vs Cover 1 is too low for a man beater; 89% completion at 2.5 air yd
  means the QB is taking the drag at the line every time — the sit / corner never gets thrown.
- Dagger: 86–92% completions vs every coverage with 4.2 air yd per catch: the QB is throwing the drag
  checkdown, not the dig. It should be a 10–15 yd concept vs Cover 3 and poor vs Palms / quarters.
- Smash 21.9 vs Cover 2 and Curl-flat 1.7 vs quarters: right direction, magnitudes high.
These all point at the read model: windows by receiver favour short open receivers; a key-defender read
would put the ball on the intended level.

---

## 11. Third downs (sim 43.8% vs NFL 37–41%)

- **Targets:** 1–2 yd 60–65%, 3–6 yd 45–47%, 7–10 yd 33–35%, 11+ about 16%. Overall 37–41%. Average
  3rd-down distance about 7.3 yd (2017). Approximate distance mix (estimate): 22% / 30% / 28% / 20%.
- **First check:** instrument the sim per bucket (conversion and share by bucket). The rulebook says the
  sim makes too few 3rd-and-longs; that's an early-down problem (1st and 2nd down success too high, too
  few negative plays: stuffed runs 10% vs NFL 15–20%, no sacks-by-scramble variance, no penalties beyond
  holding). Fixing run stuffs alone should push more thirds into 7+.
- **Within-bucket levers (pass game):**
  1. **Defense plays the sticks.** On 3rd and medium/long, zone droppers set their depth at the sticks
     +1–2 yd (hooks and curl-flats at 7–10 yd rather than 5–7), and rally to tackle short; "sticks
     coverage" is standard in NFL 3rd-down calls. Not in the sim today (zone depths are fixed per call).
  2. **QBs throw short of the sticks often** (league-wide many third-down completions are "failed
     completions": 26.9% of all completions in 2024 failed to gain enough, FTN). The sim's sticks rule
     (§14: short reads need 1 m more until 1.2 s) makes the AI QB *better* than NFL QBs at throwing past
     the sticks. Consider weakening it and scaling it with decisions.
  3. **More pressure on 3rd down** (the sim already up-weights Cover 0 / fire zones) plus **sims and
     twists**; and the QB's bar for a window shouldn't fall below the hot / pressure bar so fast.
  4. **Concept choice by distance** (have): add stick / snag / Y-option / mesh for 3rd-and-short to
     medium, dagger / flood / mills / levels / four verticals for 7+, screens and draws as give-up calls
     on 3rd-and-15+ (those drag 11+ conversion toward 16%).
  5. **Throwaways / sacks** cost more on 3rd down (they're instant failures): scramble and sack variance
     helps hit the long-bucket number.

---

## 12. Personnel and ratings the pass game needs

| Role | Key ratings (for a ratings model) | Notes |
|---|---|---|
| QB (pocket) | decisions / processing (reads per second, key-read accuracy), anticipation (throw before the break), accuracy short / deep (split), arm (velocity, deep range), pocket presence (step up, sack avoidance), release time | today: decisions, accuracy, arm |
| QB (mobile) | + scramble speed, throw on the run, escape | scramble rate 5.5% league; mobile QBs 10–15% |
| PA / boot | ball-handling (fake quality: how long defenders bite), throw on the run | could live on the QB as "play-action" |
| Boundary WR (X/Z) | release vs press, speed, deep route running, contested catch / ball skills, height | iso routes, fades, digs |
| Slot WR | quickness / change of direction, route running (option routes), hands, YAC, recognition (man vs zone read) | option, stick, mesh, bubble |
| TE (inline / flex) | pass pro (chip, 7-man), route running, size, hands | Y-option, stick, leak, boot over |
| RB (third-down back) | pass pro (blitz pickup = recognition + strength), receiving, screen vision | the back-on-backer job |
| OL | pass block (strength, technique, anticipation for stunts), mobility (screen release), communication | slide calls depend on the center's recognition |

---

## 13. Data suggestions (scheme / playbook library)

### 13.1 Per concept (playbook entry)
```json
{ "id": "smash", "family": "dropback", "readType": "high_low",
  "drop": "rhythm", "ballOutWindow": [2.2, 2.9],
  "protection": { "size": 6, "slide": "to_mike", "rbJob": "check_release", "hot": "auto" },
  "routes": { "A": "hitch6", "B": "corner12", "X": "dig12", "Y": "post", "RB": "flat" },
  "conversions": { "B": { "vsTwoHigh": "corner_flatten", "vsOneHigh": "corner_push" } },
  "read": [
     { "side": "concept", "key": "flat_defender", "high": "B", "low": "A",
       "throwHighIf": "key_squats", "throwLowIf": "key_sinks", "at": "drop_end", "hold": 0.4 },
     { "key": "hook_backside", "receiver": "X", "at": "+0.4" },
     { "receiver": "RB", "checkdown": true } ],
  "preferVs": ["cover2", "tampa2", "cover4"], "avoidVs": ["palms", "cover1"],
  "situations": ["any", "third_medium", "red_zone"], "minRoutes": 4 }
```
Fields: `family` (quick | dropback | play_action | screen | rpo), `readType` (high_low | horizontal |
triangle | vertical | iso | screen), `drop` (quick | rhythm | deep | pa | boot | screen), `ballOutWindow`
(s), `protection` (size 5–8, slide direction rule, RB job: block | check_release | chip_release | route),
`routes`, `conversions` (per route vs man / zone / 1-high / 2-high), `read` (ordered steps), `preferVs` /
`avoidVs` (coverage ids from the defensive call sheet), `situations`, `paFake` (run concept it fakes:
outside_zone | inside_zone | power), `motion`.

### 13.2 Per offensive scheme (extends `tendencies` in schemes.json)
| Field | Range (NFL 2024) | Scheme examples |
|---|---|---|
| `passRate` (neutral) | 0.52–0.62 | have |
| `playAction` | 0.12–0.32 (league 0.25) | Shanahan / McVay 0.28–0.32, Air Raid 0.10–0.14 |
| `screenRate` (of dropbacks) | 0.06–0.17 (league 0.11) | West Coast / Tampa 0.14–0.17 |
| `quickGameShare` (ball out < 2.5 s) | 0.35–0.55 (est.) | Air Raid / WCO high |
| `deepShare` (20+ air yd) | 0.08–0.15 (league < 0.12) | have (values 0.14–0.20 are high vs NFL; consider 0.09–0.14) |
| `underCenterRate` | 0.10–0.55 (league pass 0.30) | Shanahan / McVay high, Air Raid low |
| `motionRate` | 0.40–0.80 (league 0.61) | |
| `fiveManProtection` | 0.55–0.85 (league > 0.70) | Air Raid high, PA-heavy lower |
| `progressionStyle` | half_field / full_field / iso | WCO full, Air Raid half / spacing, Erhardt-Perkins option |
| `optionRoutes` | bool / weight | Erhardt-Perkins (Patriots) high |
| `scrambleFreedom` | 0–1 | coach dial for mobile QBs |
| `conceptWeights` | per concept id, by shell and by down / distance | the call sheet |

Note: schemes.json `deepShare` values of 0.14–0.20 are above the NFL's under-12% deep-attempt rate
(unless the field means 15+ air yd; define it).

### 13.3 Per QB tuning bands to hit (game level, 11-on-11)
TTT mean 2.75–2.85 s; aDOT 7.4–8.2; sack rate 6.5–7.5%; pressure 28–32%; scramble 4.5–6% of dropbacks;
completion 64–67%; screens 10–12% of dropbacks with 80–88% completion and about 5–6 yd; PA about 25%
with +1.0 YPA over non-PA; completion by depth (est.) 82 / 74 / 57 / 39% (behind / 0–9 / 10–19 / 20+).

---

## 14. Rulebook gaps (priority order)

1. **Read model: key-defender triggers per concept** (§13, §14). Today the QB reads receivers in a fixed
   order and throws when a separation window clears a falling bar. Add per-concept read steps (key
   defender, high / low or in / out triggers, time window from the drop), keeping the window as a
   safety check. Fixes the "always the short open guy" pattern (dagger and mesh at 2–4 air yd, 86–92%).
2. **Route conversions** (§13 has none): a man/zone classifier per receiver after the release, and
   conversion rules per route (option break, sit vs zone, run through vs man, seam read vs 1-high /
   2-high, hitch → fade vs press). Needed for Y-option, stick, mesh, four verts and every crosser.
3. **Drop and timing by concept** (§14: always 7 yd): quick (5–6 yd, out by about 2.0 s), rhythm (7–8 yd),
   deep (9–10 yd), PA, boot; and "throw on the break" with anticipation instead of "out of his break +
   window".
4. **Third-down realism** (§20): sticks-aware zone depths on 3rd and 5+; weaken / rating-scale the QB's
   sticks rule; distance-specific concept tables (and screens / draws on 3rd and 15+); instrument
   conversion by bucket (targets 62 / 47 / 34 / 16%).
5. **Protection calls** (§10): slide direction and Mike ID, 5 / 6 / 7 / max sizes per concept, chip-
   release, designed hots and receiver sight adjustments when their man blitzes.
6. **Play-action** (§20): a fake that holds run-reading defenders for `fake x (1 - play recognition)`;
   under-center sets; boot / naked QB movement with throw-on-the-run accuracy; yankee and deep crossers.
7. **Scramble and pocket movement** (§14): step up, escape, scramble past the LOS (5.5% of dropbacks),
   scramble drill for receivers. Also helps sack and 3rd-down calibration.
8. **Screens** (§20): OL release state, catch behind the line, QB drift and loft, defenders reading
   screen; RB / bubble / tunnel first.
9. **Formations, motion and personnel** (§1, §20): 3x1, bunch / stack (switch, mesh and snag want them),
   TE and 2-back sets for PA and 7-man protection. 61% of NFL snaps have motion.
10. **More concepts** (§13 has six): stick, snag, spacing, flood, mills, levels, drive, shallow, Y-option,
    switch, yankee, boot flood — the table in section 10 above is a ready list.
11. **Pre-snap QB:** shell ID and concept-side choice (replace the 25% random opening side), check-with-
    me / kill calls, run check vs a light box.
12. **QB ratings split:** short vs deep accuracy, anticipation (throwing before the break), pocket presence,
    throw on the run, play-action fake.
13. **Defensive banjo / switch handling** (owned by the coverage side, §20) — needed before switch / mesh
    / bunch can be balanced.

---

## 15. Sources

- https://www.pff.com/news/nfl-quarterbacks-are-holding-the-ball-longer-than-ever-the-trends-behind-time-to-throw/ — league TTT 2020–2025.
- https://www.rotowire.com/football/article/nfl-state-of-the-union-how-league-wide-trends-impact-fantasy-football-95635 — table 2016–2024: TTT, aDOT, motion, 1-high / 2-high, sack %, scramble %, completion %.
- https://www.pff.com/news/nfl-screen-pass-rates-success-study-2025 — 2024 screen rate 11.0%, screen EPA vs non-screen and vs blitz, completion, team leaders.
- https://www.pff.com/news/nfl-deep-ball-analysis-more-efficient — 2025 deep rate, deep completion 39.6%, aDOT about 8.2, deep crossers 54.9%.
- https://pff.com/news/nfl-how-nfl-defenses-attacked-five-man-protections-2021 — five-man protection > 70%, pressure about 40%, half-slide / 5-0 / full-slide definitions.
- https://www.sharpfootballanalysis.com/?p=106745 — 2024 play-action 24.8%, under-center 30.3%, PA from under center 8.5 YPA (via search summary; page blocks fetches).
- https://www.pff.com/news/fantasy-football-2026-how-play-action-pre-snap-motion-and-rpo-rates-define-2026-fantasy-value/ — PA rates 2023–2025 and 2025 PA EPA / YPA split (via search summary).
- https://www.therams.com/news/5-interesting-stats-from-2024-offense-elite-play-action-passing-puka-nacua-eclectic-success — Rams 2024 PA 30.7%, motion 74.4%.
- https://ftnfantasy.com/?p=129659 — 2024 pressure 30.1%, sack rate 7.8% (via search summary).
- https://trapsheet.substack.com/p/new-stats-self-sack-score-and-sacks — pressure-to-sack 18.7% (2024).
- https://www.sharpfootballanalysis.com/?p=106833 — sacks on 21.1% of pressures (via search summary).
- https://www.pff.com/news/nfl-top-offenses-third-down-2024 — 3rd-and-11+ 16.4% in 2024, TB 3rd-and-long 36.4%.
- https://www.wokv.com/news/local/importance-staying-ahead-sticks-nfl/2NWDDFZXEFGG3CWN2JVHXSDWCQ — PFF 3rd-down buckets 62.8 / 46.8 / 34.4 / 16.3% (year unstated).
- https://www.footballperspective.com/tag/third-downs/ — 3rd-down pass conversion by yard (2012) and smoothing formula (shape only, pre-2015).
- https://www.sharpfootballanalysis.com/analysis/nfl-teams-throw-past-sticks-third-down/ — throws past the sticks convert more; 2019 65% on 2-or-less, 39% on 5–7 (via search summary).
- https://ftnfantasy.com/nfl/bo-nix-leads-nfl-in-failed-completions-2024 — failed completion rate 26.9% (2024).
- https://www.sharpfootballanalysis.com/analysis/how-drop-depth-affects-our-view-of-quarterbacks — SIS 2018–19 drop type vs throw depth and pressure (via search summary).
- https://www.pff.com/news/qbs-in-focus-drop-back-depth — drop depth bands mapped to step counts.
- https://www.buccaneers.com/news/the-rise-of-quarterback-mobility-nfl-fields-hurts-2023 — scrambles about 4% of dropbacks since 2018.
- https://www.the33rdteam.com/?p=64014 — out-of-pocket dropbacks 16.4% → 17.5% (2020–23).
- https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed — early-2024 two-high usage (45.9% through week 4).
- https://www.sharpfootballanalysis.com/analysis/nfl-offense-struggles-blitz-2024-warren-sharp/ — offenses vs blitz (title only; page blocked).
- https://throwdeeppublishing.com/blogs/football-glossary/the-yankee-concept — yankee structure and read.
- https://westcoastfootball.substack.com/p/49ers-play-action-seattle-wildcard-2023 — Shanahan PA / "burner" (yankee).
- https://throwdeeppublishing.com/blogs/football-glossary/stick-concept — stick read (flat to stick, outside-in).
- https://weeklyspiral.com/2021/05/03/snag-concept — snag read: 1-high spot/flat, 2-high corner/flat/spot.
- https://medium.com/@hpwestfootball/the-new-england-patriots-offensive-scheme-explained-slot-receivers-option-routes-397bc2f82cf8 — option-route rules (Erhardt-Perkins slot options).
- https://emorywilhite.substack.com/p/learning-to-teach-y-stick — Y-stick rules vs man and zone.
- https://queerfootballbreakdowns.substack.com/p/half-slide-protection-review-and — half-slide mechanics (6-man, BOB + slide).
- https://www.elevenwarriors.com/forum/college-sports/2019/10/107387/intro-to-pass-protection-for-us-junkies — BOB vs slide basics.
- https://www.viqtorysports.com/3-5-7-step-drops/ — drop steps vs route depth; gun equivalents.
- https://www.pff.com/news/nfl-qb-pressure-teams-with-highest-pressure-rates-from-four-man-rushes-blitzes-stunts — 2024 four-man pressure leaders.
- https://weeklyspiral.com/2021/10/29/play-action-passing-is-the-best-play-in-football — Baldwin: PA +1.39 YPA; PA doesn't depend on run efficiency.

**Estimates (not sourced, flagged in text):** completion % by depth except 20+; third-down distance mix;
all ball-out time windows per drop / concept; PA defender bite times; route depths are coaching norms
(consensus, not a single source); scramble yards per attempt; quick-game share by scheme.
