# #2 Draft class and prospect rework — proposal

_Status: proposal for Rob's review (2026-11-18). Group 4 of the implementation order. Not current until approved.
All numbers are placeholders to tune with the draft soak (#21)._

## What exists today

**Docs**
- **progression.md §3–4** (approved) defines what a prospect *is*: 24 prospect profiles (arrival High / Mid / Low ×
  room Big / Some / Little per column), 8 growth curves (same total, timing only), per-rating potentials, prospect
  age about 20–24+, body maturity by age, International as an origin flag, and busts only from scouting
  misjudgement, poor play or injuries (principle 8). §3 says blue chips and pro-ready players cluster in round 1 and
  project-type profiles fill rounds 2–7 and arrive in the **50s and 60s**; frequencies live in draft-class data and
  are tuned by #21.
- **00 §6** and **03 R14**: classes generated **2 years ahead**; juniors appear in the current class and some go back
  to school. **09 5g**: the "Undeclared" tag, the mid-January early-entry deadline, a returning junior keeps your
  scouting, develops a year, and the changeable parts of what you know widen a little.
- **02 "Class-strength swings"** (agreed 2026-11-17): a hidden strength per position group (mostly normal, sometimes
  weak or deep, rarely elite or barren, e.g. no first-round QB), an optional smaller whole-class roll, ceilings kept,
  no empty position, odds in data, pundits call it the fog way, AI boards and trade values react to scarcity.
- **02 F9**: scouts show the **visible profile** (Traits-based · Production-based · Polished · Project), the staff's
  projected range against the public mock, and depth-chart fit; the exact type only in hindsight.
- **02 N2–N3**: international ~3–5 % of players, European-born prospects rising each decade since 2020. **02 N5**:
  college prestige sets starting scouting knowledge.

**Code and data**
- `data/players/generator.json` `draftClass`: 12 prospects a team (384), a smooth **target-overall** curve from 75 to
  44 (curve 2.4, noise 2.5), ceilings overall 79 / potential 97, position shares as the roster shape, 1.6 % base
  chance of being born abroad. `classStrength`: group levels barren 4 % / weak 16 % / normal 60 % / deep 16 % /
  elite 4 % (count multiplier, overall and potential shift for the top 25 % of the class) plus a whole-class roll
  weak / normal / strong 20 / 60 / 20 (±1.2). `classGuardrails`: profile share ≥ 10 %, type share ≤ 16 %, top-32 mean
  64–75, 6–40 prospects with potential 85+, international share 2–7 %.
- `data/players/prospect-types.json`: the **old 18 hidden types** from 02 (Raw athlete, One-trick athlete,
  International as a type…) with weight, overall shift, potential gap, area shifts, draft age, fog start % and public
  bias. In `generator.cpp draft_class` **types are shuffled independently of talent**, so a "Blue chip" can land on a
  7th-round talent slot (only +8 overall). One potential number per player.
- `draft.cpp`: `generate_classes` (2 ahead; a class made a year early is a year younger), juniors = 28 % of a class,
  declare chance 0.95 at consensus rank ≤ 32 falling to 0.35 at rank 250+ (`draft.json`); a returning junior moves to
  next year's class. Prospects not yet drafted develop once a year at a 0.7 snap share (`franchise.cpp`, a college
  stand-in).
- `class_tiers.cpp`: each class's true level per tier (round 1, rounds 2–3, rounds 4–7) as a z-score against
  reference classes; each team sees it with a miss chance from its scouts; pick values move with the team's view.
- `fog.cpp` / `fog.json`: draft value = 0.6 × overall + 0.4 × potential (estimates); the consensus board adds the
  type's public bias; the scout bias "production" reads the visible profile. **The knowledge layer has no profile
  or curve guess**: no profile notes exist yet.
- **Development soak** (docs/reports/development.md): class median ~50, 90th percentile ~68, max 79, **top-32 mean
  71.9–74.8**, 85+ potentials 14–40 a class. The draft-class report shows each class's truth by hidden type.

**Missing or conflicting**
- **02's type table conflicts with progression.md.** 02 lists 18 types (Raw athlete, One-trick athlete,
  International as a type); progression.md has 24 profiles and makes International an origin flag. Progression.md
  is later and approved, and 00 §5 says it replaces the 02 prospect types, so this proposal uses the 24. The 02 table
  "Visible profile → Hidden types" needs a new mapping (below) and 02's text a tidy.
- Nothing ties profiles to draft position, round-1 rookies run ~73 (higher than "50s and 60s" for most), there are
  no growth curves, no per-rating potentials, no body maturity, and no profile notes.

## Principles
1. **The class is generated true.** A prospect's potentials are reachable by the normal rules of progression.md;
   nothing in generation makes a bust or a boom. Every bust or hit the soak finds must trace to scouting,
   play or injuries.
2. **Value first, shape second.** Each prospect gets a true draft value slot, then a profile decides how that value
   splits between where he arrives and how far he can grow. Round 1 is worth more than round 4 whatever the shape.
3. **Most rookies are not ready.** Non-blue-chips mostly arrive in the 50s and 60s; blue chips near ~77
   (progression.md §3). Development, not the draft alone, makes starters.
4. **Classes differ.** Position groups and whole classes swing (02 Class-strength swings); scouts and pundits read
   the swing through the fog.
5. **Scouts see shapes as notes, never numbers.** The visible group headlines; the profile and curve show only as
   scout notes, which can be wrong; the truth appears in hindsight (progression.md §3, principle 9).
6. **AI teams draw from the same classes under the same fog** (00 §8).

## The design

### 1. The generation order
For each class, in this order (one data file per step, all tunable):

| Step | What is rolled | Today | Change |
|---|---|---|---|
| 1 | Class size and position quotas | 12 a team, roster-shape shares | Keep |
| 2 | Class-strength rolls (group levels, whole-class level) | Yes | Keep, now acting on value slots (§6) |
| 3 | **Value slots**: one true draft value per prospect, top to bottom | A target-overall curve | Replace with a draft-value curve |
| 4 | Group per slot (strong groups win more top slots) | Yes | Keep |
| 5 | **Origin flag** (International) | Part type, part 1.6 % | Rework (§8) |
| 6 | **Profile**, by the slot's round tier, position and origin | Shuffled, not by tier | New (§3) |
| 7 | **Draft age**, by profile; juniors | By type | Rework (§5) |
| 8 | **Arrival and room per rating**, from the profile cells, scaled by body maturity | Area shifts + one potential | New (§4) |
| 9 | **Calibrate** to the slot: shift his arrival and potentials together so his true draft value equals the slot | Calibrates overall | Keep the idea, on value |
| 10 | **Growth curve**, per-column peak / peak-end / cliff ages | Development archetype, area ages | New (§7) |
| 11 | Personality, hidden ratings, tendencies, college, name | Yes | Keep (P8 archetype nudge now reads the profile) |
| 12 | Guardrails, retry up to 20 times | Yes | Extend (§10) |

**True draft value** stays fog.json's definition (0.6 × overall + 0.4 × overall potential, plus the position's draft
shift), now with overall potential derived from the rating potentials (progression.md §2).

**The value-slot curve** (placeholder): the best slot ~82, the 32nd ~74 (fog.json's round-1 cutoff), the 96th ~67,
the 224th ~58, the bottom ~46, smooth between, ± noise 1.5. The curve is tuned so the rookie-overall targets in §2
hold, not the other way round.

### 2. Targets: rookie overall and potential by round
True values at the draft. Round tiers are the class-tier tiers (class_tiers.cpp) plus undrafted.

| Tier (true value rank, 32 teams) | Arrival overall, most (p10–p90) | Median | Overall potential, median | Notes |
|---|---|---|---|---|
| **Blue chips** (any tier) | 74–79 | **~77** | ~86 | ~8 a class (§3) |
| Round 1, other profiles (1–32) | 62–72 | ~67 | ~84 | Pro-ready at the top (~70), projects ~63 |
| Rounds 2–3 (33–96) | 56–68 | ~62 | ~78 | |
| Rounds 4–7 (97–256, incl. comp picks) | 50–62 | ~56 | ~72 | |
| Undrafted (257–384) | 44–56 | ~50 | ~66 | |

- **Check:** at least ~80 % of drafted non-blue-chips arrive between 50 and 69.
- Top-32 mean drops from ~73 today to about **69–70** (8 blue chips at 77 + 24 others at ~67). The guardrail
  64–75 already allows it.
- **Knock-on to watch:** fewer ready rookies means the league's talent flow leans more on growth. The enhanced soak
  (#20) must keep the league mean overall flat (today 70.2, target 60–72, slope ±0.1).
- Ceilings stay: no rookie above 79 overall or 97 potential (generator.json).

### 3. Profiles: frequency by round tier
Share of each tier's slots (%). Each column sums to 100. A profile's row is its main home; nothing forbids a rare
appearance elsewhere (the tilts in §9 move these a little per position and origin).

| Profile | Visible group | R1 | R2–3 | R4–7 | UDFA | Usual draft age |
|---|---|---|---|---|---|---|
| Blue chip | Traits-based | 25 | 2 | 0 | 0 | 20–22 |
| Pro-ready | Polished | 20 | 9 | 3 | 1 | 21–23 |
| Project player | Traits-based | 12 | 7 | 4 | 2 | 20–22 |
| Balanced developer | Project | 5 | 6 | 4 | 3 | 21–22 |
| Young for class | Project | 5 | 5 | 4 | 3 | 20–21 only |
| Workout warrior | Traits-based | 4 | 5 | 4 | 3 | 21–23 |
| Frame to fill out | Project | 4 | 6 | 6 | 5 | 20–22 |
| Early peaker | Polished | 4 | 4 | 3 | 2 | 21–23 |
| Technician | Polished | 3 | 5 | 5 | 4 | 22–23 |
| Size prospect | Traits-based | 3 | 5 | 4 | 4 | 21–23 |
| Balanced | Production-based | 3 | 5 | 7 | 6 | 21–23 |
| Film junkie | Polished | 2 | 4 | 4 | 4 | 22–23 |
| System product | Production-based | 2 | 5 | 5 | 6 | 22–23 |
| College veteran | Production-based | 2 | 5 | 5 | 6 | 23–25 |
| Physical only | Traits-based | 2 | 4 | 4 | 5 | 21–23 |
| Needs to drop weight | Project | 1 | 3 | 4 | 4 | 21–23 |
| Small-school gem | Production-based | 1 | 5 | 6 | 6 | 22–24 |
| Position convert | Project | 1 | 3 | 4 | 4 | 21–23 |
| Two-sport athlete | Project | 1 | 2 | 3 | 3 | 21–23 |
| Maxed-out frame | Production-based | 0 | 2 | 5 | 6 | 22–23 |
| Overachiever | Production-based | 0 | 3 | 5 | 6 | 22–23 |
| Late bloomer | Project | 0 | 2 | 4 | 7 | 21–23 |
| One-trick | Traits-based | 0 | 2 | 4 | 6 | 21–23 |
| New to the game | Project | 0 | 1 | 3 | 4 | 22–26 |

- **Blue chips:** 25 % of round 1 + 2 % of rounds 2–3 ≈ **9 a class** (32 teams), before class-strength swings.
  "Rare" (progression.md §3) at the level of the whole class (~2 %).
- **Visible-group shares** across a class come out at about Traits-based 23 %, Production-based 31 %, Polished
  16 %, Project 30 % (the existing guardrail ≥ 10 % each holds).
- **Mapping to the four visible groups** (02 F9's headline; replaces 02's "Visible profile → Hidden types" table).
  The rule: the group says *where scouts think his value comes from*: tools (Traits-based), college output
  (Production-based), readiness (Polished) or growth still to come (Project).
  - Traits-based: Blue chip, Project player (replaces 02's Raw athlete), Workout warrior, Size prospect, One-trick,
    Physical only.
  - Production-based: Overachiever, Small-school gem, System product, College veteran, Maxed-out frame, Balanced.
  - Polished: Pro-ready, Technician, Early peaker, Film junkie.
  - Project: Late bloomer, Position convert, Young for class, Two-sport athlete, New to the game, Frame to fill out,
    Needs to drop weight, Balanced developer.

### 4. Arrival and room: from cells to ratings
Each profile cell (progression.md §3 table) becomes numbers per rating in that column, before calibration:

| Arrival | Offset from the position's norm at his value | | Room | Rating potential above arrival |
|---|---|---|---|---|
| High | +6 | | Big | +12 to +20 |
| Mid | 0 | | Some | +5 to +10 |
| Low | −7 | | Little | 0 to +3 |

- Each rating varies around its cell (sd ~3 on arrival, ~2 on room), so two players with one profile never match.
- **Hard columns** (size/strength/power, speed/movement) stop at their potentials; **soft columns** (technical,
  mental) can go +3 past theirs (progression.md §2). Generation sets the potentials only; it never plans the +3.
- **Special cells:** One-trick picks one key skill High / Little, the rest Low / Little. Two-sport athlete gets 2–3
  odd highs in unusual skills (today's `spikes`). Position convert's technical cells apply at the **new** position
  and his proficiency there starts at 55–80 (today's data). New to the game rolls each physical cell
  (any arrival, Some or Little room). Needs to drop weight: weight falls as speed/movement grows (body weight moves
  with the size column, progression.md §1).
- **Calibration** (step 9) shifts arrival and potential of every rating by the same amount, so the room the profile
  set is kept and the slot's value is hit.
- **Overall potential** is derived from the rating potentials, weighted like his overall (progression.md §2), and
  then capped at 97.

### 5. Prospect age, body maturity and juniors
**Draft-age spread** (at the draft; placeholder, from the profile ranges in §3):

| Age at the draft | 20 | 21 | 22 | 23 | 24 | 25+ |
|---|---|---|---|---|---|---|
| Share of the class | 4 % | 26 % | 40 % | 22 % | 6 % | 2 % |
| Body maturity: physical natural growth multiplier at that age | 1.0 | 0.9 | 0.75 | 0.55 | 0.4 | 0.3 |

- **The same maturity table feeds generation and growth.** Generation scales his **physical room** by the maturity
  of his draft age (relative to 22), so a 24-year-old "Frame to fill out" gets less strength room than a
  20-year-old one, and the natural growth he still has can deliver its usual ~80 % of the room. This keeps
  principle 1: older prospects aren't hidden busts. Weight-room and conditioning volume (progression.md §4) carry
  the rest, as for anyone.
- **Age moves runway, not quality.** Per-column peak ages are absolute ages, so an older rookie has fewer years
  before his peaks and his curve is stretched over a shorter runway (progression.md §4). Equal value at the draft,
  shorter shelf life. The draft soak measures whether this is felt but not decisive (#21).
- **Juniors** (03 R14; 09 5g): keep 28 % of a class as juniors, always 20–21 at the draft. **Declare chance**: keep
  `draft.json`'s rank curve (0.95 at consensus rank ≤ 32 → 0.35 at 250+) and add personality: financial ambition
  raises it, loyalty and Big mental room (still learning the game) lower it, up to ±0.15 (placeholder). Your
  staff's "will he declare?" estimate reads the same factors through the fog (09 5g).
- **A college year** (returning juniors, and every prospect in next year's class): the weekly model doesn't run on
  prospects; instead each prospect gets **one college year** at the league-year rollover: natural growth only,
  ~15 % of each column's room (physical × maturity). Rare events: ~5 % lose 1–3 points in a column (a college
  injury; feeds #33 later), so ratings and measurables can rise or fall (09 5g). **Next year's class is generated
  at its draft-day truth and back-dated one college year**, so the §2 targets hold at the draft. A junior who
  returns gets a second college year and may change tier, which moves his new class's true strength
  (class_tiers.cpp recomputes it).

### 6. Class-strength swings on the new generator
Keep 02's agreed rules and `generator.json`'s odds; only the target changes from "overall" to "value":
- A group's level still sets its share of the top slots (`countMult`) and shifts the value of its top-quarter
  slots (`shift` + `potShift` folded into one value shift: barren −5, weak −2, deep +2, elite +3.5).
- **Blue chips follow strength**: the blue-chip share of a group's round-1 slots is ×2 for elite, ×1.4 deep, ×0.6
  weak, **×0 barren**. A barren group gets **at most one round-1-value prospect** (02's "no first-round QB").
- The whole-class roll (weak / normal / strong, ±1.2 value) stays smaller than the group rolls.
- No group is ever empty; ceilings hold.
- **Target spread across classes** (for #21): top-32 mean varies by about ±1.5 class to class (today's range is
  71.9–74.8 with a mean ~73; the swing should stay at least that wide after the rework), and in any 20 drafts each
  group sees at least one weak-or-barren and one deep-or-elite year.

### 7. Growth curves
Rolled at generation, independent of profile except for these tilts (progression.md §4: "some pairings are more
likely").

| Curve | Base share | Raised by (×) | Lowered by (×) |
|---|---|---|---|
| Year-one leap | 15 % | Pro-ready, Early peaker, College veteran (1.5) | Late bloomer, Young for class (0.5) |
| Steady climb | 25 % | — | — |
| Second-year leap | 18 % | Position convert, Two-sport, New to the game (1.5) | — |
| Late bloomer | 8 % | Late bloomer profile (3), Young for class (1.5) | Pro-ready, Early peaker, College veteran (0.5) |
| Fast finisher | 10 % | Early peaker (2), Pro-ready, College veteran (1.5); RB (1.3) | Late bloomer profile (0.3) |
| Slow burn | 10 % | Late bloomer profile (2), Young for class (1.5); QB (1.5) | Pro-ready, College veteran (0.5) |
| Stall and break | 4 % | New to the game, Position convert (2), Late bloomer profile (1.5) | — |
| Lifelong learner | 10 % | Film junkie, Technician, Overachiever (2) | Physical only (0.3) |

- Every curve delivers the same total natural growth (progression.md §4). The draft soak checks it.
- **Per-column peak, peak-end and cliff ages** come from the position defaults (data) ± per-player variation, then
  profile shifts: College veteran and Early peaker −1 year (earlier peaks, progression.md §3), Young for class +1
  (peak ages a year later), others 0. These replace today's development archetypes and `ageShift`.

### 8. The International origin flag
- Rolled for every prospect before the profile (step 5): **3.5 % of a class** in 2027, **+0.5 points a decade**
  from 2020 (02 N3), capped at 6 % (placeholder; inside 02 N2's 3–5 % for now and the 2–7 % guardrail).
- A flagged prospect's profile odds tilt: New to the game ×4, Two-sport athlete ×1.5, Size prospect ×1.5, Project
  player ×1.5 (New to the game is common but not required, progression.md §3).
- Keeps today's effects: hometown abroad, "International pathway" instead of a college 60 % of the time,
  lower starting % scouted (fog start −10), costlier and slower to scout (03 R8). Adds: his home-country preference
  (05 S1) is rolled higher on average.

### 9. Position tilts
Small multipliers on §3's weights per position group (placeholder; 1 = no change):

| Group | More likely | Less likely |
|---|---|---|
| QB | Pro-ready, Project player, Film junkie (1.5) | Physical only, One-trick, Size prospect (0.3) |
| RB | Early peaker, Pro-ready (1.5), Workout warrior (1.3) | Late bloomer, Film junkie (0.5) |
| WR / CB | Workout warrior, One-trick (speed) (1.5) | Size prospect, Needs to drop weight (0.4) |
| TE | Position convert, Two-sport athlete (1.5) | — |
| OL / DL | Frame to fill out, Size prospect, Needs to drop weight (1.5) | One-trick (0.5) |
| Edge / LB / S | Physical only, Project player (1.3) | Maxed-out frame (0.6) |
| K / P / LS | Overachiever, College veteran (2) | Blue chip (0), Frame to fill out (0.3) |

### 9b. Position shape: elite share, spread and class share (added 2026-11-19 after the position review)
Measured on the current build (3 seeds × 20 seasons) against the video game's ratings and real peak lengths:
docs/research/position-tiers.md. Today every position gets the same talent curve, so positions with long primes
pile up stars (TE, OL, kickers) and short-prime positions run thin (RB, CB). **These are odds, never rules (Rob,
2026-11-19):** a position can still have a great class or none, and nothing pushes a position back toward its
target. Real top-100 lists are context only; they reflect positional value and fame, not quality within a position.

Three new per-position settings (all placeholders, tuned by #20 and #21):
- **Elite share:** a multiplier on how many of a class's elite-potential slots (85+ potential) go to the group.
- **Spread:** a multiplier on how far ceilings vary within the group (more elite and more poor ceilings).
- **Class share:** prospects per position in a class (today the roster shape).

| Group | Target shape (share of 85+ players ÷ roster share) | Elite share | Spread | Class share | Other |
|---|---|---|---|---|---|
| QB | A few stars and a long tail of bad starters (Rob): ×1.2–1.5; 32nd-best QB about 70 | ×1.2 | **×1.5** (widest) | 3 | Best ones can reach 85+ by year 3–4 (Pro-ready tilt; progression's processing growth) |
| RB | High-end quality and a deep pool (Rob): ×1.2–1.5; 32nd-best about 78–80 | ×1.4 | ×1.0 | **3 → 4** | More often ready on arrival (§9 tilts); short prime (progression.md) |
| WR | ×1.2–1.3 | ×1.15 | ×1.0 | 6 | — |
| TE | About ×0.7 | **×0.6** | ×1.0 | 3 | Rookies start low through lower arrival, not +4 room (drop `rookieGapBonus`) |
| OL | About ×1.0, steady over 20 seasons | ×0.85 | ×1.0 | 9 | Find the long-save creep first (#20) |
| DL / Edge / LB / S / FB | As now (about ×0.9–1.0 / ×1.0 / ×0.7 / ×0.8–0.9 / few) | ×1.0 | ×1.0 | as now | Edge's premium is pay (#9), not more stars |
| CB | About ×1.0 | ×1.3 | ×1.0 | 6 | Higher arrival tilt (good corners play early) |
| K / P / LS | A tight band, median about 75, 2–4 at 85+ league-wide, 90+ almost never | ×0.3 | **×0.5** | 1.5 | Potential ceiling about 90 instead of 97 |

### 10. Guardrails (extend `classGuardrails`)
Keep today's; add: blue chips 4–16 a class; share of drafted non-blue-chips arriving 50–69 ≥ 0.75; every group
has ≥ 1 prospect in the round-2–3 tier; international share 2–7 %; no profile above 12 % of a class.

### 11. How scouts see profiles and curves
**The headline** stays the visible group (02 F9). **Under it, scout notes**, one per column cell he has picked up,
plus at most one curve hint. Notes are words, never numbers (09 6g).

| What | Example notes | Judged by | Chance a note appears | Wrong-note chance |
|---|---|---|---|---|
| Size/strength room | Big: "frame to add strength" · Little: "maxed out physically" | athleticism + potential (average) | % scouted / 100 × (0.5 + skill / 40) (fog.json's note rule) | ~8 % |
| Speed/movement room | Big: "will get quicker as he slims" · Little: "won't get faster" | athleticism + potential | same | ~8 % |
| Technical room | Big: "raw technique, lots to coach" · Little: "technique close to finished" | technique + potential | same | ~8 % |
| Mental room | Big: "still learning to read the game" · High arrival: "sees the game early" | mental + potential | same | ~8 % |
| Curve hint | "ready to help right away" (Year-one leap, Fast finisher) · "needs a year" (Second-year leap) · "long-term project, be patient" (Late bloomer, Slow burn) · "could click suddenly" (Stall and break) · "keeps getting better" (Lifelong learner) · none for Steady climb | potential only | half the note chance | ~12 % |

- **Projection difficulty (Rob 2026-11-19).** Some prospects are simply harder to project. Not a separate roll: it
  comes from what he is.
  | Harder to project | Easier |
  |---|---|
  | Big room in a column (the more room, the more doubt) | Little room |
  | Project player, New to the game, Position convert, Two-sport athlete, Young for class | College veteran, Pro-ready, Maxed-out frame |
  | Small school, international pathway | Powerhouse program, a long starting record |
  | A serious college injury (#33 §9) | — |

  Effect (placeholders): his potential band starts wider and **narrows more slowly per look**, with a higher floor
  while young (#25 §2: about 30 wide for the hardest 21-year-old, about 18 for the easiest, around today's 24); scouts'
  notes on him are wrong a little more often (wrong-note chance up to ×1.5). **Shown only as the band width and the
  meter**, never as a rating: a raw athlete reads "68–92 ▮▯▯▯" beside a polished senior's "74–82 ▮▮▮▯" after the same
  scouting. It creates no busts by itself; it makes judging him harder, so more busts and steals come from these
  players (progression.md principle 8). AI teams face the same difficulty through their own scouts; an upside-loving
  GM gambles on wide bands (#9).
- **Potential bands never give the truth away:** an error floor and a random offset (#25 §3b), so the midpoint is not
  a tell even for a fully scouted prospect and a great scout.
- **Notes, potential band and group label come from one belief.** The scout's estimated arrival and room per
  column produce his notes, his potential band and the group he labels, so they never contradict each other. A
  mislabel always has a reason (he misjudged a column), never a dice roll on the label itself.
- **System product:** 2–3 of his technical ratings are flagged at generation; scouts' estimates of those read
  +4 high until he is on a pro roster, and the public board keeps today's +5 public bias (progression.md §3: "scouts
  tend to overrate a few technical ratings").
- **Scout biases** (02 P6) still act only on overall grades; "production" bias now reads Production-based scouts'
  labels (unchanged code path).
- **Hindsight** (00 §6: exact only in hindsight): the exact profile and curve appear on the player's **Draft profile**
  tab at the end of his **fourth pro season** (the rookie deal's end), for every team (it's history). Each scout's
  group labels and room notes are scored on the Hindsight screen (09 5g).

## What you see
- **College board** (09 5g): add an optional **Profile** column (the director's visible-group word) and a filter by
  group. No confidence meter on the group, as with the verdict (02 F1: its vagueness does the job; scout notes show
  the doubt).
- **Board header strip** (This year's / Next year's draft): the pundits' class read by position ("deep receiver
  class · weak QB year", from `pundit_view`) beside your director's read per round tier (`class_tier_view`). Both
  can be wrong; hindsight shows the truth after the draft.
- **Player page, Profile tab** (09 6a): visible group + notes, each with the scout's name; Reports tab shows which
  scout wrote which note and his track record.
- **Undeclared juniors**: as 09 5g; the to-do at the deadline lists who returned, with a note if a returning junior
  was on your shortlist.
- **News**: "Deep class at receiver, pundits say" at the combine; "X returns to school" at the deadline.
- **Draft profile tab** (pros): after year four, "In hindsight: Frame to fill out · Second-year leap", beside your
  frozen draft-year report.

## AI teams
- Same classes, same fog, same notes (00 §8). AI boards already use their own estimates; potential estimates
  include the room notes because both come from one belief.
- AI drafting keeps value + need + scarcity + GM philosophy (draft.json). **Curve hints and draft age** feed AI
  value through #9 (a win-now GM discounts "long-term project" and older-runway prospects less than a rebuilding
  one discounts them; detail belongs to #9, Group 6).
- Scarcity: unchanged (a barren-year QB is worth more), now with blue chips following group strength.

## Interactions
- **#1 progression:** reads the profile, curve, rating potentials, per-column ages and maturity table this
  generates. Its weekly step does the rest.
- **#21 draft soak:** proves the targets in §2, §5, §6 and the "no built-in busts" rule.
- **#25 exactness:** profile and curve become known only in hindsight; rating potentials never.
- **#9 AI valuation:** prices profile notes, curve hints and age.
- **#33 injuries:** college injuries for returning juniors (rare); pro injuries are a bust cause.
- **#24 wording:** note texts and visible-group words follow the one wording standard.
- **Supplemental draft (03 R6):** entrants come from the main class, so they keep their profile and curve.
- **UDFA scramble:** the undrafted tier is §3's UDFA column.
- **Set history (progression.md open point 5):** generated veterans and the 1946–2026 history need a profile and
  curve too; give veterans a profile by the same tier table using their generated overall, and a curve whose
  remaining share is spent (they keep the profile for life, progression.md §3).
- **Shareable classes (03 #21, later):** the class file format should store profile, curve and potentials.

## Soak checks
All in #21 (draft soak): rookie overall and potential by tier and profile; share of drafted non-blue-chips at
50–69; blue chips per class; profile mix by tier; draft-age spread and its effect; juniors returned per year;
class-strength spread; international share; curve totals equal; share reaching potential by profile and by
draft age.

## Build notes
- **Data:** replace `prospect-types.json` with `prospect-profiles.json` (24 profiles: group, cells, tier weights,
  age range, curve tilts, position tilts, special rules); add `growth-curves.json` (8 curves + base shares); move
  the maturity table to development data (shared with progression); `generator.json draftClass`: a value-slot curve
  replaces `topOverall` / `bottomOverall` / `curve`; `classStrength` gains the blue-chip multipliers; international
  base and decade growth; guardrails as §10; per-group `eliteShare`, `spread`, `potentialCap` and `groupShares` as
  §9b (positions.json `rookieGapBonus` for TE goes). `draft.json`: declare-chance personality terms, college-year share.
- **Code:** `generator.cpp draft_class` follows §1's order; `make` builds per-rating arrival and potentials from
  cells; drop development archetypes and `ageShift`. `draft.cpp generate_classes` back-dates next year's class one
  college year; the league-year rollover gives prospects a college year instead of `develop_one_year` at 0.7 snaps.
  `fog.cpp`: a profile guess and notes from the scout's per-column belief; System-product flags.
  `class_tiers.cpp`: unchanged (it reads true draft value).
- **Player record:** profile, visible group, curve, international flag, rating potentials, per-column ages (shared
  with progression's build).

## Questions for Rob
1. **24 → 4 mapping:** use the mapping in §3 (Project player under Traits-based, Maxed-out frame and Balanced under
   Production-based, Frame / Needs to drop weight / Balanced developer / New to the game under Project)?
   _Recommend yes._
2. **Blue chips:** about 9 a class (a quarter of round 1), swinging with group strength? _Recommend yes._
3. **Rookie targets:** round-1 non-blue-chips ~67 (62–72), rounds 2–3 ~62, rounds 4–7 ~56, undrafted ~50; top-32
   mean falls from ~73 to ~69–70? _Recommend yes, tuned by #21 and watched by #20's league mean overall._
4. **Age and room:** scale physical room by the age maturity table at generation, so older prospects aren't hidden
   busts? _Recommend yes._
5. **College year:** prospects get one college year of natural growth (~15 % of room) at each rollover instead of
   today's yearly development at 0.7 snaps; next year's class is generated at draft-day truth and back-dated?
   _Recommend yes._
6. **Hindsight timing:** exact profile and curve shown after the fourth pro season, to every team? _Recommend yes._
7. **Profile column:** shown as a word with no confidence meter, like the verdict? _Recommend yes._
8. **International share:** 3.5 % in 2027, +0.5 points a decade, capped at 6 %? _Recommend yes._
9. **02's type table:** mark 02's "Prospect types" table superseded by this mapping (Raw athlete → Project player;
   International → origin flag)? _Recommend yes (stale-text tidy)._
10b. **Projection difficulty (§11, Rob 2026-11-19):** harder-to-project prospects (big room, raw profiles, small
    school, international, college injuries) get wider, slower-narrowing potential bands, shown only as width and
    meter? _Approved in chat; confirm the placeholders at build._
10a. **Overall cap (Rob 2026-11-19, progression.md §2):** generated overall potential capped at about 92 (today's
    `maxPotential` 97 goes); kickers' lower ceiling in §9b scales down with it (about 88)? _Recommend yes._
10. **Position shape (§9b, added 2026-11-19):** add per-position elite share, spread and class share as in §9b's
    table, as odds tuned by #20 and #21, never caps? _Recommend yes; the targets came from your calls on QB, RB and
    kickers in the position review._
