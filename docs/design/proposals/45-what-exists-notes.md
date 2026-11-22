# #45 Contract structure value and bets (+ #59 PS pay, + #64 take-home): what exists

_Facts brief, 2026-11-21. Read-only survey of main, the unmerged `mgmt/ai-valuation` branch (worktree topics-1-2 has
uncommitted star-retention tuning only, nothing on structure) and the design docs. Code refs are `file:line` on the
branch unless marked (main). Source of truth for design: 00-systems.md._

## 1. The Contract struct (identical on main and branch)
`mgmt/include/footballmgmt/contract_types.h:18-58`. Money = whole USD.

| Part | Field | Generated? Used? |
|---|---|---|
| Base by year | `ContractYear.base` (:20) | Yes; rises `raisePerYear` 6 %, floored at the minimum (contracts.cpp:289-295) |
| Signing bonus | `ContractBonus{kind, amount, firstSeason, years}` (:33-37); kinds signing / option / restructure / extension | signing, restructure, extension used; **"option" kind never created** (5th-year option adds no bonus, :826-833) |
| Proration | `ContractYear.proration` (:23) | Yes, max 5 yrs (4 rookie); `accelerated` tracks charged bonus (:51) |
| Guarantees | `guaranteed` + `Guarantee{None, Injury, Full}` + `vestDay` (:13, :26-28) | Yes: AI years-guaranteed by tier; injury vests 5 days into its league year (contracts_daily) |
| Roster bonus | `rosterBonus` (:21) | Field + cap maths only; **nothing ever sets it** |
| Workout bonus | `workoutBonus` (:22); `ContractTerms.workoutBonus` | Field + cap maths; **no caller sets it** (only build_contract copies it, :288/298) |
| Incentives | `ltbe`, `nltbe`, `incentiveSnapShare` (:24-25); `ContractTerms.incentive` (contracts.h:55-56) | **One type only: playing-time snap share.** No caller (AI, FA, negotiation, tests) sets `incentive` > 0 |
| Escalators | none in struct; `ppeLevel` (:46) for the rookie PPE only | PPE built (§3); no general escalators / de-escalators |
| Team option | `ContractYear.option` (:30), `fifthYearOption`, `optionDecided` (:45) | 5th-year option only |
| Player option | — | **Missing** |
| Option bonus | bonus kind "option" | **Unused** |
| Void years | `isVoid` (:29); `ContractTerms.voidYears` | Built (proration, acceleration). Set only by `restructure()` (AI cap-room path adds 1 void year when < 3 yrs left, ai_contracts.cpp:122) and tests |
| No-trade clause | — | **Missing** (only a `no_trade` *promise*, :81-85). #40 A10 says `Contract` gains one (40-trades:159, :244) |
| Offsets | — | **Missing** (09 UI rulebook lists "offsets" under Terms explained, 09-ui-flow:819) |
| Vet benefit | `vetBenefit` (:43) | Built (§7) |
| Tags/tenders | `tenderKind`, `tagCount` (:47-48) | Built |
`ContractTerms` (contracts.h:47-57 branch): years, apy, bonusShare, full/injury guaranteed years, voidYears,
raisePerYear, workoutBonus, incentive, incentiveSnapShare. The negotiation `Offer` (negotiation.h:26-30) is only
**years, apy, promises**; `FaOffer` (draft_types.h:61-67) only **years, apy**. Structure is always filled by
`market_terms` after the fact. Visibility: incentives and vesting hidden from other teams; guarantee known as an agent
headline ×1.0-1.25 (data/contracts/visibility.json:5-7).

## 2. How a player judges an offer today
**Ask** = `player_ask` (negotiation.cpp:118-213; main :107-202):
- `market_apy` (contracts.cpp:120-146): min + (topShare × cap × capFactor − min) × f(overall)^1.7, age decay by
  group, ±15 % last-season production. **Prices current overall only, never potential.**
- × (1 + Σ preference shares) (:126-135): money = (imp − 10)/10 × 0.10; others = −imp/20 × effect × fit(−1..1).
  Effects (negotiation.json:6-19): winning .08, playing_time .07, hometown .06, loyalty .08, climate .04, market .04,
  taxes .05, coaching_style .03, scheme_fit .03, home_country .06, friends .02 (fit always 0, :71).
- + reputation, GM negotiation skill ±6 % (`gmSkill`), promises (start 5 %, no_trade 4 %, extension 3 % × credibility/100,
  :147-153); floored at 0.6 × market and the minimum (:154).
- Own team: unhappy/checked-out +10 % (mood.json `unhappyAsk`); veteran anchor (FA, fading); FA market factor M (AV4, :172).
- **Length** (:179-183): `market_terms` years by age; if contract_length importance ≥ 12: security +1 yr, prove-it
  min(2, years).
**Accept** (`evaluate_offer` :229-242): |years − ask.years| ≤ 1 **and** apy ≥ ask × (1 − flex); flex = 0.04 +
0.003·loyalty − 0.003·ambition (negotiation.json:25). Talks (branch AV5, `submit_offer` :673-751): agent opens
inflated (quick 0-5 %, fair 5-10 %, tough 15-25 % + leverage), gap bands close 5 / counter 20 / lowball 35 %.
**FA choice** (free_agency.cpp:303-308, :443-456): pull = offer APY ÷ his ask to that team × (1 + rep + coach faPull +
amenities + identity). **Years ignored** in FA choice; best pull ≥ 0.97 signs.
**Nothing values bonus vs salary, guarantees, cash timing, incentives, years-as-security in dollars, or take-home.**

**How AI builds deals** (`market_terms` contracts.cpp:252-273; data/contracts/market.json:19-33):
- Years: extensions `yearsByAge` ≤25:5, ≤27:4, ≤29:3, ≤31:2, else 1; FA `faYearsByAge` ≤27:4, ≤29:3, ≤31:2, else 1.
- Bonus share of total: star (85+) 0.42 · starter (74+) 0.30 · depth 0.08. Fully guaranteed years 2/1/0; injury 1/1/0.
- Minimum-type deal (≤ 1.1 × min): ≤ 2 yrs, no bonus, no guarantees, flat.
- Extensions: `extend_contract` (:588-638) flat base (no raises), bonus = apy × years × bonusShare (negotiation.cpp:254),
  only year 1 fully guaranteed if starter+ (:612). Main differs only by cap-budget code.
- **Cap timing:** `ai_front_load` (ai_contracts.cpp:177-199, market.json frontLoad roomShare .05, useShare 1.0) moves later
  base into this year when room > 5 %; branch `ai_room_extensions` (negotiation.cpp:524-570) extends early and
  front-loads when room ≥ 12 % or behind cash-floor pace; `ai_make_cap_room` (ai_contracts.cpp:104-146) restructures
  biggest base → bonus (+1 void year), then cuts, then dumps. `next_cap_budget` = next cap + carryover (contracts.h:39).
  No GM-personality structure (win-now back-loading, cautious escalators) exists.

## 3. Incentives and escalators
- **LTBE/NLTBE accounting built:** at signing, LTBE if last season's snaps/seasonGames ≥ threshold (contracts.cpp:305-313);
  `cap_hit` counts base + roster + workout + proration + **ltbe** (:159). True-up at the new league year: unearned LTBE
  credited, earned NLTBE charged to `TeamCap.adjustments[next]` (:923-932). Only snap-share test.
- **Unused:** no AI, FA, negotiation or test path sets an incentive; players never value one.
- **PPE built** (rounds 2-7, 4th-year base → original-round tender / +$250K / 2nd-round tender; :978-992; figures.json:55-59).
- **5th-year option** built with pro tiers (:796-840); AI exercises if overall ≥ 70 and amount ≤ 1.2 × market (ai_contracts.cpp:252-263).
- No statistical, honours, per-game roster, weight, team-performance incentives; no salary escalators/de-escalators;
  "final contract year: earned NLTBE counts immediately" and "rookie year-1 incentives likely" rules not built
  (research pro-rules/03-contracts-cap.md:61).

## 4. Roles in talks / promises
- Promise kinds in code: **start, no_trade, extension** only (`make_promise` negotiation.cpp:314-322); resolved once at
  season end (:324-355); kept +4 / broken −12 credibility. Values off the ask scaled by credibility (§2).
- **No code for a role written into a contract.** `would_start` (:42-53) feeds the playing_time fit only.
- Design: #7 proposal (07-conditional-promises.md:60-71, not approved) adds Role, Snap share, Extension talks, Tag, Keep a
  teammate, with value = base × credibility × his belief (:120-125; role 4 %, snap share 3 %). 00-systems:734 and 40:59-60
  say **roles offered in talks are #45's lever, not a promise**; not kept → aggravates him, spreads if influential (#5, #6).

## 5. Preferences, taxes, market, cost of living
- 13 player preferences (data/players/preferences.json:9-23): winning, playing_time, money, contract_length, hometown,
  loyalty, climate (dir), market (dir), scheme_fit, home_country (intl only), **taxes** ("Low-tax city", trait
  financial_ambition), coaching_style (dir), friends.
- **Taxes model:** each city has `tax: low | medium | high` (data/league/cities.json:5; parsed league.cpp:144-149, main).
  fit = low +1, medium 0, high −1 (negotiation.cpp:65); effect 0.05 → a 20/20 taxes player asks ±5 %.
  Current split of 32: low 6 (Miami, Nashville, Las Vegas, Dallas, Houston, Seattle), high 12 (New York, Boston,
  Washington, Minneapolis, Los Angeles, Bay Area, Toronto, Vancouver, London, Munich, Paris, Madrid), medium 14.
  Labels only, no rates.
- **No tax rates, no cost-of-living, no jock tax, no take-home figure** anywhere in code or data. `market` uses
  `marketIndex` 1-5 (fit (idx−3)/2 × dir). 01-league-and-world.md:236 Q8: all USD; taxes/FA appeal "stay with Topic 6".

## 6. Practice squad and call-ups (#59)
- Rules (data/rules/classic-pro.json:332-341): size 16, 6 veterans, restricted ≤ 2 accrued, +1 international, 4
  protected, **protectionScope "season"**, elevations 2/game and 3/player/season, poached must stay 3 weeks, next-
  opponent block 6 days.
- Pay (data/contracts/figures.json:16-17): **$14,000/week restricted, $22,000 veteran** ("2026 levels scaled"); fixed
  dollars, not scaled with the cap. Veteran = accrued > 2 (contracts.cpp:880-884).
- `practice_squad_contract` (:411-422): one empty year, pay booked weekly. `pay_game_week` (:863-878) adds the weekly
  pay to `TeamCap.psPaid[s]` and cash. **PS pay counts on the cap** as paid (team_cap_used :177; rollover :916);
  PS contracts excluded from cap_hit/top-51.
- **Call-up (elevation):** `elevate_player` (roster.cpp:285-298 main) sets a flag only; **no extra pay** (real rule:
  that week at the 53-man minimum); the game counts in `gamesOnPay` (franchise.cpp:149-150) for service.
- **Poaching:** `poach_player` (roster.cpp:253-283 main) signs a `minimum_contract` (one-year minimum, full-year cap hit)
  via `contract_for` (:58-74), locks him to the 53 for 3 weeks (`poachedLockUntil`). No offer above the minimum, no
  "paid at least 3 weeks" if cut, no in-season proration of base.
- **Gap: mid-season signings** (poach, promote, late FA) carry the full-season base as cap hit; cash is base/weeks per
  game week (:876). The pro rule (paragraph-5 salary over remaining weeks) is not modelled.
- **Conflict:** classic-pro.json `practiceSquadProtectionScope: "season"` (pro-rules-review A2, Rob's earlier choice) vs
  #12 approved 2026-11-21 (12-saved-depth-charts.md:25-30; 00-systems §13): **weekly pro rule, up to 4, each with a length**.

## 7. Rookie deals and minimums
- Minimums by credited seasons (figures.json:9): 0 $930K · 1 $1.05M · 2 $1.12M · 3 $1.19M · 4-6 $1.26M · 7+ $1.345M (2027).
  `minimumGrowsWithCap: true` (MG24P, Rob) → scales with the cap (contracts.cpp minimum_salary). **Conflict:** 03 B2 and
  research say "+$45K a year, not tied to the cap"; the data overrides it.
- **Vet benefit built:** 4+ credited, 1-year deal at the minimum, bonus ≤ $187,500 → cap hit = 2-credited minimum
  (+ bonus/roster/workout) (contracts.cpp:157-158, :327-330). Not applied after extension/tag (AV5 fix).
- **Rookie scale:** 4 yrs; total as cap share log-interpolated (#1 19.02 % … pick 257 1.494 %), bonus share #1 66.5 % →
  last 3.5 % (figures.json:26-27); base steps ×(1, 1.25, 1.5, 1.75) of year one; round 1 fully guaranteed, round 2 the
  first two years (contracts.cpp:334-375). UDFA: 3 yrs at the minimum + $5-25K bonus by overall (:377-399).
  #40/09-ui 5d decided a ~0.088 %-of-cap UDFA bonus budget (09-ui-flow:423-427) — not built.
- **Offsets:** none (rookie or veteran). No termination pay for vested veterans in contracts.

## 8. What the docs already decide
- **00-systems #45 (:872-897):** scope = how he values each part; AI offers around cap timing; incentive types (LTBE/
  NLTBE, playing time, statistical, honours, per-game roster bonuses, escalators); options (team/player, option bonus,
  void years, no-trade); **roles as a lever** written into terms. Rob's starting weights (:881-885): "signing bonus 1.00 ·
  fully guaranteed salary 0.95 · injury-only guarantee ~0.80"; non-guaranteed falls by his read of cut chance; roster
  bonus like salary +early; incentives/escalators 0.3-0.7 by likelihood (confidence up); per-game by health; years by
  security vs prove-it; promises by preferences. **He prices his future** (self-belief from own read, agent's read,
  personality). **Contract bets** from belief gaps (:891-894). AI: win-now back-loads, cap-tight uses bonuses, cautious
  prefers escalators/short, aggressive locks long (:895-897).
- **#59 (:958-960):** PS salaries restricted vs veteran, call-up week pay, poach offers must pay a 53-man salary,
  cap treatment; "decide what is worth modelling". **#64 (:982-983):** state tax rates and cost of living by city,
  offers in take-home terms, agents arguing take-home.
- **03 B8 (:158):** full pro incentive type list + LTBE cap rule; #23 "build with the first pass of the cap".
- **09 5a (09-ui-flow:360-364):** Simple/Advanced builder; Advanced = "per-year base, signing bonus, roster / workout
  bonuses, incentives, escalators, full / injury guarantees"; promises starting role, no-trade, future extension; agent
  style sets "guarantees vs total money" (:385-386).
- **#40 (approved):** no-trade clause a real term, blocks trades unless waived, **no 5+ years rule** (40:159-161) —
  supersedes 09-ui-flow:379's ⓘ example; delegated-GM limits on guarantees (40:174); owner restrictions on bonuses/
  guarantees up front (40:176, #15); extensions add a new prorated bonus (40:101-102).
- **#42 (approved):** coachability → "Flexibility on structure: open to a different mix of money, years and guarantees"
  (42:54); agent pushes the parts his client values, tough agents push guarantees (42:86-87); #64 hook (42:174-175).
- **#9 §8 (09-ai-valuation:304-305):** until #45, he "judges total value with today's preference discounts"; agents may
  name structural demands with numbers ("signing bonus about $3M higher", 09:285-287).

**Gaps / conflicts to settle in #45**
1. Offer/FaOffer carry no structure; the player's value function is APY-only; FA ignores years.
2. Rob's weights need a **cut-chance read** per future year and a **self-belief of future worth** (market_apy is present-only).
3. Incentive accounting exists but only one type, never offered; roster/workout bonus fields dead; option bonus kind dead.
4. Missing terms: player options, no-trade clause, offsets, de-escalators, per-game roster bonuses, guaranteed-for-skill/cap
   split (Guarantee has Full/Injury only; research :28 lists skill/injury/cap).
5. AI structure is tier-fixed (market.json), not GM-personality or cap-planner driven (#40 A1 planner, #44 sliders).
6. Taxes are a 3-step label and a ±5 % ask; no rates, no cost of living, no take-home display; European/Canadian cities
   all "high" with no national tax model.
7. PS: no call-up pay, poach always at the minimum, mid-season base not prorated, protection scope data still "season".
8. Minimum grows with cap (data) vs fixed +$45K (03 B2, research).
9. Roles in contracts vs #7 Role promise: same mechanic or separate? (#7 unapproved).

## 9. Real-league facts in repo research (no web)
- fa-contract-prices.md:52, :242-260: top FA deals **55-70 % of total guaranteed**; at-signing guarantee ≈ **2.0-2.2 × APY**
  for top FAs; mid-tier (2-5 % of cap) 2-3 yrs with ~1-1.5 × APY guaranteed; per-position total-gtd % QB 69 · RB 63 ·
  WR 72 · TE 62 · OL 66 · DL 64 · Edge 67 · LB 66 · CB 58 · S 60 · K 14; top-10 FA mean years 1.4 (QB) to 2.9 (OL, Edge);
  5-year FA deals essentially gone (only extensions of under-27s).
- fa-contract-prices.md:262-268: 2026 FA: **78 % one-year deals**, 29 % at the minimum tier (≤ $1.3M), 61 % ≤ $2M, 9 %
  above $10M; minimum share by position RB 53 % … K 0 %.
- fa-contract-prices.md:317-319: bonusShare.star 0.42 + 2 full + 1 injury years ≈ the real 55-70 % guaranteed: "OK".
- pro-rules/03-contracts-cap.md: roster bonuses count in year earned (:26); non-guaranteed workout/reporting/weight
  bonuses always likely (:27); guarantees typed skill/injury/cap, vesting, **offsets** (:28); LTBE test and next-year
  true-up (:60); special LTBE rules (ranking bands, rookie year-1 likely, final-year NLTBE immediate) (:61); incentive
  category/position restrictions (:62); option bonuses prorate from exercise (:25); vet benefit ≤ $187,500 (:47);
  2026 minimums $885K … $1.3M (:45).
- pro-rules/04-roster-transactions.md:46-49, :83: PS 16 (6 unlimited, 10 ≤ 2 accrued) + IPP; weekly protection of 4;
  elevations 2/game, 3/season; poached player kept/paid on the 53 **at least 3 weeks**, ~6-day next-opponent block.
- **No repo figures** for: incentive share of contract value, actual weekly PS salary sources (only figures.json's
  "2026 levels scaled" comment), state income tax rates, jock tax, cost of living. These need research if #45 wants them.
