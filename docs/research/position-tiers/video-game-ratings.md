# Madden NFL rating distribution by position: reference notes

Researched 2026-11-19. This is reference only, for comparing a fictional league's rating shape against Madden's.

## TL;DR

- **Data source.** I counted every player directly from EA's own ratings data, not from samples. Coverage: **Madden 27 launch** (plus its Week 9 update), **Madden 26 launch** and **Madden 24 launch**. I could not find a full Madden 25 launch list (see "Madden 25" below), so M25 only has top-10 data from ESPN.
- **League shape (rostered players, K/P included, LS excluded).**
  - The median overall is **73** (M26/M27) or **71** (M24).
  - About **4-5% of players are 90+**, about **10% are 85+** and about **20% are 80+**.
  - The bulk, roughly 70%, sits between 65 and 79. Almost nobody on a roster is below 60.
  - The 99 club is 5-7 players.
- **Per position.** OL, WR, DL, Edge, CB, S and RB hold 90+ players roughly in proportion to their roster share.
  - **LB and TE are under-represented** among the elite.
  - **K and P almost never reach 90** (the only case was Justin Tucker at 91 in M24). Yet they have the **highest median of any group (~76-77)**, so specialists sit in a compressed 69-87 band.
- **Where starters end.** Starter cutoffs are in the low-to-mid 70s for multi-starter groups.
  - QB #32 is ~72-73, RB #32 ~80, WR #96 ~74-75, OL #160 ~70-72, CB #96 ~73-74 and S #64 ~74-76.
  - The typical backup band is ~66-72.

## Method

**Madden 27.** The page `https://www.ea.com/games/madden-nfl/ratings` is server-rendered and embeds 100 players per page in `__NEXT_DATA__`. I paged through `?iteration=1-base&page=N` for launch and `?iteration=madden-ratings-week-9&page=N` for Week 9.
- Launch has 3,111 entries: 1,871 with a team and 1,240 with no team (free agents).
- I analysed **rostered players only**.

**Madden 26.** The public API `https://drop-api.ea.com/rating/madden-nfl?iteration=1-base&position=XX` currently still serves the M26 dataset; its portrait URLs say `madden-nfl-26`.
- The rows carry no position or team field, so I pulled them per position filter and per team filter.
- Totals: **1,866 players, all on teams**, so M26 launch has no free agents in the list.
- **Cross-check:** the 99s in my pull (Allen, Jackson, Barkley, Chase, Jefferson, Lane Johnson, Garrett) match the seven-player 99 club ESPN reported.

**Madden 24.** EA's legacy API `https://ratings-api.ea.com/v2/entities/m24-ratings?filter=iteration:launch-ratings` returned **1,857 players**, all on 32 teams.
- That edition has **no LS position**. Long snappers sit inside TE/C, which is why the M24 TE count of 154 is high.
- The same API returns 0 rows for `m25-ratings`.

**Madden 25 (2024 game).** Neither API serves it any more. Wayback only has fragments, and the fan archive (maddenratings.weebly.com) covers M24 and M27 as xlsx downloads but not 2024's M25.
- So M25 below is the **published top 10 per position only** (ESPN/ABC syndication), and its counts are lower bounds.

**"Starter cut" and "backup median".**
- For each group I assume S starters per team: QB 1, RB 1, WR 3, TE 1, OL 5, DL 2, Edge 2, LB 2, CB 3, S 2, K 1, P 1.
- The starter cut is the overall of rank 32×S.
- The backup median is the median of ranks 32×S+1 to 64×S, i.e. the next league-wide tier.
- Plain #32 and #64 are also listed.

## Position labels and how I grouped them

**M26/M27 labels:** QB, HB, FB, WR, TE, LT, LG, C, RG, RT, DT, **LEDG, REDG** (Left/Right Edge), **MIKE, WILL, SAM** (off-ball LBs), CB, FS, SS, K, P, **LS**.
- The 3-4 OLB and 4-3 DE labels are gone; every edge player is LEDG/REDG.
- DT is the only interior DL label.

**M24 labels:** QB, HB, FB, WR, TE, LT, LG, C, RG, RT, DT, **LE, RE** (defensive ends), **LOLB, ROLB, MLB**, CB, FS, SS, K, P. There is no LS.

| Group | M26/M27 | M24 (primary mapping) |
|---|---|---|
| QB | QB | QB |
| RB | HB | HB |
| FB | FB | FB |
| WR | WR | WR |
| TE | TE | TE (includes long snappers) |
| OL | LT, LG, C, RG, RT | same |
| DL | DT | DT only |
| Edge | LEDG, REDG | LE + RE (all) + LOLB/ROLB with Power/Speed-Rusher archetype |
| LB | MIKE, WILL, SAM | MLB + LOLB/ROLB with RunStopper/PassCoverage archetype |
| CB | CB | CB |
| S | FS, SS | FS, SS |
| K / P | K / P | K / P |
| excluded | LS | n/a |

M24 has an alternate mapping in the full tables below. It moves "DE_RunStopper" LE/RE (often 3-4 five-techniques) into DL. That makes DL 167 / Edge 192 instead of 107 / 252, which brings M24 in line with the M26/M27 split.

## Compact summary (launch ratings, rostered players)

Each cell reads as 90+ / 85+ / N, where N is the number of rostered players in the group.

| Group | M27 launch | M26 launch | M24 launch | M25 launch (top-10 only) |
|---|---|---|---|---|
| QB | 9 / 13 / 90 | 4 / 10 / 83 | 4 / 8 / 82 | 90+ >=5, 85+ >=9 |
| RB | 9 / 17 / 111 | 7 / 17 / 122 | 6 / 16 / 122 | >=6 / >=10 |
| FB | 0 / 1 / 12 | 0 / 1 / 13 | 0 / 1 / 17 | n/a |
| WR | 12 / 26 / 199 | 10 / 27 / 203 | 12 / 28 / 198 | >=10 / >=10 |
| TE | 5 / 9 / 134 | 5 / 10 / 123 | 4 / 8 / 154 | >=5 / >=8 |
| OL | 19 / 39 / 336 | 17 / 35 / 329 | 14 / 30 / 328 | >=11 / >=11 (one combined list) |
| DL (DT) | 10 / 17 / 196 | 9 / 17 / 193 | 4 / 8 / 107 (alt 6/15/167) | >=7 / >=10 |
| Edge | 10 / 19 / 180 | 9 / 19 / 175 | 11 / 26 / 252 (alt 9/19/192) | >=8 / >=10 |
| LB | 4 / 13 / 168 | 4 / 10 / 173 | 4 / 13 / 166 | >=5 / >=10 |
| CB | 8 / 19 / 191 | 9 / 23 / 204 | 9 / 19 / 212 | >=10 / >=10 |
| S | 9 / 16 / 157 | 8 / 12 / 150 | 9 / 18 / 154 | >=6 / >=10 |
| K | 0 / 3 / 32 | 0 / 2 / 33 | 1 / 1 / 32 | n/a |
| P | 0 / 1 / 33 | 0 / 1 / 32 | 0 / 0 / 33 | n/a |
| **All** | **95 / 193 / 1,839** | **82 / 184 / 1,833** | **78 / 176 / 1,857** | |

Starter-tier ranks show the overall of the player at each rank, as #1 / #5 / #10 / #32.

| Group | M27 launch | M26 launch | M24 launch | M25 launch (ESPN top 10) |
|---|---|---|---|---|
| QB | 99 / 93 / 88 / 73 | 99 / 88 / 85 / 72 | 99 / 88 / 83 / 71 | 99 / 90 / 84 / ? |
| RB | 98 / 94 / 89 / 81 | 99 / 92 / 88 / 80 | 97 / 93 / 88 / 79 | 99 / 91 / 87 / ? |
| FB | 88 / 73 / 66 / - | 88 / 74 / 69 / - | 87 / 75 / 65 / - | - |
| WR | 99 / 94 / 91 / 83 | 99 / 95 / 90 / 83 | 99 / 96 / 91 / 84 | 99 / 95 / 91 / ? |
| TE | 99 / 90 / 84 / 75 | 98 / 90 / 85 / 75 | 99 / 89 / 84 / 74 | 99 / 90 / 83 / ? |
| OL | 98 / 96 / 94 / 86 | 99 / 96 / 93 / 85 | 99 / 93 / 92 / 84 | 99 / 95 / 92 / ? |
| DL | 96 / 94 / 90 / 80 | 97 / 93 / 88 / 79 | 96 / 88 / 83 / 74 | 97 / 90 / 87 / ? |
| Edge | 99 / 94 / 90 / 81 | 99 / 95 / 89 / 80 | 99 / 94 / 90 / 83 | 98 / 96 / 89 / ? |
| LB | 97 / 89 / 86 / 80 | 97 / 88 / 85 / 79 | 96 / 89 / 86 / 78 | 97 / 90 / 86 / ? |
| CB | 98 / 92 / 89 / 82 | 97 / 94 / 89 / 82 | 97 / 93 / 88 / 82 | 97 / 92 / 90 / ? |
| S | 94 / 92 / 89 / 81 | 95 / 92 / 88 / 80 | 95 / 91 / 89 / 81 | 97 / 91 / 88 / ? |
| K | 87 / 82 / 80 / 71 | 87 / 79 / 78 / 69 | 91 / 80 / 79 / 66 | - |
| P | 85 / 80 / 79 / 72 | 85 / 81 / 79 / 69 | 83 / 81 / 78 / 67 | - |

Starter cut and backup level, shown as starter cut (rank 32×S) -> backup median (ranks 32S+1 to 64S).

| Group (S) | M27 launch | M26 launch | M24 launch |
|---|---|---|---|
| QB (1) | 73 -> 68.5 | 72 -> 68 | 71 -> 66.5 |
| RB (1) | 81 -> 77 | 80 -> 77 | 79 -> 76 |
| WR (3) | 75 -> 70.5 | 74 -> 70 | 74 -> 70 |
| TE (1) | 75 -> 71.5 | 75 -> 71 | 74 -> 70 |
| OL (5) | 72 -> 67 | 72 -> 66 | 70 -> 65 |
| DL (2) | 75 -> 73 | 75 -> 72 | 69 -> 66 (alt 73 -> 69) |
| Edge (2) | 77 -> 73.5 | 76 -> 73 | 77 -> 74 (alt 74 -> 72) |
| LB (2) | 74 -> 69 | 74 -> 69 | 72 -> 67 |
| CB (3) | 74 -> 69 | 74 -> 70 | 73 -> 68.5 |
| S (2) | 76 -> 72 | 74 -> 70.5 | 75 -> 70 |
| K (1) | 71 (all 32 rated 71-87; median 77) | 69 (median 77) | 66 (median 76) |
| P (1) | 72 (median 76) | 69 (median 75.5) | 67 (median 75) |

## Share of elite vs share of roster (M26 launch; M27 is near-identical)

| Group | Share of league 90+ | Share of roster | Read |
|---|---|---|---|
| QB | 5% (M27: 9%) | 5% | proportional; M27 had an unusually deep QB top |
| RB | 9% | 7% | slightly over |
| WR | 12% | 11% | proportional |
| TE | 6% | 7% | slightly under; drops off fast after the top 5 |
| OL | 21% | 18% | slightly over; OL has the deepest top end (#10 = 93-94, #32 = 85-86) |
| DL | 11% | 11% | proportional |
| Edge | 11% | 10% | proportional |
| LB | 5% | 9% | **under**: few 90+ off-ball LBs, and 85+ falls off quickly |
| CB | 11% | 11% | proportional |
| S | 10% | 8% | slightly over |
| K / P | 0% | 4% | **never elite on the overall scale**, but highest median |
| FB | 0% | 1% | tiny group; only 12-17 on rosters |

## League-wide histogram (rostered, excluding LS)

| Band | M27 launch | M26 launch | M24 launch | M27 free-agent pool |
|---|---|---|---|---|
| 95-99 | 32 (2%) | 31 (2%) | 26 (1%) | 0 |
| 90-94 | 63 (3%) | 51 (3%) | 52 (3%) | 0 |
| 85-89 | 98 (5%) | 102 (6%) | 98 (5%) | 4 |
| 80-84 | 195 (11%) | 184 (10%) | 173 (9%) | 7 (1%) |
| 75-79 | 395 (21%) | 361 (20%) | 312 (17%) | 47 (4%) |
| 70-74 | 463 (25%) | 488 (27%) | 420 (23%) | 228 (18%) |
| 65-69 | 425 (23%) | 407 (22%) | 440 (24%) | 449 (36%) |
| 60-64 | 157 (9%) | 187 (10%) | 258 (14%) | 417 (34%) |
| <60 | 11 (1%) | 22 (1%) | 49 (3%) | 88 (7%) |
| median | 73 | 73 | 71 | 66 |

Two things to note about this shape:
- **Slight upward drift.** The median moves from 71 to 73 between M24 and M26, and the sub-65 share shrinks from 17% to 10%.
- **In-season updates.** Weekly updates barely change the shape. M27 Week 9 has 94 players at 90+ and 201 at 85+, against 95 and 193 at launch.

## Community criticism of Madden's rating distribution (with sources)

**1. The top end is inflated, and 99s leave no headroom.**
- RealSport101 argues Madden overalls are "just too high to properly function". A 99 overall at age 24 (Mahomes, M21) leaves no room to grow in Franchise. The article contrasts this with FIFA, whose best players sit around 93-94 and which uses a separate potential rating. https://realsport101.com/article/madden-21-ratings-need-to-abandon-99-ovr-fifa-potential-stats-leaks-news-updates-rumors
- Madden 26 launched with seven 99s, the most at any launch since Madden 19. https://africa.espn.com/gaming/story/_/id/47480751/madden-nfl-26-top-ratings-99-club-2025 and https://www.foxnews.com/sports/josh-allen-lamar-jackson-among-6-players-joining-saquon-barkley-madden-99-club
- By Week 15 only four of those seven were still 99, which shows how much the top tier is managed by hand during the season.

**2. Overall is driven by awareness and position formulas, which favours veterans and caps rookies.**
- RealSport101 (same article) argues that awareness and play recognition prop up veterans while rookies are held at 80 or below.
- Each position's overall is a separate weighted formula of attributes, so overalls are not comparable across positions. A fan project fitted these formulas per position: https://github.com/zachxwalton/madden-ratings-breakdown (analysis/output/ovr_equations.csv).

**3. Ratings get compressed and re-spread from one edition to the next.**
- For Madden 20, coverage noted that EA lowered overalls across the board to separate superstars from average players. I saw this in a search snippet only; the article returned 403. https://operationsports.com/madden-20-player-ratings-the-good-the-bad-and-the-ugly
- An older forum comment argues for a more spread-out, lower curve: https://www.osftw.com/news/846635/donny-moore-the-madden-ratings-czar-leaving-ea/?page=21

**4. Specialists sit on a strange scale.**
- The data here shows every rostered K and P inside roughly 66-91, with medians of 75-77. That is above the median QB (69) or TE (68-69), even though K/P almost never reach 90.
- Fan coverage mostly attacks individual K/P values. Example: Chargers K Cameron Dicker at 79 versus P JK Scott at 80 in M26 (seen in a search snippet). https://boltbeat.com/outlandishly-weird-madden-rating-proves-ea-doesnt-watch-the-chargers
- Long snappers got their own position (LS) in M26/M27, with overalls up to the low 80s.

**5. OL ratings barely matter in gameplay, and individual OL grades are disputed.**
- Operation Sports tested rosters with different OL quality to see whether OL ratings change outcomes. https://www.operationsports.com/do-offensive-line-attributes-actually-change-anything-in-madden-26
- The same site also flagged underrated OL in M26. https://www.operationsports.com/how-real-are-madden-26s-ratings-the-players-most-underrated-right-now-on-offense/

**6. Annual "ratings EA got wrong" pieces and player complaints.**
- These target individual misses rather than distribution. https://www.thescore.com/nfl/news/3045886 (M25), https://www.thescore.com/nfl/news/2387689/12-madden-player-ratings-ea-sports-got-wrong, https://arizonasports.com/dan-bickley/the-understandable-yearly-tradition-of-nfl-player-disdain-for-madden-ratings
- An EA forum thread asking for an overhaul of the rating system (M26) returned 403, so I have not verified its content. https://forums.ea.com/discussions/madden-nfl-26-general-discussion-en/madden-rating-system-needs-a-make-over/13109802

**Gaps.** I found no rigorous public analysis of positional inflation. The positional findings in this file (OL top-heavy, LB/TE thin at the top, K/P compressed high) come from my counts above, not from community sources.

## Takeaways for comparing a fictional league

- **Target shape for rostered players.** Median ~72, about 5% at 90+ and 10% at 85+. About two-thirds of the league is 65-79, and fewer than 10% are below 65 on rosters. Free agents sit at a median of about 66.
- **Starters vs backups.** The last league-wide starter at a position rates ~72-77 (RB ~80). The next tier of backups rates ~66-73, so the starter/backup gap is only about 4-6 points.
- **Positional quirks to copy or avoid deliberately:**
  - Elite LBs and TEs are rare.
  - OL has the most 90+ players because there are five starters per team.
  - K/P cluster high (70s-80s) with no 90s.
  - FB is a vestigial position.

## Full per-edition tables (generated)

Notes on the columns:
- N/team = N/32.
- "share of 90+" is the group's share of the league's 90+ players.
- The starter cut uses S starters per team as defined in the Method section.

### Madden NFL 27, launch (1-base), rostered only
1,839 rostered players in groups; 95 at 90+; 193 at 85+.

| Group | N | N/team | 90+ | 85+ | 80+ | share of 90+ | share of roster | #1 | #5 | #10 | #32 | #64 | starter cut | backup median | median all |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 90 | 2.8 | 9 | 13 | 18 | 9% | 5% | 99 | 93 | 88 | 73 | 66 | 73 (S=1) | 68.5 | 69 |
| RB | 111 | 3.5 | 9 | 17 | 36 | 9% | 6% | 98 | 94 | 89 | 81 | 74 | 81 (S=1) | 77 | 75 |
| FB | 12 | 0.4 | 0 | 1 | 3 | 0% | 1% | 88 | 73 | 66 | - | - | - | - | 71.5 |
| WR | 199 | 6.2 | 12 | 26 | 50 | 13% | 11% | 99 | 94 | 91 | 83 | 77 | 75 (S=3) | 70.5 | 74 |
| TE | 134 | 4.2 | 5 | 9 | 18 | 5% | 7% | 99 | 90 | 84 | 75 | 69 | 75 (S=1) | 71.5 | 69 |
| OL | 336 | 10.5 | 19 | 39 | 68 | 20% | 18% | 98 | 96 | 94 | 86 | 80 | 72 (S=5) | 67 | 71.5 |
| DL | 196 | 6.1 | 10 | 17 | 32 | 11% | 11% | 96 | 94 | 90 | 80 | 75 | 75 (S=2) | 73 | 72.5 |
| Edge | 180 | 5.6 | 10 | 19 | 36 | 11% | 10% | 99 | 94 | 90 | 81 | 77 | 77 (S=2) | 73.5 | 74 |
| LB | 168 | 5.2 | 4 | 13 | 33 | 4% | 9% | 97 | 89 | 86 | 80 | 74 | 74 (S=2) | 69 | 71 |
| CB | 191 | 6.0 | 8 | 19 | 42 | 8% | 10% | 98 | 92 | 89 | 82 | 77 | 74 (S=3) | 69 | 74 |
| S | 157 | 4.9 | 9 | 16 | 37 | 9% | 9% | 94 | 92 | 89 | 81 | 76 | 76 (S=2) | 72 | 74 |
| K | 32 | 1.0 | 0 | 3 | 10 | 0% | 2% | 87 | 82 | 80 | 71 | - | 71 (S=1) | - | 77 |
| P | 33 | 1.0 | 0 | 1 | 5 | 0% | 2% | 85 | 80 | 79 | 72 | - | 72 (S=1) | 69 | 76 |

### Madden NFL 27, Week 9 update, rostered only
1,923 rostered players in groups; 94 at 90+; 201 at 85+.

| Group | N | 90+ | 85+ | 80+ | #1 | #5 | #10 | #32 | starter cut | backup median | median |
|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 94 | 9 | 13 | 18 | 99 | 94 | 89 | 73 | 73 | 69 | 69 |
| RB | 127 | 9 | 18 | 38 | 98 | 94 | 89 | 81 | 81 | 77.5 | 74 |
| FB | 16 | 0 | 1 | 3 | 88 | 73 | 68 | - | - | - | 70 |
| WR | 212 | 12 | 26 | 49 | 99 | 96 | 91 | 83 | 75 | 71 | 74 |
| TE | 135 | 5 | 10 | 20 | 99 | 90 | 85 | 76 | 76 | 72 | 69 |
| OL | 344 | 19 | 40 | 74 | 98 | 96 | 94 | 86 | 72 | 67 | 72 |
| DL | 207 | 11 | 18 | 34 | 97 | 94 | 90 | 80 | 76 | 73 | 73 |
| Edge | 184 | 10 | 20 | 39 | 99 | 95 | 90 | 81 | 77 | 74 | 75 |
| LB | 179 | 4 | 15 | 38 | 98 | 89 | 87 | 81 | 75 | 71 | 71 |
| CB | 195 | 7 | 21 | 47 | 97 | 93 | 88 | 82 | 74 | 70 | 74 |
| S | 163 | 8 | 17 | 37 | 95 | 92 | 88 | 81 | 76 | 72 | 74 |
| K | 35 | 0 | 1 | 10 | 85 | 82 | 80 | 73 | 73 | 72 | 76 |
| P | 32 | 0 | 1 | 7 | 85 | 81 | 79 | 73 | 73 | - | 76 |

### Madden NFL 26, launch (1-base)
1,833 players in groups (no free agents in the list); 82 at 90+; 184 at 85+.

| Group | N | N/team | 90+ | 85+ | 80+ | share of 90+ | share of roster | #1 | #5 | #10 | #32 | #64 | starter cut | backup median | median all |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 83 | 2.6 | 4 | 10 | 16 | 5% | 5% | 99 | 88 | 85 | 72 | 64 | 72 (S=1) | 68 | 69 |
| RB | 122 | 3.8 | 7 | 17 | 34 | 9% | 7% | 99 | 92 | 88 | 80 | 74 | 80 (S=1) | 77 | 74.5 |
| FB | 13 | 0.4 | 0 | 1 | 2 | 0% | 1% | 88 | 74 | 69 | - | - | - | - | 71 |
| WR | 203 | 6.3 | 10 | 27 | 52 | 12% | 11% | 99 | 95 | 90 | 83 | 78 | 74 (S=3) | 70 | 74 |
| TE | 123 | 3.8 | 5 | 10 | 18 | 6% | 7% | 98 | 90 | 85 | 75 | 68 | 75 (S=1) | 71 | 68 |
| OL | 329 | 10.3 | 17 | 35 | 62 | 21% | 18% | 99 | 96 | 93 | 85 | 79 | 72 (S=5) | 66 | 71 |
| DL | 193 | 6.0 | 9 | 17 | 31 | 11% | 11% | 97 | 93 | 88 | 79 | 75 | 75 (S=2) | 72 | 72 |
| Edge | 175 | 5.5 | 9 | 19 | 34 | 11% | 10% | 99 | 95 | 89 | 80 | 76 | 76 (S=2) | 73 | 74 |
| LB | 173 | 5.4 | 4 | 10 | 31 | 5% | 9% | 97 | 88 | 85 | 79 | 74 | 74 (S=2) | 69 | 71 |
| CB | 204 | 6.4 | 9 | 23 | 44 | 11% | 11% | 97 | 94 | 89 | 82 | 77 | 74 (S=3) | 70 | 74 |
| S | 150 | 4.7 | 8 | 12 | 33 | 10% | 8% | 95 | 92 | 88 | 80 | 74 | 74 (S=2) | 70.5 | 73 |
| K | 33 | 1.0 | 0 | 2 | 4 | 0% | 2% | 87 | 79 | 78 | 69 | - | 69 (S=1) | 69 | 77 |
| P | 32 | 1.0 | 0 | 1 | 7 | 0% | 2% | 85 | 81 | 79 | 69 | - | 69 (S=1) | - | 75.5 |

(LS: 33 players, top overalls 81/81/79. Excluded from the groups above.)

### Madden NFL 24, launch-ratings (primary mapping)
1,857 players; 78 at 90+; 176 at 85+.

| Group | N | N/team | 90+ | 85+ | 80+ | share of 90+ | share of roster | #1 | #5 | #10 | #32 | #64 | starter cut | backup median | median all |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| QB | 82 | 2.6 | 4 | 8 | 13 | 5% | 4% | 99 | 88 | 83 | 71 | 61 | 71 (S=1) | 66.5 | 68.5 |
| RB | 122 | 3.8 | 6 | 16 | 30 | 8% | 7% | 97 | 93 | 88 | 79 | 73 | 79 (S=1) | 76 | 73 |
| FB | 17 | 0.5 | 0 | 1 | 2 | 0% | 1% | 87 | 75 | 65 | - | - | - | - | 68 |
| WR | 198 | 6.2 | 12 | 28 | 53 | 15% | 11% | 99 | 96 | 91 | 84 | 78 | 74 (S=3) | 70 | 74 |
| TE | 154 | 4.8 | 4 | 8 | 18 | 5% | 8% | 99 | 89 | 84 | 74 | 68 | 74 (S=1) | 70 | 66 |
| OL | 328 | 10.2 | 14 | 30 | 55 | 18% | 18% | 99 | 93 | 92 | 84 | 79 | 70 (S=5) | 65 | 70 |
| DL | 107 | 3.3 | 4 | 8 | 16 | 5% | 6% | 96 | 88 | 83 | 74 | 69 | 69 (S=2) | 66 | 71 |
| Edge | 252 | 7.9 | 11 | 26 | 47 | 14% | 14% | 99 | 94 | 90 | 83 | 77 | 77 (S=2) | 74 | 72 |
| LB | 166 | 5.2 | 4 | 13 | 26 | 5% | 9% | 96 | 89 | 86 | 78 | 72 | 72 (S=2) | 67 | 69 |
| CB | 212 | 6.6 | 9 | 19 | 41 | 12% | 11% | 97 | 93 | 88 | 82 | 76 | 73 (S=3) | 68.5 | 72 |
| S | 154 | 4.8 | 9 | 18 | 35 | 12% | 8% | 95 | 91 | 89 | 81 | 75 | 75 (S=2) | 70 | 73 |
| K | 32 | 1.0 | 1 | 1 | 7 | 1% | 2% | 91 | 80 | 79 | 66 | - | 66 (S=1) | - | 76 |
| P | 33 | 1.0 | 0 | 0 | 6 | 0% | 2% | 83 | 81 | 78 | 67 | - | 67 (S=1) | 66 | 75 |

**M24 alternate mapping (DE_RunStopper LE/RE counted as DL):**
- **DL:** 167 players, 90+ = 6, 85+ = 15, 80+ = 27. Ranks #1/#5/#10/#32/#64 = 96/92/86/79/73. Starter cut 73, backup median 69.
- **Edge:** 192 players, 90+ = 9, 85+ = 19, 80+ = 36. Ranks 99/94/89/80/74. Starter cut 74, backup median 72.

M24 front-seven archetype counts:
- LE: RunStopper 34, PowerRusher 30, SpeedRusher 16.
- RE: 26 / 30 / 26 in the same order.
- LOLB: PowerRusher 24, SpeedRusher 23, RunStopper 16, PassCoverage 6.
- ROLB: 17 / 26 / 19 / 9 in the same order.
- MLB: RunStopper 62, FieldGeneral 41, PassCoverage 13.

99 clubs found in the data:
- **M24:** Kelce TE, Jefferson WR, Donald RE, Zack Martin RG, Mahomes QB.
- **M26:** Allen QB, Jackson QB, Barkley HB, Chase WR, Jefferson WR, Lane Johnson RT, Garrett REDG.
- **M27:** Chase WR, Smith-Njigba WR, Allen QB, Stafford QB, Garrett REDG, McBride TE.

### Madden NFL 25 (2024 game), launch: published top 10 per position only
Source: ESPN / ABC syndication "Madden 25 player ratings: Revealing each position's top 10". https://6abc.com/sports/madden-25-player-ratings-revealing-each-positions-top-10/15116518/ (mirror of https://global.espn.com/nfl/story/_/id/40631217/madden-25-player-ratings-top-10-position).
- The article's groups are QB, RB, WR, TE, a single combined "Offensive Line", "Defensive Line" (interior only, explicitly excluding edge), "Edge Rushers", "Off-Ball LB", CB and S. It has no K, P or FB lists.
- A small model extracted these numbers from the page and I did not re-check them by hand: **medium confidence**.
- The 90+ and 85+ counts are counts inside the top 10, so they are lower bounds wherever #10 is 90 or higher (WR, OL, CB).

| Group | #1 | #5 | #10 | 90+ in top 10 | 85+ in top 10 |
|---|---|---|---|---|---|
| QB | 99 (Mahomes) | 90 | 84 | 5 | 9 |
| RB | 99 (McCaffrey) | 91 | 87 | 6 | 10 |
| WR | 99 (Hill) | 95 | 91 | 10 | 10 |
| TE | 99 (Kelce) | 90 | 83 | 5 | 8 |
| OL (combined) | 99 | 95 | 92 | 11 (tie at #10) | 11 |
| DL (interior) | 97 (Chris Jones) | 90 | 87 | 7 | 10 |
| Edge | 98 (Garrett) | 96 | 89 | 8 | 10 |
| Off-ball LB | 97 (Warner) | 90 | 86 | 5 | 10 |
| CB | 97 (Gardner) | 92 | 90 | 10 | 10 |
| S | 97 (Bates) | 91 | 88 | 6 | 10 |

Esports.gg also published a top-100 list: https://esports.gg/news/gaming/top-100-players-in-madden-nfl-25 (seen as a search result only).

## Confidence

- **High** for the M24, M26 and M27 counts. These are complete pulls from EA's own data, and the M26 99 club matches press reports.
- **Remaining small caveats:**
  - EA occasionally lists a player at a different position than his real-world role (e.g. some 3-4 DEs as DT or as Edge).
  - The M24 TE group includes long snappers.
  - "Launch" is EA's `1-base` / `launch-ratings` iteration.
- **Medium** for M25 (top 10 only, extracted by a model).
- **Medium-low** for the community-criticism section. It is mostly opinion pieces, and several pages were 403 and are cited from search snippets.

## Sources

- EA ratings site (M27 data, SSR): https://www.ea.com/games/madden-nfl/ratings (`?iteration=1-base&page=N`, `?iteration=madden-ratings-week-9&page=N`)
- EA drop API (M26 data): https://drop-api.ea.com/rating/madden-nfl?locale=en&limit=100&offset=0&iteration=1-base&position=QB (and `&team=N`)
- EA legacy ratings API (M24 data): https://ratings-api.ea.com/v2/entities/m24-ratings?filter=iteration:launch-ratings&limit=100&offset=0
- Fan archive (M24/M27 team xlsx; no 2024 M25): https://maddenratings.weebly.com/madden-nfl-24.html
- Wayback CDX check for M25 API snapshots (fragments only): http://web.archive.org/cdx/search/cdx?url=drop-api.ea.com/rating/madden-nfl*
- M25 top 10s: https://6abc.com/sports/madden-25-player-ratings-revealing-each-positions-top-10/15116518/ , https://global.espn.com/nfl/story/_/id/40631217/madden-25-player-ratings-top-10-position
- M26 99 club: https://africa.espn.com/gaming/story/_/id/47480751/madden-nfl-26-top-ratings-99-club-2025 , https://www.foxnews.com/sports/josh-allen-lamar-jackson-among-6-players-joining-saquon-barkley-madden-99-club
- Criticism:
  - https://realsport101.com/article/madden-21-ratings-need-to-abandon-99-ovr-fifa-potential-stats-leaks-news-updates-rumors
  - https://operationsports.com/madden-20-player-ratings-the-good-the-bad-and-the-ugly
  - https://www.osftw.com/news/846635/donny-moore-the-madden-ratings-czar-leaving-ea/?page=21
  - https://boltbeat.com/outlandishly-weird-madden-rating-proves-ea-doesnt-watch-the-chargers
  - https://www.operationsports.com/do-offensive-line-attributes-actually-change-anything-in-madden-26
  - https://www.operationsports.com/how-real-are-madden-26s-ratings-the-players-most-underrated-right-now-on-offense/
  - https://www.thescore.com/nfl/news/3045886
  - https://www.thescore.com/nfl/news/2387689/12-madden-player-ratings-ea-sports-got-wrong
  - https://arizonasports.com/dan-bickley/the-understandable-yearly-tradition-of-nfl-player-disdain-for-madden-ratings
  - https://forums.ea.com/discussions/madden-nfl-26-general-discussion-en/madden-rating-system-needs-a-make-over/13109802
  - https://github.com/zachxwalton/madden-ratings-breakdown
- Raw pulls (scratchpad): madden/m27_launch.json, madden/m27_wk9.json, madden/m26_launch.json, madden/m24_raw.json; analysis script scripts/analyze.py
