# #89 Ratings review: what every rating does — proposal

_Status: **approved by Rob 2026-11-23** (rounds 1–3 below). Backlog #89, from #87's sim needs. Every number is a
placeholder. When approved, Part E becomes one brief to the 3d session (docs/handoffs/sim-ratings-wiring.md) and
replaces #87's piecemeal ask. body updated to the answers 2026-12-03 (proposal review)._

## How the ratings reach the field today
- **79 visible ratings** (02, `ratings.json`) plus 3 derived for display (juke, pass block, run block).
- Management hands the sim a **smaller set of sim fields** (`mgmt/include/footballmgmt/sim_team.h`): some ratings go
  straight across, some are **averaged together** into one field, and **22 never reach the sim at all**.
- The hidden traits **consistency, concentration, clutch** and **penalty proneness** (as discipline) are read.
  Tendencies (#74) are read.
- **The problem the review found:** the 22 unread ratings still count in each position's **overall and value**
  (`positions.json`), so players are paid and drafted for ratings that do nothing on the field. And three of #87's
  teamwork ratings either aren't read or are averaged away, so chemistry would move numbers the sim never sees.

## Principle (Q1)
**Every rating is read somewhere, by one clear owner, or it is cut or merged.** "Read" means by the sim on the
field, or by one named management system (leadership by voices, recovery by mid-week fatigue). No rating counts in
overall unless something reads it.

## Part A: read now, as intended
| Group | Ratings | Sim use (short) |
|---|---|---|
| Physical | speed, acceleration (rushers only), balance, strength, stamina | movement, contact, energy |
| Mental | anticipation, play recognition, pre-snap (QB and centre), hustle | reactions, run/pass keys, the QB's pre-snap read and protection call, pursuit effort |
| Passing | arm strength, short / medium / deep accuracy, progressions, pocket presence | QB realism split (built) |
| Carrying | ball security, vision, break tackle, trucking ("leg drive" in 02), the five juke parts (as one elusiveness), returns (returners) | runs and contact |
| Receiving | catching, spectacular catch, ball tracking, release | catches, deep balls, beating press |
| Blocking | blocking in space | kick returns, stalk blocks |
| Pass rush | speed, power, technique rush, get-off | the rush |
| Run defence | block shedding, tackling, hit power, pursuit, anchor | tackles, sheds, holding the point |
| Coverage | man coverage, press, pass breakups + interceptions (as one ball skills) | coverage and the catch point |
| Kicking | kick and punt power and accuracy | kicks (hang from the two together) |

## Part B: read, but blurred (Q3)
Averaged reads that hide what a rating is for. Each should split where the sim already has the moment.
| Today | Problem | Proposal |
|---|---|---|
| **Short, medium and deep routes** averaged into one route running | a deep threat and a slot technician look the same; chemistry's QB–receiver timing (short and medium) can't show | read by the route's depth, like the QB's accuracy split |
| **Pass and run blocking** averaged into one set per lineman | a mauler and a pass protector look the same; chemistry's line technique can't separate | pass plays read pass block, runs read run block |
| **Anticipation** mixed with play recognition (defenders), finding space (receivers; now coverage recognition, round 4) and pre-snap (linemen) | three ratings share one field, so each moves the others' jobs | each read alone where it belongs (Part C) |
| **Anchor** for blockers reads pass block power | fine as a stand-in; anchor is a run-defence rating | keep (note only) |

## Part C: never read (22): where each belongs
"Mgmt" = read by management only, and that's correct.

| Rating | What it is (02) | Where it belongs | Tier |
|---|---|---|---|
| **Scheme discipline** | follows the play design | run fits and gap integrity, keeping contain, staying home on bootlegs and reverses, running the route at its drawn depth, the line's assignment busts; buy-in (#87) moves it | 1 |
| **Zone coverage** | playing zone | zone depth and landmarks, handing off routes (chemistry's teamwork rating), breaking on throws into his zone | 1 |
| **Throw under pressure** | accuracy with a rusher on him | the QB's accuracy when pressured or hit as he throws | 1 |
| **Throw on the run** | accuracy moving | bootlegs, rollouts, scramble throws | 1 |
| **Play fake** | selling the fake | how long play action holds the key-readers (against their play recognition) | 1 |
| **Release speed** | the throwing motion | time from decision to ball out | 1 |
| **Coverage recognition** (replaces finding space, round 4) | reads the coverage and adjusts | catchers: option-route branches, settling in zone windows, staying on the move against man; the QB's post-snap coverage read (finding space is today blended into anticipation) | 1 |
| **Jumping reach** | high-point | contested and high throws, breakups at the catch point, batted balls at the line, kick blocks | 2 |
| **Catch in traffic** | catching with a hit coming | contested catches over the middle (spectacular catch stays acrobatic) | 2 |
| **Agility** | short-area quickness | a back's cuts in the hole, route breaks, mirroring in man (see Q2) | 2 |
| **Change of direction** | keeping speed through a cut | speed lost on hard cuts for everyone (see Q2) | 2 |
| **Coverage footwork** | backpedal, quick breaks | off coverage and the slot: breaking on short routes | 2 |
| **Flip hips** | turning to run | the vertical and double moves on the outside | 2 |
| **Double teams** | rusher against two | splitting or holding up a double team (the sim already doubles) | 2 |
| **Lead block** | fullback and tight end leading | the lead blocker through the hole on runs | 2 |
| **Break sack** | escaping a grab | the QB shaking a rusher who has a hand on him | 2 |
| **Stiff arm** | the move | a carrier's stiff arm in space (today folded into break tackle) | 2 |
| **Hand fighting** | beats downfield contact | the receiver against route squeeze | 3 |
| **Route squeeze** | contact downfield, caps the receiver's speed | the corner pinning a receiver to the sideline (02's speed cap) | 3 |
| **Long snap** | the snap on kicks | snap quality: operation time, the odd bad snap | 3 |
| **Toughness** | plays through pain | **Mgmt** (injuries, `health.cpp`); on the field: less wear per hit (#32) and playing through an in-game injury without the usual drop (#93) (round 2) | — |
| **Recovery** (cut 2026-12-07, person-bible.md: refill to stamina, fatigue and wear to healing) | mid-week fatigue | **Mgmt** (weekly fatigue); also in-game: how fast he gets energy back between plays (row 10) | — |
| **Leadership** | the rating | **Mgmt** (voices, #87); on the field it dampens or amplifies momentum swings (#90, row 15) | — |

**Tiers** are the order for the 3d session: tier 1 is what #87 and QB realism need, tier 2 rounds out each
position, tier 3 is specialist.

## Part D: what moves each rating (one owner per effect)
| System | Moves | When |
|---|---|---|
| **Development** (progression.md) | every rating, by column | seasons, weekly practice |
| **Proficiency** (scheme knowledge) | technical ratings + pre-snap, scheme discipline, play recognition | while learning a scheme |
| **Morale** (#87 F) | his key technical ratings (Happy +1 … Checked out −10), **loafing odds** | weeks |
| **Chemistry** (#87 A) | anticipation, play recognition, pre-snap + teamwork: line technique, short and medium routes, coverage recognition (round 4), zone coverage (−5 to +3) | seasons |
| **Buy-in** (#87 B) | scheme discipline, hustle, toughness (−4 to +2), **freelancing odds** (toughness dropped, freelancing moved into scheme discipline 2026-12-07, person-bible.md) | weeks to months |
| **In-game energy** (sim) | physical and mental, as he tires | plays |
| **Wear** (#32) | toughness reduces it | hits |

- **Hustle is buy-in only** (Rob 2026-11-23; progression no longer dips it with mood).
- **Two new odds the sim needs:** **freelancing** (ignores the call, from buy-in) and **loafing** (a play at reduced
  effort, from morale; never at professionalism 14+). Both arrive as per-player odds; the sim never sees management.
- **Tendencies stay separate** (#74): ratings say how well, tendencies what he chooses. The goes-for-sack tendency's
  high end is **"Hunts sacks"** (not "Freelances for the sack"), so "freelancing" means only ignoring the call.

## Part E: the brief to the 3d session (after approval)
1. Read the 22 by tier (Part C), each with a short note on where it's read and a soak check that it moves outcomes.
2. Split the blurred reads (Part B): routes by depth, pass vs run blocking, anticipation alone.
3. Two new per-player odds: freelancing and loafing.
4. Data: the goes-for-sack label becomes "Hunts sacks"; trucking's label matches 02's "Leg drive" (Q6).
5. Management side (Management build, not 3d): **every rating gets wired** (Rob round 2), so no interim overall rule
   is needed. Only if wiring lags does a rating nothing reads give no weight in overall until it's wired.
6. A **rating-effect test**: for each rating, raise one player's by 20 and measure the outcome it should move (catch
   rate, sack rate, yards after contact …). A rating that moves nothing fails.
7. **Coverage recognition replaces finding space** (round 4): the data key, the sim read (catchers and the QB) and
   every role and style weight (#108).

## Questions for Rob
1. **Every rating read by one owner, or cut or merged;** unread ratings carry no weight in overall until wired?
2. **Agility and change of direction:** keep both (agility = short-area quickness, change of direction = speed kept
   through a cut), or merge into one? _Recommend keep: backs and corners split on exactly this._
3. **Split the blurred reads** (routes by depth, pass vs run blocking, anticipation alone)?
4. **Placements in Part C** as the brief, in tier order?
5. **Toughness, recovery and leadership stay management-only** for now?
6. **Trucking:** the data label says "Trucking", 02 says "Leg drive". Which name? _Recommend Leg drive (02)._
7. **The rating-effect test** as a standing soak check?

## Suggested backlog items
- **Hidden traits review:** consistency, concentration, clutch and penalty proneness get the same pass (what each
  moves, how often), alongside #27.
- **Overall formula review:** once every rating is read, re-weight each position's overall from the rating-effect
  test, so overall tracks what wins on the field.

## Rob's answers, round 1 (2026-11-23)
Folded into the appendix rows (marked **Rob**). Still open: agility vs change of direction, double teams vs anchor,
coverage footwork (explained below; technique rush is implemented).
- **Agility** = quickness in a small space at low speed (feet in the hole, lateral steps, mirroring off the snap).
  **Change of direction** = how much speed he keeps through a cut at speed (open field, breaks at full speed).
- **Double teams (Rob):** moves to the **Run defence** group and is read on runs and passes; anchor = against one,
  double teams = against two (row 60).

## Rob's answers, round 2 (2026-11-23)
- **Q1:** every rating has a definition, so **wire them all** (no interim overall rule needed unless wiring lags).
- **Q3 split the blurred reads:** yes. **Q4 tier order:** yes. **Q7 rating-effect test:** yes, standing soak check.
- **Q5 toughness:** less wear per hit, **and playing through an in-game injury without the usual drop** (the sim needs
  an in-game knock state for this).
- **Q8:** backlog #91 hidden traits review and #92 overall formula review added.
- Open: agility vs change of direction (examples sent), anchor vs strength, pass block power's job now that anchor
  takes "not getting pushed back".

## Rob's answers, round 3 (2026-11-23)
- **Agility and change of direction: keep both.** Agility = quick feet in tight spaces at low speed (a jump cut in a
  crowded hole, a stutter at the line, mirroring a release, a side step in the pocket, a DT's lateral step).
  Change of direction = turning hard at full speed (a cutback at speed, a deep out at full speed, a safety reversing,
  a returner zig-zagging). A twitchy slot receiver: elite agility, average change of direction; a long-striding
  receiver: the reverse.
- **Anchor vs strength:** strength is raw power everywhere; anchor is the skill of not giving ground (pad level,
  base, sinking the hips). Strength makes anchor work better; anchor decides whether he uses it.
- **Pass block power = the punch** (stopping a rusher's charge early, knocking him off his path); **run block power =
  driving a defender off the ball**; anchor takes over once he's being driven into.
- **In-game injuries:** backlog #93 (toughness's playing-hurt half waits for it).

## Rob's answers, round 4 (2026-11-23)
- **Finding space is replaced by Coverage recognition** (Mental group): reading the coverage (man or zone, single- or
  two-high, rotations, disguises) and adjusting to it. Every player carries it (#163); it is **read** for everyone
  who may catch the ball (receivers, tight ends, backs) and for **the QB**. Catchers: the right branch of an option route, throttling down and settling in
  zone windows, staying on the move against man. QB: seeing the coverage, so he works the right side and expects the
  branch his receiver chose.
- **QB:** coverage recognition takes over the post-snap coverage read; **play recognition no longer does a QB job**
  (defenders and the run game keep it). Pre-snap keeps everything before the snap.
- **Chemistry moves coverage recognition** (QB and catcher reading it the same way) beside short and medium routes.
- **QB: coverage recognition vs progressions (approved):**
  - **Coverage recognition = what he sees.** After the snap he identifies the coverage (man or zone, single- or
    two-high, who rotated where, what's left behind a blitz); that picture tells him which side and concept to work
    and which branch his receiver's option route will take. Pre-snap keeps everything before the snap.
  - **Progressions = how well he works it.** Once the picture picks the reads, he moves first → second → third →
    checkdown on time, in order, without locking on or leaving a read early, and throws when the read says throw.
  - **Example (Cover 2, corner and flat routes on one side):** coverage recognition says "two-high, the corner sinks
    under the corner route, so the flat should open" and sends him there; progressions decides whether he looks at the
    corner route, sees it covered, moves to the flat on time, and checks it down if that's taken.
  - **High recognition, low progressions:** knows the defence but is slow off his first read, stares it down or skips
    a man (sacks, missed open receivers he predicted). **Low recognition, high progressions:** crisp through his reads
    but on the wrong side, or throws into a robber or sinking corner he never saw (fast, confident mistakes).
- **Ratings aren't organised by position:** every player has all 79; groups only sort the player page; each
  position's overall weights the ones that matter for it.

## Appendix: every rating (Rob 2026-11-23)
"Now" = what reads it today (sim field via `sim_team.h`, or management). "Meant" = 02's definition. "Do" = recommendation.

| # | Rating | Now | Meant | Do |
|---|---|---|---|---|
| 1 | Speed | top speed, everyone | top speed | keep |
| 2 | Acceleration | rushers only (averaged with speed) | burst to top speed | read for everyone, alone |
| 3 | Agility | nothing | short-area quickness | **Rob: quick feet in tight spaces at low speed** (jump cut in the hole, stutter at the line, mirroring a release, pocket side step, DT's lateral step) |
| 4 | Change of direction | nothing | speed kept through a cut | **Rob: turning hard at full speed** (cutback at speed, deep out, a safety reversing, a returner zig-zagging) |
| 5 | Balance | staying up in contact, linemen's balance | staying up | keep |
| 6 | Strength | line play, blocking, contact | strength | keep |
| 7 | Jumping reach | nothing | high-pointing | contested and high balls, breakups, batted balls, kick blocks |
| 8 | Stamina | in-game energy | in-game energy | keep |
| 9 | Toughness | management: injuries | plays through pain, wear (#32) | **Rob: less wear per hit, and plays through an in-game injury without the usual drop;** buy-in moves it |
| 10 | Recovery | management: weekly fatigue | mid-week fatigue | **Rob: also in-game, how fast he gets energy back between plays** (stamina = what a play costs him) |
| 11 | Anticipation | reactions; averaged with play recognition, finding space or pre-snap by position; QB alone | reacting before it develops | read alone; chemistry moves it |
| 12 | Play recognition | run/pass keys, DL reads, QB's rotation read | diagnosing the play | read alone; add play-action and screen keys; **Rob: no longer a QB rating** (coverage recognition takes his coverage read) |
| 13 | Scheme discipline | nothing | follows the play design | run fits, contain, staying home, route depth, assignment busts; buy-in moves it |
| 14 | Pre-snap | QB's pre-snap read; the centre's call (averaged into linemen's anticipation) | QB reads, C calls, MLB and S calls | read alone; add MLB and S calls (alignment errors) |
| 15 | Leadership | management: voices | leadership | management, **and on the field it dampens or amplifies momentum swings** (Rob; needs the momentum system, backlog #90) |
| 16 | Hustle | effort chasing a play going away | effort, motor | add finishing blocks and backside effort; buy-in moves it |
| 17 | Arm strength | throw speed | arm | keep |
| 18 | Short accuracy | QB split, under 10 yd | placement | keep |
| 19 | Medium accuracy | QB split, 10–19 yd | placement | keep |
| 20 | Deep accuracy | QB split, 20+ yd | placement | keep |
| 21 | Throw on the run | nothing | accuracy moving | **Rob: any throw with his feet moving** (not only bootlegs); the sim has no moving-throw state yet, so it must be created |
| 22 | Throw under pressure | nothing | accuracy pressured | accuracy with a rusher on him or hit as he throws |
| 23 | Play fake | nothing | selling the fake | **Rob: how long play action fools defenders, and how well pump fakes work** (pump fakes to be created) |
| 24 | Break sack | nothing | escaping a grab | shaking a rusher with a hand on him |
| 25 | Release speed | nothing | the motion | time from decision to ball out |
| 26 | Pocket presence | feels the rush, steps up | pocket feel | **Rob: feels the rush and picks the right move** (step up, slide, or leave); good = moves where his line can protect him and exits by the right lane; bad = drifts into rushers, bails backwards or into the crowd |
| 27 | Progressions | processing speed, reads per play | processing | **Rob: how well and how correctly he works through his reads** (on time, in order, no locking on); coverage recognition chooses which reads |
| 28 | Ball security | fumbles | ball security | keep |
| 29 | Vision | reading holes (returners: averaged with returns) | vision | keep |
| 30 | Break tackle | shrugging arm tackles (stiff arm folded in) | break tackle | **Rob: breaks through off-centre and arm tackles;** stiff arm out |
| 31 | Trucking | winning the collision, driving the pile | "Leg drive" in 02 | **Rob: Leg drive = falls forward, pushes the pile.** With break tackle high too: runs through arm tackles, sometimes through head-on tackles and smaller defenders |
| 32 | Stiff arm | nothing | the move | **Rob: separate from both** (a long receiver with a mean stiff arm and no leg drive; a squat back who runs through arm tackles and never stiff-arms) |
| 33–37 | Spin, dead leg, jump cut, hurdle, stop and go | averaged into one elusiveness | each its own move | keep the average now; each by situation later (tier 3) |
| 38 | Catching | hands | catching | keep |
| 39 | Catch in traffic | nothing | catching with a hit coming | **Rob: every non-spectacular catch with a hit coming** |
| 40 | Spectacular catch | receivers' contested catches | acrobatic catches | narrow to off-target and acrobatic once 39 is in |
| 41 | Ball tracking | adjusting to the deep ball | tracking | keep |
| 42–44 | Short, medium, deep routes | averaged into one route running | by depth | **Rob: at each depth, sharp breaks, efficient routes and creating separation** |
| 45 | Release | beating the press jam | release | keep |
| 46 | Hand fighting | nothing | beats downfield contact | against route squeeze |
| 47 | ~~Finding space~~ → **Coverage recognition** (Mental) | finding space was averaged into receivers' anticipation | reads the coverage, adjusts | **Rob: replaces finding space;** catchers and QB; option-route branches, settling in zone, the QB's post-snap coverage read; chemistry moves it |
| 48–50 | Pass block power, technique, footwork | averaged with run blocking; power is also the blockers' anchor | pass protection | pass plays read the pass set; **Rob: power = the punch** (anchor no longer borrows it) |
| 51–53 | Run block power, technique, footwork | averaged with pass blocking | run blocking | runs read the run set; **Rob: power = driving a defender off the ball** |
| 54 | Lead block | nothing | fullback and TE leading | the lead blocker through the hole |
| 55 | Blocking in space | kick returns, stalk blocks | blocking in space | add screens and receivers' blocks on runs |
| 56 | Speed rush | averaged with technique rush (finesse) | speed and bend | read alone for speed moves |
| 57 | Power rush | power moves | power | keep |
| 58 | Technique rush | technique, finesse | hands and moves | keep |
| 59 | Get-off | the rusher's first step | get-off | keep; also the stunt's looper (speed stands in today) |
| 60 | Double teams | nothing | against two blockers | **Rob: a run-stop rating, moves to Run defence; read on both.** Anchor is holding against one, double teams against two. On the rush it **unlocks power rush against a double**: low double teams with high power rush still gets crushed; both high gets through more often (still a disadvantage) |
| 61 | Block shedding | getting off blocks | shedding | keep |
| 62 | Tackling | tackles | tackling | keep |
| 63 | Hit power | big hits, forced fumbles | hit power | keep |
| 64 | Pursuit | angles to the carrier | pursuit | keep |
| 65 | Anchor | DL holding the point; blockers use pass block power instead | not getting pushed back | **Rob: offensive and defensive linemen, not getting pushed back;** blockers read anchor, not pass block power |
| 66 | Man coverage | man | man | keep |
| 67 | Zone coverage | nothing | zone | zone landmarks, handing off routes, breaking on throws in his zone |
| 68 | Press | the jam | press | keep |
| 69 | Coverage footwork | nothing | backpedal, quick breaks (slot) | **Rob: keep, as coverage technique** (the defender's counterpart to routes; agility is the body) |
| 70 | Flip hips | nothing | turning to run (outside) | verticals and double moves |
| 71 | Pass breakups | averaged into defenders' ball skills | breakups | read alone: the breakup chance |
| 72 | Interceptions | averaged into defenders' ball skills | picks | read alone: the pick chance |
| 73 | Route squeeze | nothing | contact downfield, speed cap | pinning to the sideline, 02's speed cap |
| 74 | Kick power | distance | power | keep |
| 75 | Kick accuracy | accuracy | accuracy | keep |
| 76 | Punt power | distance | power | keep |
| 77 | Punt accuracy | placement | placement | keep |
| 78 | Long snap | nothing | the snap on kicks | snap quality: operation time, the odd bad snap |
| 79 | Returns | returners: averaged into vision and elusiveness | fielding cleanly, fair-catch judgement | muffs and fair-catch decisions |
