# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.35 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.20 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.86 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.14 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.11 | 1-2.5 | ok |
| ages | Oldest active | 38.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.37 | 25-25.8 | ok |
| ages | LS mean age | 28.45 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.69 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.78 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=299) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=246) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=182) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=231) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=355) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=92) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=222) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=260) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=167) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=303) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 78.22 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 26.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 8.37 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 50.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 1.60 | 2-6 | **watch** |
| churn | All trades a year | 88.00 | 85-110 | ok |
| churn | Free-agent signings a year | 699.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 1.40 | 2-6 | **watch** |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.83 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.78 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.86 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.06 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.92 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.56 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.65 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 29.30 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 18.02 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.88 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.82 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.72 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 48.12 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.60 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.68 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 2.05 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.34 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.12 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 90.96 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 153.56 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.37 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 84.10 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.88 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.76 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.68 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.54 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.66 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.30 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 90.97 | 60-90 | **watch** |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.19 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.63 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 272.75 | 180-280 | ok |
| fog | Trades a season (about 90) | 88.35 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 52.31 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 7.16 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 6.84 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -1.79 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 80.56 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.19 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 61.77 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.10 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 68.95 | 60-72 | ok |
| health | Rostered players rated 90+ | 16.80 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.50 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.53 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.18 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.80 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.90 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 27.13 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.87 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.62 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.47 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.84 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.34 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.27 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.64 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 21.15 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.31 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 27.00 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.91 | 1.5-10 | ok |
| stars | Rostered players 85+ | 65.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.20 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.64 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 0.23 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.22 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.55 | 0.8-1.2 | **watch** |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 2.70 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.30 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 1.28 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 0.50 | 0.5-0.9 | ok |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.82 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 305.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 49.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.78 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.12 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 5.41 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.50 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 13.50 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.50 | 3-5 | ok |
| trend | Mean age change a season | -0.01 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.02 | -0.4-0.4 | ok |
| trend | Mean overall change a season | 0.02 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.95 | 27.27 | 18.69 | 4.19 | 1 | 40 | 15.13 | 69.04 | 15 | 0 | 94.98 | 7.8 | 0 | 5 | 34 | 1 | 0 (0, 0) |
| 2028 | 25.82 | 26.87 | 16.51 | 4.42 | 0 | 39 | 10.34 | 69.24 | 17 | 0 | 95.14 | 9.15 | 0 | 720 | 83 | 1 | 414 (32, 10) |
| 2029 | 25.84 | 26.73 | 15.57 | 4.01 | 0 | 38 | 10.38 | 69.35 | 14 | 0 | 93.97 | 8.12 | 0 | 694 | 44 | 1 | 245 (29, 7) |
| 2030 | 25.97 | 26.76 | 14.45 | 4.54 | 0 | 38 | 10.44 | 69.58 | 11 | 0 | 91.02 | 9.34 | 0 | 658 | 59 | 2 | 278 (26, 3) |
| 2031 | 26.15 | 26.84 | 13.62 | 4.48 | 0 | 39 | 9.72 | 69.84 | 13 | 0 | 91.98 | 11 | 0 | 695 | 73 | 4 | 314 (27, 4) |
| 2032 | 26.37 | 27.16 | 12.85 | 4.66 | 0 | 39 | 8.66 | 69.94 | 11 | 0 | 90.4 | 9.02 | 0 | 688 | 50 | 5 | 313 (27, 3) |
| 2033 | 26.46 | 27.18 | 11.44 | 4.3 | 0 | 39 | 9.78 | 69.78 | 8 | 0 | 92.52 | 11.11 | 0 | 696 | 45 | 7 | 320 (27, 3) |
| 2034 | 26.47 | 27.12 | 11.85 | 3.66 | 2 | 40 | 10.84 | 69.61 | 12 | 0 | 91.16 | 10.52 | 0 | 657 | 59 | 6 | 312 (27, 3) |
| 2035 | 26.45 | 27.26 | 13.27 | 2.95 | 1 | 40 | 10.38 | 69.59 | 14 | 0 | 89.42 | 9.57 | 0 | 677 | 35 | 5 | 359 (28, 3) |
| 2036 | 26.5 | 27.33 | 15.45 | 2.83 | 1 | 40 | 10.13 | 69.37 | 13 | 0 | 90.06 | 8.45 | 0 | 696 | 46 | 2 | 337 (28, 3) |
| 2037 | 26.39 | 27.22 | 15.74 | 2.59 | 0 | 39 | 10.44 | 68.97 | 8 | 0 | 88.16 | 10.77 | 0 | 675 | 47 | 3 | 294 (28.5, 4) |
| 2038 | 26.32 | 27.2 | 14.27 | 2.48 | 1 | 40 | 10.84 | 69.06 | 9 | 0 | 86.25 | 9.76 | 0 | 735 | 52 | 4 | 322 (28, 3) |
| 2039 | 26.39 | 27.21 | 14.09 | 3.71 | 2 | 41 | 10.19 | 69.11 | 16 | 0 | 87.32 | 9.74 | 0 | 694 | 47 | 2 | 313 (28, 3) |
| 2040 | 26.26 | 27.14 | 13.5 | 4.25 | 1 | 40 | 11.75 | 68.92 | 17 | 0 | 82.72 | 9.24 | 0 | 641 | 46 | 2 | 297 (28, 3) |
| 2041 | 26.37 | 27.14 | 13.21 | 3.36 | 1 | 41 | 9.5 | 68.87 | 16 | 0 | 80.11 | 8.15 | 0 | 674 | 39 | 2 | 302 (28, 3) |
| 2042 | 26.39 | 27.27 | 14.03 | 3.42 | 0 | 37 | 10.59 | 68.9 | 15 | 0 | 81.11 | 7.57 | 0 | 733 | 47 | 0 | 323 (28, 3) |
| 2043 | 26.32 | 27.14 | 13.44 | 3.13 | 0 | 38 | 10.59 | 68.91 | 15 | 0 | 78.75 | 8.93 | 0 | 713 | 42 | 2 | 284 (28, 3) |
| 2044 | 26.33 | 27.17 | 13.92 | 2.71 | 0 | 38 | 11.16 | 68.97 | 16 | 0 | 79.93 | 9.22 | 0 | 678 | 70 | 4 | 310 (27.5, 3) |
| 2045 | 26.38 | 27.29 | 14.33 | 3.13 | 0 | 39 | 10.19 | 69.06 | 18 | 0 | 77.04 | 7.08 | 0 | 669 | 48 | 0 | 329 (28, 3) |
| 2046 | 26.31 | 27.13 | 13.56 | 3.3 | 0 | 39 | 10.91 | 68.9 | 20 | 0 | 74.27 | 9.03 | 0 | 704 | 53 | 1 | 268 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-12, aggressive >= 15. Over 20 seasons: 272.75 claims and 88.35 trades a season; 52.31 % of acquisitions worse than the read (mean read minus truth 0.32).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 143 | 5.46 | 1.87 | 1048 | 48.66 | -0.21 |
| middle | 179 | 8.41 | 2.84 | 2014 | 49.5 | 0.11 |
| aggressive | 136 | 10.8 | 3.69 | 1971 | 55.5 | 0.72 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 33 | 0 | 1 | 36 | 0 | 1 | 9 |
| 2028 | 78 | 15 | 5 | 36 | 0 | 1 | 6 |
| 2029 | 43 | 3 | 1 | 36 | 0 | 1 | 10 |
| 2030 | 56 | 12 | 3 | 36 | 1 | 1 | 19 |
| 2031 | 70 | 12 | 3 | 36 | 0 | 4 | 12 |
| 2032 | 44 | 8 | 6 | 36 | 0 | 5 | 5 |
| 2033 | 42 | 6 | 3 | 36 | 0 | 7 | 10 |
| 2034 | 52 | 6 | 7 | 36 | 0 | 6 | 6 |
| 2035 | 33 | 9 | 2 | 36 | 0 | 5 | 4 |
| 2036 | 43 | 9 | 3 | 36 | 0 | 2 | 12 |
| 2037 | 42 | 6 | 5 | 36 | 0 | 3 | 14 |
| 2038 | 48 | 13 | 4 | 36 | 0 | 4 | 17 |
| 2039 | 46 | 15 | 1 | 36 | 0 | 2 | 5 |
| 2040 | 44 | 12 | 2 | 36 | 0 | 2 | 16 |
| 2041 | 37 | 11 | 2 | 36 | 1 | 1 | 14 |
| 2042 | 46 | 8 | 1 | 36 | 0 | 0 | 11 |
| 2043 | 41 | 13 | 1 | 36 | 0 | 2 | 15 |
| 2044 | 64 | 13 | 6 | 36 | 0 | 4 | 8 |
| 2045 | 48 | 13 | 0 | 36 | 0 | 0 | 18 |
| 2046 | 53 | 19 | 0 | 36 | 0 | 1 | 14 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 133 | 4.23 | 3.87 | 0.89 | 2.88 | 3.9 | 77.4 / 28.4 |
| DL | 251 | 6.84 | 6.03 | 1.28 | 4.09 | 6.42 | 82.2 / 28.8 |
| Edge | 130 | 6.19 | 5.49 | 1.11 | 3.63 | 6.57 | 78.8 / 28.6 |
| FB | 68 | 0.73 | 0.66 | 0.41 | 0.59 | 0.68 | 79.6 / 29.2 |
| K | 101 | 1.14 | 1.01 | 0.41 | 0.84 | 1.09 | 79.4 / 33.2 |
| LB | 165 | 2.34 | 2.03 | 0.55 | 1.26 | 2.35 | 76.4 / 28.6 |
| LS | 47 | 0.52 | 0.5 | 0.38 | 0.49 | 0.41 | 79 / 32.8 |
| OL | 245 | 5.5 | 4.98 | 1.18 | 3.1 | 5.87 | 83.8 / 29.4 |
| P | 136 | 0.9 | 0.81 | 0.36 | 0.65 | 0.89 | 83 / 31.4 |
| QB | 171 | 17.04 | 14.27 | 0.35 | 6.47 | 16.35 | 89.4 / 31.2 |
| RB | 57 | 2.54 | 1.97 | 0.49 | 1.5 | 2.51 | 76 / 27.4 |
| S | 115 | 3.2 | 2.96 | 0.92 | 2.21 | 3.53 | 79.2 / 30.8 |
| TE | 135 | 2.53 | 2.3 | 0.67 | 1.75 | 3.09 | 81.2 / 31.8 |
| WR | 204 | 5.14 | 4.5 | 0.91 | 2.99 | 4.51 | 76.2 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 15 | 16 |
| 2029 | 15 | 11 | 22 |
| 2030 | 12 | 5 | 12 |
| 2031 | 16 | 7 | 24 |
| 2032 | 10 | 10 | 14 |
| 2033 | 12 | 7 | 11 |
| 2034 | 11 | 6 | 17 |
| 2035 | 5 | 4 | 21 |
| 2036 | 7 | 3 | 21 |
| 2037 | 6 | 4 | 13 |
| 2038 | 7 | 10 | 15 |
| 2039 | 11 | 6 | 22 |
| 2040 | 10 | 1 | 12 |
| 2041 | 5 | 3 | 12 |
| 2042 | 6 | 1 | 30 |
| 2043 | 4 | 1 | 21 |
| 2044 | 5 | 2 | 20 |
| 2045 | 8 | 1 | 22 |
| 2046 | 7 | 1 | 20 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 196 | 5.79 | 67 | 105 | 20 | 1 | 0 | 0 | 3 |
| 2029 | 179 | 28.38 | 39 | 99 | 21 | 1 | 0 | 0 | 19 |
| 2030 | 180 | 2.66 | 42 | 99 | 7 | 0 | 1 | 0 | 31 |
| 2031 | 149 | 18.72 | 35 | 85 | 3 | 5 | 0 | 0 | 21 |
| 2032 | 130 | 14.18 | 25 | 74 | 9 | 3 | 1 | 2 | 16 |
| 2033 | 159 | 88.25 | 23 | 94 | 6 | 3 | 2 | 1 | 30 |
| 2034 | 133 | 1.23 | 22 | 73 | 8 | 1 | 2 | 1 | 26 |
| 2035 | 157 | 6.94 | 40 | 82 | 7 | 1 | 1 | 4 | 22 |
| 2036 | 167 | 40.77 | 52 | 85 | 3 | 0 | 0 | 1 | 26 |
| 2037 | 172 | 2.06 | 58 | 75 | 9 | 1 | 1 | 1 | 27 |
| 2038 | 159 | 4.6 | 59 | 73 | 7 | 0 | 0 | 0 | 20 |
| 2039 | 167 | 0 | 70 | 68 | 6 | 0 | 0 | 3 | 20 |
| 2040 | 149 | 10.95 | 42 | 71 | 13 | 0 | 1 | 3 | 19 |
| 2041 | 158 | 8.93 | 49 | 74 | 12 | 0 | 0 | 0 | 23 |
| 2042 | 147 | 1.12 | 50 | 71 | 1 | 1 | 0 | 0 | 24 |
| 2043 | 176 | 0.57 | 57 | 86 | 6 | 0 | 0 | 2 | 25 |
| 2044 | 144 | 5.39 | 51 | 71 | 4 | 2 | 0 | 0 | 16 |
| 2045 | 143 | 0 | 57 | 59 | 20 | 0 | 0 | 0 | 7 |
| 2046 | 159 | 9.1 | 66 | 57 | 8 | 0 | 0 | 1 | 27 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.2 | 0.44 | 0.77 | 0 | -0.27 | -0.05 | 0.34 | 11.72 | 3.51 | -4.27 | -12 | 0 | 0 (0) |
| 2029 | 0.11 | 0.49 | 0.84 | 0 | -0.24 | -0.03 | -0 | 11.72 | 3 | -3.34 | -12.34 | 0 | 0 (0) |
| 2030 | 0.23 | 0.48 | 0.84 | 0 | -0.25 | -0.04 | -0.06 | 11.94 | 3.54 | -2.61 | -13.61 | 0 | 0 (0) |
| 2031 | 0.26 | 0.48 | 0.83 | 0 | -0.23 | -0.03 | 0.06 | 11.03 | 4.46 | -3.81 | -12.53 | 0 | 0 (0) |
| 2032 | 0.09 | 0.49 | 0.82 | 0 | -0.27 | -0.04 | 0.03 | 9.76 | 4.73 | -3.12 | -12.31 | 0 | 0 (0) |
| 2033 | -0.15 | 0.44 | 0.77 | 0 | -0.28 | -0.05 | -0.02 | 11.14 | 5.16 | -3.22 | -14.1 | 0 | 0 (0) |
| 2034 | -0.17 | 0.41 | 0.75 | 0 | -0.27 | -0.03 | -0.02 | 12.38 | 4.71 | -3.66 | -14.45 | 0 | 0 (0) |
| 2035 | -0.02 | 0.42 | 0.76 | 0 | -0.29 | -0.04 | 0.03 | 11.92 | 5.58 | -4.31 | -14.08 | 0 | 0 (0) |
| 2036 | -0.22 | 0.44 | 0.81 | 0 | -0.31 | -0.04 | 0.03 | 11.39 | 4.77 | -3.68 | -13.61 | 0 | 0 (0) |
| 2037 | -0.4 | 0.44 | 0.81 | 0 | -0.29 | -0.04 | 0.01 | 11.82 | 5.25 | -3.55 | -14.87 | 0 | 0 (0) |
| 2038 | 0.09 | 0.44 | 0.81 | 0 | -0.26 | -0.03 | 0 | 12.46 | 5.24 | -4.09 | -14.48 | 0 | 0 (0) |
| 2039 | 0.06 | 0.45 | 0.84 | 0 | -0.28 | -0.04 | 0.03 | 11.54 | 4.63 | -3.48 | -13.62 | 0 | 0 (0) |
| 2040 | -0.2 | 0.44 | 0.83 | 0 | -0.29 | -0.04 | 0 | 13.38 | 4.26 | -3.66 | -15.12 | 0 | 0 (0) |
| 2041 | -0.05 | 0.44 | 0.84 | 0 | -0.27 | -0.03 | 0.03 | 10.53 | 6.17 | -3.33 | -14.43 | 0 | 0 (0) |
| 2042 | 0.03 | 0.42 | 0.83 | 0 | -0.27 | -0.03 | -0.03 | 12.01 | 4.9 | -3.27 | -14.53 | 0 | 0 (0) |
| 2043 | 0.01 | 0.44 | 0.82 | 0 | -0.27 | -0.03 | -0.01 | 11.98 | 4.79 | -3.63 | -14.08 | 0 | 0 (0) |
| 2044 | 0.06 | 0.44 | 0.8 | 0 | -0.27 | -0.05 | 0.03 | 12.72 | 3.93 | -3.54 | -14.01 | 0 | 0 (0) |
| 2045 | 0.09 | 0.44 | 0.82 | 0 | -0.28 | -0.04 | -0 | 11.59 | 4.98 | -3.5 | -13.91 | 0 | 0 (0) |
| 2046 | -0.17 | 0.42 | 0.82 | 0 | -0.26 | -0.04 | 0 | 12.45 | 4.58 | -3.41 | -14.73 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.43 |
| DL | 26.43 |
| Edge | 25.66 |
| FB | 26.71 |
| K | 28.82 |
| LB | 25.37 |
| LS | 28.14 |
| OL | 26.73 |
| P | 29.44 |
| QB | 27.69 |
| RB | 25.15 |
| S | 26.41 |
| ST | 28.95 |
| TE | 26.37 |
| WR | 25.87 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 24 | 2.88 | 0.99 |
| DL | 51 | 5.54 | 1.44 |
| Edge | 25 | 3.72 | 1.42 |
| FB | 10 | 0.63 | 0.57 |
| K | 28 | 0.79 | 0.4 |
| LB | 34 | 1.82 | 0.87 |
| LS | 11 | 0.5 | 0.47 |
| OL | 59 | 3.3 | 1.28 |
| P | 27 | 0.75 | 0.41 |
| QB | 34 | 12.27 | 1.27 |
| RB | 8 | 1.29 | 0.99 |
| S | 34 | 2.36 | 0.81 |
| TE | 24 | 1.73 | 0.92 |
| WR | 49 | 4.27 | 0.86 |
