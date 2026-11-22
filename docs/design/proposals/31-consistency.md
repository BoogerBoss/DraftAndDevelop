# #31 Consistency — proposal (approved)


_Status: approved by Rob 2026-11-19 after review in chat (no luck setting; consistency only takes away, on game
day and in practice; the league average re-centred; aggression as defined in 02 P2). Group 2 of the implementation
order. Folded into 00 §11, progression.md §5d, 02 #10 / 2b and 09 7a. Every number is a placeholder to tune._

_**Sim side built** (sim session, commit 95d0174; docs/rulebook.md §23): consistency, concentration and clutch
(1–20) on the sim ratings; off days rolled once per player per game on their own seeded stream; lapses per snap from
concentration (energy and rust multipliers wait on #32); clutch (then "composure") a one-sided drop in big moments (Q4 last 5
min within 8, overtime, playoffs) — **now two-sided and renamed clutch: queued for the sim**; aggression on run triggers, play-action bite and QB window. League stats unchanged with
off days on, so no re-centring was needed in the sim. All sizes are Rules fields for tuning._

## What existed
- **Docs disagreed:** 02 #10 kept a development slider as a league setting; 09 7a removed an undefined realism
  slider; progression.md §5d waited on this item for the practice grade's noise.
- **Code:** management's `rules.sliders.developmentRandomness` (0–5) scaled `growthNoise` / `declineNoise` in the yearly
  step; nothing else read it. The sim (one seeded PCG32 per game) has per-play noise but no consistency, game form or
  lapses yet; the sim session was holding this work.

## Principles
1. **Outcomes live in ratings, not in a dial.** Who wins a rep comes from the ratings in the contest plus a fair,
   seeded draw.
2. **One engine, one set of rules:** played and simmed snaps alike (07); the only exception is the per-skill gameplay
   sliders on snaps played at the Play level (00 §11).
3. **Same save + same decisions = same result.** Every draw is seeded and keyed (sim per game; management per subsystem
   and item).
4. **Luck must read as cause:** a bad outcome traces back to visible state (a streaky player, a rookie, rust, wear, a
   tough matchup), never to a hidden dice setting.
5. **A player's ratings are his ceiling; inconsistency only takes away** (Rob 2026-11-19). **One exception: clutch**
   (two-sided in big moments, Rob 2026-11-19). A streaky player is someone
   you can't count on to show up, not a lottery ticket who sometimes plays above himself.
6. **Development surprises come from scouting, performance and injuries** (progression.md principle 8); no growth noise.

## 1. On the field (the sim)
| Source | How |
|---|---|
| **Per-rep execution** (a throw, a cut, a block, a catch) | The ratings in the contest + the sim's seeded noise, **the same spread for every player** (consistency doesn't touch it) |
| **Reads and decisions** | The read's accuracy from play recognition, anticipation (and the like); **aggression sets how early and fully he commits to it** (02 P2: impulsive ↔ patient), which magnifies a right or wrong read; it adds nothing random of its own |
| **Lapses** (drops, busted assignments, late reactions) | Rare per-play events from **concentration**; more with low energy (#32) or high rust |
| **Big moments** (late and close, playoffs) | **Clutch** (renamed from composure, Rob 2026-11-19), **two-sided**: in big moments his technical and mental ratings move by (clutch − 10.5) ÷ 9.5 × 5, from about −5 (clutch 1) to about +5 (clutch 20). **The one exception to "ratings are the ceiling"**: a clutch veteran really is better when it matters; the league average is unchanged because the trait averages 10.5 |
| **Game form: an off day** | One roll per player per game from **consistency** (below) |
| Ball physics, weather, officials' errors, injuries | Their own rules and realism sliders (08 X2; #32, #33) |

**Game form (one-sided):** each game he either plays to his ratings or has an off day, which lowers his technical and
mental ratings for that game (ratings only, 04 T2):
| Consistency (1–20) | Off-day chance | Off-day drop | Average cost a game |
|---|---|---|---|
| 20 | 5 % | −1 to −2 | ≈ −0.1 |
| 10 | 30 % | −1 to −4 | ≈ −0.75 |
| 1 | 50 % | −2 to −6 | ≈ −2.0 |
Interpolated between. _Rob 2026-11-22: 10 raised from 20 % and 1 from 35 % ("a little less forgiving"); the sim
re-checks the league numbers with it on._ Its place in the game-day order: true rating → proficiency → scheme → rust → morale → **game form**
→ energy (agreed). The sim tunes league stats **with off days on**, so an average-consistency team still produces normal
football.

**Seeds:** each game's stream from (save seed, season, game id); jumping in continues the same stream.

## 2. In development
| Source | Status |
|---|---|
| **At generation** (profile, curve, rating potentials, natural-growth share, peak and cliff ages) | Drawn from **designed, weighted odds** (by round tier, position, origin, profile; the overall cap, position shape and class strength bend them), seeded per save: hits and busts are born here and hidden by fog |
| **Weekly practice grade** (progression.md §5d) | **Off weeks, one-sided:** the model's grade is his best that week; an off week takes away. Consistency 20: 5 % of weeks, −3 to −5 · 10: 20 %, −3 to −8 · 1: 35 %, −4 to −12 grade points. **Re-centred:** the model's baseline gets the league's average off-week cost back (≈ +1.1), so an average-consistency player still averages 60 and the league grows as before; steady players end slightly above (≈ +0.9), streaky ones below (≈ −1.7). #28's reading error sits on top |
| **Game grades** | From the sim's play-by-play, so they carry the on-field rules above |
| **Injuries** (#33) | Seeded draws within #33's ranges |
| **Weekly growth and decline** | **No extra noise:** fully set by their inputs. The yearly `growthNoise` / `declineNoise` go |

## 3. Settings
- **No luck setting**, on the field or in development (Rob 2026-11-19). The development slider is removed; **02 #10's
  "keep" and 2b's slider line are superseded.** The bust and steal spread comes
  from fog strength (08 I3) and class generation (#2, #21).
- **Events keep their own style setting** (steady / calm / chaotic, 09 7a): the storyteller's own.

## 4. Fairness checks
Draws are independent; real streaks happen. The soak watches for clustering that would read as a bug (one team's
injury count far outside a Poisson spread, a player's off days bunching far beyond chance).

## What you see
Nothing labelled "luck". Off days show in game grades; off weeks in the Friday report with the coach's note ("off
week, couldn't find his rhythm"); consistency through scout notes ("steady as they come", "has his off days"), fogged
as hidden ratings are. The Handbook: outcomes come from ratings plus a fair draw; steady players have fewer off days;
the same decisions replay the same way.

## AI teams
Same draws and seeds by the same rules; consistency matters to AI valuation through its own scouting (#9).

## Interactions
Sim session (unblocked: off-day rolls from consistency, lapses from concentration, clutch late and close, seeded
streams; no consistency term on per-rep noise; calibrate with off days on) · progression.md §5d (off weeks, re-centred
baseline) · #28 (reading error on top) · #32 / #33 (energy and rust feed lapses; injury draws) · #2 / #21 (generation
odds) · 08 I3 / X2, 09 7a (no luck setting).

## Soak checks
Off days per player by consistency band; league mean weekly practice grade stays ≈ 60; league mean overall flat (#20);
same seed + same decisions → identical season (extend to the 11v11 sim); team injury counts against a Poisson spread.

## Build notes
Rules: remove `sliders.developmentRandomness` (classic-pro.json, rules.h/.cpp, soak.cpp, franchise.cpp, tests).
development.json: drop `growthNoise`, `declineNoise` with the weekly rewrite. practice / development data: off-week
chances, sizes and the re-centring term. Sim: per-player per-game off-day roll, lapse chance from concentration,
clutch shift late and close; per-rep noise unchanged by consistency.

## Questions for Rob (answered 2026-11-19)
1. No luck setting: **yes.** 2. No play-outcome luck setting: **yes.** 3. Game form from consistency: **yes,
one-sided** (an off day or not). 4. Practice grade: **one-sided off weeks, re-centred**; no growth or decline noise:
**yes.** 5. Tell the sim session to start: **yes.** 6. Traits 1–20: **yes.** 7. Game-day order: **yes.** 8. Practice-grade
chain (true = model with off weeks; shown = true + #28's reading error, with the meter): **yes.** Aggression: as 02 P2
defines it (timing of commitment), not consistency.
