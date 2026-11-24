# Sim brief: wiring every rating (#89)

_From the design session, 2026-11-23. Design: docs/design/proposals/89-ratings-review.md (approved by Rob
2026-11-23; the appendix has every rating's definition). This replaces the #87 ratings ask that was on hold.
Every number is a placeholder. Rob approves the plan in your session before you build._

## Why
- 79 player ratings. **22 never reach the sim**, but they still count in overall and pay. About 15 more are
  **averaged together** in `mgmt/include/footballmgmt/sim_team.h`, so different players look the same on the field.
- #87 (morale, chemistry, buy-in) moves ratings week to week; several of the ones it moves aren't read.
- **Rob's rule:** every rating is read by one clear owner. They all have definitions, so wire them all.

## Ground rules
- The sim stays free of management: it receives ratings (via `sim_team.h`) and per-player odds, nothing else.
- Odds, not caps. Ratings say **how well**; tendencies (#74) say **what he chooses**. Never fold one into the other.
- Each new read gets a **rating-effect check** (below).

## Tier 1: what #87 and QB realism need
1. **Scheme discipline:** follows the play design. Run fits and gap integrity, keeping contain, staying home on
   bootlegs and reverses, running routes at their drawn depth, linemen's assignment busts.
2. **Zone coverage:** zone depth and landmarks, handing off routes, breaking on throws into his zone.
3. **Coverage recognition (replaces finding space, Rob 2026-11-23):** a Mental rating for **everyone who may catch
   the ball and the QB**: reading man or zone, single- or two-high, rotations and disguises, and adjusting.
   Catchers: the right branch of an option route, throttling down and settling in zone windows, staying on the move
   against man. QB: **what he sees** after the snap, choosing the side and concept and expecting his receiver's
   branch; it **takes over the QB's post-snap coverage read from play recognition** (play recognition is no longer a
   QB rating). **Progressions = how well he works it** (first → second → third → checkdown, on time, in order, no
   locking on). Pre-snap keeps everything before the snap. Chemistry (#87) moves coverage recognition.
4. **Throw under pressure:** the QB's accuracy with a rusher on him or hit as he throws.
5. **Throw on the run:** **any throw with his feet moving** (not only bootlegs; keep the threshold low so drifting
   throws count). The sim has no moving-throw state
   yet: create it.
6. **Play fake:** how long play action fools defenders, **and how well pump fakes work** (pump fakes are new).
7. **Release speed:** time from decision to ball out.
8. **Pocket presence (redefined by Rob):** feels the rush and picks the right move (step up, slide, or leave). Good:
   moves where his line can protect him and exits by the right lane to scramble. Bad: drifts toward rushers,
   scrambles backwards or into the crowded part of the pocket.
9. **Pre-snap:** add the MLB and safety defensive calls (alignment errors when low); read alone for linemen and the
   centre (today averaged into linemen's anticipation).
10. **Recovery:** in-game, **how fast he gets energy back between plays** (stamina stays what a play costs him).
11. **Split the blurred reads:**
    - **Short, medium and deep routes** read by the route's depth: sharp breaks, efficient routes and creating
      separation at that depth (today averaged into one route running).
    - **Pass vs run blocking:** pass plays read pass block power, technique and footwork; runs read the run set.
      **Pass block power = the punch** (stopping a rusher's charge early, knocking him off his path). **Run block power
      = driving a defender off the ball.**
    - **Anticipation alone** (today blended with play recognition, finding space or pre-snap by position).
    - **Pass breakups and interceptions** read separately (today one ball skills).
12. **Two new per-player odds from management:** **freelancing** (ignores the call; from buy-in, #87) and **loafing**
    (a play at reduced effort; from morale, never at professionalism 14+).

## Tier 2: each position rounded out
13. **Agility:** quick feet in tight spaces at low speed: a jump cut in a crowded hole, a stutter at the line, mirroring
    a release, a side step in the pocket, a DT's lateral step.
14. **Change of direction:** turning hard at full speed: a cutback at speed, a deep out at full speed, a safety
    reversing, a returner zig-zagging. (A twitchy slot: high agility, average change of direction; a long strider:
    the reverse.)
15. **Acceleration:** read for everyone, alone (today pass rushers only, averaged with speed).
16. **Jumping reach:** contested and high throws, breakups at the catch point, batted balls at the line, kick blocks.
17. **Catch in traffic:** **every non-spectacular catch with a hit coming.** Spectacular catch narrows to acrobatic and
    off-target catches.
18. **Coverage footwork:** the defender's technique (backpedal, transitions, breaking on routes): the counterpart to
    routes. Agility is the body.
19. **Flip hips:** turning to run with verticals and double moves.
20. **Anchor:** not getting pushed back, **offensive and defensive linemen** (blockers stop borrowing pass block
    power). Strength is raw power; anchor is the skill (pad level, base, sinking the hips).
21. **Double teams:** anchoring against two (moves to the Run defence group). On runs: holding up combination blocks.
    On the rush it **unlocks power rush against a double**: low double teams with high power rush still gets crushed;
    both high gets through more often (still a disadvantage). **A gate, not an average:** power rush only counts
    against a double as far as double teams lets it.
22. **Speed rush:** read alone for speed and bend moves (today averaged with technique rush).
23. **Lead block:** the fullback or tight end leading through the hole.
24. **Break sack:** shaking a rusher who has a hand on him.
25. **Break tackle, leg drive, stiff arm: three separate ratings.** Break tackle = breaking through off-centre and arm
    tackles. Leg drive = falls forward, pushes the pile. Both high = runs through arm tackles, sometimes through
    head-on tackles and smaller defenders. **Stiff arm** is its own move (a long receiver with a mean stiff arm and no
    leg drive; a squat back who runs through arm tackles and never stiff-arms).
26. **Hustle:** add finishing blocks and backside effort (pursuit effort is in).
27. **Blocking in space:** add screens and receivers' blocks on runs.

## Tier 3: specialists
28. **Hand fighting:** the receiver against route squeeze downfield.
29. **Route squeeze:** pinning a receiver to the sideline; while the corner wins, the receiver's top speed is capped
    at the corner's (02).
30. **Long snap:** operation time and the odd bad snap.
31. **Returns:** fielding cleanly (muffs) and the fair-catch decision.
32. **The juke moves** (spin, dead leg, jump cut, hurdle, stop and go): each read by its situation (today one average).

## Later (design backlog, not now)
- **Toughness on the field:** less wear per hit (#32) and playing through an in-game injury without the usual drop
  (needs **#93 in-game injuries**).
- **Leadership on the field:** dampens or amplifies momentum swings (needs **#90 momentum**).
- Group mental-error odds and side chemistry limiting play complexity (#87).

## Data and labels
- `ratings.json`: trucking's label becomes **"Leg drive"**; **finding space becomes Coverage recognition** in the
  Mental group; **double teams moves to the Run defence group**. The Management build makes the ratings.json group
  changes (its practice, progression and position weights read the groups and keys); the 3d session makes the labels.
- The goes-for-sack tendency's high end reads **"Hunts sacks"**.

## The rating-effect test (standing soak check, Rob 2026-11-23)
For each rating: raise one player's by 20, hold everything else, and measure the outcome it should move (catch rate,
sack rate, yards after contact, pressure-to-sack, play-action bite …). **A rating that moves nothing fails.** Report
each rating's effect size so the overall formula review (#92) can re-weight overall from it.

## What we'd like back
A wiring plan for Rob: per item, where it's read, the cost (small / medium / new mechanic), anything that should be
cut, merged or redefined, and your proposed order inside each tier.
