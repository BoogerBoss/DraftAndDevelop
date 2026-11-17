# Coverage: what's not built yet, and how to build it

Status 2026-11-16. The coverage engine (`sim/src/coverage.cpp`) plays eight calls (Cover 1, 2,
3, 3 Match, Tampa 2, Quarters, Palms, 2-Man) with per-defender jobs, release reads, carries,
walls, match locks, deep players staying on top, and man technique (press, pedal, hip turn,
break reaction, trail). These five pieces are still missing. Each is written as options with a
recommendation; the research behind them is in `reports/NFL man coverage technique.md` and
`reports/NFL zone defender rules.md`.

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
