# NFL run fits by coverage and box count (2015-2026)

Scope note: this file adds to `research_notes/Defensive keys and run fits/notes.md` (generic role table §3.1-3.5, crack-replace §4.2, safety key table §4.3) and `reports/NFL zone defender rules.md` (force = flat owner; Sky/Cloud/Buzz table; +0.15 s per yard of safety depth). It does not repeat those. Most NFL film material on run-fit mechanics (MatchQuarters, Alert The Post, PFF premium) is paywalled past the intro, so the **mechanics** detail found here is thinner than the **outcome** data. Grades: [A] measured NFL data, [B] NFL film or coach description, [C] estimate or inference. Research budget: 16 tool calls, December 2026.

## Q1. How do NFL two-high defences (Fangio tree, quarters/Cover 6, 2-Read) fit the run with 6-man boxes?

### Takeaway
NFL two-high teams fit the run with six in the box and a seventh fitter (a safety) arriving late off the play's direction. The front plays "gap-and-a-half" so the line can attack and still cover for the second level. The NFL's 2020 two-high leaders showed light boxes on about 77-78% of snaps and still allowed only a 38% positive-play rate on runs into those boxes. Usage has kept rising: two-high reached 42.0% of dropbacks in 2025, with every defence above 30%.

### Cited Findings
- **Light-box usage by the two-high leaders, 2020 [A]:** Rams 78% of snaps with a light box (six or fewer defenders), highest in the NFL; Broncos (Fangio) 77%, second. Pre-snap two-high shell: both teams above 75%; no other team above 60%. — [Sharp Football Analysis, 2021](https://www.sharpfootballanalysis.com/analysis/two-high-shell-staley-fangio-nfl-defense-2021/amp/)
- **Outcome of those light-box runs, 2020 [A]:** Rams and Broncos each allowed a 38% positive-play rate on runs against light boxes. The Rams ranked 2nd in EPA per rush allowed overall; the Broncos ranked 21st, which the article blames on a few big plays. — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/analysis/two-high-shell-staley-fangio-nfl-defense-2021/amp/)
- **Front technique [B]:** in the Fangio/Staley system the defensive line "plays a gap-and-a-half". Linemen attack, but they also cover for the second-level players who fit the run behind them. The Rams' most-used grouping was a 3-3-5, with two edge linebackers making a 5-1 look. Fangio used similar fronts against the Rams in 2018. — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/analysis/two-high-shell-staley-fangio-nfl-defense-2021/amp/)
- **Six in the box, a seventh off the direction of the play [B]:** the stated goal of two-high run defence is to "fit the box with six defenders, with a seventh coming off the direction of the play" (search summary of MatchQuarters, Cody Alexander; full text paywalled). — [MatchQuarters search results](https://www.matchquarters.com/p/where-single-high-and-two-high-collide)
- **3Y / safety to the TE [B]:** in the Fangio structure, the "3Y" coverage call "triggers the Safety to the TE to work down towards the box". The safety over the tight end becomes the extra fitter. — [MatchQuarters, The Fangio Philosophy pt 2 (Aug 2021, intro only)](https://www.matchquarters.com/p/the-fangio-philosophy-pt-2)
- **NFL film example, late safety fit from two-high [B]:**
  - Situation: Packers (Barry, Fangio-tree) preseason vs the Texans, 1st and 10, 6-man box (4 DL, 2 LB) under two high safeties.
  - Edge: the edge player "pushes and holds the edge" (force from the front). The DL slants.
  - Inside: an ILB slides under a block to take the cutback gap.
  - The plus-one: a safety spins down from a pinched two-high look and fills the last open gap. He "jogs down rather than overreacting" and reads the line, so he can still drop if it is play-action.
  - Coverage: the other safety rotates back.
  - Result: 1-yard gain.
  — [Dusty Evely, Stopping the run from two high](https://dustyevely.substack.com/p/stopping-the-run-from-two-high)
- **Bend-don't-break intent [B]:** a light box plus two high safeties is "inviting the run and short completions", while limiting big plays better than a single-high look. — [Dusty Evely](https://dustyevely.substack.com/p/stopping-the-run-from-two-high)
- **Two-high trend [A]:**
  - Split-safety share of dropbacks (NGS): 32.9% in 2018, 37.8% in 2021, 40.4% in 2024, 42.0% in 2025.
  - In 2025 every defence exceeded 30%. Over 2018-2024, about six teams a year stayed under 30%.
  - Cover 4 rose to 17.2% of dropbacks in 2025 (2018-24 average 13.9%); Cover 6 was 9.2%.
  — [NFL.com / NGS, James Reber, Feb 18 2026](https://amp.nfl.com/news/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm)
- **Safety depth is shrinking [A]:** the 2025 league-average two-high safety depth was 12.0 yards, down from 12.9 yards over 2016-2024. The Falcons played at 10.3 yards, the shallowest in the NGS era, with both safeties used "almost interchangeably" and close to the line; the Steelers played at 13.4 yards. NGS frames the safety's key skill as deciding quickly "whether to crash the box or drop deep". — [NFL.com / NGS 2026](https://amp.nfl.com/news/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm)
- **Two-high blitz is rare [A]:** two-high snaps were blitzed on 10.0% of plays since 2018, against 39.7% when not in two-high. Without simulated pressure, two-high run defence relies on the front plus a late safety. — [NFL.com / NGS 2026](https://amp.nfl.com/news/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm)
- **2025-26 adjustment [B]:** to help the light box, defences "either pulled the Weak Safety into the box or played Quarters with him as a primary fitter". That leaves the boundary corner isolated. — [MatchQuarters, Mar 30 2026 (partly paywalled)](https://www.matchquarters.com/p/erasing-iso-ball-structural-void-split-field-coverage)

### Inferences
- **[C] Model a two-high run fit as six box fitters plus one late fitter.**
  - The late fitter is the run-side safety in quarters/2-Read, or the safety over the TE on a 3Y-type call.
  - His arrival time is set by depth: 12.0 yd is the 2025 mean and 10.3 yd the shallow extreme.
  - Using the existing +0.15 s per yard convention, a 10.3-yd safety fits about 0.25 s sooner than a 12.0-yd one, and about 0.5 s sooner than a 13.4-yd one.
- **[C] Two-high run defence is a trade.** It gives up a little more per carry against light boxes but rarely gives up long runs, because the safety arrives "under control" (reads first, then fills). The Rams' and Broncos' identical 38% positive-play rate but very different EPA ranks (2nd vs 21st) show that **big-play leakage** is what separates good and bad versions.
- **[C] Sim levers (generic names):**
  - `frontTechnique` = {oneGap, gapAndAHalf, twoGap}. Gap-and-a-half lowers the chance an OL climbs cleanly to a linebacker.
  - `safetyFitDepth`.
  - `safetyFitStyle` = {underControl, trigger}. Under control: slower fit, fewer play-action busts. Trigger: faster fit, more play-action busts.

### Gaps
- No public, full-text NFL source gives the exact Fangio-tree role table (who is force vs alley vs cutback by front: Tite, Mint, 5-1). The MatchQuarters Fangio series is paywalled after the intro.
- "Plus-one" as a named NFL term was not found in open sources. The concept (six plus a late seventh) is cited; the label is coaching shorthand.
- No measured NFL safety fit time (seconds from snap to the line) was found.

## Q2. How do single-high defences (Cover 1/3, Seattle tree) fit the run?

### Takeaway
Single-high puts a rotated safety into the box, making 7-8 fitters from the snap. The post safety is the last line. The rotated player's tag (Sky, Buzz, Cloud) names who has force, and this is already covered in the zone report. New here: measured evidence that NFL offences gain about the same per rush against single-high as against two-high (2024), and that single-high shells are where stacked boxes come from.

### Cited Findings
- **2024 rushing vs shell [A]:**

  | Shell | EPA per rush | Yards per carry | Success rate |
  |---|---|---|---|
  | Single-high | -0.04 | 4.8 | 38.8% |
  | Two-high | -0.04 | 4.8 | 39.2% |

  The article calls the 0.4-point gap meaningless. — [The 33rd Team via Yardbarker, Dan Pizzuta, Oct 2024 (TruMedia data)](https://www.yardbarker.com/nfl/articles/is_2024_nfl_season_the_start_of_a_running_game_revolution/s1_17304_41070825)
- **Single-high is the stuffing structure [B]:** to stop the run a defence "stuffs the box and is generally in a single-high structure". Over the six seasons to 2020, 60% of passing snaps came against single-high (PFF, via Seth Galina). — [MatchQuarters, The Argument for a Light Box, Dec 2020](https://www.matchquarters.com/p/the-argument-for-a-light-box)
- **Coverage mix, by share of plays (TruMedia) [A]:**

  | Coverage | 2019 | 2024 |
  |---|---|---|
  | Cover 1 | 29.7% | 20.9% |
  | Cover 3 | 31.6% | 33.7% (36.5% peak in 2022) |
  | Two-high total | 26.8% | 34.6% |

  — [CBS Sports, Jared Dubin, Sep 19 2024](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed/)
- **Seattle-tree roles [B]** (already in the zone report; not repeated): Sky = the rotated SS is force; Buzz = the curl-flat LB is force and the down safety fits inside (the Chancellor A-gap fit vs PA); Cloud = the corner is force; in Seattle's 3-4 the weak-side SAM is force and curl-flat.
- **Man coverage is attacked with crack toss [B, NFL 2017]:** the Raiders vs the Titans (3rd-and-short, man).
  - The outside WR cracked the DB who was man-covering the slot. That DB followed him inside and was removed, so one receiver blocked two defenders.
  - The slot cracked the DE; the TE and tackle pulled.
  — [Ted Nguyen, USA Football, Sep 28 2017](https://blogs.usafootball.com/blog/4521/find-out-how-nfl-teams-make-the-crack-toss-play-succeed)

### Inferences
- **[C] A single-high run fit should be modelled as:**
  - Rotated safety: force or inside fitter by tag, fast fit.
  - Post safety: last line, never the first fitter.
  - Man-coverage DBs: no run fit until their man blocks. Under Cover 1 a crack block takes two defenders out (the cracked player plus the trailing man defender). The sim should let a crack block "remove" a man-coverage defender who follows his receiver inside.
- **[C] Both shells produce the same average rush efficiency (2024).** The sim should reproduce near-equal league EPA/rush across shells. The difference shows up in how often the box is light (two-high) versus how often the pass is open (single-high), not in average rush value.

### Gaps
- No open NFL data splits rushing by Sky vs Buzz vs Cloud rotation.
- No NFL measure of how often the post safety makes the tackle on runs (his "last line" rate).

## Q3. Spill vs box (wrong-arm vs keeping the outside arm free) in the NFL

### Takeaway
Spill is the dominant NFL response to gap schemes from light boxes. One 2025 analysis reports that spill mechanics in light-box fits cut yards per attempt against gap schemes from 4.69 to 3.99, but spill fronts made wide zone slightly *more* efficient because the edges are softer. No source names which NFL teams spill or box by call.

### Cited Findings
- **Spill in light boxes, 2025 [A, source of data unnamed]:**
  - Defences "started using spill mechanics in their light box fits". Yards per attempt against gap schemes fell from 4.69 to 3.99.
  - Wide zone efficiency rose "slightly" (no figure).
  - League run EPA went from positive in 2024 to about a full point negative in 2025 (as stated; units unclear).
  - Treat the figures as single-source.
  — [MatchQuarters, Mar 30 2026](https://www.matchquarters.com/p/erasing-iso-ball-structural-void-split-field-coverage)
- **Definitions [B]:**
  - Spill: "attempting to dictate a bounce … knock the play sideways and then run it down".
  - Box: keep the ball inside and attack head-on.
  - Wrong-arm: the end "dips and rips" his outside arm over the blocker. Its cost is that he cannot come off the block to make the play.
  - Spill ties to odd spacing whose goal is to close the B-gaps and spill everything to the edges.
  — [Jon Svec, Box vs Spill](https://jonsvec.substack.com/p/box-vs-spill); [Viqtory Sports](https://www.viqtorysports.com/how-to-play-pulling-guards-spill-box-dent/) (coaching, not NFL-specific)
- **NFL wrong-arm example [B]:** Clelin Ferrell (NFL DE) is shown wrong-arming pullers. — [D-Line Examples substack](https://dlineexamples.substack.com/p/how-clelin-ferrel-uses-the-wrong) (title only; not fetched)
- **Front families, 2025 (PFF charting) [A]:**

  | Front | Personnel | Attempts | YPC | EPA/play | TFL+no-gain rate | Stop rate |
  |---|---|---|---|---|---|---|
  | Even-Over | Base | 2,749 | 3.65 | -0.109 | 16.8% | 55.0% |
  | Even-Over | Sub | 4,833 | 4.52 | -0.030 | 16.0% | — |
  | Under | Base | 2,459 | 3.97 | -0.096 | 15.9% | 55.7% |
  | Under | Sub | 1,793 | 4.43 | -0.045 | 15.3% | — |
  | Bear | Base | 426 | 3.08 | -0.206 | 23.0% | 44.8% |
  | Bear | Sub | 152 | 3.58 | -0.153 | 24.3% | — |

  - The Bear front (both guards and the center covered) creates tackles for loss but loses leverage if the edge is sealed or the interior is handled by outside zone.
  - Saints 2025: their sub fronts beat their base fronts (Under sub -0.159 vs base -0.041; Even-Over sub -0.199 vs base -0.043).
  — [MatchQuarters, NFL Front Families, Jul 6 2026](https://www.matchquarters.com/p/front-families-nfl-run-defense-data-mechanics)

### Inferences
- **[C] Moving from base to sub costs about +0.5 to +0.9 YPC** (Even-Over +0.87, Under +0.46, Bear +0.50) and about +0.05 to +0.08 EPA per rush. Use this as the sim's "light box penalty" by front.
- **[C] Spill and box should be a per-call (or per-front) setting** with a matchup table:
  - Spill improves results against gap/pull schemes (about -0.7 YPA in the one source).
  - Spill slightly worsens results against wide zone.
  - Box is the reverse.
- **[C] A spill fit needs a defined force player outside the spill.** If no force player exists (a light box with the safety late), the bounced ball wins.

### Gaps
- No open NFL source names which teams spill or box, or how the call is communicated (front tag, "spill/box" word, game-plan setting). Paywalled MatchQuarters and Alert The Post pieces likely cover this.
- The 4.69 → 3.99 figure has no named data source or sample size.

## Q4. Crack-replace, fold, and how NFL offences attack run fits (wide zone, duo, pin-pull, crack toss)

### Takeaway
NFL crack toss uses two perimeter crack blocks on box defenders plus a pulling tackle or TE as the lead, and ignores interior DL who are assumed unable to reach the toss. It beats man coverage (a cracked-past man defender is removed), over-pursuit after motion, and defences that overplay away from the back's side in shotgun. Pin-pull creates down-block angles and needs two guards who can pull and run.

### Cited Findings
- **Crack toss blocking (three NFL examples) [B]:**
  - **2017 Raiders:** the slot cracked the DE; the outside WR cracked the slot's man defender; the TE and tackle pulled. Converted on 3rd-and-short.
  - **Falcons (Super Bowl LI):** FB motion pulled the corner wide. The slot cracked the DE; Julio Jones cracked the ILB; the tackle pulled and cut a DB; the back cut it back.
  - **Rams (shotgun):** the toss went to the back's side, which defenders underplay. The WR stemmed vertical and then cracked the ILB, freezing the DB for the pulling tackle; touchdown. The counter-example: Aaron Donald (4i) beat a guard's reach and nearly picked off the toss.
  — [Ted Nguyen, USA Football, 2017](https://blogs.usafootball.com/blog/4521/find-out-how-nfl-teams-make-the-crack-toss-play-succeed)
- **Crack toss role [B]:** it "forces the ball onto the perimeter" and complements outside zone. The crack on the EMOL is "the most critical block". It is usually an auxiliary NFL run, used situationally. — [Alert The Post (Lions/Ben Johnson, intro only)](https://alertthepost.substack.com/p/utilizing-crack-toss-with-ben-johnson); [Scouting Academy glossary](https://scoutingacademy.com/itp-glossary-crack-sweep/)
- **Pin-pull [B]:** it creates "favorable down block angles" and gets blockers into space on the perimeter. It needs at least two guards able to pull and run. — [Throw Deep Publishing](https://throwdeeppublishing.com/blogs/football-glossary/the-pin-and-pull-run-play-the-complete-guide)
- **Crack-replace [B]:** the defender must recognize the crack, communicate it, trigger downhill and keep the runner inside. "If he waits behind the crack block, the offense reaches the sideline". NFL Chargers example. — [Football Nation USA](https://www.footballnationusa.com/post/what-is-crack-replace-how-corners-restore-the-edge) (also in the prior notes §4.2)
- **Offensive counter to the light-box fixes, 2025 [B]:** when defences pulled the weak safety into the fit, offences answered with "Escorts" (a checkdown anchored by a blocking TE or FB) and 12/13-personnel passing (Seahawks, Rams). Base personnel rose more than four points to 27% in 2025. — [MatchQuarters, Mar 2026](https://www.matchquarters.com/p/erasing-iso-ball-structural-void-split-field-coverage)

### Inferences
- **[C] Sim crack-block rule:** when a perimeter player cracks a box defender, the force duty passes to the defender covering the cracker:
  - Zone corner: crack-replace succeeds with a probability set by recognition speed.
  - Man defender who trails his man inside: he is removed (blocked by geometry) and nobody has force.
- **[C] Toss and wide zone punish defences that overplay the back's away side** (shotgun tendency), so the sim's flow keys should carry a "back-side tendency" bias that offences can exploit.

### Gaps
- No NFL measured data on crack toss, pin-pull or duo success against two-high vs single-high, or by box count.
- No public NFL missed-fit or missed-assignment charting was found. PFF and SIS chart run-defence "stops" but do not publish missed-fit rates openly.
- No open fold/replace (LB-to-safety gap exchange) NFL description beyond the prior notes.

## Q5. Measured outcomes by box count, shell and blockers vs defenders

### Takeaway
Light boxes are now the NFL norm (about 58% of snaps in 2023-24). Rushing against them is still below zero EPA (-0.06 per rush) and is getting worse for offences: yards before contact fell to 1.41 in 2024 and stuffs at or behind the line rose. YPC falls steeply with box size: 5.8 into 5-man boxes, 4.9 into 6, down to 2.4 into 10 (2016 sample). The NGS "Stacked Box" (8+) league rate is about 22% of carries. Good rushing teams still average 4.8-4.9 YPC into stacked boxes.

### Cited Findings
- **Light boxes and rushing, TruMedia [A]:**

  | Season | Light box % | Run % | EPA/rush | Yards before contact/rush |
  |---|---|---|---|---|
  | 2019 | 53.2% | 33.8% | -0.04 | 1.94 |
  | 2020 | 54.0% | 34.5% | -0.06 | 2.06 |
  | 2021 | 54.6% | 34.2% | -0.03 | 1.87 |
  | 2022 | 54.1% | 35.2% | -0.01 | 2.04 |
  | 2023 | 57.8% | 36.3% | -0.06 | 1.80 |
  | 2024 (to Week 2) | 57.7% | 40.3% | -0.06 | 1.41 |

  Early-down runs into light boxes stopped at or behind the line: 13.3% in 2020, 16.4% in early 2024. (The table's EPA and YBC columns appear to cover all rushes, not only light-box rushes; ambiguous in the source.) — [CBS Sports, Sep 19 2024](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed/)
- **YPC by defenders in the box (2016 sample, 122,716 carries, older method) [A, older]:**
  - Box size: 5-man 5.8, 6-man 4.9, 10-man 2.4, 11-man 0.7. 7- and 8-man figures not given.
  - Blockers vs defenders: "level" (blockers = defenders) carries were 41.0% of the sample at 4.59 YPC. "Edge" (more blockers than defenders) carries were only 4.8%. All tailback carries averaged 4.20.
  - League averages in 2016: 6.7 blockers (7.0 in 2007) and 7.56 defenders in the box.
  — [ESPN, Mike Clay, May 2017](https://www.espn.com/nfl/story/_/id/19411342/nfl-dwindling-yards-per-carry-stats-show-there-21st-century-running-back-dilemma)
- **Stacked boxes (NGS) [A]:**
  - NGS counts carries with 8+ defenders in the box as "Stacked Box Rate". League average about 22% (season not stated). — [RotoBaller 2025 NGS review](https://www.rotoballer.com/?p=1584239)
  - 2023 team examples: the 49ers ran into stacked boxes on 84% of runs (as quoted; likely a percentile or a different definition, see Gaps) and averaged 4.8 YPC, fourth-best; the Ravens 78% at 4.9 YPC. — [Steelers Depot, May 2024](https://steelersdepot.com/2024/05/steelers-had-eighth-highest-rate-running-into-stacked-boxes-in-2023/)
  - Christian McCaffrey had 340 attempts against stacked boxes in 2023. — [StatMuse](https://www.statmuse.com/nfl/ask/running-backs-who-faced-the-most-stacked-boxes-with-over-30-attempts-in-2023)
- **Heavy-box YPC vs success rate (2025) [A]:** among teams facing heavy boxes more than half the time, only the Lions and Ravens averaged 4.5+ YPC, yet both ranked outside the top 15 in run success rate. YPC and success rate diverge against stacked boxes (big runs vs consistency). — [The Analyst, 2025](https://theanalyst.com/articles/nfl-rushing-leaders-2025-season) (search summary)
- **How much box count explains YPC [A, method unclear]:**
  - One analysis: field position plus box count explain 96% of YPC.
  - Another: box count predicts over 80% of a back's YPC.
  - A 2020-based breakdown calls 5-6 the "sweet spot" and 8 the breaking point.
  — search summaries of [FiveThirtyEight (Rams blocking)](https://fivethirtyeight.com/features/the-secret-to-the-rams-blocking-success-isnt-the-linemen-its-sean-mcvay/amp/) and [Sharp Football, "Everyone uses numbers"](https://www.sharpfootballanalysis.com/analysis/everyone-uses-numbers-its-time-to-use-better-ones/) (not fetched; attribution of each figure to each source is uncertain)
- **RYOE definition [A]:** NGS expected rushing yards model the location, speed and direction of blockers and defenders at handoff. RYOE is actual minus expected yards. — [NFL.com NGS intro](https://www.nfl.com/news/next-gen-stats-intro-to-expected-rushing-yards)
  - Example: Saquon Barkley 2024 (through Week 6) gained 5.3 YPC against 3.8 expected (+1.5 RYOE per carry). — [Yardbarker/33rd Team](https://www.yardbarker.com/nfl/articles/is_2024_nfl_season_the_start_of_a_running_game_revolution/s1_17304_41070825)
- **Shell outcomes (repeated from Q2 for completeness) [A]:** 2024 EPA/rush -0.04 against both shells; success rate 38.8% single-high vs 39.2% two-high. — [Yardbarker/33rd Team](https://www.yardbarker.com/nfl/articles/is_2024_nfl_season_the_start_of_a_running_game_revolution/s1_17304_41070825)
- **Two-high pass outcomes (context for the light-box trade) [A]:** average depth of throw against two-high fell from 7.8 yd (2020) to 6.6 yd (2024). Passes of 20+ yd fell from 11.6% to 9%. — [CBS Sports 2024](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed/)
- **Personnel run EPA [A]:** 11-personnel EPA per rush in 2023 was -0.134, which the source attributes to defences having "stabilized light box run defenses". — [MatchQuarters search summary](https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots)

### Inferences
- **[C] Sim calibration targets, NFL-wide:**
  - Light-box rate about 55-58%; stacked (8+) about 20-22%; the remainder (7-man) about 20-25%.
  - Light-box EPA/rush about -0.03 to -0.06; YPC against light boxes roughly 4.6-4.9.
  - 8+ boxes roughly 3.3-3.8 YPC (*estimate*: interpolated from the 2016 5/6/10-man line; no current open figure).
  - EPA/rush within ±0.01 between shells.
  - Stuffs at or behind the line about 13-16% of early-down runs into light boxes.
- **[C] YPC model:** scale with (blockers − box defenders), using the 2016 slope. 5→6 box defenders = -0.9 YPC; 6→10 ≈ -0.6 YPC per extra defender. Then let the two-high late fitter cap explosive runs.
- **[C] Box count sets the floor; scheme and fit set the explosive tail.** Teams like the Ravens and Lions beat heavy boxes on YPC but not on success rate. The sim should produce variance (explosives), not a higher median, for elite run offences into stacked boxes.

### Gaps
- No open, current (2020-2026) league table of YPC/EPA/success by exact box count (6/7/8+) was found. TruMedia, PFF and SIS hold it behind paywalls; the FTN stacked-box article and Big Blue View returned 403.
- The Steelers Depot "84%/78% of runs into stacked boxes" figures conflict with the NGS league average of about 22% and may use a different definition (e.g. 7+). Unresolved.
- No public NFL missed-fit or missed-tackle-by-fit-role charting was found.
- Big Data Bowl write-ups on box count or run fits were not reached within the budget.
