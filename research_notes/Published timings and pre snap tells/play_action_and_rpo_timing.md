# Play-action and RPO timing effects in pro football

Scope note: E:/football/reports/Pro defensive keys and run fits.md already holds these figures, so they are not repeated here: Ferraiola lateral bite (2.29 yd lateral / 1.07 yd vertical, outside-zone PA, 2021, 0.5 s window); Eager and Seth BDUE/GCOE trade-off; FiveThirtyEight's ~7.5 yd of Mike wasted movement per PA pass; PFF 2025 PA EPA (+0.054 vs -0.031); the Sharp 2018 11-personnel cut (8.7 vs 6.2 YPA); and PFF RPO 2021–25 averages (4.53 yd, 52.3% success, ~3/4 handoffs, Mahomes 1.17 s). E:/football/reports/NFL pass play timing.md already has PA release about +0.4 s (3.1 vs 2.7 s), boot 2.08 s and PA cross 2.89 s. The figures below are new, or extend those.

Reliability tags: **High** = primary tracking or charting source with the definition stated. **Medium** = named analytics outlet whose method is only partly stated, or a secondary write-up of a primary study. **Low** = search snippet or aggregator that I could not open, or no season or source given.

## Q1. Linebacker and safety bite on play-action, and its link to run success or run rate

### Takeaway
The published consensus (Baldwin 2018, Hermsmeyer 2018) is that play-action works whatever a team's run volume or run efficiency, and linebacker movement on fakes does not shrink as play-action volume rises. No new public source gives bite in tenths of a second. Displacement in yards (already in the reports) is still the only measured unit.

### Cited Findings
- 2018, QBs with 100+ attempts: **+1.39 yards per attempt** on play-action against all other plays. The same piece found middle-linebacker "wasted" movement stayed roughly flat as a team's play-action volume rose. It argues the coaches' informal cap of about **6–9 fakes per game** is too low. Medium: the page now redirects, and these numbers come from search summaries of the article — [FiveThirtyEight, Hermsmeyer](https://fivethirtyeight.com/features/can-nfl-coaches-overuse-play-action-they-havent-yet)
- Baldwin (Football Outsiders, 2018) found that **neither run volume nor run efficiency** predicts play-action efficiency. In a Sloan Review interview he described tracking linebackers who "kept moving forward towards the run" on play-action regardless. Low–Medium: the original FO article was not retrievable, and this comes from secondary summaries — [MIT Sloan Review](https://sloanreview.mit.edu/?p=70266); [Cornell INFO2040 blog summary](https://blogs.cornell.edu/info2040/2019/10/20/passing-and-rushing-plays-in-the-nfl)
- A separate analysis of 2015–2018 data found a non-significant (though positive) correlation between a team's play-action usage rate and its play-action efficiency. Low: snippet only — [Cornell INFO2040 blog](https://blogs.cornell.edu/info2040/2019/10/20/passing-and-rushing-plays-in-the-nfl)
- Counterpoint: an SI film piece notes the lack of statistical proof that run success drives play-action, which is consistent with the above. Its framing is qualitative — [SI](https://www.si.com/nfl/seahawks/news/film-breakdown-jordyn-brooks-brings-run-dominance-to-seahawks)
- Ferraiola measured lateral bite as the change in a linebacker's y-coordinate from the snap to his movement range shortly after the fake, using 2023 Big Data Bowl tracking (2021, weeks 1–8). The **threat of the run** (lateral OL flow, concept) drives lateral bite, not the team's season run success. Medium — [Ferraiola](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)

### Inferences
- For the sim, bite should key off the **current play's run look** (OL flow, back path, concept) and defender discipline, not off the offense's season rushing EPA or run rate. A small run-rate term is defensible only as a tendency prior, and no published number supports one.
- Since movement does not decay with play-action volume, the sim should not apply a strong "they've seen it all game" fatigue to fakes.

### Gaps
- No public study reports bite **duration** (how long until a linebacker reverses) in seconds. The FiveThirtyEight 7.5 yd total path implies a recovery phase, but its timing is unpublished.
- No public safety-specific bite distance in yards was found. Safety evidence is film-based only.
- Baldwin's original 2018 FO article and its exact coefficients could not be retrieved.

## Q2. Time to throw, pressure and sacks: play-action against straight dropback, and boot/naked against under-centre fakes

### Takeaway
Play-action adds about 0.3–0.4 s to time to throw (consistent with the existing report). Designed rollouts, 82% of which carry a fake, are the most efficient dropback type in NGS data (+0.12 vs +0.02 EPA/dropback). No public league-wide split of pressure or sack rate for play-action against non-play-action, or boot against under-centre fakes, was found.

### Cited Findings
- 2020, NGS dropback types: **designed rollouts +0.12 EPA per dropback vs +0.02 for straight drops.** **82%** of designed rollout passes included play-action, and rollouts went to the **right 71% / left 29%** of the time. A designed rollout is a dropback where the QB follows a planned path out of the pocket. High (NGS primary) — [NFL.com NGS 2021 metrics](https://nfl.com/news/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2021-nfl-season)
- PFF data via a team blog: average time to throw is about **3.0 s on play-action vs 2.7 s on other plays.** Medium–Low: the page did not load, and the season is likely 2022–23 — [Da Bears Blog](https://www.dabearsblog.com/2023/fields-in-focus-play-action-time-to-throw). This agrees with the existing report's 3.1 vs 2.7.
- League time to throw has risen every season since 2020, reaching **2.86 s in 2025** (regular season) and **2.98 s** in the 2025 postseason. aDOT went from 8.2 to 9.7 over the same split. High (PFF charting) — [PFF time-to-throw trends](https://www.pff.com/news/nfl-quarterbacks-are-holding-the-ball-longer-than-ever-the-trends-behind-time-to-throw); [PFF playoffs QB play](https://www.pff.com/news/nfl-playoffs-have-exposed-a-decade-low-standard-of-quarterback-play-2025)
- A QB who holds the ball **3.0+ s** is pressured on **more than 60%** of those dropbacks. Medium: PFF, season not stated in the snippet — [PFF, The Perfect Timing](https://www.pff.com/news/nfl-the-perfect-timing-a-deeper-dive-into-time-to-throw-data)
- 2024: pressured plays averaged **3.6 s** elapsed against **1.4 s** on clean-pocket plays. Low: the clean-pocket figure looks like time to throw on quick game, and the definition is unclear — [Yahoo Sports](https://sports.yahoo.com/article/much-does-pressure-matter-defense-143726338.html)
- Pressures inside **2.0 s** are much more likely to come from a **free (unblocked) rusher**, while 2–3 s pressures more often come from failed blocks. This is relevant to naked boots, where the backside edge is left unblocked by design. Medium — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/analysis/pressure-timing-data-patrick-mahomes-josh-allen-lamar-jackson/)
- 2018 early downs: **10-personnel play-action "dramatically increased sack rate"** and lowered success and YPA. No figure was given. Medium — [Sharp, Best Time to Utilize Play Action](https://www.sharpfootballanalysis.com/analysis/the-best-time-to-utilize-play-action/amp/)
- Single-team datapoint: Patriots' under-centre play-action pressure rate **43.6% (20th in the league)**. This implies a league range around ~40%+ on under-centre fakes, well above the all-dropback league pressure rate of **22.0%** (PFR 2025). Low: the definitions differ (PFF vs PFR), and the season was not confirmed in the snippet — [Pride of Detroit](https://www.prideofdetroit.com/detroit-lions-analysis/181038/new-england-patriots-vs-detroit-lions-preview-6-key-stats); [PFR 2025 advanced passing](https://www.pro-football-reference.com/years/2025/passing_advanced.htm)

### Inferences
- Under-centre play-action plausibly carries roughly double the all-dropback pressure rate (longer hold plus a turned back). It still nets positive EPA because of air yards and YPA. Treat this as an estimate to tune until a league split is found.
- Boot/naked: the release is fast (2.08 s in the existing report), and an unblocked edge makes early (<2 s) pressure the main failure mode. Model it as "fast throw or early free-rusher pressure", not as a long-developing sack.
- The rollout direction bias (71% right) matters for right-handed QB animation and defensive tendencies.

### Gaps
- No public league-wide pressure or sack rate for PA against non-PA, or for boot against under-centre PA, in 2018–2026. PFF and SIS hold these behind paywalls.

## Q3. Separation, air yards and EPA by fake type (under centre vs shotgun)

### Takeaway
Since 2021, under-centre dropbacks have produced about 0.11 EPA/play against 0.04 from shotgun/pistol, and the whole gap is attributed to play-action. Without fakes the two are equal. Play-action raises aDOT by roughly 1.5–4 yards in the 2018 personnel splits. No public separation split by fake type was found.

### Cited Findings
- Pass dropbacks since 2021: **under centre 0.11 EPA/play vs shotgun/pistol 0.04**. "Without play fakes the two alignments were essentially equally efficient." Week 1 2026: about **75% of under-centre dropbacks had a play fake vs 9.5% of shotgun/pistol** dropbacks. Medium: the EPA source is not named — [TSN/ESPN](https://www.tsn.ca/nfl/article/why-nfl-offences-are-going-under-center-more-often-in-2026-n1-49956804/)
- League under-centre snap share: **54% (2012), 42.2% (2013), 29% (2023), 30.5% (2024), 35% (2025), 42.5% (Week 1 2026)**. Medium — same source
- 2018, early downs only (success / YPA / aDOT), with play-action vs without. Medium (Sharp, provider unnamed) — [Sharp](https://www.sharpfootballanalysis.com/analysis/the-best-time-to-utilize-play-action/amp/)

  | Personnel | Formation | With PA | Without PA |
  |---|---|---|---|
  | 11 | Under centre | 52% / 8.7 / 9.2 | 47% / 6.2 / 7.6 |
  | 11 | Shotgun | 51% / 7.2 / 7.0 | 50% / 6.7 / 7.4 |
  | 12 | Under centre | 50% / 8.4 / 10.3 | 55% / 8.2 / 8.0 |
  | 12 | Shotgun | 54% / 8.6 / 9.0 | 52% / 6.6 / 6.5 |
  | 21 | Under centre | 52% / 8.5 / 10.0 | 55% / 8.6 / 6.9 |
  | 21 | Shotgun | 51% / 7.4 / 5.8 | 52% / 6.1 / 5.2 |

  Sharp's conclusion is that the PA gain is largest under centre from 11 personnel and from shotgun in 12/21. Under centre in heavy personnel adds aDOT but no efficiency.
- 2025 regular season: Sam Darnold's **11.0-yard aDOT** off play-action led all passers. The league all-pass aDOT was about **8.2**. Medium — [PFF Super Bowl 60 insights](https://www.pff.com/news/nfl-pff-grades-and-data-key-insights-for-super-bowl-60); [PFF playoffs](https://www.pff.com/news/nfl-playoffs-have-exposed-a-decade-low-standard-of-quarterback-play-2025)
- Play-action passing has been above **50% success** in the past two seasons (nflfastR). Low: blog snippet, seasons are probably 2023–24 — [Cole Jacobson](https://colejacobson.substack.com/p/two-minute-drill-value-of-the-unexpected)

### Inferences
- The sim should treat "fake from under centre" as the strong fake (bite multiplier >1) and "shotgun fake" as weaker on average. Heavy personnel already pulls the box in, so a shotgun fake there still pays. The 0.11 vs 0.04 EPA gap is the outcome target to calibrate against.
- The aDOT uplift with play-action (+1.6 to +3.1 yd under centre in 2018) gives a target for how much deeper route windows open.

### Gaps
- No public NGS or PFF **separation** (yards at the catch or throw) split for PA vs non-PA, or by fake type.
- No public EPA split by "hard fake" (full mesh, OL run-block) against a token fake.

## Q4. RPO pull/give rate, branch success, and conflict-defender timing

### Takeaway
RPO usage peaked at 10.52% of plays in 2023 and fell to 7.95% in 2025. About 70–75% of RPOs end as handoffs, but team rates range from about 50% (Rams, Texans) to 93% (Jaguars). The pass branch is out in about 1.2 s for the fastest decider and about twice that for a slower one. No public source gives per-branch success or a measured conflict-defender reaction time.

### Cited Findings
- PFF RPO share of offensive plays by season: **2016 3.84%, 2017 6.14%, 2018 7.85%, 2019 7.63%, 2020 8.66%, 2021 9.86%, 2022 9.97%, 2023 10.52%, 2024 8.96%, 2025 7.95%.** High (PFF charting) — [PFF RPO five-season review](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- 2025 situational RPO rate: **early downs 9.0%, third down 5.0%, fourth down 3.1%; quarters 1–3 8.4%, fourth quarter 7.0%, overtime 4.9%.** High — same source
- 2025 RPO run share (designed handoffs as a share of each team's RPOs): **JAX 93.2%, CLE 90.9%, NYJ 89.6%, BAL 88.6%, DET 88.0%**. Rams and Texans were the only teams at about **50/50**. High — same source
- 2018: **69.2% of RPOs ended as handoffs.** Medium: PFF snippet — [PFF, RPOs and the NFL 2021](https://www.pff.com/news/nfl-rpos-and-the-nfl-what-you-need-to-know-ahead-of-the-2021-nfl-season)
- Decision speed: Mahomes averaged **1.17 s** to throw on RPOs over four seasons. Hurts took "nearly twice as long" (about 2.3 s, derived). High for Mahomes, Medium for the derived Hurts figure — [PFF](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons)
- Explosives: only **20 RPOs gained 30+ yards in 2025.** RPO yards per play "settled near 4.5" after early-era ~5.0. Team best in 2025: ATL **6.3** yd/RPO, MIA 6.2, BUF 5.7. ATL ran **0 RPOs in 107 clutch plays** (third/fourth down, fourth quarter, one-score games). High — same source
- Volume leaders since 2020: RPO pass attempts Mahomes 391, Rodgers 287, Allen 268, Hurts 267, Tua 204. Stafford had **13 TDs on 23 RPO plays in 2025**. High — same source
- Eagles 2022 (SIS data): **22.9%** of plays were RPOs (258 of 1,124), producing **23.2%** of their yards. League RPO pass average fell from **5.73 to 4.99** yards and rush average from **4.52 to 4.2** between consecutive seasons (probably 2021→2022). Low–Medium: snippet, page now 404 — [The 33rd Team](https://www.the33rdteam.com/?p=54732)
- Coaching mechanics: the QB reads the conflict linebacker during the ride. The key post-snap cue is the **linebacker stepping toward the run**, and the QB pulls and throws (e.g., slant) if the window opens. Pulling too early is coached out by "riding" the mesh so the run can declare. A slow decision risks an illegal-man-downfield penalty because linemen are run-blocking. Each added blocker adds one gap that the defence must fit (10 pers. = 6 gaps, 11 = 7, 12 = 8). Coach-sourced, no numbers on timing — [Emory Wilhite](https://emorywilhite.substack.com/p/teaching-defensive-structures-rpos); [USA Football](https://blogs.usafootball.com/blog/7047/learn-how-nfl-offenses-use-rpo-s); [Coach and Coordinator](https://coachandcoordinator.com/?p=13935)

### Inferences
- Set the sim's RPO give rate as a team/QB trait from roughly 50% to 93% (league mean about 70–75%). The pass branch fires at about 1.1–1.3 s for elite fast deciders and about 2.0–2.4 s for slower ones. The defender's window to be right equals that release time minus his read delay.
- The illegal-man-downfield rule (linemen ≤1 yard downfield at the throw) is the natural hard cap on how late a pass branch can come in the sim.
- The ATL clutch avoidance and the third-down rate (5% vs 9% early) support a situational multiplier of about 0.55× on third down and 0.35× on fourth down for RPO calls.

### Gaps
- No public per-branch (give vs pull/throw) success rate or EPA for 2018–2026. PFF gives only blended RPO numbers.
- No QB keep (third-option run) rate.
- No measured conflict-defender reaction time or depth; only coaching descriptions exist. Ticks for the conflict defender must stay estimates.
