# The Person Bible ([index](bibles-index.md))

Ratings, traits, personality, tendencies, preferences, job ratings, measures and generation.

Rob 2026-12-05: one central place for every number a person carries, its definition, and where the game reads it,
in the style of the Passing Scheme Bible (routes-bible.md). "Leg drive" means the same thing to the sim, the player
page, the rulebook and every session. 02-people.md 2a/2b and the proposals keep the history and the reasons; **this
doc keeps what each rating, trait and tendency means now.** If this doc and a topic doc disagree, this doc wins and
the topic doc gets fixed (00-systems.md stays the source of truth for how systems work; it points here for
definitions). A definition changes only when Rob says so, and the change is dated here.

**Scope** (Rob 2026-12-10): everything that makes up a person in the game: every rating, trait, personality value,
tendency, preference, job rating, metric and measure. **How a rating plays out on the field lives in its subject bible**
and the entry points there; Locked text already here stays until its subject bible is built (bibles-index.md).

**Layout, labels and rules:** [bibles-index.md](bibles-index.md) (Rob 2026-12-10). The Person Bible sits beside the
23 numbered bibles and stays one file for now.

**Official definitions, standards and rulings** (Rob 2026-12-05). #184 began as an audit and became this: every entry
gets an official **definition**, a **standard** (scale, what it's measured against, how it's shown) and **rulings**
on what it does (at creation, in growth, scouting, tendencies, value and on the field). The bible is the authority;
design docs and both code sessions follow it.

**How each entry runs** (Rob 2026-12-05), one at a time in group order:
1. **Gather:** every design mention with its date, the management code, the 3d code and the rulebook. Infer nothing.
   Nothing from the gathering is shown to Rob (no summary, no contradictions list).
2. **Propose:** a full ruling (definition, standard, each effect), each part labelled, within the rules below.
3. **Rob reviews and tweaks** the proposal.
4. **Write the final ruling** here from Rob's review, dated and Locked; conflicting docs get a pointer here; code
   changes are added to proposals/184-code-changes.md, sent to the owning sessions in one update on Rob's word.

## Branches
Statuses as of 2026-12-10 (#184 runs entry by entry; each entry carries its own status).
- **Part 1: Visible ratings (0–99).** Being built (#184).
  - 1 Body · 2 Physical · 3 Mental · 4 Passing · 5 Ball carrying (juke and its moves Parked 2026-12-08) · 6 Receiving
    (ball tracking Parked 2026-12-08) · 7 Blocking · 8 Pass rush: **every entry Locked.**
  - 9 Run defense: block shedding Locked 2026-12-10; tackling (proposal held for the reorganization), hit power,
    pursuit, anchor to come.
  - 10 Coverage: man coverage and route squeeze Locked; the rest to come. · 11 Kicking: Audit pending.
- **Part 2: Hidden traits (1–20).** Audit pending.
- **Part 3: Personality (11 traits, 1–20).** Leadership and motor Locked 2026-12-07; the rest Audit pending.
- **Part 4: Tendencies (1–20).** Audit pending.
- **Part 5: Position proficiency, role grades and the overall.** Audit pending (the role weight review, below).
- **Part 6: Development profile (hidden).** Audit pending.
- **Part 7: Preferences.** Audit pending. · **Part 8: Staff job ratings.** Audit pending. · **Part 9: Job traits and
  leanings.** Audit pending.
- **Part 10: Derived labels.** · **Part 11: Mood and team measures.** Audit pending.
- **Part 12: Person generation.** The body and physical rolls, the mental roll, the leadership roll and the arm
  strength roll Locked; the rest under "Still to add".
- **Reviews at the end of #184** and **Known gaps** (bottom of this file).

## Rules for everything in this bible
- **Every person carries everything** (#163, Rob 2026-12-03): every rating, hidden trait, personality trait and
  tendency, coaches and other staff included. A job only decides which ones are *read*. Nothing is limited to a
  position; position lists only sort the page and weight the overall.
- **Everything is read, or it's cut** (02 2a rule; #89 Q1): by the sim on the field or by one named management
  system. Each entry names its reader.
- **One owner per effect** (#89): a moment on the field is decided by one rating; two ratings don't share a job.
- **Ratings are how well; tendencies are what he chooses** (#74). A tendency never adds quality.
- **Motor is not ability:** effort (motor, a personality trait since 2026-12-07) stays out of role grades and overalls (#92). Hidden traits stay out of the overall too
  (#91).
- **Extreme mismatches dominate:** an elite rating against a poor one should usually win, clearly.
- **No absolute rules on the field:** every effect is a tendency (usually, works badly), never "never" or "always".
- **The sim reads true ratings.** Fog, words and grades are management's knowledge layer and never reach the sim.
- **There is always a chance** (Rob 2026-12-09, the squeeze sweep): no rating-driven chance is held between hard
  limits, and none reaches 0% or 100%. Curves approach the ends without touching them (a 99 against a 30 is very
  likely, never certain). Each clamp is converted when its entry is reviewed (proposals/rating-squeeze-sweep-2026-12-09.md, B4).
- **Every person plays on his own card** (Rob 2026-12-09, sweep B2): no flat stand-ins (a blitzer's 60s, a back's
  55s, a kicker's fixed body, the QB's carrier defaults); every read uses the player's own ratings.
- **In-game boosts stop at 99** (Rob 2026-12-09, sweep B1): clutch and momentum raise a rating no higher than 99;
  a 99 gains nothing from them. Kept as is.
- **Timings carry the fraction** (Rob 2026-12-09, sweep B3): a timing set in ticks rounds at random (5.4 ticks: 5
  ticks 60% of the time, 6 ticks 40%), one roll when it's set, so every rating point counts; tick minimums become
  curves.
- **Tags** (Rob 2026-12-09; renamed and widened 2026-12-10): every number carries two tags in the fixed format of
  [bibles-index.md](bibles-index.md), "The tags": a number tag (Tunable, Calibration metric, Design target, Fixed,
  Scale, Derived, Slider, Placeholder) and a visibility tag (Shown, Fogged, Hidden), written in square brackets so a
  script can read them. "Tuning value" is now Tunable; "calibration target" is now Calibration metric where a
  published source checks it and Design target where it's our own aim (the band tables against a 75 opponent).
  Changing a Calibration metric or Design target changes the ruling. In a Locked entry an untagged number is a
  Tunable; visibility tags take the index's defaults until each entry's review writes them in.
- **The general rules for every bible** are in [bibles-index.md](bibles-index.md); the rules here are the Person
  Bible's own and repeat the general ones where they started here.

## Scales
| Kind | Scale | Shown as |
|---|---|---|
| Visible ratings | 0–99 (stored as decimals) | numbers for your own players (bands and letters under fog, #25, 02 F1) |
| Body | measured (inches, pounds) | exact per measurement; measurements vary by workout (02 F2) |
| Hidden traits | 1–20 | scout notes only, never numbers (#27) |
| Personality | 1–20 | personality archetype + notes (02 F8) |
| Tendencies | 1–20, 10 = neither end (#74 A1); the sim converts at its boundary | words on a two-ended scale; others' as fogged notes |
| Position proficiency | 1–100 per position | number (fogged) |
| Scheme proficiency | 1–20 per scheme | words (Unfamiliar … Expert); your own staff as numbers |
| Development profile | 0–99 potentials, ages, dials | never numbers; overall potential as a band, the development label |
| Preferences | importance 1–20 (+ a direction) | words: None · Low · Some · Strong · Very strong |
| Staff job ratings | 1–20 | numbers for your own staff; fogged for others |
| Job traits | 0–2 (coach traits), 1–2 (scout biases); scales 1–20 | trait names; scales as words or labels |
| Mood and team measures | mostly 0–100 or −100 to +100 inside | words and arrows, never numbers |

## Fields each entry carries
| Field | What it says |
|---|---|
| Key | the data key (data/players/ratings.json) |
| Definition | what it means, in Rob's words, with the dated source |
| Moved by | what changes it: development column, chemistry, buy-in, morale, energy, injuries (#89 Part D) |
| Management reads | file:line where management reads it (filled by #184) |
| Sim reads | file:line where the on-field sim reads it, and what it decides (filled by #184) |
| Audit | #184 verdict (matches, partly, not implemented, different) and Rob's decision |

**Every entry is marked Audit: pending** (Rob 2026-12-05) until #184 checks it. Until then its Management reads and Sim
reads are Not set, and an entry shows only Key, Definition and Status.

---

# Part 1: Visible ratings (0–99)

79 ratings on the card (sim/include/footballsim/card.h, generated from ratings.json), plus three shown as one number
made of others: **juke** (its five parts), **pass block** and **run block** (display only).

**Growth columns** (progression.md §1, 00 §5): size, strength and power and speed and movement have **hard**
potentials; technical and mental have **soft** potentials (+3 at steep cost). (Leadership and hustle, which sat outside, are
personality traits since 2026-12-07: leadership and motor.)

## 1. Body (measured facts)
Audited 2026-12-05 (#184), code on main. Body values are stored in management (mgmt/include/footballmgmt/player.h:149)
and are not on the sim's rating card. **All four ruled and Locked 2026-12-06** (height, weight, arm length, hand size); **throwing hand** added and Locked
2026-12-08.

- **Height** (`body.heightIn`). **Locked 2026-12-06** (Rob, #184 ruling; replaces 02 2a's 2026-11-16 line).
  - **Definition.** His standing height in inches. It sets how high his body stands: the base his reach builds on
    (arm length adds to it, his jump adds to that), how big a target he is, and how well he sees over the line
    and is seen past it. It never changes.
  - **Who carries it.** Everyone. Staff heights are shown on their pages; nothing in play reads them (shown, no
    effect).
  - **Standard.** Whole inches; shown in feet and inches next to inches, e.g. 6'3" (75 in).
  - **Creation.** Rolled by Part 12's **height roll** (each position's curve and limits, staff included). Height sets
    the centre of his weight roll (+6 lb an inch) and his arm length roll (+0.45 in an inch), both against his
    position's average.
  - **Rating links at creation.** Change of direction −1 for each inch over his position's average (under: +1). No
    other link: quickness and acceleration come through weight only.
  - **Derived sizes** (calculations, not measures or rolls):
    - **Shoulder height** = 0.82 × height.
    - **Standing reach** = shoulder height + arm length (a 6'3" man with 32½ in arms: about 7'10", 2.39 m).
    - **Top reach** = standing reach + his jump (the jumping rating, Part 1 §2).
    - **QB release point** = shoulder height + 0.8 × arm length (each inch of QB height raises it about 3 cm, with
      the longer arms that come with height).
  - **On the field: reach.** Top reach is read wherever the ball is played in the air: high throws, contested
    catches, breakups, interceptions, batted balls at the line, kick blocks. A tall receiver against a short corner on
    a high ball usually wins clearly.
  - **On the field: batted balls at the line** (the swat calculation; the Pass Rush and Protection and Passing and
    Catching Bibles point here):
    - **In the lane** (geometry at the throw): a rusher on his feet, between the QB and the target, about 1–8 m out
      from the release, with the ball's path passing within his arm's reach to the side. His arm length sets the
      lane's width. Only a rusher in the lane can bat the ball.
    - **Hands up:** every rusher rushes until he gets his hands up. The situation sets the lean: stalled on his block
      or too far to get home, he usually goes up ("if you can't get there, get your hands up"); with a clean path he
      usually keeps rushing. His **trigger** (was anticipation) sets how early and how reliably he reads the wind-up; a quicker QB
      release gives him less time. Going up **costs him rush** for that moment: if the QB pumps, holds or steps up, he
      is slower to the sack (the size of the cost likely needs tuning, Rob 2026-12-06). Tendencies, not rules.
    - **The gap** = his top reach − the ball's height at his spot (the ball is still rising: about 0.35 m by 3 m out
      on a normal throw, so the closest rushers are the most dangerous).
    - **The chance**, square in the lane with his hands up, is an S-curve on the gap: near 0 with the ball well over
      his hands, 25% at a 12 cm gap, near 50% at most. Off to his side, a blocker still on him and late hands cut it
      down. Tuned so a 6'3" QB against an average 6'4" line gets the NFL norm (about 1.5–2% of throws, published
      figures). Placeholder numbers.
    - **Steepness** (Rob 2026-12-06: kept). League-wide batted rate per throw, a QB against a whole line that height:

      | QB | vs 6'1" line | vs 6'4" line | vs 6'7" line |
      |---|---|---|---|
      | 6'0" | 1.6% | 3.0% | 3.4% |
      | 6'2" | 0.8% | 2.3% | 3.2% |
      | 6'3" | 0.4% | 1.75% | 3.1% |
      | 6'4" | 0.3% | 1.2% | 2.8% |
      | 6'6" | 0.1% | 0.5% | 1.9% |

      Short QB against a tall line: about twice the norm; tall QB against a short line: almost never.
  - **Tendencies.** Height pushes no tendency.
  - **Scouting.** His true height is exact. The combine, pro day and private workouts each report it with a small
    wobble (about ±¼ in); your own players are exact. The scouts' size bias reads height and weight together. Scout
    searches can filter by height.
  - **Value.** Not in role grades or the overall directly: it counts through the ratings it shapes and his play.
  - **Display.** Feet and inches next to inches; commentary size words are kept.
  - **3D and player control.** One engine at every level of involvement (Topic 7, 7.1–7.2): the sim decides every
    outcome, including when you control a player (your inputs go into the sim, the sim works out the reach). Unreal
    scales each model by his height so what you see matches what the sim knows.
  - **Open:**
    - Tackle and guard/center **weight and arm curves** (the OL split, Part 12): settled in the weight and arm length
      entries.
    - **Code fixes** (collected in proposals/184-code-changes.md, sent in one update on Rob's word):
      - *Management:* the per-position height limits and staff roll (Part 12); split OL into tackle and guard/center
        body groups; drop height's links to jumping, press and catch in traffic (keep change of direction);
        drop height from goes over the middle seeding; the scouts' size bias reads height too; the ±¼ in workout
        wobble (check the scouting code first); heights in feet and inches; staff heights shown.
      - *Sim:* send height and arm length; reach and release point from them (shoulder = 0.82 × height) in every
        air-ball contest; the lane check with arm length setting its width; the hands-up decision (situation lean,
        trigger timing, rush cost); the S-curve batted chance on the gap; rename the key `jumping_reach` to
        `jumping`.
      - *Unreal:* scale each model by his height (today every player is drawn ×1.1).
- **Weight** (`body.weightLb`). **Locked 2026-12-06** (Rob, #184 ruling; replaces 02 2a's 2026-11-16 line; #128's
  weight goals kept).
  - **Definition.** His body weight in pounds. On the field it is his **mass**: how much push it takes to move him and
    how much momentum he carries when he is moving. Its cost to speed lives in his ratings (rating links) and its
    payoff in contact lives in the physics, so it never counts twice.
  - **Who carries it.** Everyone. Staff weights are shown on their pages; nothing in play reads them (shown, no
    effect).
  - **Standard.** Whole pounds, shown in pounds.
  - **Creation.** Rolled by Part 12's **weight roll**: the centre is his group's average + 6 lb for each inch of
    height over his group's height average; his own roll on top (with the tails), clamped to the group's limits. Short
    and heavy or tall and light happen, less often than the usual pairing (a guard 2 in under average: about 1 in 8
    still over the group's average weight, about 1 in 110 at 15 lb over it). Under-25s also carry a hidden **settled
    weight**: where his body is heading.
  - **Rating links at creation** (each moves only the centre of that rating's roll; the rating's own roll sits on
    top), per 10 lb over his group's average: speed −1.5, acceleration −1, quickness −1.5, change of direction −1.5,
    strength +3, hit power +2, leg drive +2, anchor +1.5, run block power +1.5, pass block power +1.5 (under: the
    reverse).
  - **How it moves.** Only through the offseason plan's weight goals (#128): Put on or Cut weight, ±3 / 6 / 9 lb. Per
    3 lb gained about +1.5 strength, +1 anchor (linemen) or leg drive (carriers), −1 speed, −1 quickness; the reverse for
    a loss. Settled weight only makes a goal easier in its direction (a young player filling out gains more easily).
    With no goal his weight doesn't move; it is fixed from camp to the end of the season and never goes past his
    group's limits.
  - **On the field.** Weight is his mass and nothing more. The push and the resist belong to the ratings that own
    each moment, strength making all of them work better (each one's size is ruled in its own entry):

    | Moment | Push | Resist |
    |---|---|---|
    | Run block | run block power | anchor (one blocker) · double teams (two) |
    | Pass block | pass block power (the punch) | anchor · double teams |
    | Power rush | power rush | anchor |
    | Carrier at the pile | leg drive | the tacklers' push and mass |
    | Big hit | hit power | balance (staying up) |

    Weight enters each the same way: a heavier man takes more push to move, and a heavier man at speed carries more
    momentum (the collision shares momentum by mass). A runner's own drive grows with his weight, so weight doesn't
    slow him in the physics (his ratings carry that). Mismatches usually win clearly: a 310 lb lineman square on a
    200 lb safety (more strength from his position, more mass, more momentum). Push comes from strength, not weight
    (Rob 2026-12-06: the position strength averages keep linemen ahead).
  - **Tendencies.** Pushes **seeks contact** only: +1 for every 10 lb over his group's average (−1 under), against
    Part 12's averages; part of the lean, capped with the others at ±5.
  - **Scouting.** His true weight is exact. Weigh-ins at the combine, pro day and private workouts wobble about ±2 lb;
    your own players are exact. Settled weight shows only as scout lines ("Body still filling out", "Needs to drop
    weight to keep his speed"). The scouts' size bias reads height and weight together.
  - **Value.** Not in role grades or the overall directly.
  - **Display.** Pounds; commentary size words are kept. Unreal picks the hit animation by the mass ratio and draws
    his build by his weight (presentation only; the sim decides).
  - **Linked:** out of shape at camp (#32) reads a badly missed Cut weight goal. **Weight clauses are dropped** (Rob
    2026-12-06; out of 03 B8). The bench press (#57, from strength and weight) is ruled in the strength entry.
  - **Open:** the size of each push and resist (their own entries). Code changes: proposals/184-code-changes.md.
- **Arm length** (`body.armIn`). **Locked 2026-12-06** (Rob, #184 ruling; replaces 02 2a's 2026-11-16 line).
  - **Definition.** His arm length in inches, shoulder to fingertip (as the combine measures it). A body fact: how far
    he reaches out from his body, and with height, how far up. It never changes.
  - **Who carries it.** Everyone. Staff arm lengths are shown on their pages; nothing in play reads them (shown, no
    effect).
  - **Standard.** Inches to the nearest ⅛, shown like the combine (33⅜").
  - **Creation.** Rolled by Part 12's **arm roll**: centre = his group's average + 0.45 in for each inch of height
    over his group's height average; his own roll on top, clamped to the group's limits.
  - **Rating links at creation** (move only the centre of the rating's roll), per inch over his group's average
    (under: the reverse): **press +2 per half inch** (+4 an inch; Rob 2026-12-09; [Tunable]). Nothing else: blocking, block shedding and
    pass rushing come from their own ratings alone, never arm length (was none, 2026-12-06: arms act on the field
    directly, so other links would count twice).
  - **Derived sizes** (ruled with height): standing reach = 0.82 × height + arm length; QB release point = 0.82 ×
    height + 0.8 × arm length; his arm length sets the width of the batted-ball lane.
  - **On the field.** His reach outward: the distance at which he can act on a man or the ball. Each inch over the
    average adds about an inch of reach, where reach is plain geometry:
    - **Catching:** how far from his body he can catch the ball.
    - **Tackling:** how far out he can get a hand on the carrier.
    - **Breakups:** reaching in at the catch point.
    - **Batted balls:** the lane's width (height entry).
    - **Stiff arm:** how far out his shove reaches (stiff arm entry, 2026-12-08).
    - **The stretch for the line** (Rob 2026-12-09): how far a carrier going down reaches the ball out for the goal
      line or the line to gain (today up to 0.5 m for everyone, rulebook 18). To define: Ball Carrying and Tackling.
    - **Kick blocks** (Rob 2026-12-09): getting a hand into a field goal's or punt's path, the batted-ball lane's
      special-teams twin. To define: Special Teams.
    - **QB release point** (Rob 2026-12-09, named here as an arm effect; the formula is in Derived sizes): the QB's
      side of the batted-ball lane.
    - Already inside the list above (Rob 2026-12-09): **the dive's hands** are tackling (how far past his head a diver
      grabs); **diving and high-point catches** are catching, with jumping reach adding height.
    - **Not arm length** (Rob 2026-12-09): **going for the ball** (a punch at a held carrier's ball, a strip sack's
      chop) is excluded; **loose balls** are mostly luck, not reach.
    - Where the sim gets it: Sim Bridge (management sends height and arm length; today only weight).
      Player capsules (proposals/player-capsules.md) stub it: today's reaches become the average arm's.
    Length helps; it never wins on its own. **Blocking engagements are not changed by arm length** (Rob 2026-12-06:
    "first hands" dropped; every block engages at the same distance). **No size advantage in blocking** (Rob 2026-12-09):
    height, arm length and body width never change when a block engages or who wins it; a 6'2" 99 block shedder is
    still good against a 6'7" 80 blocker. Weight's mass at contact stays (strength entry): mass is obvious and causal,
    arm length and height only correlated. **Nor is the jam** (Rob 2026-12-09:
    press dropped from this list; the jam is the release contest alone, hands at the same distance for everyone, like
    blocks; hand fighting follows the same rule). **Not reach either** (Rob 2026-12-09): going for the ball (the punch on a
    held carrier, the strip-sack chop) and loose-ball recoveries. The stretch for the line and blocking kicks are being
    added to their bibles as future work.
  - **Tendencies.** Pushes none.
  - **Scouting.** His true arm length is exact. Combine and pro day measurements wobble about ±⅛ in; your own players
    are exact. The scout line "Long and physical" (long arms and strong) is kept.
  - **Value.** Not in role grades or the overall directly.
  - **Display.** Inches to ⅛. The bench press (#57: long arms cost reps) is ruled in the strength entry. **Unreal
    draws his arms in proportion to his arm length** (Rob 2026-12-06; presentation, the sim decides).
  - Code changes: proposals/184-code-changes.md.
- **Hand size** (`body.handIn`). **Locked 2026-12-06** (Rob, #184 ruling; replaces 02 2a's 2026-11-16 line: no grip
  effect in play).
  - **Definition.** His hand span in inches: thumb tip to little-finger tip, hand spread, as the combine measures it.
    A measured fact that shapes two ratings at creation and does nothing on the field. It never changes.
  - **Who carries it.** Everyone. Staff hand sizes are shown on their pages (shown, no effect).
  - **Standard.** Inches to the nearest ⅛.
  - **Creation.** Rolled by Part 12's **hand roll** (a small pull from height, his own roll, the group's limits).
  - **Rating links at creation** (move only the centre of the rating's roll), per inch over his group's average
    (under: the reverse): **ball security +2, catching +1** (Rob 2026-12-06). Small on purpose: the rating's own
    roll dwarfs it.
  - **On the field: none** (Rob 2026-12-06). No grip or weather effect; the sim never reads it.
  - **Tendencies.** Pushes none.
  - **Scouting.** His true hand size is exact. The combine and pro day measure it with a wobble of about ±⅛ in; your
    own players are exact. At the extremes the scouts note it as flavour (Rob 2026-12-06): **"Big hands"** at ¾ in or
    more over his group's average, **"Small hands"** at ¾ in or more under (about 1 player in 30 each way).
  - **Value.** Not in role grades or the overall directly.
  - **Display.** Nearest ⅛ in, on the player page and in combine results. Unreal draws his hands in proportion
    (presentation).
  - Code changes: proposals/184-code-changes.md.
- **Throwing hand** (`body.throws`, new). **Locked 2026-12-08** (Rob, #184 ruling, from throw on the run).
  - **Definition.** The hand he throws with: right or left. A fact; it never changes.
  - **Who carries it.** Everyone. Staff too (shown, no effect).
  - **Creation.** Rolled at creation: about 1 in 10 left-handed (placeholder; the rate among QBs checked when tuning).
  - **On the field.** **Throwing across his body:** moving toward his off-hand side as he throws costs ×1.2 on the
    miss (throw on the run). **His blind side** is his back side when he sets to throw (a righty's left, a lefty's
    right): the rusher he's likeliest not to feel (pocket presence), and the side the protection guards (Pass Rush
    and Protection Bible).
  - **Scouting.** Plain fact, exact.
  - **Value.** Not in role grades or the overall.
  - **Display.** "Throws: R / L". Unreal mirrors his throwing motion for a lefty.
  - Code changes: proposals/184-code-changes.md.

## 2. Physical
- **Speed** (`speed`). **Locked 2026-12-06** (Rob, #184 ruling; replaces #57's speed scale and ranges).
  - **Definition.** His top speed: how fast he runs flat out in a straight line once he is up to speed. Not the burst
    to get there (acceleration), not feet or cuts (quickness, change of direction).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99 on one straight scale tied to the 40-yard dash: **0.0195 s a point, 99 = 4.22**. So 95 = 4.30,
    86 = 4.47, 76 = 4.67, 66 = 4.86, 56 = 5.06, 46 = 5.25. A point is the same speed everywhere on the scale (Rob
    2026-12-06 chose this over stretching only the top).
  - **Creation.** Rolled by Part 12's **speed roll**: each position's bell curve around its typical, with elite = the
    best 2.5% and about 1 in 1,000 past the ceiling. The table was checked against combine 40s since 2003 (Rob
    2026-12-06). Weight moves the centre (−1.5 per 10 lb over his group's average); talent lifts it lightly. Checks:
    about 1–2 runs under 4.30 at the combine a year; a 4.22 about once a decade.
  - **How it moves.** Speed is the first to peak and the first to decline (the physical development dial, Part 6).
    Weight goals move it (−1 per 3 lb gained, the weight entry).
  - **On the field.** His top speed in metres per second, from his 40 time on one scale for everyone: skill players,
    linemen and QBs alike (placeholders: 4.22 ≈ 10.0 m/s, 4.67 ≈ 9.1, 5.25 ≈ 7.8). He reaches it through his
    acceleration. Read whenever he runs: routes, pursuit, returns, coverage downfield, kick coverage, scrambles.
    In-game fatigue and in-game injuries lower it.
  - **One owner.** Speed decides top speed and nothing else. Where the sim uses speed as a stand-in today it moves to
    the owner: the pass rusher's edge → speed rush; the coverage quality read → the coverage ratings; a runner's drive
    off the line → acceleration. The AI's choice of who plays (gunners, kick coverage, depth) may still read speed.
  - **Tendencies.** Pushes **scramble** and **bounce** only (drop seeks contact and shoots gaps).
  - **Scouting.** The combine and pro day report a 40 time from the scale with a ±0.03 s wobble; your own players are
    exact. Scout lines (Rob 2026-12-07: worded differently for each movement rating): **"Solid speed"** at 3–5 over his position's typical, **"Runs well"** at 6+ over
    it, **"Rare top-end speed"** at or past his position's elite, **"A step slow"** at 3–5 under his position's typical, **"Lacks long speed"** at 6+ under
    his position's typical (replaces "Pure speed", which read as having nothing else). Scouts with a speed bias overrate fast players.
  - **Value.** Counts in each role's grade by that role's weight (a boundary receiver heavily, a guard little).
  - **Display.** A number plus his 40 time. Unreal draws the speed the sim gives him.
  - Code changes: proposals/184-code-changes.md.
- **Acceleration** (`acceleration`). **Locked 2026-12-06** (Rob, #184 ruling; replaces #57's acceleration scale and
  ranges and rulebook 39's against-his-position scale).
  - **Definition.** His burst: how fast he gets to top speed, from a standstill and again after every cut, catch,
    break or change of course. Not the defender's first step at the snap (get-off), not top speed (speed). On
    offense it is every player's start, linemen in their blocks aside (their footwork).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99 on one straight scale tied to the **10-yard split**: **0.01 s a point, 99 = 1.40** (the best
    split on record). So 1.46 = 93, 1.53 = 86, 1.60 = 79, 1.70 = 69, 1.77 = 62. **Absolute** (Rob 2026-12-06): the
    same rating is the same burst at every position.
  - **Creation.** Rolled by Part 12's **acceleration roll** (typical, elite = best 2.5%, ceiling; checked against
    docs/research/measurables-by-position.md). Weight moves the centre (−1 per 10 lb over his group's average);
    talent lifts it lightly.
  - **How it moves.** Peaks early and declines early with speed (the physical development dial, Part 6; the guardrail
    stays: a 99 rookie still reads 97+ at 26). Knee and ankle injuries hit it (health.json). Practice trains it.
    Weight goals move it.
  - **On the field.** Running free, it is his push the way he is going: his 10 yards from a stand match his split. Read
    whenever he gets going: off the line, out of breaks, after the catch, the first steps of pursuit, after a juke.
    **It alone sets how fast he reaches his top speed** (the push off the mark no longer comes from speed). In a block
    it doesn't count (strength does); a rusher's first step at the snap stays get-off. Fatigue lowers it as it lowers
    speed.
  - **One owner, one scale.** Burst and nothing else. One scale for every player: no position's acceleration is
    squeezed (the line-play pull toward 75 above 75 no longer touches it, nor speed).
  - **Tendencies.** Pushes none.
  - **Scouting.** The combine and pro day report a 10-yard split with a ±0.02 s wobble; your own players are exact.
    Scout lines: **"Decent burst"** at 3–5 over his position's typical, **"Gets up to speed in a hurry"** at
    6+ over it, **"Explosive burst"** at or past
    his position's elite, **"A beat slow to get going"** at 3–5 under his position's typical, **"Slow to build up speed"** at 6+ under his position's typical.
    The broad jump (made from acceleration and jumping, #57) is ruled with jumping.
  - **Value.** Counts in each role's grade by that role's weight (HB, Gadget, Rush specialist heaviest).
  - **Display.** A number plus his 10-yard split. Unreal draws what the sim gives him.
  - Code changes: proposals/184-code-changes.md.
- **Quickness** (`quickness`; **renamed from agility**, Rob 2026-12-06, so the name says what it does). **Locked
  2026-12-07** (Rob, #184 ruling; replaces #57's agility scale and ranges and rulebook 39's against-his-position
  scale).
  - **Definition.** Quick feet in tight spaces at low speed: a jump cut in a crowded hole, a stutter at the line,
    mirroring a release, a side step in the pocket, a DT's lateral step. Not burst (acceleration), not cuts or stops
    at speed (change of direction). A twitchy slot receiver or scatback: elite quickness, average change of
    direction (he throttles down to cut in the open field).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99 on one straight scale tied to the **short shuttle** (5-10-5): **0.02 s a point, 99 = 3.81**
    (the best official run since 2006). So 4.01 = 89, 4.21 = 79, 4.41 = 69, 4.61 = 59. Absolute: the same rating
    is the same feet at every position. (#57 had the 3-cone here; swapped, Rob 2026-12-06: the shuttle is
    short-area quickness, the 3-cone is change of direction.)
  - **Creation.** Rolled by Part 12's **quickness roll**. Weight moves the centre (−1.5 per 10 lb over his group's
    average); talent lifts it lightly.
  - **How it moves.** The physical development dial (Part 6). Ankle and knee injuries hit it (health.json). Practice
    trains it. Weight goals move it.
  - **On the field.** Running free, his push sideways or braking at low speed: it owns that push up to 40% of his top
    speed and blends into change of direction by 85%. In a block it doesn't count (strength and footwork do).
    Fatigue lowers it.
  - **One owner, one scale.** Quick feet and nothing else. The sim's blend of half his quickness into his jump cut is
    dropped (it counted twice: the jump cut rating owns the move, and quickness already gives him the bigger side
    step in the physics). One scale for every player, no squeeze.
  - **Tendencies.** Pushes none.
  - **Scouting.** The combine and pro day report a short shuttle with a ±0.04 s wobble; your own players are exact.
    Scout lines: **"Decent feet in tight spaces"** at 3–5 over his position's typical, **"Sudden feet"** at 6+
    over it, **"Elite feet in tight spaces"** at or past his
    position's elite, **"Feet a beat slow in tight spaces"** at 3–5 under his position's typical, **"Heavy-footed"** at 6+ under his position's typical.
  - **Value.** Counts in each role's grade by that role's weight (Slot, Nickel, HB, Gadget heaviest).
  - **Display.** A number plus his shuttle time. Unreal draws what the sim gives him.
  - Code changes: proposals/184-code-changes.md.
- **Change of direction** (`change_of_direction`). **Locked 2026-12-07** (Rob, #184 ruling; replaces #57's change of
  direction scale and ranges and rulebook 39's against-his-position scale).
  - **Definition.** **Redirecting at speed:** cutting, stopping and reversing on the run; then acceleration rebuilds
    his speed. It comes from body control at speed (low centre of gravity, strong legs, hips that sink into a plant),
    not long strides: the long-striding straight-line runner is usually poor at it. The name stays (Rob 2026-12-06;
    quickness beside it makes the pair clear).
    - **Examples** (each a cut or stop at full speed): a back's cutback against a pursuit angle; a returner planting
      to change lanes; a receiver after the catch cutting away from a chaser; a safety stopping on a crosser and
      driving back on the ball; a pursuer re-angling when the carrier cuts; a scrambling QB stopping and reversing
      field.
    - **Two backs, same speed and acceleration.** Quickness 92 / change of direction 70 jump-cuts past the filling
      linebacker in a crowded hole, but must throttle down to cut in the open field, so the safety's angle holds.
      Quickness 70 / change of direction 92 stutters in the hole and takes the hit, but at the second level plants
      on the safety's angle at full speed, cuts back keeping most of his speed, and the angle misses.
    - **Not change of direction:** the route break (route running owns it; change of direction is the body under
      it), the hip turn to run (flip hips), the burst out of the cut (acceleration), feet in tight spaces
      (quickness).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99 on one straight scale tied to the **3-cone**: **3 points per 0.1 s, 99 = 6.42** (the official
    record; a disputed 6.28 is left out). So 6.72 = 90, 7.02 = 81, 7.32 = 72, 7.62 = 63. Absolute. (#57 had the
    shuttle here; swapped, Rob 2026-12-06.)
  - **Creation.** Rolled by Part 12's **change of direction roll**. Height moves the centre (−1 an inch over his
    group's average, the height entry), weight too (−1.5 per 10 lb); talent lifts it lightly.
  - **How it moves.** The physical development dial (Part 6). Knee and ankle injuries hit it (health.json). Practice
    trains it. Weight goals move it.
  - **On the field.** Running free, his push sideways or braking at speed: it owns that push from 85% of his top
    speed and blends with quickness from 40%. High: a sharp cut or quick stop that keeps his speed. Low: a rounded
    cut, a drift, a slowdown. In a block it doesn't count. Fatigue lowers it.
  - **One owner, one scale.** Redirecting at speed and nothing else. One scale for every player, no squeeze. (The
    sim's turn speed from the route rating, a body property on a technique rating, goes to the routes entry.)
  - **Tendencies.** Pushes none.
  - **Scouting.** The combine and pro day report a 3-cone time with a ±0.05 s wobble; your own players are exact.
    Scout lines: **"Can redirect at speed"** at 3–5 over his position's typical, **"Changes direction well at
    speed"** at 6+ over it, **"Stops and cuts at full
    speed without losing a step"** at or past his position's elite, **"Loses a step when he redirects"** at 3–5 under his position's typical, **"Struggles to redirect at speed"** at 6+ under
    his position's typical.
  - **Value.** Counts in each role's grade by that role's weight (HB, Nickel, Slot heaviest).
  - **Display.** A number plus his 3-cone time. Unreal draws what the sim gives him.
  - Code changes: proposals/184-code-changes.md.
- **Balance** (`balance`). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** Staying on his feet through contact: a hit, a shove, a grip, a cut block, a bump mid-route. Not
    tearing free of a grip (break tackle), not pushing the pile (leg drive), not resisting a blocker's push (anchor).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99, no drill (read from tape). It sets how much force it takes to knock him off balance: 99
    almost never goes down to one man, 75 is the league norm, 50 goes down to glancing contact.
  - **Creation.** Rolled by Part 12's **balance roll** (#57's no-drill method). No weight or height link (weight
    already acts as mass); talent lifts it lightly.
  - **How it moves.** With the speed group in the data (peaks and declines early). ACL and ankle injuries hit it.
    Practice trains it.
  - **On the field.**
    - **Every body's base** comes from his balance (Rob 2026-12-07; today only linemen's): a corner jammed at the
      line, a receiver bumped mid-route, a defender stiff-armed, a QB shoved in the pocket, a lineman in a block.
      **The rating's swing is wider than a typical weight gap** (Rob 2026-12-07): a 99-balance linebacker stays up
      better than a 50-balance guard; at even balance the heavier man stays up better (his grip is traction × his
      weight).
    - **The ball carrier:** the jolt of a big hit (against hit power); **staying up while he's held or hit** (the
      tackle rolls read balance; tearing free is break tackle's, Rob 2026-12-07); and **falling forward**, as a pair
      with leg drive (Rob 2026-12-07, option a): leg drive pushes the pile, balance turns the pile's movement into a
      forward fall instead of being spun down.
    - **The QB sneak** uses his own balance (today a fixed 80).
    - Fatigue lowers it.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; scouts read it from tape. Scout lines: **"Stays up through glancing contact"** at 3–5
    over his position's typical, **"Keeps his feet through contact"** at 6+ over it, **"Almost never goes down on
    first contact"** at or past his position's elite, **"Goes down a little easily"** at 3–5 under his position's
    typical, **"Goes down on first contact"** at 6+ under it.
  - **Value.** Counts in each role's grade by that role's weight (HB, goal-line back, the linemen).
  - **Display.** A number. Unreal draws stumbles and falls as the sim decides.
  - Code changes: proposals/184-code-changes.md.
- **Strength** (`strength`). **Locked 2026-12-07** (Rob, #184 ruling; replaces #57's no-drill strength ranges).
  - **Definition.** Raw power: the force behind his push and his grip whenever he is in contact (blocks, taking on
    blocks, hand fights, the pile, shoves). Running free the push is acceleration's. Strength never wins a moment
    alone: the moment's own rating decides how well the force is used (the push and resist table in the weight
    entry: run and pass block power, anchor, power rush, leg drive, hit power, double teams). The skill rating is
    the swing, strength the weight of the hammer.
  - **Who carries it.** Everyone, read for everyone in contact. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99, one scale for everyone, **tied to the bench press: 1 point per rep at 225 lb, rating = reps
    + 56** (99 = 43 reps; the 49-rep record is the freak past the ceiling). Bench-based (Rob 2026-12-07): the
    real gap between positions is about 11 reps from a typical corner to a typical lineman, so corners sit about 11
    points under linemen, not 30. The same number is the same power for a guard or a safety.
  - **Creation.** Rolled by Part 12's **strength roll** (rounds 1–3 typical, combine elite, ceilings beside the best
    bench on record). Weight moves the centre (+3 per 10 lb over his group's average); talent lifts it lightly.
  - **How it moves.** The size column: it builds and lasts longer than speed (hard potential). Weight goals move it
    (+1.5 per 3 lb). The strength coach and the weight room train it. Shoulder and chest injuries hit it.
  - **On the field.**
    - **Every body's push and grip in contact** come from his strength, skill players included (today only
      linemen's; the stand-ins go: −15 for linebackers and safeties taking on blocks, the back's pickup formula,
      a lineman's tackle using strength as hit power: he uses his own hit power).
    - **Strength scales the moment's rating, never adds on its own** (Rob 2026-12-07): two guards with run block
      power 80, the 95-strength one moves the DT further than the 70; a 99-strength guard with 50 run block power
      gets bad leverage and loses to a good anchor. How much each moment's rating and strength decide is ruled in
      that rating's entry.
    - **Engagements are physics** (Rob 2026-12-07): first the collision (each man's mass × closing speed; the man
      who brings more momentum stuns the other, the shock draining balance), then the push (each side's rating
      scaled by strength, against mass and grip). So a strong 270 lb edge with a good anchor holds against a 310 lb
      tackle (equal push and brace: nobody moves); a guard climbing to the second level beats a standing
      linebacker clean (momentum, then a smaller man off balance); a 250 lb linebacker filling downhill stops the
      guard in the hole, and a 225 lb one wins the hit less often and is washed out more (less momentum, grip,
      balance and strength).
    - **Mass and grip** do the rest (weight is mass): the same push moves a lighter man further; a man's grip on
      the ground is traction × his weight; heavier men are harder to unbalance.
    - **One scale, no squeeze:** the line-play pull toward 75 no longer touches strength.
    - Fatigue lowers it.
  - **Tendencies.** Pushes none.
  - **Scouting.** The **bench press** (combine and pro day): about his strength − 56 reps, about a rep fewer per inch
    of arm over his group's average (#57), ±1 rep wobble; your own players exact. Scout lines: **"Adequate
    strength"** at 3–5 over his position's typical, **"Plays strong"** at 6+ over it, **"Rare raw power"** at or
    past his position's elite, **"Could use more strength"** at 3–5 under his position's typical, **"Lacks
    functional strength"** at 6+ under it.
  - **Value.** Counts in each role's grade by that role's weight (OL, DT, fullback, goal-line back heaviest).
  - **Display.** A number plus his bench reps. Unreal draws what the sim gives him.
  - Code changes: proposals/184-code-changes.md.
- **Jumping** (`jumping`; renamed from jumping reach, Rob 2026-12-06; the data key is still `jumping_reach` until the
  code update). **Locked 2026-12-07** (Rob, #184 ruling; replaces #57's vertical scale and ranges).
  - **Definition.** How high he gets off the ground: his vertical leap. Added to his standing reach (Part 1 §1,
    height) for his **top reach**. A body rating: how high, not when. **Timing the jump** (being at his top as the
    ball arrives) is **ball tracking's**, for receivers and defenders at the catch point (Rob 2026-12-07); a badly
    timed jump reaches only part of his top reach. Swats at the line keep their own timing (trigger, the
    height entry).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99 on one straight scale tied to the **vertical jump: 2 points per inch, 99 = 45 in** (the
    official record; the 45.5 in tight end record is the freak past it). So 42 in = 93, 39 = 87, 36 = 81, 33 = 75,
    30 = 69. Absolute. (#57 had 4 points per inch; at that rate the spread inside a position would be double every
    other rating's.)
  - **Creation.** Rolled by Part 12's **jumping roll**. No height or weight link (height's was dropped in the height
    ruling); talent lifts it lightly.
  - **How it moves.** The speed column (peaks and declines early). Knee injuries hit it hard (ACL, patellar).
    Practice trains it.
  - **On the field.** His jump in inches, added to his standing reach for his top reach. It matters only when the
    ball is above his standing reach: high throws, contested catches, breakups and picks at the catch point, batted
    balls at the line, kick blocks, each decided by geometry (top reach against the ball's height; replaces the flat
    "who jumps higher" multiplier on every contested throw, the batted ball's fixed hand height, and the kick block's
    line average). His own inches, not against his position. **Fatigue lowers it** with the other physical ratings
    (today it is missed); fatigue's size is reviewed at the end of #184 (the stamina review).
  - **One owner.** How high he gets up and nothing else.
  - **Tendencies.** Pushes none.
  - **Scouting.** The vertical at the combine and pro day (±1 in wobble); the **broad jump**, made from acceleration
    and jumping (#57), tuned to the real data (typical corner about 124 in, lineman about 105; ±2 in wobble); your
    own players exact. Scout lines: **"Can jump a little"** at 3–5 over his position's typical, **"Elevates
    well"** at 6+ over it, **"Rare leaping ability"** at or past his position's elite, **"Limited leaper"** at 3–5
    under his position's typical, **"Plays below the rim"** at 6+ under it.
  - **Value.** Counts in each role's grade by that role's weight (outside corner, boundary receiver, flex tight end).
  - **Display.** A number plus his vertical. Unreal draws the jump the sim gives him.
  - Code changes: proposals/184-code-changes.md.
- **Stamina** (`stamina`). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** His in-game engine: how much energy a play costs him, and how fast it comes back between plays
    (the refill joined stamina when recovery was cut, Rob 2026-12-07). Not tiredness from day to day or wear between
    games (healing), not playing through hits and injuries (toughness), not effort (motor).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99, no drill (read from tape and practice). The same snap costs him **×0.65 energy at 99, ×0.82
    at 75, ×1.0 at 50**: a 99 runs about half again as many hard snaps as a 50 before he tires. It also sets his
    **workload capacity** (how much a heavy game slows his refill: about 240 at 99, 180 at 50). **The refill between
    plays ×1.20 at 99, ×1.10 at 75, ×1.0 at 50** (Rob 2026-12-07: a smaller swing than recovery's ×1.40, so the cost
    and the refill together keep about today's gap; tuned in the game tests).
  - **Creation.** Rolled by Part 12's **stamina roll**: today's centres kept, **every ceiling 99** (Rob 2026-12-07),
    so each position's curve is as wide as it needs to reach 99 at 1 in 1,000. Weight moves the centre (−1 per 10 lb
    over his group's average: a heavy man for his position tires faster); talent lifts it lightly.
  - **How it moves.** The size column: builds and lasts longer than speed (hard potential). The strength and
    conditioning programme trains it. Out of shape at camp (#32) costs it for a while.
  - **On the field.** What every play costs him (metres moved, metres at a sprint, seconds in a block or a grip);
    his workload capacity; how big a share a back can take (62% at 75, +1.2 points a stamina point, 35–95%: a
    high-stamina bell cow takes nearly every carry). The coaches rotate tired players out by energy. Stamina itself
    never tires (the engine, not the legs). **What fatigue does to his ratings is the stamina review at the end of
    #184.**
  - **One owner.** The cost, the capacity and the refill in a game; day-to-day refills are healing's; motor stays
    out of it.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape. Scout lines: **"Decent conditioning"** at 3–5 over his position's
    typical, **"Holds up late in games"** at 6+ over it, **"Rare endurance"** at or past his position's elite,
    **"Fades a little late"** at 3–5 under his position's typical, **"Wears down quickly"** at 6+ under it.
  - **Value.** Counts in each role's grade by that role's weight (workhorse back heaviest).
  - **Display.** A number; in a game, energy as words (fresh, good, tired, exhausted).
  - **Fatigue's size is reviewed at the end of #184** (see "Reviews at the end of #184").
  - Code changes: proposals/184-code-changes.md.
- **Toughness** (`toughness`). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** How well his body takes punishment: the wear that hits and contact build up, and how much he
    loses playing through pain or an injury. Not whether he gets hurt (injury proneness), not how fast he heals
    (healing), not his in-game energy (stamina).
  - **Who carries it.** Everyone. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99, no drill (read from tape, practice and the training room). Wear from games and contact
    practice **×0.80 at 99, ×0.90 at 75, ×1.0 at 50**. The dip while playing hurt **×0.50 at 99, ×0.68 at 75, ×0.87
    at 50** (a Moderate hamstring on a 92-speed receiver: a 4.43 40 at 99 toughness, a 4.49 at 50). It is a third of
    his willingness to play hurt, with resilience and competitiveness.
  - **Creation.** Rolled by Part 12's **toughness roll**: today's centres kept, **every ceiling 99**; no body link;
    talent lifts it lightly.
  - **How it moves.** The size column. The weight room and conditioning train it; neck injuries can cost it.
    **Buy-in no longer moves it** (Rob 2026-12-07: buy-in is attitude, toughness is the body; reverses #87 B / #89
    on this point).
  - **On the field.** No in-game read of its own. Management sets the wear, the dip and whether he plays through;
    the sim plays the lowered ratings. Fatigue never lowers it.
  - **One owner.** Wear and the dip; a third of the willingness. The in-game injury chance is injury proneness's
    (toughness taken out of it).
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape and the training room. Scout lines: **"Holds up to contact"** at 3–5 over
    his position's typical, **"Takes a pounding well"** at 6+ over it, **"Shrugs off punishment"** at or past his
    position's elite, **"Feels the hits a little"** at 3–5 under his position's typical, **"Wears down under
    contact"** at 6+ under it.
  - **Value.** Counts in each role's grade by that role's weight (fullback, goal-line back, workhorse back and
    interior linemen heaviest: the men who take contact every snap).
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- ~~**Recovery**~~ (`recovery`). **Cut 2026-12-07** (Rob, #184 ruling; reverses #89 C's split from stamina). It
  copied stamina: real endurance drives both a play's cost and getting your wind back. Its three reads go to their
  owners:
  - **Energy back between plays** → **stamina** (×1.20 at 99 to ×1.0 at 50; see Stamina).
  - **Nightly fatigue cleared** and **weekly wear cleared** → **healing** (hidden; see Healing), so older players,
    whose healing falls with age, clear tiredness and wear more slowly.
  - Staff (strength and conditioning, treatment) and facilities (recovery suite, medical centre) stay as multipliers
    on those refills. Nobody carries the rating; the key comes out of the data. The word "recovery" goes to healing
    (see Healing).
  - Code changes: proposals/184-code-changes.md.

## 3. Mental
- **Trigger** (`trigger`; was anticipation, was awareness; renamed Rob 2026-12-07). **Locked 2026-12-07** (Rob,
  #184 ruling). The scouting word: a "quick trigger" corner, linebacker or QB; a "slow trigger" is the minus.
  - **Definition.** How early he sees the next movement coming after the snap and reacts to it: a receiver's break,
    a rusher's move, a blitzer coming free, the ball in the air, a crosser coming into his zone. For the QB, timing:
    throwing before the break. Not what the play is (reading the offense), not the coverage (reading the defense), not
    before the snap (pre-snap), not how fast his body gets there (the physical ratings).
  - **Who carries it.** Everyone, read for everyone on the field. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99, no drill. **One reaction lag for every "he sees it and moves" read: about 0.03 s at 99,
    0.12 s at 75, 0.25 s at 50, 0.35 s at 30** (Rob 2026-12-07: steep, so a slow reactor really stinks; a 50 is a
    step late on every break). **[Tunable].** Read **once**: the lag is the only trigger read in a
    reaction; what happens after he sees it belongs to the skill (at a man break the plant and drive is his coverage
    footwork against the receiver's route running; on a throw into a zone the break is zone coverage's). Fixed
    delays stay on top (the read steps before the pedal become a fixed time plus the lag). Chance reads (the timed
    blitz, the hinge, the late read, the hot route) keep their own tuned slopes. **The QB** ([Tunable]):
    throws up to 0.30 s before the break at 99; the look-off, 0.2 + 0.6 × trigger; 30% of where a throw is
    placed (Rob 2026-12-02).
  - **Creation.** Part 12's **mental roll** (talent link 0.55 for now; the role weight review at the end of #184 is
    meant to replace the talent link).
  - **How it moves.** The mental column (grows latest, lasts longest). Film study and the install periods train it;
    chemistry (−5 to +3), momentum nudges, a second concussion in three seasons, fatigue (mental), off days
    and rust move it.
  - **On the field.** The reaction lag for every player; the QB's timing reads.
  - **One owner.** Reacting to what he sees (**reading the offense recognizes, reading the defense recognizes, trigger reacts**, Rob 2026-12-07:
    the stunt, the blitzer, the right man are reading the defense's; how late he moves is this). Out of every blend and stand-in: the QB's `decisions` blend is cut (each
    QB read already has its owner, Rob 2026-12-02); a back's pass-block technique stops being trigger − 20; the
    trap read is reading the offense's; the AI's "how good is he" judgments use role grades; zone coverage and
    pre-snap stop falling back to it.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape. Against his position group's league average (mental ratings have no
    position table): **"Reacts in time"** at 3–5 over it, **"Quick to react"** at 6+ over it, **"Reacts
    instantly"** at the group's top 2.5%, **"A beat late to react"** at 3–5 under it, **"Always a step behind the
    play"** at 6+ under it. Replaces "Sees the game early" (which averaged it with reading the offense).
  - **Value.** Counts in each role's grade by that role's weight (QB, Mike, single-high 4; two-high 3). Mental
    ratings are underweighted today: the role weight review at the end of #184.
  - **Examples, 99 against 50** (about 0.22 s): a corner drives on an out about 1½ yd sooner; a safety gets about 2
    yd more ground on a 1 s throw; a linebacker mirrors a back's cut about 1 yd sooner (square tackle, not an arm
    tackle); a tackle re-sets on a spin about 1 yd sooner; a back meets a free blitzer about 1½ yd further out; a
    receiver adjusts to the ball about a step sooner; a QB releases about 0.3 s before the break, not 0.15 s. Trigger
    is **when** he goes; where he goes from is man coverage's (known gap 13), how cleanly he turns is coverage
    footwork's and flip hips'.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Reading the offense** (`reading_offense`; was play recognition, `play_recognition`). **Locked 2026-12-07** (Rob,
  #184 ruling; renamed 2026-12-07: defense only, the mirror of reading the defense).
  - **Definition.** Working out what the opponent is doing after the snap, from his keys. **Defence:** run or pass,
    the play-action and pump fakes, which gap the run hits, the trap, the screen, a rub coming in man (moved from anticipation 2026-12-07), and **the opponent's offensive
    concept** (smash, flood, mesh, levels: knowing the next route before it comes; Rob 2026-12-07). **Defense only**
    (Rob 2026-12-07): blockers reading the stunt and the blitzer moved to reading the defense. **Reading the offense recognizes, trigger reacts** (Rob
    2026-12-07): whether he identifies it is this rating, how late he moves once he has is trigger's lag. Not
    the coverage (reading the defense), not before the snap (pre-snap), not reading the carrier in the open field
    (pursuit, moved 2026-12-07). **Not a QB rating** (reading the defense takes his read).
  - **Who carries it.** Everyone; read for defenders and rushers. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99, no drill, in seconds and chances, **steep** (Rob 2026-12-07: slow readers stink) and
    [Tunable]:

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | A box defender reads run | 0.25 s | 0.35 s | 0.50 s | 0.65 s |
    | A rusher reads pass | 0.40 s | 0.55 s | 0.70 s | 0.85 s |
    | Fooled by a fake (on top of the fake) | 0.1 s | 0.25 s | 0.5 s | 0.7 s |
    | A blocked rusher reads the tuck or the catch (added 2026-12-10, block shedding) | 0.20 s | 0.30 s | 0.45 s | 0.60 s |

    Fitting the right gap (0.35 + 0.55 × reading the offense today) re-tuned so a 50 misfits about 1 run in 3. The pump
    fake and the eye-follow on look-offs keep their slopes, re-tuned (the stunt, the blitz pickup and the right man
    moved to reading the defense).
    **Concept recognition (new work, [Tunable]):** a zone defender who recognises the concept, about 0.2 + 0.5
    × reading the offense plus a bonus for opponent film study, gets a head start on its second route. Handing off the
    route and breaking on the throw stay zone coverage's.
  - **Creation.** Part 12's mental roll.
  - **How it moves.** The mental column. Own and opponent film and the installs train it; chemistry (−5 to +3),
    momentum, a second concussion in three seasons, fatigue (mental), off days and rust move it.
  - **On the field.** The reads above, for defenders and rushers.
  - **One owner.** Recognising what the offense is doing. One read per moment; the lag is trigger's. The trap read is its (from trigger's stand-in). **The heavy look's play-action
    sell is no longer flat** (Rob 2026-12-07: an absolute): two backs or two tight ends raise a defender's bite by an
    amount scaled by (1 − reading the offense); a sharp one barely buys the formation. Reading the carrier
    (the hot-tackle cost, the last-chance dive) moved to pursuit. The AI's cover grade uses the role grade.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape. Against his position group's league average: **"Sorts out run and pass
    in time"** at 3–5 over it, **"Reads his keys quickly"** at 6+ over it, **"Diagnoses plays instantly"** at the
    group's top 2.5%, **"A beat slow to read his keys"** at 3–5 under it, **"Bites on everything"** at 6+ under it.
  - **Value.** Counts in each role's grade by that role's weight (Mike and safeties 4); the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Scheme discipline** (`scheme_discipline`). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** **Doing the little things right** (Rob 2026-12-07): his job done as the play draws it, on every
    play. Route depth and spacing, zone landmarks, fitting his gap inside-out, keeping contain, staying home on
    bootlegs and reverses, his blocking aiming point and steps. It owns three things: **precision** (small errors
    every play), **freelancing** (playing his own way a little; moved here from buy-in, Rob 2026-12-07) and the rare
    **big bust** (the wrong job). Not a late reaction (trigger), not how well he plays the job
    (the skills: route running is how sharp the break is, zone coverage how well he plays the zone; scheme
    discipline is where).
  - **Who carries it.** Everyone, on every assignment. Staff carry it (#163: shown, no effect).
  - **Standard.** 0–99, no drill. Every number [Tunable]; none absolute (today's "no busts at 75 and up"
    goes).

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Route depth and spacing off (receiver) | ±0.2 yd | ±0.5 | ±1.0 | ±1.5 |
    | Zone landmark off | ±0.5 yd | ±1.0 | ±2.0 | ±3.0 |
    | Run fit off his gap | ±0.2 yd | ±0.5 | ±1.0 | ±1.5 |
    | Blocker's aiming point off | ±0.2 yd | ±0.4 | ±0.8 | ±1.2 |
    | Freelancing (a small gamble), a play | 0.5% | 2% | 6% | 10% |
    | Big bust, an assignment | 0.1% | 0.2% | 1% | 3% |

    **Freelancing is minor** (Rob 2026-12-07): an underneath defender cheats a step toward the nearest route (not
    leaving his zone); a fit cheats half a gap toward the ball; a receiver cuts his route short to find space; a
    blocker comes off a double early to climb. Ego up and coachability down tilt it (about ×0.7 to ×1.5).
    **Contain:** with contain he goes for the sack instead with a chance from **scheme discipline × his goes for sack
    tendency** (the tendency is the urge, discipline holds it): at an average tendency 2% / 6% / 15% / 25% at 99 /
    75 / 50 / 30, ×2 at a high tendency, ×0.5 at a low one. Boom (pressure inside) or bust (the QB escapes, the boot
    or the read option gets the edge).
  - **Creation.** Part 12's mental roll.
  - **How it moves.** The mental column. Installs, walkthroughs and film train it. **Buy-in** moves it **(−8 to +2,
    widened from −4: it now carries freelancing too**, Rob 2026-12-07). Scheme proficiency lowers it while he learns
    a new scheme (a player new to the playbook is less precise). Fatigue (mental), momentum, off days and rust.
  - **On the field.** Precision every play, small freelancing, rare busts, the contain choice.
  - **One owner.** Where he does his job. Late reactions are trigger's; buy-in's own freelancing odds are cut (it moves
    the rating instead); the goes for sack tendency only sets the urge on contain.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape. Against his position group's league average: **"Mostly sound"** at 3–5
    over it, **"Detailed and disciplined"** at 6+ over it, **"Does every little thing right"** at the group's top
    2.5%, **"Sloppy with the details"** at 3–5 under it, **"Undisciplined"** at 6+ under it.
  - **Value.** Counts in each role's grade by that role's weight; the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Pre-snap** (`pre_snap`). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** **Recognitions before the snap that lead to decisions** (Rob 2026-12-07), on offence: the QB
    reading the box, the shell, the disguise and the hot; the receiver reading the coverage for his option route;
    the back knowing his pickup; the centre's protection call. On defence, only the Mike's and the safeties' calls
    getting out (lining everyone up). **Only drawn decisions** (Rob 2026-12-07): every check, flip, branch and hot is
    drawn into the play; nothing undrawn is converted. (When the user plays in 3D, a fuller audible system: backlog
    #185.) Not after the snap (reading the offense, reading the defense), not the game plan's edge (coaching), not
    false starts (penalty proneness), not lining up where he was told (scheme discipline).
  - **Who carries it.** Everyone; read for the QB, receivers, backs, the centre, the Mike and the safeties. Staff
    carry it (#163: shown, no effect).
  - **Standard.** Chances, steep, [Tunable], none absolute:

    | Look | Who | Decision | 99 / 75 / 50 / 30 |
    |---|---|---|---|
    | Loaded box, a run with a **drawn** pass check | QB | Audibles to the check | 90 / 75 / 55 / 35% |
    | Better run look the other way, a run with a mirror | QB | Flips the run | 95 / 85 / 65 / 45% |
    | The coverage from the alignment: man or zone, press or off, the shell | Receiver | Picks his **drawn** option branch early: no hesitation, a crisper cut; wrong (a disguise gets him), he commits the wrong way and reading the defense can fix it after the snap at a cost | 90 / 70 / 45 / 25% |
    | His pickup | Back | IDs his blitzer and gets there faster (part of his trigger lag skipped) | 90 / 70 / 45 / 25% |
    | The hot (**drawn per play**: each concept names its hot receiver and route; the protection says whether it's live) | QB and the hot receiver | Knows it's live | 95 / 85 / 65 / 45% |
    | A disguised shell (average disguise) | QB | Reads the real coverage | 55 / 35 / 15 / 5% |
    | The protection (a hard look) | Centre | The wrong call | 1 / 8 / 15 / 22% |
    | The defensive call | Mike (the front), safeties (the back end) | Misses: one man lines up about 2½ yd off | 0.5 / 2 / 8 / 15% |

    Audibles are rare by design: only a call that carries a drawn check can be changed, so how often depends on the
    playbook and the coach (a few a game at most). The pre-snap read is the early guess; reading the defense
    confirms or fixes it after the snap.
  - **Creation.** Part 12's mental roll.
  - **How it moves.** The mental column. Film, installs and walkthroughs train it; chemistry (−5 to +3); scheme
    proficiency lowers it while he learns; fatigue (mental), momentum, off days and rust.
  - **On the field.** The table above.
  - **One owner.** Recognising before the snap. The line's fallback to trigger and the QB's to `decisions` go.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape. Against his position group's league average: **"Gets everyone lined
    up"** at 3–5 over it, **"Sharp with his pre-snap reads"** at 6+ over it, **"Has the answers before the snap"** at
    the group's top 2.5%, **"Sometimes fooled by the look"** at 3–5 under it, **"Lost before the snap"** at 6+ under
    it.
  - **Value.** QB, centre, Mike and safeties by role weight; receivers and backs now read it too (the role weight
    review).
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- ~~**Leadership**~~: **moved to Part 3, Personality, as a 1–20 trait** (Rob 2026-12-07, #184 ruling; reverses 02
  2b's move to a 0–99 rating). See Leadership there.
- ~~**Hustle**~~: **became Motor, a 1–20 personality trait** (Rob 2026-12-07, #184 ruling). See Motor in Part 3.
- **Reading the defense** (`reading_defense`; was coverage recognition, data key still `finding_space`; was finding
  space). **Locked 2026-12-07** (Rob, #184 ruling; renamed and widened 2026-12-07: offense only, the mirror of
  reading the offense).
  - **Definition.** The offense working out what the defense is doing **after the snap**, and adjusting.
    **QB and catchers: the coverage** (man or zone, the shell, rotations, disguises, match locks). Catchers: the
    right drawn option branch, settling in zone windows, staying on the move against man. QB: what he sees, so he
    works the right side and branch, sees the help defender and catches a late rotation; also the option
    keep-or-give read (#140). **Blockers** (linemen, backs and tight ends in protection): **the stunt, the blitzer,
    the right man to pick up** (moved from reading the offense, Rob 2026-12-07). Reading the defense recognizes,
    trigger reacts. Not the defense reading the offense (run or pass, the fakes, which gap the run hits, the trap,
    the screen, the passing concept: reading the offense); not before the snap (pre-snap); not working through the
    reads (progressions); not how late he moves once he knows (trigger).
  - **Who carries it.** Everyone; read for the QB, the catchers and the blockers. Staff carry it (#163).
  - **Standard.** 0–99, no drill, **steep** and [Tunable]:

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Man or zone, wrong (QB and catchers, one curve) | 5% | 10% | 20% | 32% |
    | When the QB makes that call, 0.5 + 0.6 × (1 − rating) | 0.51 s | 0.65 s | 0.8 s | 0.92 s |
    | The QB misses the help on a read, 4% + 1.85 × (1 − rating)², ×0.5 to ×1.5 by his throws-deep lean | 4% | 16% | 50% | 95% |
    | The option read right, 0.36 + 0.545 × rating (tops out at 90%) | 90% | 77% | 63% | 52% |
    | A catcher settling in a zone window: how far he slides off the nearest underneath defender | ×1.48 | ×1.0 | ×0.5 | ×0.1 |
    | The QB sees a disguised rotation | 0.15 s | 0.24 s | 0.33 s | 0.40 s |

    **The help defender:** any defender other than the receiver's own cover man (and not a rusher) within 5½ yd of
    the throwing lane, from a third of the way out to the catch point: the robber under a dig, the safety over a
    corner route. Missing him, the QB judges the window as if he weren't there. **Blockers:** the stunt pickup, the
    blitz pickup and the right man keep today's slopes (moved from reading the offense), re-tuned. **A wrong
    pre-snap branch:** at his 0.7 s read a catcher who now reads it right switches to the right drawn branch with
    about a 0.2 s hesitation.
  - **Creation.** Part 12's mental roll.
  - **How it moves.** The mental column. Own and opponent film and the installs train it; chemistry (−5 to +3),
    momentum, a second concussion in three seasons, fatigue (mental), off days and rust move it.
  - **One owner.** The offense reading the defense after the snap.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape against his position group: **"Reads the defense in time"** (+3–5),
    **"Quick to read the defense"** (+6), **"Sees the whole field"** (elite), **"Slow to read the defense"**
    (−3–5), **"Fooled by the defense"** (−6).
  - **Value.** Catchers keep their weights (Slot 5, Flex 4, Boundary 1); **the QB's 5 moves here from reading the
    offense** (Rob 2026-12-07). Blockers' weights at the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md. Backlog #186 (mixed coverage reads) and #187 (disguise as a
    coaching feature).

## 4. Passing
- **Arm strength** (`arm_strength`; was throw power). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** How hard he can throw: the top speed of his ball, and from it how far it can go. Not where it
    lands (the accuracy ratings), not how quickly it comes out (release speed), not which ball he picks.
  - **Who carries it.** Everyone; read for whoever throws (the QB, a back or receiver on a trick pass, the punter
    on a fake). Staff carry it (#163: shown, no effect).
  - **Standard.** One straight scale tied to the combine radar gun: **0.25 mph a point, 99 = 62 mph** (the combine
    record, Josh Allen 2018 and Joe Milton 2024: about once a decade; most combine QBs 52–58 mph). Checked against
    published sources 2026-12-07; every number [Tunable]:

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Top ball speed (radar) | 62 mph | 56 | 50 | 45 |
    | Max-effort throw in the air (contest records: 74–80 yd) | ~80 yd | ~65 | ~52 | ~42 |
    | Longest realistic game throw (off a set; the longest tracked completion is about 68 yd) | ~70 yd | ~58 | ~46 | ~38 |

    A typical combine QB (55 mph) is about 71. **The ball gets air drag** (Rob 2026-12-07) so range matches the table
    and deep balls slow and drop in. Moving and heat still cost speed, a big arm losing less under heat.
  - **The ball he throws** (Rob 2026-12-07: no set odds; reactions tied to ratings). The route lists the balls that
    make sense (Passing Scheme Bible, the **Ball** field); at the throw he reacts to the moment:

    | What happens | Leads to | Caused by | Done well by |
    |---|---|---|---|
    | He sees what's around the receiver (a defender underneath, a safety coming over, his man trailing or on top) | the ball that beats it: touch over, bullet under, air to lead | progressions (judging the window, with his window miss) | accuracy at that range |
    | Late on the read | a bullet to beat the closing window | progressions, trigger | arm strength (a weak arm's late bullet gets there too slowly) |
    | Early: the hot, a blitz, a rusher closing | thrown before the route is done: a lob, or a ball leading him | pocket presence (felt heat), reading the defense (seeing the blitz) | accuracy at that range |
    | Heat at the throw | flatter and sooner | pocket presence | throw under pressure |
    | On the move | what the moment calls for, harder to place | pocket presence (the move) | throw on the run |
    | The ball can't get there in time | more air, or another receiver | arm strength (flight time) | knowing his arm (below) |

    **The pick being right** ("touch") is the accuracy rating for that range: 90 / 80 / 65 / 50% at 99 / 75 / 50 /
    30; a wrong pick is a lob hanging for the safety or a bullet into a linebacker. **Bullet speed by distance** is
    automatic for the computer QB and the user alike (about 80% of his top at 5 yd, full by 20 yd; to play-test);
    the user picks only the ball (bullet, touch or lob).
  - **Knowing his arm.** A read past his game range is passed over; he misjudges it 5 / 10 / 20 / 30% at 99 / 75 /
    50 / 30, more often with a risk-taking lean. Mainly so a weak arm doesn't throw hopeless underthrows.
  - **Creation.** Part 12's **arm strength roll** (Rob 2026-12-07: a physical roll by position, not the passing
    group's technical roll).
  - **How it moves.** The physical column: peaks late and holds into his mid-30s (slower than speed); shoulder
    injuries (AC joint, labrum, rotator cuff) and physical fatigue lower it. No arm fatigue over a game (Rob
    2026-12-07).
  - **One owner.** Ball speed and range. Placement and the right ball: the accuracy ratings; the motion: release speed.
  - **Tendencies.** Risk-taking leans him toward throws at the edge of his range.
  - **Scouting.** A **radar gun** at the combine and pro day, ±1 mph; your own players exact. Scout lines: **"Good
    arm"** (+3–5 over his position's typical), **"Live arm"** (+6), **"Cannon"** (elite), **"Limited arm"** (−3–5),
    **"Can't push it downfield"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number plus his mph.
  - Code changes: proposals/184-code-changes.md.
- **Short accuracy** (`short_accuracy`), **medium accuracy** (`medium_accuracy`), **deep accuracy**
  (`deep_accuracy`). **Locked 2026-12-07** (Rob, #184 ruling; the three ruled together, one throw model).
  - **Definition.** How close to the right spot he puts the ball: in stride, away from the defender, catchable; and
    **picking the right ball** for the moment (touch; arm strength's table). By where it's caught past the line of
    scrimmage: **short** under 10 yd (screens included), **medium** 10–19 yd, **deep** 20+ (PFF's bands), blended
    over 2 m either side of each boundary. Not the ball's speed (arm strength), the motion (release speed), a rush
    or moving feet (throw under pressure, throw on the run), or when he throws (progressions, trigger).
  - **Who carries it.** Everyone; read for whoever throws. Staff carry it (#163).
  - **Standard.** Set by **on-target rate** (hits the receiver in stride, caught or not; not completion rate:
    completions come from the catch, contest and coverage), from a clean pocket, standing, on a bullet. Checked
    against published Sports Info Solutions figures 2026-12-07 (deep league average 52% in 2020, best starters
    63–70%, worst 32–39%; 2024 rookie starters 80–83% short, 48–64% intermediate, 40–54% deep). The on-target
    rates are [Calibration metric] (measured over many throws; the miss spread under them is the [Tunable]):

    | On target | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Short | 92% | 86% | 78% | 66% |
    | Medium | 78% | 66% | 52% | 40% |
    | Deep | 68% | 55% | 42% | 30% |

    No perfect ball at 99. Replaces today's cliff (a 75 never missed short or medium; a 50 missed half at 15 m).
  - **The miss.** **Random in every direction, no lean** (Rob 2026-12-07: kept simple), with **high and low added**
    (the ball can arrive above or below catch height). Its shape by ball, as shares of his miss size: bullet long
    or short 0.6, wide 0.7, high or low 1.0; touch 0.9 / 0.7 / 0.7; lob 1.0 / 0.7 / 0.4. Touch and lob stay a little
    harder overall (×1.1, ×1.2); heat and moving multiply in from their own ratings. **Needs testing.**
  - **Away from the defender.** He leads it away from the nearest defender by 0.6 / 0.45 / 0.25 / 0.1 m (continuous;
    was none at 50 and under).
  - **Tight windows: accuracy alone** (Rob 2026-12-07: trigger's 30% share cut; throwing on time is already when he
    throws).
  - **Creation.** The passing group's technical roll (Part 12, when the technical rolls are written).
  - **How it moves.** The technical column (practice, game snaps, a QB coach); fatigue (technical), momentum, rust.
  - **One owner.** Where the ball goes and the right ball. When: progressions and trigger; speed: arm strength.
  - **Scouting.** No drill; read from tape:

    | | +3–5 | +6 | Elite | −3–5 | −6 |
    |---|---|---|---|---|---|
    | Short | "Accurate underneath" | "Puts it on the numbers" | "Surgical underneath" | "Scattershot underneath" | "Misses easy throws" |
    | Medium | "Accurate over the middle" | "Throws receivers open" | "Elite intermediate accuracy" | "Erratic at intermediate depth" | "Sprays it over the middle" |
    | Deep | "Throws a catchable deep ball" | "Drops it in the bucket" | "Elite deep ball" | "Deep ball wanders" | "Can't hit the deep ball" |
  - **Value.** Role weights stay until the role weight review.
  - **Display.** Three numbers.
  - Code changes: proposals/184-code-changes.md.
- **Throw on the run** (`throw_on_run`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** His accuracy and zip with **his feet moving**: a rollout, a bootleg, an escape, a drift. Not
    whether he moves (pocket presence) or the heat (throw under pressure); with both, both multiply.
  - **Who carries it.** Everyone; read for whoever throws (the back on an option pass is nearly always moving).
    Staff carry it (#163).
  - **Moving.** Above 0.5 m/s (a drift counts), the cost growing with his speed to full at 5 m/s (today's, kept).
  - **Standard.** At full speed, every number [Tunable], **no flat top** (today a 99 lost almost nothing):

    | At full speed | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Miss | ×1.08 | ×1.2 | ×1.4 | ×1.6 |
    | Short on target (clean pocket → on the run) | 92 → ~89% | 86 → ~74% | 78 → ~54% | 66 → ~34% |
    | Ball speed (unchanged) | −3% | −8% | −13% | −17% |

  - **Direction** (new). His momentum against the throw scales the miss cost: **toward the target ×0.7**, **across
    it ×1.0**, **away from it** (throwing back against his momentum, or fading) **×1.4**. **Across his body**
    (moving toward his off-hand side, throwing hand) adds ×1.2.
  - **Creation.** The passing group's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** The throw with his feet moving.
  - **Scouting.** No drill; read from tape: **"Accurate on the move"** (+3–5), **"Makes throws on the run"** (+6),
    **"Elite off-platform"** (elite), **"Needs his feet set"** (−3–5), **"Erratic on the move"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Throw under pressure** (`throw_under_pressure`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** His accuracy and zip with a rusher on him: no clean step, a crowded pocket, or **hit as he
    throws**. Not whether he feels the rush or what he decides (pocket presence), not moving feet (throw on the
    run); with both, both multiply.
  - **Who carries it.** Everyone; read for whoever throws. Staff carry it (#163).
  - **Felt heat, not real** (Rob 2026-12-08: a calm QB feels less, a shaky one's mechanics go early). Pocket
    presence sets how much heat he feels; this rating sets what that felt heat costs his throw.
  - **Standard.** At full felt heat, every number [Tunable], no flat top:

    | At full felt heat | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Miss | ×1.2 | ×1.45 | ×1.75 | ×2.0 |
    | Short on target, the same rating in both (clean → full heat) | 92 → ~83% | 86 → ~61% | 78 → ~39% | 66 → ~24% |

    A 99 in both with a free rusher at 1 yd feels 0.6 and pays about ×1.12. Ball speed under heat stays arm
    strength's (a big arm still flicks it).
  - **Hit as he throws** (new). A rusher reaching arm's length during his release (release speed sets how long)
    hits the throw: miss ×2.0 / 2.4 / 2.8 / 3.2 and ball speed −20 / 27 / 33 / 38% at 99 / 75 / 50 / 30. A wobbly,
    short ball: tips and interceptions come from the miss; never grounding (Passing Scheme Bible Part 4). Hit before
    his arm moves forward: a sack, or a strip sack (to expand).
  - **Creation.** The passing group's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** The throw with heat on him. What he feels and decides: pocket presence.
  - **Scouting.** No drill; read from tape: **"Stands in and delivers"** (+3–5), **"Throws well under duress"**
    (+6), **"Delivers in a phone booth"** (elite), **"Mechanics break down under pressure"** (−3–5), **"Falls apart
    when hit"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Play fake** (`play_fake`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Selling a fake with his body: the play-action mesh, the pump, hiding the ball on a boot. It sets
    how long a fooled defender stays fooled; whether he bites, and how much, is reading the offense's; the
    formation's effect (under center or the gun, heavy personnel) stays as ruled. The QB's alone (Rob 2026-12-08:
    the back doesn't share the sell; no tipped fakes).
  - **Who carries it.** Everyone; read for the QB. Staff carry it (#163).
  - **Standard.** Seconds added to each fooled defender's time (half on the rushers' read of pass), with a per-play
    swing of about ±0.05 s, [Tunable]: **+0.12 / 0 / −0.10 / −0.18 s** at 99 / 75 / 50 / 30. On top of
    reading the offense's 0.1 / 0.25 / 0.5 / 0.7 s.
  - **The pump** (Rob 2026-12-08: it moves zone defenders toward the pump target, opening another man).
    - **Who moves:** every zone defender whose zone holds or borders the pump target, eyes on the QB, breaks toward
      it as if it were thrown, for his fooled time. Man defenders play their man (a double move is the route's).
    - **Costs** about 0.3 s holding the ball while the rush comes.
    - **Drawn:** a concept's read can draw a pump (its target and the throw it opens; Passing Scheme Bible, the
      **Pump** field).
    - **His own** (Rob 2026-12-08), once a play, when all four hold: his current read is covered by a **zone
      defender sitting in the lane**; **someone would come open** if that man moved (judged with his progressions
      window miss, as if the sitter weren't there); **the opened man is deeper** than the pump target; and **he has
      time** (felt heat under his breaking point, the rush far enough off). Seeing it is progressions'; taking it is
      a chance by progressions (60 / 45 / 30 / 20% placeholders) **tuned so pumps land on about 3–5% of dropbacks**
      (placeholder; checked when tuning). Today's undrawn 50% pump at any covered read is replaced.
  - **Creation.** The passing group's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** Selling the fake. Biting: reading the offense; deciding to pump: progressions.
  - **Scouting.** No drill; read from tape: **"Sells the fake"** (+3–5), **"Convincing play-action"** (+6),
    **"Play-fake magician"** (elite), **"Lazy fakes"** (−3–5), **"His fakes fool no one"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Break sack** (`break_sack`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Shaking a rusher who has his hands on him behind the line, before the throw, and staying up to
    throw or escape; **owns slipping a sack at arm's reach alone** (Rob 2026-12-07: pocket presence's term cut).
    Not feeling him or choosing the move (pocket presence), not breaking tackles past the line (break tackle).
  - **Who carries it.** Everyone; read for whoever holds the ball as a passer. Staff carry it (#163).
  - **Standard.** A contest at arm's reach, one roll per rusher, every number [Tunable]:
    - **His base, continuous** (no 3% floor): **50 / 35 / 20 / 10%** at 99 / 75 / 50 / 30 (was 54 / 35 / 15 / 3%).
    - **The rusher's tackling scales it** (Rob 2026-12-08: tackling, not strength or weight; **top-heavy**, a 99
      tackler is fooled far less than a 75): × e^(−3.8 × (tackling − 0.75)) above 75, × e^(1.05 × (0.75 − tackling))
      below: ×0.40 / 1.0 / 1.3 / 1.6 against a 99 / 75 / 50 / 30 tackler. **Likely to need tuning.**

      | QB's break sack ↓ / rusher's tackling → | 99 | 75 | 50 | 30 |
      |---|---|---|---|---|
      | 99 (base 50%) | 20% | 50% | 65% | 80% |
      | 75 (35%) | 14% | 35% | 46% | 56% |
      | 50 (20%) | 8% | 20% | 26% | 32% |
      | 30 (10%) | 4% | 10% | 13% | 16% |
    - **A rusher he didn't feel** (pocket presence's roll, mostly his blind side): ×0.6.
    - Calibrated to the league's pressure-to-sack rate (published figures, when tuning).
  - **After he slips it.** Free of that rusher for 0.5 s; **pocket presence picks the next move** (escape, step up or
    throw now; Rob 2026-12-08; it was always an escape). A throw right after is under pressure, a hit throw if the
    rusher gets back to him. Holding the ball (strip sacks): to expand.
  - **Creation.** The passing group's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical and technical), momentum and rust.
  - **One owner.** Shaking the sack. Feeling it and the move: pocket presence.
  - **Scouting.** No drill; read from tape: **"Hard to bring down in the pocket"** (+3–5), **"Shrugs off rushers"**
    (+6), **"Escape artist"** (elite), **"Goes down easily"** (−3–5), **"Goes down at first contact"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Release speed** (`release_speed`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** The throwing motion: from his decision to throw to the ball out. Not when he decides
    (progressions, trigger), not the ball's speed (arm strength).
  - **Who carries it.** Everyone; read for whoever throws. Staff carry it (#163).
  - **Standard.** Today's curve kept (15 − 16 × (r − 0.75) ticks at 60 a second), continuous, [Tunable]:
    **0.19 / 0.25 / 0.32 / 0.37 s** at 99 / 75 / 50 / 30. No clean measured source found (2026-12-08); one
    biomechanics study gives about 0.21 s from front-foot contact to release (to verify). Snap-to-throw (league
    about 2.86 s, PFF) is time in the pocket, not this.
  - **On the field.** Rushers get that long to reach him (hit as he throws); defenders reading his wind-up (trigger)
    get a head start on a slow motion; windows keep closing while the ball is in his hand.
  - **Creation.** The passing group's technical roll (Part 12).
  - **How it moves.** The technical column (a coach can shorten a long motion); fatigue (technical), momentum, rust.
  - **One owner.** The motion's length.
  - **Scouting.** No drill; read from tape: **"Good release"** (+3–5), **"Quick release"** (+6), **"Lightning
    release"** (elite), **"Slight windup"** (−3–5), **"Long, slow windup"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Pocket presence** (`pocket_presence`). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** **His feel for the rush** (Rob 2026-12-07: progressions is his eyes on his receivers, pocket
    presence his feel for the rush; with a clean pocket only progressions matters). The pressure he feels (and
    doesn't: seeing ghosts), **his breaking point** (when the heat makes him leave his reads; moved here from
    progressions, Rob 2026-12-07), the right move (slide, step up or escape: the smallest that works), **keeping
    his eyes downfield while he moves** (Rob 2026-12-07), judging a scramble lane, and under fire whether to throw
    to the man open now or throw it away. Not the accuracy of that throw (throw under pressure), not working his
    reads (progressions), not shaking a hand off (break sack, which owns slipping the sack), not whether he likes
    to run (the scramble tendency), not throwing on the move (throw on the run). No internal clock (Rob
    2026-12-07: not as proposed).
  - **Who carries it.** Everyone; read for the QB. Staff carry it (#163).
  - **The moves.** **Slide** (a yard or so away from a rusher, staying in the pocket), **step up** (climb when the
    edge is behind him and the front is clear), **escape** (leave the pocket into a lane, behind the line, still a
    passer and still reading), **scramble** (run; the scramble tendency and speed). Pocket presence picks the rung;
    the slide is rated now (it was the same for everyone).
  - **Heat.** Each rusher adds heat as he closes (none at 3 yd, full at 1 yd; half for one still on a blocker or
    beside or behind him). Pocket presence turns the real heat into the heat he feels; at felt heat 0.5 he leaves
    his reads for pressure mode (throw to the man open now, or throw it away) while he keeps moving.
  - **Standard.** 0–99, **no perfect decisions at the top** (Rob 2026-12-07: about 90% right at best), every number
    [Tunable]:

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Feels a closing rusher at (average, ± about 0.5 yd each rush) | 2.5 yd | 2.0 yd | 1.5 yd | 1.1 yd |
    | Doesn't feel him at all (mostly the blind side: his back side by throwing hand) | 8% | 15% | 25% | 40% |
    | The heat he feels (× the real heat, with a per-play swing of about ±0.15) | ×0.6 | ×1.0 | ×1.6 | ×2.1 |
    | Picks the right move (slide, step up, escape) at the right time | 90% | 80% | 65% | 50% |
    | Escapes the wrong way (backward, not into a lane) | 8% | 15% | 30% | 50% |
    | Bails deeper from the rush (average) | 0.3 yd | 0.6 yd | 1.0 yd | 1.6 yd |
    | Drops his eyes while he moves (loses his read 0.3–0.6 s, then restarts it or goes to the checkdown or a scramble) | 10% | 25% | 45% | 65% |
    | Misjudges a scramble lane (random error, either way) | ±10% | ±20% | ±35% | ±50% |
    | Under fire, throws only to a man with at least (± about 0.3 m each time) | 1.6 m | 1.35 m | 1.0 m | 0.75 m |

    At ×0.6 a 99 still breaks off his reads with a free rusher about 1¼ yd from him; at ×2.1 a 30 breaks off them
    for a rusher still locked on a blocker. A wrong move is too big (escaping or bailing early) or too small
    (holding, or climbing into the interior rush). The throw-away keeps today's chance and its tendency lean,
    re-tuned, as one path.
  - **Creation.** The passing group's technical roll (Part 12 when the technical rolls are written).
  - **How it moves.** The technical column (practice, film, game snaps); fatigue (mental), momentum and rust move it.
  - **One owner.** His feel for the rush, including the breaking point. Progressions: his eyes on his receivers.
  - **Tendencies.** Scramble and throw away work through it (their "works if").
  - **Scouting.** No drill; read from tape: **"Comfortable in the pocket"** (+3–5), **"Climbs the pocket under
    pressure"** (+6), **"Unflappable in the pocket"** (elite), **"Gets happy feet"** (−3–5), **"Sees ghosts"** (−6).
  - **Value.** The QB's weight of 4 stays until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Progressions** (`progressions`). **Locked 2026-12-07** (Rob, #184 ruling).
  - **Definition.** **His eyes on his receivers**: judging each window, working his drawn reads in order and on
    time, seeing his man is covered and moving on, not locking on or leaving a read early, getting to the checkdown.
    Not which reads (reading the defense picks the side and branch), not the rush or his breaking point (pocket
    presence, moved 2026-12-07), not before the snap (pre-snap), not the throw (accuracy), not how late he reacts
    (trigger: the "sees his receivers late" lag is cut, Rob 2026-12-07).
  - **Who carries it.** Everyone; read for the QB. Staff carry it (#163).
  - **Reads.** He works the concept's drawn read steps one at a time (a step is one receiver, or a key read on one
    defender choosing between two), half-field on symmetric concepts (he picks a side at the snap) and across the
    field on one-sided ones. Read types are still to be written (Passing Scheme Bible, "To expand: read types").
  - **Standard.** 0–99, a real miss at 99, every number [Tunable]:

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Judging a window: his miss on the receiver's separation, **both ways equally** (one roll per read) | ±0.32 m | ±0.7 m | ±1.1 m | ±1.42 m |
    | Time on a read before moving on | 0.30 s | 0.40 s | 0.55 s | 0.70 s |
    | Switching to the next read | 0.15 s | 0.22 s | 0.32 s | 0.42 s |
    | Sees his man is covered and moves on | 0.11 s | 0.30 s | 0.50 s | 0.66 s |
    | Reaches his last drawn read (if the play lasts) | 90% | 75% | 50% | 30% |
    | **Locks on**: stares down his first read past its time (0.3–0.6 s more, then forces it or moves on late); defenders reading his eyes get a jump | 5% | 12% | 25% | 40% |
    | **Leaves a read early**: gives up on a timing read just before it opens, and is late to the next | 5% | 10% | 20% | 30% |

    The miss was centered below zero (he saw windows smaller than they were: a poor QB mostly held the ball); now
    a poor QB forces into coverage about as often as he passes up an open man (Rob 2026-12-07).
  - **Creation.** The passing group's technical roll (Part 12 when the technical rolls are written).
  - **How it moves.** The technical column (practice, film, game snaps); fatigue (mental), momentum and rust move it.
  - **One owner.** Working the reads. Seeing the defense is reading the defense's; the rush is pocket presence's.
  - **Tendencies.** Throws deep sets how long he looks downfield before the checkdown (its "works if").
  - **Scouting.** No drill; read from tape: **"Works through his reads"** (+3–5), **"Gets through progressions
    quickly"** (+6), **"Elite processor"** (elite), **"Slow through his reads"** (−3–5), **"Locks onto his first
    read"** (−6).
  - **Value.** The QB's weight of 5 stays until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.

## 5. Ball carrying
- **Ball security** (`ball_security`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Holding on to the ball when he's hit, grabbed at or reaching: backs, receivers after the catch,
    returners, the QB scrambling **and in the pocket** (the QB's side of the strip sack). Not the hit (the
    tackler's), not recovering a loose ball.
  - **Who carries it.** Everyone; read for whoever has the ball. Staff carry it (#163).
  - **Standard.** Fumbles per touch, steep, [Calibration metric] (the causes' chances under it are its [Tunable]): one per **~400 / 130 / 70 / 40**
    touches at 99 / 75 / 50 / 30 (today's curve was shallow: a 30 about 5× a 99). Calibrated to the league: about
    one RB fumble per 120 touches by 2020, one per 40 in the early '70s; the best career backs several hundred.
  - **The causes.** A **big hit** (a wrap closing over 4 m/s, today's); **the punch or rip** (new: while he's held, a
    second defender goes for the ball, one roll per attempt; most forced fumbles come this way by one team's chart);
    **reaching for the line** (today's); **the strip sack** (now against his ball security; it ignored it). The
    tackler's side (who goes for the ball, how well) is the Tackling Bible's (#179), tackling for now.
  - **Creation.** Ball carrying's technical roll (Part 12).
  - **How it moves.** The technical column (a ball-security coach, drills); fatigue (physical, late in a heavy game),
    momentum and rust.
  - **One owner.** Keeping the ball. Forcing it out: the tackler (tackling, hit power).
  - **Tendencies.** Seeks contact and reach for it expose the ball (today's).
  - **Scouting.** No drill; read from tape and the stat line: **"Secure with the ball"** (+3–5), **"Rarely puts it on
    the ground"** (+6), **"Elite ball security"** (elite), **"Loose with the ball"** (−3–5), **"Fumble-prone"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Vision** (`vision`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Reading the field with the ball: the hole, the cutback, the seam on a return, the defenders
    around him after the catch, which way a tackler leans (the right juke). Not the moves (the juke ratings, break
    tackle, stiff arm), not how fast he cuts (quickness, change of direction).
  - **Who carries it.** Everyone; read for whoever has the ball. Staff carry it (#163).
  - **Standard.** About 90% right at best at 99, no zero floor, every number [Tunable]:

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Sees the zone run's key right | 92% | 84% | 72% | 60% |
    | Misjudges a lane's room (fixed for the play) | ±0.35 m | ±0.9 m | ±1.5 m | ±2.0 m |
    | Sees the juke chance | 92% | 82% | 68% | 55% |
    | Picks the right juke | 90% | 80% | 68% | 58% |
    | Jukes into a second man (a false chance) | 5% | 15% | 40% | 65% |

  - **Every carrier** (Rob 2026-12-08): the back's run lanes (today), **the returner's seam** (he takes the seam he
    judges widest, each misjudged as above), and **the receiver after the catch** (he misjudges each defender's
    spot and closing speed, and a poor one sometimes doesn't notice one from the side or behind). A full lane
    choice after the catch is for the Tackling Bible (#179).
  - **Creation.** Ball carrying's technical roll (Part 12).
  - **How it moves.** The technical column (game snaps, film); fatigue (mental), momentum and rust.
  - **One owner.** Reading the field with the ball.
  - **Scouting.** No drill; read from tape: **"Sees the hole"** (+3–5), **"Patient, finds the crease"** (+6),
    **"Elite vision"** (elite), **"Misses cutbacks"** (−3–5), **"Runs into his own blockers"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Break tackle** (`break_tackle`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Tearing free of a tackle: turning a wrap into an arm tackle as the tackler arrives, and ripping
    out of a grip once held. Not staying up while held or hit (balance, Rob 2026-12-07), not pushing the pile (leg
    drive), not making him miss (the jukes, vision), not the stiff arm.
  - **Who carries it.** Everyone; read for whoever has the ball. Staff carry it (#163).
  - **The wrap at the attempt** (today's, kept continuous): wrap = 0.65 + 0.65 × (tackling − 0.75) − 0.3 × (break
    tackle − 0.75), +0.10 square, −0.05 from behind, less for a tackler going for the hit or a carrier's stiff arm,
    spin or truck; 5–95%. Out of a block or on a dive, an arm tackle at best.
  - **Standard: tearing free, a contest** scaled by the tackler's tackling, top-heavy (×0.40 / 1.0 / 1.3 / 1.6
    against a 99 / 75 / 50 / 30 tackler, as break sack's), every number [Tunable]:

    | Tears out of an arm tackle (alone) | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | vs a 75 tackler | 50% | 30% | 18% | 10% |
    | vs a 99 tackler | 20% | 12% | 7% | 4% |

    A second tackler on him ×0.5. **Tearing out of a wrap** (new, rare; a wrap was unbreakable): 6 / 3 / 1.5 / 0.5%
    per roll against a 75 tackler, the same scale. If he doesn't tear free, balance's roll decides whether he goes
    down or stays up and keeps driving.
  - **Momentum and time with the ball** (Rob 2026-12-08), on tearing free and on turning a wrap into an arm tackle:
    **momentum** × (0.25 + 0.75 × min(1, speed ÷ (0.55 × top speed))), full once he's moving at about 55% of his top
    speed (a back pressing the hole, not a dead sprint); **time with the ball** × (0.4 + 0.6 × min(1, time ÷ 0.6 s))
    after the catch or handoff (no tuck, no base yet).
  - **Checked against real football** [Calibration metric]: The overall missed-tackle rate, yards after contact and yards after the catch. The sim's report
    splits attempts in space and in traffic as a field only (Rob 2026-12-08: used only if published splits turn up).
  - **Creation.** Ball carrying's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** Tearing free. Staying up: balance; the pile: leg drive.
  - **Scouting.** No drill; read from tape: **"Breaks arm tackles"** (+3–5), **"Hard to bring down"** (+6), **"Runs
    through tacklers"** (elite), **"Goes down on first contact"** (−3–5), **"Arm-tackle magnet"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Leg drive** (`leg_drive`; was `trucking`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Driving his legs through contact: pushing the pile forward once held, and running through a man
    when he lowers his shoulder (the truck). Not tearing free (break tackle), not staying up (balance), not the force
    itself: strength is the force, leg drive how well he uses it (the strength ruling). **Falling forward is a pair
    (Rob 2026-12-07):** leg drive pushes the pile; balance turns the pile's movement into a forward fall.
  - **Who carries it.** Everyone; read for whoever has the ball, a QB sneak included. Staff carry it (#163).
  - **Was.** The pile scaled only his momentum, × (1 + 0.6 × (leg drive − 0.75)): flat (a 99 only 14% over a 75),
    nothing once stopped, and no strength in it.
  - **Standard**, every number [Tunable]:
    - **The pile push.** While held he pushes forward each moment with a force of his strength × his leg drive,
      against the tacklers' push (their strength × their drive) and their weight, on top of his momentum. A stopped
      back can still move the pile.
    - **Steeper.** Leg drive's factor × (1 + 1.2 × (rating − 0.75)): ×1.29 / 1.0 / 0.70 / 0.46 at 99 / 75 / 50 / 30.
    - **The truck.** Today's terms kept (drive 1.2 + 0.3 × leg drive; fewer wraps by the mass ratio × (0.25 + leg
      drive)), re-tuned with the new pile.
  - **Checked against real football** [Calibration metric]: Yards after contact by position (backs about 2.8–3.0 a carry), checked against published figures.
  - **Creation.** Ball carrying's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** Pushing the pile and the truck. Tearing free: break tackle; staying up: balance; the force: strength.
  - **Scouting.** No drill; read from tape: **"Falls forward"** (+3–5), **"Moves the pile"** (+6), **"Pile mover"**
    (elite), **"Stops on contact"** (−3–5), **"No push after contact"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Stiff arm** (`stiff_arm`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** The arm shove: he locks his arm out into a tackler **in front of him or to his side**, up to
    level with him (not behind), to keep him off his body and push him away, with the arm on the tackler's side. Not
    tearing free (break tackle), not running through him (leg drive), not the force (strength). Its own move (a long
    receiver with a mean stiff arm and no leg drive; a squat back who runs through arm tackles and never stiff-arms).
  - **Who carries it.** Everyone; read for whoever has the ball. Staff carry it (#163).
  - **Ball hand.** He may have to switch the ball to the far arm first; details to come in the Tackling Bible (#179).
  - **Standard**, every number [Tunable]:
    - **One factor:** sa = 1 + 1.5 × (stiff arm − 0.75), ×1.36 / 1.0 / 0.63 / 0.33 at 99 / 75 / 50 / 30, drives the
      miss (+0.10 × sa), the wrap (−0.25 × sa) and the shove.
    - **The shove:** a base force × his strength × sa (today a flat 900 + 900 × stiff arm N). The tackler's weight and
      speed resist it through the physics; his balance decides whether he stays up.
    - **Closing momentum:** the miss and wrap help × clamp(1.4 − 0.4 × p ÷ p₀, 0.6, 1.4), p the tackler's weight ×
      his speed into the carrier, p₀ = 100 kg × 4 m/s. A heavy man flying straight in ×0.6; a pursuer from the side
      closes little, so the sideline stiff arm works even against a fast chaser.
    - **Reach:** 1.6 m + his arm length over his position's average (added to arm length's reach list).
  - **The computer leans to his best moves:** the front-on mix (juke 0.45 / spin 0.10 / stiff arm 0.30 / truck
    0.15) each × (1 + 1.0 × (that move's rating − 0.75)), rescaled; seeks contact still sets power against finesse.
    The power runner's take-on (stiff arm 2/3, truck 1/3) leans by stiff arm against leg drive. From the side, about
    to be caught: juke, spin or stiff arm, leaned the same way.
  - **Creation.** Ball carrying's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** The shove. Tearing free: break tackle; the pile and the truck: leg drive.
  - **Scouting.** No drill; read from tape: **"Good stiff arm"** (+3–5), **"Keeps tacklers off him"** (+6),
    **"Vicious stiff arm"** (elite), **"Weak stiff arm"** (−3–5), **"Never uses his off hand"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Juke** (derived, display only): one number made of the five moves below; click it to see them (02 2a). **Parked
  2026-12-08** (Rob) for the juke type rework, review 4 at the end of #184.
  - **Spin** (`spin`), **Dead leg** (`dead_leg`), **Jump cut** (`jump_cut`), **Hurdle** (`hurdle`), **Stop and go**
    (`stop_and_go`). Each its own move, used by situation (#89 tier 3; rulebook 18's tackle rework; the human's
    button per move is #178). Locked 2026-11-16 (02 2a); per-move definitions: Not set (the Tackling Bible, #179). **Audit: pending.**

## 6. Receiving
- **Catching** (`catching`; the sim's `hands`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Hands: securing a catchable ball on the routine catch, with no hit coming and nothing acrobatic
    needed. Not catch in traffic (a hit coming), not acrobatic catch (off target, acrobatic), not ball tracking
    (adjusting to the deep ball), not returns (fielding kicks, its own rating since #89 T3-31).
  - **Who carries it.** Everyone; read for whoever the ball is thrown to, a QB or lineman on a trick play included.
    Staff carry it (#163).
  - **Was.** 0.94 + 0.05 × hands less the costs: a clean ball dropped 1 / 2.25 / 3.5 / 4.5% at 99 / 75 / 50 / 30,
    nearly flat. Published drop rates on catchable targets (PFF) run about 1.3% for the best receivers' seasons to
    about 10% for the worst of the top ones, the extremes 17–20%.
  - **Standard.** A clean-ball drop rate by catching, continuous (no flat top or floor), [Tunable]:

    | Catching | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Drops a clean ball | 2% | 5% | 9% | 14% |

    The other costs (traffic, placement, depth, the pin) stack on top as today. Re-calibrate completion rate (about
    66%) and the drop rate on catchable targets against published figures.
  - **No lapse.** Concentration is cut (Rob 2026-12-08); nothing else lowers catching for a snap.
  - **Creation.** Receiving's technical roll (Part 12); hand size shapes it at creation (Locked 2026-12-06).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** The routine catch. A hit coming: catch in traffic; off target or acrobatic: acrobatic catch;
    adjusting deep: ball tracking; kicks: returns.
  - **Scouting.** Read from tape, and the gauntlet drill: **"Reliable hands"** (+3–5), **"Natural hands catcher"**
    (+6), **"Elite hands"** (elite), **"Body catcher"** (−3–5), **"Drops the easy ones"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Catch in traffic** (`catch_in_traffic`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Securing the ball when a defender attacks the catch: against his hit, his break-up through the
    hands or his interception attempt; holding on through contact. Not the high point (reach, the jump, timing,
    answering the swat: acrobatic catch), not the routine catch (catching), not adjusting deep (ball tracking), not
    his willingness to go over the middle (the tendency).
  - **Who carries it.** Everyone; read for whoever the ball is thrown to. Staff carry it (#163).
  - **Was.** Two gentle reads: the breakup or hit roll × (1 − 1.2 × (r − 0.75)) and the contest's cost (a 99 cut it
    about 20% from a 75); only a zone defender could hit; ball skills stood in when not sent.
  - **The defender's three options** (new; a weighted pick, never fixed):
    - **Play the ball (interception):** mostly in phase, rarely from behind; leaned by ball hawk; reads interceptions.
    - **Break it up**, its form set by position and blended between: **in phase or level** he swats it before the
      hands (his reach counts: height, arm length, his jump; the receiver answers with acrobatic catch and his
      reach); **behind him** he reaches around and through the hands (the receiver answers with catch in traffic).
      Reads pass breakups. The user's break-up button picks the form from position; his timing replaces the roll.
    - **Hit him:** times the hit to knock it loose, or wraps him as it arrives; leaned by hit-or-wrap and position
      (a safety driving downhill hits more), and toward the wrap when his closing speed is low. Reads hit power, or
      tackling for the wrap.
  - **The cost of a failed attempt** (Rob 2026-12-08), weighed in his pick:
    - **Missed pick:** he lunged or dove for the ball, so no tackle attempt. A lunge (ball within reach) leaves him off
      balance about 0.8 s; a dive (beyond reach, more reach for the pick; ball hawk leans to it) leaves him on the
      ground about 1.5 s.
    - **Failed break-up:** his tackle comes late and reaching: wrap ×0.5, miss +0.10 on that attempt.
    - **The hit held:** the hit is the tackle; the big hit's own miss risk as today.
    - He leans away from the pick in the open field with nobody behind him or on third down short of the sticks,
      toward it with help behind him or a ball hawk (situations: #177).
  - **Catch in traffic against each:** against the pick he fights for it (some picks become incompletions or
    catches); against the break-up through the hands he keeps his hands on it; against the hit he holds on.
  - **The jolt** (Rob 2026-12-08): closing speed (how fast they come together along the line between them, from
    either man's running) × the defender's share of their combined weight (his ÷ both). A receiver running into a
    still linebacker takes a big jolt; running away from a chaser a light one. A hit he doesn't see (from behind, his
    blind side) ×1.2. The knock-loose chance scales smoothly with the jolt against catch in traffic: a soft hit rarely
    jars it, never never.
  - **Boxing out:** Locked 2026-12-09, its own entry (next): who's in phase sets the defender's options here.
  - **Two or more defenders** (Rob 2026-12-08; written in full under acrobatic catch): each acts in arrival order and
    the receiver must beat each; one plays the ball, one plays the man (a lean); tipped balls picked about 10%.
  - **The rating's own share**, everything else even, **to be tuned**: wins a contested ball 62 / 46 / 32 / 22% at
    99 / 75 / 50 / 30; continuous curves, no flat tops or floors. Calibrate to the contested catch rate (about 46%,
    2022), passes defensed (about 11% of attempts), interceptions (about 2.3%) and middle throws picked about 4× as
    often at depth.
  - **Over the middle.** The tendency stays willingness: brave, he takes the full contest and the hit (more injury
    exposure); shy, he gives up some catches (contest cost × up to 1.2) to avoid it. The middle's danger is the
    physics: more defenders, safeties downhill, more picks. The tendency itself is ruled with the tendencies; the
    injury exposure with the injury list update.
  - **Creation.** Receiving's technical roll (Part 12). The ball-skills fallback is dropped.
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **Scouting.** No drill; read from tape: **"Strong hands in traffic"** (+3–5), **"Holds on through contact"**
    (+6), **"Catches through anything"** (elite), **"Loses it to the punch"** (−3–5), **"Drops it when hit"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number. All numbers are [Tunable].
  - Code changes: proposals/184-code-changes.md.
- **Boxing out** (a mechanic, no rating of its own). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** With the ball in the air, the two nearest where it comes down fight for position: who is between
    the other man and the ball. Both ways: a receiver shielding on a curl, a corner on top of a fade or undercutting.
    Not the catch (catch in traffic), not going up for it (acrobatic catch, the capsules' catch reach). The last step
    of the physical side of routes: release, then hand fighting against route squeeze, then this.
  - **When.** The two within about 1 m of each other and about 1.5 m of where the ball comes down, with about
    0.3–0.5 s left, and neither clearly in front (over about 0.5 m ahead along the ball's line). Clearly in front
    already has position: no contest.
  - **The contest.** Every 0.1 s until the ball arrives (3–5 contests), so position can swing; the last one counts.
    Each reads **hand fighting against route squeeze** (about 50%), **strength × weight** (the pile's physics; mass
    at contact is allowed, the size ruling under arm length) (about 30%) and **balance** holding his feet (about 20%).
    **Height and arm length are not in it:** reaching for the ball is the catch's.
  - **Results**, when the ball arrives, same size, other ratings 75, against a 75 route squeezer ([Design target]: the 0.1 s
    contests under it are the [Tunable]; each 10 lb of weight difference about 2 points):

    | Hand fighting | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Receiver in phase** (between the defender and the ball: shielding) | 70% | 50% | 32% | 20% |
    | **Even** (a straight contested ball) | 18% | 25% | 28% | 27% |
    | **Defender in phase** (level or ahead on the ball's line: plays the ball) | 12% | 25% | 40% | 53% |

  - **What it decides:** the defender's options in catch in traffic. Receiver in phase: the defender plays through
    the hands or the man (his pick chance down, his pass interference risk up). Even: a straight contested ball.
    Defender in phase: he can play the ball (breakup and pick up). **Replaces** the short-throw catch window (routes,
    item 5), not stacked.
  - **Penalties.** A shove to win position can draw offensive or defensive pass interference, read from penalty
    proneness: to define in the Rules of the Game Bible.
  - **No creation, scouting or display of its own:** it reads the ratings above.
  - Code changes: proposals/184-code-changes.md.
- **Acrobatic catch** (`acrobatic_catch`; was spectacular catch, renamed Rob 2026-12-08; the sim's receiver
  `ball_skills`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Securing the ball at the edge of his body: off target (behind, low, high, wide), at full
    extension, diving, one-handed, at the top of his jump, toe-tapping at the sideline. It answers the defender's
    **swat**: coming down with the ball at the high point before the hand gets there, or through the deflection. Not
    the routine catch (catching), not holding through a hit or a punch through the hands (catch in traffic), not
    getting there (reach is geometry: height, arm length, jumping; timing the jump and the deep adjustment are ball
    tracking's).
  - **Who carries it.** Everyone; read for whoever the ball is thrown to. Staff carry it (#163).
  - **Was.** The off-target and adjustment costs × (1 − 1.2 × (r − 0.75)), and small: a ball at the edge of his 1.15 m
    reach cost 0.07, so a 30 held it about 87%. The high point a flat "who jumps higher" multiplier (kJumpEdge,
    kJumpSwat). The sideline a flat half meter.
  - **Standard: the edge of his reach**, continuous, **to be tuned**:

    | Acrobatic catch | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Half his reach off (a stretch) | 92% | 84% | 72% | 60% |
    | At full extension (a lunge or dive) | 70% | 45% | 25% | 12% |

    Catching sets the clean ball at his body; traffic, the hit and the pin stack on top.
  - **The high point** (replaces kJumpEdge and kJumpSwat, as jumping's ruling set out). **Top reach** = standing reach
    (0.82 × height + arm length) + vertical × timing (ball tracking: about 95% of his vertical at 99, 85% at 75, 70%
    at 50, 55% at 30). A ball above a man's top reach he can't touch (physics). When both can reach it, no one wins
    outright: the defender's swat (pass breakups) meets the receiver's acrobatic catch, a base of 62 / 46 / 32 / 22%
    at 99 / 75 / 50 / 30 against a 75, about **2.5 points per inch** of reach margin near even, tapering (never 0 or
    100). Examples (6'4", 34" arms, 36" vertical WR; 5'11", 31" arms, 38" vertical CB; 75s): both timed well, +5.4"
    → about 59%; the WR mistimes (tracking 40), −2.9" → about 39%; even reach, WR 99 → 62%, CB 99 → 31%; the ball at
    124", over the CB → the WR alone near full extension, about 75%; over both → incomplete; +5.4" with WR 90 vs CB
    60 → about 72%.
  - **Two or more defenders at the catch point** (Rob 2026-12-08; for catch in traffic too). Each man within reach
    makes his own choice (play the ball, break it up, hit), resolved in **arrival order**; the receiver must beat each
    (his chance about the product). **One plays the ball, one plays the man** (the bracket coaching point, a lean: the
    first goes for the ball, the second leans to the hit; the first hits, the second leans to the ball). At the high
    point both top reaches count: the higher swats, the second adds a crowding lean (about −5 points). A swat or
    break-up off one can be picked by the other: today's tip pick (kTipInt, about 4.5%) rises to about 10% with two
    there. Failed-attempt costs apply to each (a second man who misses a pick is out of the tackle too). Examples
    (75s): curl, CB through the hands then LB hit, 54% × 85% ≈ 46%; seam, S1 swat then S2 downhill, 46% × 70% ≈ 32%;
    bracket, CB pick try then S hit, 85% × 70% ≈ 60% of the throws he gets hands on; the seam with 99s ≈ 53%.
    Calibrate against published double-coverage completion rates (research at tuning).
  - **The sideline toe tap.** Both feet in on a ball near the line: 95 / 85 / 70 / 55% at 99 / 75 / 50 / 30
    (replaces the flat half meter).
  - **Creation.** Receiving's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** The ball at the edge of his body and the high point against the swat.
  - **Scouting.** No drill; read from tape: **"Adjusts to bad balls"** (+3–5), **"Makes the circus catch"** (+6),
    **"80-20 ball winner"** (elite), **"Loses 50-50 balls"** (−3–5), **"Only catches it in stride"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number. All numbers are [Tunable].
  - Code changes: proposals/184-code-changes.md.
- **Ball tracking** (`ball_tracking`). Adjusting to the deep ball in the air. Locked 2026-11-23 (#89). **Parked
  2026-12-08** (Rob) until the Passing Scheme Bible's review of the catch's costs: the placement cost, the adjustment
  cost and speed after the catch get a full review and rework there (routes-bible.md, "To expand: the catch's
  costs"). The draft shown that day, as a starting point: he misjudges the landing spot (±0.3 / 0.8 / 1.5 / 2.2 m at
  99 / 75 / 50 / 30 on a deep ball, scaled by air time, shrinking as the ball comes down; a late correction costs
  speed and the adjustment); tracking read on every throw (the 15 m switch cut, trigger keeping the reaction);
  defenders reading it when they play the ball; timing the jump built as Locked (95 / 85 / 70 / 55% of his
  vertical); scout lines "Tracks the ball well", "Finds it over the shoulder", "Elite ball tracker", "Loses it in the
  air", "Can't find the deep ball".
- **Short routes, medium routes, deep routes** (`short_routes`, `medium_routes`, `deep_routes`). **Locked
  2026-12-08** (Rob, #184 ruling).
  - **Definition** (2026-12-04, kept). At each depth: sharp breaks, efficient paths, creating separation. The
    technique: not the body (quickness, change of direction), not where (depth and spacing: scheme discipline), not
    reading the coverage (route savvy's options, reading the defense).
  - **Who carries them.** Everyone; read for whoever runs a route, backs and tight ends included. Staff carry them
    (#163).
  - **Which depth.** The break's **actual depth on the play** (short under 10 yd, medium 10–19, deep 20+, accuracy's
    bands), not the route type; a vertical with no break reads deep; flats, screens and swings short.
  - **The effects**, each [Tunable], all continuous (no clamps):
    1. **Speed into the break:** he keeps more speed as he cuts (top × (0.25 + 0.75 × the turn's cosine + 0.25 ×
       rating) today: 50 / 44 / 38 / 33% of top on a 90 deg cut). Kept.
    2. **Plant force at the break:** a sharper cut (× (1 + 0.6 × rating) today). Kept.
    3. **Turn rate:** how fast he swings his path, read from **the route's own depth** (today the three's average).
    4. **The defender's reaction to the break: dormant** (set to zero; Rob 2026-12-08: a route rating never makes a
       defender react worse). **The first thing to switch on if the defense is too good**; the first to reduce if
       receivers are too good.
    5. **The short-throw catch window:** replaced by **boxing out** (Locked 2026-12-09), not stacked.
    6. **Catching in stride:** kept, [Tunable] (the flat bottom below about 55 made continuous); how much speed any
       catch costs is the Passing Scheme Bible's rework of the catch's costs.
  - **Route savvy** (Passing Scheme Bible): the savvy version at **60 / 40 / 17 / 5%** at 99 / 75 / 50 / 30 (Rob 2026-12-08: cut from 90 / 60 / 25 / 8 so even a 99 runs the plain route often) by his
    rating at that depth (replaces #175's 50 / 70 / 90). **Savvy is design, not fakes** (Rob 2026-12-08): each is a
    real change in path, footwork or speed, and the defender reacts with his own ratings. No savvy on the slant (its
    edge is release) or the stick-nod.
  - **Checked against real football** [Calibration metric]: Separation at the throw and at the catch by depth against published tracking figures (about 3 yd
    at the catch, league).
  - **Creation.** Each depth its **own random technical roll** (Part 12), independent; no body leans (Rob 2026-12-08:
    quick receivers who can't run short routes, slow ones who stack well). **To test:** outliers (extreme gaps between
    depths).
  - **How they move.** The technical column; chemistry moves short and medium; fatigue (physical), momentum, rust.
  - **One owner.** Running the route. Release: release; the downfield hand fight: hand fighting; reading coverage:
    reading the defense.
  - **Scouting.** No drill; read from tape. **Short:** "Sharp underneath" (+3–5), "Separates underneath" (+6),
    "Elite short route runner" (elite), "Rounds off his short breaks" (−3–5), "Can't separate underneath" (−6).
    **Medium:** "Clean intermediate routes", "Wins at the break", "Elite intermediate route runner", "Drifts on his
    breaks", "Easy to sit on". **Deep:** "Stacks defenders", "Gets on top", "Elite vertical route runner",
    "Telegraphs the deep route", "Never gets on top".
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number for each depth.
  - Code changes: proposals/184-code-changes.md.
- **Release** (`release`). **Locked 2026-12-08** (Rob, #184 ruling).
  - **Definition.** Getting off the line against a jam: beating it with feet and hands in the first 5 yd, and
    **winning the side of the defender his route needs** (inside leverage on the slant, whose edge now comes from
    here; outside on the fade). Not downfield contact (hand fighting), not speed, not the route itself.
  - **Who carries it.** Everyone; read for whoever releases into a route against a jam, tight ends and backs
    included. Staff carry it (#163).
  - **Was.** Man press only: a whiff roll (flat below about 57) and a mild delay; the release side never read.
  - **Standard: one contest at the line**, his release against the defender's **press**, five outcomes, against a
    75 presser (rows rounded), every number [Tunable]:

    | Release | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Corner beaten** (the whiff: turned around, a 2–4 yd head start) | 15% | 4% | 0.8% | 0.3% |
    | **Clean** (no hands landed, wins his side, the corner trails) | 14% | 7% | 3% | 1% |
    | **Solid** (hands on him, keeps his side, about 0.1 s lost) | 45% | 40% | 30% | 22% |
    | **Jammed** (held about 0.3 s, his side a coin flip) | 22% | 37% | 46% | 48% |
    | **Rerouted** (loses his side, about 0.4 s lost) | 4% | 12% | 20% | 29% |

    Most snaps are solid or jammed (no roller coaster); the whiff is steep at the extremes (Rob 2026-12-08: an
    average corner pressing the league's best releaser is a huge gamble, about 1 snap in 7; a 50 release almost never
    punishes press). The defender's press shifts the table the other way. **The side is real geometry:** keeping it
    gives the slant its inside leverage; losing it leaves the defender there (a tighter window, a fade pinned).
  - **Every jam in the first 5 yd** (Rob 2026-12-08): man press, the Cover 2 corner's re-route, a linebacker or
    safety collisioning a tight end or a back releasing; each the same contest against that defender's press. The
    zone jams and collisions are new defensive behavior (when a zone defender jams, how long before he drops).
  - **Creation.** Receiving's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** The first 5 yd against a jam. Downfield contact: hand fighting.
  - **Scouting.** No drill; read from tape and one-on-ones: **"Clean off the line"** (+3–5), **"Beats press"** (+6),
    **"Elite release package"** (elite), **"Struggles with press"** (−3–5), **"Gets jammed up at the line"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Hand fighting** (`hand_fighting`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Beating a defender's hands downfield, after the line: he swipes, clubs and rips the hands off,
    keeps his track and works back to his landmark. Counters route squeeze. Not the jam in the first 5 yd
    (release), not the break or getting on top (route running; stacking is deep route running's), not the push-off
    (offensive pass interference).
  - **Who carries it.** Everyone; read for whoever has a defender on him downfield (outside, slot, tight ends, backs).
    Staff carry it (#163).
  - **Was** (`coverage.cpp:1012`). Man on verticals only; the defender's chance held between 5% and 90%; any win a
    93% cap (88% pinned at the sideline); the ride always toward the sideline; an unsent squeeze never contested.
  - **Standard: a contest every 0.5 s on the stem**, five outcomes, against a 75 route squeezer (rows rounded), no
    clamps, every number [Tunable]:

    | Hand fighting | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Breaks free** (clubs the hands off; the defender loses a step, about 0.2 s; no contests until he's back within 1.6 m) | 10% | 3% | 1% | 0.3% |
    | **Clean** (no hands land; full speed) | 78% | 57% | 34% | 19.7% |
    | **Hands on** (capped at 97% of the defender's speed) | 8% | 24% | 33% | 34% |
    | **Ridden** (capped at 93%, about 0.3 yd off his track) | 3% | 12% | 22% | 30% |
    | **Smothered** (capped at 88%, about 0.6 yd off his track) | 1% | 4% | 10% | 16% |

    A cap lasts until the next contest, the break, the throw, or the two coming apart. The defender's route squeeze
    shifts the table the other way. Breaks free is a lost step, not a cap (Rob 2026-12-09: kept as is). Tuned over
    the whole route against how often deep balls are contested, not per contest. The contact distance is the same
    for everyone, like the jam (arm length).
  - **Smothered is the major suppression anywhere** (Rob 2026-12-09): outside, with the sideline near, it pins him
    (the fade loses its room); in the slot it hampers him (slow, late, off his landmark).
  - **The push follows the defender's leverage** (Rob 2026-12-09): outside leverage funnels him inside into the help
    (a smothered go ends a yard inside, running at the middle safety); inside leverage pushes him out. A push toward
    the sideline can't move him past the room left.
  - **Working back to his landmark** (Rob 2026-12-09). No recovery while capped; a Clean contest takes back about
    0.3 yd, Breaks free about 0.6 yd, open running about 0.3 yd per 0.5 s. He breaks from wherever he is at the
    break: late suppression hurts most (a dig pushed out crosses longer and arrives late, deeper under the drops).
    Repeated losses add up ("Pushed off his route"). **The squeezed fade's sideline conversion** (a back-shoulder
    stop) is a drawn route option, to define in the Passing Scheme with the back-shoulder throw (Offense Bible).
  - **Where it applies.** Every route from the end of release (about 5 yd) to the break: a go about 4–6 contests, a
    dig 2–3, slants, hitches and quick outs none. Man, match, or a zone defender carrying him through his area (Rob
    2026-12-09); not a zone defender sitting and reading the QB. The trigger: within 1.6 m, the receiver going
    downfield at 70%+ of his top speed (a throttled stem doesn't fight). The break ends it; contact after it is
    catch in traffic and boxing out.
  - **Creation.** Receiving's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** Downfield contact on the stem. The jam: release; getting on top: route running.
  - **Scouting.** No drill; read from tape and one-on-ones: **"Fights through contact"** (+3–5), **"Wins the hand
    fight"** (+6), **"Elite hand fighter"** (elite), **"Gets ridden downfield"** (−3–5), **"Pushed off his route"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
  - **Boxing out:** Locked 2026-12-09, its own entry under Receiving (after catch in traffic).

## 7. Blocking
- **One counter for each rush rating** (Rob 2026-12-09): **power rush** (bull, long arm, push-pull, hump, speed to
  power) is countered by **pass block power**; **speed rush** (the arc, bend and the dip, dip and rip, ghost, stutter)
  by **pass block footwork**; **technique rush** (swim, spin, club, rip, chops and swipes, snatch-trap) by **pass block
  technique**. Anchor holds the ground once he's driven back (against a bull: power first, then anchor). The move
  inventory: Defense Bible, To define.
- **A block needs position, not proximity** (Rob 2026-12-09, Locked in the Game Day Bodies Bible: blocking-contact.md).
  Contact is momentum first and ratings second, recomputed every tick: square contact fights, angled contact rides,
  glancing contact deflects; leaving a block is easy, getting through one is hard. Footwork stops the run-by,
  technique keeps him attached and square, power drives him (straight back or on a diagonal).
- **No squeeze on line ratings** (Rob 2026-12-09): the line contest's compression above 75 (99 played as 89) is
  removed for every line rating, both sides; ratings reach the line at face value.
- **Pass block power** (`pass_block_power`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** The punch: the strike that stops a rusher's charge early, knocks him off his path, and breaks
    up power moves (bull, long arm). Not holding ground (anchor), not hand placement and timing (pass block
    technique), not the set and the slide (pass block footwork).
  - **Who carries it.** Everyone; read for whoever pass blocks (linemen, tight ends, backs, fullbacks). Staff carry
    it (#163).
  - **Was** (`drill.cpp`): punch force 1300 N × (1 + 1.6 × (power − 0.75)), no floor (negative below about 12: a
    pull); a counter bonus against swim and long arm; a back's strength (strength + power) / 2 + 5, power counted
    twice; read through the line squeeze (99 as 89).
  - **Standard**, every number [Tunable]:

    | Pass block power | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Punch force (× 1300 N) | 1.35 | 1.0 | 0.7 | 0.5 |
    | Counter roll against power moves (points) | +20 | 0 | −18 | −30 |
    | ...the chance to stop a 75's bull or long arm, read in time | about 54% | about 34% | about 16% | about 4% |

    Continuous with a positive floor (a weak punch never pulls). **When** he punches stays technique's (hands and
    timing); power sets what a landed punch does: a stopped bull, a long arm knocked off and the rusher staggered.
    The rusher's power rush shifts the chance the other way. **The hands-out window stays:** a missed or
    overextended punch leaves him open to a swim.
  - **A back's strength is just his strength** (Rob 2026-12-09); power is only his punch.
  - **No size:** height and arm length play no part (arm length's ruling); weight only through the body's mass.
  - **Creation.** Blocking's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** The punch and the counter to power moves. Holding ground: anchor.
  - **Scouting.** No drill; read from tape: **"Heavy hands"** (+3–5), **"Stops rushers cold"** (+6), **"Knock-back
    punch"** (elite), **"Light punch"** (−3–5), **"No pop in his hands"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - **Found in the review:** pickups used the center's ratings (sent to Tweaks and fixes as F20); the full-slide
    back, the chip, a back's footwork, anchor off against edge rushers (Offense Bible, Protection); a blitzer's speed
    rush and get-off, the rush style by alignment, the stunt's loop (Defense Bible, Pass Rush).
  - Code changes: proposals/184-code-changes.md.
- **Pass block technique** (`pass_block_technique`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Hands and timing in pass protection: winning first contact with inside hands, punching at the
    right moment, staying square, mirroring. Counters technique rush moves (swim, spin, club, rip, chops and swipes,
    snatch-trap). Not how hard the punch lands (pass block power), not the set (pass block footwork), not holding
    ground (anchor).
  - **Who carries it.** Everyone; read for whoever pass blocks. Staff carry it (#163).
  - **Was** (`drill.cpp`, through the line squeeze): first contact technique against technique rush ± 0.3 at
    random (a 30 never won it), the speed rusher tilting it on the edge; a counter bonus against every move, held
    between 5% and 95%; the random punch 1.2% a tick for everyone; a "finesse" average read for no effect.
  - **Standard**, every number [Tunable]:

    | Pass block technique | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Wins first contact (against a 75 technique rusher) | 85% | 50% | 15% | 5% |
    | Counter roll against technique moves (points) | +20 | 0 | −18 | −30 |
    | ...the chance to stop a 75's swim, spin or club, read in time | about 54% | about 34% | about 16% | about 4% |

    First contact is a curve: winning it gives inside hands (a firmer grip, more force to break it) and the punch.
    **Its counter covers technique moves only** (power moves are power's, speed moves footwork's). **Speed rush
    leaves the first hand fight** (Rob 2026-12-09): the speed rusher's edge is the arc, against footwork.
  - **Timing is technique's** (Rob 2026-12-09): winning first contact brings the punch; the random punch reads
    technique (a good technician punches as the rusher commits; a poor one throws more early punches and leaves his
    hands out to be swum). Power sets how hard it lands.
  - **Pad level** stays (lower pads, a mild leverage edge, continuous). The unused finesse average is cut.
  - **Creation.** Blocking's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** First contact, timing, and the counter to technique moves.
  - **Scouting.** No drill; read from tape: **"Quick, accurate hands"** (+3–5), **"Wins the hand fight"** (+6),
    **"Elite hand technician"** (elite), **"Late with his hands"** (−3–5), **"Gets swum and spun"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Pass block footwork** (`pass_block_footwork`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** The set and the kick slide: depth and width off the snap to cut off the corner, balance while
    sliding, redirecting; his grip on the ground. Counters speed rush (the arc, bend and the dip, dip and rip, the
    ghost, the stutter). Not hands and timing (technique), not the punch (power), not holding ground once driven back
    (anchor).
  - **Who carries it.** Everyone; read for whoever pass blocks. Staff carry it (#163).
  - **Was.** Grip (traction 0.9 + 0.4 × footwork, capping his push and anchor) and turn rate (6 + 8 × footwork) for
    the five linemen only; read by the chip, slide and Cover 0 decisions and the screen escort. **No answer to speed
    rush**, which multiplied the edge rusher's drive; an interior rusher's speed rush did nothing; a back's or tight
    end's footwork never reached his body.
  - **Standard: the race to the corner.** One contest when an edge rusher speed-rushes: footwork against speed rush,
    their real speed still in the physics. One continuous margin at the corner; the rows are its bands. Against a 75
    speed rusher, [Design target]:

    | Pass block footwork | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Cuts him off** (wide and deep, past the QB) | 30% | 12% | 5% | 2% |
    | **Wins the corner** (sets on his path; the arc is stopped) | 35% | 28% | 18% | 10% |
    | **Even** (they meet at the corner) | 25% | 35% | 35% | 30% |
    | **On his hip** (the rusher half a step ahead) | 8% | 18% | 27% | 33% |
    | **Beaten clean** (turns the corner flat; the tackle lunges, his holding chance up) | 2% | 7% | 15% | 25% |

    The rusher's speed rush shifts it the other way.
  - **What follows is the rusher's next move** (Rob 2026-12-09), each to its pair: cut off or the corner won, he
    converts (speed to power: power against power, then anchor; an inside counter: technique against technique) or
    keeps running and ends up deep. **Not out of the play:** he turns back (change of direction; motor is the
    effort) and the tackle stays on him; a new engagement, or a late threat (a QB holding or drifting walks into
    him; one stepping up leaves him chasing). Even: the same choices, or a dip or dip and rip (footwork's counter).
    On his hip: he finishes the bend; the tackle's recovery is footwork again; pressure late. **The tackle's position
    carries over:** set wide and moving, speed to power hits him harder; turned on the hip, an inside counter is
    easier to stop ([Tunable]). Blocks break and re-form until the ball is out or the play ends.
  - **Inside: the race to the gap** (Rob 2026-12-09): a guard or center setting short against a quick interior
    rusher (across his face or into the gap before he's set). **Its own four bands** (Rob 2026-12-09, with speed
    rush): walled off / even / half a man / through clean (the table under speed rush); no corner to lose inside.
  - **Get-off sets the head start** (Rob 2026-12-09; get-off Locked 2026-12-09): the rusher's snap lag against the
    line's 0.05 s on the count feeds both races, edge and inside, through the physics alone.
  - **Against speed moves** (dip, dip and rip, ghost, stutter, when built): a counter roll **+20 / 0 / −18 / −30**
    points at 99 / 75 / 50 / 30, about **54 / 34 / 16 / 4%** to stop a 75's move read in time (the same shape as power
    and technique).
  - **Grip and turn rate stay**, continuous. **Backs and tight ends** (Rob 2026-12-09): when they pass block, their
    footwork sets their grip and turn rate (every person on his own card).
  - **Creation.** Blocking's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical, as today: it's his feet), momentum and rust.
  - **One owner.** The set, the race, and the counter to speed moves.
  - **Scouting.** No drill; read from tape: **"Smooth kick slide"** (+3–5), **"Cuts off the edge"** (+6), **"Elite
    pass set"** (elite), **"Late out of his stance"** (−3–5), **"Beaten around the corner"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **One counter for each run rating** (Rob 2026-12-09, approved with run block power): **run block power** (the push) against **anchor**; **run
  block technique** (hands, leverage, sustaining) against **block shedding**; **run block footwork** (zone steps,
  reach blocks, angles, pulls: position) against **get-off** on the line and **reading the offense and trigger** off
  the ball (crossing his face, penetrating, scraping over a climber), body ratings (quickness, speed) in the physics
  (Rob 2026-12-09, with run block footwork). Every in-line block runs in these phases: footwork gets there on the right angle, technique lands and
  sustains, power moves him.
- **Run block power** (`run_block_power`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Driving a defender off the ball: the push that moves the line of scrimmage, and the strike at
    contact. Not staying on the block (run block technique), not position and the gap (run block footwork), not
    blocks in space (blocking in space).
  - **Who carries it.** Everyone; read for whoever run blocks in line (linemen, tight ends, fullbacks, pullers).
    Staff carry it (#163).
  - **Was** (`drill.cpp`): only in the engage roll (penetration, late shed or held all play), weighted about twice
    strength; the physical drive from strength alone; a held defender's push a flat 0.45; the defender's anchor half
    of one roll term, no physical effect; kick-outs and traps no power at all.
  - **Standard: the push.** One margin, run block power against the defender's **anchor**, strength and weight under
    it in the physics; how far the line moves in five bands. Against a 75 anchor, [Design target]:

    | Run block power | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Drives him off** (defender back 2+ yd) | 15% | 6% | 2% | 1% |
    | **Moves him** (defender back 1–2 yd) | 35% | 24% | 14% | 8% |
    | **Stalemate** (neither moves) | 37% | 40% | 38% | 33% |
    | **Gives ground** (blocker back about a step: the hole tightens from behind) | 10% | 20% | 28% | 30% |
    | **Knocked back** (blocker driven 1+ yd into the backfield: the pile backs into the runner) | 3% | 10% | 18% | 28% |

    The defender's anchor shifts it the other way (a big anchor walks a weak blocker back). Whether the hole is open
    also depends on position (technique and footwork): a stalemate on the right side still leaves a crease.
  - **Power leaves the shed roll** (Rob 2026-12-09): getting off the block is technique against block shedding only.
    The strike at contact stays power's.
  - **Kick-outs and traps** (Rob 2026-12-09): the same three phases: the puller's footwork gets him there on the
    right angle, his technique lands the block, his power kicks the end out (against his anchor).
  - **Double teams:** the combo's push uses both blockers' power against the defender's anchor and double teams;
    defined in the double teams entry (Locked 2026-12-09: the defender's anchor × retention).
  - **No size:** weight only through the body's mass.
  - **Creation.** Blocking's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical: the push is legs), momentum and rust.
  - **One owner.** The push and the strike.
  - **Scouting.** No drill; read from tape: **"Moves people"** (+3–5), **"Drives defenders off the ball"** (+6),
    **"Road grader"** (elite), **"Stalls at contact"** (−3–5), **"Gets knocked back"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - **Found in the review** (to later entries and the own-card item): TE2 and the wing block with TE1's card; a seal
    defender's technique is his shedding − 20; the double's roll reads technique rush, not block shedding; the TE
    seal's penetration stuck at its 2% floor and its shed counting the edge twice; seal blocks never draw holding.
  - Code changes: proposals/184-code-changes.md.
- **Run block technique** (`run_block_technique`). **Locked 2026-12-09** (Rob, #184 ruling); **amended 2026-12-10**
  (Rob, with block shedding: the sustain is time to get off, finishing is sealing).
  - **Definition.** Hands, leverage and sustaining in run blocking: landing inside hands, keeping the defender
    engaged and steering him, finishing the block. Against **block shedding** (the run pairing). Not the push (run
    block power), not getting there or the gap (run block footwork), not blocks in space (blocking in space).
  - **Who carries it.** Everyone; read for whoever run blocks in line, and linemen climbing to the second level.
    Staff carry it (#163).
  - **Was** (`drill.cpp`, `passplay.cpp`): half of the one engage roll (penetration, late shed or held all play)
    mixed with power, strength and anchor; first contact technique against shedding ± 0.3 at random (a hard floor);
    a "hold" value (technique and strength against shedding and strength) setting the blocked defender's arm tackle;
    climbing rolled footwork and technique together against a linebacker's speed and shedding (3%–70%).
  - **Standard: the sustain** (amended 2026-12-10). One contest, technique against block shedding, as a **chance on
    every tick** while engaged ([Tunable]). Time until the defender gets off, against a 75 shedder,
    [Design target]:

    | Run block technique | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Off by 0.5 s | 3% | 9% | 16% | 24% |
    | Off by 1 s | 12% | 28% | 40% | 52% |
    | Off by 2 s | 30% | 50% | 62% | 74% |
    | Off by 3 s | 45% | 65% | 76% | 86% |
    | Still blocked at 3 s | 55% | 35% | 24% | 14% |

    The defender's block shedding shifts it the other way (block shedding's table). **What the time means comes from
    the play** (block shedding). **Seals him** (his body between the defender and the runner's path, while engaged)
    on a straight drive block: 20 / 8 / 3 / 1% at 99 / 75 / 50 / 30, [Design target] (was "finishes him");
    **a designed angle adds to it** (down block, reach, kick-out: from blocking contact's angle, the ride and the side
    hit; the bonus [Tunable]). **Driven off the ball** is run block power's push, not technique's.
  - **First contact** as in pass blocking (Rob 2026-12-09): about 85 / 50 / 15 / 5% at 99 / 75 / 50 / 30 against a
    75 shedder; inside hands shift the sustain his way.
  - **The sustain replaces** the engage roll's shed and the "hold" value: sustained, the defender can barely reach the
    runner; a shed as the runner passes gives at most an arm tackle.
  - **Climbing** in phases: footwork gets him there, technique lands and sustains the linebacker.
  - **Penetration** before the block forms is footwork's (against get-off and quickness).
  - **Holding:** when he's losing the sustain a beaten blocker may grab, read from penalty proneness.
  - **Pad level** stays (a mild leverage edge, continuous).
  - **Creation.** Blocking's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** Staying on the block.
  - **Scouting.** No drill; read from tape: **"Strong hands at the point"** (+3–5), **"Sustains his blocks"** (+6),
    **"Finishes every block"** (elite), **"Loses his grip"** (−3–5), **"Defenders slip off him"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Run block footwork** (`run_block_footwork`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Steps and angles in run blocking: the zone step, the reach and the cutoff, the angle on a down
    block, the climb, getting cleanly out of his stance on a pull. Wins **position**. Not staying on the block (run
    block technique), not the push (run block power).
  - **Who carries it.** Everyone; read for whoever run blocks in line, pullers and climbers. Staff carry it (#163).
  - **Was.** Body only (grip, traction 0.9 + 0.4 × footwork capping his push; turn rate); the zone step fixed
    geometry (the same aim and 2.3 m reach for everyone); penetration inside the mixed engage roll; a pull's speed
    from the body alone; averaged with technique in the climb's and the seal's slip rolls.
  - **Standard: the position contest.** One contest at the snap for every in-line block. **Against get-off** on the
    line; **against reading the offense and trigger** off the ball (a linebacker who reads it fast and triggers early
    scrapes over or fits before the climber arrives; a slow or wrong read gives him position); body ratings in the
    physics. **Each block sets its difficulty** (the reach hardest, the drive easiest: Offense Bible, Blocks (TBD)).
    Against a 75 defender on an average block, [Design target]:

    | Run block footwork | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Wins position clean** (on his landmark: the gap sealed where the play wants it) | 25% | 10% | 4% | 2% |
    | **Gets his fit** (on him with the right leverage) | 40% | 30% | 20% | 12% |
    | **Even** (square: the defender can go either way; the runner reads him) | 25% | 33% | 32% | 28% |
    | **Late** (the defender a step ahead: he chases, the hole moves) | 8% | 18% | 26% | 30% |
    | **Beaten** (the defender crosses his face or penetrates: in the backfield) | 2% | 9% | 18% | 28% |

    The defender's ratings shift it the other way; get-off's head start is defined in its own entry.
  - **Penetration is the Beaten band** (Rob 2026-12-09): **the engage roll is gone.** Each part of a run block has
    one owner: footwork position (penetration included), technique staying on (the sustain), power the push.
  - **Pulls:** footwork is how cleanly he gets out of his stance and onto his path: about 0 / 0.05 / 0.12 / 0.2 s
    added at 99 / 75 / 50 / 30 ([Tunable]); body speed carries the rest.
  - **Climbing:** footwork is the angle on the linebacker (arrival); technique then lands and sustains.
  - **Grip and turn rate** stay; the 2.3 m reach stays the same for everyone (contact distances are).
  - **Creation.** Blocking's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical: his feet), momentum and rust.
  - **One owner.** Position on a run block, penetration's answer, the pull's start.
  - **Scouting.** No drill; read from tape: **"Quick first step"** (+3–5), **"Wins his angles"** (+6), **"Elite zone
    blocker"** (elite), **"Late off the ball"** (−3–5), **"Defenders cross his face"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- ~~**Lead block**~~ (`lead_block`). **Cut 2026-12-09** (Rob, #184 ruling). A lead block through the hole is the
  three run phases like any other block: run block footwork to the hole, run block technique to land, run block power
  to move the linebacker. Was: read in one place, the fullback's or leading tight end's slip roll onto his man
  (passplay.cpp:2958-2960, 2979). The lead block's recipe goes to the Offense Bible (Runs and Blocking).
- **Blocking in space** (`blocking_in_space`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** **Footwork and technique in the open** (Rob 2026-12-09): the approach (breaking down under
    control at speed, the angle, mirroring a moving man) and the fit (landing his hands on a moving target). On space
    blocks it **replaces run block footwork and technique**; **power stays run block power** (washing him out is the
    push). Not blocks at the line or through the hole (the run phases).
  - **Which blocks:** **space or in-line is set by block type** (Offense Bible, Blocks (TBD)), not by where it
    happens: a crack on a defensive end lands at the line and is still a space block. Likely space: stalks, cracks,
    screen blocks, returns, a puller turning into the alley, releases to the third level; each block's review decides.
  - **Who carries it.** Everyone; read for whoever makes a space block, linemen on their own card. Staff carry it (#163).
  - **Was** (passplay.cpp:1260-1305, kickplay.cpp:438-461): one roll per defender (a "never let go" chance, else a
    hold length), grip and drive held between fixed limits; linemen in space counted as 0 (only motor mattered); the
    approach read no rating; the wall code overwrote a tight end seal's grip; no holding.
  - **Standard: the approach**, against the defender's block shedding (avoiding the block), both bodies in the
    physics. Against a 75 shedder, [Design target] (blocking contact):

    | Blocking in space | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Square** (on him, with leverage: a clean fit, then a regular block) | 60% | 45% | 32% | 22% |
    | **Gets a piece** (late or off-angle: he slows him; the defender can still work past) | 33% | 40% | 44% | 45% |
    | **Whiffed** (overruns or misses him) | 7% | 15% | 24% | 33% |

  - **It settles into a regular block** (Rob 2026-12-09): about 0.5 s locked, or both slowed ([Tunable]); then run block
    technique against shedding (the sustain) and run block power against anchor (the push). Gets a piece settles
    half-on, leaning toward a shed. A defender who won't take him on never settles: it stays the approach and the
    mirror (Defense Bible: take on or avoid).
  - **Contact is the collision** (blocking contact): momentum plus the pop; the approach trades speed for control.
  - **Returns** keep the coaching edge; **motor** stays as how long he keeps finishing (effort).
  - **Holding** on a whiff and when he's losing the sustain, from penalty proneness.
  - **The tight end seal** is an in-line block; the wall code stops overwriting it.
  - **Creation.** Blocking's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** The approach and the fit in the open.
  - **Scouting.** No drill; read from tape: **"Sustains in space"** (+3–5), **"Walls off defenders"** (+6), **"Elite
    perimeter blocker"** (elite), **"Lunges at defenders"** (−3–5), **"Whiffs in space"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Pass block, Run block** (derived, display only). **Locked 2026-12-09** (Rob, #184 ruling; was 02 2a). The equal
  average of the three pass block ratings, and of the three run block ratings (data/players/ratings.json `derived`,
  as today). **Not included:** blocking in space, anchor, strength, double teams (each shown on its own). **Never
  read** by the sim or the role grades (which phase matters is the role weights' job). Shown through the same
  scouting knowledge as the three under it. **Display:** a number beside the three. No code change.
- Pass plays read the pass set, runs the run set (#89). **Anchor** (Run defence) is not getting pushed back, for
  blockers too.

## 8. Pass rush
- **Speed rush** (`speed_rush`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Winning with speed and bend; the rusher's side of pass block footwork's races. Three parts:
    **(1) the pure bend rush** (no hand move: the race to the corner on the edge, the race to the gap inside);
    **(2) finishing the corner** (the speed he keeps turning to the QB); **(3) speed moves on top** (the dip, dip and
    rip, ghost, stutter). Not power moves (power rush), not hand moves (technique rush), not the first step (get-off),
    not his raw speed (a body rating, in the physics).
  - **Who uses it.** Anyone who rushes; **the rush plan decides when, from his own ratings and body, not his position**
    (Rob 2026-12-09: a blitzing safety on the edge goes to speed; a 250 lb linebacker in the A gap may go to power).
    Staff carry it (#163).
  - **Was.** Edge rushers only: the drive before contact ×(1 + 0.6 × (speed rush − 0.75)); a tilt in the first hand
    fight (removed with pass block technique); no effect inside or for blitzers; no speed moves.
  - **The edge race from his side** (against a 75 pass block footwork; the mirror of footwork's table; a **calibration
    target**):

    | Speed rush | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Cut off** | 2% | 12% | 30% | 45% |
    | **Loses the corner** | 10% | 28% | 35% | 33% |
    | **Even** | 30% | 35% | 25% | 18% |
    | **On his hip** | 33% | 18% | 8% | 3.5% |
    | **Beats him clean** | 25% | 7% | 2% | 0.5% |

  - **The race to the gap** (inside; Rob 2026-12-09: no corner to lose; [Design target]):

    | Speed rush | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Walled off** (the guard square in front of the gap: the rush plan decides what's next) | 15% | 30% | 45% | 58% |
    | **Even** (they meet square: hands and power decide) | 35% | 40% | 38% | 32% |
    | **Half a man** (his shoulder through; the guard on his side: the ride) | 32% | 22% | 13% | 8% |
    | **Through clean** (in the gap before the guard sets: quick pressure up the middle) | 18% | 8% | 4% | 2% |

  - **Finishing the corner** (Rob 2026-12-09): speed kept turning to the QB, about **90 / 80 / 65 / 55%** ([Tunable]) at 99 / 75 /
    50 / 30, his body (change of direction, balance) under it. A great bender flattens to the QB; a stiff one drifts
    wide and gets pushed past even after winning.
  - **Speed moves:** the mirror of footwork's counter: the chance a 75 footwork tackle stops his move, read in time,
    about **16 / 34 / 54 / 66%** at 99 / 75 / 50 / 30 ([Tunable]); speed rush also sets how quickly the move develops.
  - **Get-off** sets the head start (its entry). **Against a double:** scaled by double teams.
  - **Creation.** Pass rush's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** Winning with speed and bend.
  - **Scouting.** No drill; read from tape: **"Bends the edge"** (+3–5), **"Wins with speed"** (+6), **"Elite edge
    bender"** (elite), **"Stiff around the corner"** (−3–5), **"No speed rush"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Power rush** (`power_rush`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Winning with power: the bull, the long arm, the push-pull, the hump, speed to power. He drives the
    blocker back or locks him out, and **sheds off the push**. Answered by pass block power (the punch and its counter)
    first, then the blocker's anchor once the charge lands. Not hand moves (technique rush), not the bend (speed rush),
    not his raw strength (a body rating, which scales it). **Pass only:** a lineman's push on runs is his anchor,
    getting off is block shedding.
  - **Who uses it.** Anyone who rushes; the rush plan picks when, from his ratings and body. Staff carry it (#163).
  - **Was.** Bull and long arm drive and windup read it; a skill term in the counter roll; capped at double teams
    (replaced by retention); push-pull, hump and speed to power not built; the move mix by alignment.
  - **Beating the punch** (the mirror of pass block power's counter): the chance a 75 pass block power stops his
    bull or long arm, read in time, about **16 / 34 / 54 / 66%** at 99 / 75 / 50 / 30 ([Tunable]).
  - **The push and the shed**, against the blocker's anchor (strength and weight underneath). Against a 75 anchor,
    [Design target]:

    | Power rush | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Gets home** (drives him back, then sheds with the push-pull or throws him aside: free to the QB) | 15% | 5% | 2% | 0.5% |
    | **Walks him into the QB** (3+ yd: the pocket collapses) | 20% | 8% | 3% | 1% |
    | **Drives him back** (1–3 yd: the QB has to move) | 35% | 30% | 20% | 13% |
    | **Stalemate** | 22% | 34% | 38% | 38.5% |
    | **Anchored** (stopped at the blocker's set) | 8% | 23% | 37% | 47% |

    Gets home: the blocker leans back against the bull, the rusher pulls him forward and steps past; power rush owns
    that shed. Walks him into the QB: close enough to affect the throw (a hand up, a grab while engaged, forcing the QB
    to climb or escape), his reach from the bodies (blocking contact).
  - **The long arm:** locked out first, the blocker's hands can't land; then the push or the shed as the QB steps up.
    Push-pull, hump and speed to power read it the same way. **Speed to power:** the tackle's position after the race
    carries over (pass block footwork).
  - **Against a double:** scaled by double teams.
  - **Creation.** Pass rush's technical roll (Part 12).
  - **How it moves.** The technical column; **fatigue physical** (the push is legs), momentum and rust.
  - **One owner.** Winning with power, and the shed off the push.
  - **Scouting.** No drill; read from tape: **"Strong bull rush"** (+3–5), **"Collapses the pocket"** (+6), **"Elite
    power rusher"** (elite), **"Stalls at contact"** (−3–5), **"No power in his rush"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Technique rush** (`technique_rush`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Winning with his hands: the swim, spin, club, rip, chop (cross-chop, swipe, scissors) and
    snatch-trap; beating the blocker's hands to get through, or getting off a block he's already in. The mirror of
    pass block technique. Not the bend (speed rush; it sets how fast he's moving into a swim), not the push (power
    rush), not the first step (get-off). **Pass only:** getting off a run block is block shedding.
  - **Who uses it.** Anyone who rushes; the rush plan picks when. Staff carry it (#163).
  - **Was.** A tilt in the first hand fight (removed with pass block technique); a term in the counter roll for hand
    moves; spin and swim built, the rest not.
  - **First contact** (whose hands land first; the mirror of pass block technique's): against a 75 pass block
    technique he wins it **85 / 50 / 15 / 5%** at 99 / 75 / 50 / 30 ([Tunable]).
  - **Beating the counter:** the chance a 75 technique blocker stops his hand move, read in time, about
    **16 / 34 / 54 / 66%** ([Tunable]).
  - **The move's result**, when it isn't stopped, against a 75 pass block technique ([Design target]):

    | Technique rush | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Clean win** (through his hands, free to the QB) | 30% | 12% | 5% | 2% |
    | **Half a man** (an edge on him: the ride, late pressure) | 30% | 25% | 18% | 12% |
    | **Stalled** (the hand fight resets) | 28% | 38% | 40% | 38% |
    | **Stuffed** (the blocker counters: off balance, ground and time lost) | 12% | 25% | 37% | 48% |

  - **Shedding in the pass rush** (Rob 2026-12-09): hand moves from a block he's already in are technique rush's;
    the shed off the push is power rush's; block shedding is not read on a pass.
  - **The spin** also leans on his body (balance, change of direction) in the physics; a failed spin costs the most
    (he gives up his back).
  - **Combinations** (club into rip, chop into swim): a second move after a Stalled result, chosen by the rush plan.
  - **Against a double:** scaled by double teams.
  - **Creation.** Pass rush's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** Winning with his hands, and shedding with them in the pass rush.
  - **Scouting.** No drill; read from tape: **"Active hands"** (+3–5), **"Wins with his hands"** (+6), **"Elite hand
    fighter"** (elite), **"Slow hands"** (−3–5), **"No plan with his hands"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Get-off** (`get_off`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** **Firing off at the snap, a trained line technique** (stance, weight, reacting to the ball
    moving): **his lag from the ball moving to his first step**, nothing after it (Rob 2026-12-09: the snap only).
    Not his burst once moving (acceleration), not reading the play (reading the offense; **trigger stays out of the
    snap**), not top speed. **No timing the count** (none was ever built; #4 only said it isn't a tendency).
  - **Who uses it.** Any defender who **attacks at the snap**: linemen, blitzers, run blitzers, each on his own card.
    Not on offense (acceleration and block footwork own those starts); not coverage players (trigger and
    acceleration). Staff carry it (#163).
  - **Was.** A defensive lineman's get-off filled his footwork slot (traction 0.9 + 0.4 × and turn rate 6 + 8 × in
    every block, drill.cpp:109-114; sim_team.h:296), blitzers' too (passplay.cpp:4625); no reaction at the snap
    (everyone started together); the stunt's loop read speed (pressure.cpp:74).
  - **Standard: the snap lag** ([Tunable]):

    | Get-off | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Lag from the ball moving to his first step | 0.15 s | 0.25 s | 0.35 s | 0.45 s |

    [Calibration metric]: time to cross the line (get-off plus acceleration), against published get-off figures,
    source to find before tuning.
  - **The offense moves on the count** (Rob 2026-12-09): a fixed **0.05 s** lag for every offensive player (a tuning
    value; knowing the count is the team's, not a rating). No silent-count lag: the road edge is momentum's (Game Day
    Bodies: momentum opens leaning to the home team).
  - **The head start is physics alone** (Rob 2026-12-09): the earlier he reaches the meeting point, the less set the
    blocker (caught mid-kick: the race's on-his-hip and beats-him-clean bands; on runs, the Beaten band). No bonus.
  - **The stunt's looper:** get-off sets his start on the loop; acceleration and speed carry him (stunts, twists and
    loops to define, Defense Bible).
  - **Traction and turn rate in blocks** come off get-off: body ratings and the blocking contact rules.
  - **Creation.** Pass rush's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical: explosiveness), momentum and rust.
  - **One owner.** The defender's start at the snap.
  - **Scouting.** No combine drill (the 10-yard split is acceleration's); read from tape: **"Quick off the ball"**
    (+3–5), **"Explodes off the snap"** (+6), **"Elite get-off"** (elite), **"Slow off the snap"** (−3–5), **"Late off
    the ball"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.

## 9. Run defence
- **Block shedding** (`block_shedding`). **Locked 2026-12-10** (Rob, #184 ruling).
  - **Definition.** **Getting off a block to tackle a ball carrier**, and avoiding a block in space. The defender's
    side of run block technique (the sustain) and blocking in space (the approach). Not holding his ground (anchor),
    not seeing the play (reading the offense), **not getting past a blocker to a QB who's still a passer** (speed,
    power and technique rush: the rush gets to the passer, shedding gets to the runner; Rob 2026-12-10).
  - **Who uses it.** Any defender a blocker gets to, each on his own card. Staff carry it (#163).
  - **When it's read.** Whenever he's blocked and his target is a ball carrier: runs, screens, after a completion,
    returns, turnovers, and the QB once he tucks it. **The switch from rushing** comes when the QB **tucks the ball to
    run** (his decision to run, Part 4; rolling out or sliding while still a passer keeps the rush), or the ball is
    caught, handed off, fumbled or intercepted. **He has to see it:** a blocked rusher reads the tuck or the catch
    (reading the offense, 2026-12-10 row), then his trigger lag; until then he's still rushing.
  - **Was** (`drill.cpp`, `passplay.cpp`, `kickplay.cpp`): half of the run engage roll (shedding against the
    blocker's technique, his hold against strength; the shed chance clamped 2%–50%; drill.cpp:567-625); a run's
    hands read his shedding (drill.cpp:594); the wall rolls (passplay.cpp:1265, 1284, 2959) and return blocks
    (kickplay.cpp:438) on speed plus shedding, already ruled out by blocking in space; the blitzer stand-ins
    (passplay.cpp:2968-2969: technique shedding − 20, strength from hit power and shedding).
  - **Standard: the sustain.** A **chance on every tick** while he's engaged, so a longer block gives him more
    chances (the per-tick chance: [Tunable]). Time to get off, against a 75 run block technique,
    [Design target]:

    | Block shedding | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Off by 0.5 s | 24% | 9% | 3% | 1% |
    | Off by 1 s | 50% | 28% | 13% | 7% |
    | Off by 2 s | 75% | 50% | 30% | 18% |
    | Off by 3 s | 88% | 65% | 42% | 28% |
    | Still blocked at 3 s | 12% | 35% | 58% | 72% |

    **What the time means comes from the play** (Rob 2026-12-10): on a dive 1 s is a tackle in the hole; on a toss
    away from him a 3 s block doesn't matter. **The blocker's wins while engaged:** **sealed** (his body between the
    defender and the runner's path: he can't reach the runner until the runner is past unless he works back across;
    run block technique's) and **driven off the ball** (pushed back about 2 yd or more, [Tunable]; run block
    power's push, not a new roll). A shed as the runner passes gives at most an arm tackle (break tackle).
  - **Which side he sheds to** (Rob 2026-12-10; costs are [Tunable]). Before he reads the ball, he plays the
    shoulder his fit sets (the force player keeps his outside arm free; to define with the run fits). Once he reads
    where the runner is going, he sheds toward the ball: his free side is easier, **across the blocker's face costs
    extra**, and that's how blockers seal him. If the play goes away, he sheds and chases (pursuit).
  - **Avoiding a block in space.** The mirror of blocking in space's approach, against a 75 blocking in space,
    [Design target]:

    | Block shedding | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Caught square | 22% | 45% | 60% | 70% |
    | Only gets a piece of him | 45% | 40% | 33% | 26% |
    | Makes him whiff | 33% | 15% | 7% | 4% |

    After about 0.5 s locked on it settles into a regular block and the sustain above.
  - **Doubles:** scaled by double teams. **Holding:** a losing blocker may grab (penalty proneness). **Taking a block
    on or avoiding it:** his fit plus a tendency, Defense Bible, To define.
  - **Creation.** Run defense's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (technical), momentum and rust.
  - **One owner.** Getting off the block to the runner.
  - **Scouting.** No drill; read from tape: **"Gets off blocks"** (+3–5), **"Sheds quickly"** (+6), **"Elite block
    shedder"** (elite), **"Stays blocked"** (−3–5), **"Swallowed by blocks"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Tackling** (`tackling`). Tackles. Locked 2026-11-23 (#89). **Audit: pending.**
- **Hit power** (`hit_power`). Big hits, forced fumbles. Locked 2026-11-23 (#89). **Audit: pending.**
- **Pursuit** (`pursuit`). Angles to the carrier: the ability (motor is the effort). Locked 2026-11-23 (#89). **Audit: pending.**
  - **Takes over reading the carrier** (Rob 2026-12-07, from reading the offense; was Rob 2026-12-05): what arriving
    hot costs him (contact.cpp:36) and seeing a dive is his last chance (contact.cpp:696). Size it at its audit.
- **Anchor** (`anchor`). Not getting pushed back, against **one** blocker: offensive and defensive linemen. The
  skill of not giving ground (pad level, base, sinking the hips); strength makes it work better. Takes over once a
  blocker is being driven into. Locked 2026-11-23 (#89 rounds 1, 3). **Audit: pending.**
- **Double teams** (`double_teams`; data still files it under pass rush). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** **Retention:** how much of his own ratings a defender can still use while two blockers are on
    him (Rob 2026-12-09: a 99 shedder with 50 double teams takes a huge hit; 99 across the board stays very
    effective). Was (#89): holding up against two, unlocking power rush against a double.
  - **Who carries it.** Everyone; read for whoever is doubled. Staff carry it (#163).
  - **Was.** Runs: one roll on the pair's average technique and power against the defender's **technique rush** (a
    bug: not block shedding), the helper with no physics, only the inside zone's guard and center. Passes: flat
    bonuses (+0.25 to the counter roll; the push from the helper's strength alone) and power rush capped at double
    teams (a `min`, a squeeze).
  - **Standard.** While two men are on him, his **anchor, block shedding, power rush, technique rush and speed rush**
    play at a share of their value ([Tunable]):

    | Double teams | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Share of his ratings he keeps** | 90% | 75% | 58% | 45% |

    Always a disadvantage (a 99 keeps 90%): a 99 anchor with 50 double teams holds against two like a 57; with 99,
    like an 89. **Not scaled:** body ratings (they run in the physics, where both blockers already push), get-off (the
    snap comes before the double forms), mental ratings, anything once he's free. **When:** from the second blocker's
    hands landing until it's one on one again (the climber leaves, the helper peels off, he splits them); the blocker
    left then faces his full ratings (why the climb's timing matters). Replaces the power rush cap.
  - **Before the double forms:** the position contest at the snap, the guard's footwork against his get-off at full
    value; a quick defender often penetrates before the combo is a combo.
  - **The offense: no rating of its own** (Rob 2026-12-09): **combined push** (both blockers' power, both bodies in the
    physics; the average of the two) and **combined technique**, the **coordination** (hip to hip, hands together,
    knowing when to climb), leaning toward the weaker partner (about 60/40). The climber's footwork then takes the
    angle on the linebacker.
  - **On a run**, against a 75 defender with 75 double teams, both blockers at the rating shown (both tables a
    [Design target]):

    | Both blockers' power (the push, against anchor × retention) | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Drives him off** (2+ yd) | 44% | 25% | 12% | 6% |
    | **Moves him** (1–2 yd) | 40% | 40% | 33% | 25% |
    | **Stalemate** | 12% | 27% | 37% | 40% |
    | **Gives ground** | 3.5% | 6% | 12% | 18% |
    | **Knocked back** | 0.5% | 2% | 6% | 11% |

    | Both blockers' technique (the coordination, against shedding and speed rush × retention) | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | **Clean exchange** (the climber leaves on time; both blocks land) | 65% | 45% | 28% | 16% |
    | **Climbs a beat late** (the point held; the linebacker free a moment longer) | 20% | 27% | 30% | 30% |
    | **Climbs early** (the guard alone too soon, against full ratings) | 12% | 18% | 24% | 27% |
    | **Split** (he shoots the seam: penetration) | 3% | 10% | 18% | 27% |

    The defender's ratings shift both the other way. Two on one usually wins: even a 99 double teams is moved about
    55% of the time by two 75s (one on one, 30%); what a 99 buys is stalemates, splits and a messy climb.
  - **On a pass:** combined push against his power rush × retention; combined technique for the coordination and for
    when the helper peels off to a looper or a blitzer; technique and speed rush scaled the same (a doubled
    3-technique's dip or ghost through the gap). **The helper gets real hands**, replacing the flat bonuses.
  - **Where doubles happen:** per scheme in the Offense Bible (inside zone combos, gap deuces and down-downs; the
    Blocks (TBD) combo row) and Protection; the answers (two-gapping, splitting, a stunt into the double) in the
    Defense Bible.
  - **Creation.** Run defense's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** What he keeps against two.
  - **Scouting.** No drill; read from tape: **"Holds up against doubles"** (+3–5), **"Eats double teams"** (+6),
    **"Commands a double"** (elite), **"Gets moved by combos"** (−3–5), **"Washed out by doubles"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.

## 10. Coverage
- **Man coverage** (`man_coverage`). **Locked 2026-12-07** (Rob, #184 ruling; closes known gap 13).
  - **Definition.** **Where he is** in man: holding the spot the call wants (the cushion, the leverage, the trail
    on the inside hip), staying in phase through the stem, getting through rubs clean, and his body position and
    readiness to contest when the ball arrives. **Trigger is when he goes, man coverage where from** (Rob
    2026-12-07). Not the reaction (trigger), the pedal and plant (coverage footwork), the turn (flip hips), the jam
    (press), contact on deep routes (route squeeze), seeing the rub coming (reading the offense), knocking the ball
    away (pass breakups) or catching it (interceptions).
  - **Who carries it.** Everyone; read for man defenders and for zone defenders once matched (locked) onto a
    receiver. Staff carry it (#163).
  - **The miss** (Rob 2026-12-07). **Everyone aims at the same ideal spot** for the call (trail: his inside hip,
    about ¾ yd underneath; off man: the call's cushion and shade). Man coverage sets **how far off it he ends up,
    in a random direction**, re-rolled at each change of the receiver's stem, speed or direction; he drifts to the
    new spot over about 0.3 s (no jitter). The route decides whether the miss hurts (inside beats outs, deep beats
    comebacks). A miss toward the receiver is an overrun (level or past him), never a tighter trail; bodies keep
    at least about 0.7 m apart. A bad cover man tries to be in the right spot and fails; playing soft on purpose
    is the call's or a style's, never the rating. **Speed decides whether he can stay there.**
  - **Standard.** 0–99, [Tunable]:

    | | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Average miss off the ideal spot (any direction) | 0.1 yd | 0.3 yd | 0.55 yd | 0.8 yd |
    | Picked by a rub he didn't read / did read | 41% / 6% | 55% / 20% | 70% / 35% | 80% / 47% |
    | The catch window: his contest ×e^(1.2 × (rating − 0.75)) (continuous; no floor) | ×1.33 | ×1.0 | ×0.74 | ×0.58 |

    The catch window is his body position and readiness at the same distance (hip-to-hip, on the hands); how far
    away he is comes from the miss, speed and the break; reach from height, arm length and jumping.
  - **One owner.** Where he is in man. Seeing the rub coming moves to **reading the offense** (Rob 2026-12-07; was
    anticipation); getting through it clean stays here.
  - **Tendencies.** Pushes none.
  - **Scouting.** No drill; read from tape against his position group's typical: **"Stays in phase"** (+3–5),
    **"Sticky in man"** (+6), **"Blankets his man"** (elite), **"Gives up leverage"** (−3–5), **"Gets lost in
    man"** (−6).
  - **Value.** The role weights stay (Outside corner 5, Nickel 4, Sub linebacker 4, Press man 3, Big nickel 3, Two
    high 3, Coverage backer 2) until the role weight review. The QB's read of a corner uses his role grade (Rob
    2026-12-07).
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md.
- **Zone coverage** (`zone_coverage`). Zone depth and landmarks, handing off routes, breaking on throws into his
  zone. Chemistry moves it. Locked 2026-11-23 (#89). **Audit: pending.**
- **Press** (`press`). The jam in the first 5 yards. Locked 2026-11-16 (02 2a). **Audit: pending.** Creation: +2 per
  half inch of arm length over his group's average (Rob 2026-12-09; arm length entry); the jam itself doesn't read arm
  length. From release
  (2026-12-08): the jam is one five-outcome contest against the receiver's release (release entry), for every
  defender who jams in the first 5 yd. **Note for the coverage calls** (Rob 2026-12-08): pressing an elite releaser
  is a gamble, so corners and coordinators who know the matchup should play off more often (press or off by
  matchup, the game plan and #177).
- **Coverage footwork** (`coverage_footwork`). Coverage technique: backpedal, quick breaks, short-area steps (the
  defender's counterpart to routes; quickness and change of direction are the body). Locked 2026-11-23 (#89). **Audit: pending.**
- **Flip hips** (`flip_hips`). Turning to run with vertical routes and double moves. Locked 2026-11-23 (#89). **Audit: pending.**
- **Pass breakups** (`pass_breakups`). The breakup chance; read alone. Locked 2026-11-23 (#89). **Audit: pending.**
- **Interceptions** (`interceptions`; were "ball skills"). The pick chance; read alone. Locked 2026-11-23 (#89). **Audit: pending.**
- **Route squeeze** (`route_squeeze`). **Locked 2026-12-09** (Rob, #184 ruling).
  - **Definition.** Contact on the stem from the defender's side: staying in phase, hands on the receiver, riding or
    smothering him off his track. The mirror of hand fighting, the same contest. Not the jam in the first 5 yd
    (press), not turning to run (flip hips), not the play on the ball (pass breakups, interceptions).
  - **Who carries it.** Everyone; read for any defender carrying a receiver (corners, safeties, nickels,
    linebackers). Staff carry it (#163).
  - **Was** (Locked 2026-11-16, 02 2a): deep routes only; the receiver capped at the corner's speed (or 1 lower);
    driven toward the sideline. Now hand fighting's contest: every route from 5 yd to the break (man, match, zone
    defenders carrying him); caps of 97%, 93% or 88% of the defender's speed (Hands on, Ridden, Smothered); the push
    toward the defender's leverage side.
  - **Standard, from his side**, against a 75 hand fighter (rows rounded), every number [Tunable]:

    | Route squeeze | 99 | 75 | 50 | 30 |
    |---|---|---|---|---|
    | Defender wins (Hands on + Ridden + Smothered) | 80% | 40% | 12% | 5% |
    | ...of which Smothered | 16% | 4% | 1% | 0.3% |
    | Receiver breaks free | 0.3% | 3% | 10% | 20% |

    At 99 and 75 this is hand fighting's table turned around. A bad squeezer is beaten clean more often (10% and
    20% at 50 and 30) than a bad hand fighter is smothered (Rob 2026-12-09).
  - **Creation.** Coverage's technical roll (Part 12).
  - **How it moves.** The technical column; fatigue (physical), momentum and rust.
  - **One owner.** The defender's side of contact on the stem. The jam: press; the turn: flip hips.
  - **Scouting.** No drill; read from tape: **"Stays in phase"** (+3–5), **"Rides receivers"** (+6), **"Pins
    receivers to the sideline"** (elite; Rob 2026-12-09), **"Gives up the stem"** (−3–5), **"Can't stay attached"** (−6).
  - **Value.** Role weights stay until the role weight review.
  - **Display.** A number.
  - Code changes: proposals/184-code-changes.md (with hand fighting's contest).
  - **Boxing out:** Locked 2026-12-09, its own entry under Receiving (after catch in traffic).

## 11. Kicking
- **Kick power** (`kick_power`). Distance. Locked 2026-11-23 (#89). **Audit: pending.**
- **Kick accuracy** (`kick_accuracy`). Accuracy. Locked 2026-11-23 (#89). **Audit: pending.**
- **Punt power** (`punt_power`). Distance (hang from power and accuracy together). Locked 2026-11-23 (#89). **Audit: pending.**
- **Punt accuracy** (`punt_accuracy`). Placement. Locked 2026-11-23 (#89). **Audit: pending.**
- **Long snap** (`long_snap`). Snap quality on kicks: operation time, the odd bad snap. Locked 2026-11-23 (#89). **Audit: pending.**
- **Returns** (`returns`). Fielding punts and kicks cleanly, and judging when to fair catch (muffs and fair-catch
  decisions). May be renamed later. Locked 2026-11-16 (02 2a), 2026-11-23 (#89). **Audit: pending.**

## What moves the ratings (#89 Part D)
| System | Moves | When |
|---|---|---|
| Development (progression.md) | every rating, by column | weekly, all year |
| Proficiency (position and scheme) | technical ratings, pre-snap, scheme discipline, reading the offense | while learning |
| Morale (#87) | his key technical ratings (Happy +1 … Checked out −10), loafing odds | weeks |
| Chemistry (#87) | trigger (was anticipation), reading the offense, pre-snap; short and medium routes, reading the defense, zone coverage, line technique (−5 to +3) | seasons |
| Buy-in (#87) | scheme discipline (−8 to +2), motor's effort on the day (×0.80 to ×1.10, not the trait) (toughness and the freelancing odds dropped, Rob 2026-12-07: freelancing is scheme discipline's) | weeks to months |
| In-game energy | physical and mental, as he tires | plays |
| Off days, clutch | technical and mental (Part 2; lapses cut with concentration, 2026-12-08) | games, big moments |

---

# Part 2: Hidden traits (1–20)

Shown only as scout notes and game evidence, never numbers, even your own (#27, #36, #91). Fixed for life except
where noted. Kept out of the overall (#91). **Mind traits** are read for players and coaches; **body traits** for
players (everyone carries all of them, #163).

## Mind traits
- **Learning** (`learning`). How fast he gains knowledge: technical and mental growth (×0.8–1.2), scheme and position
  proficiency speed, rookie readiness, settling after a move; a coach's growth and staying current. **Fixed for
  everyone.** Locked 2026-11-19 (#27). **Audit: pending.**
- **Adaptability** (`adaptability`). Settling in a new city or country; softens travel fatigue. Coaches: settling
  into a new club. Locked 2026-11-18 (02), 2026-11-19 (#27). **Audit: pending.**
- **Consistency** (`consistency`). **Off days:** rolled once a game; technical and mental ratings drop for the whole
  game, never physical (50 % at 1, 30 % at 10, 5 % at 20). Your position coach calls out "looked off today" only if
  he notices, never wrongly. Coaches: an off game. Locked 2026-11-30 (#91). **Audit: pending.**
- ~~**Concentration**~~ (`concentration`). **Cut 2026-12-08** (Rob, #184 ruling: every rating already carries its
  own failure chance, so no overarching lapse is needed). Was (#91, 2026-11-30): lapses meaning late (a drop, a step
  late, a slow read), raised by low energy, momentum against and road noise (never built), lowered by the game plan;
  coaches' rare game-management blunder.
  - **The per-snap lapse is gone** (game.cpp:360: 1.2 / 0.4 / 0.1% at 1 / 10 / 20, mental ratings −40 for the
    snap, a receiver's catching −20). The game plan and momentum against lose their lapse effect and keep the rest.
  - **The zone hand-off** (picking up a crosser a step late) is zone coverage's alone; the concentration multiplier
    is dropped, the rate re-tuned.
  - **The coach's blunder** wasn't scoped: left open as a note in the Situational Football Bible's play-calling
    callout (#177).
  - The key leaves ratings.json, the card, player data and saves (a migration), and the scout notes.
- **Clutch** (`clutch`; was composure). **Two-sided** in big moments: technical and mental ratings −5 at 1 to +5 at
  20 (physical, tendencies and traits never move). Big moments: last 5 minutes within 8, overtime, playoffs, a 4th
  down in the second half within 8, a go-ahead or tying kick late. Grows a little with big-game experience, at most
  +3 a career. Coaches: play-calling lifts or drops in big games. Locked 2026-11-30 (#91). **Audit: pending.**

## Body traits
- **Injury proneness** (`injury_proneness`). How often he gets hurt. Rises with serious injuries and age. Locked
  2026-11-19 (#27). **Audit: pending.**
- **Injury severity** (`injury_severity`). How bad (how long) his injuries are. Locked 2026-11-19 (#27). **Audit: pending.**
- **Healing** (`healing`). Recovery speed, earning lost ratings back, less potential lost to injury. Slowly falls
  with age. Locked 2026-11-19 (#27). **Audit: pending.**
  - **To be renamed Recovery** (`recovery`) (Rob 2026-12-07), at its audit, once the old physical rating's key is
    gone.
  - **Takes over from the cut recovery rating** (Rob 2026-12-07): nightly fatigue cleared and weekly wear cleared,
    **×(0.7 + 0.6 × (healing − 1) / 19)**: ×0.7 at 1, ×1.0 at 10.5, ×1.3 at 20. Today's base rates rise about ×1.19
    so the league's average clearing stays the same (the old ratings averaged about 80 = ×1.19).
- **Penalty proneness** (`penalty_proneness`; replaces discipline). **How often** he's flagged. Sent to the sim as
  0–99 penalty discipline (1 → 95, 10.5 → 75, 20 → 50; about ×0.13 to ×2.4 the average flags). Fatigue and momentum
  against raise it; a head coach's Influence cuts his team's flags up to 10 %. Locked 2026-11-30 (#91). **Audit: pending.**
- **Dirtiness** (`dirtiness`). **How severe** a flag is once he's flagged: a clean player's are minor (a hold, a
  5-yard face mask); a dirty player's are the severe kind (late hits, roughing, the 15-yard face mask, defenceless
  hits; the worst flagrant, with an ejection chance). No on-field upside. Also joint-practice scuffles, fines.
  Locked 2026-11-30 (#91). **Audit: pending.**

Not hidden traits: **potential** (the development profile, progression.md) and **position proficiency** (Part 5).

---

# Part 3: Personality (11 traits, 1–20)

Everyone has all eleven (#27; leadership and motor joined 2026-12-07). Hidden, revealed by scouting and much faster by interviews; shown as a derived
personality archetype plus notes (02 F8). Drifts slowly within a per-season cap by age (22 and under ±1.25 … 31+
±0.05), toward the staff's personality if he takes coaching, with team culture and mentors; **events change mood
and behaviour, never personality** (00 §6). Complacency is behaviour (low work ethic + high financial ambition after a
payday), not a trait. Each Locked 2026-11-16 (02 2b), readers 2026-11-19 (#27).

- **Work ethic.** Development speed, practice gains and grade, offseason programme adherence. Staff: slows the fade of
  teaching, burnout tolerance. **Audit: pending.**
- **Professionalism.** Reaching potential, game-day readiness, off-field trouble, **and temper** (blow-ups, fights,
  sideline incidents); morale floor and loafing (never loafs at 14+). Staff: conduct. **Audit: pending.**
- **Coachability.** How much coaching sticks; how strongly he drifts toward the staff's personality; how far game-plan
  dials and tendency work move him; scheme learning. Staff: taking the head coach's direction. **Audit: pending.**
- **Ego.** Demands for stats, touches and status; **role acceptance** (benching, new position, smaller role);
  resisting tendency work; with low coachability, sometimes ignores the game plan. Staff: wants control. **Audit: pending.**
- **Loyalty.** Hometown discounts, re-signing, reaction to trade rumours. Staff: openness to interviews elsewhere. **Audit: pending.**
- **Competitiveness.** Wants to win; chases rings; frustrated by losing. Staff: walking away on top. **Audit: pending.**
- **Resilience.** Bouncing back from mistakes, criticism, losing streaks and bad press (clutch is in the moment,
  resilience afterwards); the boiling point; **in games, a short dip after his own mistake** (one-sided). Staff: after
  a costly call, a play-caller's next few calls dip. **Audit: pending.** **No longer shrinks the momentum dip** (Rob
  2026-12-07: leadership owns momentum against; resilience owns his own mistakes).
- **Financial ambition** (was greed). Money first in negotiations; holdouts. Staff: salary demands. **Audit: pending.**
- **Media.** Provocative to the press; creates stories. **Audit: pending.**
- **Leadership** (`leadership`). **Locked 2026-12-07** (Rob, #184 ruling; a 1–20 personality trait again, was a 0–99
  mental rating).
  - **Definition.** How much others follow him. In the room: his voice (earned standing × leadership), mentoring,
    calling a players-only meeting. On the field: a leader is **less dragged down when momentum turns against his
    team** and **his big plays swing it back** ("leads out of it"). Each man for himself, never team-wide (Rob
    2026-12-07). Not his own bounce-back from his mistakes (resilience), not evening out swings both ways
    (consistency), not effort (motor). Kept out of role grades and overalls (personality, not ability).
  - **Who carries it.** Everyone, players and staff (#163; what it means for coaches is for the staff audit).
  - **Standard.** 1–20. [Tunable]:
    - **Momentum against:** his dip ×(1 − lead × (leadership − 10) / 10), lead about 0.5–0.6 (×0.4–0.5 at 20);
      resilience no longer shrinks this dip (split, Rob 2026-12-07); consistency still evens out both ways.
    - **His big play's swing:** boosted continuously from 10 (was from 12), the full boost at 20.
    - **Voice:** earned standing × 0.6 (5 or less) to × 1.4 (19+). **Mentoring:** up to +0.35 effectiveness, 5 to 19.
      **Players-only meeting:** a leader-tier player at 14+.
    - **A retired player's first coaching job:** leadership and seasons raise the chance it's position coach (a
      weight, no longer a gate at 80 and 10 seasons); most start in quality control.
  - **Creation.** Part 12's **leadership roll**: almost random, a bell curve on 10 with small pulls from his other
    traits; the Captain and Mentor archetypes lean high.
  - **How it moves.** **The shared personality drift** (#8 M11): his mentor, the room and the team's leaders pull it,
    held to the per-season limit by age (big moves young, almost none after 30); #133's Leadership training option
    pushes it, inside the same limit. No separate formula: no years or starter bonus, **no decline with age** (Rob
    2026-12-07; a benched veteran keeps it but has less voice, through earned standing).
  - **Tendencies.** Pushes none.
  - **Scouting.** Like the other traits: character scouting and interviews estimate it. Notes: **"A natural leader
    others follow"** (top 2.5%), **"Leads by voice and example"** (about 14+), **"Respected in the room"** (about
    12–13), **"Keeps to himself"** (about 8–9), **"Not a leader"** (about 7 or less).
  - **Value.** Out of the overall; valued on its own (voices, captaincy, contracts and trades that pay for a leader).
  - **Display.** As a personality trait (estimated), plus his voice tier.
  - Code changes: proposals/184-code-changes.md.
- **Motor** (`motor`; was the hustle rating). **Locked 2026-12-07** (Rob, #184 ruling; a 1–20 personality trait).
  - **Definition.** Effort, **not ability** (pursuit is the ability to close): how long he keeps going full speed
    when the play goes away from him, keeping a block working once the play has passed him, still going at the
    whistle. **A playside block's hold and the defender's late shed are run blocking's** (Rob 2026-12-07: motor no
    longer stretches them). A loafed play (morale) is no effort for one snap. Kept **out of role grades and
    overalls** (personality, not ability).
  - **Who carries it.** Everyone; read on the field for everyone; staff carry it too (#163).
  - **Standard.** 1–20, [Tunable]:

    | | 20 | 15 | 10 | 6 |
    |---|---|---|---|---|
    | Keeps sprinting after a carrier running away | 2.65 s | 1.6 s | 0.8 s | 0.4 s |
    | Then eases to (of his sprint) | 90% | 78% | 65% | 55% |
    | Keeps working a block once the play has passed him | ×1.24 | ×1.0 | ×0.75 | ×0.55 |
    | A lineman chasing to the ball (continuous, no flat top) | 100% | 92% | 85% | 79% |

    **Buy-in** sets his effort on the day: ×0.80 to ×1.10 of his motor in games ([Tunable]); the trait itself
    never moves with buy-in. A loafed play takes it to nothing for that snap.
  - **Creation.** The personality roll (archetype profile or the free-trait curve); the Grinder and Competitor
    archetypes list it high.
  - **How it moves.** The shared personality drift (#8 M11: mentor, room, team leaders, age limits). No mood term,
    no separate decline.
  - **One owner.** Effort when the play is away from him. Closing is pursuit's; a play off is loafing's (morale); the
    playside block is run blocking's.
  - **Tendencies.** Pushes none; styles may use it.
  - **Scouting.** Unlike most traits, plain on tape: scouts read it much more accurately than other personality.
    Notes: **"Relentless motor"** (top 2.5%), **"Plays hard every snap"** (about 15+), **"Good effort"** (about
    12–14), **"Effort comes and goes"** (about 7–8), **"Takes plays off"** (about 6 or less).
  - **Value.** Out of the overall (the gunner's weight of 3 removed); contracts and scouting value a high motor.
  - **Display.** As a personality trait (well scouted).
  - Code changes: proposals/184-code-changes.md.

---

# Part 4: Tendencies (1–20)

What he chooses, not how well (#74). 10 = neither end; seeded at 10 + a lean from personality, body and background
(±5 cap) + his own roll, **never from his ratings**; about 1 in 4 players clearly against type somewhere. Drift is
continuous (#137): **body** tendencies follow speed, wear and injuries; **judgement** tendencies move toward
disciplined with age; coaching, game-plan dials (±3) and tendency work move them within limits. Value only through
scheme fit and production. Everyone carries all of them (#163).

## Player tendencies (15)
Each: one end ↔ other end. "Read for" = whose play uses it; "Works if" = the ratings that decide whether the choice
pays off (#74 A2). Each Locked 2026-11-16 (02 2a), readers 2026-11-22 (#74), no new tendencies 2026-12-03 (#4).

- **Aggression.** Impulsive: commits early and all-out on his first read ↔ patient: waits to confirm. Raises
  variance, not quality. QB: how tight a window he'll throw into; LB/S trigger on the first key; CB lunges at the
  jam, bites on the first move; DL crashes on the snap read; OL oversets; sliding vs taking the hit (#4). Not a
  penalty factor. Works if: reading the offense, trigger, coverage, the QB's accuracy and arm. **Audit: pending.**
- **Throws deep.** Looks deep ↔ checks down: how long he looks downfield before the checkdown. Works if:
  progressions, deep accuracy, arm. Read for QBs. **Audit: pending.**
- **Scramble.** Takes off running ↔ stays in the pocket. Works if: speed, pocket presence. Body type. QBs. **Audit: pending.**
- **Throw away.** Throws it away ↔ holds it looking for the play (takes sacks). Works if: pocket presence, break
  sack. QBs. **Audit: pending.**
- **Ball hawk.** Goes for the pick, the strip, jumps the route ↔ safe swat, simple tackle, stays on top. Works if:
  interceptions, pass breakups, tackling. Defenders. **Audit: pending.**
- **Willingness.** Takes on blocks, contact and tackles head-on ↔ avoids blocks and collisions, tackles at the
  ankles. Works if: strength, tackling, block shedding. Body type. Defenders, blockers. **Audit: pending.**
- **Hit or wrap.** Big hit ↔ secure wrap-up (forced fumbles vs missed tackles). Works if: tackling, hit power. Body
  type. Tacklers. **Audit: pending.**
- **Seeks contact.** Lowers the shoulder, fights for yards ↔ avoids contact, steps out, slides. Works if: break
  tackle, leg drive, ball security. Body type. Carriers, QBs. **Audit: pending.** **To review** (Rob 2026-12-09, from the hidden mechanics audit): injuries
  drift it toward avoiding contact; rib injuries should push that drift harder (today ribs count as head injuries in
  tendencies.cpp:184). Also settle who owns the QB's slide: this entry lists it, the "Covered elsewhere" line below gives it to
  aggression, and the code reads seeks contact.
- **Reach for it.** Reaches the ball out for first downs and touchdowns (fumble risk) ↔ covers the ball up. Works if:
  ball security. Carriers. **Audit: pending.**
- **Fair catch.** Fair-catches, takes touchbacks ↔ returns everything. Works if: vision, ball security.
  Returners. **Audit: pending.**
- **Shoots gaps.** Shoots gaps for plays in the backfield ↔ stays home and reads. Works if: reading the offense, block
  shedding. Linemen, linebackers. **Audit: pending.**
- **Goes over the middle.** Goes up for 50-50 balls, works over the middle ↔ shies from contact. Works if:
  catching, catch in traffic. Body type. Receivers. **Audit: pending.**
- **Patience.** Waits for the hole to open ↔ hits it downhill right away. Works if: vision. Runners. **Audit: pending.**
- **Bounce.** Bounces runs outside ↔ stays inside. Works if: vision, speed. Body type. Runners. **Audit: pending.**
- **Goes for sack** (high end "Hunts sacks"). Hunts sacks ↔ stays in his rush lane (lanes, contain). Works if:
  pass-rush moves, speed. Pass rushers. **Audit: pending.** On contain it is the urge and scheme discipline holds it
  back (Rob 2026-12-07; see Scheme discipline).

Covered elsewhere, not tendencies: grabbing when beaten (penalty proneness), slides (aggression), keeps it on the
option (reading the defense), jumping the count (get-off), playing to the whistle (motor, with dirtiness and
penalty proneness), motor (a personality trait, never a tendency).

## Coach tendencies (#95; players carry them asleep, T7)
- **Aggression** and **Patience**: shared with players (a GM's aggressive ↔ cautious is aggression). **Audit: pending.**
- **Offence run ↔ pass.** Run first ↔ pass first: an offensive play-caller's neutral-situation run share (about ±8 %
  around his scheme's). Locked 2026-11-29 (#95, split). **Audit: pending.**
- **Defence run ↔ pass.** Built to stop the run ↔ built to stop the pass: more in the box ↔ more in coverage in
  neutral situations. Locked 2026-11-29 (#95). Size of the lean: Not set. **Audit: pending.**
- **Tempo.** Hurry-up ↔ huddle and use the clock: his neutral pace (hurry-up share about 0–40 %). Locked 2026-11-26
  (#95). **Audit: pending.**
- **Trick plays.** Loves gadgets ↔ never: fakes, reverses, flea-flickers, trick onside kicks; read once #47 adds trick
  plays. Locked 2026-11-26 (#95). **Audit: pending.**
- **Coaching style.** Player's coach ↔ Taskmaster: practice intensity and fatigue, fit with players, team talks, a
  small growth vs morale lean. Locked 2026-11-26 (#95). **Audit: pending.**

Coach tendencies drift continuously at #137's judgement sizes (#4 Q3, 2026-12-03).

---

# Part 5: Position proficiency, role grades and the overall

- **Position proficiency** (1–100 per position, 25 positions; #26). Knows the spot. Out of position, **skill ratings
  (technique, footwork, assignment and pre-snap knowledge) scale linearly with it; physicals don't** ("speed is
  speed"). Grows by game snaps (~+1 a week), practice and retraining (those two cap at 90); unused positions fall
  only to a similarity floor. Locked 2026-11-18 (02), 2026-11-19 (#26). **Audit: pending.**
- **Scheme proficiency** (1–20 per scheme; #3). Knows the system: below Proficient, lower processing ratings and
  more assignment errors; Expert a small bonus. Locked 2026-11-19 (#3). **Audit: pending.**
- **Role grade.** His ratings through the role's weights (1–5, Rob's #108 lists), technical ratings scaled by
  proficiency. Locked 2026-11-30 (#108). **Audit: pending.**
- **Overall.** His best role grade; display only, the sim never reads it. Value and pay read it. Motor and hidden
  traits stay out. Re-weighting by the rating-effect test is #92 (approved 2026-12-01). **Audit: pending.**
- **Play style** (#108): one per player, from ratings with the tendencies Rob put in them; display only. **Audit: pending.**

---

# Part 6: Development profile (hidden)

Every person's growth data (progression.md, Rob 2026-11-18; #2, approved 2026-11-19). Never shown as numbers; it
replaced the old "potential" hidden trait (#27) and the named prospect types and development archetypes (02 2b).

- **Rating potential** (one per rating, 0–99). Each rating's ceiling: rolled as current + room × the column's factor
  (speed and movement 0.25, size and strength 0.6, technical 1.2, mental 1.3) ± noise, never below current. Read by
  the weekly growth step. Never on screen. Locked 2026-11-18 (progression §2), 2026-11-19 (#2). **Audit: pending.**
- **Overall potential.** Derived from his position's main rating potentials, weighted like his overall. Generated
  players cap at about 92: "93 is potentially the best player in the league; 94–95 the best in league history." Shown
  as a band, always (#25). Locked 2026-11-18, 2026-11-19 (progression §2). **Audit: pending.**
- **Hard and soft potentials.** Size, strength and power and speed and movement are **hard** (growth stops there);
  technical and mental are **soft** (past it, growth runs at a small share, at most +3 a rating). His overall never
  ends more than +3 above his overall potential. Locked 2026-11-18 (progression §1–2). **Audit: pending.**
- **Talent and room.** Talent is his level, never his shape; room is good now vs good later. Locked 2026-11-19 (#2
  §4). **Audit: pending.**
- **Development dials.** Four dials make his own curve: **growth timing** (0–2, centred on 1), **peak start**
  (position base ±1 year), **peak length** (base ±1.5 years), **decline rate** (base ×0.7–1.4), each with a wide tail
  (6 %, 2.5× spread) and an extreme tail (0.5 %, 4×). No dial setting is a bust or a boom. Locked 2026-11-19 (#2 §5).
  **Audit: pending.**
- **Column ages.** A peak start and peak end for each column (size and strength, speed and movement, technical,
  mental) plus one **cliff age**. Speed first and hardest, mental last and gentlest; no peak before 21. Per-position
  base ages: Not set (only in the superseded 02 2b). Locked 2026-11-18 (progression §6). **Audit: pending.**
- **Injuries and potential.** Serious or worse injuries lower current ratings (earned back about 2× faster) and may
  lower rating potentials (5 / 25 / 50 % for serious, severe, major; less with high healing); severe or major can
  bring the cliff forward; mental only from concussions. Drafted (progression §7 says #33 is approved; #33's own
  header says it isn't). **Audit: pending.**
- **Development label** (a State word, weekly, fogged for others): Room to grow · Nearing his ceiling · In his prime
  · Starting to decline · Declining · Recovering from injury. Locked 2026-11-18 (progression §10), 2026-11-20 (#24).
  **Audit: pending.**

---

# Part 7: Preferences (1–20 importance)

What a person wants from a job. Everyone carries every item (#163); only the ones his job touches move his mood
(#27). Importance 1–20, most low and **2–4 that matter a lot**; items with a direction store both ("climate: warm,
16"). Shown as words: None · Low · Some · Strong · Very strong, plus the direction (#24). Fogged: scouting shows the top
one at 50 % character knowledge, all importances at 75 %, directions at 90 % (#36); asking him clears his top one
(#88). Shift slowly with age (veterans toward winning; the young toward money and playing time). Locked 2026-11-16 (05
L1, S1–S2), 2026-11-19 (#27), 2026-11-20 (#24).

**What they drive:** morale (a preference's importance scales its reasons, #87 F1); contracts (years by security vs
prove-it, role terms by playing time, #45); fit marks beside each one that matters (++ · + · · · − · −−); free agents
rank offers by value, then preferences (#45, #40 A8). Coach fit goes on his relationship with the head coach, not
morale (#87 F2).

## Player items (05 S1)
- **Winning** (contender now ↔ doesn't care). **Audit: pending.**
- **Playing time and role.** **Audit: pending.**
- **Money** (top dollar ↔ right fit). **Audit: pending.**
- **Contract length** (security ↔ short "prove it"). **Audit: pending.**
- **Hometown.** **Audit: pending.**
- **Loyalty** to his original team. **Audit: pending.**
- **Climate** (warm ↔ cold). **Audit: pending.**
- **Market** (big stage ↔ quiet town). **Audit: pending.**
- **Scheme fit.** **Audit: pending.**
- **Home country** (international players). **Audit: pending.**
- **Taxes** (take-home pay; each city None to Very high, #45). **Audit: pending.**
- **Coaching style** (Player's coach ↔ Taskmaster; matches the coach tendency, #95). **Audit: pending.**
- **Playing with friends** (college teammates, countrymen; from #5's friendships). **Audit: pending.**

## Coach items (05 S1, #13)
- **Winning**, **money**, **job security**, **control** (say in roster moves), **scheme freedom**, **market**,
  **climate**, **hometown**, **taxes**. **Audit: pending.**

Agents' and executives' items: Not set. The one master list (#27 grouped it differently: everyone, players,
coaches) isn't reconciled with 05 S1: Not set.

---

# Part 8: Staff job ratings (1–20)

**One shared list of 33 job ratings** that every person carries, players too (02 P9, Rob 2026-11-18; #163); each job
reads the ones it needs. A role's fit = (2 × the mean of its primary ratings + the mean of its secondary) ÷ 3 (02 P9b,
staff.json `roles`). Learning (Part 2) is outside the 33.

## Scouting (5)
"Judging those areas; coaches use these for practice reports" (02 P9). Each sets how accurate a judge's reads are in
its area and whether notes get noticed (#36). Read by scouts, the director of player personnel and the GM (primary),
coaches for practice reports (secondary, #28). College scouts weight projection and character ×2; pro scouts
technique and mental ×2. Locked 2026-11-18 (02 P9), 2026-11-20 (#36).
- **Athleticism.** Judging physical ratings. **Audit: pending.**
- **Technique.** Judging technical ratings, proficiency, penalty proneness. **Audit: pending.**
- **Mental.** Judging mental ratings, tendencies from tape, the mind traits. **Audit: pending.**
- **Projection** (was potential; data key still `sc_potential`). Judging a player's future: potential and the career
  arc. Renamed 2026-11-20. **Audit: pending.**
- **Character.** Judging personality, leadership, adaptability, dirtiness. **Audit: pending.**

## Coaching (10)
- **Offence, Defence, Special teams.** Knowledge of that side; the game plan and situational football. Coordinators
  primary; the head coach, position and QC coaches secondary. Locked 2026-11-18 (02 P9). **Audit: pending.**
- **Technical.** Teaching technique; also proficiency in new positions and scheme learning; drives retraining. Position
  coaches primary. Locked 2026-11-18. **Audit: pending.**
- **Mental.** Teaching the mental side; drives scheme learning speed. Position coaches primary. Locked 2026-11-18.
  **Audit: pending.**
- **Physical.** All development of athletic ratings: strength, speed, quickness, explosiveness. Position coaches and the
  S&C coach primary. Locked 2026-11-18. **Audit: pending.**
- **Game preparation.** Game planning and practice management: opponent reports, game plans, reading and hiding
  tendencies, balancing intensity, fatigue and sharpness, the install. Head coach, coordinators, QC coaches. Locked
  2026-11-18. **Audit: pending.**
- **Play-calling.** Calling plays. Coordinators, and the head coach if he calls. Locked 2026-11-18. **Audit: pending.**
- **Game management.** Clock, timeouts, 4th downs, challenges, adjustments. Head coach. Locked 2026-11-18. **Audit:
  pending.**
- **Influence.** Motivation, discipline, man management and culture in one: effort, standards, handling bad news and
  egos, how strongly players drift toward the staff's personality; the head coach's sets the room's buy-in and
  culture (#87). Locked 2026-11-18, 2026-11-23 (#87). **Audit: pending.**

## Medical (4)
- **Diagnosis.** Accuracy of injury reads and the injury-report designation (#94). Team doctor. **Audit: pending.**
- **Treatment.** Recovery speed. Team doctor, head athletic trainer, physio. **Audit: pending.**
- **Prevention.** Injury prevention; with the S&C coach, lowers football wear. Head athletic trainer. **Audit:
  pending.**
- **Conditioning.** The medical side of the body: fatigue recovery, load management, nutrition, wear, slowing
  physical decline; not rating growth (that's Physical). S&C coach. Locked 2026-11-18 (02 P9). **Audit: pending.**

## Business (5)
- **Negotiation.** How hard he pushes, reads your limit and prices a deal (agents, #42); a GM's fewer wasted rounds
  and about 3–5 % better prices. Locked 2026-11-21 (#42). **Audit: pending.**
- **Cap management.** Definition Not set (read today for budgets, contract value, TV-money timing). **Audit:
  pending.**
- **Trades.** Definition Not set (a notes file calls it judgement noise). **Audit: pending.**
- **Relationships.** Agents, GMs, free-agent appeal, media; an agent's pitch and goodwill (#42, #65); a coach's speed
  at building chemistry (#87). Locked 2026-11-18, 2026-11-23. **Audit: pending.**
- **Organisation.** Scout coverage, the board, logistics, scheduling, cost control; also **workload capacity** (about
  10 ± 2, 04 A4) and a scout's speed on every track (#36); slips with age. Locked 2026-11-18. **Audit: pending.**

## Group sliders (9): QB, RB, WR, TE, OL, DL, Edge, LB, DB
They only scale a coach's Technical, Mental and Physical **down** for that group: effective = teaching × (1 − (20 −
group) ÷ 30). Never on game day. FB falls under RB. Grow by coaching the group; a retired player starts at 14–18 for
the groups he played (#95 T8). Locked 2026-11-18 (02 P9). **Audit: pending.** (Data has only the 24 ratings; the
sliders aren't built.)

---

# Part 9: Job traits and leanings

Carried by everyone (#163), acting only in a job that reads them.

## Coach traits (0–2 each)
00 §7; 04 T1 as amended by #95 (2026-11-26). The list is unsettled: #35 (parked) would cut QB whisperer, Technician
and Motivator and add Coach developer and Networker. Each Drafted. **Audit: pending** for each.
- **QB whisperer:** QB development.
- **Technician:** technical growth.
- **Teacher:** young players develop faster.
- **Motivator:** effort and morale.
- **Scheme guru:** faster proficiency in his roles.
- **Evaluator:** sharper practice reports.
- **Innovator:** opponents need longer to read his tendencies.
- **Recruiter:** free agents want to play for him.

## Scout biases (1–2 each, hidden)
Size, speed, production, small schools, avoids character risks, favours a position (02 P6; technique in data). Small:
at most about half a letter or half a round (±2 overall, ±3 potential in data); only his overall grades move. Shown
up by hindsight reports (#76) and the review table (#111). Read when he judges players; who else (GMs, coaches) is
#165, Not set. Locked 2026-11-16 (02 P6), 2026-12-01 (#111). **Audit: pending.**

## Preferred schemes and scheme leans
- **Preferred schemes:** one offence, one defence; hidden until scouted; only the play-callers' run; can shift with
  exposure, by coachability. Players seeded from their fit. Locked 2026-11-17 (04 A2). **Audit: pending.**
- **Scheme leans:** a lean toward each scheme family (−3 to +3); the strongest is his preferred scheme. Read by GMs
  for hiring and scheme fit. Locked 2026-11-21 (#44 A4). **Audit: pending.**

## GM philosophy (7 scales, 1–20)
03 B9; #44 approved 2026-11-21. Read by GMs and executives; drift at most ±1 a season. Labels (Gambler, Moneyball,
Old guard …) are read from them, never set (#44 A5). **Audit: pending** for each.
- **Win now ↔ Rebuild.**
- **Analytics ↔ Old school** (also read by head coaches: no model at 1, the full model at 20; #14, 2026-12-03).
- **Ruthless ↔ Loyal.**
- **Aggressive ↔ Cautious** (the Aggression tendency, #95).
- **Trades picks ↔ Builds through the draft.**
- **Spends in FA ↔ Thrifty.**
- **Trades up ↔ Trades down.**
- Plus **positional sliders** per group (±2), moving money about ±8 % at the ends.

## Owner scales (5, 1–20, shown in 5 bands)
#15 approved 2026-11-25; where #27 maps one onto the 9 personality traits, the trait is used instead (mapping Not
set). **Audit: pending** for each.
- **Patience:** very impatient ↔ very patient.
- **Spending:** tight-fisted ↔ lavish.
- **Time horizon:** win now at any cost ↔ a builder.
- **Involvement:** hands-off ↔ meddling.
- **Motive:** all about pride ↔ all about profit.

**Football beliefs:** named in #27, Not set.

---

# Part 10: Derived labels (display only)

Read from the numbers, never set; one word means one thing everywhere (#70, 2026-11-30). States change week to week
(morale, development label); categories are what someone is (play style, personality type) (#24).

- **Play style** (one per player; #108 approved 2026-11-30, #70). How he plays: the closest match of his ratings,
  with the tendencies Rob put in them, to each style's weights. Style weights only choose the label; they never add
  to a role grade or the overall. A new style takes over only when it beats the current one by a small margin,
  checked once a season (#113). Shown as "overall · position · play style"; visible from 40 % football scouting.
  **Audit: pending.**
  - QB: Pocket passer · Conductor · Gunslinger · Extender · Dual threat
  - RB: Between the tackles · Elusive back · Pass-catching back · Workhorse back · Speed back · Every down back
  - FB: Lead blocker · Receiving fullback · Short-yardage runner
  - WR: Deep threat · Possession · Route runner · Contested catch · YAC threat
  - TE: Traditional TE · Pass catcher · Move TE
  - OL: Road grader · Pass protector · Zone mover · Technician
  - DL: Run stuffer · Penetrator · Power rusher
  - Edge: Speed rusher · Power rusher · Edge setter · Outside linebacker
  - LB: Run stopper · Coverage backer · Sideline chaser · Green dot
  - CB: Press man · Off man · Cover 2 · Cover 3 · Cover 4 corner
  - S: Centre fielder · Split safety · Box safety · Big nickel
  - K/P: Big leg · Accurate
- **Personality type** (renamed from archetype; #37, Rob 2026-11-28 and 2026-11-30). The closest profile to his
  current traits, or **Balanced** when none is close. Natural leader · Professional · Grinder · Competitor · Mentor ·
  Mercenary · Diva · Wildcard · Free spirit · Coaster · Me first · Loyalist · Showman · Stubborn · Hungry · Student ·
  Sensitive · Private. Staff get the same types. Visible from 50 % character scouting. Profiles for the first eleven
  are in data only: Not set here. **Audit: pending.**
- **Overall and the verdict ladder.** Overall = best role grade (Part 5). Verdict for pros: Camp body · Backup ·
  Starter · All-Conference · All-League (#70). **Audit: pending.**
- **Development label:** Part 6. **Scheme proficiency words:** Unfamiliar · Learning · Competent · Proficient ·
  Expert (Part 5). **Juke, pass block, run block:** Part 1.
- **Position group.** How players are listed (02 2a). **Audit: pending.**

---

# Part 11: Mood and team measures

Every number is a placeholder to tune.

- **Morale** (each player, week to week; staff use the same ladder). Mood and morale are one thing (Rob 2026-11-22).
  Dated reasons that fade (a benching about 4 weeks, a broken promise a season), shown as + / ++ or − / −−, never a
  number. Levels and their on-field effect on his key technical ratings: **Happy +1 · Content 0 · Unsettled −2 ·
  Unhappy −5 · Checked out −10**. Also loafing odds (never at professionalism 14+); spreads through his social group
  by voice. Unhappy players ask more; Checked out won't extend. League spread 25 / 45 / 18 / 9 / 3 %. Locked
  2026-11-23 (#87 F). **Audit: pending.**
- **Boiling point** (each player, hidden). Pressure built from negative reasons; low resilience and professionalism
  fill it faster. Breaks: minor 9+, major 13+, extreme 20+, the threshold shifted by ego (×0.75–1.25); after a break the
  reasons count 50 / 25 / 0 %. Locked 2026-11-23 (#6). **Audit: pending.**
- **Chemistry** (pairs, rolled up to groups, sides and the team). Do they play well together? From time together (70 /
  85 / 95 / 100 % after 1–4 seasons, no fade); coaches' Relationships speeds it. Moves trigger, play
  recognition, pre-snap and each group's teamwork ratings (−5 to +3). A word on the five-step ladder plus New, with an
  arrow and reasons, never a number. Locked 2026-11-23 (#87 A). **Audit: pending.**
- **Buy-in** (the team, two lines: the head coach and you). Do they believe in the coach and you? The voice-weighted
  average of relationships with the head coach and with you; moved by results against expectations, how you treat
  people, fairness, coach fit and the head coach's Influence. Moves scheme discipline (−8 to +2) and motor's effort on the day (×0.80 to ×1.10)
  (toughness dropped, Rob 2026-12-07: toughness is the body; its own freelancing odds cut, Rob 2026-12-07:
  freelancing is scheme discipline's, which buy-in moves). Locked 2026-11-23 (#87 B). **Audit: pending.**
- **Voices** (each player). Team leaders (at most 3) · Locker room voices · Core players · Low sway: earned standing ×
  leadership (about ×0.6 at 5 or less to ×1.4 at 19+; a 1–20 trait since 2026-12-07). Locked 2026-11-23 (#87 C). **Audit: pending.**
- **The room** (the team). Electric · Positive · Calm · Tense · Toxic, read from morale and buy-in; extremes need both
  past about 20 / 80 for about 6 weeks and are sticky. Toxic costs about 6–8 points a game; Electric adds 2–3. Locked
  2026-11-23 (#87 D). **Audit: pending.**
- **Social groups** (3–5 a team, each player in one). Formed by position, age, college, tenure, personality, country
  when a minority; the channel morale spreads through. Locked 2026-11-18 (05 S4). **Audit: pending.**
- **Momentum** (each game, −100 to +100, shown −5 to +5: Even · Stirring · Building · Rolling · Surging · On fire).
  Moved by events, the crowd and leaders' plays; resisted by leadership and consistency (resilience out, 2026-12-07); moves ±1 to ±5 on
  a set list of mental, hidden-trait and technical ratings; the home edge comes from it. Locked 2026-11-29 (#90),
  2026-12-02. **Audit: pending.**
- **Freelancing and loafing odds.** Freelancing is **scheme discipline's** (Rob 2026-12-07: small gambles, the
  rating's own odds; buy-in moves the rating); loafing (a play at reduced effort) from morale. The odds themselves: Not set. **Audit: pending.**
- **Team culture and identity.** Culture is the head coach's Influence; earned team identity shows as a label and
  strength (emerging · established · defining, 05 S8); the code of conduct (Lenient · Standard · Strict ·
  Iron-fisted) sets a standing morale reason by traits (#107). **Audit: pending.**
- **Approval and standing** (owner, staff, players, fans, media). 0–100 inside, shown as a five-step word and an
  arrow (#41); the owner's standing in five areas (winning about 0.55, development, culture, goals, money; #15).
  **Audit: pending.**
- **Relationships** (person to person, −100 to +100). Hostile · Wary · Neutral · Good · Close (#5). **Audit:
  pending.**

---

# Part 12: Person generation

Rob 2026-12-06: every roll in person creation lives here, one section per roll, so entries point here instead of
saying "bell curve" or "hard limits" without defining them. Built up entry by entry as #184 rules them; until a roll
is ruled here, the code's version stands and is Not set.

## The tail roll (shared)
A body roll first picks its curve: **93.5%** the position's normal spread, **6%** a wide curve (spread × 1.6),
**0.5%** an extreme curve (spread × 2.2); the result is clamped to the limits and rounded. Rolls past a limit land on
it. (Weight's own spreads are set in the weight entry.) Code today: progression.cpp `tail_gauss`, `roll_body`.

## Height roll (Locked 2026-12-06, Rob)
| Group | Average | Spread | Limits |
|---|---|---|---|
| QB | 75.0 in (6'3") | 1.5 in | 70–80 in (5'10"–6'8") |
| RB | 70.5 in (5'10½") | 1.5 in | 65–76 in (5'5"–6'4") |
| FB | 72.5 in (6'0½") | 1.3 in | 68–77 in (5'8"–6'5") |
| WR | 73.0 in (6'1") | 2.2 in | 65–80 in (5'5"–6'8") |
| TE | 76.8 in (6'4¾") | 1.2 in | 73–81 in (6'1"–6'9") |
| Tackle | 77.5 in (6'5½") | 1.0 in | 74–81 in (6'2"–6'9") |
| Guard / center | 75.0 in (6'3") | 1.1 in | 72–78 in (6'0"–6'6") |
| DL | 76.0 in (6'4") | 1.4 in | 72–81 in (6'0"–6'9") |
| Edge | 76.2 in (6'4¼") | 1.2 in | 72–80 in (6'0"–6'8") |
| LB | 74.0 in (6'2") | 1.2 in | 69–78 in (5'9"–6'6") |
| CB | 71.5 in (5'11½") | 1.4 in | 67–76 in (5'7"–6'4") |
| S | 72.4 in (6'0½") | 1.3 in | 68–77 in (5'8"–6'5") |
| ST | 73.5 in (6'1½") | 2.0 in | 68–80 in (5'8"–6'8") |
| Staff | 70.0 in (5'10") | 2.8 in | 65–80 in (5'5"–6'8") |

- The limits are set group by group (not by a formula). OL is two body groups: tackles and guard/centers.
- A **former player** who becomes staff keeps his playing height; other staff roll on the staff curve.
- **QB example** (100 QBs): 5'10" 0.35% (1 in 280) · 5'11" 1.1% · 6'0" 4.0% · 6'1" 11.1% · 6'2" 20.7% · 6'3" 25.5% ·
  6'4" 20.7% · 6'5" 11.1% · 6'6" 4.0% · 6'7" 1.1% · 6'8" 0.35%. About 1 roll in 400 on each side goes past a limit
  and lands on it.
- **Body links from height:** weight centre +6 lb and arm length centre +0.45 in for each inch over his group's
  average; change of direction −1 an inch (the height entry, Part 1 §1).
- **Derived from height:** shoulder height = 0.82 × height (no roll).

## Weight roll (Locked 2026-12-06, Rob)
Centre = his group's average + **6 lb for each inch** of height over his group's height average. His own roll on top
(spread × 0.85, as height explains part of it), with the weight tails: **93.5%** normal, **6%** × 1.8, **0.5%** × 2.6.
Clamped to the group's limits (set around the group's average, not his centre), rounded to whole pounds.

| Group | Average | Spread | Limits |
|---|---|---|---|
| QB | 215 lb | 12 | 190–260 |
| RB | 210 lb | 12 | 185–250 |
| FB | 245 lb | 10 | 220–270 |
| WR | 200 lb | 14 | 165–235 |
| TE | 252 lb | 9 | 230–275 |
| Tackle | 310 lb | 12 | 280–360 |
| Guard / center | 315 lb | 12 | 280–365 |
| DL | 300 lb | 16 | 260–360 |
| Edge | 260 lb | 10 | 235–285 |
| LB | 235 lb | 8 | 215–260 |
| CB | 195 lb | 8 | 170–215 |
| S | 205 lb | 8 | 180–235 |
| ST | 210 lb | 18 | 165–255 |
| Staff | 200 lb | 28 | 140–330 |

- A **former player** who becomes staff keeps his last playing weight; other staff roll on the staff curve.
- **Settled weight** (under-25s, hidden): rolled around his weight, the younger the wider (spread 6 lb, leaning a
  little toward gaining), inside the same limits; it only eases a weight goal in its direction.
- **Example** (guards and centers): a 6'1" guard centres on 303 lb; about 1 in 8 are over 315, 1 in 110 are 330+,
  1 in 1,000 are 345+. A 6'5" center centres on 327; about 1 in 8 are under 315.
- **Body links from weight:** the rating centres in the weight entry (Part 1 §1).

## Arm roll (Locked 2026-12-06, Rob)
Centre = his group's average + **0.45 in for each inch** of height over his group's height average. His own roll on
top (a plain bell curve, spread × 0.85, no tails), clamped to the group's limits, kept to the nearest ⅛ in.

| Group | Average | Spread | Limits |
|---|---|---|---|
| QB | 32½ in | 1.0 | 30–35 |
| RB | 31 in | 1.0 | 28½–33½ |
| FB | 31¾ in | 1.0 | 29¼–34¼ |
| WR | 32½ in | 1.2 | 29½–35½ |
| TE | 33¼ in | 1.0 | 30¾–35¾ |
| Tackle | 34½ in | 1.0 | 32–37 |
| Guard / center | 33½ in | 1.0 | 31–36 |
| DL | 33¾ in | 1.0 | 31¼–36¼ |
| Edge | 34 in | 1.0 | 31½–36½ |
| LB | 32½ in | 1.0 | 30–35 |
| CB | 31½ in | 1.0 | 29–34 |
| S | 32 in | 1.0 | 29½–34½ |
| ST | 31½ in | 1.0 | 29–34 |
| Staff | 31½ in | 1.3 | 28–35½ |

- A **former player** who becomes staff keeps his arm length; other staff roll on the staff curve.
- **Body links from arms:** none.

## Hand roll (Locked 2026-12-06, Rob)
Centre = his group's average + 0.3 hand spreads for each height spread he is over his group's height average (a
tall man's hands run a little bigger). His own roll on top (a plain bell curve at the group's spread, no tails),
clamped to the group's limits, kept to the nearest ⅛ in.

| Group | Average | Spread | Limits |
|---|---|---|---|
| QB | 9¾ in | 0.4 | 8¾–10¾ |
| RB | 9⅜ in | 0.4 | 8⅜–10⅜ |
| FB | 9⅝ in | 0.4 | 8⅝–10⅝ |
| WR | 9½ in | 0.4 | 8½–10½ |
| TE | 9¾ in | 0.4 | 8¾–10¾ |
| Tackle | 10 in | 0.4 | 9–11 |
| Guard / center | 10 in | 0.4 | 9–11 |
| DL | 10 in | 0.4 | 9–11 |
| Edge | 9⅞ in | 0.4 | 8⅞–10⅞ |
| LB | 9¾ in | 0.4 | 8¾–10¾ |
| CB | 9¼ in | 0.4 | 8¼–10¼ |
| S | 9⅜ in | 0.4 | 8⅜–10⅜ |
| ST | 9½ in | 0.4 | 8½–10½ |
| Staff | 9 in | 0.5 | 7¾–10½ |

- A **former player** who becomes staff keeps his hand size; other staff roll on the staff curve.
- **Body links from hands:** ball security +2 and catching +1 an inch over his group's average (Part 1 §1).

## Speed roll (Locked 2026-12-06, Rob)
A bell curve around the position's **typical** (its centre); spread = (elite − typical) ÷ 1.96, so **elite** is the
best 2.5% and about 1 in 1,000 lands past the **ceiling**. Weight moves the centre −1.5 per 10 lb over his group's
average; talent lifts it lightly. Clamped to 0–99 (specialists 36–76). Scale: 0.0195 s a point, 99 = 4.22. Checked
against combine 40s since 2003.

| Group | Typical | Elite | Ceiling | 40 time (typical / elite / ceiling) |
|---|---|---|---|---|
| QB | 68 | 84 | 93 | 4.82 / 4.51 / 4.34 |
| RB | 84 | 92 | 97 | 4.51 / 4.36 / 4.26 |
| FB | 74 | 82 | 87 | 4.71 / 4.55 / 4.45 |
| WR | 86 | 94 | 99 | 4.47 / 4.32 / 4.22 |
| TE | 74 | 85 | 91 | 4.71 / 4.49 / 4.38 |
| Tackle | 54 | 66 | 73 | 5.10 / 4.86 / 4.73 |
| Guard / center | 49 | 60 | 66 | 5.20 / 4.98 / 4.86 |
| DL | 57 | 69 | 76 | 5.04 / 4.81 / 4.67 |
| Edge | 74 | 82 | 87 | 4.71 / 4.55 / 4.45 |
| LB | 78 | 86 | 91 | 4.62 / 4.47 / 4.38 |
| CB | 87 | 94 | 99 | 4.45 / 4.32 / 4.22 |
| S | 83 | 91 | 96 | 4.53 / 4.38 / 4.28 |
| K, P, LS | 51 | 66 | 75 | 5.18 / 4.88 / 4.69 (limits 36–76) |

- Linebackers and edge rushers are separate curves (Rob 2026-12-06); so are tackles and guard/centers.
- Staff: Not set (#163, shown, no effect).

## Acceleration roll (Locked 2026-12-06, Rob)
The same bell curve as the speed roll (spread = (elite − typical) ÷ 1.96). Weight moves the centre −1 per 10 lb over
his group's average; talent lifts it lightly. Clamped to 0–99 (specialists 48–86). Scale: 0.01 s a point on the
10-yard split, 99 = 1.40. Checked against docs/research/measurables-by-position.md (elite trimmed at QB, TE, OL, DL,
LB and S, where the research pool's hand-timed pro days run fast and wide).

| Group | Typical | Elite | Ceiling | 10-yard split (typical / elite / ceiling) |
|---|---|---|---|---|
| QB | 75 | 87 | 94 | 1.64 / 1.52 / 1.45 |
| RB | 83 | 93 | 99 | 1.56 / 1.46 / 1.40 |
| FB | 73 | 83 | 89 | 1.66 / 1.56 / 1.50 |
| WR | 85 | 93 | 99 | 1.54 / 1.46 / 1.40 |
| TE | 78 | 87 | 92 | 1.61 / 1.52 / 1.47 |
| Tackle | 62 | 72 | 78 | 1.77 / 1.67 / 1.61 |
| Guard / center | 60 | 70 | 76 | 1.79 / 1.69 / 1.63 |
| DL | 66 | 75 | 80 | 1.73 / 1.64 / 1.59 |
| Edge | 76 | 85 | 90 | 1.63 / 1.54 / 1.49 |
| LB | 79 | 88 | 93 | 1.60 / 1.51 / 1.46 |
| CB | 86 | 93 | 99 | 1.53 / 1.46 / 1.40 |
| S | 84 | 92 | 97 | 1.55 / 1.47 / 1.42 |
| K, P, LS | 63 | 75 | 82 | 1.76 / 1.64 / 1.57 (limits 48–86) |

- WR, CB and RB share elite 93 and ceiling 99 (Rob 2026-12-06). WR and CB keep their higher typicals, so their curve
  is narrower: more in the high 80s, a 99 rarer (about 1 WR in 2,000, 1 CB in 4,000).
- Staff: Not set (#163, shown, no effect).

## Quickness roll (Locked 2026-12-07, Rob)
The same bell curve as the speed roll. Weight moves the centre −1.5 per 10 lb over his group's average; talent lifts it
lightly. Clamped to 0–99 (specialists 52–90). Scale: 0.02 s a point on the short shuttle, 99 = 3.81. Checked against
docs/research/measurables-by-position.md (rounds 1–3 typical, combine elite; elite trimmed at QB, FB, TE, OL, DL,
Edge and LB, where the real bests sit close behind the 2.5% mark).

| Group | Typical | Elite | Ceiling | Short shuttle (typical / elite / ceiling) |
|---|---|---|---|---|
| QB | 75 | 85 | 91 | 4.29 / 4.09 / 3.97 |
| RB | 78 | 88 | 94 | 4.23 / 4.03 / 3.91 |
| FB | 73 | 82 | 87 | 4.33 / 4.15 / 4.05 |
| WR | 80 | 92 | 99 | 4.19 / 3.95 / 3.81 |
| TE | 74 | 84 | 90 | 4.31 / 4.11 / 3.99 |
| Tackle | 55 | 67 | 74 | 4.69 / 4.45 / 4.31 |
| Guard / center | 56 | 68 | 75 | 4.67 / 4.43 / 4.29 |
| DL | 58 | 73 | 82 | 4.63 / 4.33 / 4.15 |
| Edge | 71 | 83 | 90 | 4.37 / 4.13 / 3.99 |
| LB | 77 | 86 | 91 | 4.25 / 4.07 / 3.97 |
| CB | 84 | 95 | 99 | 4.11 / 3.89 / 3.81 |
| S | 82 | 93 | 99 | 4.15 / 3.93 / 3.81 |
| K, P, LS | 67 | 80 | 87 | 4.45 / 4.19 / 4.05 (limits 52–90) |

- Centers and guards test as well as tackles in the shuttle, so guard/center is not below tackle here.
- Staff: Not set (#163, shown, no effect).

## Change of direction roll (Locked 2026-12-07, Rob)
The same bell curve as the speed roll. Height moves the centre −1 an inch over his group's height average and weight
−1.5 per 10 lb over his group's average; talent lifts it lightly. Clamped to 0–99 (specialists 55–90). Scale: 3 points
per 0.1 s on the 3-cone, 99 = 6.42. Checked against docs/research/measurables-by-position.md (rounds 1–3 typical,
combine elite; elite trimmed at FB, guard/center, DL, LB and S, where the real bests sit close behind it).

| Group | Typical | Elite | Ceiling | 3-cone (typical / elite / ceiling) |
|---|---|---|---|---|
| QB | 79 | 89 | 95 | 7.09 / 6.75 / 6.55 |
| RB | 83 | 91 | 96 | 6.95 / 6.69 / 6.52 |
| FB | 74 | 84 | 90 | 7.25 / 6.92 / 6.72 |
| WR | 84 | 94 | 99 | 6.92 / 6.59 / 6.42 |
| TE | 78 | 87 | 92 | 7.12 / 6.82 / 6.65 |
| Tackle | 59 | 72 | 80 | 7.75 / 7.32 / 7.05 |
| Guard / center | 60 | 70 | 76 | 7.72 / 7.39 / 7.19 |
| DL | 62 | 73 | 79 | 7.65 / 7.29 / 7.09 |
| Edge | 75 | 85 | 91 | 7.22 / 6.89 / 6.69 |
| LB | 79 | 88 | 93 | 7.09 / 6.79 / 6.62 |
| CB | 85 | 95 | 99 | 6.89 / 6.55 / 6.42 |
| S | 84 | 93 | 98 | 6.92 / 6.62 / 6.45 |
| K, P, LS | 70 | 80 | 86 | 7.39 / 7.05 / 6.85 (limits 55–90) |

- Staff: Not set (#163, shown, no effect).

## Balance roll (Locked 2026-12-07, Rob)
No drill (#57's method): typical = today's centre, elite +10, ceiling about +16 (the same bell curve as the speed
roll). Talent lifts it lightly. Clamped to 0–99.

| Group | Typical | Elite | Ceiling |
|---|---|---|---|
| QB | 70 | 80 | 86 |
| RB | 83 | 93 | 99 |
| FB | 80 | 90 | 96 |
| WR | 75 | 85 | 91 |
| TE | 78 | 88 | 94 |
| Tackle | 80 | 90 | 96 |
| Guard / center | 80 | 90 | 96 |
| DL | 80 | 90 | 96 |
| Edge | 78 | 88 | 94 |
| LB | 78 | 88 | 94 |
| CB | 75 | 85 | 91 |
| S | 76 | 86 | 92 |
| K, P, LS | 65 | 75 | 81 |

- Staff: Not set (#163, shown, no effect).

## Strength roll (Locked 2026-12-07, Rob)
The same bell curve as the speed roll. Weight moves the centre +3 per 10 lb over his group's average; talent lifts it
lightly. Clamped to 0–99. Scale: rating = bench reps at 225 lb + 56. Checked against
docs/research/measurables-by-position.md (rounds 1–3 typical, combine 97.5th percentile elite, ceilings beside the
best bench on record).

| Group | Typical | Elite | Ceiling | Bench reps (typical / elite / ceiling) |
|---|---|---|---|---|
| QB | 75 | 82 | 86 | 19 / 26 / 30 (few QBs bench) |
| RB | 77 | 85 | 90 | 21 / 29 / 34 |
| FB | 80 | 89 | 94 | 24 / 33 / 38 |
| WR | 72 | 79 | 83 | 16 / 23 / 27 |
| TE | 78 | 87 | 92 | 22 / 31 / 36 |
| Tackle | 81 | 91 | 99 | 25 / 35 / 43 |
| Guard / center | 83 | 93 | 99 | 27 / 37 / 43 |
| DL | 85 | 95 | 99 | 29 / 39 / 43 |
| Edge | 81 | 90 | 95 | 25 / 34 / 39 |
| LB | 79 | 88 | 93 | 23 / 32 / 37 |
| CB | 71 | 79 | 84 | 15 / 23 / 28 |
| S | 73 | 81 | 86 | 17 / 25 / 30 |
| K, P, LS | 70 | 78 | 83 | 14 / 22 / 27 (estimate) |

- Tackle and guard/center ceilings are 99 (Rob 2026-12-07); a 99 tackle is rarer (about 1 in 3,000) than a 99
  guard/center (about 1 in 850).
- Staff: Not set (#163, shown, no effect).

## Jumping roll (Locked 2026-12-07, Rob)
The same bell curve as the speed roll. Talent lifts it lightly. Clamped to 0–99 (specialists 55–90). Scale: 2 points
per inch of vertical, 99 = 45 in (inches = (rating − 9) ÷ 2). Checked against docs/research/measurables-by-position.md
(rounds 1–3 typical, combine elite, ceilings beside the best on record).

| Group | Typical | Elite | Ceiling | Vertical, in (typical / elite / ceiling) |
|---|---|---|---|---|
| QB | 73 | 84 | 90 | 32 / 37½ / 40½ |
| RB | 80 | 91 | 97 | 35½ / 41 / 44 |
| FB | 76 | 86 | 92 | 33½ / 38½ / 41½ |
| WR | 82 | 93 | 99 | 36½ / 42 / 45 |
| TE | 78 | 88 | 94 | 34½ / 39½ / 42½ |
| Tackle | 67 | 79 | 86 | 29 / 35 / 38½ |
| Guard / center | 66 | 77 | 83 | 28½ / 34 / 37 |
| DL | 68 | 79 | 85 | 29½ / 35 / 38 |
| Edge | 77 | 87 | 93 | 34 / 39 / 42 |
| LB | 80 | 91 | 97 | 35½ / 41 / 44 |
| CB | 83 | 93 | 99 | 37 / 42 / 45 |
| S | 83 | 92 | 97 | 37 / 41½ / 44 |
| K, P, LS | 69 | 79 | 85 | 30 / 35 / 38 (estimate) |

- WR ceiling 99 (Rob 2026-12-07).
- Staff: Not set (#163, shown, no effect).

## Stamina roll (Locked 2026-12-07, Rob)
No drill. Today's centres kept and **every ceiling 99** (Rob 2026-12-07): spread = (99 − typical) ÷ 3.09, so a 99 is
about 1 in 1,000 at every position and elite (the best 2.5%) lands where that curve puts it. Weight moves the centre
−1 per 10 lb over his group's average; talent lifts it lightly. Clamped to 0–99.

| Group | Typical | Elite | Ceiling | Spread |
|---|---|---|---|---|
| QB | 80 | 92 | 99 | 6.1 |
| RB | 85 | 94 | 99 | 4.5 |
| FB | 82 | 93 | 99 | 5.5 |
| WR | 85 | 94 | 99 | 4.5 |
| TE | 82 | 93 | 99 | 5.5 |
| Tackle | 82 | 93 | 99 | 5.5 |
| Guard / center | 82 | 93 | 99 | 5.5 |
| DL | 78 | 91 | 99 | 6.8 |
| Edge | 80 | 92 | 99 | 6.1 |
| LB | 82 | 93 | 99 | 5.5 |
| CB | 85 | 94 | 99 | 4.5 |
| S | 85 | 94 | 99 | 4.5 |
| K, P, LS | 70 | 88 | 99 | 9.4 |

- The elites bunch (91–94); the averages keep the positions apart. DL and specialists have the widest curves (more
  extremes both ways).
- Staff: Not set (#163, shown, no effect).

## Toughness roll (Locked 2026-12-07, Rob)
No drill. Today's centres kept and **every ceiling 99**: spread = (99 − typical) ÷ 3.09, so a 99 is about 1 in 1,000
at every position and elite (the best 2.5%) lands where that curve puts it. No body link; talent lifts it lightly.
Clamped to 0–99.

| Group | Typical | Elite | Ceiling | Spread |
|---|---|---|---|---|
| QB | 75 | 90 | 99 | 7.8 |
| RB | 80 | 92 | 99 | 6.1 |
| FB | 85 | 94 | 99 | 4.5 |
| WR | 72 | 89 | 99 | 8.7 |
| TE | 82 | 93 | 99 | 5.5 |
| Tackle | 85 | 94 | 99 | 4.5 |
| Guard / center | 85 | 94 | 99 | 4.5 |
| DL | 85 | 94 | 99 | 4.5 |
| Edge | 82 | 93 | 99 | 5.5 |
| LB | 82 | 93 | 99 | 5.5 |
| CB | 72 | 89 | 99 | 8.7 |
| S | 78 | 91 | 99 | 6.8 |
| K, P, LS | 60 | 85 | 99 | 12.6 |

- The men in the trenches and the fullback bunch high; receivers, corners and specialists have the widest curves.
- Staff: Not set (#163, shown, no effect).

## Arm strength roll (Locked 2026-12-07, Rob; placeholders, Tunables)
Drill: the radar gun (99 = 62 mph, 0.25 mph a point). Spread = (elite − typical) ÷ 1.96, so elite is the best 2.5%
and the ceiling (about 1 in 1,000) is typical + 3.09 spreads, at most 99. No body link; talent lifts it lightly.
Clamped to 0–99. Check: about one 62 mph arm a decade.

| Group | Typical | Elite | Ceiling | Spread |
|---|---|---|---|---|
| QB | 71 (55 mph) | 90 | 99 | 9.7 |
| RB | 50 | 70 | 82 | 10.2 |
| FB | 45 | 65 | 77 | 10.2 |
| WR | 50 | 70 | 82 | 10.2 |
| TE | 48 | 68 | 80 | 10.2 |
| Tackle | 38 | 58 | 70 | 10.2 |
| Guard / center | 38 | 58 | 70 | 10.2 |
| DL | 40 | 60 | 72 | 10.2 |
| Edge | 42 | 62 | 74 | 10.2 |
| LB | 45 | 65 | 77 | 10.2 |
| CB | 45 | 65 | 77 | 10.2 |
| S | 48 | 68 | 80 | 10.2 |
| K, P, LS | 55 | 75 | 87 | 10.2 |

- Staff: Not set (#163, shown, no effect).

## Mental roll (written 2026-12-07, Rob; every mental rating)
Mental ratings have no position table. Each is rolled around a centre set by his quality, his roles and his age:
- **Centre** = 46 + 0.55 × (level + talent − 50) (`mentalBase`, `mentalPerTalent`).
- **Pulled toward his level** by how much his roles weigh the rating: + relevance × (level + talent + 2 − centre) ×
  0.6, relevance = 0.7 × his role's weight ÷ 5 + 0.3 × his group's best other role's weight ÷ 5 (at most 1).
- **Age:** +0.8 a year past 22, at most +6.4.
- **Spread** 8; 5% of rolls are standouts or holes (spread ×2); the shared tails; past 90 squeezed ×0.5; clamped
  1–99.
- Per point of level + talent the centre moves 0.55 (a role that doesn't weigh it) to 0.82 (weight 5); one spread
  of talent (7) is about +4 to +5½. A prospect at 50 centres about 46–49, at 60 about 51–57, at 70 about 57–64.
- Room ×1.3 (the most of any column), growing latest: a sharp veteran is mostly made by development.
- **The talent link is a stand-in** (Rob 2026-12-07): the role weight review at the end of #184 is meant to replace
  it with a balanced overall, so the draft and development sort the mind by what wins on the field.
- Staff: Not set (#163, shown, no effect).

## Leadership roll (Locked 2026-12-07, Rob)
A personality trait, rolled almost at random: **centre 10, spread 3**, the shared tails, clamped 1–20. Small pulls from
his other traits, each per point away from 10.5: professionalism +0.15, competitiveness +0.10, work ethic +0.10,
resilience +0.10, ego −0.10 (above 10.5 only), coachability +0.05, loyalty +0.05; media and financial ambition none
(about ±2 at the extremes together). The **Captain** and **Mentor** archetypes list it in their profiles (about 16 and
15). No talent, position or body link. Staff: the same roll.

## Still to add
The convert check; ratings, potentials and room; development
dials; hidden traits; personality; tendencies; preferences; staff job ratings and traits; everything else rolled
when a person is made.

---

# Reviews at the end of #184
Done after every entry is ruled (Rob 2026-12-07).
1. **The stamina review: fatigue's size.** Below 80 energy every physical rating drops 0.3 points per energy point and
   technical and mental 0.1 (rulebook 25; at 60 energy physical −6). The ratings are now on real scales with
   different units per point, so a flat −6 costs very different amounts: +0.12 s on the 40, +0.06 s on the split,
   +0.12 s on the shuttle, +0.2 s on the 3-cone, 6 bench reps, 3 in of vertical. Rule fatigue in real units across
   every physical rating at once (an idea: "tired" about 2–3% of each measurable, "exhausted" about 5–6%).
   **Jumping must be included** (today the sim misses it).
2. **Update the injury list** (Rob 2026-12-07): data/health/health.json's injury types name the ratings each one
   dips (primary, secondary). Bring them in line with every ruling: new names (`agility` → quickness, `jumping_reach`
   → jumping), ratings split or moved since, and the types that dip nothing today (low ankle sprain, hip pointer).
3. **The role weight review** (Rob 2026-12-07): every role's weights set from what each rating actually does in the
   sim (each rating's swing, 50 → 99, in what the role wins), so the overall is balanced across every rating by what
   wins on the field. Mental ratings are underweighted today (QB 27% of the overall, most roles 0–10%; trigger
   alone 0–12%), though slow-reacting athletes should stink. **The goal is to replace the mental roll's talent link**
   (Part 12) with that balanced overall: the overall, the draft board and development then sort the mind by its real
   value.
   - **To do (Rob 2026-12-11, #108):** the Slot and H-back roles' weights are set in this review (the 00-systems #108
     weights stay unconfirmed until then; #70, #113 and #117 wait on it).
4. **The juke type rework** (Rob 2026-12-08: the juke and its five moves parked for a full rework). The draft ruling
   shown that day, as a starting point:
   - Juke stays a derived average of the five; the per-move definitions (dead leg, jump cut, spin, hurdle, stop and
     go) and the situation read (hurdle over a man going low, stop and go from the side or behind, jump cut under
     6 m/s, dead leg at speed; vision picks the right one, the wrong one keeps 40%).
   - The skill curve's flat floor (clamp(1 + 3 × (r − 0.75), 0.1, 2)) to e^(2.5 × (r − 0.75)), ×1.82 / 1.0 / 0.54 /
     0.32 at 99 / 75 / 50 / 30.
   - The spin's flat +0.12 miss and −0.20 wrap rated; its spin-out of an arm tackle a contest like break tackle's.
   - Each move's physical partner (dead leg change of direction, jump cut quickness, stop and go acceleration, spin
     balance, hurdle jumping; a short hurdle clips the tackler); today only the jump cut folds in quickness.
   - Scout lines per move.
   Ties to #178 (a button per move) and #179 (the Tackling Bible).
5. **To review (Rob 2026-12-11, open questions to settle in this bible):**
   - #165 one method for every person: scope it now, before more people systems are built? One way to generate, grow
     and decline, see, and move between jobs, replacing the separate ones?
   - #166 non-player traits (job ratings, GM scales) changing over a playing career: scope it with #165? (Also in the
     Development and Health Bible.)

# Known gaps (for #184)
Found while building this bible; each goes to the audit, and fixes to the session that owns the code.
1. ~~**Coverage recognition**~~ **Closed 2026-12-07: ruled as reading the defense (keys renamed, sent for
   everyone).** It still has the data key `finding_space`, filed under Receiving (ratings.json:57,
   card.h:62). The sim reads it only on the catchers (passplay.h:56, routes.cpp:96, :113) and the QB
   (passplay.cpp:1436); nothing reads the card's `FindingSpace`; management sends finding space for catchers and
   reading the offense for the QB (sim_team.h:225, :341). Breaks #89 Part E 7 and #163.
2. **Leg drive** is still `trucking` in data and the sim (#89 Part E 4). Ruled 2026-12-08: renamed to `leg_drive`
   (proposals/184-code-changes.md).
3. **Double teams** is filed under pass rush in data (ratings.json, card.h:75); Rob moved it to Run defence.
4. **Tendencies** are 0–99 in data (ratings.json "tendencies"); the design is 1–20 with the sim converting.
5. **Concentration's** data note says "drops and busted assignments"; #91 made it late reactions only. Closed
   2026-12-08: concentration cut.
6. **Dirtiness's** data note says "which flags"; #91 made it how severe.
7. **Body ratings** aren't on the rating card; where the sim reads them is for the audit.

8. **Staff job ratings:** the design has 33; data has 24 (the 9 group sliders aren't built); the projection rating's
   key is still `sc_potential`. Trades and cap management have no definition.
9. **Coach traits:** the list is unsettled (#35 parked).
10. **Injuries and potential:** progression.md calls #33 approved; #33's header says it isn't.
11. **Preferences:** #27's master list and 05 S1's list differ; agents' and executives' items aren't defined.
12. **Stale text:** 05 L2 still has freelancing under Checked out and 05 S4 the old leader tiers (#87 replaced both).
13. ~~**Man coverage is nearly empty**~~ **Closed 2026-12-07: ruled in man coverage's entry (the miss).** (found 2026-12-07): since #89 split it (flip hips, coverage footwork, press) and
    trigger owns the reaction, it sets only the undercut depth (coverage.cpp:1170), rubs (:1578) and the window
    (passplay.cpp:2276). What it owns is for its audit: **where he starts from** at the break (positioning,
    leverage, cushion, staying in phase), split cleanly from route squeeze's "staying in phase on deep routes"
    (Rob 2026-12-07: trigger is when he goes, man coverage where from). Its code changes join the list when ruled.

---

# Define
Three lists (bibles-index.md): **Terms** (football words; each goes into the [glossary](glossary.md)), **Rules**
(behavior not yet ruled) and **Measures** (a rating or number needing a definition or a way to measure it). Items in
other bibles' Define lists that came from an entry here are listed there, not here.

### Terms
- None waiting; the terms the Locked entries use are in the glossary's first fill (2026-12-10).

### Rules
- **The four reviews at the end of #184** (above): the stamina review, the injury list update, the role weight
  review, the juke type rework (Rob 2026-12-07, 2026-12-08).
- **Seeks contact** (Part 4, Rob 2026-12-09, from the hidden mechanics audit): injuries drift it toward avoiding
  contact, ribs harder; settle who owns the QB's slide (seeks contact, aggression, or the code's read).
- **The hidden mechanics audit's open questions** Q3 and Q10 (proposals/hidden-mechanics-audit-2026-12-08.md).
- **Known gaps** 2–12 (above), each to its entry's audit.

### Measures
- **Person generation, still to add** (Part 12): the convert check; ratings, potentials and room; development dials;
  hidden traits; personality; tendencies; preferences; staff job ratings and traits.
- **Play fake's pump rate** (about 3–5% of dropbacks): a Placeholder; decide Calibration metric or Design target
  (2026-12-10, from the reorganization's relabel).
- **Every Placeholder in the unlocked Parts** gets a label at its entry's review (2026-12-10).

# Tunables and calibration
Every Locked entry's [Tunable], Calibration metrics and Design targets are listed in
[tunable-and-calibration-index.md](tunable-and-calibration-index.md). The Scales are in each entry's Standard.

# Cross-references
Points to: every on-field bible (where each rating plays out), Knowledge and Fog (what's Shown and Fogged),
Development and Health (growth and injuries), Staff and Front Office (job ratings in use). Pointed to from: every
bible.

# Code changes
[proposals/184-code-changes.md](proposals/184-code-changes.md).

# Change log
The #184 log in 00-systems.md holds every Lock and amendment, dated. 2026-12-10: given the bible layout (branches,
Define, the index's labels; Rob).
