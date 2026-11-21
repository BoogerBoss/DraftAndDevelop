# The #34 fix pass: choices made without asking

_Sim session, 2026-11-20. The brief (docs/handoffs/sim-34-fix-pass.md) said to work through the fix pass without
stopping: each row is a question that came up, the choice made and why. Rob can overrule any of them; the review is
docs/handoffs/sim-34-review.md. Rulebook section 31 lists every rule the pass changed._

## Tools

| # | Question | Choice | Why |
|---|---|---|---|
| T1 | How to iterate without a 40-minute grid each try | `tune --impact N --engine full --probe IDS --levels L` plays the named slots (plus single-rating probes QBacc, QBdec, QBarm, QBpkt) at the given levels and prints the margin with the test team's stats; `--diag` adds per-play numbers (sack rate, completion, interceptions, separation at the throw, contested, broken up, the QB's blind throws). Writes nothing. | A probe of 4 slots x 2 levels at 2,000 games is ~5 minutes; the grid after each step stays the measure that counts. |

## Step 1: the quarterback

| # | Question | Choice | Why |
|---|---|---|---|
| Q1 | What the brief's "pocket ratings" are in the sim | A new sim rating, `QbRatings::pocket` (pocket presence), split out of decisions; management's `pocket_presence` feeds it (integration notes section 2 already mapped it into decisions). Default 80 like the other QB ratings; tires and lapses with decisions. | The pocket code (sacks, stepping up) used decisions as a stand-in "until the QB's split ratings exist"; the brief asks pocket ratings to move sacks. |
| Q2 | Why decisions moved nothing | Measured: receivers are ~6 yards from the nearest defender when the ball goes and 0.3% of throws go into a window under a yard, so choosing windows better barely changes the result; and decisions didn't touch interceptions at all (2.2% at 30, 75 and 99). | `--diag`. Separation itself is step 2. |
| Q3 | How decisions should cost a poor QB | **Not seeing the help:** a step is blind with chance 2 x (1 - decisions)^2 (12.5% at 75, 32% at 60, none at 99); he misses the defender nearest each throwing lane (not the receiver's own man) and judges windows without him. Thrown into him, that man was reading his eyes: if he can reach the lane before the ball passes, a quarter of those are picked and a quarter knocked down. | Real interceptions mostly come from a robber, hook dropper or safety the QB didn't see; real interception rates are mostly the QB's (about 1.5% for the best to 3.5-4% for the worst). Two earlier tries (the second-nearest man to the first read's catch spot; an x4 pick chance only when he happened to get there) landed 7 m from the throw and changed nothing. |
| Q4 | The league's interception rate after Q3 | The other three interception chances (defender at the ball first, the swipe at the catch, the tipped ball) x0.75. | Keeps the league at ~2.4% of attempts (NFL ~2.3); the spread now comes from the QB: 3.9% at decisions 60, 2.4% at 75, 1.8% at 99. |
| Q5 | Judging error | Spread 0.7 + 1.6 x (0.75 - decisions), at least 0.25 (unchanged at 75; 0.32 at 99, 0.94 at 60). | Same average QB; a wider gap between good and poor reads. |
| Q6 | Accuracy | (a) Its placement-error share is 0.37 x e^(-4.5 x (accuracy - 0.75)): unchanged at 75, 0.12 at 99 (was 0.13), 0.73 at 60 (was 0.52). (b) Ball placement: he leads it to the receiver's far side from the nearest defender at the catch, up to 0.3 m at 75 and 0.6 m at 99. | (a) makes a poor passer clearly poor; (b) is what "accuracy" means beyond hitting the target - it gives the top of the scale something (the old curve was nearly flat above 90). |
| Q7 | Pocket presence | Slips a sack 0.15 + 0.6 x (pocket - 0.75) (0.29 at 99, 0.06 at 60); the "man in his face" accuracy penalty x(1.6 - 1.2 x (pocket - 0.75)); gets rid of it sooner under pressure (throwaway distance 1.6 + 1.2 x (pocket - 0.75) m); steps up sooner. Sacks: 7.6% of dropbacks at 60, 7.0% at 75, 6.0% at 99. | Real sack rates are largely the QB's. A first version that also made him feel the rush earlier made him throw earlier into worse options (yards per attempt fell); dropped. |
| Q8 | Arm | Unchanged (a 99 arm +0.3 points, a 60 arm -1.4). | Arm already sets ball speed; real arm strength is worth less than accuracy and decisions. |
| Q9 | Tests that broke | Three seed-sensitive tests (one play's line dice at 0.6 s; a scramble count of 9 vs 9; deep catches over 142 throws) now check across more seeds or plays; no threshold was lowered. The blind roll is skipped at decisions 100 so perfect-reader tests keep their random stream. | The new roll shifts the play's random stream; those tests were checking one draw. |

## Step 2: separation (receivers and the secondary)

| # | Question | Choice | Why |
|---|---|---|---|
| S1 | Why receivers and corners mattered so little | Measured (`--diag`): the outside receivers get 8.5% and 13.7% of the targets (an NFL WR1 gets 23-27%; the sim's slots and back take 78%), and a receiver's separation when targeted didn't move with his ratings (5.2 yd at 60 and at 99). A corner was the nearest man on only ~7% of throws. | One player's ratings reached few throws, and barely changed those. |
| S2 | The QB playing to his receivers | The read side leans to the side of the better receiver (2.5 x (quality - 0.75)); the window bar is 1.2 x (quality - 0.75) m lower for a better receiver (quality: mean of route running, release, speed, hands, ball skills). | Real offences feed their best receiver and real QBs throw him open into tight windows. A 99 WR1's share of throws went from 10.5% to ~15%. |
| S3 | Should the QB also read away from a good corner before the snap? | No (tried, removed). | With even receivers, reading away from him cost the offence nothing and left a 99 corner worth nothing (+0.0). He has to be beaten in the window instead. |
| S4 | Contested catches | The receiver's ball skills now fight the defender's: the contest penalty -0.35 x (his ball skills - 0.75), the closest defender's breakup x(1 - 1.2 x (his ball skills - 0.75)). | They only counted the defender's before; real contested-catch rates are mostly the receiver's (~30% poor to ~60% elite). |
| S5 | Route running and release | Route running x16 ticks on the cover man's reaction (was x6) and it forces the bucket step (+0.6 x (route - 0.75)); release x0.4 against the press jam (was x0.2). | A great route runner should beat man coverage at the break; release should beat press. |
| S6 | The cover man | Hip turn 33 - 36 x (man coverage - 0.75) ticks (42 / 33 / 24 at 60 / 75 / 99; was 36 / 33 / 28); break reaction 5.5 - 24 x (anticipation - 0.75); the bucket step - 1.0 x (man coverage - 0.75); every defender's reaction lag 5.5 - 16 x (anticipation - 0.75) ticks (8 / 5.5 / 1.7). All unchanged at 75. | The old ranges were narrow; the same average defender, a wider gap. A 99 corner covering: 59.8% complete, 6.5 yards a target (68.6% and 8.5 at 60). |
| S7 | The corner's watch item | Left short (logged for Rob): a corner is the nearest man on ~7% of throws, because the sim's concepts throw mostly to the slots and the back; even a big per-throw effect is small a game. Fixing the target distribution (outside receivers ~40% of targets in the NFL, ~22% here) means retuning the read design for every concept - beyond a fix pass that changes how a position's ratings are used. | The brief: "if one can't be met without breaking realistic play, stop, log why and leave it for Rob." |

## Step 2b: where the passes go (Rob approved S7, addendum 2026-11-20)

| # | Question | Choice | Why |
|---|---|---|---|
| B1 | The real shares (sourced) | Wide receivers ~59.5% of targets (57.9% in 2025), tight ends ~20-24%, backs ~18-20% (CBS Sports); ~42% of receivers' targets from the slot (PFF 2016 routes, Yahoo Sports slot target rate), so outside receivers ~35-40%; top WR1s 23-30% (Jefferson 29.8%, London 28.3% in 2024). Written in rulebook section 31. | Pro Football Reference blocks automated reads and the FantasyPros tables render in JavaScript, so no league table was summed by hand; the figures are the published ones. |
| B2 | Why the left #1 drew a third of the right #1's targets | The nickel package always put its linebacker on the right and the nickel corner left (the packages commit), so the QB read right 60-70% of the time. Fixed: the linebacker goes over an in-line tight end, away from a flexed one, and by the play's seed with none. | A real nickel corner aligns over the slot; the linebacker over the tight end. |
| B3 | How to move targets outside | A new concept, **outs** (both #1s on 7-yard outs as the first read, seams holding the safeties), and the call mix: the concepts whose first reads are outside receivers (slant-flat, smash, outs) count twice in the pools, four verticals only on long distances. | Retiming existing reads moved nothing: most concepts use the outside receivers as deep clear-outs, and the deep window bar rarely passes. The playbook had no outside intermediate-route concept. |
| B4 | The back's share | The checkdown waits 1.5 s after the set (was 1.1). | 26% -> 22%; lower and outside receivers lose throws to sacks. |
| B5 | Tried and dropped | A 1.2 m window bar for 20+ air yards (sacks 1.9, interceptions 1.05); a slower closing speed for a defender trailing a deep receiver (opened the seams, not the outside; sacks 2.0). | League averages out of range. |
| B6 | Result | Outside 34% (NFL ~36%), slots and tight ends 44% (~45%), the back 22% (~19%); a 99 WR1 draws 23%; corners are the nearest man on ~14% of throws (was 7%). League 21.1 points, 66.9%, 7.07 a pass, 2.69 sacks. | Close to the real split; the back stays a little high (the concepts still read him as the flat in mesh and smash). |
| B7 | A 99 tight end vs a 60 one (addendum point 2) | The tight end became a player (`Team::tight_end`, `kPersonTE`): he plays the tight end's slot in every personnel with one. The grid's TE cell sets his receiving ratings and his blocking (`te_block`). Watch item: a 99 TE beats a 60 one by more than a point a game. | Before, whichever of receivers 1 / 2 stood at tight end was "the tight end", so no tight end could be rated: the TE cell only moved the shared blocking ratings. Management needs a TE1 slot (integration notes 3.10). |
| B8 | Out route depth | 7 yards (was 10; nothing ran it before outs). | At 10 yards the outs' windows rarely passed and the back took 36% of the concept's throws. |
| B9 | Ball tracking | x2.2 on the deep penalties (was x1.6). | A seed-sensitive test showed it at its edge after the concept change; receivers' ratings should matter more anyway (step 2's aim). |

## Step 3: the back

| # | Question | Choice | Why |
|---|---|---|---|
| R1 | Where a 99 back's +4.0 came from | Probed by group: power (break tackle, trucking, balance) +2.0, speed +1.3, elusiveness +0.5, vision and receiving ~0. | `--probe HBspd,HBelu,HBpow,HBvis,HBrec`. |
| R2 | "Soften the elusiveness curve, give tacklers more weight" | Every carrier term in the tackling model (the miss, the wrap, the grip resolving, balance, the spin out, the juke's burst, his strength through contact) x0.4, every tackler term x1.3, both around 75. | Even ratings play the same (the tackling tuner is unchanged at 75); a great back's edge and a poor tackler's weakness shrink, a sure tackler counts more. |
| R3 | Trucking's push on the pile | Unchanged. | A test checks that trucking alone moves the pile; the brief named broken tackles and elusiveness. |
| R4 | His speed | Unchanged. | Speed is the one physical rating every player shares; slowing only ball carriers would be a special case. It's now most of a 99 back's value (+1.35 of ~+2.2). Logged for Rob. |

## Step 4: the line

| # | Question | Choice | Why |
|---|---|---|---|
| L1 | Where the end's value came from | Single ratings at 99: strength +3.6 (4.3 sacks a game), technique +1.4, footwork +1.1, finesse +0.8, speed +0.6, power +0.4. The one-on-one drill was a cliff (one tier: 25% -> 70% rusher wins). | `--probe LEspd,LEfin,LEpow,LEtec,LEstr,LEfoot`; new `--linedrill`. |
| L2 | The counter | Technique and the move's skill weigh the same (0.8 each around 75). | It was 0.45 x technique against 1.2 x skill: a 99 rusher hit the 5% floor. Alone it lifted a 99 LT to +2.2 but left the end at +5.7 - the counter wasn't his main edge. |
| L3 | Flatten the curve | Line play reads ratings at 75 + 0.6 x (rating - 75); strength's force 300 N a unit (was 650). Same at 75. | The brief: elite blockers keep winning more, and it should bring the ends down. In a push even a small force edge wins nearly every rep, and a pass blocker only stalls, so the curve's steepness favoured the rusher. |
| L4 | Help where it's needed | The chip and the full slide follow the mismatch (each edge's rush average over his tackle's block average), not a rating of 85+. | Real offences help the weak matchup; that's what caps an elite end and makes a great tackle valuable - the help goes elsewhere. |
| L5 | What the default profiles do | Not changed: tackles are slow (speed 50) and ends strong-ish (strength 70); the flattening pulls those toward 75 too, which shifted sacks at even teams (2.72 -> 2.9). | Ratings and profiles are management's; the sim changes how it reads them. |
| L6 | Calibrating sacks back | The QB's slip chance at arm's reach 0.15 -> 0.19 (the break-sack stand-in 0.5 -> 0.7). The counter's base (0.3375) was tried at 0.30 and 0.38: sacks didn't move monotonically (2.88 / 3.09; the line's chaos), so it stays. | A league-level knob that doesn't change how any rating spreads. Sacks 2.76. |
| L7 | Holding | Discipline isn't flattened. | A test caught a 100-discipline blocker holding: holding is about him, not the win curve. |
| L8 | Fast mode | Not re-checked here: the line calibration it relies on (section 29) was made on the old line. | Rob deferred fast mode's retest to backlog #46; noted for it. |

## Round 2 (Rob's answers, 2026-11-20)

| # | Question | Choice | Why |
|---|---|---|---|
| R2-1 | The back's speed | Left alone. | Rob: breakaway runs are real; close the gap from the receivers' side. |
| R2-2 | Why WR2 (the right #1) gained so little | The designed-side concepts (dagger left, mesh right) always gave the left #1 the deep dig and first read. Now a designed concept is mirrored - routes and read - to the other side's #1 when he's the better receiver by more than 0.05 of quality. | A 99 WR2 went from +0.4 to +1.3-1.4. Real coordinators flip a concept to feature their star. |
| R2-3 | Short routes using the receiver's ratings | On a short throw (under 15 m) the contest shrinks with the receiver's route running (x(1 - 2.5 x (route - 0.75))); he catches it in stride (the catch's speed cost x(1 - 2.5 x (route - 0.75))). | Rob: yards after the catch and the catch window should use his ratings. |
| R2-4 | The cover man's side of the window | Symmetric: the closest defender's man coverage grows the contest (x(1 + 3.0 x (man coverage - 0.75))), on any throw. | Otherwise the receivers' gain was the corners' loss; real elite corners close windows. CB1 rose to +1.5-1.6. |
| R2-5 | The line | Ratings above 75 read at 75 + 0.6 x (r - 75), below 75 at full spread. | Rob: elite linemen stop pulling away, a poor one stays costly (a 60 LT -2.6 again). |

## Round 3 (Rob, 2026-11-21: the tight end and the right tackle)

| # | Question | Choice | Why |
|---|---|---|---|
| R3-1 | How much of the short-route window a tight end gets | 0.5 of the route runner's part of the window and of the in-stride catch, for an in-line, flexed or wing tight end. | Rob: fully for wide receivers, less for the tight end. It moved a 99 tight end only about 0.2 (+3.46 -> +3.25, 3,000 games). |
| R3-2 | Where the tight end's value really comes from | Probed: receiving +3.37, blocking +0.04, speed alone +2.38. | A 75 tight end has speed 70, as do the linebackers who cover him; the grid's 99 tight end has speed 99. Reported to Rob, not changed (the grid's method sets every rating in the slot). |
| R3-3 | Why the right tackle mattered less | On a pass the back always lined up on the QB's right, so the right side had a pickup and a chip next to it; and a defender in the middle counted as a left-side threat, tipping the slide left (57%). The left end drew 25% more pressure than the right on even teams. | Measured with `--diag` (new: slide, protection and pressure by side). |
| R3-4 | The fix | The back lines up away from the tight end (10 personnel: by the seed); a threat within half a yard of the middle counts for neither side; a tie with the Mike in the middle slides away from the back (he has the man side). | Even teams after: pressure from each end 2.3% / 2.4% of dropbacks, a 60 LT / RT 4.16 / 4.18 sacks a game, a 99 LT / RT +0.71 / +0.46 (gap within the noise). |
| R3-5 | Tackles still under the guards | Not changed: a 99 tackle doesn't lower sacks (3.07 against 3.00). Each end makes only about 2.5% of dropbacks' pressure against 17% from the two tackles inside, so a great tackle has little to stop. | That's line play beyond this round; reported. |

## The back (Rob, 2026-11-21: small in the middle, big at the top)

| # | Question | Choice | Why |
|---|---|---|---|
| B-1 | Undo step 3 | The carrier's share back to 1.0; the tackler's 1.3 left alone. | Rob. Measured with it back: a 99 back +2.32, 4.38 a carry against 3.98 (+0.40). |
| B-2 | Why a 60-elusiveness back ran better than a 75 | The AI's move menu was a switch (elusiveness at least break tackle: mostly jukes, else mostly trucks), and the power menu was worth 0.28 yd a carry more at even ratings: one point less elusiveness gained +0.81 a game. Neither a bigger juke miss bonus (0.12 -> 0.45), a longer juked-out recovery nor a straighter juke closed it. | `--probe HBelu --levels 74`; the tackling drill (a 99-elusive back beat 34% of tacklers against 29% and gained no more after contact). |
| B-3 | The move mix | One mix for every carrier: juke 0.45, spin 0.1, stiff-arm 0.3, truck 0.15 - each rating helps only its own moves. | Juke 0.5 / truck 0.1 made the back flat at the top (+2.29 / -2.77, elusiveness +0.29); truck 0.3 / stiff-arm 0.3 had the right shape (-1.92 / +1.80, elusiveness +0.86) but ran 11 personnel 0.85 yd a carry over 12 against Cover 3 (the test's guard on that known shortfall is 0.7). This mix: elusiveness -0.21 / +0.93, power -0.86 / +1.43, the 11-12 gap 0.60. |
| B-4 | Gang tackling | Tried, not kept: each free tackler within 3 m took 0.06 off the miss and added 0.06 to the wrap. | It cut a 99 back (+2.32 -> +1.79) and left a 60 back alone (-2.45): the opposite of Rob's shape. With the move mix fixed, the elite back is +0.35 to +0.45 a carry without it. |
| B-5 | Usage: the share | The starter's planned share from his stamina: 62% + 1.2 points a stamina point over 75, 35-95%; or `Team::rb_share` (management). | Rob: carries follow the depth chart and stamina; a bell cow is allowed. 12 games: stamina 99 took 90% of snaps / 92% of carries, stamina 60 44%. |
| B-6 | Usage: the third-down back | On 3rd and 5+, the bench back if his pass-down score (0.4 hands + 0.3 routes + 0.3 blocking) beats the starter's by 3+ and he's above 72 energy; or `Team::third_down_back`. | Rob's third-down roles. The sim has one bench back, so one pass-down back. |
| B-7 | Usage: wear | `PlayerLoad::carries` and `catches` per man; the odds are management's (#32). | Rob: more carries, more wear and injury risk, as odds - the injury model is management's. |
| B-8 | The defence adjusts | The call sheet's single-high share rises with the run threat (the back's ratings, then this game's yards a carry), by situation and the coordinator (rulebook 12). | Rob's item 4. 30 games: single-high 65% against a 95 back, 52% at 75, 35% at 55; runs against single-high 4.70 a carry, two-high 4.92. |
| B-9 | Returns | Not solved. Step 3 wasn't the cause (returns didn't move with the carrier share back). Tried and reverted: a lighter ball (0.95 -> 0.98 of his speed) and a faster default returner (88 -> 94): 40+ kick returns 7.5-9% (NFL 4.2%), punt-return touchdowns 3-3.7% (1.8%), still no kick-return touchdown. 71% of 40+ kick returns end with a coverer level or in front (an angle), not from behind. | The coverage's angles and lanes need their own look. |
| B-10 | Seed-sensitive tests | The vision test 600 -> 3,000 runs (at 600 its noise was 0.35 yd; the effect is +0.41); the core test replays each kickoff 10 times; the coordinator test 3,000 kickoffs. | Never loosened: at the larger samples each passes with room (the core +1.30 yd, the coordinator +0.58). |
| B-11 | The watch items | "A 99 back below a 99 WR" replaced by Rob's item: under half the QB, an average back within a point of a replacement (the 60 cell read at 68 on a line - the bench back is 7 under), a 99 back over +1.0; back against WR reported. The corners and the kicker are reported, not judged (Rob). | The generator judges it. |

## Round 4 (Rob, 2026-11-21: elite profiles, the pressure split, a real bench back)

| # | Question | Choice | Why |
|---|---|---|---|
| R4-1 | Which ratings a profile caps | Speed only (skill players' and linemen's); skills go to the level. Strength, the QB, kickers and special teamers keep the level. | The research found sourced tiers only for speed (combine 40s; Next Gen Stats publishes ball-carrier leaderboards only). |
| R4-2 | The tiers | Elite = the research's estimate (about the prospect mean less 1 SD), average starter = "played 5+ games" mean, backup = the prospect mean (docs/research/position-profiles-and-pressure.md A3, marked estimate there). 99 -> elite, 60 -> backup, 75 the sim's default, straight lines between. | Rob: a slot only to its position's elite profile. The 60 level as a backup's physicals is my choice. |
| R4-3 | 40 time to sim speed | Top speed moves by v x (the 40's gap) / (the average 40 - 0.9 s); 0.02 m/s a point (skill 7.8 + 2u, lineman 5.5 + 2u). | A flying-40 approximation; the sim's own speed scale stays. The table is in rulebook 31, round 4 (backlog #57's first numbers). |
| R4-4 | The safety on a star tight end | Cover 1 only (its box safety is the robber, free to take him), by the tight end's speed + routes + hands over 75 and the coordinator's play calling. | Rob: a coordinator choice, like the box. In other calls the safeties have deep jobs. |
| R4-5 | The bench back | Skills 68, speed 63. | The sim's backups are the starter less 7 (`backup_of`); speed from the backup tier. |
| R4-6 | The pressure split: what was wrong | Interior rushers won 27.6% of rushes within 2.5 s (ESPN ~10%); blitzers made ~38% of sacks (NFL ~12%), mostly when their pickup never got hands on them; ends made ~34% (NFL ~58%). The old "pressure" counted the first rusher within 2 yd, so a tackle driving his guard back into the QB counted. | `--diag` now reports the real sacker, win rates within 2.5 s, double teams and pickups. |
| R4-7 | The interior grip | Interior pass-pro hands 1.6 x as hard to tear free from: interior wins 27.6% -> 9.5%. | Matches the sourced rate; sacks 2.9 -> 2.56 a game (in range). |
| R4-8 | Tried and reverted | An interior anchor (base x1.3): no effect. A firm interior set (no retreat past 2 yd): sacks 7.4% -> 8.9-13.9% of dropbacks, interior sacks 44-60%. A 3-yard pressure count: interior 65% of pressures. | Logged. |
| R4-9 | The back's pickup ratings | His blocking sets them ((break tackle + blocking) / 2 + 5, blocking + 5). | His blocking rating wasn't used; Rob's third-down roles include pass blocking. It barely moved blitz sacks (32.7% -> 31.5%): the pickups that fail mostly never reach the blitzer. |
| R4-10 | Not done | The pickups' timing (28% of sacks are a blitzer whose pickup never touched him) and the ends' conversion of their wins. | A line-play job of its own: the next step for the split. |
| R4-11 | Rob: the safety on a star TE should be a play call, Cover 1 variants (2026-11-21) | Replaces R4-4: Cover 1 Robber (the safety robs, a linebacker has the man) and Cover 1 Rat (the linebacker is the rat at 6 yd, the safety has the tight end, or the back with none) as named calls. Rat on 35% of Cover 1 calls, leaning on the matchup against the same matchup between two average teams and the coordinator's play calling. | Rob named both variants. The 35% base and the lean are mine (no sourced usage split between Robber and Rat). Rob: many more variants for every defensive call are to come. |
