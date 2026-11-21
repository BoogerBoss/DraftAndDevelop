# #44 GM football philosophy — what exists today (notes)

_Fact brief for the #44 proposal, 2026-11-21. Read-only survey. Code on `main` and on the unmerged branch
`mgmt/ai-valuation` (tip cad775e; worktree topics-1-2 has uncommitted tuning in negotiation/FA/soak files, none in
philosophy code). Line refs are the **branch** unless marked `main:`. Code paths under `mgmt/src`. Not a design._

## 0. Scope (00-systems.md:858–862)
Positional values that move **pay and trades**, not only the board (today ±2 board points); preferred schemes (coach
hires, valuing scheme fit); draft method (BPA vs need, traits vs production, age, character tolerance, small schools);
roster building (trenches first, speed over size); **label review** (Gambler, Moneyball, Old guard, Patient builder,
All in, Cutthroat → Ruthless). Rob 2026-11-20: **no new win-now "dynasty" lean**; also 09-ai-valuation.md:486.
Order: group 6b after #40 and #42 (00-implementation-order.md:19). #62 trade-logic pass comes after #44 is built and
lists "GM philosophy and personality in offers (#44)" (00:956–962).

## 1. What a GM is in code
**The person** = a `Staff` with role "General manager" (include/footballmgmt/staff.h:63–84): 24 ratings 1–20, 9
personality traits, `mind`, `schemes` knowledge, potential, ages. Role map (data/staff/staff.json:25): primary = all 5
business (negotiation, cap_management, trades, relationships, organisation) + all 5 scouting. **No code reads a GM's
personality traits or scheme knowledge** for front-office decisions (searched draft/trades/FA/negotiation/valuation).

**GM ratings that act (AV5/AV6; inferences V40):**
| Rating | Effect | Ref |
|---|---|---|
| negotiation | ask multiplier −0.02 per (rating−10)/10 ("gm" reason); rounds/concession per rating | negotiation.cpp:141–144, 665, 731, 771; negotiation.json:23 `gmSkill` |
| cap_management | core-extension chance ×(1+0.02/pt) | negotiation.cpp:468–469 |
| trades | judgement noise on value received ±8 % at 1, 0 at 20 | trades.cpp:400–411; valuation.json:94 |
| relationships | agents start a step warmer ≥16 / cooler ≤4 | negotiation.cpp:620; negotiation.json:95 |
| scouting 5 | not read for the GM; the team's scouts/director set the fog | — |

**The philosophy** = `struct Philosophy` (include/footballmgmt/draft_types.h:97–103): `scale` map (1–20, default 10),
`positionalValue` map (group → board points), `labels` vector. Data: data/ai/philosophies.json.
- **Seven scales** (philosophies.json:6–15): win_now (Rebuild↔Win now), analytics (Old school↔Analytics), ruthless
  (Loyal↔Ruthless), aggressive (Cautious↔Aggressive), trades_picks (Builds through the draft↔Trades picks away),
  fa_spender (Thrifty↔Spends in FA), draft_lean (Trades down↔Trades up; MG24M, code-added, ratified #9 Q1).
- **Positional values** (8th dimension): per group N(0, 0.8) clamped ±2.0, rounded 0.1 (philosophies.json:20–21;
  draft.cpp:708). No per-role GM shift (the per-role shift is league-wide, positions.json `roleDraftShift`).
- **Generation:** each scale round(N(10.5, 4.5)) clamped 1–20, independent; no correlation between scales, no tie to
  personality or ratings (draft.cpp:702–719 `roll_philosophy`; 721–741 `generate_philosophies`, seeded per team).
- **Where it lives:** main = on the team (`main:` world.h:400, rerolled on firing `main:` owner.cpp:697). Branch AV6 =
  on the person: `World::gmPhilosophy` staff id → Philosophy (world.h:532–534); team copy synced
  (draft.cpp:744–765 `gm_of`, `migrate_gm_philosophies`, `sync_team_philosophy`). A fired GM keeps his, a new GM rolls
  fresh (owner.cpp:693–698). GMs never move clubs yet (V38: "takes it with him" ready but unused).
- **The user's club** also gets a rolled philosophy (generate loops all teams); nothing marks it as yours.

**Where each scale acts (branch, with numbers):**
| Scale | Behaviour | Ref |
|---|---|---|
| win_now | horizon weights Y1–Y4 table (20: .60/.25/.10/.05 … 1: .10/.30/.32/.28), owner horizon ±2 pts | valuation.cpp:97–105, 148–163; valuation.json:41–43 |
| win_now | draft need bonus × win_now/10 (see §4) | draft.cpp:107–112 |
| win_now | pick horizon factor 0.75–1.2 (replaces main's `winNowShift` on future picks, `main:` draft.cpp:195) | valuation.cpp:328; valuation.json:65; draft.cpp:195 |
| win_now | roster-cost tolerance −0.03/pt; culture tone ≥15 "championship or bust" | world.cpp:240; policy.json:26; culture.cpp:147–148 |
| win_now + aggressive | FA star appetite 0.5×(mean−10)/10; deadline buyer order | free_agency.cpp:116; trades.cpp:654 |
| analytics | production moves view (0.5+0.5×lean)×3 pts; age decline ×(1+0.3×lean); flatter pick chart up to 30 % | projection.cpp:72–83; trades.cpp:217–222; valuation.json:66–71 |
| ruthless | re-sign age limit 31+(10−r)/4; price limit +0.01/pt loyal; core-extension chance −0.04/pt; >15 no non-star extensions | negotiation.cpp:434, 447, 469, 508; likelihood.cpp:59 |
| ruthless | overpaid-cost +0.04/pt; injury-report bend +3 %/pt | world.cpp:240; health.cpp:393 |
| aggressive | risk quantile 0.10 / 0.15 / 0.22 (cautious/balanced/aggressive) | knowledge.cpp:322–328; policy.json:16 |
| aggressive | trade call chance 0.4×a/10; deadline chance ×a/10; draft-day trade chance | trades.cpp:684, 778; draft.cpp:475, 492 |
| trades_picks | pick value ×(1−0.025/pt); Day-3 pile discount softened 0.03/pt | trades.cpp:225, 237, 380; trades.json:42 |
| fa_spender | yearly FA budget 20/50/85 % of room (1/10/20); offer share 0.88+0.012/pt; market demand weight | free_agency.cpp:107, 269, 293; free_agency.json:53, 62 |
| draft_lean | trade-down shopping ×(21−d)/10; trade-up calls ×d/10 | draft.cpp:473, 492 |
| positional | draft board ±2 pts; value/pos factor ±0.03/pt (±6 %) | draft.cpp:136; valuation.cpp:205, 293; valuation.json:54 |

## 2. The GM labels
Data rule (philosophies.json:23–30; derived in draft.cpp:709–717, all conditions must hold, labels can stack):
| Label | Condition | Est. share of GMs* | Conflicts |
|---|---|---|---|
| Gambler | aggressive ≥14 & trades_picks ≥13 | ~6 % | excludes Patient builder |
| Moneyball | analytics ≥14 & fa_spender ≤7 | ~6 % | "thrifty" baked in; excludes All in |
| Old guard | analytics ≤6 & ruthless ≤7 | ~5 % | excludes Ruthless |
| Patient builder | win_now ≤7 & trades_picks ≤7 | ~6 % | |
| All in | win_now ≥15 & fa_spender ≥13 | ~6 % | is a win-now label (Rob: no new dynasty lean) |
| Ruthless (was Cutthroat) | ruthless ≥15 | ~19 % | same word as the scale end "Ruthless" |
\*Estimate from N(10.5, 4.5) independence; roughly 60 % of GMs get no label → "Balanced" (`philosophy_summary`,
draft.cpp:767–771).
- **Labels do nothing.** No code reads `labels`; behaviour comes only from scales. Read only by the dev export
  (franchise_export.cpp:286–290) and `philosophy_summary` (no caller).
- **No label uses draft_lean or positional values.** B9 named four (03:163); All in and Cutthroat were code inventions
  (MG19, handoffs/topics-3-6-inferences.md:50).
- **Rename done on branch:** "Cutthroat" → "Ruthless" (philosophies.json:29; inferences V42); team identity
  "Cutthroat" stays (data/locker/culture.json:46; culture.cpp:287, counts released 28+/70+ vets). Decided in #24 Q7
  (24-wording-standard.md:74, 342), #10 (10-league-moves-news.md:164), #40 A11 (40-trades-contracts-fa.md:168–170).
- **News leans use scale-end words, not labels:** reasons.json:37–52 (Ruthless, Loyal, Aggressive, Spends in free
  agency, Trades up; trigger at ≥15 or ≤5). #10 promised "the Patient builder holds his picks" — no such entry.
- **Shown to the user:** no UI yet (mgmt headless). Design: two-ended words + emergent label (00 §13:580–583; 24:248
  "Bipolar words + emergent label", fogged); trade screen "their GM: name and philosophy tag" (09-ui-flow.md:395);
  #43/#16: label public, scale words learned through dealings (00:853–856).

## 3. Positional value today
- **League board shift** (data/players/positions.json `draftValueShift`): QB +3, RB −2, FB −8, WR 0, TE −1, OL 0, DL 0,
  Edge +1, LB −1, CB 0, S −1, ST −14; plus `roleDraftShift` (e.g. LT +2, slot WR −2, nickel −2). Board value =
  0.6×ovr + 0.4×pot + shift + role adj (player.cpp:536–560).
- **AI pick score** = board value + **GM pos shift (±2)** + need + scarcity (draft.cpp:131–137; same on main).
- **Pay and trades (#9 `pos`):** position factor = (market top share / 0.09)^0.7 (trades.json:7–8; topShare from
  contract data, contract_data.cpp:149) × value over replacement (09-ai-valuation.md:108–116, Q13). **Branch adds the
  GM lean:** ×max(0.5, 1+0.03×pos) — ±6 % at ±2 (valuation.cpp:205, 293). Main: GM lean is board-only.
- So pay: FA targeting ranks by player_value per $M (free_agency.cpp:125) so the lean shifts **who** a GM chases;
  the **price** (market_apy, asks, negotiation limit negotiation.cpp:447) has no GM positional term.
- **#34 position values pending:** data/players/position-values.json stays pending (handoffs/sim-34-review.md:54,
  130); management keeps market weights until then (mgmt-queue.md:13: read it into `pos` and market weights).
- One number (positionalValue) does two jobs with different units: board points and ×3 % value per point.

## 4. Draft logic today
- **BPA vs need:** need_bonus = need_level (AV7 audit, this + later seasons) × 2.5 × win_now/10
  (draft.cpp:107–112; draft.json needPerStarter). So win-now GMs draft for need, rebuilders take BPA. No separate
  "draft method" scale.
- **Scarcity:** thin group in the team's top-64 lifts its prospects up to +2.4 / −1.5 pts (draft.cpp:116–129).
- **Traits vs production / size vs speed / small schools / character:** exist only as **scout and director hidden
  biases** (1–2 each, staff.json:67; fog.json:44 types: size, speed, production, technique, small schools, avoids
  character risks, favours a position), moving his estimate ±2 ovr / ±3 pot (fog.cpp:259–278, 309; fog.json:43).
  Not on the GM; the user's own scouts carry them too.
- **Analytics on draft:** only the flatter pick chart (trades.cpp:217–222); #14 proposes model-report weight on boards
  (0 / 10 / 25 % by scale; 14-analytics-department.md:193–199), not built.
- **Age:** no age term on the board (only ovr/pot); age matters in pro valuation (curves, analytics steepness).
- **Character tolerance:** no GM term; only the scout bias and #2 §6 personality on declare/likelihood (draft.cpp:336).
- **Draft-day trades:** draft_lean + aggressive (draft.cpp:466–492); QB premium up to 40 %.

## 5. Schemes
- Team holds `offScheme`, `defScheme`, `coverage`, `defFamily` (world.h:418). Set **once at league setup** by
  `assign_schemes` (franchise.cpp:362; schemes.cpp:197–216): random pick seeded by the OC/DC staff id ("coordinators
  bring their schemes"). **No GM scheme preference; no AI coach hiring at all** — `fire_gm` regenerates a random HC
  50 % of the time (owner.cpp:688–697), coordinators never change, schemes never re-picked.
- **Scheme fit is already valued:** projection role overall += fitWeight × (scheme_fit − ovr) (projection.cpp:69);
  trade role scale ×(1+0.02/pt fit) (trades.cpp:64; trades.json:17); player's negotiation preference `scheme_fit`
  (negotiation.cpp:66); FA same-scheme check (free_agency.cpp:511). Same for every GM (no GM weight).
- Staff `schemes` knowledge exists (staff.h:80, #3) — usable for "hires coaches who know his scheme".

## 6. What the docs decided, and gaps
**Decided:**
- 03 B9 (03:160–163): scales + positional values ("run-first GM rates RBs 0 or −1 instead of −2"; Rob 2026-11-17),
  labels emerge (four named), "Topic 2 personality and ratings on top". 03 #39 (03:86): AI GMs are people with a
  philosophy; need/fit drafting.
- 00 §13 (00:580–583): eight dimensions, two-ended words + label, philosophy moves with the GM; "Fuller design: #44, #52".
- #9 §9 (09-ai-valuation.md:337–356): table of what each scale does; GM skill = business ratings; philosophy on the
  person; difficulty shifts ratings only (Q10). Q1–Q3, Q11 settled. "no new leans or 'Dynasty' label" (486).
- #10 (10-league-moves-news.md:84–95): philosophy shifts which channel fills a need (win-now trade sooner, ruthless
  cuts earlier, loyal restructures, draft vs trades picks for future holes); lean phrases in news (164).
- #40 A11 (40-trades-contracts-fa.md:168–170): Ruthless replaces Cutthroat; "The rest of the label review is #44."

**What neighbours expect of #44:**
- **#16 / #43** (00:751–753, 853–856; proposals/16-your-career.md:81, 286–287): AI GMs persistent, hired from a pool
  "by the §4 formula", philosophies travel; how much you know of another GM's philosophy (label public, scale words
  through dealings). #16 still says "7-scale" (16:29) and "stored on the team" (16:45) — stale vs AV6.
- **#14 (with #52)** (00:742–744; 14-analytics-department.md:174–199): one definition of the analytics scale —
  department size, game-day lean −0.2…+0.3, board model weight, **coach hiring openness** (old school prefers low
  openness). #9 Q11 parked the merge there. #44 must not redefine analytics; it can reference it.
- **#24** (24-wording-standard.md:104, 151, 248): philosophy shown as two-ended words (Very A → Very B, Balanced) +
  emergent label, fogged for other clubs. Label words must not clash with ladders or identities.
- **#51** (00:912–917): difficulty touches AI GM/scout **skill distributions**, never philosophy.
- **#62** (00:956–962): trade pass after #44; GM philosophy and personality in offers.

**Your own GM / delegation:**
- You are President of Football Operations with a GM below you (16-your-career.md:78–83; 02-people.md:439 "your number
  two: runs whatever you delegate … handles cap management").
- Delegation = owner + mode + **policies** ("never trade first-round picks", "nobody over 30 on long deals")
  (08-interface-and-tools.md:89); #9 "AI teams": delegated GM uses the same valuation with your policies on top.
- Code: the delegated GM negotiates by AI rules (negotiation.cpp:763); your club's rolled philosophy feeds every
  team-keyed read. **Undecided:** whether your GM's philosophy applies when you delegate, whether your policies replace
  it, whether you see your own GM's scales exactly (#24: own staff exact).

**Gaps / conflicts:**
1. Labels are decorative; ~60 % "Balanced"; "Ruthless" label = scale word; no label for draft_lean, positional or a
   draft method; "All in" is a win-now label (check against Rob's no-dynasty rule).
2. Positional lean: one ±2 number, independent per group, no themes (run-first, trenches first, pass-rush); doesn't
   move price paid; no per-role GM shift.
3. Draft method lives on scouts' hidden biases, not the GM; no age, character or small-school GM tolerance.
4. No scheme preference, no AI coach/coordinator hiring, schemes fixed from setup; scheme fit weighted the same for all.
5. Philosophy rolled independent of the person (personality, age, career, mentor); scales uncorrelated.
6. Owner hiring a GM by philosophy fit: #16 §4 formula; code hires random (owner.cpp:690–693).
7. Doc drift: 03 B9 "seven scales" incl. positional; #16 "7-scale, on the team"; #14 line 30 "no code" for
   analytics (now AV6 built).

## 7. Repo research notes
- docs/research/trade-patterns.md:204–224: GM draft-weekend leans (Snead 25 down / 15 up, Loomis 20 up / 0 down,
  Veach 15 up); what makes a GM active: win-now mandate, cap flexibility, "picks are currency" vs draft-and-develop,
  extra picks, tenure. (Basis of draft_lean.)
- docs/research/position-tiers.md:16–20, 84–90, 114: positional value is QB-heavy, RB-light (WAR: QB, then CB/S, RB
  near the bottom); stars and pay are separate questions; premium pay from #9 value over replacement, not more stars.
- docs/research/fa-contract-prices.md:21: market top shares about right; premium-position stars rarely reach FA.
- docs/research/genre-systems-review.md:349–352 (13.10): trade news makes AI GM personalities readable.
- docs/research/football-philosophy/ (00–14): offence/defence scheme research — usable for scheme preferences; no GM
  archetype material. No repo research on GM archetypes, BPA vs need, character tolerance or small schools.
