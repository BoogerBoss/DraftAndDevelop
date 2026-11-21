# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.39 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.03 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.32 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.43 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.80 | 1-2.5 | **watch** |
| ages | Oldest active | 36.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.54 | 25-25.8 | ok |
| ages | LS mean age | 27.70 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.58 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.89 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=94) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=62) | 27.50 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=39) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=67) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=77) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=31) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=80) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=54) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=89) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.17 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.88 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 61.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.00 | 2-6 | ok |
| churn | All trades a year | 101.00 | 85-110 | ok |
| churn | Free-agent signings a year | 857.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.20 | 2-6 | ok |
| owner | GMs fired a year | 3.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.25 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.49 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.62 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.98 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.68 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.64 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.58 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.64 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 18.00 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.88 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.85 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.92 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.00 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.61 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.64 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.18 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.11 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.41 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.22 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.27 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.79 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.95 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.69 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.81 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.93 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.47 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.91 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.04 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.77 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 1.00 | 0-0 | **watch** |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share) | 0.47 | 0.5-1 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.68 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB reaching free agency (%) | 12.67 | 0-5 | **watch** |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.91 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 21.21 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 30.18 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.18 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 10.00 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 13.71 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 11.11 | 6-10 | **watch** |
| league | Headlines naming a low-profile player (public profile under a starter's) | 1.00 | 0-0 | **watch** |
| league | Injury-report bends, share of listed players (%; about 10) | 9.84 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 14.00 | 0-10 | **watch** |
| fog | Waiver claims a season (about 230) | 293.10 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 105.40 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 54.77 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.00 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 9.42 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -2.95 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 80.72 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.21 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.41 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.20 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.20 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.65 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.60 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.05 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.95 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.57 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.25 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.25 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.26 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 73.20 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.21 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.77 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.27 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.85 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.09 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.73 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.79 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.61 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.11 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.06 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 294.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 54.00 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.62 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.99 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.23 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 3.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 12.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 1.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.29 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.13 | -0.1-0.1 | **watch** |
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

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 16. Over 10 seasons: 293.1 claims and 105.4 trades a season; 54.77 % of acquisitions worse than the read (mean read minus truth 0.45).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 107 | 7.07 | 2.36 | 1009 | 51.04 | -0.03 |
| middle | 109 | 9.5 | 3.66 | 1435 | 54.43 | 0.44 |
| aggressive | 71 | 11.13 | 4.3 | 1095 | 60.46 | 1.05 |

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

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 140 | 7.69 | 6.27 | 1.12 | 3.18 | 7.34 | 85.2 / 28.6 |
| DL | 207 | 10.47 | 8.68 | 1.5 | 4.51 | 8.84 | 86.2 / 28.8 |
| Edge | 90 | 14.15 | 11.36 | 1.83 | 5.28 | 11.28 | 86.4 / 28.8 |
| FB | 53 | 0.74 | 0.7 | 0.48 | 0.66 | 0.54 | 74 / 28.4 |
| K | 57 | 1.6 | 1.45 | 0.74 | 1.3 | 1.54 | 83.8 / 33.2 |
| LB | 125 | 3.09 | 2.45 | 0.42 | 1.27 | 3.17 | 79.2 / 30.4 |
| LS | 36 | 0.6 | 0.57 | 0.43 | 0.55 | 0.38 | 74.4 / 31 |
| OL | 263 | 8.4 | 7.32 | 1.47 | 3.23 | 8.37 | 88.6 / 31 |
| P | 78 | 1.04 | 0.97 | 0.65 | 0.87 | 0.94 | 82.6 / 32.4 |
| QB | 79 | 7.64 | 6.08 | 1.7 | 4.44 | 9.17 | 78.6 / 30 |
| RB | 61 | 3.21 | 2.27 | 0.39 | 1.56 | 3.64 | 80 / 28 |
| S | 121 | 4.68 | 4.03 | 0.88 | 2.24 | 4.06 | 80 / 28.6 |
| TE | 88 | 3.58 | 2.78 | 0.65 | 1.65 | 3.53 | 81.6 / 31.6 |
| WR | 166 | 13.66 | 10.7 | 1.27 | 4.15 | 11.7 | 89.2 / 28.4 |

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

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.27 |
| DL | 26.33 |
| Edge | 26.27 |
| FB | 26.3 |
| K | 26.54 |
| LB | 25.12 |
| LS | 27.35 |
| OL | 26.96 |
| P | 26.63 |
| QB | 28.82 |
| RB | 25.52 |
| S | 26.4 |
| ST | 26.74 |
| TE | 27.56 |
| WR | 26.79 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 45 | 3.48 | 1.12 |
| DL | 54 | 8.65 | 1.68 |
| Edge | 30 | 6.17 | 1.69 |
| FB | 14 | 0.68 | 0.57 |
| K | 12 | 1.13 | 0.6 |
| LB | 29 | 1.57 | 0.41 |
| LS | 7 | 0.52 | 0.49 |
| OL | 64 | 6.84 | 1.51 |
| P | 14 | 0.7 | 0.43 |
| QB | 22 | 4.3 | 1.97 |
| RB | 21 | 2.15 | 0.44 |
| S | 27 | 2.91 | 0.92 |
| TE | 31 | 2.35 | 0.39 |
| WR | 44 | 7.9 | 1.54 |
