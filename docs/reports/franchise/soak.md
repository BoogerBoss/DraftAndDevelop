# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.61 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.30 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.57 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.49 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.71 | 1-2.5 | ok |
| ages | Oldest active | 40.00 | 40-43 | ok |
| ages | Players aged 40+ | 1.00 | 1-4 | ok |
| ages | RB mean age | 25.58 | 25-25.8 | ok |
| ages | LS mean age | 30.83 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 8.34 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 5.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.51 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=80) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=50) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=50) | 26.50 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=66) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=74) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 29.50 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=67) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=70) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=80) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 87.08 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 33.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.34 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 65.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.20 | 2-6 | ok |
| churn | All trades a year | 105.20 | 85-110 | ok |
| churn | Free-agent signings a year | 675.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.60 | 2-6 | ok |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.28 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.12 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.84 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.30 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.97 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.32 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.40 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.72 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.40 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.52 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.84 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.85 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.60 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 44.38 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.80 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.34 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.73 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.48 | 10-50 | ok |
| health | Mean overall of rostered players | 70.20 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.70 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.45 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.25 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.70 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.75 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -2.13 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.57 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.59 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.31 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 69.20 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.45 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.75 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.26 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.81 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 0.96 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.12 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.66 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.75 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.46 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.93 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 313.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 52.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.77 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.20 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 4.76 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 11.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 10.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.05 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.60 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.12 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.99 | 27.25 | 18.51 | 3.95 | 1 | 40 | 14.03 | 69.34 | 14 | 0 | 92.95 | 7.95 | 0 | 0 | 39 | 2 | 0 (0, 0) |
| 2028 | 25.93 | 26.91 | 17.39 | 4.19 | 0 | 39 | 8.97 | 69.69 | 14 | 0 | 92.82 | 8.6 | 0 | 684 | 90 | 1 | 404 (32, 10) |
| 2029 | 25.9 | 26.78 | 15.21 | 3.95 | 0 | 38 | 9.06 | 69.67 | 15 | 0 | 90.03 | 8.56 | 0 | 688 | 62 | 1 | 226 (29, 7) |
| 2030 | 26.11 | 26.76 | 15.09 | 4.54 | 0 | 38 | 8.59 | 70.08 | 15 | 0 | 86.58 | 7.63 | 0 | 645 | 68 | 3 | 257 (27, 5) |
| 2031 | 26.24 | 26.9 | 13.44 | 4.48 | 0 | 39 | 8.13 | 70.21 | 12 | 0 | 87.03 | 8.63 | 0 | 657 | 70 | 5 | 294 (27, 4) |
| 2032 | 26.48 | 27.1 | 13.27 | 4.54 | 1 | 40 | 7.69 | 70.38 | 11 | 0 | 87.69 | 9.33 | 0 | 690 | 64 | 6 | 288 (27, 3) |
| 2033 | 26.61 | 27.29 | 12.09 | 4.36 | 1 | 41 | 8.03 | 70.35 | 7 | 0 | 87.08 | 9.37 | 0 | 682 | 76 | 6 | 270 (27, 3) |
| 2034 | 26.63 | 27.28 | 12.26 | 3.3 | 1 | 40 | 8.75 | 70.22 | 9 | 0 | 87.43 | 9.21 | 0 | 669 | 70 | 7 | 275 (28, 4) |
| 2035 | 26.64 | 27.38 | 13.33 | 3.01 | 0 | 39 | 8.53 | 70.23 | 11 | 0 | 87.69 | 9.71 | 0 | 679 | 63 | 7 | 285 (28, 4) |
| 2036 | 26.69 | 27.47 | 16.92 | 2.24 | 2 | 40 | 8.72 | 69.83 | 10 | 0 | 85.51 | 9.09 | 0 | 659 | 73 | 2 | 291 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 37 | 0 | 2 | 36 | 0 | 2 | 9 |
| 2028 | 85 | 16 | 5 | 36 | 0 | 1 | 8 |
| 2029 | 60 | 11 | 2 | 36 | 0 | 1 | 7 |
| 2030 | 66 | 12 | 2 | 36 | 0 | 3 | 21 |
| 2031 | 65 | 9 | 5 | 36 | 1 | 4 | 19 |
| 2032 | 62 | 11 | 2 | 36 | 0 | 6 | 8 |
| 2033 | 73 | 16 | 3 | 36 | 0 | 6 | 11 |
| 2034 | 63 | 14 | 7 | 36 | 0 | 7 | 6 |
| 2035 | 58 | 11 | 5 | 36 | 0 | 7 | 5 |
| 2036 | 69 | 16 | 4 | 36 | 0 | 2 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 92 | 6.98 | 5.89 | 1.63 | 4.13 | 7.28 | 86.4 / 28 |
| DL | 217 | 7 | 6.06 | 1.52 | 3.29 | 7.31 | 84 / 30.6 |
| Edge | 96 | 7.85 | 6.86 | 2.62 | 5.37 | 8.74 | 83 / 28.4 |
| FB | 72 | 0.57 | 0.54 | 0.4 | 0.5 | 0.62 | 77.6 / 28.8 |
| K | 63 | 1.5 | 1.26 | 0.34 | 0.99 | 1.44 | 84 / 32.6 |
| LB | 165 | 2.49 | 2.09 | 0.39 | 1.1 | 2.76 | 77.6 / 28.8 |
| LS | 49 | 0.47 | 0.45 | 0.36 | 0.45 | 0.38 | 75.6 / 31.2 |
| OL | 285 | 6.37 | 5.5 | 1.36 | 3.22 | 7.41 | 88.2 / 29.8 |
| P | 87 | 0.87 | 0.81 | 0.31 | 0.68 | 0.93 | 84.2 / 33.8 |
| QB | 144 | 13.81 | 11.93 | 1.66 | 7.3 | 15.48 | 87.8 / 31.6 |
| RB | 62 | 2.37 | 2.02 | 0.95 | 1.75 | 2.72 | 76.6 / 26.8 |
| S | 93 | 4.46 | 3.43 | 0.93 | 2 | 4.36 | 82 / 28.8 |
| TE | 113 | 3.1 | 2.64 | 0.73 | 1.92 | 3.52 | 83.2 / 31.4 |
| WR | 141 | 8.1 | 7.01 | 1.77 | 4.94 | 8.7 | 85.2 / 28.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 13 | 16 |
| 2029 | 13 | 12 | 19 |
| 2030 | 13 | 5 | 15 |
| 2031 | 11 | 10 | 20 |
| 2032 | 17 | 8 | 22 |
| 2033 | 12 | 4 | 9 |
| 2034 | 10 | 6 | 14 |
| 2035 | 8 | 6 | 24 |
| 2036 | 10 | 2 | 18 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 203 | 8.02 | 48 | 130 | 13 | 0 | 0 | 0 | 12 |
| 2029 | 178 | 13.6 | 31 | 105 | 16 | 1 | 0 | 1 | 24 |
| 2030 | 164 | 5.39 | 20 | 100 | 8 | 0 | 0 | 2 | 34 |
| 2031 | 142 | 0 | 23 | 96 | 9 | 0 | 1 | 0 | 13 |
| 2032 | 152 | 0 | 18 | 90 | 11 | 2 | 2 | 1 | 28 |
| 2033 | 164 | 2.78 | 10 | 112 | 3 | 1 | 3 | 3 | 32 |
| 2034 | 150 | 2.06 | 10 | 99 | 6 | 0 | 1 | 3 | 31 |
| 2035 | 165 | 14.86 | 14 | 96 | 5 | 0 | 0 | 2 | 48 |
| 2036 | 159 | 4.3 | 27 | 106 | 4 | 1 | 1 | 1 | 19 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.35 | 0.48 | 0.81 | 0 | -0.28 | -0.04 | 0.33 | 10.41 | 2.9 | -3.92 | -10.33 | 0 | 0 (0) |
| 2029 | -0.02 | 0.53 | 0.88 | 0 | -0.25 | -0.03 | -0.05 | 10.46 | 2.29 | -3.12 | -10.72 | 0 | 0 (0) |
| 2030 | 0.41 | 0.52 | 0.89 | 0 | -0.25 | -0.04 | -0.03 | 10.04 | 2.54 | -3.25 | -10.02 | 0 | 0 (0) |
| 2031 | 0.13 | 0.49 | 0.86 | 0 | -0.24 | -0.02 | 0.09 | 9.41 | 3.37 | -3.17 | -10.67 | 0 | 0 (0) |
| 2032 | 0.17 | 0.51 | 0.84 | 0 | -0.28 | -0.04 | -0.01 | 8.83 | 3.74 | -2.62 | -10.81 | 0 | 0 (0) |
| 2033 | -0.02 | 0.47 | 0.79 | 0 | -0.29 | -0.05 | 0.01 | 9.32 | 4.14 | -3.16 | -11.25 | 0 | 0 (0) |
| 2034 | -0.14 | 0.43 | 0.77 | 0 | -0.28 | -0.03 | 0 | 10.27 | 4.56 | -4.02 | -11.84 | 0 | 0 (0) |
| 2035 | 0.01 | 0.45 | 0.8 | 0 | -0.31 | -0.03 | 0.01 | 10.03 | 4.28 | -4.35 | -10.87 | 0 | 0 (0) |
| 2036 | -0.4 | 0.45 | 0.82 | 0 | -0.33 | -0.04 | 0.03 | 9.96 | 3.63 | -4 | -10.92 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.97 |
| DL | 26.71 |
| Edge | 26.26 |
| FB | 26.63 |
| K | 26.97 |
| LB | 25.75 |
| LS | 29.77 |
| OL | 27.04 |
| P | 28.47 |
| QB | 28.59 |
| RB | 25.55 |
| S | 26.41 |
| ST | 28.32 |
| TE | 27.1 |
| WR | 26.76 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 23 | 3.19 | 1.57 |
| DL | 41 | 5.53 | 1.63 |
| Edge | 12 | 4.38 | 2.85 |
| FB | 11 | 0.49 | 0.45 |
| K | 15 | 1.26 | 0.37 |
| LB | 36 | 1.34 | 0.33 |
| LS | 10 | 0.44 | 0.39 |
| OL | 61 | 4.63 | 1.44 |
| P | 11 | 0.46 | 0.31 |
| QB | 31 | 10.52 | 1.08 |
| RB | 12 | 1.33 | 0.99 |
| S | 15 | 4.15 | 1.35 |
| TE | 32 | 2.41 | 0.82 |
| WR | 21 | 6.43 | 2.61 |
