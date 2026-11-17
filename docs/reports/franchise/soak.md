# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.42 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.22 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.31 | 14-19 | ok |
| ages | Share aged 33+ (%) | 4.83 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.24 | 1-2.5 | ok |
| ages | Oldest active | 40.60 | 40-43 | ok |
| ages | Players aged 40+ | 2.00 | 1-4 | ok |
| ages | RB mean age | 25.36 | 25-25.8 | ok |
| ages | LS mean age | 29.62 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.55 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.00 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=197) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=181) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=136) | 25.00 | 26-28 | **watch** |
| peaks | LB median overall peak age (n=149) | 25.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=340) | 25.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=81) | 28.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=127) | 24.00 | 25-26 | **watch** |
| peaks | S median overall peak age (n=151) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=125) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=219) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.42 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.65 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 56.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.80 | 2-6 | ok |
| churn | All trades a year | 98.00 | 85-110 | ok |
| churn | Free-agent signings a year | 680.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 9.80 | 2-6 | **watch** |
| health | Mean overall of rostered players | 71.58 | 60-72 | ok |
| health | Rostered players rated 90+ | 37.40 | 20-80 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.14 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.22 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.16 | 25.98 | 10.44 | 2.54 | 0 | 39 | 15.16 | 67.52 | 4 | 0 | 87.27 | 5.87 | 0 | 8 | 36 | 3 | 0 (0, 0) |
| 2028 | 25.4 | 26.21 | 11.03 | 2.48 | 0 | 39 | 8.97 | 69.29 | 14 | 0 | 88.74 | 7.8 | 0 | 648 | 79 | 2 | 102 (28, 1) |
| 2029 | 25.68 | 26.4 | 11.73 | 3.42 | 0 | 39 | 8.81 | 70.72 | 20 | 0 | 85.54 | 7.01 | 0 | 612 | 73 | 3 | 191 (26, 1) |
| 2030 | 25.99 | 26.63 | 13.56 | 4.13 | 1 | 40 | 8.34 | 71.54 | 25 | 0 | 88.49 | 7.66 | 0 | 591 | 74 | 3 | 229 (25, 1) |
| 2031 | 26.13 | 26.78 | 13.56 | 4.48 | 4 | 40 | 9.53 | 71.79 | 31 | 0 | 91.99 | 9.33 | 0 | 616 | 65 | 10 | 277 (26, 2) |
| 2032 | 26.29 | 26.98 | 13.24 | 4.61 | 3 | 41 | 8.94 | 71.9 | 35 | 1 | 93.44 | 12.18 | 0 | 621 | 55 | 5 | 312 (27, 3) |
| 2033 | 26.43 | 27.19 | 14.92 | 4.89 | 1 | 41 | 9.25 | 71.93 | 36 | 0 | 92.8 | 9.14 | 0 | 653 | 60 | 11 | 306 (27, 3) |
| 2034 | 26.44 | 27.18 | 15.92 | 4.54 | 1 | 40 | 9.69 | 71.58 | 36 | 0 | 92.18 | 10.55 | 0 | 752 | 69 | 13 | 297 (27, 3) |
| 2035 | 26.51 | 27.35 | 18.38 | 4.73 | 1 | 41 | 9.41 | 71.42 | 42 | 1 | 92.96 | 10 | 0 | 667 | 68 | 9 | 321 (28, 4) |
| 2036 | 26.45 | 27.38 | 19.1 | 5.37 | 4 | 40 | 10.44 | 71.07 | 38 | 0 | 90.7 | 11.4 | 0 | 707 | 58 | 11 | 320 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 35 | 0 | 1 | 36 | 0 | 3 | 14 |
| 2028 | 79 | 16 | 0 | 36 | 0 | 2 | 15 |
| 2029 | 72 | 11 | 1 | 36 | 0 | 3 | 23 |
| 2030 | 71 | 9 | 3 | 36 | 0 | 3 | 39 |
| 2031 | 58 | 11 | 7 | 36 | 1 | 9 | 9 |
| 2032 | 49 | 4 | 6 | 36 | 1 | 4 | 16 |
| 2033 | 55 | 12 | 5 | 36 | 0 | 11 | 25 |
| 2034 | 63 | 5 | 6 | 36 | 0 | 13 | 16 |
| 2035 | 61 | 4 | 7 | 36 | 0 | 9 | 24 |
| 2036 | 53 | 4 | 5 | 36 | 0 | 11 | 15 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 43 | 8.31 | 6.83 | 3.33 | 5.8 | 7.28 | 86 / 28.4 |
| DL | 75 | 9.84 | 9.14 | 4.59 | 8.37 | 9.76 | 89.4 / 29.6 |
| Edge | 31 | 12.71 | 10.71 | 6.77 | 10.38 | 13.15 | 90.2 / 28.8 |
| FB | 39 | 0.67 | 0.6 | 0.46 | 0.55 | 0.54 | 75 / 27.6 |
| K | 67 | 1.34 | 1.08 | 0.37 | 0.88 | 1.3 | 82.2 / 33.8 |
| LB | 43 | 4.02 | 3.39 | 1.94 | 3.17 | 3.66 | 82.4 / 27.2 |
| LS | 42 | 0.48 | 0.46 | 0.38 | 0.45 | 0.41 | 79.4 / 32.6 |
| OL | 61 | 7.38 | 6.6 | 3.56 | 6.1 | 8.67 | 91.4 / 32.4 |
| P | 66 | 1 | 0.86 | 0.37 | 0.72 | 1.06 | 87.4 / 32.6 |
| QB | 21 | 15.44 | 12.78 | 9.25 | 15.48 | 15.48 | 88 / 30 |
| RB | 25 | 4.14 | 3.21 | 1.37 | 2.87 | 4.71 | 84.8 / 27.2 |
| S | 31 | 4.54 | 3.79 | 1.98 | 3.44 | 5.26 | 85.2 / 31.4 |
| TE | 11 | 3.88 | 3.07 | 3.29 | 3.89 | 3.97 | 84.8 / 27.8 |
| WR | 38 | 10.68 | 9.25 | 4.56 | 8.89 | 12.11 | 91 / 29.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 2 | 12 | 21 |
| 2029 | 7 | 15 | 25 |
| 2030 | 15 | 12 | 23 |
| 2031 | 14 | 14 | 34 |
| 2032 | 14 | 15 | 25 |
| 2033 | 23 | 13 | 33 |
| 2034 | 31 | 11 | 30 |
| 2035 | 25 | 9 | 23 |
| 2036 | 26 | 8 | 30 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 132 | 0.12 | 36 | 96 | 0 | 0 | 0 | 0 | 0 |
| 2029 | 142 | 11.88 | 28 | 112 | 0 | 0 | 0 | 0 | 2 |
| 2030 | 173 | 6.76 | 16 | 151 | 0 | 0 | 0 | 0 | 6 |
| 2031 | 184 | 10.2 | 15 | 157 | 0 | 0 | 0 | 0 | 12 |
| 2032 | 171 | 5.8 | 10 | 147 | 0 | 0 | 0 | 0 | 14 |
| 2033 | 209 | 25.16 | 10 | 180 | 0 | 0 | 0 | 0 | 19 |
| 2034 | 250 | 22.79 | 10 | 217 | 0 | 0 | 0 | 0 | 23 |
| 2035 | 273 | 8.23 | 6 | 233 | 0 | 0 | 0 | 0 | 34 |
| 2036 | 265 | 8.93 | 11 | 229 | 0 | 0 | 0 | 0 | 25 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.77 | 2 | 0.64 | 0.04 | -0.13 | -0.02 | -0.32 | 10.02 | 2.49 | -3.18 | -9.78 | 0 | 133 (1.47) |
| 2029 | 1.43 | 1.62 | 0.57 | 0.04 | -0.13 | -0.02 | -0.24 | 10.22 | 2.46 | -2.58 | -10.49 | 0 | 202 (1.71) |
| 2030 | 0.82 | 1.28 | 0.47 | 0.04 | -0.15 | -0.03 | -0.18 | 9.76 | 2.62 | -2.82 | -10.18 | 0 | 254 (1.83) |
| 2031 | 0.25 | 1.07 | 0.39 | 0.05 | -0.13 | -0.03 | -0.12 | 11.05 | 3.18 | -3.48 | -11.73 | 0 | 314 (1.9) |
| 2032 | 0.11 | 0.95 | 0.34 | 0.06 | -0.14 | -0.03 | -0.13 | 10.37 | 4.18 | -3.78 | -11.89 | 0.17 | 372 (1.98) |
| 2033 | 0.04 | 0.86 | 0.33 | 0.05 | -0.16 | -0.03 | -0.1 | 10.69 | 3.78 | -2.93 | -12.29 | -0.17 | 394 (1.96) |
| 2034 | -0.35 | 0.8 | 0.3 | 0.06 | -0.16 | -0.05 | -0.09 | 11.1 | 4.17 | -2.94 | -13.52 | 0 | 412 (2.1) |
| 2035 | -0.17 | 0.85 | 0.3 | 0.05 | -0.19 | -0.08 | -0.1 | 10.86 | 4.5 | -3.84 | -12.68 | 0.17 | 404 (2.09) |
| 2036 | -0.35 | 0.85 | 0.3 | 0.06 | -0.21 | -0.09 | -0.07 | 12.05 | 3.66 | -4.07 | -12.67 | -0.17 | 411 (2.11) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.81 |
| DL | 26.33 |
| Edge | 25.74 |
| FB | 26.11 |
| K | 27.85 |
| LB | 26.22 |
| LS | 29.04 |
| OL | 26.54 |
| P | 29.46 |
| QB | 28.76 |
| RB | 25.44 |
| S | 26.2 |
| ST | 28.73 |
| TE | 25.99 |
| WR | 25.99 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 12 | 6.16 | 3.38 |
| DL | 21 | 8.13 | 3.87 |
| Edge | 6 | 5.86 | 4.99 |
| FB | 12 | 0.58 | 0.5 |
| K | 13 | 0.74 | 0.4 |
| LB | 16 | 3.96 | 2.02 |
| LS | 6 | 0.39 | 0.4 |
| OL | 15 | 6 | 4.19 |
| P | 10 | 0.52 | 0.44 |
| QB | 8 | 13.87 | 10.1 |
| RB | 5 | 2 | 2.05 |
| S | 12 | 3.06 | 2.48 |
| TE | 4 | 2.53 | 2.62 |
| WR | 7 | 6.02 | 5.29 |
