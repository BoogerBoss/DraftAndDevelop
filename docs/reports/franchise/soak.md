# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.44 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.14 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.05 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.51 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.81 | 1-2.5 | **watch** |
| ages | Oldest active | 37.40 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.18 | 25-25.8 | ok |
| ages | LS mean age | 28.05 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.36 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.94 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=101) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=65) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=50) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=68) | 26.50 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=71) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=32) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=86) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=66) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=54) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=79) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.59 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 33.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.36 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 45.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.20 | 2-6 | ok |
| churn | All trades a year | 86.80 | 85-110 | ok |
| churn | Free-agent signings a year | 753.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.00 | 2-6 | ok |
| owner | GMs fired a year | 5.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.27 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.37 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.22 | 10-40 | ok |
| practice | Out of shape at camp, a team | 3.01 | 1-3 | **watch** |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.32 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.76 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.54 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.65 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.70 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.50 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.81 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.81 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.94 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 40.64 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.85 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.73 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.30 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.70 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.39 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.48 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.43 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.60 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.74 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.58 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.69 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.67 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.47 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.76 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.58 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.81 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 315.40 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 95.00 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 58.79 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 3.58 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 9.94 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.99 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 78.32 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.14 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.60 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.85 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 83.05 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.10 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.75 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.56 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -0.06 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 1.27 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.87 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.90 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.83 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.16 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.75 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.08 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.98 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.98 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.63 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.09 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.81 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 290.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.00 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.88 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.03 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.83 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 13.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 6.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.05 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.18 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.14 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.42 | 27.59 | 22.64 | 6.43 | 1 | 40 | 12.47 | 69.4 | 15 | 0 | 95.08 | 9.13 | 0 | 3 | 37 | 0 | 0 (0, 0) |
| 2028 | 25.93 | 26.82 | 16.98 | 4.3 | 0 | 37 | 9.13 | 69.53 | 17 | 0 | 96.06 | 10.42 | 0 | 836 | 84 | 3 | 380 (32, 10) |
| 2029 | 25.89 | 26.65 | 15.15 | 3.6 | 0 | 37 | 9.81 | 69.49 | 17 | 0 | 94.6 | 10.09 | 0 | 830 | 47 | 3 | 237 (29, 7) |
| 2030 | 25.9 | 26.67 | 12.68 | 3.36 | 0 | 37 | 9.31 | 69.45 | 15 | 0 | 92.41 | 12.19 | 0 | 727 | 65 | 4 | 267 (27, 5) |
| 2031 | 26.05 | 26.78 | 11.85 | 2.95 | 0 | 39 | 8.81 | 69.69 | 14 | 0 | 92.53 | 12.47 | 0 | 697 | 79 | 7 | 300 (27, 4) |
| 2032 | 26.28 | 26.93 | 11.26 | 3.18 | 0 | 38 | 8.16 | 69.85 | 10 | 0 | 92.08 | 10.92 | 0 | 725 | 45 | 4 | 334 (27, 3) |
| 2033 | 26.47 | 27.15 | 10.55 | 2.59 | 0 | 37 | 9.19 | 69.76 | 8 | 0 | 93 | 11.21 | 0 | 793 | 53 | 8 | 326 (27, 3) |
| 2034 | 26.46 | 27.14 | 12.5 | 2.06 | 0 | 37 | 9.97 | 69.62 | 11 | 0 | 92.91 | 11.82 | 0 | 739 | 65 | 6 | 319 (27, 3) |
| 2035 | 26.47 | 27.22 | 13.97 | 2.24 | 0 | 38 | 10.25 | 69.48 | 11 | 0 | 92.71 | 13.62 | 0 | 734 | 46 | 4 | 338 (27.5, 3) |
| 2036 | 26.54 | 27.26 | 16.98 | 2.48 | 0 | 37 | 9.22 | 69.28 | 10 | 0 | 92.26 | 14.24 | 0 | 774 | 45 | 3 | 329 (28, 4) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-13, aggressive >= 16. Over 10 seasons: 315.4 claims and 95 trades a season; 58.79 % of acquisitions worse than the read (mean read minus truth 0.79).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 115 | 7.94 | 2.1 | 1154 | 55.46 | 0.29 |
| middle | 96 | 11.7 | 3.14 | 1424 | 58.36 | 0.73 |
| aggressive | 77 | 9.71 | 3.91 | 1049 | 65.4 | 1.43 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 35 | 0 | 2 | 36 | 0 | 0 | 9 | 0 | 0, 0 |
| 2028 | 83 | 10 | 1 | 36 | 0 | 3 | 9 | 1 | 0, 0 |
| 2029 | 45 | 7 | 2 | 36 | 0 | 3 | 10 | 1 | 0, 0 |
| 2030 | 62 | 16 | 3 | 36 | 0 | 4 | 27 | 6 | 0, 0 |
| 2031 | 72 | 12 | 7 | 36 | 0 | 7 | 17 | 5 | 1, 0 |
| 2032 | 42 | 4 | 3 | 36 | 0 | 4 | 8 | 6 | 0, 0 |
| 2033 | 47 | 11 | 6 | 36 | 1 | 7 | 12 | 5 | 0, 0 |
| 2034 | 58 | 10 | 7 | 36 | 0 | 6 | 11 | 10 | 0, 0 |
| 2035 | 41 | 9 | 5 | 36 | 0 | 4 | 5 | 0 | 1, 0 |
| 2036 | 40 | 7 | 5 | 36 | 0 | 3 | 13 | 7 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 180 | 6.07 | 5.14 | 1.44 | 3.07 | 6.86 | 84.8 / 28.2 |
| DL | 297 | 6.31 | 5.86 | 0.74 | 3.22 | 6.42 | 82 / 31.4 |
| Edge | 117 | 9.06 | 8.05 | 2.39 | 5.52 | 9.32 | 84.4 / 28.4 |
| FB | 86 | 0.62 | 0.59 | 0.39 | 0.54 | 0.59 | 77 / 27 |
| K | 71 | 1.29 | 1.14 | 0.42 | 0.98 | 1.23 | 81.2 / 32.2 |
| LB | 233 | 2.82 | 2.34 | 0.4 | 1.11 | 2.97 | 79.4 / 30 |
| LS | 66 | 0.49 | 0.47 | 0.37 | 0.45 | 0.36 | 73.6 / 30.8 |
| OL | 350 | 6.54 | 6.18 | 1.08 | 3.09 | 7.82 | 88.6 / 31 |
| P | 125 | 0.87 | 0.81 | 0.52 | 0.67 | 0.93 | 84 / 33.8 |
| QB | 106 | 15.25 | 11.97 | 2.23 | 7.01 | 14.63 | 86.8 / 31.4 |
| RB | 126 | 2.78 | 2.34 | 0.61 | 1.58 | 2.72 | 77.2 / 26.6 |
| S | 193 | 5.35 | 4.01 | 0.92 | 2 | 5.26 | 84.6 / 28.8 |
| TE | 94 | 3.1 | 2.74 | 0.83 | 2.27 | 3.52 | 82.8 / 31.6 |
| WR | 142 | 9.15 | 8.03 | 2.2 | 5.12 | 9.23 | 85.8 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 14 | 15 |
| 2029 | 14 | 14 | 23 |
| 2030 | 13 | 8 | 13 |
| 2031 | 18 | 6 | 24 |
| 2032 | 15 | 5 | 10 |
| 2033 | 13 | 4 | 15 |
| 2034 | 10 | 3 | 11 |
| 2035 | 7 | 5 | 18 |
| 2036 | 9 | 7 | 14 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 229 | 12.92 | 61 | 103 | 53 | 0 | 0 | 0 | 12 |
| 2029 | 200 | 18.72 | 47 | 81 | 12 | 1 | 1 | 0 | 58 |
| 2030 | 154 | 4.18 | 37 | 65 | 16 | 4 | 3 | 0 | 29 |
| 2031 | 127 | 2.18 | 26 | 62 | 4 | 2 | 2 | 6 | 25 |
| 2032 | 135 | 29.69 | 27 | 56 | 4 | 15 | 0 | 2 | 31 |
| 2033 | 113 | 3.15 | 22 | 59 | 4 | 7 | 1 | 2 | 18 |
| 2034 | 124 | 18.34 | 29 | 48 | 17 | 1 | 0 | 3 | 26 |
| 2035 | 143 | 6.3 | 40 | 69 | 5 | 3 | 0 | 1 | 25 |
| 2036 | 170 | 9.5 | 71 | 72 | 5 | 0 | 0 | 1 | 21 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.12 | 0.43 | 0.75 | 0 | -0.26 | -0.04 | 0.29 | 10.61 | 5.48 | -5 | -12.14 | 0 | 0 (0) |
| 2029 | -0.03 | 0.47 | 0.82 | 0 | -0.23 | -0.03 | -0.03 | 11.28 | 4.2 | -3.31 | -13.19 | 0 | 0 (0) |
| 2030 | -0.04 | 0.49 | 0.84 | 0 | -0.23 | -0.03 | -0.04 | 10.81 | 4.99 | -3.38 | -13.51 | 0 | 0 (0) |
| 2031 | 0.24 | 0.47 | 0.82 | 0 | -0.23 | -0.02 | 0.06 | 10.15 | 5.9 | -3.23 | -13.69 | 0 | 0 (0) |
| 2032 | 0.16 | 0.49 | 0.81 | 0 | -0.25 | -0.03 | 0.04 | 9.39 | 5.81 | -2.95 | -13.15 | 0 | 0 (0) |
| 2033 | -0.09 | 0.43 | 0.77 | 0 | -0.26 | -0.04 | -0.05 | 10.61 | 5.03 | -3.71 | -12.88 | 0 | 0 (0) |
| 2034 | -0.14 | 0.4 | 0.74 | 0 | -0.26 | -0.03 | -0 | 11.54 | 5.49 | -3.44 | -14.58 | 0 | 0 (0) |
| 2035 | -0.14 | 0.42 | 0.76 | 0 | -0.26 | -0.03 | 0.05 | 11.89 | 6.03 | -3.59 | -15.42 | 0 | 0 (0) |
| 2036 | -0.2 | 0.44 | 0.79 | 0 | -0.28 | -0.04 | 0.01 | 10.55 | 6.46 | -3.95 | -14.18 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.37 |
| DL | 26.75 |
| Edge | 26.05 |
| FB | 26.18 |
| K | 26.58 |
| LB | 25.24 |
| LS | 26.67 |
| OL | 27.1 |
| P | 26.87 |
| QB | 29.02 |
| RB | 25.09 |
| S | 26.42 |
| ST | 26.71 |
| TE | 27.52 |
| WR | 26.67 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 47 | 3.74 | 1.26 |
| DL | 60 | 5.25 | 0.76 |
| Edge | 22 | 5.54 | 2.36 |
| FB | 19 | 0.53 | 0.44 |
| K | 19 | 0.99 | 0.45 |
| LB | 53 | 1.7 | 0.38 |
| LS | 7 | 0.45 | 0.44 |
| OL | 97 | 5.23 | 1.11 |
| P | 13 | 0.54 | 0.49 |
| QB | 29 | 12.96 | 1.41 |
| RB | 35 | 1.46 | 0.53 |
| S | 48 | 4.34 | 1.02 |
| TE | 26 | 2.46 | 0.79 |
| WR | 38 | 6.05 | 1.91 |
