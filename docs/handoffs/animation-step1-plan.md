# Animation steps 1-3: the plan (sim session, 2026-11-25)

_From the design session's brief (Rob's go-ahead, 2026-11-25). The source is Epic's Game Animation Sample at
`E:\UnrealSamples\GameAnimationSample` (UE 5.8). It is read only: copy from it, never change it._

## Where it starts
`AFootballPlayerVisual` (unreal/Football/Source/Football) plays one of nine clips from the engine's mannequin pack:
idle, plus walk and jog in four directions. It sets the play rate from the sim's speed. Everything above `spine_01`
is physically simulated toward the clip. The neck and head ride the clip, and he ragdolls when the sim says he fell.
The director draws each sim body at the interpolated tick (one tick, 17 ms, behind the sim).

**Why it looks floaty:**
1. **The upper body is all physics** with medium springs (orientation 14000), so arms and spine lag and swing.
2. **The neck and head ride the clip** while the spine under them is simulated. The head sits where the clip puts
   it, not on top of the swaying chest, so it looks detached.
3. **Feet slide.** One clip of four directions at a scaled rate never matches the sim's real path (diagonals,
   turns, speed changes). Clip switches pop, with no blend.

## The rules (from the brief)
- The sim decides everything. Animation only shows what the sim decided: no root motion moves a player, and nothing
  goes back into the sim.
- Copy only what each step needs: no Paragon, Echo, MetaHuman demo, sound, levels, bench or climb and vault.
- Stay on the UE5 mannequin skeleton: retarget the clips onto it, so a later MetaHuman retarget works.
- `.uasset` files go through git LFS (`.gitattributes` already covers them).

## How the animation is driven: a C++ anim instance, no Animation Blueprint
An Animation Blueprint's graph can't be built or reviewed from code, and Rob doesn't edit graphs. So all three steps
use a native `UFootballAnimInstance` with its own proxy that builds the pose in C++:
- **Locomotion:** samples the clips.
- **Clip changes:** blends between clips.
- **Foot IK:** a two-bone solver from AnimationCore.
- **Motion matching:** step 2 calls Pose Search's `UPoseSearchLibrary::MotionMatch` directly, with a pose history
  kept in C++.
- **Contact:** step 3 plays its clips the same way.

The physical-animation component and the ragdoll keep working on top, as today.

## Step 1: the floatiness fix (no assets copied)
1. **Upper body: firmer and partly animated.**
   - **Spine:** orientation 14000 to about 22000, with more damping.
   - **Arms:** about 26000 down to the hands.
   - **Neck and head:** simulated with the strongest springs (about 30000), so they ride the chest instead of
     floating on the clip.
   - **Blend:** physics at about 0.6 weight, so 40% of the pose is the clip's straight off.
   - **Losing balance:** still softens it (today's stability multiplier, kept).
2. **Foot locking.** A foot whose clip says it's planted (low and barely moving, measured from the clip and the
   body's own speed) is pinned where it touched down. The leg is solved to it with two-bone IK. It releases when
   the clip lifts it, or when the body has moved about 20 cm from it, and blends over 0.1 s each way.
3. **Clip blends.** A 0.15 s crossfade between clips instead of a pop.
4. **Show it:** before and after screenshots from the game's screenshot check (`-FootballWatch -FootballShot`),
   linemen at the snap and a carrier in the open.

## Step 2: motion-matched running
**What to copy** (measured from the sample's database files):
- The sample's **sparse standing locomotion databases**: walk, run and sprint, each with loops, starts, stops and
  pivots (12 databases).
- **Their 153 clips** (about 200 MB), their schema and the chooser.
- **Retargeting:** `RTG_UEFN_to_UE5_Mannequin` duplicates the clips onto the UE5 mannequin skeleton (another about
  200 MB; the UEFN originals don't need to stay).
- **Plugins to enable:** PoseSearch, Chooser, AnimationWarping, MotionWarping, AnimationLocomotionLibrary.

**The trajectory**, the part that matters: motion matching picks the clip whose next half second looks most like
where the body is going. The brief's design is to run the sim 0.2-0.5 s ahead and show it that much behind, so the
animation knows each body's real path. **That delay also reaches the controls.**
- Rob's stick moves his QB or carrier in the sim at once, but he'd see it 0.3 s later. 0.3 s is 18 frames.
- Action games feel sluggish at about 0.1 s, so I expect it to be clearly noticeable.

**Options:**

| Option | How it works | Delay | What it needs |
|---|---|---|---|
| A. The brief's | Show everything 0.3 s behind the sim | 0.3 s on the controls | Nothing new |
| B. Look ahead without the delay | Each frame, copy the play and run the copy 0.3 s ahead with the current stick held, to get every body's coming path. The real sim stays in charge and is shown at once. A wrong guess (a new stick input, a juke) is fixed on the next frame, because motion matching searches again every frame. | None | A deep copy of `PassPlay` and `KickPlay` (today they hold `unique_ptr`s and can't be copied). That's a sim change, so it needs Rob's OK. |
| C. Estimate the path | Build the path from each body's velocity and the sim's current intent (its target point), and from the stick for Rob's man | None | Nothing new, but it's less exact |

**My recommendation is B.** The cost looks small: a copy plus 18 ticks a frame, while the tuner runs thousands of
ticks a second. A or C can stand in if Rob says no. **Rob's call. Step 2 stops here until he answers.**

**What it delays:** with B, nothing; with A, 0.3 s. Either way it's reported against the controls.

## Step 3: contact
**What to copy** (about 210 MB before retargeting, roughly the same after):
- **Tackles and takedowns:** `Interactions/Tackle` (15 MB) and `Takedowns` (34 MB).
- **Shoves:** `Shoves` (9 MB).
- **Get-ups and ground poses:** `Ragdoll` (44 MB).
- **The hurdle:** `Traversal/Hurdle` (27 MB).
- **The slide:** `Slide` (79 MB).

**What drives each clip:**

| Clip | Sim event | Exists? |
|---|---|---|
| Tackle and takedown | The carrier's posture goes to fallen. Direction and speed come from the tackler's position and the carrier's velocity at that tick (read from the world). | Yes |
| Shove | A block (the world's links, already drawn with `ReachFor`) or a stiff-arm (`CarrierMove` 3). | Yes |
| Get-up | His posture goes back from fallen. | Yes |
| Hurdle | The sim's hurdle is a rating it rolls inside a tackle attempt (`juke_rating`); no move or event says "he hurdled". | **No** |
| QB slide | The sim knows a scramble ended in a slide (the report's count), but there is no live event at the moment he goes down. | **No** |

**Hooks to ask for** (small and read only, nothing changes in the sim's results):
1. `ContactSystem`: the last attempt's juke type (hurdle, spin, stop-and-go...) and the tick it happened.
2. `PassPlay`: a "slid" flag on the carrier when the slide starts.
3. A tackle event (tackler, carrier, tick, contact direction and speed). The direction can be worked out from
   positions in Unreal, so this one's optional.

Hooks 1 and 2 need Rob's OK. **Until then, step 3 builds the tackle, shove and get-up parts only.**

## Risks
- **Size:** about 400-450 MB into git LFS over steps 2-3.
- **Retargeting headless:** the retargeting runs in the editor (`UnrealEditor-Cmd -run=pythonscript`), and the
  Football project mustn't be open while it runs. If the batch retarget or the database remap fails headless, Rob
  would need to click through it; exact steps would follow.
- **The databases' schema is on the UEFN skeleton.** It has to be re-pointed to the UE5 mannequin, and the database
  index rebuilt (the editor does that when it loads).
- **The Pose Search API is experimental in 5.8.** The C++ `MotionMatch` calls may change in a later engine version.
- **Physics and IK fight:** foot locking runs before the physics, and the legs aren't simulated, so they shouldn't
  fight. To be checked in the screenshots.
