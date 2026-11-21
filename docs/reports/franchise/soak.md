# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.42 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.15 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.52 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.19 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.73 | 1-2.5 | **watch** |
| ages | Oldest active | 37.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.47 | 25-25.8 | ok |
| ages | LS mean age | 27.70 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.21 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.89 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=91) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=58) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=46) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=64) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=76) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=29) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=73) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=53) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=86) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.66 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 13.05 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 54.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.60 | 2-6 | ok |
| churn | All trades a year | 94.60 | 85-110 | ok |
| churn | Free-agent signings a year | 891.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.20 | 2-6 | ok |
| owner | GMs fired a year | 4.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.28 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.71 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.08 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.94 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.38 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.88 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.78 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.56 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.32 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.78 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.81 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.60 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.76 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.66 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.86 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.48 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.02 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.23 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.35 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.40 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.75 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.93 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.62 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.73 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.95 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.48 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.01 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.14 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.82 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 289.10 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 97.60 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 56.84 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 7.15 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 14.25 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.65 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 80.22 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.20 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.45 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.05 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.35 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.85 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.00 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.19 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 2.13 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.28 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.68 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 69.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.97 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.73 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.40 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.79 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.08 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.98 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.85 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.72 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.15 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.96 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 295.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 51.00 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 13.01 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.82 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 4.62 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 6.00 | 3-6 | ok |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | 0.07 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.26 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.12 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.42 | 27.53 | 22.64 | 6.31 | 1 | 40 | 12.69 | 69.39 | 14 | 0 | 95.36 | 9.94 | 0 | 3 | 46 | 1 | 0 (0, 0) |
| 2028 | 26 | 26.83 | 16.86 | 4.13 | 0 | 37 | 8.94 | 69.54 | 17 | 0 | 95.98 | 10.82 | 0 | 777 | 89 | 3 | 396 (32, 10) |
| 2029 | 25.94 | 26.87 | 15.45 | 3.6 | 0 | 37 | 9.13 | 69.47 | 16 | 0 | 94.34 | 11.7 | 0 | 905 | 56 | 3 | 238 (29, 7) |
| 2030 | 25.96 | 26.62 | 13.74 | 3.48 | 0 | 38 | 9.22 | 69.49 | 15 | 0 | 93.8 | 11.27 | 0 | 806 | 61 | 4 | 263 (27, 4) |
| 2031 | 26.04 | 26.73 | 11.97 | 3.13 | 0 | 37 | 8.88 | 69.53 | 14 | 0 | 93.87 | 12.84 | 0 | 777 | 49 | 5 | 304 (27, 3) |
| 2032 | 26.22 | 26.98 | 10.97 | 2.95 | 0 | 38 | 8.69 | 69.66 | 12 | 0 | 93.34 | 14.53 | 0 | 908 | 51 | 4 | 308 (27, 3) |
| 2033 | 26.4 | 27.09 | 10.08 | 2.36 | 0 | 37 | 8.75 | 69.61 | 8 | 0 | 93.32 | 13.57 | 0 | 898 | 46 | 7 | 325 (27, 3) |
| 2034 | 26.49 | 27.2 | 12.26 | 2 | 0 | 37 | 9 | 69.5 | 11 | 0 | 93.28 | 13.95 | 0 | 892 | 60 | 5 | 324 (27, 3) |
| 2035 | 26.41 | 27.17 | 12.32 | 1.59 | 0 | 36 | 10.22 | 69.3 | 11 | 0 | 92.76 | 11.27 | 0 | 863 | 68 | 2 | 339 (28, 3) |
| 2036 | 26.57 | 27.29 | 16.98 | 2.06 | 0 | 37 | 9.41 | 69.2 | 11 | 0 | 90.62 | 11.93 | 0 | 896 | 68 | 3 | 315 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 11-12, aggressive >= 15. Over 10 seasons: 289.1 claims and 97.6 trades a season; 56.84 % of acquisitions worse than the read (mean read minus truth 0.61).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 92 | 6.15 | 2.39 | 786 | 50 | -0.17 |
| middle | 91 | 8.73 | 2.85 | 1053 | 55.27 | 0.47 |
| aggressive | 74 | 12.01 | 3.68 | 1161 | 64.25 | 1.44 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 45 | 0 | 1 | 36 | 1 | 0 | 7 | 0 | 0, 0 |
| 2028 | 88 | 5 | 1 | 36 | 1 | 2 | 8 | 0 | 0, 0 |
| 2029 | 52 | 4 | 4 | 36 | 0 | 3 | 9 | 1 | 0, 0 |
| 2030 | 60 | 5 | 1 | 36 | 1 | 3 | 20 | 8 | 0, 0 |
| 2031 | 43 | 3 | 6 | 36 | 0 | 5 | 19 | 4 | 0, 0 |
| 2032 | 43 | 2 | 8 | 36 | 0 | 4 | 7 | 0 | 0, 0 |
| 2033 | 42 | 2 | 4 | 36 | 0 | 7 | 11 | 0 | 0, 0 |
| 2034 | 55 | 2 | 5 | 36 | 0 | 5 | 6 | 0 | 0, 0 |
| 2035 | 65 | 2 | 3 | 36 | 0 | 2 | 7 | 2 | 3, 0 |
| 2036 | 65 | 4 | 3 | 36 | 0 | 3 | 8 | 7 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 153 | 8.43 | 7.43 | 1.23 | 3.61 | 7.22 | 84.6 / 28.4 |
| DL | 239 | 10.27 | 8.16 | 1.21 | 3.69 | 8.69 | 86 / 28.8 |
| Edge | 129 | 13.67 | 10.48 | 1.81 | 5.27 | 11.1 | 85.8 / 29 |
| FB | 54 | 0.78 | 0.72 | 0.49 | 0.7 | 0.62 | 76.6 / 28.8 |
| K | 65 | 1.3 | 1.17 | 0.55 | 1.05 | 1.14 | 79 / 29.8 |
| LB | 152 | 3.93 | 3.11 | 0.51 | 1.3 | 3.6 | 81.2 / 28.4 |
| LS | 52 | 0.59 | 0.55 | 0.39 | 0.53 | 0.39 | 76 / 31.2 |
| OL | 298 | 6.84 | 5.94 | 1.14 | 2.57 | 7.39 | 86.6 / 30.4 |
| P | 105 | 1.09 | 1 | 0.64 | 0.87 | 0.97 | 84.2 / 34 |
| QB | 90 | 18.95 | 14.1 | 1.86 | 6.7 | 15.41 | 86.8 / 31.4 |
| RB | 72 | 3.84 | 2.9 | 0.48 | 1.84 | 4.11 | 81.6 / 27 |
| S | 156 | 5.12 | 3.85 | 0.76 | 2.05 | 4.59 | 81.6 / 27.8 |
| TE | 93 | 3.64 | 2.91 | 0.57 | 1.8 | 3.48 | 82.4 / 32 |
| WR | 163 | 10.55 | 8.59 | 1.38 | 3.84 | 9.72 | 85.6 / 28.2 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 12 | 13 |
| 2029 | 17 | 10 | 26 |
| 2030 | 11 | 4 | 8 |
| 2031 | 16 | 9 | 16 |
| 2032 | 14 | 13 | 16 |
| 2033 | 12 | 7 | 15 |
| 2034 | 13 | 6 | 9 |
| 2035 | 4 | 7 | 17 |
| 2036 | 9 | 4 | 22 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 214 | 4.66 | 66 | 139 | 0 | 0 | 0 | 0 | 9 |
| 2029 | 199 | 10.12 | 54 | 123 | 5 | 0 | 0 | 0 | 17 |
| 2030 | 176 | 6.77 | 44 | 117 | 3 | 2 | 0 | 0 | 10 |
| 2031 | 153 | 19.04 | 40 | 90 | 2 | 1 | 1 | 2 | 17 |
| 2032 | 140 | 0 | 32 | 87 | 1 | 2 | 2 | 0 | 16 |
| 2033 | 134 | 4.54 | 32 | 93 | 0 | 0 | 2 | 1 | 6 |
| 2034 | 139 | 3.06 | 26 | 104 | 0 | 1 | 2 | 1 | 5 |
| 2035 | 150 | 5.48 | 31 | 101 | 0 | 1 | 1 | 2 | 14 |
| 2036 | 169 | 5.5 | 49 | 112 | 0 | 0 | 3 | 1 | 4 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.15 | 0.41 | 0.72 | 0 | -0.28 | -0.04 | 0.3 | 10.43 | 5.59 | -5.16 | -11.82 | 0 | 0 (0) |
| 2029 | -0.06 | 0.46 | 0.81 | 0 | -0.25 | -0.04 | -0.01 | 10.54 | 4.59 | -3.34 | -12.84 | 0 | 0 (0) |
| 2030 | 0.02 | 0.5 | 0.84 | 0 | -0.24 | -0.04 | -0.06 | 10.74 | 4.75 | -3.24 | -13.24 | 0 | 0 (0) |
| 2031 | 0.05 | 0.47 | 0.85 | 0 | -0.22 | -0.02 | 0.04 | 10.19 | 5.59 | -3.55 | -13.31 | 0 | 0 (0) |
| 2032 | 0.12 | 0.5 | 0.83 | 0 | -0.24 | -0.03 | 0.06 | 9.95 | 5.21 | -3.2 | -12.94 | 0 | 0 (0) |
| 2033 | -0.05 | 0.44 | 0.78 | 0 | -0.27 | -0.04 | -0.01 | 10.15 | 5.55 | -3.23 | -13.41 | 0 | 0 (0) |
| 2034 | -0.11 | 0.41 | 0.74 | 0 | -0.29 | -0.04 | -0.04 | 10.55 | 6.34 | -3.54 | -14.26 | 0 | 0 (0) |
| 2035 | -0.2 | 0.42 | 0.76 | 0 | -0.25 | -0.03 | -0.02 | 11.83 | 5.98 | -4.15 | -14.74 | 0 | 0 (0) |
| 2036 | -0.09 | 0.43 | 0.78 | 0 | -0.28 | -0.03 | 0.05 | 10.73 | 6 | -3.67 | -14.09 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.59 |
| DL | 26.49 |
| Edge | 26.2 |
| FB | 26 |
| K | 26.59 |
| LB | 25.28 |
| LS | 26.96 |
| OL | 26.91 |
| P | 27.18 |
| QB | 28.93 |
| RB | 25.47 |
| S | 26.28 |
| ST | 26.92 |
| TE | 27.78 |
| WR | 26.84 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 42 | 6.69 | 1.26 |
| DL | 52 | 7.78 | 1.15 |
| Edge | 28 | 9.29 | 1.58 |
| FB | 11 | 0.71 | 0.46 |
| K | 15 | 0.84 | 0.5 |
| LB | 28 | 1.82 | 0.48 |
| LS | 9 | 0.5 | 0.46 |
| OL | 64 | 3.62 | 1 |
| P | 13 | 0.74 | 0.54 |
| QB | 21 | 11.46 | 1.21 |
| RB | 26 | 2.22 | 0.43 |
| S | 50 | 3.82 | 0.55 |
| TE | 32 | 2.46 | 0.55 |
| WR | 37 | 7.6 | 1.25 |
