# #40 + #45 gap check (milestone 1)

_Management session, 2026-11-22, against main after the `mgmt/ai-valuation` merge (0d86110), with `mgmt/queue-1-7`
merged in. Each design item is
**built**, **partly** or **not built**, with where it lives today. The milestones that follow build the "partly" and
"not built" rows; choices made on the way go in `mgmt-40-45-inferences.md`._

## #40 trades, contracts and FA engine

| Item | State | Today |
|---|---|---|
| A1 4-season cap planner (committed, dead, rollover, must-spend, room, tightness, pressure weight, move prices) | not built | `next_cap_budget` looks one season ahead; AV1's projection carries cap hit per season but nothing prices moves over it |
| A1 cash floor in the planner | partly | `cash_floor_pace`, the 4-year blocks and the league 95 % settle exist; `ai_room_extensions` front-loads when behind; not priced as "nearly free" money |
| A1 GM cap-management error (years 2–4 blurred, structures tried) | not built | the rating is read only for the core-extension chance |
| A1 remove the fixed restructure → cut → trade sequence | not built | `ai_make_cap_room` still runs it in that order |
| A1 AI June-1 designations | not built | `designate_post_june1` exists (2 a season); only tests call it |
| A1 limits: void years ≤ 4, no compounding | partly | `restructure` adds void years without a cap of 4; asks anchor on the cap share (no compounding) |
| A2 Extension / Rework / Restructure with an ⓘ reason | partly | `extend_contract` adds years at a new APY + bonus; `restructure` built; no Rework, no reason export |
| A2 the real renegotiation rule (first any time; a raise 12 months after the last) | not built | `contractCooldownWeeks` 26 (our rule P10) |
| A2 rookie deals locked until after the 3rd season's last regular-season game | partly | `rookieExtensionAfterYears` 3 counts league years, not the game |
| A2 expiring-contracts hard stop and reminders | not built | `ai_resign` runs at the negotiating window; no stop, no reminders |
| A3 tags by price (franchise / exclusive / transition), tag and trade, tag position | partly | amounts and `apply_tag` built; `ai_tags` = best expiring player, true overall ≥ 82, franchise non-exclusive only |
| A3 tenders and offer sheets by price | partly | tenders ≤ 1.15 × market; AI sheets at a flat daily chance; matching at market × 1.1 |
| A4 the 5th-year option from the team's view and the planner | not built | `ai_fifth_year_options`: true overall ≥ 70 |
| A5 opening day in hours | partly | `World::hour` and 6-hour cooling-off exist; `fa_daily` steps days |
| A5 verbal fall-through by rival gap / personality / agent | not built | flat 5 % in `fa_open` |
| A5 "teams he's considering" list | not built | the FA log records a count only |
| A5 visits (declinable, AI visits too) | not built | draft-prospect visits only |
| A5 signing reasons with coaching quality | partly | `offer_pull` reads preferences, reputation, facilities, identity; no coaching quality, no weighting by player type |
| A5 pre-window interest word (00 §13, #60 dropped 2026-11-22: replaces tampering) | not built | |
| A5 comp-pick projection | not built | `award_comp_picks` only at the next league year |
| A6 trade finder, trade block, incoming offers as to-do, Make a trade | partly | `answer_trade`, `counter_offer`, `ai_trade_week` built; no finder / block / offers to the user |
| A6 trade tags (Not for sale ≈ 1.25×, Untouchable ≈ 1.6×) | partly | tags exist with a break cost; no Untouchable price, tags carry reputation costs |
| A7 comp pick weighed by the AI | not built | |
| A8 undrafted scramble with budgets and player choice | not built | turn order by draft order, fixed bonus by true overall |
| A9 holdouts: minicamp fines, forfeiture, in-season holdouts, trade price | partly | camp holdouts and camp fines built; minicamp fines loaded but unused; always end by cut-down |
| A10 no-trade clause as a contract term, waivers by destination | not built | a no-trade **promise** only |
| A10 permission to seek a trade | not built | |
| A11 Ruthless label | built | AV6 (V42) |
| A11 delegated-GM limits | not built | |
| True-overall gates to the team's view | partly | `ai_tags` (82), `ai_fifth_year_options` (70), `ai_resign` contributor / lets-stars-walk (80), star retention (85), core extensions (78), `holdouts_at_camp` (82), `udfa_contract` bonus, FA tiers (80 / 70) still read true overall |
| Dead code (`ai_resign_standin`, `standin_free_agency`) | not removed | |
| Export (planner, finder, offers, block, log with Why) | partly | transactions, trades with each side's value, pro report and the #10 Why line are exported |

## #45 contract structure

| Item | State | Today |
|---|---|---|
| A1 offers carry structure (quick shapes, void years, length; Advanced year by year) | not built | `Offer` / `FaOffer` = years + APY (+ promises); `market_terms` fills a fixed tier (bonus 42 / 30 / 8 %, guaranteed years 2 / 1 / 0) |
| The contract can hold structure | built | `ContractYear` (base, roster / workout bonus, proration, LTBE / NLTBE, guarantees with vesting, void, option) |
| A2 the player values each part (trait weights, non-guaranteed by his own cut risk) | not built | accepts at ~96 % of the ask APY, years ±1; FA ranks by APY ÷ ask |
| A3 he prices his future by self-belief | not built | the ask prices today's overall |
| A4 incentive types, negotiated escalators, contract bets | partly | the cap side of incentives (LTBE / NLTBE, true-up) and the rookie PPE built; nobody offers one |
| A5 team / player options, option bonuses, offsets | partly | only the rookie 5th-year option |
| A6 role terms (Star … Bottom of roster), dealbreakers, voiding on trade or claim | not built | promises (`start`) only |
| A7 AI structure from the planner, GM scales, negotiation rating, agent style | not built | the fixed tier |
| A8 five tax levels per city, fit marks per preference | partly | three levels (low / medium / high) at ±5 % on the ask; preference words exported without a fit mark |
| A9 practice-squad pay as a cap share with raises, call-up pay, real poaching contracts, prorated mid-season signings | partly | fixed $14K / $22K a week, counted as paid; poached = one-year minimum; mid-season signings carry a full season's base |
| A10 minimums grow with the cap | built | `minimumGrowsWithCap` (MG24P) |
| A10 weekly practice-squad protections | built | mgmt queue 7 (`mgmt/queue-1-7`) |
| A11 asks anchored on comparables (market table by money a year and guarantees at cap share, standing, leapfrogging, seeding by position value) | not built | `veteran_anchor` anchors a veteran to his own last deal; no market table |
