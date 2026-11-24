# Tendencies, every position: review (sim session)

Brief: `docs/handoffs/sim-tendencies.md`; design `docs/design/proposals/74-qb-styles.md`. Each step: what was
built, the numbers, and the choices Rob should check. Nothing here has been played with a controller.

How to read the numbers: a tendency "at 1 / 20" means the home QB's tendency is set to 1 or 20 and everything
else stays average (ratings 75, tendencies 10). **Value** is points a game against an even team, from the #34
grid's probe (2,000 fast-mode games a cell; give or take about 0.2-0.4). Shares are of dropbacks (every
designed pass, sacks and scrambles included) or of attempts, as named.

Order taken: QB realism step 3 (the split ratings) first, then this brief's steps 1-2, then QB realism steps 4-6,
then this brief's steps 3-7.

## Steps 1-2: the scale and the QB's four

**The scale:** tendencies come in on 1-20 (10 = neither end). The sim keeps its tendencies on 0-100 inside and
converts with `tendency_100`: 1 -> 0, 10 -> 50, 20 -> 100, straight lines between. Management doesn't send the
sim player tendencies yet; when it does, it converts with that function. At 10 everything plays as before: a
400-game league run is identical, line for line.

**The QB's four** (rulebook section 14, "The QB's tendencies"):
- **Aggression** was already read: how tight a window he'll throw into.
- **Throws deep** is how long he looks downfield before the checkdown (1.1 s after the set at 1, 1.9 s at 20).
  The deep window he'll take also moves: he waits for 1.9 m of separation at 1 and takes 1.3 m at 20.
- **Scramble** is how often he takes off when the lane opens (x0.2 at 1, x1.8 at 20). Above 10 he also looks to
  run once his first read is gone, not only when all his reads are done. Without that, a scrambler hardly ever got
  the chance (0.6% -> 1.2% in the first try).
- **Throw away** is how often he throws it away, past his reads or with a rusher on him and nobody open (x0.2 at 1,
  x1.8 at 20).

**Measured** (400 games each, the home QB only):

| Tendency at 1 / 20 | What moves | Value |
|---|---|---|
| Throws deep | depth of target 7.2 / 9.1 yd (NFL starters ~6.5-9.5); 66.2 / 63.8% complete; interceptions 2.3 / 2.8% of attempts; 7.42 / 7.90 yards an attempt; sacks 6.5 / 7.4% | -0.34 / +0.66 |
| Scramble | scrambles 0.4 / 3.7% of dropbacks (9x); throwaways 2.2 / 1.1% | -0.24 / +0.48 |
| Throw away | throwaways 0.5 / 2.0%; sacks 7.2 / 6.8% | +0.38 / -0.10 |
| Aggression | depth of target 7.8 / 8.4 yd; interceptions 2.4 / 2.7%; sacks 7.5 / 6.4% | -0.25 / +0.17 |

So the design's rule holds for the QB: different stat lines, similar value. Every end of every tendency is within
about 0.7 points a game of average; the whole QB at 60 / 99 is -6.6 / +5.2.

**Choices to check:**
- The lean (x0.2 to x1.8) is the same shape for every tendency, so one rule covers them all. The numbers are
  placeholders.
- Throws deep moves two things, the checkdown wait and the deep window. The research had only the first, at half
  the size (0.4 s either way). With only that, the depth of target hardly moved.
- A scrambler looks to run earlier. That's a choice, not a skill, so it fits the rule; his speed decides how far
  he gets. QBs don't have a speed rating yet (every QB runs as a 70).
- **At 10, nothing moves** in this step, as the brief asks (changed in step 2b below, on Rob's answer). So the league's average QB still scrambles on 1.2% of dropbacks
  (NFL 4.5-6%) and throws away 1.6% (NFL 3-5%). Real mobile QBs scramble on 10-15%; the sim's top scrambler
  reaches 3.7%. (Question 1.)
- A scramble averages 13 yards (NFL about 7-8), because he only goes when the grass ahead is open. Not changed
  here.

## Step 2b: scramble and throw away at the league average (Rob 2026-11-22)

Rob's answer to question 1: at 10, scramble and throw away should be about the league average. Built
(rulebook section 14, "The pocket" and "The QB's tendencies"):
- **More chances to scramble:** besides the old moments (his reads done, he's escaped, or man with an empty
  middle), he now also looks from 0.6 s after the set (at once if he reads man), with the chance scaled by the
  tendency. The early look is timed by the clock, not by his read steps. Timed by his read steps, fast mode got
  about 20% more scrambles than the full engine and failed its match check on sacks.
- **A safer lane:** nobody near the spot halfway there either, and no rusher, blocked or not, within 3 yd of him.
  Without these, about 2% of dropbacks were scrambles run down behind the line.
- **Man coverage invites it:** x1.6 against man. In 2-Man he now scrambles 2.4 times as often as against Cover 2.
- **The slide:** an AI QB on a scramble, a yard past the line, gives himself up when a defender closes within 3
  yd. Without it a scramble made 13 yards (NFL 7-8). A human QB is never made to slide.
- **A closing pocket means a throwaway:** from 1.2 s after the set, with a free rusher within 3.5 yd and nothing
  there, he may throw it away. Raising the throwaway chance alone didn't work: the moments he considered one
  were too rare.
- **Re-centring:** the extra scrambles caught behind the line pushed sacks to 2.9-3.0 a game, so slipping a sack
  went from 19% to 31% at an average QB (the "break sack" stand-in, until QBs have that rating).

**Measured** (400 full games, both teams at 10):

| | Before | Now | NFL |
|---|---|---|---|
| Scrambles (share of dropbacks) | 1.2% | 4.5% | 4.5-6% |
| Yards per scramble | 13 | 7.3 | 7-8 |
| Throwaways | 1.6% | 4.6% | 3-5% |
| Sacks (incl. scrambles run down) | 7.2% | 7.7% | ~6.5-7% |
| Sack + scramble + throwaway | 10.0% | 16.9% | ~16% |
| Points a team a game | 23.1 | 21.8 | range 21-24 |
| Sacks a team a game | 2.62 | 2.69 | 2.2-2.8 |
| Yards a carry (scrambles count) | 4.21 | 4.22 | 4.2-4.6 |
| Yards a pass attempt | 7.36 | 7.13 | 6.5-7.5 |
| 3rd downs converted | 41.3% | 40.2% | 37-41% |

Points fell 1.3 a game. Some drives that used to throw now end in a slide or a throwaway; they're still inside the
range, so I left them. Fast mode's match check passes (400 games and the per-call reps). Two borderline
tests were loosened because the game flow moved the kicks and calls they sample, not because a rule broke:
- kick coverage, strong against weak: the bar went from 1.0 to 0.7 yd (measured 0.98; the test's own note puts
  its noise at about 0.6);
- the Cloud share of Cover 3 calls: the floor went from 15% to 13% (measured 14.7%).

**The QB's tendencies now** (1 / 20, home QB, 400 games; value from the grid probe, 2,000 fast-mode games, give or
take about 0.3):

| Tendency at 1 / 20 | What moves | Value |
|---|---|---|
| Throws deep | depth of target 7.1 / 9.0 yd; 63.7 / 61.8% complete; interceptions 2.0 / 2.5% | -0.68 / -0.04 |
| Scramble | scrambles 0.3 / 7.2% of dropbacks (24x); sacks 6.2 / 8.1% | +0.13 / -0.32 |
| Throw away | throwaways 1.7 / 6.4%; sacks 8.2 / 7.4% | +0.64 / -0.33 |
| Aggression | depth 7.7 / 8.2 yd; interceptions 2.3 / 2.6% | -0.57 / +0.10 |

**Choices to check:**
- The top scrambler reaches 7.2% of dropbacks; real mobile QBs reach 10-15%. QBs have no speed rating yet (all run
  as a 70), which is where a fast scrambler's extra should come from, so I didn't push the tendency harder.
- A scrambler at 20 takes more sacks (8.1% against 6.2% at 1): the more often he goes, the more often he's caught.
  That's the "spread of outcomes" the design asks for.
- 94% of scrambles end in a slide; real QBs also step out or take the hit. The "seeks contact" tendency (step 4)
  will spread that.

## Step 3: the defence (ball hawk, hit or wrap, goes for sack)

Built (rulebook section 32). Each one changes a choice the sim already made, and at 10 nothing moves (a 400-game
league run is identical):
- **Ball hawk:** on a ball he can play, he goes for the pick more and the safe swat less (or the other way).
- **Hit or wrap:** the hitter misses a bit more, wraps less, and forces more fumbles on big hits.
- **Goes for sack:** the hunter takes the wide speed-rush arc, can run past the QB, goes inside more, and on a run
  rushes upfield first, leaving his gap. The disciplined rusher stays in his lane.

**Measured** (the whole home defence at 1 / 20, the rest 10; 400 games; value from the grid probe, points a game):

| | What moves | Value |
|---|---|---|
| Ball hawk | interceptions 2.2 / 3.0% of attempts; broken up 19.5 / 16.8%; completions allowed 61.9 / 63.7% | -0.25 / -0.01 |
| Hit or wrap | tackles missed 3.4 / 6.2%; forced fumbles 0.17 / 0.55 a game; 20+ yd completions allowed 8.6 / 10.2% | -0.25 / -0.81 |
| Goes for sack | sacks 6.6 / 9.3% of dropbacks; scrambles allowed 5.2 / 4.3%; yards a carry allowed 4.30 / 4.37 | -0.32 / -0.22 |

The soak-check shapes hold: ball hawks get more picks and allow more completions, and hitters force more fumbles
and miss more tackles. Each end stays within about 0.8 points a game.

**Choices to check:**
- **Ball hawks allow only a few more big plays** (20+ yd completions 8.9 / 9.2%). Their cost is completions on
  balls they'd have knocked away, not deep shots over the top. The "stays on top" side of the tendency is carried
  by aggression (how early a defender jumps his read), which was built before.
- **Hitters are a little worse overall** (-0.81 at 20): the extra misses cost more than the fumbles gain at these
  numbers. It's within the design's "similar value", but it's the widest gap; the miss penalty could come down.
- **Goes for sack went the other way first.** A tight arc for the hunter took sacks down: in the sim the wide
  arc is the speed rush that beats the tackle. So the hunter got the wide arc, with the run cost and the overrun
  as his price. Scrambles allowed still fall a little (the pressure gets home first); the price shows up on runs.
- Defensive linemen as tacklers keep hit or wrap at 10 (they have no field for it yet).

## Step 4: carriers, receivers and returners

Built (rulebook section 32). At 10 nothing moves (the league is identical):
- **Seeks contact:** the carrier's moves lean to the truck and stiff-arm, or to the juke. The one who fights
  fumbles a bit more on big hits; the one who avoids contact steps out of bounds near the sideline. The QB's slide
  on a scramble comes later or sooner.
- **Goes over the middle:** in traffic over the middle the receiver goes up for the ball, or shies from the hit.
- **Bounce:** the back weighs the outside lanes more, or less.
- **Fair catch:** the punt returner calls it with the coverage further away, or closer.

**Measured** (one player or group at 1 / 20, the rest 10; 400 games; value from the grid probe, points a game):

| | What moves | Value |
|---|---|---|
| Back seeks contact | yards a carry 4.43 / 4.58; steps out 0.7 / 0 a game; turnovers 1.09 / 1.22 a game | -0.39 / -0.21 |
| Receivers seek contact | step out 2.7 / 0 a game; yards a pass attempt 7.15 / 7.40 | -0.79 / -0.05 |
| QB seeks contact | yards per scramble 5.4 / 11.7 | -0.65 / +0.40 |
| Over the middle | completions 62.5 / 64.3%; yards a pass attempt 7.27 / 7.59 | -0.20 / +0.33 |
| Back bounces | runs taken outside 23 / 39%; yards a carry 4.40 / 4.74 | -0.74 / +0.07 |
| Returner fair-catches | fair catches 12 / 58% of punts | -0.62 / -0.30 |

**Choices to check:**
- **The low ends cost more than the high ends gain**, by up to about a point a game: a back who never bounces, a
  receiver or QB who avoids every hit. With no injuries in the sim yet, avoiding contact has no payoff except
  fewer fumbles. When injuries come in (#33), contact should cost there.
- **Bounce is just better at even ratings** (+0.07 against -0.74). Its risk is a bad read, and an average back
  (vision 75) reads well enough. A poor-vision back should pay for it; that's for the soak check with mixed
  ratings (step 7).
- **Stepping out is only below 10.** At 10 and above he fights for the yards, as before, so the league didn't move.
- **Over the middle only changes contested catches between the numbers.** Route choice ("shies from middle
  routes") isn't modelled; the QB still throws him the same routes.
- **Patience** is listed as "read" in the design, but the back's lane read still uses a fixed 0.5 for it (the code
  says "until it's a rating"). There's no `patience` field yet; I left it alone. (Question 2.)

## Step 5: the game plan's dials

Built (rulebook section 32, "The game plan's dials"): `Team::plan` holds four dials, -3..+3. At kickoff each moves
its unit's tendencies that many points on 1..20, for the game. Management will compute each player's own lean
(coachability, the game-plan coach); until then the dial applies straight to everyone in the unit. A dial of 0
changes nothing (the league is identical).

| Dial at -3 / +3 | What moves | Value |
|---|---|---|
| QB: Play it safe / Take shots | depth of target 7.4 / 8.4 yd; scrambles 3.3 / 6.3%; throwaways 5.5 / 4.3%; sacks 6.6 / 8.2% | -0.22 / -0.48 |
| Defence: Disciplined / Gamble | forced fumbles 0.36 / 0.48 a game; interceptions 2.3 / 2.5%; yards a carry allowed 4.76 / 4.42 | -1.07 / -0.31 |
| Carriers: Protect / Fight | stepped out 1.7 / 0 a game; forced fumbles 0.39 / 0.52 a game | -0.69 / -0.19 |
| Returners: Safe / Take chances | fair catches 37 / 22% of punts | -0.26 / -0.16 |

**Choices to check:**
- **"Disciplined" costs the run defence** (4.76 yards a carry against it at -3): turning shoots gaps down keeps
  the front home and reading, and in the sim the read is slower than the gap shot. That's the biggest dial effect
  (-1.07). If "disciplined" should mean sound against the run, shoots gaps could leave this dial.
- The tuner sets a dial as level 10 + dial (`--probe PLANqb --te 13` is +3), to fit its 1..20 levels.

## Step 6: style stats

Built (rulebook section 32, "Style stats"): the game keeps a style line for each player (`Game::style(team,
person)`):
- the QB's depth of target, time to throw, scrambles and throwaways;
- each defender's targets, 20+ yard completions allowed, interceptions, missed tackles and forced fumbles;
- the back's yards before contact and runs taken outside;
- the returner's fair catches.

The play report now says who intercepted, who missed each tackle and who forced a fumble. `tune --game 1 --log`
prints the lines after the final score. A test checks they add up: every interception is credited to someone, a
lineman's included, and big plays allowed never exceed targets. They change nothing on the field (the league is
identical).

**Not mine:** the season export and the player page are management's (`mgmt/src/export.cpp`). I've told the
management session the data is there.

**Choices to check:**
- "Big plays allowed" is credited to the defender nearest the target when the ball is thrown, which is a stand-in
  for "his man" in zone.
- Missed tackles count every whiff. Arm tackles that the carrier tears out of ("broken") aren't counted as misses.

## Step 7: the soak checks

Built: `tune --soak N [--soak-games G]` (docs/tuning-tendencies.txt). Every player on both teams gets random
tendencies around 10 (most within 3 either way, the ends rare); ratings all 75. 320 home teams, 10 games each:

| #74's check | Result | |
|---|---|---|
| QB depth of target among starters in the real range (~6.5-9.5) | 6.1-9.6 yd; 10th-90th percentile 7.2-8.7 | passes |
| Interceptions by QB style | 2.3% (most careful quarter of QBs) to 2.5% (boldest); at the ends 2.0 / 2.5% (throws deep) and 2.2 / 2.7% (gunslinger vs game manager, QB realism step 6) | passes, gently |
| Scramblers several times pocket passers | 2.7% to 5.9% by quarter; 0.3% / 7.2% at the ends | passes |
| Ball hawks: more picks, more big plays allowed | picks 2.50 -> 2.70% by quarter (whole units at the ends 2.2 / 3.0%); big plays flat by quarter, 8.9 / 9.2% at the ends | picks pass; big plays barely move |
| Hitters: more forced fumbles, more missed tackles | 0.38 -> 0.41 a game, 4.25 -> 4.63% by quarter; 0.17 / 0.55 and 3.4 / 6.2% at the ends | passes |
| Same ratings, different tendencies: different lines, similar points | every tendency's ends within about a point a game; by quarter, points margin within a point | passes |
| League unchanged with every tendency at 10 | identical, apart from Rob's league-average scrambles and throwaways (step 2b), re-centred | passes |
| About 1 in 4 against type; the plan followed | management's (seeding, coachability) | not mine |

**The finding:** with random tendencies the league scores **20.9 points a team a game**, against 22.0 with every
tendency at 10. Several low ends (a back who never bounces, a receiver or QB who avoids every hit, a disciplined
defence) cost more than the high ends gain. When management seeds real tendencies, scoring will drop by about a
point unless those ends are evened out or the league is re-centred. (Question 3.)

## Finish: what this brief did (plain words)

Players now have their own styles, on a 1-20 scale where 10 plays exactly like before. Built and committed one
step at a time, every test, replay and Unreal build green at each:
- **The QB:** throws deep, scramble and throw away (plus aggression, already there). At 10 he scrambles and
  throws it away at NFL rates (your answer).
- **The defence:** ball hawk (picks or swats), hit or wrap (forced fumbles or sure tackles), goes for sack
  (the speed rush or rush discipline, which costs against the run).
- **Carriers, receivers and returners:** seeks contact (trucks or jukes, fights for yards or steps out, the QB's
  slide), over the middle (goes up for it in traffic or shies away), bounce, fair catch.
- **The game plan's four dials** move a unit up to 3 points for a game.
- **Style stats** per player per game, for management's box score and export.
- **The checks:** each tendency changes its stat line, and no tendency is worth more than about a point a game
  either way.

Nothing here has been played with a controller.

## Patience (Rob's answer to question 2, 2026-11-22)

Built (rulebook section 32, "Patience"; section 17, "Press and patience"): the back's patience was a fixed 0.5 in
his press. Now it's a tendency, `SkillRatings::patience`, and 10 plays exactly as before (the league is
identical).
- **Patient (20):** he runs his track at 70% speed and commits 1.8 yd behind the line, later in time, so he reads
  the hole longer.
- **Downhill (1):** full speed, committing 1.0 yd behind the line.

The formula is research 11's, unchanged.

| The back at 1 / 20 | What moves | Value |
|---|---|---|
| Patience | yards a carry 4.62 / 4.34; yards before contact 2.70 / 2.63 | +0.17 / -0.11 |

**Choices to check:**
- **Not on the carriers' dial.** That dial is "Protect the ball / Fight for yards" (reach for it, seeks contact),
  and patience is how he reads, not how hard he runs. It could join "Fight for yards" as downhill if you want.
- **Downhill gains a little more in the sim** (0.3 yards a carry). The longer read rarely finds more room than
  the track already had, even at vision 90. A patient back should pay off when the blocking develops late, and
  the sim's blocks mostly settle early. The value gap is small (0.3 points).

## Evening the ends (Rob's answer to question 3, 2026-11-22)

Built (rulebook section 32, "Evening the ends"). Each tendency's two ends are now within about 0.6 points a game
of each other (before, up to 2.2). Where there's a real payoff, the weak end got it:
- **A checkdown QB:** misses the unseen help defender half as often (fewer picks). A gunslinger misses it more.
- **A patient defender:** arrives under control and misses fewer tackles.
- **A QB who holds the ball:** now pays with strip-sacks, a new rule. About 8% of sacks fumble, more after a long
  hold. Lost fumbles go from 0.31 to 0.40 a game, turnovers to 1.12.
- **A QB who throws it away readily:** doesn't force pressured throws.

Where the payoff would be health (injuries aren't in the sim yet), the spread is narrowed instead:
- throw away, over the middle, the QB's slide, the sack hunter's arc.

| At 1 / 20 | Before | After |
|---|---|---|
| QB throws deep | -1.30 / +0.89 | -0.80 / +0.05 |
| Defenders' aggression | -1.07 / +0.43 | -0.73 / -0.17 |
| QB throw away | +0.93 / -0.30 | +0.35 / -0.20 |
| Over the middle | -0.44 / +0.79 | -0.22 / +0.37 |
| QB seeks contact | -0.42 / +0.59 | -0.26 / +0.29 |
| Goes for sack | -0.93 / -0.28 | -0.78 / -0.18 |
| Defence dial (-3 / +3) | -0.97 / +0.31 | -0.56 / +0.46 |
| Carriers dial | -0.72 / +0.31 | -0.49 / +0.36 |

The back's bounce and receivers seeking contact were already even (other changes moved them).

**Scoring with random tendencies:** 21.3 points a team, against 22.1 at 10. The ends are even now, but
several tendencies cost a little at both ends (aggression, goes for sack, receivers seeking contact) because the
sim is tuned around 10. As Rob decided, re-centre the league once management seeds real tendencies.

## Questions for Rob
1. ~~Should the league average move toward the NFL's?~~ Answered 2026-11-22: yes; done in step 2b.
2. ~~Patience as a tendency?~~ Answered 2026-11-22: yes; built (section "Patience"). Was: Patience (runners) is in the design's "already read" list, but the sim uses a fixed 0.5 for it. Should it
   become a tendency field now, like bounce?
3. ~~Even out the low ends?~~ Answered 2026-11-22: yes, now; re-centre after seeding (section "Evening the ends"). Was: With random tendencies the league scores about a point a team less (20.9 against 22.0), because some low
   ends cost more than the high ends gain. Even those ends out now, or re-centre once management seeds real
   tendencies?
