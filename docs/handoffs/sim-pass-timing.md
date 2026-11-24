# Pass timing rework: findings so far (2026-11-23)

Research: `reports/NFL pass play timing.md`. Tuner: `tune --qbstats N` prints a `timing:` block
with each measure beside its NFL target.

## Done (committed)

1. **The tuner's timing block** (ebcb563, extended since):
   - release-time buckets, 4 s+ dropbacks, sack and pressure timing;
   - who got the pressure and whether he was still engaged;
   - read shares;
   - separation at the throw and at the catch point, by target, route and coverage.
2. **The Cover 3 / fire zone corner** (27ce8bf):
   - keeps a cushion over #1 instead of bailing straight to 12 yd;
   - drives on #1's short break (rulebook section 6).

   Results:
   - Separation at the catch point is now close to Next Gen Stats: outside WR 3.75 yd, slot 3.15,
     tight end 2.88 (NFL about 3).
   - The out route fell from 8.5 to 4.7 yd, and Outs from 8.65 to 6.38 yards a dropback.
   - League points fell from 22.1 to 20.4.

3. **Pass-block anchoring** (this step; rulebook 16, 10 and 14):
   - The cause, found with the new `tune --pocketlab N` (a guard head up on a 2i tackle): the blocker
     steered to 0.95 m in front of his man, but the hands held him 0.9 m away, and a spin put the bodies
     0.8 m apart. So he kept backing off on purpose, and equal pushes then kept the pair sliding: 1.9
     yd/s at even ratings, 4.4 yd by 2.5 s.
   - An interior blocker now steers no further from his man than he already is.
   - Driven back toward the QB, his legs hold up to x1.5 what they push (the anchor). That applies
     only straight back, not on the edge, and not on runs.
   - Lab, guard depth at 2.5 s: 2.2 yd at 75 vs 75, 3.1 for a 60 guard against a 90 tackle, 1.6 for
     90 against 60.
   - Pressure no longer counts once the QB has taken off to scramble. A third of the old count was
     him running past tackles, so the old 34% was inflated.
   - Step-up needs 3 yd of room, not 2. Pocket floors: 5 yd for the slide and step-up, 6 for the
     hitch.
   - Scramble chance 0.6 -> 0.2. The held line opened the lane ahead (9.9% scrambles at 0.6).
   - Tests: the anchor physics; the interior block's depth by ratings. The E-T crash threshold eased
     (the anchored guard meets the crasher); the stunt still adds pressure, 19.7 -> 22.1%.

   Results, 200 games:

   | Measure | Before | After |
   |---|---|---|
   | Interior rushers' depth at 2.5 s | 3.46 yd | 2.33 yd |
   | Tackles' share of pressure | 68% | 51% |
   | Ends' share of pressure | 16% | 26% |
   | Pressure (honest count) | about 30% | 22.3% |
   | Sacks | 7.4% | 6.4% |
   | Scrambles | 5.0% | 4.5% |
   | Throwaways | 5.5% | 5.3% |
   | Sacks + scrambles + throwaways | 17.9% | 16.2% (NFL ~16) |
   | League points | 20.4 | 20.3 |

   Fast mode: `engage_arm` 0.055 -> 0.065.
   - At 20 reps a call, game pressure and overall rep pressure match on seed sets 0, 5000000 and
     9000000. Two cells fail there, both known: Palms yards (seed set 0, already borderline at 0.055)
     and the Cover 3 Match run cell (9000000), as before.
   - At 60 reps the last commit already failed 4 checks on seed set 0 (play-action boot pressure +4.5,
     the run stuff rate, Palms, Cover 2).
   - This step adds fast-mode pressure on a few protections at 60 reps (seven, max, half slide, Cover
     0; about +3 points). That's a follow-up for fast mode's hand fight with the anchor.

   Time to throw is unchanged (2.23 s): the QB still throws on his old clock. That's the next step,
   now that holding the ball no longer just gets him sacked.

4. **Anchor rating** (4ce41fe): the anchor's strength follows the lineman's anchor rating (rulebook 16).

5. **The read clock, first part** (this step; rulebook 12 and 13):
   - Drop sets from the stash: gun 0.8 / 1.2 / 1.6 s, under centre 1.0 / 1.5 / 1.95 (were 0.65 / 0.95 /
     1.35 and 0.85 / 1.30 / 1.70).
   - The hitch: on rhythm and deep drops the first read starts 0.25 s after the set.
   - The hot (a free blitzer within 5 yd): candidates add the count's hot receiver, and 2 yd past the
     line will do (was 3). The new `sacks by` line in `--qbstats` showed blitzers making a third of all
     sacks at 1.9 s; the QB had known his hot on 65% of them. Against Cover 0 a blitzer's sack ended
     19.7% of dropbacks; now 10.4% (test_pressure).
   - Tried: deep sets 1.9 / 2.25 s. Deep drops released at 2.62 s (coaching 2.6-3.0), but the average
     throw went 9.6 yd past the line (NFL 7.5-8) and the under-centre sack test failed. Reverted.

   Results, 200 games:

   | Measure | Before | After | NFL |
   |---|---|---|---|
   | Time to throw | 2.23 s | 2.32 s | ~2.8 |
   | Out by 2.5 s / 3.0 s | 59% / 84% | 58% / 82% | ~52% / ~70% |
   | Dropbacks of 4 s+ | 3.2% | 3.4% | ~13% |
   | Rhythm / deep drop release | 2.33 / 2.46 s | 2.43 / 2.51 s | 1.8-2.5 / 2.6-3.0 |
   | Sacks / scrambles / throwaways | 6.4 / 4.7 / 5.1% | 6.1 / 3.9 / 5.1% | ~16% together |
   | Sacks by blitzers | 40% at 1.95 s | 26% at 1.86 s | - |
   | Pressure | 22.7% | 25.1% | 31-34% |
   | First read / later / back | 60 / 18 / 22% | 61 / 22 / 17% | 76 / 11 / 13 |
   | Average depth of target | 7.3 yd | 8.5 yd | 7.5-8 |
   | League points | 20.5 | 22.1 | 21-24 |

   **Why the clock stops at 2.3 s:** the nearest defender is still 5.5 yd from the target at the throw
   (NFL ~3.4). With receivers that open, the first read is there early (thrown at 1.96 s on average), so
   the QB has no reason to hold it, and a later drop only makes the same throw deeper. The research's
   root cause stands: coverage too loose when the first read is due. The NFL's long tail (13% of
   dropbacks at 4 s+) also needs early sacks to fall: half our sacks still come inside 2.5 s (NFL ~5%).

   Fast mode (`--fastcheck 400 --reps 20`): seed set 0 matches (Palms now passes). 5000000: fast mode's
   completion runs a point low (65.5% against 66.5%, -2.3 SE) and yards an attempt 0.2 low; pressure and
   sacks match. 9000000: the known play-action boot pressure and Cover 3 Match run cells. Follow-up with
   the protection cells from step 3.

   Next: tighten coverage at the first read's moment (zone drops and man trail at the break), then
   re-check the clock, the read shares and the sack timing.

6. **Coverage tightening tried with #89 step A (2026-11-23): not the root cause.**
   - Every coverage, man included, is 5-6 yd from the target at the throw (the plain distance) and
     2.3-4.2 at the catch point. The catch point (the firm target, Next Gen Stats ~3) is only 0.8 yd
     loose overall: outside WRs 3.6, Cover 3 4.0, the fire zone 5.3.
   - Two tightenings, 200 games each:
     - underneath zone players sitting 40% closer over their routes;
     - every defender perceiving 1.5 ticks sooner (5.5 -> 4).
     Neither moved the distance at the throw, time to throw (2.32 s) or the read shares. The QB throws
     when his read's timing comes up, and at a break the defender is always a step behind, so the
     distance at the throw is set by route timing, not by how tight coverage plays. Both reverted.
   - The lever that did move the passing game: underneath zone players' depth. Holding them near the
     line (a late or short drop) cut yards an attempt from 8.4 to 6.9 against zone calls. The QB doesn't
     punish the space behind them. Worth a look: the underneath drops' depth and the QB's throws over them.
   - So the 2.3 s clock is mostly the QB's own process (his read timing and how readily he throws the
     first open man). That lines up with #89 step B: release speed, progressions as "working the reads",
     and coverage recognition as the QB's post-snap read.

## Where the sim stood before step 3 (200 games)

| Measure | Sim | NFL |
|---|---|---|
| Time to throw | 2.21 s | ~2.8 |
| Out by 2.5 s / 3.0 s | 61% / 85% | ~52% / ~70% |
| Dropbacks of 4 s+ | 3% | ~13% |
| Pressure | 34% of dropbacks, at 2.41 s | 31-34%, at ~2.9 |
| Sacks inside 2.5 s | 52% of sacks | ~5% (PFF 2013) |
| Pressure by the interior tackles | 67% | mostly edges in the NFL; no firm public split |
| Pressures while the rusher is still engaged | 69% | - |
| Time from pressure to sack | 0.33 s | - |

Separation at the throw (5.5 yd) is wider than at the catch point (3.8 yd). The QB throws to the
open man, and defenders close while the ball is in the air. Separation at the catch point is now
about right; separation at the throw has no firm NFL target.

## The finding: the line walks back

In a traced 11-on-11 rep, by 2.4 s the whole line had retreated 4.5-5 yd, about 2 yd in front of
a QB at 7 yd. The AI pass blocker steers to a spot 0.95 m in front of where the rusher was a
moment ago, on the line to the QB (`RushPair::blocker_input`). His hands already hold the rusher
about that far away, so the blocker never drives back. The rusher walks him toward the QB at about
1.5 yd/s, and the interior tackles produce most of the pressure. A QB who holds the ball longer
just gets sacked: the clock can't lengthen until the line holds.

## Experiments (not committed; `git stash` "pass timing experiments 2026-11-23")

| Change | Result |
|---|---|
| Drop sets moved toward the coaching timings (gun 0.8 / 1.2 / 1.6 s, under centre 1.0 / 1.5 / 1.95) plus a 0.25 s hitch before the first read on rhythm and deep drops | Time to throw 2.21 -> 2.33 s; later reads 17 -> 22% of throws; pressure 34 -> 38% (too high) |
| Rush moves spaced x1.5 | The one-on-one drill's rusher win rate 30 -> 20% (ESPN: edges ~20%); no change in games |
| Interior blocker drive x1.2 / x1.45 | Pressure 38 -> 34 / 33%, at 2.53 / 2.56 s; the tackles still 59-62% of pressure; scrambles 4.0 -> 6.4 / 7.8% |
| Base x1.3 | No effect: the base only resists being knocked over |
| A firm-set floor (no retreat past 2 yd) | Sacks rose to 8.7%: the floor pulled the blocker off the rusher's line to the QB |
| Engaged blocker steers to 0.55 m in front of his man (anchoring) | Scrambles 15% of dropbacks: the pocket's shape feeds the scramble lanes |

## Recommended next step: a protection rework, then the clock

1. **Pass-block anchoring.** Done (step 3 above). The original plan:
   - An engaged blocker gives ground only under force: he sets his feet and resists, with the
     strength and technique contest deciding how fast he is driven back.
   - Target: the interior gives about 2-3 yd by 2.5 s (now 4-5).
   - The interior tackles produce well under half the pressure.
   - Pressure arrives at about 2.9 s on average.
2. **Retune the pocket around the new pocket shape:** the scramble lanes, escapes and step-ups
   (rulebook sections 14 and 16).
3. **Then the read clock** (first part done, step 5 above): the drop sets and the hitch (the stash). Hold for later reads and the
   checkdown. Aim for time to throw about 2.8 s, 52% out by 2.5 s, and 76 / 11 / 13 to the first
   read / later reads / checkdown.
4. **Re-centre scoring** (22.1 points a team before step 2; back to 22.1 after step 5).
