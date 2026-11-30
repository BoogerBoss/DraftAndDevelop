# #90 Momentum and home-field advantage — proposal

_Status: **approved 2026-11-29** (Rob: "Commit and next"). Group 11b. Every number is a placeholder to tune. The sim and 3d
sessions build the on-field side._

## What exists today
- **Home-field advantage is a flat edge.** Management's placeholder scores (`season.cpp`) give the home team a base
  1.0 point plus a travel edge (0.3 local to 2.2 intercontinental) plus altitude. In the sim, crowd noise only moves
  false starts (visitors ×1.15, home ×0.85).
- **The design has a word nobody reads yet:** the stadium's crowd is "Home-field advantage" (#24), from hardcore and
  core fans' atmosphere (§14).
- **Momentum doesn't exist.** Leadership is read only by management (the Room's voices, #87); the rating index says
  "on the field: later (#90)".
- **Rob 2026-11-24:** momentum should replace or tie into home-field advantage.
- **Real football:** home teams win about 53–56 % of games (about 1.5–2 points); research finds only small momentum
  effects, so they must stay small.

## The idea
Momentum is a **swing meter** in each game, pushed by successful plays strung together, big plays and the score,
felt more or less by whether you're home or away. The side it favours plays smarter, harder and cleaner; the side
it's against gets slower to react, sloppier and more frustrated. Your leaders feel it least, and when they make the
plays, the whole team rides it. Small and by odds; never a scripted comeback.

## The design (Rob 2026-11-29)
1. **The meter:** one bar per game, **−100 (away rolling) to +100 (home rolling)**, starting at 0. It drifts about
   10 % back toward the middle each play; halftime takes it halfway back.
2. **What moves it** (base points to the side that made the play; placeholders, before the multipliers below):
   | Offence | Points |
   |---|---|
   | Successful play (40 % of the yards needed on 1st, 60 % on 2nd, a conversion on 3rd or 4th) | +2 |
   | 3rd-down conversion · 4th-down conversion | +4 · +8 |
   | Big play (pass 20–39, run 15–39) | +8 |
   | **Huge play** (40+ yards; Rob 2026-11-29; instead of the big play) | +10 |
   | Touchdown · field goal · 2-point conversion | +10 · +4 · +5 |
   | Long scoring drive (10+ plays or 6+ minutes), on top of the score | +6 |

   | Defence | Points |
   |---|---|
   | **Failed offensive play** (short of the successful-play bar; Rob 2026-11-29: so momentum isn't just possession) | +1 |
   | Sack · tackle for loss | +5 · +3 |
   | **Run stuffed** (a run for 0 yards; Rob 2026-11-29) | +2 |
   | **Not even close** (Rob 2026-11-29: with 5+ yards needed, a run or catch that gains under a quarter of them and is
   tackled at once, 1 yard or less after contact or the catch, e.g. 3rd and 10, a 2-yard catch, down) | +2 |
   | **Big hit** (Rob 2026-11-29: on its own; the sim flags a tackle with high hit power at speed, about 1–3 a game) | +5 |
   | Pass defended on 3rd down (forces a punt) · three-and-out forced | +3 · +6 |
   | Interception or fumble recovery | +15 |
   | Defensive touchdown · safety | +20 · +12 |
   | 4th-down stop · goal-line stand (a stop inside the 5) | +12 · +15 |

   | Special teams | Points |
   |---|---|
   | Long return (40+) · return touchdown | +8 · +15 |
   | Blocked kick or punt · onside kick recovered | +15 · +12 |
   | Fake punt or field goal converted · field goal 50+ | +10 · +6 |

   | Your own mistakes (points to the other side) | Points |
   |---|---|
   | Drop on a catchable ball | −3 |
   | Drive-extending penalty · personal foul or unsportsmanlike | −5 · −6 |
   | Pre-snap penalty in a big spot (3rd or 4th down, red zone) | −3 |
   | Missed field goal or extra point | −5 |

   Events stack: a big hit that forces a fumble is +5 and +15.
   - **No strings** (Rob 2026-11-29): a run of good plays adds up on its own; no multiplier for plays in a row.
   - **The score and the clock:** close and late up to ×1.5; a blowout (21+) ×0.4; the trailing team's good plays
     ×1.15 (comeback energy).
   - **Leader-made plays** (Rob): when a high-leadership player makes the play (the catch, the sack, the turnover),
     that event counts more: up to ×1.2 at leadership 20, scaled from about 12. A leader leading the way lifts the
     whole team.
3. **Home and away** (scaled by the crowd: the stadium's Home-field advantage word from fans, stadium size and noise,
   stakes and rivalry; a neutral site has none):
   | | Their good plays | Their bad plays |
   |---|---|---|
   | Home | ×1.25 | ×0.8 |
   | Away | ×0.9 | ×1.2 |
4. **Levels −5 to +5** (Rob 2026-11-29; plus = the home team, minus = the away team; 0 = Even). Hard to reach and to
   hold at the extremes:
   - **Each push counts less the further out the meter is** (near the middle in full; near the top a fraction).
   - **The extremes fade faster:** about 3 % back toward even a play near the middle, up to about 18 % near the top.
   | Level | Name (placeholder) | With it / against it | Share of plays (either team), target |
   |---|---|---|---|
   | 0 | Even | none | about 40 % |
   | ±1 | Stirring | ±1 | about 25 % |
   | ±2 | Building | ±2 | about 17 % |
   | ±3 | Rolling | ±3 | about 10 % |
   | ±4 | Surging | ±4 | about 6 % |
   | ±5 | On fire | ±5 | about 2 % (a couple of plays in a typical game, often none) |
   The level cuts on the meter are set in the soak so these shares come out (a rough model put them near 17 · 29 · 39
   · 46 · 53 on a 0–100 scale, with each event point worth about 0.9 on the meter).
   - **Balance test** (rough model, 2026-11-29; Rob Q3: a long drive should reach **high level 2**): a 12-play home
     touchdown drive lands **high in level 2**, fading within the opponent's next drive. The same drive followed by a
     pick-six reaches **level 4**; a three-and-out after it holds level 3. Level 5 takes a longer run of swing plays.
5. **The ratings it moves** (Rob's list; never physical ratings, never strength or power):
   - **Mental:** hustle · play recognition · anticipation · pre-snap · scheme discipline.
   - **Hidden:** concentration (drops and busts) · **penalty proneness and dirtiness, against only** (frustration
     flags; momentum never makes you cleaner than you are).
   - **Technical:** vision · throw under pressure · pocket presence · progressions · catching · pass block power,
     technique and footwork · get off · tackling · kick accuracy · punt accuracy.
6. **Who feels it less** (each player on his own):
   - **Leadership** (the key, Rob): a high-leadership player is **less hurt by a swing against him** (up to about half
     of it at 20). It doesn't shield his teammates; it lifts them through the plays he makes (point 2).
   - **Resilience** (personality): cuts how much a bad swing gets to him.
   - **Consistency:** a steady player feels swings both ways less (smaller highs, smaller lows).
   - **Clutch is out of momentum** (Rob); it keeps its own big-moment roll.
   - The resisters stack with a cap, so even the steadiest player feels a big swing a little.
7. **Breaking it: a timeout knocks the meter back by level** (Rob Q5; the side it's against calls it: the head
   coach, or you when you hold game-day decisions). Mild on purpose (Rob 2026-11-29: teams have 3 timeouts a half, so a big knock-back would
   cancel momentum); it only takes the edge off the top levels:
   | Level against you | After your timeout |
   |---|---|
   | 1 | 1 (no change) |
   | 2 | 2 (no change) |
   | 3 | 2 |
   | 4 | 3 |
   | 5 | 4 |
   A turnover or a big play still flips it fast.
8. **Home-field advantage comes from the crowd** (point 3's multipliers, plus the visitors' false starts and missed
   checks). **Travel is already covered** (Rob 2026-11-29): #32's travel fatigue is designed and built (travel tier,
   east-bound harder, adaptability and the director of team operations soften it). So the flat home edge in
   `season.cpp` (a base point plus travel-tier points plus altitude) is **dropped once every game runs the full
   engine** (#46), rather than counting travel twice. Altitude has no effect after that unless #32 adds it. Target:
   home teams win about 53–56 %.
9. **What you see in 3D:** a momentum bar on the scorebug with the tier word; the crowd's sound and animation rising
   and falling with the meter; sideline energy and celebrations; the commentary calling the swing (#110); after the
   game, the swings chart (when it turned, why) and analytics (#14): your record after big swings, whose plays moved it.
10. **Worked example:** the home team trails 17–14 in the 4th. Four successful plays, then a 25-yard catch by
    their captain (8 × 1.25 home × 1.5 close and late × 1.2 leader ≈ 18), then a touchdown: a jump to level +3 ("Rolling"). The visitors play at −3 on the listed ratings, their line jumps a little more in the
    noise; their veteran leader feels about −1.5. A sack and a three-and-out swing it back.

## AI teams
The same: their crowds, leaders and head coaches' timeouts.

## Soak checks
- Home win rate 53–56 %; average home margin about 1.5–2 points; playoff and rivalry games a little higher.
- Momentum effects small: after a swing, the next drive's scoring rate changes only a few points; comebacks from 14+
  down at half in real ranges.
- Teams with strong leaders lose fewer games after big swings against them, by a small margin.
- A loud stadium with a good team measurably helps; an empty one doesn't.

## Interactions
#87 the Room and voices · #78 stadium · §14 fans and atmosphere · #32 travel fatigue (already built) · #46 full engine ·
#98 communication and checks · #110 commentary · #14 analytics · the sim's penalties and lapses (#31, #91).

## Not in scope
Weather (the sim's list). New ratings.

## Questions for Rob
- **Q1** yes: the meter, the events (no strings; the defence +1 for each failed play), score and clock, and the
  leader-made-play bonus.
- **Q2** yes: **no flat home bonus or away penalty** (Rob 2026-11-29); home-field advantage comes only from the crowd
  through momentum and the visitors' false starts; travel stays #32's fatigue.
- **Q3** yes: levels −5 to +5, hard to reach and hold at the extremes, with a long drive reaching high level 2 (scale
  about 0.9).
- **Q4** yes: leadership (the key), resilience and consistency; clutch out.
- **Q5:** a timeout knocks the meter back one level from 3 up; levels 1 and 2 are unchanged (point 7).
