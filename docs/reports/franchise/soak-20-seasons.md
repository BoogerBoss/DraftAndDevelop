# League health over 20 seasons (MG24T done-when run, `--franchise-years 20`, not part of the default regeneration)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.29 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.06 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 15.64 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.32 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.53 | 1-2.5 | ok |
| ages | Oldest active | 39.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.80 | 1-4 | **watch** |
| ages | RB mean age | 25.24 | 25-25.8 | ok |
| ages | LS mean age | 27.24 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.79 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.02 | 4.5-6 | ok |
| peaks | CB median overall peak age (n=530) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age (n=543) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age (n=379) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age (n=441) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=821) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age (n=240) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=322) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=411) | 26.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=357) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age (n=563) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 52.22 | 88-99 | **watch** |
| cap | Mean dead money (% of cap) | 4.11 | 3-12 | ok |
| churn | Trades a year | 11.20 | 15-60 | **watch** |
| churn | Free-agent signings a year | 645.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 10.80 | 1-8 | **watch** |
| health | Mean overall of rostered players | 69.92 | 60-72 | ok |
| health | Rostered players rated 90+ | 43.60 | 20-80 | ok |
| trend | Mean age change a season | 0.06 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.39 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.11 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.14 | 26.04 | 10.32 | 2.36 | 0 | 38 | 15.38 | 67.37 | 3 | 0 | 84.32 | 6.39 | 0 | 0 | 26 | 1 | 0 (0, 0) |
| 2028 | 25.41 | 26.38 | 10.97 | 2.36 | 0 | 38 | 8.69 | 68.74 | 13 | 0 | 75.95 | 5.56 | 0 | 636 | 21 | 3 | 94 (28, 1) |
| 2029 | 25.68 | 26.48 | 11.91 | 3.3 | 0 | 39 | 8.5 | 69.89 | 24 | 0 | 69.22 | 4.25 | 0 | 596 | 10 | 2 | 201 (27, 1) |
| 2030 | 25.96 | 26.67 | 12.97 | 3.83 | 1 | 40 | 8.53 | 70.7 | 26 | 0 | 66.47 | 4.53 | 0 | 628 | 32 | 4 | 282 (27, 1) |
| 2031 | 26.14 | 26.82 | 13.92 | 4.07 | 0 | 39 | 8.94 | 71.29 | 30 | 0 | 69.04 | 5.79 | 0 | 654 | 12 | 8 | 297 (28, 2) |
| 2032 | 26.38 | 27.07 | 14.5 | 4.25 | 1 | 40 | 8.63 | 71.56 | 33 | 0 | 71.35 | 4.03 | 0 | 675 | 9 | 8 | 334 (27, 3) |
| 2033 | 26.44 | 27.21 | 15.15 | 4.6 | 0 | 38 | 9.38 | 71.45 | 37 | 0 | 72.46 | 6.07 | 0 | 640 | 12 | 10 | 337 (28, 4) |
| 2034 | 26.58 | 27.47 | 17.22 | 5.19 | 2 | 42 | 9.38 | 71.42 | 41 | 0 | 75.78 | 5.84 | 0 | 688 | 11 | 14 | 368 (28, 4) |
| 2035 | 26.64 | 27.5 | 19.46 | 5.48 | 0 | 39 | 9.22 | 71.16 | 41 | 0 | 76.57 | 6.08 | 0 | 662 | 14 | 7 | 360 (28, 4.5) |
| 2036 | 26.57 | 27.37 | 20.52 | 6.07 | 2 | 40 | 9.88 | 70.8 | 42 | 0 | 74.87 | 6.57 | 0 | 672 | 11 | 12 | 332 (29, 5) |
| 2037 | 26.47 | 27.32 | 18.75 | 5.96 | 2 | 41 | 10.09 | 70.47 | 37 | 0 | 71.58 | 7.37 | 0 | 730 | 15 | 10 | 415 (28, 4) |
| 2038 | 26.42 | 27.1 | 17.92 | 6.01 | 2 | 40 | 9.78 | 70.29 | 35 | 0 | 67.41 | 7.36 | 0 | 696 | 9 | 10 | 397 (29, 5) |
| 2039 | 26.3 | 27.14 | 15.86 | 5.54 | 1 | 40 | 10.31 | 69.95 | 34 | 0 | 59.29 | 5.55 | 0 | 697 | 14 | 13 | 424 (29, 5) |
| 2040 | 26.31 | 27.06 | 14.74 | 5.31 | 3 | 41 | 10.47 | 70.07 | 33 | 0 | 55.24 | 5.15 | 0 | 652 | 11 | 20 | 387 (29, 5) |
| 2041 | 26.28 | 26.98 | 14.8 | 5.01 | 3 | 41 | 9.81 | 69.75 | 31 | 0 | 53.41 | 4.51 | 0 | 711 | 6 | 14 | 369 (28, 4) |
| 2042 | 26.19 | 26.91 | 13.33 | 4.13 | 0 | 39 | 9.91 | 69.69 | 37 | 0 | 52.33 | 4.05 | 0 | 628 | 11 | 15 | 388 (29, 5) |
| 2043 | 26.23 | 26.88 | 14.56 | 3.54 | 0 | 39 | 9.84 | 69.77 | 45 | 0 | 52.84 | 4.42 | 0 | 650 | 10 | 14 | 369 (29, 5) |
| 2044 | 26.29 | 27.21 | 15.74 | 3.89 | 1 | 40 | 10 | 70.01 | 48 | 0 | 52.96 | 3.82 | 0 | 637 | 6 | 12 | 359 (28, 4) |
| 2045 | 26.34 | 27.16 | 17.39 | 4.36 | 1 | 40 | 9.53 | 70.03 | 47 | 0 | 51.91 | 4.25 | 0 | 651 | 15 | 5 | 384 (29, 5) |
| 2046 | 26.42 | 27.15 | 17.16 | 5.66 | 2 | 40 | 9.66 | 70.12 | 41 | 0 | 51.08 | 4.02 | 0 | 662 | 14 | 8 | 364 (28.5, 4) |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.36 | 1.79 | 0.48 | 0.03 | -0.13 | -0.02 | -0.43 | 9.71 | 1.32 | -2.69 | -8.68 | 0 | 47 (1.11) |
| 2029 | 1.15 | 1.7 | 0.48 | 0.03 | -0.14 | -0.02 | -0.47 | 9.88 | 1.68 | -2.73 | -9.26 | 0 | 69 (1.14) |
| 2030 | 0.81 | 1.52 | 0.45 | 0.02 | -0.15 | -0.02 | -0.42 | 9.94 | 1.52 | -2.31 | -9.75 | 0 | 82 (1.11) |
| 2031 | 0.59 | 1.35 | 0.4 | 0.02 | -0.14 | -0.01 | -0.36 | 10.44 | 2.38 | -3.33 | -10.16 | 0 | 77 (1.18) |
| 2032 | 0.27 | 1.14 | 0.35 | 0.03 | -0.17 | -0.03 | -0.31 | 9.94 | 3.12 | -3.28 | -10.53 | 0 | 86 (1.16) |
| 2033 | -0.1 | 1.04 | 0.33 | 0.03 | -0.18 | -0.03 | -0.27 | 10.79 | 2.55 | -4.3 | -10.06 | 0 | 107 (1.14) |
| 2034 | -0.04 | 1.05 | 0.33 | 0.03 | -0.21 | -0.04 | -0.28 | 10.8 | 2.93 | -3.52 | -11.11 | 0 | 101 (1.21) |
| 2035 | -0.26 | 1.06 | 0.32 | 0.03 | -0.23 | -0.06 | -0.31 | 10.6 | 3.19 | -4.18 | -10.68 | 0 | 100 (1.21) |
| 2036 | -0.36 | 1.05 | 0.32 | 0.03 | -0.28 | -0.09 | -0.28 | 11.39 | 2.79 | -3.58 | -11.72 | 0 | 84 (1.23) |
| 2037 | -0.33 | 1.04 | 0.32 | 0.03 | -0.27 | -0.09 | -0.29 | 11.7 | 3.27 | -4.81 | -11.24 | 0 | 70 (1.2) |
| 2038 | -0.18 | 1.09 | 0.33 | 0.03 | -0.25 | -0.08 | -0.28 | 11.34 | 3.46 | -4.49 | -11.35 | 0 | 93 (1.3) |
| 2039 | -0.34 | 1.13 | 0.36 | 0.03 | -0.22 | -0.08 | -0.28 | 11.8 | 2.43 | -4.51 | -10.99 | 0 | 112 (1.22) |
| 2040 | 0.12 | 1.11 | 0.35 | 0.03 | -0.23 | -0.09 | -0.31 | 11.94 | 2.86 | -4.18 | -11.37 | 0 | 109 (1.2) |
| 2041 | -0.32 | 1.15 | 0.35 | 0.03 | -0.23 | -0.08 | -0.3 | 11.2 | 3.44 | -4.18 | -11.7 | 0 | 101 (1.19) |
| 2042 | -0.06 | 1.21 | 0.35 | 0.03 | -0.19 | -0.05 | -0.3 | 11.21 | 2.58 | -4.5 | -10.39 | 0 | 109 (1.2) |
| 2043 | 0.08 | 1.14 | 0.33 | 0.03 | -0.18 | -0.04 | -0.3 | 11.17 | 2.76 | -3.69 | -11.15 | 0 | 99 (1.25) |
| 2044 | 0.25 | 1.14 | 0.34 | 0.03 | -0.2 | -0.05 | -0.28 | 11.5 | 2.59 | -3.59 | -11.22 | 0 | 105 (1.29) |
| 2045 | 0.01 | 1.1 | 0.33 | 0.03 | -0.2 | -0.04 | -0.28 | 10.9 | 2.57 | -3.39 | -11.01 | 0 | 108 (1.26) |
| 2046 | 0.09 | 1.09 | 0.32 | 0.03 | -0.22 | -0.05 | -0.3 | 11.17 | 2.74 | -3.59 | -11.11 | 0 | 123 (1.26) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.85 |
| DL | 25.82 |
| Edge | 25.86 |
| FB | 25.81 |
| K | 28.85 |
| LB | 25.69 |
| LS | 27.05 |
| OL | 26.69 |
| P | 29.89 |
| QB | 28.1 |
| RB | 25.36 |
| S | 26.06 |
| ST | 28.95 |
| TE | 26.42 |
| WR | 26.51 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 38 | 3.81 | 0.82 |
| DL | 50 | 5.72 | 1.02 |
| Edge | 27 | 10.29 | 1.59 |
| FB | 15 | 0.49 | 0.3 |
| K | 17 | 0.64 | 0.2 |
| LB | 49 | 2.47 | 0.39 |
| LS | 6 | 0.23 | 0.22 |
| OL | 60 | 6.23 | 2.1 |
| P | 18 | 0.52 | 0.24 |
| QB | 27 | 9.56 | 1.71 |
| RB | 16 | 0.95 | 0.3 |
| S | 34 | 2.49 | 0.63 |
| TE | 19 | 4.01 | 1.18 |
| WR | 19 | 5.48 | 1.96 |
