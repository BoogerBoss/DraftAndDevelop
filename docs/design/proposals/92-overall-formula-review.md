# #92 Overall formula review — proposal

_Status: **approved 2026-12-01** (Rob: yes to all six; the faster rating-effect test added as #116). Group 11b in the order (from #89; #108 left "weights per role" to this). Every
number is a placeholder to tune. Evidence: docs/tuning-ratingeffect.txt (the rating-effect test, #89), #108's
weights, #34's position values._

## The idea
Check that overall, and the value and pay that follow it, track what wins on the field. **Rob's #108 weights are the
starting point and stay unless the evidence is strong**; every proposed change comes to Rob as a list to approve, one
role at a time.

## What exists today
- **Overall = the best role grade:** his ratings through the role's weights (1–5, Rob's #108 lists), with the
  technical ratings scaled by proficiency in that role. Display only; the sim reads ratings, never overall.
- **Value and pay** read overall (with #34's position values for across-position worth), so a wrong weight shows up
  as a wrong price.
- **The rating-effect test** raises one player's rating by 20 on even teams and measures what it should move
  (4,000 paired games a row). Latest run: **39 of 91 rows move their measure; 52 fail.**

## What the test says (and why it can't be used as is)
1. **One player's effect on the score is mostly lost in the noise.** Only a few rows move the points margin by
   2+ standard errors (deep accuracy, break sack, ball security, ball tracking). Weighting overall straight from the
   margin would zero most ratings by luck.
2. **Some fails are the sim, not the rating.** A corner's man coverage, press, footwork and flip hips; a Mike's
   tackling, shedding and pursuit; zone coverage; most receiver routes and catching all "move nothing" at +20. Real
   football says these matter. Cutting their weight would make overall agree with a sim that's wrong.
3. **Some ratings can't be measured on a play:** leadership, scheme discipline, pre-snap, toughness over a season.
   Their worth shows over weeks (#90, #93), not in a play's yards.

## The design
1. **Measure in points, per position, with enough games.**
   - **Group rows:** raise the whole position group's rating (both corners, all five linemen), which the test
     already does for a few rows (`--unit`): bigger effects, clearer reads.
   - **The sim's own expected points:** the soak builds an expected-points table from its own games (down, distance,
     field position), so every measure (yards a carry, sacks, completion, takeaways) converts to points the same
     way. A rating's worth = its points per game at +20.
   - **More games where it's close:** rows still within noise get a longer run before anyone reads them.
2. **Sort every rating into one of four bins:**
   | Bin | Meaning | What happens |
   |---|---|---|
   | **Agrees** | its points rank in the role matches Rob's weight within a step | weight stays |
   | **Weight off** | clearly worth more or less than its weight (2+ steps, and clear of the noise) | a proposed new weight, to Rob |
   | **Sim off** | real football says it matters, the sim barely reads it | weight stays; the rating goes to the 3d session as a wiring fix (#89's list) |
   | **Not on a play** | leadership, discipline, pre-snap, toughness | weight stays as Rob set it; checked over seasons, not plays |
3. **Same scale after:** the re-weighted overall keeps today's spread (average starter about 75, the same top and
   bottom), so nobody's overall jumps across the league; a player moves only if his ratings sit where the weights
   changed.
4. **Across positions stays #34:** overall is within a position. A group's +20 points also give a rough position value
   (a quarterback group against a corner group); the report shows it beside #34's values, and any gap is a question
   for Rob, not an automatic change.
5. **Value and pay follow, and are checked:** after any change, the soak re-checks pay by position and overall against
   the contract research (fa-contract-prices), the draft (#109's report) and cuts (#114's report).
6. **Run it again after big sim steps:** the report is a soak tool, so each large tuning change (like the movement
   step) re-runs it and flags weights that drifted.

## Order
1. Build the points measure and group rows (tools/tune, with the 3d session).
2. First report now, with today's sim: it sorts the bins and gives the 3d session the "sim off" list.
3. Proposed weight changes to Rob only after the remaining wiring lands (#112 coverage, #91, toughness and leadership
   in game, jumping reach, the sideline pin) and the "sim off" fixes, so the weights aren't set against a sim
   that's still moving.

## AI teams
AI teams read overall and value as you do; nothing new. Their scouts' reads (#36 fog) use the same weights.

## Soak checks
- Overall's spread unchanged (league average, starters, top 5 %).
- Pay by position and overall inside the contract research's ranges.
- #109's draft report and #114's cuts report unchanged in shape.
- Every rating in the report has a bin; none left "Weight off" without Rob's decision.

## Interactions
#108 role weights (Rob's) · #89 rating wiring and the rating-effect test · #34 position values · #9 value ·
#40 and #45 contracts · #109 draft · #114 cuts · #36 fog · #26 depth roles · #69 valuation review (after this) ·
the 3d session (the test tool and the "sim off" fixes).

## Not in scope
Play-style weights (#108, display only). New ratings. Hustle (not ability; stays out of role grades).

## Rob's answers (2026-12-01)
- **Q1–Q6** yes.
- Backlog: the faster rating-effect test is #116. The "what wins" page is **dropped** (Rob: too much like a guide
  book for beating the sim); the points-per-rating table stays a design and tuning tool only.

## Questions for Rob
- **Q1.** Your #108 weights as the starting point, with changes only where the evidence is clear, each brought to you
  per role? _Recommend yes._
- **Q2.** Measure in points (group rows plus the sim's own expected points) instead of single-player rows?
  _Recommend yes._
- **Q3.** The four bins, and "sim off" ratings keep their weight and go to the 3d session as wiring fixes rather than
  being cut? _Recommend yes._
- **Q4.** Same overall scale after (no league-wide jump)? _Recommend yes._
- **Q5.** First report now, weight changes only after the remaining wiring lands? _Recommend yes._
- **Q6.** Show the group-row position values beside #34's as a check, with any gap coming to you? _Recommend yes._

## Backlog suggestions
- **Rating-effect speed:** single-player rows need far more games than 4,000; a faster test mode or a smarter
  paired design would make every future check cheaper (3d session).
- ~~"What wins" page~~ dropped (Rob 2026-12-01): it would hand you the sim's formula.
