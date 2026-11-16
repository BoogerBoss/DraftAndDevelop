# Report JSON — the viewer contract (schema version 1)

The report tool (`tools/league`) writes these files to `docs/reports/json/`. The viewer
(`docs/reports/index.html`) reads only these. Later, an interactive tool and the Unreal UI may read
them too, so **keys are stable**: add fields freely, but renaming or removing one means bumping
`schemaVersion` and updating the viewer.

Until the C++ library exists, `tools/league/viewer/sample/make_sample.py` writes **sample** files in
this exact shape (marked `"sample": true`). `tools/league/viewer/check_contract.py` checks any set of
files against this document — the C++ export must pass it too.

## Rules for every file
- UTF-8 JSON, no wall-clock values (dates are league dates), so the same seed gives **byte-identical
  files**.
- Ids are short strings: teams `NY`, players `P00001`, staff `S0001`, games `G001`. Every id that a
  file refers to exists in the file that owns it.
- Rating scales: player ratings **0–99**; hidden ratings **1–99**; personality traits, preference
  importance and staff ratings **1–20**; proficiency **1–100**.
- **Truth and fog never share a file.** `players.json` and `staff.json` hold the truth;
  `knowledge/<team>.json` holds only what that team believes. The viewer puts them side by side.

Each file starts with a `meta` block:

| Field | Meaning |
|---|---|
| `schemaVersion` | `1` |
| `kind` | `league`, `schedule`, `season`, `players`, `knowledge`, `boards`, `development` or `staff` |
| `sample` | `true` for sample data, `false` for the real generator |
| `seed` | the seed used |
| `config` | the league configuration name, e.g. `default-32` or `stage4-8` |
| `league`, `season`, `phase` | league name, season year, calendar phase when written |
| `note` | optional plain-English note (shown in the viewer) |

## league.json
- `conferences[]`: `id`, `name`, `divisions[]` (`id`, `name`, `teams[]` = team ids in order).
- `teams[]`: `id`, `city`, `name`, `fullName`, `abbrev`, `colours {primary, secondary}` (hex),
  `cityId`, `conferenceId`, `divisionId`, `founded`, `identity`, `rivalId`,
  `stadium {name, naming: local|sponsor, roof: open|canopy|retractable|dome, surface, capacity}`.
- `cities[]`: `id`, `name`, `country`, `lat`, `lon`, `utcOffset` (hours, winter), `altitudeM`,
  `climate`, `market` (1 small – 5 huge), `tax` (low | medium | high).
- `travelTiers[]`: `id`, `name`, `maxKm` (`null` = no upper limit).

## schedule.json
- `weeks`: number of regular-season weeks.
- `games[]`: `id`, `week`, `home`, `away`, `neutral`, `travelKm` (for the away team), `travelTier`,
  `transatlantic` (the trip crosses the Atlantic).
- `byes`: team id → bye week.

## season.json
- `results[]`: `gameId`, `homeScore`, `awayScore` (placeholder results until the 11v11 sim exists).
- `standings[]`: `teamId`, `w`, `l`, `t`, `pf`, `pa`, `divRecord`, `divRank`; playoff teams also have
  `seed` and `seedReason` (plain English, naming the tiebreaker step that decided it).
- `teamStrength`: team id → the number that drove placeholder results.
- `playoffs`: `rounds[]` (`round`, `conference` or `null`, `games[]` with `home`, `away`,
  `homeScore`, `awayScore`, `neutral`, `winner`, optional `site`) and `champion`.

## players.json (truth)
- `ratingDefs[]`: `key`, `label`, `group`, `groupLabel`, `scale`; derived ratings (juke, pass block,
  run block) have `derived: true` and `from[]`.
- `hiddenDefs[]`, `tendencyDefs[]` (`key`, `label`, `low`, `high` = what each end means),
  `traitDefs[]`.
- `groups`: group → `roles[]`, `archetypes[]`, `defaultAges {peak, regression}`.
- `players[]`:

| Field | Meaning |
|---|---|
| `id`, `name`, `age`, `hometown`, `country`, `college` | identity |
| `teamId` | team id, or `null` for draft prospects and free agents |
| `status` | `roster`, `practice_squad`, `draft_prospect`, `free_agent` |
| `group`, `position` | position group and primary role |
| `body` | `heightIn`, `weightLb`, `armIn`, `handIn` |
| `ratings` | every visible rating key → 0–99 |
| `derived` | `juke`, `pass_block`, `run_block` |
| `hidden` | every hidden rating key → 1–99 (incl. `potential`) |
| `tendencies` | tendency key → 0–99 (0 = the `low` end) |
| `proficiency` | role → 1–100 |
| `roleOverall`, `bestRole`, `overall` | overall per role; headline = best role |
| `archetype`, `personalityArchetype` | derived labels |
| `personality` | trait → 1–20 |
| `preferences[]` | `key`, `direction` (1 wants it, -1 avoids it), `importance` 1–20 |
| `ages` | `physical`, `technical`, `mental` → `{peak, end}` (the 6 ages) |
| `developmentArchetype` | hidden development archetype |
| `prospectType` | `{profile, type}` — visible profile and hidden type |

## knowledge/&lt;teamId&gt;.json (one team's fog)
- `teamId`, `detail`: `full` (every rating) or `summary` (verdicts and bands only — written for all
  teams; `full` only for the teams chosen with `--fog-teams`, default 3).
- `players[]`, one per player that team knows about:

| Field | Meaning |
|---|---|
| `playerId`, `pctScouted` (0–100), `source` (`scouting` or `practice`), `scoutId` | |
| `verdict` | word verdict (`null` under 25 % scouted): draft terms for prospects, role terms for pros |
| `verdictHistory[]` | `atPct`, `verdict` — how the verdict narrowed |
| `archetypeGuess`, `personalityGuess` | staff's best guess (absent / `null` when unknown) |
| `areaGrades` | `athleticism`, `technical`, `mental` → letter |
| `overallBand` | `[lo, hi]` or `null` |
| `potentialBand` | `[lo, hi]`; `[1, 99]` when unscouted; never narrower than the age minimum |
| `letters` (full, prospects) | rating key → `{grade: F…A+, confidence: 0–1}`; missing key = "?" |
| `bands` (full, pros) | rating key → `[lo, hi]`; missing key = "???" |
| `notes[]` (full) | `text`, `source` (`scout` / `medical` / `coach`), `staffId` |
| `trend` (full, pros) | Rising fast · Rising · Steady · Stalled · Declining |

## boards.json
- `consensus[]`: `rank`, `playerId` — the public board.
- `directors`: team id → `[{rank, playerId}]` — that team's director's board.

## development.json
- `seasons[]`: the soak seasons.
- `tracked[]`: `playerId`, `name`, `group`, `developmentArchetype`, `guardrail` (true for the
  99-acceleration test player), `years[]` (`season`, `age`, `overall`, `physical`, `technical`,
  `mental`, `snaps`, optional `acceleration`).
- `sanity[]`: `check`, `value`, `min`, `max`, `pass`.

## staff.json (truth)
- `ratingDefs[]`: the 24 ratings with `group` (scouting / coaching / medical / business).
- `roles`: role → `{primary[], secondary[]}` (the P9b map).
- `staff[]`: `id`, `name`, `teamId`, `role`, `age`, `ratings`, `roleFit` (role → 1–20), `personality`,
  `ages {peak, end}`, `scoutGrade`, `positionExpertise[]`, `bias` (hidden, scouts only).
- `assignments[]`: `scoutId`, `teamId`, `playerId`, `weeks`.
