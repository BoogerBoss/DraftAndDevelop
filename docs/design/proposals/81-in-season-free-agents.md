# #81 In-season free agents and tryouts — proposal

_Status: **approved by Rob 2026-11-22** (all four; the toggle named "Managed by: Me / Staff"; backlog #84 other
leagues). Revised with Rob's answers the same day (no cost, Monday recap,
tryouts set 50 % scouted, the emergency list as a default shortlist, Me / Staff on every shortlist). Next in group 6b
after #61. Not current until approved. Every number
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
- **Picked at the Monday recap** (always a stop; the game's injuries are known): up to **4 free agents** a week
  (placeholder), **no cost** (Rob: keep the budget clean). Your staff pick them from the emergency list unless you
  do. They happen that week, so you can sign before Wednesday's practice.
- **What it does: a quick, capped look** (Rob 2026-11-22). A tryout sets the player to **50 % scouted** (placeholder,
  to tune; #36's scouting %) if he's below it, at once. **Tryouts can't take him above 50 %**: a second tryout adds
  nothing. Beyond that takes scouting (a pro scout's assignment) or signing him. So in one day you get a fair idea of
  four players, never the full picture.
- **Also exact on the day:** his current shape (rust, fitness) and his measurables (#36).
- **It can lead straight to a signing** the same week, or keep him on the emergency list.
- **AI teams** run tryouts by need (#10's list), mostly after injuries, under the same cap; tryouts show in the
  transaction log and news ("worked out three linebackers"), so you can see who's shopping.

### A3. The emergency list: a default shortlist
- **A third default shortlist, "Emergency list"** (beside the free-agent and prospect defaults, 09 Shortlists): ready-
  to-sign free agents, about 2 per position group (placeholder), ranked by your staff's fogged value.
- **Every shortlist gets a "Managed by" toggle: Me or Staff** (Rob 2026-11-22; a change to 09's shortlists):
  - **Staff:** your staff keep the list up to date (add, remove, rank by your needs); you can look and pin a player
    so they keep him.
  - **Me:** only you change it. **Taking over a Staff list** is flipping it to Me: it keeps everything on it and the
    staff stop touching it. Flip it back and they carry on from there.
  - **Defaults:** the emergency list starts on Staff; the free-agent and prospect defaults and every list you make
    start on Me (the prospect board can be handed to your director of player personnel).
  - Tryouts and pro scouts' assignments can target any shortlist, Staff or Me.
- **When an injury leaves you short,** the injury report (#12's Saturday stop) shows the emergency list's top names
  for that spot with "sign now", beside the practice-squad call-up options; delegated, your staff sign by your rules.
- **AI teams** keep the same list internally (it replaces "sign the best free agent" with "sign the best one we know").

### A4. Futures deals
- **At season's end,** every team can sign pool players and its own practice squad to futures contracts for next
  season (real rule), by value and need, up to a roster limit; replaces the fixed count.
- You get one to-do at the end of your season with your staff's suggested futures signings, or delegate.

### A5. Display
- **Free agents tab:** the pool with weeks unsigned, rust word, ask trend, and "tried out by" (teams that worked him
  out, public).
- **Emergency list:** a default shortlist (Scouting → Shortlists), also on the depth chart's side panel and in the
  injury report; the **Managed by** toggle (Me / Staff) on every shortlist's header.
- **Tryouts:** chosen at the Monday recap (staff's picks shown, change any), and "Bring in for a tryout" on any free
  agent.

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
- Tryouts as a weekly action per team (up to 4, no cost): scouting % set to at least the tryout floor, never raised
  above it by tryouts; shape and measurables exact; AI by need.
- Shortlists gain an owner (Me / Staff); the emergency list as a default Staff shortlist from known value; replaces
  best_free_agent's full-knowledge pick for AI teams.
- Futures signings by value and need up to the limit.
- Export: pool fields, tryouts, emergency list. Headless first.

## Questions for Rob
1. **The pool changes weekly:** rust, a falling ask, older veterans retiring? _Recommend yes._
2. **Tryouts:** up to 4 a week, no cost, picked at the Monday recap, setting a player to 50 % scouted and never above
   it, plus exact shape and measurables? _Recommend yes._
3. **The emergency list as a default shortlist**, and **Me / Staff on every shortlist** (take over by flipping to Me;
   emergency starts on Staff)? _Recommend yes._
4. **Futures deals by value and need** with a to-do at season's end? _Recommend yes._

## Suggested backlog items
- **Other leagues:** a spring league and leagues abroad where unsigned players go to play and come back from with
  game tape (fictional names), a source of late bloomers.
