# #41 Approval groups review — proposal

_Status: **approved by Rob 2026-11-24** (all six; Q6: a tab on a new Relationships screen). Body updated to the answers 2026-12-03 (proposal review). Group 7, after #87, #5, #7, #88, #8, #6. Every number is a
placeholder to tune. Built on #15 (owner), #87 (buy-in), #5 (relationships), #13 (staff mood, group 8), MG32 (fans)._

## Where things stand
- **Built (`culture.cpp approval_week`, `owner.cpp`):** five groups, 0–100 inside, shown as a 5-step word and an arrow
  (05 S7, #24). Each week:
  - **Owner** = his standing (#15; one writer, `owner.cpp`).
  - **Fans** = fan confidence (MG32; one "Fans" value, #24 Q3).
  - **Players** = the locker room's old buy-in number.
  - **Staff** = a stand-in formula (25 + half of buy-in + results).
  - **Media** = results, minus incidents, plus the PR director.
- **What they do today:** owner standing decides your job (#15); fans feed owner standing, revenue and home-field
  advantage (MG32); players, media and fans approval are read only by **owner goals** ("Win the media over"). Staff
  and media do nothing else.

## The problem
Two of the five are stand-ins, and three of the five do almost nothing. Since #87 and #5, the real things they should
read now exist: buy-in has a "you" line, and everyone has ties with you.

## Principle
**An approval group is a reading, not a new number** (one person model; labels describe, numbers act). Each group
reads one thing that already exists and is moved by its own system. #41 adds no new store, only what each group reads
and what it does.

## Part A: what each group reads
| Group | Reads | Moved by |
|---|---|---|
| **Owner** | his standing (built, #15) | results against expectations, goals, conduct, money (#15) |
| **Players** | **buy-in's "you" line** (#87): the room's ties with you, weighted by voice | promises (#7), how you treat them (#5), talks (#88), results against expectations |
| **Staff** | the **staff's ties with you**, weighted head coach ×3, coordinators ×2, others ×1 (#5's one model), plus staff mood once #13 is built | backing them (budget, contracts, hires they wanted), firing their colleagues, overruling them, results |
| **Fans** | fan confidence (built, MG32) | results, stars, direction (#80), prices, the stadium |
| **Media** | the **reporters' ties with you, weighted by reach** (#55): your beat writer ×3, national voices ×2, other beat writers ×0.5 (placeholders) | press answers (#88 C, #55), leaks (#63), incidents, results, access (talking to them or not) |

- **Players reads only your line, not the head coach's.** Buy-in is the room's belief in both; the approval group
  is what they think of **you**. A players' coach with a room that loves him and doubts you shows "Buy-in: Good ·
  Players: Low".
- **Staff before #13:** read from their ties with you only (no mood yet); #13's staff mood joins when built (its
  "influence-weighted mean of staff mood" becomes the tie and mood blend).
- **Media leaves the formula:** today's results-plus-noise target goes. Event reasons that fade, like morale (press
  answers, incidents, results each week), land on each reporter's tie with you (#55), and Media reads those ties, the
  same pattern as Staff.

## Part B: what each does to you
Effects are odds and nudges, never walls; each group acts through one or two channels so nothing double-counts.

| Group | Does | Doesn't |
|---|---|---|
| **Owner** | your job (built) | — |
| **Players** | how decisions land in the room (#87's buy-in already does this); **re-signing your own players** (their tie with you, #5, already does this) | nothing new: it's a window onto buy-in and ties |
| **Staff** | **coaches extending or leaving** (a Low staff listens to other offers, #16); **hiring:** candidates read it like a reputation ("coaches say he backs his staff"); owner standing's "staff harmony" line (#15) | on-field ratings (that's #13's mood, per coach) |
| **Fans** | owner standing, revenue, home-field advantage (built) | — |
| **Media** | **the tone of leaks and rumours** (#63) and how hard press questions are (#55); a small, slow nudge on **fans** (about a tenth of the gap each month); owner standing's conduct line (#15) | free agents, on-field |

- **Free agents' interest stays where it is:** team identity, preferences and players' ties (#5, agents reading
  clients, #42). No approval group adds a second channel.

## Part C: how it shows
- A **Relationships** screen (Q6) with tabs **How you're seen** · **Locker room** (#5's notable ties) · **Staff**
  (staff ties with you) · **Agents** (#42). **How you're seen** shows the five words with arrows (built), each with a
  **Why?** of its top + and − reasons (the #24 style, no numbers), linking to the tab behind it (Players → Locker room,
  Staff → Staff).
- Staff warn as a group nears Very low ("Two coordinators are unhappy with the budget cuts").
- **Owner goals read words, not numbers** (#24 Q8 already flagged "player approval {target}+").

## Part D: AI teams
Same readings for AI GMs. Their owner reads them the same way, so a GM with a Low staff and a Low media is more
likely to be fired (#16).

## Soak checks (placeholders)
- Each group spreads across all five words league-wide in a 20-season run; no group stuck at Neutral.
- Players approval and buy-in differ by at least one step on about a quarter of teams (otherwise the split adds nothing).
- Staff: teams at Very low lose more coaches to other teams; hiring candidates measurably prefer High-staff teams.
- Media: a GM caught lying or with many incidents reaches Low within a season; a quiet winner drifts up.

## Build notes
- `culture.cpp approval_week`: owner and fans unchanged; players reads #87's "you" line; staff reads #5's staff ties
  (and #13 mood later); media reads #55's reporter ties weighted by reach, with event reasons from #88, #55, #63,
  incidents and results landing on those ties.
- Remove the stand-in formulas for staff and media; the owner target already gone (#15).
- Exports: each group's word, arrow and Why? reasons; the Relationships screen's tabs.

## Questions for Rob
1. **Approval groups are readings, not new numbers:** each reads one existing thing (table A)?
2. **Players = what they think of you:** buy-in's "you" line, so it can differ from buy-in (which includes the head
   coach)?
3. **Staff = staff's ties with you** (head coach ×3, coordinators ×2, others ×1), plus #13's mood when built; effects
   on coaches leaving, hiring interest and the owner's staff-harmony line?
4. **Media as fading event reasons** (press answers, leaks, incidents, results; no injury-report lies, Rob 2026-11-24), with effects on leak
   and rumour tone, press questions, a slow nudge on fans, and the owner's conduct line?
5. **No approval group touches free agents** (identity, preferences and ties already do)?
6. **One "How you're seen" panel** with words, arrows and a Why?, and owner goals in words?

## Suggested backlog items
- **Media access:** how open you are with reporters (talk to them, shut them out) as a standing choice with
  trade-offs, with #55.
- **Coaching reputation across the league:** what coaches league-wide think of working for you (beyond your current
  staff), for hiring in long saves, with #16.

## Rob's answers (2026-11-24)
1–5. **Yes** to all: readings not new numbers; Players = what they think of you; Staff from staff ties (3/2/1) plus
   #13 mood later; Media as fading event reasons; no group touches free agents.
6. **Decided:** Rob asked whether "How you're seen" can be a tab under Relationships, or combined with it. Design
   recommendation: one **Relationships** screen with tabs **How you're seen** (the five groups) · **Locker room**
   (#5's notable ties) · **Staff** (staff ties with you) · **Agents** (#42); each group's Why? links to the tab
   behind it (Players → Locker room, Staff → Staff). **Rob: yes, a tab.**

**Refined by #55 (Rob 2026-11-24):** Media approval reads the **reporters' ties with you, weighted by reach** (your beat
writer ×3, national voices ×2, other beat writers ×0.5); the fading event reasons (press answers, incidents, results)
land on those ties. Same pattern as Staff.
