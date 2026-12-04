# #112 Unique coverage actions — proposal

_Status: **approved 2026-11-30** (Rob: "Approve and commit"); body updated to the answers 2026-12-03 (proposal review). Group 11b. Every number is a placeholder to tune. Mostly the sim's
coverage engine; no new ratings. Step 0 research: `docs/research/fakes-disguise-coverage-actions.md` Part B (32
actions)._

## What exists today
- **Built in the sim's coverages** (rulebook): Cover 2 palms and trap, the Tampa Mike's middle carry, the robber,
  brackets, seam carries, the flat defender's sink and squat, the Cover 2 corner's hinge, fire-zone seam-flat drops,
  press-bail, trail technique, the quarters safety's run-pass key, cloud rotations.
- **Not built:** collisions and re-routes; stack and bunch rules in man (banjo, in-out, levels, switch, pick rules);
  Cover 1 hand-offs (lurk, rat, hole, passing a crosser); motion rules (lock, bump, spin); match-quarters checks
  (MOD, MEG, the Cover 7 family, the poach); cut calls; mesh under-over; push and wheel rules; the QB spy; peel and
  hug on the back; the scramble-drill plaster; red-zone match tightening. The rulebook lists "switch or banjo calls
  against crossers" as not built.
- **#98 (approved):** the fooling model, and the offence's rubs and picks that these rules answer.

## The idea
Each coverage carries **named rules**, the way real defences teach them: what triggers the rule, who does what, and
the skill that makes it work. The defensive play-caller picks coverages and tags (#97); the players execute the rules
with ratings they already have. A rule a pair must talk through (a banjo, a switch, passing a crosser) can break down
through two rolls the sim already has, not a new one: a **lapse** (concentration) makes him late, a **bust** (scheme
discipline) makes him wrong (point 4).

## The design
1. **Rules as data, per coverage:** each rule names its trigger (a release, a stack, motion, a crosser), the roles,
   the action, and the ratings it reads (most: play recognition, man or zone coverage, strength for collisions,
   speed for carries). The sim reads them like today's palms and seam-carry rules.
2. **The new rules, by how often they come up:**
   | Priority | Rule | What it does |
   |---|---|---|
   | 1 | **Motion rules: lock, bump, spin** | man defenders follow motion; zone defenders slide a spot; safeties rotate. Motion is on most real plays |
   | 1 | **Collisions and re-routes** | a hook or curl defender gets hands on a seam or a crosser inside 5 yards to break its timing (strength, play recognition) |
   | 1 | **Stack and bunch rules in man** | banjo, in-out and level (front-back) calls so a stack or bunch doesn't pick anyone; switch and under-over against rubs |
   | 2 | **Cover 1 hand-offs** | the robber, lurk, rat and hole defenders; a man defender passes his crosser to the lurk and takes the next man ("rat in the hole") |
   | 2 | **Match-quarters checks** | MOD (corner on #1 if vertical, passes quick routes to the apex), MEG (corner locks #1 everywhere), the Cover 7 family by formation, the backside safety's poach on trips |
   | 2 | **Cut, wall and push rules** | cut a crosser at a landmark to the next defender; the hook-curl walls #2; the hook pushes the flat defender on a back's flare, the curl-flat carries the wheel |
   | 3 | **The QB spy** | a defender mirrors the QB at 5–8 yards (a game-plan tag against running QBs) |
   | 3 | **Peel and hug** | the rusher or end man covers the back if he releases, rushes if he stays in |
   | 3 | **Plaster** | once the QB scrambles, everyone mans the nearest receiver (needs the sim's scramble drill) |
   | 3 | **Red-zone match** | inside the 10, zones tighten to match and man, with the end line as deep help |
   | 3 | **Mesh under-over** | against mesh, corners go over, linebackers and safeties under |
2b. **Break and drive: a fundamental for every zone defender** (Rob 2026-11-29), not a coverage's rule:
   - **The break:** when the QB's throw commits into his area, the zone defender breaks on it. **Anticipation** sets
     how early (reading the QB's eyes and arm); an early breaker is the one #98's pump fakes and look-offs beat. Today
     the sim has this only for a QB's blind throws and the contest at the catch point.
   - **The drive:** he closes to the catch point (speed, acceleration) and arrives as the ball does, or late.
   - **The finish, by the situation and his tendencies:**
     - **play the ball:** knock it away or pick it (pass breakups, interceptions; the **ball hawk** tendency leans
       here);
     - **hit the receiver at the catch** to knock it loose (**hit power** against the receiver's **catch in traffic**;
       the **hit or wrap** tendency leans here); a big hit also counts for #90's momentum and is a contact for #93's
       injuries;
     - **wrap him up** short of the sticks and stop the yards after the catch (tackling).
   - Man defenders already play the catch point from trail or under-cut; this gives every zone defender the same
     finish.
3. **Who chooses:** the defensive play-caller's coverages and **tags** (bracket the star, spy the QB, MEG on their
   best receiver), set in the game plan and changed in the game by #97's read; you set them when you call the
   defence.
4. **When a rule breaks down** (Rob Q4, revised): a pair rule (a banjo, a switch, a Cover 1 hand-off, a cut call)
   goes wrong through two existing rolls, either player, no new one:
   - a **lapse** (concentration) makes him **late**: he takes the right man a step behind;
   - a **bust** (scheme discipline, **under 75**) makes him **wrong**: both take the same man and the other runs free.
     **Scaled (Rob 2026-12-03):** no bust at 75 and above; below 75 the chance rises the further he falls (a 70 busts
     now and then, a 50 often). The curve is the sim's to tune.
   - a missed pre-snap call (pre-snap) still lines a defender up wrong before the play starts.
   A collision that misses leaves the defender trailing; a cut too early leaves the crosser open.
5. **What you see:** commentary and replays name it ("they banjoed the bunch", "the lurk jumped the crosser", #110);
   the game report shows coverage busts and who was responsible; analytics (#14) shows each defender's coverage by
   rule.

6. **When you control a defender in 3D** (rulebook §38; Rob asked 2026-11-30):
   - **The other ten** run every rule and roll exactly as in a simmed game; the sim decides, 3D shows it.
   - **Your defender on autopilot** (before you take him) runs his rules and rolls like any AI defender.
   - **Once you take him,** no lapse or bust is rolled on him: your choices are his communication. Take the wrong
     man in a banjo and that's your bust; your AI partner still plays his half of the rule (and can lapse or bust
     on his own ratings) and doesn't cover for you, as §38 already does with a job left undone.
   - **Your job shown** (Rob Q7): before the snap a short line names your rule ("Banjo: take the outside
     breaker", "Lurk: jump the crosser"), with a marker on your man or landmark, so you know what to do.
   - **Break and drive by hand** (Rob Q8, 2026-11-30): your break is your stick. With the ball in the air the
     buttons are **Y go for the pick** (as now), **X swat** (moved from A; X still dives when no ball is in the air)
     and **A hit the receiver**, rolling point 2b's hit (hit power against catch in traffic) as the ball arrives.
   - **A missed hit:** in normal reach he stays on his feet and gathers at half pace, as after any whiffed tackle
     (§38); only a hit pressed from well out of reach (a lunge, past normal reach up to the dive's 2 m) misses onto
     the ground.

## AI teams
The same rules; their coordinators' coverages and tags by scheme and the game.

## Soak checks
- Stacks, bunches and rubs no longer beat man coverage for free; they still win sometimes (busts at real rates).
- Crossers against Cover 1 are handed off; their completion rate falls toward real levels.
- Motion moves the coverage on most snaps; man defenders travel with it.
- No rule dominates; the coverage mix stays near the research (zone ~72–76 %, man ~24 %).

## Interactions
The sim's coverage engine (rulebook) · #98 fakes and the offence's rubs and picks · #97 the play-caller's coverages
and tags · #47 motion and packages · #110 commentary · #14 analytics.

## Not in scope
New coverages beyond the sim's families. New ratings.

## Rob's answers (2026-11-30)
- **Yes:** Q1, Q2, Q3, Q5.
- **Q4** yes, revised: a pair rule (banjo, switch, a Cover 1 hand-off, a cut call) goes wrong through two existing
  rolls, no new one: a **lapse** (concentration) makes him late (he takes the right man a step behind); a **bust**
  (scheme discipline, under 75) makes him wrong (both take the same man, the other runs free). A missed pre-snap
  call (pre-snap) still lines a defender up wrong before it starts.
- **Q7** yes. **Q8** revised: with the ball in the air, X swats and A hits the receiver (Y still picks); a missed
  hit leaves him on his feet unless he lunged from well out of reach (point 6).
- **Q6** (for #98) yes: look-offs read the defender's play recognition (written into #98 point 2).

## Questions for Rob
- **Q1.** Named rules as data per coverage, read by the sim with existing ratings? _Recommend yes._
- **Q2.** The priority order: motion rules, collisions and stack and bunch rules first; Cover 1 hand-offs,
  match-quarters checks and cut, wall and push next; spy, peel and hug, plaster, red-zone match and mesh under-over
  last? _Recommend yes._
- **Q3.** Coverage tags (bracket, spy, MEG) in the game plan, changed in game by the play-caller? _Recommend yes._
- **Q4.** A missed communication rule is the sim's existing lapse roll, with no new bust rule? _Recommend yes._
- **Q5.** Break and drive for every zone defender: break by anticipation, close to the catch, then play the ball,
  hit the receiver (hit power vs catch in traffic) or wrap up, leaned by ball hawk and hit or wrap? _Recommend yes._
- **Q7.** In 3D, show your defender's rule before the snap (a short line and a marker on your man or landmark)?
  _Recommend yes._
- **Q8.** In 3D, a hit at the catch on X (in reach as the ball arrives), rolled as point 2b's hit? _Recommend yes._
