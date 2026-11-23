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

## Where the sim stands (200 games)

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

1. **Pass-block anchoring.** Do it as a design change, not a constant:
   - An engaged blocker gives ground only under force: he sets his feet and resists, with the
     strength and technique contest deciding how fast he is driven back.
   - Target: the interior gives about 2-3 yd by 2.5 s (now 4-5).
   - The interior tackles produce well under half the pressure.
   - Pressure arrives at about 2.9 s on average.
2. **Retune the pocket around the new pocket shape:** the scramble lanes, escapes and step-ups
   (rulebook sections 14 and 16).
3. **Then the read clock:** the drop sets and the hitch (the stash). Hold for later reads and the
   checkdown. Aim for time to throw about 2.8 s, 52% out by 2.5 s, and 76 / 11 / 13 to the first
   read / later reads / checkdown.
4. **Re-centre scoring** (22.1 points a team before step 2).
