# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.48 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.99 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.34 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.81 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.37 | 1-2.5 | ok |
| ages | Oldest active | 39.40 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.60 | 1-4 | **watch** |
| ages | RB mean age | 25.54 | 25-25.8 | ok |
| ages | LS mean age | 29.81 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.47 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.94 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=99) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=63) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=80) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=77) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=55) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=79) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 90.06 | 88-99 | ok |
| cap | Restructures per team a season | 1.05 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 1.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 96.67 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 71.85 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 51.07 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 7.20 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.82 | 3-30 | ok |
| contracts | Escalators earned a season | 12.00 | 1-60 | ok |
| contracts | Role terms broken a season | 6.80 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 1.45 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.85 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.40 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 20.20 | 1-40 | ok |
| contracts | No-trade clauses in force | 11.80 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 32.44 | 50-85 | **watch** |
| grades | Signing grades A (%) | 37.18 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 30.38 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 56.50 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 80.47 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | -0.58 | 0-40 | **watch** |
| grades | GM records spread (sd of mean final step) | 0.49 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.25 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 70.64 | 50-90 | ok |
| agents | Clients per agent, most | 58.00 | 15-60 | ok |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.38 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.28 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.32 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.70 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 75.48 | 50-90 | ok |
| agents | Close agents per team | 0.43 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 6.89 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 75.00 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 32.69 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 72.73 | 75-100 | **watch** |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 39.00 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 52.60 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 76.54 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 68.19 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 70.99 | 50-95 | ok |
| roster | Stashes a season (league) | 191.50 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 10.00 | 0-5 | **watch** |
| fapool | In-season signings from the pool per team a season | 5.40 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.47 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 3.02 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.38 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 77.75 | 3-80 | ok |
| fapool | Of them aged 31+ (%) | 59.49 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 44.04 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 95.77 | 70-100 | ok |
| fapool | Futures deals per team | 5.57 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 40.39 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.80 | 3.5-5 | ok |
| direction | Direction changes per AI team a season | 0.43 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 29.73 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 0.99 | 1-1e+09 | **watch** |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.27 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.78 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.75 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 3.18 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 7.00 | 0-12 | ok |
| relations | Practice fights per team a season | 3.85 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.48 | 0-1 | ok |
| relations | Notable good ties per player | 1.75 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.41 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.36 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.21 | 0-0.3 | ok |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.32 | 0-30 | ok |
| room | Team leaders per team | 2.05 | 1.2-2.6 | ok |
| room | Rookies who are Team leaders | 0.00 | 0-0 | ok |
| room | Teams with one Team leader or none (%) | 30.63 | 5-35 | ok |
| room | Team leaders aged 26-32 (%) | 90.20 | 55-100 | ok |
| room | Team leaders who are stars, QBs or 4+ season veterans (%) | 100.00 | 70-100 | ok |
| room | Toxic rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Electric rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Chemistry share, high-continuity teams minus low | 0.11 | 0.08-0.5 | ok |
| room | Room measures' points a game, best team minus worst | 1.90 | 2-7 | **watch** |
| room | Players Happy (%) | 3.15 | 15-35 | **watch** |
| room | Players Content (%) | 96.19 | 35-55 | **watch** |
| room | Players Unsettled (%) | 0.66 | 10-26 | **watch** |
| room | Players Unhappy (%) | 0.00 | 4-14 | **watch** |
| room | Players Checked out (%) | 0.00 | 1-6 | **watch** |
| injuredlist | Return designations per team a season | 4.09 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 0.96 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 14.07 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.25 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 2.75 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 33.75 | 10-30 | **watch** |
| gm | The most common label (% of GMs) | 28.75 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 2.00 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.32 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 87.50 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.91 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 33.23 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 44.96 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.74 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.27 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 6.97 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.07 | 0-100 | ok |
| fa | Visits declined (%) | 20.20 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 40.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 13.20 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 72.00 | 40-70 | **watch** |
| churn | Pick trades a year (draft weekend and pick-only) | 34.60 | 25-40 | ok |
| churn | Cap dumps a year | 7.20 | 2-6 | **watch** |
| churn | All trades a year | 113.80 | 85-110 | **watch** |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.07 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.26 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 20.00 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 37.20 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 14.80 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 1.30 | 0-0.9 | **watch** |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1252.80 | 300-1200 | **watch** |
| churn | Holdouts and hold-ins a year | 6.00 | 2-6 | ok |
| owner | GMs fired a year | 4.40 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.26 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.11 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.32 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.87 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.66 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.84 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.42 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.39 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.64 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.70 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.97 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.92 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.94 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 46.26 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.60 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.60 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.79 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.42 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.81 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.17 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 151.94 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.08 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.64 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.86 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.60 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.71 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.27 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.43 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 84.95 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.30 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.88 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.54 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 3.78 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.59 | 0.6-0.98 | **watch** |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.30 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 4.40 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 8.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.34 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 19.09 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 24.54 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.73 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 16.20 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.50 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.09 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.06 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 8.20 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 217.80 | 180-280 | ok |
| fog | Trades a season (about 90) | 111.40 | 75-110 | **watch** |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 47.37 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 5.67 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 11.20 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -18.72 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 60.24 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.27 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.33 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.65 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.80 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.00 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.95 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.26 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 3.07 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.13 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.45 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.00 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.54 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.72 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.35 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.64 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.17 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.90 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.67 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.65 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.26 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.95 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 298.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 53.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.50 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.91 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.90 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 3.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 10.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 5.00 | 3-5 | ok |
| trend | Mean age change a season | 0.05 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.25 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.14 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.22 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.91 | 26.67 | 16.63 | 4.13 | 0 | 37 | 9.06 | 69.17 | 15 | 0 | 93.55 | 10.1 | 0 | 946 | 94 | 8 | 393 (32, 10) |
| 2029 | 25.89 | 26.55 | 14.68 | 3.71 | 0 | 38 | 9.38 | 69.25 | 15 | 0 | 92.4 | 9.17 | 0 | 1161 | 61 | 6 | 242 (28, 6) |
| 2030 | 25.93 | 26.5 | 13.15 | 3.24 | 0 | 38 | 9.78 | 69.32 | 15 | 0 | 87.37 | 12.43 | 0 | 1116 | 67 | 2 | 277 (27, 4) |
| 2031 | 26.16 | 26.67 | 12.62 | 3.66 | 0 | 39 | 9 | 69.61 | 11 | 0 | 91.64 | 12.4 | 0 | 1128 | 87 | 7 | 320 (26.5, 3) |
| 2032 | 26.29 | 26.8 | 11.62 | 3.24 | 1 | 40 | 8.66 | 69.5 | 9 | 0 | 88.98 | 12.59 | 0 | 1213 | 87 | 3 | 312 (27, 3) |
| 2033 | 26.53 | 26.99 | 11.2 | 3.36 | 0 | 38 | 8.5 | 69.61 | 9 | 0 | 91.57 | 14.29 | 0 | 1300 | 71 | 9 | 310 (27, 3) |
| 2034 | 26.54 | 27.01 | 12.44 | 2.54 | 0 | 39 | 10.31 | 69.31 | 9 | 0 | 89.48 | 13.63 | 0 | 1244 | 87 | 8 | 340 (27, 3) |
| 2035 | 26.48 | 26.99 | 13.86 | 2.42 | 1 | 40 | 10.41 | 69.22 | 11 | 0 | 90.72 | 13.31 | 0 | 1231 | 79 | 6 | 355 (28, 3) |
| 2036 | 26.58 | 27.14 | 17.57 | 2.48 | 1 | 40 | 9.47 | 69.01 | 9 | 0 | 89.55 | 12.18 | 0 | 1276 | 72 | 4 | 338 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 9-12, aggressive >= 13. Over 10 seasons: 217.8 claims and 111.4 trades a season; 47.37 % of acquisitions worse than the read (mean read minus truth -0.31).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 108 | 5.05 | 3.26 | 897 | 40.8 | -0.88 |
| middle | 135 | 7.13 | 4.19 | 1528 | 47.97 | -0.31 |
| aggressive | 77 | 8.71 | 5.27 | 1077 | 52 | 0.17 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 90 | 23 | 4 | 27 | 0 | 8 | 9 | 0 | 0, 0 |
| 2029 | 60 | 12 | 1 | 30 | 0 | 6 | 7 | 4 | 0, 0 |
| 2030 | 66 | 16 | 1 | 39 | 1 | 1 | 14 | 13 | 0, 0 |
| 2031 | 81 | 20 | 6 | 28 | 2 | 5 | 13 | 13 | 3, 0 |
| 2032 | 76 | 26 | 11 | 50 | 0 | 3 | 6 | 6 | 0, 0 |
| 2033 | 67 | 21 | 4 | 30 | 2 | 7 | 9 | 6 | 0, 0 |
| 2034 | 79 | 22 | 8 | 31 | 0 | 8 | 7 | 1 | 0, 0 |
| 2035 | 70 | 15 | 9 | 34 | 1 | 5 | 3 | 4 | 1, 0 |
| 2036 | 68 | 16 | 4 | 28 | 0 | 4 | 7 | 5 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 144 | 8.18 | 6.7 | 1.24 | 3.31 | 6.61 | 83 / 28 |
| DL | 264 | 10.94 | 8.94 | 1.45 | 4.16 | 9.02 | 86.2 / 28.8 |
| Edge | 118 | 7.08 | 5.73 | 1.74 | 3.65 | 7.74 | 80.4 / 28.8 |
| FB | 33 | 0.83 | 0.74 | 0.41 | 0.79 | 0.6 | 76.2 / 29 |
| K | 43 | 1.68 | 1.54 | 0.72 | 1.46 | 1.49 | 83 / 33.4 |
| LB | 89 | 3.57 | 3.14 | 0.72 | 2.63 | 2.77 | 77.4 / 28.8 |
| LS | 54 | 0.58 | 0.55 | 0.37 | 0.53 | 0.4 | 75.8 / 31.2 |
| OL | 299 | 8.39 | 7.54 | 1.28 | 3.09 | 7.24 | 86.4 / 29.2 |
| P | 80 | 1.16 | 1.09 | 0.61 | 0.99 | 1.05 | 84.6 / 33.6 |
| QB | 83 | 5.72 | 5.24 | 1.96 | 4.57 | 6.63 | 75.2 / 29.8 |
| RB | 28 | 5.17 | 3.61 | 0.57 | 4.35 | 4.55 | 83 / 26.4 |
| S | 137 | 5.25 | 4.1 | 1.11 | 2.2 | 4.45 | 81 / 29 |
| TE | 81 | 4.12 | 3 | 0.73 | 1.77 | 3.84 | 82.8 / 30.6 |
| WR | 214 | 10.98 | 9.8 | 1.45 | 3.59 | 8.93 | 83.6 / 27.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 11 | 18 |
| 2029 | 9 | 9 | 25 |
| 2030 | 7 | 8 | 11 |
| 2031 | 16 | 10 | 25 |
| 2032 | 12 | 8 | 19 |
| 2033 | 13 | 11 | 17 |
| 2034 | 8 | 10 | 13 |
| 2035 | 12 | 16 | 20 |
| 2036 | 15 | 11 | 16 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 213 | 19.89 | 56 | 149 | 0 | 0 | 0 | 0 | 8 |
| 2029 | 207 | 8.76 | 28 | 171 | 0 | 1 | 0 | 1 | 6 |
| 2030 | 177 | 4.76 | 22 | 140 | 0 | 2 | 1 | 2 | 10 |
| 2031 | 153 | 1.89 | 13 | 120 | 2 | 4 | 1 | 0 | 13 |
| 2032 | 159 | 15.49 | 15 | 126 | 0 | 0 | 0 | 2 | 16 |
| 2033 | 158 | 1.74 | 16 | 129 | 0 | 6 | 1 | 1 | 5 |
| 2034 | 167 | 23.57 | 12 | 147 | 0 | 0 | 0 | 1 | 7 |
| 2035 | 217 | 12.53 | 15 | 192 | 0 | 0 | 0 | 0 | 10 |
| 2036 | 230 | 3.84 | 18 | 196 | 0 | 0 | 1 | 1 | 14 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.06 | 0.43 | 0.74 | 0 | -0.26 | -0.05 | 0.27 | 10.48 | 6.74 | -4.83 | -13.46 | 0 | 0 (0) |
| 2029 | 0.08 | 0.47 | 0.81 | 0 | -0.23 | -0.03 | 0 | 10.79 | 5.51 | -3.17 | -14.06 | 0 | 0 (0) |
| 2030 | 0.07 | 0.49 | 0.82 | 0 | -0.22 | -0.02 | -0.09 | 11.34 | 5.57 | -3.67 | -14.14 | 0 | 0 (0) |
| 2031 | 0.29 | 0.45 | 0.79 | 0 | -0.24 | -0.03 | -0.02 | 10.38 | 6.39 | -2.91 | -14.53 | 0 | 0 (0) |
| 2032 | -0.11 | 0.44 | 0.76 | 0 | -0.23 | -0.02 | 0.01 | 9.84 | 7.65 | -3.3 | -15.26 | 0 | 0 (0) |
| 2033 | 0.12 | 0.41 | 0.72 | 0 | -0.25 | -0.04 | -0.02 | 9.8 | 7.45 | -3.17 | -14.78 | 0 | 0 (0) |
| 2034 | -0.31 | 0.38 | 0.71 | 0 | -0.28 | -0.03 | -0.02 | 11.92 | 6.37 | -3.85 | -15.52 | 0 | 0 (0) |
| 2035 | -0.09 | 0.41 | 0.73 | 0 | -0.25 | -0.02 | -0.03 | 12.02 | 7.54 | -4.03 | -16.45 | 0 | 0 (0) |
| 2036 | -0.2 | 0.42 | 0.79 | 0 | -0.28 | -0.03 | 0.01 | 10.75 | 6.73 | -3.75 | -14.84 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.7 |
| DL | 26.16 |
| Edge | 26.31 |
| FB | 25.85 |
| K | 27.09 |
| LB | 25.22 |
| LS | 28.22 |
| OL | 26.75 |
| P | 27.67 |
| QB | 28.92 |
| RB | 25.54 |
| S | 26.45 |
| ST | 27.61 |
| TE | 27.79 |
| WR | 26.8 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 41 | 4.58 | 1.02 |
| DL | 55 | 8.97 | 2.09 |
| Edge | 25 | 5.57 | 2.13 |
| FB | 6 | 0.71 | 0.71 |
| K | 9 | 1.36 | 0.94 |
| LB | 12 | 1.71 | 0.5 |
| LS | 7 | 0.49 | 0.42 |
| OL | 74 | 7.1 | 1.41 |
| P | 12 | 0.84 | 0.6 |
| QB | 20 | 4.95 | 1.81 |
| RB | 9 | 0.73 | 0.41 |
| S | 36 | 3.46 | 1.17 |
| TE | 26 | 3.37 | 0.76 |
| WR | 52 | 10.46 | 1.8 |
