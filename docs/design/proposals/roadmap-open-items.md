# Management roadmap: open items (from 2026-12-12)

Items still open after M1 and M2 were merged into main (Rob 2026-12-12). Each line says what's left and where it
lives. Strike an item through, with its date and commit, when it's done.

## M2 leftovers (still open)

- ~~**Seen in Unreal.**~~ Done 2026-12-13 (M8, 75051fa): screenshots in docs/reports/m8/.
- ~~**The roadmap's done check.**~~ Done 2026-12-13 (M8, 310058f): a whole game called by the booth agrees with its
  box score (test_m8.cpp).
- **Featured players.** Set in the weekly game plan (up to two of your players to get the ball more), but the sim
  doesn't read them. This waits on a bible rule for what featuring a player does.
- **The depth chart cover bug.** When your listed starter is hurt, the game doesn't move your #2 up: the spot is
  filled by the head coach's best pick. Usually that's your #2, but not always, and Home shows your #2. Recorded in
  the Roster Building Bible, where the depth chart will be defined in full first.

## Other open items

- **Q19:** waits until Rob says.
- ~~**The Reader rename.**~~ Done 2026-12-13 (M8, 0c4eef3): reports.h `Reader` is now `ReportReader`.
- ~~**Development labels.**~~ Done 2026-12-13 (M8, e4f8a3e): labels read your staff's potential minus overall.
  Still open: the label's age-vs-peak split reads the true peak age (the bible says only "fogged for others").
- ~~**Free agency delegation button.**~~ Done 2026-12-13 (M8, 19b894d): the button on Transactions > Free agency,
  and a staff pop-up as the market's bids open.
- **Bible items set aside for later:**
  - save size, to investigate (Game Modes, Menus and Saves Bible);
  - one definitive roster-minimum table (Roster Building Bible);
  - season stats moved into the World, together with playoff and preseason stats kept apart (Stats, Analytics and
    Records Bible).
- **The 0.594 strength test.** "Placeholder results follow strength" measures 0.594 against > 0.6. This is a
  tuning number, so it needs a proposal and Rob's yes first.

## M3 to M5 leftovers (2026-12-12, branch mgmt/m3)

Each milestone's done check passes as a headless test (test_m3_roster, test_m4_running, test_m5_people). Still open:

- ~~**Not seen in Unreal.**~~ Done 2026-12-13 (M8): screenshots in docs/reports/m8/. The discipline and roster-cover
  screens weren't captured (no open case in the run).
- **Reporters (M5).** There's no bible rule for reporters (#55 is marked not built), so none were built. The News
  page now has the #118 filters and rumours. It has no search box yet, because pages have no text input.
- **Roster minimums.** M3 makes in-season fills of your 53 and of short groups yours (or your staff's, if you hand
  over roster cover). This leans on the open roster-minimum table in the Roster Building Bible.
- ~~**The room's loose ends.**~~ Done 2026-12-13 (M8, 61bc832): a trade request makes an FYI to-do; benching a
  promised starter warns you. One-on-ones past `openDays` already go through the staff pop-up (no change).
- **The owner and the money:** the direction, business priority and price levers have commands and buttons
  (M8, 464ad7f). Still open: a plain "yes" from the owner talk grants nothing (the Owner bible is a stub).
- **Legality fallbacks kept (M3):** these still happen for you, and the log says so:
  - your staff cut past 53 at the cut-down deadline;
  - they decide options still open at their deadline;
  - they fill a staff seat still open when camp opens.

## M6 to M8 leftovers (2026-12-13)

M6 and M7 are merged into main (696e425); M8 is on branch mgmt/m8. Rob 2026-12-13: no tuning, and no tuning
proposals, until the bibles are done.

- **Sim stats out of range** (M6 soak, docs/reports/m6/soak-20-seasons.txt): 5082 season rushing yards, 74 sacks,
  800 rushing yards in a game, 29 points a team-game. Waits on the stats bible, then a tuning proposal.
- **Season length:** the committee lengthened the season from 16 to 19 games over the 20-season soak. Needs a bible
  rule on whether, or how far, it can.
- **Waits on bibles:** the honours rule, MVP and other awards, retired numbers and rings of honor (Stats bible);
  difficulty levels past Standard (Difficulty bible, open questions in its Define list); morale's "++" threshold;
  the owner talk's plain "yes"; the to-do catalog and the one-on-one outcome past its window.
- **M7 leftovers:** Why? opens as a page, not a side drawer; the Unreal setup step is mouse-only; not built:
  delegation presets, the business-layer switch, gameplay sliders; the proto has no just-hired start.
- **Display, seen in the M8 look-through (not fixed):**
  - the red stop banner stays after its pop-ups are answered, until Continue;
  - the play-hold note under the game-day hero is clipped;
  - facility condition text is clipped in its cell;
  - Home's injury report said "out" where the doctor's report said "Doubtful";
  - Finances' lower blocks fall below a 900-pixel window;
  - the year-start free agency pop-up preview can say "nothing they can do" (it runs only `fa_daily` on a copy).
- **For Rob:** install Inno Setup for the installer (the zip is the fallback); the playtest and the store; the name
  matches in docs/reports/m7/names-check.txt; review the hint, Handbook and setup texts.

## The staff pop-up (Rob 2026-12-12)

Rule noted in the Calendar and Weekly Flow Bible (Rules, to review) and 00-systems §15. Before any staff move on your
behalf in an undelegated area, a pop-up shows what the staff would do and offers three choices:
1. a one-time staff fix;
2. full delegation of that area;
3. leaving it to you.

**Progress (bb554d6, mgmt/m3):** the framework is built (mgmt/src/staff_moves.cpp; a pop-up card in the proto and
Unreal; Go to game day / Sim / Watch stop at pop-ups). These go through it now:
- the cut-down (a wall);
- roster room over 90/53 (a wall). Unsigned draft picks count toward the 90, as in the NFL, so the room is asked
  for, never taken.
- cap compliance (a wall);
- fifth-year and team options (they lapse if left);
- the camp staff seat (a wall);
- your draft picks on the clock (a wall);
- the waiver-claim and engine releases for room (an ask);
- trade offers and cover calls lapse instead of the staff deciding;
- a discipline card holds game day;
- depth holes get a one-time head-coach cover.

**Done (ae9af93, 6fb483c, 7c44096):** every item below and in the code sweep now goes through the pop-up.

- **New walls:**
  - each week's practice, the day before the game or bye;
  - the camp programme, while none is picked.
- **Deadlines** (left alone = nothing done, unless noted):
  - play-hurt calls: he plays if able;
  - offer sheets: not matched;
  - futures deals;
  - expiring contracts: the undecided walk;
  - restricted and exclusive-rights tenders: not tendered;
  - captains: those already named stay;
  - code of conduct: the head coach's draft is announced as yours;
  - duties: stand as they are;
  - camp theme;
  - offseason plans: only the plans you set run;
  - joint practices;
  - committee vote: you abstain;
  - owner talk at the trade deadline;
  - sponsor;
  - season ticket price: last season's stands;
  - community programme;
  - agent bundles: declined.
- **Asks** (the staff ask before acting):
  - injured-list moves;
  - late free agents;
  - stash returns;
  - position moves;
  - re-signs;
  - tryouts;
  - June 1 tenders;
  - mentors;
  - meetings;
  - individual training;
  - combine interviews and visits;
  - one-on-ones past their window.
- **Lapse:**
  - poach keep-windows: the player may leave;
  - staff requests: declined.
- Your 48's elevations are only proposed until you set the 48.
- Director auto-assign runs for your club only once scouting is handed over.

Originally (before bb554d6) these acted for your club without a pop-up first. Each should go through it:
- **Silent, a log line after:**
  - the cut-down cuts past 53;
  - fifth-year and team options at their deadline;
  - a staff seat still open when camp opens (the seat has a to-do, but no warning first).
- **Staff take over after a wait:**
  - a trade offer left past its days;
  - a roster-cover call left until game day;
  - a discipline card left until your next game day;
  - one-on-ones the head coach holds after `openDays`;
  - the team meeting the head coach calls for you.
- **Staff defaults you never confirmed** (the pop-up should name them once):
  - the camp theme (the head coach's suggestion stands);
  - the camp programme;
  - each week's practice while you've set none;
  - training options while a player is on his coaches' pick;
  - offseason plans;
  - scouting auto-assign;
  - joint practices and preseason bookings;
  - the draft picks made when you advance on the clock.
- **The existing to-dos** (cover calls, actives, depth-chart holes) already show the staff's pick, and "Delegate"
  hands over the kind. They need the same three choices, worded the same way.

"Leave it to me" is a hard wall where the game can't go on without the fix (too few at a position, over 53 at the
cut-down, no legal 48): Continue stays held until you fix it, take the one-time fix, or delegate. Today's depth-chart
and actives holds already work this way; the cut-down doesn't yet (the staff cut past 53 at the deadline).
The Game Modes, Menus and Saves Bible points to the rule and owns the pop-up's screen behavior.

### Code sweep for the staff pop-up (2026-12-12)

These are more places where the staff act for your club without asking first, beyond the list above. Locations are
in mgmt/src unless a path is given. A **wall** means the game can't legally go on without the decision.

1. **Game-day buttons skip every hold (the most serious).**
   - Go to game day, Sim the game and Watch (unreal FootballHubs.cpp:390-398) call `fast_forward`
     (game_session.cpp:572-597). It closes every open to-do and trade offer as "handled by staff (fast-forward)" and
     never checks the depth-chart or game-day-48 gates. Wall for the 48 and depth holes; pop-up for the rest.
   - "Head coach fills it, play" hands over the depth chart for good, with no one-time fix.
2. **Game day and injuries.**
   - Elevations are applied before your actives check-in (franchise.cpp:1358).
   - Friday play-hurt calls follow the head coach's policy, and neither the calls nor the policy has a setter
     (health.cpp:526-537).
   - IR return windows are opened, players are activated and your weakest player is released to make room
     (injured_list.cpp:219-229). Wall before a window runs out.
3. **Roster, cap and signings.**
   - **Cap compliance:** restructures, pay cuts and releases, including June-1 releases (ai_contracts.cpp:117-163,
     franchise.cpp:1548/1625/1651/1824). Wall.
   - **Draft:** at 90 players your weakest is released for the pick (draft.cpp:430-436). Wall.
   - **Waiver claims:** when your claim is awarded, your weakest player at that position is released
     (franchise.cpp:744-748).
   - **Late free agency:** `fa_late` signs veterans for you and can cut a player (free_agency.cpp:611-679).
   - **Stashes:** a cut who clears waivers is re-signed to your practice squad, and the worst squad player goes
     (roster_games.cpp:336-352).
   - **Poach keep-window:** the staff's pick applies at the deadline (roster_games.cpp:100-153).
   - **RFA offer sheets:** the match decision is made by pricing (free_agency.cpp:552-563). Wall.
   - **Futures deals:** the staff's picks are signed on the decide day (fa_pool.cpp:449-500).
   - **Weekly tryouts:** the staff pick (fa_pool.cpp:344-357).
   - **Position moves:** your aging players are moved to a new position (franchise.cpp:1075-1106).
4. **Contracts.**
   - Undecided expiring contracts are settled after the stop (expiring.cpp:166-177). Wall.
   - `ai_resign` re-signs your players with no hold (negotiation.cpp:704-750).
   - RFA and ERFA tenders (free_agency.cpp:374-415). Wall.
   - June-1 tender rights are taken automatically (free_agency.cpp:756-768).
   - Holdout extensions are rolled for your club too (negotiation.cpp:594-598).
5. **Locker room and coaching.**
   - Captains (locker.cpp:152-162).
   - Mentors at the cut-down (mentoring.cpp:297-317).
   - The camp-opening meeting's tone (culture.cpp:130-141).
   - The weekly post-game meeting (culture.cpp:151).
   - The code of conduct (discipline.cpp:431-442).
   - Training options reset at camp (practice.cpp:1775-1785).
   - Duties and play-calling are re-laid-out at camp, except duties you set (duties.cpp:289).
   - Game plan and dials staff defaults.
6. **Front office and business.**
   - The committee vote when you don't answer (committee.cpp:579).
   - An owner talk used at the trade deadline (franchise.cpp:1783-1788).
   - The sponsor pick after `answerDays` (sponsors.cpp:324-329; no screen shows sponsors yet).
   - Season tickets and the community programme (standing defaults).
   - Staff requests at their deadline (staff_requests.cpp:177-179).
   - A retiring staffer's seat is filled at once, skipping your hiring hold (staff_life.cpp:759-764).
   - Combine interviews and top-30 visits (scoutjobs.cpp:707-758).
   - Agent bundles are declined when their day passes (agency.cpp:471).

Already gated correctly:
- trade offers to you, the practice squad and its protections, cover signings and IR placement, the cut-down lists;
- tags, extensions, front-loads, dead-weight cuts, the offseason floor, camp bodies, practice-squad restock;
- clinics, Black Monday firings, budget room moves, three-team trades.

The start-of-league text at game_session.cpp:455 still says your staff handle roster moves on the way; that is out
of date since M3.
