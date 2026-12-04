# #9 AI valuation rules — proposal

_Status: **approved by Rob 2026-11-20** with every answer under Questions (season worth; Day 3 pick piles only;
star floor 50 % for the two best assets; the inflated opening ask; resends; losing a starter priced inside season
worth, young stars kept; the FA budget; the uncertainty quantile; the moving ask). Group 6 of the implementation
order. Folded into 00 §13. Every number is a placeholder to tune with the soak._

## What exists today

**In the docs**
- **Trade value formula (03 #35; 00 §13):** "AI value = talent × need × fit × age / contract × plan, plus tags". Cornerstones
  rarely moved; lopsided deals rejected. **One trade AI** for everyone, no "smarter" toggle (03 #38). Counteroffers,
  "What would make this work?" (03 #36; 09 5b).
- **AI GMs (03 #39, B9; 00 §13):** same rules and tools as you; multi-year cap planning, weekly roster audits, need / fit
  drafting, **exploit guards**. People with a philosophy on **7 scales**: win now ↔ rebuild · analytics ↔ old school ·
  loyal ↔ ruthless · aggressive ↔ cautious · draft ↔ trades picks · spends ↔ thrifty in FA · positional values. Labels
  emerge (Gambler, Moneyball, Old guard, Patient builder). **No doc says what the analytics scale does.**
- **Tags (03 R2):** every tag is public and changes AI approaches (For sale → more, lower offers; Franchise player → a
  king's ransom). **Behavioural reputation (03 R4)** raises AI caution.
- **Fog (00 §8; 02 F1–F12):** AI teams play under the same fog with the same rules (00 "The map"). Potential is always a
  band. Seasonal bands reopen every year (04 #11). **The sim always reads true ratings; fog is management-side** (00 intro).
- **Progression (progression.md §11, approved):** a player is worth what he contributes over the years the team cares
  about; win-now weights this year, rebuild years 2–4; an 80 with 85 potential beats a 60 with 87 for nearly everyone;
  higher overall means less bust risk; prospects valued on overall **and** scouted profile and curve hints (§3, §4).
- **Class strength (00 §6):** AI boards and trade values react to scarcity. Pick values follow **your view** of the class
  tier (09 5b, 5e).
- **Conditional picks (03 R10; 00 §13):** any condition (snaps, starts, stats, playoffs, re-signing), a pick moves up or
  down a round, checked at season end.
- **Free agency (03 R5; 09 5f):** days, daily decisions, verbal agreements; **quiet weeks: leftover veterans' prices drop**
  (09 5f item 4). AI bidding by need, cap space, philosophy (03 #34). Performance drives asks (03 #27).
- **Negotiation (09 5a):** rounds left are variable (agent style sets the base; a close offer earns more, an extreme
  lowball can leave only one); out of rounds → he walks for now and a **cooling-off** starts; lowballs and broken
  promises hurt the agent relationship and your reputation. Agents have a style and a relationship score (09 5a).
- **Delegation never does anything stupid** (09 6g). Management difficulty sets **AI GM skill** (08 I3).
- **Research:** genre-systems-review.md 13.1 (market-clearing asks), 13.2 (pick value from strength after the trade),
  13.7 (withdraw-and-re-offer exploit), H4–H8 (asks with no market, conditional-pick exploit surface, no quantity guard,
  no patience, never read the listed position or headline overall). trade-patterns.md (volumes, pick chart, future
  discount). fa-contract-prices.md (who reaches FA, price shapes).

**In the code (mgmt/src)**
- `trades.cpp` `player_trade_value`: base value = 10 × 2.2^((eo − 60) ÷ 5), where eo = **true overall** + 30 % of **true
  potential** headroom (age ≤ 25) + a role adjustment; × position (market top share ÷ 0.09)^0.7; × age decline from 28
  (win-now GMs mind it less); × contract surplus (±60 %); × `role_scale` (backup 0.8 … starter at a big need 1.35, × scheme
  fit); deadline seller discount; × (1 + 0.03 × (win_now − 10)); × the tag's ask. `evaluate_trade` **adds the values of
  every asset** and accepts at get ≥ give × 1.05 (+ the other team's trade-caution reputation). So **two 70s can buy an
  85** if the sum is high enough (H6).
- `pick_trade_value` / `draft.cpp` `pick_value`: a steep, market-style chart (`draft.json` pickValue); a known slot if the
  order is set, **otherwise the middle of the round**, whoever owns it; future discount by years out (draft day vs player
  trades, ±0.1 by win_now); its own view of the class tier; × win_now and trades_picks multipliers. **Pick value never
  looks at the original team's strength.**
- `set_pick_condition` / `resolve_pick_conditions`: conditions snap_share, games_started, playoffs, re_signed, pro_bowl
  with a round shift, resolved at season end. **Valuation ignores the condition entirely** (H5).
- `World::value` (world.cpp), used for FA, re-signing, waivers, cuts and the practice squad: **true overall** + headroom −
  age + scheme fit − cost + rookie keep, plus a hashed noise "**staff noise placeholder until the fog drives it**".
- Draft boards are the one place the AI already uses **its own fogged view** (`build_team_knowledge` director boards).
- `free_agency.cpp`: asks are a cap share by position (market.json, never compounded — good); an offer's pull = offer ÷
  ask; a player signs when the pull clears a **daily bar that falls from 1.04 to 0.80 over 40 days**; AI offers = market
  × (0.88 + 0.012 × fa_spender), raised 3 % a day when contested, up to 1.18. The veteran anchor fades (MG24M).
- `negotiation.cpp`: one-shot `evaluate_offer` (accept if within his flexibility); **no rounds, no patience, no memory**
  except a "hard_ball" reputation event below 85 % of the ask; cooling-off only after signing a deal.
- `data/ai/philosophies.json`: 7 scales in code are win_now, analytics, ruthless, aggressive, trades_picks, fa_spender
  and **draft_lean** (MG24M), with positional values held separately. **⚠ 00 §13 lists positional values as the 7th
  scale and has no draft lean.** The **analytics scale is stored but read nowhere.** The philosophy belongs to the
  **team**, not to the GM person.

**What's missing:** the fog in valuation; contribution over a horizon; a quantity guard; pick value from the original
team's strength; priced conditions; a supply-and-demand FA market; negotiation patience; a meaning for the analytics scale.

## Principles
1. **An AI values what its own staff believe**, never the truth and never your displayed overall. Same fog, same rules.
2. **Value is contribution over the years the team cares about**, not a rating.
3. **Uncertainty costs.** A wide band is worth less than a narrow one at the same middle; cautious GMs pay more for certainty.
4. **Value is decided on the roster after the move.** A player is worth the improvement he brings to this team; a second
   backup is worth little; roster spots are scarce.
5. **Every pick and condition is priced at what it is likely to become**, from the AI's own projection.
6. **Prices clear the market.** Unwanted players get cheaper; contested players get dearer; nothing compounds.
7. **Talks have memory.** Patience runs out, lowballs annoy, and walking away does not reset anything.
8. **One valuation for everyone:** AI GMs, your delegated GM, the trade finder and "What would make this work?" all use
   it, each with its own view and personality.

## The design

### 1. What the AI looks at (inputs)
| Input | Source | Rule |
|---|---|---|
| Current level at a role | Its own **knowledge** of the player (00 §8): the plain value of each rating band, rolled into **role overalls** | Never the true rating; never the user's view; never the listed position (H8). He is valued at the **role he would fill on this team** (02 2a role overalls, proficiency included). |
| How sure it is | The band width and % scouted (00 §8; 04 #11) | Feeds the risk discount (§3). Own players: practice reports (narrow). Others: pro scouting (wider). Prospects: widest. |
| Potential | Its scouts' potential band (always a band) | Feeds projected growth (§2). |
| Profile and curve hints | Scout notes (progression.md §3, §4, §10): "frame to add strength", "won't get faster", "late riser" | Shift the projected amount and timing of growth. Notes can be wrong. |
| Age and decline | Age plus the staff's read of the development label (progression.md §10) | Projected decline; the **cliff age stays hidden** and is only estimated. |
| Production | Stats (exact) and per-play grades (fogged for other teams, 07 G2; 00 §11) | Weight set by the **analytics** scale (§9). |
| Health | Medical notes, injury history, wear | Lowers projected games and widens the band. |
| Contract | Public figures (09 6c: "figures are public, plans aren't") | Cost per year and years of team control. |
| His role here | The team's projected depth chart (shared with #11) | Starter / rotation / backup per future season. |

The AI's knowledge is the same per-team knowledge layer the draft boards already use, kept for every rostered player the
team cares about (its own roster, trade targets, free agents, the class). See build notes for the cost.

### 2. Contribution over the horizon
For each season *y* in a four-season horizon (Y1 = the rest of this season in season, else the coming season):

**V = Σ w_y × role_y × pos × v(r_y)** − cost, then the risk discount (§3).

- **r_y** = the projected role overall in season *y* at the **cautious quantile** (§3), from the shared projection (#11):
  current level + expected growth (potential band × the curve and profile hints, progression.md §2–4) − expected decline.
- **v(r)** = the existing convex value curve, 10 × 2.2^((r − 60) ÷ 5) (`trades.json` playerValue). Keep it: it makes a
  star worth far more than two starters, which the quantity rule (§4) relies on.
- **pos** = the existing position factor (market top shares, plus the GM's positional value shift, 03 B9).
- **Value over replacement (added 2026-11-19, position review):** v(r) is taken over the position's **replacement
  level**, not from zero: v(r) − v(rep), where rep = the overall the team could get cheaply at that position (the
  best of its own backups, the free-agent pool and a late-round rookie, projected the same way). A position with a
  deep pool of good players (RB by design, #2 §9b) has a high replacement level, so an 88 back is worth less than an
  88 receiver even though both are stars. This is how positional value is priced: through pay, trades and the draft,
  **never by how many players at a position are rated highly** (overall is quality within a position;
  docs/research/position-tiers.md). Until #34 measures what each position is worth on the field, `pos` keeps today's
  market weights.
- **role_y** = the existing role scale, but **per season** from the projected depth chart (he may be a backup now and the
  starter in Y2 when the veteran's deal ends).
- **cost** = his cap hits in the years under contract, in the same currency (existing contract-surplus term, applied per
  year). Years after his deal ends count only by the team's own **chance to keep him** (rookie deal + 5th-year option +
  RFA = high; a UFA with "risk of leaving: High" = low; 03 #28).

**Horizon weights** (placeholders; interpolate linearly on the GM's effective win-now lean, 1–20):

| Effective lean | Y1 | Y2 | Y3 | Y4 |
|---|---|---|---|---|
| Win now (20) | 0.60 | 0.25 | 0.10 | 0.05 |
| Leans win now (15) | 0.45 | 0.30 | 0.15 | 0.10 |
| Balanced (10) | 0.35 | 0.30 | 0.20 | 0.15 |
| Leans rebuild (5) | 0.20 | 0.30 | 0.28 | 0.22 |
| Rebuild (1) | 0.10 | 0.30 | 0.32 | 0.28 |

- **Effective lean** = the GM's win-now scale, ± 2 for the **owner's time horizon** (06 U3). The lean is his philosophy
  alone; the team's situation enters through the season's worth below, not the lean (Rob 2026-11-20; this replaced a
  70 / 30 blend that was too weak: a win-now 18 on a 2–9 team still came out at 13.5 and wouldn't sell).
- **What this season is worth** (Rob 2026-11-20): Y1's weight × **(games left, including expected playoff games ÷ a
  full season) × (0.3 + 0.7 × its own playoff odds)**; the weight Y1 loses is shared across Y2–Y4 in their table
  proportions. Odds are the AI's own projection. The 0.3 keeps games mattering a little when out of it (pride,
  development, jobs). Placeholders.

  | At the deadline, 8 of 17 games left | Playoff odds | Y1 worth | Result |
  |---|---|---|---|
  | 2–9 | 3 % | about 15 % of normal | even a win-now GM sells |
  | 8–3 | 90 %, expects 2 playoff games | about 55 % of normal | buys |

  In preseason a weak team's lower odds pull it gently toward the future; the effect grows as the season goes on,
  with no special rule.
- These weights **replace** today's flat win-now multipliers on players (`winNowPerPoint`) so the lean isn't counted twice.

**Worked example** (illustrative projections at the cautious quantile; v from the curve above):

| Player | Y1 | Y2 | Y3 | Y4 | Value, rebuild | Value, balanced | Value, win now |
|---|---|---|---|---|---|---|---|
| 80 now, 85 potential, age 24 | 81 | 83 | 84 | 84 | **40** | **36** | **33** |
| 60 now, 87 potential, age 21 | 64 | 69 | 74 | 78 | 9 | 6 | 4 |
| 72 now, 90 potential, age 21 | 75 | 79 | 83 | 86 | **36** | 26 | 18 |
| 80 now, age 31, declining | 79 | 77 | 74 | 70 | 11 | 14 | 17 |

(Values are Σ w_y × 2.2^((r_y − 60) ÷ 5), before position, role and cost; same position and role for all four.)

The 80/85 beats the 60/87 for every GM (progression.md §11). A 72/90 overtakes a declining 31-year-old 80 for a rebuild
and roughly ties him for a win-now team. All numbers are placeholders to tune.

### 3. Risk: higher overall means less bust risk
- The projection is a band, widening each future year (seasonal bands, 04 #11; potential always a band).
- Each r_y is read at a **quantile** of the band set by the **aggressive ↔ cautious** scale: cautious (1) 30th
  percentile · balanced (10) 40th · aggressive (20) 50th (placeholders).
- **This quantile is the AI's only discount for not knowing a player** (Rob 2026-11-20): it replaces the fog build's
  flat `uncertaintyPenalty` (0.8 × uncertainty), which stopped the winner's curse (claims 847 → ~230 a season). Tune
  the quantile range so claims stay near ~230 and trades near ~90; **soak check:** claims, trades and the share of
  claimed or traded-for players who turn out worse than the claiming team's read, split by the cautious ↔ aggressive
  scale (aggressive GMs take visibly more fliers). Fog's start guess: 25th–40th percentile.
- A proven 80 (band ±3) loses little; a prospect at 60 with a 72–92 potential band loses a lot. This is how busts come
  from misjudgement (progression.md principle 8): the AI's band can be wrong, and it pays for its own scouts' mistakes.
- **Why a quantile and not the average:** v(r) is convex, so averaging over a wide band would make uncertainty *raise*
  value. The quantile makes it cost, as Rob asked.

### 4. No buying a star with quantity (roster-slot adjusted, non-additive)
Today the values of all assets are added. Replace that for **players** with the value of the **roster after the trade**:

1. **Players: marginal team value.** Build the team's projected depth chart before and after the trade (its own view).
   The package's player value = Σ_y w_y × (team strength after − team strength before), where team strength sums each
   starting slot's v(r) × the package's snap share (`depth.json` shares) plus a small **depth-insurance** term for the
   first backup (his v × the chance the starter misses time). A second 70 at a spot where a 70 already starts adds
   only insurance; an 85 replacing a 65 adds a lot.
2. **Roster slots cost.** Each extra body coming in beyond the bodies going out costs the value of the player the team
   would cut to make room (`cut_candidate`), or a flat slot cost in the offseason (90-man roster, placeholder).
3. **Picks: a mild discount on piles of late picks** (Rob 2026-11-20). Picks add, because future first-rounders really
   are star currency (trade-patterns.md §2), and roster room is never the limit (7 rookies a year onto a 53-man
   roster). The only reason to discount is the quantity exploit (H6): a pile of late picks buying a good starter.
   - **Firsts and Day 2 picks: full value, always**, however many the team holds.
   - **Extra Day 3 picks** (beyond the team's own one per round) in the same draft: × 0.9, × 0.8, then × 0.7 for each
     after that (placeholders), least valuable first. Late picks are close to interchangeable with undrafted free
     agents, which is why real teams trade them away freely.
   - The view is the team that would **hold** the picks after the trade; your stock never changes the AI's price; the
     **draft ↔ trades picks** scale softens or sharpens it a little; each year's draft is counted separately.
   - Bigger quantity cases are §4's job (marginal team value for players, the star floor).

   **Pressure test** (placeholders; all become soak checks):

   | Case | Result |
   |---|---|
   | Rebuilding team already +2 Day 3 picks, offered a 2nd | Full value. Trades for it. |
   | Any team offered a 3rd first in one draft | Full value: real rebuilders collect firsts |
   | Any team receiving a projected top-10 pick | Full value |
   | Team already +3 Day 3 picks, offered a 4th | × 0.7: it would rather have a player or package up |
   | Five 6th- and 7th-rounders offered for a good starter | Discounted pile, and the starter's marginal value (§4) outweighs it: rejected |

   Soak: rebuilding teams end drafts holding more picks than contenders; picks held by any team in one draft stay in
   real ranges (about 4–13); no team turns down a fair Day 1–2 pick trade because of picks it holds.
4. **The star floor** (Rob 2026-11-20). When the AI gives up a player in the **top ~3 % at his position** (its own
   view), the package's **two best assets together must be worth at least 50 % of him** (to tune). Else it says "we
   need a difference-maker back, not volume". Two firsts pass (real hauls such as 2 firsts + 2 seconds + a player go
   through); ten late picks still fail. A soak check confirms real-style hauls pass.

Your side of the board is valued the same way by the AI: it asks "what does **my** roster lose?", so trading away the
backup behind a starter costs it little, and trading its only starter at a position costs a lot (and may hit the sanity
rule in §10).

### 5. Draft-pick value from the team's strength after the trade
- **Market chart stays** (the steep market-style `pickValue`, trade-patterns.md recommendation 1). Draft-day trade-up
  premiums stay as built.
- **Where the pick will land:** for any pick whose slot isn't set, the AI projects the **original team's** win share for
  that draft's season from **its own view of that team's roster after this trade**, regressed toward .500 for later
  seasons (next season 60 % projection / 40 % average; two out 30 / 70; placeholders). That gives a **spread of slots**
  (about ±6 slots next year, ±8 two years out).
- **Value = the average of the chart over that spread**, not the chart at the expected slot (the chart is convex, so a
  bad team's pick is worth more than "pick 6" alone suggests).
- **Then** × the existing future discount (draft day vs player trades) × its view of the class tier (00 §6) × the
  **horizon factor**: how much of this GM's horizon weight falls in the years a drafted player contributes, against a
  balanced GM (about × 0.75 for the most win-now GM, × 1.2 for the deepest rebuild; placeholders). The horizon factor
  **replaces** both the flat win-now multiplier on picks and the win-now shift on future picks.
- **The exploit it closes:** you can't trade your star to a team for its first-rounder and have the AI price that pick
  as mid-round. The star makes that team better, so the AI sees the pick land later.
- The **trades_picks** scale keeps its existing multiplier (GMs who trade picks away value them less).

### 6. Conditional picks priced at the real chance
- **Value = P × value(if met) + (1 − P) × value(if not met)**, where both values come from §5 at the shifted and the
  base round.
- **P is the AI's own estimate** from its own view, by condition type (the existing five kinds):

  | Condition | P comes from |
  |---|---|
  | Snap share / games started | The projected depth chart of the team that will hold the player (its view), his health notes and age |
  | Playoffs | Its projection of that team's season (as §5) |
  | Re-signed | Its estimate of his risk of leaving (03 #28) |
  | Pro Bowl | His projected rank at his position (top ~4 by its view, plus production) |

- **P is clamped to 5–95 %** (placeholder): no condition is ever treated as certain or as free.
- Both teams price the same condition with their own view, so they can disagree. That is a real negotiating lever, not
  an exploit, because neither side can see the other's P.
- **Guard:** only the data-listed condition types and thresholds in fixed steps (snap share in 10 % steps, games started
  in steps of 2; placeholders). New condition kinds must come with a P rule before they are allowed.

### 7. Market-clearing free-agent asks
Keep what works (asks as a **cap share**, never compounded on last year's ask; the fading veteran anchor). Add supply
and demand, and make the ask itself move so what you see is what decides.

1. **Market pre-pass** (once, the day before the negotiating window; placeholder figures): for each position and tier
   (star / starter / depth), **demand** = the teams whose projected depth chart (#11) shows a hole or a weak starter there
   and who can afford the tier, weighted by fa_spender; **supply** = the free agents in that tier. Market factor **M =
   clamp((demand ÷ supply)^0.25, 0.80, 1.20)**. A deep class in a cap-tight year opens lower; a thin one higher.
2. **Opening ask** = cap-share market value × M × his preferences, reputation and GM effects (existing `player_ask`).
3. **Falling ask:** each daily round his ask **isn't met** (no offer within his flexibility, about 3 %), it falls:
   **2 %** with no serious offer (≥ 90 % of his ask), **1 %** with serious offers still below it (placeholders), down
   to the minimum salary. Your own serious bid slows the fall but never freezes it (Rob 2026-11-20). At the end of
   each day he signs the best offer within his flexibility (value to him plus preferences decide between several).
   Example, $10M ask, your $9M the only bid: counters day 1 ($10.0M), "Close" day 6 ($9.5M), signs about day 8
   ($9.3M); with no bid at all the ask is about $9.2M by day 5. This replaces today's hidden daily **bar**: one mechanism, and the asking range on the market table
   (09 5f) moves with it.
4. **Rising ask:** each extra serious bidder raises it 3 % a round, up to 1.25 × the opening ask (placeholders). With
   several bidders the agent may also reveal a rival figure (existing "Close to deciding", 09 5f).
5. **Reset every league year:** next year starts again from the cap share; history enters only through the fading veteran
   anchor and performance (03 #27).
6. **The AI's free-agency budget** (Rob 2026-11-20; tune with the soak): the **spends ↔ thrifty** scale sets both offer
   size (existing) and a **yearly FA budget** as a share of cap room: about 20 % at the thrifty end, 50 % in the middle,
   85 % at the big-spender end, varying a little year to year (placeholders). He spends it by **value per dollar
   against his needs** (§2 value ÷ cost), so one year it's three value signings and the next one star at the same
   total. How likely he is to put most of it on one top player comes from the **aggressive** and **win-now** scales.
7. **Who reaches the market** matters more than the price (fa-contract-prices.md recommendation 1): AI teams extend and
   tag stars at the premium positions before they reach FA, by position (high for QB, WR, CB, Edge, LT; low for RB, LB,
   S, TE). The star-retention and core-extension rules exist (`negotiation.json`); they should value with §2 too.

### 8. Negotiation patience and walk-away
_Note for agent design work (Rob 2026-11-19, from #30): agents may state demands in their own terms, numbers
included ("he'd sign if the signing bonus were about $3M higher", "he wants a fourth year"), whether or not the
demand is fair value. The Why? factor lines still never show dollars per factor._

Specifies the rules 09 5a agreed, for your talks, your delegated GM's and every AI team's.

**The opening ask** (Rob 2026-11-20; built in #9, with #42 adding the relationship hooks). There is no "What does he want?" button:
the agent opens with his **full, inflated terms** and the offer form is pre-filled with them, so you only ever adjust
down and never start from zero.
- **How inflated** (to tune): tough agents +15–25 % over his price, fair +5–10 %, quick closers 0–5 %, plus leverage (a
  hot market, a contract year, a star). Later it also reads the agent's relationship with your front office and the
  player's with your team (#42).
- **How far he comes down** depends on how well your team and terms match his preferences, your negotiation rating
  and the market. His real floor stays hidden; the gap meter shows your offer against his current ask.
- **Whether to pay** is yours to judge: your staff's **"Our valuation"** band sits beside his ask, as wide as your
  scouting.
- **Meeting his current terms:** your own player (extension, re-signing) **signs**. A free agent treats it as a
  **serious offer** and chooses at the end of each daily round among all serious offers, by worth to him plus
  preferences; late in free agency with no other bidder he can sign on the spot.
- How he values each part of a deal (bonus, guarantees, escalators, years) and contract bets are **#45**; until then
  he judges total value with today's preference discounts.

**Rounds.** Base by agent style: quick-closer 2 · fair 3 · tough 4. ± 1 from the agent's relationship with your front
office (High / Low on #24's attitude ladder). Each submitted offer uses rounds by its **gap** to his current ask (placeholders):

| Gap to his ask | Result | Rounds used | Other effects |
|---|---|---|---|
| Within his flexibility | Accepts | — | — |
| Up to 5 % | "Close" | 0 the first time (a close offer earns a round), then 1 | — |
| 5–20 % | Counter | 1 | — |
| 20–35 % (lowball) | Counter, annoyed | 2 | Ask +2 %; agent relationship −; the existing "hard ball" reputation event |
| Over 35 % (insult) | "Not a serious offer" | Leaves **1 round** (09 5a) | Ask +4 %; relationship − more |
| Below your own earlier offer | Treated as a lowball | 2 | As lowball |
| The same offer sent again | Treated as a lowball | 2 | As lowball (Rob 2026-11-20) |

**Walk-away.** When rounds run out he walks for now and a **cooling-off** starts (placeholders): extension talks 4 weeks
(or the end of the season, if sooner) · free-agency daily rounds 2 days · opening day 6 hours · the negotiating window
the rest of the window. During it he can sign elsewhere and your offers are greyed out with an ⓘ ("He won't take your
call until Thursday").

**No fishing.** The talk's state lives on the **player–team pair for the league year**, not on the conversation:
rounds used, lowball count, your best offer and his ask. So:
- Withdrawing an offer counts as a used round and lowers his interest (one step, 09 6g interest words).
- Walking away yourself costs nothing, but the rounds don't refresh until a cooling-off length has passed.
- After a cooling-off he returns with **base rounds − 1** and your best earlier offer as the floor.
- A rival's offer or a priority shift can still move his ask (09 5a "priority shifts are explained").

**AI and delegation.** AI GMs follow the same rules. A better **negotiation** rating reads the ask more accurately (fewer
wasted rounds) **and** gets a better price, about 3–5 % between the bottom and top of the scale (Rob 2026-11-20; to
tune; the existing `gmSkill` effect). Your delegated GM never sends an offer more than 20 %
under his believed ask (delegation never does anything stupid, 09 6g).

### 9. AI GM personality and skill: what each scale does
| Scale (03 B9) | In valuation |
|---|---|
| Win now ↔ rebuild | Horizon weights (§2; this season's worth scales Y1 on top) and the pick horizon factor (§5); with aggressive, star appetite in FA (§7) |
| Analytics ↔ old school | **Proposed meaning** (no doc defines it): how far its view moves with **production** (per-play grades and stats) against the **scouts' eye** (measurables, character notes). Analytics GMs also lean on age curves (steeper value fall after the position's peak) and blend up to 30 % of a flatter value chart into pick values (so they like early second-rounders more). Old-school GMs trust scout notes and veterans more and price picks on the market chart alone. Placeholders. |
| Loyal ↔ ruthless | Existing: re-signing age limits, cost of overpaid players, early extensions. Plus: ruthless GMs apply §4's cut cost without sentiment |
| Aggressive ↔ cautious | Risk quantile (§3); call frequency (existing) |
| Draft ↔ trades picks | Existing pick multiplier |
| Spends ↔ thrifty in FA | Existing offer share; the yearly FA budget (§7.6); weight in the market pre-pass demand (§7) |
| Positional values | Existing small per-group shift (03 B9) |
| Draft lean (code only, MG24M) | Trades up vs down on draft weekend. **⚠ Not in 00 §13** (question 1) |

**Skill.** The AI GM's business ratings (00 §7; every person carries them, #163) are read as: **trades** = how accurately he reads the other
side's valuation and how small his own judgement noise is (± up to 8 % of a value at trades 1, none at 20; placeholder);
**negotiation** = §8; **cap management** = multi-year cap planning (existing core-extension chance); **relationships** =
rumour accuracy and agent relationships. His team's **scouts** set the fog. **Management difficulty** (08 I3, "AI GM
skill") shifts the rating distribution of AI GMs and AI scouts; it **never** gives the AI true ratings.

**The philosophy belongs to the GM person**, not the team (00 §13 "people with personality"): a new GM brings his own,
and the team's behaviour changes with the hire. Today's code ties it to the team (question 2).

### 10. Exploit guards (03 #39), in one list
1. Values come from the AI's own view; a player's listed position or headline overall never enters (H8).
2. Moving a player to another position on your depth chart doesn't change what the AI pays: it values him at the role
   he'd fill **on its team**.
3. The same proposal sent again within 7 days gets the same answer (placeholder); a **third identical offer** annoys
   the GM (relationship down; he stops taking your calls for a few days) (Rob 2026-11-20). "What would make this
   work?" is built from the real valuation, so it can't be probed for a better price by repetition.
4. **Losing a starter is priced, not forbidden** (Rob 2026-11-20; odds, not guardrails). §4's marginal value already
   charges the drop to his backup. **In season** the **"no time to replace" cost** is part of the same valuation, not
   a separate rule: for the rest of this season (Y1) the replacement is only who the team can get **now** (its backups,
   practice squad and the free agents left), not the draft or the next market, and that Y1 loss is weighted by **this
   season's worth** (§2) like every other Y1 term. So it is big for a contender and small for an 0–10 team, whose
   season is worth about a tenth of normal: that team still sells its veterans.
   **Young stars aren't dumped:** the season's worth only shrinks Y1. A 24-year-old star's value sits mostly in
   Y2–Y4, which a losing team (now leaning to the future) weights **more**, so its price for him goes up, not down.
   It sells him only for more future value (picks and young players worth more over Y2–Y4), as real rebuilders do.
   The **deadline seller discount** in today's code applies only to players whose value is mostly Y1 (expiring
   deals, veterans past their peak). Soak: young stars (26 or under, top 10 % at the position) traded by teams
   under 10 % playoff odds stay rare (about 0–2 a season), and always for a package the soak scores as fair or
   better. One hard rule stays: the team never keeps fewer healthy bodies at a position than its packages need,
   **counting players it can get now** (its practice squad and free agents it can afford and has room for). So a
   backup QB is worth his **insurance value** (chance the starter misses games × how much worse the next man is) plus
   the slot cost of signing the replacement: if a free agent or practice-squad QB is nearly as good, a fair offer
   works and an overpay easily does. Blocked only when nobody is available to sign or call up.
5. Quantity rule and star floor (§4); conditions priced (§6); picks priced after the trade (§5).
6. Cap and roster legality after the trade (existing `check_trade`).
7. Negotiation state persists (§8).

## What you see
- **Trade screen (09 5b):** the other GM's response lines come from the biggest terms of his real valuation, in words:
  "We'd rather have one starter than three backups" (§4) · "That first looks late to us: you'll be good next year" (§5)
  · "We don't think he gets to 60 % of snaps" (§6) · "We're building for 2029" (§2) · "We need a difference-maker back"
  (star floor). The interest meter and "What would make this work?" read the same numbers.
- **Picks on the trade board:** your view of the class tier (exists) plus your staff's **projected slot range**
  ("Round 1, likely 18–28"), with the confidence meter. A conditional pick shows your staff's chance as a likelihood word (#24
  ladder E: Very unlikely · Unlikely · Possible · Likely · Very likely), not a percentage, and its value both ways in Why?.
- **Free-agency market (09 5f):** the asking range moves daily; a word beside it says why ("Falling: no offers" /
  "Rising: several teams"). Asking ranges carry the confidence meter (09 6g).
- **Negotiation (09 5a):** rounds left, the gap meter, the agent's one-line reaction ("That's not a serious offer"), and
  the cooling-off countdown in the ⓘ on greyed-out Submit.
- **Why?** on an AI's response shows the reasons as + / − lines without its numbers (other teams' internal numbers stay
  hidden; 09 6e; the scope of Why? is #30).

## AI teams
Everything above **is** the AI. Your **delegated GM** uses the same valuation with your policies on top (08 I2), and the
**trade finder** and the director's suggestions use it with **your** staff's view, so a suggestion is only as good as your
scouts. AI–AI trades come from the decision loop in #10.

## Interactions
- **#10 league moves and news:** the decision loop calls this valuation; each move's "why" is the top term of the
  valuation that decided it.
- **#11 succession planner:** shares the projection engine (r_y and the projected depth chart). One model, so your planner
  and the AI's needs can be compared.
- **#2 draft classes and prospects (Group 4):** profiles, curves and scout-note hints are its outputs; this proposal only
  reads them. **#25** (when a rating becomes exact) sets the narrowest bands.
- **#24 / #30 (Groups 5 and 1):** words and Why? scope for the responses above.
- **#14 analytics department (Group 8):** your own analytics staff would be the user-side counterpart of the analytics
  scale (fm26-systems-review.md #57).
- **03 R2 tags, R4 reputation:** unchanged inputs. **#17 cap changes:** the market pre-pass reads next year's announced cap.
- **#12 depth charts:** the AI reads your depth chart only through what is public (starters are seen on game day).
- **#20 soak:** checks below.

## Soak checks
| Check | Target (placeholder) |
|---|---|
| Player trades a year (32 teams) | 40–70, centre 55; by window as trade-patterns.md |
| Draft-weekend pick-only trades | 25–40 |
| Trades where a top-3 % player goes for a package whose two best assets are under 50 % of him | 0 |
| Scripted real-style hauls (2 firsts + 2 seconds + a starter for a star) | accepted by most GMs |
| Each philosophy scale: top fifth of GMs vs bottom fifth | visibly different behaviour (spenders spend more, trade-up GMs trade up more, ruthless GMs cut sooner …) |
| Uncertainty quantile (§3): claims, trades, misses by cautious ↔ aggressive fifth | claims ~230, trades ~90; aggressive take more fliers and miss more |
| Sellers at the deadline: teams under 10 % playoff odds that sell vs buy | most sell, whatever the GM's lean |
| AI FA spend as a share of cap room by spends ↔ thrifty | ~20 / 50 / 85 %, with star-or-spread variety year to year |
| Conditional picks: share met vs average P priced at trade time | within ± 10 points over 10 seasons |
| Picks traded with a star: average projected slot vs actual slot | bias under 3 slots |
| FA signings at or near the minimum | 25–35 % |
| Unsigned veterans' asks after 3 weeks vs opening | down 20–40 % |
| Top-10 QB / WR / CB / Edge / LT reaching FA (Edge and LT added, Rob 2026-11-21) in a year | 0–5 % |
| Negotiation harness: scripted withdraw-and-re-offer and lowball loops | never beat a straight fair offer |
| AI value vs truth: rank correlation of AI trade values with true value | below 1 (fog works) and above 0.6 (not random) |

## Build notes
- **Knowledge layer for valuation:** keep each team's believed bands for the players it cares about (own roster, its
  targets, the FA pool, the class), refreshed weekly; compute role overalls from bands. Cost control: only the top ~150
  candidates per team per week are fully assessed (placeholder). Replace `World::value`'s noise placeholder.
- **Projection module** (shared with #11): per player and role, median and band for Y1–Y4.
- `player_trade_value` → contribution over the horizon at the risk quantile; `evaluate_trade` → marginal team value +
  slot cost + pick diminishing returns + star floor; `pick_trade_value` → slot spread from the original team's
  strength after the trade; conditions priced with P.
- Remove `winNowPerPoint` on players and picks and the future-pick win-now shift once the horizon weights are in.
- FA: market pre-pass; replace the `bar` table with ask decay and rise; data in `free_agency.json`.
- Negotiation: a `TalkState` per player–team per league year (rounds, lowballs, best offer, cooling-off end); data in
  `negotiation.json` (rounds by agent style, gap bands, cooling-off lengths).
- Philosophy moves onto the GM staff record (migration: each team's current philosophy becomes its GM's).
- Saves: new state is versioned and migrates forward (09 7c).

## Questions for Rob
1. **Settled 2026-11-20: yes.** ~~Seven scales:~~ the code added "draft lean" and keeps positional values as a separate shift. Update 00 §13 to list
   eight dimensions (7 scales + positional values)? _Recommend yes; draft lean is how real GMs differ on draft weekend._
2. **Settled 2026-11-20: yes.** ~~Philosophy on the person:~~ should a GM's philosophy move with him when he changes teams? _Recommend yes; it makes
   AI GMs people (00 §13) and gives front-office hires a visible effect._
3. **Settled 2026-11-20: yes.** ~~Analytics scale meaning:~~ production vs scouts' eye, steeper age curves, a flatter pick chart blend (§9). _Recommend
   yes as written._
4. **Settled 2026-11-20: yes** (four seasons, the table; tune with the soak).
5. ~~**Risk by quantile**~~ **Settled 2026-11-20:** yes, and it is the AI's only uncertainty discount (§3), soak-tested.
6. ~~**Star floor at 35 %**~~ **Settled 2026-11-20:** the two best assets ≥ 50 % (§4), with the haul soak check.
7. **Settled 2026-11-20: yes**, with the ask falling 1 % a day while serious bids sit below it (§7). ~~Replace the hidden FA bar with a visible falling / rising ask.~~ _Recommend yes: what you see is what decides._
8. ~~**Negotiation state lasts the league year**~~ **Settled 2026-11-20:** yes.
9. **Settled 2026-11-20: yes.** ~~Show conditional-pick odds as words~~ (#24's likelihood words, Very unlikely → Very likely), not percentages. _Recommend yes, per 09 6g._
10. **Settled 2026-11-20: yes**, with a full difficulty review as backlog #51. ~~Difficulty shifts AI GM and AI scout ratings only~~, never their access to the truth. _Recommend yes._
11. **Settled 2026-11-20: goes to backlog #52 (analytics system, full review)**, which clarifies the analytics role and presentation across #9, #14 and #18. ~~Consistency:~~ the AI **analytics ↔ old school** scale is defined in three places: #9 (production vs scouts'
   eye, steeper age curves, flatter pick chart), #14 (department size, game-day lean, model-report weight on boards,
   coach-hiring openness) and #18 (rule-change value nudges at the announcement vs after a season). _Recommend: one
   list holding all of them, with #9's "production vs scouts' eye" and #14's "model-report weight" built as one
   mechanism (the weight the AI's view gives the model and charted data)._
12. **Settled 2026-11-20: yes.** Words: agent relationship now uses #24's attitude ladder (High / Low) and conditional-pick odds
   its likelihood ladder (Very unlikely → Very likely), in place of Good / Poor and Unlikely / Even / Likely.
   _Recommend: yes._
13. **Settled 2026-11-20: yes.** Value over replacement (§2, added 2026-11-19): price players by how much better they are than the cheap
    replacement at their position, so deep positions (RB) are paid less even when they have stars? _Recommend yes;
    it keeps positional value in pay and trades instead of in ratings._
14. **Settled 2026-11-20: both** (built in #9 now; #42 adds the relationship hooks). The opening ask (§8): in #9 now, or wait for #42? _Recommend #9 now: the offer form, the gap meter and the
    soak harness all need a starting ask. #42 later adds the relationship hooks on top._
15. **Settled 2026-11-20: yes, tested and tuned in the soak.** The AI's FA budget (§7.6): about 20 / 50 / 85 % of cap room by spends ↔ thrifty, spent by value per dollar
    against needs, with star appetite from the aggressive and win-now scales. _Recommend yes; tune with the soak._

_Settled 2026-11-20 outside the numbered list: season worth (§2), extra picks per draft day (§4), resends (§8, §10),
the GM negotiation rating's price effect (§8), the starting-spot guard replaced by priced loss plus the body-count rule
(§10), no new leans or "Dynasty" label (label review is backlog #44), contract structure and bets to #45._
