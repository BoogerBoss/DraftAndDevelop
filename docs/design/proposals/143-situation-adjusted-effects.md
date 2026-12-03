# #143 Situation-adjusted effects — proposal

_Status: **approved 2026-12-03** (Rob: Q1–Q8 yes). From #141 (Rob 2026-12-03): separate each tactic's own effect from when it gets
called. Research and data work (this session); the checks run in the sim's season soak (the 3d session). Research:
`research_notes/Public charting rates/notes.md` (section #143), script `situational.py`. Every number is a band to
tune against, not a dial._

## What was done
- Same open data as #141 (FTN Data via nflverse, CC-BY-SA 4.0; nflverse play-by-play, CC-BY 4.0), regular season
  2022–2026, no new download.
- **Method:** each play is put in a situation cell (down, distance, field zone, win probability, last two minutes of
  the half). Inside each cell the tactic is compared with the same cell without it; the cell differences are averaged,
  weighted by where the tactic is actually used. A second pass uses down, distance and the **team-season** instead,
  to strip out team quality. Error bars on every effect. Standard library only.
- **Still not causal:** callers also choose by the defence's look and the matchup, which no cell holds. The adjusted
  numbers are closer to the tactic's own effect, not proof of it.

## What changed from #141's raw splits
| Effect | #141 raw | Adjusted (situation / team-season) | Change |
|---|---|---|---|
| **Play-action** (dropbacks) | +0.096 vs +0.010 expected points; fewer sacks | **+0.04 to +0.05**; about +1 yard; success about even; sacks **+0.7 to +1.2 points** | edge **halves**; sacks go **up**, not down (longer to throw); gains come from bigger plays |
| **Motion** | small passing edge (+0.02) | **about 0** on passes and runs (±0.02) | **no flat edge** at all |
| **Box count** (runs) | 0.4–0.6 yards less per extra defender | 7th defender **−0.28** yards; 8+ **−0.55** vs 6; 5 vs 6 **+0.37** | about **0.3 yards a defender**, a little more at 8+ |
| **Blitzers** | sacks 5.9 / 7.8 / 9.8 % | each blitzer about **+1.5 to +2 sack points**; offence about −0.02 to −0.03 a blitzer; 3+ too thin | shape holds, a bit smaller |
| **Rushers** 5 / 6 vs 4 | | sacks **+1.7 / +3.3 points** | as blitzers |
| **Screens** | −0.044 vs +0.035 | **−0.07 to −0.09**; sacks −6.6, picks −1.4 points | holds |
| **Second read vs first** | +0.110 vs +0.235 | **−0.12**; picks **+0.6 points** | holds |
| **Checkdown vs first read** | | **−0.26**; 3 yards shorter; picks −2.2 points | holds |
| No huddle, empty backfield, RPO runs | | about 0 (inside the error) | nothing to check |

## The design
1. **The adjusted shapes replace the raw ones** (Q1) as #141's soak-check targets. The situation set is the main
   number; the team-season set is the cross-check. An effect whose two sets disagree, or whose error bar crosses
   zero, is checked for **direction only** (blitzers 3+, rushers 7+, box 5 vs 6).
2. **Play-action** (Q2): the sim's play-action edge should land near **+0.04 to +0.05** expected points a dropback,
   coming from **longer completions**, with **slightly more sacks** than a straight dropback, not fewer. #131
   (play-action looks) and #136 (protection) produce it; no bonus is added.
3. **Motion has no flat edge** (Q3): on average across the league, motion should be worth **about nothing** on its
   own (inside ±0.02). Its value should show only where #130's reads give it: against a defence that misreads or
   reveals its coverage. The soak check is "league average about 0; a positive edge against defences with poor
   pre-snap discipline".
4. **Box count** (Q4): yards a carry about **0.3 lower for the 7th defender and 0.55 lower for 8+** against a 6-man
   box, success 2.5 and 5–6 points lower. Replaces #141's "0.4–0.6 per defender". #135 (fits) produces it.
5. **Pressure** (Q5): each blitzer adds about **1.5–2 sack points** and costs the offence about **0.02–0.03**
   expected points; 5 and 6 rushers likewise against 4. #136 (protection) and #139 (defensive playbooks) produce it.
6. **Screens and reads hold** (Q6): screens below average and very safe; second reads about 0.12 behind first reads
   with more picks; checkdowns safest and shortest. #89 (QB reads) and #138 (screens) produce them.
7. **Repeatable** (Q7): `situational.py` is re-run with #141's scripts each real season (your OK per download), and
   the bands updated if the league moves.

## Soak checks
_All bands are gathered in 20-soak-register.md, "League calibration card" (2026-12-03)._
- Play-action +0.04 to +0.05 expected points, about +1 yard, sacks slightly up.
- Motion's league-average edge inside ±0.02; positive only against poor pre-snap discipline.
- Runs: −0.3 yards for the 7th box defender, about −0.55 for 8+.
- Each blitzer +1.5 to +2 sack points, offence −0.02 to −0.03.
- Screens −0.07 to −0.09 with almost no sacks; second read about −0.12 against the first, picks up.
- The sim's effects measured the **same way** (cells by situation), so the comparison is like for like.

## Interactions
#141 public data (replaces its raw shapes) · #131 play-action looks · #136 protection · #130 pre-snap reads ·
#135 fits · #139 defensive playbooks · #138 plays as data · #89 QB reads · #20 soak register · #123 eras.

## Backlog suggestions
- **#147 AI play-calling tendencies from the data:** how often teams call play-action, screens, blitzes and heavy
  boxes by down, distance and score, as targets for the AI coordinators' calling (#97), so AI teams call tactics
  when real teams do.

## Questions for Rob
- **Q1.** The adjusted shapes replace #141's raw ones as soak targets; thin or disagreeing effects checked for
  direction only? _Recommend yes._
- **Q2.** Play-action's target +0.04 to +0.05 with longer completions and slightly more sacks, produced by #131 and
  #136, no bonus? _Recommend yes._
- **Q3.** Motion has no flat edge; its value only through #130's reads against poor pre-snap discipline?
  _Recommend yes._
- **Q4.** Box count about −0.3 yards for the 7th defender and −0.55 for 8+, replacing 0.4–0.6 per defender?
  _Recommend yes._
- **Q5.** Each blitzer +1.5 to +2 sack points and −0.02 to −0.03 for the offence? _Recommend yes._
- **Q6.** Screens and reads keep #141's shapes, now adjusted? _Recommend yes._
- **Q7.** `situational.py` re-run each real season with #141's scripts? _Recommend yes._
- **Q8.** Add #147 (AI play-calling tendencies from the data) to the backlog? _Recommend yes._

## Rob's answers (2026-12-03)
- **Q1–Q8** yes (Q5–Q7 after an explanation). Backlog: #147 AI play-calling tendencies from the data.
