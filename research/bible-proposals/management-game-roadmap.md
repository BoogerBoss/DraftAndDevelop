# Standalone management game roadmap

Dec 11, 2026 · @Rob

The game is closer than it looks: the engine already runs a full league, and the gap is screens, saves, watching games and finish, in eight milestones.

- **Closest to done:** the season loop with the sim playing every game, the draft, free agency, trades, contracts, the depth chart and game-day 48, the game plan, stats and recaps, and your career. 28 screens are built once in management and drawn by both the prototype and the Unreal front end.
- **Biggest gaps:** real saves (today's replay save breaks on any code change); fog of war on screen (the windows show true ratings, and the code read found truth leaking onto seven screens); no way to watch a game, though the commentary booth exists; empty screens for practice, development, hiring, scouting, the locker room, the business side and league history; no settings, help or difficulty.
- **First milestone you can play end to end (M1), decided 2026-12-12:** a packaged Windows build where you start the 32-team league, play a season to the draft, quit, load in seconds and carry on into year 2, with fog on. M0 before it is housekeeping: merge the five branches main doesn't have yet so one branch builds, and fix the code read's probable bugs (an unmerged audit branch already fixes one of them).
- **Decisions for you:** all eight were settled on 2026-12-12: the Unreal front end, a 32-team league, whole-league saves, Windows first, a publishable beta, instant result and text play-by-play, watch-only game days, and version 1 as this plan's milestones plus mentoring and betting odds. All eight are at the end.

## What exists today

You can already play whole league years with the real sim playing every game, in two windows that draw the same screens. What's missing is mostly screens for systems the engine already runs, real saves, a way to watch games, and finish. Read from GitHub on 2026-12-11: `proto/ui` (cd79628), `mgmt/integrate-backlog` (db5221f), `uniform/c-tailored` (the code read), then rechecked against `main` (dbb0c45) once Rob pushed it. Main holds nothing those branches lack: `proto/ui` already contains all of main plus 65 commits, so the shared screens, the Unreal pages and the Unreal UI plan are still only on branches. About 229 files were still uncommitted on Rob's machine (stadium, uniforms, Unreal source, booth goldens), so those are not reflected here.

| Part | Size | State |
| --- | --- | --- |
| Sim (`sim/`) | About 19,000 lines, 459 test cases | Full 11-on-11 games with special teams, injuries and fast mode; a 20-season soak scores within NFL ranges (23.7 points a team-game, average margin 11.3) |
| Management engine (`mgmt/`) | About 74,000 lines in 126 files, 733 test cases | Nearly every system in Topics 1 to 8 runs: calendar, rosters, cap, negotiation, free agency, trades, draft with AI mocks and grades, scouting and fog, practice and training, health, development, staff, locker room, owner, business and stadiums, your career, Hall of Fame, betting odds. The latest backlog merges (#56, #65, #99 to #128 and others) are marked "built, not yet tested" in their commits |
| Screens as pages (`mgmt/src/pages_*.cpp`, `screen_views.cpp`) | About 4,500 lines | Each built screen is worked out once in management as a `ui::Page` (text, tables, buttons, a chart) and drawn by both windows. 28 pages are built (listed in `pages.cpp`) |
| Prototype window (`tools/proto/main.cpp`) | About 8,000 lines | Dear ImGui on raylib. Eight sections with overview hubs: Home, Team, Staff, Scouting, Transactions, League, Business (switched off), plus the player page and box scores |
| Unreal front end (`unreal/Football/Source/Football/FootballMgmtShell.cpp`, `FootballPages.cpp`) | Shell, hubs and one page renderer | Common UI with controller support, start screen, new franchise, saves, every built page. Rob chose this on 2026-12-03 as the real management UI (`docs/design/unreal-ui-plan.md`) |
| Game session (`game_session.cpp`, `sim_bridge.cpp`) | About 2,000 lines | Your team against 31 AI teams, stops, the to-do list, held trade offers, the staff log, replay saves |
| Commentary booth (`commentary/`) | About 4,200 lines, 26 line files | Calls a game in text from play events; shown in the Unreal ticker and the tuner, in neither management window |
| Design | Topics 1 to 9, about 120 proposals, 21 bibles | Version-1 tables written per topic in mid-November, now background only (this roadmap sets version 1); UI flow specified in `docs/design/09-ui-flow.md`. The bibles are mostly stubs for management systems; the code read lists 61 places where code runs a ruling that was changed or cut |

A league year is about 39 stops, roughly 2 seconds a Continue. Ten speed-up passes cut a 32-team season to about 95 seconds of bookkeeping (eight seasons in 984 s, commit a187707). The planned sections that still have no screen show what the staff do for you: Practice, Scheme and development, Locker room, Staff hiring, Pro scouting, Shortlists, League history, and all of Business (Owner, Finances, Fans and facilities), listed in the prototype's section map (`kRegroup` in `tools/proto/main.cpp`).

## Feature by feature

The engine runs nearly everything a full management game needs; the windows show about half of it. Status is judged against what Football Manager, Front Office Football, Draft Day Sports Pro Football, OOTP and Football GM ship. "Engine" means `mgmt/`; "window" means the built pages, drawn by both the prototype and Unreal.

| Area | Status | What exists | What is missing |
| --- | --- | --- | --- |
| Season loop, calendar, Continue | Works | Day loop `franchise.cpp`, stops and to-dos `game_session.cpp`, overview hubs | Playoffs are one stop, not one per round |
| Schedule, standings, playoffs | Works | `schedule.cpp`, `standings.cpp`, tiebreakers data, 12-team bracket; #132 schedule review built | Standings live in the session (`standings_now`), not the World; the code read finds a 16- and a 17-game season in different places |
| Games played by the sim | Works | `sim_bridge.cpp`, fast mode, NFL-like scoring over 20 seasons | Results only in the management windows; the sim ignores the plan's pass rate and featured players |
| Recap, box scores, stats | Works | Recap with win probability; Stats (leaders, team stats, splits, game logs, records, box scores) and Advanced | Stats are kept by the session, not the World |
| Depth chart and game-day 48 | Works | Packages, backups, empty spots that hold Continue, the head coach can run it; Game-day 48 (sit, dress, elevate) |  |
| Game plan and reports | Works | Calls, unit dials, rotation, featured players; opponent and practice reports | Situational plan by down and distance |
| Draft | Works | Draft room, results; AI mocks and draft grades built (#38, #76, #109) | Board editing, combine and pro days on screen |
| Scouting and fog of war | Engine only | `fog.cpp`, `scouting.cpp`, `scoutjobs.cpp` | The prototype shows true ratings (`main.cpp:3344`); no college or pro scouting screens; the code read lists truth leaking onto seven screens |
| Contracts and cap | Mostly works | Expiring contracts, Negotiation, Contract (the deal by year, reworks, restructures) | A cap overview and all-contracts table |
| Free agency | Works | Bidding against AI teams over 40 days, visits | Late market is a fixed price |
| Trades | Works | Offers, the finder, propose; AI valuation | Three-team trades on screen (the engine has them), "what would make this work?" |
| Waivers, practice squad, IR | Partly | To-do buttons for IR-or-keep and cover signings; elevations on Game-day 48 | Waiver claims and practice squad screens |
| Practice, training, camp | Partly | Preseason plan (joint practices, preseason games); engine practice, #133 training, #127 camp theme, #128 offseason plans | The Practice and Scheme and development screens are empty |
| Development and aging | Engine only | `progression.cpp`, `development.cpp` | A development report and growth history |
| Staff | Partly | Staff chart and log; hiring and careers in the engine | The Hiring screen is empty |
| Locker room, morale, promises | Engine only | `locker.cpp`, `mood.cpp`, `talks.cpp`, `promises.cpp`, discipline (#107) | The Locker room screen is empty |
| Owner, business, fans, stadium | Engine only | `owner.cpp`, `business.cpp`, season tickets and relocation (#104, #105) | The Business section is switched off |
| Your career | Works | Home, Career: offers, interviews, open seats, history, retire |  |
| News and media | Partly | News (your team only); filters and search built (#118); players' posts and fans' voice built (#56, #121) | Reporters and press conferences on screen |
| History, awards, Hall of Fame | Engine only | Honours each season; Hall of Fame, legacy page, season in review built (#119, #100, #124) | The League History screen is empty; honours come from placeholder production, not sim stats |
| Commentary booth | Built, not shown | `commentary/` library and line files | A game-day screen in either management window |
| Save and load | Stand-in | Save and load pages in both windows; replays the seed and every command | A real save: replay breaks on any code change and loads slowly |
| Start screen, new franchise | Works | Start screen, league pick, team pick (Unreal "way in") | Seed and rules options, deleting and renaming saves |
| Settings | Missing | `difficulty-and-settings-bible.md` is a stub | Settings menu (UI flow 7a) |
| Onboarding and help | Missing |  | Front Office Handbook (UI flow 6f), Why? panels, first-season guidance |
| Difficulty | Missing | #51 to be scoped last | One base version first, by Rob's own order |

## Ties to the 3D side, and how it ships

Nothing in the sim or management needs Unreal, so there is nothing to untangle. The work is choosing what the standalone window becomes and packaging it.

**What is already separate**

- The sim (`sim/`) is pure C++20 with no Unreal header, by the project's own rule in `CLAUDE.md`.
- Management (`mgmt/`) does not link the sim at all. Only the small `footballmgmt_play` library (`sim_bridge.cpp`, `game_session.cpp`) joins the two.
- The commentary booth (`commentary/`) is plain C++ with its lines as JSON.
- Unreal reaches management through one narrow header, `mgmt/include/footballmgmt/front.h`. The 3D match is an optional path ("Play the game" on game day); Continue already sims every game without it.

**What still leans on the 3D plan**

- The real management UI is planned in Unreal (Rob, 2026-12-03, `docs/design/unreal-ui-plan.md`), with the prototype as its spec. A standalone management game can still ship that way: it is the Unreal front end with the 3D match switched off. Or it can ship from the prototype. Either way, screens are worked out once as pages in management, so the choice is about the shell, not the content.
- The commentary booth was built to feed the Unreal ticker and a later voice track; no management screen shows it.
- Team identity art (logos) is planned as placeholder SVGs; none exists. Helmets and uniforms exist only as 3D assets.
- A few sim fields wait on sim work (game plan pass rate, featured players, scheme knowledge, rust and loafing reads), per `docs/handoffs/ui-prototype-review.md`. The standalone needs them too.
- One code-read finding touches this directly: a quit 3D game is re-simmed from the kickoff. Without the 3D side that path simply isn't used.

**How the window runs today**

- **The prototype** (`proto.exe`): Dear ImGui on raylib, built with CMake and Visual Studio 2022. Its libraries come in as pinned downloads and are permissively licensed. It reads `data/` (1.5 MB of JSON) and writes saves beside the program. It starts in seconds.
- **The Unreal front end** (`-FootballMode=front`): Common UI screens written in C++, Inter and Font Awesome type (SIL OFL), Kenney input prompts (CC0), controller-first. Saves go to `Saved/FootballSaves`; packaged builds stage `data/` as `FootballData`. It needs the full Unreal build to run.
- **Headless** (`proto_cli.exe`): the same session for soaks and season walks.

**What shipping it standalone takes**

1. A real save format: the replay save cannot survive code changes, and a long save replays for minutes.
2. Saves and settings in the user's documents folder, and `data/` packaged beside the program.
3. A finished look in whichever shell ships: the Unreal shell already has its type, colours and controller prompts; the prototype would need a theme, fonts and icons.
4. A Windows package. From Unreal: a packaged game build that leaves out the 3D content, which also lets the 3D game slot in later. From the prototype: a zip or small installer.
5. Speed: a 32-team season is about 95 seconds of day-by-day bookkeeping after the speed-up passes, against about 7 seconds for its games. Fine a Continue at a time; it is what makes fast-forwarding and loading slow.

## Build order

Eight milestones, each ending in a build you can play and hand to a friend. Each one keeps the rule that your staff decide whatever has no screen yet, so nothing is ever half playable.

1. **M0 — One branch, one build.** Main is pushed (dbb0c45) but holds none of the branches below. Merge into it `fixes/audit-2026-12-09` first (2 commits, 81 behind main: the F1-F21 audit fixes, including the traded-friend bug at `relations.cpp:418`), then `proto/ui` (65 commits ahead), `mgmt/integrate-backlog` (24), `mgmt/group9-10` (1) and `uniform/c-tailored` (8 ahead, 50 behind: the code read, the bibles and booth plan phases 2-7); `contact/integration` is 3D only and can wait. Commit or set aside the 229 loose files. Then fix the rest of the code read's probable bugs that touch the season loop (`depth.cpp:424` up\_by\_21 never fires, `plan_mode.cpp:189` assumes 32 teams, `practice.json:264` learning/100 on a 1-20 trait, `owner.cpp:389`, `analytics_ingest.cpp:506`) and its self-contradictions (16 vs 17 games, free agency `untilWeek` 8 vs 4, two roster-minimum tables). Run the untested backlog merges through the slow tests and a 20-season soak.
   - Done when: a fresh clone of main builds both windows, all tests pass, and you play a week in the Unreal front end from main.
2. **M1 — A season you can come back to (the first real loop).** Real saves of the whole World with an autosave at every stop; scouted ratings (fog) everywhere, with the code read's seven truth leaks closed; standings, season stats and honours kept in the World and drawn from the sim's real stats; a packaged Windows build of the front end with the 3D match switched off, `data/` beside it and saves in your documents folder.
   - Done when: you install the package on a clean machine, start the 32-team league, play preseason to the championship game and the draft, quit in October, load in seconds, and start year 2. A save round-trip test and a two-season headless walk pass.
   - Decided 2026-12-12: Rob picked this as the first milestone. Considered and not chosen: the Proposal session's roadmap, which started with one 8-team season in the prototype window and added hidden ratings and real saves later.
3. **M2 — Watch your game.** A game-day page with two ways to follow a game: instant result, straight to the final score, or a watched sim with the scoreboard, drive summary, play-by-play text and the commentary booth, at a speed you pick, with skip to the end. You watch only: the game plan is set beforehand and the head coach makes the game-day calls. The sim starts reading the game plan's pass rate and featured players. The week's betting odds (#126) show on the schedule and the game-day page; they are built but untested, so M2 tests them against real lines.
   - Done when: you watch a whole game called by the booth, and the box score matches what you watched.
   - M2b, a nice to have for later: Call and result, where you call each play and see the result as text. No 2D field view.
4. **M3 — Build the roster yourself.** College and pro scouting screens with scout assignments and shortlists; draft board editing and the combine; the undrafted scramble; a cap overview and all-contracts table; waiver claims and the practice squad; three-team trades and "what would make this work?".
   - Done when: you run one offseason with every roster move yours and the staff touch nothing.
5. **M4 — Run the team week to week.** Practice, individual training, camp theme and offseason plans; the development report and growth on the player page; the Hiring screen and staff duties.
   - Done when: you play a season with practice and staff set by you, and a player's page shows why they grew.
6. **M5 — The people and the building.** The Locker room screen (talks, team meetings, promises, discipline, and mentoring, #8: pairing a veteran with a young player, which feeds development); the Business section (owner goals, budget, facilities, fans, season tickets); news for the whole league with filters, and reporters.
   - Done when: the owner's goals, the budget and the room each change a decision you make in a season, and you can see why.
7. **M6 — The long game.** The League History screen (set history, record book, Hall of Fame, season in review); another speed pass on the day loop; a 20-season soak through the window's own path.
   - Done when: you sim ten seasons in one sitting and the history, records and Hall of Fame read like a real league.
8. **M7 — Ready to ship.** Team logos; the settings menu and new-league options (seed, rules presets, UI flow 7a and 7b); the Front Office Handbook, Why? panels and first-season guidance; one base difficulty; deleting and renaming saves; a playtest round with players who have never seen it.
   - Done when: someone new installs it, plays a full season without help, and wants to start a second.
   - Decided 2026-12-12 (decision 7): M7 ends in a publishable beta, so it also adds an installer, crash reports and a names check on team, city and college names. The store is still to pick.

M1 is the largest single step, because writing the World to disk touches every system. It goes first because every later milestone needs saves that work, and outside players can't test anything without them. M3, M4 and M5 can run in any order, or side by side in separate sessions, once M2 is in.

## Decisions for Rob

Eight choices shape the plan. Each has a recommendation; the build order above assumes all eight. Rob decided all eight on 2026-12-12. The details behind 2 and 3 are in the two sections after the table.

| # | Decision | Options | Recommendation |
| --- | --- | --- | --- |
| 1 | Which window ships | The Unreal front end with the 3D match switched off (your 2026-12-03 plan) · The prototype window, themed · Both | **Decided 2026-12-12: the Unreal front end ships.** It already has the start screen, saves, controller support, type and colours, and it draws every page management builds, so no screen is built twice. It also leaves room for the 3D match to slot back in as the second product. Keep the prototype as the fast test window, and as the fallback if a UI-only Unreal package turns out too heavy. |
| 2 | How much goes in version 1 | This plan's milestones, plus the backlog items you pull in · Everything in the design backlog (items #1 to #168) | **Decided 2026-12-12: this plan sets version 1, and the mid-November topic tables are background only.** Version 1 is what the milestones build, plus two items Rob pulled in from the out list: #8 mentoring (M5) and #126 betting odds (M2). Groups 13 and 13b (agency business, players' posts and more) are built but untested, so the 24 items that stay out are switched off for 1.0. I suggest pausing new engine systems until the screens catch up. |
| 3 | How a game is shown | Results only · Text play-by-play with the commentary booth · A 2D field view | **Decided 2026-12-12: instant result and text play-by-play with the booth (M2).** Call and result is a nice to have (M2b). No 2D field view. |
| 4 | What you control during a game | Watch only · Key calls (fourth downs, two-point tries, timeouts) · Call every play | **Decided 2026-12-12: watch only.** The game plan is set beforehand and the head coach makes the game-day calls. Calling every play belongs to the 3D game (#148). |
| 5 | Default league | 32 teams · 8-team quick league | **Decided 2026-12-12: 32 teams.** Rob picked the 32-team league for the first milestone. Keep the 8-team league as a quick start and for tests. |
| 6 | Saves | Keep replay saves · Write the whole World to disk | **Decided 2026-12-12: write the whole World.** Saves from before 1.0 need not load in 1.0. |
| 7 | Who it is for at first | You and friends · A public release (itch.io, then Steam) | **Decided 2026-12-12: a publishable beta.** It lands in M7, which adds an installer, crash reports and a names check (team, city and college names cleared against real ones). The store, itch.io or Steam, is still to pick. |
| 8 | Platform | Windows · Windows plus consoles or Mac later | **Decided 2026-12-12: Windows first.** The controller-first Unreal shell keeps consoles possible later. |

## Version 1 in detail (decision 2)

**Background only.** This roadmap supersedes the version-1 tables written in the design topics in mid-November (Rob, 2026-12-12): version 1 is what the milestones build, plus mentoring and betting odds, which Rob pulled in from the out list below. For reference, here is what those tables held (2026-11-16 to 2026-11-18); Topic 1 never got one.

- **Topic 1, League and world (no table):** 32 teams; the Classic preset of 16 games and a bye; 4 preseason games; presets editable at setup; market size as data. Marked later: expansion, relocation, the competition committee, league crises.
- **Topic 2, People:** full ratings, hidden ratings and tendencies; position proficiency, roles and the current archetype lists; scouting shown as letters with confidence, number bands, scout notes, two boards, practice reports and simple scout bias; full development; 9 personality traits, preferences and a couple of example personality archetypes; staff with 33 ratings, careers and growth; early negotiation (in-season extensions, a pitch window, cooling-off); history stored for legacy; name, hometown and college lists with a real-name check. Later: mentors, more archetypes, coach trades, coaching trees, tampering, legacy traits, sons of former players.
- **Topic 3, Building the roster:** full pro roster rules (53, 48 active, practice squad, IR and reserve lists, waivers, cut-downs); depth chart with formation packages; tags; a 7-round draft with two boards, undrafted signings and juniors returning; draft-day trades, conditional and comp picks; the supplemental draft; the full pro contract model; negotiation, reputation and holdouts; free agency in days with verbal agreements; trades with AI valuation; AI GMs with philosophies; practice squad poaching. Later: agents as people, visits, a development league, shareable draft classes, a college all-star game.
- **Topic 4, Running the team:** schemes; a stock playbook per scheme; the full game plan; opponents reading your tendencies; practice days, intensity, focus and rust; individual training and position retraining; the offseason programme; facilities; injuries, recovery, the Wednesday report and playing hurt; in-game fatigue and season wear; rotation; simple travel fatigue; seasonal fog bands; coach special traits. Later: custom playbooks and a play designer, the career health pool, time zones, game priority tags.
- **Topic 5, Locker room and story:** mood with dated reasons; morale on the field; preferences; hierarchy, social groups, troublemakers and trade requests; chemistry, pairings and team bonding; buy-in and atmosphere; captains; coach influence; code of conduct and suspensions; meetings; approval from 5 groups; team identity; team rivalries; the storyteller for contracts, the locker room, media and on-field events; press conferences for big moments; news feed, recap and decision cards. Later: playoff grudges, player rivalries, staff, off-field and league stories, player social posts, stress and break events.
- **Topic 6, Owner and business:** the owner with personality, goals and firing; season reviews and meetings; budget areas; 5 facility types; ticket, suite, concession, merchandise, TV and playoff revenue; ticket demand; 3 business staff roles; 7 fan types, fan confidence and home-field atmosphere; the business layer setting (off, delegate, full); local taxes. Later: sponsors and naming rights, stadium projects, relocation, a team sale.
- **Topic 7, Playing vs managing:** involvement levels Play, Coach, Call-and-result and Sim, with jump in and out at any snap; call-and-result shown as text and a 2D replay; per-play grading behind the fog; game-day decisions; difficulty as a smarter opponent; the career timeline. Later: key moments and 4th quarter only, 3D big-play clips, game priority suggestions, single-position mode, coordinator trust.
- **Topic 8, Interface and tools:** the to-do list; delegation policies; staff suggestions; the offseason calendar and checklist; Why? tooltips that respect the fog; a dense PC-first layout with controller support; basic accessibility; news, awards and power rankings; stats, records, history, the transaction log and an almanac; developer stat checks; sim controls and multi-season sim; difficulty and league sliders; versioned saves with autosave; editors; import and export; Commissioner mode and multi-team control. Later: honours (retired numbers, ring of honour, Hall of Fame stories), full accessibility, mods, scenario mode.

**Out of version 1: backlog items no milestone covers.** The engine work in groups 1 to 12 runs in every milestone, with the staff deciding whatever has no screen yet. #118 news filters (M5), #119 Hall of Fame and #124 season in review (M6), and #127 camp theme (M4) are already in milestones. On 2026-12-12 Rob pulled in #8 mentoring (now in M5) and #126 betting odds (now in M2). These 24 stay out and are switched off for 1.0:

- **Bigger systems:** #42 agents as people, #16 coaching trees and front-office awards (hiring itself is in M4), #56 players' posts, #100 legacy page, #104 new stadium and relocation, #142 in-game play creator.
- **Group 13, nice to have:** #65 agency business, #121 fans' reactions feed, #122 community work, #86 trade history between teams.
- **Group 13b extras:** #99 a "just hired" start, #101 follow anyone, #102 compare staff, #103 owner budget news, #106 ribbon-cutting news, #123 scheme eras.
- **3D side:** #148 play-selection screen, #149 pre-play visuals, #167 and #169 play visuals.
- **Parked:** #138 and #139 plays as data, #120 play-action concepts, the fantasy-draft start.

Difficulty (#51) is in version 1: M7 builds one base difficulty, and the rest is scoped last.

## Game-day options as first scoped (decision 3)

From Topic 7 (7.1, V6) and the UI flow's game-day segment (agreed 2026-11-17), picked per game:

- **Instant result:** straight to the final score.
- **Sim, watched:** a drive tracker at speed; jump in at any snap; it stops at halftime.
- **Call and result:** you call each play on the play-call screen and see only the result, as text and a 2D replay.
- **Coach mode:** you call each play and watch it play out.
- **Play:** full control on the field, which is the 3D game.
- **In Call and result, Coach and Play:** a halftime screen with team stats and adjustments; timeouts, challenges, fourth downs and two-point tries are yours or left to the head coach.
- **Later:** key moments only, 4th quarter only, 3D big-play clips, a live ticker of other games.

Without the 3D side, Play drops out, and Coach mode needs a field to watch: a 2D view grown from the debug viewer, or 3D later. Decision 3's options line up with these: results only is Instant result; text play-by-play with the booth is Sim watched and Call and result as text; a 2D field view is Call and result's 2D replay and Coach mode.

**Decided 2026-12-12:** instant result and Sim watched with the booth; Call and result as a nice to have; watch only, with no 2D field view.

One standing rule runs through the plan: anything the window doesn't show yet, your staff decide, and the staff log says what they did. That is how the prototype works today, and it means every milestone is playable even with screens still missing.
