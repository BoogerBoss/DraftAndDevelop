# #116 Faster rating-effect test — proposal

_Status: **approved 2026-12-01** (Rob: Q1–Q5 yes, with the plays measured set per rating). From #92. Sim tooling, built by the 3d session in tools/tune. No game rule changes.
Every number is a placeholder to tune._

## What exists today
- **The rating-effect check (#89, tools/tune, docs/tuning-ratingeffect.txt):** one player's rating +20 (75 → 95) on
  even teams, **4,000 paired games a row** in fast mode, the same seeds with and without. Each row reads one team
  measure (completion, yards an attempt, sacks, yards a carry, points) and the points margin; a row passes at t ≥ 2.
- **The unit version** (docs/tuning-ratingeffect-unit.txt) raises a whole position group, 1,000 games a row.
- **The problem:**
  - **Dilution:** a single receiver's catching is read on the team's completion rate, so most throws in the measure
    never went to him.
  - **Divergence:** the paired games share seeds only until the first play the rating changes; after that the two
    games drift apart and the pairing stops cancelling luck.
  - **Final score is the noisiest measure there is.**

  So many single-player rows read "moves nothing" when the truth is "too small to see at 4,000 games" (#92's
  "can't be read" rows).

## The design
1. **Paired plays, not paired games** (Q1). A fixed **library of game states** (down, distance, field position,
   score, time, both teams' personnel and calls), drawn from ordinary sim games (placeholder 50,000 states). Each
   state is run **twice with identical random numbers**, once with the rating at 75 and once at 95, for one play
   only. Nothing drifts, so the two runs differ only where the rating mattered.
2. **Measured on his plays, in expected points** (Q2):
   - **only the plays the rating can touch, set per rating** (Rob 2026-12-01 asked why not targets only):
     - **ball-in-hand ratings** (catching, catch in traffic, spectacular catch, ball tracking, jumping reach, yards
       after the catch): **plays he's targeted on, in either run of the pair**;
     - **ratings that decide whether he's targeted** (release, routes, speed for a receiver; coverage for a defender):
       **every play he runs a route or covers.** A better route runner draws more throws and a better cover man
       draws fewer, and counting only targets would miss exactly that;
     - running, blocking and rushing ratings: carries, blocks at the point of attack, rushes in his gap;
     - "in either run" matters: if the rating changes whether he's targeted, a play targeted only with the rating up
       still counts, so the two sides of the pair always cover the same plays;
   - **the main measure is expected points added** on the play (the sim's own expected-points table, as #92 uses),
     beside his own stat (catch rate when targeted, yards after contact, pressure rate);
   - **per game:** the per-play effect × his usual plays a game, so a row still answers "how many points a game is
     +20 worth".
3. **Adaptive run length** (Q3): each row runs until it's clear (|t| ≥ 3 either way) or reaches a cap (placeholder
   200,000 plays). A row that never clears reports its **smallest effect the run could have seen** ("less than 0.01
   points a game"), so "moves nothing" becomes a number, not a shrug.
4. **Three doses** (Q4): 55, 75 and 95 instead of one +20 step, so each row shows a slope and whether the rating
   flattens at the top (diminishing returns are a design question for #92).
5. **The game-level check stays** as the league-level guard (full games, the league's averages unchanged); the
   paired-play test is the per-rating reading. #92's bins (agrees, weight off, sim off, not on a play) read from it.
6. **Output:** the same card, one row a rating: player, his plays per game, effect per play (expected points), t,
   points per game, slope across the doses, verdict. Placeholder run time: the full card in under an hour on Rob's
   machine.

## Soak checks (for the tool itself)
- **It agrees with the slow test:** rows that read clearly at 4,000 games give the same direction and size
  (within error) in the paired-play test.
- **No fake effects:** a rating the sim never reads gives zero exactly (identical runs).
- **Stable:** two runs with different libraries give the same verdicts.

## Who builds it
The 3d session, in tools/tune, **after its current wiring list** (#112 rest, #93/#90, jumping reach, route squeeze,
TE lead block) and **before #92's weight changes**, so the weight report reads every row (Q5).

## Interactions
#89 rating-effect check · #92 overall formula review · #113 and #117 (any later tuning check) · rulebook §29 fast mode.

## Not in scope
Changing what any rating does; #92's weights.

## Rob's answers (2026-12-01)
- **Q1–Q5** yes. The plays measured are set per rating (targets for catching ratings; every route or coverage
  snap for ratings that decide who's targeted).

## Questions for Rob
- **Q1.** Paired plays from a fixed library of game states, each run twice with the same random numbers? _Recommend yes._
- **Q2.** Measured only on the plays he's in, in expected points, plus his own stat, scaled to points a game?
  _Recommend yes._
- **Q3.** Run each row until it's clear or capped, and report the smallest effect it could have seen when it isn't?
  _Recommend yes._
- **Q4.** Three doses (55, 75, 95) to show the slope? _Recommend yes._
- **Q5.** Built by the 3d session after its wiring list and before #92's weight changes? _Recommend yes._
