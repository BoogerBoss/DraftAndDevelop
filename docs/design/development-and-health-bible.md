# The Development and Health Bible (bible 11; [index](bibles-index.md))

How players grow, age, get hurt and heal.

**Status: stub** (created 2026-12-09). Nothing here is ruled yet. A rule counts as settled only when it is reviewed
and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs and the
proposals are what's built, not what's ruled. **Reshaped to the bible layout 2026-12-10.**

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- Growth and progression (and practice's effect on growth). *Stub.*
- Aging and retirement. *Stub.*
- **Injuries:** types, severity, healing, proneness. *Stub.*
- **Body changes:** weight goals. *Stub.*
- **Practice and Training** (G4, Rob 2026-12-10): practice types, camp focuses, individual training, joint practices, mentoring, and what they do to growth (when they happen is Calendar's). *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date. Items captured before 2026-12-10 sit under Rules until their branch's review sorts them.

### Terms

- None captured yet.

### Rules

- Audit proposals/hidden-mechanics-audit-2026-12-08.md section B4 (injury_severity unread, proneness unused, retirement at 44, natural share 0.65 vs ~80%).
- Backlog (00-systems): #94 injury report rework, #128/#158 offseason plans and weight limits, #133 individual training, #137 tendency drift, #166 non-player traits drift.
- **To do (Rob 2026-12-11):** offseason weight change needs an official proposal in this bible (#158). Until then the
  built #128 limits (corners 1 step; tackles, guards, centres, defensive line 3; kickers 1; the rest 2; +1 away from his
  build) stay placeholders.
- progression.md: moves here to be reviewed.
- **To review (Rob 2026-12-11, open questions to settle in this bible):**
  - #150 / #32 rust, fatigue and wear: approve? Should #32 set the size of #31's consistency lapses? #32 has a good day (+1) but #31's form only takes away: drop the good day, or allow good days in #31?
  - #150 / #33 the rest of injury impact on ratings and potential: approve?
  - #133 the weekly shift (a focus moves 20% of his weekly growth onto the chosen ratings, each capped at 2x its normal growth, total unchanged): may a focus include ratings his role doesn't use?
  - #127 conditioning camp theme: x0.85 injury rate plus -3 proneness (shorter, less-nagging injuries). Was the -3 meant to be the "-15% injuries" itself, or an extra?
  - #158 offseason weight: keep the built limits until the proposal? Does weight change only through a plan, never "let himself go"?
  - #166 do a player's non-player traits (job ratings, GM scales) change over his playing career? Scope it together with #165 (Person Bible)?

### Measures

- **What staff add to growth and health** (Rob 2026-12-12): no bible defines it yet. #20's staff-effect test holds placeholder
  targets only: position coaches (teaching, group sliders) elite vs poor about +2 to +4 overall points for their
  group's young players over 3 seasons; strength and medical staff about 10-20% fewer days lost. Measured 2026-12-11
  (24 seeds x 5 seasons): position coaches +0.03 +/- 0.10; medical +2.1% +/- 3.5% (too noisy to judge). Define here
  how much each staff rating moves growth and injuries; the Staff and Front Office bible points here.

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Person (development profile, movement of ratings), Calendar (when practice happens), Game Day Bodies (in-game injuries). Pointed to from: Roster Building, Staff and Front Office.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-09: created as a stub (00-systems #197).
- 2026-12-10: reshaped to the bible layout (Rob).
