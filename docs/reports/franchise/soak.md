# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.44 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.15 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.56 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.80 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.31 | 1-2.5 | ok |
| ages | Oldest active | 40.40 | 40-43 | ok |
| ages | Players aged 40+ | 1.80 | 1-4 | ok |
| ages | RB mean age | 25.31 | 25-25.8 | ok |
| ages | LS mean age | 30.72 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.59 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.02 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=204) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=174) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=144) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=166) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=322) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=89) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=130) | 24.00 | 25-26 | **watch** |
| peaks | S median overall peak age (n=151) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=128) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=214) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.22 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.08 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 59.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 6.20 | 2-6 | **watch** |
| churn | All trades a year | 101.40 | 85-110 | ok |
| churn | Free-agent signings a year | 707.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 8.80 | 2-6 | **watch** |
| owner | GMs fired a year | 5.80 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.35 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.79 | 88-100 | ok |
| health | Mean overall of rostered players | 71.68 | 60-72 | ok |
| health | Rostered players rated 90+ | 44.00 | 20-80 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.18 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.28 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.15 | 25.95 | 10.61 | 2.65 | 0 | 39 | 15.03 | 67.49 | 4 | 0 | 86.9 | 6.19 | 0 | 9 | 38 | 3 | 0 (0, 0) |
| 2028 | 25.39 | 26.09 | 11.03 | 2.83 | 1 | 40 | 8.84 | 69.26 | 12 | 0 | 88.15 | 8.46 | 0 | 611 | 83 | 1 | 92 (28, 1) |
| 2029 | 25.65 | 26.23 | 11.32 | 3.71 | 0 | 39 | 8.72 | 70.55 | 24 | 0 | 85.69 | 8.65 | 0 | 620 | 74 | 1 | 200 (27, 1) |
| 2030 | 25.97 | 26.54 | 13.27 | 4.01 | 1 | 40 | 8.66 | 71.56 | 26 | 0 | 87.27 | 6.99 | 0 | 674 | 54 | 1 | 224 (26, 2) |
| 2031 | 26.16 | 26.82 | 14.33 | 4.19 | 2 | 41 | 9.34 | 72.05 | 35 | 0 | 91.38 | 8.35 | 0 | 625 | 58 | 8 | 277 (26, 2) |
| 2032 | 26.31 | 26.89 | 13.8 | 4.48 | 2 | 40 | 9.19 | 72.11 | 44 | 0 | 92.43 | 9.22 | 0 | 678 | 59 | 8 | 319 (27, 3) |
| 2033 | 26.4 | 27.18 | 14.62 | 4.42 | 0 | 39 | 9.34 | 71.96 | 40 | 0 | 93.96 | 8.93 | 0 | 667 | 58 | 5 | 298 (27, 3) |
| 2034 | 26.51 | 27.23 | 17.04 | 4.83 | 3 | 40 | 9.47 | 71.87 | 43 | 0 | 93.81 | 11.58 | 0 | 702 | 75 | 11 | 301 (28, 3) |
| 2035 | 26.55 | 27.26 | 18.51 | 5.37 | 2 | 41 | 9.66 | 71.53 | 48 | 0 | 93.64 | 10.35 | 0 | 758 | 72 | 10 | 330 (28, 3) |
| 2036 | 26.43 | 27.2 | 18.81 | 4.89 | 2 | 42 | 10.31 | 70.94 | 45 | 0 | 92.25 | 10.32 | 0 | 733 | 63 | 10 | 334 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 37 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 83 | 16 | 0 | 36 | 0 | 1 | 17 |
| 2029 | 71 | 16 | 3 | 36 | 0 | 1 | 20 |
| 2030 | 51 | 7 | 3 | 36 | 0 | 1 | 40 |
| 2031 | 53 | 9 | 5 | 36 | 0 | 8 | 15 |
| 2032 | 53 | 4 | 6 | 36 | 1 | 7 | 16 |
| 2033 | 51 | 3 | 7 | 36 | 0 | 5 | 20 |
| 2034 | 67 | 11 | 8 | 36 | 0 | 11 | 15 |
| 2035 | 67 | 3 | 5 | 36 | 0 | 10 | 17 |
| 2036 | 58 | 15 | 5 | 36 | 0 | 10 | 18 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 47 | 7.43 | 6.12 | 3.05 | 6.14 | 8.15 | 87.8 / 28 |
| DL | 71 | 10.65 | 9.82 | 4.24 | 8.86 | 11.37 | 92 / 29.2 |
| Edge | 40 | 13.94 | 11.97 | 4.58 | 12.13 | 13.84 | 91.2 / 30.2 |
| FB | 52 | 0.66 | 0.62 | 0.45 | 0.61 | 0.59 | 77.2 / 28.6 |
| K | 62 | 1.36 | 1.09 | 0.4 | 0.83 | 1.45 | 84.2 / 33.8 |
| LB | 53 | 3.87 | 3.52 | 1.85 | 3.26 | 4.15 | 84 / 28 |
| LS | 42 | 0.48 | 0.45 | 0.38 | 0.44 | 0.42 | 80 / 32.6 |
| OL | 79 | 6.96 | 6.16 | 2.87 | 5.31 | 8.24 | 89.8 / 32 |
| P | 69 | 1.02 | 0.88 | 0.34 | 0.77 | 1.01 | 85.6 / 31 |
| QB | 20 | 15.37 | 12.99 | 9.12 | 13.7 | 16.35 | 89.4 / 31.2 |
| RB | 31 | 3.88 | 3.01 | 1.34 | 2.68 | 4.44 | 84 / 27.8 |
| S | 33 | 5.65 | 4.72 | 2.29 | 4.66 | 6.24 | 87.6 / 29.6 |
| TE | 16 | 3.44 | 2.62 | 1.71 | 3.13 | 3.97 | 85.2 / 29 |
| WR | 43 | 11.08 | 10.08 | 5.04 | 9.36 | 12.11 | 91.4 / 29 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 3 | 10 | 21 |
| 2029 | 4 | 13 | 29 |
| 2030 | 11 | 16 | 23 |
| 2031 | 14 | 16 | 46 |
| 2032 | 19 | 14 | 27 |
| 2033 | 22 | 12 | 23 |
| 2034 | 28 | 10 | 37 |
| 2035 | 25 | 8 | 21 |
| 2036 | 26 | 11 | 22 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 137 | 5.31 | 44 | 92 | 0 | 0 | 0 | 0 | 1 |
| 2029 | 154 | 21.28 | 38 | 115 | 0 | 0 | 0 | 0 | 1 |
| 2030 | 178 | 7.91 | 21 | 148 | 0 | 0 | 0 | 0 | 9 |
| 2031 | 193 | 12.23 | 17 | 161 | 0 | 0 | 0 | 0 | 15 |
| 2032 | 179 | 1.53 | 15 | 149 | 0 | 0 | 0 | 0 | 15 |
| 2033 | 212 | 7.59 | 7 | 187 | 0 | 0 | 0 | 0 | 18 |
| 2034 | 228 | 0.55 | 6 | 196 | 0 | 0 | 0 | 0 | 26 |
| 2035 | 298 | 4.91 | 11 | 263 | 0 | 0 | 0 | 0 | 24 |
| 2036 | 286 | 11.56 | 17 | 249 | 0 | 0 | 0 | 0 | 20 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.76 | 2.04 | 0.65 | 0.04 | -0.12 | -0.02 | -0.3 | 9.92 | 2.34 | -2.63 | -10.15 | 0 | 141 (1.62) |
| 2029 | 1.3 | 1.65 | 0.57 | 0.03 | -0.12 | -0.02 | -0.26 | 10.11 | 2.88 | -3.17 | -10.37 | 0 | 205 (1.65) |
| 2030 | 1.01 | 1.29 | 0.48 | 0.03 | -0.13 | -0.02 | -0.2 | 10.1 | 2.47 | -2.19 | -10.82 | 0 | 245 (1.76) |
| 2031 | 0.49 | 1.09 | 0.4 | 0.05 | -0.13 | -0.03 | -0.12 | 10.89 | 2.92 | -3.12 | -11.46 | 0 | 313 (1.92) |
| 2032 | 0.07 | 0.92 | 0.34 | 0.05 | -0.13 | -0.02 | -0.12 | 10.6 | 3.58 | -3.57 | -11.58 | 0 | 374 (1.92) |
| 2033 | -0.15 | 0.83 | 0.31 | 0.06 | -0.14 | -0.03 | -0.08 | 10.77 | 3.53 | -3.76 | -11.63 | 0 | 397 (1.92) |
| 2034 | -0.09 | 0.86 | 0.31 | 0.06 | -0.16 | -0.04 | -0.09 | 10.94 | 3.76 | -3.38 | -12.35 | 0 | 424 (1.93) |
| 2035 | -0.35 | 0.84 | 0.31 | 0.05 | -0.21 | -0.07 | -0.11 | 11.09 | 4.09 | -3.66 | -12.67 | 0 | 437 (2.08) |
| 2036 | -0.59 | 0.85 | 0.31 | 0.05 | -0.21 | -0.09 | -0.1 | 11.89 | 4.01 | -4.16 | -13.12 | 0 | 418 (2.12) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.83 |
| DL | 26.41 |
| Edge | 25.95 |
| FB | 26.26 |
| K | 27.44 |
| LB | 26.09 |
| LS | 28.96 |
| OL | 26.44 |
| P | 29.46 |
| QB | 28.39 |
| RB | 25.42 |
| S | 26.28 |
| ST | 28.56 |
| TE | 25.91 |
| WR | 25.85 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 15 | 5.16 | 3.23 |
| DL | 11 | 6.03 | 3.77 |
| Edge | 9 | 11.03 | 7.74 |
| FB | 14 | 0.59 | 0.5 |
| K | 13 | 0.65 | 0.45 |
| LB | 17 | 3.08 | 1.68 |
| LS | 5 | 0.36 | 0.38 |
| OL | 16 | 6.27 | 4.42 |
| P | 9 | 0.62 | 0.38 |
| QB | 5 | 11.89 | 9.13 |
| RB | 11 | 2.95 | 1.34 |
| S | 12 | 3.6 | 2.07 |
| TE | 2 | 2.23 | 2.23 |
| WR | 8 | 7.81 | 5.54 |
