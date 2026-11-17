# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.44 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.15 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.50 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.67 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.24 | 1-2.5 | ok |
| ages | Oldest active | 40.60 | 40-43 | ok |
| ages | Players aged 40+ | 2.20 | 1-4 | ok |
| ages | RB mean age | 25.19 | 25-25.8 | ok |
| ages | LS mean age | 30.65 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.70 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.00 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=200) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=177) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=140) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=156) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=334) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=90) | 27.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=127) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=152) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=123) | 25.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=218) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.17 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.93 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 59.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 6.40 | 2-6 | **watch** |
| churn | All trades a year | 101.60 | 85-110 | ok |
| churn | Free-agent signings a year | 739.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 8.80 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.56 | 60-72 | ok |
| health | Rostered players rated 90+ | 36.80 | 20-80 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.19 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.27 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.16 | 25.98 | 10.44 | 2.54 | 0 | 39 | 15.16 | 67.52 | 4 | 0 | 87.27 | 5.87 | 0 | 8 | 36 | 3 | 0 (0, 0) |
| 2028 | 25.42 | 26.1 | 10.97 | 2.54 | 0 | 39 | 8.81 | 69.36 | 11 | 0 | 88.55 | 8.44 | 0 | 658 | 82 | 2 | 100 (27, 1) |
| 2029 | 25.7 | 26.37 | 12.03 | 3.66 | 0 | 39 | 8.59 | 70.81 | 23 | 0 | 86.98 | 8.08 | 0 | 638 | 63 | 4 | 177 (25, 1) |
| 2030 | 25.93 | 26.53 | 12.87 | 3.66 | 1 | 40 | 8.97 | 71.42 | 25 | 1 | 88.85 | 10.23 | 0 | 600 | 72 | 3 | 252 (26, 2) |
| 2031 | 26.12 | 26.83 | 14.03 | 4.07 | 0 | 39 | 8.97 | 71.9 | 30 | 0 | 92.72 | 10.18 | 0 | 591 | 62 | 5 | 255 (26, 2) |
| 2032 | 26.31 | 26.98 | 14.03 | 4.19 | 1 | 40 | 9.38 | 72.02 | 36 | 0 | 93.94 | 8.64 | 0 | 676 | 51 | 7 | 313 (27, 3) |
| 2033 | 26.43 | 27.12 | 14.45 | 4.54 | 2 | 40 | 9.53 | 71.9 | 39 | 0 | 93.72 | 9.85 | 0 | 680 | 76 | 8 | 318 (27, 3) |
| 2034 | 26.49 | 27.14 | 16.57 | 4.83 | 2 | 40 | 9.59 | 71.63 | 36 | 0 | 91.73 | 9.02 | 0 | 820 | 73 | 10 | 317 (28, 4) |
| 2035 | 26.5 | 27.23 | 18.16 | 4.72 | 2 | 41 | 9.69 | 71.25 | 35 | 0 | 93.43 | 10.3 | 0 | 748 | 63 | 8 | 303 (28, 3) |
| 2036 | 26.45 | 27.29 | 19.28 | 5.07 | 4 | 42 | 10.31 | 70.98 | 38 | 0 | 93.03 | 11.83 | 0 | 775 | 65 | 11 | 313 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 35 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 82 | 16 | 0 | 36 | 0 | 2 | 16 |
| 2029 | 61 | 15 | 2 | 36 | 0 | 4 | 20 |
| 2030 | 67 | 12 | 5 | 36 | 0 | 3 | 33 |
| 2031 | 55 | 7 | 7 | 36 | 1 | 4 | 17 |
| 2032 | 44 | 2 | 7 | 36 | 1 | 6 | 15 |
| 2033 | 69 | 5 | 7 | 36 | 0 | 8 | 17 |
| 2034 | 67 | 0 | 6 | 36 | 0 | 10 | 12 |
| 2035 | 58 | 8 | 5 | 36 | 0 | 8 | 20 |
| 2036 | 58 | 11 | 7 | 36 | 0 | 11 | 18 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 48 | 8.22 | 6.52 | 3.06 | 5.28 | 8.6 | 88.6 / 27.8 |
| DL | 63 | 9.18 | 8.6 | 3.86 | 8.05 | 10.28 | 89.8 / 29.4 |
| Edge | 34 | 12.27 | 10.62 | 5.2 | 9.8 | 13.15 | 90.2 / 30.2 |
| FB | 45 | 0.79 | 0.69 | 0.48 | 0.61 | 0.71 | 80.8 / 28.2 |
| K | 65 | 1.26 | 0.99 | 0.35 | 0.68 | 1.3 | 81.6 / 32.4 |
| LB | 57 | 4.83 | 3.97 | 1.66 | 3.24 | 4.67 | 85.8 / 28 |
| LS | 42 | 0.48 | 0.47 | 0.38 | 0.46 | 0.46 | 83 / 33.6 |
| OL | 100 | 7.62 | 6.74 | 3.01 | 5.5 | 8.24 | 89.8 / 31.8 |
| P | 56 | 0.95 | 0.87 | 0.35 | 0.82 | 1.01 | 85.6 / 32.6 |
| QB | 28 | 16.07 | 14.04 | 9.41 | 15.54 | 16.35 | 88.8 / 31.4 |
| RB | 35 | 4.2 | 3.37 | 1.32 | 2.93 | 4.99 | 86 / 26.6 |
| S | 49 | 5.97 | 4.62 | 1.69 | 3.54 | 6.24 | 88.4 / 30.2 |
| TE | 19 | 3.27 | 2.68 | 1.96 | 2.88 | 3.52 | 82.8 / 30.6 |
| WR | 46 | 11.06 | 9.61 | 4.1 | 9.34 | 11.51 | 90.4 / 28.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 3 | 10 | 22 |
| 2029 | 5 | 13 | 25 |
| 2030 | 13 | 10 | 24 |
| 2031 | 17 | 12 | 37 |
| 2032 | 16 | 13 | 30 |
| 2033 | 21 | 14 | 27 |
| 2034 | 26 | 15 | 27 |
| 2035 | 29 | 12 | 19 |
| 2036 | 29 | 11 | 32 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 134 | 0.12 | 39 | 95 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 164 | 9.46 | 36 | 127 | 0 | 0 | 0 | 0 | 1 |
| 2030 | 176 | 5.49 | 17 | 147 | 0 | 0 | 0 | 0 | 12 |
| 2031 | 180 | 12.05 | 14 | 157 | 0 | 0 | 0 | 0 | 9 |
| 2032 | 169 | 6.46 | 14 | 146 | 0 | 0 | 0 | 0 | 9 |
| 2033 | 210 | 14.66 | 8 | 187 | 0 | 0 | 0 | 0 | 15 |
| 2034 | 239 | 0.71 | 7 | 214 | 0 | 0 | 0 | 0 | 18 |
| 2035 | 271 | 10.15 | 11 | 240 | 0 | 0 | 0 | 0 | 20 |
| 2036 | 293 | 42.4 | 8 | 261 | 0 | 0 | 0 | 0 | 24 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.84 | 2.03 | 0.65 | 0.04 | -0.12 | -0.02 | -0.33 | 9.88 | 2.46 | -2.98 | -9.77 | 0 | 128 (1.43) |
| 2029 | 1.46 | 1.61 | 0.57 | 0.04 | -0.12 | -0.02 | -0.24 | 9.98 | 2.29 | -2.51 | -10.16 | 0 | 209 (1.58) |
| 2030 | 0.61 | 1.27 | 0.46 | 0.04 | -0.11 | -0.01 | -0.18 | 10.44 | 2.75 | -3.04 | -11.09 | 0.08 | 242 (1.75) |
| 2031 | 0.48 | 1.06 | 0.4 | 0.05 | -0.12 | -0.02 | -0.12 | 10.45 | 3.39 | -3.15 | -11.36 | -0.08 | 301 (1.91) |
| 2032 | 0.11 | 0.91 | 0.34 | 0.06 | -0.12 | -0.02 | -0.13 | 10.85 | 3.67 | -3.43 | -12.01 | 0 | 358 (2.05) |
| 2033 | -0.12 | 0.85 | 0.31 | 0.06 | -0.15 | -0.03 | -0.09 | 11.01 | 3.76 | -3.51 | -12.33 | 0 | 387 (2.09) |
| 2034 | -0.27 | 0.84 | 0.3 | 0.06 | -0.17 | -0.05 | -0.08 | 11.01 | 3.93 | -4.38 | -11.72 | 0 | 400 (2.15) |
| 2035 | -0.38 | 0.85 | 0.3 | 0.06 | -0.21 | -0.06 | -0.1 | 11.12 | 4.12 | -3.47 | -12.97 | 0 | 409 (2.18) |
| 2036 | -0.27 | 0.87 | 0.3 | 0.05 | -0.22 | -0.08 | -0.06 | 11.92 | 4.07 | -4.3 | -12.82 | 0 | 398 (2.16) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 26.02 |
| DL | 26.43 |
| Edge | 25.97 |
| FB | 27.08 |
| K | 28.37 |
| LB | 25.99 |
| LS | 29.68 |
| OL | 26.47 |
| P | 28.68 |
| QB | 28.75 |
| RB | 25.07 |
| S | 26.2 |
| ST | 28.81 |
| TE | 25.83 |
| WR | 25.95 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 11 | 4.88 | 3.31 |
| DL | 18 | 6.54 | 3.94 |
| Edge | 9 | 8.18 | 4.89 |
| FB | 14 | 0.63 | 0.55 |
| K | 12 | 0.55 | 0.39 |
| LB | 19 | 3.33 | 1.62 |
| LS | 6 | 0.42 | 0.41 |
| OL | 21 | 6.32 | 3.71 |
| P | 8 | 0.49 | 0.41 |
| QB | 9 | 13.44 | 9.91 |
| RB | 5 | 1.15 | 0.92 |
| S | 17 | 3.75 | 1.39 |
| TE | 6 | 3.02 | 2.59 |
| WR | 9 | 8.7 | 6.5 |
