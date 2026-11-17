# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.50 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.33 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.95 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.18 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.28 | 1-2.5 | ok |
| ages | Oldest active | 40.20 | 40-43 | ok |
| ages | Players aged 40+ | 2.00 | 1-4 | ok |
| ages | RB mean age | 25.30 | 25-25.8 | ok |
| ages | LS mean age | 30.67 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.43 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.08 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=192) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=159) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=139) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=146) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=323) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=82) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=116) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=136) | 26.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=124) | 25.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=204) | 26.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.20 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 69.58 | 88-99 | **watch** |
| cap | Mean dead money (% of cap) | 7.80 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 64.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 1.40 | 2-6 | **watch** |
| churn | All trades a year | 101.40 | 85-110 | ok |
| churn | Free-agent signings a year | 632.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 7.00 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.17 | 60-72 | ok |
| health | Rostered players rated 90+ | 38.60 | 20-80 | ok |
| trend | Mean age change a season | 0.07 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.44 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.14 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.15 | 26.07 | 10.38 | 2.54 | 0 | 39 | 15.16 | 67.42 | 3 | 0 | 84.79 | 6.3 | 0 | 0 | 51 | 2 | 0 (0, 0) |
| 2028 | 25.45 | 26.4 | 11.38 | 2.95 | 0 | 38 | 8.59 | 68.82 | 11 | 0 | 77.53 | 7.67 | 0 | 636 | 75 | 1 | 103 (27, 1) |
| 2029 | 25.74 | 26.49 | 11.79 | 3.48 | 0 | 39 | 8.53 | 69.98 | 21 | 0 | 69.92 | 5.11 | 0 | 577 | 61 | 0 | 191 (25, 1) |
| 2030 | 26.03 | 26.65 | 13.33 | 3.89 | 1 | 40 | 8.28 | 70.85 | 25 | 0 | 67.86 | 5.16 | 0 | 633 | 75 | 0 | 224 (26, 2) |
| 2031 | 26.12 | 26.78 | 13.56 | 3.71 | 2 | 40 | 9.06 | 71.13 | 28 | 0 | 69.51 | 6.55 | 0 | 597 | 63 | 4 | 262 (26, 2) |
| 2032 | 26.32 | 27.1 | 14.09 | 4.42 | 3 | 41 | 9.13 | 71.34 | 32 | 0 | 69.8 | 7.71 | 0 | 668 | 67 | 2 | 290 (27, 3) |
| 2033 | 26.42 | 27.23 | 14.62 | 4.54 | 2 | 41 | 9.44 | 71.38 | 38 | 0 | 71.27 | 8 | 0 | 596 | 65 | 4 | 294 (27, 3) |
| 2034 | 26.57 | 27.44 | 17.39 | 5.37 | 3 | 40 | 9.34 | 71.28 | 41 | 0 | 70.27 | 7.36 | 0 | 629 | 54 | 8 | 312 (28, 3) |
| 2035 | 26.59 | 27.5 | 18.71 | 5.37 | 0 | 39 | 9.44 | 71.06 | 43 | 1 | 69.84 | 8.18 | 0 | 606 | 72 | 9 | 313 (28, 4) |
| 2036 | 26.58 | 27.38 | 19.93 | 6.19 | 2 | 40 | 9.81 | 70.79 | 39 | 0 | 66.71 | 7.76 | 0 | 663 | 69 | 12 | 317 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 48 | 0 | 3 | 36 | 0 | 2 | 15 |
| 2028 | 75 | 17 | 0 | 36 | 0 | 1 | 14 |
| 2029 | 61 | 17 | 0 | 36 | 0 | 0 | 21 |
| 2030 | 74 | 17 | 1 | 36 | 0 | 0 | 45 |
| 2031 | 63 | 16 | 0 | 36 | 1 | 3 | 18 |
| 2032 | 67 | 10 | 0 | 36 | 0 | 2 | 18 |
| 2033 | 63 | 15 | 2 | 36 | 0 | 4 | 33 |
| 2034 | 53 | 7 | 1 | 36 | 0 | 8 | 21 |
| 2035 | 68 | 8 | 4 | 36 | 0 | 9 | 15 |
| 2036 | 69 | 5 | 0 | 36 | 0 | 12 | 19 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 140 | 6.28 | 5.14 | 1.4 | 3.16 | 6.48 | 86 / 28.8 |
| DL | 182 | 6.92 | 6.37 | 1.54 | 4.32 | 7.81 | 89.4 / 29.8 |
| Edge | 163 | 8.95 | 7.29 | 1.01 | 3.81 | 9.22 | 87.2 / 30.8 |
| FB | 66 | 0.85 | 0.7 | 0.36 | 0.55 | 0.83 | 84.8 / 29.8 |
| K | 64 | 0.98 | 0.83 | 0.3 | 0.63 | 1.46 | 88.2 / 33.4 |
| LB | 127 | 3.9 | 3.27 | 0.93 | 2.22 | 3.9 | 84.4 / 28.2 |
| LS | 45 | 0.37 | 0.36 | 0.3 | 0.35 | 0.31 | 70.8 / 29.2 |
| OL | 214 | 7.04 | 6.17 | 1.9 | 4.19 | 8.01 | 92.2 / 31.2 |
| P | 71 | 0.96 | 0.81 | 0.28 | 0.66 | 1.03 | 89.6 / 31 |
| QB | 116 | 12.38 | 11.38 | 3.73 | 8.08 | 17.17 | 93 / 32.8 |
| RB | 87 | 2.46 | 2.13 | 0.53 | 1.72 | 2.55 | 78.6 / 27.8 |
| S | 111 | 3.62 | 3.18 | 0.98 | 2.38 | 4.65 | 85.8 / 31.4 |
| TE | 54 | 4.02 | 3.57 | 1.1 | 3.32 | 4.37 | 87.4 / 29.4 |
| WR | 148 | 8.65 | 7.79 | 1.65 | 5.78 | 9.98 | 88.8 / 30 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 2 | 8 | 19 |
| 2029 | 5 | 9 | 15 |
| 2030 | 15 | 9 | 20 |
| 2031 | 11 | 11 | 44 |
| 2032 | 18 | 11 | 18 |
| 2033 | 25 | 18 | 24 |
| 2034 | 33 | 12 | 35 |
| 2035 | 33 | 11 | 15 |
| 2036 | 37 | 9 | 20 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 117 | 3.31 | 37 | 80 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 156 | 8.89 | 42 | 112 | 0 | 0 | 0 | 0 | 2 |
| 2030 | 159 | 8.74 | 27 | 127 | 0 | 0 | 0 | 0 | 5 |
| 2031 | 168 | 11.22 | 22 | 143 | 0 | 0 | 0 | 0 | 3 |
| 2032 | 174 | 8.2 | 27 | 141 | 0 | 0 | 0 | 0 | 6 |
| 2033 | 181 | 13.7 | 22 | 151 | 0 | 0 | 0 | 0 | 8 |
| 2034 | 201 | 4.74 | 27 | 162 | 0 | 0 | 0 | 0 | 12 |
| 2035 | 222 | 3.92 | 19 | 190 | 0 | 0 | 0 | 0 | 13 |
| 2036 | 246 | 5.62 | 20 | 208 | 0 | 0 | 0 | 0 | 18 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.4 | 1.83 | 0.49 | 0.03 | -0.14 | -0.02 | -0.44 | 9.63 | 1.29 | -2.97 | -8.29 | 0 | 50 (1.04) |
| 2029 | 1.16 | 1.69 | 0.47 | 0.03 | -0.15 | -0.03 | -0.46 | 9.92 | 1.58 | -2.77 | -9.11 | 0 | 63 (1.13) |
| 2030 | 0.86 | 1.48 | 0.45 | 0.02 | -0.16 | -0.03 | -0.4 | 9.67 | 1.49 | -2.51 | -9.16 | 0 | 77 (1.12) |
| 2031 | 0.29 | 1.33 | 0.4 | 0.02 | -0.15 | -0.02 | -0.37 | 10.5 | 2.13 | -3.38 | -10.17 | 0 | 79 (1.18) |
| 2032 | 0.21 | 1.16 | 0.35 | 0.03 | -0.15 | -0.03 | -0.33 | 10.5 | 3.25 | -3.45 | -11.13 | 0 | 86 (1.24) |
| 2033 | 0.03 | 1.04 | 0.33 | 0.03 | -0.17 | -0.03 | -0.28 | 10.87 | 2.39 | -3.4 | -10.76 | 0 | 91 (1.25) |
| 2034 | -0.1 | 1.03 | 0.32 | 0.03 | -0.2 | -0.04 | -0.28 | 10.69 | 2.83 | -3.21 | -11.26 | 0 | 90 (1.23) |
| 2035 | -0.22 | 1.02 | 0.32 | 0.03 | -0.22 | -0.06 | -0.28 | 10.79 | 3.13 | -3.96 | -11.1 | 0.08 | 85 (1.16) |
| 2036 | -0.26 | 1 | 0.32 | 0.03 | -0.26 | -0.1 | -0.26 | 11.35 | 2.93 | -4.29 | -10.9 | -0.08 | 74 (1.07) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 26.02 |
| DL | 26.56 |
| Edge | 26.21 |
| FB | 26.57 |
| K | 27.81 |
| LB | 26.44 |
| LS | 30.58 |
| OL | 26.59 |
| P | 28.71 |
| QB | 28.74 |
| RB | 25.4 |
| S | 26.15 |
| ST | 28.74 |
| TE | 26.12 |
| WR | 26.2 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 40 | 4.1 | 1.46 |
| DL | 32 | 5.35 | 1.26 |
| Edge | 25 | 4.71 | 0.87 |
| FB | 17 | 0.68 | 0.43 |
| K | 17 | 0.46 | 0.31 |
| LB | 38 | 3.22 | 0.94 |
| LS | 6 | 0.32 | 0.28 |
| OL | 44 | 4.73 | 2.32 |
| P | 12 | 0.84 | 0.43 |
| QB | 26 | 10.45 | 3.95 |
| RB | 11 | 2 | 0.85 |
| S | 24 | 2.38 | 0.82 |
| TE | 12 | 3.17 | 1.82 |
| WR | 33 | 7.5 | 2.26 |
