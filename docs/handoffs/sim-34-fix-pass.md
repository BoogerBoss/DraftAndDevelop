# Handoff: the #34 fix pass (sim), plus the coaching adapter

_Written 2026-11-20 by the design session for the 3D sim session. Rob approved #34 today with every recommendation
(`docs/design/proposals/34-position-impact.md`, especially §4 and §6). Work through it **without stopping for
questions**: log every choice in `docs/handoffs/sim-34-inferences.md` (question, choice, why) and continue._

## Rob's answers to your review (sim-fastmode-review.md)
1. Fast mode's lean (4 of 5 samples, passing ~1.5 % hot): **good enough.** It will be revisited and retested later
   (backlog #46).
2. Dice-only line play: **not now** (#46: revisit with C9, measuring history generation on a typical 8-core PC).
3. #34: **the fix pass below.**
4. Points at 20.8: **leave for now.** The QB and receiver fixes should lift scoring; recheck at the end.
5. Flexed tight end rates: **fine as placeholders.**

## The fix pass (#34 §6), in this order
Rerun the **full-engine** grid after each step (values never come from fast mode) and record the table in
`docs/reports/position-impact.md` with a short "what changed" per step.
1. **QB:** accuracy, decision-making and pocket ratings must move completions, interceptions and sacks more. A 99 QB
   should clearly lead every slot.
2. **Separation:** route running, release, coverage technique and ball skills must move separation and contested
   catches, so receivers and corners matter.
3. **The back:** soften the elusiveness curve on broken tackles and give tacklers' ratings more weight.
4. **The line:** let elite blockers keep winning more at the top (the blocking result saturates); this should also
   bring the ends down.

**Targets are #34 §4's watch items** (QB first with no other slot within half of him; a 99 tackle above a 99 guard; a
99 back below a 99 WR; ends and corners above interior DL and LB; a 99 kicker below a starting OL slot), judged on
order against real WAR and pay, not exact sizes. Watch items, not guardrails: if one can't be met without breaking
realistic play, stop, log why and leave it for Rob.

**Rules:** change how the sim uses a position, **never an overall** or the role weights. League averages stay in
range through every step (tuning-game.txt); at the end report points against 21–24. Keep the replays and tests
green; update the rulebook with every rule change.

**When done:** regenerate `data/players/position-values.json` and mark in the report whether every watch item passes.
Management reads it only once they all pass (#34 Q8); don't wire it into mgmt/.

## The coaching adapter
Management built the per-team coaching record (`mgmt` duties.h, `coaching_record`, 1–20 scale; notes in
`sim-integration-notes.md` §3.7 "Management side built"), but it is on the unmerged branch `mgmt/fog-scouting`.
**If that branch is merged into main before you finish the fix pass,** build the adapter that fills `CoachingContext`
from it (staff × 5) wherever league games are set up, keeping the sim itself free of management code. Otherwise skip
it and say so in the review.

## Rules for this run
Same as your last brief (`sim-fastmode-impact-packages.md`): work in `E:\football` on main; commit each step with
your own files only; never stage design, management or handoff files you didn't write; no pushes or history
rewrites; leave `unreal/Football 5.8*` and `tp*.png` alone; Unreal builds at each commit.

## Finish
Write `docs/handoffs/sim-34-review.md`: the grid after each step, which watch items pass, what changed in league
averages, choices Rob should check and questions for Rob. Then tell Rob in plain words where it stands.
