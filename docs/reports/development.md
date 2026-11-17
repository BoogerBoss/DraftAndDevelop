# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | 1.09 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.03 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 28.16 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 9.1 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.08 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 6 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.8 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |
|---|---|---|---|---|---|---|---|---|
| 2027 | Pittsburgh Forge | 70.6 | 26.6 | 13 | 104 | 0 | 224 | 173 |
| 2028 | Cleveland Iron | 71.6 | 26.7 | 18 | 113 | 79 | 224 | 139 |
| 2029 | Philadelphia Founders | 72.4 | 27.1 | 27 | 116 | 99 | 224 | 156 |
| 2030 | Chicago Blizzard | 72.9 | 27.4 | 40 | 107 | 109 | 224 | 175 |
| 2031 | London Swans | 73.5 | 27.8 | 52 | 132 | 156 | 224 | 164 |
| 2032 | St. Louis Archers | 73.7 | 28 | 62 | 137 | 212 | 224 | 152 |
| 2033 | Kansas City Twisters | 73.7 | 28.2 | 62 | 162 | 238 | 224 | 120 |
| 2034 | Paris Lumière | 73.5 | 28.3 | 70 | 167 | 210 | 224 | 117 |
| 2035 | Detroit Chrome | 73 | 28.3 | 65 | 191 | 239 | 224 | 115 |
| 2036 | Cleveland Iron | 72.2 | 28.3 | 57 | 198 | 201 | 224 | 101 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 69 | 79.5 | 89 | 96 | 78.9 |
| RB | 96 | 56 | 68 | 81.5 | 91 | 67.9 |
| FB | 32 | 59 | 68.5 | 84.7 | 88 | 70 |
| WR | 192 | 60 | 70.5 | 82 | 92 | 70.8 |
| TE | 96 | 64.5 | 75 | 87 | 94 | 75 |
| OL | 288 | 64 | 76 | 87 | 96 | 75.7 |
| DL | 192 | 63 | 70 | 82 | 94 | 71.5 |
| Edge | 128 | 56 | 65 | 82.3 | 93 | 67.4 |
| LB | 160 | 58 | 68 | 86 | 94 | 70.1 |
| CB | 192 | 58 | 65 | 79 | 89 | 66.9 |
| S | 128 | 62.7 | 73 | 84.3 | 90 | 72.9 |
| ST | 96 | 58 | 73.5 | 85.5 | 97 | 72.1 |

## Review: retirement ages

_Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 1543 | 25 | 30 | 34 | 43 | 29.9 |
| QB | 32 | 24 | 26.5 | 35 | 39 | 28.8 |
| RB | 165 | 24 | 28 | 31 | 33 | 28.1 |
| FB | 44 | 26 | 31 | 34 | 35 | 30.5 |
| WR | 163 | 25 | 30 | 33 | 35 | 29.7 |
| TE | 81 | 24 | 30 | 34 | 35 | 29.6 |
| OL | 160 | 24 | 31 | 35 | 37 | 29.9 |
| DL | 185 | 25.4 | 31 | 34 | 35 | 30.6 |
| Edge | 130 | 26 | 31 | 33 | 34 | 30 |
| LB | 198 | 26 | 30 | 33 | 34 | 29.5 |
| CB | 202 | 26 | 30 | 32.9 | 34 | 29.7 |
| S | 113 | 25.2 | 31 | 34 | 35 | 30.2 |
| ST | 70 | 27.9 | 35.5 | 39 | 43 | 34.6 |

## Review: unsigned players leaving the league

_Free agents nobody signed who left (not retirements)._

| Who | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| unsigned, left the league | 1543 | 24 | 28 | 32 | 38 | 28.3 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 369 | 26 | 28 | 31 | 35 | 28.5 |
| QB | 21 | 30 | 31 | 32 | 35 | 30.9 |
| RB | 16 | 24 | 27 | 28.5 | 29 | 26.7 |
| FB | 8 | 28 | 29.5 | 30.3 | 31 | 29.4 |
| WR | 42 | 27 | 28 | 30 | 32 | 28.4 |
| TE | 20 | 26 | 29 | 30.1 | 31 | 28.4 |
| OL | 66 | 27 | 29 | 31 | 33 | 29.2 |
| DL | 41 | 27 | 29 | 31 | 32 | 28.9 |
| Edge | 33 | 26 | 28 | 30 | 31 | 28.2 |
| LB | 32 | 26 | 28 | 29 | 29 | 27.6 |
| CB | 46 | 26 | 27 | 29 | 30 | 27.2 |
| S | 30 | 27 | 28 | 30 | 31 | 28 |
| ST | 14 | 27 | 29 | 34 | 35 | 30.1 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 41 | 50 | 68 | 79 | 73 |
| 2029 | 384 | 40 | 49 | 67 | 79 | 72.5 |
| 2030 | 384 | 41 | 50 | 67 | 79 | 72.8 |
| 2031 | 384 | 42 | 50 | 68 | 79 | 74 |
| 2032 | 384 | 41.3 | 50 | 67.7 | 79 | 72.8 |
| 2033 | 384 | 41.3 | 50 | 68 | 79 | 72.8 |
| 2034 | 384 | 43 | 51 | 69 | 79 | 74.6 |
| 2035 | 384 | 41 | 50 | 67 | 79 | 72.7 |
| 2036 | 384 | 42 | 50 | 67 | 79 | 72.4 |
| 2037 | 384 | 41 | 50 | 68 | 79 | 73.5 |
| 2038 | 384 | 42 | 50 | 68 | 79 | 73.4 |

Prospects with potential 85+ per class: 23, 28, 26, 27, 14, 21, 29, 20, 21, 26, 20

## Review: tiebreaker steps used

_87 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| head_to_head | 24 |
| division_record | 22 |
| conference_record | 17 |
| head_to_head_sweep | 10 |
| strength_of_victory | 7 |
| common_games | 6 |
| strength_of_schedule | 1 |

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
| 21 | 88 | 51.8 | 69.8 | 45.8 | 47.5 |
| 22 | 262 | 52.0 | 69.5 | 47.0 | 49.0 |
| 23 | 376 | 54.2 | 71.2 | 49.8 | 50.5 |
| 24 | 385 | 58.1 | 73.3 | 54.5 | 53.2 |
| 25 | 375 | 61.6 | 77.4 | 57.6 | 55.5 |
| 26 | 380 | 63.7 | 78.2 | 60.3 | 57.1 |
| 27 | 374 | 66.7 | 79.8 | 63.5 | 59.4 |
| 28 | 354 | 69.3 | 80.2 | 65.4 | 62.1 |
| 29 | 327 | 69.9 | 81.1 | 66.6 | 64.1 |
| 30 | 272 | 71.3 | 80.2 | 68.6 | 65.2 |
| 31 | 208 | 72.2 | 76.3 | 70.2 | 67.9 |
| 32 | 102 | 73.1 | 75.2 | 72.0 | 71.3 |
| 33 | 54 | 72.6 | 72.3 | 72.7 | 73.8 |
| 34 | 28 | 71.3 | 63.3 | 73.5 | 72.5 |
| 35 | 17 | 69.3 | 52.8 | 73.7 | 72.8 |
| 36 | 6 | 78.0 | 45.2 | 79.7 | 72.4 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Trerick Drake | TE | Ageless athlete | 50.3 (age 22) | 78.2 | +27.9 |
| Jake Winard | TE | Prime athlete | 46.8 (age 20) | 74.2 | +27.4 |
| Damian Coleings | TE | Balanced | 41.0 (age 22) | 65.7 | +24.7 |
| Taulia Caldham | ST | Balanced | 69.6 (age 20) | 93.5 | +23.9 |
| Toks Caldburn | ST | Physical only | 67.9 (age 22) | 91.4 | +23.5 |
| Darvaun Wenley | S | Balanced | 52.9 (age 20) | 75.8 | +22.9 |
| Shanvin Wynard | DL | Technician | 45.6 (age 22) | 68.3 | +22.7 |
| Trevon Blackley | WR | Prime athlete | 55.2 (age 22) | 76.5 | +21.3 |
| Kasey Winters | OL | Prime athlete | 56.0 (age 22) | 77.2 | +21.2 |
| Damian Temlow | Edge | Late strength | 62.4 (age 22) | 83.6 | +21.2 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Atticus Burks | S | Balanced | 79.1 (age 26) | 52.0 | -27.1 |
| Viktor Nyström | CB | Prime athlete | 53.3 (age 21) | 33.4 | -19.9 |
| Jevon Bridgeworth | DL | Prime athlete | 75.7 (age 26) | 60.3 | -15.4 |
| Semisi Knightsley | LB | Cerebral | 76.2 (age 25) | 62.2 | -14.0 |
| Jordan Radmont | S | Burner | 55.5 (age 22) | 46.2 | -9.3 |
| Tunde Crawings | WR | Burner | 46.6 (age 22) | 37.5 | -9.1 |
| Jaden Langham | Edge | Balanced | 67.7 (age 23) | 59.2 | -8.5 |
| Terrance Amadi | CB | Burner | 59.6 (age 22) | 52.6 | -7.0 |
| Raarius Benward | WR | Technician | 71.6 (age 26) | 64.7 | -6.9 |
| Tervonte Rowe | LB | Technician | 68.3 (age 23) | 63.7 | -4.6 |
