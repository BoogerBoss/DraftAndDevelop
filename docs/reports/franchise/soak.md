# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.49 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.26 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.15 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.57 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.84 | 1-2.5 | ok |
| ages | Oldest active | 40.40 | 40-43 | ok |
| ages | Players aged 40+ | 1.00 | 1-4 | ok |
| ages | RB mean age | 25.45 | 25-25.8 | ok |
| ages | LS mean age | 30.24 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.77 | 7-11 | ok |
| careers | Median retirement age | 29.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.15 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=78) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=60) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=45) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=77) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=65) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=56) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=77) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 94.27 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 33.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.13 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 32.00 | 40-70 | **watch** |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.40 | 2-6 | ok |
| churn | All trades a year | 71.40 | 85-110 | **watch** |
| churn | Free-agent signings a year | 686.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.40 | 2-6 | **watch** |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.89 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.97 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.40 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.95 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.96 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.76 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.68 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.40 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.78 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.83 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.87 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.22 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 38.16 | 40-60 | **watch** |
| joint | Joint-practice scuffles a camp, league-wide | 1.80 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.71 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.77 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.88 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.08 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.31 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.76 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 91.85 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.80 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.98 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.67 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.78 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.03 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.46 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 87.00 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.14 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.76 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 242.70 | 180-280 | ok |
| fog | Trades a season (about 90) | 80.30 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 51.13 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.88 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 14.13 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.12 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 80.81 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.07 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.79 | 60-72 | ok |
| health | Rostered players rated 90+ | 11.80 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.60 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 83.15 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.20 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.70 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 0.37 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -0.06 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 1.23 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.58 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 70.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.28 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.11 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.83 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.06 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.09 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.65 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.64 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.25 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.01 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 297.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 52.00 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.87 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.22 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.30 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 8.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 3.00 | 3-5 | ok |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.59 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.16 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.95 | 27.27 | 18.69 | 4.19 | 1 | 40 | 15.13 | 69.04 | 15 | 0 | 94.98 | 7.8 | 0 | 5 | 34 | 1 | 0 (0, 0) |
| 2028 | 25.82 | 26.87 | 16.51 | 4.42 | 0 | 39 | 10.38 | 69.24 | 17 | 0 | 95.28 | 9.15 | 0 | 720 | 82 | 1 | 414 (32, 10) |
| 2029 | 25.83 | 26.83 | 15.45 | 4.13 | 0 | 38 | 10.47 | 69.36 | 16 | 0 | 94.14 | 7.46 | 0 | 756 | 32 | 1 | 236 (28, 6) |
| 2030 | 26.03 | 26.82 | 15.04 | 4.95 | 0 | 38 | 10.31 | 69.72 | 15 | 0 | 93.33 | 8.65 | 0 | 643 | 48 | 3 | 281 (26, 3) |
| 2031 | 26.16 | 26.99 | 13.97 | 4.6 | 0 | 39 | 9.63 | 69.94 | 13 | 0 | 93.9 | 9.03 | 0 | 686 | 48 | 4 | 305 (26, 3) |
| 2032 | 26.4 | 27.13 | 12.91 | 4.89 | 1 | 40 | 8.63 | 70.05 | 12 | 0 | 95.44 | 10.25 | 0 | 695 | 48 | 5 | 298 (27, 3) |
| 2033 | 26.48 | 27.17 | 10.91 | 3.95 | 1 | 41 | 9.63 | 69.93 | 8 | 0 | 95.17 | 9.82 | 0 | 696 | 33 | 9 | 319 (27, 3) |
| 2034 | 26.56 | 27.22 | 12.44 | 3.66 | 2 | 42 | 10.16 | 69.92 | 12 | 0 | 95.31 | 7.87 | 0 | 676 | 35 | 9 | 320 (28, 3) |
| 2035 | 26.49 | 27.38 | 13.5 | 2.95 | 0 | 39 | 10.66 | 69.67 | 15 | 0 | 93.28 | 9.22 | 0 | 689 | 33 | 5 | 334 (28, 3) |
| 2036 | 26.51 | 27.38 | 15.98 | 2.42 | 1 | 40 | 9.75 | 69.36 | 12 | 0 | 92.17 | 8.48 | 0 | 678 | 28 | 4 | 337 (28, 4) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 9-11, aggressive >= 15. Over 10 seasons: 242.7 claims and 80.3 trades a season; 51.13 % of acquisitions worse than the read (mean read minus truth 0.15).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 67 | 5.09 | 1.48 | 440 | 42.73 | -0.9 |
| middle | 75 | 7.28 | 1.88 | 687 | 52.55 | 0.18 |
| aggressive | 65 | 10.11 | 3.34 | 874 | 56.86 | 0.8 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 33 | 0 | 1 | 36 | 0 | 1 | 9 | 0 | 0, 0 |
| 2028 | 78 | 15 | 4 | 36 | 0 | 1 | 6 | 3 | 0, 0 |
| 2029 | 30 | 2 | 2 | 36 | 0 | 1 | 7 | 0 | 0, 0 |
| 2030 | 44 | 4 | 4 | 36 | 0 | 3 | 18 | 5 | 0, 0 |
| 2031 | 46 | 4 | 2 | 36 | 0 | 4 | 16 | 2 | 3, 0 |
| 2032 | 44 | 5 | 4 | 36 | 0 | 5 | 7 | 4 | 0, 0 |
| 2033 | 27 | 8 | 6 | 36 | 1 | 8 | 12 | 0 | 0, 0 |
| 2034 | 33 | 7 | 2 | 36 | 1 | 8 | 7 | 0 | 0, 0 |
| 2035 | 30 | 7 | 3 | 36 | 0 | 5 | 5 | 0 | 1, 0 |
| 2036 | 26 | 1 | 2 | 36 | 0 | 4 | 8 | 2 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 122 | 5.74 | 5.06 | 1.39 | 3.56 | 6.05 | 83 / 29 |
| DL | 245 | 7.2 | 6.4 | 1.55 | 3.75 | 7.31 | 83.6 / 29.6 |
| Edge | 84 | 11.18 | 9.83 | 2.6 | 7.93 | 11.81 | 87.8 / 28.6 |
| FB | 72 | 0.62 | 0.57 | 0.39 | 0.51 | 0.54 | 75.2 / 29.4 |
| K | 72 | 1.33 | 1.2 | 0.37 | 1 | 1.44 | 83.8 / 33.4 |
| LB | 217 | 2.16 | 1.87 | 0.44 | 1.07 | 1.98 | 74.2 / 28 |
| LS | 31 | 0.48 | 0.46 | 0.37 | 0.46 | 0.32 | 68.4 / 30.6 |
| OL | 249 | 6.46 | 6.07 | 1.18 | 3.56 | 7.82 | 89.4 / 31.2 |
| P | 111 | 0.88 | 0.82 | 0.34 | 0.7 | 0.93 | 84.2 / 33.4 |
| QB | 137 | 11.56 | 9.52 | 0.57 | 5.65 | 11.43 | 83 / 30.8 |
| RB | 59 | 3.09 | 2.57 | 0.83 | 2.33 | 3.41 | 79.6 / 26.6 |
| S | 112 | 4.43 | 3.42 | 0.95 | 2.16 | 4.36 | 82.2 / 28.2 |
| TE | 108 | 2.47 | 2.29 | 0.75 | 1.76 | 2.69 | 79.2 / 31.8 |
| WR | 140 | 10.22 | 8.36 | 1.87 | 5.12 | 10.34 | 88 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 15 | 16 |
| 2029 | 16 | 12 | 23 |
| 2030 | 14 | 4 | 14 |
| 2031 | 15 | 7 | 23 |
| 2032 | 16 | 8 | 17 |
| 2033 | 10 | 5 | 14 |
| 2034 | 12 | 3 | 21 |
| 2035 | 6 | 1 | 18 |
| 2036 | 6 | 4 | 17 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 196 | 5.79 | 67 | 105 | 20 | 1 | 0 | 0 | 3 |
| 2029 | 194 | 9.77 | 51 | 90 | 13 | 4 | 0 | 0 | 36 |
| 2030 | 189 | 4.22 | 37 | 110 | 4 | 0 | 2 | 1 | 35 |
| 2031 | 164 | 0 | 44 | 79 | 6 | 3 | 1 | 4 | 27 |
| 2032 | 151 | 0.51 | 28 | 79 | 4 | 5 | 1 | 5 | 29 |
| 2033 | 138 | 9 | 23 | 79 | 2 | 4 | 2 | 0 | 28 |
| 2034 | 139 | 0.31 | 18 | 78 | 13 | 0 | 1 | 1 | 28 |
| 2035 | 168 | 18.59 | 38 | 76 | 5 | 2 | 0 | 0 | 47 |
| 2036 | 166 | 6.47 | 60 | 76 | 5 | 0 | 2 | 2 | 21 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.2 | 0.44 | 0.77 | 0 | -0.27 | -0.05 | 0.34 | 11.76 | 3.51 | -4.27 | -12.03 | 0 | 0 (0) |
| 2029 | 0.12 | 0.48 | 0.83 | 0 | -0.24 | -0.04 | -0 | 11.81 | 3.13 | -2.75 | -13.11 | 0 | 0 (0) |
| 2030 | 0.36 | 0.49 | 0.83 | 0 | -0.26 | -0.05 | -0.04 | 11.8 | 3.96 | -3.04 | -13.33 | 0 | 0 (0) |
| 2031 | 0.22 | 0.48 | 0.84 | 0 | -0.24 | -0.03 | 0.06 | 10.92 | 4.42 | -3.21 | -13.02 | 0 | 0 (0) |
| 2032 | 0.11 | 0.49 | 0.81 | 0 | -0.28 | -0.04 | 0.02 | 9.72 | 4.76 | -2.59 | -12.77 | 0 | 0 (0) |
| 2033 | -0.12 | 0.45 | 0.77 | 0 | -0.27 | -0.04 | -0 | 10.94 | 4.58 | -3.44 | -13.12 | 0 | 0 (0) |
| 2034 | -0 | 0.41 | 0.74 | 0 | -0.29 | -0.03 | -0 | 11.69 | 5 | -3.33 | -14.19 | 0 | 0 (0) |
| 2035 | -0.25 | 0.42 | 0.76 | 0 | -0.29 | -0.03 | 0.02 | 12.21 | 5.12 | -3.96 | -14.5 | 0 | 0 (0) |
| 2036 | -0.32 | 0.44 | 0.79 | 0 | -0.3 | -0.04 | 0.01 | 10.97 | 5.49 | -4.35 | -13.33 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.68 |
| DL | 26.77 |
| Edge | 26.04 |
| FB | 26.37 |
| K | 26.92 |
| LB | 25.9 |
| LS | 28.19 |
| OL | 26.58 |
| P | 29.09 |
| QB | 28.54 |
| RB | 25.44 |
| S | 26.13 |
| ST | 28.14 |
| TE | 26.77 |
| WR | 26.7 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 33 | 3.93 | 1.34 |
| DL | 52 | 6.81 | 1.56 |
| Edge | 19 | 7.82 | 2.41 |
| FB | 13 | 0.56 | 0.48 |
| K | 17 | 0.92 | 0.42 |
| LB | 40 | 1.91 | 0.58 |
| LS | 4 | 0.42 | 0.44 |
| OL | 39 | 5.03 | 1.71 |
| P | 18 | 0.6 | 0.37 |
| QB | 25 | 7.04 | 1.57 |
| RB | 16 | 1.42 | 0.45 |
| S | 20 | 2.99 | 1.13 |
| TE | 26 | 2.18 | 0.72 |
| WR | 24 | 6.19 | 2.08 |
