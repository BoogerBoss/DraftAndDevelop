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
- re-signing negotiations, extensions and restructures, free-agency bids for anyone you don't bid on yourself (you
  decide who to re-sign, tag, tender or let walk at the Expiring contracts stop, and bid in Free agency);
- the draft when you Continue past it (the draft room lets you pick; see below) and undrafted free agents;
- the cut-down (you can release players yourself first);
- the game plan unless you set it (Team → Game plan), scouting, staff hiring and duties.
Trades are yours: the AI never trades for your team; offers to you wait on your to-do list (2 days, then the staff
decide).

## What's rough or missing

- **Ratings show the truth** (no fog): the prototype tests the flow, not scouting.
- **Stats are traditional only**: box scores, player stats, game logs, leaders and team stats are in (see Stats
  below); splits, records and the advanced metrics of the data hub (#14) aren't.
- **Saves replay** (see Save and load below): loading takes about as long as simming those days did.
- **Signing after the main market** (past free agency's 40 days) gives the player the contract the market sets for him.
- **The depth chart** sets the starter per slot (that's what management keeps); backups follow.
- **Playoffs**: management plays the whole bracket on one day, so there's one playoff stop, not one per round.
- **Ties**: a playoff game never ends tied (the sim plays overtime periods until someone wins). The bridge's coin flip
  is left only for a regular-season game in a league with ties off.

## For the 3d session (sim) — written down, not changed

1. (Done on main: playoff overtime.) Also: league-wide, fast-mode games run a little touchdown-heavy (5.5 a game)
   and the home side wins only ~50%.
2. (Done on main: `Game::player_line`, now in the box score, player pages and the data hub.)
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

1. **The draft room** (5e) as a live event: pick or let staff, one pick per Continue. (Done: see below.)
2. **Negotiation** (5a) for signing and re-signing, with the agent's asks. (Extensions, re-signs and free-agent
   bidding done: see below.)
3. **Expiring contracts and tags** at the re-signing stop. (Done: see below.)
4. **Game plan** screen (Topic 4 dials the sim already reads: blitz and man lean). (Done: see below.)
5. **Player stats leaders** once the sim reports per-player yards. (Done: see Stats below.)
6. **Save / load** (done in the ImGui window: see below).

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

## Save and load (the ImGui window)

**Save / Load** sits in the top bar beside the next-stop box. It opens a panel:
- **Save**: a name (it suggests your team and today's date) and Save (Overwrite when that name exists).
- **Load**: every save in the `saves` folder beside `proto.exe`, newest first, with its team, date and league. Load
  replays it; the top bar shows how far it has got ("replaying the league, now at Oct 3 2027"), then the window opens
  where you saved.
The new-league screen lists the same saves under "Or load a save".

How to try it:
1. Run the window (desktop shortcut, or `build/all/tools/proto/Release/proto.exe`), build a small league
   (stage4-8), pick a team and Continue a few times. Change something (a depth-chart starter, a signing).
2. **Save / Load** → Save.
3. Close the window, open it again, and pick the save under "Or load a save". You're back on the same day with the
   same roster, to-dos, scores and standings; Continue plays on exactly as it would have.

**How a save works (a design call for later).** Management can't write a World to disk yet, and building that is
management's job (it touches every system). So a prototype save is the league's seed and options plus every command
you gave (each Continue and where it ended, depth changes, signings, releases, trades, to-do answers), and loading
replays them: one seed and the same commands make the same league. Games you played in 3D go in as their box scores,
so they come back as you played them. A save checks itself when it loads (the day, the transaction count and a
fingerprint of every player must match) and says so if the code has changed under it ("the league came out
differently from the save"). The cost: loading takes as long as simming those days did (a small league: seconds a
month; the 32-team league: about 3-5 minutes a season on this machine). Real saves need management to serialise the
World; this one is a stand-in that keeps working until then.

Shot: `ui-proto-shots/save-load.png` (the panel open after a save: New York, Sep 20 2027).

## Game plan (Team → Game plan)

Your plan for every regular-season game, part by part: tick a row to set it yourself, untick to hand it back to your
staff. Each row says what reads it, and the staff's column shows what they drew up for your last game.
- **Calls**: pass rate and play action (management: your offence's identity and how opponents read you; the sim calls
  its own plays), **blitz rate** and **man coverage** (the sim: your defence's aggression and man lean).
- **Unit dials** (-3 safe .. +3 bold) for the quarterback, the defence, the ball carriers and the returners: the sim
  reads them through the players' tendencies (deep shots, gambling for the ball, reaching for the line, fair catches).
- **Rotation** per position group (keep fresh / normal / grind): management's wear and the backups' snaps.
- **Featured players** (up to two): kept in the plan, but nothing reads them yet (written down for the sim session).
Changes are saved when you let go of a control and are used from your next game. "Hand it all back to the staff"
clears your plan. Saves keep it.

How to try it: Team → Game plan before a game day; set blitz to 50% and the QB dial to +3; Continue through the game;
the row's staff column and the line under the table show what was used. Shot: `ui-proto-shots/game-plan.png` (blitz
45%, man 20%, the QB dial +2 and the backs kept fresh, beside the staff's plan for the last game).

## The draft room (Scouting → Draft room)

The draft is three stops now: round 1, rounds 2-3, and the rest (one a day, as management runs it). On each:
- **Next pick** (where Continue was) makes one pick: the team on the clock picks as its AI would, trades up included.
- **To my pick** makes picks until yours is on the clock; **Draft** on a board row picks that player; **Let my staff
  pick** makes your pick the way your staff would.
- **Finish today** is the old Continue: every team, yours by your staff, makes the rest of today's picks.
The screen shows your board (your scouts' order, players still there) beside every pick so far, yours in gold. Saves
work in the middle of a draft.

How to try it: Continue to the draft (a hard stop in the spring), then To my pick and Draft someone from your board.
Shot: `ui-proto-shots/draft-room.png` (New York on the clock at pick 7, its board on the left, the picks so far right).

## Expiring contracts (Transactions → Expiring contracts)

A hard stop the day before the negotiating window: every player whose contract ends, with his ask, his free-agent
class and your staff's word (hover it for their reason and the value of each option). Decide re-sign, tag, tender or
let walk per player, or take the staff's word on every open one; at Continue your staff decide whatever is still
open. "re-sign" leaves the deal to your staff at the negotiating window, at management's price; **talk** takes you to
the negotiation screen to make the deal yourself now.
How to try it: Continue through a season to the Expiring contracts stop (early March), decide a few, then Continue.
Shot: `ui-proto-shots/expiring.png` (New York's 20 expiring players at the Mar 8 2028 stop).

## Negotiation (Transactions → Negotiation)

Extensions and re-signs with your own players (expiring ones first in the list; **talk** on the expiring screen opens
it on that player):
- **His ask**: money a year and years, guaranteed money and his band, why (his preferences, your reputation, your
  GM, promises: each as a +/- share), and the deals his agent points to. If he won't talk (testing the market,
  cooling off) it says so.
- **Your offer**: money a year, years, the contract's shape (cap-friendly, even, team-friendly, max guarantees), void
  years and promises (he starts, no trade, a later extension). It starts at his ask.
- **Check** asks whether he'd sign; nothing happens. **Offer** makes it: he signs if he accepts; a lowball (under
  85% of his ask) costs you reputation, as management rules.
It's management's own negotiation (`negotiate_extension`), so the AI's rules apply to you too. Other teams' players
in free agency: see Free-agent bidding below.

How to try it: Transactions → Negotiation, pick a player whose deal ends this year, Check at his ask, then lower the
money and Check again; Offer when it says he'd sign.
Shot: `ui-proto-shots/negotiation.png` (New York's centre DaRius Marworth: his ask, its reasons and his agent's
comparable).

## Free-agent bidding (Transactions → Free agency)

In free agency's main market (40 days from the league year's first day) other teams' free agents are a contest, not
a price tag. It's management's own free-agency engine; your offer simply sits beside the AI's:
- **Offer** on a player opens his panel: his ask from you, his fit with you and his interest, the teams he's
  considering (as far as your staff know: a word each, leading / in the mix / outside chance) and your offer form
  (money a year, years, shape, void years).
- **Make offer** puts it in. Your other open offers count against your cap room, as the AI's do.
- At the end of each day every player with offers signs with the one that pulls hardest, if it's within reach of his
  ask. The pull is the money at his value of the deal's shape, then what he wants (role, coaching, contention), a
  visit, his agent and your reputation. His ask falls each day nobody meets it. Rivals raise their offers when they
  see another team bidding; your offer stays as you set it.
- The panel says whether your offer is within his reach ("he signs tonight unless a rival's pulls harder") or short.
- **Change offer** raises or lowers it; **Withdraw** pulls it; **Visit** invites him (he can decline; a visit raises his
  interest in you).
- Your staff stay off players you're bidding on; other teams still bid. The hold lasts this league year, even after
  you withdraw, and your staff still bid for everyone else.
- **Stops**: free agency's opening day (your offers go into its hours, against everyone's), day 1 (the market after
  opening day), and every day while you have an offer out. Each result goes on the free agency screen and the staff
  log ("Signed ... (your offer)" or "... signed with Boston").
- After the 40 days the late market is the AI's (veterans sign when a team has a hole); Sign there gives him the
  market's price, as before.

How to try it: Continue to free agency's opening stop (or load a save there), Transactions → Free agency, Offer on a
player, set the money near his ask, Make offer, Continue a day.
Shot: `ui-proto-shots/free-agency-bidding.png` (Cleveland on day 1: an offer at the ask to long snapper Justice
Midburn, who's "leading" with you; the next stop is day 2 because the offer is out).
Shot command: `proto.exe --team CLE --to-fa --screen "Transactions/Free agency" --shot <png>`.

Seen while building it (for management, not changed): at free agency's opening every team in the test league had
only a few million of cap room (Cleveland $2.95M of $344.5M, New York $0) after cap releases on the day before. The
market's best players then sign with few bidders. It may be the same roster-AI story as London's cut to 35.

## Stats: box scores, player pages and the data hub

main is merged into proto/ui, so the sim's per-player stat lines (`Game::player_line`, the kicker's and punter's
lines) reach the window:
- **Box score** (Recap → Our game → box score, or any result's box): under the team stats, each team's players by
  section: passing (C/ATT, yards, Y/A, TD, INT, sacks, rating), rushing, receiving (with targets), defence (tackles,
  assists, sacks, pressures, pass breakups, INT, forced fumbles, missed tackles), kicking (FG, 50+, long, XP, points),
  punting (average, net, inside the 20, touchbacks) and returns. The sections add up to the team line: the
  receivers' yards are the passing yards, the backs' carries the team's rushing.
- **Player page → Stats**: a row a season in each section he has numbers in (team and games), and a career row.
- **Player page → Game log**: one season, a row a game (week, opponent, result) in each section.
- **Data hub → Leaders** (a new menu, the start of #14's Stats area): sixteen leader boards, top 10 each: passing
  yards / TD / rating, rushing yards / TD / yards a carry, receiving yards / catches / TD, tackles, sacks,
  interceptions, passes defended, field goals, net punting and return yards. Rates need half the leader's volume.
  Your players are in gold; "Your team only" and "Playoffs too" filter it.
- **Data hub → Team stats**: each team a game (points for and against, yards, passing, rushing, yards allowed,
  giveaways, takeaways, third downs, penalty yards, time of possession) with its rank in brackets. Click a heading to
  sort.
- A save keeps every player's line in the box scores of games you played.
- No 3D work: the stats come from the results-only games, as everywhere else in the prototype.

Leaders and Team stats now live under Data hub → Stats (next section).

How to try it: Continue through a few weeks, then Data hub → Stats → Leaders; click a name for his page, then Stats
and Game log; Recap → Our game opens the box score.
Shots: `ui-proto-shots/stats-leaders.png` (after week 8), `team-stats.png`, `box-score.png` (New York 34, Los
Angeles 17), `player-stats.png` and `game-log.png` (New York's QB Sawyer Wynwood).
Shot command: `proto.exe --to-week 8 --screen "Data hub/Stats" --view Leaders --shot <png>`.

## The data hub (#14 Part C, C1-C4)

proto/ui now has management's analytics (#14 Part B, merged from mgmt/group9-10): every sim play is counted, the
models give each play its expected points, and each week ranks every player in his position group and every team
against the league. The hub shows it in one menu, **Data hub**, with two tabs.

**Stats** (the traditional numbers), each a button row under the tab:
- **Leaders** and **Team stats** as before, now with a **Career** choice in Leaders' season list (every season added
  up).
- **Splits**: a team's offence by situation (home / away, each quarter, each down, 3rd and short / medium / long, red
  zone, in wins / losses, against each opponent): plays, yards a play, EPA a play (expected points added: how much a
  play changed the expected score), its rank against the league's same split, success rate, first downs, touchdowns.
- **Game logs**: a team's games, a row each (result, plays, pass share, EPA a play on offence and allowed, success,
  3rd downs, giveaways, takeaways); click one for the box score. A player's game log stays on his page.
- **Records**: the best season (every season played in the sim, playoffs included) and the best single game (the games
  the league keeps logs for: this season and last) in twelve categories; "Your team only" for the club's own.
- **Box scores**: a week's games (or the playoffs); click one to open it.

**Advanced** (the catalogue's ~70 metrics):
- **Player card**: pick a team, then a player (grouped QB first). Four blocks: Style, Efficiency, Value (wins above
  replacement), Small sample. Each metric has its number, a **percentile bar** (red low, grey the middle, blue high;
  already flipped where lower is better; a style metric's bar is a neutral purple), its rank in his position group
  ("2nd of 8") and its band tag (Skill / Production / Luck, from your 2026-12-02 bands). Hover a name for what it
  measures and its sample. Under the card: your director's tidbits on him. The same card is on every player page
  (**Card**, next to Game log).
- **Team dashboard**: the same layout for a team against all 8 (32): Efficiency, Tendencies, Luck, Coaching (the head
  coach's 4th-down calls against the model).
- **Leaderboards**: any metric (picked by group), any position group, "Small samples" to show who's short of the
  minimum, "Your team only".
- **Tidbits**: everything your director of analytics wrote in your opponent and practice reports, and the analytics
  writer's public ones; filter by the team it's about, the tag (Game plan, Self-scout, Scouting, Contract,
  Regression) and a player's name. Never another club's reports. No director: the writer's only, and a line saying so.

**Filling in (C4)**: in week 1 (and through the offseason) the hub opens on **last season's** numbers, with a line
saying why and a **Show 2028** button; from week 2 this season leads. A metric below its sample is greyed and unranked
(the card puts a player's in Small sample; the dashboard greys them in place).

**Saved views**: every hub tab has a Saved views list and a name box: Save view keeps the tab, season, team, metric,
group and filters under that name (beside the saves, `hub-views.cfg`); picking it puts them all back.

How to try it: Continue to week 8 (or load a mid-season save), open Data hub → Advanced → Player card and click through
your players; then Leaderboards, pick "EPA per dropback" or "Separation allowed"; Tidbits; then Stats → Splits and Game
logs. For filling in, play into the next season and open the hub in week 1.

Shots (`ui-proto-shots/`, Cleveland, seed 2027): `hub-player-card.png` (week 8, QB Casey Birchwick),
`hub-team-dashboard.png`, `hub-leaderboard.png` (average depth of target), `hub-tidbits.png`, `hub-splits.png`,
`hub-game-log.png`, `hub-records.png`, `hub-box-scores.png`, `hub-week1.png` (2028 week 1: last season's card, the
filling-in line), `hub-player-page-card.png`.
Shot command: `proto.exe --team CLE --to-week 8 --screen "Data hub/Advanced" --view "Player card" --shot <png>`
(`--view` is the tab: Leaders, Team stats, Splits, Game logs, Records, Box scores; Player card, Team dashboard,
Leaderboards, Tidbits). Week 1: `--stops 45` instead of `--to-week 8`.

Saved views were checked by build only (clicking can't be scripted in the screenshot check). C5-C7 (reports, game
day, search) are the next section.

What I noticed in the numbers (for management, not changed): **Win probability lost by decisions** reads 0 % for
Cleveland in both seasons I looked at (2027 week 8, 2028 week 3), while its 4th-down calls agree with the model only
72-87 % of the time; a disagreement that costs nothing may be worth a look.

## The data hub in the rest of the game (#14 Part C, C5-C7)

Your **director of analytics** writes tidbits after each week's games; his quality (his fit x the film and analytics
facility) sets how many (about 2-5 a report), how well they're picked, how often he reads luck as skill and how much
context he adds. Every screen below says who he is and his quality, or, with no director, that there are no tidbits and
no advice (every number stays public).

**Reports (C5)**, a new screen under **Team → Reports**, two buttons:
- **Opponent**: the next opponent's eight most striking team numbers (public: every club sees them; percentile bar
  and band), then the **Tidbits** your director wrote on them after the last games (tag, who, the line; Regression =
  a luck number he expects to fall back).
- **Practice**: the **Tendencies** he wrote on your own team (Self-scout and Regression), then the latest practice
  notes on your players (#25: participation and the reader's note, notable ones in gold).
- **Player pages** show his Scouting and Contract tidbits under the header (up to three), and free agency's offer
  panel shows them for the player you're bidding on.

**Game day (C6)**, a new **Win probability** button on Home → Recap:
- A **graph** of your win probability before every play of your last game (the public model: blue above 50 %, red
  below; the quarters marked), the **eight plays that swung it most** numbered on it and listed (when, who had the
  ball, the play, your WP before and after).
- **4th downs: the call against the model**: every 4th-down call in the game, both teams, with each option's win
  probability and conversion / make chance (* the model's pick) and the WP the call cost.
- **The advice setting** ("Game-day advice from your director, in games you run"). With it on, your calls get the
  director's line in gold ("Director: Go for it: 58 % to convert, WP 47 % -> 46 %"): what he'd have said, since your
  head coach ran this game. Off, or with no director (the box greyed out), no lines; the numbers stay.

**Search (C7)**: a **"Filter by any stat or metric"** box: 16 box-score season counts (passing yards ... snaps) and
every player metric in the catalogue, grouped. Pick one, then "at least" / "at most" a number, or (a metric)
"percentile at least" (75 to start). A player with no numbers that season (a rookie, no snaps) is left out.
- **Free agency**: on the filter line under Position; a Filter column shows each player's value and percentile bar.
  The season is the hub's default (last season's in the offseason).
- **Trades**: a new **Trade finder** section (fold it open) searches every other club's roster, with a position
  choice; the best percentile first, a row each with his value, bar and your director's first tidbit on him (hover
  for all). Click his team button to open the proposal with that club, him ticked on the get side.

How to try it: Continue to week 8 (or load a mid-season save). Team → Reports (Opponent, then Practice); click a player
in a tidbit for his page. Home → Recap → Win probability; untick the advice box and watch the gold lines go. Then
Transactions → Trades, open the Trade finder, pick "Wins above replacement" and slide the percentile; click a team
button. For free agency, play to the next March and filter the list the same way.

Shots (`ui-proto-shots/`, Cleveland, seed 2027, week 8 unless said): `hub-c5-opponent.png` (vs Chicago, week 9),
`hub-c5-practice.png`, `hub-c5-player-page.png` (Boston TE Clifford Granfield: two Contract tidbits),
`hub-c6-recap-wp.png` (the 7-28 loss at Boston), `hub-c6-no-director.png` (the same with no director),
`hub-c7-trade-finder.png` (WAR, 80th percentile and up: 27 players), `hub-c7-free-agency.png` (2028 free agency, day 1,
WAR 60th and up: 8 players).
Shot commands: `--screen "Team/Reports" --view Opponent|Practice`; `--screen "Home/Recap" --view "Win probability"`;
`--view filter:<key>:<percentile>` on Trades or Free agency (e.g. `filter:m:war:80`; `--to-fa` for the market);
`--view tidbits:Card` opens the best player your director has tidbits on; `--no-director` removes your director for the
shot only.

Not built: the advice line inside a game you run. The ImGui window has no live game (your head coach plays them), and
the 3D game doesn't read `GameSession::advice` yet (management exposes it; Unreal's game day is the next step for
whoever wires it). The recap shows what the line would have said instead. Two-point tries and timeouts have advice
in management but no review here (the recap reviews 4th downs only, as management's decision review does).

What I noticed in the numbers (for management, not changed): the director's line puts the snap's WP before the arrow
and the chosen option's after, so his best call can read as a loss ("Go for it ... WP 47 % -> 46 %": going is still
the best option, the punt is 46 % too). Comparing against the next-best option might read better.

## The look (style mock-up, 2026-12-02)

Chosen with Rob over a few rounds (FM26's sleek tiles as the starting point, not its purple). The prototype opens in it;
**F2** switches to the first mock-up (the sidebar layout with the same colours), `--classic` starts there.

- **Layout**: the sections across a top bar (club badge, record and place on the left; the date, the next stop, save,
  the to-do bell and Continue on the right), each section's screens as pills under it, a trail when a player or box
  score is open over a screen, the staff's ticker along the bottom. No sidebar, no right-hand panel: the screen gets
  the whole width.
- **Tiles**: one dark ground, tiles a step lighter with a thin bevel (a light top edge, a dark bottom edge), small-caps
  titles with an icon, a link to the screen behind each tile. Segoe UI in three weights with Font Awesome icons.
- **Colour = one meaning each.** Ratings and every status use a stoplight: red below 60, yellow 60-69, green 70-84
  (bad, average, good: health, contracts ending, morale, results). Elite (85+) is the **diamond** pill: icy white to
  pale blue with a thin cyan edge. The accent, **cobalt**, marks "you / act here" (Continue, the current section and
  screen, links, tile titles) and stays out of all five. Position chips are neutral slates.
- **Built in the look so far**: Home → Overview (the next game as a matchup, what needs you, the club in four numbers,
  the week, last game, division, your director, the league), the **player page** (who he is down a left column with
  overall and potential rings; health, morale, season and practice tiles, your director's lines, then the tabs) and
  **Team → Roster** (search, position-group pills with counts, five numbers, the players grouped by position; each
  row's ... menu opens his page or releases him). Every other screen keeps its layout inside the new frame.
- **Trying colours**: `--accent cobalt|indigo|fuchsia|steel|ice|platinum|magenta|violet|teal|blue|cyan|gold|softgold|champagne|brass|coral`,
  `--elite violet|cyan|blue` (a flat elite pill instead of the diamond). `--screen "Home/Pill sheet"` shows the rating
  pills against nine elite styles.

Shots (`ui-proto-shots/`, Cleveland, seed 2027, week 8): `style-home.png`, `style-roster.png`, `style-player.png`,
`style-pills.png`. Checked by screenshot only (clicking can't be scripted in the screenshot check).
