# Animation steps: review notes (sim session)

Plan: `docs/handoffs/animation-step1-plan.md`. Each step is one commit on Rob's word. Nothing is committed yet.

## Step 1: the floatiness fix (2026-11-25, built, not committed)
**What changed** (presentation only; no sim change, no assets copied):
- **New `UFootballAnimInstance`** (Source/Football/FootballAnimInstance.h/.cpp): a C++ anim instance, no Animation
  Blueprint. It plays the clip the visual picks, the same nine clips as before.
  - **Clip blends:** a 0.15 s crossfade instead of a pop, keeping the stride's phase across the change.
  - **Foot locking:** a foot the clip plants (foot bone under 14 cm and moving under 70 cm/s in the world) is pinned
    where it touched down, with two-bone IK on the leg. It lets go when the clip lifts it over 19 cm, or once the
    body is 22 cm away from it, and blends over 0.1 s each way. It's off while he's ragdolled or doing a move cue
    (juke, spin...), and it resets after a ragdoll.
- **`AFootballPlayerVisual`:** firmer springs and part animation.

  | Part | Before (springs / damping) | After (springs / damping) |
  |---|---|---|
  | Spine | 14000 / 1400 | 22000 / 2600 |
  | Arms (from the clavicle down) | 14000 / 1400 | 26000 / 3000 |
  | Neck and head | rode the clip | simulated, 30000 / 3400 |

  - **Neck and head:** now simulated, so they ride the chest instead of floating on the clip.
  - **Physics blend:** 60% of the upper-body pose; the other 40% is the clip straight off.
  - **Losing balance** still softens the springs, as before.
- **`-FootballOldAnim`** (command line) brings back the old look, for comparing in the game.
- **Football.Build.cs:** adds the AnimationCore module (the IK solver).

**Before and after:**
- `docs/media/animation/step1_before_after.mp4`: the same 11-on-11 pass play (`-FootballMode=pass -FootballEleven
  -FootballWatch -FootballPlay=0`, fixed 30 fps), cropped to the line. Before on the left (`-FootballOldAnim`),
  after on the right.
- `step1_before_after.png`: three moments from it.
- **Visible in the stills:**
  - Before, linemen and receivers swing their arms wide and the QB folds over the ball.
  - After, arms stay near the body, the upper bodies are steadier and the QB holds the ball up.

**Not checked yet:**
- **Foot sliding:** judged by eye only (the video), not measured.
- **Rob's controller:** nothing has been played with one.
- **Diagonal runs:** the clips are still the four-direction jog and walk, so on a diagonal the feet still don't match
  the path. The lock pins each plant, but the stride between plants is the clip's. That's what step 2 is for.

**Size added:** 0 (code only).

## Step 2: motion-matched running (2026-11-25, built, not committed)
**Rob's call:** option B, looking ahead without any delay.

**The sim change:** a play can now be copied (`PassPlay::clone`, `KickPlay::clone`). It's read only, and nothing
played changes:
- The play's `unique_ptr`s are `Owned<T>` (sim/include/footballsim/owned.h), which copy what they hold.
- `RushPair` and `ContactSystem` hold a pointer to the world (it was a reference), so a copy is pointed at its own world.
- A copy carries the same state and the same random stream, so given the same inputs it plays on exactly.
- **Tests** (sim/tests/test_clone.cpp):
  - 464 copies taken during 60 snaps (179 while a ball carrier was in contact) each finish exactly like the
    original.
  - Running a copy leaves the original untouched.
  - The same holds for kicks.

**The look-ahead** (Source/Football/FootballLookAhead.h/.cpp):
- Every frame, a copy of the live play runs 0.6 s ahead, with your stick held as it is now, and is thrown away.
- Each body's path runs from 1 s back (what the sim did) to 1 s ahead (the copy; past 0.6 s, its last velocity).
- What you see stays live: your player moves on your stick at once, exactly as before. A wrong guess (you change
  the stick) is fixed on the next frame.
- **Cost:** 0.13-0.31 ms a frame (measured over 25 s of 11-on-11 plays).

**Motion matching** (FootballAnimInstance):
- **The search:** Pose Search over the sample's sparse standing databases, picked by the path's speed: walk under
  2.5 m/s, run under 5.2 m/s, else sprint. Each gait has loops, starts, stops and pivots: 12 databases, 143 clips.
- **Standing:** under 0.35 m/s now and over the next second, he stands (idle clip).
- **Clip changes:** a new clip blends in over 0.2 s and stays at least 0.2 s.
- **Root:** held in place, because the sim moves the body.
- **Stride:** the play rate follows the body's speed (0.75-1.6x of the clip's own).
- **Feet:** step 1's foot locking still runs on top.
- **Measured** (25 s of 11-on-11 plays): about 100-190 clip switches per 300 frames across all 22 players. Most
  frames continue the current clip, so it isn't flickering. Walk, run, sprint and standing all get used.
- **Off switches:** `-FootballNoMatching` turns it off (step 1's clips); `-FootballOldAnim` brings back the old look.

**Assets** (copied from the sample, which itself wasn't changed):
- **What:** the 12 databases, their 2 schemas and normalization set, the UEFN mannequin's skeleton, mesh and rigs,
  and the retargeter.
- **Retargeting:** the 143 clips were retargeted onto Football's UE5 mannequin (`SKM_Manny_Simple`) into
  `/Game/Animation/Locomotion`.
  - Every reference was moved to the new clips and the UEFN originals removed.
  - The schemas were pointed at the UE5 mannequin skeleton.
  - All of it by `unreal/Football/Scripts/retarget_locomotion.py` (headless, no clicking).
- **Size added:** about 161 MB (147 MB of clips, 14 MB of mesh, rigs and data). It goes through git LFS.
- **Plugins enabled** in Football.uproject: PoseSearch, Chooser, AnimationWarping, MotionWarping,
  AnimationLocomotionLibrary.
- **Missing clips:** 10 "Reface Start 180" clips the databases name aren't in the sample; those entries are empty
  (logged as warnings).

**Before and after:**
- `docs/media/animation/step2_before_after.mp4`: step 1 on the left, step 2 on the right, the same play.
- `step2_before_after.png`: three moments from it.

**Not checked:**
- **Your controller:** I only ran the AI watch mode, so the held-stick look-ahead hasn't been played by a human.
- **Measured foot match:** no numbers yet, only the video.
- **Linemen in blocks and tackles:** they still use the locomotion clips. That's step 3.
- **Orientation warping:** not built (the sample's AnimationWarping nodes need an Animation Blueprint). The stride
  is the play rate only.

## Step 3: contact (2026-11-25, built, not committed)
**Rob's call:** add the two read-only hooks if the clips make sense. Told first, then "Yes".

**The sim change** (read only; nothing played changes):
- **Which juke:** `ContactSystem::juke_kind()` says which juke is under way: dead leg, jump cut, hurdle, or stop and
  go. It's the same choice the sim already made to pick the juke's rating, kept so the game can show a hurdle.
  - Test: sim/tests/test_contact.cpp, "the juke under way reports its kind".
  - Rulebook 18 notes it.
- **The slide:** nothing new. `PassReport::slid` already said a scrambling QB gave himself up.
- **Tests:** 336 sim tests pass.

**The clips:** 24 from the Game Animation Sample, retargeted onto the UE5 mannequin into `/Game/Animation/Contact`
by `Scripts/retarget_contact.py`. The sample wasn't changed. About 23 MB (git LFS).
- **Knock-downs:**
  - Tackled (the carrier) and shoved over (anyone else), each in four versions: the man in front, behind, on his left,
    on his right.
- **The tackler's dive.**
- **The two-hand shove.**
- **Get-ups:** face down and face up.
- **The hurdle:** off either foot.
- **The feet-first slide.**

**Where each one fits** (the windows inside each clip were measured: where the hit lands, the take-off, the drop):
- **Going down:**
  - When the sim says a man falls, he plays the last half-second of the hit's clip first (the stagger, the knees
    going), then the ragdoll takes him the rest of the way.
  - The clip used depends on who he is. The carrier plays the tackled clip, picked by where the nearest defender is.
  - A tackler holding the carrier (or within 1.5 m of him) plays the dive.
  - Anyone else plays shoved over, and the nearest opponent on his feet within 1.8 m plays the two-hand shove from
    the waist up (his legs keep running).
- **Get-ups:**
  - Face down or face up is read from where his chest points on the ground, and the clip is laid where his ragdoll
    lies, head the same way.
  - It's timed to finish just as the sim stands him up (the sim's 1.5 s on the ground).
  - He eases back under his body as he rises.
- **The hurdle:**
  - A juke over a tackler going low plays the jump, timed on the move: in, take-off, over, down, running on.
  - 80% of the clip's height is kept (about 80 cm at the top).
- **The slide:**
  - A QB who gives himself up drops into the feet-first slide where the play ended, and stays in it until the next
    snap.
- **Off switches:** `-FootballOldAnim` turns all of it off.

**New viewer options:**
- **Tackling drill (`-FootballMode=tackle`):**
  - `-FootballTacklersLow`: every tackler goes low, so the jukes are hurdles.
  - `-FootballElusive`: the carrier avoids contact.
- **Full game:** `-FootballGifDir`, `-FootballGifFrames` and `-FootballGifStart` record frames, as the pass viewer does.

**Counted** (4 minutes of an AI game, seed 7): 28 falls, 8 get-ups, 6 shoves, 1 slide. Hurdles are rare in games
(a tackler has to go low and the carrier juke); the drill with `-FootballTacklersLow` shows them.

**Video:** `docs/media/animation/step3_contact.mp4` (10 s, all AI, nothing scripted):
- 0-4 s: a tackle in the tackling drill, then again at a third of the speed.
- 4-7.5 s: a hurdle over a tackler going low (`-FootballTacklersLow`), then slowed.
- 7.5-10 s: a kickoff in a full game: two men knocked down, one gets up.
- **Not filmed:** the slide. It plays in the game (the log shows it), but the game camera pans to the next snap as
  the play ends, so the QB slides off the edge of the screen.
- **Log:** each action is logged with `-LogCmds="LogTemp Verbose"` ("Football action: ...").

**Not right yet:**
- **The ball in a hurdle:** it stays at the sim's hand height, so it hangs a little below him at the top of the jump.
- **The get-up's first frame:** it starts from the clip's lying pose, not the ragdoll's exact pose, so there's a small
  pop as it begins.
- **The clips aren't football moves:** they're a general action game's. The tackle is a hit and a stagger more than
  a wrap-up, and the shove is a push in the chest, not a block finishing.
- **Your controller:** I only watched the AI. Nothing has been played with a controller.
- **Distance:** in the game's camera most of this is small on screen.
