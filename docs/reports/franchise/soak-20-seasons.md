# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.16 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 26.83 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.50 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.68 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.28 | 1-2.5 | ok |
| ages | Oldest active | 40.20 | 40-43 | ok |
| ages | Players aged 40+ | 0.60 | 1-4 | **watch** |
| ages | RB mean age | 25.50 | 25-25.8 | ok |
| ages | LS mean age | 27.15 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.13 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.88 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=302) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=253) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=170) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=239) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=415) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=125) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=178) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=232) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=208) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=292) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.80 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 88.91 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.63 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 63.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 104.40 | 85-110 | ok |
| churn | Free-agent signings a year | 675.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 7.00 | 2-6 | **watch** |
| owner | GMs fired a year | 2.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.48 | 88-100 | ok |
| health | Mean overall of rostered players | 70.30 | 60-72 | ok |
| health | Rostered players rated 90+ | 37.40 | 20-80 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.05 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.08 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.8 | 27.03 | 15.92 | 4.13 | 0 | 38 | 14.59 | 69.26 | 27 | 0 | 91.18 | 6.71 | 0 | 11 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.87 | 26.93 | 17.04 | 4.42 | 0 | 38 | 9.59 | 69.86 | 30 | 0 | 93.63 | 8.5 | 0 | 678 | 63 | 2 | 378 (32, 10) |
| 2029 | 25.96 | 26.85 | 18.1 | 5.13 | 0 | 39 | 9.59 | 70.38 | 26 | 0 | 92.67 | 8.33 | 0 | 711 | 54 | 3 | 284 (28, 6) |
| 2030 | 26.01 | 26.6 | 16.04 | 5.31 | 1 | 40 | 9.69 | 70.57 | 28 | 0 | 91.5 | 9.27 | 0 | 703 | 55 | 3 | 316 (27, 4) |
| 2031 | 26.06 | 26.72 | 14.98 | 4.89 | 2 | 41 | 10.03 | 70.64 | 28 | 0 | 92.13 | 10.24 | 0 | 716 | 61 | 2 | 326 (27, 4) |
| 2032 | 26.08 | 26.68 | 13.03 | 5.13 | 2 | 42 | 10.16 | 70.64 | 23 | 0 | 92.8 | 8.42 | 0 | 829 | 62 | 5 | 372 (27, 3) |
| 2033 | 26.12 | 26.74 | 12.26 | 4.78 | 1 | 41 | 10.16 | 70.72 | 28 | 0 | 92.04 | 9.03 | 0 | 695 | 68 | 5 | 318 (27, 3) |
| 2034 | 26.15 | 26.92 | 12.26 | 4.72 | 3 | 40 | 10.16 | 70.56 | 29 | 0 | 92.55 | 8.62 | 0 | 729 | 74 | 11 | 324 (28, 3) |
| 2035 | 26.23 | 26.94 | 13.44 | 4.19 | 2 | 41 | 9.91 | 70.51 | 25 | 0 | 92.34 | 7.82 | 0 | 691 | 50 | 5 | 340 (28, 4) |
| 2036 | 26.16 | 26.95 | 14.77 | 3.07 | 2 | 40 | 10.38 | 70.44 | 28 | 1 | 92.66 | 10.74 | 0 | 676 | 64 | 7 | 334 (28, 3) |
| 2037 | 26.09 | 26.8 | 14.39 | 2.54 | 3 | 41 | 11.13 | 70.2 | 25 | 0 | 91.22 | 10.55 | 0 | 660 | 59 | 7 | 316 (28, 4) |
| 2038 | 26.14 | 26.86 | 15.39 | 3.01 | 5 | 42 | 9.94 | 70.31 | 28 | 0 | 90.53 | 10.29 | 0 | 730 | 59 | 3 | 330 (28, 3) |
| 2039 | 26.14 | 26.8 | 14.27 | 3.83 | 5 | 43 | 10.25 | 70.11 | 25 | 0 | 89.27 | 9.38 | 0 | 720 | 63 | 3 | 353 (28, 3) |
| 2040 | 26.07 | 26.76 | 13.44 | 3.42 | 1 | 41 | 10.97 | 70.2 | 29 | 0 | 82.97 | 8.62 | 0 | 638 | 64 | 9 | 333 (28, 3) |
| 2041 | 26.14 | 26.74 | 13.27 | 3.83 | 1 | 42 | 9.91 | 70.4 | 37 | 1 | 87.28 | 11.05 | 0 | 715 | 48 | 9 | 312 (27, 3) |
| 2042 | 26.12 | 26.77 | 13.43 | 4.1 | 1 | 43 | 10.22 | 70.22 | 39 | 1 | 86.88 | 9.29 | 0 | 655 | 57 | 8 | 350 (28, 3) |
| 2043 | 26.11 | 26.77 | 13.56 | 3.01 | 0 | 39 | 10.19 | 70.08 | 37 | 0 | 86.8 | 8.16 | 0 | 686 | 64 | 5 | 324 (28, 4) |
| 2044 | 26.15 | 26.82 | 14.18 | 3.54 | 0 | 39 | 10.59 | 70.3 | 40 | 1 | 88.67 | 9.33 | 0 | 647 | 67 | 13 | 290 (28, 3) |
| 2045 | 26.25 | 26.92 | 15.86 | 3.83 | 1 | 40 | 9.25 | 70.47 | 36 | 0 | 91.13 | 9.78 | 0 | 770 | 71 | 3 | 321 (28, 3) |
| 2046 | 26.19 | 26.87 | 15.46 | 3.93 | 1 | 40 | 10.41 | 70.41 | 35 | 2 | 91.07 | 11.57 | 0 | 618 | 83 | 6 | 310 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 44 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 57 | 11 | 6 | 36 | 0 | 2 | 7 |
| 2029 | 51 | 0 | 3 | 36 | 1 | 2 | 14 |
| 2030 | 49 | 3 | 6 | 36 | 0 | 3 | 27 |
| 2031 | 56 | 14 | 5 | 36 | 0 | 2 | 14 |
| 2032 | 58 | 13 | 4 | 36 | 1 | 4 | 14 |
| 2033 | 65 | 11 | 3 | 36 | 0 | 5 | 29 |
| 2034 | 69 | 13 | 5 | 36 | 0 | 11 | 13 |
| 2035 | 46 | 1 | 4 | 36 | 0 | 5 | 17 |
| 2036 | 57 | 17 | 7 | 36 | 0 | 7 | 19 |
| 2037 | 52 | 17 | 7 | 36 | 1 | 6 | 19 |
| 2038 | 56 | 12 | 3 | 36 | 0 | 3 | 19 |
| 2039 | 60 | 10 | 3 | 36 | 0 | 3 | 20 |
| 2040 | 61 | 13 | 3 | 36 | 1 | 8 | 26 |
| 2041 | 42 | 10 | 6 | 36 | 1 | 8 | 24 |
| 2042 | 52 | 9 | 5 | 36 | 2 | 6 | 24 |
| 2043 | 59 | 1 | 5 | 36 | 0 | 5 | 20 |
| 2044 | 63 | 14 | 4 | 36 | 2 | 11 | 15 |
| 2045 | 66 | 9 | 5 | 36 | 1 | 2 | 21 |
| 2046 | 77 | 15 | 6 | 36 | 2 | 4 | 17 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 100 | 3.75 | 3.27 | 1.14 | 2.58 | 3.9 | 77.2 / 28.2 |
| DL | 170 | 8.15 | 7.22 | 1.75 | 5.19 | 8.25 | 85.8 / 29.2 |
| Edge | 73 | 8.89 | 7.25 | 2.17 | 4.84 | 9.32 | 84.4 / 29.6 |
| FB | 55 | 0.75 | 0.66 | 0.4 | 0.59 | 0.71 | 81.4 / 27.4 |
| K | 144 | 1.39 | 1.23 | 0.39 | 0.87 | 1.44 | 83.6 / 33.2 |
| LB | 135 | 3.43 | 2.75 | 0.71 | 1.78 | 3.42 | 80.8 / 29.2 |
| LS | 32 | 0.43 | 0.41 | 0.37 | 0.4 | 0.31 | 65.4 / 31 |
| OL | 191 | 6.69 | 6.08 | 1.98 | 4.41 | 7.82 | 88.6 / 28.8 |
| P | 63 | 0.85 | 0.79 | 0.46 | 0.72 | 0.85 | 82.2 / 31.2 |
| QB | 78 | 12.41 | 11.15 | 4.61 | 9.66 | 13.8 | 86 / 29 |
| RB | 50 | 1.32 | 1.13 | 0.44 | 1.09 | 1.56 | 71.4 / 27 |
| S | 107 | 3.79 | 3.44 | 1.14 | 2.69 | 4.36 | 82.2 / 31 |
| TE | 66 | 2.72 | 2.53 | 1.12 | 2.36 | 3.3 | 82 / 30.4 |
| WR | 107 | 12.75 | 10.93 | 2.42 | 7.55 | 13.36 | 93.4 / 28.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 23 | 15 | 22 |
| 2029 | 21 | 16 | 25 |
| 2030 | 23 | 12 | 26 |
| 2031 | 19 | 13 | 24 |
| 2032 | 21 | 17 | 19 |
| 2033 | 32 | 13 | 21 |
| 2034 | 30 | 14 | 26 |
| 2035 | 28 | 6 | 14 |
| 2036 | 25 | 7 | 32 |
| 2037 | 19 | 7 | 22 |
| 2038 | 15 | 10 | 31 |
| 2039 | 19 | 2 | 30 |
| 2040 | 12 | 6 | 33 |
| 2041 | 8 | 11 | 33 |
| 2042 | 15 | 8 | 35 |
| 2043 | 15 | 9 | 29 |
| 2044 | 15 | 7 | 31 |
| 2045 | 15 | 12 | 29 |
| 2046 | 15 | 9 | 23 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 185 | 10.81 | 43 | 117 | 14 | 0 | 3 | 2 | 6 |
| 2029 | 201 | 8.19 | 36 | 106 | 8 | 1 | 6 | 7 | 37 |
| 2030 | 192 | 8.21 | 8 | 109 | 2 | 6 | 13 | 7 | 47 |
| 2031 | 176 | 0 | 12 | 102 | 2 | 4 | 8 | 11 | 37 |
| 2032 | 170 | 4.04 | 14 | 91 | 3 | 1 | 11 | 8 | 42 |
| 2033 | 162 | 0 | 13 | 94 | 5 | 2 | 7 | 7 | 34 |
| 2034 | 165 | 0.64 | 7 | 88 | 5 | 6 | 12 | 8 | 39 |
| 2035 | 162 | 55.22 | 8 | 97 | 4 | 2 | 6 | 4 | 41 |
| 2036 | 156 | 31.14 | 5 | 96 | 4 | 0 | 5 | 4 | 42 |
| 2037 | 158 | 2.39 | 7 | 94 | 2 | 1 | 2 | 2 | 50 |
| 2038 | 151 | 2.47 | 11 | 106 | 2 | 0 | 1 | 4 | 27 |
| 2039 | 172 | 3.82 | 12 | 117 | 2 | 0 | 4 | 3 | 34 |
| 2040 | 138 | 0 | 16 | 102 | 10 | 0 | 0 | 0 | 10 |
| 2041 | 154 | 0 | 14 | 100 | 5 | 0 | 3 | 4 | 28 |
| 2042 | 172 | 8.23 | 10 | 103 | 6 | 1 | 5 | 5 | 42 |
| 2043 | 164 | 0 | 12 | 106 | 3 | 0 | 4 | 4 | 35 |
| 2044 | 169 | 0 | 8 | 102 | 6 | 0 | 4 | 6 | 43 |
| 2045 | 158 | 0.28 | 9 | 101 | 7 | 0 | 5 | 9 | 27 |
| 2046 | 178 | 2.13 | 8 | 104 | 1 | 3 | 4 | 5 | 53 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.6 | 1.41 | 0.48 | 0.05 | -0.19 | -0.05 | -0.14 | 10.66 | 2.57 | -4.59 | -9.62 | 0 | 139 (1.63) |
| 2029 | 0.52 | 1.22 | 0.46 | 0.05 | -0.19 | -0.05 | -0.16 | 11 | 2.36 | -3.52 | -10.65 | 0 | 224 (1.71) |
| 2030 | 0.18 | 1.09 | 0.41 | 0.05 | -0.19 | -0.05 | -0.1 | 11.14 | 2.65 | -3.76 | -11.06 | 0 | 283 (1.77) |
| 2031 | 0.08 | 1.02 | 0.37 | 0.05 | -0.17 | -0.04 | -0.11 | 11.55 | 2.73 | -4.31 | -11.02 | 0 | 321 (1.89) |
| 2032 | -0 | 0.95 | 0.34 | 0.05 | -0.15 | -0.04 | -0.09 | 11.59 | 2.72 | -3.73 | -11.65 | 0 | 342 (1.91) |
| 2033 | 0.08 | 0.88 | 0.32 | 0.06 | -0.17 | -0.03 | -0.04 | 11.6 | 2.97 | -3.31 | -12.19 | 0 | 380 (2.03) |
| 2034 | -0.16 | 0.88 | 0.32 | 0.06 | -0.17 | -0.04 | -0.08 | 11.58 | 2.98 | -3.42 | -12.26 | 0 | 398 (1.97) |
| 2035 | -0.05 | 0.91 | 0.32 | 0.06 | -0.19 | -0.06 | -0.11 | 11.32 | 2.87 | -3.59 | -11.58 | 0 | 414 (2.06) |
| 2036 | -0.07 | 0.89 | 0.3 | 0.06 | -0.19 | -0.05 | -0.08 | 11.99 | 2.7 | -3.42 | -12.4 | 0.12 | 410 (2.09) |
| 2037 | -0.25 | 0.9 | 0.31 | 0.06 | -0.19 | -0.08 | -0.09 | 12.82 | 2.88 | -3.84 | -12.88 | -0.12 | 397 (2.12) |
| 2038 | 0.11 | 0.93 | 0.34 | 0.06 | -0.2 | -0.09 | -0.09 | 11.47 | 3.96 | -3.74 | -12.54 | 0 | 407 (1.96) |
| 2039 | -0.19 | 0.94 | 0.35 | 0.06 | -0.19 | -0.07 | -0.1 | 11.72 | 3.03 | -4.29 | -11.64 | 0 | 412 (1.94) |
| 2040 | 0.08 | 1.01 | 0.36 | 0.05 | -0.17 | -0.08 | -0.12 | 12.53 | 3.03 | -3.66 | -12.87 | 0 | 376 (2.03) |
| 2041 | 0.2 | 0.99 | 0.35 | 0.05 | -0.18 | -0.07 | -0.11 | 11.41 | 3.84 | -3.31 | -12.81 | 0.04 | 388 (2.06) |
| 2042 | -0.17 | 0.97 | 0.35 | 0.05 | -0.17 | -0.06 | -0.08 | 11.67 | 2.83 | -3.67 | -12.57 | 0.5 | 384 (2.03) |
| 2043 | -0.14 | 0.97 | 0.33 | 0.06 | -0.15 | -0.05 | -0.13 | 11.53 | 3.16 | -3.25 | -12.08 | -0.54 | 367 (2.05) |
| 2044 | 0.21 | 0.93 | 0.33 | 0.06 | -0.16 | -0.05 | -0.08 | 12.12 | 2.98 | -3.11 | -12.92 | 0.12 | 382 (2.15) |
| 2045 | 0.17 | 0.91 | 0.32 | 0.06 | -0.16 | -0.05 | -0.08 | 10.54 | 3.54 | -3.3 | -11.48 | -0.12 | 420 (2.02) |
| 2046 | -0.06 | 0.88 | 0.31 | 0.06 | -0.18 | -0.06 | -0.07 | 12.19 | 2.62 | -3.31 | -14.2 | 1.7 | 406 (2.02) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.54 |
| DL | 25.6 |
| Edge | 25.55 |
| FB | 25.78 |
| K | 28.56 |
| LB | 25.32 |
| LS | 27.25 |
| OL | 26.46 |
| P | 29.28 |
| QB | 27.84 |
| RB | 25.52 |
| S | 25.42 |
| ST | 28.6 |
| TE | 25.94 |
| WR | 26.62 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 13 | 2.92 | 1.21 |
| DL | 27 | 6.2 | 2.28 |
| Edge | 10 | 4.99 | 3 |
| FB | 10 | 0.7 | 0.55 |
| K | 12 | 1.19 | 0.72 |
| LB | 23 | 3.43 | 1.08 |
| LS | 5 | 0.41 | 0.4 |
| OL | 35 | 4.97 | 2.53 |
| P | 13 | 0.76 | 0.56 |
| QB | 7 | 6.18 | 5.09 |
| RB | 6 | 0.62 | 0.5 |
| S | 19 | 3.64 | 1.14 |
| TE | 9 | 2.11 | 1.28 |
| WR | 20 | 9.26 | 3.59 |
