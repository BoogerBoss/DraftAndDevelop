# #54 Plan mode (contract and roster scenarios) — proposal

_Status: **approved by Rob 2026-11-22** (all five, both backlog items as #79 and #80). Rewritten the same day as Plan mode (Rob asked for the design session's ground-up version after his table
shape; his table survives as the Plan list, his queue-or-delegate as Make it real). For Rob's review. Group 6b (#65
parked, #73 merged into #45). Not current until approved. Every number is a placeholder to tune._

## Where things stand
- **#11 succession planner** (approved): the Plan view, this season and the next three, flags on every spot.
- **#40** (approved): the four-season cap planner, comp-pick projection, delegation limits; the same engine for AI
  teams, your delegated GM and your staff.
- **#72** (approved): your staff grade an offer before you send it.
- **Missing:** trying moves without making them, and acting on them in one go.

## What it answers
"If I do these things, can I afford it, does my roster still work, and what do I lose in comp picks?"

## Principles
1. **No new screens to learn:** you make moves exactly as you do now; Plan mode only changes whether they happen.
2. **Always in view:** the three answers (cap, roster, comp picks) stay on screen while you browse.
3. **The same engine as real moves,** so the numbers are what would happen (in your staff's view).
4. **Nothing happens until you act;** then you choose who does the work.

## Part A: how it works

### A1. The Plan mode switch
- A **Plan mode** switch in the top bar, on every screen.
- While it's on, cut, sign, trade, claim, draft, extend, rework, restructure, tag and let walk all work through their
  normal screens, but **nothing happens for real: each move is pencilled in.** Moves that need another side (trades,
  signings) are built as normal with the terms you'd offer; they aren't sent.
- The **roster, depth chart, Plan view (#11) and cap screen** show the world as if the moves happened: players
  pencilled in show faded with a pencil mark, players pencilled out are struck through.
- A clear banner while on ("Plan mode: nothing here is real") so it's never confused with the real roster.

### A2. The strip
A thin strip under the top bar, visible on every screen while Plan mode is on, now → planned:
- **Cap:** room this season and next, and dead money this season.
- **Roster:** the count, and any position below what the depth chart needs (flagged).
- **Comp picks** (#40's projection): next year's projected picks with the player each is for ("4th for Jackson"); a
  pencilled signing that cancels one shows it ("signing Reyes cancels the 4th for Jackson").

**Preview before pencilling:** while Plan mode is on, hovering or selecting a player on a free-agent, trade or roster
list shows what the strip would become if you made the obvious move (sign him, trade for him, cut him), so you can
compare targets without adding them.

### A3. The Plan list
A side panel listing every pencilled move, one line per player (Rob's table):

| Column | What it shows |
|---|---|
| Player | name, position, age, team |
| Move (toggle) | your players: Keep · Extend · Rework · Restructure · Cut · June-1 cut · Trade away · Let walk; others: Sign · Trade for · Claim · Draft |
| Terms | the terms you set, or your staff's estimate; editable |
| Cap effect | this season and next |
| Odds | whether the other side would agree, as a word (#24 likelihood) |
| Who | Me / Delegate |
| Remove | takes the move out |

Lines that are no longer possible (he signed elsewhere, he got hurt) are flagged with the reason.

### A4. Make it real: queue or delegate
- **Make it real** (on the Plan list) turns every line into real work in a sensible order (restructures and cuts
  before signings): lines set to **Me** become **queued deals on your to-do list**, each opening its screen with the
  terms filled in; lines set to **Delegate** go to your GM, who works them within your delegation limits (#40) and
  reports back (done, failed and why, terms changed). **Delegate all** sets every line at once.
- Later-dated moves (a June-1 cut, next spring's tag) wait on the to-do list until their date.
- Plan mode switches off; the plan's lines leave the list as they're done.

### A5. Saved plans
- **One plan at a time,** kept when you switch Plan mode off and on.
- **Save as…** keeps up to 2 named alternatives (placeholder); load one to make it the current plan.

### A6. Fog
Every number is your staff's view, so a plan can be confidently wrong if your staff are.

## Part B: screens
- **Top bar:** the Plan mode switch and, while on, the banner and the strip.
- **Every screen with moves** (roster, depth chart, Plan view, cap, free agency, trades, waivers, draft board,
  negotiation): unchanged, except moves are pencilled and pencilled players are marked.
- **Plan list:** a side panel, opened from the strip.
- **To-do list:** queued deals from the plan, grouped together.

## Soak checks
| Check | Target |
|---|---|
| Plan vs reality | a move made real gives the same cap effect as pencilled (exact for your own contracts) |
| Comp-pick forecast | the forecast matches the picks awarded, apart from other teams' later moves |
| Delegated lines | the GM's results are within your limits and reported with reasons |

## Build notes
- A plan = a list of dated moves over a copy of the team's state; every screen reads "real or planned" state from
  one switch; recompute with #40's cap planner and comp-pick projection and #11's depth counts on each change. No
  side effects until Make it real.
- Export: the plan, its lines, the strip values, previews. Headless first.

## Questions for Rob
1. **Plan mode** as a switch on every screen, moves pencilled through their normal screens? _Recommend yes._
2. **The strip:** cap, roster and comp picks, now → planned, plus the preview before pencilling? _Recommend yes._
3. **The Plan list** as your table (move toggle, terms, cap effect, odds, Me / Delegate)? _Recommend yes._
4. **Make it real** queues your lines and delegates the rest, with Delegate all? _Recommend yes._
5. **One plan, plus up to 2 saved alternatives**? _Recommend yes._

## Suggested backlog items
- **Pitching a plan to the owner:** take a saved plan to the owner's review or a one-off talk (#15) to argue for
  budget or patience.
- **Multi-year team direction:** rebuild, retool or contend, read by your staff, delegated GM, the media and the
  owner's goals.
