# The booth against real broadcasts: review and fix order (#110, 2026-12-01)

Rob: "we need to do this smarter, me looking at each line and suggesting rewrites is not it." So the booth is now
checked three ways, none of which needs Rob to read lines:

1. **The phrasebook** (`docs/research/broadcast-transcripts.md`, "How they say it", P1-P22): how real crews say each
   thing, read back out of four of the five researched games.
2. **The line checker** (`py tools/commentary/lint_lines.py`): the phrasebook as rules over every line file (2,607
   lines). First run: 272 analyst lines name nobody, 43 records said alone, 16 bare yardage sentences, 15 live calls
   naming nobody, 14 team plans said as fact, 6 filler phrases.
3. **Two independent reviews**: fresh readers given only the phrasebook and one whole called league game each
   (Statesmen at Skyline, week 7; Blizzard at Freedom, week 12). They did not see the code or the fixes.

## What the reviews found (both games agree)

| # | Problem | Phrasebook | Seen | Kind |
|---|---|---|---|---|
| 1 | "About N yards" on ~57% of live calls; the spot (yard line) almost never said | P6, P7 | 73/129, 70/126 live lines | wording + decision |
| 2 | The analyst contradicts the play: praises coverage on a loss, "kept contain" on a touchdown, "had all day" on a hold, "two yards is a good result" on no gain | P14 | 6 + 4 | conditions too loose |
| 3 | Down and distance said twice: the result ("second and three") then the set-up again | P5 | ~110 snaps | structure |
| 4 | Templates repeat: one analyst paragraph 6 times, "big hit" 8 times on 5-yard catches, run sentences word for word | P15 | many | repetition limits |
| 5 | Flags in one voice: no referee, the analyst rarely judges, plays wiped out (a touchdown, an interception) with no reaction; three false starts in a row unremarked | P9-P12 | 21-22 flags a game | new voice + facts |
| 6 | False facts: "half the distance" at midfield; the clock read to the second with "left left"; a kicker's 4 of 8 not updated after a make; stale yardage at the end | other | 2-4 each | **bugs** |
| 7 | No opinions, no names in takes, no predictions; one-sentence analyst turns | P13, P14, P16 | 0 "I think" in 160 analyst lines | lines + facts |
| 8 | Situation ignored: "could take a shot" up 21 with 52 seconds left, timeouts read with no meaning, no "they can kneel", timeouts never called on air, fourth-down calls not framed as decisions | P7 | several | logic |
| 9 | Kicks and turnovers thin: kicker unnamed, no score after a field goal, interceptions and fumbles with no names or spot | P6, P8 | 4-8 | lines + tokens |
| 10 | Threads not called back: "the interceptions have been a problem", then an interception and nobody says so; milestones said a series late | P22 | 4 | memory |

Also: lines said at the wrong moment (a team's defense stat as its offense takes the field), the punter and returner
mixed up in one line, "Okay," starting result lines, the open out of order (the stadium after the injury report),
the final line with no meaning ("With the win, Skyline go to two and five").

**Already right (keep):** replay walks by name when they fit the play; the man's running total after the play
("Brookden's sixth catch today", "eight different receivers"); drive-as-story set-ups ("ten plays and nearly seven
minutes into this drive"); kick set-ups with a fact ("two of two from fifty this year"); short loud big-moment calls.

## Fix order

**Tier 1 - wrong facts and contradictions (bugs; no decision needed)**
- Half the distance only when it applies (near the goal line for that side), never on a spot foul.
- The clock: no "left left"; rounded ("just over nine to go") except under two minutes; at most once a drive.
- Analyst takes checked against the play: direction (gain, loss, score, stop), a flag that wiped it out, the side.
- Stats updated live (a kicker's makes, today's yards at the end).
- Punter/returner, start-of-drive wording, "Okay,", the stadium first in the open.

**Tier 2 - structure**
- Down and distance said once a snap (the result gives the spot and the man's fact; the set-up carries the down).
- Repetition limits: each template once a game, "big hit" only on real collisions, one "drop" a line.
- Kicks and turnovers name the kicker, the score after, the interceptor and passer, the spot.
- The checker's counts to zero where they should be (bare gains, filler, nameless live calls, takes said as fact).

**Tier 3 - new voices and reasoning (bigger)**
- The referee's announcement and the analyst's verdict on flags; wiped-out plays called as such; repeat fouls counted.
- Game management: the kneel, timeouts called on air, garbage time, fourth-down decisions framed and judged.
- Predictions before the snap (on what the defense shows - public only), callbacks to the pre-game threads.
- The 272 analyst lines that name nobody rewritten with a name and a reason (split by file, checked by the tests).

**Needs Rob's call:** the spot. Real crews say the yard line and "a gain of seven" as fact once the man is down; the
booth today hedges every gain ("about seven yards") because of the 2026-11-28 rule "spotted, not measured". The
reviews put this as the most noticeable difference. Options: (a) spot as fact from the sim ("to the 31, a gain of
seven"), hedging only near the line to gain; (b) keep the hedge.
