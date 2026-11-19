# #22 Practice types, the weekly schedule and practice participation — proposal

_Status: proposal for Rob's review (2026-11-18). Group 2 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

## What exists today
**Docs**
- **Day types (04 P1, 00 §10):** day off · recovery / treatment · walkthrough · film / meetings · shells · full pads ·
  conditioning. Full pads is "the most effective practice for growing every rating, most of all the contact skills;
  highest fatigue and injury cost; capped by the CBA limits" (04 P1, Rob 2026-11-18; progression.md principle 4).
- **Intensity and focus (04 P1b):** intensity Light / Normal / High; focus opponent prep, development, situational,
  one position group; weather prep is a focus (09 Seg 2).
- **Slots (09 Seg 2):** three slots a day, each holding a P1 type. 09's standard week also puts **"Light"** (Fri slot 2)
  and **"Travel"** (Sat slot 2) in slots, which are not P1 types; P1 has **Conditioning**, which 09's week never uses.
  00 §10 and 04 P1 hand the reconciliation to this item.
- **Limits (04 T3, 09 Seg 2, 00 §10):** 14 padded practices a season, 11 of them in the first 11 weeks and 3 in the
  last 6; at most one a week (two in one week, once, in the first 11); ≤ 3 h on the field a day (+30 min of position-coach
  work; helmet-less walkthroughs don't count); one padded practice a day in camp; no live contact in voluntary work; a
  locked full day off each week (default Tuesday); the day before a game is locked. Thursday-game and bye-week rules in
  09 Seg 2. The planner won't confirm an illegal week.
- **Individual work (04 #7, 09 Seg 2, 00 §10):** per-player focus on a rating group or a new position; quality from the
  position coach and coordinator; **extra training** in the third slot if the player is willing (no fatigue, slight
  injury risk); **one system** (Rob 2026-11-18). Progression.md §5b: a tunable share (~20 %) of his practice growth moves
  to the chosen ratings; extra reps add volume at a small injury cost.
- **Who runs practice (04 #9, 00 §10):** whoever holds the **running offence / defence practice** duty (04 A4).
  _08 I2 still lists "practice plan → head coach" as the default owner; 04 #9 (Rob 2026-11-18) supersedes it — stale text._
- **Offseason programme (04 P2, T4; progression.md §8):** phases S&C only → individual drills → OTAs and minicamps; focus
  strength / speed / technique / film / weight targets / rehab; at the facility or on his own; adherence from work
  ethic, professionalism, coachability. Offseason activities "count as practice types" (progression.md §8).
- **Participation:** 04 #17a names the three levels (did not practise / limited / full) for the injury report; the
  rules are "to be designed with #22 and #32" (progression.md §5b).
- **Training lists:** progression.md §5b needs one per type. "Scheduling beyond the defaults costs fatigue and
  morale" (09 Seg 2, 00 §10) has no numbers.

**Code and data** (mgmt practice.cpp, data/practice/practice.json)
- Seven day types with fatigue, injury weight, rust, growth **by area** (physical / technical / mental), contact flag
  and install. **One type per day** (a 6-entry week), not three slots.
- Intensity and focus multipliers; AI weeks `typical`, `noPads`, `recovery` (recovery week when team mean fatigue
  > 0.42).
- Pads cap: season total and a "first half" share (`firstHalfFullPads` 11 against half the season's weeks). **It does
  not check the 11-in-the-first-11-weeks rule as written, nor one per week, nor the hours cap.**
- Contact skills grow only from full pads, for players ≤ 29 (`contactGrowth`). Practice growth is a season total
  (`practiceUnits`) used once a year. Individual training: up to 8 players a team, focus by area. Offseason programme
  and camp are one-off lumps at the end of each phase.
- **No participation:** every healthy player on the 53 and practice squad does everything; the injured do nothing.

## Principles
1. **One vocabulary.** A day has three slots; each slot holds one **practice type** (or a calendar entry such as
   Travel). "Day type" goes away.
2. **Full pads is the best practice**, rating by rating, at equal intensity and focus: no other type trains any rating
   more. Other types are cheaper, narrower, or allowed when pads are not.
3. **Every type has a cost profile**: fatigue, injury risk, contact level, field minutes. The choice each week is
   growth and sharpness against freshness and health.
4. **The planner never lets you break the CBA**, and delegation never builds a silly week (09 6g).
5. **Practice is mostly automatic.** The default presets are good; you change them when something changed (a short
   week, a tired team, a young roster).
6. **Players don't all get the same reps.** Starters get the team reps; backups and the practice squad live on the
   scout team, which is why that duty exists (04 A4).

## The design

### 1. The week grid
- **A day = 3 slots** (morning, afternoon, evening). Each slot holds one of:
  - a **practice type** (section 2) with an **intensity** (Light / Normal / High) and a **focus** (opponent prep ·
    development · situational · one position group · weather), as 04 P1b;
  - **Rest** (nothing scheduled; 09's "Off" in a slot);
  - **Travel** (locked by the schedule; see 3);
  - **Game** (game day uses all three).
- **Day off** is a day status, not a slot: the CBA's 24-hour day off (09 Seg 2). Only treatment for injured players
  and QB-coach meetings are allowed on it.
- **Extra training** (individual work) is attached to slot 3 of every practice day: it happens **after** the team's
  last session, whatever slot 3 holds, unless the day is a day off, game day or travel day (section 5).

**09's "Light" and "Travel", reconciled:**
| 09 entry | Becomes |
|---|---|
| Fri slot 2 "Light" | the **Helmets** practice type (a light team practice in helmets, no pads, no contact) at Light intensity. Real Friday practices are helmets-and-shorts sessions. |
| Sat slot 2 "Travel" | a **Travel** calendar entry, locked; travel fatigue per #32 |
| Mon slot 3 "Off" | **Rest** |
| P1 "Conditioning" | a practice type, used by default on Monday for players who didn't play (section 4) and heavily in camp and the offseason |

### 2. The practice types (20)
**Contact level:** None · Thud (contact, no tackling to the ground) · Live. **Padded** = counts toward the CBA padded
cap. **Field min** = minutes toward the 3-hour cap (walkthroughs without helmets, meetings and the weight room don't
count). **Fatigue** uses the existing 0–1 scale (practice.json). **Injury** is a weight per participant-slot (full pads
= 1.0). **Rust** is the change to his rust level (#32: only game snaps, shells and full pads wear it off, 04 T2; the
partial-pads periods below are shells periods).

| # | Type | Contact | Padded | Field min | Fatigue | Injury | Rust | When |
|---|---|---|---|---|---|---|---|---|
| 1 | **Full pads** | Live | Yes | 120 | 0.14 | 1.0 | −0.50 | Season, camp |
| 2 | **Scrimmage** (game situations, officials, tackling to the ground) | Live | Yes | 150 | 0.20 | 1.3 | −0.60 | Camp only |
| 3 | **Joint practice** (#19) | Live | Yes | 120 | 0.16 | 1.15 | −0.50 | Camp only |
| 4 | **Shells** (helmets and shoulder pads) | Thud | No | 110 | 0.07 | 0.30 | −0.35 | Season, camp |
| 5 | **One-on-ones** (OL v DL, WR v DB, RB/TE v LB) in shells | Thud | No | 45 | 0.06 | 0.35 | −0.20 | Season, camp |
| 6 | **Team run** (inside run, 9-on-7) in shells | Thud | No | 60 | 0.07 | 0.40 | −0.30 | Season, camp |
| 7 | **Tackling circuit** (bags, form and thud tackling) in shells | Thud | No | 30 | 0.04 | 0.15 | −0.10 | Season, camp |
| 8 | **Helmets** (09's "Light"; also OTA team sessions) | None | No | 90 | 0.04 | 0.10 | 0 | All year except phase 1–2 |
| 9 | **Skeleton** (7-on-7, no linemen) | None | No | 60 | 0.05 | 0.10 | 0 | All year except phase 1–2 |
| 10 | **Position drills** ("indy", by group) | None | No | 60 | 0.04 | 0.15 | 0 | All year from phase 2 |
| 11 | **Special teams** | None | No | 45 | 0.04 | 0.15 | −0.35 for K / P / LS only | Season, camp, OTAs |
| 12 | **Walkthrough** (helmet-less) | None | No | 0 | 0.01 | 0 | 0 | All year from phase 2 |
| 13 | **Film / meetings** (own and opponent film, install) | None | No | 0 | 0 | 0 | 0 | All year |
| 14 | **Conditioning** | None | No | 45 | 0.06 | 0.10 | 0 | All year |
| 15 | **Speed and agility** | None | No | 40 | 0.05 | 0.12 | 0 | All year |
| 16 | **Weight room** | None | No | 0 | 0.04 | 0.05 | 0 | All year |
| 17 | **Recovery / treatment** | None | No | 0 | −0.22 | 0 | 0 | All year |
| 18 | **Rehab** (injured players only) | None | No | 0 | −0.10 | 0 | 0 | All year |
| 19 | **Own workouts** (away from the facility) | None | No | — | 0.03 | 0.05 | 0 | Offseason dead periods |
| 20 | **Extra training** (individual, after practice) | None | No | ≤ 30 | 0 | 0.05 | 0 | Practice days |

- **Scrimmage and joint practice are full-pads sessions** (same training list) with their own extras: a scrimmage
  is evaluated like a game (fog and position battles, #28) and clears rust like snaps; a joint practice adds scouting
  of the partner (#19). Their higher cost is the price of those extras.
- **Partial periods (5–11):** players not in the period do **position drills** in the same slot (e.g. linemen during
  skeleton). The slot's field minutes are the longest period's.
- **Fatigue, injury and rust values for 1, 4, 12–14 and 17 are today's practice.json numbers**, now per slot.

### 3. Training lists (feeds progression.md §5b)
Strength per rating, per slot, relative to full pads: **Full** 1.0 · **High** 0.8–0.9 · **Medium** 0.5–0.6 · **Low**
0.25–0.3 · **Trace** 0.1. Ratings use 02 2a / ratings.json names. **Contact skills** (data list): tackling, hit power,
block shedding, pursuit, anchor, double teams, power rush, every run- and pass-block rating, lead block, blocking in
space, break tackle, leg drive, stiff arm, ball security, catch in traffic, press, route squeeze, hand fighting.

| Type | Trains |
|---|---|
| **Full pads / Scrimmage / Joint** | **Every rating 1.0; contact skills 1.5.** Install 0.7 (scrimmage 0.5, joint 0.4) |
| **Shells** | Technical (non-contact) 0.6 · contact skills 0.4 · speed/movement 0.3 · size/strength/power 0.2 · mental 0.4 · install 0.6 |
| **One-on-ones** | Pass block (power, technique, footwork) · pass rush (speed, power, technique rush, get off) · release · press · man coverage · coverage footwork · flip hips · hand fighting · short / medium routes: High 0.9 · mental Trace |
| **Team run** | Run block (all) · lead block · double teams · block shedding · anchor · vision · ball security · break tackle · run-defence tackling: High 0.8 · play recognition, scheme discipline Medium 0.5 · install 0.5 |
| **Tackling circuit** | Tackling 0.8 · pursuit 0.6 · hit power 0.4 · ball security (strip drills) Low 0.3 |
| **Helmets** | Technical non-contact Medium 0.4 · pre-snap, scheme discipline Medium 0.5 · speed/movement Low 0.2 · install 0.6 |
| **Skeleton** | Short / medium / deep accuracy · progressions · release speed · routes · catching · ball tracking · finding space · zone / man coverage · pass breakups · interceptions · route squeeze: High 0.8 · anticipation, play recognition Medium 0.6 · install 0.4 |
| **Position drills** | His group's non-contact technical ratings High 0.8 · his group's contact skills Low 0.3 · speed/movement Low 0.3 |
| **Special teams** | Kick / punt power and accuracy · long snap · returns: High 0.9 · coverage tackling, blocking in space Medium 0.4 |
| **Walkthrough** | Scheme discipline, pre-snap 0.8 · anticipation, play recognition 0.5 · technical Trace · install 0.5 |
| **Film / meetings** | Anticipation, play recognition 0.8 · scheme discipline, pre-snap 0.6 · install 0.4 · coaches watch film: fog (#28) |
| **Conditioning** | Stamina 0.9 · recovery 0.8 · speed, acceleration Low 0.3 |
| **Speed and agility** | Speed, acceleration, agility, change of direction, balance, jumping reach: High 0.8 |
| **Weight room** | Strength 0.9 · arm strength, kick power, punt power, hit power, leg drive 0.6 · toughness 0.5 · speed/movement Trace · body weight moves toward his target (offseason focus) |
| **Recovery / treatment** | Mental Trace 0.1 (as today); clears fatigue and wear (#32); treatment step for the injured |
| **Rehab** | Speeds return (adds a treatment roll, 04 #20); maintenance only: size/strength/power of uninjured body parts Low 0.2 |
| **Own workouts** | His offseason focus area at 0.5, × adherence; no coaching multipliers (no position coach, 04 P2) |
| **Extra training** | His individual-training focus ratings (or new-position proficiency) at 0.5 |

- **Ratings his role doesn't use** take a share of each list (today's `unusedRatingGrowth` 0.3), so a guard's full
  pads don't build a kicker. Leadership and hustle are never trained (progression.md §9). Height, arm length and hand
  size never change.
- **The rule check:** no row exceeds 1.0 on any rating, so full pads is the best type for every rating at equal
  intensity and focus (High intensity and a group focus multiply every type alike).
- **Install** (game-plan readiness, practice.json `install`) stays as today, summed per slot.
- **Old limits retired:** the age-29 cap on contact growth and the separate `contactGrowth` lump go; contact skills
  are just weighted ratings in the list.

### 4. Reps: who gets how much of a slot
Team periods (full pads, scrimmage, joint, shells, team run, helmets, skeleton) are split by the depth chart:
| Rep group | Share of the slot's training |
|---|---|
| First team (starters and main rotation) | 1.0 |
| Second team | 0.7 |
| Scout team (the rest, practice squad) | 0.6 × scout-team factor |

- **Scout-team factor** = 0.8 + 0.3 × (effective rating on the **Scout team and youth development** duty ÷ 20)
  (04 A4). A strong duty holder makes scout-team reps nearly as useful as second-team reps; the scout team's look also
  sets how well practice mimics the opponent (install × 0.9–1.1).
- Drills, one-on-ones, conditioning, weight room, film and walkthroughs give everyone 1.0.
- **Monday rule:** in the default preset, players with less than 25 % of the snaps in the last game do **Weight room
  + Conditioning** in Monday's slot 1 instead of Recovery (what real teams do with inactives and the practice squad).

### 5. Individual training and extra training (one system)
- **The focus** is set on the player page (09 6a): a rating group, a list of up to 3 ratings, or **retraining at a new
  position**. It does two things:
  1. **Shift** (progression.md §5b): 20 % of his weekly practice growth moves to the focus ratings. No extra growth.
  2. **Extra training:** on each practice day he may stay after practice. Chance per day =
     0.15 + 0.03 × (work ethic − 10) + 0.02 × (professionalism − 10) + 0.01 × (competitiveness − 10), −0.15 when his
     mood is Unhappy or worse, clamped 0–0.9. A session adds the Extra training row (0.5 on his focus) at no fatigue
     (09 Seg 2) and a small injury weight.
- **Quality** of both = position coach's effective teaching for his group (A4 slider → stretch → shared average) and
  the side's coordinator (04 #7), as today's `individual.positionCoach` 0.6 / `coordinator` 0.4.
- **Retraining** gains position proficiency from his reps at the new position (position drills, team periods at that
  spot, extra training), × the position coach's Technical sliced by the **new** position's group (00 §4).
- **No team cap** (today's 8 a team goes): the shift costs nothing extra, and extra training is the player's own time.
  The CBA's +30 minutes of position-coach work is what extra training uses.

### 6. Participation: full, limited, did not practise
Recorded per player per practice day, and published on the injury report Wednesday to Friday (04 P3, 09 Seg 2).

| Level | Field slots | Off-field slots (film, walkthrough, weight room) | Contact |
|---|---|---|---|
| **Full** | 100 % | 100 % | as scheduled |
| **Limited** | 50 % of training, fatigue, rust clearing; first-team reps go to the next man | 100 % | none: full pads count as shells for him (no contact bonus), injury weight × 0.3 |
| **Did not practise (DNP)** | 0 | Film / meetings 100 %, walkthrough 50 % (mental reps from the side) | none |

**Reasons** shown with the level: Injury (body part) · Rest · Illness · Personal · Not injury related (hold-in,
suspension, discipline).

**Who decides:**
- **Injured players:** the medical staff set it from his status (Out → DNP · Doubtful → DNP, Limited Friday at best ·
  Questionable → Limited · a listed knock → Full or Limited). Playing through an injury (04 #19) → Limited.
- **Rest days:** the head athletic trainer suggests resting players who are Worn or worse (#32), weighted to
  veterans 30+ (Wednesday DNP-Rest, as real teams do). The holder of the running-practice duty accepts or not under
  your policy ("rest worn veterans on Wednesday: yes / ask me / never"). Delegation never rests a healthy starter on
  the day of the padded slot two weeks running.
- **Hold-ins** (03 R13): present, DNP "Not injury related". Holdouts are absent.
- **Player reactions** (04 #17a): a player who wants to practise and is held out grumbles (competitiveness, ego);
  a rested veteran with high professionalism doesn't mind. Mood reasons only, never personality.

**What participation feeds:** practice growth (share of slots done), rust (#32), the injury report, fog (#28: no reps,
no new reads), the weekly practice grade (progression.md §5d: graded on what he did; a DNP week has no grade, shown
"—"), and short-week reports marked "(estimate)" when the team held no real practice (09 Seg 2).

### 7. Limits, as rules data (planner checks every one)
| Rule | Default | Source | Today's code |
|---|---|---|---|
| Padded practices (types 1–3) in the regular season | 14 | 04 T3, 09 Seg 2 | Yes |
| … of which in the first N weeks | 11 in weeks 1–11; the rest after | 09 Seg 2 | **No** (uses half the season) |
| Padded per week | 1; 2 in one week, once, in weeks 1–11 | 09 Seg 2 | **No** |
| Field minutes a day | 180 + 30 position-coach (extra training) | 09 Seg 2 | **No** |
| Padded per day in camp | 1 | 04 T3 | Yes |
| Camp acclimation | first days without pads (count from the pro rules at build) | pro rules | No |
| Live contact in voluntary work | none (types 1–7 barred in phases 1–3, OTAs, minicamps) | 04 T3 | Flag only |
| Day off | 1 a calendar week, locked from the code of conduct; lifted in Thursday-game weeks | 09 Seg 2 | No |
| Bye week | ≥ 4 days off in a row incl. Saturday and Sunday | 09 Seg 2 | No |
| Day before a game | locked: walkthrough (+ travel away) | 09 Seg 2 | No |

The week counts run over the **regular season's weeks**, so a Modern 18-week season keeps "11 in weeks 1–11" and
spreads the other 3 over 7 weeks.

### 8. The presets (in-season)
**Standard week (Sunday game)**, 09 Seg 2 in the new terms:
| Day | Slot 1 | Slot 2 | Slot 3 |
|---|---|---|---|
| Mon | Recovery (played) / Weight room + Conditioning (didn't) | Film (last game) | Rest |
| Tue | **Day off** (locked) | | |
| Wed | Film / install | **Full pads** (Normal, opponent prep) | Walkthrough |
| Thu | Film | Shells (Normal, opponent prep) | Walkthrough |
| Fri | Walkthrough (situational) | Helmets (Light) | Film |
| Sat | Walkthrough (locked) | Travel (away, locked) | Rest |
| Sun | Game | | |

- **No-pads week** (cap used up, or a tired team): Wednesday's full pads → shells.
- **Recovery week** (team mean fatigue above 0.42, today's `tiredTeam`): Wednesday and Thursday become film +
  walkthrough + Helmets (Light); rust builds (#32), which is the trade-off 04 T2 wants.
- **Short weeks** as 09 Seg 2 (Thursday game: recovery, walkthroughs and film only; Monday night: one day later).
- **Bye week:** Mon recovery/film, Tue shells or full pads (if one is left and wanted) + position drills, Wed–Sun off.
- **Development week** (late season, out of contention): position drills, one-on-ones and shells with development
  focus, young players moved up a rep group.

**Beyond the defaults costs morale** (09 Seg 2): a week with **more field minutes than the standard week by 20 %+**,
**two padded slots**, or **3+ High-intensity slots** gives every player a "Hard practice week" mood reason (−), larger
for low work ethic and high ego, fading over ~2 weeks; a Taskmaster on staff adds friction (04 T1), a Player's coach
softens it. Fatigue costs come from the slots themselves (#32).

### 9. Camp, preseason and the offseason programme
| Period | Allowed types | Default |
|---|---|---|
| **Dead periods** (season end → programme; minicamp → camp) | Own workouts only (his focus; adherence from work ethic and professionalism) | automatic |
| **Programme phase 1** (2 weeks; S&C only, 04 T4) | Weight room, speed and agility, conditioning, film / meetings, recovery, rehab | 4 days a week |
| **Phase 2** (3 weeks; individual drills, no offence v defence) | + position drills, walkthrough | 4 days a week |
| **Phase 3: OTAs** (~10 days) and **mandatory minicamp** (3 days) | + helmets (7-on-7, 11-on-11), skeleton, special teams; no pads, no live contact | as the pro rules |
| **Rookie minicamp** | position drills, helmets, walkthrough, film | after the draft |
| **Camp** | everything; one padded slot a day; acclimation days first | camp preset |
| **Preseason weeks** | as an in-season week (00 §1); the padded cap is camp's, not the season's | standard week |

- **Offseason focus** (04 P2: strength / bulk, speed / agility, technique, film / mental, weight targets, rehab) picks
  how **his** slots in the programme are filled: e.g. strength → weight room in two of three slots. Weight targets
  move body weight about 1 lb a week toward the target (placeholder) through weight room and conditioning.
- **Attendance** (progression.md §8): voluntary phases use today's adherence (base 0.62 + work ethic, professionalism,
  coachability; veterans with 4+ accrued seasons and low professionalism skip more), now as a **daily chance to attend**;
  absent days become own workouts. Mandatory minicamp and camp: everyone but holdouts.
- **At the facility vs on his own** (04 P2): own workouts get no position-coach or facility multipliers, only his
  work ethic.

### 10. Who plans it
- The **running offence / defence practice** duty holders (04 A4, #9) own the plan; their effective **Game preparation**
  sets small things only: install × 0.9–1.1, practice-injury weight × 1.1–0.9 (sensible rep management), and how well the
  delegated plan reacts (recovery weeks at the right time, padded slots saved for the right weeks).
- **Delegation never does anything stupid:** it never plans an illegal week, never plans pads in a short week, never
  uses the last padded practice before week 12 unless you set that policy, and always gives a tired team a recovery
  week.

## What you see
- **Team → Practice and training** (09 Sections): the **week grid** (7 days × 3 slots). Each slot is a chip: type,
  intensity, focus; click to change. A strip above it: **Padded 6 / 14 (weeks 1–11: 6 / 11)**, field minutes per day
  against 180, the day off, locked days greyed. Presets: Standard / No pads / Recovery / Short week / Development /
  your own, "same as last week", and the delegation rules of 09 Seg 2.
- **Context column:** team fatigue, wear and rust as words with counts ("Tired: 7 · Worn: 4 · Rusty: 3", #32); this
  week's participation list; Suggestions (the running-practice coach: "rest Smith Wednesday", "use a padded week now,
  we have 5 left for 10 weeks"); the to-do.
- **Individual training** tab: every player's focus, his coaches and their effective rating, extra-training attendance
  this month (e.g. "stays after 3 of 4 days"); bulk set by position group.
- **Home calendar's practice toggle** (09 Seg 1) shows the same grid inline.
- **Friday stop:** injury report with Wed / Thu / Fri participation (DNP / Limited / Full + reason), doctor's
  recommendations, and the weekly practice grades (#28).
- **The planner explains refusals** in one line: "Two padded practices this week would be your second double week."
- **Front Office Handbook:** one card per practice type (trains, cost, when allowed).

## AI teams
- Same types, limits and presets. Today's logic stays: standard week; no-pads week when the cap would break; recovery
  week above the tiredness threshold. Added: rest worn veterans on Wednesday by the same suggestion rule; save 3 padded
  practices for weeks 12+; development weeks once eliminated.
- AI quality varies only through the duty holders' ratings, never through sillier plans.

## Interactions
- **progression.md §5b, 5d:** training lists, rep shares and participation are the practice-growth input; the weekly
  grade is graded over what he did.
- **#32:** every type's fatigue, wear and rust; the Monday split; recovery weeks.
- **#33:** rehab type; injured players' DNP; owed points regained through these same lists.
- **#28:** film slots and reps feed reports; DNP gives no new reads.
- **#19:** joint practice is type 3.
- **#3 scheme knowledge:** walkthrough, film and helmets are where scheme proficiency grows (install focus).
- **#26:** "ratings his role uses" for the unused-rating share.
- **04 A4 duties:** running practice, scout team and youth development, position groups, S&C.
- **05 mood:** hard-week reason; rest reactions.

## Soak checks
- No team ever breaks a limit; padded practices used per team per season (target AI 12–14).
- Practice share of a young starter's yearly growth vs games vs natural (progression.md §5 targets).
- Scout-team players' growth vs second-team players' (should trail, closer with a strong duty holder).
- Practice injuries as a share of all injuries (target from the pro data at build; roughly a minority).
- Extra-training attendance by work ethic (high work ethic ~70 %+ of days, low ~10 %).

## Build notes
- **practice.json:** `dayTypes` → `practiceTypes` (20 rows: contact, padded, fieldMinutes, fatigue, injury, rust,
  install, `trains` as rating → strength, `when`); a `contactSkills` list; `repShares`; `weeks` presets as 7 × 3 slot
  grids; participation factors; hard-week mood thresholds. Drop `contactGrowth` and `individual.maxPerTeam`.
- **Rules `practice` group:** add `paddedEarlyWeeks` 11, `paddedPerWeek` 1, `doubleWeeksAllowed` 1, `fieldMinutes` 180,
  `positionCoachMinutes` 30, `campAcclimationDays`, `byeDaysOff` 4; replace the half-season check.
- **practice.cpp:** slot loop instead of day loop; per-rating units into the weekly development step (replaces
  `practiceUnits`, `contactUnits` and the season-end lumps for camp and the offseason programme); participation per
  player per day stored for the injury report; extra-training roll; Monday split.
- **PlayerFile:** participation for the current week (Wed/Thu/Fri), individual focus as ratings list or role.

## Questions for Rob
1. Is 09's Friday "Light" meant to be the **Helmets** practice type at Light intensity? _Recommend yes: it matches real
   Friday practices and keeps "Light" as an intensity word only._
2. Accept **20 types** as listed (adding scrimmage, joint practice, one-on-ones, team run, tackling circuit, helmets,
   skeleton, position drills, special teams, speed and agility, weight room, rehab, own workouts, extra training to P1's
   seven)? _Recommend yes._
3. Scrimmage and joint practice **count as padded** and train exactly like full pads (no extra growth), their value
   being evaluation and scouting? _Recommend yes, so full pads stays the single best._
4. **Rep shares** by depth chart (1.0 / 0.7 / 0.6 × scout-team factor)? _Recommend yes; it gives the scout-team duty
   real weight._
5. **Monday split** (players who didn't play lift and condition instead of recovering)? _Recommend yes._
6. Drop today's **8-player cap** on individual training? _Recommend yes: the shift adds nothing, and extra training is
   the player's own time._
7. **Rest days** suggested by the head athletic trainer and decided by the running-practice coach under your policy?
   _Recommend yes._
8. **Hard-week mood thresholds** (+20 % minutes, two padded slots, 3+ High slots)? _Recommend yes, small and fading in
   ~2 weeks._
9. Fix 08 I2's stale default owner of the practice plan (head coach → the running-practice duty holder, 04 #9)?
   _Recommend yes (stale text, no decision needed)._
