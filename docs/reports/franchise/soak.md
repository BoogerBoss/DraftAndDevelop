# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.36 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.07 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.98 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.40 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.81 | 1-2.5 | **watch** |
| ages | Oldest active | 37.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.16 | 25-25.8 | ok |
| ages | LS mean age | 28.11 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.60 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.91 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=80) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=61) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=47) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=75) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=25) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=79) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=63) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=56) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=89) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.32 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 26.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.43 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 66.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.20 | 2-6 | ok |
| churn | All trades a year | 106.80 | 85-110 | ok |
| churn | Free-agent signings a year | 745.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 3.60 | 2-6 | ok |
| owner | GMs fired a year | 3.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.33 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 94.79 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.72 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.86 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.66 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.96 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.56 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.65 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.78 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.24 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.91 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.90 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.62 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 41.88 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.80 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.59 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.72 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.69 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.13 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.83 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.35 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.58 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.69 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.55 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.68 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.72 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.47 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.60 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.93 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.75 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 322.40 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 104.70 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 56.54 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 7.70 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 17.59 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.56 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 79.71 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.13 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.38 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.20 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.60 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.70 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.45 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.75 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.82 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.82 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.33 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.16 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.68 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.92 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.28 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.75 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 0.88 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.92 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.66 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.60 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.20 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.13 | 1.1-1.4 | ok |
| injuries | Players still owed injury points at week 1 | 299.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 53.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.95 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.97 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.89 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 2.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.34 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.09 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.39 | 27.61 | 22.64 | 6.37 | 1 | 40 | 12.72 | 69.32 | 14 | 0 | 94.97 | 9.08 | 0 | 0 | 34 | 1 | 0 (0, 0) |
| 2028 | 26 | 26.85 | 17.51 | 4.36 | 0 | 37 | 9 | 69.67 | 16 | 0 | 96.02 | 10.43 | 0 | 901 | 80 | 3 | 384 (32, 10) |
| 2029 | 25.91 | 26.77 | 14.98 | 3.71 | 0 | 38 | 9.47 | 69.57 | 17 | 0 | 94.36 | 11.61 | 0 | 798 | 63 | 3 | 260 (29, 7) |
| 2030 | 25.98 | 26.68 | 14.5 | 3.48 | 0 | 37 | 9.13 | 69.64 | 15 | 0 | 92.37 | 10.46 | 0 | 736 | 53 | 2 | 273 (26, 4) |
| 2031 | 26.1 | 26.85 | 12.26 | 3.13 | 0 | 37 | 9.19 | 69.62 | 13 | 0 | 93.22 | 13.01 | 0 | 791 | 71 | 4 | 278 (27, 4) |
| 2032 | 26.19 | 26.87 | 10.38 | 3.07 | 0 | 37 | 9.03 | 69.46 | 11 | 0 | 90.58 | 13.24 | 0 | 728 | 85 | 3 | 323 (27, 3) |
| 2033 | 26.41 | 27.06 | 10.08 | 2.89 | 0 | 38 | 8.84 | 69.59 | 7 | 0 | 94.52 | 12.25 | 0 | 782 | 63 | 6 | 346 (27, 3) |
| 2034 | 26.43 | 27.04 | 11.38 | 2.3 | 0 | 37 | 10.06 | 69.46 | 11 | 0 | 93.3 | 11.91 | 0 | 747 | 73 | 4 | 296 (27, 3) |
| 2035 | 26.34 | 27.16 | 12.74 | 1.83 | 0 | 37 | 10.63 | 69.23 | 11 | 0 | 92.03 | 13.66 | 0 | 741 | 78 | 2 | 321 (28, 3) |
| 2036 | 26.42 | 27.21 | 15.33 | 1.89 | 0 | 37 | 9.44 | 69.17 | 11 | 0 | 91.19 | 11.08 | 0 | 731 | 55 | 3 | 355 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 11-13, aggressive >= 17. Over 10 seasons: 322.4 claims and 104.7 trades a season; 56.54 % of acquisitions worse than the read (mean read minus truth 0.66).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 84 | 7.86 | 2.58 | 877 | 48.12 | -0.16 |
| middle | 81 | 9.86 | 3.14 | 1053 | 53.56 | 0.33 |
| aggressive | 73 | 13.07 | 5.07 | 1324 | 65.71 | 1.59 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 33 | 0 | 1 | 36 | 0 | 1 | 7 | 0 | 0, 0 |
| 2028 | 77 | 4 | 3 | 36 | 1 | 2 | 11 | 0 | 0, 0 |
| 2029 | 59 | 3 | 4 | 36 | 0 | 3 | 5 | 1 | 0, 0 |
| 2030 | 51 | 1 | 2 | 36 | 0 | 2 | 22 | 8 | 0, 0 |
| 2031 | 66 | 4 | 5 | 36 | 1 | 3 | 18 | 5 | 0, 0 |
| 2032 | 79 | 2 | 6 | 36 | 0 | 3 | 7 | 3 | 0, 0 |
| 2033 | 60 | 6 | 3 | 36 | 0 | 6 | 12 | 11 | 0, 0 |
| 2034 | 67 | 4 | 6 | 36 | 0 | 4 | 5 | 1 | 0, 0 |
| 2035 | 75 | 2 | 3 | 36 | 0 | 2 | 9 | 6 | 1, 0 |
| 2036 | 52 | 5 | 3 | 36 | 0 | 3 | 12 | 4 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 199 | 6.14 | 5.35 | 1.54 | 3.04 | 7.28 | 86 / 27.8 |
| DL | 285 | 8.45 | 7.4 | 1.01 | 3.83 | 8.74 | 87 / 29.4 |
| Edge | 129 | 11.11 | 9.5 | 2.38 | 5.75 | 10.54 | 86 / 29.2 |
| FB | 91 | 0.59 | 0.57 | 0.37 | 0.55 | 0.52 | 74.4 / 28.8 |
| K | 101 | 1.38 | 1.31 | 0.51 | 1.2 | 1.52 | 84.6 / 32.6 |
| LB | 249 | 3.49 | 2.75 | 0.34 | 1.2 | 3.9 | 83.2 / 29 |
| LS | 65 | 0.49 | 0.47 | 0.37 | 0.44 | 0.38 | 76.2 / 31.6 |
| OL | 319 | 5.91 | 5.16 | 1.04 | 2.87 | 6.62 | 86 / 32 |
| P | 103 | 0.85 | 0.8 | 0.47 | 0.69 | 0.93 | 84 / 33.8 |
| QB | 105 | 15.07 | 11.76 | 3 | 7.55 | 16.35 | 88.6 / 32.6 |
| RB | 132 | 3.76 | 2.73 | 0.57 | 1.46 | 3.65 | 80.8 / 27 |
| S | 181 | 5.38 | 4.17 | 1.03 | 2.01 | 4.95 | 84.4 / 29.4 |
| TE | 90 | 3.14 | 2.64 | 0.87 | 2.06 | 3.3 | 82.4 / 30.8 |
| WR | 170 | 9.28 | 7.41 | 1.98 | 4.06 | 9.78 | 87.4 / 28.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 15 | 13 | 12 |
| 2029 | 14 | 12 | 24 |
| 2030 | 13 | 5 | 9 |
| 2031 | 15 | 8 | 22 |
| 2032 | 13 | 10 | 19 |
| 2033 | 15 | 4 | 16 |
| 2034 | 9 | 6 | 8 |
| 2035 | 9 | 7 | 19 |
| 2036 | 8 | 3 | 21 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 239 | 19.71 | 72 | 105 | 46 | 0 | 1 | 0 | 15 |
| 2029 | 180 | 7.33 | 38 | 83 | 21 | 1 | 0 | 3 | 34 |
| 2030 | 170 | 16.99 | 39 | 73 | 11 | 9 | 2 | 0 | 36 |
| 2031 | 140 | 3.4 | 35 | 65 | 9 | 1 | 0 | 1 | 29 |
| 2032 | 127 | 34.5 | 22 | 59 | 6 | 6 | 1 | 2 | 31 |
| 2033 | 119 | 7.3 | 24 | 72 | 5 | 3 | 1 | 0 | 14 |
| 2034 | 117 | 0 | 16 | 55 | 14 | 3 | 0 | 2 | 27 |
| 2035 | 136 | 0 | 32 | 64 | 5 | 1 | 0 | 2 | 32 |
| 2036 | 155 | 1.5 | 56 | 64 | 9 | 0 | 0 | 2 | 24 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.35 | 0.42 | 0.74 | 0 | -0.29 | -0.05 | 0.3 | 10.53 | 5.81 | -4.84 | -12.28 | 0 | 0 (0) |
| 2029 | -0.09 | 0.48 | 0.82 | 0 | -0.24 | -0.03 | -0.04 | 10.93 | 4.15 | -3.77 | -12.39 | 0 | 0 (0) |
| 2030 | 0.07 | 0.5 | 0.85 | 0 | -0.24 | -0.03 | -0.06 | 10.65 | 4.93 | -2.94 | -13.58 | 0 | 0 (0) |
| 2031 | -0.02 | 0.47 | 0.83 | 0 | -0.23 | -0.03 | 0.04 | 10.56 | 5.37 | -3.1 | -13.93 | 0 | 0 (0) |
| 2032 | -0.16 | 0.49 | 0.81 | 0 | -0.23 | -0.03 | 0.01 | 10.26 | 6.31 | -3.2 | -14.56 | 0 | 0 (0) |
| 2033 | 0.13 | 0.44 | 0.77 | 0 | -0.24 | -0.03 | 0.02 | 10.22 | 5.86 | -3.56 | -13.35 | 0 | 0 (0) |
| 2034 | -0.13 | 0.41 | 0.75 | 0 | -0.25 | -0.03 | -0.04 | 11.73 | 5.63 | -3.84 | -14.49 | 0 | 0 (0) |
| 2035 | -0.22 | 0.43 | 0.77 | 0 | -0.25 | -0.02 | 0.02 | 12.28 | 5.56 | -3.96 | -15.07 | 0 | 0 (0) |
| 2036 | -0.06 | 0.45 | 0.83 | 0 | -0.27 | -0.03 | 0.05 | 10.74 | 5.45 | -3.25 | -14.02 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.43 |
| DL | 26.52 |
| Edge | 26.06 |
| FB | 26.41 |
| K | 26.82 |
| LB | 25.14 |
| LS | 27.05 |
| OL | 26.89 |
| P | 26.59 |
| QB | 28.66 |
| RB | 25.09 |
| S | 26.3 |
| ST | 26.77 |
| TE | 27.33 |
| WR | 26.46 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 65 | 4.35 | 1.74 |
| DL | 67 | 7.54 | 0.59 |
| Edge | 26 | 6.46 | 1.8 |
| FB | 16 | 0.57 | 0.42 |
| K | 23 | 1.01 | 0.51 |
| LB | 51 | 1.66 | 0.31 |
| LS | 11 | 0.46 | 0.42 |
| OL | 59 | 4.43 | 0.92 |
| P | 12 | 0.59 | 0.4 |
| QB | 27 | 11.04 | 0.88 |
| RB | 25 | 3.47 | 0.86 |
| S | 53 | 4.42 | 1.3 |
| TE | 18 | 1.99 | 0.96 |
| WR | 39 | 5.48 | 2.35 |
