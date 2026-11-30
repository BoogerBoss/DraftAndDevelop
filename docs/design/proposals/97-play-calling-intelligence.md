# #97 In-game coach and play-calling intelligence — proposal

_Status: **approved 2026-11-29** (Rob: "approved as recommended", Q1–Q5 yes). Group 11b. Every number is a placeholder to tune. Sim and
management together; no new ratings._

## What exists today
- **The sim's play-callers** (rulebook §28): the coordinators call their sides (or the head coach takes one). A
  caller's **play calling** rating (with scheme knowledge, workload, his off game and clutch) decides how often a call
  goes at the opponent's weakness: above 50, up to 27 % of calls at 95. **But the "weakness" is the opponent's preset
  dials** (its coverage coordinator's man / zone lean), not what the caller has seen that day.
- **The game plan** (game preparation) cuts busts and helps pre-snap reads; the situational duty covers 3rd and 4th
  down and the red zone.
- **Coach tendencies** (#95): Aggression, Run ↔ pass (split, #47), Tempo are read; **Patience** is "accepted and read
  nothing yet (in-game plan changes with #97)".
- **Across games** (04 P7): opponents scout what you do on film; repeat a plan or a play about 80 % of the time and
  you get read. The Innovator trait slows it.
- **Analytics (#14):** the win-probability graph, the halftime "Our game" view and tidbits; #14 noted a research gap
  on opponent adaptation.
- **Nothing in a game adapts to the game itself:** no reading the opponent's tendencies as they show, no halftime
  adjustment, no going back to what works or dropping what doesn't.

## The idea
Each play-caller **keeps a notebook during the game**: what the other side does by situation, and what's working for
him. A good caller reads it sooner and acts on it more; at halftime he makes his biggest change. He also knows he's
being read, and a smart one breaks his own habits. How good he is at all of it comes from ratings he already has.

## The design
1. **Two reads, from the same ratings:**
   - **Before the game:** the game plan's scouting of the opponent's tendencies from film (04 P7, game preparation),
     as now.
   - **In the game:** what he sees today, by situation (down and distance, field zone, personnel, score): the other
     side's run / pass, its coverages and blitz rate, its formation tells; and his own concepts' success today.
2. **Acting on it:**
   - **Going at what he sees:** once a tendency shows enough (a few snaps in that situation), his "good call" goes at
     the **tendency he's seen today** instead of the preset dial. A higher **play calling** rating reads it from
     fewer snaps and acts on it more often.
   - **Going back to what works:** concepts and runs that have worked today get more of his calls.
   - **Dropping what doesn't:** ones that keep failing get fewer. **Patience** (#95) sets how fast: a patient caller
     keeps calling a failing run game to set something up, an impatient one abandons it after a few stops.
3. **Halftime:** the biggest update. Each side's caller resets his read on the first half (sized by **game
   preparation**, plus your analytics' halftime report when you have one, #14) and carries a new plan into the second
   half.
4. **Being read, and breaking tendencies:** each caller also tracks how predictable he's been today. A high **play
   calling** caller (and the **Innovator** trait) breaks his own tendency once he's been too predictable, calling the
   other thing on a down where he's been readable. Across games, 04 P7 stays as now.
5. **Late-game and 4th-down reads:** a defence facing an aggressive 4th-down team today prepares for the go on 4th and
   short; an offence facing a defence that's blitzed every 3rd down checks into its hot routes more (#98's checks).
6. **Momentum** (#90): no direct link; a caller who reads the game well creates the plays that move the meter.
7. **What you see:**
   - **in a game:** tidbits from your staff ("They've run on 1st down 8 of 10 times today", "Our play-action is 4 for
     4"), as good as your analytics director and coordinators (#14);
   - **at halftime:** your coordinators' adjustment notes on the "Our game" view;
   - **after the game:** the report's adjustments section (what each side changed, and whether it worked);
   - **the data hub:** each opponent's play-calling tendencies by situation over the season.
8. **When you call the plays** (Play or Call involvement): you get the same tidbits as reads; nothing adapts for you
   automatically. When you've delegated, your coordinators adapt as above.

## AI teams
The same: their callers read, adapt, adjust at halftime and break their tendencies by their own ratings and Patience.

## Soak checks
- A higher play-calling caller beats a lower one by a measurable but modest margin (inside #20's staff-effect
  targets: about +1.5 to +3 points a game for coordinators).
- Second-half scoring shifts after halftime adjustments (the better preparer gains a little).
- A team that's very predictable in a game gets punished more as the game goes on.
- Patient callers stay with the run longer; impatient ones drop it sooner, visibly in run shares by quarter.

## Interactions
The sim's play calling (rulebook §28) · #95 Patience and the other tendencies · 04 P7 tendencies across games · #14
analytics tidbits and halftime · #98 player checks · #90 momentum · #20 staff-effect test · the Innovator trait.

## Not in scope
Players' own reads and checks at the line (#98). New ratings. Difficulty (#51, later).

## Questions for Rob
- **Q1.** Each caller keeps an in-game read of the other side's tendencies and his own success, from ratings he
  already has? _Recommend yes._
- **Q2.** Good calls go at the tendency seen today (play calling sets how fast and how often), going back to what
  works and dropping what doesn't at the pace of his Patience? _Recommend yes._
- **Q3.** Halftime as the biggest update, sized by game preparation and your analytics report? _Recommend yes._
- **Q4.** Callers track their own predictability and break it (play calling and the Innovator trait)? _Recommend
  yes._
- **Q5.** Tidbits in the game, halftime notes, an adjustments section after, and opponents' tendencies in the data
  hub? _Recommend yes._
