# #114 AI roster cuts check — proposal

_Status: **approved 2026-11-30** (Rob: all six; Q4 coach dependent). Group 13b (from #109). Every number is a placeholder to tune.
Step 0 research: `docs/research/ai-roster-cuts.md`. Same approach as #109: measure first, then make every AI cut,
stash and claim read as sensible to a fan._

## What exists today
- **The cut-down** (`franchise.cpp` `ai_cutdown`): each team first moves players to the camp lists and IR (#82),
  then cuts its **lowest-value** player until it's at 53, never taking a group below its minimum
  (policy.json: QB 2, RB 3, FB 1, WR 5, TE 3, OL 8, DL 5, Edge 3, LB 4, CB 5, S 4, specialists 1 each).
- **Value** is the #9 value: his projection over the GM's horizon, less what cutting him would save against the cap
  (ruthless GMs cut sooner, win-now GMs pay for veterans), plus a **rookie keep** bonus in his first season only by
  round (14, 11, 9, 7, 6, 5, 4; undrafted 3).
- **Stashing** (#58): the best few cuts a team hopes will clear waivers; **waiver claims** in waiver order when a
  player beats the team's worst by a margin, with a matching cut; **practice squads** filled in waiver order from
  free agents by growth, own cuts +2; protections weekly; **elevations** when a group is short; IR at 4+ games out;
  futures deals at season end.

**Problems found:**
1. **Minimums only, no maximums.** Nothing stops 4 QBs, 12 offensive linemen or 3 kickers if their values are
   highest; nothing pulls a roster toward a real shape.
2. **Rookie protection ends after year one.** Real teams protect a recent high pick for two or three years (the
   sunk-cost effect is measured); a second-year third-rounder can be cut like anyone today.
3. **Special teams count for nothing** at the bottom of the roster. Real teams settle the last 4–6 spots on special
   teams.
4. **No cut-down trades:** a surplus player above replacement is cut, never traded for a late pick.
5. **No veteran timing:** nothing about cutting expensive veterans before week 1 (when their pay locks in) and
   re-signing some after.
6. **Nothing measures the result:** no report of roster shapes, picks cut by round, undrafted players kept, claims
   per team or in-season churn against real numbers.

## The design
1. **Measure first: a cuts report** in the soak (and the cut-down screen's history), against the research:
   - roster shape per group (league averages and each team's), e.g. QB about 2.4 (no team with 1, about 1 a year with
     4), OL about 9, WR about 6, offence and defence about 25 and 25;
   - **draft picks cut at final cuts by round** (rounds 1–4 almost never, round 6 about 15 %, round 7 about 25 %;
     about 15–25 a year, more than half the teams cutting none);
   - **undrafted rookies on the 53** (about 1.5–2 a team);
   - claims at the cut-down (about 25–35, most by the teams at the top of the order), stashes lost, practice squads
     filled with own cuts (about 70–85 %);
   - in season: elevations, players used (about 60–75 a team), IR placements, roster kept into next year (~70 %);
   - an **"odd moves" list** with each team's reason: a recent round 1–3 pick cut, a fourth QB, a group at its
     minimum, a missing specialist.
2. **Position budgets, by odds:** each group gets a usual range on the 53 (QB 2–3, RB 3–4, WR 5–7, TE and FB 3–4,
   OL 8–10, DL 4–7, Edge 3–6, LB 3–6, CB 5–7, S 3–5; one each of K, P and LS). Below the range a cut costs more;
   above it, the extra player's value drops a little. Not walls: a team with four good QBs can keep them, rarely.
   The head coach's schemes move a team's ranges a little (a 3-4 keeps more Edge, a wide zone team more OL).
3. **Recent picks protected, fading:** the rookie keep bonus lasts into years 2 and 3 for rounds 1–3 (about half,
   then a quarter), so a recent high pick who has struggled gets time, and a few a year are still cut (about 3–6
   league-wide, the research's rate). Rounds 4–7 as today.
4. **Special teams for the last spots:** among players near the cut line (within a few value points), his special
   teams role grade (gunner, coverage, returner, #48's units) breaks the tie. The bottom of rosters leans to
   linebackers and defensive backs, as real ones do.
   **Coach dependent** (Rob Q4): how much the tiebreak counts depends on the staff. A team whose special teams
   coordinator has strong Influence (his say in the building, #13), or whose head coach came up through special
   teams (his career history, #16), leans on special teams more for the last spots; a weak voice, less. No new
   rating or tendency.
5. **Trade before cutting:** a player above replacement at a group over its range is offered for a late pick or a
   swap before he's cut (#40's trade engine, cut-down day only). About 5–15 such trades a year.
6. **Veteran timing:** expensive veterans the team won't keep are cut before week 1 (their pay locks in after,
   per the rules' termination pay); a few useful ones are re-signed after week 1 or into injury-return spots
   (the day-after shuffle).
7. **Stash and claim as built, tuned:** stash only when the claim risk is low (young, drafted defensive backs and
   linebackers are claimed most); the top of the waiver order claims most (about 3–6 each), contenders 0–1. The
   practice squad fills mostly from own cuts, with the veteran slots for emergency depth (QB, OL, specialists).
8. **Reasons shown:** every AI cut, stash, claim and cut-down trade carries a reason ("special teams", "cap
   savings", "kept the pick another year", "lost on waivers") in the transactions list and the news, so an odd
   move reads as deliberate.

## AI teams
This is the AI. Your own cut-down screen (built) shows the same budgets, protections and reasons as advice from
your staff; you decide.

## Soak checks
The cuts report's targets (point 1) over 3 seeds × 20 seasons, plus: no team at the cut-down with 1 QB or 2 kickers
(unless one's hurt); #21's draft hit rates unchanged; the odd-moves list short and every entry explained.

## Interactions
#109 AI draft logic (the same budgets read by need) · #9 value · #58 stashing and poaching · #81 in-season churn ·
#82 camp lists and IR · #40 trades · #48 special-teams units · #44 GM philosophy (ruthless, win now) · #45 contract
rules (termination pay) · #115 the wider AI sense audit.

## Not in scope
The rules themselves (roster sizes, practice squad rules, waivers: built to the rules files). Your own cuts.

## Rob's answers (2026-11-30)
- **Q1, Q3, Q5, Q6** yes.
- **Q4** yes, coach dependent (point 4).
- **Q2** yes after the explanation: the usual ranges by odds.

## Questions for Rob
- **Q1.** Start with the cuts report (roster shapes, picks cut by round, undrafted kept, claims, churn, odd moves)
  and tune to the research? _Recommend yes._
- **Q2.** Position budgets as usual ranges by odds (not walls), moved a little by scheme? _Recommend yes._
- **Q3.** Rookie protection for rounds 1–3 fading through years 2 and 3? _Recommend yes._
- **Q4.** Special teams grade breaks ties for the last spots? _Recommend yes._
- **Q5.** Cut-down trades for surplus players, and veteran cut timing around week 1? _Recommend yes._
- **Q6.** A reason on every AI cut, stash, claim and trade? _Recommend yes._
