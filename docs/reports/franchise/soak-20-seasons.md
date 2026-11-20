# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.23 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.97 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 15.20 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.92 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.26 | 1-2.5 | ok |
| ages | Oldest active | 39.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.40 | 1-4 | **watch** |
| ages | RB mean age | 25.26 | 25-25.8 | ok |
| ages | LS mean age | 27.37 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.03 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.87 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=299) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=256) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=177) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=247) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=393) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=120) | 31.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=193) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=235) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=210) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=297) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 86.39 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.51 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 49.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 90.60 | 85-110 | ok |
| churn | Free-agent signings a year | 697.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.20 | 2-6 | ok |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.07 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.96 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 11.98 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.96 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.80 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.68 | 75-96 | ok |
| practice | Mean weekly practice grade | 61.68 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.65 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.28 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 29.10 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.78 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.87 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.83 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.60 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 48.14 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 2.60 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.60 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.28 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.80 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 19.38 | 10-50 | ok |
| health | Mean overall of rostered players | 70.02 | 60-72 | ok |
| health | Rostered players rated 90+ | 37.60 | 20-80 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.23 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.02 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.83 | 26.98 | 16.16 | 4.07 | 0 | 39 | 14.41 | 69.28 | 27 | 0 | 90.94 | 7.25 | 0 | 11 | 38 | 2 | 0 (0, 0) |
| 2028 | 25.88 | 27.04 | 17.28 | 4.54 | 0 | 38 | 9.38 | 69.81 | 31 | 0 | 93.39 | 9.11 | 0 | 650 | 65 | 2 | 379 (32, 10) |
| 2029 | 26 | 26.99 | 18.59 | 5.51 | 0 | 39 | 9.56 | 70.32 | 30 | 1 | 93.55 | 8.43 | 0 | 665 | 53 | 4 | 282 (28.5, 7) |
| 2030 | 26.04 | 26.77 | 16.21 | 5.37 | 1 | 40 | 9.34 | 70.54 | 30 | 0 | 93.24 | 9.12 | 0 | 652 | 44 | 3 | 290 (27, 4) |
| 2031 | 26.08 | 26.73 | 15.45 | 5.37 | 1 | 40 | 9.81 | 70.56 | 24 | 0 | 91.42 | 9.5 | 0 | 711 | 67 | 3 | 334 (26, 3) |
| 2032 | 26.25 | 26.85 | 15.09 | 6.19 | 2 | 41 | 9.47 | 70.94 | 24 | 0 | 92.79 | 7.78 | 0 | 746 | 54 | 4 | 334 (27, 3) |
| 2033 | 26.13 | 26.86 | 12.15 | 5.01 | 0 | 39 | 10.59 | 70.51 | 29 | 0 | 92.39 | 8.64 | 0 | 795 | 62 | 5 | 343 (27, 3) |
| 2034 | 26.25 | 26.95 | 13.21 | 4.95 | 1 | 40 | 9.91 | 70.39 | 32 | 0 | 91.83 | 8.74 | 0 | 766 | 78 | 7 | 334 (28, 3) |
| 2035 | 26.26 | 27.04 | 14.21 | 4.83 | 1 | 41 | 9.91 | 70.19 | 32 | 0 | 92.58 | 7.71 | 0 | 733 | 57 | 6 | 319 (28, 4) |
| 2036 | 26.17 | 26.93 | 15.33 | 3.77 | 3 | 40 | 10.88 | 70 | 35 | 0 | 91.63 | 10.48 | 0 | 707 | 54 | 6 | 342 (28, 4) |
| 2037 | 26.16 | 26.8 | 14.98 | 3.42 | 3 | 41 | 10.69 | 70.12 | 39 | 0 | 89.29 | 10.14 | 0 | 666 | 52 | 5 | 313 (28, 4) |
| 2038 | 26.23 | 26.9 | 15.92 | 4.19 | 5 | 42 | 9.78 | 70.35 | 25 | 0 | 88.81 | 10.62 | 0 | 767 | 57 | 4 | 345 (28, 3) |
| 2039 | 26.24 | 26.78 | 15.04 | 4.54 | 6 | 41 | 9.84 | 70.23 | 22 | 0 | 86.8 | 10.76 | 0 | 725 | 60 | 4 | 337 (28, 3) |
| 2040 | 26.14 | 26.83 | 13.74 | 4.6 | 4 | 42 | 10.84 | 69.97 | 28 | 0 | 83.4 | 8.48 | 0 | 702 | 66 | 8 | 348 (28, 3) |
| 2041 | 26.15 | 26.89 | 13.62 | 3.54 | 2 | 42 | 10.06 | 70.07 | 32 | 0 | 83.97 | 10.66 | 0 | 715 | 59 | 6 | 327 (28, 3) |
| 2042 | 26.18 | 26.94 | 13.68 | 3.95 | 0 | 38 | 9.91 | 69.89 | 34 | 0 | 85.19 | 9.58 | 0 | 674 | 69 | 5 | 331 (28, 3) |
| 2043 | 26.16 | 26.9 | 14.01 | 2.99 | 0 | 38 | 9.97 | 69.98 | 38 | 2 | 86.12 | 11.21 | 0 | 628 | 52 | 6 | 329 (28, 4) |
| 2044 | 26.27 | 27.02 | 15.86 | 4.01 | 0 | 39 | 10.06 | 70.22 | 40 | 0 | 86.13 | 8.83 | 0 | 707 | 52 | 8 | 315 (27, 3) |
| 2045 | 26.28 | 27 | 16.51 | 4.19 | 1 | 40 | 9.81 | 70.01 | 39 | 0 | 87.34 | 9.41 | 0 | 724 | 49 | 5 | 301 (28, 4) |
| 2046 | 26.25 | 26.99 | 15.92 | 4.48 | 1 | 40 | 10.38 | 69.99 | 37 | 0 | 87.18 | 8.5 | 0 | 754 | 51 | 2 | 328 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 37 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 61 | 11 | 4 | 36 | 0 | 2 | 7 |
| 2029 | 48 | 7 | 5 | 36 | 1 | 3 | 5 |
| 2030 | 40 | 1 | 4 | 36 | 0 | 3 | 29 |
| 2031 | 58 | 10 | 9 | 36 | 0 | 3 | 7 |
| 2032 | 48 | 10 | 6 | 36 | 0 | 4 | 21 |
| 2033 | 55 | 15 | 7 | 36 | 0 | 5 | 25 |
| 2034 | 71 | 13 | 7 | 36 | 0 | 7 | 15 |
| 2035 | 53 | 5 | 4 | 36 | 0 | 6 | 22 |
| 2036 | 51 | 7 | 3 | 36 | 0 | 6 | 17 |
| 2037 | 48 | 15 | 4 | 36 | 1 | 4 | 12 |
| 2038 | 53 | 10 | 4 | 36 | 0 | 4 | 16 |
| 2039 | 58 | 17 | 2 | 36 | 0 | 4 | 17 |
| 2040 | 62 | 15 | 4 | 36 | 1 | 7 | 23 |
| 2041 | 54 | 17 | 5 | 36 | 0 | 6 | 20 |
| 2042 | 59 | 14 | 10 | 36 | 1 | 4 | 17 |
| 2043 | 45 | 9 | 7 | 36 | 0 | 6 | 15 |
| 2044 | 50 | 12 | 2 | 36 | 1 | 7 | 11 |
| 2045 | 46 | 7 | 3 | 36 | 1 | 4 | 22 |
| 2046 | 48 | 16 | 3 | 36 | 1 | 1 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 140 | 4.84 | 4.24 | 0.89 | 2.65 | 5.29 | 81.2 / 29.4 |
| DL | 221 | 9.98 | 8.58 | 1.73 | 5.12 | 10.28 | 89.8 / 29.2 |
| Edge | 126 | 8.22 | 7.15 | 1.33 | 5.05 | 8.74 | 83.2 / 30.4 |
| FB | 61 | 0.69 | 0.59 | 0.39 | 0.49 | 0.62 | 78 / 28 |
| K | 132 | 1.48 | 1.29 | 0.39 | 0.83 | 1.52 | 85.2 / 32.6 |
| LB | 159 | 2.86 | 2.42 | 0.64 | 1.45 | 3.42 | 80.6 / 30.2 |
| LS | 34 | 0.44 | 0.42 | 0.37 | 0.42 | 0.32 | 68.2 / 29.8 |
| OL | 238 | 8.63 | 7.38 | 1.88 | 4.21 | 8.66 | 91 / 29.8 |
| P | 86 | 0.88 | 0.81 | 0.41 | 0.71 | 0.89 | 82.6 / 31.6 |
| QB | 102 | 15.14 | 12.9 | 2.84 | 8.39 | 15.48 | 88.4 / 29.6 |
| RB | 101 | 1.84 | 1.4 | 0.41 | 0.83 | 2.72 | 76.6 / 27.8 |
| S | 119 | 4.03 | 3.34 | 0.77 | 2.03 | 4.65 | 82.6 / 31.4 |
| TE | 90 | 5.41 | 4.64 | 1.07 | 3.38 | 5.74 | 91.6 / 29.2 |
| WR | 141 | 10.08 | 8.91 | 1.71 | 5.38 | 12.11 | 91 / 29.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 24 | 13 | 20 |
| 2029 | 17 | 17 | 33 |
| 2030 | 21 | 15 | 24 |
| 2031 | 27 | 11 | 20 |
| 2032 | 20 | 14 | 14 |
| 2033 | 29 | 14 | 20 |
| 2034 | 31 | 13 | 30 |
| 2035 | 35 | 10 | 20 |
| 2036 | 26 | 9 | 24 |
| 2037 | 23 | 9 | 23 |
| 2038 | 24 | 7 | 26 |
| 2039 | 20 | 7 | 25 |
| 2040 | 19 | 8 | 19 |
| 2041 | 12 | 15 | 32 |
| 2042 | 20 | 15 | 26 |
| 2043 | 21 | 10 | 25 |
| 2044 | 21 | 5 | 27 |
| 2045 | 14 | 13 | 21 |
| 2046 | 24 | 9 | 19 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 178 | 0 | 44 | 112 | 15 | 2 | 0 | 0 | 5 |
| 2029 | 205 | 5.63 | 28 | 131 | 3 | 2 | 3 | 5 | 33 |
| 2030 | 200 | 17.26 | 13 | 106 | 5 | 2 | 6 | 12 | 56 |
| 2031 | 182 | 5.84 | 12 | 108 | 9 | 2 | 2 | 12 | 37 |
| 2032 | 178 | 48.11 | 15 | 101 | 2 | 8 | 7 | 11 | 34 |
| 2033 | 172 | 3.21 | 7 | 96 | 5 | 7 | 4 | 9 | 44 |
| 2034 | 152 | 0 | 4 | 90 | 9 | 5 | 8 | 4 | 32 |
| 2035 | 176 | 29.03 | 11 | 101 | 11 | 7 | 3 | 5 | 38 |
| 2036 | 176 | 3.74 | 9 | 103 | 3 | 0 | 2 | 15 | 44 |
| 2037 | 148 | 2.75 | 17 | 104 | 2 | 0 | 1 | 1 | 23 |
| 2038 | 163 | 2.18 | 19 | 112 | 5 | 0 | 3 | 3 | 21 |
| 2039 | 178 | 0 | 14 | 116 | 4 | 0 | 2 | 7 | 35 |
| 2040 | 167 | 20.1 | 20 | 106 | 7 | 0 | 1 | 4 | 29 |
| 2041 | 168 | 0.65 | 14 | 114 | 4 | 0 | 4 | 2 | 30 |
| 2042 | 147 | 0 | 12 | 101 | 5 | 0 | 0 | 7 | 22 |
| 2043 | 155 | 1.52 | 16 | 96 | 5 | 0 | 1 | 2 | 35 |
| 2044 | 162 | 0.72 | 24 | 113 | 6 | 0 | 1 | 1 | 17 |
| 2045 | 162 | 0 | 16 | 113 | 2 | 1 | 3 | 6 | 21 |
| 2046 | 185 | 0.96 | 24 | 117 | 3 | 0 | 4 | 4 | 33 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.53 | 1.4 | 0.42 | 0.04 | -0.23 | -0.06 | -0.01 | 10.41 | 2.4 | -4.49 | -9.36 | 0 | 126 (1.86) |
| 2029 | 0.51 | 1.34 | 0.41 | 0.03 | -0.2 | -0.05 | -0.25 | 10.94 | 2.09 | -3.45 | -10.64 | 0.29 | 158 (1.81) |
| 2030 | 0.22 | 1.19 | 0.39 | 0.04 | -0.2 | -0.05 | -0.26 | 10.75 | 2.56 | -3.25 | -10.66 | -0.29 | 173 (1.51) |
| 2031 | 0.02 | 1.17 | 0.37 | 0.04 | -0.17 | -0.05 | -0.26 | 11.25 | 2.29 | -3.69 | -10.92 | 0 | 175 (1.59) |
| 2032 | 0.37 | 1.04 | 0.34 | 0.04 | -0.17 | -0.04 | -0.21 | 10.85 | 3.04 | -3.38 | -11.14 | 0 | 196 (1.64) |
| 2033 | -0.43 | 0.96 | 0.32 | 0.04 | -0.18 | -0.03 | -0.21 | 12.04 | 2.21 | -3.91 | -11.67 | 0 | 217 (1.59) |
| 2034 | -0.12 | 1 | 0.32 | 0.04 | -0.2 | -0.05 | -0.19 | 11.23 | 2.47 | -2.94 | -11.8 | 0 | 209 (1.65) |
| 2035 | -0.2 | 1.02 | 0.3 | 0.04 | -0.2 | -0.06 | -0.23 | 11.21 | 2.99 | -3.4 | -11.87 | 0 | 204 (1.57) |
| 2036 | -0.19 | 1.04 | 0.31 | 0.05 | -0.19 | -0.04 | -0.2 | 12.42 | 2.44 | -3.64 | -12.37 | 0 | 198 (1.6) |
| 2037 | 0.12 | 1.01 | 0.31 | 0.05 | -0.22 | -0.05 | -0.17 | 12.33 | 2.76 | -3.24 | -12.65 | 0 | 219 (1.57) |
| 2038 | 0.23 | 1.08 | 0.33 | 0.05 | -0.22 | -0.06 | -0.18 | 11.3 | 2.73 | -3.78 | -11.01 | 0 | 229 (1.62) |
| 2039 | -0.11 | 1.15 | 0.35 | 0.04 | -0.2 | -0.06 | -0.25 | 11.25 | 2.5 | -4.32 | -10.56 | 0 | 220 (1.57) |
| 2040 | -0.26 | 1.11 | 0.34 | 0.04 | -0.21 | -0.07 | -0.22 | 12.31 | 2.86 | -4.54 | -11.88 | 0 | 228 (1.56) |
| 2041 | 0.1 | 1.09 | 0.33 | 0.04 | -0.2 | -0.06 | -0.24 | 11.5 | 2.9 | -3.79 | -11.47 | 0 | 230 (1.52) |
| 2042 | -0.18 | 1.08 | 0.32 | 0.04 | -0.19 | -0.05 | -0.2 | 11.2 | 3.06 | -3.87 | -11.59 | 0 | 239 (1.6) |
| 2043 | 0.09 | 1.08 | 0.32 | 0.05 | -0.18 | -0.04 | -0.22 | 11.53 | 2.73 | -4.57 | -11.7 | 1.09 | 246 (1.59) |
| 2044 | 0.24 | 1.05 | 0.31 | 0.05 | -0.18 | -0.04 | -0.2 | 11.54 | 2.76 | -3.33 | -10.65 | -1.07 | 256 (1.61) |
| 2045 | -0.21 | 1.03 | 0.32 | 0.05 | -0.2 | -0.04 | -0.19 | 11.12 | 2.99 | -3.89 | -11.39 | 0 | 254 (1.61) |
| 2046 | -0.02 | 1.03 | 0.31 | 0.05 | -0.21 | -0.04 | -0.21 | 11.87 | 2.93 | -3.79 | -11.96 | 0 | 238 (1.62) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.58 |
| DL | 25.8 |
| Edge | 25.34 |
| FB | 25.26 |
| K | 29.24 |
| LB | 25.67 |
| LS | 28.39 |
| OL | 26.64 |
| P | 28.95 |
| QB | 27.75 |
| RB | 25.2 |
| S | 25.76 |
| ST | 28.99 |
| TE | 26.19 |
| WR | 26.33 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 29 | 3.34 | 1.01 |
| DL | 41 | 8.25 | 2.25 |
| Edge | 19 | 5.13 | 1.36 |
| FB | 9 | 0.59 | 0.49 |
| K | 25 | 1.22 | 0.4 |
| LB | 26 | 2.31 | 0.63 |
| LS | 13 | 0.44 | 0.4 |
| OL | 49 | 6.97 | 2.25 |
| P | 22 | 0.73 | 0.35 |
| QB | 23 | 9.05 | 1.05 |
| RB | 18 | 0.67 | 0.41 |
| S | 21 | 2.28 | 0.94 |
| TE | 18 | 4.38 | 1.27 |
| WR | 38 | 8.16 | 1.9 |
