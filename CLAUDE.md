# Football Sim

A realistic American football game (play on the field with a controller) in a fictional pro
league with deep team management. Unreal Engine 5.8, C++. **Read `docs/HANDOFF.md` first**: it
holds every design decision, the architecture, the milestones (M0–M5) and the tuning targets.

## Working agreement

- **Claude writes all C++.** Rob doesn't read C++; he reviews by building, running and playing.
  Blueprints only where Unreal makes them the natural tool (UI, simple glue).
- Explain every manual step Rob must do (installs, editor clicks, project settings) as numbered
  steps with exact menu paths.
- **Keep the sim free of Unreal.** Nothing under `sim/` may include an Unreal header or depend on
  `unreal/`. The sim builds and tests outside the editor.
- **Keep the rulebook current.** `docs/rulebook.md` is the as-built rulebook (every football rule
  the sim plays, with the numbers as coded and its source). Any change that adds or changes a sim
  rule (coverage, routes, QB, line, runs, tackling, game management) updates its entry in the
  same change; new areas get a new section. Rob reads this instead of the C++. Its "Measured" numbers are
  filled in at a batch end; a step's entry says "measured at batch end".
- Every sim feature gets tests; where it applies, a headless tuning run (`tools/tune`) with
  numbers compared to the targets in HANDOFF section 9, by the test tiers
  (`docs/design/proposals/20-soak-register.md`): every step the quick tests, a batch end the slow tests and the
  full card, a merge or milestone the long soaks. `--fastcheck` only when a change touches fast mode, physics or
  the read engine.
- Show work visually (the 2D debug view or short screen captures) so Rob can judge feel - when feel changes
  (movement, animation, camera, UI).
- Ask before destructive actions (deleting files, rewriting history, overwriting assets).
- **Commit only when Rob asks.** Never commit build output.

## Determinism rules (sim)

- Fixed timestep 1/60 s. No wall clock, no frame-rate-dependent logic.
- One seeded RNG per game (PCG32) owned by the sim. No `rand()`, no engine random.
- Stable iteration order (vectors sorted by id; never let `unordered_map` order affect results).
- All sim maths through the sim's own `Scalar`/`Vec2`/`Vec3` types.
- A replay is seed + per-tick inputs; tests compare state hashes across runs.

## Layout

```
CLAUDE.md
docs/              HANDOFF.md, design notes, tuning reports
sim/               pure C++20 sim (CMake): include/, src/, tests/ (doctest)
tools/debugview/   2D debug viewer (raylib) — M3
tools/tune/        headless tuning runner — M4
commentary/        the commentary booth (#110, text): rules engine + booth; lines in data/commentary/*.json
tools/proto/       UI prototype: Dear ImGui window over the game session (mgmt/…/game_session.h)
unreal/Football/   Football.uproject, Source/ (game module + sim sources), Content/, Scripts/
football-helmet/   helmet source art (Fab), prep script, ue_ready FBX
```

## Commands

Everything outside Unreal (sim, tests, debug view, tuner) from the repo root:
```
cmake -S . -B build/all -G "Visual Studio 17 2022" -A x64
cmake --build build/all --config Release
build/all/sim/Release/footballsim_tests.exe -tse=slow   # tier 1, every step (~1.5 min; replay and hash tests included)
build/all/sim/Release/footballsim_tests.exe -ts=slow    # the slow set (~20 min): batch ends, with the full card; a test over ~3 s gets `* doctest::test_suite("slow")`
build/all/sim/Release/footballsim_tests.exe             # everything
build/all/commentary/Release/footballcall_tests.exe     # the booth, and every line file loads cleanly (tier 1)
build/all/tools/debugview/Release/debugview.exe        # H in-app for controls
build/all/tools/tune/Release/tune.exe --reps 400 [--sweep] [--csv docs/tuning-passrush.csv]
build/all/tools/proto/Release/proto.exe              # the UI prototype (docs/handoffs/ui-prototype-review.md)
build/all/tools/proto/Release/proto_cli.exe --soak 20 # 20 seasons, the sim playing every game; --walk 1: a season through Continue
```
Commentary (#110): `tune --booth N [--booth-why] [--booth-rules]` plays N AI games called by the booth, prints game 1 as a broadcast
(`--booth-why`: the rule behind each line; `--booth-rules`: how often each rule was heard) and the checks over all N (talk share, quiet, repetition, win-probability
calibration). Lines: `data/commentary/*.json` (format and every fact/token in its README); spreadsheet editing:
`py tools/commentary/lines_csv.py export|import`.
Tuner modes (results saved to `docs/tuning-*.txt`): `--passing` (7-on-7), `--eleven` (11-on-11
passes, judged on the NFL coverage mix), `--running` (designed runs), `--tackling`,
`--separation` (how open each route gets per coverage), `--game N [--log]` (N full AI-vs-AI
games vs NFL per-team averages; `--log` prints one game's play-by-play), `--calibrate`, and
`--trace PLAY COV SEED [ai] [eleven] [run]` (positions, jobs and locks every 0.3 s; `--uc` before it: from
under centre), `--qbstats N [--te L] [--probe ID]` (time to throw, how dropbacks end, target shares by position, the
home slot ID (default TE; any `--probe` id, e.g. QBdeep / QBscr / QBaway / QBagg on 1-20) set to L; `--te -1`
splits a 99 tight end's value into catching and blocking), `--ratingeffect N` (#89: one player's rating +20, N
paired games a row; a rating that moves nothing fails; `docs/tuning-ratingeffect.txt`), `--paired N [--cap P] [--pairedonly TEXT] [--pairedmin M]` (#116: the faster
rating-effect test - paired plays from N games' snaps, each rating at 55 / 75 / 95 on the plays it can touch, in expected
points, until clear (not before M plays, default 2000 - stopping early inflates) or P plays; `docs/tuning-paired.txt`), `--paired N --overall --cap P` (#92: every card rating a role weights, by slot, as
management sends it, plus whole positions, P plays each; `docs/tuning-overall.csv`; `py tools/tune/overall_report.py` writes
`docs/reports/overall-formula-review.md`), `--stability [S] [--stab-shuffle] [--stab-nomomentum] [--stab-noinjuries]` (#14 B4: a 32-team league with fixed varied ratings plays S
17-game seasons; each stat's season-to-season r beside real football's, within role, and by role; `--stab-shuffle` deals
every starter to another team each season; `docs/tuning-stability.txt`), `--qbrealism N` (a QB's stat line against real
ranges: an average QB judged, elite / poor / gunslinger / game manager / scrambler beside it; `docs/tuning-qbrealism.txt`), `--soak N [--soak-games G]` (tendencies: random tendencies for every player, the #74
soak checks; `docs/tuning-tendencies.txt`), `--coachsoak N` (coach tendencies #95: N games with play-callers' run <-> pass, tempo and aggression rolled
vs all at 10; `docs/tuning-coachtendencies.txt`), `--pocketlab N` (one interior pass block, head up, N reps a
matchup: how far the guard is walked back each half second, rulebook 16), `--pacheck N` (#98: play-action's bite by alignment,
PA concepts with and without it on the same seeds; `docs/tuning-pacheck.txt`; `--pabite X` scales the bite), `--playcheck [dir]` (#138: the playbook checker over `data/plays`, rulebook 44). Passing
options: `--protection jet|left|right|slide|bob|seven|max|menu`, `--personnel N`, `--scan`, `--chip`,
`--front even|over|under|wide|goal|odd` (also `--running`), `--stunt [--twist]`, `--mug` (double) / `--single-mug`, `--pressbail`,
`--disguise X`, `--hustle N`, `--zone N` (every defender's zone coverage, #112), `--uc`, `--exchange` (a rusher drops, the slot defender blitzes); games: `--staff N` (home staff at N vs average); `--trace` takes `--protection`, `--personnel`, `--exchange`;
games: `--no-menu` (Jet and the half slide only). Fast mode (rulebook 29): `--fast 2` runs any mode in fast mode
(`--substeps S --arm M --ahead X --hold X` override its settings); `--fastcheck N [--reps R] [--seeds B]` plays N games
a mode and R reps a call in full and fast mode on the same seeds, on every core, and judges the match
(`docs/tuning-fastmode.txt`). Position impact (proposal #34, draft): `--impact N [--headline] [--engine full]
[--fullcheck M]` sets one slot to 60 / 90 / 99 on even teams, N games a cell on every core, and writes
`docs/reports/position-impact.md`, its JSON and the draft `data/players/position-values.json`.
Coverage rules come from `reports/` (NFL coverage research); what's not built yet is in
`docs/coverage-next.md`. Game rules (clock, downs, kicks) are data in `fsim::Rules` (game.h).
Third-party code (doctest, raylib) comes in via CMake FetchContent as release archives (git
clones of raylib stalled here). Debug view checks without a human:
`debugview.exe --scenario N --frames N [--replay] [--coverage C] --shot file.png` (exit code 2 = replay mismatch;
`--coverage C` plays every pass rep against coverage call C, e.g. 8 = Cover 0).

Unreal (engine at `D:\UE_5.8`; close the editor first, Live Coding blocks builds):
```
"D:\UE_5.8\Engine\Build\BatchFiles\Build.bat" FootballEditor Win64 Development -Project="D:\football\unreal\Football\Football.uproject" -WaitMutex
```
- The game module compiles `sim/src/*.cpp` directly, one wrapper each in `Source/Football/Sim/` (add one per new sim file;
  a separate plugin module would need DLL exports on every sim symbol).
- Players wear the Meshy football player (`art/player_meshy`, re-skinned onto the mannequin skeleton, so every mannequin
  animation plays on it; team colours from `M_PlayerTeam`). `-FootballMannyPlayer`: the engine's mannequin instead.
- Any map runs a full game via `AFootballDrillGameMode` (global default game mode) and
  `AFootballGameDirector`: you play Home both ways - on offense pick the play and the QB's eyes
  pre-snap, then play QB / ball carrier; on defence the AI calls it and you play one defender
  (rulebook 38; `-FootballSwitchDelay=<s>`, `-FootballDefenceBot` a scripted user for captures; `-FootballOffenseBot` the same on offense: snaps, leaves the stick
  alone - your drop - and throws to A at 2.4 s (`-FootballBotThrowAt=<s>`); with `-FootballGifDir` it shoots only your live snaps;
  the QB throws with Rob's Rokoko capture and takes its shotgun 1-step drop (`art/qb/rokoko_qb.py`, the ball in his palm;
  `-FootballMixamoThrow` the Mixamo throw, `art/qb/mocap_throw.py`; `-FootballKeyedThrow` / `-FootballKeyedDrops` the old hand-keyed ones);
  `-FootballOffenseOnly` the old way (every offense, both teams, defences AI); `-FootballWatch` watches AI vs AI,
  `-FootballSeed=<n>` picks the game. Other modes: `-FootballMode=pass` one pass play after
  another (`-FootballEleven` for 11-on-11), `-FootballMode=drill` pass-rush drill,
  `-FootballMode=tackle` tackling view. The ticker shows the commentary booth (#110; `-FootballPlainTicker`: the plain play-by-play). `-FootballMode=front`: the management front end (run a franchise; the sim plays every
  game; `-FootballFrontAuto=N [-FootballLeague=default-32] [-FootballTeam=ID]` builds a league and presses Continue N
  times, for screenshot checks; `-FootballFrontPlay` plays game day in 3D instead: a look, a `<png>_match.png` shot,
  sim the rest, back to the screen). Game day's "Play the game" hands your game (as management built it) to the 3D
  match and the finished game back (`Front::play_game` / `take_match` / `finish_match`). Management's data: the editor
  reads the repo's `data/`; game builds stage it as `<project>/FootballData` and read that; `-FootballData=<dir>` overrides. Unreal includes only `mgmt/include/footballmgmt/front.h` and links the CMake-built
  management libraries (`build/all/mgmt/Release`), built by the targets' pre-build step `Scripts/build_mgmt.bat`. Screenshot
  check: `UnrealEditor.exe <uproject> -game -windowed -ResX=1280 -ResY=720 -FootballWatch
  -FootballShot=<abs path.png> -FootballShotTime=3`. Kicks (replayed from `Game::kicks()` before
  each snap): `-FootballShotKicks=N -FootballShotKickAt=<s> -FootballSpeed=8` shoots N kicks
  (`<png>_k1.png`...). Tackle review: `-FootballGifDir=<dir> -FootballGifFrames=N` frames, `-FootballGifCarries` (only
  carries), `-UseFixedTimeStep -FPS=60` (a game replays frame for frame), `-FootballGifAround=f1,f2,...` (only around those
  engine frames, from the log's "tackle facts at <frame>" lines), `-FootballPairOnly=<text>` (tackles play only clips
  whose name holds it: BigHit, _Mirror_, relaxed = the originals). Variants: `art/tackle/make_tackle_variants.py` (Blender)
  then `Scripts/import_tackle_variants.py`.
- **Clips (the standard way to film movement, animation or camera for Rob):** `py unreal/Football/Scripts/film.py <out dir>
  [--frames N] [--around Move_Catch] [--slow 2] [--fps 60] [--remake] -- <game args>` - one game at a time (refuses if
  another UnrealEditor runs, kills only its own), a fixed 30 fps step, motion blur off; prints every action logged with
  the saved frame it starts on, and writes `sheet.png` and `film.gif` (the clip, real speed or `--slow`) around the
  `--around` moment. Film a drill, not a game: a catch `-FootballMode=pass -FootballEleven -FootballWatch -FootballCloseCam`,
  tackles `-FootballMode=tackle -FootballWatch`; rare moments (dives) from a game: find the frame with one `--fps 60` film,
  then `--fps 60 -- -FootballWatch -FootballCloseCam -FootballGifAround=<frame>`. Single stills stay `-FootballShot`.
  **To iterate on (Rob 2026-12-08):** GIFs are large and 256-colour (MP4 needs ffmpeg); rare moments still take a
  search run (a drill that forces them would be better); the game renders flat out while filming (fine for a minute,
  not for long runs); the game's close camera is looser than the pass drill's; the drill director doesn't log its frames.
- The game's field (stadium plan steps 1-2, `docs/design/stadium-plan.md`): the turf material `M_Turf` paints every NFL Rule 1
  mark from one mask (`py art/stadium/make_field_marks.py`, then headless `Scripts/make_turf_material.py`). `-FootballOldField` the
  old boxes; `-FootballCollegeHashes`, `-FootballTurf=artificial`, `-FootballWear=<0..1.5>`, `-FootballWet=<0..1>`, `-FootballStripes=<0..0.3>`.
  Lighting (step 3, `FootballLighting.cpp`; materials by headless `Scripts/make_light_materials.py`): `-FootballLight=day|dusk|night|old`
  (default day; old = the map as it was), `-FootballMegaLights` (rim banks as 48 real spot lights; slow without hardware ray tracing),
  `-FootballBankScale=<x>` (try a bank strength), `-FootballStadiumCam` (a wide view of the rims and boards for review),
  `-FootballFrameStats=<s>` (logs average frame / game / render / GPU ms over s seconds after a 5 s settle).
  Crowd (step 4, `FootballCrowd.cpp`; fans by Blender `art/stadium/crowd/make_fans.py`, then headless `Scripts/make_crowd_assets.py`):
  `-FootballOldCrowd` the box fans, `-FootballCrowdSeat=<cm>` (default 55; 43 = about 60k fans), `-FootballCrowdFill=<0..1>`,
  `-FootballCrowdStill` (no animation), `-FootballCrowdMood=H,A|cycle` (force each side's mood: -1 dismay .. 2 wild),
  `-FootballCrowdCam=side|away|end|press|tunnel|sky|skyend|outside` (close on the lower deck, the press box, the tunnel; sky / skyend: high over a rim, out at the skyline; outside: the bowl from 300 m off).
  Bowl (step 5, in `FootballField.cpp`): three decks, curved rake, seats, suites, ribbon boards, press box, tunnel;
  `-FootballOldBowl` the two straight decks as before; portals and aisle rails. Each team's ground (step 6): `data/stadiums/<slot>.json`
  (README there) with roof, surface and capacity from `league/teams.json`; `-FootballHome=<slot> -FootballAway=<slot>` in watch
  games, `-FootballStadium=<slot>|plain`, `-FootballRoof=open|closed`; the midfield logo's and the turf names' materials by headless `Scripts/make_field_logo.py` (names atlas:
  `py art/stadium/make_field_names.py`); a franchise game's crowd is its gate (`FrontMatch::fill`), `-FootballCrowdFill=` overrides.
- Stadium v2 (`docs/design/stadium-plan.md`, its v2 section): the city's materials (`M_Building`, `M_Traffic`) by headless
  `Scripts/make_city_materials.py`; review set `py unreal/Football/Scripts/stadium_set.py <out dir> [--shots] [--stats] [--only a,b]`
  (the same 14 stills and frame times before and after a change; the before is in `docs/reports/stadium/v2/before/`). Video boards (v2 step 3): `-FootballBoardCard=<WORD>[,away|replay]` forces a card (`_` for a space). Weather (v2 step 5, `FootballWeather.cpp`; `M_Precip` by headless `Scripts/make_weather_materials.py`): rolled per game from the ground's `climate`, `-FootballWeather=auto|clear|rain|snow|fog`; `-FootballLight=sunset` (day into night over the game; `-FootballSunsetAt=<0..1>` holds it). Crowd v3 (step 6; `M_Flag`, `M_Flash`, MPC leave/flash by headless `Scripts/make_crowd_v3.py`): `-FootballCrowdLeave=H,A` forces each side's share gone home. Turf v2 (step 7; `M_Turf` snow and `M_FieldName` outline by headless `Scripts/make_turf_v2.py`): wear builds over the game and rain / snow lie on it unless `-FootballWear=` / `-FootballWet=` fix them; `-FootballCrowdCam=endzone` looks down into an end zone. Team identity (step 8): each stadium file's `seats` list + `seatPattern`, `roofStyle`, `banners`, `ringOfHonour` (README there); `-FootballCrowdCam=ring` faces the ring of honour.
- Gameplay camera sits behind the quarterback; stick input is camera-relative.
- Editor Python scripts run headless with `UnrealEditor-Cmd.exe <uproject> -run=pythonscript -script=<path>`.

## Tools on this machine

Git + LFS, CMake 4.4, Visual Studio 2022 (MSVC), Python 3.14 (`py`), Blender 5.3 at
`D:\Blender-5.3.1\blender.exe` (driven headless via Python).

## Git

- Binary assets (`.uasset .umap .fbx .blend .png` …) go through Git LFS (`.gitattributes`).
- Unreal `Binaries/ Intermediate/ Saved/ DerivedDataCache/` and CMake `build/` are ignored.
