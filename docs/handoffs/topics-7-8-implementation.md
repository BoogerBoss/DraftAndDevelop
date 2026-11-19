# Handoff: catch up on the latest design, then implement management Topics 7–8 (v1, headless)

_Written 2026-11-17, **updated 2026-11-18** after the Topics 3–6 build was merged into `main` and Topic 9 (UI flow)
was finished. Read this whole file first. It continues [topics-3-6-implementation.md](topics-3-6-implementation.md)
and [topics-1-2-implementation.md](topics-1-2-implementation.md): same architecture, rules and logs. Where this file
is silent, those apply._

## 1. Goal
Two parts, in order, working **without stopping for questions**:
- **Part A: catch-up.** A lot of design landed after the Topics 3–6 brief (2026-11-17): Topic 9 Segments 4–7, the
  Topic 2 coaching additions and Topic 4 A4 (coach workload). Find what isn't built, then build its management
  logic (MG34–MG37).
- **Part B: build Topics 7–8.** The **v1 headless scope** of Topic 7 (playing vs managing) and Topic 8 (interface
  and tools), plus **the data and logic every Topic 9 screen needs** (MG38–MG47).

**What "headless" means here:** these topics are mostly about the player's experience: screens, controls, saves
and how much of the game you play yourself. There is no game UI yet (Unreal is presentation only, and later). So
this run builds **the models, data, rules and tools behind those screens**, proves them with tests and soaks, and
shows them in the report viewer. Everything a screen will need must be available as data from `mgmt/`, so the UI
can be a thin layer later. `09-ui-flow.md` tells you what each screen shows; build what feeds it.

When the design is silent or ambiguous, **make a reasonable choice, log it, and keep going**.

Rob doesn't read C++. He reviews by opening the viewer (`docs/reports/index.html`), reading the Markdown reports,
the test results and the inference log. Make all four clear.

## 2. Sources of truth
Everything is on `main`, and your branch starts from `main` (§7), so your copies are current. In priority order:
1. **`docs/design/09-ui-flow.md`**, all of it: "The layout", Segments 1–7, **6g shared patterns**, the Controller
   layer appendix. Decisions are dated and attributed to Rob.
2. The **"Pass 3" sections and "Version-1 scope" tables** of `07-playing-vs-managing.md` and
   `08-interface-and-tools.md`; then their Pass 2 sections (G1–G4, I1–I4) and pass 1 tables. Topic 9 overrides
   them where it says so (e.g. 8.4 tooltips → the Why? drawer, X4 → Suggestions, X6 → saves).
3. **2026-11-18 additions** to `02-people.md` (P9 group sliders, drift, #21 coach career curve) and
   `04-running-the-team.md` (A4 coach workload).
4. Topic 1 (`01-league-and-world.md`): rule settings #20 and the lock at setup, #3 / #7 league presets.
5. Topic 3 GM philosophies (`03` B9), Topic 4 delegation defaults and practice, Topic 5 storyteller and decision
   cards, Topic 6 owner and business staff: the to-do list and delegation draw on all of them.
6. Research: `docs/research/todo-delegation-advisors.md`, `docs/research/per-play-grading.md`.
7. `docs/handoffs/topics-3-6-review.md`, `topics-3-6-progress.md`, `topics-3-6-inferences.md` (what exists now),
   `sim-integration-notes.md`, `docs/HANDOFF.md`, `CLAUDE.md`.

Later sections override earlier ones. Where two docs disagree, follow the more recent dated decision and log it.

## 3. Part A: catch-up
### MG34: gap check (no code)
Write **`docs/handoffs/topics-7-8-gaps.md`**: every design decision dated 2026-11-17 or later in the sources above,
marked **built / partly built / not built**, with the file or test that shows it. At least:
- **Topic 2 staff:** 33 staff ratings (9 position-group sliders: QB, RB, WR, TE, OL, DL, Edge, LB, DB); sliders only
  scale Technical / Mental / Physical **down**: `teaching × (1 − (20 − group) ÷ 30)`; drift toward the HC and
  coordinators (own side weighted), **up only, fading from about 35 to almost none by 50**; the **coach career
  curve** (#21: growth, peak about 40–60, slow decline; knowledge barely fades, teaching a little more, Organisation
  slips, play-calling / game preparation can fall behind the game); **your staff shown as numbers, other clubs'
  staff as words until scouted**.
- **Topic 4 A4 workload:** capacity from Organisation; the duty table and loads; **up to 3 coaches per duty** (never
  play calling or the HC's game management), load ÷ coaches **rounded up**, duty rating = average; effectiveness =
  capacity ÷ load; **effective = rating × (0.6 + 0.4 × effectiveness)**; burnout above about 150 %; the new duties
  (situational offence / defence incl. third down, **75 % when uncovered**; cutting game film; scout team and youth
  development; Edge; S&C); what the sliced ratings drive (growth, scheme familiarity, retraining, slightly slower
  veteran decline, a narrower practice-report band, a small morale effect).
- **Topic 9 Segment 5:** negotiation (priority shifts explained, greyed options with reasons), trades, deadline
  day, the UDFA budget, the draft (one sitting, clock, untimed setting, delegating ranges), free agency (window in
  half days, verbal agreements only in the window, close-to-deciding reveal, over-commit, RFA 5 days, simple
  visits), scouting (3 college + 3 pro scouts; assignment targets incl. region, draft-day ranges, hidden gems; top
  300 combine invites; 45 interviews; 30 visits with a lump % scouted gain; juniors Undeclared / Returned to
  school; hindsight), hiring (Black Monday as a to-do item, the carousel timeline, two-phase interviews, meddling
  owner slots, the interview panel and stubborn reactions, relationships, promises, mandatory roles).
- **Topic 9 Segments 6–7:** shortlists, notes that follow the player, player alerts and "remind me in X days";
  league setup (Classic / Modern presets, saving a custom preset, start after the championship or at preseason);
  the League settings tab **locked at setup** (the business layer stays switchable); Commissioner mode with a
  permanent badge; saves with **no rewind or ironman**.

Commit `MG34: gap check`.

### MG35–MG37: build the gaps
Build everything MG34 marks not built or partly built. Skip what's done. **Anything that needs the real sim is a
hook** (interface + placeholder + a note in `sim-integration-notes.md`).
| # | Milestone | Done when |
|---|---|---|
| MG35 | **Coaching staff** | Group sliders and their downward scaling, drift, the career curve, the A4 duties, sharing, workload, effectiveness, burnout, the 75 % uncovered rule, the development effects; a **`CoachingContext` per team per game** filled from duties (notes §3.7); the staff-rating display rule through the fog; worked-example tests for every formula; viewer: staff chart by duty and by coach, loads, coverage, group grids |
| MG36 | **Scouting and hiring** | Every MG34 gap from 5g and 5h, numbers as data |
| MG37 | **Transactions and draft** | Every MG34 gap from 5a–5f, numbers as data |

## 4. Part B: Topics 7–8, v1 headless
### A user team
Until now every team has been run by the AI. Add **user-controlled teams** (one or more, from the league config or
the command line; Topic 8 multi-team control). A user team's decisions go through the to-do list and delegation. In
headless runs the "user" is a **scripted policy**: by default "delegate everything", and tests can supply scripts
that accept, reject or override specific items. A fully delegated user team must play by exactly the same rules as
an AI team.

### Topic 8 and the Topic 9 data layer
- **To-do list (8.1, I1, X3; Topic 9 Segment 1, 6g).** One model for everything that needs the user:
  - items are **Decision / FYI / Story**, with an **area** (the section and screen they belong to, so each
    screen's context column can show its own **To-do** tab), a due date, an urgency and an owning staff member
  - each item carries its **one-click actions** (Accept, Assign, Fix, Extend, Promote, Delegate, Snooze, More info)
    and a **Suggestion** (below); "More info" text is data (a glossary of every decision type)
  - generated by every system: expiring contracts, cut-downs, depth-chart holes, injuries, waiver claims, trade
    offers, FA, the draft, holdouts, owner reviews, storyteller decision cards, discipline, meetings (only when
    something changed), budget, **staff problems** (uncovered duty, overloaded coach, expiring staff contract,
    position group with no coach as low priority), **Black Monday**
  - **roll-ups:** FYI and Story items of the same kind become one line ("3 shortlisted players cut today")
  - snooze up to the deadline; FYI and Story lines clear after a week; filters by type and area
  - **a missed deadline**: the owner decides, and the user sees what he did
- **Stops (Topic 9 Segments 1–2).** Urgent items stop Continue. **Major events are hard stops** whatever the
  settings: the draft, FA opening, trade deadline day, the UDFA scramble, cut-down, Black Monday, the playoffs.
  Default week stops: **Monday recap and game day**; Wednesday / Friday only when something needs the user; a
  hands-on setting restores Monday / Wednesday / Friday.
- **Suggestions (X4 as changed by Topic 9 6g).** One Suggestion component everywhere: who suggests it, the reason,
  **Accept**. Quality follows the suggester's ratings and biases. **"Ask staff" and the 2–3 dissenting views are
  dropped.** Suggestions live on their screens; they become to-do items only when they carry a deadline.
- **Delegation (8.13, I2; 6g).** One "who handles what" model: every job has an owner, a mode (**Do it / Propose, I
  approve / Me**), **policies** (data: e.g. "re-sign under $X", "never trade first-round picks") and a **duration**
  (until further notice, X days, until a date, a range of draft picks). Defaults as I2. Results follow the owner's
  ratings. **Delegation never does anything stupid:** ratings decide how *well* a job is done, never whether it's
  *sensible* (no cutting a starting QB, no empty starter slot, no broken policy); test that delegated runs never
  trip a guard.
- **Calendar and sim controls (8.3, 8.11, 8.12, X7; Topic 9 Segment 1).** Phases as data with their intro cards and
  checklists (the Handbook's **Key dates**); advance by day, week, phase, **to the next stop**, or to a date;
  **the next-stop text** (and the next deadline when different); **Fast-forward** lists the major events it would
  skip; **Stop** at the next safe point. **Live events** with step sizes as data (half a day in the FA window;
  1 hour on opening day and deadline day; 1 day for daily rounds, the carousel and the combine; 1 round in the
  UDFA scramble; 1 pick in the draft) and "sim to the next thing that needs me". A **progress API** for long
  processing (season end, draft-class generation). **Shortcuts per phase** as data (swappable, remembered). Fast
  multi-season sim with auto-management; **measure speed** against X7 (a league season in about a minute, a
  30-season soak overnight at most), report timings, fix the worst offenders.
- **Why breakdowns and confidence (8.4 as changed by Topic 9 6e, 6g).** For ratings, overall, grades, morale,
  contract asks, cap figures, effective coach ratings and owner standing, a provenance API on the fog layer:
  a **definition** (data), the **source and when**, **up to 5 contribution lines** (+ / −) then the rest, what
  changed recently, a short history, and **what would raise confidence** with its action. A **confidence stage
  0–4** for every fogged value (0 = "?", 1–4 = the 4-block meter) derived from the fog band. The
  **numbers-vs-words rule** as data: scales are numbers; states, personality and categories are words (scheme
  proficiency, negotiation preferences, morale, injury status, verdicts, archetypes, interest in you…). Truth is
  never exposed for other teams.
- **Shortlists, alerts, compare (Topic 9 6d).** Unlimited shortlists with ranks, tiers and tags; two defaults
  (free agents, prospects); coach shortlists; **notes and tags follow the player**; per-player alerts (released,
  trade block, free agency, injured, **remind me in X days**) as FYI items; the setting that turns chosen alerts
  on for every shortlisted player; compare data for 2 players, coaches or teams; a **"vs my starter"** value for
  any player.
- **News, awards, rankings, stats, history (8.6–8.8).** Fill whatever Topics 3–6 didn't build: weekly awards,
  **power rankings** (a Standings view), season awards, stat leaders, **records** (game / season / career, player
  and team), season history, the transaction log (also a news filter), and an **almanac** where every player, team,
  coach, season and transaction is cross-linked. Topic 1 set history is the store.
- **Stat sanity checks (8.10).** Extend the automated checks to the new outputs (grades, awards, records).
- **Setup, settings, difficulty (8.15, I3, X1, X2; Topic 9 Segment 7).** League setup steps as data with **Classic
  and Modern presets** (16 games + 4 preseason; 17 + 3; both marked to tune) and **save as a preset**; the start
  point (after the championship, or start of preseason); difficulty: **on-field** = opponent AI level (a setting
  and a sim hook only) and **management** presets Easy / Normal / Hard / Brutal / Custom (AI GM skill, fog strength,
  owner patience, negotiation toughness) wired into those systems; realism sliders (official error rate only
  lowerable); **events settings** (frequency, style, pacing, arrests switch). **Everything on the League tab locks
  at setup** (the business layer stays switchable). **Commissioner mode** unlocks it after a warning and gives the
  save a **permanent badge**.
- **Saves (8.17, X6 as changed by Topic 9 7c) — treat as the most important milestone.**
  - One save per franchise, multiple franchises; set history stored per save.
  - **No week rewind and no ironman.** **Autosave after every major event** (the end of each game, the end of each
    offseason phase, on quit) so the user lives with results; **save points are a setting** (e.g. more often, or
    manual saves allowed).
  - **Versioned save files that migrate forward**: a migration framework with at least one real migration test (an
    old fixture loads in the new version).
  - **Determinism across saves:** save on any day, load and continue = the same result, byte for byte, as never
    stopping (hash tests on random days, every RNG stream included). "Saves never break" enforced by tests.
- **Commissioner, editors, import / export (8.14–8.16), headless.** An edit API for players, teams, the league and
  draft classes, used by Commissioner mode (edit anything, flagged in the log and badged) and multi-team control.
  **Import / export** of leagues, rules and draft classes as versioned JSON with validation, and `league` tool
  subcommands. Round-trip tests.

### Topic 7: playing vs managing
- **Involvement level per game (7.1, V5).** Play / Coach / Call-and-result / Sim, chosen per game for each user team
  (default from settings), changeable at any point; stored, exported, and passed to the sim as a hook. Only Sim
  runs headless; the others are recorded and noted for the sim session.
- **Game-day decisions (V1; Topic 9 Segment 3).** Coin toss, timeouts, challenges, 4th downs, 2-point tries, clock,
  onside kicks: in Play / Coach / Call-and-result the user decides with the head coach's suggestion (his
  **effective** game-management rating, Aggressive / Conservative trait) and can set each to "let the HC decide";
  in Sim the AI head coach decides. **Game management is always the head coach's** (Topic 4 A4). Inactives are
  suggested by staff. Let the **placeholder game results** use the 4th-down and 2-point choices so coach traits
  show in results. Real use in the sim is a note.
- **Per-action grading (7.5, G2, V2, V3).** Load-bearing for development, pay, morale, fog and awards.
  - **Action catalogue as data:** every gradable action per role, base value −2…+2, difficulty and importance
    weights (G2 lists the areas per role).
  - Play grade = sum of actions (no cap); **game grade 0–100** from action grades summed over the game, adjusted
    for snaps, then scaled; colour bands; **season grade** = snap-weighted average.
  - **Grade fog (G2b):** own team always visible; other teams' grades unlock with scouting.
  - **Hooks into what grades feed:** fog clearing, development, performance-based pay, morale, awards. Replace any
    placeholder "performance" inputs Topics 3–6 used with grades where it fits.
  - The real action stream comes from the sim. Until then a **placeholder action generator** driven by ratings,
    roles and the placeholder result produces believable actions so the pipeline runs. Write the exact interface
    the sim must fill into `sim-integration-notes.md`.
  - Tests and sanity checks: grade distributions by position, stars grade higher than backups, a 50-yard TD run
    with two broken tackles lands near the G2 example.
  - **Research (2026-11-17):** `docs/research/per-play-grading.md` (R1–R8 and the sanity targets): 0.5-step action
    values; weight = difficulty × importance, capped; per-facet rates shrunk toward the middle for small samples
    (sum ÷ (reps + k)); a small per-rep baseline so clean reps count in fault-based facets and empty reps cost a
    little in credit-based ones; each position scaled against a calibration league (game grade ≈ 62 + 15·z, shown
    from 10 snaps).
  - **Season grades (Rob, 2026-11-17):** a player who plays very well **with a big workload** must be able to reach
    **90+**. Season grades are **stretched per position** (about ×1.2–1.35 on the snap-weighted average) and the
    small-sample shrink means more good reps make a grade *more extreme*, never higher by volume alone. Targets:
    2–6 % of qualified starters 90+ per position; no-event players about 62; per-position means within ±2.
    **Season grades need tuning**: keep the stretch, shrink and band values in data and show the season-grade
    distribution by position in the viewer.
- **Jump-in context (G3).** A "game context" snapshot builder (score, clock, down and distance, field position,
  drive summary, momentum, key stats, in-game injuries, fatigue, opponent tendencies, the coordinator's suggested
  play) as data the UI will show. Fill from placeholder state; note what the sim must supply.
- **Career timeline (7.10).** Per player and coach: draft, teams, contracts, injuries, awards, milestones, grades
  by season.

### Out of scope (don't build)
- Any game UI or layout (Topic 9 describes it; you build the data behind it), gamepad controls, accessibility;
  Unreal or any `unreal/` change; wiring into `sim/` (notes only).
- Call-and-result 2D replay and 3D big-play clips (need the sim's play data; G1, V6): note the data needed.
- Honours (8.9), mods, scenario mode (X8), coordinator trust (7.8, V7), game priority suggestions,
  single-position mode, "key moments / 4th quarter only", the pre-snap protection controls.

## 5. Architecture and rules
- Same as before: everything in `mgmt/`, `data/`, `tools/league/` and `docs/`; pure C++20, doctest, no Unreal
  headers; PCG32 seeds, same seed → byte-identical output; **data-first** (every number, list, label and weight).
- **The UI-facing model is data.** To-do items (with areas and actions), delegation settings, suggestions, why
  breakdowns, confidence stages, context snapshots, shortcuts and grades all export to JSON, so the future UI and
  the viewer read the same thing.
- **The fog stays a separate knowledge layer**; provenance, confidence, grades and staff-rating display go
  through it.
- **AI and user teams play by the same rules** and use the same to-do, suggestion and delegation logic.
- **Invariants checked every simulated day** (from Topics 3–6) stay on, plus:
  - every Decision item is resolved by its deadline (by the user or the owner); every item has an owner and an area
  - no delegated action breaks a policy or a guard
  - no duty held by more than 3 coaches; play calling and HC game management never shared; loads and
    effectiveness match A4
  - settings locked at setup never change unless Commissioner mode is on (and the badge is set)
  - save → load → continue matches the uninterrupted run
- **Viewer** (vanilla JS, no CDN, inline SVG; versioned JSON, bump `schemaVersion`, update `SCHEMA.md`). Add pages:
  - staff chart by duty and by coach (loads, burnout, coverage, group grids, ratings by age)
  - a user team's to-do list through a sample week and an offseason phase: items by area, roll-ups, stops,
    suggestions, "More info", what delegation did
  - who handles what (owners, modes, policies, durations) and a delegation log with guard checks
  - why breakdown samples (a rating, a contract ask, morale, an effective coach rating) with confidence stages
  - shortlists and alerts
  - difficulty comparison: same seed under Easy and Brutal
  - setup presets side by side, and the settings lock
  - grades: distributions by position, one game's action breakdown, season grade leaders
  - game-day decisions log: 4th downs and 2-point tries by head coach trait
  - records, almanac (cross-linked), awards and power rankings, career timelines
  - saves and speed: timings vs X7, save sizes, migration and determinism checks
- **Shared files:** no changes outside those folders, except new subdirectories in the root `CMakeLists.txt` if
  needed. The sim session owns `sim/`, `unreal/`, `tools/tune/` and `docs/tuning-*`.

## 6. Milestones (each ends green: builds, all tests pass, reports and viewer regenerated)
| # | Milestone | Done when |
|---|---|---|
| MG34 | Gap check (Part A) | `topics-7-8-gaps.md` written |
| MG35 | Coaching staff | See §3 |
| MG36 | Scouting and hiring | See §3 |
| MG37 | Transactions and draft | See §3 |
| MG38 | User teams and saves | User team(s), scripted user policy; versioned saves with migration, autosave after major events, save points setting, multiple franchises; save → load → continue determinism tests |
| MG39 | Calendar, sim controls, speed | Phases, checklists, Key dates; advance by day / week / phase / next stop / date; next-stop text; Fast-forward and hard stops; live-event steps; progress API; shortcuts per phase; fast multi-season sim; timings vs X7, worst offenders fixed |
| MG40 | To-do list | Item model with areas and one-click actions, generation from every system, roll-ups, "More info" glossary, snooze, filters, deadlines, missed-deadline handling, default and hands-on stops; viewer page |
| MG41 | Suggestions and delegation | Suggestion component; jobs, owners, modes, policies, durations, I2 defaults, results by ratings; never-stupid guards; policy, guard and legality tests; viewer pages |
| MG42 | Why breakdowns, confidence, difficulty, setup | Provenance API with definitions, contributions and "what would raise it"; confidence stages; numbers-vs-words data; management presets wired in, on-field level stored; setup presets and save-as-preset; settings lock and Commissioner badge; difficulty comparison page |
| MG43 | Shortlists, alerts, compare | All §4 items; viewer page |
| MG44 | Commissioner, editors, import / export | Edit API, multi-team control; JSON import / export with validation; round-trip tests |
| MG45 | Grading | Action catalogue (data), placeholder action generator, game / season grades, bands, grade fog, hooks into development / pay / morale / fog / awards; sanity tests; grades page |
| MG46 | Involvement, game day, history | Involvement per game; game-day decision model with HC suggestions and "let the HC decide"; placeholder results use 4th-down / 2-point choices; context snapshot; records, history, awards, power rankings, almanac, career timeline; stat sanity checks extended; sim notes |
| MG47 | 30-season soak + review pack | 30 seasons, every system on, user team delegated, saves round-tripped on random days; speed and sanity numbers; `topics-7-8-review.md` |

If a milestone gets stuck after a real effort: log what's failing in the progress log, make the smallest safe
choice and move on. Never skip silently.

## 7. Git
- Work in the **existing worktree `E:\football\.claude\worktrees\topics-1-2`**, never in `E:\football` itself. Its
  branch `mgmt/topics-3-6` is fully merged into `main`, so start fresh: **`git switch -c mgmt/topics-7-8 main`**.
- **Rob authorises a commit at the end of each milestone** on that branch. Message style `MGn: <what>`, with the
  session's Co-Authored-By line.
- **Never push, never merge into `main`, never rewrite history, never commit build output.** Merging is Rob's call,
  confirmed in your own session.

## 8. Logs
- **Inference log:** `docs/handoffs/topics-7-8-inferences.md` (same columns). Expect many in the to-do list (what
  becomes an item, urgency, roll-ups), delegation policies and guards, workload numbers, why-line wording,
  grading weights, difficulty presets and save migration.
- **Progress log:** `docs/handoffs/topics-7-8-progress.md`: after each milestone what was built, the test count, the
  commit hash, anything skipped or failing, and the exact next step. Keep an architecture section so a fresh
  session can resume.
- **Sim integration notes:** keep §3.7 current (the `CoachingContext` fields); add the grading action stream,
  involvement levels, game-day decisions, the context snapshot, the on-field difficulty level and anything the 2D
  replay will need.

## 9. Finish
When MG47 is done (or everything left is blocked), write **`docs/handoffs/topics-7-8-review.md`** with:
- the exact commands to regenerate reports, and which viewer pages to open first
- the **top 15 inferences** to review, sorted by impact
- the MG34 gap table with what's now built
- 30-season soak numbers:
  - season and soak timings vs X7; save size and load time by season
  - decisions reaching the user per week with default stops (the about-5-minutes-a-week budget); to-do items per
    week by type, before and after roll-ups
  - share of decisions resolved by delegation; policy blocks; **delegation-guard violations (must be 0)**
  - coach loads (share stretched / overloaded), burnouts per season, coach ratings by age, retirements by age
  - grade distributions by position; award winners' grade ranks
  - how difficulty presets change outcomes
- known gaps

Put a short summary at the top of the progress log.
