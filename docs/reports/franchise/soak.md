# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.28 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.97 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.36 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.25 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.68 | 1-2.5 | **watch** |
| ages | Oldest active | 40.60 | 40-43 | ok |
| ages | Players aged 40+ | 3.20 | 1-4 | ok |
| ages | RB mean age | 25.23 | 25-25.8 | ok |
| ages | LS mean age | 29.75 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.88 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.25 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=73) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=44) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=116) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=35) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=64) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=62) | 26.50 | 27-28 | **watch** |
| peaks | TE median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=70) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.54 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.04 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 54.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 6.00 | 2-6 | ok |
| churn | All trades a year | 96.40 | 85-110 | ok |
| churn | Free-agent signings a year | 654.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.60 | 2-6 | ok |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.25 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.87 | 88-100 | ok |
| health | Mean overall of rostered players | 70.85 | 60-72 | ok |
| health | Rostered players rated 90+ | 32.40 | 20-80 | ok |
| trend | Mean age change a season | -0.00 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.51 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.16 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.8 | 27.03 | 15.92 | 4.13 | 0 | 38 | 14.59 | 69.26 | 27 | 0 | 91.18 | 6.71 | 0 | 11 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.8 | 26.88 | 16.39 | 4.25 | 0 | 38 | 9.69 | 69.73 | 30 | 0 | 92.13 | 10 | 0 | 752 | 82 | 2 | 386 (32, 10) |
| 2029 | 25.9 | 26.82 | 16.98 | 5.01 | 0 | 39 | 9.44 | 70.27 | 27 | 0 | 92.2 | 8.52 | 0 | 667 | 64 | 1 | 287 (29, 7) |
| 2030 | 26.04 | 26.8 | 16.51 | 5.19 | 2 | 40 | 9.78 | 70.67 | 29 | 0 | 91.94 | 8.56 | 0 | 670 | 71 | 2 | 309 (27, 4) |
| 2031 | 26.15 | 26.85 | 15.95 | 5.63 | 2 | 41 | 9.63 | 71.02 | 29 | 2 | 91.64 | 9.26 | 0 | 633 | 56 | 5 | 317 (27, 3) |
| 2032 | 26.28 | 26.92 | 15.21 | 6.25 | 3 | 41 | 9.56 | 71.06 | 27 | 0 | 91.68 | 8.7 | 0 | 720 | 68 | 8 | 334 (27, 3) |
| 2033 | 26.24 | 26.9 | 12.79 | 5.37 | 0 | 39 | 9.59 | 71.05 | 31 | 0 | 92.17 | 9.26 | 0 | 661 | 46 | 5 | 331 (27, 3) |
| 2034 | 26.36 | 27.05 | 14.45 | 5.72 | 3 | 40 | 9.72 | 70.98 | 31 | 0 | 91.17 | 7.24 | 0 | 662 | 56 | 5 | 321 (28, 3) |
| 2035 | 26.32 | 27 | 14.68 | 5.07 | 3 | 41 | 9.94 | 70.69 | 35 | 0 | 91.54 | 9.28 | 0 | 621 | 65 | 3 | 335 (28, 4) |
| 2036 | 26.22 | 26.99 | 14.65 | 3.86 | 7 | 42 | 10.59 | 70.46 | 38 | 2 | 91.16 | 10.73 | 0 | 609 | 67 | 7 | 341 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 44 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 81 | 11 | 1 | 36 | 0 | 2 | 7 |
| 2029 | 60 | 7 | 4 | 36 | 0 | 1 | 10 |
| 2030 | 68 | 12 | 3 | 36 | 0 | 2 | 21 |
| 2031 | 51 | 3 | 5 | 36 | 1 | 4 | 12 |
| 2032 | 61 | 6 | 7 | 36 | 0 | 8 | 20 |
| 2033 | 41 | 3 | 5 | 36 | 0 | 5 | 15 |
| 2034 | 51 | 2 | 5 | 36 | 0 | 5 | 18 |
| 2035 | 58 | 11 | 7 | 36 | 0 | 3 | 13 |
| 2036 | 61 | 10 | 6 | 36 | 0 | 7 | 20 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 65 | 6.68 | 5.46 | 1.92 | 4.14 | 6.86 | 85.4 / 28.2 |
| DL | 108 | 11.16 | 9.51 | 2.78 | 6.14 | 11.93 | 92.8 / 28.8 |
| Edge | 62 | 11.55 | 9.97 | 2.85 | 8.11 | 12.47 | 89 / 29.2 |
| FB | 60 | 0.74 | 0.67 | 0.43 | 0.61 | 0.68 | 80.2 / 27.8 |
| K | 72 | 1.4 | 1.1 | 0.35 | 0.79 | 1.44 | 83.8 / 33.4 |
| LB | 64 | 4.13 | 3.48 | 1.43 | 2.73 | 4.4 | 85.2 / 28.2 |
| LS | 40 | 0.48 | 0.46 | 0.39 | 0.45 | 0.42 | 79.8 / 31.8 |
| OL | 132 | 7.96 | 6.99 | 2.6 | 5.05 | 9.55 | 92.8 / 31.6 |
| P | 66 | 1.05 | 0.86 | 0.33 | 0.67 | 1.01 | 86 / 31.6 |
| QB | 40 | 13.79 | 11.54 | 5.37 | 11.41 | 14.63 | 86.8 / 30.4 |
| RB | 45 | 3.71 | 3.04 | 0.96 | 2.77 | 3.91 | 82 / 26.4 |
| S | 65 | 5.44 | 4.33 | 1.41 | 3.05 | 5.58 | 86.4 / 29 |
| TE | 26 | 3.42 | 2.9 | 1.93 | 2.93 | 3.52 | 82.6 / 27.8 |
| WR | 87 | 10.82 | 9.06 | 3.14 | 6.41 | 10.92 | 89 / 28.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 24 | 15 | 19 |
| 2029 | 18 | 17 | 33 |
| 2030 | 27 | 13 | 23 |
| 2031 | 22 | 13 | 25 |
| 2032 | 26 | 14 | 19 |
| 2033 | 30 | 14 | 22 |
| 2034 | 34 | 9 | 31 |
| 2035 | 29 | 7 | 23 |
| 2036 | 23 | 9 | 22 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 179 | 19.79 | 41 | 138 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 198 | 19.62 | 47 | 151 | 0 | 0 | 0 | 0 | 0 |
| 2030 | 203 | 23.45 | 19 | 178 | 0 | 0 | 0 | 0 | 6 |
| 2031 | 221 | 8.53 | 16 | 192 | 0 | 0 | 0 | 0 | 13 |
| 2032 | 198 | 19.95 | 14 | 172 | 0 | 0 | 0 | 0 | 12 |
| 2033 | 200 | 2.18 | 9 | 175 | 0 | 0 | 0 | 0 | 16 |
| 2034 | 208 | 22.46 | 8 | 175 | 0 | 0 | 0 | 0 | 25 |
| 2035 | 233 | 9.02 | 7 | 195 | 0 | 0 | 0 | 0 | 31 |
| 2036 | 215 | 0.34 | 4 | 174 | 0 | 0 | 0 | 0 | 37 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.47 | 1.42 | 0.49 | 0.05 | -0.18 | -0.04 | -0.16 | 10.74 | 2.64 | -4.86 | -9.64 | 0 | 132 (1.73) |
| 2029 | 0.54 | 1.24 | 0.46 | 0.04 | -0.17 | -0.04 | -0.15 | 10.84 | 2.32 | -4.06 | -9.95 | 0 | 215 (1.7) |
| 2030 | 0.4 | 1.06 | 0.41 | 0.05 | -0.17 | -0.03 | -0.09 | 11.23 | 2.38 | -3.17 | -11.27 | 0 | 255 (1.8) |
| 2031 | 0.36 | 0.98 | 0.37 | 0.05 | -0.17 | -0.05 | -0.09 | 11.18 | 3.48 | -3.63 | -12.14 | 0.38 | 309 (1.99) |
| 2032 | 0.03 | 0.91 | 0.35 | 0.06 | -0.16 | -0.05 | -0.1 | 11 | 3.42 | -3.79 | -11.21 | -0.38 | 328 (1.96) |
| 2033 | -0.01 | 0.86 | 0.32 | 0.06 | -0.16 | -0.03 | -0.06 | 10.97 | 3.09 | -3.8 | -11.26 | 0 | 383 (1.98) |
| 2034 | -0.06 | 0.86 | 0.32 | 0.06 | -0.19 | -0.06 | -0.07 | 11.13 | 2.94 | -3.06 | -11.99 | 0 | 394 (1.97) |
| 2035 | -0.29 | 0.87 | 0.32 | 0.06 | -0.2 | -0.06 | -0.09 | 11.4 | 3.07 | -4.11 | -11.56 | 0 | 408 (2.06) |
| 2036 | -0.23 | 0.9 | 0.31 | 0.06 | -0.2 | -0.07 | -0.09 | 12.24 | 3.14 | -3.59 | -13.36 | 0.42 | 397 (2.15) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.77 |
| DL | 26.05 |
| Edge | 25.81 |
| FB | 26.34 |
| K | 28.22 |
| LB | 26.15 |
| LS | 29.61 |
| OL | 26.05 |
| P | 29.43 |
| QB | 27.92 |
| RB | 25.25 |
| S | 25.92 |
| ST | 28.95 |
| TE | 25.69 |
| WR | 25.76 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 15 | 3.63 | 1.84 |
| DL | 22 | 7.67 | 2.53 |
| Edge | 10 | 5.81 | 3.19 |
| FB | 11 | 0.63 | 0.52 |
| K | 18 | 0.68 | 0.41 |
| LB | 18 | 1.88 | 1.16 |
| LS | 9 | 0.42 | 0.4 |
| OL | 22 | 5.83 | 2.98 |
| P | 12 | 0.57 | 0.41 |
| QB | 11 | 10.55 | 6.09 |
| RB | 8 | 2.52 | 1.62 |
| S | 10 | 2.78 | 1.63 |
| TE | 9 | 2.76 | 1.85 |
| WR | 16 | 7.08 | 3.59 |
