# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.31 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.92 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.46 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.62 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.05 | 1-2.5 | ok |
| ages | Oldest active | 37.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.49 | 25-25.8 | ok |
| ages | LS mean age | 28.33 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.83 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.88 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=88) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=61) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=68) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=75) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 29.50 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=72) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=57) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=83) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.99 | 88-99 | ok |
| cap | Restructures per team a season | 0.46 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 87.79 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 76.33 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 43.60 | 45-55 | **watch** |
| contracts | Market resets a season (a position's biggest deal new) | 7.00 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.26 | 3-30 | ok |
| contracts | Escalators earned a season | 9.60 | 1-60 | ok |
| contracts | Role terms broken a season | 13.40 | 1-10 | **watch** |
| fa | Verbal agreements that fell through (%) | 1.72 | 1-10 | ok |
| fa | Visits declined (%) | 17.40 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.29 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 64.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 8.00 | 2-6 | **watch** |
| churn | All trades a year | 108.00 | 85-110 | ok |
| churn | Free-agent signings a year | 992.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 2.80 | 2-6 | ok |
| owner | GMs fired a year | 4.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.87 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.16 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.68 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.92 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 79.02 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.58 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.54 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.68 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.76 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.84 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.90 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 48.14 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.54 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.63 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.02 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.86 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.80 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.18 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.17 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.67 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.81 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.59 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.71 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.03 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.43 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 87.02 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.82 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.74 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.52 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 7.21 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.64 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 96.55 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.30 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 3.60 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.40 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 20.75 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 43.75 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.34 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 12.10 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 13.55 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.02 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 9.87 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 4.90 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 280.80 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 105.50 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 49.21 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 4.41 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 16.14 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -18.35 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 58.14 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.21 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.10 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.35 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.15 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.00 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.35 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 0.68 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.88 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.06 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.05 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 65.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.41 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.85 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.26 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.88 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.07 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.99 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.78 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.71 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.05 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.09 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 273.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.71 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.90 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.59 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.33 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.13 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.36 | 27.48 | 21.99 | 6.37 | 1 | 40 | 12.88 | 69.28 | 15 | 0 | 94.21 | 7.91 | 0 | 12 | 52 | 1 | 0 (0, 0) |
| 2028 | 25.97 | 26.83 | 17.16 | 4.25 | 0 | 37 | 8.97 | 69.34 | 17 | 0 | 95.22 | 10.03 | 0 | 791 | 78 | 3 | 373 (32, 10) |
| 2029 | 25.8 | 26.6 | 13.68 | 2.89 | 0 | 38 | 9.81 | 69.23 | 16 | 0 | 93.78 | 8.26 | 0 | 968 | 45 | 2 | 236 (29, 7) |
| 2030 | 25.91 | 26.62 | 13.09 | 2.89 | 0 | 36 | 9.47 | 69.27 | 16 | 0 | 90.9 | 10.6 | 0 | 946 | 45 | 1 | 256 (27, 5) |
| 2031 | 26.03 | 26.78 | 12.09 | 3.24 | 0 | 37 | 9.66 | 69.32 | 13 | 0 | 92.01 | 10.74 | 0 | 915 | 73 | 9 | 327 (26, 3) |
| 2032 | 26.26 | 26.86 | 11.62 | 3.54 | 0 | 38 | 8.84 | 69.32 | 9 | 0 | 91.34 | 14.75 | 0 | 1015 | 70 | 5 | 344 (27, 3) |
| 2033 | 26.3 | 26.8 | 9.43 | 2.95 | 0 | 38 | 9.41 | 69.26 | 10 | 0 | 93.17 | 12.7 | 0 | 1000 | 75 | 4 | 317 (27, 3) |
| 2034 | 26.33 | 26.89 | 10.26 | 2.3 | 0 | 38 | 10.63 | 69.07 | 10 | 0 | 92.64 | 12.34 | 0 | 981 | 85 | 2 | 316 (27, 3) |
| 2035 | 26.3 | 27.01 | 11.79 | 1.89 | 0 | 36 | 10.34 | 69.12 | 11 | 0 | 91.67 | 9.48 | 0 | 1006 | 72 | 1 | 347 (28, 3) |
| 2036 | 26.36 | 27.05 | 14.21 | 2.42 | 0 | 38 | 9.94 | 68.73 | 10 | 0 | 91.15 | 12.18 | 0 | 959 | 58 | 2 | 368 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 12-13, aggressive >= 15. Over 10 seasons: 280.8 claims and 105.5 trades a season; 49.21 % of acquisitions worse than the read (mean read minus truth -0.04).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 90 | 7.43 | 2.57 | 900 | 40.22 | -0.94 |
| middle | 98 | 8.73 | 3.83 | 1231 | 50.12 | 0 |
| aggressive | 77 | 9.99 | 4.42 | 1109 | 56.36 | 0.71 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 51 | 0 | 1 | 36 | 1 | 0 | 3 | 0 | 0, 0 |
| 2028 | 76 | 9 | 2 | 36 | 0 | 3 | 9 | 0 | 0, 0 |
| 2029 | 45 | 6 | 0 | 36 | 0 | 2 | 5 | 0 | 0, 0 |
| 2030 | 44 | 9 | 1 | 36 | 0 | 1 | 21 | 5 | 0, 0 |
| 2031 | 68 | 9 | 5 | 36 | 1 | 8 | 16 | 14 | 1, 0 |
| 2032 | 64 | 12 | 6 | 36 | 0 | 5 | 5 | 12 | 0, 0 |
| 2033 | 67 | 17 | 8 | 36 | 0 | 4 | 12 | 6 | 0, 0 |
| 2034 | 71 | 19 | 14 | 36 | 0 | 2 | 7 | 5 | 0, 0 |
| 2035 | 61 | 8 | 11 | 36 | 0 | 1 | 4 | 10 | 2, 0 |
| 2036 | 57 | 9 | 1 | 36 | 0 | 2 | 7 | 6 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 88 | 7.08 | 6.06 | 1.89 | 3.99 | 5.65 | 81.2 / 27.4 |
| DL | 179 | 8.14 | 7.17 | 1.25 | 4.74 | 6.86 | 82.2 / 28.2 |
| Edge | 62 | 11.34 | 7.89 | 2.16 | 4.31 | 9.98 | 83.8 / 27.8 |
| FB | 23 | 0.81 | 0.7 | 0.53 | 0.68 | 0.59 | 75.6 / 27.8 |
| K | 36 | 1.68 | 1.47 | 0.76 | 1.52 | 1.38 | 82 / 32.4 |
| LB | 98 | 5.5 | 4.16 | 0.86 | 2.39 | 4.43 | 84.4 / 27.8 |
| LS | 42 | 0.59 | 0.55 | 0.39 | 0.53 | 0.4 | 75.6 / 29.6 |
| OL | 215 | 8.04 | 6.81 | 1.59 | 2.88 | 8.37 | 88.8 / 31.4 |
| P | 59 | 1.12 | 1.06 | 0.7 | 1.02 | 1.03 | 84.6 / 34.2 |
| QB | 59 | 5.92 | 5.22 | 2.85 | 4.61 | 7.12 | 75.8 / 31.4 |
| RB | 25 | 4.78 | 3.26 | 0.89 | 3.84 | 3.9 | 81 / 26.4 |
| S | 88 | 4.76 | 3.79 | 1.34 | 2.49 | 4.06 | 79.6 / 28.4 |
| TE | 81 | 4.75 | 3.94 | 0.94 | 2.33 | 4 | 84 / 29.4 |
| WR | 98 | 9.21 | 6.77 | 1.91 | 3.99 | 7.67 | 82.4 / 28.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 14 | 16 |
| 2029 | 10 | 8 | 29 |
| 2030 | 10 | 6 | 14 |
| 2031 | 8 | 7 | 34 |
| 2032 | 7 | 13 | 17 |
| 2033 | 8 | 15 | 16 |
| 2034 | 7 | 19 | 13 |
| 2035 | 7 | 9 | 16 |
| 2036 | 5 | 8 | 21 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 207 | 10.75 | 40 | 157 | 0 | 0 | 0 | 0 | 10 |
| 2029 | 184 | 7.14 | 21 | 119 | 12 | 1 | 0 | 1 | 30 |
| 2030 | 139 | 12.66 | 14 | 110 | 0 | 0 | 0 | 3 | 12 |
| 2031 | 146 | 5.33 | 14 | 73 | 1 | 11 | 2 | 5 | 40 |
| 2032 | 134 | 13.98 | 13 | 101 | 2 | 5 | 1 | 0 | 12 |
| 2033 | 129 | 11.47 | 10 | 69 | 2 | 9 | 4 | 2 | 33 |
| 2034 | 136 | 10.09 | 10 | 69 | 6 | 6 | 0 | 5 | 40 |
| 2035 | 162 | 6.45 | 11 | 87 | 9 | 2 | 2 | 5 | 46 |
| 2036 | 173 | 1.35 | 16 | 98 | 7 | 10 | 7 | 5 | 30 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.06 | 0.41 | 0.73 | 0 | -0.27 | -0.04 | 0.29 | 10.41 | 5.84 | -4.75 | -12.56 | 0 | 0 (0) |
| 2029 | -0.11 | 0.46 | 0.8 | 0 | -0.22 | -0.03 | -0.04 | 11.26 | 4.66 | -3.15 | -13.86 | 0 | 0 (0) |
| 2030 | 0.04 | 0.49 | 0.83 | 0 | -0.21 | -0.03 | -0.07 | 10.97 | 4.78 | -3.23 | -13.49 | 0 | 0 (0) |
| 2031 | 0.05 | 0.44 | 0.8 | 0 | -0.23 | -0.02 | 0.04 | 11.01 | 5.61 | -3.63 | -13.98 | 0 | 0 (0) |
| 2032 | 0 | 0.47 | 0.79 | 0 | -0.24 | -0.04 | 0.02 | 10.06 | 6.03 | -2.87 | -14.23 | 0 | 0 (0) |
| 2033 | -0.06 | 0.42 | 0.76 | 0 | -0.25 | -0.04 | 0.03 | 10.77 | 6.55 | -3.42 | -14.88 | 0 | 0 (0) |
| 2034 | -0.19 | 0.41 | 0.75 | 0 | -0.25 | -0.03 | 0 | 12.27 | 5.01 | -3.09 | -15.26 | 0 | 0 (0) |
| 2035 | 0.04 | 0.44 | 0.78 | 0 | -0.24 | -0.03 | -0.02 | 11.94 | 5.42 | -3.62 | -14.63 | 0 | 0 (0) |
| 2036 | -0.39 | 0.43 | 0.81 | 0 | -0.26 | -0.03 | 0.03 | 11.21 | 5.73 | -4.14 | -14.18 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.57 |
| DL | 26.17 |
| Edge | 26.02 |
| FB | 25.36 |
| K | 26.91 |
| LB | 25.07 |
| LS | 27.59 |
| OL | 26.85 |
| P | 27.34 |
| QB | 28.69 |
| RB | 25.38 |
| S | 26.17 |
| ST | 27.26 |
| TE | 27.02 |
| WR | 26.37 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 30 | 5.2 | 1.66 |
| DL | 44 | 5.94 | 0.62 |
| Edge | 20 | 3.49 | 2.09 |
| FB | 3 | 0.61 | 0.55 |
| K | 4 | 1.45 | 1.44 |
| LB | 17 | 2.48 | 0.58 |
| LS | 5 | 0.52 | 0.57 |
| OL | 40 | 6.54 | 1.73 |
| P | 12 | 0.88 | 0.65 |
| QB | 15 | 5.24 | 3.67 |
| RB | 9 | 3.32 | 1.33 |
| S | 20 | 3.38 | 1.43 |
| TE | 16 | 3.17 | 0.97 |
| WR | 19 | 3.41 | 2.29 |
