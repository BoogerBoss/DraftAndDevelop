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
