# Review: the sim's overnight queue (2026-11-20 to 21)

_Sim session, for Rob. The queue: docs/handoffs/sim-overnight-queue.md (items 1-3; item 4 dropped). Before it, the
same session merged `mgmt/fog-scouting` (2173203, which you approved) and built the coaching adapter (8f2cba0). Details
are in the step reviews: sim-st-review.md, sim-34-review.md and docs/tuning-fastmode.txt. Nothing here has been played
with a controller._

## 1. Special-teams follow-ups (d8825ff)

These are the design session's recommendations for your four special-teams questions. You haven't answered them yet,
so each choice is logged as theirs (sim-st-inferences.md, O1-O7).

| | What happened | Where it stands |
|---|---|---|
| Punter placement | **Built:** coffin corner, directional punts away from a dangerous returner, a real bounce | Downed 11% (NFL 11.5%), fair caught 29% (27%), out of bounds 6% (10.7%), touchbacks 3% (7.7%), net 40.8 (41.4) |
| The coordinator | **Scaled down** | About +0.5 points a game in probes; the round-2 grid measured +1.0 at the top (noise about 0.3) |
| The core of 8 | **Five aces** on every unit; the other three rotate in for a tired man | - |
| Punt returns 10-19 yd | **Not solved** | 7.8 yards a return against 10.2; touchdowns and long returns are right. Likely cause: step 3 softened the carrier's elusiveness, so an elite returner barely beats a coverer's tackle |
| Kick-return touchdowns | **Not solved** | None; the longest return is 59 yards. Pursuit catches every breakaway |
| FG / XP unit, long snapper | **Listed, not built** | Needs a snap and protection model |

## 2. The #34 second round (9c2b4b6)

Your answers, built:
- The line is flattened only above 75, so a 60 tackle costs 2.4 points a game again.
- Short routes use the receiver's route running: a smaller catch window for the defence, and he catches in stride.
- A good cover man tightens the window.
- Designed plays are mirrored to the better outside receiver.

The full-engine grid now includes the special-teams slots. Watch items:

| Item | Result |
|---|---|
| A 99 back below a 99 WR | **passes** (back +1.3; receivers +1.7 / +1.3) |
| A 99 TE clearly beats a 60 TE | **passes** (+2.9 / -0.8) |
| QB first, nobody within half | fails: the tight end (+2.9) just passed half the QB (+5.0 / 2 = +2.5) |
| Tackle above guard | fails: the right tackle stays low (+0.3; the left tackle +1.3) |
| Edge and CB above DT and LB | fails: the corners' mean is +1.1, the Mike +1.5 (the ends pass, +2.1 against DT +1.0) |
| Kicker below every lineman | fails (+0.5 against the right tackle's +0.3); you said leave it |

So `position-values.json` stays **pending**: the queue said mark it ready only if every item but the kicker passes.
It's close, but three items still fail, each by a few tenths of a point.

## 3. Fast mode retest (3c7303c)

Everything that changed today put fast mode out of step. It gave up 2 points less pressure than the full engine on
every seed set, and drew 10% more penalties on one. I tuned two settings: the blockers' engagement arm (0.09 → 0.055 m)
and the holding scale (1.8 → 1.4).

Now it **matches on 3 of 5 seed sets**, two of the three named ones. Set 0 misses on explosive plays: fast mode's
passing now runs about 2% cold, the old lean reversed. Set 13,000,000 misses on one per-call row. Before today it
matched on 4 of 5. Fast mode is still 1.75 times as fast.

The three settings I tried around these trade one seed set for another, so this is the noise floor of the current
fast mode. Getting closer would take dice-only line play, which is backlog #46.

## Choices you should check
- **The tight end** is now the second most valuable player (+2.9 a game). Short routes help him most, because he
  runs them.
- **Mirroring designed concepts toward the star**: a play-calling choice I made.
- **Fast mode is accepted at 3 of 5** rather than tuned further.
- The special-teams recommendations above are the design session's, not yours.

## Questions for you
1. **#34:** another round on the three near misses (the right tackle, the tight end's short-route edge, corners
   against the Mike), or judge the order as it is and let management read the values?
2. **Fast mode at 3 of 5 seed sets:** good enough for unwatched games until backlog #46, or keep tuning now?
3. **Punt returns and kick-return touchdowns:** worth a dedicated look, which may mean giving returners back some of
   the elusiveness step 3 took from ball carriers?
4. **The special-teams recommendations:** do you agree with the design session's four answers?

## Commits (overnight)
- 2173203: merge of mgmt/fog-scouting
- 8f2cba0: the coaching adapter
- d8825ff: special-teams follow-ups
- 9c2b4b6: #34 round 2
- 3c7303c: fast mode retest
- this review

All sim tests (37,667 assertions) and management tests (366,566) pass, the six replays match, and Unreal builds at
each commit.
