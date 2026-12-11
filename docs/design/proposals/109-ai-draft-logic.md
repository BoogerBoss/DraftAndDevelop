# #109 AI draft logic and mock drafts — proposal

_Status: **approved 2026-11-30** (Rob: Q1–Q8 yes, Q4 and Q6 revised). Group 10b, beside #38 (draft board and draft day). Widened by Rob
2026-11-30 from "how the mocks pick" to "look at the drafting logic as a whole so teams actually draft logical
players". Every number is a placeholder to tune. Step 0 research: `docs/research/ai-draft-logic.md`._

## What exists today
Each AI team picks the prospect with the best score on **its own fogged board** (built from its scouts, #36):

> score = board value (0.6 × overall + 0.4 × potential, + the position's draft shift, + the best role's shift)
> + the GM's position slider (±2) + **need** + **scarcity** − character cost − small-school cost
> (`draft.cpp` `ai_score`, `gm_philosophy.cpp` A3)

- **Position shifts** (positions.json): QB +3, Edge +1, OL/DL/WR/CB 0, TE/LB/S −1, RB −2, FB −8, K/P −14. The same
  shift in every round.
- **Need** = the roster audit's holes (no starter-quality player now, next season or in two) × 2.2, more for a
  win-now GM. Positive only.
- **Scarcity:** a position thin in the top 64 of his board lifts its players.
- **Trades:** trade-ups when a team's top target is clearly better than what's left at its pick (QB targets pay up to
  40 % over the chart); trade-downs when the owner rates nobody left, or reads the class as weak; tuned to 25–40 a
  draft.
- **Undrafted scramble** after the last pick (built, #40 A8).
- **Mocks:** #38 has the analyst publish a first-round mock monthly from October; how it picks was left to this item.

**Problems found:**
1. **Need only adds; nothing subtracts.** A team with a young starting QB has no QB need bonus, but nothing pushes
   it away from a QB either, and the QB shift (+3) is the biggest. A well-graded QB can still go to a team that just
   drafted one. The same holds at every one-starter position (C, TE, K, P).
2. **Need doesn't drop after a pick on the same day.** The roster audit is cached for the day (`audit.cpp`), so a
   team that fills its CB hole early on a draft day still gets the full CB bonus at its next pick that day.
   Doubled-up picks can come from a stale need, not a choice.
3. **One position shift for every round.** Real teams value positions differently by round (no kicker before round
   4; running backs rarely in round 1 but often on day 2). One shift can't give both.
4. **No runs.** Teams don't see that the last good tackle in their tier will be gone before their next pick.
5. **Nothing measures the result.** The soak reports a class's outcomes (#21) but not whether picks were sensible:
   positions by round, need hit rate, QBs onto teams with young starters, doubled positions, specialists.

## What real teams do (research, summarised)
- **Need is a tiebreak inside a grade tier, not a filter:** about 84 % of first-round picks (2021–25) matched one of
  the team's top-4 needs; the rest are elite players falling, QBs of the future, and scheme reaches.
- **First round per 32 picks** (2015–24): Edge ~5, WR ~4.5, OT ~4.3, CB ~4.1, QB ~3.5, DT ~3, LB ~1.9, RB ~1.4,
  G ~1.4, S ~1.3, TE ~0.9, C ~0.6. A quarter of top-10 picks are QBs; centres and safeties almost never go top 10.
  Day 2 shifts toward RB, LB, DT and S.
- **Specialists:** no kicker in round 1 since 2000; about 2 kickers, 2 punters and 0–1 long snapper a draft,
  almost all in rounds 5–7.
- **QBs:** about 13 a draft, 3.5 in round 1. A team with an established starter takes a first-round QB about once
  every 3 drafts league-wide (a successor to an old or shaky starter).
- **Doubling up:** over three drafts, 18 of 32 teams took two players at one position in rounds 1–4 at least once.
- **Trades:** 29–43 a draft, about 5–6 in round 1, about 1 in the top 10; QB trade-ups overpay (13 of 14).
- **Runs** happen (4 receivers in a row in 2023).
- **Mocks:** the best get about 27–29 of the 32 first-round players right and 15–16 exact player-team matches; a
  typical good mock fewer.

## The design
1. **Measure first: a draft report** in the soak (and the draft room's history), so every change is checked against
   the research:
   - positions by round band (1, 2–3, 4–7) per 32 picks, against the research mix;
   - **need hit rate** (share of first-round picks at one of the team's top-4 needs: target ~80–85 %);
   - QBs taken in rounds 1–2 by teams with a young starter or a recent high QB pick (target: about 1 every 3
     drafts league-wide among teams with a still-good starter; a check, not a cap);
   - teams taking two at one position in rounds 1–4 (target ~20–30 % of teams a draft), and the same one-starter
     position twice;
   - kickers, punters and long snappers by round;
   - trades by round, and the share of picks matching the consensus board (~80 % overlap);
   - **"odd picks"**: a list of picks the report flags (a QB onto a young starter, a specialist before round 4, a
     centre in the top 5) with the team's reason, for reading by eye.
2. **The pick score, rebuilt from today's parts:**
   - **Board value** as today (his own fogged board; scouting misses stay the main source of surprises).
   - **Position value: #34's, not a new one** (Rob 2026-11-30: "didn't we score positions already?"). #34 measures
     what each position is worth on the field and sets the draft's position shifts and the market's weights; the
     GM's slider (#44) adds his own lean. #109 doesn't score positions again: if the draft report (point 1) shows the
     mix by round off from the research, the fix goes back to #34's shifts (or, only if one shift can't give both
     the first round and day 2, a round bend on them, decided then).
   - **Need** as a tiebreak: worth about a tier (a few board points), not more; a win-now GM leans on it more, a
     patient one less (as built).
   - **New: position already settled** (point 3), a minus.
   - **New: already picked here this draft** (point 4), a minus.
   - **Scarcity and tier cliffs** (point 5).
   - Character and small-school costs as built; **a small age tiebreak** (of two near-equal prospects, the younger).
3. **A settled position pushes away, by odds.** At a **one-starter position** (QB, C, TE1, K, P, LS) a team with a
   **young starter** (starter-quality, under ~29) or a **high pick there in the last three drafts** takes a big minus
   in rounds 1–3, so it almost never happens. At **multi-starter positions** (WR, CB, OL, DL, LB, S) the minus is
   mild and only when every starting spot is held by a young starter-quality player.
   - **The QB successor, open, not walled** (Rob 2026-11-30): the minus is only for a **young** starter. As the
     starter ages (from ~32) the minus fades, and by ~35 it's gone and the old starter turns into a **need** (the
     succession planner's horizon, #11): a team with a 36-year-old QB is open to a QB in any round, as any team with
     a need. The same when he's injury-worn or only average. There's no league-wide count: "about once every 3
     drafts" is what the research shows teams with an established starter do, used only as a soak check on the
     odds, never as a cap.
   - Backup QBs in late rounds stay normal.
4. **Need refreshed after every pick.** The team's needs are recomputed when it makes a pick (the audit's cache
   cleared for that team), and a position just picked takes a minus for the rest of the draft that grows with the
   pick's round (a first-rounder fills it; a seventh-rounder barely).
   - **By how many start there** (Rob Q4): at **one-starter positions** (QB, C, K, P, LS) the minus is real; at
     **multi-starter positions** (WR, CB, DE, DT, OL, LB, S) it's **small**, since teams often draft them more than
     once in a draft. Doubling up there is normal, at about the research's rate or more.
5. **Tier cliffs and runs.** Before its pick, a team looks at its needs' tiers on its board: if fewer good players
   are left in that tier than teams picking before its next pick that need the position (by its own read of their
   needs, fogged), its urge to take one now rises (a reach) and so does its urge to trade up. Runs come out of this
   on their own.
6. **Specialists and guardrails, through position value** (Rob Q6): the positional ranking (#34's values, point 2)
   is what pushes kickers, punters and long snappers way down, into rounds 5–7 or undrafted (about 2, 2 and 0–1 a
   draft), and keeps a centre, safety, guard or tight end out of the top 5 and a running back out of the top 10
   unless the grade is truly rare. No separate ban: an all-time kicking prospect can still go in round 3, once in a
   long save. The draft report checks it.
7. **Trades: keep the engine, tune to the research.** About 30–40 a draft (most on day 3), 5–6 in round 1, about
   1 in the top 10; QB trade-ups overpay (built); late-first-round trade-ups for the fifth-year option. The
   **analytics** GM (#44's scale, read through #9's flatter pick chart) trades down more often when no elite QB or
   Edge is on the board, since the surplus value is in the middle of round 1. The **tier cliff** (point 5) is a new
   reason to trade up.
8. **Mock drafts from the same logic, with public information** (Rob Q7: the consensus board plus this item's
   logic). The analyst's mock runs point 2's score for every team, but with the **consensus board** (no team's
   private grades), each team's **needs as the media see them**
   (from rosters and contracts, not the team's private plans), and no trades unless they're rumoured (#63).
   - It moves through the season: October mocks lean on college production and last year's needs; after free
     agency they use the new rosters; after the combine and pro days the new board.
   - **Accuracy that feels real:** about 22–28 of the 32 first-round players right and 8–14 exact matches on a
     typical mock (the best analysts more). The misses come from the teams' private boards and needs, which the mock
     can't see, so a surprise pick has a reason.
   - Several outlets' mocks (#55's reporters), each from its own lean; their consensus is a number on the board
     ("mock range: 12–20").
   - Graded on draft day (#38) and in each reporter's track record (#55).
9. **What you see:**
   - **Each AI pick's reason** in the draft room's ticker, from the score's biggest part: "best on their board",
     "fills their need at corner", "QB of the future behind a 34-year-old starter", "jumped before the tackle run"
     (#110's commentary can read the same reasons).
   - **A post-draft page per team:** its picks, the needs it filled, the ones it left, trades, against its
     pre-draft needs; the analyst's grades (#76).
   - **Your own draft:** your director's board and the needs overlay (#38) use the same needs and the same settled
     positions, so his advice matches what AI teams do.
10. **The undrafted scramble** as built; the report adds: signings per team, by position, and how many make the
    53.

## AI teams
This is the AI. Every GM's method stays his (#44): his position sliders, his horizon's weight on need, his
character tolerance, his trade lean. The changes give every GM sensible defaults to differ from.

## Soak checks
- The draft report's targets (point 1) over 3 seeds × 20 seasons: the first-round mix within about ±1 a position
  of the research, need hit rate ~80–85 %, QB successors about one every 3 drafts, no QBs onto a young starter
  otherwise, specialists in rounds 5–7, doubling up ~20–30 % of teams.
- #21's hit and bust rates unchanged or better (sensible picks shouldn't make worse players).
- Mock accuracy in the ranges above; reporters' track records spread.
- The "odd picks" list short and every entry explainable by its reason.

## Interactions
#38 the draft board and draft day · #44 GM method · #9 valuation and pick charts · #36 scouting and the fogged
boards · #21 draft soak · #76 draft grades · #55 reporters and #63 rumours (mocks) · #11 succession planner (the QB
successor reads the same horizon) · #45 the fifth-year option · #40 A8 undrafted scramble · #110 commentary ·
#69 later checks prospect and pro values agree.

## Not in scope
How prospects are generated and graded (#2, #36). Draft-pick trade values outside the draft (#9). Your own picks:
you choose; the director only advises.

## Rob's answers (2026-11-30)
- **Q1, Q2, Q3, Q5, Q8** yes.
- **Q3** as revised: no wall on QBs; an aging starter fades the minus and becomes a need; no league-wide cap.
- **Q4** yes, revised: the minus for a position just picked is small at multi-starter positions (WR, DE and the
  like are often drafted more than once).
- **Q6** yes: the positional ranking is what pushes specialists way down.
- **Q7** yes: mocks pull from the consensus board and add this item's logic.

## Questions for Rob
- **Q1.** Start with the draft report (positions by round, need hit rate, QB successors, doubling up, specialists,
  odd picks) and tune everything to the research's numbers? _Recommend yes._
- **Q2.** The pick score: #34's position values as they are (fixed there if the report shows the mix off), need as
  a tiebreak worth about a tier, an age tiebreak? _Recommend yes._
- **Q3.** Settled positions push away by odds: a big minus at one-starter positions with a young starter or a
  recent high pick, mild at multi-starter positions; the minus fades as the starter ages and an old starter (~35+)
  becomes a need, with no league-wide cap? _Recommend yes._
- **Q4.** Needs refreshed after every pick, with a minus at a position just picked that grows with the pick's
  round? _Recommend yes._
- **Q5.** Tier cliffs: a team reaches or trades up when its need's tier will run out before its next pick
  (making runs)? _Recommend yes._
- **Q6.** Specialists effectively rounds 5–7, and rare-grade-only guardrails for C, S, G, TE in the top 5 and RB in
  the top 10, as odds rather than bans? _Recommend yes._
- **Q7.** Mocks run the same score on public information (consensus board, needs as the media see them), from
  several outlets, at about 22–28 of 32 players and 8–14 exact matches? _Recommend yes._
- **Q8.** Each AI pick's reason in the draft ticker, and a post-draft page per team? _Recommend yes._

## As built (2026-12-11, worktree agent-a014; measured at batch end)
- **Code:** `mgmt/src/draft_ai.cpp` (`draft_ai.h`); settings `data/draft/ai.json`. **Every new term is placeholder
  (#109)**, waiting for #156's sizes: needCap 3, settled minus 8 / 1.5, picked-here minus by round 6/4/3/2/1.5/1/.5,
  cliff 2 points, age .1 a year from 22, outlet noise 1.5 / 2.5 / 2.0.
- **The score:** `pick_score` returns its parts: board, lean, need (capped), scarcity, minus settled, minus picked
  here, character, small school, cliff, age. Every AI pick stores its reason (QB successor, a run, need, thin class,
  best on the board).
- **Settled positions:** QB, C, TE, K, P, LS count as one-starter slots (M23: the longer list). The settled minus is
  full to 31 and fades out by 35. It applies only in rounds 1-3.
- **Needs refresh** after every pick (`roster_audit_refresh`).
- **The draft report** (`draftReports`): the first-round mix per 32, need hit rate, QBs onto a settled starter, QB
  successors, doubling, specialist rounds, trades by round, consensus match, odd picks, undrafted stats.
- **Mocks:** three outlets (analyst, network, insider) stand in for #55's reporters. They mock monthly from October
  and after the combine and pro days, on the consensus board plus each team's audit needs. Mocks are graded on draft
  night (right and exact). The post-draft page shows needs filled and left.
