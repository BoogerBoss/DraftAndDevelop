# The Offense Bible (bible 1 of 00-systems #197)

Everything the offense lines up in, calls and runs.

**Files** (Rob 2026-12-09, 00-systems #197): every bible is one index file holding its sections; a section that
grows large gets its own file, linked from the index.

**Status: stub** (created 2026-12-09). Nothing here is ruled yet. A rule counts as settled only when it is reviewed
and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs and the
proposals are what's built, not what's ruled.

**Adding to this bible:** see "How things get into a bible" in 00-systems #197.

## Sections

- **Formations:** personnel groups, sets and splits.
- **Passing Scheme:** every route, concept, passing play and the QB under pressure. **Its own file: [routes-bible.md](routes-bible.md)** (built).
- **Passing and Catching:** the throw and the catch, and what makes each harder (was #182).
- **Runs and Blocking:** each run scheme's path, blocks and read; every block a receiver or back makes; each run scheme points to the Defense fits it attacks.
- **Protection:** how the line and backs set up to pass block; each rush's pickup is defined in Defense: Pass Rush, and this section points there.
- **Offensive Pre-snap:** motion, shifts, and the checks and alerts at the line.
- **Offensive Schemes:** each offensive system as a whole and what it asks of players.

## To define

Waiting items, each pointing to where it came from. Each moves into its section when that section is reviewed.

- Audit proposals/hidden-mechanics-audit-2026-12-08.md sections A1 (offense side), A2 (offense side), A5 (protection side), A6 (blocking side), A7, A8.
- Capsules: stepping over fallen linemen and the back's path past bodies (Runs and Blocking); pass blockers crossing fallen linemen (Protection); catching reach and a low pass hitting a body (Passing and Catching). proposals/player-capsules.md
- Capsule review M2 (the QB and bodies at his feet), M4 (sightlines), M5 (every defender under the ball's path), M6 (width while standing), M8 (leaning). proposals/player-capsules-review-2026-12-09.md
- Backlog (00-systems): #120 play-action concepts, #129 route conversions, #130 pre-snap reads, #131 drops and line sets, #134 cut blocks, #136 protection calls, #138 plays as data, #140 option offense, #170 boundary awareness, #171 receivers' coverage reads, #173 scramble drill, #175 route savvy, #186 mixed coverage reads.
- The zone read's end crash: a flat 40%, no rating (reported by Tweaks and fixes, F19, 2026-12-09: rule-like code with no ruling).
- Pass block power review (person-bible.md, 2026-12-09), Protection: **the full-slide back** on the backside end reads no pass block ratings (passplay.cpp:662-673); **the chip** is a fixed shove with no rating of the back or the end (protect.cpp:471-505, and the tight end's stay-in help shove); **a back's or tight end's footwork** never reaches his body (skill_params); **anchor is off** for a tackle against an edge rusher (drill.cpp:545). Each to define with the pickup that answers it.
- Hand fighting (person-bible.md, Locked 2026-12-09): **the squeezed fade's sideline conversion** (Passing Scheme), a drawn option where a fade squeezed to the sideline (room under about 1–2 yd) converts to a back-shoulder stop. It needs **the back-shoulder throw** (Passing and Catching) to go with it.
- 00-systems #174's old notes: the stretch-to-the-sticks toggle, the QB's sticks habit, half-field reads, batted balls (QB side).
