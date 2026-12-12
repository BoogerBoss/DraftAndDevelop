# UI prototype — inferences and choices

_Branch `proto/ui` (cut from `main` at ca27f5f). Choices made without stopping for questions, as the brief asks
(`docs/handoffs/ui-prototype.md`). Each says what was decided and why; anything Rob disagrees with is a small change._

## Milestone 1: gap check

**What management already exposes**
- `Franchise::advance_day()` runs one day: that day's league events (league year, draft, camp, cut-down, …), trade
  calls, the daily systems, `play_game_day` / `play_playoffs_if_due`, waivers and the AI's roster work. Every team is
  AI: there is **no "user team"** anywhere in management.
- Games: `play_game_day` builds each team's strength and calls `placeholder_score`; `play_playoffs_if_due` plays the
  whole bracket on the first playoff day through `run_playoffs` with a callback. Results go into
  `World::season.results` (`GameResult`: score, touchdowns). Standings are computed only at the end of the regular
  season.
- Commands that already exist: `sign_player`, `release_player`, `set_depth_override` / `clear_depth_override`,
  `answer_trade` / `evaluate_trade` / `execute_trade`, `make_fa_offer`, `place_on_reserve` and more (roster.h,
  free_agency.h, trades.h, depth.h).
- Reads for screens: rosters (`on_team`), depth charts (`TeamFile::depth`), contracts (`World::contracts`), injuries
  (`PlayerFile`), news (`World::news`), the transaction log (`World::log`), the draft (`World::draftHistory`), staff
  and duties.
- **No save / load** in management (only progression's hand-built players). The prototype has none either.

**What the sim needs per game** (`fsim::GameSetup`): two `fsim::Team`s (QB, 5 receivers incl. the back, the tight end
and his blocking, the fullback's blocking, 5 linemen, 4 rushers, 7 defenders, 2 base linebackers, kicker, punter,
returner, the one-deep bench, 8 special-teams core players, coaching, the plan's dials, fatigue and wear per person),
a seed, the playoff flag and fast mode.

**What was missing, and what the prototype added**
| Gap | Added |
|---|---|
| A way for anything but the placeholder to play management's games | `World::gameEngine` hook (world.h) + `GameRequest` (season.h); `play_game_day` hands a week's games over in one batch, the playoffs one game at a time. Empty hook = the placeholder, unchanged |
| A team for the user | `GameSession` (new, `mgmt/…/game_session.h`): one team is yours, all others AI |
| Holding AI trade offers for the user | `World::tradeGate` hook, called at the top of `execute_trade` (trades.cpp, one line) |
| Ratings → sim structs | `build_sim_team` (new, `sim_bridge.h`) |
| Standings during the season | `GameSession::standings_now()` (computes them from the results so far) |
| Stops, the next-stop line, to-dos | `GameSession` |
| Box scores, player game lines | `SimEngine` keeps them per game (management keeps only the score) |

Management files touched (hooks only): `world.h` (+2 members, 1 forward declaration), `season.h` (+`GameRequest`),
`franchise.cpp` (the engine call in `play_game_day` and `play_playoffs_if_due`), `trades.cpp` (the gate), and
`mgmt/CMakeLists.txt` (the new library and tests). Everything else is new files.

## Milestone 2: the sim plays management's games

1. **Its own library.** `footballmgmt_play` (sim_bridge.cpp, game_session.cpp) links management and the sim; the
   management library itself still doesn't link the sim (it only sees the hook's `std::function`). Built only when the
   sim is in the build, like the coaching adapter's test.
2. **Who plays where.** The depth chart's starters, game-day actives only, nobody in two starting slots (the returner
   may also start elsewhere). Sim slots follow the position-impact map (`tools/tune/impact.cpp`): receivers 0 = WR1,
   3 = WR2, 1 = SLOT, 2 = the next receiver on the chart (third-down slot), 4 = the back; defenders 0/1 = CB1/CB2,
   2 = nickel (NCB), 3 = dime (DIME), 4 = MIKE, 5 = FS, 6 = SS; backers 0 = SAM, 1 = the nickel's WILL; rushers 0/3 =
   DE1/DE2, 1/2 = DT1/DT2. A 3-4 team keeps the 4-3 slot ids with its own roles, so the same map works. If a slot's
   list has nobody active, the best active player of the fitting groups plays.
3. **The bench** (the sim's one backup per group) is the best active player left in each group; the 8 special-teams
   core players are the fastest, best-tackling backups left (speed + tackling + ½ pursuit). The sim's own default
   special-teams depth chart (`st_depth.set = false`) places them.
4. **Ratings.** The sim reads the truth through **rust then morale** (`rusted_rating` + `morale_rating_delta`, the
   order sim-integration-notes 2a gives), applied to every mapped rating (the notes say "key ratings"; nothing in
   management says which, so all). The map follows sim-integration-notes section 2; where it leaves a choice:
   - speed = 0.7 speed + 0.3 acceleration; route running = mean of short / medium / deep routes; man coverage = mean of
     man coverage, coverage footwork, flip hips; break tackle = mean of break tackle and stiff arm; elusiveness =
     0.6 juke (the five moves) + 0.2 agility + 0.2 change of direction.
   - ball skills: defenders mean of interceptions and pass breakups; others catch in traffic and spectacular catch.
   - QB: accuracy = mean of the three, decisions = mean of progressions and anticipation, and every split field the
     sim reads (pre-snap, recognition, progressions, anticipation, the three accuracies) supplied directly.
   - blockers: strength = mean(strength, anchor), footwork / technique = mean of pass and run, anticipation =
     mean(anticipation, pre-snap), power = mean of pass and run block power. Rushers: strength = mean(strength,
     power rush), footwork = get-off, technique = technique rush, anticipation = play recognition, finesse = mean(speed
     rush, technique rush).
   - discipline (the sim's 0-100, 75 average) = 75 + 3 × (10 − penalty proneness).
   - kicker: power, accuracy; punter: punt power, punt accuracy, hang = their mean (management has no hang rating).
   - the returner's elusiveness and vision are averaged with his **returns** rating.
   - hidden traits 1-20 as they are; tendencies 0-99 straight onto the sim's 0-100; resilience is the personality trait.
5. **Coaching**: `apply_coaching(coaching_record(...))` (the adapter the sim session built). **Game plan**: the week's
   blitz rate and man rate scale the defensive coordinator's aggression and man lean around their defaults (0.25 →
   50, 0.30 → 50). The plan's pass rate and featured players have no sim field yet (left for the sim session).
6. **Fatigue and wear** per person from `PlayerFile.fatigue` / `wear` (0-1, the sim's units).
7. **Fast mode** for every game (nobody watches a game in the prototype). Seeds: `seed ^ hash("simgame/<season>/<id>")`,
   picked when the game is scheduled and never replayed in the other mode (sim-integration-notes 3.8).
8. **Parallel**: setups are built one after another (they read the World, which has caches); the games run on every
   core (each `Game` is self-contained); results are applied in schedule order, so a season is deterministic whatever
   the thread count.
9. **Ties**: regular-season ties stand (the league's rule). A game that can't end tied (the playoffs) and that the sim
   ends tied after its one overtime period is **settled by the bridge**: a seeded coin gives one side 3 points, shown
   on the box score. For the sim session: playoff games need overtime periods until someone wins.
10. **What comes back**: the score and touchdowns into management (`GameResult`); the box score (quarters, both
    teams' `TeamStats`, key plays, each player's snaps, carries, catches and style line, the QB's passing) and season
    totals per player stay in the engine. **Not** fed back yet: the sim's snaps into `SeasonLine.snaps`, development
    and rust (management still uses its own snap shares there: changing `record_game` is a management-session change),
    and injuries (management's rolls, as the brief says).
11. **Quarter scores** come from watching the score between snaps (`play_next`, the same calls as `play_all`), so the
    game is the same game.
12. The placeholder stays: `SessionOptions::simGames = false` (and `proto_cli --placeholder`) leave the hook empty.

## Milestone 3: stops and commands

13. **When a stop happens.** A stop is a day you see *before* it is played: game day stops on the morning of your
    game; Continue plays it and goes on to Monday. Default stops: **game day** (your games), the **Monday recap** (the
    day after every game week, bye weeks too: then it opens on Scores), **Saturday** before your game only when a
    decision is open. Hard stops: **free agency opening** (the league year's first day), **the draft** (its first day),
    **the cut-down**, **the trade deadline**, **the playoffs** (management plays the whole bracket on the first
    playoff day), and a soft **season review** the day after. Continue always stops at a hard stop; `fast_forward` is
    the only way past.
14. **The new league year begins at its stop.** The day loop begins a league year as its first day starts; the session
    begins it as soon as that day is today, so the free-agency stop shows the new year's dates and schedule (and the
    next-stop box can look past it).
15. **The next-stop box** looks ahead day by day to the next league year's first day; a Saturday counts only if a
    decision is open now (it can't know tomorrow's).
16. **To-dos.** Decision items: **trade offers** to your team. FYI items: **injuries** on your roster (with the fogged
    range); FYIs close themselves after a week. Accept = the staff's recommendation; Delegate = this item and every
    later one of its kind go to the staff. An offer you don't answer in 2 days (`offerDays`) is decided by the staff.
17. **Trades are yours.** AI offers to your team are held by the gate as to-dos with the staff's view
    (`evaluate_trade` for your team). Trades the AI would make *for* your team are not made; the staff log them as
    ideas. A delegated offer is answered at the end of the day, never inside another team's trade call.
    When the staff decide (delegated, unanswered for 2 days, or fast-forward) they **re-value the offer that day**
    and accept only if your side still likes it and theirs isn't breaking its star floor or body count (the first
    20-season soak tripped management's star-floor sanity check on stale offers).
18. **Everything else stays with your staff**: management's AI runs your team as any other (practice, injuries, IR,
    waivers, re-signing, tags, extensions, free agency bids, the draft, the cut-down, depth charts — your depth
    choices are overrides the staff keep while legal). The **staff log** lists their decisions for your team (roster,
    contract and depth moves; not what happened to players).
19. **Commands**: depth chart (make a backup the starter = management's per-slot override; only the starter can be set
    because that's what management keeps), sign a free agent (`sign_player`: the contract the market sets, no
    negotiation), release (`release_player`), accept / reject an offer, propose a two-team trade (the other GM answers
    with `answer_trade`, then it executes), act on a to-do. **Stop** works from any thread and returns at the end of
    the current day.

## Milestones 4-5: the window

20. **Dear ImGui v1.92.7 on raylib 5.5 through rlImGui** (tag `Raylib_5_5`; it needs ImGui 1.92's texture API), both
    as release archives through CMake like raylib and doctest. No manual steps. Windows-only is fine for a throwaway.
21. **The frame** as 09: top bar (date · phase · your team and record; the next-stop box, click for the detail;
    Continue in the corner, Stop while simming), command sidebar (To-do with a count and the six sections — **Business
    hidden**; collapsible), main area with the screen row, context column (status · ticker of the staff's moves · the
    area's to-dos · on Home, your division). Continue ignores clicks for half a second after a stop.
22. **The sim runs on a worker thread**; while it runs the window shows only a progress line (it never reads the World
    mid-day), so it never freezes.
23. **Screens**: Home (Calendar with games, results, league dates and stops; To-do; Recap with Our game · Scores ·
    Standings · Around the league), Team (Roster with release; Depth chart; Injuries with the reserve-list check box),
    Staff (chart and duties; staff log), Scouting (Draft results — the draft room isn't built), Transactions (Free
    agency with sign; Trades: offers and a two-team proposal; Transaction log), League (Standings with the bracket;
    Schedule and results with box scores; News). The player page (Ratings · Contract · Stats · Injuries) opens from any
    name; a box score from any played game.
24. **Each stop opens a screen**: game day → Depth chart, Monday → Recap, Saturday → To-do, free agency → Free agency,
    cut-down → Roster, deadline → Trades, the draft → Draft results, playoffs / season review → Standings.
25. **Ratings shown are the truth** (the fogged view is the real game's; the prototype tests the flow, not scouting).
26. **Plain tables, default font scaled 1.25.** It's for the flow, not the look.

## Milestone 6: the offseason

27. The offseason stops (free agency, the draft, the cut-down) are built as **staff-handled summaries**: the stop's
    banner says what happens, the staff log lists what they did, Draft results shows the class (your picks and round
    one), Free agency lets you sign anyone. Re-signing, tags, the draft room and UDFA aren't separate screens yet (next).

## After the review: management in Unreal (Rob: "Do 1,2,3")

The management session's view (asked at Rob's request) set the shape: a narrow door, CMake-built libraries, after
its branch lands.

28. **The front (`mgmt/include/footballmgmt/front.h`)** is the only management header Unreal includes: plain view
    structs (std::string / std::vector / int) and commands (new league, pick team, Continue, Stop, to-do Accept /
    Delegate). It's in `footballmgmt_play`, beside the game session it drives. Tests: `mgmt/tests/test_front.cpp`.
29. **One worker thread owns the World.** Commands queue to it and return at once; the screen reads a copy
    (`snapshot()`) whenever the version number moves. Management's thread_local caches then never see two threads.
    (They also check themselves against the World's serial, data and week, so the ImGui window's worker / UI split
    is safe as it is.)
30. **No exception leaves the front**: every job catches and shows the reason in `error`. Unreal keeps exceptions off.
31. **Linked, not compiled in**: `Football.Build.cs` links `build/all/mgmt/Release/footballmgmt_play.lib` and
    `footballmgmt.lib`; the targets' pre-build step runs `unreal/Football/Scripts/build_mgmt.bat` (CMake, Release,
    `/MD` like Unreal). `footballsim.lib` is not linked: the module already compiles the sim, and the management
    libraries take their sim symbols from it. No wrapper list for management, no nlohmann or `check` clash in
    Unreal code.
32. **The data folder**: management's default is still `FMGMT_DATA_DIR` (the repo's `data/`, baked in by CMake).
    Since the packaged-game fix (item 41) the front takes a folder (`FrontOptions::dataDir`) and Unreal passes one.
33. **The screen is C++ Slate**, no widget assets: start (pick a league) → pick your team → the season screen (top
    bar: date · team · record, where you are, the next stop and what's on the way, Continue / Stop; columns: your last
    game, the last Continue and the week's scores; the to-do list with the staff's word; your division and the staff
    log). `-FootballMode=front`. It's a bare shell to prove the plumbing; screens grow from the ImGui prototype's.

## After management landed on main: the bridge uses management's team adapter

34. **One team builder.** Main brought management's own adapter (`sim_team.h`, `fill_sim_team` / `league_game_setup`):
    the true ratings, the depth chart's slots, the special-teams chart (gunners, returners), fatigue, wear and the
    coaching. The bridge's `build_sim_team` now calls it instead of its own copy, and adds two things: the club's full
    name and the week's game-plan blitz and man rates (MG24) as the defensive coordinator's dials.
35. **Rust and morale are management's now.** Item 4's "truth through rust then morale" was the bridge's own reading;
    management's adapter reads the true ratings (its #74 unit dials are already in each player's tendencies). Whether
    rust and morale should move a game's ratings is left to management's adapter.

## Game day: the handoff to the 3D match

36. **Your game is built when the engine would build it.** "Play the game" runs the day's Continue; the engine (the
    bridge's `SimEngine`) hands your request to the 3D match at the moment it would have simmed it (after the day's
    practice, depth-chart triggers and game plans) and waits for the finished game, while the other games run on the
    pool. Nothing is built early, so the game you play is the game the league would have simmed - only played.
37. **Full mode.** A game you play is full mode (notes 3.8: a watched game); every other game stays fast.
38. **You play your offense only**; the defences stay AI until defence control exists (the 3D director's own rule).
39. **Sim the rest** (Back / R) finishes the play in progress with the AI, then the AI plays out the game; closing the
    game or failing mid-match lets the sim play that game from the kickoff, so a day never ends without its result.
40. **One tracker**: quarter-by-quarter points and key plays come from `SimGameTracker` (`sim_tracker.h`, sim-only so
    Unreal can include it), the same one the engine's own games use, so a played game's box score reads like a
    simmed one's.

## A packaged game finds its data

41. **Loose files, not cooked.** Management reads JSON with its own code, so `data/` ships as it is: the game target's
    build rules (`Football.Build.cs`, Game and Client targets only) add every file as a NonUFS runtime dependency at
    `$(ProjectDir)/FootballData/<path>`, which packaging stages. The build tool also copies them there at build time;
    that folder is ignored by git (`unreal/**/FootballData/`).
42. **Which folder**: `-FootballData=<folder>` first; then, in game builds only, `<project>/FootballData` if it has
    `league/`; else management's default. The editor never reads the staged copy (it could be stale), only the live
    `data/`. A wrong folder is refused when the league is built ("no league data in ..."), shown on the screen.
43. **Not checked: a full package** (cook and stage). The game target builds and its receipt lists the 132 data
    files for staging; the editor ran a league from a renamed copy named with `-FootballData`.

## Save and load

44. **A save is a journal, not a snapshot.** Management has no World serialiser and writing one belongs to management
    (every system's state), so the session journals every command (`GameSession`: choose team, Continue with the day
    it ended, fast-forward, depth set / clear, sign, release, offers, trades, to-dos) and loading replays it from the
    league's seed. A Continue stopped part-way replays to the same day. Design call for later: real saves (a World
    serialiser in management) - then the journal can go.
45. **Games played outside the engine** (the 3D match, or a match the engine gave up on) go in the journal as their box
    scores (`record_played`; the front records them in `hand_over`) and come back through the engine's own hooks.
    The sim's stats structs are saved as their bytes, led by their size, so a changed struct refuses the save instead
    of misreading it.
46. **A save checks itself**: the day, the transaction count and a fingerprint (every player's team, status, overall
    and ratings) must match after the replay, else "the league came out differently" (the code changed since).
    Saves are JSON in `<proto.exe folder>/saves/`, written to a temp file and renamed.
47. **Not built yet**: save and load in Unreal's front (the session already supports it; the front needs two commands
    and a list), deleting saves from the window, and stopping a load part-way.

## Game plan

48. **Your plan goes over the staff's after they make theirs**: one hook in management (`World::planHook`, called in
    `play_game_day` right after every team's plan and unit dials are set and before any game is built), so the sim's
    teams and the 3D match read the plan you set. Parts you leave unset stay the staff's, per game.
49. **Standing, not per game**: a part you set holds for every regular-season game until you untick it. The season's
    dial sums (#74's habit push) follow the dials actually used. Playoff games have no plans in management yet.
50. **What reads what** is shown on the screen as coded: blitz and man rates feed the sim's defensive dials (the
    bridge's 50 x rate / staff default); the unit dials reach the sim through tendencies; pass rate and play action
    reach only management (identity, how opponents read you); rotation reaches management's wear; featured players
    reach nothing yet.

## The draft room

51. **Two small hooks in management's draft** (`draft.cpp`): `World::draftStop` is asked before each pick a run would
    make and can stop the run there; and the draft's opening (resetting the trade count, the pundits' view, the class
    tiers) runs only when no first-round pick is used yet, so a live round 1 run in several calls opens once. Without
    the hook the draft runs exactly as before.
52. **AI picks stay management's**: Next pick and To my pick call `run_draft_rounds` with the stop, so trades up and
    each team's board work as in a normal draft. Your pick is `make_pick` (management's call for a UI).
53. **The draft is three stops** (draft, draft_day2, draft_day3 events: round 1, rounds 2-3, the rest), all hard.
    Small difference: in a live draft the fog report of the class on draft day (`record_fog_draft`, a soak measure)
    is taken when the day ends, after some picks are already made.

## Expiring contracts

54. **Management had it all** (`expiring.h`, #40 A2): the list with the staff's recommendation and prices,
    `decide_expiring`, and the stop that decides the rest. The session adds the hard stop (the `expiring_contracts`
    event) and journals each decision; the window shows the list and the buttons.
55. **"re-sign" is still the staff's negotiation**: it marks him and the deal is made at the negotiating window by
    management's AI at its price. To make the deal yourself, use the negotiation screen (talk).

## Negotiation

56. **Management's negotiation, unchanged**: the screen shows `player_ask` (the truth: the prototype has no fog) and
    calls `evaluate_offer` for Check and `negotiate_extension` for Offer, so reputation (hard ball, paying your own),
    promises, no-trade asks and the deal's shape work as they do for the AI. Offers are journalled for saves.
57. **Own players only**: free-agent bidding goes through management's free-agency engine (offers over days, the
    player choosing), which needs its own screen; the prototype's Free agency still signs at the market price.
58. **Free-agent bidding is management's engine, with your offer beside the AI's**: your offer is an `FaOffer` in
    `World::faOffers`, decided by `fa_decide` / `offer_pull` like any team's. The prototype doesn't use
    `make_fa_offer`: that drops every team's offer to the player, which suits the AI's one-call use but would wipe
    the rivals in a contest. A new hook, `World::faOfferHold`, keeps your own staff from making or raising your team's
    offer to a player you've bid on; other teams still bid. It lasts the league year (withdrawing doesn't hand him
    back to your staff).
59. **Free agency stops**: opening day (your offers go into its hours), day 1, and each day while an offer of yours is
    out. Without them a Continue from the opening ran straight to the draft, past all 40 days.
60. **No promises in free-agent offers**: management's `FaOffer` has no promises field (the role term is there but
    the screen leaves it to his ask), so the form is money, years, shape and void years.
61. **The kicker and punter by the chart**: the sim keeps their lines apart (`kicker_line` / `punter_line`, they
    aren't sim people), so the bridge credits them to the first healthy man in the special chart's K and P slots,
    the same rule the team adapter (`sim_team.h`, the sim session's file, unchanged) uses to pick them.
62. **The data hub's first screens are its Stats area, traditional only**: leaders, team stats, game logs and season
    lines. Splits, records, saved views and the advanced metrics wait for the full hub; D2 says League → Stats folds
    into the hub, so the leaders live under "Data hub" now.
63. **Leaders' qualifying rule**: a rate (passer rating, yards a carry, net punting) needs half the leader's volume, a
    stand-in for the NFL's per-game minimums that works at any point of the season and any league size.
64. **The bridge's tie-break stays for ties-off regular seasons**: playoff games no longer need it (the sim's playoff
    overtime), but a league with regular-season ties off still gets the coin flip (the sim's regular-season overtime
    can end tied).
65. **Three-team trades go through the session's gate too**: two-team trades are gated once per trade in
    `execute_trade` (after `check_trade`, before its leg runs); three-team deals run their legs directly, so a second
    hook, `World::threeTeamGate`, is checked once in `execute_three_team`. One with your team in it that you didn't
    make is noted as a staff idea and not made (the prototype has no three-team screen yet).
66. **Stand-ins get a box-score row**: when a team has no backup for a bench slot (most often edge rusher, receiver,
    linebacker in the 8-team league once game-day injuries thin a group), the team adapter (`sim_team.h`, the sim
    session's file, unchanged) leaves the slot without a player and the sim plays a stand-in there. His line goes to
    one "Stand-ins (no backup on the roster)" row so the players add up to the team; it's kept out of season stats
    and leaders. Over a test season: 53 stand-in games, one with carries (14 yards).

67. **Merging mgmt/group9-10 for the data hub (2026-12-02, Rob's word)**: group9-10 brings #14 Part B (analytics) and
    groups 9-10, on an older main. Two things fixed in the merge: (a) the rulebook - main numbers its new sections
    39-43 (movement, player intelligence, coverage actions, injuries, momentum) and group 10 had used 39-42 for the
    league's rules, the cap, the league office and changes between seasons; group 10's are now 44-47, with their
    cross-references (`data/league/committee.json`, the group 10 review and inferences) renumbered; (b) group9-10's
    test list had dropped main's `test_movement_league.cpp`; both it and `test_analytics14.cpp` build. Management will
    meet the same two conflicts merging main.
68. **The data hub's reads are a new management file** (`mgmt/include/footballmgmt/hub.h`, `mgmt/src/hub.cpp`,
    tests `test_hub.cpp`) so they're tested; the ImGui screens only draw. One small hook in management's own file:
    `analytics_percentiles_of` (analytics.cpp) ranks any stored season without touching the weekly ranking;
    `analytics_percentiles` now calls it (same numbers, tested).
69. **When the hub switches to this season (C4)**: once the median team has played 2 games (`kHubOpenGames`), i.e.
    from week 2's games. Before that (week 1 and the offseason after the league year turns) it opens on last season's,
    when there is one. A season you pick yourself sticks until you press "Back to the default".
70. **Records**: season bests over every stored season, playoffs included (the store's season counts include them; the
    splits don't). Single-game bests come only from the games whose logs are kept (this season and last; management
    drops older game logs at the new league year), and the screen says so. A permanent record book would need
    management to keep one.
71. **Card blocks**: the hub mirrors management's card (`analytics_player_card`): a player's metric below its sample
    goes to Small sample; a team's stays in its block, greyed. The band tag shows Skill / Production / Luck only; a
    style metric is shown by its bar's neutral colour (D2b), not a word.
72. **Tidbits you see**: your own director's (opponent and practice reports) and the writer's public ones, never
    another club's. The card adds this week's Scouting / Contract read on the player (`player_tidbits`) when it shows
    this season, then your reports' tidbits on him from the season shown.
73. **Leaderboards order** qualified players by value across position groups (the percentile column is within his
    group); small samples follow by sample size. The list stops at 200 rows.
74. **Saved views** live beside the saves (`saves/hub-views.cfg`, JSON; not a save, so the save list ignores it):
    the tab, season (or the default), career, team, player, metric, group and filters.
75. **C5-C7's reads are management files too**: `hub_report` (a report's newest week of tidbits), `hub_stats`,
    `hub_stat_value`, `hub_passes` (the search) in `hub.h`; the game's win probability, swings and 4th-down review in
    a new play-layer file (`hub_play.h`, footballmgmt_play: it reads the sim's play records). Tests in `test_hub.cpp`.
76. **Where the reports live**: the ImGui window had no opponent or practice report screen, so Team → Reports holds
    both. The opponent report is on the next game's opponent (the director writes it after each week's games, for
    the next week); the practice report on your own team, with #25's practice notes under it.
77. **The win-probability line**: the public model's WP at each snap (and each pre-snap flag), carried across
    kickoffs and tries, ending on the result (1, 0 or 0.5). A swing is the change across one play record; kickoffs
    count (a fumbled kickoff is a swing). Eight shown.
78. **The 4th-down review** counts the same calls as management's decision review (a play a flag wiped out isn't a
    call); both teams' calls are listed, yours in gold; the director's line only on yours, only with a director and
    the setting on. "WP lost" is the best option's WP minus the call's.
79. **The advice setting** is the game's `adviceOn` (GameSession::set_advice_on); it isn't a journaled command, so a
    loaded save starts with management's default (on). With no director the box is greyed and shown off.
80. **Search values**: a metric's value and percentile come from that season's ranking (the hub's default season:
    last season's in the offseason and week 1); a box count is his season line. "Percentile at least" drops a metric
    below its sample. The trade finder lists rostered players on every other club, best percentile first, then value.
81. **Shot flags** (screenshot checks only): `--view filter:<key>:<pct>`, `--view tidbits:<tab>`, `--no-director`
    (marks your director as leaving for that run; nothing saved). `--view player:<tab>` now wins over the stop's
    screen (it had been read as the recap's view when the stop opened the recap).
