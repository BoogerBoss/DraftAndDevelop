# Overnight brief: the 3D game, steps 1–6 of the roadmap

_Rob, 2026-12-03, for a new session to run overnight. Read this whole file first, then `CLAUDE.md`, `docs/HANDOFF.md`
and `docs/reports/proposals-state-and-3d-roadmap.md` (section 3 says what the 3D game has today; section 4 is the
roadmap this brief builds)._

## The goal

By morning, Rob launches the game and gets a game that feels like a basic football video game:
- a stadium map;
- a main menu: pick two teams and play;
- a score bug and banners instead of debug text;
- 2-minute quarters at a real game's pace;
- a play-call screen with diagrams;
- sounds;
- numbered players and a replay.

## How to run tonight

- **Don't stop.** Rob is asleep. Work through steps 1 to 6 in order without waiting for him.
- **Hold your questions.** When something needs Rob's decision, pick the sensible default, write the question and your
  default in the morning report (below), and carry on. Never wait on an answer.
- **Commit after every step.** Rob has said so for tonight: one or more commits per step, each on green. This overrides
  CLAUDE.md's "commit only when Rob asks" for this brief only.
- **Never push. Never merge branches.** Groups 9-10, #97, #91, #46 and proto/ui stay as they are: that is Rob's call.
- **No editor clicks are possible.** Rob isn't there. Do everything in C++, or with editor Python run headless:
  `UnrealEditor-Cmd.exe <uproject> -run=pythonscript -script=<path>`.
  - Anything that truly needs a human in the editor: build what you can around it, and write the clicks as numbered
    steps with exact menu paths in the morning report.
- **If a step is blocked:** do as much of it as works, commit that, note the rest in the report, and go to the next step.
  Don't spend the night on one step.
- **Show the work.** For each step, take screenshots or a short frame capture with the CLAUDE.md capture switches. Put
  them in `docs/reports/3d-roadmap/` (PNG goes through LFS) and link them from the report.
  - Say in the report that none of it was played with a controller.

## Rules that still hold

- **Other sessions' files: never stage them.**
  - Another session has uncommitted Meshy player work: the `MeshyLook()` / `-FootballMeshyPlayer` lines in
    `unreal/Football/Source/Football/FootballPlayerVisual.cpp`, `art/player_meshy/`,
    `unreal/Football/Content/Art/MeshyPlayer/`, and `Scripts/import_meshy_player.py` / `shot_meshy_clips.py` /
    `shot_meshy_teams.py`.
  - When you commit `FootballPlayerVisual.cpp`, stage only your own hunks. Build the staged blob from HEAD plus your
    edits (`git hash-object -w` + `git update-index --cacheinfo`), never `git add` the whole file.
  - Also leave alone: `docs/design/*` changes, `docs/design/proposals/148-play-select-screen.md`,
    `docs/handoffs/playtest-notes.md` (read it, don't commit it), `r*.png` / `rep*.png` in the root, the
    `unreal/Football 5.8*` folders, and `data/commentary` / `tools/tune/booth.cpp` if they show as modified.
  - Step 6 needs the Meshy player as the default. Do it without committing their files: see step 6.
- **Your own files are fine to commit:** `docs/reports/proposals-state-and-3d-roadmap.md` and this brief, in your first
  commit.
- **Builds:** the editor must be closed (Live Coding blocks builds). Close only an editor you started. If Rob left one
  open, note it and work on what doesn't need a build.
  - Builds, cooks and imports can take over 10 minutes: run them in the background, and time-limit every run (`timeout`).
- **The sim stays free of Unreal and deterministic.** Any sim change gets tests and a rulebook entry
  (`docs/rulebook.md`). Run the tier-1 tests (`footballsim_tests.exe -tse=slow` and the commentary tests) for every step
  that touches `sim/`.
- **Rob reads plain words:** yards, feet and mph, never metres.

## Rob's decisions for tonight

- **Playbook:** the first slice of #148 only (step 4).
- **Quarters:** 2 minutes, for games you play in 3D (step 3).
- **Sounds:** Fab, most likely (step 5).

---

## Step 1 — A real game launch

- **The map.** Build a game map with editor Python, saved as `/Game/Maps/Stadium`:
  - Keep the field as `FootballField` draws it; add yard numbers every 10 yards and painted end zones (team colour, a
    name if easy).
  - A simple bowl of stands around it (blockout meshes are fine), a sky, a directional light and sky light, and basic
    post-process.
- **Startup.** Make it the game's default map and the editor's startup map (`Config/DefaultEngine.ini`), so a plain
  launch with no switches plays a full game, with `AFootballDrillGameMode` spawning `AFootballGameDirector`.
  - Every existing switch must still work (`-FootballMode=...`, `-FootballWatch`, the shot and capture switches).
- **Packaged build.** A Win64 Development build with `RunUAT BuildCookRun` (background, time-limited).
  - Management's data is staged as `<project>/FootballData` (CLAUDE.md); check the packaged game finds it.
  - Note where the packaged `.exe` is.
- **Done when:** a screenshot of the new map from the gameplay camera and the watch camera, a packaged build that launches
  to a game (or the exact failure in the report), and a commit.

## Step 2 — Menus and on-screen info (Common UI + C++)

Rob's choice for the Unreal UI is Common UI and C++. The look follows memory: top-nav layout, cobalt accent, stoplight
pills, colour has one meaning. The spec is `docs/design/09-ui-flow.md` and the ImGui prototype (`tools/proto`).
- **Enable the plugin.** Add CommonUI to the `.uproject` and `Football.Build.cs`.
  - Widgets in C++, built with headless Python only where an asset is unavoidable. Gamepad and keyboard both work.
- **Main menu**, the first thing at launch:
  - **Play Now:** pick home and away from the default league's teams, then go.
  - **Franchise:** today's front end, `-FootballMode=front`'s flow.
  - **Settings:** quarter length, sound volumes, the play clock on/off, camera.
  - **Quit.**
- **Pause menu** (Start, or Esc): resume, timeout, restart game, settings, quit to menu.
- **On-screen info**, replacing every `AddOnScreenDebugMessage` in the game director:
  - a score bug (teams, score, quarter, game clock, timeouts, possession);
  - a down-and-distance banner and the play clock;
  - result banners (gain, first down, touchdown, turnover);
  - the commentary ticker as a styled lower third;
  - the injury pop-up restyled.
  - Keep the plain debug text behind a switch (`-FootballDebugHud`) for captures.
- **Halftime and final screens:** the score by quarter and the box score (team and leading players). The final screen
  goes back to the menu, or hands back to franchise exactly as today (`Front::finish_match`).
- **Done when:** screenshots of the menu, pause menu, a play with the score bug, and the final screen; a commit.

## Step 3 — Pace like a real game

- **2-minute quarters.**
  - **Where it applies:** in games you play (Play Now, and franchise games you play in 3D), as the Settings default.
  - **Where it doesn't:** games the sim plays on its own keep the 15-minute rules, so season stats stay real.
  - Set it through `fsim::Rules::quarter_seconds` for that game only.
- **The clock between plays.**
  - The real 40-second play clock would end a 2-minute quarter in three plays. Use an accelerated clock, as football
    games do: between plays the game clock runs off a shorter, scaled amount.
  - Pick the runoff so a game has roughly **25–35 offensive snaps per team**.
  - Keep the 2-minute warning and timeouts working.
  - Measure snaps a game with a scripted run, and report the number. Hold the exact runoff as a morning question.
  - Any sim change goes in the rulebook, with tests.
- **After the whistle:**
  - Players ease off, turn and jog back (playtest note 2, `FootballCoast.h`), not stop dead.
  - The play-call screen (step 4) comes up.
  - They break to the line with the play clock running.
  - The AI snaps by the play clock, not after a fixed 1.2 s.
  - The A button can hurry it.
- **Playtest notes 1 and 3** (`docs/handoffs/playtest-notes.md`):
  - The ball bounces, skids and rolls on an incompletion. This is visual only; the sim's result is unchanged.
  - A carrier falling forward isn't whistled dead before he lands. If that is the sim's spotting rule, change it with
    tests and a rulebook entry.
- **4th down:** punt, field goal or go for it from the call screen. Kicks already animate; keep skip and fast-forward.
- **Done when:** a capture of one full drive at game pace, the measured snaps per game and minutes per game, and a commit.

## Step 4 — The play-call screen (first slice of #148)

The first slice only (Rob's decision). Don't build the coordinator's suggestions, the "?" pop-ups or favourites.
- **Offence:**
  - the plays in `data/plays/library.json` (13 pass concepts, 11 runs) plus the run book;
  - grouped by formation, with tabs or a filter for run / quick / dropback / play-action / screen;
  - three big diagrams across, each drawn from the play data: routes as lines with arrowheads, blocks, motion, the ball
    carrier's path for runs; the play's name and formation under each;
  - pick with the D-pad or mouse, confirm with A;
  - the QB's eyes pick stays, after the call.
- **Defence:** a short list of calls the sim already has (Cover 0, 1, 2, 3, 4, a blitz or two, from the defence's call
  sheet) with simple diagrams: zones as shaded areas, men as lines to their man, rushers as arrows.
- **Placement:** over the field between plays, with the situation bar along the top (down and distance, ball on, clock,
  score, play clock).
- **The diagrams:** a C++ Slate or UMG paint routine reading the same play data the sim loads. No hand-drawn art.
- **Done when:** screenshots of the offence and defence screens and a play running after a pick; a commit.

## Step 5 — Sound

Rob will most likely get the sounds from Fab, but he is asleep and Fab needs his account. Build the whole audio side
now, with placeholders, so his sounds drop in.
- **A sound table.** Every cue by name, in data (a JSON or a DataTable): the asset it plays, volume, pitch spread, and
  how far it carries.
- **The cues:**
  - whistle (play dead, penalty);
  - QB cadence and snap;
  - pads on contact, louder and heavier on big hits (the sim's hit strength);
  - the catch;
  - the kick (punt, kickoff, field goal);
  - the crowd bed, swelling on big plays and quieter on the road team's third downs (#90 momentum gives the signal);
  - the crowd's roar on a touchdown;
  - UI move, confirm and back;
  - menu music.
  - Volumes come from step 2's Settings.
- **Placeholders.** Synthesise simple stand-ins (Python writing `.wav`, then a headless import), so the game is not silent
  tonight: a whistle tone, a thud for pads, a noise bed for the crowd. Name them `PH_*`.
- **For Rob in the morning:**
  - a list of the Fab sound packs or assets to look for, cue by cue;
  - the exact steps to add them (Fab in the editor, import, then which table row to point at which asset).
  - The game must play the real sound the moment a row points at it.
- **Done when:** a short capture (frames plus a note of which cues fired; the audio itself can't be captured in frames),
  every cue firing in a log, and a commit.

## Step 6 — Presentation basics

- **Players.**
  - The Meshy player is the other session's uncommitted work. Don't commit its files or flip its default in their code.
    If its assets are present, the game may use it when it's there: a command-line switch is already in place.
  - Instead, put jersey numbers on the players you control the look of (a decal or a number material on the
    mannequin's chest and back), and use the team colours from the league.
  - Note in the report what's needed to make Meshy the default once that session's work is committed.
- **Instant replay.** After a big play (touchdown, turnover, a gain of 20 or more yards), show a replay. Every play can
  be replayed exactly from its record (seed and inputs, as the kicks are replayed now). Offer it from the pause menu
  for the last play too, with a broadcast-style camera and skip with A.
- **Camera cuts.** A short cut on a touchdown (the scorer) and a wide shot at kickoff.
- **The field:** a midfield logo (the home team's mark from the logo library if it's on main, else its name) and
  sideline areas.
- **Done when:** screenshots and a short frame capture of a replay; a commit.

---

## The morning report

Write `docs/handoffs/3d-roadmap-overnight-report.md` as you go, and finish it at the end:
- **Per step:** what was built, the commit hash, the captures, what isn't done and why.
- **How to play:** where the packaged `.exe` is; or the editor launch; the controls.
- **What Rob must do by hand:** numbered steps with exact menu paths (the Fab sounds; anything only an editor click can
  do).
- **The held questions:** each one with the default you picked and where to change it.
- **The test runs and builds:** what passed, and anything that failed, with the output.
- **A clear line:** "nothing was played with a controller".

Finish by committing the report.
