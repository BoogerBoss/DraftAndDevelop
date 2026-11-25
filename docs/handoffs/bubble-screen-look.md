# The bubble screen: why its blocks barely matter (sim session, 2026-11-25)

_Overnight queue item 4. Report only: nothing in the sim or the tuning targets changed. Found in #89 steps 26-27:
the bubble gains 1.3 yards an attempt in the play test, and the stalkers' blocking in space (30 against 95) moves
it 0.01._

## What happens on the field
Traced: `tune --trace 10 2 SEED ai eleven` (the Bubble concept against Cover 3, 11-on-11, the AI QB), seeds 1-8.
- **The throw is on time:** at 0.65 s to the slot, every seed. He catches it about 1.5 yd behind the line,
  0.85-0.9 s after the snap.
- **Then he stands still.** From the catch to about 1.5 s he moves less than a yard (seed 2: (-1.5, -13.1) at
  0.9 s, (-1.4, -15.2) at 1.5 s). A bubble should be going downhill at the catch.
- **Interior linemen make the tackle.** The first tackler was a defensive lineman on 5 of the 8 seeds (DL1, DL2,
  DL3), chasing him 13-15 yd across the field from the pocket. Yards: -1.0, -1.6, incomplete, -1.0, +9.5, +5.2,
  +2.2, +0.1.
- **The stalk block arrives after the ball.** The screen-side #1 starts 9 yd outside the slot and goes for the
  defender nearest the catcher (the flat defender over the slot, about 10 m away). He's still 2-4 m from him at the
  catch, so the flat defender is free, and the stalker passes him at about 1.5 s.
- **The backside #1 and the back cross the field.** They also pick "the defender nearest the screen's receiver",
  so they leave their own men and run 15-25 yd across, arriving after the play is over.

## Why the blocks don't matter
1. **The carrier's steering after the catch (`open_field_run`, tackledrill.cpp)** is a pure push-away field: every
   defender within 7 m in front pushes him away. A blocked man pushes as hard as a free one, and forward is only
   held to 0.3. With the flat defender 4-5 m in front, the push cancels his forward run and he drifts sideways.
   Better blocks don't change what he does, which is why blocking in space moves nothing.
2. **The stalker's target and timing (`receiver_ai`, stalk).** The 2026-11-19 fix (take the man nearest the
   catcher, not the man over you: "57% of bubbles lost yards") sends the #1 after a man he can't reach before the
   catch.
3. **The catch kills his speed.** The catch's slow-down plus the ball-securing half drive (contact.cpp
   `secure_ticks_`) leave him nearly stopped, 1.5 yd deep, with the line's pursuit coming.

## What a fix would be (not built)
1. **A screen carrier runs off his blocks.** In `open_field_run`, a defender held by a block (the walls' hands,
   `ContactSystem` blocked) pushes much less, about x0.2. Behind the line on a screen, forward is held to about 0.7
   until he's past it ("get north"). This alone should let a good stalk turn into yards, so blocking in space
   starts to matter.
2. **The #1 blocks the man over him (the corner), and the QB reads the flat defender.** That's the real bubble
   rule: throw it when the flat defender is inside or deep (the numbers favour the bubble), else hand off or
   throw the backside. Today it's thrown blind at 0.65 s. The read exists for the RPO bubble (`rpo_rcv_`); the
   called Bubble concept could use it.
3. **The backside receivers and the back block their own men** (only the screen side's stalkers look for the
   catcher's defender).
4. **The catch on the move:** catch the bubble at full stride (the route's 3rd waypoint, already heading
   upfield), with the ball-securing slow-down halved for a screen.

## Expected effect, and what to check
- **NFL reference:** the repo's research has no yards figure for bubble or receiver screens (only their timing:
  receiver screens thrown at 1.6 s, reports/NFL pass play timing.md). A target needs a research pass first. The
  4.5-6 below is a placeholder, not a sourced number. The sim's 1.3 in the play test looks well under any
  plausible figure. At game level the bubble is rare (an RPO choice and one called concept), so
  league totals would barely move.
- **To check after building:** the play test's yards an attempt on the bubble (target 4.5-6), the first tackler
  (a lineman under 20%), and blocking in space 30 against 95 (it should now move it by a yard or more).
- **Re-run afterwards:** the rating-effect row "blocking in space", and `--game 200` to confirm the league's
  yards an attempt and screen share don't jump.
