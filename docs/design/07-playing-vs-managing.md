# Topic 7 — Playing vs Managing (Design)

_Status: **Scoped** (2026-11-16) — pass 1 done 2026-11-15; pass 2 decisions in the "Pass 2" section
(G1–G4). **Pass 3 done (V1–V7, v1 scope) — Scoped.** First needed: stage 3 (grading), stage 4 (game modes).
Pool and sources in [MANAGEMENT.md](../MANAGEMENT.md#7-playing-vs-managing--scoped)._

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

## Pass 2 (done 2026-11-16)
| # | Item | Decision |
|---|---|---|
| G1 | Call-and-result presentation | **Text line + 2D top-down replay** of each play (dots, routes, ball; a couple of seconds); optional short 3D clip for big plays (TDs, turnovers, sacks), can be switched off. Doubles as the early debug viewer |
| G2 | Grading model | Graded on **what each player controlled, not the result**, by role (QB decisions / accuracy / pocket / pre-snap; RB yards created / protection / ball security; WR-TE route / separation / catch / block; OL pass-pro wins and losses / pressures / run blocks; DL-Edge pressure / run fits; LB fits / coverage / tackling; DB coverage / tackling / PBU-INT; special teams). Loafing and freelancing grade negatively. **Grade each action, not the play (agreed):** every meaningful action (a cut, a broken tackle, a block, a missed tackle, a route) gets −2…+2, **weighted by difficulty and importance** (e.g. a tackle broken in the backfield > one 30 yards downfield; 3rd down / red zone count slightly more). **A play's grade is the sum of its actions — no cap** (e.g. 50-yard TD run with two broken tackles ≈ +5.5 for the RB; the defenders who missed get the minuses; the guard who sealed the hole gets credit). **Game grade 0–100** = action grades summed over the game, adjusted for snaps played, then scaled |
| G2b | Who sees grades | **Fogged:** you always see your own team's grades; **scouting a team / player unlocks his grades** (more % scouted → more grades visible). Grades feed fog clearing, development, performance-based pay, morale, awards |
| G3 | Jumping in mid-game | One context screen: score, clock, down and distance, field position, drive summary, momentum, key stats, in-game injuries, key players' fatigue, opponent tendency reminders, coordinator's suggested play; one button replays the last play in 2D |
| G4 | Coordinator trust | Later (not yet in Topic 2) |

## Pass 3 (done 2026-11-16) — Scoped
| # | Item | Decision |
|---|---|---|
| V1 | Game-day decisions (pro rules review) | Timeouts, challenges, 4th downs, 2-point tries, coin toss. **Play / Coach / Call-and-result:** you decide; the head coach shows a suggestion (game management rating, Aggressive / Conservative trait), and each can be set to "let the HC decide". **Sim:** the AI head coach decides everything |
| V2 | Action catalogue | Every gradable action per role, its base value (−2…+2) and difficulty / importance weights live in **data**, tunable without code. Numbers ⚙ at stage 3, with their own tests |
| V3 | Grade display | Game grade 0–100 with a colour band (elite / good / average / poor / bad). Season grade = snap-weighted average of game grades. Tapping a play shows its actions and their grades |
| V4 | **Difficulty** | **Never touches your controls.** Higher difficulty = a **smarter opponent AI**: better play-calling and game management, better reads and adjustments, quicker to exploit your tendencies (P7, Topic 4). Applies to the opponent in games you're involved in (Play / Coach / Call-and-result). Ratings stay untouched. **Fallback** if smarter AI alone doesn't separate the levels enough: **flat rating modifiers on the opponent by difficulty** |
| V5 | Switching involvement | Any snap, from the pause menu or play-call screen; the context screen (G3) shows on every jump in. "Key moments only" / "4th quarter only" later |
| V6 | Big-play 3D clips | Only once the Unreal presentation exists (stage 4+); text and 2D before that |
| V7 | Coordinator trust | **Later, low priority.** Idea: trust rises when you follow suggestions that work, falls when you overrule him and it fails; low trust → complaints, leaving |

### Version-1 scope
| System | Version 1 | Later | Stage |
|---|---|---|---|
| Involvement levels (Play, Coach, Call-and-result, Sim) | Full | Key moments, 4th quarter only | 4 |
| Jump in / out any snap, context screen | Full | — | 4 |
| Call-and-result: text and 2D replay | Full | 3D big-play clips | 3 → 4+ |
| Per-action grading, action catalogue as data | Full | Tuning | 3 |
| Grade display and fog (scouting unlocks grades) | Full | — | 3 → 5 |
| Game-day decisions by involvement level | Full | — | 4 |
| Difficulty (smarter opponent AI; rating fallback) | Full | Tuning | 4 |
| Career timeline view | Full | — | 6 |
| Game priority suggestions, single-position mode | — | Later | 6+ |
| Coordinator trust | — | Later, low priority | — |

### Later: pre-snap protection controls (Rob, 2026-11-17)
Not needed now; for when Play / Coach modes have a UI.
- **See blocking assignments before the snap:** a visual overlay showing who each lineman, TE and back is
  assigned to (pass protection and run blocks), the slide direction, the declared "Mike", and any defender
  left unaccounted for (the QB's hot / unblocked man).
- **Change the Mike as needed:** the user can re-declare the Mike (and so the slide and who each blocker owns)
  before the snap, as the QB overriding the centre's call. The sim side already plans this (deep research
  [13 §Mike ID](../research/football-philosophy/13-deep-pa-protection-pressure.md): the centre declares from the
  look, the QB can override).

## For pass 2
- Call-and-result presentation (text, 2D diagram, short highlight?).
- Grading model: what each position is graded on.
- When jumping in mid-game, what context you're shown.
