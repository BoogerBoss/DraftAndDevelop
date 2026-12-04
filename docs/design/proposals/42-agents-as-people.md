# #42 Agents as people — proposal

_Status: **approved 2026-11-21** (yes to all nine, the three backlog items, and the Shopping to-do below). Body updated to the answers 2026-12-03 (proposal review). Group 6b,
after #40. Facts behind it:
`42-what-exists-notes.md`. Every number is a placeholder to tune; real-league figures marked "to source" are rough and
get checked before tuning._

## Where things stand
- **Main has no agents.** The unmerged `mgmt/ai-valuation` branch has 40 hash ids (`agent0`–`agent39`) with a style
  (quick 25 % / fair 50 % / tough 25 %). No names, ratings, person layer, client list, export or screen.
- **Talks use the style** (branch): opening inflation quick 0–5 / fair 5–10 / tough 15–25 % (+3 % contract year, +3 %
  star, + market), rounds 2 / 3 / 4, concession per round 0.50 / 0.35 / 0.20, lowball and insult penalties.
- **The relationship** is a team-level −2..+2 that only goes down, never recovers, and is inherited by a new GM
  (clashes with #5 Q6: memories follow the decision-maker). It only moves rounds ±1; it never touches the ask.
- **Agents play no part** in free agency's verbals, holdouts, trade requests, rumours, rookie or undrafted deals.
- **Already decided elsewhere:** 09 5a shows the agent (name, style, relationship, shared clients); #40 ties verbal
  fall-through, the "considering" list and shopping a player to the agent; #45 owns how a player values each part of a
  deal; #60 tampering (since dropped by Rob, 2026-11-22: out of the game); #55 media.

## Principles
1. **One person model.** An agent is a person like a coach or GM: personality, mind traits, relationships, a career.
2. **Agents work for their client and themselves.** They want the best deal and a good name; they're not obstacles.
3. **Relationships both ways.** Good dealings build goodwill, bad ones cost it, and both fade over time.
4. **Odds, not rules.** Style and relationship shift odds and ranges; nothing is guaranteed.
5. **No chores.** Agents show up inside screens you already use (negotiation, free agency, trades); one Agents page.

## Part A: the engine

### A1. Agents and agencies
- **About 120 agents** (placeholder; real league: a few hundred certified, with clients concentrated at the top — to
  source). **About 5 big agencies** with 6–10 agents each, holding about half the starters and most stars; the rest
  independents with 3–25 clients.
- **Each agent is a person:** name, age, career length, agency, the shared personality and mind traits (#27), and
  the whole shared job list like every person (#163), of which **his job reads two, as #27 already set: Negotiation and Relationships** (1–20), the same
  ratings GMs have, so they mean the same on both sides of the table (Rob 2026-11-21: no new ratings for one thing).
  **Relationships** sets where his relationship with a new GM starts, how fast goodwill builds, and how quickly
  other teams take his calls. **Negotiation** covers how hard he pushes, how well he reads your limit
  and **how accurately he prices his client**: a low rating over- or under-asks (fog for him too), so some clients sit
  unsigned and become late bargains, others come cheap. His **consistency** mind trait adds the odd misread even for a
  good agent. Network and client care were dropped (Rob): a leak's reach comes from his agency's size; clients
  leaving agents waits for #65.
- **The shared traits drive his behaviour** (Rob 2026-11-21: plug into existing ratings, not new ones):

  | Trait (1–20) | What it does for an agent |
  |---|---|
  | Financial ambition | Opening-ask inflation; the main input to tough style |
  | Resilience | Patience: rounds before walking, how fast a cooling-off ends, how fast a grudge fades |
  | Ego | How much a lowball or insult hurts the relationship; chasing record-setting deals |
  | Competitiveness | Pushing bidding wars; hates losing a client to a rival offer |
  | Professionalism | Honesty: true "considering" lists, honoured verbals, accurate leaks |
  | Media | How often he goes public: leaks, public trade demands |
  | Loyalty | Favours for teams he's Close with (tip-offs, last looks), steering toward them |
  | Work ethic | How fast and widely he works a client's market; how quickly deals close |
  | Coachability | Flexibility on structure: open to a different mix of money, years and guarantees |
  | Consistency (mind) | The odd misread of his client's price even for a good agent |
  | Clutch (mind) | Behaviour at deadlines: holds firm or blinks on the last day |
  | Learning (mind) | How fast his Negotiation grows early in his career |

  **Hardliner** = high financial ambition, competitiveness and media together (not a separate flag). Adaptability and
  concentration do nothing for agents.
- **Style comes from personality**, not a dice roll: financial ambition, resilience and ego give quick / fair /
  tough, with his own point inside the band. A few agents are **known hardliners** (holdouts, market-setting deals).
- **Clients:** prospects pick agents before the draft (big agencies take most top prospects; school and region ties
  help independents). Players changing agents waits for #65.
- **Careers:** agents retire, new ones enter; a few former players and staff become agents (one person model).

### A2. Relationships (agent ↔ your front office)
- **Held per person, not per team:** the agent's relationship is with your **GM and with you**, so a new GM starts
  fresh (#5 Q6). The team keeps a small "how this club treats players" memory through its reputation (00 §12).
- **Scale:** −100..+100 shown as words (Hostile, Wary, Neutral, Good, Close), placeholder; start from both
  sides' Relationships ratings (your GM's and the agent's) and any shared history.
- **Up:** fair opening offers, deals done without drama, keeping promises to his clients, honouring verbals, giving
  his client the role you said, granting a requested trade to a good destination, paying a client well on time.
- **Down:** lowballs and insults (as built), breaking promises to his clients, backing out of a verbal, cutting a
  client just before a guarantee kicks in, trading a client right after signing him, leaking a negotiation.
- **Fades** toward neutral by about a third a season (placeholder), so grudges and favours both age.
- **His clients' memories count too** (#5's idea): the relationship you see adds his clients' view of your team at a
  small weight, so treating his players well matters even if you never negotiate with him.

### A3. In talks (hooks for #9 §8's TalkState)
- **Opening ask** = his style band (his own point inside it) + leverage (contract year, star, market, rival interest)
  **+ relationship** (Close about −4 %, Hostile about +6 %, placeholders) **+ the player's feeling for your team**
  (loyalty and happiness, #5: a happy loyal player gives a hometown discount; an unhappy one adds a premium).
- **Patience:** rounds by style ± relationship (as built) + negotiation rating; a close offer earns an extra round
  (09 5a's rule; the code's "first close offer free" becomes this).
- **What he pushes for** within the deal: by style and the client (#45 owns how the player values each part; the
  agent pushes the parts his client values, plus guarantees for tough agents).
- **Cooling-off** as built, with opening day at **6 hours** (09's value; the code's 1 day is fixed).
- **Favours:** a Close agent may tip you off before his client hits the market or give you a last look against a
  rival offer (odds). Never a rule.

### A4. Free agency and shopping
- **Shopping a client:** each free-agent client is offered to the teams with a need and room (#10's needs lists); big
  agencies get calls back faster.
- **"Teams he's considering"** (#40) is what the agent chooses to tell you: honest agents tell more, others
  inflate it.
- **Verbal fall-through** (#40) uses the agent's style and honesty alongside the rival gap and the player's personality.
- **Steering:** an agent nudges his client toward teams he's Close with and away from Hostile ones, a small weight in
  the player's choice (A8's signing reasons), never decisive.
- **Shopping to-do (Rob 2026-11-21):** players offered to you (agents shopping free agents or clients with permission
  to seek a trade, AI teams shopping players on the block) arrive as a **Shopping** to-do category, like waivers: a
  quiet daily list you can brush past, **highlighted and called out when your scouts like the player** (a flag with
  the scout's one-line reason). It never stops the sim on its own; delegate or mute it like waivers.
- **Leaks:** agents leak real offers and interest to move the market, sometimes talked up. Each leak becomes a rumour
  with the source "agent", feeding the rumour system (#63); his honesty decides how often it's Inflated rather than
  True. Agents never plant a rumour about something that isn't happening (#63 Q5).

### A5. Holdouts, trade requests and permission to seek a trade
- **Holdouts:** the agent's style and hardliner traits raise the odds of a holdout (#6 owns the ladder, #40 the money);
  the player's own personality decides whether he follows him into one.
- **Trade requests:** the agent can make the request public; a hardliner does more often.
- **Permission to seek a trade (#40):** the agent shops him; offers come to you as to-do items.

### A6. Rookies and undrafted players
- **Drafted rookies:** the scale fixes the money; the agent sets how quickly he signs (most sign quickly; a tough
  agent may push for guarantee language or delay a top pick, rarely, as odds).
- **Undrafted scramble (#40 A8):** agents steer undrafted clients to teams with opportunity and teams they like.

### A7. What you know about an agent (fog)
- **Public:** name, agency, client list, notable deals.
- **Learned through dealings and your business staff:** his style word, his hardline reputation, his honesty.
  Your own staff show numbers, others words (00 §15's rule).

### A8. Who owns rumours
Rumours today have no single owner (#9 §9 accuracy, #55 media, E4 planting, agent leaks). Proposal: **#42 owns only
agent leaks as a source**; the rumour system itself goes to a new backlog item (#63 below).
_Settled by #63 (approved 2026-11-24): no planting by anyone and no testing; rumours are real leaks only (True, Stale or
Inflated)._

## Part B: the screens
- **Agent page** (People → Agents, and from any player's contract): name, agency, style word, relationship with you
  (with the reasons, like Why?), his clients (yours and league-wide), deals done with you, notable deals.
- **Agents list:** sortable by agency, clients, your relationship; a filter for agents of your players and of
  upcoming free agents.
- **Negotiation (09 5a):** the agent card in the context column gets the relationship word with reasons and "shared
  clients", as designed.
- **Player page:** his agent's name links to the agent page.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Stars at the big agencies | about half or more (to source) |
| Clients per agent | a few to ~25; big-agency agents more |
| Average opening inflation by style | inside the bands |
| Relationships across the league | most near Neutral; a few Close and Hostile per team |
| Holdouts by hardline agents | clearly more than average, still rare |
| Agent leaks that are accurate | most for honest agents, fewer for others |

## Build notes
- `Agent` as a person (shared person layer, as `Staff`), with agency, ratings, style from personality, clients.
- Replace `agent_of()` hash ids; migrate saves (each player gets an agent at load).
- Relationship store per agent ↔ person (GM, you) with reasons, up and down events, fade; remove the team key.
- TalkState: relationship and the player's feeling in the opening ask; close-offer extra round; opening day 6 hours.
- FA: shopping to teams with needs, considering list by honesty, verbal fall-through by style, steering weight, leaks.
- Holdouts and trade requests read the agent; rookie signing timing; undrafted steering.
- Export agents, relationships with reasons, clients; screens as Part B.

## Questions for Rob
1. **Agents as full people** (the shared person layer) with #27's two job ratings, Negotiation (covering pricing
   accuracy) and Relationships, both shared with GMs, and the shared traits driving behaviour? _Recommend yes._
2. **About 120 agents, about 5 big agencies** holding most stars; changing agents later (#65)? _Recommend yes._
3. **Relationships held per person** (your GM, you), moving both ways and fading, with his clients' view counted?
   _Recommend yes._
4. **The opening ask reads the relationship and the player's feeling** for your team (hometown discount / premium)?
   _Recommend yes._
5. **Agents in free agency:** shopping, honest or inflated "considering" lists, steering, leaks as
   rumours? _Recommend yes._
6. **Agents raise holdout and trade-request odds**; they shop players you give permission? _Recommend yes._
7. **#42 owns agent leaks only; a new item owns the rumour system?** _Recommend yes._
8. **Fix the two doc–code mismatches** to the design (opening day 6 hours; a close offer earns an extra round)?
   _Recommend yes._
9. **Screens:** an Agent page and Agents list, plus the agent card in negotiation? _Recommend yes._

## Suggested backlog items
- **#63 Rumours as one system:** every source (pro scouts, GM relationships, agents, media, leaks), accuracy by
  source, how they spread and fade. _Approved 2026-11-24: Rob cut testing and planting (#63 Q4, Q5)._
- **#64 Take-home pay:** taxes are already a player preference (00 §6); this adds state tax rates and cost of living
  by city, offers shown in take-home terms, and agents arguing take-home in talks.
- **#65 Agency business:** agents recruiting draft prospects and poaching each other's clients, agencies growing and
  shrinking, and a "bundle" of clients in talks (09 5a's later item).
