# Fast mode, position impact and packages: choices made without asking

_Sim session, 2026-11-20. The brief (docs/handoffs/sim-fastmode-impact-packages.md) said to work without stopping:
each row is a question that came up, the choice made and why. Rob can overrule any of them; the review is
docs/handoffs/sim-fastmode-review.md._

## A. Fast mode

| # | Question | Choice | Why |
|---|---|---|---|
| A1 | What is "a coarser sim step" here? | The play logic decides once every 2 ticks; the physics covers the 2 ticks in one pass. Time still counts in ticks. | Halves the logic (60% of a game's time) and the physics. A 2-pass physics option exists (`substeps`); it kept the physics exact but bought nothing in the match and cost a third of the speed. |
| A2 | Dice-only line play? | Not built. | Decision 25 asks for it, but line play's logic and its share of the physics are about a quarter of a game; the coarse step already gives 1.7x, and a new line resolver needs its own validation. Offered as a follow-up. |
| A3 | Full mode must not change | Every change is a no-op at a step of 1 tick; checked bit for bit (60 games, line for line, and the replays). | The full engine is what's watched and played. |
| A4 | A free speed-up in full mode | Contacts are only checked between players within reach (the same pairs, same order: identical results). | 1.7x for everything (5.9 -> 9.9 games a second on one core). |
| A5 | "Matches" | Written before tuning: game means within 3 standard errors (at most 2 of 13 past 2), each distribution's shape by a Kolmogorov-Smirnov test, per-call rows within 3.5 SE (ALL rows 3); three named seed sets must pass. | The brief's example ("within its 400-game noise, no visible shape difference"), made testable. |
| A6 | Refining the rule mid-way | The per-call threshold moved from 3 to 3.5 SE and the shape test from 1% to 0.1%, once, before the final settings. | About 90 per-call tests a run: at 3 SE a true match fails one run in five. Logged in rulebook section 29. |
| A7 | Calibration knobs | Three data settings (`engage_arm` 0.09 m, `read_ahead` 0.65 tick, `hold_scale` 1.8) plus braking ahead for receivers and tacklers. | Each answers a measured effect of deciding once a step (rulebook 29 lists what each fixed). |
| A8 | Result | Matches on 4 of 5 seed sets; one of the three named sets misses by the "at most 2 past 2" count (none past 3). Reported as not fully passing. | A small, steady lean remains: the passing game ~1.5% hot. Rob decides whether that's good enough for background games or more tuning is wanted. |
| A9 | Running games in parallel | The tools run games on every core; noted for management. | Each `Game` is its own deterministic sim; no shared state. |
| A10 | Fast mode and ratings | Reported as a known limit, not fixed: fast mode blunts the offensive line's ratings (a 99 LT +0.35 fast, +2.28 full). | Found by #34's full-engine spot checks after the calibration was done; fixing it means revisiting the line calibration (or dice-only line play). |

## B. Position impact (#34, draft)

| # | Question | Choice | Why |
|---|---|---|---|
| B1 | #34 isn't approved | Ran on its recommended answers to Q1-7; the report and the values file are marked DRAFT; nothing wired into management. | The brief. |
| B2 | "Even 75" | Every role 75; the sim's default QB (80) set to 75 for the test. | So each slot's levels are measured from the same 75. |
| B3 | The slot-setter | Every sim rating the role weighs (positions.json, through the integration notes' rating map) set to the target; the rest stay 75. | A weighted mean of ratings all at the target is the target. The sim keeps fewer ratings than management; the report lists the map per slot. |
| B4 | The tight end | Two cells: TE (the blocking ratings, `te_block`) and SLOT (receiver 1's catching - he's the tight end on 56% of his snaps). | The sim has no single tight-end player yet: his catching ratings are the slot's. |
| B5 | Games a cell, and which engine | First 4,000 a cell in fast mode (the brief); its full-engine spot checks showed fast mode blunts the line (A10), so the grid was re-run on the **full engine** at 3,000 a cell (standard error about 0.33) on the current code (with the packages), fast mode kept as the comparison. | Position value must come from the engine that's watched; the full grid in the full engine is about 40 minutes on 32 cores. |
| B6 | Value a point | The mean of the 75->90 and 75->99 margins per point raised, QB = 1; the 60 level as a separate weak-link value. | Proposal #34 section 5. |
| B7 | Fixing what looks wrong | Not done: findings listed with likely causes. | #34 Q3: Rob decides fixes. |

## C. Packages

| # | Question | Choice | Why |
|---|---|---|---|
| C1 | What the old 11-personnel defence was | Two defensive backs in slots 2 and 3 with the Mike: by body count the dime. Kept as the no-call default (`Auto`). | No harness or test changes behaviour unless a package is called. |
| C2 | Who plays the nickel's linebacker | Backer 1 (`Team::backers[1]`), Sam or Will by the tight end's side. | Management's depth chart will fill it; the sim needs one slot. |
| C3 | Who plays the dime and the big nickel | The sixth defensive back, `Team::defenders[3]` (the man in slot 3 today). In the big nickel he plays slot 2, the nickel corner sits. | No new roster slot; snaps go to the right man. |
| C4 | Package shares | The research's response table (PFF), the dime's 11-personnel share cut from 14% to 9% (its early-down rate) after games showed 15% dime overall. | NFL 2023-25: base 21-30%, nickel 59-67%, dime ~10%; dime 43% on 3rd and 7-10. |
| C5 | Coverage calls by package | Unchanged (a dime calls the same mix as a nickel). | Kept the change to who's on the field; noted as not built. |
| C6 | The flexed tight end's rate | 15% of 11-personnel snaps, 40% on 3rd and 4th and 4+. | No sourced rate in the research; estimates, marked draft. |
| C7 | How defences match a flexed tight end | The big nickel x3 against him. | Research: a big nickel or a safety on the move tight end. |
| C8 | The gadget | Not built. | A gadget player needs jet sweeps / reverses / end-arounds; the run book has none. |
| C9 | The nickel corner on the fullback | Not counted as a man walked up for the run check, like the base linebacker. | In man on the fullback he lines up in the box; the QB was checking runs against quiet looks (a test caught it). |
| C10 | League scoring after the packages | Not retuned (20.8 points, target 21-24). | The packages are the research's; what to give back is Rob's call. |
