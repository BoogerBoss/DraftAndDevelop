# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.60 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.39 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 18.03 | 14-19 | ok |
| ages | Share aged 33+ (%) | 5.54 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.52 | 1-2.5 | **watch** |
| ages | Oldest active | 39.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 1.60 | 1-4 | ok |
| ages | RB mean age | 25.55 | 25-25.8 | ok |
| ages | LS mean age | 31.40 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.15 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.08 | 4.5-6 | **watch** |
| peaks | CB median overall peak age (n=198) | 25.00 | 26-27 | **watch** |
| peaks | DL median overall peak age (n=165) | 26.00 | 27-29 | **watch** |
| peaks | Edge median overall peak age (n=131) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age (n=146) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age (n=320) | 26.00 | 27-29 | **watch** |
| peaks | QB median overall peak age (n=91) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age (n=120) | 24.00 | 25-26 | **watch** |
| peaks | S median overall peak age (n=141) | 25.00 | 27-28 | **watch** |
| peaks | TE median overall peak age (n=130) | 26.00 | 27-29 | **watch** |
| peaks | WR median overall peak age (n=207) | 25.00 | 26-27 | **watch** |
| rosters | Teams short of 53 at week 1 | 0.20 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 80.18 | 88-99 | **watch** |
| cap | Mean dead money (% of cap) | 7.94 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 61.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.40 | 2-6 | ok |
| churn | All trades a year | 100.60 | 85-110 | ok |
| churn | Free-agent signings a year | 680.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 7.80 | 2-6 | **watch** |
| health | Mean overall of rostered players | 72.08 | 60-72 | **watch** |
| health | Rostered players rated 90+ | 48.00 | 20-80 | ok |
| trend | Mean age change a season | 0.06 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.34 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.23 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.16 | 26 | 10.61 | 2.59 | 0 | 38 | 15.16 | 67.56 | 4 | 0 | 85.51 | 5.7 | 0 | 0 | 46 | 2 | 0 (0, 0) |
| 2028 | 25.43 | 26.35 | 10.85 | 2.42 | 0 | 38 | 8.44 | 69.27 | 13 | 0 | 78.31 | 7.41 | 0 | 615 | 98 | 1 | 95 (29, 1) |
| 2029 | 25.74 | 26.38 | 12.09 | 3.01 | 0 | 39 | 8.28 | 70.65 | 23 | 0 | 72.6 | 5.58 | 0 | 555 | 72 | 1 | 193 (25, 1) |
| 2030 | 26.02 | 26.69 | 13.68 | 3.77 | 2 | 40 | 8.59 | 71.56 | 31 | 0 | 71.36 | 6.09 | 0 | 583 | 68 | 1 | 213 (25, 2) |
| 2031 | 26.22 | 26.8 | 14.5 | 4.48 | 1 | 40 | 8.66 | 72.11 | 34 | 0 | 74.43 | 6.91 | 0 | 641 | 64 | 4 | 264 (26, 2) |
| 2032 | 26.44 | 27.05 | 14.74 | 4.72 | 0 | 39 | 8.38 | 72.4 | 40 | 0 | 76.95 | 6.86 | 0 | 669 | 71 | 2 | 279 (27, 3) |
| 2033 | 26.52 | 27.36 | 15.75 | 5.07 | 0 | 39 | 9.19 | 72.38 | 47 | 1 | 81.04 | 8.57 | 0 | 676 | 60 | 6 | 292 (27, 3) |
| 2034 | 26.66 | 27.58 | 18.46 | 5.84 | 0 | 39 | 9.31 | 72.17 | 50 | 0 | 82.19 | 7.26 | 0 | 657 | 68 | 10 | 326 (28, 3) |
| 2035 | 26.79 | 27.54 | 21.11 | 6.31 | 1 | 40 | 8.97 | 72.04 | 53 | 0 | 80.72 | 7.4 | 0 | 684 | 63 | 9 | 344 (28, 3) |
| 2036 | 26.59 | 27.4 | 20.11 | 5.78 | 7 | 41 | 9.88 | 71.41 | 50 | 0 | 80.01 | 9.63 | 0 | 718 | 61 | 12 | 313 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 45 | 0 | 1 | 36 | 0 | 2 | 15 |
| 2028 | 98 | 19 | 0 | 36 | 0 | 1 | 18 |
| 2029 | 71 | 17 | 1 | 36 | 1 | 0 | 27 |
| 2030 | 66 | 13 | 2 | 36 | 0 | 1 | 46 |
| 2031 | 60 | 15 | 4 | 36 | 0 | 4 | 25 |
| 2032 | 70 | 13 | 1 | 36 | 0 | 2 | 20 |
| 2033 | 57 | 12 | 3 | 36 | 0 | 6 | 23 |
| 2034 | 62 | 9 | 6 | 36 | 0 | 10 | 18 |
| 2035 | 61 | 6 | 2 | 36 | 0 | 9 | 17 |
| 2036 | 56 | 6 | 5 | 36 | 0 | 12 | 22 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 101 | 7 | 5.93 | 1.88 | 4.34 | 6.48 | 85.8 / 28.6 |
| DL | 162 | 8.28 | 7.3 | 2.38 | 5.61 | 8.23 | 90.4 / 28.4 |
| Edge | 93 | 10.04 | 8.15 | 2.05 | 5.35 | 10.29 | 88.6 / 31 |
| FB | 60 | 0.69 | 0.61 | 0.36 | 0.53 | 0.66 | 79.6 / 29.8 |
| K | 71 | 1 | 0.85 | 0.29 | 0.68 | 1.53 | 88.6 / 33.4 |
| LB | 76 | 3.04 | 2.82 | 1.53 | 2.61 | 3.43 | 82 / 28.8 |
| LS | 39 | 0.38 | 0.37 | 0.32 | 0.37 | 0.32 | 72 / 28.8 |
| OL | 181 | 6.52 | 5.99 | 2.21 | 4.58 | 7.62 | 91 / 32 |
| P | 64 | 0.94 | 0.8 | 0.31 | 0.64 | 1.03 | 90 / 29.8 |
| QB | 72 | 12.68 | 11.03 | 4.78 | 8.64 | 17.17 | 92.8 / 32.6 |
| RB | 50 | 2.55 | 2.2 | 0.89 | 1.99 | 2.93 | 81.4 / 29.2 |
| S | 102 | 4.16 | 3.66 | 1.02 | 2.82 | 4.65 | 86.2 / 29.6 |
| TE | 32 | 3.85 | 3.28 | 1.68 | 3.44 | 4.37 | 86.8 / 30.8 |
| WR | 111 | 10.79 | 9.3 | 3.2 | 6.19 | 11.07 | 91 / 29.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 2 | 5 | 26 |
| 2029 | 6 | 10 | 14 |
| 2030 | 15 | 15 | 21 |
| 2031 | 21 | 12 | 44 |
| 2032 | 25 | 14 | 28 |
| 2033 | 25 | 18 | 37 |
| 2034 | 35 | 16 | 23 |
| 2035 | 41 | 13 | 18 |
| 2036 | 34 | 20 | 18 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 119 | 0 | 32 | 86 | 0 | 0 | 0 | 0 | 1 |
| 2029 | 142 | 7.25 | 33 | 107 | 0 | 0 | 0 | 0 | 2 |
| 2030 | 164 | 6.25 | 15 | 137 | 0 | 0 | 0 | 0 | 12 |
| 2031 | 191 | 6.79 | 21 | 159 | 0 | 0 | 0 | 0 | 11 |
| 2032 | 181 | 1.42 | 19 | 151 | 0 | 0 | 0 | 0 | 11 |
| 2033 | 213 | 35.09 | 17 | 181 | 0 | 0 | 0 | 0 | 15 |
| 2034 | 232 | 8.24 | 11 | 205 | 0 | 0 | 0 | 0 | 16 |
| 2035 | 264 | 26.07 | 12 | 233 | 0 | 0 | 0 | 0 | 19 |
| 2036 | 275 | 8.64 | 15 | 246 | 0 | 0 | 0 | 0 | 14 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 1.72 | 1.7 | 0.57 | 0.04 | -0.13 | -0.02 | -0.21 | 9.48 | 2.58 | -2.91 | -9.39 | 0 | 88 (1.14) |
| 2029 | 1.38 | 1.55 | 0.54 | 0.04 | -0.14 | -0.03 | -0.23 | 9.69 | 1.96 | -2.65 | -9.36 | 0 | 130 (1.15) |
| 2030 | 0.91 | 1.28 | 0.49 | 0.03 | -0.15 | -0.03 | -0.17 | 10.07 | 1.94 | -2.49 | -10.06 | 0 | 156 (1.18) |
| 2031 | 0.55 | 1.1 | 0.42 | 0.04 | -0.14 | -0.02 | -0.1 | 10.16 | 3.01 | -3.13 | -10.78 | 0 | 173 (1.17) |
| 2032 | 0.29 | 0.98 | 0.36 | 0.05 | -0.15 | -0.02 | -0.13 | 9.77 | 3.2 | -3.23 | -10.53 | 0 | 208 (1.21) |
| 2033 | -0.02 | 0.84 | 0.34 | 0.06 | -0.17 | -0.03 | -0.07 | 10.69 | 3.27 | -3.55 | -11.45 | 0.04 | 251 (1.19) |
| 2034 | -0.21 | 0.82 | 0.31 | 0.05 | -0.21 | -0.05 | -0.08 | 10.74 | 3.83 | -3.31 | -12.28 | -0.04 | 241 (1.26) |
| 2035 | -0.13 | 0.83 | 0.32 | 0.05 | -0.26 | -0.07 | -0.08 | 10.35 | 4.41 | -4.03 | -11.66 | 0 | 261 (1.28) |
| 2036 | -0.63 | 0.88 | 0.32 | 0.05 | -0.27 | -0.08 | -0.1 | 11.47 | 3.53 | -4.97 | -11.46 | 0 | 215 (1.29) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 26.13 |
| DL | 26.38 |
| Edge | 26.17 |
| FB | 26.37 |
| K | 27.93 |
| LB | 26.6 |
| LS | 31.32 |
| OL | 26.36 |
| P | 30.03 |
| QB | 28.88 |
| RB | 25.7 |
| S | 26.17 |
| ST | 29.53 |
| TE | 26.04 |
| WR | 25.78 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 26 | 6.41 | 2.33 |
| DL | 28 | 6.23 | 2.9 |
| Edge | 14 | 6.49 | 2.14 |
| FB | 12 | 0.54 | 0.45 |
| K | 14 | 0.47 | 0.28 |
| LB | 20 | 2.63 | 1.67 |
| LS | 7 | 0.33 | 0.32 |
| OL | 35 | 5.49 | 2.9 |
| P | 10 | 0.59 | 0.41 |
| QB | 12 | 9.65 | 6.13 |
| RB | 10 | 1.67 | 0.87 |
| S | 14 | 2.32 | 0.84 |
| TE | 6 | 2.81 | 2.56 |
| WR | 26 | 8.46 | 3.62 |
