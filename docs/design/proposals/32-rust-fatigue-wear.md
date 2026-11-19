# #32 Rust, fatigue and wear — proposal (revised)

_Status: revised 2026-11-19 after Rob's review in chat (per-play energy with recovery every play, +5 a play off the
field, game workload slowing recovery, mental drops with low energy, fatigue words, physios and S&C for recovery,
weight room and lifting wear, rust's injury effect and general clearing, transatlantic travel, wear's growth curve).
For Rob's final look before approval. Group 2 of the implementation order. Every number is a placeholder to tune;
**the energy recovery rates especially need tuning in the sim** (Rob)._

## What exists today (short)
- **Docs:** three layers (04 #18, 00 §9): in-game fatigue (sim) · season wear · career health pool (later). Rust (04
  T2): builds without snaps or contact practice and after injury; a small temporary drop in technical and mental
  ratings; ratings only. Rotation "keep fresh" / "grind" per group (04 #21). Travel by tier, east-bound harder,
  adaptability softens it (Rob 2026-11-18). Facilities (06 U5): weight room covers physical growth and wear; medical
  centre recovery and prevention. Staff (02 P9b, #445–447): head athletic trainer, physios (Treatment, Conditioning),
  S&C coach (Physical, Conditioning, Prevention).
- **Code** (practice.cpp, health.cpp, practice.json, health.json): weekly fatigue (× 0.55 carry-over), rust, wear
  (+0.045 × snap share a game × rotation × weight room; 25 % carried into the new year), a travel strength penalty.
  **Nothing reaches the 11v11 sim yet** (sim-integration-notes §3.3–3.4).

## Principles
1. **Five things on five time scales:** in-game energy (a play to a game) · fatigue (days) · wear (a season) · career
   load (a career, later) · rust (builds with rest, not work).
2. **In the game, energy is what lowers ratings.** Fatigue sets the energy he starts at and wear caps how high it can
   go, so both act through energy. **Rust** keeps its own small rating dip (04 T2).
3. **Ratings only** (04 T2): every effect is a rating change or a chance the sim already reads.
4. **Every lever has a cost.** Rest clears fatigue and wear but builds rust; pads clear rust but add fatigue, wear and
   injury risk.
5. **States show as words** (09 6g); numbers stay hidden. **Same rules for every team.**

## The three ratings
| Rating | Does |
|---|---|
| **Stamina** | In games: how much each play costs him and how fast he recovers between plays and on the sideline; how slowly his recovery fades over a game (capacity). |
| **Recovery** | Between games: how fast fatigue comes off overnight and wear clears each week (with the staff). |
| **Toughness** | How much wear each hit adds; playing through pain and minor knocks (02, used by #33). |

**How much each of these three ratings matters needs tuning** (Rob 2026-11-19): the stamina terms in play cost,
recovery and capacity; recovery's term in nightly fatigue and weekly wear clearing; toughness's term in wear from hits.

## 1. In-game energy (the sim)
Energy **E**, 0–100, per player, live in the game.
- **Kickoff:** E = min(100 − 30 × F, Emax), F = fatigue (§2), **Emax = 100 − 20 × W** (wear, §3).
- **Cost of a play he is on the field for** (from what he actually did, as the sim measures it; × (1.35 − 0.7 ×
  stamina ÷ 99) × heat and altitude 1.0–1.2 × fatigue slider):

  | What he did | Cost |
  |---|---|
  | Uninvolved (backside receiver jogging on a run) | 0.5 |
  | Light (QB handoff, backside lineman on a quick pass) | 1 |
  | Normal snap | 3.5 |
  | Hard snap (a carry, a deep route, a full-speed rush) | 6 |
  | A long run or return (scales with distance at full speed; a 75-yard run) | 25–35 |

- **Recovery every play** (× (0.6 + 0.8 × stamina ÷ 99) × the workload factor below):

  | When | Recovery |
  |---|---|
  | On the field, between snaps | +2.5 (+1 in a no-huddle / hurry-up drive) |
  | **Off the field, every play, including the opponent's plays** | **+5** |
  | A timeout | +4 |
  | Between quarters | +6 |
  | Halftime | back to near his kickoff level (never above Emax) |

  So a QB handing off on a 12-play drive gains energy; a back's 75-yard run costs about 30 and he's back after three
  plays on the sideline; a defence facing a long drive wears down while its own offence rests; hurry-up tires the
  defence. Kicks and punts are plays: the units on the field pay, everyone else rests.
- **Game workload slows recovery:** every play's cost adds to his game workload; all his recovery is × **(1 − 0.4 ×
  workload ÷ capacity)**, never below ×0.6. **Capacity comes from stamina.** **Halftime clears a third of the
  workload.** A back's fourth-quarter long run costs the same as his first, but he recovers at about ×0.65 after 25
  carries; a lightly used QB is barely affected; this is what makes a late run game work against a tired front and
  rotation pay off.
- **Effects below 80** (ratings only; **the sizes need tuning**, Rob): speed, movement and strength −0.3 per point
  under 80 (a softer start is −0.2); technical −0.1; **mental −0.1 (focus slips when tired)**. Concentration lapses
  stay with the hidden rating too.
- **Injury:** contact-injury chance × (1 + (80 − E) ÷ 40) below 80.
- **Substitutions** (rotation, 04 #21): out / back in at **keep fresh 82 / 92 · normal 72 / 88 · grind 60 / 85**; QBs,
  OL and specialists never sub for energy above 50. Per-player snap limits: #12's snap-limit tag.
- **Snap-share targets for the sim** (placeholders): QB, OL ~100 %; CB, S 95 %+; WR1 85–95 %; LB 85–100 %; Edge
  75–85 %; DL starters 60–75 %; RB1 55–70 %; TE1 70–90 %.
- **Game load** reported to management after the game = his game workload ÷ 400 (a full-time starter ≈ 0.30). Until
  the sim exists: 0.30 × snap share × position factor (RB 1.2 · DL, Edge 1.1 · LB, OL, TE 1.0 · WR, CB, S 0.9 · QB 0.7
  · K, P, LS 0.3).

## 2. Fatigue (days to weeks)
**F**, 0–1, per player, updated daily.
- **Gains:** each practice session: its level's fatigue (#22: full pads 0.14, shells 0.07, helmets 0.04 …) ×
  intensity × the practice coach's style (taskmaster ×1.12, player's coach ×0.92) × participation (Full 1, Limited
  0.5, DNP 0) × fatigue at its start (#22 §5: a tired player's load is lightened) · each game: game load · travel (§5).
- **Recovery:** nightly F × (1 − n), n = 0.08 × (0.7 + 0.6 × recovery ÷ 99) × (0.9 + 0.2 × recovery staff ÷ 20) ×
  medical centre (0.95–1.1). **Recovery staff** = the physios' and S&C coach's Conditioning, 60 % physios / 40 % S&C.
  Day off −0.30; a recovery session −0.22.
- **Words:** **Rested** < 0.15 · **Normal** 0.15–0.35 · **Tired** 0.35–0.6 · **Exhausted** 0.6+.
- **Effects:** kickoff energy (§1) · injury chance × (1 + 0.8 × F) · practice grade −20 × (F − 0.25) when F > 0.25 ·
  **each practice session's value × Rested 1.0 · Normal 0.9 · Tired 0.6 · Exhausted 0.25** (#22 §5; on top of the
  grade penalty: overworking costs twice, Rob).
- **Targets:** a starter on game day after a standard week ~0.10–0.20; after a Thursday short week ~0.30; after a
  recovery week ~0.05. AI recovery week above team mean 0.42.

## 3. Season wear (a season)
**W**, 0–1, per player.
| Source | Adds | Lowered by |
|---|---|---|
| **Hits in games** | each contact event: 0.3 a block or engagement, 1 a tackle or being tackled, 2 a big hit or sack, × k (start 0.0015, calibrated to the season shape) | **Toughness** (× (1.2 − 0.4 × toughness ÷ 99)); **medical team and S&C prevention** (× (1.1 − 0.2 × prevention ÷ 20), prevention = head athletic trainer and S&C coach) |
| **Contact practice** | full pads 0.006 · scrimmage and joint 0.008 · shells 0.002 a session; helmets, walkthrough, classroom 0 | Same as hits |
| **Weight lifting** (new) | 0.001 a weight-room session | **A better weight room** (× 1.2 at level 1 → × 0.6 at level 5) |
| Intercontinental travel | 0.03 | — |

Until contact events exist: per game, snap share × position factor (RB 0.065 · OL, DL, Edge, LB 0.05 · TE 0.045 · S
0.04 · WR, CB, QB 0.03 · K, P, LS 0.004) × rotation (keep fresh 0.8, normal 1, grind 1.15).
- **Clearing:** −0.012 a week × (0.7 + 0.6 × recovery ÷ 99) × (0.85 + 0.3 × recovery staff ÷ 20) × medical centre
  (0.95–1.1); a recovery session −0.004 extra; **a bye −0.05**; offseason weeks −0.04 (replaces the 25 % carry into
  the new year, same result by camp).
- **Season shape** (targets): a full-time RB ends the regular season ~0.8; OL ~0.6; WR, CB ~0.4; QB ~0.35; kickers ~0.05.
- **Words:** **Fresh** < 0.2 · **Some wear** 0.2–0.4 · **Worn** 0.4–0.6 · **Heavily worn** 0.6–0.8 · **Beaten up** 0.8+.
- **Effects:**
  | On | Effect |
  |---|---|
  | Game | Emax = 100 − 20 × W |
  | Injury chance | × (1 + 0.6 × W) |
  | Injury length | games out × (1 + 0.8 × W) |
  | Practice grade | −12 × (W − 0.3) ÷ 0.7 when W > 0.3 |
  | Physical growth (size/strength/power, speed/movement) | ×1.0 to Some wear · falling through Worn · **×0.8 at Heavily worn · ×0.6 at Beaten up** (Rob 2026-11-19; updates progression.md §5e's "down to ×0.8") |
- **Levers:** rotation and snap limits, rest days and rep tags (#22), fewer padded sessions, the bye, good recovery
  staff, prevention and facilities.

## 4. Rust
**R**, 0–1, per player.
- **Builds:** +0.22 a week with no game snaps and no contact practice; +0.30 a week while injured; dead periods and
  the programme +0.22 a week until camp.
- **Clears:** game snaps −0.7 × snap share. **Any field session clears some for everyone** (Rob): helmets −0.1,
  shells −0.35, full pads −0.5, scrimmage −0.6, joint practice −0.5. **Specialists** (K, P, LS) clear −0.2 in any field
  session (kicking reps), −0.35 in a special-teams focus. Limited participation halves clearing. Camp's padded days
  clear it normally (no hard reset).
- **Words:** **Sharp** < 0.1 · **A little rusty** 0.1–0.35 · **Rusty** 0.35–0.65 · **Very rusty** 0.65+.
- **Effects:**
  | On | Effect |
  |---|---|
  | Game | technical −4 × R, mental −3 × R, × rust-strength slider (unchanged) |
  | **Injury** | **chance × (1 + 0.5 × R)** (Rob: a player who hasn't played in a long time is more likely to get hurt) |
  | Practice grade | −5 × R |
  | Growth | none of its own (practice covers it) |
- **Example:** back from 6 weeks out: −4 technical / −3 mental and a higher injury chance in his first game; Sharp after
  about two weeks of practice and games.

## 5. Travel
Added to F on the travel day.
- **Tier load** (01 #13a): local 0 · regional 0.02 · national 0.04 · cross-country 0.07 · **transatlantic = a normal
  travel day plus a little for the longer flight: 0.07 + 0.03** (Rob 2026-11-19).
- × 1.25 east-bound across 2+ time zones; × adaptability (1.2 − 0.4 × adaptability ÷ 20; hidden traits on 1–20, Rob);
  × operations (1.1 − 0.2 × director of team operations' Organisation ÷ 20).
- **The transatlantic flight day** you pick (01 C12) only decides where you practise; once there, managing fatigue is
  your practice choices. The old "a third off per day early" rule goes.
- A bye after a Europe trip clears wear at the normal bye rate. The placeholder strength penalty goes once the sim reads
  kickoff energy.

## 5b. Reporting to camp out of shape (Rob 2026-11-19)
Occasionally a player reports to camp out of shape and **starts camp with fatigue and wear**.
- **Chance: mostly personality** (Rob 2026-11-19). Placeholder: 1 % for a grinder up to about 20 % for a low work
  ethic, low professionalism player (work ethic and professionalism carry most of it; high ego and financial ambition
  add a little after a big new contract). **Small situational nudges** on top: skipping offseason work (#22 §9), a big
  new contract, aged 30+, a holdout (each a few points). Target: about 1–3 players a team each camp, most of them
  mildly.
- **How badly:**
  | Level | Starts camp with | Also |
  |---|---|---|
  | **A little out of shape** | fatigue 0.25 (Normal), wear 0.15 | — |
  | **Out of shape** | fatigue 0.45 (Tired), wear 0.30 (Some wear) | body weight 10–15 lb over his target (#22 §9 weight targets) |
- **Effects** come through the normal rules: lower value from every camp session (#22 §5), a lower practice grade,
  higher injury risk, a lower energy cap in preseason games. It wears off over the first two to three weeks of camp
  with normal recovery; a recovery-heavy start clears it faster at the cost of camp reps.
- **What you see:** a camp report-day line ("Reported out of shape: 2", with names) and the state chips; a news item for
  a notable player. The code-of-conduct meeting (05 L6) can set a conditioning standard with a fine for missing it
  (a team rule, as other rules there). Mood: a player fined or called out reacts by personality (05), never a change
  in personality.
- **AI teams:** same rules; their camp plans give out-of-shape players lighter early reps.

## 6. Staff and facilities
| Who / what | Acts on |
|---|---|
| **Recovery staff:** physios' and S&C coach's Conditioning (60 / 40) | fatigue recovery, wear clearing |
| **Prevention:** head athletic trainer and S&C coach | injury chance × (1.1 − 0.2 × prevention ÷ 20); wear from hits and contact practice |
| S&C coach's Physical | physical growth (progression.md §5e) |
| **Weight room** | physical growth; wear from lifting |
| **Medical centre** | fatigue recovery and wear clearing × 0.95–1.1; treatment (#33) |

## 7. Practice-grade health term (progression.md §5d)
Fatigue, wear and rust penalties above, plus −5 for a week practised Limited through an injury; capped at −25.
A DNP week has no grade.

## 8. Career load (hook only)
Each season adds his average W to a career load; later, a load well above his position's norm brings his cliff age
forward and raises retirement chance. Designed with #20's soak data.

## 9. Game-day rating order (consistency, agreed 2026-11-19)
True rating → × position proficiency (#26) → scheme (#3) → rust → morale (05) → game form (#31) → in-game energy.
Example, a true 80 corner: at safety (95 %) 76 → new to the scheme −2 → 74 → a little rusty −1 → 73 → unhappy −1 → 72
→ a good day +1 → 73 → energy 70 on this play: speed −3.

## What you see
- **Words everywhere, numbers nowhere:** player page "Fatigue: Normal · Wear: Worn (rising) · Rust: Sharp"; the Why?
  lists sources by sign (#30).
- **Practice planner** context column: counts by state (#22). **Depth chart:** a state chip on worn and rusty starters.
- **Game day:** pre-game list of Tired and Heavily worn starters; key players' energy bars in the jump-in screen.
- **Handbook:** fatigue, wear, rust and energy cards (factors and direction, no formulas).

## AI teams
Same rules. AI rotation keep fresh for a group when its average W > 0.45; recovery week above team F 0.42; rest worn
veterans on Wednesdays (#22); snap-limit tags by the same suggestion rule (#12).

## Interactions
#22 (session fatigue, wear and rust by level; fatigue scales each session; rest days, rep tags) · #12 (snap-limit tag)
· #33 / 04 #16 (energy, fatigue, wear and rust multiply injury chance; wear lengthens injuries; toughness) ·
progression.md (§5d health term, §5e wear multiplier now ×0.8 / ×0.6) · the sim (energy model, contact events → wear,
game load out) · sliders (fatigue rate scales costs and practice fatigue; rust strength scales the dip).

## Soak checks
Snap shares by position match the sim targets; average wear by position at weeks 9 and 17 (RB high, QB low); team
fatigue never stuck above the recovery threshold 3+ weeks; rusty returners' first-game dip ~−3 to −4 technical and a
higher injury rate; wear's growth cost visible but not huge; away win % by travel tier (small slope).

## Build notes
- **health.json:** wear by contact, practice level and lifting; weight-room lifting factor; prevention and recovery-staff
  weights; weekly clearing, bye and offseason rates (drop `carry`); travel tier loads incl. transatlantic, adaptability
  and operations factors; rust injury factor.
- **practice.json:** fatigue and rust by level (#22); daily recovery; state words; practice-grade penalties.
- **Code:** daily fatigue step; per-session fatigue scaling; rust clearing by level and for specialists; weekly wear
  clearing; physical growth multiplier from W; `travel_penalty` → a fatigue load.
- **Sim hand-off:** per-play costs from measured effort, the recovery table, tempo, game workload and capacity, halftime,
  effects, thresholds, contact events → wear, game load out. **Recovery rates to be tuned in the sim** (Rob).

## Questions for Rob
**Answered 2026-11-19:** Q1 stamina, recovery and toughness as above · energy recovers every play, +5 a play off the
field incl. the opponent's plays, recovery slows with game workload (tune) · low energy lowers mental too; sizes to tune
· fatigue words Rested · Normal · Tired · Exhausted · physios and S&C drive recovery and wear clearing; medical and S&C
limit wear; the weight room lowers lifting wear · Q3 wear in five words · Q4 weekly offseason clearing · Q5 rust keeps
its rating dip, gains an injury effect, no growth effect · Q6 every field session clears some rust; specialists too ·
Q7 transatlantic = a travel day plus a little · Q8 career load a hook · Q9 hidden traits 1–20 · Q10 Rested ·
Q11 the game-day order · Q12 ×0.8 at Heavily worn, ×0.6 at Beaten up.

**Left for the final look:** none beyond confirming this write-up.
