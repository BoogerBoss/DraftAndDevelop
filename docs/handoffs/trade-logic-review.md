# #62 Trade logic: full pass — the review

_Queue item 22 (`docs/design/proposals/62-trade-logic.md`, approved 2026-11-22). The management session ran it on
2026-11-24 after #9, #10, #40, #44, #58, #61 and #80 were built. This is the write-up the plan asks for: findings,
what was tuned, what's left, and a fix list. The design session reviews it._

**In one paragraph:** the core valuation is fair. With fog off and every GM neutral (the clean room), each team accepts
picks worth just over 100 % of a player's true value, as the 5 % acceptance margin intends, and no group of players,
contracts or picks is mispriced. What makes trades lopsided in the league as it plays is fog and opinion, as the design
intends. Opinion is strong, though: sellers ask about 130 % of neutral value. Five things are real gaps:
- a bad contract can be dumped for nothing (salary can't push a player's value below zero);
- the side that proposes keeps about 8 % more of the deal's gain than the side that answers;
- weekly trade caps are still quotas, not odds;
- division rivals and GM relationships play no part in who trades with whom;
- an 8-team league prices late picks off a 32-team chart.
They're in the fix list. Two of them need a design call.

## How it ran

All of it is reproducible with the league tool (32 teams, seed 2027):

```
league.exe --trade-review 4            # 4 league years, every trade refereed, acceptance curves, round trips
league.exe --trade-review 3 --clean-room
league.exe --trade-trace               # Part A: the first trade of each kind, step by step
```

The outputs are in `docs/reports/trade-review/`.

- **The referee** (`mgmt/trade_review.h`) values both sides of every executed trade three ways:
  - **own view:** what the team decided on;
  - **fog off:** its own weights and philosophy, true ratings;
  - **true:** true ratings, a neutral GM on Retool.
  Two analysis-only switches do this: `World::fogOff`, and a temporary neutral GM. Neither changes anything while off.
- **Exploit probes** (Part C) are permanent tests in `mgmt/tests/test_trade_probes.cpp`.
- **Part D** is new soak rows, group trades62, beside the existing churn and #80 rows.

## Part A: trades end to end

`trade-traces.md` has seven traces with a line for each of the plan's eight steps: an AI-to-AI player trade, a
deadline deal, a cap dump, a trade with your team, an AI offer to you, and an offer from you. Each step is visible and
explainable. Two examples:

- **A deadline deal.** A Contending team at 67 % playoff odds calls a Rebuild team at 27 % for a 30-year-old DL rated 88.
  It offers a first, a second and a filler. The seller accepts in its own view (+11 %). The referee says the seller
  came out even in true terms, and the buyer paid about 16 % over neutral value. That's its Contending weights
  (opinion), as designed.
- **An AI offer to you.** A Win now team (73 % odds) offers two firsts and a third for your 25-year-old OL rated 85.
  It believes he's 87.7, and fog flatters him by about +41 % in its view. Its weights add the rest: in true terms it
  overpays by about 37 %. It's a real offer in the AI's own view, not bait, as the plan requires.

What the trace showed as missing:
- step 4 has no division or relationship effect (fix list 4);
- step 8's "relationships" isn't built for GMs (#42 covers agents only);
- the draft-day pick trades (`draft.cpp` trade-ups) run outside `execute_trade`, so they aren't traced. They price by
  the same pick chart and the owner's class read.

## Part B: the checklist

| Piece | Exists? | Reads what it should? | Notes |
|---|---|---|---|
| Needs | yes | the depth chart and age curve (`top_need`, the projected depth) | how hard a team chases a need moves with direction through value; no separate rule |
| Buyers and sellers | yes | #80's direction plus this season's worth and odds | deadline sellers are Rebuild / Blow it up or out of the race; buyers Win now / Contending or in it |
| What a team asks for back | yes | its own value of every asset (weights only) | no per-direction shopping list; the weights decide (as #80 says) |
| Salary | partly | cap planner and check; #61 third team when salary blocks | **a bad contract needs no sweetener** (fix list 1) |
| Pick value | yes | by year, the original team's projected slot after the trade, conditions at the team's own chance, the Day 3 pile | the 32-team chart is steep enough (a 4th is about 7 % of a mid first); **an 8-team league isn't scaled** (fix list 5) |
| Pick-only trades | yes | draft-day trade-ups by value and the class read; pick-only offers by value | the soak's "a fixed 36 a season" is gone: see Part D |
| GM philosophy | yes | aggressive (call chance), trades-picks (pick value), analytics (flatter chart), the win-now lean (#80 replaces it) | **no "loyal GMs keep their own"** in trades (fix list 6) |
| Information | partly | fog (`believed`), owners' trade tags and the block | rumours (#63) aren't built; the referee shows fog drives about a fifth of the gain a team sees in the trades that happen |
| Deadline and draft day | yes | offers to you expire the same day at the deadline; more shops on deadline day; sellers' asks drop (`sellerDiscount`) | |
| Offers | partly | call chance from aggression; needs and direction through value | **weekly caps (`maxPerWeek`, `deadlineDayMax`) are still quotas** (fix list 3) |
| Rivals and division | no | nothing | fix list 4 |
| Three-team deals | yes | only from blocked two-team deals, every team ahead in its own view (#61) | |
| After the trade | yes | the log and news, #72's grades, the traded players' mood | the old team's locker room isn't touched (group 7) |

## Part C: exploit probes (permanent tests)

| Probe | Result |
|---|---|
| Five depth players for a top-10 player | refused |
| A pile of late picks (rounds 5-7, two drafts) for a first | refused on the 32-team chart. In the 8-team test league it went through: fix list 5 |
| Trade him away, then back for a later pick | refused |
| Dump a bad contract with nothing attached | **accepted**: a 33-year-old rated 81 on four years at $60M (three times his market) is "fair" to a team with room. The test is marked `should_fail` until fix list 1 lands; it flips when it's fixed |
| A player the AI can't see clearly | covered by the referee (fog averages): see Part C2 |
| The same offer again and again | the same answer, then he stops taking your calls |
| A free agent signed cheaply and flipped at once for a first | refused |
| An offer to a team with no cap room | blocked by the cap check |
| A rebuilding team's young core | costs more than a contender's, for a player under contract for years |

Probe 9 needed the player under contract for years. A rebuilding team values a young player on an expiring rookie deal
*less* than a contender does, because the seasons he isn't under contract count for nothing. That's right by the
weights, but a game would expect a rebuild to plan to re-sign him. #9's horizon has no "we'll re-sign him" value. It's
a design question (fix list 7).

## Part C2: weakness tests

### The referee, the league as it plays (4 seasons, 432 trade sides)

The table (`trade-review.md`) gives each group's mean own view, fog, opinion, true gain and **edge over its partner**.
Trades are positive-sum: a player is worth more where he's needed, so both sides usually gain even in true terms (+15 %
on average). The logic lean is therefore the edge, a side's true gain against its partner's. A group is flagged past ±5 %
over 30+ sides, more than two standard errors from zero.

- **Fog averages +20 %, not zero, in the trades that happen.** That's selection: a deal goes through when fog flatters
  it (the winner's curse). Fog over all offers considered is unbiased: it averages zero in the clean room. Over the trades
  that happen, the misreads matter. Better scouting (a GM's director and pro scouts) is the lever, as designed.
- **Opinion averages +15 %.** Each team's weights and philosophy make the deal look better to it than to a neutral GM.
  It's largest for Win now buyers and for veterans going to contenders. This is #80 and #44 working.
- **Three groups flagged:**
  - sides receiving a first: +21 % edge;
  - sides receiving a player 24 or under: +14 %;
  - sides receiving 4th to 7th-round picks: −22 %.
  The first two are opinion: they vanish in the clean room, and are Win now teams spending future firsts cheaply and
  rebuilders paying for youth, as #80 intends. The third shows in the clean room too (below).

### The clean room (3 seasons, fog off, every GM neutral on Retool)

- **Fog and opinion read zero in every group,** as they should. That's a check that the referee works.
- **Acceptance crosses 50 % between 100 % and 110 % of true value** for every age and contract group: fair. 10 %
  accept at 100 %, 65 % at 110 %.
- **One real lean: the side that proposes ends about 8 % ahead of the side that answers.** The flags on "getting more
  pieces" (−7 %), "late picks in" (−23 %) and "a future pick in" (−8 %) are the same thing seen from the answering
  side: the sweeteners and extra pieces go to it. `counter_offer` adds the proposer's assets only until the other side
  would say yes, so the answering team sits at its 5 % margin and the proposer keeps the rest of the gain. Your offers
  are judged the same way, so you can do the same. A design call (fix list 2).

### Acceptance curves, the league as it plays

At the start of the next league year, the answering team's acceptance of picks worth a share of a player's true value
(to it). It crosses 50 % only at about 130 % overall, about 120 % for players 24 or under, and never by 130 % for 30 and
over. Since the clean room is fair, this is opinion: owners' asking prices (trade tags), the deadline-seller logic only
at the deadline, and every non-Retool direction valuing its own players more than a neutral GM would. The trades still
happen (85–110 a year) because buyers' opinion runs the same way. Whether sellers should ask this much is a tuning call
for Rob (open question 1).

### Round trips

Buy each rostered player at his team's asking price plus the margin and resell him at once to another team at its value
less the margin. That's 3,372 pairs. The mean is a loss (−57 %; −21 % in the clean room), about one pair in five
profits, and **no group profits reliably**: the best share is 23 %, for players 24 or under and for one-year deals.
Nobody can farm the league by flipping players.

### Not run

- **The exploit bot** (a scripted GM taking the most profitable accepted trade every week for 10 seasons). The round
  trips and the acceptance curves cover the same ground statically and found no group to farm, apart from the proposer
  edge. Worth running only once fix list 2 is decided.
- **"Same mistake, many teams"** is the clean room's job here: with every team neutral, nothing but the proposer edge
  leans.

## Part D: soak targets

| Row | 4 seasons | 20 seasons | Target | Reading |
|---|---|---|---|---|
| Player trades a year | 63.5 | 73.6 | 40–70 | a little high over 20 seasons (watch) |
| Pick trades a year | 28.25 | 28.6 | 25–40 | ok |
| All trades a year | 92.25 | 108.0 | 85–110 | ok |
| Pick trades, season-to-season spread | 0.20 | 0.25 | 0.03–0.4 | ok: odds, not a fixed count |
| Player trades, season-to-season spread | 0.39 | 0.15 | 0–0.25 | ok over 20 seasons |
| Deadline deals a season | 19.5 | 23.0 | 6–12 | about double (watch) |
| Deadline-day trades | 21 | 17.05 | 6–10 | high (watch) |
| Blockbusters a season | 22.25 | 43.0 | 3–8 | far over (watch; open question 4) |
| Stars traded a season | 9.5 | 20.0 | 0–3 | far over (watch; open question 4) |
| Division trades against chance | 0.78 | 1.05 | under 0.9 | no rival effect over 20 seasons (fix list 4) |
| Long-shot teams selling on deadline day | 100 % | 100 % | 50–90 % | every one sells (watch) |
| Rebuilding sellers to contending buyers at the deadline | 61.5 % | 22.9 % | 50–100 % | matching fades over time (watch; #80's row) |

The full check (20 seasons and the 10-season league) is otherwise clean: 0 FAIL, 0 days with a roster or cap
violation. The rows marked watch are the fix list's and open question 4's.

## What was tuned

One thing changed: **draft-weekend trades.** They were a fixed 36 a draft, because the backstop cap was hit every year.
Now each pick is in play with odds 0.1 (`callScale`, `data/draft/draft.json`). That gives 25–28 a draft, varying by
season; the cap (60) is only a backstop.

The valuation itself is unchanged. The clean room found it fair, and every lean in the live league traces to fog or
to designed opinion.

I tried four levers on the stars and blockbusters rows and reverted them all; none moved its row:
- a rival margin;
- a long-shot hold chance;
- a higher star floor;
- skipping stars on deadline day.

Everything else in this item is analysis tools, probes, the Part D soak rows and this write-up. The gaps below change
behaviour, so they're Rob's or the design session's call first.

## Fix list

| # | Gap | Fix | Size | Needs |
|---|---|---|---|---|
| 1 | A bad contract can be dumped for nothing: the contract enters value as a multiplier (0.4–1.6 of what he brings), so salary can't take a player below zero | make the contract additive: value = what he brings − (cap hit − market) × years, so an overpaid player has negative value and needs a sweetener | small code, retune trades and cap dumps | a design call on #9 |
| 2 | The proposer keeps about 8 % more of the gain than the side that answers (clean room) | the answering team asks for a share of the surplus it can see (e.g. accept at its margin plus half the proposer's visible gain), or AI proposals start fairer | small | a design call |
| 3 | Weekly caps (`maxPerWeek`, `deadlineDayMax`) are quotas; the plan says odds only | remove the caps and tune each team's call odds against Part D | small code, a soak tune | — |
| 4 | Division rivals and GM relationships play no part | a rival margin on acceptance (data), and GM-to-GM relationships when #42's relationships cover GMs (group 7's #5 builds the store) | small, then with #5 | — |
| 5 | An 8-team league prices picks off the 32-team chart by pick number, so a 7th-rounder there is a 32-team 2nd | scale the pick number by 32 / teams | tiny | — |
| 6 | "Loyal GMs keep their own" isn't in trades | a loyalty lean on the owner's asking price for his own drafted or long-time players | small | — |
| 7 | A rebuilding team doesn't value a young player past his current deal | count expected re-signed seasons (the expiring logic's re-sign odds) in the horizon | medium | a design call on #9 |
| 8 | Rumours (#63) aren't built, so information about who's available comes only from tags and the block | #63 | — | backlog |

## Open questions for Rob

1. **Sellers ask about 130 % of neutral value in the live league** (the clean room is fair). That comes from direction
   weights and owners' tags. Lower it (smaller weight differences, a softer owner's ask), or keep it, since trades still
   reach 85–110 a year?
2. **Fix list 1 and 7** change #9's value model: an additive contract cost, and re-sign value for young players.
3. **Fix list 2**: should an AI answering an offer ask for a share of the proposer's gain?
4. **Stars and blockbusters** run about 3× the plan's targets: stars traded 3, blockbusters 3–8 a season. The four
   levers in "What was tuned" didn't move them, so the rows are watch only. Are the targets right for this league?
   In it, a "top-10 at his position" and "a first" cover many players a season. If they are, the likely lever is a
   real cost on moving a star: fix list 1's contract cost, or an owner's veto.
