# Football Sim — Handoff

Handoff from the planning sessions (WSL, Nov 2026) to development on Windows.
Read this first. It is the only context the Windows session has: earlier notes lived in a
WSL-only memory that does not carry over. Once the repo exists, keep this file at
`docs/HANDOFF.md` and turn section 3 into the repo's `CLAUDE.md`.

---

## 1. The game in one paragraph

A realistic (not ultra-high-end) **American football game** where the player **plays on the
field** with a controller, set in a **fictional pro league**, with **in-depth team management**:
scouting, draft, contracts, salary cap, free agency, trades and development. Built in stages from a
1v1 drill up to a full 32-team league over many seasons. Engine: **Unreal Engine 5**.

## 2. Decisions so far

| # | Topic | Decision |
|---|---|---|
| 1 | Player role | Plays on the field (not coach-only) |
| 2 | League | Fictional pro league, generated teams and players, fully renamable |
| 3 | Scale | Full scale (32 teams × 53-man rosters, many seasons), **built up in stages** |
| 4 | Engine | **Unreal Engine 5**, developed on **Windows** (not WSL) |
| 5 | Language | **C++**. Rob doesn't know C++, so Claude writes it. Blueprints only where Unreal makes them the natural tool (UI, simple glue). |
| 6 | Source control | **Git + Git LFS** |
| 7 | Multiplayer | Not now, "maybe someday": keep the sim **deterministic** (section 4.3) so online play stays possible |
| 8 | Art direction | Realistic but not hyper-realistic or ultra-high-end |
| 9 | Platform / input | **PC with a controller** (gamepad first; keyboard is secondary) |
| 10 | Passing | **Tap a receiver's icon** (button per receiver) |
| 11 | Rules | **Pro rules** |
| 12 | Management depth | **Great detail**: full salary cap model, built up in stages |
| 13 | Single-position mode | Nice to have, not a must. **Excludes offensive line.** |
| 14 | Movement | **Hybrid**: code moves the character's collision capsule; short animation-driven (root motion) windows for committed moves |
| 15 | Line play | **Physics in the sim**: custom 2D rigid-body solver decides outcomes; Unreal shows them with upper-body physical animation (section 5) |
| 16 | Tackles / contact | Hybrid: the sim decides the outcome; paired animations + physics reactions/partial ragdoll show it |
| 17 | AI 3D generation (TRELLIS.2) | **Dropped.** Files deleted. |
| 18 | Licensing | No NFL/NFLPA names, teams, logos or likenesses |
| 19 | Fairness | **No hidden adjustment**: no rubber-banding or dynamic difficulty; outcomes depend only on ratings, the situation and the player's inputs, never on how the player has been doing. Difficulty and assists are fixed settings the player chooses. NFL averages are used only to calibrate the world's rules (AI vs AI). |
| 19 | First playable (2026-11-15) | **7v7 passing play** (stage 1) comes first |
| 20 | Line-play resolver (2026-11-15) | Swappable component. **Current leader: physics for movement, dice (ratings roll) for the result.** Full dice = fallback, full physics = possible upgrade. Nothing outside line play may depend on *how* a block was decided. |
| 21 | Character source (2026-11-15) | **MetaHuman** (in progress). Helmet on head socket; jersey modelled with pad silhouette, no pad mesh. |
| 22 | Rules and league as data (2026-11-15) | Every rule the sim uses (OT, kickoff spot, 2-pt spot, roster size, season length, playoff size…) is a data setting, never a constant in sim code — **applies from stage 1**. League: the **FLA (Football League of America)**, founded 1946, with **one set history** (1946–2026, shipped as data, stored per slot; regenerating is a nice to have). League defaults: 32 hand-made fictional teams in real big cities — 25 US, 2 Canada, 1 Mexico City, 4 Europe. Locked: Toronto + the 15 largest US cities; other slots vary per new league (Europe = random 4 from a 16-city pool; Canada #2 random from Canadian cities + Buffalo; Mexico City or a random US city; 4–8 of the other 10 US slots swapped from an 18-city pool; 67 hand-made teams in all). All money in USD; 2×4×4, 16 games + bye, 12-team playoff (top 2 seeds bye), 4 preseason games. See [design/01-league-and-world.md](design/01-league-and-world.md). |
| 23 | Game modes and role (2026-11-15) | **Franchise mode is the main mode**, plus **Quick game**; **Scenario starts** are the long-term third mode. In franchise you are **President of Football Operations** — running football *and* business (CEO / CFO / GM powers combined), answering to the owner / board, who set the budget, per-area minimums and goals. No owner mode. See [design/06-owner-and-business.md](design/06-owner-and-business.md). |
| 24 | Fog of war (2026-11-15) | Scout-heavy game: ratings, potential and personality are obscured. **The sim always reads true ratings; fog is a separate per-team knowledge layer** and must never leak into the sim. See [design/02-people.md](design/02-people.md). |
| 25 | Fast mode for background games (2026-11-15) | Same engine, but games nobody watches (other teams' games, pre-generated history) run in a **fast mode**: dice-only line play and a coarser sim step. **Validated against the full engine** so stat distributions match. Planned from the start. **Revised by #46 (2026-12-02): every game in a save runs the full engine; fast mode is for tools only (rulebook 29).** |

Open (decide when we get there): mocap approach (stage 2–3), presentation/commentary, budget.
One-page summary: [SCOPE.md](SCOPE.md).

## 3. Working agreement (seed for CLAUDE.md)

- **Claude writes all C++.** Rob reviews by building, running and playing, not by reading code.
  Explain each manual step Rob must do (installs, editor clicks, project settings) as numbered
  steps with exact menu paths.
- Keep the **sim free of Unreal** (section 4.1) so it builds and tests outside the editor.
- Every sim feature gets tests, and where it applies a headless tuning run (section 8) with numbers
  compared to the targets, **by the test tiers** (Rob 2026-12-02; docs/design/proposals/20-soak-register.md "Test
  tiers"): fast tests each step, the full card at a batch end, long soaks at merges and milestones.
- Show work visually: the 2D debug view or short screen captures, so Rob can judge feel.
- Ask before destructive actions (deleting files, rewriting history, overwriting assets).
- Commit only when Rob asks. Never commit build output (section 6.2).

## 4. Architecture

### 4.1 One sim, the visuals on top
```
┌─────────────────────────────────────────────┐
│ FootballSim (pure C++, no Unreal)            │  ← the game's source of truth
│  rules · play state · 22 bodies · 3D ball    │
│  2D physics solver · AI brains · ratings     │
│  fixed 60 Hz tick · seeded RNG               │
└───────────────▲──────────────┬──────────────┘
   inputs per tick (controller │ snapshots per tick (positions,
   or AI brain)                │ velocities, forces, events)
┌───────────────┴──────────────▼──────────────┐
│ Presentation (Unreal)                        │
│  characters · motion matching · IK ·         │
│  physical animation · camera · HUD · audio   │
└─────────────────────────────────────────────┘
```
- The **sim decides everything that matters**: tackle made or broken, catch or drop, block won or
  lost, fumble, injury. The **presentation only shows it** and never feeds outcomes back.
- The same sim runs **live at 60 Hz** (your games) and **without the 3D view, much faster than
  real time** (everyone else's games, simmed games, tuning runs). There is only one engine, so the
  two never drift apart.
- **Bodies are 2D** (positions on the field plane, with facing and state). **The ball is full 3D**
  (height, arc, catch window).
- Each body has a **brain slot**: a controller (human) or AI. Same movement rules for both, so
  couch co-op or versus play is cheap later.

### 4.2 Hybrid movement
- The **sim/capsule is authoritative** for normal movement: instant response to the stick.
  Motion matching picks clips to fit the sim's velocity and facing.
- **Committed moves** (spin, hurdle, juke, stiff-arm, dive, tackle) open a short root-motion
  window: the animation drives for a few frames, then hands back. The sim still owns the result.
- Your input is one factor in outcomes: a well-timed juke against a bad pursuit angle beats
  ratings alone.

### 4.3 Determinism rules (keeps "maybe someday" online possible)
- Fixed timestep (1/60 s). No wall clock and no frame-rate-dependent logic in the sim.
- One seeded RNG per game, owned by the sim (e.g. PCG32). No `rand()`, no engine random.
- Stable iteration order everywhere (sorted vectors by id; never let `unordered_map` iteration
  order affect results).
- All sim maths through the sim's own `Scalar`/`Vec2`/`Vec3` types, so moving to fixed-point
  later is a contained change if online needs it.
- A replay is **seed + per-tick inputs**. Test it: run the same game twice, compare the hashes.

## 5. Line play physics (the core technical bet)

### 5.1 The 2D solver
A small custom 2D rigid-body solver inside the sim (not Chaos, which can't be relied on to give
the same result every run). Each player is a body:

| Field | Comes from |
|---|---|
| `mass` | weight |
| `radius` | build/position |
| `max_drive_force` | strength rating |
| `traction` (μ) | footwork rating × surface/weather |
| `pad_level` | technique rating, worse with fatigue; lower = more effective force |
| `base_width` | balance rating; resistance to being knocked off your feet |
| `facing` | pushing from the side beats pushing head-on |
| `stability` 0–1 | current balance reserve |

- **Engagement = hands as a spring-damper link** created when two players lock up. Each side
  pushes along its drive direction with up to `max_drive_force × traction × pad_level`; the net
  force moves the pair as one unit. **Inside hands** give a stiffer link (control), **outside
  hands** a softer one (easier to escape).
- **Rush moves are force patterns:** bull rush = maximum forward force at low pad level; swim/rip =
  weaken the link briefly + sideways force; spin = rotate around the contact point (strong
  against a blocker leaning forward, wasted otherwise); long arm = longer, stiffer link. **Counters:**
  anchor (lower pad level, wider base), punch (short force pulse that resets the defender's hands),
  mirror (lateral tracking).
- **Stability:** force on a body above `traction × base_width` drains `stability`. Below a
  threshold the player **stumbles** (drive force cut); at zero they **fall**. **Fallen bodies are
  obstacles**: runners and pursuers must path around them, so piles and closed lanes emerge.
- **Leverage is measured, not rolled:** "who is moving whom". The pocket collapses because losing
  pairs physically drift toward the QB; run lanes are the gaps between engagement points.
- **Holding:** a blocker losing badly while their hands are locked has a chance to hold.

### 5.2 Assignments above the solver
Pre-snap calls (defensive technique alignment and gap responsibility, protection schemes:
man/slide/half-slide, Mike ID, blitz count) → each lineman runs a state machine:
`Set → first step → find target → engage → sustain | climb to the second level | pass off a
stunt | pick up a free rusher`. Awareness/IQ ratings set how fast and how correctly those
transitions happen. Assignment errors come from ratings, not dice.

### 5.3 Showing it in Unreal
| What you see | How |
|---|---|
| Lean | Force on the body → lean blend (slightly exaggerated) |
| Footwork | Motion matching on sim pelvis velocity |
| Hands on the opponent | Temporary physics constraint hand↔chest while the sim link exists, plus Control Rig IK |
| Jostling | Physical Animation (or the Physics Control plugin) on about 8–10 upper-body bones; impulses scaled to changes in sim force |
| Shed | Break the constraint with an impulse, then a short root-motion clip |
| Stumble / fall | Physical-animation strength drops with `stability`; fall = near-zero strength + impulse + partial ragdoll → get-up clip |

Stability rules: **legs and pelvis follow the sim, with no physics**; in each pair **the winning
side drives** (higher motor strength); few simulated bones; capped impulses; opposing upper bodies
collide, teammates mostly don't; physics at full detail only near the ball/camera.

## 6. Repo and tools

### 6.1 Rob's Windows setup checklist (M0)
1. **Git for Windows** (includes Git LFS) → run `git lfs install` once.
2. **Visual Studio** (the version the chosen Unreal release lists as supported) with the
   **Game development with C++** workload. (Rider is an alternative IDE; VS still has to be
   installed for its compiler.)
3. **Epic Games Launcher → Unreal Engine**, the latest stable 5.x. Pin it in the `.uproject`;
   upgrade only on purpose.
4. **CMake** (3.25+) for the standalone sim build.
5. **Claude Code** on Windows, started in the repo root.
6. Pick a short repo path (e.g. `C:\dev\football`). Windows path-length limits bite Unreal.
7. Optional: a GitHub (or other) remote. Watch LFS storage quotas once art arrives.

### 6.2 Layout (proposed)
```
football/
  CLAUDE.md
  docs/            HANDOFF.md, design notes, tuning reports
  sim/             pure C++ sim (CMake): include/, src/, tests/ (doctest)
  tools/debugview/ 2D debug viewer (raylib: window, gamepad, draw circles/arrows/bars)
  tools/tune/      headless tuning runner (N reps → stats CSV)
  unreal/Football/ Football.uproject, Source/, Content/, Plugins/FootballSim/ (wraps sim/)
```
- How Unreal reaches `sim/` is decided at M5. Options: compile the sim sources inside an
  Unreal plugin module, or link a CMake-built static library (matching the MSVC runtime flags). Keep
  `sim/` with no dependency on Unreal either way.
- `.gitattributes`: LFS for `*.uasset *.umap *.fbx *.wav *.png *.psd *.blend` (add as needed).
- `.gitignore`: Unreal `Binaries/ Intermediate/ Saved/ DerivedDataCache/ .vs/`, CMake `build/`.

## 7. Build stages (each one is playable on its own)
1. **One play**: 7v7 passing on a flat field (shapes, not models): controls, throws, catches.
2. **Contact slice**: ball carrier vs tacklers + the 1v1 line drill shown in Unreal.
3. **Full 11v11 game**: line play, basic playbook, AI on both sides, one exhibition game.
4. **Short season**: 8-team league, roster, depth chart, stats, play or sim each game.
5. **Franchise loop**: multiple seasons, aging/development, scouting + draft, simple contracts.
6. **Full scale**: 32 teams, full salary cap (bonus spread over the contract, guarantees,
   cap hits when cut, rookie pay scale, franchise tag), free agency bidding, AI trade valuation,
   staff, injuries, morale.
7. **Production**: final art, the full set of mocap clips, stadiums, presentation, saves, editors.

Management will be **deep** (decision 12): stages 5–6 should be designed as data-first systems
(SQLite or similar) with their own headless tests, the same way as the sim.

## 8. First milestones (start here)

| M | Goal | Done when |
|---|---|---|
| **M0** | Windows setup (6.1) + repo skeleton (6.2) + CLAUDE.md | Empty CMake sim builds and runs 1 passing test; Unreal C++ project opens and builds; first commit |
| **M1** | Sim skeleton | `Scalar/Vec2/Vec3`, PCG32, fixed-tick `World`, `Body`, tick loop, input struct, state hash; determinism test (same seed + inputs twice → same hash) |
| **M2** | 2D solver | Bodies move under drive force with traction limits; collisions between bodies; spring-damper links; stability drain/stumble/fall; fallen-body obstacles. Unit tests for each. |
| **M3** | Debug view | raylib window: field, circles, facing, force arrows, link lines, stability bars; gamepad controls one body; pause/step/slow-motion; replay from seed + inputs |
| **M4** | **1v1 pass-rush drill** | Blocker (AI) vs rusher (human or AI) vs a QB marker 7 yards deep. Engagement at the snap, rush moves + counters on the gamepad (timing windows), shed/stalemate/pancake/hold outcomes. Tuning runner gives win rates across rating matchups. |
| **M5** | Drill in Unreal | Two characters driven by the sim snapshots: lean blends, hand constraints, upper-body physical animation, stumble/fall/get-up. This is the stage 2 contact test. Decide the character source here (MetaHuman vs bought realistic models). |

## 9. Tuning targets (rough NFL values, refine later)
| Measure | Target |
|---|---|
| Pressure rate | about 30–35% of dropbacks |
| Sack rate | about 6–7% of dropbacks |
| Median time to pressure | about 2.5 s |
| Yards before contact (runs) | about 1.5–2.5 |
| Elite tackle vs average edge rusher | wins most reps, not all |

Check the **spread** across matchups, not just averages.

## 10. Pitfalls already identified
- Leverage swinging back and forth looks like twitching: smooth it, give winning streaks momentum.
- Same-looking blocks: vary moves, player personality (power vs finesse rushers), and use several clips per state.
- AI that cheats by reading the play call: defenders react to what they see (the blocker's first step, the QB's drop).
- Two physics-driven bodies pushing each other resonate: one side drives, the other reacts.
- Feet sliding under hybrid movement: motion matching + foot IK; keep the committed-move windows short.

## 11. Leftovers from the WSL phase (`~/football_game` in WSL)
- Blender 4.5 portable at `~/apps/blender-4.5.16-linux-x64` and scripted test-player models
  (`models/player_v2*.blend`). Stylized and procedural: **not** the art direction now (decision 8).
  Reference only.
- Candidate purchase noted then: CGTrader "American Football Touchdown Character" (stylized,
  so probably out under decision 8; reconsider at M5 alongside MetaHuman / realistic packs).
- TRELLIS.2 work deleted (decision 17).
