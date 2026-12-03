# #4 Tendencies that coaching can shift — proposal

_Status: **superseded 2026-12-03 by `04-tendencies-review.md`** (most of this draft was decided by #74, #95, #133 and #137). Was: **deferred by Rob 2026-11-19.** Tendencies need a full evaluation first: more tendencies for players, and
tendencies introduced for coaches (#27 one person model). This proposal is the starting point when it returns. Not
current._

## What exists today
- **Player tendencies (02 2a, P2; 00 §3):** 15 playstyle sliders, not quality: ball hawk, aggression, throws deep,
  scramble, throw away, willingness, hit or wrap, seeks contact, reach for it, fair catch, shoots gaps, goes over the
  middle, patience, bounce, goes for sack. Read by the on-field AI; **fogged and revealed by tape like personality**;
  shown only in scout notes, never as numbers (02 F6). Separate from personality (02 #17). Aggression raises
  variance, not quality (02 2a).
- **Archetypes** (02 2a) are derived from ratings **and tendencies**, so a tendency change can change the label.
- **Team tendencies (04 P7; 00 §11)** are a different thing: opponents read what your **play-calling** does (repeat a
  plan or call one play ~80 % of the time and you get read; Innovator slows it). This proposal is about **player**
  tendencies; it touches P7 only through the game plan.
- **Game plan (04 #3):** coordinators write it, you set the focus (run / pass balance, featured players, blitz rate,
  coverage tendencies); it drives substitutions and play suggestions.
- **Research:** the FM26 review lists "trainable tendencies" as a small hole (fm26-systems-review #34, recommendation
  13: "individual work and the position coach can nudge a tendency … slow, and limited by coachability").
- **Code** (E:\football\mgmt): tendencies 0–99, generated around 50 with links to ratings (`generator.json`
  `tendencyLinks`, e.g. scramble follows speed, ball hawk follows interceptions); fog writes a scout note only at the
  extremes (`tendencyNoteThreshold` 20). **Nothing changes a tendency after generation.**

**Missing:** whether tendencies can change at all, which ones, how fast, through what, and how you see it.

## Principles
1. **A tendency is a habit, not a skill.** Coaching can build or break habits; it cannot make a timid player brave.
2. **Hidden numbers stay hidden** (02 F6): tendencies show as words, never numbers.
3. **No chores.** Your scheme and coaches set sensible defaults; you change a player only when you want to.
4. **Personality sets the limits; events never change personality** (02 #19). Tendency coaching is not personality
   change.
5. **Old habits come back under pressure.** Coaching holds best when the game is calm.
6. Same rules for AI teams.

## The design

### 1. Nature, current value and target
Each tendency has three numbers (0–99, hidden):
- **Nature** — where he is with no coaching (today's generated value).
- **Current** — what the sim reads (starts at nature).
- **Target** — where his coaches are pushing him (none = nature).

Current moves toward the target each week, **only inside his coachable range**: nature ± the tendency's width ×
his coachability factor. Without a target, current drifts back toward nature.

### 2. Which tendencies are coachable

| Tendency | Class | Width (placeholder) | Habit type (teaching rating used) | Scheme default target? |
|---|---|---|---|---|
| Throw away | Coachable | ±25 | Decision (Mental) | — |
| Fair catch | Coachable | ±30 | Decision (Mental) | — |
| Reach for it | Coachable | ±25 | Technique (Technical) | — |
| Hit or wrap | Coachable | ±20 | Technique (Technical) | — |
| Goes for sack | Coachable | ±20 | Decision (Mental) | Yes (rush-lane discipline) |
| Shoots gaps | Coachable | ±25 | Decision (Mental) | Yes (one-gap fronts up, two-gap down) |
| Patience | Coachable | ±20 | Decision (Mental) | Yes (wide zone up, power down) |
| Throws deep | Partly | ±15 | Decision (Mental) | Yes (Air Raid up, West Coast down) |
| Scramble | Partly | ±15 | Decision (Mental) | Yes (Spread option up) |
| Ball hawk | Partly | ±15 | Decision (Mental) | Yes (two-high match up a little) |
| Bounce | Partly | ±15 | Decision (Mental) | Yes (wide zone down: one cut) |
| Seeks contact | Partly | ±10 | Technique (Technical) | — |
| Aggression | Personality-driven | ±8 | Decision (Mental) | — |
| Willingness | Personality-driven | ±5 | — | — |
| Goes over the middle | Personality-driven | ±5 | — | — |

- **Coachability factor** on the width: coachability 1 → ×0.5, 10 → ×1.0, 20 → ×1.25 (#27 trait).
- **Personality-driven** tendencies are courage and temperament: they barely move by coaching. (At generation they
  should also lean on personality, e.g. willingness on competitiveness; build note.)

### 3. How fast (weekly, with progression.md's step)
**Weekly move toward target = 1.0 point × teaching × coachability × age × focus × participation** (placeholders):

| Input | Range |
|---|---|
| Teaching | ×0.6–1.4 from his group's effective Mental or Technical (by habit type), group-sliced, stretched and shared as 04 A4 |
| Coachability | ×0.6 (1) … ×1.0 (10) … ×1.3 (20) |
| Age | ≤ 25 ×1.25 · 26–30 ×1.0 · 31+ ×0.6 (young players change fast, as personality, 02 2b) |
| Focus | ×2 when individual training is set on this tendency (04 #7: it uses his individual focus) |
| Participation | 0 when he isn't practising; offseason weeks count at the offseason programme's attendance |
| Ego | Above 14, ×0.7 while the target pulls him **away** from his nature |

- **Season cap:** at most **20 points** a season from where he started it (as personality has a per-season cap).
- **Drift back without a target:** 0.5 a week toward nature.
- **Habits stick:** if current has been held 8+ points from nature for **two full seasons**, nature moves 4 points a
  season toward current. A coached habit becomes who he is, slowly.
- **Example:** a 24-year-old QB at Throw away 25 ("holds it, takes sacks"), coachability 12, average QB coaching,
  target 50: about 1.3 a week → 45 by the end of his first season (season cap), 50 early in the next; with
  individual focus he hits the season cap by mid-season.

### 4. Who sets the target
- **Defaults (no clicks):** the side's scheme sets default targets for scheme-tied tendencies (table §2, data per
  scheme and position); the position coach adds **fixes** for clear mismatches with the player's ratings (high Reach
  for it with poor ball security → cover up; high Throws deep with a weak arm → check down). Delegation never sets a
  target against the scheme or his ratings (09 6g).
- **You:** on the player's Development tab, pick a target from the 5-step word scale for any tendency, or "leave him
  as he is". Your choice overrides the defaults until you clear it.

### 5. The game plan: one-game instructions
The weekly game plan (04 #3) can carry **instructions** that shift tendencies **for that game only**:

| Instruction | Shifts |
|---|---|
| Protect the ball | Reach for it ↓, Seeks contact ↓ |
| Take what they give | Throws deep ↓, Throw away ↑ |
| Stay in your lanes (vs a mobile QB) | Goes for sack ↓, Shoots gaps ↓ |
| Wrap up | Hit or wrap ↓ (toward wrap) |
| Play the ball | Ball hawk ↑ |
| Get downhill | Patience ↓, Bounce ↓ |
| Fair catch in the wind | Fair catch ↑ |

- Size: up to **half his coachable width**, × compliance (scheme discipline rating 50 → ×0.5, 90 → ×1.0).
- Players who are **Checked out** ignore instructions (freelancing, 05 L2).
- Side-wide or per player; the coordinator suggests them per opponent (vs a ball-hawking secondary: "Take what they
  give"). They don't change current values or targets.
- Instructions are part of what you show: they feed the predictability that opponents read (04 P7).

### 6. Under pressure
In high-leverage snaps (the sim's clutch moments: late and close, playoffs), the sim reads current pulled back
toward nature by **(1 − clutch ÷ 20) × 50 %**. A clutch-20 player keeps his coaching; a clutch-1 player
reverts halfway. Placeholder; ratings and tendencies only, no scripted outcomes.

### 7. Opponents' view
Opponents learn your players' tendencies from tape (fogged, 02 F6). Their belief **lags**: it is built from his past
games, so a habit you coach out keeps showing in their reports for a few weeks. Cheap to build (the fog layer
already exists) and it makes coaching a habit change worth something tactically.

## What you see
- **Your players** (Profile, under ratings): each tendency as a **5-step word on its own two ends**: "Strongly holds
  it · Leans holds it · Balanced · Leans throws it away · Strongly throws it away", with the confidence meter. Words,
  never numbers (02 F6; 09 6g). Your coaches watch him daily, so the meter fills fast.
- **Others' players:** scout notes as today ("leans gunslinger"), sometimes wrong.
- **Development tab → Tendency coaching:** each coachable tendency's word, its target (default or yours, marked),
  the coach's estimate ("about 8 weeks"), and the reachable range in words ("can get to Leans throws it away").
  Personality-driven ones show "set by who he is".
- **Game plan → Instructions:** a short list with on/off per side and a compliance word per player.
- **Weekly practice report / Monday recap:** only when something changed: "Okafor now leans wrap-up (DB coaching)";
  a reached target leaves the to-do quietly.
- **Archetype** updates when tendencies move (02 2a), e.g. Gunslinger → Field general.

## AI teams
Same rules. AI coaches use the scheme defaults and the mismatch fixes; AI coordinators set game-plan instructions per
opponent with the same suggestion logic. Their quality follows the same teaching ratings.

## Interactions
- **progression.md:** runs in the same weekly step; uses the individual-training slot (§5b); no XP, nothing to spend.
- **#27 traits:** coachability (width and speed), ego (resistance), clutch (pressure), personality-driven
  tendencies at generation.
- **#3 scheme knowledge:** schemes carry default targets; scheme discipline sets instruction compliance.
- **#26 position proficiency:** a moved player gets his new position's defaults (a corner moved to safety: Ball hawk
  target from the coverage family).
- **05 mood:** a high-ego player (15+) coached 15+ points from his nature gets a small, fading mood reason ("they're
  changing my game"); events change mood, never personality.
- **04 P7:** instructions count toward team predictability.
- **#8 mentoring (later):** a mentor could add a small pull toward his own tendencies; out of scope here.

## Soak checks
- League distribution of each tendency stays stable over 20 seasons (no drift to one end).
- Average current-minus-nature per season; share of players with a non-default target (AI teams).
- Fumbles, sacks taken and big-hit penalties respond to the related tendencies in the expected direction.

## Build notes
- **Data:** `ratings.json` tendencies gain class, width, habit type; `schemes.json` gains default targets per scheme and
  position; a game-plan instruction list with its shifts; rates and caps.
- **Code:** `Player` gains `tendencyNature` (today's values move there) and per-player targets (in the player file);
  the weekly step moves current; `GamePlan` gains instructions; the sim adapter passes the game's effective tendency
  (current + instruction) and the clutch pull-back.
- **Fog:** your own players' tendencies shown as 5-step words; opponents' beliefs built from past games.

## Questions for Rob
1. **The coachable / partly / personality-driven split and widths (table §2)?** Recommended: **approve as
   placeholders**.
2. **Coached habits slowly become his nature after two seasons?** Recommended: **yes**.
3. **Under pressure, low-clutch players revert part-way?** Recommended: **yes**, small.
4. **Your own players' tendencies shown as 5-step words (others stay scout notes)?** Recommended: **yes**; still no
   numbers.
5. **Schemes set default targets, so you only act when you want to?** Recommended: **yes**.
6. **One-game instructions in the game plan, up to half the coachable width?** Recommended: **yes**.
7. **A small mood reason for high-ego players coached far from their nature?** Recommended: **yes**.
8. **Consistency:** tendency words ("Strongly holds it · Leans holds it · Balanced · …") vs #24's two-ended ladder
   ("Very A · A · Balanced · B · Very B"). _Recommend: one ladder F with two phrasings by grammar: behaviour scales
   (tendencies) use Strongly / Leans, adjective scales (owner personality, GM philosophy) use Very / plain; same five
   positions and middle word. #24 updated._
