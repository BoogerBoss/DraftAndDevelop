# The Offense Bible (bible 1; [index](bibles-index.md))

Everything the offense lines up in, calls and runs.

**Status: stub** (created 2026-12-09). Nothing here is ruled yet. A rule counts as settled only when it is reviewed
and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs and the
proposals are what's built, not what's ruled. **Reshaped to the bible layout 2026-12-10.**

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- **Formations:** personnel groups, sets and splits. *Stub.*
- **Passing Scheme:** every route, concept, passing play and the QB under pressure. **Its own file: [routes-bible.md](routes-bible.md)** (built).
- **Passing and Catching:** the throw and the catch, and what makes each harder (was #182). *Stub.*
- **Runs and Blocking:** each run scheme's path, blocks and read; every block a receiver or back makes; each run scheme points to the Defense fits it attacks. *Stub.*
- **Protection:** how the line and backs set up to pass block; each rush's pickup is defined in Defense: Pass Rush, and this section points there. *Stub.*
- **Offensive Pre-snap:** motion, shifts, and the checks and alerts at the line. *Stub.*
- **Offensive Schemes:** each offensive system as a whole and what it asks of players. *Stub.*
- **Playbooks** (G10, Rob 2026-12-10): every run play and other offensive play as an entry (the Passing Scheme holds passing plays); plays as data (#138). *Stub.*

## Runs and Blocking: Blocks (TBD)

**Status: TBD, not ruled** (Rob 2026-12-09). Every block type is scoped here, not as a rating. Each block is a recipe
of the three run phases (Person Bible, run blocking): **footwork** gets there on the right angle (against the
defender's get-off and quickness), **technique** lands and sustains (against block shedding), **power** moves him
(against anchor). Each block sets its geometry and how hard each phase is. Strength and weight sit under all of it;
body speed carries pulls. Each block's answer is defined in the Defense Bible (Run Defense). Below: the
recommendation for each, from the run block power review; numbers come with each block's review.

| Block | What it is | Recommendation: leans on | The defense's answer (Defense Bible) |
|---|---|---|---|
| **Drive / base** | Straight ahead, man on | Power, then technique; footwork light (he's already square) | Anchor, then shed |
| **Down block** | Blocking the man inside, an angle on him | Power and technique; the angle makes power easier | Squeeze down, flatten the hole |
| **Reach** | Getting outside a man shaded outside him | **Footwork heavy** (the hardest zone block); technique to hold it | Get-off and quickness: cross his face, stretch it |
| **Cutoff / scoop** | Backside: across a man's face to stop his chase | Footwork, then technique; power light | Quickness to beat it, pursuit |
| **Combo to the second level** | Two on one, then one climbs to a linebacker | Power with double teams (undefined until its entry), then footwork to climb | Double teams: split it or hold the point |
| **Climb** | Releasing to a linebacker | Footwork (the angle on a moving man), then technique | The linebacker's read and speed: scrape over or under |
| **Pull and wrap** | Leaving the line to lead through a hole | Footwork (out of his stance, the path), body speed, then technique on contact | Read the pull (reading the offense), fill before he arrives |
| **Kick-out** | A puller blocking the end out | Footwork (the inside-out angle), technique (land), power (the pop) | Box it (squeeze), or spill it (wrong-arm) |
| **Trap** | A puller blocking an unblocked interior man | Same as a kick-out, against a man who isn't expecting him | Read the trap, wrong-arm it, close the hole |
| **Log** | A puller sealing the end inside | Footwork (get outside him), then technique (hold the seal) | Keep outside leverage, force it back inside |
| **Seal / arc** | A tight end walling off a linebacker or the force player | Footwork, then technique | Set the edge, play through his outside shoulder |
| **Wham** | A tight end trapping a defensive tackle | Same as a trap | Same as a trap |
| **Fold** | Two linemen swap: one down, one around | Footwork on the fold, power on the down block | Squeeze the down, beat the folder to the gap |
| **Lead through the hole** | A fullback or tight end on the linebacker in the hole (lead block was cut 2026-12-09) | Footwork to the hole, technique to land, power to move him | Take him on: spill or squeeze, a shed (block shedding) |
| **Cut** | Going low to take out the legs | Technique (to define as its own case, backlog #134) | Hands down, play over it (balance) |
| **Stalk / crack** | Receivers on runs and screens | Blocking in space (its own rating) | Shed, fight through, the alley |

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date. Items captured before 2026-12-10 sit under Rules until their branch's review sorts them.

### Terms

- None captured yet.

### Rules

- Audit proposals/hidden-mechanics-audit-2026-12-08.md sections A1 (offense side), A2 (offense side), A5 (protection side), A6 (blocking side), A7, A8.
- Capsules: stepping over fallen linemen and the back's path past bodies (Runs and Blocking); pass blockers crossing fallen linemen (Protection); catching reach and a low pass hitting a body (Passing and Catching). proposals/player-capsules.md
- Capsule review M2 (the QB and bodies at his feet), M4 (sightlines), M5 (every defender under the ball's path), M6 (width while standing), M8 (leaning). proposals/player-capsules-review-2026-12-09.md
- Backlog (00-systems): #120 play-action concepts, #129 route conversions, #130 pre-snap reads, #131 drops and line sets, #134 cut blocks, #136 protection calls, #138 plays as data, #140 option offense, #170 boundary awareness, #171 receivers' coverage reads, #173 scramble drill, #175 route savvy, #186 mixed coverage reads.
- **Run blocks:** each block type is listed under Runs and Blocking, Blocks (TBD), with a recommendation (Rob 2026-12-09).
- **Blocking contact** (Rob 2026-12-09): Locked 2026-12-09; once built, Runs and Blocking and Protection point to the Game Day Bodies section [blocking-contact.md](blocking-contact.md) for how every block physically works.
- The zone read's end crash: a flat 40%, no rating (reported by Tweaks and fixes, F19, 2026-12-09: rule-like code with no ruling).
- Pass block power review (person-bible.md, 2026-12-09), Protection: **the full-slide back** on the backside end reads no pass block ratings (passplay.cpp:662-673); **the chip** is a fixed shove with no rating of the back or the end (protect.cpp:471-505, and the tight end's stay-in help shove); **a back's or tight end's footwork** never reaches his body (skill_params); **anchor is off** for a tackle against an edge rusher (drill.cpp:545). Each to define with the pickup that answers it.
- Hand fighting (person-bible.md, Locked 2026-12-09): **the squeezed fade's sideline conversion** (Passing Scheme), a drawn option where a fade squeezed to the sideline (room under about 1–2 yd) converts to a back-shoulder stop. It needs **the back-shoulder throw** (Passing and Catching) to go with it.
- 00-systems #174's old notes: the stretch-to-the-sticks toggle, the QB's sticks habit, half-field reads, batted balls (QB side).

### Measures

- None captured yet.

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Defense (each run scheme's fits, each rush's pickup), Ball Carrying and Tackling, Game Day Bodies (blocking contact), Person. Pointed to from: Defense, Situational Football, Sim Bridge.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-09: created as a stub (00-systems #197).
- 2026-12-10: reshaped to the bible layout (Rob).
