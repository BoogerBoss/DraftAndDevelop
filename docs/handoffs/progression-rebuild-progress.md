# Progression rebuild — progress

Brief: the design session's combined progression rebuild brief (2026-11-19, overnight job). Sources: progression.md,
#2 (draft classes), #26 §4–5, #27, #31 §2, #33 §3–6, #3 (scheme knowledge). Every choice the sources didn't pin down
is in `progression-rebuild-inferences.md` (P1, P2…). Nothing committed; commit and merge only on Rob's word.

## Status by stage

| Stage | What | Status |
|---|---|---|
| 1 | Player record: body (+ settled weight), per-rating potentials, room, talent, development dials, per-column ages, background facts, readability; hidden traits 1–20; composure → clutch; coaches' mind traits; scheme knowledge maps; migration function | Built |
| 2 | One generator (stacked rolls): position volume trends, class and position-in-class levels, background facts, body first, talent and room, every rating on its own, potentials by column, dials with tails, person layer, class measured after; college year; back-dated next class; juniors and declare chance; international share | Built |
| 3 | Scouting reads: no types; scout lines from the scout's belief; projection difficulty (factors + readability roll, reasons); scout leanings on prospects' bands; hindsight words | Built |
| 4 | Weekly step: natural (timing × room, body maturity), practice (this week's units), games (snaps by role), practice grade (off weeks re-centred, scheme understanding), column multipliers, cost; decline per column with the cliff; offseason volume; leadership and hustle | Built |
| 5 | Injuries: owed current-rating losses, earning back (×1.6–2.5 by healing, owed points as natural room), concussions, potential loss by tier | Built |
| 6 | #26 proficiency weekly (practice to 90, games past it); #3 six defensive families, similarity, weekly growth and fade, caps, team proficiency, play-caller factor, starting knowledge, learning period in placeholder results | Built |
| 7 | Clutch from big-game experience; coaches' personality drift (age, toward the coach above by coachability) | Built |
| 8 | What you see: development label, sources by sign, hindsight words (Practice tab); scout lines, band width, hard-read reasons (draft board); team and staff scheme knowledge, players still learning (Game plan tab); rolls and background on the player page | Built |

## What went

`develop_one_year`, development archetypes and `ageShift`, `prospect-types.json` and `development-archetypes.json`
(no longer read), the target-overall curve and `maxPotential` 97, the one-number potential, the yearly growth and
decline noise, prospects' 0.7-snap yearly stand-in, the veteran pre-aging step, the generator's rating-to-rating links,
the TE `rookieGapBonus`, the offseason programme's lump gain, the composure name.

## Runs

Five 10- and 20-season runs tuned the placeholders (P49–P60); the numbers below are the final settings.

### 20 seasons (`docs/reports/franchise/soak-20-seasons.md`, seed 2027, 32 teams)
- **0 FAIL**, 22 watch items of 106 checks; **7,305 days checked, 0 with a roster or cap violation**.
- **League mean overall flat:** slope **0.00** a season (target ±0.1; it was −0.22 over 10 seasons before this work).
  Season by season it stays between 69.3 and 70.3 for all 20 seasons.
- **Ages back in range:** mean 26.6, starters 27.4, 30+ 16.1 %, 33+ 3.7 %, 35+ 1.2 % (oldest active 38, no 40+: watch).

### Morning checks (20 seasons unless noted)

| Check | Result | Target |
|---|---|---|
| Rookie overall, round 1 (median) | 68.7 | ~69 (arrivals 60–79) |
| Rookie potential, round 1 (median) | 82.5 | ~84 |
| Rookie overall, rounds 2–3 / 4–7 / undrafted | 62.3 / 56.8 / 48.9 | ~62 / ~56 / ~50 |
| Development measures: arrives within 6 of potential · room 15+ · room 3 or less | 27.1 % (watch) · 28.9 % · 2.6 % | ~20 · ~25 · ~5 |
| Most growth after year 3 · peak ends 2+ years before / after his position's base | 11.2 % · 11.5 % · 11.2 % | ~10 each |
| The same measures by round band (talent and development unlinked) | the two peak-end measures within ±1.2 points in round 1 and rounds 4–7 | within ±8 |
| Outliers per 10 seasons: elite into mid-30s · elite by 22 | 2 · 5 | 2–4 · 3–5 |
| Outliers: bloomer from nowhere · early cliff | 14 · 11 (both watch) | 3–6 · 3–5 |
| A 95+ rating on a sub-75 overall | 21 a class (watch) | ~1–2 |
| Stars (85+) by position, share ÷ roster share | QB 2.5 · OL 1.5 · S 1.2 · DL 1.1 · WR 0.9 · CB 0.7 · RB 0.5 · TE 0.4 · Edge 0.2 · LB 0.2 (all but DL watch) | QB / RB 1.2–1.5 · WR 1.1–1.4 · TE ~0.7 · OL / Edge / CB ~1.0 · LB ~0.7 · S 0.8–0.9 |
| Players 85+ · 90+ | 60 · 14 (90+ watch) | 50–200 · best at each position about 90–93 |
| Best at each position (last 5 seasons) | OL 92.8 · S 91.8 · K 91.6 · P 91.4 · QB 90 · CB 89.4 · DL 89.2 · TE 87.2 · WR 87.8 · RB 86.2 · LB 86 · Edge 85.2 | about 90–93 |
| Class strength | group talent spread within a class 2.9 × the class-to-class spread | groups swing more than classes |
| Position volume trends | drift and revert (max ±0.25, at the cap 2 % of group-seasons) | drift, reversion, no lock-in |
| Body limits | 0 broken | 0 |
| Practice grade mean | 58.5 | ~60 |
| 27+ within 2 of their potential | 73.8 % | not too consistent |
| Overall past potential + 3 | 0 | never |
| #33 owed points · lasting damage | ~316 players carry owed points at week 1; ~52 potential losses a season league-wide | earned back over about a season |
| #3 team knowledge · Expert players | offence 12.7, defence 12.0 (Competent / Proficient) · 3.4 % Expert | learning periods, Expert rare |
| #3 growth targets (unit test) | average player 7.8 after season 1, 12.3 after 2, Expert in season 5, 20 in 10; average coach 6.5, 9.8, Expert 7, 20 in 14 | ~8 · ~13 · season 4 · 8–10; coach 6.5 · 10 · 7–8 · 12–15 |
| Juniors · international · draft ages | 27 % · 4.3 % (2027–2046) · see the class reports | 28 % · 3.5 % +0.5 a decade |
| Injuries (unchanged) | 29 costing a game a team a season, 18 knocks, ACL 0.8, hamstrings 20 % | 25–70 · 15–60 · ≤2 · 10–25 |

### Watch items that moved (not structural; tuning work for #20 / #21)
- **Stars by position:** QB and OL over-index, Edge / LB / TE under. Position bell curves are still derived from
  positions.json (P10); #2 §11's per-position curves and elite shares are the knob. Edge and LB best players top out
  around 85–86.
- **90+ players:** 14 a season (old target 20–80, set for the old model). The design's own target is "the best at each
  position about 90–93"; most groups' best sit at 86–93.
- **Cap use at week 1:** 70 % (was 86 %). Fewer very high overalls make the market's contracts smaller; the market's
  top shares were calibrated to the old talent spread.
- **95+ rating on a modest player:** ~21 a class against ~1–2. Speed-position prospects now arrive near their adult
  athleticism (P52), so an elite speed rating on a raw corner is common.
- **Outliers:** bloomers from nowhere (14) and early cliffs (11) run high per 10 seasons.
- **Boards against the consensus:** teams' boards sit further from the public board (about 40 places in the first two
  rounds, was 30): potential is harder to read (P57).
- Unchanged from before tonight: revenue spread 1.28, RB / WR wear at the edges, top contract within 20 % of share.

### 10 seasons (`docs/reports`, regenerated with the final settings)
- **0 FAIL**, 24 watch of 106 checks; **3,653 days, 0 violations**; development soak 11 of 11.
- Mean overall 69.4 → 70.3 → 69.8 (a gentle hump while the generated veterans give way to drafted players: the
  last-five-season slope is −0.11, just outside ±0.1; over 20 seasons it is 0.00).
- Rookies: round 1 overall 69.1 (potential 82.8), rounds 2–3 62.1, 4–7 56.8, undrafted 48.8. Draft ages 20: 3.6 % ·
  21: 25 % · 22: 42 % · 23: 22 % · 24: 6 % · 25+: 2 %.
- Class labels mostly normal (one strong, one weak in nine classes); position-group labels across those classes:
  normal 57 · deep 16 · weak 18 · elite 10 · barren 7.
- Reaching potential (27+, within 2), by room: under 9 → 99 %, 9–15 → 84 %, 16+ → 44 %; by timing: front-loaded 82 %,
  even 74 %, back-loaded 52 %. Lasting potential damage a season: Major 44, Severe 5, Serious 4.

### Checks
- **Management tests 213 of 213** (321,676 assertions); **sim tests pass** (33,946 assertions; the sim is untouched).
- **CTest 6 of 6** (both configurations generated, contract and headless viewer checks).
- **Viewer** 85 checks, **contract** 40,311 checks on `docs/reports`. Checked by hand in the browser: the Practice
  tab's Development table (labels, sources by sign, owed points, hindsight words), the draft board's scout lines /
  band width / hard-read reason, the Game plan tab's defensive family, team knowledge, staff numbers and players
  still learning.

_The development measures (formerly "outcome shares") are test measures only, never labels on players (Rob 2026-11-19). The play-caller's scheme factor rises to 20 (17 ×1.0 … 20 ×1.05); both the 10-season reports and the 20-season run were redone with them (20 seasons: numbers identical to the run before; only the check names changed)._

## Hand-offs
- **Sim session:** `docs/handoffs/sim-integration-notes.md` §2a (hidden traits 1–20 and clutch, scheme knowledge's
  mental offset and error multiplier, coaches' mind traits, snaps per role, game grades, trucking → leg drive).
- **Unused data files** `players/development-archetypes.json` and `players/prospect-types.json` are no longer read;
  kept until Rob says to delete them.
- **Not in this job (as the brief says):** staff generation through the new engine (#13), the full scout line library,
  the sim reading energy / resilience / coach traits / per-role snaps, #4 tendencies.