# #54 Contract and roster scenarios — proposal

_Status: **revised 2026-11-22 to Rob's simpler shape** (a table of players with a move per line, a two-part summary,
queue or delegate). For Rob's review. Group 6b (#65 parked, #73 merged into #45). Not current until approved. Every
number is a placeholder to tune._

## Where things stand
- **#11 succession planner** (approved): the Plan view, this season and the next three, flags on every spot.
- **#40 cap planner** (approved): four seasons per team, every move priced; the same engine for AI teams, your
  delegated GM and your staff. Delegation limits already exist.
- **#72** (approved): your staff grade an offer before you send it.
- **Missing:** trying moves without making them, and then acting on them in one go.

## Principles
1. **Simple:** one table of players, one move per line, a two-part summary on top.
2. **The same engine as real moves,** so the numbers are what would happen (in your staff's view).
3. **Nothing happens until you act,** and other teams and players still have their say.
4. **You choose who does the work:** you, your GM, or a mix.

## Part A: how it works

### A1. Add to scenario
- **"Add to scenario"** wherever a player appears: your roster, other teams' rosters, free agents, waivers, the draft
  board, trade screens. It adds him as a line in the scenario you pick (or a new one).
- Your own players and other teams' players go in the same table.

### A2. The scenario table
One row per player added:

| Column | What it shows |
|---|---|
| Player | name, position, age, team, overall as you see it |
| Contract | his current deal (years left, cap hit) or "Free agent" / "Prospect" |
| **Move** (toggle) | your players: **Keep · Extend · Restructure · Cut · June-1 cut · Trade away · Let walk**; others: **Sign · Trade for · Claim · Draft** |
| Terms | filled in from your staff's estimate (the likely contract, the likely trade price), editable |
| Cap effect | this season and next season, before → after |
| Odds | whether the other side would agree, as a word (#24 likelihood ladder), for moves that need them |

Change a toggle and the summary updates at once.

### A3. The summary (top of the page)
Three things:
- **Cap by season** (this season and the next three): cap room and dead money, now → with the scenario.
- **Players by position:** how many at each position, now → with the scenario, with the starter's word (#24) where it
  changes and a flag where a position drops below what the depth chart needs.
- **Comp-pick forecast** (Rob 2026-11-22): next year's projected compensatory picks from #40's comp-pick projection,
  now → with the scenario, each with the player it's for and a likelihood word ("likely 4th for Jackson"); a line
  shows when a signing cancels one ("signing Reyes cancels the 4th for Jackson").

### A4. Several scenarios
- Each scenario is a tab with its own name; duplicate one to try a variation. Up to 5 (placeholder).
- A line that's no longer possible (he signed elsewhere, he got hurt) is flagged with the reason.

### A5. Make it real: queue or delegate
- **"Make it real"** turns each line into a **queued deal on your to-do list** (in date order: restructures and cuts
  before signings), each opening the right screen with the terms filled in (negotiation, Make a trade, the cut
  confirmation, the draft board).
- **Delegate per line or all:** each line has **Me / Delegate**, plus **Delegate all**. Delegated lines go to your GM,
  who works them within your delegation limits (#40) and reports back (done, failed and why, terms changed).
- Lines dated later (a June-1 cut, next spring's tag) wait on the to-do list until their date.

### A6. Fog
Every number is your staff's view, so a scenario can be confidently wrong if your staff are.

## Part B: screens
- **Scenarios page** (from Roster and from the cap screen): tabs, the summary, the table, Make it real.
- **"Add to scenario"** on player rows and pages everywhere.
- **To-do list:** queued deals from a scenario, grouped under its name.

## Soak checks
| Check | Target |
|---|---|
| Scenario vs reality | a line made real gives the same cap effect as shown (exact for your own contracts) |
| Delegated lines | the GM's results are within your limits and reported with reasons |

## Build notes
- A scenario = a list of player lines with a move and terms over a copy of the team's plan; recompute with #40's cap
  planner and #11's depth counts on each change. No side effects until Make it real.
- Export: scenarios, lines, summary. Headless first.

## Questions for Rob
1. **"Add to scenario"** on any player, yours or others'? _Recommend yes._
2. **The table with a move toggle per line** (A2's moves)? _Recommend yes._
3. **The summary shows only cap by season and players by position**? _Recommend yes._
4. **Make it real queues each deal for you, or delegate per line or all**? _Recommend yes._
5. **Up to 5 scenarios as tabs**? _Recommend yes._

**Dropped from the first draft (simpler, Rob 2026-11-22):** strength projections, picks and grades in the summary,
the three-way comparison, staff-suggested scenarios and the GM's plan as a scenario. Your staff's grade still shows
when a queued deal opens its screen (#72).

## Suggested backlog items
- **Pitching a plan to the owner:** take a scenario to the owner's review or a one-off talk (#15) to argue for budget
  or patience.
- **Multi-year team direction:** rebuild, retool or contend, read by your staff, delegated GM, the media and the
  owner's goals.
