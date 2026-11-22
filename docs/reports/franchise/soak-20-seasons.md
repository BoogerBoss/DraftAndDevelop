# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 20 league year(s) simulated day by day, 2027–2046 · as of Mar 11 2047 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 7305 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.41 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.06 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 14.79 | 14-19 | ok |
| ages | Share aged 33+ (%) | 3.24 | 3-6 | ok |
| ages | Share aged 35+ (%) | 0.94 | 1-2.5 | **watch** |
| ages | Oldest active | 37.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.23 | 25-25.8 | ok |
| ages | LS mean age | 27.92 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.52 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.76 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=311) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=234) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=188) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=223) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=380) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=125) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=235) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=237) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=185) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=293) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.53 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 11.97 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 67.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 2.40 | 2-6 | ok |
| churn | All trades a year | 105.80 | 85-110 | ok |
| churn | Free-agent signings a year | 890.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 1.80 | 2-6 | **watch** |
| owner | GMs fired a year | 4.80 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.50 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.40 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.83 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.80 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.90 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.64 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.57 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.36 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 29.06 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 18.06 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.93 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.90 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.56 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 48.76 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 2.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.63 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.56 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.18 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.19 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.03 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 153.57 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.20 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 84.15 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.91 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.79 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.72 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.54 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.52 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.30 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 90.93 | 60-90 | **watch** |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.27 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.62 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 1.00 | 0-0 | **watch** |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.57 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 15.03 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.64 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 4.50 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 1.50 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.97 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 26.05 | 25-35 | ok |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 53.92 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.70 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 9.95 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 13.31 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.60 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.59 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 4.75 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 263.85 | 180-280 | ok |
| fog | Trades a season (about 90) | 100.40 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 53.90 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.70 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 10.90 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -1.48 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 79.20 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.19 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 61.77 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.17 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 68.66 | 60-72 | ok |
| health | Rostered players rated 90+ | 14.80 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.75 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.43 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.50 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.03 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.85 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 27.13 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.87 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.62 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.47 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.23 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.00 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.96 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.44 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.68 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 21.15 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.31 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 27.00 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.91 | 1.5-10 | ok |
| stars | Rostered players 85+ | 60.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 75.80 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.70 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 0.20 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.34 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.46 | 0.8-1.2 | **watch** |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.86 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.32 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 1.23 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 0.59 | 0.5-0.9 | ok |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.77 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 281.60 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 55.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.83 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.01 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.96 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.50 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.50 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 12.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | -0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.03 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.03 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.49 | 27.52 | 23.35 | 6.54 | 1 | 40 | 12.63 | 69.44 | 14 | 0 | 95.58 | 9.65 | 0 | 2 | 46 | 1 | 0 (0, 0) |
| 2028 | 26 | 26.89 | 17.81 | 3.95 | 0 | 37 | 8.81 | 69.53 | 17 | 0 | 96.04 | 10.16 | 0 | 747 | 102 | 4 | 394 (32, 10) |
| 2029 | 25.96 | 26.76 | 15.21 | 3.54 | 0 | 38 | 9.53 | 69.5 | 13 | 0 | 95.08 | 11.06 | 0 | 922 | 49 | 1 | 232 (29, 7) |
| 2030 | 25.97 | 26.74 | 13.97 | 3.18 | 0 | 38 | 9.09 | 69.52 | 12 | 0 | 95.02 | 10.57 | 0 | 804 | 58 | 3 | 244 (27, 5) |
| 2031 | 26.09 | 26.85 | 12.68 | 2.77 | 0 | 37 | 9.03 | 69.58 | 13 | 0 | 94.65 | 12.66 | 0 | 813 | 77 | 6 | 286 (27, 3) |
| 2032 | 26.34 | 26.96 | 11.85 | 3.36 | 0 | 38 | 8.19 | 69.77 | 9 | 0 | 94.01 | 14.15 | 0 | 860 | 57 | 3 | 285 (27, 3) |
| 2033 | 26.45 | 27.06 | 10.2 | 2.77 | 0 | 36 | 8.88 | 69.69 | 8 | 0 | 94.18 | 13.82 | 0 | 916 | 65 | 4 | 334 (27, 3) |
| 2034 | 26.54 | 27.21 | 12.32 | 2.3 | 0 | 37 | 9.38 | 69.51 | 10 | 0 | 93.32 | 11.05 | 0 | 900 | 64 | 3 | 316 (27, 3) |
| 2035 | 26.45 | 27.22 | 14.09 | 2 | 0 | 38 | 10.81 | 69.23 | 11 | 0 | 92.05 | 12.31 | 0 | 1008 | 54 | 0 | 337 (28, 4) |
| 2036 | 26.46 | 27.28 | 15.45 | 1.95 | 0 | 37 | 9.72 | 69.03 | 10 | 0 | 92.99 | 14.21 | 0 | 920 | 49 | 3 | 342 (28, 4) |
| 2037 | 26.52 | 27.33 | 17.28 | 2.95 | 0 | 38 | 9.63 | 68.95 | 8 | 0 | 92.84 | 13.5 | 0 | 875 | 61 | 3 | 311 (28, 4) |
| 2038 | 26.44 | 27.17 | 15.51 | 2.89 | 0 | 38 | 10.75 | 68.87 | 10 | 0 | 93.02 | 11.55 | 0 | 824 | 48 | 2 | 333 (28, 3) |
| 2039 | 26.55 | 27.02 | 16.33 | 3.95 | 0 | 37 | 9.13 | 68.99 | 13 | 0 | 90.4 | 14.62 | 0 | 871 | 71 | 3 | 304 (27.5, 2.5) |
| 2040 | 26.41 | 26.99 | 14.98 | 4.01 | 0 | 37 | 10.34 | 68.92 | 16 | 0 | 89.73 | 11.9 | 0 | 849 | 51 | 3 | 313 (28, 3) |
| 2041 | 26.5 | 27.09 | 15.09 | 3.71 | 0 | 37 | 9.13 | 68.85 | 14 | 0 | 89.79 | 10.43 | 0 | 828 | 52 | 3 | 331 (28, 3) |
| 2042 | 26.54 | 27.14 | 15.74 | 3.3 | 0 | 38 | 9.78 | 68.79 | 12 | 0 | 89.2 | 12.48 | 0 | 872 | 69 | 2 | 304 (28, 3) |
| 2043 | 26.41 | 27.07 | 15.21 | 3.54 | 0 | 39 | 11.09 | 68.58 | 15 | 0 | 91.08 | 11.65 | 0 | 932 | 86 | 2 | 318 (28, 3) |
| 2044 | 26.35 | 26.96 | 14.33 | 3.01 | 0 | 37 | 11.06 | 68.66 | 14 | 0 | 89.11 | 11.58 | 0 | 879 | 62 | 4 | 328 (28, 3) |
| 2045 | 26.37 | 27.01 | 14.21 | 2.95 | 0 | 38 | 10.25 | 68.6 | 15 | 0 | 88.44 | 11.5 | 0 | 885 | 56 | 1 | 312 (28, 3) |
| 2046 | 26.36 | 27.1 | 14.45 | 3.42 | 0 | 36 | 10.41 | 68.65 | 18 | 0 | 89.82 | 12.62 | 0 | 884 | 76 | 0 | 292 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 9-12, aggressive >= 15. Over 20 seasons: 263.85 claims and 100.4 trades a season; 53.9 % of acquisitions worse than the read (mean read minus truth 0.37).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 139 | 5.29 | 1.88 | 997 | 47.94 | -0.47 |
| middle | 174 | 8.59 | 3.52 | 2107 | 53.06 | 0.25 |
| aggressive | 159 | 9.74 | 4.13 | 2206 | 58.84 | 0.97 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 45 | 0 | 1 | 36 | 1 | 0 | 7 | 0 | 0, 0 |
| 2028 | 96 | 12 | 6 | 36 | 0 | 4 | 9 | 0 | 0, 0 |
| 2029 | 47 | 4 | 2 | 36 | 0 | 1 | 8 | 0 | 0, 0 |
| 2030 | 56 | 10 | 2 | 36 | 0 | 3 | 19 | 10 | 0, 0 |
| 2031 | 66 | 0 | 11 | 36 | 1 | 5 | 16 | 4 | 0, 0 |
| 2032 | 50 | 7 | 7 | 36 | 1 | 2 | 10 | 3 | 0, 0 |
| 2033 | 58 | 15 | 7 | 36 | 0 | 4 | 12 | 0 | 0, 0 |
| 2034 | 55 | 13 | 9 | 36 | 0 | 3 | 6 | 4 | 0, 0 |
| 2035 | 51 | 8 | 3 | 36 | 0 | 0 | 6 | 3 | 1, 0 |
| 2036 | 44 | 9 | 5 | 36 | 0 | 3 | 12 | 6 | 0, 0 |
| 2037 | 53 | 10 | 8 | 36 | 0 | 3 | 12 | 0 | 0, 0 |
| 2038 | 46 | 6 | 2 | 36 | 0 | 2 | 16 | 7 | 0, 0 |
| 2039 | 65 | 17 | 6 | 36 | 0 | 3 | 7 | 3 | 3, 0 |
| 2040 | 47 | 3 | 4 | 36 | 1 | 2 | 14 | 8 | 0, 0 |
| 2041 | 51 | 7 | 1 | 36 | 0 | 3 | 16 | 16 | 0, 0 |
| 2042 | 67 | 11 | 2 | 36 | 0 | 2 | 11 | 9 | 0, 0 |
| 2043 | 85 | 17 | 1 | 36 | 0 | 2 | 14 | 18 | 1, 0 |
| 2044 | 60 | 8 | 2 | 36 | 0 | 4 | 6 | 9 | 0, 0 |
| 2045 | 52 | 5 | 4 | 36 | 0 | 1 | 12 | 19 | 0, 0 |
| 2046 | 73 | 14 | 3 | 36 | 0 | 0 | 11 | 28 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2042-2046

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 178 | 5.69 | 5.04 | 0.92 | 3.27 | 4.35 | 77 / 27.8 |
| DL | 240 | 8.1 | 7.37 | 0.88 | 4.24 | 6.7 | 81 / 29 |
| Edge | 132 | 6.95 | 6.26 | 1.23 | 4.59 | 5.72 | 76.2 / 29.4 |
| FB | 65 | 0.85 | 0.78 | 0.42 | 0.72 | 0.58 | 75.4 / 28.4 |
| K | 116 | 1.71 | 1.52 | 0.61 | 1.1 | 1.87 | 86.8 / 32.8 |
| LB | 197 | 3.49 | 2.96 | 0.34 | 1.31 | 2.84 | 76.8 / 28.4 |
| LS | 54 | 0.63 | 0.6 | 0.45 | 0.57 | 0.45 | 79.8 / 33.6 |
| OL | 335 | 7.97 | 7.12 | 1.14 | 2.54 | 8.76 | 88.8 / 33.4 |
| P | 152 | 1.11 | 0.98 | 0.46 | 0.73 | 0.84 | 80.2 / 32.2 |
| QB | 102 | 15.9 | 13.82 | 1.03 | 6.64 | 12.8 | 83 / 33 |
| RB | 105 | 2.82 | 2.22 | 0.39 | 1.17 | 2.55 | 75.2 / 27.2 |
| S | 170 | 4.56 | 4 | 0.81 | 2.57 | 4.55 | 80.8 / 31.8 |
| TE | 176 | 3.91 | 3.41 | 0.55 | 1.44 | 4.18 | 83.8 / 32.4 |
| WR | 211 | 6.25 | 5.74 | 0.84 | 3.97 | 5.49 | 77 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 10 | 16 |
| 2029 | 8 | 11 | 21 |
| 2030 | 10 | 6 | 16 |
| 2031 | 10 | 13 | 20 |
| 2032 | 9 | 8 | 18 |
| 2033 | 6 | 6 | 25 |
| 2034 | 6 | 7 | 13 |
| 2035 | 7 | 6 | 14 |
| 2036 | 4 | 4 | 28 |
| 2037 | 3 | 2 | 16 |
| 2038 | 0 | 7 | 21 |
| 2039 | 1 | 6 | 24 |
| 2040 | 2 | 1 | 17 |
| 2041 | 3 | 1 | 12 |
| 2042 | 4 | 4 | 28 |
| 2043 | 3 | 5 | 13 |
| 2044 | 4 | 3 | 25 |
| 2045 | 4 | 2 | 15 |
| 2046 | 4 | 4 | 18 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 211 | 7.05 | 64 | 137 | 0 | 0 | 0 | 0 | 10 |
| 2029 | 180 | 29.64 | 44 | 120 | 4 | 0 | 1 | 0 | 11 |
| 2030 | 155 | 33.74 | 37 | 96 | 3 | 1 | 2 | 2 | 14 |
| 2031 | 143 | 4.73 | 29 | 96 | 1 | 0 | 0 | 0 | 17 |
| 2032 | 142 | 2.39 | 29 | 108 | 0 | 1 | 1 | 1 | 2 |
| 2033 | 140 | 3.88 | 26 | 95 | 1 | 0 | 1 | 2 | 15 |
| 2034 | 143 | 7.73 | 19 | 116 | 0 | 2 | 0 | 2 | 4 |
| 2035 | 182 | 4.91 | 27 | 136 | 0 | 1 | 1 | 1 | 16 |
| 2036 | 165 | 2.88 | 36 | 123 | 0 | 0 | 1 | 2 | 3 |
| 2037 | 167 | 4.83 | 53 | 111 | 0 | 0 | 1 | 0 | 2 |
| 2038 | 154 | 3.02 | 50 | 94 | 1 | 2 | 0 | 1 | 6 |
| 2039 | 169 | 4.96 | 46 | 116 | 0 | 0 | 0 | 2 | 5 |
| 2040 | 161 | 3.18 | 52 | 101 | 0 | 0 | 0 | 0 | 8 |
| 2041 | 141 | 2.81 | 44 | 92 | 1 | 0 | 0 | 0 | 4 |
| 2042 | 160 | 1.82 | 47 | 110 | 0 | 0 | 0 | 0 | 3 |
| 2043 | 175 | 2.14 | 49 | 118 | 1 | 0 | 1 | 0 | 6 |
| 2044 | 162 | 2.7 | 44 | 110 | 1 | 0 | 1 | 0 | 6 |
| 2045 | 158 | 4.57 | 49 | 106 | 0 | 0 | 0 | 0 | 3 |
| 2046 | 163 | 9.59 | 53 | 104 | 1 | 0 | 0 | 0 | 5 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.09 | 0.41 | 0.72 | 0 | -0.32 | -0.06 | 0.3 | 10.28 | 5.94 | -5.25 | -11.93 | 0 | 0 (0) |
| 2029 | -0.03 | 0.45 | 0.79 | 0 | -0.24 | -0.04 | -0.02 | 11 | 4.52 | -3.72 | -12.78 | 0 | 0 (0) |
| 2030 | 0.02 | 0.48 | 0.82 | 0 | -0.24 | -0.04 | -0.08 | 10.57 | 5.12 | -3.07 | -13.54 | 0 | 0 (0) |
| 2031 | 0.06 | 0.47 | 0.83 | 0 | -0.23 | -0.02 | 0.03 | 10.39 | 5.36 | -3.32 | -13.45 | 0 | 0 (0) |
| 2032 | 0.19 | 0.47 | 0.81 | 0 | -0.25 | -0.04 | 0.02 | 9.41 | 5.92 | -2.73 | -13.41 | 0 | 0 (0) |
| 2033 | -0.08 | 0.42 | 0.76 | 0 | -0.25 | -0.04 | -0.03 | 10.22 | 6.09 | -3.88 | -13.39 | 0 | 0 (0) |
| 2034 | -0.18 | 0.4 | 0.73 | 0 | -0.28 | -0.04 | -0.06 | 10.96 | 6.67 | -3.39 | -15.16 | 0 | 0 (0) |
| 2035 | -0.28 | 0.4 | 0.73 | 0 | -0.26 | -0.03 | 0.02 | 12.48 | 7.11 | -4.22 | -16.51 | 0 | 0 (0) |
| 2036 | -0.2 | 0.43 | 0.78 | 0 | -0.26 | -0.03 | 0 | 11.05 | 6.62 | -4.08 | -14.72 | 0 | 0 (0) |
| 2037 | -0.08 | 0.45 | 0.8 | 0 | -0.29 | -0.03 | 0.04 | 11.08 | 5.71 | -3.96 | -13.87 | 0 | 0 (0) |
| 2038 | -0.08 | 0.43 | 0.79 | 0 | -0.25 | -0.03 | -0.01 | 12.54 | 5.12 | -4.31 | -14.36 | 0 | 0 (0) |
| 2039 | 0.12 | 0.44 | 0.83 | 0 | -0.27 | -0.03 | 0.03 | 10.52 | 5.89 | -3 | -14.28 | 0 | 0 (0) |
| 2040 | -0.07 | 0.44 | 0.83 | 0 | -0.27 | -0.04 | 0.03 | 12 | 5.61 | -3.71 | -14.97 | 0 | 0 (0) |
| 2041 | -0.08 | 0.42 | 0.84 | 0 | -0.28 | -0.04 | -0.01 | 10.24 | 5.74 | -3.51 | -13.48 | 0 | 0 (0) |
| 2042 | -0.06 | 0.39 | 0.79 | 0 | -0.27 | -0.04 | -0 | 11.25 | 5.66 | -3.67 | -14.17 | 0 | 0 (0) |
| 2043 | -0.2 | 0.43 | 0.79 | 0 | -0.24 | -0.03 | -0.01 | 12.65 | 4.88 | -3.85 | -14.82 | 0 | 0 (0) |
| 2044 | 0.08 | 0.43 | 0.78 | 0 | -0.24 | -0.04 | 0.03 | 12.76 | 5.05 | -3.56 | -15.13 | 0 | 0 (0) |
| 2045 | -0.06 | 0.43 | 0.82 | 0 | -0.24 | -0.03 | 0.01 | 11.71 | 5.18 | -3.27 | -14.66 | 0 | 0 (0) |
| 2046 | 0.05 | 0.42 | 0.82 | 0 | -0.24 | -0.04 | -0.03 | 12 | 5.16 | -2.88 | -15.16 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.08 |
| DL | 26.15 |
| Edge | 25.39 |
| FB | 26.94 |
| K | 27.45 |
| LB | 25.06 |
| LS | 27.96 |
| OL | 27.19 |
| P | 27.18 |
| QB | 28.77 |
| RB | 25 |
| S | 26.51 |
| ST | 27.46 |
| TE | 27.07 |
| WR | 25.94 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 31 | 4.01 | 1.11 |
| DL | 38 | 5.03 | 0.95 |
| Edge | 32 | 5.69 | 1.38 |
| FB | 13 | 0.82 | 0.52 |
| K | 27 | 1.02 | 0.6 |
| LB | 30 | 1.67 | 0.38 |
| LS | 11 | 0.57 | 0.49 |
| OL | 73 | 5.63 | 1.32 |
| P | 37 | 1 | 0.46 |
| QB | 23 | 12.83 | 3.08 |
| RB | 27 | 1.09 | 0.39 |
| S | 50 | 3.42 | 0.92 |
| TE | 29 | 1.59 | 0.58 |
| WR | 34 | 4.99 | 1.05 |
