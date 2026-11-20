# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.60 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.31 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.60 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.31 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.69 | 1-2.5 | ok |
| ages | Oldest active | 39.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.60 | 1-4 | **watch** |
| ages | RB mean age | 25.44 | 25-25.8 | ok |
| ages | LS mean age | 31.01 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 8.39 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 5.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.57 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=81) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=50) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=70) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=81) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=27) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=82) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=63) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=47) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=73) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 85.89 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 33.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.88 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 58.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.80 | 2-6 | ok |
| churn | All trades a year | 97.80 | 85-110 | ok |
| churn | Free-agent signings a year | 695.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.00 | 2-6 | ok |
| owner | GMs fired a year | 3.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.31 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.60 | 10-40 | ok |
| practice | Out of shape at camp, a team | 3.07 | 1-3 | **watch** |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.84 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.70 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.94 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.50 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.76 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.84 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.80 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 21.00 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.62 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.65 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.77 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.12 | 10-50 | ok |
| health | Mean overall of rostered players | 70.13 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.55 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.40 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.30 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.00 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -2.44 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.88 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.28 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.11 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 66.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.30 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.03 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.64 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.12 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.00 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.77 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.70 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.32 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.97 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 310.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 13.09 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.20 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.51 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 14.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.45 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.12 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.99 | 27.33 | 18.51 | 3.89 | 1 | 40 | 13.88 | 69.37 | 15 | 0 | 93.12 | 7.74 | 0 | 0 | 40 | 1 | 0 (0, 0) |
| 2028 | 25.94 | 26.99 | 17.28 | 4.36 | 0 | 39 | 9 | 69.73 | 15 | 0 | 92.44 | 7.56 | 0 | 722 | 93 | 3 | 413 (32, 10) |
| 2029 | 25.96 | 26.88 | 15.74 | 4.07 | 0 | 38 | 9.03 | 69.78 | 16 | 0 | 91.34 | 7.67 | 0 | 713 | 81 | 1 | 237 (29, 7) |
| 2030 | 26.03 | 26.57 | 14.27 | 4.36 | 0 | 38 | 8.91 | 69.96 | 16 | 0 | 85.77 | 8.65 | 0 | 684 | 68 | 3 | 241 (27, 5) |
| 2031 | 26.22 | 26.84 | 13.62 | 4.78 | 0 | 39 | 8.25 | 70.13 | 12 | 0 | 85.82 | 8.83 | 0 | 690 | 62 | 4 | 277 (27, 4) |
| 2032 | 26.48 | 27.11 | 12.91 | 4.42 | 1 | 40 | 7.88 | 70.34 | 11 | 0 | 88.59 | 8.65 | 0 | 687 | 71 | 4 | 296 (27, 3) |
| 2033 | 26.6 | 27.17 | 11.56 | 3.66 | 1 | 41 | 7.69 | 70.28 | 6 | 0 | 87.65 | 10.59 | 0 | 741 | 74 | 7 | 298 (28, 4) |
| 2034 | 26.66 | 27.32 | 12.74 | 3.24 | 0 | 39 | 9.09 | 70.11 | 11 | 0 | 85.77 | 8.69 | 0 | 718 | 59 | 5 | 270 (28, 4) |
| 2035 | 26.6 | 27.41 | 13.62 | 2.54 | 0 | 39 | 8.78 | 70.09 | 13 | 0 | 84.27 | 8.51 | 0 | 656 | 53 | 3 | 288 (28, 5) |
| 2036 | 26.68 | 27.52 | 17.16 | 2.71 | 1 | 40 | 8.5 | 69.82 | 12 | 0 | 83.15 | 7.98 | 0 | 673 | 52 | 1 | 277 (29, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 39 | 0 | 1 | 36 | 0 | 1 | 9 |
| 2028 | 90 | 17 | 3 | 36 | 0 | 3 | 11 |
| 2029 | 80 | 14 | 1 | 36 | 0 | 1 | 9 |
| 2030 | 67 | 15 | 1 | 36 | 0 | 3 | 24 |
| 2031 | 60 | 11 | 2 | 36 | 0 | 4 | 19 |
| 2032 | 67 | 13 | 4 | 36 | 1 | 3 | 7 |
| 2033 | 69 | 16 | 5 | 36 | 0 | 7 | 13 |
| 2034 | 56 | 13 | 3 | 36 | 0 | 5 | 6 |
| 2035 | 48 | 18 | 5 | 36 | 0 | 3 | 5 |
| 2036 | 50 | 13 | 2 | 36 | 0 | 1 | 8 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 97 | 6.24 | 5.18 | 1.63 | 3.51 | 7.28 | 86 / 27.8 |
| DL | 246 | 6.34 | 5.69 | 1.41 | 3.35 | 6.42 | 82 / 30 |
| Edge | 78 | 8.74 | 7.39 | 2.6 | 5.7 | 9.32 | 84.2 / 31.2 |
| FB | 81 | 0.58 | 0.54 | 0.37 | 0.49 | 0.57 | 76.2 / 28 |
| K | 83 | 1.36 | 1.22 | 0.33 | 0.79 | 1.37 | 83 / 33.6 |
| LB | 198 | 2.72 | 2.21 | 0.4 | 1.12 | 2.76 | 78.2 / 29.2 |
| LS | 45 | 0.48 | 0.46 | 0.37 | 0.44 | 0.36 | 73 / 31.8 |
| OL | 289 | 6.15 | 5.48 | 1.21 | 3.11 | 6.62 | 85.8 / 30 |
| P | 112 | 0.91 | 0.84 | 0.33 | 0.65 | 0.97 | 84.8 / 33.8 |
| QB | 134 | 10.58 | 8.35 | 0.58 | 5.19 | 11.43 | 83 / 31.6 |
| RB | 60 | 3.24 | 2.57 | 0.75 | 2.07 | 3.17 | 79.2 / 26.8 |
| S | 110 | 3.19 | 2.67 | 0.93 | 2 | 3.27 | 78.4 / 30.2 |
| TE | 115 | 3.19 | 2.81 | 0.68 | 2.02 | 3.74 | 83.8 / 30 |
| WR | 122 | 9.13 | 7.44 | 2.02 | 4.58 | 9.78 | 87.2 / 28.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 14 | 15 |
| 2029 | 15 | 13 | 20 |
| 2030 | 13 | 7 | 9 |
| 2031 | 16 | 9 | 20 |
| 2032 | 15 | 9 | 15 |
| 2033 | 13 | 4 | 14 |
| 2034 | 11 | 2 | 16 |
| 2035 | 6 | 3 | 16 |
| 2036 | 5 | 4 | 16 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 207 | 12.66 | 45 | 159 | 2 | 0 | 0 | 0 | 1 |
| 2029 | 186 | 3.98 | 25 | 116 | 9 | 0 | 1 | 0 | 35 |
| 2030 | 175 | 0.29 | 18 | 120 | 6 | 0 | 1 | 0 | 30 |
| 2031 | 147 | 0 | 14 | 108 | 9 | 0 | 1 | 0 | 15 |
| 2032 | 150 | 1.21 | 16 | 94 | 3 | 3 | 4 | 4 | 26 |
| 2033 | 147 | 0.13 | 12 | 99 | 6 | 1 | 2 | 2 | 25 |
| 2034 | 124 | 3.65 | 9 | 79 | 8 | 1 | 2 | 2 | 23 |
| 2035 | 155 | 14.31 | 19 | 94 | 8 | 0 | 1 | 2 | 31 |
| 2036 | 155 | 11.51 | 32 | 93 | 3 | 0 | 0 | 5 | 22 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.37 | 0.47 | 0.81 | 0 | -0.29 | -0.05 | 0.34 | 10.45 | 2.78 | -3.87 | -10.27 | 0 | 0 (0) |
| 2029 | 0.05 | 0.52 | 0.87 | 0 | -0.26 | -0.04 | -0.05 | 10.42 | 2.08 | -3.18 | -10.32 | 0 | 0 (0) |
| 2030 | 0.17 | 0.53 | 0.89 | 0 | -0.24 | -0.03 | -0.05 | 10.41 | 2.94 | -3.45 | -10.83 | 0 | 0 (0) |
| 2031 | 0.17 | 0.51 | 0.89 | 0 | -0.24 | -0.03 | 0.03 | 9.53 | 3.14 | -3.21 | -10.46 | 0 | 0 (0) |
| 2032 | 0.21 | 0.52 | 0.84 | 0 | -0.27 | -0.04 | 0.03 | 9.07 | 4.06 | -3.9 | -10.1 | 0 | 0 (0) |
| 2033 | -0.06 | 0.47 | 0.81 | 0 | -0.28 | -0.05 | -0.01 | 8.99 | 4.48 | -3.74 | -10.73 | 0 | 0 (0) |
| 2034 | -0.17 | 0.43 | 0.79 | 0 | -0.29 | -0.04 | -0.03 | 10.68 | 3.59 | -4.11 | -11.2 | 0 | 0 (0) |
| 2035 | -0.02 | 0.45 | 0.81 | 0 | -0.28 | -0.03 | 0.03 | 10.3 | 4.38 | -3.89 | -11.8 | 0 | 0 (0) |
| 2036 | -0.26 | 0.45 | 0.83 | 0 | -0.32 | -0.05 | 0 | 9.71 | 3.81 | -3.64 | -11.07 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.79 |
| DL | 26.91 |
| Edge | 26.28 |
| FB | 26.05 |
| K | 27.09 |
| LB | 25.84 |
| LS | 29.81 |
| OL | 26.74 |
| P | 29.14 |
| QB | 28.71 |
| RB | 25.42 |
| S | 26.47 |
| ST | 28.69 |
| TE | 27.12 |
| WR | 26.83 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 29 | 3.51 | 1.93 |
| DL | 45 | 5.29 | 1.03 |
| Edge | 10 | 5.38 | 3.07 |
| FB | 11 | 0.47 | 0.42 |
| K | 22 | 0.86 | 0.37 |
| LB | 42 | 1.59 | 0.4 |
| LS | 12 | 0.44 | 0.39 |
| OL | 48 | 5.52 | 1.61 |
| P | 21 | 0.56 | 0.36 |
| QB | 21 | 5.83 | 0.34 |
| RB | 15 | 2.4 | 0.51 |
| S | 15 | 2.73 | 1.4 |
| TE | 33 | 2.18 | 0.8 |
| WR | 23 | 6.14 | 2.04 |
