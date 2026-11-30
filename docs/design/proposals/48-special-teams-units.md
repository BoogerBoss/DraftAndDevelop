# #48 Special teams units — proposal

_Status: **approved 2026-11-29** (Rob: "Perfect approved"; Q1–Q6 yes). Group 10c. Every number is a placeholder to tune._

## What exists today
- **The sim plays full units** (rulebook §24, "the units"): a special-teams depth chart (`Team::st_depth`: kickoff,
  kick return, punt, punt return, ten men each, plus returners), each man with his own ratings and energy. Unset, it
  fills itself: coverage by speed, tackling, pursuit and shedding; gunners by speed; return blockers by blocking.
  The pool is a **special-teams core** of 8 backups, the bench and then starters, with **at most 2 starters a unit**.
  The first **5 of the core are aces** (on every unit); tired core men rotate out. Each kick is a snap with its own
  role and energy cost.
- **The special teams coordinator** already matters in the sim: blocks in space, return fouls, onside recoveries and
  fakes read his rating.
- **Fakes are rolls:** a fake punt or field goal is called by the situation and the head coach's aggression, and works
  by the coordinator, but there's **no fake play** on the field.
- **Not built in the sim:** kick-return schemes, punt block and punt safe, the fake's own play, penalties on the
  kicking team, the field-goal unit as players (the long snapper is a rating, not a body), wind.
- **Management sets only 8 slots** (`depth.json`): K, P, LS, KR, PR, holder and two gunners. Nobody picks the units or
  the core, so the sim always fills them itself. Roles graded today: Returner, Gunner, Holder, Kickoff specialist.
- **Practice** has a Special teams type (kicking, returns, blocking in space, tackling, pursuit).
- **#47** moved fake punts, fake field goals and trick onside kicks here; **#95's Trick plays** tendency reads them.

## The idea
Special teams become **units you build**: who covers, who blocks, who returns, a core of backups who earn their
roster spot on kicks, and a coordinator who calls returns, blocks and fakes. Delegated, the coordinator builds them;
how well depends on his rating.

## The design
1. **Five units on the depth chart** (a Special teams tab with the field view, #12): kickoff, kick return, punt, punt
   return, and **field goal and extra point** (protection and the block team). Each has its slots (gunners, wings,
   personal protector, vises, return blockers, returners). Management fills them and the sim plays what it's given.
   - **Delegated** (default): the special teams coordinator fills them with his rating's noise (as the other depth
     charts, `staffNoise`).
   - The long snapper and the field-goal unit become **bodies on the field** (a sim item).
2. **Special-teams roles, graded** (#26: no proficiency for special-teams jobs, as today): **Gunner** and **Returner**
   (exist), plus **Coverage**, **Return blocker**, **Vise** and **Personal protector**, each with the sim's weights.
   The player page shows his special-teams grades; scouts report them (#36 Football track).
3. **The core and the aces:**
   - The **core** is the backups who play most kicks (about 8); **aces** are the best of them (about 5), on every unit.
   - **Starters on units:** a team setting, None · Some (the sim's 2 a unit, default) · Playoffs all-out, trading
     better units against fatigue and injury risk.
   - **Aces have value:** #9's valuation counts special-teams value for backups, so a top gunner earns a roster spot
     and a little more pay, and the roster AI keeps him over a slightly better position backup. A **Special teams ace**
     role term (#45) sits between Backup and Rotation, so an ace accepts a backup's snaps if he plays the kicks.
   - **Awards:** a special-teams player (not only K, P and returner) on the all-league teams.
4. **Who makes the calls** (Rob asked why the coordinator; the split follows 00 §11):
   - **The special teams coordinator calls the units' plays,** as a coordinator calls his side: **special teams
     play-calling** becomes a third play-calling duty beside offence and defence (assignable to any coach; his
     special-teams rating and tendencies drive it). His calls:
     - **kick return scheme:** middle, left or right wall, or a reverse;
     - **punt return:** return, **punt safe** (hold up, fair catch, guard against a fake) or **block attempt**;
     - **kickoff:** deep, directional or squib.
   - **The head coach makes the gambles,** like 4th downs and 2-point tries (his game management, Aggression and
     Trick plays tendencies, #95):
     - **fake punts and fake field goals** as real plays (a direct snap, a pass by the punter or holder);
     - **onside kicks,** expected and surprise.

     Both lose effect once shown (as #47).
   - **You:** when you hold the game-day decisions, the gambles are yours; when you play a game at the Coach or Call
     level, every call is yours. In the game plan: a return lean, block or safe by situation, and a fake limit (as
     #47's trick limit).
5. **How much they matter:** extend #34's measurement to the units (a unit at 60, 75 and 90, the rest even), so
   #9's valuation and the analytics department (#14) know what an ace is worth in points.
6. **What you see:**
   - unit grades on the Special teams tab;
   - special-teams stats: coverage tackles, return average allowed, blocks, fakes;
   - each unit's results in the game report;
   - analytics' special-teams value per player.
7. **Practice:** the Special teams type stays (it grows the special-teams ratings); a heavy week sharpens the units a
   little for that game (the coordinator's work, like #22's game prep).

## AI teams
The same: their coordinators build units, value aces through #9, keep a core and call returns, blocks and fakes.

## Soak checks
- Every team has a core of about 8 and 4–6 aces; aces stay on rosters about as long as real special-teamers (often
  past their position value).
- Return averages, touchbacks, blocks and fake rates in real ranges (rulebook §24's targets).
- A great unit is worth a measurable but modest edge (#34 sets the number).

## Interactions
The sim's units (rulebook §24) · #12 depth chart · #26 roles · #9 valuation · #45 role terms · #34 position impact ·
#14 analytics · #22 practice · #95 Trick plays and aggression · #47 trick plays · awards.

## Not in scope
Wind and weather (the sim's list). Kicking-team penalties beyond what the sim adds. New ratings.

## The sim's list (for the sim session's timeline)
Kick-return schemes; punt safe and block; fake punts and field goals as plays; the field-goal unit and long snapper
as bodies; reading the depth chart's five units and the starters setting.

## Questions for Rob
- **Q1.** Five units on the depth chart, filled by you or by the special teams coordinator (delegated by default)?
  _Recommend yes._
- **Q2.** New graded special-teams roles (Coverage, Return blocker, Vise, Personal protector) beside Gunner and
  Returner? _Recommend yes._
- **Q3.** Aces valued by #9 (roster spot, a little pay) and a Special teams ace role term? _Recommend yes._
- **Q4.** A starters-on-units setting (None, Some, Playoffs all-out)? _Recommend yes._
- **Q5.** The coordinator calls the units' plays (a special-teams play-calling duty: returns, punt safe or block,
  kickoffs); the head coach makes the gambles (real fake plays, onside kicks)? _Recommend yes._
- **Q6.** A special-teams player on the all-league teams? _Recommend yes._
