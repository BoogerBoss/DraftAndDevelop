# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.45 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.20 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.47 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.78 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.28 | 1-2.5 | ok |
| ages | Oldest active | 40.40 | 40-43 | ok |
| ages | Players aged 40+ | 2.40 | 1-4 | ok |
| ages | RB mean age | 25.29 | 25-25.8 | ok |
| ages | LS mean age | 30.45 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.46 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.06 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=188) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=160) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=143) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=167) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=323) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=95) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=128) | 24.00 | 25-26 | **watch** |
| peaks | S median overall peak age (n=152) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=121) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=214) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.82 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 80.00 | 80-100 | ok |
| cap | Mean dead money (% of cap) | 9.75 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 57.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 7.20 | 2-6 | **watch** |
| churn | All trades a year | 101.00 | 85-110 | ok |
| churn | Free-agent signings a year | 704.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 8.60 | 2-6 | **watch** |
| owner | GMs fired a year | 5.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.62 | 88-100 | ok |
| health | Mean overall of rostered players | 71.66 | 60-72 | ok |
| health | Rostered players rated 90+ | 39.60 | 20-80 | ok |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.06 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.31 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.15 | 25.95 | 10.61 | 2.65 | 0 | 39 | 15.03 | 67.49 | 4 | 0 | 86.9 | 6.19 | 0 | 9 | 38 | 3 | 0 (0, 0) |
| 2028 | 25.4 | 26.12 | 10.97 | 2.77 | 0 | 38 | 8.94 | 69.24 | 12 | 0 | 89.52 | 8.66 | 0 | 625 | 74 | 1 | 92 (28, 1) |
| 2029 | 25.72 | 26.32 | 11.97 | 3.95 | 0 | 39 | 8.53 | 70.74 | 25 | 0 | 87.26 | 7.16 | 0 | 575 | 61 | 2 | 178 (25, 1) |
| 2030 | 26.02 | 26.64 | 13.86 | 4.07 | 2 | 40 | 8.53 | 71.57 | 26 | 0 | 88.14 | 7.44 | 0 | 617 | 70 | 2 | 225 (26, 2) |
| 2031 | 26.2 | 26.78 | 14.62 | 4.25 | 2 | 40 | 8.97 | 72.03 | 32 | 0 | 91.85 | 9.99 | 0 | 671 | 61 | 8 | 266 (26, 2) |
| 2032 | 26.38 | 26.98 | 14.45 | 4.6 | 3 | 41 | 8.78 | 72.21 | 37 | 0 | 94.79 | 9.18 | 0 | 691 | 57 | 5 | 308 (27, 3) |
| 2033 | 26.4 | 27.23 | 14.67 | 4.62 | 0 | 39 | 9.47 | 71.97 | 43 | 1 | 93.27 | 8.99 | 0 | 605 | 61 | 6 | 283 (27, 3) |
| 2034 | 26.55 | 27.29 | 16.98 | 5.07 | 3 | 40 | 9.22 | 71.8 | 40 | 0 | 94.25 | 9.25 | 0 | 742 | 60 | 12 | 306 (27, 3) |
| 2035 | 26.51 | 27.23 | 17.96 | 4.78 | 3 | 41 | 9.56 | 71.4 | 41 | 1 | 94.03 | 11.46 | 0 | 759 | 76 | 15 | 325 (28, 3) |
| 2036 | 26.4 | 27.29 | 18.28 | 4.83 | 3 | 41 | 10.28 | 70.94 | 37 | 0 | 92.75 | 9.88 | 0 | 723 | 71 | 5 | 327 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 37 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 73 | 16 | 1 | 36 | 0 | 1 | 15 |
| 2029 | 59 | 15 | 2 | 36 | 0 | 2 | 21 |
| 2030 | 68 | 12 | 2 | 36 | 0 | 2 | 49 |
| 2031 | 55 | 14 | 6 | 36 | 1 | 7 | 19 |
| 2032 | 52 | 4 | 5 | 36 | 0 | 5 | 17 |
| 2033 | 54 | 12 | 7 | 36 | 0 | 6 | 15 |
| 2034 | 49 | 1 | 11 | 36 | 0 | 12 | 16 |
| 2035 | 69 | 6 | 7 | 36 | 0 | 15 | 18 |
| 2036 | 65 | 8 | 6 | 36 | 0 | 5 | 14 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 41 | 6.25 | 5.42 | 3.03 | 5.05 | 6.45 | 83.8 / 28.6 |
| DL | 73 | 10.75 | 9.45 | 3.85 | 7.84 | 11.37 | 92 / 30 |
| Edge | 41 | 11.12 | 9.5 | 4.05 | 8.89 | 11.17 | 87.2 / 29.6 |
| FB | 53 | 0.7 | 0.66 | 0.42 | 0.65 | 0.71 | 80.6 / 28.8 |
| K | 64 | 1.26 | 1.07 | 0.36 | 0.88 | 1.23 | 81.4 / 33.8 |
| LB | 57 | 3.7 | 3.13 | 1.65 | 2.71 | 3.9 | 82.6 / 28.4 |
| LS | 33 | 0.45 | 0.44 | 0.36 | 0.43 | 0.36 | 73 / 30.2 |
| OL | 88 | 6.93 | 6.33 | 2.92 | 5.63 | 7.82 | 89.2 / 31 |
| P | 63 | 1.02 | 0.91 | 0.33 | 0.83 | 1.06 | 86.6 / 31.2 |
| QB | 32 | 18.01 | 15.15 | 9.17 | 14.69 | 19.08 | 92 / 32.4 |
| RB | 23 | 3.77 | 2.8 | 1.34 | 2.87 | 4.17 | 82.8 / 26.2 |
| S | 42 | 5.84 | 4.99 | 2.09 | 4.4 | 6.24 | 87.8 / 30.2 |
| TE | 19 | 4.01 | 3.31 | 1.95 | 3.61 | 4.45 | 87 / 29.8 |
| WR | 48 | 9.63 | 8.35 | 3.82 | 8.3 | 10.92 | 89.2 / 28.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 3 | 10 | 21 |
| 2029 | 4 | 12 | 25 |
| 2030 | 13 | 14 | 26 |
| 2031 | 17 | 14 | 34 |
| 2032 | 17 | 14 | 25 |
| 2033 | 19 | 12 | 29 |
| 2034 | 24 | 11 | 29 |
| 2035 | 26 | 7 | 26 |
| 2036 | 22 | 9 | 27 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 137 | 5.31 | 44 | 92 | 0 | 0 | 0 | 0 | 1 |
| 2029 | 159 | 12.91 | 35 | 121 | 0 | 0 | 0 | 0 | 3 |
| 2030 | 178 | 10.52 | 14 | 155 | 0 | 0 | 0 | 0 | 9 |
| 2031 | 194 | 2.07 | 16 | 164 | 0 | 0 | 0 | 0 | 14 |
| 2032 | 188 | 4.16 | 15 | 160 | 0 | 0 | 0 | 0 | 13 |
| 2033 | 198 | 19.76 | 7 | 173 | 0 | 0 | 0 | 0 | 18 |
| 2034 | 231 | 6.79 | 12 | 198 | 0 | 0 | 0 | 0 | 21 |
| 2035 | 287 | 10.39 | 10 | 252 | 0 | 0 | 0 | 0 | 25 |
| 2036 | 271 | 9.54 | 9 | 242 | 0 | 0 | 0 | 0 | 20 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.75 | 2.02 | 0.64 | 0.04 | -0.14 | -0.02 | -0.31 | 9.99 | 2.35 | -2.63 | -10.18 | 0 | 139 (1.65) |
| 2029 | 1.51 | 1.64 | 0.57 | 0.03 | -0.13 | -0.02 | -0.26 | 9.91 | 2.59 | -2.46 | -10.37 | 0 | 197 (1.73) |
| 2030 | 0.82 | 1.27 | 0.48 | 0.04 | -0.15 | -0.03 | -0.19 | 9.96 | 2.85 | -2.63 | -10.76 | 0 | 265 (1.8) |
| 2031 | 0.46 | 1.07 | 0.39 | 0.05 | -0.13 | -0.02 | -0.14 | 10.45 | 3.05 | -3.06 | -11.2 | 0 | 321 (1.86) |
| 2032 | 0.17 | 0.91 | 0.33 | 0.06 | -0.13 | -0.03 | -0.11 | 10.22 | 3.92 | -3.6 | -11.39 | 0 | 377 (1.87) |
| 2033 | -0.24 | 0.83 | 0.31 | 0.06 | -0.14 | -0.03 | -0.07 | 10.94 | 3.68 | -3.13 | -12.93 | 0.26 | 394 (2.04) |
| 2034 | -0.17 | 0.82 | 0.3 | 0.05 | -0.17 | -0.06 | -0.09 | 10.62 | 4.6 | -3.47 | -12.51 | -0.25 | 411 (2.09) |
| 2035 | -0.4 | 0.83 | 0.3 | 0.06 | -0.21 | -0.07 | -0.09 | 11.02 | 4.21 | -3.89 | -12.69 | 0.13 | 400 (2.1) |
| 2036 | -0.47 | 0.92 | 0.31 | 0.06 | -0.22 | -0.08 | -0.1 | 11.9 | 3.62 | -4.35 | -12.41 | -0.13 | 385 (2.15) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.85 |
| DL | 26.23 |
| Edge | 25.99 |
| FB | 26.03 |
| K | 28.39 |
| LB | 26.01 |
| LS | 29.5 |
| OL | 26.35 |
| P | 28.55 |
| QB | 28.73 |
| RB | 25.13 |
| S | 26.53 |
| ST | 28.72 |
| TE | 25.88 |
| WR | 25.82 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 12 | 5.45 | 3.16 |
| DL | 20 | 8.67 | 4.31 |
| Edge | 11 | 7.84 | 5.19 |
| FB | 16 | 0.65 | 0.48 |
| K | 11 | 0.71 | 0.52 |
| LB | 19 | 2.27 | 1.58 |
| LS | 4 | 0.38 | 0.39 |
| OL | 29 | 5.69 | 3.26 |
| P | 5 | 0.39 | 0.33 |
| QB | 10 | 14.2 | 10.33 |
| RB | 6 | 1 | 0.59 |
| S | 17 | 4.42 | 1.84 |
| TE | 7 | 2.86 | 1.95 |
| WR | 16 | 5.1 | 3.55 |
