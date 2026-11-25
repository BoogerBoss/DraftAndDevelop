# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.30 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.88 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 11.42 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.62 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.18 | 1-2.5 | ok |
| ages | Oldest active | 38.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.45 | 25-25.8 | ok |
| ages | LS mean age | 28.65 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 10.03 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.91 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=95) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=69) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=47) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=62) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=87) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=32) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=85) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=56) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=55) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=92) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.25 | 88-99 | ok |
| cap | Restructures per team a season | 0.79 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 1.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 77.74 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 70.60 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 49.45 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 5.40 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.87 | 3-30 | ok |
| contracts | Escalators earned a season | 16.60 | 1-60 | ok |
| contracts | Role terms broken a season | 8.00 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 2.78 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.88 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.40 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 18.00 | 1-40 | ok |
| contracts | No-trade clauses in force | 11.00 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 31.64 | 50-85 | **watch** |
| grades | Signing grades A (%) | 36.18 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 32.18 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 56.82 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 82.66 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 2.44 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.50 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 2.86 | 0-3 | ok |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 71.87 | 50-90 | ok |
| agents | Clients per agent, most | 61.00 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.40 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.27 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.15 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.47 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 74.84 | 50-90 | ok |
| agents | Close agents per team | 0.48 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 1.79 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 72.73 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 19.21 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 83.80 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 36.75 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 55.17 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 73.75 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 62.54 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 70.13 | 50-95 | ok |
| roster | Stashes a season (league) | 186.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 1.75 | 0-5 | ok |
| fapool | In-season signings from the pool per team a season | 5.03 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.49 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.86 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.43 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 82.75 | 3-80 | **watch** |
| fapool | Of them aged 31+ (%) | 61.93 | 60-100 | ok |
| fapool | Short-roster fills by practice-squad promotion (%) | 42.70 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 90.60 | 70-100 | ok |
| fapool | Futures deals per team | 5.59 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 44.48 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.40 | 3.5-5 | **watch** |
| direction | Direction changes per AI team a season | 0.38 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 16.46 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 0.96 | 1-1e+09 | **watch** |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.75 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.93 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.71 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 4.48 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 6.00 | 0-12 | ok |
| injuredlist | Return designations per team a season | 4.01 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 1.75 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 14.82 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.29 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 2.25 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 27.50 | 10-30 | ok |
| gm | The most common label (% of GMs) | 37.50 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 3.40 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.68 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 85.71 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.69 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 33.17 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 42.42 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.81 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.60 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 8.17 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.10 | 0-100 | ok |
| fa | Visits declined (%) | 14.23 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 10.79 | 3-12 | ok |
| churn | Player trades a year (incl. deadline deals) | 61.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 36.00 | 25-40 | ok |
| churn | Cap dumps a year | 4.80 | 2-6 | ok |
| churn | All trades a year | 102.60 | 85-110 | ok |
| churn | Free-agent signings a year | 1151.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 4.60 | 2-6 | ok |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.30 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.76 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 11.66 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.70 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.76 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.80 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.36 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.62 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.36 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.34 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.81 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.88 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.30 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.00 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.88 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.69 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.62 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 47.28 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 93.32 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.18 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 91.21 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.88 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 35.14 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.70 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.28 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.81 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.54 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.93 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.43 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 84.50 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.66 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.85 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.52 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 10.53 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.61 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 2.60 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 0.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 0.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.63 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 21.32 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 9.32 | 15-1e+18 | **watch** |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.13 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 16.30 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.89 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.49 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.43 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 7.30 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 236.00 | 180-280 | ok |
| fog | Trades a season (about 90) | 104.60 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 43.10 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.71 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 14.44 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -18.77 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 58.51 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.27 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.07 | 60-72 | ok |
| health | Rostered players rated 90+ | 10.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.30 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.80 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.45 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.80 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 49.00 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -2.13 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 2.13 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.64 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.55 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 71.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 70.44 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.81 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.21 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.66 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.16 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 1.03 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.62 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.53 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.32 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.04 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 282.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 49.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.53 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.73 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.20 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 9.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | -0.01 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.40 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.19 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.29 | 27.22 | 21.88 | 6.54 | 1 | 40 | 13.84 | 69.01 | 15 | 0 | 94.26 | 7.66 | 0 | 9 | 41 | 0 | 0 (0, 0) |
| 2028 | 25.89 | 26.67 | 16.21 | 3.89 | 0 | 37 | 8.84 | 69.18 | 17 | 0 | 92.28 | 8.94 | 0 | 914 | 69 | 9 | 393 (32, 10) |
| 2029 | 25.8 | 26.5 | 13.86 | 3.48 | 0 | 38 | 10 | 69.07 | 17 | 0 | 92.09 | 11.9 | 0 | 1173 | 71 | 4 | 233 (28, 6) |
| 2030 | 25.89 | 26.48 | 12.68 | 3.48 | 0 | 38 | 10 | 69.22 | 14 | 0 | 89.4 | 11.06 | 0 | 1142 | 62 | 1 | 294 (26, 4) |
| 2031 | 26.06 | 26.74 | 12.32 | 3.24 | 0 | 38 | 9.38 | 69.4 | 13 | 0 | 89.98 | 11.57 | 0 | 1119 | 59 | 11 | 330 (26, 3) |
| 2032 | 26.33 | 26.9 | 11.85 | 3.66 | 0 | 38 | 8.41 | 69.5 | 12 | 0 | 88.7 | 10.62 | 0 | 1209 | 59 | 5 | 324 (27, 3) |
| 2033 | 26.35 | 26.84 | 10.55 | 2.95 | 0 | 38 | 9.84 | 69.28 | 9 | 0 | 89.61 | 10.91 | 0 | 1105 | 53 | 4 | 346 (27, 3) |
| 2034 | 26.27 | 26.8 | 10.08 | 2.3 | 0 | 38 | 10.97 | 68.95 | 12 | 0 | 89.9 | 11 | 0 | 1182 | 73 | 7 | 323 (27, 3) |
| 2035 | 26.23 | 26.88 | 11.08 | 2.06 | 0 | 38 | 11.28 | 68.89 | 11 | 0 | 89.81 | 11.35 | 0 | 1170 | 74 | 4 | 329 (28, 3) |
| 2036 | 26.33 | 26.98 | 13.56 | 2.12 | 0 | 39 | 9.66 | 68.73 | 9 | 0 | 88.25 | 10.06 | 0 | 1091 | 74 | 3 | 367 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 8-11, aggressive >= 12. Over 10 seasons: 236 claims and 104.6 trades a season; 43.1 % of acquisitions worse than the read (mean read minus truth -0.7).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 84 | 4.3 | 2.69 | 587 | 35.6 | -1.44 |
| middle | 115 | 7.89 | 3.6 | 1321 | 41.11 | -0.93 |
| aggressive | 91 | 9.15 | 4.55 | 1247 | 50.04 | -0 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 39 | 0 | 2 | 36 | 0 | 0 | 6 | 0 | 0, 0 |
| 2028 | 68 | 16 | 1 | 36 | 0 | 9 | 7 | 1 | 0, 0 |
| 2029 | 67 | 18 | 4 | 36 | 0 | 4 | 5 | 5 | 0, 0 |
| 2030 | 60 | 10 | 2 | 36 | 0 | 1 | 14 | 12 | 0, 0 |
| 2031 | 56 | 23 | 3 | 36 | 2 | 9 | 16 | 6 | 2, 0 |
| 2032 | 54 | 21 | 5 | 36 | 0 | 5 | 8 | 18 | 0, 0 |
| 2033 | 50 | 17 | 3 | 36 | 0 | 4 | 6 | 10 | 0, 0 |
| 2034 | 68 | 20 | 5 | 36 | 0 | 7 | 6 | 9 | 0, 0 |
| 2035 | 70 | 24 | 4 | 36 | 0 | 4 | 4 | 8 | 1, 0 |
| 2036 | 67 | 18 | 7 | 36 | 0 | 3 | 8 | 18 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 60 | 5.66 | 4.37 | 1.7 | 3.27 | 5.04 | 79.2 / 27.2 |
| DL | 163 | 9.98 | 8.13 | 1.63 | 4.56 | 8.58 | 84.6 / 28.4 |
| Edge | 52 | 7.28 | 5.48 | 2.38 | 3.73 | 7.82 | 80.2 / 28.6 |
| FB | 28 | 0.65 | 0.54 | 0.39 | 0.52 | 0.61 | 75.6 / 29.8 |
| K | 29 | 1.64 | 1.48 | 1.03 | 1.56 | 1.5 | 82.8 / 32.6 |
| LB | 58 | 4.98 | 3.69 | 1.06 | 2.62 | 4.86 | 84.6 / 29.2 |
| LS | 51 | 0.58 | 0.55 | 0.35 | 0.55 | 0.43 | 78.2 / 32 |
| OL | 215 | 8.94 | 7.77 | 1.62 | 3.79 | 8.64 | 88.8 / 29.8 |
| P | 79 | 1.13 | 1.06 | 0.71 | 0.98 | 1.06 | 84.6 / 33.6 |
| QB | 38 | 6.08 | 5.07 | 2.22 | 5.28 | 7.34 | 76.4 / 31.8 |
| RB | 22 | 3.04 | 1.92 | 0.65 | 1.7 | 3.23 | 78.4 / 27.2 |
| S | 60 | 3.82 | 2.85 | 1.27 | 1.9 | 3.89 | 78.8 / 30 |
| TE | 43 | 2.7 | 2.23 | 0.8 | 1.91 | 3.18 | 80.2 / 31.4 |
| WR | 89 | 9.81 | 7.24 | 1.82 | 4.25 | 8.46 | 82.8 / 28 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 14 | 16 |
| 2029 | 9 | 7 | 32 |
| 2030 | 7 | 7 | 8 |
| 2031 | 12 | 13 | 26 |
| 2032 | 11 | 12 | 22 |
| 2033 | 14 | 13 | 28 |
| 2034 | 7 | 13 | 15 |
| 2035 | 7 | 14 | 19 |
| 2036 | 8 | 11 | 16 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 204 | 14.05 | 52 | 142 | 0 | 1 | 2 | 0 | 7 |
| 2029 | 189 | 14.64 | 24 | 135 | 3 | 1 | 0 | 1 | 25 |
| 2030 | 177 | 5 | 30 | 133 | 1 | 3 | 2 | 1 | 7 |
| 2031 | 155 | 1.03 | 17 | 105 | 2 | 4 | 3 | 3 | 21 |
| 2032 | 154 | 4.57 | 15 | 112 | 8 | 3 | 2 | 1 | 13 |
| 2033 | 150 | 0.23 | 12 | 89 | 1 | 7 | 2 | 3 | 36 |
| 2034 | 161 | 7.59 | 9 | 64 | 3 | 9 | 3 | 6 | 67 |
| 2035 | 168 | 0 | 7 | 66 | 7 | 11 | 0 | 4 | 73 |
| 2036 | 180 | 20.35 | 9 | 97 | 8 | 8 | 8 | 6 | 44 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.17 | 0.44 | 0.74 | 0 | -0.24 | -0.04 | 0.3 | 10.29 | 6.75 | -5 | -13.06 | 0 | 0 (0) |
| 2029 | -0.11 | 0.46 | 0.8 | 0 | -0.22 | -0.02 | -0 | 11.4 | 4.97 | -3.32 | -14.18 | 0 | 0 (0) |
| 2030 | 0.14 | 0.49 | 0.81 | 0 | -0.22 | -0.02 | -0.07 | 11.57 | 5.75 | -3.9 | -14.26 | 0 | 0 (0) |
| 2031 | 0.18 | 0.46 | 0.8 | 0 | -0.21 | -0.02 | 0.03 | 10.71 | 6.34 | -3.41 | -14.5 | 0 | 0 (0) |
| 2032 | 0.09 | 0.46 | 0.78 | 0 | -0.24 | -0.03 | 0.02 | 9.54 | 6.94 | -3.42 | -13.97 | 0 | 0 (0) |
| 2033 | -0.21 | 0.41 | 0.74 | 0 | -0.26 | -0.04 | -0.05 | 11.18 | 6.15 | -3.71 | -14.64 | 0 | 0 (0) |
| 2034 | -0.33 | 0.41 | 0.73 | 0 | -0.25 | -0.04 | 0.01 | 12.6 | 5.65 | -3.47 | -15.97 | 0 | 0 (0) |
| 2035 | -0.06 | 0.43 | 0.78 | 0 | -0.25 | -0.03 | -0 | 12.91 | 5.88 | -3.41 | -16.36 | 0 | 0 (0) |
| 2036 | -0.16 | 0.44 | 0.8 | 0 | -0.26 | -0.03 | -0.01 | 10.95 | 6.18 | -3.39 | -14.85 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.82 |
| DL | 26.06 |
| Edge | 26.17 |
| FB | 24.94 |
| K | 26.97 |
| LB | 25.24 |
| LS | 27.29 |
| OL | 26.82 |
| P | 27.67 |
| QB | 28.67 |
| RB | 25.16 |
| S | 26.1 |
| ST | 27.37 |
| TE | 26.73 |
| WR | 26.43 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 18 | 3.73 | 2.03 |
| DL | 26 | 6.87 | 0.41 |
| Edge | 15 | 3.38 | 2.47 |
| FB | 6 | 0.53 | 0.44 |
| K | 5 | 1.32 | 1.26 |
| LB | 18 | 2.83 | 1.35 |
| LS | 5 | 0.51 | 0.53 |
| OL | 47 | 5.09 | 1.98 |
| P | 7 | 0.73 | 0.6 |
| QB | 6 | 4.91 | 5.64 |
| RB | 8 | 1.14 | 0.7 |
| S | 19 | 2.79 | 1.54 |
| TE | 3 | 1.24 | 1.05 |
| WR | 25 | 6.97 | 2.16 |
