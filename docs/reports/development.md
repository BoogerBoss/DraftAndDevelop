# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 98.7 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | 2.14 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0.03 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 28.14 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 9.1 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.08 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 6 | 1 – 14 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 2.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -0.7 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Drafted | Released |
|---|---|---|---|---|---|---|---|
| 2027 | Las Vegas Neon | 70.2 | 26.7 | 5 | 105 | 224 | 162 |
| 2028 | Miami Sol | 71.1 | 26.8 | 10 | 122 | 224 | 139 |
| 2029 | Madrid Imperials | 71.8 | 27.2 | 15 | 107 | 224 | 158 |
| 2030 | Atlanta Firebirds | 72.4 | 27.6 | 23 | 115 | 224 | 190 |
| 2031 | Mexico City Quetzales | 72.9 | 27.8 | 32 | 136 | 224 | 151 |
| 2032 | Boston Freedom | 73.1 | 28.1 | 43 | 168 | 224 | 135 |
| 2033 | Vancouver Orcas | 73.2 | 28.1 | 50 | 122 | 224 | 141 |
| 2034 | London Swans | 73.4 | 28.4 | 53 | 165 | 224 | 121 |
| 2035 | London Swans | 73.1 | 28.4 | 53 | 194 | 224 | 115 |
| 2036 | Cleveland Iron | 72.7 | 28.3 | 49 | 192 | 224 | 111 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 64.5 | 78 | 85.5 | 95 | 76.3 |
| RB | 96 | 56 | 66 | 83.5 | 90 | 67.7 |
| FB | 32 | 61.1 | 72 | 84.9 | 88 | 72.3 |
| WR | 192 | 62 | 72 | 86 | 94 | 73.2 |
| TE | 96 | 59.5 | 69 | 81.5 | 95 | 70.1 |
| OL | 288 | 65 | 76.5 | 88 | 96 | 76.3 |
| DL | 192 | 60 | 69 | 81 | 95 | 69.9 |
| Edge | 128 | 62 | 71 | 84 | 92 | 71.8 |
| LB | 160 | 62 | 70 | 83 | 95 | 71.1 |
| CB | 192 | 62 | 72 | 85 | 93 | 72.5 |
| S | 128 | 60 | 69 | 82 | 94 | 70.1 |
| ST | 96 | 59.5 | 70.5 | 87 | 95 | 71.9 |

## Review: retirement ages

_Every retirement during the soak (roster players and free agents)._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 3111 | 24 | 29 | 33 | 42 | 29.2 |
| QB | 132 | 23 | 30 | 35 | 39 | 29.4 |
| RB | 222 | 24 | 28 | 31 | 35 | 27.8 |
| FB | 69 | 23.8 | 28 | 33 | 34 | 28.3 |
| WR | 366 | 24 | 30 | 33 | 36 | 29.1 |
| TE | 184 | 24 | 29 | 33 | 35 | 29.1 |
| OL | 467 | 24 | 31 | 34 | 38 | 29.7 |
| DL | 396 | 23 | 29.5 | 33 | 37 | 29.1 |
| Edge | 249 | 24 | 30 | 33 | 37 | 29.3 |
| LB | 294 | 25 | 29 | 32 | 36 | 28.9 |
| CB | 398 | 25 | 29 | 33 | 35 | 28.8 |
| S | 252 | 24 | 30 | 33 | 35 | 29.3 |
| ST | 82 | 23.1 | 36 | 39 | 42 | 32.9 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 369 | 26 | 28 | 30 | 35 | 27.9 |
| QB | 26 | 28 | 29 | 31 | 32 | 29.3 |
| RB | 16 | 25 | 27 | 29 | 29 | 26.7 |
| FB | 4 | 27 | 27 | 27 | 27 | 27 |
| WR | 43 | 26 | 28 | 30 | 31 | 27.8 |
| TE | 20 | 27 | 28 | 29.1 | 30 | 27.9 |
| OL | 67 | 27 | 28 | 30 | 32 | 28.3 |
| DL | 41 | 27 | 28 | 31 | 31 | 28.1 |
| Edge | 31 | 26 | 28 | 30 | 31 | 27.8 |
| LB | 36 | 25 | 27 | 29 | 31 | 26.8 |
| CB | 41 | 25 | 27 | 30 | 31 | 27.4 |
| S | 31 | 26 | 28 | 30 | 32 | 28 |
| ST | 13 | 27.4 | 30 | 31.8 | 35 | 29.9 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 42 | 50 | 68.7 | 79 | 72.9 |
| 2029 | 384 | 40 | 49 | 65 | 79 | 72.3 |
| 2030 | 384 | 41 | 49 | 68 | 79 | 72.9 |
| 2031 | 384 | 41 | 50 | 68 | 79 | 73.8 |
| 2032 | 384 | 41 | 50 | 69 | 77 | 73.3 |
| 2033 | 384 | 43 | 51.5 | 70 | 79 | 74.6 |
| 2034 | 384 | 43 | 52 | 71 | 79 | 74.9 |
| 2035 | 384 | 43 | 51 | 69 | 79 | 74.3 |
| 2036 | 384 | 42 | 51 | 68 | 79 | 73.5 |
| 2037 | 384 | 41 | 51 | 69 | 79 | 74.1 |
| 2038 | 384 | 43 | 52 | 69 | 79 | 73.8 |

Prospects with potential 85+ per class: 29, 20, 21, 28, 31, 29, 34, 31, 34, 33, 22

## Review: tiebreaker steps used

_79 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| head_to_head | 23 |
| division_record | 21 |
| head_to_head_sweep | 13 |
| conference_record | 12 |
| strength_of_victory | 5 |
| common_games | 5 |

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
| 20 | 19 | 50.6 | 65.0 | 43.7 | 46.6 |
| 21 | 102 | 51.8 | 68.8 | 46.9 | 50.1 |
| 22 | 259 | 51.9 | 70.9 | 47.1 | 49.4 |
| 23 | 371 | 53.9 | 72.3 | 49.5 | 51.2 |
| 24 | 388 | 57.0 | 75.7 | 51.9 | 52.8 |
| 25 | 388 | 60.7 | 77.8 | 55.8 | 55.4 |
| 26 | 382 | 63.2 | 78.7 | 58.7 | 57.5 |
| 27 | 378 | 65.0 | 79.0 | 61.5 | 59.5 |
| 28 | 369 | 67.0 | 79.2 | 64.3 | 60.6 |
| 29 | 338 | 68.5 | 79.7 | 66.1 | 62.9 |
| 30 | 278 | 70.3 | 79.5 | 68.5 | 65.2 |
| 31 | 204 | 70.5 | 78.2 | 69.3 | 66.2 |
| 32 | 105 | 72.7 | 75.2 | 73.6 | 68.3 |
| 33 | 51 | 70.7 | 68.1 | 73.5 | 70.9 |
| 34 | 26 | 72.1 | 64.1 | 74.2 | 74.2 |
| 35 | 15 | 73.2 | 55.5 | 74.7 | 78.1 |
| 36 | 8 | 70.8 | 49.7 | 72.3 | 63.7 |
| 37 | 5 | 70.7 | 44.9 | 70.7 | 63.8 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Seth McKnight | LB | Late strength | 45.5 (age 21) | 72.4 | +26.9 |
| Derek Fenton | CB | Prime athlete | 60.4 (age 23) | 84.0 | +23.6 |
| Marquise Murdock | RB | Balanced | 46.6 (age 22) | 69.8 | +23.2 |
| Hunter Neely | Edge | Physical only | 61.8 (age 23) | 84.4 | +22.6 |
| Tevita Pryce | OL | Burner | 65.9 (age 21) | 87.7 | +21.8 |
| Byron Holt | ST | Balanced | 49.0 (age 22) | 70.4 | +21.4 |
| Jacob Lassiter | LB | Technician | 52.7 (age 22) | 74.0 | +21.3 |
| Jaxon Griffin | WR | Cerebral | 71.1 (age 21) | 92.3 | +21.2 |
| Felix Cottrell | CB | Physical only | 66.6 (age 22) | 87.4 | +20.8 |
| Carl McKinney | S | Balanced | 74.6 (age 22) | 94.9 | +20.3 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Kelvin Bailey | LB | Burner | 72.0 (age 23) | 60.9 | -11.1 |
| Alex Fontaine | ST | Balanced | 74.6 (age 28) | 71.3 | -3.3 |
| Wade Fletcher | CB | Burner | 61.3 (age 22) | 58.6 | -2.7 |
| Jay Nash | OL | Prime athlete | 87.4 (age 27) | 85.1 | -2.3 |
| Kelvin Glover | TE | Cerebral | 82.1 (age 26) | 79.8 | -2.3 |
| Javier Brightwell | QB | Cerebral | 64.2 (age 28) | 62.1 | -2.1 |
| Jacob Slater | Edge | Ageless athlete | 67.2 (age 25) | 66.2 | -1.0 |
| Samuel Huff | OL | Balanced | 48.9 (age 22) | 48.7 | -0.2 |
| Terrence Coleman | WR | Balanced | 65.6 (age 25) | 65.5 | -0.1 |
| Carter Oliver | ST | Prime athlete | 67.7 (age 27) | 67.7 | 0.0 |
