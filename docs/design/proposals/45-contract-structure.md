# #45 Contract structure, contract bets, take-home pay and practice-squad pay — proposal

_Status: **approved 2026-11-21** (all eleven yes, with Rob's changes in "Rob's review": five tax levels, five fit
levels, Rob's role list, void years in the quick offer). Group 6b, after #44. Merges #59 and #64. **A11 (asks anchored on comparables) added 2026-11-22 from #73, which merged in.** Facts behind it:
`45-what-exists-notes.md`. Every number is a placeholder to tune._

## Where things stand
- **The contract can hold structure** (base by year, prorated bonus, full and injury guarantees with vesting,
  likely / not-likely incentives with the next-year true-up, void years, the 5th-year option, the veteran benefit).
  Roster and workout bonuses exist as fields nothing sets; no player option, no-trade clause, offsets or escalators
  beyond the rookie one.
- **Offers carry no structure:** an offer is years + APY (+ promises). The structure is filled in afterwards from
  fixed tiers (bonus share 42 / 30 / 8 % for star / starter / depth, guaranteed years 2 / 1 / 0).
- **A player judges APY only:** he accepts at about 96 % of his ask with years within ±1; in free agency he ranks
  offers by APY ÷ ask and ignores years. Bonus, guarantees, incentives and cash timing are never valued, and his ask
  prices today's overall, never his future.
- **Incentives** are built for the cap but no one ever offers one. **Roles** can't be written into a deal.
- **Taxes** are a city label (low / medium / high) worth up to ±5 % on the ask; no rates, cost of living or take-home.
- **Practice squad:** fixed $14K / $22K a week, counted on the cap as paid; a call-up pays nothing extra; a poached
  player always gets a one-year minimum. Mid-season signings carry a full season's base (not prorated).

## Rob's review (2026-11-21)
- **Non-guaranteed salary's weight** starts at **1 − his own estimate of the chance he's cut before that money is
  paid**, so it depends on the player, not a fixed number: a star's year 1 is about 0.95, a depth player on a
  crowded roster's about 0.6–0.7, and later years fall as his estimated cut risk compounds (placeholders).
- **"Contract bets"** is Rob's term (2026-11-20) for the whole idea, not only incentives: each side prices the same
  deal on its own belief. Incentives, escalators, short deals, options and guarantees are the tools that turn a gap
  in belief into a signed deal.
- **Escalators:** only the rookie one (proven performance, rounds 2–7) exists; A4 adds negotiated escalators.
- **His self-belief (Q3) is rooted in the fog model:** the player has his own read of his potential (true potential
  plus noise that narrows with age and experience), shifted up by ego and financial ambition and pulled toward today
  by a security need; his agent's read blends in (sharper with the agent's Negotiation, #42). It runs through #11's
  projection with that belief in place of the team's.
- **How incentive odds are calculated (Q4):** each side projects the stat for the season (#11's projection: expected
  role and snaps, production, injury risk) with a spread from its uncertainty, and the odds are the chance the
  projection clears the threshold. The team uses its scouts' view; the player his self-belief. Example: a
  1,000-yard incentive; your staff project 880 ± 200 (about 27 %), he believes 1,050 (about 60 %).
- **Players value roles:** "playing time / role" is one of the 13 preferences (00 §6); A6 reads it.
- **Waiver claims:** a claiming team takes on the rest of his contract (base salaries, guarantees, incentives,
  options); the signing bonus stays with the old team as dead money. **Built** (contracts.cpp `on_claim`), matching
  the pro rule. The player doesn't choose, so A2 doesn't apply; **a role term voids** on a claim or trade (the new
  team never agreed to it), and the player's mood handles any change.
- **A8 simplified (Rob):** no take-home line and no real rates. A **tax scale a little wider than low / medium /
  high**: **None · Low · Medium · High · Very high** per city (placeholder), used only as a consideration for the
  player you're negotiating with, by his taxes preference. Cost of living dropped.
- **A9 vs the pros:** matches. Practice-squad pay in the real league is a weekly minimum by experience tier that
  rises each year (we use a cap share for the rise), teams may pay more to keep a player, an elevated player gets
  the 53-man weekly rate, and a poached player must be kept on the 53 and paid for 3 weeks. Real pay is weekly, so
  a mid-season signing counts only the weeks left.
- **Proration shown:** wherever a mid-season contract appears (signing, offer, Contract tab, cap table), it shows
  "this season: $X of $Y (N weeks left)".
- **Fit marks (Rob):** today the negotiation header shows what matters to him (words with a confidence meter) but
  not how your team fits it. Added: beside each preference that matters, a **fit mark** for your team on five
  levels (Rob): **green ++** (great fit) · **green +** (good fit) · **grey ·** (neutral) · **red −** (poor fit) ·
  **red −−** (bad fit), with the word on hover (e.g. "Winning: matters a lot ++ we're contenders"; "Taxes: matters
  some − High"), fogged by the same confidence, plus an overall fit word. The same marks show on the free-agency board
  and the player page's Contract tab.

## Principles
1. **A deal is its parts.** Every part has a value to the player and a cost to the team, and they differ.
2. **Both sides bet on beliefs.** The player prices his future by what he believes; the team by its scouting band.
   Structure is how a gap in belief becomes a signed contract (Rob 2026-11-20).
3. **Personality, not dice.** How a player weighs each part comes from his traits and preferences (#27); how an AI GM
   structures comes from his philosophy (#44) and the cap planner (#40).
4. **No chores.** The staff build a sensible structure for every offer; the parts are there when you want them.

## Part A: the engine

### A1. Offers carry structure
An offer is the whole contract: base salary by year, signing bonus, guarantees by year (full or injury), roster and
workout bonuses, per-game roster bonuses, incentives, escalators, options, void years, a no-trade clause (#40), and a
role term (A6). **Quick offer:** your staff fill the structure from a shape you pick (**Cap-friendly now**: back-loaded, bonus
spread, low hit now · **Even** · **Team-friendly later**: front-loaded cash, cheap later years · **Max guarantees**:
more guaranteed, lower total), priced by #40's planner, plus **void years (0–4)** and length. Cash timing and cap
timing are separate: a front-loaded deal paid mostly as a signing bonus, with 2 void years added, pays him early
and spreads the cap hit over more seasons (Rob 2026-11-21). **Advanced** (09 5a) edits any part **year by year**:
base, bonuses, guarantees, incentives, escalators, options and void years.

### A2. How a player values a deal
- **His value of an offer** = the sum of each part × his weight for it, over the years, discounted by when it's paid
  (Rob's starting point):

  | Part | His weight (placeholder) |
  |---|---|
  | Signing bonus | 1.00 |
  | Fully guaranteed salary | 0.95 |
  | Injury-only guarantee | about 0.80 |
  | Non-guaranteed salary | falling each year by **his own read** of the chance he's cut first |
  | Roster bonus | like that year's salary, a little more for being paid early |
  | Per-game roster bonus | by his health (injury proneness, age) |
  | Incentives, escalators | 0.3–0.7 by how likely **he** thinks he is to hit them |
  | Years | by his security vs prove-it preference |
  | Role term, promises | by his playing-time / role preference |

- **The weights come from his traits:** financial ambition (total money), a security need (guarantees, years),
  confidence and ego (values incentives and escalators more), age and injury history (guarantees, per-game bonuses).
- **He accepts** when his value of the offer reaches his ask (in value, not APY), within his flexibility. **In free
  agency** he ranks offers by his value, then his preferences (A8 signing reasons, #40), not APY ÷ ask.

### A3. He prices his future, not his present
- His ask values each year against what **he believes** he'll be worth then: his own imperfect read of his potential,
  his agent's read (#42) and his personality (confidence and ambition push it up, a security need pulls it toward
  today). Uses #11's projection with his belief in place of the team's.
- A young player with a big belief gap asks for one of: a **short "prove it" deal**, a **higher price**, or
  **escalators** that pay if he gets there. Which one depends on his traits.

### A4. Incentives and escalators
- **Types** (placeholder list): playing time (snap share, games started) · statistical (position-appropriate:
  yards, sacks, interceptions…) · honours (all-league teams, awards) · team (playoffs, wins) · per-game roster
  bonuses · **escalators** (next year's salary rises if a threshold is hit; the rookie one stays as built).
- **Cap rules as built:** likely / not-likely by last season (pro rule), true-up the next year.
- **Escalator specifics (placeholders, tune in soak):** a trigger (playing time %, a stat threshold, an honour, a team
  result) in a season raises a later year's base by a set amount or to a set figure; one or more steps; counts on the
  cap when earned (as the rookie escalator); valued by each side's odds as incentives are. Position-appropriate
  stat triggers come from one data list.
- **Contract bets:** the player values an incentive by his own odds of hitting it, the team by its scouts' odds.
  When the player believes more, both think they won. **Hindsight** feeds the news ("bet on himself", "the escalators
  that never paid out").

### A5. Options and terms
- **Team option** (with an option bonus), **player option** (rare; stars), **void years** (as built, at most 4),
  **no-trade clause** (#40), **offsets** on guaranteed rookie deals (pro rule: if cut, the next team's pay offsets
  the guarantee).
- The player values options by his belief (a team option is a cost to him if he thinks he'll outplay it).

### A6. Roles as a lever
- **His expected role** comes from his self-belief (A3) and his current standing: a superstar expects Star or
  Starter, a fringe veteran Backup or Bottom of roster.
- **No hard limits, steep odds (Rob's rule):** meeting his expectation costs nothing extra; one step above gives a
  small discount (placeholder about −5 %); **each step below** raises his ask steeply (placeholder +15 % one step,
  +50 % two). **Dealbreakers come from personality, not a rule:** a player with a strong playing-time / role
  preference plus ego treats two steps below as a dealbreaker (no money moves him); a money-first player (high
  financial ambition, low role preference) can be bought into a lesser role, like the veteran who takes a backup
  job for a big cheque. So a superstar offered Starter pays about normally; offered Rotation, most refuse at any price, a
  few take the money.
- **Role terms** you can offer (Rob 2026-11-21): **Star** · **Starter** · **Rotation** · **Backup** · **Bottom of
  roster**. Written into the deal's terms. Names placeholder until #70.
- He values a role by his playing-time / role preference; a role meeting his expectation can close a gap, one below
  it widens it.
- **Kept or broken:** tracked by starts and snap share across the season, with #7's nuance (rest, injury and
  unavailability never count). Not kept: his mood (#6), the agent relationship (#42), and, if he's influential, the
  room (#5). Uses the same machinery as promises, but it is a contract term, so the agent remembers it.

### A7. How AI teams structure deals
- **#40's cap planner** prices each structure over 4 seasons; the best wins.
- **The GM's philosophy (#44):** win now pushes money into later years; cap-tight teams use bonuses to lower this
  year's hit; cautious GMs prefer escalators and short deals; aggressive ones lock in long. His **negotiation rating**
  finds better structures more often.
- **The agent (#42):** tough agents push guarantees; coachable agents accept other mixes.

### A8. Taxes (was #64, simplified by Rob)
- Each team city gets a **tax level: None · Low · Medium · High · Very high** (placeholder), replacing low / medium /
  high. A player weighs it by his **taxes** preference as a consideration in A2's value (placeholder: up to about
  ±6 % for a player who cares most). No take-home line, no rates, no cost of living. Agents can raise it in talks
  ("he'd rather be somewhere with no state tax").

### A9. Practice-squad and call-up pay (was #59)
- **Practice-squad pay as a share of the cap** (grows with it), with restricted and veteran rates (to source); a team
  can **pay a practice-squad player more** than the minimum, to keep him or to compete with a poaching offer.
- **Call-up week:** an elevated player earns the 53-man weekly rate for that game (pro rule).
- **Poaching offers** are real 53-man contracts: at least the minimum and 3 weeks on the 53 (as built), and teams
  may offer more years or money; the player chooses by A2's value and opportunity.
- **Cap:** practice-squad pay counts as paid (as built). **Mid-season signings** count only the weeks left (a bug
  fix: today they carry a full season).

### A10. Minimums and data fixes
- **Minimum salaries grow with the cap** (Rob's earlier change, in the data); 03 B2's "+$45K a year" is updated to
  match.
- **Practice-squad protection scope** to the weekly rule is already queued (mgmt queue item 7).

### A11. Asks anchored on comparables (Rob 2026-11-22; replaces #73 player finances)
Real stars want to be paid like, or a bit more than, the players they compare themselves with, and guaranteed money is
the measure of respect. So for better players **the ask starts from other contracts**, not only from #9's value.
- **The market table:** each position keeps its current contracts ranked by **money a year** and by **guaranteed
  money**. Older deals count by their **share of the cap** when signed, so a $40M deal from three years ago is worth
  about $46M today.
- **His standing** = where he believes he ranks at his position (his fogged read of his value, with his agent's).
- **His anchor by standing** (placeholders), applied to money a year and guarantees separately:

  | Standing (his belief) | Anchor |
  |---|---|
  | Best at his position (top ~3) | **Reset the market:** the biggest current contract +2–8 % |
  | Top 5–10 | **Slightly above the other top 5–10 players:** the average of their contracts +0–3 % |
  | Top 25 / solid starter | **Better than similarly ranked peers:** the average of contracts ranked about 3 either side, +0–3 % |
  | Depth and late-career veterans | No anchor: #9's value and the market as before; little guarantee demand (no leverage) |

- **Guarantees rise with standing:** the guaranteed ask follows the same anchor, so stars ask for the most guaranteed
  money and depth players ask for little. **An offer well below his standing's guarantee counts as a lowball** (the
  existing rule: mood and the agent relationship), even if the total is right.
- **Personality sets how hard he pushes:** ego and financial ambition (and an ego-driven agent, #42) set his point in
  each band and whether he insists on the record; some stars want the biggest guarantee even without the biggest
  money a year.
- **The gap is the negotiation:** the team prices from the same table but with **its own read of his rank**. If you
  rank him 12th and he thinks he's 6th, that's the argument; #45's structure tools (incentives, escalators) or a
  holdout settle it.
- **The market moves:** when a peer signs, everyone's anchor at that position moves (leapfrogging); players near the
  top sometimes wait for the market setter to sign first (odds). Teams resist through #40's cap planner: if nobody can
  fit a record, his ask comes down or he sits, so the market can't run away.
- **Seeding the first market:** league setup generates each position's contracts by position value (#34), so the
  table starts realistic.
- **On screen:** the comparable contracts drawer (09) lists the exact deals his agent points to ("He wants more than
  the $52M Jackson got"); Why? already names comparables as a factor.

## Part B: the screens
- **Contract helper (Rob 2026-11-21):** a Handbook section (09 6f) explaining common contract methods and cap moves
  with worked examples; every builder part, quick-offer shape and Contract-tab action has an ⓘ linking to its entry.
- **Negotiation (09 5a):** the quick offer's shape picker; **fit marks** beside what matters to him; the Advanced
  builder's parts show **his value** of each part beside **your cost**; a role-term picker; incentives with **his odds** and
  **your staff's odds** side by side (the bet made visible).
- **Player Contract tab (#40 B1c):** incentive progress this season, the role term and whether it's being kept,
  options and their deadlines.
- **Practice squad (12):** each player's pay, with "raise his pay" to keep him.
- **Proration line** on any mid-season contract: "this season: $X of $Y (N weeks left)".
- **Free-agency board:** fit marks per player for your team.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Top deals: guaranteed at signing, **by position value** (A11) | placeholders to source: QB about 75–85 %; premium positions (edge, LT, WR, CB, DL) about 60–70 %; others (guard, centre, RB, LB, S, TE) about 45–55 % |
| Market resets | a handful a season league-wide; the top deal at each position grows a bit faster than the cap but holds a realistic cap share by position |
| Asks by standing | top-5–10 asks sit slightly above their top-5–10 peers; top-25 above similarly ranked peers |
| Free-agent deals that are one year | about 78 % (repo research) |
| Deals at the minimum | about 29 % (repo research) |
| Deals with incentives | to source |
| Escalators and incentives earned | to source; varied by player belief |
| Role terms broken a season | a handful league-wide |
| High-tax teams' cost for the same player | slightly higher, by the players' taxes preference |
| Practice-squad players poached a season | to source |

## Build notes
- `Offer` / `FaOffer` carry the full structure; staff shapes for the quick offer; remove the fixed tier fill.
- Player valuation of parts with trait-based weights, his belief from #11 and his agent; accept and FA choice in value.
- Incentive types and escalators offered and valued; options (team, player, bonus), offsets; role terms tracked.
- AI structure by the planner, GM philosophy, negotiation rating and agent.
- City tax levels (five, data) in valuation; fit marks per preference exported.
- Practice-squad pay as cap shares, raises; call-up pay; poaching offers; prorated mid-season signings.
- Export the parts, his values, odds, role status; saves migrate forward.

## Questions for Rob
1. **Offers carry the whole structure**, with a quick offer built by your staff from a shape you pick? _Recommend yes._
2. **Players value each part** by the weights above, shaped by their traits, and accept / choose by value, not APY?
   _Recommend yes._
3. **Players price their future** by their own belief (with the prove-it / higher price / escalator choice)?
   _Recommend yes._
4. **Incentive and escalator types** as listed, valued by each side's odds (contract bets)? _Recommend yes._
5. **Options:** team and player options, option bonuses, void years, no-trade, offsets? _Recommend yes._
6. **Role terms** (Star, Starter, Rotation, Backup, Bottom of roster) written into deals, tracked with #7's nuance?
   _Recommend yes._
7. **AI structure** from the planner, GM philosophy, negotiation rating and agent? _Recommend yes._
8. **Taxes:** five levels per city, a consideration for the player only (Rob's change)? _Recommend yes._
9. **Practice-squad pay** as cap shares with raises, call-up weekly pay, real poaching contracts, prorated mid-season
   signings? _Recommend yes._
10. **Minimums grow with the cap** (03 B2 updated)? _Recommend yes._
11. **Screens** as Part B? _Recommend yes._

## Suggested backlog items
- **#72 Contract grades and hindsight:** your staff, the media (#55) and fans grade deals at signing and again
  later; "best and worst contracts" lists; feeds GM reputation (#16) and the news.
- **#73 Player finances:** players' spending and savings shaping how much security they want (the broke veteran
  takes any guarantee, the set-for-life star takes a prove-it deal), and post-career stories.
