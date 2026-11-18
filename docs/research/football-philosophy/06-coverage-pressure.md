# 06 Coverage and pressure philosophy (modern pro, 2015+)

Researcher notes for the football philosophy series (brief: `BRIEF.md`). Written 2026-11-17.

**Read first, not repeated here:** the sim already plays ten coverage calls with per-defender rules
(`rulebook.md` sections 3-12). The mechanics research is in `E:\football\reports\` (the brief points
at `E:\Football Game\reports\`, but the three files live under `E:\football\reports\`):
`NFL defensive coverage review.md`, `NFL zone defender rules.md`, `NFL man coverage technique.md`.
This file is about **why** defences choose what they choose, how often, and how coordinators
differ, so that the scheme library and call sheet can carry it.

Confidence tags as in the reports: **[A]** multiple agreeing data sources, **[B]** one data source
or good film study, **[C]** our estimate / synthesis.

## Summary

The modern pro defence is built around one tension: **hide the coverage and the pressure until
the snap, then play sound football behind it.** Since about 2019 the league moved from
single-high (Cover 3 / Cover 1 from a closed shell) toward two-high shells that rotate: split-safety
coverage rose from 32.9% of dropbacks (2018) to 40.4% (2024) and 42.0% (2025) by Next Gen Stats;
pre-snap open-middle looks now run ~57.5% of snaps while only ~40% are played two-high, so about
30% of snaps are disguised (mostly two-high shown → single-high played; closed-to-open under 10%).
Pressure split into two philosophies: **volume** (Flores / Bowles / Spagnuolo-era Chiefs,
blitz 35-52%) and **curated** (Fangio tree, Macdonald, 49ers: blitz 18-22%, four-man pressure,
simulated pressure that rushes four from a five-man look). League blitz rate sits ~25-30% of
dropbacks (definitions vary); blitzes from two-high are rare (10% vs 40% from single-high), and
simulated pressure on early downs rose from 14% (2021) to 20% (2024). Man coverage fell from ~31%
(2020) to ~24%. Shadow coverage of a top receiver is rarer than fans think; brackets and safety
"steals" do most of the matchup work. For the sim, the big gaps are: the AI QB never reads the
shell (so disguise is currently pure cost), no closed-to-open rotation, no two-high pressures, no
simulated pressure (a lineman dropping), no banjo/switch, and no rotation timing dial.

---

## 1. Single-high vs two-high as philosophies

### 1.1 Identity and beliefs
| | Single-high (MOFC: middle of field closed) | Two-high (MOFO: middle of field open) |
|---|---|---|
| Core belief | Put 8 in the box, stop the run with numbers, make the offence earn it underneath; one post safety protects the deep middle | Take away explosives first; force long drives; fit the run with 6-7 in the box plus late safeties |
| Calls | Cover 3 (Sky / Buzz / Cloud / Match), Cover 1 (Robber / Lurk / Hole / Double), fire zones, Cover 0 | Cover 2, Tampa 2, Quarters (Match 4), Palms / 2-Read, Cover 6 / 8 (split-field), 2-Man, Cover 2 trap / sink |
| Who it suits | Rangy single free safety, press corners, strong-safety "box" player, run-stopping LBs | Two interchangeable safeties who can fit the run and cover, corners who can play off/zone, LBs who can cover hooks |
| Run fit | Rotated safety makes the 8th man; force from the rotated safety or cloud corner | Light box (6-7). Safeties fit late from 10-13 yd; quarters safeties read #2 for run/pass |
| Gives up | Seams (four verticals vs Cover 3), flood / sail, deep crossers vs Cover 1 | Runs vs a light box, short completions, "two-high beaters" (dig, Y-cross, RB/TE underneath) |
| Origin, one line | Seattle's Carroll / Quinn Cover 3 (2012-17) was the dominant model | Fangio / Staley "two-high revolution" spread from 2019-21 (Rams, Broncos, Bears, then the tree) |

### 1.2 The shift, with numbers
| Season | Split-safety played (NGS, % dropbacks) | Notes | Source |
|---|---|---|---|
| 2018 | 32.9 | | NFL.com / NGS [A] |
| 2019 | 34.1 | Chiefs 43.1% | NFL.com / NGS [A] |
| 2021 | 37.8 | 17 teams showed two-high pre-snap on 50%+ of snaps, but **none** played two-high on 50%+ of pass plays (SIS) | NGS [A]; Sharp [B] |
| 2023 | ~39 (est.) | Chiefs 58.2%, the highest team season tracked | NGS [A] |
| 2024 | 40.4 | first season the rate did not rise (Sharp/TruMedia MOFO 43.4%) | NGS [A]; Sharp [B] |
| 2025 | 42.0 | every defence above 30%; Cover 4 17.2%, Cover 2 13.9%, Cover 6 9.2%; Seahawks 54.8% (wk 14 - SB LX) | NGS [A] |

- **Definitions disagree** (see the coverage review's warning): TruMedia's "two-high played" for
  2024 is ~34.6% on its taxonomy, ESPN/TruMedia ~20-23% on a narrower one, NGS 40.4%. Use NGS
  (split-safety post-snap, dropbacks) for the sim: ~40%.
- **Shown vs played:** NGS reports two-high *looks* on 44% of pass attempts (2019) → 63% (2024);
  MatchQuarters gives a 2025 pre-snap open-post rate of **57.5%** with static two-high 36.5%,
  static single-high 33%, disguised ~30% [B].
- **Safety depth is shrinking:** league average 12.0 yd pre-snap in 2025, the closest in the NGS
  era; Falcons 10.3, Steelers 13.4 [A, NGS]. Two-high defences now fit the run from closer.
- **Two-high got more effective, not just more common:** 2025 total EPA allowed in two-high was
  -286.6 versus +220.8 across 2018-24 combined; first-down conversion vs split-safety 29.0%
  (tied lowest since 2018) [A, NGS]. Treat as one season of signal.
- **Two-high and pressure:** blitz rate in two-high since 2018 is 10.0% versus 39.7% from all
  other shells [A, NGS]. Exceptions are a philosophy: Chiefs (split-safety blitz pressure 46.5%
  vs league 41.3%), Vikings (split-safety blitz rate 33.1% 2024, 37.4% 2025; 32 split-safety
  sacks in 2025) [A, NGS]. Quarters behind the blitz: Vikings 41% (most), Chiefs ~30% (2024) [B].
- **Offensive response:** aDOT vs two-high fell 7.8 → 6.6 yd (TruMedia, coverage review), offences
  went heavier (12 personnel 23 → 29%), more run and more under-centre play-action. The light-box
  rate rose from 52.5% (2017) to ~61% (2024).

### 1.3 Sim implication
The sim's base call mix (`rulebook` 12) plays two-high on C2 .08 + Tampa .04 + C4 .15 + Palms .08
+ 2-Man .03 = **.38** before situations, close to the NGS ~40%. With 30% of the single-high .58
disguised, the sim **shows** two-high on about .38 + .17 = **.55** of snaps, close to the 57.5%
real figure. The mix is right; what's missing is the other direction of disguise and any reason
for the QB to care (section 2.5).

---

## 2. Disguise and post-snap rotation

### 2.1 Identity
Disguise exists because QBs and OCs make pre-snap decisions (protection, hot side, which half of
the field to read, run/pass checks) from the shell. If the shell lies, the pre-snap read is wrong
and the QB has to re-read post-snap, which costs time (pressure) and accuracy. The cost: defenders
start out of position, so rotations leave a short window (seam, flat, curl) on the rotation side.
Fangio's line of thinking: show one picture (two-high) on ~90% of snaps so the shell carries no
information; then the "tell" is in the rotation itself, which happens at the snap.

### 2.2 Rates
| Measure | Value | Source |
|---|---|---|
| League disguise rate (shown ≠ played middle of field) | ~25% (2023) → ~30% (2024, 2025); 30.2% regular season (PFF, 2026 piece) | MatchQuarters [B], PFF [B] |
| Closed-to-open disguises (show 1-high, play 2-high) | under 10% of calls league-wide | MatchQuarters [B] |
| Open-to-closed (show 2-high, play 1-high) | the rest, ~20-25% of snaps [C, by difference] | |
| Eagles 2025 (Fangio) | 87% open-post shown (league high); 41% of closed-post snaps disguised; 488 disguised snaps, 98% open-to-closed, only 8 closed-to-open | MatchQuarters [B] |
| Panthers 2025 (Evero) | 41.5% disguise (2nd); ~70% open shell; rotations to closed ≈ static shells (375 vs 397) | MatchQuarters [B] |
| Rams 2025 (Shula) | 40% disguise (3rd); closed-to-open 13% (5th); open-to-closed 27%; 83% of closed-to-open were Cover 2 "traps" | MatchQuarters [B] |
| Ravens 2023 (Macdonald) | 41.3% disguise (Field Vision); single-high → two-high shifts 27.5% of plays | Baltimore Banner [B] |
| Least disguise (static closed teams 2025) | Browns 61.2% static closed / 18% disguise; Broncos 48.6/19; Jets 46.4/22; Bucs 45.8/27; Texans 43/20 | MatchQuarters [B] |
| Chiefs (Spagnuolo) | showed two-high and *held* it post-snap at a league-high 41.9% (season unclear): little coverage disguise, the disguise is in the pressure | the33rdteam via search [B] |
| Preseason vs regular season coverage tendency difference | league average 19.8%; Bears 37.3%, Dolphins 6.5% | PFF 2026 [B] |

**Pattern:** elite defences sit either at ~40% disguise (Eagles, Panthers, Rams, Ravens) or very
low disguise with elite personnel (Browns/Broncos/Jets: static Cover 3/1 with a dominant rush and
press corners). Both work; middle is common.

### 2.3 Rotation family (who moves at the snap)
Mechanics are in the zone report ("Rotation and disguise are alignment records"). Philosophy and
use:

| Rotation | From → to | Who moves | Why a DC calls it | Weakness created |
|---|---|---|---|---|
| **Sky** (Rip/Liz) | 2-high → Cover 3 | one safety down to curl-flat / force (10-12 yd), other to post (18-20) | 8-man box vs run from a pass shell | Seam and flat on the rotation side for ~1 s |
| **Buzz** | 2-high → Cover 3 | safety down to the hook; LB/nickel bumps to curl-flat | keeps an athletic LB outside, safety in the A-gap fit vs play-action (Seattle) | Curl window behind a buzzing safety |
| **Cloud** | 2-high or 1-high → Cover 3 cloud | corner squats to the flat, safety to that deep third | trap the flat / stop quick game to the boundary | Corner-safety seam ("cloud" hole at 15-18) |
| **Robber / Rat / Lurk** | 2-high → Cover 1 | a safety drops to the hole at 8-10 yd (robber) or a LB/DL to 5-7 (rat/lurk) | kill crossers and digs vs man beaters | Post-corner / deep over the middle if the post safety bites |
| **Weak rotation** (Fangio Cover 3 / "Cover 9") | 2-high → match 3 | safety *away* from passing strength rotates down | strong-side looks two-high, so QB reads quarters | Trips-side #3 vertical vs a late hook |
| **Closed-to-open** ("trap", "roll to 2") | 1-high → Cover 2 / Quarters | post safety bails to a half, box safety bails to the other half; corners squat | bait a Cover 3 throw (hitch, seam-out) into a squatting corner | Run fit is thinner once the 8th man leaves; slow rotation leaves a deep middle |
| **Safety steal / "poach"** | 2-high | backside safety rides the #3 or dig instead of his half | rob the dig in Cover 6/8 or quarters | Backside post / X isolated |
| **"1 Double" late** | 2-high → Cover 1 bracket | safety over the top of a named receiver, the other to the post | hide a bracket until the snap | Middle of field for the other safety |

- **Timing:** rotation on the snap is the rule; early rotation (on the QB's cadence) tips it.
  A rotating safety from 13 yd needs ~1.0-1.5 s to reach a 10-12 yd curl-flat spot [C,
  zone report]. Late rotation is the counterplay: hot throws to the rotation side.
- **Disguise for pressure:** the same idea applies to rushers: "mug" both A-gaps with LBs, then
  drop one or both (Flores, Macdonald); show six, rush four or five.

### 2.4 Strengths, weaknesses, counters
- Beats: QBs and OCs that set protection and pick a side pre-snap; young QBs; static
  hot-throw rules. Rotations to Cover 3 stop the run better than the shell implied.
- Beaten by: tempo (no time to align/disguise; PFF found preseason disguise rate rose with
  slower tempo); motion (forces the defence to declare by bumping or rotating early); quick
  game to the rotation side; QBs who read post-snap (middle-of-field read after the snap).
- Ratings it needs: safety **play recognition / awareness**, **speed** (range to rotate), and
  **zone coverage**; "interchangeable" safeties (both can fit and both can play deep).

### 2.5 What the sim lacks
- The AI QB's opening side is chosen at random (`rulebook` 14: "about a quarter of the time he
  liked that side before the snap") and **no pre-snap read uses the shell**, so disguise only
  costs the defence (worse starting spots) and never fools the QB. Needed: a QB pre-snap read
  of shown MOF (open/closed) that picks the concept side / first read, then a post-snap re-read
  after his `recognition lag`. A disguised snap = his first read was chosen for the wrong
  coverage, plus a delay.
- Only open-to-closed exists (single-high calls shown as two-high). No closed-to-open, no Cloud,
  no Sky vs Buzz choice (current Cover 3 is effectively Buzz with D6), no robber rotation from a
  two-high shell for Cover 1 beyond the shell spots, no early/late rotation timing.

---

## 3. Match quarters and pattern-matching philosophy

### 3.1 Identity
Pattern matching = zone landmarks with man rules after the release reads (#1/#2/#3 counted
outside-in). It's the default language of almost every modern NFL defence: even "Cover 3" is
usually Match 3 (Rip/Liz, Saban-tree) and quarters is almost always Match 4. The belief: zone
eyes on the QB plus man-tight coverage on the routes that matter; no voids for flood and smash;
two deep players who can fit the run off #2's release.

### 3.2 Philosophies within it
| School | Base | Key rule | Teams/DCs (examples) |
|---|---|---|---|
| **Saban Rip/Liz Match 3** | 1-high match, rotation by strength | seam-curl-flat players carry #2 vertical; Skinny / Mable trips checks | Patriots tree, Flores (roots), many college-to-pro DBs coaches |
| **Fangio match quarters + Cover 6/8 + weak-rotated 3** | 2-high shell ~90% | quarters safety reads #2; split-field by formation (Cover 6 to trips etc.) | Fangio, Staley, Evero, Donatell, Joseph, Ryans (partly), Weaver |
| **Spot-drop / Seattle Cover 3 (legacy)** | 1-high, landmark drops, robbers from the box | press-bail corners, "step-kick", strong force | Carroll-Quinn (to ~2020), Raheem Morris Falcons early, Bradley (Jags/Chargers) |
| **Pattern-match man-hybrid (Macdonald / Ravens)** | many shells, many fronts | tags like "Tag Sim", matching in quarters with 5 under | Macdonald, Orr, Martindale (partly) |

### 3.3 Usage
- Quarters (Cover 4) rose from ~10% (2019) to ~15% (2024) and 17.2% in 2025 (NGS); Falcons 28.5%
  Cover 4 in 2025 (2nd). Cover 3 fell to ~28-35% (FTN 2025 says 28%, MatchQuarters 35% primary).
- Cover 3 Match is not broken out publicly; estimate half of all Cover 3 is match-based [C].

### 3.4 Data meaning
The sim has Cover 3 Match, Quarters and Palms already. Missing in this family: **Cover 6/8**
(split-field: quarters to one side, Cover 2 to the other, chosen by formation strength or
boundary). Since the schemes file already lists "Cover 6" for `nickel_base`, it needs a call.

---

## 4. Man-heavy defences

### 4.1 Identity
Man teams believe their corners win one-on-one and that tight coverage plus a 4-man rush beats
timing. They take away rhythm throws and RAC, and free a defender to rob or rush. They give up
rubs, crossers, scrambles (backs turned) and explosives when a corner loses.

### 4.2 Numbers
- League man rate 30.8% (2020) → 27.9 → 24.3 → 24.0 (2023); ~26% 2024, ~22.6% 2025 [A/B; man
  report table].
- Cover 1 21-22% of dropbacks (2022-24), 17.6% regular season per PFF's 2026 piece [A/B];
  Cover 1 is the most-used third-down coverage every PFF-charted season.
- High man teams: Browns 45.7% (Schwartz-era, season unclear), Lions 33.7%, Broncos 32.8% [B].
  Chiefs pressed both corners on 52% of snaps in 2024 (no other team above 26%) [B].
- Commanders Cover 1: 44.4% preseason vs 20.5% regular season (2025): teams hide man in preseason
  [B, PFF].

### 4.3 Personnel / ratings
Press corners: **man coverage, press, speed, height/length, recovery (acceleration)**; a nickel
who can carry slot verticals; a rangy single-high FS (**speed, range = zone coverage +
play recognition**); LBs/safeties with man coverage vs backs and tight ends. Man defences fall
apart when the third corner or the box safety can't cover a TE.

### 4.4 Sim mapping
`man_lean` dial already scales C1 / 2-Man / C0. The management `coverage` styles carry a
`manRate` (0.18-0.60); the `man_press` style at 0.60 is far above any real team (max ~46%).
Suggest capping style manRate at ~0.45 and making "man press" also raise the press rate
(Chiefs-like 52% press, sim default 40% corners).

---

## 5. Pressure philosophies

### 5.1 Vocabulary
| Term | Rushers | Coverage | What it is |
|---|---|---|---|
| Four-man rush | 4 DL | 7 cover | base; stunts/games add pressure without extra rushers |
| **Simulated pressure** (sim, creeper) | 4 | 7 (usually 3 deep / 4 under or 2 deep) | a second- or third-level player rushes, a lineman drops (often to the hook / rat / flat); shows a blitz, rushes four |
| **Fire zone** (zone blitz) | 5 | 3 deep / 3 under | the sim's FireZone |
| **Two-high pressure** ("Cover 2 / quarters behind the blitz", "Trap 2") | 5 | 2 deep / 4 under (zone or man-under) | Chiefs, Vikings; NGS shows 10% of two-high snaps are blitzes |
| **Man pressure** (Cover 1 blitz) | 5-6 | man + free safety | the sim's Cover 1 robber blitz tag (5) |
| **Cover 0** | 6-7 | pure man, no deep | the sim's Cover0 |
| **Double A-gap mug** | shows 6 | any | two LBs in the A gaps; rush 3-6. A protection-setting threat |

### 5.2 League numbers
| Measure | Value | Source |
|---|---|---|
| Blitz (5+) rate, all snaps | ~25-26% flat 2021-25; 25.3% in 2021 the lowest since 2013 | Sharp / TruMedia [B] |
| Blitz rate, pass plays | 27.2% all downs / 31.9% pass plays (MatchQuarters); PFF "steady around 33%" on pass plays | [B] |
| Third-down blitz rate | league median ~29-30% | NGS 2023 [B] |
| Early-down run-blitz rate | ~25% (2023) → 18% (2024) → ~22% (2025); sweet spot 18-24%, returns drop above 25% (EPA/run -.201 below 25% vs -.091 above) | MatchQuarters [B] |
| Simulated pressure, 1st/2nd down mean | 14.0% (2021), 14.8% (2022), 15.2% (2023), 20.3% (2024), 18.6% (2025); team max ~35-45% (Titans 2021, Falcons 2022/24, Rams 2023, Eagles 2025) | MatchQuarters [B] |
| Simulated pressure, all downs | league 19.5% (2024), Vikings 28.9%; Ravens 2023 27.4-32.1% | Zone Coverage via MatchQuarters; Banner; PFF [B] |
| Cover 0 | ~4% (4.0% 2023; 4.5% later); team highs: Lions 17.7% in one 2024 game; Eagles' opponents faced it 11% in 2023 | [A] |
| Pressure rate, all dropbacks | ~30-36% (31% in 2024 by FTN; 30.1% Yardbarker) | [B] |
| Pressure on blitz vs four-man | league baseline ~40-45% vs ~27-30% **[C]**; split-safety blitz pressure league 41.3% (2019-25, NGS) [A] | |
| Pass-rusher average pressure rate | 10.3% of pass-rush snaps per rusher | NGS [A] |
| Offence vs blitz | 2024: negative EPA/dropback vs blitzes for the first time in a decade (TruMedia); sack rate a 10-year high | 33rd Team [B] |

### 5.3 Notable teams
| Team, season | Blitz | Other | Source |
|---|---|---|---|
| Vikings (Flores) 2023 | ~51-52% (league high) | 5+ rush pressure 39% (wk 1-8, rank 25): volume without much pressure | SIS [B] |
| Vikings 2024 | 38.6-40% (1st); sims 28.9% | pressure 35.7% (10th), 49 sacks; four-man pressure 42% on 2nd down early | Sharp, SIS [B] |
| Vikings 2025 | highest in NFL | pressure 44.5% (1st); 77% zone behind pressures | Sharp, MatchQuarters [B] |
| Buccaneers (Bowles) 2023 | 45% (pass 50%); 6+ rushers 12.4% (3rd) | never below 3rd in blitz rate under Bowles; 55% / 70% vs Eagles | MatchQuarters, NGS [B/A] |
| Chiefs (Spagnuolo) 2023 | ~31% reg. season; 52.4% in SB LVIII | pressure 36.7%; 73 unblocked pressures (11.3%, 1st) | NGS [A] |
| 49ers 2023 | 21.7% (30th) | 55.1% pressure when blitzing (2nd); 64.8% on 3rd-down blitzes; playoffs rushed 4 on 89.6% | NGS [A] |
| Eagles (Fangio) 2024-25 | ~18-19% (bottom 2-6) | pass D elite; 2025 lowest comp% vs two-high (56.9%) | PhillyVoice, NGS [B] |
| Seahawks (Macdonald) 2024 | 20.1% (7th lowest) | "four-man with sauce" sims | Sharp [B] |
| Cardinals (Gannon) 2023 | 16.5% on 3rd down | zone-over-everything | coverage review [B] |
| Browns 2024 | – | 41.3% pressure (1st), 40% without blitzing (1st) | FTN [B] |
| Steelers 2025 | 37.1% (3rd) reg. season | 19.8% in preseason (28th) | PFF [B] |

2024 PFF pressure-rate leaders: **standard rush** Broncos 39.3, Browns 38.2, Seahawks 36.6;
**blitz** Packers 48.3, Jets 48.2, Chiefs 45.2; **stunts** Rams 51.4, Browns/Vikings/Bears 48.6 [B].

### 5.4 Philosophies
- **Volume pressure** (Flores 2023, Bowles, Martindale, Spagnuolo in big games): blitz 35-55%,
  lots of Cover 0 and fire zones; the belief is that the QB must decide fast and the defence
  wins the "System 1" race. It needs coverable DBs who blitz (slot "cat" blitzes), LBs who
  rush, and corners who can survive in man without help. Outcome is boom/bust: Flores' 2023
  52% blitz rate produced only 39% pressure on 5+ rushes (25th). Beaten by quick game, hot
  routes, screens, and QBs who process (Flores 2024 lost when offences got the ball out fast).
- **Curated / simulated pressure** (Macdonald, Flores 2024-25, Evero, Rams/Shula, Fangio-tree
  early downs): rush four, but from a five-or-six-man look; a DL drops into the throwing lane
  (rat / hook). Keeps 7 in coverage, creates free rushers by confusing the protection's
  "count". Sims correlate with static two-high shells (MatchQuarters). The mechanism is
  protection math: the line slides to the threat it sees, the back picks up the wrong man.
- **Four-man pressure** (49ers, Browns, Eagles, Broncos): win with the front, play zone, blitz
  in spots (and get home when they do: 49ers 55.1% on blitzes). Needs high **pass-rush win**
  DL; the scheme spends cap on edges.
- **Zone blitz / fire zone** (LeBeau roots; today Bowles, Spagnuolo, Flores): 5 rush, 3 deep /
  3 under, DL drops; soft in the flat, seam and 15-20 yd middle (X&O Labs). Called on 3rd and
  medium and vs run on early downs.
- **Cover 0 / all-out**: 6-7 rush, pure man, no deep help. Called on 3rd and short, goal line,
  vs young QBs, and as a "sudden change" call. Boom/bust: the sim's own run has 14% sacks / 7.4
  YPA; Bucs had 73% success vs the Eagles with C0 and 6-man pressures (2023) while Bills
  offence had +0.388 EPA vs Cover 0 that season [B].
- **Pressure without blitzing**: stunts/games (T-E, E-T twists, "tex"), mugged A-gaps that
  drop, overloads with a dropping DE, and pure four-man wins. Stunt pressure rates (~45-51% for
  leaders) are higher than blitz pressure rates (2024 PFF). Also: green dog / "hug" rush, a
  man defender rushes when his back stays in (sim already does this).

### 5.5 Effectiveness, situational, with numbers where known
- Blitz effect on EPA is unstable year to year; 2024 was the first negative-EPA year for
  offences vs blitzes in a decade. Coverage-level EPA is small and noisy (coverage review);
  don't tune the call sheet toward EPA by call.
- Example team splits: Cowboys 2023 four-man 30.5% pressure / -0.02 EPA vs five-man 39.5% /
  -0.12 EPA [B]; Chiefs (season unclear) 4-or-fewer +0.21 vs 5+ -0.39 EPA/dropback [B].
- Blitzing young QBs: game-plan data already adds `blitzVsYoungQb` 0.06; the 2023 Hurts vs blitz
  numbers (4.4 Y/A, 42.4% comp) show QB-specific blitz plans exist for vets too.
- Teams that rarely blitz still spike it vs a specific opponent (Bucs 55% vs Eagles; 49ers and
  Jets dropped below 10% vs the Eagles, whose QB was good vs pressure): game plans swing blitz
  rate ±20 points by opponent.

---

## 6. Banjo, switch and combination calls

### 6.1 Identity
Man coverage's answer to stacks, bunches and crossers: instead of chasing a man through traffic,
two (or three) defenders trade receivers by release. Banjo = one defender presses / plays the
first outside, the other plays off / takes the first inside; they swap on crossing releases.
"In/Out" is the equal-depth version. "Switch" calls (in 2-Man or Cover 1 on mesh) let a
defender take the crosser coming to him and the original man defender take his. Bunch: press
the "point" from an inside shade and banjo the other two (coaching sources). Some NFL teams
(Patriots cited) prefer straight man with staggered depths to avoid communication busts.

### 6.2 Data
No public rate of banjo calls exists. The research gives the rule (man report "Combination
rules"): trigger = two eligibles on one side within ~2 yd laterally or stacked; freeze at the
first declared break or ~1 s. Rub collision cost 10-20 ticks if no switch [C]. Free defenders
also "cut" crossers (Bucs 2020 NFCCG; Washington's hole player) and the man defender peels to the
hole. **Banjo is weaker vs true stacks** (rear receiver hides).

### 6.3 Strengths, weaknesses
- Beats rubs, mesh, stack releases, bunch flats; protects slower man defenders.
- Loses to: "switch" releases that cross late (after the freeze), whip/option routes that
  re-break after the freeze, and busts (both take the same man). A third receiver releasing late
  from the bunch.
- Ratings: **play recognition** (read the release), **communication / awareness** (bust chance),
  zone-like **anticipation**.

---

## 7. Matchup and shadow coverage

- **Shadow** = a corner travels with one receiver across sides / into the slot. PFF repeatedly
  notes it is rarer than fans think; most defences play sides (left/right corner) and use the
  nickel for the slot. Public shadow rates are paywalled; PlayerProfiler's "shadow rate" is the
  share of cover snaps assigned to a receiver rather than a side (J.C. Jackson 59.6, 2021) [B].
- Teams that shadow: Broncos with Patrick Surtain (DPOY 2024, "asked to shadow more than
  others", 0.77 yd per cover snap over three years), Ramsey in Jacksonville / LA and returning
  to it in 2024; Chiefs do **not** shadow with McDuffie; Jets with Gardner only occasionally [B].
- Shadow works only in man-heavy plans (in zone you can't travel). Its price: the rest of the
  coverage must flip by formation each week and the shadow corner ends up in the slot vs motion.
- The more common tools: **bracket** (sim has it), **"1 Double"** rotated late from two-high,
  **Cover 6/8 to the star's side** (quarters gives a zone double on #1), **safety steal**
  toward the star, and **cloud** to his side (corner jams, safety over).
- Matchup game plans: the management `gamePlan.manVsElite` lowers man rate vs an 85+ receiver
  by 0.10. Real defences often do the opposite (shadow or bracket in man). Better: "elite
  receiver" raises bracket/double/cover-6-to-him weight and, for a team with an elite corner,
  a shadow assignment.

---

## 8. How defensive coordinators differ

Generic archetypes (real names only as examples). Dials match the sim's `Team::dc`
(aggression, man_lean, disguise, bracket) plus suggested new ones.

| Archetype (examples) | Base shell | Blitz rate | Sim pressure | Disguise | Man | Signature calls | Game-plan style |
|---|---|---|---|---|---|---|---|
| **Two-high architect** (Fangio, Evero, Weaver/Fangio-tree) | 2-high shown ~85-90% | 15-20% | medium, early downs | 35-41% (open-to-closed) | low (~15-18% C1) | match quarters, Cover 6/8, weak-rotation 3, Cover 1 from 2-high | stop explosives; few weekly changes |
| **Pressure-disguise hybrid** (Macdonald, Orr, Flores 2024-25) | multiple, "mug" fronts | 20-40% | high (27-32%) | ~40% | medium | sims, tags, double A-gap mugs, Cover 0 in spots | heavy weekly tailoring |
| **Volume blitzer** (Bowles, Martindale, Flores 2023) | 1-high | 40-52% | medium | medium | high | fire zones, Cover 0, 6-man | tries to dictate; hunts young QBs |
| **Two-high pressure** (Spagnuolo) | 2-high held (41.9% static, 1st) | 25-35% reg. season, 50%+ in big games | low | low in coverage, high in rush | medium-high, press 52% | quarters/2-man behind 5-man pressure, Cover 0, trap 2 | big swings by opponent |
| **Four-man front** (49ers-style, Browns/Schwartz, Eagles 2025) | 1-high (Browns) or 2-high (49ers) | 16-22% | low | low (Browns 18%) | Browns high / 49ers low | Cover 3 / Cover 1 / Cover 4 with stunts | let the rush win |
| **Seattle Cover 3** (Carroll-Quinn legacy, Bradley) | 1-high | ~20-25% | low | low | low-medium | Cover 3 Sky/Buzz, Cover 1 | stable, physical |

Differences that matter for data:
- **Aggression** (blitz volume) and **disguise** are independent: Spagnuolo high aggression /
  low coverage disguise; Fangio low aggression / high disguise; Macdonald high/high in "looks"
  but low actual blitz.
- **Pressure style** is a separate axis from blitz rate: sims vs real blitzes vs stunts.
- **Base shell** (shown two-high rate) is separate from **played** two-high.
- **Game-plan variance:** how far the DC moves off his base vs a specific opponent (Bowles +10-25
  blitz points vs Eagles; 49ers/Jets dropping under 10%). Preseason-to-regular difference
  averages ~20% coverage shift (PFF): DCs hide things.
- **Situational extremes:** 3rd-down blitz (49ers 29%, Gannon 16.5%), red-zone man, two-minute
  prevent.

---

## 9. Data suggestions (scheme library entry, coverage and pressure)

### 9.1 Proposed entry shape (per defensive scheme or per DC "coverage style")
```jsonc
{
  "id": "two_high_match",                 // generic name in game
  "label": "Two-high match",
  "shell": {
    "shownTwoHigh": 0.85,                 // pre-snap open-post rate (league 0.575)
    "safetyDepth": 12.5                    // yd, pre-snap (league 12.0, range 10.3-13.4)
  },
  "disguise": {
    "openToClosed": 0.40,                 // share of single-high calls shown two-high (league ~0.43)
    "closedToOpen": 0.03,                 // share of two-high calls shown single-high (league ~0.12; Rams ~0.3)
    "rotationTiming": "snap",             // "cadence" (early, tips it) | "snap" | "late" (post-snap, slower to landmark)
    "rotationPref": { "sky": 0.3, "buzz": 0.3, "weak": 0.4, "cloud": 0.0 } // who rotates when a 1-high call comes from a 2-high shell
  },
  "callWeights": {                        // base mix (sum 1); situations multiply (as rulebook 12)
    "cover1": 0.15, "cover2": 0.08, "cover3": 0.12, "cover3Match": 0.15, "tampa2": 0.0,
    "quarters": 0.20, "palms": 0.06, "cover6": 0.12, "twoMan": 0.04, "cover0": 0.02,
    "fireZone": 0.04, "twoHighPressure": 0.02
  },
  "situationMods": {                      // multipliers on top of the shared league table
    "third_medium": { "fireZone": 1.3, "simPressure": 1.5 },
    "red_zone":     { "cover1": 1.4, "cover0": 1.2 }
  },
  "pressure": {
    "blitzRate": 0.18,                    // 5+ rushers, all snaps (league ~0.26)
    "thirdDownBlitz": 0.24,               // league ~0.29
    "simPressureRate": 0.20,              // 4 rushers from a pressure look (league ~0.195)
    "stuntRate": 0.25,                    // DL games on pass downs [C]
    "cover0Rate": 0.02,                   // league ~0.04
    "earlyDownRunBlitz": 0.18,            // league 0.18-0.25
    "mugAGaps": 0.10                      // double A-gap look shown [C]
  },
  "man": { "manRate": 0.20, "pressRate": 0.35, "banjoVsCondensed": 0.7, "shadowTopCorner": false },
  "matchup": { "bracketDial": 50, "stealToStar": 0.2 },
  "gamePlanVariance": 0.10                // max swing (absolute) in blitz/man/disguise vs one opponent
}
```

### 9.2 Suggested archetype values [C, anchored on section 8 numbers]
| Archetype | shownTwoHigh | openToClosed | closedToOpen | blitz | sim | C0 | man | press |
|---|---|---|---|---|---|---|---|---|
| League average | 0.575 | 0.43 | 0.12 | 0.26 | 0.195 | 0.04 | 0.24 | 0.40 |
| Two-high architect | 0.85-0.90 | 0.40 | 0.02 | 0.18 | 0.20 | 0.02 | 0.18 | 0.30 |
| Pressure-disguise hybrid | 0.65 | 0.45 | 0.15 | 0.28 | 0.30 | 0.05 | 0.25 | 0.40 |
| Volume blitzer | 0.50 | 0.35 | 0.10 | 0.45 | 0.15 | 0.10 | 0.35 | 0.45 |
| Two-high pressure | 0.70 | 0.20 | 0.05 | 0.32 | 0.10 | 0.06 | 0.32 | 0.52 |
| Four-man front, static | 0.40 | 0.18 | 0.05 | 0.20 | 0.10 | 0.02 | 0.35 | 0.45 |
| Seattle Cover 3 | 0.35 | 0.25 | 0.05 | 0.22 | 0.08 | 0.03 | 0.22 | 0.45 |

### 9.3 Mapping to what exists
- `Team::dc` dials (aggression, man_lean, disguise, bracket) are the right core. Add:
  `pressure_style` (sim vs blitz share of pressure looks), `two_high_lean` (base shell),
  `closed_to_open` (or split `disguise` into two), `rotation_timing`, `banjo`, `game_plan_variance`.
- `schemes.json` `defence[].tendencies` holds only `blitzRate`; `coverage[]` only `manRate`.
  Add the fields above to the coverage style (it already is "the DC's preference"). Cap
  `man_press.manRate` at ~0.45 (real max ~46%).
- Coordinator ratings that should drive these: **game preparation** (how well the plan targets
  the opponent; `gamePlan` already uses it), **innovator** trait → disguise and sim-pressure
  ceiling (opponents need longer to read him), **aggressive** trait → blitz and C0.
- Player roles the schemes need (for `positions.json` `roles`): "rotating safety" (speed + zone +
  recognition, both depths), "robber", "slot blitzer / cat", "dropping edge" (zone coverage on an
  edge rusher: the sim-pressure enabler), "shadow corner", "press man corner", "big nickel".

### 9.4 Call sheet tuning targets (league)
| Metric | Target | Conf. |
|---|---|---|
| Played two-high, dropbacks | ~40% (NGS 2024 40.4, 2025 42.0) | A |
| Shown two-high pre-snap | ~57% | B |
| Disguised (shown ≠ played MOF) | ~30%; closed-to-open < 10% of snaps | B |
| Blitz from two-high / from single-high | ~10% / ~40% | A |
| Blitz (5+) all snaps | ~26%; 3rd down ~29-30% | B |
| Simulated pressure | ~15-20% early downs; ~20% overall | B |
| Cover 0 | ~4% | A |
| Pressure on 5+ vs 4 rushers | ~41-45% vs ~28-30% | A/C |
| Man coverage | ~24% | A |

---

## 10. First-version rules the sim could add

### 10.1 Disguise and rotation (extends `rulebook` 3 "Disguise")
1. **Two directions.** Keep the 30% default for open-to-closed but rename it
   `disguise_open_to_closed` and set the league default to **0.43 of single-high calls**
   (so ~25% of snaps); add `disguise_closed_to_open` = **0.12 of two-high calls** (≈5% of
   snaps). Both scaled by the disguise dial (0.3 + 1.4 x r, as aggression).
   - Closed-to-open alignment: one safety at (13, 0 shaded 2 to the lean), the other at (8, ±5)
     as a box safety; corners at their Cover 3 spots. At the snap the post safety bails to a
     half and the box safety to the other half (Cover 2 / Quarters landmarks), or the corners
     squat (Cover 2 "trap").
2. **Rotation type** for a single-high call shown two-high, picked by the scheme's
   `rotationPref`:
   - *Sky:* lean-side safety to curl-flat (landmark (12, ±16)), the other to the post.
     Cover 3's D2/D3 then become hook players.
   - *Buzz:* (the sim's current behaviour) safety to the hook, LB/nickel to curl-flat.
   - *Weak:* rotate the safety away from the passing strength.
   - *Cloud:* corner squats to hard flat on the cloud side; the safety to that deep third.
3. **Timing.** The rotator starts moving at `rotation_timing`: cadence = 0.4 s before the snap
   (the shell becomes readable, see 10.2), snap = tick 0, late = tick 0 with 6-10 extra ticks
   of hold to protect the look. He moves at full speed to his new landmark; his zone rules
   (sections 4-6) apply from his actual spot, so the cost is real distance (~1.0-1.5 s from
   13 yd to a 10-12 yd flat spot).
4. **The QB reads the shell (the missing half).** Pre-snap, the AI QB classifies the shell as
   open or closed (truth = shown look; early rotation counts as the played look). He picks his
   opening side / first read from a per-concept table "vs MOFO / vs MOFC" (for concepts that have
   a two-high and a one-high side; otherwise unchanged). Post-snap he re-identifies the
   middle after `0.25 + 0.35 x (1 - decisions)` s [C]; if it differs he restarts his
   progression on the correct side (counts as a read switch: the time per read restarts).
   Human QB: show the shell; nothing else changes.
5. **Pressure disguise** (with 10.3): a "mug" look puts two LBs at (1, ±1) pre-snap; they
   rush or drop at the snap by call.

### 10.2 Tuning hooks
- Report "shown two-high", "played two-high", "disguised (both directions)" per run.
- Expected effect of 10.1.4: sacks and time-to-throw up 0.1-0.2 s on disguised snaps; rotation
  side quick throws more open. If disguise produces no measurable effect, the QB read is off.

### 10.3 Simulated pressure and two-high pressure (new calls)
- **Sim pressure (Cover 3 behind):** four rush; the lean-side edge DL drops to the hook/rat
  (landmark (6, ±4), band ±8, "rat" = vision dropper under crossers, depth cap 7); a LB or
  nickel rushes through his gap (blitz lane rules, section 10). Protection uses the existing
  rules: the center/back may pick up the wrong man; an unblocked rusher happens when the
  protection counts the dropper. Needs line-play support for a DL to **not** rush (gap: today
  the four linemen always rush).
- **Two-high pressure (Cover 2 / quarters behind 5):** five rush (Mike through the A gap); two
  deep halves; four under with Cover 2 / Quarters underneath rules minus the Mike's area.
- Call-sheet: sim pressure x1.5 on 2nd down and 3rd and medium; two-high pressure x1.3 on 3rd
  and long. Scale both by a `pressure_style` dial.

### 10.4 Banjo / switch (extends `rulebook` 8; option C of coverage-next item 1)
1. **Trigger (pre-snap):** two eligibles on one side within 2 yd laterally, or stacked (one
   ≥ 1 yd behind the other, lateral gap < 1.5 yd), both covered by man defenders (Cover 1,
   2-Man, Cover 0 excluded unless the scheme allows). Chance to call it = `banjo` dial (league
   default 0.7 [C]).
2. **Alignment:** the two defenders align at equal depth (In/Out) or one press / one off 5 yd
   (banjo), on the outside and inside shoulders of the pair.
3. **Assignment at the release:** the outside defender takes the first receiver to release
   outside; the inside defender the first inside (or vertical-inside). A receiver who releases
   vertical and doesn't declare by 0.6 s goes to the outside defender.
4. **Freeze:** at the first declared break (direction swing > 30°) or tick 60 (1.0 s),
   whichever is first. After the freeze they play normal man (trail / over-under rules).
5. **Bust:** each banjo pair rolls once at the freeze: chance 0.12 - 0.15 x (avg play
   recognition - 0.5), between 2% and 20% [C]; on a bust both defenders take the same receiver
   (the nearer) for 30 ticks.
6. **Bunch (3):** press the point (inside shade), banjo the other two; the third man defender
   aligns 1.5 yd deeper and takes the deepest middle route (THREEWAY in the man report).
7. **Rubs:** a banjoed pair is exempt from the rub pick roll for crossings between the two
   banjoed receivers before the freeze (that's the point of the call).
8. **Switch on crossers (2-Man / Cover 1):** when two man defenders' receivers cross inside 6 yd
   deep, with both defenders within 3 yd of the crossing point, they switch receivers with chance
   0.5 x (avg anticipation) [C]; a free / hole defender may "cut" a crosser entering his
   area with an angle advantage (one per play), and the vacated man defender peels to the hole.

### 10.5 Shadow
- Game-plan flag: the top corner follows the opponent's best receiver (by the bracket rating
  formula) in man calls (Cover 1, 2-Man, Cover 0): swap defender pairs pre-snap. In zone calls
  he plays his side. Chance per snap = `shadow` plan setting (0 by default; ~0.6 when on [C]).

---

## 11. Rulebook gaps (priority order)

1. **QB pre-snap shell read and post-snap re-read** (section 14). Without it disguise is pure
   cost and the disguise dial does nothing good. Highest value for this slice.
2. **Closed-to-open disguise and rotation types** (section 3: Sky / Buzz / Weak / Cloud; trap 2;
   rotation timing). Rulebook 20 lists "Disguise beyond the safety shell".
3. **Simulated pressure: a lineman who drops** (sections 10, 16). Requires line play to allow
   a DL to drop and a second-level rusher to replace him. Underpins the most-used modern
   pressure family (~20% of snaps).
4. **Banjo / switch calls** (section 8; listed in 20). The bunch/stack answer for man.
5. **Two-high pressure call** (Cover 2 / Quarters behind a 5-man rush). Today every blitz has
   a single-high or zero shell behind it; NGS says ~10% of two-high snaps are blitzes.
6. **Cover 6 / Cover 8 split-field call** (the schemes file already names "Cover 6").
7. **DL stunts / games** (pressure without blitzing; stunt pressure rates ~45-51% for leaders)
   and the double-A-gap mug look.
8. **Opponent-specific game plans for pressure and coverage** (20: "opponent tendencies"):
   blitz rate ±20 points vs a QB's blitz record; elite receiver → bracket/shadow/Cover 6 to him
   rather than less man.
9. **Shadow assignment** for a named corner.
10. **Situational splits missing from the call sheet:** early-down run blitz rate (18-25%),
    third-down blitz split for low-aggression DCs (16-22%), red-zone sims.
11. Tuning output for shown vs played MOF, disguised share, blitz from two-high, sim-pressure
    rate, pressure on 4 vs 5+.

---

## Sources
- NFL.com / NGS, "The coverage that turned the Seahawks into Super Bowl winners" (Reber, Feb 2026): https://amp.nfl.com/news/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm — split-safety rate by season 2018-25, blitz from two-high, Chiefs/Vikings/Falcons.
- NFL.com / NGS, "How defensive pressure defined the 2023 NFL season": https://www.nfl.com/news/next-gen-stats-how-defensive-pressure-defined-the-2023-nfl-season — 49ers/Chiefs/Bucs blitz and pressure splits.
- MatchQuarters, Fangio Cover 9 / Eagles two-high disguise: https://www.matchquarters.com/p/fangio-cover-9-eagles-two-high-disguise — league 30% disguise, 57.5% open-post, Eagles 87% / 41%, static-closed teams.
- MatchQuarters, Rams closed-to-open Cover 2 traps: https://www.matchquarters.com/p/rams-closed-to-open-cover-2-traps — closed-to-open under 10%, Rams 40% / 13% / 27%.
- MatchQuarters, Panthers disguise and safety steals: https://www.matchquarters.com/p/panthers-defense-disguise-entropy-safety-steals — Panthers 41.5% disguise, static vs rotated counts.
- MatchQuarters, early-down run pressures / simulated blitz thresholds: https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots — sim pressure means 2021-25, run-blitz sweet spot.
- MatchQuarters, "Sending the house" (Bucs vs Eagles 2023): https://www.matchquarters.com/p/sending-the-house-a-lesson-from-the — Cover 0 rates, Bowles blitz rates, game-plan swings.
- MatchQuarters, curated pressure vs volume: https://www.matchquarters.com/p/philosophy-of-aggression-curated-pressure-vs-volume — sims vs volume philosophy, Vikings 51% / 77% zone.
- Sports Info Solutions, "Brian Flores the bogeyman" (Oct 2024): https://www.sportsinfosolutions.com/2024/10/31/brian-flores-the-bogeyman — Vikings blitz and pressure by rush count 2023-24.
- Zone Coverage, Vikings simulated pressures (Nov 2024): https://zonecoverage.com/2024/minnesota-vikings-news/minnesotas-defensive-personnel-and-simulated-pressures-are-a-perfect-combination/ — sim pressure 28.9% vs league 19.5%; structure.
- PFF, team pressure rates on four-man rushes, blitzes, stunts (2024): https://www.pff.com/news/nfl-qb-pressure-teams-with-highest-pressure-rates-from-four-man-rushes-blitzes-stunts — team leaders by pressure type.
- PFF, "Do NFL defenses really show their hand?" (2026 preseason): https://www.pff.com/news/nfl-preseason-2026-do-nfl-defenses-really-show-their-hand — 30.2% rotation, preseason vs regular differences.
- The 33rd Team via Yardbarker, "NFL defenses are bringing blitzing back" (Oct 2024): https://www.yardbarker.com/nfl/articles/nfl_defenses_are_bringing_blitzing_back/s1_17304_41038171 — two-high behind blitz, Chiefs press 52%, negative EPA vs blitz.
- Sharp Football, Vikings defence previews 2025/2026: https://www.sharpfootballanalysis.com/analysis/vikings-defense-preview-breakdown-outlook-2025/amp/ — Vikings blitz 38.6%, pressure 35.7% / 44.5%.
- Sharp Football, "The rise of the anti-aggressive NFL defense" (2022 preview): https://www.sharpfootballanalysis.com/analysis/defense-blitz-coverage-staley-fangio-2022-sharp-football-preview — 2021 blitz low (25.3%), shown vs played two-high (fetched via search snippet only).
- Baltimore Banner, Ravens disguise under Macdonald: https://www.thebanner.com/sports/ravens-nfl/ravens-defense-disguise-coverage-mike-macdonald-lies-miami-dolphins-XVUA2UP6NJHQXHE42VCSR5RCD4/ — 41.3% disguise, 27.4% sims (search snippet).
- PhillyVoice, Eagles blitz rates under Fangio: https://www.phillyvoice.com/fewer-blitzes-week-eagles-defensive-coordinator-vic-fangio-pass-rush-nfl-all-22-film — ~18-19% (search snippet).
- Fantasy Points, NFL Coverage Bible: https://www.fantasypoints.com/nfl/articles/2024/nfl-coverage-bible-a-fantasy-study — Cover 0 4.0% (2023).
- ITP glossary, Banjo coverage: https://scoutingacademy.com/itp-glossary-banjo-coverage/ — banjo definition.
- Coaches Insider, man vs stacks/bunches/mesh: https://coachesinsider.com/football/effective-strategies-for-dealing-with-man-coverage-beaters-stacks-bunches-and-mesh-article/ — in/out, bunch, mesh rules.
- PlayerProfiler, shadow rate: https://www.playerprofiler.com/article/meet-the-metric-shadow-rate-advanced-stats-metrics-fantasy-football/ — shadow-rate definition.
- PFF CB rankings 2025: https://www.pff.com/news/nfl-cornerback-rankings-top-32-ahead-of-2025-nfl-season — Surtain shadow, McDuffie not shadowing (search snippet).
- Earlier project research (mechanics, not repeated): `E:\football\reports\NFL defensive coverage review.md`, `NFL zone defender rules.md`, `NFL man coverage technique.md`.
