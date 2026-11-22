# Tendencies, every position: review (sim session)

Brief: `docs/handoffs/sim-tendencies.md`; design `docs/design/proposals/74-qb-styles.md`. Each step: what was
built, the numbers, and the choices Rob should check. Nothing here has been played with a controller.

How to read the numbers: a tendency "at 1 / 20" means the home QB's tendency is set to 1 or 20 and everything
else stays average (ratings 75, tendencies 10). **Value** is points a game against an even team, from the #34
grid's probe (2,000 fast-mode games a cell; give or take about 0.2-0.4). Shares are of dropbacks (every
designed pass, sacks and scrambles included) or of attempts, as named.

Order taken: QB realism step 3 (the split ratings) first, then this brief's steps 1-2, then QB realism steps 4-6,
then this brief's steps 3-7.

## Steps 1-2: the scale and the QB's four

**The scale:** tendencies come in on 1-20 (10 = neither end). The sim keeps its tendencies on 0-100 inside and
converts with `tendency_100`: 1 -> 0, 10 -> 50, 20 -> 100, straight lines between. Management doesn't send the
sim player tendencies yet; when it does, it converts with that function. At 10 everything plays as before: a
400-game league run is identical, line for line.

**The QB's four** (rulebook section 14, "The QB's tendencies"):
- **Aggression** was already read: how tight a window he'll throw into.
- **Throws deep** is how long he looks downfield before the checkdown (1.1 s after the set at 1, 1.9 s at 20).
  The deep window he'll take also moves: he waits for 1.9 m of separation at 1 and takes 1.3 m at 20.
- **Scramble** is how often he takes off when the lane opens (x0.2 at 1, x1.8 at 20). Above 10 he also looks to
  run once his first read is gone, not only when all his reads are done. Without that, a scrambler hardly ever got
  the chance (0.6% -> 1.2% in the first try).
- **Throw away** is how often he throws it away, past his reads or with a rusher on him and nobody open (x0.2 at 1,
  x1.8 at 20).

**Measured** (400 games each, the home QB only):

| Tendency at 1 / 20 | What moves | Value |
|---|---|---|
| Throws deep | depth of target 7.2 / 9.1 yd (NFL starters ~6.5-9.5); 66.2 / 63.8% complete; interceptions 2.3 / 2.8% of attempts; 7.42 / 7.90 yards an attempt; sacks 6.5 / 7.4% | -0.34 / +0.66 |
| Scramble | scrambles 0.4 / 3.7% of dropbacks (9x); throwaways 2.2 / 1.1% | -0.24 / +0.48 |
| Throw away | throwaways 0.5 / 2.0%; sacks 7.2 / 6.8% | +0.38 / -0.10 |
| Aggression | depth of target 7.8 / 8.4 yd; interceptions 2.4 / 2.7%; sacks 7.5 / 6.4% | -0.25 / +0.17 |

So the design's rule holds for the QB: different stat lines, similar value. Every end of every tendency is within
about 0.7 points a game of average; the whole QB at 60 / 99 is -6.6 / +5.2.

**Choices to check:**
- The lean (x0.2 to x1.8) is the same shape for every tendency, so one rule covers them all. The numbers are
  placeholders.
- Throws deep moves two things, the checkdown wait and the deep window. The research had only the first, at half
  the size (0.4 s either way). With only that, the depth of target hardly moved.
- A scrambler looks to run earlier. That's a choice, not a skill, so it fits the rule; his speed decides how far
  he gets. QBs don't have a speed rating yet (every QB runs as a 70).
- **At 10, nothing moves**, as the brief asks. So the league's average QB still scrambles on 1.2% of dropbacks
  (NFL 4.5-6%) and throws away 1.6% (NFL 3-5%). Real mobile QBs scramble on 10-15%; the sim's top scrambler
  reaches 3.7%. (Question 1.)
- A scramble averages 13 yards (NFL about 7-8), because he only goes when the grass ahead is open. Not changed
  here.

## Questions for Rob
1. Tendencies at 10 play exactly as before, so the average QB still scrambles and throws away about a third as
   often as a real one. Should the league average move toward the NFL's (more scrambles and throwaways at 10, and
   a top scrambler near 10%)? That would change league numbers, so it would be re-centred.
