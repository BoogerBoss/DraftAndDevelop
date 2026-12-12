# #76 Draft grades and hindsight — proposal

_Status: **approved 2026-11-29** (Rob: "Yes to all, approved"; Q1–Q6 yes). Group 10b. Every number is a placeholder to tune._

## What exists today
- **#72 contract grades (built, `contract_grades.cpp`):** every contract and trade graded at signing by your staff,
  the media and fans; **hindsight is measured** (each season's production at that year's market price minus its cap
  cost); season grades plus a whole-deal grade that locks at the end; a Deals tab on the GM page. Rookie deals are
  meant to be graded against the slot, but nothing compares a pick with **where he was picked** yet.
- **#38 (approved):** each pick is tagged reach or steal against the consensus and your board; the draft analyst's
  mocks get a track record.
- **#36 (approved):** scouts have small hidden biases, "exposed by hindsight reports", which don't exist yet.
- **#44:** a GM's draft method; GM drift reads "his own bets".
- **Nothing grades a draft** on draft night, and nothing looks back at a pick.

## The idea
Two grades for every pick and every team's draft class:
- **Draft night:** what people think (your staff, the media, fans), each from their own view.
- **Hindsight:** what he became, measured against what a pick at that slot usually becomes.

The gap between the two is the story: who was right, which scouts saw it, which GM keeps missing.

## The design
1. **Draft-night grades** (A+ to F, a one-line reason; the same three graders as #72):
   - **Each pick:** his value on the grader's board against where he went (reach or steal), plus fit with the team's
     needs. "Took the 60th-best player at 22: a big reach for need."
   - **Each team's class:** the sum of its picks, trades up and down included (value in against value out).
   - **Who grades what:** your staff grade every pick in the league from your board (as numbers for your own picks,
     #24); the media grade every team's class and rounds 1–3 pick by pick (the draft analyst #55 leads; other
     reporters add takes); fans grade your class and the first-round picks, by fan type.
   - **Instant, in the draft room** (Rob 2026-11-29): the grades appear on each pick's card as it's made (#38's draft
     room), yours and every other team's: the draft analyst's letter and quick take, your staff's grade, and for
     first-rounders the fans'. Before you confirm your own pick, your staff show the grade they'd give it (as #72's
     "your staff grade your offer before you send it"); the media's comes only after. The class grades come at the
     end of the night.
2. **What a slot is expected to produce:** the **slot curve**, the average measured value (#72's season value) of
   players taken at each pick over their first 3 seasons. It starts from a fixed curve and learns from the league's own
   history once there are enough drafts (about 10).
3. **Hindsight for each pick:**
   - **Each season:** his measured value that season (production at market price, as #72), added up.
   - **The 3-year grade:** after his third season, his value against the slot curve: a 5th-rounder who became a
     starter is an A+; a top-10 pick who became a backup is an F. It **locks** then.
   - **The career grade:** keeps updating while he plays, so a late bloomer's pick can turn from a bust into a hit.
   - **Undrafted players** are graded against "undrafted" (expected near zero), so an undrafted star is the best kind
     of steal, credited to the team that signed him.
   - **Injuries count,** with a note (as #72), so a pick ruined by injury reads as bad luck.
4. **Hindsight for each class:** the sum of its picks against the sum of their slots, a 3-year grade that locks, and a
   running career grade.
5. **The redraft:** three seasons on, a list of the draft redone by measured value ("Re-drafted: number 1 was taken
   143rd"), in news and on the draft history page.
6. **Who was right:** every draft-night grade stays beside its hindsight.
   - **The media's track record** (#55): the draft analyst's grades and mocks scored against hindsight.
   - **Your scouts' hindsight report** (#36): each scout's reads on players who went on to play, against what they
     became, by position. Over seasons it **exposes his biases** ("overrates small-school receivers"), so you learn
     whose word to trust.
   - **Your board against the consensus** (#38): when you disagreed with the public, who was right.
7. **Where you see it:**
   - the **draft history page** (by year): every pick with its draft-night grades, 3-year and career grades, and the
     redraft;
   - **your draft classes** on the team page: class grades by year;
   - the **GM page Deals tab** (#72) gains a **Drafts** section: his classes and picks with both grades, and a summary
     (average class grade, hit rate by round);
   - **best and worst picks** lists and draft records (best pick outside round 1, worst top-5 pick);
   - the **player page**: "Drafted 2028, round 3, pick 71: hindsight A".
8. **What the grades feed** (through those systems' own rules, as #72):
   - GM reputation and the job market (#16);
   - GM drift (#44): a GM whose small-school reaches keep missing trusts small schools less;
   - #69's valuation review (are slots and pick values right?);
   - news, fan confidence (a big draft night lifts it a little), the owner's review (#15).

## AI teams
Graded the same way; their GMs' records drive their reputation and drift.

## Soak checks
- Draft-night grades spread across letters (not all B); hindsight grades are centred on C by design.
- Draft-night grades predict hindsight only weakly (about the real league's hit rate); good scouting departments beat
  it.
- The slot curve learned from league history stays close to the starting curve.

## Interactions
#72 grades and measured value · #38 boards, reach or steal · #36 scouts and biases · #55 the draft analyst · #44 GM
method and drift · #16 job market · #69 valuation review · #15 owner and fans.

## Not in scope
Front-office awards (folded into #16). New ratings.

## Build notes
Reuse #72's season value and grade bands; add the slot curve (data, then learned), per-pick and per-class draft-night
grades at the draft, the 3-year lock and career grade at season end, the redraft list, the scouts' hindsight report
and the Drafts section of the Deals tab.

## Questions for Rob
- **Q1.** Hindsight: a 3-year grade that locks, plus a career grade that keeps updating? _Recommend yes: the 3-year
  grade is the verdict; the career grade catches late bloomers._
- **Q2.** Draft-night graders: your staff every pick, the media every class and rounds 1–3, fans your class and
  round 1? _Recommend yes._
- **Q3.** The redraft list after three seasons? _Recommend yes: it's the best story the draft makes._
- **Q4.** Your scouts' hindsight report, exposing each scout's biases over time? _Recommend yes: it's what #36
  promised._
- **Q5.** Undrafted players graded as steals for the team that signed them? _Recommend yes._
- **Q6.** Instant grades on each pick's card in the draft room, with your staff's preview grade before you confirm
  your pick? _Recommend yes (Rob asked for it)._

## As built (2026-12-11, worktree agent-a014; measured at batch end)
- **Code:** `mgmt/src/draft_grades.cpp` (`draft_grades.h`); settings `data/draft/grades.json`. Letters and steps are
  #72's (`contracts/grades.json`).
- **Draft night:** every pick is graded by your staff and by you (every pick); the media grade rounds 1-3; fans grade
  round 1 and your own picks. A grade is the log of chart value against pick value, plus need fit and the fans' star
  pull, with a one-line reason (reach or steal by 10+ / 30+ spots). The media's take swings further. Class grades add
  the trade net. Your fans' class grade nudges their confidence. Your staff grade a pick before you confirm it
  (`pick_preview`).
- **Hindsight:** each season's #72 measured value is taken as a share of the cap and set against the slot curve
  (placeholder, share of the cap over 3 seasons; undrafted .002). The 3-year grade locks after the third season, with
  injuries noted. A career letter keeps moving. After 10 locked drafts a learned factor by round blends in at .5.
  M12 is open: should the curve read #69 worth instead?
- **Lists:** redraft (top 32 of a locked class; news when a pick from 64 or later lands in it), best and worst picks,
  a GM's draft record (blended into his bets), the media's track record, your board against the consensus.
- **Scouts' reads** (for #111): each scout's round for a player at the draft, settled at the lock. A hit is within a
  round. Biases are kept where |bias_shift| >= 1.
