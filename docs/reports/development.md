# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 400 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | 1.75 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.02 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 28.39 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 8.8 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.08 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 10 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.6 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Drafted | Released |
|---|---|---|---|---|---|---|---|
| 2027 | Cincinnati Monarchs | 70.3 | 26.7 | 3 | 114 | 224 | 155 |
| 2028 | Las Vegas Neon | 71.4 | 26.7 | 8 | 97 | 224 | 131 |
| 2029 | Toronto Voyageurs | 72.1 | 27.1 | 15 | 103 | 224 | 176 |
| 2030 | Houston Slicks | 72.7 | 27.5 | 25 | 134 | 224 | 163 |
| 2031 | Nashville Troubadours | 72.9 | 27.8 | 30 | 126 | 224 | 152 |
| 2032 | Paris Lumière | 73.1 | 28.1 | 33 | 138 | 224 | 121 |
| 2033 | Philadelphia Founders | 73.1 | 28.2 | 33 | 164 | 224 | 123 |
| 2034 | Miami Sol | 72.9 | 28.4 | 29 | 169 | 224 | 132 |
| 2035 | Toronto Voyageurs | 72.6 | 28.4 | 30 | 185 | 224 | 107 |
| 2036 | St. Louis Archers | 72.1 | 28.4 | 30 | 160 | 224 | 119 |

## Early-decline guardrail — a 99-acceleration rookie (must be 97+ at 26)

| Age | Acceleration | Physical | Technical | Mental | Overall |
|---|---|---|---|---|---|
| 21 | 99.0 | 87.8 | 62.0 | 62.0 | 69.2 |
| 22 | 98.7 | 89.1 | 64.6 | 64.7 | 71.4 |
| 23 | 98.7 | 89.7 | 67.5 | 68.0 | 73.7 |
| 24 | 98.7 | 93.7 | 69.1 | 70.6 | 76.0 |
| 25 | 99.0 | 98.0 | 71.0 | 71.7 | 78.5 |
| 26 | 98.7 | 97.7 | 72.9 | 73.6 | 79.8 |
| 27 | 98.5 | 97.6 | 77.9 | 76.1 | 83.4 |
| 28 | 98.3 | 97.5 | 78.1 | 76.2 | 83.5 |
| 29 | 98.2 | 97.4 | 78.3 | 77.0 | 83.6 |
| 30 | 98.1 | 97.3 | 78.3 | 77.0 | 83.6 |

## Tracked players: medians by age (physical should turn first, technical keep growing, mental hold longest)

| Age | Players | Overall | Physical | Technical | Mental |
|---|---|---|---|---|---|
| 20 | 12 | 54.0 | 70.6 | 47.6 | 50.5 |
| 21 | 57 | 56.1 | 73.2 | 50.3 | 49.9 |
| 22 | 194 | 56.5 | 73.2 | 51.8 | 51.3 |
| 23 | 271 | 58.5 | 74.8 | 53.6 | 53.5 |
| 24 | 289 | 61.3 | 77.7 | 57.1 | 56.1 |
| 25 | 288 | 64.0 | 79.8 | 60.0 | 57.8 |
| 26 | 291 | 66.7 | 81.0 | 62.4 | 59.0 |
| 27 | 303 | 68.9 | 80.8 | 65.5 | 60.8 |
| 28 | 293 | 69.6 | 79.8 | 66.6 | 62.0 |
| 29 | 280 | 70.0 | 79.3 | 67.5 | 63.6 |
| 30 | 241 | 71.3 | 77.8 | 68.6 | 65.1 |
| 31 | 188 | 70.4 | 76.6 | 69.0 | 66.7 |
| 32 | 93 | 72.6 | 72.6 | 70.9 | 68.6 |
| 33 | 48 | 74.8 | 70.5 | 74.2 | 72.6 |
| 34 | 24 | 77.2 | 64.7 | 78.7 | 75.9 |
| 35 | 17 | 79.6 | 62.5 | 79.6 | 78.6 |
| 36 | 10 | 79.6 | 55.6 | 79.7 | 75.8 |
| 37 | 5 | 80.1 | 53.1 | 80.1 | 79.0 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Micah Beckett | ST | Burner | 52.7 (age 24) | 84.0 | +31.3 |
| Wyatt Burkett | TE | Balanced | 46.6 (age 20) | 70.1 | +23.5 |
| Mario Danforth | WR | Technician | 57.6 (age 21) | 80.1 | +22.5 |
| Keon Waller | QB | Balanced | 60.9 (age 22) | 82.8 | +21.9 |
| Théo Lefèvre | ST | Prime athlete | 70.9 (age 22) | 92.8 | +21.9 |
| Ray Buckner | S | Balanced | 51.3 (age 21) | 72.6 | +21.3 |
| Travis Roach | DL | Balanced | 45.9 (age 20) | 66.7 | +20.8 |
| Chance Norwood | OL | Late strength | 63.0 (age 21) | 83.8 | +20.8 |
| Wyatt Emmons | Edge | Technician | 46.7 (age 22) | 67.4 | +20.7 |
| Micah Burris | FB | Technician | 40.9 (age 22) | 61.4 | +20.5 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Jerome Abbott | Edge | Burner | 64.2 (age 24) | 58.0 | -6.2 |
| Carter Moody | DL | Prime athlete | 75.8 (age 25) | 70.2 | -5.6 |
| Myles Drayton | DL | Burner | 74.8 (age 23) | 72.6 | -2.2 |
| Jaden Moody | QB | Burner | 67.0 (age 28) | 67.1 | +0.1 |
| Zaire Ashby | WR | Burner | 67.5 (age 22) | 68.0 | +0.5 |
| Peyton Ledbetter | OL | Balanced | 64.5 (age 23) | 65.3 | +0.8 |
| Samuel Mensah-Boateng | WR | Burner | 47.2 (age 21) | 48.7 | +1.5 |
| Theo Tate | Edge | Balanced | 58.7 (age 22) | 61.0 | +2.3 |
| Dallas Yates | WR | Burner | 65.8 (age 22) | 68.2 | +2.4 |
| Kevin Buckner | CB | Cerebral | 59.6 (age 23) | 62.9 | +3.3 |
