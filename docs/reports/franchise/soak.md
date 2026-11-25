# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.46 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.03 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.28 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.75 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.21 | 1-2.5 | ok |
| ages | Oldest active | 38.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.64 | 25-25.8 | ok |
| ages | LS mean age | 29.17 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.64 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.96 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=97) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=59) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=42) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=65) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=80) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=33) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=82) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=51) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=81) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.04 | 88-99 | ok |
| cap | Restructures per team a season | 1.18 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 81.11 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 66.54 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 48.49 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 5.20 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 4.18 | 3-30 | ok |
| contracts | Escalators earned a season | 13.40 | 1-60 | ok |
| contracts | Role terms broken a season | 7.20 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 3.51 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.74 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.05 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 17.80 | 1-40 | ok |
| contracts | No-trade clauses in force | 9.60 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 31.36 | 50-85 | **watch** |
| grades | Signing grades A (%) | 35.22 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 33.42 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 55.10 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 83.04 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | -0.10 | 0-40 | **watch** |
| grades | GM records spread (sd of mean final step) | 0.56 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.22 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 70.32 | 50-90 | ok |
| agents | Clients per agent, most | 59.40 | 15-60 | ok |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.39 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.57 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.00 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.57 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 74.60 | 50-90 | ok |
| agents | Close agents per team | 0.36 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 5.04 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 88.89 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 55.07 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 79.62 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 39.50 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 56.33 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 77.53 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 69.44 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 66.04 | 50-95 | ok |
| roster | Stashes a season (league) | 192.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 2.25 | 0-5 | ok |
| fapool | In-season signings from the pool per team a season | 5.34 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.47 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.87 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.43 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 80.25 | 3-80 | **watch** |
| fapool | Of them aged 31+ (%) | 58.26 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 43.52 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 95.98 | 70-100 | ok |
| fapool | Futures deals per team | 5.58 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 37.25 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.20 | 3.5-5 | **watch** |
| direction | Direction changes per AI team a season | 0.40 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 11.86 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 0.87 | 1-1e+09 | **watch** |
| nagging | Minor / Moderate injuries rolled nagging (%) | 22.23 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.72 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.62 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 3.34 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 5.00 | 0-12 | ok |
| relations | Practice fights per team a season | 3.65 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.40 | 0-1 | ok |
| relations | Notable good ties per player | 1.75 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.42 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.46 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.29 | 0-0.3 | ok |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.60 | 0-30 | ok |
| room | Team leaders per team | 2.18 | 1.2-2.6 | ok |
| room | Rookies who are Team leaders | 0.00 | 0-0 | ok |
| room | Teams with one Team leader or none (%) | 26.25 | 5-35 | ok |
| room | Team leaders aged 26-32 (%) | 86.86 | 55-100 | ok |
| room | Team leaders who are stars, QBs or 4+ season veterans (%) | 100.00 | 70-100 | ok |
| room | Toxic rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Electric rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Chemistry share, high-continuity teams minus low | 0.15 | 0.08-0.5 | ok |
| room | Room measures' points a game, best team minus worst | 2.22 | 2-7 | ok |
| room | Players Happy (%) | 4.47 | 15-35 | **watch** |
| room | Players Content (%) | 95.14 | 35-55 | **watch** |
| room | Players Unsettled (%) | 0.39 | 10-26 | **watch** |
| room | Players Unhappy (%) | 0.00 | 4-14 | **watch** |
| room | Players Checked out (%) | 0.00 | 1-6 | **watch** |
| promises | Promises made per team a season | 18.81 | 0.5-6 | **watch** |
| promises | Kept (% of judged) | 89.46 | 55-95 | ok |
| promises | Broken after he met it (% of met conditional promises) | 5.74 | 0-5 | **watch** |
| promises | Conditional promises met (%) | 27.48 | 40-60 | **watch** |
| promises | Credibility, lowest team (now) | 82.00 | 15-70 | **watch** |
| promises | Credibility, highest team (now) | 100.00 | 50-99 | **watch** |
| talks | One-on-ones per team a week | 2.06 | 1-3 | ok |
| talks | Lands (%): reassure | 69.90 | 40-70 | ok |
| talks | Lands (%): explain | 79.43 | 40-70 | **watch** |
| talks | Lands (%): praise | 63.87 | 40-70 | ok |
| talks | Lands (%): challenge | 92.06 | 40-70 | **watch** |
| talks | Lands (%): promise | 83.55 | 40-70 | **watch** |
| talks | Team meetings per team a season | 3.81 | 1-6 | ok |
| mentoring | Young players with a mentor, AI teams (%) | 15.84 | 40-70 | **watch** |
| mentoring | League work ethic mean, change over the window | 0.14 | -0.5-0.5 | ok |
| mentoring | League professionalism mean, change over the window | -0.12 | -0.5-0.5 | ok |
| mentoring | Trait drifts past their season limit | 0.00 | 0-0 | ok |
| mentoring | Season drift used, share of the limit at week 1 (%) | 17.45 | 0-60 | ok |
| injuredlist | Return designations per team a season | 4.12 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 1.71 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 14.37 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.28 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 3.00 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 23.75 | 10-30 | ok |
| gm | The most common label (% of GMs) | 29.38 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 3.00 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.42 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 92.31 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.92 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 32.43 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 43.51 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.80 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.42 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 6.05 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.07 | 0-100 | ok |
| fa | Visits declined (%) | 15.04 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 66.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 14.06 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 68.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 31.80 | 25-40 | ok |
| churn | Cap dumps a year | 8.80 | 2-6 | **watch** |
| churn | All trades a year | 109.40 | 85-110 | ok |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.10 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.23 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 16.60 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 34.00 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 13.40 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 0.87 | 0-0.9 | ok |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1119.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.20 | 2-6 | **watch** |
| owner | GMs fired a year | 5.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.30 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.01 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.64 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.74 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.86 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.66 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.52 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.30 | 0.3-0.5 | ok |
| wear | QB peak wear, full-time starters | 0.36 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.56 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.68 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.96 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.95 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 19.82 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 42.52 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.40 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 1.00 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.71 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.20 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.90 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 92.02 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 153.03 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.05 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.74 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.91 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.66 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.73 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.74 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.45 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.14 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.77 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.87 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.72 | 0.35-0.65 | **watch** |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 6.70 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.66 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 QB reaching free agency (%) | 11.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 Edge reaching free agency (%) | 9.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.29 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 24.38 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 10.86 | 15-1e+18 | **watch** |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.26 | 0.3-1e+18 | **watch** |
| league | Deadline-day trades | 15.60 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.36 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.76 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.27 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 5.60 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 222.10 | 180-280 | ok |
| fog | Trades a season (about 90) | 109.40 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.56 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.16 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 15.32 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -10.71 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 49.23 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.24 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.28 | 60-72 | ok |
| health | Rostered players rated 90+ | 8.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.25 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.80 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.20 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.00 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.60 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.25 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -0.68 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.91 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.01 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 70.20 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.44 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.81 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.22 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.81 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.12 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.95 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.72 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.67 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.25 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.94 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 300.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 53.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.34 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.83 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.00 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 10.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| trend | Mean age change a season | 0.06 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.41 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.07 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.5 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.92 | 26.77 | 16.39 | 4.3 | 0 | 38 | 8.84 | 69.2 | 15 | 0 | 93.75 | 10.69 | 0 | 895 | 100 | 9 | 400 (32, 10) |
| 2029 | 25.86 | 26.59 | 14.45 | 3.42 | 0 | 38 | 9.5 | 69.28 | 14 | 0 | 92.75 | 9.93 | 0 | 1134 | 61 | 5 | 226 (28, 6) |
| 2030 | 25.93 | 26.58 | 13.27 | 3.71 | 0 | 37 | 9.66 | 69.34 | 15 | 0 | 90.57 | 11.14 | 0 | 1013 | 70 | 4 | 277 (26, 3) |
| 2031 | 26.13 | 26.64 | 12.74 | 3.71 | 0 | 37 | 9.09 | 69.51 | 14 | 0 | 91.96 | 13.65 | 0 | 1082 | 67 | 10 | 303 (26, 3) |
| 2032 | 26.31 | 26.78 | 12.21 | 3.89 | 0 | 38 | 8.81 | 69.43 | 12 | 0 | 90.46 | 13.95 | 0 | 1043 | 71 | 4 | 304 (27, 3) |
| 2033 | 26.38 | 27 | 10.67 | 2.89 | 0 | 38 | 9.53 | 69.23 | 5 | 0 | 91.49 | 13.67 | 0 | 1162 | 72 | 5 | 350 (27, 3) |
| 2034 | 26.55 | 27.05 | 12.15 | 2.59 | 0 | 39 | 9.88 | 69.42 | 8 | 0 | 92.35 | 13.33 | 0 | 1155 | 92 | 7 | 325 (27, 3) |
| 2035 | 26.48 | 27.12 | 13.74 | 2.18 | 0 | 39 | 10.59 | 69.25 | 9 | 0 | 89.78 | 15.37 | 0 | 1106 | 85 | 8 | 326 (27, 3) |
| 2036 | 26.56 | 27.18 | 17.63 | 2.18 | 0 | 39 | 9.38 | 69.05 | 8 | 0 | 91.1 | 14 | 0 | 1131 | 68 | 7 | 325 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-11, aggressive >= 14. Over 10 seasons: 222.1 claims and 109.4 trades a season; 46.56 % of acquisitions worse than the read (mean read minus truth -0.28).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 78 | 4.35 | 2.92 | 567 | 34.74 | -1.4 |
| middle | 93 | 7.51 | 3.76 | 1048 | 49.24 | -0.13 |
| aggressive | 66 | 7.98 | 5.45 | 887 | 50.06 | 0.07 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 95 | 26 | 5 | 26 | 0 | 9 | 8 | 1 | 0, 0 |
| 2029 | 59 | 12 | 2 | 31 | 0 | 5 | 5 | 2 | 0, 0 |
| 2030 | 68 | 17 | 2 | 44 | 2 | 2 | 19 | 11 | 0, 0 |
| 2031 | 63 | 15 | 4 | 30 | 1 | 9 | 16 | 2 | 1, 0 |
| 2032 | 69 | 24 | 2 | 41 | 1 | 3 | 4 | 8 | 0, 0 |
| 2033 | 61 | 10 | 11 | 34 | 2 | 3 | 8 | 2 | 0, 0 |
| 2034 | 80 | 21 | 12 | 26 | 0 | 7 | 1 | 2 | 0, 0 |
| 2035 | 69 | 10 | 16 | 35 | 0 | 8 | 5 | 4 | 0, 0 |
| 2036 | 65 | 18 | 3 | 23 | 0 | 7 | 8 | 2 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 112 | 7.84 | 6.08 | 1.03 | 3.22 | 6.68 | 83 / 27.6 |
| DL | 234 | 8.52 | 7.33 | 1.04 | 3.78 | 8.59 | 84.6 / 27.6 |
| Edge | 110 | 7.24 | 5.7 | 1.3 | 3.68 | 7.82 | 80 / 27.6 |
| FB | 29 | 0.67 | 0.6 | 0.39 | 0.61 | 0.58 | 74.6 / 29.2 |
| K | 33 | 1.54 | 1.27 | 0.44 | 1.25 | 1.34 | 81.2 / 31.6 |
| LB | 136 | 4.01 | 3.43 | 0.52 | 2.14 | 3.77 | 80.8 / 28.4 |
| LS | 45 | 0.61 | 0.57 | 0.37 | 0.54 | 0.4 | 76.4 / 31.4 |
| OL | 265 | 6.26 | 5.65 | 1.04 | 2.74 | 5.32 | 81.2 / 27.8 |
| P | 48 | 1.08 | 0.99 | 0.65 | 0.93 | 1.06 | 84.6 / 33.4 |
| QB | 50 | 6.47 | 5.16 | 1.34 | 4.07 | 7.35 | 76.4 / 29.2 |
| RB | 32 | 5.25 | 4.01 | 0.63 | 4.24 | 4.89 | 83.6 / 26.8 |
| S | 131 | 5.99 | 4.73 | 0.77 | 1.8 | 4.81 | 82.4 / 28.2 |
| TE | 81 | 2.95 | 2.03 | 0.51 | 1.1 | 2.54 | 77.2 / 30 |
| WR | 188 | 10.07 | 8.62 | 1.27 | 3.86 | 9.03 | 84 / 28.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 13 | 19 |
| 2029 | 12 | 9 | 20 |
| 2030 | 9 | 5 | 15 |
| 2031 | 17 | 9 | 22 |
| 2032 | 17 | 9 | 20 |
| 2033 | 12 | 13 | 16 |
| 2034 | 5 | 16 | 15 |
| 2035 | 13 | 10 | 17 |
| 2036 | 13 | 13 | 13 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 194 | 16.5 | 33 | 159 | 0 | 0 | 0 | 0 | 2 |
| 2029 | 194 | 6.31 | 26 | 139 | 2 | 0 | 0 | 1 | 26 |
| 2030 | 138 | 3.39 | 22 | 108 | 0 | 0 | 2 | 2 | 4 |
| 2031 | 132 | 3.76 | 13 | 107 | 2 | 2 | 0 | 2 | 6 |
| 2032 | 131 | 9.31 | 9 | 111 | 0 | 0 | 0 | 2 | 9 |
| 2033 | 136 | 9.73 | 11 | 117 | 0 | 0 | 1 | 3 | 4 |
| 2034 | 119 | 11.19 | 6 | 110 | 0 | 0 | 1 | 0 | 2 |
| 2035 | 166 | 11.17 | 1 | 146 | 3 | 0 | 1 | 2 | 13 |
| 2036 | 170 | 10.6 | 12 | 147 | 0 | 0 | 1 | 2 | 8 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.09 | 0.43 | 0.73 | 0 | -0.25 | -0.04 | 0.27 | 10.26 | 6.6 | -5.31 | -12.61 | 0 | 0 (0) |
| 2029 | 0.09 | 0.45 | 0.79 | 0 | -0.21 | -0.03 | 0.02 | 10.89 | 5.86 | -3.17 | -14.51 | 0 | 0 (0) |
| 2030 | 0.06 | 0.48 | 0.81 | 0 | -0.22 | -0.03 | -0.08 | 11.2 | 5.8 | -3.02 | -14.88 | 0 | 0 (0) |
| 2031 | 0.17 | 0.44 | 0.8 | 0 | -0.22 | -0.02 | 0.02 | 10.43 | 6.2 | -2.61 | -14.88 | 0 | 0 (0) |
| 2032 | -0.08 | 0.45 | 0.77 | 0 | -0.25 | -0.03 | -0.01 | 10.02 | 7.37 | -2.83 | -15.58 | 0 | 0 (0) |
| 2033 | -0.2 | 0.41 | 0.74 | 0 | -0.25 | -0.04 | -0.03 | 10.91 | 7.99 | -4.05 | -15.87 | 0 | 0 (0) |
| 2034 | 0.19 | 0.38 | 0.71 | 0 | -0.27 | -0.03 | -0.02 | 11.43 | 7.87 | -3.74 | -16.14 | 0 | 0 (0) |
| 2035 | -0.17 | 0.39 | 0.73 | 0 | -0.26 | -0.03 | -0.03 | 12.25 | 7.43 | -3.63 | -17.02 | 0 | 0 (0) |
| 2036 | -0.21 | 0.41 | 0.76 | 0 | -0.3 | -0.04 | 0 | 10.63 | 7.36 | -3.57 | -15.45 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.74 |
| DL | 26.56 |
| Edge | 26.22 |
| FB | 25.65 |
| K | 27.61 |
| LB | 25.36 |
| LS | 27.43 |
| OL | 26.74 |
| P | 27.07 |
| QB | 28.69 |
| RB | 25.5 |
| S | 26.24 |
| ST | 27.33 |
| TE | 27.68 |
| WR | 26.84 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 25 | 3.42 | 1.02 |
| DL | 59 | 5.63 | 1.4 |
| Edge | 24 | 3.76 | 1.64 |
| FB | 5 | 0.5 | 0.52 |
| K | 8 | 0.84 | 0.4 |
| LB | 29 | 2.31 | 0.54 |
| LS | 10 | 0.51 | 0.39 |
| OL | 49 | 5.35 | 1 |
| P | 6 | 0.68 | 0.62 |
| QB | 13 | 2.85 | 0.75 |
| RB | 8 | 4.34 | 2.52 |
| S | 22 | 2.46 | 0.6 |
| TE | 36 | 2.77 | 0.59 |
| WR | 40 | 7.57 | 1.38 |
