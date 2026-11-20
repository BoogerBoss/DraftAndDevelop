# Handoff: Rob's answers to the fog and scouting review (management)

_Written 2026-11-20 by the design session for the management session. Rob answered the five questions in
`fog-scouting-review.md`; every recommendation below is his decision. Work on the same branch, `mgmt/fog-scouting`,
in the same worktree, **without stopping for questions**: log choices in `fog-scouting-inferences.md` and continue._

## The answers
1. **Scouting staff size (F23): keep it, tied to budget.** Up to 6 college scouts plus the director and 2 pro scouts.
   The number a team carries is set by its scouting budget (cheap owners field fewer). Keep #36's coverage targets.
   00 is updated.
2. **The uncertainty discount (F46): fold it into #9's risk quantile.** Remove the flat `uncertaintyPenalty`
   (0.8 × uncertainty). Instead, every AI reads each player's projection at a quantile of its own band, set by the
   GM's **aggressive ↔ cautious** scale (09-ai-valuation §3). Your band already widens with uncertainty, so a player
   you barely know is read lower. Own players stay undiscounted, as now (their band is narrow).
   - Start at cautious 25th · balanced ~32nd · aggressive 40th percentile (data, to tune). #9 §3's 30th–50th are
     older placeholders; tune toward the targets, not toward either set.
   - **Soak check (Rob asked for this explicitly):** over 10 seasons, report claims a season (target ~230), trades a
     season (~90), and the share of claimed or traded-for players who turn out worse than the acquiring team's read.
     Split all three by the top, middle and bottom fifth of the cautious ↔ aggressive scale: aggressive GMs should
     visibly take more fliers and miss more, cautious ones fewer. Add it to the standing soak checks.
3. **Standing scouting plan (F52): yes.** The director runs a standing plan for your team using the same 2 : 2 : 1
   tier mix as the AI; you can edit the tiers and the plan, and Auto-assign fills your scouts' queues from it. Jobs you
   make yourself go first.
4. **Play-calling (F2):** calling plays is **one duty per side, assignable to any coach on staff** (head coach,
   coordinator, or any assistant). The user picks per side in the staff chart. **AI head coaches** give each side to
   the best caller on staff and take a side themselves only when at least **3 better** (1–20, data, to tune).
   Workload still applies (3 per side). 00 is updated.
5. **Likelihood words (F45):** show them first on
   - the **player page**: risk of leaving (your players), chance of reaching the market (other teams' players), will
     he declare (college underclassmen);
   - the **contract screen**: risk of leaving beside the offer, updating as the offer changes;
   - the **draft board**: will he declare, for underclassmen before the declare date.

   Each is a ladder E word plus the meter, in the exports and the viewer. The verbal-agreement word (FA screen) and
   rumour reliability (news) come later with those screens.

## Then
Fix the watch items from your review: **early cliffs** at 19 per 10 seasons (target 3–5) and **cap use at week 1**
of 84 % (check it against your target and the real league; log the cause if it's realistic). Rerun the 10- and
20-season runs.

## Rules
As in `fog-scouting-implementation.md` §3: the worktree only, commit each step on `mgmt/fog-scouting`, never merge
into main, never push, no sim/ or unreal/ changes, tests and soaks green.

## Finish
Add the results to `fog-scouting-review.md` (a new "Answers built" section with the soak numbers, especially the
uncertainty split by GM type) and the progress log, then tell Rob in plain words where it stands.
