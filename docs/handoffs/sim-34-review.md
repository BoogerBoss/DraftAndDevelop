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

## Round 3 and the back (Rob, 2026-11-21)

Rob's answers: one short round on the tight end and the right tackle; the corners against the Mike accepted; the kicker
left. Then his rule for the back: small in the middle, big at the top, elusiveness kept. Choices: sim-34-inferences.md
(R3-1 to R3-5, B-1 to B-11); rules: rulebook sections 1, 2, 12, 18, 31.

**What changed:**
- **The tight end:** he gets half the route runner's part of the short-route window. It moved him only about 0.2,
  because the window isn't where his value comes from. His receiving is worth +3.4 and his blocking 0, and speed alone
  is +2.4. A normal tight end has speed 70, the same as the linebackers who cover him, and the grid's 99 tight end has
  speed 99.
- **The right tackle:** on every pass the back lined up on the QB's right, and a defender in the middle counted as a
  left-side threat. Now the back stands away from the tight end, and the middle counts for neither side. Left and right
  are even: the ends' pressure is 2.3% / 2.4% of dropbacks, and a 60 tackle gives up 4.2 sacks a game on either side.
- **The back:** step 3 is undone. The real problem was the AI's move menu, a switch that made a less elusive back run
  better (one point less elusiveness gained +0.8 a game). Now every carrier uses one move mix, so each rating only helps
  its own moves.
  - **Usage:** the starter's share comes from his stamina (a bell cow is allowed), a pass-down back plays 3rd and 5+, and
    touches are counted for wear.
  - **The defence:** it calls more single-high, with a safety in the box, against a strong run game.
  - **Gang tackling:** tried and left out. It cut a top back and left a poor one alone, the opposite of the shape you
    want.

**The grid** (3,000 games a cell, the full engine; points a game against an even team):

| Slot | At 99 / at 60 | Round 2 |
|---|---|---|
| QB | +5.07 / -6.79 | +5.0 / -6.2 |
| Tight end | +2.91 / -1.25 | +2.9 |
| Back | +2.03 / -3.26 (4.51 a carry against about 4.15) | +1.3 |
| Ends L / R | +1.58 / +1.59 | +2.6 / +1.6 |
| Mike | +1.50 | +1.5 |
| WR1 / WR2 | +1.12 / +0.89 | +1.7 / +1.3 |
| Tackles L / R | +0.39 / +0.39 (60: -2.78 / -2.74) | +1.3 / +0.3 |
| Guards L / R | +0.42 / +1.05 | +0.8 / +1.0 |
| Corners | +0.40 / +0.51 | +1.5 / +0.7 |
| Kicker | +0.46 | +0.5 |

**Watch items:**

| Item | Result |
|---|---|
| Edge above DT and LB | passes |
| A 99 TE clearly beats a 60 TE | passes |
| QB first, nobody within half | **fails**: the tight end +2.91, half the QB +2.53 |
| Tackle above guard | **fails**: the tackles are even now but both low (+0.39), the guards' mean +0.74 |
| The back (your new item) | **fails** on one of three parts: well below the QB (yes, +2.03 against +2.53), a 99 clearly more (yes), but an average back is +1.52 over a replacement (the 60 cell read at 68; the limit is 1.0) |
| Corners above the Mike | reported only, as you said: +0.45 against +1.50 |
| Kicker | reported only |

So `position-values.json` stays **pending**.

**Why the three fail:**
- **The tight end:** the grid gives a 99 tight end 99 speed against linebackers at 70. A real elite tight end isn't the
  fastest man on the field. Either the grid should raise a tight end's speed less (from his position's 70), or defences
  should cover a star tight end with a safety. That's a decision for you.
- **The tackles:** a 99 tackle doesn't cut sacks at all (3.07 a game against 3.00), because the sim's ends make little
  pressure: each end about 2.5% of dropbacks, against 17% from the two tackles inside. A great tackle has little to
  stop, so the fix is in line play (who gets pressure), not the tackles.
- **The back's replacement level:** the 60 back has 60 speed and 60 hands, slower and worse-handed than any real
  replacement back, so the line from 60 overstates the drop to 68. A cell at 68 (or the bench back's actual ratings)
  would measure it directly.

League (400 games): 23.1 points, 4.21 yards a carry, 7.33 a pass, 2.90 sacks (target 2.2-2.8; 2.77 before).

**Not solved:** kick-return touchdowns and the middle of punt returns (sim-st-review.md). Step 3 wasn't their cause.

### Questions for you
1. **The tight end:** should the grid raise a tight end's speed from his position's norm (70) rather than to 99, or
   should defences put a safety on a star tight end?
2. **The tackles:** take on line play next, so the ends make more of the pressure (the real split is about 60% from the
   edge), or accept the tackle item as it stands?
3. **The back's replacement test:** measure it with a cell at 68 or the real bench back, rather than a line from 60?

## Round 4 (Rob, 2026-11-21: elite profiles, the pressure split, a real bench back)

Choices: sim-34-inferences.md R4-1 to R4-10. Rules: rulebook sections 12, 13, 16 and 31 (round 4). Sources:
docs/research/position-profiles-and-pressure.md.

**What changed:**
- **The grid's profiles:** a slot's skills go to the level, but its speed goes only to its position's sourced elite
  profile, taken from combine 40 tiers (rulebook 31 has the table; these are backlog #57's first numbers). A 99 tight
  end now runs at speed 82, not 99.
- **A safety on a star tight end:** in Cover 1 the box safety takes him in man, a coordinator's call. A star draws it
  on 78% of Cover 1 snaps, an average tight end never.
- **The pressure split.** I sourced it (PFF 2017; ESPN's win rate) and measured the sim against it:

  | | Sim before | Sim now | NFL |
  |---|---|---|---|
  | Interior linemen beat the block within 2.5 s | 27.6% | 9.5% | about 10% |
  | Edges beat the block within 2.5 s | 29% | 29% | about 16-22% |
  | Share of sacks: ends / interior / blitzers | - | 34% / 27% / 38% | about 58% / 30% / 12% |

  - **Fixed:** the interior. Inside, a blocker's hands are now harder to tear free from.
  - **Still off:** blitzers make three times their real share of sacks. In 28% of all sacks the blitzer's assigned
    pickup never got hands on him, so the pickups' timing is the next job. After that, the ends turning their wins
    into pressure.
- **The back's pickup** now uses his blocking rating.
- **The bench-back cell:** a real bench back (skills 68, speed 63).

**The grid** (3,000 games a cell; points a game at 99 / at 60):

| Slot | At 99 / at 60 | Round 3 |
|---|---|---|
| QB | +5.39 / -6.88 | +5.07 |
| Ends | +2.26 / +2.38 | +1.58 / +1.59 |
| Tight end | +2.37 / -0.47 | +2.91 |
| Back | +2.01 / -2.41; the bench back -1.33 | +2.03 |
| Nickel | +1.72 | +1.20 |
| Mike | +1.54 | +1.50 |
| Interior tackles | +0.98 / +1.10 | +0.77 / +0.59 |
| WR1 / WR2 | +1.06 / +0.86 | +1.12 / +0.89 |
| Guards L / R | +0.88 / +0.60 | +0.42 / +1.05 |
| Tackles L / R | +0.46 / +0.23 (60: -2.26 / -2.24; LT at 90 +0.88) | +0.39 / +0.39 |
| Corners | +0.40 / +0.60 | +0.40 / +0.51 |

**Watch items:**

| Item | Result |
|---|---|
| QB first, nobody within half | **passes** (next: the right end +2.38, the tight end +2.37; half the QB +2.70) |
| A 99 TE clearly beats a 60 TE | **passes** |
| Edge above DT and LB | **passes** |
| Tackle above guard | fails: tackles +0.35, guards +0.74. A bad tackle costs three times a bad guard (-2.25 against -0.70), but a great one adds little, because a 99 tackle still barely lowers sacks |
| The back | fails on one part: an average back is +1.33 over the bench back (the limit is 1.0). He's well under the QB and a 99 is clearly more |
| Corners, kicker | reported only |

`position-values.json` stays **pending**.

League (400 games): 22.9 points, 2.56 sacks (in range again), 4.19 yards a carry, 7.36 a pass.

**Not verified:** fast mode against the new line (the interior grip changes line play; you accepted 3 of 5 seed sets
until backlog #46, and this wasn't rechecked).

### Questions for you
1. **The tackles:** go on to the pickups' timing and the ends' conversion (the rest of the pressure split, and likely
   what a great tackle needs to matter at the top), or judge the order without this item?
2. **The back's replacement limit:** an average back is 1.33 points a game over the bench back (skills 68, speed 63).
   Is a 1.0 limit right, or is 1.3 "close to replacement"?

### Cover 1 Robber and Rat (Rob, 2026-11-21)

Rob: the safety on a star tight end should be a play call, not a rule - Cover 1 variants with the Mike in the zone and
the safety in coverage, and the other way round. Built (rulebook 12, inferences R4-11), replacing the rating rule:
- **Robber:** the box safety robs the middle at 9 yards and a linebacker has the tight end. This is what Cover 1 always
  was.
- **Rat:** the linebacker sits in the low middle at 6 yards, and the safety has the tight end in man (with no tight
  end, the back).
- **The choice:** the coordinator calls Rat on about 35% of Cover 1 calls, more when the matchup favours the offense
  and the more so the better his play calling. In 20 games each: 85% against a star tight end, 35% against an average
  one, 10% against a weak one. The call shows in the play-by-play.

A 99 tight end is now +2.40 a game against the QB's +5.40, still under half. League (400 games): 22.7 points, 2.53
sacks, 4.14 a carry (just under the 4.2-4.6 target; it was 4.19).

**Reminder (Rob):** every defensive call needs many more variants (Cover 3, 2, 4, the fire zones and the rest), not
just Cover 1's two. To be planned as a design item.
