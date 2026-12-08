# Reaction and read times in pro American football

Scope note: this file adds to E:/football/reports/NFL pass play timing.md and E:/football/reports/Pre snap triggers and motion.md. These numbers are already there and are not repeated: PFF time to throw by season (2.70-2.86 s), the release curve (52% by 2.5 s, 70% by 3.0 s), read shares (76/11/13), play-action +0.4 s, WR screen 1.6 s, NGS time to pressure of 2.9 s, Pass Rush Win Rate at 2.5 s, separation at the throw and at the catch, and motion and snap timing (arXiv 2502.16313). Reliability tags used here: **[league tracking]** means NGS figures published by NFL.com or quoted by ESPN. **[analyst]** means PFF, SumerSports or Substack write-ups. **[peer-reviewed]** means a journal paper. **[preprint]** means arXiv. **[secondary]** means a figure relayed by an aggregator or search summary.

## QB time to throw by read, concept and drop; time to pressure and time to sack

### Takeaway
No public source gives the average time to throw split by read number (first read, next read, checkdown) or by drop type. PFF keeps those splits behind its paywall. The only new public anchors are for sacks: a sack takes about **3.8 s** on average, older PFF data, while NGS gives about **3.7-3.9 s** for individual interior rushers in the late 2010s. Both are roughly 0.9 s later than the 2.9 s time to pressure.

### Cited Findings
- **Average time to sack: 3.8 s** (snap to sack). The same sample had **305 sacks that took 5 s or more**. The data is PFF charting, and the article is from 2013, so the sample is probably the 2012 season or 2008-12. **[analyst, older era]** — [PFF, "The Overrated Sack" (Elsayed, 2013)](https://www.pff.com/news/the-overrated-sack)
- That same PFF article gives sacks under 3 s a heavier positive grade, and Von Miller had 9 sacks in under 3 s that season. The implication is that a sub-3 s sack is the "rusher beat his man" type, as opposed to a coverage sack. **[analyst, older era]** — [PFF](https://www.pff.com/news/the-overrated-sack)
- **Individual NGS average time to sack, interior rushers:** Aaron Donald was quickest at **3.73 s**, and Kawann Short averaged **3.93 s** over three seasons. The source covers NGS since 2016, and the article date is not clear, likely about 2018-19. **[league tracking via secondary]** — [inkl / Panthers wire summary](https://www.inkl.com/news/panthers-now-have-2-of-nfl-s-top-3-dts-in-fastest-average-time-to-sack-since-2016)
- **Checkdown timing for one QB:** Derek Carr's checkdowns averaged **2.6 s** in one season, and **2.98 s** over two other seasons according to a separate PFF piece. These are the only public checkdown time-to-throw values found. **[analyst, single QB]** — [PFF, Captain Checkdown series](https://www.pff.com/news/nfl-captain-checkdown-quarterbacks-checkdown-passes-2023); [PFF 2022 edition](https://www.pff.com/news/nfl-captain-checkdown-the-quarterbacks-who-most-and-least-rely-on-checkdown-passes-2022)
- PFF notes that **every NFL team averages under 4.00 s** time to throw, which "leaves little time" to progress from the first read to the checkdown. This is the analyst's framing, from 2025. **[analyst]** — [PFF next-read/checkdown part 2](https://www.pff.com/news/fantasy-football-examining-the-next-read-and-checkdown-passing-games-for-fantasy-football-part-2)
- **QB response window after a pressure threat (SumerSports frame-level study):**
  - A "threat" is the first frame where the pressure probability passes 0.5 after rising at least 0.2 since the snap. The median threat falls "roughly halfway between the snap and the throw".
  - A **"quick release" is a throw within 1 s of the threat**. "Holding" means 1 s or more.
  - Median sack expectation is **10% for all pressures at the moment the pressure arrives**, and 4% for an individual rusher.
  - QB hot-release rate over expected is stable from year to year (r up to **0.74**, almost 0.8 for QBs who changed teams). Pocket movement is less stable (r **0.27**).
  - Seasons covered are 2018-2025. **[analyst, proprietary tracking]** — [SumerSports, "From Pressure to Sack"](https://sumersports.com/the-zone/from-pressure-to-sack-a-frame-level-study)

### Inferences
- With pressure at about 2.9 s (NGS) and sacks at about 3.7-3.8 s, a pressure takes roughly **0.8-0.9 s to become a sack**. That is consistent with a QB reaction-plus-escape window of about 1 s, which matches SumerSports' choice of 1 s as the line between a quick release and holding the ball. The arithmetic is mine, and the two figures come from different eras and providers.
- The fact that a QB's hot-release tendency is stable from season to season (r ≈ 0.74) supports giving each QB a persistent "react to pressure" rating rather than a random reaction delay.

### Gaps
- No public time to throw by read number, by concept (quick game, dropback, play-action already covered) or by 3/5/7-step drop. PFF's "The perfect timing: a deeper dive into time-to-throw data" is behind the premium sign-up ([link](https://www.pff.com/news/nfl-the-perfect-timing-a-deeper-dive-into-time-to-throw-data)).
- No current (2018+) league-wide average time to sack. The table in PFF's 2013 snap-to-sack piece did not render. NGS leaderboards may carry the figure, but they were not reachable as static text.

## Defender reaction to the snap (get-off) and to the throw (DB break and closing)

### Takeaway
NGS defines **get-off** as the time from the snap to crossing the line of scrimmage. Elite edge rushers average about **0.70-0.76 s**, and the single-season best since 2018 is about **0.57-0.63 s** (T.J. Watt). Elite interior rushers are about **0.9 s**. A single-play best is **0.33 s**. No public league-average get-off was found. No public source measures how quickly a DB reacts after the QB releases the ball.

### Cited Findings
- **Definition:** NGS Get-Off is "the average time it takes for a defensive player to get past the line of scrimmage after the snap". **[league tracking]** — [NFL.com Week 12 NGS](https://www.nfl.com/news/11-outrageous-next-gen-stats-entering-week-12); [StatsBomb](https://blogarchive.statsbomb.com/articles/football/breaking-down-a-pass-rush-using-advanced-data/)
- **T.J. Watt in 2020:** on average he was "a quarter yard past the line of scrimmage" at **0.63 s**. That was the fastest get-off of any player in 2020 and the two prior seasons (2018-20). **[league tracking via ESPN]** — [ESPN (Oct 2020)](https://africa.espn.com/nfl/insider/story/_/id/30170361/steelers-star-tj-watt-nfl-fastest-pass-rush-get-how-does-numbers-show)
- **Rusher alignment in the same ESPN piece:** the NFL average was **1.31 yd** from the centre (min. 60 rushes from the line). Watt lined up 0.99 yd from the centre, the only player inside 1 yd. Alignment was measured to the base of the neck. **[league tracking via ESPN]** — [ESPN](https://africa.espn.com/nfl/insider/story/_/id/30170361/steelers-star-tj-watt-nfl-fastest-pass-rush-get-how-does-numbers-show)
- **2022 partial season:** Watt's **0.57 s** would have been the fastest recorded since 2018, and Huff averaged **0.67 s**. These are early-season figures. **[league tracking, secondary summary]** — [NFL.com NGS Week 6 photos](https://www.nfl.com/photos/next-gen-stats-compelling-figures-that-could-shape-week-6)
- **2022:** Myles Garrett's average pass-rush get-off was **0.73 s**, the fastest in the NFL (min. 100 snaps). **[league tracking]** — [NFL.com Week 12](https://www.nfl.com/news/11-outrageous-next-gen-stats-entering-week-12)
- **2024:** Garrett averaged **0.70 s**, the quickest among players with at least 200 pass-rush snaps. **[league tracking]** — [NFL.com NGS 2024 All-Pro defense](https://www.nfl.com/news/next-gen-stats-2024-all-pro-team-defense-special-teams)
- **2025 (season to date at publication):** Jonathon Cooper was first at **0.73 s** and Nik Bonitto third at **0.76 s**, min. 150 rushes. **[league tracking via ESPN]** — [ESPN, Bonitto](https://africa.espn.com/nfl/story/_/id/46859882/nik-bonitto-broncos-first-step-pass-rush-defensive-player-year-candidate)
- **Interior versus edge for one player:** a defender had the 4th-fastest get-off from the interior at **0.90 s** and the 5th-fastest from the edge at **0.72 s**. Interior get-off is therefore about 0.15-0.2 s slower even among the leaders, partly because the line-crossing geometry differs. **[league tracking, secondary summary]** — [NFL.com NGS 2024 All-Pro defense](https://www.nfl.com/news/next-gen-stats-2024-all-pro-team-defense-special-teams)
- **Single-play extreme:** Micah Parsons crossed the line of scrimmage **0.33 s** after the snap. **[league tracking]** — [NFL.com Week 12](https://www.nfl.com/news/11-outrageous-next-gen-stats-entering-week-12)
- **Get-off and winning:**
  - Pass-rush win rate correlated **-0.51** with NGS get-off over 2017-21, so a faster get-off means a higher win rate.
  - Rushers "tend to carry their get-off times with them" from season to season.
  - **[analyst, secondary]**: this comes from the search summary of FiveThirtyEight. The original page now redirects and could not be verified directly. — [FiveThirtyEight (dead link)](https://fivethirtyeight.com/features/the-nfl-has-a-new-way-to-measure-the-explosiveness-of-pass-rushers)
- **DB closing after the throw:** the only metric found is StatsBomb/Hudl "DB closing speed", which counts frames from the pass to the ball's arrival. No values are published in the accessible text. **[analyst]** — [StatsBomb](https://statsbomb.com/?p=126513)
- **Hudl IQ receiver get-off:** defined as the yards gained in the first second, so it combines snap reaction with acceleration. No league values are in the accessible text. **[analyst]** — [Hudl IQ physical metrics](https://www.hudl.com/blog/hudl-iq-our-new-contextualized-physical-metrics)

### Inferences
- For the sim, a plausible get-off distribution for edge rushers is a **median of about 0.8-0.9 s, an elite tail of 0.70-0.76 s and a ceiling of about 0.6 s as a season average**, with single snaps down to about 0.33 s on a timed snap. Interior rushers would run about **+0.15-0.2 s** slower. The median is my estimate. Only leader values are published, and the league average is not.
- A single-rep 0.33 s sits close to lab simple reaction time plus a step or two. It implies snap anticipation (snap-count timing), not pure reaction. That supports the existing model in which predictable snap timing lets rushers gain time.
- ESPN measures receiver openness **0.2 s before release** because defenders react to the QB's motion (see the prior report). The defender's reaction to the throw is therefore partly anticipatory and should be modelled as starting from the QB's throwing motion, not from ball release.

### Gaps
- No league-average NGS get-off and no distribution by position.
- No published time from QB release to a DB's first break step. The Big Data Bowl write-ups found use pass_forward as a window but report no reaction latency.

## Linebacker read and trigger time: run vs pass, and how long play-action holds linebackers

### Takeaway
The public tracking work measures how far play-action moves linebackers, not when they trigger. Against outside-zone play-action, linebackers move about **2.3 yd laterally and 1.1 yd vertically within 0.5 s** of the fake. Peer-reviewed work confirms a trade-off: linebackers who are aggressive against the run get pulled further by play-action.

### Cited Findings
- **Lateral bite distance:**
  - Definition: the linebacker's largest y-displacement from his position at the snap, within **0.5 s after the play-action event**.
  - Outside-zone play-action averaged **2.29 yd** lateral, the highest of any run concept, and **1.07 yd** vertical, the 3rd highest.
  - Outside zone had nearly three times as many linebacker observations as the next concept, power (552).
  - Data: 2021 NFL weeks 1-8, with Big Data Bowl 2023 data plus PFF charting. **[analyst write-up]**
  - Source: [Ferraiola, "Lateral Bite Distance"](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)
- **Bite distance over expected and play-action results:** bite distance over expected has a weak relationship with EPA per play, but a stronger one than lateral bite distance alone. **[analyst]** — [Ferraiola](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)
- **Eager & Seth (2023), *Journal of Quantitative Analysis in Sports*:**
  - Metric: "Bite Distance Under Expected" (BDUE) on play-action, alongside a run-defense gap-control metric (GCOE).
  - Seasons: 2017-2020 NFL.
  - Finding: the two metrics are "heavily correlated", which means linebackers trade run aggression against play-action vulnerability.
  - No coefficients or yard values appeared in the accessible abstract or press text.
  - **[peer-reviewed]** — [JQAS doi:10.1515/jqas-2022-0091](https://doi.org/10.1515/jqas-2022-0091); [SumerSports summary](https://sumersports.com/the-zone/sumersports-eager-and-seth-publish-paper-on-linebacker-analysis/)
- **Linebacker wasted distance on play-action:** an earlier FiveThirtyEight NGS analysis found that the average wasted distance linebackers travelled on play-action was "remarkably stable", no matter how many play-action passes were called in a game. Play-action does not lose its effect with overuse. **[analyst, secondary; original link now redirects]** — [FiveThirtyEight](https://fivethirtyeight.com/features/can-nfl-coaches-overuse-play-action-they-havent-yet)
- **Review method:** a blended charting and tracking review measures play-action displacement as the change in a linebacker's y-coordinate relative to an expectation built from play and opponent features. **[analyst review]** — [Using Tracking and Charting Data to Better Evaluate NFL Players (PDF)](https://global-uploads.webflow.com/5f1af76ed86d6771ad48324b/62277108aa6418d7ad034bb3_Using%20Tracking%20and%20Charting%20Data%20to%20Better%20Evaluate%20NFL%20Players_A%20Review%202.pdf)

### Inferences
- A displacement of 2.3 + 1.1 yd in 0.5 s needs a linebacker moving at roughly 4-5 yd/s within half a second. That implies linebackers commit to the run fake almost immediately, probably within about 0.2-0.3 s of the mesh. They do not wait to read. This is an estimate derived from kinematics and is not published.
- Play-action holding the linebacker is better modelled as a displacement, about 1-3 yd depending on the run concept (outside zone the most), plus a recovery time. A fixed "frozen for X s" value fits the evidence less well. It also matches the measured +0.4 s time to throw on play-action, which buys the window behind the linebackers.

### Gaps
- No published "time to first downhill step" for linebackers on runs versus passes, and no linebacker trigger-time distribution.
- No published duration for how long play-action holds linebackers in seconds.

## Receiver separation timing (time to open)

### Takeaway
Nothing new was found beyond the snapshots already in the timing report. No public source publishes separation as a function of time since the snap, or a "time to open".

### Cited Findings
- Hudl's receiver "get-off" (yards in the first second) is the only public receiver timing metric found, and the accessible page gives no values. — [Hudl](https://www.hudl.com/blog/hudl-iq-our-new-contextualized-physical-metrics)
- A Big Data Bowl 2026 write-up notes that the competition data splits tracking into pre-throw and post-throw files, and that computing separation accurately was the main difficulty. It gives no separation-over-time figures. **[analyst blog]** — [The Data School](https://www.thedataschool.co.uk/james-gastaldello/dashboard-week-day-4-62)

### Inferences
- The sim should keep calibrating to the separation snapshots in the existing report: about 3.4 yd at release and 1.5-2.4 yd at the catch.

### Gaps
- No time-to-open curve by route. This would need restricted tracking data, which is out of scope.

## Human perception and reaction research applied to football (fallback)

### Takeaway
In the lab, college football players react on a two-choice task in about **360 ms**, no faster than non-athletes (372 ms). Their edge is in suppressing a conflicting cue (a smaller Simon effect), mainly for RBs and WRs. Video occlusion training cut decision response time by about **100 ms** in youth players.

### Cited Findings
- **NCAA Division I study (Frontiers in Psychology, 2018):**
  - Sample: 276 football players, of which 156 offence, 112 defence and 8 kickers.
  - Task: a Simon two-choice reaction task.
  - Mean RT was **361 ms for players against 372 ms for 32 non-athlete controls**, with accuracy of 88.0% against 90.1%.
  - Offence averaged 361 ms and defence 358 ms.
  - Simon conflict cost was **28.3 ms for players against 38.5 ms for controls**. RBs (about 16 ms) and WRs (about 25 ms) were significantly better than controls. OL, LB, QB, DL, DB and TE were not.
  - **[peer-reviewed]** — [Frontiers in Psychology 2018, 9:1496](https://www.frontiersin.org/journals/psychology/articles/10.3389/fpsyg.2018.01496/full)
- **NFL offensive linemen (2024):** among 85 linemen drafted 2014-2021, lower accuracy on a choice reaction time task was linked to more false starts. Tackles committed more false starts per game than guards. Millisecond values were not in the accessible abstract. **[peer-reviewed]** — [EBSCO abstract](https://www.ebsco.com/articles/sports-and-leisure/04ab46bc-19d7-5b63-9a83-182787b2561e/the-relationships-between-reaction-time-scores-and-false-start-penalties-of-offensive-linemen-in-the-national-football-league-nfl/)
- **Reviews of defensive decision-making reaction time** list cognitive fatigue, age, experience, position, expectancy, uncertainty and visual ability as factors. **[peer-reviewed review]** — [Mississippi State, Int. J. Industrial Ergonomics 2020 (PDF)](https://www.hpc.msstate.edu/publications/docs/2020/03/164611-s2.0-S0169814119303336-main.pdf)
- **ESPN Sport Science (2011):** college QBs reacted to an infrared light in about **two-thirds of a second** (~0.67 s). This is a lab-style stunt, relayed second-hand. **[secondary, low reliability]** — [LiveStrong](https://www.livestrong.com/article/464899-the-importance-of-reaction-time-in-football/)
- **Video temporal-occlusion training (Nimmerichter et al., 2015, *Sports*):**
  - Sample: youth academy players aged about 14, n = 34. The sport is most likely association football (soccer); the paper is from an Austrian academy.
  - Decision response time fell from **410 to 310 ms** with training, against 430 to 450 ms for controls.
  - Correct decisions rose from 22.2 to 29.8 out of 40.
  - Reactive-agility sprint time fell from 2220 to 1940 ms.
  - **[peer-reviewed, different sport and age]** — [PMC5968940](https://pmc.ncbi.nlm.nih.gov/articles/PMC5968940)
- **High-school QB occlusion training (Sports 2020):** four QBs, single-subject design. It found moderate evidence of faster reaction time and no proven gain in decision accuracy. **[peer-reviewed, tiny sample]** — [MDPI Sports 8(2):18](https://www.mdpi.com/2075-4663/8/2/18)

### Inferences
- A floor for any sim "read-and-react" delay on an unambiguous cue is about **0.3-0.4 s** of perception plus decision, before movement. Get-off values of 0.6-0.9 s are therefore reaction (with snap anticipation for the best) plus about 1 yd of movement.
- The lab data says pro-level differences come less from raw reaction speed than from anticipation and from ignoring misleading cues. For a sim, awareness or processing ratings should mainly cut **anticipation error and decoy susceptibility** (for example play-action bite distance), with only small changes to a base reaction delay of about 0.35 s.

### Gaps
- No peer-reviewed millisecond data was found specifically for NFL QB decision time on a full-field read, or for linebacker run/pass diagnosis time.
- Combine-style reaction tests are not public in ms form.
