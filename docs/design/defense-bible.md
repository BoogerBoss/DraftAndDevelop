# The Defense Bible (bible 2; [index](bibles-index.md))

Everything the defense lines up in, calls and plays.

**Status: stub** (created 2026-12-09). Nothing here is ruled yet. A rule counts as settled only when it is reviewed
and approved here and marked **Locked (date)** (Rob 2026-12-09, #188). Until then the code, the topic docs and the
proposals are what's built, not what's ruled. **Reshaped to the bible layout 2026-12-10.**

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). A branch that grows large gets its own file, linked from its line below.

## Branches

- **Formations:** fronts, alignments (techniques) and the box count. *Stub.*
- **Coverage:** every coverage's jobs and landmarks, the defender's techniques (press, off, bail, squat), and playing the ball. *Stub.*
- **Pass Rush:** every rush, blitz, stunt and move, **each defined together with the pickup that answers it** (Rob 2026-12-05, kept 2026-12-09). *Stub.*
- **Run Defense:** gap fits, force and alley, spilling or boxing the run (moved from Runs and Blocking 2026-12-09). *Stub.*
- **Defensive Pre-snap:** disguise, checks against motion, the defensive calls. *Stub.*
- **Defensive Schemes:** each defensive system as a whole and what it asks of players. *Stub.*
- **Line Techniques and the Rush Plan** (G11, Rob 2026-12-10): penetrate, two-gap, set the edge, mush rush as drawn calls, then how a rusher picks and chains his moves (now branches; their Define lines below). *Stub.*
- **Playbooks** (G10, Rob 2026-12-10): every defensive call as an entry (#139 defensive playbooks). *Stub.*

## Define

Three lists (bibles-index.md): **Terms** (football words to define; each goes into the [glossary](glossary.md)), **Rules** (behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Each line: what it is, where it came from, the date. Items captured before 2026-12-10 sit under Rules until their branch's review sorts them.

### Terms

- None captured yet.

### Rules

- Audit proposals/hidden-mechanics-audit-2026-12-08.md sections A1 (defense side), A2 (defense side), A3, A4, A5 (rush side), A6 (run fits).
- Capsules: rushers crossing or tripping over fallen linemen; the batted-ball lane (Pass Rush); run defenders filling over or around body stacks (Run Defense); breakup reach (Coverage). proposals/player-capsules.md
- Capsule review M5 (any defender under the ball's path; Coverage). proposals/player-capsules-review-2026-12-09.md
- Backlog (00-systems): #135 defensive keys and run fits, #139 defensive playbooks as data, #187 disguise as a coaching feature.
- The automatic package call: Dime against 11 personnel (reported by Tweaks and fixes, F19, 2026-12-09: rule-like code with no ruling).
- 00-systems #174's old notes: strip sacks (the rusher's side), the blind side follows the QB's throwing hand, batted balls (the rusher's side).
- **Pass rush move inventory** (Pass Rush; captured 2026-12-09 from the pass block power review, not ruled). Each
  move is rated by one rush rating and answered by one pass block rating (Rob 2026-12-09: power by power, speed by
  footwork, technique by technique). Built today: bull, long arm, swim, spin, the edge arc.
  - **Power rush, countered by pass block power:** bull rush (built); long arm, the one-arm stab (built); push-pull
    (shove, then yank him forward past); the hump (club the arm, lift under it, throw him); speed to power (the arc
    converted into a bull or long arm when the tackle oversets).
  - **Speed rush, countered by pass block footwork:** the arc (built, edge only); bend and the dip (shoulder under
    his hands to turn the corner); dip and rip (the inside arm rips up through his hands); the ghost (no contact,
    slipping past as he shoots his hands); the stutter or Euro step (a lateral jab to freeze the set, then go).
  - **Technique rush, countered by pass block technique:** swim (built); spin, outside and inside (built); club
    (strike the shoulder to turn him); rip (a hand move inside); chop, cross-chop, double swipe and hand scissors
    (knocking his hands down or away); snatch-trap (grab and pull his wrist).
  - **Combinations and counters:** club-swim, club-rip, chop-rip; the rush plan (showing one move to set up
    another; the inside counter after he oversets to the speed rush).
  - Sources: viqtorysports.com pass rush moves; dlineexamples.substack.com pass rush moves handbook; Bleacher Report
    "Breaking down the art of the pass rush"; PFF pass rush move grades.
- Pass block power review (person-bible.md, 2026-12-09), Pass Rush: **a blitzer's speed rush and get-off** have no effect (every pickup pair is interior power style, his body skill_params; passplay.cpp:4611-4653); **the rush style** (power or balanced) comes from alignment, not his ratings (passplay.cpp:675); **get-off** is only grip and turn rate, no first step at the snap; **the stunt's loop** reads speed for get-off (pressure.cpp:74); **block shedding** is not in the pass rush contest at all.
- **Stunts, twists and loops** (Rob 2026-12-09, from get-off), Pass Rush: need full detail (each game, its
  penetrator and looper, the timing, the pick, the pickup that answers it). Get-off sets the looper's start; acceleration
  and speed carry him after. Today the loop reads speed for get-off (pressure.cpp:74).
- **Defensive line techniques** (Rob 2026-12-09, Pass Rush and Run Defense): how a lineman plays a snap, **a drawn
  call that comes before the rush plan** (the rush plan applies only when the call is to rush). **Penetrate
  (one-gap):** attack a gap, get upfield (get-off, speed rush, the race). **Two-gap / read:** take on the blocker
  square, control him, find the ball, shed either way (anchor, reading the offense, block shedding). **Set the edge /
  contain:** square with outside leverage, not upfield past the ball (anchor, scheme discipline, shedding; pass
  contain is Locked as scheme discipline × goes for sack). **Mush rush / spy:** push the pocket under control, keep the
  QB in, no moves (power, anchor, discipline). Taking on square is square contact by choice (blocking contact).
  Today a lineman plays the run the instant he's engaged, with no read (drill.cpp:272).
- **The rush plan** (Rob 2026-12-09, Pass Rush; its own item, to review after technique rush): how a rusher picks
  and chains his moves. **Every rusher chooses his rush as he sees fit from his own ratings, not his position**
  (a blitzing safety on the edge wins with speed because his power and hands are poor; a 250 lb linebacker may hit
  the A gap with a power move; a technically sound strongside linebacker may use his hands). He leans toward his best
  moves; converts off what the blocker gives him (cut off: speed to power; a tackle sitting on the bull: a swim);
  his tendency to go for the sack shades it; across a game he sets moves up (the inside counter after showing
  speed). Replaces today's move mix by alignment (drill.cpp:289-313, edge = balanced, inside = power).
- **Blocking contact** (Rob 2026-12-09): Locked 2026-12-09; once built, Pass Rush and Run Defense point to the Game Day Bodies section [blocking-contact.md](blocking-contact.md) for how every block physically works.
- **Take on the block or avoid it** (Rob 2026-12-09, from blocking in space), Run Defense: a defender facing a space
  block (a corner against a pulling guard, a safety against a crack) chooses to take him on or avoid him. **His fit
  decides first** (force, spill, squeeze: a drawn decision); **a tendency decides where the fit leaves room** (a
  willingness to take on blocks: physical players take on, finesse players dodge; wrong choices both ways). **Taking
  him on:** the collision (momentum, strength) then a regular block; he usually loses to a lineman, but losing can
  win (holding ground long enough, keeping outside leverage, spilling it back to help). **Avoiding him:** the
  approach contest (his quickness and shedding against the blocker's footwork in space); slipping him frees him but
  usually out of his lane (a cutback, a bigger crease); failing leaves him caught side-on, worse than taking it
  square. The trade: his body against the run's shape. The tendency to define in the Person Bible.
- **The shoulder he plays on a block** (Rob 2026-12-10, from block shedding), Run Defense, with the run fits (#135):
  before he reads the ball a blocked defender plays the shoulder his fit sets (the force player's outside arm free,
  the spill player's inside); once he reads it he sheds toward the ball (Person Bible, block shedding, Locked).
- Release ruling's note (Person Bible, 2026-12-08): zone jams and collisions as new defensive behavior; press or off by matchup (with Situational).

### Measures

- None captured yet.

## Tunables and calibration

None Locked yet. Each Tunable, Calibration metric and Design target goes into [tunable-and-calibration-index.md](tunable-and-calibration-index.md) when its branch Locks.

## Cross-references

Points to: Offense (the blocks and concepts it answers), Ball Carrying and Tackling (tackling), Game Day Bodies (blocking contact), Person. Pointed to from: Offense, Situational Football, Sim Bridge.

## Code changes

None yet; this bible's code list starts with its first Locked branch.

## Change log

- 2026-12-09: created as a stub (00-systems #197).
- 2026-12-10: reshaped to the bible layout (Rob).
