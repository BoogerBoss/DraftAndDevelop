# The Passing Scheme Bible (#172; was the Routes Bible; a branch of the Offense Bible, [index](bibles-index.md))

Rob 2026-12-05: the Routes Bible became the Passing Scheme Bible, in three parts: **Routes** (each individual
route), **Concepts** (routes combined, and the QB's read) and **Passing plays** (each play in the library); a fourth,
**The QB under pressure**, added Rob 2026-12-07. The
file keeps its path. The one place each route, option, blocking start and each concept's read is defined (Rob
2026-12-04), so that "a
slant" means the same route, the same angle, to everyone: the sim, the play cards, the rulebook and every session.
It grows as each play is reviewed (#167, one play at a time). A later play reuses a route's entry; it changes it
only when Rob says so, and the change is dated here.

**Files and layout:** this bible is the **Passing Scheme branch of the Offense Bible** (#197), kept as its own
file because of its size; the Offense index links here. Layout, labels and rules: [bibles-index.md](bibles-index.md)
(Rob 2026-12-10).

**Every route is "Being built"** (Rob 2026-12-04): even a route with locked parts can gain options and details
later. Each field is marked on its own:
- **Locked (date):** Rob decided it.
- **Drafted:** drawn on a play Rob hasn't settled yet.
- **Sim only:** the sim's version, not yet checked against coaching sources or Rob.
- **Not set:** nothing decided yet.

## Branches
- **Part 1: Routes.** Being built (each route and field carries its own status).
- **Part 2: Concepts** (the reads). Being built.
- **Part 3: Passing plays.** Stub (filled as #167 reviews each play).
- **Part 4: The QB under pressure.** Locked 2026-12-07.
- **Define, tunables, cross-references, code changes, change log:** at the end of this file.

# Part 1: Routes

## Rules for every route
- **A route isn't tied to a position or an alignment** (Rob 2026-12-04): any eligible player can run any route from
  anywhere; play callers get creative.
- **No absolute gameplay rules** (Rob 2026-12-04): what players do on the field is written as what they usually do
  and what works well or badly, never as something that can't happen; the sim makes the poor choice rarer and worse,
  not impossible.
- **Depths, widths and timing are typical, not absolute** (Rob 2026-12-04). Every yard figure here is the route's usual
  number; **a play may set its own depth** (an out at 8). What stays fixed is the route's identity: the break type
  and angle, what he does after the break, and the savvy version, all carried to the play's depth (the out's savvy
  version is still 1 yd deeper, then back down 1). The card draws the play's depth.
- **Coverage recognition drives settling and every option** (Rob 2026-12-04). Settling in open grass (the hitch's
  1-2 yd slide) and every drawn option's read (man or zone, one- or two-high, leverage) depend on the receiver's
  coverage recognition rating (#89): the higher it is, the more often he reads it right and the better the spot he
  finds.
- **Route running drives route savvy** (Rob 2026-12-04). The higher his route running, the more often he runs a
  route's savvy version (#175). **The chance** (Rob 2026-12-08, Person Bible routes; replaces #175's 50 / 70 / 90):
  60 / 40 / 17 / 5% at 99 / 75 / 50 / 30 (cut from 90 / 60 / 25 / 8 so detailed routes stay occasional) by **his rating at that route's depth** (the break's actual depth on the
  play: short under 10 yd, medium 10–19, deep 20+), [Tunable].
- **Savvy is design, not fakes** (Rob 2026-12-08). Every savvy version is a real change in his path, footwork or
  speed (a deeper stem, an outside stem, a real chip, carrying speed into the plant); the defender plays what he
  sees with his own ratings. No head nods, looks back or eyes selling a throw. (The QB's play fake and pump are
  influence and stay; a route rating never makes a defender react worse.)
- **Angles are fixed: the angle is what makes the route** (Rob 2026-12-04). A different break angle is a
  different route or a named variant, never a play's setting.
- **Backs' depths count from the line of scrimmage too** (Rob 2026-12-04), not from where he lines up (the sim
  stores a back's path from his alignment; convert).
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
| Release | only when the route needs one: inside or outside; N/A when it doesn't (Rob 2026-12-04) |
| Stem | typical depth in yards (a play may set its own), and its direction (straight, angled in or out) |
| Break | type (sharp plant, rounded, speed cut, none), angle off the line, toward in, out or back |
| Catch spot | typical depth and width where the ball should arrive, moving with the play's depth |
| After the break | keeps running, sits in the window, settles facing the QB, flattens; how far |
| Ball | the balls that make sense for it (bullet, touch, lob), not odds: the QB picks at the throw from the moment, by his ratings (Person Bible, arm strength; Rob 2026-12-07). Not set for every route yet |
| Timing | **typical** timing, one field (Rob 2026-12-04): the drop it usually pairs with (quick, rhythm, deep) and when he is usually open; it varies by concept and depth |
| Spacing | what it must stay clear of (levels, other routes) |
| Variants | named versions that keep the route's job but change one or two fields (e.g. the stem's angle); each lists only what differs, with its own status. A change of job or read is a separate route (Rob 2026-12-04) |
| Route savvy | what a good route runner does differently (a sharper or longer stem, coming back to the ball); the higher his route running, the more often he runs it that way. The card and the base route stay the plain version (Rob 2026-12-04) |
| Options | each drawn branch, in full so the Bible is a one-stop shop (Rob 2026-12-04): **what it is**; **the trigger** (what he reads, and when); **the rule** (where he goes, how he settles or keeps running, how far); **a wrong read** (what it costs); **the card** (how it is drawn); and the play named for it |
| Card | how it is drawn, if not exactly the sim's path |
| Sim | the sim's path today (passplay.cpp route_shape, yards: downfield, outward) and whether it matches; the fix and who owns it |
| Plays | the plays that use it |
| Sources | the published coaching sources behind it |

## Routes (all Being built)

### Go
- **Release:** typically outside; sometimes whichever release wins best (Rob 2026-12-04). Locked 2026-12-04.
- **Stem:** straight up from his alignment. From an outside alignment he finishes 4-5 yd inside the sideline (Locked
  2026-12-04 with Four Verticals); from inside, straight up from where he lines up (Rob 2026-12-04). A slot's vertical stays the Seam, its own
  route (Rob 2026-12-04). Locked 2026-12-04.
- **Break:** none. Locked 2026-12-04.
- **Catch spot:** deep, past 20 (est.; no source gives a typical depth), over his outside shoulder. Locked 2026-12-04.
- **After the break:** keeps running. Locked 2026-12-04.
- **Timing:** typical deep drop; the ball out at about 2.6-3.0 s. Locked 2026-12-04.
- **Spacing:** set by the concept. Locked 2026-12-04.
- **Variants:** **Fade**: an outside release, drifting toward the sideline to finish 2-3 yd inside it, the ball
  dropped over his outside shoulder. Locked 2026-12-04. (The back-shoulder ball is a throw, not a route: the QB Bible.)
- **Route savvy:** **stacking**: once past the corner he gets directly in front of him, so the corner has to go
  through him to reach the ball. Locked 2026-12-04.
- **Options:** **Stop** (Rob 2026-12-04, redefined; a play draws it and is named for it, e.g. Four Verticals Stop).
  Locked 2026-12-04.
  - *What it is:* when he isn't winning deep, he stops and turns back to the QB instead of running into coverage;
    when he is winning, he stays on the go.
  - *The trigger:* **press, or any man coverage where he doesn't win**, or **zone with a defender on top of him**:
    he stops. Winning (even or past his man with leverage, or no one over the top in zone): the go.
  - *The rule:* he stops at a typical 15, turns back to the QB, and comes back to 12 (Rob 2026-12-04). If the QB
    leaves the pocket the scramble drill (#173) takes over.
  - *A wrong read:* stopping when he had won, he throws away a deep ball; running on when he hadn't, the throw goes
    into coverage.
  - *The card:* the go solid; the stop a dashed hook back down the stem.
  - The earlier definition (stop at about 15 and come back 1-2 yd vs a bail or off corner) is the **comeback**,
    a separate route. The sim can't read any of this yet (#171).
- **Card:** straight, to the card's edge.
- **Sim:** `{40,0}`, matches the base. Stop, fade and stacking not built.
- **Plays:** Four Verticals, Four Verticals Stop, Jet Flood (X).
- **Sources:** Smart Football run-and-shoot "Streak"; Coach Kou 4 verticals; reports/Route tree and route
  combinations.md.

### Seam
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** straight up, outside the hash, **no inside drift**. Locked 2026-12-04.
- **Break:** none in the base route; **no coded read** (#129). Locked 2026-12-04.
- **Catch spot:** deep, past 15 (est.), between the hash and the numbers, away from the safety. Locked 2026-12-04.
- **After the break:** keeps running. Locked 2026-12-04.
- **Timing:** typical rhythm (intermediate): from the tight end's spot it's right over the ball, so it can come out
  faster than a deep route (Rob 2026-12-04). Locked 2026-12-04.
- **Spacing:** set by the concept. Locked 2026-12-04.
- **Variants:** **Drift seam** (Rob 2026-12-04): the same seam stem, starting to bend inside at about 10 and angling
  toward the middle at about 75-80 deg off the line (est.; no source gives an angle). **The intent:** work into the
  space over the ball behind the linebackers, or beat the Tampa 2 middle linebacker in a foot race down the middle.
  Typically off play-action (Shanahan-style "Drift": 49ers film room, Drift Swirl). Locked 2026-12-04.
- **Route savvy:** **stacking**, as on the go: once past his defender he gets directly in front of him. Locked 2026-12-04.
- **Options:** **Bender** (Four Verticals Bender; Dagger Bend draws the same option at 10-12). Locked 2026-12-04.
  - *What it is:* against two deep safeties one slot bends inside between them; against a single middle safety he
    stays on the seam, away from him.
  - *The trigger:* read at the snap and his first steps: **middle open** (two high safeties) or **middle closed**
    (one).
  - *The rule:* **one slot only** (two would meet), named by the play. At a typical 12 he bends to **60 deg off the
    line** (the research's "about 30 deg inside", measured from straight up), splitting the safeties at 18-20.
    Against one-high, the base seam. If the QB leaves the pocket the scramble drill (#173) takes over.
  - *A wrong read:* bending into a middle safety, a likely interception; staying on the seam against two-high, he
    runs into the half safety.
  - *The card:* the base seam solid; the bend a dashed line from the stem.
  **Sit under a cap** (Rob 2026-12-05; a play draws it and is named for it, e.g. Four Verticals Sit). Locked 2026-12-05.
  - *What it is:* against zone, when he is **capped** (a deep defender sitting over the top of him), he stops at a
    typical 13 over the middle, under the deep defender and over the underneath ones, instead of running into him.
  - *The trigger:* read at about 10-12 (a typical yard or two before the sit), against any zone shell (Rob
    2026-12-05): **capped**, a deep defender over the top of him (within a typical 3 yd) and an underneath defender
    a typical 3+ yd below; **not capped**, the base seam keeps running. Cover 3 usually caps one seam (the middle
    safety can sit on only one; the other usually has room) and Cover 4 usually caps both (each safety reads the
    slot); Cover 2 usually doesn't (the seam is the hole between the half safeties). **Man** (Cover 1 and the
    like): his man would sit with him, so he keeps running and stacks him.
  - *The rule:* he stops at a typical 13 over the middle, turns square to the QB, hands ready, and slides to stay
    open if a defender moves (settling, coverage recognition). If the QB leaves the pocket the scramble drill
    (#173) takes over.
  - *A wrong read:* sitting when he wasn't capped wastes a vertical shot and lets the deep defender drive on the
    ball; running on when he was capped takes him into the safety, a likely breakup or interception.
  - *The card:* the base seam solid; the sit a short dashed stub at 13 with a small stop bar.
- **Card:** straight; drawn behind a shallower route it crosses (Dagger's dig).
- **Sim:** `{40,-1.5}` drifts inside (that is now the Drift seam variant's idea, not the base), and the coded read is
  backwards (bends vs one-high, sits at 13 vs two-high). The coded read becomes the drawn Bender and Sit under a
  cap options (Rob 2026-12-05: conversions are drawn options). Fix: #171, the 3d session's, on Rob's word there.
- **Plays:** Four Verticals (and Bender, Stop), Dagger (and Dagger Bend), Outs, Stick-nod, RB screen.
- **Sources:** Coach Kou; A.J. Smith (USA Football); Coiner (FirstDown PlayBook); Smart Football.

### Corner
- **Release:** from outside, a hard inside release (he breaks back outside over it); against press, inside for 5-7
  steps as if on a crossing route, then whips back outside (winwiththepass). From the slot, N/A. Locked 2026-12-04.
- **Stem:** typical: 10-12 yd. Locked 2026-12-04. (Research flag, not reopened: pro sources stem it 12-15.)
- **Break:** sharp plant, **45 deg toward the front pylon** (the back pylon inside the 20). Locked 2026-12-04.
- **Catch spot:** typical 14-20 (a line drive about 14, lofted about 20); never 28. Locked 2026-12-04. (Pro sources catch it
  18-22.)
- **After the break:** keeps running toward the pylon and the sideline. Against man he adjusts his line a little to
  his defender's leverage, flatter when the defender is high on his shoulder, steeper when he's under (settling, not
  an option; Fisher; Rob 2026-12-04). Locked 2026-12-04.
- **Timing:** typical rhythm to deep. Locked 2026-12-04.
- **Spacing:** set by the concept (Smash: over the hitch, the high-low). Locked 2026-12-04.
- **Variants:** none (corner-post and post-corner double moves later). Locked 2026-12-04. **Sail** (Rob 2026-12-05:
  a variant of the corner, not its own route): the corner's stem, a typical 10-15, then a rounded break toward the
  sideline at about 20-30 deg off the line, flatter than the corner's 45; caught at a typical 12-18 deep with a
  typical 4-6 of room to the sideline (est.; no source gives the numbers; research: future_routes.md). Locked
  2026-12-05.
- **Route savvy:** **an inside stem**: for the last 2–3 yd of the stem he angles toward the post landmark, then the
  45 deg break out, a wider angle away from a defender who followed him inside (the post's savvy mirrored). Design,
  not a fake (Rob 2026-12-08; was a head nod inside, Locked 2026-12-04). Distances are [Tunable]. Locked 2026-12-08.
- **Options:** **Sit** (Smash Sit; a play draws it and is named for it). Locked 2026-12-04. No out or go conversion: none is
  published (Smash Fade is a separate play using the Go's Fade).
  - *What it is:* against a deep corner he sits instead of running the corner into him; otherwise the corner.
  - *The trigger:* read at the top of the stem: **sit**, the corner is still deep over him (Cover 3, a high
    quarters corner); **run**, the corner squats or plays man.
  - *The rule:* he sits at about the top of his stem, about 1 yd outside his alignment, facing the QB, under the
    deep corner (Fisher's Smash). If the QB leaves the pocket the scramble drill (#173) takes over.
  - *A wrong read:* sitting against a squatting corner, the deep throw is lost; running against a deep corner, the
    throw goes into him.
  - *The card:* the base corner solid; the sit a dashed hook back down from the top of the stem.
- **Card:** solid to the catch, the Sit dashed on Smash Sit. The leverage flattening against man is shown on the
  full play view (#169), not the small card (Rob 2026-12-04).
- **Sim:** `{12,0},{28,10}` runs to 28, and routes.cpp flattens every corner vs two-high and pushes it vs one-high,
  against #129. Fix: 45 deg, `{12,0},{19,7}` and on to the sideline; remove the coded bending. The sim's, on
  Rob's word.
- **Plays:** Smash, Smash Sit.
- **Sources:** winwiththepass; wrwr substack; Wilhite; American Football Monthly (Fisher); Throw Deep; Glazier;
  Bowen; USA Football (Oklahoma's Smash Fade).

### Hitch
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** typical: straight to 6. Locked 2026-12-04.
- **Break:** sharp plant, turning back to face the QB. Locked 2026-12-04.
- **Catch spot:** 5 deep, on his alignment. Locked 2026-12-04.
- **After the break:** sits facing the QB; against zone he may slide 1-2 yd into open grass (settling, not a
  conversion). Locked 2026-12-04.
- **Timing:** quick (one step from the gun, three under centre). Locked 2026-12-04.
- **Spacing:** at least 5 yd from the next receiver at the catch; under any route at 12 or deeper (Smash's
  corner). Locked 2026-12-04.
- **Variants:** none (Rob 2026-12-05: the angled-stem hitch was dropped; the Spot takes it). Locked 2026-12-05.
- **Route savvy:** **carries full speed into the plant** (no early slowdown, which tells the corner the break is
  coming), then a one-step plant at 6, back to 5. The physics of speed, not a fake (Rob 2026-12-08: the eyes
  dropped). A per-snap chance by his route rating at the depth (#175); the defender reacts with his own ratings.
  Locked 2026-12-08.
- **Options:** **Go vs press** (Rob 2026-12-04; a play draws it and is named for it, e.g. Smash Go). Locked 2026-12-04.
  - *What it is:* an outside receiver's hitch converts to a go (a fade) when the corner presses him; against off
    coverage it stays the hitch.
  - *The trigger:* outside receivers only. Read at the snap and his first step: **press**, the corner is up on him
    (within about 1-2 yd) and stays to jam; **off**, the corner is deeper or bails at the snap (a corner who shows
    press then bails is off).
  - *The rule:* against press he wins an outside release and runs the go up the sideline, 4-5 yd inside it, the ball
    over his outside shoulder (the go's own rules). Against off coverage, the plain hitch.
  - *A wrong read:* calling off press, he runs past a corner who sits on the hitch area and the QB's quick throw has
    no one there; calling press off, he stops in front of a corner who is on him (a breakup or an interception).
  - *The card:* the base hitch solid; the go a dashed line up from the top of the stem.
  - *Sources:* Hoss concept, hitch about 6 vs off, a go vs press (search summary; reports/Route tree and route
    combinations.md).
- **Card:** as the sim.
- **Sim:** `{6,0},{5,0}`, matches.
- **Plays:** Smash, Smash Sit.
- **Sources:** Throw Deep glossary and Smash concept; reports/Route tree and route combinations.md.

### Spot (Snag)
Locked 2026-12-05 (Rob). Takes over the dropped angled-stem hitch; defined as a route on its own, not by the routes
around it. Not in the sim yet.
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** a typical 6 deep, angled inside at 45 deg. Locked 2026-12-05.
- **Break:** a sharp plant, turning back to face the QB. Locked 2026-12-05.
- **Catch spot:** a typical 5 deep, inside his alignment. Locked 2026-12-05.
- **After the break:** sits facing the QB; against zone the usual settling (coverage recognition). Locked 2026-12-05.
- **Timing:** quick. Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** none. Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** the plain route.
- **Sim:** not built.
- **Plays:** none in the library yet (Snag).
- **Sources:** research_notes/Route tree and route combinations/future_routes.md; Rob 2026-12-04 (the angled hitch).

### Out
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** typical: straight to 5. Locked 2026-12-04.
- **Break:** sharp plant, square to the sideline: 0 deg (flat across). Locked 2026-12-04.
- **Catch spot:** 5 deep, 4-6 yd outside his alignment; the ball is thrown as he breaks. Locked 2026-12-04.
- **After the break:** keeps running flat toward the sideline. Locked 2026-12-04.
- **Timing:** quick (one step from the gun, three under centre). Locked 2026-12-04.
- **Spacing:** at least 5 yd from the next receiver at the catch. Locked 2026-12-04.
- **Variants:** one out route with variants (Rob 2026-12-04, Locked): **Speed out**: a rounded cut at 6, no plant,
  finishing flat to the sideline. Locked 2026-12-04. **Deep out**: stem to 12, the same square break, caught about 12, rhythm
  drop (Jet Flood's out at 12). Locked 2026-12-04.
- **Route savvy:** stems a yard deeper, to 6, and plants there; one plant and one break, not a second cut. Instead
  of breaking flat at 0 deg, the break angles slightly downhill, back toward the line (roughly 10-15 deg, est.), so
  he loses the extra yard over the first 4-6 yd of the break and is at 5 when the ball arrives. The defender plays
  the route a yard deeper, and the receiver comes back toward the ball and away from him: the separation (Rob
  2026-12-04; written out 2026-12-05). Locked 2026-12-04. The **deep out** carries the same savvy: plants at 13,
  the same slightly downhill break, at 12 by the catch (Rob 2026-12-05). Locked 2026-12-05.
- **Options:** none. Locked 2026-12-04.
- **Card:** the plain route.
- **Sim:** `{7,0},{7,8},{7,25}`: to `{5,0},{5,8},{5,25}`; the deep out `{12,0},{12,8},{12,25}` and the speed out's
  rounded cut are new. The sim's, on Rob's word.
- **Plays:** Outs; Jet Flood (deep out).
- **Sources:** Throw Deep glossary (quick out ~5, square); USA Football 7085 speed out (search summary); Bowen and
  Throw Deep (square out 10-15); reports/Route tree and route combinations.md.

### Slant
- **Release:** inside; he must win inside against press (it costs him about 1 s). Locked 2026-12-04.
- **Stem:** typical: 4.5-5 yd (Rob 2026-12-04; Throw Deep's "about 5 yards or 3 steps"), so the 30 deg break
  lands the catch at 6.5 deep, 3.5 inside. Locked 2026-12-04.
- **Break:** sharp plant, **30 deg off the line**, so a defender can't undercut it (Rob 2026-12-04; sources give
  30-45). Locked 2026-12-04.
- **Catch spot:** typical 6.5 deep, 3.5 inside. Locked 2026-12-04.
- **After the break:** holds the 30 deg line; after the catch, turns upfield. Locked 2026-12-04.
- **Timing:** typical quick (one step from the gun, three under centre); the ball arrives on his 2nd-3rd step out
  of the break. Locked 2026-12-04.
- **Spacing:** set by the concept. Locked 2026-12-04.
- **Variants:** **Fat, then skinny** (Rob 2026-12-04: a variant, not savvy; it can't always be run with the
  receiver going upfield at the catch): he breaks fat (the flat 30 deg line, taking ground across the defender's
  face), then once the ball is in the air gets skinny (steepens upfield toward 45-60, keeping his body between the
  defender and the ball) (winwiththepass). Locked 2026-12-04. (The glance is its own route.)
- **Route savvy:** none (Rob 2026-12-08; was a jab outside selling the go): winning inside leverage on the slant
  comes from his **release**. Locked 2026-12-08. (Fat, then skinny is a variant, Rob 2026-12-04.)
- **Options:** **Sit vs zone** (Rob 2026-12-04; a play draws it and is named for it, e.g. Slant-flat Sit). Locked
  2026-12-04.
  - *What it is:* against zone the slant stops in the open window instead of running into the next underneath
    defender; against man it stays the base route, running away from his man.
  - *The trigger:* read as he plants and breaks inside, the same read as the dig's sit: **zone**, the defender
    over him passes him off and keeps his eyes on the QB; **man**, a defender turns and runs with him.
  - *The rule:* against zone he sits in the first open window between the underneath defenders in his path, at
    about his catch depth: from outside, typically inside the flat defender and outside the hook defender; from the
    slot, wherever the window opens (between the hook defenders, or over the ball), so the rule is the window, not a
    spot. He turns square to the QB in his throwing lane and slides to stay open if a defender moves. If the QB
    leaves the pocket the scramble drill (#173) takes over.
  - *A wrong read:* calling man zone, he sits and his man sits on him; calling zone man, he runs into the hook
    defender's lap.
  - *The card:* the base slant solid; the sit a short dashed stub ending in the window, with a stop bar.
  - *Sources:* no published slant branch (the research found none); the sit-vs-zone, run-vs-man rule is the
    general one from the Mesh and dig sources. Rob's design choice.
- **Card:** drawn to the catch, `(4.5,0)` then `(6.5,-3.5)`.
- **Sim:** the 30 deg slant and the 30 deg sight slant are committed (52431c4). Built, not committed (Tweaks and
  fixes, 2026-12-04): `{4.5,0},{6.5,-3.5},{16.5,-21}`, holding the 30 line past the catch. Not built: the
  fat-then-skinny variant and the sit option (need play-data support). The deeper stem left Slant-flat's read
  window (0.95-1.45 s, set for the 3-yd stem) too early: Slant-flat fell to 57.8% complete; Tweaks and fixes retuned it (Rob 2026-12-04).
- **Plays:** Slant-flat; sight routes.
- **Sources:** Throw Deep glossary; Bowen route tree (Bleacher Report); winwiththepass ?p=1554; Wilhite.

### Flat (Arrow)
**Arrow** is the Flat's name when a back runs it (Rob 2026-12-04): from beside the QB, the check-release (unless
tagged free), then wide and flat to the sideline, aiming at a typical 3 yd past the line at the sideline (PSU back
manual). Everything else is the Flat's.
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** none; a 1-yd push upfield, then out. Locked 2026-12-04.
- **Break:** no plant; angles out at about 15 deg to a typical 2-3 deep. Locked 2026-12-04.
- **Catch spot:** typical 2-3 deep, 5-8 yd outside his alignment. Locked 2026-12-04.
- **After the break:** keeps running to the sideline, staying at 2-3, no climb. Locked 2026-12-04.
- **Timing:** typical quick. Locked 2026-12-04.
- **Spacing:** set by the concept (Slant-flat: under the slant, clear of its stem). Locked 2026-12-04.
- **Variants:** **Snake** (Rob 2026-12-04): if he reaches the sideline without being targeted, it turns into a
  wheel route (PSU back manual's "snake" tag). Locked 2026-12-04.
- **Route savvy:** none. Locked 2026-12-04.
- **Options:** none. Locked 2026-12-04.
- **Card:** stops short where it would cross another route (under the slant).
- **Sim:** `{1,4},{3,12},{4,25}` climbs to 4: cap at 3, `{1,4},{2.5,12},{3,25}`. The sim's, on Rob's word.
- **Plays:** Slant-flat; Jet Flood (Z after motion).
- **Sources:** Bowen route tree (no deeper than 2-3); PSU back manual (arrow 3 yd at the sideline);
  reports/Route tree and route combinations.md.

### Drag (Drive)
**One route, two names** (Rob 2026-12-04, after a research pass of 20 coaching sources; "drive" and "mesh" are
concept names). Rob 2026-12-05: "shallow" is no longer a name for it; the Shallow cross is its own route.
**Depth 1-6 yd, set by the play**; the climb below is just the inside release getting him to his depth.
- **Release:** inside, to get under the defenders. Locked 2026-12-04.
- **Stem:** none; releases inside to a typical 3 (lower when the play's depth is lower). Locked 2026-12-04.
- **Break:** no plant; climbs across at about 10 deg off the line to the play's depth (1-6, typical 6), then flat
  across (0 deg). Locked 2026-12-04.
- **Catch spot:** typical 5-6 deep, from over the ball to past the far hash. Locked 2026-12-04.
- **After the break:** keeps running across toward the far sideline. Locked 2026-12-04.
- **Timing:** rhythm for the standard 4-6; varies by concept and depth (Rob 2026-12-04). At 1-3 deep, throwing
  while he's still behind the line's bodies doesn't work well, so the QB usually waits until he clears the far
  tackle (a tendency, not a rule: Rob 2026-12-04, no absolute rules). Locked 2026-12-04.
- **Spacing:** set by the concept, not the route (Rob 2026-12-04): e.g. Dagger keeps it about 5 yd under the deep
  dig, Mesh's two drags pass about a yard apart. Locked 2026-12-04.
- **Variants:** **Drag-flat (Cross-flat)** (Rob 2026-12-05): the same route until he's past the far tackle, then he
  angles gently upfield and outward toward the far sideline instead of staying at his depth, finishing a typical
  6-8 deep in the flat (est.); the drag leg of a bootleg, running the same way the QB rolls. Locked 2026-12-05.
  (The deep cross is its own route: a different angle and job.) Locked 2026-12-04.
- **Route savvy:** none (Rob 2026-12-04). Locked 2026-12-04.
- **Options:** **Sit vs zone** (a play draws it, and is named for it). Locked 2026-12-04.
  - *What it is:* against zone the drag stops in open space instead of running into the next defender; against man
    it stays the base route and keeps running away from his man.
  - *The trigger:* read as he crosses the ball, the same read as the dig's sit: **zone**, the underneath
    defenders pass him off and keep their eyes on the QB; **man**, a defender turns and runs with him.
  - *The rule:* against zone he stops just past the offensive line on the far side (past the far tackle: Rob's
    rule, 2026-12-04), settles in the open space square to the QB, in his throwing lane, and slides to stay open
    if a defender moves. Against man he keeps running. If the QB leaves the pocket the scramble drill (#173) takes
    over.
  - *A wrong read:* calling man zone, he sits and his man sits on him; calling zone man, he runs out of the window
    into the next defender.
  - *The card:* the base drag solid; the sit a short dashed stub ending past the far tackle, with a stop bar.
  - *Sources:* sit in zone, keep running against man, "find the first available window... sit down and square
    their shoulders" (Throw Deep Mesh; footballplaycard Mesh guide; Coach Kou Mesh; 49erswebzone).
    No source names the far-tackle landmark; it is Rob's rule.
  **Stutter drag** (Rob 2026-12-05: an option, not a variant; a play draws it and is named for it). Locked 2026-12-05.
  - *What it is:* against man he stutters to shake his man, then keeps going; against zone he doesn't stutter and
    sits, as in Sit vs zone.
  - *The trigger:* read as he crosses the ball, the same read as the Sit: **man**, a defender turns and runs with
    him; **zone**, the underneath defenders pass him off and keep their eyes on the QB.
  - *The rule:* **man:** at his depth, as he reaches the space between the guards, a stutter (a short stop and
    restart, about a step) as if to sit, then he keeps going across, away from his man. **Zone:** no stutter; he
    stops just past the far tackle and settles in the open space square to the QB (the Sit's rule). If the QB
    leaves the pocket the scramble drill (#173) takes over.
  - *A wrong read:* calling zone man, he stutters and runs on out of the window into the next defender; calling
    man zone, he sits and his man sits on him.
  - *The card:* the base drag solid; the stutter a small zigzag mark between the guards; the sit a short dashed
    stub past the far tackle with a stop bar.
- **Card:** may be drawn short where it would cross another route (Dagger).
- **Sim:** `Drag` `{3,-1},{6,-20},{6,-35}`, matches; the sim's old separate 5-deep crosser is folded into it as a
  Drag at 5 (the play sets the depth). The sit is not built.
- **Plays:** Dagger; Mesh (two drags at 6 and 5).
- **Sources:** reports/Route tree and route combinations.md and the 2026-12-04 crosser pass (Smart Football, Gonzalez,
  Wilhite, WRWR, winwiththepass, footballplaycard, Bowen, PFF, Osgood); Throw Deep glossary (no deeper than 6-8, drifting deeper); Bowen, Coach Kou, Coiner (Dagger's drag).

### In
Rob 2026-12-05: its own route, not a Dig variant (Z-in, a play name, was dropped). Not in the sim yet. Locked
2026-12-05 (Rob).
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** straight, a typical 5-6. Locked 2026-12-05.
- **Break:** a sharp plant, square in at 0 deg (flat across). Locked 2026-12-05.
- **Catch spot:** a typical 5-6 deep, a few yards inside his alignment, thrown as he comes out of the break. Locked 2026-12-05.
- **After the break:** keeps running across. Locked 2026-12-05.
- **Timing:** quick. Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** none. Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** the plain route. Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet (Levels' quick in).
- **Sources:** NGS route shares (in about 9% of wideout routes); Levels concept notes (quick in at about 5);
  reports/Route tree and route combinations.md.

### Dig
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** typical: 12, straight. Locked 2026-12-04.
- **Break:** sharp plant, square in: 0 deg (flat across). Locked 2026-12-04.
- **Catch spot:** typical: 12 deep, between the hashes. Locked 2026-12-04.
- **After the break:** keeps running across. Locked 2026-12-04.
- **Timing:** rhythm (five steps under centre, three from the gun). Locked 2026-12-04.
- **Spacing:** at least 5 yd over a crosser underneath (the high-low on the defender between them). Locked 2026-12-04.
- **Variants:** **Deep dig**: typical stem 15, otherwise the same (Rob 2026-12-04: the typical depths stay called
  out). Dagger and Jet Flood run it. Locked 2026-12-04.
- **Route savvy:** the same as the out's (Rob 2026-12-05, replacing "none"): he stems a yard deeper and plants
  there (13; 16 on the deep dig); one plant and one break, not a second cut. Instead of squaring in flat at 0 deg,
  the break angles slightly downhill, back toward the line, so he loses the extra yard gradually across the field
  (the across part is longer than the out's, so the angle is shallower) and is at the usual depth (12; 15) when the
  ball arrives. The defender plays the route a yard deeper; the receiver comes back toward the ball and away from
  him. Locked 2026-12-05.
- **Options:** **Sit vs zone** (Rob 2026-12-04: an option, not the base route; a play draws it, and the play is
  named for it, e.g. Dagger Sit). Locked 2026-12-04.
  - *What it is:* against zone the dig stops in the open window instead of running into the next defender; against
    man it stays the base route and keeps running away from his man.
  - *The trigger:* read as he plants and squares in, settled by his first 2-3 steps across. **Zone:** the
    underneath defender over him passes him off and keeps his eyes on the QB, dropping to an area. **Man:** a
    defender turns and runs with him. Pattern-matching coverage is read the same way, by what the defender over him
    does at the break, not by the shell before the snap.
  - *The rule:* against zone he has the option to sit over the middle and settle into open space, staying in the
    QB's throwing lane; he turns square to the QB, hands ready, and slides to stay open if a defender moves
    (settling). If the QB leaves the pocket the scramble drill (#173) takes over.
  - *A wrong read:* calling man zone, he sits and his man sits on him (a breakup or an interception); calling zone
    man, he runs out of the window into the next defender. How often he reads it right, and how good a window he
    finds, is his coverage recognition (see the rule at the top).
  - *The card:* the base dig solid; the sit a short dashed stub ending at the window, with a small stop bar.
- **Card:** the plain route; the sit dashed where a play draws it.
- **Sim:** Dig `{12,0},{12,-14},{12,-30}` and DeepDig `{15,0},{15,-14},{15,-30}`, match; the sit is not built.
- **Plays:** Dagger (deep dig), Jet Flood (Y's deep dig).
- **Sources:** Bowen route tree (12-15); Throw Deep (10-15); Bowen (NFP) and Coach Kou (Dagger's dig at 15);
  reports/Route tree and route combinations.md.

### Deep cross (Over)
Locked 2026-12-05 (Rob). Not in the sim yet; drawing: proposals/deep-cross-draft.svg.
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** a typical 5, straight (Rob 2026-12-05). Locked 2026-12-05.
- **Break:** two angles: in at 45 deg to about 11 deep, then across the field climbing at about 20 deg (Rob
  2026-12-05; the Y-cross sources: inside release, under the outside linebacker and over the middle one). Locked 2026-12-05.
- **Catch spot:** a typical 18-22 deep, on the far side of the field (the Y-cross landmark). Locked 2026-12-05.
- **After the break:** keeps running across, slowly gaining depth. Locked 2026-12-05.
- **Timing:** deep, often off play-action. Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** none (the Shallow cross, the low version, is its own route). Locked 2026-12-05.
- **Route savvy:** none for now. Locked 2026-12-05.
- **Options:** none for now. Locked 2026-12-05.
- **Card:** the plain route.
- **Sim:** not built.
- **Plays:** none in the library yet (Y-cross, Yankee, Boot).
- **Sources:** Throw Deep (Y-cross); Scouting Academy (Y-Cross); Stanford Daily film study (high cross ~20, low
  ~13); Smart Football (deep crossing route); research_notes/Route tree and route combinations/future_routes.md.

### Shallow cross
Rob 2026-12-05: the Deep cross's low version, its own route (named Low cross first). Not the Drag: deeper, and it
climbs. Not in the sim yet; drawing: proposals/low-cross-draft.svg. Locked 2026-12-05 (Rob).
- **Release:** inside. Locked 2026-12-05.
- **Stem:** straight, a typical 2. Locked 2026-12-05.
- **Break:** in at 45 deg to about 6, then across the field climbing at 15 deg (Rob's angles; the depth where the
  angle changes, est.). Locked 2026-12-05.
- **Catch spot:** a typical 10-12 deep, about 18-24 across from where he lined up. Locked 2026-12-05.
- **After the break:** keeps running across, slowly gaining depth. Locked 2026-12-05.
- **Timing:** rhythm. Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** none. Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** the plain route. Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet (the deeper crosser in Shallow Cross).
- **Sources:** Rob 2026-12-05 (stem, angles, catch); Throw Deep (Shallow Cross: a crosser at 10-12 over a 3-5 drag);
  Stanford Daily film study (low cross about 13); Y-cross sources (10-15; inside release, under the outside
  linebacker, over the middle one); USA Football ("hard inside release").

### Curl
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** typical: 12, straight, at full speed. Locked 2026-12-04.
- **Break:** sharp plant, coming back toward the QB at 45 deg inside. Locked 2026-12-04.
- **Catch spot:** typical 10 deep, about 2 inside. Locked 2026-12-04.
- **After the break:** sits facing the QB (settling 1-2 yd into open grass, like the hitch). Locked 2026-12-04.
- **Timing:** typical rhythm. Locked 2026-12-04.
- **Spacing:** set by the concept (Curl-flat: a high-low on the flat defender). Locked 2026-12-04.
- **Variants:** none (the comeback breaks outside and is its own route; the post-curl is a post variant). Locked 2026-12-04.
  **Outside curl** (Rob 2026-12-05; the older trees' "outside hook"): the same stem to 12, then back toward the QB at
  45 deg outside, caught a typical 10 deep, about 2 outside; sits facing the QB. Shallower than the Comeback (stem
  15, caught 12-13). Locked 2026-12-05.
- **Route savvy:** **an outside-shoulder stem**: he stems at the corner's outside shoulder, up the sideline, then
  plants and comes back inside to 10 (Rob 2026-12-05). A real path; the corner reacts with his own ratings (Rob
  2026-12-08: "selling" dropped). A per-snap chance by his route rating at the depth (#175). Locked 2026-12-08.
- **Options:** **Out vs man** (Rob 2026-12-04; a play draws it and is named for it, e.g. Curl-flat Out). Locked 2026-12-04.
  - *What it is:* against man the curl turns out to the sideline instead of sitting in front of his man; against
    zone it stays the base curl.
  - *The trigger:* read through the stem and at the plant: **man**, a defender is turned and running with him, on
    his hip; **zone**, the defender over him drops to an area with his eyes on the QB.
  - *The rule:* against man he plants at 10-12 and breaks out flat toward the sideline, away from his man's
    leverage, the ball thrown as he comes out of the break; against zone, the base curl.
  - *A wrong read:* calling zone man, he runs out of the window toward the flat defender; calling man zone, he
    sits in front of his man (a breakup or an interception).
  - *The card:* the base curl solid; the out a dashed line flat to the sideline from the top of the stem.
  - *Sources:* Coiner, PlaybookTech Curl-flat (curl sits vs zone, keeps moving, turning out at 10, vs man).
- **Card:** as the sim.
- **Sim:** `{12,0},{10,-1.5}` comes back about 53 deg: to 45, `{12,0},{10,-2}`. The sim's, on Rob's word. The out
  option is not built.
- **Plays:** Dagger (backside), Curl-flat.
- **Sources:** Throw Deep (10-12); Bowen (12-15); Coiner (PlaybookTech); reports/Route tree and route
  combinations.md.

### Post
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** typical: 12, straight (college 10-12, pro 12-15). Locked 2026-12-05.
- **Break:** sharp plant, **45 deg toward the goal post** (that's why it's called a post; Rob 2026-12-04). Locked
  2026-12-04.
- **Catch spot:** deep middle, a typical 18-25 deep (est.; no source gives a depth). Locked 2026-12-05.
- **After the break:** keeps stretching the field vertically at 45 deg (Rob 2026-12-04). Locked 2026-12-04.
- **Timing:** deep: five steps under centre or three from the gun, the ball out as he clears the break. Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants** (Rob 2026-12-04, after a research pass; numbers marked (est.) have no published source). Locked
  2026-12-04:
  - **Flat post:** the same 12-yd stem, breaking about 30 deg (est.) to cross the middle safety's face or go under
    him, finishing about 16-20 deep (est.). A fixed variant (coaches also use it as a flatten-vs-middle-safety
    adjustment; that could become an option later). Breakdown Sports (Double Post, Diagonal 8); Air Raid sources.
  - **Bang** (Bang-8, quick post): an 8-yd stem, 45 deg, the ball out of the break like a deep slant, caught about
    11-13 (est.). Usually with a flat underneath: the **Post-Flat** concept (the flat pulls the flat defender
    wide, the Bang goes inside him; best vs Cover 1 and 3). The Call Sheet; wrwr; College and Magnolia (Auburn).
  - **Post-curl** (the sit): the 45 post to about 15 (est.), then curls back outside to sit about 14 (est.) under
    the safety, outside the hook defender. A fixed route, as the only source shows it (Bleacher Report 1661020,
    "7" route).
  - **Skinny post:** the same 12-yd stem, about 70 deg (xogridmaker, the only published angle), staying closer to
    vertical. (The sim's old 59-deg post sat between the two.)
  - The **Glance** is its own route, not a post variant (see Glance).
- **Route savvy:** **an outside stem**: for the last 2–3 yd of the stem he aims at the corner's outside shoulder,
  then the 45 deg break in, a wider angle away from a defender who widened with him. Design, not a fake (Rob
  2026-12-08; was a head nod outside, Locked 2026-12-04). Distances are [Tunable]. Locked 2026-12-08.
- **Options:** none for now (flattening against a middle safety could become an option later). Locked 2026-12-05.
- **Card:** the plain route.
- **Sim:** `{12,0},{32,-12}` breaks 59 deg: to 45, `{12,0},{30,-18}`: built and tested in Tweaks and fixes 2026-12-04,
  not committed (on Rob's word there).
- **Plays:** PA cross, Mesh.
- **Sources:** Bowen route tree (45 at 12-15); Throw Deep (45 at 10-12); reports/Route tree and route combinations.md.

### Glance
Rob 2026-12-05: one route at 60 deg (no tight end variant: routes aren't tied to positions). Not in the sim yet;
drawing: proposals/glance-draft.svg. Locked 2026-12-05 (Rob).
- **Release:** inside. Locked 2026-12-05.
- **Stem:** straight, a typical 6 (sources: 4-5 steps, about 6-8). Locked 2026-12-05.
- **Break:** a hard plant, then inside at 60 deg off the line (Rob; the sources call it a skinny post off a short
  stem and give no number). Locked 2026-12-05.
- **Catch spot:** a typical 10-14 deep. Locked 2026-12-05.
- **After the break:** keeps running at that angle. Locked 2026-12-05.
- **Timing:** quick: the ball out as he breaks. Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** none. Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** the plain route. Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet (glance RPOs).
- **Sources:** Stanford Daily (Glance Tunnel RPO); 247Sports and Hammer and Rails (Penn State's glance, five steps);
  a 2019 RPO slideshow (four steps); XO Gridmaker (skinny post); research_notes/Route tree and route combinations/
  route_tree.md (10-14, inferred 60-70 deg).

### Comeback
Locked 2026-12-05 (Rob). Holds the definition moved off the go's Stop (Rob 2026-12-04).
- **Release:** typically outside, selling the go. Locked 2026-12-05.
- **Stem:** straight up to a typical 15 (sources 14-18), selling the go. Locked 2026-12-05.
- **Break:** a hard plant, then back toward the sideline at about 45 deg off the line. Locked 2026-12-05.
- **Catch spot:** a typical 12-13 deep, a typical 2-4 outside where he planted (est.). Locked 2026-12-05.
- **After the break:** comes back to the ball, keeping his body between the defender and the ball. Locked 2026-12-05.
- **Timing:** deep: the ball is thrown before he turns, arriving as he comes back. Locked 2026-12-05.
- **Spacing:** set by the concept; usually a single outside route against a corner who bails or plays off with
  depth. Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** **carries full speed into the plant** (slowing early tells the corner the break is coming)
  (Rob 2026-12-05). The physics of speed, not a fake (Rob 2026-12-08: "selling" dropped); the corner reacts with
  his own ratings. A per-snap chance by his route rating at the depth (#175). Locked 2026-12-08.
- **Options:** none: the go's Stop is the option version against press; the comeback is planned from the snap. Locked 2026-12-05.
- **Card:** the plain route.
- **Sim:** not built.
- **Plays:** none in the library yet.
- **Sources:** Bowen (NFP route tree); Coach Kou; USA Football's step rule (search summary); reports/Route tree and
  route combinations.md (PFF: rare, under 500 targets in five seasons).

### Sluggo (slant-and-go)
Locked 2026-12-05 (Rob). A double move, its own route: fakes the Slant, then the go. Not in the sim yet.
- **Release:** inside, as on the Slant. Locked 2026-12-05.
- **Stem:** the Slant's typical 4.5-5. Locked 2026-12-05.
- **Break:** the fake: the Slant's 30 deg break for about two steps, selling it (the QB usually pumps); then a
  plant and straight up the field. Locked 2026-12-05.
- **Catch spot:** deep, past a typical 20 (est.). Locked 2026-12-05.
- **After the break:** keeps running vertical. Locked 2026-12-05.
- **Timing:** deep, longer than the go because of the fake: ball out around 3.0-3.4 s (est.). Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** stacking, as on the go: once past his defender he gets directly in front of him. Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** the slant fake, then the vertical.
- **Sim:** not built.
- **Plays:** none in the library yet.
- **Sources:** Wikipedia (Route); UWM receiver manual; Scouting Academy (sluggo); future_routes.md.

### Out-and-up
A double move, its own route: fakes the Out, then the go. Not in the sim yet. Locked 2026-12-05 (Rob).
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** the Out's typical 5. Locked 2026-12-05.
- **Break:** the fake: the Out's square break for 2-3 steps, selling it (the QB usually pumps); then a plant and
  straight up the field. Locked 2026-12-05.
- **Catch spot:** deep, past a typical 20 (est.), with room to the sideline. Locked 2026-12-05.
- **After the break:** keeps running vertical. Locked 2026-12-05.
- **Timing:** deep: ball out around 3.0-3.4 s (est.). Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** **In-and-up** (Rob 2026-12-05): the same concept the other way: fakes the In (stem 5, square in)
  for 2-3 steps, then a plant and straight up the field. Locked 2026-12-05.
- **Route savvy:** **runs the out for real**: a hard plant and 2–3 yd at full speed toward the sideline before
  turning up, so a defender driving on a real out gets passed; then stacking, as on the go, once past him. Design,
  not a fake (Rob 2026-12-08; was eyes to the QB, Locked 2026-12-05). Distances are [Tunable]. Locked 2026-12-08.
- **Options:** none. Locked 2026-12-05.
- **Card:** the out fake, then the vertical. Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet.
- **Sources:** Wikipedia (Route); UWM receiver manual; viqtorysports; future_routes.md. ("Chair" is out-and-up in
  one source and in-and-up in another, so FLA doesn't use it.)

### Stop-and-go (hitch-and-go, hook-and-go)
A double move, its own route: fakes the Hitch, then the go. Not in the sim yet. Locked 2026-12-05 (Rob).
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** the Hitch's typical 6. Locked 2026-12-05.
- **Break:** the fake: the Hitch's plant and turn back toward the QB for about a step, selling it (the QB usually
  pumps); then he turns back upfield, straight up the field. Turning to the QB is part of the route in every
  version (Rob 2026-12-05). Locked 2026-12-05.
- **Catch spot:** deep, past a typical 20 (est.). Locked 2026-12-05.
- **After the break:** keeps running vertical. Locked 2026-12-05.
- **Timing:** deep: ball out around 3.0-3.4 s (est.). Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** **Stutter go** (Rob 2026-12-05): no turn to the QB; at the top of the stem he decelerates as if
  about to break, then accelerates again straight down the field. Its savvy is how convincing the deceleration is
  (a per-snap chance by route running against the defender's anticipation and play recognition), then stacking.
  Locked 2026-12-05.
- **Route savvy:** stacking, as on the go, once past his defender (Rob 2026-12-05). Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** the hitch fake, then the vertical. Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet.
- **Sources:** Wikipedia (Route); UWM receiver manual; future_routes.md.

### Post-corner
Locked 2026-12-05 (Rob). A double move, its own route: fakes the Post, then the Corner. Not in the sim yet;
drawing: proposals/post-corner-draft.svg.
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** the Post's typical 12. Locked 2026-12-05.
- **Break:** the fake: the Post's 45 deg break for a typical 2-3 yd, selling it; then a plant and the Corner's 45
  deg toward the front pylon. Locked 2026-12-05.
- **Catch spot:** a typical 18-25 deep, toward the sideline (est.). Locked 2026-12-05.
- **After the break:** keeps running toward the pylon and the sideline. Locked 2026-12-05.
- **Timing:** deep: ball out around 3.0-3.4 s (est.). Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** **Corner-post** (Rob 2026-12-05: a variant, not its own route): the mirror: the Corner's stem
  (a typical 10-12), a fake of the Corner's 45 deg toward the pylon for a typical 2-3 yd, then a plant and the
  Post's 45 deg toward the goal post; caught a typical 18-25 deep in the middle of the field (est.). The same head
  turn savvy, as if the corner ball is coming. Locked 2026-12-05.
- **Route savvy:** **runs the post a step longer**: about 3 yd at full speed on the post break before the corner
  break, so a defender driving on a real post is caught inside. Design, not a fake (Rob 2026-12-08; was a head turn,
  Locked 2026-12-05). A per-snap chance by his route rating at the depth (#175); distances are [Tunable].
  Locked 2026-12-08.
- **Options:** none. Locked 2026-12-05.
- **Card:** the post fake, then the corner.
- **Sim:** not built.
- **Plays:** none in the library yet.
- **Sources:** Throw Deep glossary; UWM receiver manual; future_routes.md.

### Return (Whip, Zig, Jerk)
Rob 2026-12-05: always called the Return. The base fakes in and goes out; its variant fakes out and goes in. Whip,
zig and jerk are other names for it.
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** typical 2-3, angled inside at about 35 deg (est.; sources give 30-45), selling an in-breaking route.
  Locked 2026-12-04.
- **Break:** a hard plant, then back out toward the sideline at 0 deg. Locked 2026-12-04.
- **Catch spot:** typical 3-4 deep, around his original alignment or just outside it. Locked 2026-12-04.
- **After the break:** keeps running toward the sideline, away from his man. Locked 2026-12-04.
- **Timing:** typical quick to rhythm; patient on the fake until the defender commits (Wilhite: wait for the Mike
  to cross his face), so a little later than a quick out. Locked 2026-12-04.
- **Spacing:** set by the concept. Locked 2026-12-04.
- **Variants:** **Inside return** (Rob 2026-12-04, renamed 2026-12-05 from Zig): the return mirrored, a fake
  outside, then the plant and back inside. Locked 2026-12-04. (Names overlap in the sources: whip, return, pivot,
  zig and jerk, sometimes with the directions reversed; FLA calls it all the Return: fake in, go out; the Inside
  return fakes out, goes in.)
- **Route savvy:** none. Locked 2026-12-04.
- **Options:** none: a fixed route, a play's answer to man (not one of the named options). Locked 2026-12-04.
- **Card:** the plain route.
- **Sim:** not built.
- **Plays:** none in the library yet (Y-option's man answer and Stick-nod's under route, per the research).
- **Sources:** Throw Deep glossary; Wilhite Y-stick; viqtorysports route guide; xsosfootball; reports/Route tree
  and route combinations.md.

### Swing
- **Release:** N/A (from beside the QB out to his side). Locked 2026-12-04.
- **Stem:** none. Locked 2026-12-04.
- **Break:** none; arcs out and gently upfield, wide and fast, no dip backward first (PSU back manual). Locked 2026-12-04.
- **Catch spot:** typical 1-2 behind the line, near the numbers, about 10-12 wide of his alignment. Locked 2026-12-04.
- **After the break:** turns upfield after the catch. Locked 2026-12-04.
- **Timing:** typical quick to rhythm; usually the checkdown. Locked 2026-12-04.
- **Spacing:** set by the concept. Locked 2026-12-04.
- **Variants:** **Flare**: dips back 1-2 first, then arcs out on a slower, rounder path (Horton, Complete Running
  Back: 3-4 back toward the boundary). Locked 2026-12-04.
- **Route savvy:** none. Locked 2026-12-04.
- **Options:** none. Locked 2026-12-04.
- **Card:** magenta after the white check T when the play uses the check-release (Dagger's check-swing); gold on a
  free release.
- **Sim:** `{0.5,3},{1.5,7},{2.5,10},{3,12}` from a gun back 5 deep, matches. The flare is not built.
- **Plays:** Dagger (check-swing).
- **Sources:** PSU back manual; Horton, Complete Running Back; reports/Route tree and route combinations.md.

### Angle (Texas)
Rewritten from Rob's definition, 2026-12-04. A fixed route, not one of the named options.
Locked 2026-12-05 (Rob).
- **Release:** from the backfield, selling a hard stem toward the flat and the sideline. Locked 2026-12-05.
- **Stem:** hard toward the flat, so the covering linebacker (or whoever has him) usually vacates the middle and
  commits to outside leverage; a typical 2-3 past the line of scrimmage before the cut (Rob 2026-12-04). Locked 2026-12-05.
- **Break:** at a typical 2-3 past the line of scrimmage (the end of the stem; Rob 2026-12-05: set by yardage, not
  by the defender), he plants his outside foot hard and cuts back toward the inside and the middle at a sharp 45
  deg. Locked 2026-12-05.
- **Catch spot:** the soft spot over the middle that the defender left, a typical 4-6 deep, in line with or around
  his alignment (Rob 2026-12-04). Locked 2026-12-05.
- **After the break:** keeps running inside across the middle, away from his defender (Rob 2026-12-04). Locked 2026-12-05.
- **Timing:** rhythm: the ball usually comes out as he clears his defender after the cut. Locked 2026-12-05.
- **Spacing:** set by the concept. West Coast offenses usually pair it with vertical clear-out routes from the
  receivers: the deep routes pull the safeties and zone defenders downfield, opening a soft spot over the middle
  (the Texas concept). Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** **a deeper outside stem**: two more steps toward the arrow before planting inside, so a defender
  playing the arrow commits outside. Design, not a fake (Rob 2026-12-08; was the look back, Locked 2026-12-05). A
  per-snap chance by his route rating at the depth (#175); distances are [Tunable]. Locked 2026-12-08.
- **Options:** none. Locked 2026-12-05.
- **Card:** the plain route; the white check T first when the play uses the check-release. Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet (Texas).
- **Sources:** Rob 2026-12-04; PSU back manual; reports/Route tree and route combinations.md.

### Wheel
Locked 2026-12-05 (Rob). Planned from the snap; the Flat's Snake is the flat that only becomes a wheel when
he reaches the sideline untargeted.
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** out toward the flat, looking like a swing or flat route, accelerating hard from the start (Horton).
  Locked 2026-12-05.
- **Break:** a rounded turn straight upfield at a typical 1-3 past the line of scrimmage, a typical 8-12 outside
  where he lined up (est.; no source gives the turn point); to the short side he usually turns sooner, keeping a
  typical 5-6 of room to the sideline. Locked 2026-12-05.
- **Catch spot:** deep, a typical 15-25 (est.; the published NFL example is caught about 23 downfield). Locked 2026-12-05.
- **After the break:** vertical, keeping a typical 4-6 of room to the sideline to adjust to the ball (no landmarks:
  measured from the snap spot and the sideline; boundary awareness, #170); the ball is usually thrown away from the
  sideline. Locked 2026-12-05.
- **Timing:** deep, ball out around 2.6-3.0 s, like the go (est.). Locked 2026-12-05.
- **Spacing:** set by the concept; usually under an inside route that holds or rubs the deep defender (Post-wheel,
  Snag-wheel). Best against man. Locked 2026-12-05.
- **Variants:** **Rail** (Rob 2026-12-05): the same route with an earlier, tighter turn, a typical 4-6 outside where
  he lined up, then straight up the field rather than rounding out wide (est.; a back's or tight end's wheel run
  tighter, so it fits a short side or a tight split). Locked 2026-12-05.
- **Route savvy:** **a wider, flatter first leg**: a yard longer at the arrow, then a rounded turn upfield at speed
  (no stop), so a defender jumping the flat is beaten up the sideline. Design, not a fake (Rob 2026-12-08; was a look
  back, Locked 2026-12-05). A per-snap chance by his route rating at the depth (#175); distances are [Tunable].
  Locked 2026-12-08.
- **Options:** none. Locked 2026-12-05.
- **Card:** the plain route. Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet.
- **Sources:** Horton (Coaches Insider); Scouting Academy ITP glossary; USA Football blog 7062; Throw Deep Y-cross;
  reports/Route tree and route combinations.md.

### Stick-nod
A fixed double move off the Stick (Rob 2026-12-05). Locked 2026-12-05.
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** straight up to a typical 5, selling the Stick. Locked 2026-12-05.
- **Break:** the nod: a head fake and 1-2 outside at about 45 deg off the line, as if breaking out on the stick;
  then he turns upfield into the seam, bending slightly inside, a typical half to one yard inside of where the nod
  ended over the next 10 or so (est.). Locked 2026-12-05.
- **Catch spot:** deep, past a typical 15 (est.). Locked 2026-12-05.
- **After the break:** keeps running up the seam, inside of where the nod ended. Locked 2026-12-05.
- **Timing:** deep: a deep drop with a hitch, since the fake costs time. Locked 2026-12-05.
- **Spacing:** set by the concept; in Stick-nod the inside receiver on his side usually runs a return underneath to
  hold the inside linebacker. Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** none (Rob 2026-12-08; was selling the stick with a look back). Locked 2026-12-08.
- **Options:** none: the nod is fixed. Locked 2026-12-05.
- **Card:** the plain route.
- **Sim:** `{5,0},{6,1},{36,1.5}`: the nod matches; the vertical drifts half a yard outside where it should end about a
  yard inside. Fix: the vertical leg bends slightly inside.
- **Plays:** Stick-nod.
- **Sources:** 49ers All-22 (49erswebzone); Throw Deep Publishing; FirstDown PlayBook (Y-Stick-Pump);
  proposals/167-play-visuals/turf/pass/research-notes.md; reports/Route tree and route combinations.md.

### Bubble
Locked 2026-12-05 (Rob).
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** none: two steps back and out at the snap. Locked 2026-12-05.
- **Break:** none: a rounded path, bellying back slightly and gaining width; the arc is finished and he is starting
  toward the line by the catch (he catches it going downhill). Locked 2026-12-05.
- **Catch spot:** a typical 1 behind the line, about 4-5 outside where he lined up (est.); thrown at once. Locked 2026-12-05.
- **After the break:** turns upfield straight away. Locked 2026-12-05.
- **Timing:** immediate: the catch-and-throw from the snap. Locked 2026-12-05.
- **Spacing:** set by the concept (in Bubble, a receiver outside him stalks the most dangerous man, usually the
  corner). Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** none: a timing throw with no defender to beat before the catch. Locked 2026-12-05.
- **Options:** none (the RPO form is the QB's read, not the receiver's). Locked 2026-12-05.
- **Card:** the plain arc.
- **Sim:** `{-0.7,2},{0,5},{3,12},{6,25}`: keeps drifting wide to 25 outside at 6 deep. Fix: the arc ends at the
  catch, about 1 behind and 4-5 outside, then straight upfield.
- **Plays:** Bubble.
- **Sources:** Coaches Insider (Karlo, Morrell); Wikipedia; proposals/167-play-visuals/turf/pass/research-notes.md.

### Stalk
A blocking job that starts like a route (Rob 2026-12-05): the start is defined here, the block itself in the Runs and
Blocking Bible (#174). Locked 2026-12-05 (Rob).
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** a typical 1-3 upfield (Rob 2026-12-05: yards, not steps, so it can be measured), selling a vertical so
  the defender over him backs off. Locked 2026-12-05.
- **Break:** none: he breaks down into his block once the defender stops backing up or comes forward. Locked 2026-12-05.
- **Catch spot:** N/A: not a target. Locked 2026-12-05.
- **After the break:** he blocks (the most dangerous man, usually the corner; on a screen or bubble the defender on
  his side nearest the ball's receiver). The block's details: the Runs and Blocking Bible. Locked 2026-12-05.
- **Timing:** immediate, from the snap. Locked 2026-12-05.
- **Spacing:** set by the concept (in Bubble he blocks for the receiver inside him). Locked 2026-12-05.
- **Variants:** none. Locked 2026-12-05.
- **Route savvy:** none here; how well he blocks is his blocking ratings. Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** a short stem ending in a block bar. Locked 2026-12-05.
- **Sim:** `{1,0}`, then the same stalk block every receiver uses on a run (receiver_ai): between the nearest defender
  and the ball; on a screen, the defender nearest the screen's receiver. The stem is a yard, inside the 1-3.
- **Plays:** Bubble; screens.
- **Sources:** proposals/167-play-visuals/turf/pass/research-notes.md (Bubble).

### Running back screen
The back's screen (Rob 2026-12-05); screens for receivers and tight ends are separate routes, still to come. Locked
2026-12-05 (Rob).
- **Release:** N/A. Locked 2026-12-05.
- **Stem:** none: he sets as if to block or chip for about a second, selling protection, and gets lost in the line
  behind the play-side guard (Karlo). Locked 2026-12-05.
- **Break:** none: when the play-side guard releases (his trigger), he slides out under the play-side tackle and
  snaps his head around to the ball (Karlo; Brewer). Locked 2026-12-05.
- **Catch spot:** a typical 1 behind the line, in the play-side tackle's area (Karlo, high school; Brewer, UNC: "one
  yard behind the line of scrimmage"); one playbook has him 2-3 behind (search summary only). Always behind the
  line. Locked 2026-12-05.
- **After the break:** turns upfield (Rob 2026-12-05). Locked 2026-12-05.
- **Timing:** delayed: the line pass-sets about 1.5-2 s and the ball comes out as the guard releases. Locked 2026-12-05.
- **Spacing:** set by the concept (in RB screen the play-side guard kicks out, the centre takes the alley defender,
  the backside guard checks back first). Locked 2026-12-05.
- **Variants:** **Backside** (Rob 2026-12-05): the same screen exiting away from the play side, the other side of
  the formation from the usual. Locked 2026-12-05.
- **Route savvy:** **really chips**: he engages the rusher for a beat (real contact), then slips out. Design, not a
  fake (Rob 2026-12-08; was selling the block). A per-snap chance by his route rating at the depth (#175). Locked
  2026-12-08.
- **Options:** none. Locked 2026-12-05.
- **Card:** a short set mark, then the slide to the catch spot. Locked 2026-12-05.
- **Sim:** `{1.5,3},{3,4.5},{3,5.5}` from a gun back about 5 deep: caught about 2 behind the line, 4.5-5.5 outside
  him; the one-second set is not in the path (to check).
- **Plays:** RB screen.
- **Sources:** Karlo, Detachment Screens (Coaches Insider, high school clinic); Brewer, Screen your way to success
  (American Football Quarterly, UNC); Coach Kou (college screens); proposals/167-play-visuals/turf/pass/research-notes.md.

## Specialty routes
Rob 2026-12-05: routes with a special start (a sold block, a delay) rather than a plain release; not double moves.

### Leak
Locked 2026-12-05 (Rob). Not in the sim yet.
- **Release:** the **sold run block** start (Blocking starts): usually a down block for a typical 1 s. Locked 2026-12-05.
- **Stem:** none: he slips off the block and releases across the formation, away from the run fake's flow. Locked 2026-12-05.
- **Break:** none: he climbs gradually across the field. Locked 2026-12-05.
- **Catch spot:** a typical 5-8 deep on the far side, near the flat (est.). Locked 2026-12-05.
- **After the break:** keeps running toward the far sideline. Locked 2026-12-05.
- **Timing:** delayed, off play-action. Locked 2026-12-05.
- **Spacing:** set by the concept. Locked 2026-12-05.
- **Variants:** **Deep leak**: climbs to a typical 15-20 on the far side instead (est.). Locked 2026-12-05.
- **Route savvy:** none. Locked 2026-12-05.
- **Options:** none. Locked 2026-12-05.
- **Card:** a white block T (the sold down block), then the magenta release across the formation (Rob 2026-12-05;
  proposals/leak-draft.svg). Locked 2026-12-05.
- **Sim:** not built.
- **Plays:** none in the library yet (boot and play-action).
- **Sources:** USA Football (FB leak-out); future_routes.md.

## Options
**What an option is** (Rob 2026-12-05): any combination of routes. An option is a shared stem, a read, and one
branch for each answer to the read; each branch is any route we have, or a sit. A play can build any combination
(#129: an option exists only when the play draws it). The named options below are **examples** we can reference,
not routes of their own; their locked fields stay as written. The small options in each route's Options field
(the Seam's Sit under a cap, the Drag's Sit vs zone, the Stutter drag) are options of the same kind.

### Example: Standard option (Y-option)
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** typical: 5 ("never deeper"), aimed at the inside shoulder of the defender over him. Locked 2026-12-04.
- **Break:** decided at 5, three branches (the route is the option; the card draws the sit solid, the out and in
  dashed, as the back's option at 5). Locked 2026-12-04.
  - **Sit vs zone:** settles in the window facing the QB.
  - **Out vs inside leverage** (man): breaks flat to the sideline, 0 deg.
  - **In vs outside leverage** (man): breaks flat inside, 0 deg.
- **Catch spot:** typical 5 deep. Locked 2026-12-04.
- **After the break:** sits on the sit; on the out or in keeps running away from his man. Locked 2026-12-04.
- **Timing:** typical rhythm; the ball off the 5th step under centre (3rd from the gun), no reset. Locked 2026-12-04.
- **Spacing:** set by the concept. Locked 2026-12-04.
- **Variants:**
  - **Option slant** (Rob 2026-12-04): sit vs zone, out vs inside leverage, **slant vs outside leverage** (the
    slant's 30 deg break from the top of the stem).
- **Route savvy:** none (Rob 2026-12-04). Locked 2026-12-04.
- **Options:** built into the route (the branches above). The **return** (fake in, back out), the second answer vs
  man, is its own route for later.
  - *The trigger:* read at 5: **zone**, the defender over him drops with his eyes on the QB; **man**, he is on him,
    and his leverage (inside or outside) picks the break.
  - *A wrong read:* sitting against man, his man sits on him; breaking into the defender's leverage, the throw is
    contested.
- **Card:** the sit solid, the out and in (or slant) dashed.
- **Sim:** Option `{6,0}`, the break decided at 5, matches. Option slant not built.
- **Plays:** Y-option; Four Verticals' back (the same option from the backfield).
- **Sources:** winwiththepass H/Y option (?p=1553) and Stick/Arrow (?p=105); Wilhite Y-stick; Bleacher Report
  1794262; Stanford Daily stick concept; FirstDown PlayBook stick route; Throw Deep stick concept.

### Example: Stick
A named option (Rob 2026-12-05; was its own route, Rob 2026-12-04).
- **Release:** N/A. Locked 2026-12-04.
- **Stem:** typical: 5, straight. (No defender landmark: against Cover 2 the flat defender is the corner; Rob
  2026-12-04.) Locked 2026-12-04.
- **Break:** decided at the top of the stem, **three branches** (Rob 2026-12-04; the card draws the hitch solid,
  the two outs dashed). Locked 2026-12-04.
  - **Hitch** (vs zone, a window right where he stops): turns back to face the QB at 5 and sits.
  - **Out and sit** (vs zone, a defender over the hitch spot): turns out at 5 and sits in the window between the
    hook defender and the flat defender, facing the QB.
  - **Out** (vs man): turns out at 5 toward the sideline and keeps running, away from his man.
- **Catch spot:** typical 5 deep. Locked 2026-12-04.
- **After the break:** sits on the hitch and the out-and-sit; keeps running on the out. Locked 2026-12-04.
- **Timing:** typical quick (one step from the gun). Locked 2026-12-04.
- **Spacing:** set by the concept (the Stick concept: a flat outside it, a clear-out over it). Locked 2026-12-04.
- **Variants:** **Two-way stick** (Rob 2026-12-04): two branches only: **sit vs zone** (pivots away from the
  defender and settles, the ball on the shoulder away from him) and **out vs man** (turns out and stays on the
  move).
- **Route savvy:** none. Locked 2026-12-04.
- **Options:** built into the route (the three branches). *Trigger:* read at the top of the stem: **zone**, the
  defender over him drops with his eyes on the QB; then the hitch if the spot in front of him is open, the out and
  sit if a defender sits over it; **man**, a defender is on him: the out. *A wrong read:* sitting against man, his
  man sits on him; running the out against zone, he runs toward the flat defender. Locked 2026-12-04.
- **Card:** the hitch solid, the two outs dashed.
- **Sim:** not built (the sim's Option is the standard option).
- **Plays:** Stick (concept: flat, stick, clear-out; the QB reads the flat defender; for the Reads when reviewed).
- **Sources:** winwiththepass Stick/Arrow (?p=105); Stanford Daily stick concept; FirstDown PlayBook TE stick route
  and stick RPO; Throw Deep stick advanced variations; Bleacher Report 1794262.

### Example: Back's option (at 5)
Moved here from the back's jobs (Rob 2026-12-05: the jobs section holds only the jobs). Used in Four Verticals.
- Through the B gap to 5 over the ball; sits against zone (solid), breaks out against inside leverage and in
  against outside leverage (dashed). Locked 2026-12-04.

### Example: Seam read (G route)
Rob 2026-12-05: named the Seam read; a named option, not its own route. Not reviewed; every field Not set. Research: PSU back manual.
- A **free release** (not check-release; Rob 2026-12-05), then the Seam. The read is the linebacker over him:
  he blitzes, the Seam (the hot); he drops, a sit facing the QB in the space he left (est. 5-6).

## Blocking starts (Being built)
Rob 2026-12-05: a block before the route is a start, not part of the route: the same block can come before any
route (the Leak's sold down block could lead into a different route). Every blocking start is defined in the Runs
and Blocking Bible (#174) as well (the check-release's protection side in the Pass Rush and Protection Bible); here, what
it means for the route. Any player can have one; the back's are listed first.
- **Drawing:** a check is a **white block T**; a release is a **magenta** route from it. Locked 2026-12-04 (option B).
- **Check-release (the rule every back's route starts from):** Locked 2026-12-04. **The Pass Rush and Protection Bible
  (#174) is the source of truth for the back's protection job; more detail will come from it** (Rob 2026-12-04).
  - *What it is:* before his route the back helps protect. His **dual read** (two defenders) comes from the
    protection call: in a six-man slide, the two on the side the line doesn't slide to (e.g. the Mike and the Sam);
    calls can change it (a "base" call gives the line the linebackers and the back the defensive back; a "Tom" call
    sends him to the other side).
  - *The read:* if one of the two blitzes he blocks him; **if both come he typically takes the inside one and the QB
    is hot** to that side and throws quickly; a blitzer from outside the slide side is the QB's sight adjustment.
  - *When he releases:* as soon as his dual shows coverage (a defender who has to cover a receiver isn't a blitz
    threat); about 1 s is typical (est.), not a fixed wait. A blitzer from the line arrives fast; one from depth
    leaves more time.
  - *Tags a play can add:* **free release** (no check, straight into the route; also the hot) and **stay** (he
    blocks the whole play).
  - *A wrong read:* releasing early, the blitzer comes free at the QB; holding too long, his route is late and the
    checkdown isn't there.
  - *The card:* a white block T, then the magenta release.
  - *Sources:* J.T. O'Sullivan, The QB School, "How do NFL Quarterbacks Understand Pass Protection?" (transcript
    notes: research_notes/Pass protection QB view/notes.md); 1985 49ers playbook (summary).
  - *Sim:* not built (backs either block or run a route).
- **The starts, and nothing else here** (Rob 2026-12-05): **check-release**, **free release**, **stay**, and
  (Rob 2026-12-05) the **sold run block** (the Leak's start: a down block or similar for a typical 1 s, then the
  release) and the **shown pass block**, called the **Delay** (a pass set for a typical 1-1.5 s, then the release).
  A play names the start, then the route (e.g. "check-release, then the Swing"); the routes live in their own entries. The
  sim has no check-release yet (play data for later).

## Sim fixes waiting to send (Tweaks and fixes)
Rob 2026-12-05: collected here and sent together on his word; not sent yet.
- **Stick-nod:** the vertical leg bends slightly inside, ending about a yard inside of where the nod ended (it now
  drifts half a yard outside).
- **Bubble:** the arc ends at the catch, a typical 1 behind the line and 4-5 outside, then straight upfield (it now
  drifts out to 25 wide by 6 deep).
- **Running back screen:** check the one-second set is timed before he slides out (it isn't in the path).
- **Names:** the Whip and Zig in your stage-5 new routes are now the **Return** and its **Inside return** variant.

## Future routes (not in the sim yet)
Rob 2026-12-05: the routes the sim already runs are reviewed first; these wait until then. Each gets the full field
list when it is reviewed; until then every field is Not set and the line below is research only (est. where no
source gives a number). The Comeback keeps its place above (not reviewed, not in the sim). Research:
research_notes/Route tree and route combinations/future_routes.md (2026-12-05).

### Standard routes
Part of the commonly taught tree, or a family run across many concepts.

**Specialty routes** (Rob 2026-12-05: their own category; not double moves)
- **Settle (settle over the ball):** (Rob 2026-12-05: a hook over the ball; any blocking start can come before
  it. The Delay is only the start, under Blocking starts. Its own route, not a Curl variant: it doesn't work back
  to the QB.) Up through the nearest open gap into the middle, settling over the ball at a typical 5-8, turning to
  face the QB. The back's checkdown is check-release, then the Settle. Used in Slant-flat. Drawing:
  proposals/delay-draft.svg (the Delay start, then the Settle). Locked 2026-12-05 (Rob).

**Screens** (Rob 2026-12-05: the Pop pass and the Pipe are plays, not routes; removed)
- **WR screen (Now, quick, hitch screen):** (Rob 2026-12-05; Locked 2026-12-05) one step back, a typical 1 yd, and that's
  it; caught a typical 1 behind where he lined up, an immediate throw. Card: a little arrow back 1 yd, its head
  pointing toward the middle of the field at 0 deg, no in-breaking line, yellow (not a block) (proposals/wr-screen-draft.svg).
- **Tunnel screen:** (Rob 2026-12-05; Locked 2026-12-05) a 1 yd fake upfield to sell a route, then sharply back
  down to 1 behind the line and flat along the line toward the QB (0 deg); caught 1 behind the line, 5 inside his
  alignment, in stride, then turns upfield into the lane. The blocking tunnel and the quick throw (often off a run
  fake) belong to the play. Card: yellow (proposals/tunnel-screen-draft.svg).
- **Jailbreak screen:** a receiver screen with the line releasing outside to lead.
- **Middle screen (slip):** slips behind the line toward the middle; the line releases up the middle.

### One-offs
Tricks, single-concept or single-play routes, or rare: kept for completeness, not part of the tree.
- **Dover:** a deep in-breaking route with three moves at the top (one system's).
- **Double out:** out, up, out again; "hard to run and rarely used".
- **Dig-and-go, return-and-go, sail-and-go:** double moves off those routes (unsourced).
- **Throwback:** flow goes one way, he releases late the other for a throw back across the field.
- **Back's seam:** a back straight up the seam; rare.
- **Shovel pass** and the **Utah pass** (its overhand version): a toss to a player crossing just behind the line.
- **TE screen:** the running back screen with the tight end catching.
- **Crack screen:** the outside receiver cracks inside; the slot catches behind it (unsourced).
- **QB throwback screen** and the **tackle lateral screen:** trick plays.
- **Dino:** no public source; not adopted unless one turns up.

### Other names for routes we have
Whip, Pivot, Escape or Jerk = Return; Zig or Shark = the Return's Inside return variant; Hook or Sit = Curl; Flag = Corner;
Fly or Streak = Go; Square out = Deep out; Shoot = the back's Flat (Arrow); Juke, Two-way go or Adjuster =
Standard option; Follow = Angle (Texas) (disputed); HB choice = the back's option; Post-sit = Post-curl; Big post =
Post; Under = Drag (Rob 2026-12-05); G route or Get open = Seam read (Rob 2026-12-05). Mesh is a concept and the hot route a rule, not routes.

### Choice routes
Rob 2026-12-05: choice routes as a whole get their own definition, with a lot of depth, reviewed last. Research so
far: the run-and-shoot choice releases vertically and reads the defender over him (out, glance or skinny post, or
go against cloud, man or no deep help); the HB choice is the back's version on the hook defender. The name clashes
with our Standard option, which is settled separately. Every field Not set.

# Part 2: Concepts

Routes combined, and the QB's read (Rob 2026-12-05). Each concept's routes live in Part 1.

## Fields each concept's read carries
| Field | What it says |
|---|---|
| Plays | the base play and its option plays |
| Drop and timing | the QB's drop (from the gun or under centre) and when he throws |
| Key defender | the man or shell the QB reads |
| Progression | the order, and what sends him from one read to the next or skips one |
| Checkdown | the last throw, usually the back |
| Hot | the throw against a blitz, if any |
| Pump | a drawn pump, if any: its target and the throw it opens (Rob 2026-12-08; the QB can also pump on his own, Person Bible, play fake) |
| The back | protect, check-release (and to where), or a route |

**The QB under pressure:** ruled in Part 4 (Rob 2026-12-07).

**Open items for concepts and the throw:** moved to the Define section at the end of this file (2026-12-10).

## Concept reads (Being built)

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
- **The back:** check-release, then the Settle (a future route). Drafted.

### Dagger (Dagger, Dagger Bend)
- **Drop and timing:** about 3 steps from the gun (the sim uses "deep"). Locked 2026-12-04 (sent to Tweaks and
  fixes).
- **Progression:** the dig, then the drag under it off the hook defender, then the curl; **the seam is only an
  opportunity throw** (it clears). Locked 2026-12-04 (sent to Tweaks and fixes). The sim reads the seam first today.
- **Key defender:** the hook defender (the high-low). Drafted.
- **Checkdown:** the back's swing. Drafted. **Hot:** Not set.
- **The back:** check-release, then the Swing. Drafted.

# Part 3: Passing plays

Rob 2026-12-05: each passing play in the library: its formation, the concept it runs, each player's route or
blocking start, the drawn options and the card. Filled as each play is reviewed (#167); until then the plays are
in the Concepts part.

## Still to review (in #167's order)
Y-option, Stick-nod, Curl-flat, Mesh, PA cross, Boot, Bubble, RB screen, Outs, Jet Flood. Working research for
each is in `proposals/167-play-visuals/turf/pass/research-notes.md`.

# Part 4: The QB under pressure

**Locked 2026-12-07** (Rob, from #184: "I never scoped this", so re-proposed whole). The computer QB only; a user
playing QB in 3D makes these calls himself. Every number [Tunable]; **no perfect choices at any
rating** (about 90% right at best at 99). Replaces today's pressure mode (qbread.cpp:705; the classic QB's copy at
passplay.cpp:1599), which scanned all five receivers at once with perfect sight.

## Getting in and out
- **In:** once his felt heat reaches his breaking point (pocket presence: felt heat 0.5).
- **Out:** once the heat stays below about 0.35 for 0.3 s (so he doesn't flicker in and out each tick).
- **Coming out in the pocket** (he slid or stepped up): back to his drawn reads, but only a read still live (its
  window not yet passed); otherwise the next live look in the order below, or the checkdown.
- **Out of the pocket** (he escaped or scrambled): his drawn reads are over for good (Rob 2026-12-07: a man chased
  out of the pocket doesn't go back to a read from long ago). He's in the **scramble drill** (#173) until the
  play ends: calm, with his normal bar; under heat, with the under-fire bar and the choices below. Until #173 is
  written: the receivers on the side he's rolling to, nearest first, each look with the same time and miss.

## Where his eyes go
An ordered list of looks, one at a time, not the whole field at once (Rob 2026-12-07):
1. **The man he was already looking at**, with an easier bar (a window about 0.3 m smaller than normal).
2. **The hot**, if the concept draws one and it's live.
3. **The checkdown**, the drawn outlet (usually the back).
4. **The rest of his side's routes, one at a time**, nearest first, then the other side if the play lasts.

Each look takes his progressions switch time (0.15 / 0.22 / 0.32 / 0.42 s at 99 / 75 / 50 / 30) and carries his
progressions window miss, both ways (±0.32 / 0.7 / 1.1 / 1.42 m). Moving can cost him the look (pocket
presence: eyes downfield).

## The choice on each look
- **Throw first:** if the window he judges clears his under-fire bar (pocket presence: 1.6 / 1.35 / 1.0 / 0.75 m,
  ±0.3 m each time), he throws.
- **Otherwise a weighted pick of three** (Rob 2026-12-07: not a fixed order):
  - **Extend** (escape, then the scramble drill or the scramble): leans on an open lane, his scramble tendency,
    his speed, and the situation (a 3rd-and-long needs yards).
  - **Throw it away:** leans on the rush on him with no lane, his throw-away tendency, and a legal spot (see
    grounding).
  - **Eat it** (its own choice, Rob 2026-12-07): he goes down protecting the ball. Leans on no lane and no legal
    throw-away, and on a sack hurting less than a turnover (a field goal already in range, a lead late).
- **Pocket presence sets how often the pick is the right one** (90 / 80 / 65 / 50%, as for his move); otherwise
  he takes one of the other two.

## The throw
- **Accuracy** is throw under pressure's (worse if he's hit as he throws); on the move after an escape, throw on
  the run's.
- No perfect throws or choices: even a 99 sometimes forces one or passes up an open man (the bar's ±0.3 m and the
  window miss).

## Intentional grounding (a called penalty)
Ruled Rob 2026-12-07 (checked against the NFL rule): **a pass thrown under pressure (he's in pressure mode, facing
a sack) with no eligible receiver within 10 yd of where it lands** (the 10 yd stands in for the rule's "vicinity
of an eligible receiver"; a defender isn't one). **No pressure, no grounding:** a ball far off target from a
miscommunication with his receiver is just an incompletion (Rob 2026-12-07: why the rule is worded that way).
**Not grounding when:**
- he's **outside the tackle box** (any part of him or the ball past the tackle's spot) **and the ball reaches the
  line of scrimmage** (out of bounds counts);
- he's **hit once his arm is moving forward** and the hit changes the throw (a hit before the throw starts
  doesn't excuse it);
- it's a **spike** to stop the clock.

**Penalty:** loss of down and 10 yards from the previous spot; loss of down at the spot if that's more than 10
yards back; a **safety** if he throws from his own end zone. Logged today, never called.

## Sacks
- **Slipping a sack** at arm's reach is break sack's.
- **Strip sacks**, the **throw-away at a receiver's feet** and **avoiding a safety**: to expand (Part 2's notes).

## Who owns what
| Part | Owner |
|---|---|
| When he gets in, the moves, his eyes while moving, the bar, the pick (extend, throw it away, eat it) | Pocket presence |
| The time per look, the window miss | Progressions |
| Which side (the coverage) | Reading the defense |
| Accuracy | Throw under pressure; throw on the run |
| Shaking off a sack (a rusher with a hand on him) | Break sack |
| How quickly he reacts | Trigger |
| How much he likes each pick | The scramble and throw-away tendencies |

Code changes: proposals/184-code-changes.md (items 90–95).

---

# Define
Three lists (bibles-index.md): **Terms** (each goes into the [glossary](glossary.md)), **Rules** (behavior not yet
ruled) and **Measures** (a number needing a definition or a way to measure it). Moved here from Part 2 on 2026-12-10,
wording unchanged.

### Terms
- None waiting; stem, break, concept, progression, high-low, checkdown and hot are in the glossary's first fill.

### Rules

**To expand: read types** (Rob 2026-12-07, from #184 progressions; not yet defined). The bible needs a part on read
types as a whole, and each concept a **Read type** field once it's written:
- **Half-field reads:** he picks a side at the snap and works only that side's steps, then the checkdown. The sim
  does this today for symmetric concepts (`choose_side`: underneath defenders, the safety's shade, the rotated
  safety, the concept's preference; noisy by pre-snap); one-sided concepts (Dagger, Mesh) set the side themselves.
- **Full-field reads:** a progression that crosses the field.
- **The step types the sim already runs** (passplay.h:369): high-low, out-in, vertical, seam, lane-dig, one-on-one
  (iso), plain progression, go route; keyed by geometry (the flat, curl or hook defender, the Mike, the corner,
  the post safety, the strong safety).
- Also to cover: what a "read" counts as for progressions (his last drawn read, not a fixed third or fourth), and
  when he looks at the whole field (pressure, the clock, max protection, his star, the hot).

**To expand: read length tied to the route, concept and stem** (Rob 2026-12-10; not yet defined). How long the QB
stays on each read should come from the play, not only from his progressions switch time (Part 4):
- **The route:** a read lasts until that route's break is due and it either opens or doesn't (a slant's read is
  short; a dig or a deep over's waits for the break).
- **The concept:** each step's timing set by the concept (a high-low waits for the underneath defender to commit;
  a quick game gives each read a beat).
- **The stem:** a longer or deeper stem pushes the read back to match it (a 12 yd dig is read later than a 6 yd
  in), so the QB's eyes arrive as the break does, tied to his drop (the concept's drop and timing field).
- To cover with it: a new **Read timing** field (per step) in the concept fields table, how his progressions and
  anticipation move him early or late against it, and what happens when he's early (staring down an unbroken
  route) or late (the window closing).

**To expand: under pressure, three more** (Rob 2026-12-07, from the pressure re-proposal; not yet defined):
- **Strip sacks:** holding on to the ball as he's hit from behind or on the throwing arm. **The QB's side is ruled**
  (Person Bible, ball security, 2026-12-08: the strip sack rolls against his ball security); still to expand here: a
  two-hand tuck when he senses the rush. The rusher's side (the chop or rip) is the Pass Rush and Protection Bible's
  and the Tackling Bible's (#179).
- **The throw-away at a receiver's feet:** throwing it away near a receiver (legal from inside the tackle box)
  rather than out of bounds; when he picks it, and the risk of it being caught by a defender.
- **Avoiding a safety:** the QB deep in his own end zone: a quicker trigger to throw it away, not bailing deeper
  from the rush, eating it in the field of play rather than in the end zone.

**Nice to have: weather on the ball** (Rob 2026-12-07, from #184 arm strength: too granular for now). Wind, rain
and cold on the ball's flight and the grip; a wobbly ball. Not planned.

**To tune: the fastball catch penalty** (Rob 2026-12-07, from #184 arm strength). Today a ball arriving faster than
24 m/s (54 mph) costs the catch 2.5 points (passplay.cpp:2379), and the computer QB throws everything at full
speed, so strong arms pay it on many throws. Re-tune it to bite only on **really short throws** (a ball rifled at a
receiver a few yards away), once short bullets come out softer than his top speed.

**To play-test: bullet speed by distance** (Rob 2026-12-07, from #184 arm strength). A bullet isn't full effort at
every range: about 80% of his top speed at 5 yd, rising to full by about 20 yd, set automatically for the computer
QB and the user alike (the user picks only the ball: bullet, touch or lob). The curve needs play-testing.

**To expand: the catch's costs, a full review and rework** (Rob 2026-12-08, from #184 ball tracking; not yet reviewed). Three parts of the
catch roll that need their own ruling here:
- **The placement cost** (passplay.cpp:2380, 0.07 × (1 − placed)², by how far from his body the ball arrives; the
  edge of reach is now acrobatic catch's table, Person Bible 2026-12-08).
- **The adjustment cost** (passplay.cpp:2381, 0.09 × (off − 0.6 m), capped 0.30, by how far the ball lands from
  the QB's aim; × acrobatic catch, and deep × 1.6 × ball tracking). Proposed in passing: measure his **late
  correction** (the throw's error plus his own misread of the spot) as a smooth curve, no free zone or cap.
- **Speed after the catch** (passplay.cpp:2391, 35% to 95% of his velocity lost by the catch's difficulty; a route
  runner keeps more in stride).

### Measures
- The **To tune** and **To play-test** items above are measures waiting for numbers (the fastball penalty's range,
  bullet speed by distance).

# Tunables and calibration
Each route's distances and choice chances and every Part 4 number are [Tunable], listed in
[tunable-and-calibration-index.md](tunable-and-calibration-index.md).

# Cross-references
Points to: Person (routes, progressions, pocket presence, the passing ratings), Defense (the coverages each concept
attacks), Offense (Protection, Passing and Catching). Pointed to from: the Offense Bible, Situational Football.

# Code changes
Sim fixes waiting to send (Part 1, "Sim fixes waiting to send") and
[proposals/184-code-changes.md](proposals/184-code-changes.md) (items 90–95, Part 4).

# Change log
Dated inline on each route, concept and Part. 2026-12-10: given the bible layout (branches, Define; the open items
moved from Part 2; Rob).
