# Active ragdoll: handoff (2026-12-11)

Pick up the physical-contact work from here. Rob's goal, in his words: "a football game that takes advantage of
physics, so if two players bump it is felt and their bodies react", instead of floppy ragdolls and canned clips that
lead into more ragdoll.

## Where it stands

- Branch `anim/dive-variants` (cut from main at dbb0c45). Not merged, not pushed. Rob: commit only on his word,
  never merge into main without it.
  - 983ddcb: the collision test (`-FootballMode=bump`).
  - The commit after it: the active ragdoll in the real game (`FootballActiveRagdoll`) and this handoff.
- The same branch also holds the dive-variant work (ten diving-tackle variants). It's still uncommitted and waiting on
  Rob's word. Keep it out of ragdoll commits: stage hunks by hand, as both commits did. `FootballPlayerVisual.cpp/.h`
  and `CLAUDE.md` carry both.
- The game now plays the active ragdoll by default. `-FootballLimpRagdoll` brings back the old setup (upper body on
  springs at blend 0.6, a faller goes limp) for comparison.
- Rob has seen GIFs of the test and one in-game recording. He has not played it yet.

## How it works

**`Source/Football/FootballActiveRagdoll.h/.cpp`** is a component on every `AFootballPlayerVisual`.
- **On his feet:** every body below the pelvis is simulated at blend weight 1 and pulled to the animated pose by local
  physical-animation muscles:

  | Body part | Strength | Damping |
  |---|---|---|
  | Legs | 40000 | 4000 |
  | Spine | 22000 | 2600 |
  | Arms | 12000 | 1500 |
  | Neck | 26000 | 3000 |

  - The pelvis is pinned: kinematic, it plays the clip exactly.
  - The legs ignore the turf (WorldStatic and WorldDynamic), so a dragged foot can't trip him.
  - Masses are scaled to the player's own weight (from `SetBodySize`).
  - Angular damping is 1.5 on every body.
  - Joint limits are 2x the physics asset's, recomputed from the asset each time so they never compound.
- **`Bump(Hard)`, a hit he stays up through:**
  - The pelvis is released, at the speed spine_01 has.
  - The muscles dip over 0.1 s, to 0.6 for a light hit down to 0.45 for a hard one, with the pelvis drive at 0.35.
  - They come back over 0.6 s.
  - The pelvis is pinned again once it's within 3 in and 10° of the clip's, after 0.7 s, or at 1.4 s regardless.
- **`Fall()`:**
  - The pelvis is released.
  - The pelvis drive and held gravity fade to 0 over 0.2 s.
  - The muscles fade to a 0.25 "brace floor" over 0.35 s. After 1 s on the ground they relax to 0.1 over 0.6 s.
  - The legs touch the turf again.
- **Pelvis drive while free (`DrivePelvis`):**
  - A spring-damper toward the clip's pelvis: position Kp 400·S, Kd 40·√S; turn 300·S and 35·√S.
  - The same acceleration goes to every body, and the turn is applied to the whole body about the pelvis.
  - Pushing only the pelvis shook the body apart; turning only the pelvis made it cartwheel.
- **The clip's pelvis** comes from the mesh's own bone-space pose (`GetBoneSpaceTransforms`), read on a tick that runs
  after the mesh's animation tick (a tick prerequisite). That's what the engine's physical animation does, and it
  needs no hidden copy.
  - Once the mesh is detached (a ragdoll), it's measured from where the mesh was when it detached.
  - Measured from the moving mesh, the target ran away and launched him at about 100 mph. That bug is fixed.
- **Logs:**
  - "FootballActiveRagdoll fling at <frame> ..." when any body passes 80 mph (after each player's first half second).
  - A pelvis-read check, which should be 0.0 in, 0°.
  - Bump, fall, pin and up-again events at Verbose.

**`FootballPlayerVisual.cpp`, hook points:**
- `EnableUpperBodyPhysics` calls `Enable` (this runs after every get-up too).
- `BeginFall` calls `Fall`. The fall clip is the muscles' target as they fade.
- `StartRagdoll` (active path):
  - Calls `Fall`, holds the last action clip's pose as the target (`LastActClip/T`), and adds the chest push.
  - Detaches the mesh and doesn't zero the muscles.
- A stay-up tackle pair calls `Bump(0.7)` at the clip's contact time.
- `Jolt` calls `Bump(|impulse| / 120)`.
- `EndRagdoll` clears the held pose.
- `SetBodySize` re-applies the weight.
- `SetActiveRagdoll(false)` turns it off; the collision test uses this.
- `ApplyPose` moves the player with `TeleportPhysics` when he's put somewhere new (over 150 cm in a frame). Without it,
  every simulated limb snapped after the pinned pelvis at thousands of mph between snaps. This also changes the limp
  mode slightly.

**`FootballBumpDirector` (the collision test)** sets up both lanes itself and keeps its own copy of the logic,
including a hidden copy of the mesh that plays the same clip to give the pelvis its target. It is the first try,
committed as it was.

## What was found (and why it's built this way)

Rob's first complaint was that "the running looks bad now, never mind the contact". The cause was found with
`-FootballBumpRun`, which runs the active ragdoll beside the plain clip with no contact and logs how far it is off.
- **The floating pelvis left the body tilted 26–31° on average** (up to 76°).
  - A stronger force spring blew up.
  - Setting the spin directly didn't hold: the hanging legs and torso swing it back within the frame.
  - Fix: pin the pelvis while upright. The tilt dropped to 0°.
- **The joint limits cut the stride short.** The physics asset's thigh swing is 55° and each spine joint only 10°.
  - With them, the feet were 10–13 in off the clip; at 2x, 3½–5 in.
  - 2x works as well as removing them, but removing them blew the body up.
- **Ruled out:** muscle strength (0.3x–3x made almost no difference once the pelvis was pinned), damping, legs off the
  turf, and a one-frame delay.
- **Not explained:** the hands stay 7–10 in off the clip, and at a sprint the arms sometimes fling forward. That's the
  open "arm problem".

Physics asset (PA_Mannequin, which the Meshy bodies use):
- 22 bodies, 23 joints, 81 kg (about 179 lb).
- Linear damping 0, angular damping 0.01.
- Two "UserConstraint" joints are loose: swing 90/90, twist free, stiffness 0.

## Results so far

| Check | Result |
|---|---|
| Plain run, no contact: pelvis tilt | 0° |
| Plain run: feet off the clip | 3½–5 in |
| Plain run: hands off the clip | 7–10 in |
| Plain run: head off the clip | 2½–5½ in |
| Collision, jog (8 mph) | Both stay up; chests give 6–7 in |
| Collision, run (13 mph) | Carrier knocked back about 4½ ft onto his back, braced; tackler stays up |
| Collision, sprint (20 mph) | Both go down; carrier driven back 2–5 ft (varies run to run) |
| In game (seed 1, 420 carry frames) | No errors; no bodies flung after the two fixes; the pelvis-read check 0.0 in, 0° |
| After the fling fixes (below): pass drill at 30 and 60 fps, seed-7 game to about 3 min | 0 flings (was 40+, the log's cap), no errors |

## Fling fixes (2026-12-11, after 0f528c4; uncommitted until Rob says)

The "3d build" session reported bodies flung at 100+ mph as falls began, drawn as long streaks (pass drill at 30 fps;
seed-7 game at 41 s and 45 s). Four causes, all fixed:

1. **A tackle pair going down together.** Every frame the player code zeroes the mesh's offset, then the pair re-applies
   its offset (up to 5½ ft). On the frame the pair clip ends and both go down, the offset wasn't re-applied: the mesh
   jumped back, the pinned (kinematic) pelvis went with it, and the rest of the body was left behind and yanked after it.
   Fix: `TickPair` once more before `StartRagdoll` there.
2. **A bump on his feet detached the mesh.** The pelvis is the mesh's root body, and by default the engine detaches a
   mesh whose root body starts simulating. The player then left his body behind; the pelvis drive chased a target
   that stopped moving. Fix: `SetInstanceSimulatePhysics(true, false, true)` (keep attachments). While the pelvis is
   free the mesh rides it, so the clip's target is the mesh on its parent as it sat when let go (`MeshRel`). The mesh
   is put back when the pelvis is pinned again, and the player doesn't move the mesh meanwhile (`IsPelvisFree`).
3. **The pelvis drive was unstable at 30 fps.** A bumped man's spin went past 10,000 deg/s in 0.7 s. Fix: the stable
   PD form (the push allows for the frame's length), damped against the whole body's mass-weighted motion (what it
   pushes) instead of the pelvis's own. Same gains (400/40 place, 300/35 turn).
4. **Players put a few feet away at a reset** (under the 150 cm teleport line) dragged the pinned pelvis kinematically.
   Fix: any move over 45 mph in a frame (`max(25 cm, 2000 cm/s x dt)`) teleports the bodies. Also: the snap reset's
   mesh and carry offsets teleport the bodies, and `EndRagdoll` teleports the kinematic bodies onto the mesh before
   the active ragdoll simulates them again.

Also kept as a guard: at a fall's start (and when the held pose takes over), the gap between the clip's pelvis and the
body's is measured and kept, so the drive never pulls across a pose jump (`FallGap`).

## Open items

1. **The arms.** The hands are 7–10 in off the clip, and the arms fling forward at a sprint. Not yet looked into.
   Suspects:
   - the clavicle/upper-arm joint limits, even at 2x;
   - the two loose UserConstraints;
   - error building up along the five-body spine chain, at 22000 per joint with 10° limits x2.

   Use `-FootballBumpRun` and the "by end" log line to measure.
2. **The spike when a pair goes down together** (two or three frames of limbs at about 100 mph) was very likely fling
   cause 1 above, not the bodies overlapping. The fling log is clean since that fix. Confirm it in a recording.
3. **Stay-up bumps: the logs are clean, but nobody has watched one yet.** The pass drill (`-FootballMode=pass
   -FootballEleven -FootballWatch`) has one at about 27 s, by FootballPlayerVisual_18. It's pinned again at 0.7–1.4 s
   with a 1–2 in jump, and the pelvis stays within 4 in of the clip. Record it and look.
4. **Not measured in game:** foot skate and IK feet locking with simulated legs, performance with 22 full ragdolls,
   blocking engagements (linemen are on muscles now), the QB's throw, and get-ups.
5. Rob hasn't played it. Feel is his call: show captures and ask.

## Commands

- **Collision test, all three speeds** (about 40 s):
  `UnrealEditor.exe <uproject> -game -FootballMode=bump -UseFixedTimeStep -FPS=60 -FootballGifDir=<dir>`
  - Options: `-FootballBumpSpeed=0|1|2`, `-FootballBumpRun`, `-FootballBumpFloat`, `-FootballBumpLimits=X`,
    `-FootballBumpPelvis=X`, `-FootballBumpMuscle=X`, `-FootballBumpDamp=X`, `-FootballBumpTurf`.
- **In-game recording** (about 60 s):
  `-game -FootballWatch -FootballSeed=1 -UseFixedTimeStep -FPS=60 -FootballGifCarries -FootballCloseCam
  -FootballGifFrames=420 -FootballGifDir=<dir>`
  - Add `-FootballLimpRagdoll` for the same plays the old way (the sim is deterministic, so the frames line up).
- **Turning frames into GIFs and contact sheets:** Blender headless scripts (numpy palette GIF writer; contact sheet
  with `dir@offset` rows). They were scratch tools, not in the repo. Rewrite them if needed, or use any frames-to-GIF
  tool.
- **Build:** close the editor first, then run `Build.bat` from PowerShell (CLAUDE.md has the command).

## Rules that apply

- Rob doesn't read C++. Show him captures (GIFs or contact sheets; he's often on Remote Control, so send them as
  files), and talk in feet, inches and mph.
- Commit only on his word, never push, never merge into main without his word. Keep the dive work out of ragdoll
  commits unless he says otherwise.
- This is animation and physics, not a player rating, so his tuning rule (propose first) doesn't apply. Still, report
  every number changed, as from -> to.
- Don't touch `sim/`. It's untouched by all of this.
