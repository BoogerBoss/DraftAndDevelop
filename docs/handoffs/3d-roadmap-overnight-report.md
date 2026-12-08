# Overnight report: the 3D game, steps 1–6

_Session of 2026-12-03 evening into 2026-12-04, from `docs/handoffs/3d-roadmap-overnight.md`._

**Nothing was played with a controller.** Every check was one of these:
- a scripted run, using the `-Football*` capture switches;
- the offense bot (it snaps by the play clock and throws to A at 2.4 s);
- a headless test.

The screenshots come from those runs. The feel of the controls, the timing between plays and the sounds still need
your hands and ears.

## How to play

1. Open the game:
   - **In the editor:** open `unreal/Football/Football.uproject`, then press **Play**.
   - **Standalone:** right-click `Football.uproject` and choose **Launch game**.
   - **Packaged build:** `build\package\Windows\Football.exe`. This build is from step 2, before steps 3–6. To make a
     new one, see "Manual steps".
2. The main menu opens on the stadium.
   - **Play Now:** pick the away team and the home team, then **Play**. You are the home team, on offense and on defence.
   - **Franchise:** the management front end. Game day's **Play the game** plays your game in 3D.
   - **Settings:** quarter length (2 minutes by default), the volumes, the play clock and the camera.
3. **Before each snap, the call screen** comes up over the field.
   - Left and right pick a card. Up and down jump to the next group. LB / RB (or Q / E) change the filter. A calls the play.
   - B closes the screen and keeps the call you had.
   - On offense, **View** (Tab) opens the screen again. LB still sets where the QB's eyes start. A snaps.
   - On defence, B picks the next defender (hold the stick to pick one that way), and A says you're set.
4. **Live:** the controls are as before (rulebook 38).
5. **Start** (Esc) opens the pause menu:
   - Resume;
   - Timeout (before the snap);
   - **Instant replay** (the last play);
   - Watch the AI;
   - Restart, or Sim the rest in a franchise game;
   - Settings;
   - Quit to menu.

The command-line switches in CLAUDE.md all still work. New ones tonight:

| Switch | What it does |
|---|---|
| `-FootballQuarterMinutes=N` | Quarters of N minutes; 15 is a full game. |
| `-FootballNoPlayClock` | No play clock. |
| `-FootballNoCallScreen` | Skip the call screen. |
| `-FootballNoReplay` | No automatic replays. |
| `-FootballExitAtFinal` | Quit at the final whistle (for pace runs). |
| `-FootballGifEvery=S` | Take a frame every S seconds, at every stage of the game. |
| `-FootballDebugHud` | The old debug text instead of the HUD. |

## Step 1: the stadium map

Commits: f32dd72 (the map and the stadium) and 0216238 (the packaged-build shot).

**What was built**
- `/Game/Maps/Stadium` is made headless by `Scripts/make_stadium_map.py`: sun, sky, fog, clouds and the ground out to
  the horizon. It is the default map for the game and the editor.
- The turf is painted:
  - the yard numbers every 10 yards;
  - the teams' names in the end zones;
  - (step 6) the home team's name at midfield.
- A bowl of stands: two decks, the crowd mostly in home colours, four light towers. The field is drawn around each
  snap, so the stadium moves with it.
- `-FootballNoStadium` gives the bare field.
- A packaged Win64 build was made and runs. Its data comes from `FootballData` beside the exe.

**Shots**
- `docs/reports/3d-roadmap/step1-stadium-watch.png`
- `docs/reports/3d-roadmap/step1-stadium-gameplay.png`
- `docs/reports/3d-roadmap/step1-packaged-build.png`

**Not done**
- No logo at midfield, only the home team's name; there's no logo library on main.
- The stands are plain boxes with a crowd of coloured blocks. That is the "basic" look; a real stadium is an art job.

## Step 2: menus and HUD

Commit: 9088a2a (shots in 0216238).

**What was built** (all in C++ with Common UI, no widget assets)
- **The main menu:**
  - Play Now picks the two teams and the quarter length.
  - Franchise.
  - Settings, saved between runs.
  - Quit.
- **The pause menu.**
- **The score bug:** abbreviations, team colours, timeouts, possession, quarter, clock, down and distance, the spot, and
  (step 3) the play clock.
- **Result banners.** Green and red only mean good or bad for your side.
- **The commentary lower third.**
- **Halftime and final screens:** the score by quarter and a box score with the leaders.
- The old debug text moved behind `-FootballDebugHud`.

**Shots**
- `step2-main-menu.png`
- `step2-play-now-teams.png`
- `step2-pause.png`
- `step2-final.png`

## Step 3: pace

Commits: b12524e (sim: short quarters and your timeout) and cc3e9a4 (the pace, and the fourth-down call).

### What was built

**Short quarters.** A 3D game has 2-minute quarters (your call). Between snaps the clock runs 8 seconds of game time
(the "runoff"). Everything timed in the sim scales with the quarter's length:
- the two-minute warning;
- the hurry-up;
- the kneel-downs;
- the momentum windows.

That keeps a 2-minute game playing like a real one, only shorter.
- In the sim that came to **29.8 snaps a team**, inside the 25–35 target.
- 15-minute games are unchanged; a test checks that.

All of it is in rulebook 45.

**Between plays in 3D.** After the whistle:
1. Men still on their feet ease off rather than stopping dead.
2. The break: both sides jog from the huddle to the formation in 1.6 s.
3. A 25-second play clock starts. It shows on the score bug.
4. The AI offense snaps by the play clock:
   - with 19 seconds left when hurrying (behind late in a half);
   - with 2 left when milking the clock (ahead late in the game);
   - otherwise with 9 left.
5. On defence, A says you're set, and the AI snaps at once.
6. Your own offense snaps when you press A.

**Fourth down.** On your fourth down a menu asks: **Go for it / Punt / Field goal NN yards** (the distance coloured
green, amber or red), or **Coach's call**. The sim plays your choice. It's new in the sim (`set_fourth_call`), with tests
and rulebook 45.

**Playtest notes 1 and 3.**
- An incompletion now bounces a few times along its line instead of stopping dead.
- A carrier falling forward lands before the whistle and the banner (0.6 s later).

**For unattended runs:** halftime goes on by itself after 8 s when nobody is there to press the button.

### Measured

- **Sim:** 29.8 snaps a team with the 8-second runoff.
- **Real time, a whole game** (2-minute quarters, the offense bot, seed 7, replays on): **22.0 real minutes**.
  - 54 snaps were shown, with 23 and 38 offensive snaps (30.5 a team on average).
  - 4 replays.
  - The score was 0–2: the bot throws to A at 2.4 s every time, so it's no measure of scoring.
- **First half alone:** about 11 minutes, with the AI snapping by the play clock.

### Shots
- `step3-play-clock.png`
- `step3-drive.png`: a drive as a contact sheet, a frame every 2 s from the offense bot's game.
  - Row 1: the kickoff and the first snaps.
  - Rows 2–3: the defence's call screen over the field, with the play clock running.
  - Row 4: a sack banner, more snaps.

### Not done
- The forward fall was only checked in the logs (the banner waits); I didn't see it land on screen.
- The jog back after the whistle is a straight line from where each man finished to the huddle. There is no huddle
  shape.

## Step 4: the play-call screen

Commit: 238f2c5.

### What was built

The call screen covers the field before each snap. Across the top runs the situation bar: who, the down and distance,
the spot, the quarter and clock, the score and the play clock.

**Offense**
- The plays are the pass library's 13 concepts plus the run book's 11 runs, grouped by formation and kind: Run,
  Quick, Dropback, Play-action, Screen.
- The filters across the top are All / Run / Quick / Dropback / PA / Screen.
- Three cards show at a time. Each card has the play's name, its read, and a diagram drawn from the play data:
  - routes with arrowheads (the sim's own route shapes; `route_path` was added to the sim for this);
  - blocks drawn as a "T";
  - pulls for power, counter and trap;
  - the back's path.

**Defence**
- The calls are Cover 3, Cover 1, Cover 1 robber blitz, Fire zone, Cover 2, Tampa 2, Cover 4 and Cover 0.
- Each card shows its zones (as loops), man coverage (dashed) and blitz paths.
- The filters are All / Man / Zone / Blitz.
- Your call replaces the AI's coverage for that snap (`call_defense` in the sim). The AI's variant and side stay.

**Controls**
- **Pad:** D-pad, LB / RB, A, B.
- **Mouse:** click a card, then click it again to call it.
- **Keyboard:** arrows, Q / E, Enter, Esc.
- The play clock keeps running under the screen. If it runs out, the screen closes and the snap goes with the call
  as it stands.

### Shots
- `step4-call-screen-offense.png`
- `step4-call-screen-defence.png`

### Not done
- **Only one formation.** The library has one ("Spread, by personnel"), so up/down has only the kinds to step
  through. More formations come with #148's later slices.
- The diagram is drawn the left-handed way. On the field the play can flip to the other side by the look.

## Step 5: sound

Commit: 7279cbc.

### What was built

**The sound table.** `data/sounds/cues.json` holds the sound table. Each cue gives the sound, its volume, a pitch
spread, how far it carries in yards and which Settings slider it follows. `data/sounds/README.md` explains the format
and has the Fab list.

**Cues**
- The whistle; a double whistle for a flag.
- The QB's cadence and the snap.
- Pads by how hard the two men met: a big-hit sound over a line, and the hit's strength sets the volume.
- The catch and the kick.
- A crowd bed:
  - it lifts with home momentum;
  - it gets loud on the home defence's third downs and hushes for the home offense's;
  - it swells after a big play.
- A roar for a touchdown and a smaller one for a 20-yard gain.
- UI move / confirm / back, and the menu music.
- The volumes come from Settings.

**Placeholders.** The `PH_*` sounds are synthesised by `tools/sound/make_placeholders.py` and imported headless by
`Scripts/import_sounds.py`. They make every cue audible. They aren't meant to sound good.

**Logging.** Every cue is logged as `Sound cue: <name>`. In the drive run (about 5 minutes of the offense bot's game)
the log had 74 cues:

| Cue | Count |
|---|---|
| Cadence | 12 |
| Snap | 12 |
| Whistle | 15 |
| Pads | 18 |
| PadsBig | 6 |
| Catch | 5 |
| Kick | 3 |
| Crowd_Roar | 3 |

### Not done
- **I haven't heard any of it.** The captures run with `-nosound`. The cue log is the proof the game asks for each
  sound at the right moment.
- Real sounds need Fab. See the manual steps below.
- One sound per cue. The pitch spread varies repeats.

## Step 6: presentation

Commit: bf70351.

### What was built

**Uniforms.** The mannequins are painted in the team's jersey colour (the material's "Paint Tint"), with the joints in
the trim colour. The away team wears white when its colour is too close to the home team's.
- Numbers on the chest and back, in the trim colour (or black or white when the trim wouldn't show). They're attached
  to the upper spine, so they turn and fall with the man.
- The numbers go by position slot: the QB 12, the receivers 11 / 84 / 17 / 81, the back 28, the line 72 / 66 / 55 /
  63 / 77, the rushers 91 / 97 / 94 / 99, the back seven 24 / 21 / 29 / 33 / 42 / 54 / 52, and a special-teams set
  for kicks.
- The Meshy body (`-FootballMeshyPlayer`) keeps its own look. The default was not flipped.

**Instant replay**
- **After a big play** (a touchdown, a turnover, or a gain of 20 yards or more), the play runs again at 70% speed.
  - The camera is the broadcast angle: high on the sideline, following the ball.
  - A "REPLAY" banner shows; A skips it.
- **From the pause menu,** before the next snap: **Instant replay** shows the last play on the field where it
  happened, then puts you back at the snap.

**Camera cuts**
- A touchdown cuts to a low shot from the end zone on the scorer.
- A kickoff opens wide from high on the sideline for 2 seconds, then cuts to the view behind the returner.

**The field**
- The home team's name at midfield.
- On each sideline, between the 32-yard lines, a team area: a mat in the team's colour with benches and a white
  restraining line.

### Shots
- `step6-uniforms.png`: the kickoff lined up, both teams in their colours.
- `step6-numbers.png` and `step6-numbers-close.png` (enlarged): the home line's backs read 72, 66, 63, 77, the back
  28; the away rushers' chests read 91, 97, 94, 99.
- `step6-kickoff-wide_k1.png`: the kickoff's opening wide shot (the team areas show along the far sideline).
- `step6-replay.png`: three replays in a watched game, after an interception, a 21-yard first down and another
  interception. Each runs result → REPLAY from the sideline → the next snap. `step6-replay-frame.png` is one frame
  full size.

### Not done
- **The touchdown cut was not seen on screen.** The captured game reached the fourth quarter at 0–3 with no
  touchdown. The code path is the result stage of any touchdown; it built and the other result paths ran.
- **Replays redraw only where the players stood.** Tackles and falls play as the bodies move, but the contact clips
  (wrap-ups, ragdolls) aren't re-triggered, so a tackle in a replay looks softer than it did live.
- The broadcast angle is far, about 45 yards off the ball and 56 feet up. Closer is a one-line change once you've
  seen it.
- Numbers are bitmap text on the mannequin's plates. Real jerseys and numbers wait for the final character (the Meshy
  body has its own number texture). Shoulder and helmet numbers aren't done.
- No midfield logo, only the home team's name (no logo library on main).

## Manual steps (need you)

1. **Real sounds from Fab.** Follow `data/sounds/README.md`, which has the shopping list and the steps:
   1. Open the editor and choose **Window > Fab**.
   2. **Add to Project**.
   3. In the Content Browser, right-click the sound and choose **Copy Reference**.
   4. Paste the reference into the cue's `asset` in `data/sounds/cues.json`.
   5. For loops, open the sound and tick **Looping**.

   No build is needed.
2. **A fresh packaged build** with steps 3–6. Close the editor first, then run:
   ```
   "E:\Unreal Engine\UE_5.8\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun -project="E:\football\unreal\Football\Football.uproject" -platform=Win64 -clientconfig=Development -build -cook -stage -pak -archive -archivedirectory="E:\football\build\package"
   ```
   It takes about 20 minutes. Or use the editor: **Platforms > Windows > Package Project**, and pick `build\package`.
3. **Play it with a pad.** Things to judge:
   - the pace between plays (the 1.6 s break and the play clock);
   - the call screen's controls;
   - the replay's length and speed;
   - the camera cuts.

## Held questions (each with the default I used)

1. **Runoff between snaps:** 8 s of game time in a 2-minute quarter. That gave 29.8 snaps a team.
2. **The two-minute warning in short quarters:** scaled, so it comes at 0:16 of a 2-minute quarter. Everything
   timed scales with it.
3. **Play Now's rosters:** the sim's even default rosters under the league's names and colours. No real players yet.
4. **Franchise from the main menu** has no way back to the menu other than quitting.
5. **The play clock reaching 0 on your offense:** the ball is snapped with the call as it stands. The alternative is
   a delay-of-game flag; say if you want it.
6. **3D franchise games** use 2-minute quarters too, so their stat lines are smaller than simmed games'.
7. **One formation** in the call screen's offense (the library has only one).
8. **Diagrams** are drawn left-handed; the play on the field may flip.
9. **Your defensive call** replaces the coverage. The AI's play-by-play line still names its own pre-snap look.
10. **The menu backdrop** is darker than the game.
11. **Music volume** changes apply from the next play or menu, not instantly.
12. **Jersey numbers** come by position slot. Which slot is which back-seven position is my reading of the body
    order, so a linebacker may wear a defensive back's number now and then. Real numbers per player
    (`mgmt` `jersey_numbers`) need the roster passed into the 3D game.
13. **Replays** fire after every touchdown, turnover and 20-yard gain, including the AI's. That is about 6–10 a game.
    `-FootballNoReplay` turns them off; a Settings switch is easy if you want one.

## Tests and builds

- **Sim tier 1** (`footballsim_tests.exe -tse=slow`): 330 passed. That includes the new short-quarter, fourth-down
  and defensive-call tests.
- **Commentary** (`footballcall_tests.exe`): passed.
- **The editor build** (FootballEditor Win64 Development) was green after each step. The packaged Win64 build was
  made after step 2.
- **Captures:** each step's shots, the drive sheet, and the sound-cue log.
- **After step 6:** tier 1 passed again (330 test cases) and the commentary tests passed (31). The editor build was
  green with the final code.
- **Also folded in** (asked for by the booth session, #110): the director now gives the booth the momentum after
  each play (`fcall::After.momentum`), so its momentum line comes before the next snap instead of one play late.
  It's in the step 6 commit.
- **Not committed by me (other sessions' work, left as found):**
  - the Meshy lines in `FootballPlayerVisual.cpp`, `art/player_meshy/` and `Content/Art/MeshyPlayer/`;
  - the MetaHuman test;
  - the design docs;
  - `playtest-notes.md`;
  - the root `r*.png` / `rep*.png`;
  - the `unreal/Football 5.8*` folders;
  - the booth's files.
- **Nothing was pushed or merged.**
