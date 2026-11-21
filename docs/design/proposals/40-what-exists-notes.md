# #40 Trades, contracts, free agency and signings — what exists today (notes)

_Fact brief for the #40 proposal, 2026-11-21. Read-only survey of docs, data and code on `main` (5074202) plus the
unmerged branch `mgmt/ai-valuation` (AV0–AV6, e4e6df7). Not a design. Refs: `00 §13` = 00-systems.md section;
`03 B5` = doc 03 row; `09 5f` = doc 09 segment; code paths under `mgmt/src` unless stated._

## 0. Frame: what #40 is, and what it must not redo

**Scope (00 backlog #40, merged with #50):** trade screen and trade finder; extensions; holdouts; tags; rookie deals;
FA days; AI GM behaviour and labels (Cutthroat, #24 Q7); players' side of trades (no-trade clauses as a #45 lever,
trade requests, reactions; #5 / #6 hooks). **#50's engine** (now #40's): multi-year cap planning (extend, restructure,
cut / dead money, June-1 timing, front-loading, rollover, the GM's cap-management rating), FA (pre-pass, budgets,
bidding, verbal agreements, quiet weeks), re-signing and extensions (core extensions early, 5th-year option), tags and
RFA tenders (offer sheets, matching), waivers and PS poaching, UDFA signing day, comp picks, holdouts as a signing
outcome, the league minimum spend (90 % cash floor). Evidence cited: 20-season soak drifted to 78 % cap use.
**Implementation order (00-implementation-order.md row 6b):** #40 first, then #42 agents, #44 GM philosophy, #45
contract structure and bets, #54 scenarios, #58 poaching and roster games, #59 PS and call-up pay.

**Neighbouring backlog items (not #40, but touching it):** #42 agents as people (opening-ask inflation hooks into
relationships); #44 GM philosophy (positional values moving pay and trades; **review of GM labels**: Gambler,
Moneyball, Old guard, Patient builder, All in, Cutthroat → Ruthless); #45 contract structure value (dollar weights
per deal part, "prices his future", contract bets, AI offer shapes by cap timing); #54 scenarios (try a move on #11's
plan, see cap / dead money / holes; uses #40's cap engine); #58 poaching, stashing through the cut-down, claim
strategy; #59 PS salaries, call-up pay, cap treatment; #17 cap changes (proposal, **not approved**); #51 difficulty;
#53 injury-report lies; #56 player social posts.

**Already decided by #9 (approved 2026-11-20; proposals/09-ai-valuation.md) — #40 must not redo:**
- Value from each team's own scouted view at its GM's risk quantile; contribution over a 4-season horizon weighted by
  win-now lean ± owner; "this season's worth"; value over replacement (§1–3).
- Trades: roster after the trade (marginal team value), roster-slot cost, Day 3 pick-pile discount only, star floor
  (two best assets ≥ 50 % of a top-3 % player), body-count rule, picks priced from the original team's strength after
  the trade, conditional picks at the AI's own P (5–95 %, listed kinds in steps), resends get the same answer for 7
  days and a third annoys the GM, losing a starter priced via season worth, young stars keep their price (§4–6, §10).
- FA: market pre-pass M = clamp((demand ÷ supply)^0.25, 0.8, 1.2); visible ask falls 2 % / 1 % a day, rises 3 % per
  extra serious bidder to 1.25×; resets each league year; AI yearly FA budget ~20 / 50 / 85 % of room by spends ↔
  thrifty; AI extends / tags premium-position stars before FA (§7).
- Negotiation: agent opens with inflated terms pre-filled (tough +15–25 %, fair +5–10 %, quick 0–5 %, plus
  leverage); rounds quick 2 / fair 3 / tough 4 ± 1 relationship; the gap table (close / counter / lowball / insult;
  resends and step-downs = lowball); walk-away and cooling-off lengths; talk state per player–team per league year;
  meeting his current terms signs your own player; GM negotiation rating ~3–5 % price; delegated GM never > 20 %
  under (§8). How he values deal parts is **#45**, not #40.
- AI GM: eight dimensions (7 scales incl. draft lean + positional values); philosophy on the GM person; analytics
  scale meaning; trades rating = judgement noise; difficulty shifts AI GM / scout ratings only (§9).
- "What you see" lines for the trade screen, pick slot ranges ("Round 1, likely 18–28"), likelihood words for
  conditions, the moving asking range with a "why" word, rounds left / gap meter / cooling-off ⓘ.

**Already decided by #10 (approved 2026-11-20):** #10 decides **whether, when and why** (roster audit, needs list,
channels compete on value, recorded reason); **#40 decides how**: building and raising an FA bid, structuring an
extension or restructure, June-1 timing, tag or let walk, waiver priority. #40's cap planner prices options #10
compares (examples: "extend now vs next market vs draft"; "restructure X / cut Y / trade Z to clear $4M"). Channel
table: Cap trouble → restructure → cut → trade (ruthless cuts earlier, loyal restructures); Dead weight → cut at
offseason start or trade with a sweetener. Cadence table kept (daily cap compliance, Tuesday audits, offseason weeks
0–8, phase events, cut-down, deadline). No volume caps. Deadline buyers / sellers from #9 season worth.

**Also approved and adjacent:** #11 succession planner (team control per season: under contract / option / RFA-ERFA
/ tag possible / FA; "Decision date" flags for option deadline, rookie extension eligibility, tag window, RFA tender;
cap strip). #12 Part B (PS protections pro weekly rule with lengths, cut-down screen with claim likelihood and dead
money, daily waivers that stop when a scout flags, roster-limit strip). #24 wording (likelihood ladder; Q7 Cutthroat
waits on #40).

## 1. Trade screen and trade finder

**Docs decide**
- 03 #35–38, F: players and picks, future picks 3 drafts out; AI value "talent × need × fit × age / contract ×
  plan + tags" (superseded in detail by #9); cornerstones rarely moved; lopsided deals rejected; "What would make
  this work?"; one trade AI, no smarter toggle. 03 #37: trade hub / rumour mill replaced by the director of player
  personnel's pro report (R7: with cap-trouble hints, accuracy from his ratings).
- 00 §2: trade deadline after week 8 (data). 00 §15: hard stop on trade deadline day.
- 09 5b: header strip (both teams' cap room and roster count before / after); trade board (asset columns, players with
  contract summaries, picks with your view of class tier, a conditional-pick builder); impact panel (cap now and
  future, dead money from trading him, depth-chart impact); context column (their GM name + philosophy tag, interest
  meter, response with reasons, "What would make this work?", link to pro report; trades around the league; to-do /
  suggestions / needs / rumours). **Trade finder in v1** (target a player / position → likely partners and packages;
  shop your player → likely offers) using your staff's fogged valuations. Incoming offers as to-do items (Accept /
  Counter / Decline). **Trade block**: league-wide list of players with a chosen public tag; **Rumours** toggle with
  source and confidence, stale / overhyped / planted, calling the team tests one.
- 09 5c deadline day: live event, Continue = +1 hour; Offers / Shopping list / Buyers and sellers / Trade block; live
  league feed; Delegate lets the GM work the phones within policies.
- 08 I2: trades owned by the GM "with your approval above a set value"; policies such as "never trade first-round
  picks". 08 X4 advisor council ("Ask staff": GM vs HC on a trade).
- 00 backlog "Dropped": "post a need" (trade finder and For sale tag cover it).
- #10 §6: rumours from real AI activity (planned AV8).

**Code (main)** — `trades.cpp`: `player_trade_value` (convex curve on the team's belief at risk quantile, position
share, age, contract surplus, role scale, deadline seller discount, win-now, tag ask), `pick_trade_value`,
`check_trade` (window closed deadline → new league year; ownership; picks within 3 drafts; roster limit; cap after
trade, proration stays behind), `evaluate_trade` (additive; accept at get ≥ give × (1.05 + caution reputation)),
`execute_trade` (moves contracts via `move_contract_in_trade`, clears tags and PS protection, logs broken tags /
no-trade promises, `TradeRecord` with each side's value), `counter_offer` (adds proposer assets until accepted),
`ai_trade_week` (deadline sellers → cap dumps → depth trades → need trades, with weekly caps), `pro_scout_report`
(available / shopping / cap trouble / targets with estimated chart cost; exported). Draft-day trade-ups in
`draft.cpp try_trade_up`. **Branch AV3** replaces valuation with #9 (marginal team value, star floor, body count,
pick bell of slots, priced conditions) and adds `answer_trade` (resend memory, `reason` codes: fair / giving_more /
not_enough / star_floor / body_count / not_taking_calls).
**Missing:** any UI; a trade-finder function (search across teams for packages / partners); trade block and rumours
as data; incoming AI offers to the user as to-do items; multi-team trades (genre 13.4, MISSING; rare in the pro game);
AI–AI trade reasons (#10 AV8 plans them); weekly volume caps still exist until #10's loop (AV7).

**Gaps / contradictions**
- Tag names: 09 5b says "Untouchable, Listening, For sale"; 03 R2 / 00 §13 list "Not for sale". One name needed.
- 09 5b "their GM's philosophy tag" — which label set (see §11).
- Trade approval threshold (08 I2 "above a set value") has no unit (value in what? letters? chart points are hidden).

**Open questions:** trade finder output format and how many packages; whether incoming offers interrupt (stop rules);
how rumours are shown before #10 AV8; whether you can see the other GM's "reason" codes as the #9 "What you see" lines.

## 2. Extensions and re-signing

**Docs decide**
- 03 #24–29: transparent negotiation, offer value dominates; GM staff ability matters; anchoring and rising
  dealbreakers; performance affects pay; fogged "risk of leaving"; willingness to talk (some signal they want out).
- 02 E1: talk to your own anytime within pro restrictions (rookie deals not renegotiated early); players can refuse
  ("I just signed").
- 09 5a: offer builder Simple / Advanced (base per year, signing bonus, roster / workout bonuses, incentives,
  escalators, full / injury guarantees); promises (starting role, no-trade, future extension); live cap table with
  Scenarios (cut before / after June 1, restructure, extend, trade); agent block (style, rounds left, gap meter,
  Submit / Walk away); greyed options carry ⓘ; priority shifts explained. Bulk re-signing "use the staff's recommended
  offer". Quick actions with no talks: rookie-scale deals, tags and tenders, 5th-year options.
- 09 Seg 4: "Re-signings, tags and tenders" phase stop with staff recommendations and bulk actions. 09 Seg 1:
  Transactions → Contracts tabs Cap table · Expiring and extensions · Tags and tenders.
- 09 6a player page Contract tab: year by year, guarantees, dead money if cut or traded, agent, **extension
  eligibility**, contract history. 6c team page: cap table, dead money, expiring contracts (figures public, plans not).
- Answers 5 (negotiation.json comment): likelihood words ("leave" for your player, "market" for others), shown first on
  player page, contract screen and draft board.
- 00 §13 / #9 §7.7: AI extends premium-position stars before FA (top-10 QB / WR / CB reaching FA 0–5 %).

**Code (main)** — `negotiation.cpp`: `player_ask` (market APY × preference effects, reputation, GM `gmSkill`,
promises × credibility, mood, veteran anchor; length by security / prove-it; unwilling when cooling-off 26 weeks
after signing (our rule P10, `contractCooldownWeeks`), tagged after July 15, rookie deal before year 3
(`rookieExtensionAfterYears`), or "tests the market" 35 % for money / winning-minded final-year players);
`evaluate_offer` one-shot within flexibility; `negotiate_extension` (hard-ball event below 85 %; "pays_own" if early);
`ai_resign` (at the negotiating window; contributors ≥ 30 % snaps or young risers; age limit by ruthless; limit =
market × 1.05, stars × 1.25 (`starRetention`); 97 % of next cap); `ai_core_extensions` (rookie-deal starters from
year 3, chance by ruthless and GM cap_management; stars a year early); `contracts.cpp extend_contract`;
`ai_contracts.cpp ai_resign_standin` (**dead code, never called**). `likelihood` words built (data in negotiation.json).
**Branch:** f5aae83 `ai_room_extensions` (room-rich teams extend up to 4 and front-load), `next_cap_budget`; AV5
`TalkState`, minimal agents (40 agents, style split 25 / 50 / 25, relationship −2..+2), `opening_ask`,
`our_valuation`, `submit_offer`, `withdraw_offer`, `ai_extend` (all AI re-signings and extensions go through talks).
**Missing:** the Advanced offer builder's parts are not valued by the player (#45); escalators and option bonuses in
extensions; "extend with years left" restructured as new money (extend_contract adds years at a new APY + bonus);
no UI.

**Gaps / contradictions**
- AI selection gates still read **true overall** on main and on the branch: `ai_resign` contributor / "lets stars
  walk" (80+), star retention (85+), core extensions (78+), holdout eligibility (82+) — against #9 principle "never the
  truth" (#9 §10.1). Branch fixed valuation but not these thresholds.
- Contract cooldown 26 weeks is our own rule (P10), not pro; 02 E1 says "pro-style restrictions".
- 09 5a ⓘ example "Can't offer 6 years: over the maximum for his age" vs 03 B3 "no maximum length" — the age cap is a
  player preference / market `yearsByAge`, not a rule.

**Open questions:** what the Expiring and extensions table shows (risk-of-leaving word, staff offer, deadline);
when extensions are allowed in season; how the delegated GM's policy limits read (max per year, years, guarantees).

## 3. Holdouts

**Docs decide:** 03 #25 keep; R13 holdout or hold-in by situation and personality; B10 fines low priority, pro-style
(daily camp / minicamp fines, bonus forfeiture) as rules data; 02 financial ambition drives holdouts; 05 #4 mood →
holdouts; 09 5a "Later: agent-driven holdouts". **Proposal #06 (not approved)** §4: a holdout ladder (stage 1 holdout,
stage 2 public trade demand after 14 days with no offer in his ask band or a Major bad memory; stage 3 behind a
setting), ways out (extend, trade, permission to seek a trade, promise). #50 text: "holdouts as a signing outcome".
**Code:** `holdouts_at_camp` (overall ≥ 82, ≤ 2 years left, market ≥ 2× cap hit, ambition ≥ 14 (−2 if unhappy),
accrued ≥ 3; AI pays 85 % via extension; hold-in unless ambition ≥ 17 and professionalism ≤ 8 → Did Not Report with
daily camp fines $60K vet / $45K rookie charged to team cash), `holdouts_daily` (ends at a random date ≤ the day
before cut-down). `story.json` cards: holdout (talk / hard line). Minicamp fines are loaded (`fineMinicamp`) but
**never used**; no bonus forfeiture; no in-season holdout; no user decision path beyond the card.
**Gaps:** every holdout ends by the cut-down (06 calls it "nothing comes after"); fines go to team cash only.
**Open:** whether #40 or #6 owns the ladder; whether a holdout blocks his trade value / tags.

## 4. Tags (franchise / transition) and RFA / ERFA tenders

**Docs decide:** 03 B5 (one tag a year; non-exclusive = 5-year average of top-5 cap hits at the position as cap share
× this cap, or 120 % of last salary; exclusive = greater of that and this year's top-5 average; transition = top 10;
compensation two 1sts / right of first refusal; long-term deal deadline July 15; 2nd tag 120 %, 3rd 144 % or QB tag);
03 B6 (RFA tenders 1st / 2nd / original round, each or 110 %; ROFR tender for undrafted; offer sheets due mid-April,
5 days to match; ERFA one-year minimum, can't talk to others; unsigned-UFA June 1 tender, exclusive rights from July 22
to the Tuesday after week 10); R12 in. 09 5f: RFA offer sheets show pick compensation before you send; market tags
UFA / RFA. 09 5a: tags and tenders are quick actions. 00 §2: combine + tag window. R4 reputation pattern "repeated
tags".
**Code:** `contracts.cpp` `franchise_tag_amount`, `tag_amount_for` (franchise | exclusive | transition),
`apply_tag` (counts per season, `tagCount` repeat factors), `tender_amount`, `free_agent_class` (ufa / rfa / erfa by
accrued); `free_agency.cpp` tenders at the negotiating window (AI picks the highest tender ≤ 1.15 × market value; ERFA
if value ≥ a floor), `offer_sheet`, `offer_sheet_match_cost`, `match_offer_sheet`, AI sheets at 0.2 % a day per
tendered player, AI matches if market × 1.1 ≥ sheet; `fa_june1`. Calendar (data/league/year.json): tag window
(−22 days), tag window close (−8), negotiating window (−2), RFA offer deadline Apr 17, June 1, tag deadline Jul 15,
June-1 tender rights Jul 22. `ai_tags` at window close: best expiring player overall ≥ 82, age ≤ 30, tags if tag ≤
1.25 × market (**franchise non-exclusive only; never exclusive or transition; true overall**). Tagged players won't
sign long-term after July 15 (`player_ask`). Branch AV5 V36 fixed tags / tenders keeping the minimum-benefit flag.
**Missing:** exclusive / transition use by AI; tag-and-trade; position for tag = "where he played most" choice;
a user flow for tag vs tender vs let walk.
**Open:** how the tag decision is priced against extend-now / market (#10 example hands this to #40).

## 5. Rookie deals and the 5th-year option

**Docs decide:** 03 B3 (4 years drafted, 3 undrafted; bonus prorated over max 4; raises ≤ 25 % of year one), B4
(slotted scale ~$57M for #1 … ~$4.5M last; option tiers: base 3rd–25th, playing-time 3rd–20th, one Pro Bowl =
transition amount, two+ = franchise amount; exercising guarantees option year and unguaranteed year 4), B8 proven
performance escalator rounds 2–7 (levels 1–3). 09 5d: drafted rookies keep the wage scale (no rookie pool). 09 5a:
rookie-scale deals and options are quick actions. #11 flags option deadlines and rookie-deal ends.
**Code:** `rookie_contract` (scale by pick from figures.json `rookieScale` as cap shares, bonus share), PPE
(`ppe_level`, data `ppeL1…`), `fifth_year_option_amount`, `exercise_fifth_year_option` (guarantees year 4 and option),
`ai_fifth_year_options` at league year + 53 days (exercise if **true** overall ≥ 70 and amount ≤ 1.2 × market),
`rookieExtensionAfterYears` 3, core extensions from year 3.
**Missing:** rookie holdouts (excluded by accrued ≥ 3); UI. **Open:** option decision screen content (projected
amount tier, likelihood words).

## 6. Free-agency days

**Docs decide:** 03 R5 (days, daily reviews, improve offers, fogged "teams he's considering", verbal agreement can
fall through; visits later); 03 #31 signing factors (money, contention, role, coach / scheme, location / market /
climate, loyalty, home country; team reputation big); 03 #32 / 02 E3 early contact + legal pitch window, tampering
risk (fine / lost pick / voided deal), E5 AI does it too; 03 #33 staged commitment, visit budgets later; 03 #34 AI
bidding by need, cap space, philosophy. 09 5f: one live screen — negotiating window (2 days, Continue = ½ day; verbal
agreements only here; fall-through chance by rival gap, personality, agent style; breaking costs reputation; "needs
tuning"), opening day hourly, daily rounds ~2 weeks, quiet weeks (prices drop; some wait for camp / injuries).
Responses Accept / Reject / Negotiate / Close to deciding (agent may reveal a rival figure). Tabs Market / My offers /
Moves; over-commit with warning, clear space by next step or the deal falls through; RFA sheets; **Visits (simple
version now)**; Delegate for X days. 06 O2 owner one-off talk (e.g. over budget for a free agent).
**Code (main):** `free_agency.cpp` `fa_negotiating_window` (tenders, AI offers, verbal at pull ≥ 1.02), `fa_open`
(verbals sign or fall through at a flat 5 %), `fa_daily` (40 active days, AI offers ≤ 2 per team per day, 6 targets,
raise 3 % / day when contested to 1.18; players sign the best pull above a hidden daily bar 1.04 → 0.80; veterans
30+ hold for +0.04), `fa_late` (weekly to week 8, teams with holes sign unsigned veterans), `make_fa_offer` (one live
offer per call), `offer_pull` (offer ÷ ask × reputation, traits, facilities, identity), `unsigned_veterans_retire`,
`scouting_fa_talk` (talks reveal preferences, #36). `standin_free_agency` is dead code.
**Branch AV4:** `fa_market_prepass`, moving ask, sign within 3 % at day end (bar tables gone; verbal bar 1.02 stays),
AI yearly budget, F72 market prices on cap × (1 + mean carryover) up to +60 %.
**Missing:** tampering (no code); visits for free agents (only draft-prospect visits in scouting); opening-day hours
(branch V33: "the code has no hours", opening day cooling-off is 1 day); verbal fall-through by rival gap / personality
/ agent (flat 5 %); breaking a verbal yourself; "Close to deciding" agent reveal; over-commit grace step; teams he's
considering list; FA talks use daily offers, not TalkState (V35).
**Contradictions:** visits — 03 R5 / v1 table "visits later" vs 09 5f "simple version now". Opening day hourly (09)
vs code daily.

## 7. Cap planning: restructures, June-1 cuts, dead money, rollover, cash floor

**Docs decide:** 03 #22 two cap models (full / simple); top-51 offseason rule default; B1 cap ~$325M 2027, floor 90 %
cash per team over blocks + 95 % league-wide, full rollover; B2 minimums by credited seasons; B8 incentives LTBE /
NLTBE settled next year; 03 #39 AI "multi-year cap planning, weekly roster audits"; R7 cap-trouble hints. 09 5a / 5b
live cap table, dead money, Scenarios toggle; 09 6f Handbook "Terms explained" (guarantees, proration, void years,
dead money, offsets). #54 scenarios backlog. #10 cap-trouble channel. 06 U6 player cash must meet the cash floor.
Research: Madden CPU cap hell from repeated restructures and a compounding multiplier (genre H4, management-feature-
gaps §5).
**Code (main) — the full model is largely built:** `ContractYear` (base, roster / workout bonus, proration, LTBE /
NLTBE, playing-time incentive, guarantees with vesting, void years, option), `TeamCap` (rollover, adjustments,
`psPaid` (PS pay **counts against the cap**), cash, dead money, `june1Used`, `june1Pending`, tags used),
`team_cap_used` (top-51 in offseason), `cap_limit` (cap + rollover), `release_saving`, `on_release` (June-1 split by
date or designation; waived contracts move to claimer), `designate_post_june1` (2 a season; **user / tests only, AI
never uses it**), `restructure` (base → bonus, optional void years), `move_contract_in_trade` (proration accelerates
to old team), `contracts_new_league_year` (expiry, void years, PPE, rollover, incentive settlement),
`contracts_daily` (vesting, June 2 relief, cash, cash-floor settlement), `check_contracts` legality every day.
AI: `ai_make_cap_room` (restructure biggest base above 3× minimum with a void year if < 3 years → release lowest value
per dollar saved, respecting group minimums → `dump_for_cap` trade with a pick sweetener), `ai_cap_compliance` daily,
`ai_front_load` at camp and after cut-down. Re-signing budgets against 97 % / 95 % of **next** season's cap only.
`visibility.json`: incentives and vesting dates hidden from other teams; guarantee headline rounds up 0–25 %.
**Branch:** f5aae83 cash-floor blocks repeat every 4 years, league 95 % floor settled, `next_cap_budget`; AV1
projection carries cap hit per season; V36 minimum-benefit flag bug fixed. Soak cap use 92 % (10 seasons), 84–86 %
(20 seasons, with F72).
**Missing:** a multi-year cap plan (no projection of years 2–4 commitments in decisions); AI June-1 timing; AI choice
between restructure / cut / trade by price (#10 wants #40 to price them); GM cap_management rating used only in the
core-extension chance; scenarios engine (#54); dead-money-aware trade impact in UI.
**Open:** how far restructures may push money (void years limit, "willing to restructure" players); how the AI avoids
restructure spirals (Madden's failure).

## 8. Compensatory picks (and staff-hire picks)

**Docs decide:** 03 19a, #30, R9, B7 (only expired UFAs, signed before a spring deadline; value from salary, snaps,
honours → rounds 3–7; gains cancel losses in the same tier; max 4 a team, 32 a year, top-up unconfirmed; tradable;
staff-hire picks two 3rds outside the 32). 00 §13. 09 5f market tag "comp pick impact" (signing him cancels a
projected comp pick).
**Code:** `draft.cpp record_cfa_signing` (before `comp_pick_deadline` May 5), `award_comp_picks` at the next league
year (value = APY percentile + 0.10 snaps ≥ 50 % + 0.10 Pro Bowl; rounds by value bands; min APY 0.6 % of cap; a gain
cancels a loss of the same round or better; max 4; 32; top-up at round 7), `award_staff_hire_picks`. Comp picks are
`DraftPick` with `comp`, `compReason`; tradable through normal pick trades.
**Missing:** projected comp picks for the UI / AI FA pricing (no "what will we get" function); AI doesn't weigh comp
picks when letting players walk or signing. **Open:** show projections (fogged?) on the market table.

## 9. UDFA signing day

**Docs decide:** 03 #20 short competitive window; 09 5d live scramble after the last pick (Continue = one round),
pool ranked by your board, opportunity indicator, scheme fit; players choose on bonus, guaranteed salary, opportunity,
fit, reputation; rivals' offers fogged; decisions in rounds; 90-man limit; tryout invites at rookie minicamp;
Delegate to scouts. UDFA money: a team **signing-bonus budget ~0.088 % of the cap** shared across signings; guaranteed
base open (counts on cap); 3 years, no PPE, no option bonus, no renegotiation before end of year 2.
**Code:** `franchise.cpp ai_offseason_fill` at the `udfa` event: generates an extra undrafted pool, then teams take
turns **in draft order** picking the best by `ps_value` (no bids, no player choice), then young free agents and up to
2 veterans; unsigned prospects become free agents. `udfa_contract`: 3 years at minimum, signing bonus $5K–$25K by
**true overall** (figures.json `undraftedBonus`), no budget, no guarantees.
**Missing:** everything in 09 5d beyond the turn order. **Open:** the bid model (bonus vs guaranteed vs opportunity),
how AI prices UDFAs from its board, budget enforcement.

## 10. Waivers and practice-squad poaching (as the signing engine)

**Docs decide:** 03 #3, R1, R15 (pro waivers, vested veterans exempt); 00 §13 / #12 Part B (PS 16 = 10 restricted + 6
unrestricted, +1 international; **4 protected at a time, weekly, each indefinite / X weeks / this week**; poached
player must be on the 53 for 3 weeks; daily waivers stop only when a scout flags; Delegate waiver claims; cut-down
screen with claim likelihood). #58 (stashing, claim strategy), #59 (PS pay, call-up pay, cap treatment).
**Code:** `roster.cpp` `waiver_order` (draft order through week N, then standings), `process_waivers` (claim period
hours/24; claims from `waiverInterest` registered by roster AI), `claim_player` (takes remaining base, guarantees
return via `on_claim`), vested veterans exempt until the deadline (rules), `poach_player` (protected check, 6-day
next-opponent block, 3-week lock), `set_protected` (≤ 4, **season scope**: `practiceSquadProtectionScope: "season"`),
`ai_roster_daily` weekly poach chance, `ai_cutdown`, `ai_form_practice_squads`, `practice_squad_contract`, PS weekly
pay $14K / $22K (figures.json) counted in `psPaid`.
**Gaps:** weekly protections with lengths not built (mgmt queue item 7); claims a season ran 315–322 on the branch
(watch, V11); no claim-to-block logic; poaching offers pay only the contract built by `contract_for` (#59 open).

## 11. Players' side of trades

**Docs decide:** 00 #40 text (no-trade clauses a #45 lever; trade requests; reactions of the player, old room, new
room; #5 / #6 hooks). 03 R2 breaking a tag (trading a Not for sale) costs credibility, most with him and his agent.
05 #4, #7 trade requests (keep). 09 5a promise "no-trade" and ⓘ "No-trade clause: only for players with 5+ years of
service" (no such rule in 03 or data). **Proposals #05 / #06 (not approved):** no veto except a no-trade clause; a
traded player arriving where a Grudge target plays gets "Shares a room"; "Granted his wish" memory; #06 permission to
seek a trade (Contract tab, trade block; mood "Allowed to find a new team"; AI grants it when rebuild / ruthless);
public trade demand as holdout stage 2; tags interact. fm26-systems-review #42 / ranked 8: permission to seek a trade
and ask the agent about market interest (MISSING). #56 social posts react to trades.
**Code:** no-trade is a **promise** (`Promise.kind no_trade`, valued in the ask by credibility, 0.04), not a contract
clause; trading him breaks it (credibility −12, reputation) but **never blocks** the trade. Tags Not for sale /
Franchise player / Cornerstone broken by a trade cost `breakCost`. `locker.cpp`: trade request after 3 weeks Unhappy
with ego or ambition ≥ 12 → tag "For sale" automatically, leaders spread unrest; withdrawn when mood recovers.
`mood.cpp`: on `trade_acquire` clears shopped / valued / fit reasons and adds "traded from X". `mood.cpp`: a For sale
/ Listening tag adds "shopped". `culture.cpp`: trades bump team rivalries. Reputation "trades_veterans" at 30+.
**Missing:** a no-trade clause in `Contract`; old-room and new-room reactions; permission to seek a trade; agent
shopping a client; a player's view of the destination.
**Contradiction:** 09 5a treats no-trade as both a promise and a clause with a service rule; code has only the promise.

## 12. AI GM labels (the Cutthroat clash)

**Docs:** 05 S8 team identity "Cutthroat (cuts / trades without sentiment)" (earned, culture.json); AI GM label
"Cutthroat" when ruthless ≥ 15 (data/ai/philosophies.json, 03 B9 "labels emerge"); #24 issue 14 and Q7 ("rename to
Ruthless? Recommend yes", waits on #40); 00 backlog #24 and #40; #44 lists the label review "Cutthroat → Ruthless";
#10 §3 already writes "a typical Ruthless move"; 00-consistency-review row 39. #43 / #16: label public, scale words
learned through dealings.
**Code:** main still says "Cutthroat". **Branch AV6 (V42) already renamed the GM label to "Ruthless"**; team identity
"Cutthroat" stays. Labels on main: Gambler (aggressive 14 + trades picks 13), Moneyball (analytics 14, spender ≤ 7),
Old guard (analytics ≤ 6, ruthless ≤ 7), Patient builder (win-now ≤ 7, trades picks ≤ 7), All in (win-now 15, spender
13), Cutthroat (ruthless 15). No label for draft lean or positional values; several GMs may get none.
**Open:** whether #40 settles Q7 now (the branch assumes yes) and leaves the rest of the label review to #44; whether
"Ruthless" as a label collides with the two-ended scale word "Ruthless" (loyal ↔ ruthless) on the same card.

## 13. Screens in 09 (inventory and holes)

- **Section:** Transactions → Contracts (Cap table · Expiring and extensions · Tags and tenders) · Free agency ·
  Trades · Waivers and practice squad · Transaction log (09 Seg 1). Scouting → Pro (director's pro report, league
  players, Rumours, Upcoming free agents with each one's chance of reaching the market, assignments) (09 5g).
- **Deep tasks:** 5a negotiation, 5b trades, 5c deadline day, 5d UDFA scramble, 5e draft room (pick trades), 5f free
  agency. **Shared:** 6a player page Contract tab, quick card contract line; 6c team page cap and contracts; 6d shared
  table, shortlists, player alerts (released, trade block…), compare; 6e Why? (contract asks by factor sign, never
  dollars per factor); 6f Handbook rulebook "Cap and contracts" with Terms explained; 6g Delegate, Scenarios toggle.
- **Phases (09 Seg 4):** re-signings / tags / tenders stop; FA live screen; UDFA; cut-down bulk tool; hard stops at FA
  opening, deadline day, UDFA, cut-down (00 §15).
- **Holes:** no layout for the Contracts tabs (Expiring and extensions, Tags and tenders), the 5th-year option and
  tender decisions, restructure / June-1 designation actions, a multi-year cap planner (#54), comp-pick projections,
  holdout handling beyond a story card, the trade finder's results, the trade block screen, offer-sheet send / match
  flow, waiver claim UI (#12 covers the roster side), the Transaction log, and owner approval of big deals (06 O2).
- **No UI exists in code**; mgmt is headless. `franchise_export.cpp` exports transactions, trades with each side's
  valuation, the pro scout report and likelihood words for Unreal.

## 14. Research: what players love and hate (relevant to #40)

- **Loved / wanted:** ZenGM's "What would make this work?" + untouchables (genre §7, High value, low effort); trades as
  events with delays, rival bidders and a fogged rumour mill (MLB The Show 26); conditional picks and draft-day AI
  offers (FHM, Axis); a trade finder that shops a player to every team (13.3; but 2K's uses raw overall — a known
  complaint); trade news that explains AI–AI trades (13.10); FM Deadline Day hub (countdown, ticker, rumours);
  CFB-style staged FA commitment with rival battles and visit budgets; risk-of-leaving / re-sign probability (13.6,
  CFB 27, ZenGM); players who only open talks when willing and signal wanting out (FC 26); tracked promises with a
  GM-trust score (2K27); FM's promise conditions with visible progress; Madden 27 contract instruments (void years,
  no-trade clauses, custom structures, "willing to restructure" rumours) (13.5); market-clearing asks (ZenGM 13.1);
  permission to seek a trade / ask the agent about market interest (FM24, fm26 ranked 8).
- **Hated:** AI GMs that can't respect the cap (Madden CPU teams over the cap after ~2 seasons from repeated
  restructures; compounding salary multipliers — anchor asks to % of current cap, never compound); one-sided and
  quantity-for-quality trades (H6); need-blind trades; position-change and headline-overall exploits (H8);
  withdraw-and-re-offer reset (13.7, patched in Madden 27); opaque negotiation "runaround" and shifting DNA tags; Free
  Agent Frenzy that fizzles; FM26 transfers buried behind clicks; promise traps; mood inputs without clear windows
  (ZenGM: FA start changed trade willingness); dynasty snowball through FA prestige (H10: make role / playing time
  repel FAs from stacked depth charts).
- **Numbers to hit (trade-patterns.md):** player trades 40–70 a year (centre 55) in three bursts (offseason ~30 %,
  cut-down ~33 %, deadline ~32 %); 6–10 on deadline day; 50–65 % return only late or conditional picks; stars 2–5 a
  year; conditional picks in 15–25 % of trades; draft-weekend pick-only 25–40; all trades 75–110. Branch soak runs
  103–112 trades a year (watch).
- **FA prices (fa-contract-prices.md):** top players rarely reach FA (top-10 QB / WR / CB 0–5 %, Edge / DL / OL
  5–15 %, RB / LB / S 30–40 %); 78 % of FA deals are one year, 29 % at the minimum; top FA deals 3–4 years at 26–28,
  1–2 after 30, ~2× APY guaranteed at signing. Applied in MG24P (`market.json` top shares, age by group,
  `faYearsByAge`).

## 15. Summary of built vs missing

| Area | Built (main) | Branch adds | Missing |
|---|---|---|---|
| Cap model | Full pro model, top-51, rollover, June-1 split, restructure + void years, incentives, cash floor | floor blocks repeat; V36 fix; F72 | multi-year plan in decisions; AI June-1 use; priced restructure / cut / trade choice |
| Extensions | one-shot asks, AI re-sign / core / star retention | TalkState, agents, opening ask, ai_extend, room extensions | deal-part values (#45); true-overall gates removed |
| Tags / tenders | all amounts, tenders, offer sheets, June 1 tender, AI franchise tag | — | AI exclusive / transition; tag pricing vs market |
| Rookie deals | scale, PPE, option amount and AI decision | — | UI; option read on fog not truth |
| FA | window, verbals, daily bids, hidden bar, late market | pre-pass, moving ask, budgets | tampering, visits, hours, rich verbal fall-through, considering list |
| Trades | legality, additive value, counter, AI weekly, pro report | #9 valuation, answer_trade | finder, block, rumours, offers to user, no-trade clause |
| Comp picks | full formula | — | projections |
| UDFA | turn-based fill, fixed bonus | — | the 09 5d scramble and budget |
| Waivers / PS | daily waivers, claims, poaching, season protections | — | weekly protections, stash logic |
| Holdouts | camp hold-in / holdout, fines, end by cut-down | via ai_extend | ladder (#6), minicamp fines, forfeiture |
| Labels | Cutthroat | Ruthless | label review (#44) |
