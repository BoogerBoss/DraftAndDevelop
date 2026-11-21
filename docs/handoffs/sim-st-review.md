# Review: special-teams units (backlog #48, sim side)

_Sim session, 2026-11-20, for Rob. The brief: docs/handoffs/sim-34-addendum.md part 5. Choices made without asking:
docs/handoffs/sim-st-inferences.md. The rules: docs/rulebook.md section 24. The sourced numbers:
docs/research/special-teams-numbers.md. Nothing here has been played with a controller._

## What was built

- **Real men on every unit.** The units used one generic set of ratings for all ten coverers and all ten blockers.
  Now each man on a unit plays with his own ratings, at his energy:
  - **A special-teams core** of 8 backups (`Team::st_core`) and the returner joined the game-day roster as players.
  - **A special-teams depth chart** (`Team::st_depth`) says who is on the kickoff, kick return, punt and punt return
    units, slot by slot (gunners, personal protector, vises, the rest).
  - **The default fill**, when management doesn't set it: each slot's best man by its needs. Backups come first, and
    at most two starters go on a unit.
- **Snaps and energy.** Each kick is a snap for every man on the units, counted in his unit role (nine new roles:
  gunner, vise, kickoff coverage and so on), and it costs him energy. Management sees special-teams snaps per player.
- **The special teams coordinator** (`CoachingContext::st_coach`). His rating moves:
  - how well his return blocks hold, and how well his coverage beats blocks;
  - his return team's fouls;
  - onside recoveries;
  - whether a fake works.
- **The gaps already logged:**
  - Punt returns had a breakaway problem (3.2% touchdowns). A second level of coverage (the personal protector and a
    wing) and shorter return blocks brought touchdowns to 1.8%, the real rate.
  - Return-team fouls are built.
  - Fake punts and fake field goals are rare called plays (a roll, like the onside kick).
- **The #34 grid** gains four slots: a gunner, a coverer, a return blocker and the coordinator.

## Measured against the NFL (2025 rules; 600 even-team games)

| | Sim | NFL 2025 |
|---|---|---|
| Kickoffs returned / touchback | 78% / 21% | 74.5% / 20.7% |
| Start after a kickoff | the 30.0 | the 31.0 |
| Kick return / 40+ | 22.3 yd / 4.8% | 25.9 yd / 4.2% |
| Kick return touchdowns | none | 6 a season |
| Punts returned / fair caught | 44.8% / 27.8% | 43% / 27% |
| Punt return / 20+ / 40+ / TD | 7.6 yd / 6.0% / 2.8% / 1.8% | 10.2 yd / 9.4% / 3.6% / ~1.8% |
| Punts downed / out of bounds / touchback | 25% / 0% / 1.3% | 11.5% / 10.7% / 7.7% |
| Net punt | 41.6 | 41.4 |
| Blocked punts | 0.36% | 0.47% |
| Onside recovered | 8% | 9.6% |
| Fakes | 0.38 a team-season, 56% made | ~0.8% of punts; success not published |
| Return fouls | 0.18 a team-game | no sourced rate |

League (400 games): 20.9 points a team (21.9 before the units; target 21-24), 2.84 sacks, 7.12 yards a pass.

## The new grid rows (#34; points a game against an even team, 3,000 games a cell)

| Slot | At 99 | At 60 |
|---|---|---|
| Special teams coordinator (98 / 20 on his 0-100 scale) | **+1.6** | **-1.0** |
| Returner | +0.6 | -1.2 |
| A return blocker | +0.3 | +0.1 |
| A gunner | +0.2 | +0.1 |
| A coverer | +0.2 | +0.1 |

One special teamer barely shows: the depth chart puts a weak one on the bench in favour of better men, and one man is
a tenth of a unit. The coordinator acts on every return. Real analysts rate special teams worth a few points a game
between the best and worst units; nobody publishes a figure per coordinator.

## Choices you should check

- **The special-teams core of 8** and the **returner as a player**. Management needs to fill both, and can set or
  edit the depth chart (integration notes 3.11). `Team::st_coverage` and `st_blockers` are gone.
- **The coordinator's weight.** A top coordinator is +1.6 points a game, larger than any single special teamer. It's
  one number (0.8 of the block edge per rating point of difference).
- **Fakes and return fouls** are estimates. The sources give fake frequency (~0.8% of punts) but no success rate or
  special-teams penalty rate.
- **Scoring:** 20.9 points, just under the 21-24 band. Shorter punt returns help the coverage, so offences start a
  little worse. Not retuned.

## Not done

- **Punt returns are still short in the middle.** The average is 7.6 yards against 10.2: too few returns of 10-19
  yards. I didn't find the mechanism. The touchdowns and long returns are right now.
- **No kick-return touchdowns.**
- **The punter's placement isn't built:** no out-of-bounds punts and few touchbacks, so too many punts are downed.
- **Not built:** the fake's own play, kick-return schemes, punt-block / punt-safe modes, the kicking team's
  penalties, and FG / XP units with a long snapper.

## Questions for you

1. **Punt returns:** should I keep digging at the missing 10-19-yard returns, or is "touchdowns and long returns
   right, average short" acceptable for now?
2. **Punting placement** (out of bounds, coffin corner, touchbacks): build it next, or leave it?
3. **The coordinator at +1.6 points a game at the top:** about right, or should one rating matter less?
4. **The core of 8:** is that the right size for the sim's game-day roster, given that real teams keep 4-5 core
   special teamers plus backups?

## Overnight follow-ups (2026-11-20, the design session's recommendations for the four questions)

The design session answered the questions above with its recommendations; Rob hasn't answered them yet, so each
is logged as theirs (sim-st-inferences.md, O1-O7).

- **Q2 punter placement (built):** coffin-corner aims from plus territory, directional punts away from a dangerous
  returner, a real bounce (it can roll out of bounds or into the end zone). With the returner letting balls go inside
  his 7 and fair-catching with a coverer 0.55 s away: downed 11.1% (NFL 11.5%), out of bounds 6.3% (10.7%), touchback
  2.9% (7.7%), fair caught 28.7% (27%), returned 50.1% (43%), net 40.8 (41.4).
- **Q3 the coordinator (scaled):** +0.44 points a game at 98 with 0.35 on the block edge, now 0.45 - about +0.5-0.6
  (target +0.5 to +0.8; the next grid gives the exact number).
- **Q4 the core (aces):** the first 5 of the core are aces, on every unit; the other 3 rotate in for a tired man.
- **Q1 punt returns (still short):** the second level is no longer re-blocked at the return (it's too deep to reach),
  the return blocks are back to 0.5-1.5 s. 7.8 yards a return, touchdowns 2.0% of returns (NFL ~1.8%), 40+ 2.7%
  (3.6%), but still 89% under 10 yards. Likely cause: step 3 softened the carrier's elusiveness, so an elite
  returner barely beats a coverer's tackle any more. Not solved.
- **Kick-return touchdowns (not solved):** none in 4,400 returns; the longest is 59 yards. Coverers (speed 80) and a
  returner (88) are nearly as fast over 90 yards, so pursuit catches every breakaway.
- **FG / XP unit and long snapper:** not built (the field goal is the kicker's flight; adding a unit means a snap and
  protection model). Listed.

League (400 games): 21.7 points, 2.83 sacks, 7.22 yards a pass.

## The returns after Rob's rule for the back (2026-11-21)

Rob put returns back on the table with the back (#34): carriers keep their elusiveness, returners keep their edge in
open space. What happened:
- **Step 3 wasn't the cause.** With the carrier's ratings back in full, punt returns stayed at 7.5-8.0 yards and kick
  returns at 22-23, so my earlier guess (O5) was wrong.
- **Kick-return touchdowns:** still none. Of the kick returns that go 40+ yards, 71% end with a coverer level with or
  in front of the returner - he's cut off at an angle, not caught from behind. Tried and reverted: a lighter ball for
  the carrier (2% of his speed instead of 5%) and a faster default returner (94 instead of 88). Both made 40+ returns
  more common (7.5-9%, NFL 4.2%) and punt-return touchdowns too common (3-3.7%, NFL ~1.8%), with still no kick-return
  touchdown.
- **Punt returns:** 8.0 yards (NFL 10.2), still thin at 10-19 yards (6%).
- **Next:** the coverage's lanes and angles on kicks need their own look - how coverers who were blocked get back in
  front of a returner who's broken through.

Gang tackling, part of Rob's design, wasn't kept: it cut a top back's value and left a poor one's alone (sim-34-review).
It would have been spatial (only near other tacklers), so it wouldn't have touched open-field returns either way.
