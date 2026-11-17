# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | 0.98 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.02 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 27.81 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 9.25 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.09 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 5 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.75 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |
|---|---|---|---|---|---|---|---|---|
| 2027 | Pittsburgh Forge | 70.6 | 27.7 | 3 | 172 | 0 | 224 | 164 |
| 2028 | Miami Sol | 70.8 | 27.2 | 10 | 147 | 95 | 224 | 124 |
| 2029 | Carolina Charm | 71.1 | 27.3 | 21 | 125 | 97 | 224 | 130 |
| 2030 | Boston Freedom | 71.7 | 27.5 | 26 | 132 | 103 | 224 | 168 |
| 2031 | New York Skyline | 72.1 | 27.7 | 30 | 136 | 144 | 224 | 151 |
| 2032 | Toronto Voyageurs | 72.3 | 27.9 | 36 | 169 | 161 | 224 | 110 |
| 2033 | Munich Monks | 72.1 | 27.9 | 37 | 149 | 172 | 224 | 141 |
| 2034 | Vancouver Orcas | 72.1 | 28 | 37 | 160 | 224 | 224 | 130 |
| 2035 | Denver Prospectors | 72 | 28 | 39 | 193 | 222 | 224 | 122 |
| 2036 | DC Statesmen | 71.7 | 27.9 | 35 | 167 | 223 | 224 | 128 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 62 | 74 | 85 | 94 | 73.7 |
| RB | 96 | 56 | 63 | 75.5 | 94 | 65 |
| FB | 32 | 64 | 69 | 82 | 85 | 71.7 |
| WR | 192 | 61.2 | 72 | 82.9 | 94 | 72.4 |
| TE | 96 | 65.5 | 77 | 88 | 93 | 77 |
| OL | 288 | 64 | 74 | 84.3 | 93 | 74.1 |
| DL | 192 | 61 | 71 | 84 | 95 | 71.8 |
| Edge | 128 | 60 | 68 | 82 | 92 | 69.3 |
| LB | 160 | 60 | 68 | 81.1 | 95 | 69.5 |
| CB | 192 | 59 | 69 | 83 | 92 | 69.7 |
| S | 128 | 62 | 72 | 85 | 95 | 72.9 |
| ST | 96 | 56.5 | 68 | 85 | 93 | 69.5 |

## Review: retirement ages

_Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 1686 | 25 | 31 | 35 | 42 | 30.4 |
| QB | 54 | 23 | 31 | 36 | 40 | 29.9 |
| RB | 169 | 24.8 | 28 | 31 | 37 | 28.2 |
| FB | 38 | 28.1 | 32 | 34 | 37 | 31.3 |
| WR | 179 | 25 | 31 | 34 | 39 | 30.3 |
| TE | 80 | 25 | 30.5 | 33.1 | 37 | 29.7 |
| OL | 211 | 24 | 32 | 35 | 37 | 30.7 |
| DL | 195 | 26 | 31 | 34 | 37 | 31 |
| Edge | 131 | 26 | 31 | 34 | 38 | 30.5 |
| LB | 208 | 26 | 30 | 33 | 38 | 29.8 |
| CB | 204 | 26 | 30 | 33 | 38 | 29.9 |
| S | 132 | 25 | 31 | 34 | 38 | 30.5 |
| ST | 85 | 28.4 | 37 | 40 | 42 | 36 |

## Review: unsigned players leaving the league

_Free agents nobody signed who left (not retirements)._

| Who | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| unsigned, left the league | 1441 | 24 | 29 | 33 | 40 | 28.6 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 348 | 27 | 28.5 | 31 | 39 | 28.6 |
| QB | 25 | 29 | 31 | 32 | 33 | 30.6 |
| RB | 12 | 26.1 | 27 | 28 | 29 | 27.2 |
| FB | 9 | 26.8 | 28 | 30 | 30 | 28.2 |
| WR | 44 | 27 | 28 | 30 | 32 | 28.4 |
| TE | 22 | 26.1 | 29 | 30.9 | 31 | 28.7 |
| OL | 63 | 27 | 29 | 31 | 32 | 29.1 |
| DL | 40 | 27 | 29 | 31 | 32 | 28.8 |
| Edge | 25 | 27 | 28 | 30 | 31 | 28.2 |
| LB | 27 | 25 | 28 | 29 | 30 | 27.6 |
| CB | 41 | 26 | 27 | 29 | 30 | 27.4 |
| S | 27 | 26.6 | 28 | 30 | 30 | 28.2 |
| ST | 13 | 30 | 31 | 37.4 | 39 | 32.4 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 41 | 50 | 68 | 79 | 73 |
| 2029 | 384 | 40 | 49 | 67 | 79 | 72.5 |
| 2030 | 384 | 43 | 51 | 68.7 | 79 | 74 |
| 2031 | 384 | 42 | 50 | 67 | 77 | 72.6 |
| 2032 | 384 | 43 | 51 | 69 | 79 | 73.5 |
| 2033 | 384 | 40 | 48.5 | 66 | 79 | 71.6 |
| 2034 | 384 | 43 | 52 | 69 | 79 | 74.1 |
| 2035 | 384 | 42 | 50 | 68 | 79 | 72.9 |
| 2036 | 384 | 41 | 50 | 67.7 | 78 | 73 |
| 2037 | 384 | 43 | 51 | 69 | 79 | 74.2 |
| 2038 | 384 | 42 | 50 | 67 | 77 | 72.4 |

Prospects with potential 85+ per class: 23, 28, 23, 22, 24, 23, 33, 21, 28, 35, 20

## Review: tiebreaker steps used

_77 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| division_record | 20 |
| head_to_head | 18 |
| conference_record | 14 |
| head_to_head_sweep | 12 |
| common_games | 9 |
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
| 22 | 265 | 52.1 | 69.8 | 47.5 | 49.2 |
| 23 | 373 | 54.5 | 71.4 | 50.0 | 50.5 |
| 24 | 382 | 58.3 | 74.5 | 54.2 | 53.4 |
| 25 | 362 | 60.8 | 77.7 | 57.0 | 55.6 |
| 26 | 369 | 63.6 | 79.2 | 60.9 | 58.2 |
| 27 | 365 | 66.0 | 79.8 | 62.6 | 61.2 |
| 28 | 345 | 68.2 | 79.6 | 64.8 | 62.3 |
| 29 | 316 | 69.5 | 80.5 | 66.0 | 63.8 |
| 30 | 276 | 70.2 | 79.8 | 67.7 | 65.8 |
| 31 | 205 | 71.6 | 76.7 | 70.7 | 67.8 |
| 32 | 101 | 71.8 | 74.5 | 71.8 | 70.0 |
| 33 | 45 | 71.9 | 70.7 | 71.5 | 73.4 |
| 34 | 22 | 77.0 | 61.5 | 81.2 | 78.5 |
| 35 | 18 | 76.7 | 58.2 | 79.3 | 77.2 |
| 36 | 11 | 73.8 | 46.5 | 72.9 | 70.1 |
| 37 | 6 | 73.0 | 50.9 | 73.0 | 71.8 |
| 38 | 5 | 77.4 | 51.9 | 77.2 | 73.5 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Trerick Drake | TE | Ageless athlete | 50.3 (age 22) | 79.9 | +29.6 |
| Jake Winard | TE | Prime athlete | 46.8 (age 20) | 74.6 | +27.8 |
| DaShawn Darland | OL | Balanced | 54.6 (age 20) | 78.9 | +24.3 |
| Shanvin Wynard | DL | Technician | 45.6 (age 22) | 69.9 | +24.3 |
| Damian Temlow | Edge | Late strength | 62.4 (age 22) | 85.5 | +23.1 |
| Darvaun Wenley | S | Balanced | 52.9 (age 20) | 75.8 | +22.9 |
| Femi Radlow | CB | Ageless athlete | 56.8 (age 21) | 79.5 | +22.7 |
| Toks Caldburn | ST | Physical only | 67.9 (age 22) | 90.3 | +22.4 |
| Trevon Blackley | WR | Prime athlete | 55.2 (age 22) | 77.6 | +22.4 |
| Israel Rockbrook | QB | Balanced | 51.8 (age 21) | 72.4 | +20.6 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Tunde Crawings | WR | Burner | 46.6 (age 22) | 35.3 | -11.3 |
| DeVonte Welch | DL | Cerebral | 86.3 (age 26) | 78.3 | -8.0 |
| Jaden Langham | Edge | Balanced | 67.7 (age 23) | 62.9 | -4.8 |
| Cameron Caldton | ST | Late strength | 71.5 (age 30) | 66.8 | -4.7 |
| Trerick Langburn | CB | Cerebral | 60.5 (age 23) | 58.6 | -1.9 |
| Art Walcott | WR | Ageless athlete | 82.6 (age 26) | 81.0 | -1.6 |
| Deacon Eastby | Edge | Cerebral | 86.9 (age 23) | 85.4 | -1.5 |
| Wallace Shawell | ST | Prime athlete | 76.7 (age 27) | 76.0 | -0.7 |
| Felix Gagnon | QB | Balanced | 77.5 (age 29) | 77.4 | -0.1 |
| Shanmar Kelberg | Edge | Physical only | 64.2 (age 23) | 64.6 | +0.4 |
