# AI sense audit: play-calling and game-planning benchmarks

Research for backlog #115 items 9 and 10 (AI play-calling and game planning, with #97). It gives the real-league
numbers a soak "sense audit" can check AI coordinators against. Real pro league (NFL), 2018 to 2026 seasons.
Tags: **[D]** data-backed (charted or play-by-play counts), **[C]** claim by a coach, analyst or reporter,
**[I]** my inference. Researched 2026-11-30. Sources are numbered at the end ([n]).

**Read with these first; this file does not repeat them.** `football-philosophy/08-calling-situations.md` [1]
(down-distance tables, 4th-down and 2-point charts, clock norms, defensive calls by situation, a play-call AI
table), `06-coverage-pressure.md` [2] (shell, man, blitz history and DC archetypes), `09-counters.md` [3]
(counter sizes, predictability and an anti-exploit AI model), `01`/`04` [4] (motion, under-centre, PA),
`football-analytics-metrics.md` [5] (4th-down/2-point models) and `play-action-and-fakes-evidence.md` [6].
This file adds 2025-26 team spreads, game-planning evidence and the soak targets in section 5.

**Biggest caveat.** No public source posts a league table of pass rate by exact down and distance for 2018+.
The values in [1] section 1.1 are estimates. The cheapest fix is to compute them once from nflverse
play-by-play (filter `rush==1|pass==1`, group by down × `ydstogo` band, WP 20-80%). That needs a data download,
which this pass did not make. Until then, the down-distance targets below are **[I]** with wide bands.

---

## 1. Offence

### 1.1 Pass rate by down and distance
| Situation | Real value | Tag | Note |
|---|---|---|---|
| Neutral pass rate, all downs | 59.0% (2023), 57.3% (2024), 57.4% (2025) | [D] [1] | PFF neutral = score within 3, no 2-min/4-min |
| League PROE drift in a season | weekly league PROE 0.0, -0.4, -2.6, -3.8% (2025 wks 1-4) | [D] [32] | teams run more as the season goes on |
| 1st-and-10 | about 50/50 ("close to 50-50" 2021); 47-52% neutral | [C]/[I] [1] | |
| 2nd-and-long (7-10) | 58-64% est.; analysts want mid-70s | [I] [1]; [C] [28] | a 2nd-and-10 run costs 0.164 EP vs a pass (2022-24) [D] [28]: real teams *over-run* here |
| 2nd-and-short (1-3) | 35-45% est.; a pass on 2nd-and-2 costs 0.076 EP vs a run | [I] [1]; [D] [28] | the "free shot" down |
| 3rd-and-1/2 | 30-40% / 50-60% est.; ARI 61.1% run on 3rd-and-short (6th most) | [I] [1]; [D] [S1] | sneak converts 82% on 4th-and-1/2 |
| 3rd-and-3-6 / 7-10 / 11+ | 85-90 / 92-95 / 85-92% est. | [I] [1] | 11+: give-up draws and screens 8-15% |
| Game script share | game script explains about 20% of a team's raw run/pass ratio | [D] [S2] | why audits must use PROE, not raw rate |

### 1.2 Score and time (PROE by script)
- **[D]** 4th-quarter 1st downs before FG range (2006-21): **trailing by 2 scores 80% pass, by 1 score 68%**;
  **leading by 2 scores 75% run, by 1 score 65% run** [12]. Late in games a trailing team passes on close to 90% of
  1st downs [1]. Final 2 minutes of the 1st half: about 75% of 1st downs are passes [12].
- **[D]** Leading teams use about 0.8 s more play clock per snap than in neutral [1].
- **[C]** Teams that trail speed up and throw more; pass-heavy teams with big leads slow down and run late [32].

### 1.3 Two-minute drill
- **[D]** Motion drops in the two-minute drill: 72% of 1st-quarter plays, 54% of 4th-quarter, 41% two-minute [4].
- **[D]** 1st-half two-minute drives that start at own 30 score 47.4% of the time (7 seasons) [35].
- **[D]** A second-half timeout is worth about 3 WP points late, so teams hold them for the end of halves [5].
- **[C]** Coordinators call throws to get out of bounds or to stop the clock by time and timeouts; defences give
  up underneath throws [S3]. No public source gives a sideline-throw share or snap-to-snap seconds; [1] uses 12-18 s
  between snaps (est.). **[I]** Audit by behaviour, not rate: no huddle, pass 85-95%, spike only without timeouts.

### 1.4 Fourth downs
| Measure | Value | Tag/src |
|---|---|---|
| Go when model says go (2+ WP pts) | 31% (2017), 53% (2020) | [D] [5] |
| By recommendation (2020) | definitely go 76% · probably go 34% · toss-up 15% · probably kick 1% · definitely kick **0%** | [D] [10] |
| Optimal decision rate (NGS) | 55% at 2021 midseason, a six-year high | [D] [30] |
| 4th-and-1 go rate | 42% (2014) → **71% (2024)**; plus territory 70% → **88%**; only **3** plus-territory 4th-and-1 punts in 2024 | [D] [11] |
| Punts from inside opp 40 | 93 (1994) → **15 (2024)**, about 0.5 per team-season | [D] [11] |
| 4th-down plays inside own 40 before Q4 | 9 (1994) → 67 (2024), about 2 per team-season | [D] [11] |
| Attempts | 766 (2024), 837 (2025 record); 30.75 per team (2025) vs 16.7 ten years earlier | [D] [1] |
| Conversion | 57% (2024), 55.2% (2025) | [D] [11][33] |
| Team go rate spread (2026 to date) | DEN 9.3% to CAR 28.0% | [D] [7] |
| 5-season attempts (2021-25) | DET 198 vs SEA 90; model agreement BUF 81.2% vs DAL 71.6% | [D] [1] |
| Strong-go threshold | Baldwin calls a go "strong" at about +3.6 WP points over a FG | [C] [31] |

**[I]** The model-uncertainty paper [31] says only large WP gaps are clear calls. So the audit should flag only
calls against a strong recommendation (>4 WP pts), and treat toss-ups as coach style.

### 1.5 Two-point tries
- **[D]** About 10% of TDs (9.8% in 2024, 135 tries); 73% are passes; 72% come in the 4th quarter [1]. 48% success
  since 2015 vs PAT 94.4% [25]. Team spread 2026 to date: 0% (ARI, CHI, IND) to 19-24% (DEN) [7][1].
- **[D]** Down 8 late (since 2023): teams split 20 go / 20 kick in the last 10 minutes; 9 went in 2025 (record);
  2026 to date 4 of 6 went [25]. Model: down 8, going ≈ 59% to win vs ~50% kicking [25].
- **[C]** ESPN chart (margin before the try): down 2 either; down 4 go from ~8-9 min left in Q4; down 5 go in
  2nd half; down 8 go from mid-Q3; down 1 kick unless ~15-20 s left; up 1 / up 5 go in 2nd half; up 7 kick [26].

### 1.6 Formation, tempo and concept rates (2024-26)
| Measure | League | Team spread | Tag/src |
|---|---|---|---|
| Play-action | ~26% of dropbacks (2024); 15.1% of all plays (2026) | 10.2% (CIN) – 20.4% (CAR) of plays; DET 38.4% of dropbacks (2024) | [D] [3][8][4] |
| PA by alignment | >75% of under-centre dropbacks; 9.5% from gun | – | [D] [4] |
| Screens | 11.0% of dropbacks (2024 record); volume fell in 2025 to 1,881, lowest since 2018 | MIA 20.3% of attempts (2025); TB 17.0% (2024); DEN 111 calls vs HOU 38 (2025) | [D] [14] |
| Shotgun | 61.5% of plays (2026); under centre 29% (2023) → ~35% (2025) → 42.5% (wk 1 2026) | DET 44.8% – CIN 78.5% (2026) | [D] [8][4] |
| Motion (pre-snap) | PFF 37.5% (2014) → 61.5% (2024) → **64.0% (2025)** | every team but NYG ≥ 50% (2025); Sharp 2026: NYG 39.0 – SF 68.3 (avg 54.9, narrower definition) | [D] [13][8] |
| No-huddle | 12.1% (2024), 9.9% (2025) PFF; 7.0% (2026, Sharp) | NE 1.0% – TEN 25.3% (2026); WAS 58.2% (season unclear) | [D] [24][8] |
| RPO | 8.1% of plays (2025, third straight drop) | SF 11 calls – KC 199 calls | [D] [13] |
| aDOT | 7.6-7.9 | 5.8 (KC) – 9.8 (NYG) | [D] [8][7] |
| PROE | ~0 by construction | MIA -10.3% – CIN +11.0% (2026) | [D] [7] |
| Red zone | 52-53% pass; opp 5 and in ~45% pass; 3rd/4th at the 2: 81% pass | – | [D] [1] |

**[I]** Sharp's "15.1% of plays" and the "26% of dropbacks" PA figures agree once you multiply by a ~60% dropback
share. Pick one denominator in the sim's report and keep it.

---

## 2. Defence

| Measure | League | Team spread | Tag/src |
|---|---|---|---|
| Blitz (5+), all snaps | ~25-26% (2021-25, Sharp); ~33% of pass plays (PFF); 29.5% (2026 Sharp avg) | CIN 16.5% – MIN 69.6% (2026); MIN 75.3% per The Analyst, 87.5% vs under-centre | [D] [2][9][S4] |
| 3rd-down blitz | median ~29-30% (2023) | 19% – 61% (2017); ARI 16.5% (2023) | [D] [2][1] |
| Man coverage | >1/3 (~2018) → 26% (2024) → **22.6% (2025)** | CLE 45.1% (2025); low ~13-18% | [D] [13][16] |
| Two-high played (NGS) | 32.9% (2018) → 40.4% (2024) → **42.0% (2025)**; every defence > 30% in 2025 | SEA 54.8% late 2025; KC 58.2% (2023) | [D] [2] |
| Two-high shown pre-snap | 44% (2019) → 63% (2024) of pass snaps | – | [D] [1] |
| Coverage mix | Cover 1 17.6%; Cover 4+6 ~25%; Cover 0 ~2.5-4% | CHI Cover 2 24.3%; ATL Cover 4 28.5%; PHI Cover 6 >20% | [D] [13][S5][2] |
| Blitz by shell | 10.0% from two-high vs 39.7% from other shells (since 2018) | KC/MIN two-high blitz exceptions | [D] [2] |
| Pressure | ~30-36% of dropbacks (31% 2024, FTN) | 49ers 64.8% on 3rd-down blitzes (2023) | [D] [2][27] |
| Pressure, blitz vs 4-man | ~40-45% vs ~27-30% | – | [C] [2] |
| Box vs 12 personnel | 8+ box 40.5% (2023) vs 50.1% (2017); light box 21.4% vs 16.8% | – | [D] [29] |
| Box, all snaps (2026, Sharp) | light 43.2%, heavy 25.6% | light 22.2 (MIN) – 57.4 (CIN); heavy 15.5 – 41.4 | [D] [9] |
| Sub package / base | sub 68.5% (2026); base 29.6% (2025, up from 23.5%) | sub CLE 95.0 – MIN 31.0; DET base 82.3% of 1st downs | [D] [9][13] |

- **3rd-and-long pressure.** No public league split by distance was found. **[C]** Rushers win more on 3rd-and-long
  because the QB must hold the ball [S6]. **[C]** On 3rd-and-very-long offences "give up" and play for field position,
  which lowers the sack-per-pressure link [S6]. **[I]** Sim check: pressure rate on 3rd-and-7+ should be above the
  early-down rate by a few points, even though blitz rate there falls (two-high, sticks coverage [1] 4.4).
- **Prevent / soft late.** No 2018+ public rate. **[D, pre-2018]** A 2015 Football Outsiders table found 3-man
  rushes more common when leading by 2 TDs than by 3 points late, and judged them counterproductive [34]. **[C]**
  Many DCs now play "sticks and deep" rather than true prevent [1]. **[I]** Audit by direction: leading by 9+ in the
  last ~2 minutes, blitz rate should drop sharply and deep-zone share rise; leading by 1-3, much less change.

---

## 3. Game planning against the opponent

- **Defences blitz great pre-snap QBs less.** **[D]** Mahomes was blitzed on 12% of dropbacks in one season, the
  lowest in the NGS era (since 2016); Brady 18.7% and Burrow 21% (2021-25) were the lowest since 2021, against a
  league ~25-30% [S7]. **[C]** The Bills blitzed Mahomes zero times in a 2021 game; "for this opponent it was the right
  thing" [S7]. **[D]** Bowles' Bucs blitzed 10-25 points above their norm against the Eagles; the 49ers rushed four
  on 89.6% in the 2023 playoffs [2][27].
- **Coverage changes week to week.** **[D]** League man rate moved 30.1% → 25.2% between consecutive weeks (PFF weekly update, season not stated, ~2022);
  single-game extremes NYG 58.3% man vs WAS 96.2% zone [16]. **[C]** PFF calls a team that plays >50% man every game
  regardless of opponent (NYG) "predictable"; BUF tailors its coverage to each opponent [16]. **[D]** Coverage mix
  differs by 19.8% total variation distance between preseason and regular season (MIA 6.5% to CHI 37.3%); PIT blitzed
  19.8% in preseason vs 37.1% in the season [15]. Real DCs hide things and change plans.
- **Offences pick on weak corners.** **[D]** The average corner is targeted on **15.1%** of coverage snaps (2024);
  elite "shutdown" corners sit at **10-11%**; the most-picked-on are at **20-24%** (Alford 21.9%, slot Amadi 23.7%
  with a 42.6 grade), rising to **30%** on late downs [S8][17]. So the weak-vs-elite target ratio is about 2:1.
- **Run vs weak run defence (funnels).** **[D]** Opponents' PROE against a defence varies: WAS 2024 opponents threw
  17 points *below* expected, the league's most extreme run funnel [21]. **[I]** Most defences sit within about ±5
  points; a weak run defence plus a strong pass defence should draw opponents' PROE down.
- **Protection help vs elite rushers.** **[D]** Myles Garrett faced the league's highest double-team rate; one 2025
  opponent chipped him on 42.9% of rushes (15 of 35), the third-highest rate he faced since 2018, and held him to
  5.7% pressure [S9]. **[C]** Teams "walked the tight end to whatever side I went" [S9].
- **Shadow corners are rare.** **[C]** Most defences play sides; PFF counts a "shadow game" at ≥50% of a receiver's
  snaps, and only a few corners do it (Surtain, Ramsey); brackets, Cover 6 to the star's side and cloud are more
  common [2].
- **Halftime adjustments.** **[D]** No public evidence beyond regression to the mean [3]. Scripted openers: 60% of
  teams had better EPA on scripted plays (since 2007), but scripted EPA is less stable year to year (r 0.25 vs 0.40)
  [23]. **[I]** A sim with large, consistent second-half swings for trailing teams would be *less* realistic.
- **In-game change when trailing** is mostly script, not scheme: pass rate rises with margin and clock (section
  1.2). **[C]** Coaches call "get back on track" plays after negative plays; McVay was burned repeating one 3rd-down
  concept against the Jets (2017) [1].

### 3.1 Predictability and self-scouting
- **[D]** Run/pass prediction from pre-snap state: 71.5% out of sample (HMM, 2018); ~75% average (Burton-Dickey,
  one game at 91.6%); 80% league-wide, 86% team-specific models (MIT thesis) [22]. Most predictable over 10 years in
  one thesis: TEN, NYJ, CIN [22].
- **[D]** Repeating a play type has a near-zero EPA cost in real data; linebackers keep biting on play-action even
  when it is called more often than coaches usually do [3][6].
- **[C]** The real tells are formation/personnel run-pass splits of 75-80%+, 2nd-and-short shot habits, red-zone
  favourites and repeated 3rd-down concepts; coaches break them by calling the opposite 10-20% of the time [1].
- **[I]** So "exploits real teams punish" are at the tell level, not single-play repeats. The sim's exploit check
  should be about the human: any human call family × AI call family cell above +0.3 EPA over 500+ snaps [3].

---

## 4. What the sim's report should log

Per team-season and league: pass rate by down × distance band (neutral WP 20-80%); PROE by score band × quarter;
4th-down go rate by field zone × distance and against the sim's own WP recommendation strength; 2-point rate and
choice by margin × time; PA, screen, shotgun, motion, no-huddle, RPO shares; blitz, man, two-high played, Cover 0,
pressure by down band; box count by offensive personnel; prevent/soft-call share when leading late. For game plans:
blitz rate faced by QB quality; target rate per coverage snap by CB rating; opponent PROE against each defence by
its run-vs-pass defence ratings; chip/slide rate by opposing edge rating; shadow assignments; first-half vs
second-half call mix when trailing; a run/pass predictability score (a simple classifier's accuracy on each team).

---

## 5. Soak targets and odd-call rules

### 5.1 Target ranges (league average, then team spread; "spread" = lowest to highest team)
| # | Measure | League target | Team spread target | Basis |
|---|---|---|---|---|
| T1 | Neutral pass rate (WP 20-80, all downs) | 56-60% | lowest-highest ≥ 10 pts (real 55-68% raw) | [D] |
| T2 | PROE | 0 ± 2 | ≥ 15 pts between extremes (real ~21) | [D] |
| T3 | 1st-and-10 pass, neutral | 45-55% | 38-62% | [I] |
| T4 | 2nd-and-7-10 pass | 55-68% | – | [I] (real teams run here too much) |
| T5 | 2nd-and-1-3 pass | 30-48% | – | [I] |
| T6 | 3rd-and-1 / 3rd-and-2 pass | 25-45% / 45-65% | – | [I] |
| T7 | 3rd-and-3-10 pass | ≥ 85% | – | [I] |
| T8 | 4Q 1st downs: trail 2 scores / trail 1 / lead 1 / lead 2 | ~80 / ~68 / ~35 / ~25% pass (±7) | – | [D] |
| T9 | Last 2 min of 1st half, 1st downs | ~75% pass (±8) | – | [D] |
| T10 | 4th-down attempts per team-season | 22-34 | ~2-3.5× most vs least | [D] |
| T11 | 4th-and-1 go rate / in plus territory | 60-80% / 80-95% | – | [D] |
| T12 | Go rate when sim model says "definitely go" / "definitely kick" | 65-90% / ≤ 1% | aggressive coach high | [D] |
| T13 | 4th-down conversion | 50-60% | – | [D] |
| T14 | 2-point tries | 7-13% of TDs; ~70% passes; ~70% in Q4 | 0% to ~20% | [D] |
| T15 | Down-8 late, go for 2 | 40-70% | coach trait | [D] |
| T16 | Play-action | 20-30% of dropbacks | ~2× most vs least | [D] |
| T17 | Screens | 8-12% of dropbacks | up to ~20% | [D] |
| T18 | Shotgun | 55-70% of plays | ~45% to ~80% | [D] |
| T19 | Pre-snap motion | 55-68% (pick one definition) | ~40% to 80%+ | [D] |
| T20 | No-huddle (outside 2-min) | 5-12% | ~1% to 25%+ | [D] |
| T21 | Blitz (5+) | 25-33% of dropbacks | ~16% to ~60%+ | [D] |
| T22 | Man coverage | 20-30% | ~13% to ~45% | [D] |
| T23 | Two-high played | 36-45% of dropbacks; none under 30% | ~30% to ~58% | [D] |
| T24 | Cover 0 | 2-5% | – | [D] |
| T25 | Pressure rate | 30-36%; blitz pressure ≈ 4-man + 10-15 pts | – | [D]/[C] |
| T26 | Blitz rate from two-high vs single-high | ~10% vs ~40% | – | [D] |
| T27 | 8+ box vs 12 personnel / vs 11 | ~35-50% / much lower | – | [D]/[I] |
| T28 | CB target rate per coverage snap | ~15% avg; weakest starters 20-25%; best 10-12% | – | [D] |
| T29 | Blitz faced by elite-processing QBs | 5-12 pts below league | – | [D] |
| T30 | Chip/help vs a 90+ edge | well above the team's base rate; single games up to ~40% | – | [D] |
| T31 | Run/pass predictability (classifier accuracy) | 68-80% | most predictable team ≤ ~85% | [D] |
| T32 | Coverage mix change opponent to opponent | weekly man rate moves several points; not identical each week | – | [D] |

### 5.2 Odd-call rules ("almost never"; flag each with a reason)
| Odd call | Real frequency | Flag when |
|---|---|---|
| Kneel when trailing in the 4th quarter / OT | ~0 [I] (a trailing team kneeling to end the 1st half does happen [S10]) | ever |
| Go for it on 4th down inside own 40 before Q4 | ~2 per team-season (67 league plays, 2024) [D] | > 4 per team-season, or any with 4+ to go while leading |
| Go for it on 4th-and-1 at own 20 while leading in Q4 | not counted; model rows "definitely kick" go 0% [D] | ever, unless very late and the model says go |
| Punt on 4th-and-1 in plus territory | 3 league-wide (2024) [D] | > 1 per team-season |
| Punt from inside the opponent's 40 | 15 league-wide (2024) [D] | > 1 per team-season |
| Go when model says "definitely kick" | 0% (2020) [D] | > 1% of such spots |
| 2-point try when up 7 (or kicking when up 1 late in the 2nd half against chart) | rare [C] [26] | regular use |
| FG try when trailing by 4+ in the last ~2 minutes on 4th down (no time to get the ball back) | [I] | ever, unless the clock allows an onside kick and another score |
| Run / clock-running call trailing by 2 scores in the final 2 minutes (not a draw vs prevent) | 1st-down pass ~90% late when trailing [D] | run share > 20% |
| Huddled, slow pace when trailing in the 2-minute drill | [C] | play-clock use near the neutral 36.8 s |
| Spike with timeouts left and no clock reason | [I] | ever |
| No-huddle / quick snaps while leading late (four-minute) | leading teams use +0.8 s per snap [D] | pace faster than neutral |
| Defensive timeout while leading late and the opponent is running clock | [I] | ever |
| Prevent/soft shell when trailing, or 6+ rush with a 9+ lead in the final minute | [I]/[D pre-2018] | ever / regular use |
| Cover 0 on 3rd-and-15+ in open field | rare [C] [1] | > 5% of such snaps |
| Pass on 3rd-and-1 with a QB sneak team and a stacked box missing | real teams run 40-65% [1] | pass > 75% |
| One call family repeated in one situation bucket | [I] [3] (cap 45% outside obvious spots) | > 45% in a bucket over a season, or a formation that is > 85% run or pass |
| Shadow on a WR in a zone-heavy plan | [C] [2] | ever (shadow needs a man-heavy plan) |

---

## Sources
[1]–[6] Internal: `docs/research/football-philosophy/08-calling-situations.md`, `06-coverage-pressure.md`, `09-counters.md`, `01-offence-systems.md` + `04-formations-personnel.md`, `docs/research/football-analytics-metrics.md`,
`docs/research/play-action-and-fakes-evidence.md` (each cites its own originals). [7] nfelo team tendencies, 2026 (27 teams visible): https://www.nfeloapp.com/nfl-power-ratings/nfl-team-tendencies/ · [8] Sharp Football, offensive tendencies, 2026 to 24 Nov: https://www.sharpfootballanalysis.com/stats-nfl/nfl-offensive-tendencies-stats/
[9] Sharp Football, defensive tendencies, 2026 to 24 Nov: https://www.sharpfootballanalysis.com/stats-nfl/nfl-defensive-tendencies/ · [10] nfl4th (Baldwin), 4th-down research: https://www.nfl4th.com/articles/4th-down-research.html
[11] Fox Sports, 4th downs (2025): https://www.foxsports.com/stories/nfl/why-nfl-offenses-going-fourth-down-more-than-ever · [12] NFL Football Operations, game clock and late-game strategy (via search excerpt; page 404 on fetch): https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-nfl-teams-use-the-game-clock-and-what-it-says-about-late-game-strategy
[13] PFF, five schematic trends of 2025: https://www.pff.com/news/nfl-is-evolving-five-schematic-trends-that-have-shaped-the-2025-season · [14] PFF, screen study: https://www.pff.com/news/nfl-screen-pass-rates-success-study-2025
[15] PFF, preseason 2026 coverage: https://www.pff.com/news/nfl-preseason-2026-do-nfl-defenses-really-show-their-hand · [16] PFF, week 12 coverage update: https://pff.com/news/nfl-week-12-coverage-update-giants-predictable-jets-best-performance
[17] PFF, most-targeted corners: https://www.pff.com/news/nfl-most-targeted-cornerbacks-by-situation-2025 · [21] NBC Sports funnel defense report: https://www.nbcsports.com/fantasy/football/news/the-funnel-defense-report
[22] Ötting, HMM play calls: https://arxiv.org/pdf/2003.10791 ; Burton & Dickey via IEEE Spectrum: https://spectrum.ieee.org/statistical-model-predicts-whether-nfl-teams-will-run-or-pass ; Goyal (MIT): https://dspace.mit.edu/handle/1721.1/129909 · [23] SumerSports, scripted plays: https://sumersports.com/the-zone/whats-on-the-script-looking-at-how-offenses-approach-the-first-15-plays-of-the-game/
[24] PFF, no-huddle trends (search excerpt): https://www.pff.com/news/fantasy-football-nfl-pace-volume-how-no-huddle-trends-shape-2026-value · [25] AP via TSN, going for 2 down 8 (Nov 2026): https://www.tsn.ca/nfl/article/the-math-behind-why-some-teams-go-for-2-when-down-8-in-the-nfl/
[26] ESPN game-management cheat sheet: https://global.espn.com/nfl/story/_/id/33059528/nfl-game-management-cheat-sheet-punt-go-kick-field-goal-fourth-downs-plus-2-point-conversion-recommendations · [27] NFL.com NGS, pressure in 2023: https://www.nfl.com/news/next-gen-stats-how-defensive-pressure-defined-the-2023-nfl-season
[28] "Do NFL teams run too often on 2nd and long?" (2022-24; blog, tables not verified): https://sphere-violet-aj87.squarespace.com/blog/do-nfl-teams-run-the-ball-too-often-on-2nd-and-long · [29] The 33rd Team, box counts vs 12 personnel (TruMedia; search excerpt, page 404 on fetch): https://the33rdteam.com/?p=69803
[30] NFL.com, NGS Decision Guide: https://www.nfl.com/news/introducing-the-next-gen-stats-decision-guide-a-new-analytics-tool-for-fourth-do · [31] Brill, Yurko, Wyner, "Analytics, have some humility": https://arxiv.org/html/2311.03490v6
[32] FanDuel Research, adjusted pace and PROE (2025): https://fanduel.com/research/adjusted-nfl-pace-and-pass-rate-report-ranking-week-5-s-fastest-games-2025 · [33] AOL, 4th-down trend (55.2% in 2025): https://www.aol.com/article/are-nfl-teams-going-for-it-on-fourth-down-too-often-and-will-that-trend-reverse-itself-200141842.html
[34] Football Outsiders 2015 via Bleacher Report (pre-2018 context): https://bleacherreport.com/articles/2640891-which-of-the-nfls-dumbest-strategies-are-smarter-than-you-think · [35] The 33rd Team, two-minute drills: https://www.the33rdteam.com/?p=5593
[S1] PFF, top 3rd-down offences 2024: https://www.pff.com/news/nfl-top-offenses-third-down-2024 · [S2] FiveThirtyEight, pass happiness (via search excerpt) · [S3] ESPN, 2024 two-minute drill: https://africa.espn.com/nfl/story/_/id/42508173/nfl-2024-two-minute-drill-game-winning-drives-offense-keys [S4] The Analyst, Vikings blitz rate: https://theanalyst.com/articles/nfl-blitz-rate-minnesota-vikings-brian-flores · [S5] NFL.com, Seahawks coverage: https://www.nfl.com/news/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm
[S6] SumerSports, pass-rusher context: https://sumersports.com/the-zone/using-play-level-context-to-adjust-pass-rusher-scouting ; PFF sack-artist study: https://www.pff.com/news/nfl-pff-data-study-sack-artist-pass-rushers [S7] Sharp, blitz rates faced by QB (2021): https://www.sharpfootballanalysis.com/analysis/nfl-defense-blitzes-mahomes-brady-prescott-jackson-2021/ ; The Ringer, blitzing Mahomes: https://www.theringer.com/2021/10/14/nfl/blitzing-coverage-patrick-mahomes-defense-strategy ; NFL.com NGS (Mahomes 12%, season not shown in excerpt)
[S8] NFL.com, shutdown corners 2025 (15.1% average target rate, 2024): https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far [S9] SI, Vikings vs Garrett (NGS chip rate): https://www.si.com/nfl/vikings/news/butchered-vikings-o-line-gave-browns-superstar-his-worst-game-in-years ; Browns.com on double teams: https://www.clevelandbrowns.com/news/myles-garrett-continues-to-dominate-despite-facing-extra-double-teams
[S10] Awful Announcing, Saints timeout-then-kneel trailing 16-3 (2024): https://awfulannouncing.com/amazon/saints-timeout-baffles-al-michaels-kirk-herbstreit-thursday-night-football.html

## Run-pass mix by down and distance (count, 2026-12-01)
Source: nflverse public play-by-play, regular seasons 2021–2025, 167,618 plays (runs and dropbacks; dropbacks
include sacks and scrambles; kneels, spikes and two-point tries left out). Cells with under 200 plays shown as "-".
These are the targets for #115 area 9; they replace the estimates.

**Pass rate, all situations (down × yards to go)**
| Down | 1 | 2 | 3 | 4–6 | 7–10 | 11–15 | 16+ |
|---|---|---|---|---|---|---|---|
| 1st | 24% | 34% | 34% | 37% | 50% | 64% | 77% |
| 2nd | 30% | 37% | 43% | 53% | 69% | 80% | 83% |
| 3rd | 25% | 61% | 78% | 91% | 94% | 93% | 84% |
| 4th | 28% | 80% | 95% | 95% | 96% | - | - |

**Pass rate, neutral (win probability 20–80 %, quarters 1–3)**
| Down | 1 | 2 | 3 | 4–6 | 7–10 | 11–15 | 16+ |
|---|---|---|---|---|---|---|---|
| 1st | 21% | - | 31% | 33% | 49% | 64% | 76% |
| 2nd | 27% | 35% | 40% | 52% | 68% | 82% | 81% |
| 3rd | 24% | 62% | 80% | 93% | 97% | 95% | 84% |
| 4th | 25% | 79% | - | - | - | - | - |

**Neutral 1st and 2nd down by field zone:** open field 55 % pass · red zone 49 % · goal to go 42 % · backed up inside
own 10 44 %.

**Score and clock:** 4th quarter trailing by 9+ 81 % pass · trailing 1–8 71 % · tied 62 % · leading 1–8 46 % ·
leading 9+ 34 % · last two minutes of the first half 80 %.

**Formation and tempo, neutral early downs:** shotgun 61 %, no huddle 9 %.

Notes: 3rd-and-16+ drops to 84 % because teams give up and run (draws, screens count as passes). 1st-and-10 in
neutral is about even (49 %). Leading late runs ~66 % at 9+, inside #115's 65–75 % target.
