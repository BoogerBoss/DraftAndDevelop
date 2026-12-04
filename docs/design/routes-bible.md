# The Routes Bible (#172)

The one place each route, option, the back's job and each concept's read is defined (Rob 2026-12-04), so that "a
slant" means the same route, the same angle, to everyone: the sim, the play cards, the rulebook and every session.
It grows as each play is reviewed (#167, one play at a time). A later play reuses a route's entry; it changes it
only when Rob says so, and the change is dated here.

**Every route is "Being built"** (Rob 2026-12-04): even a route with locked parts can gain options and details
later. Each field is marked on its own:
- **Locked (date):** Rob decided it.
- **Drafted:** drawn on a play Rob hasn't settled yet.
- **Sim only:** the sim's version, not yet checked against coaching sources or Rob.
- **Not set:** nothing decided yet.

## Rules for every route
- **Yards from the snap spot**, never field landmarks (Rob 2026-12-04, #167 Q4). Depths count from the line of
  scrimmage; widths from the receiver's own alignment, "out" toward his sideline, "in" toward the ball.
- **Break angles are measured off the line of scrimmage** (0 = flat across, 90 = straight upfield) (Rob 2026-12-04).
- **A route converts only when the play draws the option** (#129). A concept with a drawn option is two plays: the
  base and one named for the option (Smash and Smash Sit) (Rob 2026-12-04).
- **The route as written is solid on the card; only drawn options are dashed.**
- **A route may be drawn shorter on the card than the sim runs it** where the full line would cross or crowd another
  (Dagger's drag) (Rob 2026-12-04). Where two must cross, the deeper route is drawn behind, unbroken.
- **One read per play;** the card shows no read numbers; the read written here is the sim's read.
- Sideline and end-line room: routes stay 3 m inside the sideline (rulebook 13) until #170 makes them adjust.
- When the QB scrambles, every route gives way to the scramble drill (#173); its rules will be written here. Not set.

## Fields each route carries
| Field | What it says |
|---|---|
| Runs it | who: outside receiver, slot, tight end, back |
| Release | free, inside or outside; what he does against press |
| Stem | depth in yards, and its direction (straight, angled in or out) |
| Break | type (sharp plant, rounded, speed cut, none), angle off the line, toward in, out or back |
| Catch spot | depth and width where the ball should arrive |
| After the break | keeps running, sits in the window, settles facing the QB, flattens; how far |
| Timing | which drop it pairs with (quick, rhythm, deep) and when it is open |
| Spacing | what it must stay clear of (levels, other routes) |
| Options | each drawn branch: the trigger (man or zone, one- or two-high, the defender's leverage or depth) and the new path; the play named for it |
| Card | how it is drawn, if not exactly the sim's path |
| Sim | the sim's path today (passplay.cpp route_shape, yards: downfield, outward) and whether it matches; the fix and who owns it |
| Plays | the plays that use it |
| Sources | the published coaching sources behind it |

## Fields each concept's read carries
| Field | What it says |
|---|---|
| Plays | the base play and its option plays |
| Drop and timing | the QB's drop (from the gun or under centre) and when he throws |
| Key defender | the man or shell the QB reads |
| Progression | the order, and what sends him from one read to the next or skips one |
| Checkdown | the last throw, usually the back |
| Hot | the throw against a blitz, if any |
| The back | protect, check-release (and to where), or a route |

## Routes (all Being built)

### Go
- **Runs it:** outside receiver. Locked 2026-12-04.
- **Release:** Not set (outside release against press is the usual coaching; not decided).
- **Stem:** straight up, finishing 4-5 yd inside the sideline. Locked 2026-12-04.
- **Break:** none. Locked 2026-12-04.
- **Catch spot:** deep, over his outside shoulder. Not set (no depth).
- **After the break:** keeps running. Locked 2026-12-04.
- **Timing:** deep drop. Sim only.
- **Spacing:** Not set.
- **Options:** **Stop** (Four Verticals Stop): stops at about 15 (an estimate; no source gives a depth) and comes
  back 1-2 yd down the stem **when the corner bails or plays off with depth on top** (Cover 3, Cover 4, press-bail,
  off man); stays on the go against a corner fighting for outside leverage (Cover 2). Locked 2026-12-04; the sim
  can't read the corner yet (#171).
- **Card:** straight, to the card's edge.
- **Sim:** `{40,0}`, matches the base. Stop not built (#171).
- **Plays:** Four Verticals, Four Verticals Stop, Jet Flood (X).
- **Sources:** Smart Football run-and-shoot "Streak"; Coach Kou 4 verticals.

### Seam
- **Runs it:** slot. Locked 2026-12-04.
- **Release:** Not set.
- **Stem:** straight up, outside the hash, **no inside drift**. Locked 2026-12-04.
- **Break:** none in the base route; **no coded read** (#129). Locked 2026-12-04.
- **Catch spot:** Not set.
- **After the break:** keeps running. Locked 2026-12-04.
- **Timing:** deep drop. Sim only.
- **Spacing:** Not set.
- **Options:** **Bender** (Four Verticals Bender): **one slot only** (two would meet), **when the middle is open
  (two-high):** bends about 30 deg inside at 12, splitting the safeties at 18-20; against one-high he stays on the
  seam, away from the middle safety. Locked 2026-12-04. Dagger Bend's skinny post at 10-12 vs two-high: Drafted.
- **Card:** straight; drawn behind a shallower route it crosses (Dagger's dig).
- **Sim:** `{40,-1.5}` drifts inside, and the coded read is backwards (bends vs one-high, sits at 13 vs two-high).
  Fix: #171, the 3d session's, on Rob's word there.
- **Plays:** Four Verticals (and Bender, Stop), Dagger, Outs, Stick-nod, RB screen.
- **Sources:** Coach Kou; A.J. Smith (USA Football); Coiner (FirstDown PlayBook).

### Corner
- **Runs it:** slot (Smash). Locked 2026-12-04 (Q10).
- **Release:** Not set.
- **Stem:** 10-12 yd. Locked 2026-12-04.
- **Break:** for the front pylon (the back pylon inside the 20); type and angle Not set.
- **Catch spot:** about 14-20 (a line drive about 14, lofted about 20); never 28. Locked 2026-12-04.
- **After the break:** keeps running to the sideline. Not set beyond that.
- **Timing:** Sim only.
- **Spacing:** over the hitch (the high-low). Locked 2026-12-04.
- **Options:** **Sit** (Smash Sit): sits down against a deep corner (Cover 3, a high quarters corner). Locked
  2026-12-04. Against man the angle is set by leverage, not drawn.
- **Card:** solid to the catch, the Sit dashed on Smash Sit.
- **Sim:** `{12,0},{28,10}` runs to 28, and routes.cpp flattens every corner vs two-high and pushes it vs one-high,
  against #129. Fix: the 3d session's data work, on Rob's word there.
- **Plays:** Smash, Smash Sit.
- **Sources:** winwiththepass; wrwr substack; Wilhite; American Football Monthly (Fisher); Throw Deep; Glazier.

### Hitch
- **Runs it:** outside receiver (Smash). Drafted.
- **Release:** Not set.
- **Stem:** 6. Sim only.
- **Break:** back to 5, facing the QB. Sim only.
- **Catch spot:** 5. Sim only.
- **After the break:** sits facing the QB. Sim only.
- **Timing:** Not set.
- **Spacing:** under the corner (the high-low). Locked 2026-12-04 with Smash.
- **Options:** Not set.
- **Card:** as the sim.
- **Sim:** `{6,0},{5,0}`.
- **Plays:** Smash, Smash Sit.
- **Sources:** Not set.

### Slant
- **Runs it:** outside receiver or slot. Drafted.
- **Release:** Not set.
- **Stem:** 3 yd (three steps). Drafted.
- **Break:** sharp plant, **30 deg off the line**. Locked 2026-12-04 (a flatter break than "45" so a defender
  can't undercut it; a 45 break reads as a glance).
- **Catch spot:** 6-7 deep, 3-4 inside. Drafted.
- **After the break:** flattens across after the catch. Sim only.
- **Timing:** quick; one step from the gun. Drafted.
- **Spacing:** the flat stays clear of its stem. Drafted.
- **Options:** Not set (no published slant branch).
- **Card:** drawn to the catch, `(3,0)` then `(6.5,-6)`.
- **Sim:** `{3,0},{6.5,-6},{11,-16},{12,-30}`: changed to 30 deg, uncommitted (Tweaks and fixes); the sight-route
  quick slant (about 41 deg) is in the same fix.
- **Plays:** Slant-flat; sight routes.
- **Sources:** Throw Deep glossary; Bowen route tree (Bleacher Report); winwiththepass; Wilhite.

### Flat
- **Runs it:** slot or back. Drafted.
- **Release:** Not set.
- **Stem:** none; straight out. Drafted.
- **Break:** none. Drafted.
- **Catch spot:** 2-3 deep toward the sideline. Drafted.
- **After the break:** keeps running to the sideline. Sim only.
- **Timing:** quick. Drafted.
- **Spacing:** under the slant, clear of its stem. Drafted.
- **Options:** Not set.
- **Card:** stops short of the slant's stem.
- **Sim:** `{1,4},{3,12},{4,25}`.
- **Plays:** Slant-flat; Jet Flood (Z after motion).
- **Sources:** Bowen (NFP).

### Drag
- **Runs it:** slot. Drafted.
- **Release:** inside, to 3. Drafted.
- **Stem:** climbs to 6 across. Drafted.
- **Break:** none; then flat across the field. Drafted.
- **Catch spot:** Not set.
- **After the break:** keeps running across. Drafted.
- **Timing:** Not set.
- **Spacing:** under the dig (a high-low on the hook defender). Drafted.
- **Options:** Not set.
- **Card:** drawn short, ending about 2 yd before the seam it would cross (Rob 2026-12-04).
- **Sim:** `{3,-1},{6,-20},{6,-35}`, matches; no change.
- **Plays:** Dagger.
- **Sources:** Bowen; Coach Kou; Coiner.

### Dig
- **Runs it:** outside receiver. Drafted.
- **Release:** Not set.
- **Stem:** 15 (Dagger's deep dig). Drafted.
- **Break:** square in. Drafted.
- **Catch spot:** Not set.
- **After the break:** settles in a zone window; runs through against man. Drafted.
- **Timing:** Not set.
- **Spacing:** over the drag. Drafted.
- **Options:** Not set.
- **Card:** in front of the seam it crosses.
- **Sim:** DeepDig `{15,0},{15,-14},{15,-30}`, matches. (The 12-yd Dig `{12,0},{12,-14},{12,-30}`: Sim only.)
- **Plays:** Dagger; Jet Flood (Y's dig at 15).
- **Sources:** Bowen (NFP); Coach Kou.

### Curl
- **Runs it:** outside receiver. Drafted.
- **Release:** Not set.
- **Stem:** 12. Drafted.
- **Break:** back about 45 deg inside. Drafted.
- **Catch spot:** 10, facing the QB. Drafted.
- **After the break:** sits. Drafted.
- **Timing:** Not set.
- **Spacing:** Not set.
- **Options:** Not set (Curl-flat's research: sits vs zone, turns out at 10 vs man).
- **Card:** as the sim.
- **Sim:** `{12,0},{10,-1.5}`, matches.
- **Plays:** Dagger (backside), Curl-flat.
- **Sources:** Coiner (PlaybookTech).

### Out, Post, Shallow, Option, Stick-nod, Bubble, Stalk, Screen, Swing
Every field Not set except the sim's path (Sim only):
| Route | Sim path | Plays |
|---|---|---|
| Out | `{7,0},{7,8},{7,25}` (research: 5-6) | Outs; Jet Flood's out at 12 |
| Post | `{12,0},{32,-12}` | PA cross, Mesh |
| Shallow | `{2,-1},{5,-20},{5,-35}` | Mesh |
| Option | `{6,0}`, the break decided at 5 | Y-option |
| Stick-nod | `{5,0},{6,1},{36,1.5}` | Stick-nod |
| Bubble | `{-0.7,2},{0,5},{3,12},{6,25}` | Bubble |
| Stalk | `{1,0}`, then blocks | Bubble |
| Screen | `{1.5,3},{3,4.5},{3,5.5}` | RB screen |
| Swing | `{0.5,3},{1.5,7},{2.5,10},{3,12}` | several |

Each gets the full field list when its play is reviewed.

## The back's jobs (Being built)
- **Drawing:** a check is a **white block T**; a release is a **magenta** route from it. Locked 2026-12-04 (option B).
- **Option at 5 (Four Verticals):** through the B gap to 5 over the ball; sits against zone (solid), breaks out
  against inside leverage and in against outside leverage (dashed). Locked 2026-12-04.
- **Check-release, settle (Slant-flat):** blitz check, then up the A gap to settle at 5 over the ball facing the
  QB. Drafted.
- **Check-release, swing (Dagger):** blitz check, then a swing to his side, settling 2-3 behind the line short of
  the slot. Drafted. The sim has no check-release yet (play data for later).

## Reads (Being built)

### Four Verticals (Four Verticals, Bender, Stop)
- **Drop and timing:** deep. Sim only.
- **Key defender:** the middle safety. From research, not yet confirmed by Rob.
- **Progression:** one-high, the seam away from him; two-high, the bender (Bender play). From research.
- **Checkdown:** the back's option at 5. Locked 2026-12-04 (the back's route).
- **Hot:** Not set. **The back:** the option at 5.

### Smash (Smash, Smash Sit)
- **Drop and timing:** Not set.
- **Key defender:** the corner: he sinks, the hitch; he squats, the corner route. From research, not yet confirmed.
- **Progression:** Not set beyond the high-low. **Checkdown, hot, the back:** Not set.

### Slant-flat
- **Drop and timing:** one step from the gun. Drafted.
- **Key defender:** the flat defender (the corner against Cover 2): he widens, the slant; he sits inside, the flat.
  Drafted.
- **Checkdown:** the back settling over the ball. Drafted. **Hot:** Not set.
- **The back:** check-release, settle. Drafted.

### Dagger (Dagger, Dagger Bend)
- **Drop and timing:** about 3 steps from the gun (the sim uses "deep"). Locked 2026-12-04 (sent to Tweaks and
  fixes).
- **Progression:** the dig, then the drag under it off the hook defender, then the curl; **the seam is only an
  opportunity throw** (it clears). Locked 2026-12-04 (sent to Tweaks and fixes). The sim reads the seam first today.
- **Key defender:** the hook defender (the high-low). Drafted.
- **Checkdown:** the back's swing. Drafted. **Hot:** Not set.
- **The back:** check-release, swing. Drafted.

## Still to review (in #167's order)
Y-option, Stick-nod, Curl-flat, Mesh, PA cross, Boot, Bubble, RB screen, Outs, Jet Flood. Working research for
each is in `proposals/167-play-visuals/turf/pass/research-notes.md`.
