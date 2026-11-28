# Group 8 review: what's built, how it was checked

_Management build session. Brief: `docs/handoffs/group8-staff-career-brief.md`. Choices: `group8-inferences.md`.
Branch `mgmt/group8` (from main 9c6f05a)._

| Step | State |
|---|---|
| M0 one person, one record | Built at the start of M2: a retiring player can become a coach with the same id |
| M1 #95 coach tendencies | Built; tests green; full check 0 FAIL (20-season soak and 10-season league) |
| M2 #13 staff loop | Built; tests green; full check 0 FAIL (20-season soak and 10-season league) |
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

## M2: #13 staff loop (with M0's one person)

**What changed for you**
- **Some retired players become coaches.** Odds start at 4 % and rise with leadership, mental ratings, a long career
  and competitiveness. They keep their id, name, personality and tendencies (the four asleep wake up), start in the
  pool, and their career history shows their playing years. Most players still just retire.
- **Every coach and executive has a career:** age, reputation (a word), salary, contract end, past jobs. The league
  viewer's Coaches tab shows Age, Reputation, Pay, Through, Morale (hover for why) and Career.
- **Group sliders:** nine teaching groups (QBs, receivers, line, ...). A coach teaches a group as before at 15 or more,
  less below it. They grow by coaching that group.
- **The carousel:** no seat is ever empty. Black Monday, AI clubs fire by results, decide expiring deals, and the
  pool gets its yearly inflow (retired players, college coaches, young entrants). Then offers until camp. A new head
  coach brings his own coordinators. Clubs earn two 3rd-round picks when a man they developed leaves to be a head
  coach or GM. The AI never fires your staff.
- **Staff morale:** dated and standing reasons (results, pay, control, the hot seat, his scheme, workload, a hostile
  colleague). It scales every duty rating ×0.88 to ×1.03, so it reaches game day. Staff approval is half ties with
  you, half morale.
- **Requests and promises:** staff ask for raises or releases. Yours wait 14 days (7 in season). Coach promises are
  judged a season later. Clinics can be booked from the day after the draft until camp.
- **Player and coach ties:** played for him, developed him, fairness, a liked coach fired, scheme fit. They feed morale
  and re-signing interest.
- One quality-control coach per side added on every club (the first rung).

**Checks**
- **Tests:** 435 management tests; all pass except #62's probe 4 (the known expected failure). New:
  `test_staff_loop13.cpp` (10 cases). The duties test now includes the morale step.
- **Fixes on the way:**
  - a leaving coach's refill could chain through other clubs and crash, so refills now come from the pool only;
  - in January the carousel read last summer's camp date and filled every opening at once;
  - a refill could take the wrong leaving man's seat (up to 34 seats briefly short);
  - the pool and QC coaches had no tendencies.
- **The full check:** both runs have 0 days with a violation and 360 sanity checks, 0 FAIL.

  | Row | 20 seasons | 10 seasons | Target |
  |---|---|---|---|
  | Head coach changes a year | 7.45 | 7.5 | 4–8 |
  | Coordinator changes a year | 33.7 (watch) | 33.4 (watch) | 15–30 |
  | Mean head coach age | 52.2 | 51.2 | 50–56 |
  | First-time head coaches' age | 48.0 (watch, by 0.03) | 46.2 | 42–48 |
  | Head coaches who played (%) | 31 | 50 (watch) | 20–40 |
  | Role fit drift a season (HC, OC, DC, position) | +0.02 to +0.04 | +0.06 to +0.10 (watch) | ±0.05 |
  | Pool top-ups a year | 10.4 (watch, by 0.4) | 7.7 | 0–10 |
  | Inflow (retired, college, young) | 17 / 29 / 28 | 16 / 28 / 29 | 10–20 / 25–35 / 25–35 |
  | Salary vs typical (12 roles) | 0.82–1.00 | | 0.8–1.2 |
  | Clubs over budget / seats short | 0 / 0 | 0 / 0 | 0 / 0 |
  | Staff-hire picks a year | 1.1 (watch) | 1.0 (watch) | 2–8 |
  | Pool size | 152 | 166 | 60–250 |

  - **Fit drift** is high early: clubs pick the best of the starting pool. It settles over 20 seasons.
  - **Staff-hire picks** are rare because three seasons on a club, then a head coach or GM job, is rare. The target
    may be high.
  - Watch rows overall: 74 (20 seasons) and 70 (10 seasons), against M1's 71 and 72.

**Not built:** coach trades and asking for compensation, the tax adjustment (clubs have no tax data), location as a
morale reason (no market or climate data), the other new roles (8 position coaches, AGM, analytics: a balance change).
The Part S pass-lean stacking question from M1 is still open.
