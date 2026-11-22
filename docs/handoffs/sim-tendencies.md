# Handoff: tendencies, every position (2026-11-22)

_Written by the design session for the 3D sim session, at Rob's request. Do this **after the QB realism brief**
(`sim-qb-realism.md`), or interleave the QB part with its step 3 if that's cleaner. Same rules: main, your own files
only, commit each step (when Rob says so in your session), no pushes, tests and replays green and Unreal building at
each commit, the rulebook updated, choices logged without stopping. Report in `sim-tendencies-review.md`._

**The design (approved 2026-11-22; read in full):** `docs/design/proposals/74-qb-styles.md` (#74 with #75), and its
summary in `docs/design/00-systems.md` §3. A2's table is the contract: each tendency's choice, and the ratings that
decide whether the choice works.

## The rule
**Ratings are how well; tendencies are what he chooses.** A tendency never adds quality. It changes his choices and the
spread of outcomes; his ratings decide whether the choice works. Two players with the same ratings and different
tendencies should get different stat lines and about the same value.

## Steps
1. **Scale:** tendencies come in on **1–20** (10 = neither end). Convert at the sim boundary; at 10 everything plays as
   today's defaults (50), so nothing moves until a tendency does.
2. **The QB's four** (aggression already read; add **throws deep, scramble, throw away**), using the research in
   `docs/research/football-philosophy/12-deep-qb-reads.md` §9 and the split ratings from the QB realism brief.
3. **Defence:** **ball hawk** (play the ball for the pick or strip vs the safe swat and staying on top), **hit or
   wrap** (forced fumbles vs missed tackles), **goes for sack** (the sack vs rush lanes and contain).
4. **Carriers and receivers:** **seeks contact** (fights for yards vs steps out or slides, QB included), **goes over
   the middle** (contested catches and middle routes vs shying away); finish **bounce** and **fair catch**.
5. **Game-plan dials** as inputs per unit, each −3..+3 of the player's tendency (management computes each player's
   effective tendency from his coachability and the game-plan coach's game preparation; until then accept a dial value
   and apply it straight). QB **Play it safe ↔ Take shots** (throws deep, aggression, throw away, scramble);
   defence **Disciplined ↔ Gamble** (aggression, ball hawk, shoots gaps, goes for sack); carriers **Protect the ball ↔
   Fight for yards** (reach for it, seeks contact); returners **Safe ↔ Take chances** (fair catch). Freelancing is
   management's roll; the sim just gets the effective number.
6. **Style stats** in the box score and season export: QB average throw depth, scramble rate, throwaways, time to
   throw; defenders missed tackles, forced fumbles, interceptions, big plays allowed; runners yards before contact,
   outside runs; returners fair-catch rate.
7. **Soak checks** (74's table): QB throw depth in the real range (~6.5–9.5 yd); interceptions by style; scramblers'
   rate several times a pocket passer's; ball hawks more picks and more big plays allowed; hitters more forced fumbles
   and more missed tackles; same ratings with different tendencies → different stat lines, similar points a game.
   League numbers unchanged with every tendency at 10.

Not yours: seeding, drift, style labels, scouting and scheme fit (management, mgmt-queue item 13).
