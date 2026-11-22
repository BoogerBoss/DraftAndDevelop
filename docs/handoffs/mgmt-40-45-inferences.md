# #40 + #45: choices made without asking

_Management session, branch `mgmt/contracts` (from main 0d86110 with `mgmt/queue-1-7` merged in). The brief
(`mgmt-40-45-implementation.md`) asks for choices to be logged here instead of stopping for questions. Numbers are
placeholders to tune; each line names where it lives._

## Milestone 1: gap check
- **C1. Base.** The branch starts from main after the AI-valuation merge **plus** `mgmt/queue-1-7` (sim hookups and
  weekly protections, not yet on main), because #45 A9 (practice-squad pay, poaching contracts) builds on the weekly
  protections. Merging this branch brings queue 1 and 7 with it.
- **C2. Scope added since the brief.** 00 §13 (2026-11-22) replaces tampering with a **pre-window interest word**;
  it's an FA piece, so it goes with milestone 6 (#40 A5). #58 (poaching), #61 (multi-team trades) and #81 (in-season
  free agents) are separate queue items and stay out.

## Milestone 2: the cap planner (#40 A1) and the true-overall gates
- **C3. Units.** Prices are in `World::value` points (the overall-point scale every AI roster decision already uses),
  not #9's curve units: the cap moves compete with the same values the roster AI cuts and keeps by. A cap $1M this
  season is worth `pointsPerMillion` 0.67 points in base-season dollars (the old release score's 1 / 1.5).
  `ai/valuation.json capPlanner`.
- **C4. Tightness is signed.** Rob's "tightness = shortfall ÷ cap" is read with room as a negative shortfall, so a
  roomy season has pressure below 1 (floor 0.2): its dollars are cheap but never free. Without that, every season with
  any room priced the same and front-loading never paid.
- **C5. Must-spend** = each starting slot (generator `starters`) the team's projected chart leaves empty or below the
  position's replacement level in Y2–Y4, at the market price of a starter at the starter bar (market.json
  `starterOverall`). Y1 has none: the season's roster is what it is.
- **C6. Rollover ahead.** Y1 uses the books' rollover; later seasons carry `rolloverCarry` 0.5 of the previous
  projected season's unspent room (teams spend some of it).
- **C7. The GM's error** is fixed per team and season (his read, not daily dice): weak cap managers (rating 1–20)
  misread years 2–4 by up to `blurSd` 4 % of the cap and on average 2 % too rosy (`blurOptimism`), growing with distance,
  so they over-restructure sometimes. A 20 reads them exactly. He looks at `2 + 0.25 × rating` restructure candidates.
- **C8. Cap compliance** (`ai_make_cap_room`) takes the move with the best price per $1M freed this season, then the
  next, until the team fits: restructures (each candidate with 0–4 void years, void years only on deals with under 3
  real years left, at most 4 on a deal), releases (now, or with a June-1 designation while one is left before June 1),
  and trading the contract (half his value over replacement kept, a 3-point sweetener). A restructure converts only what
  is still needed (at least $0.5M), not the whole base. If nothing priced works, the old any-taker dump stays as the last
  resort (a roster of guaranteed rookie deals).
- **C9. AI June-1 designations** come out of the same prices: a designation is chosen when splitting the dead money
  prices better than taking it now.
- **C10. Front-loading** keeps the room threshold (`frontLoadRoomShare`) and moves base only when the planner prices it
  at or above `frontLoadMinPrice` (0): this season cheap, later seasons dearer. Cash still owed to reach the floor costs
  `floorDiscount` 0.1 of a normal dollar.
- **C11. Gates moved to the team's view** (`seen_overall`, `seen_upside`: `believed`): tags (82), the 5th-year option
  (70), re-signing's young-riser test and star retention (85), core extensions (78), room extensions (70), holdout
  eligibility (82, the team's read of its own player until #45 A3 gives the player his own belief). **Left on the
  truth, on purpose:** the public "lets stars walk" reputation event (the media see the player), the player's own
  playing-time read (`would_start`), the agent's leverage in the opening ask (the agent knows his client), the FA
  market tier (league-wide, no team), soak measurements, and the undrafted bonus (replaced by the scramble, milestone 7).
- **C12. Dead code removed:** `ai_resign_standin`, `standin_free_agency`.
- **C13. Soak checks added** (franchise soak, `cap` group): restructures per team a season (watch 0.3–3; the pro rate
  still to research), AI June-1 designations a season (1–15, "a handful"), teams in cap hell (room under 2 % three
  seasons running: 0–2, fail above 6).
- **C14. The dead-weight channel** (#10 named it, nothing acted on it): at the new league year, before free agency
  opens, an AI team releases the players its audit marks as dead weight (cap hit over 1.5 × his market, projected
  below a starter) when the planner prices the release at `deadWeightMinPrice` (0) or better, with a June-1
  designation when splitting the dead money prices better. This is where AI June-1 designations come from: cap
  compliance alone never needed them in the soak (0 a season without this channel).
- **C15. Front-loading and rollover.** With the league's full rollover, this season's unspent room isn't lost, so a
  front-load prices this season's dollars at `frontLoadNowShare` 0.1 (in full when rollover is off). Pricing them in
  full stopped most front-loads and the 20-season soak's cap use fell from 91.6 % to 87.0 % (the drift queue item 2
  fixed).
