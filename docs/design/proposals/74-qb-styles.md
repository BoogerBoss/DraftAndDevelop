# #74 Tendencies and styles, every position (with #75) — proposal

_Status: **approved by Rob 2026-11-22**, all nine, A4 with all six pushes. Q3's fuller list of style names goes to #70.
Proposal written 2026-11-21. **#75 (tendencies for every position) merged in** so
every position's tendencies follow one model (Rob 2026-11-21). Every number is a
placeholder to tune. The sim's QB realism brief waits on this for tendencies. Later: the style label is replaced by
#108's one play style (#70 Q1, 2026-11-30); drift (A4) is replaced by #137 (2026-12-03). body updated to the answers
2026-12-03 (proposal review)._

## Where things stand
- **15 tendencies are designed** (02 2a): playstyle sliders, not quality, fogged and revealed by tape as scout notes.
- **Archetypes are designed** (02): derived from ratings plus tendencies (QB: Pocket passer, Field general,
  Gunslinger, Scrambler, Dual threat; every position has its list), so they're already the style labels.
  _Superseded by #70 (2026-11-30): each player has one play style, #108's (built from ratings, with a few tendencies
  in its weights). #74's separate tendency style list leaves the data._
- **The sim reads 6 of the 15:** aggression (defenders and the QB), shoots gaps, willingness, reach for it, patience
  (runners), and partly bounce and fair catch. **Not read:** ball hawk, throws deep, scramble, throw away, hit or
  wrap, seeks contact, goes over the middle, goes for sack. The QB's four use league-average placeholders.
- **Scales differ:** the sim holds tendencies on 0–100; everything else in the person model is 1–20.
- The sim's mind traits (consistency off days, concentration, clutch) are already in games; this proposal doesn't
  touch them.

## Principles
1. **Ratings are how well; tendencies are what he chooses.** A tendency never adds quality. It changes his choices
   and the spread of outcomes; his ratings decide whether the choice works.
2. **One model for every tendency:** the same scale, the same seeding, drift, game-plan and display rules.
3. **Styles emerge.** The play style (#108) is read from the numbers, never set.
4. **One person model.** Seeded by who he is, drifting slowly like personality.
5. **Coaching matters, within reason.** A game plan can lean him; it can't rewrite him.

## Part A: the one model

### A1. Scale
**1–20 like every other person number** (10 = neither end). The sim converts at its boundary (0–100 today).

### A2. Every tendency: the choice it makes, the ratings that decide if it works
| Tendency (one end ↔ other) | Read for | The choice | Whether it works (ratings) | In the sim today |
|---|---|---|---|---|
| **Aggression** (commits early ↔ waits to confirm) | QB, defenders | how early and how hard he commits: the QB how tight a window he'll throw into; a defender how early he jumps his read | QB: decisions, anticipation; defenders: play recognition, zone / man coverage | yes |
| **Throws deep** (looks deep ↔ checks down) | QB | how long he looks downfield before the checkdown | progressions, deep accuracy, arm | placeholder |
| **Scramble** (takes off ↔ stays in) | QB | leaving the pocket to run | speed, pocket presence | placeholder |
| **Throw away** (throws it away ↔ holds it) | QB | throwing it away or holding for a play | pocket presence, break sack | placeholder |
| **Ball hawk** (goes for the pick or strip ↔ safe swat, stays on top) | defenders | playing the ball vs playing safe | ball skills, hands, tackling | no |
| **Willingness** (takes on blocks head-on ↔ avoids, tackles at the ankles) | defenders, blockers | meeting contact square vs around it | strength, tackling, block shedding | yes |
| **Hit or wrap** (big hit ↔ wrap-up) | tacklers | the hit vs the secure tackle (fumbles forced vs missed tackles) | tackling, hit power | no |
| **Seeks contact** (fights for yards ↔ steps out, slides) | carriers, QB | lowering the shoulder vs avoiding contact | break tackle, trucking, ball security | no |
| **Reach for it** (reaches the ball out ↔ covers up) | carriers | stretching for the line vs securing the ball | ball security | yes |
| **Goes over the middle** (goes up for 50-50s ↔ shies from contact) | receivers | contested catches and middle routes | hands, catch in traffic | no |
| **Patience** (waits for the hole ↔ hits it downhill) | runners | pressing the run track vs going now | vision | yes |
| **Bounce** (bounces outside ↔ stays inside) | runners | cutting outside vs taking what's there | vision, speed | partly |
| **Shoots gaps** (plays in the backfield ↔ stays home) | defensive linemen, LBs | gambling on the gap vs reading | play recognition, block shedding | yes |
| **Goes for sack** (hunts sacks ↔ stays in his rush lane) | pass rushers | the sack vs rush discipline (lanes, contain) | pass-rush moves, speed | no |
| **Fair catch** (fair-catches ↔ returns everything) | returners | the safe catch vs the return | vision, ball security | partly |

_Every player carries all of these (#137, #163); "Read for" says whose play uses each._

So a Gunslinger with poor decisions throws picks, with great decisions makes big plays; a ball-hawk safety with poor
ball skills gives up big plays, with great ones gets interceptions. **Same ratings, different tendencies → different
stat lines, similar value.**

### A3. Where they come from
Seeded at creation from his **archetype nudge** (prospect type, 02 P8), **personality**, **body** and **background**
(#68), plus noise. One pattern for all:
- **Personality:** competitiveness and ego push the bold end (aggression, ball hawk, throws deep, goes for sack, seeks
  contact, shoots gaps); professionalism and resilience push the disciplined end (throw away, stays in his lane,
  waits to confirm, wrap-up).
- **Body (measurables only, not skill ratings):** speed pushes scramble and bounce; height and weight push seeks
  contact and willingness. _Ruled 2026-12-06 in person-bible.md: height pushes no tendency; weight pushes seeks contact only (+1 per 10 lb over his group's average)._
- **Background:** his college scheme (an air-raid QB throws deep, a gap-scheme back is downhill).
- **Never from his ratings or his best role** (Rob 2026-11-22). Speed and size are his body, not his ratings, so a fast
  QB leans toward scrambling but his skill at it plays no part. A deep-ball receiver can still be the one who shies
  from the middle; a strong-armed QB can still be a checkdown man.
- **The leans are odds, not rules.** Personality, body and background together move a tendency only part of the way
  (placeholder: about half its spread); the rest is his own. So **about 1 in 4 players has at least one tendency
  clearly against type** (placeholder; a soak check): the hothead who wraps up, the burner who never bounces it outside.
  Scouts find these the hard way, and they make the best scout notes.
- **By chance, not by rule:** nobody is picked to be against type. Each tendency = 10 + his lean (capped ±5) + his own
  roll, kept to 1–20. The roll is a bell curve, not a flat ±3: about two in three land within ±3, about one in twenty
  beyond ±6, so a big roll can beat the lean and the ends (1 and 20) are reachable but rare. Every player has all the tendencies (#137); counting the six
  or so his position reads, roughly one player in four ends up with one landing well away from his lean. The soak check only confirms the odds give that.

### A3b. Seeding examples (all numbers placeholders)
| Player | What pushes | Lean + roll → tendency | Label | How it plays out |
|---|---|---|---|---|
| **QB, air-raid college, competitive 17, ego 15, professionalism 8, slow (4.95)** | bold personality, air raid, no speed | Throws deep +5, roll +1 → **16** · Aggression +3, roll −4 → **9** · Scramble −2, roll 0 → **8** · Throw away −1, roll −3 → **6** | **Gunslinger** | He looks deep and holds the ball to find it, but waits for windows to open. Decisions 15: average throw ~9 yd, interceptions ~2.5 %, plenty of big plays. Same tendencies with decisions 7: more sacks from holding it, interceptions ~3.5 %. |
| **Safety, competitive 18, ego 16 (against type)** | bold personality pushes ball hawk | Ball hawk +4, roll **−8** → **6** · Aggression +3, roll −1 → **12** | **Centre fielder** | Everyone expects a gambler; he stays on top. Few interceptions (1–2 a season), very few big plays allowed. Scouts' first note "jumps routes" turns out wrong once the tape comes in. |
| **RB, 5'9" 195, fast (4.38), gap-scheme college, professionalism 15** | speed pushes bounce; gap scheme pushes downhill | Bounce +2, roll +6 → **18** · Patience −2, roll −1 → **7** · Seeks contact −2, roll +1 → **9** · Reach for it −1, roll 0 → **9** | **Home-run hitter** | He bounces outside a lot. Vision 16: ~4.8 yards a carry with many long runs. Vision 8: lots of runs for a loss, ~3.9 a carry, the odd 60-yarder. |
| **WR, 6'4" 225, competitiveness 7 (against type)** | size pushes the middle, low competitiveness pulls away | Goes over the middle 0, roll **−6** → **4** | **Perimeter receiver** | Built to win 50-50s and has good hands in traffic, but avoids the middle and contested balls. Few catches there; fits a vertical outside-route scheme, poor fit for a slot-heavy West Coast offence. |

The ratings never set the tendency; they only decide how well the choice works out. (The Label column uses the
dropped tendency style names as shorthand only; the shown label is his #108 play style, #70.)

### A4. Drift
_Superseded by #137 (2026-12-03): drift is continuous (decimals, a little every week), each tendency is a Body or
Judgement type with its own age shape, there is no ±1 a season cap and no career limit, and tendency work is a
training option. The table below is kept for the reasoning; build from #137._
Every off-season, each tendency moves by the sum of the pushes below, **capped at ±1 a season** (placeholder), with
a small roll so two similar players don't move in step. Over a ten-year career that's a few points, not a new player.

| Push | Direction | Why | Size (placeholder) |
|---|---|---|---|
| **Experience** | toward the disciplined end: aggression down (waits to confirm), throw away up, shoots gaps and goes for sack down, hit or wrap toward wrap, reach for it toward covering up, fair catch up | film, coaching and mistakes teach him; mental ratings grow alongside | about −0.3 a season through his mid-20s, little after 30 |
| **Body** | speed falling → scramble and bounce down; weight up → seeks contact and willingness up | he can't get outside any more, so he stops trying | follows his measurables' change |
| **Coaching** | toward his position coach's and coordinator's style (defined by #95 T4, 2026-11-26: for a shared tendency, toward the coach's own value; otherwise toward the unit's game-plan dial) | daily teaching; scaled by **his coachability** and **the coach's influence** (02's "how strongly players drift toward the staff") | up to about ±0.5 |
| **Habit from the game plan** | toward where the unit's dial sat most of the season | a season of "Take shots" makes him a bit more of a shot-taker | up to about ±0.3 |
| **His personality** | toward the lean his current personality gives | if his ego grows or his competitiveness fades (personality drifts, 02 #19), his choices follow | a small pull, about 10 % of the gap a season, so against-type players mostly stay against type |
| **Injuries** | a major leg injury → scramble and bounce down; repeated head or rib injuries → seeks contact and goes over the middle down | real players change after getting hurt | one step, on the injury, by odds |

**Results never flip him.** A bad game changes mood and confidence for a game or two, never the tendency; a season of
interceptions moves him only through his coaches (they coach it out of him, by coachability).
### A5. The game plan's lean
- **Game plan dials by unit** (placeholders): QB **Play it safe ↔ Take shots**; defence **Disciplined ↔ Gamble**
  (aggression, ball hawk, shoots gaps, goes for sack); ball carriers **Protect the ball ↔ Fight for yards** (reach for
  it, seeks contact); returners **Safe ↔ Take chances** (fair catch). Situation defaults (protect a lead, two-minute).
- **His effective tendency** = his own, moved toward the plan by up to about ±3 (placeholder), scaled by two things
  (Rob 2026-11-22):
  - **His coachability:** how far he's willing to follow.
  - **The game-plan coach's game preparation** (the coach holding that side's "Game plan" duty, §7 workload applied):
    how well the plan is taught and installed that week. A great preparer gets the full ±3 from a coachable player; a
    poor one gets maybe half.
  - Placeholder: reach = 3 × (coachability share) × (game-preparation share), each share running about 0.4 at 1 to
    1.0 at 20.
  - High ego with low coachability sometimes freelances back (odds, logged as a coach's note).
- Delegated: the coordinators set the dials from the opponent report and the score.

### A6. Styles shown
- **One play style per player: #108's** (#70 Q1, 2026-11-30; this replaces Rob's 2026-11-22 "style label from
  tendencies only"). It shows on the card as overall · position · play style. There's no separate tendency style
  label. Scouts can still note a mismatch ("throws like he has a bigger arm than he does").
- **Your own players:** tendencies as words on the two-ended scales. **Others and prospects:** scout notes, fogged,
  possibly wrong ("leans gunslinger", "jumps routes").
- **Style stats** beside the tendencies in the Profile, so you can check the scouts (QB: average throw depth,
  scramble rate, throwaways, time to throw; defenders: missed tackles, forced fumbles, interceptions and big plays
  allowed; runners: yards before contact, outside runs; returners: fair-catch rate).

### A7. How teams value a style
- **Tendencies have no value of their own.** They matter through **scheme fit** (each scheme lists the tendencies it
  wants, read directly (#70): Air Raid a deep thrower; a Tampa 2 a disciplined, wrap-up defence; a gap scheme a downhill back) and
  **production** (#9's projection reads what he does in the sim).
- GMs (#44) value what fits their head coach's schemes; scouts report styles through the fog.

### A8. What the sim builds (after approval)
- The 1–20 scale at the boundary; the 8 unread tendencies (the QB's four from research 12 §9; the rest by A2's
  choices); the game-plan dials and coachability scaling; style stat profiles checked against real spreads.
- Order: the QB's four first (with its QB realism brief), then defence (ball hawk, hit or wrap, goes for sack), then
  carriers and receivers (seeks contact, over the middle).

## Part B: screens
- **Player page:** tendencies (words or scout notes) and style stats in the Profile; the play style on the card
  (#108).
- **Game plan:** the unit dials, each with a one-line note of how far the players will follow.
- **Scouting reports:** style notes and scheme fit.

## Soak checks
| Check | Target (placeholder; to source) |
|---|---|
| QB average throw depth among starters | about the real range (roughly 6.5–9.5 yd) |
| Interceptions by QB aggression | high-aggression QBs higher, low lower, within real ranges |
| Scramble rate by scramble tendency | high-scramble QBs several times low-scramble QBs |
| Defenders: ball hawks | more interceptions and more big plays allowed |
| Tacklers: hitters vs wrappers | more forced fumbles and more missed tackles |
| Same ratings, different tendencies | different stat lines, similar points a game |
| Against type | about 1 in 4 players has at least one tendency clearly against his personality, body or background |
| Plan followed | most of the time; low-coachability, high-ego players freelance a little |

## Questions for Rob
1. **One model for all 15 tendencies**: ratings are how well, tendencies what he chooses, with the A2 table?
   _Recommend yes._
2. **1–20 scale** for tendencies, like the rest of the person model? _Recommend yes._
3. **Style label from tendencies only**, just the name? _Recommend yes._ _Superseded by #70 Q1 (2026-11-30): one
   play style per player, #108's._
4. **Seeded from personality, body, prospect type and background as odds**, never from his ratings or best role,
   with about 1 in 4 players against type somewhere (A3)? _Recommend yes._
5. **Drift (A4):** which pushes to keep? Experience, body, coaching, habit from the game plan, his personality,
   injuries. _Recommend all six; results never move him directly._ _Superseded by #137 (2026-12-03)._
6. **Game-plan dials by unit** moving players up to about ±3, scaled by his coachability **and** the game-plan
   coach's game preparation, with occasional freelancing?
   _Recommend yes._
7. **Value only through scheme fit and production**? _Recommend yes._
8. **Style stats on the player page**? _Recommend yes._
9. **Sim order:** QB first, then defence, then carriers and receivers? _Recommend yes._
