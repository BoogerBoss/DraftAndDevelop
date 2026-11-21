# #22 Practice: levels and focuses, the weekly schedule, reps and participation — proposal (revised)

_Status: revised 2026-11-19 after Rob's review in chat (three blocks; fixed game, travel and day-off shapes; levels
and football focuses, each session half standard and half focus; rep plans by snap share; practice groups; fatigue per
session; block 3 extra work; limits on screen; you plan, the practice runner sets how well it goes). For Rob's final
look before approval. Group 2 of the implementation order. Every number is a placeholder to tune._

## What exists today (short)
- **Docs:** 04 P1 has seven day types (day off · recovery · walkthrough · film · shells · full pads · conditioning);
  full pads is the best practice (Rob 2026-11-18; progression.md principle 4). 09 Seg 2 has three slots a day but uses
  "Light" and "Travel" as if they were types. CBA limits: 04 T3, 09 Seg 2. Individual work is one system (04 #7).
  Participation levels named (04 #17a), not designed. Progression.md §5b needs what each session trains.
- **Code** (practice.cpp, practice.json): one type per day, growth by area, a season total of practice used once a
  year; the pads cap doesn't check 11-in-weeks-1–11, one a week or the hours cap; no participation; individual
  training capped at 8 a team; contact growth only for players 29 or under.

## Principles
1. **A day has three blocks.** Blocks 1 and 2 hold practice sessions; **block 3 is always extra work.** Game days,
   travel days and the day off have fixed shapes.
2. **A session is two clicks: level, then focus.** The level (pads or not) sets the cost and how strongly it trains;
   the focus sets what is trained. **Every session is half the level's standard practice, then half the focus**, so
   an inside-run day still has pass work in it.
3. **Full pads is the best level** for every focus and every rating.
4. **Every session has a cost:** fatigue, injury risk, contact, field time.
5. **You plan practice** (or use presets, or delegate it). **The coach who runs it decides how well it goes.**
6. **The limits are always on screen**, and the planner never lets you break them.
7. **Reps follow practice groups**, which you can steer without counting snaps.

## 1. The day: three blocks
| Day | Block 1 | Block 2 | Block 3 |
|---|---|---|---|
| **Practice day** | open | open | **Extra work** |
| **Game day** (fixed) | Walkthrough | **Game** | Post-game |
| **Travel day, domestic** (fixed) | Walkthrough | Travel | Travel |
| **Travel day, transatlantic** (the flight day you pick, 01 C12) | Travel | Travel | Travel |
| **Day off** | — | — | — |

- **Day off:** the same day every week, set at the code-of-conduct meeting (default Tuesday). It moves only when the
  schedule forces it (Thursday-game week; the bye's 4+ days off), and the planner says so.
- **The day before a game:** walkthrough and light work only (travel when away), as today.
- **Offseason:** all three blocks are open (inside each phase's allowed levels and the daily hours, section 9). In
  camp and the preseason, block 3 stays extra work.
- **Injured players** do rehab in the open blocks and treatment in block 3, whatever the team does.

## 2. Click 1: the level
| Level | Contact | Padded (CBA) | Field time | Fatigue | Injury | Rust | Training strength |
|---|---|---|---|---|---|---|---|
| **Full pads** | Live | Yes | 2 h | 0.14 | 1.0 | −0.50 | 1.0; contact skills 1.5 |
| **Shells** | Thud | No | 1 h 50 | 0.07 | 0.30 | −0.35 | Technical 0.6 · contact 0.4 · mental 0.4 · physical 0.2–0.3 |
| **Helmets** | None | No | 1 h 30 | 0.04 | 0.10 | 0 | Technical 0.4 · mental 0.5 · physical low |
| **Walkthrough** | None | No | 0 | 0.01 | 0 | 0 | Mental and scheme 0.5–0.8 · technical trace |
| **Classroom** | — | No | 0 | 0 | 0 | 0 | Mental and scheme; coaches' reads (#28) |
| **Strength and conditioning** | — | No | 0–45 min | 0.04–0.06 | 0.05–0.12 | 0 | Physical (its own focuses) |
| **Recovery** | — | No | 0 | −0.22 | 0 | 0 | Removes fatigue; rehab for the injured |

- **Contact skills** (data list): tackling, hit power, block shedding, pursuit, anchor, double teams, power rush, all
  run- and pass-block ratings, lead block, blocking in space, break tackle, leg drive, stiff arm, ball security, catch
  in traffic, press, route squeeze, hand fighting.
- **Rust** clears only in contact (full pads, shells; game snaps per #32); special teams clears it for K, P and LS.
- **Intensity** (Light / Normal / High) is an optional third setting, default Normal; it scales training, fatigue and
  injury alike. **Weather** and **crowd noise** are toggles on any field session.

## 3. Click 2: the focus
**Standard** is the default: the level's balanced script (drills, then team periods), training every rating at the
level's strength. Any other focus = **half Standard, then half the focus** (training value = 50 % the level's standard
list + 50 % the focus list, at the level's strength). Levels: P full pads · S shells · H helmets · W walkthrough.

| Focus | Offence trains | Defence trains | Levels |
|---|---|---|---|
| **Red zone** | Short accuracy · Catch in traffic · Short routes · Ball tracking · Spectacular catch · Vision · Leg drive · Run block power | Route squeeze · Man coverage · Press · Block shedding · Anchor · Tackling | P S H W |
| **Two-minute** (no run game) | Medium accuracy · Arm strength · Throw on the run · Release speed · Progressions · Pre-snap · Medium routes · Finding space · Catching · Pass block footwork | Speed rush · Power rush · Technique rush · Get-off · Man coverage · Zone coverage · Pass breakups · Coverage footwork | P S H W |
| **Four-minute** | Ball security · Vision · Break tackle · Leg drive · Run block power · Run block technique | Block shedding · Anchor · Double teams · Pursuit · Hit power | P S H W |
| **Situational** (third and fourth down, backed up, end of half) | Progressions · Throw under pressure · Anticipation · Short accuracy · Short routes · Hand fighting · Pass block technique | Technique rush · Get-off · Zone coverage · Route squeeze · Pre-snap · Play recognition | P S H W |
| **Goal line / short yardage** | Leg drive · Break tackle · Ball security · Balance · Play fake · Run block power · Lead block · Strength | Anchor · Double teams · Block shedding · Tackling · Hit power · Strength | P S |
| **Inside run** | Vision · Ball security · Break tackle · Leg drive · Stiff arm · Spin · Run block power · Run block technique · Lead block | Block shedding · Anchor · Double teams · Tackling · Scheme discipline · Play recognition | P S |
| **Perimeter run** | Vision · Jump cut · Dead leg · Stop and go · Acceleration · Run block footwork · Blocking in space · Lead block | Pursuit · Tackling · Block shedding · Change of direction · Scheme discipline | P S H |
| **7-on-7** | Short accuracy · Medium accuracy · Anticipation · Progressions · Short routes · Medium routes · Catching · Finding space | Zone coverage · Man coverage · Coverage footwork · Pass breakups · Interceptions · Play recognition | P S H |
| **Vertical offence** | Arm strength · Deep accuracy · Medium accuracy · Pocket presence · Deep routes · Release · Ball tracking · Spectacular catch · Pass block footwork | Press · Flip hips · Man coverage · Interceptions · Pass breakups · Speed rush | P S H |
| **Quick game and RPO** | Short accuracy · Release speed · Anticipation · Play fake · Short routes · Finding space · Catching · Run block footwork | Zone coverage · Route squeeze · Play recognition · Scheme discipline · Pursuit | P S H |
| **Pass protection** | Pass block power · Pass block technique · Pass block footwork · Pocket presence · Break sack | Speed rush · Power rush · Technique rush · Get-off · Double teams | P S |
| **Blitz period** | Pass block technique · Throw under pressure · Break sack · Release speed · Short routes · Pre-snap · Progressions | Get-off · Speed rush · Man coverage · Press · Pre-snap · Scheme discipline | P S H W |
| **One-on-ones** | Pass block power · Pass block technique · Pass block footwork · Release · Hand fighting · Short routes · Medium routes | Power rush · Technique rush · Speed rush · Press · Man coverage · Flip hips · Coverage footwork | P S |
| **Play action and boots** | Play fake · Throw on the run · Arm strength · Deep accuracy · Medium routes · Deep routes · Run block technique | Scheme discipline · Play recognition · Zone coverage · Pursuit · Coverage footwork | P S H W |
| **Ball security and takeaways** | Ball security · Catch in traffic · Catching · Break tackle | Tackling · Hit power · Interceptions · Pass breakups | P S H |
| **Space game** | Blocking in space · Finding space · Vision · Jump cut · Dead leg · Hurdle · Stop and go · Catching | Pursuit · Tackling · Change of direction · Acceleration · Agility | P S H |
| **Contact fundamentals** | Break tackle · Leg drive · Stiff arm · Spin · Balance · Run block power · Pass block power | Tackling · Hit power · Block shedding · Anchor · Toughness | P S |
| **Pre-snap** | Pre-snap · Scheme discipline · Anticipation · Progressions | Pre-snap · Scheme discipline · Play recognition · Anticipation | P S H W |
| **Special teams** | Kick power · Kick accuracy · Punt power · Punt accuracy · Long snap · Returns · Blocking in space | Tackling · Pursuit (coverage) | P S H W |
| **Install** | New plays and the game plan for both sides: scheme knowledge (#3) · Scheme discipline · Pre-snap | | H W |
| **Scrimmage** (camp) | Every rating at full value, physical included; evaluated like a game (#28) | | P |
| **Joint practice** (joint-practice weeks only, #19) | As a scrimmage, against another team: growth ×1.1, injury ×1.1; you scout them | | P |

**Non-field levels' focuses:**
| Level | Focus | Trains |
|---|---|---|
| Classroom | Own film | Anticipation · Play recognition · Scheme discipline |
| Classroom | Opponent film | Play recognition · Pre-snap · Anticipation (and install for the game plan) |
| Classroom | Install | Scheme knowledge (#3) · Scheme discipline · Pre-snap |
| Strength and conditioning | Weight room | Strength · Toughness · Arm strength · Kick power · Punt power · Hit power · Leg drive |
| Strength and conditioning | Conditioning | Stamina · Recovery · Toughness |
| Strength and conditioning | Speed and agility | Speed · Acceleration · Agility · Change of direction · Balance · Jumping reach |
| Recovery | Treatment | Removes fatigue and some wear (#32); the injured do rehab (speeds return, 04 #20) |

**Rules:**
- **Ratings his role doesn't use** gain at the reduced share (today's 0.3), so a guard learns little in 7-on-7.
- **Physical ratings** grow mostly from natural growth and strength and conditioning (progression.md §5e); practice
  adds on top (full pads, scrimmage and joint practice train them at full value; shells lightly).
- **Leadership and hustle** are never trained (progression.md §9). Height, arm length and hand size never change.
- Today's age-29 contact cap and separate contact lump go.

**Coverage check** (number of focuses training each rating): nearly every skill rating is in 2–6 focuses; tackling 8
(the base skill of every defender); dead leg and hurdle 1–2 (niche moves); kicking ratings 1 (Special teams covers them
all); physical ratings 0–2 (left to strength and conditioning). By position, every group has 7–10 focuses that train
its ratings; specialists have Special teams.

## 4. Reps: practice groups and rep plans
**Practice groups:** first team, second team, scout team. By default from the game depth chart (starters and main
rotation = first team; next on the chart = second team; the rest, the bottom of the 53 and the **practice squad** =
scout team). You can move a player between groups without changing the game depth chart (a rookie with the 2s; a
promising practice-squad QB up to the second team). A practice-squad player elevated for a game practises that week
with the group his game role needs.

**Rep plans:** how the team periods' snaps are split (always first ≥ second ≥ scout):
| Rep plan | Snaps: first / second / scout | Practice value: first / second / scout |
|---|---|---|
| **Game prep** (in-season default) | 70 / 20 / 10 % | 1.00 / 0.64 / 0.57 |
| **Balanced** | 55 / 30 / 15 % | 0.89 / 0.71 / 0.61 |
| **Development** | 40 / 35 / 25 % | 0.79 / 0.75 / 0.68 |
| **Competition** (camp) | 35 / 35 / 30 % | 0.75 / 0.75 / 0.71 |

- Value = half the session's drills (everyone full) + half team snaps relative to game-prep starters (70 %). More reps
  for the backups cost the starters.
- **Scout-look snaps:** the scout team also runs the opponent's plays against your starters; those count for contact
  and physical work only. The **scout team and youth development** duty holder (04 A4) makes them more useful (× 0.8–1.1)
  and makes the look more realistic for the starters (install × 0.9–1.1).
- **Per-player rep tags** (optional): **More reps · Normal · Fewer reps · Rest** (Rest = DNP-Rest, section 6). Tags move a
  player within his group's share; more reps for one come out of the others in his group.
- **The rep plan applies to team-style focuses** (Standard, Red zone, Two-minute, Four-minute, Situational, Goal line,
  Inside run, Perimeter run, 7-on-7, Vertical offence, Quick game, Blitz period, Play action, Scrimmage, Joint). Drills,
  one-on-ones, special teams, classroom, strength and conditioning give everyone full value. Inside run and 7-on-7
  involve only the groups in them; the rest do position drills alongside.

## 5. Fatigue sets what a session is worth
Each session's training value is scaled by the player's fatigue at its start (#32's words):
**Rested ×1.0 · Fine ×0.9 · Tired ×0.6 · Exhausted ×0.25.** His load scales the same way (the S&C staff lighten it), so
the session's fatigue cost and injury risk for him drop too. **This is on top of #32's fatigue penalty on the weekly
practice grade:** overworking players costs twice, and that's the point (Rob 2026-11-19).

## 6. Block 3: individual training and extra work
- **You assign individual training** on the player page: a rating group, up to 3 ratings, or **a new position**.
  20 % of his practice growth moves to it (progression.md §5b); no extra growth from the shift.
- **Whether he puts the time in is his personality.** Block 3 extra work on his focus earns **about 20 % of its
  possible benefit for a poor personality, up to about 95 % for a great one** (work ethic, professionalism,
  competitiveness; lower while unhappy). Shown as "stays after 3 of 4 days".
- **No team cap** (today's 8 goes). Each assigned focus adds a little load to his position coach (04 A4); overload him
  and his teaching drops for his whole group.
- **Quality** = his position coach and coordinator (as today).

## 7. Participation
| Level | What he does |
|---|---|
| **Full** | Everything scheduled |
| **Limited** | Half of field training, no contact (full pads count as shells for him), team reps go to the next man |
| **Did not practise (DNP)** | Classroom, half of walkthroughs; the injured do rehab |

Reasons: Injury (body part) · Rest · Illness · Personal · Not injury related (hold-in, suspension). The medical staff
set it for the injured; the head athletic trainer suggests rest for worn players (#32) and the practice runner accepts
under your policy (yes / ask me / never) unless you've tagged him yourself. Held-out players who want to practise
grumble (mood reason only). Participation feeds growth, rust, the injury report (Wed–Fri), fog (no reps, no new reads)
and the weekly practice grade (a DNP week shows "—").

## 8. Limits, always on screen
A **limits bar across the top of the planner**, items amber when close and red when a change would break them:
**Padded 6 / 14 · weeks 1–11: 6 / 11 · this week 1 / 1 · double weeks left 1 · field time today 2 h 40 / 3 h ·
day off Tuesday · locked: Sat walkthrough.**

| Rule | Default |
|---|---|
| Padded sessions a regular season | 14: 11 in weeks 1–11, the rest after |
| Padded a week | 1; 2 in one week, once, in weeks 1–11 |
| Field time a day | 3 h + 30 min extra work |
| Camp | 1 padded block a day; acclimation days first (count from the pro rules at build) |
| Voluntary offseason | no full pads or shells (no live contact) |
| Day off | 1 a week, the code-of-conduct day; moves only when the schedule forces it |
| Bye | 4+ days off in a row incl. the weekend |
| Day before a game | walkthrough and light work (+ travel when away) |

Week counts run over the regular season's weeks (an 18-week season keeps 11 in weeks 1–11). A blocked change explains
itself in one line ("This would be your second double-pads week").

## 9. Presets, camp and the offseason
**Standard week (Sunday game):**
| Day | Block 1 | Block 2 | Block 3 |
|---|---|---|---|
| Mon | S&C · weight room | Classroom · own film | Extra work |
| Tue | **Day off** | | |
| Wed | Classroom · install | **Full pads · Standard** | Extra work |
| Thu | Classroom · opponent film | Shells · Red zone | Extra work |
| Fri | Walkthrough · Situational | Helmets · Two-minute | Extra work |
| Sat (home / away) | Walkthrough | Classroom · opponent film / Travel | Extra work / Travel |
| Sun | Walkthrough | **Game** | Post-game |

Monday's weight room is just the preset's choice: fatigue makes it worth little to the starters who played and full
value to the inactives. **Other presets:** No pads · Recovery (team fatigue high: classroom, walkthrough, helmets,
recovery) · Short week (Thursday game) · Bye · Development (out of contention: Development rep plan) · your own saved
presets, and "same as last week".

**Going past the defaults** (20 %+ more field time, two padded blocks, 3+ High-intensity blocks) gives a small "Hard
practice week" mood reason (−) that fades over about 2 weeks.

**Offseason (all three blocks open):**
| Period | Levels allowed |
|---|---|
| Dead periods | Own workouts only (his focus × his work ethic; no coaching multipliers) |
| Programme phase 1 | Strength and conditioning, classroom, recovery |
| Phase 2 | + walkthrough, helmets · Standard as individual drills only (no offence against defence) |
| OTAs, mandatory minicamp | + helmets (any focus without contact) |
| Rookie minicamp | Helmets, walkthrough, classroom |
| Camp | Everything; one padded block a day; block 3 extra work; Competition rep plan |

_Players who skipped the offseason work may report to camp **out of shape**, starting camp tired and with some wear
(#32 §5b)._

Voluntary attendance is a daily chance (work ethic, professionalism, coachability; low-professionalism veterans skip
more); absent days become own workouts. Mandatory minicamp and camp: everyone but holdouts. Each player's offseason
focus (strength, speed, technique, film, weight target, rehab) weights what he gets from the team's sessions.

## 10. Who plans it, who runs it
- **You plan practice** in the grid, apply a preset, or **delegate** it (09 6g: owner, mode, policies). Delegation never
  plans an illegal week, never puts pads in a short week, never spends the late padded sessions early, and always gives
  a tired team a recovery week.
- **The coach who runs practice** (the running offence / defence practice duty holders, 04 A4) decides how well it goes:
  **one third of the coaching input to every player's weekly practice grade** (progression.md §5d; the position coach
  and coordinator are the other two thirds), install × 0.9–1.1, practice injuries × 1.1–0.9 (rep management), and, when
  delegated, how well the plan reacts.

## What you see
- **Team → Practice and training:** the limits bar; the 7-day grid of chips ("Pads · Red zone", "Walkthrough ·
  Situational"; block 3 "Extra work: 14 staying"); the week's rep plan; presets.
- **Depth chart → Practice toggle:** each player's practice group, rep tag and expected share of team snaps this week;
  move players between groups here; participation beside it.
- **Context column:** team fatigue, wear and rust as words with counts; suggestions ("rest Smith Wednesday", "5 padded
  sessions left for 10 weeks").
- **Individual training tab:** each player's focus, his coach and the coach's load, "stays after X of Y days".
- **Saturday stop:** injury report with Wed–Fri participation and the weekly practice grades.
- **Handbook:** one card per level and per focus (what it trains, its cost, when allowed).

## AI teams
Same levels, focuses, limits, presets and rep plans; quality varies only through their staff's ratings.

## Interactions
progression.md §5b, §5d (training, reps, participation, grade) · #32 (fatigue, wear, rust; fatigue scales each session)
· #33 (rehab, DNP) · #28 (classroom and reps feed reports) · #19 (joint practice) · #3 (install, walkthrough and film
grow scheme knowledge) · #12 (game-day snap-limit tag) · 04 A4 duties (practice runner, scout team, position coaches'
load, S&C) · 05 (hard-week and held-out mood reasons).

## Soak checks
No limit ever broken; padded sessions used (AI 12–14); practice share of a young starter's growth; scout-team growth
trails second-team growth (closer with a strong duty holder); practice injuries a minority of all injuries; extra-work
benefit by personality (about 20 % to 95 %).

## Build notes
- **practice.json:** `levels` (7: contact, padded, field minutes, fatigue, injury, rust, strengths), `focuses` (offence
  and defence rating lists, allowed levels, team-style flag, cost nudges), `contactSkills`, `repPlans` (snap shares),
  rep tags, fatigue-to-value table, block-3 benefit range, presets as 7 × 3 grids with fixed game, travel and day-off
  shapes. Drop `dayTypes`, `contactGrowth` and the 8-player cap.
- **Rules `practice` group:** padded early weeks 11, per week 1, double weeks 1, field minutes 180 + 30, camp
  acclimation days, bye days off 4.
- **practice.cpp:** block loop; per-rating units into the weekly development step; practice groups from the depth chart
  with overrides; participation per player per day; coach load from assigned focuses.

## Questions for Rob
**Answered in review (2026-11-19):** three blocks with fixed shapes · levels then focuses, half standard and half focus ·
the focus list and what each trains · Standard as the default · joint practice in joint weeks only, a little more
growth and injury than a scrimmage · rep plans by snap share, first ≥ second ≥ scout · practice-groups view on the depth
chart; practice squad on the scout team by default · fatigue scales each session on top of the grade penalty · Monday's
plan is a choice, not a rule · block 3 extra work at 20–95 % of its benefit, no "ask to stay" · limits bar · you plan;
practice runner one third of the grade's coaching input · Q1–Q3, Q7–Q9 of the first draft · game-day snap limits go
to #12.

**Left for the final look:** none beyond confirming this write-up.
