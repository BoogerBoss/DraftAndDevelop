# Pre-snap tell honesty: how often what a team shows matches what it does

Compiled 2026-12-03. This file adds to `E:/football/reports/Pre snap triggers and motion.md` and `research_notes/Pre-snap reads catalogue/catalogue.md`, and does not repeat what they already hold. Already recorded there, and not repeated below except as anchors:
- disguise about 30% of snaps
- 2025 safety rotation 30.2%
- Coverage Tendency Difference: 19.8% average, CHI 37.3%, MIA 6.5%
- two-high pre-snap rose from 44% (2019) to 63% (2024)
- PFF early-down two-high-to-one-high spin about 13% (2020)
- 983 man / 2,980 zone on motion plays
- defenders switch assignment 1.82 times per motion play
- the Moses hands tell (90% / 78%)
- ForeToData run/pass AUC 0.774
- Bowen's back-depth rules
- blitz about 33%, with 42.3% pressure on blitzes
- ESPN motion EPA splits

Reliability tags used below:
- **High**: primary source with a stated method.
- **Medium**: primary source, but the method is thin or it is a student or thesis work.
- **Low**: search snippet only, or the season is unclear.

No restricted datasets were downloaded or analysed. Every figure below comes from published text.

## Defence: shell honesty (pre-snap shell vs post-snap coverage), disguise by season and team

### Takeaway
Only rough team-level disguise rates are public, and providers define disguise differently. The new numbers are three. In 2025 the Panthers rotated about half (49%) of their closed-post snaps, and Carolina's disguise rate was 41.5%. A tracking model recovers per-defender coverage assignments about 88% correctly from pre-snap frames alone, against about 92% once post-snap frames are added. That suggests most coverage information is visible before the snap, and the disguise sits in the remaining minority.

### Cited Findings
- **Pre-snap-only vs post-snap coverage-assignment accuracy.** The model is a transformer trained on 2020–2023 tracking and tested on 2024 (21,567 eligible pass plays). It predicts each defender's individual coverage assignment (20 classes).
  - Windows ending at the snap (−30, −20 or −10 frames to snap): accuracy 0.883 / 0.883 / 0.882 (F1 about 0.83).
  - Windows running to pass forward or arrival: about 0.917–0.919 (F1 about 0.88).
  - Receiver–defender matchup accuracy: about 0.75 pre-snap only vs 0.894 through pass arrival.
  - About 70% of 2024 plays had every coverage defender labelled correctly at pass arrival.
  - Top-2 accuracy: 97%.
  - Reliability: high for the numbers. The labels are noisy, and the paper's own disguise-by-team figure gives no numbers in its text — [arXiv 2603.25901](https://arxiv.org/html/2603.25901v1)
- **Double coverage frequency.** Human labels had 1,179 double-coverage instances on 21,567 eligible 2024 pass plays (5.5%). High — [arXiv 2603.25901](https://arxiv.org/html/2603.25901v1)
- **Carolina Panthers, 2025.** Reliability: medium (analyst Substack; data provider not named).
  - Coverage disguise usage 41.5%, 2nd in the NFL behind Philadelphia.
  - Closed-post coverages: 397 static vs 375 rotated, so about 49% of closed-post snaps were rotated into from a different look.
  - About 70% "open" shell overall.
  - 44% man coverage, which led the NFL in 2025.
  - Source: [MatchQuarters, Panthers disguise entropy](https://www.matchquarters.com/p/panthers-defense-disguise-entropy-safety-steals)
- **Team ranking of coverage disguise.** The Rams and Eagles led the league in coverage disguise rate; ARI was 4th, CAR 5th and ATL 9th. The season is probably 2024 or 2025. Low (search snippet) — [MatchQuarters, Rams closed-to-open Cover 2 traps](https://www.matchquarters.com/p/rams-closed-to-open-cover-2-traps)
  - The catalogue's "LAR 27%" figure from the same site looks like a different metric. A disguise leader cannot have a 27% rate if the league average is about 30%. Treat the LAR 27% as unverified.
- **TruMedia middle-of-field disguise.** About 30% of snaps had disguised middle-of-field coverage, up from 25% the season before (mid-2020s). This independently confirms the 30% figure already held. Low (snippet via Yahoo/MatchQuarters search) — [Yahoo Sports, Cover 2 explainer](https://au.sports.yahoo.com/cover-2-defense-two-high-201430800.html)
- **Post-snap two-high shares** (the counterpart to the 63% pre-snap two-high).
  - TruMedia two-high usage: 20% in 2020, peaking at 22.6% in 2023. Low (snippet) — [theScore](https://www.thescore.com/nfl/news/3084522/return-of-ball-hawking-safeties-is-stifling-nfl-passing-offenses)
  - Cover 2 was 16.0% of dropbacks in 2023, up from 14.1% in 2019. Low (snippet) — [Pro Football Network](https://www.profootballnetwork.com/?p=663433)
  - The NGS 63% is pre-snap alignment only. The NFL piece says it does not account for post-snap rotation — [NFL Football Operations](https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-defensive-schemes-are-shaping-the-nfls-passing-game-in-2024)
- **NGS disguise definition.** No rates are published. The definition: "If a defense shows split-safety zone and rotates to single-high man (or spins to Cover 0), we flag it as disguised." NGS has productionised a pre-snap "what the QB sees" model but publishes no accuracy for it. High (definition only) — [NFL.com NGS 2025 metrics](https://www.nfl.com/news/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season)

### Inferences
- "Two-high" means different things in these sources. Some definitions count Quarters, Cover 6 and Cover 2 as two-high, and others count only Cover 2 / 2-man. So the gap between 63% pre-snap two-high and 20–23% "two-high" in TruMedia cannot be read directly as a 40-point disguise rate.
- The defensible league anchors for the sim:
  - The pre-snap shell is honest on about 70% of snaps (league).
  - Per team, honesty runs from about 58% (CAR, about 41.5% disguise) to about 93% (MIA, about 6.5% difference).
  - A disguise-heavy team can rotate about half of its closed-post snaps.
- The 88% vs 92% assignment-accuracy gap is a model ceiling. It says a perfect pre-snap reader would still mislabel about 12% of defender jobs. That is a useful upper bound for an elite QB's pre-snap read accuracy at the per-defender level.

### Gaps
- No published conditional matrix of the form P(post-snap one-high | pre-snap two-high), by season, was found from PFF, FTN, SIS or NGS. Team disguise tables are paywalled (FTN, PFF Premium, MatchQuarters).
- No public team-by-team disguise list for 2023 or 2024 with consistent definitions.

## Motion revealing man vs zone, and model accuracy from pre-snap movement

### Takeaway
No public figure was found for how often "a defender follows the motion" correctly means man. The published models give only indirect bounds. Per-defender assignment accuracy is about 88% from pre-snap tracking alone. The BDB-2025 student models report man/zone or coverage accuracies in the low-to-high 80s. The base rate on motion plays is 75% zone.

### Cited Findings
- A student paper on BDB-2025 data reports a CNN at 84.3% test accuracy vs a GNN at 83.7% for coverage prediction. Low (search snippet; provenance unclear) — [arXiv 2603.25901 search listing / Cloudinary PDF](https://res.cloudinary.com/dkrx3lffc/raw/upload/v1761506694/CJ/uploads/b9c86ee25ed9e7cfccdf2f0d4251ec0e.pdf)
- An earlier CNN-LSTM coverage model reached 88.9% accuracy across eight coverage types. It is cited within arXiv 2603.25901's related work, and the period of the inputs is not stated in the snippet. Low — [arXiv 2603.25901](https://arxiv.org/abs/2603.25901)
- An NGS/AWS production coverage model is reported at about 88% accuracy, with label noise named as an artificial ceiling. The system compares pre-snap predictions with post-snap outcomes to measure disguise. Low (search snippet; the page body would not load) — [AWS M&E blog](https://aws.amazon.com/blogs/media/nfl-next-gen-stats-and-aws-decode-defense-coverage-patterns)
- The BDB 2025 winners (Bajaj and Sandwar) built on SumerSports' open-sourced transformer. No accuracy figure is public in the material found. Low — [SumerSports](https://sumersports.com/the-zone/sumersports-big-data-bowl-2026)

### Inferences
- For the sim, a QB's man/zone read on motion plays can be capped at about 85–90% accuracy for elite readers. That is consistent with the model ceilings above. The always-zone baseline is 75%.

### Gaps
- No published rate of lock vs bump vs spin.
- No published "travel = man" hit rate.

## Box count, LB depth, mugged A-gap players and simulated pressure as blitz predictors

### Takeaway
No public source gives how often a mugged A-gap linebacker actually rushes, or the blitz rate by box count or linebacker depth. The published numbers are pressure outcomes by rush type, plus box-count run efficiency.

### Cited Findings
- **2024 team pressure-rate leaders by scheme** (PFF). High for the team figures. The page gives no league averages.
  - Four or fewer rushers: DEN 39.3%, down to DET 35.2% (5th).
  - Blitzes: GB 48.3%, down to IND 44.7% (5th).
  - Stunts: LAR 51.4%, down to GB 46.7% (5th).
  - CLE: 38.2% standard, 44.8% blitz, 48.6% stunt.
  - Source: [PFF, numbers behind QB pressure](https://www.pff.com/news/nfl-qb-pressure-teams-with-highest-pressure-rates-from-four-man-rushes-blitzes-stunts)
- **FTN 2024 charting.** Reliability: low (snippets).
  - QBs were pressured on 31% of dropbacks; the league median team pressure rate was 31.3%; CLE led at 41.3%.
  - The average team blitzed 1.2 points more often than in 2023; NYJ was up 11.2 points.
  - Source: [FTN](https://ftnfantasy.com/?p=157561)
- **NGS per-rusher pressure.** The average pass rusher generates pressure on 10.3% of pass-rush plays. Low (dated NGS write-up, snippet) — [NFL.com, NGS pressure probability](https://www.nfl.com/news/next-gen-stats-introduction-to-pressure-probability)
- **Simulated pressure.** PHI led the league in simulated pressures in 2025. No league rate is published. Low — [PFF](https://www.pff.com/news/nfl-5-most-effective-blitzers-from-the-2025-nfl-season)
  - SumerSports' gap-level pressure work notes that inside linebackers often rush the same gap on a delayed blitz, but gives no rate for mugged alignments — [SumerSports](https://sumersports.com/the-zone/using-play-level-context-to-adjust-pass-rusher-scouting)
- **Box count vs run efficiency** (FTN, season unclear): 3.9 yards per carry against 8+ in the box, 5.0 against 7, and 5.4 against 6. Low — [FTN](https://ftnfantasy.com/?p=5997)
  - PFF warns that box count is highly correlated with offensive personnel and formation, so heavy sets draw 8-man boxes. Box count alone does not show who rushes on pass plays. Low — [PFF](https://www.pff.com/news/nfl-effect-of-formation-team-strength-on-box-defenders)
- **Double-mug mechanics.** The Broncos double-mug both linebackers in the A gaps with the DL spread. The piece is descriptive, with no rush or drop rate. Low — [MatchQuarters](https://www.matchquarters.com/p/double-mug-mechanics-denver-broncos-pass-rush)

### Inferences
- Pressure on a blitz is about 45–48% for the top teams, against a 42.3% league blitz average (already held). Four-man rushes run about 35–39% at the top.
- A sim with true pressure behind a shown mug should therefore not reward blitzing much over a well-run stunt. The best stunt teams beat the best blitz teams on pressure rate.

### Gaps
- No public rates for any of:
  - P(rush | mugged A-gap)
  - P(blitz | 7+ box)
  - P(blitz | LB depth under 4 yds)
  - league simulated-pressure share
- These are likely in SIS/PFF/FTN paid charting. Treat them as [est] in the sim.

## Offence: tells that predict run vs pass, and model accuracy

### Takeaway
Back depth relative to the QB in shotgun is the strongest published single tell. The pass rate swings from about 20% to about 85% depending on where the back stands.

Run/pass prediction accuracy depends mainly on the inputs:
- Play-by-play models using situation and formation flags only: 60–80% league-wide, up to 86% team-specific.
- Tracking-based alignment features add about 5–10 points.
- Pre-snap images alone reach about 74%.

### Cited Findings
- **NGS back depth tell** (shotgun, exactly one RB, NGS article Oct 2021).
  - RB 2 yds behind the QB: about 20% pass.
  - RB level with the QB: about 70% pass.
  - RB in front of the QB: about 85% pass.
  - Single back 5–7 yds behind the line of scrimmage: 44% pass, league average.
  - Team tendencies vary.
  - Reliability: medium-high (NGS primary). Fetched as a snippet only; the page now returns 404 — [NFL Football Operations, "Can Next Gen Stats Help Predict Pass Plays?"](https://operations.nfl.com/gameday/analytics/stats-articles/can-next-gen-stats-help-predict-pass-plays)
- **Goyal, MIT thesis.** Four ML models on 2009–2018 play-by-play: best league-wide 80% test accuracy, best team-specific 86%. Situation (run/pass ratio in the game, win probability, score) drives prediction. Medium (thesis; pre-2018 data) — [DSpace@MIT](https://dspace.mit.edu/handle/1721.1/129909)
- **Hidden Markov play-call model.** Team accuracies range 60.2–77.9%, highest for NE. It beats similar non-sequential studies. Medium — [arXiv 2003.10791](https://arxiv.org/pdf/2003.10791)
- **CMU SURE 2025 ("Predicting Plays, Revaluing Rushers").** A pre-snap dropback model with down, distance and context reached about 70%. Adding tracking spacing and motion via GAMs added 5–10 points. Data: 2022 weeks 1–9. Medium-low (student showcase) — [CMU SURE report](https://www.stat.cmu.edu/cmsac/sure/2025/showcase/football_commanders/report.html)
- **Teklenburg, bachelor's thesis (2024).** Pre-snap images plus play-by-play text reached 74.13% test and 73.78% validation accuracy. Medium-low — [HAW Ingolstadt](https://opus4.kobv.de/opus4-haw/files/4745/I001915178Thesis.pdf)
- **NC State.** Logistic regression and random forest predicted run/pass on 75% of downs over 20 games. Low (older press summary) — [IEEE Spectrum](https://spectrum.ieee.org/statistical-model-predicts-whether-nfl-teams-will-run-or-pass)
- **Shotgun as a tell.** Teams with the QB lined up deep ran 23.5% and threw 76.5%. Low (Sharp Football, about 2017) — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/analysis/the-nfls-best-and-worst-shotgun-runners/)
  - Shotgun offset backs make the run side more predictable, which is one reason given for the 2025–26 under-centre rise. Medium (opinion) — [TSN](https://www.tsn.ca/nfl/article/why-nfl-offences-are-going-under-center-more-often-in-2026-n1-49956804/)
- **Motion is not a run/pass tell.** PFF 2025: offences are equally likely to run or pass when using motion, though specific motion types can tell more precise calls. Medium — [PFF](https://www.pff.com/news/nfl-pre-snap-motion-usage-reaches-new-highs-across-the-nfl)

### Inferences
Suggested sim calibration:
- Back depth tell in shotgun:
  - beside or level with the QB: about 70% pass
  - deeper than the QB: about 20% pass
  - pistol or in front of the QB: about 85% pass
- An AI defender reading situation only should top out near 70–75% run/pass accuracy.
- Adding alignment pushes it toward about 77–80%.
- Team-specific film study can reach about 80–86%.

### Gaps
- No public figure for:
  - offset side vs run side
  - OL splits or stance as a league-wide tell (only single-player anecdotes)
  - personnel-by-formation run rates for current seasons (paywalled)
- The NGS back-depth article could not be re-fetched (404). Its numbers rest on a search summary.
