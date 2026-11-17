# Topics 3–6 implementation — progress log

_Branch `mgmt/topics-3-6` (from `mgmt/topics-1-2` at MG15R `12050ed`), worktree
`E:\football\.claude\worktrees\topics-1-2`. Brief: `docs/handoffs/topics-3-6-implementation.md`.
Inferences: [topics-3-6-inferences.md](topics-3-6-inferences.md)._

## How to build, test and regenerate

```
cmake --build build/all --config Release
build\all\mgmt\Release\footballmgmt_tests.exe
build\all\tools\league\Release\league.exe --out docs\reports --seed 2027
ctest --test-dir build\all\tools\league -C Release
```
`league.exe --franchise-years N` (default 3) runs the franchise simulation N league years day by day;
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
