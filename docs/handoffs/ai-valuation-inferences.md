# #9 AI valuation and #10 league moves and news — inferences

Choices made without stopping for questions (brief §1: question, choice, why, design reference, data or code). Rob:
the most important ones are gathered at the top of `ai-valuation-review.md` when the run ends.

## AV0

**V1. Branch base.** Main had moved past the fog merge (2173203) to 08029cc by the time the cap check was committed;
the brief says branch from main once it has the merge. Choice: branch from 08029cc and cherry-pick the cap check
(f5aae83) as the first commit, as the management session relayed. Code: git.

**V2. The fog work's quantile stays.** #9 §3 lists 30th / 40th / 50th; the fog work tuned 10th / 15th / 22nd to keep
claims near ~230 and trades near ~90. The brief says keep them unless the new model needs a retune. Choice: keep them
in AV2 and retune only if the soak says so. Data: `data/roster/policy.json` value.riskQuantile.

## AV1

**V3. Which ages the projection reads.** #11 §1: decline "from his age, his position's defaults and the development
label"; the cliff stays hidden. Choice: the position's public base ages (positions.json `areaAges`, weighted physical
0.5 · technical 0.3 · mental 0.2, and the middle of its `cliff` range), never the player's own dials. Growth closes
35 % of the gap to the believed potential a season before the peak, 12 % during it; decline 2.5 a season after the
peak (× the position's decline multiplier), 4 more from the cliff. The development label and scout-note curve hints
aren't read yet: the potential band already carries the scouts' growth read, and no stored label exists. Data:
`ai/valuation.json` projection.

**V4. Health in the projection.** #11 §1: "serious injuries and medical notes lower the projection and widen it".
Choice: Y1's available share = 1 − the middle of the recovery range the team sees ÷ the weeks left; an open re-injury
window adds 1.5 to the band. Injury history and medical notes beyond that wait for #33's medical view. Data:
`reinjuryWiden`.

**V5. The chance to keep a player after his deal.** #9 §2: by team control (rookie deal, option, RFA high; a UFA by
his risk of leaving). Choice: option 0.9, ERFA 0.97, RFA 0.85; a UFA on his own team = 1 − the team's own
risk-of-leaving read (likelihood.h); on another team 0.45; each later UFA season × 0.7. Data: `projection.keep`.

**V6. Cached per day, not per week.** #9's build notes say refreshed weekly. A weekly cache would make a saved and
reloaded game decide differently mid-week from one that ran on. Choice: per day, refreshed sooner when he moves, signs
or gets hurt. Code: `projection.cpp`.

**V7. The role overall.** #9 §1: valued at the role he'd fill on this team. Choice: the team's belief of his overall
plus his scheme fit there (the same fit World::value uses). Role overalls per slot come with #12's packages later.

## AV2

**V8. One valuation for roster decisions too.** #9 principle 8: one valuation for everyone. `World::value` (cuts, FA
fills, claims, the practice squad, depth) now reads the player over the GM's horizon from the team's own projection at
its risk quantile; a season the team doesn't expect to have him counts at the position's replacement level, and a free
agent is read as a one-year signing he may re-sign after (Y2 0.45, then × 0.7). Without the replacement fill, a
veteran on a one-year deal escaped his decline entirely (claims went 185 → 444 in two seasons). Code: `valuation.cpp`
`horizon_overall`, `world.cpp`.

**V9. A narrower future band, even growth to the peak, decline from the body's peak.** With #11's ±2 a season read
at the fog work's 15th percentile, a young player's Y4 lost ~6 points and veterans were kept (players 30+ went 17.6 →
23 %). Choices: the band widens 1.0 a season (not 2); a young player closes the gap to his believed potential evenly
by the peak's start; decline starts at the areas' peak ends weighted physical 0.8 · technical 0.2. Data:
`projection.bandPerYear`, `growthShare`, `endWeights`.

**V10. A share of the old age charge stays in the roster value.** Even so, the horizon read kept too many veterans
in two-season runs (30+ 22.7 % against 14–19; with the whole old charge 13.5 %), and half of it ran young over ten
seasons (11.0 %). Choice: World::value keeps 0.3 of policy.json's agePenalty (1.5 a year past the group's age) on top
of the projection: the staff's caution about age the projection doesn't see yet. Ten seasons: 30+ 13.1 % (AV1 13.2).
Retune or drop when the projection reads development labels. Data: `value.worldAgePenalty`.

**V11. Claim margin 2 → 3.** Claims were 282–339 a season in two-season runs with the new read; 3 brought them to
~247 over two seasons, but ten seasons still run 315 (watch). Left for AV7's needs list and AV9. Data: `policy.json`
claimMargin.

**V12. Replacement level.** #9 §2: the best of its own backups, the free-agent pool and a late-round rookie. Choice:
one league level per group, the overall of the league's rostered player at rank 1.5 × starters × teams (a cheap
starter-to-backup level; deep groups such as RB sit higher), cached per day. Per-team replacement (its own backups)
is what AV3's marginal team value adds. Data: `value.replacementRank`.

**V13. Season worth as written.** Y1 × (games left + expected playoff games) ÷ a full season × (0.3 + 0.7 × odds).
In preseason an average team's Y1 is worth about 0.68 of the table, a strong one about 0.9, a weak one about 0.45:
every GM leans a little toward the future in the offseason. Odds are the team's own: its record plus the games left at
a logistic of its strength (its own read of its starters) against the league's, against a playoff line of 56 % of a
full season's wins. Data: `value.outlook`.

**V14. Win-now multipliers removed in AV2.** `winNowPerPoint` (players and picks) and draft.json's future-pick
`winNowShift` are gone; AV3's pick horizon factor prices the lean on picks once. Between the two commits picks carry
no lean.

**V15. Role per season from the projected depth chart only.** The old starter-at-a-need tiers (1.25, 1.35 from
`need_gap`) are dropped from player value: need belongs to AV3's marginal team value and AV7's needs list. Data:
trades.json `roleScale` starter / firstBackup / backup.

## AV3

**V16. The roster value behind marginal trade value.** #9 §4: team strength from each starting slot's v(r) × its
snap share, plus depth insurance for the first backup. Choice: per season and group, the players sorted by
contribution (keep × games × (v(r) − v(rep)) × position × the contract's factor); the best `starters` count in full,
the next `starters` × 0.15 (insurance), the rest × 0.02; a starter below replacement counts negative, a weak backup
costs nothing. Groups, not package slots: #12's per-slot snap shares can replace the group order later. Data:
`value.roster`.

**V17. Losing a starter in season.** #9 §10.4: for Y1 the replacement is only who the team can get now. Choice: Y1's
roster value counts only the players it holds; a starting slot with nobody left plays someone 5 points under the
replacement level (`nowGap`), and the body-count rule (V20) counts the practice squad and free agents. Later seasons
fill an empty slot at replacement (value 0).

**V18. Roster slots.** Each extra body in beyond the bodies out costs, in season, the marginal value of the weakest
player (by World::value) it would cut; in the 90-man offseason a flat 0.5. Data: `trades.slotCostOffseason`.

**V19. The Day 3 pile order.** #9 §4.3 lists × 0.9, × 0.8, then × 0.7 "least valuable first". Choice: the extras are
ranked by value and the least valuable take the steepest cut (the best extra pick × 0.9). A pick-trading GM's
discount is softened 3 % a point above 10 (sharpened below). Data: `trades.pileDiscount`, `pileTradesPicksPerPoint`.

**V20. The star floor and the body count.** Star = top 3 % of rostered players at his group in the team's own
belief; his value is the owner's asking value (tags included); the package's two best assets are the incoming picks
and each incoming player's marginal value to the roster without the star. Body count: healthy rostered players at the
group plus the practice squad, plus free agents within 8 of the replacement level, must reach policy.json's
`minimumByGroup`. Data: `trades.starTopShare`, `starFloor`, `bodyGap`.

**V21. Where an unset pick lands.** The original team's chance of winning a game from the team's read of that roster
after the trade (the same logistic as season worth); this season's pick uses the record so far plus the games left;
later seasons regress toward .500 (0.6 / 0.3 / 0.15 by seasons ahead). The chart is averaged over a bell of slots
(± spread = two sd; ±6 next season, ±8 later; this season ±6 × the share left + 1). A bell rather than a flat window
because with few teams a flat window covers the whole round and stops responding. Data: `trades.pickSlots`.

**V22. Condition chances.** Snap share and games started: whether he projects to start for the team that will hold
him (0.85 × games available) or back up (0.3), against the threshold on a logistic; playoffs: that team's odds; re-signed:
the projection's keep chance; Pro Bowl: top 3 % at his group 0.5, top 8 % 0.2, else 0.03. All clamped 5–95 %. A
condition is one round in either direction; snap share in 10 % steps; games started in 2s. Data: `trades.conditions`.

**V23. Resends apply to your proposals.** `answer_trade` keeps the answer for 7 days; the third identical proposal
records a hard-ball reputation event and the GM takes no calls from that team for 3 days. AI GMs never resend (their
offers come from the loop), so they call `evaluate_trade` directly. The relationship hit itself is #42 / #5.

**V24. Deadline sellers and buyers.** Sellers: season worth ≤ 0.25, whatever the GM's lean (a 2–9 team is ~0.15);
buyers: playoff odds ≥ 0.5. The weekly caps (`maxPerWeek`, deadline-day max) stay until AV7 replaces them with the
loop. Data: trades.json `deadline.sellerWorth`, `buyerOdds`.

## AV4

**V25. F72: prices follow the money available.** Market values (`market_apy`) price against the cap × (1 + the league's
mean carryover as a share of the cap), at most + 30 %, from the latest season whose carryover is set. With prices tied
to the base cap alone, league-wide carryover could only grow (20 seasons drifted to 82 %). The factor is self-limiting:
more carryover raises prices, which spends it down. Data: `free_agency.json market.carryPriced` 1.0, `carryMax` 0.3.

**V26. The market's tiers.** #9 §7.1: per position and tier (star / starter / depth). Choice: tiers by overall (star
80+, starter 70+, depth below), the same market fact the cap-share prices already read; OL split into OT and IOL as the
market table does. The public letter (#24) could replace overall here later. Data: `market.starFrom`, `starterFrom`.

**V27. Demand in the pre-pass.** A team counts toward a position and tier when its projected chart for the coming
season (AV1, players it expects to hold) has fewer than the position's starters at that tier (twice that for depth),
it can afford the tier (room ≥ 5 % / 2 % / 0.6 % of the cap), up to 2 a team, weighted by its spend scale ÷ 10. M =
clamp((demand ÷ supply)^0.25, 0.8, 1.2); a tier with free agents but no demand opens at the bottom. Data: `market`.

**V28. How an ask moves.** Against his reference ask (market × M × his factor, before any one team's pull), an offer
is serious at ≥ 90 %. Each day: no serious offer −2 %, one −1 % (your own serious bid slows the fall), more than one
+3 % per extra bidder up to 1.25 × the opening. Asks keep falling through the late market (to week 8); the minimum
salary is the floor. Data: `ask`.

**V29. When he signs.** At the end of each day the best offer whose pull (offer ÷ his ask to that team, with the
team's reputation and preferences) is within 3 % of 1 signs: the same rule in the late market, replacing the bar
table, the late bars (0.9 / 0.75 / 0.6) and the veterans' hold-out bar. #9's "late with no other bidder he can sign on
the spot" is how the late market's one-team offers already work. The negotiating window's verbal bar (1.02) stays.
Data: `ask.acceptWithin`.

**V30. The AI's free-agency budget.** Set at the window: a share of next season's room (the cap plus carryover less
what it has committed) by the spend scale (1 → 20 %, 10 → 50 %, 20 → 85 %), ± 15 % by year (seeded); signed APYs
plus open offers stay inside it. Targets rank by value per dollar (#9 player value ÷ market APY in $M) × need (+0.5 a
player short, +0.5 when he'd start), × (1 + 0.5 × the aggressive / win-now lean) for stars. Offers start from the
market × M. Data: `budget`.

## AV5

**V31. A minimal agent.** No agents existed in the code. Choice: each player has one of 40 agents (fixed by a hash of
his id); an agent's style is quick closer 25 % · fair 50 % · tough 25 %; each agent has a relationship with each front
office from −2 to +2 (#24's attitude ladder: Very low … Very high), neutral to start, −1 for a lowball and −2 for an
insult. #42 adds the rest of the relationship hooks. Data: `talks.agents`, `styleShare`.

**V32. The opening ask and how far he comes down.** Opening = his ask × (1 + a seeded point in the style's range:
tough 15–25 %, fair 5–10 %, quick 0–5 %) + leverage (contract year +3 %, a star 85+ +3 %, a hot free-agent market the
market's M − 1). Each counter brings his current ask a share of the way to his real price: quick 0.5, fair 0.35, tough
0.2, + 0.01 per GM negotiation point above 10. Meeting his current terms signs, and so does any offer at or above his
hidden floor (his flexibility under his real price), so a straight fair offer is never beaten by playing games (the
test harness checks it). Data: `talks.inflation`, `leverage`, `concede`.

**V33. Rounds and cooling-off.** Rounds: quick 2, fair 3, tough 4; ±1 for a High / Low relationship; +1 for a GM
negotiation rating of 16+ (fewer wasted rounds). A second insult uses the last round. Cooling-off: extension talks 28
days (or to the season's end), free agency's daily rounds 2 days, opening day 1 day (the code has no hours), the
negotiating window the rest of it. Data: `talks.rounds`, `coolingDays`.

**V34. The GM negotiation rating's price.** #9 §8: about 3–5 % between the bottom and top of the scale. The old
`gmSkill` gave ±6 % (12 % across the scale). Choice: ±2 % in his ask plus the AI's opening cut (3 % + 0.2 % a point),
about 4–6 % in all. The AI reads his ask within ±8 % (none at negotiation 20) and never opens more than 20 % under its
read (delegation never does anything stupid). Data: `gmSkill` 0.02, `talks.ai`.

**V35. Where the talks are used.** Every AI extension and re-signing (re-signing at the window, core extensions,
room extensions, holdout settlements) goes through `ai_extend`. Free agents keep AV4's market (their talks are the
daily offers); `submit_offer` is the user's and delegated GM's path for their own players. The talk state is not
exported yet (AV8 adds the export fields).

**V36. Two older cap bugs found and fixed.** A minimum-salary veteran-benefit deal (counts only the minimum in its
first season) kept that flag when he was franchise-tagged, tendered or extended: a $29.97M tag counted as $1.2M, and
cutting him later charged $30M of dead money at once (a team went $14.8M over the cap in the two-league-year test).
Tags, tenders and extensions now clear the flag, and front-loading skips benefit deals. Code: `contracts.cpp`,
`free_agency.cpp`, `ai_contracts.cpp`.

**V37. F72's ceiling raised.** With carryover priced up to +30 %, 20 seasons ran 95 % → 84–86 % (mean 85.5; was 82.3
before F72). The ceiling bound late, so it is +60 % now (V25). 20 seasons at +60 % (AV5 build): mean 89.1 % (ok), 89–95 %
most years with a dip to 85–87 % in 2039–41, 0 FAIL. Data: `market.carryMax` 0.6.

## AV6

**V38. The philosophy on the GM.** #9 §9 (Rob: yes, it moves with him). Choice: `World::gmPhilosophy` holds each GM's
philosophy by staff id; a team's `philosophy` stays as a copy of its current GM's so every reader is unchanged. The
migration copies each team's philosophy to its GM (GMs who have one keep it); a fired GM keeps his, out of a job, and
the new GM brings a freshly rolled one. GMs don't move between teams yet (the carousel hires new people), so "takes it
with him" is ready but unused. Code: `draft.cpp` (`gm_of`, `migrate_gm_philosophies`, `sync_team_philosophy`),
`owner.cpp`.

**V39. What the analytics scale does.** #9 §9 (Rob: yes as written): (1) production vs the scouts' eye: the
projection's starting read moves by (0.5 + 0.5 × (analytics − 10) ÷ 10) × 3 points × last season's per-snap output
against what his rating predicts (−1..1, at least 4 games) — 0 for the oldest school, 3 points at 20; (2) decline
× (1 + 0.3 × the same lean); (3) picks blend up to 30 % of a flatter chart (top × (v ÷ top)^0.6) above 10. Backlog #52
reviews the analytics system as a whole. Data: `value.analytics`.

**V40. GM skill.** Trades: ± up to 8 % judgement noise on what comes in at trades 1, none at 20, fixed per proposal and
day. Negotiation: AV5 (V34). Cap management: the existing core-extension chance (unchanged). Relationships: agents start
a step warmer with a GM rated 16+, a step cooler at 4 or below; rumour accuracy comes with AV8. Data:
`trades.noiseAtOne`, negotiation.json `talks.warmFrom`, `coolTo`.

**V41. Difficulty.** #9 §9: management difficulty shifts AI GM and AI scout ratings only. No difficulty setting exists in
the code yet (backlog #51 reviews difficulty); nothing built. The hook is the GM and scout ratings every rule above
reads.

**V42. The label.** "Cutthroat" becomes "Ruthless" (#24 Q7, #10 §3). The team identity "Cutthroat" (culture.json) is a
different thing and stays. 00 §13's list of eight dimensions (Q1) is the design session's to edit; philosophies.json now
says eight.

## AV7

**V43. The audit.** #10 §1 step 1. Choice: from the team's projected chart (players it expects to hold), a group needs a
starter when fewer than its starters project at the replacement level + 2 or better; urgency = missing × 1.0 this
season (only players available half the games or more), 0.6 next, 0.3 later; a group under its roster minimum adds 1.5
a body; a starter out 3+ games adds 0.8. Reasons in words ("no starter-quality CB after this season", "starting LT out 6
weeks", "short at S"). Surplus (starter-quality beyond starters + 2), dead weight (cap hit over 1.5 × his market while
projected below a starter) and next season's cap gap are listed. Cached per day (the brief says weekly; the daily cache
stays deterministic across a reload, V6). Data: `audit`.

**V44. Channels compete.** #10 §1 step 2: every open channel valued, the best wins. Choice (the order breaks ties):
the trade channel steps aside when a free agent at the group is within 2 points of the trade target as the team reads
them (the free agent costs only money); FA targets, waiver claims and roster fills read the audit; a need filled this
week (signed, claimed, traded for or promoted at the group) is closed for 7 days, and a claim at a closed group needs
twice the claim margin. A full per-need comparison of every channel's value (waiver priority, a pick's cost) is the
natural next step; AV9's soak checks double-filling. Data: `audit.filledDays`, `filledClaimFactor`,
trades.json `faChannelMargin`.

**V45. No volume caps.** #10 §1 (Rob: odds, not guardrails). The weekly trade caps (7 a week, 10 on deadline day, 4 depth
trades, 2 cap dumps, 4 deadline deals) are set to 999 as a runaway guard only. Two seasons ran 113.5 trades a year
(player trades 74), so the call chances drop: 0.5 → 0.4, depth trades 0.22 → 0.18. Data: trades.json.

**V46. #10 decides whether, #40 how.** The restructure maths, cuts for cap, June-1 timing, tags and waiver priority are
today's code (as the brief says); the audit's cap gap and dead weight are listed for AV8's reasons but don't drive new
moves yet (cap compliance and the existing cut logic act on them).

## AV8

**V47. Reasons at the moment of logging.** #10 §3: the reason is the decision's top term, recorded when decided. Choice:
`World::log_tx` fills `reason`, `decider`, `lean` and `line` for every transaction from the catalogue
(data/ai/reasons.json): the move's kind and the deciding code's own detail ("cap room", "made room", "deadline",
"cap_dump") pick the code; a signing whose ask fell 15 %+ is a bargain; a signing or claim while the group's starter is
out is injury cover; the line names the audit's need ("no starter-quality CB this season"). Non-move entries read
"routine". The lean is the scale at its end that matches the reason (cuts: Ruthless 15+; extensions: Loyal 5 or less;
trades for a need: Aggressive 15+; signings: Spends in free agency 15+). Old saves would read "unknown" (no save format
exists in management yet).

**V48. Public profile.** #10 §4: consensus tier, contract, honours, starting role, draft round, never ratings. Choice:
1 point per % of the cap his hit is, 2.5 a Pro Bowl (up to 6), 4 an All-League (up to 4), 4 if he started 8+ games last
season, 4 / 2 for a first / second-round rookie, 2 for a QB. The public letter (#24) is a team's own view, not a
consensus, so it isn't used. The core cast and the big-trade press conference read it too. Data: `publicProfile`.

**V49. Tiers.** News score = public profile × move size (trade 1.3, signing 1.0, extension 0.9–1.0, release 0.8,
injury 0.8, claim 0.7); headline at 9+, feed at 5+, else the log only; rulings, identities and requests always go to the
feed, a title always headlines. Small log-only signings, claims and releases roll up into one feed line a day (3+).
Injury news says the body part the team published, never the true length. Two seasons: headlines 3–8 a week in the
exported window. Data: story.json `news`.

**V50. Injury-report bending.** The old rule bent 8 % of lines ± by the aggressive scale, sometimes Out → Questionable
and Questionable → healthy, and fined $100K when caught. #10 §2: about 1 in 10 one step better, 1 in 100 two steps,
never Out listed healthy, more with stakes and a ruthless GM, less after being caught, and being caught only recorded.
Choice: 10 % × (1 + 0.03 a ruthless point from 10) × 1.5 in a late playoff race × 1.3 for a starter, a tenth of bends
two steps, Out never below Questionable, halved for a year after being caught; caught = a `report_caught` log entry, no
fine. Data: health.json `report`.

**V51. Rumours.** From real activity only: dead AI trade talks, AI free-agent offers, stalled extension talks (a walk),
holdouts, and weekly the audit's surplus (shopping) and, in the offseason, its dead weight (cut candidates). Each leaks
with a chance by kind (× 1.3 in the offseason) and carries a likelihood word. How accurate a rumour reaches you (your pro
scouts, your GM's relationships) and planted rumours wait for a user-team view. Data: reasons.json `rumours`.

**V52. Power rankings.** After each regular-season week: record 0.45, point differential per game (÷ 14) 0.15, schedule
strength 0.1, the public roster view (top 24 public profiles against the league mean) 0.15, the last three games 0.1,
last season's win share fading to 0 by week 8 (0.3), a seeded narrative lean (sd 0.02) and ±0.01 for the last result;
the blurb is the team's top headline of the week, else its record. Data: reasons.json `powerRankings`.

**V53. Export.** Transactions gain reason, decider, lean and line columns; news gains tier and why (`newsColumns`);
franchise-story.json gains rumours and this season's power rankings. Talk state (AV5) and the audit aren't exported yet.

## AV9

**V54. The #9 and #10 soak checks.** Recorded during the run (World::avStats, `av_soak.cpp`) and checked in two new soak
groups, `ai` and `league`. How each is measured:
- star floor: an executed trade where either side's own verdict before the move was "star floor" (target 0);
- scripted hauls: at week 9, up to 8 owners are offered two firsts and two seconds from the next two drafts plus the
  buyer's best player at the star's group for their best top-3 % player; the share accepted;
- AI value vs truth: at week 9, one team's trade values of every fifth rostered player elsewhere against the curve at
  his true overall × position, Spearman rank correlation;
- deadline sellers: teams under 10 % odds in deadline week, the share flagged selling;
- young stars sold: players 26 or under in the top 3 % at their group traded away by a team under 10 % odds;
- top-10 QB / WR / CB reaching free agency: at FA opening, the top 10 by overall at each, the share who are free agents;
- asks after 3 weeks: free agency day 21, unsigned players 26+, mean fall of the moving ask;
- signings near the minimum: this league year's signings at ≤ 1.1 × the 4-year minimum;
- FA spend by spend scale: signed APYs ÷ room at the window, top fifth minus bottom fifth (the 20 / 50 / 85 % shape
  shows in the fifths table in the JSON);
- trades by aggressive scale: trades a season, top fifth minus bottom fifth;
- deadline-day trades; in-season signings and claims per team; moves with a reason (sign, claim, release, waive, trade,
  extensions, tags); headlines a week in season; headlines naming a player whose public profile is under a starter's;
  injury-report bends and Out players listed healthy; needs filled twice in a week (a second player in at a group
  within 7 days, in season, while the group wasn't short).
Not built as soak checks: conditional picks met vs P (AI teams don't propose conditions, so there are none to measure)
and picks traded with a star, projected vs actual slot (left for when the trade finder proposes such deals); the
negotiation exploit harness is a test (AV5), not a soak check.

**V55. Proposers respect their own floor.** The first AV9 run found 4 star-floor breaks: the AI proposer accepted
packages that its own valuation vetoed (it only looked at give vs get). Deadline, depth and need trades now skip a
proposal whose own verdict is star floor or body count.

**V56. Tuning in AV9.** Headlines: headline from a news score of 5 (was 9), feed from 4 (three seasons: 2.7 → 5.6 a
week at 6). Deadline day: each seller shops up to 3 players (2 → 3; deadline-day trades 4–4.7, target 6–10). Data:
story.json `news`, trades.json `deadline.deadlineDayShops`.

## Tuning pass (Rob's answers to the review, 2026-11-21)

Rob's answers, relayed by the design session: cap use left for now (#40's cash-floor pricing should close it);
deadline day kept at about 10; stars kept more readily, with Edge and LT tracked too; headlines about 8 a week; hauls
near half and varying by GM. Plus two watch items that needed no decision: waiver claims and needs filled twice.

**V57. Why stars reached free agency.** A diagnostic run printed each top-10 player at a premium position who reached
the market, with his last year of moves. Two causes covered almost all of them: (1) a franchise-tagged player was
never turned into a long deal (every extension path skipped tagged contracts, and the July deadline rule blocks
talks after it), so a tag only ever delayed his free agency by a year; (2) the re-sign age limit (31–33 by
loyalty) dropped top QBs and LTs who were still top-10 at 33–37. Baseline: QB 31 %, WR 5, CB 3, Edge 11, LT 12
(all five 12.4 %).

**V58. Premium stars.** A top-12 player (his team's own read, league-wide) at QB, WR, CB, Edge or LT, under the
position's age limit (QB 37, LT 34, others 32), is a premium star. AI teams: re-sign him regardless of the snap-share
test and the loyalty age limit, at up to 1.4 × his market value (plus the loyal-GM bump), and to the cap's edge
rather than 97 %; count him as a star for the camp extensions a year early; tag him first, when the tag is at most
1.6 × his market value (other stars stay at 1.25 ×). Top-12 rather than top-10 because the team reads through its fog.
Data: negotiation.json `starRetention.premium`.

**V59. Tags into long deals.** On the July tag deadline (the last day the rules allow it) each tagged player gets
one AI try at a long deal (80 %: some tags play out, as in the real league), inside the same limit and next season's
cap. Logged as `tag_extension` (reason "star kept early") after the extension itself. Tagged players also join the
negotiating-window re-sign list once their tag year ends.

**V60. Haul acceptance by GM.** Rob wants acceptance near half, so the check's target moves from 0.5–1 to
0.35–0.65. The soak now asks every team once a season (the next team in the list buys; was up to 8 asks, about 40 in
10 seasons, too few to split by GM), records each answer with the owner's win-now lean and picks lean, and checks the
wider acceptance gap between the halves (target 10–70 points: it varies by GM, but no half always or never accepts).

**V61. Needs filled twice.** Most double fills were two signings at one group within a week. Two fixes: (1) the
roster filler's fallbacks (the thinnest group by the legal minimum, then the best free agent anywhere) ignored the
filled-need rule; both now prefer groups whose need is still open. (2) The check counted injured players as bodies,
so replacing two players hurt in one week looked like a double fill; it now counts healthy players only.

**V62. Waiver claims.** `claimMargin` 3 → 4 (claims 286–293 a season against about 230).

**V63. Headlines.** `headlineFrom` 5 → 5.5 (11.1 a week → about 8.9).

**V64. The FA spend check measures totals.** "FA spend, share of room: spends fifth minus thrifty fifth" averaged each
team's spend over its room at the window. Once stars were kept to the cap's edge, a few spenders began free agency
with almost no room and their shares blew the mean up (+30 → +194 points). Each fifth now reads its total spend over
its total room.

## #42 talks fixes (Rob 2026-11-21, mgmt-queue item 8)

Rob approved #42 and asked for two places where the talks code differed from the design to be fixed now; the rest of
#42 gets its own brief.

**V65. Opening day's cooling-off is 6 hours.** The sim counts whole days, and only the design's live screen steps
opening day by the hour (09 5f). The world now carries an hour of the day (`World::hour`, 0 unless a live event steps
it), and a walk-away's cooling-off ends at a time in hours (day × 24 + hour). On opening day it ends 6 hours later; every
other cooling-off still ends at the start of a day, exactly as before (negotiating window: the rest of it; daily rounds
2 days; extension talks 4 weeks or the season's end). Until something steps the hour, the AI's opening-day talks all
happen at hour 0, so a walk-away there now ends at 6:00 the same day; the AI doesn't call back within a day, so the
league plays almost as before. The message reads "until 15:00" when he's back the same day. Data: negotiation.json
`talks.openingDayHours` (the old `coolingDays.openingDay` is gone).

**V66. A close offer earns an extra round.** Was: the first close offer used no round. Now (09 5a, #9's table "a close
offer earns a round"): the first close offer in a talk adds one round to what's left; later close offers use one, as
before. Rounds left = base + earned − used; a return after a cooling-off starts again from base − 1 with nothing
earned. Once per talk so a ladder of close offers can't buy endless rounds (the exploit test still holds). Data:
`talks.closeExtraRounds` (1).
