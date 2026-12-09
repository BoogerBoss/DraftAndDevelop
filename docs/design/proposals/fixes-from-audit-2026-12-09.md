# Fixes from the hidden mechanics audit (2026-12-09)

For the Tweaks and fixes session. Sent on Rob's word (2026-12-09, Q12: "send to tweaks and fixes session in a formal detailed write up").

Source: `docs/design/proposals/hidden-mechanics-audit-2026-12-08.md`, a line-by-line read of sim/, mgmt/, the Unreal source and commentary/. Line numbers are as of 2026-12-08; check them before editing.

**Rob's rule for conflicts (2026-12-09, Q9):**
- When the code disagrees with a rule that is **in a bible and approved (Locked)**, the bible wins and the code is fixed. Those are Part 1.
- Conflicts with rules that are not Locked in a bible are **not** in this write-up. They go to a bible for review first.

**Scope:**
- Do **not** change any mechanic beyond what each item says.
- Items already in `proposals/184-code-changes.md` are not repeated here. That list is still held for its own update.
- Keep `docs/rulebook.md` in step with every rule change (it describes what is built).
- Each item has an id (F1, F2…) so you can report back against it.

---

## Part 1: code that disagrees with a Locked bible rule (the bible wins)

### F1. Penalty proneness conversion
- **Where:** `mgmt/include/footballmgmt/sim_team.h:132`.
- **Today:** sends `100 − 5 × proneness`, so 10.5 → 47.5 and 20 → 0 (clamped to a zero floor).
- **Ruling:** person-bible.md, Penalty proneness, Locked 2026-11-30 (#91). Sent as 0–99 penalty discipline with **1 → 95, 10.5 → 75, 20 → 50**, about ×0.13 to ×2.4 the average flags.
- **Fix:** make the conversion pass through those three points. A straight line from 1 → 95 to 20 → 50 gives 10.5 → 72.5, so use a curve or two pieces that hit 75 at 10.5. The sim's own curve (`passplay.cpp:322`, `((100 − d)/25)^1.3`, capped at 4) then gives about ×0.12 at 95 and ×2.46 at 50, which matches the ruling. Leave it.
- **Test:** proneness 1 / 10.5 / 20 send 95 / 75 / 50. Average league flags stay near today's for an average roster.

### F2. The Room's game effect
- **Where:** `mgmt/src/room.cpp:630-635`.
- **Today:** Toxic −3 points, Electric +1.
- **Ruling:** person-bible.md, The room, Locked 2026-11-23 (#87 D). "Toxic costs about 6–8 points a game; Electric adds 2–3."
- **Fix:** set Toxic to about −7 and Electric to about +2.5, marked for tuning. If these points only reach placeholder results and not sim games, say so in your report. Then the ruling has no effect in sim games, which is its own gap.
- **Test:** a Toxic team's scoring margin drops about 6–8 points against the same team Calm, over many seeds.

### F3. Extreme break threshold
- **Where:** `data/locker/escalation.json` (the break tiers 9 / 13 / 22).
- **Ruling:** person-bible.md Part 11 (line ~2020): "Breaks: minor 9+, major 13+, extreme 20+", the threshold shifted by ego (×0.75–1.25).
- **Fix:** extreme 22 → 20. Check that the ego shift is applied as the bible says.

### F4. Group slider formula
- **Where:** `mgmt/src/staff_career.cpp:221` (`group_teaching_factor`).
- **Today:** `min(1, (10 + g)/25)`. Flat from 15 up, floor about 0.44 at 1.
- **Ruling:** person-bible.md, Group sliders, Locked 2026-11-18 (02 P9). "effective = teaching × (1 − (20 − group) ÷ 30). Never on game day."
- **Fix:** use the bible's formula: ×1.0 at 20, ×0.83 at 15, ×0.37 at 1. Confirm it is never applied on game day.

### F5. Punt hang has no rating of its own
- **Where:** `sim/include/footballsim/kickplay.h:27` (`KickerRatings::hang`), `kickplay.cpp:194`, and the bridge at `sim_team.h:379` (hang = mean of power and accuracy).
- **Ruling:** person-bible.md, Punt power, Locked 2026-11-23 (#89): "Distance (hang from power and accuracy together)". There is no hang rating. Punt power and punt accuracy are separate from kick power and kick accuracy.
- **Fix:** punts read the punter's **punt power and punt accuracy**, not the kicker's kick ratings, and hang comes from those two. Remove `hang` as a separate input, or compute it from them inside the sim.
- **Test:** a punter with high punt ratings and low kick ratings punts well. Kickoffs and field goals don't change with punt ratings.

### F6. Undrawn decisions (drawn decisions only)
- **Ruling:** person-bible.md, Pre-snap, Locked 2026-12-07: players only make decisions drawn into the play.
- **Today these happen without being drawn:**
  - the drag sit vs zone (`routes.cpp:177-182`);
  - the dig sit vs two-high (`routes.cpp:183-190`);
  - the Dagger and Mesh side flip at the line (`qbread.cpp:521-533`);
  - the match-call recheck at 1.2 s (`routes.cpp:98-102`).
  - (The sight conversion, `pressure.cpp:351-376`, is already 184 #57.)
- **Fix:** switch each off unless the play's drawing includes it as an option (a drawn branch). Where no play draws it yet, it stays off until the Passing Scheme Bible draws it. Don't delete the code: gate it behind the drawn option.
- **Test:** with no drawn option, the receiver runs the route as drawn every snap, and the concept keeps its drawn side.

### F7. Motor still treated as a tiring and momentum rating
- Already 184 #63 / #80. Listed only so it isn't missed: `energy.cpp:47, 62` and `momentum.cpp:213, 217` still lower hustle (motor).
- **No action here.** It goes with the 184 update.

---

## Part 2: bugs

### F8. Leaving a franchise 3D game early replays it from kickoff (Rob, Q7: "absolutely not")
- **Where:** `unreal/Football/Source/Football/FootballFrontDirector.cpp:57-64, 128-138`, which calls `mgmt/src/front.cpp:77-83`.
- **Today:** quitting cancels the match, and the sim replays it from kickoff at full length. What you played is thrown away, so quitting is a do-over.
- **Fix (Rob 2026-12-09):** **the sim finishes the game from where you left:**
  - the score, the clock, the possession, the spot, the down and distance;
  - the timeouts;
  - the energy, injuries and momentum so far.
  - The box score keeps everything you played.
- A new **3D Gameday Experience Bible** will rule the details. Build the resume now.
- **Test:**
  - quit at 14–7 midway through Q3: the final score starts from 14–7, and the stats include your plays;
  - repeated quits can't produce a better result than playing on.

### F9. The hot-seat story never names the coach
- **Where:** `mgmt/src/story.cpp:191`. Both branches pass an empty people list.
- **Effect:** `person_page.cpp:303`'s "On the hot seat" flag can never show.
- **Fix:** pass the head coach (and the GM where the story is about him).

### F10. The unrest flag can never show
- **Where:** `mgmt/src/person_page.cpp:259-260`.
- **Bug:** it checks for "Unhappy / Restless / Boiling over", but `pressure_word` returns "Settled / Frustrated / Close to speaking out".
- **Fix:** match the real words (or compare the level, not the word).

### F11. The morale "Why?" ignores fog
- **Where:** `mgmt/src/person_page.cpp:694-699`.
- **Bug:** it lists the true reason signs at ≥0.5 instead of `coach_estimate`, so a guarded player's hidden bad news still shows (05 #2–3).
- **Fix:** read the coach's estimate.

### F12. Traded friends never count as lost
- **Where:** `mgmt/src/relations.cpp:418-420`. The trade branch is empty.
- **Effect:** "lost a friend" and the friend_left talk come only from hurt cuts.
- **Fix:** handle trades like cuts: the friend-left reason and the talk trigger.

### F13. The captain's +3 re-fires
- **Where:** `mgmt/src/locker.cpp:152-160`.
- **Bug:** "Named captain" (+3) is added again at every re-form (league year and cut-down), even when the captain hasn't changed.
- **Fix:** add it only when he is newly named.

### F14. Homegrown-star culture goal counts only internationals
- **Where:** `mgmt/src/owner.cpp:387-395`. The test is `international && overall ≥ 85`.
- **Likely inverted.** Fix it to a player drafted or developed here at overall ≥ 85, whatever his country. Check the intent in the #15 proposal before changing.

### F15. Assistant "keep him" morale term is mis-centered
- **Where:** `mgmt/src/seat.cpp:1713-1726`.
- **Bug:** it uses `(score − 50)/50` while the staff morale score is centered on 0 (cuts −10..10), so the term is about −1 for everyone.
- **Fix:** center it on the real scale, for example `score / 10`, clamped ±1.

### F16. "FIRST DOWN" banner from the rounded gain
- **Where:** `FootballGameDirector.cpp:1791-1793`.
- **Bug:** it shows when the rounded gain is at least the distance, without the sim's spot or down. So 9.5 yards on 3rd and 10 shows it, and so does a gain wiped out by a penalty.
- **Fix:** read the sim's first-down event or the new down and distance.

### F17. Results and the flag whistle read from log text
- **Where:** `FootballGameDirector.cpp:965, 1567-1568, 1821-1830`.
- **Today:** GOOD / NO GOOD / MUFFED / TOUCHDOWN and the flag whistle come from matching words in the game log.
- **Fix:** read the sim's events or result fields instead. Any change to the log wording breaks these today.

### F18. Analytics playoff skip does nothing
- **Where:** `mgmt/src/analytics_ingest.cpp:506`. `if (b.playoff) continue;` is a no-op.
- **Ask Rob's design session** whether playoff games should count in season stats and WAR before changing it. Report what it does today.

### F19. Comment and code disagree (fix the comments; don't change behavior)

| Where | Comment says | Code does |
|---|---|---|
| `passplay.h:385-394` (drop times) | 0.45 / 0.95 / 1.35 s | 0.8 / 1.2 / 1.6 s gun, 1.0 / 1.5 / 1.95 under center |
| `passplay.cpp:611` (walked-up timed blitz) | 1.5 + 2a | 0.5 + 2a (`:622`) |
| `passplay.cpp:1052` (zone-read hold-off) | 0.4 s | 0.6 s |
| `qbread.cpp:875` (checkdown wait) | 1.1 / 1.5 / 1.9 s | 0.7 / 1.5 / 2.3 s |
| `contact.cpp:896` (forward-progress stall) | half a second | 0.75 s |
| `passplay.cpp:520-522` (auto package) | a big nickel stays over the tight end | Dime against 11 personnel |
| `passplay.cpp:706` (zone-read end crash) | a formula using shoots gaps | a flat 40% |
| `trades.cpp:593` (counter-offer) | adds "players he can spare" | adds only picks |
| `scoutjobs.cpp:227` (`scouts_funded`) | the header says a cheap owner funds fewer | ignores the team |
| `roster.cpp:492` | "the 48th spot goes to an OL" | nothing does that |
| `free_agency.cpp:743` (June 1 tender) | "when he would start" | every unsigned 80+ |

- Where the comment describes a rule Rob may want, **say so in the report rather than changing the code**. Today that means the auto package, the zone-read crash, the counter-offer, the 48th spot and the June 1 tender. Those go to a bible for review.

---

## Part 3: dead code (remove or report why it stays)
- `sim/src/throw_value_table.inc`: included nowhere.
- `routes_to_sticks` (`routes.cpp:35`): never called. Kept for the #174 sticks toggle? Say which.
- `fg_make` (game.cpp) and `Rules::extra_point_make`: unused. Field goals and extra points don't read them.
- `hit_ticks` (`contact.cpp:1014`): hashed, never used.
- `healthy_at` (`draft.cpp`): unused.
- `make_assignments` weighting (`scouting.cpp:44-87`): `build_boards` passes an empty list.
- The pool peak line (`staff_life.cpp:94`): a no-op.
- `role_scale`'s `(p.teamId == team ? 0 : 0)` (`trades.cpp:67`): a dead term.
- `trades_this_draft` (`draft.cpp:476`) is a file-static counter. Check that a save and load mid-draft doesn't reset the draft's trade cap.

---

## What is not in this write-up (going to bibles for review first, Rob 2026-12-09)
These are not settled. Leave them as they are:
- every other number in the audit;
- the stand-ins and defaults;
- the conflicts with docs that aren't Locked in a bible (natural share, body tails, PPE 60%, comp-pick cancellation, exclusive tag basis, the June 1 tender, the auto post-game meeting, captains, loafing odds);
- the AI's Q2 hurry-up when ahead (to the Situational Football Bible);
- rib injuries and contact shyness.

## Reporting back
Report per item: done, or not done with the reason. Add any rulebook.md lines changed. Rob's design session (Proposal) will close each item.
