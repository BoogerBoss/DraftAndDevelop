# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.37 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.23 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.67 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.51 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.18 | 1-2.5 | ok |
| ages | Oldest active | 38.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.29 | 25-25.8 | ok |
| ages | LS mean age | 28.22 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.75 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.69 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=304) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=245) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=182) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=232) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=350) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=95) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=221) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=243) | 28.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=173) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=297) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 82.31 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 20.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.58 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 51.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 1.20 | 2-6 | **watch** |
| churn | All trades a year | 88.60 | 85-110 | ok |
| churn | Free-agent signings a year | 713.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 1.40 | 2-6 | **watch** |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.28 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.48 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.34 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.80 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.42 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.78 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.40 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.35 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 29.12 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.82 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.94 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.88 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.38 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 41.90 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.72 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.92 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.14 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.14 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 90.83 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 153.67 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.36 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 84.13 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.88 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.78 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.71 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.54 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.81 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.31 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 91.01 | 60-90 | **watch** |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.20 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.61 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 268.25 | 180-280 | ok |
| fog | Trades a season (about 90) | 84.75 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 52.92 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 7.93 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 12.88 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -2.49 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 80.24 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.19 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 61.77 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.09 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 68.90 | 60-72 | ok |
| health | Rostered players rated 90+ | 15.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.60 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.95 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.35 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.70 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.95 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 27.13 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.87 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.62 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.47 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 0.87 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.02 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.31 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.78 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 21.15 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.31 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 27.00 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.91 | 1.5-10 | ok |
| stars | Rostered players 85+ | 61.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.04 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.64 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 0.25 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.35 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.57 | 0.8-1.2 | **watch** |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 2.83 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.43 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 1.05 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 0.94 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.70 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 284.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.76 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.85 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.06 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 15.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.50 | 3-5 | ok |
| trend | Mean age change a season | 0.00 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | 0.01 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.06 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.95 | 27.27 | 18.69 | 4.19 | 1 | 40 | 15.13 | 69.04 | 15 | 0 | 94.98 | 7.8 | 0 | 5 | 34 | 1 | 0 (0, 0) |
| 2028 | 25.82 | 26.87 | 16.51 | 4.42 | 0 | 39 | 10.38 | 69.24 | 17 | 0 | 95.28 | 9.15 | 0 | 720 | 82 | 1 | 414 (32, 10) |
| 2029 | 25.83 | 26.83 | 15.45 | 4.13 | 0 | 38 | 10.47 | 69.36 | 16 | 0 | 94.14 | 7.46 | 0 | 756 | 32 | 1 | 236 (28, 6) |
| 2030 | 26.03 | 26.82 | 15.04 | 4.95 | 0 | 38 | 10.31 | 69.72 | 15 | 0 | 93.33 | 8.65 | 0 | 643 | 48 | 3 | 281 (26, 3) |
| 2031 | 26.16 | 26.99 | 13.97 | 4.6 | 0 | 39 | 9.63 | 69.94 | 13 | 0 | 93.9 | 9.03 | 0 | 686 | 48 | 4 | 305 (26, 3) |
| 2032 | 26.4 | 27.13 | 12.91 | 4.89 | 1 | 40 | 8.63 | 70.05 | 12 | 0 | 95.44 | 10.25 | 0 | 695 | 48 | 5 | 298 (27, 3) |
| 2033 | 26.48 | 27.17 | 10.91 | 3.95 | 1 | 41 | 9.63 | 69.93 | 8 | 0 | 95.17 | 9.82 | 0 | 696 | 33 | 9 | 319 (27, 3) |
| 2034 | 26.56 | 27.22 | 12.44 | 3.66 | 2 | 42 | 10.16 | 69.92 | 12 | 0 | 95.31 | 7.87 | 0 | 676 | 35 | 9 | 320 (28, 3) |
| 2035 | 26.49 | 27.38 | 13.5 | 2.95 | 0 | 39 | 10.66 | 69.67 | 15 | 0 | 93.28 | 9.22 | 0 | 689 | 33 | 5 | 334 (28, 3) |
| 2036 | 26.51 | 27.38 | 15.98 | 2.42 | 1 | 40 | 9.75 | 69.36 | 12 | 0 | 92.17 | 8.48 | 0 | 678 | 28 | 4 | 337 (28, 4) |
| 2037 | 26.46 | 27.47 | 15.98 | 2.89 | 1 | 41 | 10.59 | 69.13 | 10 | 0 | 89.18 | 9.92 | 0 | 638 | 45 | 5 | 303 (28, 3) |
| 2038 | 26.37 | 27.3 | 14.68 | 3.07 | 0 | 38 | 11.5 | 69.01 | 9 | 0 | 89.67 | 10.69 | 0 | 693 | 59 | 3 | 348 (28, 3) |
| 2039 | 26.33 | 27.3 | 14.68 | 3.36 | 0 | 39 | 10.72 | 68.88 | 9 | 0 | 89.05 | 10.42 | 0 | 692 | 42 | 2 | 305 (28, 3) |
| 2040 | 26.24 | 27.07 | 14.03 | 3.42 | 1 | 40 | 11.25 | 68.91 | 14 | 0 | 86.61 | 9.18 | 0 | 651 | 52 | 1 | 282 (28, 3) |
| 2041 | 26.4 | 27.15 | 14.15 | 3.48 | 1 | 41 | 9.41 | 68.9 | 14 | 0 | 86.51 | 7.7 | 0 | 670 | 43 | 1 | 311 (28, 2) |
| 2042 | 26.38 | 27.25 | 14.33 | 3.42 | 0 | 37 | 10.78 | 68.82 | 17 | 0 | 86.58 | 8.38 | 0 | 695 | 52 | 0 | 306 (28, 3) |
| 2043 | 26.38 | 27.2 | 14.56 | 4.01 | 0 | 38 | 10.75 | 68.8 | 13 | 0 | 84.13 | 8.96 | 0 | 773 | 51 | 2 | 289 (28, 3) |
| 2044 | 26.34 | 27.18 | 15.15 | 2.95 | 0 | 38 | 11.38 | 68.88 | 13 | 0 | 81.92 | 9.05 | 0 | 745 | 46 | 4 | 318 (27, 3) |
| 2045 | 26.37 | 27.22 | 14.5 | 3.42 | 0 | 39 | 10.19 | 69.03 | 14 | 0 | 79.77 | 8.14 | 0 | 681 | 58 | 1 | 318 (28, 2.5) |
| 2046 | 26.4 | 27.29 | 14.8 | 3.77 | 0 | 38 | 10.63 | 68.99 | 20 | 0 | 79.13 | 8.36 | 0 | 671 | 56 | 0 | 313 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-11, aggressive >= 15. Over 20 seasons: 268.25 claims and 84.75 trades a season; 52.92 % of acquisitions worse than the read (mean read minus truth 0.34).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 135 | 5.38 | 1.8 | 969 | 45.51 | -0.73 |
| middle | 158 | 7.68 | 2.35 | 1586 | 53.53 | 0.37 |
| aggressive | 136 | 11.4 | 3.71 | 2055 | 58.39 | 0.98 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 33 | 0 | 1 | 36 | 0 | 1 | 9 | 0 | 0, 0 |
| 2028 | 78 | 15 | 4 | 36 | 0 | 1 | 6 | 3 | 0, 0 |
| 2029 | 30 | 2 | 2 | 36 | 0 | 1 | 7 | 0 | 0, 0 |
| 2030 | 44 | 4 | 4 | 36 | 0 | 3 | 18 | 5 | 0, 0 |
| 2031 | 46 | 4 | 2 | 36 | 0 | 4 | 16 | 2 | 3, 0 |
| 2032 | 44 | 5 | 4 | 36 | 0 | 5 | 7 | 4 | 0, 0 |
| 2033 | 27 | 8 | 6 | 36 | 1 | 8 | 12 | 0 | 0, 0 |
| 2034 | 33 | 7 | 2 | 36 | 1 | 8 | 7 | 0 | 0, 0 |
| 2035 | 30 | 7 | 3 | 36 | 0 | 5 | 5 | 0 | 1, 0 |
| 2036 | 26 | 1 | 2 | 36 | 0 | 4 | 8 | 2 | 0, 0 |
| 2037 | 41 | 10 | 4 | 36 | 0 | 5 | 17 | 17 | 0, 0 |
| 2038 | 54 | 6 | 5 | 36 | 0 | 3 | 16 | 10 | 0, 0 |
| 2039 | 39 | 11 | 3 | 36 | 0 | 2 | 7 | 12 | 3, 0 |
| 2040 | 52 | 16 | 0 | 36 | 0 | 1 | 15 | 19 | 0, 0 |
| 2041 | 42 | 6 | 1 | 36 | 1 | 0 | 17 | 35 | 0, 0 |
| 2042 | 48 | 15 | 4 | 36 | 0 | 0 | 14 | 43 | 0, 0 |
| 2043 | 50 | 13 | 1 | 36 | 0 | 2 | 13 | 34 | 2, 0 |
| 2044 | 45 | 11 | 1 | 36 | 0 | 4 | 9 | 35 | 0, 0 |
| 2045 | 58 | 15 | 0 | 36 | 0 | 1 | 17 | 46 | 0, 0 |
| 2046 | 56 | 9 | 0 | 36 | 0 | 0 | 9 | 54 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 155 | 4.53 | 3.92 | 0.86 | 2.25 | 4.23 | 78.4 / 28.6 |
| DL | 273 | 6.92 | 6.16 | 1.15 | 3.78 | 7.31 | 84.4 / 30 |
| Edge | 157 | 4.65 | 4.36 | 0.82 | 3.07 | 4.67 | 75.2 / 29 |
| FB | 78 | 0.65 | 0.61 | 0.39 | 0.56 | 0.59 | 77.4 / 28.8 |
| K | 125 | 1.09 | 1.01 | 0.38 | 0.78 | 1.03 | 78.4 / 32.2 |
| LB | 154 | 2.45 | 2.14 | 0.59 | 1.52 | 2.55 | 77.2 / 28.6 |
| LS | 52 | 0.49 | 0.47 | 0.4 | 0.47 | 0.37 | 75 / 33.2 |
| OL | 273 | 5.72 | 5.18 | 1.28 | 2.78 | 6.62 | 85.8 / 32.4 |
| P | 108 | 0.9 | 0.8 | 0.37 | 0.6 | 0.89 | 82.6 / 30.6 |
| QB | 172 | 18.04 | 15.83 | 0.6 | 7.62 | 17.24 | 90.2 / 31.8 |
| RB | 64 | 2.57 | 1.83 | 0.41 | 0.96 | 2.94 | 78.2 / 27.8 |
| S | 141 | 3.89 | 3.4 | 0.99 | 2.64 | 4.36 | 81.6 / 30.6 |
| TE | 141 | 2.54 | 2.17 | 0.57 | 1.4 | 2.89 | 79.8 / 30.4 |
| WR | 219 | 4.9 | 4.37 | 0.73 | 2.74 | 4.91 | 77 / 28 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 15 | 16 |
| 2029 | 16 | 12 | 23 |
| 2030 | 14 | 4 | 14 |
| 2031 | 15 | 7 | 23 |
| 2032 | 16 | 8 | 17 |
| 2033 | 10 | 5 | 14 |
| 2034 | 12 | 3 | 21 |
| 2035 | 6 | 1 | 18 |
| 2036 | 6 | 4 | 17 |
| 2037 | 7 | 5 | 12 |
| 2038 | 9 | 3 | 26 |
| 2039 | 6 | 5 | 20 |
| 2040 | 8 | 2 | 10 |
| 2041 | 4 | 2 | 14 |
| 2042 | 3 | 2 | 18 |
| 2043 | 10 | 2 | 23 |
| 2044 | 5 | 3 | 15 |
| 2045 | 7 | 1 | 16 |
| 2046 | 7 | 0 | 23 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 196 | 5.79 | 67 | 105 | 20 | 1 | 0 | 0 | 3 |
| 2029 | 194 | 9.77 | 51 | 90 | 13 | 4 | 0 | 0 | 36 |
| 2030 | 189 | 4.22 | 37 | 110 | 4 | 0 | 2 | 1 | 35 |
| 2031 | 164 | 0 | 44 | 79 | 6 | 3 | 1 | 4 | 27 |
| 2032 | 151 | 0.51 | 28 | 79 | 4 | 5 | 1 | 5 | 29 |
| 2033 | 138 | 9 | 23 | 79 | 2 | 4 | 2 | 0 | 28 |
| 2034 | 139 | 0.31 | 18 | 78 | 13 | 0 | 1 | 1 | 28 |
| 2035 | 168 | 18.59 | 38 | 76 | 5 | 2 | 0 | 0 | 47 |
| 2036 | 166 | 6.47 | 60 | 76 | 5 | 0 | 2 | 2 | 21 |
| 2037 | 156 | 12.97 | 67 | 57 | 3 | 0 | 1 | 3 | 25 |
| 2038 | 166 | 2.43 | 60 | 69 | 8 | 1 | 0 | 0 | 28 |
| 2039 | 149 | 0.41 | 54 | 76 | 5 | 0 | 0 | 0 | 14 |
| 2040 | 163 | 14.5 | 63 | 69 | 9 | 0 | 0 | 2 | 20 |
| 2041 | 155 | 6.5 | 60 | 53 | 14 | 1 | 1 | 1 | 25 |
| 2042 | 178 | 15.18 | 70 | 56 | 11 | 0 | 1 | 0 | 40 |
| 2043 | 172 | 15.47 | 62 | 75 | 6 | 0 | 1 | 1 | 27 |
| 2044 | 167 | 1.7 | 57 | 87 | 6 | 0 | 1 | 0 | 16 |
| 2045 | 141 | 3.66 | 55 | 75 | 2 | 0 | 0 | 1 | 8 |
| 2046 | 141 | 2.21 | 48 | 71 | 9 | 0 | 1 | 0 | 12 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.2 | 0.44 | 0.77 | 0 | -0.27 | -0.05 | 0.34 | 11.76 | 3.51 | -4.27 | -12.03 | 0 | 0 (0) |
| 2029 | 0.12 | 0.48 | 0.83 | 0 | -0.24 | -0.04 | -0 | 11.81 | 3.13 | -2.75 | -13.11 | 0 | 0 (0) |
| 2030 | 0.36 | 0.49 | 0.83 | 0 | -0.26 | -0.05 | -0.04 | 11.8 | 3.96 | -3.04 | -13.33 | 0 | 0 (0) |
| 2031 | 0.22 | 0.48 | 0.84 | 0 | -0.24 | -0.03 | 0.06 | 10.92 | 4.42 | -3.21 | -13.02 | 0 | 0 (0) |
| 2032 | 0.11 | 0.49 | 0.81 | 0 | -0.28 | -0.04 | 0.02 | 9.72 | 4.76 | -2.59 | -12.77 | 0 | 0 (0) |
| 2033 | -0.12 | 0.45 | 0.77 | 0 | -0.27 | -0.04 | -0 | 10.94 | 4.58 | -3.44 | -13.12 | 0 | 0 (0) |
| 2034 | -0 | 0.41 | 0.74 | 0 | -0.29 | -0.03 | -0 | 11.69 | 5 | -3.33 | -14.19 | 0 | 0 (0) |
| 2035 | -0.25 | 0.42 | 0.76 | 0 | -0.29 | -0.03 | 0.02 | 12.21 | 5.12 | -3.96 | -14.5 | 0 | 0 (0) |
| 2036 | -0.32 | 0.44 | 0.79 | 0 | -0.3 | -0.04 | 0.01 | 10.97 | 5.49 | -4.35 | -13.33 | 0 | 0 (0) |
| 2037 | -0.22 | 0.44 | 0.8 | 0 | -0.32 | -0.05 | 0.03 | 12 | 5.05 | -3.11 | -15.07 | 0 | 0 (0) |
| 2038 | -0.12 | 0.42 | 0.78 | 0 | -0.27 | -0.03 | 0.01 | 13.19 | 4.85 | -3.96 | -15.12 | 0 | 0 (0) |
| 2039 | -0.13 | 0.45 | 0.83 | 0 | -0.28 | -0.04 | 0.06 | 12.12 | 4.86 | -3.69 | -14.45 | 0 | 0 (0) |
| 2040 | 0.03 | 0.44 | 0.84 | 0 | -0.27 | -0.03 | 0.03 | 12.8 | 5.33 | -3.47 | -15.64 | 0 | 0 (0) |
| 2041 | -0 | 0.44 | 0.86 | 0 | -0.28 | -0.03 | 0.04 | 10.41 | 5.53 | -3.43 | -13.53 | 0 | 0 (0) |
| 2042 | -0.09 | 0.42 | 0.83 | 0 | -0.28 | -0.04 | 0.02 | 12.17 | 4.56 | -3.89 | -13.88 | 0 | 0 (0) |
| 2043 | -0.02 | 0.44 | 0.82 | 0 | -0.27 | -0.04 | 0 | 12.14 | 5.01 | -3.39 | -14.74 | 0 | 0 (0) |
| 2044 | 0.08 | 0.44 | 0.8 | 0 | -0.26 | -0.05 | 0.01 | 12.98 | 4.24 | -3.54 | -14.54 | 0 | 0 (0) |
| 2045 | 0.15 | 0.44 | 0.85 | 0 | -0.28 | -0.05 | 0.05 | 11.53 | 4.44 | -3.1 | -13.74 | 0 | 0 (0) |
| 2046 | -0.04 | 0.44 | 0.84 | 0 | -0.3 | -0.06 | -0.01 | 12.11 | 3.72 | -3.83 | -12.96 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.35 |
| DL | 26.43 |
| Edge | 25.86 |
| FB | 26.81 |
| K | 29.09 |
| LB | 25.65 |
| LS | 27.74 |
| OL | 26.78 |
| P | 29.21 |
| QB | 28.01 |
| RB | 25.22 |
| S | 26.7 |
| ST | 28.9 |
| TE | 26.41 |
| WR | 25.95 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 23 | 3.59 | 1.09 |
| DL | 40 | 5.44 | 0.87 |
| Edge | 32 | 3.74 | 0.72 |
| FB | 19 | 0.62 | 0.5 |
| K | 23 | 0.76 | 0.48 |
| LB | 29 | 1.71 | 0.84 |
| LS | 15 | 0.48 | 0.42 |
| OL | 53 | 4 | 1.42 |
| P | 21 | 0.72 | 0.41 |
| QB | 30 | 15.05 | 1.21 |
| RB | 8 | 0.61 | 0.51 |
| S | 29 | 2.54 | 1.31 |
| TE | 39 | 1.7 | 0.57 |
| WR | 38 | 4.41 | 0.85 |
