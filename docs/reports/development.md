# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | 2.07 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.04 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 28.24 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 9.2 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.08 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 5 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.8 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |
|---|---|---|---|---|---|---|---|---|
| 2027 | Las Vegas Neon | 70.2 | 26.8 | 6 | 105 | 0 | 224 | 168 |
| 2028 | Miami Sol | 71.2 | 26.8 | 12 | 117 | 77 | 224 | 148 |
| 2029 | Mexico City Quetzales | 71.9 | 27.2 | 14 | 104 | 105 | 224 | 156 |
| 2030 | Dallas Wranglers | 72.5 | 27.5 | 26 | 119 | 119 | 224 | 185 |
| 2031 | Vancouver Orcas | 73 | 27.8 | 35 | 123 | 167 | 224 | 152 |
| 2032 | Minneapolis Pines | 73.3 | 28 | 48 | 137 | 205 | 224 | 143 |
| 2033 | New York Skyline | 73.4 | 28.3 | 54 | 146 | 197 | 224 | 151 |
| 2034 | Seattle Evergreens | 73.3 | 28.4 | 61 | 182 | 230 | 224 | 129 |
| 2035 | New York Skyline | 73 | 28.4 | 67 | 182 | 238 | 224 | 104 |
| 2036 | Denver Prospectors | 72.7 | 28.4 | 58 | 199 | 216 | 224 | 115 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 65 | 79 | 88.5 | 97 | 78.1 |
| RB | 96 | 58.5 | 69.5 | 84.5 | 93 | 70.2 |
| FB | 32 | 59.1 | 71 | 85 | 88 | 70.8 |
| WR | 192 | 60 | 69 | 84 | 94 | 70.6 |
| TE | 96 | 61.5 | 71 | 84 | 97 | 72.5 |
| OL | 288 | 64.7 | 75.5 | 87 | 97 | 75.5 |
| DL | 192 | 62 | 71 | 84 | 92 | 72.2 |
| Edge | 128 | 61 | 71.5 | 85 | 90 | 72 |
| LB | 160 | 61.9 | 70 | 82.1 | 93 | 70.8 |
| CB | 192 | 59 | 66 | 80.9 | 92 | 68.4 |
| S | 128 | 62 | 72 | 83.3 | 94 | 72.7 |
| ST | 96 | 59.5 | 71 | 88 | 98 | 72.2 |

## Review: retirement ages

_Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 1521 | 25 | 30 | 34 | 41 | 30 |
| QB | 37 | 23.6 | 29 | 34.8 | 36 | 28.6 |
| RB | 163 | 25 | 28 | 31 | 33 | 28.1 |
| FB | 37 | 28 | 32 | 34 | 36 | 31.2 |
| WR | 185 | 25.4 | 31 | 33 | 35 | 30.1 |
| TE | 88 | 24 | 31 | 33 | 35 | 30.1 |
| OL | 169 | 24 | 31 | 35 | 37 | 30.2 |
| DL | 178 | 26.7 | 31 | 34 | 37 | 30.5 |
| Edge | 101 | 24 | 31 | 33 | 36 | 30.2 |
| LB | 175 | 26 | 30 | 33 | 36 | 29.8 |
| CB | 221 | 25 | 30 | 33 | 35 | 29.6 |
| S | 112 | 25.1 | 31 | 33 | 38 | 30.2 |
| ST | 55 | 33 | 37 | 39.6 | 41 | 36.3 |

## Review: unsigned players leaving the league

_Free agents nobody signed who left (not retirements)._

| Who | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| unsigned, left the league | 1554 | 24 | 29 | 33 | 38 | 28.3 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 370 | 27 | 29 | 31 | 36 | 28.7 |
| QB | 19 | 30 | 31 | 34 | 35 | 31.3 |
| RB | 12 | 24.1 | 28 | 28.9 | 29 | 26.9 |
| FB | 6 | 28 | 29 | 31 | 32 | 29.3 |
| WR | 39 | 26.8 | 28 | 31 | 32 | 28.5 |
| TE | 23 | 27 | 29 | 30.8 | 31 | 28.8 |
| OL | 68 | 27 | 29 | 31 | 32 | 28.9 |
| DL | 47 | 27 | 28 | 31 | 31 | 28.7 |
| Edge | 32 | 26 | 28 | 30 | 31 | 28.1 |
| LB | 33 | 27 | 28 | 30 | 31 | 28.3 |
| CB | 47 | 26 | 28 | 30 | 32 | 28.2 |
| S | 29 | 26 | 29 | 31 | 32 | 28.6 |
| ST | 15 | 29 | 30 | 33.6 | 36 | 31 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 42 | 50 | 68.7 | 79 | 72.9 |
| 2029 | 384 | 40 | 49 | 65 | 79 | 72.3 |
| 2030 | 384 | 41 | 49 | 68 | 79 | 72.9 |
| 2031 | 384 | 43 | 51 | 68 | 79 | 74.2 |
| 2032 | 384 | 42.3 | 52 | 68 | 79 | 73.7 |
| 2033 | 384 | 42 | 50 | 68 | 79 | 73.1 |
| 2034 | 384 | 42 | 50 | 68 | 79 | 73 |
| 2035 | 384 | 43 | 51 | 69 | 79 | 74.3 |
| 2036 | 384 | 42 | 50 | 68 | 79 | 73.9 |
| 2037 | 384 | 42 | 50 | 67 | 79 | 73.8 |
| 2038 | 384 | 40 | 48 | 68 | 79 | 72.8 |

Prospects with potential 85+ per class: 29, 20, 21, 29, 17, 23, 8, 28, 26, 22, 26

## Review: tiebreaker steps used

_87 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| head_to_head | 26 |
| division_record | 19 |
| conference_record | 17 |
| strength_of_victory | 11 |
| head_to_head_sweep | 8 |
| common_games | 6 |

_Position ages (peak and peak end per area) are placeholders awaiting a tuning pass (Rob, 2026-11-17); the QB overall peak was moved to 30-32._

## Early-decline guardrail — a 99-acceleration rookie (must be 97+ at 26)

| Age | Acceleration | Physical | Technical | Mental | Overall |
|---|---|---|---|---|---|
| 21 | 99.0 | 87.8 | 62.0 | 62.0 | 68.7 |
| 22 | 98.7 | 89.1 | 64.6 | 64.7 | 71.0 |
| 23 | 98.7 | 89.7 | 67.6 | 68.0 | 73.3 |
| 24 | 98.7 | 94.2 | 69.2 | 70.7 | 75.8 |
| 25 | 99.0 | 98.0 | 71.1 | 71.9 | 78.1 |
| 26 | 98.7 | 97.8 | 73.4 | 74.2 | 79.8 |
| 27 | 98.4 | 97.6 | 78.4 | 76.6 | 83.4 |
| 28 | 98.3 | 97.5 | 78.6 | 76.7 | 83.5 |
| 29 | 98.2 | 97.4 | 79.0 | 77.1 | 83.7 |
| 30 | 98.0 | 97.3 | 79.3 | 77.3 | 83.9 |

## Tracked players: medians by age (physical should turn first, technical keep growing, mental hold longest)

| Age | Players | Overall | Physical | Technical | Mental |
|---|---|---|---|---|---|
| 20 | 19 | 50.6 | 65.0 | 43.7 | 46.6 |
| 21 | 102 | 51.8 | 68.8 | 46.9 | 50.1 |
| 22 | 259 | 51.9 | 70.9 | 47.1 | 49.4 |
| 23 | 369 | 53.8 | 72.2 | 49.5 | 51.1 |
| 24 | 383 | 57.1 | 75.9 | 51.9 | 52.8 |
| 25 | 383 | 60.7 | 78.1 | 55.8 | 55.3 |
| 26 | 380 | 63.0 | 78.5 | 58.6 | 57.8 |
| 27 | 388 | 64.3 | 79.0 | 60.7 | 59.2 |
| 28 | 368 | 66.5 | 79.2 | 63.2 | 60.6 |
| 29 | 339 | 67.7 | 79.8 | 65.0 | 62.4 |
| 30 | 274 | 69.9 | 79.5 | 67.3 | 63.8 |
| 31 | 195 | 70.4 | 77.6 | 68.5 | 66.0 |
| 32 | 102 | 72.9 | 76.8 | 71.9 | 71.1 |
| 33 | 50 | 72.8 | 71.7 | 73.6 | 73.6 |
| 34 | 27 | 72.6 | 66.2 | 75.1 | 74.5 |
| 35 | 15 | 71.7 | 60.5 | 71.7 | 71.4 |
| 36 | 12 | 71.5 | 51.4 | 72.8 | 72.6 |
| 37 | 6 | 70.7 | 45.3 | 71.3 | 67.4 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Dashawn Chesterworth | LB | Late strength | 45.5 (age 21) | 70.4 | +24.9 |
| Nolan Langwick | Edge | Physical only | 61.8 (age 23) | 85.1 | +23.3 |
| Tevita Pryce | OL | Burner | 65.9 (age 21) | 88.2 | +22.3 |
| Hakeem Thornworth | ST | Balanced | 49.0 (age 22) | 71.0 | +22.0 |
| Kenneth McKay | CB | Prime athlete | 60.4 (age 23) | 82.0 | +21.6 |
| Jamond Barkbrook | LB | Technician | 52.7 (age 22) | 74.0 | +21.3 |
| Steven Penmore | WR | Cerebral | 71.1 (age 21) | 92.2 | +21.1 |
| DaRon Kelstone | TE | Balanced | 48.1 (age 22) | 68.4 | +20.3 |
| Callum Ashworth | DL | Balanced | 52.1 (age 23) | 72.4 | +20.3 |
| Vicente Gallagher | OL | Balanced | 60.5 (age 21) | 80.3 | +19.8 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Alonzo Lindlow | DL | Prime athlete | 76.6 (age 27) | 72.4 | -4.2 |
| Vicente Presward | CB | Burner | 61.3 (age 22) | 57.5 | -3.8 |
| Clint Caldings | ST | Balanced | 74.6 (age 28) | 70.8 | -3.8 |
| Clinton Ellberg | OL | Prime athlete | 87.4 (age 27) | 85.4 | -2.0 |
| Kemari Darby | Edge | Ageless athlete | 67.2 (age 25) | 66.4 | -0.8 |
| Terrius Stocklow | ST | Physical only | 71.0 (age 29) | 70.6 | -0.4 |
| Eli Goldham | WR | Technician | 63.6 (age 24) | 64.0 | +0.4 |
| Diego Ochoa | LB | Balanced | 64.2 (age 23) | 64.7 | +0.5 |
| Preston Cliffmont | ST | Prime athlete | 67.7 (age 27) | 68.7 | +1.0 |
| Ralon Knightmore | WR | Physical only | 69.9 (age 23) | 71.6 | +1.7 |
