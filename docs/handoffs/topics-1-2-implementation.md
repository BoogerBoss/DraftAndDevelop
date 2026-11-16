# Handoff — implement management Topics 1 and 2 (v1)

_Written 2026-11-16 for an autonomous Claude Code run. Read this whole file, then `CLAUDE.md`,
`docs/HANDOFF.md`, `docs/design/01-league-and-world.md` and `docs/design/02-people.md`._

## 1. Goal
Build the **v1 scope** of design Topic 1 (League and world) and Topic 2 (People) as a **headless C++
management library with tests and a command-line report tool**, working through the milestones in
section 5 **without stopping for questions**. Wherever the design is silent or ambiguous, **make a
reasonable choice, log it in the inference log (section 7), and keep going.**

Rob does not read C++. He reviews by running the report tool and reading its output, the test
results, and the inference log. Make those three things clear and readable.

## 2. Sources of truth (in priority order)
1. The **"Pass 3 — final review and v1 scope"** sections of the two design docs (what is in v1).
2. The **Pass 2** sections of the same docs (the detailed decisions).
3. The pass 1 decision tables of the same docs.
4. `docs/HANDOFF.md` (architecture, stages, working agreement) and `CLAUDE.md` (rules, commands).
Later sections override earlier ones; where two docs disagree, follow the more recent decision and log
it. Cross-topic references (Topics 3–8) are context only — don't build them.

## 3. Scope

### In scope (v1, headless)
- **Topic 1:** rules data with **Classic pro** and **Modern pro** presets (data + loader +
  validation); cities (climate, altitude, time zone, lat/long for travel, country, market size, tax
  level), the **default 32 teams** (names, colours, stadiums with roof / surface / capacity, founding
  year, identity line, rival), the 2 × 4 × 4 alignment; **schedule generator** (pro rotation formula,
  16 games + bye, no back-to-back transatlantic trips); **standings, pro-style tiebreakers, 12-team
  playoff bracket** (top 2 seeds bye, neutral-site World Championship); **calendar / phases state
  machine** with "sim to next decision"; **travel tiers** (data); a **season runner** that plays a
  full season + playoffs using **placeholder game results** (seeded, driven by team strength) until
  the real 11v11 sim exists. The 8-team stage-4 league must be just another configuration.
- **Topic 2:** the full **player model** (body measurables, all visible ratings incl. the juke
  breakdown, hidden ratings, 15 tendencies, position proficiency per role, roles and archetypes with
  archetype derivation, 9 personality traits, preferences with direction + 1–20 importance, 6 ages =
  peak and peak end for physical / technical / mental, development archetype, hidden prospect type);
  the **player generator** (prospect-type recipes, a couple of example personality archetypes as
  recipes, guardrails / class spread, ~3–5 % international, names / hometowns / fictional colleges
  as data lists); the **development model** (growth and decline every year from day one, per-area
  ages, playing time / coaching / personality / environment inputs, the early-decline guardrail,
  injury regression hook); the **fog / knowledge layer** (per-team % scouted, seasonal bands,
  prospect letter grades with confidence, pro number bands with "???", verdicts that narrow,
  potential band with minimum width for young players, scout notes, the two boards — public
  consensus and director's board — practice reports); the **staff model** (24 shared ratings in
  Scouting / Coaching / Medical / Business, the role → ratings map P9b, personality, preferences,
  potential / ages) and a staff generator; scouting assignments producing reports.
- A **league generator** that builds a full league: 32 teams with generated rosters (53 + practice
  squad), staff for the stage 4–5 roles (head coach, coordinators, GM, scouts) and a draft class.
- A **report tool** (`tools/league`) that writes readable Markdown / CSV reports to
  `docs/reports/` (league, a team, a draft class with scouting views, a season's standings and
  playoffs, a 10-season development soak summary).
- A **report viewer**: the report tool also writes **JSON for every report** (`docs/reports/json/`)
  and one **self-contained `docs/reports/index.html`** that Rob opens by double-clicking — no server,
  no install, no external scripts or fonts, works offline. It shows the league map, schedule grid,
  standings + bracket, player and staff cards, draft-class charts, the two boards, development curves
  and — most important — the **fog overlay: true ratings vs. what a chosen team sees**. It is a
  developer / review tool, not the game UI. Steps in section 10.

### Out of scope (don't build)
- Anything in **Unreal** (no UI, no `unreal/` changes).
- **Wiring rules or ratings into the sim.** The sim (`sim/`) belongs to another session. Instead,
  write `docs/handoffs/sim-integration-notes.md` describing the `Rules` and ratings interfaces the sim
  should read, and how the sim's current per-drill rating structs (`CarrierRatings`,
  `TacklerRatings`, `LinemanRatings`, `SkillRatings`, `QbRatings`) map onto the full player model.
- The **set history** (1946–2026) tool, alternates / city swaps, logos, the College preset, mentors,
  personality drift toward coaches, contracts / negotiation / FA / trades (Topic 3), business
  (Topic 6), storyteller (Topic 5).

## 4. Architecture and rules
- New library **`mgmt/`** next to `sim/`: pure C++20, CMake, doctest, same style as `sim/`
  (`mgmt/include/footballmgmt/…`, `mgmt/src/…`, `mgmt/tests/…`). **No Unreal headers.**
- `mgmt` may use the sim's **RNG (PCG32)** for determinism; don't otherwise depend on sim internals.
  Every generator and the season runner take a seed; same seed → same output (test it with hashes).
- **Data-first.** Everything structural lives in data files under **`data/`** (rules presets,
  cities, teams, alignment, travel tiers, name / hometown / college lists, rating definitions, role
  weights, prospect-type and archetype recipes, position default ages). Pick the format (JSON is the
  likely choice; SQLite later per HANDOFF) and log the choice. Third-party code via CMake
  FetchContent as release archives, like doctest / raylib.
- **The fog is a separate knowledge layer** per team; nothing in it may change true ratings.
- **Shared files:** the only change allowed outside `mgmt/`, `data/`, `tools/league/`, `docs/` is
  adding `add_subdirectory(mgmt)` and `add_subdirectory(tools/league)` to the root `CMakeLists.txt`.
- Follow `CLAUDE.md` (commands, determinism rules, tests for every feature).
- **Viewer rules:** viewer sources live in `tools/league/viewer/` (HTML template, vanilla JS, CSS —
  no frameworks, no CDN, charts drawn as inline SVG by small hand-written helpers). The report tool
  inlines them plus the data into `index.html`. The **JSON export is a contract** (it will later feed
  an interactive tool and the Unreal UI): every file carries `"schemaVersion"`, keys are stable,
  documented in `docs/reports/json/SCHEMA.md`. The export is the only place truth and fog sit side by
  side; the viewer only reads it.

## 5. Milestones (in order; each ends green: builds, all tests pass)
| # | Milestone | Done when |
|---|---|---|
| MG1 | Library skeleton | `mgmt/` + `tools/league/` build; data loading works; first tests pass |
| MG2 | Rules data | `Rules` object; Classic pro + Modern pro presets as data; validation tests; `sim-integration-notes.md` started |
| MG3 | League data | Cities, 32 teams, stadiums, alignment, travel tiers, market / tax data load and validate; 8-team config works |
| MG4 | Schedule | Rotation-formula generator; tests: 16 games, division twice, one bye, no back-to-back transatlantic, balanced fallback for odd sizes |
| MG5 | Standings and playoffs | Tiebreaker chain as data; 12-team bracket with 2 byes; tests incl. multi-way ties |
| MG6 | Calendar | Year phases as a state machine; sim to next decision; tests |
| MG7 | Season runner | Full season + playoffs with placeholder results; deterministic; report written |
| MG8 | Player model | All rating groups, hidden ratings, tendencies, proficiency, roles, archetype derivation, personality, preferences, 6 ages, development archetype, prospect type; tests |
| MG9 | Player generator | Prospect-type and personality-archetype recipes; class spread guardrails; name / hometown / college lists; draft class report |
| MG10 | Development | Yearly growth / decline per area; inputs; early-decline guardrail test (99-acceleration rookie ≥ ~97 at 26); 10-season soak with stat-sanity checks |
| MG11 | Fog and scouting | % scouted, bands, letter grades + confidence, pro bands + "???", narrowing verdicts, potential minimum width, scout notes, two boards, practice reports; tests that the fog never touches true ratings |
| MG12 | Staff | 24 ratings, role map, generator, scouting assignments driving reports; tests |
| MG13 | League generator + reports | One command builds a full league and writes all reports to `docs/reports/`, plus the JSON export (section 10, steps V1–V2) with schema doc and determinism test |
| MG14 | Report viewer on real data | `docs/reports/index.html` (built from the real export) opens offline and shows every view in section 10 incl. the true-vs-fog overlay for any team; automated check passes; screenshots of each view in `docs/reports/screenshots/` |

If a milestone gets stuck (tests won't pass after a real effort), log it in the progress log with
what's failing, make the smallest safe choice, and move on. Don't silently skip.

## 6. Git
- Work in a **separate git worktree on branch `mgmt/topics-1-2`** so you never touch the other
  session's uncommitted files in the main working tree. **The branch and worktree already exist** at
  `E:\football\.claude\worktrees\topics-1-2` (ignored locally through `.git/info/exclude`) — reuse
  them; don't create a second branch.
- **Rob authorises commits for this run:** commit at the end of each milestone on that branch
  (message style: `MGn: <what>`, ending with the Co-Authored-By line from the session). **Never push,
  never merge into `main`, never rewrite history.** Merging is Rob's call.
- Never commit build output.

## 7. Inference log — `docs/handoffs/topics-1-2-inferences.md`
Every time the design doesn't decide something and you do, add a row:

| # | Milestone | Question | Choice made | Why | Design ref | Easy to change? (data / code) |
|---|---|---|---|---|---|---|

Expect many (numbers, formulas, scales, file formats, default values). Prefer choices that live in
data so Rob can change them without code. Flag any choice you think Rob would disagree with.

## 8. Progress log — `docs/handoffs/topics-1-2-progress.md`
After each milestone: what was built, test count, commit hash, anything skipped or failing, and the
exact next step — so a fresh session can resume if this one runs out of context.

## 9. Finish
When MG14 is done (or everything left is blocked), write a short summary at the top of the progress
log: what works, how Rob runs the report tool (exact commands), **how he opens the viewer** (one
double-click on `docs/reports/index.html`, and which view to look at first), what's in
`docs/reports/`, the top 10 inferences he should review, and known gaps.

## 10. Report viewer — implementation steps
Do V1–V2 in MG13 and V8 plus the real-data review in MG14. Log every choice (sizes, colours, which teams get full fog) in
the inference log.

**Already done before this run (2026-11-16, commits on `mgmt/topics-1-2`): the whole viewer works
on sample data. Steps V3–V7 are finished, V1, V2 and V8 are partly done. Build on it; don't redo it.**

| Piece | Status |
|---|---|
| `docs/reports/json/SCHEMA.md` | **The JSON contract. The C++ export must match it exactly.** |
| `tools/league/viewer/sample/make_sample.py` | Sample JSON in the contract shape (`"sample": true`), `--config default-32` or `stage4-8`. Placeholder numbers, not the model; its schedule deliberately ignores the rotation formula and the transatlantic rule. |
| `tools/league/viewer/check_contract.py` | Checks any JSON folder against the contract (ids, ranges, 15 tendencies / 9 traits / 24 staff ratings, no truth fields in fog files, potential-band minimum width, no verdict under 25 %, `--determinism` for the sample). |
| `template.html`, `viewer.css`, `viewer.js`, `charts.js` | V3 shell (header with league date, hash-routed tabs, light / dark / auto, sortable `UI.table`, `#status`), V4 chart helpers and the Chart kit tab. |
| `tools/league/viewer/views.js` | **V5 done:** all nine views from the table below, working on both the 32- and 8-team sample. |
| V6 | Done (`#status` `data-ok`, set per view, `window.onerror`). |
| `tools/league/viewer/check_viewer.py` | **V7 done:** no external references, every data block parses, each tab renders `data-ok="1"` in headless Edge, one screenshot per tab (`--shots`). |
| `tools/league/viewer/build_viewer.py` | Inlines template + CSS + JS (`charts.js`, `viewer.js`, `views.js`) + every JSON into one `index.html`. |

**What this run still owns:**
1. **V1** — the C++ export in `tools/league` writing `docs/reports/json/` exactly to SCHEMA.md, from
   the real `mgmt/` model. Where the real model has fields the contract lacks, add them (keys may be
   added, never renamed) and update SCHEMA.md.
2. **V2** — doctest: same seed → byte-identical JSON; exporting knowledge never changes the true
   model (hash before / after). Register `check_contract.py <json dir>` as a CTest test (Python found →
   test; otherwise document the command).
3. **V8** — report-tool options `league --out docs/reports --seed N [--config default-32|stage4-8]
   [--fog-teams 3] [--no-viewer]`; the tool runs `build_viewer.py` (or does the same three marker
   replacements in C++; log which) and both configs must pass `check_viewer.py`. Register
   `check_viewer.py docs/reports/index.html` as a CTest test (skips if Edge is missing).
4. **Review on real data.** Open every tab with the real export, fix what the sample hid, and look
   at what the checks now say (the Schedule tab checks division-twice, one bye and no back-to-back
   transatlantic trips; the Development tab shows the stat-sanity table).
5. **Letter scale.** The Fog tab compares a scout's letter with the true value using a scale that is
   currently a constant in `views.js` (F below 40, then one step per 5 points). Export the real scale
   in the contract (e.g. `players.json` → `letterScale`) and read it from there.
6. Commit the default-seed reports, as V8 below says.

The header shows the **league date** (season and phase), never the wall-clock date, so output stays
byte-identical for a seed.
**V1 — JSON export (C++, in `tools/league`).**
- Use the same JSON library chosen for data loading (e.g. nlohmann/json via FetchContent).
- Write to `docs/reports/json/`, each file with `"schemaVersion": 1`, the seed and the league config:
  - `league.json` — config name, conferences / divisions, teams (id, name, colours, city, lat/long,
    time zone, market, tax, stadium, rival), travel tiers.
  - `schedule.json` — per week per team: opponent, home/away, bye, neutral site, travel tier,
    transatlantic flag.
  - `season.json` — final standings, **which tiebreaker step decided each seeding**, bracket with
    every result, placeholder game scores.
  - `players.json` — every player's **true** model: measurables, all ratings, hidden ratings,
    tendencies, proficiency, role / archetype, personality, preferences, 6 ages, development and
    prospect type; plus draft class. Ids are stable.
  - `knowledge/<teamId>.json` — that team's fog view: % scouted, per-player bands / letter grade +
    confidence / pro bands with "???", potential band, verdict history, scout notes, its director's
    board. **Full per-rating fog for a limited set of teams** (default: 3, set by `--fog-teams`, all
    teams for the draft-class summary only) to keep size sane; log the choice.
  - `boards.json` — public consensus board and each exported team's director's board.
  - `development.json` — the 10-season soak: per tracked player per year, overall and per-area
    (physical / technical / mental) values, playing time, inputs; the early-decline test player marked.
  - `staff.json` — staff with 24 ratings, role fit per role (P9b map), assignments and the reports
    they produced.
- Keep the total export under ~15 MB at default settings; round floats to 1 decimal.

**V2 — Export tests (doctest, `mgmt/tests` or `tools/league/tests`).**
- Same seed → byte-identical JSON (hash test).
- Required keys present; every id referenced exists; schemaVersion set.
- Exporting knowledge never changes true ratings (hash true model before and after).
- Write `docs/reports/json/SCHEMA.md` describing every file and field in plain English.

**V3 — Viewer shell.** `tools/league/viewer/template.html`, `viewer.js`, `viewer.css`. The report
tool writes `index.html` by inlining CSS, JS and each JSON as
`<script type="application/json" id="data-…">` (browsers block `fetch()` from `file://`, so data
must be embedded). Tabs with URL hashes (`#league`, `#schedule`, `#season`, `#team`, `#player`,
`#draft`, `#fog`, `#development`, `#staff`) so each view can be opened and screenshotted directly. A
header shows seed, config, league date and schema version. Light and dark colour themes; tables
sortable by clicking headers.

**V4 — Chart helpers** in `charts.js`: `bar`, `histogram`, `line` (multi-series), `band` (range bar
with a marker), `heatGrid`, `mapPoints` — each returns an SVG element, with axis labels and hover
titles. No library.

**V5 — Views** (each one answers a review question):
| Tab | Shows | Rob checks |
|---|---|---|
| League | Equirectangular map of cities (lat/long), dot per team in division colour, time-zone bands, rival links; division table | Geography and alignment make sense |
| Schedule | Grid teams × weeks: opponent, home/away, bye in grey, transatlantic trips highlighted, travel tier shading | 16 games + bye, no back-to-back overseas, spread of byes |
| Season | Standings per division; 12-team bracket drawn as SVG (2 byes, neutral-site final); a "why" note per seed naming the tiebreaker step | Tiebreakers and bracket are right |
| Team | Roster by position with key ratings, age, archetype; staff list; stadium and city facts | Rosters look like real teams |
| Player | Card: measurables, rating bars by group (juke breakdown too), hidden ratings, tendencies, proficiency per role, personality and preferences, 6-age timeline with the current age marked | The player model reads like a real player |
| Draft | Histograms (talent, position, prospect type, international), class-spread guardrail lines; public consensus vs. a chosen director's board side by side with rank differences highlighted | Class spread and board disagreements |
| **Fog** | Pick a team and a player: per rating the **true value as a dot over the team's band**, letter grade + confidence, "???" where unscouted, potential band with its minimum width, verdict history (how the band narrowed), scout notes; a summary of how often the truth falls outside the band, by scout | Fog behaves; better scouts → tighter, more accurate bands |
| Development | Lines of overall and per-area value by age, grouped by position or development archetype, with median and 10/90 bands; the early-decline guardrail player highlighted (should be ≥ ~97 at 26); stat-sanity results | Growth and decline look realistic |
| Staff | Card with the 24 ratings grouped Scouting / Coaching / Medical / Business, fit score per role, assignments → reports | Hiring logic and scout quality |

**V6 — Self-check in the page.** After rendering, the page writes
`<div id="status" data-ok="1">` (or `data-ok="0"` plus the error text, caught by `window.onerror`).

**V7 — Automated check** `tools/league/viewer/check_viewer.py` (Python 3, standard library only):
- `index.html` contains no `http://` or `https://` script / link / font references.
- Every embedded JSON block parses and has `schemaVersion`.
- For each tab hash, runs Edge headless
  (`"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe" --headless=new --disable-gpu
  --dump-dom file:///…/index.html#<tab>`) and checks `data-ok="1"`; then
  `--screenshot=docs/reports/screenshots/<tab>.png --window-size=1400,900` for Rob to look at.
- Exit code non-zero on any failure. Register it as a CTest test if Python is found; otherwise
  document the manual command.

**V8 — Report tool flags and docs.** `league --out docs/reports --seed N [--teams 32|8]
[--fog-teams 3] [--no-viewer]`. Generating the 8-team stage-4 config must also produce a working
viewer. Add a "How to look at the viewer" section to the progress-log summary: the command, then
double-click `docs/reports/index.html`, start with the Fog tab. The reports for the default seed are
review deliverables, not build output: commit `index.html`, the JSON and the screenshots once at
MG14 (if they total over ~20 MB, commit only the Markdown + `index.html` and log it). Never commit
anything under `build/`.
