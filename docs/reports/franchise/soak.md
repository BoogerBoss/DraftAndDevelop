# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.31 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.90 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.63 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.50 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.09 | 1-2.5 | ok |
| ages | Oldest active | 38.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.40 | 1-4 | **watch** |
| ages | RB mean age | 25.44 | 25-25.8 | ok |
| ages | LS mean age | 28.28 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.10 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.90 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=89) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=66) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=86) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=35) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=87) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=85) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 90.68 | 88-99 | ok |
| cap | Restructures per team a season | 0.53 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 90.42 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 72.45 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 49.98 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 6.00 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.72 | 3-30 | ok |
| contracts | Escalators earned a season | 15.60 | 1-60 | ok |
| contracts | Role terms broken a season | 6.80 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 2.74 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.82 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.04 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 14.60 | 1-40 | ok |
| contracts | No-trade clauses in force | 13.80 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 32.09 | 50-85 | **watch** |
| grades | Signing grades A (%) | 34.81 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 33.10 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 57.19 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 82.50 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 0.99 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.56 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 2.96 | 0-3 | ok |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 72.55 | 50-90 | ok |
| agents | Clients per agent, most | 59.40 | 15-60 | ok |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.40 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 4.99 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.02 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.08 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 74.34 | 50-90 | ok |
| agents | Close agents per team | 0.55 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 3.02 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 75.00 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 33.97 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 80.25 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 40.00 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 62.66 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 78.79 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 68.41 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 66.54 | 50-95 | ok |
| roster | Stashes a season (league) | 187.50 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 6.75 | 0-5 | **watch** |
| fapool | In-season signings from the pool per team a season | 4.92 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.51 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.76 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.41 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 81.50 | 3-80 | **watch** |
| fapool | Of them aged 31+ (%) | 57.98 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 40.94 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 93.39 | 70-100 | ok |
| fapool | Futures deals per team | 5.45 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 36.73 | 5-60 | ok |
| trades3 | Three-team deals a season (league) | 2.00 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 31.88 | 10-30 | **watch** |
| gm | The most common label (% of GMs) | 26.25 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 2.80 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.74 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 100.00 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.90 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 29.07 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 37.40 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.71 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.86 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 8.15 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.10 | 0-100 | ok |
| fa | Visits declined (%) | 17.69 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 13.27 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 68.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.40 | 2-6 | ok |
| churn | All trades a year | 108.40 | 85-110 | ok |
| churn | Free-agent signings a year | 1180.80 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.40 | 2-6 | ok |
| owner | GMs fired a year | 4.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.33 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.86 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.58 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.81 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.66 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.78 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.28 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.64 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.76 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.68 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.91 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.83 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.74 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 41.26 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.80 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.42 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.56 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.78 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.93 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.10 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.42 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.55 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.69 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.88 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.60 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.73 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.94 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.53 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 84.23 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.25 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.73 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.55 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 7.26 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.62 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 94.44 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.00 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 2.80 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 0.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.39 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 19.51 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 26.68 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.92 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 10.50 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 11.64 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.97 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.31 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 4.60 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 210.70 | 180-280 | ok |
| fog | Trades a season (about 90) | 104.00 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.23 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.07 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 17.05 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -18.75 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 59.33 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.23 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.08 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.10 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 81.75 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.40 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.57 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.57 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.24 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.72 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 65.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.31 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.82 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.46 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.75 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.06 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.84 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.63 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.10 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.87 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 288.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 54.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.58 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.55 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.30 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 6.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.42 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.13 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.38 | 27.51 | 22.29 | 6.9 | 1 | 40 | 13.41 | 69.18 | 14 | 0 | 94.76 | 7.21 | 0 | 21 | 34 | 0 | 0 (0, 0) |
| 2028 | 25.83 | 26.67 | 15.63 | 3.89 | 0 | 37 | 9.56 | 69.1 | 16 | 0 | 94.29 | 9.66 | 0 | 871 | 82 | 3 | 384 (32, 10) |
| 2029 | 25.79 | 26.59 | 13.86 | 3.54 | 0 | 38 | 9.75 | 69.18 | 15 | 0 | 92.66 | 9.38 | 0 | 1072 | 53 | 3 | 219 (28, 6) |
| 2030 | 25.85 | 26.48 | 12.38 | 3.36 | 0 | 38 | 9.41 | 69.33 | 16 | 0 | 90.62 | 9.83 | 0 | 983 | 66 | 2 | 282 (26, 4) |
| 2031 | 26 | 26.48 | 11.03 | 3.07 | 0 | 39 | 9.59 | 69.16 | 13 | 0 | 91.56 | 11.85 | 0 | 1051 | 49 | 4 | 350 (26, 3) |
| 2032 | 26.24 | 26.73 | 11.5 | 3.42 | 1 | 40 | 9.44 | 69.3 | 10 | 0 | 89.31 | 12.96 | 0 | 1158 | 57 | 8 | 301 (27, 3) |
| 2033 | 26.33 | 26.89 | 10.08 | 3.01 | 1 | 41 | 9.78 | 69.24 | 9 | 0 | 91.56 | 13.94 | 0 | 1248 | 75 | 5 | 326 (27, 3) |
| 2034 | 26.38 | 26.9 | 11.08 | 2.24 | 0 | 37 | 10.44 | 69.1 | 12 | 0 | 90.45 | 13.37 | 0 | 1291 | 80 | 6 | 340 (27, 3) |
| 2035 | 26.26 | 26.94 | 11.26 | 2 | 0 | 38 | 10.94 | 68.98 | 13 | 0 | 90.21 | 12.8 | 0 | 1062 | 80 | 2 | 351 (28, 3) |
| 2036 | 26.36 | 27.02 | 14.21 | 1.83 | 0 | 37 | 9.88 | 68.77 | 9 | 0 | 91.89 | 13.27 | 0 | 1145 | 70 | 6 | 353 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 9-11, aggressive >= 15. Over 10 seasons: 210.7 claims and 104 trades a season; 46.23 % of acquisitions worse than the read (mean read minus truth -0.46).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 66 | 4.21 | 2.26 | 427 | 34.66 | -1.85 |
| middle | 81 | 6.16 | 3.22 | 760 | 47.76 | -0.3 |
| aggressive | 70 | 8.23 | 4.31 | 878 | 51.71 | 0.17 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 32 | 0 | 2 | 36 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 78 | 5 | 4 | 36 | 0 | 3 | 8 | 0 | 0, 0 |
| 2029 | 50 | 10 | 3 | 36 | 0 | 3 | 6 | 2 | 0, 0 |
| 2030 | 66 | 12 | 0 | 36 | 0 | 2 | 17 | 14 | 0, 0 |
| 2031 | 46 | 6 | 3 | 36 | 1 | 3 | 13 | 9 | 3, 0 |
| 2032 | 56 | 13 | 1 | 36 | 0 | 8 | 8 | 14 | 0, 0 |
| 2033 | 71 | 9 | 4 | 36 | 0 | 5 | 7 | 12 | 0, 0 |
| 2034 | 73 | 9 | 7 | 36 | 0 | 6 | 5 | 7 | 0, 0 |
| 2035 | 72 | 11 | 8 | 36 | 0 | 2 | 4 | 5 | 0, 0 |
| 2036 | 68 | 14 | 2 | 36 | 0 | 6 | 9 | 12 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 114 | 6.78 | 5.66 | 1.66 | 3.44 | 5.75 | 80.6 / 27 |
| DL | 244 | 10.91 | 8.94 | 1.63 | 4.55 | 9.52 | 86.8 / 28.4 |
| Edge | 79 | 4.64 | 4.45 | 2.32 | 4.23 | 6.07 | 77 / 30.4 |
| FB | 39 | 0.84 | 0.78 | 0.41 | 0.77 | 0.63 | 77.4 / 30 |
| K | 43 | 1.89 | 1.63 | 0.77 | 1.42 | 1.65 | 84.6 / 32.6 |
| LB | 107 | 3.32 | 2.9 | 0.94 | 2.07 | 2.99 | 77.6 / 27 |
| LS | 43 | 0.58 | 0.53 | 0.35 | 0.53 | 0.41 | 77.2 / 30.8 |
| OL | 283 | 7.71 | 6.68 | 1.39 | 3.11 | 6.79 | 85.4 / 29.4 |
| P | 71 | 1.15 | 1.05 | 0.7 | 0.93 | 1.05 | 85.4 / 34.2 |
| QB | 67 | 6.76 | 6 | 2.91 | 5.36 | 7.91 | 77.4 / 30 |
| RB | 31 | 4.06 | 2.97 | 0.85 | 3.91 | 3.97 | 81 / 27.4 |
| S | 92 | 5 | 3.97 | 1.29 | 2.26 | 4.42 | 80.8 / 27.2 |
| TE | 77 | 3.87 | 2.81 | 0.73 | 1.72 | 3.82 | 83.4 / 28.6 |
| WR | 159 | 7.29 | 5.92 | 1.64 | 3.93 | 7.27 | 80.6 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 14 | 20 |
| 2029 | 11 | 7 | 27 |
| 2030 | 9 | 5 | 13 |
| 2031 | 12 | 7 | 29 |
| 2032 | 9 | 14 | 21 |
| 2033 | 10 | 14 | 24 |
| 2034 | 8 | 16 | 14 |
| 2035 | 10 | 14 | 9 |
| 2036 | 8 | 11 | 20 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 217 | 8.58 | 51 | 155 | 0 | 0 | 0 | 1 | 10 |
| 2029 | 199 | 4.65 | 19 | 117 | 3 | 3 | 2 | 0 | 55 |
| 2030 | 159 | 0.18 | 24 | 78 | 0 | 9 | 2 | 4 | 42 |
| 2031 | 162 | 4.01 | 15 | 84 | 1 | 15 | 3 | 3 | 41 |
| 2032 | 145 | 63.52 | 12 | 114 | 3 | 9 | 0 | 0 | 7 |
| 2033 | 161 | 3.4 | 11 | 109 | 6 | 5 | 2 | 1 | 27 |
| 2034 | 153 | 11.94 | 9 | 122 | 5 | 4 | 0 | 3 | 10 |
| 2035 | 178 | 10.75 | 16 | 77 | 3 | 10 | 1 | 3 | 68 |
| 2036 | 173 | 7.23 | 17 | 107 | 7 | 5 | 2 | 3 | 32 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | -0.08 | 0.42 | 0.73 | 0 | -0.25 | -0.03 | 0.31 | 11 | 6.14 | -4.77 | -13.62 | 0 | 0 (0) |
| 2029 | 0.07 | 0.47 | 0.81 | 0 | -0.22 | -0.03 | -0.03 | 11.15 | 4.87 | -2.28 | -14.67 | 0 | 0 (0) |
| 2030 | 0.15 | 0.49 | 0.83 | 0 | -0.21 | -0.02 | -0.05 | 10.92 | 5.46 | -2.92 | -14.35 | 0 | 0 (0) |
| 2031 | -0.17 | 0.45 | 0.81 | 0 | -0.2 | -0.02 | 0.03 | 10.95 | 5.62 | -3.03 | -14.78 | 0 | 0 (0) |
| 2032 | 0.14 | 0.46 | 0.78 | 0 | -0.22 | -0.03 | 0.04 | 10.68 | 6.68 | -2.69 | -15.56 | 0 | 0 (0) |
| 2033 | -0.06 | 0.42 | 0.75 | 0 | -0.22 | -0.03 | -0.02 | 11.09 | 7.25 | -3.35 | -15.95 | 0 | 0 (0) |
| 2034 | -0.15 | 0.41 | 0.74 | 0 | -0.24 | -0.03 | 0.01 | 12.01 | 6.21 | -3.32 | -15.93 | 0 | 0 (0) |
| 2035 | -0.12 | 0.43 | 0.76 | 0 | -0.22 | -0.02 | 0.02 | 12.6 | 6.59 | -3.87 | -16.4 | 0 | 0 (0) |
| 2036 | -0.21 | 0.43 | 0.77 | 0 | -0.23 | -0.03 | 0 | 11.14 | 6.06 | -3.48 | -14.88 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.64 |
| DL | 26.12 |
| Edge | 26.07 |
| FB | 25.76 |
| K | 27.28 |
| LB | 25.15 |
| LS | 25.9 |
| OL | 26.64 |
| P | 27.4 |
| QB | 28.63 |
| RB | 25.32 |
| S | 26.38 |
| ST | 27.03 |
| TE | 27.47 |
| WR | 26.31 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 29 | 3.97 | 1.98 |
| DL | 60 | 8.59 | 2.06 |
| Edge | 15 | 4.26 | 2.97 |
| FB | 8 | 0.64 | 0.45 |
| K | 7 | 1.36 | 1.32 |
| LB | 16 | 1.98 | 1.12 |
| LS | 2 | 0.59 | 0.59 |
| OL | 51 | 5.97 | 1.09 |
| P | 8 | 0.64 | 0.59 |
| QB | 11 | 5.08 | 3.61 |
| RB | 8 | 1.62 | 0.57 |
| S | 14 | 2.75 | 1.4 |
| TE | 15 | 1.43 | 1.06 |
| WR | 43 | 4.68 | 2.04 |
