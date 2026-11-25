# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.47 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.99 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 13.51 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 3.04 | 3-6 | ok |
| ages | Share aged 35+ (%) | 1.26 | 1-2.5 | ok |
| ages | Oldest active | 39.40 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.40 | 1-4 | **watch** |
| ages | RB mean age | 25.56 | 25-25.8 | ok |
| ages | LS mean age | 29.60 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.51 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 4.95 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=94) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=63) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=49) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=69) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=86) | 27.50 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=32) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=77) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=63) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=56) | 27.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=85) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 90.33 | 88-99 | ok |
| cap | Restructures per team a season | 1.03 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 2.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 79.06 | 75-85 | ok |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 67.75 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 56.47 | 45-55 | **watch** |
| contracts | Market resets a season (a position's biggest deal new) | 6.80 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.80 | 3-30 | ok |
| contracts | Escalators earned a season | 12.40 | 1-60 | ok |
| contracts | Role terms broken a season | 10.80 | 1-10 | **watch** |
| fa | Verbal agreements that fell through (%) | 4.84 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.82 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.40 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.03 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 18.60 | 1-40 | ok |
| contracts | No-trade clauses in force | 14.20 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 30.89 | 50-85 | **watch** |
| grades | Signing grades A (%) | 36.19 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 32.92 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 55.55 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 84.03 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | -1.95 | 0-40 | **watch** |
| grades | GM records spread (sd of mean final step) | 0.89 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.41 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 71.38 | 50-90 | ok |
| agents | Clients per agent, most | 62.00 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.39 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.49 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.13 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.65 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 77.14 | 50-90 | ok |
| agents | Close agents per team | 0.24 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 1.21 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 86.67 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 37.58 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 73.78 | 75-100 | **watch** |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 40.00 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 54.43 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 84.88 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 74.70 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 66.11 | 50-95 | ok |
| roster | Stashes a season (league) | 192.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 5.50 | 0-5 | **watch** |
| fapool | In-season signings from the pool per team a season | 5.66 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.46 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 3.06 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.42 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 82.25 | 3-80 | **watch** |
| fapool | Of them aged 31+ (%) | 58.05 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 40.71 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 96.55 | 70-100 | ok |
| fapool | Futures deals per team | 5.41 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 41.18 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.40 | 3.5-5 | **watch** |
| direction | Direction changes per AI team a season | 0.47 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 38.75 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 0.75 | 1-1e+09 | **watch** |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.14 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.80 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.51 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 3.56 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 6.00 | 0-12 | ok |
| relations | Practice fights per team a season | 3.16 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.29 | 0-1 | ok |
| relations | Notable good ties per player | 1.76 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.39 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.48 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.32 | 0-0.3 | **watch** |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.58 | 0-30 | ok |
| room | Team leaders per team | 2.06 | 1.2-2.6 | ok |
| room | Rookies who are Team leaders | 0.00 | 0-0 | ok |
| room | Teams with one Team leader or none (%) | 33.75 | 5-35 | ok |
| room | Team leaders aged 26-32 (%) | 87.11 | 55-100 | ok |
| room | Team leaders who are stars, QBs or 4+ season veterans (%) | 100.00 | 70-100 | ok |
| room | Toxic rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Electric rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Chemistry share, high-continuity teams minus low | 0.17 | 0.08-0.5 | ok |
| room | Room measures' points a game, best team minus worst | 2.09 | 2-7 | ok |
| room | Players Happy (%) | 4.41 | 15-35 | **watch** |
| room | Players Content (%) | 94.99 | 35-55 | **watch** |
| room | Players Unsettled (%) | 0.60 | 10-26 | **watch** |
| room | Players Unhappy (%) | 0.00 | 4-14 | **watch** |
| room | Players Checked out (%) | 0.00 | 1-6 | **watch** |
| promises | Promises made per team a season | 19.90 | 0.5-6 | **watch** |
| promises | Kept (% of judged) | 85.57 | 55-95 | ok |
| promises | Broken after he met it (% of met conditional promises) | 12.50 | 0-5 | **watch** |
| promises | Conditional promises met (%) | 21.88 | 40-60 | **watch** |
| promises | Credibility, lowest team (now) | 80.00 | 15-70 | **watch** |
| promises | Credibility, highest team (now) | 100.00 | 50-99 | **watch** |
| talks | One-on-ones per team a week | 2.29 | 1-3 | ok |
| talks | Lands (%): reassure | 67.51 | 40-70 | ok |
| talks | Lands (%): explain | 76.21 | 40-70 | **watch** |
| talks | Lands (%): praise | 62.65 | 40-70 | ok |
| talks | Lands (%): challenge | 93.79 | 40-70 | **watch** |
| talks | Lands (%): promise | 83.16 | 40-70 | **watch** |
| talks | Team meetings per team a season | 3.73 | 1-6 | ok |
| mentoring | Young players with a mentor, AI teams (%) | 16.75 | 40-70 | **watch** |
| mentoring | League work ethic mean, change over the window | 0.10 | -0.5-0.5 | ok |
| mentoring | League professionalism mean, change over the window | -0.01 | -0.5-0.5 | ok |
| mentoring | Trait drifts past their season limit | 0.00 | 0-0 | ok |
| mentoring | Season drift used, share of the limit at week 1 (%) | 17.76 | 0-60 | ok |
| escalation | Minor breaks per team a season | 5.43 | 4-8 | ok |
| escalation | Major breaks per team a season | 1.98 | 1-3 | ok |
| escalation | Extreme breaks per team a season | 0.16 | 0-0.5 | ok |
| escalation | Breaks by a player who broke in the last 6 weeks (%) | 13.30 | 0-15 | ok |
| escalation | Good events per team a season | 3.09 | 2-5 | ok |
| escalation | Ultimatums per team a season | 0.45 | 0-1 | ok |
| escalation | Holdouts turned public trade demands (league a season) | 0.00 | 0-4 | ok |
| injuredlist | Return designations per team a season | 4.22 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 1.85 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 15.55 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.25 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 2.75 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 28.75 | 10-30 | ok |
| gm | The most common label (% of GMs) | 28.13 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 2.40 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.52 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 90.91 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.81 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 34.43 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 47.90 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.82 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.49 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 7.59 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.08 | 0-100 | ok |
| fa | Visits declined (%) | 17.31 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 53.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 14.19 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 73.60 | 40-70 | **watch** |
| churn | Pick trades a year (draft weekend and pick-only) | 33.00 | 25-40 | ok |
| churn | Cap dumps a year | 10.60 | 2-6 | **watch** |
| churn | All trades a year | 117.20 | 85-110 | **watch** |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.12 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.10 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 20.80 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 39.40 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 14.60 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 1.30 | 0-0.9 | **watch** |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1164.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 6.40 | 2-6 | **watch** |
| owner | GMs fired a year | 6.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.28 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.23 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.06 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.79 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 36.80 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.50 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.56 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.62 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.58 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.48 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.60 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.97 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.92 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.28 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 41.90 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 1.00 | 1-8 | ok |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.76 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.68 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.86 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.49 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 90.12 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.40 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 94.99 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.47 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.51 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.56 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.59 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.52 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.86 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.46 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.27 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 92.57 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.92 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.55 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 10.77 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.60 | 0.6-0.98 | **watch** |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 96.97 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.20 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 QB reaching free agency (%) | 13.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 6.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.57 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 22.84 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 9.36 | 15-1e+18 | **watch** |
| ai | Trades a season: aggressive fifth minus cautious fifth | 1.51 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 15.10 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.91 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.87 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.56 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 7.60 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 227.20 | 180-280 | ok |
| fog | Trades a season (about 90) | 108.00 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.84 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 7.29 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 10.76 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -10.70 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 51.02 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.21 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.32 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.40 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.30 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.10 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 56.85 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.50 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 0.26 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.92 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -1.03 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 67.60 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 72.77 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.74 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.10 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.76 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.19 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.95 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.62 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.68 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.19 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.99 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 301.00 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 54.20 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.33 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.66 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 1.39 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 7.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 2.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.07 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.26 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.08 | -0.1-0.1 | ok |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.5 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.87 | 26.67 | 16.51 | 3.89 | 0 | 38 | 9.06 | 69.11 | 15 | 0 | 92.78 | 11.35 | 0 | 903 | 84 | 7 | 399 (32, 10) |
| 2029 | 25.89 | 26.57 | 14.45 | 3.89 | 0 | 38 | 9.47 | 69.13 | 13 | 0 | 89.59 | 10.86 | 0 | 1163 | 54 | 3 | 237 (27, 5) |
| 2030 | 25.92 | 26.42 | 13.15 | 3.13 | 0 | 38 | 9.19 | 69.32 | 14 | 0 | 87.7 | 13.83 | 0 | 1056 | 76 | 4 | 268 (26, 4) |
| 2031 | 26.12 | 26.75 | 12.15 | 3.54 | 0 | 39 | 9.09 | 69.48 | 12 | 0 | 90.62 | 12.89 | 0 | 1109 | 53 | 6 | 292 (26, 3) |
| 2032 | 26.31 | 26.8 | 12.21 | 3.77 | 0 | 38 | 9.22 | 69.44 | 11 | 0 | 92.6 | 13.89 | 0 | 1133 | 70 | 2 | 337 (27, 3) |
| 2033 | 26.44 | 26.9 | 10.73 | 3.48 | 0 | 39 | 8.69 | 69.45 | 8 | 0 | 91.2 | 13.46 | 0 | 1175 | 72 | 5 | 298 (27, 4) |
| 2034 | 26.48 | 26.9 | 11.73 | 2.48 | 1 | 40 | 10.22 | 69.22 | 10 | 0 | 90.26 | 12.64 | 0 | 1208 | 87 | 9 | 352 (27, 3) |
| 2035 | 26.51 | 27.15 | 14.98 | 2.54 | 1 | 41 | 10 | 69.4 | 10 | 0 | 89.05 | 15.04 | 0 | 1204 | 95 | 9 | 336 (27, 3) |
| 2036 | 26.61 | 27.21 | 17.92 | 2.95 | 0 | 39 | 9.44 | 69.08 | 9 | 0 | 88.56 | 15.93 | 0 | 1102 | 97 | 7 | 324 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 7, middle 10-12, aggressive >= 14. Over 10 seasons: 227.2 claims and 108 trades a season; 46.84 % of acquisitions worse than the read (mean read minus truth -0.33).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 69 | 4.07 | 2.88 | 480 | 39.38 | -0.93 |
| middle | 96 | 7.63 | 4.17 | 1132 | 48.76 | -0.33 |
| aggressive | 73 | 9.1 | 5.14 | 1039 | 50.14 | 0.09 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 79 | 24 | 5 | 26 | 0 | 7 | 10 | 0 | 0, 0 |
| 2029 | 54 | 15 | 0 | 29 | 0 | 3 | 6 | 5 | 0, 0 |
| 2030 | 75 | 27 | 1 | 37 | 1 | 3 | 18 | 12 | 0, 0 |
| 2031 | 47 | 12 | 6 | 29 | 1 | 5 | 15 | 1 | 1, 0 |
| 2032 | 66 | 24 | 4 | 38 | 0 | 2 | 7 | 3 | 0, 0 |
| 2033 | 63 | 17 | 9 | 35 | 1 | 4 | 7 | 4 | 0, 0 |
| 2034 | 75 | 20 | 12 | 30 | 0 | 9 | 1 | 8 | 0, 0 |
| 2035 | 81 | 19 | 14 | 32 | 1 | 8 | 3 | 3 | 0, 0 |
| 2036 | 83 | 24 | 14 | 30 | 0 | 7 | 9 | 4 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 113 | 5.68 | 4.65 | 1.12 | 3.12 | 5.91 | 80.6 / 27.2 |
| DL | 205 | 11.21 | 8.45 | 1.24 | 3.62 | 10.36 | 87.6 / 28.4 |
| Edge | 90 | 4.88 | 4.32 | 1.37 | 3.47 | 6.24 | 76.8 / 29.4 |
| FB | 33 | 0.81 | 0.69 | 0.39 | 0.7 | 0.64 | 76.8 / 29.4 |
| K | 56 | 1.62 | 1.41 | 0.53 | 1.3 | 1.44 | 82.2 / 33 |
| LB | 99 | 3.73 | 3.12 | 0.6 | 2.08 | 3.56 | 79.8 / 28.2 |
| LS | 48 | 0.56 | 0.52 | 0.35 | 0.52 | 0.42 | 77.4 / 31.8 |
| OL | 264 | 8.88 | 7.23 | 1.19 | 3.17 | 8.3 | 88.2 / 30 |
| P | 56 | 1.2 | 1.09 | 0.67 | 1 | 1.07 | 85.4 / 33.8 |
| QB | 66 | 6.61 | 5.01 | 1.27 | 3.45 | 7.45 | 76.4 / 31.4 |
| RB | 31 | 3.68 | 2.7 | 0.58 | 2.58 | 3.8 | 80 / 27 |
| S | 129 | 6.04 | 5.09 | 0.93 | 2.06 | 4.87 | 82 / 27 |
| TE | 72 | 4.23 | 3.04 | 0.6 | 1.63 | 4.18 | 83.6 / 31.2 |
| WR | 152 | 9.85 | 8.82 | 1.29 | 3.61 | 9.15 | 83.6 / 26.8 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 10 | 20 |
| 2029 | 13 | 8 | 23 |
| 2030 | 8 | 6 | 10 |
| 2031 | 13 | 10 | 35 |
| 2032 | 11 | 10 | 24 |
| 2033 | 8 | 8 | 18 |
| 2034 | 9 | 13 | 13 |
| 2035 | 10 | 12 | 14 |
| 2036 | 13 | 9 | 9 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 200 | 11.95 | 40 | 154 | 0 | 0 | 0 | 1 | 5 |
| 2029 | 194 | 9.34 | 18 | 170 | 0 | 0 | 0 | 0 | 6 |
| 2030 | 156 | 3.5 | 13 | 142 | 0 | 0 | 1 | 0 | 0 |
| 2031 | 133 | 3.09 | 15 | 109 | 2 | 1 | 1 | 2 | 3 |
| 2032 | 125 | 1.11 | 10 | 96 | 1 | 1 | 0 | 3 | 14 |
| 2033 | 131 | 5.76 | 11 | 103 | 1 | 1 | 3 | 1 | 11 |
| 2034 | 141 | 0.6 | 8 | 121 | 0 | 0 | 0 | 3 | 9 |
| 2035 | 161 | 11.96 | 6 | 136 | 1 | 0 | 1 | 2 | 15 |
| 2036 | 166 | 9.15 | 9 | 152 | 0 | 0 | 0 | 0 | 5 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | -0 | 0.43 | 0.73 | 0 | -0.25 | -0.03 | 0.25 | 10.51 | 6.42 | -5.11 | -12.96 | 0 | 0 (0) |
| 2029 | 0.02 | 0.46 | 0.81 | 0 | -0.23 | -0.03 | -0.01 | 10.87 | 5.35 | -3.26 | -13.94 | 0 | 0 (0) |
| 2030 | 0.19 | 0.48 | 0.83 | 0 | -0.21 | -0.03 | -0.07 | 10.71 | 6.15 | -3.11 | -14.57 | 0 | 0 (0) |
| 2031 | 0.16 | 0.45 | 0.8 | 0 | -0.22 | -0.02 | -0.03 | 10.4 | 6.67 | -2.93 | -14.96 | 0 | 0 (0) |
| 2032 | -0.04 | 0.45 | 0.74 | 0 | -0.22 | -0.03 | 0.02 | 10.45 | 7.56 | -3.67 | -15.35 | 0 | 0 (0) |
| 2033 | 0.02 | 0.42 | 0.74 | 0 | -0.23 | -0.03 | -0 | 10.01 | 7.78 | -3.65 | -15.02 | 0 | 0 (0) |
| 2034 | -0.24 | 0.38 | 0.72 | 0 | -0.26 | -0.04 | -0.02 | 11.82 | 6.89 | -3.61 | -16.13 | 0 | 0 (0) |
| 2035 | 0.18 | 0.4 | 0.75 | 0 | -0.28 | -0.04 | 0.02 | 11.57 | 7.5 | -3.75 | -15.98 | 0 | 0 (0) |
| 2036 | -0.32 | 0.4 | 0.76 | 0 | -0.31 | -0.04 | 0.02 | 10.71 | 7.28 | -3.93 | -15.21 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.58 |
| DL | 26.35 |
| Edge | 26.33 |
| FB | 26.38 |
| K | 27.5 |
| LB | 25.34 |
| LS | 29.13 |
| OL | 26.86 |
| P | 27.51 |
| QB | 29.31 |
| RB | 25.61 |
| S | 26.27 |
| ST | 27.91 |
| TE | 27.62 |
| WR | 26.79 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 23 | 3.68 | 1.08 |
| DL | 54 | 9.49 | 1.42 |
| Edge | 22 | 4.13 | 1.63 |
| FB | 7 | 0.51 | 0.39 |
| K | 14 | 1.06 | 0.46 |
| LB | 18 | 1.88 | 0.38 |
| LS | 3 | 0.41 | 0.41 |
| OL | 50 | 4.95 | 0.82 |
| P | 9 | 0.67 | 0.57 |
| QB | 10 | 4.86 | 0.83 |
| RB | 9 | 1.92 | 0.74 |
| S | 31 | 5.54 | 1.15 |
| TE | 12 | 1.49 | 0.82 |
| WR | 36 | 5.84 | 1.24 |
