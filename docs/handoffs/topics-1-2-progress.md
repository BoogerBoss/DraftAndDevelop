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
