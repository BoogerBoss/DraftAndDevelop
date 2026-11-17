# Topics 1–2 — review pack

_For Rob, 2026-11-17. Branch `mgmt/topics-1-2` (MG1–MG15, not merged). Merging into `main` is your call.
Everything below was produced by the default seed (2027) on the 32-team league._

## 1. What to open first

**Build and regenerate** (from `E:\football\.claude\worktrees\topics-1-2`, about a minute the first time):

```
cmake --build build/all --config Release
build\all\mgmt\Release\footballmgmt_tests.exe
build\all\tools\league\Release\league.exe --out docs\reports --seed 2027
ctest --test-dir build\all\tools\league -C Release
```

The tests take ~1 minute (the 10-season soak is the slow one). `league.exe` takes ~3 seconds and writes
the Markdown reports, the JSON and `docs\reports\index.html`. Add `--teams 8` (and a different
`--out`, e.g. `build\reports-8`) for the stage-4 eight-team league.

**Then double-click `docs\reports\index.html`.** It works offline. Screenshots of every tab are in
`docs\reports\screenshots\` (not committed; `check_viewer.py docs\reports\index.html --shots
docs\reports\screenshots` regenerates them). Look in this order:

| # | Tab | What to judge | Screenshot |
|---|---|---|---|
| 1 | **Fog** | Pick New York, Carolina or St. Louis and a prospect. Dots = truth, bars / letters = what that team believes. Does a poor scout look confidently wrong, a good one close in? Scroll down: public board next to the director's board | `fog.png` |
| 2 | **Draft** | Class shape: overall / potential histograms, prospect profiles, positions, the two boards. Kickers no longer top boards | `draft.png` |
| 3 | **Player** | One card per player: 79 ratings, hidden ratings, tendencies, personality, the full preference list (most low, 2–4 big), the six ages, proficiency per role | `player.png` |
| 4 | **Development** | 10-season soak: curves by age and position, risers / fallers, the stat-sanity table | `development.png` |
| 5 | **Schedule** | The grid, byes, transatlantic trips; the checks at the top must all be green | `schedule.png` |
| 6 | **Season** | Standings with the reason behind every tie, the 12-team bracket | `season.png` |
| 7 | **League**, **Team**, **Staff** | Map and alignment; a team page; staff cards with role fit and preferences | `league.png`, `team.png`, `staff.png` |

Markdown versions of everything are in `docs\reports\` (`README.md` lists them). The rules are compared
side by side in `docs\reports\rules.md`.

## 2. Top 10 inferences to review

Sorted by how much they shape play or how costly they'd be to change later. Full list (110 rows) in
[topics-1-2-inferences.md](topics-1-2-inferences.md).

| # | Inference | What was chosen | The alternative |
|---|---|---|---|
| 1 | #62–63 Development formula; potential is a hard ceiling | Each area grows toward potential until its own peak age; practice and snaps add a little but never past potential; after the peak they only slow decline | Let practice push a player a little past potential ("overachievers") — more surprises, harder to keep the league's talent level stable |
| 2 | #44 Overall = best role of his group | Role overall is a weighted average (weights 1–5 per rating, `positions.json`); the headline overall is his best role | An overall per depth-chart slot only (no headline number) — truer, but every list then needs a role chosen |
| 3 | #93 Positional draft value | Draft value = 0.6 × overall + 0.4 × potential + a shift per group (QB +3 … kickers −14), used by every board and the AI draft | Value by scarcity / team need only — more dynamic, but boards would swing wildly by team |
| 4 | #70, #74 Fog shape | Error size from % scouted and the scout's judging skill; band width and confidence from % only, so poor scouts are **confidently wrong**; all ratings revealed by ~75 % | Make poor scouts also *look* unsure (wide bands) — easier for the player, less fog-of-war tension |
| 5 | #51, #107 Personality labels and preferences | 11 archetype recipes + a neutral "Steady" label; every player has the full 13-preference list, 2–4 big ones, drifting with age | Fewer preferences per player (the old 3–5) — simpler cards, but Topic 5 needs the full list for mood and FA |
| 6 | #66 Retirement | Chance by years past the group's regression age (2 % → 85 %), ×2.2 for low overall, ×0.5 for 80+, ×2.5 unsigned | Driven by contract offers and personality once Topic 3 exists (planned) — today's rule partly stands in for the market |
| 7 | #25 Byes | A whole division takes its bye in the same week (weeks 5–14, max 6 teams a week) | Byes spread per team — fairer-looking, but the rotation planner needed this to stay clash-free quickly |
| 8 | #19 Stage-4 eight-team league | NY, BOS, PIT, CLE (East) and CHI, DET, LA, BAY (West), 14 games, 4-team playoff | Any other 8 — it is data (`data/league/configs/stage4-8.json`) |
| 9 | #5, #100 What Classic and Modern pro contain | Classic = late-2010s play on the field, current league structure; Modern = the 2026 rulebook (set-up kickoffs, both-possess OT, hip drop, third challenge after one win, emergency QB, replay assist) | Classic with today's roster rules removed (46 actives etc.) — truer to its era, but league structure would differ between presets |
| 10 | #103 League sliders | Injury, penalty, fatigue and rust sliders 0–3 (1 = realistic); official errors 0–1 (only lowered); the old per-skill user / CPU sliders removed | Keep per-skill gameplay sliders — Topic 8 X1 replaced them with the opponent AI level |

## 3. Sanity numbers from the 10-season soak

Source: `docs\reports\development.md` (the "Review" sections, new in MG15R) and `json\development.json`
→ `review`. ⚑ = looks off.

**Overall by position at the end (active rosters).** League mean 72.3 after 10 seasons (started 70.2).

| Group | 10th pct | Median | 90th pct | Max |
|---|---|---|---|---|
| QB | 63.5 | 75 | 86 | 96 |
| RB | 55.5 | 69.5 | 81 | 91 |
| WR | 64 | 72 | 83 | 94 |
| TE | 61 | 71 | 83 | 91 |
| OL | 64.7 | 75 | 85 | 96 |
| DL / Edge | 60–61 | 70–71 | 83–84 | 91–92 |
| LB | 59 | 69 | 81 | 96 |
| CB / S | 59–63 | 68–71 | 81 | 88–92 |
| ST | 59 | 72 | 87 | 95 |

- ⚑ **The league drifts up ~2 points** in mean overall (70.2 → 72.3, peak 73.1 in year 6) and ⚑ **ages
  to 28.2** (real leagues ~26.5). Both pass the sanity ranges but sit near their edges. The cause is the
  stand-in roster logic (no contracts, no market): teams keep good veterans too long. Topic 3 (contracts,
  cuts, free agency) is meant to fix this; MG23 / MG33 re-check it.
- 2 % of active players are 90+ at the end (36–44 players a season from year 5). Fine.

**Ages at peak overall** (tracked players followed 6+ seasons): median 28 (10th–90th: 26–31).
RB 26, CB 27, DL 27, WR / TE / LB / Edge 28, OL / S 29, QB 29.5. Realistic order; QBs could peak a
little later (30–32).

**Retirement ages** (every retirement in the soak, 2,579): median 30, 10th–90th 25–34, max 41.
RB 29 (earliest), most groups 30–31, specialists 36. ⚑ The 10th percentile of 25 comes from unsigned
free agents leaving the league, which the soak counts as retiring; real "retirements" of rostered
players start later.

**Draft-class quality spread** (11 classes): every class is very alike — median 54–55, best player
78–79 (the guardrail is 79), top-32 mean 72.2–73.0, 16–24 prospects with potential 85+. ⚑ Classes may
be *too* even: real drafts swing (a weak QB year, a deep receiver year). A class-strength roll per
position would fix that if wanted.

**Tiebreaker steps used** (92 tied places or seeds in 10 seasons): head-to-head 25, head-to-head in
wild-card ties 21, conference record 17, division record 15, strength of victory 7, common games 7.
Nothing went past strength of victory and no coin toss was needed — as expected with 16-game seasons.

## 4. Known gaps and anything skipped

- **Soak stand-ins:** roster moves, the draft and retirements use placeholder logic until Topic 3; the
  league ages and drifts up slightly because of it (above).
- **Lists are short:** 256 first / 384 last names, 128 colleges (88 in 10 conferences + 40 small schools; design target ~2,000 / 5,000 names,
  ~210 colleges). The real-name web check of the college list was not done (out of scope for this run).
- **Not modelled yet:** weekly in-season development, in-season injuries (the hook exists), combine
  measurement noise (F2), interviews (F8), legacy flags (F10, needs the set history), coach special
  traits (P9 — Topic 4 T1 lists 12, built in MG26), snap-based loosening of potential bands, medical
  staff.
- **Rules the sim will read** are loaded and validated but nothing uses them yet (the sim session owns
  that; see `docs/handoffs/sim-integration-notes.md`). Two foul yardages are best guesses (inference #99).
- **Not committed:** `docs/reports/json/` and the screenshots (size rule); `index.html` embeds the
  JSON, so the viewer is complete without them.
- **Determinism:** same seed → byte-identical JSON and viewer (tested).

Tests: 90 doctest cases and 6 CTest report checks pass; the whole tree (incl. the sim) builds.
