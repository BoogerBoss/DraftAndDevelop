# Safety alignment depth, post-snap rotation and trigger timing (published numbers)

Reliability key: **A** = league tracking or official stats (NGS, PFF charting, in the primary article). **B** = an analytics writer giving numbers without naming the source, or a secondary source. **C** = coaching or primer material, or unsourced.

Already in E:/football/reports, so not repeated here: shown two-high ~55–63%, played two-high ~33–35%, disguise ~30% (theScore), and the 2024 aDOT and air-yard splits against two-high. These notes add new numbers only. They also correct the source for the 30% figure, which is MatchQuarters as well as theScore.

## Q1. How deep safeties align pre-snap, and how depth relates to coverage

### Takeaway
I found no public league-wide distribution of pre-snap safety depth. Published tracking numbers exist only for individual players. A deep-role safety averages about 10–12.4 yards and a box or slot role about 5.4 yards. Coaching sources put two-high safeties at 10–15 yards and the single-high safety at 10–12 yards over the ball.

### Cited Findings
- **NGS, Kyle Hamilton, 2024 season.**
  - Weeks 1–10: 42.8% of snaps in the box and 28.3% in the slot, at an average depth of **5.4 yards** from the LOS.
  - Week 11 on: deep safety on 69.3% of plays, at an average depth of **10.0 yards**.
  - The definition is average alignment depth from the LOS at the snap. **A**.
  - [NFL.com NGS 2024 All-Pro team (defense)](https://www.nfl.com/news/next-gen-stats-2024-all-pro-team-defense-special-teams)
- **NGS, Minkah Fitzpatrick, early 2022:** average alignment depth of **12.4 yards**, the deepest published figure I found. He still had 10 defensive stops, a league-high 7 of them while aligned as a deep safety. **A**, one player only. [NFL.com 2022 early top 10 safeties](https://www.nfl.com/_amp/2022-nfl-season-s-early-top-10-safeties-derwin-james-at-no-1-rookies-paying-imme)
- **NFL Operations glossary:** safeties typically align about **10–15 yards** off the LOS. **B/C**. [NFL Football Operations glossary – safety](https://operations.nfl.com/learn-the-game/nfl-basics/terms-glossary/glossary-terms-list/safety-position)
- **Cover 4 primer:** safeties at **10–12 yards** and corners at **7–8 yards**. **C**. [Bleacher Report NFL 101: Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)
- **Coaching guidance and depth versus coverage:**
  - Depth runs **8–12 yards** depending on down and distance.
  - One analyst says that beyond about 8/10/12 yards "at the absolute deepest" the safety's job "becomes man coverage". I could only see this in a search snippet, not the page in context.
  - **C**. [X&O Labs](https://www.xandolabs.com/?p=19844); [AFCA](https://www.afca.com/?p=12234)
- **Single-high (MOFC) safety:** about **10–12 yards** deep over the center (playbook excerpts). **C**, unverified Scribd playbooks. [Scribd 4-4 defense](https://es.scribd.com/document/45345646/44-Defense)

### Inferences
- A sim default backed by tracking: deep safety about 10–12.5 yards, rotated or box safety about 5–6 yards. Coaching ranges support 12–15 yards for two-high on obvious passing downs and 8–10 yards on run downs, but no tracking numbers back those.
- Hamilton's 5.4 vs 10.0 split is a useful spread between a "robber/box" alignment and a "deep" alignment for the same player.

### Gaps
- No public league average safety depth, broken out by shell or by down and distance. NGS and PFF hold it, but behind NFL Pro or PFF Premium.
- No published link between depth and the coverage played, such as "safety at X yards predicts Cover 2." That exists only in restricted Big Data Bowl data, and I did not use it.

## Q2. Post-snap rotation rates (two-high to one-high and the reverse), by season and team

### Takeaway
- **League level:**
  - About 30% of snaps include a safety rotation or disguise.
  - Open-to-closed is by far the dominant direction.
  - Closed-to-open is under 10% of calls.
- **Teams:** the overall disguise rate runs from about 18% (CLE) to about 40% (LAR). The Eagles (Fangio) disguise 41% of their two-high snaps.
- **History:** PFF's early-down spin rate went from about 11% (2019) to just under 13% (2020).

### Cited Findings
- **PFF, safety rotation rate:** **30.2%** of snaps in the 2025 regular season plus playoffs, and **32.8%** in the 2025 preseason.
  - Definition: a safety rotated "immediately before or at the snap."
  - PFF notes it cannot identify every disguised coverage.
  - Its explanation for the gap is that offenses snap faster in the regular season, which leaves less time to rotate.
  - **A**. [PFF, NFL Preseason 2026: Do defenses show their hand?](https://www.pff.com/news/nfl-preseason-2026-do-nfl-defenses-really-show-their-hand)
- **PFF early-down spin rate** (shows two-high, spins to single-high after the snap, often to a robber; 1st and 2nd down): **just under 13% in 2020**, the second-highest PFF had charted, and about 2 points lower in 2019 (≈11%). **A**. [PFF Galina, two-high defenses](https://pff.com/news/nfl-galina-why-two-high-defenses-are-set-to-take-over-the-nfl)
- **PFF early-down MOFC pre-snap rate:** **53.9% (2018), 57.6% (2019), 48.6% (2020)**, the first season under 50%.
  - The 2020 Rams were lowest at **11%** and the Broncos second-lowest. The 2015 Seahawks were about **75%**.
  - **A/B.** The fetch summary was muddled about whether the series is MOFC or two-high. The Rams sitting at 11% only fits if it is the MOFC (single-high) rate, so I treat it as MOFC.
  - [PFF Galina](https://pff.com/news/nfl-galina-why-two-high-defenses-are-set-to-take-over-the-nfl)
- **MatchQuarters (Cody Alexander), last season (likely 2025):**
  - Pre-snap open-post look: **57.5%** league average.
  - Static two-high coverage: **36.5%**. Static single-high: **33%**.
  - League disguise baseline: **30%**.
  - Cover 3 is the primary coverage at **35%**.
  - **B**: no data source is named, likely FTN or TruMedia charting.
  - [MatchQuarters, Fangio Cover 9 / Eagles two-high disguise](https://www.matchquarters.com/p/fangio-cover-9-eagles-two-high-disguise)
- **Team static closed-post rate (and disguise rate)**, same source, **B**:

  | Team | Static closed-post | Disguise rate |
  |---|---|---|
  | Browns | 61.2% | 18% |
  | Broncos | 48.6% | 19% |
  | Jets | 46.4% | 22% |
  | Buccaneers | 45.8% | 27% |
  | Texans | 43% | 20% |

  [MatchQuarters](https://www.matchquarters.com/p/fangio-cover-9-eagles-two-high-disguise)
- **Eagles (Fangio), 2025**, same source, **B**:
  - Pre-snap open alignment: **87%** (1,012 plays), first in the NFL.
  - Closed-post disguise on two-high snaps: **41%**.
  - Disguised snaps: **488**, of which **98% were open-to-closed**.
  - Closed-to-open: **8 snaps**, last in the NFL.
  - Post-snap mix: Cover 3 **34%**, Quarters/6/8 **33%**, Cover 1 **18%**.
  - **96%** of their "3-Seam" calls came from an open-to-closed disguise.
  - [MatchQuarters](https://www.matchquarters.com/p/fangio-cover-9-eagles-two-high-disguise)
- **Minnesota (Flores), last season:** two-high zone usage **65%**. **B**. Same source.
- **Rotation direction, league level:** closed-to-open disguises are "rare," **<10%** of all calls. Cover 3 was about **28%** of 2025 snaps, and Cover 1 plus closed-post coverages were **52%** of calls (FTN). **B**. [MatchQuarters, Rams closed-to-open Cover 2 traps](https://www.matchquarters.com/p/rams-closed-to-open-cover-2-traps)
- **Rams, last season**, same source, **B**:
  - Overall disguise: **40%** (3rd).
  - Closed-to-open: **13%** (5th).
  - Two-high disguise: **27%** (7th).
  - **83%** of their closed-to-open disguises became Cover 2.
  - [MatchQuarters](https://www.matchquarters.com/p/rams-closed-to-open-cover-2-traps)
- **NGS two-high looks on pass attempts:** **44% (2019) to 63% (2024)**. NGS's disguise definition is: shows split-safety zone, then rotates to single-high man (or spins to Cover 0). **A**, via search snippets of NFL/NGS articles; the full NGS 2025 metrics page returned HTTP 500. [NFL.com NGS 2025 metrics](https://www.nfl.com/_amp/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season); [NFL Ops, defensive schemes 2024](https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-defensive-schemes-are-shaping-the-nfls-passing-game-in-2024)
- **StatsBomb free tracking, 2020 NFL games**, using pre- and post-snap deep-player counts at **1 s before and 1 s after the snap**, **B**:
  - Defenses facing Brady-era Tampa Bay (3 seasons, passes): **2 deep pre-snap and 2 deep post-snap was the most common structure, at 34.8%**.
  - 2020 Tampa Bay passing offense: 1 deep post-snap on **32.1%** of regular-season plays but **3.9%** in the Super Bowl. 2 deep post-snap went from **35.6% to 52.9%**.
  - [StatsBomb, analyzing defensive structure](https://blogarchive.statsbomb.com/articles/football/analyzing-defensive-structure-using-statsbombs-free-tracking-data/)

### Inferences
- **Sim calibration targets** (modern NFL, 2024–25):
  - Show two-high on about 57–63% of dropbacks.
  - Rotate or disguise on about 30% of snaps; spread team settings from about 18% to 40%, with up to about 41% on two-high snaps for a Fangio-style team.
  - About 90%+ of rotations should run open-to-closed, and closed-to-open should be at most about 10% of calls (about 13% for an outlier team like LAR).
- Faster offensive tempo lowers the rotation rate, which PFF gives as the reason for the 2.6-point preseason gap. That fits a sim rule where a defense needs time after it aligns before it can disguise.

### Gaps
- No public team-by-team rotation table for every team, and no breakdown by down and distance beyond PFF's early-down spin rate.
- MatchQuarters gives no data provider and is vague about the season.
- I found no published rate for single-high rotating to two-high (closed-to-open) by season beyond "<10%."

## Q3. When and how fast safeties rotate or trigger downhill

### Takeaway
I found no published timing (seconds after the snap), speed, or trigger depth for safety rotation or run/short-pass triggers in public sources. PFF says only that rotations happen "immediately before or at the snap," and tracking studies pick frames at ±1 s around the snap.

### Cited Findings
- PFF defines its rotation metric as a safety rotating "immediately before or at the snap." Regular-season tempo leaves less time to rotate. **A**, qualitative. [PFF Preseason 2026](https://www.pff.com/news/nfl-preseason-2026-do-nfl-defenses-really-show-their-hand)
- StatsBomb classifies structure at **1.0 s before and 1.0 s after the snap**, which implies most rotation completes within about 1 s after the snap. Per-player rotation timing was listed as future work and not measured. **B**. [StatsBomb](https://blogarchive.statsbomb.com/articles/football/analyzing-defensive-structure-using-statsbombs-free-tracking-data/)
- NGS tracking runs at **10 Hz**. The NGS/AWS tackle probability model updates every 0.1 s from the positions and speeds of all 11 defenders, but publishes no safety closing speeds. **A**. [AP via ABC News, NGS tackling stat](https://abcnews.go.com/Sports/wireStory/nfl-tackle-tackling-new-gen-statistic-113552916)
- Safety tackle efficiency (NGS, 2023): DeShon Elliott converted 108 of 111 tackle opportunities (**97.3%**) and Kevin Byard **96.8%**. **A**. This is useful for capping the success of a safety's downhill fill. [AP via ABC News](https://abcnews.go.com/Sports/wireStory/nfl-tackle-tackling-new-gen-statistic-113552916)

### Inferences
- With no published timing, a sim can use about 0.5–1.0 s after the snap as the window in which a rotation completes. This follows from the StatsBomb ±1 s frames and PFF's "at the snap." It is an inference, not a measured number.

### Gaps
- Trigger timing, closing speed, and depth at trigger for safeties on runs or short throws are not in public sources. Coaching-literature searches on read steps returned nothing relevant. The X&O Labs and AFCA clinic pages may hold read-step rules but sit behind memberships.

## Q4. Published models that predict coverage from safety movement

### Takeaway
- **NGS (2025):** has a production pre-snap vs post-snap coverage model that flags disguise. It was inspired by the 2025 Big Data Bowl winners.
- **Academic work:** published papers predict man vs zone from pre-snap motion. A frame-level transformer predicts coverage assignments; the CNN-LSTM baseline it compares against reported 88.9% accuracy on eight coverage types.
- **Finalist write-ups:** the methods sections of the BDB finalist write-ups (Kaggle) would not render through fetch, so I have no numbers from them.

### Cited Findings
- **NGS/AWS disguise model:**
  - It estimates what the QB sees pre-snap from tracking data and compares that with the post-snap coverage classification.
  - It flags disguise when the defense shows split-safety zone and then plays single-high man or Cover 0.
  - The 2025 BDB winners' disguised-coverage model inspired it.
  - **A**, from search snippets; the page body did not render. [AWS M&E blog, NGS decode defense coverage](https://aws.amazon.com/blogs/media/nfl-next-gen-stats-and-aws-decode-defense-coverage-patterns); [AWS ML blog, identifying coverage schemes](https://aws.amazon.com/blogs/machine-learning/identifying-defense-coverage-schemes-in-nfls-next-gen-stats/)
- **2025 BDB finalists on disguise:**
  - "Exposing coverage tells in the pre-snap" (Bajaj and Sandwar, NYU), the winners.
  - "CAMO: The Art of Pre-Snap Disguise" (Gurol, Chanchani, Wolbransky, Bryan).
  - "Cat and mouse: motion vs. defensive alignment."
  - **A** for existence only; I could not read the content. [NFL Ops finalists list](https://operations.nfl.com/updates/football-ops/nfl-announces-the-finalists-for-the-seventh-annual-big-data-bowl) (404 when fetched, cited from search snippets); [Kaggle CAMO notebook](https://www.kaggle.com/code/brochillington/camo-the-art-of-pre-snap-disguise)
- **arXiv 2602.10784:** an HMM over pre-snap motion infers matchups, and adding HMM features improves man/zone prediction over simple pre/post-motion features. **A** (preprint). Accuracy figures not extracted. [arXiv 2602.10784](https://arxiv.org/html/2602.10784v1)
- **arXiv 2603.25901:** a frame-level transformer predicts individual coverage assignments from pre-snap frames through pass arrival. The prior CNN-LSTM baseline reached **88.9%** play-level accuracy across 8 coverage types. **A** (preprint). [arXiv 2603.25901](https://arxiv.org/html/2603.25901v1)

### Inferences
- Production and academic models treat the safety shell (split vs single-high) plus late safety movement as the main disguise signal. A sim can expose a "shown shell" and a "played shell" and let QB read quality depend on how late the safety moves.

### Gaps
- No public feature-importance or threshold numbers from these models, such as "a safety moving more than X yards in the last Y seconds means rotation with Z% probability." The Kaggle write-ups would not render, and the underlying data is licensed for non-commercial use, so I did not use it.
