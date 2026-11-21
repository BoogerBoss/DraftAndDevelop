# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.41 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.11 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.29 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.32 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.78 | 1-2.5 | **watch** |
| ages | Oldest active | 37.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.51 | 25-25.8 | ok |
| ages | LS mean age | 27.95 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.44 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.96 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=103) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=53) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=47) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=59) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=75) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=77) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=56) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=47) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=78) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.98 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.14 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 73.60 | 40-70 | **watch** |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 2.60 | 2-6 | ok |
| churn | All trades a year | 112.20 | 85-110 | **watch** |
| churn | Free-agent signings a year | 871.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.20 | 2-6 | ok |
| owner | GMs fired a year | 3.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.27 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.52 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.38 | 10-40 | ok |
| practice | Out of shape at camp, a team | 3.02 | 1-3 | **watch** |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.00 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.72 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.70 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.30 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.92 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.91 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.96 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.44 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 48.74 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.60 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.67 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.24 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.68 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.20 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.24 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.88 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.60 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.67 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.57 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.69 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.60 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.47 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.89 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.61 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.73 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 333.90 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 110.20 | 75-110 | **watch** |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 56.22 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.76 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 8.62 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.89 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 81.07 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.14 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.49 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.20 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.75 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.90 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.30 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.85 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.88 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.88 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.62 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.71 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 71.20 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.57 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.85 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.16 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.77 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.07 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.72 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.81 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.67 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 0.90 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.00 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 302.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 51.00 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.83 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.97 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 4.02 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 11.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 2.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.05 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.38 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.18 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.45 | 27.55 | 22.83 | 6.78 | 1 | 40 | 12.5 | 69.45 | 15 | 1 | 95.51 | 9.12 | 0 | 1 | 26 | 0 | 0 (0, 0) |
| 2028 | 25.95 | 26.74 | 16.98 | 4.01 | 0 | 37 | 8.91 | 69.51 | 16 | 0 | 95.73 | 13.55 | 0 | 789 | 99 | 3 | 385 (32, 10) |
| 2029 | 25.89 | 26.52 | 14.33 | 3.36 | 0 | 38 | 9.59 | 69.33 | 17 | 0 | 93.97 | 12.85 | 0 | 932 | 59 | 1 | 214 (29, 7) |
| 2030 | 25.87 | 26.49 | 12.68 | 2.95 | 0 | 38 | 9.25 | 69.44 | 15 | 0 | 93.69 | 12.11 | 0 | 846 | 62 | 5 | 276 (27, 5) |
| 2031 | 26.01 | 26.72 | 11.38 | 2.65 | 0 | 36 | 9.06 | 69.52 | 14 | 0 | 93.62 | 12.15 | 0 | 845 | 87 | 6 | 300 (26.5, 3) |
| 2032 | 26.29 | 26.89 | 10.97 | 3.3 | 0 | 38 | 7.81 | 69.9 | 10 | 0 | 93.88 | 11.37 | 0 | 847 | 76 | 5 | 284 (27, 3) |
| 2033 | 26.39 | 27 | 10.14 | 2.77 | 0 | 36 | 9.5 | 69.63 | 9 | 0 | 92.54 | 11.52 | 0 | 874 | 80 | 9 | 299 (27, 3) |
| 2034 | 26.43 | 27.18 | 11.2 | 1.89 | 0 | 37 | 10.03 | 69.45 | 9 | 0 | 90.49 | 12.36 | 0 | 888 | 77 | 5 | 301 (27, 3) |
| 2035 | 26.41 | 27.2 | 12.56 | 1.71 | 0 | 38 | 10.59 | 69.34 | 9 | 0 | 91.52 | 13.42 | 0 | 888 | 90 | 4 | 353 (28, 3) |
| 2036 | 26.52 | 27.28 | 16.57 | 1.95 | 0 | 37 | 9.28 | 69.14 | 9 | 0 | 91.46 | 12.04 | 0 | 859 | 58 | 3 | 354 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 10-12, aggressive >= 16. Over 10 seasons: 333.9 claims and 110.2 trades a season; 56.22 % of acquisitions worse than the read (mean read minus truth 0.57).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 92 | 7.66 | 2.32 | 918 | 52.51 | 0.08 |
| middle | 71 | 12.27 | 3.48 | 1118 | 54.56 | 0.47 |
| aggressive | 77 | 11.56 | 5.18 | 1289 | 61.13 | 1.11 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25 | 0 | 1 | 36 | 0 | 0 | 9 | 0 | 0, 0 |
| 2028 | 93 | 7 | 6 | 36 | 0 | 3 | 11 | 0 | 0, 0 |
| 2029 | 54 | 3 | 5 | 36 | 0 | 1 | 6 | 0 | 0, 0 |
| 2030 | 60 | 3 | 2 | 36 | 0 | 5 | 21 | 3 | 0, 0 |
| 2031 | 82 | 2 | 5 | 36 | 1 | 5 | 12 | 7 | 2, 0 |
| 2032 | 72 | 1 | 4 | 36 | 0 | 5 | 10 | 13 | 0, 0 |
| 2033 | 79 | 7 | 1 | 36 | 0 | 9 | 13 | 7 | 0, 0 |
| 2034 | 76 | 4 | 1 | 36 | 0 | 5 | 4 | 4 | 0, 0 |
| 2035 | 85 | 6 | 5 | 36 | 0 | 4 | 6 | 4 | 1, 0 |
| 2036 | 56 | 4 | 2 | 36 | 0 | 3 | 10 | 9 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 134 | 9.35 | 8.04 | 1.24 | 3.44 | 8.75 | 87.6 / 29.2 |
| DL | 324 | 10.27 | 8.25 | 0.37 | 3.16 | 8.35 | 84.6 / 30 |
| Edge | 103 | 15.18 | 12.26 | 1.95 | 5.49 | 11.99 | 87.2 / 28.8 |
| FB | 46 | 0.68 | 0.65 | 0.48 | 0.63 | 0.49 | 72.4 / 26.2 |
| K | 61 | 1.6 | 1.39 | 0.55 | 1.27 | 1.38 | 81.6 / 32.8 |
| LB | 183 | 3.65 | 3.2 | 0.48 | 1.5 | 3.18 | 78.8 / 28.4 |
| LS | 54 | 0.6 | 0.56 | 0.37 | 0.55 | 0.42 | 78 / 31.6 |
| OL | 280 | 7.59 | 6.58 | 1.24 | 3.62 | 7.11 | 85.6 / 30.4 |
| P | 90 | 1.09 | 1.02 | 0.61 | 0.86 | 0.99 | 84.4 / 33.6 |
| QB | 100 | 14.77 | 10.64 | 1.77 | 5.59 | 13.1 | 84.4 / 30.2 |
| RB | 37 | 3.29 | 2.4 | 0.46 | 2.01 | 3.15 | 78.2 / 26.8 |
| S | 129 | 6.23 | 4.83 | 0.85 | 2.62 | 5.31 | 84.2 / 28.4 |
| TE | 102 | 3.58 | 2.86 | 0.7 | 1.52 | 3.78 | 82.6 / 30.8 |
| WR | 138 | 11.12 | 9.23 | 1.52 | 4.3 | 9.91 | 85.8 / 28.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 13 | 12 | 16 |
| 2029 | 13 | 11 | 21 |
| 2030 | 11 | 5 | 11 |
| 2031 | 12 | 8 | 27 |
| 2032 | 15 | 8 | 15 |
| 2033 | 12 | 8 | 19 |
| 2034 | 17 | 1 | 21 |
| 2035 | 7 | 2 | 13 |
| 2036 | 5 | 4 | 14 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 223 | 10.03 | 64 | 149 | 0 | 0 | 0 | 0 | 10 |
| 2029 | 196 | 4.28 | 35 | 147 | 6 | 0 | 0 | 0 | 8 |
| 2030 | 187 | 20.12 | 46 | 132 | 1 | 1 | 0 | 0 | 7 |
| 2031 | 148 | 0.19 | 37 | 97 | 0 | 0 | 0 | 1 | 13 |
| 2032 | 136 | 3.5 | 25 | 101 | 0 | 3 | 1 | 0 | 6 |
| 2033 | 157 | 3.13 | 22 | 104 | 2 | 1 | 1 | 0 | 27 |
| 2034 | 131 | 0.35 | 14 | 105 | 1 | 1 | 0 | 1 | 9 |
| 2035 | 149 | 1.94 | 33 | 85 | 14 | 2 | 0 | 1 | 14 |
| 2036 | 161 | 3.99 | 37 | 121 | 0 | 0 | 0 | 0 | 3 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.06 | 0.42 | 0.72 | 0 | -0.27 | -0.04 | 0.29 | 10.42 | 5.75 | -4.82 | -12.38 | -0.04 | 0 (0) |
| 2029 | -0.18 | 0.46 | 0.81 | 0 | -0.22 | -0.03 | -0.03 | 11.04 | 4.23 | -3.07 | -13.35 | 0 | 0 (0) |
| 2030 | 0.11 | 0.49 | 0.85 | 0 | -0.21 | -0.02 | -0.05 | 10.8 | 5.13 | -3.35 | -13.52 | 0 | 0 (0) |
| 2031 | 0.08 | 0.46 | 0.84 | 0 | -0.21 | -0.02 | 0.06 | 10.42 | 5.17 | -2.98 | -13.66 | 0 | 0 (0) |
| 2032 | 0.38 | 0.48 | 0.81 | 0 | -0.23 | -0.03 | 0.02 | 9.03 | 6.07 | -3.1 | -12.66 | 0 | 0 (0) |
| 2033 | -0.26 | 0.43 | 0.76 | 0 | -0.26 | -0.04 | -0.04 | 10.93 | 4.95 | -2.98 | -14.02 | 0 | 0 (0) |
| 2034 | -0.18 | 0.41 | 0.74 | 0 | -0.26 | -0.03 | -0.03 | 11.68 | 6.19 | -3.62 | -15.25 | 0 | 0 (0) |
| 2035 | -0.11 | 0.42 | 0.75 | 0 | -0.28 | -0.03 | -0 | 12.27 | 5.84 | -3.8 | -15.28 | 0 | 0 (0) |
| 2036 | -0.2 | 0.43 | 0.79 | 0 | -0.3 | -0.04 | 0 | 10.57 | 6.13 | -3.73 | -14.05 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.53 |
| DL | 26.44 |
| Edge | 26.2 |
| FB | 25.84 |
| K | 26.47 |
| LB | 25.21 |
| LS | 27.29 |
| OL | 26.95 |
| P | 26.5 |
| QB | 28.97 |
| RB | 25.31 |
| S | 26.45 |
| ST | 26.66 |
| TE | 27.46 |
| WR | 26.78 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 44 | 3.39 | 1.17 |
| DL | 66 | 8.13 | 0.37 |
| Edge | 24 | 5.93 | 1.73 |
| FB | 14 | 0.6 | 0.41 |
| K | 17 | 1.25 | 0.53 |
| LB | 42 | 2.24 | 0.43 |
| LS | 8 | 0.51 | 0.48 |
| OL | 63 | 5.62 | 1.13 |
| P | 12 | 0.8 | 0.52 |
| QB | 20 | 12.79 | 2.03 |
| RB | 10 | 1.27 | 0.45 |
| S | 33 | 4.39 | 0.7 |
| TE | 27 | 2.37 | 0.96 |
| WR | 28 | 7.28 | 1.93 |
