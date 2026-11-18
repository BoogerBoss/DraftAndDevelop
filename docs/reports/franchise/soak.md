# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.26 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.96 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.41 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.27 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.63 | 1-2.5 | **watch** |
| ages | Oldest active | 40.80 | 40-43 | ok |
| ages | Players aged 40+ | 2.40 | 1-4 | ok |
| ages | RB mean age | 25.28 | 25-25.8 | ok |
| ages | LS mean age | 31.12 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 10.06 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.24 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=78) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=61) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=44) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=68) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=126) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=39) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=56) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=54) | 26.50 | 27-28 | **watch** |
| peaks | TE median overall peak age, careers of 4+ seasons (n=55) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=71) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.01 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.80 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 54.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 95.40 | 85-110 | ok |
| churn | Free-agent signings a year | 692.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.40 | 2-6 | ok |
| owner | GMs fired a year | 3.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.53 | 88-100 | ok |
| health | Mean overall of rostered players | 70.69 | 60-72 | ok |
| health | Rostered players rated 90+ | 32.40 | 20-80 | ok |
| trend | Mean age change a season | 0.00 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.52 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.21 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.8 | 27.03 | 15.92 | 4.13 | 0 | 38 | 14.59 | 69.26 | 27 | 0 | 91.18 | 6.71 | 0 | 11 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.8 | 26.88 | 16.39 | 4.25 | 0 | 38 | 9.69 | 69.74 | 30 | 0 | 92.13 | 9.99 | 0 | 752 | 82 | 2 | 386 (32, 10) |
| 2029 | 25.9 | 26.81 | 16.86 | 5.01 | 1 | 41 | 9.25 | 70.2 | 28 | 0 | 91.17 | 9.51 | 0 | 668 | 75 | 1 | 278 (29, 7) |
| 2030 | 26 | 26.8 | 16.16 | 5.42 | 1 | 42 | 9.94 | 70.54 | 29 | 0 | 91.32 | 10.19 | 0 | 658 | 74 | 3 | 307 (27, 4) |
| 2031 | 26.18 | 26.8 | 16.39 | 5.9 | 1 | 40 | 9.5 | 70.94 | 26 | 0 | 90.84 | 9.95 | 0 | 703 | 63 | 3 | 318 (27, 3) |
| 2032 | 26.23 | 26.9 | 14.92 | 6.07 | 1 | 40 | 9.53 | 70.99 | 28 | 0 | 90.3 | 9.25 | 0 | 714 | 73 | 6 | 356 (27, 3.5) |
| 2033 | 26.23 | 26.92 | 13.38 | 5.84 | 1 | 41 | 10.19 | 70.93 | 32 | 0 | 90.15 | 9.14 | 0 | 698 | 53 | 5 | 334 (27, 3) |
| 2034 | 26.35 | 27.07 | 14.21 | 5.42 | 3 | 42 | 9.81 | 70.84 | 33 | 0 | 88.89 | 9.3 | 0 | 697 | 67 | 7 | 350 (27.5, 3) |
| 2035 | 26.32 | 26.97 | 14.86 | 5.25 | 3 | 41 | 9.94 | 70.52 | 31 | 0 | 88.29 | 10.22 | 0 | 670 | 54 | 3 | 306 (28, 3) |
| 2036 | 26.19 | 26.93 | 14.68 | 3.77 | 4 | 40 | 10.81 | 70.17 | 38 | 0 | 87.44 | 11.11 | 0 | 684 | 50 | 6 | 344 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 44 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 81 | 11 | 1 | 36 | 0 | 2 | 7 |
| 2029 | 71 | 5 | 4 | 36 | 0 | 1 | 11 |
| 2030 | 71 | 9 | 3 | 36 | 0 | 3 | 21 |
| 2031 | 58 | 8 | 5 | 36 | 0 | 3 | 12 |
| 2032 | 70 | 11 | 3 | 36 | 0 | 6 | 15 |
| 2033 | 47 | 1 | 6 | 36 | 0 | 5 | 24 |
| 2034 | 62 | 10 | 5 | 36 | 0 | 7 | 15 |
| 2035 | 48 | 10 | 6 | 36 | 0 | 3 | 19 |
| 2036 | 45 | 5 | 5 | 36 | 0 | 6 | 25 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 87 | 7.48 | 6.12 | 2.01 | 4.11 | 7.7 | 86.6 / 28.6 |
| DL | 149 | 10.17 | 8.88 | 1.92 | 5.67 | 10.82 | 90.8 / 28.8 |
| Edge | 80 | 11.79 | 10.26 | 2.4 | 8.58 | 13.15 | 89.8 / 29.4 |
| FB | 53 | 0.65 | 0.62 | 0.42 | 0.58 | 0.65 | 78.8 / 28.6 |
| K | 58 | 1.17 | 0.95 | 0.36 | 0.83 | 1.23 | 81.2 / 33.4 |
| LB | 90 | 4.44 | 3.6 | 1.16 | 2.45 | 4.4 | 84.8 / 28.2 |
| LS | 50 | 0.5 | 0.47 | 0.36 | 0.44 | 0.41 | 79.4 / 32.8 |
| OL | 176 | 6.92 | 6.3 | 2 | 4.27 | 8.24 | 89.8 / 31.4 |
| P | 64 | 0.94 | 0.8 | 0.33 | 0.64 | 0.93 | 83.6 / 31 |
| QB | 46 | 12.77 | 10.59 | 5.73 | 9.07 | 13.8 | 86 / 30.6 |
| RB | 53 | 2.57 | 2.14 | 0.69 | 1.87 | 3.17 | 79 / 27 |
| S | 96 | 5.3 | 4.62 | 1.18 | 3.3 | 5.9 | 87.2 / 27.8 |
| TE | 28 | 2.55 | 2.22 | 1.31 | 2.2 | 2.69 | 79.2 / 29.8 |
| WR | 93 | 8.71 | 7.7 | 2.73 | 5.66 | 9.23 | 86.4 / 29.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 24 | 15 | 19 |
| 2029 | 17 | 18 | 31 |
| 2030 | 24 | 14 | 26 |
| 2031 | 24 | 10 | 19 |
| 2032 | 20 | 10 | 31 |
| 2033 | 29 | 11 | 25 |
| 2034 | 23 | 10 | 26 |
| 2035 | 30 | 8 | 23 |
| 2036 | 24 | 12 | 19 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 179 | 19.79 | 41 | 138 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 209 | 18.62 | 46 | 162 | 0 | 0 | 0 | 0 | 1 |
| 2030 | 231 | 11.93 | 14 | 210 | 0 | 0 | 0 | 0 | 7 |
| 2031 | 215 | 12.27 | 17 | 190 | 0 | 0 | 0 | 0 | 8 |
| 2032 | 184 | 8.48 | 15 | 163 | 0 | 0 | 0 | 0 | 6 |
| 2033 | 208 | 23.9 | 9 | 176 | 0 | 0 | 0 | 0 | 23 |
| 2034 | 214 | 12.1 | 12 | 174 | 0 | 0 | 0 | 0 | 28 |
| 2035 | 255 | 4.47 | 19 | 210 | 0 | 0 | 0 | 0 | 26 |
| 2036 | 241 | 14.4 | 9 | 207 | 0 | 0 | 0 | 0 | 25 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.47 | 1.42 | 0.49 | 0.05 | -0.18 | -0.04 | -0.16 | 10.74 | 2.64 | -4.86 | -9.63 | 0 | 132 (1.73) |
| 2029 | 0.46 | 1.24 | 0.46 | 0.05 | -0.17 | -0.04 | -0.15 | 10.64 | 2.59 | -3.77 | -10.38 | 0 | 222 (1.78) |
| 2030 | 0.34 | 1.05 | 0.42 | 0.04 | -0.16 | -0.05 | -0.1 | 11.38 | 2.58 | -3.71 | -11.12 | 0 | 247 (1.94) |
| 2031 | 0.4 | 1.02 | 0.38 | 0.05 | -0.18 | -0.05 | -0.08 | 10.98 | 2.73 | -3.16 | -11.28 | 0 | 303 (1.92) |
| 2032 | 0.04 | 0.94 | 0.36 | 0.05 | -0.16 | -0.05 | -0.1 | 10.96 | 3.36 | -4.22 | -11.09 | 0 | 342 (1.95) |
| 2033 | -0.05 | 0.89 | 0.34 | 0.05 | -0.17 | -0.04 | -0.06 | 11.67 | 3.18 | -4.06 | -11.85 | 0 | 382 (1.94) |
| 2034 | -0.09 | 0.88 | 0.32 | 0.05 | -0.18 | -0.05 | -0.09 | 11.23 | 3.88 | -3.64 | -12.5 | 0 | 394 (2.07) |
| 2035 | -0.32 | 0.88 | 0.31 | 0.06 | -0.2 | -0.05 | -0.08 | 11.31 | 2.99 | -3.56 | -12 | 0 | 402 (2.13) |
| 2036 | -0.35 | 0.89 | 0.3 | 0.06 | -0.2 | -0.05 | -0.07 | 12.42 | 3.62 | -4.19 | -13.14 | 0 | 388 (2.19) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.83 |
| DL | 26.14 |
| Edge | 25.76 |
| FB | 25.92 |
| K | 27.24 |
| LB | 25.89 |
| LS | 30.5 |
| OL | 25.92 |
| P | 29.23 |
| QB | 28.04 |
| RB | 25.2 |
| S | 26.21 |
| ST | 28.74 |
| TE | 25.89 |
| WR | 25.66 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 20 | 5.53 | 2.14 |
| DL | 30 | 7.39 | 3.07 |
| Edge | 8 | 5.96 | 4.22 |
| FB | 12 | 0.61 | 0.51 |
| K | 15 | 0.63 | 0.41 |
| LB | 21 | 3.02 | 1.19 |
| LS | 9 | 0.42 | 0.37 |
| OL | 30 | 5.28 | 2.16 |
| P | 11 | 0.54 | 0.39 |
| QB | 10 | 8.2 | 5.99 |
| RB | 10 | 0.88 | 0.58 |
| S | 16 | 2.25 | 1.01 |
| TE | 8 | 2.18 | 1.92 |
| WR | 21 | 7.06 | 2.03 |
