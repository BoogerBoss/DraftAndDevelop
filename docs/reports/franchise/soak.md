# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.45 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.20 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.49 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.87 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.20 | 1-2.5 | ok |
| ages | Oldest active | 40.00 | 40-43 | ok |
| ages | Players aged 40+ | 1.40 | 1-4 | ok |
| ages | RB mean age | 25.40 | 25-25.8 | ok |
| ages | LS mean age | 29.77 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.49 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.00 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=200) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=182) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=136) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=144) | 25.50 | 25-27 | ok |
| peaks | OL median overall peak age (n=338) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=87) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=132) | 24.00 | 25-26 | **watch** |
| peaks | S median overall peak age (n=148) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=126) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=208) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.80 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.69 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 58.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 6.40 | 2-6 | **watch** |
| churn | All trades a year | 101.00 | 85-110 | ok |
| churn | Free-agent signings a year | 691.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 8.80 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.74 | 60-72 | ok |
| health | Rostered players rated 90+ | 40.80 | 20-80 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.10 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.33 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.16 | 25.98 | 10.44 | 2.54 | 0 | 39 | 15.16 | 67.52 | 4 | 0 | 87.27 | 5.87 | 0 | 8 | 36 | 3 | 0 (0, 0) |
| 2028 | 25.42 | 26.3 | 11.32 | 2.59 | 0 | 38 | 8.81 | 69.32 | 13 | 0 | 88.88 | 6.95 | 0 | 646 | 91 | 2 | 102 (28, 1) |
| 2029 | 25.65 | 26.27 | 11.08 | 3.48 | 0 | 39 | 9.09 | 70.67 | 19 | 0 | 86.04 | 8.38 | 0 | 572 | 70 | 1 | 195 (26, 1) |
| 2030 | 25.95 | 26.55 | 13.33 | 4.01 | 1 | 40 | 8.53 | 71.53 | 25 | 0 | 87.02 | 6.76 | 0 | 588 | 53 | 1 | 237 (26, 2) |
| 2031 | 26.14 | 26.87 | 14.09 | 4.07 | 1 | 40 | 9.16 | 71.91 | 26 | 0 | 90.97 | 10.35 | 0 | 639 | 82 | 7 | 259 (26, 2) |
| 2032 | 26.36 | 27.02 | 14.53 | 4.71 | 1 | 41 | 9 | 72.33 | 37 | 1 | 94.07 | 9.03 | 0 | 650 | 60 | 8 | 308 (27, 3) |
| 2033 | 26.42 | 27.21 | 14.84 | 4.65 | 1 | 40 | 9.5 | 72.17 | 41 | 1 | 95.5 | 9.15 | 0 | 651 | 62 | 8 | 309 (27, 3) |
| 2034 | 26.49 | 27.19 | 16.27 | 4.95 | 2 | 40 | 9.53 | 71.72 | 41 | 0 | 93.58 | 9.94 | 0 | 736 | 69 | 12 | 322 (28, 3) |
| 2035 | 26.51 | 27.3 | 18.16 | 4.95 | 0 | 39 | 9.31 | 71.42 | 43 | 0 | 93.67 | 8.97 | 0 | 710 | 64 | 7 | 312 (28, 3) |
| 2036 | 26.47 | 27.29 | 18.63 | 5.07 | 3 | 40 | 10.13 | 71.05 | 42 | 0 | 92.2 | 11.35 | 0 | 708 | 70 | 9 | 307 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 35 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 91 | 16 | 0 | 36 | 0 | 2 | 15 |
| 2029 | 69 | 14 | 1 | 36 | 0 | 1 | 24 |
| 2030 | 51 | 6 | 2 | 36 | 0 | 1 | 38 |
| 2031 | 71 | 11 | 11 | 36 | 1 | 6 | 17 |
| 2032 | 52 | 15 | 8 | 36 | 0 | 8 | 15 |
| 2033 | 53 | 1 | 9 | 36 | 0 | 8 | 19 |
| 2034 | 64 | 0 | 5 | 36 | 0 | 12 | 17 |
| 2035 | 61 | 0 | 3 | 36 | 0 | 7 | 18 |
| 2036 | 63 | 3 | 7 | 36 | 0 | 9 | 14 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 47 | 7.13 | 5.69 | 2.73 | 5.03 | 6.86 | 85.4 / 27.2 |
| DL | 68 | 10.93 | 9.96 | 4.99 | 9.05 | 10.82 | 91 / 28.6 |
| Edge | 35 | 11.72 | 10.3 | 5.42 | 9.94 | 13.84 | 90.8 / 28.8 |
| FB | 45 | 0.67 | 0.61 | 0.45 | 0.58 | 0.65 | 79 / 29 |
| K | 62 | 1.15 | 0.91 | 0.35 | 0.64 | 1.09 | 79 / 33 |
| LB | 46 | 4.19 | 3.7 | 1.92 | 3.49 | 4.4 | 84.6 / 28 |
| LS | 40 | 0.48 | 0.47 | 0.38 | 0.47 | 0.36 | 74 / 30.8 |
| OL | 79 | 8.11 | 7.06 | 2.68 | 5.98 | 8.67 | 90.6 / 32 |
| P | 66 | 1.11 | 0.99 | 0.34 | 0.87 | 1.06 | 87.2 / 29.8 |
| QB | 22 | 17.05 | 13.76 | 8.35 | 14.71 | 17.24 | 90.4 / 32.8 |
| RB | 27 | 3.7 | 2.96 | 1.45 | 2.87 | 3.91 | 82.4 / 26.6 |
| S | 38 | 5.2 | 4.25 | 2.17 | 4.05 | 5.9 | 86.8 / 29.4 |
| TE | 17 | 3.79 | 2.91 | 1.75 | 3.91 | 3.97 | 84.8 / 29.4 |
| WR | 37 | 9.69 | 8.07 | 4.15 | 8.06 | 10.92 | 88.8 / 28.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 2 | 12 | 21 |
| 2029 | 5 | 15 | 25 |
| 2030 | 18 | 14 | 19 |
| 2031 | 14 | 13 | 36 |
| 2032 | 19 | 14 | 32 |
| 2033 | 23 | 15 | 26 |
| 2034 | 35 | 10 | 30 |
| 2035 | 22 | 16 | 26 |
| 2036 | 27 | 11 | 31 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 132 | 0.12 | 36 | 95 | 0 | 0 | 0 | 0 | 1 |
| 2029 | 146 | 15.76 | 40 | 105 | 0 | 0 | 0 | 0 | 1 |
| 2030 | 168 | 5.38 | 14 | 143 | 0 | 0 | 0 | 0 | 11 |
| 2031 | 187 | 31.9 | 13 | 163 | 0 | 0 | 0 | 0 | 11 |
| 2032 | 178 | 4.57 | 9 | 158 | 0 | 0 | 0 | 0 | 11 |
| 2033 | 201 | 1.22 | 7 | 181 | 0 | 0 | 0 | 0 | 13 |
| 2034 | 232 | 41.45 | 13 | 204 | 0 | 0 | 0 | 0 | 15 |
| 2035 | 269 | 3.91 | 8 | 238 | 0 | 0 | 0 | 0 | 23 |
| 2036 | 279 | 10.64 | 3 | 249 | 0 | 0 | 0 | 0 | 27 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.8 | 2 | 0.63 | 0.04 | -0.13 | -0.02 | -0.31 | 9.85 | 2.47 | -3.18 | -9.55 | 0 | 131 (1.5) |
| 2029 | 1.34 | 1.61 | 0.56 | 0.04 | -0.13 | -0.03 | -0.24 | 10.56 | 2.2 | -2.72 | -10.5 | 0 | 207 (1.6) |
| 2030 | 0.86 | 1.29 | 0.48 | 0.04 | -0.13 | -0.03 | -0.2 | 9.98 | 3.2 | -2.78 | -10.98 | 0 | 250 (1.76) |
| 2031 | 0.38 | 1.07 | 0.39 | 0.05 | -0.13 | -0.03 | -0.12 | 10.69 | 3.52 | -3.49 | -11.56 | 0 | 312 (1.91) |
| 2032 | 0.42 | 0.9 | 0.33 | 0.06 | -0.14 | -0.03 | -0.1 | 10.56 | 3.84 | -3.32 | -12.41 | 0.73 | 360 (2.02) |
| 2033 | -0.16 | 0.79 | 0.3 | 0.06 | -0.15 | -0.02 | -0.11 | 11.09 | 3.26 | -3.57 | -11.87 | 0.04 | 393 (2.04) |
| 2034 | -0.46 | 0.79 | 0.29 | 0.06 | -0.17 | -0.03 | -0.09 | 10.97 | 4.04 | -3.9 | -11.65 | -0.77 | 419 (2.06) |
| 2035 | -0.3 | 0.84 | 0.3 | 0.06 | -0.2 | -0.07 | -0.07 | 10.69 | 4.45 | -4.17 | -12.13 | 0 | 426 (2.04) |
| 2036 | -0.36 | 0.86 | 0.3 | 0.05 | -0.22 | -0.08 | -0.11 | 11.69 | 3.76 | -4.36 | -12.26 | 0 | 407 (2.16) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.86 |
| DL | 26.6 |
| Edge | 25.98 |
| FB | 26.38 |
| K | 28.1 |
| LB | 26.47 |
| LS | 28.96 |
| OL | 26.34 |
| P | 29 |
| QB | 28.63 |
| RB | 25.36 |
| S | 26.07 |
| ST | 28.6 |
| TE | 25.97 |
| WR | 25.95 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 15 | 6.25 | 3.6 |
| DL | 19 | 9.83 | 4.71 |
| Edge | 5 | 3.19 | 2.4 |
| FB | 10 | 0.56 | 0.49 |
| K | 10 | 0.59 | 0.37 |
| LB | 15 | 3.07 | 1.93 |
| LS | 10 | 0.46 | 0.41 |
| OL | 27 | 6.23 | 2.77 |
| P | 11 | 0.66 | 0.38 |
| QB | 8 | 15.09 | 11.07 |
| RB | 6 | 0.94 | 0.86 |
| S | 10 | 3.48 | 2.71 |
| TE | 2 | 1.35 | 1.35 |
| WR | 5 | 3.7 | 3.31 |
