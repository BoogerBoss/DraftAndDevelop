# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.49 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.14 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.25 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.43 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.71 | 1-2.5 | **watch** |
| ages | Oldest active | 37.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.48 | 25-25.8 | ok |
| ages | LS mean age | 27.72 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.15 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.92 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=78) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=47) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=67) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=78) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=32) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=80) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=51) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=81) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 94.07 | 88-99 | ok |
| cap | Restructures per team a season | 0.54 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.57 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 57.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.20 | 2-6 | ok |
| churn | All trades a year | 98.40 | 85-110 | ok |
| churn | Free-agent signings a year | 880.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 3.20 | 2-6 | ok |
| owner | GMs fired a year | 4.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.24 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.11 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 13.08 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.98 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.36 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.76 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.82 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.65 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | ok |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.48 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.66 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.84 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.86 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.32 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 47.50 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.77 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.68 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.00 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.81 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.67 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.46 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.06 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.71 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.78 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.61 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.71 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.03 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.46 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.25 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.33 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.79 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.43 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 36.33 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.66 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.00 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 3.40 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 8.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 34.03 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 23.29 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 48.18 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.84 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 8.10 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 12.26 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.43 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.46 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 4.40 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 248.20 | 180-280 | ok |
| fog | Trades a season (about 90) | 99.00 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 52.05 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 3.25 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 14.65 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -2.86 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 78.91 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.18 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.52 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.65 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.30 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.40 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.75 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.51 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 2.44 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.18 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.35 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 69.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.93 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.78 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.42 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.10 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.99 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.79 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.61 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.15 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.91 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 309.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 13.12 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.95 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 4.65 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | 0.07 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.12 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.12 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.43 | 27.57 | 23.05 | 6.43 | 1 | 40 | 12.94 | 69.33 | 13 | 0 | 95.44 | 9.97 | 0 | 2 | 54 | 0 | 0 (0, 0) |
| 2028 | 26.06 | 26.98 | 18.1 | 4.42 | 0 | 37 | 8.63 | 69.65 | 19 | 0 | 96.5 | 11.47 | 0 | 748 | 77 | 3 | 383 (32, 10) |
| 2029 | 25.98 | 26.79 | 15.21 | 3.77 | 0 | 37 | 9.03 | 69.6 | 15 | 0 | 95.26 | 11.03 | 0 | 910 | 52 | 1 | 227 (29, 7) |
| 2030 | 25.98 | 26.74 | 13.86 | 3.48 | 0 | 38 | 8.94 | 69.53 | 14 | 0 | 94.11 | 9.86 | 0 | 807 | 52 | 4 | 260 (27, 5) |
| 2031 | 26.11 | 26.84 | 12.38 | 3.01 | 0 | 37 | 9.13 | 69.6 | 14 | 0 | 94.82 | 11.95 | 0 | 826 | 60 | 5 | 303 (27, 3) |
| 2032 | 26.3 | 26.96 | 12.15 | 2.89 | 0 | 38 | 8.22 | 69.66 | 12 | 0 | 95.06 | 13.36 | 0 | 805 | 60 | 4 | 310 (27, 3) |
| 2033 | 26.52 | 27.13 | 11.14 | 2.71 | 0 | 37 | 8.81 | 69.8 | 8 | 0 | 94.55 | 13.43 | 0 | 890 | 67 | 3 | 320 (27, 4) |
| 2034 | 26.47 | 27.15 | 11.32 | 1.83 | 0 | 37 | 9.81 | 69.46 | 8 | 0 | 93.13 | 11.34 | 0 | 924 | 57 | 4 | 329 (27, 3) |
| 2035 | 26.51 | 27.21 | 13.74 | 2.12 | 0 | 36 | 10.19 | 69.45 | 14 | 0 | 93.67 | 11.72 | 0 | 876 | 59 | 2 | 352 (28, 3) |
| 2036 | 26.64 | 27.26 | 17.92 | 2.59 | 0 | 37 | 8.72 | 69.23 | 10 | 0 | 93.92 | 13 | 0 | 909 | 69 | 3 | 342 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 16. Over 10 seasons: 248.2 claims and 99 trades a season; 52.05 % of acquisitions worse than the read (mean read minus truth 0.24).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 99 | 7.15 | 2.61 | 966 | 43.79 | -0.62 |
| middle | 105 | 7.98 | 2.76 | 1128 | 50.89 | 0.1 |
| aggressive | 66 | 8.89 | 4.12 | 859 | 58.44 | 0.98 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 52 | 0 | 2 | 36 | 0 | 0 | 4 | 0 | 0, 0 |
| 2028 | 74 | 8 | 3 | 36 | 1 | 2 | 7 | 0 | 0, 0 |
| 2029 | 48 | 7 | 4 | 36 | 0 | 1 | 4 | 0 | 0, 0 |
| 2030 | 51 | 7 | 1 | 36 | 1 | 3 | 25 | 4 | 0, 0 |
| 2031 | 53 | 8 | 7 | 36 | 0 | 5 | 13 | 4 | 1, 0 |
| 2032 | 55 | 8 | 5 | 36 | 0 | 4 | 9 | 4 | 0, 0 |
| 2033 | 61 | 13 | 6 | 36 | 0 | 3 | 10 | 0 | 0, 0 |
| 2034 | 49 | 8 | 8 | 36 | 0 | 4 | 6 | 2 | 0, 0 |
| 2035 | 54 | 7 | 5 | 36 | 0 | 2 | 6 | 0 | 0, 0 |
| 2036 | 67 | 11 | 2 | 36 | 0 | 3 | 9 | 0 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 152 | 7.36 | 6.45 | 1.22 | 2.9 | 6.31 | 83.2 / 29.2 |
| DL | 226 | 8.68 | 7.54 | 1.19 | 3.99 | 7.63 | 84.2 / 29.4 |
| Edge | 108 | 9.88 | 7.64 | 1.95 | 4.8 | 8.53 | 81.6 / 28.8 |
| FB | 53 | 0.7 | 0.66 | 0.45 | 0.64 | 0.56 | 75 / 27.2 |
| K | 79 | 1.91 | 1.68 | 0.54 | 1.33 | 1.5 | 83.8 / 31.4 |
| LB | 147 | 3.82 | 3.05 | 0.52 | 1.48 | 3.81 | 81.8 / 30.2 |
| LS | 63 | 0.59 | 0.57 | 0.38 | 0.55 | 0.42 | 79.2 / 31.4 |
| OL | 247 | 8.08 | 7.1 | 1.28 | 2.93 | 8.17 | 89 / 32.4 |
| P | 104 | 1.16 | 1.07 | 0.65 | 0.88 | 1.01 | 85 / 33.2 |
| QB | 94 | 9.06 | 7.07 | 1.66 | 4.62 | 8.95 | 79.2 / 30.6 |
| RB | 47 | 2.6 | 2.02 | 0.43 | 1.63 | 3.06 | 77.6 / 27 |
| S | 162 | 4.12 | 3.46 | 0.79 | 2.2 | 3.68 | 79.2 / 30.2 |
| TE | 135 | 3.99 | 3.07 | 0.6 | 1.46 | 3.67 | 83.2 / 31.6 |
| WR | 175 | 9.67 | 7.38 | 1.65 | 3.55 | 8 | 83.4 / 29.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 14 | 12 | 13 |
| 2029 | 9 | 7 | 28 |
| 2030 | 8 | 7 | 16 |
| 2031 | 10 | 5 | 32 |
| 2032 | 8 | 7 | 18 |
| 2033 | 7 | 7 | 15 |
| 2034 | 8 | 6 | 14 |
| 2035 | 6 | 8 | 22 |
| 2036 | 4 | 7 | 24 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 222 | 15.85 | 56 | 158 | 0 | 0 | 0 | 1 | 7 |
| 2029 | 201 | 2.65 | 41 | 125 | 2 | 0 | 3 | 1 | 29 |
| 2030 | 159 | 0 | 37 | 103 | 3 | 1 | 0 | 0 | 15 |
| 2031 | 134 | 7.81 | 32 | 85 | 2 | 0 | 1 | 0 | 14 |
| 2032 | 130 | 3.51 | 23 | 93 | 3 | 1 | 0 | 0 | 10 |
| 2033 | 124 | 23.23 | 22 | 93 | 5 | 0 | 2 | 0 | 2 |
| 2034 | 124 | 7.11 | 17 | 89 | 3 | 1 | 0 | 2 | 12 |
| 2035 | 150 | 5.28 | 31 | 113 | 0 | 0 | 0 | 0 | 6 |
| 2036 | 167 | 11.18 | 46 | 115 | 0 | 0 | 0 | 1 | 5 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.32 | 0.42 | 0.72 | 0 | -0.3 | -0.05 | 0.29 | 10.11 | 6.17 | -4.74 | -12.29 | 0 | 0 (0) |
| 2029 | -0.05 | 0.46 | 0.79 | 0 | -0.24 | -0.03 | -0.05 | 10.45 | 5.02 | -3.17 | -13.28 | 0 | 0 (0) |
| 2030 | -0.07 | 0.49 | 0.83 | 0 | -0.25 | -0.04 | -0.08 | 10.42 | 5.11 | -3.12 | -13.43 | 0 | 0 (0) |
| 2031 | 0.07 | 0.45 | 0.82 | 0 | -0.23 | -0.03 | 0.04 | 10.51 | 5.58 | -3.1 | -13.98 | 0 | 0 (0) |
| 2032 | 0.05 | 0.47 | 0.79 | 0 | -0.24 | -0.03 | 0.04 | 9.4 | 6.42 | -2.94 | -13.86 | 0 | 0 (0) |
| 2033 | 0.14 | 0.42 | 0.77 | 0 | -0.26 | -0.04 | -0.02 | 10.24 | 6 | -3.59 | -13.38 | 0 | 0 (0) |
| 2034 | -0.33 | 0.38 | 0.73 | 0 | -0.25 | -0.03 | -0.02 | 11.39 | 6.61 | -3.79 | -15.34 | 0 | 0 (0) |
| 2035 | -0.01 | 0.4 | 0.74 | 0 | -0.27 | -0.03 | -0.02 | 11.88 | 5.8 | -4.18 | -14.33 | 0 | 0 (0) |
| 2036 | -0.22 | 0.42 | 0.78 | 0 | -0.31 | -0.04 | 0.02 | 9.98 | 6.53 | -3.92 | -13.67 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.58 |
| DL | 26.71 |
| Edge | 26.17 |
| FB | 26.12 |
| K | 26.16 |
| LB | 25.27 |
| LS | 27.43 |
| OL | 27.19 |
| P | 26.66 |
| QB | 29.43 |
| RB | 25.36 |
| S | 26.35 |
| ST | 26.64 |
| TE | 27.64 |
| WR | 26.83 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 35 | 3.43 | 1.04 |
| DL | 51 | 5.1 | 1.78 |
| Edge | 29 | 4.58 | 2.02 |
| FB | 11 | 0.62 | 0.43 |
| K | 19 | 1.32 | 0.57 |
| LB | 37 | 2.17 | 0.4 |
| LS | 4 | 0.53 | 0.55 |
| OL | 55 | 6.16 | 1.62 |
| P | 8 | 0.73 | 0.64 |
| QB | 18 | 4.11 | 1.01 |
| RB | 15 | 0.75 | 0.41 |
| S | 45 | 3.14 | 0.82 |
| TE | 32 | 1.9 | 0.66 |
| WR | 46 | 6.64 | 1.52 |
