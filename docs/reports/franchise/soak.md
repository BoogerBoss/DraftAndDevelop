# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.43 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.97 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.84 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.91 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.13 | 1-2.5 | ok |
| ages | Oldest active | 38.80 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.20 | 1-4 | **watch** |
| ages | RB mean age | 25.68 | 25-25.8 | ok |
| ages | LS mean age | 28.96 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.59 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.06 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=91) | 27.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=61) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=58) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=66) | 27.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=75) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=29) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=88) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=51) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=57) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=93) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 89.79 | 88-99 | ok |
| cap | Restructures per team a season | 0.49 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.20 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 74.99 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 65.39 | 60-70 | ok |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 52.58 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 4.80 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 3.38 | 3-30 | ok |
| contracts | Escalators earned a season | 13.60 | 1-60 | ok |
| contracts | Role terms broken a season | 9.40 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 4.69 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.84 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.04 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 18.60 | 1-40 | ok |
| contracts | No-trade clauses in force | 12.00 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 33.96 | 50-85 | **watch** |
| grades | Signing grades A (%) | 35.22 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 30.83 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 55.65 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 83.75 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 0.06 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.51 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.41 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 71.36 | 50-90 | ok |
| agents | Clients per agent, most | 61.40 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.39 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.53 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.11 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.16 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 74.88 | 50-90 | ok |
| agents | Close agents per team | 0.57 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 1.35 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 75.00 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 36.64 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 79.01 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 37.00 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 48.30 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 91.55 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 76.08 | 60-100 | ok |
| roster | Stashed cuts who cleared and came back (%) | 68.20 | 50-95 | ok |
| roster | Stashes a season (league) | 192.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 0.75 | 0-5 | ok |
| fapool | In-season signings from the pool per team a season | 5.42 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.47 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.89 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.43 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 82.25 | 3-80 | **watch** |
| fapool | Of them aged 31+ (%) | 55.02 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 43.02 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 96.35 | 70-100 | ok |
| fapool | Futures deals per team | 5.90 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 37.22 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.60 | 3.5-5 | ok |
| direction | Direction changes per AI team a season | 0.36 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 29.79 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 0.54 | 1-1e+09 | **watch** |
| nagging | Minor / Moderate injuries rolled nagging (%) | 22.23 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.82 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.69 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 2.51 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 7.00 | 0-12 | ok |
| relations | Practice fights per team a season | 3.48 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.43 | 0-1 | ok |
| relations | Notable good ties per player | 1.77 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.41 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.44 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.31 | 0-0.3 | **watch** |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.57 | 0-30 | ok |
| room | Team leaders per team | 2.08 | 1.2-2.6 | ok |
| room | Rookies who are Team leaders | 0.00 | 0-0 | ok |
| room | Teams with one Team leader or none (%) | 31.25 | 5-35 | ok |
| room | Team leaders aged 26-32 (%) | 87.94 | 55-100 | ok |
| room | Team leaders who are stars, QBs or 4+ season veterans (%) | 100.00 | 70-100 | ok |
| room | Toxic rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Electric rooms a season (league) | 0.00 | 1-2 | **watch** |
| room | Chemistry share, high-continuity teams minus low | 0.15 | 0.08-0.5 | ok |
| room | Room measures' points a game, best team minus worst | 2.13 | 2-7 | ok |
| room | Players Happy (%) | 4.29 | 15-35 | **watch** |
| room | Players Content (%) | 95.22 | 35-55 | **watch** |
| room | Players Unsettled (%) | 0.48 | 10-26 | **watch** |
| room | Players Unhappy (%) | 0.00 | 4-14 | **watch** |
| room | Players Checked out (%) | 0.00 | 1-6 | **watch** |
| promises | Promises made per team a season | 18.92 | 0.5-6 | **watch** |
| promises | Kept (% of judged) | 86.96 | 55-95 | ok |
| promises | Broken after he met it (% of met conditional promises) | 17.14 | 0-5 | **watch** |
| promises | Conditional promises met (%) | 25.64 | 40-60 | **watch** |
| promises | Credibility, lowest team (now) | 76.00 | 15-70 | **watch** |
| promises | Credibility, highest team (now) | 100.00 | 50-99 | **watch** |
| talks | One-on-ones per team a week | 2.32 | 1-3 | ok |
| talks | Lands (%): reassure | 65.04 | 40-70 | ok |
| talks | Lands (%): explain | 72.70 | 40-70 | **watch** |
| talks | Lands (%): praise | 63.56 | 40-70 | ok |
| talks | Lands (%): challenge | 88.47 | 40-70 | **watch** |
| talks | Lands (%): promise | 80.77 | 40-70 | **watch** |
| talks | Team meetings per team a season | 3.70 | 1-6 | ok |
| mentoring | Young players with a mentor, AI teams (%) | 15.49 | 40-70 | **watch** |
| mentoring | League work ethic mean, change over the window | 0.08 | -0.5-0.5 | ok |
| mentoring | League professionalism mean, change over the window | -0.01 | -0.5-0.5 | ok |
| mentoring | Trait drifts past their season limit | 0.00 | 0-0 | ok |
| mentoring | Season drift used, share of the limit at week 1 (%) | 17.37 | 0-60 | ok |
| escalation | Minor breaks per team a season | 6.00 | 4-8 | ok |
| escalation | Major breaks per team a season | 1.98 | 1-3 | ok |
| escalation | Extreme breaks per team a season | 0.20 | 0-0.5 | ok |
| escalation | Breaks by a player who broke in the last 6 weeks (%) | 13.75 | 0-15 | ok |
| escalation | Good events per team a season | 3.02 | 2-5 | ok |
| escalation | Ultimatums per team a season | 0.45 | 0-1 | ok |
| escalation | Holdouts turned public trade demands (league a season) | 0.00 | 0-4 | ok |
| approval | Words in use league-wide: players (of 5) | 3.40 | 3-5 | ok |
| approval | Words in use league-wide: staff (of 5) | 3.00 | 3-5 | ok |
| approval | Words in use league-wide: media (of 5) | 3.20 | 3-5 | ok |
| approval | Teams whose Players word differs from buy-in's (%) | 40.63 | 15-60 | ok |
| injuredlist | Return designations per team a season | 4.38 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 1.43 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 13.37 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.28 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 2.75 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 27.50 | 10-30 | ok |
| gm | The most common label (% of GMs) | 25.00 | 5-25 | ok |
| gm | GMs whose labels changed a season | 4.00 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.82 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 81.82 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.96 | 0-0.95 | **watch** |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 30.16 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 37.40 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.79 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 8.62 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 7.64 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.09 | 0-100 | ok |
| fa | Visits declined (%) | 16.70 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 26.67 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 15.04 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 70.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 32.60 | 25-40 | ok |
| churn | Cap dumps a year | 8.60 | 2-6 | **watch** |
| churn | All trades a year | 111.20 | 85-110 | **watch** |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.20 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.18 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 23.80 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 34.20 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 13.00 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 1.09 | 0-0.9 | **watch** |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1154.40 | 300-1200 | ok |
| churn | Holdouts and hold-ins a year | 5.60 | 2-6 | ok |
| owner | GMs fired a year | 5.60 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.31 | 1.3-2.6 | ok |
| business | Mean home attendance (% of capacity) | 93.86 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 14.00 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.28 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.91 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.42 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.76 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.36 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.38 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.46 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.76 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.98 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.96 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.50 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 38.74 | 40-60 | **watch** |
| joint | Joint-practice scuffles a camp, league-wide | 0.80 | 1-8 | **watch** |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.99 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.74 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 22.54 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.60 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 91.19 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.61 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.59 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.56 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.71 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.57 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.26 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.67 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 88.78 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.46 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 84.88 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.65 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.86 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.02 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.50 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 10.35 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.62 | 0.6-0.98 | ok |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 96.55 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.00 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Top-10 QB reaching free agency (%) | 8.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 4.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 7.00 | 0-5 | **watch** |
| ai | Top-10 Edge reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Top-10 LT reaching free agency (%) | 3.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.48 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 22.85 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 14.66 | 15-1e+18 | **watch** |
| ai | Trades a season: aggressive fifth minus cautious fifth | 2.09 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 16.30 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.38 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 8.79 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.35 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 6.70 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 220.30 | 180-280 | ok |
| fog | Trades a season (about 90) | 106.30 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.02 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 9.22 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 11.47 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -10.87 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 50.23 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.25 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.16 | 60-72 | ok |
| health | Rostered players rated 90+ | 7.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.50 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.50 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.40 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.00 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.70 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -1.82 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.19 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.55 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.90 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 64.80 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 73.14 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.69 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.01 | 0.8-1.2 | ok |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.83 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 1.19 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.76 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.66 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.82 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.10 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 0.80 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 298.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 55.80 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.43 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.78 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 1.73 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 1.00 | 2-4 | **watch** |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 11.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 6.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.26 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.21 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.5 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.92 | 26.77 | 16.8 | 4.07 | 0 | 37 | 8.78 | 69.11 | 15 | 0 | 92.11 | 11.98 | 0 | 917 | 87 | 9 | 399 (32, 10) |
| 2029 | 25.83 | 26.58 | 14.21 | 4.07 | 0 | 38 | 9.72 | 69.06 | 14 | 0 | 92.29 | 12.09 | 0 | 1108 | 51 | 10 | 251 (28, 6) |
| 2030 | 25.94 | 26.62 | 13.62 | 3.54 | 0 | 38 | 9.59 | 69.3 | 16 | 0 | 90.82 | 12.06 | 0 | 1056 | 72 | 4 | 276 (26.5, 4) |
| 2031 | 26.06 | 26.71 | 12.38 | 3.42 | 0 | 39 | 9.66 | 69.23 | 13 | 0 | 91.66 | 13.09 | 0 | 1081 | 67 | 4 | 298 (26, 3) |
| 2032 | 26.36 | 26.83 | 12.15 | 3.77 | 1 | 40 | 8.31 | 69.63 | 10 | 0 | 93.09 | 14.79 | 0 | 1081 | 96 | 5 | 300 (27, 3) |
| 2033 | 26.38 | 27 | 10.2 | 3.13 | 0 | 38 | 9.28 | 69.32 | 6 | 0 | 91.8 | 15.08 | 0 | 1132 | 66 | 7 | 338 (27, 3) |
| 2034 | 26.47 | 26.93 | 12.03 | 2.48 | 0 | 39 | 10.44 | 69.07 | 6 | 0 | 89.52 | 16.09 | 0 | 1185 | 74 | 4 | 336 (27, 3) |
| 2035 | 26.46 | 27.11 | 13.68 | 2.36 | 0 | 39 | 10.06 | 69.09 | 7 | 0 | 88.35 | 13.7 | 0 | 1155 | 68 | 5 | 289 (28, 3) |
| 2036 | 26.47 | 27 | 16.16 | 2.83 | 0 | 38 | 9.84 | 68.71 | 9 | 0 | 86.19 | 15.55 | 0 | 1219 | 89 | 7 | 321 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 9-11, aggressive >= 13. Over 10 seasons: 220.3 claims and 106.3 trades a season; 46.02 % of acquisitions worse than the read (mean read minus truth -0.37).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 67 | 4.07 | 2.31 | 428 | 39.72 | -1.09 |
| middle | 71 | 6.76 | 3.99 | 763 | 43.77 | -0.5 |
| aggressive | 86 | 10.23 | 5.37 | 1342 | 51.19 | 0.19 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 84 | 24 | 3 | 25 | 0 | 9 | 8 | 2 | 0, 0 |
| 2029 | 50 | 14 | 1 | 32 | 1 | 9 | 8 | 5 | 0, 0 |
| 2030 | 69 | 12 | 3 | 36 | 1 | 3 | 16 | 8 | 0, 0 |
| 2031 | 64 | 11 | 3 | 24 | 0 | 4 | 15 | 5 | 1, 0 |
| 2032 | 84 | 25 | 12 | 43 | 0 | 5 | 5 | 2 | 0, 0 |
| 2033 | 62 | 25 | 4 | 28 | 0 | 7 | 7 | 2 | 0, 0 |
| 2034 | 63 | 24 | 11 | 32 | 0 | 4 | 4 | 5 | 0, 0 |
| 2035 | 55 | 15 | 13 | 30 | 0 | 5 | 6 | 1 | 1, 0 |
| 2036 | 86 | 30 | 3 | 30 | 0 | 7 | 8 | 6 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 141 | 8.31 | 6.89 | 1.16 | 3.17 | 6.3 | 82.4 / 27.6 |
| DL | 240 | 8.26 | 6.97 | 0.87 | 3.66 | 8.66 | 85.2 / 30.6 |
| Edge | 117 | 9.71 | 6.69 | 1.54 | 3.09 | 9.1 | 82 / 27 |
| FB | 32 | 0.93 | 0.8 | 0.47 | 0.75 | 0.74 | 80 / 30 |
| K | 30 | 1.45 | 1.26 | 0.69 | 1.35 | 1.35 | 81 / 32.4 |
| LB | 117 | 3.34 | 2.9 | 0.61 | 2.04 | 3.05 | 78.4 / 27 |
| LS | 44 | 0.54 | 0.5 | 0.35 | 0.51 | 0.39 | 75.2 / 31.6 |
| OL | 251 | 7.32 | 6.25 | 1.19 | 3.15 | 7.38 | 86 / 32 |
| P | 53 | 1.07 | 0.99 | 0.66 | 0.95 | 1.07 | 85 / 34.2 |
| QB | 56 | 8.22 | 6.02 | 1.61 | 3.76 | 8.8 | 78.4 / 27.6 |
| RB | 53 | 2.75 | 1.83 | 0.39 | 0.8 | 3.26 | 77.6 / 26.4 |
| S | 120 | 5.95 | 4.66 | 0.97 | 2 | 5.17 | 82.8 / 28 |
| TE | 76 | 4.09 | 2.8 | 0.74 | 1.51 | 4.16 | 83.6 / 29 |
| WR | 175 | 8.61 | 7.01 | 1.27 | 3.07 | 7.98 | 82.4 / 29.6 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 10 | 10 | 20 |
| 2029 | 12 | 8 | 21 |
| 2030 | 7 | 8 | 18 |
| 2031 | 12 | 9 | 30 |
| 2032 | 12 | 10 | 20 |
| 2033 | 9 | 10 | 13 |
| 2034 | 13 | 10 | 14 |
| 2035 | 8 | 10 | 14 |
| 2036 | 10 | 13 | 14 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 200 | 11.95 | 41 | 155 | 0 | 0 | 0 | 0 | 4 |
| 2029 | 182 | 2.58 | 23 | 155 | 0 | 0 | 1 | 0 | 3 |
| 2030 | 153 | 0.63 | 21 | 120 | 1 | 1 | 0 | 5 | 5 |
| 2031 | 134 | 2.18 | 17 | 108 | 0 | 1 | 0 | 2 | 6 |
| 2032 | 118 | 7.31 | 9 | 101 | 0 | 4 | 0 | 1 | 3 |
| 2033 | 139 | 11.09 | 10 | 102 | 0 | 3 | 3 | 1 | 20 |
| 2034 | 129 | 8.45 | 6 | 120 | 0 | 0 | 1 | 0 | 2 |
| 2035 | 157 | 4.37 | 3 | 142 | 2 | 0 | 1 | 2 | 7 |
| 2036 | 179 | 1.92 | 12 | 160 | 0 | 0 | 0 | 1 | 6 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0 | 0.43 | 0.73 | 0 | -0.24 | -0.04 | 0.26 | 10.21 | 6.82 | -5.11 | -13.06 | 0 | 0 (0) |
| 2029 | -0.05 | 0.47 | 0.81 | 0 | -0.23 | -0.03 | 0.01 | 11.16 | 5.46 | -3.37 | -14.32 | 0 | 0 (0) |
| 2030 | 0.24 | 0.48 | 0.82 | 0 | -0.21 | -0.03 | -0.05 | 11.12 | 6.11 | -3.01 | -15 | 0 | 0 (0) |
| 2031 | -0.07 | 0.44 | 0.76 | 0 | -0.22 | -0.02 | 0.01 | 11.01 | 6.93 | -3.22 | -15.77 | 0 | 0 (0) |
| 2032 | 0.4 | 0.46 | 0.77 | 0 | -0.23 | -0.03 | 0.01 | 9.47 | 7.4 | -2.79 | -14.65 | 0 | 0 (0) |
| 2033 | -0.31 | 0.41 | 0.73 | 0 | -0.26 | -0.05 | -0 | 10.64 | 7.01 | -3.77 | -15.02 | 0 | 0 (0) |
| 2034 | -0.25 | 0.39 | 0.72 | 0 | -0.27 | -0.03 | -0.05 | 12.08 | 7.4 | -3.94 | -16.54 | 0 | 0 (0) |
| 2035 | 0.02 | 0.41 | 0.74 | 0 | -0.26 | -0.04 | 0 | 11.66 | 7.95 | -3.65 | -16.8 | 0 | 0 (0) |
| 2036 | -0.38 | 0.42 | 0.78 | 0 | -0.27 | -0.04 | -0 | 11.15 | 7.65 | -3.53 | -16.54 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.66 |
| DL | 26.29 |
| Edge | 26.02 |
| FB | 25.82 |
| K | 27 |
| LB | 25.04 |
| LS | 27.05 |
| OL | 26.77 |
| P | 27.05 |
| QB | 28.81 |
| RB | 25.7 |
| S | 26.41 |
| ST | 27.03 |
| TE | 27.61 |
| WR | 26.47 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 47 | 6.97 | 0.99 |
| DL | 64 | 8 | 1.68 |
| Edge | 25 | 2.89 | 1.53 |
| FB | 8 | 0.77 | 0.5 |
| K | 5 | 1.01 | 1.28 |
| LB | 22 | 2.27 | 0.44 |
| LS | 6 | 0.46 | 0.41 |
| OL | 57 | 4.9 | 1.32 |
| P | 4 | 0.68 | 0.62 |
| QB | 15 | 3.29 | 0.8 |
| RB | 12 | 0.78 | 0.45 |
| S | 26 | 3.67 | 1.07 |
| TE | 22 | 1.32 | 0.82 |
| WR | 49 | 6.03 | 1.55 |
