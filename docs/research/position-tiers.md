# Star players by position: our league vs the video game and the real league (2026-11-19)

_Reference only (Rob, 2026-11-19): a sense check of the shape of our league, not targets to hit. Source notes:
[position-tiers/video-game-ratings.md](position-tiers/video-game-ratings.md) (the yearly pro football video game's
launch ratings, three editions counted in full) and [position-tiers/real-league.md](position-tiers/real-league.md)
(real top-100 lists, positional value, how long players stay near their peak)._

## How it was measured
- **Ours:** the current build (yearly development, before progression.md is built), 20-season franchise run, three
  seeds (2027, 2028, 2029), rostered players at the end of the run, averaged. Seeds swing a lot (OL had 15 to 33
  players at 85+), so read the shape, not single numbers.
- **Video game:** every rostered player at launch in three recent editions. Its overalls run higher than ours
  (median 73, about 10 % of players at 85+; ours is about 5–6 %), so compare **shares**, not counts.
- **Real league:** the players' top-100 vote (7 years) and a grading site's top 101 (4 years). The vote rewards
  fame (QBs, receivers, running backs, sacks); the grades are closer to true talent.
- **The real lists are not a measure of quality (Rob, 2026-11-19).** They mix quality with positional value and
  fame: an edge rusher of a given quality makes a top-100 list where an off-ball linebacker of the same quality
  doesn't. Our overall is quality within a position, so the real column is context only. Star shares lean on the
  video game (which rates quality within a position) and on how long real players stay near their peak; the
  premium positions (QB, Edge) get no extra stars because of their real list counts.
- **Ratio** = a group's share of all 85+ players ÷ its share of roster spots. 1.0 = its fair share.

## Share of stars vs share of roster

| Group | Ours (85+) | Ours (90+) | Video game (85+) | Real (top 100) | Verdict |
|---|---|---|---|---|---|
| QB | ×0.65 | ×0.30 | ×1.3 | ×2.1–3.1 | **Too few star QBs** |
| RB | ×0.48 | ×0.56 | ×1.4 | ×1.2–1.5 | **Too few star RBs** |
| WR | ×1.0 | ×0.9 | ×1.3 | ×1.05–1.6 | Slightly low |
| TE | ×1.7 | ×2.2 | ×0.7 | ×0.65–0.7 | **Far too many star TEs** |
| OL | ×1.3 | ×1.2 | ×1.1 | ×0.5–1.1 | A bit high, and swings and creeps by seed |
| DL | ×0.9 | ×1.0 | ×0.85 | ×0.9–1.0 | Fine |
| Edge | ×0.9 | ×0.6 | ×1.0 | ×1.4–1.6 | Slightly low |
| LB | ×0.7 | ×0.7 | ×0.65 | ×0.7–0.75 | Fine (all three agree LBs are under) |
| CB | ×0.65 | ×0.55 | ×1.0 | ×0.7–1.05 | Low |
| S | ×0.95 | ×0.4 | ×0.9 | ×0.8 | Fine at 85+, thin at 90+ |
| FB | ×0.7 | — | ×0.8 | ×0.2 | Fine |
| K / P / LS | ×1.6 | ×2.7 | ×0.5 (none at 90+ in two editions) | ~0 | **Far too many star kickers and punters** |

## The starter tier: the 32nd best at each position

The worst league-wide starter (one per team; for multi-starter groups the 32nd best player is shown for both).

| Group | Ours #1 / #10 / #32 | Video game #1 / #10 / #32 |
|---|---|---|
| QB | 89 / 82 / 76 | 99 / 85 / 72 |
| RB | 91 / 80 / 71 | 99 / 88 / 80 |
| WR | 93 / 85 / 80 | 99 / 90 / 83 |
| TE | 94 / 87 / 78 | 98 / 85 / 75 |
| OL | 93 / 88 / 83 | 99 / 93 / 85 |
| DL | 94 / 85 / 79 | 97 / 88 / 79 |
| Edge | 90 / 84 / 75 | 99 / 89 / 80 |
| LB | 91 / 83 / 75 | 97 / 85 / 79 |
| CB | 91 / 83 / 78 | 97 / 89 / 82 |
| S | 90 / 83 / 76 | 95 / 88 / 80 |
| K / P | 93 / 85 / 74 | 87 / 78 / 69 |

Our top end is lower by design (potential capped at 97, no 99 club). The shape is what matters:
- **QBs are squeezed into the middle:** fewer stars than the video game, but our 32nd QB (76) is better than its 72.
  Real leagues have a few great QBs and a long tail of poor ones; ours has neither.
- **RBs fall off fastest:** our 32nd RB is 71 against its 80. The real "dime a dozen" is a deep pool of good backs;
  ours is thin below the top ten.
- **TEs and kickers sit too high** in every slot.

## How long players stay near their peak (real league, medium confidence)

| Group | Years near peak | Shape |
|---|---|---|
| RB | 3–4 | Near their best as rookies; starters fall from about 27 |
| TE, CB, S | 4–5 | DBs peak sharply around year 3, then slide |
| LB, OL | 5–6 | OL improves to about year 7 and holds to year 12 |
| WR, DL | 6–8 | WR has the flattest plateau |
| QB | 6–10 | Improves from year 3 to year 8; drops around year 10 |

**Stars at a position ≈ how many arrive × how long each stays.** That is why real QBs are over-represented
(Rob's concern is real, and it is realistic up to about ×1.5–2). It also explains our TE excess: our TE ages
(physical 25/29, technical 28/32, mental 30/34, cliff 33–34) give TEs a long prime, where the real league's is short, and TE prospects get 4 extra points of room
(`rookieGapBonus`, from position-aging.md §2's "rookie TEs start further below their potential"), so more of them
grow into stars. Kickers and punters have the longest primes of all (cliff 38–42, decline ×0.35) and no lower
ceiling, which explains their excess.

## Other findings worth keeping
- **RB replaceability is about cost, not equal talent.** First-round backs play far more and produce far more per
  snap than later picks; the case for cheap backs is that a replacement-level back is close enough and top RB pay
  barely grew while the cap nearly tripled.
- **Positional value is QB-heavy, RB-light.** A grading site's wins-above-replacement for the top 32 at each
  position puts QB far ahead, then CB and S, with RB near the bottom. Stars at a position and pay at a position
  are separate questions: the market (#9) should price value over replacement.
- **The video game's known complaints:** too many 99s (no room to grow), overalls weighted to awareness (veterans
  favoured, rookies held near 80), rescaling between editions, disputed kicker and punter ratings.
- **An aging idea from the analysis:** model late decline as a yearly chance of a sudden drop that rises with age
  rather than one smooth curve (matches position-aging.md §2's QB late-career split).

## Position targets (discussed with Rob 2026-11-19; carried into proposals #2, #9, #20 and progression.md)

**These are odds and watch items, not guardrails (Rob).** Every lever below changes how likely something is, never
whether it can happen: a great kicker, a star TE in his 30s or a class with no elite QB can all still occur. Nothing
pushes a position back toward its target and no player is capped because his position "has enough stars". The real
lists are context only (see "How it was measured"); targets come from the video game's within-position ratings, from
how long real players stay near their peak, and from Rob's calls. Every number is a placeholder to tune.

**Levers:** elite share (how many prospects per class get 85+ potential, per position; new), spread (how far
ceilings vary within a position), arrival and room tilts (#2 §9), prime length (per-column ages, progression.md),
class share (prospects per position), and pay (value over replacement, #9).

| Group | Target shape (85+ ratio) | Now | Change | Why |
|---|---|---|---|---|
| QB | A few stars and a long tail of bad starters (Rob). ×1.2–1.5; 32nd-best QB about 70 | ×0.65; 32nd is 76 (squeezed) | Widest ceiling spread of any position (more elite and more poor ceilings); the best can reach 85+ by year 3–4 (Pro-ready tilt, faster processing growth with high learning); keep the long prime | Real QB quality varies most and stars last 6–10 years; today every position has the same spread and QB ratings grow late |
| RB | High-end quality and a deep pool (Rob); short primes, cheap. ×1.2–1.5; 32nd-best about 78–80 | ×0.5; 32nd is 71 | More often ready on arrival (high arrival / little room tilted up, not required); more backs per class (3 → 4 per 53); the extra RB decline starts at the cliff (29–30), not 27; low pay through value over replacement | Real backs are near their best as rookies and peak 3–4 years; cheap because good ones are easy to find |
| WR | Many stars, long plateau. ×1.2–1.3 | ×1.0 | Small rise in elite share | Flattest real plateau (6–8 years) |
| TE | Few stars. About ×0.7 | ×1.7 | Shorter prime (technical peak end and cliff about 2 years earlier); rookie TEs start low through lower arrival rather than +4 room (`rookieGapBonus`); lower elite share | Real TEs peak 4–5 years; ours get a long prime and extra room |
| OL | Deep and steady. About ×1.0, stable season 5 to 20 | ×1.3 (15–33 by seed), rising | Keep the long prime; slightly lower elite share; first find whether the +3 soft ceiling piles up over the long plateau | The long prime is real; the creep is the bug |
| DL | About ×0.9–1.0 | ×0.9 | None | Matches |
| Edge | About ×1.0 | ×0.9 | None | Premium pay comes from positional value (#9), not more stars |
| LB | About ×0.7 | ×0.7 | None | The video game rates off-ball LBs the same way |
| CB | About ×1.0 | ×0.65 | Higher elite share and higher arrival; keep the short prime and the late CB → S move | Real DBs peak sharply around year 3: young, brief stars |
| S | About ×0.8–0.9, a few 90+ | Fine at 85+, thin at 90+ | Small rise at the very top | Close already |
| FB | Few | Fine | None | Low value |
| K / P / LS | A tight band, median about 75, 2–4 at 85+, 90+ almost never | 10 at 85+, 3 at 90+ | Lower potential ceiling (about 90) and narrower spread; keep long careers; own soak check, outside the cross-position ratios | Little value, so the real lists can't judge them; the video game's tight band is the guide |

**Across positions:** tune mainly by how many stars arrive (elite share), not by ages (they match the aging
research, except TE and when the RB decline starts). Stars and pay are separate questions: RBs can be good and cheap
and Edge expensive because the AI prices value over replacement. How much each position matters on the field is
backlog #34.
