# Queue items 1 and 7: choices made without asking

_Management session, 2026-11-22, branch `mgmt/queue-1-7`. Rob approved items 1 and 7 ("Yes, do 2-4"); these are the
calls the brief didn't settle. Any of them is a one-line change if Rob wants it otherwise._

## Item 7: practice-squad protections, the pro weekly rule

1. **When the choice is made.** On game day, just before the Wednesday injury report is built (the report and the
   choice come together, as the brief says). Poaching runs the Tuesday after the game, so a protection set on game day
   covers that week's poaching window.
2. **Lengths.** `protect_player(world, team, id, weeks)`: 0 = indefinitely, 1 = this week only, N = N weeks from the
   current week. Expired protections are cleared at the next choice. The old season-long `set_protected` still works
   and means "indefinitely".
3. **AI teams.** Each week an AI team drops its expired protections and fills the free slots (up to 4) by **#9 value x
   poaching risk**. Poaching risk = the share of the other teams whose poach bar at that player's position group he
   clears (their second keeper's value plus the poach margin, the same bar poaching itself uses). A player nobody would
   poach isn't protected. AI protections are this week only, so they re-pick weekly.
4. **The user's longer protections stay.** If a team (the user) set a longer protection, it keeps its slot; the AI
   logic only fills free slots. The user's team is treated like an AI team for the free slots until the to-do list
   (queue 5) asks the user instead.
5. **The old A2 choice** ("season") stays available in the rules file as `practiceSquadProtectionScope: "season"`; the
   pro rule set now says "week".

## Item 1: sim hookups (`mgmt/include/footballmgmt/sim_team.h`)

6. **Receiver 2 (the other slot)** is the next-best wide receiver, not the second tight end: the sim puts the second
   tight end there itself in 12 personnel from `te_block`.
7. **Blocking ratings** for linemen and the tight end are pass and run blocking averaged where the sim has one
   blocking number.
8. **The punter's hang** is the average of kick power and kick accuracy (management has no hang-time rating).
9. **The returner**: the special-teams chart's KR. If that player already plays as another person (a starting
   receiver, say), he keeps that person and still returns kicks (`st_depth.kick_returner` points at him); the sim's
   spare returner person goes to the next KR on the chart.
10. **The special-teams core**: the chart's gunners first, then the best unused backup linebackers, defensive backs,
    receivers, backs and tight ends on the average of speed, tackling, pursuit, block shedding and blocking in space.
11. **The special-teams depth chart**: the sim's own `default_st_depth` for the units, with management's gunners on
    the punt unit's [0] and [1] and management's kick and punt returners set; marked as set, so the sim doesn't
    re-pick it.
12. **The special-teams coach**: the `special_teams` duty's effective rating (1-20) x5; 50 when nobody holds it (the
    sim's old default).
13. **Not applied yet (follow-ups):** out-of-position proficiency, rust and morale on the ratings handed to the sim;
    the league's game rules (the sim's defaults are used until a GameRules adapter exists); snaps, loads and injuries
    written back to management; the backs' usage (`rb_share`, `third_down_back` stay -1, the sim decides);
    game-day inactives (management has none yet). Nothing in the league week calls the adapter yet: league results
    still come from management's own game model.
