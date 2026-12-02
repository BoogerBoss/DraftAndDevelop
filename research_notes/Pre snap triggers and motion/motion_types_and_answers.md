# Pre-snap motion and shifts: types, purposes, timing and defensive answers

Scope: NFL and major-college football, 2015-2026. This file builds on `E:\football\research_notes\Pre-snap reads catalogue\catalogue.md`, which already holds the league-wide motion rates (PFF 37.6% in 2014 up to 63.9% in 2025; motion at the snap 4% in 2017 to 22% in 2023; man 25% / zone 75% on motion plays). Those figures are not repeated here except where needed. Source labels such as "S4" refer to that catalogue's source list.

Most of what is said about motion comes from film writers and coaching blogs rather than primary data. Tracking-data studies so far cover only snap timing and man/zone prediction. No public source measures, for each motion type, what it "creates".

---

## Q1. Motion types: what each creates, what it diagnoses, and its timing

### Takeaway
Motions fall into three groups by timing. Diagnostic motions are set well before the snap, usually cross the formation and are meant to make a defender declare. Effect motions are at or near the snap (jet, fly, orbit, return) and are meant to move eyes and run fits or to give a receiver a free release. Shifts and trades move several players and then require a one-second set, and are meant to make the defence re-declare its strength. The one measured timing figure: from motion start to snap is a median of about 1.7 s, with 95% within 5 s. Jet motion runs reliably longer before the snap than other types.

### Cited Findings
- **Timing, motion start to snap (2022 NFL tracking, plays with motion at the snap).** Motion start is the `man_in_motion` event or, failing that, the first frame at 45% or more of the player's top speed. The distribution is right-skewed: median 17 frames (1.7 s), about 95% within 50 frames (5.0 s). — [Bayesian snap-timing study, arXiv 2502.16313](https://arxiv.org/html/2502.16313v1)
- **Timing by motion cluster.** The same paper clusters motions by type. On the log scale relative to cluster 1, its "motion 3 (jet)" coefficient is +0.560 (95% CI 0.463-0.659), so jet motion takes noticeably longer from start to snap. Cluster 5 is shorter (−0.192, CI −0.335 to −0.049). Back-transformed, exp(0.56) is about 1.75 times the baseline duration (this is my arithmetic, not a figure in the paper). — [arXiv 2502.16313](https://arxiv.org/html/2502.16313v1)
- **QB snap-timing variability.** Mahomes ranks most variable and Daniel Jones least, though credible intervals are wide. Lower timing variability goes with a higher defensive havoc rate. The QB variability random effect correlates with motion rate at r = 0.11, and motion rate correlates with havoc at r = −0.09. — [arXiv 2502.16313](https://arxiv.org/html/2502.16313v1)
- **NGS motion taxonomy.** Next Gen Stats classifies "19 advanced motion types — including jet, orbit, fly, glide and exit". Only those five are named publicly. — [NFL.com NGS 2025 metrics](https://www.nfl.com/news/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season)
- **Jet/fly motion at the snap (run game).** Jet motion on gap runs pulls a defender out of the box, bumps the defence a gap toward the motion, disrupts run fits and gives the offensive line easier blocking angles. — [Wide Zone Warriors, jet motions](https://widezonewarriors.substack.com/p/using-jet-motions-to-open-running) (search snippet; the article is paywalled)
- **Value of motion at the snap.** In 2019, runs with motion at the snap gained 0.11 more EPA per play than runs without it (Seth Walder, ESPN, via The Ringer). — [The Ringer, Jan 2024](https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion)
- **Orbit and orbit-return.** A fast motion that becomes an orbit return behind the QB sells a wide zone handoff (play-action) while a back leaks across the other way. Orbit in run-action draws another defender across the field. — [West Coast Football, 49ers film room wk10](https://westcoastfootball.substack.com/p/49ers-film-room-shanahan-masterclass-week-10); [Niner Noise, orbit return swing](https://ninernoise.com/2018/01/06/49ers-playbook-week-17-orbit-return-swing-pass) (2018, pre-2019 material)
- **Short motion and orbit for free releases.** Short or orbit motion can give receivers and TEs free releases in the passing game "without crossing the football". — search snippet, [West Coast Football 49ers film room 2b](https://westcoastfootball.substack.com/p/49ers-film-room-play-action-sequencing-part-2b)
- **"Ghost" motion (fake jet, the receiver does not get the ball).** On a 49ers opening drive it revealed man coverage and pulled a defender out of the run fit (3-on-3 blocking instead of 3-on-4). On a 4-strong snag concept it drew second-level defenders a gap over, leaving the TE uncovered. — [West Coast Football wk10](https://westcoastfootball.substack.com/p/49ers-film-room-shanahan-masterclass-week-10)
- **Fast TE motion.** Used to sell a run action and make the defence crash the line before a counter-reverse. — [West Coast Football wk10](https://westcoastfootball.substack.com/p/49ers-film-room-shanahan-masterclass-week-10)
- **Backfield motion (exit or empty).** When the RB leaves the backfield, the coverage player on him often adjusts. In one Ravens example, the linebacker "slipped down and blitzed" as the back exited. — [The Ringer](https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion)
- **Motion into the box (receiver joins pass protection).** In man coverage, the defender on that receiver either "blitzes and engages" (adds a rusher, but the receiver can still leak out on a late route or screen) or falls off into low zone help (a "bonus player", though teammates may not expect it). — [Jon Svec, Adjusting to Motion in Man Coverage](https://jonsvec.substack.com/p/adjusting-to-motion-in-man-coverage)
- **Return / yo-yo motion beats SWITCH.** A reader's example: the offence motioned a receiver across and back, and a defence that had switched assignments did not switch back, giving up a TD in a Super Bowl. This is a reader comment, not the author's analysis. — [Svec, comments](https://jonsvec.substack.com/p/adjusting-to-motion-in-man-coverage)
- **Usage by coach.** From 2017 to the time of the ESPN article, Shanahan's 49ers ranked 1st in pre-snap motion (69.1%) and McVay's Rams 8th (46.3%). — [ESPN via search snippet](https://www.espn.com/nfl/story/_/id/32598845/)
- **Team returns.** The 2024 Rams averaged 1.4 more yards per play and had an 8.0-point higher success rate (48.6%) with pre-snap motion. Their 2023 motion rate was 67.6%. — [therams.com](https://therams.com/news/the-rams-pre-snap-motion-always-has-a-distinct-purpose-and-the-stats-support-its-increased-usage-in-2024) (team site, so not independent)
- **Shift versus motion.** A shift is a pre-snap change of position by one or more players that ends in a set. Motion is movement by a single back at the snap. Early offences (the Minnesota shift, the Notre Dame Box) shifted freely until rules required a one-second set. — [Wikipedia, Motion](https://en.wikipedia.org/wiki/Motion_(gridiron_football)) (older history)

### Inferences
- A practical sim taxonomy, combining the catalogue with the above:

| Type | Typical timing | Main effect | What it diagnoses |
|---|---|---|---|
| Across / zip / zoom (cross-formation, set before snap) | Starts 2-5 s before the snap; snap after he settles or in his last steps | Changes strength, creates or breaks bunch and stack | Man/zone (whether a defender travels), safety rotation |
| Short / glide (to a tight split, stack or bunch) | Short, about 1-2 s | Free release, rub or pick, condensed splits | Press vs off; how the defence handles bunches (banjo) |
| Jet / fly (full speed at the snap) | Longer: starts earlier and is snapped as he reaches the tackle | Run-fit stress, edge threat, LB eye candy, a pull of one defender | Who "runs" with him (man), bump of the front |
| Ghost (fake jet) | As jet | Holds or pulls a defender without giving the ball | As jet |
| Orbit (behind the QB) | Starts about 2-3 s before the snap, snapped as he passes behind | Misdirection, play-action sell, swing or screen threat | Linebacker flow discipline |
| Return / yo-yo (out and back) | Longest of the single-player motions | Breaks switch or banjo communication; snap-timing variance | Whether the defence re-declares |
| Exit / empty (RB to WR) | Medium | Removes a run threat and isolates the LB or S on a back | Who covers the back (LB or S = man); blitz tells |
| Into the backfield / box (WR or TE to wing or FB) | Medium | Adds a blocker (wham or slice), changes box count | Front adjustment (over to under) |
| Shift (2 or more players re-set) | Then a 1 s set; snap usually within a few seconds | Forces a full re-check of strength, front and fits; catches substitutions | All strength-based checks |
| Trade (TE flips sides) | Shift timing | Flips the strength call | Whether the front and coverage flip with him |

  The timing figures are my estimates, anchored only on the measured median of 1.7 s and the jet-is-longer result.
- Because lower QB timing variability goes with more havoc, the sim should let defences "time" the snap off predictable motion. Varying the snap point relative to the motion (snap early, mid or late in the motion) is a QB/OC skill.

### Gaps
- No public source gives a time-to-snap per type for all 19 NGS types. The arXiv paper reports cluster coefficients, but I did not confirm all cluster labels (beyond jet) from the fetched text.
- The 14 unnamed NGS motion types are not public.
- Team-specific names ("zip", "zoom", "rip", "liz", "Yo-yo") differ between playbooks. I found no authoritative glossary, and a search for Shanahan/McVay motion terminology returned nothing usable.
- No per-type EPA or success rates found (other than motion at the snap vs none, and jet on runs).

---

## Q2. Defensive answers: lock, bump, spin, rock-and-roll, banjo, checks, ignore

### Takeaway
In man coverage, the two families are LOCK (the defender travels with the motion man) and SWITCH/BUMP (defenders slide over or exchange). Zone defences bump or slide and rotate the safeties ("spin", "rock-and-roll"), or check to a new coverage or front. Locking is simple but reveals man. Switching disguises man but costs communication and is beaten by return motion.

### Cited Findings
- **LOCK vs SWITCH (man).** LOCK: one defender stays with one receiver; simple and needs no communication, but it "will likely" tell the offence it is man, and leverage can be lost. SWITCH: defenders swap assignments after the motion; better disguise and leverage, but needs communication, and an error can leave a man uncovered (risk of a TD). Both apply to same-side and cross-formation motion. — [Svec](https://jonsvec.substack.com/p/adjusting-to-motion-in-man-coverage)
- **Bump in man as a disguise (NFL example).** The Ravens vs the 49ers: "No defender follows that receiver in motion, instead the defense just slides across to pick it up," and then the corner matches the motion man in man coverage. — [Mark Bullock's Film Room (search snippet)](https://markbullock.substack.com/p/head-coach-candidate-profile-mike)
- **Motion forces declarations.** Motion "makes the defense rotate support safeties, change the front and typically show their hand." If the linebacker runs with the motion, it is man. — search snippets summarised in the [Bullock Commanders piece](https://markbullock.substack.com/p/commanders-defense-finding-success) and related results (attribution among the snippets was ambiguous)
- **Spin (safety rotation).** In one 2008 college playbook, a "spin" call has the backside down safety ("Dog") read run first and then spin to the middle third, replacing the free safety. Terminology varies by team. — [2008 GMC Secondary Coverages (Scribd)](https://www.scribd.com/doc/255708506/2008-GMC-Secondary-Coverages) (older material)
- **Rock-and-roll.** Named as a safety rotation mechanic alongside "bumper" mechanics in bracket-coverage adjustments. The excerpt does not explain the mechanics. — [MatchQuarters, Ron Roberts bracket adjustments](https://www.matchquarters.com/p/ron-roberts-bracket-coverage-adjustments)
- **Rotation as disguise.** NFL defences often roll from a two-deep look to Cover 3. — [Bleacher Report NFL 101 Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3) (older, about 2014)
- **NGS definition of disguise.** Disguise is a pre-snap shell different from the post-snap coverage, e.g. "shows split-safety zone and rotates to single-high man", including a spin to Cover 0. — [NFL.com NGS 2025](https://www.nfl.com/news/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season)
- **Chiefs (Spagnuolo) and Ravens (Macdonald).** Both aim to "change the picture". The Chiefs rotate between two-high and one-high (a CB drops to a safety zone, a safety to a LB zone, and the LB blitzes) and blitz on 29% of dropbacks. The Ravens favour simulated pressures (blitz rate 20%). On motion plays in 2023, the Ravens ranked 1st in EPA per play allowed and the Chiefs 6th. — [The Ringer](https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion)
- **Who follows in the data.** Cornerbacks stick with their receiver (position random effect −0.178). Free safeties switch most (+0.175). The value for linebackers is about 0, and for strong safeties −0.005. Across all motion plays, defenders average 1.82 assignment switches per play (median 1) and 1.45 defenders switch. — [arXiv 2602.10784](https://arxiv.org/html/2602.10784v1)
- **Overlap measure.** On motion plays (2022 data), man coverage had a higher offence-defence positional overlap (0.51 vs 0.38 for zone) and was more volatile during motion. Zone was about 91% likely to show a falling overlap during motion, i.e. defenders do not travel. — [dgrifka, nfl_motion_coverage_overlap (BDB 2025)](https://github.com/dgrifka/nfl_motion_coverage_overlap)

### Inferences
- A sim menu of answers and what each reveals:
  - **Lock** (man): reveals man. A crosser or return motion can leave the defender trailing.
  - **Switch or bump in man**: hides man. Vulnerable to return motion and to communication errors (a busted-coverage probability).
  - **Bump or slide in zone**: the natural zone response. Looks like bump-man.
  - **Lock in zone** (a deliberate fake): shows man, plays zone. It needs a defender with the speed to get back to his zone.
  - **Spin / rock-and-roll**: rotates the safeties toward the motion. Reveals a 1-high vs 2-high change but not necessarily man vs zone.
  - **Check** to a new coverage or front: e.g. a motion to empty triggers a check; TE trade flips the front (over to under).
  - **Ignore**: risky against jet or orbit run fits.
- "Banjo" and "buzz" were not defined by any source I fetched. In the catalogue, banjo is the in/out exchange between two defenders against stacks or bunches, and buzz is a safety rotating down to the curl/flat. Keep these as catalogue terms.

### Gaps
- I found no frequency data on how often NFL defences use each answer (lock vs bump vs spin).
- No primary source defines "rock-and-roll" mechanics; only its name was found.
- No source fetched explains "buzz" specifically as a motion response.

---

## Q3. The QB's man-vs-zone read from motion: rule, reliability, counters

### Takeaway
The rule is: a defender travels across with the motion man means man; defenders bump or slide means zone. In the data it is a good but imperfect cue. CBs mostly travel in man, safeties and LBs pass off. Defences deliberately break it (bump in man, rotate late), and the league-wide disguise rate was reported at about 30% in 2024. I found no published percentage of motion plays where the read was wrong.

### Cited Findings
- **The rule as stated in research.** If a CB follows the motion across the whole field, this may indicate man; if defenders pass off and shift in the direction of motion, zone becomes more likely. — [arXiv 2602.10784](https://arxiv.org/html/2602.10784v1)
- **Base rates on motion plays.** 2,980 zone vs 983 man plays (about 75/25), 3,963 plays in total. The paper says the season is 2024 in one place and 2023 in another (an internal inconsistency). — [arXiv 2602.10784](https://arxiv.org/html/2602.10784v1)
- **Predictive value.** Pre-motion-only models perform worst. Adding motion-phase HMM features (switch counts, entropy) improves man/zone prediction (omnibus p ≈ 0.0002). All HMM features have negative effects on P(man), i.e. more switching means more zone. No accuracy percentages are given in the text. — [arXiv 2602.10784](https://arxiv.org/html/2602.10784v1); code [HMMotion](https://github.com/RouvenM/HMMotion)
- **Disagreement, older data.** An earlier unsupervised study (2018-era tracking) reported "no apparent relationship between the patterns of motion and the probability of man or zone coverage". — [Dutta, Yurko, Ventura, arXiv 1906.11373](https://arxiv.org/abs/1906.11373v3) (from a search summary; not verified in the full text; older material). This conflicts with the 2026 paper. One likely reason is that the 2026 paper models the defenders' responses during motion, not the offence's motion pattern.
- **Disguise rate.** "This season, the NFL average for coverage disguise is up to ~30%, a six-point increase from '23" (2024). — search snippet, source among [SumerSports Thursday Three](https://sumersports.com/the-zone/the-thursday-three-week-1/) / similar (attribution not confirmed). This counts all disguise (shell rotation), not motion-read failures specifically.
- **BDB 2025 winner.** "Exposing Coverage Tells in the Presnap" (Bajaj and Sandwar), a transformer-based disguised-coverage model. It inspired the NGS disguise model. — [NFL.com NGS 2025](https://www.nfl.com/news/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season); [NFL Football Ops BDB finalists](https://operations.nfl.com/updates/football-ops/nfl-announces-the-finalists-for-the-seventh-annual-big-data-bowl)
- **Counters (bump in man).** Ravens example: no one follows, the defence slides, then the CB plays man on the motion man post-snap. — [Bullock snippet](https://markbullock.substack.com/p/head-coach-candidate-profile-mike)
- **Lock cost.** Locking "will likely" tell the offence it is man. — [Svec](https://jonsvec.substack.com/p/adjusting-to-motion-in-man-coverage)
- **Motion helps the passing game overall.** 2025 completion rate was 64.9% with motion vs 59.7% without. — catalogue S1 (PFF)
- **QB usage.** Mahomes uses motion to read coverage before the snap. — [The Ringer](https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion)

### Inferences
- A sim read model:
  1. Defence chooses a response (lock, bump, rotate) conditioned on the true coverage, plus a disguise chance.
  2. The QB infers P(man) from the response, weighted by position: a CB travelling is a strong man signal; a safety or LB passing off is a weaker zone signal, since safeties switch even in man.
  3. Lock-in-man is the "honest" default. Bump-in-man and lock-in-zone are disguise options with costs: bump-in-man carries a communication-bust risk, and lock-in-zone needs leverage recovery.
  - Suggested starting numbers, flagged as estimates since no source gives them: when a CB travels, about 85-90% man; when all defenders bump, about 85% zone. Raise the mismatch toward the reported about 30% disguise level for elite disguise coordinators.
- Since a 75/25 zone/man base rate holds on motion plays, a QB who always guesses "zone" is right 75% of the time. The read's value is in catching the 25% man plays and the disguised looks.

### Gaps
- **No public statistic** found for the share of motion plays where the defender-follows read was wrong. The 2026 arXiv paper does not report it, and its accuracy metrics appear only in figures.
- The source of the 30% disguise figure is not confirmed.
- No college (FBS) data on motion reads found.

---

## Q4. Defensive timing: motion as a snap cue; blitz timing off motion

### Takeaway
Motion at the snap tells the defence roughly when the ball is coming. Aggressive coordinators time rotations, simulated pressures and blitzes to the motion. Offences counter by varying the snap point relative to the motion, and lower timing variance correlates with more havoc.

### Cited Findings
- "It's just knowing when the ball will be snapped": with motion-heavy teams, defenders time their movement to the snap. — [The Ringer](https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion)
- **Examples.** Chiefs vs Dolphins: the secondary reacted as the receiver motioned; the backside CB got a fast jump on a blitz and got a sack. On a 3rd-and-9 *without* motion, the Chiefs timed off the guard's snap cue instead and were nearly offside, showing how much harder timing is without motion. Ravens vs Lions: the nickel timed his blitz to the motion. Ravens vs 49ers: the LB slipped down and blitzed as the RB exited. — [The Ringer](https://www.theringer.com/2024/01/25/nfl/kansas-city-chiefs-baltimore-ravens-afc-championship-steve-spagnuolo-mike-macdonald-defense-motion)
- **Timing variance and havoc.** Less variable QB snap timing is linked to more havoc (PBU, FF, TFL, INT, sack, pressure). — [arXiv 2502.16313](https://arxiv.org/html/2502.16313v1)
- **Motion is not a penalty magnet.** Motion was on 64% of plays but accounted for 54% of offensive penalties. — catalogue S1 (PFF)

### Inferences
- Sim mechanic: on motion-at-the-snap plays, give defenders a "get-off" bonus to blitz and rotation timing that scales with the QB's predictability (low snap-timing variance) and the defensive coordinator's disguise skill. On non-motion plays, a defender who times the snap risks offside or neutral-zone fouls.

### Gaps
- No quantified effect size for the blitz get-off gain from motion timing.

---

## Q5. Rules: shifts, motion, one-second set, snap interplay

### Takeaway
In both the NFL and NCAA, after a shift all eleven must be set for one second. Only one player may be in motion at the snap, he must be a back (not a lineman), and he may not move toward the opponent's goal line. Fouls carry 5 yards. The NFL lists illegal shift (7-4-7) and illegal motion (7-4-8) separately. CFL and some other leagues allow forward motion.

### Cited Findings
- **NFL penalties.** Illegal motion is Rule 7-4-8 and illegal shift 7-4-7, both 5 yards (2026 rulebook penalty table). — [NFL Football Operations rulebook](https://operations.nfl.com/the-rules/nfl-rulebook/)
- **Rules summary.** NFL: one player in motion, not a lineman, moving laterally or backward. NCAA and high school distinguish illegal shift (no complete stop before the snap) from illegal motion (toward the line, or a non-back in motion). All levels: 5 yards. A lineman shifting to the backfield must set "at least five yards" behind the line, as the source puts it (doubtful; see Gaps). CFL allows forward motion by backfield players. Arena and some others allow one forward-moving player from outside the tackles. — [Wikipedia, Motion](https://en.wikipedia.org/wiki/Motion_(gridiron_football))
- **Conflict.** Wikipedia says the NFL calls "all motion and shift violations" illegal motion. The NFL's own penalty table lists illegal shift (7-4-7) and illegal motion (7-4-8) as separate fouls. Prefer the rulebook. — [NFL Ops](https://operations.nfl.com/the-rules/nfl-rulebook/) vs [Wikipedia](https://en.wikipedia.org/wiki/Motion_(gridiron_football))
- **NCAA.** One back may be in motion and may not move toward the opponent's goal line. A player in motion must have met the one-second rule (motion cannot start until any shift has ended; Rule 7-1-4, cross-ref 2-22-1c). An offence that never reaches a one-second stop before the snap commits an illegal shift (7-1-2). In an approved ruling, a back starting to move before a split end has stopped counts as two players moving together, i.e. a shift, so all must then be stationary for one second. — [SDCFOA NCAA Rule 7 mirror](https://www.sdcfoa.org/ncaa/rule-7-snapping-and-passing-the-ball); [College 7-1-4](https://www.sdcfoa.org/ncaa/rule-7-snapping-and-passing-the-ball/college-7-1-4) (mirror site; verify against the official NCAA book)
- **Set requirement (catalogue).** NFL and NCAA: all 11 set for one full second after a shift. — catalogue S31

### Inferences
- Sim rules:
  - Any shift, or a second mover, starts a 1.0 s set clock before any snap or motion.
  - Only one player may move at the snap; he must be a non-lineman, moving laterally or backward relative to the line. A jet runner at full speed is legal only because his velocity is parallel to the line.
  - Snapping while two are moving, or before the 1 s set, is an illegal shift.
  - The motion man turning upfield before the snap is illegal motion.
  - All of these fouls are 5 yards.
  - Motion start to snap is typically 1-5 s.
- Snap count interplay: the QB can snap on a count tied to the motion (e.g. when the jet passes the tackle), on a fixed count, or "on movement". Varying these is the anti-timing tool (see Q4).

### Gaps
- No verbatim NFL rule text was retrieved: the rulebook page lists section titles only, and the video-rulebook page returned 404. The Wikipedia "5 yards behind the line" for a shifting lineman looks doubtful and should be checked against Rule 7-4.
- I found no confirmed source on any 2025-2026 NFL or NCAA motion rule change. UFL forward-motion rules were not covered by the sources fetched.
