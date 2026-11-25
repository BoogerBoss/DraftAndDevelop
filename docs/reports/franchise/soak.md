# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.48 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.05 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.21 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.00 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.21 | 1-2.5 | ok |
| ages | Oldest active | 38.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.20 | 1-4 | **watch** |
| ages | RB mean age | 25.64 | 25-25.8 | ok |
| ages | LS mean age | 29.24 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.24 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.93 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=89) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=62) | 27.50 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=48) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=67) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=83) | 28.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=32) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=87) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=49) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=97) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.16 | 88-99 | ok |
| cap | Restructures per team a season | 0.64 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 83.03 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 68.79 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 53.04 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 5.60 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.43 | 3-30 | ok |
| contracts | Escalators earned a season | 12.20 | 1-60 | ok |
| contracts | Role terms broken a season | 6.80 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 3.08 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.86 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.20 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 20.40 | 1-40 | ok |
| contracts | No-trade clauses in force | 12.60 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 31.25 | 50-85 | **watch** |
| grades | Signing grades A (%) | 34.80 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 33.95 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 56.89 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 81.35 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | -1.48 | 0-40 | **watch** |
| grades | GM records spread (sd of mean final step) | 0.64 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.41 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 72.73 | 50-90 | ok |
| agents | Clients per agent, most | 58.80 | 15-60 | ok |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.39 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.51 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.29 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.44 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 75.82 | 50-90 | ok |
| agents | Close agents per team | 0.41 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 6.52 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 78.57 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 32.00 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 79.75 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 39.75 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 49.68 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 76.92 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 66.89 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 69.94 | 50-95 | ok |
| roster | Stashes a season (league) | 192.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 3.50 | 0-5 | ok |
| fapool | In-season signings from the pool per team a season | 5.79 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.45 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.97 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.42 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 78.50 | 3-80 | ok |
| fapool | Of them aged 31+ (%) | 58.28 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 42.44 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 96.02 | 70-100 | ok |
| fapool | Futures deals per team | 6.27 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 35.29 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.00 | 3.5-5 | **watch** |
| direction | Direction changes per AI team a season | 0.48 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 25.61 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 1.88 | 1-1e+09 | ok |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.78 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.76 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.79 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 3.48 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 6.00 | 0-12 | ok |
| relations | Practice fights per team a season | 3.40 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.41 | 0-1 | ok |
| relations | Notable good ties per player | 1.78 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.44 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.51 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.24 | 0-0.3 | ok |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.30 | 0-30 | ok |
| room | Team leaders per team | 2.14 | 1.2-2.6 | ok |
| room | Rookies who are Team leaders | 0.00 | 0-0 | ok |
| room | Teams with one Team leader or none (%) | 25.63 | 5-35 | ok |
| room | Team leaders aged 26-32 (%) | 90.56 | 55-100 | ok |
| room | Team leaders who are stars, QBs or 4+ season veterans (%) | 100.00 | 70-100 | ok |
| room | Toxic rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Electric rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Chemistry share, high-continuity teams minus low | 0.18 | 0.08-0.5 | ok |
| room | Room measures' points a game, best team minus worst | 2.31 | 2-7 | ok |
| room | Players Happy (%) | 2.79 | 15-35 | **watch** |
| room | Players Content (%) | 96.67 | 35-55 | **watch** |
| room | Players Unsettled (%) | 0.53 | 10-26 | **watch** |
| room | Players Unhappy (%) | 0.00 | 4-14 | **watch** |
| room | Players Checked out (%) | 0.00 | 1-6 | **watch** |
| promises | Promises made per team a season | 0.05 | 0.5-6 | **watch** |
| promises | Kept (% of judged) | 100.00 | 55-95 | **watch** |
| promises | Broken after he met it (% of met conditional promises) | 0.00 | 0-5 | ok |
| promises | Conditional promises met (%) | 50.00 | 40-60 | ok |
| promises | Credibility, lowest team (now) | 60.00 | 15-70 | ok |
| promises | Credibility, highest team (now) | 68.00 | 50-99 | ok |
| injuredlist | Return designations per team a season | 4.23 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 0.55 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 16.00 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.26 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 2.50 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 20.00 | 10-30 | ok |
| gm | The most common label (% of GMs) | 26.25 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 1.60 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.18 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 90.00 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.98 | 0-0.95 | **watch** |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 31.91 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 43.31 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.73 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.98 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 6.98 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.09 | 0-100 | ok |
| fa | Visits declined (%) | 16.19 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 60.00 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.00 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 70.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 32.80 | 25-40 | ok |
| churn | Cap dumps a year | 3.80 | 2-6 | ok |
| churn | All trades a year | 106.60 | 85-110 | ok |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.06 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.16 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 20.40 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 37.00 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 15.40 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 1.01 | 0-0.9 | **watch** |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1256.40 | 300-1200 | **watch** |
| churn | Holdouts and hold-ins a year | 5.00 | 2-6 | ok |
| owner | GMs fired a year | 5.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.28 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 92.80 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.32 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.99 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.94 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.86 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.40 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.12 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.88 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.82 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.83 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.98 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 46.90 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 0.60 | 1-8 | **watch** |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.89 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.68 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.66 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.75 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.79 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.37 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.09 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.65 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.79 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.60 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.73 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.52 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.95 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.46 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.25 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.08 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.87 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.57 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 5.88 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.63 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.00 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 WR reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.35 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 20.26 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 26.68 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.20 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 15.80 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.56 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.50 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.47 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 9.10 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 222.10 | 180-280 | ok |
| fog | Trades a season (about 90) | 105.70 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.15 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 8.92 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 13.48 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -17.88 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 60.66 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.20 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.40 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.00 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.00 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.15 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.50 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.80 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.25 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.57 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.58 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.77 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 69.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.17 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.77 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.05 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.74 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.10 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.89 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.82 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.68 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.26 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.86 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 305.60 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 51.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.60 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.81 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.66 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 10.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 7.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.04 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.35 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.11 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.5 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.88 | 26.71 | 16.27 | 3.71 | 0 | 39 | 8.91 | 69.17 | 16 | 0 | 93.45 | 10.22 | 0 | 940 | 89 | 9 | 389 (32, 10) |
| 2029 | 25.88 | 26.52 | 14.39 | 3.36 | 0 | 38 | 9.56 | 69.24 | 14 | 0 | 92.25 | 9.56 | 0 | 1159 | 62 | 4 | 261 (28, 6) |
| 2030 | 25.95 | 26.53 | 13.97 | 3.3 | 0 | 38 | 9.53 | 69.33 | 15 | 0 | 89.4 | 9.49 | 0 | 1165 | 57 | 6 | 258 (27, 4) |
| 2031 | 26.09 | 26.69 | 12.32 | 3.36 | 0 | 39 | 9.53 | 69.4 | 12 | 0 | 91.02 | 13.45 | 0 | 1119 | 66 | 5 | 334 (26, 3) |
| 2032 | 26.32 | 26.87 | 12.21 | 3.48 | 1 | 40 | 8.31 | 69.55 | 10 | 0 | 88.67 | 12.32 | 0 | 1189 | 70 | 5 | 315 (27, 3) |
| 2033 | 26.52 | 27.06 | 11.62 | 3.71 | 0 | 38 | 9 | 69.61 | 8 | 0 | 89.85 | 11.68 | 0 | 1217 | 72 | 7 | 319 (27, 3) |
| 2034 | 26.55 | 27.05 | 12.91 | 3.01 | 0 | 39 | 9.75 | 69.45 | 10 | 0 | 90.08 | 11.79 | 0 | 1245 | 77 | 5 | 343 (27, 3) |
| 2035 | 26.41 | 27.04 | 13.15 | 2.36 | 0 | 38 | 10.47 | 69.21 | 9 | 0 | 88.84 | 11.72 | 0 | 1267 | 73 | 5 | 335 (28, 3) |
| 2036 | 26.58 | 27.22 | 16.16 | 2.42 | 0 | 39 | 8.66 | 69.19 | 8 | 0 | 88.37 | 12.51 | 0 | 1364 | 77 | 3 | 338 (27, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 8-11, aggressive >= 13. Over 10 seasons: 222.1 claims and 105.7 trades a season; 46.15 % of acquisitions worse than the read (mean read minus truth -0.37).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 66 | 4.88 | 2.24 | 470 | 37.45 | -1.45 |
| middle | 110 | 6.74 | 3.95 | 1175 | 45.7 | -0.45 |
| aggressive | 70 | 10.14 | 5.9 | 1123 | 50.93 | 0.15 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 88 | 26 | 1 | 27 | 0 | 9 | 12 | 0 | 0, 0 |
| 2029 | 61 | 12 | 1 | 33 | 0 | 4 | 8 | 8 | 0, 0 |
| 2030 | 57 | 17 | 0 | 31 | 1 | 5 | 21 | 22 | 0, 0 |
| 2031 | 64 | 19 | 2 | 28 | 2 | 3 | 14 | 3 | 2, 0 |
| 2032 | 65 | 20 | 5 | 40 | 0 | 5 | 8 | 7 | 0, 0 |
| 2033 | 70 | 24 | 2 | 31 | 0 | 7 | 9 | 7 | 0, 0 |
| 2034 | 75 | 25 | 2 | 32 | 1 | 4 | 6 | 11 | 0, 0 |
| 2035 | 67 | 17 | 6 | 35 | 0 | 5 | 2 | 9 | 0, 0 |
| 2036 | 73 | 16 | 4 | 26 | 0 | 3 | 5 | 11 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 120 | 4.74 | 4.27 | 1.39 | 3.18 | 5.07 | 79.2 / 26.8 |
| DL | 235 | 9.36 | 8.1 | 1.73 | 4.61 | 8.13 | 83.8 / 27.6 |
| Edge | 113 | 7.33 | 5.62 | 2.12 | 3.71 | 7.3 | 78.8 / 27.8 |
| FB | 34 | 0.79 | 0.69 | 0.41 | 0.65 | 0.61 | 75.8 / 29.2 |
| K | 39 | 1.63 | 1.48 | 0.78 | 1.55 | 1.35 | 81.4 / 32.6 |
| LB | 79 | 4.19 | 3.55 | 0.88 | 2.82 | 3.79 | 81.2 / 27.6 |
| LS | 61 | 0.58 | 0.54 | 0.35 | 0.52 | 0.39 | 74.8 / 30.6 |
| OL | 319 | 7.78 | 6.85 | 1.27 | 3 | 7.8 | 87.4 / 31.2 |
| P | 77 | 1.17 | 1.11 | 0.61 | 1.04 | 1.07 | 84.6 / 33.6 |
| QB | 91 | 6.05 | 5.46 | 1.81 | 4.7 | 8.08 | 77.2 / 26.8 |
| RB | 30 | 3.11 | 2.55 | 0.82 | 2.67 | 3.78 | 80 / 27.6 |
| S | 132 | 4.22 | 3.36 | 1.1 | 2.02 | 3.91 | 79.2 / 29 |
| TE | 89 | 4.6 | 3.94 | 0.81 | 2.54 | 4.41 | 84.8 / 30.4 |
| WR | 197 | 10.18 | 8.7 | 1.56 | 3.6 | 8.52 | 82.6 / 27 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 13 | 19 |
| 2029 | 9 | 9 | 25 |
| 2030 | 8 | 5 | 15 |
| 2031 | 12 | 7 | 35 |
| 2032 | 10 | 14 | 15 |
| 2033 | 10 | 12 | 19 |
| 2034 | 8 | 15 | 16 |
| 2035 | 3 | 14 | 26 |
| 2036 | 10 | 14 | 13 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 212 | 17.11 | 37 | 170 | 2 | 0 | 0 | 0 | 3 |
| 2029 | 191 | 6.91 | 26 | 160 | 0 | 0 | 1 | 0 | 4 |
| 2030 | 183 | 0.18 | 24 | 145 | 1 | 0 | 1 | 2 | 10 |
| 2031 | 155 | 0.48 | 22 | 108 | 3 | 3 | 1 | 2 | 16 |
| 2032 | 150 | 5.83 | 14 | 117 | 4 | 4 | 0 | 1 | 10 |
| 2033 | 165 | 0.55 | 9 | 127 | 3 | 2 | 5 | 5 | 14 |
| 2034 | 191 | 2.4 | 13 | 152 | 3 | 2 | 1 | 2 | 18 |
| 2035 | 206 | 8.02 | 12 | 141 | 12 | 1 | 3 | 2 | 35 |
| 2036 | 219 | 4.77 | 16 | 189 | 6 | 0 | 2 | 1 | 5 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.06 | 0.43 | 0.74 | 0 | -0.27 | -0.05 | 0.27 | 10.35 | 6.24 | -4.97 | -12.7 | 0 | 0 (0) |
| 2029 | 0.07 | 0.46 | 0.8 | 0 | -0.23 | -0.03 | -0 | 11.01 | 5.35 | -3.71 | -13.58 | 0 | 0 (0) |
| 2030 | 0.09 | 0.47 | 0.81 | 0 | -0.22 | -0.03 | -0.07 | 11.03 | 5.92 | -3.23 | -14.59 | 0 | 0 (0) |
| 2031 | 0.07 | 0.45 | 0.79 | 0 | -0.21 | -0.01 | 0.04 | 10.88 | 6.26 | -3.86 | -14.27 | 0 | 0 (0) |
| 2032 | 0.15 | 0.46 | 0.79 | 0 | -0.25 | -0.03 | -0.01 | 9.43 | 7.19 | -2.81 | -14.61 | 0 | 0 (0) |
| 2033 | 0.06 | 0.41 | 0.74 | 0 | -0.24 | -0.04 | -0.04 | 10.39 | 7.24 | -3.22 | -15.17 | 0 | 0 (0) |
| 2034 | -0.16 | 0.39 | 0.72 | 0 | -0.28 | -0.04 | -0.04 | 11.31 | 6.57 | -4.22 | -14.58 | 0 | 0 (0) |
| 2035 | -0.24 | 0.42 | 0.75 | 0 | -0.25 | -0.03 | -0.01 | 12.08 | 6.33 | -3.75 | -15.78 | 0 | 0 (0) |
| 2036 | -0.02 | 0.43 | 0.8 | 0 | -0.27 | -0.04 | 0.01 | 9.92 | 6.48 | -3.41 | -13.94 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.59 |
| DL | 26.41 |
| Edge | 26.17 |
| FB | 25.5 |
| K | 26.61 |
| LB | 25.38 |
| LS | 28.24 |
| OL | 27.04 |
| P | 27.42 |
| QB | 29.07 |
| RB | 25.57 |
| S | 26.53 |
| ST | 27.4 |
| TE | 27.47 |
| WR | 26.47 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 34 | 2.93 | 1.22 |
| DL | 68 | 7.65 | 2.15 |
| Edge | 28 | 3.69 | 1.76 |
| FB | 9 | 0.66 | 0.47 |
| K | 10 | 1.45 | 1.08 |
| LB | 14 | 1.18 | 0.51 |
| LS | 7 | 0.49 | 0.42 |
| OL | 68 | 5.18 | 1.41 |
| P | 10 | 0.66 | 0.57 |
| QB | 20 | 4.5 | 1.98 |
| RB | 14 | 2.52 | 0.53 |
| S | 38 | 3.58 | 1.21 |
| TE | 29 | 3.46 | 0.97 |
| WR | 53 | 6.5 | 1.64 |
