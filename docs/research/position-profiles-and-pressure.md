# Position speed profiles and where pass-rush pressure comes from

Research notes, 2026-11-21. Every number has a source (listed at the bottom, keyed [S1]..).
Anything I worked out myself is marked **(derived)**. Anything that is a judgement, not a
published figure, is marked **(estimate)**. Gaps are stated as gaps. I did not fill them with guesses.

---

## Part A: speed (and weight) by position

### A1. Combine 40-yard dash, full prospect pool (MockDraftable) [S1]

MockDraftable keeps every combine and pro-day measurement it has, going back about 20 years. The
pool is **all draft prospects**, so it includes players who never made a roster. It is slower than
the population of NFL starters.

| Position | 40 mean (s) | 40 SD (s) | n (40) | Weight mean (lb) | Weight SD |
|---|---|---|---|---|---|
| QB | 4.818 | 0.179 | 412 | 221.2 | 11.3 |
| RB | 4.585 | 0.139 | 818 | 217.0 | 17.1 |
| WR | 4.497 | 0.219 | 1,087 | 200.8 | 15.2 |
| TE | 4.764 | 0.149 | 452 | 252.9 | 11.6 |
| OT | 5.250 | 0.188 | 538 | 315.6 | 13.8 |
| OG | 5.301 | 0.188 | 435 | 314.7 | 12.5 |
| C | 5.243 | 0.170 | 188 | 303.7 | 9.1 |
| DT | 5.100 | 0.172 | 513 | 306.0 | 15.8 |
| EDGE | 4.794 | 0.156 | 661 | 263.6 | 14.2 |
| OLB | 4.692 | 0.129 | 413 | 239.3 | 10.4 |
| ILB | 4.760 | 0.128 | 271 | 241.1 | 7.9 |
| CB | 4.492 | 0.096 | 805 | 192.5 | 9.0 |
| S | 4.560 | 0.106 | 581 | 206.2 | 9.2 |

(The WR SD of 0.219 is much wider than at other skill positions. The page may include some
outlier entries. Treat it with care.)

### A2. Combine 40 averages from other sources

**NFL.com, combine averages 2003–2026, and the fastest time ever recorded at each position [S2]**

| Group | Average | Fastest |
|---|---|---|
| WR | 4.52 | 4.21 (Xavier Worthy) |
| DB | 4.53 | 4.23 |
| RB | 4.59 | 4.24 (Chris Johnson) |
| LB | 4.71 | 4.38 |
| TE | 4.76 | 4.40 (Vernon Davis; Dorin Dickerson). Superseded in 2026 by Kenyon Sadiq, 4.39 at 241 lb [S5] |
| QB | 4.82 | 4.35 / 4.41 (RG3) |
| DL | 4.94 | 4.36 |
| OL | 5.26 | 4.71 (Terron Armstead) |
| CB / S | 4.50 / 4.57 | 4.23 / 4.29 |
| Edge-DE / DT | 4.83 / 5.11 | 4.36 / 4.67 |

The same NFL.com page gives two more figures:

- **Last five years:** DE 4.70, DT 5.05.
- **Players who went pro:** CBs 4.50, safeties 4.57.

**Wikipedia, combine players who went on to play at least 5 NFL games, 2000–2012 [S3]**

This is the closest public proxy for "NFL players" rather than "all prospects".

| Position | Avg 40 (s) |
|---|---|
| WR | 4.48 |
| CB | 4.48 |
| RB | 4.49 |
| FS | 4.53 |
| SS | 4.55 |
| OLB | 4.60 |
| TE | 4.70 |
| ILB | 4.76 |
| FB | 4.80 |
| DE | 4.80 |
| QB | 4.93 |
| DT | 5.06 |
| C | 5.30 |
| OT | 5.32 |
| OG | 5.37 |

**2026 combine averages [S4]**

The 2026 class was the fastest on record. Seven of the eight groups set their fastest-ever average.

| Group | Average 40 (s) |
|---|---|
| DB | 4.44 |
| WR | 4.44 |
| RB | 4.45 |
| LB | 4.55 |
| QB | 4.60 |
| TE | 4.63 |
| DL | 4.83 |
| OL | 5.10 |

### A3. Three speed tiers (estimate)

No source publishes combine averages split into elite starters, average starters and backups. The
table below is **(estimate)**. It is built from the A1 means and SDs and anchored on [S3] (players
who stuck in the league) and on named elite times.

- **Elite** is about the pool mean minus 1 SD (about the 85th percentile of prospects).
- **Average starter** is about the [S3] "played 5+ games" mean.
- **Backup/replacement** is about the full prospect-pool mean.

| Position | Elite (s) | Avg starter (s) | Backup (s) | Weight, typical (lb) [S1] |
|---|---|---|---|---|
| QB | ~4.64 | ~4.85 | ~4.90+ | 221 |
| RB | ~4.42 | ~4.49 | ~4.58 | 217 |
| WR | ~4.35 | ~4.48 | ~4.52 | 201 |
| TE | ~4.60 | ~4.70 | ~4.76 | 253 |
| OT | ~5.06 | ~5.25 | ~5.32 | 316 |
| OG / C | ~5.10 | ~5.30 | ~5.33 | 315 / 304 |
| DT | ~4.93 | ~5.06 | ~5.10 | 306 |
| EDGE (DE/OLB) | ~4.60 | ~4.70–4.80 | ~4.80 | 264 (DE-type), 239 (OLB-type) |
| Off-ball LB | ~4.56 | ~4.65–4.76 | ~4.76 | 241 |
| CB | ~4.40 | ~4.48 | ~4.50 | 192 |
| S | ~4.45 | ~4.54 | ~4.57 | 206 |

There is sourced support for the RB tiers. PFF grouped RBs from the last five seasons by their
pre-draft 40 [S6]:

| 40 band | Examples | YPC | 40+ yd carry rate |
|---|---|---|---|
| Sub-4.40 | Gibbs, J. Taylor, K. Walker | 4.6 | 0.78% |
| 4.40–4.49 | Barkley, McCaffrey, Bijan Robinson | 4.4 | 0.58% |
| 4.50–4.59 | Henry, Montgomery, Kamara, A. Jones | 4.3 | 0.36% |
| 4.60+ | Jacobs, K. Williams, Conner | 4.1 | 0.27% |

So elite starting RBs span 4.3x to 4.6x. Speed buys big-play rate: backs under 4.40 break 40-yard
runs more than twice as often as backs slower than 4.50. It does not guarantee a starting job.

**TE vs the defenders who cover them**

- **Combine pool means [S1]:** TE 4.76, ILB 4.76, OLB 4.69, S 4.56, CB 4.49.
  - An average TE equals an average inside LB.
  - An average TE is about 0.2 s slower than an average safety. That is roughly 1.5–2 yards over
    40 yards **(derived)**.
- **Players who stuck [S3]:** TE 4.70, ILB 4.76, OLB 4.60, FS 4.53, SS 4.55.
- **2026 class [S4]:** TE 4.63 vs LB 4.55.
- **Elite TE vs average defender (derived):** an elite-speed TE (~4.55–4.60; record 4.39 [S5]) is
  as fast as or faster than an average off-ball LB (4.65–4.76). He is still a little slower than an
  average safety (~4.54).

### A4. In-game top speed (NFL Next Gen Stats, mph)

NGS publishes top speed **only for ball carriers**: rushers, receivers, passers and returners.
Defenders appear only when they carry the ball on an interception or fumble return. **No public
source gives an average or typical in-game top speed by position.** Only position leaders and
individual plays are published. There are no tiers below.

**Season leaderboards (all positions, ball carriers) [S7]**

| Season | #1 | Other top-20 notes |
|---|---|---|
| 2025 | J. Taylor RB 22.38 | Gibbs RB 22.34; B. Thomas WR 22.13; T. Henderson RB 22.01; Barkley RB 21.87; Bijan RB 21.85. Defenders: N. Wright CB 21.66 (INT TD), Surtain CB 21.42. #20 = 21.38. No TE/QB/LB/S in the top 20. |
| 2024 | Turpin WR 22.36 | B. Thomas WR 22.15; Gibbs RB 22.03; Barkley RB 21.93; Henry RB 21.72; Dorsey CB 21.52 (KR). #20 = 21.46. No TE/QB/LB/S in the top 20. |
| 2023 | Metcalf WR 22.23 [S8] | Chase Brown RB 22.05; Hill WR 22.01; Achane RB 21.93; Henry RB 21.68; #10 = 21.54 |

**Top speed by position (single plays)**

| Position | mph | Player, play | Source |
|---|---|---|---|
| Fastest ever (CB) | 23.32 | Isaiah Rodgers | [S9] |
| Fastest ever (WR/KR) | 23.24 | Tyreek Hill, KR TD 2016 | [S9] |
| RB | 23.09 | Mostert, 2020 | [S9] |
| LB, NGS-era record | 22.48 | Payton Wilson (PIT) | [S9] |
| DB on an INT return | 22.07 | Surtain, 2021 | [S10] |
| S | 22.05 | McCourty, pick-six 2018 | [S11] |
| LB (2021 leader) | 21.05 | Mykal Walker, INT return | [S10] |
| LB TD (2018 leader) | 20.09 | Bobby Wagner, 98-yd pick-six | [S11] |
| QB | 21.42 | Mariota (scramble) | [S12] |
| QB TD (2018 leader) | 21.03 | Driskel | [S11] |
| QB (2021 leader) | 20.0 | Taysom Hill | [S10] |
| TE, 2018 TD leader | 21.44 | Vernon Davis | [S11] |
| TE, 2015 | 21.25 | Kelce. "Only time a TE cleared 20 mph" in weeks 2–5 of 2015; Gronkowski 19.90 | [S13] |
| TE, 2021 leader | 20.54 | Brock Wright | [S10] |
| TE, 2023 | 20.29 | Jonnu Smith | [S14] |
| TE, 2023 | 20.1 | Njoku | [S14] |
| TE, 2025 wk 1 | 20.27 | Bowers. "Fastest TE ball-carrier speed since Smith's 20.29" | [S14] |
| TE, 2024 | 19.58 / 19.70 | Bowers 19.58 was "2nd-fastest by a TE this season"; Kraft 19.70 | [S14] |
| DL (2018 / 2021 leader) | 18.16 / 18.41 | Linval Joseph / Rasheem Green | [S11], [S10] |
| OL (2018 / 2021 leader) | 12.97 / 12.4 | Decker / McDermott | [S11], [S10] |

What this shows:

- **Season leaders by position:** the fastest RB/WR reaches about 22.0–22.4 mph. The fastest TE
  reaches about 20.0–20.5 mph. In 2015, 2024 and 2025 no TE was clocked much above 20 mph all
  season.
  - The gap between the fastest TE and the fastest WR/RB is about 1.5–2 mph **(derived)**.
- **Fastest LB and DB:** the best LB and DB marks (21–22.5 mph) beat the best TE marks. These are
  return plays with long runways.
- **Missing data:** I could not find a sourced *average* LB or S game speed. Without it, "elite TE
  vs average LB/S" in mph cannot be sourced.
- **Mph to 40 time:** NGS tracked the 2026 combine 40s. Sadiq (TE, 4.39) and Gibbs (RB) peaked at
  23.24 mph [S5]. Devin Culp (TE, 4.47) peaked at 23.25 mph [S14].
  - Peak game speeds run about 1–2 mph below combine 40 peaks for the same player type
    **(derived; estimate)**.

---

## Part B: where pass-rush pressure comes from

### B1. PFF 2017: pressure and sack rates by rusher alignment [S15]

| Group | Rush snaps (n) | Pressure rate | Sack rate | Avg time to pressure |
|---|---|---|---|---|
| Edge | 42,547 | 12.02% | 1.83% | 2.43 s |
| Interior (non-nose) | 35,302 | 8.22% | 0.97% | 2.46 s |
| Nose (shaded on C) | 8,000 | 6.43% | 0.79% | 2.50 s |
| Off-ball LB / slot CB (blitzers) | 6,473 | 16.85% | 2.52% | 2.15 s |

Other figures from the same article:

- Pressure occurred on **35.5% of dropbacks**.
- EPA per play was -0.32 when the QB was pressured and +0.21 when he was clean.
- EPA by source of pressure:

| Pressure from | EPA per play |
|---|---|
| Edge only | -0.303 |
| Interior only | -0.178 |
| Blitzer only | -0.286 |
| Edge + interior together | -0.632 |

**Share of total pressures and sacks (derived from the table above: snaps × rate)**

PFF does not publish these shares. The snap counts are the n PFF lists beside each pressure rate.
They cover the off-ball LB/slot CB blitzers, so safeties and wide CBs who blitz are not included.

| Group | Share of rush snaps | Share of pressures | Share of sacks |
|---|---|---|---|
| Edge | 46% | **~53%** | **~58%** |
| Interior DL (non-nose + nose) | 47% | **~35%** (30 + 5) | **~30%** (25 + 5) |
| Blitzers (off-ball LB / slot CB) | 7% | **~11%** | **~12%** |

Rule of thumb from this **(derived)**:

- **Edge rushers:** about half of all pressures and nearly 60% of sacks.
- **Interior linemen:** about a third of pressures and about 30% of sacks.
- **Blitzers:** about 10–12% of both. They have the highest rate per rush but few snaps.

### B2. ESPN Pass Rush Win Rate (NGS tracking; a win = beating the block within 2.5 s)

**League averages**

| Measure | Value | Source |
|---|---|---|
| Edge (DE/OLB) PRWR, league average | 22% (2018, early season) | [S16] |
| "League-average PRWR edge rusher", 2018 | 16% | [S17] |
| DT PRWR, league average, 2019 | 10% | [S17] |
| All rushers, individual PRWR | close to 25% | [S16] |
| All blockers, individual PBWR | about 75% | [S16] |
| OT PBWR, league average, 2018 | 79% | [S16] |
| C PBWR, league average, 2019 | 91% | [S17] |
| Team PRWR per pass play | about 50% | [S16] |

Two notes on these averages:

- The two edge figures differ (22% vs 16%) because of qualifier and method differences.
- A fair summary is edge about 16–22% vs DT about 10%. **Edge rushers win roughly twice as often
  per rush as interior rushers.**

**Elite players**

| Season | Edge top 10 | DT top 10 |
|---|---|---|
| 2023 [S18] | 21–35% (Parsons 35%, Garrett 30%) | 13–20% (Donald, C. Jones 20%) |
| 2025 [S19] | 17–25% (Herbig 25%) | 10–20% (C. Jones 20%, next best 15%) |

**Double teams [S18]**

| Rusher type | Double-team rate |
|---|---|
| Top-10 DTs | 59–72% |
| Top-10 edges | 14–35% |

Footballguys says DTs are double-teamed "one-half to two-thirds of the time" [S20].

**Team PRWR, 2025 [S19]**

- Range: 29% to 46%.
- Mean: about 36.7% **(derived** from the team table by the fetch summary).
- Team PBWR: 54% to 74%, mean about 61.7% **(derived)**.

**Elite blockers' PBWR, 2025 [S19]**

| Blocker | Top-10 PBWR |
|---|---|
| OT | 94–96% |
| Interior OL | 96–98% |

### B3. Other pressure-rate figures

**The Analyst, 2020 [S21]**

- Edge pressure rate averages 15.9%. They are "by far and away the top pressure generators".
- Nose tackles pressure about two-thirds as often as edge rushers, which implies about 10.6%
  **(derived)**.
- This uses a different definition from PFF's, so do not mix the two.

### B4. Sacks and pressures allowed: tackles vs guards and centres

**Not found as a sourced share.** No public source I could reach splits league sacks or pressures
allowed by OT vs OG vs C. Directional statements only:

- Guards allow fewer pressures than tackles, because more pressure comes off the edge [S21].
- Centres have historically allowed fewer knockdowns than guards and tackles [S22].
- The ESPN PBWR averages point the same way: OT 79% (2018) vs C 91% (2019). The two are from
  different seasons.
- Applying the B1 edge share **(estimate)**: tackles plus edge-chipping TEs and backs probably face
  about 55% of pressures and sacks, and the interior OL about 35%. The remaining ~10% are blitz or
  unblocked pressures.
  - This is an inference from where the pressure comes from, not a measured blame split.

---

## Key numbers for the sim (summary)

| Item | Value | Basis |
|---|---|---|
| Combine 40, pool mean: TE / ILB / OLB / S / CB | 4.76 / 4.76 / 4.69 / 4.56 / 4.49 | [S1] |
| Combine 40, players who stuck: TE / ILB / OLB / FS / SS | 4.70 / 4.76 / 4.60 / 4.53 / 4.55 | [S3] |
| RB elite band vs slower starters | sub-4.40 to 4.49 vs 4.60+ | [S6] |
| In-game peak, season-best RB/WR | 22.0–22.4 mph | [S7] |
| In-game peak, season-best TE | 20.0–20.5 mph (21.25–21.44 in 2015/2018 outliers) | [S10], [S11], [S13], [S14] |
| Pressure share: edge / interior / blitzers | ~53% / ~35% / ~11% | derived from [S15] |
| Sack share: edge / interior / blitzers | ~58% / ~30% / ~12% | derived from [S15] |
| Pressure rate per rush: edge / interior / nose / blitzer | 12.0% / 8.2% / 6.4% / 16.9% | [S15] |
| PRWR league average: edge / DT | ~16–22% / ~10% | [S16], [S17] |
| PRWR elite (top 10): edge / DT | 17–35% / 10–20% | [S18], [S19] |
| DT double-team rate | ~50–70% | [S18], [S20] |

---

## Sources

- [S1] MockDraftable position pages. Each page gives the 40 and weight mean, SD and n for that
  position.
  - QB: https://www.mockdraftable.com/positions?position=QB
  - RB: https://www.mockdraftable.com/positions?position=RB
  - WR: https://www.mockdraftable.com/positions?position=WR
  - TE: https://www.mockdraftable.com/positions?position=TE
  - OT: https://www.mockdraftable.com/positions?position=OT
  - OG: https://www.mockdraftable.com/positions?position=OG
  - C: https://www.mockdraftable.com/positions?position=OC
  - DT: https://www.mockdraftable.com/positions?position=DT
  - EDGE: https://www.mockdraftable.com/positions?position=EDGE
  - OLB: https://www.mockdraftable.com/positions?position=OLB
  - ILB: https://www.mockdraftable.com/positions?position=ILB
  - CB: https://www.mockdraftable.com/positions?position=CB
  - S: https://www.mockdraftable.com/positions?position=S
- [S2] NFL.com, "2026 NFL Combine: best and average 40-yard dash times by position". Average and
  fastest by group; CB/S and DE/DT splits.
  https://www.nfl.com/news/2026-nfl-combine-best-and-average-40-yard-dash-times-by-position
- [S3] Wikipedia, "40-yard dash". Average times of combine players who played 5+ NFL games,
  2000–2012. https://en.wikipedia.org/wiki/40-yard_dash
- [S4] The Big Lead, 2026 combine. Position-group averages; seven groups set record fastest
  averages. https://www.thebiglead.com/2026-draft-combine-stuns-nfl-historic-40-yard-dash-times/
- [S5] SI, Kenyon Sadiq combine. 4.39 official TE record at 241 lb; 23.24 mph peak per NGS.
  https://www.si.com/college/oregon/football/craziest-statistics-kenyon-sadiq-historic-nfl-combine-performance-40-yard-dash-record
- [S6] PFF, "40-yard dash vs football production: do faster running backs deliver more?". RB 40
  bands vs YPC and big-run rate.
  https://pff.com/news/40-yard-dash-vs-football-production-do-faster-running-backs-deliver-more
- [S7] NFL Next Gen Stats, Fastest Ball Carriers, 2024 and 2025 regular-season top 20 (read in a
  browser).
  - 2024: https://nextgenstats.nfl.com/stats/top-plays/fastest-ball-carriers/2024/REG/all
  - 2025: https://nextgenstats.nfl.com/stats/top-plays/fastest-ball-carriers/2025/REG/all
- [S8] Fox Sports, fastest NFL players of 2023. Top 10 ball-carrier speeds.
  https://www.foxsports.com/stories/nfl/fastest-nfl-players-2023-season
- [S9] Still Curtain, Payton Wilson. 22.48 mph, the fastest LB in the NGS era; Isaiah Rodgers
  23.32; Hill 23.24; Mostert 23.09.
  https://stillcurtain.com/tracking-data-shows-pittsburgh-steelers-payton-wilson-isn-t-just-the-nfl-s-fastest-linebacker-01k6bdfxzdr5
- [S10] ESPN, ranking Kyler Murray's scramble, Jonathan Taylor's top speed and other 2021
  highlights. Fastest speed by position, 2021.
  https://global.espn.com/nfl/story/_/id/33057434/ranking-kyler-murray-scramble-jonathan-taylor-top-speed-other-amazing-nfl-highlights
- [S11] ESPN NFL Nation, ranking the NFL's fastest runs of 2018. Fastest TD speed by position,
  2018. https://global.espn.com/blog/nflnation/post/_/id/291303/watch-ranking-the-nfls-fastest-runs-longest-bombs-more-of-2018
- [S12] NFL.com, "Next Gen Stats: Marcus Mariota is NFL's fastest QB". 21.42 mph scramble.
  https://nfl.com/news/next-gen-stats-marcus-mariota-is-nfl-s-fastest-qb-0ap3000000531869
- [S13] Chiefs.com, "Is Travis Kelce the fastest tight end in the NFL?" (Oct 2015). Kelce 21.25
  mph; only TE over 20 mph with the ball weeks 2–5 of 2015.
  https://www.chiefs.com/news/is-travis-kelce-the-fastest-tight-end-in-the-nfl-16122382
- [S14] Next Gen Stats and analyst posts on X, and the Browns video. TE game speeds and Culp's
  combine peak speed.
  - Bowers 19.58: https://x.com/NextGenStats/status/1843029420489228412
  - Kraft 19.70: https://x.com/NextGenStats/status/1843054571066937730
  - Bowers 20.27 and J. Smith 20.29: https://x.com/Ihartitz/status/1965068610574946588
  - Njoku 20.1: https://www.clevelandbrowns.com/video/next-gen-stats-david-njoku-reaches-20-1-mph-on-43-yard-gain-vs-jets
  - Culp 23.25 (combine 40): https://twitter.com/NextGenStats/status/1763748066929123695
- [S15] PFF, "Edge vs interior: which pass-rusher reigns supreme?" (2017 data). Pressure, sack and
  FF rates; n; time to pressure; EPA.
  https://www.pff.com/news/pro-edge-vs-interior-which-pass-rusher-reigns-supreme
- [S16] ESPN, "We created better pass-rusher and pass-blocker stats: how they work". PRWR/PBWR
  definition (2.5 s), edge average 22%, OT 79%, individual averages about 25% / about 75%.
  https://global.espn.com/nfl/story/_/id/24892208/creating-better-nfl-pass-blocking-pass-rushing-stats-analytics-explainer-faq-how-work
- [S17] ESPN, "Trench trends" (2019). DT league average 10%; edge average 16% (2018); C PBWR 91%.
  https://global.espn.com/nfl/story/_/id/27690951/trench-trends-barrett-breakout-no-sack-denver-porous-carolina-line
- [S18] ESPN, 2023 win-rate rankings. Top-10 edge and DT PRWR, with double-team rates.
  https://global.espn.com/nfl/story/_/id/38356170/2023-nfl-pass-rush-run-stop-blocking-win-rate-rankings-top-players-teams
- [S19] ESPN, 2025 win-rate rankings. Top-10 edge/DT PRWR, OT/IOL PBWR, team PRWR/PBWR.
  https://africa.espn.com/nfl/story/_/id/46138675/2025-nfl-win-rates-top-teams-players-rankings-pass-run-block
- [S20] Footballguys, "Reading the Defense: Week 5" (2025). DTs are double-teamed one-half to
  two-thirds of the time. https://www.footballguys.com/article/2025-reading-the-defense-week-05
- [S21] The Analyst, measuring pressure and pass blocking (2020 data). Edge pressure rate average
  15.9%; nose about 2/3 of edge; guards allow fewer pressures than tackles.
  https://theanalyst.com/articles/measuring-the-best-at-pressuring-the-quarterback-and-pass-blocking-in-the-nfl
- [S22] PFF, "The longest sack- and knockdown-free pass-blocking streaks of the PFF era". Centres
  have historically allowed fewer knockdowns. https://www.pff.com/news/nfl-longest-sack-free-streaks/
