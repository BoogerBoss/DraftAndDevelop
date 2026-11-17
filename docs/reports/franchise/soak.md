# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.42 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.16 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.12 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.76 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.24 | 1-2.5 | ok |
| ages | Oldest active | 39.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 1.00 | 1-4 | ok |
| ages | RB mean age | 25.17 | 25-25.8 | ok |
| ages | LS mean age | 30.27 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.54 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.08 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=185) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=169) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=139) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=157) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=331) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=81) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=131) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=146) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=117) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=206) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.01 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.53 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 56.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 7.00 | 2-6 | **watch** |
| churn | All trades a year | 99.00 | 85-110 | ok |
| churn | Free-agent signings a year | 741.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 9.20 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.63 | 60-72 | ok |
| health | Rostered players rated 90+ | 35.40 | 20-80 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.19 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.27 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.16 | 25.98 | 10.44 | 2.54 | 0 | 39 | 15.16 | 67.52 | 4 | 0 | 87.28 | 5.87 | 0 | 8 | 36 | 3 | 0 (0, 0) |
| 2028 | 25.43 | 26.26 | 11.26 | 2.65 | 0 | 39 | 8.75 | 69.38 | 13 | 0 | 88.71 | 7.37 | 0 | 650 | 74 | 1 | 102 (28, 1) |
| 2029 | 25.64 | 26.36 | 10.97 | 3.48 | 0 | 39 | 9.03 | 70.6 | 24 | 0 | 86.22 | 8 | 0 | 582 | 81 | 3 | 180 (25, 1) |
| 2030 | 25.97 | 26.56 | 13.09 | 3.89 | 0 | 39 | 8.47 | 71.58 | 27 | 0 | 88.73 | 7.31 | 0 | 605 | 66 | 3 | 259 (26, 2) |
| 2031 | 26.14 | 26.8 | 14.21 | 4.19 | 0 | 39 | 9.59 | 71.89 | 32 | 0 | 91.72 | 9.21 | 0 | 640 | 81 | 6 | 276 (26, 2) |
| 2032 | 26.33 | 26.97 | 14.03 | 4.48 | 1 | 40 | 8.97 | 72.05 | 32 | 0 | 93.17 | 7.82 | 0 | 733 | 44 | 4 | 300 (27, 3) |
| 2033 | 26.34 | 27.07 | 13.92 | 4.42 | 0 | 39 | 9.53 | 71.94 | 38 | 0 | 92.37 | 10.37 | 0 | 710 | 59 | 8 | 304 (27, 3) |
| 2034 | 26.52 | 27.14 | 16.69 | 4.95 | 2 | 40 | 9.06 | 71.83 | 35 | 0 | 93.93 | 8.4 | 0 | 757 | 56 | 11 | 274 (28, 3) |
| 2035 | 26.48 | 27.3 | 17.75 | 4.66 | 0 | 39 | 9.41 | 71.35 | 35 | 0 | 92.97 | 9.47 | 0 | 719 | 70 | 13 | 303 (28, 3) |
| 2036 | 26.44 | 27.32 | 18.22 | 5.31 | 2 | 40 | 10.72 | 70.98 | 37 | 0 | 92.59 | 11.57 | 0 | 788 | 86 | 10 | 325 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 35 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 74 | 16 | 0 | 36 | 0 | 1 | 15 |
| 2029 | 78 | 13 | 3 | 36 | 0 | 3 | 25 |
| 2030 | 64 | 2 | 2 | 36 | 0 | 3 | 33 |
| 2031 | 70 | 6 | 11 | 36 | 0 | 6 | 11 |
| 2032 | 38 | 0 | 6 | 36 | 0 | 4 | 14 |
| 2033 | 50 | 3 | 9 | 36 | 0 | 8 | 20 |
| 2034 | 51 | 5 | 5 | 36 | 0 | 11 | 15 |
| 2035 | 60 | 6 | 10 | 36 | 1 | 12 | 15 |
| 2036 | 81 | 8 | 5 | 36 | 0 | 10 | 23 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 50 | 8.59 | 7.17 | 3.22 | 6.14 | 8.14 | 88.2 / 28.6 |
| DL | 72 | 10.23 | 9.42 | 4.32 | 8.33 | 10.82 | 90.8 / 28.4 |
| Edge | 36 | 11.75 | 10.3 | 5.04 | 11.1 | 12.47 | 89 / 29 |
| FB | 44 | 0.76 | 0.66 | 0.45 | 0.59 | 0.68 | 80.4 / 28.4 |
| K | 52 | 1.32 | 1.07 | 0.37 | 0.92 | 1.37 | 83.2 / 33.8 |
| LB | 49 | 3.72 | 3.16 | 1.79 | 2.74 | 3.66 | 82.2 / 28 |
| LS | 32 | 0.49 | 0.48 | 0.41 | 0.47 | 0.36 | 74.4 / 31.6 |
| OL | 92 | 8.49 | 7.32 | 3.4 | 5.91 | 9.55 | 92.8 / 31.8 |
| P | 70 | 0.97 | 0.87 | 0.36 | 0.81 | 0.97 | 85 / 29.8 |
| QB | 27 | 15.75 | 13.37 | 8.34 | 13.12 | 16.35 | 89 / 32.6 |
| RB | 21 | 4.07 | 2.91 | 1.44 | 3.62 | 4.43 | 84.2 / 27 |
| S | 29 | 4.22 | 3.68 | 2.69 | 3.82 | 4.95 | 83.8 / 29.6 |
| TE | 15 | 3.5 | 2.76 | 1.95 | 3.21 | 3.97 | 84.6 / 27.2 |
| WR | 43 | 10.91 | 9.59 | 3.83 | 9.53 | 12.11 | 91 / 29.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 2 | 12 | 21 |
| 2029 | 5 | 12 | 26 |
| 2030 | 12 | 13 | 22 |
| 2031 | 17 | 17 | 44 |
| 2032 | 18 | 18 | 22 |
| 2033 | 30 | 13 | 25 |
| 2034 | 33 | 14 | 26 |
| 2035 | 26 | 17 | 21 |
| 2036 | 30 | 12 | 28 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 133 | 0.12 | 34 | 98 | 0 | 0 | 0 | 0 | 1 |
| 2029 | 158 | 7.79 | 32 | 121 | 0 | 0 | 0 | 0 | 5 |
| 2030 | 164 | 8.46 | 16 | 141 | 0 | 0 | 0 | 0 | 7 |
| 2031 | 177 | 10.58 | 14 | 156 | 0 | 0 | 0 | 0 | 7 |
| 2032 | 170 | 1.96 | 15 | 146 | 0 | 0 | 0 | 0 | 9 |
| 2033 | 221 | 28.53 | 8 | 200 | 0 | 0 | 0 | 0 | 13 |
| 2034 | 259 | 15.86 | 14 | 216 | 0 | 0 | 0 | 0 | 29 |
| 2035 | 275 | 2.27 | 9 | 245 | 0 | 0 | 0 | 0 | 21 |
| 2036 | 277 | 10.3 | 14 | 240 | 0 | 0 | 0 | 0 | 23 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.86 | 2 | 0.64 | 0.04 | -0.13 | -0.02 | -0.32 | 9.8 | 2.32 | -3.18 | -9.28 | 0 | 134 (1.54) |
| 2029 | 1.23 | 1.63 | 0.58 | 0.04 | -0.14 | -0.03 | -0.24 | 10.44 | 2.57 | -3.01 | -10.61 | 0 | 197 (1.64) |
| 2030 | 0.98 | 1.29 | 0.47 | 0.04 | -0.13 | -0.02 | -0.19 | 9.92 | 2.67 | -2.85 | -10.23 | 0 | 259 (1.81) |
| 2031 | 0.31 | 1 | 0.36 | 0.05 | -0.11 | -0.02 | -0.13 | 11.15 | 3.42 | -3.41 | -12.01 | 0 | 324 (1.88) |
| 2032 | 0.16 | 0.92 | 0.33 | 0.05 | -0.12 | -0.01 | -0.11 | 10.39 | 4.06 | -3.84 | -11.51 | 0 | 385 (1.98) |
| 2033 | -0.11 | 0.85 | 0.31 | 0.05 | -0.13 | -0.03 | -0.06 | 11 | 3.23 | -3.29 | -12.05 | 0 | 417 (2) |
| 2034 | -0.11 | 0.82 | 0.3 | 0.06 | -0.18 | -0.05 | -0.08 | 10.51 | 3.75 | -2.71 | -12.53 | 0 | 423 (1.96) |
| 2035 | -0.48 | 0.88 | 0.31 | 0.05 | -0.21 | -0.07 | -0.1 | 10.8 | 4.17 | -3.54 | -12.76 | 0 | 418 (2.06) |
| 2036 | -0.37 | 0.87 | 0.3 | 0.05 | -0.2 | -0.08 | -0.08 | 12.36 | 3.6 | -4.41 | -12.78 | 0 | 400 (2.1) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.82 |
| DL | 26.23 |
| Edge | 25.68 |
| FB | 26.58 |
| K | 27.73 |
| LB | 26.14 |
| LS | 29.28 |
| OL | 26.46 |
| P | 28.97 |
| QB | 28.81 |
| RB | 25.32 |
| S | 26.35 |
| ST | 28.51 |
| TE | 25.94 |
| WR | 25.93 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 19 | 7.54 | 2.72 |
| DL | 20 | 7.37 | 3.24 |
| Edge | 10 | 7.15 | 3.79 |
| FB | 12 | 0.61 | 0.53 |
| K | 8 | 0.6 | 0.44 |
| LB | 14 | 3.04 | 1.99 |
| LS | 9 | 0.46 | 0.44 |
| OL | 29 | 5.8 | 3.72 |
| P | 11 | 0.53 | 0.47 |
| QB | 11 | 13.7 | 9.19 |
| RB | 5 | 1.43 | 1.14 |
| S | 10 | 3.38 | 2.61 |
| TE | 3 | 1.71 | 1.94 |
| WR | 19 | 9.17 | 4.85 |
