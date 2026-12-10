# #2 Draft class and prospect rework — proposal

_Status: **approved by Rob 2026-11-19** (bottom-up stacked rolls, no named types). Group 4 of the implementation
order. Folded into 00 §5–§6, progression.md §3–4, 02 and #27. All numbers are placeholders that need a lot of testing and
tuning (#20, #21)._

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

**Missing or conflicting** (as found before the rework)
- **02's type table conflicts with progression.md.** 02 lists 18 types (Raw athlete, One-trick athlete,
  International as a type); progression.md has 24 profiles and makes International an origin flag. Progression.md
  is later and approved, and 00 §5 says it replaces the 02 prospect types, so this proposal uses the 24. The 02 table
  "Visible profile → Hidden types" needs a new mapping (below) and 02's text a tidy.
- Nothing ties profiles to draft position, round-1 rookies run ~73 (higher than "50s and 60s" for most), there are
  no growth curves, no per-rating potentials, no body maturity, and no profile notes.

**Rework, 2026-11-19 (Rob).** The first draft (value slots, 24 named profiles, 8 named curves, blue chips as the
round-1 hinge) is **replaced**. Prospects are now **built from the bottom up from stacked random rolls**, with **no
named types at all**; what kind of player he is emerges from his rolls, and the class's strength is **measured after
it is generated**, never set first. **Every spread, tail and target below is a placeholder that needs a lot of
testing and tuning** (#20, #21).

## Principles
1. **The class is generated true.** A prospect's potentials are reachable by the normal rules of progression.md;
   nothing in generation makes a bust or a boom. Busts and hits come from scouting bands, play and injuries.
   **Scouts are never wrong on purpose**, only through their bands (and their own leanings, §9).
2. **No names, no types.** No profiles, no blue chips, no named curves. "Good now", "good later", "late bloomer",
   "long prime" are where a player's rolls landed, described by scouts in words.
3. **No two players alike.** Every rating is rolled on its own; any combination can happen (great speed,
   acceleration and jumping with poor change of direction).
4. **Talent and shape are separate.** How good he is never decides what kind of player he is, and the reverse.
5. **Outliers are very important (Rob).** Every roll has fat tails; the systems never pull an outlier back toward
   normal.
6. **Classes differ** by position volume (slow trends), by where the talent sits (aggressive), and a little overall
   (modest).
7. **One generator for every person** (#27): prospects, generated veterans at league start, the set history and
   staff, each with its own multipliers.
8. **AI teams draw from the same classes under the same fog** (00 §8).

## The design

### 1. The generation order
For each class (one data file per step, all tunable):

| Step | What is rolled | Section |
|---|---|---|
| 1 | **Position volume**: how many prospects per position, from the slow position trends plus this year's roll | §2 |
| 2 | **Class level** (whole class, modest) and **position-in-class level** (per group, aggressive) | §2 |
| 3 | Per prospect: **origin and background facts** (age, school level, international, convert, two-sport, new to the game, junior) | §6 |
| 4 | **Body**: height, arm length, hand size, weight now and settled weight, inside his position's limits | §3 |
| 5 | **Talent** (his level) and **room** (now vs later) | §4 |
| 6 | **Every rating**: current on its position's bell curve, shifted by talent and body; potential = current + rating room | §4 |
| 7 | **Development dials**: growth timing, peak start, peak length, decline rate | §5 |
| 8 | **Person layer**: personality, mind and hidden traits, preferences: independent bell curves, no link to talent | §7 |
| 9 | **Measure the class**: overall, potential and draft value per prospect; class and group strength labels | §8 |
| 10 | Guardrails (watch items; retry only on broken data, never to force a shape) | §10 |

**True draft value** stays fog.json's definition (0.6 × overall + 0.4 × overall potential, plus the position's draft
shift), with overall potential derived from the rating potentials (progression.md §2). **There is no value-slot
curve:** the order of the class comes out of the rolls.

### 2. Class volume and level
**Position volume: slow random trends (Rob).** Each position group's share of a class follows a slow random drift
over roughly 5–10 years, always pulled back toward its normal share and capped (placeholder ±25 %). **Nothing reads
the league's schemes** (no feedback loop). This year's roll sits on top, independently: a big crop of defensive ends
says nothing about next year. Mean reversion applies to these trends only, never to a player.

**Two level rolls:**
| Roll | Moves | Placeholder spread |
|---|---|---|
| **Class level** | Every prospect's talent a little | ±1–2 (today's whole-class ±1.2): **the yearly swing in total talent stays modest** |
| **Position-in-class level** | That group's prospects' talent | ±3–5 with tails: **where the talent sits swings more aggressively** (one year loaded at corner and thin at QB, the next the reverse) |

No group is ever empty. **To be checked in testing (Rob).**

### 3. The body first
> **The body (height, weight, arm length, hand size): ruled 2026-12-06 in the Person Bible** (person-bible.md, Part 1 §1 and Part 12); they replace the body text here (arms now link to no rating).

Each position has bell curves for **height, arm length, hand size, weight now and settled weight** (where his body
will end up), weight rolled given height, arm length given height, all with **hard per-position limits** (placeholders):

| Position | Height | Weight | Weight limits |
|---|---|---|---|
| Cornerback | 5'11.5" ± 1.5" | 192 lb + 6 lb per inch over 5'11.5", ± 7 | 175–215 |
| Nose tackle | 6'2.5" ± 1.5" | 320 ± 12 | 295–360 |
| Quarterback | 6'3" ± 1.5" | 222 ± 9 | 200–250 |
| (every position) | in data | in data | in data |

So a 240 lb nose tackle or a 300 lb quarterback can't happen. **The body moves the centre of each physical rating's
bell curve** (cornerback placeholders: +10 lb over the position mean → speed −1.5, acceleration −1, agility and
change of direction −1.5, strength +3, hit power +2; +1 inch height → jumping reach +1.5, change of direction −1,
press +1; +1 inch arms → press +1.5, ball skills +0.5). Each rating's own roll still sits on top, so a heavy corner
is usually a bit slower but can still roll 94 speed.

- **Settled weight** replaces "frame to fill out" and "needs to drop weight": the gap between weight now and settled
  weight moves over his first years (body weight moves with the size column, progression.md §1), and the ratings
  tied to weight move with it.
- **Body links only (Rob):** the only links between ratings are through the body (weight and height against speed
  and agility, and so on). Everything else is rolled independently: no area tilts.
- **Body mismatch (kept for testing, Rob):** a body that fits another position better is generated at that
  position and flagged as a possible convert.

### 4. Talent, room and every rating
Rolls stacked in layers, so a player's highs and lows don't average everyone to the same overall:

| Layer | Rolled once per | Moves | Placeholder spread |
|---|---|---|---|
| Class level | Class | Every prospect | ±1–2 (§2) |
| Position-in-class level | Group, each year | That group | ±3–5 (§2) |
| **Talent** | Prospect | All his ratings together: **his level, not his shape** | ±7, with tails |
| **Room** | Prospect | All his potentials together: good now vs good later | Skewed: 10 % at ≤ 4, median 11, 10 % at ≥ 21; about +2 per year under 22; tails |
| **Each rating** | Rating | That rating, on its **position's bell curve** (centre moved by talent and body) | **±8**, with standout tails: what makes him lopsided |
| **Each rating's room** | Rating | That rating's potential = current + his room × column factor ± noise; **never below current** | Column factor placeholders: speed/movement 0.25, size/strength 0.6, technical 1.2, mental 1.3 |

- **No area tilts (Rob).** Most prospects have a couple of ratings 15+ above their level and a couple 15+ below.
- **Position shape** is each position's bell curves (centres, spreads, body limits) plus its elite share and spread
  (§11): the tuning knobs, odds never caps.
- **Tuning is "tune the bell curves":** too few stars → widen talent; not enough positional swing → widen
  position-in-class; not enough projects → widen room.
- **Older prospects get less physical room**, scaled by the body-maturity table at his draft age (§6), so a
  24-year-old isn't secretly growing like a 20-year-old (principle 1).
- **Hard columns** (size/strength/power, speed/movement) stop at their potentials; **soft columns** (technical,
  mental) can go +3 past (progression.md §2). Generation sets potentials only.
- **Caps:** single ratings can reach **99**. Overall potential for generated players is capped at about **92**
  (progression.md §2); when the talent tail rolls past it, the cap holds and only the soft overshoot can carry him
  higher later. **Kickers and punters have no cap of their own (Rob):** they're rarer at the top because far fewer
  arrive each year.

**Example (Rob approved the shape 2026-11-19; numbers illustrative).** Deep corner year (+3), class +0.5:

| | Corner A | Corner B | Corner C |
|---|---|---|---|
| Body | 6'0", 198 lb, 32¼" arms | 6'2", 207 lb, 33½" arms | 5'9", 179 lb, 30¾" arms |
| Talent / room | +9 / 11 | +1 / 19 (tail) | −8 / 6 |
| Speed · acceleration · agility · change of direction | 91 · 90 · 89 · 87 | 86 · 83 · 76 · **68** | **96** · 93 · 92 · 90 |
| Jumping · strength · hit power | 84 · 61 · 58 | 90 · 66 · 70 | 74 · 48 · 41 |
| Man · zone · press · ball skills · tackling | 76 · 70 · **58** · 79 · 66 | 55 · 63 · 71 · 60 · 69 | 52 · 49 · 38 · 55 · 42 |
| Play recognition · anticipation | 64 · 71 | 52 · 50 | 50 · 47 |
| Overall → potential | ~76 → ~87 | ~65 → ~84 | ~55 → ~61 |
| What the scout says | "Ready now, elite feet and hands, press needs work" | "Long and physical, a press-man project, stiff hips" | "Pure speed, small, a liability in run support" |

### 5. Development: dials, not named curves
Every player gets **his own curve**, built from the position's base (progression.md's base ages: running backs peak
early and fade fast, quarterbacks peak late and last) bent by four dials:

| Dial | What it sets | Placeholder spread |
|---|---|---|
| **Growth timing** | Front-loaded (years 1–2), even, or back-loaded (years 3–5) | 0 (front) to 2 (back), centred on 1, mostly 0.2–1.8; leans later with more room and a younger age |
| **Peak start** | When he reaches his best | Position base ± about 1 year |
| **Peak length** | How long he stays there | Position base ± about 1.5 years |
| **Decline rate** | How fast he falls after | Position base × 0.7 to 1.4 |

- **Each rating column follows the curve its own way:** speed and movement peak and decline first, size and strength
  hold a bit longer, technique and mental keep growing longest and decline last.
- **The weekly step reads the curve:** natural growth toward each rating's potential follows his timing; practice,
  snaps and coaching add the rest (progression.md).
- **Outlier tails on every dial (Rob: outliers are very important).** Two levels: a **wide tail** (placeholder 6 %,
  2.5 × the spread) and an **extreme tail** (0.5 %, 4 ×), rolled per dial, so a player can be extreme on one dial
  and normal on the rest. The dials are independent, so every pairing happens: early peak with a late end (a long
  prime), early and short (a burst), late and long, late and short.
- **Body limits stay hard:** no peak before 21; physical ratings still decline with age (a long prime holds
  technique and mind longer, not speed); the overall cap holds. Outliers stretch timing, not quality.

**Development measures (testing watch items only; named by what they measure, never labels on players, Rob
2026-11-19):**
| Measure | Share of each class |
|---|---|
| Arrives within 6 of his overall potential | ~20 % |
| Room 15+ | ~25 % |
| Room 3 or less | ~5 % |
| Most growth after year 3 | ~10 % |
| Peak ends 2+ years before his position's base | ~10 % |
| Peak ends 2+ years after his position's base | ~10 % |

They overlap. Each target holds across the class **and within each round band**: the check that talent and
development stay unlinked.

**Outlier watch (per 10 seasons, placeholders; flag if none appear):** elite into his mid-30s at a non-QB position
2–4 · elite by 22: 3–5 · bloomer from nowhere (undrafted or late pick → top-10 at his position) 3–6 · early cliff (a
starter finished by 27) 3–5 · a 95+ rating on a player under 75 overall: ~1–2 per class. Records and news pick
outliers up (#6, #13): "oldest player on the all-league team", "biggest jump from his rookie season".

### 6. Background facts, age and juniors
**Facts, not profiles:** draft age, school level (powerhouse to small school), international, position convert,
two-sport athlete, new to the game, junior, college injury. Each nudges a roll: a convert starts with low proficiency
at the new position (55–80, #26) and more technique room; new to the game: lower technique, more room, later timing;
young for his class: more room and later peaks.

**Draft-age spread** (placeholder): 20: 4 % · 21: 26 % · 22: 40 % · 23: 22 % · 24: 6 % · 25+: 2 %. The body-maturity
table (physical natural-growth multiplier 1.0 / 0.9 / 0.75 / 0.55 / 0.4 / 0.3 by those ages) feeds generation and
growth alike. **Age moves runway, not quality:** peak ages are absolute, so an older rookie has fewer years before
his peaks.

**Juniors** (03 R14; 09 5g): 28 % of a class, 20–21 at the draft. Declare chance: `draft.json`'s rank curve (0.95 at
consensus rank ≤ 32 → 0.35 at 250+) ± personality (financial ambition raises it, loyalty and lots of mental room
lower it, up to ±0.15). Your staff's "will he declare?" estimate reads the same factors through the fog.

**A college year** (returning juniors and every prospect in next year's class): at the league-year rollover each
prospect gets one college year of natural growth. **Not a fixed share (Rob):** each prospect's gain is rolled each
year, following his growth timing (placeholder: 0–35 % of each column's room, centred about 15 %, with tails), so
next year's prospect can't be predicted from this year's. Rare events: ~5 % lose 1–3 points in a column (a college
injury, #33). **Next year's class is generated at its draft-day truth and back-dated one college year.** A returning
junior gets a second college year and may change his value, which moves his new class's measured strength.

**International** (origin fact): **3.5 % of a class in 2027, +0.5 points a decade from 2020, capped at 6 %**. Keeps
today's effects (hometown abroad, "International pathway" 60 % of the time, fog start −10, costlier to scout, 03 R8);
leans toward new to the game and two-sport; home-country preference (05 S1) rolled higher on average.

### 7. The person layer
**Personality, mind traits, hidden traits and preferences** are rolled as **independent bell curves on 1–20, with
tails, no link to talent or development** (#27 one person model). **The same generator makes every person** (Rob):
prospects, generated veterans at league start, the set history, staff and later agents, executives, owners and
media, each with its own multipliers (staff skills on 1–20, #13).

### 8. Measuring the class
Once every prospect exists, the class is measured: each prospect's true draft value, the class's level, and each
position group's level, labelled **barren / weak / normal / deep / elite** from where the group landed against
reference classes (class_tiers.cpp already measures per round tier; this adds per group). Nothing is set in advance.
Pundits, the news and your scouts report the labels through the fog. AI boards and trade values react to scarcity
as today. **Round targets become testing watch items:** round-1 arrival 60–79 with a median about 69 and overall
potential median about 84; rounds 2–3 about 62, 4–7 about 56, undrafted about 50 (medians).

### 9. How scouts see him: "what the scout says"
**No headline type.** The visible profile groups (Traits-based · Production-based · Polished · Project, 02 F9) go
with the named profiles. Scouts describe **what they can read from the rolls, through their bands**, in words:

| What | Example lines |
|---|---|
| Room now vs later | "Ready to play now" · "Two or three years away" · "Close to a finished product" |
| Growth timing | "Could click quickly" · "Will need patience" |
| Body | "Body still filling out" · "Needs to drop weight to keep his speed" · "Maxed out physically" |
| Standouts and holes | "Elite feet and hands" · "Stiff hips" · "A liability in run support" |
| Style | "Long and physical" · "Pure speed" · "Sees the game early" |

**Peak length and decline stay hidden** apart from what his age suggests: you find out by owning him.
**Many "what the scout says" lines will be needed at implementation and polish (Rob):** a large line library per
rating, combination and confidence level, worded per #24.

- **One belief:** the scout's estimates per rating and room produce his lines and his potential band, so they never
  contradict each other. A wrong line always has a reason (he misjudged a rating), never a roll on the line itself.
- **Projection difficulty (Rob 2026-11-19):** harder to project: big room, late growth timing, small school,
  international, convert, new to the game, young for class, a serious college injury (#33 §9); easier: little room,
  older, powerhouse program, long starting record. Harder → wider, slower-narrowing potential bands with a higher
  floor while young (#25 §2: about 30 wide for the hardest 21-year-old, about 18 for the easiest), lines wrong a
  little more often (up to ×1.5). Shown only as band width and the meter.
  **Readability roll (Rob 2026-11-19):** the factors move the odds, they don't decide it. Each prospect also rolls
  his own readability (a bell curve with tails; placeholder: about 60 % of his difficulty from the factors, 40 % from
  the roll), so some 23-year-old four-year starters are genuinely hard to read and some raw 20-year-olds read
  cleanly (about 1 in 10 "easy" prospects ends up harder than the average "hard" one, and the reverse). A hard read
  usually carries a visible reason, rolled from what fits him, which scouts can mention: inconsistent tape, limited
  film, played out of position or in an unusual scheme, played through an injury, a coaching change. It only moves
  band width and narrowing speed, never his quality; AI teams face it through their own scouts.
- **Potential bands never give the truth away:** an error floor and a random offset (#25 §3b).
- **Scout leanings (02 P6, Rob):** each scout has 0–2 hidden leanings (for example speed, size, small schools,
  college production, technique). On a prospect a leaning touches, **his band shifts up or down slightly against the
  actual value** (placeholder ±2 overall, ±3 potential). Never shown; learned from his track record on the
  Hindsight screen.
- **No built-in misreads:** the old System-product overrating is gone (Rob: no built-in busts).
- **Hindsight:** after his **fourth pro season**, every team sees what his rolls really were, as words ("late
  bloomer, long prime", "arrived ready, short shelf life") on the Draft profile tab, beside your frozen draft-year
  report. Each scout's lines are scored on the Hindsight screen (09 5g).

### 10. Guardrails
Watch items, not shapes: no group empty; international share 2–7 %; no broken bodies (outside position limits);
overall potential ≤ the cap; every rating 0–99. Retries only fix broken data, never push a class toward a target.

### 11. Position shape (from the position review, 2026-11-19)
Measured on the current build (3 seeds × 20 seasons) against the video game's ratings and real peak lengths:
docs/research/position-tiers.md. **These are odds, never rules (Rob):** a position can still have a great class or
none, and nothing pushes it back toward its target. Real top-100 lists are context only.

Per position: **elite share** (a multiplier on how often its talent rolls land high), **spread** (how far talent
varies within the group) and **class share** (normal volume, before trends). Placeholders, tuned by #20 and #21:

| Group | Target shape (share of 85+ players ÷ roster share) | Elite share | Spread | Class share | Other |
|---|---|---|---|---|---|
| QB | A few stars and a long tail of bad starters (Rob): ×1.2–1.5; 32nd-best about 70 | ×1.2 | **×1.5** | 3 | Best can reach 85+ by year 3–4 |
| RB | High-end quality and a deep pool (Rob): ×1.2–1.5; 32nd-best about 78–80 | ×1.4 | ×1.0 | **3 → 4** | Short prime (position base ages) |
| WR | ×1.2–1.3 | ×1.15 | ×1.0 | 6 | — |
| TE | About ×0.7 | **×0.6** | ×1.0 | 3 | Drop `rookieGapBonus` |
| OL | About ×1.0, steady over 20 seasons | ×0.85 | ×1.0 | 9 | Find the long-save creep first (#20) |
| DL / Edge / LB / S / FB | As now (×0.9–1.0 / ×1.0 / ×0.7 / ×0.8–0.9 / few) | ×1.0 | ×1.0 | as now | Edge's premium is pay (#9) |
| CB | About ×1.0 | ×1.3 | ×1.0 | 6 | — |
| K / P / LS | Rarer at the top through **low volume** (Rob); median about 75, 2–4 at 85+ league-wide | ×1.0 | ×1.0 | 1.5 | **No cap of their own** |

## What you see
- **College board** (09 5g): ratings and bands as today, plus the scout's lines; no profile column.
- **Board header strip:** the pundits' class read by position ("deep receiver class · weak QB year") beside your
  director's read per round tier. Both can be wrong; hindsight shows the truth.
- **Player page:** the scout's lines, each with the scout's name; the Reports tab shows his track record.
- **News:** "Deep class at receiver, pundits say" at the combine; "X returns to school" at the deadline; outlier
  stories later in careers.
- **Draft profile tab** (pros): after year four, the hindsight words beside your frozen draft-year report.

## AI teams
Same classes, same fog, same lines (00 §8). AI drafting keeps value + need + scarcity + GM philosophy (draft.json).
Growth-timing reads and draft age feed AI value through #9 (a win-now GM discounts "years away"; detail in #9).

## Interactions
- **progression.md:** the 24 profiles and 8 curves are replaced by talent, room, per-rating rolls and the four dials
  (position base ages stay). Folded in on approval.
- **#27 / #13:** staff "development profiles" (former player, career assistant…) become background facts that nudge
  the same dials, not named types.
- **#21 draft soak:** proves the watch items in §5, §8 and §11 and the "no built-in busts" rule.
- **#25 exactness:** dials known only in hindsight, as words; rating potentials never.
- **#9 AI valuation:** prices scout lines, timing reads and age.
- **#33 injuries:** college injuries; pro injuries.
- **#24 wording:** the scout line library.
- **Supplemental draft (03 R6), UDFA scramble:** from the same class.
- **Set history and league start:** generated with the same generator, then aged forward.
- **Shareable classes (03 #21, later):** the class file stores body, ratings, potentials and dials.

## Soak checks (#21)
Rookie overall and potential by round band; development measures (§5) overall and per round band; outlier watch; class and
group level spread (modest overall, aggressive by group); position volume trends (drift, reversion, no lock-in);
body limits; draft-age spread; juniors returned; international share; share reaching potential by draft age; scout
leaning effects.

## Build notes
- **Data:** `prospect-types.json` goes; new: per-position bell curves (rating centres and spreads, body curves and
  limits, body-to-rating effects), talent / room / rating spreads with tail settings, column room factors, dial
  spreads and tails, position trend settings, class and group level spreads, college-year spread, the body-maturity
  table (shared with progression), scout leanings. `generator.json draftClass`: the target-overall curve and
  `maxPotential` 97 go; cap 92.
- **Code:** `generator.cpp draft_class` follows §1's order; drop development archetypes, `ageShift` and value
  calibration. `draft.cpp generate_classes` back-dates next year's class one college year. `fog.cpp`: scout lines
  from the scout's per-rating belief; leanings shift bands. `class_tiers.cpp`: add per-group measurement.
- **Player record:** body (height, arms, hands, weight now, settled weight), rating potentials, room, dials, facts.

## Questions for Rob
**Answered 2026-11-19:** bottom-up stacked rolls, no named types or curves, no areas (Rob's flow) · position volume
from slow random self-correcting trends, nothing reads league schemes · class level modest, position-in-class
aggressive, checked in testing · body first with position limits, body-only links · outliers are very important:
fat tails everywhere · round targets as watch items · older prospects get less physical room · college year rolled
per prospect, not a fixed 15 % · hindsight after year four, as words · international 3.5 % +0.5 a decade, cap 6 % ·
overall cap ~92, no separate kicker cap · projection difficulty from the rolls and facts · position shape as odds ·
scout leanings shift bands slightly · person layer rolled independently · one generator for every person · body
mismatch → convert, kept for testing · 02's prospect types and visible profile groups superseded · a readability
roll on top of the projection-difficulty factors · **approved 2026-11-19**.
**Open:** none. Every number is a placeholder for testing and tuning.
