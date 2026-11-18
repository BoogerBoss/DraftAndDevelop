# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.08 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 26.74 | 26.8-27.6 | **watch** |
| ages | Share aged 30+ (%) | 14.12 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.62 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.32 | 1-2.5 | ok |
| ages | Oldest active | 40.60 | 40-43 | ok |
| ages | Players aged 40+ | 1.00 | 1-4 | ok |
| ages | RB mean age | 25.20 | 25-25.8 | ok |
| ages | LS mean age | 28.15 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.48 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.78 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=298) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=262) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=167) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=245) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=454) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=127) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=180) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=229) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=207) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=308) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 78.36 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.60 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 48.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.80 | 2-6 | ok |
| churn | All trades a year | 88.00 | 85-110 | ok |
| churn | Free-agent signings a year | 653.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.80 | 2-6 | **watch** |
| owner | GMs fired a year | 2.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.34 | 88-100 | ok |
| health | Mean overall of rostered players | 69.94 | 60-72 | ok |
| health | Rostered players rated 90+ | 41.40 | 20-80 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.33 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.01 | -0.1-0.1 | ok |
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
| 2037 | 26.1 | 26.9 | 14.8 | 3.71 | 3 | 41 | 11.06 | 69.99 | 31 | 0 | 86.9 | 11.79 | 0 | 633 | 70 | 5 | 310 (28, 4) |
| 2038 | 26.06 | 26.59 | 13.97 | 3.83 | 6 | 42 | 10.34 | 69.89 | 29 | 0 | 83.16 | 12.02 | 0 | 742 | 63 | 3 | 333 (28, 3) |
| 2039 | 25.96 | 26.47 | 12.5 | 3.54 | 6 | 42 | 10.91 | 69.59 | 29 | 0 | 79.54 | 11.93 | 0 | 657 | 68 | 6 | 359 (28, 4) |
| 2040 | 25.96 | 26.65 | 12.03 | 3.18 | 6 | 43 | 10.97 | 69.69 | 26 | 0 | 74.96 | 11.22 | 0 | 639 | 62 | 8 | 286 (27, 3) |
| 2041 | 26.01 | 26.75 | 12.44 | 3.36 | 1 | 42 | 10.25 | 70.11 | 37 | 0 | 77.71 | 8.42 | 0 | 643 | 59 | 7 | 337 (28, 3) |
| 2042 | 26.07 | 26.66 | 12.79 | 3.42 | 1 | 43 | 10.47 | 70.01 | 40 | 0 | 77.66 | 10.42 | 0 | 616 | 43 | 8 | 325 (28, 3) |
| 2043 | 26.01 | 26.69 | 12.62 | 2.95 | 0 | 39 | 10.63 | 69.87 | 42 | 0 | 77.2 | 9.93 | 0 | 619 | 47 | 2 | 326 (27.5, 3) |
| 2044 | 26.06 | 26.79 | 13.8 | 3.3 | 1 | 40 | 10.63 | 69.99 | 45 | 0 | 79.89 | 10.2 | 0 | 676 | 56 | 12 | 313 (28, 3) |
| 2045 | 26.12 | 26.78 | 15.86 | 3.77 | 1 | 41 | 10 | 69.83 | 42 | 0 | 78.11 | 10.71 | 0 | 701 | 57 | 2 | 315 (28, 3) |
| 2046 | 26.16 | 26.79 | 15.51 | 4.66 | 2 | 40 | 10.69 | 69.98 | 38 | 0 | 78.92 | 11.72 | 0 | 656 | 57 | 10 | 295 (28, 4) |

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
| 2037 | 65 | 13 | 5 | 36 | 1 | 4 | 15 |
| 2038 | 60 | 15 | 3 | 36 | 0 | 3 | 20 |
| 2039 | 64 | 12 | 4 | 36 | 0 | 6 | 20 |
| 2040 | 60 | 14 | 2 | 36 | 0 | 8 | 22 |
| 2041 | 56 | 7 | 3 | 36 | 0 | 7 | 29 |
| 2042 | 39 | 5 | 4 | 36 | 1 | 7 | 25 |
| 2043 | 47 | 9 | 0 | 36 | 0 | 2 | 27 |
| 2044 | 51 | 11 | 5 | 36 | 2 | 10 | 21 |
| 2045 | 50 | 4 | 7 | 36 | 1 | 1 | 20 |
| 2046 | 54 | 6 | 3 | 36 | 1 | 9 | 18 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 137 | 4.55 | 3.97 | 1.06 | 2.77 | 5.29 | 81 / 29.6 |
| DL | 166 | 8.64 | 7.55 | 1.94 | 5.17 | 8.25 | 86.2 / 29 |
| Edge | 113 | 11.33 | 8.76 | 2.14 | 5.05 | 11.81 | 87.6 / 29.6 |
| FB | 72 | 0.84 | 0.72 | 0.37 | 0.58 | 0.81 | 84 / 27.2 |
| K | 112 | 1.4 | 1.16 | 0.42 | 0.83 | 1.37 | 83 / 32.8 |
| LB | 125 | 3.65 | 2.87 | 0.72 | 1.64 | 4.15 | 84 / 29 |
| LS | 41 | 0.45 | 0.43 | 0.35 | 0.43 | 0.33 | 69.4 / 30.8 |
| OL | 169 | 8.05 | 7.35 | 2.06 | 5.37 | 8.66 | 91 / 29.6 |
| P | 71 | 0.84 | 0.8 | 0.46 | 0.76 | 0.85 | 81.8 / 31.8 |
| QB | 89 | 15.66 | 12.61 | 4.65 | 7.34 | 15.48 | 88 / 30.6 |
| RB | 87 | 1.95 | 1.49 | 0.38 | 0.94 | 2.72 | 76.6 / 27.8 |
| S | 97 | 4.26 | 3.72 | 1.23 | 2.86 | 4.95 | 83.8 / 30.8 |
| TE | 59 | 4.91 | 3.9 | 1.16 | 3.02 | 5.47 | 90.8 / 29.8 |
| WR | 94 | 9.53 | 8.65 | 2.57 | 7.02 | 12.11 | 90.6 / 29.6 |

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
| 2037 | 25 | 9 | 38 |
| 2038 | 16 | 8 | 20 |
| 2039 | 14 | 10 | 20 |
| 2040 | 24 | 7 | 30 |
| 2041 | 20 | 14 | 28 |
| 2042 | 19 | 17 | 36 |
| 2043 | 19 | 17 | 32 |
| 2044 | 20 | 14 | 33 |
| 2045 | 20 | 11 | 34 |
| 2046 | 24 | 8 | 31 |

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
| 2037 | 228 | 4.68 | 7 | 192 | 0 | 0 | 0 | 0 | 29 |
| 2038 | 201 | 12.35 | 17 | 158 | 0 | 0 | 0 | 0 | 26 |
| 2039 | 196 | 7.94 | 13 | 164 | 0 | 0 | 0 | 0 | 19 |
| 2040 | 199 | 4.01 | 21 | 146 | 0 | 0 | 0 | 0 | 32 |
| 2041 | 194 | 7.9 | 19 | 144 | 0 | 0 | 0 | 0 | 31 |
| 2042 | 178 | 3.46 | 15 | 139 | 0 | 0 | 0 | 0 | 24 |
| 2043 | 202 | 4.15 | 31 | 144 | 0 | 0 | 0 | 0 | 27 |
| 2044 | 198 | 7.92 | 17 | 154 | 0 | 0 | 0 | 0 | 27 |
| 2045 | 224 | 7.09 | 30 | 168 | 0 | 0 | 0 | 0 | 26 |
| 2046 | 233 | 10.96 | 20 | 187 | 0 | 0 | 0 | 0 | 26 |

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
| 2037 | -0.18 | 0.9 | 0.32 | 0.06 | -0.2 | -0.06 | -0.07 | 12.73 | 3.67 | -3.32 | -14.2 | 0 | 376 (2.16) |
| 2038 | -0.1 | 0.99 | 0.35 | 0.05 | -0.19 | -0.07 | -0.09 | 11.92 | 4.22 | -4.12 | -13.16 | 0 | 376 (1.91) |
| 2039 | -0.29 | 0.99 | 0.36 | 0.05 | -0.17 | -0.06 | -0.1 | 12.35 | 3.91 | -4.63 | -13 | 0 | 377 (1.99) |
| 2040 | 0.09 | 1.07 | 0.36 | 0.05 | -0.15 | -0.05 | -0.11 | 12.49 | 4.16 | -3.12 | -14.6 | 0 | 353 (2.07) |
| 2041 | 0.43 | 1.04 | 0.37 | 0.05 | -0.16 | -0.05 | -0.1 | 11.72 | 4.36 | -3.18 | -13.62 | 0 | 365 (2.07) |
| 2042 | -0.1 | 0.98 | 0.35 | 0.05 | -0.15 | -0.05 | -0.09 | 11.85 | 4.02 | -3.94 | -13.13 | 0 | 382 (2.14) |
| 2043 | -0.14 | 0.94 | 0.33 | 0.05 | -0.16 | -0.04 | -0.06 | 11.96 | 4.04 | -3.94 | -13.25 | 0 | 396 (2.23) |
| 2044 | 0.11 | 0.95 | 0.33 | 0.05 | -0.15 | -0.05 | -0.06 | 12.2 | 4.2 | -3.53 | -13.83 | 0 | 391 (2.26) |
| 2045 | -0.16 | 0.94 | 0.33 | 0.05 | -0.15 | -0.03 | -0.04 | 11.32 | 4.87 | -3.58 | -13.87 | 0 | 405 (2.2) |
| 2046 | 0.15 | 0.94 | 0.32 | 0.05 | -0.15 | -0.06 | -0.07 | 12.26 | 4.73 | -3.13 | -14.73 | 0 | 401 (2.24) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.52 |
| DL | 25.7 |
| Edge | 25.46 |
| FB | 24.95 |
| K | 29.41 |
| LB | 25.44 |
| LS | 27.9 |
| OL | 26.27 |
| P | 29.67 |
| QB | 27.74 |
| RB | 25.2 |
| S | 25.69 |
| ST | 29.24 |
| TE | 26.04 |
| WR | 26.31 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 27 | 3.04 | 1.2 |
| DL | 23 | 8.16 | 2.41 |
| Edge | 19 | 8.91 | 3.19 |
| FB | 10 | 0.62 | 0.46 |
| K | 21 | 1.06 | 0.47 |
| LB | 27 | 2.26 | 0.79 |
| LS | 9 | 0.45 | 0.42 |
| OL | 34 | 6.15 | 2.26 |
| P | 15 | 0.69 | 0.52 |
| QB | 24 | 11.93 | 5.27 |
| RB | 12 | 0.97 | 0.46 |
| S | 16 | 3.17 | 1.68 |
| TE | 15 | 2.05 | 1.06 |
| WR | 22 | 5.69 | 2.14 |
