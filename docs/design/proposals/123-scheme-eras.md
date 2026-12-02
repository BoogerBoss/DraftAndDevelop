# #123 Scheme eras — proposal

_Status: **approved 2026-12-01** (Rob: Q1–Q5 yes). From #117. Small: the trend engine already exists in #18 §7; this is the long view of
it. Every number is a placeholder to tune._

## What exists today
- **#18 §7 Scheme trends (approved):**
  - **share and success:** each season the League report counts teams per scheme family, and each family's success
    over a rolling 2 seasons (the champion counts double);
  - **copying:** AI hiring favours hot schemes, new coaches' scheme weights drift toward them, and fitting players
    cost more;
  - **countering:** when an offensive family passes ~35 %, defences tilt to its counters (a counter table in data);
  - **fading:** a hot scheme's pull decays after 2 bad seasons.
- **#18 §8:** carousel fashions ("teams want young offensive minds").
- **#18's rule changes** react to dominant tactics and scoring.
- **#117:** college classes drift toward what the pros want (about 5 seasons).
- **The set history** (FLA 1946–2026) ships records, champions and the Hall of Fame; **#119** reads a player's numbers
  against his era.
- **Nothing names or records the long swings**, and "his era" has no definition yet.

## The design
1. **No new trend engine** (Q1): #18 §7 drives the swings, #117 feeds the players with a lag, #18's rule changes
   shift the stat environment. #123 only **detects, names and records** them.
2. **What makes an era** (Q2): a clear shift that holds:
   - one scheme family's share above about 35 % (offence or defence) for 4+ seasons, **or**
   - the league's style moving clearly for 4+ seasons (pass rate, points a game, play-action share, man rate),
     often after a rule change.

   It's named by the media (#55) from data templates: "The Air Raid years (2031–2039)", "The two-high decade",
   "The ground-game revival". An era ends when the shift fades; quiet stretches are "transition" years.
3. **The almanac's Eras page** (Q3):
   - a timeline, season by season, of scheme shares and the league's style numbers, with each era marked;
   - per era: the defining teams and champions, the coaches who led it (and their trees, #16), the rule changes
     inside it (#18), the stars of its style;
   - your seasons on the same line ("You ran wide zone against the Air Raid years").
4. **Era-adjusted numbers** (Q4): records and career pages gain an **era index** for the main stats (100 = his
   era's league average, 120 = 20 % better), so a passer from a run-heavy era isn't buried under a passing era's
   totals. #119's Hall of Fame case and the media's all-time lists read the index.
5. **The set history ships its eras** (Q5): FLA 1946–2026 comes with its eras named and its scheme mix by decade, and
   the league starts with today's mix (the last era running or in transition).
6. **News:** a season-end line when an era starts or ends ("Analysts call it: the Air Raid years are over"), in
   #118's Results and awards group.

## AI teams
Nothing new: they follow #18 §7 as built.

## Soak checks (long saves)
- Eras last about 5–15 seasons; about 3+ in 50 seasons.
- No scheme family above about 50 % of the league for more than about 10 seasons.
- Era indexes centre on 100 in every era.

## Interactions
#18 §7–§8 trends and rule changes · #117 college trends · #13 coordinators · #55 media naming · set history (01 #23) ·
#119 Hall of Fame · 00 Records and almanac · #118 news · #16 trees.

## Not in scope
Changing how trends move (#18); new schemes.

## Rob's answers (2026-12-01)
- **Q1–Q5** yes.

## Questions for Rob
- **Q1.** No new trend engine: #123 detects, names and records what #18 §7 and #117 already drive? _Recommend yes._
- **Q2.** An era is a scheme family above about 35 % or a clear style shift holding 4+ seasons, named by the media?
  _Recommend yes._
- **Q3.** An Eras page in the almanac: the timeline, each era's teams, coaches, rule changes and stars, and your
  seasons on the same line? _Recommend yes._
- **Q4.** Era-adjusted stats (an index, 100 = the era's average) in records, career pages and Hall of Fame cases?
  _Recommend yes._
- **Q5.** The set history ships its eras, and the league starts in today's mix? _Recommend yes._

## Backlog suggestions
- **Season in review** (backlog #124; Rob 2026-12-01 changed "state of the game" into this and picked the sections):
  stand-out players, coaches, teams and schemes; the highest-scoring game; records; the game of the year; biggest
  upsets; breakouts and disappointments; the rookie class; best and worst moves; the best hire at each major staff
  position; milestones; farewells and the Hall of Fame class; the champion's story; trends and next year's rule
  ballot; the media's predictions graded; your team's chapter.
