# 09 — Counters: what beats what (modern pro, 2015+)

Researcher notes, 2026-11-17. Slice: the interaction layer a game-plan AI needs. Read with
`rulebook.md` sections 3, 10, 12, 13, 17 and 20, and `04-running-the-team.md` section A (#3 game plan, #4 play-calling).

## Summary

Public data supports only a few counter effects with confidence, and most of them are smaller than coaching
lore says. The sure ones: play-action adds about +0.08 to +0.17 EPA per dropback, and the gain does not depend
on how much or how well a team runs. Motion at the snap helps (about +0.04 to +0.08 EPA per play), and much
more against man (+0.12) than against zone (+0.04). Lighter defensive personnel gives up rushing yards
(4.1 / 4.6 / 5.7 YPC against base / nickel / dime). Against 11 personnel, though, dime was better than nickel
overall, because it beat the pass by about 0.15 EPA and lost only about 0.03 against the run. Pressure is the
biggest single swing on a dropback (about 7.6 → 3.6 YPA). Since about 2022, blitzing has paid off on average:
offenses went negative in EPA against it.

Three popular "counters" fail in the data. Screens against the blitz were worse than runs in 2024
(−0.15 EPA). "Establishing the run" does not set up play-action. And there is no evidence of a halftime
adjustment beyond regression to the mean. Predictability costs much less than people think: repeating play
types has a near-zero EPA slope. A quarterback's man-vs-zone split doesn't even correlate between the two
halves of the same season.

So concept-vs-coverage counters are real, but they are **leverage effects of a few tenths of an EPA**, and
team-specific splits are mostly noise. For the game, that means:
1. The counters should come out of the play sim's mechanics, not be applied as dice modifiers.
2. The matrices below are the AI's *beliefs*, and also tuning targets for the sim.
3. A game-plan AI should mix calls with bounded tilts, shrink its read of the opponent toward the league,
   and adapt with lag, so that it is never a rock-paper-scissors lookup a human can farm.

Confidence key used throughout: **H** = multi-season public data; **M** = one data source, or data that
agrees with strong coaching consensus; **L** = coaching lore or film consensus with no public numbers.
**Est.** = my estimate.

---

## 1. League context (the base rates the matrices sit on)

| Item | Number | Year / source |
|---|---|---|
| Man coverage share | >1/3 of snaps (~2018) → 22.6% (2025) | PFF 2025 trends |
| Zone share | ~72% | MatchQuarters 2026 |
| Two-high shell share | ~42%, levelling off | MatchQuarters 2026 |
| Two-high on 1st/2nd down | 32.7% (2021), 34.2% (2022, partial); single-high 54.2% / 52.7% | FiveThirtyEight/ESPN 2022 |
| Cover 4 + Cover 6 share of pass coverages | ~25% (2025), up ~3 points | PFF 2025 |
| Cover 0 share | ~2.5% of coverages since 2020 | The 33rd Team |
| Neutral (7-man) boxes | ~75% of snaps going into 2026 | MatchQuarters 2026 |
| Early-down run-blitz rate | ~25% (2023), 18% (2024), ~22% (2025) | MQ / PFF |
| Early-down simulated pressure rate | 14.0% (2021) → 20.3% (2024) → 18.6% (2025); team max 34–45% | MQ / PFF |
| Pre-snap motion rate | 37.5% (2014) → 61.5% (2024) → 64.0% (2025) | PFF 2025 |
| Play-action rate | ~26% of dropbacks (2024) | Sharp |
| RPO rate | 9.8% (2021) → 8.1% (2025, third straight drop); FBS 23% | PFF |
| Base defensive personnel | 23.5% (2024) → 29.6% (2025); Detroit 82% on 1st down | PFF 2025 |
| 2-TE packages | 19% → 23% since 2023; 13 personnel 5% | MQ 2026 |
| Screen rate | 11.0% of dropbacks (2024, a record high) | PFF 2025 |
| League YPC | 4.33 / 4.46 / 4.20 / 4.44 / 4.36 (2021–25) | MQ |
| Pressured vs clean dropback | 3.6 vs 7.6 YPA | PFF via inkl |

**Trend in one line.** Defences went to two-high zone with light boxes (2019–22). Offences answered with
under-centre play-action, heavy personnel and the run. Defences answered that with base personnel again,
sim pressures and more early-down blitzes (2024–25). Every one of these is a counter in the sense of this
note, and each holds only while the other side's mix stays put.

---

## 2. Run concepts vs fronts and box counts

### 2.1 What the data says (H/M)

- **Box count matters less than it looks.** Using 2015–21 data, PFF found only a weak correlation between box
  count and rushing EPA, and almost none with passing EPA. The box mostly *follows* offensive personnel and
  formation: heavy sets draw 8-man boxes. Any "light box = good run" rule must control for that, or it
  double-counts. (M)
- **Defensive personnel:** YPC on tailback carries, 2012–14: base 4.1, nickel 4.6, dime 5.7, and 2.1 against
  3-DB goal-line packages (PFF 2015). These are selection-biased, since dime faces 3rd-and-long draws.
  The direction is still robust. (H)
- **Against 11 personnel on early downs (2018–20, PFF):**
  - Rushing EPA: nickel −0.026, dime +0.004. Explosive runs: nickel 12%, dime 17%.
  - Yards before contact: nickel 1.69, dime 2.40.
  - So the light-box gain is about +0.03 EPA a rush, mostly from yards before contact and explosives. (M)
- **The 2025 "nickel tax":** about a 0.1 EPA-per-rush swing between static base and nickel. It comes up most
  against 12/13 personnel. (M, MQ, partly paywalled)
- **Example:** in 2024 the Lions, in 12 personnel against nickel, ran for +0.21 EPA a rush with a 50.9%
  success rate (2nd and 1st in the league), but passed at −0.16. Going heavy against nickel beats it on the
  ground. When nickel defends the run well, the offence has to win on the pass side instead. (M, single team)
- **Front families (PFF 2025 charting, via MQ):**

  | Front | Personnel | Att | YPC | EPA/rush | TFL+no gain |
  |---|---|---|---|---|---|
  | Even-Over | Base | 2,749 | 3.65 | −0.109 | 16.8% |
  | Even-Over | Sub | 4,833 | 4.52 | −0.030 | 16.0% |
  | Under | Base | 2,459 | 3.97 | −0.096 | 15.9% |
  | Under | Sub | 1,793 | 4.43 | −0.045 | 15.3% |
  | Bear | Base | 426 | 3.08 | −0.206 | 23.0% |
  | Bear | Sub | 152 | 3.58 | −0.153 | 24.3% |

  **Reading:** personnel moves EPA a rush by 0.05–0.08 *within* a front. Between fronts, Bear (5 on the line,
  covering both guards and the centre) is the best run front by far, but it's used in run situations, so part
  of that is selection. (M)
- **Run-blitzing:**
  - Teams below a 25% early-down blitz rate allowed −0.201 EPA a run; teams above it, −0.091 (2025, MQ).
  - Blitzes produce more negative runs (~22% vs ~15%), cut average depth of tackle (3.7 vs 4.1) and drop
    success rate (37% vs ~40%).
  - But past ~25% blitz rate, missed tackles (>16%) and explosive runs erase the gain, and play-action after
    a blitz look gains (+2% TD rate, +1% explosive rate).
  - **Lesson:** a pressure call is a high-variance run counter with a usage ceiling. (M)
- **11-personnel runs** were −0.134 EPA a rush in 2023 (MQ). Spread runs into a nickel light box are *not*
  automatically good. The 11-vs-dime gain above is only about 0.03. (M)
- **Against blitzes:** duo and inside zone made up 47% of runs (2025). These are downhill, double-team concepts
  that hold up when a defender shows up in a gap. (M, usage only)

### 2.2 Coaching consensus (L): run family vs front

What the matrix in section 9 encodes:
- **Inside zone (IZ):** good against even fronts with a 1-tech/3-tech (combos to the second level). Best
  against two-high light boxes, where the cutback is open. Hurt by a **tite/mint** front: 4i–0–4i covers both
  B gaps and the centre, kills combos, and squeezes the cutback. Also hurt by slants and run blitz through the
  front-side A gap.
- **Outside zone (OZ / wide zone):**
  - Beats over-pursuing, penetrating fronts and slow edges.
  - Hurt by a front that sets a hard edge (5-tech / 6i with a stand-up OLB), and by **odd / tite fronts** whose
    head-up and 4i tackles can't be reached.
  - The bootleg off it (section 4) is the counter for backside chasers.
- **Duo (double-teams, no zone step):** built to beat two-high light boxes and nickel. Downhill vertical
  displacement, with the back reading the linebacker. Weak against the 8-man single-high box with an unblocked
  force player.
- **Gap / power / counter (pullers):**
  - Beats **tite and odd fronts** (down blocks wash 4i/shades, kick-out on the end) and slanting fronts
    (the pullers adjust).
  - Beats zone-read keys: a linebacker who reads zone flow gets wrong-footed by counter.
  - Hurt by penetrating 3-techs (they cross the puller's face), by "spill" fits that bounce the play, and by
    a fast backside linebacker over the top.
- **Trap / wham:** exploits a penetrating, aggressive DT (lets him in, blocks him from the side). Weak against
  a read-step 2-gap DT.
- **QB run / zone read / RPO:** add +1 hat to the box count, which is the real "box count" fix. RPO pass EPA
  was +0.110 vs +0.064 for non-RPO passes (PFF, ~2018–20). They punish run fits that over-commit (overhangs,
  apex players) and Cover 0 / Cover 1 run blitz. RPO usage is falling in the NFL (8.1%, 2025), as defences
  play the overhang player as a "pass first" defender.
- **Rule of numbers (from Air Raid / RPO coaching, used widely in the NFL):**
  - Count the box defenders against the blockers. With a hat for every defender plus 1 (the QB reading one),
    run. Short a hat, throw (or RPO).
  - This is *the* rule an AI check system needs. The sim already shows the cost of missing it: runs into
    Cover 0 average about 2.4 yd (rulebook 20).

### 2.3 Sim implications
- Fronts are not called today: gap fits go by alignment only (rulebook 17, 20). A counter table for run vs
  front is unusable until fronts exist. **Minimum: Over, Under, Tite (4i–0–4i), Bear,** plus a "slant /
  run-blitz" toggle.
- Box count is emergent from personnel × front × coverage shell. Don't store it as an independent input.
- Gap schemes need pulling linemen (not in the sim). Without them, the gap-vs-tite counter can't emerge.

---

## 3. Pass concepts vs coverage families

### 3.1 What the data says
- **Man vs zone, league level:** offences usually do better against man in raw EPA. One blog put it at
  zone allowing ~10% less EPA a play (weak source). PFF puts the split at about 60/40 zone/man for 2019,
  and man is now down to 22.6%. (M)
- **Man/zone splits are not a stable trait (H, PFF 2019 study, 2014+ data):**
  - A QB's overall performance predicts his performance against man *better than his own man sample does*.
  - The man-minus-zone difference has **≈0 correlation between halves of a season**.
  - **For the game:** a scouting report saying "QB X struggles against man" is mostly noise. A coordinator AI
    should shrink such splits toward zero hard. (This is one of the most important findings in this note.)
- **Single-high vs two-high:**
  - Passes against two-high were worth −0.005 EPA/dropback in 2022, vs +0.05 over 2016–21 (FiveThirtyEight).
  - Two-high limits explosives; single-high gives up more downfield.
  - Deep crossers: 76% thrown against one-high, 55% against zone, 54–55% off play-action (PFF 2020). Deep
    crossers are a single-high, play-action weapon. (M)
- **Routes against man:** PFF's separation work found slants get open most often. Corner routes were
  targeted far more against man (18.4% of snaps) than against zone (10.8%). Crossers are the
  highest-TD *and* highest-INT intermediate route. (M)
- **Screens:**
  - 2024: −0.08 EPA a screen vs +0.05 for non-screen dropbacks.
  - **Against the blitz, screens were −0.15 EPA, worse than designed runs (−0.13)**; non-screen dropbacks
    were +0.02 against the blitz.
  - Passes at or behind the line were −0.23 EPA/attempt in 2022–23 (Sharp).
  - "Screen beats blitz" is lore that the 2024 data contradicts. Encode it at most as a weak edge. (M/H)
- **Blitz overall:**
  - TruMedia (via Yardbarker, about 2023–24) had offences averaging negative EPA a dropback against
    blitzes for the first time in about a decade.
  - In 2021, EPA a dropback against four-man rushes (0.00) was the lowest since at least 2013 (Sharp).
  - Blitz has flipped from a "cost" to roughly neutral or a slight gain, depending on the era. (M)
- **Cover 0:** used rarely. Results are extreme in both directions: one 2019 team allowed −1.36 EPA a play on
  Cover 0 blitzes (PFF), but it's a single-team sample. Lore and data agree that variance is huge. (L/M)

### 3.2 Coaching consensus (L): concept family vs coverage

These are the standard "beaters" taught in NFL and college clinics. I give the mechanism, since the sim needs
the mechanism, not the label.

| Coverage | Structural weakness | Concepts that attack it | What it beats |
|---|---|---|---|
| **Cover 0** | No deep help, no one left over. Every receiver is single-covered. The QB has ~2 s or less. | Quick game (slant, hitch, stick); rubs/picks and bunch; fade/back shoulder vs. press; hot routes; max protect + one deep shot | Slow-developing anything, empty without hots, deep play-action without protection |
| **Cover 1** (man free) | Man underneath, with one deep safety who can't be on both sides. The low hole (rat/robber) sees the middle. | Mesh/drive/shallow crossers (trail technique loses on crossers); rubs and stacks; slants; option routes (the back on a linebacker); dig + post (high-low on the free safety); 1-on-1 go/fade to the best receiver | Hitches and curls against off-man rally; checkdowns. The robber variant takes away crossers at 8–12 yd |
| **2-Man** (man under, two deep) | Underneath defenders trail with inside-out help over the top. The middle is wide open to QB scrambles. No one has the back if he releases late. | QB scramble/designed QB run; option routes; drag/mesh (underneath still man); RB routes against a linebacker | Anything deep and outside-breaking (corners, posts, fades) |
| **Cover 2** (5 under, 2 deep halves) | The hole between corner and half-safety on the sideline (12–20 yd); the deep middle seam between safeties; flats taken by corners | Smash (hitch/corner high-low on the corner); four verticals (seams split the safeties); flood/sail; "Hole shot" fade-curl | Quick outs, hitches, flats (squatting corners); short crossers into zone |
| **Tampa 2** | Like Cover 2, but the MLB runs the middle seam. Weak spots: the hook-curl zones he leaves, and the deep "honey hole" behind the corner | Dagger/seam-dig; smash; curls at the hooks; flood | Seams and middle-of-field posts (the MLB carries them) |
| **Cover 3** (4 under, 3 deep) | Four verticals against three deep; the curl-flat defender is high-lowed; the seams sit between the hook and the deep third | Four verts / seams; curl-flat and sticks; flood/sail (three levels on one side); dagger; levels | Outside go routes (the corner bails); deep corners/posts against good spacing |
| **Cover 3 Match / rip-liz** | Converts to man on verticals, so four verts is weaker. Underneath matches can be picked. | Crossers; switch releases; dig; option routes; shallow-cross concepts | Four verts / seams (they get matched) |
| **Cover 4 / Quarters** | Safeties read the #2 receiver and play the run aggressively. Underneath is thin (4 under), especially to the field. The backside X receiver is often one-on-one. | Short and intermediate stuff underneath (curl-flat, stick, checkdowns); play-action posts (safety bites on run); "Mills" post-dig; 3x1 isolation of the backside X; the run game (light box) | Verticals and seams; play-action bootlegs if the corner sits |
| **Cover 6** (quarter-quarter-half) | Weak at the boundary between the quarter and the half; the quarter side is a run-support side | Formation into the cloud/half side; outs and corners at the boundary; run to the quarter side | Trips to the field (they rotate) |
| **Fire zone** (5 rush, 3 under, 3 deep) | The three underneath players cover the hot zones with a dropping lineman. Seams behind them; the void left by the blitzer | Hot throws to the blitz side; seams against three under; sight adjustments; quick-game flats; max protect deep shots | Long-developing concepts; checkdowns into the seam-flat player; screens (data says so, 2024) |

### 3.3 Sim implications (the six built concepts × the ten built calls)

Section 9.3 gives a sim-specific table that can serve as a tuning target. Mechanisms the sim already has
that should produce these edges: zone drops and match reads (sections 4–5), the deep-player rules
(section 6), man technique and trail (section 7), rubs and mesh against man (section 8), the hot throw
(section 10), and QB eyes and safeties shading to them (section 11).

Missing:
- Option routes and sight adjustments (route conversions against coverage).
- Flood and drive concepts.
- QB scrambles.
- Post-snap rotation.

---

## 4. Play-action vs run fits

- **Effect size (H):**
  - 2019: +0.24 EPA/dropback with play-action vs +0.07 without (SIS via Sharp).
  - 2025: +0.054 vs −0.031 (PFF), a gap of about 0.085.
  - Play-action efficiency was above 50% success over 2024–25. Against the blitz, play-action success was
    51.4% (MQ).
- **Doesn't need the run game (H):**
  - Ben Baldwin's analysis (reported second-hand) found no correlation between a team's play-action
    advantage and its rushing success rate, rush count or rush rate.
  - Hermsmeyer (FiveThirtyEight) found linebackers' wasted distance after a fake stays flat as play-action
    volume rises within a game. Defenders keep biting, so no team has overused it yet.
  - Sharp: "establishing the run" is not needed.
- **Context matters (M):**
  - Under centre with 11 personnel, play-action lifted success rate from 47% to 52%.
  - From the shotgun with 11 personnel, the gain is "severely muted" (Sharp).
  - The fake works through body language (the LB's read step and the safety's run support), and under centre
    sells it best.
- **Broken coverage:** 63% of play-action snaps had a broken coverage vs 60.7% on straight dropbacks (PFF). The
  effect is partly creating a few busts, not only stretching every play.
- **What beats play-action (L/M):**
  - Pass-first defenders: two-high safeties with "eyes on the pass" keys, and an overhang with pass-first
    rules (this is why RPOs and play-action against quarters dipped).
  - Disguising post-snap to an unexpected rotation.
  - Pressure that gets home during the fake (a 5–7-step fake costs time; play-action sack rates are higher
    in lore, unconfirmed here).
  - The MQ data says blitzing does not reliably beat play-action (51.4% success against it).
- **For the sim:** play-action needs a *bite* model.
  - A run-key defender (LB, robber, quarters safety, overhang) spends extra ticks stepping downhill when the
    fake reads as a run.
  - That cost scales with his discipline/recognition and with whether the fake looks like the team's real run
    (same formation and the same mesh path).
  - The data says this is NOT a function of run volume or run success. Recommend: bite = f(recognition,
    fake quality, under centre or shotgun, run-key responsibility). It should not grow with how much the
    offence runs, or only mildly (≤10%).

---

## 5. Motion vs man / zone / disguise

- **Effect size (M/H):**
  - ESPN, about 2019 (2,300+ snaps): passes with motion at the snap gained +0.08 EPA/play over no motion;
    runs +0.11.
  - **Against man +0.12, against zone +0.04.**
  - PFF 2025: plays with motion −0.042 → +0.002 EPA, about +0.04.
  - Arizona 2020: no-huddle alone 0.03 EPA/dropback (the same as huddled), but no-huddle with motion 0.17
    (Sharp).
  - Rams 2024: +1.4 yd/play and about +5 to 8 points of success rate with motion (team sources).
- **Why it works (L, consensus):**
  - Motion reveals man or zone (a defender travels = man).
  - It forces checks and re-leverages defenders (a man defender trails across traffic; motion into a
    stack/bunch creates a natural rub).
  - It gives receivers a running start (motion at the snap = free release against press).
  - It shifts the strength of the formation after the defence has set its front and coverage strength.
  - For runs, it adds a gap or moves a blocker before the defence can bump.
- **Counters (L/M):**
  - Zone with motion rules ("bump" / "lock" / "spin"): the Ravens under Macdonald were 1st in EPA/play allowed
    against motion in 2023 (NGS via The Ringer). They disguised and rotated *after* the motion.
  - Using man only with "banjo/switch" checks.
  - The man-heavy defences are the ones motion taxes. The shift to ~72% zone is partly the league's answer.
- **For the sim:** motion is not built (rulebook 20). Minimum version:
  1. A defender assigned in man follows the motion man (reveals man).
  2. Zone defenders bump one position over.
  3. Motion at the snap gives the receiver a running release (press reroute chance cut).
  4. The AI QB's coverage read becomes more accurate with motion. Let the man/zone "read" quality in the QB
     model improve by a recognition-scaled amount when motion revealed it.
  - The disguise dial (rulebook 12) should counter step 4.

---

## 6. Protections vs pressure types

### 6.1 Definitions the sim needs
- **Four-man rush:** base. **Games/stunts:** twists between linemen (T-E, E-T, tackle twists) that attack man
  protection and slow guards.
- **Blitz:** 5+ rushers. **Overload:** more rushers to one side than that side's blockers.
- **Simulated pressure ("sim"/creeper):** four rushers, but not the expected four. A linebacker or DB
  rushes while a lineman drops into a hot zone. Pre-snap it looks like a blitz (more than 7 in the box,
  per Bruin Sports Analytics). Early-down use is about 14–20% (2021–25).
- **Fire zone:** 5 rush, 3 under, 3 deep. **Cover 0:** 6+ rush, all man, no deep.
- **Protections:**
  - **Slide:** the line zones one way; the back takes the first man outside the slide on the other side.
  - **Man / big-on-big (BOB):** each lineman takes a down lineman; the back takes a linebacker.
  - **Half-slide:** one side man, the other side slide.
  - **6-man:** 5 + back. **7-man max:** + a TE.
  - **Empty / 5-man:** hot throws answer any extra rusher.

### 6.2 Who beats whom
- **Pressure is the largest dropback lever (H):** 7.6 YPA clean vs 3.6 under pressure.
- **Blitzing on average (M):** neutral to slightly favourable for defences in 2022–24 (TruMedia/Sharp), but
  hugely QB-specific (e.g. Brady 0.16 EPA against 4-man rushes vs 0.05 against the blitz in one Sharp table).
- **Sim pressure (L, very strong coaching consensus; public EPA not found):**
  - Built to beat *rules*. The protection counts the five most dangerous; the defence brings a different
    four, so a back or centre is left blocking air while a linebacker comes free on the slide side.
  - Sim beats slide protection when the pressure comes from the side away from the slide, after the back
    has already been assigned elsewhere.
  - Sim beats man protection with a dropping lineman (the guard has nobody) and a creeper from the
    linebacker level.
  - Its value is pressure **with 7 in coverage**. Hot throws don't exist against it, because there's no free
    hole: the dropping lineman sits in the hot window.
- **Overload against man protection (L):** man protection fixes linemen to men. An overload of 3 to one side
  against 2 blockers plus a back leaves one free unless the back reads it right. Slide protection *to* the
  overload handles it, so the defence disguises the side.
- **Games against slide (L):** the slide's zone rules pass twists off cleanly. Twists win against man
  protection and against slow-communicating guards.
- **Cover 0 against 6-man protection (L/M):** six blockers against six rushers is even, but the QB must get rid
  of it before a pickup loses. The offence answers with hot routes, a quick game, or a 7-man max with one deep
  shot against the unsupported corner.
- **Quick game against any pressure (M):** time-to-throw under 2.5 s cuts pressure. Against Cover 0 it's the
  default answer. (Not quantified here; the hot throw already exists in rulebook 10.)
- **Screens against the blitz (M, contradicted):** −0.15 EPA in 2024. Keep a small positive edge only for
  *specific* pressures where the screen side was vacated (a weak, L-grade edge), not as a general rule.

### 6.3 For the sim
- The protection today: 4 linemen one-on-one, the centre helps and picks up the first inside blitzer, the
  back checks, and green dogs (rulebook 10). That is a man-protection model with no slide and no
  sim-pressure dropper.
- To let these counters emerge, add:
  1. Slide direction (a called protection).
  2. A protection count (who the line thinks is the "5th" rusher).
  3. Defensive pressure packages that drop a down lineman.
  4. Line stunts.
- Without them, the sim's pressure is just "more rushers", and the protection-vs-pressure matrix collapses
  to one column.

---

## 7. Personnel matchups

**PFF 2018–20, EPA/play against conventional vs unconventional defensive personnel (M/H):**

| Offence | Run/pass | Def split (conv/unconv) | EPA conv | EPA unconv |
|---|---|---|---|---|
| 21 (conv = base) | 52/48 | 60/40 | −0.069 | +0.072 |
| 12 (conv = base) | 48/52 | 60/40 | +0.029 | +0.037 |
| 11 (conv = nickel) | 29/71 | 76/24 | +0.021 | −0.038 |
| 10 (conv = nickel) | 20/80 | 60/40 | −0.133 | −0.148 |

**Reading:**
- Against 21 (two backs), meeting it with base matters a lot: about 0.14 EPA.
- Against 12 it hardly matters on average (that's why 12 personnel works: it holds the defence in a
  no-win spot).
- Against 11, *going lighter (dime) is better* on early downs:
  - Pass: −0.072 vs +0.076 EPA. Passer rating 81 vs 93. Pressure rate 34% vs 28%.
  - Run: +0.004 vs −0.026 EPA.
  - Because 11 personnel throws 71% of the time, dime nets out ahead.

The modern back-and-forth:
1. Offences go heavy (12/13, the Lions' and Rams' heavy-set variants) to force base or tax nickel.
   The 2025 nickel tax was about 0.1 EPA/rush.
2. Defences answer with base usage back up to 29.6% in 2025, or with a "big nickel" (a safety as the 5th DB)
   who can fit the run.
3. The offence's re-counter: pass from heavy personnel against base (linebackers in coverage), with
   play-action and the TE/back on a linebacker.

**Personnel → box → run/pass pricing for the AI.**
- The offence picks personnel to choose which matchup the defence must accept.
  - Heavy forces a choice: base (run defended, pass vulnerable to LB-on-TE/RB mismatches) or nickel
    (pass defended, run taxed).
  - Spread forces nickel/dime (run box light, but the 11-personnel run was −0.134 EPA/rush in 2023, so
    the light box doesn't automatically pay).
- The defence picks personnel by down and distance and the offence's grouping. The substitution cost is
  where tempo enters (section 8).

**For the sim:** personnel exists as packages (`schemes.json` `packages`). Gaps:
- No tight-end formations yet (rulebook 20).
- No mismatch logic beyond ratings.
- Defensive substitution happens instantly (no tempo constraint).

---

## 8. Tempo vs substitution-heavy defences

- **Data is thin and mostly null (M):**
  - Arizona 2020's no-huddle alone matched its huddled EPA (0.03). The gain came with motion.
  - NumberFire (2010–14) found no clear relation between pace and defensive ineffectiveness.
  - NGS: passing EPA falls about 0.2 a play from 15 s on the play clock to 1 s. That is late-snap
    confusion (checks, protection changes), not tempo per se.
- **The real mechanism (L, strong consensus):**
  - The rules let the defence substitute only if the offence substitutes. A no-huddle offence that keeps
    its personnel freezes the defence's personnel and calls.
  - The defence must call simple, check-free coverages (in practice: fewer disguises, fewer sims, base
    fronts), and can't rotate its pass rushers.
  - Tempo is therefore a *lever on the other matrices*: it locks the defence into whatever package it had,
    so if the offence has a personnel mismatch (11 against base, or 12 against dime), tempo keeps it.
- **Fatigue (L/M):** FTN found first-half runs explain less than 2% of second-half YPC. "Wearing down" a
  defence with volume is not visible in the data. Tempo's fatigue effect is real for individual pass
  rushers (snap counts), but small and best handled by the stamina model, not a counter table.
- **For the sim:** the 14 s hurry-up clock exists (rulebook 19). Add:
  1. Defensive substitution allowed only if the offence substituted, or if time allows (≥ X s).
  2. Under tempo, the DC's call menu shrinks to the "no-huddle sheet" (disguise dial × 0.5,
     sim/stunt share × 0.5).
  3. Fatigue on rushers per consecutive snaps.

---

## 9. The matrices

Scale: **+2** strong offensive edge, **+1** edge, **0** neutral, **−1** defensive edge, **−2** strong
defensive edge, all *relative to that concept's league-average result*. So the cell says "how much better or
worse than its average does this concept do against this call".

Rough EPA mapping (est.):
- ±1 ≈ ±0.08–0.12 EPA a play.
- ±2 ≈ ±0.2–0.3 EPA a play, with more variance on the defensive-pressure columns.

Confidence after each cell: H/M/L as defined above.

### 9.1 Run family × front / box

Columns:
- **Lt2H:** light box (6) with a two-high shell.
- **Neut:** neutral 7, single-high.
- **8+:** 8-man single-high box (Cover 1/3 rotated down).
- **Tite:** odd 4i–0–4i.
- **Bear:** 5 on the line, covering the centre and both guards.
- **Slant:** slant / run-blitz (gap-shoot).
- **C0:** Cover 0 all-out.

| Run family | Lt2H | Neut | 8+ | Tite | Bear | Slant | C0 |
|---|---|---|---|---|---|---|---|
| Inside zone | +1 M | 0 | −1 M | −1 L | −1 M | −1 L | −1 L |
| Outside / wide zone | +1 M | 0 | −1 M | −1 L | −1 L | +1 L (over-run, cutback) | 0 L |
| Duo | +2 M | 0 | −1 L | 0 L | −1 L | 0 L | −1 L |
| Power / counter (gap) | +1 L | 0 | 0 L | +1 L | −1 L | +1 L | −1 L |
| Trap / wham | 0 L | 0 | 0 L | 0 L | −1 L | +1 L | 0 L |
| QB run / read option | +1 L | +1 L | 0 L | 0 L | −1 L | 0 L | +1 L (QB is the extra hat) |
| RPO (run with a glance/bubble tag) | +1 M | +1 M | +2 M (throw it) | 0 L | 0 L | +1 L | +1 L |

The "8+" column already includes the personnel/formation confound. Apply it only through the sim's box,
never on top of it.

### 9.2 Pass family × coverage

Families map onto sim concepts:
- **Quick:** slant-flat, stick, hitch.
- **Man beaters:** mesh, drive, rubs, option.
- **Hi-lo flat:** smash, curl-flat.
- **Vertical:** four verticals, seams.
- **Flood:** three levels on one side.
- **Middle intermediate:** dagger, seam-dig, Mills.
- **PA deep:** play-action deep crossers/posts.
- **Screen.**
- **RB/checkdown.**

| Pass family | C0 | C1 | C1 Robber | 2-Man | C2 | Tampa 2 | C3 | C3 Match | C4 | C6 | Fire zone |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Quick game | +2 M | +1 M | +1 L | −1 L | −1 L (squat CB) | 0 L | +1 L | +1 L | +1 L | 0 L | +1 L (hots) |
| Man beaters (mesh/rub/option) | +1 L | +2 M | 0 L | +1 L | −1 L | −1 L | 0 L | +1 L | 0 L | 0 L | 0 L |
| Hi-lo flat (smash/curl-flat) | 0 L | −1 L | 0 L | −1 L | +2 L | +1 L | +1 L | 0 L | +1 L | +1 L | 0 L |
| Vertical (4 verts/seams) | +1 L (if protected) | 0 L | 0 L | −2 L | +1 L | 0 L | +2 L | −1 L | −1 L | 0 L | +1 L |
| Flood / sail | 0 L | 0 L | 0 L | −1 L | +1 L | +1 L | +2 L | +1 L | 0 L | +1 L | 0 L |
| Middle intermediate (dagger/dig) | −1 L (time) | +1 L | −1 L | 0 L | +1 L | +2 L | +1 L | 0 L | +1 L | +1 L | +1 L |
| PA deep (crossers/posts) | −2 L (sacks) | +1 M | 0 L | −1 L | 0 M | 0 L | +2 M | +1 L | +1 M | +1 L | −1 L |
| Screens | 0 M | −1 L | −1 L | 0 L | 0 L | 0 L | 0 L | 0 L | +1 L (light box) | 0 L | −1 M (2024) |
| RB/checkdown | −2 L (no time) | 0 L | −1 L | +1 L | 0 L | 0 L | 0 L | 0 L | +1 L | 0 L | −1 L |

Notes:
- **Cover 0 cells are high-variance.** Store them with a variance multiplier of about 2 (est.).
- **QB scrambles** belong in the 2-Man column (+1 to +2 for mobile QBs). That is a QB-trait modifier, not a
  concept cell.
- **The man-vs-zone gap overall:** offences do somewhat better against man, but splits don't persist
  (PFF). So keep row tilts small: no cell should move the AI's choice probability by more than about ×2
  (section 10).

### 9.3 Sim tuning target: rulebook concepts × rulebook calls

Hypothesis for test harnesses (est.; L unless noted). The value is the *expected sign* of
(concept EPA vs this call − concept EPA vs all calls).

| Concept | C1 | C2 | C3 | C3M | T2 | C4 | Palms | 2-Man | C0 | Fire |
|---|---|---|---|---|---|---|---|---|---|---|
| Four verticals | 0 | +1 | +2 | −1 | 0 | −1 | −1 | −2 | +1 | +1 |
| Slant-flat | +1 | −1 | +1 | +1 | 0 | +1 | 0 | −1 | +2 | +1 |
| Smash | −1 | +2 | +1 | 0 | +1 | 0 | −1 | −1 | 0 | 0 |
| Dagger | +1 | +1 | +1 | 0 | +2 | +1 | 0 | 0 | −1 | +1 |
| Curl-flat | −1 | −1 | +1 | 0 | 0 | +1 | +1 | −1 | 0 | 0 |
| Mesh | +2 | −1 | 0 | +1 | −1 | 0 | 0 | +1 | +1 | 0 |

**Use:** run N≥2,000 snaps per cell in the sim, then compare signs. If the sim gets a sign opposite to an
M/H-grade cell (or to more than about ⅓ of the L cells), a mechanism is wrong. Don't add a modifier to fix it.

### 9.4 Protection × pressure

| Protection | 4-man base | Stunts/games | Sim pressure | 5-man fire zone | Overload (to one side) | Cover 0 (6+) |
|---|---|---|---|---|---|---|
| 5-man / empty (+hots) | 0 | 0 L | −1 L | 0 L (hot) | −1 L | +1 L (hot) / high variance |
| 6-man slide | 0 | +1 L | −1 L (away from the slide) | 0 L | +1 L if slid toward, −1 L away | 0 L |
| 6-man man (BOB) | 0 | −1 L | −2 L | 0 L | −1 L | 0 L |
| 7-man max | 0 (fewer routes: −1 vs 7-coverage) | +1 L | 0 L | +1 L | +1 L | +1 L (one-on-one shots) |
| Quick game (≤2.5 s) | 0 | +1 M | +1 L | +1 M | +1 L | +2 M |
| Play-action (5–7-step fake) | +1 H (vs fit) | 0 L | −1 L | −1 L | −1 L | −2 L |

### 9.5 Offensive personnel × defensive personnel

The cell is the offensive edge on the expected play mix of that personnel, from the PFF 2018–20 data,
rescaled.

| Off personnel | Base (4 DB) | Nickel (5) | Big nickel (5, S as nickel) | Dime (6) |
|---|---|---|---|---|
| 21 | −1 H | +1 H | 0 L | +2 M (run) |
| 12 | 0 H | +1 M (run tax ~0.1/rush) | 0 L | +1 L |
| 13 / 22 | −1 L | +1 M (run) | 0 L | +2 L |
| 11 | +1 L (pass vs LBs) | 0 H | 0 L | −1 M (early downs) |
| 10 / empty | +1 L | 0 | 0 L | −1 L |

### 9.6 Meta-levers (multiplicative tilts, not separate plays)

| Lever | Against man-heavy | Against zone-heavy | Against disguise / rotation | Against substitution-heavy D | Confidence |
|---|---|---|---|---|---|
| Motion at the snap | +1 (+0.12 EPA) | 0 to +½ (+0.04) | 0 (a rotating defence nulls the read) | 0 | M |
| Play-action (under centre) | +1 | +1 | 0 | 0 | H (overall), L (splits) |
| Play-action (shotgun, 11) | +½ | +½ | 0 | 0 | M |
| Tempo / no-huddle | 0 | 0 | +1 (shrinks disguise) | +1 (locks personnel) | L |
| RPO | +1 vs Cover 0/1 run fits | 0 | 0 | 0 | M |
| Pressure (any blitz) vs offence | strong QB: −; weak QB: + | | | | M (QB-specific) |

---

## 10. How a game-plan / tendency AI should use these (without becoming rock-paper-scissors)

### 10.1 Principles from the data
1. **Edges are small and situational.** Even the strongest public effects (play-action, motion, personnel)
   are 0.05–0.15 EPA a play. Cells should *tilt* call weights, never *dictate* calls.
2. **Opponent splits are mostly noise.** Man-vs-zone splits don't persist half to half. Shrink every
   opponent-specific estimate toward the league prior. Example: a Beta/Dirichlet prior with an effective
   sample of about 150–300 dropbacks for coverage splits and about 60–100 snaps for situational tendencies
   (est.).
3. **Predictability is cheap but not free.** Repeating a play type has near-zero EPA cost in NFL data,
   because real defences can't fully exploit it (play-calling is hidden, and the counters themselves are
   small). A human player *can*, so the AI must still mix.
4. **No reading the call** (rulebook decision 19). The AI only sees what a coordinator can see: down,
   distance, field, clock, score, personnel, formation, and its own history of the opponent's
   *post-play revealed* calls (with charting noise).

### 10.2 Recommended model
- **Belief:** for each side, per situation bucket (down × distance band × field zone × personnel ×
  formation), a Dirichlet count over the opponent's call families.
  - Initialise it from the opponent's scheme (`schemes.json`) and league base rates.
  - Update after each play with what the coordinator *saw*: the revealed coverage family is charted
    correctly with probability = coordinator recognition rating (e.g. 0.6–0.95).
  - Decay old evidence (half-life about 1 game within the season, a few games across seasons).
- **Expected edge** of own call *c*: E[adv(c)] = Σ_d belief(d) × M[c][d] × w(conf[c][d]), with
  w(H)=1, w(M)=0.7, w(L)=0.4 (est.).
- **Choice:** p(c) ∝ base(c) × exp(β × E[adv(c)]), where:
  - β is the coordinator's "game-plan aggression" (about 0.3–0.8 per matrix point).
  - The **tilt is capped**: p(c)/base(c) ∈ [0.5, 2.0].
  - A **minimum entropy** applies per situation bucket (e.g. no single call family above 45% outside of
    obvious situations like 4th-and-goal).
- **Self-scouting:** each side keeps the same counts on *itself* (what the opponent can see). When its own
  distribution in a bucket drifts more than X from its scheme base (KL > threshold), it raises β on
  tendency-breakers.
  - This is the "chess match": the AI knowingly calls the counter to its own tendency (e.g. play-action from
    its run formation, a pass from 21 personnel, coverage that looks like Cover 2 but rotates to Cover 3).
- **Adjustment cadence:** belief updates every play, but the *game-plan* weights (β, base mix) change only at
  **natural breakpoints**:
  - After each series (small, ±10% est.), at halftime (moderate), and after a big swing.
  - "Halftime adjustments" in the data are mostly regression to the mean, so the size should be modest,
    scaled by the coordinator's adjustment rating, and *never* a full switch.
- **Shrink outcome evidence harder than call-frequency evidence.** "They called Cover 3 on 60% of 3rd
  downs" stabilises fast. "We gain 0.4 EPA against their Cover 3" is noise for weeks. Update M itself (the
  matrix) only at season level, if ever. M is a league belief, not a per-game estimate.

### 10.3 Anti-exploit guards (human vs AI)
- **The AI defence tracks the human's calls** by formation and personnel exactly as above, so formation
  tells get punished in a bounded way.
- Humans can't get a deterministic "always beats" because:
  1. The sim resolves the play physically (counters are probabilistic).
  2. The AI's mix has a cap and entropy floor.
  3. The disguise dial hides the shell until the snap.
  4. Pressure from the AI defence rises when the human repeats a quick-game answer (a fire zone or sim drops a
     lineman into the hot window: the counter-counter).
- **Avoid perfect information leaks in the UI:** the pre-snap read the human gets should be the *disguised*
  shell, matching what the AI QB sees with its recognition rating.
- **Monitor and fix in tuning:** log EPA per (human call family × AI call family). Any cell above +0.3 EPA
  sustained over 500+ snaps is an exploit. Fix the mechanism or the AI's tilt bounds; do not patch the cell
  with a modifier.

### 10.4 Coordinator ratings that should drive this
- **Recognition / charting accuracy:** how well he reads the opponent's revealed calls.
- **Adaptability** (β and adjustment size): how hard he tilts toward counters.
- **Discipline / self-scout:** how strongly he breaks his own tendencies.
- **Disguise** (defence) and **motion/shift usage** (offence).
- **Aggression:** blitz and 4th-down appetite. Already exists as a DC dial (rulebook 12).

---

## 11. Data suggestions

**A. `data/schemes/counters.json`** (league belief matrices; one file):

```json
{
  "scale": "adv -2..2 relative to concept average; conf H|M|L",
  "epaPerPoint": 0.1,
  "confWeight": { "H": 1.0, "M": 0.7, "L": 0.4 },
  "runVsFront":   { "inside_zone": { "light_2high": [1,"M"], "neutral": [0,"M"], "box8": [-1,"M"], "tite": [-1,"L"], "bear": [-1,"M"], "slant": [-1,"L"], "cover0": [-1,"L"] } },
  "passVsCoverage": { "quick": { "c0": [2,"M"], "c1": [1,"M"] } },
  "protVsPressure": { "slide6": { "sim": [-1,"L"] } },
  "personnel": { "21": { "base": [-1,"H"], "nickel": [1,"H"], "dime": [2,"M"] } },
  "levers": { "motion": { "man": 0.12, "zone": 0.04 }, "playAction": { "underCenter": 0.12, "shotgun11": 0.05 } },
  "variance": { "c0": 2.0, "fire_zone": 1.4 }
}
```

**B. Playbook entries** (extend the existing `concept` string to tags the matrices can key on):
- **Offence:** `family` (quick / man_beater / hi_lo / vertical / flood / middle / pa_deep / screen /
  checkdown / inside_zone / outside_zone / duo / gap / trap / qb_run / rpo), `protection`
  (empty5 / slide6 / man6 / max7), `fromUnderCenter`, `motion` (none / jet / orbit / return /
  shift), `paFake` (bool).
- **Defence:** `shell` (0 / 1 / 2 high, plus post-snap rotation target), `coverageFamily`, `front`
  (over / under / tite / bear / odd), `rushers`, `dropper` (a lineman drops = sim), `pressureSide`.

**C. Scheme `tendencies` additions:**
- Offence: `motionRate` (league 0.64), `underCenterRate`, `tempoRate`, `heavyPersonnelRate`, `rpoRate`
  (0.08).
- Defence: `twoHighRate` (~0.42), `manRate` (~0.23), `simPressureRate` (early down ~0.19),
  `baseVsHeavyRate`, `disguiseRate`, `stuntRate`.

**D. Coordinator fields:** `recognition`, `adaptability` (β 0.3–0.8), `selfScout`, `adjustmentCadence`
(series / half), `disguise`, `aggression`.

**E. Game plan (design A #3)**, keyed by situation bucket:
- `focusFamilies` (offence: up to 3 tilts); `attackCoverage` (which coverage family to target).
- Defence: `takeAway` (which offensive family or player to shade toward, e.g. a bracket or a robber), and
  `tendencyAlerts` (opponent buckets with >65% one family, shrunk).

---

## 12. Rulebook gaps (priority order for counters to *emerge*)

1. **Called fronts and run fits** (Over / Under / Tite / Bear + slant / run-blitz). Today fits go by alignment
   only. Without fronts there is no run-vs-front interaction at all.
2. **Run checks / box counting:** the offence can't check out of a run into Cover 0 (2.4 yd) or out of a pass
   into a light box. Add a pre-snap "numbers" check gated by QB recognition and the play's tag (RPO or
   kill call).
3. **Play-action with a bite model:**
   - Run-key defenders lose ticks to the fake (recognition-scaled; a stronger fake under centre).
   - Bootleg protection.
   - Deep crossers and PA posts in the concept list.
4. **Motion:**
   - A man defender travels (reveals man); zone players bump.
   - A running release at the snap.
   - QB read accuracy rises when coverage is revealed.
   - Disguise counters it.
5. **Protection calls and pressure packages:**
   - Slide direction and a count.
   - Sim pressure (a lineman drops into a hot window).
   - Line stunts.
   - Overloads.
   - 6-man protection with a TE (already listed in rulebook 20).
6. **Post-snap rotation / disguise beyond the shell:** e.g. two-high to Cover 3 or Cover 1 robber. This is
   needed so motion and the QB read have something to beat.
7. **Option routes and sight adjustments:** route conversions against man or zone, leverage, and the
   hot/blitz side. Without them, quick game and man beaters can't adapt to coverage the way real ones do.
8. **More concepts:** flood/sail, drive/shallow, Mills (post-dig), Y-cross, stick, screens (RB/WR/TE).
   Today's six concepts cover only part of the 9.2 rows.
9. **Personnel and formations:** TE and 2-back sets (rulebook 20), base vs nickel vs dime substitution
   by the AI, and big nickel.
10. **Tempo / substitution rule:** the defence may substitute only if the offence does; a no-huddle call
    sheet (simple calls only); per-rusher fatigue over consecutive snaps.
11. **Gap-scheme runs:** pulling guards/tackles, kick-outs, down blocks. Needed for the gap-vs-tite edge.
12. **QB scrambles:** needed for the 2-Man weakness to exist.
13. **Opponent tendencies on the call sheet** (already listed in rulebook 20): implement section 10's belief
    model rather than fixed per-call multipliers.

---

## Sources

- https://www.pff.com/news/nfl-pff-data-study-passing-performance-against-man-and-zone-coverage — PFF (2019): man/zone splits unstable; man-minus-zone has ~0 split-half correlation; ~60/40 zone/man.
- https://www.pff.com/news/nfl-more-dime-defense-small-ball-modern-offense — PFF: EPA by offensive personnel against conventional/unconventional defence; nickel vs dime against 11 personnel (2018–20).
- https://www.pff.com/news/impact-of-defensive-packages-on-yards-per-carry-2015 — PFF: YPC by number of DBs (2012–14): 4.1 / 4.6 / 5.7.
- https://www.pff.com/news/nfl-screen-pass-rates-success-study-2025 — PFF: screens 2024; −0.15 EPA against the blitz, worse than runs.
- https://www.pff.com/news/nfl-is-evolving-five-schematic-trends-that-have-shaped-the-2025-season — PFF: motion 64%, man 22.6%, Cover 4/6 ~25%, base 29.6%, RPO 8.1% (2025).
- https://www.pff.com/news/nfl-how-nfl-offenses-are-getting-receivers-open-against-the-modern-defense-crossing-routes-san-francisco-49ers — PFF (2020): deep crossers 76% vs single-high, 55% off play-action.
- https://www.pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses — PFF: slant separation; corner routes against man.
- https://www.pff.com/news/nfl-reevaluating-rpo-run-pass-option-rushing-game-2021 — PFF: RPO pass EPA 0.110 vs 0.064; RPO rate 9.8% (2021).
- https://www.matchquarters.com/p/front-families-nfl-run-defense-data-mechanics — MatchQuarters (2026): EPA/YPC by front family and personnel (PFF 2025 charting).
- https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots — MatchQuarters: blitz-rate threshold, sim pressure rates 2021–25, run-game rates.
- https://www.matchquarters.com/p/stop-run-nickel-overhang-pressures-epa-tax — MatchQuarters: ~0.1 EPA nickel tax against the run (2025).
- https://www.matchquarters.com/p/defending-play-action-efficiency-problem — MatchQuarters: play-action 51.4% success against the blitz; ~42% two-high; ~72% zone.
- https://the33rdteam.com/?p=79391 — The 33rd Team: Lions 12 personnel against nickel (2024), Eagles against 12 personnel.
- https://www.espn.com.au/nfl/story/_/id/28170117/pre-snap-motion-given-ravens-edge-why-more-teams-use-it — ESPN (Seth Walder): motion at the snap +0.08 pass / +0.11 run; +0.12 against man vs +0.04 against zone.
- https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion — The Ringer: Ravens 1st in EPA allowed against motion (NGS, 2023).
- https://www.sharpfootballanalysis.com/analysis/play-action-week-1-ravens-cowboys/amp/ — Sharp: play-action 0.24 vs 0.07 EPA (SIS, 2019).
- https://www.sharpfootballanalysis.com/analysis/the-best-time-to-utilize-play-action/amp/ — Sharp: no need to establish the run; under-centre play-action gain vs muted shotgun-11 play-action.
- https://fivethirtyeight.com/features/can-nfl-coaches-overuse-play-action-they-havent-yet — FiveThirtyEight (Hermsmeyer): LB bite stable with play-action volume.
- https://sloanreview.mit.edu/?p=70266 — MIT Sloan podcast (Ted Nguyen) describing Baldwin's finding: play-action edge uncorrelated with run game.
- https://fivethirtyeight.com/features/nfl-offense-is-dead-but-its-unlikely-two-high-coverage-is-the-guilty-party — FiveThirtyEight (2022): two-high/single-high rates; EPA against two-high (cited via search summaries; page now redirects).
- https://www.pff.com/news/nfl-effect-of-formation-team-strength-on-box-defenders — PFF: box count weakly tied to rushing EPA (2015–21); mostly follows formation.
- https://www.sharpfootballanalysis.com/analysis/nfl-pace-2021-kingsbury-kyler-prescott/amp/ — Sharp: Arizona no-huddle 0.03 vs no-huddle + motion 0.17 EPA (2020).
- https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-player-performance-and-team-efficiency-are-affected-by-each-tick-on-the-play-clock — NGS: ~0.2 EPA drop from 15 s to 1 s on the play clock.
- https://numberfire.com/nfl/news/5477/how-does-offensive-tempo-affect-defensive-production-in-the-nfl — NumberFire: no clear tempo–defence relationship (2010–14).
- https://ftnfantasy.com/?p=8209 — FTN: first-half runs explain <2% of second-half YPC (no "wearing down").
- https://steelersdepot.com/2023/01/peyton-manning-dispels-idea-of-halftime-adjustments-you-eat-oranges-and-the-coach-says-lets-go — Peyton Manning on the halftime-adjustment myth (anecdote).
- https://www.yardbarker.com/nfl/articles/nfl_defenses_are_bringing_blitzing_back/s1_17304_41038171 — TruMedia via Yardbarker: offences negative EPA against the blitz for the first time in about a decade.
- https://www.sharpfootballanalysis.com/analysis/divisional-round-blitz-mahomes-allen-stafford-brady-rodgers/ — Sharp: QB-specific blitz vs 4-man splits.
- https://www.bruinsportsanalytics.com/post/which-quarterbacks-have-been-historically-great-against-the-blitz — Bruin Sports Analytics: working definition of simulated pressure.
- https://www.the33rdteam.com/breaking-down-nfl-man-zone-coverage-schemes/ — The 33rd Team: coverage shares including Cover 0 ~2.5%.
- https://jjgroner.substack.com/p/how-pre-snap-data-influences-play — Blog: repetition of play type has ~0 EPA slope (11 seasons); weak source.
- https://www.pff.com/news/nfl-pre-snap-motion-usage-reaches-new-highs-across-the-nfl — PFF: motion usage records.
