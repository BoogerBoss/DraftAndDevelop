# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.42 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.12 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.25 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.93 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.30 | 1-2.5 | ok |
| ages | Oldest active | 39.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 1.20 | 1-4 | ok |
| ages | RB mean age | 25.26 | 25-25.8 | ok |
| ages | LS mean age | 30.88 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.64 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.09 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=199) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=173) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=138) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=156) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=335) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=89) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=118) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=137) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=129) | 25.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=215) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.50 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.63 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 57.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 7.00 | 2-6 | **watch** |
| churn | All trades a year | 100.00 | 85-110 | ok |
| churn | Free-agent signings a year | 683.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 8.40 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.55 | 60-72 | ok |
| health | Rostered players rated 90+ | 35.00 | 20-80 | ok |
| trend | Mean age change a season | 0.01 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.07 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.31 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.16 | 25.98 | 10.44 | 2.54 | 0 | 39 | 15.16 | 67.52 | 4 | 0 | 87.27 | 5.87 | 0 | 8 | 36 | 3 | 0 (0, 0) |
| 2028 | 25.42 | 26.1 | 10.97 | 2.54 | 0 | 39 | 8.81 | 69.36 | 11 | 0 | 88.55 | 8.44 | 0 | 658 | 82 | 2 | 100 (27, 1) |
| 2029 | 25.72 | 26.44 | 12.09 | 3.72 | 0 | 39 | 8.94 | 70.89 | 23 | 1 | 87.91 | 7.97 | 0 | 595 | 81 | 2 | 177 (25, 1) |
| 2030 | 25.94 | 26.6 | 13.16 | 3.87 | 1 | 40 | 8.91 | 71.56 | 25 | 1 | 89.88 | 9.11 | 0 | 554 | 52 | 6 | 232 (26, 2) |
| 2031 | 26.22 | 26.74 | 14.98 | 4.48 | 1 | 41 | 9 | 72.01 | 32 | 0 | 92.69 | 10.87 | 0 | 634 | 73 | 8 | 273 (26, 2) |
| 2032 | 26.39 | 26.96 | 14.33 | 4.89 | 2 | 40 | 9.09 | 72.13 | 36 | 0 | 93.56 | 9.55 | 0 | 680 | 56 | 4 | 309 (27, 3) |
| 2033 | 26.4 | 26.94 | 14.36 | 5.16 | 1 | 40 | 9.41 | 71.83 | 34 | 1 | 92.72 | 8.66 | 0 | 641 | 49 | 10 | 290 (27, 3.5) |
| 2034 | 26.47 | 27.26 | 16.21 | 5.01 | 0 | 39 | 9.63 | 71.63 | 35 | 0 | 92.72 | 8.79 | 0 | 718 | 74 | 11 | 297 (28, 3) |
| 2035 | 26.49 | 27.33 | 18.19 | 4.92 | 1 | 40 | 9.56 | 71.28 | 33 | 1 | 92.67 | 10.55 | 0 | 653 | 71 | 7 | 310 (28, 3) |
| 2036 | 26.37 | 27.13 | 18.16 | 4.66 | 2 | 40 | 10.53 | 70.87 | 37 | 0 | 90.84 | 10.62 | 0 | 723 | 70 | 10 | 319 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 35 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 82 | 16 | 0 | 36 | 0 | 2 | 16 |
| 2029 | 77 | 15 | 4 | 36 | 0 | 2 | 23 |
| 2030 | 48 | 9 | 4 | 36 | 0 | 6 | 38 |
| 2031 | 69 | 14 | 4 | 36 | 1 | 7 | 16 |
| 2032 | 49 | 7 | 7 | 36 | 0 | 4 | 24 |
| 2033 | 43 | 9 | 6 | 36 | 0 | 10 | 16 |
| 2034 | 67 | 15 | 7 | 36 | 0 | 11 | 16 |
| 2035 | 60 | 8 | 11 | 36 | 0 | 7 | 20 |
| 2036 | 66 | 9 | 4 | 36 | 0 | 10 | 17 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 48 | 6.23 | 5.22 | 2.85 | 5.11 | 6.05 | 83.4 / 27.8 |
| DL | 77 | 9.91 | 9.43 | 4.06 | 8.98 | 10.82 | 90.8 / 29.4 |
| Edge | 35 | 10.92 | 9.35 | 4.76 | 9.28 | 12.47 | 89 / 29.4 |
| FB | 44 | 0.66 | 0.62 | 0.43 | 0.58 | 0.54 | 75.2 / 28.2 |
| K | 56 | 1.2 | 0.97 | 0.34 | 0.81 | 1.23 | 81.4 / 33.6 |
| LB | 62 | 4.69 | 3.52 | 1.6 | 2.27 | 4.67 | 85.6 / 27.8 |
| LS | 48 | 0.49 | 0.47 | 0.36 | 0.46 | 0.41 | 79 / 33 |
| OL | 96 | 7.13 | 6.5 | 2.91 | 5.26 | 8.67 | 90.6 / 31.8 |
| P | 58 | 1.02 | 0.9 | 0.36 | 0.83 | 1.06 | 87.2 / 31.4 |
| QB | 27 | 16.7 | 13.5 | 6.85 | 14.27 | 17.24 | 89.8 / 32.6 |
| RB | 28 | 3.47 | 2.58 | 1 | 3 | 3.66 | 80.6 / 26.6 |
| S | 35 | 5 | 4.17 | 2.02 | 4.03 | 5.58 | 85.8 / 30 |
| TE | 19 | 3.65 | 2.89 | 1.69 | 3.21 | 3.74 | 84 / 28.2 |
| WR | 48 | 10.02 | 8.08 | 4.48 | 6.37 | 11.51 | 89.6 / 29 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 3 | 10 | 22 |
| 2029 | 5 | 13 | 25 |
| 2030 | 12 | 10 | 32 |
| 2031 | 15 | 10 | 43 |
| 2032 | 17 | 12 | 23 |
| 2033 | 25 | 13 | 39 |
| 2034 | 27 | 7 | 30 |
| 2035 | 26 | 12 | 25 |
| 2036 | 24 | 13 | 26 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 134 | 0.12 | 39 | 95 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 164 | 9.46 | 40 | 121 | 0 | 0 | 0 | 0 | 3 |
| 2030 | 169 | 2.45 | 19 | 137 | 0 | 0 | 0 | 0 | 13 |
| 2031 | 188 | 5.02 | 14 | 164 | 0 | 0 | 0 | 0 | 10 |
| 2032 | 181 | 14.35 | 9 | 165 | 0 | 0 | 0 | 0 | 7 |
| 2033 | 215 | 3.43 | 9 | 183 | 0 | 0 | 0 | 0 | 23 |
| 2034 | 235 | 20.7 | 8 | 215 | 0 | 0 | 0 | 0 | 12 |
| 2035 | 250 | 6.66 | 7 | 227 | 0 | 0 | 0 | 0 | 16 |
| 2036 | 247 | 30.64 | 7 | 225 | 0 | 0 | 0 | 0 | 15 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.84 | 2.03 | 0.65 | 0.04 | -0.12 | -0.02 | -0.33 | 9.88 | 2.46 | -2.98 | -9.77 | 0 | 128 (1.43) |
| 2029 | 1.53 | 1.59 | 0.57 | 0.04 | -0.13 | -0.02 | -0.24 | 10.36 | 2.35 | -2.51 | -10.5 | 0.04 | 213 (1.59) |
| 2030 | 0.67 | 1.28 | 0.47 | 0.04 | -0.12 | -0.02 | -0.19 | 10.47 | 2.66 | -3.09 | -11.49 | 0.68 | 252 (1.71) |
| 2031 | 0.44 | 1.06 | 0.38 | 0.05 | -0.13 | -0.02 | -0.13 | 10.47 | 3.65 | -3.14 | -11.04 | -0.72 | 301 (1.91) |
| 2032 | 0.13 | 0.87 | 0.32 | 0.06 | -0.14 | -0.02 | -0.12 | 10.5 | 4.04 | -3.24 | -12.14 | 0 | 365 (1.9) |
| 2033 | -0.3 | 0.82 | 0.31 | 0.06 | -0.14 | -0.02 | -0.08 | 10.91 | 4.02 | -3.95 | -12.68 | 0.47 | 403 (1.95) |
| 2034 | -0.2 | 0.83 | 0.3 | 0.06 | -0.15 | -0.03 | -0.06 | 11.04 | 4.13 | -3.19 | -12.66 | -0.47 | 406 (1.92) |
| 2035 | -0.34 | 0.84 | 0.29 | 0.06 | -0.18 | -0.05 | -0.1 | 11.02 | 4.65 | -3.43 | -13.77 | 0.34 | 406 (2) |
| 2036 | -0.41 | 0.87 | 0.3 | 0.06 | -0.21 | -0.07 | -0.09 | 12.12 | 4.37 | -4.03 | -13.4 | -0.34 | 392 (1.97) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.75 |
| DL | 26.19 |
| Edge | 25.91 |
| FB | 26.89 |
| K | 27.48 |
| LB | 26.16 |
| LS | 29.3 |
| OL | 26.31 |
| P | 28.46 |
| QB | 28.59 |
| RB | 25.3 |
| S | 26.17 |
| ST | 28.3 |
| TE | 25.83 |
| WR | 25.97 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 16 | 4.43 | 2.18 |
| DL | 25 | 6.72 | 3.2 |
| Edge | 8 | 5.22 | 3.68 |
| FB | 10 | 0.64 | 0.56 |
| K | 10 | 0.59 | 0.4 |
| LB | 27 | 4.31 | 1.35 |
| LS | 6 | 0.43 | 0.44 |
| OL | 26 | 5.1 | 3.6 |
| P | 9 | 0.52 | 0.48 |
| QB | 8 | 13.57 | 8.91 |
| RB | 13 | 1.88 | 0.93 |
| S | 7 | 3.51 | 3.04 |
| TE | 6 | 2.16 | 2.13 |
| WR | 11 | 5.41 | 3.76 |
