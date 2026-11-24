# NFL QB dropback timing and reads (when he throws, to which read)

Scope note: about 17 searches and fetches. Most PFF and NGS bucket tables are behind a paywall or published only as chart images. As a result, the public numbers are patchy for these: the bucket shares, outcomes by bucket, aDOT by bucket and the league first-read share. The gaps are stated in each section. "TTT" means time to throw: snap to release. Note that PFF and NGS measure it slightly differently, and their averages are not interchangeable.

## 1. League time to throw: average, distribution, QB spread

### Takeaway
Under PFF's measure, the league average TTT runs from about 2.70 s (2020) to 2.86 s (2025), and it has risen every year. Qualified QBs average about 2.45-3.3 s. Roughly half of all dropbacks end in a release by 2.5 s, and about 70% by 3.0 s. A sim average stuck at about 2.2 s is around 0.6 s too fast.

### Cited Findings
- PFF league average TTT by season: 2020 2.70 s; 2021 2.73; 2022 2.76; 2023 2.79; 2024 2.81; 2025 2.86 s. It "has increased every year since 2020". — [PFF, "holding the ball longer than ever" (2026)](https://www.pff.com/news/nfl-quarterbacks-are-holding-the-ball-longer-than-ever-the-trends-behind-time-to-throw/)
- 2025 extremes (PFF): fastest Davis Mills at 2.55 s, slowest Shedeur Sanders at 3.30 s. Individual QBs: Lamar Jackson 3.21 / 3.20 / 3.16 s (2023 / 24 / 25); Russell Wilson 3.07 → 2.84 → 2.76; Joe Flacco 2.78 → 2.62 → 2.60; Stafford 2.60 / 2.61 / 2.65 / 2.74 (2022-25); Trevor Lawrence 2.50 s (2022) and 2.90 s (2025). — [PFF (2026)](https://www.pff.com/news/nfl-quarterbacks-are-holding-the-ball-longer-than-ever-the-trends-behind-time-to-throw/)
- 2025 (PFF, 38 QBs with 200+ dropbacks): only Aaron Rodgers (2.46 s) and Tua Tagovailoa (2.49 s) averaged under 2.50 s. The 12 quickest QBs ranged 2.46-2.64 s. — [PFF fantasy, first-read efficiency (2026)](https://www.pff.com/news/fantasy-football-evaluating-first-read-efficiency-and-2026-volume-projections)
- 2023 league average 2.80 s (NGS-based fantasy review). Quickest: Tagovailoa, Mac Jones, Lawrence, Siemian, Burrow. — [RotoBaller 2023 NGS review](https://rotoballer.com/next-gen-stats-review-2023-quarterbacks/1342687)
- Lamar Jackson's PFF TTT: 3.23 s in 2018 (ranked 37th of qualifiers) and 2.98 s in 2019. — [PFF TTT distribution study (2019)](https://www.pff.com/news/pro-pff-data-study-comparing-time-to-throw-distributions-for-top-quarterbacks-in-the-nfl)
- Cumulative release share: **52% of dropbacks are released by 2.5 s, 60% by 2.7 s, 70% by 3.0 s.** This comes from a Kaplan-Meier "survival" analysis. The source and season are not stated, though the article sits next to 2023 examples, so treat the figures as approximate. — [Patton Analytics substack](https://pattonanalytics365.substack.com/p/pressure-points-the-balancing-act)
- NGS: "Most passes occur between 2 and 3 seconds after the snap." Completion probability "declines significantly after 3 seconds." — [NGS, Completion Probability intro (2018)](https://www.nfl.com/news/next-gen-stats-introduction-to-completion-probability-0ap3000000964655)
- Older baseline (PFF, 2013 weeks 1-7): of roughly 9,000 dropbacks, about 4,100 were under 2.5 s and about 3,900 over 2.5 s. **More than 1,200 (about 13%) reached 4.0 s or more.** — [PFF "Four Seconds" (2013)](https://www.pff.com/news/four-seconds)
- PFF 2013 bucket scheme (≤2.0, 2.1-2.5, 2.6-3.0, 3.1-3.5, ≥3.6 s): Fitzpatrick had 32.6% of his dropbacks at 2.1-2.5 s. Terrelle Pryor had 39.5% of his at ≥3.6 s, Peyton Manning only 4.4%. McCown threw 17.3% of his passes at 3.1-3.5 s, Dalton 5.8%. — [PFF QBs in Focus: Time to Throw (2013)](https://www.pff.com/news/qbs-in-focus-time-to-throw)
- QBs with the highest 4+ s share in 2013: Pryor 28%, Vick 26%, R. Wilson 25% of their dropbacks. — [PFF "Four Seconds" (2013)](https://www.pff.com/news/four-seconds)

### Inferences
- A workable target distribution for a 2023-25-like league (PFF-style TTT, sacks excluded or included as noted in the sources) is about: <2.0 s ≈ 15-20%; 2.0-2.5 ≈ 30-35%; 2.5-3.0 ≈ 18-20%; 3.0-4.0 ≈ 18-20%; 4.0+ ≈ 10-13%. This combines the 52/60/70% cumulative figures with the 2013 share of about 13% at 4 s or more. **The split below 2.5 s is my estimate. No public source found gives it directly.** Mean about 2.8 s; median about 2.45-2.5 s, since the distribution is right-skewed.
- The QB-to-QB spread in average TTT is about ±0.4 s around the mean (about 2.45 to 3.3 s). A ratings or tendency spread in the sim should produce roughly this range, not a few hundredths.

### Gaps
- No public, recent (2018-25) league table gives exact bucket shares for <2.0 / 2.0-2.5 / 2.5-3.0 / 3.0-4.0 / 4.0+. NGS publishes these only per QB (quick / in-rhythm / long on the leaderboards), and PFF publishes charts only.
- No source found gives a published league median TTT.

## 2. TTT by drop type and play type; footwork timing

### Takeaway
Play-action takes about 0.4-0.45 s longer than straight dropbacks (about 3.1 s vs 2.65-2.7 s). RPO throws come out in about 1.2-2.3 s. No public source found gives a league TTT for screens or for each 3/5/7-step drop. Coaching material gives footwork in steps and hitches, not seconds.

### Cited Findings
- Play-action vs non-play-action (2022, qualified QBs): **3.08 s vs 2.64 s.** — summarised in search results from [Da Bears Blog, "Fields in Focus: Play Action" (2022)](https://dabearsblog.com/2022/fields-in-focus-play-action) (not fetched directly)
- 2025: play-action about **3.1 s vs 2.7 s** for other plays. — [Da Bears Blog, "Caleb's Close-Up III: Time to Throw" (2025)](https://dabearsblog.com/2025/calebs-close-up-part-3-time-to-throw) (search summary; the page refused the connection)
- RPO: Mahomes averaged **1.17 s** on RPO throws over four seasons (about 2017-20). Jalen Hurts, the next-highest-volume RPO passer, held it "nearly twice as long". — [PFF RPO effectiveness](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons). The same source gives screen passes off RPOs −0.081 EPA/play against +0.201 for non-screen RPOs. — [PFF RPOs and the NFL (2021)](https://www.pff.com/news/nfl-rpos-and-the-nfl-what-you-need-to-know-ahead-of-the-2021-nfl-season)
- NGS release categories: quick release <2.5 s; "in rhythm" 2.5-4.0 s; longer than that is "extended". — per search-result summary of NGS definitions ([PFF Signature Stat Snapshot: TTT](https://www.pff.com/news/signature-stat-snapshot-time-to-throw) / NGS)
- Shotgun vs under centre, average time to each pressure event (season unspecified): hurries 2.46 vs 2.69 s; hits 2.34 vs 2.59 s; **sacks 2.71 vs 2.87 s.** — [Patton Analytics](https://pattonanalytics365.substack.com/p/pressure-points-the-balancing-act)
- Coaching footwork rules (not measured). 3-step drop = quick game: the ball comes out on the 3rd step or right after, with no hitch. Five-step: release on the 5th step or reset and hitch, depending on the route. Seven-step = the 5-step plus an extra crossover and plant, usually with 6-7+ man protection. From shotgun, a 3-step concept becomes a 1-step drop and a 5-step concept a 3-step drop, keeping the same timing. — [Human Kinetics, Five- and Seven-Step Drops](https://us.humankinetics.com/blogs/excerpt/five-and-seven-step-drops); [Viqtory Sports, 3/5 step drop](https://www.viqtorysports.com/3-5-7-step-drops/); [Viqtory, shotgun 1- and 3-step](https://www.viqtorysports.com/?p=34609); [Wikipedia: Drop-back pass](https://en.wikipedia.org/wiki/Drop-back_pass)
- Bill Walsh 49ers notes (coaching). 3-step: hitch = "3 big steps", quick out = "3 quick steps". 5-step: square-out = "5 quick steps"; square-in = "5 BIG STEPS - HITCH and throw on time"; curl = "5 step timed". 7-step: go = "7 step hitch and throw"; deep comeback = "7 step and hitch step and throw to spot", ball released "as WR is planting foot". A reader comment puts the 5-step depth at about 7 yards behind the LOS. — [Smart Football, Walsh notes on dropback (2009)](https://smartfootball.blogspot.com/2009/04/bill-walshs-49ers-notes-on-dropback.html?m=1)
- NGS example: one dropback (Parsons sack, 2023 Week 2) lasted 4.8 s. The rusher crossed the LOS at 0.33 s and was unblocked by 2.0 s. — [NGS pressure probability](https://www.nfl.com/news/next-gen-stats-introduction-to-pressure-probability)

### Inferences (not from a source: coaching folklore and derived timing, for the sim)
- Commonly cited coaching rules of thumb (no citable measured source found): 3-step from under centre ≈ 1.2-1.5 s to release; 5-step + hitch ≈ 2.0-2.4 s; 7-step + hitch ≈ 2.6-3.0 s; shotgun saves about 0.3-0.5 s. These fit the measured averages: quick game under 2.5 s, play-action about 3.1 s, all throws about 2.8 s. **Treat them as unverified.**
- Screens are likely the fastest bucket together with RPOs (about 1.0-1.8 s), but no source was found.

### Gaps
- No league TTT for each 3/5/7-step drop and no measured drop footwork times in seconds. Neither NGS nor PFF publishes the drop type publicly (PFF charts it, behind the paywall).
- No league screen TTT.

## 3. Progression timing and read shares (first read vs later vs checkdown)

### Takeaway
Most throws go to the first read. In PFF charting, about 75-85% of a QB's throws are to the first read (2018-19 range). In 2025 PFF counted 10,865 first-read attempts, 1,555 next-read attempts and 1,890 checkdowns. Among read-charted throws that is about **76% first read, 11% next read, 13% checkdown**. About 40% of all pass attempts are first-read throws out in 2.5 s or less. Later reads are clearly less efficient for most QBs, by about 20-40 PFF grade points.

### Cited Findings
- 2025 PFF charting (season including playoffs): **10,865 first-read attempts, 1,555 next-read attempts, 1,890 checkdowns.** — [PFF, next-read and checkdown games part 1 (2026)](https://www.pff.com/news/fantasy-football-examining-the-next-read-and-checkdown-passing-games-for-fantasy-football-part-1)
- 2025: 18,340 total pass attempts, of which **7,303 were first-read throws within 2.5 s** (≈39.8%). League yards per pass play on quick first-read throws: 6.70 (2023), 6.87 (2024), 6.71 (2025). — [PFF first-read efficiency (2026)](https://www.pff.com/news/fantasy-football-evaluating-first-read-efficiency-and-2026-volume-projections)
- 2025 per QB, weeks 1-18 (next-read att. / checkdowns / scrambles): Prescott 75/87/26; Stafford 68/73/7; Goff 64/56/5; Bo Nix 57/96/34; Drake Maye 41/57/61; Herbert 69/46/49; Rodgers 38/65/12. Even high-volume QBs throw only about 60-75 next-read passes a season, against about 550-650 attempts. — [PFF part 1 (2026)](https://www.pff.com/news/fantasy-football-examining-the-next-read-and-checkdown-passing-games-for-fantasy-football-part-1)
- First-read rate, 2018-19 (share of attempts to the first read). Highest: Fitzpatrick 84.7%, Trubisky 84.6%, Newton 84.5%, Dalton 82.4%, Allen 82.1%. Lowest: Minshew 69.1%, Roethlisberger 69.8%, Brissett 71.1%, Bortles 71.2%, Rodgers 71.8%. — [PFF first and second read (2020)](https://www.pff.com/news/nfl-ranking-the-best-quarterbacks-on-first-and-second-read-throws-patrick-mahomes-drew-brees-aaron-rodgers)
- First-read rates for later seasons: 2023 Stafford 69.6%, Tagovailoa 64.8%. 2024 (partial season to about Week 7): Burrow 64.8%, L. Jackson 56.1%. — [PFF first-read grade week 7](https://www.pff.com/news/nfl-first-read-passing-grade-week-7) (search summary; the season labels are partly garbled on the page). These lower numbers may use a different denominator (dropbacks or all attempts, including screens and throwaways), so they are not directly comparable with the 2018-19 rates.
- PFF grade drop from first read to later reads, 2018-19 (50+ attempts each): Goff 90.3 → 47.1 (−43.2), Tannehill −37.7, Flacco −34.5, Prescott −29.8, Rivers 89.3 → 66.2. Best non-first-read grades: Wilson 90.6 (11.18 aDOT), Mahomes 86.8 (11.91 aDOT), Brees 82.4 (6.31 aDOT), Rodgers 72.7 (13.04 aDOT). — [PFF (2020)](https://www.pff.com/news/nfl-ranking-the-best-quarterbacks-on-first-and-second-read-throws-patrick-mahomes-drew-brees-aaron-rodgers)
- 2019: 23 teams averaged positive EPA/play when the QB threw to his first read, and production fell beyond the first look. — search summary of [PFF "The perfect timing" (paywalled)](https://www.pff.com/news/nfl-the-perfect-timing-a-deeper-dive-into-time-to-throw-data)
- PFF's definition: a first-read throw counts only if the QB throws to his initial read. Moving to a second option and coming back does not count. — [PFF first-read grade](https://www.pff.com/news/nfl-first-read-passing-grade-week-7)
- Coaching rhythm (rule of thumb): the hot or quick read comes out in about 1 s, and a deep post needs 3+ s to develop. Eyes are set pre-snap, and the QB does not return to read 1 once he has left it. — [Civil.gg read progressions (video-game guide)](https://civil.gg/tips/cfb-26-read-progressions-guide); [USA Football, basic knowledge about reads](https://blogs.usafootball.com/blog/7291/basic-knowledge-about-reads). These are weak sources and should be treated as folklore.

### Inferences
- For read-charted throws, sim targets: first read ≈ 75% (QB range about 65-85%), next read ≈ 10-12%, checkdown ≈ 12-14%. Scrambles, throwaways and screens sit outside this split.
- A first-read throw within 2.5 s is the modal NFL pass (about 40% of all attempts). Many of the other first-read throws (about 59% of all attempts are first-read) leave after 2.5 s, typically on 5- or 7-step timing and play-action concepts.
- Implied read clock (derived, not measured): read 1 is decided at about 2.0-2.5 s (the end of the drop or the hitch). Read 2 comes at about 2.6-3.0 s, after a reset or hitch. The checkdown comes at about 3.0-3.5 s. A scramble or throwaway is likely beyond about 3.5-4.0 s. This fits the 52/60/70% release curve and the fact that 4+ s plays are mostly pressured (see section 4).
- Going through the progression should cost efficiency for most QBs but still give positive EPA for elite processors (Wilson, Mahomes, Brees). The sim should not make later reads worthless, but it should make them worse on average with a large QB-skill spread.

### Gaps
- No public source found gives the league median time at which read 2 or read 3 is thrown. No Big Data Bowl or academic paper found charts reads with time stamps.
- No league completion %, YPA or EPA by read number (first / next / checkdown) from a public source. PFF has it behind the paywall.

## 4. Outcomes by TTT (quick vs long), long plays, scrambles; aDOT by bucket

### Takeaway
Quick throws (≤2.5 s) are accurate and almost sack-proof. Longer dropbacks bring a much higher sack rate and lower completion %, but in a clean pocket they have more upside per throw (higher YPA and EPA). Middle-time throws (2-3.5 s) had the best EPA in 2020. Dropbacks of 4+ s are about 13% of the total, and about three-quarters of them involve pressure.

### Cited Findings
- PFF 2013 (weeks 1-7): beyond 2.5 s, passer rating falls about 11 points and completion % about 13%. **Sack rate goes from under 1% (≤2.5 s) to over 12% (>2.5 s). Only 5% of sacks happen in the first 2.5 s.** Accuracy %: 74% for throws ≤2.5 s, 70% overall, 59% for 4+ s throws (about 60% typical when pressured). — [PFF "Four Seconds" (2013)](https://www.pff.com/news/four-seconds)
- 4+ s dropbacks (2013): about 73% involve pressure. The attempt : run (scramble) : sack ratio is **54 : 25 : 21** for 4+ s dropbacks, against **90 : 4 : 6** for all dropbacks. Of the 622 4+ s attempts, 270 were completed, with 148 throwaways and 30 drops. — [PFF "Four Seconds" (2013)](https://www.pff.com/news/four-seconds)
- EPA/play by TTT bucket (2020, Sharp Football). For QBs other than the named groups: **<2 s ≈ 0.10, 2-3.5 s ≈ 0.18-0.19, >3.5 s ≈ 0.06-0.09.** Fast-trigger QBs (Brees, Rivers, Stafford, Fitzpatrick, Haskins): 0.15 / 0.20 / **−0.28**. Creators (Allen, Mayfield, Jackson, Jones, Mahomes): 0.10 / 0.21 / 0.12. — [Sharp Football Analysis (2020)](https://www.sharpfootballanalysis.com/?p=27027)
- Clean-pocket throws: a longer TTT goes with higher EPA because downfield routes have time. TTT also correlates with pressure rate. — [PFF time-since-pressure / Simpson's paradox](https://www.pff.com/news/nfl-time-since-pressure-simpsons-paradox-evasive-quarterbacks-russell-wilson) (search summary)
- Slower-developing plays have "more boom" (higher YPA and big-time-throw rate) and "more bust". — PFF TTT trend coverage (search summary of [PFF 2026](https://www.pff.com/news/nfl-quarterbacks-are-holding-the-ball-longer-than-ever-the-trends-behind-time-to-throw/))
- Pressure timing: NGS average pressure arrives **2.9 s** after the snap. A "quick pressure" is one within 2.5 s. — [NGS pressure probability (2023)](https://www.nfl.com/news/next-gen-stats-introduction-to-pressure-probability). FTN reports a median time to pressure of 2.5 s falling to 2.4 s (season not stated in the snippet). — [FTN](https://ftnfantasy.com/?p=129659) (search summary)
- Completion vs depth (NGS): about 80% for 10-yard passes, about 20% for 40+ air yards. — [NGS Completion Probability](https://www.nfl.com/news/next-gen-stats-introduction-to-completion-probability-0ap3000000964655)
- aDOT and TTT move together for individual QBs. Stafford's aDOT went 7.0 → 8.6 → 8.6 → 10.1 (2022-25) as his TTT went 2.60 → 2.74, and his throws beyond the sticks went 38.3% → 50.0%. The league share of throws beyond the sticks has "slowly crept above 40%". — [PFF (2026)](https://www.pff.com/news/nfl-quarterbacks-are-holding-the-ball-longer-than-ever-the-trends-behind-time-to-throw/)
- Scramble volume, 2025 (weeks 1-18): Maye 61; Herbert 49; Allen, Lawrence, Hurts and Mahomes each 40+; pocket QBs (Goff 5, Flacco 4, Stafford 7). — [PFF part 1 (2026)](https://www.pff.com/news/fantasy-football-examining-the-next-read-and-checkdown-passing-games-for-fantasy-football-part-1)
- Lamar Jackson scramble rate: 8.9% of dropbacks (2018) and 7.1% (2019); sack rate 7.4% and 6.5%. — [PFF TTT distribution study (2019)](https://www.pff.com/news/pro-pff-data-study-comparing-time-to-throw-distributions-for-top-quarterbacks-in-the-nfl)

### Inferences
- Sim targets by outcome: sacks should almost never happen before 2.5 s (about 5% of sacks). A 4+ s dropback should end about 54% in a throw (with many throwaways: 148 of 622 attempts ≈ 24%), about 25% in a scramble and about 21% in a sack. Throws at 2.0-3.5 s should be the most valuable per play. Very quick throws are safe but low-value: short aDOT, about 0.10 EPA.
- aDOT by bucket (estimate, no table found): <2.0 s about 3-5 yd (screens, RPOs, quick game); 2.0-2.5 s about 6-7; 2.5-3.5 s about 9-11; 3.5+ s about 11-14, with play-action and deep shots. Use these only as a starting point.

### Gaps
- No recent (2018-25) public league table gives completion %, YPA, EPA, INT rate or sack rate for <2.5 s vs >2.5 s. The best bucket outcome data found is from 2013 (PFF) and 2020 (Sharp, EPA only).
- No published aDOT by TTT bucket.
- No league distribution of when QBs leave the pocket (scramble start time). Only scramble counts per QB were found.
