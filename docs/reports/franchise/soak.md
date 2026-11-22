# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.45 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.15 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.78 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.48 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.75 | 1-2.5 | **watch** |
| ages | Oldest active | 37.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.44 | 25-25.8 | ok |
| ages | LS mean age | 27.78 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.40 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.06 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=95) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=45) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=67) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=77) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=89) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=54) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=56) | 27.50 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=83) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.31 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 13.11 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 51.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 6.20 | 2-6 | **watch** |
| churn | All trades a year | 93.80 | 85-110 | ok |
| churn | Free-agent signings a year | 920.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 2.60 | 2-6 | ok |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.88 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.46 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.90 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.70 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.62 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.74 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.62 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.62 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.66 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.88 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.89 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.68 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.16 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.42 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.80 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.08 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.11 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.35 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.52 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.03 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.79 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.97 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.65 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.76 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.67 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.49 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.84 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.10 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.79 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.51 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 24.54 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.64 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.20 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 2.20 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 34.12 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 24.92 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 64.56 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.53 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 8.70 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 12.51 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.15 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.58 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 4.90 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 234.50 | 180-280 | ok |
| fog | Trades a season (about 90) | 100.30 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 51.68 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 5.78 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 19.52 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.15 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 77.89 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.15 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.45 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.85 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.25 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.60 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.88 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 2.13 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.46 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.12 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.10 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.95 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.11 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.06 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.61 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.76 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.75 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.21 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.93 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 295.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 54.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 13.04 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.03 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 4.14 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 7.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 6.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.36 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.19 | -0.1-0.1 | **watch** |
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

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-12, aggressive >= 15. Over 10 seasons: 234.5 claims and 100.3 trades a season; 51.68 % of acquisitions worse than the read (mean read minus truth 0.25).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 73 | 4.47 | 1.81 | 458 | 37.99 | -1.35 |
| middle | 94 | 8.46 | 3.56 | 1130 | 52.57 | 0.25 |
| aggressive | 80 | 8.3 | 3.76 | 965 | 57.51 | 0.96 |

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

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 143 | 6.99 | 5.72 | 1.07 | 2.74 | 6.08 | 81.8 / 27.8 |
| DL | 262 | 10.07 | 8.24 | 1.28 | 3.65 | 8.35 | 85 / 29 |
| Edge | 112 | 7.56 | 5.85 | 1.31 | 3.44 | 7.05 | 79.2 / 28.6 |
| FB | 61 | 0.77 | 0.71 | 0.48 | 0.66 | 0.62 | 77.4 / 28.4 |
| K | 59 | 1.57 | 1.42 | 0.57 | 1.37 | 1.31 | 80.6 / 32.2 |
| LB | 160 | 4.27 | 3.18 | 0.43 | 1.63 | 3.92 | 82.4 / 28.6 |
| LS | 57 | 0.6 | 0.56 | 0.39 | 0.52 | 0.42 | 78.4 / 31.8 |
| OL | 275 | 7.33 | 6.38 | 1.25 | 2.71 | 6.31 | 83.6 / 31 |
| P | 99 | 1.09 | 1.02 | 0.61 | 0.9 | 0.99 | 84 / 34 |
| QB | 90 | 7.49 | 6.26 | 1.73 | 4.62 | 7.81 | 76.8 / 30.6 |
| RB | 75 | 3.2 | 2.39 | 0.39 | 1.51 | 3.15 | 78.4 / 27 |
| S | 159 | 3.82 | 3.19 | 0.78 | 2.14 | 3.78 | 79 / 29.2 |
| TE | 119 | 3.95 | 3.37 | 0.6 | 1.72 | 3.78 | 82.8 / 31.6 |
| WR | 185 | 10.22 | 8.46 | 1.22 | 3.34 | 8.78 | 83.6 / 29 |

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

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.31 |
| DL | 26.34 |
| Edge | 25.85 |
| FB | 26 |
| K | 26.97 |
| LB | 25.25 |
| LS | 26.81 |
| OL | 26.96 |
| P | 26.84 |
| QB | 28.82 |
| RB | 25.25 |
| S | 26.35 |
| ST | 26.89 |
| TE | 27.64 |
| WR | 26.62 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 47 | 5.04 | 1 |
| DL | 68 | 5.3 | 1.6 |
| Edge | 35 | 2.63 | 0.46 |
| FB | 9 | 0.62 | 0.42 |
| K | 19 | 1.27 | 0.54 |
| LB | 21 | 1.65 | 0.54 |
| LS | 9 | 0.54 | 0.52 |
| OL | 55 | 5.59 | 1.15 |
| P | 7 | 0.64 | 0.53 |
| QB | 23 | 5.19 | 1.25 |
| RB | 26 | 1.42 | 0.36 |
| S | 35 | 2.36 | 0.78 |
| TE | 30 | 3.09 | 0.55 |
| WR | 52 | 6.88 | 1.2 |
