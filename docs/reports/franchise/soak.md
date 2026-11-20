# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.34 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.19 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.37 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.30 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.68 | 1-2.5 | ok |
| ages | Oldest active | 40.40 | 40-43 | ok |
| ages | Players aged 40+ | 1.00 | 1-4 | ok |
| ages | RB mean age | 25.27 | 25-25.8 | ok |
| ages | LS mean age | 30.79 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 10.01 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.87 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=77) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=58) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=42) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=74) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=73) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=61) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=56) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=77) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.20 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 84.79 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 13.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.52 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 66.20 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 107.20 | 85-110 | ok |
| churn | Free-agent signings a year | 646.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.80 | 2-6 | ok |
| owner | GMs fired a year | 3.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.25 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.48 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.00 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.96 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.28 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.66 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.40 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.66 | 0.65-0.95 | ok |
| wear | OL peak wear, full-time starters | 0.60 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.70 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.32 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.79 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.79 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.22 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 43.14 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.92 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.89 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.28 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 27.84 | 35-65 | **watch** |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 23.81 | 90-150 | **FAIL** |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 81.57 | 105-175 | **watch** |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 250.77 | 50-110 | **FAIL** |
| fog | Round-1 prospects' football % at the draft (about 80) | 74.23 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 16.81 | 30-52 | **watch** |
| fog | Round-1 prospects' character % at the draft (about 50) | 51.38 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.76 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 58.58 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.20 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 99.82 | 80-97 | **watch** |
| fog | Wrong notes, share of notes found (%; about 3) | 1.50 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 40.50 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 96.57 | 60-90 | **watch** |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.98 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.24 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.04 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.54 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 67.95 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 81.70 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.00 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 0.37 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.19 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.53 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.60 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 66.40 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 69.55 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.79 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.29 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.56 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.01 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.96 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.79 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.73 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.03 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.12 | 1.1-1.4 | ok |
| injuries | Players still owed injury points at week 1 | 301.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 49.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.93 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 12.13 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.49 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 3.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 13.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 12.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.43 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.16 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.83 | 27.13 | 18.16 | 4.19 | 1 | 40 | 15.63 | 68.9 | 15 | 0 | 92.58 | 9.22 | 0 | 0 | 46 | 2 | 0 (0, 0) |
| 2028 | 25.67 | 26.73 | 15.68 | 4.07 | 0 | 38 | 10.22 | 69.08 | 14 | 0 | 91.43 | 10.89 | 0 | 642 | 96 | 0 | 411 (32, 10) |
| 2029 | 25.66 | 26.64 | 14.33 | 3.83 | 0 | 38 | 11.16 | 69.12 | 14 | 0 | 87.53 | 9.69 | 0 | 671 | 58 | 1 | 246 (29, 7) |
| 2030 | 25.9 | 26.75 | 13.92 | 4.66 | 0 | 38 | 9.81 | 69.6 | 14 | 0 | 85.04 | 9.4 | 0 | 643 | 65 | 3 | 306 (26, 3) |
| 2031 | 26.02 | 26.83 | 12.85 | 4.07 | 0 | 39 | 9.78 | 69.7 | 12 | 0 | 84.34 | 9.18 | 0 | 657 | 56 | 2 | 322 (26, 3) |
| 2032 | 26.23 | 27.07 | 12.27 | 4.19 | 1 | 40 | 8.88 | 69.81 | 10 | 1 | 85.63 | 9.43 | 0 | 641 | 76 | 4 | 341 (27, 3) |
| 2033 | 26.39 | 27.15 | 11.08 | 3.95 | 1 | 41 | 9.59 | 69.81 | 8 | 0 | 86.17 | 10.49 | 0 | 675 | 79 | 7 | 328 (27, 3) |
| 2034 | 26.34 | 27.16 | 10.67 | 2.95 | 2 | 42 | 10.44 | 69.45 | 12 | 0 | 85.71 | 11.61 | 0 | 632 | 75 | 7 | 350 (27, 3) |
| 2035 | 26.36 | 27.3 | 12.62 | 2.83 | 0 | 39 | 11.13 | 69.42 | 8 | 0 | 82.99 | 11.72 | 0 | 654 | 64 | 6 | 345 (28, 3) |
| 2036 | 26.38 | 27.27 | 15.21 | 2.59 | 1 | 40 | 10.03 | 69.2 | 7 | 0 | 83.43 | 9.33 | 0 | 630 | 62 | 5 | 348 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 44 | 0 | 2 | 36 | 0 | 2 | 8 |
| 2028 | 89 | 17 | 7 | 36 | 0 | 0 | 9 |
| 2029 | 56 | 13 | 2 | 36 | 0 | 1 | 6 |
| 2030 | 63 | 12 | 2 | 36 | 0 | 3 | 20 |
| 2031 | 53 | 0 | 3 | 36 | 0 | 2 | 12 |
| 2032 | 69 | 10 | 7 | 36 | 0 | 4 | 8 |
| 2033 | 75 | 7 | 4 | 36 | 0 | 7 | 11 |
| 2034 | 70 | 9 | 5 | 36 | 0 | 7 | 4 |
| 2035 | 61 | 6 | 3 | 36 | 0 | 6 | 6 |
| 2036 | 56 | 6 | 6 | 36 | 0 | 5 | 9 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 110 | 5.85 | 4.67 | 1.26 | 3.12 | 6.45 | 84.2 / 28 |
| DL | 249 | 8.9 | 7.61 | 1.5 | 4.07 | 8.74 | 87.4 / 29.2 |
| Edge | 106 | 8.83 | 7.12 | 2.15 | 4.78 | 9.32 | 83.6 / 29.2 |
| FB | 81 | 0.6 | 0.57 | 0.38 | 0.52 | 0.59 | 76.6 / 28.4 |
| K | 77 | 1.36 | 1.22 | 0.34 | 0.91 | 1.44 | 83.8 / 33.4 |
| LB | 239 | 2.6 | 2.27 | 0.47 | 1.19 | 3.19 | 79.8 / 29.8 |
| LS | 43 | 0.48 | 0.45 | 0.37 | 0.44 | 0.38 | 76 / 31.6 |
| OL | 299 | 6.54 | 5.74 | 1.25 | 3.38 | 8.24 | 89.6 / 30.2 |
| P | 107 | 0.81 | 0.74 | 0.33 | 0.55 | 0.88 | 83.2 / 33.6 |
| QB | 128 | 12.52 | 10.25 | 0.75 | 6.7 | 13.8 | 85.8 / 30 |
| RB | 62 | 3.63 | 2.98 | 0.89 | 2.32 | 3.91 | 82 / 26.6 |
| S | 121 | 4.04 | 3.28 | 1.06 | 2.22 | 4.36 | 81.8 / 29.4 |
| TE | 114 | 2.86 | 2.62 | 0.8 | 2.11 | 3.52 | 82.8 / 31.6 |
| WR | 142 | 9.18 | 7.9 | 2.09 | 4.66 | 9.78 | 86.8 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 9 | 14 | 16 |
| 2029 | 13 | 10 | 24 |
| 2030 | 13 | 3 | 10 |
| 2031 | 15 | 8 | 22 |
| 2032 | 12 | 9 | 16 |
| 2033 | 13 | 6 | 18 |
| 2034 | 11 | 2 | 12 |
| 2035 | 9 | 2 | 26 |
| 2036 | 4 | 3 | 13 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 190 | 5.51 | 44 | 145 | 0 | 0 | 0 | 0 | 1 |
| 2029 | 180 | 10.54 | 26 | 120 | 9 | 0 | 0 | 1 | 24 |
| 2030 | 173 | 2.75 | 19 | 127 | 5 | 1 | 0 | 0 | 21 |
| 2031 | 151 | 3.78 | 25 | 112 | 2 | 0 | 3 | 0 | 9 |
| 2032 | 144 | 0 | 20 | 82 | 2 | 6 | 2 | 3 | 29 |
| 2033 | 153 | 0 | 14 | 98 | 3 | 2 | 2 | 2 | 32 |
| 2034 | 135 | 1.86 | 11 | 82 | 8 | 0 | 3 | 1 | 30 |
| 2035 | 141 | 13.2 | 21 | 85 | 8 | 0 | 0 | 1 | 26 |
| 2036 | 162 | 17.71 | 29 | 116 | 1 | 0 | 0 | 0 | 16 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.18 | 0.46 | 0.81 | 0 | -0.26 | -0.04 | 0.33 | 11.6 | 3.04 | -4.19 | -11.56 | 0 | 0 (0) |
| 2029 | 0.04 | 0.5 | 0.86 | 0 | -0.22 | -0.03 | 0 | 12.59 | 2.85 | -2.66 | -13.84 | 0 | 0 (0) |
| 2030 | 0.48 | 0.52 | 0.88 | 0 | -0.23 | -0.03 | -0.03 | 11.28 | 3.53 | -2.73 | -12.71 | 0 | 0 (0) |
| 2031 | 0.1 | 0.51 | 0.85 | 0 | -0.22 | -0.02 | 0.07 | 11.16 | 4.01 | -3.31 | -12.95 | 0 | 0 (0) |
| 2032 | 0.12 | 0.52 | 0.83 | 0 | -0.25 | -0.04 | 0.05 | 10.03 | 4.75 | -2.48 | -13.34 | 0.04 | 0 (0) |
| 2033 | -0 | 0.47 | 0.8 | 0 | -0.27 | -0.05 | -0.03 | 10.91 | 4.75 | -2.91 | -13.65 | -0.04 | 0 (0) |
| 2034 | -0.36 | 0.44 | 0.77 | 0 | -0.25 | -0.03 | -0.01 | 11.97 | 4.85 | -3.61 | -14.49 | 0 | 0 (0) |
| 2035 | -0.02 | 0.45 | 0.79 | 0 | -0.28 | -0.03 | -0.01 | 12.76 | 4.37 | -4.27 | -13.79 | 0 | 0 (0) |
| 2036 | -0.22 | 0.47 | 0.84 | 0 | -0.3 | -0.05 | 0.04 | 11.29 | 4.13 | -3.08 | -13.55 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.71 |
| DL | 26.59 |
| Edge | 25.89 |
| FB | 26 |
| K | 27.94 |
| LB | 25.62 |
| LS | 29.89 |
| OL | 26.53 |
| P | 27.84 |
| QB | 28.1 |
| RB | 25.34 |
| S | 25.97 |
| ST | 28.42 |
| TE | 26.72 |
| WR | 26.5 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 29 | 3.47 | 1.32 |
| DL | 52 | 7.01 | 1.59 |
| Edge | 16 | 5.67 | 1.92 |
| FB | 15 | 0.51 | 0.45 |
| K | 20 | 0.82 | 0.34 |
| LB | 57 | 1.59 | 0.41 |
| LS | 9 | 0.43 | 0.4 |
| OL | 55 | 4.28 | 1.44 |
| P | 18 | 0.52 | 0.33 |
| QB | 34 | 9.45 | 0.32 |
| RB | 13 | 1.71 | 0.74 |
| S | 37 | 3.28 | 1.19 |
| TE | 25 | 2.16 | 0.96 |
| WR | 24 | 6.16 | 2.79 |
