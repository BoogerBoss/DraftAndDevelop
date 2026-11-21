# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.45 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.21 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.97 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.68 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.91 | 1-2.5 | ok |
| ages | Oldest active | 39.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.80 | 1-4 | **watch** |
| ages | RB mean age | 25.39 | 25-25.8 | ok |
| ages | LS mean age | 30.29 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 9.96 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.94 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=84) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=61) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=42) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=81) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=72) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=54) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 90.71 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 9.73 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 42.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.20 | 2-6 | ok |
| churn | All trades a year | 83.00 | 85-110 | **watch** |
| churn | Free-agent signings a year | 682.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.00 | 2-6 | ok |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.25 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.44 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.40 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.56 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.34 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.64 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.76 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.62 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.50 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.56 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.77 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.77 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.04 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.02 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.57 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.61 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.62 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.19 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.79 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.37 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 91.65 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.78 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 35.04 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.68 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.76 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.91 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.45 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.84 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.17 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.76 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 243.50 | 180-280 | ok |
| fog | Trades a season (about 90) | 91.10 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 50.47 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.74 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 9.61 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -2.58 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 79.85 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.11 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.66 | 60-72 | ok |
| health | Rostered players rated 90+ | 11.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.95 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.85 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.10 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.70 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.50 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.50 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.63 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.97 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 70.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 69.92 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.81 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.36 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.74 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.03 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.99 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.76 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.68 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.00 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.04 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 294.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 51.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 13.07 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.18 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 5.85 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 10.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.50 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.13 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.95 | 27.27 | 18.69 | 4.19 | 1 | 40 | 15.13 | 69.04 | 15 | 0 | 94.98 | 7.8 | 0 | 5 | 34 | 1 | 0 (0, 0) |
| 2028 | 25.82 | 26.87 | 16.51 | 4.42 | 0 | 39 | 10.34 | 69.24 | 17 | 0 | 95.14 | 9.15 | 0 | 720 | 83 | 1 | 414 (32, 10) |
| 2029 | 25.84 | 26.73 | 15.57 | 4.01 | 0 | 38 | 10.38 | 69.35 | 14 | 0 | 93.97 | 8.12 | 0 | 694 | 44 | 1 | 245 (29, 7) |
| 2030 | 25.97 | 26.76 | 14.45 | 4.54 | 0 | 38 | 10.44 | 69.58 | 11 | 0 | 91.02 | 9.34 | 0 | 658 | 59 | 2 | 278 (26, 3) |
| 2031 | 26.15 | 26.84 | 13.62 | 4.48 | 0 | 39 | 9.72 | 69.84 | 13 | 0 | 91.98 | 11 | 0 | 695 | 73 | 4 | 314 (27, 4) |
| 2032 | 26.37 | 27.16 | 12.85 | 4.66 | 0 | 39 | 8.66 | 69.94 | 11 | 0 | 90.4 | 9.02 | 0 | 688 | 50 | 5 | 313 (27, 3) |
| 2033 | 26.46 | 27.18 | 11.44 | 4.3 | 0 | 39 | 9.78 | 69.78 | 8 | 0 | 92.52 | 11.11 | 0 | 696 | 45 | 7 | 320 (27, 3) |
| 2034 | 26.47 | 27.12 | 11.85 | 3.66 | 2 | 40 | 10.84 | 69.61 | 12 | 0 | 91.16 | 10.52 | 0 | 657 | 59 | 6 | 312 (27, 3) |
| 2035 | 26.45 | 27.26 | 13.27 | 2.95 | 1 | 40 | 10.38 | 69.59 | 14 | 0 | 89.42 | 9.57 | 0 | 677 | 35 | 5 | 359 (28, 3) |
| 2036 | 26.5 | 27.33 | 15.45 | 2.83 | 1 | 40 | 10.13 | 69.37 | 13 | 0 | 90.06 | 8.45 | 0 | 696 | 46 | 2 | 337 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-12, aggressive >= 15. Over 10 seasons: 243.5 claims and 91.1 trades a season; 50.47 % of acquisitions worse than the read (mean read minus truth 0.09).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 68 | 4.6 | 1.82 | 437 | 43.48 | -0.86 |
| middle | 92 | 8.2 | 2.85 | 1016 | 47.54 | -0.09 |
| aggressive | 64 | 9.19 | 3.97 | 842 | 53.09 | 0.51 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 33 | 0 | 1 | 36 | 0 | 1 | 9 |
| 2028 | 78 | 15 | 5 | 36 | 0 | 1 | 6 |
| 2029 | 43 | 3 | 1 | 36 | 0 | 1 | 10 |
| 2030 | 56 | 12 | 3 | 36 | 1 | 1 | 19 |
| 2031 | 70 | 12 | 3 | 36 | 0 | 4 | 12 |
| 2032 | 44 | 8 | 6 | 36 | 0 | 5 | 5 |
| 2033 | 42 | 6 | 3 | 36 | 0 | 7 | 10 |
| 2034 | 52 | 6 | 7 | 36 | 0 | 6 | 6 |
| 2035 | 33 | 9 | 2 | 36 | 0 | 5 | 4 |
| 2036 | 43 | 9 | 3 | 36 | 0 | 2 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 121 | 5.8 | 4.82 | 1.31 | 3.38 | 5.66 | 82.4 / 28 |
| DL | 249 | 7.6 | 6.85 | 1.57 | 4.04 | 7.31 | 84.4 / 30 |
| Edge | 98 | 10.48 | 9.15 | 2.4 | 6.37 | 10.54 | 86.4 / 29.2 |
| FB | 77 | 0.65 | 0.59 | 0.41 | 0.53 | 0.62 | 77.6 / 29.2 |
| K | 74 | 1.55 | 1.4 | 0.36 | 1.15 | 1.52 | 85.4 / 32.8 |
| LB | 189 | 2.07 | 1.85 | 0.4 | 1.22 | 2.16 | 74.8 / 28.8 |
| LS | 43 | 0.5 | 0.47 | 0.37 | 0.46 | 0.37 | 75.2 / 31.6 |
| OL | 278 | 7.33 | 6.26 | 1.25 | 3.32 | 8.24 | 89.6 / 31 |
| P | 97 | 0.86 | 0.81 | 0.33 | 0.7 | 0.89 | 83.4 / 33.4 |
| QB | 128 | 12.86 | 10.22 | 0.77 | 6.14 | 12.99 | 84.6 / 31 |
| RB | 45 | 3.91 | 2.69 | 0.94 | 1.65 | 3.65 | 81 / 27 |
| S | 116 | 3.68 | 3 | 1.03 | 2.08 | 3.8 | 79.6 / 30.6 |
| TE | 111 | 3.37 | 2.89 | 0.75 | 2.09 | 3.31 | 81.6 / 31.2 |
| WR | 128 | 10.32 | 8.62 | 2.09 | 4.93 | 10.35 | 87.8 / 27.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 15 | 16 |
| 2029 | 15 | 11 | 22 |
| 2030 | 12 | 5 | 12 |
| 2031 | 16 | 7 | 24 |
| 2032 | 10 | 10 | 14 |
| 2033 | 12 | 7 | 11 |
| 2034 | 11 | 6 | 17 |
| 2035 | 5 | 4 | 21 |
| 2036 | 7 | 3 | 21 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 196 | 5.79 | 67 | 105 | 20 | 1 | 0 | 0 | 3 |
| 2029 | 179 | 28.38 | 39 | 99 | 21 | 1 | 0 | 0 | 19 |
| 2030 | 180 | 2.66 | 42 | 99 | 7 | 0 | 1 | 0 | 31 |
| 2031 | 149 | 18.72 | 35 | 85 | 3 | 5 | 0 | 0 | 21 |
| 2032 | 130 | 14.18 | 25 | 74 | 9 | 3 | 1 | 2 | 16 |
| 2033 | 159 | 88.25 | 23 | 94 | 6 | 3 | 2 | 1 | 30 |
| 2034 | 133 | 1.23 | 22 | 73 | 8 | 1 | 2 | 1 | 26 |
| 2035 | 157 | 6.94 | 40 | 82 | 7 | 1 | 1 | 4 | 22 |
| 2036 | 167 | 40.77 | 52 | 85 | 3 | 0 | 0 | 1 | 26 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.2 | 0.44 | 0.77 | 0 | -0.27 | -0.05 | 0.34 | 11.72 | 3.51 | -4.27 | -12 | 0 | 0 (0) |
| 2029 | 0.11 | 0.49 | 0.84 | 0 | -0.24 | -0.03 | -0 | 11.72 | 3 | -3.34 | -12.34 | 0 | 0 (0) |
| 2030 | 0.23 | 0.48 | 0.84 | 0 | -0.25 | -0.04 | -0.06 | 11.94 | 3.54 | -2.61 | -13.61 | 0 | 0 (0) |
| 2031 | 0.26 | 0.48 | 0.83 | 0 | -0.23 | -0.03 | 0.06 | 11.03 | 4.46 | -3.81 | -12.53 | 0 | 0 (0) |
| 2032 | 0.09 | 0.49 | 0.82 | 0 | -0.27 | -0.04 | 0.03 | 9.76 | 4.73 | -3.12 | -12.31 | 0 | 0 (0) |
| 2033 | -0.15 | 0.44 | 0.77 | 0 | -0.28 | -0.05 | -0.02 | 11.14 | 5.16 | -3.22 | -14.1 | 0 | 0 (0) |
| 2034 | -0.17 | 0.41 | 0.75 | 0 | -0.27 | -0.03 | -0.02 | 12.38 | 4.71 | -3.66 | -14.45 | 0 | 0 (0) |
| 2035 | -0.02 | 0.42 | 0.76 | 0 | -0.29 | -0.04 | 0.03 | 11.92 | 5.58 | -4.31 | -14.08 | 0 | 0 (0) |
| 2036 | -0.22 | 0.44 | 0.81 | 0 | -0.31 | -0.04 | 0.03 | 11.39 | 4.77 | -3.68 | -13.61 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.62 |
| DL | 26.55 |
| Edge | 26.1 |
| FB | 26.31 |
| K | 27.37 |
| LB | 25.68 |
| LS | 28.83 |
| OL | 26.6 |
| P | 28.51 |
| QB | 28.56 |
| RB | 25.44 |
| S | 26.21 |
| ST | 28.21 |
| TE | 26.88 |
| WR | 26.71 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 35 | 3.59 | 1.19 |
| DL | 59 | 6.88 | 1.69 |
| Edge | 12 | 6.26 | 2.86 |
| FB | 12 | 0.53 | 0.48 |
| K | 19 | 1.32 | 0.39 |
| LB | 40 | 1.76 | 0.55 |
| LS | 7 | 0.43 | 0.39 |
| OL | 65 | 5.71 | 1.42 |
| P | 16 | 0.62 | 0.37 |
| QB | 22 | 7.2 | 0.37 |
| RB | 9 | 2.93 | 1.12 |
| S | 30 | 2.1 | 1.16 |
| TE | 34 | 3.23 | 0.69 |
| WR | 19 | 6.27 | 1.85 |
