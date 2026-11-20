# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 97.6 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | -1.41 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.01 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 27.49 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 6.6 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.1 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 12 | 1 – 16 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 1.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -1.2 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |
|---|---|---|---|---|---|---|---|---|
| 2027 | Pittsburgh Forge | 71.7 | 28.6 | 17 | 269 | 0 | 224 | 162 |
| 2028 | Nashville Troubadours | 69.6 | 27.4 | 13 | 156 | 91 | 224 | 105 |
| 2029 | Mexico City Quetzales | 69.2 | 27.4 | 13 | 128 | 91 | 224 | 164 |
| 2030 | Atlanta Firebirds | 69.1 | 27.5 | 15 | 137 | 117 | 224 | 150 |
| 2031 | Madrid Imperials | 69 | 27.6 | 16 | 146 | 140 | 224 | 137 |
| 2032 | Minneapolis Pines | 68.9 | 27.7 | 12 | 174 | 178 | 224 | 155 |
| 2033 | Carolina Charm | 68.7 | 27.6 | 11 | 141 | 176 | 224 | 136 |
| 2034 | Dallas Wranglers | 68.6 | 27.7 | 10 | 154 | 235 | 224 | 150 |
| 2035 | Cincinnati Monarchs | 68.4 | 27.6 | 9 | 155 | 225 | 224 | 138 |
| 2036 | Paris Lumière | 68.2 | 27.5 | 9 | 158 | 238 | 224 | 126 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 58 | 69.5 | 80 | 92 | 69.4 |
| RB | 96 | 64 | 70 | 81 | 91 | 71.6 |
| FB | 32 | 58.1 | 64.5 | 77.7 | 78 | 66.1 |
| WR | 192 | 62 | 69 | 79 | 90 | 69.9 |
| TE | 96 | 59.5 | 66.5 | 77 | 87 | 67.2 |
| OL | 288 | 60 | 67 | 78 | 91 | 68.1 |
| DL | 192 | 60 | 67 | 78 | 91 | 68.2 |
| Edge | 128 | 59.7 | 66 | 74 | 86 | 66.5 |
| LB | 160 | 59 | 65 | 75.1 | 90 | 65.8 |
| CB | 192 | 62 | 69 | 81 | 90 | 69.7 |
| S | 128 | 59 | 67 | 79 | 88 | 67.8 |
| ST | 96 | 53 | 65 | 80 | 86 | 65.6 |

## Review: retirement ages

_Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 1716 | 25 | 31 | 35 | 42 | 30.6 |
| QB | 57 | 23 | 33 | 37 | 39 | 31.4 |
| RB | 144 | 25 | 28 | 31 | 38 | 28 |
| FB | 47 | 27.6 | 31 | 34 | 39 | 30.6 |
| WR | 190 | 25 | 31 | 34 | 40 | 30.2 |
| TE | 96 | 25 | 31 | 34 | 40 | 30.2 |
| OL | 227 | 24 | 33 | 35 | 40 | 31.5 |
| DL | 196 | 25 | 31 | 35 | 40 | 30.7 |
| Edge | 135 | 26 | 31 | 34 | 37 | 30.4 |
| LB | 198 | 26.7 | 31 | 34 | 40 | 30.4 |
| CB | 206 | 26 | 30 | 34 | 38 | 29.6 |
| S | 136 | 27 | 31 | 35 | 37 | 30.6 |
| ST | 84 | 32 | 37 | 40 | 42 | 36.5 |

## Review: unsigned players leaving the league

_Free agents nobody signed who left (not retirements)._

| Who | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| unsigned, left the league | 1491 | 24 | 29 | 34 | 41 | 28.8 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 356 | 27 | 29 | 31 | 36 | 28.6 |
| QB | 24 | 30 | 31 | 32 | 34 | 30.9 |
| RB | 19 | 25 | 27 | 28.2 | 29 | 27 |
| FB | 6 | 27.5 | 28.5 | 30 | 30 | 28.7 |
| WR | 50 | 26 | 28 | 30 | 30 | 28 |
| TE | 23 | 28 | 29 | 31 | 31 | 29 |
| OL | 53 | 27 | 29 | 32 | 32 | 29.2 |
| DL | 35 | 27 | 29 | 31 | 31 | 29.2 |
| Edge | 27 | 26.6 | 28 | 30 | 32 | 28.1 |
| LB | 30 | 26 | 28 | 29 | 30 | 27.5 |
| CB | 35 | 26 | 27 | 29 | 30 | 27.6 |
| S | 40 | 27 | 29 | 30 | 30 | 28.7 |
| ST | 14 | 29 | 30.5 | 35.1 | 36 | 31.1 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 43 | 53.5 | 63 | 87 | 69.7 |
| 2029 | 384 | 42 | 52.5 | 63 | 87 | 68.8 |
| 2030 | 384 | 43 | 53 | 63 | 90 | 68.1 |
| 2031 | 384 | 43 | 53.5 | 64 | 83 | 70.7 |
| 2032 | 384 | 42 | 52 | 62 | 85 | 69.3 |
| 2033 | 384 | 45 | 55 | 65.7 | 82 | 69.4 |
| 2034 | 384 | 45.3 | 54 | 63 | 90 | 68.9 |
| 2035 | 384 | 45 | 55 | 64 | 86 | 69.2 |
| 2036 | 384 | 43 | 54 | 64.7 | 90 | 70.5 |
| 2037 | 384 | 45 | 54 | 65 | 78 | 69.4 |
| 2038 | 384 | 43 | 56 | 66.7 | 86 | 71.6 |

Prospects with potential 85+ per class: 10, 11, 12, 24, 15, 17, 10, 19, 11, 15, 18

## Review: tiebreaker steps used

_84 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| head_to_head | 21 |
| conference_record | 17 |
| head_to_head_sweep | 16 |
| common_games | 14 |
| division_record | 12 |
| strength_of_victory | 4 |

_Position ages (peak and peak end per area) are placeholders awaiting a tuning pass (Rob, 2026-11-17); the QB overall peak was moved to 30-32._

## Early-decline guardrail — a 99-acceleration rookie (must be 97+ at 26)

| Age | Acceleration | Physical | Technical | Mental | Overall |
|---|---|---|---|---|---|
| 21 | 99.0 | 87.8 | 62.0 | 62.0 | 68.7 |
| 22 | 98.7 | 87.9 | 66.7 | 65.4 | 72.2 |
| 23 | 98.4 | 88.1 | 70.8 | 68.6 | 75.3 |
| 24 | 98.1 | 88.2 | 74.2 | 71.5 | 77.8 |
| 25 | 97.9 | 88.5 | 76.9 | 74.2 | 79.8 |
| 26 | 97.6 | 88.4 | 78.6 | 76.5 | 81.1 |
| 27 | 97.3 | 88.2 | 79.6 | 78.6 | 81.8 |
| 28 | 97.0 | 88.1 | 79.8 | 80.3 | 82.0 |
| 29 | 96.8 | 87.9 | 79.9 | 80.7 | 82.0 |
| 30 | 96.5 | 87.8 | 79.9 | 81.0 | 82.0 |

## Tracked players: medians by age (physical should turn first, technical keep growing, mental hold longest)

| Age | Players | Overall | Physical | Technical | Mental |
|---|---|---|---|---|---|
| 20 | 12 | 52.3 | 74.6 | 45.5 | 42.5 |
| 21 | 112 | 54.8 | 74.5 | 48.9 | 48.6 |
| 22 | 278 | 54.7 | 74.0 | 49.2 | 47.4 |
| 23 | 357 | 55.8 | 73.3 | 50.4 | 49.6 |
| 24 | 385 | 58.1 | 74.5 | 53.4 | 51.1 |
| 25 | 387 | 60.8 | 74.8 | 56.7 | 53.7 |
| 26 | 381 | 62.7 | 74.7 | 59.6 | 55.5 |
| 27 | 362 | 64.6 | 74.6 | 61.9 | 58.1 |
| 28 | 338 | 66.0 | 74.7 | 63.7 | 60.4 |
| 29 | 314 | 66.5 | 74.4 | 65.1 | 62.0 |
| 30 | 253 | 67.4 | 72.7 | 66.4 | 63.5 |
| 31 | 171 | 67.3 | 69.5 | 67.3 | 65.8 |
| 32 | 87 | 69.5 | 67.2 | 70.2 | 68.1 |
| 33 | 47 | 69.4 | 65.1 | 70.2 | 68.4 |
| 34 | 33 | 67.0 | 56.5 | 69.8 | 67.6 |
| 35 | 22 | 72.4 | 55.8 | 75.6 | 68.3 |
| 36 | 10 | 75.7 | 58.0 | 78.5 | 68.2 |
| 37 | 10 | 76.1 | 56.8 | 78.5 | 70.2 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Chukwuma Parker | CB | late bloomer, long prime, a big ceiling | 49.0 (age 21) | 80.6 | +31.6 |
| Randall Elmwick | DL | late bloomer, a big ceiling | 61.9 (age 22) | 87.8 | +25.9 |
| Kekoa Sherlow | OL | a big ceiling | 66.1 (age 23) | 89.6 | +23.5 |
| Marshawn Trevino | WR | short prime, aged slowly, a big ceiling | 63.6 (age 22) | 84.8 | +21.2 |
| Angelo Everhurst | ST | faded fast, a big ceiling | 48.1 (age 21) | 69.2 | +21.1 |
| Gavin Sandsley | TE | a big ceiling | 48.7 (age 21) | 69.7 | +21.0 |
| Damarion Saxridge | Edge | a big ceiling | 47.4 (age 22) | 67.4 | +20.0 |
| Darmond Silverworth | S | a big ceiling | 46.7 (age 21) | 66.2 | +19.5 |
| Kenlen Elmmore | S | aged slowly, a big ceiling | 50.4 (age 22) | 69.6 | +19.2 |
| Femi Blackley | OL | a steady career curve | 45.7 (age 20) | 64.3 | +18.6 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Jasean Greyridge | CB | arrived ready | 86.8 (age 22) | 65.5 | -21.3 |
| Colton Dale | OL | a steady career curve | 73.0 (age 26) | 55.9 | -17.1 |
| Knox Dunwick | LB | early peak, aged slowly | 60.3 (age 22) | 44.9 | -15.4 |
| Shanrius Buchanan | OL | early peak, aged slowly | 72.1 (age 25) | 59.3 | -12.8 |
| Luc Tremblay | S | a steady career curve | 63.1 (age 24) | 55.2 | -7.9 |
| Axel Cartbrook | Edge | a steady career curve | 75.7 (age 24) | 68.9 | -6.8 |
| Buck Falland | CB | a steady career curve | 77.4 (age 23) | 71.2 | -6.2 |
| Nick Branwin | TE | a steady career curve | 63.8 (age 25) | 57.9 | -5.9 |
| LaMari Stanwick | CB | a steady career curve | 61.3 (age 22) | 57.5 | -3.8 |
| Raheem Wilmore | WR | early peak, short prime | 63.2 (age 22) | 60.4 | -2.8 |
