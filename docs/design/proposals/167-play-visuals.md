# #167 Play visuals — scope

_Status: **scoping 2026-12-04** (Rob: "looking at the design of an individual play visually to establish design and
rules and consistency"). Comes before #138's plays are written, and before #139 and #142; feeds #148's diagrams.
**#168 (the in-game look) merged in, Rob 2026-12-04.** The first sample sheet is `167-play-visuals/smash-sample.svg` (a PNG of it is alongside), drawn straight from
data/plays. Every number here is a placeholder._

## What exists today
- **The play format and 24 plays** (data/plays, #138 milestone 1): 13 pass concepts and 11 runs ported from the old
  C++, with a checker (`tune --playcheck`). Most of the new fields are still empty (motion, play-action looks,
  protection, hot and sight routes, option branches, second plays, tags).
- **Route shapes** are fixed waypoints in yards from the receiver's spot (rulebook 13), mirrored by side.
- **Play art in the 3D game** (3D step 4, the play-call screen): cards with a diagram per play. They show routes
  only; no blocks, read, key or timing; receivers are lettered A B X Y while the data names slots; long routes run
  off the card (Dagger's drag).
- **No drawing standard, and no design rules** beyond the checker's legality checks.

## What #167 is
A pass over the plays **one at a time, drawn from the data**, so you judge each play by looking at it. Each comment
becomes one of three things:
1. **A drawing rule:** what every drawn play shows (symbols, labels, what a card shows vs the full sheet), and **how
   it looks in the 3D game** (part B).
2. **A design rule:** what makes a play well formed. Each becomes a check in #138's playbook checker, so no later
   play can break it.
3. **A data fix:** a play that's wrong (a depth, a spot, a read) is fixed in data/plays.

The sheets are drawn **from the data by a small script**, never by hand, so the drawing can't drift from what the
sim plays. Unreal's cards (#148) follow the same drawing rules later.

## The sample sheet: Smash
What one sheet shows (draft): to-scale field, line of scrimmage and line to gain; the line with pass protection;
the QB's drop; each route with an arrow; coverage conversions dashed; the read order as red numbers; the earliest
throw time at each break; the read key (the flat defender); the checkdown and its time; a title block (family,
formation, personnel, drop, read time, the play's one-line read).

**What drawing Smash already shows:**
- **Two read definitions disagree.** The red numbers come from `progression` (the classic QB's order: corner,
  corner, hitch, hitch, back). The read engine uses `steps` (corner or hitch on one side off the flat defender,
  then the other hitch). A sheet must show one read; the two should be one in the data. _Design rule candidate._
- **The corner as drawn runs to 28 yards.** That is what it does against man or Cover 0; against two-high it
  flattens at about 16, against one-high it pushes to 24. The drawn default is the rarest case. _Which branch is
  drawn solid?_
- **Labels:** the data names slots (outside, slot, slot away); players and coaches think in letters (X, Y, Z, H or F,
  R). The sheet uses draft letters.
- **Landmarks are in yards from his spot,** so the same route lands in different places from a tight split and a
  wide one. Real routes aim at landmarks (the numbers, the hash, the sideline's 6 yards). _Design rule candidate._
- **The line has no splits or set** drawn; the hash marks are placeholders.

## Part B. The look in the 3D game (was #168)
**Rob 2026-12-04: step back and start with colours and dashes, in the 3D game's style, not a paper sheet.**
- **Decided:** routes are **thick** solid lines; **options** (option routes' branches, and coverage conversions) are
  **dashed**; blocks keep the short T end; the QB's drop stays dotted.
- **The look follows the call screen as built** (3D step 4: FootballPlayCall, FootballCallBook): dark turf with faint
  5-yard lines, the blue line of scrimmage, gold routes, orange run paths, light blocks, players as small rings with
  letters, defenders as red crosses. Sample: `167-play-visuals/smash-card.png` (drawn from the data by
  `draw_card.py`). The earlier white sheet (`smash-sample.png`) is set aside.
- **Changed in the sample from the game today:** routes thicker (3 px, was 2), options dashed thinner; the line to
  gain added as a faint solid line (dashed would read as an option); read order as small gold-ringed numbers; earliest
  throw times in light blue; the read key as the defender's red cross. Motion is still open.
- **Colour edits (Rob 2026-12-04):** the **first read in orange** (its route and number), the other routes gold;
  the **turf a lighter grass green**; a new **chip and release** colour (cyan: the chip with its T, then the release
  as a route). Following from those: run paths stay orange but only appear on runs, which have no first read; the
  earliest-throw times and the read key were made brighter to read on the lighter turf.
- **Revised (Rob 2026-12-04):** **no read-order numbers**, and **every route yellow** (the orange first read is
  dropped). The light grass washes out the yellow, so the turf is open again: six options in `turf-options.png`
  (light grass, the game's dark green, mid green, deep muted green, grey-green, slate blue).
- **Turf: grey-green chalkboard, #3a4a42** (Rob 2026-12-04).
- **Which branch is solid is open (Q3).** The white sheet drew the data's route solid (Smash's corner to 28 yards,
  what it runs against man); the card drew the two-high flatten solid as Q3 recommends, before Rob had answered.
- **The data holds only "corner"** (Rob asked 2026-12-04): the 28-yard shape is the sim's route table, and the
  flatten and push are coded for every corner (routes.cpp), against #129's rule that a route converts only when the
  play draws it as an option. **Research pass on Smash's corner (2026-12-04, six published coaching write-ups):**
  - **Stem:** 10–12 yards (Fisher's LSU smash: 12 yards or 8 steps), aiming at the front pylon (the back pylon
    inside the 20). **Caught about 14–20 yards** (a flat line drive about 14, lofted about 20). **No source has it
    running to 28.**
  - **Most sources keep the corner fixed** and change only the QB's read (the hitch-corner high-low off the
    corner); five of six.
  - **Only one converts it** (Fisher): vs **Cover 2** the corner stays high, off the safety; vs **Cover 3** (corner
    even or deeper) he **sits down** about a yard outside his alignment (a curl); vs **quarters** a sit-down if the
    corner stays high, the corner if he's low; vs **man** he never sits, he runs the corner and **flattens or
    steepens by the defender's leverage** (flatter when the defender is high on his shoulder).
  - **Flattening** is by the deep defender's leverage (over and outside) or the QB bending it away from a Cover 2
    safety, not a fixed two-high rule. **Pushing deeper against one-high has no support**; against Cover 3 the
    corner bails over it and the hitch is the throw.
  - Sources: winwiththepass.com/smash; wrwr.substack.com "It's time to smash the competition"; emorywilhite.substack.com
    "Two ways to run the Smash concept"; American Football Monthly "Smash" (Jimbo Fisher); throwdeeppublishing.com
    smash concept; glazierclinics.com "Basic passing concepts: Smash". Coaching concepts only, no data used.
  - **So the sim's three branches are not confirmed.** Candidate for Smash's data: a corner to the front pylon caught
    about 14–20 (drawn solid), with one drawn option branch, sit down vs a deep corner (Cover 3, high quarters
    corner), dashed; the angle against man set by leverage, not drawn. **Approved by Rob 2026-12-04 (Q10)**; the card
    now draws it. This also settles what is solid: **the route as the play writes it is solid; only the branches the
    play draws are dashed** (replaces Q3's "most common branch solid").
- **Line look (Rob 2026-12-04, "looks good"):** the pale lines lacked colour and contrast, so: a saturated
  gold-yellow (#ffd60a) for routes, a bright cyan (#00e5ff) for chip and release (**now magenta, #ff4fd8**: Rob 2026-12-04, to keep clear of other games' play art; options tried in `turf/pass/sf-chip-colours.png`), a stronger orange (#ff8a1f) for run
  paths, pure white players and blocks; **routes 5 px**, dashed options 2.6 px; every coloured line has a **thin
  near-black outline** (#0b0f0d) and **a soft glow** in its own colour underneath; **arrowheads keep their outline
  over their own line** (a hitch's head turns back over its stem and must not blend in). Drawn by `draw_card.py`
  with look "both". Options tried: `contrast-options.png`, `glow-and-outline.png`.
- **Angular, desaturated (Rob 2026-12-04):** tried sharp filled triangle heads; **reverted to the rounder open
  arrowheads** (Rob). Route corners stay mitred (square). The turf's desaturation is open: six levels from #3a4a42
  to pure grey #424242 in `desaturation-levels.png`.
- **A real field, dimmed (Rob 2026-12-04: "look like a real field from a lines and numbers standpoint but also be
  dim"):** dark muted turf (#26302a) with faint 5-yard mowing stripes, darker out of bounds, the sidelines, 5-yard
  lines, hash and sideline ticks every yard, numbers every 10 yards facing their sideline with the arrows toward the
  nearer goal, all in white at about 13–20 % so the routes stand out. The card is placed on the field (the sample's
  ball is on the own 35). Sample: `field-dim.png`. **Hash width matches the pro field (Rob 2026-12-04):** hashes
  18 ft 6 in apart (±3.08 yd from the middle), 70 ft 9 in from each sideline, so the sample's marks are already right.
  **Locked by Rob 2026-12-04.** Smash and Smash Sit redrawn on it (`smash.png`, `smash-sit.png`).
- **Motion, on a real play (Rob 2026-12-04):** **Jet Flood**, a new sample (no play in the library has motion yet):
  Z in jet motion in front of the QB, snapped as he passes, to the flat; H's out at 12 under X's go; Y's deep dig at
  15 behind; the back stays in. The motion is drawn **white and thinner** before the snap, with a **snap dot**, and
  his route **yellow** after it; three styles (zigzag, wavy, dotted) in `jet-flood-motion.png` (`draw_motion.py`).
  **Motion is dotted (Rob 2026-12-04):** a white dotted line (2.4 px, dark outline) ending in the snap dot. The QB's
  drop is also dotted but short, thinner (1.5 px), from the QB and without a snap dot, so the two stay apart.
- **Line to gain faded (Rob 2026-12-04):** the same yellow at **25 % opacity** (was 55 %), so it reads as a field
  marking and never competes with the routes.
- **Players and the line of scrimmage (Rob 2026-12-04):** the line of scrimmage is faded the same, to 25 %.
  Players are **filled white shapes with a thin dark edge, drawn over the routes**: a circle for receivers, backs,
  the QB and the line, a square for the centre, and **a diamond for a tight end** (approved by Rob 2026-12-04). Samples now show 11 personnel
  (the second slot is TE1): `smash.png`, `smash-sit.png`, `jet-flood.png`, `labels-sample.png`.
- **Two plays drawn (Rob 2026-12-04):** **Smash** (the corner, no option) and **Smash Sit** (the corner sits down
  against a deep corner), cards `smash.png` and `smash-sit.png`, saved as draft entries in `plays-draft.json` for the
  3d session to move into data/plays on Rob's word there.

The same drawing rules, styled for the game's screens: the call screen's cards (#148), the pre-snap view (#149) and
any play art in the management screens.
- **Colours by meaning, not by player:** one colour each for routes, blocks, motion, the read order, the read key,
  timing and the line to gain, kept the same on every screen. Colour-blind safe: every meaning also differs by line
  style or shape (dashed conversions, T-ended blocks, wavy motion), never colour alone.
- **Weights and styles:** the main route thick and solid; coverage branches thin and dashed; motion before the snap
  wavy or dotted; blocks short with a T end; pulls curved along their path; the QB's drop dotted.
- **Readable at card size:** the shortest route still visible; routes cropped at the card's edge with a mark, never
  running off it (Dagger today); labels sized to the card.
- **Field behind it:** to scale, the line of scrimmage, line to gain, hashes and numbers faint; on the pre-snap view
  drawn over the real field.
- **Team colours:** whether the offence's symbols take the team's colours, or stay neutral so meaning colours read.
- **Built in Unreal by the 3d session** from the same data and the same rules the sample script draws.

## Design rules to settle (candidates, one sheet at a time)
- **Spacing:** at the catch point, receivers on one side at least about 5 yards apart, and a concept's levels
  (high-low, in-out) at least about 4 yards apart.
- **Timing:** the drop matches the routes (quick: breaks at 5–6 yards; rhythm: 10–12; deep: 15+), and every read
  step's earliest throw falls after the QB is set.
- ~~**Landmarks:**~~ **Dropped (Rob 2026-12-04, Q4):** routes stay in yards from the spot. Boundary awareness is #170.
- **Protection:** blockers counted against likely rushers; a hot or sight route whenever six or more can come.
- **Room:** routes stay 3 m inside the sideline (rulebook 13) and settle short of the end line.
- **Completeness:** every player has a job, the read names every eligible once, and the play mirrors cleanly.
- **One read:** the drawn read order is the sim's read.

## Order
1. Settle the drawing standard on Smash (this sheet), first on paper, then its in-game look (part B) on the same play.
2. Draw the other 12 pass concepts and the 11 runs; fix what's wrong; turn each finding into a rule. **Concepts
   split by option (Rob 2026-12-04):** where a concept has a drawn option, it becomes two plays, the base and one
   named for the option (Smash and Smash Sit), each its own card.
3. One sheet for each new tag type as its milestone fills it: motion, the play-action looks, option routes, a
   protection call, a two-play call, a screen and an RPO.
4. The same for one defensive call (#139: front, coverage, pressure).
5. Then #138's plays are written to these rules, and the checker enforces them.

## Questions for Rob
- **Q1.** The sheet's style: standard coaching notation (circles, square centre, T for blocks, arrows, numbered
  reads), with timing and the read key in colour? _Recommend yes._
- **Q2. Answered (Rob 2026-12-04): generic position labels, not letters**: WR1, WR2, Slot1, Slot2, TE1, TE2, TE3,
  RB, FB (and so on), mapped from the data's slots and the call's personnel; labels drawn last with a dark edge so no
  route hides them. **Numbering follows the depth chart (Rob 2026-12-04):** a player's label is his depth-chart
  slot in the package called (WR1 is the depth chart's WR1, wherever the formation puts him), so the card and the
  depth chart name the same man the same way. Gaps found in data/roster/depth.json: the offence's slots are WR1,
  WR2, SLOT, TE, TE2, TE3, RB, FB; there is **no second slot or third receiver** (no 10-personnel package), and the
  first slot and tight end are "SLOT" and "TE", not Slot1 and TE1. Proposed: rename to SLOT1 and TE1, add SLOT2 (and
  WR3 if a package needs one) with a 10-personnel package (Q11; the management session's change).
  **Research, 10 personnel (2026-12-04, published explainers):** 10 personnel is one back, no tight end, four
  receivers. The four are told apart **by where they line up, not by rank**: two outside (the split end and the
  flanker) and two inside slots; the slots' names vary by system (H, Y, F or S; in some spread systems Y is an inside
  receiver, not a tight end). Public depth charts list receivers by alignment (left, right, slot), not WR1–WR4; no
  standard for a fourth receiver was found. So outside WR1, WR2 and inside SLOT1, SLOT2 follow the usual split.
  Sources: viqtorysports.com "X Y Z receivers explained"; fourvertsfootball.com "What does 10 personnel mean";
  Wikipedia "Personnel grouping"; pff.com "Studying wide receiver utilization"; lineups.com depth charts.
  **Rob 2026-12-04: labels are by depth-chart rank, as displayed**, so a play shows where your best players line up
  ("my number one receiver is on the left and my top slot is on the right"). WR1 is the top receiver on your depth
  chart, SLOT1 your top slot, TE1 your top tight end, whichever side the formation puts them on. The play data keeps
  its spots; the card fills each spot with the depth-chart rank the formation assigns to it, and a formation can say
  which side WR1 goes (boundary or field, left or right). **Q11 follows from this:** numbered slots and tight ends
  (SLOT1, SLOT2, TE1) and a 10-personnel package. Was: Letters on the sheet: X, Z, Y, H (or F), R as generic football letters, mapped from the data's slots?
  _Recommend yes._
- **Q3.** Coverage branches: draw the most common branch solid and the others dashed (for Smash's corner, the
  two-high flatten)? _Recommend yes._
- **Q4.** Routes aimed at landmarks (numbers, hash, sideline) instead of only yards from the spot? This changes the
  route shapes in the sim (the 3d session's work). _Recommend yes, as a design rule for new plays first._
  **Answered (Rob 2026-12-04): no landmarks;** routes stay in yards from the spot (paired hash seams, as in Hoss Y
  Juke, would sit too close on the pro field's narrow hashes). Staying in bounds and short of the end line goes to
  **#170 boundary awareness**.
- **Q5.** One read definition per play (the steps), with the classic order derived from it? _Recommend yes; the 3d
  session's change._ **Answered (Rob 2026-12-04): one read per play; no card shows progression numbers.**
- **Q6.** The order above: the existing 24 first, then one sheet per new tag, then defence? _Recommend yes._ **Approved 2026-12-04,** with concepts split by option (base and option plays).
- **Q7.** Who keeps the drawing script: it lives with these docs as a design aid now; the 3d session folds it into
  the debug view or `tune` later? _Recommend yes._ **Approved 2026-12-04.**
- **Q8.** The in-game look (part B): colours by meaning, with every meaning also told apart by line style or shape
  (colour-blind safe), and the same look on every screen? _Recommend yes._
- **Q9.** Team colours: keep play art neutral (meaning colours only), with the team's colour only on the title or
  frame? _Recommend yes._ **Approved 2026-12-04.**
- **Q10.** Smash's corner per the research: a corner to the front pylon caught about 14–20 yards (solid), with one
  drawn option branch, sit down against a deep corner (Cover 3, a high quarters corner) (dashed); against man the
  angle by the defender's leverage; the coded flatten and push removed from every other corner (#129's rule; the
  3d session's change)? _Recommend yes._ **Approved 2026-12-04.**
- **Q11.** Depth-chart slot names to match the cards: SLOT → SLOT1, TE → TE1, and a 10-personnel package adding
  SLOT2? _Recommend yes; the management session's change on Rob's word there._ **Approved 2026-12-04** (Rob: labels
  by depth-chart rank, "my top slot").
- **Q12.** What the small in-game card shows: the field at the real spot, the line of scrimmage and line to gain,
  players with depth-chart labels, routes, options, blocks, motion, the QB's drop, and the play's name, formation
  and personnel. Everything else (the read in words, throw times, the read key, what it beats) goes to #169's full
  view. _Recommend yes._ **Approved 2026-12-04; the read key goes on the full view only (#169),** and it needs a
  clearer form there: a bare red X marked "key" says too little (samples A–C in `turf/key-options.png`).
- **Q13.** The card follows the real ball: drawn at the actual yard line and hash, so near the goal line the end
  zone and end line show (ties to #170)? _Recommend yes._ **Approved 2026-12-04.**
- **Q14.** Long routes past the card's edge (Dagger's go, any deep ball): cropped at the edge with a small arrow
  mark, not shrunk to fit, so every card keeps one scale? _Recommend yes._ **Approved 2026-12-04.**
- **Q15.** Flipped calls: a play called to the other side is drawn flipped, labels moving with the players?
  _Recommend yes._ **Approved 2026-12-04.**
- **Q16.** Runs: draw a run sample next (Inside Zone and Power: the orange path, pulls curved along their path,
  each lineman's block) to lock the run look before the other plays? _Recommend yes._ **Approved 2026-12-04.**
  **Drawn 2026-12-04** (`draw_run.py`; `inside-zone` and `power` .svg and .png, comparison `turf/runs.png`): Inside Zone and
  Power left, spread, 10 personnel (the sim's runs are built for one back and no tight end), each block as the sim
  runs it (rulebook 16: zone doubles and the climb, cutoff; power's base, down, back block, hinge and the guard's
  pull and wrap). **The run look (Rob 2026-12-04):** the back's path orange, a touch thinner than a route (3.8 px),
  drawn over the blocks and **stopping short of the line, its arrow pointing at the gap he takes**; blocks white
  with a T end; the pull a curved white line behind the line; receivers' stalk blocks short T lines downfield.
  **No zoom:** run cards keep the pass cards' scale (a zoomed version was tried and turned down).
  **Line splits checked (published coaching sources, 2026-12-04):** base splits about 2 ft centre to guard and 3 ft
  guard to tackle (zone teams tighter, to about 1 ft; option, man and Air Raid teams 3-6 ft); with a lineman about
  2-2.5 ft wide (estimate) that is about 1.3-1.7 yd centre to centre, the tackle about 3 yd out. The sim's 1.53 yd
  (tackle 3.06) sits mid-range: no change. `draw_card.py`'s 1.2 yd moves to 1.53 when Smash is next redrawn.
  **Found:** inside zone's aiming point (1.5 yd) sits on the play-side guard (1.53 yd), not in a gap; the card points
  at the guard's outside hip (about 1.95 yd), the usual coaching aim. Moving the sim's number is the 3d session's
  change, on Rob's word there.
  **Trap drawn (2026-12-04,** `trap` .svg and .png): the backside guard's pull stops short of the play-side guard,
  its T aimed at the trapped tackle; the back's arrow stops just short of the puller's line. **No overlap (Rob
  2026-12-04):** where two lines would cross, the later one stops short. **Labels stay below every player (Rob
  2026-12-04):** the QB's too, nudged left of his drop (it was to his left); labels inside discs were tried
  (`turf/discs.png`) and turned down: the line's discs touch, cover the blocks' first steps, and long labels are
  unreadable at card size. All cards redrawn with this, the sim's 1.53 yd line spacing, and SLOT1 in capitals.
  **All six runs drawn (2026-12-04):** Outside Zone, Dive and Counter added (`outside-zone`, `dive`, `counter` .svg and
  .png). **Outside Zone (Rob 2026-12-04: flatter):** a flat stretch track aimed at the tackle's outside hip, still
  heading for the sideline; his reads (bounce outside, cut back) dashed were tried (`turf/oz.png`) and belong on
  #169's full view. The back lines up where the sim puts him (rulebook 16, Alignment): away from the hole, so Dive's
  back starts on the QB's left; on counter on the play side, a **same-side counter**; **the card is titled "Same side counter"** (Rob 2026-12-04; renaming the play in data/plays is the 3d session's, on Rob's word there): his counter
  step toward the QB, then back to the hole; no version with the back starting away and crossing the QB yet.
  Counter's two pullers: the guard kicks out the end, the tackle wraps and stops short of the kick. On run cards
  the QB's and RB's labels sit under their own circles (no drop to clear). **All runs are from the gun:** the sim
  has one formation (spread, QB 5 yd deep); under centre is for passes, play-action and the sneak only.
  **Pass concepts, one at a time (Rob 2026-12-04),** each checked against a research pass of published coaching sources
  (working notes in `turf/pass/research-notes.md`; general script `draw_pass.py`, 10 personnel).
  **Four Verticals (settled 2026-12-04):** three cards. *Four Verticals:* outside go, both seams straight up (no
  inside drift), the back's option at 5 over the ball (Rob, per the Air Raid original: through the B gap; sit vs zone
  solid, out vs inside leverage and in vs outside leverage dashed). *Four Verticals Bender:* SLOT1 only (Rob: two
  benders would run into each other) bends about 30 deg inside at 12, between the safeties at 18-20, **when the
  middle is open (two-high)**; against one-high he stays on the seam, away from the middle safety. *Four Verticals
  Stop:* the outside receivers stop at about 15 (an estimate; no source gives a depth) and come back 1-2 yd down the
  stem **when the corner bails or plays off with depth on top** (Cover 3, Cover 4, press-bail, off man); against a
  corner fighting for outside leverage (Cover 2) they stay on the go (the sim can't read a bailing corner yet: #171). **The sim has the seam read backwards** (it bends
  to the post vs one-high and sits at 13 vs two-high): part of #171, the 3d session's fix, with the drift, the back's route and the
  one-slot bender, on Rob's word there.
  **Slant-flat (drafted 2026-12-04, not yet settled):** slants a 3-yd stem then a sharp break **30 deg off the line**
  (Rob; coaching wants a flat break so a defender can't undercut it), caught 6-7 deep; the flats stop short of the
  slant's stem (no overlap); the back a **check-release** (the blitz check, a white block T, then the release in magenta
  up the A gap to settle at 5 over the ball facing the QB). **Chip and release is magenta (#ff4fd8)** (was cyan;
  Rob, to keep clear of other games' play art). The sim's slant breaks 45 deg (and the sight-route slant about 41):
  a prompt for Rob's bug-fix session (Tweaks and fixes) was given.
  **Dagger (drafted 2026-12-04, not yet settled):** two cards. *Dagger:* WR1 dig, a square-in at 15 (the main throw); SLOT1 seam
  straight up, clearing the middle; SLOT2 the sim's drag (release to 3, climbing to 6, then flat), **drawn short**,
  stopping about 2 yd before SLOT1's seam (the sim's route unchanged); WR2 curl at 12; the back a check-release
  (the blitz check a white block T, then a magenta swing to his side); deep drop. *Dagger Bend:* SLOT1 only bends to a
  skinny post inside the near safety at 10-12 **when the middle is open (two-high)**, dashed; vs one-high he stays
  on the seam. **Card rule: where two routes must cross, the deeper route is drawn behind** (the seam under the dig),
  unbroken (a break in the line was tried and turned down). **Sent to Tweaks and fixes (Rob):** the read order (dig,
  then the drag under it off the hook defender, then the curl; the seam only an opportunity throw; the sim reads the
  seam first) and the drop depth (research: about 3 steps from the gun; the sim's "deep"). The back's check-release
  is play data for later. **Check-release look (Rob 2026-12-04, option B):** the check is a white block T, like a
  lineman's block, and the release a magenta route from it; all magenta with a gap after the T was tried and turned
  down (the two blended at card size). The white T is also what tells a check apart: a white T means "block here
  first"; a sure chip-and-release stays all magenta.
- **Q17.** The design rules above (spacing, timing, protection, room, completeness): adopt them as the checker's
  rules now, with the numbers tuned as the 24 plays are drawn? _Recommend yes._ **Approved 2026-12-04.**

## Interactions
#138 play library and checker · #139 defensive calls · #142 play creator · #148 play-selection screen · #149
pre-play visuals · #129 option routes · #130 motion · #131 play-action looks · #136 protection · rulebook 13, 14,
17, 44.
