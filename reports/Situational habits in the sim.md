# Situational habits in the sim

An audit of every place in sim/src where players or the AI coaches act differently because of the game situation (down, distance, field position, score, clock, momentum, energy, home or away), not because of the play itself. Read-only, 2026-12-05. "Hard" means every player or coach, every time. "Chance" means a dice roll, usually scaled by a rating. Line numbers are as of 2026-12-05.

Most of the situational logic sits in game.cpp (coach AI, clock, kicks, clutch, energy). The play files have only a few checks. Weather appears nowhere.

## QB (on the field)

| Where | What happens | Trigger | Numbers | Rating | Type |
|---|---|---|---|---|---|
| qbread.cpp:534, 812-830 | Sticks habit: looks past a catch short of the sticks to the step's other route; else the short one needs +1 m of window | 3rd/4th, 3+ to go; first 0.6 s after the set; catch short of to go − 1 | chance 0.35 + 0.45 × pre-snap | pre-snap | Chance, then hard |
| passplay.cpp:1634-1640 | Classic QB's older sticks rule: a short route needs +1 m of window | 3rd/4th, 3+ to go, first 1.2 s of reads | +1 m | none | Hard, every classic QB |
| qbread.cpp:669-700 | Hot throw when a blitzer comes free | free blitzer within 5 yd, after 0.45 s | per tick 0.15 + 0.25 × pre-snap | pre-snap | Chance |
| pressure.cpp:381-398 | Throws to the hot receiver he identified before the snap | counted blitzer free 0.25 s | per tick 0.3 + 0.4 × pre-snap | pre-snap | Chance |
| qbread.cpp:705-730 | Under pressure: the step's man, else anyone clearly open, else may throw away | felt heat | open bar by pocket presence and throw-away | pocket, throw_away | Mixed |
| qbread.cpp:894; pocket.cpp:169-185 | Throws it away | reads done and 2.0 s after the set, or a free rusher close late | rolled every 0.1 s | pocket, throw_away | Chance |
| pocket.cpp:182 | Intentional grounding is logged, never penalised | nobody within 10 yd, inside the tackle box | | | Hard |
| qbread.cpp:897-910; passplay.cpp:1654-1666 | Pass clock nearly out: throws to the best man if separation > 1 m, else throws away | pass clock − 0.35 s | | none | Hard |
| passplay.cpp:684, 3532 | Full line: pass clock at least 8 s; reaching it is a sack | | 8 s | | Hard |
| pocket.cpp:55-91 | Escapes the pocket; below 75 pocket presence may bail backward | rusher close and closing | bail 1.2 × (0.75 − pocket) | pocket | Mixed |
| pocket.cpp:99-127 | Scramble check | every 0.1 s after the set, lane open | ×1.6 vs man | scramble, speed, pocket | Chance |
| pocket.cpp:191-210 | Slips a sack | once per rusher | at least 3% | pocket, break_sack | Chance |
| passplay.cpp:3557-3567 | AI QB slides on a scramble | 1+ yd past the line, defender close | | seeks_contact | Hard once in range |
| game.cpp:2475-2507 | Run check at the line (flip, bounce, or check to Four Verticals) | extra defenders walked into the box | sees it 0.5 + 0.45 × pre-snap; keeps the run at 2 or less to go, inside the 3, or Q4 leading | pre-snap | Chance |
| game.cpp:2511-2516 | QB sneak replaces the called run | 3rd/4th and 1 or less, or 1 yd or less to goal | 50% | none | Chance |

## Receivers and ball carriers

| Where | What happens | Trigger | Numbers | Rating | Type |
|---|---|---|---|---|---|
| routes.cpp:35-60 | Stretch to the sticks | 3rd/4th, 3+ to go | | | Turned off 2026-12-05 (no longer called) |
| passplay.cpp:2800; routes.cpp:46 | Every route point capped at the goal + 9 yd, so red-zone routes compress | field position | | | Hard |
| pressure.cpp:351-376 | Sight route: converts to a quick slant vs a blitz | his key blitzes, under 0.6 s, under 5 yd deep | 0.5 + 0.45 × anticipation | anticipation | Chance |
| contact.cpp:826-830 | Reaches the ball for the line to gain or the goal | 0-1 yd short | 0.8 × reach_for_it, up to +0.5 m | reach_for_it | Chance |
| contact.cpp:218-219 | Carrier dives at the goal line | within 1.3 m of goal, moving forward, defender within 3 m | | none | Hard |
| passplay.cpp:3571-3580 | Steps out of bounds rather than take a hit; ignores the clock | within 2 yd of the sideline, defender close, seeks_contact under 50 | | seeks_contact | Chance |
| game.cpp:555-563 | Third-down back comes in | 3rd+, 5+ to go, bench back clearly better on pass downs and fresh | | hands, routes, blocking, stamina | Hard when it holds |

## Defence

| Where | What happens | Trigger | Numbers | Type |
|---|---|---|---|---|
| coverage.cpp:1430 | Underneath zone defenders squeeze routes short of the sticks | 3rd/4th, 3+ to go | gap capped at 0.5 yd | Hard, every zone defender |
| game.cpp:2174-2196 | Coverage mix by situation | 3rd & short: Cover 1, Man 2, Cover 0 up. 3rd & 7+: two-high and Fire Zone up. Red zone: man up | weights | Chance |
| game.cpp:2211-2229 | Run threat pulls a safety into the box | run downs, back's ratings, game YPC | DC tendencies | Chance |
| game.cpp:2231, 2253-2257 | Two-minute defence | Q2/Q4 under 2:00, offence trailing | Cover 0 ×0.2, two-high ×1.6; no robber, creeper or exchange | Hard and weights |
| game.cpp:2235-2236 | Dime package | 3rd & 7+ ×3, two-minute ×2 | | Chance |
| game.cpp:2299 | Cover 1 robber | 60% on 3rd & medium, else 45%, × aggression | | Chance |
| game.cpp:2302-2305 | Creeper | 10.4% of Cover 3, up on 2nd down and 3rd & 3-7 | | Chance |
| game.cpp:2308-2313 | Four-man stunts | 18%; up on 3rd & 7+ and two-minute; down on 1st & 10+ | | Chance |
| game.cpp:2325-2338 | Front choice | goal-line front 70% inside the 3 or 3rd/4th & 1; pass-rush fronts on 3rd & 7+ | | Chance |
| game.cpp:2295 | No mug looks inside the 5 | | | Hard |
| passplay.cpp:592-597, 31-33, 2583 | Goal-line front: box walks up, harder gap charge | goal-line front | | Hard |

## Offensive line

| Where | What happens | Trigger | Numbers | Type |
|---|---|---|---|---|
| protect.cpp:215-218 | Back's scan tag | 3rd & 7+ 30%, else 15% | | Chance |
| game.cpp:2801 | False starts: away ×1.15, home ×0.85 (assumes team 1 is away) | | | Chance |
| game.cpp:2802 | Defence offside from the hard count | 3rd/4th & 2 or less | ×2.5 | Chance |

Runs (gaprun.cpp) have no situational checks; runs change only through the call, the goal-line front, the sneak and the run check.

## Kicking

| Where | What happens | Trigger | Numbers | Type |
|---|---|---|---|---|
| game.cpp:1519-1533 | Onside kick | Q4 under 3:00, trailing by 1-16 | recovery 0.07 × ST coach term | Hard to declare |
| game.cpp:1542 | Deep kickoff | any time | 28% | Chance |
| game.cpp:1833 | Field goal if not going for it, else punt | opponent's 40 or closer | | Hard |
| game.cpp:1904; kickplay.cpp:189-211 | Pin punt inside the 10 | from own 42 or further | coffin corner 35% | Hard, then chance |
| kickplay.cpp:647-648 | Returner lets it go | kickoff into the end zone; punt inside his 7 or out of bounds | | Hard |
| kickplay.cpp:663-673 | Fair catch | coverer close at the catch | fair_catch, returns | Chance |
| kickplay.cpp:234-236 | AI never takes a knee in the end zone | | | Hard |
| game.cpp:1797-1831 | Fake punt or field goal | 5 or less to go, field range, not leading late | 2.5% / 1.2% × HC aggression | Chance |
| game.cpp:1637 | Extra point always a 33-yd live kick | | | Hard |

## Play-calling and coach AI

| Where | What happens | Trigger | Numbers | Rating | Type |
|---|---|---|---|---|---|
| game.cpp:1740-1784 | Fourth-down go grid (7 field zones × 6 distances) | 4th down | 0-0.88, × HC aggression | HC aggression | Chance |
| game.cpp:1778 | Go odds halved when leading late (not 4th & 1 between the 40s) | Q4 under 5:00 or OT | ×0.5 | | Hard modifier |
| game.cpp:1779-1780 | Always go for it | late, trailing by 4+; or Q4 under 2:00, trailing, FG over 55 yd | | | Hard |
| game.cpp:1782, 1715-1722 | Game-management error turns a go into a kick | rating under 50 | up to ~9% | HC game_management | Chance |
| game.cpp:1784 | Fourth-down blunder | big moment | 4% / 1% / 0.2% | HC concentration | Chance |
| game.cpp:1629-1633 | Two-point chart | Q4+, by margin after the TD | 0.92 at −2, −5, +1, +5, +12; −8 → 0.45 + 0.35a | HC aggression, game_management | Chance |
| game.cpp:1673-1683 | Two-point play | | 27% run | | Chance |
| game.cpp:2031-2036 | Run/pass by down and distance | | e.g. 3rd & 3-6 87% pass | | Chance |
| game.cpp:2040-2050 | Score and clock overrides | trailing late, two-minute, four-minute offence | | | Hard overrides |
| game.cpp:2053-2056 | Pass-first tendency | neutral situations | ±8 pts | pass_first | Tendency |
| game.cpp:2059-2060 etc. | Poor and good calls | caller under / over 50 | | play_calling | Chance |
| game.cpp:2084-2090 | Personnel by situation | short yardage heavy; 3rd & 7+ 45% 10 personnel | | | Chance |
| game.cpp:2109-2131 | Concept pools by distance | screens 1st/2nd only; PA early downs; Four Verticals 7+ | | | Chance |
| game.cpp:2150 | Flexed TE | 40% on 3rd & 4+, else 15% | | | Chance |
| game.cpp:2153-2159 | Under centre | down on 3rd & 4+ and late; up at 2 or less | | | Chance |
| game.cpp:1132-1146 | Situational coach used | 3rd+ or red zone | missing coach → ×0.75 | situational coaches | Hard |

## Clock and game management

| Where | What happens | Trigger | Type |
|---|---|---|---|
| game.cpp:1986-2009 | Victory-formation kneel | Q4 only, leading, enough clock to run out | Hard |
| game.cpp:2940-2946 | Defence calls a timeout after every running-clock play | Q4 under 3:00, offence leads by 1-16 | Hard |
| game.cpp:2947-2957 | Between-snap runoff: hurry 14 s, milk 39 s, huddle 38 s | Q4 under 5:00 by score; any Q2 under 2:00 (score ignored) | Hard |
| game.cpp:1090-1100 | Neutral tempo | caller tempo | Tendency |
| game.cpp:2956 | Slow-to-the-line blunder when hurrying | big moment | Chance |
| game.cpp:2012-2016 | Wasted timeout blunder | big moment | Chance |
| game.cpp:2664-2667 | Out of bounds stops the clock | last 2:00 of Q2, last 5:00 of Q4 | Hard |
| game.cpp:2920-2966 | Two-minute warning, even in playoff OT periods | | Hard |
| momentum.cpp:174-191 | Timeout to break momentum | momentum −3 or worse, 2+ timeouts, not late | Chance (8% a snap) |
| game.cpp:3017-3033, 1601-1604 | Overtime: 10 min, 2 timeouts (playoffs 15, 3); both possess, then next score wins | | Hard |

## Clutch, momentum, energy, home

| Where | What happens | Trigger | Rating | Type |
|---|---|---|---|---|
| game.cpp:346-359, 1150-1170 | Clutch shifts every on-field player's technical and mental ratings (coaches ×2) | playoffs, OT, or Q4 under 5:00 within 8 | clutch | Hard |
| game.cpp:356-370, 386 | Lapses and fouls rise when momentum is against a side | momentum under 0 | concentration | Chance |
| momentum.cpp:54-75 | Momentum swing size: home crowd, close and late, blowouts, trailing side | | leadership | Formula |
| momentum.cpp:111-141 | Extra momentum for 3rd/4th-down flags, 4th-down stops, goal-line stands | | | Hard |
| momentum.cpp:94-96 | Momentum halved at halftime | | | Hard |
| momentum.cpp:194-245 | Ratings shift with momentum; kicker accuracy by the full level | | consistency, leadership, resilience | Hard |
| game.cpp:648-675 | Less energy back between hurry-up snaps | hurry-up | recovery, stamina | Hard |
| game.cpp:510-574 | Tired players rotate (out under 72, back at 88; OL 50 / 70) | | stamina | Hard |
| game.cpp:452 | QBs never rotate for fatigue | | | Hard |
| energy.cpp:14-18 | Fatigue lowers ratings only under 80 energy | | | Hard |
| game.cpp:1021-1058 | Resilience dip after an interception, drop or fumble; play-caller dip after a turnover or big play allowed | | resilience | Hard |

## Missing or inert

- **Never written:** spike; Hail Mary or desperation logic; offensive timeouts from the coach AI (only the blunder and the momentum timeout); end-of-half kneel or field-goal logic in Q2 (the kneel is Q4 only).
- **Ignores the situation:** no carrier gets out of bounds to stop the clock; the QB's throws, risk and scrambles never look at the score or clock.
- **Defined but unused:** the playbook's situation tags (playbook.cpp:45-46, 307) are parsed but never read; routes_to_sticks() is no longer called.

## Code against comment

- **Defensive timeout (game.cpp:2940):** the comment says behind or tied; the code needs the offence to lead by 1-16, so a tie never triggers it.
- **Two-point chart (game.cpp:1631):** trailing by 8 after the touchdown (down 14 before it) gets a large go-for-two chance. This matches the published analytics advice to go for two when down 8 after a touchdown, so it is probably intended.
