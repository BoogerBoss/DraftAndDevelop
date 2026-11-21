# Review: the #34 fix pass (position impact)

_Sim session, 2026-11-20, for Rob. The brief: docs/handoffs/sim-34-fix-pass.md and its addendum
(sim-34-addendum.md). Every choice made without asking is in docs/handoffs/sim-34-inferences.md; every rule changed is
in docs/rulebook.md section 31 (and its own section). The grids are in docs/reports/position-impact.md. Nothing here
has been played with a controller._

## What the pass did, step by step

Each grid: two even teams (every rating 75), one slot of one team set to 99 or 60, 3,000 paired games a cell on the
full engine. Points a game against an even team (standard error about 0.3).

| Slot | First run | 1: QB | 2: separation | 2b: targets | 3: the back | 4: the line |
|---|---|---|---|---|---|---|
| QB at 99 | +3.7 | +6.3 | +6.3 | +4.9 | +5.1 | **+5.2** |
| QB at 60 | -2.5 | -7.0 | -7.1 | -6.6 | -6.6 | **-7.2** |
| Left end | +4.5 | +4.7 | +5.0 | +4.8 | +4.7 | **+1.7** |
| Right end | +4.3 | +3.8 | +4.1 | +3.8 | +3.9 | **+0.6** |
| Back | +3.4 | +3.9 | +3.6 | +3.9 | +2.2 | **+2.4** |
| WR1 / WR2 | +1.5 / +0.8 | +0.9 / +0.9 | +1.8 / +1.1 | +1.4 / -0.6 | +1.4 / +0.1 | **+1.0 / -0.4** |
| Tight end | +0.4 (blocking only) | 0 | -0.1 | +1.6 | +1.8 | **+1.4** |
| Defensive tackles | +1.6 / +1.8 | +2.4 / +2.5 | +2.1 / +2.5 | +1.8 / +2.2 | +2.2 / +2.1 | **+0.7 / +0.9** |
| Mike | +1.2 | +1.8 | +2.0 | +1.4 | +1.5 | **+1.2** |
| Corners | +0.3 / +1.0 | +0.7 / +0.5 | +0.4 / +0.6 | +0.6 / +0.9 | +0.6 / +0.5 | **+0.7 / +0.2** |
| Safeties | +1.2 / +0.9 | +0.6 / +1.1 | +0.9 / +1.0 | +1.0 / +1.8 | +0.9 / +1.0 | **+0.9 / +0.8** |
| Tackles (L / R) | +1.2 / +0.9 | +1.1 / +1.5 | +1.2 / +1.4 | +1.5 / +0.7 | +1.3 / +0.3 | **+1.0 / +0.4** |
| Guards | +0.9 / +1.4 | +1.1 / +1.1 | +1.2 / +1.3 | +0.9 / +1.1 | +1.0 / +1.3 | **+0.6 / +0.5** |
| Centre | +0.6 | +0.8 | +0.9 | +0.7 | +0.8 | **0.0** |
| Kicker / punter | +0.6 / +0.4 | +0.6 / +0.4 | +0.4 / +0.2 | +0.4 / +0.2 | +0.4 / +0.3 | **+0.1 / 0.0** |

1. **The QB** (577da05): pocket presence became its own rating (sacks 7.6% / 7.0% / 6.0% of dropbacks at 60 / 75 /
   99); poor decision-makers miss the help defender in a throwing lane, who jumps the throw (interceptions 3.9% /
   2.4% / 1.8%); accuracy places the ball away from the nearest defender.
2. **Separation** (169a908): the QB plays to his best receiver; receivers' ball skills fight in contested catches;
   route running, release and the cover man's ratings spread wider (all the same at 75).
3. **2b - where the passes go** (0adc5ba): the nickel's linebacker always lined up on the right, so the QB read right
   60-70% of the time - fixed; a new concept (outs) and a call mix that favours the outside receivers; the tight end
   became a player (`Team::tight_end`). Outside receivers 34% of targets (was 22%, NFL ~36%); a 99 WR1 draws 23%.
4. **The back** (3c94476): in the tackling model the carrier's ratings count 0.4 of what they did, the tackler's 1.3.
5. **The line** (this commit): the counter weighs both men equally; line play reads its ratings pulled toward 75
   (x0.6) and strength's force spread is halved; chips and slides follow the mismatch.

## The watch items (#34 section 4 plus your tight-end item)

| Item | After step 4 | Passes |
|---|---|---|
| QB first, no slot within half of him | QB +5.2; next the back +2.4 (half the QB: +2.6) | **yes** |
| A 99 tackle above a 99 guard | tackles +1.0 / +0.4, guards +0.6 / +0.5 | **yes** |
| A 99 TE clearly beats a 60 TE | +1.4 against -0.8 | **yes** |
| A 99 back below a 99 WR, above nothing | back +2.4; WR1 +1.0, WR2 -0.4 | no |
| Edge and CB above interior DL and LB | ends +1.2 (mean), corners +0.5; DTs +0.8, Mike +1.2 | no |
| A 99 kicker below every starting OL slot | kicker +0.1; the centre 0.0 | no (you said: leave it, report it) |

So `data/players/position-values.json` stays **pending** and management keeps today's values (#34 Q8).

**Why the three still fail:**
- **The back vs the receivers:** the back's carrying is softer now, but his speed (+1.35 on its own) is a physical
  rating every player shares, which I didn't single out. And WR2 (the right #1) is flat at every step: his targets rise
  with his rating (18% -> 22%) but his yards a target barely do. His routes in the mix are mostly short (curl, slant,
  out), where speed and ball tracking add little. WR1's are deeper.
- **Corners:** a 99 corner holds his man to 6.5 yards a target (8.5 at 60) and corners are now the nearest man on ~14%
  of throws (was 7%), but that is still a small share of a game. The ends now sit level with the Mike.
- **Kicker vs centre:** both about zero; the line pass made the whole line worth less at the top, the centre most.

## League averages

400 games, the default teams: points 21.9 (20.8 before the pass; target 21-24), completion 67.3%, 7.14 yards an attempt,
2.76 sacks, 0.81 interceptions, 4.01 a carry. Rush attempts (22.9) and first downs (17.0) stay under the NFL as they were
before.

## Choices you should check

- **Pocket presence as a new sim rating** and the **tight end as a player** (`kPersonTE`): management needs to fill both
  (integration notes section 2 and 3.10).
- **The outs concept and the call mix** (slant-flat, smash, outs counted twice; four verticals only on long distances):
  my design, sourced only at the level of target shares.
- **The line flattening** (ratings read at 75 + 0.6 x (rating - 75)): it brought the ends down as you wanted, but every
  lineman is now worth less at the top - a 99 tackle +1.0, a 60 tackle -1.9 (was -3.1).
- **The QB's slip chance** went 0.15 -> 0.19 to hold sacks in range after the line change.
- **Fast mode** wasn't re-checked against the new line (backlog #46).

## Questions for you

1. **The back:** leave a 99 back at +2.4 (most of it his speed), or make speed count less for ball carriers?
2. **WR2 / short routes:** should I look at why the short-route receiver gains so little from his ratings (likely:
   yards after the catch and the catch window barely use them), or leave it?
3. **The line:** is a 99 tackle at +1.0 and a 60 tackle at -1.9 the right size, or should the flattening be milder
   (it's one number, 0.6)?
4. **The values file:** management reads it only when every watch item passes. With two still failing (and the kicker
   by your choice), do you want the order judged as it is, or another round on the back and the corners first?

## Not done

- **The coaching adapter:** `mgmt/fog-scouting` isn't merged into main, so per the brief it wasn't built.
- The special-teams units (addendum part 5) are next; they get their own review (sim-st-review.md).

## Round 2 (Rob's answers, 2026-11-20)

What changed (rulebook section 31, round 2; choices R2-1 to R2-5):
- **The line** is flattened only above 75, so a bad lineman stays costly.
- **Short routes:** on a short throw the contest shrinks with the receiver's route running, and he catches it in
  stride.
- **Cover men:** the closest cover man's man coverage grows the contest.
- **Designed-side concepts** (dagger, mesh) are mirrored toward the better outside receiver.

The grid (3,000 games a cell, the full engine, special-teams slots included):

| Slot | At 99 / at 60 | Step 4 | Note |
|---|---|---|---|
| QB | **+5.0** / -6.2 | +5.2 / -7.2 | |
| Tight end | +2.9 / -0.8 | +1.4 | now over half the QB |
| Left / right end | +2.6 / +1.6 | +1.7 / +0.6 | |
| WR1 / WR2 | +1.7 / +1.3 | +1.0 / -0.4 | WR2 fixed by the mirror |
| Back | +1.3 / -1.8 | +2.4 | below the receivers now |
| CB1 / CB2 | +1.5 / +0.7 | +0.7 / +0.2 | |
| Mike | +1.5 | +1.2 | |
| Sam / Will | +1.6 | +0.4 | covers the tight end in the nickel now |
| Tackles L / R | +1.3 / +0.3 (60: -2.4 / -1.7) | +1.0 / +0.4 | the right tackle stays low |
| Guards | +0.8 / +1.0 | +0.6 / +0.5 | |
| Special teams coordinator | +1.0 / -0.4 | - | scaled down overnight |
| Kicker / punter | +0.5 / +0.2 | +0.1 / 0.0 | |

**Watch items: two pass (the back below the receivers; a 99 TE beats a 60 TE), four don't.**
- **QB lead:** the tight end (+2.9) is just over half the QB (+2.5).
- **Tackle over guard:** the right tackle is low in every grid today (+0.3 to +0.9), so the tackles' mean (+0.8)
  is under the guards' (+0.9).
- **Corners over the Mike:** their mean (+1.1) is under the Mike (+1.5).
- **Kicker:** he sits above the right tackle (you said leave it).

`position-values.json` stays **pending**.

Likely next steps if you want another round:
- **The right tackle:** why the right side matters less. Probably the protections: the half slide's default side
  and where help goes.
- **The tight end:** the short-route window could apply only to wide receivers, or less to the tight end.
- **CB2 vs CB1:** CB2 is consistently lower, also a left/right asymmetry.

League (400 games): 21.8 points, 2.77 sacks, 7.17 yards a pass.
