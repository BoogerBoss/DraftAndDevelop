# Play-action, trick plays and disguise: what the evidence says

_Research note for #98 point 1 / 1b (the belief model). 2026-11-29. Tags: **[D]** data (public analytics, tracking
or play-by-play), **[C]** coaching consensus, **[E]** my estimate or inference. Several original analytics pages are
now dead (404, paywall or blocked); where a finding is known only through secondary reporting it says so. Real-league
names are only in the links._

---

## Q1. What drives play-action success

### Run volume, run success and run rate do not set it up
- **[D] Team rushing success and rushing volume don't predict play-action success.** Ben Baldwin, "Rushing Success
  and Play-Action Passing" (Football Outsiders, 2018): across team-seasons, play-action success rate and yards per
  attempt gain showed essentially no correlation with rush attempts or rushing success rate. The original page is now
  404; findings as reproduced by [Weekly Spiral 2021](https://weeklyspiral.com/2021/10/29/play-action-passing-is-the-best-play-in-football)
  and [inkl](https://www.inkl.com/news/play-action-is-a-cheat-code-for-nfl-offenses-so-why-aren-t-they-using-it-more).
  Baldwin's follow-up work (nflscrapR-era) found the same within games: play-action on the first snap is about as
  good as after a string of runs. Corroborated by [Sports Info Solutions](https://www.sportsinfosolutions.com/?p=784):
  correlation between a team's positive-play rate rushing and passing (including play-action) is close to zero.
- **[D] Linebackers don't stop biting as play-action is repeated within a game.** Josh Hermsmeyer, FiveThirtyEight,
  ["Can NFL coaches overuse play-action? They haven't yet"](https://fivethirtyeight.com/features/can-nfl-coaches-overuse-play-action-they-havent-yet)
  (Next Gen Stats tracking, 91 games, 1,235 plays): the middle linebacker's **wasted distance** (ground travelled
  toward the run fake) was flat across the 1st to the 11th play-action call of a game (R² = 0.0018, p = 0.58; later
  bins under 20 plays each). League play-action volume rose about 28 % over a decade with no sign of efficiency loss.
  Usage went from about 18 % of dropbacks (2016) to about 24 % (2018) with no decline in value.
- **[D] Play-action gains only on throws downfield.** Same Hermsmeyer work: play-action beats a straight dropback only
  when the ball travels about **8+ air yards**. On short throws its advantage is about nil.
- **[C] Rebuttals.** Coaches and "establish the run" writers argue the run **threat** matters: personnel, formation
  and the defence's need to fit the run on early downs, not yards gained. The analytics side mostly agrees: what
  matters is what the defence must respect **on this snap**, not the box score. Remaining critiques: team-level
  correlations can hide player-level effects, and good play-action teams pick their spots (selection bias). No public
  study shows a meaningful positive run-volume effect.
- **[D] Biting is a player trait tied to run aggression.** A 2022 tracking-data study in the *Journal of Quantitative
  Analysis in Sports* ([doi 10.1515/jqas-2022-0091](https://doi.org/10.1515/jqas-2022-0091); authorship as reported
  in a search summary, not checked) found that for most linebackers there's a **trade-off** between being aggressive
  against the run and being discerning on play-action. The same defender who triggers fast on runs bites hardest on
  fakes.

### What it depends on instead
| Factor | Finding | Tag |
|---|---|---|
| Overall size | Play-action 7.76 vs 6.72 yards per attempt; EPA/play +0.054 vs below zero without it (2025, [PFF via search summary](https://www.pff.com/news/fantasy-football-2026-how-play-action-pre-snap-motion-and-rpo-rates-define-2026-fantasy-value)). Historically +1 to +1.5 yards per attempt. | [D] |
| Down and distance | **No gain on 3rd and long** from under center or shotgun ([Football Outsiders 2018, "Situational Play-Action Passing"](https://www.footballoutsiders.com/stat-analysis/2018/situational-play-action-passing-nfl), now 404; per search summary). The gain is on early downs and short yardage, where the defence must fit the run. | [D] |
| Under center vs shotgun | Under-center pass snaps about 0.11 EPA/play vs 0.04 from shotgun or pistol (since 2021); **almost all the gap is play-action**: straight dropbacks are about equal across alignments ([ESPN, Barnwell](https://www.espn.com/nfl/story/_/id/49956804/offense-center-passing-game-commanders-ravens-eagles-chiefs-giants-raiders)). Over 75 % of under-center dropbacks are play-action vs about 10 % from the gun. Play-action itself: 0.238 EPA/play under center vs 0.205 from the gun (2024, [Gridiron Deep Dive](https://gridirondeepdive.substack.com/p/under-center-vs-shotgun-in-modern)). So under center helps a little, mainly through a fuller fake and the back's mesh. **Re-checked 2026-11-30: the *lift* over a straight dropback is the better measure, and it is much bigger under center.** In 11 personnel (2019), adding play-action under center raised success 47 → 52 % and yards an attempt 6.2 → 8.7 (+2.5); from the shotgun only 50 → 51 % and 6.7 → 7.2 (+0.5) ([Sharp Football](https://www.sharpfootballanalysis.com/analysis/the-best-time-to-utilize-play-action/amp/)). The exception: in heavy personnel (12, 21) shotgun play-action gained (52 → 54 %, 6.6 → 8.6) while under center gained nothing, since the heavy look already sells the run. Shotgun play-action also throws shorter ([Weekly Spiral](https://weeklyspiral.com/2021/10/29/play-action-passing-is-the-best-play-in-football)). | [D] |
| Run concept attached | Outside-zone action draws the most **lateral** linebacker bite (2.29 yards) and third-most vertical (1.07 yards). Also predictive: OL flow, linebacker depth and alignment, box count, yards to go, score, quarter, and **whether the previous play was outside zone** ([Ferraiola, tracking model](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)). Bite over expected relates only weakly to EPA. | [D] |
| Coverage | Play-action raises EPA against **every** coverage family; the smallest gain is two-high man, about +0.05 EPA/play (2022–23, [Shakedown the Numbers](https://shakedownthenumbers.substack.com/p/does-play-action-really-not-work)). Gains are bigger against zone, where the eyes of the underneath defenders are on the backfield; man defenders watch their receiver. Middle-of-field-closed shells show more vertical bite. | [D] |
| Where the ball goes | Throws over the middle carry the most EPA; play-action and RPOs are a main way of opening the middle ([SumerSports](https://sumersports.com/the-zone/hitting-the-hard-shots-why-the-middle-of-the-field-is-the-most-effective-throw-in-football-despite-the-best-quarterbacks-succeeding-elsewhere/)). The classic targets are the window behind linebackers who stepped up (dig, deep cross, post). | [D]/[C] |
| Boots | Effective outside the red zone and in it (one QB 9.0 yards per attempt on non-red-zone boots, [Sharp](https://www.sharpfootballanalysis.com/?p=31937)); no clean league-wide split found. Boots trade a shorter fake for a moving launch point and a half-field read. | [D] weak / [C] |
| Hard vs soft run action | Coaches: the OL must **block it like a run** (low hats, firing off), the back must carry out the mesh, the QB must hide the ball and turn his back. No public study isolates fake quality, but alignment and OL flow are among the top predictors of bite (above). | [C] |
| Pre-snap motion | Motion at the snap +0.08 EPA/play on passes and +0.11 on runs; **+0.12 against man vs +0.04 against zone** ([ESPN Stats & Info](https://www.espn.com/espn/print?id=28170117)). | [D] |

---

## Q2. Defenders' keys and how offences beat them
- **[C] Linebackers key the guards first, then the backfield.** Guard **low hat** (firing out, pads down) = run, and
  the fit comes from backfield flow; guard **high hat** (popping up to pass set) = pass, check the draw and drop. A
  pulling guard who crosses the linebacker's sightline redirects him toward the pull
  ([Glazier, guard keys](https://www.glazierclinics.com/football-coach-resources/free-football-drills-linebacker-four-basic-guard-keys-by-movement),
  [Glazier, 4-2-5](https://www.glazierclinics.com/football-coach-resources/linebacker-run-fits-in-defensive-pass-formations),
  [Coaches Insider](https://coachesinsider.com/football/linebacker-drills-and-defensive-team-drills-article/)).
- **[C] Safeties** read the near tackle or tight end (high hat or low hat), then the QB; a run-fitting safety in a
  single-high shell is the classic play-action target. Corners in man read the receiver, which is why play-action does
  least against man.
- **[C] How offences beat the keys:** the line blocks run (low hats, run-blocking steps, a pulling guard on counter/
  power action), the back carries out the fake through the line, the QB shows the ball, and the target runs through
  the space the keyed defender left. **Hard run action** from heavy personnel on early downs is the best setting.
  RPOs make the conflict real: the defender is right to fit the run and still wrong.
- **[C] In-game defensive adjustments** are mostly the play-caller's: change the fronts and coverage (more two-high,
  more man on early downs), change the linebacker's key (key the back instead of the guard, or "read the tackle for
  high hat"), drop linebacker depth, tell a player to play "pass first" in a situation. Individual players get told
  "trust your key, but get depth on high hat". The tracking data (Q1) says the **reflex bite doesn't shrink with
  repetition**; what changes is the call around it. [E]

---

## Q3. Trick plays
- **[D] Flea-flickers** about +0.30 EPA/play (n = 66); **back and receiver passes** about +0.02 EPA (n = 194), no
  better than a normal pass; trick plays have **much higher variance** than normal plays
  ([Towards Data Science, "Run More Trick Plays"](https://towardsdatascience.com/run-more-trick-plays-d7c4ff0cd813/)).
  The flea-flicker is play-action with a delayed, bigger fake; it inherits play-action's downfield edge.
- **[D] Fake punts are rare and convert well:** about 177 fakes in about 22,000 punts (under 1 %), same source.
  Fakes convert at a **higher rate than normal 4th-down attempts**, especially at 6 or fewer yards to go
  (213 fakes since 2000, regression p = 0.013; [Advanced Football Analytics 2012](http://www.advancedfootballanalytics.com/2012/11/to-fake-or-not-to-fake-fourth-down.html)).
  Fake punt passes on short yardage convert above 50 %. Fake field goals: about +0.06 EPA (small sample), lower than
  fake punts because a failure costs the field goal.
- **[D]/[C] Selection bias is large:** coaches fake mostly after **film shows a weakness** (no safety net on the punt
  return, a rusher who leaves early, a corner who doesn't stay home on reverses). The success data partly measures
  that scouting, not surprise alone.
- **[D] weak / [C] Overuse:** special-teams tricks have become more common and, on average, more successful, but a
  few teams that run many have fallen below average
  ([The 33rd Team](https://www.the33rdteam.com/?p=7711)). The surprise value is real for these rare plays.
- **[C] Trick plays succeed for ordinary reasons:** the receiver is open because the defence flowed, and the
  personnel fit the play ([The Ringer on the Super Bowl LII trick play](https://www.theringer.com/nfl-playoffs/2018/2/9/16992994/philly-special-eagles-patriots-trick-play-super-bowl)).
  Reverses work against **fast-flowing, over-pursuing** defences; coaches assign a backside player (end, corner) to
  stay home for "boot, counter, reverse".
- **[C] When called:** after the offence has shown the base action several times (the reverse off a sweep the
  defence has been flowing hard to), in plus territory, early in the game or after a turnover, and in rivalry or
  underdog games. Once a trick has been on film this season, opponents drill it in the week of practice, so **the
  same trick twice in a season, against teams that have seen it, is much less effective**. [C/E]

---

## Q4. Disguised blitzes and simulated pressures
- **[D] Simulated pressure** (show a blitz, rush four with a second-level rusher, drop a lineman) about −0.022 EPA
  per play allowed, vs real blitzes −0.036 and normal rushes +0.035 (2026 season through 11 weeks; a newspaper
  analysis as reported by [Go Brief](https://gobrief.app/b/en/standard/47126), original not seen). So a sim gets
  most of a blitz's effect while still playing seven in coverage. One 2024 defence ran sims on 36 % of its
  "blitzes" (5th in the league, [Acme Packing Company](https://www.acmepackingcompany.com/2025/3/24/24387774/green-bay-packers-defense-analysis-jeff-hafley-scheme-film-breakdown)).
- **[C] Why sims work against protection:** the protection is set by **who the line and QB think is rushing**
  (Mike ID, slide direction, the back's check). A sim makes the line block a dropper and leaves a lineman-sized gap or
  an unblocked rusher, and makes the QB throw a hot to where the dropping lineman sits. Fronts that put a linebacker
  in a gap the offence must account for force the call.
- **[C] Pre-snap tells offences read:** safety depth and rotation timing, linebacker toes and weight, a defender
  creeping late, the corner's leverage, the "mug" linebackers in the A gaps (who may or may not come). Good disguise
  holds the shell until the snap; late movement costs the defence alignment (more busts).
- **[C]/[E] Repetition:** coordinators build sims off their real pressures and real pressures off their sims
  ("same picture, different answer"). Offences prepare for a defence's **pressure tendencies by down and look** from
  film, which is what makes the "wrong answer" possible. No public data measures in-game conditioning by repetition.
- **[D] Motion reveals coverage:** a corner trailing a motion man across the formation says man; defenders bumping
  over says zone ([arXiv 2602.10784](https://arxiv.org/html/2602.10784v1)). Defences now pass the motion man between
  defenders to keep a man look while playing zone.

---

## Q5. Other things the model may miss
- **[D] Tempo / no huddle:** runs from no-huddle averaged +0.02 EPA vs −0.06 from the huddle (five seasons), largely
  because the defence was stuck in nickel 77 % of the time ([A to Z Sports, citing Fantasy Points Data](https://atozsports.com/nfl/tennessee-titans-news/titans-no-huddle-explosion-hidden-efficiency-hack-rest-nfl-hasnt-caught-onto-yet-a-catch/)).
  Tempo also limits substitution, **disguise and the defensive call** (simpler calls, less rotation). [C]
- **[C] The play-caller vs the player:** most "being fooled" in real games is the **call** (the defence played a
  run-stopping front on a play-action down, or a zero pressure into a max-protect shot), not a player's read. The
  player's bite is fast and mostly reflexive; the call carries the expectation.
- **[C] Crowd noise and communication:** noise hurts the offence's silent-count, line calls (Mike ID, slide) and
  hot adjustments on the road, which is when sims and disguise work best. Noise doesn't help the home offence's fakes.
- **[C]/[E] Fatigue:** tired defenders keep their key but react slower and fit worse; long drives and tempo make the
  bite cost more (a slower recovery after biting) rather than making the bite bigger. No public data isolates this.
- **[C] Bite cost depends on what's behind him:** a bite only matters if the throw goes into the space he left.
  Play-action shots need time (max protection, 7–8 man protection) and the downfield routes.

---

## What the belief model should add or change
1. **Drop run-tally setups for play-action.** Prior runs (count, success, rate) don't raise the bite; ten runs in a row
   should **not** make play-action "very effective". Keep a **weak** effect at most (0–10 % on the fooled time). [D]
2. **Drop "the tenth fake fools almost nobody" for play-action.** The linebacker's bite is flat across a game's
   play-action calls. The fake's first steps are the run's first steps, so the key can't learn it. Repetition decay
   for play-action: very small (cap the reduction at ~10–15 %). [D]
3. **Keep the situation base, but make it the main lever for play-action:** early downs and short yardage = full
   bite; **3rd and long ≈ no gain** (keep that: it matches the data). Add personnel and box count (heavy, under center
   = more), and whether the defence is in a run-first call. [D]
4. **Make the bite a player trait tied to run aggression:** the run-aggressive, fast-triggering linebacker bites
   most (the measured trade-off). Use aggression/commit timing plus play recognition, not belief, as the main
   per-player driver. [D]
5. **Scale the bite by the fake's quality on this snap:** OL blocks run (low hats) vs high hats, back's mesh, QB's
   fake, under center (**a big share**: roughly 4–5× the shotgun's lift in 11 personnel, less in heavy personnel; re-checked 2026-11-30), the run concept (outside zone flow = most lateral bite). Guard high hat should
   shorten linebacker bite sharply even with a good backfield fake. [D]/[C]
6. **Coverage gates the payoff:** man defenders (eyes on their man) barely bite; zone underneath defenders and the
   run-fitting safety bite most. Play-action's value comes on 8+ air-yard throws behind the biters. [D]
7. **Keep the belief tally (situation, film, today, recent snaps) for rare deceptions:** trick plays, fake
   punts/field goals, reverses, sims, disguised shells, and blitz looks. These are where surprise, film and repetition
   do matter. A trick already on film this season should start with a much lower bite. [D]/[C]
8. **Put most in-game adjustment in the play-caller (#97), not the player:** the defence answers play-action with
   calls (two-high, man, a pass-first tag, deeper linebackers, a changed key), which then changes who can be fooled.
   [C]
9. **Fake punts/field goals:** success mostly comes from **a scouted weakness** (no safe call, early rushers). Model it
   as "the opponent's special teams tendency on film" plus surprise, with rarity in the base rate (under 1 % of
   punts). [D]
10. **Sims and disguise:** fool the **protection call and the QB's hot**, not just the reads; strength comes from the
   offence's film tally of that defence's look → pressure history, cut by the line's pre-snap and the QB's coverage
   recognition. Road noise raises protection errors. Tempo cuts the defence's time to disguise. [D]/[C]
11. **Motion reveals coverage**: give the QB a free pre-snap read of man vs zone when motion is used (worth more
   against man), and let the defence counter it with a disguise call. [D]
