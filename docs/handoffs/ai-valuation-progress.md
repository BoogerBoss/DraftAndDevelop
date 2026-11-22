# #9 AI valuation and #10 league moves and news — progress

Brief: `docs/handoffs/ai-valuation-moves-implementation.md` (design session, 2026-11-20). Branch `mgmt/ai-valuation`
from main 08029cc, first commit the cap check carried over from `mgmt/fog-scouting` (18536c8 → f5aae83). Sources: #9
(`09-ai-valuation.md`), #10 (`10-league-moves-news.md`), #11 §1 (the projection engine only), #24 / #25 / #36 as built.
Choices: `ai-valuation-inferences.md` (V1, V2…). A commit closes each milestone on this branch; nothing is pushed or
merged.

## Summary (2026-11-21, end of the run)
AV0–AV9 are built and committed on `mgmt/ai-valuation` (cap check + 10 milestone commits; nothing pushed or merged). One
projection engine; player value over the GM's horizon at his risk quantile; trades on the roster after the trade with the
star floor, pick piles, picks priced where they'll land and conditions at the team's own odds; a supply-and-demand
free-agent market with moving asks and AI budgets, and prices that follow the league's carryover (F72); negotiation
with memory; GMs as people; one weekly needs list for every channel with no volume caps; a reason, decider, lean and
line on every move; news on public profile; injury-report bending per #10; rumours; power rankings. Final 10 seasons:
157 checks, 0 FAIL, 33 watch, 0 violations; 261 tests pass. 20 seasons: 0 FAIL; week-1 cap use 87.6 % (watch; 91–96 % the first ten years, 86–90 % after; 82.3 % before F72, 89.1 % at AV5); trades 106.4 a year; the same AV watch items as 10 seasons. Review: `ai-valuation-review.md`.

**Tuning pass (2026-11-21, after Rob's answers):** see the Tuning row below and V57–V64. 10 seasons: 163 checks, 0 FAIL,
24 watch; 20 seasons: 0 FAIL, 24 watch, week-1 cap use 89.5 %.

## Status by milestone

| Milestone | What | Status |
|---|---|---|
| AV0 | Gap check | Done (below) |
| AV1 | Projection engine (#11 §1) | Done: `projection.h` (each team's own view, Y1–Y4: median and band at the position's public age curve, games expected, team control and the chance to keep him, cap hit), `project_depth` (the projected depth chart by season and group), cached per day; not read by decisions yet (AV2 on) |
| AV2 | Player value (#9 §1–3) | Done: `valuation.h` (horizon weights by effective lean, this season's worth, value over replacement, the contract per season, the chance to keep him, the risk quantile kept at 10th / 15th / 22nd); `player_trade_value` and `World::value` read it; `winNowPerPoint` and the future-pick win-now shift removed. 10 seasons: 0 FAIL, 24 watch, 0 violations; trades 86.8 a year (was 71.4), claims 315 (watch), cap use 92.6 %, 30+ 13.1 % |
| AV3 | Trades (#9 §4–6, §10) | Done: `evaluate_trade` values the roster after the trade against before (marginal team value over the horizon, starters / insurance / depth), roster-slot cost, the Day 3 pile discount, the star floor (two best assets ≥ 50 % of a top-3 % player), the body count; picks land where the original team projects after the trade (a bell of slots, regressed by seasons ahead) × the horizon factor; conditions at the team's own chance (5–95 %, listed kinds in steps); `answer_trade` for resends; deadline sellers by season worth. 10 seasons: 0 FAIL, 22 watch, 0 violations; trades 106.8 a year, claims 322 (watch), cap use 92.3 % |
| AV4 | Free-agent market (#9 §7), plus F72 (prices follow the money available) | Done: the pre-pass (M per position and tier, 0.8–1.2), the moving ask (−2 % / −1 % a day, +3 % per extra serious bidder to 1.25 ×; signs within 3 % at the day's end; the bar tables are gone), the AI's yearly budget (20 / 50 / 85 % of room by spend scale, value per dollar against needs, star appetite), F72 (market values on the cap × (1 + the league's mean carryover share), at most +30 %). 10 seasons: 0 FAIL, 25 watch, 0 violations; cap use 91.4 %, trades 91.8 a year, FA signings 860 a year. 20 seasons (carryover priced to +30 %): 0 FAIL; cap use 95 % falling to 84–86 % (mean 85.5; was 82.3 before F72); AV5 raises the ceiling to +60 % |
| AV5 | Negotiation (#9 §8) | Done: a minimal agent (40, style and a relationship per front office), the inflated opening ask, `TalkState` per player–team per league year (rounds by style ± relationship, the gap table, resends and step-downs as lowballs, withdraws, walk-away and cooling-off, back with a round less), meeting current terms signs, `our_valuation` band, AI and delegated talks through `ai_extend` (GM read noise, ≤ 20 % under), gmSkill ±2 %. Two older cap bugs fixed (V36). 10 seasons: 0 FAIL, 25 watch, 0 violations; cap use 92.8 %, trades 103.4 a year |
| AV6 | GMs as people (#9 §9) | Done: the philosophy on the GM (`gmPhilosophy`, migrated, a new GM brings his own), the analytics scale (production vs scouts' eye, steeper age curves, a flatter pick chart), GM skill (trades noise, negotiation, relationships start agents warmer or cooler), Cutthroat → Ruthless; difficulty has no setting yet (V41). 10 seasons: 0 FAIL, 26 watch, 0 violations; cap use 92.0 %, trades 112 a year (watch) |
| AV7 | Decision loop (#10 §1) | Done: `audit.h` (the weekly roster audit from the projected chart: holes now / next / later with reasons, short groups, injured starters, surplus, dead weight, the cap gap), every channel reads it (trade targets, FA targets, draft-board need, roster fills, claims), a filled need closes for 7 days, trades give way to a free agent nearly as good, no weekly volume caps (call chances 0.4 / 0.18). 10 seasons: 0 FAIL, 22 watch, 0 violations; player trades 48.4 a year, all trades 87.6, claims 296 (watch), cap use 92.3 % |
| AV8 | Reasons and news (#10 §2–7) | Done: `Transaction` reason / decider / lean / line from `data/ai/reasons.json` at log time; `news.h` public profile (contract, honours, starting role, draft round; never ratings); news tiers (headline 9+, feed 5+) and daily rollups; injury news as published; injury-report bending per #10 (one step ~10 %, two ~1 %, never Out healthy, stakes, ruthless, less after caught; caught only recorded); rumours from real activity with a likelihood word; weekly media power rankings; export columns. 10 seasons: 0 FAIL, 22 watch, 0 violations; player trades 54 a year, all trades 94.6, cap use 92.7 % |
| AV9 | Soaks | Done: 18 #9 / #10 checks (groups `ai`, `league`; `av_soak.cpp`); proposers respect their own star floor; deadline day busier (sellers shop up to 3); headlines from a news score of 5. 10 seasons: 157 checks, 0 FAIL, 33 watch, 0 violations; 20 seasons: see the summary |
| Tuning | Rob's answers to the review (2026-11-21) | Done (V57–V64): premium stars (top-12 QB / WR / CB / Edge / LT) re-signed, extended and tagged more readily; tags turned into long deals on the July deadline; Edge and LT tracked with a check per position; headlines from 5.5; hauls near half with a by-GM gap check; claimMargin 4; the roster filler respects filled needs; the double-fill and FA-spend checks fixed. 10 seasons: 163 checks, 0 FAIL, 24 watch, 0 violations; stars reaching FA 2.2 %, hauls 51 %, headlines 9.2, claims 235, double fills 4.9; 262 tests. 20 seasons: 0 FAIL, 24 watch, cap use 89.5 % |
| #42 fixes | Talks per the design (Rob 2026-11-21, mgmt-queue item 8) | Done (V65, V66): opening day's cooling-off 6 hours (`World::hour`, cooling-off in hours); a close offer earns an extra round (once per talk). Tests for both; 263 tests. 10 seasons identical to the tuning pass (the AI rarely meets either rule) |

## AV0: gap list (code on 08029cc + the cap check, against the sources)

**Projection (#11 §1).** None. Nothing projects a player past today. `risk_read` (knowledge.cpp) gives each team's
belief of overall and potential now, with spreads, read at its GM's quantile (cautious 10th · balanced 15th ·
aggressive 22nd, `policy.json` value.riskQuantile). Aging lives in `development.cpp` (peak, cliff, hidden). Contract
facts for team control exist (`Contract.years`, `kind` rookie, fifth-year option, `rookieExtensionAfterYears`, RFA /
ERFA by accrued seasons, tags). Depth charts exist for today only (`depth.cpp`). Gap: per player, role and season Y1–Y4,
a median and a band from the team's own view; growth from the potential band and development label; a decline
estimate; health; team control per season; a projected depth chart per team; a weekly cache.

**Player value (#9 §1–3).** Two value functions:
- `World::value` (world.cpp): believed overall at the quantile + headroom × (potential − overall) − age past a group
  age + scheme fit − cost per base-season $M × tightness + rookie keep. Used by FA, re-signing, waivers, cuts, the
  practice squad, depth decisions. No horizon, no replacement level, no team control.
- `player_trade_value` (trades.cpp): the convex curve 10 × 2.2^((eo − 60) ÷ 5) on the belief at the quantile plus 30 %
  of potential headroom (≤ 25); × position (market top share ÷ 0.09)^0.7; × age decline from 28 (win-now minds it
  less); × contract surplus ±60 %; × `role_scale` (today's depth, `need_gap`, scheme fit); × deadline seller discount;
  × (1 + 0.03 × (win_now − 10)) (`winNowPerPoint`); × tag ask.
Gap: Σ w_y × role_y × pos × (v(r_y) − v(rep)) over 4 seasons; the horizon table by effective lean (win-now ± 2 owner);
this season's worth (games left × (0.3 + 0.7 × playoff odds)) with the lost weight shared to Y2–Y4; the chance to keep
him after his deal; remove `winNowPerPoint` and the future-pick `winNowShift`. The quantile is built (fog work).
Position values stay (market top shares).

**Trades (#9 §4–6, §10).**
- `evaluate_trade` adds every asset's value and accepts at get ≥ give × (1.05 + caution). Two 70s can buy an 85.
  Gap: marginal team value (strength after − before, per season, snap shares, depth insurance), roster-slot cost, the
  Day 3 pick-pile discount, the star floor (two best assets ≥ 50 % of a top-3 % player), losing a starter priced in
  Y1 with only who it can get now, the body-count rule.
- `pick_trade_value` / `pick_value`: the market chart at the known slot, else the **middle of the round**; future
  discount (draft day vs player trades, −0.1 by win-now); its view of the class tier; × win-now; × trades_picks. Gap:
  the slot spread from the original team's strength after the trade (regressed toward .500), the chart averaged over
  the spread, the horizon factor replacing both win-now terms.
- Conditional picks: `set_pick_condition` / `resolve_pick_conditions` (snap_share, games_started, playoffs,
  re_signed, pro_bowl, a round shift). Valuation ignores conditions. Gap: P × value(met) + (1 − P) × value(not), P from
  its own view, clamped 5–95 %, fixed steps.
- Resends: no memory of proposals. Gap: same answer for 7 days; a third identical offer annoys the GM.
- `deadline_deals` picks sellers by win share ≤ a line (or rebuild GMs under .500); a seller discount for veterans.
  Gap: sellers and buyers from season worth; the discount only for players whose value is mostly Y1.
- Volume caps: `maxPerWeek`, `deadlineDayMax`, `depth.maxPerWeek`, `capDump.maxPerWeek`, call chances by aggressive.
  #10 says no volume cap (AV7).

**Free agency (#9 §7).** `free_agency.cpp`: asks as a cap share by position (never compounded), the fading veteran
anchor; an offer's pull = offer ÷ ask; he signs when the pull clears a **hidden daily bar** (1.04 → 0.80 over 40 days;
late-market bars 0.9 / 0.75 / 0.6); AI offers = market × (0.88 + 0.012 × fa_spender) + a room boost, raised 3 % a day
when contested up to 1.18; targets from `need_gap` and `worst_starter`. No market pre-pass, no budget. Gap: M =
clamp((demand ÷ supply)^0.25, 0.8, 1.2) per position and tier; the moving ask (−2 % a day with no serious offer, −1 %
with serious offers below, +3 % a round per extra serious bidder up to 1.25 ×); sign at day end with the best offer
within ~3 %; late with no other bidder, on the spot; the yearly FA budget (~20 / 50 / 85 % of room by spends ↔
thrifty), spent by value per dollar against needs; star appetite from aggressive and win-now. Plus F72 (fog work):
`market_apy` prices against the base cap, so league-wide carryover can only grow (20 seasons drift to 82 %).

**Negotiation (#9 §8).** `negotiation.cpp` `evaluate_offer` is one-shot (accept within his flexibility); `player_ask`
is his price (preferences, reputation, a GM `gmSkill` term on the negotiation rating); a `hard_ball` reputation event
below 85 %; cooling-off only after a signing. Gap: the inflated opening ask by agent style plus leverage; "Our
valuation" band; `TalkState` per player–team per league year (rounds by agent style ± relationship, the gap table,
resends as lowballs, withdraws, cooling-off lengths, return with base − 1); own players meeting current terms sign; the
GM rating's price effect (3–5 %); delegated GM never > 20 % under the believed ask. Agents: check what exists (style,
relationship) in AV5.

**GMs as people (#9 §9).** `Philosophy` (7 scales incl. draft_lean + positional values) lives on `TeamFile`, not the
GM. The GM staff record has the business ratings (negotiation, cap_management, trades, relationships, organisation)
and scouting ratings. `analytics` is stored and read nowhere. `trades` rating read nowhere; `negotiation` read by
`player_ask`'s `gmSkill`. Gap: philosophy on the GM's staff record (migration), the analytics meaning, trades-skill
noise, difficulty shifting AI GM and scout ratings.

**Decision loop (#10 §1).** `franchise.cpp` `advance_day_checked` runs the cadence already (daily roster, waivers, FA,
holdouts, cap compliance; trade days; phase events). Needs are three separate counts: `need_gap` (trades.cpp,
free_agency.cpp: roster shape minus players ≤ 31), `need_bonus` (draft.cpp), `neediest_group` (franchise.cpp). No
shared needs list, no "filled" memory, so a need can be filled twice. Gap: the weekly roster audit from AV1 (holes
now / next / later, cap trouble, surplus, dead weight); every open channel valued with #9, best wins; no volume caps;
deadline buyers and sellers from season worth.

**Reasons and news (#10 §2–7).** `Transaction {day, team, kind, playerId, detail, otherTeamId}`, no reason.
`story.cpp` `news_scan` filters by **true overall** (`story.json` news.kinds), so a headline leaks hidden ratings;
the big-trade press conference also reads true overall. Published injury reports exist (`InjuryReportWeek`), no
bending. No rumours, no power rankings, no tiers or rollups. Export writes transactions and news without reasons.
Gap: `reason`, `decider`, `lean`, `line` with `data/ai/reasons.json`; news on public profile (public letter,
contract share, honours, starter status) with headline / feed / log tiers and rollups; injury bending (~1 in 10 one
step, ~1 in 100 two, never Out listed healthy) and caught events; rumours from real activity with a likelihood word;
media power rankings; export and save migration.

**Soak.** `franchise_soak.cpp` already checks trades a season (85–110 "all trades"), fog trades, claims, the
aggressive-fifth misses, deadline volume, FA signings near the minimum, star FA reach, cap use. Gap: every #9 and #10
check (AV9).

**Out of scope (brief §1):** #11's Plan view, pencil marks and flags; #40's restructure maths, June-1 timing and tag
engine beyond today's code; #44 labels; #45 contract structure and bets; #53 the relationship cost of being caught.

## Plan
AV1 adds `projection.h/.cpp` (per team, player, season: median, band, role, control; weekly cache keyed on the
World serial and the week). AV2 adds `valuation.h/.cpp` (horizon weights, season worth, replacement level, value) and
routes `player_trade_value` and `World::value` through it. AV3 rewrites `evaluate_trade` and `pick_trade_value`. AV4
reworks `free_agency.cpp` (pre-pass, moving ask, budget) and prices the market against base cap + mean carryover. AV5
adds `TalkState`. AV6 moves `Philosophy` onto the GM. AV7 adds `ai_roster_audit` and routes the channels through it.
AV8 adds the reasons, the news rewrite, injury bending, rumours, power rankings. AV9 soaks and tunes.
