# #81 In-season free agents and tryouts — proposal

_Status: proposal for Rob's review (2026-11-22). Next in group 6b after #61. Not current until approved. Every number
is a placeholder to tune._

## Where things stand (built on main)
- **The pool:** everyone unsigned after the cut-down stays a free agent; AI teams sign the best one at a position when
  a group falls below its minimum, cutting their weakest player if the roster is full. Game-day elevations from the
  practice squad cover single games.
- **Futures deals:** at season's end AI teams sign practice-squad players to futures contracts (a fixed count).
- **#45 (approved):** mid-season contracts count only the weeks left; minimums grow with the cap.
- **#58 (approved):** poaching, stashing, waiver claims.
- **#9:** a free agent's ask moves with the market.
- **Not designed:** how the pool changes through the season, tryouts (bringing players in to look at them), what
  scouts learn from a tryout, an emergency list for injuries, and how you see any of it.

## Principles
1. **The pool is real people losing time:** unsigned players get rusty, cheaper, and some retire.
2. **Tryouts buy knowledge, not players:** they cut the fog on a few players so your emergency signings are better.
3. **No chores:** your staff keep the emergency list and run tryouts unless you want to.

## Part A: the engine

### A1. The pool through the season
- **Who's in it:** players cut at the cut-down who cleared waivers, released veterans, undrafted players nobody
  signed, players coming back from injury.
- **Each week unsigned** (placeholders):
  - **Rust** builds (#32's rust): he plays below his ratings for his first games back, more the longer he waited.
  - **His ask falls** toward the minimum (#9's moving ask).
  - **Older veterans may retire** (odds by age and weeks unsigned; 02's retirement).
- **He chooses** among offers by #40's signing reasons, with **playing time now** weighing most mid-season.

### A2. Tryouts
- **Each week** (Tuesday) a team can bring in **up to 4 free agents** (placeholder) for a tryout, at a small cost from
  the scouting budget.
- **What it reveals:** his current shape (rust and fitness exact), his measurables on the day exact (#36), and a
  better read of his skills from the coaches watching (more scouting % on the fundamental track, #36).
- **It can lead straight to a signing** (the same day), or onto the emergency list.
- **AI teams** run tryouts by need (#10's list), mostly after injuries; tryouts show in the transaction log and news
  ("worked out three linebackers"), so you can see who's shopping.

### A3. The emergency list
- **Your staff keep a short list** of free agents ready to sign at each position group (placeholder: 2 per group),
  ranked by your staff's fogged value, refreshed by tryouts and scouting.
- **When an injury leaves you short,** the doctor's report (#12's Saturday stop) shows the list's top names for that
  spot with "sign now" beside the practice-squad call-up options; or your staff sign by your rules when delegated.
- **AI teams** use the same list idea (it replaces "sign the best free agent" with "sign the best one we know").

### A4. Futures deals
- **At season's end,** every team can sign pool players and its own practice squad to futures contracts for next
  season (real rule), by value and need, up to a roster limit; replaces the fixed count.
- You get one to-do at the end of your season with your staff's suggested futures signings, or delegate.

### A5. Display
- **Free agents tab:** the pool with weeks unsigned, rust word, ask trend, and "tried out by" (teams that worked him
  out, public).
- **Emergency list:** on the depth chart's side panel and in the injury report.
- **Tryouts:** a "Bring in for a tryout" action on any free agent; delegated by default ("Staff run tryouts").

## Soak checks
| Check | Target (placeholder; to source) |
|---|---|
| In-season signings per team a season | to source (real teams sign many) |
| Tryouts per team a week | 0–4, more after injuries |
| Rust on players signed after weeks unsigned | visible in their first games, gone after a few |
| Veterans retiring unsigned | some each season, mostly 31+ |
| Emergency signings vs practice-squad promotions | both common; promotions first when the player is ready |

## Build notes
- Weekly pool pass: rust, ask drift, retirement odds for unsigned players.
- Tryouts as a weekly action per team with a fog reveal (#36's tracks) and a cost; AI by need.
- Emergency list per team from known value; replaces best_free_agent's full-knowledge pick for AI teams.
- Futures signings by value and need up to the limit.
- Export: pool fields, tryouts, emergency list. Headless first.

## Questions for Rob
1. **The pool changes weekly:** rust, a falling ask, older veterans retiring? _Recommend yes._
2. **Tryouts:** up to 4 a week, revealing shape, measurables and a better skill read, leading to a signing or the
   list? _Recommend yes._
3. **The emergency list** kept by your staff, shown with injuries, used by AI teams too? _Recommend yes._
4. **Futures deals by value and need** with a to-do at season's end? _Recommend yes._
5. **Tryouts delegated by default**, with "Bring in for a tryout" when you want one? _Recommend yes._

## Suggested backlog items
- **Other leagues:** a spring league and leagues abroad where unsigned players go to play and come back from with
  game tape (fictional names), a source of late bloomers.
