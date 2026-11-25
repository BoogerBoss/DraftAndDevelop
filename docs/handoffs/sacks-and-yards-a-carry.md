# Where the low sacks and yards a carry come from (sim session, 2026-11-25)

_Queue item 2. Report only: nothing in the sim or the tuning targets changed. The league check runs a little low on
sacks (2.10-2.15 a team-game, target 2.2-2.8) and yards a carry (3.97-4.13, target 4.2-4.6)._

## How it was measured
- `tune --game 400 --fast 2`: 2.10 sacks, 4.04 yards a carry (last night's 200 games: 2.15, 3.97).
- `tune --qbstats 300 --fast 2`: dropback timing and pressure.
- `tune --running --reps 400`: the play test (docs/tuning-running.txt).
- A throwaway splitter in the scratchpad (300 fast-mode games, even teams; it isn't in the repo). It sorts every
  play that counted (after flags) by situation. It gives 2.15 sacks and 4.13 yards a carry. The gap to 3.97-4.04
  is about two standard errors of a few hundred games. Read the yards a carry as "4.0-4.1".
- NFL figures come from the repo's research: `reports/NFL pass play timing.md` and
  `docs/research/football-philosophy/02-run-game.md` section 10. Anything marked _unsourced_ isn't in either.

## Sacks: too little pressure, not too few sacks per pressure

| | Sim | NFL |
|---|---|---|
| Pressure, share of dropbacks | **23.7%** | 31-34% |
| Sacks per pressure | 23.2% | about 19-21% (the tuner's target) |
| Sacks, share of dropbacks | 5.5% | about 6-7% |
| Time to throw | **2.37 s** | 2.8 s |
| Dropbacks lasting 4 s or more | 3.3% | about 13% |
| Blitz (5+ rushers) | 28.2% | 27-32% |
| Sacks wiped out by an accepted flag | 0.07 a game | - |

By situation (sim):

| Situation | Pressure | Sacks a dropback | Time to throw |
|---|---|---|---|
| 1st and 2nd down | 21.8% | 5.5% | 2.31 s |
| 3rd and 7+ | **33.5%** | **6.7%** | 2.59 s |
| Red zone | 23.0% | 5.4% | - |
| Two-minute | 24.4% | 5.0% | - |

- **The cause:** the ball comes out too early, so the rush never gets the time to win. On 3rd and long the QB holds it
  longer (2.59 s), and pressure and sacks land right on NFL levels. On early downs he throws at 2.31 s, and
  pressure falls to 22%.
- **Not the cause:**
  - converting pressure to sacks (higher than the NFL's, if anything);
  - the blitz rate;
  - flags wiping sacks out (0.07 a game).
- **The fix direction:** the same as `reports/NFL pass play timing.md` found:
  - The QB holds the ball about 0.4 s longer on normal dropbacks.
  - The rush may need trimming at the same time, so pressure stops near 31-34% instead of climbing past it.
  - At the current sacks per pressure, 31% pressure gives about 6.2% of dropbacks, about 2.4 sacks a game: inside
    the target.
  - Not built. It's a timing retune touching every pass number, so it needs Rob's go-ahead.

## Yards a carry: too many stuffs and too little after contact

| Designed back runs (21.6 a team-game) | Sim | NFL |
|---|---|---|
| Yards a carry | 4.16 | RB about 4.3-4.4 |
| Stuffed (tackled at or behind the line) | **22.2%** | 15-17% against even and under fronts; teams 13-23%, most 15-19% |
| Yards before contact | 1.81 | about 1.4-1.6 (estimate) |
| Yards after contact | **2.35** | 2.94 (PFF 2024) |
| Runs of 15+ yards | 4.4% | about 3.4% (estimate) |
| Missed tackles a carry | 0.10 | _unsourced_ |

Other carries:

| Carries | A team-game | Yards a carry |
|---|---|---|
| QB scrambles | 1.35 | 5.80 |
| QB keeps and sneaks | 0.80 | 2.84 |
| Kneels | 0.33 | -1 each, about -0.06 on the league figure |

By situation (designed back runs):

| Situation | Yards a carry |
|---|---|
| 1st and 10 | 4.31 |
| Short yardage (to go 2 or less) | 4.00 |
| Inside the 10 | 2.48 (the end zone caps it, as in the NFL) |
| 4th quarter, leading | 4.42 |

- **The biggest piece is after contact.** Sim backs get *more* yards before contact than NFL backs, but go down about 0.6
  yards sooner after it. Over 21.6 carries that is worth about 0.5 yards a carry, more than the whole shortfall.
  - It fits last night's #89 finding: near the line, the tackler arrives under control and the miss chance sits on
    its 2% floor.
  - Broken grips are 0.21 a carry; misses are 0.10.
  - The place to look is the contact model's fall forward and the first tackler's hold (`contact.cpp`), not the
    blocking.
- **The second piece is stuffs.** 22% against about 16%: five points of runs that lose yards instead of gaining
  three or four is worth about 0.2 yards a carry. The play test's stuff causes are:

  | Stuff cause | Sim | NFL (estimate) |
  |---|---|---|
  | Penetration | 71% (playside and backside about even) | 35-40% |
  | Unblocked man | 14% | about 25% |
  | Edge and spill | 2% | about 20% |
  | Linebacker fill | 3% | about 15% |
  | Back's misread | 11% | about 5% |

  Linemen winning into the backfield is far over-represented. So is the back's own misread.
- **Not the cause:**
  - Situations: early-down runs (4.31) sit at the NFL level, and goal-line and short-yardage runs are a small share.
  - Kneels.
  - Loaded boxes: only 1% of the sim's runs face 8+ in the box. Its box measure is narrow (within 5.1 yd of the
    ball, tackle to tackle), so the 83% of runs against 6 or fewer can't be set beside the NFL's "about 75% against
    a neutral 7-man box" until it's measured the NFL's way.
  - The long runs: 15+ yard runs are slightly more common than the NFL's.
- **Scrambles** at 5.8 yards each look short; the NFL's yards a scramble isn't in the research (_unsourced_). They're
  6% of carries, so even 7.5 a scramble would add only about 0.1 to the league figure.

## What would close the gap (not built)
1. **Yards after contact:** the carrier's fall forward and leg drive through a first wrap, mostly at the line.
   - Goal: about 2.9 after contact, with before contact held near 1.6-1.8.
   - Check with `tune --running` (after-contact isn't printed there yet; the splitter's measure would need adding)
     and the rating-effect rows for power and break tackle.
2. **Stuffs:** trim penetration (the run-block hold against a single rusher, and the back-side hinge).
   - Goal: 15-19% stuffed, with the cause shares moving toward the NFL's.
   - The back's misread (11%) is worth a look too.
3. **Sacks:** the QB's timing retune from the pass timing report (about 0.4 s longer on normal dropbacks), then trim
   the rush if pressure passes 34%.
   - This one moves completion, yards an attempt and the read shares too, so it needs the whole pass tuning re-run.

Each of these is a tuning change, so none was made. Rob decides whether and in what order.
