# #65 Agency business — proposal

_Status: **approved 2026-12-01** (Rob: Q1–Q8 yes); **built 2026-12-11** on the management side (`agency.cpp`,
`data/contracts/agency.json`, rulebook 67; not yet measured; #101's follow bell waits for #101). A nice to have, end of the line (Rob 2026-11-22). Written 2026-11-22, brought up to date 2026-12-01 (#101, #118). Builds on #42 (agents as people). Not
current until approved. Every number is a placeholder to tune; real-league figures still to source._

## Where things stand
- **#42 (approved):** about 120 agents as people, 5 big agencies with 6–10 agents each holding about half the starters
  and most stars, the rest independents with 3–25 clients. Negotiation and Relationships ratings; traits drive
  behaviour; per-person relationships with your GM and you; shopping, leaks, steering, holdout odds.
- **Prospects pick agents before the draft** (big agencies take most top prospects; school and region ties help
  independents), but how isn't designed.
- **Not designed:** players changing agents, agents poaching clients, agents moving between agencies, agencies
  growing, shrinking, starting or folding, and bundling several clients in one talk (09 5a's "later" item).

## Principles
1. **Agents compete for clients the way teams compete for players.** A player's choice of agent is a decision by
   value and personality, made as odds, like his choice of team in free agency.
2. **Agencies emerge.** Big agencies are big because their agents land clients and big deals, not by rule; the soak
   checks the league keeps a handful of big ones.
3. **It reaches you only where it matters.** You see agency moves as news and on the Agent page, and they change who's
   across the table. No new to-do items, nothing to manage.
4. **One person model.** Agents use their shared traits and #42's two ratings; players choose with their own
   personality and preferences.

## Part A: the engine

### A1. Recruiting draft prospects
- **When:** after the college season, once a prospect declares (before the combine).
- **Who pitches:** each agent pitches a number of prospects set by his **work ethic** and his agency's size; big
  agencies pitch the top of the class first; independents lean on **school and region ties** and on prospects
  others pass over.
- **How the prospect chooses** (odds, one roll among the agents who pitched him):
  - **Track record:** his agency's recent deals for similar players (first-round picks, big second contracts).
  - **The agent:** his **Relationships** rating (how well he pitches), plus his reputation.
  - **Ties:** same school, same region, a former teammate or family connection (#68 background).
  - **The prospect's personality:** ego and financial ambition → the big agency with the biggest deals; loyalty → the
    hometown or school tie; professionalism → the agent with the best name for honesty.
- **Target:** big agencies sign about 70 % of first-round picks (placeholder; to source).
- **What it changes for you:** who sits across the table on the rookie deal (how fast he signs, #42 A6) and, more
  importantly, on his second contract.

### A2. Players changing agents
- **A player can leave his agent at any time.** The switch takes effect after a short notice period (placeholder 5
  days), and he can't sign a contract during it.
- **Why he leaves** (each adds to his odds a season; placeholders):
  - **A poor deal:** he signed below his market (#72's grades when built; until then his contract against his
    value at signing).
  - **Left unsigned:** he sat in free agency far longer than his value said.
  - **A rival's pitch** (A3).
  - **The agent's relationship with his team is Hostile** while he wants to stay there.
  - **His agent retires or leaves his agency** (A4): many clients follow the agent; the rest choose again.
  - **His personality:** low loyalty and high financial ambition switch more; loyal players rarely do.
- **Timing:** most switches happen in the **season before a big contract** (a contract year or before extension
  talks), when the money is at stake.
- **What it changes:** the new agent wants to prove himself with a **statement deal**, so his first ask runs higher
  (placeholder +3 % on the opening ask, by the agent's financial ambition). The player's relationship with your team
  is unchanged; the agent's relationship with your GM starts fresh from his own (#42 A2).
- **Target:** a few percent of players a season (placeholder 4–6 %; to source).

### A3. Poaching clients
- **Agents pitch other agents' clients**, mostly rising players and players heading into a big contract.
- **Who poaches:** **competitiveness** and **financial ambition** push it; **professionalism** holds it back. Big
  agencies poach more, but their clients are also harder to take.
- **Whether it works:** the same odds as A1 (track record, his Relationships, ties), weighed against the player's
  satisfaction with his current agent (A2's reasons) and his loyalty.
- **Fallout:** the losing agent's relationship with the poacher drops; agents with a grudge (resilience, ego) bid
  harder against each other's clients in free agency (#42's competitiveness).

### A4. Agencies grow, shrink, start and fold
- **Agency strength** = its clients' total contract value plus its share of the last three drafts' early picks.
- **Agents move:** big agencies hire independents with strong client lists and a good Negotiation rating; an agent
  passed over or with a grudge can leave and take clients with him (each client follows him by his own loyalty to the
  agent vs the agency's track record).
- **Start and fold:** a strong independent may start an agency (ambition, ego); an agency that falls below a floor of
  clients folds and its agents scatter or join others; two weak agencies may merge (rare).
- **Careers (#42 A1):** retiring agents hand clients to their agency's other agents, or the clients choose again.
- **Target:** about 4–6 big agencies over 20 seasons, never one holding most of the league (soak check).

### A5. Bundling clients in talks
- **When:** an agent has two or more clients you're talking to in the same window (re-signings, free agency).
- **Package offers** (the agent's choice, by traits; odds):
  - **A discount for doing both:** sign both and he takes a little less on the pair (placeholder 2–4 % of the
    combined value). Loyal agents Close with you offer this more.
  - **Leverage:** a tough or hardliner agent ties a lesser client to a star ("take him too" or "don't sign X and Y
    tests the market"). You can refuse; he may follow through by the odds.
- **On screen:** 09 5a's negotiation already shows the agent and shared clients; a bundle shows as one offer with both
  players and the saving, accepted or declined like any offer. Declining a fair bundle costs nothing; declining a
  leverage bundle may make the agent push harder on the star.
- **AI teams** use the same offers.

### A6. What you know (fog, #42 A7)
- **Public:** client lists, switches and agency moves (news), notable deals.
- **Through your business staff:** why a player switched ("unhappy with his last deal", "wants a bigger agency"), a
  rival agent's recruiting pitch to one of your players (sometimes).

## Part B: screens
- **News:** big switches and agency moves (a kind in #118's filters) ("star edge rusher switches agents before his contract year"), read as a
  signal by you and the AI (he wants a big deal).
- **Agent page (#42):** client history (gained, lost, why), agency history, and #101's follow bell (switches and
  agency moves as FYI alerts; public news only).
- **Agents list:** agency sizes and their trend.
- **Player page, contract tab:** his agent and since when; a note when he's in a notice period.
- **Negotiation:** bundles as above.

## Soak checks
| Check | Target (placeholder; to source) |
|---|---|
| First-round picks signed by big agencies | about 70 % |
| Players switching agents a season | about 4–6 %, most before a big contract |
| Big agencies over 20 seasons | about 4–6, none holding most of the league |
| Clients per agent | a few to ~25, big-agency agents more |
| Bundles | uncommon, a few a season league-wide; most are discounts, few are leverage |
| Statement deals | switched players' first asks slightly above similar players' |

## Build notes
- `Agency` with agents, clients and strength; agent hiring, leaving, start and fold in the off-season pass.
- Prospect recruiting after declaration; switching rolled in the season's monthly pass; notice period on the player.
- Bundle offers through #9 §8's TalkState as one package.
- Export: agencies, client histories with reasons, bundle offers. Headless first.

## Rob's answers (2026-12-01)
- **Q1–Q8** yes.
- **Agent discipline:** no (not a backlog item).
- **Endorsements:** not their own system; they're part of a player's interest in money when he signs (financial
  ambition and #45's preferences already weigh it).

## Questions for Rob
- **Q1.** **Prospects choose agents by odds** (track record, the agent's Relationships, ties, the prospect's personality)?
  _Recommend yes._
- **Q2.** **Players can switch agents any time**, after a short notice period, mostly before a big contract? _Recommend yes._
- **Q3.** **Switch reasons** as listed in A2 (poor deal, left unsigned, a rival's pitch, a Hostile relationship with the team
  he wants to stay with, his agent leaving, his personality)? _Recommend yes._
- **Q4.** **Statement deals:** a newly switched agent asks a little higher on his first deal? _Recommend yes._
- **Q5.** **Poaching** driven by competitiveness and ambition, held back by professionalism? _Recommend yes._
- **Q6.** **Agencies emerge** (grow, shrink, start, fold, rarely merge), with agents moving and clients following by
  loyalty? _Recommend yes._
- **Q7.** **Bundles:** a small discount for doing both, and leverage bundles from tough agents? _Recommend yes._
- **Q8.** **Nothing new to manage:** news, the Agent page and bundles in talks only? _Recommend yes._

## Suggested backlog items
- ~~**Agent discipline**~~ Rob: no. The league suspending or fining agents for tampering, misleading teams or breaking rules
  (with #60 tampering), and a player's agent being suspended mid-negotiation.
- ~~**Endorsements and player brand**~~ Rob: covered by his interest in money when signing. Sponsorship deals agents bring in, which make some players care less about
  salary and more about market size (feeds #73 player finances and #45's preferences).
