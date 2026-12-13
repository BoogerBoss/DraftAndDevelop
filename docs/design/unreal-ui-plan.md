# The management UI in Unreal (plan, 2026-12-03)

Rob's decisions (2026-12-03): the UI prototype (`tools/proto`, branch proto/ui) is the spec for layout and content;
Unreal builds it with **Common UI, screens written in C++** (widgets created from code, no designer assets beyond
Common UI's one-time input data). Visual fidelity is the same either way (UMG and Common UI sit on Slate); Common UI
was chosen for the controller: layered screens with input on the top one, focus restored on Back, B as Back
everywhere, button prompts that follow the device, an action bar per screen, LB/RB tabs, menu vs game input.

## Steps
0. **Set-up (files, not editor clicks):** enable the CommonUI plugin in `Football.uproject`; the Common UI viewport
   client in `DefaultEngine.ini`; Common Input settings in `DefaultGame.ini`; controller data per device (Xbox,
   PlayStation, keyboard and mouse) with button icons. The icons need a licence-clean set (CC0 glyphs, e.g. a
   public input-prompt pack): a download Rob approves first; imported by a headless editor script.
1. **The spec:** each screen of the prototype written down: its panels, what each shows, what you can do there,
   and the look (cobalt accent, stoplight and diamond pills, fonts, icons), plus the controller map per screen.
2. **Views in management** (*done 2026-12-03:* `mgmt/include/footballmgmt/screen_views.h`)**:** what the prototype works out itself (the best free agent at your weakest spots,
   Sunday's starters with stand-ins, the hub numbers and to-dos) moves into new management files, one plain view
   struct per screen, tested; the prototype then draws from them too, so both show the same numbers.
3. **The front grows:** `front.h` (the narrow door Unreal uses) gains each screen's view and its commands, on its
   own worker thread as now.
   *Done 2026-12-03 for the shell, Home and the overviews:* `FrontView` carries `shell` (the top bar: badge, record
   and place, date and part of the season, next stop, the bell's counts, where the current stop opens), `home` and
   the six overviews (`screens` = filled once you've picked your team). New commands: `step_day()` (Continue, one day;
   the UI calls it again every min(0.3, 4 / shell.daysToNext) s until `stepAtStop`), `go_to_game_day()`, `sim_game()`.
   The built screens' views and commands come with step 6, one screen at a time.
4. **The Unreal shell:** a style (fonts, colours, brushes), the shared widgets (tile, pill, rating pill, chip),
   the top bar with back and forward, sections and tabs (LB/RB), the action bar, the staff ticker, Continue a day
   at a time.
   *Done 2026-12-03:* `FootballUIStyle` (the look, the shared widgets, the ticker), `FootballMgmtShell` (the shell, Slate
   in C++), `FootballMgmtScreens` (Common UI: a root with a screen stack; the shell screen takes Back and the menu
   input; for your 3D game a match screen goes on top with the game's input and comes off after). The start
   screen, league and team pick before it: step 6, *The way in*. *Done 2026-12-04/05:* the type is Inter and the icons Font Awesome 6 Free
   Solid (both SIL OFL), the action bar's prompts Kenney Input Prompts (CC0) for the device in use (Xbox, PlayStation,
   keyboard and mouse; `-FootballPad=xbox|ps` for shots), loaded at run time from `unreal/Football/UIAssets` (outside
   Content: no editor import; game builds stage it). The bell (or View) opens the to-do list; the disk icon save and
   load (below). Checks: `-FootballFrontGo=<Section>/<Screen>`
   and `-FootballFrontContinue` (the shell's own Continue) with `-FootballFrontAuto` and a shot.
5. **Home's This week and the six section overviews.**
   *Done 2026-12-03:* `FootballHubs` draws them as the prototype does (home_week, hub_team ... hub_business) from the
   front's views: each section's numbers and to-do panel on top, then its panels; a panel's rows stop where it ends.
   A click on a panel opens its screen (step 6 screens show their placeholder until built). Home's buttons call the
   front: Go to game day, Sim the game, and on game day Play the game (the 3D match). Shots match the prototype's
   pages; panel icons wait for the icon download.
6. **The built screens, one at a time** (Roster, Depth chart, Game plan, Trades, Free agency, ...), each with its
   controller pass (focus order, face-button actions).
   *How (2026-12-04):* every built screen is a `ui::Page` worked out in management (`screen_pages.h`, `mgmt/src/pages_*.cpp`,
   tested in `test_screen_pages.cpp`): blocks of text, tables, buttons, a chart, each value worded with its tone. Unreal draws
   every page with one renderer (`FootballPages`). A button's action is `go:Section/Screen[?k=v]` (open a screen),
   `arg:k=v` (the page's own settings: tab, week, team, sort) or a command `Front::page_act` runs (the toast says what
   happened). Controller: the D-pad walks the page's buttons, A presses, X / Y are the page's two face actions (shown in
   the action bar), focus comes back to the same button after the page refreshes. Not on pages yet: text search and saved
   views (no text input on the controller), the prototype still draws its own screens.
   - *Batch 1, Game week:* Calendar (a month grid; a game opens its box score), Recap (our game, win probability chart and
     swings, scores, standings, around the league), Game plan (Staff / Yours per part, steppers, rotation, featured),
     Reports (opponent, practice), Depth chart (packages with < >; a backup button starts him; Staff pick hands it back).
   - *Batch 2, Team:* Roster (group pills, numbers strip, a panel per group: overall, potential, health, morale, contract,
     WAR percentile; Release... asks once), Injuries (reserve lists on request), Staff chart, Staff log (Show more).
   - *Batch 3, Moves:* Free agency (position pills, a stat filter stepped with < >, Sign / Offer / Visit, the offer panel
     with steppers for money, years, shape, void years, promises), Trades (offers, the finder, propose: < club >, + on each
     side, Propose says what they think), Expiring contracts (re-sign / tag / tender / walk, talk opens Negotiation on
     him), Negotiation (his ask, Check, Offer), Transaction log.
   - *Batch 4, League:* Standings, Schedule and results (a week with < >; Box score), News (your team only), Stats (Leaders
     in two columns, Team stats with ranks and a Sort by row, Splits, Game logs, Records, Box scores; seasons and Career
     as buttons, < team > pickers), Advanced (Player card with the team's players beside it, Team dashboard, Leaderboards:
     metric group pills then < metric >, Tidbits by team and tag). The prototype's column-header sorting is the Sort by row.
   - *Home's own (2026-12-05):* To-do (the bell; open items or All, Accept / OK, Delegate, Go to), Save and load (the
     front's page: Save as <team date>, the saves newest first with Load and Overwrite; saves in `Saved/FootballSaves`,
     `-FootballSaves=<dir>`; the start screen lists them too, with team and date). Closing the game mid-load stops the replay
     at the end of its day. Shots: `-FootballFrontSave=<name>`, `-FootballFrontLoad=<name>` (on the first tick), `-FootballFrontStart`
     (the start screen, no league), `-FootballFrontPress=<label>` (after `-FootballFrontGo`: presses the page's first button with that label).
     M8: `-FootballFrontFix` (each pop-up gets its first button: the staff's fix, this once; a watch stopped by
     one is pressed again), `-FootballWatchEnd` (a watched game skips to its final: the scoring summary).
   - *The way in (2026-12-05, Rob's mock-up):* the start screen (Continue = the newest save, New franchise, Load a save,
     Quit; your saves beside it: badge, name, team and where the season stood, date, league size, Load; while a save
     loads the menu shows the date the replay has reached), then New franchise's two steps: pick a league (a card per
     config in `data/league/configs`: teams, divisions, season, playoffs, trade deadline) and pick your team (every club
     by division in its colours, the chosen one's identity, stadium, founded, rival and market beside it; Start with
     <team> builds the league and picks it). The front's `league_choices()` reads the configs without building a league;
     a save records where the season stood (`check.summary`, read by `GameSession::peek`; older saves show team and date).
     Controller: the D-pad / left stick / arrows move, A / Enter chooses, B / Escape steps back; the mouse clicks (a click
     on the chosen card or club goes on). Not here: deleting or renaming saves, settings, league options (seed, rules).
     Shots: `-FootballFrontStart [-FootballFrontStep=saves|league|team -FootballLeague=<id> -FootballTeam=<id>]`.
   - *The Preseason plan and your own depth chart (2026-12-08, management's rulebook 59-60):* Home > Preseason plan (the
     stop on the offseason programme's first day opens it): open until the end of that day, Hand the plan to the head
     coach; Camp focus (a placeholder: the camp theme #127 and offseason plans #128 join here); joint practices (yours,
     with days and how the coaches get on; Cancel; No joint practices this year); the preseason games by week (open /
     booked by you / by the head coaches, results once played; Cancel); every club nearest first (division or conference,
     miles, coaches, their bookings) with Week N home/away and Host / Visit. Team > Depth chart: who runs it (you, or the
     head coach: read-only, Take it over), the empty starting spots in red (they hold Continue at the first preseason game,
     the DepthChart stop opens this screen), each spot a button that opens the pick (players who can play the role, best
     first; Put him here) and Empty; + adds a backup up to the chart's depth. The to-do's depth_holes item's Go to opens
     the chart. Commands: `preseason\t...` and `depth\tset|blank|delegate\t...`; tested in `test_screen_pages.cpp`.
   - *Batch 5, Draft:* Draft room (who's on the clock, To my pick / Next pick / Let my staff pick / Finish today, your
     board with Draft on each player when you're on the clock, the picks so far beside it), Draft results.

Every step: Unreal screenshots (`-FootballMode=front -FootballFrontAuto=N` + a shot) beside the prototype's on the
same league; Rob plays it. The sim doesn't change; management changes are new files plus the front's header.
