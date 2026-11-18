# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.45 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.18 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.88 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.15 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.50 | 1-2.5 | ok |
| ages | Oldest active | 40.00 | 40-43 | ok |
| ages | Players aged 40+ | 1.60 | 1-4 | ok |
| ages | RB mean age | 25.28 | 25-25.8 | ok |
| ages | LS mean age | 31.15 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.59 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 3.96 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=202) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=171) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=143) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=162) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=331) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=91) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=127) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=162) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=130) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=215) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.80 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.91 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.82 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 67.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 7.40 | 2-6 | **watch** |
| churn | All trades a year | 110.40 | 85-110 | **watch** |
| churn | Free-agent signings a year | 692.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 10.00 | 2-6 | **watch** |
| owner | GMs fired a year | 4.80 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 96.46 | 88-100 | ok |
| health | Mean overall of rostered players | 71.73 | 60-72 | ok |
| health | Rostered players rated 90+ | 41.40 | 20-80 | ok |
| trend | Mean age change a season | 0.05 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.16 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.20 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.15 | 25.95 | 10.61 | 2.65 | 0 | 39 | 15.03 | 67.49 | 4 | 0 | 86.9 | 6.19 | 0 | 9 | 38 | 3 | 0 (0, 0) |
| 2028 | 25.4 | 26.14 | 11.03 | 3.01 | 1 | 40 | 8.66 | 69.27 | 12 | 0 | 88.86 | 8.66 | 0 | 623 | 70 | 1 | 92 (28, 1) |
| 2029 | 25.67 | 26.28 | 11.5 | 3.71 | 0 | 39 | 8.88 | 70.59 | 23 | 0 | 86.25 | 7.91 | 0 | 601 | 81 | 1 | 182 (25, 1) |
| 2030 | 25.99 | 26.53 | 13.86 | 4.07 | 1 | 40 | 8.63 | 71.54 | 28 | 0 | 87.27 | 8.59 | 0 | 632 | 75 | 2 | 253 (26, 2) |
| 2031 | 26.16 | 26.71 | 14.56 | 4.36 | 3 | 41 | 9.31 | 71.9 | 34 | 0 | 91.84 | 9.78 | 0 | 615 | 70 | 8 | 259 (26, 2) |
| 2032 | 26.31 | 26.93 | 14.1 | 4.48 | 1 | 40 | 9.34 | 72.06 | 41 | 1 | 93.93 | 10.21 | 0 | 704 | 79 | 10 | 318 (27, 2) |
| 2033 | 26.38 | 27.15 | 14.94 | 5.02 | 0 | 39 | 9.59 | 71.92 | 42 | 1 | 93.02 | 9.91 | 0 | 661 | 65 | 10 | 299 (27, 3) |
| 2034 | 26.57 | 27.25 | 17.63 | 5.78 | 1 | 40 | 9.13 | 71.92 | 38 | 1 | 92.72 | 10.97 | 0 | 718 | 71 | 9 | 314 (27, 3) |
| 2035 | 26.52 | 27.34 | 18.57 | 5.31 | 2 | 40 | 9.69 | 71.45 | 44 | 0 | 92.84 | 10.48 | 0 | 714 | 82 | 10 | 339 (28, 3) |
| 2036 | 26.48 | 27.24 | 19.17 | 5.15 | 4 | 41 | 10.22 | 71.31 | 42 | 1 | 92.06 | 12.55 | 0 | 664 | 75 | 11 | 315 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 37 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 70 | 16 | 0 | 36 | 0 | 1 | 15 |
| 2029 | 77 | 15 | 4 | 36 | 0 | 1 | 21 |
| 2030 | 73 | 12 | 2 | 36 | 0 | 2 | 40 |
| 2031 | 63 | 14 | 7 | 36 | 0 | 8 | 23 |
| 2032 | 71 | 12 | 8 | 36 | 0 | 10 | 20 |
| 2033 | 58 | 6 | 7 | 36 | 0 | 10 | 17 |
| 2034 | 64 | 5 | 7 | 36 | 0 | 9 | 13 |
| 2035 | 77 | 10 | 5 | 36 | 0 | 10 | 17 |
| 2036 | 65 | 10 | 10 | 36 | 0 | 11 | 15 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 42 | 8.32 | 7.06 | 3.38 | 6.36 | 8.59 | 88.8 / 27.8 |
| DL | 66 | 10.43 | 9.31 | 3.77 | 8.22 | 11.37 | 92.4 / 30.2 |
| Edge | 39 | 13.29 | 11.48 | 6.05 | 10.73 | 13.15 | 89.8 / 29.8 |
| FB | 45 | 0.66 | 0.6 | 0.43 | 0.59 | 0.59 | 76.8 / 28.2 |
| K | 53 | 1.26 | 1.05 | 0.35 | 0.93 | 1.23 | 81.4 / 33.6 |
| LB | 48 | 4.26 | 3.68 | 1.99 | 3.2 | 4.4 | 85.2 / 28.2 |
| LS | 36 | 0.48 | 0.46 | 0.38 | 0.46 | 0.36 | 74 / 30.2 |
| OL | 85 | 8.13 | 7.21 | 3.38 | 5.87 | 9.1 | 92 / 32 |
| P | 61 | 1.11 | 0.96 | 0.38 | 0.85 | 1.1 | 87.8 / 32.8 |
| QB | 23 | 13.12 | 11.44 | 8.29 | 11.99 | 14.63 | 87.2 / 32.8 |
| RB | 18 | 3.5 | 2.48 | 1.17 | 3.17 | 3.91 | 81.6 / 27.6 |
| S | 30 | 5.17 | 4.06 | 1.61 | 4 | 4.95 | 84.2 / 29.4 |
| TE | 14 | 3.97 | 3.13 | 2.5 | 4.13 | 3.97 | 85.4 / 28.4 |
| WR | 36 | 10.44 | 9.36 | 4.31 | 9.09 | 11.51 | 89.8 / 28.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 3 | 10 | 21 |
| 2029 | 5 | 12 | 24 |
| 2030 | 14 | 13 | 22 |
| 2031 | 19 | 14 | 41 |
| 2032 | 19 | 16 | 26 |
| 2033 | 24 | 12 | 30 |
| 2034 | 27 | 13 | 32 |
| 2035 | 34 | 9 | 24 |
| 2036 | 29 | 8 | 28 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 137 | 5.31 | 44 | 92 | 0 | 0 | 0 | 0 | 1 |
| 2029 | 171 | 16.1 | 35 | 132 | 0 | 0 | 0 | 0 | 4 |
| 2030 | 165 | 13.05 | 14 | 144 | 0 | 0 | 0 | 0 | 7 |
| 2031 | 189 | 5.13 | 13 | 171 | 0 | 0 | 0 | 0 | 5 |
| 2032 | 185 | 4.44 | 19 | 153 | 0 | 0 | 0 | 0 | 13 |
| 2033 | 202 | 26.96 | 14 | 175 | 0 | 0 | 0 | 0 | 13 |
| 2034 | 255 | 0.31 | 13 | 224 | 0 | 0 | 0 | 0 | 18 |
| 2035 | 279 | 13.2 | 9 | 252 | 0 | 0 | 0 | 0 | 18 |
| 2036 | 274 | 4.46 | 8 | 240 | 0 | 0 | 0 | 0 | 26 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.78 | 2.03 | 0.64 | 0.04 | -0.13 | -0.02 | -0.3 | 9.72 | 2.54 | -2.63 | -10.09 | 0 | 135 (1.62) |
| 2029 | 1.32 | 1.63 | 0.57 | 0.03 | -0.12 | -0.02 | -0.24 | 10.27 | 2.49 | -2.57 | -10.73 | 0 | 199 (1.76) |
| 2030 | 0.94 | 1.26 | 0.47 | 0.04 | -0.13 | -0.02 | -0.18 | 10.05 | 2.83 | -3.22 | -10.16 | 0 | 242 (1.74) |
| 2031 | 0.36 | 1.05 | 0.38 | 0.06 | -0.12 | -0.02 | -0.13 | 10.81 | 3.26 | -3.03 | -11.89 | 0 | 303 (1.81) |
| 2032 | 0.17 | 0.93 | 0.34 | 0.05 | -0.12 | -0.02 | -0.12 | 10.78 | 4.37 | -3.83 | -12.26 | 0.04 | 334 (1.91) |
| 2033 | -0.14 | 0.84 | 0.32 | 0.06 | -0.16 | -0.03 | -0.07 | 11.05 | 3.63 | -2.59 | -13.24 | 0.04 | 367 (2.01) |
| 2034 | -0 | 0.83 | 0.31 | 0.06 | -0.18 | -0.05 | -0.07 | 10.59 | 4.31 | -3.12 | -13.33 | 0.64 | 408 (2.12) |
| 2035 | -0.46 | 0.86 | 0.3 | 0.05 | -0.18 | -0.06 | -0.09 | 11.1 | 4.32 | -4.19 | -11.85 | -0.72 | 408 (2.12) |
| 2036 | -0.15 | 0.86 | 0.3 | 0.05 | -0.21 | -0.08 | -0.08 | 11.86 | 3.64 | -3.69 | -13.06 | 0.25 | 405 (2.05) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.88 |
| DL | 26.37 |
| Edge | 26.01 |
| FB | 26.33 |
| K | 27.91 |
| LB | 26.32 |
| LS | 31.44 |
| OL | 26.54 |
| P | 29.34 |
| QB | 28.79 |
| RB | 25.3 |
| S | 26.07 |
| ST | 29.24 |
| TE | 25.79 |
| WR | 25.77 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 10 | 5.19 | 3.54 |
| DL | 17 | 7.33 | 3.74 |
| Edge | 10 | 10.21 | 7.02 |
| FB | 12 | 0.58 | 0.45 |
| K | 12 | 0.71 | 0.4 |
| LB | 15 | 3.11 | 1.92 |
| LS | 6 | 0.45 | 0.44 |
| OL | 21 | 6.04 | 4.37 |
| P | 6 | 0.48 | 0.45 |
| QB | 3 | 11.2 | 10.51 |
| RB | 4 | 1.34 | 0.87 |
| S | 8 | 3.72 | 2.93 |
| TE | 5 | 2.75 | 3.16 |
| WR | 7 | 6.48 | 5.69 |
