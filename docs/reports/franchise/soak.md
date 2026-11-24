# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.29 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.90 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.35 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.44 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.09 | 1-2.5 | ok |
| ages | Oldest active | 38.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.50 | 25-25.8 | ok |
| ages | LS mean age | 28.77 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.18 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.75 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=97) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=67) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=49) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=80) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=69) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=63) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=55) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=84) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 90.87 | 88-99 | ok |
| cap | Restructures per team a season | 0.40 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 2.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 82.52 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 68.25 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 46.05 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 5.60 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.62 | 3-30 | ok |
| contracts | Escalators earned a season | 14.60 | 1-60 | ok |
| contracts | Role terms broken a season | 7.80 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 3.28 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.83 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.05 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 3.00 | 1-40 | ok |
| contracts | No-trade clauses in force | 13.20 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 29.80 | 50-85 | **watch** |
| grades | Signing grades A (%) | 34.93 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 35.27 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 58.70 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 84.29 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 2.09 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.69 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.03 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 72.20 | 50-90 | ok |
| agents | Clients per agent, most | 59.40 | 15-60 | ok |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.37 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.30 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.14 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.01 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 78.66 | 50-90 | ok |
| agents | Close agents per team | 0.37 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 6.36 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 92.31 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 57.01 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| gm | GMs labelled Balanced (%) | 37.50 | 10-30 | **watch** |
| gm | The most common label (% of GMs) | 19.38 | 5-25 | ok |
| gm | GMs whose labels changed a season | 2.20 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 2.31 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 87.50 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 1.20 | 0-0.95 | **watch** |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 31.03 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 42.42 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.64 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.69 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 7.71 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.07 | 0-100 | ok |
| fa | Visits declined (%) | 17.37 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 11.93 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 58.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.00 | 2-6 | ok |
| churn | All trades a year | 98.80 | 85-110 | ok |
| churn | Free-agent signings a year | 982.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.20 | 2-6 | ok |
| owner | GMs fired a year | 3.80 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.31 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.68 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 11.62 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.86 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.16 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.94 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.32 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.60 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.46 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.79 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.81 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.98 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.02 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 1.08 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.87 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.10 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.20 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.99 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.49 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 91.32 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.84 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 35.06 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.68 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.80 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.97 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.49 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.09 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.58 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.79 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.53 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 10.00 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.64 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 2.60 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.42 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 18.06 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 24.92 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.36 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 10.20 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 13.06 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.89 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.59 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 5.10 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 258.10 | 180-280 | ok |
| fog | Trades a season (about 90) | 99.50 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.88 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.29 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 6.07 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -17.79 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 59.85 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.22 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 68.98 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.20 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.10 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.65 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.50 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.88 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -0.37 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.92 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.62 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 67.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.24 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.73 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.29 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.44 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.16 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.63 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.72 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.67 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.28 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.01 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 282.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 49.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.54 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.62 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.05 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.37 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.14 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.35 | 27.46 | 21.99 | 6.78 | 1 | 40 | 13.31 | 69.12 | 13 | 0 | 94.35 | 7.66 | 0 | 20 | 41 | 0 | 0 (0, 0) |
| 2028 | 25.83 | 26.68 | 15.63 | 4.13 | 0 | 36 | 9.13 | 68.99 | 15 | 0 | 94.55 | 12.17 | 0 | 787 | 72 | 4 | 398 (32, 10) |
| 2029 | 25.78 | 26.45 | 13.56 | 3.36 | 0 | 37 | 10.06 | 68.9 | 15 | 0 | 91.28 | 9.15 | 0 | 995 | 42 | 2 | 243 (29, 7) |
| 2030 | 25.84 | 26.47 | 12.15 | 3.36 | 0 | 36 | 9.69 | 69.14 | 16 | 0 | 90.25 | 9.28 | 0 | 920 | 61 | 3 | 251 (26, 4) |
| 2031 | 25.96 | 26.59 | 11.08 | 2.65 | 0 | 37 | 9.47 | 69.19 | 13 | 0 | 92.47 | 10.94 | 0 | 986 | 56 | 6 | 298 (27, 3.5) |
| 2032 | 26.2 | 26.8 | 10.73 | 3.36 | 0 | 38 | 8.91 | 69.24 | 11 | 0 | 91.42 | 10.9 | 0 | 936 | 64 | 4 | 307 (27, 3) |
| 2033 | 26.28 | 26.91 | 9.43 | 2.65 | 0 | 38 | 10.09 | 69.09 | 10 | 0 | 91.15 | 11.31 | 0 | 1020 | 60 | 7 | 355 (27, 3) |
| 2034 | 26.3 | 26.85 | 10.26 | 2.42 | 0 | 39 | 10.72 | 69.03 | 10 | 0 | 89.69 | 12.4 | 0 | 938 | 89 | 7 | 379 (27, 3) |
| 2035 | 26.28 | 26.99 | 11.85 | 1.89 | 0 | 39 | 10.91 | 68.92 | 11 | 0 | 91.79 | 11.4 | 0 | 925 | 42 | 3 | 340 (28, 3) |
| 2036 | 26.38 | 26.95 | 14.5 | 1.89 | 0 | 37 | 10.28 | 68.62 | 9 | 0 | 90.29 | 13.64 | 0 | 1092 | 59 | 5 | 373 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 15. Over 10 seasons: 258.1 claims and 99.5 trades a season; 46.88 % of acquisitions worse than the read (mean read minus truth -0.26).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 94 | 5.87 | 2.23 | 762 | 46.59 | -0.37 |
| middle | 122 | 8.83 | 3.43 | 1495 | 43.68 | -0.49 |
| aggressive | 64 | 9.94 | 4.45 | 921 | 52.66 | 0.15 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 39 | 0 | 2 | 36 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 71 | 7 | 1 | 36 | 0 | 4 | 6 | 1 | 0, 0 |
| 2029 | 40 | 4 | 2 | 36 | 0 | 2 | 7 | 6 | 0, 0 |
| 2030 | 59 | 16 | 2 | 36 | 0 | 3 | 17 | 6 | 0, 0 |
| 2031 | 55 | 15 | 1 | 36 | 2 | 4 | 17 | 6 | 2, 0 |
| 2032 | 59 | 11 | 5 | 36 | 1 | 3 | 7 | 12 | 0, 0 |
| 2033 | 58 | 8 | 2 | 36 | 1 | 6 | 10 | 6 | 0, 0 |
| 2034 | 84 | 18 | 5 | 36 | 0 | 7 | 6 | 14 | 0, 0 |
| 2035 | 39 | 3 | 3 | 36 | 0 | 3 | 5 | 5 | 1, 0 |
| 2036 | 54 | 11 | 5 | 36 | 0 | 5 | 8 | 8 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 111 | 4.88 | 4.05 | 1.48 | 2.88 | 4.88 | 79.2 / 27.4 |
| DL | 222 | 7.92 | 6.81 | 1.34 | 3.87 | 7.33 | 83 / 28.4 |
| Edge | 87 | 7.02 | 5.58 | 2.61 | 3.75 | 7.02 | 78.6 / 26.8 |
| FB | 26 | 0.7 | 0.67 | 0.44 | 0.66 | 0.59 | 75.6 / 28.2 |
| K | 26 | 1.63 | 1.49 | 1.05 | 1.57 | 1.46 | 83 / 34 |
| LB | 94 | 3.44 | 2.94 | 0.87 | 2.23 | 3.17 | 79.4 / 28 |
| LS | 35 | 0.59 | 0.56 | 0.41 | 0.56 | 0.41 | 77 / 31.2 |
| OL | 232 | 7.34 | 6.13 | 1.56 | 3.73 | 7.93 | 87.6 / 32.2 |
| P | 61 | 1.12 | 1.03 | 0.69 | 1.01 | 0.98 | 83.8 / 33.6 |
| QB | 79 | 6.72 | 5.87 | 2.27 | 4.82 | 7.77 | 77.2 / 31 |
| RB | 41 | 4 | 3.22 | 0.79 | 3.34 | 3.9 | 81 / 27.6 |
| S | 96 | 5.16 | 4.17 | 1.12 | 2.69 | 4.35 | 80.6 / 28.8 |
| TE | 66 | 4.63 | 3.34 | 1 | 1.75 | 3.76 | 82.6 / 30.4 |
| WR | 131 | 9.49 | 8.31 | 1.8 | 4.25 | 7.67 | 82.4 / 28.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 11 | 16 |
| 2029 | 8 | 7 | 25 |
| 2030 | 11 | 3 | 16 |
| 2031 | 10 | 9 | 25 |
| 2032 | 8 | 10 | 26 |
| 2033 | 8 | 13 | 21 |
| 2034 | 7 | 14 | 12 |
| 2035 | 8 | 11 | 23 |
| 2036 | 5 | 7 | 17 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 213 | 7.32 | 40 | 163 | 0 | 0 | 2 | 2 | 6 |
| 2029 | 202 | 0 | 19 | 166 | 5 | 1 | 0 | 0 | 11 |
| 2030 | 177 | 16.05 | 23 | 115 | 5 | 2 | 2 | 2 | 28 |
| 2031 | 145 | 1.17 | 20 | 100 | 5 | 6 | 3 | 1 | 10 |
| 2032 | 135 | 10.01 | 9 | 62 | 1 | 23 | 0 | 1 | 39 |
| 2033 | 130 | 9.56 | 15 | 72 | 1 | 15 | 1 | 3 | 23 |
| 2034 | 124 | 1.2 | 4 | 74 | 2 | 9 | 1 | 5 | 29 |
| 2035 | 175 | 17.35 | 19 | 99 | 3 | 5 | 1 | 1 | 47 |
| 2036 | 175 | 5.21 | 26 | 139 | 1 | 1 | 1 | 1 | 6 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | -0.13 | 0.42 | 0.74 | 0 | -0.26 | -0.04 | 0.31 | 10.56 | 6.35 | -5.59 | -12.63 | 0 | 0 (0) |
| 2029 | -0.08 | 0.46 | 0.81 | 0 | -0.2 | -0.02 | -0.03 | 11.53 | 4.84 | -3.58 | -13.88 | 0 | 0 (0) |
| 2030 | 0.24 | 0.5 | 0.83 | 0 | -0.19 | -0.02 | -0.05 | 11.18 | 4.99 | -2.24 | -14.77 | 0 | 0 (0) |
| 2031 | 0.05 | 0.47 | 0.83 | 0 | -0.2 | -0.01 | 0.01 | 10.85 | 5.78 | -3.08 | -14.6 | 0 | 0 (0) |
| 2032 | 0.06 | 0.47 | 0.79 | 0 | -0.23 | -0.03 | 0.01 | 10.05 | 6.77 | -2.92 | -14.85 | 0 | 0 (0) |
| 2033 | -0.15 | 0.42 | 0.74 | 0 | -0.23 | -0.03 | 0.02 | 11.48 | 6.51 | -3.51 | -15.55 | 0 | 0 (0) |
| 2034 | -0.06 | 0.4 | 0.73 | 0 | -0.23 | -0.03 | -0.02 | 12.33 | 6.43 | -4.13 | -15.54 | 0 | 0 (0) |
| 2035 | -0.11 | 0.42 | 0.78 | 0 | -0.24 | -0.02 | -0.01 | 12.55 | 6.13 | -3.57 | -16.15 | 0 | 0 (0) |
| 2036 | -0.3 | 0.42 | 0.78 | 0 | -0.28 | -0.03 | -0 | 11.62 | 6.19 | -3.49 | -15.52 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.44 |
| DL | 26.13 |
| Edge | 26.01 |
| FB | 25.66 |
| K | 26.57 |
| LB | 24.91 |
| LS | 27.12 |
| OL | 26.74 |
| P | 26.86 |
| QB | 28.73 |
| RB | 25.57 |
| S | 26.14 |
| ST | 26.84 |
| TE | 27.35 |
| WR | 26.73 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 34 | 3.03 | 1.28 |
| DL | 68 | 4.66 | 1.19 |
| Edge | 32 | 4.46 | 2.41 |
| FB | 5 | 0.49 | 0.41 |
| K | 9 | 1.41 | 1.13 |
| LB | 21 | 2.04 | 0.81 |
| LS | 5 | 0.49 | 0.46 |
| OL | 59 | 5.14 | 1.35 |
| P | 13 | 0.78 | 0.56 |
| QB | 31 | 4.8 | 2.06 |
| RB | 24 | 3.63 | 0.62 |
| S | 37 | 4.56 | 0.97 |
| TE | 27 | 3.46 | 0.9 |
| WR | 61 | 8.95 | 1.7 |
