# #69 Player valuation, draft and pro: full review — proposal

_Status: **approved 2026-12-03** (Rob: Q1–Q8 yes). Rob 2026-11-21: one end-to-end review of how players are valued everywhere, last in
the backlog. Management (valuation, trades, draft, contracts, free agency, re-signing). Every number is a placeholder
to tune in soak._

## What exists today (built; file references are mgmt/src)
There's **no single value function**: value is worked out in about five places, each with its own units, position
weight and age model. The one shared piece is the team's **projection** (#11, `projection.cpp`), read by trades, free
agency targeting and the roster's `w.value`.

| Where | How it values a player | Position weight | Age | Reads |
|---|---|---|---|---|
| **Trade value** (#9, `valuation.cpp`) | 4 seasons of (convex worth at his risk level − replacement) × keep chance × games × role × money | market pay share ^0.7, + GM slider × 0.03 | the projection's curves | the team's beliefs |
| **Draft pick chart** (`draft.cpp`, draft.json) | a fixed chart: 1000 at #1, 433 at #10, 197 at #32, 90 at #64; future picks × 0.85 / 0.6 | none | none | — |
| **Draft board** (`player.cpp`) | 0.6 × overall + 0.4 × potential + a position shift (QB +3 … ST −14) + role; linear | board-point shifts | none | scouts' fogged view |
| **Market price** (`contracts.cpp`) | the position's top pay share × a curve on overall (58 → 94), age cut, ±15 % production | pay share, linear | its own table | **the true overall** |
| **Asks, bids, re-signing** | from the market price, then self-belief, comparables, GM price factor | as the market | as the market | true overall, then layers |
| **Roster worth** (`w.value`, cap planner, expiring) | overall over replacement, linear, minus cost per $M | none | a policy age penalty | the team's beliefs |
| **Contract grades** (#72) | 0.85 × max(market, comparables) with its own age curve | as the market | a fourth age curve | market |

**Where they disagree:**
- **A prospect and a pro of the same projected worth aren't priced alike:** prospects go through the linear board and
  a fixed pick chart; pros through the projection and the convex curve. Nothing ties a pick's chart points to the
  worth of the player usually taken there, so the picks-for-players exchange rate is unanchored.
- **Four different position weights** (trade, pay, draft, and the GM slider applied three ways); #34's approved
  position values (`position-values.json`) aren't read by anything yet.
- **Fog:** the market price reads the true overall while trades read beliefs.
- **Units:** roster worth and the cap planner are linear in overall points; trade value is convex.
- **Four age models** (projection, market, grades, roster policy).

**Soak today** (20-soak-register, 10 seasons, 2026-11-25): value against truth correlation 0.66 (ok); top contract
per position tracking value 46.7 against 80–100 (watch); contract grades and several #62 trade rows on watch; no
draft bust or starter rates by round yet; #62's "bad contract dumped for nothing" probe a known hole.

**Not built yet that #69 needs:** #34 wired in, #109 AI draft logic and mocks, #38 draft board and draft day, #57
rating ranges by position, #76 draft grades, #125's GM hot-seat shift.

## The design
1. **One worth function** (Q1): every system reads one **worth** for a player: his projected seasons (the #11
   projection: growth, decline, injury, keep chance), each season's worth on the one convex curve against his
   position's replacement level, weighted by the team's horizon. One unit (worth points), one age model (the
   projection's), one fog rule (the reading team's beliefs; the player's own self-belief for his ask).
   - Trade value **is** worth (as today, with the money term).
   - Roster worth, the cap planner, cut and keep decisions and the expiring list move from linear overall points to
     worth.
   - Contract grades read the same worth and age model.
2. **One position weight** (Q2): #34's position values set the replacement levels and position weights for worth,
   the market and the draft alike; the GM's position slider applies once, to worth, everywhere. The three separate
   weights (pay share ^0.7, pay share, board shifts) go.
3. **Money from worth** (Q3): a player's market price is his worth turned into dollars by **one exchange rate** (the
   league's dollars per worth point, set by the cap and measured each season from what the market actually paid),
   shaped by the position's pay share and the age cut that worth already carries. AI bids and re-sign limits read
   the bidding team's worth (beliefs, not the true overall); asks keep the player's self-belief, comparables and mood
   layers on top.
4. **Prospects on the same scale** (Q4): a prospect's draft value is his **expected worth**: the projection run from
   his scouted range (#57's rating ranges, the scouts' bands), his bust and boom odds and the rookie contract's
   cheap years (worth minus his scale pay, the surplus). Boards rank by expected worth plus need and the GM's
   draft lean (#44); the linear board formula goes.
5. **Picks from history** (Q5): a pick's value is the **expected worth of players taken at that slot**, measured in
   the soak's own drafts (a rolling average over seasons), with the class strength (#38's tiers) and the original
   team's projected slot on top. The fixed chart (the classic trade chart) is **the AI trade market's price**, not worth
   (Rob 2026-12-03, after the research): a pick's worth follows the flatter on-field curve from slot history. Future
   picks in player trades about **× 0.6–0.7** a year (was × 0.85; real convention about a round lower), draft-day
   × 0.6 / 0.55 as built. GM types (an analytics GM's flatter chart, the trade-up premium) lean on top, as today.
6. **The consistency checks** (Q6): soak rows that prove the systems agree:
   - **price parity (on worth):** a prospect, a pro and a pick of the same expected worth carry the same worth within
     about ±15 %; the **AI trade market** prices picks on the steeper market curve (the built chart) on top, so the gap
     between market and worth is an edge a sharp team can find (its size a fixed tuning value; difficulty may size it when #51 is scoped, Rob 2026-12-03);
   - **market tracks worth:** top contract per position follows #34 (the watch row to 80–100);
   - **draft by round:** starter and bust rates by round, and surplus by round, inside real-league shapes;
   - **no free lunch:** #62's probes (including the bad-contract dump) fail as they should;
   - value against truth stays at 0.66 or better.
7. **Real-league patterns** (Q7): a research pass before tuning (published only): draft pick value curves and
   surplus by round (the published finding that late first-round picks return more surplus than top picks), rookie
   contract surplus, how often each round produces a starter, the free-agent market's overpay pattern, and position
   pay shares. These become the bands in Q6.
8. **Order** (Q8): #69 is built **after** #34's wiring, #109, #38, #57 and #76 (its inputs), as the backlog already
   says. The design here is settled now so those builds aim at one worth function instead of adding more of their
   own.

## What you see
- The player page and trade screen show one **value** (worth, as your staff believe it) and the contract's surplus;
  draft boards show expected worth with the range; the pick in a trade shows its expected worth at the likely slot.
  Labels as #24 and #70 set them.

## Soak checks
- Price parity within ±15 % across prospect, pro and pick of equal expected worth.
- Top contract per position tracking #34 (80–100); value against truth 0.66+.
- Draft starter, bust and surplus rates by round in the real-league bands (Q7).
- #62's exploit probes all failing as intended; no position systematically under- or overpaid.

## Interactions
#9 trade value · #11 projection · #34 position values · #44 GM sliders · #45 contract parts · #57 rating ranges · #62
trade pass · #72 contract grades · #38 draft board · #76 draft grades · #109 AI draft · #125 GM hot seat · #80 · cap
planner · free agency · re-signing · #85 exploit pass (next).

## Questions for Rob
- **Q1.** One worth function (projection → convex worth over replacement → horizon), one unit, one age model, one fog
  rule, read by trades, roster decisions, the cap planner and contract grades? _Recommend yes._
- **Q2.** #34's position values as the one position weight everywhere, the GM's slider applied once? _Recommend yes._
- **Q3.** Market price as worth × one league exchange rate (measured from what the market paid); AI bids and re-sign
  limits from the bidding team's beliefs, not the true overall? _Recommend yes._
- **Q4.** Prospects valued as expected worth (range, bust and boom odds, rookie-contract surplus), replacing the
  linear board formula? _Recommend yes._
- **Q5.** Pick value from the expected worth of players taken at each slot, measured from the league's own drafts,
  the fixed chart only to start a new league? _Recommend yes._
- **Q6.** The consistency checks (price parity ±15 %, market tracks worth, draft rates by round, exploit probes)?
  _Recommend yes._
- **Q7.** A published-findings research pass on real draft value, surplus by round, starter rates and free-agent
  pricing before tuning? _Recommend yes._
- **Q8.** Build after #34's wiring, #109, #38, #57 and #76; design settled now so those aim at the one worth?
  _Recommend yes._

## Rob's answers (2026-12-03)
- **Q1–Q8** yes. Backlog: #145 unused valuation keys clean-up. Q7's research pass started the same day.
- **After the research** (`reports/Draft value and player pricing.md`, Rob 2026-12-03): **Q1** the AI's steep pick
  market stays apart from true worth (parity applies to worth; the market gap is an edge, a fixed tuning value until #51 is scoped);
  **Q2** future picks in player trades about × 0.6–0.7 (tune in soak). The report's bands (starters by round, pay
  shares, overpay, releases, veteran prices in picks) are the Q6 soak targets.
