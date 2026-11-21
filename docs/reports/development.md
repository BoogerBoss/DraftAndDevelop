# Development soak — 10 seasons

_Football League of America · configuration `default-32` · seed 2027 · season 2027 · written by `league.exe` (tools/league)._

_The whole league lives 10 seasons: placeholder games, playing time from depth charts, yearly growth and decline, retirement, a placeholder draft (worst record first, best available) and roster rebuilds (stand-ins for Topic 3). 504 players are tracked (the first draft class + a roster sample), plus the guardrail test player._

## Stat-sanity checks — all pass

| Check | Value | Allowed | Result |
|---|---|---|---|
| Guardrail: 99-acceleration rookie at age 26 | 97.6 | 97 – 99 | pass |
| League mean overall: change over the soak (active rosters) | -0.28 | -3 – 3 | pass |
| Share of active players rated 90+ at the end | 0 | 0.003 – 0.06 | pass |
| Mean age of active players at the end | 27.59 | 25 – 28.5 | pass |
| First draft class: median overall gain over 4 years | 6.7 | 4 – 18 | pass |
| Retirements per season (share of active players) | 0.09 | 0.04 – 0.16 | pass |
| Every rating inside 0-99 at the end (1 = yes) | 1 | 1 – 1 | pass |
| Technical peaks later than physical (years, tracked medians) | 7 | 1 – 16 | pass |
| Median yearly overall change, ages 21-23 (tracked) | 1.7 | 1 – 8 | pass |
| Median yearly overall change, ages 32+ (tracked) | -1.4 | -8 – -0.5 | pass |
| Smallest active roster at the end | 53 | 53 – 53 | pass |

## The league season by season

| Season | Champion | Mean overall | Mean age | 90+ players | Retired | Unsigned, left the league | Drafted | Released |
|---|---|---|---|---|---|---|---|---|
| 2027 | Pittsburgh Forge | 71.7 | 28.6 | 17 | 268 | 0 | 224 | 162 |
| 2028 | Nashville Troubadours | 69.6 | 27.4 | 13 | 162 | 100 | 224 | 107 |
| 2029 | Seattle Evergreens | 69.2 | 27.4 | 12 | 123 | 85 | 224 | 168 |
| 2030 | Houston Slicks | 69.4 | 27.4 | 15 | 125 | 127 | 224 | 151 |
| 2031 | Los Angeles Comets | 69.4 | 27.5 | 15 | 133 | 136 | 224 | 180 |
| 2032 | Toronto Voyageurs | 69.6 | 27.5 | 12 | 138 | 185 | 224 | 149 |
| 2033 | Las Vegas Neon | 69.7 | 27.5 | 10 | 136 | 221 | 224 | 122 |
| 2034 | Las Vegas Neon | 69.5 | 27.6 | 9 | 136 | 240 | 224 | 130 |
| 2035 | Pittsburgh Forge | 69.5 | 27.7 | 8 | 144 | 217 | 224 | 127 |
| 2036 | Kansas City Twisters | 69.5 | 27.7 | 8 | 160 | 237 | 224 | 129 |

## Review: overall by position at the end

_Active roster players after the last season._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| QB | 96 | 58.5 | 70.5 | 81.5 | 92 | 69.8 |
| RB | 96 | 63 | 72 | 82 | 89 | 72.4 |
| FB | 32 | 53.5 | 64 | 75.4 | 85 | 64.4 |
| WR | 192 | 63 | 70 | 81.9 | 91 | 70.9 |
| TE | 96 | 62 | 70 | 78 | 87 | 70.1 |
| OL | 288 | 59 | 67 | 80 | 91 | 68 |
| DL | 192 | 61 | 68.5 | 81 | 91 | 69.8 |
| Edge | 128 | 61.7 | 69 | 77 | 85 | 68.9 |
| LB | 160 | 59 | 68 | 78.2 | 89 | 68.5 |
| CB | 192 | 62 | 69 | 80 | 88 | 70.4 |
| S | 128 | 61 | 68.5 | 82 | 91 | 69.9 |
| ST | 96 | 54 | 64.5 | 78.5 | 89 | 65.5 |

## Review: retirement ages

_Real retirements during the soak (players under contract). Unsigned players leaving the league are counted apart, below._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 1640 | 25 | 31 | 35 | 42 | 30.7 |
| QB | 47 | 23 | 31 | 37.4 | 40 | 30.6 |
| RB | 128 | 24 | 28 | 31 | 38 | 27.9 |
| FB | 51 | 26 | 30 | 34 | 39 | 30.1 |
| WR | 187 | 25 | 31 | 34 | 40 | 30.3 |
| TE | 92 | 26 | 31 | 34 | 40 | 30.4 |
| OL | 239 | 25 | 33 | 36 | 40 | 32 |
| DL | 195 | 26 | 31 | 35 | 40 | 31.1 |
| Edge | 121 | 25 | 31 | 34 | 37 | 30.4 |
| LB | 179 | 26 | 31 | 34 | 40 | 30.5 |
| CB | 196 | 25 | 30 | 34 | 38 | 29.5 |
| S | 120 | 25 | 31 | 35 | 37 | 30.7 |
| ST | 85 | 29.4 | 37 | 40 | 42 | 35.8 |

## Review: unsigned players leaving the league

_Free agents nobody signed who left (not retirements)._

| Who | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| unsigned, left the league | 1548 | 24 | 29 | 33 | 41 | 28.8 |

## Review: age at peak overall

_Tracked players followed for 6+ seasons: the age of their best overall._

| Group | n | 10th pct | Median | 90th pct | Max | Mean |
|---|---|---|---|---|---|---|
| all | 345 | 27 | 29 | 31 | 36 | 28.6 |
| QB | 25 | 29 | 31 | 32 | 34 | 30.6 |
| RB | 22 | 26 | 27 | 28.9 | 29 | 27.2 |
| FB | 7 | 27.6 | 29 | 29 | 29 | 28.6 |
| WR | 47 | 27 | 28 | 30 | 30 | 28 |
| TE | 25 | 27 | 29 | 31 | 31 | 28.9 |
| OL | 46 | 28 | 29 | 31 | 33 | 29.4 |
| DL | 34 | 27 | 30 | 31 | 32 | 29.1 |
| Edge | 27 | 27 | 28 | 29 | 31 | 28.1 |
| LB | 27 | 26 | 28 | 29 | 30 | 27.8 |
| CB | 38 | 26 | 27 | 29 | 30 | 27.6 |
| S | 36 | 27 | 29 | 30 | 31 | 28.6 |
| ST | 11 | 28 | 31 | 33 | 36 | 30.8 |

## Review: draft-class quality

_Each generated class (key = draft year). Top-32 mean = the first round's worth of talent._

| Draft year | n | 10th pct | Median | 90th pct | Max | Top-32 mean |
|---|---|---|---|---|---|---|
| 2028 | 384 | 43 | 53.5 | 63 | 87 | 69.7 |
| 2029 | 384 | 42 | 52.5 | 63 | 87 | 68.8 |
| 2030 | 384 | 44 | 55 | 66 | 84 | 71.9 |
| 2031 | 384 | 44 | 54 | 65 | 82 | 70.4 |
| 2032 | 384 | 46 | 57 | 67 | 86 | 72.9 |
| 2033 | 384 | 46 | 58 | 67 | 84 | 71.8 |
| 2034 | 384 | 43 | 53 | 62 | 78 | 67.2 |
| 2035 | 384 | 43 | 54 | 66 | 80 | 70.8 |
| 2036 | 384 | 46 | 55 | 64.7 | 90 | 72.4 |
| 2037 | 384 | 45 | 54 | 65 | 78 | 69.4 |
| 2038 | 384 | 45.3 | 55 | 65 | 90 | 70.3 |

Prospects with potential 85+ per class: 10, 11, 19, 23, 23, 28, 14, 22, 17, 15, 16

## Review: tiebreaker steps used

_93 tied division places or seeds over the soak; the step that settled each._

| Step | Times |
|---|---|
| head_to_head | 27 |
| conference_record | 20 |
| head_to_head_sweep | 16 |
| division_record | 15 |
| common_games | 10 |
| strength_of_victory | 5 |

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
| 23 | 352 | 55.8 | 73.5 | 50.4 | 49.8 |
| 24 | 383 | 57.8 | 74.5 | 53.4 | 51.1 |
| 25 | 386 | 60.7 | 75.2 | 56.5 | 53.8 |
| 26 | 377 | 62.7 | 74.9 | 59.3 | 55.9 |
| 27 | 365 | 64.5 | 75.0 | 61.9 | 58.4 |
| 28 | 328 | 66.0 | 75.8 | 63.7 | 60.8 |
| 29 | 307 | 66.5 | 75.0 | 65.3 | 62.5 |
| 30 | 257 | 68.3 | 73.0 | 66.4 | 64.5 |
| 31 | 166 | 68.8 | 71.5 | 69.0 | 66.3 |
| 32 | 83 | 69.4 | 67.2 | 71.0 | 68.2 |
| 33 | 43 | 69.5 | 63.7 | 72.5 | 69.7 |
| 34 | 27 | 68.3 | 58.4 | 75.5 | 69.1 |
| 35 | 17 | 75.4 | 64.5 | 78.4 | 70.3 |
| 36 | 10 | 74.2 | 54.8 | 77.5 | 74.8 |
| 37 | 11 | 70.4 | 53.0 | 73.6 | 71.3 |
| 38 | 5 | 65.2 | 51.3 | 65.1 | 66.0 |

## Biggest risers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Chukwuma Parker | CB | late bloomer, long prime, a big ceiling | 49.0 (age 21) | 80.3 | +31.3 |
| Willis Ridgeburn | ST | a big ceiling | 38.1 (age 23) | 68.9 | +30.8 |
| Randall Elmwick | DL | late bloomer, a big ceiling | 61.9 (age 22) | 87.8 | +25.9 |
| Lonnie Caldings | DL | late peak, faded fast, a big ceiling | 45.3 (age 21) | 67.4 | +22.1 |
| Mauricio Whitaker | CB | a big ceiling | 58.3 (age 21) | 79.6 | +21.3 |
| Marshawn Trevino | WR | short prime, aged slowly, a big ceiling | 63.6 (age 22) | 84.6 | +21.0 |
| Damarion Saxridge | Edge | a big ceiling | 47.4 (age 22) | 66.8 | +19.4 |
| Darmond Silverworth | S | a big ceiling | 46.7 (age 21) | 65.9 | +19.2 |
| Bishop Sutton | WR | late peak, a big ceiling | 49.7 (age 21) | 68.8 | +19.1 |
| Tommy Wakefield | DL | a big ceiling | 48.5 (age 23) | 67.1 | +18.6 |

## Biggest fallers (still active at the end)

| Player | Group | Development archetype | Start | End | Change |
|---|---|---|---|---|---|
| Jasean Greyridge | CB | arrived ready | 86.8 (age 22) | 67.2 | -19.6 |
| Gunner Gaskins | S | early peak | 86.3 (age 25) | 68.3 | -18.0 |
| Reece Cain | S | early peak, short prime | 54.6 (age 24) | 40.3 | -14.3 |
| Tyeon Pemson | CB | late bloomer | 54.1 (age 21) | 42.9 | -11.2 |
| Ryan Gladlow | Edge | a steady career curve | 75.2 (age 24) | 64.4 | -10.8 |
| Darron Rutmore | CB | a steady career curve | 63.4 (age 23) | 53.1 | -10.3 |
| Garland Dupree | CB | early peak, aged slowly | 54.5 (age 21) | 47.1 | -7.4 |
| Axel Cartbrook | Edge | a steady career curve | 75.7 (age 24) | 68.4 | -7.3 |
| Ricky Goldard | CB | faded fast | 71.9 (age 22) | 65.4 | -6.5 |
| Shanrius Buchanan | OL | early peak, aged slowly | 72.1 (age 25) | 67.1 | -5.0 |
