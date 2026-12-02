# Group 8, M0: one person, one record (plan for Rob's decision)

_Management build session, 2026-11-26. A plan only: no code yet. From `docs/handoffs/group8-staff-career-brief.md` M0
and the one person model (#27 §0: a player who retires into coaching keeps his person layer; only the body becomes
history)._

## Where the code is today

- **Players and staff are two records**, each with its own id: players `P00123`, coaches, scouts and GMs `S0042`
  (an AI GM is a staff record). Agents are a third, `ag7`.
- **They already share most of the person layer in form:** the same 9 personality traits on the same list, the same
  mind traits by name (learning, adaptability, consistency, concentration, clutch), the same scheme knowledge.
  Preferences differ: players and coaches have separate lists that share five items (winning, money, market,
  climate, hometown); coaches add job security, control and scheme freedom.
- **A retiring player is deleted.** His season lines, awards and draft record are kept (his file), and so are his
  relationships (they're stored by id and never trimmed). His personality, mind traits, background and schemes are
  lost.
- **No code makes a player into a coach today.** The one path that tried (a retired player becoming an agent) never
  fires: it looks for players marked retired, and retirees are deleted instead.
- **Nobody is two things at once.** A person is either a player or staff, never both, so there is never a second
  copy to keep in step.

## The plan I recommend: keep his id, carry his person across once

1. **The coach keeps the player's id.** When a retiring player goes into coaching, his new staff record gets his
   player id (`P00123`), not a new `S` id. Everything stored by id keeps working without a change:
   - his relationships with players, coaches and you;
   - his season lines and awards (his file);
   - his retirement record and transactions;
   - anything group 8 adds (career history, reputation).

   Ids can't clash (different prefixes), and no code reads meaning from the prefix (checked).
2. **His person layer is copied across once, at retirement,** by one function. This is safe because the player
   record is deleted right after, so only one live copy ever exists.
   - **Kept as they are:**
     - age, name and origin (hometown, country, college: staff gain these fields);
     - personality, and his drift in progress;
     - the five mind traits;
     - scheme knowledge;
     - the five preferences both lists share.
   - **New for coaching:**
     - The three coach-only preferences are rolled from his personality, the way new coaches' are.
     - His job ratings start fresh (#27).
   - **Group 8's own pieces:**
     - his Aggression and Patience and the four sleeping coach tendencies wake up (M1, #95 T7);
     - every position group he played counts as his own (M2, #95 T8);
     - his career history gains its playing years (M2, #68).
3. **When it happens:** at retirement, and **only for the few #13's odds pick** (§7: base 4 %, raised by leadership,
   mental ratings, long careers and competitiveness, halved by low professionalism; 10–20 a season league-wide).
   Everyone else retires as today. A player picked joins the pool of unemployed coaches straight away, the way fired
   coaches already stay in the pool, and the carousel hires from there. Nothing has to hold a deleted player until
   hiring time.
4. **One shared block for what group 8 adds.** The new person-layer fields (the six tendencies, career history,
   reputation) go in one small block that players and staff both carry. They then exist once, in one form, and
   the copy at retirement carries the whole block. Existing fields stay where they are for now (see below).
5. **A lookup for any person:** one function that finds a person by id, player or staff. The person page (M4) and
   the tie screens need it.
6. **Optional, same change:** the "retired player becomes an agent" path uses the same id and copy, which also makes
   it work for the first time. It's small; say if you want it in.

**Cost:** small. One new header and source file (the shared block, the copy, the lookup), the retirement step in
franchise.cpp, a few lines in staff generation, plus tests: a retired player's ties, file and personality are the same
on the coach; a seeded league plays exactly the same until the first retirement that becomes a coach. It goes in
first in M2, where #13's inflow decides who becomes a coach; M1 adds the tendencies to the shared block.

## The alternative: one person table for everyone

A single `Person` record holding the person layer, which players and staff point to; the player and staff records
keep only body and job parts. This is the model written literally, but:

- it changes how about 40 source files read personality, mind traits, preferences and schemes (players are used in
  66 source files and 58 test files);
- every seeded league and soak would need rechecking for the move itself, before any group 8 feature.

It's roughly a group's worth of work and risk on its own, for no change you'd see in the game. The plan above can
grow into it later: the shared block is that table's seed.

## What I need from you

- **Yes to the recommended plan** (same id, one copy at retirement, a shared block for group 8's new fields), or
  the full one-table refactor instead.
- **The agent path** (item 6): in or out.

Two choices I'll make unless you say otherwise:
- the coach-only preferences are rolled at retirement;
- a player #13's odds pick joins the coaching pool at retirement, not at the next hiring window (most retirees don't
  go into coaching at all).
