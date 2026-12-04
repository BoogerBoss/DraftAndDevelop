# The Routes Bible (#172)

The one place each route, option, the back's job and each concept's read is defined (Rob 2026-12-04). It grows as each play is reviewed (#167, one play at a time):
when Rob settles a play, its routes and read are written here, and the sim, the play cards and the rulebook follow
this page. A later play reuses a route's entry; it changes it only when Rob says so, and the change is dated here.

**Status words:** **Locked** (Rob decided it; dated). **Drafted** (drawn on a play Rob hasn't settled yet).
**Not reviewed** (the sim's version, not yet checked against coaching sources or Rob).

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
| Sources | the published coaching sources behind it |
| Status | Locked, Drafted or Not reviewed, with dates |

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

## Routes

### Go (outside receiver)
- **Release and stem:** straight up, finishing 4-5 yd inside the sideline. **Catch:** deep, over his outside
  shoulder.
- **Option, Stop (Four Verticals Stop):** stops at about 15 (an estimate; no source gives a depth) and comes back
  1-2 yd down the stem **when the corner bails or plays off with depth on top** (Cover 3, Cover 4, press-bail, off
  man); stays on the go against a corner fighting for outside leverage (Cover 2). Needs the corner read (#171).
- **Sim:** `{40,0}`, matches the base route. Stop branch not built (#171).
- **Status:** Locked with Four Verticals, 2026-12-04.

### Seam (slot)
- **Stem:** straight up, outside the hash, **no inside drift, no coded read** (#129).
- **Option, Bender (Four Verticals Bender):** **one slot only** (two would meet), **when the middle is open
  (two-high):** bends about 30 deg inside at 12, splitting the safeties at 18-20. Against one-high he stays on the
  seam, away from the middle safety. Dagger Bend uses the same idea as a skinny post at 10-12 (drafted).
- **Sim:** `{40,-1.5}` drifts inside, and the coded read is backwards (bends vs one-high, sits at 13 vs two-high).
  Fix: #171, the 3d session's, on Rob's word there.
- **Status:** Locked with Four Verticals, 2026-12-04.

### Corner (Smash)
- **Stem:** 10-12 yd, then breaks for the front pylon (the back pylon inside the 20). **Catch:** about 14-20 (a
  line drive about 14, lofted about 20); no source runs it to 28.
- **Option, Sit (Smash Sit):** sits down against a deep corner (Cover 3, a high quarters corner); against man the
  angle is set by leverage, not drawn.
- **Sim:** `{12,0},{28,10}` runs to 28, and routes.cpp flattens every corner vs two-high and pushes it vs one-high,
  against #129. Fix in the 3d session's data work, on Rob's word there.
- **Status:** Locked, Q10, 2026-12-04.

### Hitch (Smash)
- **Sim:** `{6,0},{5,0}`: up to 6, back to 5 facing the QB. Drawn as the sim on Smash.
- **Status:** Not reviewed on its own.

### Slant
- **Stem:** 3 yd (three steps). **Break:** sharp plant, **30 deg off the line** (Rob 2026-12-04; a flatter break
  than "45" so a defender can't undercut it; the 45 version reads as a glance). **Catch:** 6-7 deep, 3-4 inside.
  **After the catch:** flattens across.
- **Card:** drawn to the catch, `(3,0)` then `(6.5,-6)`.
- **Sim:** `{3,0},{6.5,-6},{11,-16},{12,-30}`: changed to 30 deg (uncommitted, Tweaks and fixes). The sight-route
  quick slant (about 41 deg) is in the same fix.
- **Status:** Angle locked 2026-12-04; the play (Slant-flat) drafted.

### Flat
- **Path:** out to 2-3 deep toward the sideline. **Card:** stops short of the slant's stem so they don't overlap.
- **Sim:** `{1,4},{3,12},{4,25}`.
- **Status:** Drafted (Slant-flat).

### Drag
- **Path:** release to 3, climbing to 6 across, then flat across the field.
- **Card:** drawn short, ending about 2 yd before the seam it would cross (Dagger) (Rob 2026-12-04).
- **Sim:** `{3,-1},{6,-20},{6,-35}`, matches; no change.
- **Status:** Drafted (Dagger).

### Dig (Dagger's deep dig)
- **Stem:** 15, then a square-in. Settles in a zone window, runs through against man.
- **Sim:** DeepDig `{15,0},{15,-14},{15,-30}`, matches.
- **Status:** Drafted (Dagger).

### Curl
- **Stem:** 12, back about 45 deg inside to 10, facing the QB.
- **Sim:** `{12,0},{10,-1.5}`, matches.
- **Status:** Drafted (Dagger's backside).

### Not reviewed yet (the sim's paths)
| Route | Sim path | Play(s) |
|---|---|---|
| Out | `{7,0},{7,8},{7,25}` (research: 5-6) | Outs, Jet Flood's out at 12 |
| Post | `{12,0},{32,-12}` | PA cross, Mesh |
| Shallow | `{2,-1},{5,-20},{5,-35}` | Mesh |
| Option | `{6,0}`, the break decided at 5 | Y-option |
| Stick-nod | `{5,0},{6,1},{36,1.5}` | Stick-nod |
| Bubble | `{-0.7,2},{0,5},{3,12},{6,25}` | Bubble |
| Stalk | `{1,0}`, then blocks | Bubble |
| Screen | `{1.5,3},{3,4.5},{3,5.5}` | RB screen |
| Swing | `{0.5,3},{1.5,7},{2.5,10},{3,12}` | several |

## The back's jobs
- **Drawing:** a check is a **white block T**; a release is a **magenta** route from it (Rob 2026-12-04, option B).
- **Option at 5 (Four Verticals):** through the B gap to 5 over the ball; sits against zone (solid), breaks out
  against inside leverage and in against outside leverage (dashed). **Locked** 2026-12-04.
- **Check-release, settle (Slant-flat):** blitz check, then up the A gap to settle at 5 over the ball facing the
  QB. **Drafted.**
- **Check-release, swing (Dagger):** blitz check, then a swing to his side, settling 2-3 behind the line short of
  the slot. **Drafted.** The sim has no check-release yet (play data for later).

## Reads

### Four Verticals (Four Verticals, Bender, Stop)
- **Key:** the middle safety. **One-high:** the seam away from him. **Two-high:** the bender (Bender play).
  **Checkdown:** the back's option. **Status:** routes locked 2026-12-04; the read is from research, not yet
  confirmed by Rob.

### Smash (Smash, Smash Sit)
- **Key:** the corner, a hitch-corner high-low: corner sinks, the hitch; corner squats, the corner route.
  **Status:** routes locked (Q10); the read is from research, not yet confirmed by Rob.

### Slant-flat
- **Drop:** one step from the gun. **Key:** the flat defender (the corner against Cover 2): he widens, the slant;
  he sits inside, the flat. **Checkdown:** the back settling over the ball. **Status:** Drafted.

### Dagger (Dagger, Dagger Bend)
- **Drop:** about 3 steps from the gun (the sim uses "deep"). **Progression:** the dig, then the drag under it off
  the hook defender, then the curl; **the seam is only an opportunity throw** (it clears). **Checkdown:** the back's
  swing. **Status:** Rob decided the read and the drop 2026-12-04 (sent to Tweaks and fixes); the play is drafted.
  The sim reads the seam first today.

## Still to review (in #167's order)
Y-option, Stick-nod, Curl-flat, Mesh, PA cross, Boot, Bubble, RB screen, Outs, Jet Flood. Working research for
each is in `proposals/167-play-visuals/turf/pass/research-notes.md`.
