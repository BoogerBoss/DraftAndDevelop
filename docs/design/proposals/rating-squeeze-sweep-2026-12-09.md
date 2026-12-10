# Rating squeeze sweep (2026-12-09)

_Status: **answered by Rob 2026-12-09**: B1 boosts stay capped at 99; B2 every person plays on his own card (the tight end slot to Tweaks as F21); B3 timings carry the fraction (random rounding); B4 there is always a chance (no hard limits, never 0% or 100%). Rules written in the Person Bible; code in the 184 list, items 11-14 of the collecting section. Was: report for Rob. Asked with the pass block power ruling: "review that there are no other squeezes or
adjustments to ratings that fall into this or a similar category." Read-only sweep of sim/, mgmt/ and tools/tune.
The line squeeze itself (drill.cpp:89-97) is ruled removed (184 list, item 9 of the collecting section)._

Rule it's checked against: every rating's full range reaches the game; no flat tops, no zero floors, no soft caps
(Person Bible rules; ratings spread intent).

## A. Already handled by a Locked entry (in proposals/184-code-changes.md, waiting on the build)

| Where | What it does today | Ruled in |
|---|---|---|
| sim_team.h:125-130 `Reader::move()` | movement ratings re-centred on the position mean, then clamped at 100: a flat top for anyone ~25 above his group | acceleration, quickness, change of direction, jumping: "send as is" |
| passplay.cpp:167 `bust_odds` | scheme discipline 75+ never busts | scheme discipline: busts on a continuous curve |
| passplay.cpp:4136 | rusher's chase effort flat from hustle 75 | motor: made continuous |
| pocket.cpp:70, 118; passplay.cpp:1522, 3841 | pocket presence acts only below 75 (bail, lane judgment, drift); felt heat flat below 45 | pocket presence |
| qbread.cpp:642 `max_steps` | progressions 75+ all get 4 reads | progressions: a continuous chance |
| protect.cpp:378 `pickup_lag` | 91+ all 1 tick | trigger / pre-snap pickup |
| contact.cpp:276 | false juke only below vision 75 | vision |
| contact.cpp:36, 696-706 | the hot cost and early dive | reading the carrier moved to pursuit |
| contact.cpp:530 | stiff arm floor | stiff arm |
| passplay.cpp:2401, 2270 | catch in stride floor; the short-throw window's 0.3 floor | routes (continuous); boxing out replaces the window |
| coverage.cpp:917, 1037, 1170 | jam length, squeeze 5–90%, man trail | release, hand fighting / route squeeze, man coverage |
| passplay.cpp:2483, 2968-2972, 4616-4645 | a lineman tackling with strength as hit power; blitzer, seal defender and back pickups at −15 / −20 / +5 with floors at 30 | strength; pass block power (the back's blend) |
| momentum.cpp:201-203 | leadership's resistance flat at 10 and below | leadership |

## B. New: needs a ruling (cross-cutting)

**B1. Boosts capped at 99.** Clutch (game.cpp:41, 359), momentum (momentum.cpp:22 `nudge`, 243 for kickers) and
the card writes (card.h:287, 296) clamp to 1–99. A 99 gains nothing from clutch or a hot streak; a 97 gains 2.
The dips (fatigue, off days, playing hurt) work fully at every level, so the top is the only side squeezed.

**B2. Flat stand-ins instead of his own ratings.**
- A blitzer as a rusher plays balance, anchor and the rest as a flat 60; a back in pickup as a flat 55; a seal
  defender as a flat 60 (passplay.cpp:4616-4645, 2966-2973).
- The full-slide back reads no blocking ratings (passplay.cpp:665-667; already to define in the Offense Bible).
- The kicker as a body or tackler ignores his card (kickplay.cpp:96 speed 55; :513 tackler 45/50/40/40).
- The QB as a carrier starts from fixed numbers, overridden only where the card is sent (passplay.cpp:1181-1187,
  1467-1470, 3176-3179).
- **With the tight end hurt, the receiver in his slot blocks with the tight end's blocking −10** (game.cpp:606),
  not his own. Looks like a bug.
- No QB2: the backup is the starter −10 (sim_team.h:532). A fallback only.

**B3. Ratings turned into whole ticks.** Timings rounded to whole ticks flatten the top:
- the man defender's reaction floors at 2 ticks from anticipation about 90 against a 75 route runner
  (coverage.cpp:961, 968);
- the zone break is 0 ticks from zone coverage 96, steps of about 4 points below (coverage.cpp:1543);
- the QB's read lag steps every about 12 points, 94–99 the same (qbread.cpp:628).

**B4. Hard clamps on chances.** About 30 rating-driven chances held between fixed limits (drill.cpp counter 5–95%,
run penetration and shed 2–45%; contact.cpp wrap 5–95%, wrap down 30–97%, arm down 15–90%, spin free 5–80%;
coverage.cpp rub 5–80%, bucket step 3–50%; pickup slips 3–70%; the stunt pass-off 10–95%; the kick block factor;
and others). Each flattens a rating past the point it binds (e.g. tackling 99 against break tackle 40 hits the
wrap's 95%).

## C. New: single items for entries not reviewed yet (go into each entry's review)

| Where | What | Entry |
|---|---|---|
| passplay.cpp:4520 | alignment error only below pre-snap 75 | pre-snap (Locked 2026-12-07: continuous curves; the code item looks missing from the 184 list) |
| kickplay.cpp:763 | bad long snaps only below 75 | long snap |
| coverage.cpp:1210 | eye follow floors at about 27 | zone coverage / man coverage |
| contact.cpp:526 | juke skill floors at 45 | the juke rework |
| contact.cpp:497 | the carrier's elusiveness a constant 75 outside a move | the juke rework |
| drill.cpp:185-189 | under a double team, power rush = min(power rush, double teams) | double teams |
| drill.cpp:545-546, world.cpp:285 | anchor capped by footwork's grip above 75, one-sided, zero at 25 and below | anchor |
| sim_team.h:309 vs :158 | a rusher's jumping is position-relative in the sim, raw on the card | jumping (Locked: send as is) |
| sim_team.h:379, 390 | kick and punt hang = an average of power and accuracy; no hang rating | kicking |
| sim_team.h:176, 187, 199, 274 | averages standing in: route running (3 routes), ball skills, elusiveness (5 jukes), the blocker's finesse | each rating's entry |

## D. Fine as is

Fatigue, off days, lapses and playing hurt are flat point subtractions (the curve keeps its shape). `unit()`,
`clamp100`, the card's 1–99 storage, the injury `drop()` range, and tools/tune's `dosed()` (measurement only).
