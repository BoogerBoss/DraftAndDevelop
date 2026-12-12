# Player progression (design backlog #1)

_Status: **approved by Rob 2026-11-18.** This is the progression spec; 00 §5 summarises it and it replaces the
development parts of 02 2b (D1, the development model, soft ceiling, development archetypes, per-area ages). All
numbers are placeholders to tune._

## What this replaces
- **Timing:** today development runs **once a year** at the league-year rollover (mgmt development.cpp
  `develop_one_year`). 00 §5 already says weekly; the code never did. This proposal makes it a **weekly step**.
- **Granularity:** today one growth number per area (physical / technical / mental) is added to every rating
  in that area. This proposal works **per rating**.
- **Development archetypes, prospect types and aging archetypes** (02 2b) are replaced (first by named profiles and
  curves, then by **#2's stacked rolls and development dials**, 2026-11-19) — originally a **prospect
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
(per-rating potentials, talent and room rolls, development dials, per-area ages, the weekly step), with job-appropriate inputs and multipliers.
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

## 3. How a player is built (replaced by #2, approved 2026-11-19)
_The 24 named profiles and the arrival / room matrix are **gone** (Rob 2026-11-19: no names at all). Full design:
proposals/02-draft-classes.md §3–§7._
- **Body first:** height, arm length, hand size, weight now and settled weight, inside per-position limits; the body
  moves the centre of each physical rating's bell curve (the only links between ratings).
- **Talent** (one roll: his level, never his shape) and **room** (one roll: good now vs good later; younger → more).
- **Every rating rolled on its own** on its position's bell curve (±8 placeholder, standout tails), so any
  combination happens. **Each rating's potential = current + room × column factor ± noise** (technical and mental
  have the most room, speed/movement the least), never below current; older prospects get less physical room.
- **Background facts** (age, school, international, convert, two-sport, new to the game, college injury) nudge the
  rolls; they are not types. **Veterans and free agents** keep their rolls; what room is left is the rest.
- **Scouting** shows "what the scout says" lines, fogged; the truth appears as words after his fourth pro season.

## 4. Development dials (replace the 8 named curves; #2 §5)
Every player gets **his own curve**: the position's base ages bent by four rolled dials, each with a **wide tail**
(placeholder 6 %, 2.5 × spread) and an **extreme tail** (0.5 %, 4 ×). Outliers are very important (Rob).

| Dial | Sets | Placeholder |
|---|---|---|
| Growth timing | When his natural growth lands: front-loaded, even or back-loaded | 0–2, centred on 1; later with more room and youth |
| Peak start | When he reaches his best | Position base ± about 1 year |
| Peak length | How long he stays there | Position base ± about 1.5 years |
| Decline rate | How fast he falls after | Position base × 0.7–1.4 |

- **No dial setting is a bust or boom:** timing moves *when* natural growth lands, not how much.
- **Each column follows the curve its own way:** speed and movement peak and decline first, size and strength hold
  longer, technical and mental grow longest and decline last.
- **Body limits stay hard:** no peak before 21; physical ratings still decline with age; the overall cap holds.
- The development measures (arrives within 6 of potential, room 15+, most growth after year 3…) and the outlier
  watch are testing targets
  (#2 §5).
- **Body maturity follows age, not pro year.** Natural growth in the two physical columns tapers with age: a
  21-year-old rookie still fills out, a 24-year-old mostly has. Beyond that, physical gains come from
  weight-room and conditioning volume, which fits better in the offseason.
- Natural growth runs **every week of the year** (all 52), offseason included.

## 5. The weekly calculation
Every week of the year, for every rating:

**Growth = (natural + practice + games) × cost(room, level)**, then **minus decline**.

### 5a. Natural growth
This year's natural share (his dials' curve × room, tapered by age for physical columns) spread over the year's weeks.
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
- **Individual training** (one system; as built by #133, 2026-12-11; numbers in data/practice/practice.json "training",
  every one a placeholder to tune): his focus is **one option of 1–3 ratings** (Speed: speed, acceleration; Hands:
  catching, catch in traffic, acrobatic catch; Elusiveness: juke's five moves; ... 41 rating options), offered when
  his role uses any of its ratings. **The shift:** 20 % of his weekly practice units (the ratings his role uses) move
  to the option's ratings his role uses, split evenly among them; a focused rating gets at most **2×** its own
  unfocused units, and what the cap holds back stays with the other ratings (the shift never adds growth).
  **Extra work (block 3):** each day he stays (20–95 % by personality) adds 0.7 units × his coach's quality ×
  fatigue, **split among the option's ratings** (a 1-rating option gets three times a 3-rating option's share).
  An old whole-group focus (a rating-group id) still works: the shift over the group, 0.35 units a rating a stay.
  **Other options:** Leadership (the 1–20 trait: stayed days add 0.012 × quality × (0.5 + leadership / 20) toward
  the next point, × 0.25 past 4 points above where he started - a soft potential); Learn the playbook (his weekly
  scheme-knowledge gain × 1.5, to the same staff cap); Maintenance at 30+ (post-peak and cliff decline × 0.85,
  practice wear × 0.9); Rehab (owed points lost to injury come back × 1.25); Position change (retraining toward a
  role of his group; stages at proficiency 40 / 60 / 80 / 95 with an estimated time); Put on / cut weight is #128's
  (an offseason plan goal only, never offered in season; 8b); tendency work is #137's (not built). Motor, hidden traits
  and the other personality traits are never trained. Physical options train in season like any other (the offseason
  programme's focus is #128's plan, 8b). **AI and suggestions:** rehab when hurt; a position change when another role would grade 2+
  better; maintenance at 30+; the weakest rating option (role-weighted, options weighing 3+) for players 25 and under
  with 4+ points of room; else the playbook below scheme knowledge 9; else leadership at 14+. Each suggestion names
  its coach (the S&C coach for physical options, rehab and maintenance; the position coach or the ST coordinator)
  and a reason. AI teams take it at camp and re-check rehab monthly; yours keep what you set ("staff" hands a player
  back). A monthly line per team (log kind `training_progress`) names its biggest gains on the options' ratings.
  The Training tab (training_tab; the person page, GameSession::training, Front's `training` rows) shows the option
  and its ratings, the shift's line, extra work (stayed of days), the season's points on the option and the part from
  training, the suggestion and the drivers (snaps, age, the development label). Measured at batch end.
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

Reported at the **Saturday stop** (injury report and doctor's recommendations). Feeds practice growth, fog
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
- **As built:** the programme's start (`offseason_programme_start`, startDays after the league year; was misnamed
  `offseason_programme_end`) sets each rostered player's attendance (practice.json "offseason": base 0.62 + work ethic
  0.03, professionalism 0.02, coachability 0.015 a point from 10; veterans 4+ accrued with professionalism under 9 ×
  0.6; × the sponsor and facilities slots). Each weekly step in the programme trains progression.json
  `offseasonWeek` per column × attendance (ratings his role doesn't use × `unusedShare`); outside it, his own summer
  work (`summerShare` × work ethic / 10.5). The old "gainMax when phase 3 ends" effect was never read and is gone.

### 8b. Individual offseason plans (#128; as built 2026-12-11)
Numbers: data/practice/practice.json "offseasonPlan", every one a placeholder to tune (the ones neither the proposal
nor the person Bible gives are marked "placeholder (#128)"). Code: mgmt offseason_plan.h / .cpp.
- **The plan step** comes at the season's end, **after the futures to-do** (#81 A4): AI teams at once, yours once you
  answer the futures (log `offseason_plans`; a to-do until phase 1). A league begun after the season's end gets its
  plans at phase 1; players who arrive later (the draft, free agency) get their coaches' suggestion at phase 1.
- **A plan is one option:** #133's list as offered to him (less a position change, which runs through camp and the
  season) or a **weight goal**: Put on (a little weight / weight / a lot of size: +3 / 6 / 9 lb) or Cut (a little /
  weight / a lot: −3 / 6 / 9 lb). Weight is never an in-season option.
- **Limits:** the largest step by the body group of the position he plays (CB 1, tackles, guards / centres and DL 3,
  specialists 1, the rest 2; +1 when he plays away from the body group he was made at, except CB), and never past that
  body group's weight limits (person-rolls.json). placeholder (#128): the steps (#158).
- **Suggestions** (his S&C and position coaches, with a reason): rehab when hurt (via #133); else the S&C coach's
  **size pick**: his weight against his body group's mean + the coordinator's scheme lean (6 lb a lean step: power run
  heavier OL / TE / FB / RB; zone, Air Raid and spread lighter OL; 3-4 heavier DL and LB; nickel base lighter LB and S),
  a goal when more than 1.25 body-group sds off, one step for each 6 lb past that, to his limits; a man under 25 whose
  settled weight is 6+ lb off gets a step toward it; else #133's suggestion (a position change becomes Conditioning).
  You apply one plan to the team or a position group, change any player, or hand them back ("staff"). AI teams take
  their coaches' suggestions by the same rules.
- **Two parts.** On his own (season end to phase 1, April 6): a week's work = 0.62 + 0.03 × 2 (work ethic counts
  double) × (work ethic − 10) + 0.02 × (professionalism − 10) + N(0, 0.1); no coaching. With the coaches (phases 1–3, to
  the end of OTAs, June 8): attendance = his programme attendance (above) + any phase-1 word + N(0, 0.1); an attended
  day's work = 0.85–1.15 by the S&C coach (physical coaching and conditioning, 0.4), his position coach's quality (0.3)
  and the weight room (0.3); skipped days are his own work. While the plan runs, a rating option takes #133's 20 %
  shift of the offseason's weekly units (nothing extra in total); rehab, maintenance and the playbook work as in season.
- **Phase-1 check-in** (log `plan_checkin`): his own weeks' mean work — ahead 0.80+, behind under 0.52, else on track
  — as his position coach reads it (a word off with chance 0.3 × (1 − his quality)). You can change the goal or have a
  word (#6 talk, situation "Behind on his offseason plan"; landed +0.06 on his programme attendance, backfired −0.05);
  unanswered words close at the plan's end. AI head coaches have the word, and an AI coach drops a behind man's weight
  goal of 6+ lb a step.
- **The plan's end** (the end of OTAs): score = his weeks' mean work + his body (a goal toward his settled weight +0.1;
  a veteran 30+ cutting −0.08) + N(0, 0.12). **Met** at 0.66+, **Missed** under 0.49, else **Partly** (target: met
  55–65 %, partly ~25 %, missed 10–20 %). A weight goal moves its full pounds when Met, half (rounded) when Partly, none
  when Missed, never past his limits. **Per 3 lb gained** (person Bible, locked 2026-12-06): strength +1.5, anchor +1
  (OL, DL, Edge) or leg drive +1 (RB, FB, TE, WR, QB), speed −1, **quickness** −1 (not "agility": the Bible wins); a
  loss the reverse; in proportion to the pounds, on the rating and its potential.
- **Camp check-in** (log `plan_result` a player for yours, `plan_results` a team): each plan's result, the weight
  change and the ratings it moved. A Cut weight goal missed with a score under 0.38 adds 0.25 to his out-of-shape
  chance (#32).
- **Weight is fixed** from camp to the season's end: nothing else moves it. Weight clauses (03 B8) are dropped, so a
  missed plan is never fined (#107); "let himself go over the summer" is dropped (the person Bible).
- **What you see:** GameSession `offseason_plans()` (the step's view: each player's plan, set by, the suggestion with
  its coach and reason, the options and weight goals open to him, phase 1's read, the result), `set_offseason_plan`,
  `apply_offseason_plan`, `offseason_plan_talk` (journalled; a save replays them); Front's `plans` rows. To-dos: the
  plan step (a decision; delegate hands every plan to the staff), the phase-1 check-in and the camp results (FYI).
- Soak (20-soak-register.md #128): `plans_summary` (met / partly / missed, weight goals by size, "a lot of size" by
  group, badly missed cuts). Measured at batch end.

### 8c. Camp theme (#127; as built 2026-12-11)
Numbers: data/practice/practice.json "campTheme" (the proposal's starting numbers, "to be set by testing"; numbers it
doesn't give are marked "placeholder (#127)"); mood.json reasons camp_marathon, camp_business, lost_battle. Code: mgmt
camp_theme.h / .cpp. Nothing tuned (Rob approves tuning first).
- **One theme a team**, separate from the practice plan. A week before camp (`suggestDays` 7, placeholder) the head
  coach suggests one with a reason (log `camp_theme_suggest`; your to-do, a decision); you pick (`set_camp_theme`)
  until camp opens. **Named at camp opening** (log `camp_theme`, the news line "<Team>' camp theme: Ground and pound");
  yours is your pick or his suggestion; AI teams' head coaches roll one. The code of conduct meeting (#107) isn't built:
  the theme is named at the camp-opening step instead.
- **AI pick** (weights, all placeholder): base 1; a new scheme (either side's team scheme knowledge under 11) ×4
  Install, else ×0.5; the direction (#80): Win now ×1.6 and Contending ×1.3 on the six 4-week themes (The You You Could
  Be ×0.3 / ×0.6), Retool ×1.4 1 on 1s and The You You Could Be, Rebuild / Blow it up ×2 Marathon and 1 on 1s, ×2 / ×2.5
  The You You Could Be, Business as usual ×0.3 / ×0.2; the head coach's coaching style (#95) ±6 % a point from 10
  (Taskmaster: Business as usual, Conditioning; Player's coach: Marathon) and run ↔ pass (run-first: Ground and pound;
  pass-first: Drop back pass). The suggestion is the top weight, its reason the biggest lean.
- **Rating themes** apply on **game days of regular-season weeks 1–4 only** (the week-4 game included), then end.
  Two-sided: offence = QB RB FB WR TE OL, defence = DL Edge LB CB S, `all` = everyone. The bridge adds them where it
  reads ratings (rulebook 69). Ground and pound: O +5 vision, run block power / technique / footwork; D +5 block
  shedding, anchor. Red zone: O +5 leg drive, catch in traffic; D +5 tackling, pass breakups. Drop back pass: O +5
  progressions; D +3 man coverage, +3 zone coverage. Turnover battle: O +5 ball security, throw under pressure, short
  accuracy; D +5 interceptions, hit power.
- **Install:** the scheme's weekly gain (#3) × 1 / (1 − 0.4) (the learning period about 40 % shorter), players in their
  first season with the team × 2, from camp to week 4's game (the staff's cap unchanged).
- **Conditioning:** injury proneness −3 (kept 1–20) where proneness is read (games out, nagging) in weeks 1–4, and the
  in-game injury risk × 0.85 in weeks 1–4 (placeholder: proneness sets no injury frequency in the build, so the
  proposal's "about −15 %" is a direct multiplier); out-of-shape players fixed at the first preseason game. **Not
  built:** stamina recovery +10 % (the sim no longer reads a recovery rating; no management-side dial).
- **1 on 1s:** the #28 read on your roster narrows × 2 (band narrowing) from camp to week 4; battle reads' noise × 0.5
  (placeholder).
- **Marathon not a race:** mood +5 (reason camp_marathon, shaped by personality as every reason) fading to nothing at
  week 4's game; pair chemistry: this camp's share of the pair's practice time × 1.5 (for the season) and starts in camp,
  preseason and weeks 1–4 × 1.5. Chemistry only (Rob: no buy-in, cohesion or mentor lift).
- **The You You Could Be:** named → every player on the roster and practice squad rolls 75 % once; a hit on a player
  before his peak (his role's weighted peak start) adds +1 to every rating's potential (to 99). Cost: reading the
  offense −5 and reading the defense −5 for the whole team in weeks 1–4.
- **Business as usual:** weeks 1–4 +5 scheme discipline, reading the offense, reading the defense; penalties about
  10 % less likely (the discipline the bridge sends: 100 − (100 − d) × 0.9^(1/1.3), the sim's foul curve); mood −5
  (camp_business, held, not fading) until week 4's game. After it everything ends together: buffs off, the reason
  removed (log `camp_theme_end`).
- **Position battles** (every camp; numbers placeholder): you name up to 6 (2–3 players at one package/slot, from the
  suggestion day to the cut-down; `name_battle` / `drop_battle`). AI teams name one where a base starter's backup is
  within 2.0 on the staff's grade, up to 3. A battler practises with the first team at 1/n of its reps (the rest at
  second-team value) and takes (starter's share + (n − 1) × the second string's) / n of each preseason game's snaps.
  Each camp week the position coach reads it (log `battle_read`): the staff's grade + N(0, 3) a week; margin under 1
  "too close to call", under 3 "slightly ahead", else "clearly ahead". At the cut-down (before the cuts) the winner is
  the best role overall + 0.1 × (his last practice grade − 60); each loser takes "Lost his position battle" (−2, 6
  weeks; bad news grows with ego). The depth chart is not changed: the winner is reported.
- **What you see:** GameSession `camp_theme()` (the theme, its text, by, the suggestion and reason, the ten to pick from,
  the window, buffs on, the boosted players' ratings each with the "Camp theme" marker and delta from naming through
  week 4, the battles with the latest read and winner, The You You Could Be's hits, the end-of-camp line),
  `set_camp_theme`, `name_battle`, `drop_battle` (journalled; a save replays them); Front's `campTheme`; the person
  page's rating rows carry `campTheme` {marker, delta, on}; the export's team `campTheme`. The end-of-camp report line
  at the cut-down (log `camp_theme_report`, a to-do).
- Soak (20-soak-register.md #127): `camp_theme_summary` (picks by theme, the top share). Measured at batch end.

## 9. Leadership and hustle
Outside the columns. **Leadership** grows slowly with years in the league, starting experience, captaincy and
professionalism, and declines late. **Hustle** follows work ethic and competitiveness (week to week, buy-in moves it, #87; mood does not), and
falls with age only late. Neither is trained by practice type.

## 10. What you see
- **Development label**, general and updated weekly: **Room to grow · Nearing his ceiling · In his prime ·
  Starting to decline · Declining · Recovering from injury** (replaces D1's trend words; settles C29).
- **Weekly practice grade** at the Saturday stop.
- **Sources of growth and decline** on the player's **Development** and **Health** pages, not in the rating's
  Why?, shown **by sign only** (+ / ++ / − / −−: "OL coaching (14.1) +", "Snaps ++", "Wear −"; a source with no
  clear effect isn't listed), never as shares of the change (#30, Rob 2026-11-19).
- **Practice reports:** "close to a jump", "frame filling out", "maxed out physically".
- **End-of-season development report** for the team: who grew, who didn't, and why.
- **"What the scout says" lines** (#2 §9); the truth about his rolls only in hindsight, as words.

## 11. AI and valuation
- AI teams develop players by exactly these rules (they invest less deliberately).
- **AI valuation (item #9):** a player is worth what he contributes over the years the team cares about. A
  win-now team weights this year; a rebuild weights years 2–4. An 80 with 85 potential beats a 60 with 87 for
  nearly everyone; higher overall also means less bust risk. Prospects are valued on overall **and** their
  scout lines and timing reads (#2).

## 12. Checks for the soak (feeds #20 and #21)
Rookie overall by round (#2 §8 watch items) · prospect age spread and its effect · year-1 change
distribution · share reaching potential by room and timing (not too consistent); outlier watch (#2 §5) · bust and hit rates by round, and how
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
5. Build: a **weekly step** replacing `develop_one_year`; rating potentials, body, room, dials and per-column ages
   on every player; a migration for the 1946–2026 set history.
6. **Position primes (position review, 2026-11-19; docs/research/position-tiers.md).** For Rob's review with #2
   §9b: (a) **TE:** technical peak end and cliff about 2 years earlier (cliff 31–32 instead of 33–34), because real
   TEs stay near their peak 4–5 years and ours pile up stars; (b) **RB:** the extra RB decline (×1.25) starts at
   the cliff (29–30) instead of the physical peak end (27), so star backs get a prime of about 24–28; (c) **OL:**
   check whether the +3 soft ceiling builds up over the long OL plateau (OL stars rose from 12 to 41 between seasons
   10 and 20 in one seed) before changing OL ages; (d) **QB:** keep the long prime, and watch that the soft ceiling
   and long plateau don't over-fill the top (target about ×1.2–1.5 of roster share, #20 §2). All placeholders;
   odds and watch items, never caps.
