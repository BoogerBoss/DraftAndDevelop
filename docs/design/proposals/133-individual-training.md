# #133 Individual training review — proposal

_Status: **approved 2026-12-02** (Q1, Q3–Q6 yes; Q2 tendency work moved to backlog #137), redone the same day (Rob: add tendencies; options as smaller groups of ratings). From
#128. One list of training options for in-season individual work (04 #7) and the offseason plans (#128).
Management. Compared with Football Manager's individual training (`research_notes/FM individual training/notes.md`).
Every number is a placeholder to tune._

## What exists today
- **In-season individual work (04 #7, 00 §10; built, practice.cpp):** a focus per player, today **a whole rating
  group** (e.g. all of Receiving) or **a new position** (retraining).
  - **The shift (not extra growth):** 20 % of his practice growth moves from his other ratings to the focus.
  - **Block 3 extra work (extra growth):** each day he stays (about 20–95 % by personality; less when unhappy) he
    gains on the focus ratings, × his coaches' teaching, his fatigue and his participation; a small injury chance.
  - Only ratings his role uses; leadership and hustle are never trained (leadership becomes trainable below).
- **The offseason focus (built):** the AI picks rehab, strength, speed, technique or film; #128 makes it a per-player
  plan with Put on weight and Cut weight.
- **Tendencies (02):** playstyle sliders (not better or worse), read by the on-field AI; they drift each offseason
  (experience, body, coaching toward the schemes' styles, habit), capped ±1 a tendency.
- **Football Manager's lesson:** its focus is mostly a hidden reshuffle of growth with the real drivers hidden and
  the attributes each focus trains not listed; players stop using it. Ours should say what it does.

## The design
1. **Small options: 1–3 ratings each** (Q1, Rob): smaller groups mean each chosen rating gets more of the shift and
   the extra work. The whole-group focus and the "pick up to 3" custom option are replaced by this list.

   | Area | Option | Ratings |
   |---|---|---|
   | **Physical** (gains all year, Rob 2026-12-02) | Speed | speed, acceleration |
   | | Agility | agility, change of direction, balance |
   | | Strength | strength |
   | | Leaping | jumping reach |
   | | Conditioning | stamina, recovery, toughness |
   | **Mental** | Recognition | play recognition, coverage recognition |
   | | Anticipation | anticipation, pre-snap |
   | | Discipline | scheme discipline |
   | | **Leadership** (Rob 2026-12-02) | leadership |
   | **Passing** | Arm and release | arm strength, release speed |
   | | Short and intermediate accuracy | short accuracy, medium accuracy |
   | | Deep ball | deep accuracy |
   | | Pocket | pocket presence, throw under pressure, break sack |
   | | On the move | throw on the run, play fake |
   | | Processing | progressions |
   | **Ball carrying** | Ball security | ball security |
   | | Vision | vision |
   | | Power running | leg drive, break tackle, stiff arm |
   | | Elusiveness | juke |
   | **Receiving** | Hands | catching, catch in traffic, spectacular catch |
   | | Ball tracking | ball tracking |
   | | Route running | short routes, medium routes, deep routes |
   | | Release | release, hand fighting |
   | **Blocking** | Pass protection | pass block power, technique, footwork |
   | | Run blocking | run block power, technique, footwork |
   | | Lead and space blocking | lead block, blocking in space |
   | **Pass rush** | Get-off | get-off |
   | | Speed rush | speed rush |
   | | Power | power rush |
   | | Hands and moves | technique rush |
   | **Run defence** | Shedding | block shedding, anchor, double teams |
   | | Tackling | tackling, hit power |
   | | Pursuit | pursuit |
   | **Coverage** | Man coverage | man coverage, press, flip hips |
   | | Zone coverage | zone coverage, route squeeze |
   | | Footwork | coverage footwork |
   | | Ball skills | pass breakups, interceptions |
   | **Kicking** | Kicking | kick power, kick accuracy |
   | | Punting | punt power, punt accuracy |
   | | Snapping | long snap |
   | | Returns | returns |
   | **Other** | Learn the playbook | scheme knowledge (#3) |
   | | Position change | proficiency at the new position |
   | | Put on weight / Cut weight | weight, 3 / 6 / 9 lb (offseason only, #128) |
   | | Rehab | injury recovery |
   | | Maintenance (30+) | nothing new: slower decline, less wear |
   | | ~~Tendency work~~ | moved to backlog #137 |

   Only the options his position uses are offered (a guard sees Blocking, Physical, Mental and Other).
2. **Tendency work: moved to backlog #137** (Rob 2026-12-02: tendencies need a finer pass first, especially older
   players' natural drift). The draft below is kept for that review. (Q2, Rob): the focus slot can go to one tendency instead of ratings (one option at a time, so
   you trade rating growth for style).
   - **You pick a tendency his position has and a direction** (below), e.g. "Scramble: stay in the pocket more".
   - **He answers when you set it,** by coachability and ego: **Embraces** (full effect), **Willing** (full),
     **Reluctant** (half), **Refuses** (none; keeping it on gives a small mood reason, "being changed"). High ego and
     low coachability refuse more; a long-time veteran more than a rookie.
   - **How it moves: continuously** (Rob 2026-12-02: no offseason drift step; tendencies are now kept as decimals
     and move every week, 00 §3 changed). Each week the work nudges the tendency toward the chosen end (extra-work days
     count, as for ratings; the offseason plan carries it through the spring), at **up to about 1 point a year** on
     the 1–20 scale, on top of the natural drift (now also weekly, about ±1 a year). So a willing player moves about
     2 points a year at most; ×0.5 at 30+. The bar moves as it happens.
   - **Career limit:** a tendency never ends more than **6 points** from where he entered the league (Rob: no tendency
     moves 10 in a career). Drift (about ±1 a year) and work (up to about +1 a year) could otherwise add up past that
     over a long career; the limit stops it, and the coach's note says when he's "as far as he'll go".
   - **Shown** as the tendency's bar with an arrow and the coach's note, fogged as tendencies are (revealed by tape).
   - **It's style, not ability:** no tendency is better; it fits him to your scheme (a scrambler in a pocket offence,
     a big hitter in a wrap-up defence). Hustle is never a tendency option.

   | Position | Tendencies to work on (one end ↔ the other) |
   |---|---|
   | QB | Throws deep (looks deep ↔ checks down) · Scramble (takes off ↔ stays in the pocket) · Throw away (throws it away ↔ holds it) · Aggression (commits early ↔ waits to confirm) |
   | RB | Patience (waits for the hole ↔ hits it downhill) · Bounce (bounces outside ↔ stays inside) · Seeks contact (fights for yards ↔ steps out) · Reach for it (reaches the ball out ↔ covers up) |
   | WR, TE | Goes over the middle (works the middle, 50-50 balls ↔ shies from contact) · Seeks contact · Reach for it |
   | DL, Edge | Shoots gaps (penetrates ↔ stays home) · Goes for sack (hunts sacks ↔ keeps his rush lane) · Aggression |
   | LB | Willingness (takes on blocks head-on ↔ avoids them) · Shoots gaps · Hit or wrap (big hit ↔ secure wrap) · Aggression |
   | CB, S | Ball hawk (goes for the pick ↔ safe swat, stays on top) · Hit or wrap · Willingness · Aggression |
   | Returners | Fair catch (fair-catches ↔ returns everything) |
3. **How growth works, said openly** (Q3, FM's lesson): the Training tab shows both parts:
   - **aimed:** "20 % of his practice growth goes to Hands";
   - **extra work:** "stayed 11 of 14 days: +X on Hands";
   - and the real drivers beside it: snaps played, his work ethic, his age curve and his ceiling (fogged, as his
     ratings are).
4. **Rules** (Q4, Rob 2026-12-02):
   - hard and soft potentials hold (physical options mostly slow decline after the peak);
   - **physical options grow all year** (no offseason-only rule; in season the week's wear and fatigue still cut what
     he gets, as for every rating);
   - weight only in the offseason (#128);
   - **leadership is trainable** (the Leadership option: leading a unit, meetings, mentoring the young players; a soft
     potential, slow, more for players with high leadership personality traits); **hustle is never trained** (it isn't
     ability).
5b. **How much training adds** (Q6, Rob 2026-12-02: not yet defined). Two parts, as built, now with targets:
   - **The shift (not extra):** 20 % of his weekly practice growth moves to the option's ratings, split among them,
     so a 1-rating option concentrates more than a 3-rating one. **Cap:** a focused rating gets at most **2×** its
     unfocused practice growth from the shift, so a 1-rating option can't run away.
   - **Extra work (on top):** each block 3 day he stays adds growth to the option's ratings, × his coaches' teaching
     quality, his fatigue and participation; he stays 20–95 % of days by personality.
   - **Targets** (placeholders, measured by a soak before tuning): over a full season, against the same player with no
     option, a focused rating grows about **1.5× to 2×** (the shift plus average extra work), **up to about 2.5×** for a
     grinder with good coaches; his other used ratings about **0.9×**. In points for a young player still growing:
     about **+1 to +3 a season** on each focused rating beyond his normal growth; past his peak the same work mostly
     **slows his decline**.
   - **The Training tab shows it in points** ("Hands: +2.1 this season, +0.9 from training").
5. **Position change as a visible path** (Q5): proficiency stages with an estimated time ("about 8 weeks to
   Competent at linebacker"), sped up by practice, extra work and game snaps; special-teams duties assigned
   separately from his position from day one.
6. **Suggestions and mass apply** (as #128): his position coach (the S&C coach for physical options) suggests one with
   a reason; apply to a position group or the team, then change any player; a monthly progress line; each option
   lists exactly which ratings it trains.

## AI teams
The same list, set by their coaches' suggestions; tendency work toward their schemes' styles.

## Soak checks
- A focused rating grows clearly faster than unfocused (smaller groups more per rating); hard potentials never passed.
- Tendency work moves a tendency about 2 a year for coachable players (weekly steps), less for high-ego veterans; refusals rare.
- Weight changes only in the offseason; maintenance veterans decline a little slower.

## Interactions
04 #7 and 00 §10 individual work · #22 practice and block 3 · #128 offseason plans · 02 tendencies and their drift ·
#3 scheme knowledge · position proficiency · progression (potentials, decline) · #32 wear · personality
(coachability, ego, work ethic) · #108 role weights.

## Not in scope
How growth is computed (progression); the camp theme (#127); intensity settings (#22's rep tags already do it).

## Questions for Rob
- **Q1.** The options as small groups of 1–3 ratings, replacing whole-group and custom picks? _Recommend yes; edit
  any group._
- **Q2.** Tendency work as above: one tendency toward one end in the focus slot, his answer (embraces to refuses) by
  coachability and ego, up to about 1 point a year beyond natural drift, moving every week (half at 30+), never more than 6 points from where he entered the league in a career? _Recommend
  yes._
- **Q3.** The Training tab shows the shift, the extra work and the real drivers openly? _Recommend yes._
- **Q4.** The rules: potentials hold, physical gains all year, weight offseason only, leadership trainable, hustle
  never? _Recommend yes._
- **Q6.** How much training adds: the shift capped at 2× per rating; about 1.5–2× growth on focused ratings (up to
  2.5× for a grinder with good coaches), +1 to +3 points a season for a young player; measured by a soak before
  tuning? _Recommend yes._
- **Q5.** Position change as visible stages with an estimated time; special-teams duties separate? _Recommend yes._

## Rob's answers (2026-12-02)
- **Q1, Q3, Q4, Q5, Q6** yes.
- **Q2** not approved: tendency drift and tendency training go to backlog #137 for a finer review (older players'
  natural drift). The continuous-drift and career-limit changes to 00 §3 were reverted into #137.
