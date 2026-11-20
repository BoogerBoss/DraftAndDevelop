# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.58 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.29 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.33 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.34 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.69 | 1-2.5 | ok |
| ages | Oldest active | 39.40 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.40 | 1-4 | **watch** |
| ages | RB mean age | 25.53 | 25-25.8 | ok |
| ages | LS mean age | 30.43 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 8.50 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 5.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.55 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=82) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=59) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=45) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=69) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=77) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=23) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=72) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=51) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=71) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 85.72 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 33.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.03 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 63.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.20 | 2-6 | ok |
| churn | All trades a year | 103.80 | 85-110 | ok |
| churn | Free-agent signings a year | 687.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.80 | 2-6 | ok |
| owner | GMs fired a year | 3.80 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.16 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.92 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.46 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.95 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.60 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.82 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.56 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.52 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.52 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.86 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.84 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.96 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 40.64 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 0.40 | 1-8 | **watch** |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.35 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.88 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.74 | 10-50 | ok |
| health | Mean overall of rostered players | 70.06 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.90 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.55 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.15 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.85 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.88 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.88 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 1.04 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.07 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 66.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 68.87 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.74 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.55 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.50 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.16 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.90 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.67 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.61 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.22 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.95 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 322.60 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 53.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.78 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.09 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 4.15 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 10.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 14.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.50 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.07 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.01 | 27.33 | 18.81 | 4.01 | 1 | 40 | 13.94 | 69.39 | 14 | 0 | 93.21 | 7.69 | 0 | 0 | 41 | 1 | 0 (0, 0) |
| 2028 | 25.87 | 26.98 | 16.75 | 3.95 | 0 | 38 | 9.03 | 69.64 | 13 | 0 | 93.41 | 8.92 | 0 | 646 | 95 | 2 | 415 (32, 10) |
| 2029 | 26.01 | 26.9 | 16.51 | 4.3 | 0 | 38 | 8.75 | 69.88 | 14 | 0 | 90.32 | 8.12 | 0 | 705 | 76 | 1 | 228 (29, 7) |
| 2030 | 26.13 | 26.85 | 15.27 | 4.72 | 0 | 38 | 8.78 | 70.12 | 12 | 0 | 87.43 | 9.34 | 0 | 663 | 66 | 2 | 269 (27, 4) |
| 2031 | 26.22 | 26.95 | 13.97 | 4.25 | 0 | 39 | 8.56 | 70.15 | 13 | 0 | 88.6 | 8.71 | 0 | 670 | 62 | 2 | 271 (27, 4) |
| 2032 | 26.47 | 27.17 | 12.97 | 4.19 | 0 | 39 | 7.44 | 70.27 | 8 | 0 | 88.69 | 9.82 | 0 | 663 | 65 | 5 | 278 (27, 3) |
| 2033 | 26.6 | 27.27 | 11.73 | 4.19 | 0 | 39 | 8.41 | 70.06 | 7 | 0 | 87.07 | 10.31 | 0 | 694 | 76 | 8 | 279 (28, 4) |
| 2034 | 26.54 | 27.17 | 11.62 | 3.13 | 1 | 40 | 9.13 | 69.94 | 10 | 0 | 84.65 | 9.07 | 0 | 724 | 71 | 8 | 272 (28, 4) |
| 2035 | 26.62 | 27.34 | 13.62 | 2.77 | 0 | 39 | 8.88 | 70.14 | 11 | 0 | 84.24 | 8.5 | 0 | 683 | 67 | 6 | 289 (28, 4) |
| 2036 | 26.65 | 27.49 | 16.69 | 2.42 | 1 | 40 | 8.66 | 69.88 | 12 | 0 | 83.95 | 7.43 | 0 | 672 | 60 | 2 | 294 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 40 | 0 | 1 | 36 | 0 | 1 | 8 |
| 2028 | 92 | 16 | 3 | 36 | 0 | 2 | 9 |
| 2029 | 73 | 13 | 3 | 36 | 0 | 1 | 8 |
| 2030 | 63 | 11 | 3 | 36 | 0 | 2 | 25 |
| 2031 | 57 | 17 | 5 | 36 | 0 | 2 | 19 |
| 2032 | 59 | 13 | 6 | 36 | 1 | 4 | 11 |
| 2033 | 69 | 12 | 7 | 36 | 0 | 8 | 10 |
| 2034 | 67 | 16 | 4 | 36 | 0 | 8 | 5 |
| 2035 | 65 | 14 | 2 | 36 | 0 | 6 | 8 |
| 2036 | 58 | 8 | 2 | 36 | 0 | 2 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 106 | 5.76 | 4.99 | 1.51 | 3.74 | 6.86 | 85 / 29.8 |
| DL | 204 | 6.91 | 6.02 | 1.6 | 3.67 | 7.78 | 84.6 / 29.2 |
| Edge | 96 | 11.35 | 9.37 | 2.06 | 5.78 | 11.17 | 87 / 28.2 |
| FB | 85 | 0.58 | 0.54 | 0.37 | 0.48 | 0.57 | 75.8 / 29.6 |
| K | 79 | 1.4 | 1.05 | 0.31 | 0.6 | 1.3 | 81.6 / 29.8 |
| LB | 199 | 2.5 | 2.13 | 0.39 | 1.19 | 3.19 | 79.6 / 30.2 |
| LS | 36 | 0.44 | 0.43 | 0.36 | 0.42 | 0.34 | 71.4 / 30.8 |
| OL | 295 | 5.89 | 5.22 | 1.24 | 2.98 | 7.01 | 87.4 / 31.8 |
| P | 86 | 0.9 | 0.83 | 0.36 | 0.67 | 0.97 | 85 / 33.8 |
| QB | 139 | 13.53 | 10.77 | 1.82 | 6.36 | 13.8 | 85.6 / 31.6 |
| RB | 50 | 2.99 | 2.38 | 0.91 | 2.2 | 3.41 | 79.8 / 27 |
| S | 102 | 4.31 | 3.36 | 0.84 | 1.92 | 4.36 | 82 / 29.2 |
| TE | 105 | 2.47 | 2.24 | 0.74 | 1.79 | 3.09 | 80.6 / 31.4 |
| WR | 123 | 7.27 | 6.13 | 2.01 | 4.35 | 7.66 | 83.4 / 29.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 13 | 16 |
| 2029 | 11 | 11 | 25 |
| 2030 | 10 | 5 | 8 |
| 2031 | 9 | 11 | 26 |
| 2032 | 9 | 10 | 5 |
| 2033 | 13 | 8 | 17 |
| 2034 | 12 | 6 | 17 |
| 2035 | 9 | 3 | 15 |
| 2036 | 5 | 2 | 18 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 199 | 0 | 46 | 134 | 19 | 0 | 0 | 0 | 0 |
| 2029 | 187 | 49.02 | 27 | 133 | 18 | 0 | 0 | 0 | 9 |
| 2030 | 180 | 9.83 | 13 | 126 | 6 | 0 | 1 | 1 | 33 |
| 2031 | 146 | 0.69 | 17 | 101 | 8 | 0 | 0 | 1 | 19 |
| 2032 | 156 | 1.32 | 13 | 96 | 6 | 2 | 0 | 1 | 38 |
| 2033 | 142 | 0 | 9 | 102 | 4 | 1 | 0 | 3 | 23 |
| 2034 | 139 | 2.49 | 15 | 84 | 10 | 1 | 2 | 1 | 26 |
| 2035 | 161 | 5.51 | 22 | 95 | 12 | 0 | 0 | 3 | 29 |
| 2036 | 170 | 8.31 | 22 | 109 | 6 | 0 | 0 | 0 | 33 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.25 | 0.48 | 0.81 | 0 | -0.27 | -0.04 | 0.34 | 10.47 | 2.92 | -4.34 | -10.12 | 0 | 0 (0) |
| 2029 | 0.24 | 0.52 | 0.87 | 0 | -0.26 | -0.03 | -0.05 | 10.15 | 2.04 | -3.09 | -9.9 | 0 | 0 (0) |
| 2030 | 0.23 | 0.53 | 0.87 | 0 | -0.27 | -0.04 | -0.07 | 10.3 | 2.4 | -3.04 | -10.44 | 0 | 0 (0) |
| 2031 | 0.03 | 0.51 | 0.86 | 0 | -0.26 | -0.03 | 0.05 | 9.9 | 3.46 | -3.98 | -10.48 | 0 | 0 (0) |
| 2032 | 0.12 | 0.52 | 0.83 | 0 | -0.28 | -0.04 | 0 | 8.54 | 4.26 | -3.32 | -10.38 | 0 | 0 (0) |
| 2033 | -0.21 | 0.47 | 0.8 | 0 | -0.29 | -0.05 | -0.02 | 9.76 | 3.4 | -3.41 | -10.88 | 0 | 0 (0) |
| 2034 | -0.12 | 0.45 | 0.79 | 0 | -0.29 | -0.03 | -0.01 | 10.7 | 4.03 | -3.74 | -12.01 | 0 | 0 (0) |
| 2035 | 0.2 | 0.46 | 0.81 | 0 | -0.3 | -0.03 | 0.04 | 10.41 | 3.53 | -3.19 | -11.54 | 0 | 0 (0) |
| 2036 | -0.26 | 0.46 | 0.83 | 0 | -0.32 | -0.04 | 0.01 | 9.92 | 3.74 | -3.94 | -10.91 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.93 |
| DL | 26.82 |
| Edge | 26.13 |
| FB | 26.56 |
| K | 26.64 |
| LB | 25.64 |
| LS | 29.15 |
| OL | 26.84 |
| P | 28.43 |
| QB | 28.6 |
| RB | 25.42 |
| S | 26.37 |
| ST | 28.12 |
| TE | 27.29 |
| WR | 26.87 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 25 | 3.77 | 1.68 |
| DL | 39 | 4.69 | 2.18 |
| Edge | 14 | 4 | 1.84 |
| FB | 12 | 0.51 | 0.44 |
| K | 20 | 1.13 | 0.34 |
| LB | 43 | 1.48 | 0.37 |
| LS | 6 | 0.4 | 0.39 |
| OL | 53 | 4.27 | 1.69 |
| P | 16 | 0.53 | 0.37 |
| QB | 29 | 10.96 | 0.83 |
| RB | 11 | 2.14 | 1.3 |
| S | 13 | 2.85 | 1.84 |
| TE | 25 | 1.97 | 0.87 |
| WR | 26 | 5.43 | 1.93 |
