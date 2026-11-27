# Group 8 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group8-staff-career-brief.md`. Choices: `group8-inferences.md`.
Branch `mgmt/group8` (from main 9c6f05a)._

| Step | State |
|---|---|
| M0 one person, one record | Plan approved by Rob 2026-11-26 (`group8-m0-person-plan.md`); built at the start of M2 |
| M1 #95 coach tendencies | Built; tests green; full check 0 FAIL (20-season soak and 10-season league) |
| M2 #13 staff loop | Not started |
| M3 #16 your career | Not started |
| M4 #71 person page data | Not started |
| M5 #14 Part B | Waits for Rob's order |

## M1: #95 coach tendencies

**What changed for you**
- Every coach has six tendencies, 1–20, each with a word:
  - Aggression and Patience: the same tendencies players have;
  - Run or pass, Tempo, Trick plays, Coaching style: coach-only.
  - In the league viewer's Coaches tab, hover a word for the ends his job shows.
- **Taskmaster, Player's coach, Aggressive and Conservative are gone** as traits. The tendencies do their work, on a
  sliding scale instead of on/off:
  - the head coach's **coaching style** sets practice fatigue (×0.92 to ×1.12), a strict room, the growth and morale
    leans, coach fit with each player, and whether a team meeting demands or rallies;
  - the defence's play-caller's **aggression** sets the blitz lean; the offence's play-caller's **run or pass** sets
    the pass lean; each coordinator's **aggression** sets his unit's game-plan dial when you delegate it;
  - the head coach's **patience** sets how long a starter keeps his job and how slowly a rookie gets one;
  - the head coach's **aggression** now reaches the sim (4th downs, 2-point tries). Before, every team played at the
    sim's default.
- **A GM's Aggression** is his philosophy's aggressive scale, shown with the tendency's words. Nothing it does changed.
- **Players carry the four coach-only tendencies asleep:** hidden, read by nothing, drifting each season toward
  their coaches. Players also drift toward their coaches' Aggression and Patience. They wake up when a player
  becomes a coach (M2).
- Most coaches still have a special trait (QB whisperer, Teacher, ...). Each remaining trait is as common as before,
  so some coaches now have none.

**Checks**
- **Tests:** all 424 management tests pass. #62's probe 4 is the known expected failure. New:
  `test_coach_tendencies95.cpp` (10 cases), and the coaching adapter test covers the head coach's aggression.
- **One fix on the way:** the four new tendencies first shifted the player generator's random stream, so every
  generated player changed and four seed-sensitive tests failed. The generator now skips them, and the same seed
  makes the same players as before. Those tests pass unchanged.
- **#95's soak checks** (4-season soak, 32 teams):
  - coaches at each end of each tendency: 13–20 % (target about 1 in 6);
  - players' mean aggression, last season minus first: −0.27 (target ±0.5);
  - practice fatigue from coaching, league mean: 1.01, the old traits' 1.01 measured on main.
- **4th-down go rate** (through the sim, every pairing of two 8-team leagues, seeded head coaches against all at
  10, the old default): −4 % and −1 %, inside the 5 % target. The pass share didn't move.
- **The rest of the short soak:** no new FAIL. Against main's short soak on the same seed, 7 rows moved from watch to
  ok and 8 from ok to watch, none on what #95 touches directly: the usual short-soak noise. The full check (20
  seasons, 10-season league) is the judge.
- **The full check:** 424 tests pass (the one failed assertion is #62's probe 4). The 20-season soak: 20 league years day
  by day, 0 days with a violation, 331 sanity checks, 0 FAIL. The 10-season league: the same, 0 FAIL. #95's rows:
  - coaches at each end: 12–17 % on every end, all ok, in both runs;
  - practice fatigue from coaching: 1.01 and 1.00, ok;
  - players' mean aggression, last season minus first: −0.33 over 10 seasons (ok), −0.53 over 20 (**watch**, just past
    ±0.5; −0.27 over 4). A slow slide of about 0.03 a season, **and it was already there:** main before M1 (943db32,
    with only this row added), the same seed and 20 seasons, slides −0.55. #95's pull toward coaches adds nothing to it.
    The slide comes from the players' own drift (#74), not from group 8.
  - Watch rows overall: 71 (20 seasons) and 72 (10 seasons), against 68 in the committed reports and 70 in main's own 20-season soak (with the aggression row).

**For the 3d session (Part S):** the coaching record already carries the head coach's patience, the offence's
caller's run or pass and tempo, the defence's caller's run or pass and trick plays. Management's game plan already
leans the pass rate ±3 points on the play-caller's run or pass (the size the old trait had). If Part S also shifts the
sim's run share from the same value, the two stack. One of them should own it: Rob's call.

**Not built (noted in the data):** "results" drift (a gamble that cost or won a game) needs a per-game 4th-down
record in management. There are no stored saves to migrate.
