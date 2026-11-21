# Fog and scouting rebuild, plus coaching duties — review for Rob

_Overnight build, 2026-11-20, on branch `mgmt/fog-scouting` (from main 516d1a5). Nothing is pushed or merged. Brief:
`fog-scouting-implementation.md`. Every choice the sources didn't settle is in `fog-scouting-inferences.md` (F1–F57);
the ones worth your eye are listed below, most important first._

## Where it stands
- **Milestones FS0–FS10 are built and committed**: 8 commits, the last being FS10. FS5–FS7 share a commit (one module), and so do FS8–FS9 (one regenerate; F39).
- **Checks, 10 seasons (`docs/reports`)**:
  - 0 FAIL, 21 watch items out of 130 checks, no roster or cap violations on 3,653 days.
  - Every #25 and #36 soak check is in range.
  - 229 of 229 management tests pass; the contract check passes 44,822 checks and the viewer check passes on all 32 tabs, including the new Scouting tab.
- **Checks, 20 seasons:** 0 FAIL, 26 watch, 7,305 days with no violation; the fog checks hold (details below).

## What was built
| Milestone | What you can see |
|---|---|
| FS1 Coaching duties | Every 04 A4 duty has holders, loads, sharing (up to 3, load rounded up), capacity and the stretch. The AI lays them out, and the head coach calls a side when he out-calls that coordinator by 3. One game-day record per team in the shape of the sim's `CoachingContext`. **Practice tab → Staff chart** (load per coach, every duty, what the staff hands the sim) |
| FS2 Knowledge layer | Three %s per team per player (football, character, medical), public floors by player type, joins (your physical, his arrival band), the league-year fall, the migration from one % |
| FS3 Own players' bands (#25) | Opening widths 10 / 6 / 6 / 4 with floors 3 / 2 / 1 / exact; one step after a season with you; new arrivals start from your scouts' read + 2; offseason programme weeks at 0.5; a serious injury reopens its ratings to ±3. Potential is never exact (floor 4 for your veterans) |
| FS4 Others and prospects | Never exact (floor ±2, 3 blocks at best); potential width = year width + 16 × (1 − S(%)); 0 % shows "?" |
| FS5 Unlocks (#36 §2) | Notes on their track from their %, found week by week; about 3 % of shown notes are wrong; 100 % finds everything findable; medical stops at 90 without your physical |
| FS6 Sources (#36 §3) | Focus splits, access factors, all-star week, combine medicals and 45 interviews, pro days, 30 visits, games against him, free-agent talks, joint practices, own-player gains |
| FS7 Scouting jobs (#36 §3b) | Players, lists, rosters (with team knowledge), filter searches, regions, parts of the draft, hidden gems; scout options and Auto-assign; queues; the weekly report; overload; staff-recommended searches. **New Scouting tab**: coverage per team, jobs, scouts, the week's report, the class with three %s and the next unlock on each |
| FS8 AI reads beliefs | Cuts, signings, claims, re-signing and trades read each team's own read, never the truth, and discount what they haven't seen |
| FS9 Wording (#24) | `data/display/ladders.json` and one lookup. Letters for everyone not on your team, and potential as a letter range ("B to A−"). Owner goals in words, scout grades as letters, "Fans" and "Home-field advantage"; the old trend words are gone |
| FS10 Soaks and tuning | 23 new soak checks (the "fog" group) and the tuning below |

## Soak results against the targets (10 seasons, `docs/reports`)
| Check | Result | Target |
|---|---|---|
| Draft-day coverage, a team: deep · fundamental · light · floor | 50 · 102 · 150 · 82 | ~50 · 120 · 140 · 75 |
| Round-1 prospects at the draft: football · character · medical % | 85 · 55 · 71 | ~80 · 50 · 70 |
| Day-3 prospects: football · character · medical % | 37 · 7 · 51 | ~40 · 15 · 50 |
| Strong notes found at 75 %+ · wrong notes | 89 % · 3.4 % | ~90 % · ~3 % |
| Interviews · visits used (most by one team) | 45 · 30 | caps 45 · 30 |
| Own year-4+ veterans (a season+ with you) exact by week 4 · by season end | 87 % · 92 % | 60–90 · ~100 |
| Years 2–3 ever exact at season end | 0 % | never |
| Half-width at season end: rookies · year 2 · year 3 | ±4.9 · ±2.0 · ±1.0 | ±3–8 · ±2–3 · ±1–2 |
| Belief error at camp for players who changed 3+ | 3.1 points | 2+ (regression hidden) |
| Narrowest own potential band | 4 | never exact (4+) |
| Practice reports: weak minus strong reader band · grade error | 0.9 · 1.7 | clear gap |

**20 seasons** (`docs/reports/franchise/soak-20-seasons.md`): 0 FAIL, 26 watch of 130, 7,305 days with no violation. The fog
checks hold: coverage 50 · 101 · 151 · 82, round-1 prospects 85 · 55 · 71 %, notes 89 % found and 3.3 % wrong, veterans 91 % exact by
week 4 (just over 90) and 92 % by season end, the regression error 3.1. League mean overall 68.7–69.9 across the 20 seasons, flat over
the last ten. Watch items that differ from the 10-season run: cap use at week 1 66 % (70 % in the 20-season run before tonight), early
cliffs 15 per 10 seasons (11), bloomers from nowhere 17.5 (14).

## Inferences to look at (most important first)
1. **F46 — The AI discounts what it hasn't seen.** Reading other teams' players through the fog made the AI chase
   over-read players (waiver claims went from 131 to 847 a season and trades from 90 to 139: the winner's curse). A
   team's value now subtracts 0.8 × its uncertainty about a player; its own players aren't discounted. Claims are now
   ~230 and trades back to ~93. The number is `policy.json uncertaintyPenalty`.
2. **F23 / F54 — Scouting budget.** To reach #36's coverage rows I added four college scouts and a second pro scout
   per team (six college scouts plus the director, two pro scouts; #36 assumed about 8, 00 says 3 + 3). I also raised
   the gain per look from 4 to 5 + 0.35 × Organisation, while players a week stay at #36's 2 + Organisation ÷ 4.
3. **F50 — No league-year fall on the coming class.** The −25 % fall at the new league year is applied to pros only.
   Applied to prospects, it wiped out a winter's scouting a month before their draft.
4. **F26 / F51 / F52 — The AI's scouting plan.** It works from its own board:
   - the top 50 get Full workup toward 78 %;
   - the next 120 get Tape toward 55 %;
   - the next 140 get Tape toward 30 %;
   - each scout's weekly slots mix 2 : 2 : 1;
   - one week in three goes on a sweep;
   - interviews go to the top 45 combine invitees on its board, and visits to its top 90 with thin character first.
5. **F48 — #25's exactness targets are measured on players with a full season with you.** A veteran signed this year
   opens from your scouts' band + 2 and, like #25's own free-agent scenario, usually isn't exact by season end. Roster
   churn means that is a large share of each roster.
6. **F2 — Who calls the plays.** By default the coordinators call. The head coach takes a side when his Play-calling
   beats that coordinator's by 3+ (one side at most).
7. **F1 / F5 — Thin coaching staff.** Teams still have only two position coaches and no QC coaches, so some
   position-group duties, film and the scout team go uncovered. Nothing reads the group duties yet (#13).
8. **F41 — Letters on 1–20 scales.** A 10 is C+, a 13.5 is B+ and 18 is A+. Scout grades now show as letters.
9. **F35 / F47 — How beliefs are made.** Own players are read at their band's centre. Everyone else is the truth plus
   the scouting report's error: by the football %, the director's judging and the band widths, fixed for a league year.
10. **F17, F18, F21 — Own players' week.** Offseason programme weeks count 0.5 for everyone not hurt (attendance isn't
    read). Own %s rise +8 / +6 a camp week and +3 / +2 a season week. The shrink is 0.17 a week.

## Watch items that moved (not fog checks)
- **Early cliffs** (an 80+ player finished by 27): 19 per 10 seasons, up from 11, against a target of 3–5. The
  likely cause is AI teams now reading their own players through the band and other teams' players through the fog.
- **Mean overall change** is −0.18 a season (−0.11 at the start of the night).
- **Cap use at week 1** is 84 % (70 % at the start of the night) against 88–99.
- **Top contracts within 20 % of share** are at 53 %.
- **Holdouts** are 6.4 a year (target 2–6).
- Unchanged from before tonight:
  - stars by position;
  - 90+ players (9.6);
  - the 95+ ratings on modest players;
  - bloomers from nowhere;
  - RB and WR wear.

## Questions for Rob
1. **Scouting staff size.** Six college scouts plus the director and two pro scouts per team (F23): keep that, or
   hold 00's 3 + 3 and lower #36's coverage targets?
2. **The AI's uncertainty discount (F46).** Keep it as a general AI behaviour, or make it a GM-philosophy trait
   (bold GMs discount less)?
3. **Interleaving tiers (F52).** Should a user's Auto-assign standing orders follow the same 2 : 2 : 1 mix? Today
   Auto-assign only picks a scout for a job you make.
4. **The head-coach play-calling rule (F2).** Is a margin of 3 right, and should the user decide it per side in the
   staff chart?
5. **Likelihood words (F45).** Which screens should show risk of leaving, reaching the market and will-he-declare
   first? Nothing exports them yet.

## Not built (as the brief or the sources say)
- **Staff who worked with him** (+15 / +25 character): staff have no career history yet (#13).
- **TV** is the starter floor rising 50 → 75, not a separate gain.
- **The sim adapter** that copies the coaching record into `CoachingContext` is the sim session's
  (`sim-integration-notes.md` §3.7, "Management side built").
- **The full Scouting UI** (filters, reordering queues): the data and logic are built and the viewer shows them
  read-only.

## Answers built (2026-11-20, evening)
Rob answered the five questions (`fog-scouting-answers.md` on main, 9d966a5); every answer is built on this branch. The
choices behind each are F58–F68 in `fog-scouting-inferences.md`.

**Checks, 10 seasons (`docs/reports`):** 0 FAIL, 21 watch items out of 139 checks, no roster or cap violation on 3,653
days. 236 of 236 management tests pass; the contract check passes 44,822 checks and the viewer check passes all 86.
**20 seasons** (`soak-20-seasons.md`): 0 FAIL, 22 watch, no violation; every fog and answers check holds.

### What was built
| Answer | What you can see |
|---|---|
| 1 Scouts by budget | A team carries up to 6 college + 2 pro scouts plus the director. Its scouting budget against the league's mean sets how many are funded: all of them at 90 % of the mean or more, 3 + 1 at 70 % or less. Unfunded posts do no scouting. The Scouting tab says how many are funded. #36's coverage targets are kept and still hit |
| 2 Risk quantile | The flat discount is gone. Each AI team reads another team's player at a quantile of its band, set by its GM's aggressive ↔ cautious scale; its own players are read exactly. New soak check: claims, trades and misses by GM type (below) |
| 3 Standing plan | The director runs a standing scouting plan: tiers down the board with an aim %, a focus and their slots in the 2 : 2 : 1 mix, plus sweeps. AI teams run the default. You can edit the tiers and the plan (`set_scout_plan`) or switch it off. Auto-assign fills the queues from it, and jobs you make go ahead of it. The plan shows on the Scouting tab |
| 4 Calling plays | One duty per side, any coach on staff. Your pick sticks (`user_set_duty`; the AI layout leaves it). An AI staff gives each side to its best caller, less 2 for a coach not of that side. The head coach takes a side only when 3+ better than that caller. The game-day record stretches the actual caller |
| 5 Likelihood words | Risk of leaving (your players), chance of reaching the market (other teams' players) and will he declare (underclassmen before the declare date). Each is a ladder E word plus the meter, in the export. The viewer has no franchise player page or contract screen yet, so the **Free agency tab** shows your expiring players' risk of leaving, with the word at 80 / 90 / 100 / 110 % of his ask (the contract screen's word), and the league's expiring players' chance of reaching the market. The **Scouting tab's** class list adds will-he-declare |

### The uncertainty split by GM type (Rob's soak check, 10 seasons)
Quantiles tuned to **cautious 10th · balanced 15th · aggressive 22nd** percentile. The start guess (25 / 32 / 40) gave 609
claims a season; 15 / 21 / 28 gave 354.

| | Result | Target |
|---|---|---|
| Waiver claims a season | 244 (20 seasons: 273) | ~230 |
| Trades a season (every kind, picks too) | 91 (20 seasons: 88) | ~90 |
| Claimed or traded-for players worse than the acquiring team's read | 50 % | — |

| GM fifth (team-seasons) | Claims a team-season | Players traded for a team-season | Worse than the read | Read minus truth |
|---|---|---|---|---|
| Cautious (68) | 4.6 | 1.8 | 43 % | −0.9 |
| Middle (92) | 8.2 | 2.9 | 48 % | −0.1 |
| Aggressive (64) | 9.2 | 4.0 | 53 % | +0.5 |

Aggressive GMs take about twice the fliers and miss 10 points more often; cautious GMs' acquisitions turn out a little
*better* than they read them. 20 seasons: the same order (claims 5.5 · 8.4 · 10.8; worse 49 · 50 · 56 %).

### Do the likelihood words come true? (week-9 predictions against what happened, 10 seasons)
| | Chance shown minus what happened | "Likely" or more come true, minus "Unlikely" or less |
|---|---|---|
| Reaching the market | −2.6 points | 80 points |
| Declaring | +2.1 points | 51 points |

### The watch items
- **Early cliffs: 5 per 10 seasons (target 3–5; was 19). Fixed.** Every case was a healthy starter (80+, no injury,
  no decline) retiring at his peak at 24–27: the retirement table let young stars walk away 1–5 % a year. An 80+ player
  aged 27 or under now retires ×0.15 as often (F66). 20 seasons: 4.5.
- **Cap use at week 1: 90.7 % (target 88–99; was 84). Fixed for 10 seasons.** Teams spend about 96 % of the *base*
  cap. The shortfall was rollover: unspent room carries over every year and compounds, and the check measures against
  base + rollover. The real league sits around 93–97 % of the adjusted cap, so 84 % wasn't realistic (F67). Front-loading
  now runs again after the cut-down and spends all the excess above a 5 % cushion, and teams with lots of room bid up to
  12 % more in free agency.
  - **Still drifting over 20 seasons: 95 % in year 1, 74 % by year 20 (mean of the last five 78 %; was 66).** A few teams
    (one with $2.5B of rollover) have rosters of cheap rookie deals and no free-agent needs, so they have nothing to
    front-load and nothing to buy.
  - **Built since (see "The cap check" below):** the floor fixes, budgets against the cap plus carryover, and early
    extensions. 20 seasons now 82 %; the rest needs market prices to follow the money (F72).
- **Found on the way (F68):** the cap-room routine could release players below a group's minimum. One test team cut
  three defensive tackles in March and had an empty DT2 at week 1. Releases now respect the minimums, and a daily step
  refills a group below its minimum.

### The cap check (Rob's question: does rollover really carry forever?)
- **The real rule:** unused room carries over with no limit and no expiry; every team elects it (2020 CBA Art. 13
  §6(b)(v)). The 3-year rule is the **cash floor**: each team pays its players 90 % of the cap in cash over 2021–23,
  2024–26 and 2027–30, and the league as a whole 95 % (Art. 12 §9). The sim's rollover was right (F69).
- **Two floor bugs fixed (F69):** the blocks stopped at 2031 (the data's "then 4-year blocks" was never coded, so a
  20-season run stopped checking the floor in year 5); and the 95 % league floor was read but never applied. Blocks now
  repeat every 4 years and the league floor is settled (a shortfall split among the teams that sat under the line).
- **The AI budgets against the cap plus its carryover (F70):** re-signing and extensions checked next season against the
  *base* cap, so a team sitting on rollover let good players walk "for cap reasons" and rolled the room over again.
- **Room-rich teams extend early and front-load (F71):** at camp, a team with 12 %+ of the cap in room extends up to 4
  young or soon-expiring players (70+, 28 or under) and moves the new money into this season.
- **Results:** 10 seasons 94.3 % cap use (was 90.7); 20 seasons 82.3 % (was 78; 95 % through year 10, then a drift).
  Trades over 10 seasons fell to 71 a year (teams keep more of their own players; watch); 88.6 over 20 seasons (ok).
- **Why 20 seasons still drifts (not built, F72):** market prices are a share of the *base* cap, so a full roster at
  market prices costs about one base cap. The league as a whole can't spend more than that, so league-wide rollover only
  grows (every team's shortfall stays in the pool for good), and front-loading only moves money between years. In the real
  league prices rise with the money teams have to spend, which keeps total carryover small (about $200M across the
  league). The fix is to let the market price against the money available (base cap plus the league's mean carryover).
  It moves every salary, so it belongs with #9's free-agent market work (AV4: the moving ask and the AI's FA budget).

### Still open
- No franchise player page or contract screen in the viewer: the words live in the export and on the Free agency and
  Scouting tabs until those screens exist.
- The verbal-agreement word and rumour reliability come later with their screens (as the answers say).
- Scouts: an unfunded post stays on the staff list. Hiring and letting scouts go is #13's.
