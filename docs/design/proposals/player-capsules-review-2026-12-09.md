# Review: Every player a capsule (player-capsules.md)

Rob's design session, 2026-12-09. Rob's feedback first, then the review's gaps and notes.

**The rule for everything below:** where something needs a number, a timing, a definition or a rating, **assign it to
its bible as "to define"** (00-systems #197) and build with a plain starting value. Don't try to find the perfect
number now. The bible review sets it.

The approach is approved in spirit:
- one capsule with a tilt;
- the picture follows the game;
- the arm length table;
- the "Sent to the bibles" table (copy it in future proposals);
- the checks and the build order that can stop after any step.

---

## Rob's feedback

### R1. A "pile" is the scrum; fallen bodies need another name (Part 3)
**"Pile" keeps its football meaning: the scrum** around a held carrier, upright or leaning bodies engaged with him or
with each other (tackle pairs, blocks, the push). It moves. Leg drive's **pile push** (Person Bible, Locked 2026-12-08)
governs it, with today's engagement rules. Nothing in this work turns a pile into a wall.

**Bodies lying on top of each other need a different name.** Proposed: **a body stack**, two or more flat capsules on
the ground, engaged with no one, stacked above a runner's knee. Use that name everywhere the proposal says "pile" for
fallen bodies (Part 3, the "Sent to the bibles" table, the tests). A body stack is the wall to runners, as written.
- **Tell them apart** by tilt and engagement: engaged and not flat is the pile (scrum); flat and engaged with no one is
  a body or a body stack.
- **Assign to Ball Carrying and Tackling:**
  - what happens when a moving pile meets a body stack (does it stop, slow or ride over?);
  - when a falling body joins a body stack, and when a pile collapses into one.

### R2. The hurdle: no stumble, a tackling cost (Part 3)
- **No stumble or clip chance on a hurdle.** Remove "may trip" and any fall from the hurdle.
- **The cost:** while he's in the air he's **much easier to tackle**. A tackle attempt on an airborne hurdler is far
  more likely to succeed.
- **Replace "his elusiveness suffers."** Elusiveness isn't a rating.
- **Assign to Ball Carrying and Tackling:**
  - how much easier;
  - how long he's in the air;
  - whether his jumping sets the clearance and the air time.

### R3. The dive is decided by geometry, not at launch (Part 4)
Today's plan still decides the dive at launch ("a dive the odds say lands flies to the carrier's legs"). Change it:
- at launch, the odds set only **the aim** (his error);
- during the flight, the **real geometry** decides. A carrier who cuts, stops or speeds up mid-dive makes him miss;
  one who runs into the path is hit.
- **Assign to Ball Carrying and Tackling:**
  - the aim error by rating;
  - the flight speed from his speed at launch;
  - the 15° turn limit.

---

## Fixes

### F1. Ratings that don't exist
- The trip chance names **agility**. There is no agility rating. Use the real ratings or leave it to the bible.
  Change of direction and balance are the likely ones.
- **Elusiveness**: see R2.
- **Assign the trip chance's ratings to Ball Carrying and Tackling.**

### F2. Absolute rules
- "Can't pass through or move it" is fine **only for a body stack**, never a pile (R1).
- Check the rest of the text for other "never / always" wording. On-field behavior is tendencies, not absolutes.

### F3. New body sizes are Not set
Shoulder width, thickness lying down and step height are new derived sizes. Use the starting values in the build,
but mark them **Not set, to rule in the Person Bible**.

### F4. Overlap with the #184 code list
"Send height, arm length and shoulder width (today only weight)" duplicates `proposals/184-code-changes.md` item 1
(height and arm length). Build it once:
- this proposal adds shoulder width;
- the 184 item owns height and arm length.

Say in your report which you built.

---

## Missing

### M1. Out of bounds and the end line
A flat body makes "any part touching out of bounds" real: a falling carrier's head or shoulder past the sideline, or
a body past the end line.
- **Assign to Rules of the Game:** which parts count, and when the ball is spotted at the sideline.

### M2. The QB and the bodies at his feet
Fallen linemen in the pocket are where QBs really trip: stepping up, or tangled with his own lineman.
- Add the QB to Part 3: he crosses bodies like anyone else.
- **Assign to Offense: Protection, and the Person Bible's pocket presence:** whether pocket presence helps him avoid
  them, and what a trip costs (a sack by his own man's feet).

### M3. The QB slide
A feet-first slide is a lying capsule giving himself up.
- Build the shape.
- **Assign to Ball Carrying and Tackling:**
  - when he slides;
  - which rating owns it (open in the Person Bible: seeks contact or aggression).
- **Assign to Rules of the Game:** where he's down.

### M4. Sightlines
The Person Bible's height entry says height sets "how well he sees over the line and is seen past it." Capsules with
real tops can make that geometry: a short QB losing lanes behind tall linemen, a defender hidden behind one.
- **Assign to Offense: Passing and Catching.**
- Note it as a later step. Don't build it in this work.

### M5. Every defender under the ball's path
Only the line's batted-ball lane checks height today. With real tops and arm reach, any defender the ball passes over
could get a hand up to it. That is the reason touch throws over linebackers exist.
- **Assign to Offense: Passing and Catching and Defense: Coverage:** the hands-up chance and the tip.
- Later step.

### M6. Width while standing
Shoulder width is computed and then left unused while standing, though standing is where width matters most: hole
size, gap fits, a big tackle filling more of a lane than a nickel corner.
- At least size the upright circle by position group in this work.
- **Assign the per-player size to the Person Bible and Offense: Runs and Blocking.**

### M7. Loose balls meeting bodies
A bouncing fumble, a tipped pass or a low throw hitting a body on the ground or a body stack. The proposal lists the low
throw only.
- **Assign to Ball Carrying and Tackling** (fumbles) and **Offense: Passing and Catching** (passes).

### M8. Leaning
Pad level and the low man winning are left for later. The tilt already supports it.
- Move it from "Not in this" to a named item: **assign to Ball Carrying and Tackling and Offense: Runs and Blocking.**

### M9. Performance
Management simulates thousands of games a season (leaguesim, fast mode). Capsule tests for 22 players every tick need
a cost check there, not only in `tools/tune`.
- Report the season-sim time before and after.

---

## Notes

- **Fixed times:** the 1.5 s get-up and the 0.5 s dive flight are the same for everyone. Keep them as starting values.
  **Assign to their bibles** with a note that they should scale with the player:
  - get-up: quickness and fatigue (**Game Day Bodies**);
  - dive flight: his speed at launch (**Ball Carrying and Tackling**).
- **Trip chance at full speed:** fine as a starting shape. Its ratings go to the bible (F1).
- **Down by contact after a trip:** correctly sent to Rules of the Game. Keep today's rule until then.
- **Determinism:** good. Keep the state hashes in every step's tests.

## Reporting back
Report per item (R1–R3, F1–F4, M1–M9): built, assigned to which bible, or not done with the reason.
