# Handoff: the sim's overnight queue (2026-11-20)

_Written by the design session for the 3D sim session. Rob asked for work queued overnight. Do these in order after
your current job (the `mgmt/fog-scouting` merge and the coaching adapter). Same rules as your earlier briefs: main,
your own files only, commit each step, no pushes, tests and replays green and Unreal building at each commit, the
rulebook updated, choices logged without stopping for questions. Rob hasn't answered your special-teams questions
yet; the answers below are the design session's recommendations, logged as such so Rob can overrule them._

## 1. Special-teams follow-ups (`sim-st-review.md`)
- **Q1 punt returns: keep digging.** The missing 10–19-yard returns matter for realism. Look at how blockers engage the
  first coverers and how long the returner has before contact; aim for about 10 yards a return with the touchdowns and
  long returns kept where they are.
- **Q2 punter placement: build it.** Out-of-bounds punts, coffin-corner aim inside the opponent's 40, touchbacks,
  and directional punting away from a dangerous returner, by the punter's ratings and the situation. Check against
  sourced rates (inside-20, touchbacks, fair catches, returns).
- **Q3 the coordinator at +1.6 points: too much.** That's more than a 99 WR1. Scale it so a 99 special teams
  coordinator is worth about +0.5 to +0.8 a game against an average one, and report the new number.
- **Q4 the core of 8: keep the pool**, but let the special-teams depth chart decide who plays each unit. Mark 4–5 of
  the core as aces (the players on almost every unit), the rest rotating, with the starter-load limit as built.
- **Also:** kick-return touchdowns (a few a season league-wide, sourced), and the field-goal / extra-point unit with a
  long snapper as a player if it's quick; otherwise list it.

## 2. The #34 second round
As in Rob's answers already sent: short-route receivers (yards after the catch and the catch window use the
receiver's ratings), flattening only at the top of the line, then recheck corners against linebackers. Rerun the
full-engine grid, update `sim-34-review.md`, and mark `position-values.json` ready if every watch item except the
kicker passes. Add the special-teams slots from part 5 to the grid.

## 3. Fast mode retest (backlog #46, the quick part)
Management will use fast mode for every league game nobody watches, and a lot changed today (the QB, separation, the
targets, the back, the line, the tight end as a player, special-teams units). Rerun the fast-vs-full comparison tool
and report it in `docs/tuning-fastmode.txt`. If it no longer matches by the rule written down, tune fast mode until it
does. Dice-only line play stays deferred.

## Finish
Add each step's results to the matching review (`sim-st-review.md`, `sim-34-review.md`, `tuning-fastmode.txt`) and a
short `sim-overnight-review.md` summarising all three steps, choices Rob should check and questions for Rob. Then tell
Rob in plain words where it stands, including that nothing has been played with a controller.
