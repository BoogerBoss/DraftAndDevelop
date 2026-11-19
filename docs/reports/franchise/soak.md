# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.18 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 26.80 | 26.8-27.6 | **watch** |
| ages | Share aged 30+ (%) | 13.40 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 4.58 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.31 | 1-2.5 | ok |
| ages | Oldest active | 40.60 | 40-43 | ok |
| ages | Players aged 40+ | 2.40 | 1-4 | ok |
| ages | RB mean age | 25.27 | 25-25.8 | ok |
| ages | LS mean age | 30.12 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 10.23 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.18 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=70) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=68) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=45) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=59) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=113) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=41) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=69) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=60) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=74) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.70 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.86 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 60.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 101.00 | 85-110 | ok |
| churn | Free-agent signings a year | 741.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.00 | 2-6 | ok |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.31 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.44 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.94 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.32 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.93 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.38 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.66 | 75-96 | ok |
| practice | Mean weekly practice grade | 61.62 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.66 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.57 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.31 | 0.3-0.5 | ok |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| health | Mean overall of rostered players | 70.10 | 60-72 | ok |
| health | Rostered players rated 90+ | 24.40 | 20-80 | ok |
| trend | Mean age change a season | 0.01 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.59 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.17 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.81 | 27 | 16.1 | 4.19 | 0 | 38 | 14.72 | 69.25 | 27 | 0 | 90.79 | 6.82 | 0 | 11 | 43 | 2 | 0 (0, 0) |
| 2028 | 25.88 | 26.96 | 16.98 | 4.19 | 0 | 38 | 9.5 | 69.75 | 35 | 0 | 93.58 | 7.19 | 0 | 639 | 67 | 2 | 380 (32, 10) |
| 2029 | 25.95 | 26.89 | 17.69 | 5.54 | 0 | 38 | 9.34 | 70.11 | 30 | 0 | 92.66 | 7.97 | 0 | 713 | 70 | 1 | 281 (29, 7) |
| 2030 | 26.01 | 26.83 | 16.63 | 4.97 | 0 | 39 | 9.38 | 70.32 | 31 | 1 | 91.8 | 9.94 | 0 | 701 | 70 | 2 | 301 (27, 5) |
| 2031 | 26.13 | 26.77 | 15.52 | 5.9 | 1 | 40 | 9.97 | 70.47 | 25 | 1 | 92.12 | 9.38 | 0 | 699 | 74 | 1 | 329 (27, 4) |
| 2032 | 26.14 | 26.8 | 13.5 | 5.48 | 1 | 40 | 10.06 | 70.42 | 23 | 0 | 90.98 | 10.57 | 0 | 801 | 57 | 3 | 356 (27, 3) |
| 2033 | 26.18 | 26.73 | 12.5 | 5.31 | 1 | 41 | 10.25 | 70.27 | 26 | 0 | 91.51 | 11.4 | 0 | 784 | 61 | 1 | 338 (27, 3) |
| 2034 | 26.22 | 26.81 | 12.74 | 4.89 | 4 | 40 | 10.09 | 70.13 | 25 | 0 | 89.12 | 7.99 | 0 | 673 | 64 | 7 | 357 (28, 3) |
| 2035 | 26.18 | 26.79 | 13.15 | 4.07 | 2 | 41 | 10.28 | 69.91 | 24 | 0 | 88.72 | 10.35 | 0 | 736 | 80 | 6 | 359 (28, 3) |
| 2036 | 26.17 | 26.85 | 15.09 | 3.13 | 4 | 41 | 10.47 | 69.76 | 24 | 0 | 88.18 | 8.97 | 0 | 711 | 63 | 3 | 326 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 61 | 11 | 6 | 36 | 0 | 2 | 10 |
| 2029 | 67 | 12 | 3 | 36 | 0 | 1 | 10 |
| 2030 | 64 | 6 | 6 | 36 | 0 | 2 | 29 |
| 2031 | 67 | 10 | 7 | 36 | 0 | 1 | 21 |
| 2032 | 53 | 7 | 4 | 36 | 0 | 3 | 17 |
| 2033 | 53 | 14 | 8 | 36 | 0 | 1 | 22 |
| 2034 | 60 | 14 | 4 | 36 | 0 | 7 | 17 |
| 2035 | 75 | 17 | 5 | 36 | 0 | 6 | 14 |
| 2036 | 59 | 11 | 4 | 36 | 0 | 3 | 15 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 127 | 6.37 | 5.31 | 1.35 | 3.64 | 6.05 | 83.4 / 28.6 |
| DL | 198 | 9.26 | 8.2 | 1.38 | 5.05 | 10.82 | 90.8 / 29.4 |
| Edge | 122 | 11.24 | 9.67 | 1.04 | 5.24 | 11.81 | 88.2 / 29.4 |
| FB | 78 | 0.63 | 0.57 | 0.4 | 0.49 | 0.52 | 73.8 / 29.4 |
| K | 81 | 1.62 | 1.29 | 0.39 | 0.91 | 1.85 | 88.6 / 33.4 |
| LB | 116 | 3.89 | 3.19 | 0.91 | 2.12 | 3.66 | 82.2 / 28.2 |
| LS | 52 | 0.5 | 0.48 | 0.39 | 0.45 | 0.42 | 79.8 / 32.4 |
| OL | 254 | 5.68 | 5.37 | 1.28 | 2.88 | 6.24 | 85 / 31.6 |
| P | 65 | 0.93 | 0.79 | 0.32 | 0.66 | 0.85 | 82.4 / 31 |
| QB | 103 | 14.97 | 12.42 | 2.42 | 7.27 | 16.35 | 89.2 / 32.8 |
| RB | 83 | 3.25 | 2.78 | 0.56 | 1.93 | 3.41 | 80 / 26.4 |
| S | 125 | 5.23 | 4.21 | 0.96 | 2.48 | 5.26 | 84.6 / 27.6 |
| TE | 64 | 3.06 | 2.67 | 0.9 | 2.29 | 3.31 | 82.4 / 30 |
| WR | 158 | 10.32 | 8.53 | 1.18 | 4.87 | 10.34 | 88.2 / 30 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 24 | 15 | 21 |
| 2029 | 19 | 17 | 27 |
| 2030 | 22 | 12 | 33 |
| 2031 | 25 | 7 | 25 |
| 2032 | 19 | 10 | 19 |
| 2033 | 25 | 12 | 22 |
| 2034 | 23 | 8 | 33 |
| 2035 | 26 | 4 | 14 |
| 2036 | 13 | 5 | 24 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 180 | 1.53 | 46 | 110 | 3 | 2 | 4 | 4 | 11 |
| 2029 | 191 | 0 | 26 | 115 | 6 | 1 | 2 | 11 | 30 |
| 2030 | 197 | 12.29 | 11 | 114 | 4 | 1 | 5 | 8 | 54 |
| 2031 | 168 | 14.73 | 9 | 105 | 11 | 4 | 4 | 10 | 25 |
| 2032 | 173 | 17.23 | 13 | 98 | 5 | 5 | 4 | 10 | 38 |
| 2033 | 165 | 0 | 14 | 101 | 3 | 2 | 6 | 5 | 34 |
| 2034 | 151 | 0 | 15 | 96 | 7 | 2 | 7 | 5 | 19 |
| 2035 | 167 | 0 | 8 | 99 | 7 | 1 | 5 | 6 | 41 |
| 2036 | 160 | 1.21 | 15 | 102 | 10 | 0 | 3 | 6 | 24 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.5 | 1.37 | 0.41 | 0.04 | -0.22 | -0.06 | -0.05 | 10.51 | 1.95 | -3.98 | -9.48 | 0 | 139 (1.99) |
| 2029 | 0.36 | 1.29 | 0.41 | 0.03 | -0.19 | -0.05 | -0.25 | 10.69 | 2.45 | -3.85 | -10.17 | 0 | 174 (1.97) |
| 2030 | 0.21 | 1.21 | 0.39 | 0.03 | -0.2 | -0.04 | -0.23 | 10.84 | 1.91 | -3.22 | -10.74 | 0.25 | 189 (1.92) |
| 2031 | 0.15 | 1.12 | 0.36 | 0.04 | -0.19 | -0.05 | -0.24 | 11.43 | 2.48 | -3.06 | -11.53 | -0.21 | 210 (1.86) |
| 2032 | -0.06 | 1.05 | 0.33 | 0.04 | -0.15 | -0.04 | -0.22 | 11.51 | 2.88 | -3.8 | -11.61 | -0.04 | 237 (1.79) |
| 2033 | -0.15 | 0.99 | 0.31 | 0.04 | -0.17 | -0.05 | -0.18 | 11.66 | 2.63 | -3.77 | -11.61 | 0 | 235 (1.8) |
| 2034 | -0.14 | 1 | 0.31 | 0.04 | -0.18 | -0.05 | -0.17 | 11.51 | 2.64 | -3.69 | -11.55 | 0 | 260 (1.74) |
| 2035 | -0.22 | 1.01 | 0.3 | 0.04 | -0.18 | -0.05 | -0.2 | 11.67 | 2.88 | -3.97 | -11.72 | 0 | 264 (1.87) |
| 2036 | -0.15 | 1.01 | 0.3 | 0.05 | -0.2 | -0.06 | -0.19 | 11.99 | 2.59 | -3.89 | -11.75 | 0 | 262 (1.73) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.8 |
| DL | 26.08 |
| Edge | 25.85 |
| FB | 25.97 |
| K | 27.68 |
| LB | 26.03 |
| LS | 29.29 |
| OL | 25.9 |
| P | 29.28 |
| QB | 28.15 |
| RB | 25.26 |
| S | 25.85 |
| ST | 28.63 |
| TE | 25.86 |
| WR | 25.63 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 30 | 4.7 | 1.28 |
| DL | 33 | 4.43 | 1.04 |
| Edge | 27 | 8.01 | 1.16 |
| FB | 21 | 0.58 | 0.44 |
| K | 17 | 0.69 | 0.42 |
| LB | 36 | 2.99 | 0.78 |
| LS | 6 | 0.43 | 0.42 |
| OL | 55 | 4.64 | 1.34 |
| P | 8 | 0.56 | 0.45 |
| QB | 22 | 8.67 | 2.56 |
| RB | 14 | 1.2 | 0.51 |
| S | 27 | 3.62 | 0.67 |
| TE | 13 | 2.08 | 1.09 |
| WR | 29 | 6.08 | 2.07 |
