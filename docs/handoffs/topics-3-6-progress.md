# Topics 3–6 implementation — progress log

_Branch `mgmt/topics-3-6` (from `mgmt/topics-1-2` at MG15R `12050ed`), worktree
`E:\football\.claude\worktrees\topics-1-2`. Brief: `docs/handoffs/topics-3-6-implementation.md`.
Inferences: [topics-3-6-inferences.md](topics-3-6-inferences.md)._

## Summary (MG33, 2026-11-17): done — review pack in [topics-3-6-review.md](topics-3-6-review.md)

- **Status:** Parts A–C are done. Topics 3–6 v1 are built as MG16–MG33 on `mgmt/topics-3-6`, one commit
  per milestone. Nothing was pushed or merged.
- **Topic 3:** a day-by-day league year with rosters, contracts, the cap, negotiation, free agency, trades
  and the draft.
- **Topic 4:** schemes and game plans, practice, injuries and facilities.
- **Topic 5:** mood, the locker room, culture and the storyteller.
- **Topic 6:** the owner and the business.
- **Health:** the build is green, 185 doctest cases pass and CTest passes 6/6 (both leagues, the JSON
  contract, the viewer).
- **20-season soak:** 0 legality violations, 0 FAIL, 15 watch.
- **Biggest open items:**
  - free-agent top prices are still too high and cap use drifts to about 79 % late (#131);
  - the revenue spread is narrow (#167);
  - morale clusters at Content;
  - five budget areas don't yet change their departments.
- **For a fresh session:** read the review pack, then the inference log's ⚑ rows. Sim-side needs are in
  `sim-integration-notes.md` §3.

## How to build, test and regenerate

```
cmake --build build/all --config Release
build\all\mgmt\Release\footballmgmt_tests.exe
build\all\tools\league\Release\league.exe --out docs\reports --seed 2027
ctest --test-dir build\all\tools\league -C Release
```
`league.exe --franchise-years N` (default 10, about 5 minutes) runs the franchise simulation N league years day by day;
`--franchise-years 0` skips it. Use `--out build\reports-8 --teams 8` for the 8-team league (don't write
it into `docs/`).

## Architecture (for a fresh session)

- **`mgmt/` franchise layer** (all Topics 3–6 code):
  - `dates.h` — integer day numbers, `LeagueYearDates` resolved from `data/league/year.json`.
  - `world.h` — `World`: the generated `LeagueState` + franchise state (`PlayerFile` per player:
    reserve list, service time, IR / elevation counters, season lines; `TeamFile` per team; the
    transaction `log`; this season's `SeasonResult`; waiver interest). `World::value()` is the roster
    value the AI uses (truth + small per-team noise until the fog drives it).
  - `roster.h` — every roster move (sign, release → waivers / FA, claim, PS, promote, poach, elevate,
    reserve lists, activate, protect, futures). Each returns "" or the reason it's illegal.
    `check_rosters()` lists every illegality (tests call it every simulated day).
  - `franchise.h` — `Franchise` owns defs + `World`; `advance_day()` runs the day's events
    (draft, UDFA, cut-down, waivers / PS, season end), game days, playoffs, waivers, roster AI, then
    `dailyHooks`; `advance_day_checked(cb)` calls `cb` at the end of the day before the date moves.
    `begin_league_year()` does service time, development, retirement, aging, the schedule.
  - `franchise_export.h` — JSON for the viewer (`json/franchise.json` …).
- **Stand-ins to replace:** `standin_draft` (→ MG19), placeholder injuries in `injuries_after_game`
  (→ MG26), `World::value` noise (→ fog / staff), yearly development at league-year start (→ Topic 4).
- **Report tool:** `tools/league/franchise_reports.cpp` writes `docs/reports/franchise/*.md`;
  viewer views for Topics 3–6 live in `tools/league/viewer/views36.js` (tabs added with `TABS.splice`;
  also add each tab to `check_viewer.py` TABS).
- **Data:** `data/league/year.json` (dates), `data/roster/policy.json` (roster AI).

## Milestones

### MG16 — Roster rules ✅
- Dated league year; `World` + roster operations with legality; waivers (24 h, draft order then
  standings, vested veterans exempt until the deadline); practice squads (16 + 1 international, 6
  veterans, 4 protected all season, poaching with a 3-week lock and the next-opponent block, 2
  elevations a game / 3 a season); IR (min 4 games, 8 + 2 returns, 2 per player, before-cut = season
  over except 2 designations), PUP / NFI / other reserve lists; cut-down to 53; 90-man offseason;
  reserve / futures; trade-deadline flag; accrued / credited seasons; game-day actives 48 / 47 +
  emergency QB; transaction log.
- Roster AI for every team through the same calls; placeholder injuries and draft (to be replaced).
- Reports: `docs/reports/franchise/rosters.md`; viewer tab **Roster moves**; `json/franchise.json`.
- Tests: 98 doctest cases (8 new: dates, a full league year legal every day, transaction volume,
  service time, rule refusals, 48/47 actives, waiver order, determinism); 6 CTest checks pass.
- A league year takes ~2 s; the report tool runs 3 franchise years in ~6 s.
- Next: MG17 depth chart by package + public tags.

### MG17 — Depth chart and tags ✅
- `depth.h` / `depth_types.h`: packages from `data/roster/depth.json` (5 offence, 5 defence, special
  teams), coordinator-graded charts 3 deep (noise shrinks with the OC / DC / STC rating), rotation,
  overrides (kept while legal), promises from tags honoured, `tag_broken` + credibility cost when a
  promised starter is benched; snap shares and team strength now come from the chart.
- Tags (`data/roster/tags.json`): 10 public tags with limits, promises, mood effects and the reaction
  other teams have (asking price / call rate multipliers, used by trades in MG22); AI tagging at camp.
- Export: `franchise.json` → `teams[].depth`, `depthOverrides`, `brokenPromises`, `packages`,
  `tagDefs`, `tags`. Report `franchise/depth.md`; viewer tab **Depth chart**.
- Tests: 103 doctest cases (5 new); 6 CTest checks pass.
- Next: MG18 contracts and the cap (simple and full models, B1–B8).

### MG18 — Contracts and the cap ✅
- `contract_types.h` / `contracts.h` / `contracts.cpp` / `contract_data.cpp`: contracts with years
  (base, roster / workout bonus, proration, LTBE / NLTBE, typed guarantees with vesting, void years,
  option years), bonuses, acceleration; both cap models; cap hit, top-51, cap limit with rollover;
  builders (market terms, rookie scale with the 25 % rule and 4-year proration, 5th-year option, UDFA
  3-year deals, minimum deals with the veteran benefit, practice-squad pay); releases with dead money
  pre / post June 1 and the 2 designations (relief on June 2); waiver claims take the base salaries;
  restructures, extensions, trades (acceleration), tags (franchise / exclusive / transition, repeat
  tags, window, one per team), tenders (RFA / ROFR / ERFA amounts), PPE levels, incentive settlement,
  rollover, the cash floor by blocks. `check_contracts()` = cap legality + every rostered player under
  one contract + shapes; run every day in the tests.
- `ai_contracts.cpp`: cap compliance (restructure, then cut), tags, re-signing and free-agency
  stand-ins, 5th-year options, honours (Pro Bowl / All-League).
- Data: `data/contracts/figures.json`, `market.json`, `visibility.json`; `data/league/honours.json`.
- Export `json/franchise-cap.json`; report `franchise/cap.md`; viewer tab **Cap** (true books vs what
  other teams see; contract detail; dead money).
- Tests: 112 doctest cases (9 new: worked examples for proration, dead money pre / post June 1 and the
  designation, guarantees, restructure, void years, trades, rookie scale / 25 % rule / UDFA / veteran
  benefit, tags / tenders / options / escalator, top-51, simple model, cash floor; two league years
  legal every day); 6 CTest checks pass.
- Known: the re-signing / FA stand-ins are crude (many franchise tags; MG20–MG21 replace them).
- Next: MG19 draft (classes 2 years ahead, boards, AI drafting, pick trades, conditional / comp picks, UDFA).

MG18 commit: `c6a5905`.

### MG19 — Draft ✅
- `draft_types.h` / `draft.h` / `draft.cpp`: picks for three drafts (trading checks ownership and the
  window), draft order, value chart; classes two ahead with juniors who declare or return; **class-
  strength swings per position group** (design addition, 02-people.md) with pundits' read and AI
  scarcity; consensus board + every team's director's board (Topic 2 scouting); AI drafting by board,
  need and GM philosophy; draft-day trade-ups; the user's `make_pick`; conditional picks; comp picks
  (CFA records from signings) with the 32 top-up; staff-hire picks; GM philosophies (B9).
- The placeholder draft is gone; UDFA day signs from the larger class (12 a team).
- Export `json/franchise-draft.json`; report `franchise/draft.md`; viewer tab **Draft room**.
- Tests: 119 doctest cases (7 new); 6 CTest checks pass. JSON + viewer now ~20 MB (bigger classes).
- Next: MG20 negotiation (asks from preferences, reputation, promises, holdouts, cooling-off).

MG19 commit: `07cb5bf`.

### MG20 — Negotiation ✅
- `negotiation.h/.cpp`: asks from market value × preferences (fogged: `believed_preferences`) ×
  reputation × GM skill × promises; length preference; acceptance with personality flexibility;
  won't-talk cases (tests the market, tag deadline, rookie rule, cooling-off); reputation patterns
  and tags (`data/contracts/reputation.json`), credibility, promises resolved at season end;
  holdouts / hold-ins with daily fines; AI re-signing and core extensions through negotiation
  (the MG18 stand-in is gone).
- Export: `franchise.json` → `frontOffice`, `promises`, `reputationDefs`; report
  `franchise/front-office.md`; viewer tab **Front office**.
- Tests: 125 doctest cases (6 new); 6 CTest checks pass.
- Rob's review decisions (MG18D) arrived after MG19 was committed: done next, before MG21.
- Next: MG18D review decisions, then MG21 free agency.

MG20 commit: `bbd4539`.

### MG18D — Review decisions ✅ (run after MG20)
Rob's Topics 1–2 review decisions (`docs/handoffs/topics-1-2-review-decisions.md`, main 879c91b /
915968b), all logged as design decisions (#55–#64): soft potential ceiling (+3, young players,
invested growth), draft-value tuning page (`draft-value.md`, viewer tab **Draft value**), GM
positional values as additive shifts, QB peak 30–32 (soak median 31; ages flagged for tuning),
retirements split from unsigned players leaving, potential band by accrued seasons, names expanded
(1,161 / 4,890), 30 colleges and 3 conferences renamed. Role overalls were already on the card.
- Tests: 128 doctest cases (3 new); 6 CTest checks pass.
- Next: MG21 free agency.

MG18D commit: `1bf82de`.

### MG21 — Free agency ✅
- `free_agency.h/.cpp`: negotiating window (offers to pending UFAs, verbal agreements, 5 % fall
  through), RFA / ERFA tenders, free agency in days (AI bidding by need and GM spender scale, raises on
  contested players, players sign when an offer's pull — APY over his team-specific ask × FA-interest
  reputation — clears a falling daily bar), offer sheets with the 5-day match and pick compensation,
  June 1 tender rights. The MG18 stand-in is gone. Day-loop errors now name the date and step.
- Export `json/franchise-fa.json`; report `franchise/free-agency.md`; viewer tab **Free agency**.
- Tests: 131 doctest cases (3 new); 6 CTest checks pass. The report tool takes ~29 s for 3 years
  (free-agency asks are the cost).
- Next: MG22 trades and AI GMs (valuation, philosophies, AI offers, deadline, pro scout report).

MG21 commit: `75d4891`.

### MG22 — Trades and AI GMs ✅
- `trades.h/.cpp`: player and pick valuation in pick-chart points (talent, position, age, contract
  surplus, need, GM philosophy, public tags for the owner's price, trade-caution reputation);
  legality (window closed from the deadline to the new league year, ownership, three drafts, rosters,
  cap with the contract moving and proration staying behind); execution (contracts, picks,
  conditions; broken tags / promises; veterans traded); counteroffers; AI-initiated offers; the head
  pro scout report. GM philosophies (MG19, with additive positional values from MG18D) drive it.
- Export `json/franchise-trades.json` (and `franchise-draft.json` → `classes`, `boardModel`); report
  `franchise/trades.md`; viewer tab **Trades**; the **Draft value** tab gained Rob's all-positions
  big board with live shift edits (also covered by `check_viewer.py` through the draftvalue tab).
- Tests: 136 doctest cases (5 new); 6 CTest checks pass. Report tool ~34 s.
- Next: MG22A aging (Rob's aging targets and cliff age, main 09a87b5), then MG23 Topic 3 soak.

MG22 commit: `d832511`.

### MG22A — Aging ✅ (Rob's request, position-aging.md)
- Data: positions.json per-area ages (§1), `cliff` ranges, `declineMultiplier` (RB 1.25, ST 0.35),
  TE `rookieGapBonus` 4, ST `roleAges` for K / P / LS; MIKE weights less mental; development.json
  steeper `postEndDecline` and the new `cliff` block; fog.json "Falling fast"; depth.json
  `fallbackGroups`; new `data/ai/position_moves.json` (CB → S).
- Code: `Player::cliffAge` (exported as `cliffAge`), rolled in the generator; development adds the cliff
  decline and the group multiplier; serious injuries bring the cliff forward; `ai_position_moves()` at
  the new league year; depth fallback groups.
- Tests: 142 doctest cases (6 new in `test_aging.cpp` + the CB → S move in `test_trades.cpp`); 6 CTest
  checks pass. The draft "boards near consensus" bound went 25 → 27 (25.4 after the class re-rolled).
- Measured decline (see inference #79). The Topic 2 placeholder soak still shows mean age 28.3; the §3
  targets are checked in the MG23 franchise soak.
- Next: MG22B role shifts in draft value (Rob, main 1d0fed3), then MG23 Topic 3 soak.

MG22A commit: `0823b49`.

### MG22B — Role shifts in draft value ✅ (Rob, main 1d0fed3 + 85413db)
- Data: positions.json `roleDraftShift` per group. Code: `draft_role()` / role-aware `draft_value()`
  (player.h), used by boards, fog estimates, the public board, pundits, the Topic 2 soak and trade value.
  Export: prospects get `draftRole`; `franchise-draft.json` classes gain `roleGrades`, `boardModel`
  gains `roleShifts`. Viewer: Draft value tab shows "Valued as" + role shift, what-if inputs per role.
- Fixed a cap-tight sign/release loop in the roster fill (inference #89); depth fallback groups now
  back up TE slots too (#90).
- Tests: 143 doctest cases (`test_role_shift.cpp`); 6 CTest checks pass. Franchise run: 21.4k
  transactions in 3 years (was 26.6k, mostly the churn loop).
- Next: MG23 Topic 3 soak (10 seasons, daily invariants, age sanity targets from position-aging.md §3).

MG22B commit: `f531ae3`.

### MG23 — Topic 3 soak ✅
- `franchise_soak.h/.cpp`: a season snapshot on the first game day (ages, starters, cap, dead money, churn,
  free-agent prices by position, retirements), retirement records with career length and tracked peak,
  and `franchise_sanity()` (33 checks: §3 ages / careers / peaks by group, rosters, cap, churn, health,
  daily invariants).
- `league.exe`: 10 franchise years by default with roster + cap checks after every day (exit 3 on any
  violation). Export `json/franchise-soak.json`, report `franchise/soak.md`, viewer tab **League health**.
- Fixes found by the daily checks: offer-sheet matches need cap room (#95); cap compliance is the last step
  of every day (#96). Tuning: roster value favours youth and keeps new draft picks (#93); holdouts rarer (#94).
- Result (seed 2027, 32 teams, 10 seasons): 3,653 days, 0 violations; 0 FAIL, watch items: mean age 27.0
  (late seasons about 27.35, #98), 30+ share 22 %, oldest 39.4, LS age 32, median retirement 30, mean career
  4.1, trades 14 a year, holdouts 11 a year, mean rostered overall 73.2. The 8-team league: 0 violations.
- Tests: 144 doctest cases; 6 CTest checks pass (CTest now ~4 minutes). Regeneration ~3 minutes.
- Next: MG24 schemes, playbooks and the game plan (Topic 4).

MG23 commit: `e67b46c`.

### MG24 — Schemes, playbooks, game plan ✅
- `data/schemes/schemes.json` (5 offences, 3 defences, 4 coverage styles, stock playbooks, fit and
  game-plan numbers); `scheme_types.h`, `schemes.h/.cpp`: assignment from coordinators, team packages
  (depth charts, snap shares and chart strength now read them), scheme fit in roster value, weekly game
  plans (tilt to the weaker unit, blitz / man adjustments, featured players, rotation), predictability and
  tendency reads, the plan edge in the placeholder result, `recommend_play()` hook.
- Export `json/franchise-schemes.json`; teams in `franchise.json` gain `packages` and `schemes`; viewer tab
  **Game plan**; the Depth chart tab shows each team's own packages. Sim notes §3.1–3.2.
- Tests: 149 doctest cases (`test_schemes.cpp`, 5); CTest 6 checks.
- Next: MG24T league age and talent flow (Rob, main 5c677ff `mg23-tuning.md`), then MG25.

MG24 commit: `fda7bf5`.

### MG24T — League age and talent flow ✅ (Rob, main 5c677ff `mg23-tuning.md`)
- Starting league at real ages with pre-aged veterans (`generator.json` `rosterAgeShares`, `veteranPreAge`;
  `pre_age_veteran()`); value for money in roster decisions (`policy.json` `value.cost`, `World::cap_tightness`);
  talent flow per season (`DevYear` parts, snapshot `talentFlow`, viewer tab **Talent flow**, soak.md table);
  checks read the last 5 seasons with trend checks.
- Also: a young undrafted pool each spring (#107), the practice-squad international-slot bug (#108), players
  unsigned a whole season leave the league (#109), wider depth fallbacks (#111).
- Done-when run (seed 2027, 20 seasons, last 5): mean age 26.29, 30+ 15.6 %, 33+ 4.3 %, 35+ 1.5 %, median
  retirement 29, median career 4, mean overall 69.9; trends: age +0.06, 33+ +0.39 pts, overall +0.11 (watch);
  0 violations in 7,305 days. Saved as `docs/reports/franchise/soak-20-seasons.md`. Watch: oldest active 39.6,
  40+ 0.8, LS mean age 27.2, cap use 52 % (#110: the market, Rob's call). Default 10-season run: 0 FAIL.
- Tests: 151 doctest cases (`test_talent_flow.cpp`).
- Next: MG24M trades, holdouts, FA price report, veteran ask anchoring, class-strength pick values
  (Rob, main `mg23-market-changes.md` 5bd821c / 509980c / 349d891), then MG25.

MG24T commit: `d5abd89`.

### MG24M — Trades, holdouts, FA price report, veteran anchoring, class-tier pick values ✅
(Rob, main `mg23-market-changes.md` 5bd821c / 509980c / 349d891 / b171cea; inferences #112–119)
- Trades: role scale on both sides, deadline sellers, cap dumps, depth trades, throw-ins, more trade days,
  trade kinds and pick values in each record; Johnson-shaped chart, trade-up premiums (QB 40 %), future-pick
  discounts by context and win-now, trade-downs (incl. weak-class reads), GM `draft_lean` scale.
- Holdouts: 3+ accrued, hold-in unless very ambitious and unprofessional, early core extensions.
- `class_tiers.h/.cpp`: true tier levels per class, team / public views one step at most, pick value moves.
- Veteran ask anchoring with the eased fade; in-season offers by role; unsigned veterans' weekly retirement.
- Reports: soak.md trade / holdout table, FA prices by position (last 5 seasons + per season + model value),
  stars 85+, veterans 30+ by phase; viewer tab **Market** (and a kind column on Trades).
- Bugs fixed: rookie extensions and PPE (signed season, #115), top-51 release savings (#116).
- Result (10 seasons, last 5): player trades 64, draft-weekend pick trades 36 (always at the 36 cap), all
  trades 101, cap dumps 1.4 (watch, target 2–6), holdouts + hold-ins 7.0 (watch, 2–6; nearly all hold-ins),
  early core extensions ~20 a year; veterans 30+: most sign in free agency, 2–18 a year never; 0 violations.
  Not built: the timing split of player trades is not measured yet (MG33).
- Tests: 156 doctest cases (`test_market.cpp`, 5).
- Next: MG25 practice, rust and training (Topic 4).

MG24M commit: `e0c99c7`.

### MG25 — Practice, rust, training ✅ (inferences #120–127)
- `data/practice/practice.json`, rules group `practice`; `practice.h/.cpp`: weekly plans within the limits,
  fatigue / growth / rust / install / practice injuries, rust after games, install and rust in the placeholder
  result, practice quality and contact growth in development, individual training and retraining (quality from
  the new position coaches and coordinators), the offseason programme, training camp.
- New staff per team: two position coaches, S&C coach, team doctor, head athletic trainer.
- Export `json/franchise-practice.json`; viewer tab **Practice**; sim notes §3.3.
- Tests: 160 doctest cases (`test_practice.cpp`). 10-season run: 0 violations, 0 FAIL; watch: mean overall 72.1,
  cap use 80 %.
- Next: MG24P market fix (Rob, main d5ecfcf `mg24-market-fix.md`), then MG26.

MG25 commit: `91e4061`.

### MG24P — Market fix (Rob, main d5ecfcf; inferences #128–132) — partly met
- `market.json`: real top shares, OL split into tackles / interior, age discounts by position, FA length by age,
  front-loading for teams with room; `figures.json`: minimum grows with the cap; `negotiation.json`:
  `starRetention` (stars extended a year early, re-signed up to 1.25 × market); extensions must fit next year's cap.
- 20-season run (last 5): ages and careers in range, 0 violations in 7,305 days; cap use 84.7 % (target 88–99),
  top contracts within 20 % at 60 % of positions, FA top five still 2–3× real at QB / WR / DL / Edge / TE (#131).
  Saved as `docs/reports/franchise/soak-20-seasons.md`.
- Tests: 160 doctest cases.
- Next: MG26 health, fog bands, coach traits, facilities (Topic 4).

MG24P commit: `f122c60`.

### MG26 — Health, fog bands, coach traits, facilities ✅ (inferences #133–139)
- `health.h/.cpp` with `data/health/health.json`, `data/staff/traits.json`, `data/facilities/facilities.json`:
  injuries with body part / severity / fogged range / re-injury / treatment / permanent loss, the Wednesday
  report (bent, fined, reactions logged), playing hurt with aggravation, wear and rotation, travel fatigue by
  tier, seasonal fog bands, 12 coach traits wired to their effects, five facilities (buy / build / decline).
- Export `json/franchise-health.json`; viewer tabs **Injury report** and **Coaches & facilities** (Topic 4 pages:
  Game plan, Practice, Injury report, Coaches & facilities). Sim notes §3.4.
- Tests: 165 doctest cases (`test_health.cpp`). 10-season run: 0 violations, 0 FAIL; ~760 game injuries a
  season; cap use now in range at 10 seasons; watch: mean overall trend −0.27, cap dumps 7, holdouts 9.
- Next: MG27 mood and morale (Topic 5).

MG26 commit: `32c3c73`.

### MG27 — Mood and morale ✅ (inferences #140–145)
- `data/locker/mood.json`, `mood.h/.cpp`: dated fading reasons from transactions, game weeks and preference fit;
  personality and coaches' Influence shape reactions; five levels with on-field hooks (rating change, loafing,
  freelancing) and the placeholder result; coaches' estimates with guarded players; effects on asks, holdouts,
  development. Scheme fit and coaching style preferences now modelled.
- Export `json/franchise-locker.json`; viewer tab **Morale**; sim notes §3.5.
- Tests: 169 doctest cases (`test_mood.cpp`). 10-season run: 0 violations, 0 FAIL.
- Next: MG28 locker room (tiers, groups, chemistry, pairings, buy-in, leaders, atmosphere, captains,
  troublemakers, trade requests).

MG27 commit: `6d9c64e`.

### MG28 — Locker room ✅ (inferences #146–149)
- `data/locker/room.json`, `locker.h/.cpp`: tiers, groups, captains, leader pull, troublemakers, trade requests with
  leaders taking sides, chemistry with pairings and bonding, buy-in, atmosphere; chemistry in the placeholder result.
- Export: `franchise-locker.json` teams gain `room`; viewer tab **Locker room** (groups map with tiers, captains, morale).
- Tests: 172 doctest cases (`test_locker.cpp`).
- Next: MG29 discipline, meetings, approval, identity, rivalries.

MG28 commit: `2d027f9`.

### MG29 — Discipline, meetings, approval, identity, rivalries ✅ (inferences #150–155)
- `data/locker/culture.json`, `culture.h/.cpp`: code of conduct, league discipline with suspensions, flagrant
  fines; camp-opening tone, post-game meetings, exit interviews; approval (5 groups); earned identity (10);
  team rivalries. Export `json/franchise-club.json`; viewer tab **Club**.
- Tests: 175 doctest cases (`test_culture.cpp`).
- Next: MG30 storyteller and news (Topic 5 viewer pages finish there).

MG29 commits: `cb3f48d`, `65c20b1` (the culture tests, missed from the first).

### MG30 — Storyteller and news ✅ (inferences #156–159)
- `data/story/story.json`, `story.h/.cpp`: events from state with causes, boiling points, pacing slider, personality,
  core cast, decision cards, press conferences at big moments, the news feed, weekly recaps.
- Export `json/franchise-story.json`; viewer tab **Storyteller** (Topic 5 pages: Morale, Locker room, Club,
  Storyteller).
- Tests: 178 doctest cases (`test_story.cpp`). One 32-team season: about 90 stories (35 speak-outs, 14 hot
  seats, 14 streaks, 17 blowouts), 54 press conferences.
- Next: MG31 owner (Topic 6).

MG30 commit: `f329606`.

### MG31 — Owner ✅ (inferences #160–165)
- `data/owner/owner.json`, `owner.h/.cpp`: personality on five fogged scales, tiered goals and a vision, standing
  (label + trend), emergency meetings, season reviews with a money pitch, one-off talks, GM / coach firing with a
  new philosophy (`draft.cpp` `roll_philosophy`). Accepted pitches add to the facility budget (`health.cpp`).
- Export `json/franchise-owner.json`; viewer tab **Owner**. Soak counts firings, meetings, rulings.
- Tests: 181 doctest cases (`test_owner.cpp`). 10 seasons: 61 GMs and 35 coaches fired, 180 meetings, 105 talks. A last-resort cap dump (inference #166) fixed an 8-team CTest league stuck over the cap.
- Commit: see below. Next: MG32 business (budget, revenue, fans, business staff; replaces the placeholder facility budget and the
  owner's profit goal).

MG31 commit: `2cf02ad`.

### MG32 — Business ✅ (inferences #167–177)
- `data/business/business.json`, `business.h/.cpp`: revenue (TV, tickets with a demand model, premium seats,
  concessions, merchandise, playoff gates), the budget from revenue less the owner's share with 7 areas and
  owner minimums / maximums, 3 business staff roles with a strength and a drawback (staff per team 14 → 17),
  7 fan types with satisfaction and fan confidence, atmosphere → home field, the business layer setting, the
  cap two seasons out from league revenue growth. Facilities spend the facilities area (CFO discount); fan
  approval = fan confidence; the PR director moves media approval; the owner's profit goal reads the books.
  Local taxes were already a negotiation preference (MG20, `cities.json`).
- Cap dumps: a forced swap when every roster is full (#176); the 8-team CTest league stays legal.
- Export `json/franchise-business.json`; viewer tab **Business** (Topic 6 pages: Owner, Business). Soak gains
  revenue, fill, confidence, morale levels, and checks for GMs fired, revenue spread and attendance.
- Tests: 185 doctest cases (`test_business.cpp`; staff count and one free-agency preference test updated for
  the new staff). 10 seasons: revenue $1.09–1.35B (2036, spread 1.32), fill 96.5 %, fan confidence 51–71,
  4.8 GMs fired a year; all checks ok, 0 violations.
- Next: MG33 20-season soak with every system on, `topics-3-6-review.md`, summary at the top of this log.

MG32 commit: `69c1620`.

### MG33 — Full soak and review pack ✅
- 20 seasons with every system on (`--franchise-years 20`, about 12 minutes): 7,305 days, 0 violations,
  43 checks, 0 FAIL, 15 watch. The report replaces `docs/reports/franchise/soak-20-seasons.md`.
- `docs/handoffs/topics-3-6-review.md`: regeneration, viewer pages, the top 15 inferences, the soak numbers,
  known gaps. Summary at the top of this log.
- Next: Rob's review. Likely first levers: the market (#131), the revenue spread (#167), the morale spread.

### MG32R — Review: ticket pricing and losing (Rob, 2026-11-18; inference #178)
- Rob: fill looked too high; a club losing year after year should drop toward 75 %. Cause: per-game re-pricing down to 0.6x kept every club full.
- `tickets` in business.json: a season price set before the season (`seasonPrice` in BusinessState, exported in `levers`), `inSeasonBand` 0.1, `priceMin` 0.85, demand `form` over three seasons, `winShare` 2.0 with `winRange` [0.55, 1.5].
- New test: two 2-15 seasons put a club at the floor price filling about 65 %; a 15-2 club sells out at a higher price.
- Next in Rob's section-by-section review: the rest of Business, then Owner, League health, Market.

### MG31R — Review: owner visions, staggered GM tenure, fog reset (Rob, 2026-11-18; inference #179)
- Visions: `visions` in owner.json (25), chosen in `choose_vision` and scored each season in `score_vision` (owner.cpp); exported with id, mode, progress, need, since; the Owner tab has a vision card and a league-wide visions table.
- `firing.startTenure` [0, 6]: GMs start part-way through their time; `fire_gm` resets `seasonsKnown` and the vision.
- New test: vision variety, staggered tenure and deadlines, `every` and `count` modes, a fired GM back in the fog.
- Next in Rob's review: League health, then Market.

- Follow-up (#180, Rob): every suggested vision added (62 in all, 4 parked at weight 0 waiting for sponsors, stadium projects, team sales and owner meddling). First pass only: targets, weights and filters will get tuning, and more visions will come. New test: every kind in owner.json has a scoring rule; parked visions are never drawn.

### MG24R — Review: peak ages, careers, a mature starting league (Rob, 2026-11-18; inference #181)
- Peaks: not shifted. The development soak hits every target; the franchise check counted wash-outs. It now counts careers of 4+ seasons with a game (franchise_soak.cpp `kPeakMinCareer`).
- Careers: `PlayerFile::priorSeasons` (set at the franchise start from `yearsPro`) is added to career length, so generated veterans retiring early in a run no longer read as 2-season careers.
- Mature start: generator.json talent (77 / 68.5 / 61.5), `rosterAgeShift` (starter +2.5, depth -2.5), `veteranGapPerYear` 1.5, `groupAgeShift.ST` 2.0. Draft fix: a trade-up must pay at least the chart value. 20 seasons: 0 FAIL, 7 watch (was 15). Quick check: a scratch script runs `league.exe --franchise-years 2|6 --soak-seasons 1` (about 30 s for 2 years) and prints the week-1 snapshots.
- Next in Rob's review: Market.

### MG24R — Review: Market (Rob, 2026-11-18; inference #183)
- Fix: value for money in base-season dollars (world.cpp `World::value`, ai_contracts.cpp `base_dollars`). 20 seasons: cap use 88.8 %, 0 FAIL, 6 watch.
- Findings left open (Rob to decide): veterans 30+ never sign at camp, after cuts or in season; 15-25 stars (85+) reach free agency a year; RB / S / LB top contracts below their real shares.

- Market follow-ups (#184-185): the late veteran market (free_agency.cpp `fa_late`, free_agency.json `late`, franchise.cpp post-draft fill takes free agents 26 or under); the star report split (World::starFaIds, franchise_soak.cpp, Market tab). Rob asked why the best RB is 87: RBs peak as high as other positions but hold it shortest (physical 23-27, decline x1.25, cliff 29-30), so fewer are at their best at any time; the market's single 58-94 scale is why their pay lags (open: per-position elite rating).

- Late market tightened (#186): backup margin 0 with an open spot / 2 when a cut is needed; in season a veteran must beat the best practice-squad player once system knowledge and money count (free_agency.cpp `system_knowledge`, `beats_own_practice_squad`; free_agency.json `late.knowledge`). Replace `system_knowledge` with Topic 4's player scheme proficiency when that is built.

### #22 / #32 — Practice types; rust, fatigue and wear (design session brief, Rob's go 2026-11-19; inferences #187-197)
- Data: `data/practice/practice.json` rewritten (7 levels, 31 focuses with rating lists, contact skills, rep plans, rep tags, scout look, fatigue states, participation, extra work, grade, development references, presets incl. bye and camp, AI rules, rust words); `data/health/health.json` (fatigue, wear by group, injury chance, travel loads, out of shape); rules `practice` group (14 / 11 in weeks 1-11 / 1 a week / 1 double week / 180 + 30 minutes / 5 acclimation days / 4 bye days off); facilities `strength` = the weight room (lifting wear).
- Code: practice.cpp rebuilt around a day of three blocks (`run_day`, `run_session`, `run_extra`), shared by the season weeks (`practice_week`, byes included), camp (`practice_daily`, day by day) and the planner (`plan_practice_week`, `check_practice_plan`, `practice_limits_line`); participation, practice groups, rep plans, the weekly practice grade, out of shape (`training_camp_start`), the season summary for the soak. health.cpp: `injury_weight`, `prevention_mult`, `toughness_mult`, `recovery_staff`, `medical_centre_mult`, `health_daily` (the offseason), wear by group. Development reads practice only through `practice_growth()` (per area, per rating, wear's physical cost): the weekly step can plug into the same units.
- Viewer: Practice tab rebuilt (limits bar, 7 x 3 week grid, rep plan, participation, extra work, grades, fatigue / wear / rust words and chart); the injury report shows Wed / Thu / Fri participation. SCHEMA.md updated.
- Tests: test_practice.cpp rewritten (8 cases: limits, a week's training by level and focus, rep plans and participation, extra work and coach load, the growth interface, wear and injury weight, rust, a full season). 194 mgmt tests pass; CTest 6/6.
- Soak: 11 new checks (practice and wear). 10 and 20 seasons: 0 FAIL; all new checks ok except WR peak wear 0.30 at the edge (20 seasons). Cap use at week 1 is lower late in the 20-season run (81.5 % last 5, was 88.9 %): a no-wear-cost variant dips the same way (81-84 % in 2039-43, 88 % by 2046), and the old run dipped too (83-88 % in 2040-44), so it is the run's own late dip, not practice; watch. That variant also showed a latent cap-compliance gap: one team $0.9M over the cap for 38 days in April-May 2040 (not in the real runs).
- Not built (later or other sessions): the in-game energy model (sim hand-off), joint practices (#19), the short-week preset (all of a week's games share one date), the practice duty holders (04 A4), UI levers (rep tags and group moves are data only), the offseason programme's per-phase levels (still the yearly lump), career load's effects.
- Follow-up (#198, Rob): `practice.fullPadsPerDay` 1 in the rules: never two padded practices on one day, in season or camp; shown in the limits bar. Rob's notes for later: the practice runner and scout-team holder switch to the A4 duties when the staff loop (group 8) builds them; the weekly grade gains scheme understanding and randomness with #3 / #26 and #31; weight-room growth (progression.md 5e) comes with the progression rebuild unless Rob wants it now.

### #28 / #19 / #33 / #31 — Practice reports, joint practices, injury impact (build-now parts), consistency (design session brief at Rob's request, 2026-11-19; inferences #199-214)
- #31: the development randomness slider is gone (rules, code, soak, tests). The yearly growth / decline noise stays as data until the weekly rewrite.
- #33 (build-now parts): 35 injury types in `data/health/health.json` (share, games-out outcomes, primary and secondary ratings, potential factor for later, re-injury multiplier), position rates and leanings, tiers (Minor 0-1 ... Major 17+), injury rust (+0.1 / 0.2 / 0.3), rust in the injury chance, re-injury by type (x1.5 when rushed), knocks (0 games) logged apart, the cliff as a Severe / Major chance (at most twice), proneness and healing over a career, injured prospects (current, history, concussions; lowest certainty on boards), playing hurt (Minor freely, Moderate once cleared, Serious never; the dip softened by toughness; aggravation 20 / 35 %; the head coach's policy or the user's Friday call: play / limited snaps / sit; a call against his wish is a mood reason). Owed losses, the recovery multiplier and potential loss wait for the progression rebuild; today's permanent loss stays from Severe on the type's ratings.
- #28: the practice-reports duty per side (`reports.cpp`): holders, load and capacity (implied load for A4's unbuilt duties), stretch, the AI's layout, uncovered at 75 % by the practice runner, special teams by the STC; one own-player band formula narrowing weekly by exposure (stored per player); the centre error and the shown practice grade with the 4-block meter (growth still reads the true grade); weekly notes at the Friday stop (notable flagged) and full evaluations at camp's end, the bye, season end or on request; the head-coach share and the scouting blend are gone; #25 3b potential floor 6 and band offset.
- #19: joint practices in camp: rules (2 partners x 2 days, host one, national tier), booking at camp opening (delegated to the head coach; AI the same), the joint session (growth and injury x1.1, install 0.4, exposure x1.25), the visitor's travel, scuffles and brawls (mood, news), partner scouting credit; the planner refuses a joint session in season.
- Viewer: Practice tab gains the report duty, the Friday notes, full evaluations and the joint-practice card; the injury report shows type, tier and the playing-hurt call; "Hurt now" shows tier, limited snaps and his wish. SCHEMA.md updated.
- Tests: test_health rewritten for types, tiers, the draw, cliff and proneness, playing hurt, prospects; new test_reports.cpp (the duty, the band formula, a camp and season, joint rules and camp, potential bands). 203 mgmt tests pass.
- Soak: 13 new checks (injuries, joint, reports). 10 seasons: 0 FAIL; new watches only at edges (see the review notes).
- Not built (later or other sessions): owed losses / recovery / potential loss (progression rebuild), concussion losses, the doctor's notes on potential loss, band reopening on injury (#25's per-rating bands), the A4 staff loop (other duties, burnout), staff mood, coach relationships, preseason games, travel cost, a code-of-conduct fine for scuffles, a load for evaluations on request, cross-team relationships from joint practices (#5).

