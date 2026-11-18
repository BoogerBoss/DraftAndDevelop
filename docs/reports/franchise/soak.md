# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.16 | 26.2-26.9 | **watch** |
| ages | Starters' mean age | 26.88 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.23 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 4.52 | 3-6 | ok |
| ages | Share aged 35+ (%) | 2.12 | 1-2.5 | ok |
| ages | Oldest active | 39.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 1.20 | 1-4 | ok |
| ages | RB mean age | 25.34 | 25-25.8 | ok |
| ages | LS mean age | 29.95 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.03 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.13 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=79) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=63) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=47) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=61) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=117) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=32) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=61) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=45) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=70) | 26.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.40 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.53 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.89 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 56.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 6.20 | 2-6 | **watch** |
| churn | All trades a year | 99.00 | 85-110 | ok |
| churn | Free-agent signings a year | 712.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.20 | 2-6 | **watch** |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.31 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.56 | 88-100 | ok |
| health | Mean overall of rostered players | 70.72 | 60-72 | ok |
| health | Rostered players rated 90+ | 29.00 | 20-80 | ok |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.52 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.11 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.8 | 27.03 | 15.92 | 4.13 | 0 | 38 | 14.59 | 69.26 | 27 | 0 | 91.18 | 6.71 | 0 | 11 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.83 | 26.89 | 16.8 | 4.36 | 0 | 38 | 9.72 | 69.76 | 30 | 0 | 93.88 | 9.46 | 0 | 678 | 64 | 2 | 386 (32, 10) |
| 2029 | 25.89 | 26.72 | 17.22 | 5.25 | 0 | 38 | 9.72 | 70.22 | 28 | 0 | 92.24 | 9.38 | 0 | 694 | 81 | 2 | 301 (28, 7) |
| 2030 | 25.98 | 26.73 | 15.86 | 4.83 | 0 | 39 | 9.69 | 70.61 | 30 | 0 | 91.95 | 7.72 | 0 | 690 | 65 | 3 | 308 (27, 4) |
| 2031 | 26.06 | 26.73 | 15.15 | 4.95 | 0 | 39 | 9.69 | 70.92 | 26 | 0 | 93.12 | 8.47 | 0 | 687 | 68 | 4 | 321 (26, 3) |
| 2032 | 26.12 | 26.84 | 13.62 | 5.54 | 1 | 40 | 9.69 | 70.96 | 28 | 0 | 93.66 | 9.68 | 0 | 753 | 63 | 6 | 348 (27, 3) |
| 2033 | 26.08 | 26.93 | 11.79 | 4.78 | 0 | 39 | 10.28 | 70.72 | 30 | 0 | 93.51 | 8.82 | 0 | 732 | 65 | 4 | 362 (27, 3) |
| 2034 | 26.23 | 26.93 | 12.68 | 4.83 | 1 | 40 | 9.91 | 70.83 | 30 | 0 | 94.75 | 8.06 | 0 | 718 | 66 | 7 | 340 (28, 3) |
| 2035 | 26.22 | 26.85 | 13.89 | 4.23 | 1 | 40 | 9.91 | 70.68 | 28 | 2 | 93.26 | 8.61 | 0 | 650 | 63 | 7 | 348 (28, 4) |
| 2036 | 26.15 | 26.85 | 14.15 | 3.24 | 3 | 40 | 10.34 | 70.42 | 29 | 0 | 92.45 | 9.3 | 0 | 708 | 58 | 7 | 340 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 44 | 0 | 1 | 36 | 0 | 2 | 12 |
| 2028 | 61 | 11 | 3 | 36 | 0 | 2 | 11 |
| 2029 | 76 | 10 | 5 | 36 | 0 | 2 | 10 |
| 2030 | 62 | 10 | 3 | 36 | 0 | 3 | 29 |
| 2031 | 61 | 8 | 7 | 36 | 0 | 4 | 17 |
| 2032 | 56 | 14 | 7 | 36 | 0 | 6 | 21 |
| 2033 | 59 | 9 | 6 | 36 | 0 | 4 | 26 |
| 2034 | 61 | 9 | 5 | 36 | 0 | 7 | 13 |
| 2035 | 58 | 8 | 5 | 36 | 0 | 7 | 13 |
| 2036 | 50 | 11 | 8 | 36 | 0 | 7 | 23 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 89 | 8.3 | 6.2 | 1.8 | 3.71 | 8.14 | 87.6 / 28 |
| DL | 134 | 10.47 | 9.12 | 2.16 | 7.16 | 10.82 | 91 / 29.4 |
| Edge | 78 | 9.98 | 8.48 | 2.12 | 5.99 | 10.54 | 85.8 / 29.8 |
| FB | 74 | 0.64 | 0.6 | 0.39 | 0.55 | 0.62 | 78.2 / 29.6 |
| K | 88 | 1.15 | 1.01 | 0.37 | 0.71 | 1.16 | 79.6 / 33.6 |
| LB | 80 | 5.27 | 4.38 | 1.28 | 2.99 | 4.93 | 86.8 / 27.8 |
| LS | 58 | 0.5 | 0.48 | 0.37 | 0.46 | 0.42 | 79.6 / 32.6 |
| OL | 176 | 7.86 | 6.83 | 1.97 | 4.46 | 8.66 | 90.6 / 32 |
| P | 76 | 0.98 | 0.81 | 0.33 | 0.6 | 0.97 | 84.6 / 32.8 |
| QB | 49 | 15.89 | 13.77 | 4.96 | 13.24 | 15.48 | 88.4 / 31.6 |
| RB | 46 | 3.6 | 2.9 | 0.86 | 2.42 | 3.65 | 81 / 26.8 |
| S | 72 | 4.69 | 3.89 | 1.24 | 2.94 | 5.26 | 84.8 / 29.2 |
| TE | 31 | 3.46 | 2.92 | 1.66 | 3.43 | 3.52 | 83.4 / 30 |
| WR | 99 | 9.24 | 8.14 | 2.07 | 6.41 | 9.23 | 86 / 29.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 24 | 14 | 20 |
| 2029 | 17 | 19 | 30 |
| 2030 | 24 | 15 | 22 |
| 2031 | 30 | 11 | 34 |
| 2032 | 26 | 12 | 22 |
| 2033 | 30 | 10 | 25 |
| 2034 | 26 | 11 | 26 |
| 2035 | 29 | 11 | 15 |
| 2036 | 26 | 7 | 22 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 181 | 10.96 | 45 | 117 | 9 | 0 | 4 | 1 | 5 |
| 2029 | 194 | 2.4 | 32 | 110 | 4 | 5 | 4 | 6 | 33 |
| 2030 | 199 | 0 | 11 | 114 | 4 | 2 | 11 | 9 | 48 |
| 2031 | 192 | 0.17 | 11 | 114 | 4 | 3 | 10 | 10 | 40 |
| 2032 | 163 | 18.04 | 10 | 90 | 2 | 5 | 7 | 9 | 40 |
| 2033 | 165 | 5.19 | 4 | 101 | 1 | 5 | 8 | 9 | 37 |
| 2034 | 145 | 13.83 | 7 | 88 | 1 | 5 | 6 | 3 | 35 |
| 2035 | 165 | 7.93 | 7 | 100 | 2 | 2 | 3 | 8 | 43 |
| 2036 | 159 | 7.7 | 7 | 91 | 5 | 2 | 5 | 6 | 43 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.5 | 1.43 | 0.5 | 0.05 | -0.21 | -0.05 | -0.15 | 10.78 | 2.55 | -4.85 | -9.55 | 0 | 132 (1.73) |
| 2029 | 0.46 | 1.26 | 0.46 | 0.05 | -0.19 | -0.04 | -0.17 | 11.14 | 2.18 | -4.02 | -10.2 | 0 | 219 (1.67) |
| 2030 | 0.39 | 1.1 | 0.43 | 0.05 | -0.17 | -0.04 | -0.13 | 11.11 | 2.21 | -3.06 | -11.11 | 0 | 267 (1.9) |
| 2031 | 0.31 | 1 | 0.38 | 0.05 | -0.19 | -0.04 | -0.1 | 11.2 | 2.79 | -3.5 | -11.27 | 0 | 321 (1.94) |
| 2032 | 0.04 | 0.95 | 0.35 | 0.05 | -0.17 | -0.05 | -0.08 | 11.13 | 2.69 | -4.34 | -10.48 | 0 | 357 (1.97) |
| 2033 | -0.24 | 0.9 | 0.33 | 0.05 | -0.16 | -0.04 | -0.06 | 11.75 | 2.75 | -3.91 | -11.85 | 0 | 362 (2.01) |
| 2034 | 0.11 | 0.88 | 0.32 | 0.06 | -0.19 | -0.05 | -0.08 | 11.36 | 2.53 | -3.25 | -11.47 | 0 | 405 (2.03) |
| 2035 | -0.15 | 0.89 | 0.32 | 0.05 | -0.2 | -0.07 | -0.11 | 11.47 | 2.74 | -3.68 | -12.33 | 0.76 | 395 (2.15) |
| 2036 | -0.26 | 0.93 | 0.32 | 0.06 | -0.19 | -0.06 | -0.07 | 11.92 | 3.02 | -4 | -11.43 | -0.75 | 415 (2.11) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.64 |
| DL | 25.99 |
| Edge | 25.75 |
| FB | 25.91 |
| K | 27.25 |
| LB | 26.22 |
| LS | 29.07 |
| OL | 26.08 |
| P | 29.15 |
| QB | 27.76 |
| RB | 25.39 |
| S | 25.86 |
| ST | 28.42 |
| TE | 25.9 |
| WR | 25.65 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 21 | 4.85 | 1.8 |
| DL | 27 | 6.59 | 2.56 |
| Edge | 15 | 6.2 | 2.75 |
| FB | 17 | 0.6 | 0.46 |
| K | 20 | 0.74 | 0.39 |
| LB | 15 | 3.7 | 1.74 |
| LS | 12 | 0.45 | 0.4 |
| OL | 28 | 6.26 | 2.05 |
| P | 12 | 0.58 | 0.39 |
| QB | 9 | 13.37 | 6.41 |
| RB | 12 | 1.56 | 0.58 |
| S | 12 | 2.51 | 0.8 |
| TE | 7 | 3.23 | 3.05 |
| WR | 18 | 7.91 | 1.91 |
