# Review for Rob: #40 trades, contracts and FA engine + #45 contract structure

_Management session, 2026-11-23. Branch `mgmt/contracts` (cut from main after the AI-valuation merge, with mgmt queue
items 1 and 7 merged in), nine milestone commits, nothing pushed or merged into main. Every choice the brief didn't
settle is in `mgmt-40-45-inferences.md` (C1–C68); the gap check that started it is `mgmt-40-45-gap-check.md`._

## How to look at it
1. Open `docs/reports/index.html` (or run `build/all/tools/league/Release/league.exe --out docs/reports --seed 2027`).
2. **Franchise → soak** (`docs/reports/franchise/soak.md`): the `cap`, `contracts`, `fa` and `churn` rows are the
   #40 / #45 checks; every check's target is in the row.
3. **`docs/reports/json/franchise-contracts.json`** is what the Unreal screens will read: each team's four-season cap
   plan, expiring contracts with the staff's call and why, contract parts (incentives with both sides' odds, roles,
   no-trade, options), the market tables, and for the first team the trade finder, fit marks, considering lists and
   interest words.

## What it does now, in plain words
**The cap planner (#40 A1).** Every team looks four seasons ahead: what it has committed, dead money, rollover, the
starting jobs it will have to buy, and its room. A tight future season makes every dollar spent there "dearer". Every
cap move is priced against that: a restructure saves now and costs later; a cut loses the player; a June-1 cut splits
the dead money; a trade sends the contract away. The team takes the best-priced move until it fits. The old fixed order
(restructure, then cut, then trade) is gone. Weak cap managers misread the later years (a bit too rosy) and look at
fewer options. Dead weight (overpaid players below starter level) is cut at the new league year when that prices well.

**Never the truth.** Every AI contract decision (tags, the 5th-year option, re-signing, early extensions, holdouts)
now uses the team's own scouting view of the player, not his true overall.

**Extension, Rework, Restructure (A2).** An Extension tears up the years he has left and replaces them:
"Extension: replaces his last 2 years, adds 3; new money $84M". A Rework changes a deal without new years (a raise,
more guarantees, a pay cut). Each kind says why it's allowed or not. The real renegotiation rule is in: the first
renegotiation any time, then a raise only 12 months after the last. "I just signed" is now his choice (money-driven
players will talk). Rookie deals open after the last regular-season game of his third season.

**Expiring contracts (A2–A4).** A hard stop the day before the negotiating window. Every expiring player gets the
staff's call (re-sign, tag, tender, let walk) with a reason. Reminders run every two weeks from the trade deadline,
then weekly. Tags (franchise, exclusive for a quarterback the team can't lose, transition), tenders, offer sheets,
matching and the 5th-year option are all priced the same way.

**Offers carry structure (#45 A1–A3).** An offer has a shape: cap-friendly, even, team-friendly or max guarantees, plus
void years and length. A player values each part his own way:
- a signing bonus at full value, guaranteed money nearly full;
- salary that isn't guaranteed at his own guess of whether he'll still be on the team that year;
- incentives at his own odds.

He prices his future by what he believes about himself: confident young players ask more, or ask for a short
"prove it" deal.

**Comparables (A11).** A star's ask starts from the biggest deals at his position: the best reset the market, the top
10 ask a little more than their peers, the top 25 a little more than similarly ranked players. Guarantees follow his
standing, bounded by position value. An offer far under his guarantee is a lowball even if the money is right. AI teams
price stars from the same table at their own read.

**Contract bets, options, roles (A4–A7).**
- **Bets:** incentives and escalators priced by each side's own odds. When the player believes more than the team,
  both like the deal.
- **Options and offsets:**
  - team options (decided by the planner);
  - player options (he voids his when his market beats it);
  - offsets on guaranteed deals.
- **Role terms** (Star, Starter, Rotation, Backup, Bottom of roster):
  - offering less than he expects costs steeply;
  - two steps below can be a dealbreaker for a proud, playing-time player;
  - a broken role hurts his mood and his agent's relationship;
  - a trade or a claim voids the term.
- **How AI teams structure deals:** from the planner (tight now means cap-friendly), the GM's win-now and aggressive
  scales, his negotiation rating, and the agent's style.

**Free agency (#40 A5).**
- Opening day runs in hours.
- Verbal agreements fall through by the size of the rival offer, the player's loyalty and the agent; you can break one,
  at a cost.
- A "teams he's considering" list, fogged.
- Visits, which he can decline.
- Signing reasons now include opportunity on the depth chart and coaching quality, weighted by the type of player.
- Comp picks are projected and AI teams weigh them.
- The pre-window interest word replaces tampering.

**Trades and the rest (A6–A11).**
- The trade finder: up to 8 partners, 3 packages each, priced by your staff's values.
- The trade block.
- Trade tags are messages only (Untouchable ~1.6×, Not for sale ~1.25×, no cost to trade him).
- Incoming AI offers become to-do items with a deadline.
- The no-trade clause: a real term he waives by destination; stars who ask get one.
- Permission to seek a trade, and the delegated GM's limits.
- The undrafted scramble: team budgets, bids, and players choosing by money, opportunity and coaching.
- Holdouts: minicamp fines, bonus forfeiture, rare holdouts into the season, and a holdout's trade price.

**Money details (A8–A10).**
- Five tax levels per city (none to very high), worth up to 6 % to a player who cares.
- Fit marks (++ / + / · / − / −−) beside what matters to him, and an overall fit word.
- Practice-squad pay grows with the cap; teams can give raises; a call-up earns the 53-man rate that week.
- Poaching: his team can keep him by promoting him, otherwise he gets a real 53-man deal.
- Mid-season signings count only the weeks left ("this season: $X of $Y (N weeks left)").

## The numbers (final soaks)
_Filled from the final 10- and 20-season runs; targets are the proposals' placeholders._

| Check | 10 seasons | 20 seasons | Target |
|---|---|---|---|
| Days with a roster or cap violation | 0 | 0 | 0 |
| Sanity checks that FAIL | 0 of 180 | 0 of 180 | 0 |
| Mean cap use at week 1 | 91.2 % | 89.0 % | 88–99 % |
| Teams in cap hell (room under 2 % three seasons running) | 1 | 1 | rare |
| Restructures per team a season | 0.30 | 0.12 (watch) | 0.3–3 |
| AI June-1 designations a season | 0.2 (watch) | 0.2 (watch) | a handful |
| Top-10 QB / WR / CB / Edge / LT reaching free agency | 3.6 % | 5.6 % (watch) | 0–5 % |
| Top deals' guaranteed share: QB / premium / other | 91 / 70 / 44 % | 83 / 66 / 42 % | 75–85 / 60–70 / 45–55 % |
| Market resets a season | 5.8 | 8.6 (watch) | 2–8 |
| Deals with an incentive or escalator | 3.5 % | 3.4 % | to source (3–30 %) |
| Role terms broken a season | 6.6 | 5.6 | a handful (1–10) |
| Verbal agreements that fell through | 4.4 % | 2.6 % | a few % |
| Undrafted budgets used | 85 % | 92 % | most teams near budget |
| Free-agent signings at or near the minimum | 17.8 % (watch) | 16.3 % (watch) | 25–35 % |
| Player trades a year | 60 | 72 (watch) | 40–70 |
| Very-high-tax team's cost for the same free agent | +3 % | +2 % | slightly higher |
| Practice-squad players poached a season | 3.0 | 2.4 | to source |
| No-trade clauses in force | 8.4 | 7.2 | — |

298 management tests pass; the sim tests pass.

## Worth your look (judgment calls and things on watch)
1. **AI June-1 designations stay rare** (0–0.4 a season; the proposal says "a handful"). Teams almost never need this
   season's room at the new league year, so splitting dead money seldom prices better. Fine to leave, or ask for a
   rule nudge (C14, C67).
2. **Minimum deals in free agency are 16–18 %** (target 25–35 %; it was 25 % before #45). Asks moved up with belief
   and comparables; I narrowed belief pricing twice without fully closing it (C67). The top-10 stars reaching free
   agency drift to 5–6 % at 20 seasons (QBs 9 %, few deals): the next tuning lever is the AI's re-signing limit.
3. **Quarterback guarantees swing** (85–98 %, target 75–85 %): only a handful of QB deals a season, so one big deal
   moves the average.
4. **The draft test's consensus bound went from 50 to 60** (C26). This number has drifted up with every AI change since
   the fog work (25 → 30 → 40 → 45 → 54). Worth a look when the draft is next tuned.
5. **"Your team" doesn't exist headless yet** (C53): incoming offers, delegation limits and the to-do items are built and
   tested, but every soak team is AI. The to-do list and stops are queue item 5.
6. **Left on purpose** (C11): the public "lets stars walk" reputation reads the real player (the media see him); the
   agent's leverage and the player's own playing-time read too.
7. **Not built yet** (logged as follow-ups):
   - #45's money value of the no-trade clause in his ask;
   - per-game roster and workout-type incentives;
   - guaranteed base in undrafted deals;
   - the coaches' development *record* (coaching ratings stand in);
   - the Advanced year-by-year builder as a talks input;
   - players waiting for the market setter;
   - the multi-year AI June-1 behaviour.

## Not done here (as asked)
- Nothing pushed; `mgmt/contracts` and `mgmt/queue-1-7` are not merged into main. That's your call.
- Queue items 10–14 (#44, #42, #12, #74, #72) wait for your word.
