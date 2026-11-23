# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.33 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.94 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.55 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.28 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.87 | 1-2.5 | **watch** |
| ages | Oldest active | 37.40 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.54 | 25-25.8 | ok |
| ages | LS mean age | 27.49 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.73 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.89 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=90) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=51) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=63) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=74) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=78) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=67) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=56) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=87) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.64 | 88-99 | ok |
| cap | Restructures per team a season | 0.46 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 1.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 89.04 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 71.66 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 43.15 | 45-55 | **watch** |
| contracts | Market resets a season (a position's biggest deal new) | 5.20 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.40 | 3-30 | ok |
| contracts | Escalators earned a season | 8.40 | 1-60 | ok |
| contracts | Role terms broken a season | 18.40 | 1-10 | **watch** |
| fa | Verbal agreements that fell through (%) | 1.79 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.88 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 2.40 | 1-40 | ok |
| contracts | No-trade clauses in force | 6.80 | 1-40 | ok |
| fa | Visits declined (%) | 19.59 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.53 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 57.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.40 | 2-6 | ok |
| churn | All trades a year | 98.00 | 85-110 | ok |
| churn | Free-agent signings a year | 1015.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 3.00 | 2-6 | ok |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.30 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.16 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.87 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.18 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.98 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.56 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.66 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.46 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.68 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.76 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.80 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.00 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.78 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 1.16 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.68 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.16 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.19 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.57 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.50 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 91.75 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.79 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 35.03 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.67 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.77 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.01 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.48 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 87.62 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.43 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.76 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.57 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 12.19 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.67 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 3.80 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.40 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 21.68 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 24.98 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.17 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 9.40 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 14.10 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.46 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 9.77 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 5.10 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 288.50 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 101.80 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 47.60 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.22 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 10.15 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -19.12 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 58.49 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.16 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.23 | 60-72 | ok |
| health | Rostered players rated 90+ | 11.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 67.90 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.00 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.50 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.95 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.19 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.51 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 1.78 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.89 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.90 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.90 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.18 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.77 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.16 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.90 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.81 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.71 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.17 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.81 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 292.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 49.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.76 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.82 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.39 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 3.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 7.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 0.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.05 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.32 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.09 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.34 | 27.53 | 21.7 | 6.19 | 1 | 40 | 13.09 | 69.26 | 15 | 0 | 94.36 | 8.06 | 0 | 12 | 60 | 0 | 0 (0, 0) |
| 2028 | 25.96 | 26.76 | 16.86 | 4.13 | 0 | 37 | 8.84 | 69.41 | 17 | 0 | 94.9 | 10.04 | 0 | 760 | 97 | 3 | 411 (32, 10) |
| 2029 | 25.93 | 26.72 | 14.98 | 4.19 | 0 | 37 | 9.88 | 69.29 | 15 | 0 | 92.63 | 8.97 | 0 | 1007 | 50 | 2 | 241 (28, 7) |
| 2030 | 25.89 | 26.57 | 12.79 | 3.48 | 0 | 38 | 9.69 | 69.33 | 15 | 0 | 90.79 | 9.62 | 0 | 995 | 60 | 2 | 251 (26, 4) |
| 2031 | 25.97 | 26.64 | 11.14 | 2.95 | 0 | 39 | 9.69 | 69.31 | 15 | 0 | 93.58 | 10.06 | 0 | 1056 | 51 | 9 | 304 (27, 3) |
| 2032 | 26.21 | 26.73 | 10.38 | 3.3 | 0 | 38 | 8.91 | 69.45 | 13 | 0 | 93.05 | 12.62 | 0 | 931 | 41 | 2 | 320 (27, 3) |
| 2033 | 26.3 | 26.86 | 9.55 | 2.18 | 0 | 38 | 9.69 | 69.24 | 10 | 0 | 93.15 | 11.45 | 0 | 938 | 68 | 4 | 311 (27, 3) |
| 2034 | 26.38 | 27.02 | 10.5 | 2.24 | 0 | 38 | 9.84 | 69.34 | 8 | 0 | 92.57 | 11.69 | 0 | 993 | 82 | 7 | 316 (27, 3) |
| 2035 | 26.26 | 27.01 | 11.44 | 1.77 | 0 | 36 | 11.34 | 68.99 | 14 | 0 | 92.33 | 15.84 | 0 | 1035 | 73 | 1 | 353 (28, 3) |
| 2036 | 26.49 | 27.09 | 15.86 | 1.89 | 0 | 37 | 8.88 | 69.14 | 12 | 0 | 92.08 | 11.04 | 0 | 1180 | 46 | 1 | 345 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 15. Over 10 seasons: 288.5 claims and 101.8 trades a season; 47.6 % of acquisitions worse than the read (mean read minus truth -0.22).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 95 | 6.48 | 2.52 | 855 | 46.32 | -0.41 |
| middle | 125 | 9.85 | 3.36 | 1651 | 42.94 | -0.66 |
| aggressive | 66 | 10.67 | 4.55 | 1004 | 56.47 | 0.62 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 58 | 0 | 2 | 36 | 0 | 0 | 5 | 0 | 0, 0 |
| 2028 | 93 | 11 | 4 | 36 | 0 | 3 | 8 | 0 | 0, 0 |
| 2029 | 50 | 4 | 0 | 36 | 0 | 2 | 6 | 5 | 0, 0 |
| 2030 | 57 | 7 | 3 | 36 | 0 | 2 | 21 | 12 | 0, 0 |
| 2031 | 47 | 7 | 4 | 36 | 1 | 8 | 16 | 7 | 0, 0 |
| 2032 | 36 | 6 | 5 | 36 | 0 | 2 | 7 | 7 | 0, 0 |
| 2033 | 64 | 14 | 4 | 36 | 0 | 4 | 6 | 8 | 0, 0 |
| 2034 | 79 | 20 | 3 | 36 | 0 | 7 | 9 | 11 | 0, 0 |
| 2035 | 65 | 12 | 8 | 36 | 0 | 1 | 6 | 6 | 0, 0 |
| 2036 | 44 | 6 | 2 | 36 | 0 | 1 | 9 | 2 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 80 | 6.28 | 4.94 | 1.51 | 3.22 | 5.21 | 80.4 / 27.4 |
| DL | 218 | 8.94 | 7.67 | 1.79 | 4.46 | 7.75 | 84.2 / 26.8 |
| Edge | 54 | 7.67 | 5.83 | 2.82 | 4.12 | 8.07 | 81 / 28.2 |
| FB | 26 | 0.76 | 0.69 | 0.41 | 0.69 | 0.62 | 76.8 / 28.2 |
| K | 49 | 2.02 | 1.66 | 0.74 | 1.35 | 1.61 | 85.4 / 32.4 |
| LB | 77 | 4.09 | 3.25 | 0.9 | 2.31 | 3.38 | 79.8 / 27.2 |
| LS | 45 | 0.6 | 0.57 | 0.37 | 0.54 | 0.41 | 77.8 / 31.6 |
| OL | 194 | 7.45 | 6.54 | 1.52 | 3.29 | 6.61 | 85 / 28.4 |
| P | 66 | 1.1 | 1.03 | 0.59 | 0.95 | 0.93 | 83.4 / 34.4 |
| QB | 57 | 8.98 | 6.63 | 2.33 | 4.36 | 7.7 | 77.2 / 27.8 |
| RB | 23 | 2.18 | 1.54 | 0.64 | 1.03 | 2.65 | 76 / 28 |
| S | 80 | 5.4 | 3.75 | 1.09 | 1.97 | 4.61 | 82.2 / 28 |
| TE | 54 | 2.63 | 2.11 | 0.89 | 1.65 | 3.06 | 80 / 31.2 |
| WR | 109 | 10.31 | 7.99 | 1.83 | 4.48 | 8.66 | 84 / 28.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 9 | 14 | 22 |
| 2029 | 6 | 11 | 26 |
| 2030 | 6 | 9 | 12 |
| 2031 | 11 | 13 | 22 |
| 2032 | 7 | 11 | 20 |
| 2033 | 9 | 14 | 23 |
| 2034 | 9 | 12 | 10 |
| 2035 | 13 | 14 | 17 |
| 2036 | 5 | 19 | 16 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 213 | 12.62 | 57 | 148 | 0 | 0 | 1 | 0 | 7 |
| 2029 | 205 | 6.67 | 20 | 154 | 4 | 0 | 0 | 0 | 27 |
| 2030 | 171 | 3.82 | 14 | 145 | 1 | 3 | 0 | 3 | 5 |
| 2031 | 164 | 3.29 | 14 | 86 | 2 | 11 | 1 | 1 | 49 |
| 2032 | 131 | 3.19 | 17 | 55 | 1 | 16 | 3 | 5 | 34 |
| 2033 | 133 | 13.52 | 10 | 60 | 0 | 9 | 5 | 3 | 46 |
| 2034 | 149 | 10.11 | 18 | 74 | 2 | 8 | 2 | 1 | 44 |
| 2035 | 171 | 10.3 | 3 | 99 | 6 | 2 | 3 | 4 | 54 |
| 2036 | 168 | 10.4 | 16 | 136 | 2 | 0 | 0 | 2 | 12 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.15 | 0.42 | 0.74 | 0 | -0.26 | -0.04 | 0.31 | 10.31 | 5.7 | -5.41 | -11.62 | 0 | 0 (0) |
| 2029 | -0.11 | 0.45 | 0.8 | 0 | -0.24 | -0.03 | -0.05 | 11.33 | 4.11 | -3.45 | -13.04 | 0 | 0 (0) |
| 2030 | 0.04 | 0.48 | 0.82 | 0 | -0.22 | -0.02 | -0.05 | 11.22 | 4.99 | -2.79 | -14.39 | 0 | 0 (0) |
| 2031 | -0.02 | 0.47 | 0.82 | 0 | -0.19 | -0.02 | 0.01 | 11.02 | 5.07 | -3.28 | -13.93 | 0 | 0 (0) |
| 2032 | 0.14 | 0.47 | 0.82 | 0 | -0.23 | -0.03 | 0.07 | 10.14 | 5.72 | -2.94 | -13.88 | 0 | 0 (0) |
| 2033 | -0.21 | 0.41 | 0.76 | 0 | -0.25 | -0.04 | -0.02 | 11.02 | 6.03 | -3.27 | -14.87 | 0 | 0 (0) |
| 2034 | 0.1 | 0.4 | 0.74 | 0 | -0.24 | -0.03 | -0.03 | 11.39 | 6.23 | -3.37 | -15 | 0 | 0 (0) |
| 2035 | -0.35 | 0.41 | 0.76 | 0 | -0.24 | -0.03 | 0.03 | 13.05 | 5.44 | -3.99 | -15.78 | 0 | 0 (0) |
| 2036 | 0.15 | 0.44 | 0.83 | 0 | -0.28 | -0.03 | -0 | 10.12 | 6.26 | -3.62 | -13.57 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.71 |
| DL | 26.31 |
| Edge | 26.06 |
| FB | 25.56 |
| K | 26.29 |
| LB | 25.22 |
| LS | 26.38 |
| OL | 26.77 |
| P | 26.31 |
| QB | 28.89 |
| RB | 25.58 |
| S | 26.41 |
| ST | 26.32 |
| TE | 27.26 |
| WR | 26.95 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 32 | 4.12 | 1.29 |
| DL | 58 | 5.51 | 2.15 |
| Edge | 23 | 3.77 | 1.96 |
| FB | 8 | 0.43 | 0.4 |
| K | 8 | 1.08 | 0.68 |
| LB | 23 | 2.22 | 0.9 |
| LS | 5 | 0.51 | 0.55 |
| OL | 62 | 4.99 | 1.01 |
| P | 17 | 0.7 | 0.42 |
| QB | 31 | 8.74 | 1.77 |
| RB | 11 | 1.26 | 0.81 |
| S | 33 | 1.69 | 0.94 |
| TE | 27 | 2.04 | 0.88 |
| WR | 53 | 7.49 | 1.49 |
