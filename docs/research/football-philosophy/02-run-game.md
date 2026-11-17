# 02 — The run game (modern pro, 2015+)

Research notes for the play sim (`docs/rulebook.md` sections 16–17) and management (scheme library).
Written 2026-11-17. Sources at the end; anything without a source is marked **(est.)** and comes from
standard coaching material (clinic-level blocking rules that are common knowledge in the profession).

## Summary

The NFL run game is about 60/40 zone to gap (MatchQuarters, 2025), with inside and outside zone about half
of all runs (PFF, 2022), duo the third pillar (~16% of runs, SIS duo success 43.5% in 2023, the best of any
concept), and power, counter, pin-and-pull, trap, iso, draw and QB-read runs making up the rest, mostly a few
percent each. Gap runs have been growing since ~2021 as defenses went to light, two-high, spill-heavy boxes.
Per-carry efficiency across concepts is close (PFF 2020–22: IZ 3.90, OZ 3.78, duo 3.71, counter 3.90,
power 4.53, draw 5.95 YPC; draws and power are selection-inflated), and the RB run game overall is still
slightly negative EPA (−0.05 per RB rush, 2023) while QB runs are clearly positive (+0.16). What a sim must
get right is *structure*, not a menu of plays: each concept is a set of blocking rules indexed by the defensive
front, one aiming point, and one read for the back; each defense is a front plus a gap assignment per
defender plus a spill/box choice and a force / alley / cutback player. Stuffs (tackled at or behind the line)
are **15–17% of runs vs normal 4-man fronts, ~22% vs blitzes and ~23–24% vs bear fronts** (PFF 2025 via
MatchQuarters); the sim's ~10% is low mainly because it has no backside/unblocked defenders, no slants or
run blitzes as calls, no penetration *into the path*, and no gap-by-front fits. League yards after contact
are ~2.9 per carry (PFF 2024), so yards *before* contact are ~1.4–1.6 for RBs **(est., derived)**.

Contents: 1 Common language · 2 Zone family (IZ, OZ, split zone) · 3 Duo · 4 Gap family (power, counter,
trap, iso) · 5 Perimeter (toss, pin-and-pull, sweep/jet) · 6 Draws · 7 QB runs · 8 RPOs · 9 How defenses fit
runs · 10 Stuffs, YBC/YAC and outcome norms · 11 Ratings that matter · 12 First-version rule set per concept ·
13 Data suggestions · 14 Rulebook gaps · Sources.

---

## 1. Common language (what every concept below uses)

**Gaps** (per side, from the center out): A (C–G), B (G–T), C (T–TE or outside the tackle), D (outside the
TE / wing). Eight gaps with one TE and a wing; seven with one TE; six in 11-personnel with no TE to a side
counts only A/B/C per side.

**Defensive line techniques** (shade numbering): 0 head-up center, 1 center's shoulder (shade), 2 head-up
guard, 2i inside shoulder of guard, 3 outside shoulder of guard, 4i inside tackle, 4 head-up tackle,
5 outside tackle, 6 head-up TE, 7 inside TE, 9 outside TE. Used to decide "covered / uncovered" and who
blocks whom.

**Lineman status relative to the play side:**
- *Covered:* a DL aligned on him or shaded to the play side. *Uncovered:* nobody on him or playside.
- *Playside gap:* the gap between him and the next playside lineman. Zone rules say "own your playside gap".
- *EMOL:* end man on the line of scrimmage (usually the 5/6/9-tech or a stand-up edge). Gap runs kick or
  log him; zone runs reach him or read him.

**Block types** a sim needs, as named behaviours:

| Block | What it does | Used in |
|---|---|---|
| Base / drive | Head-up, drive him straight back | duo, iso, power playside |
| Reach | Step playside, get his head across the defender's playside shoulder | OZ, IZ playside |
| Combo (double, "deuce/ace/tex") | Two linemen on a DL, the one his eyes say to leaves for the LB when the LB commits ("hip to hip, eyes on the backer") | IZ, OZ, duo, power |
| Climb | Uncovered lineman goes straight to a second-level LB | all zone, trap |
| Down block | Block the man in your inside gap, sealing him inside | power, counter, toss |
| Pin | Down block on an inside-shaded or head-up DL for a perimeter run | toss / pin-and-pull |
| Pull / kick-out | Backside lineman runs flat behind the line and kicks the EMOL outward | power (FB), counter (G), trap |
| Pull / wrap (lead) | Puller turns up through the hole to the playside LB | power (G), counter (T or H) |
| Log | Puller seals the edge defender *inside* when he has squeezed, ball goes outside | toss, counter vs spill |
| Cut-off / hinge | Backside lineman steps to his playside gap then hinges to stop backside penetration and pursuit | all gap runs, zone backside |
| Arc | TE / H releases outside and blocks the force / alley player | zone read, split-zone RPO, toss |
| Insert / slice | H / FB comes across the formation to the backside edge (kick) or up into the LB (insert) | split zone, iso, duo |
| Crack | WR blocks inside on the apex / box safety; often a lineman "replaces" on the corner | toss crack, jet |
| Stalk | WR blocks his DB in front of him | all |
| Read (unblocked) | Defender deliberately left free; QB reads him | zone read, power read, RPO |

**The back's vocabulary:**
- *Aiming point* (where his first steps point), *track* (path), *mesh* (handoff), *press* (run at the aiming
  point long enough to hold linebackers on their fits, ~1 yd from the line, before cutting).
- *Bang / bend / bounce* (zone): bang = hit the designed hole; bend = cut back to the backside; bounce = go
  outside to the playside edge. Taught as a read progression of ONE defender (usually the first DL playside
  of the center on IZ, the playside edge on OZ).
- *Follow the puller / read the kick* (gap): run off the kick-out block's inside hip; bounce only if the
  EMOL squeezes (spills) and the puller logs him.
- *Mike read* (duo, iso): hit the gap the Mike linebacker leaves.
- *One cut and go*: OZ backs make a single plant and get vertical; a second cut loses the play.

---

## 2. Zone family

### 2a. Inside zone (tight zone)

**Identity.** Downhill run that lets the defense tell the back where to go. Every lineman blocks a *gap*,
not a man, so stunts and slants are absorbed. Ball can hit anywhere from the playside B gap to the backside B/C
(cutback). The staple of 11-personnel shotgun offenses and of under-center wide-zone teams as the "other" zone.

**Usage / results.**
- IZ + OZ ≈ 50% of all NFL runs (PFF 2022). IZ 3.90 YPC 2020–22 (3rd of seven concepts) (PFF).
- IZ usage −5.5% from 2016 to 2020 while OZ +6.8% (PFF via fantasy research, 2021).
- 2022 leaders: DEN 39.4%, PHI 36.6%, IND 34.1% of runs (PFF). 2024 IZ-heaviest: WAS, PHI, DAL (SumerSports).
- Duo + IZ = 47% of runs vs a blitz in 2025 — "vertical" concepts are the anti-pressure calls (MatchQuarters).
- Zone runs overall 27.7 per game and 37.3% success in 2023 (39.9% in 2020) (SIS).
- No front preference found: IZ success not significantly different to the 1- or 3-tech side vs over or
  under fronts (PFF 2016–21).

**Blocking rules (vs any front), play to the right as the example:**

| Player | Rule |
|---|---|
| Playside tackle | Covered: block him (zone step, drive). Uncovered: combo with TE/next lineman to the playside LB. |
| Playside guard | Covered (2i/3): block him; if a LB is over the tackle and the tackle is uncovered, combo out. Uncovered: combo with the center onto the 1-tech / nose, eyes on the playside LB ("deuce"). |
| Center | Covered (0/1 playside): block him. Uncovered: combo playside or backside depending on the call, eyes on the Mike. |
| Backside guard | Playside gap: if a 1/2i is there, combo with the center ("ace"). Uncovered: climb to the backside LB. |
| Backside tackle | Cut-off: hinge on the backside B/C gap; vs a 3-tech inside him, combo with the guard. |
| Backside DE/EMOL | **Unblocked** in 11 personnel: read by the QB (zone read) or blocked by a split-zone H / TE (see 2c). |
| TE (playside) | Covered (6/7/9): reach/drive. Uncovered: combo with the tackle to the Sam / apex. |
| Back | Aiming point the playside guard's outside leg (A/B gap) from offset shotgun (~5 yd deep) or pistol (7 yd); under center ~7 yd from the line. Press to the line ~1 yd. Read the first DL playside of the center: if he is reached/moved → **bang** (frontside A/B); if he holds or stretches playside → **bend** (backside A/B, cutback); if both DL are sealed inside and the edge flies inside → **bounce** (rare on IZ). |

**Combo timing.** The pair drives the DL vertically for ~0.3–0.6 s until the LB declares; the man on the LB's
side of the DL comes off. If the LB fast-flows over the top, the outside man takes him; if he fills inside, the
inside man does. This is THE skill that separates good and bad zone lines **(est.)**.

**Good against:** slanting / stunting fronts (gap blocking absorbs movement), fast-flowing LBs (cutback), odd
fronts where combos meet a lone nose, light two-high boxes. **Bad against:** a penetrating 3-tech in the
playside B gap (he blows up the track at the mesh), backside DE crashing flat (if not read/blocked), spill
LBs who fill the cutback, and bear fronts (three interior DL covering C and both G = no uncovered linemen, no
combos). Bear front runs: 3.08 YPC, −0.206 EPA, 23% TFL+no gain (base personnel, PFF 2025).

### 2b. Outside zone / wide zone (stretch)

**Identity.** Horizontal stretch: get the defense running laterally, then the back cuts up wherever a defender
over-runs. Paired with naked bootleg / keeper play-action, which is why Shanahan-tree teams (SF, LAR early,
ATL, MIA, HOU, GB, MIN) live on it. Values athletic, lighter, quick linemen over mass.

**Usage / results.**
- 3.78 YPC 2020–22 (PFF), more explosive than IZ (Fantasy Points 2021–24: highest explosive-run share of the
  concepts, 25.9% by their definition **(definition unclear, treat as relative)**).
- 2022 leaders: ATL 58.4%, MIN 41.0%, SEA 38.7% of runs (PFF). 2024 OZ-heaviest: ATL, SF, HOU (SumerSports).
  ATL ranked 2nd in zone rushing EPA (+0.056) while running OZ 58% (PFF).
- vs 4-WR sets: OZ to the 1-tech side 4.24 YPC vs 3.44 to the 3-tech side (PFF 2016–21, small n). The
  only significant OZ front split: over front, inline TE, to the field → favour the 1-tech side.
- Light-box spill defenses in 2025 made OZ *slightly* more efficient (softer edges) while hurting gap runs
  (MatchQuarters).

**Blocking rules (to the right):**

| Player | Rule |
|---|---|
| All playside linemen + TE | Reach step (lateral/bucket step to the playside), "covered: reach him; uncovered: run to the next playside defender with the lineman outside you (combo), then the first one who's square climbs". Aim to get the head across the defender's playside shoulder; if he widens, *run him past the hole* (the back cuts inside him). |
| Playside TE / wing | Reach the EMOL (6/7/9) or, vs a wide-9, base him outside; an H-back can "arc" to the force player. |
| Center | Reach a 0/1; if uncovered, combo playside with the guard, climb to the Mike. |
| Backside guard/tackle | Cut-off: run flat to the playside gap; vs a defender in it, cut / hinge him to stop backside pursuit. In the NFL cut blocks are legal inside the tackle box (est.). |
| Backside edge | Unblocked: bootleg/keep threat holds him, or a backside FB/H "slices". |
| Back | Aiming point the outside hip of the playside tackle (tight-end-less) or TE ("tight" stretch) to the numbers ("wide" stretch); depth 7 yd under center or pistol, ~5 offset. Path flat-ish for the first 3–4 steps, eyes on the **playside EMOL / first defender outside the tackle**. Read: edge reached / pinned inside → **bounce** outside the tackle's block; edge widening / held up → **bang** (cut up inside him, usually B/C); front-side clogged → **bend** (cut back across the center). Decide by ~1 yd from the line, **one cut**, vertical. |

**Good against:** odd fronts with head-up/slow interior DL, defenses that "spill" to the edge with slow LBs,
heavy lateral pursuit (cutback lanes), two-high light boxes. **Bad against:** a 5/7-tech who sets a hard edge
with his outside arm free (no bounce, back has to cut early into traffic), penetrating 3-techs who beat the
reach step (the classic OZ TFL), backside DE chasing flat down the line, slanting fronts toward the play
(the reach becomes impossible), and wet / poor footing (est.). OZ's TFL rate is the highest of the zone runs
**(est.; consistent with the Fantasy Points stuff split)**.

### 2c. Split zone

**Identity.** Inside zone with the H / TE / FB coming across the formation behind the line ("slice") to
**kick** the backside edge — the man IZ leaves unblocked. Converts the backside from a read into a block,
and creates a backside cutback lane. In the shotgun it's "slice" + zone read: the H blocks the edge, the QB
reads the next defender (LB or apex). Base under-center play for many 12/21 teams.

**Rules:** OL exactly as IZ. H/TE: on the snap, flat across behind the center to the backside EMOL; kick him
out (he crashes → log him inside, back cuts outside of it). Back: IZ track and read; the bend now has a lead.
Variants: "Bluff" (H fakes the kick, arcs to the flat for a pass — RPO tag), "Insert" (H goes up inside to a
LB instead).

**Defending it:** EMOL "boxes" (squeezes with outside arm free) or "spills" (wrong-arm the slice); the
backside LB fits the remaining gap (Jon Svec "Defending Split Zone"). Usage folded into IZ in most charting
(no separate number found).

---

## 3. Duo ("power without the puller")

**Identity.** A man/gap run that looks like inside zone to the defense: two vertical double teams on the
interior DL, no pullers, no one left unblocked in the box; the back reads the Mike. Because combos push
*vertically* rather than laterally, it beats light boxes and the fast-flow LBs of two-high defenses.
McVay/Rams, Bengals, Bills, Bucs, Colts are 2020s duo teams.

**Usage / results.**
- ~16.3% of runs in 2022 (PFF); 4.4 duo runs/game in 2023 vs 3.5 in 2020; **43.5% success in 2023, the best
  league-wide success rate of any concept in SIS's database** (SIS via fantasy research).
- 3.71 YPC 2020–22 (lowest of the seven big concepts) yet high success: it's a "keep you on schedule" run
  (IND 48.0% success on duo with 3.9 YPC) (PFF).
- 2022 leaders: CAR 30.4%, TB 28.9%, CIN 27.4%, LV 27.3%, LAR 24.7% (PFF). 2024: LAR, BUF, CIN (SumerSports).

**Blocking rules (vs a 4-3 over, to the right; est. coaching standard):**

| Player | Rule |
|---|---|
| Playside tackle + TE | Double the playside 5/6-tech or base the EMOL; TE bases the EMOL ("block the man on you"). |
| Playside guard + center | Double team the playside DT (1/3), work vertically to the Mike, **stay on the DL longer than IZ** — come off only when the LB attacks the gap. |
| Backside guard + tackle | Double the backside DT / base backside DE; tackle blocks the DE man-on. |
| H / FB (if present) | Iso the playside LB (Will/Sam), "duo with a lead". |
| Back | Aiming point the playside A gap (center's hip); press vertically, eyes on the **Mike**: Mike fills inside → bounce to the B gap; Mike widens → bang the A gap; vs over-pursuit → bend backside. |

**Good against:** two-high, 6-man boxes, fast LBs who scrape early, nickel personnel. **Bad against:** an
extra unblocked box defender (8-man box — duo has no read to account for him), DL who split the double team,
and bear fronts (no combos to create). Defense counter: fill with a safety (rotate down) and "spill" the Mike.

---

## 4. Gap family (power, counter, trap, iso)

Common logic: **playside blocks down** (seal everything inside), **backside lineman (or FB/H) pulls** to
create an extra blocker at the point of attack, the **EMOL is kicked out** and a **wrap blocker leads up on a
linebacker**. The hole is predetermined (between the down blocks and the kick-out), so the back is patient
and follows the puller; cutbacks only vs over-pursuit. Gap runs = ~40% of NFL runs by 2025 (MatchQuarters),
up as defenses lightened boxes. **But** in 2025 spill fits in light boxes cut gap-scheme YPA from 4.69 to
3.99 (MatchQuarters) — the defense's answer.

### 4a. Power (GY, "power O")

**Usage / results.** 4.53 YPC 2020–22, 2nd only to draw (PFF; 5.12 in 2022). 2022 leaders BAL 24.6%, NO 17.2%,
CLE 14.8%, NYJ 13.9%, DET 12.5% (PFF); 2024 power-heaviest KC, IND, BAL (SumerSports). DET had the most
backside-puller rushes in 2022 (50, SIS). In TE sets, power vs over fronts 4.28 YPC vs 3.52 vs under fronts,
and only 13.1% of power calls went into under fronts (PFF 2016–21): **power is run at the 3-tech of an over
front** (the 3-tech is the down block, the open B gap is the hole).

**Blocking rules (to the right, 21/12 personnel):**

| Player | Rule (gap – down – backer) |
|---|---|
| Playside TE | Down on the 7/5-tech (inside gap); none → backer. Vs a wide edge, base him (the FB then kicks the next man). |
| Playside tackle | Inside gap → down on the 3-tech (often with the guard: "double the 3"); none → backer (Will). |
| Playside guard | Inside gap (A) → down block / double the 3-tech with the tackle, then climb backside LB. |
| Center | Block back: backside A gap (nose / backside 1-tech) — must cover the gap the pulling guard vacated. |
| Backside guard | **Pull and wrap**: flat pull, turn up through the hole, block the first LB to show (playside LB, usually Mike/Sam). Rule "pull for the Mike; if the kick-out is squeezed, turn up inside it". |
| Backside tackle | Hinge: protect the backside B gap (the guard's), then backside C. No one blocks the backside DE — he chases from behind. |
| FB / H | **Kick out the EMOL** (inside shoulder on his outside half, drive him out). If he wrong-arms (spills), the kick still lands and the ball bounces outside the wrap; the kicker *logs* him inside only when he has squeezed so far that a kick is impossible (est.). |
| Shotgun version | No FB: the TE/H kicks, or the **QB is the extra runner** (QB power with RB as the lead/kick blocker). |
| Back | Under center: drop/lateral step, aim at the outside hip of the playside guard–tackle (B/C gap), get the ball 4–5 yd deep, **follow the pulling guard**, read the kick-out: kick-out working → cut inside of it (behind the wrap); kick-out spilled inside → bounce outside of the puller ("spill → bounce"); wrap missed → hit the first crease. Low cutback freedom. |

**Good against:** over fronts (3-tech playside), two-high light boxes, small DL, LBs who fast-flow (puller
meets them in the hole), short yardage. **Bad against:** spill fits with fast LBs/safeties who run the bounced
ball down; penetration through the vacated backside A/B gap (if the center can't block back on a 1-tech/2i —
the classic power TFL); stunts/slants away from the play (down blocks miss); under fronts (the 3-tech is
away). Takes longer to hit (~0.3 s more than IZ, est.), so penetration hurts more.

### 4b. Counter (GT, GH, "counter trey", "counter bash")

**Identity.** Power plus *misdirection*: the back takes a counter step (jab away) to pull LBs the wrong way,
then two pullers lead back to the playside. Most college programs run more counter than the NFL (SumerSports);
NFL usage 4.1% of runs (PFF 2017), likely higher now with gap growth **(est. 5–8% in 2023–25)**. 3.90 YPC
(PFF 2020–22). Counter is overwhelmingly run vs over fronts and to the 1-tech side (140 vs 15 runs to the
3-tech side, TE sets, PFF 2016–21).

**Variants and rules (to the right):**

| Player | GT counter | GH counter |
|---|---|---|
| Playside TE | Down (inside gap) / backer | same |
| Playside tackle | Down (inside gap) / backer | same |
| Playside guard | Down (inside gap) / backer | same |
| Center | Block back (backside A) | same |
| Backside guard | **Pull and kick out the EMOL** (first puller) | same |
| Backside tackle | **Pull and wrap** to the playside LB (second puller) | **Stays home, hinges** (better vs backside pressure, keeps a pass-pro look → RPO / play-action) |
| H / TE (backside) | Hinge / block the backside DE | **Wrap** (second puller) from the backside wing |
| Back | Counter step away (one jab), then downhill on the B/C gap behind the pullers; read the first puller's kick: kick → inside; EMOL squeezed/spilled → kicker logs him, back bounces outside the wrap. |

**Counter bash / counter read (QB):** the counter pull is run for the QB while the RB goes the other way, or
vice versa; one defender (the backside DE, or the playside EMOL) is the read. See section 7.

**Defending it:** "spill the kicker, box the wrap" is a common fit — EMOL wrong-arms the first puller to
spill, the playside LB takes on the wrapper with his outside arm and keeps the ball inside, the alley safety
fills over the top (est., Jon Svec "Power run fits"). Backside LB must not chase the counter step.

### 4c. Trap (and wham / "G-trap")

**Identity.** Quick hitter that *invites* an interior DL across the line, then kicks him out from the side with
a backside guard (trap) or a TE/H motioning in (wham). Best vs aggressive upfield DL; poor vs readers.
Rare in the NFL (no usage number found; **est. 1–3% of runs**); 2010s–20s staple of SF (wham/trap off the OZ
look) and some under-center teams.

**Rules (to the right):** playside guard and center skip the 3/1-tech and climb to LBs (the "influence"
release makes the DL think it's pass or a free run); playside tackle down to the next LB or Sam; backside
guard pulls flat and **kicks out the first DL past the center** (the trapped man); backside tackle hinges
(often blocking back on the vacated gap); TE blocks the EMOL. Back: straight downhill, aiming point the center's
playside hip, ball very quick (handoff ~0.25 s, est.), cut off the trap block's inside hip.
Wham: same, but a TE/H in short motion trap-blocks the 1/3-tech, freeing both guards to climb.

**Good against:** penetrating one-gap DL (wide-9 fronts, upfield 3-techs), LBs who key the guard. **Bad
against:** reading/two-gap DL who squeeze down when the guard releases (wrong-arm = the trapper gets
stuffed), stunts.

### 4d. Iso (isolation, "lead")

**Identity.** FB leads through the B/A gap onto a LB, every other box defender blocked man-on: the back is
"isolated" with the FB and one LB. Under-center 21/22 personnel; also shotgun with the H as the lead
("pull lead" in PFF = lead with a lineman instead; 3.85 YPC 2020–22).

**Rules:** OL base-block the man on them (vs even front: G–T and C each have a man; uncovered C combos the
nose to the backside LB); FB leads to the playside LB (outside-in or inside-out depending on the LB's fit);
TE base on the EMOL. Back: aiming point the playside A/B gap; read the FB's block on the LB — **cut off the
FB's hip opposite the LB's leverage** (LB spills inside → back goes outside of the FB; LB boxes outside →
back stays inside).

**Good against:** 4-3/over fronts with two stacked LBs who can be isolated, smaller LBs. **Bad against:** a
LB who "spills" the FB (takes him on with his inside shoulder, wrong-arm) with a safety fitting outside, and
8-man boxes (the extra man is free).

---

## 5. Perimeter runs (toss, pin-and-pull, sweep, jet)

### 5a. Toss / pin-and-pull (and toss crack)

**Identity.** Gets the ball to the edge fast with linemen pulling in front; blocks the inside DL by pinning
them (down blocks). CLE ran the most pin-and-pull in 2022 (PFF); LAR, CLE, DET, BUF use it heavily
**(est.)**. Charting usually lumps it under "pull lead" (3.85 YPC 2020–22, PFF).

**Pin-and-pull rule (to the right):** each playside lineman: **if the defender is on you or shaded inside
(covered, inside half) → pin him (down block); if uncovered or the man is shaded outside → pull** outside to
the perimeter. Rules chain from the TE inward: e.g. TE pins the 5-tech, tackle pulls (first puller,
"kick/log the force"), guard pins the 3-tech, center pulls (second puller, alley/LB), backside guard and tackle
cut off. WRs crack the apex/safety or stalk the corner.

**Toss crack:** WR cracks the force player (apex/SS) inside; the playside tackle or guard pulls to
"replace" — blocks the corner, who is now the force.

**Back:** toss (pitch) or long handoff; aiming point **outside the TE / wing**, ~1 yd outside the last pin.
Read the first puller: **puller kicks out the force → ball cuts inside the kick ("kick = in"); force squeezes
inside → puller logs him, ball goes outside ("log = out")**. Second puller leads up on the alley defender.
Commit by 2 yd outside the hash of the block; no cutback.

**Good against:** odd/tite fronts (inside shades are easy pins), slanting-inside DL, LB-heavy fast-flow fronts
that the pullers out-leverage, cover-2 corners who are slow to force. **Bad against:** fast perimeter force
(rolled-down safety, cover-3 SS), backside penetration (slow-developing), a DL who reads the pin and flattens
down the line, and wide-9 edges who widen (pin impossible → back stuck).

### 5b. Sweep, jet sweep, end-around

Modern "sweep" is mostly the **jet sweep** (WR in full-speed motion takes a handoff/pop pass at the mesh, the
line reach-blocks playside) and orbit/fly motion fakes. It's a perimeter threat that stretches the defense
before the snap and sets up IZ/OZ the other way. Rules: OL reach (OZ rules to the playside), TE arc on the
force, back fakes IZ/OZ the other way; jet runner aims for the numbers, reads the force. Usage per team
1–3% of plays **(est.)**; KC and MIA lead in jet/orbit usage (est.). Pre-snap motion on 64.0% of plays in 2025
(PFF) — jet motion is a big share **(est.)**.

---

## 6. Draws

**Identity.** Show pass: OL take pass sets, the rush is invited upfield, then the back takes a delayed
handoff and runs through the vacated interior. Lead / "trey draw", QB draw, "stick-draw" (a quick-game
look with a draw). Shotgun 10/11 personnel on long downs.

**Usage / results.** 3.04% of runs (PFF 2022), 84% on 1st/2nd down; 5.95 YPC 2020–22, best of any concept
(PFF), but selection-biased (called vs pass-shell, light boxes). 2022 leaders LV 10.8%, ARI 8.4% (PFF).

**Rules:** OL pass-set 1–2 counts, then *ride* the rusher the way he is going (inside rusher → inside, edge
→ upfield and out); center + guards open the A/B gaps; one lineman releases to the Mike. Back: pass-pro
set/slide for ~0.5 s, handoff at ~0.8–1.0 s, aiming point the A gap; read the DTs' charge: go the way the
line has opened. Good vs: upfield pass rush, two-high, 3rd-and-long, dime. Bad vs: run blitz, LBs who key
the back and sit (mug fronts), stunts that loop across the draw lane.

---

## 7. QB runs (designed)

QB designed runs are the most efficient runs in the league: QBs averaged **+0.16 EPA per rush vs −0.05 for
RBs (2023, ESPN)** (that QB figure likely includes scrambles; designed-only is lower but still positive,
**est. +0.05–0.10**). The QB is the "plus-one": vs a read, the offense blocks 11 v 11 instead of 10 v 11.

### 7a. Zone read (give / keep)
IZ (or OZ) blocking with the **backside DE left unblocked** as the read key. QB meshes with the RB (ride the
mesh ~1–2 yd), eyes on the key: **key crashes down the line (after the back) → pull and keep around the
edge; key sits / widens / squeezes on the QB → give**. Answer: "scrape exchange" (DE crashes, LB scrapes to
the QB), "slow play" (DE shuffles, buys time). Tags: bubble/glance RPO, arc block by an H on the scraper.
PHI 2021 ran inside-zone read 49 times for 267 yd in a stretch (PFF).

### 7b. Power read (and "counter read")
RB runs a sweep / jet path to the edge; line blocks **power for the QB** (backside guard pulls and wraps,
playside down blocks); the **playside EMOL is the read**: **EMOL widens with the RB → QB keeps inside on
power behind the puller; EMOL squeezes inside on the QB/puller → give the sweep outside him**.
Counter read (BAL/PHI): counter pullers (G kick, T/H wrap) lead the QB one way while the RB goes the other;
the read key is the defender on the RB's side — if he chases the RB, QB keeps behind the pullers; if he
stays home, give. Counter bash: RB inside, QB outside, same idea.

### 7c. QB power / QB counter / QB draw (no read)
QB is the ball carrier, RB a lead/kick blocker (shotgun "QB power", BAL, PHI, BUF, CHI-Fields). In short
yardage these replace the FB. Short-yardage context: on 3rd/4th and ≤2 since 2021, under-center runs
succeed 71.5% vs 58.6% from the shotgun (The Analyst, 2023). Under-center usage 29% (2023) → 30.5% (2024)
(ESPN/trend pieces), and rising again in 2025–26.

**Ratings that matter for QB runs:** speed/acceleration, run read (decision rating — call it *option read*
or reuse play recognition), ball security in the mesh, elusiveness; a pocket QB on a read should almost
always give (and defenses know it: the read key crashes freely).

---

## 8. RPOs attached to runs

**Usage.** 3.84% of plays (2016) → peak **10.52% (2023)** → 8.96% (2024) → 7.95% (2025) (PFF; another PFF
piece gives 8.1% for 2025; FBS is ~23%). Nearly **three-quarters are handoffs**. 2021–25: RPO 4.53 yd/play
and **52.3% success vs 48.1% for non-RPO plays** (PFF success definition) — low variance, high floor. RPO EPA
−0.047/play and 31.2% success (a stricter success definition) in 2024 (PFF). Situational 2025: 9.0% of early
downs, 5.0% of 3rd downs. Mahomes' RPO time to throw 1.17 s (PFF). Run-heavy RPO teams 2025: JAX 93.2% run,
CLE 90.9%, NYJ 89.6%, BAL 88.6%, DET 88.0%; LAR and HOU threw as often as they ran (goal line).

**Structure.** A run concept (IZ, duo, counter GH, split zone) with a pass attached to one or more receivers,
and one **conflict defender** who can't fit the run and cover the pass:
- **Pre-snap RPO (numbers/leverage):** QB counts the box (blockers + 1 for the QB-read vs box defenders);
  extra defender in the box → throw the bubble/hitch/now to the side where the offense has numbers or soft
  leverage; otherwise hand off. Simplest to sim.
- **Post-snap RPO (read a defender):** QB reads an apex/overhang or the playside LB: **he fills the run
  → throw the slant/glance/stick behind him; he drops/widens → hand off**. Common pairs: IZ + glance/slant
  (read the Will/apex), duo + stick, counter GH + pop pass/seam to the H (bluff), split-zone bluff.
- **Rules:** OL run-block but must not be more than 1 yd downfield when a forward pass crosses the line (NFL
  ineligible-downfield rule), so the throw is ≤1.2 s and to short/flat areas or behind the LBs.

**Good against:** single-high/robber with a box safety, aggressive LB fits, man coverage with leverage
issues. **Bad against:** two-high zone with patient apexes, defenses that "play the pass and tackle the run"
(stems, slow-play), late rotation that changes the count.

---

## 9. How defenses fit runs

**Box count.** Neutral 7-man box on ~75% of plays heading into 2026 (MatchQuarters); stacked (8+) ~22% of
RB rushes (NGS via RotoBaller, unverified). Rule of thumb: offense wants (blockers − box) ≥ 0 with the QB
as +1 when he's a read threat.

**Fronts** (offense right-handed, est. standard):

| Front | DL alignment (strong side → weak) | Who it stresses / is stressed by |
|---|---|---|
| Even over (4-3 over) | 5 – 3 (strong G) – 1 (weak C) – 5 | Power/counter to the 3-tech side; OZ to the 1-tech side. PFF 2025: base 3.65 YPC, −0.109 EPA, 16.8% TFL+NG; sub 4.52, −0.030, 16.0%. |
| Under | 7/9 – 1 (strong C) – 3 (weak G) – 5 | Power rarely run into it. Base 3.97 YPC, −0.096, 15.9% TFL+NG; sub 4.43, −0.045, 15.3%. |
| Odd / tite (3-4 / 4i-0-4i) | 4i – 0 – 4i + 2 edges | Takes away zone combos inside, invites perimeter and duo; standard vs 11 personnel in 2020s two-high defenses. |
| Bear (46-ish) | 3 – 0 – 3 + edges | Covers C and both guards: no uncovered interior blocker, kills IZ/power combos and pullers. 3.08 YPC, −0.206 EPA, 23.0% TFL+NG (base), 24.3% (sub). Weak to perimeter/OZ and play-action. |
| Mint / mug / "Wide" | 4i-0-4i with LBs mugged in the A gaps | Same intent as tite, invites draws to be stopped. |

**Gap control.** One-gap fronts give each DL one gap; two-gap (rare now) puts a DL on a blocker's face
responsible for both sides. Gap integrity = every gap has exactly one defender *at the moment the ball
arrives*; run fits are re-assigned as blockers pull (a pulling guard "takes a gap with him": the defender
across from him chases / the backside LB replaces).

**Spill vs box (squeeze).** The core defensive choice vs pullers and lead blocks:
- **Box / squeeze:** take on the kick-out with the *outside* arm, keep the ball inside, squeeze the hole; the
  LB fills over the top inside. Ball stays inside to the pursuit. Requires a sound force player outside.
- **Spill (wrong arm):** take on the blocker with the *inside* shoulder, wreck the hole and force the ball
  to bounce outside; the next defender outside (alley / force) must run it down. Faster, more TFL-producing,
  more explosive-allowing. 2025: spill in light boxes cut gap YPA 4.69 → 3.99 (MatchQuarters).
- Common mixed rules: "spill the first puller, box the second"; vs zone, edges box (set the edge, outside arm
  free) and LBs flow.

**Run-defense roles per play** (each fit needs exactly one of each, per side):
- **Force / contain:** turns the ball back inside; never gets kicked out without squeezing. EMOL in even
  fronts, CB in cover 2, rolled SS in cover 3 "sky", apex in 2-high quarters.
- **Alley:** fills between force and box, inside-out (safety in quarters, nickel/apex).
- **Cutback / backside:** the backside LB or the backside DE ("chase, check cutback/boot/reverse"), never over-runs.
- **Dive / QB / pitch** vs option: one defender per threat, decided by the call (DE dive or QB, scraper the other).
- **Run pressure:** run blitz rate on early downs ~25% (2023), 18% (2024), ~22% (2025); simulated pressure
  ~15–20%; stunts on early-down runs fell from >5% to ~3% (MatchQuarters). Blitzes raise the negative-play rate
  (TFL+no gain) from ~15% to **>22%**, cut success from ~40% to ~37%, average tackle depth 4.1 → 3.7 yd,
  but blitz-heavy teams (>25%) gave up more missed tackles (>16%) and better EPA per run to the offense
  (−0.201 → −0.091) — the "sweet spot" is 18–24% (MatchQuarters).

**Fit pairing per concept** (what the defense *should* do; first-version defaults):

| Concept | Playside EMOL | Playside LB | Backside LB | Safety / alley | Backside DE |
|---|---|---|---|---|---|
| Inside zone | Squeeze, keep outside arm free | Fill his gap downhill (A/B) | **Cutback** gap (backside A/B) | Alley inside-out | Squeeze/crash (zone read: he's the key) |
| Outside zone | **Set the edge** (don't get reached), force | Flow over the top, fill the first open gap | Shuffle, **cutback** | Alley outside-in | Chase flat, boot/reverse |
| Split zone | – | IZ fit | IZ fit | – | **Box or spill the slice** |
| Duo | Base / squeeze | Attack the double team gap (spill) | Fill his own gap | Rotate down = extra hat | Squeeze |
| Power | **Spill (wrong-arm the kick)** or box | Fit inside/outside the wrap (box the wrapper) | **Replace** the pulled guard's gap (backside A/B) | Alley over the top | Chase / bend down the line |
| Counter | Spill the kicker | Box the wrapper | Don't bite the counter step, replace | Alley | Chase, check the QB on counter read |
| Trap | DL being trapped: **wrong-arm / squeeze** when his blocker releases | Read the guard pull, follow | – | – | – |
| Iso | Squeeze | **Spill the FB** (inside shoulder) | Fill the gap the ball cuts to | Fit outside the FB | – |
| Toss / pin-pull | **Force** (squeeze or "wrong-arm" first puller to spill) | Over the top | Cutback/backside | Alley (2nd puller's target) | Chase flat |
| Draw | Rush upfield (that's the problem) | Key the back, sit | – | – | – |
| Zone/power read | Read key: crash or slow-play | **Scrape** to the QB on crash | – | – | – |

---

## 10. Stuffs, yards before / after contact, outcome norms

| Measure | NFL value | Source / year |
|---|---|---|
| Stuff (TFL + no gain), even/under fronts | 15.3–16.8% | PFF 2025 via MatchQuarters |
| Stuff vs bear fronts | 23.0–24.3% | same |
| Stuff on static (no-blitz) runs vs blitzed runs | ~15% vs >22% | MatchQuarters 2025 |
| Team stuff-rate spread (offense) | 13–23%, most 15–19% | Sharp data via JoeBucsFan (season unclear) |
| Team stuff-rate spread (defense) | 10.1% (NE) to 23.9% (PHI) | Action Network 2020 |
| DL run-stop win rate | ~30% | ESPN (cited in rulebook) |
| Yards after contact per carry | 2.94 (best since 2006) | PFF 2024 |
| Yards before contact per carry (RB) | **~1.4–1.6 (est.)**: RB YPC ~4.3–4.4 minus 2.94; team range ~0.9 (JAX 2024, lowest) to ~3 for the best individual backs (Henry 3.3, 2024) | derived; FanDuel/FTN |
| Rushing success (PFF definition) | 28.84% (2023), 30.13% (2024) | PFF |
| Rushing success (EPA > 0 / 40-60-100 style) | ~40% on run downs | MatchQuarters |
| Zone run success | 37.3% (2023), 39.9% (2020) | SIS |
| Duo success | 43.5% (2023, best concept) | SIS |
| Avg depth of tackle | 4.1 yd static, 3.7 vs blitz | MatchQuarters 2025 |
| Explosive runs (15+) | 1,513 in 2024 (≈ 3.4% of rushes, est.) | PFF |
| EPA per RB rush | −0.05 (2023) | ESPN |
| EPA per QB rush | +0.16 (2023) | ESPN |
| 11-personnel rushing EPA | −0.134 (2023) | MatchQuarters |
| Neutral 7-man box share | ~75% (2025) | MatchQuarters |
| Short-yardage (3rd/4th ≤2) success | under center 71.5%, shotgun 58.6% (2021–23) | The Analyst |

**Stuffs by concept (est.,** no clean public split; built from the YPC/success data, front data and coaching
consensus): outside zone and toss/pin-pull highest (~19–22%: penetration on the reach, edge set), power and
counter mid-high (~17–19%: vacated backside gap, spill), inside zone ~15–17%, duo lowest of the base runs
(~13–15%; high success, low variance), trap boom/bust (~18%), draws low (~12%) but called in favourable
looks, QB reads ~12% (the read removes the free hitter).

**Why stuffs happen (what the sim must produce)** — in rough share order **(est.)**:
1. Penetration *into the track*: a playside DL beats a reach/down block or a backside DL beats the hinge /
   center's block-back and meets the back at or before the mesh (~35–40%).
2. An unblocked defender: the box has one more defender than blockers (8-man box, run blitz, a read key who
   isn't read, a pre-snap rotation) (~25%).
3. Edge set / spill: the ball is bounced or forced sideways and run down by pursuit for 0 or −1 (~20%).
4. LB fills the right gap and meets the back at the line (correct guess vs the back's read) (~15%).
5. Back's error / slip / bad read (~5%).

---

## 11. Ratings that matter

| Role | Ratings, in order | Notes |
|---|---|---|
| Zone OL (OZ especially) | Agility/lateral quickness, technique (reach, combo timing), anticipation (when to come off a combo), strength second | Wide zone accepts lighter linemen; combo timing = an anticipation/awareness check |
| Gap OL | Strength (down blocks, drive), pulling speed/agility for guards, technique | Pullers need speed over ~10 yd and "hit on the move" (call it pull block) |
| Center | Snap + block-back strength (vs 1-tech/2i), anticipation for line calls | |
| TE (inline) | Strength, technique, size; reach on OZ, down/kick on gap | Split zone/wham: agility + hit on the move |
| FB / H | Strength, lead-block technique, size | Iso/power kick |
| RB, zone | **Vision, patience (press), one-cut agility/change of direction, acceleration** | Vision drives bang/bend choice; patience = how long he presses |
| RB, gap | Patience (follow the puller), strength/break-tackle, balance | YAC more than YBC |
| RB, perimeter / OZ | Speed, acceleration, vision on the edge read | |
| QB (read runs) | Speed, acceleration, option read decision, ball security at the mesh | |
| DL, interior | Strength vs doubles ("anchor"), technique, quickness (penetration), play recognition (squeeze vs trap / read pullers) | Two-gap = strength; one-gap penetrator = quickness |
| Edge / EMOL | Strength, outside-arm technique (set edge), discipline (contain), play recognition (read key) | |
| LB | Play recognition (keys: guards' pull, back's track), shedding blocks, tackling, pursuit, discipline (gap integrity vs counter step) | |
| Safety (alley/force) | Play recognition, pursuit angle, tackling in space, shedding stalk/crack | |

New ratings/tendencies the rulebook doesn't have yet: **patience** (RB press time), **pull block / block on
the move**, **combo timing** (could be anticipation), **anchor** (DL vs double team, could be strength),
**option read** (QB), **gap discipline** (could be the existing *discipline*), and a team-level **spill vs box**
tendency on the defense side.

---

## 12. First-version rule set per concept (for the sim)

Shared machinery (build once, every concept is data on top):
1. **Front classification:** at the snap, for each OL and TE, compute *covered / uncovered / inside-shade /
   outside-shade* from the nearest DL within 1.2 yd lateral (est. threshold). Name the front (over / under /
   tite / bear / wide) from the DL techniques for the call sheet and stats.
2. **Block assignment resolver:** each concept gives each blocker an ordered rule list (e.g. `["covered:block",
   "uncovered:combo_playside", "climb_backer"]`, power: `["gap", "down", "backer"]`); resolve against the
   front to a target (DL, LB, or "gap"). Uncovered blockers get a *combo*: both lock the DL; the one on the
   side of the LB's flow releases when the LB is within 2 yd of the combo or 0.6 s (est.).
3. **Pullers:** a pull = path behind the line at depth 1 yd to a landmark (kick: outside shoulder of the EMOL;
   wrap: the hole, then the first LB in a 3-yd window). Kick vs log decided at contact: if the EMOL is inside
   the puller's landmark (he squeezed) → log (block him inward, ball goes outside), else kick.
4. **The back's read** as data: `aimPoint` (yd from center), `depth`, `meshTime`, `pressDist`, `readKey`
   (first DL playside of center / EMOL / Mike / kick-out block / puller), and a decision table mapping the
   key's state to bang / bend / bounce (or in / out). Vision scales the misread noise (today's model) and
   **patience** scales `pressDist` and how late he decides.
5. **Defense:** each box defender gets a *gap from the call* (front + fit), not from alignment, plus a role
   (force / alley / cutback / QB / pitch) and the team's spill-or-box flag. Pullers reassign gaps: the man
   whose blocker pulled follows the pull (est. 0.3 s after the read).
6. **Penetration into the track:** a DL who wins the run roll (section 16) moves toward the **back's track
   at the mesh**, not straight upfield; from the backside, toward the ball's position at the handoff + 0.3 s.

**Per concept (est. numbers, to tune):**

| Concept | Aim (yd from C, + = playside) | Mesh | Blocking (by rule) | Back's read → choice | Key edges |
|---|---|---|---|---|---|
| Inside zone | +1.5 (playside G outside leg) | 0.35 s | Covered: block; uncovered: combo playside → climb; backside T cut-off; backside DE unblocked (or read/slice) | Key = first DL playside of C. Reached/moved → bang (+1.5); holding/widening → bend (−1.5 to −2.5, vision ≥ 50 to see it); both sealed in & edge crashed → bounce (+4) | Combo timing; backside DE crash produces TFLs if unblocked and unread |
| Outside zone | +4 (T outside hip) to +6 (TE) | 0.40 s | Reach everyone playside; uncovered run with the outside man (combo) then climb; backside cut-off; TE reach EMOL | Key = EMOL. Reached → bounce (+6); widening → bang (+3); clogged → bend (−1 to −3). Decide at 1 yd, one cut | Reach success = (agility+technique) blocker vs (quickness+technique) DL; failed reach = penetration in the track |
| Split zone | +1.5 | 0.35 s | IZ + H slices to the backside EMOL: kick if he's outside, log if he squeezed | IZ read; bend gets a lead | Backside EMOL box/spill call |
| Duo | +0.75 (playside A) | 0.35 s | Two doubles on the interior DL (vertical), stay on the DL until the LB is within 1.5 yd; T/TE man-on; nobody unblocked in a 6/7 box | Key = Mike. Fills A → bounce to B (+2.2); widens → bang A; over-pursues → bend | Fails vs 8th box defender (free hitter) |
| Power | +2.5 (B/C) | 0.45 s (under C, est.) | Playside: gap-down-backer; C blocks back; BS G pulls & wraps (LB); BS T hinge; FB/H kicks EMOL | Key = kick-out. Kicked → in (+2.5); EMOL spilled → bounce outside the wrap (+5) | Backside A gap: if C can't block back on a 1/2i, free penetrator |
| Counter GT | +2.5 | 0.5 s (counter step) | Playside down; C back; BS G pulls & kicks EMOL; BS T pulls & wraps; BS H/back hinges | Same as power; first 0.25 s of the back's path goes away (−1 yd) to freeze LBs whose play recognition is low | LB with low recognition takes a false step 0.2 s |
| Counter GH | +2.5 | 0.5 s | as GT, but BS T stays home; H wraps | as GT | Fits RPO tag (pop pass to H) |
| Trap | +0.5 | 0.25 s | Playside G and C release to LBs (skip the DL); BS G pulls and kicks the first DL past C; TE base EMOL | Key = trap block: cut off its inside hip | Trapped DL with high recognition squeezes (wrong-arm) → stuff |
| Iso | +1.5 | 0.4 s | OL base man-on; FB leads to the playside LB | Key = FB vs LB: cut opposite the LB's leverage | 8-man box → free hitter |
| Toss / pin-pull | +7 (outside TE) | toss 0.2 s | Pin if covered/inside-shaded, else pull (1st puller kick/log the force, 2nd to alley); WR crack or stalk | Key = 1st puller: kick → in; log → out; no cutback | Slow: backside penetration and fast force are the stuffs |
| Jet sweep | +12 (numbers) | 0.0 s (motion) | OZ playside rules; TE arc to force | Key = force | Pre-snap motion needed |
| Draw | +0.75 | 0.9 s (delayed) | OL pass set 0.5 s then ride rushers; 1 OL releases to Mike | Read the DT charge: open side | Works only vs upfield rush; run blitz kills it |
| Zone read | IZ +1.5 | 0.35 s + ride 0.3 s | IZ, backside DE unread | QB: key crashes (moves inside > 1 yd toward the mesh) → keep (QB to −5 edge); else give | Read noise by QB option-read rating; scrape exchange beats a slow read |
| Power read | QB +2.5, RB +8 | 0.4 s | Power blocking for the QB, playside EMOL unblocked = key | EMOL widens with RB → keep; squeezes → give | |
| QB power / counter | +2.5 | – | Power / counter rules, RB is the kicker | Follow the puller | |
| RPO (pre-snap) | per run | per run | Run rules; one receiver runs bubble/hitch/now | Box defenders > blockers (+1 if QB is a read threat) → throw to the light side; else hand off | No OL > 1 yd downfield; ball out by 1.2 s |
| RPO (post-snap) | per run | per run | Run rules; slant/glance/stick behind the conflict defender | Conflict defender (apex/LB) moves toward the line > 1 yd in the first 0.5 s → throw; else give | QB decision noise by option read / anticipation |

**Calling defaults (est., from the usage data, for a "balanced NFL" coordinator):** IZ 25%, OZ 20%, duo 15%,
power 7%, counter 6%, toss/pin-pull 6%, split zone 5%, trap 2%, iso 3%, draw 3%, jet 2%, QB reads/power
6% (only with a running QB). Zone-heavy (Shanahan): OZ 40–55%, IZ 15%, duo 5%, plus boot. Gap-heavy
(power): power 20%, counter 12%, duo 20%, pin-pull 10%, zone 30%. RPO tag on ~10% of early-down plays,
~75% of which hand off.

---

## 13. Data suggestions

**Run concept library (`runConcepts`, new data file):**
```
{ "id": "inside_zone", "family": "zone", "aim": 1.5, "depthShotgun": 5, "depthUnder": 7, "mesh": 0.35,
  "blocking": { "OL": ["covered:block", "uncovered:combo_playside", "climb"],
                "BST": ["cutoff"], "BSEDGE": "unblocked|read|slice", "TE": ["covered:reach", "combo_out"] },
  "pullers": [], "read": { "key": "first_dl_playside_of_c", "outcomes": { "reached": "bang", "held": "bend",
  "sealed_inside": "bounce" } }, "cutbackAllowed": true, "press": 1.0,
  "goodVs": ["slant", "fast_flow", "odd"], "badVs": ["bear", "penetrating_3tech"],
  "ratings": { "OL": ["technique", "agility", "anticipation"], "RB": ["vision", "patience"] } }
```
Concepts to ship: `inside_zone, outside_zone, split_zone, duo, power, counter_gt, counter_gh, trap, iso,
pin_pull, toss_crack, jet_sweep, draw, zone_read, power_read, counter_read, qb_power, qb_draw` plus an `rpo`
tag `{ type: "presnap|postsnap", key: "box_count|apex|will", route: "bubble|glance|stick|slant|pop" }`.

**Offensive scheme fields** (extend `schemes.json` `tendencies`): `runFamilyMix` `{zone, duo, gap,
perimeter, draw, qbRun}`, `underCenterRate` (league ~0.30), `rpoRate` (0.08–0.11; 0.75 handoff share),
`motionRate` (~0.64), `jetRate`, `qbDesignedRunRate`, `fbUsage`, and per-concept weights by situation
(short yardage: power/duo/QB sneak/iso; long: draw/stick-draw). Existing playbook strings ("zone run",
"perimeter run", "draw", "zone read", "short yardage") map onto concept ids.

**Defensive scheme fields:** `frontMix` `{over, under, tite, bear, wide}`, `boxTendency` (light/neutral/heavy
by personnel), `runFitStyle` `spill|box|mixed` (and per-puller rule "spill1_box2"), `runBlitzRate`
(0.18–0.25 early downs), `simPressureRate` (0.15–0.20), `stuntRate` (~0.03), `forcePlayer` by coverage
(`cb_c2`, `ss_c3`, `apex_quarters`), `optionRule` (`de_qb` / `scrape_exchange` / `slow_play`), `twoGap` bool.

**Player roles:** OL "Zone" vs "Gap/Power" proficiency (agility vs strength weighting); RB roles already
include HB / third-down / goal-line — add a "zone one-cut" vs "gap/power" lean as a hidden fit; FB/H "lead
blocker"; DL "penetrator (one-gap)" vs "anchor (two-gap)"; LB "downhill / spill" vs "scrape / box".

---

## 14. Rulebook gaps (priority order)

1. **Gap fits come from alignment, not from a front + fit call** (s17 "Gap fits", s20). Need: front call
   (over/under/tite/bear/wide), gap per defender from the call, force / alley / cutback roles, spill vs box.
   Without it there's no reason any concept works better vs any front, and pullers can't be fit.
2. **Penetration doesn't land in the back's path** (s20 notes winners are ~5.5 m from the back). Winning DL
   should aim at the mesh / track, and the backside should be live (backside DE chase, backside A-gap
   penetrator when the center blocks back). Biggest lever on the stuff rate (target 15–17% neutral fronts).
3. **Only zone blocking exists** (s16: "work to the playside of his man"). Need named block types: reach,
   combo-then-climb with release timing, down / pin, block-back, pull with kick / wrap / log, hinge/cut-off,
   arc, insert, crack. And the covered/uncovered resolver against the front.
4. **No unblocked defenders by design / box count.** A 7th/8th box defender vs 5 OL should be free; today
   only the center takes "a blitzer within 4 yd". Add TE/FB/H blockers and count (s20 lists TEs and two
   backs as not built). Runs into Cover 0 at 2.4 yd (s20) is a symptom.
5. **The back's read is "most room", not a key.** Add per-concept read keys (bang/bend/bounce on a named DL,
   follow the puller / kick-vs-log, Mike read) and **patience/press** (s20 already flags AI backs always
   sprinting). Vision should matter: today 30 and 99 vision gain about the same (s2).
6. **Only 5 runs from one shotgun alignment** (s17). Need under-center and pistol depths (5–7 yd), mesh
   times per concept, toss, counter step, delayed (draw) handoff, QB as runner.
7. **No run pressure as a call:** run blitz, slants/angles toward/away from the play, stunts (s20 "no called
   fronts or stunts"). NFL: blitzed runs are stuffed >22%, static ~15%.
8. **No reads/options:** zone read, power read, RPO (pre- and post-snap), with a read key and the QB's
   decision noise; ineligible-downfield constraint for RPOs.
9. **Pursuit is "chase once the back commits within 1.5 yd"** (s17): LBs should flow with the back's track
   and the guards' pulls (keys), with a play-recognition chance to false-step on counter/misdirection and
   a discipline check for over-running the cutback.
10. **DL run roll ignores the double team** (s16: one roll per hands-lock). A combo should push the DL back
   and lower his penetration/late-shed odds sharply; "anchor"/strength should resist it; the release to
   the LB should be a timed decision.
11. **Edge setting and kick-outs:** EMOL behaviour (squeeze / wrong-arm / set the edge) and the kick-out
   contest (puller vs EMOL) don't exist; bounces should be possible and punished by the force player.
12. **Stats to measure tuning:** log TFL+no-gain rate by concept and front, YBC and YAC per carry (targets
   ~1.5 / ~2.9), success, explosive (15+) rate ~3–4%, depth of tackle ~4 yd — `docs/tuning-*.txt`.

---

## Sources

- https://www.pff.com/news/fantasy-football-finding-an-edge-in-offensive-run-concepts-2023 — PFF: concept YPC 2020–22, IZ+OZ ≈50%, duo 16.3%, draw 3.04%, team leaders 2022.
- https://www.pff.com/news/breaking-down-pffs-run-concepts — PFF definitions of OZ, IZ, power, counter, duo, trap.
- https://www.pff.com/news/nfl-how-to-attack-even-fronts-in-the-running-game — PFF 2016–21: concept YPC by over/under front and 1-/3-tech side.
- https://www.pff.com/news/pro-top-nfl-offenses-by-run-concept — PFF 2017: counter 4.1% of runs.
- https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons — RPO rate 2016–25, success vs non-RPO, handoff share, team leaders, situational usage.
- https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season — 2024: YAC 2.94, rushing success 30.13%, RPO EPA −0.047.
- https://www.pff.com/news/nfl-is-evolving-five-schematic-trends-that-have-shaped-the-2025-season — 2025 motion 64.0%, RPO 8.1%, heavier personnel.
- https://www.matchquarters.com/p/front-families-nfl-run-defense-data-mechanics — PFF 2025 run defense by front: YPC, EPA, TFL+NG, stop rate.
- https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots — run blitz/sim pressure rates, negative-play rate static vs blitz, duo+IZ vs blitz, 7-man box share.
- MatchQuarters (Dec 2025, via search summary) — ~60/40 zone/gap; spill in light boxes cut gap YPA 4.69 → 3.99.
- https://sumersports.com/the-zone/translating-zone-and-gap-run-schemes-from-college-to-pro — 2024 team scheme leaders by IZ/OZ/duo/power; college runs more counter.
- https://www.fantasypoints.com/nfl/articles/2025/statistically-significant-rushing-scheme-fits — 2021–24 concept splits (paywalled; numbers via search snippet: OZ explosive share, IZ 4.15 YPC).
- SIS data via fantasy research summaries (search) — duo 4.4/game, 43.5% success (2023); zone 27.7/game, 37.3% success.
- https://sports.yahoo.com/lions-others-using-gap-run-130258239.html — 2022 DET 50 backside-puller runs (SIS), blitz 25.3%.
- https://jonsvec.substack.com/p/box-vs-spill — box vs spill definitions and trade-offs.
- https://jonsvec.substack.com/p/power-run-fits and https://jonsvec.substack.com/p/defending-split-zone — gap-run and split-zone fits.
- https://www.afca.com/?p=11886 — spill player / force / vice roles in 7-man fits.
- https://global.espn.com/nfl/story/_/id/41217438/how-running-qbs-changed-nfl-dual-threat-history-value-scramble-stats-future — EPA per QB rush +0.16 vs RB −0.05 (2023).
- https://theanalyst.com/articles/should-nfl-teams-be-playing-out-of-the-shotgun-in-short-yardage-situations — short-yardage success under center 71.5% vs shotgun 58.6%.
- https://www.nbcsports.com/fantasy/football/news/article-going-deep-stop-running-it-middle — 2019 outside-run rates and EPA by team.
- https://www.actionnetwork.com/education/stuff-rate-definition-how-utilize-metric-when-looking-defenses-betting-daily-fantasy — stuff-rate definition, 2020 team range 10.1–23.9%.
- https://www.joebucsfan.com/2025/06/bucs-solid-run-blocking — Sharp data: team stuff rates 13–23%, most 15–19%.
- https://www.fanduel.com/research/most-elusive-nfl-running-backs-entering-2025 — JAX lowest YBC (0.9), individual YAC.
- https://ftnfantasy.com/?p=135167 — Henry YBC 1.8 (2023) → 3.3 (2024).
- https://www.pff.com/news/nfl-philadelphia-eagles-spread-to-run-offense-jalen-hurts-2021 — PHI zone-read usage.
- https://mikelounsberry.substack.com/p/identifying-run-blocking-concepts — tracking-data classifier for zone / man / gap (lineman speed is the strongest signal).
- RotoBaller NGS review (search snippet) — stacked box (8+) faced ~22% of rushes (unverified).
