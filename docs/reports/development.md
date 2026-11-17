# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | 1.24 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.02 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 28.12 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 9 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.09 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 6 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.7 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |
|---|---|---|---|---|---|---|---|---|
| 2027 | Pittsburgh Forge | 70.6 | 26.6 | 13 | 104 | 0 | 224 | 165 |
| 2028 | Cleveland Iron | 71.7 | 26.7 | 18 | 117 | 73 | 224 | 139 |
| 2029 | Philadelphia Founders | 72.4 | 27.1 | 27 | 107 | 92 | 224 | 161 |
| 2030 | New York Skyline | 72.9 | 27.4 | 35 | 107 | 128 | 224 | 195 |
| 2031 | Mexico City Quetzales | 73.4 | 27.7 | 52 | 151 | 164 | 224 | 133 |
| 2032 | Atlanta Firebirds | 73.4 | 28 | 51 | 156 | 180 | 224 | 138 |
| 2033 | Minneapolis Pines | 73.2 | 28.2 | 48 | 154 | 207 | 224 | 154 |
| 2034 | Boston Freedom | 73.1 | 28.3 | 55 | 173 | 218 | 224 | 107 |
| 2035 | Denver Prospectors | 72.8 | 28.3 | 53 | 174 | 253 | 224 | 123 |
| 2036 | Detroit Chrome | 72.3 | 28.4 | 44 | 208 | 219 | 224 | 108 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 67 | 79 | 88 | 96 | 78 |
| RB | 96 | 56 | 66 | 81 | 93 | 67.1 |
| FB | 32 | 59.1 | 67.5 | 77.8 | 85 | 67.9 |
| WR | 192 | 61.1 | 72 | 84.9 | 94 | 72.4 |
| TE | 96 | 66.5 | 77 | 87 | 94 | 76.5 |
| OL | 288 | 63 | 76 | 87 | 97 | 75.3 |
| DL | 192 | 61 | 70 | 83.9 | 97 | 71.2 |
| Edge | 128 | 57.7 | 65 | 79.3 | 89 | 66.6 |
| LB | 160 | 59 | 67.5 | 81.1 | 95 | 69.4 |
| CB | 192 | 59 | 69 | 80.9 | 89 | 69.3 |
| S | 128 | 59 | 69 | 83 | 95 | 69.9 |
| ST | 96 | 60.5 | 77 | 86.5 | 96 | 75.7 |

## Review: retirement ages

_Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 1569 | 25 | 30 | 33 | 43 | 29.8 |
| QB | 36 | 23.5 | 28 | 34.5 | 38 | 28.8 |
| RB | 169 | 24 | 28 | 31 | 33 | 28 |
| FB | 45 | 28 | 31 | 33 | 35 | 30.5 |
| WR | 149 | 26 | 31 | 33 | 35 | 30.3 |
| TE | 82 | 24 | 29.5 | 33.9 | 35 | 29.2 |
| OL | 167 | 24 | 30 | 34 | 37 | 29.6 |
| DL | 200 | 24.9 | 31 | 34 | 36 | 30.1 |
| Edge | 143 | 25 | 31 | 33 | 35 | 29.7 |
| LB | 184 | 26 | 30 | 33 | 35 | 29.7 |
| CB | 229 | 26 | 30 | 32 | 34 | 29.5 |
| S | 113 | 26 | 31 | 33 | 36 | 30.4 |
| ST | 52 | 28.2 | 37 | 40.8 | 43 | 35.6 |

## Review: unsigned players leaving the league

_Free agents nobody signed who left (not retirements)._

| Who | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| unsigned, left the league | 1534 | 24 | 28 | 33 | 38 | 28.3 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 354 | 26.3 | 29 | 31 | 36 | 28.7 |
| QB | 24 | 29 | 31 | 32 | 32 | 30.6 |
| RB | 10 | 25.8 | 27.5 | 28.1 | 29 | 27.1 |
| FB | 4 | 29.3 | 30 | 30.7 | 31 | 30 |
| WR | 48 | 26 | 29 | 30 | 31 | 28.4 |
| TE | 16 | 27 | 29 | 30 | 31 | 28.6 |
| OL | 65 | 27 | 29 | 31 | 33 | 29.2 |
| DL | 38 | 27 | 29 | 31 | 32 | 29 |
| Edge | 29 | 27 | 29 | 30 | 31 | 28.6 |
| LB | 32 | 26.1 | 28 | 29 | 29 | 27.9 |
| CB | 40 | 26 | 27 | 29 | 30 | 27.3 |
| S | 33 | 26.2 | 28 | 30 | 33 | 28.3 |
| ST | 15 | 27 | 29 | 33.6 | 36 | 30.1 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 41 | 50 | 68 | 79 | 73 |
| 2029 | 384 | 40 | 49 | 67 | 79 | 72.5 |
| 2030 | 384 | 41 | 50 | 67 | 79 | 72.8 |
| 2031 | 384 | 42 | 50 | 68 | 79 | 72.7 |
| 2032 | 384 | 40 | 49 | 66 | 76 | 71.3 |
| 2033 | 384 | 42 | 50 | 69 | 79 | 74.1 |
| 2034 | 384 | 43 | 51 | 69.7 | 79 | 74.7 |
| 2035 | 384 | 42 | 50 | 68 | 79 | 73.4 |
| 2036 | 384 | 41.3 | 50 | 69 | 79 | 73.3 |
| 2037 | 384 | 43 | 51 | 70 | 79 | 73.5 |
| 2038 | 384 | 42 | 50 | 66 | 79 | 73 |

Prospects with potential 85+ per class: 23, 28, 26, 25, 16, 34, 39, 29, 25, 30, 22

## Review: tiebreaker steps used

_85 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| head_to_head | 21 |
| head_to_head_sweep | 18 |
| division_record | 16 |
| conference_record | 15 |
| common_games | 11 |
| strength_of_victory | 4 |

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
| 23 | 375 | 54.2 | 71.1 | 49.8 | 50.5 |
| 24 | 385 | 58.0 | 73.5 | 54.5 | 53.3 |
| 25 | 374 | 61.5 | 77.8 | 57.8 | 55.5 |
| 26 | 372 | 64.0 | 80.2 | 61.1 | 58.0 |
| 27 | 370 | 66.8 | 80.8 | 63.3 | 60.0 |
| 28 | 350 | 68.3 | 80.9 | 65.1 | 62.0 |
| 29 | 323 | 69.6 | 80.8 | 66.5 | 63.9 |
| 30 | 275 | 70.0 | 79.3 | 67.5 | 64.9 |
| 31 | 212 | 70.7 | 75.8 | 69.0 | 66.7 |
| 32 | 108 | 71.2 | 70.3 | 70.7 | 70.4 |
| 33 | 49 | 71.8 | 68.5 | 72.5 | 71.8 |
| 34 | 21 | 70.5 | 63.3 | 73.6 | 74.4 |
| 35 | 15 | 72.5 | 52.6 | 72.5 | 73.1 |
| 36 | 6 | 68.3 | 43.8 | 70.3 | 68.9 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Jake Winard | TE | Prime athlete | 46.8 (age 20) | 74.4 | +27.6 |
| Trerick Drake | TE | Ageless athlete | 50.3 (age 22) | 77.8 | +27.5 |
| Femi Radlow | CB | Ageless athlete | 56.8 (age 21) | 79.7 | +22.9 |
| Shanvin Wynard | DL | Technician | 45.6 (age 22) | 68.5 | +22.9 |
| Taulia Caldham | ST | Balanced | 69.6 (age 20) | 92.0 | +22.4 |
| Kody Warden | TE | Ageless athlete | 50.0 (age 22) | 72.3 | +22.3 |
| Damian Temlow | Edge | Late strength | 62.4 (age 22) | 84.1 | +21.7 |
| Jake Sherstone | CB | Ageless athlete | 47.4 (age 21) | 68.4 | +21.0 |
| Kasey Winters | OL | Prime athlete | 56.0 (age 22) | 76.5 | +20.5 |
| Zeke Morhurst | QB | Balanced | 34.8 (age 21) | 55.1 | +20.3 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Jayshawn Lyles | S | Burner | 77.3 (age 26) | 64.0 | -13.3 |
| Cesar Wooten | DL | Technician | 72.2 (age 27) | 67.6 | -4.6 |
| Tremarcus Marshby | RB | Balanced | 61.2 (age 23) | 56.7 | -4.5 |
| Perry Wynsley | WR | Balanced | 72.9 (age 24) | 68.4 | -4.5 |
| Parker Atherden | LB | Cerebral | 66.2 (age 24) | 62.4 | -3.8 |
| Jaymond Taufa | S | Technician | 75.7 (age 24) | 72.9 | -2.8 |
| Edgar Bramwood | OL | Cerebral | 89.5 (age 26) | 87.1 | -2.4 |
| Tremayne Wilmore | OL | Prime athlete | 51.8 (age 23) | 50.8 | -1.0 |
| DeVaun Lane | ST | Late strength | 82.3 (age 29) | 82.8 | +0.5 |
| Trerick Langburn | CB | Cerebral | 60.5 (age 23) | 61.2 | +0.7 |
