# #132 Schedule opponent review — proposal

_Built 2026-12-11 (management; rulebook 64). Judgement calls: games 18-20 (rule in rulebook 64), the bye after a
road block for the whole division where it can, placeholders in data/league/schedule.json "slots" / "flex" /
"fairness" and the short_week practice preset._

_Status: **approved 2026-12-02** (Rob: Q1–Q7 yes; division games open and close every season; 2-game European road blocks). A review (Rob: how each team's opponents are chosen). Management (schedule.cpp,
data/league/schedule.json). Real-league facts below are from general knowledge of the pro formula, to confirm in a
short check before the build. Every number is a placeholder to tune._

## What's built (schedule.cpp, data/league/schedule.json)
- **The pro rotation for the classic shape** (2 conferences × 4 divisions × 4 teams, **16 games**): division
  opponents twice (6); one division of the own conference on a 3-year cycle (4); one division of the other conference
  on a 4-year cycle (4); the two remaining same-conference divisions' teams that **finished in the same place** last
  season (2).
- **A balanced generator for everything else** (other league sizes, **and any season longer than 16 games**):
  division twice, the rest spread as evenly as possible.
- **Rules:** one bye per team, **a whole division takes its bye the same week** (Rob 2026-11-17, 01 Q3b, "revisit
  later"), in weeks 5–14; a **second bye only if the league votes to 18+ games** (#18's rule catalogue); never two transatlantic away trips in a row (on
  the management branch, an international game counts as a trip for both teams, #18); road trips at most 3 in a row
  (soft); no rematch two weeks running (soft); an optional bye after a transatlantic trip (off).
- **Designed but not built:** Thursday, Monday-night and Saturday game weeks (09 Seg 2's short-week presets and
  stops exist; the schedule never assigns a game to any day but Sunday).

## What the review found
| # | Finding | Why it matters |
|---|---|---|
| R1 | **17+ games fall back to the balanced generator.** The Modern preset (17 games) and any extra game voted in (#18, up to 20) lose the rotation: no same-place games, no division cycles | the real 17th game is one more **same-place game against a rotating division of the other conference**, and home and away split 9/8 alternating by conference each year |
| R2 | **Every game is on Sunday.** No Thursday, Sunday-night, Monday-night or late-season Saturday games, no holiday games | the short-week presets (09) never fire; primetime and short weeks are a real schedule fairness topic and a money and media lever |
| R3 | **No final-week division games.** Real schedules put division games in the last week (races decided head to head) | late-season drama; tiebreakers |
| R4 | **No fairness checks.** Nothing measures strength of schedule (the same-place games make good teams' schedules harder, by design), rest differentials (a team on short rest against one off a bye), travel totals, or the number of short weeks a team gets | a schedule can be unfair by accident; the media and fans talk about it |
| R5 | **No schedule release.** The schedule exists from the start of the league year, with no release day or news | a real offseason event ("toughest stretch", primetime counts) |

## The design
1. **The rotation for 17 games, and extra games after that** (Q1): the formula gets one more part, **a same-place
   game against the other conference's rotating division** (the division it'll play in full in a future year),
   home and away 9/8 alternating by conference each year. Games past 17 (#18's votes, up to 20) are added as more
   same-place or balanced games, still keeping division twice and the cycles; the balanced generator stays only for
   leagues the formula can't fit.
2. **Game days and time slots** (Q2): each week has slots: **Thursday night** (one game), **Sunday early, late and
   night**, **Monday night** (one or two), Saturdays late in the season, and holiday games (a fixed Thursday game
   week for two traditional hosts). Rules:
   - every team plays at most one Thursday game, and never a Thursday road game straight after a Sunday road game
     (estimate of the real rule);
   - primetime spread by draw (popular teams, big markets, last season's winners, rivalries get more, capped about
     5–6 a team), feeding #49 money (TV), fan mood and media;
   - short weeks use 09's built presets; a team coming off a bye isn't paired with a short-week team where avoidable.
3. **The season opens and closes in the division** (Q3, Rob 2026-12-02: always, not "where possible"): weeks 1–2 and
   the last two weeks are division games for every team (4 of the 6; a 4-team division plays two games a week, so
   those 4 weeks are three round-robin rounds plus one repeat, home and away balanced). The other 2 division games
   fall in the middle of the season.
4. **Flex scheduling** (Q4, small): late in the season the league can move a better game into the Sunday-night slot
   (a few weeks' notice), so primetime follows the race.
5. **Fairness checks, as soak rows and a schedule report** (Q5): strength of schedule (last season's records; spread
   by design), rest differential (days of rest vs the opponent), short weeks per team, primetime per team, travel
   miles and transatlantic trips; flags when a team's draw is far out of line.
7. **European road blocks** (Q7, Rob 2026-12-02): the league has a European division, so many teams play there every
   season (its division in their own-conference or other-conference rotation: 4 games, **2 of them in Europe**), and
   the European teams cross the other way often. Rather than separate trips:
   - **North American teams play their two European away games back to back** as one trip: the travel penalty on the
     flight out and the flight home only, the week between spent abroad (the team practises there, #22's travel days;
     no transatlantic flight that week);
   - **European teams group their North American away games into swings of 2 (or 3)** the same way;
   - consecutive away games on the same side of the Atlantic count as **one trip**; this replaces the old "no
     back-to-back transatlantic away trips" rule (which forbade exactly this);
   - the bye can follow a swing's flight home (the optional bye-after-transatlantic rule, used for swings).
   Four in a row isn't possible: of the 4 games against a European division, 2 are at home.
6. **Schedule release** (Q6): a release day in the spring (about mid-May) with news: each team's toughest stretch,
   primetime games, the international game; before it the schedule is hidden (the formula's opponents are known,
   dates aren't).

## AI teams
Nothing new: everyone plays the same schedule.

## Soak checks
- Every team plays division twice, the cycles complete over 3 and 4 years, home and away 9/8 alternate.
- Thursday games at most one a team; no road Thursday after a road Sunday; primetime capped.
- Rest differentials and strength of schedule within the expected spread; final week all division games where
  possible.

## Interactions
01 #3–#4, #13a (the formula, travel) · #18 extra games and international games · 09 Seg 2 short-week presets and
stops · #22 practice weeks · #32 rest and fatigue · #49 TV money · fans and media (#55, #121) · tiebreakers · #124
season in review.

## Not in scope
New league sizes; travel rules (built); TV deal money (#17, #49).

## Rob's answers (2026-12-02)
- **Q1, Q2, Q4, Q5** yes.
- **Q3:** always open with 2 division games and end with 2, not "where possible".
- **Q6** yes, with the European travel issue: proposed road blocks (design 7, Q7).

- **Q7** yes: 2-game European road blocks.

## Questions for Rob
- **Q1.** The rotation for 17 games (one more same-place game against the rotating other-conference division, 9/8 home
  and away alternating), extra games keeping the cycles? _Recommend yes._
- **Q2.** Game days and slots (Thursday, Sunday early / late / night, Monday night, late Saturdays, holiday games) with
  short-week rules and capped primetime by draw? _Recommend yes._
- **Q3.** Final-week division games? _Recommend yes._
- **Q4.** Flex scheduling late in the season? _Recommend yes; small._
- **Q5.** Fairness checks as soak rows and a schedule report? _Recommend yes._
- **Q6.** A schedule release day with news? _Recommend yes._
- **Q7.** European road blocks of 2 (European teams' North American swings of 2 or 3), the travel penalty only on the
  flights out and home, replacing the no-back-to-back-transatlantic rule? _Recommend 2-game blocks._
