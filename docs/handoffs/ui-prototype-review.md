# UI prototype — review for Rob

_Branch `proto/ui` (from `main` at ca27f5f), in its own folder `E:\football\.claude\worktrees\proto-ui`. Nothing is
committed yet: say the word and I commit it as one milestone or several. Choices I made on the way are in
`docs/handoffs/ui-prototype-inferences.md`; screenshots are in `docs/handoffs/ui-proto-shots/`._

## What you can do with it

Start a league, pick your team, and press **Continue** through a whole league year: free agency, the draft, the
cut-down, every game week (game day, then Monday's recap), the trade deadline, the playoffs and into the next year.
**Every game is played by the real sim engine** in fast mode (no 2D or 3D view, just the result and a box score).
Between stops you can set the depth chart, sign and release players, answer and make trades, and act on your to-do
list. Everything else your staff do for you, and the staff log says what they did.

## How to build and run it

1. Open **x64 Native Tools Command Prompt for VS 2022** (Start menu → Visual Studio 2022 → x64 Native Tools Command
   Prompt), or any terminal where CMake works.
2. Go to the branch's folder:
   `cd /d E:\football\.claude\worktrees\proto-ui`
3. Configure (first time only; it downloads Dear ImGui and rlImGui like it does raylib):
   `cmake -S . -B build/all -G "Visual Studio 17 2022" -A x64`
4. Build the window:
   `cmake --build build/all --config Release --target proto`
5. Run it: double-click `E:\football\.claude\worktrees\proto-ui\build\all\tools\proto\Release\proto.exe`
   (or type `build\all\tools\proto\Release\proto.exe`).
6. In the window: pick **League** (default-32 is the full league; stage4-8 is the small 8-team one that's quicker),
   press **Build the league** (a few seconds), pick your team, press **Start with this team**.
7. Press **Continue** (top right). The box beside it always says where the next stop is; click it to see what will be
   simmed on the way. Major events show red: Continue always stops there.

No other installs or editor steps.

## What a week and a season feel like

From `proto_cli --walk 1` (default-32: one league year through Continue, the staff's word on every to-do; timed
while a soak shared the machine, so a quiet machine is a little faster):

- **39 stops in a league year**, 74 s of simming in all, **about 2 s a Continue**.
- **A game week is two stops**: game day (Sunday morning; Continue plays the game and the league's other games, 1-2 s)
  and Monday's recap. Saturday adds a third only when a decision waits (trade offers; none came in this run).
- The offseason is **four stops**: free agency opens (3 s), the draft (3 s), the cut-down (12 s: camp and the
  preseason), then the first game day. The playoffs and the season review are one stop each; the trade deadline one.
- 24 FYIs on the to-do list across the season (your injuries), each closing itself when the player is back.

What a week looks like: you land on **game day** with the depth chart open (set a starter, check injuries), press
Continue, and land on **Monday's recap**: your game's box score (score by quarter, team stats, key plays, both teams'
players), every score, the standings, the league's news. Continue again goes to next Sunday.

## The sim playing every game: the 20-season soak

`proto_cli --soak 20 --config default-32` (full results: `docs/tuning-ui-proto-soak.txt`):

| | Sim (20 seasons) | NFL |
|---|---|---|
| Points per team-game | 23.7 (sd 10.0) | ~22-23 (sd ~10) |
| Touchdowns per game | 5.53 | ~4.8-5 |
| Average margin | 11.3 | ~11-12 |
| Home win rate | 0.505 | ~0.53-0.56 |
| Win % spread (sd across teams) | 0.182 | ~0.19-0.20 |
| Best / worst record | 15 wins / 0 wins | |
| Ties (regular season) | 22 in 5,120 games | ~1 a season |

- **Scoring and the standings spread are close to real.** Touchdowns run a little high, and **home teams barely win
  more than half** (the sim's only home edge is crowd noise on the visitors' snap count) — both for the sim session.
- **Time**: a 32-team season took **about 3 minutes, of which the sim's 256 games plus playoffs were about 7 s**
  (all 32 cores). The rest is management's day loop, which takes the same with placeholder results (its own
  10-year soak on this branch: about 167 s a season on the same busy machine). Timed with other soaks running, so a
  quiet machine is faster.
- **Health**: 0 roster-rule failures at season ends; management's 163 franchise sanity checks all ok. (The first run
  had one fail — the staff accepting a held trade offer on a two-day-old valuation broke an AI star-floor check —
  fixed: the staff re-value an offer on the day they decide.)
- Management's own soaks on this branch (placeholder results, through the new hooks): 10 and 20 league years, 0
  days with a violation, 163 sanity checks, 0 FAIL. Tests: management 272 / 272, sim 273 / 273.

## What's delegated because it isn't built

Your staff (management's AI, the same one every other team has) decide these for your team, and the staff log lists
their moves:
- practice and individual training, injuries and IR, the injury report, playing hurt;
- waivers and claims, the practice squad, elevations;
- re-signing, tags, extensions and restructures, free-agency bids (you can still sign anyone yourself);
- the draft (no draft room yet; Scouting → Draft results shows the class) and undrafted free agents;
- the cut-down (you can release players yourself first);
- the game plan, scouting, staff hiring and duties.
Trades are yours: the AI never trades for your team; offers to you wait on your to-do list (2 days, then the staff
decide).

## What's rough or missing

- **Ratings show the truth** (no fog): the prototype tests the flow, not scouting.
- **Player stats are thin**: the sim reports snaps, carries, catches, the QB's passing and its style lines (missed
  tackles, picks, forced fumbles) per player, but not yards, touchdowns, tackles or sacks per player. Box scores have
  full team stats.
- **No save / load** (management has none yet).
- **Signing** gives the player the contract the market sets for him; there's no negotiation screen.
- **The depth chart** sets the starter per slot (that's what management keeps); backups follow.
- **Playoffs**: management plays the whole bracket on one day, so there's one playoff stop, not one per round.
- **Ties in the playoffs**: the sim ends a tied overtime as a tie; the bridge settles it with a coin flip and a field
  goal (shown on the box score). Rare (1 game in 20 seasons).

## For the 3d session (sim) — written down, not changed

1. Playoff games need overtime periods until someone wins (today the bridge settles a tied playoff game).
   Also: league-wide, fast-mode games run a little touchdown-heavy (5.5 a game) and the home side wins only ~50%.
2. Per-player stats in `Game`: rushing / receiving yards and touchdowns, tackles, sacks, pass breakups, per person.
   The box score and player pages are waiting for them.
3. A field for the game plan's pass rate and featured players (management's `GamePlan` has them; the sim has only
   the defensive dials the bridge sets).
4. Scheme knowledge, rust per rating group, playing hurt and loafing aren't read by the sim yet (the bridge passes
   rust and morale through the ratings, which is the order the integration notes give).

## For the management session — written down

1. `record_game` still credits snaps, development and rust from management's own snap shares; the sim's real snaps
   per player are in the bridge's box scores (`SimBoxScore::players`) when you want them.
2. Standings exist only at the end of the season; the prototype computes them from the results each day
   (`GameSession::standings_now`). Keeping them current in the World would help any UI.
3. Hooks added on this branch (small, all in existing files): `World::gameEngine`, `World::tradeGate`,
   `GameRequest` in season.h, and the two calls in franchise.cpp / trades.cpp.

## Suggested next screens

1. **The draft room** (5e) as a live event: pick or let staff, one pick per Continue.
2. **Negotiation** (5a) for signing and re-signing, with the agent's asks.
3. **Expiring contracts and tags** at the re-signing stop.
4. **Game plan** screen (Topic 4 dials the sim already reads: blitz and man lean).
5. **Player stats leaders** once the sim reports per-player yards.
6. **Save / load**.

## Management in Unreal: the bare front end

Unreal now runs a franchise too: `-FootballMode=front` puts a C++ screen over the viewport (pick a league, pick your
team, then Continue through the season). Behind it is the same game session as the ImGui window, reached through one
narrow header (`front.h`); management is linked as CMake-built libraries, which the Unreal build makes first by
itself. Shot: `docs/handoffs/ui-proto-shots/unreal-front.png` (small league, two weeks in).

To try it (close the editor first):
1. Build: `"E:\Unreal Engine\UE_5.8\Engine\Build\BatchFiles\Build.bat" FootballEditor Win64 Development
   -Project="E:\football\.claude\worktrees\proto-ui\unreal\Football\Football.uproject" -WaitMutex`
2. Run: `"E:\Unreal Engine\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"
   "E:\football\.claude\worktrees\proto-ui\unreal\Football\Football.uproject" -game -windowed -ResX=1600 -ResY=900
   -FootballMode=front`
3. Click a league, then your team, then **Continue**. The first launch of this folder's project takes a few minutes
   (Unreal builds its shaders once).

What it has: the top bar (date, team, record, where you are, the next stop, Continue / Stop), your last game and the
week's scores, the to-do list (Accept / Delegate / Dismiss), your division and the staff log. Everything else is
still the ImGui window's; screens move over once the flow settles.

**The data folder.** Management reads its data (league configs, rules, names) as JSON files. The editor reads the
repo's `data/` as before. A packaged game ships a copy beside the project (`<project>/FootballData`, staged as loose
files by the game target's build rules) and finds it by itself. `-FootballData=<folder>` names one explicitly (any build).

### Game day: play your game in 3D

On game day the top bar says today's game and offers **Play the game** beside Continue (Continue still lets the sim
play it). Play the game:
1. The day runs as Continue would (practice, the depth-chart triggers, game plans) up to the kickoff; then your game
   comes to the 3D match - both real teams as management built them, real names on the scoreboard - while the
   league's other games sim in the background.
2. You play your team's offense (pick the play and the QB's eyes, then play QB / ball carrier); their offense and
   both defences are the AI. Start (T) watches the AI play your side too; Back (R) sims the rest of the game at once.
3. At the final, A (Space) goes back to the season: the score you played is the league's result, the box score
   (quarters, key plays, players' lines) is built from your game, and the Continue goes on to Monday's recap.
Closing the game mid-match lets the sim play that game from the kickoff.

Shots (the check without a human, `-FootballFrontAuto=4 -FootballFrontPlay`: small league, week 1 played in 3D, the
AI watching itself, then sim the rest): `ui-proto-shots/unreal-gameday-match.png` (the kickoff, real names) and
`ui-proto-shots/unreal-gameday-recap.png` (Monday's recap: the score from the 3D game is the league's result).

