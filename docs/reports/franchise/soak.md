# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks skip the first 3 seasons (the generated league still shows). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 27.04 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 27.52 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 22.28 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 5.94 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.02 | 1-2.5 | ok |
| ages | Oldest active | 39.43 | 40-43 | **watch** |
| ages | Players aged 40+ | 1.29 | 1-4 | ok |
| ages | RB mean age | 25.46 | 25-25.8 | ok |
| ages | LS mean age | 32.04 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 7.03 | 7-11 | ok |
| careers | Median retirement age | 30.00 | 27-29 | **watch** |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.08 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=118) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age (n=114) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age (n=80) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age (n=106) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=164) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age (n=52) | 31.00 | 30-32 | ok |
| peaks | RB median overall peak age (n=96) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=80) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age (n=79) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age (n=116) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.14 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.27 | 88-99 | ok |
| cap | Mean dead money (% of cap) | 5.72 | 3-12 | ok |
| churn | Trades a year | 13.71 | 15-60 | **watch** |
| churn | Free-agent signings a year | 954.29 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 10.71 | 1-8 | **watch** |
| health | Mean overall of rostered players | 73.21 | 60-72 | **watch** |
| health | Rostered players rated 90+ | 47.86 | 20-80 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.03 | 25.84 | 6.19 | 0.65 | 0 | 35 | 12.03 | 69.01 | 13 | 0 | 86.63 | 5.26 | 0 | 0 | 11 | 4 | 0 (0, 0) |
| 2028 | 25.5 | 26.18 | 8.02 | 1.24 | 0 | 35 | 5.91 | 70.64 | 19 | 0 | 81.47 | 5.69 | 0 | 628 | 14 | 7 | 73 (26, 1) |
| 2029 | 25.99 | 26.53 | 10.55 | 1.89 | 0 | 36 | 5.94 | 72.05 | 28 | 0 | 80.91 | 4.27 | 0 | 759 | 6 | 4 | 111 (27, 2) |
| 2030 | 26.32 | 26.83 | 12.44 | 2.24 | 0 | 37 | 6.19 | 72.83 | 39 | 0 | 84.7 | 5.57 | 0 | 848 | 14 | 5 | 171 (29, 2) |
| 2031 | 26.69 | 27.16 | 16.57 | 3.01 | 0 | 38 | 6.5 | 73.46 | 47 | 0 | 89.69 | 5.39 | 0 | 893 | 9 | 9 | 191 (29, 3) |
| 2032 | 26.95 | 27.43 | 19.28 | 4.01 | 0 | 39 | 7.13 | 73.65 | 48 | 0 | 94.71 | 5.85 | 0 | 950 | 14 | 8 | 233 (29, 3) |
| 2033 | 27.21 | 27.66 | 24.25 | 5.68 | 1 | 40 | 7.13 | 73.88 | 52 | 1 | 96.92 | 5.15 | 0 | 892 | 5 | 11 | 226 (30, 5) |
| 2034 | 27.38 | 27.8 | 27.12 | 7.72 | 4 | 41 | 6.81 | 73.47 | 52 | 0 | 95.65 | 5.93 | 0 | 1025 | 17 | 18 | 304 (30, 4) |
| 2035 | 27.38 | 27.91 | 28.3 | 8.14 | 3 | 41 | 7.44 | 72.91 | 51 | 0 | 96.64 | 5.25 | 0 | 1033 | 14 | 11 | 297 (30, 5) |
| 2036 | 27.33 | 27.86 | 28.01 | 10.79 | 1 | 40 | 8 | 72.28 | 46 | 0 | 94.61 | 6.93 | 0 | 1039 | 23 | 13 | 322 (31, 6) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 26.11 |
| DL | 27.36 |
| Edge | 25.98 |
| FB | 26.47 |
| K | 28.83 |
| LB | 26.99 |
| LS | 32.13 |
| OL | 27.6 |
| P | 30.02 |
| QB | 30.04 |
| RB | 25.62 |
| S | 27.31 |
| ST | 30.05 |
| TE | 26.58 |
| WR | 26.69 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 29 | 7.13 | 1.21 |
| DL | 42 | 6.61 | 2.84 |
| Edge | 11 | 4.2 | 1.7 |
| FB | 15 | 0.52 | 0.32 |
| K | 12 | 0.69 | 0.33 |
| LB | 22 | 3.61 | 0.96 |
| LS | 5 | 0.32 | 0.32 |
| OL | 50 | 5.94 | 2.28 |
| P | 17 | 0.97 | 0.41 |
| QB | 15 | 12.04 | 7.76 |
| RB | 8 | 1.82 | 1.17 |
| S | 22 | 4.15 | 1.69 |
| TE | 13 | 3.83 | 2.88 |
| WR | 20 | 7.54 | 3.06 |
