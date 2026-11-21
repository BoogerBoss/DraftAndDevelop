# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.44 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.10 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.69 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.59 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.86 | 1-2.5 | **watch** |
| ages | Oldest active | 36.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.47 | 25-25.8 | ok |
| ages | LS mean age | 28.19 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.28 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.90 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=92) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=66) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=46) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=68) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=80) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=27) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=72) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=60) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=86) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 92.76 | 88-99 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.69 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 63.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.60 | 2-6 | ok |
| churn | All trades a year | 103.40 | 85-110 | ok |
| churn | Free-agent signings a year | 853.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.60 | 2-6 | ok |
| owner | GMs fired a year | 3.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.29 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.70 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.94 | 10-40 | ok |
| practice | Out of shape at camp, a team | 3.10 | 1-3 | **watch** |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.50 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.62 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.56 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.80 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.46 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.88 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.88 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.82 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 42.54 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 2.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.56 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.81 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.14 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.85 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.10 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 151.48 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.57 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.64 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.82 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.59 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.71 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.03 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.46 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.84 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.17 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.71 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Waiver claims a season (about 230) | 308.90 | 180-280 | **watch** |
| fog | Trades a season (about 90) | 101.50 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 56.67 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 8.65 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 13.89 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -3.35 | -8-8 | ok |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 79.66 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.15 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.52 | 60-72 | ok |
| health | Rostered players rated 90+ | 8.20 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.65 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.75 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.50 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.95 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 0.06 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.88 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.05 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.87 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 67.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.57 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.81 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.43 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.65 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.04 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.92 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.68 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.66 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.19 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.79 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 314.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 53.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.81 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.73 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.57 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 8.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 8.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.07 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.15 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.11 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.39 | 27.61 | 22.64 | 6.37 | 1 | 40 | 12.72 | 69.32 | 14 | 0 | 94.97 | 9.08 | 0 | 0 | 34 | 1 | 0 (0, 0) |
| 2028 | 25.89 | 26.73 | 16.27 | 4.19 | 0 | 37 | 9.09 | 69.49 | 16 | 0 | 95.5 | 11.95 | 0 | 767 | 91 | 1 | 385 (32, 10) |
| 2029 | 25.85 | 26.61 | 14.56 | 3.42 | 0 | 38 | 9.56 | 69.26 | 16 | 0 | 93.37 | 9.76 | 0 | 840 | 55 | 3 | 230 (29, 6) |
| 2030 | 25.88 | 26.59 | 12.91 | 3.13 | 0 | 38 | 9.22 | 69.36 | 14 | 0 | 91.19 | 11.15 | 0 | 795 | 58 | 6 | 285 (26, 4) |
| 2031 | 26.06 | 26.72 | 11.85 | 3.42 | 0 | 39 | 8.94 | 69.61 | 13 | 0 | 93.56 | 14.35 | 0 | 829 | 58 | 4 | 306 (26, 3) |
| 2032 | 26.27 | 26.84 | 11.32 | 3.36 | 0 | 37 | 8.28 | 69.74 | 9 | 0 | 91.6 | 12.89 | 0 | 772 | 76 | 4 | 299 (27, 3) |
| 2033 | 26.36 | 27.02 | 10.2 | 2.48 | 0 | 37 | 8.72 | 69.59 | 8 | 0 | 91.83 | 13.13 | 0 | 835 | 81 | 5 | 306 (27, 3) |
| 2034 | 26.52 | 27.08 | 11.91 | 2.18 | 0 | 37 | 9.47 | 69.53 | 8 | 0 | 94.31 | 12.79 | 0 | 857 | 57 | 3 | 329 (27, 3) |
| 2035 | 26.48 | 27.31 | 13.62 | 2.18 | 0 | 36 | 10.5 | 69.49 | 9 | 0 | 92.4 | 11.75 | 0 | 884 | 65 | 4 | 349 (28, 3) |
| 2036 | 26.56 | 27.24 | 16.39 | 2.77 | 0 | 37 | 9.41 | 69.26 | 7 | 0 | 93.68 | 12.91 | 0 | 920 | 58 | 7 | 319 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 16. Over 10 seasons: 308.9 claims and 101.5 trades a season; 56.67 % of acquisitions worse than the read (mean read minus truth 0.61).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 100 | 7.2 | 2.16 | 936 | 48.72 | -0.34 |
| middle | 105 | 8.93 | 3.09 | 1262 | 54.6 | 0.43 |
| aggressive | 68 | 13.6 | 4.41 | 1225 | 62.61 | 1.33 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 33 | 0 | 1 | 36 | 0 | 1 | 7 | 0 | 0, 0 |
| 2028 | 86 | 5 | 5 | 36 | 0 | 1 | 11 | 0 | 0, 0 |
| 2029 | 53 | 5 | 2 | 36 | 0 | 3 | 8 | 0 | 0, 0 |
| 2030 | 57 | 5 | 1 | 36 | 1 | 5 | 23 | 6 | 0, 0 |
| 2031 | 57 | 7 | 1 | 36 | 0 | 4 | 13 | 2 | 1, 0 |
| 2032 | 73 | 1 | 3 | 36 | 0 | 4 | 8 | 3 | 0, 0 |
| 2033 | 77 | 5 | 4 | 36 | 0 | 5 | 12 | 1 | 0, 0 |
| 2034 | 53 | 3 | 4 | 36 | 1 | 2 | 6 | 1 | 0, 0 |
| 2035 | 61 | 0 | 4 | 36 | 0 | 4 | 5 | 3 | 1, 0 |
| 2036 | 55 | 6 | 3 | 36 | 0 | 7 | 11 | 8 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 141 | 8.32 | 6.29 | 1.36 | 3 | 7.3 | 85.2 / 28.4 |
| DL | 305 | 8.62 | 7.69 | 0.6 | 3.65 | 8.27 | 84.6 / 30 |
| Edge | 89 | 15.43 | 12.02 | 1.97 | 6.86 | 12.58 | 88.2 / 28.6 |
| FB | 70 | 0.72 | 0.68 | 0.39 | 0.63 | 0.62 | 77 / 29.6 |
| K | 72 | 1.93 | 1.66 | 0.62 | 1.3 | 1.61 | 85.4 / 32.8 |
| LB | 155 | 3.16 | 2.51 | 0.53 | 1.18 | 2.93 | 77.8 / 28.6 |
| LS | 64 | 0.58 | 0.55 | 0.39 | 0.52 | 0.38 | 74.8 / 31.4 |
| OL | 272 | 7.54 | 6.87 | 1.17 | 2.9 | 7.89 | 88.4 / 31.6 |
| P | 68 | 1.14 | 0.99 | 0.58 | 0.8 | 0.98 | 84.4 / 33.8 |
| QB | 79 | 12.54 | 9.23 | 1.56 | 5.78 | 11.37 | 81.6 / 29.2 |
| RB | 40 | 3.13 | 2.22 | 0.54 | 1.98 | 3.12 | 78.4 / 27 |
| S | 121 | 5.7 | 4.39 | 1.03 | 2.29 | 5.94 | 86 / 28 |
| TE | 104 | 4.01 | 2.93 | 0.61 | 1.58 | 4.23 | 84.6 / 31.4 |
| WR | 171 | 10.33 | 7.95 | 1.33 | 3.53 | 9.83 | 86 / 28.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 14 | 13 |
| 2029 | 15 | 12 | 21 |
| 2030 | 13 | 8 | 10 |
| 2031 | 14 | 12 | 24 |
| 2032 | 15 | 12 | 10 |
| 2033 | 17 | 10 | 13 |
| 2034 | 16 | 6 | 11 |
| 2035 | 7 | 5 | 20 |
| 2036 | 8 | 0 | 14 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 213 | 9.15 | 65 | 141 | 0 | 0 | 0 | 0 | 7 |
| 2029 | 194 | 5.95 | 49 | 120 | 2 | 0 | 0 | 1 | 22 |
| 2030 | 158 | 5.5 | 38 | 112 | 1 | 1 | 0 | 1 | 5 |
| 2031 | 154 | 11.69 | 35 | 108 | 1 | 1 | 0 | 0 | 9 |
| 2032 | 120 | 12.78 | 22 | 85 | 1 | 1 | 1 | 1 | 9 |
| 2033 | 150 | 4.59 | 25 | 101 | 2 | 1 | 0 | 1 | 20 |
| 2034 | 134 | 7.14 | 20 | 105 | 0 | 0 | 1 | 1 | 7 |
| 2035 | 160 | 8.81 | 20 | 126 | 1 | 0 | 0 | 0 | 13 |
| 2036 | 179 | 0.59 | 37 | 138 | 0 | 1 | 0 | 2 | 1 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.17 | 0.42 | 0.74 | 0 | -0.24 | -0.04 | 0.31 | 10.6 | 5.91 | -5.2 | -12.33 | 0 | 0 (0) |
| 2029 | -0.23 | 0.48 | 0.82 | 0 | -0.25 | -0.04 | -0.03 | 10.98 | 4.58 | -3.25 | -13.52 | 0 | 0 (0) |
| 2030 | 0.1 | 0.51 | 0.85 | 0 | -0.21 | -0.03 | -0.06 | 10.72 | 5.22 | -3.36 | -13.56 | 0 | 0 (0) |
| 2031 | 0.25 | 0.48 | 0.83 | 0 | -0.21 | -0.02 | 0.05 | 10.31 | 5.42 | -3.15 | -13.47 | 0 | 0 (0) |
| 2032 | 0.13 | 0.48 | 0.82 | 0 | -0.24 | -0.03 | 0.03 | 9.48 | 5.54 | -2.71 | -13.25 | 0 | 0 (0) |
| 2033 | -0.14 | 0.44 | 0.78 | 0 | -0.25 | -0.03 | -0.02 | 10.08 | 6.14 | -3.12 | -14.17 | 0 | 0 (0) |
| 2034 | -0.06 | 0.41 | 0.75 | 0 | -0.26 | -0.03 | -0.02 | 11.04 | 6.05 | -3.57 | -14.42 | 0 | 0 (0) |
| 2035 | -0.05 | 0.41 | 0.75 | 0 | -0.28 | -0.03 | 0.02 | 12.2 | 5.3 | -3.58 | -14.82 | 0 | 0 (0) |
| 2036 | -0.22 | 0.43 | 0.81 | 0 | -0.3 | -0.04 | -0 | 10.75 | 5.57 | -3.27 | -14.17 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.48 |
| DL | 26.43 |
| Edge | 26.11 |
| FB | 25.79 |
| K | 26.66 |
| LB | 25.17 |
| LS | 27.32 |
| OL | 26.99 |
| P | 26.95 |
| QB | 29.36 |
| RB | 25.65 |
| S | 26.46 |
| ST | 26.95 |
| TE | 27.49 |
| WR | 26.71 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 41 | 3.56 | 1.4 |
| DL | 70 | 6.19 | 0.71 |
| Edge | 25 | 4.47 | 1.93 |
| FB | 21 | 0.62 | 0.41 |
| K | 16 | 1.63 | 0.7 |
| LB | 37 | 1.2 | 0.53 |
| LS | 9 | 0.53 | 0.48 |
| OL | 61 | 5.77 | 0.89 |
| P | 4 | 0.6 | 0.58 |
| QB | 22 | 9.51 | 1.37 |
| RB | 17 | 2.14 | 0.56 |
| S | 36 | 3.11 | 1.06 |
| TE | 34 | 1.56 | 0.4 |
| WR | 52 | 5.32 | 1.36 |
