# Public charting rates (#141, first pass)

Source: FTN Data via nflverse (ftn_charting release, CC-BY-SA 4.0; credit "FTN Data via nflverse").
Files: research_data/ftn_charting/ftn_charting_2022–2026.csv (2026 is the season so far), downloaded 2026-12-03
with Rob's OK. FLA will be sold, so the competition tracking data on Kaggle (non-commercial only) is not used.
Script: `rates.py` in this folder (stdlib csv only). 169,257 charted plays (rows with no box count and no
rushers dropped: kicks and the like).

## League rates, 2022–2026 pooled
| Measure | Rate | Compare with our earlier sources |
|---|---|---|
| Dropbacks (any pass rusher charted) | 61.0 % of plays | |
| Motion (before or at the snap) | 48.5 % of plays; **37.3 % (2022) → 45.8 → 49.8 → 55.1 → 58.4 % (2026)** | NGS 2026 65 %, "known league ~62 %": FTN counts less, but the rise is clear |
| Play-action | 21.9 % of dropbacks (13.4 % of plays) | PFF 2024 ~25 % of dropbacks |
| RPO | 5.0 % of plays (3.6–6.0 % by year) | |
| Screen pass | 5.3 % of plays | |
| No huddle | 9.9 % | |
| Trick play | 0.7 % | |
| QB sneak | 0.9 % | |
| QB out of pocket | 11.5 % of plays | |
| Throw away | 2.2 % of plays (about 3.6 % of dropbacks) | |
| Interception-worthy pass | 2.1 % of plays | |
| Receiver drop | 2.0 % of plays | |
| QB-fault sack | 1.6 % of plays | |
| Catchable ball | 38.2 % of plays | |
| Contested ball | 7.9 % of plays | |

## Pass rush on dropbacks
- **Rushers:** 3: 3.9 % · **4: 70.0 %** · 5: 19.6 % · 6: 5.2 % · 7: 0.9 % · 8: 0.1 %. Five or more: about 25.8 %.
- **Blitzers** (FTN's count): 0: 71.8 % · 1: 20.8 % · 2: 6.3 % · 3: 1.0 % · 4: 0.1 %. Any blitzer: about 28 %
  (24.1 % in 2022 rising to 31.1 % in 2026). Our #139 target was 32–34 % (other source, other definition).

## Pre-snap structure (all plays)
- **Defenders in the box:** 4: 3.2 % · 5: 13.3 % · **6: 49.4 %** · 7: 26.0 % · 8: 6.1 % · 9: 1.0 %.
- **Offensive backfield at the snap:** 0 (empty): 7.4 % · **1: 74.6 %** · 2: 16.1 % · 3: 1.2 %.

## Read the ball was thrown to (dropbacks)
1: 47.3 % · 2: 10.5 % · CHK 12.4 % · DES 9.0 % · SD 9.8 % · 0: 8.4 %. **The codes aren't defined in the public
dictionary:** our reading (unverified) is 1 = first read, 2 = second, CHK = checkdown, DES = designed (screen or
single-read), SD = scramble drill, 0 = no throw. Treat as approximate until confirmed.

## What this data can't give
No down, distance, yards or result (that needs a join to play-by-play), and no timings (reaction times, trigger
depth, read speed): those come from published papers and public write-ups.

## Outcomes (charting joined to play-by-play)
Play-by-play: nflverse-data `pbp` release (repository licence CC-BY 4.0; credit nflverse), 2022–2026 csv.gz,
downloaded 2026-12-03 with Rob's OK. 162,079 runs and dropbacks (no two-point tries, kneels or spikes), **100 %
joined** to the charting on game and play id. EPA is nflverse's expected points added for the offence; success is
its success flag. **Raw splits, not causal:** play callers choose these by situation (play-action mostly on early
downs, blitzes on passing downs), so differences mix the tactic with when it's called. Script: `outcomes.py` in this folder.

| Split (dropbacks unless marked) | Plays | EPA a play | Success | Yards | Sack | Int |
|---|---|---|---|---|---|---|
| All dropbacks | 97,977 | +0.028 | 45.7 % | 6.22 | 6.6 % | 2.0 % |
| Play-action / not | 21,399 / 76,578 | **+0.096 / +0.010** | 49.4 / 44.6 % | 7.18 / 5.95 | 5.9 / 6.7 % | 1.7 / 2.1 % |
| Motion / not | 45,351 / 52,626 | +0.039 / +0.020 | 46.5 / 45.0 % | 6.29 / 6.16 | 6.2 / 6.9 % | 1.9 / 2.1 % |
| Screen / not | 8,615 / 89,362 | −0.044 / +0.035 | 41.3 / 46.1 % | 5.42 / 6.30 | 0.1 / 7.2 % | 0.6 / 2.1 % |
| Blitzers 0 / 1 / 2 / 3+ | 70,691 / 20,128 / 6,081 / 1,077 | +0.037 / +0.017 / −0.020 / −0.033 | 46.0 / 45.6 / 43.4 / 39.4 % | 6.27 / 6.21 / 5.79 / 5.39 | **5.9 / 7.8 / 9.8 / 8.4 %** | 2.0 / 1.8 / 2.0 / 2.4 % |
| Rushers 3 / 4 / 5 / 6 / 7 | 3,807 / 68,305 / 19,022 / 4,971 / 983 | +0.015 / +0.031 / +0.026 / −0.005 / +0.022 | 43.0 / 45.8 / 46.2 / 44.1 / 41.4 % | 6.19 / 6.24 / 6.30 / 5.71 / 5.46 | 5.8 / 6.1 / 7.6 / 9.6 / 7.2 % | |
| Empty backfield / not | 11,509 / 86,468 | +0.024 / +0.029 | 44.2 / 45.9 % | | 6.7 / 6.5 % | |
| 3rd down: short (1–3) / medium (4–6) / long (7+) | 4,846 / 7,544 / 14,361 | −0.046 / +0.024 / −0.082 | 52.8 / 45.8 / 30.9 % | | 7.4 / 9.5 / 10.4 % | |
| 3rd and long, blitz / no blitz | 4,629 / 9,732 | −0.089 / −0.079 | 32.9 / 29.9 % | | 12.5 / 9.4 % | |

**By read thrown** (codes as read above, unverified): first read 47 % of dropbacks, +0.235 EPA, 54 % success, 2.7 %
int; second read 10 %, +0.110, 48 %, 3.3 % int; checkdown 12 %, −0.031; designed 9 %, −0.020; scramble drill 9 %,
+0.018; "0" and blank are almost all sacks and no-throws.

**Runs** (64,102): −0.025 EPA, 42.8 % success, 4.27 yards. Motion / not: no difference (4.29 / 4.24 yards). RPO run
/ not: no difference. **Box count 5 / 6 / 7 / 8+: 4.99 / 4.55 / 4.13 / 3.40 yards a carry**, with EPA flat
(heavy boxes come in short yardage, where fewer yards still succeed).

**By down:** play-action's edge is largest on 1st down (+0.114 vs +0.040) and rare on 3rd (4 % of 3rd-down
dropbacks); motion's dropback edge is small on every down.

## What this means for our numbers (first read)
- Play-action is worth about +0.09 EPA a dropback and +1.2 yards league-wide (raw), mostly on early downs.
- Each extra blitzer raises the sack rate (about 6 → 8 → 10 %) and lowers offence EPA slightly; blitz doesn't help
  much on 3rd and long in EPA terms but adds sacks.
- Motion's raw passing edge is small (+0.02 EPA); on runs, none. Its value in our design should come through the
  defence's read (#130), not a flat bonus.
- Heavy boxes cost about 0.4–0.6 yards a carry for each extra defender.
- QBs throw to the first read about half the time; second-read throws gain less and are intercepted more.

## The read-thrown codes (#144, 2026-12-03)
No published definition found (the public data dictionary says only "read the ball was thrown"; web searches found
nothing). **Inferred from the data's own patterns, not confirmed by the publisher** (script `readcodes.py`; 98,354 charted dropbacks joined to
play-by-play):

| Code | Dropbacks | Completion | Air yards (mean) | Behind the line | Screen | Out of pocket | Sack | Scramble run | Throw-away | Meaning |
|---|---|---|---|---|---|---|---|---|---|---|
| 1 | 46,515 | 63.8 % | 10.7 | 4 % | 1 % | 7 % | 0 | 0 | 0.4 % | **first read** |
| 2 | 10,223 | 57.8 % | 10.8 | 4 % | 1 % | 11 % | 0 | 0 | 1.8 % | **second read** (or later) |
| CHK | 12,395 | 79.9 % | 0.6 | 34 % | 3 % | 8 % | 0 | 0 | 1.9 % | **checkdown** |
| DES | 8,961 | 86.0 % | −3.0 | 89 % | 87 % | 3 % | 0 | 0 | 2.3 % | **designed throw** (screens, quick RPO and pre-set throws; 13 % RPO) |
| SD | 9,293 | 28.4 % | 11.5 | 4 % | 0.5 % | 82 % | 3 % | 24 % | 16 % | **scramble drill** (off-schedule after leaving the pocket) |
| 0 | 8,276 | 1.4 % | — | — | 0 | 42 % | 58 % | 22 % | 12 % | **no read thrown** (sacks, scrambles, most throw-aways) |
| blank | 2,689 | as 0 | | | | | 50 % | 35 % | 8 % | not charted; treat as 0 |

The patterns fit each reading cleanly, and Rob approved these readings on 2026-12-03 (still an inference from the data; no publisher confirmation) (first and second reads downfield; checkdowns short and safe; designed throws
almost all screens behind the line; scramble drill out of the pocket with scrambles and throw-aways; 0 the sacks and
scrambles). **Read split of throws to a progression** (1, 2, CHK): 67 / 15 / 18 %; of all dropbacks, first read
47 %, second 10 %, checkdown 12 %, designed 9 %, scramble drill 9 %, no throw 11 %. PFF's 76 / 11 / 13 uses its own
definition; don't mix the two.

## Situation-adjusted effects (#143, 2026-12-03)
Script `situational.py` (stdlib only; `py -I situational.py <research_data folder>`). Regular season 2022–2026,
charting joined to play-by-play. **Method:** exact stratification. Each play goes in a situation cell; inside each
cell the tactic is compared with the same cell without it, and the cell differences are averaged, weighted by where
the tactic was actually used. Two cell sets:
- **S (situation):** down × distance (1–2, 3–6, 7–10, 11+) × field zone (own 20, own half, opponent half, red zone)
  × win probability (under 20 %, 20–80 %, over 80 %) × last two minutes of the half.
- **ST (situation and team):** down × distance × the team-season (the offence for offensive tactics, the defence for
  defensive ones), to strip out team quality.
Cells with fewer than 5 plays on either side are dropped ("kept" is the share of the tactic's plays used). ±2 SE is
on the EPA difference. **Still not causal:** callers also pick by the defence's look and the matchup, which no cell
holds.

| Effect | Raw EPA | Adjusted EPA (S / ST, ±2 SE) | Other adjusted differences | Reading |
|---|---|---|---|---|
| Play-action vs not (dropbacks) | +0.086 | **+0.039 / +0.048** (±0.02) | yards +0.95 / +1.21; success about 0; sacks **+1.2 / +0.7 points** (raw −0.8) | real edge, about half the raw; bigger plays, and slightly *more* sacks (longer to throw) |
| Motion (dropbacks) | +0.021 | +0.004 / −0.006 (±0.02) | sacks −0.3 points | no flat edge |
| Motion (runs) | −0.001 | +0.001 / +0.009 (±0.01) | yards +0.04 | no flat edge |
| Screen vs not | −0.079 | **−0.094 / −0.071** (±0.025) | sacks −6.6 points, picks −1.4 | below average, very safe (raw shape holds) |
| Blitzers 1 vs 0 | −0.018 | −0.028 / −0.024 (±0.02) | sacks **+1.8 points** | small cost to the offence, more sacks |
| Blitzers 2 vs 0 | −0.058 | −0.050 / −0.040 (±0.045) | sacks **+3.6 / +3.1** | |
| Blitzers 3+ vs 0 | −0.083 | −0.079 / (too thin) | sacks +1.8 | too few plays; direction only |
| Rushers 5 / 6 vs 4 | −0.004 / −0.040 | −0.016 / −0.041 (S) | sacks **+1.7 / +3.3** | as blitzers |
| Box 7 vs 6 (runs) | −0.017 | −0.030 / −0.027 (±0.015) | **yards −0.28 / −0.27**; success −2.5 points | |
| Box 8+ vs 6 (runs) | −0.017 | **−0.063 / −0.073** (±0.03) | **yards −0.53 / −0.56**; success −4.7 / −6.2 | raw yards (−1.16) mostly short yardage |
| Box 5 vs 6 (runs) | −0.007 | +0.014 (S; ST thin) | yards +0.37 (S) | |
| No huddle (dropbacks) | +0.006 | −0.011 (±0.03) | | nothing |
| Empty backfield (dropbacks) | −0.001 | +0.021 (±0.03) | | nothing clear |
| RPO run vs other runs | −0.004 | +0.007 / +0.018 (±0.02) | | nothing clear |
| Second read vs first | −0.120 | **−0.121 / −0.114** (±0.03) | success −5.5 points; picks **+0.6 points** | holds |
| Checkdown vs first read | −0.267 | **−0.260 / −0.269** (±0.02) | yards −3.1; picks −2.2 points | holds |

**What changes from #141's raw splits:** play-action's edge halves (+0.04–0.05, not +0.09) and its sacks go up, not
down; motion has no flat edge on passes or runs; box count costs about **0.3 yards a carry for the 7th defender and
about 0.55 for 8+** against 6 (raw 0.4–0.6 per defender overstated it); each blitzer adds about 1.5–2 sack points and
costs the offence about 0.02–0.03 EPA. Screens and reads hold as raw.

## Play-calling rates by situation (#147, 2026-12-03)
Script `calling.py` (stdlib only; `py -I calling.py <research_data folder>`). Regular season 2022–2026, charting
joined to play-by-play. Offensive calls are per offence; blitz, rushers and box per defence. Dropback rate counts
passes, sacks and scrambles. Rates pooled over five seasons (motion, blitz, shotgun and RPO rose over them; see #141).

| Situation | Dropback | Play-action (of dropbacks) | Screen (of dropbacks) | Motion | No huddle | Shotgun | Empty (of dropbacks) | RPO | Blitz (of dropbacks) | 5+ rushers | 8+ box | Box 5 or fewer |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **All** | 60 % | 22 % | 9 % | 48 % | 10 % | 68 % | 12 % | 5 % | 28 % | 26 % | 7.5 % | 17 % |
| 1st & 1–2 | 27 % | **52 %** | 2 % | 50 % | 12 % | 33 % | 5 % | 3 % | **55 %** | 73 % | **53 %** | 2 % |
| 1st & 3–6 | 35 % | 38 % | 7 % | 55 % | 10 % | 54 % | 7 % | 5 % | 33 % | 38 % | 22 % | 6 % |
| 1st & 7–10 | 50 % | 37 % | 10 % | 51 % | 10 % | 56 % | 8 % | 6 % | 25 % | 25 % | 8 % | 11 % |
| 1st & 11+ | 70 % | 18 % | **15 %** | 48 % | 1 % | 81 % | 15 % | 7 % | 17 % | 14 % | 3 % | 19 % |
| 2nd & 1–2 | 34 % | 31 % | 9 % | 45 % | **20 %** | 51 % | 7 % | 7 % | 32 % | 34 % | 15 % | 9 % |
| 2nd & 3–6 | 50 % | 32 % | 9 % | 50 % | 15 % | 60 % | 8 % | 6 % | 31 % | 30 % | 9 % | 12 % |
| 2nd & 7–10 | 69 % | 20 % | 10 % | 49 % | 8 % | 77 % | 12 % | 6 % | 27 % | 23 % | 4 % | 17 % |
| 2nd & 11+ | 82 % | 12 % | 11 % | 45 % | 8 % | 88 % | 15 % | 4 % | 20 % | 15 % | 2 % | 23 % |
| 3rd & 1–2 | 39 % | 23 % | 4 % | 47 % | 14 % | 57 % | 11 % | 6 % | 35 % | 35 % | 21 % | 9 % |
| 3rd & 3–6 | 87 % | 3 % | 3 % | 49 % | 8 % | 96 % | 15 % | 2 % | 31 % | 25 % | 3 % | 27 % |
| 3rd & 7–10 | 94 % | 1 % | 5 % | 42 % | 5 % | 98 % | 14 % | 1 % | **40 %** | 36 % | 2 % | 36 % |
| 3rd & 11+ | 90 % | 2 % | 14 % | 35 % | 5 % | 98 % | 22 % | 2 % | 20 % | 17 % | 1 % | **51 %** |
| 4th & 1–2 | 41 % | 22 % | 3 % | 47 % | 10 % | 44 % | 13 % | 3 % | 39 % | 42 % | 30 % | 8 % |
| 4th & 3+ | 95 % | 1–2 % | 1 % | 17–43 % | 7–9 % | 94 % | 17–25 % | 0 % | 22–32 % | 19–30 % | 2–4 % | 30–64 % |
| Red zone | 54 % | 21 % | 8 % | 51 % | 9 % | 65 % | 13 % | 5 % | 26 % | 28 % | 15 % | 14 % |
| Own 10 | 53 % | 17 % | 8 % | 45 % | 3 % | 62 % | 12 % | 5 % | 25 % | 23 % | 10 % | 15 % |
| Last 2 min of half | 77 % | 5 % | 5 % | 34 % | 16 % | 87 % | 12 % | 3 % | 21 % | 18 % | 5 % | 33 % |
| Tied | 58 % | 25 % | 10 % | 53 % | 7 % | 65 % | 12 % | 6 % | 29 % | 27 % | 8 % | 15 % |
| Down 9+ | 72 % | 16 % | 7 % | 40 % | 18 % | 78 % | 11 % | 5 % | 24 % | 21 % | 5 % | 22 % |
| Up 9+ | 48 % | 25 % | 11 % | 50 % | 5 % | 58 % | 11 % | 5 % | 31 % | 29 % | 11 % | 12 % |
| 4th qtr, down 9+ | 81 % | 9 % | 5 % | 30 % | **28 %** | 88 % | 11 % | 4 % | 21 % | 17 % | 3 % | 27 % |
| 4th qtr, up 9+ | 34 % | 28 % | 12 % | 49 % | 2 % | 47 % | 10 % | 5 % | 37 % | 37 % | 17 % | 8 % |

**How much teams differ** (team-seasons, 10th / median / 90th percentile; n = 160): dropback 55 / 60 / 66 % ·
play-action 16 / 22 / 27 % · screen 5 / 9 / 12 % · motion 33 / 50 / 66 % (partly the era rise) · no huddle 3 / 8 /
17 % · shotgun 54 / 67 / 82 % · empty 6 / 11 / 18 % · RPO 2 / 5 / 9 % · blitz 19 / 28 / 37 % · 5+ rushers 17 / 25 /
35 % · 8+ box 4 / 7 / 12 % · light box 10 / 16 / 23 %. With about 1,000 plays a team-season, sampling noise is about
±2 points on these, so most of the spread is real caller difference.
