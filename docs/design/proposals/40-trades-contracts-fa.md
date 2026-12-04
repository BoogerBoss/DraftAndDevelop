# #40 Trades, contracts, free agency and signings: engine and screens — proposal

_Status: **approved 2026-11-21** (engine with Rob's review below; screens yes to all six, plus the All contracts tab and
Make a trade). Group 6b of the implementation order (first in the group). Facts behind it: `40-what-exists-notes.md`. Body updated to the answers 2026-12-03 (proposal review). Every number is a placeholder to tune._

## What #40 is, and what it is not
- **#9 (approved)** decides **what anything is worth** to each team: the valuation, trade prices, pick prices, the
  moving free-agent ask, AI FA budgets, the agent's opening ask and the talks (TalkState).
- **#10 (approved)** decides **whether, when and why** an AI team acts: the weekly audit, the needs list, channels
  competing on value, the recorded reason.
- **#11 / #12 (approved)** hold team control per season, decision-date flags, the cap strip, waivers and practice-squad
  protections.
- **#40 decides how a deal is built and carried out**, for AI teams, your delegated GM and you: the cap planner that
  prices options, extensions and re-signing, tags and tenders, rookie deals and the option, the free-agency days,
  trades (finder, block, offers), comp picks, the undrafted scramble, holdouts' money side, the players' side of trades,
  and the screens for all of it.
- **Later items in group 6b** take the people and the parts: #42 agents as people, #44 GM philosophy and the label
  review, #45 how a player values each part of a deal, #54 scenarios, #58 poaching and roster games, #59 practice-squad
  pay.

Most of the cap model already exists in code (proration, void years, June-1 split, restructure, top-51, rollover, the
cash floor, every tag and tender, offer sheets, comp picks). #40 is mostly **the decisions on top of it** and **the
screens**.

## Rob's engine review (2026-11-21, in progress)
Agreed so far; these override the sections below where they differ.
- **A1, the model:** each team projects 4 seasons of committed cap, dead money, projected cap with rollover, and
  must-spend (the market cost of #11's holes at the starter bar). Room = projected cap − committed − dead − must-spend;
  **tightness** = shortfall ÷ cap; **pressure weight** = 1 + 5 × tightness (placeholder). Each candidate move's
  **price** = #9 value change over the horizon − Σ (cap change × pressure weight × the value of a cap dollar from #9's
  market). The GM's cap-management rating sets the error in years 2–4 and how many structures he tries.
  **The cash floor** sits in the same planner: it projects cash spend over the current 4-year block, and money spent
  up to a projected floor shortfall is nearly free (it would be paid to the players anyway), so front-loading, bonuses
  and early extensions price better for teams heading under the floor.
- **A2, three kinds of deal, each with an ⓘ:** **Extension** (the pro word; usually tears up and replaces the remaining
  years, always shown as "replaces his last 2 years, adds 3; new money $84M"), **Rework** (no new years: a raise, added
  guarantees or a pay cut), **Restructure** (salary to bonus for cap room; built). Rookie deals can't change until after
  the third season's last regular-season game (pro rule).
- **A5, visits:** a player can **decline** an invitation, by his interest in your team (close to a deal elsewhere, a
  poor fit on what he cares about, a bad relationship; stars decline more). AI invites too.
- **Expiring contracts (new):** a **hard stop the day before the negotiating window** ("Expiring contracts"): every
  undecided expiring player gets re-sign, tag, tender or **let walk**; bulk staff recommendation or delegate. Before
  it, undecided expiring players appear in the to-do **every two weeks** from the trade deadline to the end of the
  regular season, then **weekly** until the stop; "let walk" ends his reminders. #11 flags them as decision dates.
- **A8, signing reasons:** **one list for every player** (the 13 built preferences plus team reputation, facilities,
  identity), with **coaching quality** added (the head coach's and position coach's development record), weighted by
  type: undrafted players lead with opportunity on the depth chart and development, then money; veterans with money,
  contention and role. Personality shifts the weights, as built. Check that "playing time / role" reads the real depth
  chart and #11's projection.
- **Tags split into two kinds (Rob):** **trade tags** (Untouchable, Not for sale, Listening, For sale) are **messages to
  other GMs only**: no reputation or credibility cost if you trade him. **Not for sale** asks about 1.25× his value
  before an offer reaches you, **Untouchable** about 1.6× (placeholders). Everything else on 03 R2's list (Franchise
  player, Cornerstone, Day 1 starter, Future starter, Developing, Bridge, Veteran leader) becomes a **promise**, with
  promises' costs and #7's nuance; "role tags" is not a term. Ripples to settle at fold-in: 03 R2, 00 §13, #11's "Make
  it a tag", #12's start promises.

- **Trade tags' purpose (Rob):** they tell other GMs your price. For sale and Listening draw **more** offers; Not for
  sale and Untouchable make them offer **more** (≈1.25× and ≈1.6×, set for testing and tuning). No other effect.
- **Promises are internal only** (between you and the player); their types are reworked in #7. **Roles as a
  negotiation lever** (offer starter, backup, star) are #45, which also scopes incentive types and contract options.
- **Renegotiation:** the real rule replaces the 26-week block: a veteran's first renegotiation any time; after that,
  a raise only 12 months after the last one.
  **Checked against the pro rule 2026-12-01** (the league's contract-language page and the CBA text): the first
  renegotiation of a veteran contract any time, a later raise only 12 months after the most recent renegotiation;
  terms from a prior league year can't be renegotiated; after the last regular-season game the current season's
  terms can't be. **Rob 2026-12-01: match the pros:** extensions, reworks and restructures are allowed in season up
  to the last regular-season game (the build's week-10 block, figures.json `inSeasonChangeDeadlineWeek`, goes).
- **Pay cuts and taking less (Rob 2026-12-01):** a pay cut is a **Rework** (no new years, nothing added; no
  separate option and no forced extra year). An **Extension** can also pay less than his current deal. In both, **he
  won't take less than what he expects to keep from his current deal**: his guaranteed money plus his unguaranteed
  money × his chance of not being cut (his place on the depth chart, his value against his pay). So a depth player
  with nothing guaranteed and a real cut risk takes a cut near his market value; a needed starter or a guaranteed one
  refuses. **Being asked stings:** an offer below his current pay is a mood reason, bigger with ego and financial
  ambition, smaller when the cut is plainly fair; it runs through the agent (#42) and the lowball rules (#9). If he
  says no, you keep him or cut him.
- **Engine questions:** Q1–Q9 yes (Q4 by the real rule above; Q9 adds incentives and contract options to #45's
  scope). Q10 yes, with the owner's side moved to #15 and delegation limits kept for your GM. Backlog #60 tampering and early contact, #61 multi-team trades added. _Since decided: #60 dropped (2026-11-22,
  tampering is out of the game); #61 approved (2026-11-22)._

## Principles
1. **One engine for everyone.** AI teams, your delegated GM and your staff's suggestions build deals the same way.
2. **Never the truth.** Every AI gate reads the team's own fogged view (#9). Today several gates read true overall
   (tags 82+, the option 70+, re-sign and star retention, core extensions, holdouts, undrafted bonuses); all move to the
   team's view.
3. **Priced choices, not fixed sequences.** Today the AI's cap help is a fixed order (restructure, then cut, then trade).
   Instead every option is priced over the horizon and the best one wins (#10's rule).
4. **No cap hell.** Future cap pressure is a cost in every price, so the AI doesn't restructure itself into a spiral
   (the most-hated genre failure).
5. **No chores.** Quick actions for routine decisions, bulk "use the staff's recommendation", delegation everywhere.

## Part A: the engine

### A1. The cap planner (multi-year)
- Projects each team's cap **4 seasons** ahead (matching #9 and #11): committed cap, dead money, rollover, the
  projected cap, room, and the holes from #11's projection.
- **Prices every cap move** as (#9 value change over the horizon) − (cap cost over the horizon, weighted by how tight
  each future season is). Moves: extend now · let him reach the market · tag · trade · restructure · cut now · cut with
  a June-1 designation · front-load · do nothing.
- **Future pressure is a cost:** a restructure saves now and costs later; the later cost is weighted by how tight those
  seasons already are, so a team close to its future cap stops restructuring well before it's trapped.
- **Limits (data, placeholders):** void years at most 4; no "compounding" (asks anchor to a share of the current cap,
  never a multiplier on last year).
- **The GM's cap-management rating** sets how far ahead he looks clearly (weak GMs see years 3–4 blurred, so they
  over-restructure sometimes, as odds) and how often he finds the best structure.
- **June-1 designations** used by AI teams (2 a season, as the rules allow) when the split saves more than it costs.
- Feeds #54 scenarios (your "try it" view) and #11's cap strip.

### A2. Re-signing and extensions
- **Every re-signing and extension goes through the talks** (#9 §8's TalkState, already built on the branch).
- **Windows (the pro rule, Rob 2026-12-01):** your own players any time, except a rookie deal before its 3rd season's
  last regular-season game. A veteran's first renegotiation can come any time; after that, **a raise only 12 months
  after the last renegotiation**. Terms from a prior league year can't be renegotiated. Extensions, reworks and
  restructures are allowed **in season up to the last regular-season game**; after it, the current season's terms
  can't change (the build's week-10 block, `inSeasonChangeDeadlineWeek`, goes). This replaces today's 26-week "just
  signed" block. _Open: whether a player can still refuse with "I just signed" (most refuse, some ambitious players
  don't) inside the rule, as Q4 first proposed._
- **The AI's choice** between extend now, tag, and let walk is the cap planner's price (A1), with #9's
  "extend premium-position stars before free agency" emerging from it (top-10 QB / WR / CB reach FA 0–5 %).
- **Extending with years left** adds new money as a real extension (new years, a new signing bonus prorated over the new
  length), not only added years at a new APY.

### A3. Tags and tenders
- **AI tags by price:** franchise (non-exclusive or exclusive) or transition, chosen by the planner against extending
  and the market; exclusive only for a player it can't risk losing (a QB), transition when matching is enough.
- **Tag and trade** allowed (rare, as in the pro game).
- **Tag position** is where he played most last season (pro rule), shown before you tag.
- **Tenders:** RFA level by price against his market and the pick he'd bring back; ERFA by the team's view.
- **Offer sheets:** AI teams send them when the player is worth more to them than the sheet plus the pick; matching by
  the planner.

### A4. Rookie deals and the 5th-year option
- Rookie scale and escalators as built.
- **The option** decided from the team's own view (not true overall) and the planner (option amount vs projected value
  in that season), at the pro deadline; #11 flags it.

### A5. The free-agency days
As 09 5f, with these engine pieces:
- **Opening day in hours** (Continue = 1 hour on opening day, as 09 says; the code steps in days today).
- **Verbal agreements** in the negotiating window can **fall through** by the rival gap (a better offer by how much),
  his personality (loyalty, professionalism) and the agent's style, not a flat 5 %. You can break one too, at a
  reputation cost.
- **"Teams he's considering"** list, fogged by your scouts and the agent's openness.
- **Visits, simple version now** (settles 03 R5 vs 09 5f): invite a free agent for a visit (a few a day, limited by
  the calendar); a visit raises his interest and reveals some preferences (#36); AI teams visit too.
- ~~**Tampering: later**~~ _Superseded by #60 (dropped 2026-11-22): tampering is out of the game. What survives is
  a pre-window interest word for your team (00 §13)._
- **Comp-pick effect** shown on each free agent (signing him cancels a projected comp pick, A7).

### A6. Trades
- **The trade finder (v1):** pick a target (player or position) → likely partners and packages; or shop your player →
  likely offers. Built on **your staff's fogged #9 values** (never the AI's true thinking). Up to 8 partners, up to 3
  packages each (placeholder).
- **The trade block:** players with a public tag (Listening, For sale) league-wide; yours shown to AI teams.
- **Incoming AI offers** to you as to-do items with a deadline (2 days; deadline day: hours). Accept · Counter · Decline.
  They don't stop the sim except on deadline day and draft day.
- **"What would make this work?"** (already designed in 09 5b) runs on #9's `answer_trade` reasons.
- **Multi-team trades:** designed in #61 (approved 2026-11-22); built on this engine.
- **Draft-day pick trades** use the same engine (#38 owns the draft room).

### A7. Compensatory picks
- Built formula stays. Add a **projection** ("Likely a 4th-round comp pick") for you (fogged) and for AI teams, so the
  AI weighs a comp pick when letting a player walk or signing a free agent.

### A8. The undrafted scramble
As 09 5d: after the last pick, in rounds. Each team has a **signing-bonus budget (~0.088 % of the cap)** shared across
its undrafted signings plus any guaranteed base it adds. Players choose on money, **opportunity** (the depth chart and
#11's projection at his position), scheme fit and the team's reputation. AI teams bid from their own board. Replaces
today's turn order by draft order with a fixed bonus.

### A9. Holdouts: the money side
- **#40 owns the money and rules; #6 owns the ladder and mood** (stages, public demand, ways out).
- Pro-style fines as rules data: minicamp and camp per day, **bonus forfeiture** (a share of the prorated signing
  bonus), both used (minicamp fines are loaded but unused today).
- A holdout **can last past the cut-down** into the season (rare, as odds), instead of always ending by the cut-down.
- A holding-out player can still be traded; his price includes the holdout.

### A10. The players' side of trades
- **A no-trade clause becomes a real contract term** (negotiated like any part, #45 values it). It **blocks** a trade
  unless he waives it; his chance of waiving depends on the destination (contender, role, location) and his mood. No
  "5+ years of service" rule (not a pro rule; settles 09 5a).
- **The no-trade promise** stays separate (a softer promise, breakable at a credibility cost), as built.
- **Trade requests** as built (unhappy three weeks → For sale).
- **Permission to seek a trade** (a loved feature): from his Contract tab; his agent shops him; mood "Allowed to find a
  new team" (#6 hooks).
- **Reactions** of the player, his old room and his new room: #5 and #6 own them; #40 sends the events.

### A11. Labels and names
- **"Ruthless" replaces "Cutthroat" as the GM label** (#24 Q7; the branch already does it); the team identity stays
  "Cutthroat". The rest of the label review is #44.
- **Trade tags:** Untouchable and Not for sale are two different tags (Rob's review above).
- **No maximum contract length** as a rule (03 B3); 09 5a's ⓘ example becomes "He won't sign for 6 years at his age"
  (his preference, not a rule).
- **Delegated-GM limits** get units (08 I2's "above a set value"): deals that guarantee more than a set amount or
  trade away a first-round pick come to you as to-do items (approve / decline); you set the limits or turn them off.
  **The owner's restrictions** on team building and financing (bonuses and guarantees up front, deals needing his OK)
  moved to #15 (Rob 2026-11-21).

## Part B: the screens
All in 09's frame (sections, sub-row pills, context column, Why?, Delegate). Mgmt stays headless; these are what
the export must carry for Unreal.

### B1. Contracts (Transactions → Contracts)
_Part B fixes what each screen contains; layouts are drawn in the UI pass (Rob 2026-11-21)._
- **All contracts (first tab, Rob):** every player under contract, one row each: cap hit, **% of cap**, years left,
  guaranteed money left, dead money if cut (before / after June 1), trade tag; sortable. **Filter by group** (QB, RB,
  WR, TE, OL, DL, LB, DB, special teams, All). A **group summary table**: each group's cap hit and % of cap beside the
  league average and your rank of 32. A season selector (this season plus the next three).
- **Cap table:** 4 seasons (the planner, A1): each contract's cap hit by season, dead money, rollover, room; a
  **Scenarios** toggle (restructure, cut before / after June 1, extend, trade) showing the change before you commit.
- **Expiring and extensions:** each player with his **risk of leaving** word, the staff's recommended offer, the
  deadline, eligibility; **Extend** (opens talks), **Use staff's offer** (bulk), **Let walk**.
- **Tags and tenders:** candidates with the tag amount by type and position, the tender levels with the pick each
  brings back, the deadline; quick actions.
- **Options:** 5th-year option candidates with the option amount and the staff's projected value that season.
- **Player page Contract tab:** restructure and June-1 designation as actions with before / after cap; permission to
  seek a trade; the no-trade clause.

### B2. Negotiation (09 5a)
As designed, with #9's lines (opening ask pre-filled, rounds left, gap meter, cooling-off ⓘ). The Advanced builder's
parts stay as fields; how much the player values each part waits for #45.

### B3. Trades (09 5b, 5c)
As designed, plus: **Make a trade** (Rob 2026-11-21): a button on the Trades screen (and on any player or team page)
that opens the trade board with a team you pick, empty or with that player added; you build both sides, **Offer
trade** sends it, and their GM answers (accept, counter, decline, with reasons and "What would make this work?").
Also **finder results** (partners as rows, packages under each, your staff's value of each side, a fit
word for their need); the **trade block** as a table view; **incoming offers** in the context column's To-do. Deadline
day as designed (5c).

### B4. Free agency (09 5f)
As designed, plus the opening-day hours, the "teams he's considering" list, visits, and the comp-pick effect column.

### B5. Undrafted scramble (09 5d)
As designed, plus the bonus budget bar (spent / left) and the opportunity indicator from #11.

### B6. Transaction log (Transactions → Transaction log)
Every move league-wide with #10's **Why** column (reason, decider, line), filters by team, type and date; contract
details public as in the real league (headline figures; incentives and vesting hidden, `visibility.json`).

## AI teams
Use the same engine: the planner prices, #10 picks, #40 builds. The fixed restructure → cut → trade sequence, the
hidden FA bar (already replaced on the branch), turn-order undrafted signing and every true-overall gate go.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Teams over the cap at any point after week 1 | 0 |
| Teams in "cap hell" (room under 2 % of the cap three seasons running) | rare; watch |
| Restructures per team per season | about the pro rate (research before tuning) |
| AI June-1 designations a season | a handful league-wide |
| Top-10 QB / WR / CB / Edge / LT reaching FA (Edge and LT added, Rob 2026-11-21) | 0–5 % (#9) |
| FA deals that are one year | about 78 % (fa-contract-prices.md) |
| Player trades a year | 40–70 in three bursts (trade-patterns.md; branch runs 103–112: watch) |
| Verbal agreements falling through | a few % overall, more with a big rival gap |
| Undrafted bonus budgets used | most teams near their budget |
| Holdouts lasting into the season | rare (0–2 a season) |
| No-trade clauses waived | most, when the destination is good for him |

## Build notes
- `cap_planner` module: per team, 4 seasons, from contracts and #11's projection; prices moves for #10.
- Remove the true-overall gates (`ai_tags`, `ai_fifth_year_options`, `ai_resign`, star retention, core extensions,
  `holdouts_at_camp`, `udfa_contract`); read the team's view.
- `Contract` gains a no-trade clause; trades check it and ask for a waiver.
- FA: hours on opening day; verbal fall-through model; visits; considering list; comp-pick projection.
- Undrafted scramble with budgets and player choice.
- Holdouts: minicamp fines, forfeiture, in-season holdouts.
- Trade finder, trade block, incoming offers (to-do with deadlines).
- Remove dead code (`ai_resign_standin`, `standin_free_agency`).
- Export the planner, finder results, offers, the block, the log with Why; saves migrate forward.

## Questions for Rob
1. **#40 builds the deal, #9 values it, #10 decides** — the split above? _Recommend yes._
2. **The cap planner prices every move over 4 seasons**, with future cap pressure as a cost so the AI never spirals?
   _Recommend yes._
3. **Every AI gate reads the team's own view**, never true overall? _Recommend yes (#9's rule)._
4. **The 26-week "just signed" block becomes the player's choice**, not a rule? _Recommend yes (not a pro rule)._
5. **Free agency:** opening day in hours, verbal fall-through by rival gap / personality / agent, a fogged
   "considering" list, simple visits now, tampering later? _Recommend yes._ _(Tampering later dropped by #60.)_
6. **Trades:** a finder on your staff's fogged values, a trade block, incoming offers as to-do items that stop only on
   deadline and draft day, multi-team trades later? _Recommend yes._ _(Multi-team trades: #61.)_
7. **Undrafted scramble** with a bonus budget and players choosing by money and opportunity? _Recommend yes._
8. **Holdouts:** #40 the money and rules, #6 the ladder; holdouts can rarely last into the season? _Recommend yes._
9. **No-trade clause as a real contract term** that blocks trades unless waived, no service rule; permission to seek a
   trade? _Recommend yes._
10. **Names:** Ruthless for the GM label, "Not for sale" as the tag, no maximum length rule, approval limits in
    guaranteed money / first-round picks / Franchise or Cornerstone players? _Recommend yes._
11. **Screens B1–B6** as above? _Recommend yes._
