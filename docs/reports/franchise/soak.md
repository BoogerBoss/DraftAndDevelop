# League health over the run (soak)

_Football League of America · configuration `default-32` · seed 2027 · 10 league year(s) simulated day by day, 2027–2036 · as of Mar 11 2037 · written by `league.exe` (tools/league)._

_MG23 (Topic 3 soak). One snapshot per season at week 1; churn and free-agent prices count everything since the previous snapshot. Targets: docs/research/position-aging.md section 3 and HANDOFF section 9. Checks read the last 5 seasons with trend checks (MG24T) (equilibrium). ok = inside the target; watch = outside it; FAIL = past the fail line._

Daily legality: 3653 days checked, 0 with a roster or cap violation.

## Sanity checks

| Area | Check | Value | Target | Verdict |
|---|---|---|---|---|
| ages | League mean age | 26.41 | 26.2-26.9 | ok |
| ages | Starters' mean age | 26.83 | 26.8-27.6 | ok |
| ages | Share aged 30+ (%) | 12.36 | 14-19 | **watch** |
| ages | Share aged 33+ (%) | 2.65 | 3-6 | **watch** |
| ages | Share aged 35+ (%) | 1.32 | 1-2.5 | ok |
| ages | Oldest active | 39.00 | 40-43 | **watch** |
| ages | Players aged 40+ | 0.20 | 1-4 | **watch** |
| ages | RB mean age | 25.64 | 25-25.8 | ok |
| ages | LS mean age | 29.35 | 30-31.5 | **watch** |
| ages | Rookies and first-year players per team | 9.72 | 7-11 | ok |
| careers | Median retirement age | 28.00 | 27-29 | ok |
| careers | Median career (seasons) | 4.00 | 3-5 | ok |
| careers | Mean career (seasons) | 5.01 | 4.5-6 | ok |
| peaks | CB median overall peak age, careers of 4+ seasons (n=90) | 26.00 | 26-27 | ok |
| peaks | DL median overall peak age, careers of 4+ seasons (n=65) | 27.00 | 27-29 | ok |
| peaks | Edge median overall peak age, careers of 4+ seasons (n=55) | 27.00 | 26-28 | ok |
| peaks | LB median overall peak age, careers of 4+ seasons (n=71) | 26.00 | 25-27 | ok |
| peaks | OL median overall peak age, careers of 4+ seasons (n=89) | 27.00 | 27-29 | ok |
| peaks | QB median overall peak age, careers of 4+ seasons (n=28) | 30.00 | 30-32 | ok |
| peaks | RB median overall peak age, careers of 4+ seasons (n=80) | 26.00 | 25-26 | ok |
| peaks | S median overall peak age, careers of 4+ seasons (n=68) | 27.00 | 27-28 | ok |
| peaks | TE median overall peak age, careers of 4+ seasons (n=56) | 28.00 | 27-29 | ok |
| peaks | WR median overall peak age, careers of 4+ seasons (n=86) | 27.00 | 26-27 | ok |
| rosters | Teams short of 53 at week 1 | 0.00 | 0-1 | ok |
| cap | Teams over the cap at week 1 | 0.00 | 0-0 | ok |
| cap | Mean cap use at week 1 (%) | 90.50 | 88-99 | ok |
| cap | Restructures per team a season | 0.68 | 0.3-3 | ok |
| cap | AI June-1 designations a season | 0.00 | 1-15 | **watch** |
| cap | Teams in cap hell (room under 2 % three seasons running) | 0.00 | 0-2 | ok |
| contracts | Top deals' guaranteed share at signing, QB (%) | 88.83 | 75-85 | **watch** |
| contracts | Top deals' guaranteed share at signing, premium positions (%) | 70.11 | 60-70 | **watch** |
| contracts | Top deals' guaranteed share at signing, other positions (%) | 49.30 | 45-55 | ok |
| contracts | Market resets a season (a position's biggest deal new) | 6.60 | 2-8 | ok |
| contracts | Deals with an incentive or escalator (%) | 2.56 | 3-30 | **watch** |
| contracts | Escalators earned a season | 8.20 | 1-60 | ok |
| contracts | Role terms broken a season | 5.40 | 1-10 | ok |
| fa | Verbal agreements that fell through (%) | 1.37 | 1-10 | ok |
| fa | Undrafted bonus budgets used (share, mean) | 0.89 | 0.6-1 | ok |
| churn | Holdouts lasting into the season | 0.00 | 0-2 | ok |
| contracts | A very-high-tax team's cost for the same free agent (ratio to a no-tax team) | 1.02 | 1-1.06 | ok |
| churn | Practice-squad players poached a season | 15.60 | 1-40 | ok |
| contracts | No-trade clauses in force | 11.20 | 1-40 | ok |
| grades | Signing grades in the B-C range (%) | 33.53 | 50-85 | **watch** |
| grades | Signing grades A (%) | 35.40 | 3-25 | **watch** |
| grades | Signing grades D or F (%) | 31.07 | 2-25 | **watch** |
| grades | Media right at signing (within two steps of the final grade, %) | 57.28 | 45-70 | ok |
| grades | Big deals ending C+ or worse (%) | 81.36 | 20-60 | **watch** |
| grades | Staff right at signing: strong cap managers over weak (points) | 2.03 | 0-40 | ok |
| grades | GM records spread (sd of mean final step) | 0.43 | 0.3-3 | ok |
| depth | Auto starter changes per team a season, incumbent healthy | 3.21 | 0-3 | **watch** |
| depth | Starting slots empty at the season's end | 0.00 | 0-0 | ok |
| agents | Stars (82+) at the big agencies (%) | 71.12 | 50-90 | ok |
| agents | Clients per agent, most | 62.60 | 15-60 | **watch** |
| agents | Clients per agent, big-agency mean over independent mean (ratio) | 1.40 | 1.1-5 | ok |
| agents | Opening inflation, quick agents (%) | 5.37 | -2-8 | ok |
| agents | Opening inflation, fair agents (%) | 10.20 | 3-13 | ok |
| agents | Opening inflation, tough agents (%) | 22.28 | 12-28 | ok |
| agents | GM-agent relationships at Neutral (%) | 73.80 | 50-90 | ok |
| agents | Close agents per team | 0.36 | 0.2-6 | ok |
| agents | Hostile agents per team | 0.00 | 0-4 | ok |
| agents | Holdouts with a hardline agent, over his share of clients (ratio) | 6.88 | 1.2-10 | ok |
| agents | Accurate agent leaks: honest agents (%) | 81.25 | 60-100 | ok |
| agents | Accurate agent leaks: honest over the rest (points) | 25.25 | 5-60 | ok |
| plan | Plan vs reality: probes whose made-real cap differs from the plan | 0.00 | 0-0 | ok |
| plan | Delegated lines reported without a reason | 0.00 | 0-0 | ok |
| plan | Delegated deals over your guarantee limit | 0.00 | 0-0 | ok |
| plan | Comp-pick forecast (at the league year): forecast picks awarded (%) | 77.34 | 75-100 | ok |
| plan | Comp-pick forecast: awarded picks that were forecast (%) | 100.00 | 90-100 | ok |
| roster | Poaching offers a season (league) | 35.50 | 10-60 | ok |
| roster | Poaching offers where he stayed (%) | 55.00 | 10-45 | **watch** |
| roster | Kept by a promotion, of those who stayed (%) | 80.52 | 50-100 | ok |
| roster | Cut-down claims by top-half teams with a need (%) | 53.70 | 60-100 | **watch** |
| roster | Stashed cuts who cleared and came back (%) | 67.45 | 50-95 | ok |
| roster | Stashes a season (league) | 192.00 | 50-200 | ok |
| roster | Blocking waiver claims a season (league) | 2.50 | 0-5 | ok |
| fapool | In-season signings from the pool per team a season | 5.45 | 2-25 | ok |
| fapool | Tryouts per team a week | 2.49 | 0.2-4 | ok |
| fapool | Tryouts after an injury over a quiet week (ratio) | 2.68 | 1.5-50 | ok |
| fapool | Rust when signed in season (0-1) | 0.39 | 0.3-1 | ok |
| fapool | Rust three weeks after an in-season signing (0-1) | 0.03 | 0-0.25 | ok |
| fapool | Veterans retiring unsigned a season (league) | 80.25 | 3-80 | **watch** |
| fapool | Of them aged 31+ (%) | 58.57 | 60-100 | **watch** |
| fapool | Short-roster fills by practice-squad promotion (%) | 40.75 | 25-85 | ok |
| fapool | Short-roster signings off the emergency list (%) | 95.41 | 70-100 | ok |
| fapool | Futures deals per team | 5.20 | 5-12 | ok |
| fapool | Futures deals from the pool, not the team's own squad (%) | 36.69 | 5-60 | ok |
| direction | Most AI teams on Win now in a season | 3.00 | 0-3 | ok |
| direction | Most AI teams on Blow it up in a season | 0.00 | 0-3 | ok |
| direction | Directions in use a season (of 5) | 3.20 | 3.5-5 | **watch** |
| direction | Direction changes per AI team a season | 0.42 | 0.1-1 | ok |
| direction | Flip-flops (a second change in a league year) per team a season | 0.00 | 0-0.1 | ok |
| direction | Deadline deals from a Rebuild / Blow it up team to a Win now / Contending one (%) | 15.94 | 50-100 | **watch** |
| direction | Future firsts traded away per team-season: Win now over the next-highest direction (ratio) | 0.58 | 1-1e+09 | **watch** |
| nagging | Minor / Moderate injuries rolled nagging (%) | 23.89 | 3-40 | ok |
| nagging | Nagging spell length per expected game, played through / rested (ratio) | 1.67 | 1.05-3 | ok |
| nagging | Extra games a nagging injury added when played on (mean) | 0.70 | 0.2-3 | ok |
| nagging | Nagging injuries that turned into an aggravation (%) | 3.10 | 0-30 | ok |
| nagging | Longest Minor / Moderate spell (his team's games, whole run) | 5.00 | 0-12 | ok |
| relations | Practice fights per team a season | 5.46 | 3-6 | ok |
| relations | Escalated fights per team a season | 0.77 | 0-1 | ok |
| relations | Notable good ties per player | 1.84 | 1.5-3 | ok |
| relations | Notable bad ties per player | 0.47 | 0.3-1 | ok |
| relations | Hostile pairs per roster | 0.67 | 0-3 | ok |
| relations | Hostile pairs sharing a social group per roster | 0.34 | 0-0.3 | **watch** |
| relations | Agents' ties with front offices, mean strength (0 = all Neutral) | 0.50 | 0-30 | ok |
| injuredlist | Return designations per team a season | 4.12 | 1-8 | ok |
| injuredlist | Practice windows that ran out (%) | 1.33 | 0-30 | ok |
| injuredlist | IR placements where he'd have been back inside the minimum (doctor's read off, %) | 15.16 | 0-20 | ok |
| injuredlist | IR placements refused (not hurt long enough) a season (league) | 0.00 | 0-5 | ok |
| injuredlist | Camp-list (PUP / NFI) placements per team at the cut-down | 0.25 | 0.1-3 | ok |
| trades3 | Three-team deals a season (league) | 1.75 | 0.2-3 | ok |
| trades3 | Three-team deals made for salary or assets (%) | 100.00 | 90-100 | ok |
| trades3 | Three-team deals a team took at a loss in its own view (%) | 0.00 | 0-5 | ok |
| gm | GMs labelled Balanced (%) | 29.38 | 10-30 | ok |
| gm | The most common label (% of GMs) | 27.50 | 5-25 | **watch** |
| gm | GMs whose labels changed a season | 3.20 | 0.5-6 | ok |
| gm | Cap share of a group where the GM's slider is high, over low (ratio) | 1.24 | 1.05-3 | ok |
| gm | Head coach hires matching a strong GM scheme preference (%) | 77.78 | 50-100 | ok |
| gm | Character-risk picks: high-professionalism GMs over low (ratio) | 0.87 | 0-0.95 | ok |
| gm | Character-risk picks, rounds 1-2: the staff's character read at the pick (%) | 35.82 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: shown as a risk (penalty above 0, %) | 47.24 | 0-100 | ok |
| gm | Character-risk picks, rounds 1-2: mean penalty (board points) | 0.77 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: the staff's character read at the pick (%) | 7.60 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: shown as a risk (penalty above 0, %) | 4.34 | 0-100 | ok |
| gm | Character-risk picks, rounds 3-7: mean penalty (board points) | 0.04 | 0-100 | ok |
| fa | Visits declined (%) | 16.48 | 10-50 | ok |
| cap | Positions whose top contract is within 20 % of its share (last season) | 33.33 | 80-100 | **watch** |
| cap | Mean dead money (% of cap) | 12.71 | 3-12 | **watch** |
| churn | Player trades a year (incl. deadline deals) | 70.00 | 40-70 | ok |
| churn | Pick trades a year (draft weekend and pick-only) | 33.40 | 25-40 | ok |
| churn | Cap dumps a year | 4.60 | 2-6 | ok |
| churn | All trades a year | 108.00 | 85-110 | ok |
| trades62 | Player trades: season-to-season spread (coefficient of variation) | 0.14 | 0-0.25 | ok |
| trades62 | Pick trades vary by season (coefficient of variation; 0 = a fixed count) | 0.19 | 0.03-0.4 | ok |
| trades62 | Pick trades on draft day (% of pick trades) | 100.00 | 50-100 | ok |
| trades62 | Deadline deals a season | 18.80 | 6-12 | **watch** |
| trades62 | Blockbusters a season (a first or a top-10 player at his position moving) | 34.00 | 3-8 | **watch** |
| trades62 | Stars traded a season (top 5 at his position) | 12.40 | 0-3 | **watch** |
| trades62 | Trades within a division against chance (ratio; under 1 = rarer) | 1.10 | 0-0.9 | **watch** |
| trades62 | Teams under 10 % playoff odds that sell on deadline day (%) | 100.00 | 50-90 | **watch** |
| churn | Free-agent signings a year | 1307.80 | 300-1200 | **watch** |
| churn | Holdouts and hold-ins a year | 5.60 | 2-6 | ok |
| owner | GMs fired a year | 5.00 | 2-7 | ok |
| business | Revenue spread, best / worst team | 1.27 | 1.3-2.6 | **watch** |
| business | Mean home attendance (% of capacity) | 93.99 | 88-100 | ok |
| practice | Padded practices a team a season (AI 12-14) | 13.99 | 12-14 | ok |
| practice | Practice limits broken a season | 0.00 | 0-0 | ok |
| practice | Practice and camp injuries, share of all injuries (%) | 12.52 | 10-40 | ok |
| practice | Out of shape at camp, a team | 2.79 | 1-3 | ok |
| practice | Team-weeks stuck Tired 3+ weeks in a row | 0.00 | 0-0 | ok |
| practice | Extra work stays, poorest personalities (%) | 37.12 | 15-45 | ok |
| practice | Extra work stays, best personalities (%) | 78.70 | 75-96 | ok |
| practice | Mean weekly practice grade | 58.30 | 55-66 | ok |
| wear | RB peak wear, full-time starters | 0.63 | 0.65-0.95 | **watch** |
| wear | OL peak wear, full-time starters | 0.59 | 0.5-0.75 | ok |
| wear | WR peak wear, full-time starters | 0.29 | 0.3-0.5 | **watch** |
| wear | QB peak wear, full-time starters | 0.37 | 0.25-0.45 | ok |
| injuries | Injuries costing a game, a team a season (game, practice, camp) | 28.68 | 25-70 | ok |
| injuries | Knocks (no game lost), a team a season | 17.62 | 15-60 | ok |
| injuries | Major injuries (17+ games), a team a season | 1.87 | 0.3-2.5 | ok |
| injuries | ACL tears, a team a season (research: about 2 or fewer) | 0.89 | 0.3-2 | ok |
| injuries | Hamstrings, share of game-costing injuries (%; the most common) | 20.44 | 10-25 | ok |
| joint | Teams holding joint practices (%; real share about 40-60) | 46.90 | 40-60 | ok |
| joint | Joint-practice scuffles a camp, league-wide | 0.80 | 1-8 | **watch** |
| joint | Joint-practice brawls a camp, league-wide | 0.20 | 0-2 | ok |
| reports | Own-player band at season end: weak reader minus strong (points) | 0.77 | 0.2-5 | ok |
| reports | Shown-grade error: weak reader minus strong | 1.61 | 0.5-6 | ok |
| reports | Practice-report holders chronically overloaded (150 %+) | 0.00 | 0-0 | ok |
| reports | Weekly notes flagged notable (%) | 23.68 | 10-50 | ok |
| fog | Coverage by draft day: deep (75 %+), prospects a team (~50 of ~384) | 46.71 | 35-65 | ok |
| fog | Coverage by draft day: fundamental (50-75 %), a team (~120) | 90.83 | 90-150 | ok |
| fog | Coverage by draft day: light (25-50 %), a team (~140) | 152.69 | 105-175 | ok |
| fog | Coverage by draft day: floor only (under 25 %), a team (~75) | 93.76 | 50-110 | ok |
| fog | Round-1 prospects' football % at the draft (about 80) | 83.60 | 68-92 | ok |
| fog | Day-3 prospects' football % at the draft (about 40) | 34.65 | 30-52 | ok |
| fog | Round-1 prospects' character % at the draft (about 50) | 54.58 | 38-62 | ok |
| fog | Day-3 prospects' character % at the draft (about 15) | 7.27 | 5-27 | ok |
| fog | Round-1 prospects' medical % at the draft (about 70) | 70.66 | 58-82 | ok |
| fog | Day-3 prospects' medical % at the draft (about 50) | 50.53 | 40-62 | ok |
| fog | Strong notes found on prospects at 75 %+ (%; about 90 with an average scout) | 89.12 | 80-97 | ok |
| fog | Wrong notes, share of notes found (%; about 3) | 3.44 | 1-6 | ok |
| fog | Interviews used, most by one team (cap 45) | 45.00 | 35-45 | ok |
| fog | Visits used, most by one team (cap 30) | 30.00 | 25-30 | ok |
| fog | Own year-4+ players (a season+ with you) exact by week 4 (%; 60-90) | 85.19 | 60-90 | ok |
| fog | Own year-4+ players (a season+ with you) exact by season end (%; about 100) | 91.90 | 90-100 | ok |
| fog | Own players in years 2-3 exact at season end (%; never) | 0.00 | 0-0 | ok |
| fog | Rookies' half-width at season end (+/-3-8) | 4.88 | 3-8 | ok |
| fog | Year-2 half-width at season end, a season+ with you (+/-2-3) | 2.00 | 2-3.2 | ok |
| fog | Year-3 half-width at season end, a season+ with you (+/-1-2) | 1.01 | 1-2.2 | ok |
| ai | Top-3 % players traded for a package whose two best assets are under half of him | 0.00 | 0-0 | ok |
| ai | Scripted hauls (2 firsts + 2 seconds + a starter for a star) accepted (share; near half, Rob 2026-11-21) | 0.61 | 0.35-0.65 | ok |
| ai | Scripted hauls by GM: the wider acceptance gap between halves (win-now lean, picks lean; points) | 26.09 | 10-70 | ok |
| ai | AI trade values vs truth, rank correlation (fog works, not random) | 0.60 | 0.6-0.98 | **watch** |
| ai | Teams under 10 % playoff odds at the deadline that sell (%) | 100.00 | 50-100 | ok |
| ai | Young stars (26 or under, top 3 %) traded by teams under 10 % odds, a season | 0.10 | 0-2 | ok |
| ai | Top-10 QB / WR / CB / Edge / LT reaching free agency (%) | 6.20 | 0-5 | **watch** |
| ai | Top-10 QB reaching free agency (%) | 12.00 | 0-5 | **watch** |
| ai | Top-10 WR reaching free agency (%) | 1.00 | 0-5 | ok |
| ai | Top-10 CB reaching free agency (%) | 2.00 | 0-5 | ok |
| ai | Top-10 Edge reaching free agency (%) | 11.00 | 0-5 | **watch** |
| ai | Top-10 LT reaching free agency (%) | 5.00 | 0-5 | ok |
| ai | Unsigned veterans' asks after 3 weeks: down from the opening (%) | 33.30 | 20-40 | ok |
| ai | FA signings at or near the minimum (%) | 19.83 | 25-35 | **watch** |
| ai | FA spend, share of room: spends fifth minus thrifty fifth (points) | 22.49 | 15-1e+18 | ok |
| ai | Trades a season: aggressive fifth minus cautious fifth | 0.56 | 0.3-1e+18 | ok |
| league | Deadline-day trades | 16.10 | 6-10 | **watch** |
| league | AI in-season signings and claims per team a season | 12.64 | 8-20 | ok |
| league | Moves with a reason code (%) | 100.00 | 99.9-100 | ok |
| league | Headlines a week in season | 9.11 | 6-10 | ok |
| league | Headlines naming a low-profile player (public profile under a starter's) | 0.00 | 0-0 | ok |
| league | Injury-report bends, share of listed players (%; about 10) | 10.22 | 6-15 | ok |
| league | Out players listed healthy (never) | 0.00 | 0-0 | ok |
| league | Needs filled twice in one week, in season (a season) | 8.30 | 0-10 | ok |
| fog | Waiver claims a season (about 230) | 216.90 | 180-280 | ok |
| fog | Trades a season (about 90) | 106.80 | 75-110 | ok |
| fog | Claimed or traded-for players worse than the acquiring team's read (%) | 46.80 | 30-60 | ok |
| fog | Claims + players traded for, a team-season: aggressive fifth minus cautious fifth (more fliers) | 7.86 | 0.5-1e+18 | ok |
| fog | Worse than the read (%): aggressive fifth minus cautious fifth (more misses) | 12.49 | 5-1e+18 | ok |
| fog | Reaching the market: mean chance shown minus the share that happened (points) | -19.08 | -8-8 | **watch** |
| fog | Reaching the market: Likely-or-more come true minus Unlikely-or-less (points) | 58.98 | 40-100 | ok |
| fog | Declaring: mean chance shown minus the share that happened (points) | 2.06 | -8-8 | ok |
| fog | Declaring: Likely-or-more come true minus Unlikely-or-less (points) | 51.21 | 40-100 | ok |
| fog | Belief error at camp opening, own players who changed 3+ since last season (regression hidden: 2+) | 3.19 | 2-6 | ok |
| fog | Narrowest own potential band (never exact: 4+) | 4.00 | 4-30 | ok |
| health | Mean overall of rostered players | 69.21 | 60-72 | ok |
| health | Rostered players rated 90+ | 9.60 | 20-80 | **watch** |
| draft | Rookie overall, round 1 (median; #2 about 69, arrivals 60-79) | 68.90 | 66-72 | ok |
| draft | Rookie overall potential, round 1 (median; about 84) | 82.60 | 81-87 | ok |
| draft | Rookie overall, rounds 2-3 (median; about 62) | 62.10 | 59-65 | ok |
| draft | Rookie overall, rounds 4-7 (median; about 56) | 57.00 | 53-59 | ok |
| draft | Undrafted overall (median; about 50) | 48.80 | 47-53 | ok |
| development | Arrives within 6 of potential, % of a class (about 20) | 26.47 | 15-25 | **watch** |
| development | Room 15+, % of a class (about 25) | 28.56 | 20-30 | ok |
| development | Room 3 or less, % of a class (about 5) | 2.40 | 2-8 | ok |
| development | Most growth after year 3 (back-loaded timing), % (about 10) | 10.75 | 6-14 | ok |
| development | Peak ends 2+ years before his position's base, % (about 10) | 11.19 | 6-14 | ok |
| development | Peak ends 2+ years after his position's base, % (about 10) | 11.00 | 6-14 | ok |
| development | Peak ends 2+ years early, r1 minus the class (points) | -2.75 | -8-8 | ok |
| development | Peak ends 2+ years late, r1 minus the class (points) | 1.50 | -8-8 | ok |
| development | Peak ends 2+ years early, r4-7 minus the class (points) | 0.97 | -8-8 | ok |
| development | Peak ends 2+ years late, r4-7 minus the class (points) | -0.72 | -8-8 | ok |
| development | A 95+ rating on a sub-75 overall, a class (about 1-2) | 20.90 | 0.5-4 | **watch** |
| draft | Bodies outside their position's limits, a class | 0.00 | 0-0 | ok |
| draft | International share of a class (%; 3.5 in 2027, +0.5 a decade) | 4.23 | 2-7 | ok |
| draft | Juniors, % of a class (28) | 26.53 | 24-32 | ok |
| draft | Group talent spread within a class over the class-to-class spread (groups swing more) | 2.85 | 1.5-10 | ok |
| stars | Rostered players 85+ | 67.60 | 50-200 | ok |
| stars | Rostered players above potential + 3 (never) | 0.00 | 0-0 | ok |
| stars | Rostered 27+ within 2 of their potential (%) | 71.61 | 40-85 | ok |
| stars | CB share of 85+ players / roster share (position-tiers.md) | 0.67 | 0.8-1.2 | **watch** |
| stars | Edge share of 85+ players / roster share (position-tiers.md) | 1.28 | 0.8-1.2 | **watch** |
| stars | LB share of 85+ players / roster share (position-tiers.md) | 0.80 | 0.5-0.9 | ok |
| stars | OL share of 85+ players / roster share (position-tiers.md) | 0.97 | 0.8-1.2 | ok |
| stars | QB share of 85+ players / roster share (position-tiers.md) | 0.94 | 1.2-1.5 | **watch** |
| stars | RB share of 85+ players / roster share (position-tiers.md) | 0.71 | 1.2-1.5 | **watch** |
| stars | S share of 85+ players / roster share (position-tiers.md) | 0.72 | 0.65-1.05 | ok |
| stars | TE share of 85+ players / roster share (position-tiers.md) | 1.20 | 0.5-0.9 | **watch** |
| stars | WR share of 85+ players / roster share (position-tiers.md) | 1.01 | 1.1-1.4 | **watch** |
| injuries | Players still owed injury points at week 1 | 297.20 | 20-400 | ok |
| injuries | Lasting potential damage a season, league-wide | 50.40 | 5-120 | ok |
| schemes | Team scheme knowledge, offence (mean, 1-20) | 12.42 | 9-16 | ok |
| schemes | Team scheme knowledge, defence (mean, 1-20) | 11.72 | 9-16 | ok |
| schemes | Expert players in their team's scheme (%; rare outside long-tenured staffs) | 3.01 | 1-20 | ok |
| outliers | Elite (88+) into his mid-30s at a non-QB position, per 10 seasons (2-4) | 2.00 | 2-4 | ok |
| outliers | Elite (85+) by 22, per 10 seasons (3-5) | 4.00 | 3-5 | ok |
| outliers | Bloomer from nowhere (undrafted / round 5+ to top 10 at his group), per 10 seasons (3-6) | 13.00 | 3-6 | **watch** |
| outliers | Early cliff (an 80+ player finished by 27), per 10 seasons (3-5) | 7.00 | 3-5 | **watch** |
| trend | Mean age change a season | 0.03 | -0.1-0.1 | ok |
| trend | Share 33+ change a season (points) | -0.38 | -0.4-0.4 | ok |
| trend | Mean overall change a season | -0.16 | -0.1-0.1 | **watch** |
| invariants | Days checked with a roster or cap violation | 0.00 | 0-0 | ok |

## Season by season

| Season | Mean age | Starters | 30+ % | 33+ % | 40+ | Oldest | Rookies / team | Mean ovr | 90+ | Short teams | Cap use % | Dead % | Over cap | Signings | Trades | Holdouts | Retired (median age, career) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2027 | 26.33 | 27.22 | 22.17 | 6.78 | 1 | 40 | 13.94 | 69.11 | 15 | 0 | 94.42 | 7.06 | 0 | 15 | 44 | 0 | 0 (0, 0) |
| 2028 | 25.94 | 26.68 | 17.04 | 4.13 | 0 | 37 | 8.75 | 69.23 | 15 | 0 | 93.7 | 9.53 | 0 | 947 | 90 | 8 | 387 (32, 10) |
| 2029 | 25.83 | 26.49 | 13.92 | 3.54 | 0 | 38 | 9.84 | 69.13 | 14 | 0 | 90.68 | 9.51 | 0 | 1149 | 61 | 4 | 258 (29, 7) |
| 2030 | 25.9 | 26.41 | 12.56 | 3.07 | 0 | 38 | 9.28 | 69.34 | 14 | 0 | 90.12 | 10.59 | 0 | 1108 | 57 | 5 | 279 (26, 4) |
| 2031 | 26.13 | 26.62 | 12.56 | 3.54 | 0 | 37 | 8.69 | 69.51 | 12 | 0 | 89.2 | 11.71 | 0 | 1146 | 83 | 13 | 302 (27, 3) |
| 2032 | 26.26 | 26.63 | 10.55 | 3.36 | 0 | 38 | 8.91 | 69.49 | 10 | 0 | 91.88 | 11.27 | 0 | 1260 | 84 | 5 | 328 (27, 3) |
| 2033 | 26.46 | 26.82 | 11.38 | 3.24 | 0 | 39 | 9.13 | 69.4 | 10 | 0 | 89.12 | 10.89 | 0 | 1280 | 63 | 6 | 323 (27, 3) |
| 2034 | 26.49 | 26.83 | 11.85 | 2.48 | 0 | 39 | 9.97 | 69.21 | 10 | 0 | 91.57 | 13.85 | 0 | 1340 | 87 | 3 | 317 (27, 4) |
| 2035 | 26.4 | 26.92 | 12.74 | 2.24 | 0 | 39 | 10.69 | 69.08 | 10 | 0 | 90.6 | 14.54 | 0 | 1283 | 77 | 5 | 333 (27, 3) |
| 2036 | 26.43 | 26.93 | 15.27 | 1.95 | 1 | 40 | 9.88 | 68.85 | 8 | 0 | 89.35 | 13 | 0 | 1376 | 62 | 9 | 370 (28, 3) |

## Claims and trades by GM type (the AI's risk read)

Each AI team reads other teams' players at a quantile of its band, set by its GM's aggressive scale (policy.json value.riskQuantile). "Worse" = his true overall that day is below the acquiring team's read of him (at its quantile). Fifths of the team-seasons' aggressive scale: cautious <= 6, middle 9-11, aggressive >= 14. Over 10 seasons: 216.9 claims and 106.8 trades a season; 46.8 % of acquisitions worse than the read (mean read minus truth -0.33).

| GM fifth | Team-seasons | Claims a team-season | Players traded for a team-season | Acquisitions | Worse than the read % | Mean read minus truth |
|---|---|---|---|---|---|---|
| cautious | 76 | 4.14 | 2.71 | 521 | 39.54 | -1.09 |
| middle | 79 | 7.61 | 3.92 | 911 | 46.65 | -0.31 |
| aggressive | 67 | 9.55 | 5.16 | 986 | 52.03 | 0.04 |

## Trades by kind and holdouts (MG24M)

| Season | Player trades | Deadline deals | Cap dumps | Pick trades | Holdouts | Hold-ins | Early core extensions | Room extensions | Cash-floor payments (team, league share) |
|---|---|---|---|---|---|---|---|---|---|
| 2027 | 42 | 0 | 2 | 24 | 0 | 0 | 7 | 0 | 0, 0 |
| 2028 | 88 | 20 | 2 | 24 | 0 | 8 | 7 | 1 | 0, 0 |
| 2029 | 60 | 10 | 1 | 33 | 0 | 4 | 7 | 3 | 0, 0 |
| 2030 | 57 | 19 | 0 | 39 | 1 | 4 | 21 | 13 | 0, 0 |
| 2031 | 81 | 25 | 2 | 31 | 2 | 11 | 11 | 9 | 2, 0 |
| 2032 | 81 | 25 | 3 | 43 | 1 | 4 | 6 | 8 | 0, 0 |
| 2033 | 61 | 15 | 2 | 34 | 0 | 6 | 9 | 7 | 0, 0 |
| 2034 | 78 | 22 | 9 | 32 | 0 | 3 | 8 | 3 | 0, 0 |
| 2035 | 70 | 17 | 7 | 33 | 0 | 5 | 6 | 1 | 0, 0 |
| 2036 | 60 | 15 | 2 | 25 | 0 | 9 | 2 | 2 | 0, 0 |

## Free-agent prices by position (MG24M, report only), seasons 2032-2036

APY as % of the cap. Model = market.json's value for a player of the top five's overall at age 27.

| Position | Signings | Top 5 | Top 10 | Median | 90th pct | Model | Top-5 overall / age |
|---|---|---|---|---|---|---|---|
| CB | 144 | 6.89 | 5.44 | 1.39 | 3.39 | 5.78 | 80.6 / 27.4 |
| DL | 296 | 9.14 | 7.91 | 1.49 | 4.1 | 8 | 84.4 / 28.6 |
| Edge | 110 | 11.17 | 7.75 | 1.76 | 3.75 | 10.2 | 83.8 / 28 |
| FB | 41 | 0.83 | 0.74 | 0.38 | 0.7 | 0.73 | 80 / 29.2 |
| K | 50 | 1.38 | 1.27 | 0.55 | 1.29 | 1.25 | 80.4 / 30.6 |
| LB | 110 | 4.37 | 3.52 | 0.68 | 2.32 | 3.48 | 80.2 / 28.2 |
| LS | 48 | 0.6 | 0.57 | 0.39 | 0.56 | 0.38 | 74 / 31.2 |
| OL | 301 | 8.08 | 7.3 | 1.35 | 3.28 | 8.11 | 88.4 / 30.6 |
| P | 64 | 1.16 | 1.08 | 0.69 | 0.98 | 1.05 | 85 / 33.6 |
| QB | 99 | 7.9 | 6.84 | 2.14 | 5.36 | 10.12 | 79.6 / 28.4 |
| RB | 53 | 4.44 | 3.02 | 0.47 | 1.74 | 4.27 | 82.2 / 27.4 |
| S | 116 | 4.5 | 3.45 | 0.98 | 1.94 | 4.15 | 79.8 / 28.8 |
| TE | 93 | 3.48 | 2.61 | 0.84 | 1.48 | 3.37 | 81 / 29.8 |
| WR | 219 | 7.51 | 6.07 | 1.53 | 3.03 | 7.31 | 81 / 28 |

### Stars (85+) at free agency

| Season | Reached FA | Tagged | Extended in the 12 months before |
|---|---|---|---|
| 2027 | 0 | 0 | 0 |
| 2028 | 11 | 11 | 19 |
| 2029 | 9 | 7 | 22 |
| 2030 | 6 | 4 | 12 |
| 2031 | 11 | 12 | 25 |
| 2032 | 11 | 13 | 22 |
| 2033 | 9 | 15 | 19 |
| 2034 | 9 | 16 | 16 |
| 2035 | 9 | 14 | 25 |
| 2036 | 12 | 11 | 8 |

### Veterans 30+ on the market: when they signed

| Season | Veterans | Anchor % of market (anchored only) | FA week 1 | Rest of FA | Camp | Cut-down | Weeks 1-4 | Later | Never |
|---|---|---|---|---|---|---|---|---|---|
| 2028 | 227 | 16.79 | 54 | 163 | 1 | 0 | 0 | 0 | 9 |
| 2029 | 181 | 5 | 27 | 154 | 0 | 0 | 0 | 0 | 0 |
| 2030 | 168 | 24.44 | 27 | 123 | 4 | 0 | 0 | 1 | 13 |
| 2031 | 155 | 3.11 | 15 | 124 | 1 | 1 | 4 | 3 | 7 |
| 2032 | 153 | 4.02 | 16 | 117 | 3 | 2 | 1 | 0 | 14 |
| 2033 | 153 | 8.78 | 8 | 138 | 2 | 0 | 0 | 0 | 5 |
| 2034 | 178 | 4 | 13 | 155 | 0 | 1 | 2 | 1 | 6 |
| 2035 | 209 | 10.26 | 10 | 150 | 7 | 1 | 2 | 2 | 37 |
| 2036 | 216 | 0.96 | 11 | 191 | 1 | 0 | 2 | 3 | 8 |

## Talent flow (MG24T)

Change in mean rostered overall since the previous snapshot, per rostered player: the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, cliff, other) and the players in and out.

| Season | Change | Natural | Invested | Soft ceiling | Decline | Cliff | Stayers other | Rookies in | Others in | Retired out | Others out | Size | Above potential |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 2028 | 0.12 | 0.42 | 0.74 | 0 | -0.27 | -0.04 | 0.27 | 10.19 | 6.9 | -4.86 | -13.23 | 0 | 0 (0) |
| 2029 | -0.1 | 0.46 | 0.8 | 0 | -0.22 | -0.03 | 0 | 11.25 | 5.45 | -3.64 | -14.17 | 0 | 0 (0) |
| 2030 | 0.21 | 0.48 | 0.82 | 0 | -0.22 | -0.03 | -0.08 | 10.78 | 5.77 | -2.92 | -14.4 | 0 | 0 (0) |
| 2031 | 0.17 | 0.45 | 0.8 | 0 | -0.22 | -0.02 | 0.01 | 10.01 | 6.47 | -3.58 | -13.74 | 0 | 0 (0) |
| 2032 | -0.02 | 0.47 | 0.78 | 0 | -0.23 | -0.03 | 0.01 | 10.13 | 6.64 | -3.57 | -14.22 | 0 | 0 (0) |
| 2033 | -0.09 | 0.41 | 0.75 | 0 | -0.26 | -0.04 | -0.04 | 10.45 | 6.64 | -3.49 | -14.52 | 0 | 0 (0) |
| 2034 | -0.19 | 0.4 | 0.74 | 0 | -0.28 | -0.03 | -0.03 | 11.51 | 6.46 | -3.93 | -15.03 | 0 | 0 (0) |
| 2035 | -0.14 | 0.41 | 0.73 | 0 | -0.25 | -0.02 | 0.02 | 12.33 | 6.84 | -4.23 | -15.95 | 0 | 0 (0) |
| 2036 | -0.22 | 0.42 | 0.78 | 0 | -0.26 | -0.03 | -0.01 | 11.14 | 7.17 | -4.09 | -15.35 | 0 | 0 (0) |

## Mean age by group (last snapshot)

| Group | Mean age |
|---|---|
| CB | 25.69 |
| DL | 26.26 |
| Edge | 25.78 |
| FB | 25.38 |
| K | 26.14 |
| LB | 24.97 |
| LS | 28.08 |
| OL | 26.5 |
| P | 27.14 |
| QB | 29.03 |
| RB | 25.64 |
| S | 26.41 |
| ST | 27.09 |
| TE | 27.45 |
| WR | 26.73 |

## Free-agent prices by position (last snapshot's year; APY as % of the cap)

| Position | Signings | Top-5 mean % | Median % |
|---|---|---|---|
| CB | 33 | 4.28 | 1.52 |
| DL | 84 | 7.65 | 1.94 |
| Edge | 23 | 6.09 | 2.34 |
| FB | 3 | 0.7 | 0.52 |
| K | 12 | 1.05 | 0.48 |
| LB | 19 | 3.22 | 0.68 |
| LS | 11 | 0.55 | 0.42 |
| OL | 71 | 5.9 | 0.92 |
| P | 7 | 0.72 | 0.59 |
| QB | 25 | 4.83 | 2.32 |
| RB | 20 | 1.49 | 0.56 |
| S | 34 | 2.54 | 0.94 |
| TE | 31 | 1.91 | 0.88 |
| WR | 63 | 6.53 | 1.57 |
