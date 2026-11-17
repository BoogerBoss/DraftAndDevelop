# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks skip the first 3 seasons (the generated league still shows). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 27.05 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 27.55 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 22.60 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 5.94 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.09 | 1-2.5 | ok |
| ages | Oldest active | 39.29 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.71 | 1-4 | **watch** |
| ages | RB mean age | 25.45 | 25-25.8 | ok |
| ages | LS mean age | 31.93 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 7.04 | 7-11 | ok |
| careers | Median retirement age | 30.00 | 27-29 | **watch** |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.15 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=121) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age (n=107) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age (n=75) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age (n=107) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=171) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age (n=59) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age (n=90) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=86) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age (n=78) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age (n=113) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.14 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.66 | 88-99 | ok |
| cap | Mean dead money (% of cap) | 6.31 | 3-12 | ok |
| churn | Trades a year | 11.43 | 15-60 | **watch** |
| churn | Free-agent signings a year | 970.71 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 9.43 | 1-8 | **watch** |
| health | Mean overall of rostered players | 73.15 | 60-72 | **watch** |
| health | Rostered players rated 90+ | 50.14 | 20-80 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.03 | 25.83 | 6.37 | 0.71 | 0 | 35 | 12.09 | 68.96 | 13 | 0 | 86.51 | 5.35 | 0 | 0 | 11 | 4 | 0 (0, 0) |
| 2028 | 25.49 | 26.26 | 8.02 | 1.24 | 0 | 35 | 5.97 | 70.55 | 19 | 0 | 81.81 | 6.17 | 0 | 645 | 14 | 7 | 79 (27, 1) |
| 2029 | 25.94 | 26.51 | 10.02 | 1.95 | 0 | 36 | 6.16 | 71.86 | 27 | 0 | 81.99 | 5.85 | 0 | 769 | 14 | 4 | 117 (28, 2) |
| 2030 | 26.36 | 26.91 | 13.27 | 2.18 | 0 | 37 | 5.94 | 72.91 | 41 | 0 | 83.84 | 5.05 | 0 | 859 | 8 | 6 | 147 (29, 2) |
| 2031 | 26.71 | 27.13 | 16.75 | 3.18 | 0 | 38 | 6.47 | 73.41 | 47 | 0 | 89.37 | 6.53 | 0 | 918 | 10 | 5 | 197 (29, 3) |
| 2032 | 26.97 | 27.48 | 19.46 | 4.42 | 0 | 39 | 6.91 | 73.61 | 52 | 0 | 93.29 | 5.41 | 0 | 958 | 8 | 6 | 232 (29, 4) |
| 2033 | 27.16 | 27.7 | 24.23 | 5.44 | 1 | 40 | 7.44 | 73.58 | 56 | 1 | 95.47 | 6.75 | 0 | 912 | 7 | 10 | 239 (30, 4) |
| 2034 | 27.36 | 27.77 | 27.54 | 7.19 | 1 | 40 | 7 | 73.42 | 53 | 0 | 96.36 | 6.13 | 0 | 1048 | 10 | 14 | 296 (30, 5) |
| 2035 | 27.43 | 27.87 | 28.48 | 8.43 | 1 | 41 | 7.25 | 72.87 | 51 | 0 | 96.32 | 7.07 | 0 | 1023 | 21 | 13 | 265 (30, 5) |
| 2036 | 27.33 | 27.96 | 28.48 | 10.73 | 2 | 40 | 8.28 | 72.26 | 51 | 0 | 93.97 | 7.22 | 0 | 1077 | 16 | 12 | 347 (31, 5) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 26.43 |
| DL | 27.34 |
| Edge | 26.27 |
| FB | 26.36 |
| K | 30.45 |
| LB | 26.53 |
| LS | 32.91 |
| OL | 27.54 |
| P | 29.84 |
| QB | 29.82 |
| RB | 25.55 |
| S | 26.99 |
| ST | 30.73 |
| TE | 26.67 |
| WR | 26.69 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 23 | 3.98 | 1.46 |
| DL | 38 | 6.13 | 2.57 |
| Edge | 18 | 9.81 | 2.51 |
| FB | 12 | 0.49 | 0.34 |
| K | 14 | 0.88 | 0.35 |
| LB | 24 | 3.95 | 1.06 |
| LS | 5 | 0.34 | 0.33 |
| OL | 61 | 6.64 | 2.12 |
| P | 19 | 0.78 | 0.35 |
| QB | 13 | 11.47 | 9.49 |
| RB | 11 | 1.8 | 0.56 |
| S | 20 | 3.43 | 1.33 |
| TE | 8 | 3.26 | 2.51 |
| WR | 30 | 8.38 | 3.43 |
