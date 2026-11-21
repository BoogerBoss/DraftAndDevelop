# Handoff: #9 AI valuation and #10 league moves and news (management)

_Written 2026-11-20 by the design session for the management session. Rob approved both today and asked for them to
be built. Read this whole file first. Same architecture, rules and logs as `fog-scouting-implementation.md` and the
earlier runs; where this file is silent, those apply. Work **without stopping for questions**: log every choice in
`ai-valuation-inferences.md` (question, choice, why, design reference, data or code), prefer choices that live in data
files, and continue._

## 1. Before you start
- **Wait until main has the fog merge.** The sim session is merging `mgmt/fog-scouting` into main now. Start when
  `git log main` shows that merge. Then, in your worktree, `git switch -c mgmt/ai-valuation main`.
- **Sources, in this order of authority:**
  1. `docs/design/proposals/09-ai-valuation.md` (approved 2026-11-20): every section, the soak checks, the build notes.
  2. `docs/design/proposals/10-league-moves-news.md` (approved 2026-11-20).
  3. `docs/design/proposals/11-succession-planner.md` **§1 only** (the projection engine). #11 is still under review:
     build the engine #9 and #10 need, **not** the Plan view, pencil marks or flags UI.
  4. `docs/design/proposals/24-wording-standard.md` (letters, likelihood words), `25` / `36` (fog, as built).
  5. `docs/design/00-systems.md` §13 and §16 (the folded summaries) and backlog #40, #44, #45, #53 for what is **not**
     in scope.
  6. Research: `docs/research/trade-patterns.md`, `fa-contract-prices.md`, `genre-systems-review.md` 13.x.

## 2. Milestones (in order)
**AV0: gap check.** Read the sources and list what the code does today against them (`trades.cpp`, `draft.cpp` pick
value, `free_agency.cpp`, `negotiation.cpp`, `World::value`, `philosophies.json`, the fog work's risk quantile,
`franchise.cpp`'s daily loop, `story.cpp` news). Write it at the top of the progress log.

**AV1: the projection engine (#11 §1).** Per player, role and season for 4 seasons: start from the team's own view,
growth from bands and curve hints, decline estimate, health, a widening band, and team control (under contract,
option, RFA / ERFA, tag possible, free agent). Each team's own fogged view. Cached weekly. Your one source for #9's r_y
and #10's needs list.

**AV2: player value (#9 §1–3).** The horizon weights, the GM's lean (his scale ± 2 owner), **this season's worth**
(games left × (0.3 + 0.7 × its playoff odds), the lost weight shared to Y2–Y4), the convex curve over **replacement
level**, cost per year and the chance to keep him, the **risk quantile** by aggressive ↔ cautious. You tuned the
quantile to 10th / 15th / 22nd in the fog work; #9 §3's 30th–50th are older placeholders. Keep yours unless the new
model needs a retune, and log it. Remove `winNowPerPoint` and the future-pick win-now shift. Keep today's **position
values** (#34 isn't ready).

**AV3: trades (#9 §4–6, §10).** Marginal team value on the roster after the trade, roster-slot cost, the **Day 3
pick-pile** discount (firsts and Day 2 always full; extra Day 3 picks × 0.9, 0.8, then 0.7), the **star floor** (two
best assets ≥ 50 %), picks priced from the original team's strength after the trade (spread of slots, chart average,
horizon factor), **conditional picks** at the AI's own P (clamped 5–95 %, listed condition steps), resends (same answer
for 7 days, a third identical offer annoys the GM), **losing a starter priced inside season worth** (in-season, the
replacement is only who it can get now), **young stars keep their price**, and the body-count rule counting players
it can get now (practice squad, affordable free agents with room).

**AV4: the free-agent market (#9 §7).** The market pre-pass (M from demand ÷ supply), the **moving ask** (falls 2 % a
day with no serious offer, 1 % with serious offers below it; rises 3 % a round per extra serious bidder up to 1.25 ×;
he signs at the end of the day with the best offer within ~3 % of his ask; late with no other bidder he can sign on the
spot), replacing the hidden bar. The **AI FA budget** by spends ↔ thrifty (~20 / 50 / 85 % of cap room, varying a
little by year), spent by value per dollar against needs, star appetite from aggressive and win-now.

**AV5: negotiation (#9 §8).** The agent's **inflated opening ask** pre-filled (tough +15–25 %, fair +5–10 %, quick
0–5 %, plus leverage), "Our valuation" band data, the `TalkState` per player–team per league year (rounds by agent
style ± relationship, the gap table, resends as lowballs, withdraws, cooling-off lengths, return with base − 1 rounds),
own player meeting current terms signs, the GM negotiation rating (fewer wasted rounds plus ~3–5 % price), the
delegated GM never more than 20 % under his believed ask.

**AV6: GMs as people (#9 §9).** The philosophy moves onto the GM staff record (migration: each team's philosophy
becomes its GM's); eight dimensions (seven 1–20 scales including draft lean, plus positional values); the
**analytics** scale's #9 meaning (production vs scouts' eye, steeper age curves, a flatter pick-chart blend); GM skill
(trades noise, negotiation, cap management, relationships); difficulty shifts AI GM and scout ratings only.

**AV7: the decision loop (#10 §1).** One loop for every AI team and the delegated GM: the weekly **roster audit**
builds one needs list from AV1 (holes now / next / later, cap trouble, surplus, dead weight); **every open channel is
valued with #9 and the best value wins** (the order only breaks near-ties); **no volume cap** (volume comes from needs,
prices and season worth); deadline buyers and sellers from season worth. Replace `need_gap`, `need_bonus` and
`neediest_group`. Where the #40 engine isn't designed (restructure maths, June-1 timing, tags), use today's code as the
"how" and log it; #10 owns whether, when and why.

**AV8: reasons and news (#10 §2–7).** `Transaction` gains `reason`, `decider`, `lean`, `line` (catalogue
`data/ai/reasons.json` with line templates; philosophy phrases use today's labels). News judged on **public profile**
(public letters, contract, honours, starter status) and relevance, never true ratings; headline / feed / log tiers;
rollups. Published injuries with **bending** (~1 in 10 listed players one step better; rarer two steps; never Out
listed healthy; more with stakes and a ruthless GM; less after being caught). **Being caught is only recorded** (an
event in the log); its relationship cost is backlog #53, not designed yet. Rumours from any real activity (trade talks
open or dead, shopped players, FA interest and visits, stalled extensions, holdouts, interviews, cut candidates) with
a likelihood word. Media **power rankings** (results with schedule strength, the public roster view, recent form, the
fading preseason expectation, a small seeded narrative lean). Export reason, decider and line; saves migrate forward.

**AV9: soaks.** Every soak check in #9 and #10, plus: each philosophy scale's top fifth visibly different from its
bottom fifth; deadline sellers by playoff odds; young stars traded by losing teams (0–2 a season, fair packages);
AI FA spend by spends ↔ thrifty; scripted haul trades accepted; negotiation exploit harness. Tune the placeholders and
record the final numbers in the progress log. 10- and 20-season runs.

## 3. Rules for this run
- Work only in your worktree on `mgmt/ai-valuation`. Never touch sim/ or unreal/; sim-side needs go in
  `docs/handoffs/sim-integration-notes.md`.
- Rob authorises a commit at the end of each milestone on that branch. Never push, never merge into main, never
  rewrite history, never commit build output.
- Every milestone ends with the build green, all tests passing and the reports and viewer regenerated. If something
  won't pass after a real effort, log it, make the smallest safe choice and move on. Don't skip silently.
- Keep `ai-valuation-progress.md` updated after every milestone so a fresh session could resume.
- Still ask before anything destructive.

## 4. Finish
Write `docs/handoffs/ai-valuation-review.md`: what was built per milestone, the soak results against the targets, the
inferences Rob should look at (most important first) and questions for Rob. Put a summary at the top of the progress
log. Then tell Rob in plain words where it stands.
