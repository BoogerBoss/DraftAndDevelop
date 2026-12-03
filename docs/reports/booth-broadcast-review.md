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

## Progress (2026-12-01, same day)

Rob chose **spot as fact**. Built since the reviews:

- **Tier 1 (wrong facts, contradictions):** half the distance only where it applies; the clock as the screen shows it
  and rounded above two minutes ("just over nine minutes left"), no "left left"; a kicker's numbers count today's
  kicks; no analyst take on a play an accepted flag wiped out; the analyst rules the reviews caught contradicting the
  play now require the matching result (gain, no touchdown, no drop, a short gain for "not big plays"); a defense's
  rankings only while it's on defense, an offense's game notes only when it has the ball; a "big return" only past
  the touchback line; the stadium first in the open; "offensive holding" / "defensive pass interference"; the punt
  returner fields the punt; "start at" only on a drive's first play; no "take a shot" when the game is decided;
  "decision time" only from midfield on; a pre-snap foul counts in the day's flags; "short of ten on the season".
- **Tier 2 (structure, repetition):** a long line (14+ words) once a game; tackle-detail lines twice a game; one
  "dropped" a line; kicks name the kicker and give the score; every extra point called; the checker's counts at zero
  except `nobody` (266 analyst lines still name no one).
- **The spot:** exact gains ("A gain of thirty."), the result line gives the spot ("First down Freedom, at the
  Blizzard thirty-eight.") instead of repeating the down.

Measured (20 AI games, `tune --booth 20`): analyst on 39% of snaps (was 42%), quiet 66% of the gap between snaps
(target 40-60%: incompletions no longer get a result line). Re-review of the same matchup before the spot change:
problems 2, 4, 6, 7, 9 better or fixed; it found a new batch of false facts (all fixed above).

Still to do (Tier 3): the referee's voice and verdicts on flags, wiped-out plays called as such, game management late
(kneels, timeouts on air, fourth-down decisions judged), callbacks to the pre-game threads, pre-snap reads, and the
266 analyst lines that name no one.

**Second re-review (after the spot change):** every spot and running total it checked on clean plays added up. It
found the spot after a flag wrong (the play's end, not the penalty's spot; 7-8 a game) and the spot said twice
(result, then set-up). Both fixed: no result spot after an accepted flag; the set-up leaves out a spot just given (0
repeats in 177 set-ups over four games, and a test). Also: third-down records judged by the rate, long touchdowns
called with their length, interceptions name the passer, "jump cut" / "lowered shoulder" for the move names, "hold
on" only in a close finish. Quiet between snaps is 67% (target 40-60%) now that incompletions have no result line
and the set-up is shorter; worth tuning with Tier 3's added voices (referee, verdicts).

## Tier 3 (2026-12-02)

Rob: "do it". Built:

- **Flags in three voices (P9-P12).** The play-by-play sees the flag and guesses who ("Flag down, back at the line.
  Looks like it's on the Skyline line"), the **referee** announces it (a new speaker: "Holding, offense. Ten-yard
  penalty. Repeat second down." / "Pass interference, defense. Spot of the foul. Automatic first down." / "Defensive
  holding. The penalty is declined. Third down." / offsetting fouls), and the analyst gives a **verdict** (a repeat
  foul counted: "the third false start on the Sol today... they've got to go to a silent count"; the crowd noise on
  the road; a touchdown or an interception taken off the board; a stop undone). A play the flag took away is called
  as such ("No touchdown. Instead it's second and twenty, back at...") and gets no ordinary take. The day's flags
  count no longer puts offsetting fouls on the home team.
- **Game management (P7).** Timeouts are called on air before the next snap (who, which of the half, how many left,
  why: saving the clock, before fourth down, icing the kicker), with the analyst's word on the late ones. The kneel:
  victory formation with the other side's timeouts, the final knee with the score; a knee into halftime. Fourth-down
  tries are framed by the analyst before the snap with a reason (field position, field-goal range, the run game today,
  the score and clock); punts and kicks in going-for-it country get a second guess as the kicking team comes on.
  Garbage time once a game.
- **Pre-snap reads (P16).** The analyst on what the defense shows (the box against the personnel, nobody deep, two
  high on third and long, a double A-gap look), only from pre-snap facts (fog: the look, never the call). The set-up
  and the read end before the snap.
- **Callbacks (P22).** The open's take comes back when it happens (the careless quarterback's interception, the
  turnover in a defensive game, the underdog taking the lead), as does the key to the game (the run, the stuffed run,
  the sack, the takeaway) and a note on a team's giveaways.
- **The 266 analyst lines that named no one**: all rewritten with a name or a number from the game (four parallel
  rewriters, each given the token rules; the checker and the token validator passed every line). The checker is now
  at zero on every count, with a new `clock` check (three "{clock} left" lines said "left left").

Measured (20 AI games, `tune --booth 20`): analyst on 45% of snaps (was 39%; target 25-40%): the new voices are mostly
the analyst's (verdicts on wiped-out plays, fourth-down decisions, reads, timeouts). Real crews' analyst share is
about this (the research's ~45% of words voiced); the text target may want raising, or the reads trimming further.
Quiet 64% of the time between snaps. Tests: commentary 22/22, including a new Tier 3 case (the referee on every flag,
declined said only when declined, no result or ordinary take on a wiped-out play, every timeout called, reads and
decisions before the snap and never on the wrong down, the final kneel names the winner).

**Tier 3 review (independent reader, Sol at Skyline, week 10).** Verdict: "a real step up"; every penalty spot and
down after a flag checked out, third-down tallies, drive summaries and running yards all true, the flag sequence
"reads like TV". Its problems, and what was done:
- A gain said as reaching the goal line with no score ("picks up eighteen" from the 18): the spoken gain now stops at
  the one when there's no touchdown (the stats keep the sim's figure).
- "One seconds left": fixed. Clock notes no longer in a blowout or with under ten seconds left.
- The careful quarterback's first interception had no callback: `cb.careful` ("Before the game I said Thacksley
  takes care of the ball. Not this time").
- A holding verdict about pass protection on a run: holding on a run has its own verdict.
- "The Skyline had the stop" on a first-down throwaway: a flag "undoes a stop" only on third or fourth down short of
  the line.
- "Down down twenty": the decision lines say the margin once; a punt's second guess no longer says "punting" before
  the punt is called; a field goal far behind on fourth and short gets a second guess.
- A timeout with no reason early in the game: a hedged reason ("didn't like what they saw from the formation", the
  play clock).
- "Has hit a wall all day" for a back with 112 yards: says the three stuffed runs instead. "Unanswered" when the other
  side hadn't scored: dropped. "Points were hard to come by" for a 20-0 winner: only 16 points or fewer. "Only nearly
  twenty-five yards": reworded. "Over a hundred and fifty" for 190: "nearly two hundred".
- Repetition: third-down set-ups on a 20-snap cooldown; six more plain set-ups; more verdict variants.
**Injuries, interviews, live reads (2026-12-02).** In-game injuries are a story now (P21): the man down on his snap
("That collision left Newfield down. The trainers are checking his knee"; the cart and the players kneeling on a
serious one; a concussion evaluation), then before a later snap the news ("Newfield is back in. He's playing through
that knee" / "Knapp won't return"), and the analyst on what it means by position (the backup quarterback, a target
gone, the new man in the secondary). The week's interviews (P20): a player on his first touch (back from an injury,
new here, his old team, a contract year, a first start, a rookie, a star), once a season each, and the head coach's
plan at his team's first drive from the public ranks. The analyst's read before the snap now works in the 3D game too
(when the AI calls the offense). Tests: commentary 24/24 (an injury told on its snap and its news after; interviews
once a season, the coach once a game; live reads before the snap). A test fix along the way: the live-read check
looped over a destroyed game's lines (it found none).

**The analyst's share (2026-12-02):** the target is now 25-45% of snaps (was 25-40%). The extra share is the
voices the reviews asked for (verdicts, decisions, reads, timeouts); real crews' analyst is about 45% of the words.
Left as is: the referee gives no player number (the sim doesn't record who fouled); garbage time is once a game.
