# Handoff: #40 trades, contracts and FA engine + #45 contract structure (2026-11-21)

_Written by the design session for the management session, at Rob's request. Do this after the `mgmt/ai-valuation`
merge and the two small items (mgmt-queue items 7 and 1). Same rules as your earlier briefs: your own branch
(suggest `mgmt/contracts`, cut from main after the merge), commit each milestone, no pushes or merges, tests and the
10- and 20-season soaks green at each commit, choices logged in an inferences file without stopping for questions,
a review for Rob at the end._

**The designs (approved 2026-11-21; read in full):**
- `docs/design/proposals/40-trades-contracts-fa.md` — "Rob's engine review" overrides the sections below it.
- `docs/design/proposals/45-contract-structure.md` — "Rob's review" overrides the sections below it.
- Their summaries in `docs/design/00-systems.md` §13. Facts briefs: `40-what-exists-notes.md`,
  `45-what-exists-notes.md`.

## Suggested milestones
1. **Gap check:** each design item marked built / partly / not built, against main after the merge.
2. **#40 A1 the cap planner** (4 seasons, room, tightness, pressure weight, move prices, cash floor, the GM's
   cap-management error) and the removal of the fixed restructure → cut → trade sequence and every true-overall gate.
3. **#40 A2–A4:** Extension / Rework / Restructure (each with its ⓘ reason export), the real renegotiation rule,
   rookie deals locked until after the 3rd season's last regular-season game, the expiring-contracts hard stop and
   its reminders, tags and tenders by price, offer sheets, the 5th-year option by the team's view.
4. **#45 A1–A3:** offers carry the whole structure (quick-offer shapes, void years, length; Advanced year by year);
   players value each part with trait-based weights (non-guaranteed salary at 1 − his own cut-risk estimate); accept
   and FA choice by value; he prices his future by his self-belief; **A11 asks anchored on comparables** (added
   2026-11-22: each position's market table by money a year and guarantees at cap share, the ask anchored by his
   believed standing, guarantees rising with standing, a short guarantee as a lowball, leapfrogging, the market seeded
   by position value).
5. **#45 A4–A7:** incentive types and negotiated escalators with each side's odds (contract bets); team and player
   options, option bonuses, offsets; role terms (Star, Starter, Rotation, Backup, Bottom of roster) with expectations
   and personality dealbreakers, voiding on a trade or claim; AI structure from the planner, GM scales, negotiation
   rating and agent style (#42's full agents come later; use today's style).
6. **#40 A5 free agency:** opening day in hours (reuse `World::hour`), verbal fall-through, the "considering" list,
   visits that can be declined, signing reasons with coaching quality, comp-pick projection.
7. **#40 A6–A10 trades and the rest:** Make a trade, finder (8 × 3), trade block, trade tags (Not for sale ≈ 1.25×,
   Untouchable ≈ 1.6×), incoming offers as to-do items, the undrafted scramble with its budget, holdouts' fines,
   forfeiture and rare in-season holdouts, the no-trade clause, permission to seek a trade, delegated-GM limits.
8. **#45 A8–A10:** five tax levels per city; fit marks per preference (++ / + / · / − / −−) exported; practice-squad
   pay as a cap share with raises, call-up weekly pay, real poaching contracts, mid-season proration (and its
   "this season: $X of $Y (N weeks left)" export); minimums growing with the cap.
9. **Soak checks and tuning** (including #45's guaranteed share by position value and market resets) (both proposals' tables), export for the screens (headless), the review for Rob.

Split or merge milestones as the code suggests; log why.
