# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.16 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 26.89 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.55 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.36 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.05 | 1-2.5 | ok |
| ages | Oldest active | 40.00 | 40-43 | ok |
| ages | Players aged 40+ | 0.80 | 1-4 | **watch** |
| ages | RB mean age | 25.32 | 25-25.8 | ok |
| ages | LS mean age | 27.78 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.03 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.92 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=278) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=263) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=185) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=235) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=425) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=121) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=187) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=233) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=204) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=298) | 26.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.60 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 90.63 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.84 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 52.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 7.80 | 2-6 | **watch** |
| churn | All trades a year | 96.40 | 85-110 | ok |
| churn | Free-agent signings a year | 693.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 7.20 | 2-6 | **watch** |
| owner | GMs fired a year | 3.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.33 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.91 | 88-100 | ok |
| health | Mean overall of rostered players | 70.35 | 60-72 | ok |
| health | Rostered players rated 90+ | 43.40 | 20-80 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.19 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.07 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.8 | 27.03 | 15.92 | 4.13 | 0 | 38 | 14.59 | 69.26 | 27 | 0 | 91.18 | 6.71 | 0 | 11 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.83 | 26.89 | 16.8 | 4.36 | 0 | 38 | 9.72 | 69.76 | 30 | 0 | 93.88 | 9.46 | 0 | 678 | 64 | 2 | 386 (32, 10) |
| 2029 | 25.89 | 26.72 | 17.22 | 5.25 | 0 | 38 | 9.72 | 70.22 | 28 | 0 | 92.24 | 9.38 | 0 | 694 | 81 | 2 | 301 (28, 7) |
| 2030 | 25.98 | 26.73 | 15.86 | 4.83 | 0 | 39 | 9.69 | 70.61 | 30 | 0 | 91.95 | 7.72 | 0 | 690 | 65 | 3 | 308 (27, 4) |
| 2031 | 26.06 | 26.73 | 15.15 | 4.95 | 0 | 39 | 9.69 | 70.92 | 26 | 0 | 93.12 | 8.47 | 0 | 687 | 68 | 4 | 321 (26, 3) |
| 2032 | 26.12 | 26.84 | 13.62 | 5.54 | 1 | 40 | 9.69 | 70.96 | 28 | 0 | 93.66 | 9.68 | 0 | 753 | 63 | 6 | 348 (27, 3) |
| 2033 | 26.08 | 26.93 | 11.79 | 4.78 | 0 | 39 | 10.28 | 70.72 | 30 | 0 | 93.51 | 8.82 | 0 | 732 | 65 | 4 | 362 (27, 3) |
| 2034 | 26.23 | 26.93 | 12.68 | 4.83 | 1 | 40 | 9.91 | 70.83 | 30 | 0 | 94.75 | 8.06 | 0 | 718 | 66 | 7 | 340 (28, 3) |
| 2035 | 26.22 | 26.85 | 13.89 | 4.23 | 1 | 40 | 9.91 | 70.68 | 28 | 2 | 93.26 | 8.61 | 0 | 650 | 63 | 7 | 348 (28, 4) |
| 2036 | 26.15 | 26.85 | 14.15 | 3.24 | 3 | 40 | 10.34 | 70.42 | 29 | 0 | 92.45 | 9.3 | 0 | 708 | 58 | 7 | 340 (28, 4) |
| 2037 | 26.15 | 26.73 | 15.09 | 2.95 | 1 | 41 | 10.47 | 70.43 | 30 | 0 | 93.04 | 10.14 | 0 | 713 | 63 | 6 | 327 (28, 3) |
| 2038 | 26.07 | 26.75 | 13.86 | 3.07 | 3 | 40 | 10.84 | 70.24 | 27 | 0 | 90.96 | 10.3 | 0 | 724 | 55 | 5 | 331 (28, 3) |
| 2039 | 26.1 | 26.73 | 13.21 | 3.54 | 4 | 41 | 10.06 | 70.3 | 27 | 0 | 89.98 | 11.58 | 0 | 705 | 56 | 4 | 324 (28, 4) |
| 2040 | 26.08 | 26.85 | 13.74 | 3.13 | 3 | 42 | 10.59 | 70.31 | 32 | 0 | 87.99 | 9.04 | 0 | 649 | 60 | 8 | 320 (27, 3) |
| 2041 | 26.1 | 26.67 | 14.03 | 3.54 | 2 | 42 | 10.41 | 70.28 | 37 | 0 | 88.15 | 8.88 | 0 | 706 | 54 | 9 | 339 (27, 3) |
| 2042 | 26.1 | 26.82 | 13.44 | 3.24 | 0 | 39 | 9.94 | 70.15 | 43 | 0 | 89.37 | 8.88 | 0 | 661 | 42 | 6 | 326 (28, 4) |
| 2043 | 26.14 | 26.94 | 13.38 | 2.95 | 1 | 40 | 10.34 | 70.31 | 48 | 0 | 90.05 | 9.37 | 0 | 668 | 70 | 6 | 285 (28, 3) |
| 2044 | 26.12 | 26.9 | 13.91 | 3.25 | 1 | 40 | 10.38 | 70.44 | 47 | 1 | 89.12 | 8.44 | 0 | 699 | 57 | 10 | 318 (28, 3) |
| 2045 | 26.21 | 26.91 | 15.81 | 3.48 | 1 | 41 | 9.56 | 70.43 | 43 | 1 | 92.64 | 8.5 | 0 | 778 | 65 | 6 | 325 (28, 3) |
| 2046 | 26.25 | 26.9 | 16.2 | 3.9 | 1 | 40 | 9.91 | 70.42 | 36 | 1 | 91.99 | 9.01 | 0 | 662 | 68 | 8 | 308 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 44 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 61 | 11 | 3 | 36 | 0 | 2 | 11 |
| 2029 | 76 | 10 | 5 | 36 | 0 | 2 | 10 |
| 2030 | 62 | 10 | 3 | 36 | 0 | 3 | 29 |
| 2031 | 61 | 8 | 7 | 36 | 0 | 4 | 17 |
| 2032 | 56 | 14 | 7 | 36 | 0 | 6 | 21 |
| 2033 | 59 | 9 | 6 | 36 | 0 | 4 | 26 |
| 2034 | 61 | 9 | 5 | 36 | 0 | 7 | 13 |
| 2035 | 58 | 8 | 5 | 36 | 0 | 7 | 13 |
| 2036 | 50 | 11 | 8 | 36 | 0 | 7 | 23 |
| 2037 | 58 | 16 | 5 | 36 | 0 | 6 | 17 |
| 2038 | 48 | 10 | 7 | 36 | 0 | 5 | 16 |
| 2039 | 50 | 7 | 6 | 36 | 0 | 4 | 16 |
| 2040 | 57 | 16 | 3 | 36 | 0 | 8 | 22 |
| 2041 | 51 | 8 | 3 | 36 | 0 | 9 | 23 |
| 2042 | 36 | 8 | 6 | 36 | 0 | 6 | 22 |
| 2043 | 59 | 3 | 11 | 36 | 0 | 6 | 13 |
| 2044 | 49 | 8 | 8 | 36 | 2 | 8 | 8 |
| 2045 | 54 | 10 | 11 | 36 | 1 | 5 | 18 |
| 2046 | 65 | 7 | 3 | 36 | 2 | 6 | 19 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 103 | 5.78 | 4.73 | 1.06 | 2.89 | 6.05 | 82.8 / 28.4 |
| DL | 155 | 9.55 | 8.62 | 2.2 | 6.23 | 10.82 | 91 / 29.8 |
| Edge | 74 | 10.25 | 8.23 | 1.52 | 5.32 | 11.17 | 87.4 / 27.6 |
| FB | 60 | 0.83 | 0.69 | 0.4 | 0.56 | 0.78 | 82.8 / 27 |
| K | 117 | 1.38 | 1.21 | 0.41 | 0.75 | 1.37 | 83.2 / 32 |
| LB | 125 | 3.65 | 2.97 | 0.78 | 1.95 | 3.9 | 83.4 / 28.8 |
| LS | 36 | 0.44 | 0.42 | 0.39 | 0.42 | 0.33 | 68.8 / 30.2 |
| OL | 178 | 8.48 | 7.76 | 1.95 | 5.28 | 9.1 | 92.4 / 30.2 |
| P | 77 | 0.89 | 0.81 | 0.45 | 0.7 | 0.77 | 80.4 / 32.6 |
| QB | 71 | 14.97 | 13.08 | 4.19 | 11.1 | 17.24 | 89.8 / 28.8 |
| RB | 58 | 1.65 | 1.34 | 0.46 | 1.13 | 2.1 | 74.2 / 27.8 |
| S | 87 | 3.99 | 3.59 | 1.2 | 3.04 | 4.36 | 81.8 / 30.4 |
| TE | 60 | 5 | 4.16 | 1.32 | 3.45 | 5.47 | 90.8 / 29.6 |
| WR | 84 | 11.35 | 9.8 | 2.24 | 7.16 | 11.51 | 90.2 / 29.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 24 | 14 | 20 |
| 2029 | 17 | 19 | 30 |
| 2030 | 24 | 15 | 22 |
| 2031 | 30 | 11 | 34 |
| 2032 | 26 | 12 | 22 |
| 2033 | 30 | 10 | 25 |
| 2034 | 26 | 11 | 26 |
| 2035 | 29 | 11 | 15 |
| 2036 | 26 | 7 | 22 |
| 2037 | 21 | 9 | 31 |
| 2038 | 18 | 9 | 22 |
| 2039 | 18 | 7 | 27 |
| 2040 | 17 | 8 | 29 |
| 2041 | 15 | 11 | 33 |
| 2042 | 17 | 11 | 32 |
| 2043 | 24 | 12 | 27 |
| 2044 | 26 | 7 | 21 |
| 2045 | 22 | 10 | 33 |
| 2046 | 22 | 10 | 27 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 181 | 10.96 | 45 | 117 | 9 | 0 | 4 | 1 | 5 |
| 2029 | 194 | 2.4 | 32 | 110 | 4 | 5 | 4 | 6 | 33 |
| 2030 | 199 | 0 | 11 | 114 | 4 | 2 | 11 | 9 | 48 |
| 2031 | 192 | 0.17 | 11 | 114 | 4 | 3 | 10 | 10 | 40 |
| 2032 | 163 | 18.04 | 10 | 90 | 2 | 5 | 7 | 9 | 40 |
| 2033 | 165 | 5.19 | 4 | 101 | 1 | 5 | 8 | 9 | 37 |
| 2034 | 145 | 13.83 | 7 | 88 | 1 | 5 | 6 | 3 | 35 |
| 2035 | 165 | 7.93 | 7 | 100 | 2 | 2 | 3 | 8 | 43 |
| 2036 | 159 | 7.7 | 7 | 91 | 5 | 2 | 5 | 6 | 43 |
| 2037 | 163 | 0 | 17 | 89 | 2 | 1 | 6 | 4 | 44 |
| 2038 | 179 | 0 | 17 | 96 | 0 | 0 | 7 | 12 | 47 |
| 2039 | 176 | 9.25 | 17 | 111 | 4 | 0 | 2 | 1 | 41 |
| 2040 | 151 | 2.84 | 17 | 101 | 9 | 1 | 1 | 2 | 20 |
| 2041 | 161 | 6.5 | 11 | 106 | 7 | 1 | 2 | 3 | 31 |
| 2042 | 140 | 0 | 17 | 91 | 0 | 0 | 2 | 3 | 27 |
| 2043 | 157 | 0 | 14 | 96 | 4 | 0 | 4 | 5 | 34 |
| 2044 | 163 | 0 | 4 | 97 | 3 | 2 | 5 | 7 | 45 |
| 2045 | 180 | 0.26 | 13 | 108 | 1 | 5 | 5 | 7 | 41 |
| 2046 | 174 | 7.16 | 10 | 103 | 3 | 4 | 6 | 8 | 40 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.5 | 1.43 | 0.5 | 0.05 | -0.21 | -0.05 | -0.15 | 10.78 | 2.55 | -4.85 | -9.55 | 0 | 132 (1.73) |
| 2029 | 0.46 | 1.26 | 0.46 | 0.05 | -0.19 | -0.04 | -0.17 | 11.14 | 2.18 | -4.02 | -10.2 | 0 | 219 (1.67) |
| 2030 | 0.39 | 1.1 | 0.43 | 0.05 | -0.17 | -0.04 | -0.13 | 11.11 | 2.21 | -3.06 | -11.11 | 0 | 267 (1.9) |
| 2031 | 0.31 | 1 | 0.38 | 0.05 | -0.19 | -0.04 | -0.1 | 11.2 | 2.79 | -3.5 | -11.27 | 0 | 321 (1.94) |
| 2032 | 0.04 | 0.95 | 0.35 | 0.05 | -0.17 | -0.05 | -0.08 | 11.13 | 2.69 | -4.34 | -10.48 | 0 | 357 (1.97) |
| 2033 | -0.24 | 0.9 | 0.33 | 0.05 | -0.16 | -0.04 | -0.06 | 11.75 | 2.75 | -3.91 | -11.85 | 0 | 362 (2.01) |
| 2034 | 0.11 | 0.88 | 0.32 | 0.06 | -0.19 | -0.05 | -0.08 | 11.36 | 2.53 | -3.25 | -11.47 | 0 | 405 (2.03) |
| 2035 | -0.15 | 0.89 | 0.32 | 0.05 | -0.2 | -0.07 | -0.11 | 11.47 | 2.74 | -3.68 | -12.33 | 0.76 | 395 (2.15) |
| 2036 | -0.26 | 0.93 | 0.32 | 0.06 | -0.19 | -0.06 | -0.07 | 11.92 | 3.02 | -4 | -11.43 | -0.75 | 415 (2.11) |
| 2037 | 0 | 0.9 | 0.31 | 0.05 | -0.17 | -0.05 | -0.08 | 12.08 | 2.52 | -3.43 | -12.13 | 0 | 415 (2.1) |
| 2038 | -0.19 | 0.95 | 0.33 | 0.05 | -0.17 | -0.07 | -0.09 | 12.49 | 3.15 | -3.47 | -13.37 | 0 | 379 (2.01) |
| 2039 | 0.06 | 0.98 | 0.37 | 0.05 | -0.2 | -0.06 | -0.12 | 11.57 | 2.85 | -3.18 | -12.21 | 0 | 366 (1.96) |
| 2040 | 0.01 | 0.97 | 0.35 | 0.05 | -0.17 | -0.05 | -0.11 | 12.14 | 3.02 | -3.69 | -12.5 | 0 | 389 (1.98) |
| 2041 | -0.02 | 1 | 0.36 | 0.05 | -0.18 | -0.06 | -0.12 | 11.88 | 2.78 | -4 | -11.74 | 0 | 371 (1.98) |
| 2042 | -0.13 | 0.99 | 0.35 | 0.06 | -0.18 | -0.05 | -0.09 | 11.25 | 3.39 | -3.65 | -12.2 | 0 | 396 (1.93) |
| 2043 | 0.15 | 0.93 | 0.33 | 0.06 | -0.17 | -0.04 | -0.07 | 11.74 | 2.93 | -3.49 | -12.05 | 0 | 402 (2) |
| 2044 | 0.13 | 0.93 | 0.32 | 0.06 | -0.17 | -0.05 | -0.05 | 11.99 | 2.37 | -3.48 | -12.05 | 0.25 | 412 (2.02) |
| 2045 | -0.01 | 0.92 | 0.32 | 0.06 | -0.17 | -0.05 | -0.05 | 10.89 | 2.94 | -3.09 | -11.58 | -0.21 | 436 (2.04) |
| 2046 | -0.01 | 0.89 | 0.31 | 0.05 | -0.16 | -0.05 | -0.09 | 11.49 | 2.9 | -3.73 | -11.79 | 0.17 | 458 (2.05) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.7 |
| DL | 25.78 |
| Edge | 25.25 |
| FB | 25.53 |
| K | 29.02 |
| LB | 25.63 |
| LS | 28.53 |
| OL | 26.69 |
| P | 29.35 |
| QB | 27.38 |
| RB | 25.43 |
| S | 25.7 |
| ST | 29.08 |
| TE | 26.24 |
| WR | 26.23 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 25 | 4.77 | 1.28 |
| DL | 24 | 7.62 | 1.97 |
| Edge | 9 | 3.52 | 1.46 |
| FB | 11 | 0.6 | 0.39 |
| K | 21 | 1.01 | 0.5 |
| LB | 23 | 3.01 | 0.98 |
| LS | 9 | 0.43 | 0.41 |
| OL | 34 | 7.21 | 2.5 |
| P | 18 | 0.78 | 0.51 |
| QB | 13 | 8.67 | 5.05 |
| RB | 11 | 0.89 | 0.47 |
| S | 16 | 2.8 | 1.25 |
| TE | 12 | 2.62 | 1.61 |
| WR | 12 | 10.05 | 3.8 |
