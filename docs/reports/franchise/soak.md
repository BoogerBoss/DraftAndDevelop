# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.52 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.32 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 17.37 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.12 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.16 | 1-2.5 | ok |
| ages | Oldest active | 39.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 1.00 | 1-4 | ok |
| ages | RB mean age | 25.45 | 25-25.8 | ok |
| ages | LS mean age | 30.25 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.30 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 3.87 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=179) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=160) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=127) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age (n=138) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=300) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=93) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=120) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=148) | 25.50 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=118) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=192) | 26.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 74.21 | 88-99 | **watch** |
| cap | Mean dead money (% of cap) | 5.72 | 3-12 | ok |
| churn | Trades a year | 11.40 | 15-60 | **watch** |
| churn | Free-agent signings a year | 667.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 10.20 | 1-8 | **watch** |
| health | Mean overall of rostered players | 71.28 | 60-72 | ok |
| health | Rostered players rated 90+ | 38.80 | 20-80 | ok |
| trend | Mean age change a season | 0.06 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.45 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.18 | -0.1-0.1 | **watch** |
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

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 26 |
| DL | 26.69 |
| Edge | 26.13 |
| FB | 26.5 |
| K | 26.83 |
| LB | 26.31 |
| LS | 29.78 |
| OL | 26.44 |
| P | 29.08 |
| QB | 29.03 |
| RB | 25.46 |
| S | 26.32 |
| ST | 28.39 |
| TE | 26.07 |
| WR | 26.13 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 36 | 6.49 | 1.53 |
| DL | 43 | 8.17 | 2.23 |
| Edge | 25 | 6.84 | 1.08 |
| FB | 15 | 0.53 | 0.39 |
| K | 15 | 0.53 | 0.33 |
| LB | 30 | 2.65 | 0.69 |
| LS | 11 | 0.35 | 0.31 |
| OL | 54 | 5.08 | 1.72 |
| P | 13 | 0.78 | 0.34 |
| QB | 27 | 10.97 | 4.05 |
| RB | 17 | 2.08 | 0.49 |
| S | 29 | 3.85 | 0.93 |
| TE | 10 | 2.5 | 1.67 |
| WR | 28 | 7.31 | 1.45 |
