# Contact: who moves the players, and how we get to Backbreaker

Design pass, 2026-12-11. No code changed. Covers every kind of contact the sim models: tackles made, broken and missed, carrier moves, line play, pass-game contact, kick blocks, bumps, piles, falls and the time after the whistle. Revised the same day with the Ragdoll work session's review, which read Rob's local `main` at dbb0c45 (Dec 10) and the branches. Unreal line numbers marked (dbb0c45) come from that review; the rest are from GitHub `main` at 679d68c (Dec 4), which is still GitHub's latest, so they may have moved. The ragdoll, fling-fix, muscles and dive-variant work on Rob's PC (`ragdoll/fling-fix`, `capsules/muscles-contact`, `anim/dive-variants`, `FootballActiveRagdoll.cpp`) is not on GitHub; section 7 lists what it already does.

## 1. The answer

- **Keep the sim in charge of what happens. Hand the drawn bodies how it happens.** For every kind of contact, the sim decides who touches whom, who wins, who goes down, which way and how fast. The drawn bodies never change those facts. But while bodies are in contact, the drawn bodies stop copying the sim frame by frame and instead *chase* it, within limits a real body has.
- **One owner per thing, never two.** Today the sim, the pair clip and the muscles all try to set the same player's facing and position. That is where the snap, the warp drops and the flings come from. The fix is a rule: at each moment of a play, each of position, facing, pose and contact has exactly one owner.
- **The drawn body is a follower with a budget.** It may lag or lead the sim by a set distance and angle, and it closes the gap no faster than a player can move or turn. It never snaps, except when a new play teleports everyone.
- **Every contact is a "contact group".** Any players the sim links (a grip, a block, a pile, a return block), or that a sim fact pairs (a stiff arm, a bump, a hit at the catch), are drawn as one unit for as long as the contact lasts. The unit follows the sim; inside it, physics and balance do the pushing. The same rules then cover a tackle, a double team and a gang tackle.
- **The look-ahead helps where it runs.** While a carrier is held, the game runs the sim 1.5 s ahead (`FootballLookAhead.h:17`), so the drawn bodies know how a tackle ends before it happens. Other contact (blocks, bumps, hits at the catch) works from the sim's facts as they happen, and the follower's budget absorbs the short lag.
- **Balance is the big missing piece, and it's buildable if we cheat the way games do.** Not a full walking robot. A "helping hand" force that holds the pelvis over the sim's spot, weakened as the sim's balance drains, plus a stepping rule that puts a foot down where the body is falling. That one layer gives the broken-tackle stumble, the lineman getting walked back, the receiver jolted at the catch and the brace against a bump.
- **Clips become a guide.** They supply the arms' wrap, the stiff arm, the punch, the leg drive and the protective fall as targets for the muscles, not a script both bodies must hit. Warping is allowed only on the approach, spread over it, never after contact.

The work starts with merging the branch work (step 0, under way as its own task). The first new fix after that (step 2) is small: during a tackle, turn the whole pair the way the sim turns them, as one unit, instead of freezing the clip's facing at the grip and resetting the meshes when the pair is dropped.

## 2. Why the snaps happen (from the code)

1. When a tackler grips the carrier, the sim makes both of them turn to face each other. `World::update_facing` (`sim/src/world.cpp:500` (dbb0c45)) squares up anyone in a link, at the body's turn rate: 12 rad/s by default (`body.h:45` (dbb0c45)), 10 to 16 in a game (`passplay.cpp:229` (dbb0c45)). That's 570 to 920 degrees a second. A carrier grabbed from the side spins 150 degrees in about 0.2 s. That rule was written for blocking, where squaring up is right. For a tackle it isn't football: a man grabbed from the side doesn't spin to face the tackler.
2. The pair clip is lined up with the carrier's facing at the grip, and that facing is then frozen (`FootballMoveCue.h:333` `GripYaw`, used by `StartPair` at `:166` and re-lined at `:298`).
3. Every frame, the tackler's mesh is slid and turned back to the clip's spot, up to 160 cm (raised from 110 on Dec 9) and 75 degrees (`FootballMoveCue.h:91` (dbb0c45)). Past twice that, the pair is dropped (`:110`, checked at `:302` (dbb0c45)).
4. A dropped pair puts both meshes straight back on the sim's facing: `EndPair` resets the meshes at once (`FootballPlayerVisual.cpp:1123` (dbb0c45)), while the animation blends out over 0.2 s. With 150 degrees between them, that's a one-frame turn. Easing it (on the branches) turns it into a very fast turn, which still isn't something a body can do.
5. Separately, on `main` falls switch the whole body from animation to physics in one frame (`StartRagdoll`, `FootballPlayerVisual.cpp:1283` (dbb0c45): blend weight 1, simulate on, push applied). The research file's fling causes (bodies inside the turf, uncapped push-out, velocity from a big kinematic step) all live at that switch. The branches already fix most of this (section 7).
6. Five more snaps have nothing to do with contact, and the snap report has to cover them too:
    - **The whistle:** drawing stops between sim steps, so players jump 10 to 15 at a time (`FootballGameDirector.cpp:1072` (dbb0c45)).
    - **The start of a fall:** `BeginFall` zeroes the mesh offset (`FootballPlayerVisual.cpp:925` (dbb0c45)), up to 7 ft on seed 1.
    - **The slide handover:** 4 ft and 80 degrees (`FootballPlayerVisual.cpp:1322` (dbb0c45)).
    - **The huddle break:** players move at about 40 mph for 0.33 s (`FootballGameDirector.cpp:1106` (dbb0c45)).
    - **Pose-only swaps:** 2 or 3 a game where the pose changes in one frame, for example the first frame of a get-up turning 167 degrees. These need blending inside the animation, not a position fix.

So the bugs aren't separate. They are the same disagreement showing up in different places.

## 3. Who owns what, at each moment of a contact

Four things can move a player: **position** (where the body is on the field), **facing**, **pose** (what the limbs do) and **contact** (how two bodies push on each other). "Sim" means the 2D sim's body. "Clip" means animation (motion matching or a pair clip). "Muscles" means the physics body pulled toward the clip's pose. "Balance" means the new balance layer (section 4). Every kind of contact in section 5 passes through some of these moments.

| Moment | Position | Facing | Pose | Contact | Physics strength |
|---|---|---|---|---|---|
| Free running | Sim (drawn body follows exactly) | Sim | Clip (motion matching) | None | Off or light, upper body jostle only |
| Approach (contact expected within about 0.5 s) | Sim, drawn body may start a bounded warp toward the line-up | Sim, warp within budget | Clip (approach half, or interaction pick) | None | Ramping up |
| Contact starts (grip, punch, hit, bump) | Sim decides it; its momentum change or force is applied to the physics bodies | Contact group (below) | Muscles, clip as target | Physics, sized by the sim's hit or force | Full in the bodies in contact |
| Engaged (struggle, block, pile) | Sim owns the group's centre; drawn group follows it within budget | Group axis follows the sim's link line, turn-limited | Muscles + balance; clip guides arms and legs | Physics, hand constraints mirror sim links | Full |
| Contact ends without a fall (broken tackle, shed, bump absorbed) | Each body back to following its own sim body within budget | Follower, turn-limited | Muscles + balance while stability recovers, then clip | None | Ramping down as the sim's stability recovers |
| Fall (sim knock-down) | Sim's fall direction and speed (`fall_vel`) seed the bodies; physics carries them | Physics | Physics, protective-fall clip at low strength | Physics | Balance off, muscles low |
| Ground | Wherever physics left the body; sim spot may differ (bounded) | Physics | Ragdoll settling | Ground, other fallen bodies | Limp, damped |
| Get-up | Drawn body eased back onto the sim's spot as he rises | Eased to sim facing | Get-up clip picked from the ragdoll pose | None | Ramping back to light |
| After the whistle | Drawn bodies own everything (the sim has stopped) and head for their next spots | Drawn | Clip (coast, pull up, optional shoves) | Light physics only | Light |
| Next snap | Teleport to the sim (the one allowed snap) | Sim | Clip | None | Reset |

### The contact group (the key idea)

When the sim puts bodies in contact, they become one unit for drawing purposes. The unit has a centre (between the sim bodies) and an axis (the line between them, which is the sim's link for a grip or a block). The clip's offset between the bodies is held in that frame. Each frame:

- The unit's centre moves toward the sim's centre, and its axis turns toward the sim's link line, no faster than a set turn rate (start at about 270 degrees a second, to be tuned on film).
- Inside the unit, each body is free to stagger, step and get driven by physics and balance.
- The unit is never dropped because of a gap. It ends when the sim's contact ends (the link breaks, the hit is over, the bodies part), and each body goes back to following its own sim body at the follower's limits.
- A third body joining (a gang tackle, a double team) joins the unit; one leaving (a split double team, a tackler thrown off) leaves it with the follower's limits.

This replaces the frozen facing, the drop rule and `EndPair`'s instant reset. No body is ever asked to cover a gap in one frame.

### When a body is over its budget, and the player you control

- **Over budget:** if the sim moves further than the budget allows (a long fall slide, a teleport-like jump), the drawn body never snaps. It catches up gradually at its fastest believable speed and turn rate. The easing on the branches, with a cap on turn speed, does this today and becomes this fallback once the follower lands.
- **The player you control:** a follower that lags reads as input lag. The defender (or carrier) you control gets a much tighter budget, or none, outside contact, so the stick feels direct. Inside contact he follows the same group rules as everyone else.

### How the sim and the drawn bodies stay in agreement

I compared three ways:

1. **The sim waits on the bodies (physics decides).** This is Backbreaker's way. It breaks too much here: the sim would stop being deterministic (Chaos isn't, across machines), replays and the hash tests would fail, headless tuning and fast mode couldn't run, and every rating in the rulebook would stop meaning what it says. Rejected.
2. **The sim's result as the target (recommended).** The sim runs as now. The drawn bodies chase its result with limits, and plan ahead using the look-ahead where it runs. The sim stays the only source of gameplay truth, and nothing goes back into it.
3. **Lock-step snapping (today).** The drawn bodies copy the sim each frame, with clips and muscles layered on. This is what produces the snaps.

Option 2 has one honest cost: for a moment the picture can disagree with the sim by up to the budget (say 60 cm and 45 degrees). That's invisible at the game camera and far better than a snap. Ball spots come from the sim, so nothing gameplay-wise depends on where the drawn body lies.

**A possible sim change, later and only if needed:** stop squaring up a held ball carrier to his tackler (in `update_facing`, a carrier in a tackle link would keep turning toward the way he's moving; blocking links keep squaring). It's bigger than it looks: facing feeds balance (`facing_factor`, `physics.cpp:36` (dbb0c45)) and the state hash (`world.cpp:589` (dbb0c45)), so it changes results, replays and tuning. It needs a tuning-rule proposal, a rulebook entry and a tuning run. The drawn-body fixes (steps 2 and 3) come first; if the snap report then shows no tackle spins, this change isn't needed.

## 4. Balance: what it takes to get the Backbreaker look

### What Backbreaker did

Backbreaker used NaturalMotion's Euphoria: a fully simulated body with muscles and a motor "nervous system" that synthesised every tackle live, taking speed, height, weight, posture, limb velocity and ground into account ([Shacknews interview](https://www.shacknews.com/article/48743/interview-backbreakers-matt-sherman), [Wikipedia](https://en.wikipedia.org/wiki/Euphoria_(software))). Its characters tried to stay up: they braced, stepped, staggered and caught their falls. That is what made hits look physical and different every time. The public material doesn't say how its balance worked inside.

### What a balance layer needs

1. **Weight over the feet.** Keep the body's centre of mass over the area between the feet. If it drifts out, either push it back (bracing) or move a foot under it (stepping).
2. **A world-space trunk.** The pelvis and chest are held upright in world terms, not relative to the legs. This is the standard trick in physics character control: SIMBICON controls the torso with a world-frame controller and works out the hip torque from it ([SIMBICON paper](https://www.cs.ubc.ca/~van/papers/2007-siggraph-simbicon.pdf)). It also fixes the forward hunch in the research file.
3. **Stepping.** When a push moves the centre of mass too far or too fast, place the next foot further out. SIMBICON's rule is one line: the swing foot's target moves by a gain times the distance from the stance foot to the centre of mass, plus a gain times its speed. The "capture point" idea from robotics gives the same thing: the spot to step to is about the centre of mass plus its velocity times the square root of (hip height over gravity).
4. **Stagger and recovery.** A series of steps that slowly cancels the speed, with the trunk leaning against it. This is the broken-tackle stumble, the lineman walked back and the receiver jolted at the catch.
5. **Giving up.** When balance is gone, stop trying: drop the trunk control, let the legs fold, bring the arms out.

### What's realistic for a solo dev with Claude writing C++

A true physics walker that keeps itself up with joint torques alone (SIMBICON, Euphoria) is a research-sized job and fragile to tune. I don't recommend it.

What I recommend is **assisted balance**, which is how most games get this look. Rob chose it on Dec 11 (decision 3). Euphoria reportedly uses helper forces too, and today's pinned pelvis is already an assist force with no cap, so this is the smaller step from where the code is:

- **The helping hand:** an invisible, capped force and torque on the pelvis that holds it over the sim body's position, upright. Its cap comes from the sim's own balance (`Body::stability`, `Posture`). Full stability: a strong hand, the player absorbs a bump and stays planted. Low stability: a weak hand, he gets driven back and has to step. Stumbling: weaker still, so he staggers. Fallen: no hand. The sim already computes all of this for every kind of contact (grips, punches, shoves, bumps all feed `contact_force_` and stability in `world.cpp:194-205`, `:314-335`), so the 3D balance just reads it.
- **Legs that step, but kinematically planned:** feet stay planted (IK) while the pelvis is within a radius of them. When the pelvis leaves it, pick a step target with the capture-point rule and have the foot travel there along an IK path. The leg's muscles then pull the physical leg to that target. Physics shows the struggle; the plan keeps it standing.
- **This matches the sim's model:** the sim body is already the centre of mass in 2D, with a balance reserve and a base width. The 3D balance layer is the same idea drawn in 3D, so the picture and the sim agree about who's losing balance.

### Rules for the assist (from the Ragdoll work review, Dec 11)

- **No puppet look:** cap the helping hand's force by the player's weight, and fade it by the sim's stability, not by how far the drawn body has drifted.
- **Steps that don't slide:** take each step's direction and size from the sim's push and movement, not from physics, or the pelvis force drags the planted foot back.
- **Running contact stays on animation:** above about 15 mph stepping can't keep up, so contact at running speed keeps animation plus the 12% to 100% ramp. Stepping is for standing and slow contact.
- **Jumps:** every new force and foot plant goes through the settle and easing rules. The merge's three leftover foot flings (82 to 89 mph) sit right at the 80 mph fling limit.
- **A stumble signal from the sim:** each push's direction and strength, and how fast stability is draining, sent as facts the visuals read. Facts only: no change to results or the state hash.
- **Where it grows from:** the freed-pelvis spring and its pelvis release on `anim/dive-variants` (54fbf3c), in place of today's pinned pelvis.

On Unreal 5.8, the long-term home is the **Physics Control component** (the plugin Epic's Game Animation Sample uses for its powered ragdoll, tackles and get-ups). It gives world-space and parent-space controls per body, strength, damping, force caps and body modifiers. It has no balance built in; the helping hand and the stepping are ours to write. Size: the helping hand is small; stepping is medium and the riskiest part to tune; together they're the largest piece in this plan.

What's already there: the branches have whole-body muscles (`FootballActiveRagdoll`) and a `DrivePelvis` spring, which is a basic helping hand to grow from. Physics Control ships with 5.8 but isn't switched on in `Football.uproject`. The helping hand doesn't need it: the current physical-animation component can carry the force, so step 9 can start without it, and switching the plugin on gets its own small test (step 8). Before adding it, measure frame time with 22 physical bodies, and prototype in the bump test mode (`-FootballMode=bump`, commit 983ddcb).

## 5. Every kind of contact

Each row says what the sim decides today, who moves the drawn bodies, what's missing, and the build step (section 8) that covers it. "Group" means a contact group (section 3).

### Carrier against tacklers

| Contact | What the sim decides now | Who moves the drawn bodies | Missing | Step |
|---|---|---|---|---|
| Wrap tackle, arm tackle | Grip and link with hit direction (`contact.cpp:483-501`), momentum exchange at the grab (`:514-524`), tackle rolls (`:660-678`), fall direction and speed | Approach warp, then a group of two; struggle on muscles and balance; fall seeded by `fall_vel` | Today the clip's facing is frozen and the pair drops at 150 degrees | 2, 3, 11, 12, 13 |
| Big hit | Same grip with the hit's momentum, often a quick knock-down | Group of two; the sim's momentum change goes into the physics bodies at contact, then a short fall | Hits look the same from seed to seed; nothing carries the sim's speed into the bodies | 11, 13 |
| Gang tackle, pile | Extra links on the carrier, pile momentum (`contact.cpp:488`), grip stop (`:497`) | One group for everyone linked; legs drive along the pile's direction | Hand constraints that mirror each link | 12 |
| Broken tackle (he keeps his feet) | The link breaks (`LinkBroken`), the shock drains his stability so he may stumble, the tackler waits 30 ticks; stats count it | The group ends; each body goes back to its follower; the carrier's weaker helping hand and stepping give the stumble; the tackler's arms come off his body and he stumbles too | Nothing draws the stumble; the group end has to come from the sim's link break, not a timer | 15 |
| Missed tackle | The miss roll; the tackler overruns and waits 36 ticks (`contact.cpp:452`); a diving miss knocks the tackler down (`:563`) | Approach warp; the tackler reaches and closes on air; overrun stumble from his own sim body; a diving miss goes to a fall | A reach-and-miss clip; the overrun stagger | 15 |
| Juke, spin, hurdle, stop-and-go, jump cut, dead leg | The move, its kind and rating (`contact.cpp:154-174`), the traction and drive changes (`:249-290`), the miss and wrap odds | The carrier's clip, picked by the move's kind; the near tackler reaches where the carrier was | Today a procedural move; a clip per kind; the tackler's reach toward the old spot | 15 |
| Stiff arm | The miss and wrap odds (`contact.cpp:427-429`, `:459`), and a 900 to 1800 N push on tacklers within 1.6 m in front (`:706-714`) | Arm IK to the tackler's chest or helmet, a hand constraint while the push lasts; the push goes into the tackler's helping hand, which gives way as his stability drops | Arm IK; the hand constraint; the push into the tackler's body | 15 |
| Truck | Lower pad level, more drive and a wider base (`contact.cpp:273-279`), lower wrap odds (`:461`) | A low, driving clip; at contact a group of two; the tackler absorbs the sim's momentum and is driven back or down | The lowered body and the driven-back tackler | 11, 15 |
| Carrier dive, QB slide | The carrier knocks himself down (`contact.cpp:747-754`) | His own fall, with a dive or slide clip guiding it | Falls today switch in one frame | 13 |
| Fumble on a hit | The forced-fumble roll | The ball follows the sim; the bodies are whatever contact the hit was | None for the bodies | 11 |

### Line play (pass and run blocks)

| Contact | What the sim decides now | Who moves the drawn bodies | Missing | Step |
|---|---|---|---|---|
| Engaged block | A hands link between blocker and rusher (`drill.cpp:605`); squaring up (right here); the rusher's move and the blocker's counter | A group of two (three for a double team); hand-to-chest constraints while the link holds | Upper body only today; legs don't take part | 8, 16 |
| Rush moves and counters (bull rush, swim, spin, long arm; anchor, punch, mirror, stay square) | Which move and counter, and their punch, stagger and lunge forces (`drill.cpp:512-521`) | Clips per move guide the arms; each sim force is applied as a push on the chest | A clip per move; the forces into the bodies | 16 |
| Walked back, anchoring | The anchor decides how far the blocker gives ground (`drill.cpp:329`) | The group's centre follows the sim back; the blocker's helping hand and stepping make it a fight for every step | Stepping (this is the best showcase for it) | 10, 16 |
| Shed | The shed roll and its tick (`drill.cpp:578-590`); the link ends | The group ends; the hand constraints break; the rusher's shed clip; the blocker stumbles if his stability dropped | Clean group end; the stumble | 16 |
| Pancake, blocker down | `DrillOutcome::Pancake` (rusher down) and `BlockerDown` | A fall seeded by the sim, with the other player falling on top or standing over him | Falls today switch in one frame | 13, 16 |
| Run blocks | Penetration, the late shed, the drive (`drill.cpp:239-253`, `:583-590`) | As engaged blocks; the group drifts the way the sim drives it | As above | 16 |
| Chips, help shoves | A shove force (`protect.cpp:477`, `passplay.cpp:4302`) | A short contact: a shove clip on the chipper; the push into the rusher's helping hand | A short-contact window for one push | 17 |

### Pass game

| Contact | What the sim decides now | Who moves the drawn bodies | Missing | Step |
|---|---|---|---|---|
| Press jam at the line | A contest that only scales speed; a whiff leaves the defender slowed and turned (`coverage.cpp:905-920`). No link, no body contact | A short contact window staged from the jam's facts: hand punches, a lean, the defender turned on a whiff | All of it; the sim gives enough facts to stage it | 18 |
| Holding, illegal contact downfield | A slowing impulse on the receiver (`passplay.cpp:3356`) | A short contact window: a grab clip, the impulse into the receiver's helping hand | All of it | 18 |
| Hit at or just after the catch, pass broken up | The catch slows the receiver (`passplay.cpp:2384`); a zone defender's hit can knock the ball loose (`:2296-2322`, `hit_loose_by`, `zone_hits`) but has no body effect: no impulse, no knock-down | Today only the ball shows it. With a sim body effect: a group of two at the catch, the hit into the receiver's body, a stumble or fall | A body effect in the sim (decision 5); without it, only a jolt drawn from the facts, never a fall | 18 |
| Sack | `knock_down(qb_)` at once (`passplay.cpp:3866`), no grip or struggle | Staged from the rusher's approach: a short group at the sack, then the QB's fall; the look-ahead doesn't run here, so it uses the sim's pressure facts | A wrap clip; the fall ramp | 13, 18 |
| QB hit while throwing | Not modelled | n/a | Not in the sim; a later football rule if wanted | n/a |

### Kicks

| Contact | What the sim decides now | Who moves the drawn bodies | Missing | Step |
|---|---|---|---|---|
| Return blocks | Hands links (`kickplay.cpp:447`), squaring up | As engaged line blocks, in the open field | As line play | 19 |
| Vise jams on gunners | A hold-up on the gunner (`kViseBase` 12, `kViseRange` 30) | A group of three while the jam lasts; the gunner fights through with stepping | The group and the drawn jam | 19 |
| Coverage tackles | The same tackle code as from scrimmage | As tackles | As tackles | 2 to 15 |

### Everyone

| Contact | What the sim decides now | Who moves the drawn bodies | Missing | Step |
|---|---|---|---|---|
| Incidental bumps | Inelastic disc collisions that feed `contact_force_` into balance (`world.cpp:296-335`); a hard bump can make a player stumble or fall | A short contact window between the two bodies; each takes the push into his helping hand, and a stumbling posture makes him stagger | Nothing drawn today: bodies pass through or slide | 17 |
| Stumbles from any cause | Posture `Stumbling`, low stability | Weaker helping hand plus stepping give the stagger, whatever caused it | The balance layer | 9, 10, 17 |
| Bodies on the ground | Fallen bodies stay in the sim | Ragdolls settle against the ground and each other; standing players step over them (foot targets avoid them) | Step targets that avoid bodies | 10, 13 |
| After the whistle | The sim stops; presentation coasts players and pulls them up (`FootballCoast.h`). No shoves are modelled | Drawn bodies own everything and head for their next-snap spots; optional shove and celebration clips with light physics | Optional extras (decision 6) | 20 |
| Ground touches while standing | Nothing (the sim has no turf contact) | The turf should only hold feet up | The turf is Movable, so `OnBodyHit` treats any ground touch as contact and ramps physics to full | 5 |
| The carrier's ball arm | The sim carries the ball | Once arms use physics, the ball arm stays tucked, as catch-fall does on the branches | A rule for the ball arm in physical arms | 13 |
| Injuries | Decided after the play (`game.cpp` `injuries_after`), not at contact | A slower or delayed get-up for the injured player | The delayed get-up | 14 |

## 6. Clips and warping

- **Clips guide the muscles.** A pair clip still supplies what each body does (the tackler's wrap, the carrier's brace, the stiff arm, the lineman's punch, the rusher's swim), but after contact it's only the target the muscles pull toward, at reduced strength. Physics and balance decide how far each body actually gets pushed.
- **Picking stays.** The sim's facts pick the clip (direction, speed, wrap or arm tackle, big hit, gang, move, size): `TackleFacts` (`FootballMoveCue.h:238-255`) and `FFootballPairPicker` (`FootballContactPairs.*`) carry over. The same approach extends to line play (rush move and counter pick the clip), carrier moves (the juke's kind picks it) and short contacts (the push's size and direction). Later, Epic's multi-character motion matching (Pose Search Interaction assets) can pick from a bigger library, with the same facts as filters.
- **Warping only on the approach.** The bodies are slid and turned into the clip's line-up before contact, with the correction spread over the approach, within the follower's budget. For tackles the look-ahead gives up to 0.5 s of warning. For blocks and short contacts, the approach is predicted from distance and closing speed, so warping is smaller and the follower carries the rest. After contact, no warping: the contact group and physics own them.
- **Clips are recorded at a jog** (the code notes this, `FootballMoveCue.h:103`). Full-speed hits need either faster recordings or physics carrying the extra speed, which this design gives (the sim's momentum goes into the bodies at contact).

## 7. What carries over and what gets replaced

### Keep

- **The whole sim**, including the contact facts it already produces: the grip with its hit direction (`contact.cpp:483-501`), the momentum exchange at the grab (`:514`), the pile momentum (`:488`), the tackle rolls (`:660-677`), the link break and stumble, the carrier moves, the stiff-arm push, the line play links and forces (`drill.cpp`), the bump forces (`world.cpp:296-335`), the fall direction and speed (`world.cpp` `fall_momentum`, `knock_down` at `:137`), stability and posture.
- **The look-ahead and its forecast** (`FootballLookAhead.h:17-35`): when he goes down, how, how fast.
- **The facts the visuals read** (`FootballMoveCue.h:43-82` `FillContact`), and the clip picking above.
- **The carry** (`TickCarry`, `FootballPlayerVisual.cpp:1303` (dbb0c45)): already a drawn body allowed to run ahead of the sim. It becomes one case of the general follower.
- **The get-up from the ragdoll's pose** (`BeginGetUp`, `FootballPlayerVisual.cpp:931` (dbb0c45)), timed to the sim.
- **Stability softening the muscles** (`FootballPlayerVisual.cpp:466`): same idea, moved into the balance layer.
- **The coast after the whistle** (`FootballCoast.h`): already presentation only, as this design wants.
- **From the branches (not on GitHub), once merged in step 0:** whole-body muscles (`FootballActiveRagdoll`); the 12% to 100% contact ramp, Touch and body hits; falls that fade the muscles to a bracing level and release the pelvis with its real speed; settling before re-simulating; push-out capped at 3.4 mph; bodies teleported along with picture jumps; the `DrivePelvis` spring (a basic helping hand); the fling trace (`-FootballFlingTrace`, the start of the snap report); catch-fall (keeps the ball arm tucked; off until step 13).
- **Easing (`EaseJumps`):** the safety net now, with a cap on turn speed; after step 3 it becomes the over-budget fallback.

### Replace

- **Frozen grip facing, the drop rule and the instant reset at the drop** (`FootballMoveCue.h:110`, `:302` (dbb0c45); `EndPair`, `FootballPlayerVisual.cpp:1123` (dbb0c45)) with the contact group.
- **Post-contact warping** (`SetPairWarp`, `FootballMoveCue.h:303-304`; `TickPair`, `FootballPlayerVisual.cpp:1034` (dbb0c45)) with physics plus the contact group. Warping stays for the approach only.
- **The one-frame switch into ragdoll** (`StartRagdoll`, `FootballPlayerVisual.cpp:1283` (dbb0c45)) with a ramp. The branches already do most of this; what's left is falling along the sim's `fall_vel` and carrying the body's speed in.
- **Upper-body-only physics** (`EnableUpperBodyPhysics` on `main`, on the older Physical Animation component; the branches' whole-body muscles go part of the way) with whole-body Physics Control during contact, so legs can step and be driven.
- **The procedural carrier moves** (`ShowMove`) with clips picked by the move's kind, guiding the muscles.
- **The design rule in HANDOFF 5.3** that "legs and pelvis follow the sim, with no physics". Rob ruled on Dec 11 that legs use physics during contact; the rule stays true outside contact. HANDOFF 5.3 gets reworded to say so when step 8 lands, after the frame-time check in step 7.

## 8. Build order

Each step is small, testable and filmable. Step 1 is the gate every later step is checked against. Steps 0 to 6 fix today's snaps and flings, step 7 is the gate before physics in the legs, steps 8 to 14 build the Backbreaker look on tackles, and steps 15 to 20 bring every other kind of contact onto it.

| # | Step | Size | How to film and judge it |
|---|---|---|---|
| 0 | **Merge the branch work (started Dec 11, its own task).** `anim/dive-variants` (54fbf3c) and `ragdoll/fling-fix` fix four of the same flings in the same functions (`PinPelvis`, the re-lock after a bump, `Enable`): pick one fix per fling on the same seeds. Then add `capsules/muscles-contact` (0f528c4 plus the uncommitted ramp, Touch and body hits), the easing and catch-fall | Medium | The fling trace on fixed seeds: no fling that either branch fixed comes back |
| 1 | **Snap report:** build on the branch's fling trace (`-FootballFlingTrace`); add the five non-contact snaps (section 2) and an overlay of sim capsule against drawn body | Small | A number per game: snaps per contact and per play end. Goal zero outside play changes |
| 2 | **Contact group for tackles:** turn and move the pair as one unit after the sim's link line, turn-limited; never drop for distance; no instant reset at the end | Small | Rob's clip of the 150-degree snap, replayed with a fixed seed: no snap |
| 3 | **One follower for every phase:** one set of limits (distance, angle, catch-up speed); the easing as the over-budget fallback; a tight or zero budget for the player you control outside contact | Small | Snap report stays zero across 10 AI games; the stick feels as direct as today |
| 4 | **The non-contact snaps:** draw between sim steps at the whistle; no zeroed mesh at a fall's start; a smooth slide handover; a believable huddle break; blending inside the animation for pose-only swaps | Small to medium | Snap report: those five kinds at zero |
| 5 | **Clean handovers into physics, what's left:** falls along `fall_vel`, speed carried into ragdoll, leg-to-turf contact while standing; make the turf static so ground touches don't count as contact | Small | Fall captures with motion blur off: no streaks; physics doesn't ramp up when a foot touches the turf |
| 6 | **Only if needed: the sim facing proposal.** If the snap report still shows tackle spins after steps 2 and 3, propose that a held carrier doesn't square to his tackler (decision 2) | Small, but a results change | Tuning-rule proposal, rulebook entry, tuning run |
| 7 | **Gate for physics in the legs:** Rob ruled yes on HANDOFF 5.3 (decision 1, Dec 11); what's left is frame time measured with 22 physical bodies, before leg physics goes in | Small | A frame-time number at the game camera in a full game |
| 8 | **Physics Control, its own small test:** switch the plugin on in `Football.uproject`, copy the 5.8 sample's profiles, world-space pelvis and chest; prototype in `-FootballMode=bump` (983ddcb). Step 9 doesn't wait for it | Small to medium | Side by side, old and new, same seed |
| 9 | **Helping-hand balance** grown from the freed-pelvis spring and its pelvis release (54fbf3c), on the current component; force capped by the player's weight and faded by sim stability; legs physical during contact; through the settle and easing rules; the sim sends a stumble signal (push direction, strength, stability drain) as facts | Medium | A "push lab" map: shove a standing player at set strengths; he stays up when the sim says he stays up |
| 10 | **Stepping** for standing and slow contact (under about 15 mph; running contact stays on animation and the ramp), with the capture-point rule, direction and size from the sim's push and movement; step targets avoid bodies on the ground | Medium, riskiest | Push lab: he steps out of shoves instead of sliding; count falls the sim didn't make (should be zero) |
| 11 | **Hits from the sim's momentum:** at contact, apply the sim's momentum exchange to the physics bodies; clip guides the arms | Medium | Same play, different seeds: hits that differ; compare to Backbreaker footage |
| 12 | **Struggle and gang tackles:** hand constraints that mirror the sim's links; leg drive along the pile's direction; bodies join and leave the group | Medium | A gang tackle from the AI game, at full and third speed |
| 13 | **Falls:** balance off at the knock-down, fall along `fall_vel`, protective arms, catch-fall back on with the ball arm tucked; covers tackles, dives, slides, sacks and pancakes | Small | Falls in the direction the sim says; no flings; the ball stays in the arm |
| 14 | **Get-ups by pose matching** from the ragdoll pose (the sample's method); a slower get-up for an injured player | Medium | Get-ups from face down, face up, side |
| 15 | **Broken and missed tackles, carrier moves:** the group ends on the sim's link break with a stumble for both; reach-and-miss clips and the overrun stagger; a clip per juke kind; stiff arm with arm IK, a hand constraint and the push into the tackler; truck driving the tackler back | Medium | 50 broken and missed tackles from AI games: each one looks like the sim's call (stumble when the sim says stumble) |
| 16 | **Line play:** blocks as contact groups (squaring kept); hand-to-chest constraints; rush moves and counters as clip guides with the sim's forces into the chest; walked back with stepping; sheds and pancakes | Medium to large | The pass-rush drill (`-FootballMode=drill`) at game and close cameras: the walk-back matches the sim's distance |
| 17 | **Short contacts and bumps:** a short contact window for one push (chips, help shoves, incidental collisions); stumbles from any cause drawn with balance | Small | An AI game: no bodies passing through each other; bumps that cost the sim balance show a stagger |
| 18 | **Pass-game contact:** press jams staged from the jam facts; holding as a grab; the hit at the catch (with decision 5) as a group of two; sacks staged from the rush | Medium | Press-heavy and zone-heavy plays from `tune --eleven` seeds, filmed |
| 19 | **Kick contact:** return blocks and vise jams on the step 16 machinery | Small | Punt returns from AI games |
| 20 | **After the whistle extras:** shove and celebration clips with light physics, heading to the next spots (decision 6) | Small | 10 play ends: no snaps before the next snap's teleport |
| 21 | **Bigger clip library** with multi-character motion matching, across every kind above | Ongoing | Variety count per 100 contacts of each kind |

Steps 9 and 10 are the riskiest. Steps can be split across sessions as long as one session owns `FootballMoveCue.h` and `FootballPlayerVisual.cpp` at a time; until step 0 lands, that's the merge.

## 9. Risks

- **The merge (step 0):** two branches fix the same flings in the same functions differently. Picking one fix per fling on the same seeds, with the fling trace, keeps the merge from bringing a fixed fling back.
- **Stepping may be hard to tune.** If step 10 stalls, the helping hand alone (step 9) still gives a good brace-and-stagger look; stepping can fall back to short stagger clips picked by direction. Line play (step 16) leans hardest on stepping.
- **Cost:** full physics on 22 bodies is heavy, and line play puts eight to ten bodies in contact at once at the snap. The only number so far is an estimate from film logs (about 18.8 ms a frame against 17.1 ms, PNG saving included), not a profile, so step 7 profiles it before leg physics goes in. Only the players in or near contact (and near the camera) get full physics; the rest stay on clips. Linemen far from the ball may need a cheaper version.
- **Input lag:** a follower budget on the player you control would feel like lag; step 3 keeps his budget tight or zero outside contact.
- **The ball arm:** once arms use physics, a hit can swing the ball arm open; catch-fall's tucked arm has to carry over (step 13).
- **No look-ahead outside tackles:** blocks, bumps and hits at the catch work from the sim's facts as they happen. The follower's budget absorbs the lag; if it shows, the look-ahead could later run during more of the play, at a cost.
- **Replays look slightly different:** the sim's replay stays identical, but Chaos isn't deterministic, so the drawn hits can vary, and filmed clips won't repeat exactly even on the same seed. Judge steps by counts over many plays, not by one clip matching another. Fine for a single-player game; the sim stays the record.
- **Puppet look and sliding steps:** a helping hand that's too strong makes players look held up on strings, and steps planned from physics slide. The rules in section 4 (cap by weight, fade by stability, steps from the sim's push) are the guard.
- **Foot flings at the limit:** three foot flings left after the merge sit just above the 80 mph limit, so new forces must go through settle and easing or they'll cross it.
- **What reads at the game camera:** a lot of detail won't show behind the QB, line play least of all. Judge every step from the game camera, and only then up close.
- **Doing too much at once:** step 2 alone will remove the snap Rob saw. Resist starting balance before steps 0 to 5 land.

## 10. Decisions for Rob

1. **HANDOFF 5.3 (step 7): decided.** Rob ruled on Dec 11 that legs use physics during contact; outside contact they still follow the sim. HANDOFF 5.3 is reworded when step 8 lands, and the frame-time check in step 7 comes first.
2. **The sim facing rule (step 6):** should a held ball carrier stop spinning to face his tackler? It changes results, replays and tuning, so I recommend waiting: do steps 2 and 3 first, and decide only if the snap report still shows tackle spins.
3. **How far balance goes (steps 9 and 10): decided.** Rob chose assisted balance with stepping on Dec 11, not a full physics walker, with the Ragdoll work review's rules in section 4.
4. **Branch work:** decided. Rob started the merge on Dec 11 as its own task (step 0).
5. **A body effect for hits at the catch (step 18):** today a defender's hit on a receiver can knock the ball loose but doesn't move the receiver. Should the sim add a push, a stability loss and a chance of a knock-down? It's a football rule change (tests, rulebook entry, tuning run). I recommend yes, when step 18 comes up; until then the hit can be drawn as a jolt only.
6. **After the whistle (step 20): decided.** Rob chose on Dec 11 to keep shoves and celebrations purely visual, with no sim rule behind them (no penalties, no fights).
7. **Sacks: decided.** Rob chose on Dec 11 to leave the sim's instant knock-down as it is and stage the rusher's wrap from the sim's pressure facts, with no sack struggle added to the sim.

## Sources

- Code: BoogerBoss/DraftAndDevelop `main` at 679d68c (files and lines cited above); the Ragdoll work session's review of Rob's local `main` at dbb0c45 and the branches `ragdoll/fling-fix`, `capsules/muscles-contact` and `anim/dive-variants` (Dec 11), for the lines marked (dbb0c45) and the branch work in section 7; `docs/handoffs/animation-review.md` (paired contact, starting at the grip, after the whistle); `docs/HANDOFF.md` 5.3.
- Earlier research: `football-research/contact-physics-best-practices.md` (Madden BOOM Tech, Epic 5.8 Game Animation Sample, Frostbite, DReCon, fling causes).
- Shacknews, "Interview: Backbreaker's Matt Sherman": https://www.shacknews.com/article/48743/interview-backbreakers-matt-sherman
- Wikipedia, "Euphoria (software)": https://en.wikipedia.org/wiki/Euphoria_(software)
- Epic, "Download the latest Game Animation Sample project, now updated for UE 5.8": https://www.unrealengine.com/tech-blog/download-the-latest-game-animation-sample-project-now-updated-for-ue-5-8
- Epic API, UPhysicsControlComponent: https://dev.epicgames.com/documentation/unreal-engine/API/Plugins/PhysicsControl/UPhysicsControlComponent
- Yin, Loken, van de Panne, "SIMBICON: Simple Biped Locomotion Control" (SIGGRAPH 2007): https://www.cs.ubc.ca/~van/papers/2007-siggraph-simbicon.pdf
- Epic forums, community write-up of a UE5 active ragdoll (pose tracking with Locomotor and IK; unverified): https://forums.unrealengine.com/t/how-i-spent-weeks-fighting-ue5-physics-to-create-a-gta-4-rdr2-style-active-ragdoll-and-the-exact-blueprint-to-do-it/2851065
- Capture-point stepping: Missura and Behnke, "Capture Steps" (RoboCup 2014): https://www.ais.uni-bonn.de/papers/RoboCup_2014_Missura_Capture_Steps.pdf
