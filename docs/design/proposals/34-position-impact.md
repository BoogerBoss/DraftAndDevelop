# #34 How much each position matters on the field — proposal

_Status: **approved by Rob 2026-11-20** with every recommendation, after the sim's first run (values from the full
engine only; the fix pass QB → separation → back → line; management reads the table only once the watch items pass).
Added after the implementation order (see its note); feeds Group 6 (#9) and #2's draft shifts._

## What exists today
- **Overall is quality within a position.** Each role's overall is its own weighted mix of ratings (positions.json
  role weights; 00 §3–4), so a 90 guard and a 90 tackle are each "very good at their job". Nothing says what that is
  worth in games. Agreed in the position review (2026-11-19; docs/research/position-tiers.md): positional value
  belongs in pay, trades and the draft, never in how many players at a position are rated highly.
- **Positional value today is borrowed from the real market, not measured in our sim:**
  - market.json position shares (MG24 market fix: QB 0.21 · Edge 0.16 · WR 0.14 · DL 0.125 · CB 0.11 · tackles 0.10
    · guards/centre 0.083 · S 0.084 · RB 0.075 · LB 0.07 · TE 0.063 · K 0.023 · P 0.014);
  - positions.json `draftValueShift` and `roleDraftShift` (QB +3, RB −2, FB −8, slot WR −2, …);
  - #9 §2's `pos` factor reads the market shares (proposal #9, with value over replacement added 2026-11-19).
- **The sim plays full games.** docs/tuning-game.txt runs 400 games between even teams (every rating 75) and
  checks league averages (points, plays, sacks, conversions, penalties). There is no test of what one position's
  rating does to results.
- **Fast mode** (HANDOFF decision 25; sim 5bb6af3, rulebook §29) is built as a coarse step only (dice-only line play
  deferred, backlog #46). It matches league averages but may understate a great offensive line, so **position values
  come from the full engine only** (Rob 2026-11-20).
- **Real positional value** (research, position-tiers/real-league.md): a grading site's wins above replacement for the
  top 32 at each position (2020) ranks QB far first (53), then CB (27), S (25), WR (21), LB (10), Edge (7.5), OT (6),
  TE (5), G (5), interior DL (4), RB (3), C (2.5). Real pay ranks QB, Edge, WR, DL, CB, OT highest. The two disagree
  on Edge and the lines (grading models are known to undervalue pass rush), so neither is a target on its own.

## Principles
1. **Measure, don't assume.** What a position is worth comes from our sim's results, checked against real football.
2. **Fix the sim, never the overall.** If a 99 guard matters as much as a 99 quarterback, the sim's use of guards
   is wrong; the guard's overall stays a measure of how good a guard he is.
3. **Real football is a reference, not a target.** The order of positions should broadly match (QB first by far,
   RB and C near the bottom, tackles above guards); exact sizes are ours to tune.
4. **One number feeds everything.** The measured value per position (and role) drives #9's position factor, the
   market's position shares and #2's draft shifts, so the AI, pay and the draft agree with what wins games.
5. **No hidden adjustment** (HANDOFF decision 19): the test changes ratings, never outcomes.

## The design

### 1. The test: one slot up, everything else even
- Two teams with every rating 75 (the existing even-team setup). In the test team, **one depth-chart slot** is raised
  to a target overall (the role's rating mix scaled so the role overall lands on it): 90 and 99.
- Run the same games twice, with and without the change, on the **same seeds** (the sim is deterministic, HANDOFF
  4.3), so the difference is the slot, not luck. Placeholder: 2,000 games per cell; the report shows the margin of
  error and doubles the games for any cell whose error is larger than its effect.
- Measures per cell: **points per game margin** (the headline), win % against the even team, points per drive,
  and the slot's own stats (sacks allowed, pressure rate, yards per carry, completion rate on targets, missed
  tackles) so the cause is visible.
- **Down as well as up:** the same slot at 60, so weak links show (one bad tackle may cost more than one great
  tackle gains).

### 2. Which slots
| Side | Slots |
|---|---|
| Offence | QB · HB · FB · WR boundary, WR slot · TE inline, TE flex · LT · LG · C · RG · RT |
| Defence | Edge (both sides) · DT / nose · off-ball LB (MIKE, WILL) · CB outside, nickel · S deep, box |
| Special teams | K · P · LS · returner |

Roles follow #26's decision (per position or per role); the table uses today's roles. Left and right are tested
separately because the sim may treat the blind side differently (the real game says it should only through who
rushes there).

### 3. Pairs and schemes (second pass)
- **Pairs:** QB with WR1, QB with LT, Edge pair, CB with S, to see whether stars multiply each other or overlap.
- **Schemes:** repeat the headline cells under a run-first and a pass-first game plan and against man and zone, since
  a slot's value depends on how it is used (04 scheme fit). A position whose value swings wildly by scheme is
  realistic; one that is worthless in every scheme is a bug.

### 4. What we compare against
| Check | Reference | Watch if |
|---|---|---|
| QB has the largest effect | Real WAR and pay | Any other slot within half of the QB's effect |
| Tackles above guards and centre | Real pay and play | A 99 guard worth more than a 99 tackle |
| RB: small in the middle, big at the top (Rob 2026-11-21) | Real WAR (low for most backs), elite outliers | A 99 back near or above the QB, an average back far from replacement, or a 99 back worth little. Back versus WR is decided by the data. |
| Pass rush and coverage matter | Real pay (Edge) and WAR (CB, S) | Edge or CB below interior DL and LB |
| Kickers and punters | Small per game, real in close games | A 99 kicker worth more than a starting OL slot |
| Fast mode matches | The full engine | Fast mode's position values differ by more than the error |

All bands are placeholders, and they are **watch items, not guardrails**: a cell outside them is looked at, then the
sim is changed only if the behaviour is wrong.

**The back (Rob 2026-11-21):** the step-3 fix shrank every carrier's ratings in the tackle model, which also flattened
returners (punt returns 7.8 yards against 10.2, no kick-return touchdowns). Instead: carriers' elusiveness and power
are restored in full; gang tackling and pursuit keep an average back's yards close to what the blocking gives him,
while a 99 back beats both and makes big plays; carries follow the depth chart and stamina (a bell cow is allowed;
more carries mean more wear and injury risk, #32); defences add a man in the box against a strong run game. Targets:
an elite back about +0.5 yards a carry over expected (sourced), punt returns about 10 yards, a few kick-return
touchdowns a season.

### 5. Turning results into the position values
- **Value per rating point, per slot:** the margin per game from 75 → 90 and 75 → 99, divided by the points raised
  (the curve need not be straight; a 99 may be worth much more than a 90, which #9's convex value curve already
  assumes).
- **Position values file:** one table (data) of value per slot, normalised so QB = 1. Read by:
  - #9 §2 `pos` (replacing the market shares as the source, with value over replacement on top);
  - market.json's position shares (the top contract per position follows value; the soak's "top contract within
    20 % of its share" watch item then checks the market against it);
  - #2's `draftValueShift` and `roleDraftShift` (draft position shifts become measured, not hand-set).
- **AI GM positional values** (03 B9) stay as a small per-GM shift on top, so AI GMs still differ.
- Re-run whenever the sim changes a position's behaviour (a sim tuning pass ends with this report).

### 6. First run and the fix pass (sim session 2026-11-20; docs/reports/position-impact.md)
A draft run on the full engine, with the defensive packages in: 26 slots at 60 / 90 / 99, 3,000 paired games a cell,
237,000 games. Value a rating point (QB = 1): left / right end 1.37 / 1.12 · QB 1.00 · back 0.82 · DTs 0.47–0.48 ·
right guard 0.44 · nickel 0.37 · WR1 0.35 · Mike 0.26 · tackles 0.24 / 0.28 · centre 0.19 · K / P 0.19 / 0.10 ·
outside corners 0.08 / 0.17 · TE blocking and FB about 0.05. **The order is wrong:** ends above the QB, the back
nearly level with him, corners near zero, a 99 tackle barely better than a 75 (though a 60 tackle costs a lot).

**The fix pass (Rob 2026-11-20), in order, rerunning the full-engine grid after each:**
1. **QB:** accuracy, decision-making and pocket ratings must move completions, interceptions and sacks more.
2. **Separation:** route running, release, coverage technique and ball skills must move separation and contested
   catches (receivers and corners).
3. **The back:** soften the elusiveness curve on broken tackles; give tacklers' ratings more weight.
4. **The line:** let elite blockers keep winning more at the top (the blocking result saturates), which should also
   bring the ends down.
League averages stay in range throughout; the QB and receiver fixes should lift scoring back toward 21–24 (the
packages left it at 20.8). Each fix changes how the sim uses the position, never an overall.

**Management keeps today's values** (market shares, draft shifts, #9's `pos`) until the watch items in §4 pass; only
then does it read `data/players/position-values.json`.

## What you see
- **Nothing new on screen.** The values work through the AI, the market and the draft. Rob and the sim session see a
  developer report, `docs/reports/position-impact.md`: the slot table (margin at 60 / 90 / 99 with error), the slot
  stats, the comparison with the references, and the derived value table.
- Optional later: the analytics department (#14) could show a team's "where a better player would help most"
  from the same table. _Not proposed now._

## AI teams
- Use the measured values through #9 (trades, free agency, extensions) and #2 (draft). Same values for every AI team;
  GMs differ only by their positional-value shift.

## Interactions
- **#9 AI valuation:** `pos` comes from here; value over replacement stays on top.
- **#2 draft classes:** position shifts come from here; the elite share and spread (#2 §9b) do not (those are about
  how many good players exist, not what they are worth).
- **#20 soak:** the "top contract by position" item reads the new shares; star shares per position stay its own
  check.
- **#26 proficiency per position or role:** decides which roles are tested.
- **#14 analytics:** could reuse the table later.
- **Sim session:** owns the harness and any behaviour fixes; this proposal only defines the test and how results are used.
- **Real-world research:** docs/research/position-tiers.md and position-tiers/real-league.md.

## Soak checks
Not a soak item: a separate developer test. The franchise soak (#20) gains one check after it lands: the top contract
per position tracks the measured value (the existing 80–100 % watch item, read against the new shares).

## Build notes
- **Sim (sim session):** a harness beside the even-team game test: `--impact` runs the slot grid of §2 at 60 / 90 /
  99 on paired seeds, in full and fast mode, and writes `docs/reports/position-impact.md` plus a JSON table. Needs a
  way to set one slot's ratings so its role overall hits a target (role weights from positions.json).
- **Data:** `data/players/position-values.json` (value per slot, QB = 1, with the run date and sim version).
- **Mgmt:** #9's `pos`, market.json shares and draft shifts read it; until it exists they keep today's values.
- Cost: the first full-engine run took 237,000 games (26 slots × 3 levels × 3,000 paired games); fast mode is not
  used for values (§6).

## Questions for Rob
**All answered 2026-11-20: approved with every recommendation;** Q6 replaced by the fix pass (§6); Q8 added.
1. **Headline measure:** points per game margin against an even team, with win % and the slot's own stats beside it?
   _Recommend yes; points move smoothly where win % is noisy._
2. **Levels:** test each slot at 60, 90 and 99 from an even 75? _Recommend yes; 60 shows weak links._
3. **Fix rule:** if a position matters too much or too little, change how the sim uses it, never its overall?
   _Recommend yes (agreed in principle 2026-11-19)._
4. **One value table** drives #9, the market's position shares and the draft shifts? _Recommend yes, so what wins
   games, what costs money and what goes early in the draft agree._
5. **References:** real wins-above-replacement and real pay as two references, neither a target, judged on order
   (QB first, tackles above guards, RB and C low) rather than exact sizes? _Recommend yes._
6. **When:** run the headline cells now (the sim already plays full even-team games), and the full grid after the
   line-play and coverage tuning settles? **Done:** the headline run is complete; next is the fix pass (§6), full engine only.
7. **Kickers:** include K, P, LS and returner in the grid, measured mostly in close games? _Recommend yes; their pay
   should follow the same table._
8. **When management reads it:** only once the fix pass gets §4's watch items in order; until then today's values
   stay. **Yes (Rob 2026-11-20).**
