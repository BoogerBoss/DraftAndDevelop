# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.43 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.15 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.33 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.12 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.63 | 1-2.5 | **watch** |
| ages | Oldest active | 40.20 | 40-43 | ok |
| ages | Players aged 40+ | 1.80 | 1-4 | ok |
| ages | RB mean age | 25.30 | 25-25.8 | ok |
| ages | LS mean age | 30.50 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.62 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.12 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=208) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=177) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=136) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=162) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=328) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=92) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=131) | 24.00 | 25-26 | **watch** |
| peaks | S median overall peak age (n=134) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=130) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=219) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.64 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.70 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 62.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 6.60 | 2-6 | **watch** |
| churn | All trades a year | 104.60 | 85-110 | ok |
| churn | Free-agent signings a year | 729.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 10.40 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.57 | 60-72 | ok |
| health | Rostered players rated 90+ | 39.60 | 20-80 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.18 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.28 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.16 | 25.98 | 10.44 | 2.54 | 0 | 39 | 15.16 | 67.52 | 4 | 0 | 87.27 | 5.87 | 0 | 8 | 36 | 3 | 0 (0, 0) |
| 2028 | 25.42 | 26.1 | 10.97 | 2.54 | 0 | 39 | 8.81 | 69.36 | 11 | 0 | 88.55 | 8.44 | 0 | 658 | 82 | 2 | 100 (27, 1) |
| 2029 | 25.7 | 26.37 | 12.03 | 3.66 | 0 | 39 | 8.59 | 70.81 | 23 | 0 | 86.98 | 8.08 | 0 | 638 | 63 | 4 | 177 (25, 1) |
| 2030 | 25.92 | 26.56 | 12.99 | 3.54 | 1 | 40 | 9.03 | 71.42 | 25 | 1 | 89.06 | 10.05 | 0 | 601 | 68 | 3 | 252 (26, 2) |
| 2031 | 26.16 | 26.81 | 14.68 | 4.13 | 0 | 39 | 9.03 | 71.91 | 32 | 0 | 92.71 | 10.09 | 0 | 637 | 74 | 4 | 281 (26, 2) |
| 2032 | 26.31 | 27.01 | 14.21 | 4.72 | 1 | 40 | 9.38 | 71.96 | 37 | 0 | 93.89 | 10.85 | 0 | 734 | 64 | 6 | 284 (26, 3) |
| 2033 | 26.43 | 27.19 | 14.86 | 4.89 | 0 | 39 | 9.38 | 72.04 | 42 | 0 | 94.55 | 10.38 | 0 | 712 | 74 | 8 | 320 (27, 3) |
| 2034 | 26.49 | 27.19 | 16.27 | 5.19 | 2 | 40 | 9.34 | 71.55 | 38 | 0 | 94.44 | 10.52 | 0 | 715 | 66 | 14 | 316 (28, 4) |
| 2035 | 26.53 | 27.26 | 18.46 | 5.42 | 3 | 41 | 9.59 | 71.39 | 42 | 0 | 94.12 | 10.52 | 0 | 732 | 70 | 13 | 291 (28, 4) |
| 2036 | 26.4 | 27.12 | 17.87 | 5.37 | 3 | 41 | 10.41 | 70.89 | 39 | 0 | 91.21 | 11.23 | 0 | 753 | 69 | 11 | 313 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 35 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 82 | 16 | 0 | 36 | 0 | 2 | 16 |
| 2029 | 61 | 15 | 2 | 36 | 0 | 4 | 20 |
| 2030 | 63 | 12 | 5 | 36 | 0 | 3 | 33 |
| 2031 | 69 | 7 | 5 | 36 | 0 | 4 | 17 |
| 2032 | 59 | 2 | 5 | 36 | 0 | 6 | 16 |
| 2033 | 65 | 2 | 9 | 36 | 0 | 8 | 20 |
| 2034 | 59 | 2 | 7 | 36 | 0 | 14 | 17 |
| 2035 | 62 | 4 | 8 | 36 | 0 | 13 | 17 |
| 2036 | 65 | 8 | 4 | 36 | 0 | 11 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 54 | 8.02 | 6.47 | 2.75 | 5.1 | 7.28 | 86.4 / 28.6 |
| DL | 62 | 9.72 | 9.38 | 4.47 | 9.05 | 11.37 | 91.6 / 29.8 |
| Edge | 34 | 10.01 | 8.66 | 4.97 | 8.13 | 9.92 | 85 / 29 |
| FB | 45 | 0.74 | 0.67 | 0.46 | 0.62 | 0.68 | 79.8 / 28 |
| K | 66 | 1.45 | 1.19 | 0.33 | 0.9 | 1.52 | 85.2 / 34 |
| LB | 50 | 3.89 | 3.25 | 1.8 | 2.75 | 3.9 | 82.6 / 27.4 |
| LS | 40 | 0.47 | 0.46 | 0.38 | 0.46 | 0.37 | 75.2 / 31.6 |
| OL | 73 | 7.5 | 6.77 | 3.23 | 5.84 | 8.67 | 91.4 / 31.2 |
| P | 54 | 0.98 | 0.85 | 0.36 | 0.81 | 0.97 | 85.2 / 32.4 |
| QB | 24 | 14.77 | 12.14 | 8.04 | 11.8 | 15.48 | 88.2 / 31.6 |
| RB | 30 | 4.41 | 3.32 | 1.36 | 3.44 | 5.28 | 87 / 27 |
| S | 46 | 5.33 | 4.26 | 1.85 | 3.53 | 5.58 | 86.4 / 30.6 |
| TE | 16 | 3.55 | 2.82 | 2.01 | 3.54 | 3.74 | 84 / 29 |
| WR | 50 | 11.49 | 10.19 | 4.85 | 9.84 | 12.11 | 90.8 / 29 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 3 | 10 | 22 |
| 2029 | 5 | 13 | 25 |
| 2030 | 13 | 10 | 24 |
| 2031 | 15 | 13 | 36 |
| 2032 | 15 | 16 | 23 |
| 2033 | 21 | 12 | 31 |
| 2034 | 31 | 14 | 20 |
| 2035 | 34 | 13 | 15 |
| 2036 | 23 | 12 | 28 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 134 | 0.12 | 39 | 95 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 164 | 9.46 | 36 | 127 | 0 | 0 | 0 | 0 | 1 |
| 2030 | 176 | 5.49 | 17 | 147 | 0 | 0 | 0 | 0 | 12 |
| 2031 | 177 | 11.41 | 16 | 154 | 0 | 0 | 0 | 0 | 7 |
| 2032 | 192 | 3.69 | 15 | 168 | 0 | 0 | 0 | 0 | 9 |
| 2033 | 205 | 12.64 | 8 | 182 | 0 | 0 | 0 | 0 | 15 |
| 2034 | 243 | 27.03 | 6 | 214 | 0 | 0 | 0 | 0 | 23 |
| 2035 | 264 | 3.46 | 9 | 229 | 0 | 0 | 0 | 0 | 26 |
| 2036 | 275 | 12.05 | 10 | 241 | 0 | 0 | 0 | 0 | 24 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.84 | 2.03 | 0.65 | 0.04 | -0.12 | -0.02 | -0.33 | 9.88 | 2.46 | -2.98 | -9.77 | 0 | 128 (1.43) |
| 2029 | 1.46 | 1.61 | 0.57 | 0.04 | -0.12 | -0.02 | -0.24 | 9.98 | 2.29 | -2.51 | -10.16 | 0 | 209 (1.58) |
| 2030 | 0.6 | 1.26 | 0.46 | 0.04 | -0.11 | -0.02 | -0.19 | 10.5 | 2.63 | -3.04 | -11.02 | 0.08 | 244 (1.75) |
| 2031 | 0.49 | 1.05 | 0.39 | 0.05 | -0.13 | -0.02 | -0.11 | 10.53 | 3.6 | -3.56 | -11.23 | -0.08 | 297 (1.97) |
| 2032 | 0.06 | 0.91 | 0.33 | 0.06 | -0.13 | -0.02 | -0.1 | 10.86 | 3.97 | -3.57 | -12.26 | 0 | 370 (1.87) |
| 2033 | 0.08 | 0.8 | 0.3 | 0.06 | -0.14 | -0.02 | -0.08 | 10.86 | 4.05 | -3.58 | -12.18 | 0 | 408 (1.95) |
| 2034 | -0.49 | 0.83 | 0.3 | 0.06 | -0.16 | -0.03 | -0.08 | 10.74 | 4.12 | -4.01 | -12.25 | 0 | 429 (1.91) |
| 2035 | -0.16 | 0.82 | 0.29 | 0.06 | -0.19 | -0.05 | -0.08 | 11.04 | 4.1 | -3.14 | -13.01 | 0 | 416 (2.11) |
| 2036 | -0.5 | 0.86 | 0.31 | 0.05 | -0.22 | -0.08 | -0.07 | 12.03 | 4.05 | -4.19 | -13.24 | 0 | 401 (2.16) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.85 |
| DL | 26.52 |
| Edge | 25.83 |
| FB | 26.41 |
| K | 28.59 |
| LB | 26.29 |
| LS | 29.38 |
| OL | 26.2 |
| P | 28.67 |
| QB | 28.87 |
| RB | 25.37 |
| S | 26.04 |
| ST | 28.84 |
| TE | 25.79 |
| WR | 25.78 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 16 | 5.62 | 3.34 |
| DL | 16 | 8.18 | 4.72 |
| Edge | 5 | 7.09 | 5.13 |
| FB | 11 | 0.62 | 0.54 |
| K | 12 | 0.64 | 0.34 |
| LB | 14 | 2.78 | 1.79 |
| LS | 7 | 0.43 | 0.39 |
| OL | 13 | 4.47 | 3.51 |
| P | 6 | 0.49 | 0.44 |
| QB | 7 | 10.66 | 7.09 |
| RB | 5 | 1.15 | 1.12 |
| S | 11 | 3.48 | 1.98 |
| TE | 3 | 1.85 | 1.98 |
| WR | 10 | 7.44 | 5.54 |
