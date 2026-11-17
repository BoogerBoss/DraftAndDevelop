# 05 · Defensive philosophies and fronts (modern pro, 2015+)

Researcher slice: defensive systems as philosophies, and the mechanics of fronts, gap fits, stunts,
slants and box counts. Written 2026-11-17 for the play sim (`docs/rulebook.md`) and management
(`schemes.json`, `positions.json` roles). Figures carry year and source; **[est]** marks my own
estimate where I couldn't find a public number.

## Summary

The modern NFL defence is built around one trade: **how many players to commit to the run (box
count) versus the deep pass (safety shell)**. Since about 2018 the league has gone lighter and
wider: six-or-fewer-man boxes rose from about 53% of snaps (2019) to about 58% (2023-24, TruMedia),
and two-high shells from about 27% to about 35% of dropbacks. The Fangio tree drove this. It shows two
high safeties and a six-man box, then gets the missing run fitter back with **odd spacing** (a five-man
surface such as tite, 4i-0-4i, which closes the B gaps) and a safety who rotates down late. The
counter-trend is pressure: Martindale's Ravens blitzed 55% in 2019; Flores's Vikings blitzed 50-64%
with 11% Cover 0 in 2023 (about 4% is league normal); and Macdonald-style simulated pressures (four
rushers, one of them a surprise) show up on about 27-32% of dropbacks. Fronts matter in measurable
ways. In 2025 PFF data, Bear fronts gave up 3.08 YPC (-0.21 EPA/run) against 3.65-3.97 for even
over and under base fronts; the same fronts in sub personnel gave up about 0.5-0.9 YPC more. Stunts
added about 6 points of pressure rate on third-down four-man rushes in 2017 (41.8% vs 35.8%). The
sim fits gaps by the nearest alignment only, from one fixed even look (DTs about 2i, DEs wide 5).
The first things to build are: a **front call** (an alignment table by technique), **assigned gaps
by front** rather than by the nearest gap, **force and alley roles from the coverage**, a **two-gap
technique**, and **slants and stunts** as line movement at the snap. Formation width (tight ends, a
D gap) and gap-scheme runs come next. Without them most front choices can't show their trade-offs.

---

## 1. The vocabulary: techniques, gaps, fronts

### 1.1 Alignment techniques (numbering used in most NFL rooms)

Numbers run from the center outward and mirror on each side. An "i" means the inside shoulder.
Teams' conventions for 6, 7 and 8 differ, so the 6/7/9 meanings below are the most common pro ones.

| Tech | Where | Usual gap (one-gap) | Sim y (yd from center; OL at 0, ±1.5, ±3.1) |
|---|---|---|---|
| 0 | head-up on center | both A (two-gap) or one A | 0 |
| 1 / shade | outside shoulder of center | A | ±0.5 |
| 2i | inside shoulder of guard | A | ±1.2 |
| 2 | head-up guard | A or B (two-gap) | ±1.5 |
| 3 | outside shoulder of guard | B | ±2.0 |
| 4i | inside shoulder of tackle | B | ±2.7 |
| 4 | head-up tackle | B or C (two-gap) | ±3.1 |
| 5 | outside shoulder of tackle | C | ±3.7 |
| 6 / 6i | head-up / inside tight end | C (or D) | TE ±4.6 (only with a TE) |
| 7 | inside shoulder of TE (no TE: a tight 5 / "ghost 7") | C | ±4.3 |
| 9 | outside shoulder of TE | D / contain | ±5.3 |
| wide 9 | 1.5-2+ yd outside the last man, often angled in | D / contain, rush first | ±6.0 to ±7.0 |

DL depth is about 0.8 yd off the ball in the sim already. Linebacker techniques use the same numbers
at 4.5-5.5 yd (a "30" lines up over the guard, a "40" over the tackle, a "50" outside the tackle).

**The sim today** (rulebook §1): DTs at ±0.9 sit between 1 and 2i, and DEs at ±4.3 sit in a wide 5
or ghost 7. With no tight end that is a four-down **even** look with both B gaps open (open
"bubbles"). It is a reasonable default nickel front, but it is the only one.

### 1.2 Gaps and gap count

- **Gaps:** A is center to guard, B is guard to tackle, C is outside the tackle, D is outside a
  tight end or wing. Run gaps per formation:
  - 2x2 with no TE (the sim's only formation): A A B B C C = **6**.
  - Plus one TE: **7**. Two TEs, one to each side: **8**. Plus a fullback lead or wham: the gap
    count stays the same, but a blocker is added.
  - **Plus a QB read (zone read, RPO keeper): +1 (the QB is a runner).** This is why spread option
    breaks "plus-one" box math.
- **Gap integrity:** every gap has exactly one owner on every snap, and the owner is defined before
  the snap. A one-gap player owns one gap. A **two-gap** player owns the gaps on both sides of the
  blocker he's head-up on. He controls the blocker (lock out, eyes in the backfield) and sheds to the
  side the ball goes. One two-gapper "saves" a defender, which is how a 3-4 with two-gapping DL can
  play a seven-man box against eight gaps.
- **Box math (the core of the light-box era):** the box is the defenders inside about the tackle box
  plus 1-2 yd, within about 6-8 yd of the ball. Gap-sound against a 6-gap 2x2 set needs 6 fitters, or
  5 plus a two-gapper. Against 11 personnel with a TE (7 gaps) a 6-man box is **one short**. The
  seventh fitter comes from: (a) a safety rotating down or an inverted fit (the alley player); (b) a
  two-gapping DL; or (c) the offense wasting a blocker on someone who doesn't need it. The offense's
  counter is to "run where the numbers are": with 6 in the box vs 5 OL plus a TE, the RB has a
  hat-on-hat run with the QB not blocking.

### 1.3 Front families (four-down language, strength = the TE or call side)

| Front | Interior | Edges | Off-ball box | Key trait |
|---|---|---|---|---|
| **4-3 Over** | 3 tech to strength, 1/shade to weak | 5 or 6/9 strong, 5 weak | Sam (over TE or apex), Mike (30 weak or 10), Will (50 weak) | strength-side penetration; both B gaps covered by a DL only on the strong side |
| **4-3 Under** | 3 tech to **weak**, shade (1) to strength | 5 strong (or Sam on the line at 9/7), weak 5 or wide | Mike 30 strong, Will 30 weak; Sam walked up to the line | Sam on the line gives a 5-man surface to strength; Pete Carroll's Seattle base |
| **Even / "4-3 Wide"** | both DTs in 2i or 3 | both 5 | 2 LBs stacked over the guards | balanced; open bubbles let LBs flow (sim default) |
| **Wide 9 (attack 4-3)** | 3 + 1 or 3 + 3 | both 9 / wide 9, rush first | LBs fill the huge C/D gaps behind | max edge speed; inside runs get creases (Schwartz, Washington; 2015-20 Eagles) |
| **Okie 3-4** | 0 nose two-gaps | 5 techs (two-gap ends), OLBs 9/7 | 2 ILBs over the guards | classic two-gap; needs a 330 lb nose |
| **Tite / Tuff (odd, 3-down interior)** | 4i-0-4i | OLBs/edges at 7-9 | 2 ILBs over the guards, fitting A or C | **five-man surface, B gaps closed by DL**; the funnel Fangio-tree defences favor vs wide zone and QB iso |
| **Mint** | 4i-0-4i (or 2i-0-2i) in nickel | edges at 5/7 | 1-2 off LBs + nickel | tite spacing in sub personnel; interior heavy [names vary by staff] |
| **Penny (5-1 nickel)** | 4i/0/4i with edges on the line | 2 edges | 1 Mike + nickel | Packers-style five-man surface in nickel (MatchQuarters) |
| **Bear (46)** | 3-0-3: both guards and center covered | edges wide (5/9) | LBs over the tackles/TE, SS in box | no vertical double teams inside; most TFLs; weak to perimeter/outside zone |
| **Even-to-odd ("walk/solid", "eat")** | even pre-snap, shift or slant to odd spacing at the snap | | | the disguise version: shows bubbles, closes B gaps post-snap (Saints, 49ers) |

Even vs odd isn't the number of DL. It's **spacing**: "odd" means a defender is on the center and
both B gaps are closed; "even" means the center is uncovered and there are bubbles at the B gaps.
A 4-2-5 nickel with a 4i-0-4i look plus two edges is odd. A 3-4 with 2i-2i is even (MatchQuarters
makes this point repeatedly).

---

## 2. Philosophies

Each section follows the brief: identity · personnel and ratings · structure · assignment rules ·
data · strengths and counters · data fields. Rating names follow `positions.json` (anchor,
double_teams, block_shedding, get_off, technique_rush, power_rush, speed_rush, shoots_gaps, strength,
tackling, pursuit, play_recognition, zone_coverage, hit_power, anticipation).

### 2.1 4-3 one-gap (Over / Under), "Seattle single-high family"

- **Identity:** one gap per man, attack with the DL, keep it simple so linebackers play fast. Pair it
  with a single-high safety (Cover 3, Cover 1) so the eighth man (the strong safety) is in the run
  fit. Seattle under Pete Carroll (2010-23) is the model. Its offshoots spread through Gus Bradley
  (JAX, LAC, LV, IND), Dan Quinn (ATL, DAL, WAS), Robert Saleh (SF, NYJ) and the Kris
  Richard / Joe Woods coaches. Core belief: rush 4, play sound zone or man-match, don't give up
  explosives, and tackle well. Shells are simple and disguise is light.
- **Personnel:**
  - 1-tech/NT: anchor, double_teams, strength.
  - 3-tech (the "money" DT): get_off, shoots_gaps, technique_rush.
  - LEO (weak edge, wide 5 / 7): speed_rush, get_off.
  - Big end (5 strong): anchor, block_shedding.
  - Sam on the line (Under): edge setting, zone_coverage.
  - Mike: play_recognition, tackling. Will: pursuit, speed, zone_coverage.
  - Box SS ("Box" safety role): tackling, hit_power, play_recognition.
  - FS ("Single high"): speed, range.
  - Long corners for press-bail Cover 3.
- **Structure:** base Under vs 21/12, Over in nickel. Seven men in the box plus a rotated SS gives
  8 vs 21 personnel. Calls: front plus stunt plus coverage; MOFC (middle of field closed) on most
  snaps.
- **Fits (Under vs 11 personnel, TE right = strength):**
  - Strong side: Sam on the line at 9 has D/contain; the strong DE at 5 has C; the shade at 1 has
    strong A.
  - Weak side: the 3-tech has weak B; the weak DE/LEO at 5 or wide has weak C/contain.
  - LBs: Mike has strong B; Will has weak A.
  - Secondary: the SS (Cover 3 sky) rotates down to the strong side as alley/force; the corners
    have the deep thirds; the FS has the middle third and fills the cutback alley late.
  - Over is the mirror image, with the 3 to strength and the Sam as an apex with D/force.
- **Data:** Seattle published no front rates I could source. Coverage context: Cover 3 is still the
  league's most-used coverage, at 33.7-36.5% of dropbacks in 2021-24 (TruMedia via CBS). Single-high
  coverage (C1 + C3 + C0) fell from about 65% (2019) to about 58% (2024) by the same table.
  Seattle's single-high share was well above league average through 2021 **[est ~70%+]**.
- **Strengths and counters:**
  - Strengths: sound against downhill power and gap runs with eight hats; simple, so it plays fast;
    durable against inside runs.
  - Weaknesses: single-high is predictable (offenses attack the seams and curl/flat with Cover 3
    beaters); it is vulnerable to play-action off a heavy box; the 3-tech's B-gap penetration can
    be trapped or wham-blocked.
- **Data fields:** `frontMenu {under: .40, over: .35, even: .10, bear: .05, okie/tite: .10}` in base
  personnel, `{over: .55, even: .30, mint: .10, wide9: .05}` in nickel; `gapStyle: one`;
  `twoHighRate .25`; `boxTarget vs 11: 7 (SS down)`; `stuntRate .20`; `slantRate .12`.

### 2.2 Wide-9 / attacking 4-3 (Schwartz family)

- **Identity:** the DL is the defence. Ends align very wide (9 or wider) and **rush on the snap**:
  "get off, get upfield." The goal is to win one-on-ones with speed, never let the end get reached,
  and accept creases inside as the price. Jim Schwartz (TEN 2001-08, DET, BUF, PHI 2016-20, CLE
  2023) called it "attack," not wide 9. In his view it is a technique for passing downs plus some
  run downs, not the whole defence. On early downs his Eagles were mostly 4-3 over/under
  (Phillymag; Inquirer). He argued for it over two-gapping because it lets linemen play fast.
- **Personnel:**
  - Edges: speed_rush, get_off, acceleration, bend. Size is less important.
  - DTs: two penetrators (get_off, shoots_gaps), one of them a 3-tech.
  - LBs must be **downhill run-fitters**, because the C gap behind a wide 9 is huge: block_shedding,
    tackling, play_recognition, speed.
  - Safeties: sound tacklers in the alley.
- **Fits:** the DE at wide 9 has contain/D. The C gap falls to the Sam or Will (a "fold" LB), so the
  LBs play "fast flow" through C. The DTs are A/B penetrators. Most snaps rush only four, so pressure
  depends on the four. Stunts are heavy, because wide ends set up the T-E loop inside.
- **Data:** no clean public rates. Schwartz's 2017 Eagles were a top run defence (league-best rush
  yards/game that year, per many outlets) despite the reputation, which shows the "wide 9 leaks the
  run" claim depends on LB quality. Four-man rush rate in this family is high, **[est] 75-80% of
  dropbacks**, and blitz rate low (~20%).
- **Strengths and counters:**
  - Strengths: elite pass rush with four, so seven can cover; edge speed punishes slow-developing
    play-action.
  - Weaknesses: inside zone and trap/draw through the B/C gap; screens and draws vs an upfield
    rush; mobile QBs escape through vacated lanes; the wide end can be blocked by a TE or chipped.
- **Data fields:** `edgeWidth: wide9`, `rushFirstEdge: true` (the edge reads run late),
  `stuntRate .25`, `blitzRate .20`, role weights pushed to Edge "Speed rusher" and LB "Run stopper".

### 2.3 3-4: two-gap (classic) vs one-gap (Phillips)

- **Two-gap identity:** linemen play head-up (0, 4 or 5-tech), lock out, read, and shed to the
  ball. Three DL control five OL, which keeps both inside linebackers clean to make tackles. The
  roots are Parcells and Belichick. By 2015 a pure two-gap 3-4 was rare: PFF called the league
  "a one-gap landscape" and said the two-gap 0-tech nose was nearly extinct. The **hybrid** survives:
  the nose two-gaps or plays a "read" technique, and the 4i/5s and OLBs one-gap.
- **One-gap 3-4 (Wade Phillips, Bum Phillips roots; Wade's DEN 2015, LAR 2017-19):** a 3-4 by
  personnel, but the DL attack single gaps from shade/3/4i alignments. The OLBs are edge rushers
  (Von Miller, DeMarcus Ware, Khalil Mack style). In practice it plays like a 4-3 over/under with
  stand-up ends. Aaron Donald was the 3/4i penetrator in this system.
- **Personnel:**
  - Two-gap NT: anchor, strength, double_teams, weight 320+. Two-gap DE (5-tech): anchor,
    block_shedding, length (arm).
  - One-gap version: those slots become penetrators.
  - OLBs: speed_rush or power_rush, plus edge setting, plus some zone_coverage (they drop on fire
    zones).
  - ILBs: tackling, block_shedding (if the DL don't keep them clean, they eat guards).
- **Fits (Okie two-gap vs 11, TE right):**
  - DL: the nose has both A gaps; each 5-tech end has the B and C gaps on his side, reading the
    tackle.
  - OLBs: the strong OLB at 9 has D/contain; the weak OLB has C/contain weak.
  - ILBs: Mike and Will are "free," flowing to the ball and filling whatever opens (scrape, fold).
  - The strong safety adds an alley fit if MOFC.
- **Data:** the 2019 Patriots (multiple, 3-4 roots) played man coverage on 54% of snaps (SIS via NBC
  Sports Boston), the league high for a third straight year. One secondary source says they had two
  or fewer DL on the field on 68.9% of snaps, which shows how far "3-4" had moved from big men up
  front.
- **Strengths and counters:**
  - Strengths: two-gapping beats zone-blocking combos that rely on displacing a one-gapper; it holds
    up against cutbacks; and it disguises the fourth rusher.
  - Weaknesses: two-gappers rush the passer poorly (they read first). It is scarce, because big,
    strong, disciplined linemen are rare. It is soft against quick perimeter runs and spread.
- **Data fields:** `gapStyle: two` (NT only: `hybrid`), `dlTechWeights {0: .5, 4i: .3, 5: .2}`, role
  mapping NT, LDE/RDE (5-tech), OLB.

### 2.4 Fangio tree: light-box, two-high, odd spacing

- **Identity:** stop the explosive pass first and make the offense drive 12-14 plays ("the offense
  has to be perfect for 14 plays; the defence needs one," Evero via Dusty Evely). Show two high
  safeties on nearly every snap. Rotate late into Cover 3, Cover 1 or quarters variants, and play a
  **six-man box with odd spacing** to make runs bounce to the linebackers and a rotating safety.
  Pressure comes rarely, and mostly as simulated pressure. The tree: Fangio (CHI 2015-18, DEN HC,
  MIA 2023, PHI 2024-), Brandon Staley (LAR 2020, LAC), Ejiro Evero (DEN, CAR), Joe Barry (GB
  2021-23), Raheem Morris (LAR 2021-23), Chris Shula, Jesse Minter partly, Sean Desai, and others.
- **Core beliefs:**
  1. Disguise beats scheme. Pre-snap the QB sees two high safeties every time ("Match-Quarters:
     single-high and two-high from one umbrella").
  2. Keep the ball in front, with the light box as a deliberate trade.
  3. **Spacing beats numbers.** A five-man surface (tite 4i-0-4i plus two edges, or Penny in
     nickel) closes the B gaps. That "funnels" wide zone and QB iso inside to unblocked LBs, so six
     in the box can fit seven gaps.
  4. The **"plus-one" comes late:** a safety "spins" down slowly after the snap (jogging, not
     flying, so as not to be washed out or fooled by play-action). That is the Packers/Texans
     example in Dusty Evely's write-up.
- **Personnel:**
  - Edges who set hard edges and can drop: anchor, block_shedding, zone_coverage.
  - Interior 4i/2i "reading" DL: anchor, block_shedding, play_recognition. Less penetration.
  - A nose who can hold the center.
  - Two smart off-ball LBs: play_recognition, tackling, zone_coverage.
  - Interchangeable safeties ("Two high" role): range, play_recognition, tackling, because either
    can spin down.
  - Corners: zone_coverage, pattern-match technique.
- **Structure:** fronts are "Ni" (four-down nickel, Fangio's most-used in Denver), tite/okie odd in
  base (Staley favored the five-man look), and Penny/mint in nickel. Coverages are quarters, Cover 6,
  Cover 3 rotated from two high, and "Cover 9" (a rotation). The Eagles in 2024 played the league's
  highest Cover 6 rate and its lowest Cover 2 rate (Sharp).
- **Fits (tite vs 11 personnel, light box of six: NT, two 4i, two edges, one Mike, plus a second LB
  or nickel as the sixth):**
  - DL: the NT (0) has both A gaps or the strong A (by call); each 4i has his B gap.
  - Edges: the 7/9 edges are C/D, the force/contain players, who **squeeze** zone blocks.
  - LBs: Mike has the A gap away from the nose's call (or is free); the second LB or nickel has
    the weak C/fold.
  - The **rotating safety is the alley/plus-one** to the call side; the other safety is deep or
    has the cutback alley.
- **Data:**
  - League light-box rate (≤6 in the box): 53.2% (2019), 54.0%, 54.6%, 54.1%, 57.8% (2023),
    57.7% (2024 through week 2). EPA/rush against the defence by the same TruMedia table: -0.04,
    -0.06, -0.03, -0.01, -0.06, -0.06.
  - A second CBS series (definition unclear, probably all snaps) shows the light box rising from
    52.5% (2017) to 62.4% (2023) and 61.3% (2024).
  - Two-high rate: 26.8% (2019) to 34.9% (2024).
  - Fangio's 2024 Eagles sent 5+ rushers on about 18% of dropbacks (second lowest; another count
    has 19.5%, 27th), had a four-man rush rate of 82.9% (league high), and played zone on 73% of
    pass plays (Sharp). They allowed the second-fewest points per game and won the title.
  - Light-box early-down runs stopped at or behind the line: 13.3% (2020) vs 16.4% (2024). Light
    boxes got **better** at stopping runs as fits matured (CBS/TruMedia).
- **Strengths and counters:**
  - Strengths: deep passing collapsed vs two-high (aDOT 7.8 yd in 2020 to 6.6 in 2024; 20+ yd
    throws 11.6% to 9%).
  - Weaknesses: physical, heavy-personnel running (12/13/21, under-center outside zone, gap/power
    with pullers) that forces the light box to fit with safeties. The league's run rate rose
    (34-36% of plays in 2019-23 to about 40% in 2024 per the table), offensive formation width
    shrank (28.1 yd in 2016 to 21.7 yd in 2026 per Defector), and PFF 2025 reports "the sixth
    offensive lineman" returning. Also vulnerable to patient offenses with an accurate quick game,
    and to underneath crossers.
- **Data fields:** `twoHighPreSnap .85`, `rotateLateRate .45`, `lightBoxRate .70`,
  `frontMenu {tite: .30, ni_even: .35, penny/mint: .20, under: .10, bear: .05}`,
  `simPressureRate .12`, `blitzRate .18`, `safetySpinDelay` (a skill and tendency),
  `gapStyle: hybrid (read 4i)`.

### 2.5 Ravens / Martindale pressure family (overload and Cover 0)

- **Identity:** dictate to the offense with volume pressure. Use amoeba / "NASCAR" fronts with
  stand-up rushers milling, overloads, double A-gap mugs, and Cover 0/1 behind. Belief: protection
  rules break if you present more potential rushers than they can ID, and a hurried QB can't punish
  man coverage. Roots: Rex Ryan / Rob Ryan, Dean Pees. Leaders: Martindale (BAL 2018-21, NYG 2022-23,
  Michigan 2024+).
- **Personnel:**
  - Man corners: man_coverage, press, speed. Many DBs.
  - Versatile "rush or drop" LBs and safeties: get_off, speed_rush, zone_coverage.
  - Interior DL who can twist.
  - A deep FS with range (Earl Thomas, 2019).
  - A box/big nickel who blitzes well: get_off, shoots_gaps.
- **Structure:** 0 or 1 down linemen with 5-7 players on the line at the snap. Double-A mugs;
  six- and seven-man pressures; "bluff and bail" (show 7, rush 4).
- **Fits:** pressure is a **run defence** too. Every blitzer owns his gap ("run through the gap")
  and the man defenders fit late. Against the run, an overload to the call side makes run-away and
  cutbacks the weakness, and a missed fit is a long run because nobody is deep.
- **Data:** 2019 Ravens blitz rate 54.9% (PFR), the only team over 50%; TB second at 43.4%. Their
  pressure rate was only 15th (23.4%), so blitz volume doesn't equal pressure. 2022 Giants: 39.7%
  blitz (league high; ARI second, 34.5%), Cover 1 on 41.3% of snaps and Cover 2 on 11.4% (league
  low) through midseason. League Cover 0 is about 3.3-4.1% of dropbacks (2019-24 TruMedia).
- **Strengths and counters:**
  - Strengths: beats young QBs, slow-setting lines, and offenses that can't hot-throw; it makes
    third-and-long nearly impossible.
  - Weaknesses: quick game, screens, max protection with deep shots, and QB scrambles (man defenders
    turn their backs). Runs into Cover 0 split: a correct gap guess gives a stuff, a wrong one a
    touchdown.
- **Data fields:** `blitzRate .45-.55`, `cover0Rate .08-.12`, `manRate .55`,
  `amoebaRate .20` (the share of snaps with ≤1 DL in a stance),
  `frontMenu {mug/double_A: .25, okie: .25, over: .20, amoeba: .20, bear: .10}`.

### 2.6 Flores pressure family (simulated and 0-pressure hybrid)

- **Identity:** Belichick-trained. Uses heavy pre-snap mugging, then a mix of real all-out pressure,
  simulated pressure (show 6-7, rush 4 with a surprise rusher), and **"zero drop"** (rush 3-4, drop
  8). The QB can't tell blitz from drop. Flores at MIA as head coach (2019-21) and MIN DC (2023+).
- **Personnel:** stand-up "rush or drop" players everywhere (Edge "Outside linebacker", LB
  "Blitzer", safeties with get_off), man corners, smart safeties. **The roster is generic. The
  scheme does the pressure.**
- **Data:**
  - 2023 Vikings: blitz 50.7% (FTN, with a rush-four rate of 30.3%), or 64% if counting >4 rushers
    (SIS). Simulated pressure plus blitz came on 58% of dropbacks (392/676), first in the NFL.
  - Cover 0 on about 11% (by far the league most).
  - The results were mixed: 21st in pressure rate and 29th in DVOA on 6+ rushes. 2024 was much
    better.
  - Defector, citing PFF for the 2026 season to date, has the Vikings at **76.9% blitz** (WAS second
    at 52.1%). The median team's blitz rate hasn't risen.
  - League five-man-front usage is 34% in 2026 (never above 31% before), driven by tighter
    formations.
- **Strengths and counters:** same as 2.5, plus protection confusion. Counters: empty quick game,
  slide protection with hot rules, mobile QBs, and screens.
- **Data fields:** `simPressureRate .25-.33`, `blitzRate .50+`, `mugRate .40`, `dropEightRate .08`,
  `cover0Rate .10`.

### 2.7 Simulated-pressure / Macdonald hybrid (Ravens 2022-23, Seattle 2024+)

- **Identity:** Martindale's look with Fangio's risk control. Show pressure and rush four with
  rotated coverage behind (Cover 3 or quarters "sim" with a creeper), then two-high shells with
  heavy disguise. Lots of **"tag"** pressures (a DL drops into a hook while a DB rushes).
- **Data:** the 2023 Ravens' simulated pressure rate was 32.1% through 7 weeks (4th, PFF) and
  27.4% for the full season (analyst via Heavy). Their blitz rate was 29.4% (15th) in the same
  seven-week sample. They led the league in sacks (60) in 2023 (widely reported).
- **Data fields:** `simPressureRate .27-.32`, `blitzRate .28`, `twoHighPreSnap .60`,
  `dlDropRate .10`, with the front menu broad (under, tite, mug, even).

### 2.8 Hybrid / multiple game-plan defence (Belichick, Patriots 2015-23)

- **Identity:** no fixed identity. **Take away what the opponent does best** each week (the top
  receiver, a run concept, a protection weakness). Many fronts and personnel groups, with roles
  defined each week. Built on man coverage (2017-19 league leader, 54% in 2019), a two-gapping nose,
  and both one- and two-gap fronts. Pass-down fronts often have 0-2 DL. The "Big nickel" and box
  safety roles are central.
- **Personnel:** high anticipation and play_recognition everywhere; versatile safeties; man corners;
  smart LBs who rush and drop.
- **For the sim/management:** the philosophy is mostly a **game-plan effect**: the front and
  coverage weights shift per opponent (attack their top run concept or best receiver). That needs
  opponent tendencies (rulebook §20 lists them as not built). Data fields: `multiplicity 0.9` (front
  weights reset weekly), `gamePlanTilt` (how far weights move toward the counter of the opponent's
  top tendency), `manRate .50`.

---

## 3. Front mechanics in detail

### 3.1 One-gap vs two-gap play (what changes for a sim)

| | One-gap (penetrate / "attack") | Two-gap (control / "read") |
|---|---|---|
| Alignment | shade or shoulder (1, 2i, 3, 4i, 5, 7, 9) | head-up (0, 2, 4, 6) |
| First step | into his gap, attacking the blocker's half | hands first, lock out, eyes in the backfield |
| Win | backfield penetration, TFLs | the blocker doesn't move, then he sheds to the ball side |
| Run risk | washed out of a gap he doesn't own; trapped; cut back behind him | slow to get off; rarely a TFL |
| Pass rush | good (already rushing) | poor (reads first: a 0.2-0.4 s delay) **[est]** |
| Ratings | get_off, shoots_gaps, acceleration, technique_rush | anchor, strength, block_shedding, arm length, play_recognition |

Sim proposal: two-gap scales the win-roll outcomes. Penetration chance x0.35; "held" becomes
**controlled** (he isn't driven: drive 0 instead of 45%), and his late shed goes **to the ball side
he chooses** with no cutback penalty. He counts as filling **both** adjacent gaps for the back's
room score until he is beaten (rulebook §17 room). See §5.

### 3.2 Gap fits vs each run family (who has what)

The force, alley and cutback roles are the run-fit vocabulary:
- **Force/contain:** the outside-most fitter. He keeps the ball inside, turns it back, and never
  gets hooked.
- **Spill:** the edge wrong-arms the kick-out or puller and spills the ball wider, to the alley and
  force players.
- **Box ("squeeze and box"):** the edge takes on the kick-out with his outside arm free and turns
  the ball back inside to the LBs.
- **Alley:** the next fitter, between the force and the box (usually a safety or apex).
- **Cutback:** the backside A/B gap, the backside LB, the backside safety.

Who is force and alley depends on **coverage**:

| Coverage | Force (playside) | Alley | Cutback / deep fill |
|---|---|---|---|
| Cover 3 sky (SS rotated down) | SS / buzz safety | Will/Mike scraping | FS, backside LB |
| Cover 3 cloud (corner squats) | corner | SS | FS |
| Cover 2 / Tampa 2 | corner (cloud) | safety (half-field alley, late) | backside LB; Mike in Tampa |
| Quarters | apex/OLB/nickel (or the edge) | **the safety** (quarters safeties are run-first alley players) | backside safety |
| Cover 1 / 2-Man | DE/OLB contain | FS (Cover 1) or nobody (2-Man) | robber, backside LB |
| Cover 0 | blitzing edge | none (everyone has a gap) | none |

Run families (the sim builds IZ, OZ and dive today; the rest need offense work):

| Run | Blocking | Key defensive rule |
|---|---|---|
| Inside zone | combo/double teams climb to LBs, aiming at the B gap | DL **don't get reached** (cross the face of the blocker toward the playside gap if he steps playside); LBs fit fast and downhill; backside DE squeezes and holds the cutback (C/B) |
| Outside zone | reach blocks toward the sideline; the back reads bounce/bang/bend | **the edge must set a hard edge**; spill or force, never get reached; playside DL get "across the face"; backside fits own the cutback; odd fronts (closed B gaps) answer it best |
| Duo / power-duo | double teams on both sides, no puller | DL anchor against doubles; LBs **take on the climbing lineman** square; safety is the plus-one |
| Power / counter / G-lead | down blocks, a pulling guard or tackle kicks out or wraps | DL **squeeze** the down block (close space); the edge spills or boxes the kicker by call; the LB "replaces" the gap vacated by the puller; follow the puller (pull read) |
| Trap | an unblocked DL is trapped by a guard | DL feeling "no one blocking me" closes inside, wrong-arms the trapper |
| Iso / lead | FB on the LB | LB attacks the FB at the line in his gap (spill or box per call) |
| Read option / RPO keeper | the end man is unblocked | **QB-player vs dive-player** called ("scrape exchange": the DE crashes the dive, the LB scrapes to the QB); the extra gap must be covered (light boxes are short a man here) |
| Toss / sweep / crack | the WR cracks the LB/safety; the corner replaces | **crack-replace**: when the WR cracks inside, the corner replaces him as force |

### 3.3 Stunts and twists (line games)

All of them swap rush lanes between two or more rushers aligned within about 2 yd of the line.
The **penetrator** crosses first: he picks the blocker or attacks the far shoulder to pull two
blockers. The **looper** delays, then comes around behind (definitions from Surma/Wiley, 2021
tracking data).

| Game | Penetrator | Looper | Purpose |
|---|---|---|---|
| T-E ("Tex", tackle-end) | DT crashes outside into the OT's inside shoulder | DE loops inside behind him into the B/A gap | beats a tackle who sets wide vs a speed end; most common |
| E-T ("Ex", end-tackle) | DE crashes inside through the B gap | DT loops outside to the C gap | beats a guard who helps inside; against a slide away |
| T-T ("twist", "Ton/Nut") | one DT crashes across the center/guard | the other loops behind | interior; beats centers who help |
| E-E / NASCAR games | stand-up rushers cross on pass downs | | sub-package pass rush |
| 3-man games (wrap, "Pirate") | | | rare; vs slide protection |
| Blitz + stunt | a DL penetrates while an LB or DB loops | | pressure packages (fire zones) |

Run-down stunts work like slants (they take gaps rather than lanes). A **"run stunt"** exchanges
gaps (DT goes to C, DE to B) and must be matched by an LB gap exchange.

**Data:**
- PFF 2017, third downs, four-man rush: pressure 41.8% with a stunt vs 35.8% without; sacks 9.1%
  vs 6.9%. Blitzing: 51.8% vs 47.3%; sacks 10.9% vs 9.5%. But unpressured YPA was 7.5 vs a stunt
  vs 7.1 without, because rushers out of their lanes give the QB room.
- Most stunt snaps in 2017: TEN 262, ARI 248, NE 242, SEA 227, DAL 226. With about 600-650
  dropbacks faced, that is roughly a 35-40% share **[est; PFF's definition may include blitz
  stunts]**.
- Best stunt pressure rate, 2017: PIT 50.9%.
- 2024, stunt pressure rate: LAR 51.4% (fifth-highest stunt rate), CLE/MIN/CHI 48.6%, GB 46.7%
  (PFF).
- Seattle stunt usage 24.5%, third in the NFL (a source with the year unclear).
- **League-wide stunt rate: [est] 15-25% of dropbacks with a designed DL game** (SIS has charted
  stunts on every pass play since 2023, but I found no public league rate).

The OL counter is to **pass off** stunts (zone the twist: the guard and tackle each stay in their
lane and exchange the rushers), which needs anticipation and communication. Stunts beat man/BOB
protection and slide-away, and lose vs 3-step quick game (pressure arrives late, at 2.5-3.0 s).

### 3.4 Slants, angles and movement at the snap

- **Slant:** the whole line steps one gap in the call direction at the snap (e.g. "slant strong":
  each DL moves to the gap toward the strength). **Angle:** one or two DL move one gap; an LB
  exchanges. **Pinch:** the ends slant inside; **loop:** a DL moves outside two gaps.
- **Purpose:** beat zone-blocking reads (the OL steps to where the DL *was*), create penetration,
  and get into odd spacing from an even look (MatchQuarters: "walk/solid", "blood" under-to-over
  movement, nose lag).
- **Risk:** a slant away from the run opens cutback lanes, and the backside LB must "replace" the
  gap the DL vacated.
- **Data: [est]** on early downs NFL defences move the line (slants, angles or a run stunt) on about
  10-20% of snaps. Saints- and 49ers-style "move" fronts are above that. No public charting found.
- **Line movement vs run outcome [est]:** movement into the run gives TFL rates of about 25-30%
  (similar to Bear); movement away gives explosive-run rates about 1.5x normal. That fits the
  "volatile" profile of Bear and pressures in the MatchQuarters data.

### 3.5 Box counts vs run defence (what the data says)

- **Box count is mostly a function of offensive personnel.** PFF (2015-21) found box count highly
  correlated with personnel and formation (more TEs or backs means more box defenders), and only a
  **weak correlation between box count and rushing EPA** once you control for that. Offenses also
  choose runs into light boxes, so the raw splits are confounded.
- **Raw splits [est, from NGS/PFF-era memory, ~2018-22]:**
  - YPC vs 8+ box about 3.6-3.9; vs 7 about 4.2-4.4; vs ≤6 about 4.6-5.0.
  - EPA/rush vs ≤6 about -0.02 to +0.01; vs 8+ about -0.10, inflated by short-yardage and goal-line.
  - Success rate differences are smaller than the YPC gaps.
  - NGS calls 8+ in the box the "stacked box rate"; the league average for rushers is **about 22%**
    (RotoBaller; season unstated).
  - For context, Derrick Henry saw 8+ on over 50% of his carries in 2016-17.
- **TruMedia light-box series** (≤6, all snaps): see §2.4. The league EPA/rush against stayed
  between -0.01 and -0.06 as light-box rates rose 4.6 points. Light boxes didn't make runs much
  better, because fits adapted.
- **Front family, 2025 (PFF via MatchQuarters):**

  | Front | Personnel | Runs | YPC | EPA/run | TFL+no-gain | Stop rate |
  |---|---|---|---|---|---|---|
  | Even/Over | base | 2,749 | 3.65 | -0.109 | 16.8% | 55.0% |
  | Even/Over | sub | 4,833 | 4.52 | -0.030 | 16.0% | |
  | Under | base | 2,459 | 3.97 | -0.096 | 15.9% | 55.7% |
  | Under | sub | 1,793 | 4.43 | -0.045 | 15.3% | |
  | Bear | base | 426 | 3.08 | -0.206 | 23.0% | 44.8% |
  | Bear | sub | 152 | 3.58 | -0.153 | 24.3% | |

  - Sub fronts give up about 0.5-0.9 more YPC than base. Over/even suffers most in sub.
  - Bear is the most disruptive (about 23-24% TFL+NG) but volatile.
  - Under is the steadiest.
  - Usage share of these three families: Even/Over about 61%, Under about 34%, Bear about 4.5%
    (from the counts above).
- **Blitz rate vs early-down run defence** (MatchQuarters): teams blitzing <25% on early downs gave
  up a lower EPA/run (-0.201) than teams blitzing >25% (-0.091). The sign is surprising and the
  piece is paywalled. Treat it as "run pressures don't automatically stop runs."
- **ESPN run stop win rate** (the share of run snaps a defender beats his block or makes a tackle
  within 3 yd) is about 30% for DL (rulebook §16 already uses it).

---

## 4. Data suggestions (management: scheme library)

### 4.1 Defensive scheme entry, per philosophy

```jsonc
{ "id": "light_box_two_high", "label": "Two-high light box (odd spacing)",
  "family": "fangio",                // four_three_one_gap | wide9_attack | three_four_two_gap |
                                      // three_four_one_gap | fangio | pressure_overload |
                                      // sim_pressure | multiple_gameplan
  "gapStyle": "hybrid",              // one | two | hybrid: which slots two-gap (below)
  "twoGapSlots": ["NT"],
  "edgeWidth": "7",                  // 5 | 7 | 9 | wide9: the default edge alignment
  "frontMenu": {                     // by defensive package -> front -> weight
    "base_def":  { "tite": 0.35, "under": 0.25, "okie": 0.15, "over": 0.15, "bear": 0.10 },
    "nickel":    { "ni_even": 0.40, "penny": 0.20, "mint": 0.20, "under": 0.15, "bear_nickel": 0.05 },
    "dime":      { "even": 0.60, "nascar": 0.25, "mug": 0.15 } },
  "movement": { "slantRate": 0.10, "stuntRate": 0.18, "runStuntRate": 0.06,
                "stuntMix": { "TE": 0.45, "ET": 0.30, "TT": 0.20, "EE": 0.05 } },
  "box": { "lightBoxRate": 0.70, "rotateLateRate": 0.45, "plusOneVsHeavy": 0.6 },
  "shell": { "twoHighPreSnap": 0.85 },
  "pressure": { "blitzRate": 0.18, "simPressureRate": 0.12, "cover0Rate": 0.02, "mugRate": 0.10 },
  "runFit": { "edgeTechnique": "squeeze_spill", "forceDefault": "coverage" },
  "roleOverrides": { "nickel/DT1": "NT", "nickel/DE1": "OLB" }  // the existing mechanism
}
```

Starting values per family (rates are per defensive snap unless noted; blitz and sim-pressure per
dropback):

| Family | gapStyle | Default front (base / nickel) | lightBox | 2-high pre | blitz | sim | Cover 0 | stunt | slant |
|---|---|---|---|---|---|---|---|---|---|
| 4-3 one-gap (Seattle) | one | under / over | .45 | .25 | .22 | .05 | .02 | .20 | .12 |
| Wide-9 attack | one | over / wide9 | .55 | .35 | .20 | .04 | .02 | .28 | .08 |
| 3-4 two-gap | two (DL), one (OLB) | okie / under | .40 | .30 | .28 | .06 | .03 | .10 | .05 |
| 3-4 one-gap (Phillips) | one | under-3-4 / over | .45 | .30 | .30 | .06 | .04 | .22 | .15 |
| Fangio light box | hybrid (NT) | tite / ni-even | .70 | .85 | .18 | .12 | .02 | .18 | .10 |
| Martindale overload | one | okie, mug / amoeba | .45 | .25 | .50 | .08 | .10 | .15 | .10 |
| Flores sim + zero | one | mug / amoeba | .50 | .40 | .55 | .30 | .10 | .15 | .10 |
| Macdonald hybrid | hybrid | under, tite / mug | .60 | .60 | .28 | .30 | .04 | .20 | .12 |
| Multiple / game plan | hybrid | game plan | .55 | .45 | .30 | .15 | .05 | .20 | .10 |

League targets to tune toward: light box about 58% overall (TruMedia 2023-24); two-high about 34%
of dropbacks; blitz about 26% (rulebook §12); Cover 0 about 4%. In the sim's 2x2 11-personnel-only
world, light-box rates should come out **higher** (~70%+) than the all-personnel league figure **[est]**.

### 4.2 Roles and key ratings (DL / Edge / LB / box safety)

Existing `positions.json` roles cover most of this. Suggested additions are marked *new*.

| Role | Used by | Key ratings (weight) |
|---|---|---|
| NT (two-gap 0/shade) | 3-4, tite, Fangio, Under | anchor 4, strength 3, double_teams 3, block_shedding 2 |
| DT, 3-tech penetrator | 4-3, wide 9, one-gap 3-4 | get_off 4, shoots_gaps 3, technique_rush 2, acceleration 2 |
| LDE/RDE, 5-tech / 4i (two-gap or read) | 3-4, tite | anchor 3, block_shedding 3, strength 2, arm length 1, play_recognition 1 |
| Big end (strong 5/6) *(new or an LDE variant)* | 4-3 over/under | anchor 3, block_shedding 3, power_rush 2 |
| Edge / LEO (weak 5 / wide 7) | 4-3, wide 9 | speed_rush 4, get_off 3, acceleration 2 |
| OLB (stand-up edge, sets the edge and drops) | 3-4, Fangio, pressure | anchor 2, block_shedding 2, speed_rush 2, zone_coverage 2 |
| SAM (on the line in Under / apex in Over) | 4-3 | block_shedding 2, tackling 2, zone_coverage 2, anchor 1 |
| MIKE | all | play_recognition 3, tackling 3, block_shedding 2, anticipation 2 |
| WILL | 4-3, wide 9 | pursuit 3, speed 3, tackling 2, zone_coverage 2 |
| Box safety / Big nickel | Seattle, pressure, multiple | tackling 3, hit_power 2, play_recognition 2, get_off 1 (blitz) |
| Two-high safety (spins down) | Fangio | play_recognition 3, tackling 2, speed 2, zone_coverage 2 |
| Mugger / "Joker" *(new)* | Flores, Martindale | get_off 3, speed_rush 2, zone_coverage 2, anticipation 2 |

**Scheme fit:** the existing fit model works if `roleOverrides` maps each front's slots to these
roles. Two-gap fronts value NT and 5-tech "Run stuffer" heavily and penetrators less. Wide 9 inverts
that.

### 4.3 Coordinator dials (extend `Team::dc`)

Add **Front aggression** (the one-gap vs read share; also raises the shoots-gaps tendency), **Line
movement** (scales the slant and stunt rates, 0.3 + 1.4 x r), **Box lean** (light vs heavy box by
personnel; the plus-one rotation rate), and **Multiplicity** (how many fronts are in the weekly menu;
the cost is a mental-error chance for low-recognition players, see §5.7).

---

## 5. First-version rule set for the sim (called fronts, gap fits, stunts)

All T unless sourced; written to slot into rulebook §§12, 16, 17.

**5.1 Front call.** Each snap, after the coverage is called, the defence calls a front from
`frontMenu[package]` x situation x compatibility:
- Situations: short yardage or goal line gives bear/okie x2; 3rd and 7+ gives even/nascar x2 and
  tite x0.5; two-minute gives even x1.5.
- Compatibility: Cover 0 and fire zone draw only from fronts that list blitz paths (§5.6). Quarters
  and Palms prefer odd spacing (light box, the safety is the alley). Cover 3 sky allows any front
  and adds the SS to the box.
- **Strength:** call to the TE side, or to the field. With no TE or hash in the sim yet, use the
  existing **lean** (rulebook §1).

**5.2 Alignment table.** The front maps each DL/edge/LB slot to a technique and depth. Techniques use
the y table in §1.1, mirrored by strength. Examples (strength = left, +y):

| Front | DE(str) | DT(str) | DT(weak) | DE(weak) | LBs (y, depth 4.5) |
|---|---|---|---|---|---|
| even (today) | 5 | 2i | 2i | 5 | Mike 0 |
| over | 5 (or 7) | 3 | 1 (shade weak) | 5 | Mike +0.5, Will -3.5 |
| under | 9 / Sam on the line | 1 (shade str) | 3 | wide 5 | Mike +2, Will -1.5 |
| tite | 7 | 4i | 4i | 7 | NT at 0 replaces a DT; Mike ±1 |
| bear | 5 | 3 | 3 | 5 | + NT at 0 (needs 5 DL or an LB at 0) |
| wide9 | wide 9 | 3 | 1 | wide 9 | Mike 0, Will -2 |

**5.3 Gap assignment (replaces "nearest gap").** Each front gives every box defender a gap: one-gap
(A/B/C/D, side), **two-gap (both sides of his blocker)**, or **free/fold**. Coverage adds force,
alley and cutback from the §3.2 table, so a non-box defender (safety, corner) gets a run job with a
reaction lag from rulebook §2. Gap centers: A ±0.75, B ±2.3, C ±3.9 (±4.0 without a TE), D ±5.5
(only with a TE).
- **Check:** the front is "sound" if every run gap has an owner. If not (6 in the box vs 7 gaps),
  the unowned gap is the **bubble** and the force/alley from coverage must cover it (the safety's
  run-read lag is the cost).
- **Box count** = the defenders inside ±5 yd laterally and within 7 yd deep at the snap. Log it (the
  tuning target is the light-box rate).

**5.4 Run fit by technique (DL).**
- **One-gap:** today's win roll (rulebook §16), plus a **"reached"** outcome. If the blocker's fit
  side is the DL's gap side (he's been reached), the defender is out of his gap: the back's room
  ignores him for that gap. Chance of being reached = 0.25 + 0.5 x (blocker technique - defender
  get_off/technique)/100, between 5% and 50%, only on outside zone and only for a playside DL
  outside of the aiming point.
- **Two-gap:**
  - Penetration chance x0.35.
  - "Held" becomes "controlled": the blocker gains no ground (no 45% drive), and the defender
    counts as occupying both adjacent gaps (the back's room score sees him at 1x distance for both
    lanes, not 2x).
  - Late shed after 0.35-0.8 s to the side of the ball.
  - Control chance = 0.55 + 0.5 x edge(anchor, strength) − 0.25 if double-teamed.
- **Squeeze (edge vs a down block or zone):** the edge closes the C gap inside by 0.5 yd while
  keeping outside leverage. If he loses his roll, the ball can bounce outside him only if the force
  player is late.

**5.5 Slants and angles.** Line movement is called with the front (at `slantRate`) as a direction
(strength, weak, pinch). Each moving DL's assigned gap shifts one gap that way, and his first-step
target is the new gap. Effects:
- **Run to the slant side:** the zone blocker is stepping to where the DL was, so the defender's
  win-roll edge is +0.10 and his penetration chance x1.4.
- **Run away from the slant:** the backside DL are out of their gaps, so the cutback lanes lose
  their DL (room +1 yd), and the backside LB must **replace**: his gap shifts back one, with a 0.15 s
  delay.
- **Pass:** a slant counts as a short lane exchange. Rush-lane penalty: the first 0.2 s give no
  pressure.

**5.6 Stunts (pass rush).** Called with the front at `stuntRate` (higher on 3rd and long and on
2-high pass downs), type from `stuntMix`.
- **Penetrator:** aims at the far shoulder of the adjacent blocker (the T-E penetrator crashes into
  the OT's inside shoulder). Contact with two blockers is the goal ("pick").
- **Looper:** waits 0.25-0.40 s (shorter with higher get_off), then runs a lane behind the
  penetrator to the vacated gap.
- **OL pass-off:** when the looper crosses the line between two blockers, each blocker's chance to
  pass off cleanly = 0.45 + 0.4 x mean(OL anticipation, communication [new: unit cohesion])
  − 0.2 x looper get_off. On a clean pass-off it is a normal rush pair. On a failure the looper is
  **free** for 0.4-0.8 s (counted like a free rusher, rulebook §10), or he is picked up late at
  -0.3 hand-fight edge.
- **Cost:**
  - Before the loop the looper adds nothing.
  - Lanes are crossed, so a QB scramble finds a lane +1 yd wider.
  - Against quick game (a throw before 2.0 s) stunts produce almost no pressure.
- **Tuning targets (PFF 2017, 3rd-down 4-man rush):** pressure +6 pts (41.8 vs 35.8%), sacks
  +2 pts (9.1 vs 6.9%), unpressured YPA +0.4 (7.5 vs 7.1).
- **Run vs stunt:** the stunting DL are out of their gaps on a run: treat as a slant (5.5) for the
  penetrator, with the looper 0.3 s late to his gap. That's why stunt rates drop on early downs.

**5.7 Mental errors (multiplicity cost).** Each box defender, each snap, picks the wrong gap with
chance 0.04 x (1 − play_recognition) x (frontsInMenu/4). A wrong gap leaves his gap unowned. This is
the price of multiple and game-plan defences, and the reason simple defences "play fast".

**5.8 Run-read for fronts.** No change to the run-read lags (rulebook §2), except that a **spinning
safety** (Fangio rotation) starts moving to the alley at the snap at 60% speed (the "jog"). He then
reads run with the deep-half lag, so he is late but not fooled by play-action (when that is built).

**5.9 Calibration targets.**
- EPA/rush allowed about -0.04 to -0.06 overall.
- Base Bear vs base even/over: about −0.5 YPC and about +6 pts TFL+NG.
- Sub vs base fronts: about +0.5 to 0.9 YPC.
- Light-box early-down runs stopped at or behind the line about 16% (2024).
- DL run-stop win rate about 30%.
- Stunts per the 5.6 targets.

---

## 6. Rulebook gaps (priority order)

1. **No front call or alignment table.** There is one fixed even look (DTs at ±0.9, DEs at ±4.3),
   so every philosophy plays the same front. *Needed for any scheme identity.*
2. **Gap fits are by nearest alignment (§17), not assigned by front.** There is no idea of a
   bubble, a gap exchange, or a sound vs unsound front, and DL have no gap at all (the zone fit only
   puts the blocker on the hole side).
3. **No force, alley or cutback roles from the coverage.** Safeties and corners have pass jobs plus
   a generic "fill" (§2). The quarters safety as alley player, the Cover 3 sky/cloud force, and crack
   replace are missing.
4. **No two-gap technique.** Every DL is effectively one-gap (the win roll, §16). The NT and 3-4
   ends can't control blockers, and double teams don't exist (the uncovered center climbs), so a
   two-gapper's value vs combos can't show yet. *Needs OL double teams/combos in the run game.*
5. **No slants, angles or stunts** (pass or run). The §16 rush is straight: edges arc, interior
   goes straight. The OL has no pass-off logic, so stunts can't be modelled without it.
6. **Formation width:** no TE, wing or two-back sets (§20), so there is no D gap and gap count is
   always 6. Box-count logic and the Under/Bear/Okie fronts only make sense with a TE.
7. **Run game families:** only IZ, OZ and dive. With no power/counter/trap/iso/read option, spill vs
   box, squeeze, the pull read, and QB-player vs dive-player can't be built.
8. **No reached or washed-out outcome on zone runs.** The win roll is penetration/late shed/held.
   §20 notes winners end up on the wrong side of the play, so add "reached" and "squeeze" (5.4).
9. **No box-count or light-box logging** in the tuning output, and no plus-one rotation (a safety
   spinning down from two high). The disguise logic (§12) only covers the safety shell.
10. **No pre-snap movement:** no mugs, amoeba, walk-ups or line shifts. Simulated pressure (a DL
    dropping into a hook, a DB rushing) needs DL zone-drop rules and blitz-path tables per front.
11. **No OL protection calls beyond the center rule (§10):** no slide direction, no BOB/man
    protection, no six-man protection. Overload pressures and stunts only get their real counters
    and weaknesses once protections exist.
12. **No ratings in use for anchor, double_teams, get_off or shoots_gaps beyond the tendency.** §16
    uses only technique and strength. The front roles above need anchor (two-gap and double teams)
    and get_off (penetration, stunt timing).
13. **Coordinator dials:** add front aggression, line movement, box lean and multiplicity (§4.3),
    and the front menu in `schemes.json` (today the playbook has one-off "run_fit" entries such as
    "Bear Front" and "Tite Front", but no front weights).

---

## Sources

- https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed/ : TruMedia light-box %, EPA/rush, coverage shares and EPA 2019-24 (Dubin, Sep 2024)
- https://www.cbssports.com/nfl/news/return-of-power-running-backs-is-a-key-part-of-this-years-rushing-resurgence : light-box and two-high series 2017-24, middle-run YPC
- https://www.matchquarters.com/p/front-families-nfl-run-defense-data-mechanics : 2025 PFF data, Even/Over, Under, Bear base vs sub YPC/EPA/TFL
- https://www.matchquarters.com/p/even-front-odd-spacing-nfl-defense-walk-solid : tite/tuff, Penny (5-1), Eat, walk/solid, nose lag, blood/Ton stunts
- https://www.matchquarters.com/p/what-is-an-odd-front-tuff-tite-okie-eagle : odd front taxonomy (episode outline)
- https://www.matchquarters.com/p/meet-the-hybrids-a-new-breed-of-nfl : odd-front snaps flat over three years; hybrid LB/edges
- https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots : early-down run EPA by blitz-rate band
- https://dustyevely.substack.com/p/stopping-the-run-from-two-high : two-high light box, the safety spin as plus-one, Evero quote
- https://www.pff.com/news/pro-defensive-stunts-why-and-who-used-them-best-in-2017 : stunt vs non-stunt pressure/sack/YPA, team stunt counts 2017
- https://www.pff.com/news/nfl-qb-pressure-teams-with-highest-pressure-rates-from-four-man-rushes-blitzes-stunts : 2024 stunt, blitz and 4-man pressure leaders
- https://www.pff.com/news/nfl-stunt-success-rate-week-5 : PFF stunt success rate metric (2024)
- https://msurma51.github.io/stunt-busters : stunt definitions (penetrator, looper, declaration), 2021 tracking
- https://www.sportsinfosolutions.com/?p=10090 : SIS charts stunts on every pass play since 2023
- https://www.pff.com/news/nfl-effect-of-formation-team-strength-on-box-defenders : box count driven by personnel; weak link to rush EPA (2015-21)
- https://www.rotoballer.com/?p=1325412 : NGS "stacked box rate", ~22% league average
- https://www.inkl.com/news/getting-home-understanding-pass-protection-and-how-the-ravens-manipulate-it : 2019 Ravens blitz 54.9%, TB 43.4%
- https://www.pressreader.com/usa/the-capital/20201004/281801401417517 : 2019 Ravens pressure 23.4% (15th)
- https://empiresportsmedia.com/new-york-giants/the-new-york-giants-are-running-the-most-aggressive-defense-in-the-nfl : 2022 Giants blitz 40.3% midseason, Cover 1 41.3%, Cover 2 11.4%
- https://www.sportsinfosolutions.com/?p=6982 : Flores "Bogeyman", 64% blitz (>4 rushers)
- https://ftnfantasy.com/?p=84453 : 2023 defence by number of rushers (MIN blitz 50.7%)
- https://fansided.com/nfl/nfl-stat-of-the-week-the-vikings-are-thriving-under-the-blitz-king-brian-flores : MIN 2023 sim+blitz 58%
- https://www.si.com/nfl/vikings/news/vikings-blitz-heavy-approach-brian-flores-hasnt-yielded-results : MIN 2023 Cover 0 ~11%, pressure 21st
- https://defector.com/blitzing-is-more-common-because-formations-are-becoming-tighter : 2026 five-man fronts 34%, MIN blitz 76.9%, formation width 21.7 vs 28.1 yd
- https://heavy.com/sports/nfl/baltimore-ravens/stats-reveal-hidden-problem-defense/ : 2023 Ravens sim pressure 27.4%
- https://www.si.com/nfl/ravens/news/baltimore-ravens-smothering-defense-leads-nfl-in-qb-pressures : Ravens sim 32.1% (4th), blitz 29.4% (7 weeks)
- https://www.sharpfootballanalysis.com/analysis/warren-sharp-book-eagles-team-chapter-2025/amp/ : 2024 Eagles: lowest Cover 2, highest Cover 6, 73% zone, low blitz
- https://www.nbcsportsboston.com/nfl/new-england-patriots/masters-of-disguise-patriots-defense-mystifies-cousins-vikings/385403/ : 2019 Patriots man 54% (SIS), league high
- https://www.patriots.com/news/analysis-patriots-continue-evolving-on-defense-in-another-productive-season : multiple fronts with 3-4 roots
- https://www.phillymag.com/2016/07/27/jim-schwartz-philadelphia-eagles-attack-defense/ : Schwartz on attack 4-3 vs two-gapping
- https://www.inquirer.com/philly/sports/eagles/philadelphia-eagles-defense-wide-9-jim-schwartz-20171018.html : wide 9 usage mostly on pass downs, 2017
- https://www.pff.com/news/defensive-prototypes-0-technique : one-gap landscape; the two-gap nose fading
- https://www.pff.com/news/defensive-prototypes-9-technique : 9-technique prototype
- https://jonsvec.substack.com/p/box-vs-spill : box vs spill technique
- https://www.footballnationusa.com/post/what-is-a-force-defender-in-football-force-spill-and-alley-explained : force, spill, alley definitions
- https://global.espn.com/nfl/story/_/id/29813062/introducing-new-nfl-run-blocking-run-stopping-stats-how-run-block-win-rate-run-stop-win-rate-work : ESPN run stop win rate definition
