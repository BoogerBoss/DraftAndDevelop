# #32 Rust, fatigue and wear — proposal

_Status: proposal for Rob's review (2026-11-18). Group 2 of the implementation order. Not current until approved.
Every number is a placeholder to tune._

## What exists today
**Docs**
- **Three layers (04 #18, 00 §9):** in-game fatigue (sim) · season wear from hits taken · career health pool feeding
  aging and retirement (later, stage 6; 04 v1 scope).
- **Rust (04 T2, 00 §9):** builds without game snaps or shells / full-pads practice, and when returning from injury; a
  level; a small temporary drop in **technical and mental** ratings by level; **ratings only**, no scripted outcomes;
  worn off by snaps, shells and full pads; makes rest-only weeks a trade-off.
- **Injuries (04 #16, 00 §9):** from sim contact + fatigue + wear + hidden proneness.
- **Rotation (04 #21):** "keep fresh" / "grind it out" per group.
- **Travel (04 P5, 00 §9, 01 #13a):** tier → fatigue at kickoff, a small dip, a little wear; east-bound harder;
  **adaptability softens it** (Rob 2026-11-18); director of team operations reduces it; bye after Europe; transatlantic
  flight day chosen (09 Seg 2).
- **Ratings that touch this (02 2a, 09 6e):** stamina; **recovery** ("fatigue, mid-week"); **toughness** ("playing
  through pain and knocks, how quickly he's back from minor hits"). Medical rating **Conditioning** = fatigue recovery,
  load management, wear (02 P9); the **S&C duty** uses Physical + Conditioning (04 A4).
- **Facilities (06 U5):** weight room covers physical growth **and wear**; medical centre covers recovery and prevention.
- **Progression.md:** practice grade includes fatigue, wear and injury (§5d); **season wear lowers physical gains, down to
  ×0.8** (§5e).
- **Sliders (08 X2, 09 7a):** fatigue, rust strength, injury rate.

**Code and data** (mgmt practice.cpp, health.cpp; data/practice/practice.json, data/health/health.json)
- **Fatigue** (`PlayerFile.fatigue`, 0–1): weekly; × 0.55 carry-over each week, + practice days, + 0.25 × snap share per
  game. Taskmaster ×1.12 / Player's coach ×0.92 on practice fatigue. AI recovery week above team mean 0.42.
- **Rust** (0–1): +0.22 a week idle, +0.3 a week injured; −0.7 × snap share, −0.5 full pads, −0.35 shells; camp resets it
  to 0. Effect: technical −4 × level, mental −3 × level (`rusted_rating`).
- **Wear** (0–1): +0.045 × snap share per game × rotation (0.8 / 1.0 / 1.15) × weight-room facility; carries 25 % into
  the new league year. Wear lengthens injuries (games out × (1 + 0.8 × wear)); fatigue and wear weight who gets hurt.
- **Travel:** a strength-point penalty by tier (0 → 0.6), × 1.25 east-bound across 2+ time zones; intercontinental
  trips add 0.03 wear. Adaptability and operations not used yet.
- **Nothing reaches the sim yet:** the 11v11 sim has no in-game fatigue (sim-integration-notes §3.3–3.4 ask for it).

## Principles
1. **Four separate things, four time scales:** in-game energy (a play to a game), fatigue (days), wear (a season),
   career load (a career, later). Rust is the fifth, and it runs the other way: it builds with rest.
2. **Ratings only** on the field (04 T2): every effect is a rating change or a probability input the sim already reads.
3. **Every lever has a cost.** Rest clears fatigue and wear but builds rust; pads clear rust but add fatigue, wear and
   injury risk.
4. **States show as words** (09 6g): Rested / Tired, Worn, Rusty; the numbers stay hidden.
5. **Same rules for every team.**

## The design

### 1. In-game energy (the sim)
Energy **E**, 0–100, per player, live in the game.
- **Kickoff:** E = min(100 − 30 × F, Emax), with F = his fatigue (section 2) and **Emax = 100 − 20 × W** (wear,
  section 3). Travel fatigue arrives through F.
- **Drain per snap he plays:** effort × (1.35 − 0.7 × stamina ÷ 99) × conditions × fatigue slider.
  Effort: 1.0 light (QB handoff, a backside lineman on a quick pass) · 2.0 normal · 3.0 heavy (a carry, a deep route, a
  full-speed rush, a kick return). Conditions: heat and altitude from the city's climate (01 #13), 1.0–1.2.
- **Recovery off the field:** +2.5 × (0.6 + 0.8 × stamina ÷ 99) per snap on the sideline; +3 between quarters; +15 at
  halftime; never above Emax.
- **Effect (ratings only):** below 80, every speed/movement rating and strength −0.3 per point of E under 80 (E 60 →
  −6); technical −0.1 per point; mental unchanged (concentration lapses are the hidden rating's job, read as before).
- **Injury:** contact-injury chance × (1 + (80 − E) ÷ 40) below 80.
- **Substitution thresholds** (game plan rotation, 04 #21): out / back in at **keep fresh 82 / 92 · normal 72 / 88 ·
  grind 60 / 85**. QBs, OL and specialists never sub for energy above 50.
- **Targets for the sim to tune to** (placeholders, from pro snap-share norms): QB, OL ~100 %; CB, S 95 %+; WR1 85–95 %;
  LB 85–100 %; Edge 75–85 %; DL starters 60–75 %; RB1 55–70 %; TE1 70–90 %.
- **After the game** the sim reports each player's **game load** = energy drained ÷ 400 (a full-time starter ≈ 0.30).
  Until the sim exists: 0.30 × snap share × position factor (RB 1.2 · DL, Edge 1.1 · LB, OL, TE 1.0 · WR, CB, S 0.9 ·
  QB 0.7 · K, P, LS 0.3).

### 2. Fatigue (days to weeks)
**F**, 0–1, per player, updated daily (today's weekly value, made daily).
- **Gains:** each practice slot: type fatigue (#22) × intensity × coach traits (Taskmaster ×1.12, Player's coach ×0.92,
  as data) × participation (Full 1, Limited 0.5, DNP 0) × fatigue slider · each game: game load (section 1) · travel
  (section 5).
- **Nightly recovery:** F × (1 − n), n = 0.08 × (0.7 + 0.6 × recovery ÷ 99) × (0.9 + 0.2 × S&C Conditioning ÷ 20).
  At average ratings that is today's ~0.55 weekly carry-over. **Day off** −0.30, **Recovery slot** −0.22 (today's
  values).
- **Words:** **Rested** < 0.15 · **Fine** 0.15–0.35 · **Tired** 0.35–0.6 · **Exhausted** 0.6+.
- **Effects:**
  | On | Effect |
  |---|---|
  | Game | kickoff energy (section 1) |
  | Injury (practice and game) | chance × (1 + 0.8 × F) |
  | Practice grade | −20 × (F − 0.25) when F > 0.25 (Exhausted ≈ −7 to −15) |
  | Growth | through the practice grade, **and** each practice session's value × fatigue at its start: Rested ×1.0 · Fine ×0.9 · Tired ×0.6 · Exhausted ×0.25 (#22 §5, Rob 2026-11-19: overworking costs twice, deliberately); his load and session fatigue/injury scale the same way |
- **Typical levels** (targets): a starter on game day after a standard week ~0.10–0.20; after a Thursday short week
  ~0.30; after a recovery week ~0.05.
- AI recovery week stays at team mean F > 0.42.

### 3. Season wear (a season)
**W**, 0–1, per player.
- **Gains:** from **hits** in the sim: each contact event he takes or makes adds k × force (0.3 a routine block or
  engagement, 1 a tackle or being tackled, 2 a big hit or sack) × (1.2 − 0.4 × toughness ÷ 99) × weight-room factor
  (06 U5, today's facility effect); k (start 0.0015) is calibrated so the season shape below holds. Practice adds per
  slot: full pads 0.006, scrimmage and joint 0.008, shells 0.002, one-on-ones and team run 0.002, tackling circuit 0.001.
  Intercontinental travel 0.03 (today's value).
  **Until contact events exist:** per game, snap share × position factor (RB 0.065 · OL, DL, Edge, LB 0.05 · TE 0.045 ·
  S 0.04 · WR, CB, QB 0.03 · K, P, LS 0.004) × rotation (keep fresh 0.8, normal 1, grind 1.15, today's values).
- **Clearing:** −0.012 a week × (0.7 + 0.6 × recovery ÷ 99) × (0.85 + 0.3 × S&C Conditioning ÷ 20); a recovery slot
  −0.004 extra; **a bye week −0.05**; offseason weeks −0.04 (no games), which replaces today's 25 % carry into the new
  league year with the same result by camp.
- **Season shape** (targets): a full-time RB ends the regular season around 0.8 (Beaten up); OL ~0.6; WR, CB ~0.4; QB
  ~0.35; kickers ~0.05.
- **Words:** **Fresh** < 0.2 · **Some wear** 0.2–0.4 · **Worn** 0.4–0.6 · **Heavily worn** 0.6–0.8 · **Beaten up** 0.8+.
- **Effects:**
  | On | Effect |
  |---|---|
  | Game | Emax = 100 − 20 × W (worn players start lower and recover to less) |
  | Injury chance | × (1 + 0.6 × W) |
  | Injury length | games out × (1 + 0.8 × W) (today's `wearFactor`) |
  | Practice grade | −12 × (W − 0.3) ÷ 0.7 when W > 0.3 |
  | Physical growth (progression.md §5e) | ×1.0 at W ≤ 0.3, falling linearly to **×0.8 at W ≥ 0.8**, on size/strength/power and speed/movement |
- **Levers:** rotation, rest days (#22), fewer padded slots, the bye, a good S&C coach and weight room.

### 4. Rust
**R**, 0–1, per player (04 T2; today's numbers kept).
- **Builds:** +0.22 for a week with **no game snaps and no shells-or-pads work** (full pads, scrimmage, joint, shells,
  one-on-ones, team run, tackling circuit); +0.30 a week while injured; dead periods and the programme add +0.22 a week
  (no pads allowed) until camp.
- **Clears:** game snaps −0.7 × snap share; per slot: scrimmage −0.6, full pads and joint −0.5, shells −0.35, team run
  −0.3, one-on-ones −0.2, tackling circuit −0.1; **specialists** (K, P, LS) also clear −0.35 per special-teams slot.
  Limited participation halves clearing. Camp's padded days clear it the normal way (today's hard reset to 0 goes).
- **Words:** **Sharp** < 0.1 · **A little rusty** 0.1–0.35 · **Rusty** 0.35–0.65 · **Very rusty** 0.65+.
- **Effects:**
  | On | Effect |
  |---|---|
  | Game | technical −4 × R, mental −3 × R, × the rust-strength slider (today) |
  | Practice grade | −5 × R (out of rhythm) |
  | Injury | none of its own: a returning player's risk is the re-injury window (#33, 04 #17) |
  | Growth | none of its own |
- **Examples:** a starter after a recovery week (no shells, no pads) ~0.22 → about −1 technical on Sunday, gone after the
  game. A player back from 6 weeks out: 1.0 → −4 technical / −3 mental in his first game, ~0.3 after a full week of
  practice and a game, Sharp after two.

### 5. Travel
Added to F on the travel day (section 2), so it acts through kickoff energy and a little wear.
- **Tier load** (01 #13a tiers): local 0 · regional 0.02 · national 0.04 · cross-country 0.07 · intercontinental 0.15.
- **× 1.25 east-bound** across 2+ time zones (today's rule).
- **× adaptability:** 1.2 − 0.4 × adaptability ÷ 20 (1–20 scale, #27: a 20 travels at ×0.8, a 1 at about ×1.2) (00 §9, Rob 2026-11-18).
- **× operations:** 1.1 − 0.2 × the director of team operations' Organisation ÷ 20 (04 P5).
- **Transatlantic flight day** (09 Seg 2): flying late lands the whole load the day before the game; each day earlier
  removes a third of it by game day (jet lag passes), at the cost of practising at the away site (the planner offers
  only walkthrough, helmets, film and shells there).
- **Bye after a Europe trip** (04 P5) clears the extra wear with the normal bye rate.
- The placeholder strength-point penalty (`tierPenalty`) goes once the sim reads kickoff energy.

### 6. Medical and staff inputs
| Input | Acts on |
|---|---|
| S&C duty: effective Conditioning (04 A4) | fatigue recovery, wear clearing (sections 2–3) |
| S&C duty: effective Physical | physical growth (progression.md §5e, unchanged) |
| Prevention (average of head athletic trainer and S&C coach) | injury chance × (1.1 − 0.2 × prevention ÷ 20) |
| Weight room (06 U5) | wear gain (today's effect) and physical growth |
| Medical centre (06 U5) | treatment and prevention (today's effect) |

### 7. The weekly practice grade's health term (progression.md §5d)
Fatigue, wear and rust penalties above, plus **−5 for a week practised Limited through an injury**; the health term is
capped at **−25** in total. A DNP week has no grade.

### 8. Career health pool (later, stage 6 — hook only)
Each season adds that season's **average W** to his **career load**. Not designed here; the hook is that a career load
well above his position's norm brings his cliff age forward (02 2b) and raises retirement chance (02 #13). Its numbers
belong with #20 soak data.

## What you see
- **Words everywhere, numbers nowhere** (09 6g): fatigue, wear and rust as words with the state's colour-free label.
- **Player page → Development and health** (09 6a): medical block shows "Fatigue: Fine · Wear: Worn (rising) · Rust:
  Sharp"; the Why? lists the sources in words ("+ 3 full games running", "− bye week").
- **Team → Practice and training**, context column: counts by state (#22).
- **Depth chart:** a small state chip on worn and rusty starters.
- **Game day:** the pre-game screen lists Tired / Heavily worn starters; during games, key players' energy appears as a
  bar in the jump-in context screen (07 G3 already lists "key players' fatigue").
- **Front Office Handbook:** one card each for fatigue, wear and rust (factors and direction, no formulas, 09 6f).

## AI teams
Same rules. AI rotation: keep fresh for a group when its average W > 0.45 (today's `aiFreshAboveWear`); recovery week
above team F 0.42; rest worn veterans on Wednesdays (#22).

## Interactions
- **#22:** each type's fatigue, wear, rust; participation; rest days; the Monday split.
- **#33 / 04 #16:** fatigue, wear and energy multiply injury chance; wear lengthens injuries; rust returns after injury.
- **progression.md:** practice grade health term (§5d), wear's physical multiplier (§5e).
- **The sim:** kickoff energy, Emax, drain and recovery, energy effects on ratings, contact events → wear, game load
  back to management (sim-integration-notes §3.3–3.4).
- **Sliders:** fatigue rate scales drain and practice fatigue; rust strength scales the rust dip; injury rate untouched.

## Soak checks
- Snap shares by position match the sim targets (section 1).
- Average wear by position at weeks 9 and 17; share of starters Heavily worn or worse by week 17 (RB high, QB low).
- Team mean fatigue never stuck above the recovery threshold for 3+ weeks.
- Rust: average technical dip of players returning from 4+ week injuries in their first game (~−3 to −4).
- Wear's growth cost: physical growth of heavy-workload young players vs light-workload ones (gap visible, not huge).
- Travel: away win % by tier (small slope; transatlantic worst).

## Build notes
- **health.json:** `wear` gains per contact / per slot / per position (placeholder), weekly clearing, bye and
  offseason rates; drop `carry`. `travel`: tier loads, adaptability and operations factors; keep east-bound.
- **practice.json:** per-type fatigue and rust per slot (#22); daily recovery `n`; state word thresholds; practice
  grade penalties.
- **Code:** daily fatigue step; rust clear per slot and per specialist ST slot; wear clearing weekly; physical growth
  multiplier from W in the weekly development step; `travel_penalty` → a fatigue load; `rusted_rating` unchanged.
- **Sim hand-off:** E model (kickoff, drain, recovery, effects, thresholds), contact force → wear, game load out.

## Questions for Rob
1. **Recovery drives day-to-day fatigue and wear clearing; stamina drives in-game drain and sideline recovery;
   toughness lowers wear from hits.** _Recommend yes (fits 02's definitions)._
2. Energy below 80 lowers **speed/movement and strength** most, technical a little, **mental not at all**? _Recommend
   yes; concentration lapses stay with the hidden rating._
3. Wear shown in **five words** (Fresh → Beaten up)? _Recommend yes._
4. Replace the 25 % wear carry into the new league year with **weekly offseason clearing**? _Recommend yes (same result
   by camp, fewer special cases)._
5. Rust gets **a small practice-grade penalty** (−5 at full rust) but no growth or injury effect of its own?
   _Recommend yes._
6. **Specialists' rust** clears with special-teams slots? _Recommend yes, or kickers rust every quiet week._
7. Transatlantic **early flight** removes a third of the travel load per day, at the cost of a limited practice menu
   abroad? _Recommend yes._
8. Leave the **career health pool** as a hook (season average wear → career load) until the soak work (#20)?
   _Recommend yes._
9. **Consistency:** hidden traits on #27's 1–20 scale: this proposal was written on today's 1–99 code scale; the
   review converted the adaptability factor in §5 to ÷ 20 (shown in the text). If Rob keeps 1–99 (#27 Q1), revert.
   _Recommend: 1–20._
10. **Consistency:** fatigue's lowest word was "Fresh", the same as wear's lowest. Renamed to **Rested** (§2,
   principle 4) so each word means one thing (#24 rule 3); #24 now lists fatigue, wear and rust as states with these
   words, not on its risk ladder. _Recommend: yes._
11. **Consistency:** one rating-modifier order on game day: **true rating → × position proficiency (#26) → scheme
   offset (#3) → rust (#32) → morale (05 L2) → game form (#31) → in-game energy (#32)**. #3 and #26 stopped at
   morale; #31 and #32 didn't place theirs. _Recommend: yes._
12. **Consistency:** progression §5e says season wear lowers physical gains "down to ×0.8 when heavily worn"; here
   ×0.8 is reached only at Beaten up (W ≥ 0.8), Heavily worn giving about ×0.84–0.88. _Recommend: keep this curve and
   read progression's "heavily worn" loosely (no approved threshold is defined there)._
