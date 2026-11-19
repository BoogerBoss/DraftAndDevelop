# #31 Randomness — proposal

_Status: proposal for Rob's review (2026-11-18). Group 2 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

## What exists today
**Docs (they disagree, in order of date)**
- **02 #10 and its pool row:** "Randomness slider — keep, as a league setting" (a **development** randomness slider,
  from OOTP's talent-change randomness; research/management-feature-gaps.md). 02 2b: year-to-year growth varies with
  playing time, personality, coaching, team composition "plus the randomness slider".
- **09 7a:** a realism slider called randomness was listed, then "**Randomness removed until defined** (00 design
  backlog #31, Rob 2026-11-18)".
- **00 §11:** "A randomness slider is dropped for now (design backlog #31)."
- **00 backlog #31 (was C4):** "09's realism slider is undefined. Decide whether a **play-outcome luck** setting is
  wanted at all (it would sit in the one engine, so it affects played and simmed games alike); **development luck stays
  with item 1**."
- **progression.md (approved after the backlog):** §5d lists "**Randomness:** small noise once #31 defines it (held
  until then)" in the weekly practice grade; open point 2 lists randomness (#31) as TBD. Principles 8–9: **busts come
  only from scouting, performance and injuries**, never from a built-in shape; every growth curve delivers the same
  total.
- **07 principles, 7.2:** played, coached, called and simmed games run **the same deterministic sim**, so you can jump in
  at any snap.
- **09 7c:** no rewind, no ironman, autosave after every major event, one save per franchise.
- **Hidden ratings (02 2a; sim-integration-notes §2):** **consistency** (play-to-play variance), **composure** (late and
  big moments), **concentration** (lapses: drops, busts). Fog notes already include "Up and down week to week" for low
  consistency (data/fog/fog.json). Tendency **aggression** "raises variance, not quality" (02 P2).
- **Events (09 7a):** event frequency and event style (steady / calm / chaotic) are their own settings.

**Code**
- **Sim:** one PCG32 per game, seeded; never `rand()` (sim rng.h). Per-play noise exists (e.g. the QB's misjudgement of
  windows, scaled by his ratings). No in-game fatigue, no consistency yet. The sim session is holding randomness work
  until this is defined.
- **Management:** PCG32 wrapped with keyed streams (`fork(label)`, hashed keys) so results don't depend on how you step
  (handoff MG1, MG7: tested identical across stepping styles). `rules.sliders.developmentRandomness` (default 1.0, range
  0–5) scales `growthNoise` 0.35 and `declineNoise` 0.15 in the **yearly** development step (development.cpp). Nothing
  else reads it. progression.md replaces that yearly step with a weekly one.

## Principles
1. **Randomness lives in ratings, not in a dial.** Who wins a rep comes from the players' ratings plus a seeded draw;
   how wide the draw is comes from the players' own hidden traits (consistency, composure, concentration).
2. **One engine, one set of rules.** Whatever randomness exists applies to played and simmed snaps alike (07); the only
   exception already agreed is the per-skill gameplay sliders on snaps played at the Play level (00 §11).
3. **Same save + same decisions = same result.** Every draw is seeded and keyed (sim per game; management per
   subsystem and item), so stepping style, speed or screen never change an outcome.
4. **Luck must read as cause.** A good or bad outcome should trace back to visible state (a low-consistency player, a
   rookie, rust, wear, a tough matchup), never to an invisible dice setting (genre review: storylines that read as dice
   rolls).
5. **Development surprises come from scouting, performance and injuries** (progression.md principle 8). Random growth
   noise would be a fourth, hidden source, so it stays tiny or absent.

## The design

### 1. What is random on the field (the sim)
| Source | Where | Scaled by |
|---|---|---|
| **Per-rep execution** (a throw's placement, a cut, a block's win, a catch) | each contest the sim resolves | the ratings in the contest; spread × **consistency** |
| **Reads and decisions** (QB window misjudgement, defender's key) | as now in the sim | play recognition, anticipation; **aggression** tendency widens the spread, not the mean (02 P2) |
| **Lapses** (drops, busted assignments, late reactions) | rare per-play events | **concentration**; more when energy is low (#32) or rust is high (04 T2 works through ratings) |
| **Big moments** (late and close, playoffs) | spread shift | **composure** |
| **Game form** (a good or bad day) | one draw per player per game | **consistency** (below) |
| **Ball physics** (bounces, tips, fumbles' direction), **weather**, **officials' errors** (only lowerable, 08 X2), **injuries** (#32, #33) | as the sim models them | their own rules and realism sliders |

- **Game form:** each player gets one offset per game, drawn N(0, σ) with **σ = 0.5 + 3.0 × (1 − consistency ÷ 20)**
  rating points, applied to his technical and mental ratings for that game (ratings only, 04 T2's rule). A
  high-consistency veteran barely moves; a low-consistency player has real good and bad Sundays, which matches the fog
  note "Up and down week to week". Placeholder sizes; the sim session tunes them.
- **Per-rep spread × consistency:** the sim's existing noise terms take a multiplier 0.8 + 0.4 × (1 − consistency ÷ 20)
  (0.8 for the steadiest, 1.2 for the least steady). Means don't move.
- **Seeds:** each game's stream comes from (save seed, season, game id), as management already does (MG7). Jumping in
  continues the same stream; your own inputs change what happens next, as they should.

### 2. What is random in development
| Source | Status |
|---|---|
| **At generation:** prospect profile, growth curve, rating potentials, natural-growth share (~80 %, "varied per player", progression.md §2), peak and cliff ages | **Yes** — this is where hits and busts are born, and scouting fog hides it |
| **Weekly practice grade** (progression.md §5d) | **Yes, small:** N(0, σ) per week with **σ = 2 + 4 × (1 − consistency ÷ 20)** grade points. Over a season it averages out; week to week it gives readable ups and downs in the Friday report (#28 then adds the staff's reading error on top) |
| **Game grades** | come from the sim's play-by-play, so they already carry the on-field randomness above |
| **Injuries and their impact** (#33) | seeded draws inside the ranges #33 sets |
| **Weekly growth and decline amounts** | **No extra noise.** The old yearly `growthNoise` and `declineNoise` go with `develop_one_year` |
| **Personality drift, scheme learning, proficiency** | no noise beyond their inputs |

- Why no growth noise: weekly noise sums to almost nothing over 52 weeks, so it adds no texture; a seasonal "lucky
  year" factor would create busts and booms that aren't scouting, performance or injuries. The texture Rob wants
  (breakouts, stalls) already comes from the **growth curves** (progression.md §4), which are random at generation and
  hidden.

### 3. Settings
- **No randomness setting**, on the field or in development.
  - **On the field:** a luck dial would move every simmed and played result together, shifting every calibrated stat
    and grade; luck can't be separated from ratings in an emergent sim; and the specific realism levers people actually
    want already exist (injury rate, penalty rate, fatigue, rust, official error rate; 08 X2, 09 7a).
  - **In development:** the outcome spread that players argue about (busts vs steals) is set by **fog** (management
    difficulty's fog strength, 08 I3) and by class generation (#2, #21), not by noise after the draft.
- **Events keep their own style setting** (steady / calm / chaotic, 09 7a): that is the storyteller's randomness, and it
  stays.
- So: remove `developmentRandomness` from the rules sliders; 02 #10's "keep" and 02 2b's "plus the randomness slider"
  become stale text **if Rob agrees** (they are earlier approved decisions, so this is Question 1).

### 4. Fairness checks (no clustering by design)
Draws are independent; real football has streaks, and the game shouldn't smooth them. But the soak watches for
unfair clustering that would read as bugs (genre review: randomness that clusters unfairly): e.g. one team's injury
count per season, the same player's form over a season.

## What you see
- Nothing labelled "luck". Consequences show through what already exists: game grades, the Friday practice grade, and
  scout notes on consistency ("up and down week to week", "steady as they come"), fogged as hidden ratings are (02 F6).
- The Front Office Handbook explains that outcomes come from ratings plus a fair draw, that consistent players vary
  less, and that the same decisions replay the same way.

## AI teams
Same draws, same seeds by the same rules. No AI-only randomness.

## Interactions
- **Sim session (unblocks it):** per-rep spread × consistency, game form per player, lapses by concentration, composure
  in big moments, seeded streams per game. No luck slider to build.
- **progression.md §5d:** practice-grade noise defined; §5 has no growth noise.
- **#28:** shown grade = true grade (with this noise) + reading error.
- **#32 / #33:** energy and rust feed lapses through ratings; injury draws seeded.
- **#2 / #21:** generation randomness and the draft soak set the bust and hit rates.
- **08 I3 / X2, 09 7a:** settings lists lose "randomness".

## Soak checks
- Game-form spread: weekly game-grade standard deviation by consistency band (low clearly wider than high).
- Same seed, same decisions → identical season (already tested in management; extend to the 11v11 sim).
- Team injury counts per season against a Poisson spread (no team far outside by chance more often than expected).
- Practice-grade weekly spread by consistency; season-average grade unaffected by the noise.

## Build notes
- **Rules:** remove `sliders.developmentRandomness` (classic-pro.json, rules.h/.cpp, soak.cpp,
  franchise.cpp, tests).
- **development.json:** drop `growthNoise`, `declineNoise` with the weekly rewrite.
- **practice.json (or development.json):** practice-grade noise σ terms.
- **Sim:** consistency multiplier on existing noise terms, a per-player per-game form draw, lapse chance from
  concentration, composure shift late and close.

## Questions for Rob
1. **No randomness setting at all** (drop `developmentRandomness` and make 02 #10 / 02 2b's slider stale)? _Recommend
   yes: fog strength and class generation already control the bust/steal spread._
2. **No play-outcome luck setting** in the one engine? _Recommend yes; randomness is per-rep, scaled by ratings._
3. **Game form** per player per game from **consistency** (σ 0.5–3.5 rating points)? _Recommend yes; it gives
   consistency a clear job and matches the existing fog note._
4. **Practice-grade noise** σ 2–6 grade points by consistency, and **no noise** on weekly growth or decline?
   _Recommend yes._
5. Tell the sim session it can start: per-rep spread × consistency, game form, lapses, composure, seeded per game?
   _Recommend yes, once 1–4 are settled._
6. **Consistency:** hidden traits on #27's 1–20 scale: this proposal was written on today's 1–99 code scale; the
   review converted the three σ / spread formulas to ÷ 20 (shown in the text). If Rob keeps 1–99 (#27 Q1), revert.
   _Recommend: 1–20._
7. **Consistency:** one rating-modifier order on game day: **true rating → × position proficiency (#26) → scheme
   offset (#3) → rust (#32) → morale (05 L2) → game form (#31) → in-game energy (#32)**. #3 and #26 stopped at
   morale; #31 and #32 didn't place theirs. _Recommend: yes._
8. **Consistency:** the practice-grade noise model across #31, #28 and #24 is one chain: **true grade = model + this
   noise (σ by consistency); shown grade = true + #28's reading error; the shown grade carries the meter** (#24
   updated). _Recommend: yes._
