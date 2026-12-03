# #4 Tendencies: the full evaluation — proposal (replaces 04-coachable-tendencies.md)

_Status: **approved 2026-12-03** (Rob: Q3, Q5–Q7 yes; Q1–Q2 dropped, no new tendencies; Q4 dropped) (Rob: un-park #4, new proposal from everything since). Rob 2026-11-19 deferred #4
for "a full evaluation of tendencies: more tendencies for players, and tendencies introduced for coaches". The old
draft (`04-coachable-tendencies.md`) is kept for history; most of it has since been decided elsewhere. Management
(drift, coaching, the player page) and sim (readers, game-day lean). Every number is a placeholder to tune._

## What's been decided since the deferral
| Old #4 idea | Now | Where |
|---|---|---|
| Tendencies change at all | **Yes, continuously**: kept as decimals, moving a little every week | #137 (approved 2026-12-03) |
| Scale and words | **1–20**, 10 = neither end; your players as words on two-ended scales, others as fogged scout notes | #74 A1, A6 |
| Nature / current / target, habits becoming nature | **Gone**: one value that drifts; nothing snaps back, no hidden "nature" | #137 |
| Which tendencies move and how fast | **Two types**: body (follows speed, wear, injuries) and judgement (toward disciplined with age); sizes by age band; coaching and habit at most 0.5 / 0.4 / 0.25 / 0.15 a year | #137 |
| Coaching pulls players | **Toward the coach's own value** for shared tendencies (aggression, patience); otherwise toward the unit's game-plan dial | #95 T4, #74 A4 |
| You coach a tendency on purpose | **Tendency work** in the individual focus slot: pick a tendency and a direction; he Embraces, is Willing, Reluctant or Refuses (coachability, ego) | #133 (moved to #137) |
| One-game instructions | **Game-plan dials by unit** (Play it safe ↔ Take shots; Disciplined ↔ Gamble; Protect the ball ↔ Fight for yards; Safe ↔ Take chances), up to about ±3, scaled by coachability and game preparation | #74 A5 |
| Tendencies for coaches | **Six coach tendencies**: aggression and patience shared with players; run ↔ pass, tempo, trick plays, coaching style coach-only; GMs' aggressive ↔ cautious **is** aggression | #95 |
| Every player has every tendency | **Yes** (all 15 for every player; the position's main ones listed first); players carry the coach tendencies asleep | #137, #95 T7 |
| Tendencies have no value of their own | **Yes**: they matter through scheme fit and production | #74 A7 |
| AI play-calling tendencies by situation | **League caller table**, coaches' tendencies move callers off it | #147 |

So the old draft's core (nature, targets, widths, habit-to-nature) is **replaced**, not built. What's left open is
below.

## The design
1. **More player tendencies** (Q1). _Rob 2026-12-03 on the candidates: **Slides** is aggression (sliding or taking
   the hit becomes one more reader of aggression); **Keeps it** is already decided by coverage recognition (#140, #89's
   one owner of the read); **Jumps the count** is just get-off; nothing new needed for those three. **Plays to the
   whistle** is covered too: hustle sets how hard he's going at the whistle, the hidden **dirtiness** trait (with
   penalty proneness) sets the late hits and personal fouls. **No new tendencies; Q1 and Q2 dropped.**_ Original text: the systems added since (#98 checks, #129 option routes, #134 cut blocks, #136
   protection, #140 option offence) make new **choices** that no tendency covers yet. Each candidate is a style (no
   end is better), every player carries it, and its type sets how age moves it (#137):

   | Candidate | Who it matters for | Ends | Type | What reads it |
   |---|---|---|---|---|
   | **Keeps it** | QBs (all carry it) | gives on the close read ↔ keeps on the close read | judgement | read option and RPO decisions when the read is borderline (#140, #138's RPOs) |
   | **Checks at the line** | QBs | sticks with the call ↔ checks out often | judgement | how often he uses #98's checks and hot routes when the look is borderline; more checks, more right plays **and** more busts and delay penalties |
   | **Slides** | QBs, and anyone carrying the ball in the open | fights for every yard ↔ gives himself up early | body | slide or run out of bounds vs taking the hit: yards against hits taken and injury odds (#32 wear) |
   | **Jumps the count** | pass rushers and the whole front | waits for the ball ↔ times the snap | judgement | a better get-off on some snaps against more offside and neutral-zone flags |
   | **Plays to the whistle** | everyone | stops at the whistle ↔ finishes every play | judgement | late-hit, unnecessary-roughness and taunting flags against the occasional extra yard or forced fumble at the end of a play |
   | **Stays on his route** | receivers (all carry it) | runs it as drawn ↔ breaks off to find space | judgement | on scramble drills and broken plays (SD, #144), and on the drawn option routes' borderline choices (#129) |

   Recommend **Keeps it, Slides, Jumps the count and Plays to the whistle** now (clear choices, clear readers);
   **Checks at the line** and **Stays on his route** after #98's checks and #129's option routes are built, so they
   read a real system. **Hustle is never a tendency** (Rob's rule).

2. **Seeding for the new ones** (Q2), as #74 A3: 10 plus a lean from personality, plus a roll. Placeholders:
   keeps it from competitiveness and ego up; slides from resilience and professionalism down (and age, as a body
   tendency); jumps the count from aggression and competitiveness up, professionalism down; plays to the whistle from
   competitiveness and ego up, professionalism down; stays on his route from coachability up, ego down. Coaches carry
   them asleep (#95 T7).

3. **Coach tendencies drift the same way players' do** (Q3): #95 T3 has them move once a season, capped at ±1, while
   #137 made players continuous. Coaches become **continuous too**, at #137's **judgement** sizes by age band (a
   coach's age), with #95's pushes kept: experience a little toward the middle, results (a gamble that cost or won a
   game) a small nudge, his personality's lean, and a young assistant toward his boss's values by coachability. One
   rule for every person.

4. ~~**Under pressure** (Q4)~~ _Dropped (Rob 2026-12-03): clutch has nothing to do with the game plan; it stays as
   built (technical and mental ratings in big moments only)._ Was: the game-plan lean (#74 A5) is the only short-term shift, so pressure acts on that:
   in the sim's high-leverage snaps (late and close, playoffs), a player's lean toward the plan is scaled by his
   **clutch** (#27, two-sided): clutch 20 keeps the full lean, clutch 1 keeps about half and plays closer to his own
   tendency. Odds, not a switch; no scripted outcomes. His own tendency never moves on one snap.

5. **Opponents read with a lag** (Q5): other teams' view of your player's tendencies comes from his past tape
   (fogged, #74 A6), so a habit you coach out keeps showing in their reports for a few weeks. This is how the fog
   already works; #4 makes it a rule for the scout reports and #97's in-game reads (they believe the tape until the
   game shows otherwise).

6. **Who picks tendency work for AI and delegated teams** (Q6): the position coach picks tendency work only for a
   **clear mismatch** with the scheme or the player's ratings (a scrambler in a pocket offence; high reach for it
   with poor ball security; throws deep with poor deep accuracy), and only when no rating focus is more valuable
   for him (young players' growth first). Delegation never picks tendency work against the scheme. AI teams use the
   same rule.

7. **Mentors** (Q7, small): a mentor (#8) adds a small pull toward **his own** value of a shared or position
   tendency, inside #137's coaching-and-habit limit (not on top of it), scaled by the bond. A patient veteran back
   makes the rookie a little more patient.

## What you see
- New tendencies appear on the player page with the others, the position's main ones first, as words on their
  two ends (your players) or scout notes (others).
- Coach pages: the six coach tendencies as now; the bar moves through the season like a player's.
- Tendency work's list gains the new tendencies his position uses.
- No new screens.

## Soak checks
- Every tendency's league spread stable over 20 seasons (no drift to one end), new ones included; coaches too.
- New tendencies move their readers the expected way: keeps it → QB keep share on option reads; slides → QB hits
  and injuries; jumps the count → offside flags and get-off; plays to the whistle → late-hit and roughness flags.
- AI tendency work: picked only for mismatches, rare (a few players a team a season).

## Interactions
#74 tendencies and styles · #95 coach tendencies · #133 individual training · #137 drift · #147 calling · #98
checks · #129 option routes · #140 option offence · #138 RPOs · #32 wear · #27 clutch, coachability, ego · #8
mentoring · #97 in-game reads · the rulebook's penalty rates (new flags).

## Questions for Rob
- ~~**Q1.**~~ _Dropped (Rob 2026-12-03: no new tendencies)._ New player tendencies: **Keeps it, Slides, Jumps the count, Plays to the whistle** now; **Checks at the
  line** and **Stays on his route** once #98's checks and #129's option routes are built? _Recommend yes; add or
  drop any._
- ~~**Q2.**~~ _Dropped with Q1._ Seeded as the others (10, personality lean, roll), coaches carrying them asleep? _Recommend yes._
- **Q3.** Coach tendencies drift continuously at #137's judgement sizes, #95's pushes kept? _Recommend yes._
- ~~**Q4.**~~ _Dropped._ Under pressure, the game-plan lean scaled by clutch (half at 1, full at 20)? _Recommend yes._
- **Q5.** Opponents' reports of your players' tendencies lag (from past tape)? _Recommend yes._
- **Q6.** AI and delegated tendency work only for clear mismatches, and only when no rating focus matters more?
  _Recommend yes._
- **Q7.** Mentors pull a little toward their own tendencies, inside #137's coaching limit? _Recommend yes._

## Rob's answers (2026-12-03)
- **Q1–Q2** dropped: no new tendencies. Slides → aggression; give or keep → coverage recognition (#140); timing the
  count → get-off; finishing at the whistle → hustle, with dirtiness and penalty proneness for the flags.
- **Q3** yes. **Q4** dropped (clutch is not tied to the game plan). **Q5–Q7** yes.
