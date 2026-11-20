# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.28 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.17 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.91 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.51 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.16 | 1-2.5 | ok |
| ages | Oldest active | 38.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.24 | 25-25.8 | ok |
| ages | LS mean age | 29.41 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.69 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.55 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=290) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=248) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=175) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=220) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=350) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=86) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=227) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=266) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=166) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=286) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 66.23 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 20.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 7.36 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 72.00 | 40-70 | **watch** |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 1.40 | 2-6 | **watch** |
| churn | All trades a year | 109.40 | 85-110 | ok |
| churn | Free-agent signings a year | 685.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 1.60 | 2-6 | **watch** |
| owner | GMs fired a year | 3.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.33 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.35 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.98 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 13.32 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.79 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.30 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.68 | 75-96 | ok |
| practice | Mean weekly practice grade | 57.88 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 29.62 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 18.00 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.90 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.85 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.24 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 48.16 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 2.80 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.60 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.75 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.89 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.78 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 50.16 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 100.88 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 151.04 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 81.92 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 85.24 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 36.92 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 55.33 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 71.30 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.58 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.02 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.31 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 90.69 | 60-90 | **watch** |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.07 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.79 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.11 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 68.77 | 60-72 | ok |
| health | Rostered players rated 90+ | 15.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.45 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.65 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.10 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.68 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.85 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 27.13 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.87 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.62 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.47 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.00 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.49 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.17 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.66 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 21.15 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.31 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 27.00 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.91 | 1.5-10 | ok |
| stars | Rostered players 85+ | 63.40 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.97 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.54 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 0.29 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.26 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.45 | 0.8-1.2 | **watch** |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 2.56 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.48 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 1.36 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 0.90 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.81 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 300.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 48.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.33 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.75 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.67 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 17.50 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 15.00 | 3-5 | **watch** |
| trend | Mean age change a season | -0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.08 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.01 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.81 | 27.17 | 18.16 | 4.01 | 1 | 40 | 15.69 | 68.86 | 15 | 0 | 92.74 | 9.56 | 0 | 0 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.65 | 26.73 | 15.21 | 4.01 | 0 | 38 | 10.47 | 69.11 | 15 | 0 | 91.01 | 9.56 | 0 | 612 | 85 | 0 | 427 (32, 10) |
| 2029 | 25.72 | 26.69 | 14.5 | 3.77 | 0 | 37 | 10.72 | 69.19 | 17 | 0 | 87.95 | 9.62 | 0 | 664 | 78 | 1 | 262 (29, 6) |
| 2030 | 25.93 | 26.75 | 14.56 | 4.72 | 0 | 38 | 10.34 | 69.53 | 16 | 0 | 84.65 | 10.24 | 0 | 589 | 79 | 2 | 275 (27, 4) |
| 2031 | 26.05 | 26.86 | 13.03 | 4.3 | 0 | 39 | 9.69 | 69.59 | 13 | 0 | 84.65 | 9.49 | 0 | 647 | 54 | 4 | 340 (26, 3) |
| 2032 | 26.28 | 27.09 | 12.38 | 4.19 | 0 | 39 | 8.5 | 69.88 | 9 | 0 | 84.89 | 10.24 | 0 | 659 | 71 | 4 | 330 (27, 3) |
| 2033 | 26.32 | 27.13 | 10.73 | 3.71 | 0 | 39 | 10.13 | 69.54 | 5 | 0 | 85.88 | 11.54 | 0 | 685 | 71 | 7 | 328 (27, 3) |
| 2034 | 26.33 | 27.15 | 11.27 | 3.26 | 0 | 39 | 10.44 | 69.46 | 10 | 1 | 84.37 | 11.67 | 0 | 637 | 75 | 11 | 324 (27, 3) |
| 2035 | 26.37 | 27.27 | 12.85 | 2.83 | 0 | 39 | 10.88 | 69.36 | 12 | 0 | 83.11 | 9.87 | 0 | 651 | 55 | 7 | 366 (27, 3) |
| 2036 | 26.41 | 27.36 | 14.98 | 2.65 | 1 | 40 | 10.34 | 69.07 | 12 | 0 | 80.57 | 9.51 | 0 | 664 | 54 | 3 | 342 (28, 3) |
| 2037 | 26.25 | 27.27 | 14.09 | 2.48 | 1 | 41 | 10.81 | 68.7 | 9 | 0 | 79.02 | 10.16 | 0 | 625 | 67 | 5 | 338 (28, 3) |
| 2038 | 26.26 | 27.16 | 14.39 | 2.54 | 0 | 39 | 10.97 | 68.88 | 10 | 0 | 76.58 | 8.87 | 0 | 650 | 64 | 3 | 349 (28, 3) |
| 2039 | 26.23 | 27.15 | 12.91 | 2.83 | 1 | 40 | 10.47 | 68.69 | 10 | 0 | 74.5 | 9.37 | 0 | 694 | 70 | 2 | 324 (28, 3) |
| 2040 | 26.13 | 26.89 | 12.32 | 3.24 | 1 | 40 | 11.72 | 68.68 | 14 | 0 | 70.08 | 7.57 | 0 | 636 | 68 | 5 | 324 (28, 3) |
| 2041 | 26.26 | 27.17 | 13.09 | 3.07 | 0 | 37 | 9.72 | 68.66 | 15 | 0 | 69.11 | 7.8 | 0 | 704 | 61 | 4 | 331 (27, 3) |
| 2042 | 26.34 | 27.25 | 13.97 | 3.48 | 0 | 38 | 10.47 | 68.78 | 14 | 0 | 66.83 | 8.01 | 0 | 643 | 75 | 2 | 342 (28, 3) |
| 2043 | 26.29 | 27.16 | 14.03 | 3.42 | 0 | 38 | 10.78 | 68.74 | 12 | 0 | 67.46 | 7.54 | 0 | 730 | 80 | 2 | 319 (27, 3) |
| 2044 | 26.24 | 27.09 | 13.8 | 3.3 | 0 | 38 | 11.34 | 68.76 | 13 | 0 | 66.66 | 7.84 | 0 | 686 | 89 | 3 | 328 (27, 3) |
| 2045 | 26.29 | 27.14 | 14.21 | 3.6 | 0 | 38 | 10.09 | 68.85 | 16 | 0 | 66.36 | 6.24 | 0 | 657 | 51 | 1 | 330 (28, 3) |
| 2046 | 26.26 | 27.19 | 13.56 | 3.77 | 0 | 38 | 10.78 | 68.7 | 20 | 0 | 63.86 | 7.19 | 0 | 713 | 72 | 0 | 331 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 43 | 0 | 2 | 36 | 0 | 2 | 6 |
| 2028 | 79 | 17 | 6 | 36 | 0 | 0 | 9 |
| 2029 | 75 | 10 | 3 | 36 | 0 | 1 | 6 |
| 2030 | 77 | 10 | 2 | 36 | 0 | 2 | 29 |
| 2031 | 50 | 16 | 4 | 36 | 0 | 4 | 15 |
| 2032 | 66 | 15 | 5 | 36 | 0 | 4 | 9 |
| 2033 | 68 | 15 | 3 | 36 | 0 | 7 | 12 |
| 2034 | 70 | 15 | 5 | 36 | 0 | 11 | 5 |
| 2035 | 53 | 6 | 2 | 36 | 0 | 7 | 7 |
| 2036 | 52 | 10 | 2 | 36 | 0 | 3 | 12 |
| 2037 | 64 | 13 | 3 | 36 | 0 | 5 | 14 |
| 2038 | 57 | 16 | 7 | 36 | 0 | 3 | 14 |
| 2039 | 67 | 7 | 3 | 36 | 0 | 2 | 6 |
| 2040 | 66 | 13 | 2 | 36 | 1 | 4 | 15 |
| 2041 | 59 | 15 | 2 | 36 | 2 | 2 | 17 |
| 2042 | 73 | 13 | 2 | 36 | 1 | 1 | 12 |
| 2043 | 79 | 17 | 1 | 36 | 0 | 2 | 15 |
| 2044 | 86 | 18 | 3 | 36 | 0 | 3 | 6 |
| 2045 | 50 | 11 | 1 | 36 | 0 | 1 | 17 |
| 2046 | 72 | 15 | 0 | 36 | 0 | 0 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 141 | 4.15 | 3.64 | 0.86 | 2.29 | 4.57 | 78.6 / 28.2 |
| DL | 284 | 7.92 | 6.83 | 1 | 3.74 | 8.25 | 86 / 30.2 |
| Edge | 134 | 7.68 | 6.21 | 0.88 | 3.95 | 8.17 | 81.6 / 29.6 |
| FB | 98 | 0.64 | 0.59 | 0.35 | 0.5 | 0.57 | 75.8 / 28.6 |
| K | 118 | 1.29 | 1.09 | 0.35 | 0.78 | 1.3 | 81.8 / 32 |
| LB | 165 | 2.32 | 1.98 | 0.55 | 1.23 | 2.35 | 76.2 / 28.6 |
| LS | 60 | 0.5 | 0.48 | 0.37 | 0.47 | 0.37 | 75.2 / 33 |
| OL | 338 | 5.33 | 5.01 | 1.21 | 3.04 | 6.62 | 85.6 / 32.8 |
| P | 130 | 0.87 | 0.79 | 0.38 | 0.62 | 0.81 | 81.2 / 32 |
| QB | 158 | 16.62 | 14.5 | 1.13 | 8.96 | 16.35 | 89.2 / 32.6 |
| RB | 82 | 3.43 | 2.56 | 0.56 | 1.56 | 4.17 | 83 / 27.8 |
| S | 148 | 3.5 | 3.21 | 0.94 | 2.28 | 4.08 | 81 / 30 |
| TE | 168 | 2.21 | 2.03 | 0.5 | 1.26 | 2.89 | 79.6 / 31 |
| WR | 209 | 6.81 | 5.05 | 0.83 | 2.31 | 8.17 | 83.6 / 28.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 15 | 13 |
| 2029 | 16 | 12 | 23 |
| 2030 | 15 | 7 | 7 |
| 2031 | 15 | 8 | 25 |
| 2032 | 16 | 10 | 18 |
| 2033 | 14 | 8 | 11 |
| 2034 | 9 | 6 | 12 |
| 2035 | 8 | 4 | 15 |
| 2036 | 9 | 1 | 19 |
| 2037 | 7 | 2 | 16 |
| 2038 | 8 | 4 | 27 |
| 2039 | 8 | 6 | 17 |
| 2040 | 12 | 3 | 7 |
| 2041 | 6 | 5 | 15 |
| 2042 | 6 | 5 | 15 |
| 2043 | 12 | 2 | 16 |
| 2044 | 7 | 3 | 23 |
| 2045 | 10 | 1 | 21 |
| 2046 | 8 | 2 | 19 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 183 | 5.35 | 57 | 110 | 15 | 0 | 1 | 0 | 0 |
| 2029 | 185 | 5.38 | 31 | 122 | 7 | 0 | 0 | 0 | 25 |
| 2030 | 157 | 5.63 | 19 | 108 | 3 | 0 | 0 | 0 | 27 |
| 2031 | 153 | 2.37 | 21 | 110 | 4 | 0 | 1 | 2 | 15 |
| 2032 | 146 | 16.01 | 19 | 84 | 1 | 1 | 3 | 4 | 34 |
| 2033 | 145 | 0 | 17 | 101 | 9 | 0 | 1 | 1 | 16 |
| 2034 | 142 | 0.42 | 11 | 78 | 5 | 1 | 7 | 5 | 35 |
| 2035 | 134 | 0 | 21 | 77 | 10 | 0 | 0 | 0 | 26 |
| 2036 | 175 | 1.08 | 21 | 120 | 9 | 0 | 1 | 0 | 24 |
| 2037 | 149 | 26.15 | 33 | 89 | 3 | 1 | 1 | 1 | 21 |
| 2038 | 149 | 55.11 | 31 | 97 | 7 | 0 | 0 | 0 | 14 |
| 2039 | 140 | 1.84 | 29 | 85 | 13 | 0 | 1 | 0 | 12 |
| 2040 | 149 | 4.69 | 27 | 89 | 10 | 0 | 0 | 1 | 22 |
| 2041 | 142 | 0.53 | 39 | 90 | 6 | 0 | 0 | 0 | 7 |
| 2042 | 149 | 8.47 | 40 | 80 | 9 | 0 | 0 | 1 | 19 |
| 2043 | 173 | 3.5 | 34 | 118 | 4 | 0 | 0 | 0 | 17 |
| 2044 | 162 | 4.38 | 32 | 87 | 16 | 1 | 0 | 0 | 26 |
| 2045 | 138 | 2.76 | 40 | 75 | 4 | 0 | 1 | 2 | 16 |
| 2046 | 151 | 29.25 | 46 | 85 | 8 | 0 | 1 | 0 | 11 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.25 | 0.46 | 0.8 | 0 | -0.26 | -0.04 | 0.35 | 11.87 | 3.21 | -3.97 | -12.15 | 0 | 0 (0) |
| 2029 | 0.07 | 0.5 | 0.86 | 0 | -0.22 | -0.04 | 0.02 | 12.1 | 2.48 | -2.96 | -12.66 | 0 | 0 (0) |
| 2030 | 0.34 | 0.52 | 0.87 | 0 | -0.25 | -0.04 | -0.06 | 11.84 | 3.36 | -3.01 | -12.89 | 0 | 0 (0) |
| 2031 | 0.06 | 0.49 | 0.84 | 0 | -0.23 | -0.03 | 0.07 | 10.98 | 4.75 | -3.19 | -13.63 | 0 | 0 (0) |
| 2032 | 0.29 | 0.51 | 0.84 | 0 | -0.26 | -0.04 | 0.05 | 9.67 | 5.18 | -3.17 | -12.49 | 0 | 0 (0) |
| 2033 | -0.35 | 0.46 | 0.79 | 0 | -0.26 | -0.05 | -0.01 | 11.52 | 4.55 | -3.85 | -13.5 | 0 | 0 (0) |
| 2034 | -0.08 | 0.44 | 0.76 | 0 | -0.25 | -0.03 | -0.01 | 12.05 | 5.58 | -3.87 | -15.16 | 0.41 | 0 (0) |
| 2035 | -0.1 | 0.45 | 0.78 | 0 | -0.27 | -0.03 | 0.02 | 12.43 | 4.45 | -3.32 | -14.19 | -0.41 | 0 (0) |
| 2036 | -0.29 | 0.44 | 0.82 | 0 | -0.3 | -0.04 | 0.02 | 11.66 | 4.77 | -3.73 | -13.92 | 0 | 0 (0) |
| 2037 | -0.37 | 0.47 | 0.83 | 0 | -0.26 | -0.04 | 0.05 | 12.27 | 4.51 | -3.37 | -14.82 | 0 | 0 (0) |
| 2038 | 0.18 | 0.46 | 0.84 | 0 | -0.26 | -0.04 | 0 | 12.69 | 3.8 | -3.46 | -13.84 | 0 | 0 (0) |
| 2039 | -0.2 | 0.46 | 0.85 | 0 | -0.25 | -0.04 | 0.03 | 11.87 | 4.68 | -3.33 | -14.48 | 0 | 0 (0) |
| 2040 | -0.01 | 0.46 | 0.85 | 0 | -0.25 | -0.03 | 0.03 | 13.34 | 4.11 | -3.51 | -15.01 | 0 | 0 (0) |
| 2041 | -0.02 | 0.47 | 0.89 | 0 | -0.26 | -0.03 | 0.04 | 10.8 | 4.4 | -3.48 | -12.84 | 0 | 0 (0) |
| 2042 | 0.12 | 0.44 | 0.86 | 0 | -0.25 | -0.04 | 0.02 | 11.9 | 3.9 | -3.1 | -13.61 | 0 | 0 (0) |
| 2043 | -0.04 | 0.45 | 0.83 | 0 | -0.27 | -0.03 | -0.02 | 12.19 | 4.47 | -3.32 | -14.35 | 0 | 0 (0) |
| 2044 | 0.02 | 0.46 | 0.82 | 0 | -0.26 | -0.04 | 0.01 | 13 | 4.22 | -3.59 | -14.61 | 0 | 0 (0) |
| 2045 | 0.09 | 0.47 | 0.86 | 0 | -0.26 | -0.05 | 0.06 | 11.42 | 4.36 | -4.06 | -12.71 | 0 | 0 (0) |
| 2046 | -0.15 | 0.45 | 0.84 | 0 | -0.25 | -0.05 | -0.04 | 12.27 | 4.41 | -3.96 | -13.84 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.31 |
| DL | 26.32 |
| Edge | 25.66 |
| FB | 26.47 |
| K | 28.98 |
| LB | 25.34 |
| LS | 29.17 |
| OL | 26.71 |
| P | 29.59 |
| QB | 27.95 |
| RB | 24.99 |
| S | 26.26 |
| ST | 29.25 |
| TE | 26.22 |
| WR | 25.81 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 26 | 2.78 | 0.98 |
| DL | 55 | 6.31 | 0.78 |
| Edge | 16 | 2.66 | 1.23 |
| FB | 28 | 0.61 | 0.38 |
| K | 27 | 0.89 | 0.34 |
| LB | 30 | 1.7 | 0.62 |
| LS | 11 | 0.47 | 0.41 |
| OL | 75 | 4.43 | 1.2 |
| P | 27 | 0.76 | 0.42 |
| QB | 30 | 12.91 | 1.35 |
| RB | 12 | 0.99 | 0.66 |
| S | 31 | 1.88 | 0.76 |
| TE | 39 | 1.37 | 0.68 |
| WR | 27 | 2.25 | 0.75 |
