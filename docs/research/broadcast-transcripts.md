# Real broadcasts: what the booth actually does (#110 research)

Rob 2026-11-30: find full NFL games, transcribe them, log them as research, report what we learn.

## Method

- Five full-game uploads from the NFL's YouTube channel (and one older playoff game), read through YouTube's
  transcript panel in the browser. Nothing was downloaded. Four carry the broadcast's own closed captions, and three
  of those tag who is speaking. The 2018 game only has auto-captions.
- Numbers below were counted from the captions in the page (words, turns per speaker, keyword counts). Plays were
  read in samples of 10–15 minutes from each game (opening drive, mid-game, the final drive).
- The transcripts are the broadcasters' work, so they are **not copied into the repo**. This file keeps the
  numbers, paraphrased notes and a few short quotes. The full text stays on YouTube: open the link, then
  "...more" → "Show transcript".
- These uploads are trimmed to about 2–2½ hours (commercials and most dead time cut), so words per minute run
  higher than on live TV. Words per game and the speaker split are not affected.

## The games

| # | Game | Link | Crew (as captioned) | Captions |
|---|------|------|------|------|
| 1 | Ravens at Panthers, 2026 wk 11 (Panthers win by 2, seven lead changes) | https://www.youtube.com/watch?v=8mKttdFNlQ0 | Kenny (play-by-play), Jonathan Vilma (analyst), Megan Olivi (sideline), referee | CC, speakers tagged |
| 2 | 49ers at Cowboys, 2026 wk 10 | https://www.youtube.com/watch?v=Q7QKR3ZQJyM | Kevin (play-by-play), Tom (analyst), reporter, referee | CC, speakers tagged |
| 3 | Patriots at Bears, 2026 wk 7 (Thursday night) | https://www.youtube.com/watch?v=X_UVys8Md7Q | Thursday night crew | CC, no speaker tags |
| 4 | Chiefs at Broncos, 2026 wk 8 | https://www.youtube.com/watch?v=oiKvxZzmIzU | Jim Nantz, J.J. Watt, Tracy Wolfson (sideline), referee | CC, speakers tagged |
| 5 | Patriots at Chiefs, 2018 AFC Championship (overtime) | https://www.youtube.com/watch?v=BoVG6evyoRI | Nantz and Romo | auto-captions only |

## The numbers

| | Game 1 | Game 2 | Game 3 | Game 4 | Game 5 | **Our booth** (sample league game) |
|---|---|---|---|---|---|---|
| Words in the game | 15,500 | 16,200 | 17,400 | 16,600 | 23,300 | **5,360** |
| Play-by-play share of words | 38% | 47% | – | 54% | – | **83%** |
| Analyst share of words | 55% | 48% | – | 42% | – | **17%** |
| Sideline + referee share | 3% | 4% | – | 4% | – | 0% |
| Play-by-play words per turn | 29 | 41 | – | 34 | – | **9** |
| Analyst words per turn | 44 | 49 | – | 31 | – | **13** |
| Speaker changes in the game | 437 | 374 | – | 509 | – | ~1,000 lines |
| Referee announcements | 17 | 19 | – | 22 | – | 0 (the PBP says the flag) |
| Sideline reports | 5 | 6 | – | 7 | – | 0 |
| "We asked / he told us / he said" (the week's interviews) | 33 | 17 | 17 | – | – | 0 |
| Third-down mentions | 27 | 25 | 30 | – | – | many |
| Pressure / sack / blitz words | 28 | 44 | 60 | – | – | – |
| Coverage words (cover 3, single high, man, zone, press) | 42 | 28 | 23 | – | – | ~0 |
| Injury words | 9 | 13 | 11 | – | – | 0 in-game |

A broadcast runs about **110–150 words a minute** with roughly **one caption line every eight seconds** and almost no
gaps of more than 15 seconds. That works out to about 100 words per snap. Ours is about 30 words per snap.

## What they do, play by play

**1. The analyst talks as much as the play-by-play man, in paragraphs.** On every crew the analyst had 42–55% of the
words, and an analyst turn runs 30–50 words, three to five sentences. The play-by-play turns are shorter (about 30
words), but even those carry a fact or a story after the call. Ours: the analyst has a sixth of the words and one
sentence a turn.

**2. The analyst explains the play from the replay, in the language of the scheme.** He walks through the replay
("watch the route", "here is Bateman", "take a look at Roquan"). He names the coverage and the job one man failed at:
in cover three the middle safety has to be as deep as the deepest receiver, he bit on the fake, touchdown. He also
defines the term the first time he uses it: a fire zone is linemen dropping into coverage while linebackers and
safeties rush. Other terms that came up: press man, single high, two-man, wide zone, a levels concept, a chip block
on the edge, a free blitzer. And he ties it to the coaches: this coordinator comes from a single-high system, so
the offense attacks it with screens. Ours: "Presley got a hand in at just the right moment."

**3. The live call is short fragments, then the spot, then a fact about the man.** Name, action, place: "Brissett to
the air, third down and one, looking for Lee. There is a flag." After the whistle comes the spot ("taken down at the
Ravens 46, gain of seven") and then a running total or milestone tied to that man at that moment. Examples: his
team-leading 50th catch, his first today; eight different receivers caught one from the quarterback; almost 100
yards rushing. Ours has the season line (angle slot), team totals today (`57-numbers.json`) and a star's line today,
but not the everyday "his sixth catch today" on the man who just made the play.

**4. The week's interviews run through the whole game.** The crews quote what coaches and players told them in
production meetings ("we asked Minter about Brissett", "Todd Wash told us you need a tackle plan for Henry"). Each
quote comes out when that player or coach is involved. Game 1 has 33 of these. One theme (a star defender
calling out his teammates during the week) came back four times as the defense played well. Ours: stories only at
kickoff and between series, none from the week.

**5. Threads and callbacks.** Every crew keeps counting the game's story and coming back to it. Examples: seven lead
changes, "first score was a safety, then the trick play". After a stoppage late in game 1, the play-by-play replays
every score of the game in one breath. There are recaps "for a new audience" (the regional switch; our equivalent
is the quarter break and half), and a closing line with the record and its meaning ("Carolina goes to 5-5; Ravens
drop their sixth in a row despite..."). Ours has scoring runs and "earlier today this looked like..." for a
comeback, but doesn't call back to particular earlier plays or count lead changes.

**6. Records always come with their meaning** (Rob's "so what"). The record is never said alone. For example: 4-6 with
five straight losses, a big two-game stretch before the bye, four division games left, and every division rival
above .500 but them. The new `56-records.json` lines point the right way; the broadcast goes further and ties in the
schedule ahead (the bye, division games left).

**7. The clock and timeouts, explained before the play.** Example: 1:44 left, the other side has three timeouts and
needs only a field goal, "so they can run their whole offense". Fourth and one with 59 seconds, two timeouts left.
And second-guessing after: he should have thrown it out of bounds "and lived for another down". Ours sets up late
downs and says the timeouts left, but not what they let a team do, and it never second-guesses a decision.

**8. Seeing the play before it happens.** The analyst calls what's coming: "this has to be run", "watch the top of
your screen, watch the safety". In 2018 especially, the analyst read the coverage before the snap and named the
throw. Ours never predicts.

**9. Injuries during the game are a running story.** A player is down, the trainers come on, he goes to the blue tent
or the locker room ("concussion protocol"). Later: "Dotson has returned", or "still no Derrick Henry", and what that
means ("they only have Justice Hill now"). Ours: injuries only in the pregame report (in-game injuries are #93,
group 6).

**10. Flags have three voices.** The play-by-play sees the flag ("there is a flag"). The referee announces it (17–22
times a game). Then the analyst judges it on the replay: he did hold a little, "I've seen worse", but call it the
same way all game. Ours: one play-by-play line.

**11. A sideline reporter adds five to seven inserts a game,** about 60 words each. They're colour from the
sideline: the quarterback said he now knows his teammates' names, a player is limping, an injury update.

**12. Big moments: the voice goes up, then it lets the crowd breathe.** "Touchdown Dallas!" and "It is picked off by
Dodson!" are short and loud. The auto-captions mark crowd noise ("[applause]") about ten times in the final 11
minutes of the 2018 overtime. Then comes one summary line: "the exclamation point for the Carolina Panthers".

**13. Atmosphere and setting.** The weather at the open (a 60-degree, rainy afternoon), the crowd ("this Denver crowd
has a knack for letting their presence be felt"), and the stakes ("winner leaves here top of the division").

## How they say it: the phrasebook (Rob 2026-12-01)

Rob: "we need to do this smarter, me looking at each line and suggesting rewrites is not it". So, back to the games
for *how* things are said, situation by situation. Patterns are paraphrased; quotes are a few words at most. The
uploads start at the kickoff or just before, so the full pre-game show is cut (games 4 and 5 keep the crew's roll
call). Each pattern carries an id (P1...) that the line checker (`tools/commentary/lint_lines.py`) and the reviews
refer to.

**The open**
- P1. The crew is named in full at the start, the sideline reporter too ("Jim Nantz, J.J. Watt, Tracy Wolfson").
  Real crews are famous, so no biography; ours are not, so one clause on who they are stands in for that.
- P2. The first thing after the names is the stakes, said as one fact: whoever wins leaves top of the division; a
  big one before the bye; the meeting already decided something.
- P3. Then the sideline reporter with what a player or coach said this week (the cold, the trip, a player back).
- P4. The first possession is tied straight to last week: the quarterback's bad game, the back who ran all over
  this defense in week one, the receiver back from a hamstring.

**The live call**
- P5. Down and distance first, then name, action, target: "third down and one, [QB] to the air, looking for [WR]".
- P6. The tackle and the spot: "brought down by [name] after a gain of two", "to the 18, gain of five", "marked down
  just inside the 20", "about two yards shy". The spot is the yard-line number when the side is obvious, the team's
  name when it isn't ("at the Ravens 46"); "their own" is rare (2 in game 4).
- P7. Yardage is "a gain of N", "picks up N", "loss of N", "only got a couple", "nowhere to go". Never a bare
  number as a sentence.
- P8. Then the next down, then a fact on the man who made the play: his first catch today, up to 78 on the ground,
  his fifth catch of the season, a native returning home, held under 60 the last few weeks.

**Flags**
- P9. The play-by-play sees it first, often in the middle of the call: "there is a flag", "flag down on the far
  sideline", "flag came in from way in the back" (18 flag mentions in game 1).
- P10. The analyst guesses what and who, hedged: "facemask there, I think", "maybe too many men".
- P11. The referee announces it: the foul, offense or defense, the player's number, the yards (7 times in game 1).
- P12. Then the analyst judges it on the replay: "that'll be called every time", "I think that's the right call",
  "he did hold a little".

**The analyst**
- P13. Takes are opinions or plans, marked as such: "I think", "I like", "I love", "I would like to see", "what they
  need to do is", "if you're the Panthers you don't change anything" (game 1: 11 "I like/I think" in 17,000 words;
  game 4: one every few turns).
- P14. Every take names someone: the player, the coordinator by name, the coach; and a reason from this season or
  last week (the trade, the injury, the stats last week).
- P15. He walks the replay: "watch", "look at", "here is [name]", "take a look at [name]" (game 2: often after a
  big play or a flag).
- P16. He predicts before the snap (game 5 most): they're going to blitz up the middle; watch out for the fake;
  they'll run behind those two.

**Records and the league**
- P17. A record is never alone: "now 4-6 with five straight defeats", "up 4-0 in the division", "19-5 since the
  start of last season, best in the league".
- P18. Other games are brought in when they matter to this one: division rivals losing right now.
- P19. A player's history against this opponent or here: the kicker went five for five here last year.

**Around the game**
- P20. The week's interviews, said when that man is in the play ("we spoke to [coach]... he said").
- P21. Injuries as a story: down, trainers, blue tent, locker room, protocol, back or out, what it means.
- P22. The drive as a story: "on that first drive they put themselves in third and long", "[name] didn't have a
  catch before this drive".

## What this means for our booth

In order of how much they'd change the feel. **Built (Rob 2026-12-01): 1 and 2** (`42-breakdowns.json`,
`32-today.json`; the line-file README has the facts). The rest are proposals.

1. **Make the analyst longer and scheme-based (2–4 sentences on notable plays).** The sim already knows the
   coverage call, the shell, the blitz, the route, who was open, where the pressure came from, and who missed his
   job. Have the analyst name the coverage, the man who won or lost, why, and what the coach will do about it.
   Define a term the first time it's used in a game.
2. **Running totals in the result line.** Today's catches, yards, carries; a hundred-yard watch; "his first catch
   today"; how many receivers the quarterback has hit. The box score is already there.
3. **Callbacks and game threads.** Lead changes, "first score was a safety", the earlier mistake that's now been
   made up for. A recap at quarter breaks, half time and late stoppages. A closing line with the record and what it
   means.
4. **Clock and timeout talk late.** What the timeouts left allow, then a second-guess line after a bad decision
   (a sack taken when a throwaway would have stopped the clock, an interception on a forced throw).
5. **Pre-snap reads from the analyst.** The defense shows a single-high look, so he expects a run or a shot. Say it
   only when the sim's pre-snap read is real (fog: public knowledge only, so the defense's shown look, not its
   call).
6. **The week's interviews ("he told us").** Generated from management: the coach's plan for a star, a player back
   from injury, a trade arrival learning the playbook. Each said once, when that man touches the ball.
7. **Referee voice and analyst verdict on flags.**
8. **In-game injuries as a story** (with #93): down, tent, back or out, and what it means for the depth chart.
9. **A sideline voice** for a few inserts a game.
10. **Volume.** A broadcast says about 100 words a snap; our ticker can't. If the booth is ever voiced, the analyst
    share is the number to move toward about 45%. As text, aim for a richer analyst line on maybe one snap in four
    rather than more lines overall.
