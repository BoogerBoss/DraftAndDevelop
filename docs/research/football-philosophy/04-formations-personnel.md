# 04. Formations, personnel, motion and tempo (modern pro, 2015+)

Researcher slice 4 of 9 (brief: `BRIEF.md`). Written 2026-11-17. Both sides of the ball.

**Summary.** The 2015-2025 pro game moved in two waves. Wave one (to about 2021-23) was spread-and-sub:
11 personnel climbed from ~55% (2015) to ~62-66% of snaps, two-back sets collapsed (21+22 fell from 33% in
2008 to ~11% by 2015-17), shotgun/pistol reached ~71% (2023), and defences answered by living in nickel
(base fell to a low of ~20.5% in 2023). Wave two (2023 on) is the McVay/Shanahan "condensed and heavy"
correction: under-center snaps rose from 28.6% (2023) to 35% (2025) and 42.5% in week 1 of 2026; 2+ TE
snaps rose from 26% (2023) to 33% (2025); 13 personnel set a record (1,845 three-TE plays in 2025; Rams 31%
of snaps); 6-OL sets tripled through 2025; base defence rose back to ~29.6%. Across both waves, pre-snap
motion/shift climbed steadily every year (PFF: 38.0% in 2015 to 63.9% in 2025), and motion *at the snap*
went from 4% (2017) to 22% (2023). Motion works because it forces the defence to show man or zone,
re-leverages defenders and creates run-blocking angles; ESPN found its edge is roughly three times larger
against man (+0.12 EPA/play) than against zone (+0.04). Tempo is a niche tool: no-huddle is ~9-12% of snaps
league-wide, mostly two-minute, with a few teams (Kingsbury-style) far higher. Defences match personnel almost
mechanically: 5+ DBs against 11 personnel on 95.6% of snaps (2025), roughly 60/40 base vs sub against 12 and
21, and dime on ~43% of 3rd-and-7-to-10. For the sim, the biggest gaps are: one formation only (a 2x2 with four
WRs, i.e. 10 personnel, against what is effectively a dime), no TE/FB, no under-center or pistol, no motion,
no defensive strength rules, and no personnel matching. The management data already has 11/12/third-down/short
yardage/goal-line packages, but no 21, 13, 10/empty, 6-OL or big-nickel packages, and nothing that varies
formation or motion by scheme.

Source tags used below: **[src]** = sourced number (source list at end); **[est]** = my estimate or
coaching convention not tied to a published number; **[mem]** = widely reported figure I could not re-verify
in this session.

---

## 1. Offensive personnel groupings

### 1.1 Notation
Two digits: RBs (incl. FB) then TEs; WRs = 5 - RB - TE. Common: **11** (1 RB 1 TE 3 WR), **12** (1-2-2),
**13** (1-3-1), **21** (2-1-2, usually FB), **22** (2-2-1), **10** (1-0-4), **01/00** (empty-heavy, 0 RB),
**20** (2-0-3), **"6 OL / jumbo"** (an extra OL reporting as eligible; tracked as 11*, 12*, etc.). The sim's
current offence is **10 personnel** (A, B, X, Y all receivers, one back, no TE).

### 1.2 League usage by year

| Season | 11 | 12 | 13 | 21 | 22 | 10 | Notes / source |
|---|---|---|---|---|---|---|---|
| 2008 | 34% | 20% | – | 23% | 10% | – | PFF [src] (pre-scope baseline) |
| 2013 | 51% | 19% | – | 13% | 5% | – | PFF [src] |
| 2015 | 55% | 21% | ~4% [est] | 8% | 4% | ~1% [est] | PFF [src] |
| 2016 | 59% | 17% | ~4% [est] | 7% | 3% | ~1% [est] | PFF [src] |
| 2017 | 58% | 19% | 4% | 8% | 4% | 1% | PFF [src]; every team's primary group was 11 |
| 2018-20 | ~58-60% | ~18% [est] | ~4% [est] | ~7% [est] | ~3% [est] | ~1% | PFF dime study: 3 WR on ~60% of snaps 2018-20 [src] |
| 2020-21 | ~60-63% (peak era) | ~18% | | | | | 11 "the norm" by 2020; dime at all-time high [src: Footballguys]. TruMedia: 11 crept 53% to 63% over the decade [src] |
| 2022 | ~62% [est] | 18.4% | | 21+22+13 combined 16.6% (2022-23) | | 10+20+empty 4.2% | NFL NGS / StatsBomb [src]; no team used 12 on 30%+ |
| 2023 | 62.1% | 19.3% | | | | | NFL NGS [src]; 12 = 2nd-highest since 2016 |
| 2024 | ~60% [est] | ~22% [est] | | | | | 3+ WR on 62.6% (lowest since 2019) [src: Sharp]; preseason early-down 11 = 62% vs 66% (2023), 12 = 29% vs 23% [src] |
| 2025 | ~58.1% | ~22.0% | ~5.4% | ~6% [est] | ~3% [est] | ~1% [est] | FantasyFootballers table [src]; sub-3-WR on 41.7% of plays (prior 9-yr avg <38%) [src: NFL.com]; 1,845 three-TE plays, most since 2007 [src: ESPN] |

Two-plus-TE share (Sharp) [src]: 2021 28%, 2022 27%, 2023 26%, 2024 30%, 2025 33%. Multiple TEs on 25.5% of
pass plays in 2025, highest since NGS began (2016) [src: NFL.com chip article]. In-season drift: heavy sub-3-WR
usage 38.8% in 2025 weeks 1-9, 44.5% weeks 10-18; no team hit 42% heavy in a single week 2016-2024, then it
happened eight times in the last nine weeks of 2025 [src].

**Takeaway for the sim/league model:** default league mix 2025-26 ≈ 11: 58%, 12: 22%, 13: 5-6%, 21: 6%,
22: 3%, 10/empty/20: 3-4%, 6-OL variants: 3-5% (overlapping the above) [est, anchored on the sourced points].

### 1.3 Per-team ranges (who sits at the ends)

| Grouping | High end | Low end |
|---|---|---|
| 11 | 2025: Titans 73%, Texans 72%, Jaguars 71% [src: Sharp]; 2024 Seahawks 77.4% (3rd) [src]; 2019 Bengals 75.3% [src]; McVay Rams ~85-89% in 2018-21 [mem] | 2025 Ravens 30% (lowest) [src]; 2022-23 Ravens used 22 as base [src: StatsBomb] |
| 12 | 2023 Packers 2-TE on 32.9% [src]; 2025 Browns most 12 plays (409 att) [src: ESPN] | 2025 Chargers ~60 plays [src] |
| 13 | 2025 Rams 31% of snaps; 44.8% in one game vs SF [src]; Bears 94 snaps (5th) | 2025 Patriots 0 [src] |
| 21 | 2025 49ers most (385 plays, ~35% [est from count]); Dolphins 234 (2nd) [src] | 2025 Bears, Rams, Cardinals 0 [src] |
| 22 | 2025 Bills most (146 plays); 2026 wk 1 Giants 23.5%; Ravens 14.4% over 5 years [src] | 5 teams 0 in 2025 [src] |
| Heavy overall | 2024 Ravens ~2/3 of snaps heavy, 11 rank last [src: SIS]; 2026 wk1 Giants 67.6% with 2+ TE and/or FB [src] | |
| 6+ OL | 2025: Texans, Dolphins, Lions each >1/3 in single late weeks; Steelers, Cardinals, Jaguars, Packers >10% [src: PFF] | Rams and 49ers 0 in 2025; McVay none in 3+ years [src] |

**Personnel diversity** (SumerSports, 2022) [src]: Falcons used 11/12/21/22/13 each ≥5%, none above 35%; 49ers
one of six teams with ≥4 groupings at ≥5%; Bills and Giants lived in 11. Game-level: each extra grouping used
(2 to 5) went with a roughly linear rise in EPA/play (since 2016). Treat "diversity" as a coordinator trait.

### 1.4 What each grouping is for (identity, roles, key ratings)

| Group | Why teams use it | Roles needed | Key ratings |
|---|---|---|---|
| 11 | Spread the defence, force nickel, 3 WR passing; still a credible run look with an inline TE | X/Z boundary WRs, slot, Y (inline or flex TE), HB | WR speed/route/release; slot quickness; TE block + route balance |
| 12 | One personnel, two answers: base-D runs vs sub, or throw vs base (LB on TE). Wide-zone/play-action base for the Shanahan/McVay tree | Inline Y (block), flex F/U (move TE) | TE run block strength/technique; F route running/speed |
| 13 | Heavy run and play-action; forces base or big nickel; then releases all three TEs vs heavy D | 2 inline + 1 move TE | TE block; 1 WR must win alone |
| 21 | Fullback iso/lead, wide zone with lead, play-action keeps; FB/"H" moves in motion. Shanahan core | FB (lead/iso blocker, check-release), HB | FB strength/block technique; HB vision |
| 22 | Short-yardage/goal line downhill; Ravens/Bills/Giants style power | FB + 2 inline TE | Strength, run block |
| 10 / empty | Pure spread, quick game, isolate LB/S in coverage; QB must handle pressure (no back to protect in empty) | 4-5 WRs, a back that can split out | Route/hands; QB recognition and release time |
| 6 OL (jumbo) | Gap/duo runs and shot play-action; extra OL declares eligible | 6th OL ("tackle eligible") | OL strength |

Run/pass tendency by personnel (PFF, 2018-20) [src]: 21 run 52%, 12 run 48%, 11 run 29%, 10 run 20%. 2024
Packers ran 41% from 11 (league high) [src: SIS]. 6+ OL plays (2025): 73% run, 22% play-action, 5% dropback
[src]. Pistol pass rate 35.7% (2023) [src].

---

## 2. Formations

### 2.1 QB alignment: shotgun / pistol / under center

| Season | Under center | Shotgun+pistol | Source |
|---|---|---|---|
| 2011-14 | 59 / 51 / 43 / 39% UC | gun 41 / 49 / 57 / 61% | CBS [src] (pre-scope) |
| 2015 | ~38% [est] | | Eagles (Kelly) first team under 10% UC [src: Sportradar via La Nacion] |
| 2017 | 41.4% (Sportradar high since 2015) | ~59% | [src] |
| 2018-19 | ~38-36% [est, declining] | | Sportradar: UC fell six straight seasons to 2023 [src] |
| 2020 | | 65.2% | Sharp [src] |
| 2021 | | 65.4% (SIS: 66%) | Sharp, SIS [src] |
| 2022 | | 67.0% | Sharp [src] |
| 2023 | 28.6-29% (low) | 71.3% | Sportradar/Sharp [src] |
| 2024 | 30.3-30.5% | ~69.5% | Sharp [src] (AP once quoted 34.7%, an outlier) |
| 2025 | 34.8-35% | ~65% | Sharp, ABC/ESPN [src] |
| 2026 wk 1 | 42.5% (highest since 2012) | | ESPN [src]; Raiders 64.2%, Giants 51.5%, Chiefs 43.3%, Commanders 26.9% |

**Pistol** (QB ~4 yd, back directly behind): >5% of league snaps in 2023, most in a decade (TruMedia) [src];
Falcons ~25% over three seasons, Dolphins 20.4% (2023), Ravens 35.2% in Jackson's early years then 8.8% in
2023 [src]. Pistol is run-leaning (35.7% pass in 2023) and hides the run direction (no offset back).

**Why it matters:** under center means play-action. Week 1 2026: play-action on >75% of under-center
dropbacks vs 9.5% from gun/pistol; since 2021 UC dropbacks average 0.11 EPA vs 0.04 from gun [src: ESPN].
Under center also allows true wide zone, toss, and gap runs with downhill angles; shotgun favours zone read,
RPO, quick game and pass protection (QB already at depth). Designed QB runs from gun peaked in 2022 (>31/week,
6.0 ypa) and fell to 4.3 ypc / 48.4% success in 2025 [src].

### 2.2 Receiver distributions (width side to side)

| Formation | Description | Notes and rates |
|---|---|---|
| 2x2 | Two eligible each side (the sim's only set) | 2024 Eagles used 2x2 most in NFL [src: SIS]. Balanced: defence sets strength by TE / field |
| 3x1 (trips) | Three to one side, single X backside | 3x1 with TE as #3 ("3x1 Y") — 2024 Commanders 3rd [src: SIS]. Isolates X; stresses #3 coverage rules |
| Nub trips / 3x1 nub | Trips to one side, TE alone (no WR) on the other | Gives the backside a run-strength TE |
| Bunch | Three receivers in a tight triangle (≤ ~2 yd apart) | Man beater (free releases, rubs); 3rd down, red zone [src: Football Film Room] |
| Stack | One receiver directly behind another | Release-off-the-line answer to press man |
| Empty (5 wide) | No back; 3x2 or 4x1 | SIS: empty dropbacks 11.9% (2016) to 14.3% (2020), rising every year [src]. Isolates LBs; no RB to protect |
| Condensed / tight splits | WRs inside the numbers / near the formation | League avg 11.0% in 2016 [src]; Seahawks 54.2% in 2025 (2nd), Texans most in 2024 (~27 plays/game) [src]. Average formation width fell from 28.1 yd (2016) to 21.7 yd (2026, Defector) [src] |
| Heavy / jumbo / goal line | 2-3 TE, FB, 6th OL, all tight | 6+ OL 2025: 2.3% (wks 1-4) to 7.1% (wks 11-14) [src] |
| Wildcat / direct snap | Non-QB takes the snap | Rare: "direct snap" plays through wk 7 each year are a few dozen league-wide; 2025 more than 2024, fewer than 2022-23 [src: The Spade]. Treat as <0.5% [est] |

No reliable public league rate for trips/bunch by year. **Estimates** for a modern league default:
2x2 ~35%, 3x1 (incl. nub/trips TE) ~35%, heavy/2-TE tight sets ~15%, empty ~6-8% of all snaps (~14% of
dropbacks), bunch/stack as a sub-tag of 2x2/3x1 on ~10-15% [est].

**Why condensed works:** shorter WR splits create crack/insert blocking angles on the edge, room to break
outside, and more stacks/rubs vs man; it also enables chip blocks (chip rate 21.3% of pass plays 2023, 23.9%
2024, 26.8% 2025; chips add ~0.6 s time-to-pressure, 3.43 s vs 2.84 s) [src: NFL.com]. Cost: invites the
defence to crowd the box and blitz (Defector ties higher blitz rates and 5-man fronts, 34%, to tighter
formations) [src].

### 2.3 Back / TE alignments (needed for strength and run rules)
- **Back:** gun offset (sim default), pistol, under-center I (FB + HB), offset I, split/"pro" (two backs side
  by side), sniffer (H-back/FB at the end of the line, off the ball).
- **TE:** inline (on the line, next to tackle), wing (off the ball outside the tackle), flexed/detached (slot),
  "nub" (inline with no WR outside him). These decide run strength (2.5) and #1/#2/#3 numbering.

### 2.4 Formation diversity and tendencies
- Shanahan/McVay trees: one personnel group, many formations ("formation multiplicity"): 12 and 21 aligned as
  2x2, 3x1 or even empty to make the defence's personnel wrong for the call [est, coaching convention].
- Tendency tells defences key on: run rate by back offset (strong-side vs weak-side runs), by TE side, by
  under-center vs gun, by personnel (1.4). A game-plan model should let a sharp DC exploit unbroken tendencies.

---

## 3. Motion and shifts

### 3.1 Definitions
- **Shift:** two or more players move and reset (all set 1 s before the snap).
- **Motion:** one player moving at the snap or before; only one man may be moving at the snap, and not toward
  the line.
- **Motion at the snap ("snap motion"):** the man is still moving when the ball is snapped (jet, orbit, fly,
  glide, "zip"). **Motion and set:** he moves and stops.
- NGS classifies 19 motion types incl. jet, orbit, fly, glide, exit [src]. Useful sim set [est]:
  - **Across (zip/zoom):** WR/TE crosses the formation and resets (changes strength).
  - **Jet:** full-speed flat motion at the snap behind/at the line; threatens sweep, then fakes.
  - **Orbit:** loops behind the QB the other way (a jet reversed); pulls flow.
  - **Fly / glide:** shorter speed motion; glide often toward the back for a flat route.
  - **Short / "cheat" / tip:** a step or two in to tighten a split or crack (condensed).
  - **Return (yo-yo):** go across, come back; beats defences that switch.
  - **Exit / empty:** back motions out of the backfield to empty.
  - **In-to-block ("bomber"):** WR/TE motions into the box to block or insert.

### 3.2 Usage by year (PFF; motion or shift before the snap) [src]

| 2014 | 2015 | 2016 | 2017 | 2018 | 2019 | 2020 | 2021 | 2022 | 2023 | 2024 | 2025 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 37.6% | 38.0% | 38.4% | 40.5% | 43.0% | 46.8% | 50.0% | 51.8% | 55.4% | 56.4% | 61.5% | 63.9% |

- **Motion at the snap:** 4% of snaps (2017) to 22% (2023) per ESPN's Seth Walder [src: The Ringer]. 2024-25
  ~25%+ [est, trend].
- **The McVay/Shanahan effect:** McVay arrived 2017; the league rate went 40.5% to 63.9% by 2025 (+23 pts).
  The jet/at-the-snap explosion (5x) is the more specific McVay/Shanahan/McDaniel signature.
- **Team extremes:** Dolphins (McDaniel) 80.3% (2023 NGS record), 83.5% over five years [src]; 49ers 79.2%
  (2024) [src]; Rams 41.6% (2022), 67.6% (2023), 76.7% (2024 through wk 9, NFL high) [src]; Bills 80% (2025
  high) [src]; Broncos 41% (2024, last) to 55% (2025); Giants the only team under 50% in 2025 [src]. Texans
  were 5th-lowest motion in 2024 while leading condensed sets [src: SIS] (condensed and motion are separate
  levers).
- **Situations (2025)** [src]: 1st quarter 72%, 4th quarter 54%, two-minute 41% (tempo kills motion); more
  than 3/4 of screens use motion (Falcons 62 of 64).
- **Results:** completion 64.9% with motion vs 59.7% without (2025) [src]; Rams 2024 +1.4 yd/play and +8
  success with motion [src]; 2019: runs with snap motion +0.11 EPA/play, dropbacks +0.08 [src]. Motion's edge
  vs man coverage 0.12 EPA/play vs 0.04 vs zone [src: ESPN]. Young QBs gain most [src]. Motion plays produce
  fewer penalties than their share (54% of penalties on 64% of plays) [src]. Caveat: high motion rate alone does
  not correlate with being a good offence (The Spade, 2025) [src].

### 3.3 What motion tells the offence (the reads)
Rules the QB/sim can use [est, coaching convention, consistent with Rams/ESPN/Big Data Bowl sources]:
1. **A defender travels across the formation with the motion man** → man (Cover 1/0/2-man). Probability high
   but not certain (defences "lock" in some zones, and some man teams "switch").
2. **Defenders shift over one spot / LBs bump / no one travels** → zone.
3. **Safety rotation on motion** (one rolls down, the other to the middle) → single-high rotation is coming;
   the shell shown pre-motion was a disguise.
4. **No reaction at all to jet** → defence is in a pre-set zone with the backside safety/LB responsible.
5. **Count change:** motion can turn 2x2 into 3x1 and change who is #2/#3; the defence must re-number
   correctly or someone is uncovered (the main source of busts).
6. **Leverage:** motion toward the sideline flattens the defender's leverage (now inside), motion in creates
   crack angles and stacks (release vs press).
7. **Timing:** jet/orbit at the snap make LBs flow before the handoff (eye discipline test).

The Big Data Bowl 2025 work (arXiv 2502.16313) builds a man/zone classifier from pre- and post-motion defender
movement; it is the natural model for a sim "motion read" [src].

### 3.4 Defensive answers to motion (coaching vocabulary) [est, convention; terminology varies by tree]
- **Lock / run (man):** the man defender travels with the motion. Simple; tells the offence "man".
- **Switch / trade (man):** defenders exchange responsibilities on same-side or cross motion. Better disguise,
  keeps leverage, risk of a bust; beaten by return motion (KC vs PHI Super Bowl example) [src: Svec].
- **Bump (zone or man):** the next defender inside "bumps" out to the motion man, LBs slide one gap toward
  motion, the vacated defender takes the next man. Used in zone and in man with a robber. Keeps the box count
  honest.
- **Rock-and-roll / spin (safeties):** on motion that changes strength, the safeties rotate: the down safety
  spins back to the post, the post safety spins down to the new strong side (Cover 3/1 rotation follows the
  new #3 side). A defence that shows two-high pre-motion and spins to one-high at the snap is "rocking".
- **Buzz / sky / cloud:** which player takes the flat after motion: a safety buzzing down (sky), the corner
  squatting (cloud). Rotating to motion is how defences re-establish a 4-under count.
- **Check / kill:** two-high teams often check to a trips rule (Solo, Poach, 3-Deuce) when motion makes 3x1.
- **"Ignore" / pre-rotated:** some zone teams leave alignment fixed and let the call handle it (cheap but
  leaves leverage wrong).
- **Snap-timing:** Spagnuolo (KC) and Macdonald (BAL) use motion as a snap clock, starting rotations as the
  ball is snapped; both ranked top 6 in EPA allowed vs motion in 2023 [src: The Ringer]. KC blitzed 29%, BAL
  20% (simulated pressure) [src].
- **Jet answers:** the backside/"jet" defender (usually the backside safety or nickel) is assigned the jet man
  on the sweep; the playside force player stays outside; LBs must not over-run (keep the cutback).

### 3.5 Shifts and tempo interplay
Shifts force the defence to re-set strength and re-check fronts; motion rate drops in two-minute (41%) because
the offence can't afford the clock and the defence has fewer checks [src]. "Shift-to-tempo" (shift and snap
quickly) beats defences that wait for the final look to call coverage [est].

---

## 4. Tempo

### 4.1 Rates [src mostly PFF/Sharp; partial]
| Season | League no-huddle | Notes |
|---|---|---|
| 2018 | low (one of the slowest seasons since 1993) | Sharp/FO: 6 teams under 30 s neutral pace |
| 2019 | ~ | 9 teams under 30 s neutral pace; Bengals, Bills ~3% NH [src, table read uncertain] |
| 2020 | jump | 14 teams under 30 s neutral pace [src: Sharp] |
| 2023 | 9.0% | Colts led with 19.2% [src] |
| 2024 | 12.1% | Commanders (Kingsbury) 63 NH plays through wk 2, 30 more than anyone [src: CBS] |
| 2025 | 9.9% | Plays/game 64.3 (3-yr low) [src: PFF] |

PFF also cites a 58.2% no-huddle rate for Kingsbury's Washington (season unclear) [src, verify]. Plays per
team-game ~64-66 (rulebook already tunes 64).

### 4.2 Where tempo appears [est, convention]
- **Two-minute / end of half:** most no-huddle snaps; the sim already has a 14 s hurry-up clock.
- **Four-minute (milking):** opposite: huddle, snap late, under center runs (rulebook "burning clock" 39 s).
- **Situational tempo:** after an explosive gain or a defensive substitution mistake; to freeze tired DL; to
  keep a defence in base after a heavy-personnel play (no substitution means the defence can't sub).
- **"Sugar"/"muddle" huddle:** line up fast, then look to the sideline (the offence gets the last look).
- **Tempo identities:** Kelly Eagles 2015 (pure tempo), Kingsbury Cardinals/Commanders, Bills/Bengals with
  elite QBs in no-huddle "check-with-me" [est].

### 4.3 Substitution rule (needed for matching)
NFL rule: if the offence substitutes, the umpire holds the snap until the defence has had a chance to respond.
If the offence does **not** substitute, it can snap at will and the defence must play with who is on the field
(or risk 12 men). So tempo = personnel lock [src: rule; well known]. A sim needs: offence substitutes →
defence may match; offence goes no-huddle with the same 11 → defence keeps its package.

---

## 5. Defensive personnel and matching

### 5.1 Package definitions
- **Base 4-3 / 3-4:** 4 DBs (2 CB 2 S), 3 LB or 2 ILB + 2 OLB in a 3-4.
- **Nickel (4-2-5 or 3-3-5):** 5 DBs, the fifth a slot CB ("nickel").
- **Big nickel:** 5 DBs where the fifth is a third safety (box/rover), good vs 12 personnel runs and TE
  routes. Fangio/Vic tree, Lions hybrids [src: MatchQuarters].
- **Dime (4-1-6 / 3-2-6):** 6 DBs; mostly 3rd and long. "Money"/"dollar": 7 DBs, rare.
- **Heavy (goal line 5-3/6-2, short yardage):** 3-4 DBs, extra DL/LB.

### 5.2 League usage by year

| Season | Base | Nickel | Dime | Source |
|---|---|---|---|---|
| 2014 | <50% nickel (only season since PFF tracking) | | | PFF [src] |
| 2015-19 | falling | >50% every year | | PFF [src]; base declined 15 straight seasons to 2023 [src: PFF 6-OL] |
| 2018-20 | ~25% [est] | ~58%+ of snaps vs 11 | ~9% on 1st/2nd down; 13% vs 11 early downs; 43% on 3rd-and-7-10 | PFF dime study [src] |
| 2020 | | | dime all-time high | Footballguys [src] |
| 2023 | 20.5-21.2% (low) | 67.2% | 9.9% | NFL NGS / PFF [src] |
| 2024 | 22.7-23.5% | 65.2% | 9.9% | PFF / MatchQuarters [src]; only Lions and Rams >1/3 base |
| 2025 | 27-29.7% | 59-61% | 9.4% | PFF / NFL.com / MatchQuarters [src]; Lions base on 82.3% of 1st downs |

### 5.3 Response table (defensive personnel vs offensive personnel)

| Offence | Base (4 DB) | Nickel / big nickel (5) | Dime+ (6+) | Source |
|---|---|---|---|---|
| 11 | ~4% | ~80% | ~16% overall; 13% early downs; 40%+ on 3rd-and-long | 5+ DB vs 11 = 95.6% (2025) [src]; PFF "76% conventional" (2018-20) [src] |
| 10 / empty | ~0% | ~60% | ~40% | PFF 60/40 conventional/unconventional (2018-20) [src, conventional read as nickel] |
| 12 | ~55-60% | ~40-45% (incl. big nickel ~10-15%) | ~0-2% | PFF 60/40 (2018-20) [src]; 2024 Eagles 44.9% base / 53.8% nickel [src]; big-nickel split [est] |
| 21 | ~60% | ~40% | ~0% | PFF 60/40 [src] |
| 13 | ~75% | ~20% (big nickel) | 0 | [est] |
| 22 / jumbo / goal line | heavy (GL/short-yardage) 60%+, base remainder | rare | 0 | [est] |

Results: vs 21, base allowed -0.069 EPA/play and sub +0.072; vs 12, base 0.029 and sub 0.037; vs 11 nickel
0.021 and dime -0.038 (2018-20) [src: PFF]. Nickel vs dime against 11 on early downs: dime better vs pass
(passing EPA -0.072 vs +0.076, pressure 34% vs 28%), worse vs run (5.51 vs 4.64 ypc) [src]. That trade-off is
the whole personnel game in one table and should drive the sim's matching logic.

Team variance: 2025 Seahawks nickel on 77.8% of snaps vs offensive *sub* (heavy) packages, no other team above
60.5%; Patriots base with three DTs [src: NFL.com]. "Small-ball" nickel-vs-everything (Seahawks, Chargers
Minter) vs "match big with big" (Lions, Rams D) is a DC trait.

### 5.4 Matchup and substitution rules a DC follows [est, convention]
- Match personnel first, then formation: e.g. 12 in 2x2 detached (TE flexed out) often gets nickel even
  though personnel says base; a heavy offence going empty with base on the field gets a "check" (LB walks out on
  the TE, safety on the back) instead of a sub.
- Down/distance overrides: 3rd-and-7+ → dime even vs 11/12 (dime 43% of 3rd-and-7-10) [src].
- Matchups: best CB travels to the X (shadow) in some schemes; nickel vs the slot; big nickel/S vs the move TE;
  LB on RB. Bracket rules already exist in the sim (section 9).
- Offence counter: personnel with flexible players (a TE who can play slot, an RB who can split out) creates
  mismatches when the defence matches the label not the alignment.

---

## 6. Defensive alignment vs formations

### 6.1 Strength calls [est, convention; all trees have a version]
1. **Passing strength (coverage):** side with more eligible receivers (3x1 → trips side). Ties (2x2): TE side;
   no TE: field (wide side of the hash) or the back's side; some call the boundary to the back.
2. **Run strength (front):** the TE side (or wing / two-TE side); ties to the back's offset side, then field.
   Fronts are set "over/under" to it (strong-side DE in a 6/7-tech on the TE, 3-tech to the strength or away).
3. **Field/boundary** defences (common in quarters teams) align by hash instead of formation for the secondary
   and by TE for the front.
4. **Numbering** (already in the sim): #1, #2, #3 counted outside-in per side; back counts as #3 or #4 to the
   side he releases. Trips makes #3 an inside receiver whose vertical stresses the middle.

### 6.2 Alignment rules by formation [est, convention]
- **Overhang / apex:** vs a detached #2 (slot), the nickel/SAM "apexes" (splits the difference between the
  slot and the end man on the line). Vs an attached TE, he walks down to a 9-technique or stack. Vs a wide
  split, he moves inside (box count wins).
- **Box count:** defence wants one more box defender than the offence has blockers when it plays single-high
  (7 vs 6: 5 OL + TE); two-high plays plus-zero and fits with a safety. Formation width changes the count:
  condensed sets put more people near the box and invite 8-man boxes.
- **Trips (3x1):** Cover 3 teams: "Sky" (strong safety to the flat, Mike to the hook, Will "Seattle"/backside
  hook) or "Mable" (man on backside X, zone to trips). Quarters teams: **Solo** (backside safety helps on #3
  vertical, backside CB man on X), **Poach** (backside safety "poaches" #3), **Stubbie** (man on #1, Palms
  over #2/#3), **Special/MEG** (CB man everywhere on #1) [src: MatchQuarters, FootballNation]. Cover 1: "robber
  to #3" or "lurk".
- **Bunch:** **Box/Triangle** (4 defenders in quadrants: deep out, deep in, flat, short in), **In/Out** (two
  defenders split the releases inside/outside), **3-way / point** (point man takes first out or first in),
  **Bingo** (box rules, CB locks #1 if he stays outside) [src: FootballNation]. Man teams align at three
  depths (press, 3, 6 yd) so they don't get picked [src: Football Film Room].
- **Stack:** the defender over the stack takes the first outside release ("in/out" on two), or the press
  man takes the front man and the off man takes the back man; banjo = exchange on crossing releases.
- **Empty:** LBs/nickels widen to #3 on both sides; usually 5-man pressure or 3-man rush with 8 in coverage;
  defence knows there is no back to protect (sim: no RB to block).
- **Nub (TE alone):** the backside becomes the run strength; CB to that side often plays "cloud"/flat or
  folds inside.
- **Heavy / goal line:** linebackers fit gaps, corners press TEs, defence plays man/Cover 0 or 2-Man near the
  goal (sim already scales C0/C1 in the red zone).
- **Under center vs gun:** under center raises the run/PA probability; DCs play more single-high/rotated
  safeties and keep LB eyes in the backfield (PA discipline) [est].

---

## 7. Notable systems (identity, numbers, data mapping)

| System | Personnel mix (est from sourced anchors) | Formation | Motion | Tempo | Notes |
|---|---|---|---|---|---|
| Shanahan (SF) | 11 ~45%, 21 ~35%, 12 ~15% | UC ~45%, condensed, 2x2/3x1 | ~75-80% (79.2% 2024), heavy jet/orbit | Low | FB is a skill player; no 6-OL; 49ers 21 leaders 2025 [src] |
| McVay (LAR) | 2018-21: 11 ~85% [mem]; 2025: 11 ~50%, 13 31%, 12 ~15% | UC up sharply since 2022, condensed | 77% (2024) | Low | Same-look 11 then flipped to heavy 13 [src] |
| McDaniel (MIA) | 11 ~55%, 21 ~20% (234 plays 2025), 22 some | Pistol 20% (2023), condensed | 80-84% | Low-med | Speed motion, jet; also 6-OL weeks in 2025 [src] |
| Kubiak/Ravens-style power (BAL, Roman to Monken) | heavy ~2/3, 11 last (30% in 2025), 22 as base | Pistol 35% (early Jackson years), UC | med | Low | QB run game, 6-OL, TE trio [src] |
| Spread / Air Raid (e.g. 2024-25 Texans, Titans, Jaguars) | 11 ~70%+, 10/empty 5% | Gun 80%+, 2x2 / empty | med-low | med | Texans: condensed leader but low motion [src] |
| Kingsbury tempo (WAS) | 11 ~70% | Gun ~75%, 2x2 | med | Very high (58% NH claimed) | [src, verify] |
| Reid (KC) | 11 ~60%, 12 ~25% | UC rising (doubled since 2023), bunch, RPO 199 calls in 2025 | 60-70% | med | [src] |

---

## 8. Data suggestions (scheme library and game-plan model)

### 8.1 Packages to add to `data/roster/depth.json`
Today: base_off (11), twelve, third_down (11 with flex TE), short_yardage (21-ish 2 TE+FB), goal_line_off (13
+FB), base_def, nickel, dime, goal_line_def, short_yardage_def. Add:
- **Offence:** `twentyone` (21: FB + HB + 1 TE + 2 WR), `thirteen` (1 RB 3 TE), `twentytwo` (22), `ten`
  (4 WR, the sim's current set), `empty` (5 eligibles split out; may reuse 10/11 personnel), `jumbo` (6 OL,
  slot `OL6` role "Tackle eligible").
- **Defence:** `big_nickel` (third safety in "Big nickel" role, which already exists in positions roles),
  `three_four_base` variants if 3-4 front matters, `dollar` (7 DB, Hail Mary only).

### 8.2 Scheme entry fields (offence)
```
"personnel":   { "11": 0.58, "12": 0.22, "13": 0.05, "21": 0.07, "22": 0.03, "10": 0.03, "jumbo": 0.02 },
"formation":   { "qb": { "underCenter": 0.35, "pistol": 0.05, "gun": 0.60 },
                 "width": { "2x2": 0.35, "3x1": 0.35, "tight": 0.15, "empty": 0.07, "bunchStackTag": 0.12 },
                 "condensedRate": 0.25, "diversity": 0.5 },           // diversity = how many groups/formations per personnel
"motion":      { "rate": 0.62, "atSnapRate": 0.25,
                 "types": { "across": 0.35, "jet": 0.20, "orbit": 0.08, "short": 0.20, "return": 0.05, "exit": 0.07, "toBlock": 0.05 },
                 "shiftRate": 0.15 },
"tempo":       { "noHuddleRate": 0.10, "twoMinuteNoHuddle": 0.9, "tempoAfterExplosive": 0.15, "freezeSubs": 0.3 },
"runByPersonnel": { "11": 0.29, "12": 0.48, "13": 0.65, "21": 0.52, "22": 0.70, "10": 0.20, "jumbo": 0.73 },
"playActionByAlignment": { "underCenter": 0.40, "gun": 0.10 }       // of dropbacks; UC PA >75% of UC dropbacks in wk1 2026
```
Default values above are the league-average anchors from sections 1-4 [mixed src/est]. Per-family presets
(suggested, [est]):

| Family (schemes.json id) | 11 | 12 | 13 | 21 | 22 | 10/empty | jumbo | UC | motion | at-snap | no-huddle |
|---|---|---|---|---|---|---|---|---|---|---|---|
| west_coast (Shanahan/McVay tree) | .48 | .17 | .08 | .22 | .02 | .02 | .01 | .45 | .75 | .35 | .05 |
| air_raid | .74 | .06 | .00 | .02 | .00 | .16 | .02 | .12 | .50 | .15 | .18 |
| spread (option/RPO) | .66 | .16 | .02 | .06 | .02 | .07 | .01 | .15 | .60 | .25 | .15 |
| power_run | .35 | .25 | .10 | .10 | .10 | .02 | .08 | .45 | .55 | .15 | .05 |
| zone_run (wide zone) | .50 | .22 | .08 | .12 | .04 | .02 | .02 | .45 | .70 | .30 | .06 |

These need to replace (or derive) the current `packages` shares, which use only five packages.

### 8.3 Defensive personnel response table (DC data)
```
"personnelResponse": {        // offensive personnel -> defensive package shares, before down/distance mods
  "11":    { "base": 0.04, "nickel": 0.80, "big_nickel": 0.02, "dime": 0.14 },
  "10":    { "nickel": 0.60, "dime": 0.40 },
  "empty": { "nickel": 0.55, "dime": 0.45 },
  "12":    { "base": 0.55, "nickel": 0.30, "big_nickel": 0.15 },
  "21":    { "base": 0.60, "nickel": 0.30, "big_nickel": 0.10 },
  "13":    { "base": 0.70, "big_nickel": 0.20, "short_yardage_def": 0.10 },
  "22":    { "base": 0.45, "short_yardage_def": 0.40, "goal_line_def": 0.15 },
  "jumbo": { "base": 0.40, "short_yardage_def": 0.45, "goal_line_def": 0.15 } },
"situationMods": { "3rd_7plus": { "dime": 3.0 }, "goal_line_inside_3": { "goal_line_def": 4.0 }, "two_minute": { "dime": 2.0 } },
"dials": { "smallBall": 50, "matchBigWithBig": 50 }   // small ball moves base->nickel (Seahawks 2025), big moves nickel->base/big nickel (Lions)
```
League-average defaults reproduce 2025: base ~28%, nickel ~60%, dime ~9-10% [check after tuning].

### 8.4 Alignment / adjustment fields (DC)
```
"strength":  { "pass": "receivers|te|field", "run": "te|back|field", "fieldBoundary": false },
"trips":     { "cover3": "sky|mable|lurk", "quarters": "solo|poach|stubbie", "cover1": "robber3|lurk" },
"bunch":     "box|inout|threeway|man_levels",
"motion":    { "man": "lock|switch", "zone": "bump|spin|ignore", "spinRate": 0.4, "snapTiming": 50 },
"jetDefender": "backsideSafety|nickel|backsideLB",
"disguise":  50   // already a dial; tie to rock-and-roll rotations
```

### 8.5 Game-plan model hooks
- Offence plan sliders: personnel mix shift (e.g. +heavy vs a small-ball D), motion rate, tempo, under-center
  share, "attack their base with 12-pass" vs "run vs nickel".
- Defence plan: response table overrides per opponent personnel (e.g. "big nickel vs their 12"), motion
  answer (lock vs switch), trips check.
- Scouting report: opponent's personnel %, run rate by personnel and by alignment, motion rate (fogged).
- Substitution AI: who is "on the field" is the package; tempo with no substitution freezes the opponent's
  package (4.3).

---

## 9. Rulebook gaps (priority order)

1. **Formations beyond 2x2 with four WRs.** The sim plays 10 personnel only (A, B, X, Y + RB) against a
   defence that is effectively dime (2 CB, 2 nickels, 1 LB, 2 S, 4 DL). Need: a formation table (spots per
   slot), at least 2x2, 3x1, tight/condensed, empty and an I/offset backfield, and numbering that recomputes
   #1/#2/#3 per formation (section 1 says S: one formation only).
2. **Tight ends and personnel groups 11/12/21/13.** A TE that blocks (inline/wing) and runs routes; a FB that
   leads (iso/wide zone with lead). Without this the run game cannot have run strength, and the management
   packages (twelve, short_yardage, goal_line) have no sim counterpart. Six-man protection with a TE is
   already listed as missing (section 20).
3. **Defensive personnel matching and packages.** Base 4-3 (3 LB), nickel 4-2-5, big nickel, dime, heavy, with
   the response table (8.3); defensive players placed by package, not by a fixed D0-D6 set. Section 12
   decision 19 already allows personnel as an input; it isn't used.
4. **Strength calls and alignment rules** (6.1-6.2): pass strength, run strength, overhang/apex vs detached
   slot, box count, trips checks (Solo/Poach/Sky/Mable), bunch/stack rules. Today the strength is a 50/50 "lean"
   roll (section 1), which is fine for 2x2 but wrong for 3x1.
5. **Under center and pistol.** QB spot (-1 yd UC, -4 pistol) with drop timing (3/5/7-step), play-action
   (listed missing), under-center run mesh (handoff timing differs from the gun zone mesh in section 17).
6. **Motion and shifts.** One man in motion: path types (across, jet, orbit, short, return), timing (set vs at
   the snap), and the defence's response by call (lock/switch in man; bump/spin in zone). Then the QB's motion
   read (3.3): +recognition when a defender travels (man tell), and the leverage effects. The sim's AI QB reads
   from fixed times (section 14); motion should shift the man/zone belief before the snap.
7. **Offensive call sheet by personnel/formation.** Section 13 call sheet picks run share and concept by down
   only. Needed: choose personnel (scheme mix) → formation → play, with run rate by personnel (1.4) and PA rate
   by alignment.
8. **Tempo and substitution.** No-huddle (already a 14 s clock in two-minute) should also freeze defensive
   personnel; the offence substituting lets the defence match. Low priority beyond two-minute.
9. **Six-OL / jumbo and goal-line sets.** Extra blocker in the run fits (section 17 gap fits assume 5 OL).
10. **Wildcat / direct snap.** Lowest priority (<0.5% of snaps).

---

## Sources
- PFF, "The rise of 11 personnel in the NFL" — https://www.pff.com/news/pro-the-rise-of-11-personnel-in-the-nfl — league personnel by year 2008-2017.
- NFL.com, "New trend alert for NFL offenses" — https://www.nfl.com/news/new-trend-alert-for-nfl-offenses-ranking-top-five-pass-catching-groups — 2023 11 = 62.1%, 12 = 19.3% (NGS); Packers 2-TE 32.9%.
- NFL.com, "Trend watch: heavy personnel / Super Bowl LX" — https://www.nfl.com/news/nfl-trend-watch-heavy-personnel-could-shape-super-bowl-lx-showdown-between-patriots-and-seahawks — 2025 sub-3-WR 41.7%, 5+ DB vs 11 = 95.6%, base 29.7% (2023 low 20.5%), Seahawks/Patriots splits.
- ESPN via ABC30, "Best NFL offenses in 11/12/13/21/22" — https://abc30.com/post/best-nfl-offenses-11-12-13-21-22-personnel-groupings/19268660/ — 2025 team counts and EPA by grouping; 1,845 three-TE plays.
- ESPN via 6abc, "NFL offenses going under center more often (2026)" — https://6abc.com/post/nfl-offenses-are-going-center-more-often-2026/19843021/ — UC rates 2013-2026, team UC wk 1 2026, PA by alignment, zone vs man shift.
- Sharp Football Analysis (search snippets; pages 403 to fetch) — https://www.sharpfootballanalysis.com/stats-nfl/nfl-offensive-personnel/ — 2025 11 personnel extremes; 2+TE by year; shotgun 2020-23; 3+ WR 62.6% (2024).
- Sharp, preseason personnel 2024 — https://www.sharpfootballanalysis.com/analysis/nfl-preseason-personnel-grouping/amp/ — early-down 11/12 shifts 2023 to 2024.
- The Fantasy Footballers, "Just the stats: usage trends week 1" — https://www.thefantasyfootballers.com/analysis/just-the-stats-usage-trends-for-week-1-fantasy-football/ — 2025 league 11/12/13 = 58.1/22.0/5.4%.
- SumerSports, "A look into offensive personnel diversity" — https://sumersports.com/the-zone/a-look-into-offensive-personnel-diversity/ — team diversity, EPA vs number of groupings.
- StatsBomb, "Personnel usage & diversity: NFL vs college" — https://blogarchive.statsbomb.com/articles/football/personnel-usage-diversity-nfl-vs-college-football/ — 2022 21+22+13 = 16.6%, 10/20/empty 4.2%; Ravens 22 base.
- PFF, "Pre-snap motion usage reaches new highs" (Feb 2026) — https://www.pff.com/news/nfl-pre-snap-motion-usage-reaches-new-highs-across-the-nfl — motion/shift rate 2014-2025, situations, completion%, team extremes.
- PFF, "Five schematic trends of 2025" — https://www.pff.com/news/nfl-is-evolving-five-schematic-trends-that-have-shaped-the-2025-season — base 23.5% to 29.6%, man coverage 22.6%, RPO 8.1%, Lions base 82.3% on 1st down.
- PFF, "Resurgence of the sixth offensive lineman" — https://www.pff.com/news/the-resurgence-of-the-sixth-offensive-lineman-how-nfl-offenses-are-getting-bigger-in-2025 — 6-OL rates and run/PA splits 2025.
- PFF, "Why don't we see more dime defense" — https://www.pff.com/news/nfl-more-dime-defense-small-ball-modern-offense — defensive response by personnel 2018-20, nickel vs dime EPA.
- The Ringer, Spagnuolo/Macdonald vs motion (Jan 2024) — https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion — motion at snap 4% (2017) to 22% (2023); defensive snap-timing answers.
- ESPN, "Pre-snap motion has given the Ravens an edge" (2019) — https://www.espn.com/nfl/story/_/id/28170117/pre-snap-motion-given-ravens-edge-why-more-teams-use-it — motion EPA edge vs man 0.12, zone 0.04 (via search snippet).
- Rams.com, motion purposes 2024 — https://therams.com/news/the-rams-pre-snap-motion-always-has-a-distinct-purpose-and-the-stats-support-its-increased-usage-in-2024 — Rams motion rates 2022-24, motion types and purposes.
- NFL.com, NGS new metrics 2025 — https://www.nfl.com/news/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season — 19 motion types (jet, orbit, fly, glide, exit).
- NFL.com, chip blocks — https://www.nfl.com/news/the-secret-weapon-nfl-offenses-are-using-to-buy-qbs-an-extra-half-second — chip rates 2023-25, time to pressure, multi-TE pass plays 25.5%.
- Defector, "Blitzing is more common because formations are tighter" — https://defector.com/blitzing-is-more-common-because-formations-are-becoming-tighter — formation width 28.1 to 21.7 yd, 5-man fronts 34%.
- Sports Info Solutions, "Chalk Talk: playoff offensive schemes" (2024 season) — https://www.sportsinfosolutions.com/2025/01/10/chalk-talk-nfl-playoff-team-offensive-schemes/ — team formation/motion/personnel ranks.
- The 33rd Team (via search) — https://the33rdteam.com/?p=73278 — pistol >5% (2023), team pistol rates.
- Sports Info Solutions empty study (via search) — empty dropbacks 11.9% (2016) to 14.3% (2020).
- arXiv 2502.16313 — https://arxiv.org/html/2502.16313v1 — man/zone classification from motion responses (Big Data Bowl 2025).
- Jon Svec, "Adjusting to motion in man coverage" — https://jonsvec.substack.com/p/adjusting-to-motion-in-man-coverage — lock vs switch, bomber motion.
- Football Film Room, "Defending trips bunch" — https://www.footballfilmroom.com/p/defending-trips-bunch — man at three levels vs play-the-releases.
- FootballNation / MatchQuarters (search snippets) — https://www.footballnationusa.com/post/what-is-stubbie-coverage-how-defenses-match-trips , https://www.matchquarters.com/p/coverage-101-poach-vs-solo-quarters-jets — Stubbie, Poach/Solo, Box/Bingo bunch rules, big nickel vs 12.
- MatchQuarters, Lions/Chargers defence pieces (search snippets) — https://www.matchquarters.com/p/chargers-run-defense-small-ball-jesse-minter — base 22.7% (2024) to 27% (2025), nickel ~61%.
- PFF fantasy pace piece (snippet; paywalled) — https://www.pff.com/news/fantasy-football-nfl-pace-volume-how-no-huddle-trends-shape-2026-value — no-huddle 9.0/12.1/9.9% (2023-25).
- Sharp, NFL pace 2020 — https://www.sharpfootballanalysis.com/analysis/nfl-pace-2021-kingsbury-kyler-prescott/amp/ — neutral pace teams under 30 s: 6/9/14 (2018/19/20).
- CBS Sports, "Seven drastic changes" — https://www.cbssports.com/nfl/news/seven-drastic-changes-fueling-hot-starts-across-nfl-saints-motion-chargers-rushing-seahawks-3-wr-sets — Commanders no-huddle volume 2024.
- The Spade (substack) — https://thespade.substack.com/p/is-the-wildcat-formation-back , https://thespade.substack.com/p/which-nfl-offenses-have-the-most — direct-snap trend; motion rate vs offensive quality.
