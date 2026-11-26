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

## Step 3 fixes (2026-11-26)
- **The slide on camera:** after the whistle the game camera stays on the ball where the play ended (it used to swing
  back to the centre), so a QB's slide, and a man getting up, stay in the picture.
- **The ball in a hurdle:** the jump's clip swings his arms, so the ball now tucks at his chest (right side) through
  the jump and eases back to his hand as he lands.
- **The get-up pop:** the get-up now starts from the ragdoll's exact pose, bone by bone, and fades into the clip over
  0.35 s.

## Paired contact (2026-11-26, built, not committed)
**Rob's call** (relayed by the design session): pair the clips, a table of pairs Rob can grow, picked by the sim's
facts. No sim change.

**What it does:**
- **Matching halves:** when the sim brings the carrier down, he and his tackler play the two halves of one recorded
  pair (_V and _A of the same direction), started on the same frame, 0.3 s before the recording's hit, so the hit
  lands just after the sim brings him down. (The sim's moment of contact used is the moment he goes down: before that
  he's still fighting for yards in the sim, and a falling clip would fight it.) A man knocked
  over away from the ball and the man who shoved him do the same with a shove pair.
- **Who the tackler is:** the man the sim credits with the tackle, else the nearest man holding the carrier.
- **Which way he was hit:** the sim turns a man to face whoever grabs him, so by the time the carrier falls he faces
  his tackler whichever way the tackler came from. The direction is read from the way he faced as the grip formed,
  and his drawn body turns back to that facing for the hit.
- **Lining up:** the attacker's body slides (at most 110 cm) and turns (at most 75 degrees) over the 0.3 s before
  the hit, so the two stand as they did in the recording. It's only the drawn body: the sim's man stays where the sim
  put him. Further apart than that, the pair isn't used and step 3's unpaired clips play.
  - This is done in our own code, not Unreal's Motion Warping component: that component warps root motion in
    montages, and our bodies have no root motion (the sim moves them). The effect is the same.
- **After the hit:** the carrier goes on into the ragdoll from where the recording leaves him. A tackler the sim puts
  down goes down with him; one the sim keeps on his feet (often, in the drill) plays to 0.3 s past the hit, then eases
  back to running. A man shoving plays to just past the hit and blends back to
  running; if he's running, only his upper body plays it.
- **Picking** (`FFootballPairPicker`, plain C++ over the table; the Chooser plugin's API is awkward from code):
  - Rows that state a fact the sim contradicts are out. Each stated fact that agrees scores; the best score wins.
  - The facts: where the attacker came from (front, behind, left, right), the carrier's speed, how the tackle went
    (a wrap, only arm tackles, a big hit, two or more holding him, after he broke a grip), the carrier's move, and the
    attacker's weight against his.
  - **Not yet a fact:** the tackler's tackling rating. The sim keeps it private, so it would need a new read-only
    hook (like the juke kind). I haven't added one: your call.
  - Chance only breaks a tie between equally good rows, and it passes over the last three picks while another fits.
    It's seeded with the game's seed, so a replay picks the same pairs.

**The table:** `Content/Animation/Contact/DT_ContactPairs` (built by `Scripts/make_contact_pairs.py`), with the
sample's 8 pairs: tackles and shoves from the front, behind, left and right.

| Column | What it means |
|---|---|
| Attacker / Victim | the two clips (_A the tackler or shover, _V the man going down) |
| Kind | Tackle, Shove, WrapUp, ArmTackle, Block (Block: not used yet) |
| Direction | where the attacker comes from, seen by the victim (Front, Back, Left, Right, Any) |
| ContactTime | seconds into the clips where the hit lands |
| EndTime | seconds where the victim is past saving (the ragdoll takes over); 0 = ContactTime + 0.55 |
| bAttackerGoesDown | the attacker goes down with him (tackles) |
| MinSpeed / MaxSpeed | the victim's speed at the hit, m/s (0 = no limit) |
| Result, Move, Size | the facts above (Any = fits everything) |
| Offset / OffsetYaw | where the attacker stands from the victim at the hit; leave at 0 and it's read from the clips |

### Adding a pair (Rob's steps)
You need two FBX files recorded together: the attacker's half and the victim's half of the same moment, on the
same timeline.

1. **Name them** `<Kind>_<What>_<Direction>_<NN>_A` and `..._V`, e.g. `Tackle_WrapUp_Front_01_A` and
   `Tackle_WrapUp_Front_01_V`. The direction is where the attacker comes from, seen by the victim.
2. **Open the project** (`unreal/Football/Football.uproject`). In the **Content Browser**, go to
   **Content > Animation > Contact**.
3. **Import:** click **Import** (or drag both FBX files in). In the **FBX Import Options**:
   - **Skeleton:** `SK_Mannequin` (the UE5 mannequin, `/Game/Characters/Mannequins/Meshes/SK_Mannequin`).
   - **Import Mesh:** off. **Import Animations:** on.
   - Click **Import All**.
   - If the clips were made on another skeleton, import them onto that skeleton instead, then retarget: right-click
     both clips > **Retarget Animations...**, pick the IK Retargeter `RTG_UEFN_to_UE5_Mannequin` (or one for your
     skeleton), target mesh `SKM_Manny_Simple`, then **Export Animations** into **Content > Animation > Contact**.
4. **Find the contact frame:** double-click the `_V` clip. Drag the timeline scrubber to the frame where the victim
   is first knocked back. Read the time in seconds (the box under the viewport, or hover the scrubber). That's
   **ContactTime**. Scrub on to where he can't recover (falling, past saving): that's **EndTime** (or leave 0).
5. **Add the row:** double-click **DT_ContactPairs**. Click **+ Add** (top of the Data Table window). Name the row
   like the clips (e.g. `Tackle_WrapUp_Front_01`). In **Row Editor** below:
   - **Attacker:** the `_A` clip. **Victim:** the `_V` clip.
   - **Kind**, **Direction**, **ContactTime**, **EndTime**, **bAttackerGoesDown**.
   - Optional: **Result**, **Move**, **Size**, **MinSpeed / MaxSpeed**, to say when this pair fits best. Leave them
     at **Any** / 0 and it fits every tackle from that direction.
   - Leave **Offset** and **OffsetYaw** at 0: they're read from the clips.
6. **Save:** **File > Save All** (Ctrl+Shift+S).
7. **Check it:** run the tackling drill and watch the log for "Football pair:" lines naming your clips:
   `UnrealEditor.exe Football.uproject -game -windowed -FootballMode=tackle -FootballWatch -LogCmds="LogTemp Verbose"`
   (the log is `unreal/Football/Saved/Logs/Football.log`).

Don't re-run `make_contact_pairs.py --replace` after adding rows: it rebuilds the table with only the sample's 8.

**Counted** (logged "Football pair:" lines):
- Tackling drill, 11 tackles: 9 paired (front, left, right, behind), 2 too far out of line (unpaired).
- Full AI game (seed 7, a 60 s stretch): 11 knock-downs, 8 paired (6 tackles from the front, behind and left; 2
  shoves), 3 unpaired.

**Video:** `docs/media/animation/paired_contact.mp4` (13 s, the tackling drill, all AI, nothing scripted): a tackle
from his left, from his right, from behind, each at full speed and then at a third of the speed.

**Checks:** the sim's 336 tests pass (nothing in the sim changed); the game builds.

### Starting at the grip (2026-11-26, built, not committed)
**Rob's feedback on the video:** "The contact looks good, but it's late, the two players meet then they stop then
it's a tackle." **Why:** the sim takes 0.5 to 1 s from the grip to the fall: an arm tackle is decided 0.5 s after the
grip, a wrap 0.6 s after (then again every 0.4 s), and a man wrapped up and stopped is down for forward progress
after 0.75 s. The pair started at the fall, so the hit came after all of that.

**Now** (picture only; the sim is unchanged):
- While the carrier is held, the look-ahead copy of the play (the one step 2 runs for the running paths) runs on up
  to 1.5 s to see whether and when the sim puts him down, and how (the tackle's facts as he goes down).
- The pair is picked from those facts and started then, its pace set so the clip's fall (0.25 s past the recorded
  hit) lands on the tick the sim puts him down. Pace 0.7 to 1.4 times the recording; if the fall is further off than
  the slowest pace covers, the pair starts later. At most 0.3 s of clip before the hit.
- Every frame a fresh look re-paces it. If the look says he breaks free, or he's let go, both halves blend out in
  0.2 s. If the sim moves the two men out of line, the slide and turn stop at the caps; twice past the caps, it blends
  out.
- **The picture never shows a fall the sim didn't make:** if the clip reaches its fall and he's still up, it nearly
  holds; 0.1 s of clip past it, both halves blend out, and when the real fall comes it pairs the old way.
- When the sim puts him down, the rest plays at the usual pace, then the ragdoll.
- At the grip the two are often too far out of line for the pair (the tackler arrives at an angle). It tries again
  every frame as the sim squares them up, so some pairs start only a few frames before the fall.
- **Not in the tackling drill:** the drill has no copy to run ahead (its sim class has no clone; adding one is a sim
  change, your call). The drill plays as before; games and the pass mode get the new timing.

**Counted:**
- AI game, seed 7, the same 60 s as before: 7 tackles. 6 started at the grip, from 0.5 s before the fall down to a
  frame before it (waiting for the two to line up). 1 started at the grip and was dropped when they drifted 2.3 m
  apart; the old way then found them too far apart too. The look-ahead's fall tick was right every time (AI only;
  your stick can change it).
- Pass mode (11-on-11, AI): 3 tackles, all started at the grip, 0.27, 0.5 and 0.77 s before the fall.

**Video:** `docs/media/animation/paired_contact_grip.mp4` (pass mode, all AI): two tackles after the catch, each at
full speed, then at a third of the speed. The tackler engages, drives, and the two go down in one motion.

**Not right yet:**
- **Only the sample's eight pairs:** one tackle and one shove per direction, so every tackle from the front looks
  the same. The table, picking and tie-breaking are ready for more; the picking facts (result, move, size, speed)
  aren't used by any row yet.
- **The tackler's rating** isn't a picking fact (it needs a read-only hook: your call).
- **Turning the carrier back:** for a hit from behind or the side his drawn body turns back to the way he was
  running over 0.3 s; quick turns can look like a twist.
- **The get-up fix** was checked in the code and builds, but it's hard to see at the game camera's distance (the drill
  restarts before he gets up).
- **Your controller:** nothing has been played with a controller.

## After the whistle (2026-11-26, built, not committed)
**Rob:** "can we have players move for a second or two after the tackle? currently everyone stops at once and it is
jarring." **Why it stopped:** the sim stops stepping when the play is dead, so every man froze mid-stride.

**Now** (`FootballCoast.h`, picture only; the next snap still places everyone where the sim says):
- Every man still on his feet carries on the way he was going and pulls up: quickly at first, then jogging to a stop.
  The pull-up lasts his speed / 6 m/s² seconds (a sprinter at 9 m/s: 1.5 s, about 4.5 m), at most 1.8 s.
- As he slows he turns to face the ball.
- Men on the ground, in a pair's clip, or holding the carrier stay put; two men locked in a block drift together;
  men don't walk through each other (kept 65 cm apart).
- A carrier still on his feet (a touchdown, out of bounds) keeps the ball in his hand as he pulls up.
- The running animation gets the pull-up as its path, so it plays slowing strides and a stop.
- After kicks too. Full games only (the pass and tackling modes restart the rep).

**Counted** (AI game, seed 7): at the whistle 10 to 20 of the 22 men were still moving; the furthest pulled up
3 to 5 m.

**Video:** `docs/media/animation/after_whistle.mp4`: the end of a run and of a kickoff return, each before (everyone
frozen) and after (pulling up).
