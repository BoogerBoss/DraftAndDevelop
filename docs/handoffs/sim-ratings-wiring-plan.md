# Wiring plan: every rating into the sim (#89)

_Sim session, 2026-11-23. Answers `docs/handoffs/sim-ratings-wiring.md`. Nothing here is built yet: Rob approves
the plan (and the order) first._

## Where things stand
- **22 card ratings never reach the sim:** agility, change of direction, jumping reach, toughness, recovery, scheme
  discipline, leadership, throw on the run, throw under pressure, play fake, break sack, release speed, stiff arm,
  catch in traffic, hand fighting, lead block, double teams, zone coverage, coverage footwork, flip hips, route
  squeeze, long snap. (Toughness and leadership stay in "Later", as the brief says.)
- **About 15 are averaged** in `sim_team.h`: the three route depths, pass and run blocking, anticipation with play
  recognition / finding space / pre-snap, interceptions with breakups, the five jukes, speed with acceleration (rushers),
  speed rush with technique rush, and the QB's split.
- **Found while mapping:** eight tendencies the sim already plays are never sent by management: ball hawk, hit or
  wrap, seeks contact, fair catch, patience, bounce, goes for sack, over the middle. In games, every player plays them at "neither
  end". (A first draft said over the middle wasn't in the sim; it is, as `over_middle`.)

## How each step is built
- A new rating arrives as "not supplied" (-1) and plays as today's blend until management sends it. Each step
  lands without moving the even league, the way the QB split did.
- Each step comes with tests, a rulebook entry, a tuning run, the fast-mode check, an Unreal build and a commit.
- Each step also gets the rating-effect check: raise one player's rating by 20 and measure what it should move.

Cost: **S** = small (an existing rule reads the new rating), **M** = medium (a rule changes shape or several places
change), **New** = a new mechanic.

## Step 0: plumbing (do first)
| Item | Where | Cost |
|---|---|---|
| The rating-effect test: `tune --ratingeffect N`. For each rating, one starter at +20 on even teams; reports the effect size and fails a rating that moves nothing. Reuses the position-impact runner. | tools/tune | M |
| Send the eight tendencies the sim already plays | sim_team.h | S |
| **The ratings index** in docs/rulebook.md: one table of all 79 ratings (names as 02-people.md and #89, coverage recognition for finding space, Leg drive for trucking). Each row has the rating, a one-line meaning matching #89's appendix and Rob's definitions, and "read in section N" or "not wired yet (#89 step X)". It's updated in the same commit as every wiring step, so Rob can see what's live at a glance. | docs/rulebook.md | S |

## Tier 1, in the order I'd build it
| # | Item | Where it's read | Cost | Notes |
|---|---|---|---|---|
| A | **Zone coverage** (2), **coverage recognition for catchers** (3, replaces finding space), **coverage footwork and flip hips** (18, 19, moved up) | Zone defenders' drops, landmarks, handoffs and breaks on the throw read zone coverage, not today's anticipation and recognition blend. Man defenders: transition time (backpedal to break) reads coverage footwork; the turn on a vertical or double move reads flip hips; man coverage keeps positioning and how close he trails. Receivers, tight ends and backs read coverage recognition: the right branch of an option route, throttling down and settling in a zone window, staying on the move against man. | M | **Built with the coverage-tightening step that's next anyway.** All of it touches the same zone and man rules at the break, so one tuning pass covers it. |
| B | **Throw under pressure** (4), **release speed** (7), **pocket presence redefined** (8), **the QB's coverage recognition** | The "man in his face" accuracy penalty reads throw under pressure (today it reads pocket presence). The ball-out time (fixed 0.25 s today) reads release speed: about 0.20-0.32 s. Pocket presence keeps only the move choice: step up / slide / leave, toward his protection, by the right lane. Coverage recognition takes over the QB's post-snap read (seeing man or zone, the rotation, the disguise), which picks the side and concept and lets him expect his receiver's branch. Play recognition stops being a QB rating. Progressions = working it: first to second to third to checkdown, on time, in order, without locking on. Pre-snap keeps everything before the snap. | M | Splitting the penalty out first gives pocket presence its clean meaning. Fits the pass-timing work. |
| C | **Small splits:** routes by depth, anticipation alone, breakups vs interceptions, recovery, the linemen's and centre's pre-snap alone (11, 10, 9) | Route sharpness reads the depth of the route being run. Anticipation is no longer blended. At the catch point, a defender's breakup chance reads breakups and a pick reads interceptions. Energy regained between plays reads recovery, while stamina stays the cost of a play. Linemen's protection pickup reads pre-snap. | S each | One batch, one commit per split. |
| D | **Pass vs run blocking** (11) | Blockers get two rating sets; the sim picks one by play type. Pass block power = the punch (an early win that knocks the rusher off his path; the Punch counter exists). Run block power = drive. | M | Blockers' anchor moves to the card's Anchor (item 20) in the same step. |
| E | **The moving-throw state** + **throw on the run** (5) | New: a throw while the QB's feet are moving. The threshold is low, so a drifting throw counts too. Accuracy and velocity read throw on the run, scaled by how fast he's moving. Today only a scramble gets an "on the run" penalty, and it reads plain accuracy. | New | Also applies to you playing QB in Unreal: throwing on the move gets harder for a poor rater. |
| F | **Play fake** (6) + **pump fakes** | Play action: how long defenders bite reads the QB's play fake beside their own recognition. Pump fake (new): the AI QB pumps at a sitting defender; deep and zone defenders react by their recognition and the QB's play fake. | S (PA) + New (pump) | **The pump needs a controller button** in Unreal. I'd propose one when we get there. |
| G | **Scheme discipline** (1) | Odds of a bust, per play: a route cut short of its drawn depth, losing contain or leaving home on a boot or reverse, a run fit out of its gap, a lineman's missed assignment. | M-New | The sim's old "discipline" (the hidden penalty proneness) is renamed `penalties` so the two never mix. |
| H | **MLB / safety pre-snap calls** (9) | New: the Mike's and safeties' calls. When low, odds of an alignment error (a defender lined up wrong, or a missed check against motion). | New | |
| I | **Freelancing and loafing odds** (12) | New per-player odds from management. Loafing: a play at reduced effort (speed and drive about x0.85, no finishing). Freelancing, defenders only in v1: he plays his own read instead of the call (leaves his zone to jump a route, or shoots a gap off his fit). | New | |

## Tier 2
| # | Item | Where | Cost | Notes |
|---|---|---|---|---|
| 20 | Anchor for blockers | Bridge only: read the card's Anchor, not pass block power. | S | Lands in D. |
| 17 | Catch in traffic | A catch with a defender closing reads it; spectacular catch narrows to acrobatic and off-target balls. | S | |
| 24 | Break sack | The QB's escape from a rusher with a hand on him (pocket.cpp). | S | |
| 25 | Break tackle / leg drive / stiff arm | The carrier's three moves read their own ratings; trucking becomes leg drive. | M | |
| 22 | Speed rush alone | The edge's arc and bend read speed rush. The moves (swim, spin, long arm) keep technique. | M | No speed / bend move exists today; the arc is that move. |
| 21 | Double teams | Run side: the combo roll (small). Pass rush against a double (new): double teams is a gate, not an average. Power rush only counts as far as double teams lets it, so low double teams with high power rush still gets crushed. | M | |
| 23 | Lead block | A fullback or tight end leading through the hole: the iso, power and kick-out blocks. | M | |
| 26, 27 | Hustle (finishing blocks, backside effort); blocking in space (screens, receivers on runs) | Existing block rules. | S each | |
| 16 | Jumping reach | The catch contest's height, breakups at the catch point, batted balls at the line, kick blocks. | M | |
| 13-15 | Agility, change of direction, acceleration | Body movement: quick lateral steps at low speed, turning at full speed, getting to speed. Read for everyone. | New, large | **The biggest retune:** it changes every player's body, so every tuning target needs re-checking. Last in the tier, on its own. |

## Tier 3
| # | Item | Where | Cost |
|---|---|---|---|
| 30 | Long snap | Snap time and the odd bad snap on punts and kicks. | S |
| 31 | Returns | Fielding cleanly (the muff odds read returns, not hands) and the fair-catch decision. | S |
| 32 | Jukes | Each move reads its own rating, by situation. | S |
| 28, 29 | Hand fighting, route squeeze | A downfield contest: while the corner wins, the receiver's top speed is capped at the corner's. | M |

## Proposed cuts, merges and redefinitions
- **No cuts.** Every rating gets a clear owner.
- **Overlap to watch: man coverage, coverage footwork, flip hips and agility** all act on the same moment, a man
  defender at the break. Each gets its own job:

  | Rating | Its job |
  |---|---|
  | Man coverage | Where he stands and how close he trails |
  | Coverage footwork | How fast he transitions |
  | Flip hips | The turn on verticals |
  | Agility | The body |

  The rating-effect test will show whether each still moves something on its own. The first three are built
  together in step A.
- **Coverage recognition vs play recognition vs anticipation** for the QB: coverage recognition is what he sees after
  the snap, progressions is how he works through it, and anticipation is throwing before the break.
- **Agility vs change of direction** may show small effects for most positions (they matter most for slots, backs,
  returners and corners). The test reports by position, so a small effect at guard isn't a failure.
- **The QB's `decisions`** (the old blend) stays only as the fallback.

## Agreed with the design session (2026-11-23)
- Coverage recognition replaces finding space (catchers and the QB); chemistry (#87) moves it.
- The double-teams gate; the low moving-throw threshold.
- Defenders-only freelancing; the `penalties` rename; the over-the-middle tendency (already in the sim: sent from the cards in step 0).
- The pump-fake button is proposed when we get there.
- Data: the sim session changes the labels ("Leg drive", "Hunts sacks"). The Management build makes the
  ratings.json key and group changes (finding space -> coverage recognition in Mental, double teams -> Run defence),
  since its practice, progression and position weights read them. The bridge reads `coverage_recognition` once
  that lands.

## Size
About 30 steps. Each step is one commit:
- Step 0: 2
- Tier 1: about 12
- Tier 2: about 10
- Tier 3: 4

The movement step (13-15) and the new mechanics (moving throws, pump fakes, busts, pre-snap calls, freelancing) take
the most work. The rest are mostly an existing rule reading a new number.

## Design calls found while building (Rob to decide)

- **The pump fake (step F, 2026-11-24).** The play-fake half of F is built (it stretches the play-action bite).
  The pump fake is a new AI decision with no NFL frequency target in the research, so it waits on these calls:
  1. **When the AI pumps:** for example, when his read is covered by a zone defender sitting in the window and
     the next read is behind that defender (a deep route over him, a double move). Or only on called
     double-move concepts?
  2. **How often:** what share of dropbacks should have a pump (a target to tune to)?
  3. **What it costs:** how long the pump takes (about 0.25-0.35 s), and whether he can pump twice.
  4. **Who reacts and how:** zone and deep defenders whose eyes are on the QB break toward the pump as if it
     were a throw, with odds set by their recognition against his play fake. Man defenders ignore it?
  5. **The controller button** for a human QB in Unreal (held off as you asked).
- **How much a pass bust should hurt (step G, 2026-11-24).** Busts are built (rulebook 34): routes cut short,
  missed pickups, run fits out of their gap, contain lost on a boot. The run fits cost the defence (+0.16 yards a
  carry at scheme 30), but the pass busts barely cost the offence: the QB sees a short route and goes elsewhere,
  and pickups only matter against a blitz. Two choices would make them bite:
  1. **A timing throw to the drawn spot:** on an anticipation throw (before the break) the QB throws to where the
     route should be, so a busted route is an incompletion or a pick.
  2. **A blown base block:** a lineman's bust can also be the wrong man in his base protection, freeing his own
     rusher (today only his pickup is missed). This would be a big swing (a free rusher is often a sack), so the
     odds would need a target.
- **The defence's check against motion (step H, 2026-11-24).** The Mike's and safeties' calls are built as
  alignment errors (rulebook 35). A missed check against motion isn't: motion only tells the QB man or zone today,
  and no defender adjusts to it (a man defender travelling, a zone bumping over). The defence's motion
  adjustments come first; then a poor caller can miss them.

- **Tier 2 status (2026-11-24).** Built: 17 catch in traffic (5a30012), 24 break sack (85d5638), 25 break
  tackle / leg drive / stiff arm (39e4fde), 22 speed rush (56aeccb), 21 double teams (a6b7059), 23 lead block
  (23f5df3), 26-27 hustle and blocking in space (448f6be), 16 jumping reach (6a45136). Left: 13-15, below.
- **Agility, change of direction and acceleration (13-15).** Held for Rob: this changes every player's body, so
  every tuning target moves. The calls first:
  1. **What each moves in the body:** acceleration = how fast he gets to top speed (his drive force at low speed);
     change of direction = how much speed he keeps through a cut at full speed (traction / turn rate); agility =
     quick lateral steps at low speed (the jukes' and a mirror's first step). Is that the split you want?
  2. **Who reads them:** everyone (linemen too, for pulls and the rush's get-off), or the skill players first?
  3. **How wide:** how much faster to top speed is a 99 than a 50 (e.g. 0.3 s over 10 yd)?
  4. **The retune:** today speed and "speed + acceleration" (rushers) carry all of it. Splitting them means
     re-tuning yards a carry, separation and sacks afterwards - one step on its own, with a full league check.
- **Movement step status (2026-11-30): built** (Rob's four answers via the design session). Acceleration, agility and
  change of direction shape everyone's push running free (rulebook 39); management sends them against the league's
  mean at his position; the jump cut folds in agility; the tackle miss floor moves with the carrier's juke and the
  tackling (rulebook 18). League check (`mgmt/tests/test_movement_league.cpp`, 256 games each way): points level, yards
  a carry 4.37 -> 4.46, sacks 2.32 -> 2.60 a team-game, completion 66.3% -> 65.0% - all inside the NFL ranges.
  Agility and the jump cut still move a back's yards by under 0.03 at +20 (few tackles turn on them). The fast-mode
  check fails on passing (yards an attempt 7.35 full / 7.07 fast) with or without this step: it drifted since
  2026-11-22, a look of its own.
- **Not built, found in tier 2:** batted balls at the line and kick blocks as contests (jumping reach reads only the
  catch point; kicks block at a flat rate); a tight end's lead (H-back iso, kick-out: tight ends seal, so lead
  block is the fullback's only).
- **The bubble screen (found in 26-27).** 1.3 yards an attempt in the play test, and its stalk blocks barely matter
  (blocking in space 30 / 95 moves it 0.01). Its stalkers seldom wall the man who makes the tackle. Worth a look
  of its own.

- **Tier 3 status (2026-11-25).** All built: 30 long snap (fd9df65), 31 returns (34ce2b8), 32 jukes (67474cf),
  28-29 hand fighting and route squeeze (06fe746).
- **Tier 3 findings.**
  - **At game level, three ratings move nothing measurable at +20:**
    - Returns: at 75 a returner already misjudges little, and lost muffs are rare (a muff is only lost with a
      coverer within 3 yd).
    - Jump cut: a tackler near the line arrives under control, and the miss chance sits at its 2% floor.
    - Route squeeze: with even speeds the defender mirrors his man, so the cap only bites against a faster receiver.
  - **Jump cut and the movement step:** its natural home is the cut in the hole, which belongs with the movement
    ratings (13-15). Worth folding into that design.
  - **The 2% miss floor:** the tackle model's floor hides every carrier rating near the line, not just the jump
    cut. Worth a look when the movement step retunes carries.
  - **Long snap:** +20 takes 0.019 missed field goals a game off (t 2.6). Bad snaps only happen below 75.
- **Not built, found in tier 3:**
  - Special-teams tackles and returns in the per-player stats (rulebook 32).
  - The route squeeze's sideline pin: today it's a speed cap anywhere downfield.
