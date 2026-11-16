# Topic 7 — Playing vs Managing (Design)

_Status: **Pass 1 done** (2026-11-15) — broad decisions made; pass 2 (re-review, open questions, lore)
and pass 3 (final review, details, tweaks) to come. First needed: stage 3 (grading), stage 4 (game modes).
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#7-playing-vs-managing--pass-1-done)._

## Principles
- **One engine, any level of involvement.** Played, coached, called and simmed games all run the same
  deterministic sim, so you can move between them at any snap.
- **Playing well is a bonus, simming is never a penalty.**
- **What you do on the field feeds the franchise** (stats, mood, value, development).

## Decisions
| # | Item | Decision |
|---|---|---|
| 7.1 | Per-game involvement | Four levels, chosen per game: **Play** (full control) → **Coach mode** (call plays, watch them play out) → **Call and result** (call each play, see only the result — no watching) → **Sim**. Play, Coach, Call-and-result and Sim at stage 4; "key moments only" and "4th quarter only" later |
| 7.2 | Jump in / out any time | Keep — any snap, either direction, nothing lost (same engine) |
| 7.3 | No sim penalty | Keep: simming ≈ an average player; playing is how you beat that |
| 7.4 | Play-calling | Keep: you call with coordinator suggestions (from the game plan), or let him call and just play |
| 7.5 | Per-play grading | **Keep — important.** Every player graded every play against his assignment. Feeds fog clearing, development, pay demands, morale. **The sim must produce it from stage 3.** It's load-bearing — if grades drift, everything downstream drifts — so the grading model gets **extra care and its own tests in stage 3** (agreed 2026-11-15) |
| 7.6 | Your play affects the franchise | Keep: emerges naturally (target share → stats → mood, value, asking price) |
| 7.7 | Game priority suggestions | Later |
| 7.8 | Coordinator trust | Later (Topic 2) |
| 7.9 | Locked single-position mode | Later, nice-to-have, not O-line |
| 7.10 | ~~Legacy / family tree~~ → **Career timeline view** | **Replaced by a career timeline view**: a visual timeline of a player's (or coach's) career — draft, teams, contracts, injuries, awards, milestones. Sons of former players (Topic 2) stays |

## Pool review (every item from MANAGEMENT.md Topic 7)
| Pool item | Result |
|---|---|
| Per-game choice: full / key drives / 4th quarter / coach / sim | **Keep + call-and-result**; key drives and 4th quarter later (7.1) |
| Drop in and out of simmed games | **Keep** (7.2) |
| Game priority suggestions | **Later** (7.7) |
| Development XP from snaps, grades, practice | **Keep** via per-play grading (7.5) + Topic 4 #10 |
| Morale, marketability react to your play | **Keep** (7.6) |
| Coordinator input and trust | Input **keep** (7.4); trust **later** (7.8) |
| Locked single-position mode | **Later** (7.9) |
| Legacy / family tree | **Replaced** → career timeline view (7.10) |

Added during scoping: call-and-result level (7.1), no-sim-penalty principle (7.3), career timeline (7.10).

## What this means for code
- **Stage 1–3:** the sim can start from any saved snap state and hand control between AI and user at a
  play boundary (or mid-play) — determinism makes this possible.
- **Stage 3:** assignment-based per-play grades come out of the sim.
- **Call and result** only needs a result screen (text / 2D diagram) — it doubles as a cheap debug
  viewer during early stages.

## For pass 2
- Call-and-result presentation (text, 2D diagram, short highlight?).
- Grading model: what each position is graded on.
- When jumping in mid-game, what context you're shown.
