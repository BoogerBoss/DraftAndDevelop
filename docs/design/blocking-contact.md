# Blocking contact (Game Day Bodies Bible section)

_Status: **Locked 2026-12-09** (Rob). A section of the Game Day Bodies Bible (game-day-bodies-bible.md), in its own
file because it's large. Once built, the Offense
Bible (Runs and Blocking, Protection) and the Defense Bible (Pass Rush, Run Defense) point here for how every block
physically works; they keep what each block and each answer is._

Every number here is a **tuning value** (tuned only at the end, with everything else). The band tables B9 turns
into **calibration targets** stay in the Person Bible.

## B1. The rule in one line

**Contact is momentum first and ratings second, recomputed every tick.** A block needs **position, not proximity**:
square contact stops and fights, angled contact rides, glancing contact deflects. Nobody freezes because he came near
a blocker, and leaving a block is easy while getting through one is hard.

## B2. The gate: a block needs position

- **A block battle starts only when the defender is in front of the blocker:** inside his front arc (about ±60° of
  where he faces) and **not past his hip** along the defender's path. The blocker's body has to be between the
  defender and where he's going.
- **Contact distance** is the same for everyone (the capsules' contact size, 0.35 m; arm length's ruling).
- **Beside or past him**, there's no battle, only one of these:
  - **A shove:** one push as he goes by, knocking his path a little and costing him about 0.1–0.2 s; its size from
    the blocker's pop and momentum.
  - **A grab:** a beaten blocker reaching for him; slows him briefly; a holding chance from penalty proneness.
  - **Nothing:** clearly by, untouched.
- **The defender's speed matters:** a man going past fast takes a glancing shove; one nearly stopped beside the
  blocker can be engaged again if the blocker gets back in front.
- **What it replaces:** today hands go on whenever the gap drops under a reach (1.05 m; **2.3 m in the first 0.35 s
  of a run**), with no facing or position check (drill.cpp:662-683). That's the "sucked into a block" complaint.

## B3. One continuous measure: the angle

The kind of block is **not a mode picked at contact**. Every tick it's read from the current geometry: the angle
between where the defender is driving and the middle of the blocker's front.

| The angle | The kind | What happens |
|---|---|---|
| Within about ±30° | **Square** | The push and the sustain (the Locked run and pass tables) |
| About 30–60°, or crossing fast | **The ride** | Both move together with their combined momentum; the blocker carries him, he can't stop him |
| Past the hip, or barely touching | **Glancing** | The gate (B2): a shove, a grab, or nothing |

**The physics and the ratings blend along the angle**, with no switch and no re-roll. Near square the push and the
sustain dominate; as the angle opens, the ride's carry takes over and footwork matters more.

**Example** (Rob 2026-12-09): a rusher bends, the tackle's footwork matches, they ride together; the QB ends up
directly behind the tackle; the rusher turns toward him and is now driving into the tackle's chest, so it's square,
and power against anchor takes over. Nobody decided "it's a new block"; the angle changed.

## B4. What each rating does, everywhere along the angle

- **Footwork** (pass block footwork, run block footwork; blocking in space in the open): **stops him getting run by**,
  from bend outside or quickness inside; keeps the blocker's feet under him on the ride.
- **Technique** (pass block technique, run block technique; blocking in space's fit in the open): **keeps him
  attached and as square as he can be.**
- **Power** (pass block power, run block power): **drives him**, straight back on a square block, back on a diagonal
  on a moving one; on the ride it turns the pair (runs him past the play, into the sideline or a pile).
- **The defender:** block shedding gets him off; anchor (scaled by strength) resists the push; his speed and momentum
  carry the ride his way; get-off and quickness (or reading the offense and trigger, off the ball) beat the blocker
  to position. Against two blockers, double teams scales what he keeps.
- **Strength** scales each contact rating; **weight** is mass (the size ruling: mass is causal).

## B5. The collision at contact

- **Each man's momentum** (mass × speed along the line between them) decides who's driven back at contact, like the
  jolt in catch in traffic. **The pop** (pass block power's punch, run block power's strike) adds on top.
- **On the line** closing speed is small, so it's mostly the pop. **In space** closing speed is large, so momentum is a
  big share (a 180 lb receiver into a 230 lb linebacker coming downhill loses; a 310 lb guard into a 190 lb corner
  wins, even slowing down).
- **The approach trades speed for control:** breaking down means a smaller collision but a clean fit; lunging at full
  speed means more momentum but more whiffs (blocking in space's approach).
- **The collision sets where the block starts:** who's on his heels and who's leaning in.

## B6. Hit from the side

- A man hit side-on **isn't braced**: **balance** decides whether he keeps his feet. A blind-side hit ×1.2 (as with
  the jolt and the crack).
- A big enough side hit puts him down, ending the block and the ride; the bodies then go to the capsules' rules for
  fallen players.
- Both ways: a defender hitting a blocker's side can carry the blocker.

## B7. The ride

- **The pair moves with their combined momentum** (mass × velocity added). A defender at full speed into a set
  blocker's side carries both his way; a big blocker on the move into a small one carries the defender.
- **The ratings steer on top** (B4).
- **The defender's fit** says whether he fights back toward his lane or runs around (Defense Bible: take on or avoid).
- **It ends** when he sheds, the blocker falls off, someone loses his feet, or they run out of the play.
- The football: a tackle riding a speed rusher past the QB (pass block footwork's "cuts him off" and "on his hip" as
  physics); a guard carrying a scraping linebacker past the hole; a puller hitting a flowing defender and both
  drifting outside.

## B8. Not sticky: leaving is easy

- **A block resists going through or past the blocker toward the play, not leaving.** The hands break easily when the
  defender pulls **directly away**; crossing the blocker's face or going through him takes beating the block.
- Example (Rob 2026-12-09): a linebacker bites on play action and engages a blocker, reads it (reading the offense)
  and bails to his Cover 2 drop (his drawn assignment): he backs straight out. His cost is the ground and time he lost
  by biting.
- **The exception is a hold:** a blocker who grabs a man trying to leave can keep him, with the holding chance from
  penalty proneness.
- **The blocker is then free** to take his assignment's next job (climb, find a second-level man, follow the man he
  lost if he's still a threat): a drawn decision.
- **What it replaces:** today the hands link breaks only above a force threshold, the same in every direction
  (drill.cpp:600-601, world.cpp:225), which is what makes blocks sticky.

## B9. The band tables become calibration targets

The five-band tables Locked in the Person Bible (the race to the corner, the push, the sustain, the position contest,
double teams, blocking in space's approach) **stop being single rolls at contact**. Blocking is continuous, so they
become **calibration targets**: the per-tick physics and ratings are tuned so that across many reps the outcomes land
in those bands. The ratings' meaning doesn't change.

## B10. Where it's pointed to (once approved and built)

- **Offense Bible:** Runs and Blocking (every block's recipe plays out under these rules), Protection.
- **Defense Bible:** Pass Rush, Run Defense (taking on or avoiding a block, the fits).
- **Person Bible:** the rule "a block needs position, not proximity" under Blocking.
- **proposals/184-code-changes.md:** a note on the blocking items that the bands are calibration targets for
  continuous contact.
