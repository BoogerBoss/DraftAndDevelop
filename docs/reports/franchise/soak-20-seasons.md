# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.17 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 26.82 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.45 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.66 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.31 | 1-2.5 | ok |
| ages | Oldest active | 40.40 | 40-43 | ok |
| ages | Players aged 40+ | 0.80 | 1-4 | **watch** |
| ages | RB mean age | 25.34 | 25-25.8 | ok |
| ages | LS mean age | 27.64 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.14 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.88 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=273) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=269) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=171) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=239) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=430) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=127) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=192) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=232) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=203) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=295) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 81.49 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.34 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 51.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.80 | 2-6 | ok |
| churn | All trades a year | 92.00 | 85-110 | ok |
| churn | Free-agent signings a year | 713.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 7.00 | 2-6 | **watch** |
| owner | GMs fired a year | 5.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.92 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.97 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.58 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.83 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.88 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.22 | 75-96 | ok |
| practice | Mean weekly practice grade | 61.66 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.66 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.55 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.36 | 0.25-0.45 | ok |
| health | Mean overall of rostered players | 69.77 | 60-72 | ok |
| health | Rostered players rated 90+ | 38.60 | 20-80 | ok |
| trend | Mean age change a season | 0.01 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.00 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.07 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.81 | 27 | 16.1 | 4.19 | 0 | 38 | 14.72 | 69.25 | 27 | 0 | 90.79 | 6.82 | 0 | 11 | 43 | 2 | 0 (0, 0) |
| 2028 | 25.88 | 26.96 | 16.98 | 4.19 | 0 | 38 | 9.5 | 69.75 | 35 | 0 | 93.58 | 7.19 | 0 | 639 | 67 | 2 | 380 (32, 10) |
| 2029 | 25.95 | 26.89 | 17.69 | 5.54 | 0 | 38 | 9.34 | 70.11 | 30 | 0 | 92.66 | 7.97 | 0 | 713 | 70 | 1 | 281 (29, 7) |
| 2030 | 26.01 | 26.83 | 16.63 | 4.97 | 0 | 39 | 9.38 | 70.32 | 31 | 1 | 91.8 | 9.94 | 0 | 701 | 70 | 2 | 301 (27, 5) |
| 2031 | 26.13 | 26.77 | 15.52 | 5.9 | 1 | 40 | 9.97 | 70.47 | 25 | 1 | 92.12 | 9.38 | 0 | 699 | 74 | 1 | 329 (27, 4) |
| 2032 | 26.14 | 26.8 | 13.5 | 5.48 | 1 | 40 | 10.06 | 70.42 | 23 | 0 | 90.98 | 10.57 | 0 | 801 | 57 | 3 | 356 (27, 3) |
| 2033 | 26.18 | 26.73 | 12.5 | 5.31 | 1 | 41 | 10.25 | 70.27 | 26 | 0 | 91.51 | 11.4 | 0 | 784 | 61 | 1 | 338 (27, 3) |
| 2034 | 26.22 | 26.81 | 12.74 | 4.89 | 4 | 40 | 10.09 | 70.13 | 25 | 0 | 89.12 | 7.99 | 0 | 673 | 64 | 7 | 357 (28, 3) |
| 2035 | 26.18 | 26.79 | 13.15 | 4.07 | 2 | 41 | 10.28 | 69.91 | 24 | 0 | 88.72 | 10.35 | 0 | 736 | 80 | 6 | 359 (28, 3) |
| 2036 | 26.17 | 26.85 | 15.09 | 3.13 | 4 | 41 | 10.47 | 69.76 | 24 | 0 | 88.18 | 8.97 | 0 | 711 | 63 | 3 | 326 (28, 4) |
| 2037 | 26.11 | 26.79 | 14.93 | 2.94 | 4 | 41 | 10.91 | 69.61 | 22 | 2 | 86.68 | 12.9 | 0 | 605 | 57 | 1 | 321 (28, 3) |
| 2038 | 26.2 | 26.82 | 15.57 | 3.48 | 7 | 43 | 9.91 | 69.77 | 22 | 0 | 86.69 | 10.06 | 0 | 769 | 56 | 2 | 352 (28, 3) |
| 2039 | 26.16 | 26.74 | 14.09 | 4.3 | 6 | 43 | 10.53 | 69.66 | 24 | 0 | 82.82 | 10.65 | 0 | 739 | 65 | 3 | 346 (28, 3) |
| 2040 | 26.03 | 26.6 | 13.09 | 3.54 | 1 | 42 | 10.97 | 69.52 | 30 | 0 | 80.87 | 10.25 | 0 | 701 | 69 | 5 | 335 (28, 4) |
| 2041 | 26.09 | 26.77 | 13.27 | 3.83 | 2 | 43 | 10.31 | 69.58 | 29 | 0 | 79.53 | 7.1 | 0 | 714 | 54 | 6 | 320 (27, 3) |
| 2042 | 26.14 | 26.75 | 13.33 | 3.83 | 2 | 44 | 9.88 | 69.63 | 38 | 0 | 82.08 | 8.31 | 0 | 764 | 48 | 10 | 325 (28, 4) |
| 2043 | 26.16 | 26.74 | 13.64 | 3.54 | 0 | 39 | 10.16 | 69.59 | 37 | 1 | 80.21 | 9.23 | 0 | 747 | 65 | 5 | 317 (28, 3) |
| 2044 | 26.16 | 26.88 | 14.39 | 3.6 | 1 | 40 | 10.59 | 69.92 | 41 | 0 | 81.9 | 7.2 | 0 | 676 | 46 | 9 | 297 (28, 3) |
| 2045 | 26.19 | 26.92 | 15.85 | 3.5 | 1 | 41 | 10 | 69.89 | 39 | 1 | 82.9 | 9.35 | 0 | 684 | 59 | 4 | 333 (28, 3) |
| 2046 | 26.19 | 26.82 | 15.04 | 3.83 | 0 | 38 | 10.09 | 69.83 | 38 | 0 | 80.37 | 7.63 | 0 | 697 | 62 | 7 | 322 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 61 | 11 | 6 | 36 | 0 | 2 | 10 |
| 2029 | 67 | 12 | 3 | 36 | 0 | 1 | 10 |
| 2030 | 64 | 6 | 6 | 36 | 0 | 2 | 29 |
| 2031 | 67 | 10 | 7 | 36 | 0 | 1 | 21 |
| 2032 | 53 | 7 | 4 | 36 | 0 | 3 | 17 |
| 2033 | 53 | 14 | 8 | 36 | 0 | 1 | 22 |
| 2034 | 60 | 14 | 4 | 36 | 0 | 7 | 17 |
| 2035 | 75 | 17 | 5 | 36 | 0 | 6 | 14 |
| 2036 | 59 | 11 | 4 | 36 | 0 | 3 | 15 |
| 2037 | 53 | 10 | 4 | 36 | 0 | 1 | 13 |
| 2038 | 55 | 12 | 1 | 36 | 0 | 2 | 18 |
| 2039 | 62 | 16 | 3 | 36 | 0 | 3 | 16 |
| 2040 | 67 | 15 | 2 | 36 | 0 | 5 | 20 |
| 2041 | 53 | 5 | 1 | 36 | 1 | 5 | 24 |
| 2042 | 46 | 12 | 2 | 36 | 2 | 8 | 13 |
| 2043 | 60 | 15 | 5 | 36 | 1 | 4 | 14 |
| 2044 | 41 | 10 | 5 | 36 | 2 | 7 | 12 |
| 2045 | 51 | 9 | 8 | 36 | 1 | 3 | 17 |
| 2046 | 58 | 4 | 4 | 36 | 1 | 6 | 19 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 165 | 5.19 | 4.19 | 0.75 | 1.8 | 5.66 | 81.6 / 29 |
| DL | 224 | 8.89 | 7.54 | 1.24 | 3.54 | 9.25 | 88.4 / 29.6 |
| Edge | 137 | 9.43 | 7.56 | 1.52 | 3.98 | 8.74 | 83.4 / 28.2 |
| FB | 79 | 0.68 | 0.59 | 0.39 | 0.5 | 0.62 | 77.8 / 26.4 |
| K | 161 | 1.31 | 1.18 | 0.36 | 0.72 | 1.3 | 82.2 / 32.6 |
| LB | 175 | 4.41 | 3.43 | 0.62 | 1.46 | 4.67 | 85.8 / 28.4 |
| LS | 43 | 0.46 | 0.43 | 0.37 | 0.42 | 0.33 | 70.2 / 32.6 |
| OL | 229 | 7.21 | 6.27 | 1.67 | 3.65 | 8.66 | 91.2 / 30.2 |
| P | 81 | 0.85 | 0.79 | 0.41 | 0.7 | 0.81 | 80.8 / 31.8 |
| QB | 124 | 13.05 | 10.44 | 1.85 | 5.99 | 13.8 | 86.2 / 30 |
| RB | 104 | 2.45 | 1.86 | 0.35 | 0.88 | 2.72 | 77.4 / 27.2 |
| S | 125 | 3.43 | 2.85 | 0.65 | 1.74 | 4.07 | 80.8 / 31.4 |
| TE | 103 | 4.84 | 3.71 | 0.98 | 1.97 | 5.47 | 90.8 / 28.8 |
| WR | 136 | 11.03 | 9.44 | 1.73 | 5.28 | 12.11 | 91 / 28 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 24 | 15 | 21 |
| 2029 | 19 | 17 | 27 |
| 2030 | 22 | 12 | 33 |
| 2031 | 25 | 7 | 25 |
| 2032 | 19 | 10 | 19 |
| 2033 | 25 | 12 | 22 |
| 2034 | 23 | 8 | 33 |
| 2035 | 26 | 4 | 14 |
| 2036 | 13 | 5 | 24 |
| 2037 | 14 | 11 | 26 |
| 2038 | 13 | 10 | 23 |
| 2039 | 15 | 8 | 27 |
| 2040 | 14 | 6 | 16 |
| 2041 | 15 | 10 | 30 |
| 2042 | 20 | 7 | 29 |
| 2043 | 16 | 11 | 18 |
| 2044 | 15 | 6 | 28 |
| 2045 | 12 | 7 | 30 |
| 2046 | 10 | 8 | 24 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 180 | 1.53 | 46 | 110 | 3 | 2 | 4 | 4 | 11 |
| 2029 | 191 | 0 | 26 | 115 | 6 | 1 | 2 | 11 | 30 |
| 2030 | 197 | 12.29 | 11 | 114 | 4 | 1 | 5 | 8 | 54 |
| 2031 | 168 | 14.73 | 9 | 105 | 11 | 4 | 4 | 10 | 25 |
| 2032 | 173 | 17.23 | 13 | 98 | 5 | 5 | 4 | 10 | 38 |
| 2033 | 165 | 0 | 14 | 101 | 3 | 2 | 6 | 5 | 34 |
| 2034 | 151 | 0 | 15 | 96 | 7 | 2 | 7 | 5 | 19 |
| 2035 | 167 | 0 | 8 | 99 | 7 | 1 | 5 | 6 | 41 |
| 2036 | 160 | 1.21 | 15 | 102 | 10 | 0 | 3 | 6 | 24 |
| 2037 | 150 | 26.31 | 22 | 95 | 3 | 0 | 3 | 1 | 26 |
| 2038 | 162 | 5.93 | 24 | 114 | 17 | 0 | 0 | 0 | 7 |
| 2039 | 149 | 7.84 | 21 | 102 | 9 | 0 | 0 | 1 | 16 |
| 2040 | 152 | 43.57 | 35 | 92 | 7 | 0 | 0 | 1 | 17 |
| 2041 | 155 | 13.06 | 23 | 111 | 10 | 0 | 0 | 2 | 9 |
| 2042 | 147 | 0.73 | 19 | 96 | 7 | 0 | 2 | 1 | 22 |
| 2043 | 157 | 23.46 | 29 | 89 | 14 | 0 | 2 | 0 | 23 |
| 2044 | 154 | 2.85 | 21 | 98 | 1 | 0 | 1 | 5 | 28 |
| 2045 | 150 | 0 | 24 | 89 | 4 | 0 | 2 | 4 | 27 |
| 2046 | 155 | 19.25 | 30 | 89 | 3 | 0 | 2 | 4 | 27 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.5 | 1.37 | 0.41 | 0.04 | -0.22 | -0.06 | -0.05 | 10.51 | 1.95 | -3.98 | -9.48 | 0 | 139 (1.99) |
| 2029 | 0.36 | 1.29 | 0.41 | 0.03 | -0.19 | -0.05 | -0.25 | 10.69 | 2.45 | -3.85 | -10.17 | 0 | 174 (1.97) |
| 2030 | 0.21 | 1.21 | 0.39 | 0.03 | -0.2 | -0.04 | -0.23 | 10.84 | 1.91 | -3.22 | -10.74 | 0.25 | 189 (1.92) |
| 2031 | 0.15 | 1.12 | 0.36 | 0.04 | -0.19 | -0.05 | -0.24 | 11.43 | 2.48 | -3.06 | -11.53 | -0.21 | 210 (1.86) |
| 2032 | -0.06 | 1.05 | 0.33 | 0.04 | -0.15 | -0.04 | -0.22 | 11.51 | 2.88 | -3.8 | -11.61 | -0.04 | 237 (1.79) |
| 2033 | -0.15 | 0.99 | 0.31 | 0.04 | -0.17 | -0.05 | -0.18 | 11.66 | 2.63 | -3.77 | -11.61 | 0 | 235 (1.8) |
| 2034 | -0.14 | 1 | 0.31 | 0.04 | -0.18 | -0.05 | -0.17 | 11.51 | 2.64 | -3.69 | -11.55 | 0 | 260 (1.74) |
| 2035 | -0.22 | 1.01 | 0.3 | 0.04 | -0.18 | -0.05 | -0.2 | 11.67 | 2.88 | -3.97 | -11.72 | 0 | 264 (1.87) |
| 2036 | -0.15 | 1.01 | 0.3 | 0.05 | -0.2 | -0.06 | -0.19 | 11.99 | 2.59 | -3.89 | -11.75 | 0 | 262 (1.73) |
| 2037 | -0.15 | 1 | 0.3 | 0.05 | -0.2 | -0.06 | -0.18 | 12.68 | 2.41 | -4.07 | -13.23 | 1.17 | 259 (1.82) |
| 2038 | 0.16 | 1.04 | 0.32 | 0.05 | -0.22 | -0.08 | -0.21 | 11.46 | 3.94 | -3.83 | -11.16 | -1.15 | 264 (1.9) |
| 2039 | -0.11 | 1.06 | 0.33 | 0.04 | -0.19 | -0.08 | -0.2 | 12.02 | 2.66 | -4.27 | -11.5 | 0 | 275 (1.9) |
| 2040 | -0.14 | 1.08 | 0.33 | 0.04 | -0.19 | -0.08 | -0.2 | 12.49 | 2.94 | -4.46 | -12.08 | 0 | 265 (2.09) |
| 2041 | 0.06 | 1.08 | 0.33 | 0.04 | -0.2 | -0.07 | -0.23 | 11.75 | 2.91 | -3.67 | -11.86 | 0 | 255 (2.07) |
| 2042 | 0.05 | 1.1 | 0.33 | 0.05 | -0.19 | -0.06 | -0.21 | 11.11 | 2.74 | -4.05 | -10.77 | 0 | 279 (1.88) |
| 2043 | -0.04 | 1.03 | 0.33 | 0.05 | -0.17 | -0.06 | -0.2 | 11.46 | 2.05 | -3.99 | -10.63 | 0.08 | 301 (2.03) |
| 2044 | 0.34 | 1.04 | 0.3 | 0.05 | -0.16 | -0.04 | -0.17 | 12.18 | 2.56 | -3.1 | -12.24 | -0.08 | 294 (2.09) |
| 2045 | -0.03 | 1.03 | 0.31 | 0.05 | -0.17 | -0.04 | -0.19 | 11.37 | 2.57 | -3.52 | -11.89 | 0.46 | 287 (1.91) |
| 2046 | -0.06 | 1 | 0.3 | 0.05 | -0.19 | -0.05 | -0.21 | 11.63 | 2.79 | -3.49 | -11.43 | -0.45 | 294 (1.83) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.66 |
| DL | 25.9 |
| Edge | 25.66 |
| FB | 25.67 |
| K | 28.94 |
| LB | 25.32 |
| LS | 27.45 |
| OL | 26.45 |
| P | 28.73 |
| QB | 27.84 |
| RB | 25.39 |
| S | 25.62 |
| ST | 28.58 |
| TE | 25.86 |
| WR | 26.42 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 30 | 3.01 | 0.76 |
| DL | 40 | 5.84 | 0.75 |
| Edge | 21 | 6.89 | 2.03 |
| FB | 12 | 0.58 | 0.43 |
| K | 29 | 1.04 | 0.39 |
| LB | 32 | 2.71 | 0.78 |
| LS | 10 | 0.43 | 0.41 |
| OL | 54 | 5.9 | 2.02 |
| P | 16 | 0.71 | 0.51 |
| QB | 19 | 7.07 | 0.4 |
| RB | 19 | 0.93 | 0.39 |
| S | 30 | 1.92 | 0.73 |
| TE | 22 | 1.33 | 0.88 |
| WR | 23 | 4.95 | 1.57 |
