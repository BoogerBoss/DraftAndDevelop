# #05 Player-to-player relationships and memory — proposal

_Status: proposal for Rob's review (2026-11-18). Group 7 of the implementation order. Not current until approved.
Designed together with #06 (locker-room upside and escalation); the two share the relationship store, the
memory store and the storyteller hooks._

## What exists today

**Docs**
- **Coaches have relationships** (09 5h; 00 §7): people he likes (his tree, former colleagues) and people he won't
  work with; liked hires help harmony, disliked ones cause friction; shown on the coach page's "Career and
  relationships" tab (09 6b).
- **Players have groups, not pairs** (05 S4, S4b, #6; 00 §12): hierarchy tiers, 3–5 social groups, chemistry,
  QB–WR duos and O-line continuity. Mood spreads on the field **only within a social group or from a player high in
  the hierarchy** (05 L4, Rob 2026-11-18).
- **"Playing with friends" is a preference** (05 S1: "college teammates, countrymen"; 00 §6), 1–20 importance.
- **Parked:** "playoff grudges later" (05 #6, S9); player-vs-player rivalries are "Later" (05 v1 scope); stress and
  break events "later" (02 #18, 05 #9, S9).
- **The player page already has a slot for this:** Personality and morale tab = "traits, character, morale and its
  reasons, **relationships, mentor**, locker-room role" (09 6a). Relationships are shown as **words** (09 6g).
- **Behavioural reputation** (03 R4; 00 §13) counts league-wide patterns (cuts the injured, breaks promises, lets
  stars walk…) into public front-office tags. It has no named, personal record: nobody can say *who* was cut or
  *when*.
- **Agents** (09 5a): name, style and a **relationship score with your front office**; lowballs and broken promises
  hurt it.
- **Principle:** events change mood and behaviour, **never personality** (00 §6; 02 2b #19; 05 pass 2).

**Code (mgmt)**
- `locker.cpp`: tiers, groups (similarity from side, age, college, tenure, personality, minority country), captains,
  leader pull, troublemakers, trade requests, chemistry, buy-in, atmosphere. No pairwise data.
- `negotiation.cpp` line 68: the `friends` preference returns 0 — **"not modelled yet"**.
- `roster.cpp` line 162: cutting an injured player logs the `cuts_injured` reputation pattern (a count only).
- `culture.cpp`: team-vs-team rivalries (pair-keyed intensity). No player rivalries.
- **Agents are not in the code yet**; nor is personality drift (only preference drift, `player.cpp`).

**Research:** named likes and dislikes drive refusals (JA2/JA3, genre-systems-review 6.2); grudges needn't be
mutual and form more between opposite personalities (Dwarf Fortress, 12.1); memories that events quote back (CK3,
12.3); practice fights that bond or deepen a rift (RimWorld, 10.2). The review's ranked #1 gap is this item, with
the note "one relationship store feeds 'won't sign while X is here', grudges and practice fights".

**Missing:** named player ties, any record that outlives a mood reason, practice fights, the friends preference.

## Principles
1. **One relationship store for people.** Player–player ties are new; coach–coach ties (09 5h) move into the same
   store with the same words. Player–coach ties are a question for Rob (Q3).
2. **Relationships are states, not personality.** A fight or a cut changes how two people feel about each other
   (mood and behaviour). Traits never move because of an event (00 §6). Personality only **shapes** how strongly
   someone reacts, as it already does for mood (05 L1).
3. **Memories are permanent records; their effect is not permanent.** The record stays forever (history, dialogue);
   its pull on decisions fades to a floor, except for the few that define a career.
4. **Everything has a traceable cause.** Every tie and memory carries its origin and date, shown in Why? as words.
5. **Same rules for AI teams.** AI front offices earn the same memories with their players and agents.
6. **No new on-field effects.** Ties act through existing channels: mood (→ morale levels, 05 L2), social groups
   (→ L4 spread), chemistry (S4b), negotiation and free agency. The on-field spread rule (L4) is unchanged.
7. **Designed away from the Nemesis patent** (section 7). Flag for a legal check before build.

---

## The design

### 1. The relationship store
One record per pair that matters (most pairs are neutral and not stored).

| Field | Meaning |
|---|---|
| people | A and B (player ids; coach ids for the coach ties of 09 5h) |
| A→B, B→A | opinion, **−100 to +100 each way** (hidden). Not mutual: a coaster may not mind the grinder who resents him |
| origins | dated causes: "college teammates (State, 2024–25)", "fought at practice 2029-08-04", "mentored him 2028–30" |
| together | seasons on the same team (for growth and fade) |

**Shown as words, never numbers** (09 6g): **Close friends** (≥ +60) · **Friends** (+25 to +59) · _(not shown)_ ·
**Dislikes** (−25 to −59) · **Grudge** (≤ −60). One-sided ties read "X resents Y". All thresholds placeholders.

**Limits (to keep it readable and cheap):** each player keeps at most **4 named likes and 3 named dislikes** (the
strongest); weaker ones drop back to neutral. About 2,000 active players × ≤ 7 ≈ 14,000 records, fine for a
one-minute season.

### 2. How ties form and fade
Weekly and at season events; every change is logged as an origin. Numbers are placeholders.

| Source | Change (per occurrence) | Notes |
|---|---|---|
| Same college, overlapping years (age within 3) | start at +30 | Set when they first share a team |
| Countrymen, while a minority on the team | start at +25 | Same minority rule as social groups (05 S4) |
| A season in the same social group | +6 | Only while both are in it |
| QB–WR duo or O-line continuity season (05 #6) | +8 | Uses the existing pairing data |
| Mentor and mentee (#08) | +4 a season, +10 more if it ends well | Mentors become lasting likes |
| Won a title together | +20 and a shared memory (section 4) | |
| A practice fight (section 3) | +20 (clears the air) or −20 (deepens) | |
| Competing for one starting job | −3 a month for the one losing out | ×(1 + 0.05 × (ego − 10)); stops when the battle ends |
| Personality clash, same position room or group | −2 a month | Work ethic or professionalism differs by ≥ 8; Dwarf Fortress-style: opposites rub |
| Publicly criticised by him (#06 break) | −25 for the target | Becomes a memory of that player, not of the team |
| Loafing seen on film (05 L3) | −4 from teammates with competitiveness ≥ 14 in his room | |

**Fade:** apart (not teammates), likes fade **5 a season**, dislikes **3 a season**, toward zero. A Defining memory
between two people (section 4) keeps the tie from fading past ±40.

### 3. Practice fights
- **When:** shells and full-pads days only (the contact days, 04 P1; genre-systems-review 10.2), in camp and in
  season. Joint practices (#19) are owned by Group 2; see Interactions.
- **Who (eligible pairs only, so a roster doesn't fight at random):** teammates with a named **Dislike or Grudge**,
  plus each **hot head** (professionalism ≤ 7 or ego ≥ 15) paired with his usual opposite number in drills (the man
  across from him) or his rival for a starting job. A typical team has about 3–8 eligible pairs.
- **Chance per eligible pair per contact day:** base **1 %** × heat. Heat (placeholders, multiplied):
  - Dislikes ×2, Grudge ×4.
  - Low professionalism (temper is part of professionalism, 02 2b): ×(1 + 0.1 × (10 − prof)) for the lower one,
    when below 10.
  - Ego ≥ 15 for either: ×1.5. Either player Unhappy or Checked out: ×2.
  - Intensity High ×1.5; camp ×1.5 (camp is fight season).
  - Head coach **Influence** (05 L5): ×(1 − 0.03 × (Influence − 10)).
- **Caps:** at most **one fight per team per week**; the same pair can't fight again for **4 weeks**.
- **Outcome** (rolled; shares are placeholders, shifted by both players' professionalism and the head coach's
  Influence):

  | Outcome | Share | Effect |
  |---|---|---|
  | **Clears the air** | 35 % | Both +20; "they've moved past it" |
  | **Deepens the rift** | 50 % | Both −20; may become a Grudge |
  | **Escalates** | 15 % | −20, plus: an automatic code-of-conduct fine (05 #10), a small chance of a minor injury through the normal injury system (00 §9), and a **leak** to the media if either has media ≥ 14 or the PR director is weak (news item; media approval −1) |

- **Target:** about **3–6 fights a team a season**, most in camp (soak check).
- **What you decide:** nothing, unless it escalates. Then a Decision item (delegable to the head coach): **Fine the
  instigator · Fine both · Let it go · Address the team** (a meeting only because something changed, 09 6g). Each
  choice moves the two players' mood and buy-in a little, like the existing decision cards (story.json `cards`).

### 4. Memories
A **memory** is a permanent, dated record of something a front office did to a person, or that two people went
through together.

| Field | Meaning |
|---|---|
| who remembers | the player (and, at lower weight, his **agent** and his **close friends** second-hand) |
| about | the **team** and the **decision-maker** (you for your team; the AI GM for AI teams), or another person |
| kind, date, detail | from the list below; the detail feeds dialogue ("cut the day after surgery") |
| weight | **Minor / Major / Defining** (words) |
| sign | good or bad |

**Memory kinds (data list; weights are placeholders):**

| Kind | Trigger | Weight |
|---|---|---|
| Cut while hurt | Released while on IR, or within 4 weeks of a serious injury | **Defining** (bad) |
| Traded despite a public promise | Traded while Not for sale, Franchise player or Cornerstone (03 R2) | Major (bad) |
| Promise broken | Any broken promise (03 #26; #07) | Major (bad) |
| Met the target, promise broken | A conditional promise (#07) broken after he met the condition | **Defining** (bad) |
| Tagged again | Second or third franchise tag (03 B5) | Minor (bad) |
| Lowballed | An extreme lowball that ended talks (09 5a) | Minor (bad) |
| Called out | Fined or called out publicly (decision card, press conference) | Minor (bad) |
| Lost a friend the hard way | His close friend cut while hurt, or traded against a promise | Minor (bad, second-hand) |
| Drafted him / gave him his first start | Draft pick; first start | Minor (good) |
| Promise kept | Any kept promise, conditional ones included | Major (good) |
| Paid him / stood by him | Extended early, or re-signed or kept him through a major injury | Major (good) |
| Granted his wish | Traded him on request, or gave his agent permission to seek a trade (#06) | Minor (good) |
| Won it together | A championship (between teammates, and with the team) | **Defining** (good) |
| Mentored by him | A mentorship of a season or more that ended well (#08) | Major (good, about the mentor) |

**How memories fade:** the record is never deleted. Its **effect** fades: Minor to nothing after 3 seasons, Major to
half after 5 seasons and holds there, **Defining never fades**. Personality shapes weight (05 L1 pattern): bad
memories × (1 + 0.04 × (10 − resilience)); good memories × (1 + 0.04 × (loyalty − 10)).

**Where memories act (only with the people who hold them, so nothing is counted twice with R4):**
1. **Negotiation and free agency with that team.** Each live memory moves his ask and his interest in that team:
   Minor ±2 %, Major ±5 %, Defining ±10 % on the ask, and Major/Defining bad memories drop his **interest in you**
   one word step (09 6g: Low / Some / Strong / Very strong). Shown in "what matters to him" (09 5a) as a line, e.g.
   "Remembers being cut after his knee surgery (2029)".
2. **The agent.** An agent holds his clients' memories at **a quarter of their weight**, for **all his clients**.
   This becomes the source of the agent's **relationship score** (09 5a): the score is the sum of what he remembers,
   so lowballs and broken promises (already in 09 5a) are simply memory kinds. Agents quote them: "You cut him the
   day after surgery. Every client of mine knows that."
3. **Mood when it resurfaces.** A fresh, fading mood reason ("Remembers when…", 4 weeks) when (a) he rejoins that
   team, or (b) the same team does the same thing to someone else while he is on the roster (you cut another
   injured player: everyone who remembers being cut, or whose friend was, feels it).
4. **Dialogue and story.** Agents (5a), exit interviews (05 L6), press questions (05 S6) and the storyteller may cite
   a memory. A player facing his old team gets a news line ("Faces the team that cut him"), **never an on-field
   bonus**.
5. **Following you.** Memories about **the decision-maker** follow him: if you are fired and hired elsewhere (02 #25),
   players and agents remember **you** at half weight; memories of the franchise stay with the franchise. AI GMs are
   treated the same way.

**Behavioural reputation stays as it is** (03 R4): it counts patterns league-wide and sets public tags. Memories add
the named, personal layer only for the people involved. Both are written by the same event, but they act on
different people, so nothing is counted twice.

### 5. What ties change
| System | Effect (placeholders) |
|---|---|
| **Mood** (05 #1) | Standing reason **"Friends on the team"** (+1 per named friend on the roster, max +3, × the friends preference, 05 S1). Standing reason **"Shares a room with X"** (−2 for a Grudge in the same position room or social group, −1 elsewhere on the roster). **"Lost a friend"** (−2, 8 weeks) when a close friend is cut or traded |
| **The friends preference** (05 S1) | Its fit finally has data: friends on the roster. Fills the "not modelled yet" gap in `negotiation.cpp` |
| **Social groups** (05 S4) | Similarity +2 between friends, −3 between a Grudge pair (they won't share a group if anything else fits). So friends usually land together, and L4's spread rule needs no change |
| **Chemistry** (05 S4b) | A Grudge pair who both start on the same side of the ball slows chemistry growth (−0.2 a week per pair) |
| **Free agency** (03 R5, #31) | Friends on a team raise his interest; a Grudge target lowers it. **"Won't sign while X is here"**: a Grudge ≤ −75 with ego ≥ 12 or resilience ≤ 8 is a hard refusal while X is under contract with that team. Shown in "what matters to him" with the confidence meter |
| **Re-signing** | **"Wants X back"**: a Close friend expiring the same year, with friends importance ≥ 14: if you let X go, his ask to you rises 5 % that offseason (no hard block; JA2's "stays only if" softened) |
| **Trades** | No veto (pro rules: only a no-trade clause can block a trade). Arriving where his Grudge target plays adds the "Shares a room" reason at once |
| **Recruiting** (#06) | A Happy player can pull a free-agent friend toward you (an upside event) |

### 6. Fog: what you know
- **Your own players:** your staff's read. Accuracy from the position coach's Influence, the head coach's
  Relationships and a captain in the group, **the same accuracy as mood estimates** (`mood.cpp coach_estimate`). A
  tie you haven't spotted stays hidden; fights, public criticism and leaks reveal it at once.
- **Other teams' players:** only what is public (fights that leaked, public criticism, college or national ties) and
  what your pro scouts pick up. Shown with the 4-block meter.
- **Memories** are facts about what happened; the player's and agent's memories of **your** team are always visible
  to you (you were there). How much a memory weighs is never shown as a number.

### 7. Staying clear of the Nemesis patent
Warner Bros holds a patent on the "Nemesis system" (Shadow of Mordor): enemy characters who remember encounters
with the player's character and rise through a hierarchy. It was granted in 2021 and reportedly runs to about
2035–36 (genre-systems-review, "Legal"); it is reported as US 10,926,179 (**confirm the number and the claims**).
This design deliberately avoids its pattern:
- **No avatar and no encounters.** Memories record front-office decisions (cuts, trades, promises), not fights
  between the user's character and an NPC.
- **Nobody rises because of a tie or a memory.** Hierarchy tiers come only from the existing standing formula (05 S4,
  `locker.cpp`); no rank, rating, title, follower or power is ever gained from a grudge or from beating or being
  beaten by your team.
- **No generated antagonist.** We never create, promote or "bring back" a rival to oppose the user. There are no
  vendettas, revenge missions or rival-only events.
- **Symmetric and league-wide.** The same rules run between AI teams and their players; the user is not special.
- **No cross-team grudges from games.** Player-vs-player rivalries stay "later" (05 v1 scope); when designed, they
  must not escalate from encounters with the user's team.

**Legal check needed before build** (also in the research note): have counsel read the patent's claims against
sections 1–5.

---

## What you see
- **Player page → Personality and morale** (09 6a, slot already there): **Relationships** list (name, word, meter
  for fogged ties, origin on hover: "Close friends — college teammates, 4 seasons in the same group"); **Memories**
  list for your team ("Remembers: you gave him his first start, 2027 · you tagged him twice, 2030"). The Why?
  (09 6e) shows origins and dates as words, never the opinion number.
- **Coach page → Career and relationships** (09 6b): unchanged, now drawn from the same store.
- **Locker room screen** (Team → Locker room and morale, 09 Sections): a **Relationships** view as a sub-row pill:
  the notable ties on your roster (likes and dislikes, by group), with filters "Grudges only" and "Starters only".
- **Negotiation (09 5a) and free agency (5f):** "what matters to him" gains relationship and memory lines ("Won't
  sign while R. Okafor is here", "Wants to play with his college teammate"). The agent's lines can quote memories.
- **Practice:** fights appear at the **Saturday stop** practice report and as a rolled-up FYI ("2 scuffles at practice
  this week"); escalated ones as a Decision.
- **News:** leaked fights, public criticism, "faces the team that cut him" lines.
- **No new weekly clicks.** Nothing here adds a recurring meeting; decisions appear only when a fight escalates.

## AI teams
- Same store, same rules, same memories with their players and agents.
- AI GMs **read** ties and memories exactly as the user's staff do: they avoid signing a player with a Grudge on
  their roster when "won't sign" applies, value friends' pull in free agency, and pay memory premiums in talks.
- AI head coaches answer escalated fights by their Influence and personality (Taskmaster: fine; Player's coach: let
  it go), using the same decision options.

## Interactions
- **#06 Locker-room upside and escalation:** public criticism of a teammate (a break) creates dislikes; collective
  demands recruit through friendships; the "recruiter" upside event uses friends; holdouts and permission to seek a
  trade write memories.
- **#07 Conditional promises:** a broken conditional promise after the target was met is a Defining memory; kept
  ones are Major good memories.
- **#08 Mentoring:** mentorships create lasting likes and the "Mentored by him" memory; a Grudge blocks a pairing.
- **#19 Joint practices (Group 2, approved 2026-11-19):** **Rob wants joint practices to create relationships across
  teams** (a scuffle that starts a grudge, a mutual respect between rivals who battled all week). Design it here,
  inside section 7's limits (no rise from a tie, symmetric, nothing generated to oppose the user) and after the legal
  check. Until then, joint-practice scuffles are news, mood and discipline only.
- **#13 Staff loop (Group 8):** can add staff memories to the same store (a coach you fired).
- **02 #23 retired players becoming staff:** their memories and ties come with them, so "won't work with" (09 5h) can
  come from a player-era Grudge.
- **#10 League moves and news (Group 6):** memories give AI moves a real "why" ("he refused to return to Denver").
- **03 R4 behavioural reputation:** unchanged; same triggers write both, acting on different people.

## Soak checks
- Practice fights per team-season: about 3–6, most in camp; escalations ≤ 1 a team-season.
- Named ties per player: mean likes 1.5–3, dislikes 0.3–1; Grudges on a roster 0–3.
- "Won't sign while X is here" blocks: rare (≤ 2 % of free-agent decisions).
- Memories per player at retirement; the share of agents whose score with a team is negative (watch for runaway
  hostility).
- Social groups: share of Grudge pairs who share a group (should be near zero).

## Build notes
- **Data:** `locker/relationships.json` (sources, fades, word thresholds, limits, fight chances and outcomes, effects);
  `locker/memories.json` (kinds, triggers, weights, fades, agent share, personality scaling). New mood reasons in
  `mood.json`: friends, shares_room, lost_friend, remembers.
- **Code:** a relationship store and a memory list on `World` (save-versioned); `locker.cpp` similarity reads ties;
  `negotiation.cpp` `fit()` for `friends`; triggers from the transaction log (as `mood_scan_log` does) for cuts,
  trades, promises, tags, titles; fights in the practice day step (`practice.cpp`); the coach ties of 09 5h move
  into the store. **Agents need their lightweight model first** (09 5a: not in the code yet).
- **Export** for the UI: ties and memories per player, with origins.
- Hooks for #06 and #08 (public criticism, mentorships) land with those items.

## Questions for Rob
1. **One store for coach and player ties, same words?** Recommend **yes**: one model, one display.
2. **Ties not mutual (A can resent B while B doesn't care)?** Recommend **yes** (Dwarf Fortress; reads as real).
3. **Player–coach ties in v1?** Recommend **later** (with #13 staff loop). Keep v1 to player–player plus the existing
   coach–coach ties; mentors (#08) are players, so they're covered.
4. **"Won't sign while X is here" as a hard refusal?** Recommend **yes, but only for a Grudge ≤ −75 with ego or low
   resilience**; everything else is a price, not a wall.
5. **Defining memories never fade?** Recommend **yes**, kept to three kinds (cut while hurt, target met then promise
   broken, won it together).
6. **Memories follow you to a new job at half weight?** Recommend **yes**; it makes your career (02 #25) carry a
   reputation people can name.
7. **Agent relationship score = the sum of his clients' memories?** Recommend **yes**: it replaces a separate number
   with named reasons.
8. **Practice fights in season as well as camp?** Recommend **yes**, at a lower rate (camp ×1.5).
9. **Legal check on the Nemesis patent before building sections 1–5?** Recommend **yes** (section 7).
10. **Consistency:** player–coach ties: Q3 defers them to #13, but #13 doesn't design them. _Recommend: later (after
   v1), not part of #13; v1 is player–player plus 09 5h's coach–coach ties in this store (#13 now says so)._
