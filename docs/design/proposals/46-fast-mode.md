# #46 Fast mode: revisit and retest — proposal

_Status: **approved 2026-11-29** (Rob; Q1–Q4 yes). Group 10c. Every number is a placeholder to tune._

## What exists today
- **Fast mode** (rulebook §29): games nobody watches run the same engine with a coarser step (the play logic decides
  every 2 ticks). Everything that decides football is unchanged.
- **How well it matches:** the league numbers match on 4 of 5 seed sets; the passing game runs about 1.5 % hot.
  Player ratings matter less in it at some spots: a 99 left tackle is worth +0.71 points a game in fast mode against
  +1.24 in the full engine. So the position-impact grid (#34) runs on the full engine.
- **Speed** (the build machine): one core, **full 9.9 games a second**, fast 17.0 (×1.7). The full engine itself
  got 1.7 times faster since fast mode was built. Every game is its own deterministic sim, so games run on every core
  at once.
- **What it was for:** other teams' games and **generated history**. Since #23 (approved), the history is **shipped,
  not generated** ("Generate a new history" is a nice to have).
- **Dice-only line play** (line results from a ratings roll, no hand-fight physics) was deferred: at most about 25 %
  more speed, and it needs its own validation.

## The finding
At today's speeds, **the full engine is probably fast enough for everything a save does.** A week's other games
(about 15) take about 1.5 seconds on one core; a whole season (272 games plus playoffs) about 4 seconds on 8 cores.
Fast mode saves seconds and costs accuracy where it matters most for a management game: how much a player's ratings
are worth.

## The design
1. **Every game in a save runs the full engine** (other teams' weekly games included), so a player's ratings mean
   the same in every game, watched or not.
2. **Time budgets** (measured on a typical 8-core PC, not the 32-thread build machine):
   | Action | Budget |
   |---|---|
   | Advance a week (the other games plus management) | 3 seconds |
   | Sim a whole season | 60 seconds |
   | Sim 10 seasons ahead | 10 minutes |
   | Soak test, 20 seasons | no budget (tool) |
3. **Fast mode stays as a fallback,** used only where a budget is missed (most likely long sim-ahead), and for tools
   (soaks, tuners) where speed matters more than a fraction of a rating's value.
4. **Dice-only line play is dropped** unless a budget is missed with fast mode too.
5. **The retest** (for the sim and management sessions): measure each budget on a typical 8-core PC (or the build
   machine throttled to 8 cores at a typical clock); rerun `--fastcheck` after the latest packages; report. If every
   budget is met with the full engine, fast mode is used for tools only.

## Soak checks
- The budgets above, measured each time the engine gets heavier (new packages, #47's plays, #48's units).
- With the full engine everywhere, #34's position impact and the league's results come from the same engine.

## Interactions
#34 position impact · #23 shipped history · #20 soak · the sim's fast mode (rulebook §29) · #47 and #48 (heavier
engine).

## Not in scope
Generating a new history (a nice to have; it would use fast mode if built).

## Questions for Rob
- **Q1.** The full engine for every game in a save? _Recommend yes, if the budgets hold._
- **Q2.** The time budgets (a week 3 s, a season 60 s, 10 seasons 10 minutes on a typical 8-core PC)? _Recommend
  yes; tell me if any should be tighter._
- **Q3.** Fast mode kept only as a fallback and for tools; dice-only line play dropped unless needed? _Recommend
  yes._
- **Q4.** The retest goes to the sim session (with management timing the week advance)? _Recommend yes._
