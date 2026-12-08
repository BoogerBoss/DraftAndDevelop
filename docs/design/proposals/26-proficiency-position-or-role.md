# #26 Proficiency per position or per role — proposal

_Status: **approved by Rob 2026-11-19** (per position; off-ball LB merged; CB–FS 55; practice reps by #22's rep plan;
practice and retraining alone cap at 90; per-role snaps from the depth chart until the sim reports them). Group 3 of
the implementation order. Folded into 00 §4, 02 2a, 03 #14, 04 A3 and progression.md §5c. Body updated to the
answers 2026-12-03 (proposal review)._

## What exists today

**The docs disagree.**
- **00 §4 (Rob 2026-11-18):** "1–100 per position (per position or per role is still to decide: design backlog #26)".
  Out of position, the skill ratings (technique, footwork, assignment and pre-snap knowledge) scale **linearly** with
  proficiency; physicals don't. Raised by practice reps, game snaps and learning. Unused positions fall only to a
  similarity floor (LG always ≥ 90 at RG, ≥ 70 at C). Retraining speed comes from the position coach's Technical,
  sliced by the new position's group (04 A4).
- **02 2a "Position proficiency" (2026-11-16):** "a proficiency 1–100 at **every position** (e.g. a left guard: LG 100,
  RG 90, C 70, T 50)". Positions split left / right where it matters (LT / RT, LG / RG, left / right DE); **slot CB
  (nickel) is its own position**.
- **02 2a "Position groups and roles" (same date):** "**Proficiency is per role.**" Each role has its own overall;
  the headline overall is the best role. Rob reopened this on 2026-11-18 (the note in the same paragraph).
- **04 Pass 2, 03 Pass 2:** "position proficiency per role (schemes choose which roles they use)". **04 A3:**
  players out of their usual role play at their **role grade** for that slot (variants have real costs).
- **03 #14:** positional fit = "a fit level at every related position — e.g. a defensive lineman rated for DT, NT, DE
  and EDGE". Detail TBD.
- **progression.md §5c:** "snaps train the ratings his role uses, weighted like his role's overall"; open point 3
  says #26 changes what "his role" means.
- **02 2a role table** lists DL roles as NT, DT, DE; the data has NT, DT, **LDE, RDE** (matches 02 2a's left / right
  DE split). A doc tidy, not a decision.

**The code is per role** (management, E:\football\mgmt):
- `Player::proficiency` is a map **role → 1–100** (player.h). Roles come from `data/players/positions.json`: about
  40 graded roles, e.g. RB: HB, Third-down back, Goal-line back; WR: Boundary, Slot, Gadget; LB: MIKE, WILL, SAM,
  Sub linebacker; S: Single high, Two high, Box, Big nickel; plus extra roles (Returner, Gunner, Holder, Kickoff
  specialist).
- Floors are role pairs (e.g. LG–RG 90, NT–DT 85, Outside–Nickel 60, HB–Third-down back 70, Single high–Two high 80);
  any other pair in the same group is 30 (`sameGroupFloor`). **No cross-group floors** (an RDE has no floor at Edge).
- `role_overall` scales every technical rating plus `pre_snap`, `scheme_discipline` and `play_recognition` by
  proficiency in that role (ratings.json `proficiencyScaled`).
- Growth (`development.cpp`, once a year): his best role gains `8 × max(snap share, 0.25) × (0.5 + learning/100)`;
  other roles of his group lose 2 a season down to their floor. Practice retraining (`practice.cpp`) adds about 3 a
  week to one chosen role, × individual-training quality × learning × Scheme guru. The AI picks a retraining role only
  inside the player's group.
- The sim hand-off (sim-integration-notes §2) says "proficiency per role 1–100".

## Principles
1. **Proficiency answers one question: does he know the spot?** Stance, alignment, footwork habits, assignments,
   the calls made there. **Role weights answer a different one: does his skill set suit the job?** Keep the two
   apart so nothing is counted twice.
2. **Use football's own words.** A coach says "we're moving him from guard to centre", never "from Third-down back
   to HB". What the screen shows should read the same way.
3. **Speed is speed** (00 §4): physicals never scale.
4. **Roles stay free to multiply.** Schemes, package variants and user presets (04 A3) will add roles over time
   (research suggests vise, personal protector, core coverer). A new role must not need a new number on every player.
5. Hidden numbers stay hidden; your staff's belief is what you see (02 F1–F12).

## The choice, with examples

| | **Per position** (recommended) | **Per role** (today's code) |
|---|---|---|
| What is stored | ~26 positions per player | ~40 roles per player, growing as roles are added |
| A role's grade | Role weights × ratings, skill ratings × proficiency **at the role's position** | Role weights × ratings, skill ratings × proficiency **in that role** |
| Floors | ~30 position pairs, cross-group allowed | One per role pair; grows with the square of the role count |
| What you read | "C 72", "Nickel 60" | "Third-down back 70", "Sub linebacker 55" |
| Snaps in a role train | The role's position | That role only |

**Where both models agree** (the line falls between positions either way):
- **3-technique vs nose tackle.** The nose plays head-up or shaded on the centre, two-gaps and anchors against double
  teams; the 3-tech shades the guard's outside shoulder, wins with get-off and penetrates one gap. Different hands,
  different reads: **two positions** (NT and DT), floor 85 as in the data. A 3-tech forced to nose at 85 plays his
  technique ratings at 85 %, **and** his NT grade is lower because NT weights anchor and double teams heavily. Both
  costs are real: one is the unfamiliar job, the other is the wrong body.
- **Slot vs outside corner.** The nickel plays in space against a two-way go, fits the run, blitzes and handles
  quick game; the outside corner uses the sideline and presses. 02 2a already makes the nickel its own position.
  An outside corner moved inside at 60 plays coverage footwork, man and zone at 60 % until he learns it.
- **LT vs RT.** Mirror stance and kick-slide on the other side; the left side usually faces the best rusher. Two
  positions, floor 85.

**Where they differ** (roles that are the same position):
- **HB vs third-down back.** Same spot, same protection rules, same reads. Per role, a starting HB with 70 in the
  Third-down back role plays his catching, routes and pass protection at 70 % on third downs, **although he runs the
  same position**. The Third-down back weights already reward catching and pass protection, so the penalty is
  counted twice. Per position he is a 100 RB; whether he is a good third-down back comes from his ratings alone.
- **Single-high vs two-high safety.** Both are deep safeties reading the same quarterback; the data already sets the
  floor at 80. Per role the gap is noise; per position both are FS.
- **Edge vs rush specialist; K vs kickoff specialist; Boundary vs Gadget.** The same: a narrower job inside one
  position, which weights express on their own.
- **Growth splits.** Per role, a back who plays half his snaps on third down grows two numbers at half speed. Per
  position every snap teaches him the RB position.

**What per position gives up:** a real difference inside one position is lost unless it gets its own position. The
fix is to draw positions where technique and assignments really change (below): the 3-4 stand-up OLB is separate
from Edge because he drops into coverage. The MIKE stays inside off-ball LB: his calls and reads are in his role's
weights (more mental), which is enough (Rob 2026-11-19).

**Recommendation: per position.** It matches Rob's 2026-11-18 wording in 00 §4 and 02 2a's examples, removes the
double count, reads as football, and lets roles multiply freely. Role grades, role overalls and the "best role"
headline all stay (02 2a, 09 6a); only proficiency moves from role to position.

## The design

### 1. Positions and the roles inside them
Every role belongs to exactly one position. A role's grade reads the proficiency of its position.

| Position | Coach duty (04 A4) | Roles (today's data) |
|---|---|---|
| QB | QB | QB |
| RB | RB | HB, Third-down back, Goal-line back |
| FB | RB (FB falls under RB, 00 §7) | Fullback |
| WR (outside) | WR | Boundary |
| Slot WR | WR | Slot, Gadget |
| TE | TE | Inline, Flex |
| LT · LG · C · RG · RT | OL | one role each |
| NT | DL | NT |
| DT (3-technique) | DL | DT |
| LDE · RDE | DL | one role each |
| Edge | Edge | Edge, Rush specialist |
| Stand-up OLB (3-4) | Edge | OLB |
| **Off-ball LB** | LB | MIKE, WILL, SAM, Sub linebacker |
| CB (outside) | DB | Outside |
| Nickel (slot CB) | DB | Nickel |
| FS | DB | Single high, Two high |
| SS | DB | Box, Big nickel |
| K · P · LS | Special teams | K and Kickoff specialist · P · LS |

**25 positions** (Rob 2026-11-19: MIKE and the 4-3 outside linebackers are one position, **off-ball LB**; the
MIKE's extra mental demands live in his role's weights, not a separate position). Special-teams jobs (Returner, Gunner, Holder) have **no proficiency**: everyone plays special teams,
and the skill lives in its own ratings (returns, tackling, release, catching). Their role grades read ratings
unscaled.

### 2. Floors (data, all placeholders)
Unused positions fall only to their floor (00 §4). Pairs work both ways.

| Pair | Floor | | Pair | Floor |
|---|---|---|---|---|
| LG–RG | 90 | | NT–DT | 85 |
| LT–RT | 85 | | LDE–RDE | 85 |
| LG–C, RG–C | 70 | | DT–LDE / DT–RDE | 60 / 55 |
| RT–RG / LT–LG | 65 / 60 | | NT–LDE / NT–RDE | 45 / 40 |
| LT–RG / RT–LG | 50 / 55 | | Edge–Stand-up OLB | 60 |
| LT–C / RT–C | 40 | | — | |
| WR–Slot WR | 60 | | CB–Nickel | 60 |
| K–P | 30 | | FS–SS | 60 |
| **New, cross-group:** RDE–Edge | 70 | | LDE–Edge | 60 |
| Stand-up OLB–Off-ball LB | 60 | | Nickel–SS | 55 |
| CB–FS | 55 | | TE–FB | 50 |

Other pairs in the same group: 30 (as today). Other cross-group pairs: no floor. Cross-group floors are what 03 #14
asks for: "a defensive lineman rated for DT, NT, DE and EDGE".

### 3. Out-of-position scaling (unchanged rule, new key)
At proficiency P, the scaled ratings (every technical rating plus pre-snap, scheme discipline and play recognition;
ratings.json `proficiencyScaled`) play at **P %** (linear, 00 §4). The sim applies it by the **position of the slot he
lines up in**. Order with the other modifiers: true rating → × position proficiency → scheme knowledge (#3) → rust
(04 T2) → morale (05 L2).

### 4. How proficiency changes (weekly, with progression.md)
Runs in progression's weekly step. All numbers are placeholders to tune.
- **Game snaps:** each snap trains the **position of the role he filled**. A full-time starter below 100 gains about
  **+1 a week**, scaled by his snap share at that position.
- **Practice reps:** practice trains the position he is listed at on the depth chart (and second-team reps at a
  backup position): about **+0.3 a week**, × his **practice value under the week's rep plan** (#22 §4: half drills at
  his position, everyone full; half team snaps by practice group). Game prep: starter ×1.00 (≈ +0.30), second team
  ×0.64 (≈ +0.19), scout team ×0.57 (≈ +0.17; scout-look snaps add nothing to his own position). × participation
  (Limited half, DNP none) × fatigue (#22 §5).
- **Practice alone tops out at 90** (Rob 2026-11-19, placeholder): a listed backup learns the position in practice,
  but **only game snaps carry him past 90**: he has to play it to fully learn it. Retraining (below) is practice too,
  so it also stops at 90 until he plays there (Rob 2026-11-19).
- **Retraining** (individual training at a new position, 04 #7, 00 §10): about **+2 a week** at the new position
  while it is his focus.
- **Multipliers:** learning ×0.8–1.2 (progression §5e: "also scheme knowledge and position proficiency speed");
  retraining quality from the new position's group-sliced **Technical** (04 A4) ×0.7–1.3; Scheme guru is **not**
  applied here for now (#3 question 6, TBD with #35's traits review).
- **Room:** half speed above 90.
- **Unused positions:** about −2 a season, never below the floor (as the code does today).
- **Example:** a LG (C 70) retrained at centre for six weeks of camp reaches about 82; practice can take him to 90;
  starting at centre he is about 95 by mid-season and 100 by the end of it. The backup centre who never plays there
  stays at 90 at most.

### 5. What progression.md §5c reads ("his role")
- **Rating growth from games:** each snap trains the ratings of **the role he filled on that snap**, weighted like
  that role's overall. Roles stay the finer unit for growth; this needs **snaps per role** from the sim (each package
  slot names a role, 04 A3), not one snap total.
- **Proficiency growth from games:** the same snaps train **that role's position**.
- **Snaps per role, until the sim reports them** (approved 2026-11-19): management splits a player's snaps by where
  the depth chart lists him in each package × how often that package was used (third-down back in dime, dime on
  20 % of snaps → about 20 % of his snaps count as third-down back). Later the sim reports snaps per role from each
  package slot (04 A3); a queued note for the sim session, not urgent.
- **Grades already price in out-of-position play:** his true ratings grow as normal, but he plays with scaled
  ratings, so his grades are lower and the grade factor (progression §5f) slows his growth. No extra rule.
- **Special-teams snaps** train their own ratings (progression §5c); no proficiency.

### 6. What positional fit (03 #14) becomes
- **Fit at a position** = his best role grade among that position's roles **that your schemes use** (04 A1: "a scheme
  decides which positions it uses"); if none are used, his best role grade at that position.
- Role grade = role weights over ratings, skill ratings × proficiency at the position. So fit has two visible causes:
  "knows the spot" (proficiency) and "suits the job" (ratings). The Why? panel shows both.
- Depth-chart AI, valuation (`scheme_fit` in code already takes the best grade at a used role) and the sim all read
  role grades; nothing else changes.

## What you see
- **Player header:** position, best role, overall for that role (unchanged, 02 2a, 09 6a).
- **Profile → role fit** (09 6a): a short list of positions he can play, each with **proficiency as a number** (a
  skill scale, 09 6g) with the confidence meter, and his best role grade there: "C · proficiency 72 ▮▮▮ · 74 as
  Centre". Fogged like other ratings (02 2a). Other teams' players: #36 shows everyone not on your team as letters
  and unlocks proficiency at his main position from 50 % scouted, other positions from 75 %. _Open: whether others'
  proficiency shows as a letter or a number band (#36 doesn't say)._
- **Depth chart:** a player in a slot outside his main position shows the proficiency beside his name, e.g.
  "Okafor (C 72)".
- **Development tab:** retraining shows the current number and an estimate from the position coach: "C 72 → about
  90 by week 6".
- **Why? on a role grade:** "Third-down back 71: ratings 71, RB proficiency 100".

## AI teams
- Same rules. Depth-chart AI fills slots by role grade (unchanged).
- Retraining picks (today `practice.cpp`, same-group roles only) move to **positions**, including cross-group pairs
  with a floor of 60 or more (an RDE trying Edge, a nickel trying SS). Delegation never retrains a starter away from
  a position he is needed at (09 6g).

## Interactions
- **progression.md §5c** (above): role for rating growth, position for proficiency growth; closes its open point 3.
- **#3 scheme knowledge:** a separate layer. Position = knows the spot; scheme = knows the system. A new player at a
  new position in a new scheme pays both, by design. Both lower the mental ratings; the soak checks the combined
  drop (below).
- **04 A3 packages and variants:** a variant slot asks for a role; the player plays at his role grade there, which
  now reads his position proficiency.
- **#2 draft classes:** the Position convert profile (progression §3) arrives Low at his **new position**; the
  generator's `profMin–profMax` moves to positions.
- **#22 practice types:** which practice types give position reps.
- **#9 AI valuation:** values role grades, never the listed position (genre review H8).

## Soak checks
- Share of starting snaps played below 90 proficiency (target: small, under ~5 %).
- Position changes per team-season and how many reach 90+ within a season.
- Combined mental-rating drop for a player new to both the position and the scheme (no one should play at less than
  about 60 % of his true mental ratings).
- 90+ players per position stays in its target range (progression §12).

## Build notes
- **Data:** `positions.json` gains a `positions` list (id, group / coach duty, roles); each role names its position;
  floors re-keyed to positions, with cross-group pairs. Special-teams extra roles marked "no proficiency".
- **Code:** `Player::proficiency` keyed by position; `role_overall` looks up the role's position; development and
  retraining move to positions and into the weekly step; per-role snap counts from the sim (or the placeholder
  `snap_shares`) feed both rating and proficiency growth.
- **Migration:** each position takes the **highest** of its roles' current values.
- **Docs to tidy on approval:** 00 §4 (drop "still to decide"), 02 2a (role paragraph and DL role names), 03 #14,
  04 Pass 2 / A3 wording, sim-integration-notes §2 ("per role" → per position).

## Questions for Rob (answered 2026-11-19)
1. **Per position**, roles nested inside with their own grades and weights: **yes.**
2. Position list: **25**, with **MIKE, WILL, SAM and Sub linebacker as one position, off-ball LB** (the MIKE's mental
   demands live in his role's weights); NT and DT separate; single-high / two-high as FS; the 3-4 stand-up OLB separate
   from Edge.
3. Cross-group floors: **yes**, with **CB–FS 55**.
4. Returner, gunner, holder without proficiency: **yes** (their own ratings carry it).
5. Rates as placeholders: **yes.**
6. Game-day order: **yes** (agreed earlier).
7. Practice proficiency by #22's rep-plan practice value: **yes**, and **practice alone caps at 90**; only game snaps
   take a position past 90.
