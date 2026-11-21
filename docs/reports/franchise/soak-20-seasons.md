# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.38 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.11 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.49 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.02 | 3-6 | ok |
| ages | Share aged 35+ (%) | 0.98 | 1-2.5 | **watch** |
| ages | Oldest active | 38.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.24 | 25-25.8 | ok |
| ages | LS mean age | 27.92 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.27 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.66 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=322) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=244) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=189) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=214) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=362) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=119) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=237) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=259) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=186) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=314) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 87.56 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.33 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 68.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 1.80 | 2-6 | **watch** |
| churn | All trades a year | 106.40 | 85-110 | ok |
| churn | Free-agent signings a year | 908.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 2.00 | 2-6 | ok |
| owner | GMs fired a year | 5.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.22 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.57 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.95 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 11.86 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.69 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.04 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.78 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.64 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.35 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 29.24 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.86 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.87 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.79 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.26 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 47.52 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.79 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.63 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.94 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.10 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 90.67 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 153.39 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.84 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 84.11 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.82 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.79 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.72 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.54 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.88 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.34 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 91.07 | 60-90 | **watch** |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.35 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.63 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 2.00 | 0-0 | **watch** |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share) | 0.45 | 0.5-1 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.67 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.20 | 0-2 | ok |
| ai | Top-10 QB / WR / CB reaching free agency (%) | 11.00 | 0-5 | **watch** |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.84 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 25.56 | 25-35 | ok |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 265.71 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.00 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 11.05 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 14.60 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 11.53 | 6-10 | **watch** |
| league | Headlines naming a low-profile player (public profile under a starter's) | 3.00 | 0-0 | **watch** |
| league | Injury-report bends, share of listed players (%; about 10) | 10.26 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 16.00 | 0-10 | **watch** |
| fog | Waiver claims a season (about 230) | 324.45 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 105.65 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 55.81 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 7.00 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 10.61 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -2.06 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 81.00 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.19 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 61.77 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.21 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 68.60 | 60-72 | ok |
| health | Rostered players rated 90+ | 14.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.20 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.50 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.55 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.95 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 49.03 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 27.13 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.87 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.62 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.47 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.38 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.34 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.78 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.04 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 21.15 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.31 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 27.00 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.91 | 1.5-10 | ok |
| stars | Rostered players 85+ | 61.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 75.07 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.58 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 0.22 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.33 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.45 | 0.8-1.2 | **watch** |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.74 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.39 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 1.42 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 0.84 | 0.5-0.9 | ok |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.79 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 280.60 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 52.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.33 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.14 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.98 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 13.50 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 1.00 | 3-5 | **watch** |
| trend | Mean age change a season | -0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.07 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.03 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.42 | 27.53 | 22.64 | 6.31 | 1 | 40 | 12.69 | 69.39 | 14 | 0 | 95.36 | 9.94 | 0 | 3 | 46 | 1 | 0 (0, 0) |
| 2028 | 25.92 | 26.83 | 16.21 | 3.95 | 0 | 37 | 9.06 | 69.37 | 18 | 0 | 95.93 | 12.53 | 0 | 775 | 102 | 3 | 395 (32, 10) |
| 2029 | 25.92 | 26.69 | 14.92 | 3.66 | 0 | 38 | 9.31 | 69.5 | 16 | 0 | 94.94 | 11.62 | 0 | 908 | 59 | 1 | 226 (29, 7) |
| 2030 | 25.91 | 26.67 | 13.33 | 3.07 | 0 | 38 | 9.41 | 69.59 | 13 | 0 | 93.17 | 10.38 | 0 | 797 | 53 | 1 | 255 (27, 5) |
| 2031 | 26.08 | 26.69 | 11.79 | 3.18 | 0 | 39 | 8.91 | 69.66 | 12 | 0 | 93.85 | 13.22 | 0 | 818 | 68 | 4 | 283 (26, 3) |
| 2032 | 26.28 | 26.91 | 11.32 | 3.42 | 0 | 38 | 8.81 | 69.78 | 10 | 0 | 92.83 | 12.13 | 0 | 754 | 63 | 4 | 316 (27, 3) |
| 2033 | 26.38 | 27.01 | 10.85 | 2.54 | 0 | 36 | 9.34 | 69.46 | 8 | 0 | 92.84 | 12.48 | 0 | 817 | 57 | 7 | 334 (27, 3) |
| 2034 | 26.41 | 26.99 | 11.38 | 1.95 | 0 | 37 | 10.31 | 69.3 | 11 | 0 | 91.99 | 11.12 | 0 | 872 | 72 | 3 | 328 (27.5, 3) |
| 2035 | 26.39 | 27.01 | 12.32 | 2 | 0 | 36 | 10.09 | 69.3 | 13 | 0 | 92.13 | 14.53 | 0 | 934 | 73 | 4 | 339 (28, 3) |
| 2036 | 26.49 | 27.24 | 15.74 | 2.24 | 0 | 37 | 9.34 | 69.19 | 9 | 0 | 91.04 | 14.12 | 0 | 908 | 60 | 3 | 352 (28, 3) |
| 2037 | 26.45 | 27.26 | 16.21 | 2.59 | 0 | 38 | 9.75 | 68.92 | 6 | 0 | 89.56 | 12.71 | 0 | 927 | 69 | 5 | 337 (28, 3) |
| 2038 | 26.35 | 27.18 | 15.15 | 2.95 | 0 | 39 | 10.88 | 68.77 | 11 | 0 | 90.44 | 13.13 | 0 | 911 | 72 | 3 | 355 (28, 3) |
| 2039 | 26.43 | 27.05 | 14.56 | 3.3 | 0 | 36 | 9.53 | 68.91 | 13 | 0 | 88.94 | 14.07 | 0 | 832 | 72 | 2 | 326 (28, 3) |
| 2040 | 26.3 | 26.97 | 13.92 | 3.48 | 0 | 37 | 10.88 | 68.69 | 15 | 0 | 86.69 | 13.5 | 0 | 869 | 66 | 3 | 322 (27, 3) |
| 2041 | 26.42 | 27.02 | 14.21 | 3.01 | 0 | 37 | 9.22 | 68.63 | 18 | 0 | 89.57 | 11.8 | 0 | 925 | 69 | 5 | 293 (28, 3) |
| 2042 | 26.45 | 27.14 | 14.68 | 3.3 | 0 | 38 | 10.34 | 68.61 | 14 | 0 | 85.89 | 13.64 | 0 | 971 | 56 | 3 | 308 (28, 3) |
| 2043 | 26.41 | 27.12 | 14.74 | 3.24 | 0 | 39 | 10.41 | 68.57 | 12 | 0 | 88.06 | 12.12 | 0 | 941 | 84 | 2 | 306 (28, 3) |
| 2044 | 26.29 | 27.05 | 14.15 | 2.54 | 0 | 38 | 11.28 | 68.48 | 9 | 0 | 87.77 | 12.91 | 0 | 897 | 71 | 3 | 324 (27, 3) |
| 2045 | 26.35 | 27.13 | 14.56 | 2.83 | 0 | 39 | 9.53 | 68.63 | 15 | 0 | 87.72 | 10 | 0 | 861 | 60 | 1 | 334 (27, 3) |
| 2046 | 26.38 | 27.12 | 14.33 | 3.18 | 0 | 37 | 9.78 | 68.71 | 20 | 0 | 88.35 | 12.98 | 0 | 872 | 81 | 1 | 304 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 10-12, aggressive >= 15. Over 20 seasons: 324.45 claims and 105.65 trades a season; 55.81 % of acquisitions worse than the read (mean read minus truth 0.52).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 208 | 7.75 | 2.42 | 2115 | 51.25 | -0.01 |
| middle | 181 | 10.1 | 3.87 | 2529 | 55.4 | 0.52 |
| aggressive | 140 | 12.7 | 4.47 | 2404 | 61.86 | 1.2 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 45 | 0 | 1 | 36 | 1 | 0 | 7 | 0 | 0, 0 |
| 2028 | 98 | 8 | 4 | 36 | 2 | 1 | 7 | 0 | 0, 0 |
| 2029 | 56 | 8 | 3 | 36 | 0 | 1 | 8 | 1 | 0, 0 |
| 2030 | 52 | 8 | 1 | 36 | 0 | 1 | 22 | 9 | 0, 0 |
| 2031 | 60 | 14 | 8 | 36 | 0 | 4 | 14 | 9 | 1, 0 |
| 2032 | 59 | 10 | 4 | 36 | 1 | 3 | 10 | 12 | 0, 0 |
| 2033 | 55 | 17 | 2 | 36 | 0 | 7 | 13 | 12 | 0, 0 |
| 2034 | 67 | 9 | 5 | 36 | 0 | 3 | 5 | 7 | 0, 0 |
| 2035 | 67 | 13 | 6 | 36 | 0 | 4 | 7 | 6 | 2, 0 |
| 2036 | 57 | 12 | 3 | 36 | 0 | 3 | 10 | 8 | 0, 0 |
| 2037 | 68 | 12 | 1 | 36 | 0 | 5 | 13 | 9 | 0, 0 |
| 2038 | 70 | 12 | 2 | 36 | 0 | 3 | 18 | 11 | 0, 0 |
| 2039 | 69 | 12 | 3 | 36 | 0 | 2 | 11 | 14 | 4, 0 |
| 2040 | 66 | 24 | 0 | 36 | 0 | 3 | 11 | 15 | 0, 0 |
| 2041 | 69 | 14 | 0 | 36 | 0 | 5 | 15 | 24 | 0, 0 |
| 2042 | 53 | 11 | 3 | 36 | 0 | 3 | 10 | 16 | 0, 0 |
| 2043 | 84 | 11 | 0 | 36 | 0 | 2 | 14 | 17 | 2, 0 |
| 2044 | 69 | 9 | 2 | 36 | 0 | 3 | 7 | 9 | 0, 0 |
| 2045 | 57 | 15 | 3 | 36 | 0 | 1 | 16 | 21 | 0, 0 |
| 2046 | 80 | 9 | 1 | 36 | 0 | 1 | 11 | 19 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 196 | 7.96 | 6.71 | 0.91 | 3.33 | 7.26 | 84.2 / 28.8 |
| DL | 280 | 11.41 | 9.26 | 0.81 | 4.47 | 9.86 | 86.6 / 30.4 |
| Edge | 179 | 8.11 | 7.25 | 0.43 | 4.25 | 6.83 | 78 / 28.6 |
| FB | 75 | 0.87 | 0.8 | 0.43 | 0.71 | 0.58 | 75.2 / 28 |
| K | 127 | 1.64 | 1.47 | 0.65 | 1.16 | 1.98 | 88.2 / 35.4 |
| LB | 158 | 4.05 | 3.51 | 0.5 | 2.09 | 3.09 | 78.4 / 27.6 |
| LS | 69 | 0.67 | 0.62 | 0.42 | 0.57 | 0.41 | 75.8 / 32.4 |
| OL | 347 | 8.59 | 7.35 | 0.96 | 3.14 | 7.9 | 87 / 31.4 |
| P | 141 | 1.12 | 0.97 | 0.48 | 0.76 | 0.85 | 80.2 / 32.4 |
| QB | 144 | 21.98 | 19.86 | 0.89 | 11.93 | 19.45 | 89.6 / 32 |
| RB | 163 | 3.14 | 2.5 | 0.35 | 1.13 | 3.56 | 78.6 / 28 |
| S | 218 | 4.91 | 4.19 | 0.7 | 2.34 | 4.9 | 81.8 / 31.2 |
| TE | 183 | 2.91 | 2.31 | 0.47 | 1.21 | 2.8 | 78 / 31.6 |
| WR | 200 | 7.77 | 6.72 | 1.2 | 3.77 | 7 | 79.6 / 28.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 12 | 13 |
| 2029 | 16 | 12 | 21 |
| 2030 | 10 | 9 | 9 |
| 2031 | 15 | 10 | 24 |
| 2032 | 16 | 10 | 13 |
| 2033 | 16 | 6 | 17 |
| 2034 | 15 | 0 | 18 |
| 2035 | 6 | 6 | 18 |
| 2036 | 9 | 4 | 22 |
| 2037 | 8 | 4 | 12 |
| 2038 | 9 | 4 | 17 |
| 2039 | 9 | 3 | 23 |
| 2040 | 5 | 2 | 13 |
| 2041 | 6 | 2 | 8 |
| 2042 | 5 | 6 | 21 |
| 2043 | 8 | 6 | 20 |
| 2044 | 7 | 4 | 14 |
| 2045 | 11 | 5 | 12 |
| 2046 | 9 | 3 | 19 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 216 | 2.68 | 65 | 143 | 0 | 0 | 2 | 2 | 4 |
| 2029 | 202 | 5.11 | 57 | 132 | 1 | 0 | 1 | 0 | 11 |
| 2030 | 175 | 5.13 | 47 | 102 | 1 | 0 | 1 | 3 | 21 |
| 2031 | 141 | 4.07 | 34 | 100 | 0 | 2 | 1 | 0 | 4 |
| 2032 | 145 | 5.1 | 19 | 74 | 0 | 13 | 0 | 2 | 37 |
| 2033 | 141 | 2.58 | 22 | 100 | 0 | 0 | 1 | 4 | 14 |
| 2034 | 135 | 3.06 | 19 | 107 | 0 | 1 | 0 | 2 | 6 |
| 2035 | 140 | 2.12 | 20 | 112 | 0 | 2 | 0 | 1 | 5 |
| 2036 | 176 | 6.25 | 38 | 131 | 0 | 0 | 4 | 0 | 3 |
| 2037 | 179 | 2.92 | 46 | 127 | 0 | 0 | 3 | 0 | 3 |
| 2038 | 178 | 7.16 | 52 | 120 | 1 | 0 | 0 | 1 | 4 |
| 2039 | 147 | 7.1 | 51 | 92 | 0 | 0 | 1 | 0 | 3 |
| 2040 | 171 | 7.63 | 62 | 103 | 2 | 0 | 0 | 0 | 4 |
| 2041 | 169 | 3.93 | 52 | 110 | 0 | 0 | 0 | 0 | 7 |
| 2042 | 169 | 17.97 | 47 | 116 | 0 | 0 | 0 | 0 | 6 |
| 2043 | 168 | 4.39 | 47 | 115 | 0 | 0 | 0 | 0 | 6 |
| 2044 | 167 | 2.06 | 39 | 113 | 2 | 0 | 0 | 0 | 13 |
| 2045 | 146 | 2.31 | 45 | 97 | 1 | 0 | 0 | 0 | 3 |
| 2046 | 137 | 3.75 | 52 | 83 | 0 | 1 | 0 | 0 | 1 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | -0.01 | 0.42 | 0.72 | 0 | -0.25 | -0.04 | 0.29 | 10.55 | 6.19 | -5.32 | -12.57 | 0 | 0 (0) |
| 2029 | 0.13 | 0.47 | 0.83 | 0 | -0.23 | -0.03 | -0.01 | 10.79 | 4.18 | -3.42 | -12.44 | 0 | 0 (0) |
| 2030 | 0.08 | 0.49 | 0.84 | 0 | -0.23 | -0.03 | -0.08 | 10.97 | 5.07 | -3.07 | -13.87 | 0 | 0 (0) |
| 2031 | 0.07 | 0.47 | 0.82 | 0 | -0.22 | -0.01 | 0.03 | 10.27 | 5.32 | -2.93 | -13.68 | 0 | 0 (0) |
| 2032 | 0.12 | 0.47 | 0.8 | 0 | -0.25 | -0.03 | 0.04 | 10.07 | 5.62 | -2.59 | -14 | 0 | 0 (0) |
| 2033 | -0.32 | 0.43 | 0.76 | 0 | -0.26 | -0.04 | -0.02 | 10.72 | 5.68 | -3.79 | -13.8 | 0 | 0 (0) |
| 2034 | -0.16 | 0.41 | 0.74 | 0 | -0.26 | -0.03 | -0.03 | 11.95 | 6.34 | -3.48 | -15.8 | 0 | 0 (0) |
| 2035 | -0 | 0.43 | 0.79 | 0 | -0.25 | -0.03 | 0.01 | 11.72 | 6.17 | -3.54 | -15.3 | 0 | 0 (0) |
| 2036 | -0.11 | 0.44 | 0.81 | 0 | -0.28 | -0.03 | 0.01 | 10.68 | 6 | -3.4 | -14.34 | 0 | 0 (0) |
| 2037 | -0.26 | 0.44 | 0.8 | 0 | -0.28 | -0.04 | 0.01 | 11.22 | 5.9 | -3.53 | -14.8 | 0 | 0 (0) |
| 2038 | -0.15 | 0.43 | 0.79 | 0 | -0.27 | -0.03 | -0.01 | 12.63 | 5.24 | -4.31 | -14.6 | 0 | 0 (0) |
| 2039 | 0.14 | 0.44 | 0.83 | 0 | -0.27 | -0.04 | 0.02 | 10.98 | 5.13 | -3.39 | -13.58 | 0 | 0 (0) |
| 2040 | -0.22 | 0.44 | 0.82 | 0 | -0.25 | -0.03 | 0.02 | 12.6 | 5.17 | -3.91 | -15.1 | 0 | 0 (0) |
| 2041 | -0.07 | 0.43 | 0.84 | 0 | -0.25 | -0.03 | -0 | 10.35 | 6.52 | -3.23 | -14.7 | 0 | 0 (0) |
| 2042 | -0.01 | 0.41 | 0.82 | 0 | -0.25 | -0.03 | 0.01 | 11.88 | 5.05 | -3.02 | -14.89 | 0 | 0 (0) |
| 2043 | -0.04 | 0.44 | 0.8 | 0 | -0.25 | -0.03 | -0.02 | 11.92 | 5.03 | -3.64 | -14.3 | 0 | 0 (0) |
| 2044 | -0.09 | 0.43 | 0.8 | 0 | -0.23 | -0.03 | 0.02 | 12.95 | 4.45 | -3.16 | -15.33 | 0 | 0 (0) |
| 2045 | 0.16 | 0.44 | 0.83 | 0 | -0.24 | -0.04 | 0.01 | 10.93 | 6.15 | -3.17 | -14.75 | 0 | 0 (0) |
| 2046 | 0.08 | 0.43 | 0.83 | 0 | -0.25 | -0.03 | -0.03 | 11.35 | 5.55 | -3.3 | -14.47 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 24.94 |
| DL | 26.24 |
| Edge | 25.31 |
| FB | 26.94 |
| K | 27.25 |
| LB | 25.25 |
| LS | 28.38 |
| OL | 26.99 |
| P | 27.82 |
| QB | 28.89 |
| RB | 25.22 |
| S | 26.51 |
| ST | 27.71 |
| TE | 27.09 |
| WR | 25.96 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 36 | 4.74 | 1.19 |
| DL | 48 | 6.17 | 0.45 |
| Edge | 43 | 5.07 | 0.3 |
| FB | 15 | 0.85 | 0.6 |
| K | 23 | 1.16 | 0.73 |
| LB | 31 | 2.25 | 0.63 |
| LS | 18 | 0.62 | 0.52 |
| OL | 68 | 8.04 | 0.97 |
| P | 26 | 0.84 | 0.49 |
| QB | 26 | 18.26 | 1.48 |
| RB | 34 | 1.48 | 0.39 |
| S | 54 | 2.95 | 0.77 |
| TE | 45 | 1.38 | 0.41 |
| WR | 41 | 6.07 | 1.18 |
