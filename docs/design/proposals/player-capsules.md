# Every player a capsule: bodies that stand, lean, lie down and dive (with the #184 sim and Unreal changes)

Status: **building** (Rob 2026-12-09, after the third review: "ready to build"). Branch capsules/build (worktree
.claude/worktrees/capsules, off uniform/c-tailored), a commit per step. Reviews: proposals/player-capsules-review-2026-12-09.md,
-review-2- and -review-3-2026-12-09.md. Rob: "the capsule work should be done together": falls,
dives and stepping over are one piece of work, because they're body shape, not defence rules. Rob 2026-12-09 (review
2, S3): the **#184 code list's sim and Unreal items** are released and built in this work too (Part 8). Its
management items went to the management session and are not in this proposal.

**The rule for every number** (reviews 1 and 2): anything that needs a number, a timing, a definition or a rating is
built with a plain starting value and assigned to its bible as "to define" (00-systems #197). The bible review sets
the real value. Every number here is a starting value and tunable.

## Words used here

- **Pile:** football's meaning, the scrum around a held carrier. Tacklers, blockers and the carrier, upright or
  leaning and engaged with each other. It moves under leg drive's pile push (Person Bible, Locked 2026-12-08).
  Nothing in this work turns a pile into a wall.
- **Body:** one player lying flat on the ground and engaged with no one.
- **Body stack:** two or more bodies lying on top of each other, higher than a runner's knee. The only wall to
  runners in this work.
- **Telling them apart:** engaged and not flat is a pile. Flat and engaged with no one is a body or a body stack. A
  player still falling or getting up is neither: he's an ordinary player you bump and push.
- **Space and contact** (review 2, S1): **space** is where bodies are and what they bump into (holes, lanes, what
  he crosses), and uses each player's real size. **Contact** is when a man is in reach to grab, sack, tackle, dive at
  or block another, and who wins it, and uses one fixed size for everyone.

## Why

The game treats every player as a circle about 2 ft across (radius 0.33-0.35 m), standing or not. Seen from above,
that's what an upright capsule looks like (what Madden and the engines use), so standing play is right. The circle is
wrong once a player is horizontal:

- **On the ground.** A fallen player stays a 2 ft circle, frozen where he fell, which nobody can push or cross. The
  animation lays him out about 6 ft long and slides him with the hit. Most of the drawn body isn't in the game:
  runners pass through drawn legs and bump into an invisible circle. In real football you can step over a man who's
  down; in the game you can't.
- **Hit players fall on their spot** (Rob 2026-12-09). The hit's momentum is thrown away (Part 2).
- **Diving.** A dive is decided on the spot: from up to 6.5 ft (2 m) beyond touching, he gets hands on the carrier at
  once or misses and is knocked down where he took off. He never leaves the ground. The picture lays him out 6 ft
  forward from a body that hasn't moved: the "barrier" Rob saw.

## Part 1. Every player is always a capsule

Rob: "shouldn't they always be a capsule", "they should be actually as tall as they are".

- One shape for everyone, all the time: a capsule with a **tilt**. Nothing switches shape; only the tilt changes.
- **His own size**, from his card (without a card, his position's average; height and arm length sent by #184 item 1):
  - **length:** his height (a 5-9 corner 5 ft 9 in, a 6-6 tackle 6 ft 6 in);
  - **width:** his shoulders, from his weight and position group (starting value: about 20 in for an average player);
  - **thickness lying down:** from his weight (starting value: 10-12 in);
  - **step height**, what he can step over: his knee (starting value: 28% of his height, 20 in for a 6 ft player).
  - Width, thickness and step height are new derived sizes: **Not set, to rule in the Person Bible.**
- **What the game uses is the shadow on the turf** (it plays the field seen from above):
  - **Upright:** a circle.
  - **Leaning** (falling, a stumble, a lunge): a short oval, stretched the way he leans.
  - **Flat** (on the ground, a diver laid out, a QB sliding): his full height long.
- **A top:** the capsule's height above the turf. Standing it's his height; flat, his thickness; in between as he tips.
  Bodies lying on top of each other stack.
- Falling over is the tilt going from upright to flat over the fall, so the shape grows smoothly with no snapping.
- **Arms are reach, not body** (Rob: "what about arms above head?"): the capsule runs head to feet. Arms don't block
  anyone, and a player lying with his arms out trips nobody with them. What arms do is reach (Part 7).
- One collision test for every pair, standing or not (a circle is a capsule with no length). Upright against upright
  gives exactly today's result.

### Size gives no edge in contact (review 2, S1; Rob 2026-12-09)

No advantage from arm length, height or width in blocking, shedding or rushing: a 6'2" defender with 99 block
shedding is still good against a 6'7" blocker with 80. Those are decided by their ratings. **Weight is the
exception:** mass at contact stays (Person Bible strength entry, Locked 2026-12-07: engagements are physics, momentum
first, then the push).

- The capsule's real size is for **space only**: bumping, holes, how much of a lane he fills, what he crosses.
- **Every contact decision measures from one fixed contact size for everyone** (starting value: 0.35 m, today's for
  most players; skill players' 0.33 m today, so their contact reach grows under an inch: measured). Width never
  changes when a block engages, when a grab or sack is in reach, or who wins.
- Today's game, checked (every place that adds two players' circles):

  | Where | What it decides | Kind | Uses |
  |---|---|---|---|
  | world.cpp:302 | which pairs are close enough to check for bumping | space | real size |
  | world.cpp:321 | two players bumping off each other | space | real size |
  | contact.cpp:259 | when the carrier sees a tackler coming and tries his juke | contact | fixed |
  | contact.cpp:534 | the tackle's extra miss from lunging at the edge of his reach | contact | fixed |
  | contact.cpp:655 | whether an AI defender is in range to dive | contact | fixed |
  | contact.cpp:693 | whether a teammate is closer (the dive is his) | contact | fixed |
  | contact.cpp:862 | a tackle attempt in reach; a blocked defender's free arm | contact | fixed |
  | contact.cpp:945 | who is touching the carrier (down by contact on the ground) | contact | fixed |
  | passplay.cpp:3919 | a free rusher in reach of the sack | contact | fixed |
  | userdef.cpp:176 | the user's dive at the QB | contact | fixed |
  | userdef.cpp:231 | the user's dive at a receiver | contact | fixed |

  Block engagement itself (drill.cpp:663) is measured centre to centre (about 3½ ft, or 6½-7½ ft as the line fires
  off on a run), so it's already the same for everyone and stays so. The jam stays at one distance (#184 item 9). New
  contact checks this work adds (the dive's flight, the hurdler's tackle, the stretch) use the fixed size too.
- **Assigned to:** Offense: Runs and Blocking; Defense: Pass Rush; Ball Carrying and Tackling.

### Width while standing (review 1 M6), its own step

Standing is where width matters most for space: hole size, gap fits, a big tackle filling more of a lane than a
nickel corner. The upright circle is sized by position group, **for space only**. Starting value: today's circle ×1.1
for linemen, ×0.95 for receivers and corners, ×1.0 for everyone else. Blocking, gap fits and the pocket are tuned to
today's circles, so this lands as a separate step (Order) and its effect on the run and pass numbers is measured on its
own. Per-player width: **Person Bible** and **Offense: Runs and Blocking**.

## Part 2. A fallen player lies flat

- When he falls, his capsule tips flat the way he went down: feet near where he went down, head the way he fell.
- **The slide moves into the game.** Today only the picture slides with the hit. The game slides the body too and the
  picture shows where the game has him. The ball is spotted exactly as now (forward progress and the stretch for the
  line, rulebook 18): the slide is the body, not the spot.
- **The fall carries the hit's momentum.** Today: (Rob 2026-12-09, describing the problem, not a ruling: "the player being hit is never moved sideways or backwards
  ... it is always on his spot"). Today three things throw the hit away:
  - the game shares the two players' momentum at the grab, then about 0.2 s later freezes the fallen man where he is,
    with no speed, so he moves only inches with the hit; and the pile's carry counts only downfield;
  - the picture carries only his own run into the fall (slowing to a stop in about 3½ ft), not the hitter's push;
  - the ragdoll starts from his own (by then zero) speed plus a push straight down, never the tackler's direction or
    weight.

  Instead, the fall's slide starts from the hit's shared momentum: his run and the tackler's, by their weights, **in
  any direction** (sideways from a side hit, backwards from a big head-on one, on with him when caught from behind).
  The game already records the hit's direction. A wrap shares more of it than an arm tackle (today's grab rule), and a
  bigger hit carries further. The ragdoll starts from that same speed and direction. Paired tackles keep their
  recorded push, matched to the same slide.
  - **Starting values:** today's share at the grab; the slide stops with **today's stopping feel** (Rob 2026-12-09):
    a sprint stops in about 3½ ft (the picture's carry today), and a limp slide loses about two thirds of its speed
    every quarter second (the ragdoll's damping today). Falls look as they do now, except that they go the hit's way.
  - How far a hit carries a man, by weight, hit power and balance: **Ball Carrying and Tackling**.
- **A sliding body hitting players in its path** (review 2, S7). Starting rule: a standing player it slides into is
  bumped like any contact; no trip, no injury. Roll-ups and bodies falling into the pile: **Ball Carrying and
  Tackling**; injuries from them: **Game Day Bodies**.
- Two bodies on the ground can overlap: a body stack.
- **Getting up:** he stands where his hips are (the capsule's middle), and the capsule tips back upright. Starting
  value: today's 1.5 s for everyone. To scale with quickness and fatigue: **Game Day Bodies**.
- **Out of bounds and the end line** (review 1 M1; review 2, S5). He's out only when a part of him **touches the
  ground** out of bounds, not when his falling shadow passes the line in the air. Built: the check of the part of his
  capsule that has landed on the turf against the sideline and end line. Starting rule: a landed part past the line
  before he's down puts him out, and the ball is spotted where it is then (today's spotting). **A carrier down in
  bounds who then slides out stays down in bounds** (Rob agreed). Which parts count, and when the ball is spotted at
  the sideline: **Rules of the Game**.
- **The QB slide** (review 1 M3). The AI QB's slide on a scramble (rulebook 14: a yard past the line, a defender
  within 3 yd) gets its shape: feet first, the capsule laid out along his run. Starting rule: down where he is when the
  slide starts (today's rule). When he slides and which rating owns it (open in the Person Bible: seeks contact or
  aggression): **Ball Carrying and Tackling**. Where he's down: **Rules of the Game**.

## Part 3. Bodies, body stacks and piles

Rob: "you can step over people that have fully fallen in real life".

- **A body below his knee** (one player flat on the ground): he steps over it. He isn't stopped, but while his feet
  cross it:
  - **he slows** (starting value: top speed × 2/3 while he's over the body);
  - **he cuts much less sharply** (one foot is in the air; starting value: his turn rate halved);
  - **he may trip** (starting value: 2% at full speed, nothing at a walk, lowered by change of direction and balance; a
    trip is a stumble, sometimes a fall). Its ratings and what a trip does: **Ball Carrying and Tackling**.
- **Everyone crosses bodies:** runners, pursuers, blockers, rushers, receivers and **the QB** (review 1 M2). Fallen
  linemen in the pocket are where QBs really trip: stepping up, or tangled with his own lineman. Whether pocket
  presence helps him avoid them, and what a trip costs (a sack by his own man's feet): **Offense: Protection** and
  **the Person Bible's pocket presence**.
- **The hurdle** (Rob; review 1 R2). A ball carrier can hurdle a body and keep his speed. A hurdle has no stumble, no
  trip and no fall, clipped or not. **The cost:** while he's in the air he's much easier to tackle (starting value: a
  tackle attempt on him while airborne succeeds as if his break tackle were halved). Air time starting value: 0.4 s.
  Starting rule for the AI: a carrier above 3/4 of his top speed with a body square in his path hurdles it. How much
  easier, how long he's in the air, whether his jumping sets the clearance and the air time, and when the AI picks it:
  **Ball Carrying and Tackling**. The human's hurdle button (#178) is stubbed on the juke input until then.
- **A body stack above his knee:** a wall. He bumps off it: it can't be passed through or moved, he loses the speed
  going into it, keeps the speed along it and slides past its side (today's rule for a man on the ground, with the
  real shape). A hard bump counts against his balance like any hit. **A body stack can't be hurdled** (Rob agreed,
  starting rule); whether one ever can, with jumping setting the clearance: **Ball Carrying and Tackling**.
- **A player still falling or getting up** is an ordinary player: bumped and pushed by today's rules, not a wall.
- **A pile** stays as it is today: engaged players, moved by leg drive's pile push. What happens when a moving pile
  meets a body stack, when a falling body joins a body stack, and when a pile collapses into one: **Ball Carrying and
  Tackling**.
- **The AI sees the difference:** a single body is a slow patch it crosses when the lane is worth it (starting rule:
  when going around costs more time than the slowdown); a body stack is a wall to go around. When the lane is worth
  it: **Ball Carrying and Tackling**.
- **Down by contact** (review 2, S4): a trip is not a fall. A carrier who trips over a defender on the ground is down
  only if he then goes to the ground (touched by a defender, then down); **a trip that stays a stumble is not down**,
  and he plays on. Tripping over his own teammate and falling, he's down by today's rule only if a defender touched
  him. Today's rule stands until **Rules of the Game** rules it (rulebook 7).

## Part 4. A diver flies, and the geometry decides (review 1 R3)

- **At launch, the dive's odds set only his aim:** his aim error. Starting value: the error that keeps today's dive
  hit rate against a carrier running straight (rulebook 18 and 38). The aim error by rating: **Ball Carrying and
  Tackling**.
- **He leaves his feet and flies** the way he aimed, his capsule tipping flat over the flight. Starting value: 0.5 s,
  at his speed at launch. To scale with his speed at launch: **Ball Carrying and Tackling**.
- **Aimed only a little** (Rob): his aim turns at most 15 degrees toward the carrier (starting value; **Ball Carrying
  and Tackling**).
- **During the flight, the real geometry decides.** A carrier who cuts, stops or speeds up mid-dive makes him miss;
  one who runs into the path is hit. His hands reach as far as **#184 item 9's tackle reach** (his arm length past
  the fixed contact size, S1; review 2, S2: one reach, not a second), and if they reach the carrier, today's tackle roll
  decides whether he brings him down. **The old extra miss chance for a dive (rulebook 18) goes**: the aim error
  replaces it, so a diver isn't penalised twice.
- **The user's dive** (review 2, S6; rulebook 38) is aimed by the user. Starting rule: the user's aim plus the same
  error as the AI, said in the rulebook. Whether the user's dive carries the error: **Ball Carrying and Tackling** and
  **3D Gameday Experience**.
- He lands flat (Part 2) where his flight ends.
- **Tuning** (Rob agreed): taking out the extra miss chance and adding geometry moves dive numbers both ways. Cuts will
  beat more dives, straight runners will be hit as before. Dive hit rates are reported **split by whether the carrier
  cut**.

## Part 5. The ball meeting bodies (review 1 M7; assigned, later step)

A bouncing fumble, a tipped pass or a low throw hitting a body on the ground or a body stack. The capsules give the
shape; the rules come later. **Ball Carrying and Tackling** (fumbles) and **Offense: Passing and Catching** (passes).
Not built in this work.

## Part 6. The picture follows the game (Unreal)

- A fallen body lies along its capsule: hips at the middle, head at the end he fell toward. The ragdoll starts from
  the game's slide (Part 2) and is pulled softly onto that line instead of sliding on its own (the picture's own fall
  slide, CarrySlide, goes).
- Stepping over: the stepping foot lifts over the body (foot IK on the run); a stumble clip on a trip; the hurdle clip
  on a hurdle, and a tackle on an airborne hurdler. A high-step clip from Rob if the lifted foot doesn't look right.
- A diver's body follows the game's flight: the dive clip on a body that really moves, aimed where the game aims him.
  The paired dive tackle (the carrier's legs-taken half) when we have that clip.
- The QB slide on its capsule.
- Tackle pairs stay as built (chest to chest); the bodies they leave lie flat and slide the hit's way.
- **The #184 Unreal items** (Part 8): each player drawn to his height, build, arm length and hand size; the
  left-handed throw; the hit-as-he-throws animation. His drawn height matches his capsule.

## Part 7. Arm length sets the reaches

Ruled by Rob 2026-12-09 (Person Bible, arm length entry). Today's reach numbers become the reach of an average arm for
his position; each inch over or under moves it about an inch. An average player plays as now. **Built once**
(review 2, S2): #184 owns every reach but one; this proposal adds only the stretch for the line.

| Reach | What arm length changes | Built by | Defined in |
|---|---|---|---|
| Catching | how far from his body he catches (diving and high-point catches included; jumping adds height) | #184 items 2, 9 | Offense: Passing and Catching |
| Breakups | reaching in at the catch point | #184 items 2, 9 | Defense: Coverage |
| Batted-ball lane | the lane's width (rusher's side) | #184 item 4 | Defense: Pass Rush |
| QB release point | 0.82 × height + 0.8 × arm (the lane's QB side) | #184 item 3 | Person Bible, Passing and Catching |
| Kick blocks | a hand into a field goal's or punt's path | #184 item 2 | Special Teams |
| Tackling | how far out he gets a hand on the carrier; the dive's hands (Part 4) | #184 item 9 | Ball Carrying and Tackling |
| Stiff arm | how far out his shove reaches | #184 item 132 | Ball Carrying and Tackling |
| The stretch for the line | how far a carrier going down reaches the ball out (today 0.5 m for all) | this proposal | Ball Carrying and Tackling |

Every reach is measured from the fixed contact size (S1), never from his width.

**Not arm length** (Rob): blocking engagements (first hands out), the press jam (arm length moves the press rating's
roll at creation instead, +2 per half inch), hand fighting, going for the ball (punch-outs, strip sacks), loose balls
(mostly luck).

## Part 8. The #184 code changes (sim and Unreal)

Rob 2026-12-09 (review 2, S3): every sim and Unreal item in proposals/184-code-changes.md through 2026-12-09 is built
in this work. The list names each item's ruling; this part only groups them into steps. Each item is reported by its
number: built (and in which step), or not done with the reason. Where an item and a capsule step touch the same code,
it's built once and the report says which step did it. The rulebook changes with every rule. Rulings after
2026-12-09 keep collecting in the 184 list and wait for Rob's word.

| Group | Sim items | Rulings | Touches the capsule work |
|---|---|---|---|
| A. Foundations | 1, 7, 14, 38, 46, 64 (rename), 71 | sending height and arm length; the renames (jumping, quickness, trigger, motor, reading the offense / defense, the rushers' field) | item 1 sends what the capsules need |
| B. Movement | 10-13, 15-17 | speed, acceleration, quickness, change of direction | the trip's change of direction; the hurdle and step-over speeds |
| C. Body contact | 8, 18-26, 30-32 | weight, balance, strength, toughness, recovery | balance in bumps and falls, mass at contact (S1), item 20's pile |
| D. Carrying the ball | 114-135 | break sack, ball security, vision, break tackle, leg drive, stiff arm | the tackle rolls, the pile push, the stiff-arm reach (item 132) |
| E. Reach and the air | 2-6, 9, 27-29, 136-150 | height's reaches, arm length, jumping, catching, concentration, catch in traffic, acrobatic catch | Part 7's reaches; item 9 is the dive's hands |
| F. Reads and the mind | 33-37, 39-45, 47-63, 64 (its reads), 65-66 | anticipation, play recognition, trigger, scheme discipline, pre-snap, leadership, motor | none |
| G. Coverage and routes | 67-70, 72-76, 151-159 | man coverage, reading the defense / offense, routes, release | none |
| H. The quarterback | 77-113 | pocket presence, progressions, under pressure, arm strength, accuracy, on the run, throwing hand, throw under pressure, play fake | the QB crossing bodies (Part 3) |
| Unreal | 1-6 | height, weight, arm length, hand size, throwing hand, throw under pressure | Part 6: drawn height matches the capsule |

Every item is marked for tuning in its ruling. **Tuning waits for the end** (review 3; How it's checked).

## Later steps the capsules make possible (named, not built here)

- **Sightlines** (review 1 M4). The Person Bible's height entry says height sets "how well he sees over the line and
  is seen past it." Real tops make that geometry. **Offense: Passing and Catching.**
- **Every defender under the ball's path** (review 1 M5). With real tops and arm reach, any defender the ball passes
  over could get a hand up to it. **Offense: Passing and Catching** and **Defense: Coverage.**
- **Leaning** (review 1 M8). Pad level and the low man winning. The tilt already supports it. **Ball Carrying and
  Tackling** and **Offense: Runs and Blocking.**
- **The ball meeting bodies** (Part 5).

## Sent to the bibles

Each item goes into its bible as "to define"; the build uses the starting values here and doesn't wait.

| Item | Bible |
|---|---|
| Stepping over: the slowdown, the cut limit | 3. Ball Carrying and Tackling |
| The trip: its ratings (change of direction, balance), speed, what a trip does | 3. Ball Carrying and Tackling |
| The hurdle: how much easier to tackle in the air, air time, jumping's part, when the AI picks it; whether a body stack can ever be hurdled | 3. Ball Carrying and Tackling |
| Crossing a body or going around (vision, pursuit) | 3. Ball Carrying and Tackling |
| A moving pile meeting a body stack; a falling body joining a body stack; a pile collapsing into one | 3. Ball Carrying and Tackling |
| How high bodies stack before they're a wall | 3. Ball Carrying and Tackling |
| The fall slide: how far the hit's momentum carries a man (weight, hit power, balance), in which directions | 3. Ball Carrying and Tackling |
| A sliding body hitting standing players (roll-ups, bodies into the pile) | 3. Ball Carrying and Tackling |
| The dive: aim error by rating, flight time from his speed at launch, the 15° limit, landing | 3. Ball Carrying and Tackling |
| Whether the user's dive carries the aim error | 3. Ball Carrying and Tackling, 9. 3D Gameday Experience |
| The QB slide: when he slides, which rating owns it | 3. Ball Carrying and Tackling |
| The stretch for the line by arm length | 3. Ball Carrying and Tackling |
| One fixed contact size: tackles, dives, sacks, touches | 3. Ball Carrying and Tackling |
| A bouncing fumble hitting bodies | 3. Ball Carrying and Tackling |
| Leaning: pad level, the low man winning | 3. Ball Carrying and Tackling, 1. Offense: Runs and Blocking |
| Width while standing, for space only, per player; size never wins a block; stepping over fallen linemen | 1. Offense: Runs and Blocking |
| The QB crossing bodies in the pocket; pass blockers crossing fallen linemen | 1. Offense: Protection |
| Catching reach; a low or tipped pass hitting a body; sightlines; hands up under the ball's path | 1. Offense: Passing and Catching |
| Size never wins a rush; rushers crossing or tripping over fallen linemen; the batted-ball lane | 2. Defense: Pass Rush |
| Run defenders filling over or around bodies and body stacks | 2. Defense: Run Defense |
| Breakup reach; hands up under the ball's path | 2. Defense: Coverage |
| Kick-block reach | 4. Special Teams |
| Down by contact after a trip that becomes a fall; out of bounds by a landed part; down in bounds then sliding out; where a sliding QB is down | 6. Rules of the Game |
| The get-up time scaling with quickness and fatigue; trips and the get-up when tired; injuries from falls, slides and body stacks | 7. Game Day Bodies |
| Sending shoulder width to the game (height and arm length: #184 item 1) | 8. Sim Bridge |
| The animation: bodies on their capsules, the slide the hit's way, the step, stumble and hurdle clips, the dive flight, the QB slide | 9. 3D Gameday Experience |
| The human's hurdle button | 3. Ball Carrying and Tackling, 9. 3D Gameday Experience (#178) |
| Shoulder width, thickness lying, step height (Not set); pocket presence and bodies at the QB's feet | Person Bible |
| Counting hurdles, trips and dive tackles | 18. Stats, Analytics and Records |
| Whether the trip and step-over numbers are sliders | 19. Difficulty and Settings |

## The starting values

| What | Start | Bible |
|---|---|---|
| Capsule length | his height | Person Bible |
| Capsule width | about 20 in (from weight and group); Not set | Person Bible |
| Thickness lying | 10-12 in (from weight); Not set | Person Bible |
| Step height | 28% of height; Not set | Person Bible |
| Contact size | 0.35 m for everyone, for every contact decision | Ball Carrying and Tackling |
| Standing circle by group (space only) | today's ×1.1 linemen, ×0.95 receivers and corners, ×1.0 others | Person Bible, Runs and Blocking |
| Fall slide | the hit's shared momentum (his and the tackler's, by weight, any direction), stopping with today's feel: a sprint in about 3½ ft, a limp slide losing about two thirds of its speed every quarter second | Ball Carrying and Tackling |
| A sliding body into a standing player | bumped like any contact; no trip, no injury | Ball Carrying and Tackling |
| Get-up | 1.5 s, everyone | Game Day Bodies |
| Slowdown crossing a body | top speed × 2/3 while over it | Ball Carrying and Tackling |
| Cut while crossing | turn rate halved | Ball Carrying and Tackling |
| Trip chance | 2% at full speed, none at a walk, lowered by change of direction and balance | Ball Carrying and Tackling |
| Hurdle | AI above 3/4 top speed with a body square ahead; 0.4 s in the air; tackled as if break tackle halved; never over a body stack | Ball Carrying and Tackling |
| Dive aim error | set to keep today's dive hit rate on a straight-running carrier; the user's aim plus the same error | Ball Carrying and Tackling |
| Dive flight | 0.5 s at his launch speed | Ball Carrying and Tackling |
| Dive aim limit | 15 degrees toward the carrier | Ball Carrying and Tackling |
| Out of bounds | a landed part past the line; today's spot; down in bounds then sliding out stays in | Rules of the Game |
| QB slide | today's trigger; down where the slide starts | Ball Carrying and Tackling, Rules of the Game |
| Reach per inch of arm | about an inch (#184 item 9) | Person Bible |
| #184 items | each item's own numbers, as in the list | each item's ruling |

## How it's checked

- **Tests** (every step), each with the state hashes (the same game replays the same: seed and inputs):
  - the capsule maths: upright, leaning and flat against each other from every side, two lying bodies overlapping,
    upright against upright exactly as today;
  - contact uses the fixed size: a wider lineman engages, sacks and tackles at the same distance as a narrow one;
  - a fall slides and stops where expected; a side hit moves him sideways, a big head-on hit backwards, a hit from
    behind on with him; the ball still spotted at forward progress; a sliding body bumps a standing player;
  - stepping over one body; bumping off a body stack; a falling or rising player bumped as an ordinary player; a pile
    still moving under the pile push;
  - a trip that stays a stumble isn't down; one that becomes a fall after a defender's touch is;
  - a hurdle keeps speed and never trips; a tackle on a hurdler in the air is easier; a body stack isn't hurdled;
  - a dive at a straight-running carrier hits; one at a carrier who cuts mid-flight misses; the user's dive aims
    where he aims it;
  - out of bounds only by a landed part; down in bounds then sliding out stays in; the QB slide's shape and spot;
  - the stretch by arm length;
  - each #184 item's own check, as its ruling describes.
- **Tuning only at the end** (Rob 2026-12-09, review 3). No `tools/tune` runs, rating-effect runs or slow tests
  between groups or capsule steps. Each step keeps only its own tests (with the state hashes), so a broken build is
  caught as it happens.
  - **Tests whose tuned range moves** (Rob): marked "re-check at final tuning" and listed in the build log
    (docs/handoffs/capsules-build-log.md); never loosened to pass. The replay and hash tests stay on throughout.
  - **A snapshot after each step, for tracing:** one short AI game run's numbers (`tune --game 20`) saved to the
    build log, looked at and never acted on, so the final report can say which step moved a number.
  - **The final tuning, once at the end:**
    1. **Calibrations first** (rulings whose rule is a target): the dive's aim error keeping today's dive hit rate on
       a straight-running carrier; batted balls about 1.5-2% of throws (#184 item 6); about 2.6 injuries a team-game
       (item 30); stamina keeping today's 99-against-50 gap (item 31); a 50 misfitting about 1 run in 3 (item 40);
       and every other item whose ruling says "tuned so".
    2. **Then the targets:** HANDOFF section 9 (rushing yards per carry, yards after contact, broken tackles, pursuit
       and tackle counts, dives, dive hits split by whether the carrier cut, dive tackles, sacks and QB trips,
       catches, breakups, full games), the rating-effect tests (`--paired`, `--ratingeffect`) for every rating a #184
       group touches and for the stretch, the slow tests, the full card, `--fastcheck` (it touches physics), and the
       season-sim speed (review 1 M9) against today's.
    3. **The marked tests** re-checked one by one.
    4. **The report:** anything out of range goes to Rob with the step each moved number most likely comes from (the
       snapshots), and the skill players' contact size (0.33 m to 0.35 m) as its own line. Width by group is measured
       on its own.
- **Rulebook:** 18 (falling, the slide with the hit's momentum, stepping over, the hurdle, dives), 38 (the user's
  dive), 14 (the QB slide), 7 (down by contact), out of bounds, the reaches, and every #184 rule change, with
  "measured at batch end".
- **Clips** (`film.py`): falls (side, head-on and from-behind hits moving the man the hit's way) and body stacks in
  a game, stepping over and a trip, a QB stepping over a lineman, a hurdle, a dive that hits and one that misses a
  cutting carrier, a QB slide; the #184 Unreal items (players drawn to their size, a left-handed throw, the hit as he
  throws).

## Order

1. **#184 group A** (foundations: height and arm length sent, the renames), so everything after reads the new names
   and sizes.
2. **Capsules:** every player a capsule with a tilt; one fixed contact size (S1); falls tipping flat; the slide in
   the game with the hit's momentum; the get-up at the hips; shoulder width sent. Tests, speed check.
3. **#184 group C** (body contact): balance, strength and mass at contact, on the new falls.
4. **Capsules:** bodies with height: stepping over, the trip, the hurdle, body stacks as walls, piles unchanged, the
   AI seeing them, the QB in the pocket, down by contact, out of bounds, the QB slide's shape, a sliding body
   bumping. Tests, speed check.
5. **#184 group D** (carrying the ball): break tackle, leg drive, stiff arm and the rest, on the new tackles.
6. **Capsules:** the dive by geometry (its hands from #184 item 9, built here) and the user's dive. Tests, dive
   tuning.
7. **#184 group E** (reach and the air) and the stretch for the line.
8. **#184 group B** (movement).
9. **#184 groups F, G and H** (reads, coverage and routes, the quarterback), one group at a time.
10. **The picture** (Part 6) with **the #184 Unreal items**, and the debug view drawing every capsule's shadow and
    the fixed contact size. Film.
11. **Width while standing** by position group, for space only, measured on its own.
12. **The final tuning** (How it's checked), the slow tests, the full card, the rulebook's measured numbers.

**Working rules for the build** (Rob 2026-12-09): no stopping until after the final tuning; every question for Rob
waits for the end (listed in the build log); a commit per step on capsules/build only (never main, no push).
**Before step 1** (review 3, item 2): the files shared with other sessions. The management session (its 115 #184
items) owns `mgmt/` and `sim_team.h`; this work touches only `sim/` and `unreal/`, keeps old field names working on the
sim side until management switches, and lists every new or renamed field. Tweaks and fixes' F1, F5 and F6 (penalty
proneness, punts, undrawn decisions) are merged in when they land. The split is reported at the end.

**If the work stops partway** (review 3, item 3): some #184 rulings stay unbuilt while their bible says Locked; the
report per item number shows which.

**Size:** the capsule work is about 5-7 sessions; the 165 #184 sim and Unreal items are most of the work, about 12-18
more (groups F, G and H alone hold about 90 items, each marked for tuning). So about 17-25 sessions in all. Each step
builds, tests and films on its own, so the work can stop after any of them.

## Not in this

- Dive odds, who dives and when (Ball Carrying and Tackling); this work changes only how a dive is resolved.
- The later steps above: sightlines, hands up under the ball's path, leaning, the ball meeting bodies.
- Physics reactions at the moment of a hit (Madden's "driven ragdoll"): a separate piece.
- The #184 management items (sent to the management session) and #184 rulings after 2026-12-09.

## The reviews, item by item

| Item | Where |
|---|---|
| R1 Piles and body stacks | Words used here; Part 3; assigned to Ball Carrying and Tackling |
| R2 The hurdle | Part 3: no trip or fall; easier to tackle in the air; assigned |
| R3 The dive by geometry | Part 4; the extra miss chance goes; assigned |
| F1 Ratings that don't exist | Agility and elusiveness gone; the trip uses change of direction and balance; assigned |
| F2 Absolute rules | "Can't move it" only for body stacks; the cut limit is a slowdown, not a ban |
| F3 New sizes Not set | Part 1 and the starting values |
| F4 Overlap with #184 | Part 7 and Part 8: built once |
| M1 Out of bounds | Part 2 (with S5); assigned to Rules of the Game |
| M2 The QB at his feet | Part 3: he crosses bodies; assigned to Protection and pocket presence |
| M3 The QB slide | Part 2: the shape; assigned to Ball Carrying and Tackling and Rules of the Game |
| M4 Sightlines | Later steps; assigned to Passing and Catching |
| M5 Under the ball's path | Later steps; assigned to Passing and Catching and Coverage |
| M6 Width while standing | Part 1: by position group, for space only, its own step; assigned |
| M7 The ball meeting bodies | Part 5: assigned, later step |
| M8 Leaning | Later steps; assigned |
| M9 Speed | How it's checked: the season-sim time before and after |
| Review 1 notes | Get-up to Game Day Bodies, dive flight to Ball Carrying and Tackling, both to scale; state hashes in every step |
| S1 Size gives no edge in contact | Part 1: space and contact; one fixed contact size; the 11 places checked (2 space, 9 contact; block engagement already fixed); assigned to Runs and Blocking, Pass Rush, Ball Carrying and Tackling |
| S2 Don't build two reaches twice | Part 7: tackling item 9, stiff arm item 132; only the stretch is new; the dive's hands from item 9 (Part 4) |
| S3 #184 released | Part 8 (sim items 1-159, Unreal 1-6) and the Order; management items not here (sent to the management session) |
| S4 A trip isn't a fall | Part 3: down by contact |
| S5 Out of bounds is touching | Part 2: only the landed part counts |
| S6 The user's dive | Part 4: his aim plus the same error; rulebook 38; assigned |
| S7 A sliding body | Part 2: bumped like any contact; assigned |
| Note: body stacks can't be hurdled | Part 3; assigned |
| Note: dive tuning split by cuts | Part 4 and How it's checked |
| Note: down in bounds then sliding out | Part 2 |
| Note: loose balls (mostly luck) | Part 7, as written |
| Note: width numbers for space only | Part 1 |
| Review 3, 1: tune only at the end | How it's checked: calibrations, then targets, then marked tests; snapshots per step |
| Review 3, 2: shared files | Order: the working rules (management owns mgmt/; Tweaks merged in) |
| Review 3, 3: stopping partway | Order: the per-item report shows unbuilt Locked rulings |
| Review 3 small: "today:" | Part 2 |
| Review 3 small: contact size in the report | How it's checked, the report |
| Also fixed (this session) | A player still falling or getting up is an ordinary player; the fall carries the hit's momentum with today's stopping feel |
