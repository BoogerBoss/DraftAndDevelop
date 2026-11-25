# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.45 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.93 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.82 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.90 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.31 | 1-2.5 | ok |
| ages | Oldest active | 38.40 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.61 | 25-25.8 | ok |
| ages | LS mean age | 29.13 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.57 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.01 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=86) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=67) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=86) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=85) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=58) | 27.50 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=52) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=92) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.81 | 88-99 | ok |
| cap | Restructures per team a season | 0.57 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 74.64 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 68.75 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 49.70 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 7.00 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.55 | 3-30 | ok |
| contracts | Escalators earned a season | 9.40 | 1-60 | ok |
| contracts | Role terms broken a season | 8.60 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 4.55 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.85 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.20 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 18.40 | 1-40 | ok |
| contracts | No-trade clauses in force | 8.80 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 33.29 | 50-85 | **watch** |
| grades | Signing grades A (%) | 35.89 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 30.82 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 56.85 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 83.07 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 2.88 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.56 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.26 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 70.68 | 50-90 | ok |
| agents | Clients per agent, most | 61.60 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.38 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 4.97 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.04 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.20 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 74.96 | 50-90 | ok |
| agents | Close agents per team | 0.41 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 11.37 | 1.2-10 | **watch** |
| agents | Accurate agent leaks: honest agents (%) | 81.25 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 35.20 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 81.94 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 39.50 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 49.36 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 79.22 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 62.95 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 69.39 | 50-95 | ok |
| roster | Stashes a season (league) | 192.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 6.75 | 0-5 | **watch** |
| fapool | In-season signings from the pool per team a season | 5.09 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.48 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.80 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.41 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 78.00 | 3-80 | ok |
| fapool | Of them aged 31+ (%) | 61.86 | 60-100 | ok |
| fapool | Short-roster fills by practice-squad promotion (%) | 46.02 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 96.82 | 70-100 | ok |
| fapool | Futures deals per team | 5.58 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 41.04 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.60 | 3.5-5 | ok |
| direction | Direction changes per AI team a season | 0.50 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 36.14 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 1.56 | 1-1e+09 | ok |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.96 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.75 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.50 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 4.76 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 6.00 | 0-12 | ok |
| injuredlist | Return designations per team a season | 4.11 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 1.14 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 14.18 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.27 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 2.25 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 28.13 | 10-30 | ok |
| gm | The most common label (% of GMs) | 24.38 | 5-25 | ok |
| gm | GMs whose labels changed a season | 2.20 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 2.06 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 75.00 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 1.04 | 0-0.95 | **watch** |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 31.68 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 44.26 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.84 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.09 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 5.88 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.06 | 0-100 | ok |
| fa | Visits declined (%) | 18.08 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.95 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 74.40 | 40-70 | **watch** |
| churn | Pick trades a year (draft weekend and pick-only) | 32.80 | 25-40 | ok |
| churn | Cap dumps a year | 5.00 | 2-6 | ok |
| churn | All trades a year | 112.20 | 85-110 | **watch** |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.16 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.15 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 18.60 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 41.20 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 17.40 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 0.66 | 0-0.9 | ok |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1277.00 | 300-1200 | **watch** |
| churn | Holdouts and hold-ins a year | 5.60 | 2-6 | ok |
| owner | GMs fired a year | 5.20 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.27 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.98 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.08 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.80 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.36 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.76 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.34 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.62 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.50 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.44 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.91 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.85 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.20 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.64 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.80 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.98 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.69 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.02 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.96 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.92 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.35 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.76 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.67 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.85 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.59 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.72 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.92 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.52 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.33 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.56 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.87 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.50 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 9.61 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.61 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 96.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.40 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 3.80 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.41 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 18.63 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 26.91 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 2.47 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 15.40 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.23 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.18 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.68 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 7.00 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 211.90 | 180-280 | ok |
| fog | Trades a season (about 90) | 107.60 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 47.25 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.33 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 10.20 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -19.08 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 59.12 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.26 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.37 | 60-72 | ok |
| health | Rostered players rated 90+ | 8.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.55 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.80 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.05 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | 0.06 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 4.00 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.95 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.80 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 66.20 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.96 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.82 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.21 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.71 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.03 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.83 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.78 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.73 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.02 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.97 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 316.60 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 54.00 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.48 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.59 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.85 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 8.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| trend | Mean age change a season | 0.02 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.49 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.16 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.35 | 27.29 | 22.23 | 6.54 | 1 | 40 | 13.69 | 69.12 | 15 | 0 | 94.43 | 7.76 | 0 | 13 | 45 | 0 | 0 (0, 0) |
| 2028 | 25.91 | 26.73 | 16.69 | 4.19 | 0 | 37 | 9.19 | 69.18 | 18 | 0 | 93.5 | 9.9 | 0 | 943 | 62 | 9 | 407 (32, 10) |
| 2029 | 25.82 | 26.37 | 13.86 | 3.71 | 0 | 38 | 9.47 | 69.1 | 16 | 0 | 91.76 | 12.5 | 0 | 1164 | 79 | 7 | 275 (28, 6) |
| 2030 | 25.99 | 26.48 | 13.5 | 3.42 | 0 | 38 | 8.72 | 69.59 | 14 | 0 | 90.42 | 10.08 | 0 | 1119 | 77 | 3 | 260 (27, 4) |
| 2031 | 26.21 | 26.75 | 13.74 | 3.66 | 0 | 37 | 8.47 | 69.77 | 11 | 0 | 91.21 | 9.36 | 0 | 1179 | 60 | 11 | 287 (26, 3) |
| 2032 | 26.33 | 26.75 | 11.97 | 4.01 | 0 | 38 | 8.78 | 69.57 | 9 | 0 | 91.77 | 10.91 | 0 | 1233 | 62 | 4 | 313 (27, 3) |
| 2033 | 26.47 | 26.82 | 11.38 | 3.54 | 0 | 39 | 8.88 | 69.5 | 7 | 0 | 91.09 | 17.63 | 0 | 1261 | 74 | 4 | 330 (27, 3) |
| 2034 | 26.58 | 27.04 | 12.97 | 2.59 | 0 | 38 | 9.44 | 69.63 | 10 | 0 | 89.66 | 12.6 | 0 | 1300 | 84 | 4 | 331 (27, 3) |
| 2035 | 26.4 | 26.98 | 12.5 | 2.06 | 0 | 39 | 10.88 | 69.31 | 9 | 0 | 88.23 | 11.61 | 0 | 1266 | 95 | 11 | 345 (28, 3) |
| 2036 | 26.45 | 27.07 | 15.27 | 2.3 | 0 | 38 | 9.88 | 68.86 | 7 | 0 | 88.31 | 12.02 | 0 | 1325 | 82 | 5 | 366 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-12, aggressive >= 15. Over 10 seasons: 211.9 claims and 107.6 trades a season; 47.25 % of acquisitions worse than the read (mean read minus truth -0.31).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 80 | 4.33 | 2.88 | 576 | 42.19 | -0.89 |
| middle | 119 | 7.5 | 4 | 1368 | 45.91 | -0.52 |
| aggressive | 82 | 8.41 | 5.13 | 1111 | 52.39 | 0.35 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 43 | 0 | 2 | 23 | 0 | 0 | 6 | 0 | 0, 0 |
| 2028 | 60 | 18 | 2 | 28 | 0 | 9 | 9 | 3 | 0, 0 |
| 2029 | 77 | 22 | 2 | 28 | 1 | 6 | 6 | 6 | 0, 0 |
| 2030 | 77 | 22 | 0 | 36 | 0 | 3 | 20 | 15 | 0, 0 |
| 2031 | 59 | 16 | 1 | 27 | 1 | 10 | 12 | 4 | 3, 0 |
| 2032 | 58 | 10 | 4 | 37 | 1 | 3 | 9 | 14 | 0, 0 |
| 2033 | 71 | 12 | 3 | 36 | 0 | 4 | 14 | 4 | 0, 0 |
| 2034 | 74 | 16 | 10 | 32 | 0 | 4 | 4 | 4 | 0, 0 |
| 2035 | 90 | 32 | 5 | 34 | 1 | 10 | 4 | 9 | 1, 0 |
| 2036 | 79 | 23 | 3 | 25 | 0 | 5 | 4 | 10 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 135 | 7.74 | 6.93 | 1.38 | 3.4 | 6.31 | 82 / 28.6 |
| DL | 281 | 9.06 | 7.43 | 1.26 | 3.76 | 8.16 | 83.8 / 28.2 |
| Edge | 96 | 9.07 | 6.56 | 2.05 | 3.78 | 8.5 | 81 / 28.6 |
| FB | 32 | 0.72 | 0.67 | 0.4 | 0.63 | 0.58 | 74.8 / 29.6 |
| K | 33 | 1.59 | 1.4 | 0.6 | 1.48 | 1.43 | 82 / 32.4 |
| LB | 100 | 4.56 | 3.72 | 0.66 | 2.49 | 3.81 | 81.4 / 29.2 |
| LS | 60 | 0.6 | 0.56 | 0.35 | 0.54 | 0.39 | 75.2 / 30.6 |
| OL | 311 | 7.89 | 7.1 | 1.35 | 3.42 | 6.15 | 82.8 / 30.2 |
| P | 76 | 1.12 | 1.06 | 0.67 | 0.99 | 1.07 | 84.6 / 34 |
| QB | 86 | 6.55 | 5.86 | 2.05 | 4.68 | 8.11 | 76.6 / 30 |
| RB | 44 | 5.62 | 4.09 | 0.6 | 3.04 | 4.94 | 84 / 27.4 |
| S | 119 | 6.51 | 4.75 | 1.2 | 2.03 | 5.19 | 83 / 30.4 |
| TE | 99 | 4.2 | 3.05 | 0.75 | 1.67 | 4.17 | 84.2 / 31 |
| WR | 196 | 9.74 | 8.44 | 1.57 | 3.46 | 8 | 82.2 / 27.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 12 | 15 | 14 |
| 2029 | 9 | 9 | 25 |
| 2030 | 8 | 8 | 11 |
| 2031 | 12 | 13 | 29 |
| 2032 | 13 | 11 | 18 |
| 2033 | 8 | 13 | 18 |
| 2034 | 10 | 15 | 10 |
| 2035 | 8 | 10 | 12 |
| 2036 | 7 | 11 | 18 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 208 | 14.27 | 47 | 154 | 1 | 0 | 1 | 0 | 5 |
| 2029 | 194 | 1.06 | 24 | 165 | 0 | 0 | 0 | 1 | 4 |
| 2030 | 176 | 1.7 | 27 | 131 | 2 | 4 | 3 | 0 | 9 |
| 2031 | 173 | 6.01 | 27 | 131 | 2 | 0 | 2 | 1 | 10 |
| 2032 | 162 | 22.25 | 16 | 121 | 4 | 1 | 1 | 2 | 17 |
| 2033 | 156 | 11.65 | 12 | 126 | 3 | 2 | 1 | 1 | 11 |
| 2034 | 190 | 1.63 | 14 | 159 | 0 | 0 | 0 | 2 | 15 |
| 2035 | 197 | 32.34 | 10 | 146 | 7 | 0 | 1 | 4 | 29 |
| 2036 | 215 | 3.19 | 19 | 180 | 1 | 1 | 1 | 2 | 11 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.05 | 0.43 | 0.73 | 0 | -0.26 | -0.05 | 0.26 | 10.67 | 6.71 | -5.63 | -12.8 | 0 | 0 (0) |
| 2029 | -0.08 | 0.47 | 0.8 | 0 | -0.19 | -0.02 | -0.01 | 10.9 | 5.81 | -3.91 | -13.93 | 0 | 0 (0) |
| 2030 | 0.5 | 0.49 | 0.83 | 0 | -0.22 | -0.02 | -0.09 | 10.2 | 5.94 | -3.13 | -13.49 | 0 | 0 (0) |
| 2031 | 0.17 | 0.44 | 0.79 | 0 | -0.24 | -0.03 | 0.01 | 9.77 | 6.49 | -3.03 | -14.02 | 0 | 0 (0) |
| 2032 | -0.2 | 0.45 | 0.74 | 0 | -0.24 | -0.03 | 0 | 10 | 6.8 | -3.23 | -14.69 | 0 | 0 (0) |
| 2033 | -0.07 | 0.41 | 0.74 | 0 | -0.25 | -0.04 | -0.03 | 10.25 | 6.95 | -3.73 | -14.37 | 0 | 0 (0) |
| 2034 | 0.13 | 0.38 | 0.72 | 0 | -0.27 | -0.03 | -0.03 | 10.98 | 6.99 | -3.47 | -15.13 | 0 | 0 (0) |
| 2035 | -0.32 | 0.39 | 0.73 | 0 | -0.27 | -0.03 | -0.03 | 12.54 | 6.56 | -4.45 | -15.75 | 0 | 0 (0) |
| 2036 | -0.45 | 0.41 | 0.76 | 0 | -0.29 | -0.04 | -0.03 | 11.19 | 6.31 | -3.81 | -14.97 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.91 |
| DL | 26.21 |
| Edge | 26.24 |
| FB | 26.27 |
| K | 26.74 |
| LB | 24.96 |
| LS | 27.14 |
| OL | 26.68 |
| P | 27.49 |
| QB | 28.82 |
| RB | 25.42 |
| S | 26.55 |
| ST | 27.14 |
| TE | 27.34 |
| WR | 26.43 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 38 | 5.47 | 1.46 |
| DL | 58 | 5.06 | 1.98 |
| Edge | 22 | 4.13 | 2.43 |
| FB | 5 | 0.53 | 0.57 |
| K | 6 | 1 | 0.78 |
| LB | 19 | 1.83 | 1.18 |
| LS | 4 | 0.51 | 0.51 |
| OL | 74 | 6.94 | 1.35 |
| P | 12 | 0.9 | 0.56 |
| QB | 19 | 6.07 | 2.2 |
| RB | 19 | 5.6 | 0.97 |
| S | 29 | 4.75 | 1.36 |
| TE | 23 | 1.76 | 1.02 |
| WR | 61 | 6.19 | 1.78 |
