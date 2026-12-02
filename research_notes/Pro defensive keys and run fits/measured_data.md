# Pro defensive keys and run fits: measured NFL data (2015-2026)

Research notes, 2026-12-02. They build on `research_notes/Defensive keys and run fits/notes.md`, which already holds the LB bite anchors (Ferraiola ~1.07 yd vertical / ~2.29 yd lateral on outside-zone PA, 2021; Eager & Seth bite vs flow trade-off; 538 "no habituation" finding), and on `research_notes/Pre snap triggers and motion/` (run/pass pre-snap AUC ~0.77, Moses hands tell, motion EPA, PA rate ~25%). None of those are repeated except for comparison.

**Overall sourcing caveat.** Most charting that would answer these questions directly (PFF missed tackles by position, SIS blown blocks / "blown assignments", SIS box-count splits, PFF run-stop rates) sits behind PFF+ / SIS client paywalls. Public articles give team snapshots and single-player examples, not league tables. Where a number is a search-engine snippet rather than a fetched page, it is marked *[snippet]*.

---

## Q1. Missed assignments / blown run fits, and how they relate to explosive runs

### Takeaway
No public NFL source publishes a league rate of blown run fits or blown assignments. The best public proxies are ESPN's Run Stop Win Rate (a defender "wins" on ~30% of edge run snaps) and its play-level table: the number of defenders who win their run rep maps almost linearly onto yards and EPA, with 0 wins = 7.2 yds / +0.34 EPA and 3 wins = 2.1 yds / -0.28 EPA. Broken tackles roughly triple explosive-run odds (college data).

### Cited Findings
- ESPN Run Stop Win Rate (RSWR) / Run Block Win Rate (RBWR), built on NGS tracking: a defender "wins" a designed run rep by penetrating the backfield, containing the runner, filling his gap, or making a tackle within 3 yds of the LOS. A "whiff" (missed block) is a blocker loss. — [ESPN, 2020](https://africa.espn.com/nfl/story/_/id/29813062/introducing-new-nfl-run-blocking-run-stopping-stats-how-run-block-win-rate-run-stop-win-rate-work)
- League averages: RBWR about 70% (OT); edge-defender RSWR about 30%. No other positional averages published. — [ESPN, 2020](https://africa.espn.com/nfl/story/_/id/29813062/introducing-new-nfl-run-blocking-run-stopping-stats-how-run-block-win-rate-run-stop-win-rate-work)
- Run stop wins per play vs outcome (2018-2019 data): 0 wins 7.2 yds / +0.34 EPA; 1 win 5.5 / +0.14; 2 wins 3.2 / -0.15; 3 wins 2.1 / -0.28; 4 wins 1.5 / -0.38; 5 wins 1.0 / -0.48; 6 wins 0.5 / -0.57; 7 wins -0.7 / -0.52; 8 wins -2.0 / -1.16. With the 3-yd-tackle criterion removed (to avoid circularity), gain falls from 5.4 yds (0 wins) to 1.3 yds (6 wins). — [ESPN, 2020](https://africa.espn.com/nfl/story/_/id/29813062/introducing-new-nfl-run-blocking-run-stopping-stats-how-run-block-win-rate-run-stop-win-rate-work)
- Year-to-year stability of RSWR (2018→2019): OLB +0.72, edge +0.67, interior DL +0.59, MLB +0.48 (RBWR: OT +0.71, TE +0.57, G +0.51, C +0.47). Off-ball LB run-stop wins are the least repeatable, i.e. the most "noise/situation" driven. — [ESPN, 2020](https://africa.espn.com/nfl/story/_/id/29813062/introducing-new-nfl-run-blocking-run-stopping-stats-how-run-block-win-rate-run-stop-win-rate-work)
- SIS charts blown blocks; it publishes team OL blown-block rates in articles (example: a college OL blowing 2.1% of blocks, 15th most in FBS) and sells "Adjusted Blown Blocks" to clients. No public NFL defensive "blown assignment" or "blown run fit" rate was found. — [SIS research search results](https://www.sportsinfosolutions.com/football/) *[snippet]*
- Broken tackles and explosives (college FBS, not NFL): one forced missed tackle makes an explosive run about 3x as likely; a second roughly doubles it again. — [StatsBomb, "The Anatomy of Explosive Rushing Plays", 2022](https://blogarchive.statsbomb.com/articles/football/the-anatomy-of-explosive-rushing-plays/)
- PFF lists "explosive runs allowed %" (15+ yds) in team run-defense rankings; example values 11.3% (27th) and 14.4% (30th) in one older ranking. A separate PFF note had one team at 19% of runs allowed going 10+ yds, league-worst (different threshold). — [PFF run defense rankings](https://www.pff.com/news/pro-ranking-all-32-nfl-teams-run-defense-units-after-week-6) *[snippet; season not confirmed]*

### Inferences
- For the sim, the ESPN table is the best tuning curve: count defenders who "win" their fit on each run and check that mean gain falls about 1.5-2 yds per extra win for the first three wins, flattening after. A play where **no** defender wins should average ~7 yds and be the main source of explosives.
- RSWR ~30% for edges means most defenders "lose" (are blocked) on most runs. A blocked defender is the normal case, not an error. "Blown fit" should be a rarer event than "blocked" (C estimate: a few percent of defender-reps).
- Off-ball LB run wins are least stable year to year, consistent with LB outcomes depending on reads/keys and on the DL in front, not just ability.

### Gaps
- No public league rate of blown run fits, wrong-gap fits or blown assignments (SIS and PFF keep these behind paywalls).
- No public NFL correlation between team missed-tackle rate (or blown fits) and explosive-run rate allowed.

---

## Q2. Play-action and RPO conflict defenders

### Takeaway
RPO usage peaked at 10.5% of NFL plays in 2023 and has since fallen to ~8%. RPOs are ~3/4 runs and win on success rate (52.3% vs 48.1%) but not yards per play (4.53 vs 5.43), i.e. they are a low-variance, efficiency tool. Play-action keeps a large EPA premium (2025: +0.054 vs -0.031 EPA/play). No public data splits RPO outcomes by coverage shell or conflict-defender behaviour.

### Cited Findings
- RPO share of offensive plays (PFF charting): 2016 3.84%, 2017 6.14%, 2018 7.85%, 2019 7.63%, 2020 8.66%, 2021 9.86%, 2022 9.97%, **2023 10.52% (peak)**, 2024 8.96%, 2025 7.95%. — [PFF, RPO effectiveness over five seasons](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- 2021-2025: RPO 4.53 yds/play and 52.30% success vs non-RPO 5.43 yds/play and 48.10% success. Early RPOs were ~5.0 yds/play. Only 20 RPOs went 30+ yds in 2025. — [PFF](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- Nearly three-quarters of RPOs end as runs. Most run-heavy RPO teams in 2025 (share of RPOs that were runs): JAX 93.2%, CLE 90.9%, NYJ 89.6%, BAL 88.6%, DET 88.0%. Only LAR and HOU threw as often as they handed off; KC threw the most RPO passes. — [PFF](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- RPO pass attempts 2020-2025: Mahomes 391, Rodgers 287, Allen 268, Hurts 267, Tagovailoa 204 (chart labels partly garbled in fetch). Mahomes' average time to throw on RPOs ~1.17 s over four seasons; Hurts nearly twice that. — [PFF](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- 2025 RPO rate by situation: early downs 9.0%, third down 5.0%, fourth down 3.1%; Q1-Q3 8.4%, Q4 7.0%, OT 4.9%. Yards per RPO 2025: ATL 6.3, MIA 6.2, BUF 5.7, DAL 5.5, SEA 5.3. — [PFF](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- PFF notes qualitatively that most RPO handoffs carry a slight numbers advantage in the box; no coverage or box-count splits given. — [PFF](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- Play-action EPA: 2025 league EPA/play -0.031 without PA vs +0.054 with PA (PFF, premium page, summary only). 2018 (SIS data): PA +0.12 EPA/dropback vs 0.00 without; another cut gives 0.24 vs 0.07. — [PFF play-action/motion/RPO 2026](https://www.pff.com/news/fantasy-football-2026-how-play-action-pre-snap-motion-and-rpo-rates-define-2026-fantasy-value/) *[snippet]*; [Sharp Football Analysis](https://www.sharpfootballanalysis.com/?p=7160) *[snippet]*
- FiveThirtyEight (NGS tracking): middle linebackers waste roughly 7.5 yds of movement on an average play-action pass, and more PA in a game does not reduce the wasted yards. Only MLBs were measured because OLB and box safety fits are less clear-cut. — [FiveThirtyEight, "Can NFL coaches overuse play-action?"](https://fivethirtyeight.com/features/can-nfl-coaches-overuse-play-action-they-havent-yet) *[snippet; page now redirects, unverified]*
- Eager & Seth's LB tracking paper (J. Quant. Anal. Sports) models dropback type (standard, PA boot, etc.) and depth as factors changing defender roles. — [JQAS 2022-0091](https://doi.org/10.1515/jqas-2022-0091) *[snippet]*

### Inferences
- RPO tuning targets for the sim: usage 8-10% of plays, ~75% handed off (team range ~50-93%), success rate ~4 points above non-RPO plays but yards/play ~0.9 lower, very few 30+ yd plays. RPO throws are fast (~1.2 s for quick-throw QBs), so the conflict defender's read window must be shorter than that for him to affect the throw.
- PA's EPA premium has persisted for years despite PA rates near 25%, consistent with "bite does not habituate". The 538 "7.5 yds wasted" (total movement) and Ferraiola's ~1 yd vertical / ~2.3 yd lateral within 0.5 s (net displacement) are different measures and are compatible: big total path, small net bite early.
- RPO success advantage but yardage deficit suggests the conflict defender is usually "right enough" to prevent big gains but loses the efficiency battle. In the sim, a correct conflict read should usually hold the RPO to a short gain, not a stop.

### Gaps
- No public RPO EPA by coverage shell (one-high vs two-high, man vs zone) or by box count.
- No public measurement of conflict-defender depth change on RPOs, or of how good conflict defenses differ from bad ones.
- No public safety-depth change on play-action (only MLB movement).

---

## Q3. Tackling: missed tackle rates, yards after contact, relation to run fits

### Takeaway
NGS tackle tracking (2024) puts the league missed-tackle rate at about 13% of tackle opportunities (tackle efficiency ~86-87%), with team extremes of 83.7% to 89.3% and 4.5 to 6.9 yards gained per missed tackle. Player rates range from ~4% (elite) to 20%+ (poor); the worst full-season player efficiency since 2018 is 68.3%. No public league average by position.

### Cited Findings
- NGS/AWS Tackle Probability model: per-defender tackle probability updated every 0.1 s on every play. Tackle efficiency = tackles / tackle opportunities; missed tackle rate = misses / opportunities. — [NFL.com, team tackling rankings 2024](https://nfl.com/news/ranking-all-32-teams-by-tackling-metrics-chiefs-dominate-broncos-crack-top-three-lions-pace-nfc)
- League missed tackle rate ≈13% (2024); tackle efficiency ≈86-87% (BUF 86.8% "just above average", JAX 86.9% "almost perfectly average"). — [NFL.com](https://nfl.com/news/ranking-all-32-teams-by-tackling-metrics-chiefs-dominate-broncos-crack-top-three-lions-pace-nfc)
- Team range 2024: best efficiency KC 89.3%, BAL 89.2%, PIT 89.1%; worst CLE 83.7% (lowest since the 2020 Raiders). Missed-tackle rate examples: GB 11.9% (7th lowest), SEA 12.1%, NYG 13.3%, NO 14.2%, MIA 14.5% (4th highest); PHI 15.7% through week 6 then 12.7%. — [NFL.com](https://nfl.com/news/ranking-all-32-teams-by-tackling-metrics-chiefs-dominate-broncos-crack-top-three-lions-pace-nfc)
- Yards after a missed tackle per miss, 2024: best BAL 4.5, SF 4.8, DEN 4.9; worst LAC 6.9, NYG 6.3, CIN 6.3. Totals: BAL 544 to IND 1,183 yds after missed tackles. Most misses in a team game: SF 24 (week 12). CAR had the most misses (208) and most tackles (1,189). — [NFL.com](https://nfl.com/news/ranking-all-32-teams-by-tackling-metrics-chiefs-dominate-broncos-crack-top-three-lions-pace-nfc)
- Player range 2024: DeShon Elliott (S) 97.3% efficiency, best since 2018 (min 100); David Long Jr. (CB) 68.3%, worst since 2018 (min 50). Missed-tackle rates: Danielle Hunter 4.2%, Taylor Rapp (S) 4.7%, Ernest Jones (LB) 6.0%, Derwin James 6.1%; Jaylon Johnson (CB) 20.1%, Justin Simmons (S) 21.5%, Cam Lewis (DB) 22.5%. Most misses: Budda Baker (S) 33 (250 yds after). DTs: Kancey 100% on 28, T. Jones 95.5%, Sweat 94.4%. — [NFL.com](https://nfl.com/news/ranking-all-32-teams-by-tackling-metrics-chiefs-dominate-broncos-crack-top-three-lions-pace-nfc)
- PFF charting example: an LB's 16.3% missed-tackle rate ranked 51st of 52 qualifying LBs. — [PFF lowest-graded seasons](https://www.pff.com/news/the-lowest-graded-seasons-at-every-nfl-position-in-pff-history) *[snippet]*
- Big Data Bowl 2024 (tackling) winner, "Uncovering Missed Tackle Opportunities" (Chang, Dai, Jiang, Cheng): a missed tackle is charged when a defender's tackle probability exceeds 75% for more than 0.5 s and then drops without a tackle. On an example play, charting credited one miss; the model charged three more defenders. NGS Tackle Probability was built on this, trained on 2018-2022 and tested on 2023. — [NFL Operations, 2024 BDB winners](https://operations.nfl.com/gameday/analytics/big-data-bowl/2023-big-data-bowl-finalists) *[snippet]*; [AWS M&E blog](https://aws.amazon.com/blogs/media/beyond-the-box-score-aws-and-nfl-ai-powered-tackle-analysis) *[snippet]*

### Inferences
- Sim targets: ~13% miss rate per tackle opportunity league-wide; team spread ~±3 points (≈84-89% efficiency); player spread from ~4% to ~22%; ~4.5-7 extra yards per miss (mean ~5.5). Consistent with the ratings-spread intent, extreme poor tacklers can sit at 20%+.
- Charted missed tackles undercount the tracking definition (BDB example: 1 charted vs 4 by model). PFF-style and NGS-style rates are not interchangeable; use the NGS ~13% for an "opportunity-based" sim definition.
- DTs post the highest efficiencies (short, close-range tackles in traffic); DBs the lowest (open-field). A sim should make open-field angle/space the main driver of miss probability, then rating.

### Gaps
- No public league-average missed-tackle rate by position (PFF+/NGS paid tables).
- No public yards-after-contact split by run fit quality or by first-contact location.
- No public NFL link between missed tackles and run-fit errors (who was out of his gap when the miss happened).

---

## Q4. Run defence by box / personnel, and RYOE models

### Takeaway
The NGS expected-rushing-yards model (from the 2020 Big Data Bowl winner, The Zoo) uses only each player's x, y, speed, acceleration and direction at handoff, framed as one runner against 11 chasers. Defender position and speed **relative to the rusher** are the key engineered features. Raw box count is a weak predictor of rushing EPA once personnel is considered, because personnel drives box count.

### Cited Findings
- NGS xRY: 22 players × 5 features (X, Y, S, A, Dir) at the handoff frame; defenders enter through their relative location, speed and direction to blockers and the runner. No feature-importance figures were published. Example: Chubb 88-yd run (2019), xRY 7.3, RYOE +81, TD probability <0.1%. — [NFL.com NGS intro to expected rushing yards](https://www.nfl.com/news/next-gen-stats-intro-to-expected-rushing-yards)
- The Zoo's 2020 BDB entry (winning margin over 2nd = margin from 2nd to 24th): a 2D CNN on relative features. A secondary description lists defender position, defender position relative to the rusher, defender speed relative to the rusher, defender position relative to each offensive player, and defender speed relative to each offensive player. The framing assumes that once the run starts every defender is trying to stop the rusher. — [NFL Operations, 2020 BDB recap](https://operations.nfl.com/stats-central/stats-articles/2020-big-data-bowl-recap) *[snippet; full feature list truncated]*; [NFL.com](https://www.nfl.com/news/next-gen-stats-intro-to-expected-rushing-yards)
- Box count vs EPA (PFF, 2015-2021): "not much correlation" with passing EPA and only a "weak correlation" with rushing EPA. Box count is highly correlated with offensive personnel (Zach Binney's point). PFF's model predicts box count from down, distance and formation locations. No coefficients published. — [PFF, effect of formation/team strength on box defenders](https://www.pff.com/news/nfl-effect-of-formation-team-strength-on-box-defenders)
- NGS "stacked box" = 8+ defenders in the box; league RBs faced a stacked box about 22% of the time (season not stated in snippet). — [NFL.com NGS RYOE coverage](https://nfl.com/news/derrick-henry-among-top-10-rbs-exceeding-expected-rushing-yards) *[snippet]*
- SIS Total Points computes expected yards before and after contact from box defenders, blocking scheme, run direction and field position, so these are the features SIS treats as defensive context. — [SIS Total Points run-game update](https://www.sportsinfosolutions.com/?p=1436) *[snippet]*

### Inferences
- What drives expected yards in tracking models is geometric: how many defenders are close to the runner, closing speed toward him, and how many are unblocked in his path at handoff. In sim terms, a run fit "works" if, at handoff, an unblocked defender is near the runner's lane with closing speed. That is what the sim's fit logic should produce, not a box count.
- Box count should be a consequence of personnel and formation in the sim, not an independent lever with a large direct effect on run EPA. Adding a box defender should matter mainly by making an unblocked fitter more likely.

### Gaps
- No public RYOE or EPA table split by box count (light vs neutral vs stacked) for the NFL. Would need nflverse/FTN or NGS play-level data.
- No public breakdown of run defence by defensive personnel (base vs nickel vs dime) with EPA.

---

## Q5. Measured "truth" of offensive keys (blocking direction, back's step, pulls)

### Takeaway
No public NFL study measures how often a lineman's first step, a guard pull or the back's first step correctly predicts run direction or play type. The closest measured anchors: OL motion at handoff classifies zone vs man vs gap at 92.4% balanced accuracy (small blog project), and pre-snap tracking lifts run/pass prediction from ~70% to ~75-80%.

### Cited Findings
- Run-blocking concept classification (2020 BDB tracking + PFF labels; OL, RB, QB only; handoff frame only): XGBoost, 5-fold CV, overall balanced accuracy 92.4% (95% CI 91.2-93.5%); positive predictive value Gap 93.5%, Man 86.2%, Zone 94.4%. Lineman speed made up three of the top seven features; orientation contributed little. Zone dominated the data (upsampled). — [Lounsberry, "Identifying Run Blocking Concepts Using NFL Tracking Data"](https://mikelounsberry.substack.com/p/identifying-run-blocking-concepts)
- CMU SURE 2025 project (with the Commanders): pre-snap run/pass model ~70% accuracy without formation context; adding tracking features lifted accuracy by about 5-10 points. — [CMU SURE 2025](https://www.stat.cmu.edu/cmsac/sure/2025/showcase/football_commanders/report.html) *[snippet]*
- The 2020 BDB data only had the handoff frame, so no public model from it measures how early after the snap direction is predictable. — [BDB sub-contest paper](https://operations.nfl.com/media/4204/bdb_ploenzke.pdf) *[snippet]*
- Nguyen & Yurko (arXiv 2507.06122, 2025; 2022 weeks 1-9) model ball-carrier turn angles (shiftiness), not run direction prediction. — [arXiv](https://arxiv.org/abs/2507.06122v1)

### Inferences
- The 92.4% scheme-classification figure is a reasonable upper bound for an OL-scheme key read at handoff (an LB who sees the whole OL perfectly). Real defenders read earlier and with less information, so the C estimates in the earlier notes (~80-85% for OL scheme/pull) look plausible as early-read accuracies.
- Man (86.2%) was the hardest class, consistent with man/power-style blocks looking like zone early. In the sim, false-key rates should be highest when distinguishing man/duo from zone.

### Gaps
- No public measurement of back's-first-step truth rate, guard-pull truth rate (false pulls / counter-bash share), or time after snap at which run direction becomes predictable.
- No public data on how often OL high-hat vs low-hat correctly signals run vs pass (draws, PA, RPOs make up the false cases, but no league share of each was found here beyond PA ~25% and RPO ~8-10% of plays).
