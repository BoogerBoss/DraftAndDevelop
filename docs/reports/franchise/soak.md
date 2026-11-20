# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.59 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.29 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.70 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.16 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.62 | 1-2.5 | ok |
| ages | Oldest active | 39.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.80 | 1-4 | **watch** |
| ages | RB mean age | 25.50 | 25-25.8 | ok |
| ages | LS mean age | 30.81 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 8.28 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 5.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.53 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=90) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=67) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=45) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=74) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=72) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=25) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=75) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=56) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=75) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.20 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 86.64 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.77 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 54.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.20 | 2-6 | ok |
| churn | All trades a year | 95.00 | 85-110 | ok |
| churn | Free-agent signings a year | 674.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.40 | 2-6 | **watch** |
| owner | GMs fired a year | 4.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.27 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.96 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.91 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.78 | 10-40 | ok |
| practice | Out of shape at camp, a team | 3.22 | 1-3 | **watch** |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.64 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.96 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.48 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.62 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.64 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.40 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.87 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.84 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.10 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.16 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.30 | 10-50 | ok |
| health | Mean overall of rostered players | 70.10 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 69.05 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.75 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.10 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.80 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.75 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.88 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.50 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.59 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.34 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 69.20 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 69.61 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.76 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.54 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.62 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.06 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.14 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.56 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.67 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.34 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.80 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 311.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 52.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.79 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.97 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 4.07 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 10.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 13.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.06 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.45 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.11 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.01 | 27.33 | 18.81 | 4.01 | 1 | 40 | 13.94 | 69.39 | 14 | 0 | 93.21 | 7.69 | 0 | 0 | 41 | 1 | 0 (0, 0) |
| 2028 | 25.87 | 26.98 | 16.75 | 3.95 | 0 | 38 | 9.03 | 69.64 | 13 | 0 | 93.41 | 8.92 | 0 | 646 | 95 | 2 | 415 (32, 10) |
| 2029 | 26.01 | 26.9 | 16.51 | 4.3 | 0 | 38 | 8.75 | 69.88 | 14 | 0 | 90.32 | 8.12 | 0 | 705 | 76 | 1 | 228 (29, 7) |
| 2030 | 26.13 | 26.85 | 15.27 | 4.72 | 0 | 38 | 8.78 | 70.12 | 12 | 0 | 87.43 | 9.34 | 0 | 663 | 66 | 2 | 269 (27, 4) |
| 2031 | 26.22 | 26.95 | 13.92 | 4.25 | 0 | 39 | 8.78 | 70.07 | 13 | 0 | 88.04 | 8.69 | 0 | 670 | 64 | 2 | 271 (27, 4) |
| 2032 | 26.42 | 27.07 | 12.56 | 4.13 | 0 | 38 | 7.22 | 70.3 | 9 | 0 | 89.53 | 9.89 | 0 | 668 | 67 | 5 | 250 (27, 4) |
| 2033 | 26.6 | 27.17 | 11.38 | 3.48 | 0 | 39 | 8.03 | 70.17 | 6 | 0 | 87.42 | 8.11 | 0 | 659 | 54 | 8 | 305 (28, 4) |
| 2034 | 26.62 | 27.29 | 12.61 | 3.39 | 2 | 40 | 8.97 | 70.14 | 9 | 1 | 85.91 | 9.18 | 0 | 653 | 64 | 9 | 287 (28, 4) |
| 2035 | 26.6 | 27.46 | 14.45 | 2.36 | 0 | 39 | 8.97 | 70.07 | 12 | 0 | 84.59 | 8.12 | 0 | 698 | 57 | 7 | 267 (28, 4) |
| 2036 | 26.72 | 27.44 | 17.51 | 2.42 | 2 | 40 | 8.22 | 69.82 | 12 | 0 | 85.75 | 8.55 | 0 | 695 | 53 | 3 | 288 (28, 4) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 40 | 0 | 1 | 36 | 0 | 1 | 8 |
| 2028 | 92 | 16 | 3 | 36 | 0 | 2 | 9 |
| 2029 | 73 | 13 | 3 | 36 | 0 | 1 | 8 |
| 2030 | 63 | 11 | 3 | 36 | 0 | 2 | 25 |
| 2031 | 59 | 17 | 5 | 36 | 0 | 2 | 19 |
| 2032 | 60 | 13 | 7 | 36 | 0 | 5 | 11 |
| 2033 | 51 | 7 | 3 | 36 | 0 | 8 | 10 |
| 2034 | 59 | 16 | 5 | 36 | 1 | 8 | 4 |
| 2035 | 52 | 14 | 5 | 36 | 0 | 7 | 5 |
| 2036 | 52 | 18 | 1 | 36 | 0 | 3 | 11 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 112 | 6.23 | 5.8 | 1.59 | 3.84 | 7.27 | 85.8 / 28.4 |
| DL | 223 | 6.72 | 5.61 | 1.34 | 3.15 | 7.31 | 83.6 / 29.4 |
| Edge | 98 | 11.04 | 9.33 | 2.29 | 5.78 | 11.17 | 87 / 29 |
| FB | 79 | 0.6 | 0.55 | 0.36 | 0.48 | 0.57 | 76.2 / 29.4 |
| K | 73 | 1.07 | 0.86 | 0.33 | 0.58 | 1.03 | 77.6 / 29.4 |
| LB | 194 | 2.39 | 1.96 | 0.49 | 1.16 | 2.55 | 77 / 29 |
| LS | 35 | 0.45 | 0.44 | 0.35 | 0.44 | 0.36 | 73.8 / 31.4 |
| OL | 261 | 6.05 | 5.51 | 1.29 | 3.41 | 7.01 | 87 / 31.6 |
| P | 103 | 0.82 | 0.76 | 0.33 | 0.58 | 0.93 | 83.6 / 33.6 |
| QB | 151 | 14.08 | 11.05 | 1.31 | 6.37 | 13.8 | 86.4 / 31.6 |
| RB | 60 | 3.54 | 2.96 | 0.93 | 2.37 | 3.65 | 81.2 / 26.8 |
| S | 117 | 4.93 | 3.76 | 0.9 | 2.27 | 4.95 | 84.2 / 28.4 |
| TE | 118 | 3.4 | 3.01 | 0.77 | 2.24 | 3.74 | 83.8 / 30.8 |
| WR | 111 | 8.42 | 6.76 | 1.94 | 3.92 | 8.7 | 84.8 / 28.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 13 | 16 |
| 2029 | 11 | 11 | 25 |
| 2030 | 10 | 5 | 8 |
| 2031 | 9 | 11 | 26 |
| 2032 | 9 | 10 | 6 |
| 2033 | 13 | 7 | 23 |
| 2034 | 11 | 4 | 13 |
| 2035 | 9 | 4 | 17 |
| 2036 | 9 | 5 | 20 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 199 | 0 | 46 | 134 | 19 | 0 | 0 | 0 | 0 |
| 2029 | 187 | 49.02 | 27 | 133 | 18 | 0 | 0 | 0 | 9 |
| 2030 | 180 | 9.83 | 13 | 126 | 6 | 0 | 1 | 1 | 33 |
| 2031 | 146 | 0.69 | 17 | 103 | 5 | 0 | 0 | 0 | 21 |
| 2032 | 141 | 0 | 17 | 87 | 4 | 2 | 1 | 0 | 30 |
| 2033 | 137 | 24.54 | 8 | 98 | 3 | 0 | 2 | 3 | 23 |
| 2034 | 140 | 0 | 10 | 87 | 11 | 2 | 3 | 0 | 27 |
| 2035 | 157 | 3.58 | 19 | 96 | 7 | 0 | 1 | 4 | 30 |
| 2036 | 173 | 0.74 | 29 | 102 | 6 | 0 | 2 | 3 | 31 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.25 | 0.48 | 0.81 | 0 | -0.27 | -0.04 | 0.34 | 10.47 | 2.92 | -4.34 | -10.12 | 0 | 0 (0) |
| 2029 | 0.24 | 0.52 | 0.87 | 0 | -0.26 | -0.03 | -0.05 | 10.15 | 2.04 | -3.09 | -9.9 | 0 | 0 (0) |
| 2030 | 0.23 | 0.53 | 0.87 | 0 | -0.27 | -0.04 | -0.07 | 10.3 | 2.4 | -3.04 | -10.44 | 0 | 0 (0) |
| 2031 | -0.04 | 0.5 | 0.85 | 0 | -0.25 | -0.03 | 0.05 | 10.11 | 3.52 | -3.98 | -10.82 | 0 | 0 (0) |
| 2032 | 0.23 | 0.53 | 0.84 | 0 | -0.27 | -0.04 | 0.02 | 8.32 | 4.32 | -3.16 | -10.34 | 0 | 0 (0) |
| 2033 | -0.13 | 0.48 | 0.81 | 0 | -0.28 | -0.04 | -0.03 | 9.3 | 3.79 | -3.62 | -10.53 | 0 | 0 (0) |
| 2034 | -0.02 | 0.44 | 0.78 | 0 | -0.3 | -0.04 | -0.01 | 10.61 | 3.67 | -3.81 | -12.01 | 0.63 | 0 (0) |
| 2035 | -0.08 | 0.45 | 0.8 | 0 | -0.31 | -0.03 | 0.02 | 10.5 | 4.06 | -3.63 | -11.33 | -0.62 | 0 (0) |
| 2036 | -0.25 | 0.46 | 0.82 | 0 | -0.33 | -0.05 | -0 | 9.43 | 4.6 | -4.14 | -11.03 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.96 |
| DL | 26.89 |
| Edge | 26.3 |
| FB | 26.49 |
| K | 26.97 |
| LB | 25.8 |
| LS | 30.03 |
| OL | 26.83 |
| P | 27.95 |
| QB | 28.77 |
| RB | 25.63 |
| S | 26.36 |
| ST | 28.21 |
| TE | 27.34 |
| WR | 26.94 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 22 | 3.85 | 2.05 |
| DL | 55 | 5.02 | 1.55 |
| Edge | 20 | 6.75 | 2.6 |
| FB | 18 | 0.54 | 0.42 |
| K | 15 | 0.78 | 0.35 |
| LB | 50 | 1.55 | 0.38 |
| LS | 6 | 0.38 | 0.36 |
| OL | 54 | 4.69 | 1.52 |
| P | 16 | 0.56 | 0.39 |
| QB | 31 | 11.11 | 1.01 |
| RB | 14 | 2.43 | 1.15 |
| S | 22 | 4 | 1.14 |
| TE | 35 | 2.67 | 0.89 |
| WR | 27 | 5.84 | 2.18 |
