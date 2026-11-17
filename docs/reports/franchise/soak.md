# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.55 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.31 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 17.70 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.51 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.49 | 1-2.5 | ok |
| ages | Oldest active | 40.60 | 40-43 | ok |
| ages | Players aged 40+ | 2.40 | 1-4 | ok |
| ages | RB mean age | 25.43 | 25-25.8 | ok |
| ages | LS mean age | 30.58 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.14 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.03 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=192) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=178) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=123) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age (n=155) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=321) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=85) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=121) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age (n=146) | 26.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=126) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=209) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 94.20 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.40 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 54.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 7.00 | 2-6 | **watch** |
| churn | All trades a year | 97.40 | 85-110 | ok |
| churn | Free-agent signings a year | 720.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 9.40 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.89 | 60-72 | ok |
| health | Rostered players rated 90+ | 40.00 | 20-80 | ok |
| trend | Mean age change a season | 0.06 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.18 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.15 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.14 | 25.97 | 10.32 | 2.54 | 0 | 39 | 15.31 | 67.49 | 4 | 0 | 87.1 | 5.83 | 0 | 8 | 38 | 3 | 0 (0, 0) |
| 2028 | 25.43 | 26.19 | 11.03 | 2.89 | 0 | 39 | 8.91 | 69.22 | 10 | 0 | 88.79 | 9.65 | 0 | 627 | 95 | 1 | 96 (28.5, 1) |
| 2029 | 25.7 | 26.34 | 11.62 | 3.77 | 0 | 39 | 8.5 | 70.5 | 20 | 0 | 87.87 | 7.93 | 0 | 576 | 71 | 4 | 195 (26, 1) |
| 2030 | 26.04 | 26.66 | 13.97 | 4.25 | 0 | 39 | 8.41 | 71.51 | 29 | 0 | 88.7 | 8.37 | 0 | 629 | 56 | 2 | 238 (25, 1.5) |
| 2031 | 26.21 | 26.91 | 14.86 | 4.13 | 1 | 40 | 8.97 | 71.86 | 34 | 0 | 94.28 | 10.69 | 0 | 610 | 55 | 7 | 270 (26.5, 2) |
| 2032 | 26.37 | 27.11 | 14.86 | 4.83 | 1 | 40 | 8.97 | 72.02 | 35 | 0 | 95.09 | 8.44 | 0 | 679 | 62 | 7 | 305 (27, 3) |
| 2033 | 26.53 | 27.24 | 16.45 | 5.84 | 1 | 42 | 9 | 72.11 | 38 | 0 | 94.7 | 10.51 | 0 | 691 | 63 | 8 | 294 (27, 3) |
| 2034 | 26.6 | 27.39 | 17.16 | 5.19 | 3 | 40 | 9.03 | 72.12 | 41 | 0 | 93.99 | 8.69 | 0 | 747 | 64 | 11 | 337 (28, 4) |
| 2035 | 26.65 | 27.37 | 19.52 | 6.01 | 2 | 41 | 8.88 | 71.75 | 43 | 0 | 94.06 | 9.51 | 0 | 752 | 63 | 10 | 313 (28, 4) |
| 2036 | 26.61 | 27.46 | 20.52 | 5.66 | 5 | 40 | 9.81 | 71.47 | 43 | 0 | 93.17 | 9.87 | 0 | 734 | 55 | 11 | 298 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 37 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 95 | 18 | 0 | 36 | 0 | 1 | 16 |
| 2029 | 69 | 10 | 2 | 36 | 1 | 3 | 24 |
| 2030 | 54 | 10 | 2 | 36 | 0 | 2 | 39 |
| 2031 | 53 | 5 | 2 | 36 | 0 | 7 | 11 |
| 2032 | 57 | 9 | 5 | 36 | 0 | 7 | 14 |
| 2033 | 53 | 6 | 10 | 36 | 0 | 8 | 18 |
| 2034 | 58 | 4 | 6 | 36 | 0 | 11 | 15 |
| 2035 | 56 | 2 | 7 | 36 | 0 | 10 | 16 |
| 2036 | 48 | 2 | 7 | 36 | 0 | 11 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 30 | 6.11 | 5.41 | 3.28 | 5.21 | 6.05 | 83.4 / 28.4 |
| DL | 53 | 12.01 | 10.58 | 5.02 | 9.48 | 11.37 | 92.2 / 29 |
| Edge | 32 | 10.93 | 9.52 | 5.36 | 9.12 | 11.17 | 87.2 / 29.6 |
| FB | 50 | 0.69 | 0.63 | 0.43 | 0.62 | 0.62 | 78.4 / 28.6 |
| K | 56 | 1.3 | 1.04 | 0.39 | 0.92 | 1.37 | 82.6 / 33.6 |
| LB | 45 | 4.87 | 3.95 | 1.82 | 3.25 | 4.94 | 86.6 / 29.4 |
| LS | 43 | 0.48 | 0.47 | 0.38 | 0.47 | 0.36 | 73.4 / 31.4 |
| OL | 58 | 6.75 | 6.17 | 3.24 | 5.58 | 7.82 | 89.4 / 32 |
| P | 75 | 0.96 | 0.88 | 0.34 | 0.79 | 0.97 | 85.4 / 33 |
| QB | 31 | 16.68 | 14.58 | 9.3 | 15.84 | 16.35 | 89.4 / 31.2 |
| RB | 19 | 4.19 | 3.11 | 1.53 | 4.2 | 4.43 | 84 / 27 |
| S | 30 | 4.79 | 4.31 | 2.64 | 4.59 | 5.9 | 86.6 / 29.6 |
| TE | 21 | 4.67 | 3.6 | 1.99 | 4.64 | 4.95 | 89.4 / 29.2 |
| WR | 41 | 11.03 | 9.53 | 4.75 | 10 | 12.11 | 90.8 / 28.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 3 | 10 | 16 |
| 2029 | 3 | 10 | 27 |
| 2030 | 14 | 8 | 30 |
| 2031 | 13 | 13 | 41 |
| 2032 | 20 | 15 | 28 |
| 2033 | 22 | 18 | 36 |
| 2034 | 29 | 13 | 35 |
| 2035 | 36 | 8 | 22 |
| 2036 | 30 | 11 | 29 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 134 | 15.06 | 34 | 100 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 146 | 7.34 | 34 | 108 | 0 | 0 | 0 | 0 | 4 |
| 2030 | 163 | 2.16 | 13 | 145 | 0 | 0 | 0 | 0 | 5 |
| 2031 | 182 | 7.87 | 13 | 165 | 0 | 0 | 0 | 0 | 4 |
| 2032 | 179 | 0.46 | 13 | 162 | 0 | 0 | 0 | 0 | 4 |
| 2033 | 211 | 4.87 | 9 | 194 | 0 | 0 | 0 | 0 | 8 |
| 2034 | 231 | 15.71 | 5 | 210 | 0 | 0 | 0 | 0 | 16 |
| 2035 | 264 | 0 | 14 | 236 | 0 | 0 | 0 | 0 | 14 |
| 2036 | 291 | 11.1 | 7 | 263 | 0 | 0 | 0 | 0 | 21 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.72 | 1.76 | 0.58 | 0.04 | -0.13 | -0.02 | -0.2 | 10.01 | 2.14 | -2.98 | -9.47 | 0 | 84 (1.15) |
| 2029 | 1.28 | 1.57 | 0.55 | 0.03 | -0.12 | -0.02 | -0.2 | 9.89 | 2.4 | -3.2 | -9.61 | 0 | 125 (1.19) |
| 2030 | 1.01 | 1.26 | 0.48 | 0.03 | -0.14 | -0.02 | -0.16 | 9.84 | 2.58 | -2.68 | -10.17 | 0 | 150 (1.21) |
| 2031 | 0.34 | 1.06 | 0.4 | 0.04 | -0.15 | -0.03 | -0.1 | 10.42 | 3.16 | -3.68 | -10.78 | 0 | 170 (1.27) |
| 2032 | 0.16 | 0.93 | 0.36 | 0.04 | -0.17 | -0.04 | -0.1 | 10.41 | 3.72 | -3.58 | -11.41 | 0 | 192 (1.22) |
| 2033 | 0.09 | 0.85 | 0.34 | 0.05 | -0.18 | -0.03 | -0.07 | 10.41 | 4.03 | -3.46 | -11.84 | 0 | 213 (1.23) |
| 2034 | 0.01 | 0.82 | 0.31 | 0.05 | -0.19 | -0.04 | -0.06 | 10.48 | 3.88 | -4.37 | -10.87 | 0 | 221 (1.28) |
| 2035 | -0.37 | 0.85 | 0.33 | 0.05 | -0.25 | -0.07 | -0.07 | 10.25 | 3.7 | -3.66 | -11.5 | 0 | 214 (1.29) |
| 2036 | -0.28 | 0.88 | 0.33 | 0.05 | -0.28 | -0.1 | -0.07 | 11.38 | 3.46 | -3.82 | -12.11 | 0 | 214 (1.27) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 26.07 |
| DL | 26.36 |
| Edge | 25.98 |
| FB | 26.89 |
| K | 27.74 |
| LB | 26.68 |
| LS | 30.29 |
| OL | 26.49 |
| P | 30.03 |
| QB | 28.78 |
| RB | 25.51 |
| S | 26.36 |
| ST | 29.26 |
| TE | 25.99 |
| WR | 26.03 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 5 | 3.48 | 2.99 |
| DL | 16 | 9.97 | 6.77 |
| Edge | 7 | 6.68 | 5.6 |
| FB | 8 | 0.64 | 0.58 |
| K | 9 | 0.62 | 0.47 |
| LB | 12 | 2.51 | 1.82 |
| LS | 8 | 0.46 | 0.43 |
| OL | 8 | 5.39 | 4.91 |
| P | 10 | 0.51 | 0.38 |
| QB | 9 | 13.75 | 9.62 |
| RB | 3 | 2.18 | 2.37 |
| S | 8 | 3.43 | 2.64 |
| TE | 1 | 2.05 | 2.05 |
| WR | 10 | 8.01 | 5.69 |
