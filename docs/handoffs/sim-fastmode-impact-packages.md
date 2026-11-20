# Handoff: fast mode, the position impact grid, and personnel packages (sim)

_Written 2026-11-20 by the design session for the 3D sim session. Rob picked all three (2026-11-20). Work through them
in order, **without stopping for questions**: when something is ambiguous, make a reasonable choice, log it (in the
rulebook's notes or a `docs/handoffs/sim-fastmode-inferences.md` log: question, choice, why) and continue. Keep the sim
free of Unreal, deterministic, and every rule a data setting (HANDOFF decisions 7, 19, 22)._

## A. Fast mode for background games (HANDOFF decision 25)
**Why:** the league plays 272 regular-season games a year plus the preseason and playoffs, and long saves and
generated history need many seasons. Games nobody watches must run much faster through the same engine.

**What:** a fast mode switch on the game: dice-only line play (the swappable resolver, decision 20) and a coarser
sim step, with everything else (play calling, coverage, the QB's reads, coaching, energy, injuries) unchanged.
Nothing outside line play may depend on how a block was decided.

**Validation (the deliverable):** a comparison tool in tools/tune that plays paired seeds in full and fast mode and
compares stat distributions, not just means. Cover league averages (points, plays, yards per play, sacks, pressure,
completion %, run yards, explosive plays, turnovers, penalties, third downs, red zone) and per-call results (the
protection-vs-coverage tables in rulebook §10). Agree on "matches" up front, for example each mean within its
400-game noise and distributions with no visible shape difference; write that rule down. Then tune fast mode until it
passes. Report speed (games per second, full vs fast) and the results in `docs/tuning-fastmode.txt`.

**Finish A** with all tests green, the replays matching in full mode, a rulebook section on fast mode and how it was
checked, and a note in `docs/handoffs/sim-integration-notes.md` telling management how to call fast mode for league
games.

## B. #34 position impact grid (headline cells first)
Proposal: `docs/design/proposals/34-position-impact.md`. **It isn't approved yet,** so run it as a draft: use the
recommended answer to each of its questions 1–7 as a working assumption and say so in the report.

- Build the slot-setter: set one slot's ratings so its role overall hits a target, using the role weights in
  positions.json.
- Headline measure: points per game margin against an even team (everyone 75), with win % and the slot's own stats
  beside it. Levels 60, 90 and 99, on paired seeds, in fast mode (spot-check some cells in full mode).
- Run the headline cells first (QB, edge, tackles, WR1, CB1, interior OL, DL, RB, TE, LB, S, K, P), then the full
  grid if speed allows (~360,000 games; cut it if it's too slow and say what was cut).
- Write `docs/reports/position-impact.md` and the JSON table, and **draft** `data/players/position-values.json` (QB
  = 1). Management reads it only after Rob approves #34, so don't wire it into management.
- Compare the order against the references in the proposal (real WAR and real pay: QB first, tackles above guards,
  RB and C low). Where a position matters far too much or too little, list it as a finding with the likely cause.
  Don't retune the sim to force the order; Rob decides fixes (#34 Q3).

## C. Personnel packages
From rulebook §27's "not built" list: **dime**, **big nickel**, **flex tight end**, the **gadget**, and the **Mike,
Sam and Will in the nickel package** (today the nickel's linebacker is always the Mike). Rob held the dime role until
items 3–6 of his review were done. They are now, and he has asked for it.

- Defence: the dime (a sixth DB: who plays it, the snap role it records, which calls use it and when the
  coordinator calls it by down, distance and offensive personnel), big nickel (a third safety as the nickel), and
  nickel linebacker roles by strength and call.
- Offence: flex tight end alignments and the gadget role, plus how defences match them.
- Snap roles reported per player (#26) so management's proficiency and snaps-per-role counts see them.
- Measure: package usage by situation against real rates (research it if needed, sourced), and the 400-game league
  averages staying in range. Put the rules and tables in the rulebook and log every choice for Rob's review.

## Rules for this run
- Work in `E:\football` on main as you do now. Commit each finished milestone with your own files only. Never stage
  the design session's or management's files, never commit build output, never push or rewrite history.
- Don't touch mgmt/. Management needs go in `docs/handoffs/sim-integration-notes.md`.
- Update `docs/rulebook.md` with every rule change (standing rule).
- Each milestone ends with all tests passing, the replays matching and Unreal building.
- Still ask Rob before anything destructive. Leave the untracked `unreal/Football 5.8*` folders and `tp*.png` alone.

## Finish
Write `docs/handoffs/sim-fastmode-review.md`: what was built for A, B and C, the fast-mode validation, the position
impact findings, the package choices Rob should check, and questions for Rob. Then tell Rob in plain words where it
stands, including that nothing has been played with a controller.
