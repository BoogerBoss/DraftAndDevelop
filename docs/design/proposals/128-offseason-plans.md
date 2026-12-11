# #128 Individual offseason plans — proposal

_Status: **approved 2026-12-02** (Q1–Q5 yes), re-proposed the same day (Rob: set at the end of the season after futures signings,
mass-applied by team or position, carried through the programme's first three phases; weight as two training
options in 3 lb steps; on his own until phase 1, then with your
coaches; check-ins at phase 1 and camp); body updated to the answers 2026-12-03 (proposal review). Group 13b. **The offseason plan is the only time a player's weight moves**
(Rob). Every number is a placeholder to tune. **Built 2026-12-11** (progression.md 8b; data practice.json
"offseasonPlan"); the person Bible's weight entry (locked 2026-12-06) wins where it differs: quickness, not agility;
no weight clauses; no summer drift._

## What exists today
- **The offseason programme (04 P2, #22 §9; built, practice.cpp):** phase 1 (strength and conditioning, Apr 6–19),
  phase 2 (individual drills, Apr 20–May 10), phase 3 OTAs (May 11–Jun 8), then the mandatory minicamp (Jun 9–12)
  and the summer break. Phases 1–3 are voluntary: each day a player attends by a chance from work ethic,
  professionalism and coachability; skipped days are his own workouts. Each player has an **offseason focus** that
  weights what he gets from the team's sessions; **today the AI picks it** and you can't set it.
- **Dead periods (#22 §9):** before the programme, own workouts only (his focus × his work ethic; no coaching).
- **Out of shape (#32 §5b):** some players report to camp tired and worn; skipping offseason work raises the odds.
- **Weight:** generated with the player, plus a hidden **settled weight** young bodies drift toward; nothing moves it.
- **03 B8:** workout bonuses (programme attendance) and weight clauses. **#107:** missing voluntary work isn't an
  infraction.

## The design
1. **The plan is set at the end of your season, after your futures signings** (Q1): when your season ends (your
   last game, playoffs included), you first get #81 A4's futures to-do (sign pool players and your practice squad to
   futures contracts for next season); **then** the offseason plans, so the futures players have plans too. Each
   player's plan is suggested by his S&C coach and position coach with a reason (the built AI choice, now a
   suggestion). You can **apply a plan to the whole team or to a position group at once** (all linebackers: Speed and
   agility), then change any one player, or delegate it all. **It runs from then through phases 1–3** (to the end of
   OTAs, Jun 8).
2. **Two parts, by where he is** (Q2):
   - **On his own, season end → phase 1 (Apr 6):** he trains individually. What he gets is his plan × his work
     ethic (counts double here) × his professionalism; no coaching multipliers. A long winter for a low-work-ethic
     player is where plans slip.
   - **With your coaches, phases 1–3:** the plan runs through your programme. On the days he attends, your S&C coach,
     position coach and facilities set its quality; days he skips are his own workouts, as above.
3. **A plan is one goal from the individual training options** (Q3). **Put on weight** and **Cut weight** are two of
   them; weight only moves when one of these is a player's goal, otherwise it isn't a topic at all (Rob). **The other
   options are #133's list** (individual training review, approved 2026-12-02): the small 1–3 rating options in its
   design point 1 table (Physical, Mental, Passing, Ball carrying, Receiving, Blocking, Pass rush, Run defence,
   Coverage, Kicking, Other), only those his position uses offered.

   | Weight option | Steps | Change (if fully met) |
   |---|---|---|
   | **Put on weight** | a little weight · weight · a lot of size | +3 · +6 · +9 lb |
   | **Cut weight** | a little · weight · a lot | −3 · −6 · −9 lb |

   - **Per 3 lb gained:** about +1.5 strength and +1 anchor (linemen) or leg drive (carriers), −1 speed and −1
     agility; the reverse for a loss (placeholders, Q4, tuned by testing).
   - **Limits by position and frame:** a cornerback can only pick "a little" either way; bigger steps open for
     bigger positions and for a position change (a safety moving to linebacker); never past his position's limits.
   - **How much of it he gets** (met, partly, missed): his adherence over both parts, the S&C coach, and his body (a
     young player still filling out toward his settled weight gains easier; a veteran cuts harder).
   - His weight is then **fixed from camp to the end of the season**.
4. **Two check-ins** (Q5):
   - **At the start of phase 1:** how his winter on his own went ("on track", "behind", "ahead", by his position
     coach's read, fogged). You can change the goal or the size choice, or have a word (a #6 talk read by his
     personality).
   - **At the start of training camp:** the result. Each plan reads **Met**, **Partly** or **Missed**, with the
     weight change and the ratings it moved. A player who badly missed a Cut weight goal (or let himself go over the summer
     break) can report **out of shape** (#32). A missed weight **clause** (B8) can be fined under your code
     of conduct (#107); a missed plan alone isn't an infraction. _Weight clauses dropped (Rob 2026-12-06); weight
     ruled in person-bible.md._
5. **The camp theme (#127)** is separate: the plan is per player and long-term; the theme is team-wide for camp and
   weeks 1–4.

## AI teams
The same plans, set by their staff's suggestion (the built AI choice plus size choices by position fit and the
coach's scheme).

## Soak checks
- Plans met about 55–65 %, partly about 25 %, missed about 10–20 %, by personality.
- Size: most players' weight never changes (no weight goal); weight goals mostly 3 lb; "a lot of size" mostly on linemen and position changes.
- Out of shape at camp stays about 1–3 players a team (#32's target).
- No player outside his position's weight limits.

## Interactions
04 P2 and #22 §9 offseason programme and dead periods · 04 #7 individual work · #32 out of shape · 03 B8 bonuses and
weight clauses · #107 code of conduct · #6 talks · #3 scheme knowledge · retraining (00 §3) · #2 the body and settled
weight · #127 camp theme.

## Not in scope
In-season weight changes (Rob: none); the camp theme (#127); practice rules (#22). Training away with his own trainer
or a private camp (dropped: he's on his own until phase 1, then with your coaches).

## Questions for Rob
- **Q1.** The plans come after your futures signings at season's end, suggested by his coaches, applied to the
  whole team or a position group at once then edited per player, or delegated, running through phases 1–3?
  _Recommend yes._
- **Q2.** On his own until phase 1 (work ethic counts double), then with your coaches in phases 1–3? _Recommend yes._
- **Q3.** Put on weight and Cut weight as two of the individual training options (3 / 6 / 9 lb steps, limited by
  position and frame), weight otherwise never moving; the rest of the options picked in backlog #133? _Recommend yes._
- **Q4.** Per 3 lb: about +1.5 strength and +1 anchor or leg drive, −1 speed and −1 agility (reverse for a loss),
  tuned by testing? _Recommend yes; note 9 lb is −3 speed, a real cost._
- **Q5.** Check-ins at the start of phase 1 and at the start of camp (the result), with out of shape for bad misses?
  _Recommend yes._

## Rob's answers (2026-12-02)
- **Q1–Q5** yes. The other individual training options are picked in backlog #133 before #128 is built.
