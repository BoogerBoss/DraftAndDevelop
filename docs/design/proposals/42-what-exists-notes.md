# #42 Agents as people — what exists (facts brief, 2026-11-21)

Facts only, for writing the #42 proposal. "Main" = `main` (d99a914). "Branch" = `mgmt/ai-valuation` tip cad775e
(not merged; also checked out in `.claude/worktrees/topics-1-2`). Branch paths read with `git show cad775e:<path>`.

## 1. What an agent is in code today

- **Main: nothing.** No agent struct, id, name or relationship. Agents appear only in comments and in the reputation
  data's wording (`data/contracts/reputation.json:4` "Tags change agents' demands").
- **Branch: a hash, not a person** (AV5, #9 §8):
  - `agent_of()` branch `mgmt/src/negotiation.cpp:602`: `"agent" + hash("agent/" + playerId) % talks.agents`, so
    ids run `agent0`..`agent39` (`data/contracts/negotiation.json:85` `"agents": 40`). The client list is implicit
    (whoever hashes to the same id); nothing is stored, it never changes, and rookies and veterans get agents the same way.
  - `agent_style()` :607: hash of the agent id against `styleShare` quick 0.25 / fair 0.50 / tough 0.25 (json:85).
  - No name, no ratings, no personality, no preferences, no age or career. Not exported (`franchise_export.cpp`
    has no agent field) and not on any screen.
- **Person model:** `Staff` (`mgmt/include/footballmgmt/staff.h:63`) is the only non-player person (24 ratings, 9
  personality traits, preferences, mind traits). Agents aren't in it. Design says they should be: 00-systems.md:16–22
  ("every person — player, coach, scout, executive, agent, owner, media — shares one person layer"); #27 (approved)
  `proposals/27-traits-alignment.md:69` gives an agent the job ratings **Negotiation** and **Relationships**.

## 2. Where agent style / relationship changes behaviour (branch only)

All settings in branch `data/contracts/negotiation.json:84–96` (`talks`). Code in branch `mgmt/src/negotiation.cpp`.

| Behaviour | What the code does | Numbers |
|---|---|---|
| Opening ask (:624) | real ask × (1 + inflation by style + leverage); pre-fills the form | inflation quick 0–5 %, fair 5–10 %, tough 15–25 % (uniform per player/team/season hash); leverage +3 % contract year, +3 % star (overall ≥ 85), + FA market factor − 1 for free agents |
| Relationship in the ask | **none** (the #42 hook is unbuilt) | — |
| Base rounds (`talk_state` :657) | style + relationship + GM rating | quick 2 / fair 3 / tough 4; +1 if rel ≥ +1, −1 if rel ≤ −1; +1 if your GM's negotiation ≥ 16; min 1 |
| Concession per round (:731) | ask moves toward his real price by a share | quick 0.50 / fair 0.35 / tough 0.20, + 0.01 × (GM negotiation − 10), clamped 0.05–0.9 |
| Gap bands (:705–716) | close ≤ 5 % (0 rounds first time, then 1), counter ≤ 20 % (1), lowball ≤ 35 % (2), insult > 35 % (leaves 1 round); a resend or a step down = lowball | — |
| Lowball (:719) | ask +2 %, **agent relationship −1**, `hard_ball` reputation event | floor −2 |
| Insult (:725) | ask +4 %, **relationship −2**, `hard_ball` | — |
| Walk / cooling-off (:741, `cooling_days` :589) | out of rounds → walks; returns with base − 1 rounds; leaks a rumour | extension 28 days (or to season end), FA daily rounds 2 days, opening day 1 day, window: rest of it |
| Withdraw (:753) | a used round, interest drop one step | — |
| AI / delegated GM (`ai_extend` :761) | same talks; reads the ask with noise | readNoise 8 % × (20 − rating)/19, openCut 3 % + 0.2 %/rating pt, maxUnder 20 %, maxRounds 6 |
| Callers | `ai_extend` from holdouts (:379), `ai_resign` (:417), core extensions (:457), room extensions (:521) | — |

Not touched by agents anywhere (main or branch):
- **Free agency:** no caller of `submit_offer` / `talk_state` in branch `free_agency.cpp`; FA uses its own moving
  ask (AV4). **Verbal fall-through is a flat 5 %** (`data/contracts/free_agency.json:39` main; :57 branch),
  `free_agency.cpp:268` main. "Close to deciding" agent reveal: not built.
- **Holdouts:** player traits only (`negotiation.json:38–39`: market/cap hit ≥ 2.0, overall ≥ 82, ≤ 2 years left,
  financial ambition ≥ 14, accrued ≥ 3; hold-out vs hold-in by ambition ≥ 17 and professionalism ≤ 8), main
  `negotiation.cpp:346`. On the branch the team's 85 % pay-him chance goes through `ai_extend` (so style matters there).
- **Trade requests:** unhappy 3 weeks and trait ≥ 12 (`data/locker/room.json:47`; `mgmt/src/locker.cpp:188–199`). No agent.
- **Rumours:** branch `add_rumour` fires from activities, not from agents: talks stalled (chance arg 0.2,
  negotiation.cpp:748), holdout (0.7, :390), FA interest (0.5, free_agency.cpp:163); leak table branch
  `data/ai/reasons.json:60` (extension_stalled 0.5, holdout 0.6, fa_interest 0.15, trade_talks 0.25, shopping 0.05).
- **Rookie deals:** slotted, quick action, no talks; can't extend before `rookieExtensionAfterYears` (main
  `negotiation.cpp:186`). **UDFA:** `udfa_contract` main `contracts.cpp:319`, bonus random $5K–25K
  (`data/contracts/figures.json:28`). No agent in either.
- **Flexibility** (hidden floor) is the player's: base 4 % + 0.3 %/loyalty pt − 0.3 %/financial ambition pt
  (`negotiation.json:25`; main `negotiation.cpp:224–228`).

## 3. Relationship, credibility, reputation tracking

- **Agent ↔ front office (branch only):** `World::agentRelation` map `"agent|team"` → int −2..+2 (branch
  `world.h:538–547`). Default when unset (`agent_relationship` :615): +1 if the GM's **relationships** rating ≥ 16,
  −1 if ≤ 4, else 0 (json:94–95, AV6). Keyed by **team, not GM person**: once written it stays when the GM changes.
  **Only ever goes down** (lowball −1, insult −2); no recovery, no decay, no positive events, never reset.
  Words: #24 attitude ladder High / Low (#9 Q12, 09-ai-valuation.md:473).
- **Credibility (main):** per team, `Reputation.credibility` 0–100, start 60 (`contract_types.h:82–86`); promise
  kept +4 / broken −12 (`negotiation.json:31`; `negotiation.cpp:313–341`). Promises in an offer are worth
  start 5 % / no-trade 4 % / extension 3 % × credibility/100 off the ask (`negotiation.cpp:143–148`).
  **Agents don't see it separately**: no per-agent or per-player credibility.
- **Behavioural reputation (main):** 11 public tags, rolling 3 seasons (`reputation.json:6–18`), each with an `ask`
  share (e.g. breaks_promises +5 %, pays_own −3 %, hard_ball +2 % at 6 events) applied in `player_ask`
  (`negotiation.cpp:134–136`). `hard_ball` also fires on any offer < 85 % of ask (main :238).
- **Player ↔ team:** only preference effects — loyalty (original team discount, 0.08) and others
  (`negotiation.json:6–19`); mood level feeds holdouts. No relationship store (#05 not approved).
- **GM negotiation rating:** price ±6 % (`gmSkill` 0.06, json:23; `negotiation.cpp:139`).

## 4. What the design already decided

- **03 #24** (03-building-the-roster.md:59): "agent demands and mood adjust it … Agents as people later".
  **03 R4** (:197): patterns → "agents' demands". **03 R2** (:190, :217): agent spreads tags; trading a Not-for-sale
  player costs credibility "most of all with that player and his agent" — **superseded by #40** (trade tags carry no credibility cost).
- **02 E1–E5** (02-people.md:458–464): not about agents except **E3** "back-channel feelers through agents carry no
  risk; actual negotiation does" and **E4** "Poisoning the water" (leaking interest, planting rumours) nice-to-have;
  **E5** AI does it too. 02 P9 (:133): business rating **relationships** covers "agents, GMs, FA appeal, media".
- **09 5a** (09-ui-flow.md:349–383): you negotiate with the agent, "the player's preferences drive what he wants;
  the agent is the voice and the style". Agent block: name, style, rounds left, gap meter. Agents "lightweight now":
  **name, style** (sets base rounds, how hard he pushes, **guarantees vs total money**), **relationship score with
  your front office**; one agent represents several players. "**Later:** bundling clients, agent-driven holdouts,
  steering free agents to favoured teams." Lowballs **and broken promises** hurt the agent relationship (:370).
- **09 5f** (:474–493, :508): verbal fall-through by rival gap, personality, **agent style**; breaking one costs player
  and agent reputation; "Close to deciding": agent may reveal a rival figure (by style and relationship; inflated by a
  hard-bargaining agent); over-committed acceptance that falls through hits the agent relationship. 09 6a contract tab
  shows the agent (:673); agent style is shown in words (:854); agent lines only when there's news (:864).
  Coach hiring: "Lightweight agents as in 5a" (:629).
- **#9 §8** (09-ai-valuation.md:284–335, approved): inflation numbers; "Later it also reads the agent's relationship
  with your front office and the player's with your team (#42)"; Q14 (:479) "#42 adds the relationship hooks".
  Rob note (:285): agents may state demands in their own numbers ("about $3M higher signing bonus").
  **§9** (:352): GM relationships = "rumour accuracy and agent relationships".
- **#40** (approved): verbals fall through by gap, personality and agent style, not flat 5 % (:121–123); "Teams he's
  considering" fogged by "the agent's openness" (:124); **permission to seek a trade: his agent shops him** (:164);
  tampering later (#60).
- **00-systems backlog #42** (00-systems.md:840–843): styles, client lists, relationships, shopping clients, leaking
  rumours; inflation hooks to agent ↔ front office and player ↔ team "(loyalty, happiness, #5)".
- **#05** (not approved; 05-player-relationships.md:166–172, Q7 :295): an agent holds all clients' memories at ¼
  weight; **relationship score = sum of those memories** (replaces a separate number); memories of the decision-maker
  follow him at ½ weight (Q6). **#06** (not approved; :137, :146–160): holdout stage 2 "his agent goes public";
  permission to seek a trade: agent brings offers with a contract agreed in principle, at For-sale prices.
  **#07** (not approved; :99, :171): broken-after-met promise = Defining bad memory shared with his agent.
- **#36** (approved): FA talks reveal preferences (`free_agency.cpp:147, :173` `scouting_fa_talk`); no agent role.
- **#55** media as people (00:920): reporters break rumours and remember leaks. **#60** tampering (00:940): cost
  "relationships first, then league penalties".

**Conflicts / gaps**
1. Relationship store: code's per-`agent|team` int vs #05's "sum of clients' memories" (unapproved) vs #05 Q6 "follows
   the decision-maker"; code keys by team, so a new GM inherits the agent grudges.
2. Relationship is one-way (down only, no recovery, no positive source) — 09 5a's broken promises, failed verbals and
   over-commit hits aren't wired; keeps_word / pays_own don't help.
3. Opening ask ignores both relationships (the #42 hook) and player ↔ team (no #05 store yet).
4. Style's "guarantees vs total money" (09 5a) not in code; waits on #45.
5. Opening-day cooling-off: #9 §8 says 6 hours, code 1 day (FA steps in days; #40 adds hours).
6. 09 5a "a close offer earns more rounds" vs code: first close costs 0, it doesn't add one.
7. FA bypasses talks entirely; agent style has no FA effect (verbal flat 5 %).
8. Agents aren't persons (no names, ratings, career); 40 is a placeholder; no client-list cap or churn (players never
   change agent; rookies get agents by hash).
9. Rumours aren't sourced to anyone; #9 §9 "rumour accuracy" from GM relationships, #55 media, E4 planting rumours and
   "agent leaks" overlap and need one owner.
10. Credibility is team-wide only; no per-agent memory of promises.

## 5. Branch vs main

- Main has **no** agent code. Everything in §2–3 under "branch" (agent_of/style/relationship, `agentRelation`,
  `TalkState`, `opening_ask`, `our_valuation`, `submit_offer`, `withdraw_offer`, `ai_extend`, talks json, rumours,
  GM relationships seeding) arrives with AV5/AV6/AV8 (commits 2abc545, e4e6df7, 8d62752). Diff:
  `negotiation.cpp` +294 lines, `free_agency.cpp` +187, `negotiation.json` +37 (talks block), `free_agency.json` +34.
- Same on both: credibility, promises, reputation tags, holdouts' triggers, flexibility, verbal 5 %, trade requests.
- Tests: branch `mgmt/tests/test_valuation.cpp:466–550` (insult leaves 1 round, walk, cooling, return with base − 1,
  relationship < 0 after; resends = lowball; exploit harness; AI extend).

## 6. Real-league facts in the repo

- **None found** on agent counts, clients per agent, the 3 % fee cap or certification (`docs/research`,
  `docs/reference` searched). Needs research if wanted.
- Related repo notes: FM intermediaries, commission capped at 10 %, "ask agent about market interest"
  (`docs/research/fm26-systems-review.md:101`, :106 agents with personalities; ranked item 8 :154 permission to seek
  a trade). Favours owed to you: "an agent owes you for taking a problem client → first look or skips a holdout"
  (`docs/research/genre-systems-review.md:290–295`, status MISSING). Permanent memories agents quote back (:242).
