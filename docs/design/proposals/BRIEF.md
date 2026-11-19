# Brief for proposal writers (internal; delete after the proposals are reviewed)

You are writing design proposals for Rob's American football management game: a fictional 32-team pro
league (the FLA). The sim is pure C++ (management code in E:\football\mgmt, on-field sim in E:\football\sim);
Unreal is presentation only. You write **design docs only** — no code, no edits to any other file.

## Read first (in this order)
1. `E:\football\docs\design\00-systems.md` — the **source of truth** for how every system works now. If a topic
   doc disagrees, 00 wins. Read all of it; your proposal must fit it.
2. `E:\football\docs\design\progression.md` — the most recent approved design. It is also the **model for the
   format and depth** of a proposal: principles, then concrete rules, tables, numbers marked as placeholders to
   tune, what you see on screen, what the AI does, soak checks, open points.
3. `E:\football\docs\design\proposals\00-implementation-order.md` — the groups and order.
4. The topic docs 00 cites for your items (01-league-and-world, 02-people, 03-building-the-roster,
   04-running-the-team, 05-locker-room-and-story, 06-owner-and-business, 07-playing-vs-managing,
   08-interface-and-tools, 09-ui-flow, all in E:\football\docs\design). Read the relevant sections, not just 00's
   summary.
5. Research, where it helps: `E:\football\docs\research\fm26-systems-review.md`,
   `E:\football\docs\research\genre-systems-review.md`, and other files in E:\football\docs\research.
6. Where your item extends something already built, look at the code and data (E:\football\mgmt\src,
   E:\football\data) so the proposal starts from what exists. Say what exists and what changes.

## Rules (Rob's, non-negotiable)
- **Be very careful and accurate.** Cite the doc and item for every existing rule you rely on (e.g. "04 A4",
  "00 §7", "progression.md §5d"). Never invent an existing decision. If docs disagree, say so in the proposal.
- **Never contradict an approved decision.** If you think one should change, put it as an open question for Rob,
  with your reasoning.
- **No real-league names**: no NFL / NFLPA, real teams, logos or real people. Real cities are fine. Use "the
  pro rules" / "the CBA" generically, as the docs do.
- **Principles to respect:** events change mood, never personality; team identity is earned, never declared;
  numbers for skill and quality scales, words for states, personality and categories (09 6g); own staff show
  numbers, other teams' staff show words; delegation never does anything stupid; no XP or spendable points;
  hidden numbers stay hidden; AI teams follow the same rules as the user; the sim stays free of Unreal; PC-first
  dense UI; avoid repetitive chores (meetings and dialogue only when something changed).
- Rob is the designer. **Recommend clearly** (one recommendation per choice, with a short reason) rather than
  listing options neutrally. Every number is a placeholder to tune — say so.
- **Open questions for Rob go inside the proposal**, in a final "Questions for Rob" section, each answerable in
  a line (give your recommended answer).
- Plain, concrete English. Short sentences. Tables where they help. No filler.

## Proposal format (one file per backlog item)
File: `E:\football\docs\design\proposals\NN-short-name.md` (NN = the backlog number, two digits).

```
# #NN Title — proposal

_Status: proposal for Rob's review (2026-11-18). Group G of the implementation order. Not current until approved._

## What exists today
(what the docs and code already say, with refs; what's missing or conflicting)

## Principles
## The design            (sections as needed: rules, numbers, tables)
## What you see          (screens, labels, reports; follow 09's layout rules)
## AI teams
## Interactions          (which other systems/backlog items it touches, and how)
## Soak checks           (if it has measurable outcomes)
## Build notes           (what changes in data / code, briefly, for the management session)
## Questions for Rob     (numbered; each with your recommended answer)
```

Write the file(s), then reply with: the file path(s), a 3–5 line summary of each proposal, and its questions
for Rob. Do not edit any file other than your own proposal file(s). Do not commit.
