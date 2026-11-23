# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.30 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.87 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.57 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.53 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.12 | 1-2.5 | ok |
| ages | Oldest active | 37.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.48 | 25-25.8 | ok |
| ages | LS mean age | 29.04 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.98 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.82 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=98) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=67) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=51) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=63) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=83) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=27) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=76) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=61) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=66) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=84) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.51 | 88-99 | ok |
| cap | Restructures per team a season | 0.26 | 0.3-3 | **watch** |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 75.79 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 72.80 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 49.51 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 6.60 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.60 | 3-30 | ok |
| contracts | Escalators earned a season | 14.40 | 1-60 | ok |
| contracts | Role terms broken a season | 9.20 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 1.33 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.88 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.40 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 3.20 | 1-40 | ok |
| contracts | No-trade clauses in force | 13.00 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 44.89 | 50-85 | **watch** |
| grades | Signing grades A (%) | 51.01 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 4.10 | 2-25 | ok |
| grades | Media right at signing (within two steps of the final grade, %) | 28.25 | 45-70 | **watch** |
| grades | Big deals ending C+ or worse (%) | 89.90 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | -0.97 | 0-40 | **watch** |
| grades | GM records spread (sd of mean final step) | 0.66 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.01 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.20 | 0-0 | **watch** |
| agents | Stars (82+) at the big agencies (%) | 70.79 | 50-90 | ok |
| agents | Clients per agent, most | 74.60 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.36 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.28 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.14 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.49 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 83.80 | 50-90 | ok |
| agents | Close agents per team | 0.00 | 0.2-6 | **watch** |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 3.03 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 83.33 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 41.87 | 5-60 | ok |
| gm | GMs labelled Balanced (%) | 44.38 | 10-30 | **watch** |
| gm | The most common label (% of GMs) | 20.00 | 5-25 | ok |
| gm | GMs whose labels changed a season | 0.00 | 0.5-6 | **watch** |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.07 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 20.00 | 50-100 | **watch** |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.88 | 0-0.95 | ok |
| fa | Visits declined (%) | 18.40 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.33 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 52.60 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 3.80 | 2-6 | ok |
| churn | All trades a year | 92.40 | 85-110 | ok |
| churn | Free-agent signings a year | 1045.60 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.40 | 2-6 | ok |
| owner | GMs fired a year | 5.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.70 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.70 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.81 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.32 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 79.10 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.46 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | ok |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.74 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.26 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.91 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.89 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.40 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 46.26 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 0.60 | 1-8 | **watch** |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.75 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.71 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.32 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.66 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 90.93 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.71 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.71 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.55 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.67 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.58 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.66 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.52 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.24 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.53 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 84.94 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.23 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.74 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.66 | 0.35-0.65 | **watch** |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 2.96 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.61 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.20 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 4.40 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 8.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 Edge reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.46 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 17.60 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 12.24 | 15-1e+18 | **watch** |
| ai | Trades a season: aggressive fifth minus cautious fifth | -0.19 | 0.3-1e+18 | **watch** |
| league | Deadline-day trades | 9.80 | 6-10 | ok |
| league | AI in-season signings and claims per team a season | 13.13 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.45 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.50 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 4.00 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 253.70 | 180-280 | ok |
| fog | Trades a season (about 90) | 93.60 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 47.99 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 4.34 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 11.10 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -20.03 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 58.44 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.22 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.03 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.75 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.85 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.15 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.10 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.19 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.82 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.34 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.65 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 71.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.52 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.58 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.06 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.76 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.15 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.86 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.78 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.68 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.22 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.12 | 1.1-1.4 | ok |
| injuries | Players still owed injury points at week 1 | 300.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 53.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.74 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.62 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.99 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 3.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 10.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 6.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.06 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.25 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.05 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.34 | 27.46 | 21.82 | 6.31 | 1 | 40 | 13.34 | 69.09 | 15 | 0 | 94.33 | 8 | 0 | 16 | 46 | 0 | 0 (0, 0) |
| 2028 | 25.8 | 26.72 | 15.57 | 3.83 | 0 | 37 | 9.63 | 69.05 | 16 | 0 | 94.54 | 10.39 | 0 | 798 | 70 | 6 | 391 (32, 10) |
| 2029 | 25.76 | 26.55 | 13.56 | 2.89 | 0 | 36 | 9.91 | 69.04 | 16 | 0 | 93.67 | 11.2 | 0 | 938 | 55 | 6 | 219 (29, 7) |
| 2030 | 25.87 | 26.66 | 12.85 | 3.07 | 0 | 38 | 10.09 | 69.19 | 18 | 0 | 91.31 | 10.22 | 0 | 976 | 50 | 4 | 279 (27, 4) |
| 2031 | 25.97 | 26.59 | 11.32 | 3.24 | 0 | 39 | 9.94 | 69.04 | 12 | 0 | 90.92 | 11.99 | 0 | 1025 | 51 | 4 | 318 (27, 3) |
| 2032 | 26.14 | 26.76 | 10.08 | 3.24 | 0 | 38 | 9.19 | 69.06 | 11 | 0 | 91.26 | 15.31 | 0 | 926 | 58 | 7 | 316 (27, 3) |
| 2033 | 26.25 | 26.81 | 8.84 | 2.59 | 0 | 38 | 9.53 | 69.08 | 8 | 0 | 89.5 | 13.54 | 0 | 1015 | 63 | 5 | 328 (27, 3) |
| 2034 | 26.34 | 26.91 | 11.08 | 2.48 | 0 | 38 | 10.5 | 69.13 | 10 | 0 | 88.71 | 11.4 | 0 | 1038 | 53 | 8 | 328 (27, 3) |
| 2035 | 26.33 | 26.92 | 12.21 | 2.18 | 0 | 38 | 11 | 69.08 | 10 | 0 | 89.91 | 11.39 | 0 | 1070 | 56 | 2 | 373 (28, 3) |
| 2036 | 26.42 | 26.95 | 15.63 | 2.18 | 0 | 37 | 9.69 | 68.82 | 9 | 0 | 88.15 | 10 | 0 | 1179 | 52 | 5 | 347 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 8-11, aggressive >= 13. Over 10 seasons: 253.7 claims and 93.6 trades a season; 47.99 % of acquisitions worse than the read (mean read minus truth -0.24).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 91 | 6.69 | 2.36 | 824 | 41.63 | -0.9 |
| middle | 128 | 7.61 | 2.52 | 1297 | 49.34 | -0.08 |
| aggressive | 67 | 9.45 | 3.94 | 897 | 52.73 | 0.17 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 45 | 0 | 1 | 36 | 0 | 0 | 6 | 0 | 0, 0 |
| 2028 | 65 | 7 | 5 | 36 | 0 | 6 | 8 | 1 | 0, 0 |
| 2029 | 53 | 9 | 2 | 36 | 0 | 6 | 7 | 7 | 0, 0 |
| 2030 | 49 | 13 | 1 | 36 | 0 | 4 | 20 | 15 | 0, 0 |
| 2031 | 49 | 12 | 2 | 36 | 1 | 3 | 10 | 10 | 1, 0 |
| 2032 | 54 | 10 | 4 | 36 | 1 | 6 | 6 | 6 | 0, 0 |
| 2033 | 61 | 18 | 2 | 36 | 0 | 5 | 8 | 12 | 0, 0 |
| 2034 | 50 | 8 | 3 | 36 | 0 | 8 | 6 | 7 | 0, 0 |
| 2035 | 51 | 15 | 5 | 36 | 0 | 2 | 5 | 12 | 0, 0 |
| 2036 | 47 | 8 | 5 | 36 | 0 | 5 | 8 | 8 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 101 | 7.6 | 6.41 | 2 | 3.9 | 6.18 | 82.2 / 28 |
| DL | 214 | 10.66 | 9.1 | 2.1 | 4.64 | 9.02 | 86.4 / 29.2 |
| Edge | 75 | 7.75 | 5.94 | 2.73 | 4.07 | 7.74 | 79.8 / 28.4 |
| FB | 28 | 0.79 | 0.72 | 0.46 | 0.73 | 0.66 | 78.4 / 28.8 |
| K | 34 | 1.8 | 1.53 | 0.62 | 1.42 | 1.57 | 84 / 31.8 |
| LB | 93 | 4.06 | 3.41 | 0.89 | 2.61 | 3.73 | 80.6 / 27.2 |
| LS | 38 | 0.6 | 0.57 | 0.38 | 0.55 | 0.39 | 75 / 30.6 |
| OL | 264 | 6.94 | 6.09 | 1.52 | 3.22 | 6.82 | 85.2 / 28.8 |
| P | 61 | 1.12 | 1.05 | 0.69 | 1 | 1 | 84.2 / 35 |
| QB | 68 | 5.26 | 4.92 | 2.6 | 4.58 | 6.62 | 74.6 / 30.6 |
| RB | 29 | 3.39 | 2.47 | 0.78 | 2.46 | 3.71 | 79.8 / 27.2 |
| S | 107 | 3.59 | 2.83 | 1.29 | 1.93 | 3.29 | 76.8 / 28.6 |
| TE | 76 | 3.85 | 3.32 | 0.87 | 2.2 | 3.84 | 82.6 / 30.4 |
| WR | 124 | 10.16 | 8.6 | 1.79 | 4.18 | 8.92 | 83.6 / 28 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 9 | 13 | 19 |
| 2029 | 8 | 14 | 22 |
| 2030 | 8 | 8 | 16 |
| 2031 | 11 | 12 | 26 |
| 2032 | 10 | 12 | 26 |
| 2033 | 6 | 11 | 26 |
| 2034 | 8 | 9 | 17 |
| 2035 | 6 | 14 | 18 |
| 2036 | 5 | 13 | 14 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 222 | 13.59 | 49 | 166 | 0 | 0 | 2 | 0 | 5 |
| 2029 | 188 | 0 | 19 | 128 | 1 | 0 | 2 | 2 | 36 |
| 2030 | 161 | 7.16 | 31 | 115 | 1 | 3 | 2 | 2 | 7 |
| 2031 | 153 | 8.66 | 14 | 105 | 2 | 7 | 1 | 1 | 23 |
| 2032 | 146 | 0 | 19 | 60 | 0 | 19 | 1 | 4 | 43 |
| 2033 | 138 | 4.94 | 14 | 67 | 0 | 13 | 8 | 5 | 31 |
| 2034 | 156 | 4.53 | 11 | 99 | 5 | 10 | 1 | 2 | 28 |
| 2035 | 171 | 24.7 | 14 | 107 | 5 | 6 | 0 | 2 | 37 |
| 2036 | 183 | 9.32 | 18 | 150 | 1 | 1 | 1 | 2 | 10 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | -0.04 | 0.42 | 0.73 | 0 | -0.25 | -0.04 | 0.31 | 11.08 | 6.46 | -4.53 | -14.22 | 0 | 0 (0) |
| 2029 | -0.01 | 0.47 | 0.8 | 0 | -0.22 | -0.03 | -0.03 | 11.32 | 4.95 | -2.91 | -14.36 | 0 | 0 (0) |
| 2030 | 0.15 | 0.48 | 0.82 | 0 | -0.21 | -0.02 | -0.05 | 11.64 | 5.3 | -3 | -14.8 | 0 | 0 (0) |
| 2031 | -0.15 | 0.47 | 0.8 | 0 | -0.2 | -0.02 | 0.02 | 11.27 | 6.05 | -3.13 | -15.41 | 0 | 0 (0) |
| 2032 | 0.02 | 0.48 | 0.79 | 0 | -0.22 | -0.03 | 0.04 | 10.4 | 6.43 | -3.19 | -14.69 | 0 | 0 (0) |
| 2033 | 0.01 | 0.44 | 0.78 | 0 | -0.22 | -0.03 | 0.01 | 10.91 | 6.37 | -3.4 | -14.84 | 0 | 0 (0) |
| 2034 | 0.06 | 0.42 | 0.76 | 0 | -0.22 | -0.02 | -0.02 | 12.09 | 6.34 | -3.31 | -15.99 | 0 | 0 (0) |
| 2035 | -0.06 | 0.42 | 0.76 | 0 | -0.24 | -0.02 | 0 | 12.65 | 6.03 | -3.47 | -16.19 | 0 | 0 (0) |
| 2036 | -0.26 | 0.43 | 0.79 | 0 | -0.26 | -0.03 | 0 | 10.96 | 6.45 | -3.77 | -14.83 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.43 |
| DL | 26.34 |
| Edge | 26.17 |
| FB | 25 |
| K | 26.84 |
| LB | 25.22 |
| LS | 26.67 |
| OL | 26.74 |
| P | 27.07 |
| QB | 28.66 |
| RB | 25.53 |
| S | 26.44 |
| ST | 26.91 |
| TE | 27.39 |
| WR | 26.44 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 34 | 6 | 1.66 |
| DL | 51 | 8.6 | 2.38 |
| Edge | 32 | 3.96 | 2.5 |
| FB | 2 | 0.8 | 0.8 |
| K | 10 | 1.06 | 0.4 |
| LB | 30 | 2.43 | 0.68 |
| LS | 5 | 0.54 | 0.55 |
| OL | 75 | 4.58 | 1.26 |
| P | 9 | 0.74 | 0.55 |
| QB | 21 | 5.01 | 2.49 |
| RB | 14 | 2.21 | 0.79 |
| S | 38 | 3.02 | 1.31 |
| TE | 28 | 1.71 | 0.81 |
| WR | 56 | 7.17 | 1.56 |
