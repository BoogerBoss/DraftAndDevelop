# Deep pass, areas 1–4: combined roadmap for the sim (2026-11-17)

Implementation-ready rules for the four foundation areas. Each file has exact numbers in the sim's coordinates,
decision rules, data tables with defaults, tuning targets, a build order and failure modes. All rules are
**untested in the sim**; estimates are marked in each file.

| # | File | Area |
|---|---|---|
| 10 | [deep-formations-alignment](10-deep-formations-alignment.md) | Coordinates and hash, personnel, 25 formations, legality, motion, defensive packages, personnel matching, secondary / LB alignment, tempo lock |
| 11 | [deep-fronts-run-engine](11-deep-fronts-run-engine.md) | Gaps and techniques, 9 fronts, gap assignment and run fits, one- / two-gap, the run-blocking engine, 10 run concepts as data |
| 12 | [deep-qb-reads](12-deep-qb-reads.md) | Pre-snap shell read, 22 routes, drops and timing, the read engine, 17 concepts, pocket movement and scrambles, 3rd-down logic |
| 13 | [deep-pa-protection-pressure](13-deep-pa-protection-pressure.md) | 12 protections, Mike ID, hot / sight, one-on-one rush, stunts and pass-off, 12 pressure packages, the play-action bite model |

## 1. What the deep pass found about today's sim
- **Runs:** yards per carry is already right (4.50). The problem is *where* yards are lost: box players take the
  nearest gap, the DL own no gap, nobody is unblocked by design, a DL who wins runs straight upfield away from the
  back, and the back takes the most open lane instead of reading a key. Stuffs 9.6 % (target 15–20 %).
- **Passing:** the QB throws to whoever clears a falling openness bar, so the short drag or flat wins exactly when
  the bar is lowest (Dagger / Mesh about 86–89 % complete for 2.5–4.2 air yards). His opening side is random, his
  drop is always 7 yards, time to throw is 2.20 s (real 2.81) and he never scrambles.
- **Protection:** today's line already plays a five-man "Jet" protection and hits real pressure (30.1 %), sacks
  (6.4 %) and time to pressure (2.60 s). **Keep those numbers at every step:** new pressure must come from
  counting problems (blitz, stunts, simulated pressure), not stronger rushers. Cover 0 leaves a rusher free on 67 %
  of snaps (target 35–55 %).
- **Field:** the sim assumes the ball is always in the middle of the field (`kSideline`, `kHash`, `kNumbers` are
  constants). A per-play `ball_y` (the hash) is a prerequisite for field / boundary logic.

## 2. Cross-area decisions (reconciled here)
1. **Gap centres:** A ±0.75, B ±2.3, C ±3.9, **D ±5.4** yd (area 2 owns them; area 4 assumed 5.5, use 5.4).
2. **Receivers:** concepts address receivers by **(side, number)**, #1/#2/#3 outside-in (area 1). The sim's slot
   names A / B / X / Y / RB stay as IDs; area 3's concept tables are written for today's 2x2 slots and map to
   (side, number) when formations change.
3. **Cover 3 rotated safety** rotates to about y ±4 (not −6) so he counts in the box (area 2 proposal; area 1 owns
   alignment).
4. **Quarters safeties' run read:** faster when #2 blocks or comes inside (0.45 + 0.3 × (1 − play recognition) s;
   area 2 → coverage code).
5. **Strength:** TE side; with no TE or two TEs, the field side once `ball_y` exists; until then the rulebook's
   current rule.
6. **Play-action:** area 4's bite model feeds area 3 through a `pa_set_time` hook and area 2's run fits (a bitten
   defender plays his run fit for the bite time, then resumes his drop).
7. **Motion:** area 1 emits a `MotionTell` (man / zone evidence); area 3's QB updates his shell belief from it.
8. **Designated first read (Rob, 2026-11-17):** every play carries a `firstRead` field: one receiver (by side and
   number) who starts the QB's progression, plus **overrides by defensive look** (shell open / closed / zero, man
   vs zone, leverage, pressure → hot). Chosen pre-snap from the QB's read of the defence (area 3 §2), so disguise
   or a weak pre-snap rating can start his eyes in the wrong place. Area 3's per-concept "Step 1" and side choice
   (12 §2.6, §6) are the starting point; this makes it explicit data per play, not only per concept, so two plays
   with the same concept can start the eyes differently. Shown in the play art.

## 3. Combined build order
Each step is small and testable on its own; the guardrails in §4 must hold after every step.

**Phase 0: measure first.** Log a cause for every stuff, 3rd downs by distance bucket, read-engine health (which
read step threw, how often the checkdown fired), pressure source (who came free and why).

**Phase A: inside today's formation (no new players)**
1. Assigned gaps for the existing even front with the existing inside zone, no blocking change (11 step 1).
2. Key-defender reads and the pre-snap shell read for the six existing concepts, with the **designated first read
   per play** and its overrides by look; old QB behind a flag (12 step 1).
3. Slide protection + Mike ID against today's four-man rush (13 step 1).
4. Covered / uncovered resolver and inside-zone combos with timed climb; the back's key read and patience (11).
4b. **Pullers in Phase A (Rob, 2026-11-17):** power, counter and trap with today's five linemen and one back (a
   guard or tackle wraps / kicks; kick-out vs log by the end man's fit). Moved up from Phase B step 11.
5. Drops and timing by concept; route conversions vs man / zone (12 steps 2–3).
6. Hot count, the Tex stunt with pass-off, the Mike creeper (13).

**Phase B: field and personnel**
7. `ball_y` (hash) and converting the field constants (10 §2).
8. TE + FB, 12 and 21 personnel against a base 4-3 aligned to TE strength, static legality checks (10 step 1).
9. TE / H run blocks; more fronts with strength and slants; outside zone with "reached"; duo; two-gap (11).
10. 11 personnel with nickel and the strength rules, trips checks, under centre and pistol (10).
11. Personnel matching (10); TE / FB versions of power and counter (H-back kick-out, fullback lead); draw (11).

**Phase C: the levers**
12. Motion with defensive answers and the QB's motion tell (10, 12).
13. Play-action: gun first, then under centre, boot / naked; the play-action deep crosser (13, 12).
14. The rest of the pressure menu; TE / chip / Max protections (13).
15. Pocket movement and scrambles; new pass concepts as data; sticks logic; split QB ratings (12).
16. Heavy / jumbo, empty / bunch / dime, shifts, tempo and the substitution lock (10).

**Later (UI, Rob 2026-11-17):** a pre-snap overlay of every blocker's assignment, the slide and the declared Mike, and
a control to re-declare the Mike (the QB override). Needs the protection model (13) to expose assignments before
the snap. Recorded in design 07.

## 4. Guardrails and targets (check after every step)
| Measure | Target | Today |
|---|---|---|
| Runs stuffed (≤ 0 yd) | 15–20 % (even ~16 %, under ~15 %, bear ~23 %, vs run blitz ~22 %) | 9.6 % |
| Yards per carry | about 4.3–4.6 overall; by front as in 11 | 4.50 |
| Yards before / after contact | about 1.5 / 2.9 | 2.67 before |
| Pressure / sacks / time to pressure (base four-man rush) | about 30 % / 6.5–7.5 % / about 2.6 s | 30.1 % / 6.4 % / 2.60 s |
| Time to throw | about 2.8 s | 2.20 s |
| aDOT | about 7.6 | — |
| Scrambles | about 5.5 % of dropbacks | 0 |
| Dagger / Mesh | completion well under 85 %, air yards per catch well above 4 | 86–89 %, 2.5–4.2 |
| 3rd-down conversion | 37–41 % overall; by distance 63 / 47 / 34 / 16 % | about 44 % |
| Cover 0: rusher free | 35–55 % | 67 % |
| Elite tackle vs average edge (drill) | 60–95 % | 95.7 % (already flagged) |
| Personnel / packages (once built) | nickel about 60 %, base about 27–30 %, dime about 10 %; 5+ DBs vs 11 about 96 % | — |

## 5. Biggest unknowns (estimates to tune)
Block-resolution numbers, combo and pull timings, looper timing, stunt rate, trips-check and lock / switch mixes,
big-nickel share, completion by depth under 20 yards, throwaway rate. Real tracking data for these isn't public;
the files give defaults and the logging in Phase 0 is how they get tuned.
