# The #34 fix pass: choices made without asking

_Sim session, 2026-11-20. The brief (docs/handoffs/sim-34-fix-pass.md) said to work through the fix pass without
stopping: each row is a question that came up, the choice made and why. Rob can overrule any of them; the review is
docs/handoffs/sim-34-review.md. Rulebook section 31 lists every rule the pass changed._

## Tools

| # | Question | Choice | Why |
|---|---|---|---|
| T1 | How to iterate without a 40-minute grid each try | `tune --impact N --engine full --probe IDS --levels L` plays the named slots (plus single-rating probes QBacc, QBdec, QBarm, QBpkt) at the given levels and prints the margin with the test team's stats; `--diag` adds per-play numbers (sack rate, completion, interceptions, separation at the throw, contested, broken up, the QB's blind throws). Writes nothing. | A probe of 4 slots x 2 levels at 2,000 games is ~5 minutes; the grid after each step stays the measure that counts. |

## Step 1: the quarterback

| # | Question | Choice | Why |
|---|---|---|---|
| Q1 | What the brief's "pocket ratings" are in the sim | A new sim rating, `QbRatings::pocket` (pocket presence), split out of decisions; management's `pocket_presence` feeds it (integration notes section 2 already mapped it into decisions). Default 80 like the other QB ratings; tires and lapses with decisions. | The pocket code (sacks, stepping up) used decisions as a stand-in "until the QB's split ratings exist"; the brief asks pocket ratings to move sacks. |
| Q2 | Why decisions moved nothing | Measured: receivers are ~6 yards from the nearest defender when the ball goes and 0.3% of throws go into a window under a yard, so choosing windows better barely changes the result; and decisions didn't touch interceptions at all (2.2% at 30, 75 and 99). | `--diag`. Separation itself is step 2. |
| Q3 | How decisions should cost a poor QB | **Not seeing the help:** a step is blind with chance 2 x (1 - decisions)^2 (12.5% at 75, 32% at 60, none at 99); he misses the defender nearest each throwing lane (not the receiver's own man) and judges windows without him. Thrown into him, that man was reading his eyes: if he can reach the lane before the ball passes, a quarter of those are picked and a quarter knocked down. | Real interceptions mostly come from a robber, hook dropper or safety the QB didn't see; real interception rates are mostly the QB's (about 1.5% for the best to 3.5-4% for the worst). Two earlier tries (the second-nearest man to the first read's catch spot; an x4 pick chance only when he happened to get there) landed 7 m from the throw and changed nothing. |
| Q4 | The league's interception rate after Q3 | The other three interception chances (defender at the ball first, the swipe at the catch, the tipped ball) x0.75. | Keeps the league at ~2.4% of attempts (NFL ~2.3); the spread now comes from the QB: 3.9% at decisions 60, 2.4% at 75, 1.8% at 99. |
| Q5 | Judging error | Spread 0.7 + 1.6 x (0.75 - decisions), at least 0.25 (unchanged at 75; 0.32 at 99, 0.94 at 60). | Same average QB; a wider gap between good and poor reads. |
| Q6 | Accuracy | (a) Its placement-error share is 0.37 x e^(-4.5 x (accuracy - 0.75)): unchanged at 75, 0.12 at 99 (was 0.13), 0.73 at 60 (was 0.52). (b) Ball placement: he leads it to the receiver's far side from the nearest defender at the catch, up to 0.3 m at 75 and 0.6 m at 99. | (a) makes a poor passer clearly poor; (b) is what "accuracy" means beyond hitting the target - it gives the top of the scale something (the old curve was nearly flat above 90). |
| Q7 | Pocket presence | Slips a sack 0.15 + 0.6 x (pocket - 0.75) (0.29 at 99, 0.06 at 60); the "man in his face" accuracy penalty x(1.6 - 1.2 x (pocket - 0.75)); gets rid of it sooner under pressure (throwaway distance 1.6 + 1.2 x (pocket - 0.75) m); steps up sooner. Sacks: 7.6% of dropbacks at 60, 7.0% at 75, 6.0% at 99. | Real sack rates are largely the QB's. A first version that also made him feel the rush earlier made him throw earlier into worse options (yards per attempt fell); dropped. |
| Q8 | Arm | Unchanged (a 99 arm +0.3 points, a 60 arm -1.4). | Arm already sets ball speed; real arm strength is worth less than accuracy and decisions. |
| Q9 | Tests that broke | Three seed-sensitive tests (one play's line dice at 0.6 s; a scramble count of 9 vs 9; deep catches over 142 throws) now check across more seeds or plays; no threshold was lowered. The blind roll is skipped at decisions 100 so perfect-reader tests keep their random stream. | The new roll shifts the play's random stream; those tests were checking one draw. |
