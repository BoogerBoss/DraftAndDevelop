# Final review: Every player a capsule (player-capsules.md, third revision 2026-12-09)

Rob's design session, 2026-12-09. A full reread.

**Verdict: ready to build**, with the open items below. Every item from reviews 1 and 2 is in, and the "reviews,
item by item" table checks out against the text.

## Checked and right
- **Part 8's groups cover every #184 sim item (1–159) exactly once.** They match the list's rulings: A the renames
  and sending sizes, B movement 10–17, C body contact, D carrying 114–135, E reach and the air, F reads, G coverage
  and routes, H the QB 77–113. Unreal 1–6 are in Part 6.
- **S1's table is a better reading than review 2.** Block engagement is `drill.cpp:663`, center to center and already
  the same for everyone. `passplay.cpp:3919` is the free rusher's sack reach, correctly put under contact.
- **The fall carrying the hit's momentum** (new, Rob 2026-12-09) fits the weight exception: mass is shared at contact
  by weight. How far a hit carries a man is assigned.
- Every number has a starting value and a bible.

## Open
1. **Tune only at the end** (Rob 2026-12-09).
   - Change Part 8 and "How it's checked": no `tools/tune` runs, rating-effect runs or slow tests between groups or
     capsule steps.
   - Each step keeps only its own tests (with the state hashes), so a broken build is caught as it happens.
   - Full tuning against the HANDOFF section 9 targets, the rating-effect tests, the slow tests and the full card run
     **once at the end.** Anything out of range is reported to Rob, with the group each moved number most likely
     comes from.
   - The season-sim speed check also moves to the end.
2. **Shared files with other sessions.** Three pieces of work touch the same code:
   - Sending height, arm length and shoulder width (#184 sim item 1) changes the bridge in mgmt/ (`sim_team.h`). The
     management session is doing its 115 #184 items there now, and Tweaks and fixes F1 (penalty proneness) is in the
     same file.
   - Tweaks and fixes F5 (punts, `kickplay`) and F6 (undrawn decisions, `routes.cpp`, `qbread.cpp`) touch code that
     groups D, G and H rebuild.
   - **Before step 1:** check what the Tweaks and fixes session has landed, and agree with the management session who
     edits `sim_team.h`. Report the split.
3. **Size.** About 17–25 sessions. The plan stops cleanly after any step, which is right. Note for Rob: if it stops
   partway, some #184 rulings stay unbuilt while their bible says Locked. The report per item number shows which.

## Small
- Part 2 quotes Rob ("never moved sideways or backwards ... always on his spot"). That was his description of
  today's problem, not a rule. Say "today:" before it so it isn't read as a ruling.
- The skill players' contact size grows from 0.33 m to 0.35 m. That's fine and measured; add it to the tuning report.

## Reporting back
Report per item (1–3 and the small notes), then build.
