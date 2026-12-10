# Second review: Every player a capsule (player-capsules.md, revised 2026-12-09)

Rob's design session, 2026-12-09. A full reread of the revised proposal, with **Rob's rulings** on every point.

The revision takes in every item from the first review (R1–R3, F1–F4, M1–M9), and the "Words used here" section
makes pile, body and body stack clear. This review has three must-fixes (S1–S3), four should-fixes (S4–S7) and small
notes.

**Same rule as before:** where something needs a number, timing, definition or rating, assign it to its bible as "to
define". Don't chase the number now.

---

## Must fix

### S1. Size gives no blocking advantage (Rob 2026-12-09)
- **The problem:** block engagement starts at the two circles' edges plus 0.6 m (`passplay.cpp:3919`:
  `dist < r.radius + q.radius + 0.6`). Part 1's width step makes linemen's circles ×1.1, so linemen would engage
  earlier. That is first hands by body size.
- **Rob's ruling:** no advantage from arm length, height or width in blocking.
  - A 6'2" defender with 99 block shedding is still good against a 6'7" blocker with 80.
  - Blocking, shedding and rushing are decided by their ratings.
  - **Weight is the exception:** mass at contact stays, as the strength ruling has it (Person Bible, Locked
    2026-12-07: engagements are physics, momentum first, then the push). Rob: mass is obvious and causal; arm length
    and height are only correlated, and too fine to explain.
- **Fix:**
  - Width may change **space only**: how big a hole is, how much of a lane he fills, what he crosses.
  - It never changes **when a block engages or who wins it.** Measure engagement from one fixed radius for everyone.
  - Check every other place that adds the two radii for a contact decision (tackles, jams, bumps, the pocket).
    Report which use the real width for space and which the fixed one for contact.
- **Assign to:** Offense: Runs and Blocking; Defense: Pass Rush; Ball Carrying and Tackling.

### S2. Don't build two reaches twice (Rob agreed)
The #184 code list already owns:
- **tackling reach:** 184 item 9 ("the tackle attempt's reach (0.9 m)");
- **stiff-arm reach:** 184 item 132 ("1.6 m + arm length over his position's average").

Only **the stretch for the line** is new to this proposal.
- Fix Part 7's "Built by" column and step 5 of the Order to match.
- **Build the dive's hand reach from item 9's tackle reach**, not a new one.

### S3. The whole #184 list is released into this work (Rob 2026-12-09)
- **Rob's ruling:** release every code change in `proposals/184-code-changes.md`. The sim and Unreal items are rolled
  into this proposal's implementation; the management items go to the management session.
- **What that means:**
  - Add the 184 list to the build plan as its own steps alongside the capsule steps. That includes height, arm length
    and the reaches (items 1–4, 9, 132).
  - **Sim and Unreal items only** (Rob 2026-12-09: the management items are split off to the management session).
    The list is grouped by owning code, each item naming its ruling. Take the "Sim" and "Unreal" sections and report
    per item by its number.
  - Where a 184 item and a capsule step touch the same code, build it once and say which step did it.
  - The rulebook stays in step with every rule change.
- **New #184 rulings** made after today keep collecting in the 184 list as before. Rob releases them when he says.

---

## Should fix

### S4. Down by contact: a trip isn't a fall
Part 3 says a carrier who trips over a defender on the ground "has been touched by a defender and is down." He's down
only if he then goes to the ground. **A trip that stays a stumble is not down.** Fix the wording, and keep today's
rule until Rules of the Game rules it.

### S5. Out of bounds means touching, not the shadow
- Part 2 says "any part past the line before he's down puts him out." A falling body's shadow can pass the sideline
  while he's still in the air.
- **He's out only when a part of him touches the ground out of bounds**: the part of the capsule that is on the turf.
- **Fix:** check only the body that has landed, not the falling shadow. Keep the rest assigned to **Rules of the
  Game**.

### S6. The user's dive
Part 4 gives every dive an aim error set by the odds. **The human's dive (rulebook 38) is aimed by the user.**
- Starting rule: the user's aim plus the same error as the AI. Say so in the rulebook.
- **Assign to Ball Carrying and Tackling and 3D Gameday Experience:** whether the user's dive carries the error.

### S7. A sliding body hitting players in its path
Part 2 moves the fall slide into the game, but doesn't say what a sliding body does to a standing player it slides
into. Real football has roll-ups and bodies falling into the pile.
- Starting rule: a standing player is bumped like any contact. No trip, no injury.
- **Assign to Ball Carrying and Tackling** (and injuries to **Game Day Bodies**).

---

## Small notes (Rob's rulings)

- **A body stack can't be hurdled** (Rob agreed 2026-12-09, starting rule). It stays a wall. Whether a stack can ever
  be hurdled, with jumping setting the clearance, goes to **Ball Carrying and Tackling**.
- **The dive's tuning** (Rob agreed): taking out the old extra miss chance and adding geometry changes dive numbers
  both ways. Cuts will beat more dives, and straight runners will be hit as before. Report dive hit rates **split by
  whether the carrier cut**.
- **Out of bounds by the slide** (Rob agreed): a carrier down in bounds who then slides out stays down in bounds. Say
  it in Part 2.
- **"Loose balls (mostly luck)"** stays as written (Rob's own wording).
- **The width step's starting numbers** (×1.1 / ×0.95) are fine as starting values, for space only (S1).

---

## What's good
- "Words used here" settles the pile question cleanly, and "a player still falling or getting up is an ordinary
  player" closes a gap the first review missed.
- The dive by geometry is right: the extra miss chance goes so the diver isn't penalized twice. A carrier who cuts
  mid-flight making him miss is exactly the case to test.
- Width while standing is its own measured step, so its effect on runs and passes can be seen alone.
- The review-by-item table at the end makes the revision easy to check. Keep it in future revisions.
- The speed check and the state hashes are in every step.

## Reporting back
Report per item (S1–S7, the small notes, and each #184 item by number): fixed or built, assigned to which bible, or
not done with the reason.
