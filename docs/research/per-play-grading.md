# Per-play player grading — research for the grading model (G2 / V2 / V3 / MG40)

Research date: 2026-11-17. Feeds design doc `docs/design/07-playing-vs-managing.md` (G2, G2b, V2, V3) and
milestone MG40 in `docs/handoffs/topics-7-8-implementation.md`. Paraphrased from the sources at the end.
**(est.)** marks my estimates or inferences, not published figures.

## Summary

- **PFF is the model to copy, and our design already matches its core.** PFF grades every player on every play
  from −2 to +2 in 0.5 steps. 0 means "did what was expected". Grades judge the process, not the result (a perfect
  throw that is dropped still grades positive). Play grades are normalised so each position averages zero, then
  turned into 0–100 game and season grades. Bands: 90+ elite, 80–89 high quality, 70–79 above average or good,
  60–69 average, below 60 below average or poor.
- **Normalisation is what stops grades rewarding volume.** PFF adds a small plus to every clean rep for
  "fault-based" roles (pass protection) and a small minus to every non-impact rep for "credit-based" roles (pass
  rush), which keeps each position's average at zero. PFF's sister product Gradient (football / soccer) also
  pulls small samples hard toward a middle grade (~60). Our model needs both.
- **How stable grades are depends on the facet, not just the grading system.** Pass rush is the most stable
  (win rate, grade per play and pressure rate all have r ≈ 0.72 year to year; sacks ≈ 0.5). QB is moderate, and
  clean-pocket play is far steadier than play under pressure. RB efficiency and coverage are noisy
  (off-ball LB coverage grade r² ≈ 0.08). Calibrate our sim to the same pattern so grades feel real.
- **Quantitative systems split one value per play among players.** SIS Total Points splits EPA with fixed
  shares (e.g. the throw is 75% QB / 25% receiver; the catch is 10% / 90%). nflWAR splits it with multilevel
  regression. ESPN's win rates use a binary test: did the player win his matchup within 2.5 s? These are good
  checks on our action weights, but our sim knows every assignment, so it can grade actions directly.
- **Main criticism of PFF: graders don't know the assignment** (scheme). Our sim knows every assignment, so that
  problem goes away. The new risk is that the grades reflect only what the sim models. Unmodelled skills grade as 0.
- **Recommendation:** catalogue values in 0.5 steps; weight = difficulty (0.6–1.5) × importance (0.85–1.3);
  per-rep baselines so the position average is 0; a facet rate shrunk toward 0 with a prior of k reps; a z-score
  per position from a calibration league; game grade = 62 + 15·z (clamped 0–100). The season grade is a
  snap-weighted average of game grades, and a season stretch is needed (see R5). Targets: 90+ in ≈3–5% of
  starters' games and ≈3–5% of qualified starters' seasons, per position.

---

## 1. PFF's grading system

### 1.1 The play scale
- Each player gets a grade on every play, from −2 to +2 in 0.5 steps (nine values). **0 = the expected play**
  given the situation and the player's job.
- QB examples from PFF: a well-placed hitch into a soft spot in zone coverage ≈ +0.5, even if it is dropped. An
  uncatchable ball out of bounds ≈ −0.5. An overthrow left in play for a safety ≈ −1 or worse. Pick-sixes and bad
  turnover risks get the biggest deductions.
- **Big-time throw** = graded +1.0 to +2.0: excellent placement and timing, often deep or into a tight window.
  In 2018 these were completed 86% of the time with a 30% TD rate. **Turnover-worthy play** = −1.0 to −2.0:
  roughly half are actually intercepted (41% at −1.0, 60% at −1.5, 69% at −2.0), compared with ~2% of −0.5
  throws. The grade tracks the risk, not the outcome.
- **Rarity:** in 2024 the best QB (Josh Allen) graded +1.0 or better on 7.3% of plays, ~1.5 points ahead of the
  next QB. Big grades are rare, and most plays grade 0 or ±0.5.
- Drops, receivers' mistakes and dropped interceptions are graded on the QB's part only. Receiver errors cost
  about 9% of all completions in 2018. QB fumbles count only when he could have avoided them.
- **Grading philosophy by facet:**
  - *Pass protection is fault-based:* a small fraction of a plus for every rep where the blocker did his job,
    minuses for pressures he allowed.
  - *Pass rush is credit-based:* a small fraction of a minus for every rep with no impact, pluses for wins and
    pressures.
  - *Coverage is driven by targets and separation:* every coverage defender is graded on preventing separation,
    targeted or not. Credit or blame goes to the players involved at or after the catch.
  - *Run blocking is graded by assignment:* a plus needs a decisive win (moving a defender out of his gap,
    winning a hard reach, locking up a linebacker at the second level, sealing the front side on zone). A
    stalemate or an ordinary block is 0. Minuses grow with how fast and how decisively the blocker lost; the
    worst is losing the gap and the leverage at once.
  - *Context* is set by run concept, down and distance, box count, dropback depth and pressure.
- **Penalties** go into the facet they came from (a holding call counts in pass blocking). A separate penalty
  grade covers discipline only (personal fouls, pre-snap penalties).

### 1.2 From play grades to 0–100
- PFF does not publish the exact mapping. The published pieces are:
  - Raw play grades are **normalised so that the average at each position is zero**. For example, a tackle who
    allowed 30 pressures on 400 pass plays is far better than one who allowed 30 on 175, so every clean rep earns
    a small plus.
  - The normalised totals are converted to 0–100 at game and season level. The 0–100 figure reflects how often
    a player beats expectation, how big his plus plays are, how often and how badly he makes mistakes, and the
    game context.
  - PFF WAR uses raw grades normalised by season and by facet (some facets also by position), then converts them
    to wins.
- **Gradient** (spun out of PFF's soccer side, same −2…+2 system) publishes its mapping, which is the best
  public model of the method:
  1. Adjust each event grade for an expected grade from a context model with 135+ fields, so hard actions are
     not punished.
  2. Average the adjusted grades per player per facet.
  3. Convert to a percentile and map onto 0–100.
  4. **Shrink small samples:** below the "half-saturation" event count (half the average volume) a player's
     grade moves toward mean 60 / SD 1; at full volume it uses mean 75 / SD 25. The top player in each facet is
     set to land at 90.0–99.9.
  5. Result per facet: mean ≈ 65, SD ≈ 8; below 30 is extremely rare. A season grade reflects the whole body of
     work, not a plain mean of game grades.
  - Gradient also says the −2…+2 values are **ordered categories, not a linear measure**. A +2 is far rarer
    than twice a +1.
- **Bands** (PFF): 90+ elite, 80–89.9 high quality, 70–79.9 above average or good, 60–69.9 average, below 60
  below average or poor. Fan sites differ slightly (e.g. "a player starts each game at 60"). Leaderboards need
  ≥25% of the position leader's snaps.
- **Records give a sense of the ceiling:** the best OL season ever is ~96.6 (Trent Williams 2021); the 2025 top
  edge rusher graded 93.1. A season in the high 90s is a once-in-several-years event per position.

### 1.3 Graders and review
- PFF says 400+ staff spent ~20,000 man-hours grading one NFL season. Fewer than 10% of its 600+ analysts are
  trained to grade, and the top 2–3% are "senior analysts" who sign off each grade.
- Process: a first pass on broadcast video, then full review on All-22 film, then senior sign-off. PFF says the
  grading is still done by people, not AI.

### 1.4 Criticisms
- **Assignment guessing:** coaches and players say outsiders can't know protection calls or run-fit rules, so a
  "loss" may be the scheme's fault (an OL coach's view; ex-center Lyle Sendlein). Counterpoint: Bengals OL coach
  Paul Alexander reportedly reviewed ~600 PFF downgrades of his players and disagreed with only ~12. He later
  helped design PFF's OL grading.
- **Subjectivity / reputation bias:** a common fan-forum charge; I found no rigorous independent study.
- **Grades vs results:** nfelo found PFF team game grades describe and predict point margin less well than
  weighted EPA. A blend still beat any single input: in a basic Elo model the best mix was 60% point margin,
  20% WEPA, 20% PFF. Grades add **different** information rather than better information.
- **Unit vs individual:** a team's pass-block grade can differ a lot from the average of its linemen's grades,
  because pressure isn't only the line's fault.
- **Stability depends on the facet (PFF's own figures):** pass rush grade per play r ≈ 0.72 year to year;
  clean-pocket QB play is much steadier than play under pressure; a QB's negative throws are steadier than his
  positive ones. Coverage grades are far less stable than pass-rush grades. Off-ball LB coverage grade
  r² ≈ 0.08 year to year (n = 147).
- **Predictive claims:** PFF says grade per snap predicts a QB's future better than traditional passing stats,
  and that PFF WAR is more stable than standard or advanced stats. These are PFF's own claims, and independent
  analysts (nfelo) are more sceptical.

## 2. Other systems

### 2.1 Coaching staffs' grading
- **Assignment / technique / effort** is the standard split. Staffs grade every snap for "did he do his job" and
  "did he do it with good technique", plus a separate effort or "loaf" count. Ed Orgeron grades technique,
  activity ratio and effort.
- **Binary +/−:** a plus for doing the job, a minus otherwise. It is fast and used when there is little time
  between games. Coach Walsh uses 1 or 0 for executing the assignment. Tony DeMeo's "Four Aces" marks a missed
  assignment as a minus.
- **Graded scale:** Jets OL coach Mike Devlin scored 0–4 per play: 0 = missed assignment or penalty, 1 = bad
  block, 2 = job done with poor technique, 3 = job done with excellent technique. A linemen grade tool from
  Linfield reports Job % and Technique % separately.
- **Winning percentage:** many staffs set a "winning grade". The thresholds vary: 90% in one system, 70–80% in
  another. *(est.: 80–85% assignment success is the common OL target.)*
- **Production points (defence):** an example chart awards tackle +3, TFL +2 extra, sack +4 extra, pass breakup
  +3, extra effort +2/+4/+6 (and +1 per 20 return yards); it charges missed tackle −3, missed sack −2 extra,
  missed assignment −2, dropped interception −7. "Critical errors" (explosive plays given up, non-negotiable
  rules broken) and loafs are logged separately. Its targets are fewer than 10 of each negative per game and a
  3-and-out rate near 50%. **Note:** production points reward volume (tackles), unlike PFF.

### 2.2 Sports Info Solutions — Total Points / Points Saved
- Splits EPA among players on nearly every play using charting data. The baseline is 0 = average (Points Above
  Average), and the league total is rescaled to the ~22 points per team per game scoring average.
- Pass-play splits: the throw is 75% QB / 25% receiver; accuracy 90 / 10; the catch 10 / 90 (drops are
  receiver-owned). YAC and yards after contact go to the receiver, measured above expectation. An interception
  is debited to the QB and credited to the defender equally, with return yards to the defender.
- Pass pro: blown blocks are scored against expectation, adjusted for dropback type and time to throw. Pass
  rushers are credited for pressures above the expected rate at their position. A coverage sack is shared with
  the coverage.
- Run: yards before contact are split between line and back, weighted to the line. The back owns yards after
  contact above expectation and broken tackles. Defensive linemen are judged on yards before contact. Tacklers
  earn credit on a +/− scale against expected tackle rate. **Each broken or missed tackle has a standard value.**
- High-leverage plays (3rd down, near field-goal range) and turnovers get extra weight.
- Scale of season totals: Josh Allen 2023 ≈ 171 (≈10 points per game); T.J. Watt 2023 ≈ 72 Points Saved.
- The 2024 update added accuracy and openness. On one example play the split moved from 2.2 / 1.8 to 0.4 / 2.7,
  which shows how sensitive credit splits are.

### 2.3 ESPN win rates (NGS tracking)
- **Pass rush win rate:** the rusher beats his block within **2.5 s** of the snap. 2.5 s is about the average
  time to throw.
- **Pass block win rate:** the blocker holds his block for 2.5 s. The metric deliberately separates line play
  from coverage, routes and QB reads, which all also cause pressure.
- **Run stop / run block win rate:** rule-based, using the defender's distance and velocity relative to the ball
  carrier. A defender wins by beating his blocker into a better position, driving the blocker back into the lane,
  or containing the runner. He must be closing on the runner, and the runner must not already be past him. A
  tackle is not required.
- Typical levels: edge run-stop win rate is about 30% on average. *(est., from leaderboards I recall: individual
  edge PRWR averages ~15–18% with the elite at 25–30%+; team PBWR ~55–60%.)*

### 2.4 Next Gen Stats
- **CPOE:** completion % minus expected completion % from a completion-probability model. The model uses tracking
  inputs: receiver separation, how close the pass rush is, air distance and similar.
- **RYOE:** actual rushing yards minus expected yards from the positions, speeds and directions of all 22
  players. It grew out of the 2020 Big Data Bowl winning entry.
- **Separation:** yards between the receiver and the nearest defender at the catch or incompletion.
- Another PFF / tracking metric worth copying: **"get-off"** (distance covered in the first second) turned into
  expected pressure and expected win rate. Both are very stable: r² ≈ 0.86 year to year.

### 2.5 EPA / WPA and academic credit assignment
- **nflWAR** (Yurko, Ventura, Horowitz 2019): expected points from multinomial logistic regression and win
  probability from a GAM. Multilevel models isolate each skill player's share of EPA, which is then converted to
  wins above replacement. Public play-by-play data only.
- **PFF WAR:** grades normalised by facet, then a Massey-matrix model fitted with machine learning turns facet
  grades into wins. Replacement level = a 3–13 team. QB matters most. In the college version the next most
  important positions are CB, WR, DL. Their draft version (PAWAA) gives **pass blocking and coverage more weight
  than run blocking and run defence.**
- **Tracking credit:** "Going Deep" (2019) values the game state continuously within a play. PEP (2024) values
  each tackle by the expected points it prevented. A 2022 review by Eager, Chahrouri, Riske and others found
  that **combining charting with tracking predicts better than either alone.** For example, next-year pressure
  rate: r² 0.465 from pressure rate alone, 0.507 with expected pressure added.
- **Still an open problem:** there is no accepted general method for crediting individuals across positions.
  Some analytics firms argue public play-by-play data is too uncertain for it.

## 3. By position — what's graded and the main stats

| Role | What the grade looks at | Main stats | Stability notes |
|---|---|---|---|
| QB | Decision (read, progression, risk), accuracy and placement, timing and anticipation, pocket (feel, climbing, avoiding sacks, holding the ball too long), pre-snap, scrambles | Big-time throw %, turnover-worthy play %, CPOE, EPA / dropback, pressure-to-sack % | Clean pocket ≫ under pressure; negatives are stickier than positives |
| RB | Vision / using the blocking, yards after contact, missed tackles forced, ball security, pass protection, routes and catching | YAC / attempt, MTF / touch, RYOE, elusive rating | Missed-tackle rate is the most stable (r ≈ 0.52); YAC per attempt ≈ 0.25–0.44; YPC ≈ 0.19 |
| WR / TE | Release, route, separation, catch (drops, contested), YAC, blocking (TE / slot) | Yards per route run (YPRR), target rate, separation, drop rate, contested-catch % | Targets per route run r ≈ 0.64, YPRR ≈ 0.56; drop rate ≈ 0.14 (noise) |
| OL | Pass pro: pressures, hurries, hits, sacks allowed against expectation; run: wins on assignment (drive, reach, combo, second level); penalties | Pressure rate allowed, PBWR, RBWR | Pass pro steadier than run blocking (est.) |
| DL / Edge | Pass rush: wins, pressures (not clean-up), sacks; run: holding gap and leverage, run stops, TFL | Pass-rush win rate, pressure rate, run-stop %, PRWR, RSWR | Win rate 0.73, pressure rate 0.70–0.72, sack rate ≈ 0.5 |
| LB | Run fits (fill, scrape, taking on blocks), tackling, zone drops and coverage, blitz | Tackles vs missed tackles, run stops, coverage yards per snap | Coverage very noisy (off-ball LB r² ≈ 0.08) |
| CB / S | Coverage (separation allowed, targeted or not), ball skills (PBU, INT), tackling, run support, alignment / communication (S) | Yards per coverage snap (YPCS), forced incompletion %, passer rating allowed, missed tackle % | Coverage is the least stable defensive facet; mostly reacting to the offence |
| Special teams | K: FG / XP against distance and conditions, kickoff placement and hang time; P: gross / net, hang time, inside the 20, with coverage factored in; coverage players: lane discipline, tackles, missed tackles; returners: yards against expectation, ball security, fair-catch decisions; blockers | FG% by distance, net average, I20, return average | Kickers are noisy (est.) |

## 4. Distributions

Public full-grade distributions are behind PFF's paywall. Figures below are **(est.)** unless cited.

- **Season, qualified starters:** mean ≈ 65–68, SD ≈ 10–12; per position ~1–3 players at 90+ (≈3–6% of
  qualifiers); ~15–20% at 80+; ~10% below 50. Gradient's per-facet season figures (mean ≈ 65, SD ≈ 8) are the
  published anchor. *(est. for the rest.)*
- **Game grades** spread more: SD ≈ 14–18. A starter has a 90+ game perhaps once or twice a season, so ≈5% of
  starter games; under 40 ≈5–8%. QB and pass-rusher game grades swing most because a few plays decide them (PFF
  says so). *(est.)*
- **Low snaps → grades sit near 60.** That is the shrinkage, not a sign of average play. Low-snap reserves rarely
  reach 80+ for a season because shrinkage pulls them down.
- **Grades and snaps:** better players get more snaps, so season grade and snaps correlate positively
  (r ≈ 0.3–0.4, est.). That correlation should come from selection (good players play more), **not** from extra
  snaps adding points.
- **Year-to-year correlation (for calibration):** pass rush ≈ 0.72; QB ≈ 0.55–0.65 (est.); OL pass pro ≈ 0.5–0.6
  (est.); WR (YPRR) ≈ 0.56; RB efficiency ≈ 0.25–0.5; coverage ≈ 0.3–0.45 (est.; off-ball LB ≈ 0.3 r,
  r² 0.08); sack totals r ≈ 0.49.

## 5. Recommendations for our model

### R1. Action catalogue (data, values in 0.5 steps; base value before weights)
Each action carries: `role`, `trigger` (sim event), `base` (−2…+2), `difficulty_fn` and `importance` flag,
`facet` (pass-pro, run-block, pass-rush, run-def, coverage, passing, rushing, receiving, ST-*), and `opportunity`
(the rep it counts against). **Per-rep baselines** (rows marked "rep") keep each position's average near 0.

| Role | Positive actions (base) | Negative actions (base) | Rep baseline |
|---|---|---|---|
| QB | Correct read / progression +0.5; big-time throw +1 to +2 (tight window, deep on time, under pressure); throwaway avoiding a sack +0.5; escape or extend the play +0.5 to +1; checking into a better play +0.5; scramble for a first down +0.5 | Inaccurate throw −0.5; missed open receiver −0.5; turnover-worthy throw −1 to −2; sack he caused (held the ball > 3 s, drifted into pressure) −1; avoidable fumble −1.5; delay / false start −0.5 | 0 (QB gets plenty of ± events) |
| RB | Broken / missed tackle forced +0.5 to +1 (×difficulty); yards after contact over expectation +0.5 per 3 yd (est.); correct cut / vision +0.5; pass-pro pickup +0.5; catch in traffic +0.5 | Wrong hole / missed cut −0.5; pressure allowed −1; sack allowed −1.5; fumble −2; drop −1 | Pass pro +0.05 per clean rep |
| WR / TE | Separation won +0.5; contested catch +1; YAC over expectation +0.5; block that springs a run +0.5 to +1; scramble-drill adjustment +0.5 | Drop −1 (−1.5 if it leads to an INT); wrong route / sight adjustment −1; ball given up in a contest −0.5; block missed −0.5 to −1; pressure allowed (TE) −1 | Blocking +0.03 per rep held (est.) |
| OL | Run: decisive win on assignment +0.5, pancake / drive into the LB level +1, key block on an explosive run +1; pass: beats a stunt or blitz pickup +0.5 | Pressure allowed −0.5 (hurry) / −1 (hit) / −1.5 (sack); run loss −0.5 / −1 (quick decisive loss); missed assignment −1; holding −1; false start −0.5 | **Pass pro +0.05 per clean rep** (fault-based) |
| DL / Edge | Pass-rush win +0.5; hurry +0.5; hit +1; sack +1.5 (sack credit ×0.5 for clean-up / coverage sacks); holding gap / beating a block in the run game +0.5; run stop or TFL +1; batted ball +0.5 | Losing the gap / being washed out −0.5 to −1; losing contain −1; offside / roughing −1; missed tackle −1 | **Pass rush −0.03 per no-impact rep** (credit-based) |
| LB | Correct fill / fit +0.5; run stop +0.5 to +1; pressure or sack on a blitz like DL; PBU +1; INT +1.5 to +2; tight zone coverage +0.5 | Wrong gap / fit −1; missed tackle −1; bites on play action −0.5; completion allowed over expectation −0.5 to −1; TD allowed −1.5 | Coverage +0.03 per clean rep (est.) |
| CB / S | Tight coverage on target +0.5; PBU +1; INT +1.5 to +2; open-field tackle on an explosive threat +1; forced fumble +1 | Separation allowed −0.5; big completion allowed −1; TD allowed (blown coverage) −1.5 to −2; missed tackle −1; DPI / holding −1; communication / alignment bust (S) −1.5 | **Coverage +0.03 per clean rep** (most coverage reps have no event) |
| K / P | FG / XP grade = make − expected make % (e.g. a 55-yd make +1, a 30-yd miss −1.5); touchback / placement +0.5; punt hang time and placement against expectation ±0.5 to ±1 | Short or out-of-bounds kickoff −1; shank −1.5; blocked kick (his fault) −1 | 0 |
| ST coverage / return | Tackle inside the 20 +1; beating a block in the lane +0.5; return yards over expectation +0.5 per 5 yd (est.); good fair-catch decision +0.5 | Missed tackle −1; out of lane −0.5; muff −2; bad decision (catching inside the 5) −0.5; block in the back −1 | 0 |
| All | Extra effort / chasing a play down +0.5 | **Loaf −1**; freelancing outside his assignment −0.5 to −1 even when the play works; unforced penalty −1 to −1.5 | — |

**Our advantage:** the sim knows each assignment for sure (protection calls, fits, coverage rules). Grade against
the *assignment*: an unblocked rusher counts against whoever was assigned to him, or against the QB / scheme if
nobody was. A sack goes to the one blocker who lost, not the whole line.

### R2. Weights
- `action_grade = base × difficulty × importance`. Clamp each action to ±3.
- **Difficulty, 0.6–1.5** (data curves):
  - Broken tackle: in the backfield 1.3, at the line 1.1, 10–20 yd downfield 0.9, 20+ yd downfield 0.7.
  - Throw: window < 1 yd 1.4, deep throw (20+ air yds) 1.2, under pressure 1.2, screen 0.6.
  - Block: against a higher-rated defender, scaled by the rating gap ±0.2.
  - Tackle: open field on a fast ball carrier 1.2.
  - FG: by the make probability.
- **Importance, 0.85–1.3** from leverage, compressed:
  `importance = clamp(1 + 0.15·(LI − 1), 0.85, 1.3)`, where LI is the win-probability leverage index.
  This gives roughly: 3rd / 4th down 1.1–1.2; red zone 1.1; last two minutes of a close game 1.2–1.3; garbage time
  (WP < 5% or > 95%) 0.85. Keep it mild. PFF barely weights situation and SIS weights it modestly; a heavy weight
  makes grades follow the game script.
- **Product cap 0.5–1.8.** With this, the design's example (a 50-yd TD run with two broken tackles) lands near
  +4 to +6 for the RB, consistent with G2's ≈ +5.5.

### R3. Turning raw sums into rates without rewarding volume
For each player, facet `f` and game:
1. `R_f = Σ action grades + Σ rep baselines` over his reps in that facet. `n_f` = reps (dropbacks, pass-block
   snaps, rush snaps, routes, coverage snaps, carries + targets, ST snaps by phase).
2. **Shrunk rate** `r_f = R_f / (n_f + k_f)` with priors `k_f` *(est., tune)*: QB 15 dropbacks; OL / DL pass
   10; run facets 10; coverage 15; RB 8 touches; WR 10 routes; K / P 3 kicks; ST cover / return 4.
   This is Gradient's half-saturation idea: few reps → near the middle.
3. **z per position** `z_f = (r_f − μ_{pos,f}) / σ_{pos,f}`. μ and σ come from a **calibration league**: run
   ≥ 5 sim seasons with default rosters and store per position, facet and "starter" the mean and SD of r_f.
   Re-run whenever the catalogue changes. This keeps positions comparable: a 75 at RB is as rare as a 75 at CB.
4. **Overall z** = snap-weighted average of facet z's × **facet value weights**: pass-pro 1.0, run-block 0.8;
   pass-rush 1.0, run-def 0.8; coverage 1.0 (LB 0.9), run-def for DBs 0.6; passing 1.0, QB rushing 0.6.
   This follows PFF's finding that pass facets are worth more. Renormalise so the weights sum to 1.
5. **Game grade** = `clamp(62 + 15·z, 0, 100)`, rounded to 0.1. Show a game grade only at ≥ 10 snaps
   (K / P ≥ 2 kicks); below that show "limited". The scale is **linear**, so averaging works (see R5).
6. **Bands (V3):** elite 90+, good 75–89.9, average 60–74.9, poor 45–59.9, bad below 45. *(This keeps the
   design's five bands. PFF's own cut-offs are 90 / 80 / 70 / 60.)*

### R4. Snaps and volume
- The rep baselines plus the per-rep rate mean 70 clean pass-pro snaps don't beat 35 clean snaps at the same
  rate. Shrinkage means 5 snaps can't produce a 95.
- Keep the design's "no cap" on play sums. Volume can't leak in, because the grade is a rate per rep.
- Check that a player who stays at 0 every rep lands at ~62 whatever his snap count.
- **Production points (tackles, sacks) must not be added on top.** Tackles are already graded against
  expectation. A routine tackle 6 yards downfield = 0; a missed tackle is negative.

### R5. Season grade (design: snap-weighted average of game grades)
- With a linear game scale, a snap-weighted mean of 17 games has SD ≈ 15·√(ρ + (1−ρ)/17). With true-talent share
  ρ ≈ 0.3 that is ≈ 8.8, which makes 90+ seasons almost impossible (z ≈ 3.2).
- **Option A (recommended):** season grade = `62 + s·(snap-weighted game mean − 62)` with a per-position stretch
  `s` (≈1.2–1.35, set by the calibration league) so the SD for qualified starters ≈ 11.
- **Option B:** keep the plain average and lower the season band cut-offs (elite 85+).
- Either way **flag it to Rob as a design call**, because V3 fixes the formula.
- **Qualify** for awards and leaderboards at ≥ 25% of team snaps at the position (PFF's rule is ≥ 25% of the
  position leader's snaps).

### R6. Using grades in other systems
- **Development:** XP from the shrunk season *rate* (z), relative to age-expected z. Cap the grade share of XP
  (≤ 40% of in-season XP, est.) so rating → grade → XP → rating can't run away.
- **Pay:** a weighted 2-season grade (60 / 40), plus the facet weights. Noisy facets (coverage, RB efficiency)
  regress more: blend 70% grade / 30% rating-implied expected grade before the agent uses it.
- **Morale:** compare the game grade with the player's *own* expected grade (from ratings and role), not with a
  fixed 60, so a backup isn't upset by a 58.
- **Awards:** season grade with the qualifier, facet-weighted. All-Pro by position.
- **Scouting fog:** reveal per-game grades in proportion to the scouted % (G2b). Show season grades with
  ±(10 × (1 − scouted%)) noise bands. *(est.)*

### R7. Sanity targets (automated tests in MG40, over a ≥ 5-season calibration league)

| Check | Target |
|---|---|
| Season mean, qualified starters, every position | 63–68 |
| Season SD, qualified starters | 9–13 |
| Share of qualified seasons at 90+ | 2–6% per position; no position above 8% or at 0% over 5 seasons |
| Share below 45 | 3–10% |
| Game grade SD (starters) | 13–18; QB / edge at the top of the range |
| Starter games at 90+ | 3–7% |
| Every position's mean within ±2 of the others | yes (comparability) |
| Season grade vs snaps (players ≥ 100 snaps) | r 0.2–0.45 |
| Zero-event player at any snap count | 60–64 |
| Year-to-year season r (same team, ≥ 50% snaps) | Edge / DL 0.6–0.75; QB 0.5–0.65; OL 0.45–0.6; WR 0.4–0.55; RB 0.25–0.45; CB / S / LB coverage 0.25–0.45 |
| Grade vs the player's rating (season, starters) | r 0.6–0.8 (above 0.9 = grades add nothing; below 0.5 = noise) |
| QB season grade vs EPA per dropback | r 0.6–0.8 |
| Edge grade vs pressure rate | r 0.7–0.85 |
| RB grade vs RYOE per carry | r 0.5–0.75 |
| CB grade vs yards per coverage snap allowed | r −0.5 to −0.75 |
| Team: mean offensive starter grade vs points scored | r 0.6–0.85 |
| Sum of a play's grades vs that play's EPA | positive but loose (r 0.3–0.6); much higher = grading results, not process |

### R8. Pitfalls
1. **Grading results instead of process:** a dropped perfect pass must still grade the QB positive. Test it.
2. **Double counting:** one event (a sack) feeding several actions for the same player. Give each sim event one
   graded action per player.
3. **Unit blame:** only the beaten blocker loses on a sack. Clean-up sacks give the rusher ≤ 50% credit.
   Coverage sacks share credit with the DBs.
4. **Silent positions:** safeties, deep coverage and the backside OL rarely log events. Without rep baselines
   they all sit at 62 and can't separate. With baselines that are too big, they inflate.
5. **Garbage-time inflation** (handled by the importance floor of 0.85) and blowout snaps.
6. **Ordered categories:** a +2 should be about 10× rarer than a +1. If more than ~2% of all actions grade ±2,
   the scale is too loose. *(est. target: ±0 / 0.5 ≈ 85–90% of graded actions.)*
7. **Feedback loop** through development (R6 cap).
8. **The sim's blind spots:** skills the sim doesn't model always grade 0. Review the catalogue against the
   rating list so every rated skill can show up in some action.
9. **Calibration drift:** any catalogue edit shifts μ / σ. Store calibration constants with a version and fail a
   test if the means move more than ±2.
10. **Determinism:** grading must be a pure function of the action stream plus the data, with no RNG, so replays
    and saves give the same grades.

## Sources
- https://www.pff.com/news/nfl-quarterback-play-level-data — PFF: −2…+2 in 0.5 steps, 0 = expected, QB examples, +1 rates.
- https://www.pff.com/news/pro-how-we-at-pro-football-focus-grade-quarterbacks-at-the-nfl-and-fbs-level — big-time throw / turnover-worthy definitions, INT rates by grade, drops.
- https://www.pff.com/news/pro-how-pff-grades-all-positions-at-the-ncaa-and-nfl-levels — fault-based vs credit-based facets, context, 400+ staff.
- https://www.pff.com/news/pro-how-pff-grades-run-blocking — run-block plus, zero and minus criteria.
- https://www.pff.com/news/normalization — position average kept at 0; per-rep credit for clean pass-pro reps.
- https://pff.com/grades — review process, senior analysts, snap qualifier, small-sample warning.
- https://www.gradientsports.com/blog/pff-fc-grades-explained — expected-grade adjustment, percentile mapping, half-saturation shrinkage, mean ≈ 65 / SD ≈ 8.
- https://www.pff.com/news/the-highest-graded-seasons-by-nfl-position-in-pff-history — record seasons; elite = 90+.
- https://memphis.rivals.com/news/final-memphis-pff-grades-for-the-2023-season — fan-site band labels (90+ elite, 80–89 great).
- https://pff.com/news/nfl-true-pass-rushing-snaps-importance-player-evaluation — year-to-year r: win rate 0.73, grade per play 0.72, pressure 0.72, sack 0.51.
- https://www.pff.com/news/pro-just-how-important-are-sacks-for-a-defense — sack year-to-year r ≈ 0.49.
- https://global-uploads.webflow.com/5f1af76ed86d6771ad48324b/62277108aa6418d7ad034bb3_Using%20Tracking%20and%20Charting%20Data%20to%20Better%20Evaluate%20NFL%20Players_A%20Review%202.pdf — Eager et al.: charting + tracking, expected pressure r² 0.86, LB coverage r² 0.08.
- https://www.nfeloapp.com/analysis/whats-the-best-nfl-game-grade/ — PFF vs WEPA vs DVOA game grades; blend weights.
- https://www.sportsinfosolutions.com/2020/12/01/a-primer-on-total-points/ — Total Points EPA credit splits by facet.
- https://sportsinfosolutions.com//2024/08/19/total-points-stat-updates-football-analytics/ — 2024 update (accuracy, openness).
- https://www.espn.co.uk/nfl/story/_/id/24892208/creating-better-nfl-pass-blocking-pass-rushing-stats-analytics-explainer-faq-how-work — PRWR / PBWR, 2.5 s rule (via search summary).
- https://africa.espn.com/nfl/story/_/id/29813062/introducing-new-nfl-run-blocking-run-stopping-stats-how-run-block-win-rate-run-stop-win-rate-work — RBWR / RSWR rules (via search summary).
- https://www.nfl.com/news/next-gen-stats-intro-to-expected-rushing-yards — NGS RYOE from 22-player tracking.
- https://www.pff.com/news/nfl-plays-over-expectation-pff-research-stats-grades — CPOE models, NGS vs PFF.
- https://fivethirtyeight.com/features/our-new-metric-shows-how-good-nfl-receivers-are-at-creating-separation — receiver separation metric.
- https://arxiv.org/abs/1802.00998 — nflWAR (Yurko, Ventura, Horowitz).
- https://arxiv.org/pdf/1906.01760 — "Going Deep": continuous within-play valuation with tracking.
- https://arxiv.org/html/2407.08508v1 — PEP: tackle value as prevented expected points.
- https://www.pff.com/war — PFF WAR: facet-normalised grades → wins; replacement = 3–13 team.
- https://www.pff.com/news/nfl-using-pro-adjusted-wins-above-average-to-examine-positional-value-in-the-nfl-draft — PAWAA weights pass facets over run facets.
- https://media.profootballfocus.com/2018/02/17rushing.pdf — RB year-to-year: missed tackle rate 0.52, YAC per attempt 0.25, YPC 0.19.
- https://www.4for4.com/2024/preseason/most-predictable-running-back-stats — RB year-to-year: YAC per attempt 0.44, avoided tackles 0.43.
- https://www.4for4.com/2024/preseason/most-predictable-wide-receiver-stats — WR year-to-year: YPRR ≈ 0.56, TPRR 0.64, drop rate weak.
- https://www.pff.com/news/sig-stats-ypcs-cornerbacks — yards per coverage snap definition.
- https://www.pff.com/news/nfl-advanced-coverage-grade — coverage graded on separation, targeted or not; stability claim.
- https://coachhoover.blogspot.com/2017/10/defensive-points-and-stats.html — coaching production-points chart and values.
- https://blogs.usafootball.com/blog/2747/building-an-offensive-line-tony-demeo-s-four-aces-grading-system — assignment-based OL grading.
- https://www.si.com/nfl/2014/03/06/nfl-offensive-linemen-grades — Jets OL coach's 0–4 per-play scale.
- https://digitalcommons.linfield.edu/symposium/2026/all/38 — Job % / Technique % split.
- https://coachesinsider.com/football/grading-players-performance-with-ed-orgeron-lsu — technique / activity / effort grading.
- https://cronkitenews.azpbs.org/2026/07/29/nfl-analytics-pro-football-focus/ — criticism (Sendlein); Paul Alexander helped build the OL grading.
- https://www.pff.com/news/nfl-special-teams-report-week-3/ — special teams phases graded; punt grading includes coverage.
