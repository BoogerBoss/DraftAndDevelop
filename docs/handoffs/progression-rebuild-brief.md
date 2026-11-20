# Progression rebuild — brief for the management session

_From the design session, 2026-11-19, at Rob's request ("Write and send it"). Overnight job. Everything below is
approved design; every number is a placeholder that needs testing and tuning._

## Ground rules (unchanged)
- Work in your worktree only. **Never touch `sim/` or `unreal/`.** Where the sim must read something new, fill it
  through management's adapter data if the sim already has the field; otherwise log it as a sim hand-off note
  (`docs/handoffs/sim-integration-notes.md` style) for the sim session.
- Data first (JSON), deterministic seeded `Rng`, doctest for every new rule.
- **Commit and merge only on Rob's word.** Never push. Ask before anything destructive. No build output in git.
- Overnight: when a detail isn't specified, take the documented recommendation or the simplest reading, log it as a
  numbered inference (continue `topics-3-6-inferences.md`, or start `progression-rebuild-inferences.md`), and keep
  going. Don't stop to wait for an answer.
- Keep a progress file (`docs/handoffs/progression-rebuild-progress.md`) updated after each stage, so the morning
  report is easy.

## Read first (source of truth, in this order)
1. `docs/design/progression.md` — the whole model (§1 columns, §2 potential and the 92 cap, §3 how a player is built,
   §4 development dials, §5 the weekly step, §6 decline, §7 injuries, §8 offseason, §9 leadership and hustle, §10 what
   you see, §11 AI, §12 soak checks).
2. `docs/design/proposals/02-draft-classes.md` — **approved 2026-11-19**: the stacked-roll generator, no named types.
3. `docs/design/proposals/26-proficiency-position-or-role.md` §4–§5 — proficiency growth and "his role".
4. `docs/design/proposals/27-traits-alignment.md` — one person model, the trait list (§1–§4).
5. `docs/design/proposals/31-consistency.md` §2 — off weeks in the practice grade, re-centred.
6. `docs/design/proposals/33-injury-impact.md` §3–§6 — owed losses, earning back, concussions, potential loss.
7. `docs/design/proposals/03-scheme-knowledge.md` — **approved 2026-11-19**: scheme knowledge in the same weekly step.
8. `docs/design/00-systems.md` §3–§6, §9, §11 — the summaries; 00 wins if anything conflicts.
9. `docs/research/position-tiers.md` — position star-share targets (odds, never caps).

## What goes
`develop_one_year` (yearly development), development archetypes and `ageShift`, `prospect-types.json`, value-slot /
target-overall calibration in `generator.cpp draft_class`, `maxPotential` 97, the one-number potential, the yearly
`growthNoise` / `declineNoise`, prospects' 0.7-snap yearly development stand-in, the composure name.

## Stages
Build in this order. After each stage: full tests, a 10-season run, update the progress file. After the last: the
20-season soak.

### Stage 1 — The player record and save migration
- Per player: **body** (height, arm length, hand size, weight now, settled weight); **per-rating potential**;
  **room**; **development dials** (growth timing, peak start, peak length, decline rate); per-column peak / peak-end /
  cliff ages derived from position base ages + dials; **background facts** (draft age, school level, international,
  position convert, two-sport, new to the game, junior, college injury); **readability** (prospects).
- Hidden traits on **1–20** (old ÷ 5, rounded, for saves); **composure → clutch** everywhere (data, code, tools —
  `make_sample.py` still says composure). Coaches gain the mind traits: learning, adaptability, consistency,
  concentration, clutch (#27 §3).
- **Scheme proficiency** map per player and coach: scheme → {value, peak, years in it, last season used} (#3).
- **Migration** for existing saves and the 1946–2026 set history: derive per-rating potentials, room and dials from
  what each player has now (a sensible reading is fine; log it).

### Stage 2 — The generator (#2 §1–§8)
- Order: position volume (slow random self-correcting trends, capped about ±25 %, nothing reads league schemes;
  this year's roll on top) → class level (±1–2) and position-in-class level (±3–5, tails) → background facts → body
  (per-position bell curves with hard limits; weight given height; arms given height) → talent (±7, tails) and room
  (skewed, median 11, tails, more when younger) → **every rating rolled on its own** on its position's bell curve
  (centre moved by talent and body, ±8, standout tails; **no area tilts**; body-only links) → each rating's potential =
  current + room × column factor (speed/movement 0.25, size/strength 0.6, technical 1.2, mental 1.3) ± noise, never
  below current; older prospects get less physical room by the body-maturity table → dials with **wide (6 %, 2.5×)
  and extreme (0.5 %, 4×) tails** → person layer (independent 1–20 bell curves with tails) → **measure the class**
  (draft value; class and per-group labels barren / weak / normal / deep / elite) → guardrails that only catch broken
  data.
- Caps: single ratings to 99; generated overall potential capped at ~92 (the cap holds when talent rolls past it);
  no separate kicker cap.
- Body mismatch → generated at the position the body fits, flagged as a possible convert (kept for testing).
- **One generator** for prospects, veterans at league start and the set history (aged forward). Staff stay as today
  apart from the mind traits; build the generator so a staff instance can plug in later (#13).
- **College year** at the league-year rollover: each prospect's gain rolled per year (0–35 % of each column's room,
  centred ~15 %, tails, following his growth timing); ~5 % lose 1–3 in a column. Next year's class generated at
  draft-day truth and back-dated one college year.
- Juniors 28 %; declare chance per #2 §6. International 3.5 % in 2027, +0.5 points a decade, cap 6 %.
- Position shape (#2 §11): per-position bell curves plus elite share, spread and class share (RB class share 3 → 4;
  TE drop `rookieGapBonus`; kickers no own cap).

### Stage 3 — Scouting reads of the new prospects (#2 §9)
- **No headline type, no visible profile groups.** Scout lines ("what the scout says") from the scout's per-rating
  belief through his bands: room now vs later, growth timing, body, standouts and holes, style. **Placeholder text
  is fine** — a small line set; Rob knows the full library comes at implementation polish (log what you wrote).
- **Projection difficulty** from the rolls and facts **plus the readability roll** (~60 % factors / 40 % roll, tails;
  a visible reason when hard: inconsistent tape, limited film, out of position or unusual scheme, played hurt,
  coaching change): wider, slower-narrowing potential bands (~30 wide hardest at 21, ~18 easiest), lines wrong up to
  ×1.5 as often.
- **Scout leanings** (0–2 per scout): band shifted ±2 overall, ±3 potential on prospects a leaning touches.
- No built-in misreads (System-product overrating is gone). Potential bands keep #25 §3b's floor and offset.
- Peak length and decline never shown. **Hindsight** after the fourth pro season: the rolls as words ("late bloomer,
  long prime") on the Draft profile tab.

### Stage 4 — The weekly step (progression.md §5–§9)
Every week, every rating: **Growth = (natural + practice + games) × cost(room, level), minus decline.**
- §5a natural: his dials' curve × room, physical tapered by body maturity; every week of the year.
- §5b practice: #22's levels and focuses (already built) feed per-rating training; fatigue scales value (#32).
- §5c games: snaps train the ratings of **the role he filled** (#26 §5), per-role snaps estimated from the depth
  chart until the sim reports them.
- §5d practice grade: with **#31 off weeks** (one-sided, re-centred ≈ +1.1), **scheme understanding** from #3 §5,
  #28's shown vs true grade (growth reads true).
- §5e column multipliers incl. wear ×0.8 / ×0.6; §5f grade factor; §5g cost.
- §6 decline from the dials and per-column ages; §8 offseason incl. weight-room and conditioning volume; §9
  leadership and hustle.
- Overall never more than +3 above overall potential; soft potentials +3 per rating max; hard potentials stop.

### Stage 5 — Injuries that waited on the rebuild (#33 §3–§6)
Owed current-rating losses, earning them back (owed points count as natural room even past his peak; no practice or
game growth while out), concussions (the only mental damage), permanent potential loss by tier.

### Stage 6 — Proficiency and scheme knowledge in the same step
- **#26:** position proficiency growth weekly; practice and retraining cap at 90; a listed backup learns his
  position to 90.
- **#3:** six defensive families (front + coverage base) replacing the separate front / coverage choice; similarity
  tables; weekly growth = base (players 0.12, coaches 0.16) × activity × learning × teaching × coachability × room ×
  relearning, room = (20 − P) ÷ (23 − P) **× 0.4 from 14 to 17, × 0.25 above 17**; cap = max(head coach,
  coordinator) for players, knowledge rating for coaches; fade per 04 A2; team proficiency (display and AI);
  play-caller factor × (0.7 + 0.3 × P ÷ 17), rising to 20 (×1.05 at 20; Rob 2026-11-19); interim caller keeps the scheme mid-season at his own
  proficiency; prospects get a college scheme (4–9, 1–3 elsewhere). Per-player mental offset and assignment-error
  multiplier go to the adapter **only if the sim already has the fields**; otherwise a hand-off note. Check the
  growth targets in #3 §4 (average player: Expert ~season 4, 20 in 8–10; average coach 20 in 12–15).

### Stage 7 — The rest of #27
Clutch grows with big-game experience (~+1 per two seasons of playoff and late-and-close snaps, max +3, never past
20); coaches' personality drift with age and toward the staff above them by coachability (#27 §4).

### Stage 8 — What you see (report viewer and export)
Development label (progression.md §10), sources of growth by sign only (#30), scout lines, readability reason, band
width and meter, hindsight words, class and group strength labels, scheme proficiency views (#3 "What you see").

## Checks to report in the morning
- Tests: all management and sim tests; CTest; viewer and contract checks.
- **10-season and 20-season soaks:** 0 FAIL, 0 roster or cap violations.
- **League mean overall flat** (slope ±0.1; it was −0.22 over 10 seasons before this work).
- **Rookie overall by round band** (#2 §8 watch items: round-1 arrival 60–79, median ~69; potential median ~84;
  rounds 2–3 ~62, 4–7 ~56, undrafted ~50).
- **Development measures** overall and per round band (#2 §5; test measures only, never player labels): arrives
  within 6 of potential ~20 %, room 15+ ~25 %, room 3 or less ~5 %, most growth after year 3 ~10 %, peak ends 2+
  years before his position's base ~10 %, 2+ years after ~10 %.
- **Outlier watch** per 10 seasons (#2 §5): elite into mid-30s at non-QB 2–4, elite by 22 3–5, bloomer from nowhere
  3–6, early cliff 3–5, a 95+ rating on a sub-75 overall ~1–2 per class.
- **Position star shares** vs position-tiers.md targets (QB ×1.2–1.5, RB ×1.2–1.5, WR ×1.2–1.3, TE ~×0.7, OL ~×1.0,
  Edge ~×1.0, LB ~×0.7, CB ~×1.0, S ~×0.8–0.9; K/P rare at the top through low volume).
- Class and group strength spread (modest overall, aggressive by group); position volume trends (drift and
  reversion, no lock-in); body limits never broken.
- Practice grade mean (~60) with off weeks; share reaching potential by room and timing; overall past potential ≤ +3.
- #33: owed losses earned back; potential loss by tier. #3: learning period after a scheme change; growth targets.
- Everything you had to infer, listed by number.

## Not in this job
Staff generation through the new engine (#13 designs it), the full scout line library (polish), sim-side reading of
energy, resilience, coach traits and per-role snaps (the sim session's queue), #4 tendencies (under review).
