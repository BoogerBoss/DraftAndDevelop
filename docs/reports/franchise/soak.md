# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.33 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.01 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.64 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.39 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.03 | 1-2.5 | ok |
| ages | Oldest active | 38.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.51 | 25-25.8 | ok |
| ages | LS mean age | 28.96 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.55 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.86 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=95) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=66) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=55) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=82) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=31) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=77) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=52) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=88) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.90 | 88-99 | ok |
| cap | Restructures per team a season | 0.24 | 0.3-3 | **watch** |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 89.29 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 69.39 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 46.07 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 5.00 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.04 | 3-30 | ok |
| contracts | Escalators earned a season | 7.80 | 1-60 | ok |
| contracts | Role terms broken a season | 19.40 | 1-10 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 11.30 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 60.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 101.80 | 85-110 | ok |
| churn | Free-agent signings a year | 981.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.60 | 2-6 | ok |
| owner | GMs fired a year | 3.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.23 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.39 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.98 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.88 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.76 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.86 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.66 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.48 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.74 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.85 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.85 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.02 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.76 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 0.20 | 1-8 | **watch** |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.72 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.79 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.48 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.03 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.33 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.05 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.59 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.72 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.93 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.62 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.68 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.93 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.46 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 87.06 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.76 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.71 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.60 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 12.20 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.63 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 4.60 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.16 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 21.52 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 36.71 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.59 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 10.00 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 13.28 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.61 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.13 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 6.00 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 258.90 | 180-280 | ok |
| fog | Trades a season (about 90) | 106.60 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 48.72 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 5.49 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 17.38 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -17.72 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 57.15 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.12 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.22 | 60-72 | ok |
| health | Rostered players rated 90+ | 11.20 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.35 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.20 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 61.90 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.30 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -2.13 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.82 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.05 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.50 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 67.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.67 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.80 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.36 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.77 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.13 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.83 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.74 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.66 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.07 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.95 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 292.60 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.80 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.97 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.36 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 12.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.30 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.16 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.36 | 27.48 | 21.99 | 6.37 | 1 | 40 | 12.88 | 69.28 | 15 | 0 | 94.21 | 7.91 | 0 | 12 | 52 | 1 | 0 (0, 0) |
| 2028 | 25.92 | 26.8 | 16.75 | 4.19 | 0 | 37 | 9.06 | 69.39 | 17 | 0 | 95.43 | 9.82 | 0 | 744 | 76 | 1 | 396 (32, 10) |
| 2029 | 25.92 | 26.72 | 14.74 | 3.54 | 0 | 38 | 9.41 | 69.44 | 16 | 0 | 94.17 | 9.84 | 0 | 979 | 65 | 5 | 223 (29, 7) |
| 2030 | 25.92 | 26.67 | 13.21 | 3.3 | 0 | 38 | 9.41 | 69.51 | 15 | 0 | 93.58 | 10.18 | 0 | 943 | 66 | 1 | 286 (27, 5) |
| 2031 | 26 | 26.63 | 11.14 | 2.65 | 0 | 37 | 9.63 | 69.32 | 15 | 0 | 92.31 | 11.5 | 0 | 1004 | 71 | 4 | 306 (27, 3) |
| 2032 | 26.23 | 26.82 | 10.38 | 3.01 | 0 | 38 | 7.91 | 69.59 | 10 | 0 | 93.71 | 12.75 | 0 | 961 | 70 | 4 | 302 (27, 3) |
| 2033 | 26.35 | 26.95 | 9.85 | 3.01 | 0 | 38 | 9.5 | 69.32 | 10 | 0 | 92.54 | 9.64 | 0 | 952 | 68 | 5 | 328 (27, 3) |
| 2034 | 26.4 | 27.05 | 11.44 | 2.06 | 0 | 38 | 10.03 | 69.22 | 12 | 0 | 92.18 | 10.85 | 0 | 1068 | 53 | 6 | 329 (27, 3) |
| 2035 | 26.29 | 27.11 | 11.67 | 1.71 | 0 | 39 | 10.69 | 69.09 | 12 | 0 | 91.1 | 11.45 | 0 | 925 | 67 | 5 | 362 (28, 3) |
| 2036 | 26.39 | 27.12 | 14.86 | 2.18 | 0 | 38 | 9.63 | 68.9 | 12 | 0 | 89.97 | 11.81 | 0 | 999 | 71 | 3 | 342 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 10-12, aggressive >= 16. Over 10 seasons: 258.9 claims and 106.6 trades a season; 48.72 % of acquisitions worse than the read (mean read minus truth -0.1).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 77 | 5.74 | 2.31 | 620 | 41.94 | -0.82 |
| middle | 79 | 8.65 | 3.62 | 969 | 45.61 | -0.25 |
| aggressive | 67 | 8.61 | 4.93 | 907 | 59.32 | 0.77 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 51 | 0 | 1 | 36 | 1 | 0 | 3 | 0 | 0, 0 |
| 2028 | 72 | 10 | 4 | 36 | 0 | 1 | 11 | 0 | 0, 0 |
| 2029 | 59 | 9 | 6 | 36 | 0 | 5 | 5 | 0 | 0, 0 |
| 2030 | 62 | 16 | 4 | 36 | 0 | 1 | 20 | 10 | 0, 0 |
| 2031 | 66 | 12 | 5 | 36 | 1 | 3 | 13 | 6 | 0, 0 |
| 2032 | 66 | 8 | 4 | 36 | 0 | 4 | 7 | 7 | 0, 0 |
| 2033 | 61 | 11 | 7 | 36 | 0 | 5 | 14 | 0 | 0, 0 |
| 2034 | 49 | 6 | 4 | 36 | 0 | 6 | 7 | 0 | 0, 0 |
| 2035 | 62 | 9 | 5 | 36 | 0 | 5 | 7 | 3 | 0, 0 |
| 2036 | 66 | 2 | 5 | 36 | 0 | 3 | 8 | 3 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 88 | 6.66 | 5.25 | 1.7 | 3.27 | 5.63 | 81.2 / 27.8 |
| DL | 172 | 7.69 | 6.79 | 1.35 | 4.35 | 6.38 | 81 / 28 |
| Edge | 65 | 8.15 | 6.55 | 2.48 | 5.06 | 7 | 79.2 / 28.4 |
| FB | 32 | 0.82 | 0.71 | 0.45 | 0.67 | 0.62 | 76.8 / 28.6 |
| K | 37 | 1.83 | 1.52 | 0.97 | 1.47 | 1.61 | 85.2 / 31.6 |
| LB | 85 | 4.23 | 3.34 | 0.87 | 2.24 | 3.89 | 82.2 / 28 |
| LS | 28 | 0.58 | 0.54 | 0.38 | 0.55 | 0.42 | 77.8 / 31.6 |
| OL | 225 | 6.78 | 5.99 | 1.45 | 3.08 | 6.65 | 84.8 / 29.8 |
| P | 59 | 1.1 | 1.04 | 0.7 | 1 | 0.98 | 84.4 / 33.6 |
| QB | 60 | 7.24 | 5.92 | 2.55 | 4.84 | 7.75 | 77.4 / 27.8 |
| RB | 20 | 3.31 | 2.38 | 0.63 | 2.97 | 3.37 | 79.4 / 26.6 |
| S | 93 | 5.31 | 4.49 | 1.21 | 3.19 | 4.34 | 80.8 / 28.8 |
| TE | 59 | 3.91 | 3.16 | 0.84 | 2.88 | 3.51 | 82 / 29.6 |
| WR | 117 | 8.42 | 6.42 | 1.97 | 3.84 | 7.64 | 82.2 / 27.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 14 | 16 |
| 2029 | 9 | 11 | 23 |
| 2030 | 7 | 7 | 15 |
| 2031 | 11 | 9 | 35 |
| 2032 | 9 | 10 | 18 |
| 2033 | 9 | 13 | 20 |
| 2034 | 6 | 14 | 10 |
| 2035 | 6 | 14 | 19 |
| 2036 | 7 | 11 | 13 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 203 | 9.66 | 30 | 132 | 2 | 3 | 1 | 1 | 34 |
| 2029 | 189 | 0.86 | 19 | 123 | 0 | 5 | 1 | 1 | 40 |
| 2030 | 159 | 4.51 | 16 | 101 | 0 | 10 | 2 | 2 | 28 |
| 2031 | 145 | 0 | 11 | 81 | 5 | 9 | 8 | 0 | 31 |
| 2032 | 120 | 5.11 | 11 | 59 | 0 | 16 | 2 | 3 | 29 |
| 2033 | 132 | 3.42 | 10 | 52 | 3 | 17 | 5 | 4 | 41 |
| 2034 | 138 | 14.89 | 11 | 102 | 1 | 3 | 2 | 3 | 16 |
| 2035 | 162 | 13.9 | 7 | 99 | 2 | 8 | 4 | 4 | 38 |
| 2036 | 166 | 15.44 | 12 | 99 | 5 | 11 | 1 | 7 | 31 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.11 | 0.42 | 0.73 | 0 | -0.26 | -0.04 | 0.29 | 10.56 | 6.06 | -5.42 | -12.23 | 0 | 0 (0) |
| 2029 | 0.05 | 0.46 | 0.8 | 0 | -0.24 | -0.04 | -0.02 | 10.83 | 4.59 | -3.26 | -13.07 | 0 | 0 (0) |
| 2030 | 0.06 | 0.49 | 0.84 | 0 | -0.22 | -0.02 | -0.04 | 10.94 | 4.62 | -3.18 | -13.37 | 0 | 0 (0) |
| 2031 | -0.19 | 0.47 | 0.82 | 0 | -0.22 | -0.02 | 0.02 | 10.97 | 5.05 | -3.23 | -14.05 | 0 | 0 (0) |
| 2032 | 0.27 | 0.48 | 0.82 | 0 | -0.23 | -0.03 | 0.02 | 9.08 | 6.23 | -2.92 | -13.18 | 0 | 0 (0) |
| 2033 | -0.27 | 0.42 | 0.77 | 0 | -0.24 | -0.04 | -0.01 | 10.9 | 6.44 | -3.89 | -14.62 | 0 | 0 (0) |
| 2034 | -0.09 | 0.41 | 0.76 | 0 | -0.26 | -0.03 | -0.02 | 11.62 | 5.56 | -3.34 | -14.79 | 0 | 0 (0) |
| 2035 | -0.14 | 0.42 | 0.77 | 0 | -0.24 | -0.03 | -0 | 12.37 | 5.68 | -3.37 | -15.74 | 0 | 0 (0) |
| 2036 | -0.19 | 0.44 | 0.8 | 0 | -0.25 | -0.03 | 0 | 10.94 | 6.46 | -3.51 | -15.04 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.5 |
| DL | 26.16 |
| Edge | 25.75 |
| FB | 25.44 |
| K | 26.84 |
| LB | 25.08 |
| LS | 27.74 |
| OL | 26.73 |
| P | 27.31 |
| QB | 28.8 |
| RB | 25.4 |
| S | 26.45 |
| ST | 27.26 |
| TE | 27.31 |
| WR | 26.52 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 13 | 2.33 | 1.57 |
| DL | 34 | 5.82 | 0.57 |
| Edge | 18 | 5.07 | 2.54 |
| FB | 5 | 0.58 | 0.56 |
| K | 4 | 1.09 | 1.1 |
| LB | 12 | 2.83 | 1.12 |
| LS | 2 | 0.53 | 0.53 |
| OL | 52 | 4.51 | 1.4 |
| P | 7 | 0.8 | 0.61 |
| QB | 15 | 5.88 | 2.67 |
| RB | 2 | 1.78 | 1.78 |
| S | 29 | 2.45 | 1.09 |
| TE | 13 | 2.59 | 1.06 |
| WR | 24 | 4.83 | 2.12 |
