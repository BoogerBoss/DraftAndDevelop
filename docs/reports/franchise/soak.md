# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.48 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.08 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.84 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.33 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.80 | 1-2.5 | **watch** |
| ages | Oldest active | 37.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.59 | 25-25.8 | ok |
| ages | LS mean age | 28.30 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 8.98 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.03 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=89) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=64) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=82) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=75) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=67) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=60) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=78) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 93.63 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.14 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 55.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 96.60 | 85-110 | ok |
| churn | Free-agent signings a year | 881.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 3.00 | 2-6 | ok |
| owner | GMs fired a year | 3.80 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.37 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.97 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.26 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.78 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.20 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.70 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.70 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.48 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.76 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.98 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.89 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.62 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 40.00 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.77 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.79 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.44 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.04 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.24 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.19 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.52 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.78 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.95 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.65 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.73 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.89 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.45 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.89 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.40 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.78 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 1.00 | 0-0 | **watch** |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.40 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 6.76 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.66 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 95.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 1.20 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 0.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 0.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.64 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 20.73 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 53.96 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.49 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 9.90 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 11.41 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.35 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 9.50 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 5.10 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 207.20 | 180-280 | ok |
| fog | Trades a season (about 90) | 102.50 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 51.80 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 4.08 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 10.28 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.64 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 80.30 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.20 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.60 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.55 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.35 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.45 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.10 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.90 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.25 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.82 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.40 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.32 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 71.20 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.38 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.80 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.30 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.79 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 0.97 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.84 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.71 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.66 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.18 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.04 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 298.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 52.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.89 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.14 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.78 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 6.00 | 3-6 | ok |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | 0.05 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.13 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.11 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.49 | 27.52 | 23.35 | 6.54 | 1 | 40 | 12.63 | 69.44 | 14 | 0 | 95.58 | 9.65 | 0 | 2 | 46 | 1 | 0 (0, 0) |
| 2028 | 25.98 | 26.89 | 17.33 | 4.25 | 0 | 37 | 8.78 | 69.55 | 17 | 0 | 96 | 10.6 | 0 | 783 | 95 | 4 | 381 (32, 10) |
| 2029 | 25.95 | 26.71 | 15.21 | 3.77 | 0 | 38 | 9.41 | 69.53 | 14 | 0 | 95.7 | 12.26 | 0 | 868 | 55 | 4 | 236 (28, 6) |
| 2030 | 25.96 | 26.78 | 13.5 | 3.07 | 0 | 37 | 9.19 | 69.56 | 14 | 0 | 94.3 | 10.78 | 0 | 826 | 61 | 3 | 264 (27, 5) |
| 2031 | 26.08 | 26.81 | 12.21 | 2.54 | 0 | 39 | 9.03 | 69.6 | 12 | 0 | 94.08 | 12.13 | 0 | 808 | 68 | 3 | 279 (27, 3) |
| 2032 | 26.33 | 26.95 | 11.56 | 2.59 | 0 | 37 | 7.38 | 69.76 | 10 | 0 | 93.76 | 12.45 | 0 | 820 | 61 | 1 | 320 (27, 3) |
| 2033 | 26.44 | 26.97 | 10.5 | 2.59 | 0 | 36 | 8.78 | 69.64 | 10 | 0 | 93.54 | 12.5 | 0 | 891 | 56 | 7 | 316 (27, 3) |
| 2034 | 26.6 | 27.05 | 12.68 | 2.18 | 0 | 37 | 9.31 | 69.82 | 11 | 0 | 94.47 | 10.45 | 0 | 892 | 66 | 3 | 308 (27, 3) |
| 2035 | 26.48 | 27.14 | 13.27 | 2.18 | 0 | 38 | 10.41 | 69.49 | 11 | 0 | 93.07 | 13.02 | 0 | 929 | 63 | 2 | 330 (28, 3) |
| 2036 | 26.56 | 27.27 | 16.21 | 2.12 | 0 | 37 | 9.03 | 69.31 | 8 | 0 | 93.31 | 12.26 | 0 | 877 | 57 | 2 | 353 (28, 4) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 10-12, aggressive >= 15. Over 10 seasons: 207.2 claims and 102.5 trades a season; 51.8 % of acquisitions worse than the read (mean read minus truth 0.18).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 101 | 5.08 | 2.62 | 778 | 46.4 | -0.49 |
| middle | 101 | 7.03 | 3.22 | 1035 | 54.11 | 0.32 |
| aggressive | 66 | 7.42 | 4.36 | 778 | 56.68 | 0.87 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 45 | 0 | 1 | 36 | 1 | 0 | 7 | 0 | 0, 0 |
| 2028 | 91 | 9 | 4 | 36 | 0 | 4 | 7 | 0 | 0, 0 |
| 2029 | 51 | 8 | 4 | 36 | 0 | 4 | 7 | 0 | 0, 0 |
| 2030 | 57 | 15 | 4 | 36 | 0 | 3 | 19 | 0 | 0, 0 |
| 2031 | 63 | 7 | 5 | 36 | 0 | 3 | 13 | 0 | 0, 0 |
| 2032 | 56 | 13 | 5 | 36 | 0 | 1 | 7 | 1 | 0, 0 |
| 2033 | 50 | 11 | 6 | 36 | 0 | 7 | 10 | 0 | 0, 0 |
| 2034 | 60 | 5 | 6 | 36 | 0 | 3 | 6 | 2 | 0, 0 |
| 2035 | 60 | 9 | 3 | 36 | 0 | 2 | 11 | 0 | 0, 0 |
| 2036 | 52 | 12 | 5 | 36 | 0 | 2 | 13 | 2 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 161 | 6.41 | 4.79 | 1.12 | 2.34 | 5.98 | 81.6 / 28.2 |
| DL | 228 | 9.72 | 8.61 | 1.44 | 4.24 | 8.21 | 85.4 / 29.8 |
| Edge | 103 | 9.59 | 7.66 | 1.71 | 4.51 | 8.05 | 81 / 29.6 |
| FB | 59 | 0.77 | 0.7 | 0.45 | 0.64 | 0.62 | 77.4 / 28.8 |
| K | 59 | 1.96 | 1.67 | 0.61 | 1.48 | 1.6 | 85.4 / 32.2 |
| LB | 124 | 3.65 | 2.95 | 0.52 | 1.76 | 3.61 | 80.8 / 30.2 |
| LS | 63 | 0.59 | 0.56 | 0.37 | 0.53 | 0.4 | 77 / 32.6 |
| OL | 261 | 7.83 | 6.8 | 1.28 | 2.89 | 7.83 | 88 / 32.4 |
| P | 97 | 1.06 | 0.99 | 0.59 | 0.82 | 0.97 | 84 / 34 |
| QB | 77 | 9.48 | 7.28 | 1.24 | 4.68 | 9.77 | 80.4 / 29.8 |
| RB | 50 | 4.13 | 2.93 | 0.61 | 1.79 | 4.12 | 81.8 / 26.4 |
| S | 141 | 4.95 | 4.16 | 0.88 | 2.37 | 4.6 | 82.2 / 28.6 |
| TE | 101 | 3.78 | 3.11 | 0.64 | 1.94 | 3.95 | 83.8 / 31.8 |
| WR | 177 | 8.39 | 7.01 | 1.41 | 3.5 | 7.57 | 82 / 29.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 10 | 15 |
| 2029 | 9 | 10 | 27 |
| 2030 | 10 | 8 | 10 |
| 2031 | 12 | 10 | 20 |
| 2032 | 11 | 12 | 9 |
| 2033 | 10 | 8 | 16 |
| 2034 | 7 | 5 | 17 |
| 2035 | 7 | 5 | 16 |
| 2036 | 6 | 5 | 23 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 223 | 9.81 | 64 | 151 | 0 | 0 | 0 | 0 | 8 |
| 2029 | 191 | 19.87 | 46 | 115 | 6 | 0 | 0 | 1 | 23 |
| 2030 | 161 | 4.63 | 46 | 97 | 2 | 0 | 0 | 1 | 15 |
| 2031 | 139 | 22.26 | 35 | 91 | 2 | 2 | 0 | 1 | 8 |
| 2032 | 130 | 5.31 | 30 | 89 | 2 | 1 | 0 | 2 | 6 |
| 2033 | 152 | 4.71 | 26 | 116 | 0 | 0 | 2 | 0 | 8 |
| 2034 | 140 | 2.31 | 19 | 107 | 2 | 1 | 1 | 2 | 8 |
| 2035 | 180 | 13.39 | 30 | 126 | 0 | 1 | 2 | 1 | 20 |
| 2036 | 189 | 6.2 | 58 | 100 | 2 | 1 | 1 | 2 | 25 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.11 | 0.42 | 0.73 | 0 | -0.31 | -0.06 | 0.29 | 10.27 | 5.75 | -4.89 | -12.09 | 0 | 0 (0) |
| 2029 | -0.01 | 0.46 | 0.8 | 0 | -0.24 | -0.03 | -0.03 | 10.86 | 4.56 | -3.25 | -13.13 | 0 | 0 (0) |
| 2030 | 0.03 | 0.49 | 0.85 | 0 | -0.24 | -0.03 | -0.07 | 10.69 | 4.85 | -3.47 | -13.03 | 0 | 0 (0) |
| 2031 | 0.04 | 0.45 | 0.82 | 0 | -0.24 | -0.03 | 0.03 | 10.44 | 5.19 | -3.49 | -13.13 | 0 | 0 (0) |
| 2032 | 0.16 | 0.47 | 0.81 | 0 | -0.24 | -0.03 | 0.02 | 8.49 | 6.64 | -3.59 | -12.41 | 0 | 0 (0) |
| 2033 | -0.12 | 0.42 | 0.77 | 0 | -0.25 | -0.03 | -0.05 | 10.19 | 5.9 | -3.8 | -13.26 | 0 | 0 (0) |
| 2034 | 0.19 | 0.4 | 0.73 | 0 | -0.29 | -0.04 | -0.05 | 10.9 | 5.97 | -3.27 | -14.18 | 0 | 0 (0) |
| 2035 | -0.34 | 0.4 | 0.74 | 0 | -0.27 | -0.03 | 0.01 | 12.09 | 5.99 | -3.57 | -15.7 | 0 | 0 (0) |
| 2036 | -0.18 | 0.42 | 0.78 | 0 | -0.29 | -0.04 | 0.01 | 10.31 | 6.65 | -3.97 | -14.07 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.6 |
| DL | 26.46 |
| Edge | 26.22 |
| FB | 25.44 |
| K | 26.41 |
| LB | 25.1 |
| LS | 26.9 |
| OL | 27.05 |
| P | 27.43 |
| QB | 28.99 |
| RB | 25.66 |
| S | 26.24 |
| ST | 26.97 |
| TE | 27.61 |
| WR | 26.75 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 34 | 2.77 | 1.17 |
| DL | 50 | 7.08 | 1.97 |
| Edge | 23 | 7.86 | 1.92 |
| FB | 9 | 0.64 | 0.51 |
| K | 15 | 1.21 | 0.57 |
| LB | 14 | 0.86 | 0.43 |
| LS | 4 | 0.5 | 0.5 |
| OL | 50 | 4.99 | 1.31 |
| P | 11 | 0.7 | 0.56 |
| QB | 18 | 8.53 | 2.85 |
| RB | 18 | 1.39 | 0.57 |
| S | 23 | 3.81 | 1.15 |
| TE | 20 | 2.57 | 1.07 |
| WR | 43 | 7.04 | 1.73 |
