# Topics 1–2 implementation — progress log

_Branch `mgmt/topics-1-2`, worktree `E:\football\.claude\worktrees\topics-1-2`. Brief:
[topics-1-2-implementation.md](topics-1-2-implementation.md). Inferences:
[topics-1-2-inferences.md](topics-1-2-inferences.md)._

## How to build and test (worktree)
```
cmake -S . -B build/all -G "Visual Studio 17 2022" -A x64 -DFETCHCONTENT_SOURCE_DIR_DOCTEST=E:/football/build/all/_deps/doctest-src -DFETCHCONTENT_SOURCE_DIR_RAYLIB=E:/football/build/all/_deps/raylib-src
cmake --build build/all --config Release --target footballmgmt_tests league
build/all/mgmt/Release/footballmgmt_tests.exe
```
(The two `FETCHCONTENT_SOURCE_DIR_*` flags just reuse downloads from the main tree; without them CMake
downloads doctest and raylib itself.)

## Milestones

### MG1 — Library skeleton ✅
- `mgmt/` (CMake library `footballmgmt`, doctest tests `footballmgmt_tests`), `tools/league/`
  (`league.exe`), `data/` (README + `format.json`). Root `CMakeLists.txt`: two `add_subdirectory` lines.
- nlohmann/json via FetchContent; `DataDir` loader (comments allowed, `extends` + deep merge, error
  lists); `Rng` (PCG32 wrapper) and `KeyedNoise`.
- Tests: 5 cases, all pass.
- Next: MG2 rules data.

### MG2 — Rules data ✅
- `data/rules/classic-pro.json` (every rule group from T1 #20 + sliders), `data/rules/modern-pro.json`
  (`extends` classic, lists only differences). `fmgmt::Rules` typed struct + `load_rules` (preset +
  overrides) with validation that lists every problem (ranges, options, unknown keys) and `rules_diff`.
- `docs/handoffs/sim-integration-notes.md` started (rules section).
- Tests: 10 cases, all pass.
- Next: MG3 league data (cities, 32 teams, alignment, travel tiers, configs incl. stage4-8).

### MG3 — League data ✅
- `data/league/`: `league.json`, `cities.json` (32 cities: region, lat/long, UTC offset, altitude,
  climate, cold flag, December high, market L/M/S + 1–5, tax), `teams.json` (32 teams: names, hex
  colours, founding, identity, rival, logo concept, stadium name / naming / roof / surface / capacity),
  `travel-tiers.json`, `schedule.json` (rotation formula + schedule rules), `configs/default-32.json`
  and `configs/stage4-8.json` (alignment, rules preset + overrides, schedule overrides).
- `fmgmt::League` + `load_league(dir, config)`: validates cities, teams, colours, alignment, travel
  tiers, schedule settings and that the playoff shape fits the alignment.
- Tests: 15 cases, all pass.
- Next: MG4 schedule generator.

### MG4 — Schedule ✅
- `fmgmt::make_schedule(league, season, lastFinish, rng)` + `check_schedule` (independent rule check).
  Rotation formula for 2×4×4 / 16 games (parts in `data/league/schedule.json`), balanced generator
  otherwise (8-team: double round robin, no bye; tested also on 9 and 24 teams).
- Week solver: constructive division-level plan (rotation) or Kempe-chain colouring (balanced), then a
  clash-free repair for byes and transatlantic trips. Each game carries travel km, tier and the
  transatlantic flag.
- Tests: 24 cases, all pass (whole suite 0.1 s). Robustness: 12 consecutive seasons all clean.
- **Viewer note for MG14:** the Schedule tab's back-to-back check counts any two transatlantic games in
  a row (home or away); the rule is about the team's own away trips — fix in `views.js`.
- Next: MG5 standings, tiebreakers, playoffs.

### MG5 — Standings and playoffs ✅
- `data/league/tiebreakers.json` (steps, labels, division and wild-card chains, common-games minimums);
  playoff round names in `data/league/league.json`.
- `compute_standings` → records, division ranks with "why" text, seeds per conference with a
  plain-English `seedReason` naming the tiebreaker step; `run_playoffs` → reseeded bracket, byes,
  neutral-site World Championship (also works for the 8-team league and a one-conference league).
- Tests: 32 cases, all pass — 2-team, 3-team (two different paths) and 4-team ties, coin toss
  determinism, wild-card cut-to-one-per-division, bracket shape and reseeding.
- Next: MG6 calendar.

### MG6 — Calendar ✅
- `data/league/calendar.json`: 12 phases in design order, stop counts (fixed or from rules / schedule /
  bracket), decision flags, the trade-deadline event, start phase. `fmgmt::Calendar`: `next`,
  `sim_to_next_decision` (with optional custom decision rule and per-stop callback), labels.
- Tests: 36 cases, all pass.
- Next: MG7 season runner with placeholder results + first season report.

### MG7 — Season runner ✅
- `data/league/placeholder-results.json`; `SeasonRunner` drives the calendar (schedule at the start of
  the regular season, a week of games per stop, standings after the last week, bracket at the playoffs,
  `onStop` hook for later systems), `play_full_season` one-call version, `season_hash`.
- `league.exe --out <dir> --seed N --config default-32|stage4-8` writes `season.md` (standings with tie
  notes, seeds and why, bracket, schedule rule check), `standings.csv`, `schedule.csv`.
- Tests: 41 cases, all pass (runner = one-call version; stepping styles agree; score sanity; 3 seasons in
  a row use last season's finish).
- Fixed on the way: scripted edits through PowerShell 5.1 `Get-Content -Raw` had double-encoded a few
  non-ASCII characters in `league.cpp`, `standings.cpp`, `test_standings.cpp`; repaired. Scripted edits
  now use `[IO.File]::ReadAllText` (UTF-8).
- Next: MG8 player model.

### MG8 — Player model ✅
- `data/players/`: `ratings.json` (77 ratings, juke / pass block / run block composites, 11 hidden,
  15 tendencies, 9 traits, proficiency-scaled set), `positions.json` (12 groups, 40 roles with weights,
  archetype profiles, 6 ages per group, body and physical profiles, proficiency floors),
  `personality.json`, `preferences.json`, `development-archetypes.json`, `prospect-types.json`.
- `fmgmt::PlayerDefs` (validated), `fmgmt::Player`, role overall with proficiency scaling, headline
  overall, composites, archetype and personality-label derivation, `truth_hash`.
- `sim-integration-notes.md` section 2: how `CarrierRatings`, `TacklerRatings`, `LinemanRatings`,
  `SkillRatings`, `QbRatings` map onto the full model.
- Tests: 47 cases, all pass.
- Next: MG9 player generator + name / hometown / college lists + draft class report.

### MG9 — Player generator ✅
- `data/players/generator.json` (roster shape, depth roles, talent and age spreads, rating generation,
  tendency links, draft-class curve, guardrails, college prestige), `data/players/names/` (names +
  international pools, hometowns, colleges, blocklist).
- `PlayerGenerator::make` (target-overall calibration through the role weights, prospect-type recipes,
  personality recipe, preferences, ages, identity), `roster` (53 + 16), `draft_class` (quotas, guardrail
  retries), `check_class`.
- Report tool now also writes `draft-class.md` / `draft-class.csv` (the truth: guardrails, histogram,
  mixes, top 60).
- Tests: 53 cases, all pass. Seed 2027 class: 280 prospects, 3.6 % international, 15 with potential 85+.
- Next: MG10 development model + 10-season soak.

### MG10 — Development ✅
- `data/players/development.json`; `develop_one_year` (natural growth to the area peak, practice /
  playing time, tiny pre-end decline, steep post-end decline, personality / coaching / environment
  inputs, out-of-league and missed-season multipliers, proficiency gains and decay), `apply_injury`,
  `retirement_chance`, `guardrail_curve`.
- `LeagueState` + `generate_league` (rosters + class), depth charts, snap shares, team strength;
  `run_soak` (10 seasons of games, development, retirement, placeholder draft and roster rebuilds,
  tracked players, 11 stat-sanity checks).
- Report tool writes `development.md`. Seed 2027: all 11 checks pass; guardrail rookie 98.7 at 26;
  first class +8.9 median over 4 years.
- **Known gap:** the league's mean age settles near 28.4 (real pro leagues ~26.5) because roster turnover
  uses placeholder logic (no contracts / FA market yet). The check allows up to 28.5.
- Tests: 61 cases, all pass.
- Next: MG11 fog and scouting.

### MG11 — Fog and scouting ✅
- `data/fog/fog.json` (letter scale, noise / band / reveal / confidence numbers, verdict cutoffs and
  words, potential minimum widths, starting knowledge, coverage per week, bias types and size, public
  board noise, note rules, trend words).
- `fmgmt::assess` (one team's view of one player: % scouted, verdict + history, area grades, archetype
  and personality guesses, overall / potential bands, letters with confidence or number bands, notes,
  trend), `bias_shift`, `public_board`, `director_board`.
- Tests: 71 cases, all pass — truth hash unchanged after assessing everyone; no verdict under 25 %;
  narrowing verdicts; more % = more letters and smaller error; elite scouts ~half the error of poor
  ones at equal confidence; minimum potential widths; exact practice reports for own veterans; bias
  only on overall grades; boards.
- Next: MG12 staff (24 ratings, role map, generator, assignments → reports).

### MG12 — Staff ✅
- `data/staff/staff.json` (24 ratings, the P9b map for 16 roles, v1 team staff, generator, scout grades,
  assignment budgets, practice-report writers). `StaffDefs`, `Staff`, `role_fit`, `scout_skills`,
  `generate_team_staff`; `add_staff` on a league.
- `scouting.h`: `make_assignments` (weeks per scout on prospects / pros) and `build_team_knowledge`
  (prospects from scouting, own players from practice reports, watched pros; director's board).
- Tests: 76 cases, all pass (elite scouting staff ranks the class about twice as truly as a poor one).
- Next: MG13 league generator + all reports + JSON export (V1, V2) + schema doc + determinism test.

### MG13 — League generator + reports + JSON export ✅
- `build_league_report` (league + staff + 2027 season with roster strength + public board +
  assignments + every team's knowledge + the soak) and `export_json` / `write_json_files` (V1: every
  file of SCHEMA.md, keys added and documented there, floats to 1 decimal).
- `league.exe --out DIR --seed N [--config|--teams] [--fog-teams N] [--no-viewer] [--soak-seasons N]`
  writes all Markdown / CSV reports, `json/`, and `index.html` (viewer built in C++).
- V2 tests (`test_export.cpp`): byte-identical JSON per seed, different seeds differ, truth hash
  unchanged by exporting, ids and references valid, no truth keys in fog files, 8-team export.
- CTest (`ctest --test-dir build/all/tools/league -C Release`): generate + `check_contract.py` for both
  configurations (+ `check_viewer.py`, skipped without Edge). Seed 2027: 29,394 contract checks pass.
- Default run: 2.4 s; JSON 14.5 MB; index.html 14.5 MB.
- Tests: 80 doctest cases + 6 CTest checks, all pass.
- Next: MG14 viewer on real data (letter scale from the export, schedule rule fix, retired years,
  Canada as international), check_viewer on both configs, screenshots, commit the default reports.
