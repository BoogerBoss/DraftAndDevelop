# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.30 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.95 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.14 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.23 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.86 | 1-2.5 | **watch** |
| ages | Oldest active | 38.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.20 | 1-4 | **watch** |
| ages | RB mean age | 25.70 | 25-25.8 | ok |
| ages | LS mean age | 27.71 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.76 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.92 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=95) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=54) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=43) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=69) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=83) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=26) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=78) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=52) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=84) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.22 | 88-99 | ok |
| cap | Restructures per team a season | 0.43 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 77.82 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 65.00 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 46.16 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 7.40 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.14 | 3-30 | ok |
| contracts | Escalators earned a season | 14.80 | 1-60 | ok |
| contracts | Role terms broken a season | 16.80 | 1-10 | **watch** |
| fa | Verbal agreements that fell through (%) | 4.35 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.89 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | No-trade clauses in force | 9.60 | 1-40 | ok |
| fa | Visits declined (%) | 21.33 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.43 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 63.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.60 | 2-6 | ok |
| churn | All trades a year | 104.20 | 85-110 | ok |
| churn | Free-agent signings a year | 1059.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 3.20 | 2-6 | ok |
| owner | GMs fired a year | 3.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.30 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.87 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 13.34 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.98 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.62 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.74 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.64 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 29.04 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.62 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.91 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.91 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.32 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.74 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 1.00 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.86 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.82 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.80 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.38 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.69 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.13 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.66 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.76 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.60 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.70 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.93 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.41 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.49 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.27 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.73 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.56 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 22.73 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.63 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 96.30 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 2.80 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.33 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 23.18 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 41.38 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.72 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 9.90 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 13.05 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.76 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.08 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 4.40 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 266.40 | 180-280 | ok |
| fog | Trades a season (about 90) | 105.40 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 50.01 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 4.30 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 13.94 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -19.53 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 58.74 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.18 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.15 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.95 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.00 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.45 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.95 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.50 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 3.38 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.21 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.26 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.40 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.79 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.73 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.24 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.84 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.16 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.04 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.76 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.68 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.08 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.86 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 296.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 53.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.97 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.07 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.88 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.24 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.16 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.34 | 27.53 | 21.7 | 6.31 | 1 | 40 | 12.97 | 69.22 | 14 | 0 | 94.38 | 8.18 | 0 | 12 | 52 | 0 | 0 (0, 0) |
| 2028 | 25.96 | 26.96 | 16.75 | 4.3 | 0 | 37 | 8.94 | 69.38 | 17 | 0 | 95.26 | 10.21 | 0 | 789 | 93 | 3 | 389 (32, 10) |
| 2029 | 25.81 | 26.65 | 14.09 | 3.3 | 0 | 38 | 10.13 | 69.15 | 13 | 0 | 93.09 | 10.12 | 0 | 1024 | 54 | 2 | 239 (28, 7) |
| 2030 | 25.92 | 26.6 | 13.33 | 3.48 | 0 | 38 | 9.41 | 69.32 | 15 | 0 | 90.74 | 9.75 | 0 | 917 | 63 | 2 | 257 (27, 5) |
| 2031 | 26.01 | 26.69 | 11.38 | 2.83 | 0 | 39 | 9.06 | 69.51 | 13 | 0 | 93.26 | 10.55 | 0 | 960 | 61 | 9 | 307 (27, 3) |
| 2032 | 26.27 | 26.85 | 10.61 | 3.24 | 1 | 40 | 8.25 | 69.65 | 12 | 0 | 93.78 | 13.22 | 0 | 970 | 65 | 1 | 292 (27, 3) |
| 2033 | 26.2 | 26.78 | 8.49 | 2.18 | 0 | 38 | 10.03 | 69.04 | 8 | 0 | 90.76 | 13.92 | 0 | 1069 | 70 | 4 | 329 (27, 3) |
| 2034 | 26.33 | 26.87 | 10.32 | 1.77 | 0 | 38 | 9.81 | 69.23 | 11 | 0 | 91.1 | 13.39 | 0 | 1041 | 65 | 5 | 328 (28, 3) |
| 2035 | 26.25 | 27.04 | 10.97 | 1.65 | 0 | 37 | 11.03 | 68.92 | 11 | 0 | 91.43 | 12.16 | 0 | 1117 | 69 | 2 | 354 (28, 3) |
| 2036 | 26.44 | 27.19 | 15.33 | 2.3 | 0 | 37 | 9.66 | 68.9 | 10 | 0 | 89.03 | 9.48 | 0 | 1102 | 72 | 4 | 347 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-12, aggressive >= 15. Over 10 seasons: 266.4 claims and 105.4 trades a season; 50.01 % of acquisitions worse than the read (mean read minus truth 0.02).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 72 | 6.99 | 2.39 | 675 | 40.74 | -0.94 |
| middle | 86 | 7.99 | 3.65 | 1001 | 50.15 | 0.08 |
| aggressive | 75 | 9.04 | 4.64 | 1026 | 54.68 | 0.45 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 51 | 0 | 1 | 36 | 0 | 0 | 5 | 0 | 0, 0 |
| 2028 | 89 | 10 | 4 | 36 | 0 | 3 | 7 | 0 | 0, 0 |
| 2029 | 52 | 13 | 2 | 36 | 0 | 2 | 5 | 4 | 0, 0 |
| 2030 | 62 | 7 | 1 | 36 | 0 | 2 | 19 | 13 | 0, 0 |
| 2031 | 58 | 5 | 3 | 36 | 1 | 8 | 16 | 3 | 2, 0 |
| 2032 | 61 | 7 | 4 | 36 | 0 | 1 | 10 | 9 | 0, 0 |
| 2033 | 64 | 12 | 6 | 36 | 0 | 4 | 8 | 4 | 0, 0 |
| 2034 | 62 | 14 | 3 | 36 | 1 | 4 | 5 | 9 | 0, 0 |
| 2035 | 64 | 9 | 5 | 36 | 0 | 2 | 5 | 5 | 2, 0 |
| 2036 | 67 | 16 | 5 | 36 | 0 | 4 | 5 | 2 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 115 | 7.29 | 6.16 | 1.65 | 3.6 | 5.68 | 81.4 / 28 |
| DL | 216 | 7.72 | 7 | 1.41 | 4.21 | 6.9 | 81.8 / 28 |
| Edge | 77 | 8.24 | 6.04 | 2.46 | 3.63 | 7.62 | 80 / 28.8 |
| FB | 27 | 0.92 | 0.8 | 0.43 | 0.8 | 0.69 | 78.6 / 28.4 |
| K | 34 | 1.97 | 1.67 | 0.96 | 1.68 | 1.63 | 84.6 / 32.4 |
| LB | 88 | 3.49 | 2.96 | 0.87 | 2.01 | 2.73 | 77.2 / 28.6 |
| LS | 53 | 0.62 | 0.57 | 0.37 | 0.55 | 0.37 | 72.8 / 30.4 |
| OL | 265 | 7.51 | 6.95 | 1.5 | 3.45 | 7.12 | 86 / 30.6 |
| P | 71 | 1.15 | 1.02 | 0.67 | 0.9 | 0.99 | 84.4 / 34 |
| QB | 81 | 7.67 | 5.85 | 2.41 | 3.91 | 8.5 | 78 / 31.6 |
| RB | 32 | 4.89 | 3.56 | 0.67 | 2.49 | 4.47 | 82.8 / 26.8 |
| S | 116 | 4.09 | 3.41 | 1.12 | 1.9 | 4.08 | 79.6 / 28.8 |
| TE | 74 | 4.87 | 4 | 1.02 | 3.06 | 4.27 | 85 / 28.6 |
| WR | 137 | 8.7 | 6.86 | 1.75 | 4.14 | 7.7 | 82.4 / 28.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 9 | 14 | 20 |
| 2029 | 10 | 6 | 27 |
| 2030 | 9 | 2 | 12 |
| 2031 | 12 | 13 | 27 |
| 2032 | 12 | 15 | 14 |
| 2033 | 9 | 13 | 20 |
| 2034 | 6 | 15 | 11 |
| 2035 | 6 | 10 | 21 |
| 2036 | 4 | 11 | 11 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 218 | 20.39 | 48 | 156 | 0 | 0 | 0 | 3 | 11 |
| 2029 | 208 | 1.41 | 26 | 154 | 2 | 1 | 0 | 0 | 25 |
| 2030 | 158 | 0.25 | 20 | 102 | 3 | 6 | 0 | 2 | 25 |
| 2031 | 154 | 8.29 | 19 | 69 | 6 | 10 | 2 | 0 | 48 |
| 2032 | 125 | 31.99 | 15 | 84 | 4 | 7 | 2 | 0 | 13 |
| 2033 | 146 | 6.2 | 10 | 69 | 0 | 6 | 2 | 6 | 53 |
| 2034 | 137 | 34.16 | 8 | 100 | 3 | 5 | 0 | 2 | 19 |
| 2035 | 167 | 2.62 | 15 | 109 | 9 | 1 | 1 | 4 | 28 |
| 2036 | 164 | 8.32 | 18 | 129 | 6 | 3 | 1 | 0 | 7 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.15 | 0.41 | 0.72 | 0 | -0.29 | -0.05 | 0.28 | 10.4 | 5.98 | -4.99 | -12.32 | 0 | 0 (0) |
| 2029 | -0.23 | 0.46 | 0.79 | 0 | -0.21 | -0.03 | -0.02 | 11.61 | 4.67 | -3.48 | -14.02 | 0 | 0 (0) |
| 2030 | 0.17 | 0.49 | 0.83 | 0 | -0.22 | -0.03 | -0.05 | 10.9 | 5.62 | -2.73 | -14.63 | 0 | 0 (0) |
| 2031 | 0.19 | 0.45 | 0.82 | 0 | -0.21 | -0.02 | 0.03 | 10.39 | 5.95 | -2.84 | -14.38 | 0 | 0 (0) |
| 2032 | 0.14 | 0.47 | 0.8 | 0 | -0.24 | -0.03 | 0.04 | 9.42 | 5.89 | -2.65 | -13.57 | 0 | 0 (0) |
| 2033 | -0.61 | 0.42 | 0.76 | 0 | -0.23 | -0.03 | -0.05 | 11.45 | 6.66 | -3.61 | -15.98 | 0 | 0 (0) |
| 2034 | 0.19 | 0.42 | 0.77 | 0 | -0.24 | -0.03 | -0.04 | 11.36 | 5.93 | -2.87 | -15.11 | 0 | 0 (0) |
| 2035 | -0.31 | 0.42 | 0.75 | 0 | -0.23 | -0.03 | -0.01 | 12.72 | 6.27 | -3.93 | -16.26 | 0 | 0 (0) |
| 2036 | -0.01 | 0.41 | 0.79 | 0 | -0.25 | -0.04 | 0.01 | 10.94 | 6.24 | -3.31 | -14.8 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.56 |
| DL | 26.36 |
| Edge | 26.15 |
| FB | 26.12 |
| K | 26.55 |
| LB | 25.22 |
| LS | 26.36 |
| OL | 26.72 |
| P | 27.63 |
| QB | 28.81 |
| RB | 25.48 |
| S | 26.24 |
| ST | 26.98 |
| TE | 27.41 |
| WR | 26.64 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 36 | 5.38 | 1.46 |
| DL | 55 | 6.25 | 1.95 |
| Edge | 28 | 4.25 | 1.94 |
| FB | 11 | 0.75 | 0.41 |
| K | 8 | 1.07 | 0.7 |
| LB | 17 | 1.83 | 0.81 |
| LS | 12 | 0.6 | 0.44 |
| OL | 62 | 5.76 | 1.64 |
| P | 11 | 0.75 | 0.6 |
| QB | 22 | 4.07 | 2.27 |
| RB | 12 | 1.7 | 0.57 |
| S | 36 | 1.58 | 0.93 |
| TE | 22 | 2.18 | 0.91 |
| WR | 42 | 5.82 | 1.75 |
