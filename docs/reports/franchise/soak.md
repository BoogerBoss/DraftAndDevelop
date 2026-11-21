# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.39 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.10 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.63 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.17 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.63 | 1-2.5 | **watch** |
| ages | Oldest active | 36.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.51 | 25-25.8 | ok |
| ages | LS mean age | 27.83 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.34 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.86 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=92) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=50) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=43) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=57) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=76) | 27.50 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=32) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=79) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=51) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=89) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.33 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.46 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 48.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.20 | 2-6 | ok |
| churn | All trades a year | 87.60 | 85-110 | ok |
| churn | Free-agent signings a year | 852.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.40 | 2-6 | ok |
| owner | GMs fired a year | 3.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.25 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 95.27 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.34 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.94 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.54 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 79.04 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.68 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.44 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.52 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.81 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.83 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.02 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 41.86 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.75 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.76 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.12 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.82 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.68 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.72 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.79 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.67 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.82 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.62 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.73 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.07 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.42 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 87.29 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.37 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.74 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 295.70 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 91.50 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 54.96 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.39 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 18.80 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.29 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 79.34 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.14 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.32 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.60 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.50 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.80 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.10 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 1.31 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.82 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.50 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.06 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 71.60 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.59 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.86 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.24 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.85 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.06 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.89 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.65 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.65 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.25 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.93 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 295.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.98 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.84 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.77 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 3.00 | 3-5 | ok |
| trend | Mean age change a season | 0.07 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.10 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.13 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.44 | 27.54 | 22.82 | 6.31 | 1 | 40 | 12.56 | 69.4 | 13 | 0 | 95.4 | 9.84 | 0 | 1 | 43 | 1 | 0 (0, 0) |
| 2028 | 25.98 | 26.94 | 17.28 | 3.95 | 0 | 37 | 8.94 | 69.5 | 18 | 0 | 95.57 | 11.44 | 0 | 790 | 89 | 3 | 383 (32, 10) |
| 2029 | 25.8 | 26.62 | 13.8 | 3.24 | 0 | 38 | 10.16 | 69.13 | 14 | 0 | 93.95 | 13.26 | 0 | 901 | 54 | 3 | 243 (28, 6) |
| 2030 | 25.84 | 26.69 | 12.74 | 2.65 | 0 | 36 | 9.63 | 69.2 | 13 | 0 | 93.52 | 11.26 | 0 | 751 | 41 | 3 | 275 (27, 4) |
| 2031 | 26.01 | 26.77 | 11.67 | 2.42 | 0 | 37 | 9.03 | 69.42 | 12 | 0 | 94.11 | 10.91 | 0 | 778 | 36 | 4 | 307 (27, 4) |
| 2032 | 26.21 | 26.88 | 10.97 | 2.59 | 0 | 36 | 8.47 | 69.47 | 10 | 0 | 92.27 | 13.76 | 0 | 807 | 55 | 3 | 291 (27, 3) |
| 2033 | 26.39 | 27 | 10.26 | 2.24 | 0 | 37 | 8.75 | 69.58 | 8 | 0 | 92.94 | 12.81 | 0 | 843 | 51 | 7 | 315 (27, 3) |
| 2034 | 26.4 | 27.07 | 11.62 | 1.95 | 0 | 37 | 10.28 | 69.25 | 9 | 0 | 92.7 | 10.67 | 0 | 846 | 43 | 6 | 311 (27, 3) |
| 2035 | 26.45 | 27.26 | 13.5 | 1.71 | 0 | 36 | 9.91 | 69.35 | 11 | 0 | 92.34 | 12.74 | 0 | 860 | 55 | 2 | 361 (28, 3) |
| 2036 | 26.51 | 27.31 | 16.8 | 2.36 | 0 | 37 | 9.28 | 68.94 | 10 | 0 | 91.41 | 12.3 | 0 | 906 | 54 | 4 | 356 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 15. Over 10 seasons: 295.7 claims and 91.5 trades a season; 54.96 % of acquisitions worse than the read (mean read minus truth 0.47).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 97 | 7.34 | 1.71 | 878 | 46.36 | -0.39 |
| middle | 116 | 9.33 | 2.81 | 1408 | 50.71 | 0.04 |
| aggressive | 69 | 11.57 | 3.87 | 1065 | 65.16 | 1.56 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 1 | 36 | 1 | 0 | 7 | 0 | 0, 0 |
| 2028 | 85 | 4 | 4 | 36 | 1 | 2 | 10 | 0 | 0, 0 |
| 2029 | 52 | 2 | 2 | 36 | 0 | 3 | 6 | 0 | 0, 0 |
| 2030 | 41 | 3 | 0 | 36 | 0 | 3 | 27 | 8 | 0, 0 |
| 2031 | 32 | 3 | 4 | 36 | 0 | 4 | 14 | 0 | 1, 0 |
| 2032 | 51 | 1 | 4 | 36 | 1 | 2 | 7 | 0 | 0, 0 |
| 2033 | 50 | 7 | 1 | 36 | 0 | 7 | 11 | 0 | 0, 0 |
| 2034 | 41 | 0 | 2 | 36 | 0 | 6 | 7 | 4 | 0, 0 |
| 2035 | 50 | 1 | 5 | 36 | 0 | 2 | 3 | 3 | 1, 0 |
| 2036 | 50 | 4 | 4 | 36 | 0 | 4 | 11 | 9 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 198 | 8 | 7.19 | 1.26 | 2.88 | 7.28 | 85.4 / 28.8 |
| DL | 223 | 8.97 | 7.74 | 1.23 | 4.02 | 7.77 | 84 / 29.8 |
| Edge | 112 | 13.93 | 12.65 | 1.91 | 8.25 | 11.2 | 86.2 / 28.8 |
| FB | 67 | 0.71 | 0.67 | 0.43 | 0.65 | 0.59 | 76.2 / 29.2 |
| K | 73 | 1.6 | 1.43 | 0.58 | 1.16 | 1.29 | 81.2 / 32.2 |
| LB | 145 | 4.29 | 3.39 | 0.51 | 1.5 | 3.88 | 82 / 29.2 |
| LS | 59 | 0.6 | 0.58 | 0.41 | 0.57 | 0.39 | 76.4 / 31.6 |
| OL | 267 | 9.46 | 8.18 | 1.26 | 3.9 | 8.31 | 89 / 31.4 |
| P | 92 | 1.16 | 1.05 | 0.54 | 0.85 | 1.02 | 84.8 / 33.8 |
| QB | 90 | 12.12 | 8.47 | 1.57 | 4.58 | 10.58 | 80.6 / 31.4 |
| RB | 84 | 3.8 | 2.93 | 0.47 | 1.94 | 3.88 | 81.4 / 27 |
| S | 153 | 6.4 | 4.87 | 0.71 | 2.27 | 5.26 | 84.4 / 28.8 |
| TE | 111 | 4.52 | 3.39 | 0.62 | 1.82 | 3.97 | 84.2 / 31 |
| WR | 178 | 9.96 | 7.43 | 1.35 | 3.64 | 9.24 | 85.2 / 29 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 12 | 14 |
| 2029 | 17 | 10 | 21 |
| 2030 | 11 | 7 | 6 |
| 2031 | 15 | 10 | 24 |
| 2032 | 15 | 9 | 9 |
| 2033 | 13 | 8 | 13 |
| 2034 | 12 | 7 | 17 |
| 2035 | 8 | 5 | 13 |
| 2036 | 10 | 4 | 25 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 229 | 8.46 | 70 | 151 | 0 | 0 | 1 | 2 | 5 |
| 2029 | 199 | 24.58 | 42 | 123 | 2 | 0 | 0 | 1 | 31 |
| 2030 | 151 | 7.16 | 48 | 94 | 0 | 0 | 0 | 0 | 9 |
| 2031 | 122 | 12.14 | 36 | 81 | 1 | 0 | 0 | 1 | 3 |
| 2032 | 141 | 2.63 | 32 | 98 | 0 | 1 | 1 | 0 | 9 |
| 2033 | 130 | 0 | 25 | 95 | 1 | 1 | 0 | 1 | 7 |
| 2034 | 118 | 3.84 | 15 | 97 | 0 | 1 | 1 | 3 | 1 |
| 2035 | 144 | 8.26 | 33 | 103 | 0 | 0 | 0 | 0 | 8 |
| 2036 | 174 | 2.59 | 53 | 116 | 2 | 0 | 1 | 2 | 0 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.1 | 0.42 | 0.72 | 0 | -0.32 | -0.06 | 0.29 | 10.43 | 5.97 | -4.77 | -12.59 | 0 | 0 (0) |
| 2029 | -0.36 | 0.47 | 0.8 | 0 | -0.23 | -0.03 | -0.02 | 11.64 | 4.67 | -3.25 | -14.43 | 0 | 0 (0) |
| 2030 | 0.07 | 0.51 | 0.86 | 0 | -0.22 | -0.02 | -0.04 | 11.13 | 4.63 | -3.06 | -13.71 | 0 | 0 (0) |
| 2031 | 0.21 | 0.47 | 0.85 | 0 | -0.21 | -0.02 | 0.02 | 10.41 | 5.25 | -2.79 | -13.76 | 0 | 0 (0) |
| 2032 | 0.05 | 0.47 | 0.81 | 0 | -0.21 | -0.03 | 0.01 | 9.71 | 6.48 | -2.98 | -14.23 | 0 | 0 (0) |
| 2033 | 0.11 | 0.44 | 0.77 | 0 | -0.24 | -0.04 | -0.01 | 10.06 | 6.31 | -3.69 | -13.5 | 0 | 0 (0) |
| 2034 | -0.33 | 0.4 | 0.74 | 0 | -0.26 | -0.04 | -0.02 | 11.92 | 5.96 | -3.29 | -15.75 | 0 | 0 (0) |
| 2035 | 0.1 | 0.44 | 0.77 | 0 | -0.25 | -0.03 | -0.01 | 11.52 | 6.66 | -3.51 | -15.49 | 0 | 0 (0) |
| 2036 | -0.41 | 0.43 | 0.78 | 0 | -0.28 | -0.03 | -0.02 | 10.55 | 6.33 | -3.78 | -14.39 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.35 |
| DL | 26.39 |
| Edge | 25.9 |
| FB | 25.81 |
| K | 26.7 |
| LB | 25.3 |
| LS | 27.22 |
| OL | 27.02 |
| P | 26.88 |
| QB | 29.03 |
| RB | 25.47 |
| S | 26.23 |
| ST | 26.9 |
| TE | 27.74 |
| WR | 26.54 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 41 | 4.89 | 1.54 |
| DL | 54 | 5.63 | 0.76 |
| Edge | 23 | 7.39 | 1.65 |
| FB | 10 | 0.54 | 0.39 |
| K | 17 | 1.31 | 0.64 |
| LB | 28 | 1.65 | 0.49 |
| LS | 13 | 0.56 | 0.45 |
| OL | 64 | 8.69 | 1.48 |
| P | 15 | 0.7 | 0.51 |
| QB | 22 | 4.69 | 1.13 |
| RB | 37 | 2.52 | 0.41 |
| S | 35 | 4.86 | 0.8 |
| TE | 29 | 2.63 | 0.75 |
| WR | 51 | 6.51 | 1.4 |
