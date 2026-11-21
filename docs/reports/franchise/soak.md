# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.40 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.03 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.04 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.48 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.80 | 1-2.5 | **watch** |
| ages | Oldest active | 37.40 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.61 | 25-25.8 | ok |
| ages | LS mean age | 27.89 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.60 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.95 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=92) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=69) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=49) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=80) | 27.50 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=27) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=71) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=66) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=54) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=89) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.44 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 13.03 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 54.40 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 1.40 | 2-6 | **watch** |
| churn | All trades a year | 91.80 | 85-110 | ok |
| churn | Free-agent signings a year | 860.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.00 | 2-6 | ok |
| owner | GMs fired a year | 5.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.25 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.35 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.18 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.99 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.86 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.90 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.56 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.72 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.50 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.92 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.82 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.84 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 42.52 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.80 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.60 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.79 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.65 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.08 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.72 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.12 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.86 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.29 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.63 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.73 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.58 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.70 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.07 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.52 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.52 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.98 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.77 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 323.20 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 98.60 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 57.22 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.46 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 11.71 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.55 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 78.44 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.20 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.28 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.80 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.55 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.50 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.15 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.19 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.57 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.63 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.58 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 69.60 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.38 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.64 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.29 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.08 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.86 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.78 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.62 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.41 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.06 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 290.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 56.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.81 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.86 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.72 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 6.00 | 3-6 | ok |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.18 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.15 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.39 | 27.61 | 22.64 | 6.37 | 1 | 40 | 12.72 | 69.32 | 14 | 0 | 94.97 | 9.08 | 0 | 0 | 34 | 1 | 0 (0, 0) |
| 2028 | 25.93 | 26.86 | 16.16 | 4.01 | 0 | 37 | 8.88 | 69.5 | 16 | 0 | 95.73 | 11.65 | 0 | 789 | 97 | 4 | 394 (32, 10) |
| 2029 | 25.92 | 26.68 | 15.04 | 3.77 | 0 | 38 | 9.28 | 69.48 | 16 | 0 | 94.72 | 12.22 | 0 | 898 | 64 | 5 | 239 (29, 7) |
| 2030 | 25.94 | 26.69 | 13.68 | 3.54 | 0 | 36 | 9.41 | 69.48 | 16 | 0 | 92.82 | 11.25 | 0 | 848 | 64 | 4 | 263 (26, 4) |
| 2031 | 26.06 | 26.75 | 11.91 | 2.95 | 0 | 39 | 8.91 | 69.6 | 12 | 0 | 93.02 | 13.04 | 0 | 790 | 66 | 3 | 286 (27, 3.5) |
| 2032 | 26.22 | 26.8 | 10.73 | 3.24 | 0 | 38 | 8.59 | 69.49 | 10 | 0 | 92.04 | 13.48 | 0 | 761 | 58 | 4 | 326 (27, 3) |
| 2033 | 26.44 | 26.97 | 10.26 | 2.48 | 0 | 37 | 8.69 | 69.52 | 9 | 0 | 93.37 | 14.9 | 0 | 847 | 53 | 5 | 310 (27, 3) |
| 2034 | 26.46 | 27.14 | 11.5 | 2 | 0 | 38 | 10.13 | 69.27 | 9 | 0 | 91.27 | 12.55 | 0 | 892 | 57 | 5 | 321 (27, 3) |
| 2035 | 26.41 | 27.05 | 12.44 | 2.18 | 0 | 37 | 10.56 | 69.19 | 10 | 0 | 89.87 | 11.5 | 0 | 928 | 49 | 3 | 338 (28, 4) |
| 2036 | 26.45 | 27.18 | 15.27 | 2.48 | 0 | 37 | 10.03 | 68.91 | 11 | 0 | 90.63 | 12.74 | 0 | 872 | 62 | 3 | 334 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 15. Over 10 seasons: 323.2 claims and 98.6 trades a season; 57.22 % of acquisitions worse than the read (mean read minus truth 0.68).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 114 | 7.99 | 2.28 | 1171 | 51.32 | -0.01 |
| middle | 112 | 10.41 | 2.7 | 1468 | 57.15 | 0.69 |
| aggressive | 69 | 12.14 | 4.59 | 1155 | 63.03 | 1.4 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 33 | 0 | 1 | 36 | 0 | 1 | 7 | 0 | 0, 0 |
| 2028 | 95 | 8 | 2 | 36 | 1 | 3 | 12 | 0 | 0, 0 |
| 2029 | 61 | 4 | 3 | 36 | 0 | 5 | 6 | 0 | 0, 0 |
| 2030 | 64 | 1 | 0 | 36 | 0 | 4 | 20 | 5 | 0, 0 |
| 2031 | 62 | 6 | 4 | 36 | 0 | 3 | 11 | 10 | 0, 0 |
| 2032 | 56 | 2 | 2 | 36 | 0 | 4 | 9 | 4 | 0, 0 |
| 2033 | 51 | 2 | 2 | 36 | 0 | 5 | 9 | 5 | 0, 0 |
| 2034 | 56 | 8 | 1 | 36 | 0 | 5 | 6 | 14 | 0, 0 |
| 2035 | 48 | 3 | 1 | 36 | 0 | 3 | 7 | 10 | 2, 0 |
| 2036 | 61 | 3 | 1 | 36 | 0 | 3 | 13 | 21 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 174 | 8.16 | 7.33 | 1.37 | 3 | 7.07 | 84.4 / 28.6 |
| DL | 319 | 8.73 | 7.49 | 0.42 | 3.27 | 8.52 | 85 / 29.4 |
| Edge | 81 | 12.09 | 8.84 | 1.84 | 4.86 | 11.56 | 86.4 / 28.6 |
| FB | 53 | 0.76 | 0.7 | 0.43 | 0.65 | 0.57 | 74.6 / 28 |
| K | 47 | 1.57 | 1.33 | 0.56 | 1.32 | 1.41 | 82.2 / 32.8 |
| LB | 228 | 3.52 | 3.14 | 0.5 | 1.56 | 3.01 | 78 / 28.4 |
| LS | 37 | 0.59 | 0.56 | 0.43 | 0.57 | 0.38 | 74 / 31.6 |
| OL | 282 | 7.91 | 7.29 | 1.2 | 3.62 | 7.26 | 86 / 31.2 |
| P | 101 | 1.06 | 0.98 | 0.57 | 0.84 | 1.01 | 83.8 / 34 |
| QB | 86 | 18.18 | 13.94 | 1.85 | 7.17 | 15.13 | 86.2 / 31.4 |
| RB | 73 | 4.52 | 3.03 | 0.41 | 1.35 | 4 | 81 / 27.4 |
| S | 127 | 3.76 | 3.17 | 0.92 | 2.07 | 3.58 | 78.2 / 30.2 |
| TE | 97 | 3.1 | 2.33 | 0.57 | 1.3 | 3.38 | 81.4 / 32 |
| WR | 157 | 11.6 | 8.61 | 1.52 | 3.46 | 11.35 | 87.6 / 28.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 14 | 13 |
| 2029 | 16 | 9 | 19 |
| 2030 | 12 | 5 | 7 |
| 2031 | 15 | 5 | 25 |
| 2032 | 14 | 10 | 13 |
| 2033 | 16 | 7 | 16 |
| 2034 | 11 | 5 | 17 |
| 2035 | 5 | 4 | 22 |
| 2036 | 5 | 1 | 16 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 227 | 12.41 | 64 | 154 | 0 | 0 | 0 | 0 | 9 |
| 2029 | 197 | 7.17 | 51 | 140 | 0 | 0 | 0 | 1 | 5 |
| 2030 | 182 | 7.51 | 48 | 118 | 0 | 0 | 0 | 1 | 15 |
| 2031 | 154 | 6.7 | 35 | 90 | 0 | 4 | 0 | 1 | 24 |
| 2032 | 134 | 0 | 29 | 71 | 1 | 10 | 1 | 1 | 21 |
| 2033 | 131 | 4.3 | 26 | 93 | 0 | 1 | 0 | 0 | 11 |
| 2034 | 124 | 10.22 | 20 | 97 | 2 | 1 | 1 | 0 | 3 |
| 2035 | 151 | 1.93 | 31 | 109 | 0 | 0 | 0 | 0 | 11 |
| 2036 | 157 | 3.18 | 42 | 114 | 0 | 0 | 0 | 1 | 0 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.18 | 0.43 | 0.74 | 0 | -0.27 | -0.04 | 0.3 | 10.37 | 6.11 | -5.35 | -12.11 | 0 | 0 (0) |
| 2029 | -0.02 | 0.47 | 0.81 | 0 | -0.22 | -0.03 | -0.04 | 10.75 | 4.4 | -3.37 | -12.79 | 0 | 0 (0) |
| 2030 | -0 | 0.49 | 0.83 | 0 | -0.23 | -0.03 | -0.08 | 10.92 | 5.22 | -2.93 | -14.18 | 0 | 0 (0) |
| 2031 | 0.13 | 0.47 | 0.82 | 0 | -0.21 | -0.01 | 0.06 | 10.28 | 5.78 | -3.31 | -13.77 | 0 | 0 (0) |
| 2032 | -0.11 | 0.48 | 0.81 | 0 | -0.24 | -0.03 | 0.01 | 9.82 | 5.55 | -2.76 | -13.77 | 0 | 0 (0) |
| 2033 | 0.03 | 0.43 | 0.77 | 0 | -0.23 | -0.03 | -0.02 | 10.02 | 6.69 | -3.26 | -14.35 | 0 | 0 (0) |
| 2034 | -0.26 | 0.4 | 0.72 | 0 | -0.26 | -0.03 | -0.01 | 11.77 | 5.72 | -3.18 | -15.39 | 0 | 0 (0) |
| 2035 | -0.08 | 0.41 | 0.74 | 0 | -0.26 | -0.03 | 0.01 | 12.22 | 6.27 | -3.96 | -15.49 | 0 | 0 (0) |
| 2036 | -0.27 | 0.42 | 0.8 | 0 | -0.27 | -0.03 | 0.02 | 11.4 | 5.53 | -3.93 | -14.2 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.29 |
| DL | 26.2 |
| Edge | 25.98 |
| FB | 26.18 |
| K | 26.09 |
| LB | 25.15 |
| LS | 26.96 |
| OL | 26.93 |
| P | 26.66 |
| QB | 29.22 |
| RB | 25.33 |
| S | 26.48 |
| ST | 26.53 |
| TE | 27.44 |
| WR | 26.49 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 58 | 3.28 | 1.1 |
| DL | 78 | 5.06 | 0.45 |
| Edge | 13 | 4.43 | 2.28 |
| FB | 15 | 0.7 | 0.45 |
| K | 15 | 1.04 | 0.57 |
| LB | 56 | 2.41 | 0.47 |
| LS | 7 | 0.56 | 0.52 |
| OL | 60 | 6.25 | 0.88 |
| P | 15 | 0.74 | 0.49 |
| QB | 19 | 11.49 | 3.39 |
| RB | 31 | 3.22 | 0.41 |
| S | 37 | 3.07 | 0.86 |
| TE | 27 | 1.55 | 0.64 |
| WR | 42 | 4.04 | 1.55 |
