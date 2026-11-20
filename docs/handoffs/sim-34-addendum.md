# Handoff addendum: step 2b, the rest of the fix pass, then special teams units (sim)

_Written 2026-11-20 by the design session for the 3D sim session, after reviewing step 1 (577da05) and your step 2
notes. Rob approved all five points below. Same rules as `sim-34-fix-pass.md`; work **without stopping for
questions**, log choices in `sim-34-inferences.md` (and a new `sim-st-inferences.md` for part 5) and continue._

## 1. Step 2b: where the passes go (new, before the back)
Your S7 is approved as its own step: retune the reads so **targets split by position like real football**. Today the
outside receivers get ~22 % of targets and the slots and back ~78 %; real offences give outside receivers ~40 % and a
top WR1 alone ~23–27 %. This is realism, not forcing #34's order: corners can't matter if they're the nearest man on
~7 % of throws.
- Research real target shares by position and alignment (WR1, WR2, slot, TE, RB), sourced, and how they move by
  personnel and down; write them in the rulebook.
- Retune each concept's read order, progression timing and check-downs to land within those shares at league level,
  with a better receiver drawing more (your S2 already does part of this).
- League averages stay in range (completion %, yards per attempt, sacks, the protection-vs-coverage tables).
- Then rerun the full-engine grid and report it as step 2b. Do this **before** step 3: the back's value depends on how
  often he's targeted.

## 2. Tight ends in the checks
Add to the watch items for 2b onward: **a 99 TE clearly beats a 60 TE** (today ~0). Real TEs sit in the middle of
both WAR and pay. Check the Sam and Will linebackers and the fullback too; a near-zero fullback is fine (the real
position is nearly gone), near-zero Sam and Will is worth a line in the review with the likely cause.

## 3. The rest of the order stays
Step 3 the back, then step 4 the line (it should bring the ends down and lift the tackles above the guards). Grid
after each.

## 4. The kicker: leave it
He's level with the centre, both near the bottom; the report judges order, not size. Recheck after step 4 and just
report it.

## 5. Then the long job: special teams units (backlog #48, sim side)
**Why:** the coverage and return units are generic team ratings today (`Team::st_coverage`, `st_blockers`), so
special-teams aces, backups' roles and the special teams coordinator do nothing, and #34 can only test K, P, LS and
the returner.

**What:**
- **Real players on every unit:** kickoff, kick return, punt, punt return, field goal / extra point and block units
  filled from the roster by a special-teams depth chart (headless data: who is on each unit, by slot - gunners,
  vises, wedge / front-line blockers, personal protector, wings, jammers). Default fill: backups and starters by
  each slot's needs (speed, tackling, block shedding, blocking in space), with a starter-load limit; tired starters
  rotate off (section 25 energy).
- **Their own ratings decide:** each coverer's and blocker's ratings replace the team numbers in the existing
  kickoff and punt models; report snaps per unit role per player (#26) so management sees special-teams snaps.
- **Special teams coordinator effects** (section 28 lists them as not built): his rating sets unit discipline
  (penalties, lane integrity), return-scheme quality and the coverage's reaction; read from `CoachingContext`.
- **Gaps you've already logged:** punt returns being all-or-nothing (section 24, "Short of the NFL"), onside-kick
  calls, and fake punts / field goals as rare called plays by situation (real rates, sourced).
- **Measure:** real return averages and distributions, touchback and fair-catch rates, return TDs, special-teams
  penalties and blocked kicks, against sourced league numbers; league averages stay in range. Then add the unit slots
  (gunner, best coverer, best return blocker) to the #34 grid and report their values, with the special teams
  coordinator as a staff line in the same report.
- Write what management needs (the depth chart data, unit roles, snap counts) in `sim-integration-notes.md`.

**The coaching adapter** stays as the brief says: build it only once `mgmt/fog-scouting` is merged into main (it isn't
yet; Rob plans one merge after management's current round). If it lands during part 5, build it then; the special
teams coordinator reads from it.

## Finish
Finish `sim-34-review.md` after step 4 (as the brief says), then write `sim-st-review.md` for part 5: what was built,
the measured numbers against real ones, the new grid rows, the choices Rob should check and questions for Rob. Tell
Rob in plain words where each stands, including that nothing has been played with a controller.
