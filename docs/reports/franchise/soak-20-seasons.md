# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.61 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.37 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 16.06 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.67 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.23 | 1-2.5 | ok |
| ages | Oldest active | 38.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.39 | 25-25.8 | ok |
| ages | LS mean age | 28.65 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 8.95 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 5.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.28 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=309) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=258) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=185) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=237) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=350) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=93) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=235) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=247) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=161) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=304) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 70.47 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 6.51 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 59.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 2.20 | 2-6 | ok |
| churn | All trades a year | 97.80 | 85-110 | ok |
| churn | Free-agent signings a year | 700.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 2.40 | 2-6 | ok |
| owner | GMs fired a year | 4.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.28 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.30 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.97 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.50 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.86 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.10 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.76 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.52 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.61 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.35 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.96 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 18.28 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.88 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.81 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.64 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 42.52 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.42 | 10-50 | ok |
| health | Mean overall of rostered players | 69.55 | 60-72 | ok |
| health | Rostered players rated 90+ | 13.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.65 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.53 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.28 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.83 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.93 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 27.13 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.87 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.62 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.47 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.16 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.49 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.01 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.76 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 21.15 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.31 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 27.00 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.91 | 1.5-10 | ok |
| stars | Rostered players 85+ | 60.40 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 73.80 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 0.20 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.20 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.53 | 0.8-1.2 | **watch** |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 2.54 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.52 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 1.18 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 0.39 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.88 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 315.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 51.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.65 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.96 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.39 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 14.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 11.00 | 3-5 | **watch** |
| trend | Mean age change a season | -0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.07 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.00 | -0.1-0.1 | ok |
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
| 2037 | 26.61 | 27.45 | 16.63 | 2.59 | 1 | 41 | 8.91 | 69.53 | 9 | 0 | 84.84 | 9.18 | 0 | 784 | 47 | 3 | 263 (29, 4) |
| 2038 | 26.57 | 27.43 | 16.39 | 2.95 | 1 | 42 | 9.56 | 69.52 | 11 | 0 | 84.24 | 8.94 | 0 | 748 | 53 | 5 | 289 (29, 5) |
| 2039 | 26.56 | 27.35 | 15.39 | 3.71 | 0 | 39 | 8.78 | 69.43 | 12 | 0 | 80.18 | 9.17 | 0 | 691 | 66 | 1 | 262 (28, 5) |
| 2040 | 26.48 | 27.1 | 14.62 | 3.48 | 0 | 36 | 9.19 | 69.46 | 13 | 0 | 74.48 | 7.49 | 0 | 684 | 68 | 3 | 264 (28, 4) |
| 2041 | 26.51 | 27.17 | 14.68 | 3.24 | 0 | 37 | 8.5 | 69.26 | 15 | 0 | 72.88 | 5.85 | 0 | 707 | 61 | 4 | 255 (28, 4) |
| 2042 | 26.66 | 27.37 | 16.21 | 3.54 | 0 | 38 | 8.44 | 69.48 | 12 | 0 | 71.05 | 5.75 | 0 | 677 | 68 | 2 | 268 (29, 4) |
| 2043 | 26.63 | 27.43 | 15.92 | 3.89 | 0 | 38 | 8.69 | 69.57 | 14 | 0 | 73.78 | 6.91 | 0 | 707 | 66 | 4 | 263 (28, 4) |
| 2044 | 26.61 | 27.41 | 16.57 | 4.01 | 0 | 38 | 9.59 | 69.63 | 13 | 0 | 72.46 | 7.78 | 0 | 718 | 56 | 4 | 244 (28, 3) |
| 2045 | 26.57 | 27.33 | 15.74 | 3.54 | 0 | 39 | 9.09 | 69.55 | 12 | 0 | 68.33 | 5.73 | 0 | 704 | 64 | 1 | 259 (28, 4) |
| 2046 | 26.58 | 27.32 | 15.86 | 3.36 | 0 | 38 | 8.94 | 69.5 | 17 | 0 | 66.71 | 6.38 | 0 | 696 | 55 | 1 | 252 (28, 4) |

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
| 2037 | 44 | 9 | 3 | 36 | 1 | 2 | 13 |
| 2038 | 52 | 16 | 1 | 36 | 0 | 5 | 16 |
| 2039 | 62 | 16 | 4 | 36 | 0 | 1 | 7 |
| 2040 | 67 | 15 | 1 | 36 | 0 | 3 | 18 |
| 2041 | 60 | 12 | 1 | 36 | 0 | 4 | 12 |
| 2042 | 64 | 13 | 4 | 36 | 0 | 2 | 10 |
| 2043 | 66 | 16 | 0 | 36 | 0 | 4 | 17 |
| 2044 | 53 | 16 | 3 | 36 | 1 | 3 | 7 |
| 2045 | 61 | 15 | 3 | 36 | 0 | 1 | 18 |
| 2046 | 54 | 17 | 1 | 36 | 0 | 1 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 121 | 4.9 | 3.95 | 0.82 | 2.51 | 4.92 | 80.2 / 28 |
| DL | 257 | 6.64 | 6.03 | 1.28 | 3.9 | 7.31 | 84.2 / 29.8 |
| Edge | 135 | 6.03 | 5.08 | 0.7 | 2.98 | 6.57 | 79.4 / 30 |
| FB | 77 | 0.79 | 0.69 | 0.39 | 0.56 | 0.78 | 83 / 28 |
| K | 94 | 1.18 | 1.01 | 0.4 | 0.73 | 1.23 | 81 / 32.4 |
| LB | 147 | 2.21 | 1.99 | 0.57 | 1.29 | 2.35 | 76 / 28 |
| LS | 55 | 0.48 | 0.47 | 0.37 | 0.46 | 0.4 | 78 / 32.2 |
| OL | 317 | 6.81 | 5.68 | 1.22 | 2.86 | 7.82 | 88.8 / 28.8 |
| P | 125 | 0.84 | 0.74 | 0.36 | 0.58 | 0.77 | 79.8 / 32 |
| QB | 186 | 15.8 | 13.59 | 1.06 | 6.26 | 17.24 | 89.6 / 33 |
| RB | 78 | 3.72 | 2.69 | 0.47 | 1.65 | 4.17 | 83 / 27.6 |
| S | 132 | 3.26 | 2.98 | 0.76 | 2.35 | 4.07 | 81.2 / 30.6 |
| TE | 137 | 2.33 | 2.07 | 0.52 | 1.29 | 2.69 | 79.4 / 31.2 |
| WR | 185 | 5.45 | 4.56 | 0.85 | 2.7 | 5.33 | 78.2 / 27.8 |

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
| 2037 | 7 | 3 | 11 |
| 2038 | 7 | 5 | 19 |
| 2039 | 10 | 4 | 18 |
| 2040 | 4 | 4 | 10 |
| 2041 | 8 | 3 | 10 |
| 2042 | 6 | 4 | 14 |
| 2043 | 11 | 4 | 16 |
| 2044 | 8 | 3 | 16 |
| 2045 | 12 | 3 | 11 |
| 2046 | 9 | 3 | 18 |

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
| 2037 | 171 | 41.4 | 22 | 126 | 8 | 0 | 0 | 0 | 15 |
| 2038 | 157 | 15.96 | 30 | 109 | 5 | 0 | 0 | 0 | 13 |
| 2039 | 149 | 0.17 | 27 | 98 | 5 | 0 | 1 | 2 | 16 |
| 2040 | 172 | 11.66 | 28 | 109 | 14 | 0 | 2 | 2 | 17 |
| 2041 | 178 | 10.35 | 40 | 97 | 12 | 0 | 0 | 0 | 29 |
| 2042 | 162 | 0.45 | 23 | 109 | 11 | 0 | 0 | 0 | 19 |
| 2043 | 178 | 4.47 | 25 | 115 | 6 | 2 | 2 | 0 | 28 |
| 2044 | 174 | 0.3 | 25 | 120 | 11 | 0 | 1 | 2 | 15 |
| 2045 | 170 | 0 | 39 | 106 | 11 | 0 | 0 | 0 | 14 |
| 2046 | 165 | 13.53 | 28 | 98 | 22 | 0 | 1 | 0 | 16 |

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
| 2037 | -0.29 | 0.46 | 0.84 | 0 | -0.33 | -0.05 | 0.05 | 10.33 | 4.04 | -4.22 | -11.41 | 0 | 0 (0) |
| 2038 | -0.01 | 0.45 | 0.84 | 0 | -0.28 | -0.04 | -0.01 | 11.28 | 3.65 | -4.83 | -11.06 | 0 | 0 (0) |
| 2039 | -0.1 | 0.47 | 0.86 | 0 | -0.31 | -0.04 | 0.05 | 10.23 | 3.07 | -3.81 | -10.61 | 0 | 0 (0) |
| 2040 | 0.04 | 0.46 | 0.86 | 0 | -0.27 | -0.04 | -0.01 | 10.75 | 4.24 | -3.74 | -12.23 | 0 | 0 (0) |
| 2041 | -0.2 | 0.46 | 0.88 | 0 | -0.27 | -0.04 | -0 | 9.61 | 3.45 | -3.24 | -11.04 | 0 | 0 (0) |
| 2042 | 0.21 | 0.44 | 0.87 | 0 | -0.29 | -0.04 | -0.01 | 9.84 | 3.8 | -3.64 | -10.75 | 0 | 0 (0) |
| 2043 | 0.1 | 0.46 | 0.86 | 0 | -0.29 | -0.04 | -0.01 | 10.12 | 3.59 | -3.48 | -11.12 | 0 | 0 (0) |
| 2044 | 0.05 | 0.45 | 0.82 | 0 | -0.29 | -0.05 | 0.01 | 11.21 | 3.24 | -3.23 | -12.11 | 0 | 0 (0) |
| 2045 | -0.07 | 0.45 | 0.85 | 0 | -0.28 | -0.04 | 0.03 | 10.49 | 3.3 | -3.47 | -11.4 | 0 | 0 (0) |
| 2046 | -0.05 | 0.46 | 0.86 | 0 | -0.3 | -0.04 | -0.03 | 10.44 | 3.16 | -3.63 | -10.96 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.69 |
| DL | 26.51 |
| Edge | 25.97 |
| FB | 26.97 |
| K | 29.76 |
| LB | 25.75 |
| LS | 28.76 |
| OL | 27.01 |
| P | 29.55 |
| QB | 28.15 |
| RB | 25.13 |
| S | 26.65 |
| ST | 29.47 |
| TE | 26.88 |
| WR | 26.01 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 20 | 2.34 | 0.82 |
| DL | 59 | 5.48 | 1.18 |
| Edge | 24 | 3.03 | 0.94 |
| FB | 17 | 0.69 | 0.46 |
| K | 22 | 0.64 | 0.34 |
| LB | 38 | 1.64 | 0.56 |
| LS | 12 | 0.46 | 0.42 |
| OL | 58 | 4.58 | 1.3 |
| P | 31 | 0.74 | 0.39 |
| QB | 31 | 9.34 | 0.47 |
| RB | 8 | 0.72 | 0.56 |
| S | 22 | 2.42 | 1.29 |
| TE | 38 | 1.71 | 0.61 |
| WR | 30 | 3.67 | 0.78 |
