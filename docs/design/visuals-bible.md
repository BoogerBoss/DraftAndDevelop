# The Visuals Bible (bible 22; [index](bibles-index.md))

Everything the game looks like: player models and animation, team identity and logos, uniforms, stadiums and graphics.

**Status: stub** (created 2026-12-10, Rob). Nothing here is ruled yet. A rule counts as settled only when it is
reviewed and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs
and the proposals are what's built, not what's ruled.

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- **Player models:** bodies built from the person's measures (height, weight, arm length, hand size); the MetaHuman pipeline. *Stub.*
- **Animation:** every on-field action, and how sim bodies map to animated bodies (the player capsules). *Stub.*
- **Team identity:** names, colors, logos. *Stub.*
- **Uniforms and helmets:** uniform sets and the helmet. *Stub.*
- **Stadiums and fields:** venues, turf, markings. *Stub.*
- **Graphics:** broadcast graphics, banners, menus' art, the look of the screens. *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date.

### Terms

- None captured yet.

### Rules

- The player capsules (proposals/player-capsules.md, the player model session's): how sim bodies map to 3D bodies. (2026-12-10)
- The uniform plan (docs/handoffs/uniform-plan.md, not this session's file). (2026-12-10)
- The helmet is prepped in the 3D pipeline; the jersey is next (UE 5.8, MetaHuman, Blender). (2026-12-10)
- Team identity sits with League and World's teams and Owner, Business and Fans' brand; ownership of the look is here (Rob 2026-12-10). (2026-12-10)
- Jersey v2 (Rob 2026-12-13, built on jersey/v2; `-FootballJerseyV1` the old look): step 1, the cut by position - the pads' size (how far the jersey stands off over the shoulder caps) and the cut (how far the torso and sleeves hang off, + loose / - snug) by slot: receivers and DBs 1.1 / -0.6 cm, the back 2.0 / -0.2, the QB 1.6 / 0, linebackers 2.8 / +0.3, tight ends 2.6 / +0.4, the fullback 2.4 / +0.2, both lines 2.4 / +1.2; the jersey tucked into the pants at its hem (`AFootballPlayerVisual::PlaceFit`, `Scripts/add_jersey_fit.py`). Placeholder values, picked by eye. (2026-12-13)

### Measures

- None captured yet.

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Person (body measures), Game Day Bodies (what the bodies do), League and World (the teams). Pointed to from: 3D Gameday, Owner, Business and Fans, Game Modes, Menus and Saves.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-10: created as a stub (Rob, the bible reorganization).
