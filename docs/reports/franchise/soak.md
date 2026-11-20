# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.34 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.20 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.44 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.33 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.80 | 1-2.5 | ok |
| ages | Oldest active | 39.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.20 | 1-4 | **watch** |
| ages | RB mean age | 25.22 | 25-25.8 | ok |
| ages | LS mean age | 30.41 | 30-31.5 | ok |
| ages | Rookies and first-year players per team | 10.06 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.87 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=76) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=41) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=64) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=79) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=25) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=77) | 25.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=70) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=54) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=74) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.20 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 83.76 | 88-99 | **watch** |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.57 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 61.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.40 | 2-6 | ok |
| churn | All trades a year | 101.20 | 85-110 | ok |
| churn | Free-agent signings a year | 659.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.40 | 2-6 | **watch** |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.91 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.18 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.96 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.40 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.52 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.14 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.72 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.46 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.93 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.91 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.70 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.02 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.93 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.68 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.34 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 49.97 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 102.34 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 149.61 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 82.08 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 84.85 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 36.95 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 55.14 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.29 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 71.26 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.57 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.16 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.38 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 86.56 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.33 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.95 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.08 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.46 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.90 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.80 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 61.90 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.70 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.19 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -0.06 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | -0.06 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.01 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 66.40 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.00 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.82 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.33 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.83 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.09 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.26 | 1.2-1.5 | ok |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.57 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.62 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.27 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.91 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 301.80 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 54.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.62 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.99 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.57 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 13.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 19.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.40 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.18 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 25.81 | 27.17 | 18.16 | 4.01 | 1 | 40 | 15.69 | 68.86 | 15 | 0 | 92.74 | 9.56 | 0 | 0 | 45 | 2 | 0 (0, 0) |
| 2028 | 25.65 | 26.73 | 15.21 | 4.01 | 0 | 38 | 10.47 | 69.11 | 15 | 0 | 91.01 | 9.56 | 0 | 612 | 85 | 0 | 427 (32, 10) |
| 2029 | 25.72 | 26.69 | 14.5 | 3.77 | 0 | 37 | 10.72 | 69.19 | 17 | 0 | 87.95 | 9.62 | 0 | 664 | 78 | 1 | 262 (29, 6) |
| 2030 | 25.93 | 26.75 | 14.56 | 4.72 | 0 | 38 | 10.34 | 69.53 | 16 | 0 | 84.65 | 10.24 | 0 | 589 | 79 | 2 | 275 (27, 4) |
| 2031 | 26.05 | 26.86 | 13.03 | 4.3 | 0 | 39 | 9.69 | 69.59 | 13 | 0 | 84.65 | 9.49 | 0 | 647 | 54 | 4 | 340 (26, 3) |
| 2032 | 26.28 | 27.09 | 12.38 | 4.19 | 0 | 39 | 8.5 | 69.88 | 9 | 0 | 84.89 | 10.24 | 0 | 659 | 71 | 4 | 330 (27, 3) |
| 2033 | 26.32 | 27.13 | 10.73 | 3.71 | 0 | 39 | 10.13 | 69.54 | 5 | 0 | 85.88 | 11.54 | 0 | 685 | 71 | 7 | 328 (27, 3) |
| 2034 | 26.33 | 27.15 | 11.27 | 3.26 | 0 | 39 | 10.44 | 69.46 | 10 | 1 | 84.37 | 11.67 | 0 | 637 | 75 | 11 | 324 (27, 3) |
| 2035 | 26.37 | 27.27 | 12.85 | 2.83 | 0 | 39 | 10.88 | 69.36 | 12 | 0 | 83.11 | 9.87 | 0 | 651 | 55 | 7 | 366 (27, 3) |
| 2036 | 26.41 | 27.36 | 14.98 | 2.65 | 1 | 40 | 10.34 | 69.07 | 12 | 0 | 80.57 | 9.51 | 0 | 664 | 54 | 3 | 342 (28, 3) |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions |
|---|---|---|---|---|---|---|---|
| 2027 | 43 | 0 | 2 | 36 | 0 | 2 | 6 |
| 2028 | 79 | 17 | 6 | 36 | 0 | 0 | 9 |
| 2029 | 75 | 10 | 3 | 36 | 0 | 1 | 6 |
| 2030 | 77 | 10 | 2 | 36 | 0 | 2 | 29 |
| 2031 | 50 | 16 | 4 | 36 | 0 | 4 | 15 |
| 2032 | 66 | 15 | 5 | 36 | 0 | 4 | 9 |
| 2033 | 68 | 15 | 3 | 36 | 0 | 7 | 12 |
| 2034 | 70 | 15 | 5 | 36 | 0 | 11 | 5 |
| 2035 | 53 | 6 | 2 | 36 | 0 | 7 | 7 |
| 2036 | 52 | 10 | 2 | 36 | 0 | 3 | 12 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 146 | 6.14 | 5.21 | 1.31 | 2.89 | 6.86 | 85 / 28.4 |
| DL | 270 | 7.89 | 6.96 | 1.49 | 3.88 | 7.78 | 84.8 / 29.8 |
| Edge | 113 | 7.61 | 6.49 | 2.24 | 4.74 | 8.17 | 82 / 29.4 |
| FB | 96 | 0.64 | 0.58 | 0.37 | 0.51 | 0.65 | 78.8 / 30 |
| K | 79 | 1.17 | 0.95 | 0.33 | 0.63 | 1.23 | 81 / 31.6 |
| LB | 225 | 2.24 | 1.98 | 0.47 | 1.1 | 2.55 | 77.4 / 30.2 |
| LS | 49 | 0.49 | 0.46 | 0.37 | 0.44 | 0.38 | 76 / 31.8 |
| OL | 300 | 6.17 | 5.21 | 1.16 | 2.8 | 7.82 | 88.8 / 31 |
| P | 104 | 0.81 | 0.76 | 0.34 | 0.59 | 0.93 | 84 / 33.8 |
| QB | 147 | 14.72 | 11.63 | 1.85 | 5.92 | 15.48 | 88 / 32.8 |
| RB | 77 | 3.1 | 2.45 | 0.66 | 1.55 | 3.65 | 81 / 27.2 |
| S | 125 | 5.49 | 4.44 | 0.95 | 2.14 | 5.9 | 86.8 / 29.2 |
| TE | 114 | 3.14 | 2.62 | 0.69 | 1.69 | 3.74 | 84 / 31.2 |
| WR | 141 | 8.31 | 6.87 | 1.98 | 4.48 | 9.23 | 86.2 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 15 | 13 |
| 2029 | 16 | 12 | 23 |
| 2030 | 15 | 7 | 7 |
| 2031 | 15 | 8 | 25 |
| 2032 | 16 | 10 | 18 |
| 2033 | 14 | 8 | 11 |
| 2034 | 9 | 6 | 12 |
| 2035 | 8 | 4 | 15 |
| 2036 | 9 | 1 | 19 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 183 | 5.35 | 57 | 110 | 15 | 0 | 1 | 0 | 0 |
| 2029 | 185 | 5.38 | 31 | 122 | 7 | 0 | 0 | 0 | 25 |
| 2030 | 157 | 5.63 | 19 | 108 | 3 | 0 | 0 | 0 | 27 |
| 2031 | 153 | 2.37 | 21 | 110 | 4 | 0 | 1 | 2 | 15 |
| 2032 | 146 | 16.01 | 19 | 84 | 1 | 1 | 3 | 4 | 34 |
| 2033 | 145 | 0 | 17 | 101 | 9 | 0 | 1 | 1 | 16 |
| 2034 | 142 | 0.42 | 11 | 78 | 5 | 1 | 7 | 5 | 35 |
| 2035 | 134 | 0 | 21 | 77 | 10 | 0 | 0 | 0 | 26 |
| 2036 | 175 | 1.08 | 21 | 120 | 9 | 0 | 1 | 0 | 24 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.25 | 0.46 | 0.8 | 0 | -0.26 | -0.04 | 0.35 | 11.87 | 3.21 | -3.97 | -12.15 | 0 | 0 (0) |
| 2029 | 0.07 | 0.5 | 0.86 | 0 | -0.22 | -0.04 | 0.02 | 12.1 | 2.48 | -2.96 | -12.66 | 0 | 0 (0) |
| 2030 | 0.34 | 0.52 | 0.87 | 0 | -0.25 | -0.04 | -0.06 | 11.84 | 3.36 | -3.01 | -12.89 | 0 | 0 (0) |
| 2031 | 0.06 | 0.49 | 0.84 | 0 | -0.23 | -0.03 | 0.07 | 10.98 | 4.75 | -3.19 | -13.63 | 0 | 0 (0) |
| 2032 | 0.29 | 0.51 | 0.84 | 0 | -0.26 | -0.04 | 0.05 | 9.67 | 5.18 | -3.17 | -12.49 | 0 | 0 (0) |
| 2033 | -0.35 | 0.46 | 0.79 | 0 | -0.26 | -0.05 | -0.01 | 11.52 | 4.55 | -3.85 | -13.5 | 0 | 0 (0) |
| 2034 | -0.08 | 0.44 | 0.76 | 0 | -0.25 | -0.03 | -0.01 | 12.05 | 5.58 | -3.87 | -15.16 | 0.41 | 0 (0) |
| 2035 | -0.1 | 0.45 | 0.78 | 0 | -0.27 | -0.03 | 0.02 | 12.43 | 4.45 | -3.32 | -14.19 | -0.41 | 0 (0) |
| 2036 | -0.29 | 0.44 | 0.82 | 0 | -0.3 | -0.04 | 0.02 | 11.66 | 4.77 | -3.73 | -13.92 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.62 |
| DL | 26.61 |
| Edge | 25.8 |
| FB | 26 |
| K | 27.41 |
| LB | 25.67 |
| LS | 29.34 |
| OL | 26.54 |
| P | 29.02 |
| QB | 28.21 |
| RB | 25.33 |
| S | 26.01 |
| ST | 28.62 |
| TE | 26.77 |
| WR | 26.53 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 32 | 4.22 | 1.4 |
| DL | 62 | 6.84 | 1.68 |
| Edge | 23 | 5.55 | 1.5 |
| FB | 21 | 0.53 | 0.45 |
| K | 18 | 0.8 | 0.33 |
| LB | 51 | 1.39 | 0.47 |
| LS | 13 | 0.45 | 0.39 |
| OL | 61 | 4.08 | 1.24 |
| P | 13 | 0.5 | 0.37 |
| QB | 28 | 10.7 | 0.42 |
| RB | 11 | 2.25 | 0.78 |
| S | 22 | 4.88 | 1.42 |
| TE | 31 | 2.14 | 0.86 |
| WR | 30 | 5.14 | 2.25 |
