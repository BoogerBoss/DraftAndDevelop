# #47 Situational football and trick plays — proposal

_Status: **approved 2026-11-29** (Rob; Q7: "Yes, include motion"). Group 10c. Every number is a placeholder to tune. The sim builds the
on-field side on its own timeline; this sets what management and the coaches need._

## What exists today
- **Management data already has packages** (`schemes.json`): offence base, 12, third down, short yardage, goal line;
  defence base, nickel, dime, goal line, short yardage, with play lists (QB Sneak, QB Power, Iso, Duo, TE Leak, Bear
  and Tite fronts). **A Jet Sweep is listed, but the sim's run book has none.**
- **The sim** (rulebook §27, §30) plays base, nickel, dime and big nickel, tags every snap's roles, and has the
  goal-line back role. **Not built:** the gadget (no jet sweeps, reverses or end-arounds); goal-line and short-yardage
  defences; a coverage call that knows the package (a dime calls the same mix as a nickel); the defence's
  small-ball / big-on-big dial.
- **#95 (approved):** every coach has a **Trick plays** tendency (loves gadgets ↔ never), read by the play-caller and
  head coach "once #47 adds trick plays to the sim".
- **04 A3:** the defence's package mix per situation, set by the coordinator's dials ("match big with big" vs
  "small ball", dime lean).
- **Roles (#26):** the WR **Gadget** role and the **Goal-line back** exist, with their own grades.

## The idea
Football changes near the goal line, on 3rd-and-1 and when a coach wants a surprise. Each of those gets its own
package, its own players and its own calls, chosen by the coordinators' tendencies and your game plan. Trick plays
work because they're rare: the more you show one, the less it works.

## The design
1. **Short-yardage and goal-line packages, both sides:**
   - **Offence:** short yardage (21 / 22: fullback, two tight ends) and goal line (22 / 23, and **jumbo**: a sixth
     lineman reporting as eligible). The goal-line back and the jumbo lineman are depth-chart slots (#12).
   - **Defence:** short yardage (the Tite and Bear fronts, an extra lineman, base backers) and goal line (6-2 or
     5-3: three or four big bodies inside, no nickel). Depth-chart slots for the extra linemen.
   - **When:** offence on 3rd or 4th and 1–2 and inside the 3; the defence matches by its dial (point 3).
2. **The coverage call knows the package:** each package has its own coverage mix (data). Dime leans to man and
   two-high on passing downs; goal line plays man and zero pressure; short yardage plays single-high with eight in
   the box.
3. **The coordinators' leans come from Run ↔ pass, split in two** (no new ratings; Rob 2026-11-29: as one tendency a
   coach couldn't lean run on offence and pass on defence, so #95's **Run ↔ pass** becomes **Offence run ↔ pass** and
   **Defence run ↔ pass**, each rolled on its own):
   - **Offence, small ball ↔ big on big** on short yardage reads the play-caller's **Offence run ↔ pass**: a run-first
     caller goes heavy and runs at them; a pass-first caller spreads out and throws or quick-hits.
   - **Defence, match big ↔ stay small** reads the defensive coordinator's **Defence run ↔ pass** ("built to stop the run,
     more in the box ↔ built to stop the pass"): a stop-the-run coordinator meets heavy sets with base or goal line; a
     stop-the-pass one stays in nickel and trusts speed (04 A3).
   - You can override either lean in the game plan when you hold the duty.
4. **Trick plays (the gadget):**
   - **The v1 list:** jet sweep, reverse, end-around, halfback pass, receiver pass, flea flicker, QB throwback. Fake
     punts, fake field goals and trick onside kicks belong to #48.
   - **Who:** the **Gadget** role (speed, acceleration, agility, ball security; a receiver pass also reads his
     throwing); the halfback or receiver who throws uses his arm strength and accuracy (#57's off-position ceiling).
   - **When:** the play-caller's **Trick plays** tendency (#95) sets the chance a trick is called when its situation
     fits (field position, score, defence's look), from about never to a few a game.
   - **Surprise:** a trick works best unseen. Each one shown on film this season loses some effect against teams who
     have scouted it (the opponent report, 04 P7's tendency reads); its effect recovers over the off-season.
   - **No install** (Rob 2026-11-29): every trick on the list is always available; the tendency and the game plan
     decide whether it's called.
4b. **Pre-snap motion** (Rob 2026-11-29):
   - **Today:** a short motion by the slot on half of dropbacks from 10 and 11 personnel; it only tells the QB man
     or zone. No running-start motion, and no defender adjusts to it.
   - **Motion types:** short motion, **jet** (full speed across at the snap: the jet sweep's base, and a fake of it on
     other plays), **orbit** (behind the QB), and **shifts** (several players reset before the snap).
   - **What it does:** it shows man or zone (as now), shifts the defence's leverage and can catch it misaligned (a
     missed check, by the defenders' pre-snap and play recognition ratings), and a jet fake holds linebackers and the
     backside end.
   - **How often:** set by the scheme (motion-heavy schemes use it most) and the play-caller's **Tempo** (a hurry-up
     offence motions less); the game plan can raise or lower it.
5. **Your controls:** in the game plan, overrides for the two leans, which trick plays are allowed and a trick-play limit
   ("none this week"), plus the package depth-chart slots. Delegated, your coordinators set them from their
   tendencies.
6. **What you see:** package snaps and success rates by situation in the game report and analytics (#14); trick plays
   with result and how often they've been shown ("shown 3 times this season: the defence is waiting for it").
7. **The sim's list** (for the sim session's timeline, not built here): jet, orbit and shift motion with defenders
   adjusting and missed checks; the jumbo package and eligible lineman;
   goal-line and short-yardage defences; coverage mixes by package; the jet sweep, reverse, end-around, halfback
   pass, receiver pass, flea flicker and QB throwback; reading both dials and the Trick plays tendency; the surprise
   factor.

## AI teams
The same: their coordinators' tendencies pick packages, dials and tricks; they show tricks, and scout
yours.

## Soak checks
- Package use near real rates (short yardage and goal line together about 8–12 % of offensive snaps).
- Trick plays (jet sweeps aside, which are an ordinary play in some schemes): about one every 2–3 games a team on
  average, wide by coach; success better than a normal play when unseen, worse once shown repeatedly.
- 3rd and 1 conversion and goal-line touchdown rates in real ranges.

## Interactions
#95 coach tendencies · #12 depth chart · #26 roles · #14 analytics · 04 A3 matching · 04 P7
tendency reads · #48 special-teams fakes · #57 off-position arm ceiling · the sim (rulebook §27, §30).

## Not in scope
Special-teams fakes and trick onside kicks (#48). Hook-and-lateral and other end-of-game plays (the sim's late-game
list). Building the sim's plays.

## Questions for Rob
- **Q1** yes: short-yardage and goal-line packages both sides, jumbo included.
- **Q2** yes: coverage mixes by package.
- **Q3** yes, with **Run ↔ pass split** into Offence run ↔ pass and Defence run ↔ pass (#95).
- **Q4** yes: the v1 trick list; special-teams fakes go to #48.
- **Q5** yes: tricks lose effect once shown, recovering over the off-season.
- **Q6 no:** no install for trick plays.
- **Q7** yes: pre-snap motion (jet, orbit, shifts; defenders adjusting and sometimes misaligned), set by scheme and tempo.
