# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | -1.79 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.03 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 27.77 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 9.1 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.1 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 5 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.6 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |
|---|---|---|---|---|---|---|---|---|
| 2027 | Pittsburgh Forge | 72.8 | 28.4 | 37 | 205 | 0 | 224 | 121 |
| 2028 | DC Statesmen | 71.5 | 27.8 | 29 | 186 | 60 | 224 | 109 |
| 2029 | Boston Freedom | 70.9 | 27.7 | 26 | 157 | 75 | 224 | 124 |
| 2030 | St. Louis Archers | 70.9 | 27.7 | 28 | 149 | 102 | 224 | 154 |
| 2031 | Seattle Evergreens | 70.9 | 27.8 | 25 | 142 | 137 | 224 | 157 |
| 2032 | Toronto Voyageurs | 70.9 | 27.9 | 22 | 189 | 176 | 224 | 139 |
| 2033 | New York Skyline | 70.8 | 27.8 | 24 | 141 | 176 | 224 | 116 |
| 2034 | Atlanta Firebirds | 71 | 27.9 | 29 | 182 | 233 | 224 | 109 |
| 2035 | Pittsburgh Forge | 71 | 27.8 | 31 | 160 | 219 | 224 | 125 |
| 2036 | New York Skyline | 70.8 | 27.8 | 34 | 166 | 233 | 224 | 110 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 59 | 72 | 84.5 | 93 | 71.7 |
| RB | 96 | 56 | 66.5 | 78.5 | 93 | 67 |
| FB | 32 | 59.1 | 66 | 75.8 | 79 | 66.1 |
| WR | 192 | 62 | 72 | 85 | 95 | 72.7 |
| TE | 96 | 63 | 76 | 88 | 96 | 76.3 |
| OL | 288 | 61 | 70 | 82 | 93 | 70.6 |
| DL | 192 | 60 | 70 | 83.9 | 92 | 71.1 |
| Edge | 128 | 62.7 | 74 | 87 | 93 | 74.4 |
| LB | 160 | 57 | 66 | 80 | 87 | 67.2 |
| CB | 192 | 60 | 69 | 81 | 92 | 70.2 |
| S | 128 | 60 | 70 | 85 | 95 | 71.4 |
| ST | 96 | 58 | 71 | 86 | 95 | 71.2 |

## Review: retirement ages

_Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 1792 | 25 | 31 | 35 | 42 | 30.8 |
| QB | 49 | 23 | 33 | 38.2 | 40 | 31.3 |
| RB | 164 | 25 | 28 | 31 | 38 | 28.3 |
| FB | 50 | 26.9 | 31 | 34.1 | 39 | 30.8 |
| WR | 186 | 25.5 | 31 | 34 | 39 | 30.7 |
| TE | 90 | 25 | 31 | 34 | 39 | 30.3 |
| OL | 245 | 24 | 32 | 36 | 40 | 31.1 |
| DL | 200 | 28 | 32 | 35 | 39 | 31.6 |
| Edge | 140 | 25 | 31 | 34 | 39 | 30.5 |
| LB | 218 | 26 | 31 | 34 | 38 | 30.4 |
| CB | 233 | 26 | 30 | 33 | 40 | 29.9 |
| S | 142 | 27 | 32 | 35 | 40 | 31.3 |
| ST | 75 | 32.4 | 38 | 41 | 42 | 36.9 |

## Review: unsigned players leaving the league

_Free agents nobody signed who left (not retirements)._

| Who | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| unsigned, left the league | 1411 | 24 | 28 | 33 | 40 | 28.3 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 351 | 26 | 28 | 31 | 39 | 28.6 |
| QB | 23 | 28.2 | 31 | 33 | 33 | 30.6 |
| RB | 15 | 24.4 | 27 | 28.6 | 30 | 26.7 |
| FB | 7 | 28 | 30 | 30.4 | 31 | 29.3 |
| WR | 41 | 26 | 28 | 30 | 32 | 28.4 |
| TE | 23 | 27 | 29 | 31 | 32 | 28.9 |
| OL | 65 | 27 | 29 | 31 | 32 | 29.2 |
| DL | 37 | 27 | 28 | 31 | 32 | 28.7 |
| Edge | 27 | 26.6 | 28 | 29.4 | 30 | 28 |
| LB | 31 | 26 | 28 | 29 | 30 | 28 |
| CB | 38 | 26 | 27 | 29.3 | 30 | 27.5 |
| S | 31 | 26 | 28 | 29 | 30 | 27.6 |
| ST | 13 | 29 | 31 | 36.4 | 39 | 31.8 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 41 | 50 | 68 | 79 | 73 |
| 2029 | 384 | 40 | 49 | 67 | 79 | 72.5 |
| 2030 | 384 | 41.3 | 50 | 68 | 79 | 72.9 |
| 2031 | 384 | 41 | 49 | 68 | 79 | 72.3 |
| 2032 | 384 | 42 | 50 | 67.7 | 78 | 72.6 |
| 2033 | 384 | 43 | 51 | 69 | 79 | 74.8 |
| 2034 | 384 | 41 | 50 | 68 | 79 | 73.6 |
| 2035 | 384 | 41.3 | 49.5 | 68 | 79 | 74.1 |
| 2036 | 384 | 40 | 49 | 67 | 79 | 72.3 |
| 2037 | 384 | 43 | 52 | 68 | 79 | 72.7 |
| 2038 | 384 | 40 | 48 | 67 | 79 | 71.9 |

Prospects with potential 85+ per class: 23, 28, 34, 24, 16, 40, 26, 28, 14, 18, 22

## Review: tiebreaker steps used

_80 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| conference_record | 20 |
| division_record | 18 |
| head_to_head | 16 |
| common_games | 11 |
| head_to_head_sweep | 10 |
| strength_of_victory | 5 |

_Position ages (peak and peak end per area) are placeholders awaiting a tuning pass (Rob, 2026-11-17); the QB overall peak was moved to 30-32._

## Early-decline guardrail — a 99-acceleration rookie (must be 97+ at 26)

| Age | Acceleration | Physical | Technical | Mental | Overall |
|---|---|---|---|---|---|
| 21 | 99.0 | 87.8 | 62.0 | 62.0 | 68.7 |
| 22 | 98.7 | 89.1 | 64.6 | 65.0 | 71.0 |
| 23 | 98.7 | 89.7 | 67.6 | 68.5 | 73.4 |
| 24 | 98.7 | 94.2 | 69.2 | 71.6 | 75.8 |
| 25 | 99.0 | 98.0 | 71.1 | 72.9 | 78.2 |
| 26 | 98.7 | 97.8 | 73.4 | 75.5 | 79.8 |
| 27 | 98.5 | 97.6 | 78.4 | 78.7 | 83.4 |
| 28 | 98.3 | 97.5 | 78.6 | 78.9 | 83.6 |
| 29 | 98.2 | 97.4 | 79.0 | 79.2 | 83.8 |
| 30 | 98.1 | 97.3 | 79.3 | 79.4 | 84.0 |

## Tracked players: medians by age (physical should turn first, technical keep growing, mental hold longest)

| Age | Players | Overall | Physical | Technical | Mental |
|---|---|---|---|---|---|
| 20 | 18 | 53.4 | 69.6 | 47.0 | 48.9 |
| 21 | 89 | 51.9 | 69.9 | 46.0 | 48.0 |
| 22 | 265 | 52.1 | 69.9 | 47.5 | 49.2 |
| 23 | 378 | 54.5 | 71.6 | 50.0 | 50.5 |
| 24 | 387 | 57.7 | 74.4 | 53.1 | 52.5 |
| 25 | 379 | 59.9 | 76.0 | 55.8 | 54.2 |
| 26 | 366 | 62.5 | 77.5 | 58.6 | 56.0 |
| 27 | 359 | 64.4 | 79.0 | 61.7 | 58.9 |
| 28 | 341 | 66.9 | 79.3 | 63.7 | 61.3 |
| 29 | 319 | 68.1 | 78.3 | 65.1 | 62.9 |
| 30 | 268 | 68.8 | 77.8 | 66.4 | 64.5 |
| 31 | 195 | 70.2 | 75.9 | 69.9 | 67.3 |
| 32 | 104 | 73.2 | 74.5 | 72.0 | 71.2 |
| 33 | 42 | 73.3 | 70.4 | 74.2 | 73.8 |
| 34 | 24 | 73.6 | 60.5 | 74.0 | 74.0 |
| 35 | 16 | 72.2 | 53.1 | 73.5 | 72.0 |
| 36 | 9 | 76.1 | 50.7 | 76.1 | 71.4 |
| 37 | 8 | 75.4 | 58.7 | 75.2 | 73.3 |
| 38 | 5 | 74.5 | 40.3 | 76.1 | 75.3 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Jake Winard | TE | Prime athlete | 46.8 (age 20) | 74.2 | +27.4 |
| Damian Coleings | TE | Balanced | 41.0 (age 22) | 68.4 | +27.4 |
| Taulia Caldham | ST | Balanced | 69.6 (age 20) | 93.2 | +23.6 |
| DaShawn Darland | OL | Balanced | 54.6 (age 20) | 78.2 | +23.6 |
| Darvaun Wenley | S | Balanced | 52.9 (age 20) | 76.3 | +23.4 |
| Kody Warden | TE | Ageless athlete | 50.0 (age 22) | 72.7 | +22.7 |
| Shanvin Wynard | DL | Technician | 45.6 (age 22) | 67.9 | +22.3 |
| Trevon Blackley | WR | Prime athlete | 55.2 (age 22) | 77.3 | +22.1 |
| Toks Caldburn | ST | Physical only | 67.9 (age 22) | 89.7 | +21.8 |
| Maurice Burer | CB | Prime athlete | 40.5 (age 22) | 62.2 | +21.7 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Brady Warren | S | Technician | 72.6 (age 26) | 65.3 | -7.3 |
| Benoit Gauthier | WR | Burner | 70.2 (age 23) | 67.4 | -2.8 |
| Dante Sutburn | CB | Balanced | 79.0 (age 23) | 76.2 | -2.8 |
| Viktor Nyström | CB | Prime athlete | 53.3 (age 21) | 50.6 | -2.7 |
| Wallace Shawell | ST | Prime athlete | 78.9 (age 27) | 77.9 | -1.0 |
| Kendrick Lamwell | S | Balanced | 67.5 (age 22) | 67.4 | -0.1 |
| Trerick Langburn | CB | Cerebral | 60.5 (age 23) | 61.1 | +0.6 |
| Bishop Brookell | ST | Burner | 85.1 (age 29) | 85.7 | +0.6 |
| Marvaun Marshbrook | DL | Late strength | 64.6 (age 24) | 65.9 | +1.3 |
| Gabriel Moreau | ST | Ageless athlete | 72.8 (age 31) | 74.2 | +1.4 |
