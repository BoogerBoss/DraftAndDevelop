# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.21 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.93 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.00 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 4.95 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.34 | 1-2.5 | ok |
| ages | Oldest active | 40.20 | 40-43 | ok |
| ages | Players aged 40+ | 1.40 | 1-4 | ok |
| ages | RB mean age | 25.27 | 25-25.8 | ok |
| ages | LS mean age | 30.45 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 10.15 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.16 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=76) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=54) | 27.50 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=41) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=66) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=108) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=38) | 30.50 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=67) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=55) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=79) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.24 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.67 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 55.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.40 | 2-6 | ok |
| churn | All trades a year | 97.00 | 85-110 | ok |
| churn | Free-agent signings a year | 749.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.60 | 2-6 | ok |
| owner | GMs fired a year | 5.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.76 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.87 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.48 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.97 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 38.00 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.58 | 75-96 | ok |
| practice | Mean weekly practice grade | 61.58 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.40 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.90 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.00 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.92 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.91 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.08 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.74 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 2.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.40 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.39 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.77 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 19.26 | 10-50 | ok |
| health | Mean overall of rostered players | 70.41 | 60-72 | ok |
| health | Rostered players rated 90+ | 30.40 | 20-80 | ok |
| trend | Mean age change a season | -0.00 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.50 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.22 | -0.1-0.1 | **watch** |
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

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 106 | 8.59 | 7.11 | 1.6 | 4.88 | 8.15 | 88 / 28.6 |
| DL | 168 | 9.28 | 7.93 | 1.7 | 4.91 | 9.76 | 89.4 / 29 |
| Edge | 123 | 13.53 | 11.34 | 1.49 | 6.61 | 14.54 | 91.6 / 30.4 |
| FB | 73 | 0.67 | 0.63 | 0.41 | 0.58 | 0.65 | 78.6 / 29 |
| K | 67 | 1.3 | 1.03 | 0.37 | 0.71 | 1.3 | 82 / 33.6 |
| LB | 120 | 4.38 | 3.59 | 1.09 | 2.43 | 4.4 | 85 / 28.4 |
| LS | 44 | 0.49 | 0.46 | 0.38 | 0.43 | 0.42 | 79.8 / 32 |
| OL | 236 | 6.6 | 5.9 | 1.59 | 3.4 | 8.24 | 90.4 / 32.4 |
| P | 74 | 1.2 | 1 | 0.34 | 0.69 | 1.2 | 89.6 / 33.4 |
| QB | 67 | 13.46 | 10.24 | 3.2 | 7.02 | 14.63 | 87 / 32.6 |
| RB | 65 | 3.72 | 2.87 | 0.76 | 2.05 | 3.91 | 82 / 27.4 |
| S | 112 | 5.89 | 4.65 | 0.96 | 2.89 | 5.58 | 86 / 28.8 |
| TE | 68 | 3.76 | 3.09 | 1.09 | 2.36 | 4.21 | 85.6 / 30.6 |
| WR | 135 | 8.92 | 7.74 | 1.74 | 5.55 | 9.23 | 86.2 / 29.6 |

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

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.77 |
| DL | 26.25 |
| Edge | 25.84 |
| FB | 25.92 |
| K | 27.6 |
| LB | 26.23 |
| LS | 29.75 |
| OL | 25.95 |
| P | 29.24 |
| QB | 27.99 |
| RB | 25.16 |
| S | 25.91 |
| ST | 28.71 |
| TE | 25.88 |
| WR | 25.49 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 19 | 7.24 | 2.02 |
| DL | 30 | 6.38 | 2.43 |
| Edge | 13 | 8.2 | 2.43 |
| FB | 17 | 0.62 | 0.46 |
| K | 10 | 0.62 | 0.39 |
| LB | 35 | 3.17 | 0.73 |
| LS | 6 | 0.39 | 0.39 |
| OL | 48 | 3.87 | 1.7 |
| P | 17 | 0.76 | 0.41 |
| QB | 11 | 8.13 | 4.87 |
| RB | 12 | 1.08 | 0.54 |
| S | 24 | 3.4 | 1.06 |
| TE | 16 | 2.43 | 1.38 |
| WR | 22 | 7.52 | 1.68 |
