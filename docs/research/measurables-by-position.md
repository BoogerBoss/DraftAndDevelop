# Combine measurables by position (non-speed)

Research notes, 2026-11-29, for #57's Q4 research pass (`docs/design/proposals/57-rating-ranges.md`). Same style as
`position-profiles-and-pressure.md` Part A: every number has a source ([M1].. at the bottom). Anything I worked out
myself is **(derived)**; judgement calls are **(estimate)**; gaps are stated as gaps. Player names and years are
research notes only (the game uses no real names).

## How the numbers were built

- **Pool mean / SD (MockDraftable) [M1]:** every combine and pro-day result MockDraftable holds, about 20 years. It
  includes undrafted players and pro days (hand-timed). It is the only source here with the **10-yard split**.
- **Pool mean / SD (combine only) [M2]:** the nflverse combine file (scraped from Pro Football Reference), combine
  invitees 2000–2026, 8,504 rows once 2021 is removed. **2021 is excluded throughout**: there was no combine that year,
  so its rows are pro-day numbers (it also holds clear errors, such as a 194 lb "OL" with a 6.77 3-cone).
- **Typical drafted starter (derived):** the mean of players drafted in **rounds 1–3** [M2]. No public source tags
  combine results by "became a starter", so rounds 1–3 is the proxy. Check: for the 40 the same proxy gives CB 4.45,
  RB 4.49, TE 4.69, OL 5.17, matching #57's speed anchors (CB 4.45, RB 4.50, TE 4.70, OL 5.15).
- **Elite (derived):** the 97.5th percentile of the combine pool at the position [M2] (2.5th for timed drills), i.e.
  the best ~2.5 %. Same definition as #57's speed table. For the 10-yard split it is MockDraftable mean − 1.96 SD
  (normal assumption).
- **Best recorded:** best official combine mark 2006–2026 [M2] (the NFL counts records from 2006, when official
  electronic tracking began [M4]). Older marks are listed separately; early-2000s shuttle and 3-cone times are shaky.
- **Groups:** OL = OT + OG + C. DT = DT only. Edge = DE + EDGE labels (pre-2018 3-4 rush OLBs sit in LB, so Edge is a
  little slow and LB a little heavy/strong). LB = ILB + OLB + LB. S = S + SAF. **DL (all)** = DT + DE + EDGE + DL.
  The game's DL group also covers 4-3 ends, so for the mapping I used **DL = 0.7 × DT + 0.3 × Edge (derived)**, the
  same blend that gives #57's DL speed of 4.95.
- **FB:** only 3 fullbacks in rounds 1–3 since 2000, so the FB "typical" is the pool mean plus the average
  pool-to-drafted gap of the other groups **(estimate)**.

---

## 1. 10-yard split (acceleration), seconds, lower is better

No combine-only database with splits by position; MockDraftable [M1] is the source (combine + pro day, hand-timed pro
days included). Typical starter = pool − 0.02 s **(estimate)**: drafted rounds 1–3 run the 40 about 0.04–0.08 s faster
than the pool, and the 10-yard split is about 35 % of the 40.

| Group | Pool mean | SD | n | Typical starter (est.) | Elite (mean − 1.96 SD) |
|---|---|---|---|---|---|
| QB | 1.657 | 0.074 | 102 | 1.64 | 1.51 |
| RB | 1.581 | 0.060 | 275 | 1.56 | 1.46 |
| FB | 1.675 | 0.065 | **16** | 1.66 | 1.55 |
| WR | 1.558 | 0.050 | 531 | 1.54 | 1.46 |
| TE | 1.634 | 0.063 | 154 | 1.61 | 1.51 |
| OT | 1.789 | 0.069 | 152 | 1.77 | 1.65 |
| OG | 1.809 | 0.067 | 121 | 1.79 | 1.68 |
| C | 1.793 | 0.063 | **52** | 1.77 | 1.67 |
| **OL** | 1.794 | 0.066 | 403 | 1.77 | 1.66 |
| DT | 1.751 | 0.065 | 176 | 1.73 | 1.62 |
| DL (MockDraftable "DL": DT + DE) | 1.708 | 0.080 | 390 | 1.69 | 1.55 |
| Edge | 1.646 | 0.055 | 264 | 1.63 | 1.54 |
| ILB | 1.642 | 0.063 | 72 | 1.62 | 1.52 |
| OLB | 1.621 | 0.062 | 104 | 1.60 | 1.50 |
| **LB** | 1.613 | 0.060 | 267 | 1.59 | 1.50 |
| CB | 1.552 | 0.049 | 278 | 1.53 | 1.46 |
| S | 1.570 | 0.054 | 167 | 1.55 | 1.46 |

**Best recorded (shaky; no official list by position):**
- Overall: RB Chris Johnson **1.40** (2008) [M5][M6]; WR Malcolm Mitchell 1.43 (2016) (one source, [M6]).
- DT: Aaron Donald **1.59** (2014) (one source, [M7]); Calijah Kancey 1.64 (2023, about the 98th percentile per PFF [M8]).
- Edge: James Pearce Jr. 1.56 (2025, best DE that year) [M6].
- OL, QB, TE, LB, CB, S all-time bests: **gap**. Recent class bests: DT 1.66 (2026), OL ~1.71 (2026) [M9].

Flags: the split is not an official combine record event, many sites publish it inconsistently, and pro-day splits
are hand-timed (fast). Small n for FB and C. Treat elite figures as ±0.02 s.

---

## 2. 3-cone drill (agility), seconds, lower is better

| Group | MockDraftable mean / SD (n) [M1] | Combine mean / SD (n) [M2] | Rounds 1–3 mean (n) | Elite (2.5th pct) | Best, combine 2006+ |
|---|---|---|---|---|---|
| QB | 7.110 / 0.195 (161) | 7.15 / 0.24 (321) | 7.07 (75) | 6.75 | 6.55 Jordan Lynch 2014 |
| RB | 7.075 / 0.210 (229) | 7.06 / 0.20 (348) | 6.97 (78) | 6.69 | 6.50 Chris Rainey 2012; 6.57 Christian McCaffrey 2017 |
| FB | 7.275 / 0.248 (**17**) | 7.30 / 0.28 (89) | ~7.24 (est.) | 6.81 | 6.73 Drake Dunsmore 2012 |
| WR | 6.960 / 0.209 (558) | 6.98 / 0.21 (663) | 6.93 (155) | 6.59 | 6.42 Jeff Maehl 2011 (overall record [M4]) |
| TE | 7.174 / 0.220 (193) | 7.18 / 0.22 (289) | 7.11 (76) | 6.81 | 6.72 Dennis Pitta 2010 |
| OT | 7.797 / 0.314 (201) | 7.85 / 0.30 (400) | 7.76 (144) | 7.31 | 7.06 Lydon Murtha 2009 |
| OG | 7.821 / 0.270 (144) | 7.90 / 0.33 (334) | 7.74 (73) | 7.37 | 7.21 Mike Gibson 2008 |
| C | 7.771 / 0.291 (63) | 7.71 / 0.26 (150) | 7.65 (33) | 7.29 | 7.16 Tanor Bortolini 2024 |
| **OL** | 7.800 / 0.292 (501) | 7.84 / 0.31 (924) | 7.75 (267) | 7.31 | 7.06 Murtha 2009 |
| DT | 7.666 / 0.298 (174) | 7.70 / 0.28 (346) | 7.66 (123) | 7.19 | 7.07 Fletcher Cox 2012 |
| DL (all) | 7.458 / 0.340 (454) | 7.50 / 0.34 (787) | 7.43 (286) | 6.90 | 6.73 Aidan Hutchinson 2022 (DE) |
| Edge | 7.228 / 0.230 (265) | 7.31 / 0.26 (392) | 7.23 (146) | 6.88 | 6.73 Hutchinson 2022 |
| ILB / OLB | 7.151 / 7.118 | 7.17 / 7.13 | 7.17 / 7.06 | 6.75 / 6.70 | — |
| **LB** | 7.123 / 0.216 (270) | 7.14 / 0.22 (521) | 7.09 (162) | 6.73 | 6.64 Tyler Starr 2014; Dorian O'Daniel 2018 |
| CB | 6.940 / 0.197 (270) | 6.94 / 0.21 (447) | 6.89 (166) | 6.55 | **6.28** Jordan Thomas 2018 (some lists omit it [M5]) |
| S | 6.989 / 0.212 (162) | 7.00 / 0.22 (323) | 6.91 (73) | 6.58 | 6.47 Daniel Sorensen 2014 |

Pre-2006 (shaky): CB Sedrick Curry 6.34 (2000), ILB Ben Taylor 6.56 (2002), DT Chris Hovan 6.85 (2000, implausible
for 305 lb; treat as suspect). Many top prospects skip the 3-cone, so drafted-player n is smaller than for jumps.

---

## 3. 20-yard short shuttle (change of direction), seconds, lower is better

| Group | MockDraftable mean / SD (n) | Combine mean / SD (n) | Rounds 1–3 mean (n) | Elite (2.5th pct) | Best, combine 2006+ |
|---|---|---|---|---|---|
| QB | 4.339 / 0.167 (358) | 4.33 / 0.17 (327) | 4.28 (76) | 4.05 | 3.98 Brett Hundley 2015 |
| RB | 4.291 / 0.163 (534) | 4.27 / 0.15 (367) | 4.24 (85) | 4.02 | 3.93 Chris Rainey 2012 |
| FB | 4.381 / 0.176 (95) | 4.38 / 0.17 (89) | ~4.33 (est.) | 4.05 | 4.03 Drake Dunsmore 2012 |
| WR | 4.233 / 0.152 (779) | 4.23 / 0.15 (684) | 4.20 (164) | 3.94 | 3.81 Brandin Cooks 2014 |
| TE | 4.376 / 0.162 (366) | 4.36 / 0.15 (296) | 4.32 (78) | 4.09 | 4.01 Tony Scheffler 2006 |
| OT | 4.752 / 0.189 (435) | 4.75 / 0.19 (407) | 4.69 (147) | 4.40 | 4.33 Jake Fisher 2015 |
| OG | 4.781 / 0.206 (354) | 4.78 / 0.21 (345) | 4.69 (78) | 4.42 | 4.40 Charles Leno 2014; Dominick Puni 2024 |
| C | 4.661 / 0.181 (170) | 4.64 / 0.17 (155) | 4.62 (34) | 4.29 | **4.14** Jason Kelce 2011 (280 lb) |
| **OL** | 4.748 / 0.197 (1061) | 4.75 / 0.20 (948) | 4.69 (276) | 4.40 | 4.14 Kelce 2011 |
| DT | 4.645 / 0.192 (406) | 4.65 / 0.18 (359) | 4.64 (127) | 4.27 | 4.12 Turk McBride 2007 |
| DL (all) | 4.537 / 0.235 (923) | 4.53 / 0.22 (810) | 4.50 (291) | 4.13 | 4.00 Alex McCalister 2016 (DE) |
| Edge | 4.424 / 0.211 (506) | 4.42 / 0.17 (400) | 4.38 (147) | 4.08 | 4.00 McCalister 2016 |
| ILB / OLB | 4.316 / 4.294 | 4.30 / 4.29 | 4.26 / 4.24 | 4.00 / 3.98 | — |
| **LB** | 4.305 / 0.152 (627) | 4.29 / 0.15 (537) | 4.25 (165) | 4.00 | 3.96 A.J. Hawk 2006; Jordan Tripp 2014 |
| CB | 4.172 / 0.150 (541) | 4.16 / 0.15 (469) | 4.12 (173) | 3.89 | 3.82 Bobby McCain 2015 |
| S | 4.219 / 0.151 (381) | 4.21 / 0.15 (328) | 4.15 (70) | 3.90 | 3.81 Jason Allen 2006 (listed as CB elsewhere) |

Pre-2006 (shaky): WR Kevin Kasper **3.73** (2001, still cited as the all-time mark [M4]), CB Dunta Robinson 3.75
(2004), RB Dante' Hall 3.82 (2000), QB Randy Fasani 3.87 (2002), OG Evan Mathis 4.16 (2005), DE David Pollack 3.90 (2005).

---

## 4. Vertical jump (jumping reach), inches, higher is better

| Group | MockDraftable mean / SD (n) | Combine mean / SD (n) | Rounds 1–3 mean (n) | Elite (97.5th) | Best, combine 2006+ |
|---|---|---|---|---|---|
| QB | 31.5 / 3.27 (386) | 31.4 / 3.33 (350) | 32.2 (85) | 37.5 | 43.5 Taylen Green 2026; 40.5 Anthony Richardson 2023 |
| RB | 34.4 / 3.11 (788) | 34.5 / 3.05 (594) | 35.6 (140) | 41.0 | 43.0 Christine Michael 2013 |
| FB | 32.8 / 2.91 (109) | 32.8 / 3.17 (100) | ~33.7 (est.) | 40.0 | 41.0 Zach Zenner 2015 |
| WR | 35.6 / 3.10 (1049) | 35.5 / 3.15 (950) | 36.6 (241) | 41.5 | 45.0 Chris Conley 2015 |
| TE | 33.2 / 3.28 (428) | 33.4 / 3.28 (365) | 34.6 (93) | 39.5 | **45.5** Eli Stowers 2026 (TE record [M10]) |
| OT | 28.3 / 3.16 (506) | 28.4 / 3.25 (484) | 29.2 (173) | 35.0 | 38.5 Garret Greenfield 2024 |
| OG | 27.8 / 3.11 (401) | 27.8 / 3.17 (386) | 28.5 (84) | 34.0 | 35.5 Travis Bright 2009; Mason McCormick 2024 |
| C | 28.3 / 3.17 (182) | 28.4 / 3.11 (166) | 28.8 (35) | 34.0 | 36.5 Beaux Limmer 2024 |
| **OL** | 28.2 / 3.17 (1219) | 28.2 / 3.20 (1087) | 29.0 (311) | 34.5 | 38.5 Greenfield 2024 |
| DT | 29.4 / 3.01 (473) | 29.4 / 3.05 (444) | 29.6 (153) | 35.0 | 37.0 Al Woods 2010 |
| DL (all) | 31.2 / 3.63 (1078) | 31.5 / 3.72 (1038) | 32.0 (367) | 39.0 | 42.0 Mark Anderson 2006; Alvin Dupree 2015 |
| Edge | 33.4 / 3.27 (624) | 33.4 / 3.28 (532) | 34.0 (193) | 40.0 | 42.0 Anderson 2006; Dupree 2015 |
| ILB / OLB | 33.3 / 34.4 | 33.2 / 34.5 | 34.0 / 35.7 | 39.0 / 41.5 | ILB 40.5 Benardrick McKinney 2015 |
| **LB** | 34.2 / 3.33 (784) | 34.2 / 3.30 (696) | 35.3 (211) | 41.0 | 43.5 Alex Styles 2026 |
| CB | 36.2 / 2.91 (724) | 36.2 / 2.87 (680) | 36.8 (241) | 42.0 | 45.0 Donald Washington 2009 (overall record since 2006, tied with Conley [M4]) |
| S | 35.7 / 2.96 (537) | 35.7 / 2.98 (485) | 36.8 (118) | 41.5 | 44.0 Obi Melifonwu 2017; Juan Thornhill 2019 |

Pre-2006: S Gerald Sensabaugh **46** (2005, the all-time mark [M4]); OLB Cameron Wake 45.5 (2005); WR Chris Chambers
45 (2001). 2021 pro day (excluded): WR Josh Imatorbhebhe 46.5.

**Height and arms:** the vertical is measured from standing reach, so it is already net of height. A player's catch
or block height is standing reach (about height + arm length × 0.7 **(estimate)**) plus his vertical. Linemen are the
tallest and longest-armed but jump least; corners are short but jump most. Typical arm lengths [M1]: OT 34.1, OL 33.5,
Edge 33.4, DT 33.2, TE 32.9, LB 32.2, QB 31.9, WR 31.8, S 31.7, CB 31.4, RB 30.9 in.

---

## 5. Broad jump (jumping reach / lower-body power), inches, higher is better

| Group | MockDraftable mean / SD (n) | Combine mean / SD (n) | Rounds 1–3 mean (n) | Elite (97.5th) | Best, combine 2006+ |
|---|---|---|---|---|---|
| QB | 111.3 / 6.91 (380) | 111.3 / 7.01 (352) | 113.7 (84) | 126 | 134 Taylen Green 2026 |
| RB | 117.9 / 6.05 (750) | 118.8 / 5.60 (581) | 121.6 (132) | 130 | 135 Daniel Lasco 2016 |
| FB | 113.0 / 5.70 (108) | 113.2 / 5.73 (100) | ~115.3 (est.) | 123 | 134 Carl Stewart 2008 |
| WR | 121.5 / 6.83 (1006) | 121.5 / 5.90 (923) | 123.6 (238) | 134 | 141 Emanuel Hall 2019 |
| TE | 115.7 / 6.29 (421) | 115.9 / 6.27 (356) | 118.9 (90) | 129 | 135 Eli Stowers 2026 |
| OT | 103.4 / 6.97 (484) | 103.6 / 6.88 (472) | 105.6 (169) | 115 | 121 Kolton Miller 2018 |
| OG | 101.4 / 6.72 (388) | 101.6 / 6.83 (379) | 103.8 (84) | 114 | 120 Cole Strange 2022 |
| C | 102.3 / 6.25 (182) | 102.7 / 6.32 (167) | 103.5 (36) | 114 | 118 Zach Tom 2022; Parker Brailsford 2026 |
| **OL** | 102.9 / 6.84 (1185) | 102.9 / 6.86 (1069) | 105.1 (309) | 115 | 121 Miller 2018; Tristan Wirfs 2020 |
| DT | 105.6 / 5.94 (445) | 105.5 / 6.05 (426) | 106.3 (146) | 116 | 124 Tyrion Ingram-Dawkins 2025; 123 Jordan Davis 2022 (341 lb) |
| DL (all) | 110.6 / 8.31 (1038) | 111.4 / 8.18 (1009) | 113.1 (355) | 128 | 138 Alvin Dupree 2015 (DE) |
| Edge | 116.3 / 6.62 (614) | 116.1 / 6.52 (524) | 118.3 (189) | 129 | 138 Dupree 2015 |
| ILB / OLB | 114.7 / 117.5 | 114.8 / 117.6 | 115.2 / 120.7 | 124 / 131 | — |
| **LB** | 117.2 / 7.28 (780) | 117.5 / 6.22 (707) | 119.8 (212) | 130 | 139 Jamie Collins 2013 |
| CB | 122.5 / 5.76 (719) | 122.5 / 5.63 (673) | 124.3 (249) | 134 | **147** Byron Jones 2015 (all-time record [M4]) |
| S | 120.9 / 5.91 (520) | 121.0 / 6.00 (481) | 123.1 (116) | 133 | 146 Tyler Owens 2024 |

Pre-2006: RB Justin Fargas 137 (2003).

---

## 6. Bench press, reps at 225 lb (strength), higher is better

| Group | MockDraftable mean / SD (n) | Combine mean / SD (n) | Rounds 1–3 mean (n) | Elite (97.5th) | Best, combine 2006+ |
|---|---|---|---|---|---|
| QB | 18.7 / 3.84 (**18**) | 19.2 / 4.13 (**19**) | — (4) | (26) | 26 Jason Boltus 2009 |
| RB | 19.9 / 4.73 (676) | 19.5 / 4.52 (496) | 20.6 (116) | 29 | 34 Alex Barnes 2019 |
| FB | 22.7 / 5.04 (104) | 23.0 / 5.30 (98) | ~24 (est.) | 35 | 36 Tommy Bohanon 2013 |
| WR | 14.8 / 4.25 (562) | 14.8 / 4.16 (510) | 16.1 (129) | 23 | 27 Brooks Foster 2009; Greg Little 2011 |
| TE | 20.3 / 4.34 (378) | 20.4 / 4.37 (334) | 21.9 (91) | 31 | 35 Orson Charles 2012; Joe Don Duncan 2014 |
| OT | 24.5 / 4.92 (450) | 24.4 / 4.82 (395) | 25.3 (145) | 34 | 38 Russell Okung 2010 |
| OG | 25.7 / 5.30 (370) | 25.6 / 5.44 (323) | 27.9 (71) | 36 | 45 Mitch Petrus 2010 |
| C | 26.1 / 5.23 (183) | 26.1 / 4.90 (146) | 25.5 (38) | 36 | 41 David Molk 2012 |
| **OL** | 25.2 / 5.14 (1084) | 25.2 / 5.12 (923) | 26.0 (276) | 36 | 45 Petrus 2010; 44 Netane Muti 2020 |
| DT | 27.4 / 5.60 (433) | 27.5 / 5.27 (399) | 28.9 (143) | 39 | **49** Stephen Paea 2011 (official record [M4]) |
| DL (all) | 25.4 / 5.45 (990) | 25.4 / 5.23 (944) | 26.6 (323) | 36 | 49 Paea 2011 |
| Edge | 23.5 / 4.73 (560) | 23.7 / 4.68 (480) | 24.5 (157) | 34 | 45 Mike Kudla 2006 |
| ILB / OLB | 22.1 / 22.2 | 22.4 / 22.6 | 23.3 / 22.9 | 33 / 32 | — |
| **LB** | 21.9 / 4.59 (731) | 22.2 / 4.55 (640) | 22.9 (191) | 32 | 41 Terna Nande 2006 |
| CB | 14.5 / 4.11 (613) | 14.5 / 3.96 (585) | 15.2 (213) | 23 | 27 Chris Houston 2007 |
| S | 16.9 / 4.11 (497) | 16.9 / 4.16 (446) | 17.0 (110) | 25 | 29 Jamarca Sanford 2009 |

Pre-2006: DT Justin Ernest **51** (1999, before the official era [M4]); DT Leif Larsen 45 (2000); S Adam Archuleta 31 (2001).
Flags: **QBs essentially don't bench** (n = 19); the QB row is meaningless. Bench reps at a fixed 225 lb are muscular
endurance, favour short arms and heavy bodies, and are skipped by many top prospects; drafted rounds 1–3 bench only
about 1 rep more than the pool. Sierer et al. (2008) found the bench separated drafted from undrafted **linemen** but
not skill players [M3].

---

## 7. Cross-checks and source quality

- MockDraftable and the combine-only file agree on every mean within about 0.05 s / 0.5 in / 0.5 rep, so pro-day
  inclusion barely moves the means. MockDraftable SDs run slightly wider for jumps (pro days).
- Drafted vs undrafted: Sierer et al. (2008, 2004–05 combines, n ≈ 321) found drafted skill players better on the 40,
  vertical, shuttle and 3-cone, and drafted linemen better on the 40, bench and 3-cone [M3]. That matches the rounds
  1–3 gaps above (skill positions +1 to +1.5 in vertical, ~0.05 s shuttle; linemen +1 to +2 bench reps).
- RAS [M11] scores each test as a **percentile within the position** (5.0 = average, 9.5 ≈ 95th percentile). It
  publishes no cut-off tables by position that I could reach, so "elite" here is computed directly (97.5th pct).
- Pro Football Reference's own combine pages block automated access (bot check); the nflverse copy of the same data
  was used instead.
- Shaky: all 10-yard split bests; FB rows (n 16–109, almost no drafted FBs); QB bench; anything 2000–2005 in timed
  drills; Edge/LB split before 2018 (rush OLBs labelled OLB).

---

## Mapping proposal

Method, as for speed: one linear scale per measurable, pinned at **CB** (or the top skill group) and **OL**, the two
ends of the position spread, so today's `positions.json` centres line up with the rounds 1–3 typical. Residual =
today's centre minus what the scale gives for that position's typical measurable. DL uses the 0.7 DT + 0.3 Edge blend.

### Acceleration ← 10-yard split. Fits well.
**Scale: 90 at 1.53 s, 66 at 1.77 s → 100 points per second (1 point per 0.01 s, 10 per 0.1 s). 99 at 1.44 s or faster;
50 at 1.93 s.** (Least-squares across the 11 groups gives 100.3/s, r = 0.91.)

| | QB | RB | FB | WR | TE | OL | DL | Edge | LB | CB | S |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Typical split (est.) | 1.64 | 1.56 | 1.66 | 1.54 | 1.61 | 1.77 | 1.70 | 1.63 | 1.59 | 1.53 | 1.55 |
| Scale gives | 79 | 87 | 78 | 89 | 82 | 66 | 73 | 81 | 84 | 90 | 88 |
| Today's centre | 72 | 91 | 76 | 89 | 79 | 66 | 76 | 85 | 84 | 90 | 87 |
| Elite split → rating | 1.51 → 92 | 1.46 → 97 | 1.55 → 88 | 1.46 → 97 | 1.51 → 92 | 1.66 → 77 | ~1.60 → 83 | 1.54 → 89 | 1.50 → 93 | 1.46 → 97 | 1.46 → 97 |

Misfits: QB centre is 7 below what QBs run (QBs test like TEs off the line); RB +4 and Edge +4 above. Those may be
deliberate football-acceleration choices (get-off, burst through the hole), not drill values. Ceiling 1.40 (Chris
Johnson) = 103 → clamps at 99. Elites stay at or under 97, like speed.

### Agility ← 3-cone. Fits the skill/line ends; middle groups don't.
**Scale: 88 at 6.89 s, 62 at 7.75 s → 30 points per second (3 per 0.1 s). 99 at 6.52 s; 50 at 8.15 s.**
(Least-squares 29.2/s, r = 0.85.)

| | QB | RB | FB | WR | TE | OL | DL | Edge | LB | CB | S |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Typical 3-cone | 7.07 | 6.97 | ~7.23 | 6.93 | 7.11 | 7.75 | 7.53 | 7.23 | 7.09 | 6.89 | 6.91 |
| Scale gives | 83 | 85 | 78 | 87 | 81 | 62 | 69 | 78 | 82 | 88 | 87 |
| Today's centre | 70 | 88 | 68 | 87 | 72 | 62 | 66 | 76 | 76 | 88 | 82 |
| Elite → rating | 6.75 → 92 | 6.69 → 94 | 6.81 → 90 | 6.59 → 97 | 6.81 → 90 | 7.31 → 75 | ~7.10 → 82 | 6.88 → 88 | 6.73 → 93 | 6.55 → 98 | 6.58 → 97 |

### Change of direction ← 20-yard short shuttle. Same pattern.
**Scale: 89 at 4.12 s, 58 at 4.69 s → 55 points per second (5.5 per 0.1 s). 99 at 3.94 s; 50 at 4.83 s.**
(Least-squares 54.6/s, r = 0.87.)

| | QB | RB | FB | WR | TE | OL | DL | Edge | LB | CB | S |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Typical shuttle | 4.28 | 4.24 | ~4.33 | 4.20 | 4.32 | 4.69 | 4.56 | 4.38 | 4.25 | 4.12 | 4.15 |
| Scale gives | 80 | 83 | 77 | 85 | 78 | 58 | 65 | 74 | 82 | 89 | 87 |
| Today's centre | 68 | 87 | 66 | 85 | 70 | 58 | 60 | 72 | 74 | 89 | 82 |
| Elite → rating | 4.05 → 93 | 4.02 → 95 | 4.05 → 93 | 3.94 → 99 | 4.09 → 91 | 4.40 → 74 | ~4.21 → 84 | 4.08 → 91 | 4.00 → 96 | 3.89 → 102 | 3.90 → 101 |

**Agility and COD do not fit one linear scale with today's centres.** Real QBs, TEs, FBs and LBs test only a little
behind RBs and WRs in the cone and shuttle, but their centres sit **8–13 points** (QB, TE, FB) and **6–8 points** (LB)
below what the drills imply; S sits ~5 low. Either (a) raise those centres toward the drill values, or (b) keep them and
accept that the rating means "football agility" (the drills then over-report those positions), or (c) pin the scale on
OL and the middle groups and let CB/WR/S elites pass 99 more often. Also, the shuttle's elite marks for CB/S/WR
already sit at 99–102 on the CB-pinned scale, so their ceilings (3.73–3.82) clamp; the 3-cone is less crowded.

### Strength ← bench reps. Centres fit, but the range doesn't.
**Scale A (keeps centres): 58 at 15.2 reps (CB), 88 at 26.0 (OL) → 2.8 points per rep. 99 at 30 reps.** Least-squares
2.5/rep, r = 0.96, the best fit of the set. Residuals are small (S +5, QB about −6 on a meaningless sample, DL −4).

But the within-position spread is as large as the gap between positions: on Scale A, elite OL (36) = 116, elite DT
(39) = 125, elite LB (32) = 105, elite TE (31) = 102, and Paea's 49 = 153. A linear scale through today's centres
can't keep the elites under 99.

**Scale B (headroom): 58 at 15.2 reps, 97 at 39 reps (elite DT) → 1.64 points per rep. 99 at 40 reps.** Resulting
typicals: OL 76, DL 78, Edge 73, FB 72, LB 71, TE 69, RB 67, S 61, WR 59.5, CB 58. That drops lineman centres by 10–12,
which works against "OL and DL are the strongest". **(Estimate)** Better: treat bench as a reported measurable
generated from strength **and** weight (heavier players rep more at a fixed 225 lb), rather than as a straight scale
for the strength rating.

### Jumping reach ← vertical (broad as a second measurable). Centres fit; elites overflow.
**Scale A (keeps centres), vertical: 82 at 36.8 in (CB), 45 at 29.0 in (OL) → 4.7 points per inch. 99 at 40.4 in.**
Least-squares 4.3/in, r = 0.96. Residuals: FB −7, DL +4, TE +3, LB −5, S −4.
**Broad jump: 82 at 124.3 in, 45 at 105.1 in → 1.93 points per inch. 99 at 133 in.** Least-squares 1.85/in,
r = 0.98 (the best fit of any measurable).

Overflow on Scale A: elite vertical CB 42 = 106, WR 41.5 = 104, S 104, RB/LB 41 = 102; records 45–46 = 121–125.
Broad is milder: elite CB/WR 134 = 101, S 133 = 99.

**Scale B (headroom), vertical: 45 at 29.0 in, 97 at 42.0 in (elite CB) → 4.0 points per inch, 99 at 42.5 in.**
Typicals: CB 76, S 76, WR 75, RB 71, LB 70, TE 67, Edge 65, FB 64, QB 58, DL 53, OL 45. Elites: CB 97, WR/S 95,
RB/LB 93, Edge 89, TE 87, QB 79, DT 69, OL 67. That shifts the skill centres down by 2–7.
**Broad, Scale B: 45 at 105.1 in, 97 at 134 in → 1.8 points per inch, 99 at 135 in.**

**Height and arms should not go into the rating.** Adding standing reach (height + 0.7 × arm) to the vertical
destroys the fit (r = 0.36): OL are tallest but have the lowest centre. Today's centres encode explosiveness, not
reach. Suggest the sim compute catch/contest height as standing reach (from `body` height and arm) plus a jump from the
rating.

### Summary of proposed scales

| Rating | Measurable | Anchors | Points per unit | 99 at | Fit with today's centres |
|---|---|---|---|---|---|
| speed (done, #57) | 40 | CB 4.45 = 91, OL 5.15 = 55 | 5 per 0.1 s | 4.29 s | good |
| acceleration | 10-yd split | CB 1.53 = 90, OL 1.77 = 66 | 10 per 0.1 s | 1.44 s | good (QB −7, RB/Edge +4) |
| agility | 3-cone | CB 6.89 = 88, OL 7.75 = 62 | 3 per 0.1 s | 6.52 s | **partial**: QB/TE/FB centres 8–13 low, LB 6 low |
| change of direction | short shuttle | CB 4.12 = 89, OL 4.69 = 58 | 5.5 per 0.1 s | 3.94 s | **partial**: same; CB/S/WR elites reach 99–102 |
| strength | bench reps | CB 15.2 = 58, OL 26.0 = 88 | 2.8 per rep (A) / 1.64 (B) | 30 / 40 reps | centres good, **range overflows** on A |
| jumping reach | vertical | CB 36.8 = 82, OL 29.0 = 45 | 4.7 per in (A) / 4.0 (B) | 40.4 / 42.5 in | centres good, **elites overflow** on A |
| jumping reach (2nd) | broad | CB 124.3 = 82, OL 105.1 = 45 | 1.93 per in (A) / 1.8 (B) | 133 / 135 in | good; mild overflow |

Why speed and acceleration fit and the others don't: for the 40 and split the gap between CB and OL is 4–5
within-position SDs; for the cone and shuttle about 3.5; for the bench and jumps only about 2.5. The smaller that ratio,
the more a centre-preserving linear scale pushes each position's elites past 99. (Combine SDs also include
day-to-day test noise, which inflates the spread a little.)

---

## Sources

- [M1] MockDraftable position pages (aggregate mean, SD, count per measurable; combine + pro day).
  https://www.mockdraftable.com/positions?position=QB (also RB, FB, WR, TE, OT, OG, OC, OL, DT, DL, EDGE, ILB, OLB,
  LB, CB, S)
- [M2] nflverse combine data (copy of Pro Football Reference combine pages), 2000–2026, with draft round.
  https://github.com/nflverse/nflverse-data/releases/download/combine/combine.csv . All rounds 1–3 means, 2.5/97.5th
  percentiles and 2006+ bests above are **(derived)** from this file (2021 removed).
- [M3] Sierer, Battaglini, Mihalik, Shields, Tomasini (2008). "The National Football League Combine: performance
  differences between drafted and nondrafted players entering the 2004 and 2005 drafts." J Strength Cond Res 22(1):6–12.
  doi:10.1519/JSC.0b013e31815ef90c (abstract only).
- [M4] Fox Sports / NBC Sports, NFL combine event records (official records since 2006; Paea 49, Jones 147 in,
  Washington/Conley 45 in, Maehl 6.42, Cooks/Allen 3.81; pre-2006 Ernest 51, Sensabaugh 46, Kasper 3.73).
  https://foxsports.com/stories/nfl/nfl-scouting-combine-event-records ;
  https://www.nbcchicago.com/news/sports/nfl/nfl-scouting-combine-records-40-yard-dash-bench-press-vertical-broad-jump/
- [M5] SI, 2024 combine results and all-time records for each drill.
  https://www.si.com/nfl/2024/03/05/2024-nfl-combine-results-top-performers-all-time-records-each-drill
- [M6] RotoBaller, NFL combine records (10-yard split: Johnson 1.40, Mitchell 1.43); FanSided 2025 (Pearce 1.56).
  https://rotoballer.com/nfl-combine-records-for-40-yard-dash-vertical-jump-bench-press-and-more/1326730
- [M7] Yardbarker, biggest combine risers of the past decade (Aaron Donald 4.68 / 1.59).
  https://www.yardbarker.com/nfl/articles/the_biggest_nfl_combine_risers_of_past_decade/s1_17304_40011365
- [M8] PFF, 2023 combine standouts, DL and LB (Kancey 1.64 split, ~98th percentile).
  https://pff.com/news/nfl-2023-nfl-scouting-combine-standouts-defensive-linemen-linebackers-drills/
- [M9] 2026 combine coverage (DT best split 1.66; OL ~1.71): ESPN 2026 combine risers,
  https://www.espn.com/nfl/draft2026/story/_/id/47978529/2026-nfl-combine-top-draft-prospects-workouts-risers-40-every-position
- [M10] NFL.com video / On3: Eli Stowers 45.5 in TE vertical record, 135 in broad, 2026.
  https://www.on3.com/pro/news/vanderbilt-te-eli-stowers-shatters-vertical-record-at-nfl-combine
- [M11] Relative Athletic Score method (Kent Lee Platte): per-position percentiles, 5.0 = average.
  https://www.profootballnetwork.com/nfl-combine-top-ras-results-by-position-2025/
