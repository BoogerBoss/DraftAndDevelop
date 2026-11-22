# #54 Contract and roster scenarios — proposal

_Status: proposal for Rob's review (2026-11-22). Next in group 6b (#65 parked, #73 merged into #45). Not current
until approved. Every number is a placeholder to tune._

## Where things stand
- **#11 succession planner (approved):** a Plan view on the Depth chart screen, this season and the next three, five
  lines under every spot, flags (Hole, Weak starter, Contract cliff, Decline, Thin, Decision dates), your staff's
  fogged projections, private pencil marks.
- **#40 cap planner (approved):** four seasons per team, every move priced (extend, tag, trade, restructure, cut, June-1
  cut, front-load, do nothing) as value change minus cap cost weighted by future tightness. AI teams, your delegated
  GM and your staff all use it.
- **#72 contract grades (approved):** your staff grade an offer before you send it.
- **Missing:** a way to **try moves without making them**: see next seasons' cap, dead money and holes change, keep
  several plans, compare them, then act on one.

## Principles
1. **A sandbox on the screens you already use.** Scenarios live in the Plan view and the cap screen, not a new tool.
2. **The same engine as real moves:** the numbers in a scenario are exactly what would happen (in your staff's fogged
   view), so there's no surprise when you act.
3. **Nothing happens until you say so,** and other teams and players still have their say then.
4. **Few and clear:** a handful of saved plans, compared side by side by what matters.

## Part A: the engine

### A1. A scenario
- **A named copy of your plan** (#11's lines plus #40's four-season cap) with moves applied on top. You start one from
  the Plan view, the cap screen or any player ("Try in a scenario").
- **Moves you can add:** trade (built in Make a trade, kept as a scenario move instead of sent), cut or June-1 cut,
  sign a free agent (an offer with its #45 structure), extension, rework, restructure, tag or tender, let a player
  walk, a draft pick at a projected slot, a retirement you expect, moving a player to another spot.
- **Order matters:** moves apply in date order (a restructure before free agency frees room for a signing).

### A2. What it shows
For each of the four seasons, against the current plan:
- **Cap:** room, dead money, top-51 or full roster as the season requires, the cash floor (#40), carry-over.
- **Roster:** #11's flags on every spot (holes filled or created, cliffs, thin spots).
- **Strength:** your staff's projected team strength by unit and overall (#9 / #11's shared projection, fogged), as
  words with an arrow (#24).
- **Picks:** comp picks gained or lost (#40's projection), picks traded.
- **Grades:** your staff's grade of each move (#72) and of the plan as a whole.
- **Odds** for moves that need someone else: "trade likely to be accepted", "he'd probably sign" (#24 likelihood
  words, from your staff's read; never certain).

### A3. Comparing and keeping
- **Up to 5 saved scenarios** (placeholder) plus the current plan; **compare any 3 side by side** with the differences
  highlighted (cap room by season, dead money, holes, strength, grades).
- **Stale moves are flagged:** if the world changes (a free agent signs elsewhere, an injury, a trade partner's cap
  changes), the move shows as no longer possible or its numbers update, with the reason.
- Scenarios last until you delete them or the moves are all past their dates; a quiet note after the season rolls
  over asks whether to keep them.

### A4. Making it real
- **"Make it real"** on a scenario (or on one move in it) turns its moves into real actions in date order: offers sent
  (trades, signings, extensions), cuts and restructures done after one confirmation listing everything.
- Moves that depend on another side can fail; the scenario shows what happened and recalculates the rest.
- Moves dated later (a June-1 cut, a tag next spring) become **reminders** on the to-do list at their date, not
  automatic actions.

### A5. Your staff and the delegated GM
- **Staff suggestions:** your GM or cap staff can build a suggested scenario on request ("clear room for next year",
  "win now", "get younger"), using #44's philosophy and the cap planner. Shown with their reasons; you can keep,
  edit or ignore it.
- **The delegated GM's plan** shows as a scenario ("GM's plan") with each move's reason, so you see what he intends
  before he does it; your delegation limits (#40) still apply.
- **AI teams** use the same engine internally (they already price moves through the cap planner); you never see
  their scenarios, only #11's projections of their rosters.

### A6. Fog
- Every number is your staff's view: their projections, their read of other players' and teams' willingness. A
  scenario can be confidently wrong if your staff are.

## Part B: screens
- **Plan view (#11):** a scenario picker at the top (Current plan, saved scenarios); moves listed in a side panel;
  flags and lines update live.
- **Cap screen (#40):** the same picker; four-season cap table with the scenario's differences shaded.
- **Compare:** up to three scenarios side by side by season.
- **"Try in a scenario"** on player pages, Make a trade, the free-agency board and negotiation.

## Soak checks
| Check | Target |
|---|---|
| Scenario numbers match the real outcome | a scenario made real gives the same cap and dead money as its projection (exact for your own contracts) |
| Staff suggestions | sensible by philosophy: "clear room" plans actually free room; "win now" plans raise projected strength |
| Delegated GM's plan | the moves he makes match the plan he showed, unless the world changed |

## Build notes
- A scenario = a list of dated moves over a copy of the team's plan state; recompute with #40's cap planner and #11's
  projection on change. No side effects until "Make it real".
- Export: scenarios, their four-season tables and flags, the comparison. Headless first.

## Questions for Rob
1. **Scenarios on the Plan view and cap screen**, started from anywhere with "Try in a scenario"? _Recommend yes._
2. **The move list** in A1 (trades, cuts, signings with structure, extensions, reworks, restructures, tags, letting
   walk, draft picks, expected retirements, position moves)? _Recommend yes._
3. **What it shows** (cap, roster flags, strength, picks, grades, odds) for four seasons? _Recommend yes._
4. **Up to 5 saved, compare 3** side by side? _Recommend yes._
5. **"Make it real"** sends the moves in order, later-dated moves become reminders? _Recommend yes._
6. **Staff can suggest a scenario** on request, and the delegated GM's plan shows as one? _Recommend yes._

## Suggested backlog items
- **Pitching a plan to the owner:** take a scenario to the owner's review or a one-off talk (#15) to argue for budget
  or patience ("rebuild for two years, then contend").
- **Multi-year team plans:** a named direction for the next seasons (rebuild, retool, contend) that your staff,
  delegated GM and the media read, tying #44's philosophy, #11's planner and #15's owner goals together.
