# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.27 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.93 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.00 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.37 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.93 | 1-2.5 | **watch** |
| ages | Oldest active | 38.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.20 | 1-4 | **watch** |
| ages | RB mean age | 25.45 | 25-25.8 | ok |
| ages | LS mean age | 28.35 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.86 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.93 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=99) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=68) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=83) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=77) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=52) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=85) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.21 | 88-99 | ok |
| cap | Restructures per team a season | 0.30 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 1.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 90.88 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 69.52 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 43.90 | 45-55 | **watch** |
| contracts | Market resets a season (a position's biggest deal new) | 5.80 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.52 | 3-30 | ok |
| contracts | Escalators earned a season | 10.40 | 1-60 | ok |
| contracts | Role terms broken a season | 6.60 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 4.35 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.85 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 3.00 | 1-40 | ok |
| contracts | No-trade clauses in force | 8.40 | 1-40 | ok |
| fa | Visits declined (%) | 19.52 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.15 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 60.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.60 | 2-6 | ok |
| churn | All trades a year | 102.00 | 85-110 | ok |
| churn | Free-agent signings a year | 934.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 2.80 | 2-6 | ok |
| owner | GMs fired a year | 4.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.58 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.72 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.97 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.50 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.74 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.30 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.60 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.66 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.75 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.79 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.30 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 39.38 | 40-60 | **watch** |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.77 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.73 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.76 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.02 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.41 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.07 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.50 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.74 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.96 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.64 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.74 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.84 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.51 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.37 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.11 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.71 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.55 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 13.16 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.65 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.00 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 3.60 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 8.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.53 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 17.79 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 40.28 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.83 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 10.60 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 13.82 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.48 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 9.93 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 5.50 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 280.10 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 106.90 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 48.60 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.01 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 18.90 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -18.82 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 60.35 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.16 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.06 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.45 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.40 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.40 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.50 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.88 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.37 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.54 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.48 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.82 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.48 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.65 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.04 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.88 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.73 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.76 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.02 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.93 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 282.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.46 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.73 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.49 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 6.00 | 3-6 | ok |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 9.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.29 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.12 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.32 | 27.46 | 21.76 | 6.13 | 1 | 40 | 13.19 | 69.23 | 14 | 0 | 94.54 | 8.25 | 0 | 12 | 50 | 0 | 0 (0, 0) |
| 2028 | 26 | 26.81 | 17.33 | 4.25 | 0 | 37 | 8.66 | 69.53 | 18 | 0 | 94.5 | 10.26 | 0 | 768 | 97 | 3 | 411 (32, 10) |
| 2029 | 25.9 | 26.49 | 14.5 | 3.24 | 0 | 38 | 9.53 | 69.3 | 15 | 0 | 93.94 | 10.09 | 0 | 949 | 48 | 1 | 223 (29, 7) |
| 2030 | 25.9 | 26.58 | 13.15 | 3.18 | 0 | 37 | 9.34 | 69.33 | 15 | 0 | 90.95 | 10.24 | 0 | 923 | 60 | 1 | 257 (27, 5) |
| 2031 | 25.98 | 26.61 | 10.79 | 2.71 | 0 | 37 | 9.25 | 69.22 | 13 | 0 | 90.83 | 12.85 | 0 | 978 | 77 | 3 | 298 (27, 3.5) |
| 2032 | 26.19 | 26.82 | 10.91 | 3.18 | 0 | 38 | 8.97 | 69.38 | 12 | 0 | 91.39 | 11.63 | 0 | 949 | 58 | 2 | 312 (27, 3.5) |
| 2033 | 26.29 | 26.88 | 9.43 | 2.59 | 0 | 39 | 9.13 | 69.14 | 9 | 0 | 90.54 | 10.69 | 0 | 976 | 44 | 6 | 314 (27, 3) |
| 2034 | 26.24 | 26.9 | 9.2 | 2.12 | 0 | 38 | 10.91 | 68.94 | 11 | 0 | 90.46 | 13.18 | 0 | 960 | 61 | 1 | 334 (28, 3) |
| 2035 | 26.27 | 26.92 | 11.44 | 1.89 | 0 | 39 | 10.66 | 68.98 | 11 | 0 | 91.89 | 14.18 | 0 | 888 | 101 | 2 | 359 (28, 3) |
| 2036 | 26.38 | 27.11 | 14.03 | 2.06 | 1 | 40 | 9.63 | 68.85 | 9 | 0 | 91.75 | 11.07 | 0 | 897 | 66 | 3 | 330 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 11-14, aggressive >= 17. Over 10 seasons: 280.1 claims and 106.9 trades a season; 48.6 % of acquisitions worse than the read (mean read minus truth -0.1).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 83 | 6.04 | 2.75 | 729 | 38.41 | -1.01 |
| middle | 92 | 8.48 | 3.73 | 1123 | 48.62 | -0.08 |
| aggressive | 73 | 10.4 | 4.4 | 1080 | 57.31 | 0.75 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 49 | 0 | 1 | 36 | 0 | 0 | 5 | 0 | 0, 0 |
| 2028 | 90 | 8 | 7 | 36 | 0 | 3 | 8 | 0 | 0, 0 |
| 2029 | 46 | 7 | 2 | 36 | 0 | 1 | 5 | 3 | 0, 0 |
| 2030 | 60 | 12 | 0 | 36 | 0 | 1 | 16 | 5 | 0, 0 |
| 2031 | 74 | 8 | 3 | 36 | 0 | 3 | 12 | 11 | 0, 0 |
| 2032 | 57 | 12 | 1 | 36 | 0 | 2 | 10 | 9 | 0, 0 |
| 2033 | 43 | 16 | 1 | 36 | 1 | 5 | 9 | 12 | 0, 0 |
| 2034 | 53 | 6 | 8 | 36 | 0 | 1 | 5 | 13 | 0, 0 |
| 2035 | 93 | 17 | 8 | 36 | 0 | 2 | 6 | 16 | 0, 0 |
| 2036 | 56 | 6 | 10 | 36 | 0 | 3 | 3 | 5 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 98 | 7.69 | 6.98 | 1.75 | 3.51 | 6.04 | 82.2 / 27.8 |
| DL | 163 | 8.48 | 7.13 | 2.02 | 4.64 | 7.8 | 83.6 / 28.2 |
| Edge | 58 | 6.69 | 5.36 | 2.7 | 4.11 | 7.01 | 79 / 28.2 |
| FB | 16 | 0.68 | 0.64 | 0.59 | 0.67 | 0.49 | 71.6 / 28 |
| K | 32 | 1.76 | 1.58 | 0.86 | 1.67 | 1.37 | 82.4 / 33.4 |
| LB | 82 | 4.65 | 3.45 | 0.74 | 2.04 | 4.15 | 82.6 / 27.6 |
| LS | 37 | 0.62 | 0.59 | 0.37 | 0.6 | 0.4 | 75.6 / 30.6 |
| OL | 188 | 7.46 | 6.56 | 1.65 | 3.38 | 6.26 | 84.2 / 29.4 |
| P | 53 | 1.2 | 1.11 | 0.74 | 1.05 | 1.03 | 84.8 / 33.6 |
| QB | 43 | 6.3 | 5.6 | 3.27 | 5.24 | 7.1 | 76.4 / 31.4 |
| RB | 19 | 3.11 | 2.31 | 1.24 | 2.47 | 3.13 | 77.6 / 26.4 |
| S | 71 | 5.04 | 3.94 | 1.34 | 2.82 | 4.05 | 79.6 / 28 |
| TE | 45 | 4.05 | 3.03 | 1.08 | 2.26 | 3.52 | 82.4 / 30.4 |
| WR | 86 | 8.72 | 6.55 | 2.16 | 4.05 | 8.18 | 82.8 / 28 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 6 | 12 | 20 |
| 2029 | 12 | 7 | 25 |
| 2030 | 9 | 8 | 14 |
| 2031 | 13 | 12 | 29 |
| 2032 | 9 | 12 | 12 |
| 2033 | 9 | 12 | 20 |
| 2034 | 6 | 14 | 18 |
| 2035 | 7 | 15 | 16 |
| 2036 | 8 | 15 | 11 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 209 | 8.42 | 48 | 152 | 0 | 1 | 0 | 1 | 7 |
| 2029 | 201 | 19.52 | 23 | 136 | 1 | 0 | 0 | 0 | 41 |
| 2030 | 162 | 0.16 | 25 | 79 | 1 | 8 | 3 | 5 | 41 |
| 2031 | 156 | 1.12 | 19 | 72 | 0 | 8 | 5 | 5 | 47 |
| 2032 | 128 | 1.37 | 13 | 63 | 2 | 21 | 4 | 2 | 23 |
| 2033 | 136 | 6.41 | 8 | 60 | 1 | 10 | 6 | 2 | 49 |
| 2034 | 128 | 9.88 | 10 | 51 | 1 | 7 | 3 | 4 | 52 |
| 2035 | 149 | 9.6 | 7 | 97 | 0 | 6 | 0 | 3 | 36 |
| 2036 | 160 | 4.18 | 17 | 106 | 3 | 8 | 1 | 3 | 22 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.3 | 0.42 | 0.73 | 0 | -0.27 | -0.04 | 0.3 | 10.15 | 6.03 | -5.39 | -11.63 | 0 | 0 (0) |
| 2029 | -0.23 | 0.45 | 0.79 | 0 | -0.23 | -0.03 | -0.06 | 10.92 | 4.41 | -3.42 | -13.06 | 0 | 0 (0) |
| 2030 | 0.02 | 0.49 | 0.83 | 0 | -0.23 | -0.03 | -0.06 | 10.89 | 5.35 | -3.22 | -14 | 0 | 0 (0) |
| 2031 | -0.11 | 0.47 | 0.82 | 0 | -0.2 | -0.01 | 0.05 | 10.59 | 5.86 | -3.39 | -14.29 | 0 | 0 (0) |
| 2032 | 0.16 | 0.46 | 0.79 | 0 | -0.23 | -0.03 | 0.03 | 10.2 | 5.92 | -3.04 | -13.96 | 0 | 0 (0) |
| 2033 | -0.24 | 0.44 | 0.77 | 0 | -0.24 | -0.04 | -0.01 | 10.43 | 6.28 | -3.42 | -14.46 | 0 | 0 (0) |
| 2034 | -0.19 | 0.41 | 0.75 | 0 | -0.22 | -0.03 | -0.03 | 12.55 | 5.48 | -3.2 | -15.9 | 0 | 0 (0) |
| 2035 | 0.04 | 0.41 | 0.77 | 0 | -0.23 | -0.02 | 0.03 | 12.31 | 6.06 | -3.65 | -15.65 | 0 | 0 (0) |
| 2036 | -0.13 | 0.43 | 0.81 | 0 | -0.27 | -0.03 | -0.02 | 10.92 | 5.81 | -3.14 | -14.63 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.59 |
| DL | 26.12 |
| Edge | 26.1 |
| FB | 25.63 |
| K | 26.71 |
| LB | 25.04 |
| LS | 27.79 |
| OL | 26.85 |
| P | 27.05 |
| QB | 28.59 |
| RB | 25.28 |
| S | 26.26 |
| ST | 27.07 |
| TE | 27.24 |
| WR | 26.58 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 27 | 5.04 | 1.61 |
| DL | 46 | 7.72 | 2.4 |
| Edge | 20 | 3.53 | 2.4 |
| FB | 4 | 0.55 | 0.53 |
| K | 7 | 1.35 | 1.29 |
| LB | 14 | 1.47 | 0.52 |
| LS | 6 | 0.56 | 0.58 |
| OL | 38 | 7 | 1.76 |
| P | 6 | 0.75 | 0.75 |
| QB | 16 | 5.04 | 3.73 |
| RB | 3 | 0.66 | 0.65 |
| S | 24 | 3.81 | 1.46 |
| TE | 11 | 2.69 | 1.28 |
| WR | 22 | 5.07 | 2.02 |
