# #89 Ratings review: what every rating does — proposal

_Status: **proposal for Rob's review (2026-11-23).** Backlog #89, from #87's sim needs. Every number is a
placeholder. When approved, Part E becomes one brief to the 3d session (docs/handoffs/sim-ratings-wiring.md) and
replaces #87's piecemeal ask._

## How the ratings reach the field today
- **76 visible ratings** (02, `ratings.json`) plus 3 derived for display (juke, pass block, run block).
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
| **Anticipation** mixed with play recognition (defenders), finding space (receivers) and pre-snap (linemen) | three ratings share one field, so each moves the others' jobs | each read alone where it belongs (Part C) |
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
| **Finding space** | settles in the soft spot | receivers against zone (today blended into anticipation) | 1 |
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
| **Toughness** | plays through pain | **Mgmt** (injuries, `health.cpp`); on the field later with #32 wear | — |
| **Recovery** | mid-week fatigue | **Mgmt** (weekly fatigue); in-game is stamina | — |
| **Leadership** | the rating | **Mgmt** (voices, #87) | — |

**Tiers** are the order for the 3d session: tier 1 is what #87 and QB realism need, tier 2 rounds out each
position, tier 3 is specialist.

## Part D: what moves each rating (one owner per effect)
| System | Moves | When |
|---|---|---|
| **Development** (progression.md) | every rating, by column | seasons, weekly practice |
| **Proficiency** (scheme knowledge) | technical ratings + pre-snap, scheme discipline, play recognition | while learning a scheme |
| **Morale** (#87 F) | his key technical ratings (Happy +1 … Checked out −10), **loafing odds** | weeks |
| **Chemistry** (#87 A) | anticipation, play recognition, pre-snap + teamwork: line technique, short and medium routes, zone coverage (−5 to +3) | seasons |
| **Buy-in** (#87 B) | scheme discipline, hustle, toughness (−4 to +2), **freelancing odds** | weeks to months |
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
5. Management side (Management build, not 3d): a rating that nothing reads gives **no weight in overall** until it's
   wired, so values and pay track what matters on the field.
6. A **rating-effect test**: for each rating, raise one player's by 20 and measure the outcome it should move (catch
   rate, sack rate, yards after contact …). A rating that moves nothing fails.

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
