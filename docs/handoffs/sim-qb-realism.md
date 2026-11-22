# Handoff: QB realism (2026-11-21)

_Written by the design session for the 3D sim session, at Rob's request. Start after your Cover 6 / 8 work is
committed (Rob gives that word in your session). Same rules as earlier briefs: main, your own files only, commit each
step, no pushes, tests and replays green and Unreal building at each commit, the rulebook updated, choices logged
without stopping for questions. Report at the end in a short `sim-qb-realism-review.md`._

**Not in this brief:** QB **tendencies and styles** (aggression, throws deep, scramble, throw away; style labels).
They wait for a design proposal (backlog #74, next in line) because they reach into management (personality,
coaching, scheme fit, scouting). Keep today's placeholders for them.

## 1. Measure first
- **Time to throw** by concept, by drop type, and by which read step (or the checkdown, hot, pressure throw) the ball
  goes to. Today he gets it out at about 2.0 s against the NFL's ~2.8, and sacks + scrambles + throwaways end 8 % of
  dropbacks against ~16 %.
- **Target shares split by position:** the tight end on his own (today the slots and tight ends are reported together,
  43.6 %), for an average tight end and a 99, against real shares (tight ends ~20–21 % of targets, 23.8 % in 2025; a
  top WR1 23–30 %; source an elite tight end's share before tuning).
- Write both into the review before changing anything.

## 2. Under-centre drops
- Today every pass is from the shotgun (0.30 s snap, then 6 / 7 / 8.5 yd drops). Add **under centre**: 3-, 5- and
  7-step drops with real depths and timings (research the footwork and times; play-action from under centre with its
  fake). Call it by personnel and situation (heavier sets, short yardage and play-action more under centre).
- Check whether it moves time to throw and the pocket numbers toward the real ones.

## 3. Split the QB's ratings (part 1)
- Build the research's split (`docs/research/football-philosophy/12-deep-qb-reads.md` §9) for the **mental ratings**
  (pre-snap, play recognition, progressions, anticipation, decisions) and **accuracy by depth** (short, medium, deep).
  Names as in `docs/design/02-people.md`. Until management supplies them (mgmt queue item 1), default each to today's
  decisions / accuracy so nothing moves at 75.
- Part 2 (release speed, throw under pressure, throw on the run, break sack, play fake) comes after, same pattern.
- Rerun the #34 grid's QB cells for each new rating.

## 4. The tight end
- From step 1's numbers, decide what to soften. Three things stack for a star tight end today: the "trusts his star"
  rule (any 99 receiver), his usually weaker cover man (a linebacker or safety), and the plays that read him first
  (Y-option, stick-nod, PA cross; later reads in Mesh and Dagger). The matchup and the first-read plays are the likely
  places. Target: an average and a star tight end's target shares near the real ones, and the #34 watch item "QB
  first, nobody within half" passing (the tight end is +2.81 against a 2.74 line).

## 5. Flips
- Dagger (left only) and Mesh (right only) run to both sides, picked like the symmetric concepts' side choice. No new
  concepts in this brief.

## 6. QB realism test
- A test that checks QB stat lines against real distributions, for an average QB and a few rating profiles:
  completion % and yards per attempt by throw depth, interception rate, sack rate, average throw depth, time to throw,
  scrambles and throwaways. Add it to the regular checks.

## Finish
Results in `sim-qb-realism-review.md` (each step, choices Rob should check, questions), the rulebook updated, and a
plain-words summary to Rob, including that nothing has been played with a controller.
