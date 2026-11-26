# #95 Coaching style slider — proposal

_Status: proposal for Rob's review (written 2026-11-26). Group 8 (or 10b with #35). Not current until approved. Every
number is a placeholder to tune._

## What exists today
- **Two coach traits** (04 T1): **Taskmaster** (more growth and discipline, more fatigue, friction with big egos) and
  **Player's coach** (morale up, discipline down). A coach has one, the other or neither.
- **Players' coaching-style preference** (05 S1): 1–20 importance with a direction (player's coach / disciplinarian).
- **Where style is read today (code):**
  - **Coach fit** (#87, room.cpp): the player's preference against the head coach's traits moves his tie with the
    coach ("His kind of coach").
  - **Fatigue** (#32): the practice coach's style multiplies practice fatigue (Taskmaster ×1.12, Player's coach ×0.92).
  - **Talks** (#88, talks.cpp): a Taskmaster head coach demands where another would rally.
- **#87 left a 1–20 slider to #35**, and #13 moved it here.

**Gap:** style is on/off. A coach is either a Taskmaster, a Player's coach or neither, so fit and fatigue jump between
three values, and two of the twelve coach traits are really one scale.

## Principles
1. **A tendency, not a rating.** Like players' playstyle sliders (#74), it says how he coaches, not how well.
2. **Replace, don't add.** One scale replaces the two traits, so coaches have one thing fewer.
3. **Every existing reader keeps working**, now on a sliding scale instead of three steps.

## The design

### C1. The scale
- **Style, 1–20, on every coach:** 1 = Player's coach, 20 = Taskmaster.
- **Generation:** a bell around 10. About 1 coach in 6 at each end (≤ 5 or ≥ 16), matching how often the traits are
  rolled today.
- **The two traits are removed** from 04 T1's list. Saves and generators map Taskmaster → 15–18, Player's coach →
  3–6, neither → 8–13.
- **Change over time:** it drifts slowly like personality (#27): a little with age, nudged toward his head coach's
  style while he's a young assistant.

### C2. Words (#24's two-ended ladder)
**Player's coach · Easygoing · Balanced · Demanding · Taskmaster**, shown on the coach page, the quick card and in
hiring. Your own staff show the number too (09 6b); other clubs' coaches show the word.

### C3. What it changes (the existing readers, now scaled)
| Reader | Today | With the scale |
|---|---|---|
| **Coach fit** (#87) | his preference vs three values | his preference vs the head coach's style: the further apart, the bigger the minus; the closer, the bigger the plus. Sized by how much the preference matters to him, as now |
| **Practice fatigue** (#32) | ×1.12 / ×0.92 / ×1 | ×0.92 (style 1) to ×1.12 (style 20), straight line |
| **Growth and discipline** (04 T1) | Taskmaster: more growth and discipline | a small growth and discipline lean toward the Taskmaster end, a small morale lean toward the Player's coach end, at about today's trait sizes at the ends and zero at 10 |
| **Talks** (#88) | a Taskmaster demands | the head coach's choice to demand or rally leans with his style (odds, not a switch) |

### C4. Hiring
The coach candidate's page shows how he'd fit **your room**: "Fits 31 players, clashes with 9", from their
coaching-style preferences. It reads only what exists.

## Not in scope
- A new rating or a new player preference.
- Assistant coaches' style affecting coach fit (only the head coach's, as now).

## Soak checks
| Check | Target |
|---|---|
| Coaches at each end (≤ 5, ≥ 16) | about 1 in 6 each |
| Average practice fatigue across the league | unchanged within 1 % |
| Coach-fit ties: share of players with a plus | about the same as today |

## Questions for Rob
See the condensed list sent 2026-11-26.
