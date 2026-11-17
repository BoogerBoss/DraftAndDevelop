# Coverage: the five follow-up pieces (options, and what was built)

Written 2026-11-16 as options; **built 2026-11-17** (the recommended option for each, see "Built"
under each item). The coverage engine (`sim/src/coverage.cpp`) now plays ten calls (Cover 0, 1,
2, 3, 3 Match, Tampa 2, Quarters, Palms, 2-Man, fire zone) with per-defender jobs, release reads,
carries, walls, match locks, deep players staying on top, man technique (press, pedal, hip turn,
break reaction, trail), rubs, brackets, blitzes with pickups, a coordinator-driven call sheet and
the QB's eyes. The research behind it is in `reports/NFL man coverage technique.md` and
`reports/NFL zone defender rules.md`; tests in `sim/tests/test_pressure.cpp`; numbers in
`docs/tuning-eleven.txt` ("Pressure packages and man traffic, per call").

## 1. Rubs, mesh and crossers against man

**Problem.** Man defenders chase their man through traffic with no rules, so a rub either does
nothing (they glide around it) or picks them every time.

**Options.**
- A. *Physics only.* Let bodies collide; a defender trailing a crosser runs into the other
  crosser or his defender. Cheap, but the AI never chooses over vs under, so outcomes are noise.
- B. *Over/under rule + physics.* When two receivers' paths will cross within ~1.5 yd (predicted
  from their routes 0.5 s ahead), each man defender picks a path: corners go **over** (behind the
  crossing point, deeper), safeties and linebackers go **under** (in front). The chosen side
  becomes a waypoint in the lock target; collisions still happen if the read is late (lag).
- C. *Switch / banjo calls.* Defenders on crossing receivers exchange assignments at the crossing
  point ("switch") when the call allows it (2-Man, combo checks); otherwise they fight through.

**Recommendation.** B now, C as a call tag later. Add a `rub_wait` cost when a defender is
physically picked (contact with an offensive body while in a lock) so mesh produces the
separation the research measures (crossers +0.3 yd, open rate ×1.3 vs man).

**Built: B** (`PassPlay::rubs`). A man defender predicts crossings 0.6 s ahead from what he sees;
he reads it (35% + 50% x anticipation) and takes his path over (corners) or under (everyone else)
by 1.5 yd. Another receiver in his path rolls a pick (20% if he read it, 55% if not, less for
good cover men): picked, he's slowed for 0.25-0.4 s. Mesh against man: ~0.55 picks per play;
vertical concepts ~0. The mesh routes now cross a yard apart. Not built: C (switch/banjo).
Mesh still gains little against Cover 1 because the robber sits on the crossers (which is what
the robber is for); revisit with QB target variety.

## 2. Bracket calls

**Problem.** No defender doubles a star receiver.

**Options.**
- A. *In/out bracket* on a slot or tight end: the man defender takes outside leverage, a
  hook or robber player is assigned "inside help" and sits on the inside breaking lane.
- B. *Over/under bracket* on an outside receiver: the corner plays trail (underneath), a safety
  aligns over the top on that side (single-high rotates to it, two-high safety cheats 3–4 yd).
- C. *Game plan input.* A defensive game plan names the receiver to bracket (by rating); the call
  sheet turns Cover 1 into "1 Double" or 2-Man into "2-Man Bracket".

**Recommendation.** B and A as two new man calls built from existing jobs (trail lock + a
`Job::BracketOver` / `Job::BracketIn` that reuses the deep-half and robber logic but anchored on
one receiver). Pick the target with C. Cost: the bracket leaves one fewer defender in the middle;
the tuner should show crossers and the backside receiver opening up.

**Built: A + B + C** as a call tag (`PassSetup::bracket`) on Cover 1 and 2-Man. Outside
receiver: his corner presses and trails, a safety cheats over and caps him (never under 12 yd).
Slot in Cover 1: his man takes outside leverage, the robber sits on his inside breaks. The call
sheet brackets the offense's clearly best receiver (4+ points better than the others) with
probability 0.8 x the coordinator's bracket dial.

## 3. Cover 0 and blitzes (pressure packages)

**Problem.** The rush is always four; there are no blitzers, no Cover 0, no fire zones.

**Options.**
- A. *Extra rushers as free runners.* A blitzing LB/DB runs a lane at the QB; the line still
  blocks four-on-five, so the extra man is usually free. Simple and roughly right for pressure
  numbers, but gives no pickup by the back.
- B. *Protection rules.* The offense's protection (5-man, back checks the weak side, 6-man with
  the back) assigns blockers by rule; the back picks up the first blitzer from his side. The
  RushPair already models a block; the back gets a pickup pair when a blitzer shows.
- C. *Fire zones.* Five rush, three under, three deep: the droppers use the existing fire-zone
  dropper rules from the first review (seam-flat on #2, middle hook on #3, deep thirds).

**Recommendation.** B + C. Cover 0 = man with every free defender rushing (6), corners inside
leverage and on top, never trail (already in the man technique table). Track blitz rate vs the
NFL (~26% of snaps), pressure when blitzing, and Cover 0 boom/bust.

**Built: B + C** plus a Cover 1 robber blitz tag. Calls `Cover0` (both safeties blitz, A gap
and edge) and `FireZone` (Cover 3 behind, Mike through the A gap, the weak safety down to the
hook). Protection: the center takes the first inside blitzer once he sees him; the back checks
for 0.3 s and stays in for one the center can't take; a man defender whose man stays in rushes
too (green dog). Blitzers use the same `RushPair` hand fight as the line. The QB throws hot when
a blitzer comes free. Results (11-on-11, 400 reps): Cover 0 14% sacks, 55% completions, 4.4% INT,
7.4 YPA (boom or bust); fire zone 3.7% sacks, 76% completions (soft underneath). Open: the
call sheet blitzes ~13% of snaps at league-average dials (NFL ~26% send 5+); no 6-man
protection with a tight end (no tight ends yet); on runs nobody is assigned to blitzers, so a
run into Cover 0 averages under a yard (fix with the run game).

## 4. Calls by down and distance (the defensive call sheet)

**Problem.** The tuner runs every coverage equally; there's no play caller.

**Options.**
- A. *Fixed weights per situation* (1st and 10, 2nd and medium, 3rd and short/long, red zone,
  goal line, two-minute) taken from the research (man ~24% overall, 40% on 3rd and short, ~45%
  in the red zone; Cover 3 the base call; two-high shells ~35%).
- B. *Coordinator personality*: a data record per team (aggressiveness, man/zone lean, disguise
  rate, blitz rate) that scales the weights.
- C. *Opponent tendencies*: weights shift toward what beats the offense's recent calls.

**Recommendation.** A now (it's in this change: `game.cpp` picks a coverage per situation), B
when teams exist as data, C later and only from what the AI could plausibly know (decision 19:
no hidden adjustment).

**Built: A + B.** `Team::dc` (`Coordinator`: aggression, man_lean, disguise, bracket, 50 =
league average) scales the situational weights: blitz calls x0.3-1.7, man calls x0.5-1.5, the
disguise rate and the bracket rate. Situations: 3rd and short and the goal line call more Cover
0; 3rd and long more two-high and fire zones; two-minute defense stops blitzing. The play-by-play
shows each call (`[cover 0 (blitz)]`, `[cover 1 (man), robber blitz, bracket A]`). Not built: C.

## 5. The QB's eyes

**Problem.** Underneath zone defenders can't react to where the QB is looking, and a human QB
has no way to "look off" a defender.

**Options.**
- A. *AI QB only.* The AI's current read is his eyes; zone defenders within ~5 yd of that
  receiver's lane tighten after their reaction lag. A human QB has no eyes (unfair advantage).
- B. *Eyes = the right stick (human) / current read (AI).* The human aims his eyes with the right
  stick (a small cone shown on the field); defenders read the cone. Looking a safety off becomes
  a real skill.
- C. *Eyes = the last receiver button hovered.* Lighter than a stick but less natural.

**Recommendation.** B. It keeps human and AI on the same rules (decision 19) and makes the
research's eye rules (curl-flat breaks when the shoulders turn, the post safety reads the QB)
playable. Add `Input` field for the right stick; the sim already has `kButtonSixth` etc.

**Built: A for the AI, a pre-snap choice for the human** (Rob, 2026-11-17: steering the eyes
with the right stick during the play is too granular for the player; great for the AI). The
eyes are a spot on the field (`PassPlay::eye_spot`), seen by defenders with their own reaction
lag: the middle safety (post / free safety) leans up to 4 yd toward them, underneath zone players
with nobody in their area drift up to 3 yd. The windup gives it away: the eyes go to the target
when the throw starts.
- AI QB: looks where he reads; on his drop a good decision-maker (20% + 60% x decisions) holds
  the middle (look-off) instead of staring at his first read.
- Human QB: before the snap he picks where his eyes start, `PassSetup::eyes` = Left / Middle /
  Right (debug view: Q or left-stick click cycles it for the next snap). They stay there until
  he starts his throw. Starting left vs right moves the Cover 3 post safety about 7 m.
- Not yet in Unreal (needs a pre-snap control there).
