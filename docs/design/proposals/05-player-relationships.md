# #05 Relationships and memory — proposal (refreshed)

_Status: **approved by Rob 2026-11-23** (all seven questions; question 6 changed to full weight). Read with the group 7 overview
(`group7-locker-room-overview.md`); "morale" replaces "mood" (Rob 2026-11-22). Written 2026-11-18, **refreshed 2026-11-22, aligned with #87 on 2026-11-23** to fit what's been approved since
(#42's per-person relationships and word scale, #40's and #45's broken promises and roles, #82 and #60's "no
cheating mechanics", odds instead of hard blocks). Group 7, first item; #06 (upside and escalation), #07 (promises)
and #08 (mentoring) build on it. Not current until approved. Every number is a placeholder to tune._

## Where things stand
- **#42 (approved):** agents hold **per-person relationships** (with your GM and with you) on −100..+100, shown as
  words **Hostile · Wary · Neutral · Good · Close**, moving up and down with reasons and fading about a third a
  season. Not built yet.
- **Coaches** have likes and won't-work-withs (09 5h) shown on the coach page.
- **Players have groups, not pairs:** hierarchy tiers, 3–5 social groups, chemistry, QB–WR duos and line continuity
  (built, `locker.cpp`; tiers renamed Team leaders · Locker room voices · Core players · Low sway by #87). Morale spreads on the field only within a social group or from a player high in the hierarchy.
- **Morale** is dated reasons that fade (built, `mood.cpp`); events change morale, **never personality**.
- **"Playing with friends"** is a preference with no data behind it (`negotiation.cpp` returns 0, "not modelled
  yet").
- **Behavioural reputation** counts league-wide patterns (cuts the injured, breaks promises) into public tags; nobody
  remembers *who* or *when*.
- **Rob 2026-11-21:** a broken promise (#7) ruins that player's relationship with you, and a role offered in his
  contract (#45) that isn't kept aggravates him; both are remembered; if he's influential, trust issues spread (#6).
- **Missing:** named ties between players, between a player and you, any record that outlives a morale reason,
  practice fights.

## Principles
1. **One relationship model for every person.** Players, coaches, GMs, agents and you all use #42's model: one
   opinion each way, the same five words, the same reasons and fade. No second system.
2. **A memory is just a reason that lasts.** Every relationship change carries a dated reason ("cut the day after
   his knee surgery, 2029"); most fade within a few seasons; the heaviest last about 6 years. Nothing is permanent. No separate memory store.
3. **States, not personality.** Ties change how two people feel about each other; personality only sets how strongly
   someone reacts.
4. **Odds and prices, not walls.** A grudge lowers interest and raises a price; it never forbids a signing.
5. **No new on-field effects.** Ties act through morale, social groups, chemistry, negotiation and free agency.
6. **Same rules for AI teams.**

## Part A: the engine

### A1. Who has ties
- **Player ↔ player** (new).
- **Player ↔ you** and **player ↔ the team** (new): you as the decision-maker, the team as the franchise. A player's
  view of the team is what #42 calls "the player's feeling for your team".
- **Agent ↔ you, agent ↔ GM** (#42), **coach ↔ coach** (09 5h, moved into the same model).
- **Player ↔ coach:** the model holds it. **Coach fit** (#87) is a source now: his coaching-style preference against
  the head coach's style (Taskmaster, Player's coach, or neither). Other sources (played for him, benched by him) come
  with #13's staff loop. A coach's **Relationships rating does not act on these ties** (it builds chemistry between
  players, #87), so it never leaks into buy-in. (Question 3.)

### A2. The scale
- **−100..+100 each way, not mutual** (a player can resent a teammate who doesn't care), shown only as #42's words:
  **Hostile · Wary · Neutral · Good · Close**. One-sided ties read "X resents Y".
- **Only notable ties are kept:** each player keeps his strongest **4 good and 3 bad** player ties; the rest fall back
  to Neutral.

### A3. How ties form (placeholders)
| Source | Change |
|---|---|
| Same college with overlapping years | starts at +30 |
| Countrymen while a minority on the team | starts at +25 |
| A season in the same social group | +6 |
| A season as a QB–WR duo or on a line that stayed together | +8 |
| Mentor and mentee (#08) | +4 a season, +10 if it ends well |
| A title together | +20 → +15 → +10 → +5 → 0 (gone after 4 years) |
| A practice fight (A5) | +20 (clears the air) or −20 (deepens) |
| Competing for one starting job | −3 a month for the one losing out, more with ego |
| Personality clash in the same room or group (work ethic or professionalism far apart) | −2 a month |
| Publicly criticised by him (#06) | −25 for the target |

**Fade:** apart (not teammates), good ties fade about 5 a season and bad ones about 3, toward Neutral. **Nothing is
permanent** (Rob 2026-11-23): the heaviest reasons follow a year-by-year schedule (A4) and clear in about 6 years.

### A4. What you do to players (ties with you and the team)
**Data list** (reasons on the player ↔ you and player ↔ team ties; weights placeholders):

| Reason | Change | Fades |
|---|---|---|
| Cut while **seriously** hurt: expected out **6+ weeks** at the cut (the doctor's shown estimate), on IR, season-ending, or within 4 weeks of surgery | −40 | −40 → −30 → −20 → −15 → −10 → −5 → 0 (gone after 6 years) |
| ... with an injury settlement | −20 | −20 → −12 → −6 → −2 → 0 (4 years) |
| Cut while **moderately** hurt: expected out 2–5 weeks | −15 | −15 → −8 → −3 → 0 (3 years) |
| ... with an injury settlement | −8 | −8 → −3 → 0 (2 years) |
| A promise broken after he met its condition (#07) | −40 | −40 → −30 → −20 → −15 → −10 → −5 → 0 (gone after 6 years) (Rob 2026-11-23) |
| Any other promise broken (#07) | −25 | −25 → −12 → −6 → −2 → 0 (gone after 4) (Rob) |
| A role offered in his contract not kept (#45) | −15 | over a few seasons |
| Traded while tagged Not for sale or Untouchable | −15 | over a few seasons |
| Tagged a second or third time | −8 | over 3 seasons |
| An extreme lowball that ended talks | −8 | over 3 seasons |
| Fined or called out publicly | −8 | over 3 seasons |
| His close friend cut while seriously hurt or traded against a promise | −8 | over 3 seasons |
| Drafted him, gave him his first start | +8 | over 3 seasons |
| Promise kept (#07) | +20 | +20 → +10 → +5 → +2 → 0 (4 years) |
| Extended early, or stood by him through a major injury | +20 | +20 → +10 → +5 → +2 → 0 (4 years) |
| Traded him on request, or let his agent seek a trade (#06) | +8 | over 3 seasons |
| A title together | +30 | +30 → +25 → +20 → +15 → +10 → +5 → 0 (6 years) |

- **Cut while hurt, by severity (Rob 2026-11-23):** a minor injury (out under 2 weeks: a rolled ankle, day to day)
  is an ordinary cut, no hurt reason. A serious one lasts about 6 years (the schedule above). Thresholds approved (Rob 2026-11-23), numbers
  placeholders.
- **Injury settlement (Rob 2026-11-23):** the cut screen offers **"Cut with an injury settlement"** for a moderate or
  serious injury. The offer is his weekly pay × the doctor's shown weeks out (you may offer more weeks); his agent
  accepts by odds (your weeks against his own view, his and his agent's ties with you, financial ambition); if he
  refuses you offer more, cut without it, or keep him on IR. The money is dead cap this season on top of the cut's
  normal dead money; he becomes a free agent. **Effect:** a serious cut becomes **−20 on a 4-year schedule**
  (instead of −40 forever), a moderate one −8 fading; his close friends don't react; his agent's tie with you gets a
  small plus (#42). **You can't re-sign him** until the settlement weeks plus 6 have passed (no cut-settle-re-sign
  cheap; a probe for #85). AI teams settle by GM personality (#44). The cut dialog shows dead money, the settlement's
  cost and the effect on his tie and the room as words.
- **Personality shapes the size:** bad reasons hit harder with low resilience; good ones count more with high
  loyalty.
- **You and the team:** each reason goes on both ties. If you're fired and hired elsewhere, players remember **you**
  at **full weight** (Rob 2026-11-23: the decisions were yours); the team's tie stays with the team too. AI GMs work the same way.
- **His agent** counts his clients' ties with you at a quarter weight (#42's "clients' view counted"), so a cut-while-
  hurt costs you with every client of that agent.
- **One event, two parts (#87):** each thing you do to a player has a short **morale** part (the sting, fades in weeks)
  and a lasting **relationship** part (this table), sized together so neither carries the full weight.
- **Spreading (Rob, #7):** when a Team leader's or Locker room voice's tie with you drops, his friends and the players
  in the tiers below take a smaller hit (**trust spreads trust**, kept apart from morale spreading morale, #87 F4);
  how far it spreads is #06's design.

### A5. Practice fights
- **On contact days only** (shells and full pads), in camp and in season.
- **Who can fight:** teammates with a Wary or Hostile tie, and hot heads (low professionalism or high ego) with the
  man across from them in drills or a rival for their job. Most teams have a handful of such pairs.
- **Odds per pair per contact day:** base 1 %, raised by a bad tie (Wary ×2, Hostile ×4), low professionalism, high
  ego, an unhappy player, high practice intensity and camp (×1.5); lowered by the head coach's Influence. **After a
  fight the pair cools off:** their odds drop sharply for a few weeks (instead of a fixed cap).
- **Outcome odds:** clears the air 35 % · deepens it 50 % · escalates 15 % (a fine under the code of conduct, a small
  chance of a minor injury through the normal injury rolls, a leak to the media if either player or a weak PR director
  lets it out). Shifted by both players' professionalism and the head coach's Influence.
- **You decide only when it escalates:** Fine the instigator · Fine both · Let it go · Address the team (delegable to
  the head coach).

### A6. What ties change (placeholders)
| System | Effect |
|---|---|
| **Morale** | "Friends on the team" (+1 per Good or Close friend, up to +3, × his friends preference); "Shares a room with X" (−2 for a Hostile tie in his room or group, −1 elsewhere); "Lost a friend" (−2, 8 weeks) when a close friend is cut or traded; "Remembers when…" (a fresh reason when he rejoins a team, or sees it do to someone else what it did to him) |
| **The friends preference** | finally has data: friends on the roster |
| **Social groups** | friends lean together, Hostile pairs apart, so the existing spread rule needs no change |
| **Chemistry** (#87) | a Hostile tie between two players **stalls that pair's** chemistry growth |
| **Buy-in** (#87) | buy-in **is** the room's voice-weighted average of players' ties with the head coach and with you |
| **Free agency and re-signing** | his tie with the team and with you moves his interest and his ask (#42's hook: Close −4 %, Hostile +6 %, plus about ±5 % for strong reasons); friends on a team raise interest; a Hostile teammate there lowers it **sharply (odds, not a wall)**; "wants X back": letting a Close friend go raises his ask a little |
| **Trades** | no veto (only a no-trade clause blocks a trade); arriving where a Hostile teammate plays adds the "Shares a room" reason |

### A6b. Voices and ties (the four links, from the group 7 overview)
Standing never comes from a tie (#87's formula only); ties change what a high-standing player's feelings **do**:
1. **Leaders take sides:** a Team leader who is Hostile with a teammate cools his social group toward that teammate
   (a small negative reason on their ties, weighted by the leader's voice).
2. **"On the wrong side of X":** a Core player or Low sway player with a Hostile tie to a Team leader gets a morale
   reason and drifts out of the leader's group (toward a loner).
3. **Leaders keep the peace:** a Team leader in the same room as a feuding pair lowers their fight odds and raises
   "clears the air" (A5), by his professionalism.
4. **Broken promises spread down the tiers:** a broken promise to a Team leader or Locker room voice spreads a smaller
   lasting reason to the tiers below him and to his friends (the spreading line in A4).

### A7. What you know (fog)
- **Your players' ties with each other:** your staff's read, as accurate as their morale estimates; fights, criticism
  and leaks reveal a tie at once.
- **Their ties with you and the team:** you always see the reasons (you were there); the size never as a number.
- **Other teams' players:** only what's public (leaked fights, public criticism, college and country) and what your
  pro scouts pick up.

### A8. Staying clear of the Nemesis patent
Warner Bros' patent on enemies who remember encounters with the player and rise through a hierarchy runs to about
2035. This design avoids its pattern: **no avatar and no encounters** (ties come from front-office decisions and
teammates' lives); **nobody gains rank, ratings or power from a tie**; **no generated rivals** brought back to oppose
you; **the same rules for every team**. A legal check before build is still recommended.

## Part B: screens
- **Player page → Personality and morale:** **Relationships** (his notable ties as words with their reasons and
  dates) and **With us** (his tie with you and the team, with its reasons: "you gave him his first start, 2027 · you
  tagged him twice, 2030").
- **Coach page → Career and relationships:** unchanged, now from the same model.
- **Team → Locker room:** a **Relationships** view of the notable ties on your roster, filters "Bad ties only" and
  "Starters only".
- **Negotiation and free agency:** "what matters to him" gains lines ("Doesn't get on with R. Okafor", "Wants to play
  with his college teammate", "Remembers being cut after his knee surgery").
- **Practice:** fights in the Saturday practice report and a rolled-up line ("2 scuffles this week"); an escalated
  one as a decision.
- **News:** leaked fights, public criticism, "faces the team that cut him".
- **No new weekly clicks.**

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Practice fights per team a season | about 3–6, most in camp; escalations about 1 or fewer |
| Notable ties per player | about 1.5–3 good, 0.3–1 bad; Hostile pairs on a roster 0–3 |
| Free agents who pass on a team because of a Hostile teammate | rare (about 2 % of decisions) |
| Agents' ties with teams | most near Neutral; no runaway Hostility |
| Hostile pairs sharing a social group | near zero |

## Build notes
- Extend #42's relationship store to every person pair (player, coach, GM, agent, you, team), with dated reasons,
  a fade per reason (ordinary fades and year-by-year schedules for the heaviest); data lists for sources and reasons.
- Ties into `locker.cpp`'s group similarity, `negotiation.cpp`'s friends fit and interest, morale reasons, the
  practice day for fights; reasons from the transaction log (cuts, trades, tags, promises, titles).
- Exports for the player page, locker room and negotiation lines. Headless first; needs #42's store.

## Questions for Rob
1. **One relationship model for everyone** (#42's, same five words), with memories as lasting reasons on it rather
   than a separate store? **Approved.**
2. **Ties not mutual** (he can resent a teammate who doesn't care)? **Approved.**
3. **Player ↔ coach ties:** the model holds them now, their sources come with #13's staff loop? **Approved.**
4. **A Hostile teammate lowers a free agent's interest sharply but never blocks the signing** (was a hard "won't sign
   while X is here")? **Approved.**
5. ~~Three reasons never fade~~ **Nothing is permanent (Rob 2026-11-23):** cut while seriously hurt, a promise broken after he met its condition and a title together last about 6 years on year-by-year schedules (A4)?
   **Approved.**
6. ~~Half weight~~ **Players remember you at full weight** if you move to another team (Rob 2026-11-23).
7. **Practice fights** in camp and in season, with a cool-off after a fight instead of fixed caps? **Approved.**

## Suggested backlog items
None new: player-vs-player rivalries across teams stay parked; #53 (injury-report integrity) and #13 (staff loop)
use this model when designed.
