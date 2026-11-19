# Player progression (design backlog #1)

_Status: **approved by Rob 2026-11-18.** This is the progression spec; 00 §5 summarises it and it replaces the
development parts of 02 2b (D1, the development model, soft ceiling, development archetypes, per-area ages). All
numbers are placeholders to tune._

## What this replaces
- **Timing:** today development runs **once a year** at the league-year rollover (mgmt development.cpp
  `develop_one_year`). 00 §5 already says weekly; the code never did. This proposal makes it a **weekly step**.
- **Granularity:** today one growth number per area (physical / technical / mental) is added to every rating
  in that area. This proposal works **per rating**.
- **Development archetypes, prospect types and aging archetypes** (02 2b) are replaced by a **prospect
  profile** (where he arrives and where he can grow), a **growth curve** (when natural growth happens) and his
  **per-column peak, peak-end and cliff ages** (how he declines).
- **Per-play grades** (07 7.5) finally feed development, and a new **weekly practice grade** does the same
  for practice.

## Principles (Rob, 2026-11-18)
1. Growth happens **every week, all year**, so a player can come back from the offseason better. The offseason
   is not a boost, just more opportunity (no games, no game fatigue, so more weight-room and conditioning work
   fits in).
2. Growth is worked out **per rating**.
3. **Every point costs more the higher the rating** and the less room he has left to that rating's potential.
4. **Full pads is the best practice**: it trains every rating, with extra growth for contact skills, at the
   highest fatigue and injury cost (CBA cap: 14 a season).
5. **Decline runs from day one** but is outweighed early; it hits athleticism hardest.
6. **Development separates organisations.** The same 50-rated rookie reaches ~75 with a good environment and
   smart reps, or ~62 buried on the depth chart with low work ethic and bad grades.
7. **Playing badly limits growth.** Grades count, more on the negative side.
8. **Busts come from scouting, performance and injuries**, never from a built-in bust shape: a prospect scouted
   at 72–92 potential who was really a 73 is a first-round bust because he was misjudged, not because he
   failed to develop. Hits work the same way in reverse.
9. Hidden numbers stay hidden: no XP bar, nothing to spend, no rating potentials on screen.

---

_**One engine for every person (Rob 2026-11-19; #27 §0):** this model develops every person's ratings, staff included
(per-rating potentials, profiles, curves, per-area ages, the weekly step), with job-appropriate inputs and multipliers.
The physical columns, body maturity and injuries are the players' body layer. #13 designs the staff instance._

## 1. Rating columns
Four columns describe a player's profile and decide which rules a rating follows.

| Column | Ratings | Potential |
|---|---|---|
| **Size, strength and power** | strength, stamina, recovery, toughness, **arm strength, kick power, punt power, hit power, leg drive** (renamed from trucking: powering through tackles and falling forward); body weight (a measured fact that moves with this column) | **Hard** |
| **Speed and movement** | speed, acceleration, agility, change of direction, balance, jumping reach | **Hard** |
| **Technical** | every position skill: passing (except arm strength), ball carrying (except leg drive), receiving, blocking, pass rush, run defence (except hit power), coverage, kicking accuracy, long snap, returns | **Soft** |
| **Mental (processing)** | anticipation, play recognition, scheme discipline, pre-snap | **Soft** |

- **Technique stays technical** even where strength helps: power rush is the skill of executing a power rush
  (strength and length are its physical side); anchor, and the blocking power ratings, are technique.
- **Height, arm length and hand size never change.**
- **Leadership and hustle sit outside the columns** (section 9).

## 2. Potential (Rob's definition)
- **Every rating has a hidden potential** (its ceiling).
- **Overall potential is derived from the potentials of his position's main ratings**, weighted like his
  overall. If a rating's potential falls (e.g. an injury), overall potential falls with it, and vice versa.
- Scouts show overall potential as a **band**, which can be wrong; that's where most busts and hits come from.
- **Natural growth gets most of the way** to each rating's potential (~80 % of the room, **varied per player
  and tuned** so success isn't too consistent). **Invested growth** (practice, games, focus) carries him the
  rest of the way.
- **Hard potentials (size/strength/power, speed/movement):** growth stops there. A 95-speed rookie with 96
  speed potential never reaches 97.
- **Soft potentials (technical, mental):** past the potential, growth runs at a small share and each point
  costs steeply more, **capped at +3 per rating**. Players can study a little past their natural limit, never
  far.
- **Overall safety rail:** overall never ends more than **+3 above overall potential**; the soak checks it.
- **The top of the scale (Rob 2026-11-19).** **Generated players' overall potential is capped in the low 90s
  (placeholder 92)**: prospects, generated veterans at league start and the set history. A **93** is potentially the
  best player in the league; a **94–95** is the best player in league history at his position. Only the soft
  overshoot (+3, technical and mental, steeply costly) carries a 92-potential player past 92, so 95 is the practical
  ceiling and 94–95 happen a handful of times in a long save. Individual ratings still run to 99 (a 99-speed receiver
  is fine); the cap is on overall. Generation scales a player's rating potentials down when they would derive an
  overall potential above the cap. Targets for the soak (#20): the best at each position in a typical season about
  90–93; a 94+ at any position rare (placeholder: under one a decade league-wide per position).

## 3. The prospect profile (the matrix)
For each column a profile sets two things independently:
- **Arrival:** High / Mid / Low (where his ratings in that column start, relative to his position).
- **Room:** Big / Some / Little (how far that column's rating potentials sit above where he arrives).

So "arrives skinny, can't add strength" (Low / Little) and "arrives skinny, frame to fill out" (Low / Big) are
different profiles. Individual ratings vary around the cell, so two players with the same profile never look
identical. **Default room:** physical columns Little, technical and mental Some — unless the profile says
otherwise.

### Proposed profiles (24)
**SS** size/strength/power · **SM** speed/movement · **T** technical · **M** mental. Each cell is Arrival / Room.

| Profile | SS | SM | T | M | Scouts see / notes |
|---|---|---|---|---|---|
| **Blue chip** | High / Some | High / Some | High / Some | Mid / Big | Ready now and still growing; rare |
| **Pro-ready** | High / Little | Mid / Little | High / Little | High / Little | Close to a finished product |
| **Project player** | Mid / Some | High / Little | Low / Big | Low / Big | Elite tools, needs coaching |
| **Workout warrior** | High / Little | High / Little | Low / Some | Low / Some | Combine star; athletic ceiling already reached |
| **Technician** | Low / Some | Low / Little | High / Little | Mid / Some | Polished technique, limited athlete |
| **Film junkie** | Mid / Little | Low / Little | Mid / Some | High / Some | Sees the game early; physical limits |
| **Frame to fill out** | Low / Big | Mid / Some | Mid / Some | Mid / Some | Skinny now; the weight room will change him |
| **Maxed-out frame** | Low / Little | Mid / Some | Mid / Some | Mid / Some | Skinny and will stay that way |
| **Needs to drop weight** | High / Little | Low / Big | Mid / Some | Mid / Some | Speed and agility come as he slims (weight falls) |
| **Size prospect** | High / Some | Low / Little | Low / Big | Low / Some | Measurables you can't teach; very raw |
| **Small-school gem** | Mid / Some | Mid / Some | Low / Big | Low / Big | Dominated weak competition; big jump to the pros |
| **Overachiever** | Low / Little | Low / Little | High / Little | High / Little | Gets the most out of limited tools |
| **System product** | Mid / Little | Mid / Little | Mid / Little | Low / Some | College numbers inflated by the scheme; scouts tend to overrate a few technical ratings |
| **College veteran** | High / Little | Mid / Little | High / Little | High / Little | Older; earlier peak ages |
| **Late bloomer** | Low / Big | Low / Some | Low / Big | Low / Big | Little now, lots later (pairs with late curves) |
| **Position convert** | Mid / Some | High / Little | Low / Big (at the new position) | Low / Big | Athlete learning a new spot |
| **Young for class** | Low / Big | Mid / Some | Low / Big | Low / Big | Long runway; peak ages a year later |
| **Two-sport athlete** | Mid / Some | High / Some | Low / Big (odd highs in unusual skills) | Low / Big | Raw, surprising skills |
| **New to the game** | varies | varies | Low / Big | Low / Big | Started football late (abroad, another sport); physicals vary |
| **One-trick** | Low / Little | Low / Little | one skill High / Little, the rest Low / Little | Low / Little | One elite skill (speed, a pass-rush move, hands), little else |
| **Physical only** | High / Some | High / Some | Low / Little | Low / Little | Athlete who never quite learns the position |
| **Early peaker** | High / Little | High / Little | High / Little | Mid / Little | Good early, flat soon; early peak ages |
| **Balanced** | Mid / Some | Mid / Some | Mid / Some | Mid / Some | No standout strength or weakness |
| **Balanced developer** | Mid / Some | Mid / Some | Mid / Big | Mid / Big | Solid all round with real upside in skill and reads |

- **International** is an **origin flag**, not a profile: it can sit on any profile (New to the game is common
  but not required).
- **Where profiles come from in a class** (item #2): blue chips and pro-ready players cluster in round 1;
  project, frame, small-school and similar profiles fill rounds 2–7 and arrive in the **50s and 60s**.
  Frequencies live in the draft-class data and are tuned by the draft soak (#21).
- **Prospect age varies** (roughly 20–24+ at the draft) and changes his runway to his peak ages and his body
  maturity (below). The draft soak tests the age spread and its effect.
- **Scouting** shows the profile as notes ("frame to add strength", "elite tools, raw technique", "won't get
  faster"), fogged and sometimes wrong. The visible groups from 02 (Traits-based, Production-based, Polished,
  Project) stay as the headline. The exact profile appears only in hindsight.
- **Veterans and free agents** keep their profile for life; it describes what room is left.

## 4. Growth curves (when natural growth happens)
Each player gets a hidden curve at generation, independent of his profile (some pairings are more likely,
e.g. Late bloomer profile → late curves). A curve is the **share of his natural growth that lands in each pro
year** up to his peak ages. Shares below are for a 4-year run; data stretches them to each player's runway.
**No curve is a bust or boom shape**: every curve delivers the same total; only the timing differs.

| Curve | Y1 | Y2 | Y3 | Y4+ | Feels like |
|---|---|---|---|---|---|
| **Year-one leap** | 50 % | 20 % | 15 % | 15 % | Arrives raw, big jump as a rookie — prominent, not dominant |
| **Steady climb** | 25 % | 25 % | 25 % | 25 % | Even growth to his peak |
| **Second-year leap** | 20 % | 40 % | 20 % | 20 % | Quiet rookie year, breaks out in year 2 |
| **Late bloomer** | 10 % | 10 % | 25 % | 55 % | Little for two years, then grows into it |
| **Fast finisher** | 65 % | 30 % | 5 % | — | Gets where he's going fast, then flat |
| **Slow burn** | 15 % | 20 % | 25 % | 40 % | Long runway to a late peak (common for QBs) |
| **Stall and break** | 5 % | 5 % | 60 % | 30 % | Nothing, then a sudden jump |
| **Lifelong learner** | 20 % | 20 % | 20 % | 40 % | Technical and mental keep inching up past the usual peak |

- **Body maturity follows age, not pro year.** Natural growth in the two physical columns tapers with age: a
  21-year-old rookie still fills out, a 24-year-old mostly has. Beyond that, physical gains come from
  weight-room and conditioning volume, which fits better in the offseason.
- Natural growth runs **every week of the year** (all 52), offseason included.

## 5. The weekly calculation
Every week of the year, for every rating:

**Growth = (natural + practice + games) × cost(room, level)**, then **minus decline**.

### 5a. Natural growth
This year's natural share (curve × room, tapered by age for physical columns) spread over the year's weeks.
Within a column it goes to ratings **in proportion to their room** (a rating near its potential gets almost
nothing). A terrible environment wastes a little of it (×0.8–1.0, from the practice grade).

### 5b. Practice growth
- **Each session has a training list** (#22, approved 2026-11-19): its **level** (full pads, shells, helmets,
  walkthrough, classroom, strength and conditioning) sets the strength and its **focus** the ratings; every session is
  half the level's Standard and half the focus. Rep plans set each player's share of team snaps, and fatigue scales
  each session (Rested ×1.0 → Exhausted ×0.25). **Full pads trains every rating, with extra for contact skills**, and is the most effective type.
  Shells: technique. Walkthrough and film: mental. Conditioning: stamina and recovery. Weight-room sessions:
  size, strength and power.
- **Participation** (full / limited / none) decides how much of the week he actually did (#22 §7: Limited half
  and no contact; DNP classroom and half the walkthroughs).
- **Individual training** (one system): a **tunable share** of his practice growth (start ~20 %) moves to the
  chosen ratings; the rest get less. It doesn't add growth on its own; block 3 extra work adds volume at a small
  injury cost, earning about 20–95 % of its benefit by personality (#22).
- **× practice grade factor** (5d) **× column multipliers** (5e).

### 5c. Game growth
- **Snaps train the ratings his role uses**, weighted like his role's overall (a pass-rusher's snaps grow his
  rush moves far more than his coverage). Special-teams snaps train their own ratings.
- **× game grade factor** (5f). A season of bad games means little growth.

### 5d. The weekly practice grade (= practice quality)
**One number, 0–100, the same scale as game grades.** Worked out each week from Rob's list:
- **Personality:** work ethic, professionalism, coachability (how much coaching sticks).
- **Coaching skill:** the effective rating of whoever holds his group's duty (position coach, group slider,
  workload) and his side's coordinator.
- **Team morale and his own mood.**
- **Scheme understanding** (his proficiency in the scheme being run; item #3).
- **Fatigue, wear and injury** (item #32).
- **Off weeks (#31, approved 2026-11-19):** the model's grade is his best that week; an off week takes away (5 % of
  weeks at consistency 20, −3 to −5 · 35 % at 1, −4 to −12), re-centred (≈ +1.1 on the baseline) so the league
  average stays 60. No noise on weekly growth or decline.

Reported at the **Friday stop** (injury report and doctor's recommendations). Feeds practice growth, fog
(coaches watching), depth-chart decisions and mood. _Snap share and individual training were in Rob's list
too; they act as their own growth source (5c) and as a share of practice (5b) so they aren't counted twice._

### 5e. Column multipliers (each counted once)
| Input | Affects | Range |
|---|---|---|
| **Learning** (hidden trait 1–20) | technical, mental (also scheme knowledge and position proficiency speed) | ×0.8 → ×1.2 |
| **S&C coach** (effective rating on the S&C duty) | size/strength/power, speed/movement | ×0.85 → ×1.15 |
| **Weight room** (level 1–5) | size/strength/power (full), speed/movement (half) | ×0.9 → ×1.15 |
| **Training facility / practice fields** (1–5) | all practice growth | ×0.95 → ×1.08 |
| **Film and analytics facility** (1–5) | mental | ×0.95 → ×1.08 |
| **Staff stability** (years with his position coach: 1st, 2nd, 3rd+) | technical, mental | ×0.95 / ×1.0 / ×1.05 |
| **Season wear** (#32) | size/strength/power, speed/movement | ×1.0 to Some wear · ×0.8 at Heavily worn · ×0.6 at Beaten up (#32, Rob 2026-11-19) |
| **Mentor** (#8, placeholder) | mental | up to ×1.1 |
| **Medical staff** | no direct effect: fewer and shorter injuries mean more practice weeks | — |

### 5f. Grade factor (practice and games), harsher on the bad side
| Grade | 85+ | 70 | 60 (average) | 50 | 40 | 30 or less |
|---|---|---|---|---|---|---|
| Factor | ×1.3 | ×1.15 | ×1.0 | ×0.7 | ×0.45 | ×0.25 |

A player who grades badly all season gains little beyond natural growth, so young players need to be put in
positions to succeed.

### 5g. Cost: room and level
Every source above is multiplied by:
- **Room factor** = room ÷ (room + k), where room = rating potential − current. 80 with 95 potential grows far
  faster than 78 with 79.
- **Level factor** = (99 − r) ÷ (99 − r + taper). Near 99 everything is slow; 98 → 99 costs far more than
  50 → 51.

## 6. Decline
- **Every week from day one, small**, so early growth outweighs it.
- **Per-column ages** replace the 3-area ages and the aging archetypes: each player has a **peak start and a
  peak end for each of size/strength/power, speed/movement, technical and mental, plus one cliff age**.
  "Ageless" and "Burner" players are simply later or earlier ages. Typical order: speed and movement peak and
  fall first and hardest; size and strength hold a little longer; technical later; mental last and gentlest.
- **Practice and playing time slow decline** after the peak end. **Not playing speeds it up**, whether he's
  unsigned or sitting on a bench; a lost season does too.

## 7. Injuries (full design: #33, approved 2026-11-19; proposals/33-injury-impact.md)
- **Serious injuries lower current ratings.** They can be **earned back** through development.
- **Lost ratings come back faster than new growth** (Rob 2026-11-18) (the body knows the level: e.g. about 2× the
  normal rate until he's back to his pre-injury number, faster with a high **healing** rating). Shown as
  **Recovering from injury**.
- **Serious injuries have a chance to lower rating potentials**; a higher **healing** rating makes it less
  likely. Lower rating potentials lower overall potential (section 2).
- **Which ratings:** physical ratings and the body-dependent technical ones (e.g. footwork, release, change of
  direction in route running). **Mental ratings only from concussions** (repeated concussions can cost
  anticipation and play recognition). _(Agreed by Rob; confirm the exact lists at implementation.)_
- Weeks out mean no practice or game growth; natural growth continues.
- Repeated or major injuries are one of the three ways a player busts.
- **#33's numbers:** 35 injury types with primary and secondary ratings; Serious+ (4+ games) lose current ratings,
  earned back at 1.6–2.5× by healing (owed points count as room even past his peak); potential-loss chance 5 / 25 / 50 %
  by tier × the type's factor × healing × physios; the pre-injury mark follows age; injury rust from Moderate; a chance
  (not certainty) of an earlier cliff for Severe / Major. Soak: physical ratings don't drift down league-wide.

## 8. The offseason
The same weekly calculation. Offseason programme activities count as practice types; **attendance** (driven by
work ethic and professionalism, lowered by holdouts) sets how much he takes part. **No boost:** the offseason
simply has no games and no game fatigue, so more weight-room and conditioning sessions fit in.

## 9. Leadership and hustle
Outside the columns. **Leadership** grows slowly with years in the league, starting experience, captaincy and
professionalism, and declines late. **Hustle** follows work ethic and competitiveness, dips with low mood, and
falls with age only late. Neither is trained by practice type.

## 10. What you see
- **Development label**, general and updated weekly: **Room to grow · Nearing his ceiling · In his prime ·
  Starting to decline · Declining · Recovering from injury** (replaces D1's trend words; settles C29).
- **Weekly practice grade** at the Friday stop.
- **Sources of growth and decline** on the player's **Development** and **Health** pages, not in the rating's
  Why?, shown **by sign only** (+ / ++ / − / −−: "OL coaching (14.1) +", "Snaps ++", "Wear −"; a source with no
  clear effect isn't listed), never as shares of the change (#30, Rob 2026-11-19).
- **Practice reports:** "close to a jump", "frame filling out", "maxed out physically".
- **End-of-season development report** for the team: who grew, who didn't, and why.
- **Scout notes** for profile and curve hints; exact profile and curve only in hindsight.

## 11. AI and valuation
- AI teams develop players by exactly these rules (they invest less deliberately).
- **AI valuation (item #9):** a player is worth what he contributes over the years the team cares about. A
  win-now team weights this year; a rebuild weights years 2–4. An 80 with 85 potential beats a 60 with 87 for
  nearly everyone; higher overall also means less bust risk. Prospects are valued on overall **and** their
  scouted profile and curve hints.

## 12. Checks for the soak (feeds #20 and #21)
Rookie overall by round (non-blue-chips mostly 50s–60s) · prospect age spread and its effect · year-1 change
distribution · share reaching potential by profile (not too consistent) · bust and hit rates by round, and how
many come from scouting misses vs performance vs injuries · physical change by age · overall past potential
(≤ +3) · 90+ players per position · league mean overall drift · age at peak by position (keep the current
targets).

## Open points
1. ~~Practice types and their training lists; participation rules~~ — **done:** #22 approved 2026-11-19.
2. ~~Rust, fatigue and wear (#32), consistency (#31)~~ — **done** 2026-11-19. Mentors (#8): _TBD (Rob)._
3. ~~Per position or per role~~ — **done:** #26 approved 2026-11-19: snaps train the ratings of the role he filled
   (weighted like that role's overall) and that role's position's proficiency; per-role snaps from the depth chart
   until the sim reports them.
4. Injury impact on current ratings and potential: full design (#33).
5. Build: a **weekly step** replacing `develop_one_year`; rating potentials, profile, curve and per-column ages
   on every player; a migration for the 1946–2026 set history.
6. **Position primes (position review, 2026-11-19; docs/research/position-tiers.md).** For Rob's review with #2
   §9b: (a) **TE:** technical peak end and cliff about 2 years earlier (cliff 31–32 instead of 33–34), because real
   TEs stay near their peak 4–5 years and ours pile up stars; (b) **RB:** the extra RB decline (×1.25) starts at
   the cliff (29–30) instead of the physical peak end (27), so star backs get a prime of about 24–28; (c) **OL:**
   check whether the +3 soft ceiling builds up over the long OL plateau (OL stars rose from 12 to 41 between seasons
   10 and 20 in one seed) before changing OL ages; (d) **QB:** keep the long prime, and watch that the soft ceiling
   and long plateau don't over-fill the top (target about ×1.2–1.5 of roster share, #20 §2). All placeholders;
   odds and watch items, never caps.
