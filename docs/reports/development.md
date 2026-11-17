# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 400 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | 1.76 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.02 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 28.18 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 9.15 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.08 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 6 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.9 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Drafted | Released |
|---|---|---|---|---|---|---|---|
| 2027 | Las Vegas Neon | 70.2 | 26.7 | 5 | 108 | 224 | 157 |
| 2028 | Miami Sol | 71.1 | 26.9 | 9 | 119 | 224 | 153 |
| 2029 | Mexico City Quetzales | 71.8 | 27.2 | 16 | 113 | 224 | 158 |
| 2030 | Atlanta Firebirds | 72.4 | 27.4 | 25 | 117 | 224 | 178 |
| 2031 | Seattle Evergreens | 72.8 | 27.7 | 32 | 107 | 224 | 164 |
| 2032 | Atlanta Firebirds | 73.1 | 28 | 39 | 156 | 224 | 122 |
| 2033 | Chicago Blizzard | 73.1 | 28.1 | 41 | 155 | 224 | 131 |
| 2034 | Seattle Evergreens | 72.9 | 28.2 | 44 | 161 | 224 | 126 |
| 2035 | Boston Freedom | 72.7 | 28.3 | 42 | 189 | 224 | 118 |
| 2036 | Dallas Wranglers | 72.3 | 28.2 | 36 | 177 | 224 | 114 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 63.5 | 75 | 86 | 96 | 75.3 |
| RB | 96 | 55.5 | 69.5 | 81 | 91 | 68.8 |
| FB | 32 | 58.2 | 68 | 85.9 | 89 | 70 |
| WR | 192 | 64 | 72 | 83 | 94 | 72.5 |
| TE | 96 | 61 | 71 | 83 | 91 | 71 |
| OL | 288 | 64.7 | 75 | 85 | 96 | 75.1 |
| DL | 192 | 61 | 71 | 84 | 91 | 72 |
| Edge | 128 | 60 | 70 | 83.3 | 92 | 71.4 |
| LB | 160 | 59 | 69 | 81.1 | 96 | 70 |
| CB | 192 | 59 | 68 | 81 | 92 | 69.6 |
| S | 128 | 63 | 71 | 81 | 88 | 71.2 |
| ST | 96 | 59 | 72 | 87 | 95 | 72.6 |

## Review: retirement ages

_Every retirement during the soak (roster players and free agents)._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 2579 | 25 | 30 | 34 | 41 | 29.8 |
| QB | 107 | 24 | 31 | 35 | 38 | 30.3 |
| RB | 188 | 25 | 29 | 31 | 33 | 28.3 |
| FB | 54 | 25 | 30 | 33 | 34 | 29.4 |
| WR | 307 | 25 | 31 | 33 | 36 | 29.8 |
| TE | 146 | 25 | 30 | 33 | 37 | 29.8 |
| OL | 390 | 24 | 31 | 34 | 39 | 30.3 |
| DL | 323 | 25 | 31 | 33 | 36 | 29.8 |
| Edge | 195 | 26 | 31 | 33 | 35 | 30 |
| LB | 255 | 26 | 30 | 33 | 36 | 29.6 |
| CB | 328 | 26 | 30 | 32 | 35 | 29.3 |
| S | 210 | 26 | 31 | 33 | 36 | 29.9 |
| ST | 76 | 23 | 36 | 39.5 | 41 | 33.7 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 292 | 26 | 28 | 30.9 | 33 | 28.2 |
| QB | 18 | 28 | 29.5 | 32 | 32 | 29.7 |
| RB | 10 | 23 | 26 | 29 | 29 | 26.2 |
| FB | 2 | 25.4 | 27 | 28.6 | 29 | 27 |
| WR | 34 | 26 | 28 | 30 | 32 | 28.2 |
| TE | 20 | 26.9 | 28 | 30.1 | 31 | 28.5 |
| OL | 53 | 27 | 29 | 30 | 32 | 28.7 |
| DL | 38 | 25.7 | 27 | 30 | 31 | 27.7 |
| Edge | 23 | 27 | 28 | 31 | 31 | 28.6 |
| LB | 26 | 25.5 | 28 | 30 | 31 | 27.7 |
| CB | 35 | 25.4 | 27 | 28.6 | 30 | 26.9 |
| S | 23 | 27 | 29 | 31 | 33 | 28.6 |
| ST | 10 | 27.9 | 29 | 31.2 | 33 | 29.2 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 280 | 44 | 54 | 69.1 | 78 | 72.8 |
| 2029 | 280 | 44 | 54 | 69 | 79 | 72.2 |
| 2030 | 280 | 45 | 55 | 70 | 79 | 72.8 |
| 2031 | 280 | 44.9 | 55 | 70 | 79 | 72.8 |
| 2032 | 280 | 45 | 54 | 70 | 79 | 72.5 |
| 2033 | 280 | 44 | 55 | 70 | 78 | 73 |
| 2034 | 280 | 45 | 54.5 | 70 | 79 | 73 |
| 2035 | 280 | 44 | 55 | 69 | 79 | 72.3 |
| 2036 | 280 | 44 | 55 | 69 | 79 | 72.5 |
| 2037 | 280 | 45 | 54 | 69.1 | 79 | 72.8 |
| 2038 | 280 | 45 | 55 | 70 | 78 | 72.2 |

Prospects with potential 85+ per class: 16, 19, 17, 21, 21, 20, 24, 16, 20, 21, 24

## Review: tiebreaker steps used

_92 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| head_to_head | 25 |
| head_to_head_sweep | 21 |
| conference_record | 17 |
| division_record | 15 |
| strength_of_victory | 7 |
| common_games | 7 |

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
| 29 | 98.2 | 97.4 | 78.6 | 76.7 | 83.5 |
| 30 | 98.0 | 97.3 | 78.9 | 76.8 | 83.7 |

## Tracked players: medians by age (physical should turn first, technical keep growing, mental hold longest)

| Age | Players | Overall | Physical | Technical | Mental |
|---|---|---|---|---|---|
| 20 | 12 | 51.0 | 66.5 | 47.9 | 49.5 |
| 21 | 65 | 55.8 | 74.3 | 51.3 | 52.6 |
| 22 | 192 | 56.5 | 73.0 | 52.0 | 52.0 |
| 23 | 275 | 59.1 | 74.6 | 55.3 | 54.5 |
| 24 | 286 | 62.3 | 77.2 | 58.3 | 56.3 |
| 25 | 298 | 65.1 | 78.7 | 60.9 | 58.3 |
| 26 | 299 | 67.0 | 79.2 | 63.2 | 59.9 |
| 27 | 303 | 68.2 | 79.5 | 64.5 | 61.3 |
| 28 | 297 | 69.2 | 79.7 | 66.6 | 62.9 |
| 29 | 293 | 69.6 | 79.1 | 67.6 | 63.6 |
| 30 | 252 | 70.2 | 78.1 | 68.7 | 65.3 |
| 31 | 190 | 70.3 | 75.0 | 69.2 | 66.8 |
| 32 | 97 | 75.1 | 76.2 | 74.5 | 71.3 |
| 33 | 54 | 75.5 | 70.5 | 74.8 | 73.8 |
| 34 | 22 | 78.5 | 65.0 | 80.5 | 80.7 |
| 35 | 11 | 75.2 | 61.2 | 78.0 | 81.3 |
| 36 | 6 | 72.8 | 52.5 | 74.8 | 71.5 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Ricky Snead | WR | Balanced | 67.1 (age 21) | 90.7 | +23.6 |
| Josiah Calloway | WR | Cerebral | 65.4 (age 21) | 87.9 | +22.5 |
| Tanner Hadley | WR | Technician | 43.1 (age 22) | 65.0 | +21.9 |
| Parker Coker | S | Prime athlete | 59.0 (age 22) | 79.9 | +20.9 |
| Colton Hilliard | OL | Prime athlete | 69.1 (age 21) | 89.4 | +20.3 |
| Byron Barrow | OL | Late strength | 59.9 (age 22) | 79.7 | +19.8 |
| Terrell Ambrose | LB | Prime athlete | 42.8 (age 20) | 62.5 | +19.7 |
| Victor Corley | OL | Prime athlete | 66.3 (age 22) | 85.9 | +19.6 |
| Nathan Murdock | S | Balanced | 48.4 (age 21) | 68.0 | +19.6 |
| Preston Danforth | OL | Ageless athlete | 51.1 (age 21) | 70.5 | +19.4 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Dexter Atwood | Edge | Physical only | 74.6 (age 26) | 62.4 | -12.2 |
| Miles Knowles | Edge | Burner | 66.1 (age 23) | 58.7 | -7.4 |
| Callum Kavanagh | DL | Technician | 80.2 (age 26) | 77.0 | -3.2 |
| Alex Fontaine | ST | Balanced | 74.6 (age 28) | 71.7 | -2.9 |
| Jesse Dillard | OL | Technician | 78.1 (age 25) | 75.5 | -2.6 |
| Jay Nash | OL | Prime athlete | 87.4 (age 27) | 85.9 | -1.5 |
| Kelvin Glover | TE | Cerebral | 82.1 (age 26) | 81.0 | -1.1 |
| Carter Oliver | ST | Prime athlete | 67.7 (age 27) | 67.7 | 0.0 |
| Paul Redmond | S | Burner | 58.9 (age 22) | 59.9 | +1.0 |
| Kai Graves | OL | Cerebral | 54.2 (age 24) | 55.5 | +1.3 |
