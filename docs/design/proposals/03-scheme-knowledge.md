# #3 Scheme knowledge for players — proposal

_Status: **approved by Rob 2026-11-19** (all recommended yeses; Q5 with a disadvantage; Q6 TBD in backlog #35;
slower growth targets to 20). Group 3 of the implementation order. Folded into 00 §4. Note 2026-12-03: the "TBD in
#35" item is the §6 unnamed prospect trait (13 on arrival); question 6 below is Scheme guru, which §4 uses (×1.2).
_Q6 stays **TBD with #35** (Rob 2026-12-03: genuinely undecided, settled in the traits review); Scheme guru's ×1.2 in §4 is a placeholder until then. #35 is parked, so the §6 trait has no owner yet either._ body
updated to the answers 2026-12-03 (proposal review)._

## What exists today

**Approved rules (04 A2, Rob 2026-11-17; summarised in 00 §4 and §11):**
- Every player and coach has a proficiency **1–20 in every scheme**, shown as a word: **Unfamiliar 1–4 · Learning
  5–8 · Competent 9–12 · Proficient 13–16 · Expert 17–20**. **Your own staff show the number; other teams' and
  free-agent coaches show the word** (Rob 2026-11-18; one wording standard is #24 — 09 6g says "Novice → Expert").
- Grows with time in the system, coaching and learning; fades without use. **Players gain and lose about 1.5×
  faster than coaches.**
- **Loss:** grace year; about −1 a season above 12, −0.5 below; floor about half the peak; related schemes fade
  slower; 8+ years halve the fade; personality / learning shift the rate a little; relearning at about 2× until the
  old peak. Example: West Coast 17 → 10 years elsewhere → about 11, floor 8.5 → back to 17 in about 3 seasons.
- **Caps:** a player can't grow past the higher of his head coach's and that side's coordinator's proficiency (a
  player already above it keeps it and doesn't fade while the team runs it); a coach can't pass his side knowledge
  rating (02 P9).
- **Related schemes share part of it** (a similarity table in data). **Defensive schemes include their coverage; no
  separate coverage proficiency.** Examples of families: single-high Cover 3, Tampa 2, two-high match / quarters,
  3-4 two-gap, pressure-heavy, multiple.
- **Only play-callers implement**; how well the scheme is run follows the play-caller's proficiency.
- **Team proficiency** = snap-weighted proficiency of the players who play, plus the staff's teaching.
- **Learning period:** a new scheme makes the team less efficient for a while (execution errors, slower reads,
  busts), sized by the gap to full mastery; shortened by continuity, a staff sharing the philosophy and players who
  know the system. **The offseason programme and camp do most of the learning.** On-field effect = a sim hook.
- **Game plans** (00 §11): big late changes carry an **install penalty**. Weekly install feeds "fewer busts on the
  plan's calls" (sim-integration-notes §3.3, §3.7).
- **progression.md §5d:** the weekly practice grade reads **scheme understanding** (his proficiency in the scheme
  being run). §5e: learning ×0.8–1.2 also sets scheme-knowledge speed.
- **04 A4:** group-sliced **Mental** drives scheme familiarity speed. **04 T1 Scheme guru:** "faster proficiency in
  his roles" (ambiguous: scheme or position).
- **09:** a **Scheme proficiency** tab under Game plan (Layout; Seg 1 Team); "scheme familiarity" on the player's
  Development tab (6a); hiring shows "proficiency in your current schemes" and "learning period about half a season"
  (5h).

**Code today** (E:\football\mgmt): **no scheme proficiency** for anyone. Teams run an offence, a defensive front and a
**separate coverage** (`schemes.json`: 5 offences, 3 fronts — 4-3, 3-4, Nickel base — and 4 coverages), set from the
coordinators. Weekly install is a placeholder (`install_edge`, ±0.6 strength points from practice). Scheme guru
multiplies **position retraining** (`practice.cpp`). No preferred schemes per coach.

## Principles
1. **Knowing the system is mental, not physical.** It changes how fast and how correctly a player processes, never
   how fast he runs.
2. **Per player on the field, summarised for the team.** The sim reads each player's knowledge; team proficiency
   and the learning period are what you see, not a second modifier (no double count).
3. **Ratings and real errors only.** Like rust (04 T2), the effect is lower mental ratings plus a higher chance of a
   real assignment error that the sim plays out. No scripted outcomes.
4. **The offseason is where systems are installed** (04 A2). In-season learning continues but is slower.
5. **No chores.** Defaults come from the staff; the screen shows the cost before you change a play-caller.

## The design

### 1. The scheme list
- **Offence (5, as data today):** West Coast · Air Raid · Spread option · Power run · Wide zone.
- **Defence (6 families, per 04 A2):** Single-high (Cover 3) · Tampa 2 · Two-high match (quarters) · 3-4 two-gap ·
  Pressure · Multiple. Each family sets a **front base and a coverage base**; today's fronts and coverages stay in
  data as the parts a family is built from and as game-plan dials. Proficiency is held **per family** (04 A2: no
  separate coverage proficiency).
- **Special teams:** no scheme proficiency.

### 2. Related schemes (similarity, data, placeholders)
A player's **effective** proficiency in a scheme = the higher of his own number and (similarity × his number in
each related scheme). Growth goes to the scheme being run; the related ones only borrow.

| Offence | West Coast | Air Raid | Spread option | Power run | Wide zone |
|---|---|---|---|---|---|
| West Coast | — | 0.5 | 0.4 | 0.3 | 0.6 |
| Air Raid | | — | 0.6 | 0.1 | 0.2 |
| Spread option | | | — | 0.3 | 0.4 |
| Power run | | | | — | 0.5 |

| Defence | Cover 3 | Tampa 2 | Two-high match | 3-4 two-gap | Pressure | Multiple |
|---|---|---|---|---|---|---|
| Cover 3 | — | 0.5 | 0.4 | 0.4 | 0.6 | 0.5 |
| Tampa 2 | | — | 0.6 | 0.3 | 0.3 | 0.5 |
| Two-high match | | | — | 0.4 | 0.4 | 0.6 |
| 3-4 two-gap | | | | — | 0.5 | 0.5 |
| Pressure | | | | | — | 0.5 |

Example: Proficient 15 in Wide zone → West Coast effective 9 (Competent) on day one.

### 3. What knowing a scheme does on the field (sim hooks)
Each player reads the scheme his side runs (offence or defence). Two effects, both scaled smoothly by effective
proficiency P (placeholders):

| Word | P | Mental processing ratings (pre-snap, play recognition, anticipation, scheme discipline) | Assignment-error chance |
|---|---|---|---|
| Unfamiliar | 1–4 | −12 to −10 | ×3.0–2.5 |
| Learning | 5–8 | −9 to −6 | ×2.35–1.9 |
| Competent | 9–12 | −5 to −2 | ×1.75–1.3 |
| Proficient | 13–16 | −1 to 0 | ×1.15–1.0 |
| Expert | 17–20 | +0.5 to +2 | ×0.95–0.8 |

Formula: rating offset = P − 14 below 14 (at most −12), 0 from 14 to 16, (P − 16) ÷ 2 above 16; error chance
× (1 + 0.15 × (14 − P)) below 14, × 1 from 14 to 16, × (1 − 0.05 × (P − 16)) above 16.
- **Slower reads come from the lower ratings** (the sim already times reactions from play recognition and
  anticipation), so no separate delay is needed.
- **Assignment errors (busts):** wrong gap, wrong route depth, a missed protection pick-up, a blown coverage
  rotation. The sim's base chance comes from **concentration** (sim-integration-notes §2); scheme knowledge
  multiplies it, and the week's install (sim-integration-notes §3.3) multiplies it again on the plan's calls.
- **Pre-snap checks:** QBs, centres and MIKE / safeties making calls get fewer check options below Competent
  (e.g. Learning: protection slides only; Competent: + run / pass checks; Proficient: the full menu). Placeholder.
- **Order with the other modifiers** (Q10): true rating → × position proficiency (#26) → scheme offset → rust (#32)
  → morale (05 L2) → consistency (#31) → in-game energy (#32).
- **Staff on game day:** the play-caller's scheme proficiency scales his **play-calling** and the game-plan holder's
  **game-plan** rating for that scheme: × (0.7 + 0.3 × P ÷ 17), **rising all the way to 20** (Rob 2026-11-19): 20 ×1.05, 19 ×1.04, 18 ×1.02, Expert 17 1.0,
  Proficient 14 0.95, Competent
  10 0.88, Learning 6 0.81. Applied per coach after group slider → stretch (→ mood, #13), then averaged across the game-plan sharers
  (consistency review; was "after 04 A4's order"). Coaches still
  never change a player's ratings on game day (sim-integration-notes §3.7).

### 4. How fast it grows (weekly, with progression.md)
Runs in progression's weekly step for every player and coach.

**Weekly gain = base × activity × learning × teaching × coachability × room × relearning**, never past the cap.

| Input | Value (placeholders) |
|---|---|
| Base | Players 0.12; coaches 0.16 (coaches' activity is lower all year, so players still gain about 1.6× as much a year, 04 A2) |
| Activity (players) | In-season week: 1.0 · practice-squad week: 0.6 (scout team runs the opponent's looks) · injured but at the facility (meetings): 0.4 · offseason phase 1: 0 (S&C only, 04 T4) · phase 2: 1.0 · OTAs and minicamps: 3.0 · camp and preseason: 3.0 · summer break, unsigned: 0. Once #22 lands, in-season activity = the week's **install units** from its practice types (walkthrough, film, shells, pads) ÷ the standard week |
| Activity (coaches) | 0.5 every week on a staff whose side runs the scheme (head coach: both sides) |
| Learning | ×0.8–1.2 (progression §5e) |
| Teaching | ×0.7–1.3: half from the effective **Mental** of his group's position-coach duty (group slider, stretch, shared; 04 A4), half from how well his side's coaches on duty know the scheme. Coaches: from the play-caller's proficiency above his own (learning under a better coach) |
| Coachability (players) | ×0.9–1.1 |
| Scheme guru on his side's staff | ×1.2 (question 6; TBD with #35) |
| Room | (20 − P) ÷ (20 − P + 3), **× 0.4 from 14 to 17 and × 0.25 above 17** (Rob 2026-11-19: reaching 20 is a career-long achievement in one system) |
| Relearning | ×2 until back to his old peak (04 A2) |
| Cap | Players: max(head coach, his side's coordinator) (04 A2). Coaches: side knowledge rating (02 P9) |

**Targets the formula is tuned to** (Rob 2026-11-19: the slower targets; starting from 3 in a new scheme, assuming
staff high enough not to cap him; "20" means 19.5 or more; checked on a rough year calendar, to confirm in the soak):

| Who | End of season 1 | End of season 2 | Expert (17) | 20 |
|---|---|---|---|---|
| Average player | ~8 | ~13 | Season 4 | Season 8–10, and only under a 20 coach |
| Fast learner, Expert staff | ~12 | ~16 | Season 3 | Season 6–7 |
| Slow learner, Competent staff | ~6 | ~10 | Season 7 | 15+ seasons (rarely) |
| Average coach | ~6.5 | ~10 | Season 7–8 | Season 12–15 |
| Fast coach, better play-caller above | ~8 | ~13 | Season 5 | Season 9–10 |

Related schemes start higher (a 15 in a 0.6 neighbour starts at 9) and relearning runs ×2 to the old peak, so those
cases are much faster. **In practice the cap slows players further:** coaches at 20 are rare, so a 20 player is rarer
still.

**Fade** follows 04 A2 exactly: grace year, then about −1 a season above 12 and −0.5 below (players ×1.5), floor half
the peak, × (1 − similarity to the scheme he runs now), halved after 8+ years in that scheme. Applied weekly as 1/52
of the season figure.

### 5. Practice grade and weekly install
- **Practice grade** (progression §5d) reads his effective proficiency in the scheme being run as its "scheme
  understanding" input: Expert +5, Proficient 0, Competent −5, Learning −10, Unfamiliar −15 grade points
  (placeholders).
- **Weekly install** (the game plan) stays its own thing: this week's opponent-specific calls. A player's share of the
  install scales with his scheme knowledge (×0.7 Unfamiliar … ×1.1 Expert), because knowing the language makes new
  calls quick to learn.

### 6. Where proficiency comes from at the start
- **Prospects:** one **college scheme** (the nearest pro family) at 4–9 and 1–3 elsewhere, plus similarity. An
  **unnamed trait (Rob 2026-11-19; backlog #35)** makes a prospect enter the league at about **13** in his best
  scheme (replaces the System product profile, gone with #2). Scouts see it as a note ("ran a
  pure Air Raid at college").
- **Veterans and coaches at league start:** a short career history of team schemes, run through the growth and fade
  rules, so a 10-year veteran is Proficient or Expert in one or two families and Competent in neighbours.

### 7. New signings, trades and scheme changes
- **Signings and trades** arrive with their own numbers (fogged for you until he's yours; then your coaches know it).
  A player above your cap keeps his number and doesn't fade while you run that scheme (04 A2). This is why players
  from well-run teams in your system are worth more (04 A2; #9 valuation).
- **A new play-caller** brings his preferred scheme (04 A2). From the day the hire is made, the projection tool
  shows the cost; the change takes effect at his first practice week.
- **Mid-season play-caller change** (Q5, Rob 2026-11-19): an interim play-caller may keep the current scheme for the
  rest of the season, at an obvious disadvantage when he isn't proficient in it: his play-calling and game plan run
  at his own proficiency (§3), and his growth in it starts from there. In the offseason the new caller's scheme runs
  (04 A2).
- **Learning period:** not a separate rule. It is what the team's low per-player numbers do on the field, and it
  ends as they grow. Its estimated length (weeks until team proficiency reaches Competent) is what you see.

### 8. Team proficiency (display and AI)
**Team proficiency** (per side) = 0.8 × the snap-weighted effective proficiency of the players expected to play (depth
chart × package shares) + 0.2 × the staff's teaching (the side's duty holders' proficiency, weighted by duty load).
Shown as a word; it drives the learning-period estimate, hiring suggestions and AI decisions. It does not feed the
sim (players do).

### 9. Playbooks and offseason installs
- **v1:** stock playbook per scheme (04 #2). The install is the scheme itself: the offseason programme (phases 2–3)
  and camp carry most of the growth (§4 activity values).
- **Custom playbooks (stage 6):** every library play belongs to a scheme family. A play from another family is run at
  each player's **effective proficiency in that play's family**, so a West Coast team adding Air Raid's Mesh runs it
  at its Air Raid knowledge, helped by similarity 0.5. Adding plays is free; running them is what costs.
- **Late game-plan changes** keep their install penalty (00 §11); unchanged.

## What you see
- **Team → Game plan → Scheme proficiency** (09 Layout): per side, the scheme run, **team proficiency word** and
  "learning period: about N weeks to Competent"; a table of players by unit with their **word** in your schemes, a
  trend arrow and their best other scheme; your staff with **numbers** in both your schemes. Filter: starters /
  everyone.
- **Player page, Development tab** (09 6a "scheme familiarity"): his word in your two schemes, trend, his strongest
  schemes, the cap ("can't pass 15 under this staff"). Others' players: words with the confidence meter.
- **Coach page** (09 6b): proficiency in every scheme (your staff: numbers; others: words), preferred schemes,
  scheme history.
- **Hiring** (09 5h): proficiency in your current schemes and the projected learning period, as today.
- **Free agency, trades, the draft:** a "knows our system" column (word) beside fit.
- **Friday practice report:** scheme understanding named in the practice grade's Why?.
- **Monday recap:** busts counted, with the cause where it's knowledge ("3 assignment errors, 2 by players new to the
  system").
- Words follow #24's wording standard (approved 2026-11-20).

## AI teams
- Same rules and numbers. AI GMs weigh scheme knowledge in signings and trades (a small part of fit; #9) and weigh
  the learning period against a coach's quality when hiring (04 A2).
- Delegation never changes a scheme by itself; a scheme change only follows a hire or firing you approve or delegate.

## Interactions
- **#26 position proficiency:** a separate layer (knows the spot vs knows the system); both lower mental ratings;
  the soak checks the combined drop.
- **#27 traits:** learning (1–20) and coachability set speed; concentration sets the base bust rate.
- **progression.md:** weekly step; practice grade input; learning multiplier.
- **#22 practice types:** each type's install value feeds weekly activity.
- **04 A4 duties:** game plan, practice and position-group duties carry the teaching; coaches grow by exposure.
- **#13 staff loop / coach growth:** preferred-scheme shifts and the knowledge-rating ceiling.
- **#18 scheme trends** (changes between seasons): which families are fashionable; families are data.
- **#9 AI valuation:** knowing the system as part of fit.

## Soak checks
- Learning-period length after a play-caller change (target: about half a season to Competent for an unrelated
  scheme, much less for a related one).
- Win effect in a scheme-change season (target: about −0.5 to −1.5 wins for an unrelated change; to tune).
- Team proficiency spread across the league; share of Expert players (rare outside long-tenured staffs).
- Assignment errors per game by team proficiency.
- Scheme variety across 20 seasons (no convergence on one family).

## Build notes
- **Data:** `schemes.json` — defensive families (front base + coverage base) replacing separate defence and coverage
  choice; similarity tables; growth, fade and effect parameters.
- **Code:** per player and per coach a map scheme → {value, peak, years in it, last season used}; preferred schemes
  per coach (#27); the weekly step; team proficiency; the play-calling / game-plan scheme factor; projection for the
  learning-period estimate.
- **Sim hand-off:** per player, the mental-rating offset and the assignment-error multiplier, filled by the adapter;
  the play-caller's scheme factor in `CoachingContext` (sim-integration-notes §3.7). `install_edge` stays a placeholder
  until the sim reads per-player errors.
- **Generation:** college scheme for prospects, career scheme history for veterans and coaches.

## Questions for Rob
**Answered 2026-11-19 (Rob):** Q1, Q2, Q3, Q4, Q7, Q8, Q9–Q12 yes as recommended. **Q5 yes, mid-season only, at an
obvious disadvantage** when the interim caller isn't proficient in that scheme: his play-calling and game plan run at
his own proficiency (§3: Learning ×0.81, Competent ×0.88), and his growth in it starts from there. **Q6 TBD** in
backlog #35 (player and prospect traits). **Q8:** the college scheme stays; the strong-college-scheme case is a trait
(13 on arrival, unnamed, #35), not a profile. **Coaches gain proficiency by being in the system** (§4: activity 0.5
every week on a staff whose side runs it, faster under a play-caller who knows it better, capped by his knowledge
rating). **Growth targets:** the slower targets (§4: Expert in about 4 seasons, 20 in 8–10 for an average player and 12–15
for an average coach).
1. **Defence as 6 families (front + coverage base), per 04 A2, replacing the code's separate front and coverage
   choice?** Recommended: **yes**; fronts and coverages stay as parts and dials.
2. **Effects per player in the sim, with team proficiency for display and AI only?** Recommended: **yes**; same total
   effect, no double count.
3. **Expert gives a small bonus (up to +2 mental, fewer errors)?** Recommended: **yes**; it rewards continuity.
4. **Your own players' scheme proficiency shown as words (00 §4: only own staff show numbers)?** Recommended:
   **yes**, words with a trend arrow.
5. **Mid-season: may an interim play-caller keep the current scheme for the rest of the season?** This changes 04 A2
   ("the team runs the play-caller's preferred scheme"). Recommended: **yes, mid-season only**; otherwise a firing in
   week 8 forces a learning period nobody would choose.
6. **Scheme guru (04 T1) speeds scheme knowledge for his side (players and coaches), not position retraining as the
   code does?** Recommended: **yes**, ×1.2.
7. **Play-caller's scheme proficiency scales his play-calling and game-plan ratings (×0.72–1.0)?** Recommended:
   **yes**; this is how 04 A2's "how well the scheme is run" reaches the field.
8. **Prospects arrive with a college scheme (System product high in one)?** Recommended: **yes**.
9. **Consistency:** one effective-rating chain for staff duties: **group slider → workload stretch → mood (#13) →
   scheme factor (#3; play-calling and game plan only, per coach) → average across sharers**; evaluation readers
   (#28) skip the slider and scheme steps. _Recommend: yes; #3 and #28 text updated to this order._
10. **Consistency:** one rating-modifier order on game day: **true rating → × position proficiency (#26) → scheme
   offset (#3) → rust (#32) → morale (05 L2) → consistency (#31) → in-game energy (#32)**. #3 and #26 stopped at
   morale; #31 and #32 didn't place theirs. _Recommend: yes._
11. **Consistency:** #8 Q6 asked whether a same-room mentor also speeds scheme learning. _Recommend: no: progression
   §5e gives the mentor the mental column only, and learning already sets scheme speed; this proposal has no mentor
   input (#8 Q6 updated)._
12. **Consistency:** players' scheme proficiency display: #24 first showed it as a number; it now follows Q4 and 00
   §4 (words for players, numbers only for your own staff). _Recommend: words, as Q4._
