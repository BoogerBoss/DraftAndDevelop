# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.44 | 26.2-26.9 | ok |
| ages | Starters' mean age | 27.00 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.31 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.90 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.22 | 1-2.5 | ok |
| ages | Oldest active | 38.60 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.00 | 1-4 | **watch** |
| ages | RB mean age | 25.48 | 25-25.8 | ok |
| ages | LS mean age | 29.13 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.68 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.92 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=97) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=56) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=52) | 26.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=64) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=83) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=30) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=81) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=62) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=83) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 91.16 | 88-99 | ok |
| cap | Restructures per team a season | 1.07 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 86.73 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 69.13 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 47.12 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 5.60 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.69 | 3-30 | ok |
| contracts | Escalators earned a season | 15.40 | 1-60 | ok |
| contracts | Role terms broken a season | 7.80 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 4.48 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.69 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.60 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.08 | 1-1.06 | **watch** |
| churn | Practice-squad players poached a season | 19.40 | 1-40 | ok |
| contracts | No-trade clauses in force | 7.60 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 32.68 | 50-85 | **watch** |
| grades | Signing grades A (%) | 35.63 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 31.69 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 54.96 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 79.90 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 0.60 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.67 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.38 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 70.02 | 50-90 | ok |
| agents | Clients per agent, most | 58.40 | 15-60 | ok |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.39 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.49 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 9.87 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.51 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 78.64 | 50-90 | ok |
| agents | Close agents per team | 0.21 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 6.67 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 63.16 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 26.06 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 80.13 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 42.50 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 53.89 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 75.56 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 62.04 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 67.63 | 50-95 | ok |
| roster | Stashes a season (league) | 191.50 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 1.75 | 0-5 | ok |
| fapool | In-season signings from the pool per team a season | 5.45 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.49 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.92 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.41 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 82.75 | 3-80 | **watch** |
| fapool | Of them aged 31+ (%) | 59.82 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 41.39 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 95.34 | 70-100 | ok |
| fapool | Futures deals per team | 6.25 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 35.63 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.40 | 3.5-5 | **watch** |
| direction | Direction changes per AI team a season | 0.40 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 34.72 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 0.64 | 1-1e+09 | **watch** |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.56 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 2.25 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.53 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 3.97 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 6.00 | 0-12 | ok |
| relations | Practice fights per team a season | 3.58 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.44 | 0-1 | ok |
| relations | Notable good ties per player | 1.78 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.43 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.57 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.37 | 0-0.3 | **watch** |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.56 | 0-30 | ok |
| room | Team leaders per team | 2.20 | 1.2-2.6 | ok |
| room | Rookies who are Team leaders | 0.00 | 0-0 | ok |
| room | Teams with one Team leader or none (%) | 23.13 | 5-35 | ok |
| room | Team leaders aged 26-32 (%) | 85.78 | 55-100 | ok |
| room | Team leaders who are stars, QBs or 4+ season veterans (%) | 100.00 | 70-100 | ok |
| room | Toxic rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Electric rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Chemistry share, high-continuity teams minus low | 0.17 | 0.08-0.5 | ok |
| room | Room measures' points a game, best team minus worst | 2.24 | 2-7 | ok |
| room | Players Happy (%) | 4.39 | 15-35 | **watch** |
| room | Players Content (%) | 95.12 | 35-55 | **watch** |
| room | Players Unsettled (%) | 0.48 | 10-26 | **watch** |
| room | Players Unhappy (%) | 0.01 | 4-14 | **watch** |
| room | Players Checked out (%) | 0.00 | 1-6 | **watch** |
| promises | Promises made per team a season | 19.63 | 0.5-6 | **watch** |
| promises | Kept (% of judged) | 86.26 | 55-95 | ok |
| promises | Broken after he met it (% of met conditional promises) | 7.94 | 0-5 | **watch** |
| promises | Conditional promises met (%) | 22.18 | 40-60 | **watch** |
| promises | Credibility, lowest team (now) | 90.00 | 15-70 | **watch** |
| promises | Credibility, highest team (now) | 100.00 | 50-99 | **watch** |
| talks | One-on-ones per team a week | 2.31 | 1-3 | ok |
| talks | Lands (%): reassure | 66.50 | 40-70 | ok |
| talks | Lands (%): explain | 75.72 | 40-70 | **watch** |
| talks | Lands (%): praise | 64.73 | 40-70 | ok |
| talks | Lands (%): challenge | 90.86 | 40-70 | **watch** |
| talks | Lands (%): promise | 83.18 | 40-70 | **watch** |
| talks | Team meetings per team a season | 3.67 | 1-6 | ok |
| mentoring | Young players with a mentor, AI teams (%) | 14.84 | 40-70 | **watch** |
| mentoring | League work ethic mean, change over the window | 0.15 | -0.5-0.5 | ok |
| mentoring | League professionalism mean, change over the window | 0.09 | -0.5-0.5 | ok |
| mentoring | Trait drifts past their season limit | 0.00 | 0-0 | ok |
| mentoring | Season drift used, share of the limit at week 1 (%) | 17.77 | 0-60 | ok |
| escalation | Minor breaks per team a season | 5.19 | 4-8 | ok |
| escalation | Major breaks per team a season | 1.74 | 1-3 | ok |
| escalation | Extreme breaks per team a season | 0.17 | 0-0.5 | ok |
| escalation | Breaks by a player who broke in the last 6 weeks (%) | 10.12 | 0-15 | ok |
| escalation | Good events per team a season | 3.06 | 2-5 | ok |
| escalation | Ultimatums per team a season | 0.40 | 0-1 | ok |
| escalation | Holdouts turned public trade demands (league a season) | 0.00 | 0-4 | ok |
| approval | Words in use league-wide: players (of 5) | 3.60 | 3-5 | ok |
| approval | Words in use league-wide: staff (of 5) | 3.20 | 3-5 | ok |
| approval | Words in use league-wide: media (of 5) | 3.00 | 3-5 | ok |
| approval | Teams whose Players word differs from buy-in's (%) | 32.50 | 15-60 | ok |
| injuredlist | Return designations per team a season | 4.04 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 2.13 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 15.17 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.28 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 2.75 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 25.00 | 10-30 | ok |
| gm | The most common label (% of GMs) | 27.50 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 3.20 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.65 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 100.00 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.93 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 33.41 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 41.18 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.77 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.79 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 7.11 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.08 | 0-100 | ok |
| fa | Visits declined (%) | 16.83 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 46.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 14.28 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 64.80 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 32.20 | 25-40 | ok |
| churn | Cap dumps a year | 8.20 | 2-6 | **watch** |
| churn | All trades a year | 105.20 | 85-110 | ok |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.06 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.16 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 16.80 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 31.80 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 9.00 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 1.28 | 0-0.9 | **watch** |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1119.00 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.80 | 2-6 | **watch** |
| owner | GMs fired a year | 4.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.23 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 94.80 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.36 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.84 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.24 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.82 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.54 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.32 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.72 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.87 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.86 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.80 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 45.62 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 0.60 | 1-8 | **watch** |
| joint | Joint-practice brawls a camp, league-wide | 0.00 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.90 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.79 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.20 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.90 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.96 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.61 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 92.53 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.70 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.89 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.63 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.73 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.97 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.53 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 84.81 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.06 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.87 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.58 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 7.89 | 10-70 | **watch** |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.66 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 96.97 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 3.80 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.28 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 20.58 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 27.29 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.44 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 15.90 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.84 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.07 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Questionable players who play (%) | 65.67 | 65-75 | ok |
| league | Doubtful players who play (%) | 24.89 | 20-30 | ok |
| league | Out players who play (never) | 0.00 | 0-0 | ok |
| league | Designations a step off, poor doctor (Diagnosis 7 or less, %) | 16.00 | 15-20 | ok |
| league | Designations a step off, good doctor (Diagnosis 14 or more, %) | 1.62 | 0-5 | ok |
| league | Needs filled twice in one week, in season (a season) | 6.80 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 232.10 | 180-280 | ok |
| fog | Trades a season (about 90) | 104.50 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.42 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 6.69 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 12.67 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -10.58 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 51.08 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.24 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.28 | 60-72 | ok |
| health | Rostered players rated 90+ | 8.40 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.90 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.85 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.25 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.90 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -0.25 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | -1.00 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 1.01 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.57 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 68.60 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.83 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.93 | 0.8-1.2 | ok |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.07 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.95 | 0.5-0.9 | **watch** |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 0.96 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.89 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.65 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.65 | 0.65-1.05 | **watch** |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.09 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.98 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 287.40 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.00 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.46 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.76 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 2.52 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 7.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| trend | Mean age change a season | 0.01 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.40 | -0.4-0.4 | **watch** |
| trend | Mean overall change a season | -0.21 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.5 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.93 | 26.77 | 16.8 | 4.13 | 0 | 38 | 8.94 | 69.26 | 16 | 0 | 93.97 | 10.59 | 0 | 906 | 76 | 7 | 396 (32, 10) |
| 2029 | 25.81 | 26.53 | 14.21 | 3.36 | 0 | 38 | 9.81 | 69.12 | 14 | 0 | 92.04 | 10.2 | 0 | 1156 | 65 | 5 | 225 (28, 6) |
| 2030 | 25.88 | 26.39 | 12.68 | 3.18 | 0 | 38 | 9.75 | 69.22 | 16 | 0 | 89.58 | 11.62 | 0 | 1025 | 75 | 3 | 271 (27, 4) |
| 2031 | 26.14 | 26.65 | 13.38 | 3.66 | 0 | 38 | 9.25 | 69.49 | 13 | 0 | 90.88 | 11.46 | 0 | 1067 | 72 | 8 | 301 (26, 3) |
| 2032 | 26.39 | 26.84 | 13.03 | 3.54 | 0 | 39 | 7.94 | 69.73 | 10 | 0 | 91.05 | 15.5 | 0 | 1081 | 71 | 3 | 331 (26, 3) |
| 2033 | 26.45 | 27.03 | 11.32 | 3.66 | 0 | 39 | 9.22 | 69.45 | 8 | 0 | 91.4 | 13.85 | 0 | 1106 | 69 | 6 | 303 (27, 3) |
| 2034 | 26.48 | 26.94 | 12.15 | 2.77 | 0 | 38 | 10.34 | 69.26 | 7 | 0 | 92.34 | 14.32 | 0 | 1141 | 86 | 9 | 331 (28, 3) |
| 2035 | 26.43 | 27.06 | 13.68 | 2.36 | 0 | 38 | 11 | 69.12 | 8 | 0 | 91.34 | 13.19 | 0 | 1127 | 64 | 11 | 367 (28, 3) |
| 2036 | 26.47 | 27.14 | 16.39 | 2.18 | 0 | 39 | 9.88 | 68.83 | 9 | 0 | 89.67 | 14.54 | 0 | 1140 | 75 | 5 | 350 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 9-12, aggressive >= 14. Over 10 seasons: 232.1 claims and 104.5 trades a season; 46.42 % of acquisitions worse than the read (mean read minus truth -0.38).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 90 | 4.87 | 2.62 | 674 | 37.54 | -1.13 |
| middle | 109 | 8.21 | 4.32 | 1366 | 46.12 | -0.47 |
| aggressive | 68 | 9.25 | 4.93 | 964 | 50.21 | -0.08 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 75 | 22 | 1 | 24 | 0 | 7 | 9 | 1 | 0, 0 |
| 2029 | 62 | 11 | 3 | 29 | 0 | 5 | 8 | 1 | 0, 0 |
| 2030 | 74 | 13 | 1 | 43 | 0 | 3 | 23 | 13 | 0, 0 |
| 2031 | 67 | 27 | 5 | 28 | 1 | 7 | 11 | 4 | 0, 0 |
| 2032 | 67 | 12 | 4 | 41 | 0 | 3 | 3 | 7 | 0, 0 |
| 2033 | 62 | 23 | 7 | 32 | 0 | 6 | 10 | 0 | 0, 0 |
| 2034 | 70 | 21 | 16 | 28 | 0 | 9 | 5 | 3 | 0, 0 |
| 2035 | 61 | 12 | 3 | 30 | 0 | 11 | 2 | 4 | 1, 0 |
| 2036 | 64 | 16 | 11 | 30 | 0 | 5 | 5 | 0 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 102 | 7.59 | 6.14 | 1.19 | 4 | 6.53 | 83.2 / 27.4 |
| DL | 255 | 10.72 | 8.74 | 1.16 | 4.42 | 8.91 | 86.2 / 28.2 |
| Edge | 107 | 11.15 | 9.08 | 1.4 | 4.98 | 9.43 | 82.8 / 28 |
| FB | 27 | 0.79 | 0.7 | 0.41 | 0.77 | 0.63 | 77.2 / 29.4 |
| K | 33 | 1.83 | 1.43 | 0.56 | 1.31 | 1.63 | 84.6 / 32 |
| LB | 114 | 4.29 | 3.42 | 0.57 | 1.78 | 3.68 | 81.4 / 29.4 |
| LS | 33 | 0.55 | 0.52 | 0.39 | 0.52 | 0.43 | 79 / 32.2 |
| OL | 278 | 7.74 | 6.42 | 1.15 | 3.22 | 8 | 87.8 / 30.8 |
| P | 75 | 1.12 | 0.99 | 0.64 | 0.83 | 1.04 | 84.8 / 33.8 |
| QB | 60 | 7.07 | 5.51 | 1.27 | 4.13 | 7.84 | 77.4 / 28.6 |
| RB | 25 | 4.51 | 2.98 | 0.55 | 2.93 | 4.21 | 82.2 / 26.4 |
| S | 114 | 5.55 | 4.51 | 0.92 | 2.2 | 4.39 | 81.2 / 27.6 |
| TE | 70 | 3.43 | 2.66 | 0.75 | 1.95 | 3.33 | 81.2 / 30 |
| WR | 157 | 7.48 | 5.87 | 1.33 | 2.91 | 7.22 | 81.2 / 27 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 13 | 18 |
| 2029 | 10 | 8 | 25 |
| 2030 | 5 | 4 | 21 |
| 2031 | 10 | 8 | 32 |
| 2032 | 10 | 14 | 12 |
| 2033 | 13 | 11 | 23 |
| 2034 | 9 | 13 | 12 |
| 2035 | 9 | 9 | 17 |
| 2036 | 9 | 11 | 11 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 201 | 13.51 | 39 | 159 | 0 | 0 | 0 | 0 | 3 |
| 2029 | 198 | 6.38 | 27 | 156 | 0 | 0 | 0 | 2 | 13 |
| 2030 | 149 | 4.96 | 20 | 114 | 1 | 0 | 0 | 3 | 11 |
| 2031 | 122 | 2.81 | 12 | 100 | 0 | 0 | 1 | 4 | 5 |
| 2032 | 139 | 0.51 | 9 | 123 | 0 | 0 | 0 | 1 | 6 |
| 2033 | 136 | 5.56 | 11 | 104 | 0 | 1 | 0 | 3 | 17 |
| 2034 | 136 | 6.56 | 9 | 124 | 0 | 0 | 1 | 0 | 2 |
| 2035 | 155 | 4.55 | 4 | 137 | 2 | 0 | 0 | 0 | 12 |
| 2036 | 161 | 13.4 | 11 | 141 | 0 | 0 | 1 | 3 | 5 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.15 | 0.42 | 0.74 | 0 | -0.26 | -0.04 | 0.28 | 10.38 | 6.42 | -5.04 | -12.75 | 0 | 0 (0) |
| 2029 | -0.14 | 0.46 | 0.81 | 0 | -0.21 | -0.02 | -0.01 | 11.23 | 5.16 | -3.34 | -14.22 | 0 | 0 (0) |
| 2030 | 0.1 | 0.49 | 0.83 | 0 | -0.2 | -0.02 | -0.06 | 11.29 | 5.68 | -2.87 | -15.04 | 0 | 0 (0) |
| 2031 | 0.28 | 0.43 | 0.78 | 0 | -0.22 | -0.02 | 0.04 | 10.58 | 7.48 | -3.23 | -15.57 | 0 | 0 (0) |
| 2032 | 0.23 | 0.45 | 0.78 | 0 | -0.25 | -0.02 | 0.03 | 9.09 | 7.84 | -3.38 | -14.3 | 0 | 0 (0) |
| 2033 | -0.28 | 0.41 | 0.75 | 0 | -0.26 | -0.03 | -0.02 | 10.58 | 7.36 | -3.41 | -15.66 | 0 | 0 (0) |
| 2034 | -0.18 | 0.4 | 0.72 | 0 | -0.27 | -0.04 | -0.05 | 11.9 | 7.47 | -4.06 | -16.25 | 0 | 0 (0) |
| 2035 | -0.14 | 0.41 | 0.74 | 0 | -0.26 | -0.03 | -0.01 | 12.64 | 6.89 | -3.98 | -16.53 | 0 | 0 (0) |
| 2036 | -0.29 | 0.42 | 0.79 | 0 | -0.26 | -0.03 | 0.04 | 11.16 | 6.52 | -3.62 | -15.3 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.66 |
| DL | 26.4 |
| Edge | 26.11 |
| FB | 25.41 |
| K | 26.5 |
| LB | 25.05 |
| LS | 27.63 |
| OL | 26.73 |
| P | 26.92 |
| QB | 29.04 |
| RB | 25.44 |
| S | 26.37 |
| ST | 26.98 |
| TE | 27.58 |
| WR | 26.5 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 28 | 4.27 | 0.86 |
| DL | 48 | 8.22 | 1.46 |
| Edge | 25 | 5.91 | 2.01 |
| FB | 7 | 0.46 | 0.41 |
| K | 4 | 0.96 | 0.84 |
| LB | 24 | 2.33 | 0.89 |
| LS | 5 | 0.44 | 0.46 |
| OL | 53 | 4.83 | 1.28 |
| P | 13 | 0.74 | 0.57 |
| QB | 9 | 1.27 | 0.57 |
| RB | 8 | 1.07 | 0.49 |
| S | 25 | 3.91 | 1.15 |
| TE | 23 | 1.42 | 0.78 |
| WR | 37 | 4.62 | 1.34 |
