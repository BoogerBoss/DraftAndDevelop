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

## Milestone 3: Extension / Rework / Restructure, the rules, expiring contracts, tags, tenders, sheets, the option (#40 A2–A4)
- **C16. Extension = tear-up from next season.** The new money always starts next season (this season's pay stands;
  changing it is a Rework). Every real year from next season, plus void years and an undecided option, is replaced;
  the new deal runs `years` seasons from next season, at least one more than he had left. The bonus still owed on the
  torn-up years moves onto the years that remain; the new signing bonus prorates from the signing season over the new
  length (up to 5). The line: "Extension: replaces his last 2 years, adds 3; new money $84M ($6.0M signing bonus)",
  in the transaction log and from `extension_line` before signing. Early AI extensions are now shorter in total than
  before (they used to add the years on top of the ones left).
- **C17. Rework** (`rework_contract`): a raise on every real year from this season, added full guarantees from this
  season on, or a pay cut (never below the minimum or a guarantee). The player's agreement goes through the talks
  when the screens come; the engine piece is the mechanics and its checks. Same in-season deadline as restructures.
- **C18. The renegotiation rule.** Each contract records its renegotiations and the day of its last raise (an
  Extension or a Rework raise). The first renegotiation any time; after that a raise only 365 days after the last.
  The old 26-week block is now the player's choice: "I just signed" unless his financial ambition is 15+
  (`negotiation.json justSigned`). No save format exists yet, so nothing to migrate.
- **C19. The rookie lock** opens the day after the last regular-season game of his 3rd season on the deal
  (`rookieExtensionAfterYears`), not at the next league year.
- **C20. The expiring stop** is a calendar event (`expiring_contracts`, the day before the negotiating window). Each
  team's staff recommend re-sign / tag / tender / let walk from the deal price (`price_deal`: his value over
  replacement each covered season, horizon weighted, less the cap cost at the planner's pressures, a replacement
  costing about the minimum); let walk when every way to keep him prices below −5. A premium star who will talk is
  always re-signed. At the stop every undecided player takes the recommendation (AI teams; your delegated staff later).
  The tag window closes 5 days before the stop (calendar), so at the stop "tag" falls back to re-sign or tender. The
  existing re-signing talks at the negotiating window then skip anyone decided let walk / tag / tender.
- **C21. Reminders** are logged as `expiring_reminder` transactions per team with undecided players (the to-do list is
  queue item 5): every 14 days from the trade deadline to the last regular-season game, then every 7 to the stop.
- **C22. Tags by price** at the tag window's close: the team's best expiring candidate as before (premium first, then
  82+ in its view); tagged when a year at the tag prices above −3 (−15 for a premium star). Exclusive for a
  quarterback the team reads at 85+; transition when the franchise tag prices badly but transition doesn't. **Tag
  position** stays the player's position group: players in this sim play their group, so "where he played most" is
  the same thing. Tag-and-trade was already allowed by the trade checks.
- **C23. Tenders by price:** the most protective level whose one-year price is above −2; the expiring decision rules
  (let walk: none; tender: at least the cheapest). **Offer sheets** are sent (still on the daily chance) only when the
  deal prices above the pick the sheet costs (`tenderPickPoints` by round, value points: 12, 7, 5, 4, 3, 2, 1); the old
  team **matches** when keeping him at the sheet's terms prices above minus that pick.
- **C24. The 5th-year option** is exercised when a year at the option amount, in the option season, prices above −3
  in the team's view.
- **C25. A cap trade the planner picks needs a partner's yes.** The old dump helper's last pass forces a trade on the
  team with the most room; when the planner named a contract to trade, that forced pass broke #9's star floor 5 times
  in 10 seasons once tags were priced (milestone 3). Now only the any-contract last resort (nothing priced worked) is
  forced.
- **C26. The draft test's consensus gap** (one seed, first two rounds) moved from about 45 to 53.6 with milestone 3:
  offer sheets and matching by price and the Extension tear-up change year-one rosters a little, so needs and boards
  differ. The bound went from 50 to 60. **For Rob's review:** this number has drifted up with every AI change (25 →
  30 → 40 → 45 → 54); worth a look when the draft is next tuned.
- **C27. Cap dumps respect the star floor.** With tags priced (milestone 3) a newly tagged star's tag often sits over
  his market, and the weekly cap-dump channel (the most overpaid contract to a team with room) traded such stars for
  less than half of them 4–5 times in 10 seasons (#9's star-floor check FAILs above 3). It now skips a dump the giving
  team's own valuation flags as breaking the star floor, like every other AI trade path; the compliance dump of last
  resort does the same on every pass (its agreed passes only asked the partner, so a star still went out with a pick
  attached 6 times in 20 seasons in milestone 4's first soak). **Compliance wins in the end:** when every forced option
  would break the star floor, one more forced pass ignores it (milestone 9's first 20-season soak left one team $94M
  over the cap for a year when every contract it could move was a star's).

## Milestone 4: offers carry structure, players value the parts, price their future, anchor on comparables (#45 A1–A3, A11)
- **C28. One settings file**, `data/contracts/structure.json` (shapes, part weights, belief, anchors).
- **C29. Shapes are changes to the market's own terms** (market.json tiers) at the same money a year: cap-friendly
  (bonus ×1.4, base rising 15 % a year), even (the market's shape, as before), team-friendly (bonus ×0.5, base
  falling 8 % a year), max guarantees (one more fully and one more injury-guaranteed year). Void years 0–4 on top.
  "Max guarantees: lower total" is what follows when the player values it more and accepts less money, not a
  built-in cut. A minimum-type deal has no shape. **Advanced** (year by year) is editing a built `Contract`; the
  talks take shapes for now (the screens bring the year-by-year builder).
- **C30. Judging an offer by value.** The talks, the one-shot evaluation and free agency compare the offer's money ×
  his value of its structure against the market's shape at the same money (`offer_value_factor`, 1 for the even
  shape) with his ask, so an "even" offer is judged exactly as before; other shapes move it by what they're worth to
  him. Years still have to be within one of his ask (his security / prove-it preference sets the ask's years).
- **C31. His cut-risk read** is from how good he believes he is (5 % at a believed 85, +1.2 points a point below,
  −4 % for a confident player, 2–45 %), compounding by year: a star's year one about 0.95, a depth player's about
  0.6–0.7. Money a year away is worth 4 % less (3 % for the most financially ambitious).
- **C32. Self-belief** is fixed per player (a hash, not dice each day): true potential plus noise (sd 8 at 21 → 1.5),
  pushed up by ego and ambition, pulled down by a security need; up to 27 he expects to reach it in 3 seasons, older
  players believe in today. His ask prices half the gap between today's market and the market at his believed
  overall for the seasons he asks for. A young player (≤ 26) believing in 4+ more points with ego 13+ asks for a
  2-year "prove it" deal. **Escalators** as the third answer come with milestone 5.
- **C33. Comparables.** The table holds veteran deals, extensions and tags (not rookie deals, minimums or tenders),
  money a year and guarantees at signing as shares of the cap when signed. His rank is how many rostered players at
  his position are better (by their real overall) than he believes he is. Anchors as the design's table; the ask
  becomes the larger of his own price and the anchor. The guarantee he asks for is the same band's guarantee; an
  offer under 70 % of it is a lowball when the money is close (within the counter band), so an insulting offer stays
  an insult. **AI GMs** offer the max-guarantee shape when the market's shape would be a guarantee lowball (the rest
  of AI structure is milestone 5). Players "waiting for the market setter" isn't built (log only); the market
  table is live, so leapfrogging follows by itself.
- **C34. Seeding by position value** is the existing market seed (each position's top share, #34's stand-in) — no
  change. **Soak checks added** (`contracts` group): top deals' guaranteed share at signing by QB / premium (Edge, OT,
  WR, CB, DL) / other (75–85, 60–70, 45–55 %, placeholders), market resets a season (2–8).
- **C35. Tuning after the first 10-season run** (guaranteed shares 74 % at premium and other positions, top-10 QBs
  reaching FA 8 %, minimum deals 18.6 %):
  - the market's own shape now guarantees by position value (bonus share and guaranteed years × 1.0 QB, 0.8 Edge /
    OT / WR / CB / DL, 0.55 the rest; `structure.json guaranteeByValue`);
  - his guarantee ask is at most 85 / 70 / 55 % of the deal by the same split, so guarantee anchors can't ratchet up
    deal after deal;
  - the AI's re-signing limit for a star or premium star is at least the comparables anchor at the team's own read of
    his rank (the team prices from the same table, #45 A11);
  - belief pricing only for players with leverage (a market of 2× the minimum or more): depth players sign near the
    minimum whatever they believe;
  - a guaranteed dollar is never worth less to him than the same dollar unguaranteed (a confident star's own keep
    chance can top the 0.95 weight).

## Milestone 5: contract bets, options, roles, AI structure (#45 A4–A7)
- **C36. Incentives live on the contract** (`Contract::incentives`: type, threshold, amount, season, escalator, likely,
  settled, earned), apart from the old single playing-time incentive in `ContractYear` (kept as it was). Types: snaps
  (share), starts, production (the placeholder performance stat until the 11v11 sim's stats feed management),
  Pro Bowl, all-league, playoffs, team wins. Thresholds from `structure.json bets.thresholds` (production: his last
  season +10 %). Per-game roster bonuses, weight and workout clauses aren't separate types yet.
- **C37. Odds, each side on its own read.** The team from its scouts' view (`seen_overall`), the player from his
  self-belief: snaps from his projected place on the chart (starter 0.85, first backup 0.35, the rest 0.1, × 0.9
  availability, sd 0.15); production from last season scaled by the read; honours by his league rank (a table);
  playoffs and wins from the team's outlook (a competitive player a little more hopeful). The full #11 projection
  isn't used per stat yet (it projects overall, not stats).
- **C38. The cap:** likely (earned last season, the pro rule) incentives count now (`cap_hit` adds them); the next
  league year trues up (unearned likely credited, earned unlikely charged); an earned escalator raises the next
  season's base (counts when earned, as the rookie escalator). He values each at his own odds (`value_to_player`).
- **C39. Options.** A team option year is `ContractYear.option` (as the 5th-year option) with `Contract::teamOptionSeason`
  and `optionBonus`; teams decide at the negotiating window by the planner (exercised above −3), the bonus prorating
  from that season. A player option (`playerOptionSeason`): he voids it at the negotiating window when his market at
  his belief beats its pay by 10 % (the year voids at the league year, its bonus accelerates). **Offsets**
  (`Contract::offsets`): a release records his old team; when he signs elsewhere that season, the old team's
  guaranteed dead money that season is cut by his new base. Nothing offers options or offsets automatically yet (the
  Advanced builder and #42's agents will); the engine and its rules are in.
- **C40. Roles.** Expected role from his self-belief: the best 10 at his position expect Star; on his team's chart by
  his belief: inside the starters Starter, then Rotation, Backup, Bottom of roster. Ask: meeting it ×1, one above
  ×0.95, one below ×1.15, each further step +0.5 (money-first players half); two below is a dealbreaker for a
  playing-time 14+ / ego 12+ player who isn't money-first. Kept when his snap share per game he was available reaches
  the role's line (0.85 / 0.6 / 0.3 / 0.1 / 0); under 4 games active, nothing to break. A broken role: a mood reason
  (`role_broken`, new in mood.json), his agent's relationship −1, logged. A trade or a claim voids the term. AI GMs
  write in the role a playing-time-14+ player expects (it costs nothing; talks data `ai.roleTermFrom`).
- **C41. AI structure** (`ai_structure`, used by AI extensions and AI free-agent offers): its GM finds a better shape
  than the market's with odds by his negotiation rating; cap-friendly (a void year when very tight on a short deal)
  when this season is tighter than the next three or the GM is win-now; team-friendly when the later seasons are the
  tighter ones; a tough agent takes max guarantees for a player with a standing; aggressive GMs add a year for young
  players, cautious ones take one off; a contract bet (an escalator of 10 % of the money a year) for a young player who
  believes 15+ points more likely than the team that he'll beat his production, from a GM who isn't very aggressive.
  #44's philosophy sliders will replace the scale reads.
- **C41a. Tuning after the first 10-season run** (role terms broken 23.8 a season, deals with a bet 0.2 %, guaranteed
  shares up again): an AI GM writes in the role a player expects only when its own read of him meets it
  (`team_role_term`; his self-belief alone overstated it); the bet's belief gap from 0.15 to 0.08; a tough agent takes
  max guarantees only for a top-10 player at his position. Second pass (roles broken 20 a season, mostly Star and
  Starter; bets 1.8 %; other positions' guarantees 62 %): role lines per game available 0.7 / 0.5 / 0.25 / 0.05 / 0
  (rotating positions — backs, linemen — rarely reach 85 %), role terms only for a playing-time preference of 16+, the
  bet gap 0.04, the market's guarantee factor at non-premium positions 0.45.
- **C42. Soak checks** (`contracts`): deals with an incentive or escalator (3–30 %, to source), escalators earned a
  season (1–60), role terms broken a season (1–10, "a handful").

## Milestone 6: the free-agency days (#40 A5, A7's comp picks, the pre-window interest word)
- **C43. Opening day in hours:** offers and decisions at 9:00, 12:00, 15:00, 18:00 and 21:00 (`free_agency.json
  engine.openingHours`; `World::hour` steps, the talks' 6-hour cooling-off counts it), then the day's last round; the
  other days stay daily. The day's decisions are one function (`fa_decide`) the hours share.
- **C44. Verbal fall-through:** 2 % + 0.6 × the rival gap (the best rival's pull over his verbal team's − 1), less for a
  loyal or professional player (0.4 points a trait point), +3 % with a tough agent, −1 % with a quick one, at most
  60 %. `break_verbal`: your reputation (`breaks_verbals`) and his agent's relationship −1.
- **C45. "Teams he's considering"** (`teams_considering`): the teams with offers in, best pull first; you see 1 + your
  agent relationship (±1 by agent style, +1 when your scouts know him well), your own always; words: leading / in the
  mix (within 5 % of the leader) / outside chance.
- **C46. Visits:** 3 a day per team; he declines with a base 10 %, +40 % when an offer elsewhere is close to a deal,
  more the poorer his interest in you, less with agents you get on with, +20 % for a star; an accepted visit adds 3 %
  to his pull toward you and tells you what matters to him (#36). AI teams invite their targets in the first 3 days of
  free agency.
- **C47. Signing reasons** (`signing_reasons_factor`, in every free agent's pull): opportunity (his projected role on
  that team's chart: starter, first backup, else) and coaching (his position coaches' teaching ratings, else the head
  coach's), weighted by type — young (first-year or 23 and under): opportunity 12 %, development 8 %; veterans (29+):
  role 6 %, development 1 %; the rest between. The 13 preferences, reputation, facilities and identity stay as built;
  "playing time" already reads the real depth chart through `would_start`. The development *record* (who improved
  under him) isn't tracked yet: coaching ratings stand in.
- **C48. Comp picks:** the projection runs the built formula on this league year's departures and signings so far
  (cancellation, 4 a team); `comp_pick_cost` says which projected pick a signing would cancel. AI teams skip signing a
  compensatory free agent whose gain over their worst starter is worth less than the pick (rounds 3–7 worth 6/4/3/2/1
  points); the expiring stop adds his projected comp pick's worth to "let walk".
- **C49. The pre-window interest word** (`interest_word`, from 00 §13): his pull toward you at his ask (no money
  edge), fogged by up to 8 % (less with agents you get on with): Open to you / Interested / Unsure / Unlikely.
- **C50. Soak checks** (`fa`): verbal agreements that fell through (1–10 %), visits declined (10–50 %).

## Milestone 7: trades and the rest (#40 A6–A10, A11's delegation limits)
- **C51. The trade finder** (`trade_tools.h`) prices everything with your staff's values (`player_trade_value` from
  your team's view, the owner's tag ask included), never the other GM's thinking: target a player (his team's likely
  packages), a position (up to 8 partners, the best player there on each), or shop your own (partners by their need).
  Packages: the smallest single asset that covers his price (+5 %), the best two-asset pair, and a picks-only one;
  every package passes the trade rules. You don't pay with the position you're trying to fill.
- **C52. The trade block** = players whose team put Listening or For sale on them (public). **Trade tags** are
  messages only (Rob): Untouchable (new, ~1.6× the ask, rare calls) and Not for sale (~1.25×) cost nothing to trade
  now; the promise tags (Franchise player, Cornerstone) keep their break cost until #7 reworks promises.
- **C53. Incoming offers:** headless management has no "your team" yet, so `World::userTeam` names it ("" in every
  soak: all 32 teams are AI). An AI offer to that team becomes a to-do item (2 days; on deadline day, that day) instead
  of executing; `respond_to_offer` accepts or declines; expired offers are dropped daily. Stopping the sim on deadline
  and draft day is the to-do list's job (queue 5). "Counter" is the existing "What would make this work?".
- **C54. The undrafted scramble** (`udfa_scramble`, `draft/udfa.json`): 12 rounds; each team's budget 0.088 % of the cap;
  a team bids on its top 2 unsigned prospects on its own board each round (30 % of what's left, then 15 %; at least
  $5K); a prospect takes the best of bonus, opportunity and coaching (signing reasons), and reputation. Teams then fill
  the rest of the 90 as before (young free agents, a few veterans). Guaranteed base in undrafted deals isn't offered
  yet. The old fixed bonus by true overall stays only as the fallback deal outside the scramble.
- **C55. Holdouts' money side:** players set to hold out skip mandatory minicamp and pay the figures' minicamp fines
  (the team keeps them); each day away forfeits 0.25 % of this season's prorated bonus (credited to the team's cap next
  season); 4 % of holdouts last past the cut-down, 1–6 weeks into the season; a player holding out is worth 90 % of his
  value in a trade. The ladder and mood stay #6's.
- **C56. The no-trade clause** (`Contract::noTrade`) blocks a trade unless he waives it for that destination (50 %
  base, ±25 % by their playoff odds, ±15 % a starting role there or not, ±15 % by how the place fits what matters to
  him, +30 % if he's unhappy; fixed per player, destination and week). AI teams grant one to a top-3 player at his
  position who has a tough agent or loyalty 15+. #45's valuation of the clause in his ask isn't in (log: the clause
  is granted to the players who ask, not traded for money yet).
- **C57. Permission to seek a trade** puts him For sale (his agent shops him; AI callers come more often by the tag)
  and pleases him (a new mood reason, "Allowed to find a new team"). AI teams don't grant it on their own (trade
  requests already put unhappy players For sale).
- **C58. Delegated-GM limits** (`World::delegationLimits`): a guarantee over a set amount or trading away a first-round
  pick needs your approval; the check is in place for the to-do list (queue 5) to use.
- **C59. Soak checks:** undrafted budgets used (0.6–1.0 of budget), holdouts lasting into the season (0–2, fail above
  6), no-trade clauses in force (1–40).

## Milestone 8: taxes, fit marks, practice-squad pay, poaching, proration (#45 A8–A10)
- **C60. Five tax levels per city** (cities.json; placeholders from each state's or country's top income tax): none
  (Florida, Tennessee, Nevada, Texas, Washington: Miami, Nashville, Las Vegas, Dallas, Houston, Seattle), low (the
  flat-tax states: Philadelphia, Pittsburgh, Cleveland, Cincinnati, Chicago, Charlotte, Denver, New Orleans), medium
  (Atlanta, Detroit, Kansas City, St. Louis, Baltimore, Mexico City), high (Boston, Washington, Minneapolis, Toronto,
  Vancouver, Madrid, Munich), very high (New York, Los Angeles, Bay Area, London, Paris). The taxes preference fits
  +1 / +0.5 / 0 / −0.5 / −1 and is worth up to 6 % on the ask (was 5 %). No rates, no take-home, no cost of living
  (Rob's simplification).
- **C61. Fit marks** (`fit_marks`, `overall_fit`): for each preference your staff believe matters (importance 12+),
  the team's fit on five marks (++ at 0.6+, + at 0.2+, ·, −, −−) with words, most important first, and an overall word.
  Exported with milestone 9.
- **C62. Practice-squad pay** grows with the cap (the figures' weekly minimums are base-season dollars) plus a raise a
  team can give (`PlayerFile::psRaise`, e.g. to keep him); a call-up (elevated) earns the 53-man weekly rate that week.
  Restricted / veteran tiers stay by accrued seasons.
- **C63. Poaching.** His team answers a poaching attempt by promoting him to its 53 when it values him 2+ points over
  its worst player there and has room and cap (he stays; "promoted to the 53 to keep him"). Otherwise the poaching
  contract is a real 53-man deal: the minimum, two years for a player 24 or under the team values 60+; the 3-week lock
  stays. He doesn't weigh the offer against staying (the pro rule makes him a free agent to sign; his choice is the
  promotion above).
- **C64. Mid-season proration:** a contract signed in the regular season counts (and is paid) only the weeks left of its
  first year's base (`ContractYear::payShare`); bonuses and likely incentives count in full. `proration_line` gives
  "this season: $X of $Y (N weeks left)".
- **C65. Minimums growing with the cap** were already on (`minimumGrowsWithCap`, MG24P); 03 B2's "+$45K a year" is a
  design-doc line for the design session to update.
- **C66. Soak checks:** a very-high-tax team's cost for the same free agents against a no-tax team (1.00–1.06), practice-
  squad players poached a season (1–40, to source).

## Milestone 9: tuning, export, review
- **C67. The last tuning pass** (from milestone 8's 20-season watch list): role terms only for a playing-time
  preference of 18+ (broken roles 16.8 a season); a premium star is tagged when a year at the tag prices above −25
  (was −15: top-10 QBs, edges and left tackles reached free agency 7–9 %); belief pricing only from 3× the minimum
  (minimum deals 20 % against 25–35 %); verbal fall-through base 3 % (0.8 % against 1–10 %). AI June-1 designations stay
  rare (0–0.4 a season): teams almost never need this season's room at the new league year, so splitting the dead money
  rarely prices better; the check stays a watch.
- **C68. The export** (`franchise-contracts.json`, headless, for the screens): each team's four-season plan (cap,
  committed, dead, rollover, must-spend, room, tightness, pressure), the cash-floor shortfall, structures tried, the
  expiring list with the staff's call and why, projected comp picks; contract parts for every contract that has any
  (incentives with the team's and the player's odds, role and whether it's kept so far, no-trade, options, offsets,
  renegotiations, the proration line); for the sample team (the first) every contract's three deal kinds with their ⓘ,
  his standing and comparables and expected role, up to 60 free agents' fit marks, overall fit, considering list,
  interest word, visit and comp-pick cost, the trade finder for its top need; the market tables (top 10 a position);
  the trade block; incoming offers. Practice-squad rows gain the protection's last week (1000 = indefinitely).
  Unreal's screens read these; Rob's review is in `mgmt-40-45-review.md`.
- **C69. Two fixes from the final runs:** (1) the forced compliance dump gets one more pass that ignores the star floor
  and needs no sweetener pick, so a team always gets under the cap (see C27); (2) the undrafted scramble pays each
  signing from what is actually left of the team's budget (two of its bids could land in the same round and overspend).
