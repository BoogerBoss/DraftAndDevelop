# #74 Tendencies and styles, every position (with #75) — proposal

_Status: proposal for Rob's review (2026-11-21). Next in line. **#75 (tendencies for every position) merged in** so
every position's tendencies follow one model (Rob 2026-11-21). Not current until approved. Every number is a
placeholder to tune. The sim's QB realism brief waits on this for tendencies._

## Where things stand
- **15 tendencies are designed** (02 2a): playstyle sliders, not quality, fogged and revealed by tape as scout notes.
- **Archetypes are designed** (02): derived from ratings plus tendencies (QB: Pocket passer, Field general,
  Gunslinger, Scrambler, Dual threat; every position has its list), so they're already the style labels.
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
3. **Styles emerge.** Archetype labels are read from the numbers, never set.
4. **One person model.** Seeded by who he is, drifting slowly like personality.
5. **Coaching matters, within reason.** A game plan can lean him; it can't rewrite him.

## Part A: the one model

### A1. Scale
**1–20 like every other person number** (10 = neither end). The sim converts at its boundary (0–100 today).

### A2. Every tendency: the choice it makes, the ratings that decide if it works
| Tendency (one end ↔ other) | Who | The choice | Whether it works (ratings) | In the sim today |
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
| **Goes for sack** (freelances ↔ stays in his rush lane) | pass rushers | the sack vs rush discipline (lanes, contain) | pass-rush moves, speed | no |
| **Fair catch** (fair-catches ↔ returns everything) | returners | the safe catch vs the return | vision, ball security | partly |

So a Gunslinger with poor decisions throws picks, with great decisions makes big plays; a ball-hawk safety with poor
ball skills gives up big plays, with great ones gets interceptions. **Same ratings, different tendencies → different
stat lines, similar value.**

### A3. Where they come from
Seeded at creation from his **archetype nudge** (prospect type, 02 P8), **personality**, **body** and **background**
(#68), plus noise. One pattern for all:
- **Personality:** competitiveness and ego push the bold end (aggression, ball hawk, throws deep, goes for sack, seeks
  contact, shoots gaps); professionalism and resilience push the disciplined end (throw away, stays in his lane,
  waits to confirm, wrap-up).
- **Body:** speed pushes scramble and bounce; size and strength push seeks contact and willingness; a big arm pushes
  throws deep.
- **Background:** his college scheme (an air-raid QB throws deep, a gap-scheme back is downhill).

### A4. Drift
- **Slow, per season, capped** (placeholder ±1 a season on 1–20).
- **Age and experience:** veterans drift toward the disciplined end; speed-based tendencies (scramble, bounce) fall as
  speed declines.
- **Coaching:** toward his position coach's and coordinator's preferred style, scaled by his **coachability** (02's
  drift toward staff personality, same rule).
- **Results never flip him:** a bad game changes mood and confidence for a game or two, never the tendency.

### A5. The game plan's lean
- **Game plan dials by unit** (placeholders): QB **Play it safe ↔ Take shots**; defence **Disciplined ↔ Gamble**
  (aggression, ball hawk, shoots gaps, goes for sack); ball carriers **Protect the ball ↔ Fight for yards** (reach for
  it, seeks contact); returners **Safe ↔ Take chances** (fair catch). Situation defaults (protect a lead, two-minute).
- **His effective tendency** = his own, moved toward the plan by up to about ±3 (placeholder), scaled by
  **coachability**; high ego with low coachability sometimes freelances back (odds, logged as a coach's note).
- Delegated: the coordinators set the dials from the opponent report and the score.

### A6. Styles shown
- **Archetypes are the style labels** (02's lists; names for #70), derived from ratings plus tendencies, recalculated
  as they move.
- **Your own players:** tendencies as words on the two-ended scales. **Others and prospects:** scout notes, fogged,
  possibly wrong ("leans gunslinger", "jumps routes").
- **Style stats** beside the label on the player page, so you can check the scouts (QB: average throw depth,
  scramble rate, throwaways, time to throw; defenders: missed tackles, forced fumbles, interceptions and big plays
  allowed; runners: yards before contact, outside runs; returners: fair-catch rate).

### A7. How teams value a style
- **Tendencies have no value of their own.** They matter through **scheme fit** (each scheme lists the styles it
  wants: Air Raid a deep thrower; a Tampa 2 a disciplined, wrap-up defence; a gap scheme a downhill back) and
  **production** (#9's projection reads what he does in the sim).
- GMs (#44) value what fits their head coach's schemes; scouts report styles through the fog.

### A8. What the sim builds (after approval)
- The 1–20 scale at the boundary; the 8 unread tendencies (the QB's four from research 12 §9; the rest by A2's
  choices); the game-plan dials and coachability scaling; style stat profiles checked against real spreads.
- Order: the QB's four first (with its QB realism brief), then defence (ball hawk, hit or wrap, goes for sack), then
  carriers and receivers (seeks contact, over the middle).

## Part B: screens
- **Player page:** tendencies (words or scout notes), the style label and style stats in the Profile.
- **Game plan:** the unit dials, each with a one-line note of how far the players will follow.
- **Scouting reports:** style notes and scheme fit.

## Soak checks
| Check | Target (placeholder; to source) |
|---|---|
| QB average throw depth among starters | about the real range (roughly 6.5–9.5 yd) |
| Interceptions by QB style | gunslingers higher, game managers lower, within real ranges |
| Scramble rate by QB style | scramblers several times pocket passers |
| Defenders: ball hawks | more interceptions and more big plays allowed |
| Tacklers: hitters vs wrappers | more forced fumbles and more missed tackles |
| Same ratings, different tendencies | different stat lines, similar points a game |
| Plan followed | most of the time; low-coachability, high-ego players freelance a little |

## Questions for Rob
1. **One model for all 15 tendencies**: ratings are how well, tendencies what he chooses, with the A2 table?
   _Recommend yes._
2. **1–20 scale** for tendencies, like the rest of the person model? _Recommend yes._
3. **Archetypes are the style labels** (derived, recalculated)? _Recommend yes._
4. **Seeded from personality, body, archetype and background** (A3)? _Recommend yes._
5. **Slow drift** with age, experience and coaching, never from single results? _Recommend yes._
6. **Game-plan dials by unit** moving players up to about ±3, scaled by coachability, with occasional freelancing?
   _Recommend yes._
7. **Value only through scheme fit and production**? _Recommend yes._
8. **Style stats on the player page**? _Recommend yes._
9. **Sim order:** QB first, then defence, then carriers and receivers? _Recommend yes._
