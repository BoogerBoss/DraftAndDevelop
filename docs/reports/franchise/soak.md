# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.32 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.89 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.61 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.34 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 0.99 | 1-2.5 | **watch** |
| ages | Oldest active | 38.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.20 | 1-4 | **watch** |
| ages | RB mean age | 25.54 | 25-25.8 | ok |
| ages | LS mean age | 28.58 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.80 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.93 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=97) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=64) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=43) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=63) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=92) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=31) | 29.00 | 30-32 | **watch** |
| peaks | RB median overall peak age, careers of 4+ seasons (n=74) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=50) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=90) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.52 | 88-99 | ok |
| cap | Restructures per team a season | 0.24 | 0.3-3 | **watch** |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 82.31 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 69.65 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 52.34 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 6.60 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.22 | 3-30 | ok |
| contracts | Escalators earned a season | 12.00 | 1-60 | ok |
| contracts | Role terms broken a season | 6.60 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 3.85 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.90 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.20 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.01 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 17.20 | 1-40 | ok |
| contracts | No-trade clauses in force | 11.80 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 30.09 | 50-85 | **watch** |
| grades | Signing grades A (%) | 35.65 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 34.26 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 58.58 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 84.77 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | -1.75 | 0-40 | **watch** |
| grades | GM records spread (sd of mean final step) | 0.52 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 2.99 | 0-3 | ok |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 72.38 | 50-90 | ok |
| agents | Clients per agent, most | 61.40 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.34 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.35 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.36 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.13 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 77.44 | 50-90 | ok |
| agents | Close agents per team | 0.21 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 4.37 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 85.71 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 43.12 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 78.77 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 32.25 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 46.83 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 84.75 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 52.89 | 60-100 | **watch** |
| roster | Stashed cuts who cleared and came back (%) | 65.92 | 50-95 | ok |
| roster | Stashes a season (league) | 189.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 4.75 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 25.00 | 10-30 | ok |
| gm | The most common label (% of GMs) | 23.75 | 5-25 | ok |
| gm | GMs whose labels changed a season | 3.40 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.10 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 77.78 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 1.14 | 0-0.95 | **watch** |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 30.88 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 40.15 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.64 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 7.81 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 5.76 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.07 | 0-100 | ok |
| fa | Visits declined (%) | 17.65 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.33 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 54.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 2.60 | 2-6 | ok |
| churn | All trades a year | 92.60 | 85-110 | ok |
| churn | Free-agent signings a year | 1068.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.20 | 2-6 | ok |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.52 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.92 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.93 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.00 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.98 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.46 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | ok |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.46 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.64 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.78 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.81 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.98 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 46.24 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.86 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.68 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.40 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.09 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.44 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.51 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 91.96 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.79 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.95 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.66 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.77 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.96 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.52 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.25 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.42 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.75 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.60 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 10.26 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.61 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.00 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 3.40 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 0.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.63 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 15.44 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 28.48 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.66 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 10.90 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 11.96 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.97 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.40 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 5.50 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 216.10 | 180-280 | ok |
| fog | Trades a season (about 90) | 94.50 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.10 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 4.39 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 16.05 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -19.32 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 58.98 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.25 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.07 | 60-72 | ok |
| health | Rostered players rated 90+ | 12.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.55 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.70 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.20 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 0.06 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -0.37 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.66 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.05 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 69.40 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.49 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.72 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.33 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.64 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.18 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.84 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.79 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.66 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.28 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.04 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 286.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 51.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.57 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.97 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.66 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 8.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 2.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.21 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.14 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.38 | 27.51 | 22.29 | 6.9 | 1 | 40 | 13.41 | 69.18 | 14 | 0 | 94.76 | 7.21 | 0 | 21 | 34 | 0 | 0 (0, 0) |
| 2028 | 25.85 | 26.75 | 15.8 | 4.13 | 0 | 37 | 9.13 | 69.11 | 16 | 0 | 94.16 | 9.58 | 0 | 778 | 69 | 4 | 387 (32, 10) |
| 2029 | 25.78 | 26.5 | 13.21 | 3.24 | 0 | 38 | 9.38 | 69.08 | 14 | 0 | 91.35 | 10.2 | 0 | 968 | 44 | 2 | 234 (29, 7) |
| 2030 | 25.91 | 26.58 | 13.09 | 3.07 | 0 | 36 | 9.34 | 69.25 | 15 | 0 | 91.21 | 11.31 | 0 | 933 | 52 | 3 | 261 (26, 4) |
| 2031 | 26.02 | 26.57 | 11.5 | 3.24 | 0 | 39 | 9.75 | 69.19 | 14 | 0 | 90.96 | 13.22 | 0 | 997 | 58 | 10 | 308 (26, 3) |
| 2032 | 26.29 | 26.77 | 11.73 | 3.01 | 0 | 38 | 8.25 | 69.45 | 12 | 0 | 90.12 | 14.07 | 0 | 1093 | 59 | 3 | 337 (27, 3) |
| 2033 | 26.33 | 26.86 | 10.08 | 2.54 | 0 | 38 | 9.47 | 69.17 | 10 | 0 | 90.05 | 11.06 | 0 | 1163 | 44 | 5 | 333 (27, 3) |
| 2034 | 26.27 | 26.82 | 10.14 | 2 | 0 | 38 | 10.91 | 68.9 | 13 | 0 | 92.74 | 12.73 | 0 | 954 | 54 | 7 | 313 (28, 3) |
| 2035 | 26.35 | 26.98 | 11.91 | 1.83 | 0 | 39 | 10.22 | 68.98 | 13 | 0 | 93.32 | 12.76 | 0 | 1099 | 72 | 6 | 365 (28, 3) |
| 2036 | 26.37 | 27.01 | 14.21 | 2.3 | 1 | 40 | 10.13 | 68.86 | 12 | 0 | 91.37 | 11.01 | 0 | 1035 | 54 | 5 | 325 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 9-12, aggressive >= 15. Over 10 seasons: 216.1 claims and 94.5 trades a season; 46.1 % of acquisitions worse than the read (mean read minus truth -0.38).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 66 | 5.45 | 2 | 492 | 36.18 | -1.19 |
| middle | 106 | 6.96 | 3.32 | 1090 | 46.88 | -0.3 |
| aggressive | 70 | 7.93 | 3.91 | 829 | 52.23 | 0.18 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 32 | 0 | 2 | 36 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 67 | 3 | 2 | 36 | 0 | 4 | 8 | 1 | 0, 0 |
| 2029 | 43 | 6 | 1 | 36 | 0 | 2 | 7 | 2 | 0, 0 |
| 2030 | 51 | 9 | 1 | 36 | 0 | 3 | 21 | 16 | 0, 0 |
| 2031 | 55 | 16 | 3 | 36 | 1 | 9 | 12 | 15 | 0, 0 |
| 2032 | 56 | 17 | 3 | 36 | 0 | 3 | 7 | 9 | 0, 0 |
| 2033 | 42 | 13 | 2 | 36 | 1 | 4 | 6 | 5 | 0, 0 |
| 2034 | 51 | 9 | 3 | 36 | 0 | 7 | 7 | 9 | 0, 0 |
| 2035 | 68 | 12 | 4 | 36 | 0 | 6 | 3 | 1 | 1, 0 |
| 2036 | 53 | 11 | 1 | 36 | 0 | 5 | 5 | 7 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 124 | 7.85 | 7.23 | 1.69 | 4.03 | 6.01 | 81.6 / 28.2 |
| DL | 238 | 8.66 | 7.71 | 1.45 | 4.4 | 7.77 | 84 / 28 |
| Edge | 69 | 6.5 | 4.99 | 2.18 | 3.42 | 6.44 | 78 / 28 |
| FB | 35 | 0.84 | 0.77 | 0.42 | 0.79 | 0.59 | 76 / 29 |
| K | 52 | 1.64 | 1.44 | 0.76 | 1.28 | 1.37 | 82 / 32.8 |
| LB | 101 | 4.98 | 4.03 | 0.79 | 2.56 | 4.14 | 83 / 28.6 |
| LS | 54 | 0.6 | 0.56 | 0.37 | 0.53 | 0.42 | 77.6 / 31.2 |
| OL | 289 | 6.93 | 6.18 | 1.39 | 3.21 | 6.63 | 84.6 / 30.2 |
| P | 63 | 1.15 | 1.05 | 0.71 | 0.95 | 1.02 | 84.8 / 34 |
| QB | 82 | 7.58 | 6.18 | 2.33 | 4.32 | 8.4 | 77.6 / 31 |
| RB | 41 | 4.17 | 3.27 | 0.76 | 3.14 | 4.15 | 82.4 / 27.8 |
| S | 127 | 6.22 | 4.6 | 1.18 | 2.12 | 4.63 | 81.8 / 29.2 |
| TE | 90 | 4.27 | 3.21 | 0.8 | 1.63 | 3.74 | 83.2 / 31.8 |
| WR | 138 | 8.44 | 6.69 | 1.83 | 4.09 | 7.1 | 80.8 / 27 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 9 | 13 | 19 |
| 2029 | 8 | 8 | 28 |
| 2030 | 9 | 5 | 15 |
| 2031 | 14 | 10 | 30 |
| 2032 | 13 | 11 | 20 |
| 2033 | 12 | 11 | 25 |
| 2034 | 8 | 14 | 10 |
| 2035 | 7 | 10 | 24 |
| 2036 | 5 | 11 | 13 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 202 | 24.35 | 40 | 152 | 0 | 0 | 0 | 1 | 9 |
| 2029 | 179 | 0.96 | 23 | 128 | 6 | 1 | 1 | 1 | 19 |
| 2030 | 156 | 7.94 | 23 | 110 | 7 | 2 | 2 | 1 | 11 |
| 2031 | 156 | 16.2 | 20 | 103 | 4 | 2 | 2 | 1 | 24 |
| 2032 | 141 | 1.46 | 17 | 111 | 0 | 5 | 2 | 0 | 6 |
| 2033 | 151 | 6.25 | 11 | 103 | 4 | 5 | 1 | 0 | 27 |
| 2034 | 145 | 7.6 | 11 | 67 | 2 | 6 | 2 | 3 | 54 |
| 2035 | 159 | 11.4 | 20 | 111 | 4 | 1 | 1 | 3 | 19 |
| 2036 | 197 | 21.28 | 27 | 121 | 2 | 8 | 0 | 3 | 36 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | -0.08 | 0.42 | 0.73 | 0 | -0.24 | -0.04 | 0.3 | 10.55 | 6.42 | -5.04 | -13.18 | 0 | 0 (0) |
| 2029 | -0.03 | 0.47 | 0.81 | 0 | -0.2 | -0.02 | -0.02 | 10.78 | 5.32 | -3.58 | -13.59 | 0 | 0 (0) |
| 2030 | 0.17 | 0.49 | 0.82 | 0 | -0.22 | -0.03 | -0.06 | 10.84 | 5.86 | -2.57 | -14.95 | 0 | 0 (0) |
| 2031 | -0.06 | 0.44 | 0.79 | 0 | -0.2 | -0.02 | 0.03 | 11.08 | 6.26 | -3.61 | -14.83 | 0 | 0 (0) |
| 2032 | 0.26 | 0.47 | 0.8 | 0 | -0.24 | -0.03 | 0.05 | 9.42 | 6.76 | -3 | -13.96 | 0 | 0 (0) |
| 2033 | -0.28 | 0.41 | 0.76 | 0 | -0.23 | -0.03 | -0.03 | 10.85 | 6.73 | -3.77 | -14.97 | 0 | 0 (0) |
| 2034 | -0.27 | 0.39 | 0.74 | 0 | -0.25 | -0.03 | -0 | 12.53 | 6.42 | -3 | -17.07 | 0 | 0 (0) |
| 2035 | 0.08 | 0.42 | 0.77 | 0 | -0.26 | -0.03 | -0.01 | 11.81 | 6.21 | -3.54 | -15.29 | 0 | 0 (0) |
| 2036 | -0.12 | 0.42 | 0.79 | 0 | -0.26 | -0.03 | 0.02 | 11.45 | 6.38 | -3.25 | -15.64 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.57 |
| DL | 26 |
| Edge | 26 |
| FB | 25.45 |
| K | 28.06 |
| LB | 25.16 |
| LS | 28.4 |
| OL | 26.78 |
| P | 27.05 |
| QB | 28.65 |
| RB | 25.37 |
| S | 26.2 |
| ST | 27.68 |
| TE | 27.21 |
| WR | 26.37 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 28 | 6.95 | 1.7 |
| DL | 52 | 5.23 | 2 |
| Edge | 18 | 3.65 | 2.33 |
| FB | 5 | 0.72 | 0.81 |
| K | 10 | 1.32 | 0.89 |
| LB | 20 | 3.35 | 1.16 |
| LS | 6 | 0.5 | 0.43 |
| OL | 57 | 5.7 | 1.7 |
| P | 6 | 0.89 | 0.87 |
| QB | 16 | 5.92 | 3.6 |
| RB | 11 | 1.36 | 0.71 |
| S | 30 | 5.12 | 1.25 |
| TE | 20 | 2.31 | 0.98 |
| WR | 33 | 4.86 | 2.48 |
