# The Difficulty and Settings Bible (bible 19; [index](bibles-index.md))

Difficulty levels, AI help, sliders, and which settings may change rules.

**Status: stub** (created 2026-12-09). Nothing here is ruled yet. A rule counts as settled only when it is reviewed
and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs and the
proposals are what's built, not what's ruled. **Reshaped to the bible layout 2026-12-10.**

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- Difficulty levels. *Stub.*
- AI help and handicaps. *Stub.*
- Sliders. *Stub.*
- Which settings may change rules. *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date. Items captured before 2026-12-10 sit under Rules until their branch's review sorts them.

### Terms

- None captured yet.

### Rules

- Capsules: whether the trip and step-over numbers are sliders. proposals/player-capsules.md
- Backlog (00-systems): #51 difficulty, #85 exploit and weakness pass.
- What a difficulty level moves (management, on-field, both), and the knobs each level turns. M7 built one level,
  Standard (today's game unchanged), as data (data/difficulty/levels.json) and a save field; no level has effects yet.
  2026-12-13
- Whether a difficulty level may change rules or only the AI's play (and so whether it sits beside the rules preset
  or inside it). 2026-12-13
- Whether difficulty locks at setup like the rules or may change mid-save (and whether that makes a Commissioner
  save). 2026-12-13
- Where the level lives once it has effects (today SessionOptions only; a World field then, so management and the
  sim both read it). 2026-12-13
- The league presets (Classic 16+4, Modern 17+3) and which formats they apply to (M7: 32-team only). 2026-12-13

### Measures

- None captured yet.

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Owns the **Slider** label (bibles-index.md): each slider names the Tunables it moves (tunable-and-calibration-index.md). Pointed to from: Controls and On-field Play, Game Modes, Menus and Saves.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-09: created as a stub (00-systems #197).
- 2026-12-10: reshaped to the bible layout (Rob).
