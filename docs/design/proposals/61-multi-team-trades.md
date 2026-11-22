# #61 Multi-team trades — proposal

_Status: proposal for Rob's review (2026-11-22). Next in group 6b after #60 (dropped). Not current until approved.
Every number is a placeholder to tune._

## Where things stand
- **#40 (approved):** two-team trades only: Make a trade from any screen, a finder (8 partners × 3 packages), the
  trade block, incoming offers as to-do items, deadline-day and draft-day behaviour; "multi-team trades later (rare in
  the pro game)".
- **#9 (approved):** each team values a deal in its own view, with the cap planner pricing cap cost.
- **Real leagues:** three-team trades happen a few times a season at most, almost always because one team can't take
  the salary or wants a pick instead of the player on offer, so a third team takes the salary or turns the player
  into a pick.

## Principles
1. **Rare and for a reason:** a third team joins only to solve a problem the two-team deal can't (salary, a mismatch
   of what each side wants).
2. **Same rules as two-team trades:** every team must like its own part, in its own view.
3. **No extra screens:** a third column in Make a trade; the AI finds the third team for you if you want.

## Part A: the engine

### A1. What a three-team deal is
- Three teams, each sending at least one asset (player, pick, or cap relief by taking a contract) and each receiving at
  least one; any asset can go to either other team.
- **Three teams at most** (four-team deals are rare enough to leave out).

### A2. When the AI looks for a third team
- **Only when a two-team deal is close but blocked** (placeholders):
  - **Salary:** the receiving team can't fit the contract (#40's cap planner); a third team with room takes a
    contract for a pick (a "salary dump" leg).
  - **Wrong asset:** the selling team wants a pick or a position the buyer doesn't have; a third team swaps it in.
- The AI checks a few likely third teams (those with cap room and a matching need, #10) rather than every team.
- **Each team accepts by its own value** (#9): the deal goes through only if all three come out ahead in their own
  view.
- **Rate:** a handful a season league-wide at most (soak check).

### A3. You in a three-team deal
- **Make a trade:** "Add a third team" puts a third column on the trade screen; assets are dragged to whichever team
  receives them, and each team's verdict shows separately (likelihood words, as for two-team offers).
- **"Find a third team":** when your two-team offer is blocked for salary or by what they want, your staff suggest up
  to 3 third teams with a package each (the finder's method, #40).
- **Incoming offers:** an AI-built three-team deal reaches you as one to-do item showing all three legs.
- **Delegated GM:** may make three-team deals within your delegation limits (#40).

### A4. AI-to-AI
- AI teams build three-team deals the same way, mostly at the deadline and around the draft; they show in the news
  and transaction log as one deal.

## Part B: screens
- **Make a trade:** "Add a third team", three columns, a verdict per team.
- **Blocked offer:** "Find a third team" with suggestions.
- **To-do and news:** one item per three-team deal, all legs shown.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Three-team deals a season, league-wide | 0–3 |
| Why they happened | nearly all salary or asset mismatches |
| Each team's own value | positive for all three in every deal |

## Build notes
- Extend the trade structure to three parties with per-team in and out lists; acceptance = every team's own value
  above its bar.
- The third-team search runs only from blocked two-team deals (salary or wanted asset), over a short list of teams
  with room and need.
- Export the three-column trade and per-team verdicts. Headless first.

## Questions for Rob
1. **Three teams at most,** each sending and receiving at least one asset? _Recommend yes._
2. **The AI only looks for a third team when a two-team deal is blocked** by salary or by what each side wants?
   _Recommend yes._
3. **"Add a third team"** in Make a trade and **"Find a third team"** on a blocked offer? _Recommend yes._
4. **Rare:** a handful a season at most? _Recommend yes._

## Suggested backlog items
None: #62's trade logic pass already reviews this with everything else.
