# #91 Hidden traits review — proposal

_Status: **approved 2026-11-30** (Rob: "approve commit and next"). Group 11b. Every number is a placeholder to tune. #89's pass for the
on-field hidden traits: what each moves, how often, and who moves it. With #27 (the one person model) as the frame;
no new traits._

## What exists today
All hidden traits are 1–20 (10.5 average), fixed unless noted, and shown only as scout notes (#27, #36).

| Trait | What it moves on the field today | How often (measured) | Who or what moves it |
|---|---|---|---|
| **Consistency** | **Off days** (rulebook §23): rolled once a game; his technical and mental ratings drop for the whole game (never physical) | 50 % at 1, 30 % at 10, 5 % at 20; about 15 of 50 players a game | Fixed |
| **Concentration** | **Lapses** (§23): a late reaction on one snap: anticipation and play recognition (a QB's decisions) −40, a receiver's hands −20. The game plan cuts them (§28) | 1.2 % a snap at 1, 0.4 % at 10, 0.1 % at 20; about 14 a game | Fixed |
| **Clutch** | **Big moments** (§23): technical and mental ratings ±5 (−5 at 1, +5 at 20) in the last 5 minutes within 8, overtime and every playoff snap | Every big-moment snap | **Grows** with big-game snaps, at most +3 a career |
| **Penalty proneness** | **Flags** (§21): seven fouls (false start, offside, both holdings, defensive holding and illegal contact, both pass interferences), each by the player's proneness | Tuned to the real per-team-game counts (6.4 a team a game, these seven 4.1) | Fixed |
| **Dirtiness** | **Nothing on the field.** Management only: joint-practice scuffles (#19) | — | Fixed |
| Coaches' consistency, clutch, concentration | An off game, big-moment lift or drop, and blunders (§26) | Built | As players |

**Problems found:**
1. **Dirtiness does nothing in a game.** #27 says it decides "which kind of flag", but personal fouls aren't built
   (§20's not-built list: roughing, unnecessary roughness, face mask). Management's flagrant fines (MG29) pick the
   player by low **professionalism**, not dirtiness.
2. **Scale mismatch:** the sim reads a **penalty discipline** of 0–99 (75 average; proneness factor
   ((100 − discipline) / 25)^1.3), while the trait is penalty proneness 1–20. No conversion is written down.
3. **Concentration and scheme discipline blur:** ratings.json says concentration drives "drops and busted
   assignments", #90 says "drops and busts", and §28 calls the game plan's lapse cut "busts". Since #112 Q4 they're
   two different things: a **lapse is late** (concentration), a **bust is wrong** (scheme discipline).
4. **What raises them in a game** is listed but not built: energy and rust raising lapses (#32), momentum against
   raising lapses, flags and dirtiness (#90).
5. **You can't see any of it** except through scout notes: off days, lapses and coaches' off games show nowhere
   (§26: "not built: coaches' off games shown anywhere").

## The design
1. **Consistency: keep as built.** Off days stay once a game, one-sided, technical and mental only. Additions:
   - Low energy (#32) and momentum against (#90) don't touch it (they have their own effects); rust already lowers
     ratings directly.
   - **Seen through results, not a number** (Rob Q1): your position coach calls out "looked off today" on a player
     who had an off day **if he notices** (his coaching rating sets how often). If he doesn't notice, there's no
     callout. He's never wrong: no callout on a player who was fine.
2. **Concentration: lapses mean late, nothing else.**
   - Wording fixed everywhere: concentration = **late reactions** (a drop, a step late, a slow read); scheme discipline
     = **busts** (the wrong job). §28's game-plan line becomes "lapses".
   - **What raises lapses in a game:** low energy (#32: up to ×1.5 when gassed), momentum against (#90's list), the
     road crowd on the offence's pre-snap (with #98 1d). The game plan still lowers them.
   - **By position, what a lapse is** (today's −40 covers most): the QB a slow read; receivers a drop or a late break
     reading; linemen a late snap reaction (a late set or a late fit, from the −40 anticipation); defenders a step late
     on the read and in a pair rule (#112); the long snapper a slow or high snap (his long-snap −20); kickers none
     (clutch and their accuracy cover them).
3. **Clutch: keep ±5, two-sided, with a slightly wider big moment.** Today's list (the last 5 minutes within 8,
   overtime, playoffs) plus:
   - a **4th down in the second half within 8**;
   - a **go-ahead or tying kick** in the last 2 minutes or overtime (the kicker's moment).
   Growth stays as built (at most +3 a career). **Only technical and mental ratings move** (Rob Q3 confirmed; §23):
   the same groups as an off day. Physical ratings (speed, strength, size, balance), tendencies and hidden traits
   never move.
4. **Penalty proneness: one written conversion and two in-game raisers.**
   - **Conversion** for the sim (management sends the sim's 0–99 penalty discipline from the 1–20 trait):
     | Proneness | Discipline sent | Flags vs average |
     |---|---|---|
     | 1 (cleanest) | 95 | ×0.13 |
     | 5 | 87 | ×0.45 |
     | 10.5 (average) | 75 | ×1.0 |
     | 15 | 63 | ×1.65 |
     | 20 (most flagged) | 50 | ×2.44 |
     (discipline = 75 − 2.1 × (proneness − 10.5) below average, 2.6 above; a single straight line would send 99 at
     proneness 1, and a player who is almost never flagged at all.)
   - **In a game:** momentum against raises it (#90, frustration), and so does fatigue a little (a gassed lineman
     holds more: up to ×1.2).
   - **Coaching** doesn't change the trait (fixed, #27), but a head coach who runs a tight ship cuts his team's
     flags a little on the field: his **Influence** (discipline) up to −10 % at the top. Q4.
5. **Dirtiness: how bad the foul is, not how often** (Rob Q5). **Penalty proneness sets the likelihood** of every
   flag; **dirtiness sets the magnitude** once he's flagged:
   - **A clean player's** flags are the minor ones for the moment (a hold, a false start, a 5-yard face mask).
   - **A dirty player's** flags on the same moment are the severe kind: the hold becomes a takedown, a tackle a late
     hit or unnecessary roughness, a hit on the QB roughing the passer, a grabbed mask the 15-yard face mask, a hit on
     a defenceless player; the worst are **flagrant**, with an ejection chance.
   - **The personal fouls get built** (§20's list: late hit and unnecessary roughness, roughing the passer, face
     mask, defenceless hits, taunting), rolled on the contacts where they can happen by **proneness**, with dirtiness
     choosing the grade; counts tuned to real per-team-game rates (step 0 research for the numbers).
   - **The league's rules** set how strict (#18: roughing strictness, player safety), and flagrant ones bring an
     **ejection** chance.
   - **Off the field:** the fouls feed management's **flagrant fines** and discipline (MG29), which then pick the
     player by what actually happened, not by professionalism; joint-practice scuffles (built).
   - **Elsewhere:** a personal foul is already a momentum event (#90: −6); a late hit is a contact for injuries
     (#93); momentum against raises dirtiness (#90).
   - **No upside on the field** in v1: a dirty player isn't better, just more costly. Q5.
6. **Coaches' minds: keep as built,** and show them: the game report notes a coach's off game or blunder ("a wasted
   timeout before the 2-minute warning") when your staff or the media would see it.
7. **How you learn them** (the fog, #36): scout notes as now, plus **evidence from games**: your coaches' notes
   (point 1), lapses named in the game report ("a step late on the crosser"), big-moment results, and flags (which
   are public stats, so proneness becomes fairly clear over a season; dirtiness shows in personal fouls). Notes
   tighten with games played, as #98's "bites" notes do.

## AI teams
The same traits and rules; their coaches' notes feed their own decisions (#9 valuation reads the fogged traits).

## Soak checks
- Off days, lapses and big moments at today's rates; flags per team-game at the real counts with the new fouls in.
- Proneness 1 vs 20 at about a fifth vs two and a half times the average flags; dirty players draw most personal
  fouls.
- Clutch players measurably better in big moments, but no more than the ±5 allows (no runaway late-game edge).
- Gassed players lapse and hold more; tired teams' flags rise late in games, a little.

## Interactions
#27 the person model · #31 consistency · #36 scouting notes · #32 energy and rust · #90 momentum · #93 injuries ·
#98 noise and checks · #112 pair rules · #18 the league's rules · #19 joint practices · MG29 discipline and fines ·
#110 commentary · #92 the overall formula (hidden traits stay out of the overall).

## Not in scope
Injury proneness, severity and healing (#33, #93). Learning and adaptability (off the field). New traits (#35).

## Rob's answers (2026-11-30)
- **Q1** yes, revised: a coach callout only when he notices an off day; no callout otherwise, never a wrong one.
- **Q2, Q6, Q7** yes.
- **Q3** yes; clutch moves technical and mental ratings only (confirmed).
- **Q4** yes: the conversion table, fatigue and momentum raising flags, a head coach's Influence cutting them up to
  10 %.
- **Q5** revised: proneness drives how often, dirtiness how severe; no in-game upside.

## Questions for Rob
- **Q1.** Consistency as built, plus your position coach's "looked off today" note? _Recommend yes._
- **Q2.** Concentration means late only (busts are scheme discipline); lapses rise with low energy, momentum against
  and road noise; the by-position list? _Recommend yes._
- **Q3.** Clutch: add a 4th down in the second half within 8 and a go-ahead or tying kick late? _Recommend yes._
- **Q4.** Penalty proneness: the conversion table (proneness 1 about ×0.13 the average flags, 20 about ×2.4);
  fatigue and momentum raise it; a head coach's Influence cuts his team's flags up to 10 %? _Recommend yes._
- **Q5.** Dirtiness drives personal fouls (late hits, roughing, face mask, defenceless hits, taunting) and ejections,
  feeding fines, momentum and injuries, with no on-field upside? _Recommend yes._
- **Q6.** Show the coaches' off games and blunders in the game report? _Recommend yes._
- **Q7.** Hidden traits learned from game evidence too (coach notes, lapses named, big moments, flags), tightening
  over a season? _Recommend yes._
