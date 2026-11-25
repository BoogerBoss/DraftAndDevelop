# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.45 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.98 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.87 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.76 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.18 | 1-2.5 | ok |
| ages | Oldest active | 38.20 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.50 | 25-25.8 | ok |
| ages | LS mean age | 29.18 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.33 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.90 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=80) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=70) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=44) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=60) | 26.50 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=82) | 27.50 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=86) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=66) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=90) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.85 | 88-99 | ok |
| cap | Restructures per team a season | 0.71 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.60 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 1.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 82.03 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 71.64 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 47.68 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 5.20 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.34 | 3-30 | ok |
| contracts | Escalators earned a season | 14.00 | 1-60 | ok |
| contracts | Role terms broken a season | 11.20 | 1-10 | **watch** |
| fa | Verbal agreements that fell through (%) | 6.25 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.89 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.05 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 16.00 | 1-40 | ok |
| contracts | No-trade clauses in force | 5.80 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 31.99 | 50-85 | **watch** |
| grades | Signing grades A (%) | 35.84 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 32.17 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 55.43 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 80.74 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 0.96 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.68 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.64 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 72.03 | 50-90 | ok |
| agents | Clients per agent, most | 63.20 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.39 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.33 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.15 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.49 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 78.48 | 50-90 | ok |
| agents | Close agents per team | 0.18 | 0.2-6 | **watch** |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 1.69 | 1.2-10 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 84.56 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 38.00 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 62.00 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 83.87 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 73.61 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 70.23 | 50-95 | ok |
| roster | Stashes a season (league) | 192.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 3.25 | 0-5 | ok |
| fapool | In-season signings from the pool per team a season | 5.59 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.44 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.98 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.41 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.04 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 76.00 | 3-80 | ok |
| fapool | Of them aged 31+ (%) | 55.59 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 42.63 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 96.17 | 70-100 | ok |
| fapool | Futures deals per team | 6.30 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 37.55 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.60 | 3.5-5 | ok |
| direction | Direction changes per AI team a season | 0.48 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 29.17 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 1.13 | 1-1e+09 | ok |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.13 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.95 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.55 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 5.63 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 5.00 | 0-12 | ok |
| relations | Practice fights per team a season | 3.89 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.47 | 0-1 | ok |
| relations | Notable good ties per player | 1.77 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.47 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.53 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.31 | 0-0.3 | **watch** |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.57 | 0-30 | ok |
| room | Team leaders per team | 2.03 | 1.2-2.6 | ok |
| room | Rookies who are Team leaders | 0.00 | 0-0 | ok |
| room | Teams with one Team leader or none (%) | 30.00 | 5-35 | ok |
| room | Team leaders aged 26-32 (%) | 85.89 | 55-100 | ok |
| room | Team leaders who are stars, QBs or 4+ season veterans (%) | 100.00 | 70-100 | ok |
| room | Toxic rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Electric rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Chemistry share, high-continuity teams minus low | 0.19 | 0.08-0.5 | ok |
| room | Room measures' points a game, best team minus worst | 2.30 | 2-7 | ok |
| room | Players Happy (%) | 3.73 | 15-35 | **watch** |
| room | Players Content (%) | 95.74 | 35-55 | **watch** |
| room | Players Unsettled (%) | 0.53 | 10-26 | **watch** |
| room | Players Unhappy (%) | 0.00 | 4-14 | **watch** |
| room | Players Checked out (%) | 0.00 | 1-6 | **watch** |
| promises | Promises made per team a season | 19.15 | 0.5-6 | **watch** |
| promises | Kept (% of judged) | 88.17 | 55-95 | ok |
| promises | Broken after he met it (% of met conditional promises) | 2.86 | 0-5 | ok |
| promises | Conditional promises met (%) | 20.75 | 40-60 | **watch** |
| promises | Credibility, lowest team (now) | 92.00 | 15-70 | **watch** |
| promises | Credibility, highest team (now) | 100.00 | 50-99 | **watch** |
| talks | One-on-ones per team a week | 2.11 | 1-3 | ok |
| talks | Lands (%): reassure | 66.55 | 40-70 | ok |
| talks | Lands (%): explain | 78.03 | 40-70 | **watch** |
| talks | Lands (%): praise | 65.58 | 40-70 | ok |
| talks | Lands (%): challenge | 93.67 | 40-70 | **watch** |
| talks | Lands (%): promise | 83.12 | 40-70 | **watch** |
| talks | Team meetings per team a season | 3.63 | 1-6 | ok |
| injuredlist | Return designations per team a season | 4.19 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 0.93 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 15.06 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.28 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 3.50 | 0.2-3 | **watch** |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 35.00 | 10-30 | **watch** |
| gm | The most common label (% of GMs) | 23.13 | 5-25 | ok |
| gm | GMs whose labels changed a season | 2.60 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.08 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 42.86 | 50-100 | **watch** |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.89 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 33.14 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 43.65 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.81 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 9.08 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 7.42 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.10 | 0-100 | ok |
| fa | Visits declined (%) | 17.00 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 13.65 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 79.80 | 40-70 | **watch** |
| churn | Pick trades a year (draft weekend and pick-only) | 32.60 | 25-40 | ok |
| churn | Cap dumps a year | 9.20 | 2-6 | **watch** |
| churn | All trades a year | 121.60 | 85-110 | **watch** |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.11 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.22 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 24.00 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 40.80 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 17.20 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 1.17 | 0-0.9 | **watch** |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1141.20 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.20 | 2-6 | ok |
| owner | GMs fired a year | 5.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.32 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.00 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.34 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.83 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.20 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.82 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.40 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.61 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.54 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.78 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.71 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.82 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.38 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.02 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.20 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.98 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.70 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.08 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.71 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.50 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.71 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.07 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.62 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.79 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.61 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.70 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.52 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.74 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.51 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.26 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.05 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.93 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.65 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 8.96 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.64 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.00 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 4.20 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 9.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.48 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 21.31 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 29.92 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.43 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 18.10 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.83 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.75 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.48 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 9.00 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 227.90 | 180-280 | ok |
| fog | Trades a season (about 90) | 115.50 | 75-110 | **watch** |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.25 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 4.49 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 7.11 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -10.61 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 48.64 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.20 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.34 | 60-72 | ok |
| health | Rostered players rated 90+ | 8.20 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.45 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.55 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.25 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.88 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -0.68 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 1.02 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.87 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.86 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.83 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.35 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.97 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 0.98 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.90 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.72 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.66 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.26 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.03 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 308.60 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 49.60 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.41 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.81 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.45 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 13.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 2.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.07 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.36 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.02 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.5 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.92 | 26.77 | 16.39 | 4.3 | 0 | 38 | 8.84 | 69.2 | 15 | 0 | 93.75 | 10.69 | 0 | 895 | 100 | 9 | 400 (32, 10) |
| 2029 | 25.81 | 26.54 | 14.33 | 3.54 | 0 | 38 | 9.91 | 68.98 | 14 | 0 | 90.46 | 11.21 | 0 | 1162 | 54 | 5 | 226 (28, 6) |
| 2030 | 25.9 | 26.48 | 13.03 | 3.18 | 0 | 38 | 9.41 | 69.3 | 18 | 0 | 89.91 | 11.42 | 0 | 1022 | 73 | 3 | 270 (26, 3.5) |
| 2031 | 26.08 | 26.74 | 12.85 | 3.42 | 0 | 37 | 9.38 | 69.47 | 14 | 0 | 91.36 | 13.89 | 0 | 1080 | 74 | 6 | 309 (27, 3) |
| 2032 | 26.26 | 26.81 | 11.26 | 3.42 | 0 | 37 | 8.81 | 69.36 | 10 | 0 | 89.84 | 13.43 | 0 | 1126 | 72 | 5 | 323 (27, 3) |
| 2033 | 26.45 | 26.83 | 11.03 | 3.48 | 0 | 38 | 9.28 | 69.35 | 4 | 0 | 90.43 | 15.13 | 0 | 1118 | 83 | 5 | 305 (27, 3) |
| 2034 | 26.5 | 27.04 | 11.73 | 2.42 | 0 | 38 | 9.25 | 69.39 | 11 | 0 | 91.75 | 14.21 | 0 | 1168 | 90 | 4 | 353 (27, 3) |
| 2035 | 26.48 | 27.04 | 13.09 | 2.24 | 0 | 39 | 10.44 | 69.33 | 9 | 0 | 89.81 | 14.7 | 0 | 1147 | 103 | 6 | 347 (28, 3) |
| 2036 | 26.58 | 27.17 | 17.22 | 2.24 | 0 | 39 | 8.88 | 69.26 | 7 | 0 | 87.44 | 10.77 | 0 | 1147 | 97 | 6 | 354 (27, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 8, middle 10-12, aggressive >= 14. Over 10 seasons: 227.9 claims and 115.5 trades a season; 46.25 % of acquisitions worse than the read (mean read minus truth -0.32).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 92 | 5.91 | 3.4 | 857 | 40.14 | -1 |
| middle | 104 | 7.38 | 4.24 | 1208 | 50.17 | 0.06 |
| aggressive | 79 | 7.9 | 5.9 | 1090 | 47.25 | -0.06 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 95 | 26 | 5 | 26 | 0 | 9 | 8 | 1 | 0, 0 |
| 2029 | 54 | 12 | 0 | 32 | 1 | 4 | 5 | 3 | 0, 0 |
| 2030 | 72 | 15 | 1 | 40 | 1 | 2 | 18 | 19 | 0, 0 |
| 2031 | 68 | 22 | 6 | 25 | 1 | 5 | 13 | 5 | 1, 0 |
| 2032 | 68 | 24 | 4 | 45 | 0 | 5 | 8 | 9 | 0, 0 |
| 2033 | 76 | 20 | 7 | 31 | 0 | 5 | 7 | 5 | 0, 0 |
| 2034 | 77 | 24 | 13 | 32 | 0 | 4 | 5 | 2 | 0, 0 |
| 2035 | 88 | 27 | 15 | 27 | 0 | 6 | 3 | 0 | 0, 0 |
| 2036 | 90 | 25 | 7 | 28 | 0 | 6 | 6 | 7 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 110 | 5.95 | 4.55 | 0.96 | 2.41 | 5.8 | 81 / 28 |
| DL | 235 | 10.39 | 8.79 | 0.98 | 3.49 | 9.06 | 85.6 / 28.6 |
| Edge | 94 | 8.52 | 6.19 | 1.55 | 3.49 | 7.77 | 80.4 / 28.4 |
| FB | 20 | 0.66 | 0.54 | 0.4 | 0.65 | 0.52 | 73 / 28 |
| K | 18 | 1.01 | 0.81 | 0.55 | 0.86 | 1.11 | 77.6 / 33.4 |
| LB | 135 | 3.81 | 3.4 | 0.7 | 2.17 | 3.74 | 81.2 / 27.8 |
| LS | 50 | 0.54 | 0.49 | 0.35 | 0.46 | 0.41 | 77.4 / 30.8 |
| OL | 270 | 7.47 | 6.25 | 1.04 | 2.51 | 6.44 | 84 / 29 |
| P | 58 | 1.11 | 1.02 | 0.6 | 0.97 | 1.05 | 84.6 / 34.2 |
| QB | 62 | 9.12 | 6.64 | 1.8 | 4 | 8.68 | 77.6 / 29.2 |
| RB | 18 | 4.01 | 2.46 | 0.56 | 2.85 | 4.28 | 81.6 / 27.8 |
| S | 121 | 6.87 | 5.45 | 0.92 | 1.74 | 5.77 | 85 / 28.8 |
| TE | 65 | 4.66 | 3.37 | 0.68 | 1.8 | 4.36 | 84.8 / 30.4 |
| WR | 168 | 9.82 | 7.15 | 1.25 | 2.49 | 8.97 | 83.6 / 27.4 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 13 | 19 |
| 2029 | 12 | 9 | 20 |
| 2030 | 9 | 5 | 13 |
| 2031 | 14 | 7 | 30 |
| 2032 | 9 | 12 | 15 |
| 2033 | 8 | 11 | 22 |
| 2034 | 11 | 12 | 13 |
| 2035 | 8 | 15 | 6 |
| 2036 | 15 | 13 | 12 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 194 | 16.5 | 33 | 159 | 0 | 0 | 0 | 0 | 2 |
| 2029 | 195 | 6.31 | 28 | 140 | 4 | 0 | 0 | 0 | 23 |
| 2030 | 131 | 3.69 | 20 | 106 | 1 | 0 | 1 | 0 | 3 |
| 2031 | 135 | 3.34 | 14 | 108 | 0 | 0 | 0 | 4 | 9 |
| 2032 | 125 | 6.28 | 12 | 101 | 1 | 1 | 1 | 1 | 8 |
| 2033 | 114 | 7.44 | 9 | 96 | 2 | 0 | 1 | 1 | 5 |
| 2034 | 128 | 7.95 | 5 | 111 | 0 | 1 | 0 | 3 | 8 |
| 2035 | 157 | 11.48 | 6 | 135 | 2 | 0 | 2 | 1 | 11 |
| 2036 | 155 | 15.22 | 3 | 138 | 5 | 1 | 0 | 0 | 8 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.09 | 0.43 | 0.73 | 0 | -0.25 | -0.04 | 0.27 | 10.26 | 6.6 | -5.31 | -12.61 | 0 | 0 (0) |
| 2029 | -0.21 | 0.45 | 0.79 | 0 | -0.2 | -0.03 | 0.02 | 11.29 | 5.63 | -3.17 | -15 | 0 | 0 (0) |
| 2030 | 0.32 | 0.48 | 0.81 | 0 | -0.2 | -0.03 | -0.06 | 10.94 | 6.64 | -3 | -15.26 | 0 | 0 (0) |
| 2031 | 0.17 | 0.45 | 0.8 | 0 | -0.23 | -0.03 | 0.04 | 10.75 | 6.51 | -3.28 | -14.85 | 0 | 0 (0) |
| 2032 | -0.1 | 0.47 | 0.77 | 0 | -0.24 | -0.03 | 0.02 | 10.01 | 7 | -3.37 | -14.73 | 0 | 0 (0) |
| 2033 | -0.02 | 0.41 | 0.73 | 0 | -0.26 | -0.04 | -0.02 | 10.63 | 7.1 | -3.4 | -15.16 | 0 | 0 (0) |
| 2034 | 0.04 | 0.39 | 0.72 | 0 | -0.26 | -0.03 | -0.03 | 10.78 | 7.9 | -3.9 | -15.52 | 0 | 0 (0) |
| 2035 | -0.06 | 0.4 | 0.73 | 0 | -0.25 | -0.03 | -0.01 | 12.1 | 6.61 | -4.09 | -15.52 | 0 | 0 (0) |
| 2036 | -0.07 | 0.41 | 0.76 | 0 | -0.27 | -0.04 | 0.01 | 10.15 | 7.42 | -3.58 | -14.93 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.87 |
| DL | 26.49 |
| Edge | 26.18 |
| FB | 26.18 |
| K | 27.19 |
| LB | 25.48 |
| LS | 27.85 |
| OL | 26.74 |
| P | 26.92 |
| QB | 28.87 |
| RB | 25.33 |
| S | 26.64 |
| ST | 27.26 |
| TE | 27.56 |
| WR | 26.81 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 21 | 2.41 | 1.36 |
| DL | 35 | 5.75 | 1.59 |
| Edge | 17 | 3.38 | 1.47 |
| FB | 4 | 0.39 | 0.39 |
| K | 3 | 0.98 | 0.86 |
| LB | 30 | 2.42 | 0.8 |
| LS | 2 | 0.42 | 0.42 |
| OL | 53 | 4.37 | 1.07 |
| P | 6 | 0.48 | 0.47 |
| QB | 11 | 7.15 | 1.25 |
| RB | 5 | 2.64 | 0.73 |
| S | 33 | 5 | 1.24 |
| TE | 13 | 1.47 | 0.75 |
| WR | 35 | 2.35 | 1.18 |
