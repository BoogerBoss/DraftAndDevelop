# Handoff: player capsules (proposals/player-capsules.md)

For the session that takes over the capsule work (Rob 2026-12-09). The #184 sim work stays with the session that wrote
this (renames, the #184 test triage, #184 tuning proposals). Read first: `docs/design/proposals/player-capsules.md`
(the proposal), `docs/handoffs/capsules-build-log.md` (the step-by-step log), `CLAUDE.md`, and Rob's user-level rules in
`C:\Users\Rob\.claude\CLAUDE.md` (the tuning rule: **propose a rating and a method to Rob before tuning it; report every
tuned number as from -> to at the end of each turn**).

## Where it lives

- Branch `capsules/build`, worktree `D:\football\.claude\worktrees\capsules` (off uniform/c-tailored 14a3051, not main).
  Main has since taken management's #184 release (08fe9fe); this branch hasn't been merged with it.
- Commit on this branch only; commit only when Rob says. Never push.
- Engine `D:\UE_5.8` (Build.bat with `-WaitMutex`; close the editor first). Blender `D:\Blender-5.3.1\blender.exe`.
  E:\football is a backup: never write there.
- Don't touch `mgmt/` or `mgmt/include/footballmgmt/sim_team.h` (management's).

## What's built and committed (one commit per step)

| Part | What | Step / commit |
|---|---|---|
| 1. Every player a capsule | tilt 0 upright .. 1 flat, `lie_dir`, the shadow on the turf; one contact size 0.35 m for everyone (skill players were 0.33 m, linemen 0.40 m); capsule bumping | 1 / 0062b9c |
| Width while standing | the upright circle for space only, by position group: linemen x1.1, receivers and corners x0.95 (`kWidthLine`, `kWidthWide`, body.h; `--no-width` in tune) | 11 / 48c65c8 |
| 2. A fallen player lies flat | slides on with the hit's momentum; the ball spotted where he went down (`Body::fell_at`, `spot()`); down by contact touches any part of a lying body | 1 / 0062b9c |
| 3. Bodies, stacks, piles | stepping over one body (2/3 speed cap, half the cut, a trip: 3.2% of full-speed crossings), stacks a wall the AI steers round, the hurdle (AI and the user's juke buttons; tackled in the air at half break tackle), out of bounds by a landed part, the QB slide's shape | 3 / ad9949d |
| 4. A diver flies | about 0.5 s of flight tipping flat; AI aim turns at most 15 deg toward the carrier plus an aim error (sd 0.12 rad at 75 tackling); hands reaching him in flight bring the tackle roll; the old extra dive miss gone | 4 / 3846513 |
| 7. Arm length sets the reaches | catch radius, tackle reach, breakup reach; the lineman's stretch (0.5 m + his arm over his group's average). Unsent arms = average, so nothing moves until management sends them | 5 / f8e7940, 6 / 5fd5376 |
| Debug view | every capsule's shadow (tipping or down); G toggles the contact ring | 11 / 48c65c8 |

Part 5 (the ball meeting bodies) is a later step by the proposal: not built. (Batted balls by geometry came with #184
group E.)

## Built, NOT committed: Part 6 (the picture, Unreal) with #184 Unreal items 1-6

Compiles clean (FootballEditor, 2026-12-09). **Not checked on screen yet** - the one test clip
(`capsules-shots/ue/lefty`, frames from `-FootballOffenseBot -FootballLefty -FootballGifDir`) was shot from too far to
judge. Files: FootballAnimInstance.h/.cpp, FootballPlayerVisual.h/.cpp, FootballGameDirector.h/.cpp.

- **Drawn to his size** (items 1-4): `AFootballPlayerVisual::SetBodySize(HeightM, MassKg, ArmM, HandIn)`, called each
  play from the sim's `BodyParams` (`SizeBodies` in the game director, pass plays and kicks). Height scales the whole
  body to his capsule's height; build = sqrt(his BMI / the body asset's BMI) across and front-to-back, x0.85..x1.30;
  arms: forearm and hand bones set out x(arm / 0.44 height), x0.9..x1.1; hands x(hand / 9.5 in), x0.85..x1.15. The
  asset BMIs are my guesses from the Meshy prompts (WR 6'1" 200 lb 26.4, RB 5'10" 210 lb 30.1, LB 6'3" 240 lb 30.0,
  the first body 6'2" 225 lb 28.9) - check them. **Hand size isn't sent to the sim**, so hands draw average until it is.
  The old fixed scales (`SetBodyScale` 1.12 linemen, `SetBodyForSlot`'s heights) still run at spawn; SetBodySize
  overrides them each play.
- **Left-handed thrower** (item 5): the anim instance mirrors the whole pose (`FAnimationRuntime::MirrorPose`, _l/_r
  bone twins, mirror axis X - the mannequin faces +Y; verify on screen), the ball in his left hand (GetHandLocation,
  GetBallLocation, the hurdle tuck). From `PassSetup::qb.hand < 0`; `-FootballLefty` forces every QB left-handed for
  review. The throw's aim turn is unchanged (the mirrored clip still throws straight ahead).
- **Hit as he throws** (item 6): when `report().hit_throw` comes on, the nearest defender's arms go on the QB
  (`ReachFor`, 0.5 s), the QB is jolted the way he was hit, and the ball wobbles in flight (+-22 deg, 3 a second)
  instead of spiralling. `TickHitThrow` in the game director.
- **A fallen body lies along its capsule**: pose fields `Tilt`, `LieDir`, `HalfLen` from the sim; down and ragdolled,
  `PullOntoCapsule` pulls the pelvis to his spot and the head to the capsule's end (soft spring across the turf only,
  K 10 x tilt, D 5, capped 1500). The proposal says the picture's own slide (CarrySlide) "goes": not removed yet - the
  pull corrects the ragdoll toward the sim's spot instead. Decide whether CarrySlide should go entirely.
- **A diver flies**: pose `FlyLeft` (s left in the flight); the tackle-dive clip from launch, timed so its 0.75 s span
  ends as the sim lands him; then the existing fall/ragdoll path.
- **Stepping over**: pose `StepOver` (cm to clear: the lying body's top + 8 cm); the swinging foot's IK target lifted
  by up to that, more the higher the clip already has it.
- Not done from Part 6: a stumble clip on a trip (a trip uses the existing fall clips), the hurdle clip on a hurdle and
  a tackle on an airborne hurdler (the existing EAction::Hurdle plays; not checked against Part 3's hurdle), the paired
  dive tackle (no clip), the QB slide on its capsule (existing Slide action, unchanged), a high-step clip (Rob's, if
  the foot lift doesn't look right). The pass-play director (`-FootballMode=pass`) doesn't fill the new pose fields.

## Open for the capsule work

1. **Look at Part 6 on screen** and film the clips (players to size, the lefty throw, hit as he throws, a fallen body
   on its capsule, a dive, a step-over). The game's gif camera is far back; a close camera for review would help.
2. **Width (Rob's open question 2026-12-09):** linemen stand x1.1 by group; should each man stand a shape from his
   own body? Two options put to Rob, no answer yet: (a) the upright circle from his own shoulders (sent, or from his
   weight: 20 in at 220 lb, +1 in per 55 lb - unsent, a 320 lb tackle about 22 in, a 190 lb corner about 19.5 in, the
   same spread as x1.1 / x0.95); (b) a real shape, a short capsule across his shoulders that turns with him (truer,
   but changes the contact geometry blocking and gap fits are tuned to: its own measured step). Width measured alone
   at step 11 (40 games): 4.44 vs 4.29 yd a carry, 1.76 vs 1.59 sacks, 48.0% vs 47.5% complete.
3. **Calibrations the proposal names** (each a proposal to Rob first, per the tuning rule): the dive's aim error
   against today's hit rate on a straight runner; contested catches; the contact size 0.33 -> 0.35 for skill players
   as its own line in the report.
4. **Checks**: `--fastcheck` (physics changed: fast mode must still match full), the full card, season-sim speed.
5. **Commit** Part 6 when Rob says.

## Things the #184 session keeps (not yours)

- The renames (#184 items 7, 14, 38, 46, 63, 64, 71, 72, 129, 137, 141, 150) - in progress in this worktree:
  `data/players/ratings.json` is taken from main (management's new keys, staged), card.h to be regenerated
  (`tools/tune/gen_card.py`), management changes `sim_team.h`.
- The #184 slow-test triage and the tuning list (build log, "Final-tuning items noted while building").
- Uncommitted #184 sim changes in this worktree (to be committed with #184's next commit): the anchor back in the run
  engage (`kRunAnchor` 0.5, drill.cpp - a fix: item 24's rewrite dropped it), intentional grounding only with officials
  on (game.cpp), the catch's placement off the ball's flight and the edge of reach's predicted miss (passplay.cpp -
  fixes), catch shift / batted balls / pull read / deep placement back to their old values and on the tuning list,
  and the slow tests updated to the #184 rulings.

**Both sessions share this worktree until the uncommitted work is split.** Best: Rob commits (or says to commit) the
#184 sim changes and Part 6 separately, then the capsule session starts its own worktree from capsules/build's tip.

## How to run

```
cmake --build build/all --config Release --parallel --target footballsim_tests tune debugview
build/all/sim/Release/footballsim_tests.exe -tse=slow         # quick tier: 375 pass (marked may_fail ones listed in the log)
build/all/sim/Release/footballsim_tests.exe -ts=slow          # slow tier: 11 fail as of 2026-12-09 (all #184 rating effects, one pre-existing)
build/all/tools/tune/Release/tune.exe --game 40 [--no-width]
build/all/tools/debugview/Release/debugview.exe               # G: the contact ring
"D:\UE_5.8\Engine\Build\BatchFiles\Build.bat" FootballEditor Win64 Development -Project="D:\football\.claude\worktrees\capsules\unreal\Football\Football.uproject" -WaitMutex
"D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe" "D:\football\.claude\worktrees\capsules\unreal\Football\Football.uproject" -game -windowed -ResX=1280 -ResY=720 -FootballOffenseBot -FootballLefty -FootballGifDir=<dir> -FootballGifFrames=200 -UseFixedTimeStep -FPS=60
```
Every run under `timeout`. Snapshots: `D:\football\.claude\worktrees\capsules-snap`; shots: `capsules-shots`.
