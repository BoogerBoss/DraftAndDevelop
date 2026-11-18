# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.15 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 26.85 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.15 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 4.38 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.11 | 1-2.5 | ok |
| ages | Oldest active | 40.80 | 40-43 | ok |
| ages | Players aged 40+ | 2.00 | 1-4 | ok |
| ages | RB mean age | 25.25 | 25-25.8 | ok |
| ages | LS mean age | 30.48 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 10.15 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.14 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=82) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=60) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=46) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=57) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=121) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=36) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=56) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=52) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=59) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=64) | 26.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.20 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.48 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.93 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 59.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.60 | 2-6 | ok |
| churn | All trades a year | 99.60 | 85-110 | ok |
| churn | Free-agent signings a year | 724.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.60 | 2-6 | **watch** |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.44 | 88-100 | ok |
| health | Mean overall of rostered players | 70.57 | 60-72 | ok |
| health | Rostered players rated 90+ | 26.60 | 20-80 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.47 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.06 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.8 | 27.03 | 15.92 | 4.13 | 0 | 38 | 14.59 | 69.26 | 27 | 0 | 91.18 | 6.71 | 0 | 11 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.87 | 26.93 | 17.04 | 4.42 | 0 | 38 | 9.59 | 69.86 | 30 | 0 | 93.63 | 8.5 | 0 | 678 | 63 | 2 | 378 (32, 10) |
| 2029 | 25.96 | 26.85 | 18.1 | 5.13 | 0 | 39 | 9.59 | 70.38 | 26 | 0 | 92.67 | 8.33 | 0 | 711 | 54 | 3 | 284 (28, 6) |
| 2030 | 26.01 | 26.6 | 16.04 | 5.31 | 1 | 40 | 9.69 | 70.57 | 28 | 0 | 91.5 | 9.27 | 0 | 703 | 55 | 3 | 316 (27, 4) |
| 2031 | 26.06 | 26.72 | 14.98 | 4.89 | 2 | 41 | 10.03 | 70.64 | 28 | 0 | 92.13 | 10.24 | 0 | 716 | 61 | 2 | 326 (27, 4) |
| 2032 | 26.08 | 26.68 | 13.03 | 5.13 | 2 | 42 | 10.16 | 70.64 | 23 | 0 | 92.8 | 8.42 | 0 | 829 | 62 | 5 | 372 (27, 3) |
| 2033 | 26.12 | 26.74 | 12.26 | 4.78 | 1 | 41 | 10.16 | 70.72 | 28 | 0 | 92.04 | 9.03 | 0 | 695 | 68 | 5 | 318 (27, 3) |
| 2034 | 26.15 | 26.92 | 12.26 | 4.72 | 3 | 40 | 10.16 | 70.56 | 29 | 0 | 92.55 | 8.62 | 0 | 729 | 74 | 11 | 324 (28, 3) |
| 2035 | 26.23 | 26.94 | 13.44 | 4.19 | 2 | 41 | 9.91 | 70.51 | 25 | 0 | 92.34 | 7.82 | 0 | 691 | 50 | 5 | 340 (28, 4) |
| 2036 | 26.16 | 26.95 | 14.77 | 3.07 | 2 | 40 | 10.38 | 70.44 | 28 | 1 | 92.66 | 10.74 | 0 | 676 | 64 | 7 | 334 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 44 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 57 | 11 | 6 | 36 | 0 | 2 | 7 |
| 2029 | 51 | 0 | 3 | 36 | 1 | 2 | 14 |
| 2030 | 49 | 3 | 6 | 36 | 0 | 3 | 27 |
| 2031 | 56 | 14 | 5 | 36 | 0 | 2 | 14 |
| 2032 | 58 | 13 | 4 | 36 | 1 | 4 | 14 |
| 2033 | 65 | 11 | 3 | 36 | 0 | 5 | 29 |
| 2034 | 69 | 13 | 5 | 36 | 0 | 11 | 13 |
| 2035 | 46 | 1 | 4 | 36 | 0 | 5 | 17 |
| 2036 | 57 | 17 | 7 | 36 | 0 | 7 | 19 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 97 | 7.07 | 5.73 | 1.68 | 3.71 | 6.86 | 85.4 / 28.2 |
| DL | 159 | 11.24 | 10.23 | 2.12 | 6.86 | 10.82 | 91 / 28.6 |
| Edge | 87 | 13.92 | 11.13 | 2.34 | 7.41 | 13.84 | 90.8 / 28.8 |
| FB | 67 | 0.67 | 0.61 | 0.39 | 0.54 | 0.62 | 78 / 29.2 |
| K | 83 | 1.48 | 1.12 | 0.37 | 0.62 | 1.52 | 85 / 33.4 |
| LB | 85 | 5.01 | 4.25 | 1.35 | 3.03 | 4.67 | 86 / 28 |
| LS | 43 | 0.48 | 0.46 | 0.39 | 0.44 | 0.37 | 75 / 32 |
| OL | 217 | 6.35 | 5.56 | 1.75 | 3.78 | 7.82 | 89.4 / 31.4 |
| P | 79 | 0.81 | 0.71 | 0.34 | 0.58 | 0.73 | 79.4 / 29.4 |
| QB | 52 | 14.69 | 13.26 | 4.41 | 12.42 | 14.63 | 87 / 32.2 |
| RB | 44 | 3.12 | 2.62 | 0.98 | 2.32 | 3.41 | 80.4 / 26.6 |
| S | 79 | 4.19 | 3.46 | 1.32 | 2.6 | 4.95 | 84 / 30 |
| TE | 47 | 3.68 | 3.08 | 1.15 | 3.1 | 3.97 | 84.6 / 29.2 |
| WR | 122 | 8.99 | 7.26 | 1.87 | 4.98 | 9.23 | 86.4 / 29 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 23 | 15 | 22 |
| 2029 | 21 | 16 | 25 |
| 2030 | 23 | 12 | 26 |
| 2031 | 19 | 13 | 24 |
| 2032 | 21 | 17 | 19 |
| 2033 | 32 | 13 | 21 |
| 2034 | 30 | 14 | 26 |
| 2035 | 28 | 6 | 14 |
| 2036 | 25 | 7 | 32 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 185 | 10.81 | 43 | 117 | 14 | 0 | 3 | 2 | 6 |
| 2029 | 201 | 8.19 | 36 | 106 | 8 | 1 | 6 | 7 | 37 |
| 2030 | 192 | 8.21 | 8 | 109 | 2 | 6 | 13 | 7 | 47 |
| 2031 | 176 | 0 | 12 | 102 | 2 | 4 | 8 | 11 | 37 |
| 2032 | 170 | 4.04 | 14 | 91 | 3 | 1 | 11 | 8 | 42 |
| 2033 | 162 | 0 | 13 | 94 | 5 | 2 | 7 | 7 | 34 |
| 2034 | 165 | 0.64 | 7 | 88 | 5 | 6 | 12 | 8 | 39 |
| 2035 | 162 | 55.22 | 8 | 97 | 4 | 2 | 6 | 4 | 41 |
| 2036 | 156 | 31.14 | 5 | 96 | 4 | 0 | 5 | 4 | 42 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.6 | 1.41 | 0.48 | 0.05 | -0.19 | -0.05 | -0.14 | 10.66 | 2.57 | -4.59 | -9.62 | 0 | 139 (1.63) |
| 2029 | 0.52 | 1.22 | 0.46 | 0.05 | -0.19 | -0.05 | -0.16 | 11 | 2.36 | -3.52 | -10.65 | 0 | 224 (1.71) |
| 2030 | 0.18 | 1.09 | 0.41 | 0.05 | -0.19 | -0.05 | -0.1 | 11.14 | 2.65 | -3.76 | -11.06 | 0 | 283 (1.77) |
| 2031 | 0.08 | 1.02 | 0.37 | 0.05 | -0.17 | -0.04 | -0.11 | 11.55 | 2.73 | -4.31 | -11.02 | 0 | 321 (1.89) |
| 2032 | -0 | 0.95 | 0.34 | 0.05 | -0.15 | -0.04 | -0.09 | 11.59 | 2.72 | -3.73 | -11.65 | 0 | 342 (1.91) |
| 2033 | 0.08 | 0.88 | 0.32 | 0.06 | -0.17 | -0.03 | -0.04 | 11.6 | 2.97 | -3.31 | -12.19 | 0 | 380 (2.03) |
| 2034 | -0.16 | 0.88 | 0.32 | 0.06 | -0.17 | -0.04 | -0.08 | 11.58 | 2.98 | -3.42 | -12.26 | 0 | 398 (1.97) |
| 2035 | -0.05 | 0.91 | 0.32 | 0.06 | -0.19 | -0.06 | -0.11 | 11.32 | 2.87 | -3.59 | -11.58 | 0 | 414 (2.06) |
| 2036 | -0.07 | 0.89 | 0.3 | 0.06 | -0.19 | -0.05 | -0.08 | 11.99 | 2.7 | -3.42 | -12.4 | 0.12 | 410 (2.09) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.64 |
| DL | 26.04 |
| Edge | 26 |
| FB | 26.14 |
| K | 27.17 |
| LB | 26.28 |
| LS | 29.55 |
| OL | 25.99 |
| P | 28.68 |
| QB | 27.91 |
| RB | 25.26 |
| S | 26.09 |
| ST | 28.26 |
| TE | 25.89 |
| WR | 25.6 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 19 | 5.55 | 2.01 |
| DL | 37 | 7.55 | 1.14 |
| Edge | 14 | 8.13 | 3.9 |
| FB | 13 | 0.61 | 0.49 |
| K | 20 | 0.61 | 0.37 |
| LB | 18 | 3.72 | 1.66 |
| LS | 7 | 0.43 | 0.41 |
| OL | 47 | 4.4 | 1.78 |
| P | 11 | 0.6 | 0.41 |
| QB | 14 | 13.1 | 5.57 |
| RB | 9 | 1.05 | 0.67 |
| S | 13 | 2.26 | 1.12 |
| TE | 4 | 1.89 | 1.84 |
| WR | 15 | 5.21 | 1.23 |
