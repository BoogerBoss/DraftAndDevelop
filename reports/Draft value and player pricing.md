# Markets overprice stars; surplus lives mid-round

The published record on how pro American football values players and picks comes down to one gap: **the trade market prices draft picks on a steep, star-chasing curve, while every performance-based measure shows a much flatter curve**. On the market curve, pick 10 is worth about 43–50% of pick 1 and pick 64 about 7–9%. On the performance curves, pick 10 is worth about 60–89% of pick 1 and pick 64 about 30–41%. The rookie wage scale leaves **surplus peaking around picks 10–15, not at pick 1**. Draft outcomes fall by a steady factor of about 0.6–0.7 per round: four-year starters run from **about 71% of first-rounders to about 6% of seventh-rounders**. On the veteran side the market systematically overpays: only **about 41% of top-50 free agents deliver a successful contract**, about 51% of multi-year veteran deals end in a release, and guarantees cover only about 55–60% of headline value. Top pay as a share of the cap ranks QB (about 21–23%) well above edge rushers (about 15–17%), WRs and interior defenders (about 12–14%), with RB, LB and TE at the bottom of the non-specialist range (about 6–8%). Veterans fetch picks along a clear ladder: **two to three firsts for a prime franchise QB, one to two firsts for a young star at a premium position, and a second or less once a player passes about 29 or carries a big contract**. For the game's single worth function (#69), the conclusion is that "true worth" should follow the flatter performance curves while the AI market layer trades on the steep convention. The gap between the two is real, measured, and an edge a smart human player should be able to find. Several things the game needs have no free public source, including an APY-by-age curve, dollars per unit of value by position, matched re-sign versus open-market prices, and second-contract rates past round 3. The bands at the end therefore mix sourced anchors with labelled inferences.

**How to read this report.** Reliability tags: **High** means peer-reviewed, a primary transaction or contract record, or an open-code model with a large sample. **Medium** means a reputable analyst with a clear method but a limited sample or subjective grading. **Low** means a rule of thumb, a figure seen only in a search snippet, or an unverified page. Where a number is the research team's own arithmetic on cited figures, it is marked *calc*. "APY" is average per year of a contract. "AV" is Pro-Football-Reference's Approximate Value. "WAR" is wins above replacement. Real league, team and player names appear only as cited evidence. The recommendations section describes player types generically.

## Two curves, not one: the market is steep, performance is flat

The traditional trade chart and the curve fitted to actual draft-day trades agree closely with each other and disagree sharply with every measure of what picks produce. Every curve in the table below is expressed as a share of pick 1.

| Pick | Johnson chart (trade convention, early 1990s) | Massey-Thaler fit to trades, 1988–2004 (same-year picks) | Stuart career-AV chart | Fitzgerald-Spielberger (2nd contracts, 2011–15 classes) | Baldwin on-field value (2nd-contract % of cap, 2011–20 classes, non-QB) | Baldwin surplus (on-field minus rookie cost) |
|---|---|---|---|---|---|---|
| 1 | 100 (3,000 pts) | 100 | 100 (34.6 AV) | 100 | 100 | 100 (63 pts) |
| 10 | 43.3 | 50.2 | 57.5 | 61.1 | 89 | 151 |
| 32 | 19.7 | 19.4 | 36.1 | 41.5 | 66 | 129 |
| 64 | 9.0 | 6.8 | 23.4 | 29.7 | 41 | 87 |
| 100 | 3.3 | 2.5 | 15.3 | 22.2 | 26 | 51 |
| 150 | 1.0 | 0.7 | 7.8 | 15.4 | 17 | 29 |
| 200 | 0.4 | 0.2 | 2.6 | 10.5 | 10 | 11 |
| 250 | n/a (chart stops at 224) | 0.1 | n/a | 6.7 | 7 | 1.6 |

Sources: Johnson and Stuart from ([Football Perspective](https://www.footballperspective.com/draft-value-chart/)); the trade-market curve is the research team's *calc* from the parameters in ([Massey & Thaler, NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)); Fitzgerald-Spielberger from ([Over The Cap](https://overthecap.com/draft-trade-value-chart)); Baldwin from ([Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)).

### The market convention is old, steep and stable

The **Johnson chart** puts pick 1 at 3,000 points, pick 10 at 1,300, pick 32 at 590, pick 64 at 270 and pick 100 at 100, ending at pick 224 with 2 points. One team built it in the early 1990s from instinct and past trades. Reliability is High as a description of the convention and nil as an empirical measure ([NBC Sports Washington](https://www.nbcwashington.com/news/sports/nfl/nfl-draft-pick-trade-value-chart-breakdown/); [Football Perspective](https://www.footballperspective.com/draft-value-chart/)).

**Massey and Thaler** fitted a Weibull curve, value(t)/value(1) = exp(−λ(t−1)^β), to **213 same-year draft-day trades from 1988–2004**. They got **λ = 0.148, β = 0.700, R² = 0.999**, so pick 10 is worth 50% of pick 1, pick 20 is 31% and pick 30 is 21%. Including future picks (n = 276) gives λ = 0.121 and β = 0.730, which puts pick 10 at 55%. The curve **steepened over time**: in 1988–96 pick 10 was worth 60% of pick 1, and in 1997–2004 it was worth 39%. A team told the authors that "everybody has one" of these charts. Their headline: pick 1 traded for as much as picks 10 and 11 combined, or the last four first-round picks combined. Reliability is High (the published version is in *Management Science*, 2013), but the era is old ([NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)). Brill and Wyner, using 2013–2023 picks, find the Johnson and Weibull curves "quite similar" and say the gap between the market and expected value "hasn't changed since" Massey-Thaler. That makes the steep convention a current fact, not a historical one. Reliability: High; this is a conference paper ([Brill & Wyner, CMSAC 2024](https://www.stat.cmu.edu/cmsac/conference/2024/assets/pdf/Brill24.pdf)).

### Performance curves are two to six times flatter past the top ten

The **Stuart career-AV chart** values pick 100 at about 15% of pick 1, against 3% on Johnson. The seasons behind it are not stated on the mirror page. Reliability: Medium-High ([Football Perspective](https://www.footballperspective.com/draft-value-chart/)). The **Fitzgerald-Spielberger chart** (2020) expresses each 2011–2015 draftee's second contract as a percentage of the average of the top five APYs at his position, smoothed across picks and anchored at 3,000 points. It rates pick 250 at 202 points, about 7% of pick 1. Reliability: Medium-High; the sample is only five draft classes ([Over The Cap](https://overthecap.com/draft-trade-value-chart)). **Baldwin's model** scores on-field value as second-contract APY as a percent of the cap, counting players with no second contract as zero. It covers 2011–2020 classes, excludes QBs, and publishes its code. It finds that pick 1 costs about **$41M in total (about 4.1% of the cap a year)** and returns about **6.5% of the cap** in on-field value. Baldwin says the Johnson chart is "nowhere close" to true value. Reliability: High for a public model ([Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)). **PFF's WAR chart** (non-QB) puts pick 33 at 56% of pick 1, against 35.5% on AV, 40.9% on Fitzgerald-Spielberger and 19.3% on Johnson. PFF converts WAR to money at **1 WAR = 20% of the cap**, with replacement level at 3 wins. Reliability: Medium; the article is partly paywalled ([PFF](https://www.pff.com/news/nfl-revisiting-the-losers-curse-the-surplus-value-of-draft-picks)).

### Why the steep market is not simply irrational

Brill and Wyner show that both the mean and the standard deviation of second-contract value fall convexly with pick number. As a result, **the chance of an elite outcome falls much faster than the average outcome**, and the trade-market curve closely matches a curve proportional to P(second-contract APY > 15% of cap). Only **16 of the 2013–2023 draftees (about 0.57%) cleared that bar** ([Brill & Wyner, CMSAC 2024](https://www.stat.cmu.edu/cmsac/conference/2024/assets/pdf/Brill24.pdf)). Their companion preprint sets a stricter elite bar of **19.7% of cap**, which 8 of 65 QBs (12.3%) and no non-QBs met. It concludes that for teams seeking an elite QB "there is no loser's curse." Expected elite players fall from 0.893 at pick 3 to 0.538 at pick 12 and 0.101 at pick 42 ([arXiv 2411.10400](https://ar5iv.labs.arxiv.org/html/2411.10400)). This is the steelman for the market: it prices stars, not averages. A game whose AI general managers chase eliteness, and do so harder when they need a QB, will reproduce the steep curve for a defensible reason.

## Surplus peaks at picks 10–15 under the rookie wage scale

Every surplus study agrees that **pick 1 is not the most surplus-rich pick**. Before the 2011 rookie scale, Massey and Thaler's surplus curve rose through round 1 and **peaked at about pick 43, at about $750,000 per player-year**, using performance from the 1991–2002 seasons. In their data the last first-round pick produced more surplus than pick 1 "and costs one quarter the price." The late-draft upturn in their curve is "primarily due to a single outlier", a pick-199 QB. Reliability: High; the era is pre-scale ([NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)). Under the rookie scale, Baldwin's 2011–2020 data put the **peak at picks 12–14 (100 points), with pick 1 at 63, pick 10 at 95, pick 32 at 81, a local high of 86 at pick 33, pick 64 at 55, pick 100 at 32, pick 150 at 18, pick 200 at 7 and pick 250 at 1**. In surplus APY as a percent of the cap, those are 2.33 (pick 1), 3.49 (pick 10), 2.98 (pick 32), 2.02 (pick 64), 1.16 (pick 100), 0.66 (pick 150), 0.27 (pick 200) and 0.05 (pick 250). Reliability: High ([Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)). Brill and Wyner's 2013–2023 surplus, relative to pick 1, is **1.02 at pick 3, 1.51 at pick 12 and 0.89 at pick 42**. It stays above 1 throughout round 1, but under eliteness-weighted valuations the peaks "barely lie above 1" ([arXiv 2411.10400](https://ar5iv.labs.arxiv.org/html/2411.10400)).

By round, **second-contract APY four years later averaged 5.3% of cap in round 1, 3.2% in round 2, 2.5% in round 3, 1.6% in round 4, 1.3% in round 5, 0.8% in round 6 and 0.5% in round 7** for the 2011–2019 classes. Round 1 is volatile by class: it ranged from 2.0% to 6.8%, with an SD of 1.5 points, while rounds 2–7 vary by only 0.2–0.5 points. Reliability: Medium-High ([Over The Cap](https://overthecap.com/discounting-of-future-nfl-draft-picks)). On the cost side, pick 1's rookie deal runs about $40M in total, pick 9 about $23M, pick 31 about a quarter of pick 1, and pick 100 about an eighth. All 2022 first-rounders were fully guaranteed, and no pick after 47 had year-3 guarantees. Reliability: Medium-High ([PFF primer, Apr 2023](https://pff.com/news/draft-nfl-contracts-primer-how-much-cap-space-teams-need-fifth-year-option-deep-dive-and-more)).

**Position dominates surplus.** PFF valued picks from 2006 on over their first four seasons at 2022 cap levels. On that basis an elite rookie-deal edge rusher (T.J. Watt) carried **about $25M APY of surplus**, while a top rookie RB (Saquon Barkley) carried **about $0**. That follows from top-of-market pay: over $25M for an elite edge rusher, $18–20M for an elite CB, and $10–15M for the best RB or C. PFF notes that total surplus is about 3–4 times the per-year figure. Reliability: Medium-High ([PFF](https://www.pff.com/news/draft-surplus-value-of-each-position-in-the-nfl-draft)). The **fifth-year option**, fully guaranteed since the 2020 CBA, was exercised for 138 of 223 players (61.9%) in the 2011–17 classes and 41 of 64 (64%) in 2018–19 ([PFF primer](https://pff.com/news/draft-nfl-contracts-primer-how-much-cap-space-teams-need-fifth-year-option-deep-dive-and-more)). For the 2021 class the figure was 18 of 32 (56%) ([SumerSports](https://sumersports.com/the-zone/fifth-year-options-revisited/)). Of 159 exercised options in 2011–18, 62 players (39%) never signed a second deal with the club.

## The real pick market discounts the future by a round and overpays to move up

### Future picks lose about one round, with an analyst dissent

The trade-market convention is blunt: **this year's round n equals next year's round n−1**. Massey and Thaler found that **18 of 26 one-for-one future-pick trades followed this exactly**, and all 8 exceptions came in round 4 or later. The implied discount rate is **173.8% per year (se 0.141)**: 159% in 1988–96 and 173.5% in 1997–2004. On their curve, mid-round values relative to pick 1 are 0.39 for round 1, 0.12 for round 2 and 0.05 for round 3 ([NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)). In the modern era, Duquette and Cebula studied **61 trades from 2011–2022** that mixed current- and future-year picks. They found **annualized discount rates averaging over 100%**, with the median also above 100% after adjusting for uncertainty. Reliability: High; peer-reviewed in *Managerial Finance*, 2025 ([Emerald](https://www.emerald.com/mf/article/51/7/1160/1255041/The-NFL-as-not-for-long-the-NFL-draft-and-teams)). Individual cases show the spread. A future first fetched about 67 cents on the dollar in one deal and about 47% in another, a future second about 42 cents, and a future fifth about 70% (2013 analysis). Stuart says no established rate exists ([Football Perspective](https://www.footballperspective.com/thoughts-on-discount-rates-when-trading-nfl-draft-picks/)). SIS studied nine first-round future-pick trades and found that treating a future pick as one year less of production keeps about 72% of its value, while matching observed trade excess implies about one-third. Reliability: Low-Medium given the sample ([Sports Info Solutions](https://www.sportsinfosolutions.com/?p=7743)).

The dissent matters for the "true worth" side. Over The Cap's Fitzgerald finds that round-level value varies too little across classes to justify a full-round drop. He would move a future first from about pick 16 to pick 23–24, roughly a 20% cut, and says "I can't see the evidence of dropping a pick a full round" ([Over The Cap](https://overthecap.com/discounting-of-future-nfl-draft-picks)). Baldwin discounts future picks by 10% in his worked example ([Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)). Over The Cap's trade calculator discounts future picks only to the end of their round ([Over The Cap](https://overthecap.com/?p=19638)). The same source documents regression to the mean, which drives where future picks land. Teams with 0–4.5 wins improved by **+3.4 wins the next year (83.7% improved)**, and 11+ win teams fell by **2.27 wins (66.3% got worse)** ([Over The Cap](https://overthecap.com/discounting-of-future-nfl-draft-picks)).

### Trade-ups lose more often than they win

ESPN's Walder studied **140 non-QB trade-ups in rounds 1–3 from 2013–2022**, judged by total AV through 2022. **The trade-down team won 85, the trade-up team 49, and 6 were ties**, so the trade-down side won about 63% of decisive deals (*calc*). On ESPN's AV-based chart, example first-round premiums were **56% (pick 21, 2022), about 70% (pick 3, 2023, the second-largest first-round non-QB overpay since 2004) and 64% (pick 10, 2019)**, while the 2022 deal was roughly even on Johnson (816 vs 800 points). Reliability: Medium-High; this is one outlet's model ([ESPN](https://global.espn.com/nfl/draft2024/story/_/id/39964243/nfl-draft-seven-cliches-trading-why-flawed-process)). SIS found that the average current-year first-round trade-up **moved 5 slots and paid excess production equal to the value of pick 109** ([Sports Info Solutions](https://www.sportsinfosolutions.com/?p=7743)). Every one of **25 trades that moved up for a first-round QB using only picks overpaid** by ESPN's pick valuations. Reliability: Medium; seen in a search snippet ([ESPN](https://global.espn.com/nfl/draft2021/story/_/id/31173355/all-29-s-nfl-teams-traded-draft-quarterback)). Brill and Wyner's worked example, pick 3 for picks 12 and 42 (2013), shows how much the yardstick matters. The pick-3 side won by 31% on Johnson and by 40% on expected elite players, but lost by 135% on expected surplus ([arXiv 2411.10400](https://ar5iv.labs.arxiv.org/html/2411.10400)).

### Adjacent picks are near coin flips, and drafting skill barely persists

Across all rounds, a player starts more games than the next player taken at his position **53% of the time**, and makes more Pro Bowls **51%** of the time. In round 1 those figures are 58% and 55% ([NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)). Team draft performance relative to slot correlates **0.06 year to year (0.02 per pick)**. General managers' per-pick correlation is 0.03, and one three-year block correlates with the next at **0.24** ([Neil Paine](https://neilpaine.substack.com/p/no-team-can-beat-the-draft)). PFF's chance simulation found that the best four-year drafting record (2017–20, 64th percentile) would be matched by luck about 25% of the time. The best 15-year record (56th percentile) would be matched about 52% of the time ([PFF](https://www.pff.com/news/nfl-historical-draft-success-for-all-32-nfl-teams)).

## Draft outcomes fall by about a third per round

### Starter rates by round

The cleanest round-by-round series is The Hogsty's hand count of **full-time starters for four or more seasons, 2000–2019 drafts**. Reliability: Medium-High; the sample is large and the counts are transparent, but they were compiled manually ([The Hogsty](https://www.thehogsty.com/2025/04/21/updated-the-odds-of-success-for-a-draft-pick-part-4/)).

| Round | 4+ season full-time starter | Count | Second contract, any team (c. 2010–17) | Career length, 2012 class (yrs) |
|---|---|---|---|---|
| 1 | **70.6%** | — | ~50% | 8.6 |
| 2 | **49.0%** | — | ~43% | 7.0 |
| 3 | **28.8%** | 199/691 | ~32% | 6.6 |
| 4 | **20.1%** | 145/723 | no public figure | 5.3 |
| 5 | **14.9%** | 103/691 | no public figure | 5.5 |
| 6 | **8.7%** | 66/759 | no public figure | 4.6 |
| 7 | **5.9%** | 51/860 | no public figure | 3.1 |

The second-contract column is from ([The 33rd Team](https://www.the33rdteam.com/?p=6835)), Medium-Low reliability because it was seen only in search snippets. That source also reports that about 30–31% of first-rounders re-sign with the drafting team and that 51% of third-rounders get no second contract. Career length counts seasons on a roster or practice squad, for one class only ([Over The Cap](https://overthecap.com/revisiting-the-2012-nfl-draft)). Each round yields about 0.6–0.7 times the previous round's starter rate. Looser bars roughly double the late-round figures: 23.1% of round 5–7 picks since 2010 started for at least one season ([Blogging The Boys](https://www.bloggingtheboys.com/dallas-cowboys-draft/200615/late-round-draft-picks-udfa-success-rates-trade), Medium-Low). One tension deserves flagging. A 70.6% four-year-starter rate in round 1 sits awkwardly beside a roughly 50% any-team second-contract rate. The likely explanation is that the 33rd Team's "second contract" counts only meaningful deals, but the source is too thin to confirm. In games started per season, first-rounders average 10, seventh-rounders 1.87 and undrafted players 1.8 (2010–2020 drafts, 2010–2023 seasons) ([Endava](https://www.endava.com/insights/articles/nfl-draft-day-analyzing-the-success-of-drafted-players-vs-undrafted-free-agents), Medium).

### Star and bust rates are published cleanly only for round 1

RotoWire's study of **800 first-round picks, 2000–2024**, gives at-least-one-Pro-Bowl rates of **68% at pick 1, 56% at picks 5 and 13, and 48% at pick 24**. It defines a bust as starting one or fewer full seasons. Bust rates are **17% for picks 1–5 combined**, 13% at pick 5 and 9% at pick 13, rising to **50% at pick 32 and 57% at picks 22 and 26**. Reliability: Medium. Each slot has only about 25 picks, and some figures look anomalous, such as a 36% first-team All-Pro rate at pick 5 against 8% at pick 1 ([RotoWire](https://www.rotowire.com/football/article/nfl-draft-pick-value-analysis-105496)). Those late-first bust rates conflict with The Hogsty's 70.6% round-1 four-year-starter rate. If roughly 30% of all first-rounders miss the four-year bar, 50%+ cannot fail a one-season bar at the late slots unless RotoWire's "full season" is far stricter. The game should treat RotoWire's shape (low at the top, high late) as more reliable than its late-round level. Rounds 1–3 supply **over 75% of Pro Bowl selections from under 25% of the player pool** ([Endava](https://www.endava.com/insights/articles/nfl-draft-day-analyzing-the-success-of-drafted-players-vs-undrafted-free-agents)). Among round 3–7 picks from 2000–2019, only **20 of about 3,700 (about 0.5%) earned two or more first-team All-Pro selections** ([The Hogsty](https://www.thehogsty.com/2025/04/21/updated-the-odds-of-success-for-a-draft-pick-part-4/)). No published round-by-round Pro Bowl or All-Pro table for rounds 2–7 covering 2005 onward was found in accessible text.

### Position shifts the round baseline by 10–20 points

PFF defines a "hit" as a snap share over the first four seasons of at least two-thirds of a full-time-starter baseline. On that measure, **Day 1 (round 1) hit rates run from 49.3% (edge) to 73.3% (TE)** and **Day 2 rates from 12.8% (QB) to 48.6% (interior OL)**. Relative to slot expectation, the biggest gains are interior OL (+11.1 on Day 1, +19.4 on Day 2), S (+10.4 and +13.1) and TE (+14.2 on Day 1). The biggest shortfalls are edge (−13.3 and −11.0), CB on Day 1 (−9.6) and QB on Day 2 (−16.8). Reliability: High for the method; the draft years are given only as "since about 2006" ([PFF](https://pff.com/news/draft-what-historical-hit-rates-reveal-about-positional-success)). In rounds 3–7 (2000–2019), **OL led every round with a 22.0% four-year-starter rate**, TE was close behind at 21.2%, and **RB (6.8%) and QB (7.0%) were worst** ([The Hogsty](https://www.thehogsty.com/2025/04/21/updated-the-odds-of-success-for-a-draft-pick-part-4/)). First-round fifth-year option rates since 2011 range from **TE 89% (+30 vs slot) and DI 71% (+11) down to RB 38% (−15), QB 54% (−12) and LB 46% (−12)** ([SumerSports](https://sumersports.com/the-zone/fifth-year-options-revisited/)). RBs hit about on expectation in round 1 (60.6%, +0.1) yet have the lowest option rate. That signature is "productive but not paid", which fits low positional value.

### Undrafted players match seventh-rounders in role, not in odds

About **220 undrafted free agents sign each year**, roughly as many as the about 235 players drafted ([Endava](https://www.endava.com/insights/articles/nfl-draft-day-analyzing-the-success-of-drafted-players-vs-undrafted-free-agents)). Survival tracks the signing guarantee. Among 2019–2020 UDFAs, the share still on any roster or practice squad that September rose from **21.6% at a $0 guarantee and 40.9% at $10–20k to 69.4% at $40–60k and 75.0% at $100k+**. The share on the signing team's active roster ranged from 4.1% at $0 to about 20–26% at $60k+. The author judges UDFA hit rates "much lower than the 6th and 7th round draft picks." Reliability: Medium-High; the 2020 data were distorted by the pandemic ([Over The Cap](https://overthecap.com/?p=16939)). About 30% of active rosters are undrafted, and about 20% of UDFAs make an opening roster (Low-Medium) ([Yahoo](https://au.sports.yahoo.com/the-nfl-drafts-secret-round-170012115.html)). **Nearly 44% of undrafted Pro Bowl selections are special teamers**, against under 1% of drafted selections. Undrafted players hold 4 of 46 Hall of Fame slots for careers beginning 1994–2009, the same as round 3 ([Endava](https://www.endava.com/insights/articles/nfl-draft-day-analyzing-the-success-of-drafted-players-vs-undrafted-free-agents)). No verified multi-year starter rate or second-contract rate for undrafted players exists in public sources.

## Veterans are priced by position share, then overpaid in free agency

### Position pay shares: QB alone, then edge rushers, WRs and interior defenders

| Position | Top APY % of cap, 2011 (*calc*) | 2023 (*calc*) | Entering 2026 (*calc*, $301.2M cap) |
|---|---|---|---|
| QB | 15.0 | 23.1 | 20.9 |
| Edge | 10.6 | 12.5 | 16.6 |
| WR | 13.5 | 13.3 | 14.0 |
| IDL | 12.5 | 14.1 | 12.6 |
| CB | 10.0 | 9.3 | 10.3–11.2 |
| OT | 9.6 | 11.1 | 10.0 (LT), 9.6 (RT) |
| C | 6.8 | 6.3 | 9.0 |
| S | 8.2 | 8.5 | 8.4 |
| G | 7.1 | 9.1 | 8.3 |
| RB | 11.8 | 7.1 | 7.5 |
| LB | 8.3 | 8.9 | 7.0 |
| TE | 6.2 | 7.6 | 6.3 |
| K / P | — | — | 2.3 / 1.4 |

The 2011 and 2023 columns divide PFF's top APYs by the caps of $120.0M and $224.8M ([PFF](https://www.pff.com/news/nfl-analyzing-state-of-the-nfl-running-back-market)). PFF's "Percent Growth" column is really the 2023/2011 ratio. The 2026 column uses a CBS roundup with internal inconsistencies, Medium reliability ([CBS Sports](https://www.cbssports.com/nfl/news/highest-paid-players-at-every-nfl-position-2026/)), and the 2026 cap from ([TSN/Barnwell](https://www.tsn.ca/nfl/article/do-big-nfl-free-agent-signings-pay-off-sorting-recent-deals-n1-48259731/)). These are current top APYs divided by the current cap. Deals signed under a lower cap were a larger share at signing, so these figures understate the cap share at signing. The trend is clear: **the QB share rose by about half, the edge share jumped by 2026, interior OL rose, and RB fell from 11.8% to 7.1%**. PFF describes the RB top-of-market's roughly 12% growth from 2011 to 2023 as "at least 60% less growth than every other position", before a 2024–25 rebound ([PFF](https://www.pff.com/news/nfl-analyzing-state-of-the-nfl-running-back-market)). Over The Cap's off-ball LB history shows how much a single position's top share swings: from **5.4% to 10.8% of cap at signing across 2018–2026**, against an all-time high of 12.4% in 1998. Reliability: High ([Over The Cap](https://overthecap.com/contract-history/linebacker)). Caps rose from $182.5M (2021) to $208.2M (2022), $224.8M (2023), $255.4M (2024) and $279.2M (2025) ([Over The Cap](https://overthecap.com/breaking-down-free-agent-contract-signings-from-2021-to-2025)).

### The free-agent overpay is consistent and measurable

Barnwell graded the **top 50 free agents by APY in each offseason from 2013–2022 (500 players)** on a subjective 0–6 scale. The average grade was **2.26**, and he puts the chance that a top-50 free agent delivers a successful contract (grade 3 or better) at **about 41%**. **The bottom half of the top 50 succeeded more often than the top 10, top 20 or top half.** RBs were worst: 1 success in 10. S, DT and interior OL were the most productive. Reliability: Medium; the grades are subjective, but the sample is large ([TSN/Barnwell](https://www.tsn.ca/nfl/article/do-big-nfl-free-agent-signings-pay-off-sorting-recent-deals-n1-48259731/)). PFF's WAR study of **464 signings from 2013–17** (the top 10 APYs at each of 12 positions each year) found that the contract year, before signing, held the largest share of four-year WAR at 31.3%. Year 1 with the new team was nearly equal, and year 2 dropped almost 10 points. Only **31.9% had a better year 2 than year 1, and 19.8% a better year 3**. Safeties (10% better in year 3 than year 1) and WRs (11.1%) aged worst on that measure. Reliability: High ([PFF](https://pff.com/news/nfl-revisiting-the-winners-curse-in-nfl-free-agency)). In the 2025 offseason, 9 of 25 players (36%) who signed for $15M+ APY earned a PFF grade of 70+ on 500+ snaps ([PFF](https://www.pff.com/news/2026-nfl-free-agency-examining-the-surplus-of-one-year-contracts)). A hobbyist study of 9,041 player-seasons from 2015–2024 found rookie contracts averaging **+0.25** on a performance-minus-salary z-score and veteran contracts **−0.84**. Reliability: Low; the study is not peer-reviewed and its article text is AI-written by its own credit ([Highcove](https://ghighcove.github.io/nfl-salary-analysis/article/medium_ready.html)). The mechanism is the textbook winner's curse: the highest bidder in a common-value auction is the one who overrated the player most ([FiveThirtyEight](https://fivethirtyeight.com/features/ndamukong-suh-is-cursed)).

### Age: the line falls at 28, contracts shorten, and RBs fall first

Free sources here are thin. In Barnwell's sample, **signees aged 24–27 were better bets than those 28–30 or 31+, with "no meaningful drop-off" between 28–30 and 31+** ([TSN/Barnwell](https://www.tsn.ca/nfl/article/do-big-nfl-free-agent-signings-pay-off-sorting-recent-deals-n1-48259731/)). The average age of 2021 team-switching free agents was **28.65 (median 28)** ([Over The Cap](https://overthecap.com/?p=17960)). RB production peaks around 27, and the market for backs aged 30+ is thin ([ESPN](https://africa.espn.com/blog/nflnation/post/_/id/123542/inside-slant-running-back-cliff-after-age-27); [CBS Sports](https://www.cbssports.com/nfl/news/derrick-henry-extension-why-history-favors-ravens-veteran-rb-to-dominate-again-in-age-31-season)). In 2026, 34 of at least 56 one-year deals (excluding tags), about 61%, went to players 28 or younger ([PFF](https://www.pff.com/news/2026-nfl-free-agency-examining-the-surplus-of-one-year-contracts)). **No free, published APY-by-age curve by position exists.**

### Guarantees cover about 55–60% of headline value, and half of deals end in a release

For free-agent, franchise and transition signings of **$2M+ APY from 2021–2025**, injury guarantees ran **56.0–60.4% of total value** and full guarantees **49.6–56.1%**. **Average length fell from 2.08 to 1.91 years**, and average APY ran $5.7–6.9M. Deals of $20M+ APY rose from 3 to 9 a year and shortened from 4.3 to 3.1 years. Deals of $2–5M were just over half of all signings, averaging 1.4 years. Total free-agent spending rose 136% over the period while the cap rose 153%. Reliability: High ([Over The Cap](https://overthecap.com/breaking-down-free-agent-contract-signings-from-2021-to-2025)).

| Contract length | Expired | Terminated | Pay cut | Pay raise | Extended |
|---|---|---|---|---|---|
| 2 yrs | 43.0% | 44.7% | 5.7% | 5.1% | 1.5% |
| 3 yrs | 24.9% | 54.2% | 13.2% | 5.0% | 2.7% |
| 4 yrs | 18.3% | 58.4% | 14.3% | 4.8% | 4.2% |
| 5+ yrs | 12.4% | 51.1% | 21.3% | 7.9% | 7.3% |
| **All** | **29.1%** | **50.7%** | **11.6%** | **5.5%** | **3.2%** |

The table covers about 2,000+ vested-veteran contracts signed since 2011; restructures are not tracked. Reliability: High ([Over The Cap](https://overthecap.com/nfl-contract-fates)). By position, **CBs were terminated most (62.3%), followed by RBs (55.8%) and WRs (55.3%)**. QBs were terminated least among starters (41.7%) and extended most (11.8%), with LTs next (37.5% terminated, 7.8% extended). PFF's study of 863 unrestricted free-agent signings from 2013–21 gives the rule of thumb **P(complete) ≈ 1/length**: about 50% for two-year deals and about 33% for three-year deals. Players who don't complete a deal serve about half its paper length ([PFF](https://www.pff.com/news/nfl-free-agents-finish-out-contracts)). Two more studies agree. Of 2,007 contract years on multi-year deals from 2011–15, 62% were actually served ([The Ringer](https://www.theringer.com/nfl/2019/3/15/18266458/free-agent-contracts-guaranteed-money-how-long-do-deals-last)). Of 197 free-agent deals of three or more years, 61% never reached year 3 ([PFT](https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/most-players-dont-make-it-to-year-3-of-a-multi-year-deal)).

### Re-signing versus the open market: a direction, not a number

Commentary holds that re-signing players take less than the open market would pay, because "you generally have to overpay to get a player to leave" ([CBS Sports](https://picks-s6.cbssports.com/nfl/news/nfl-teams-offseason-spending-most-expensive-free-agent/), Low). Yet a USA Today value-above-market analysis, seen only in a snippet, found re-signed players averaging **about −$2.8M against −$1.8M for outside free agents** (−$3.6M against −$2.9M above $3.5M APY). Reliability: Low-Medium; unverified ([inkl/USA Today](https://www.inkl.com/news/proof-that-signing-nfl-free-agents-is-more-cost-effective-than-keeping-homegrown-players)). A 2022 preprint finds that franchise-tagged players get smaller extensions, but the abstract gives no figures ([arXiv 2208.06972](https://arxiv.org/abs/2208.06972)). A second consecutive tag costs 120% of the first ([NFL.com](https://www.nfl.com/news/projecting-long-term-contracts-for-2021-s-franchise-tagged-players)). **No matched comparison of re-sign APY against open-market APY for comparable players is public.** Neither is any free table of dollars per AV or per WAR by position. The best general anchor is **about 11.4 marginal team AV per win** (team wins = −9.63 + 0.0876 × team AV) ([Football Perspective](https://www.footballperspective.com/how-to-determine-the-appropriate-salary-cap-values-for-veterans-part-ii/)), along with PFF's 1 WAR = 20% of cap.

## Veterans fetch picks along a ladder set by position, age and contract

The transaction record from 2017–2025 sorts cleanly into tiers. Reliability is High for the deal terms, which are reported transactions. Ages are mostly not given in the sources.

| Tier | Price in picks | Cited examples |
|---|---|---|
| Prime franchise QB | **two to three 1sts plus Day-2 picks and/or players** | Watson 2022 (three 1sts, a 3rd, two 4ths; age 26; then 5 yrs/$230M fully guaranteed); Wilson 2022 (two 1sts, two 2nds, a 5th, three players); Stafford 2021 (two 1sts, a 3rd, plus a starting QB) ([ProFootballRumors](https://profootballrumors.com/2023/02/quarterbacks-traded-for-day-1-or-day-2-picks-since-2000)) |
| Elite young non-QB, premium position, end of rookie deal or newly extended | **two 1sts (plus extras)** | Mack 2018, Ramsey 2019, Tunsil 2019, Adams 2020 ([CBS Sports](https://www.cbssports.com/nfl/news/history-of-nfl-teams-trading-first-round-draft-picks-for-veterans-winners-losers-from-last-five-years)); Parsons 2025 (two 1sts plus a DT, then 4 yrs/$188M) ([NFL.com](https://www.nfl.com/news/micah-parsons-packers-cowboys-trade)); Gardner 2025 deadline (two 1sts plus a WR) ([Fox Sports](https://www.foxsports.com/stories/nfl/nfl-trade-deadline-priciest-in-season-deals-league-history-after-jets-moves)) |
| Very good young starter, any non-RB position | **one 1st, often plus a Day-2 or Day-3 pick** | Diggs 2020, Buckner 2020 (No. 13), Fitzpatrick 2019 (No. 18), F. Clark 2019, A. Cooper 2018, Cooks 2017 and 2018 ([CBS Sports](https://www.cbssports.com/nfl/news/history-of-nfl-teams-trading-first-round-draft-picks-for-veterans-winners-losers-from-last-five-years)); Hill, Adams, A.J. Brown, Chubb 2022 ([ABC7/Barnwell](https://abc7.com/post/nfl-trades-2022-23-hindsight-evaluations-deals/17880381/)); Q. Williams 2025 (1st and 2nd) ([Fox Sports](https://www.foxsports.com/stories/nfl/nfl-trade-deadline-priciest-in-season-deals-league-history-after-jets-moves)) |
| Older star (about 29+), big contract, or expiring rental | **a 2nd to a 3rd** | Mack 2022 (2nd, 6th), Sweat 2023 (2nd), L. Williams (2nd, 5th), Ramsey 2023 (3rd plus a TE), C. Young 2023 (conditional 3rd) ([ABC7/Barnwell](https://abc7.com/post/nfl-trades-2022-23-hindsight-evaluations-deals/17880381/)) |
| Elite RB in his prime | **Day-2 and Day-3 picks only** | McCaffrey 2022 (2nd, 3rd, 4th, 5th) ([ABC7/Barnwell](https://abc7.com/post/nfl-trades-2022-23-hindsight-evaluations-deals/17880381/)) |
| Bridge or veteran-starter QB | **about a 3rd** | Taylor 2018, Ryan 2022, G. Smith 2025, Howell 2024 (3rd, 5th), Cousins 2026 (2027 3rd) ([ProFootballRumors](https://profootballrumors.com/2023/02/quarterbacks-traded-for-day-1-or-day-2-picks-since-2000)) |
| Cap dump or troubled player | **Day 3, or the seller pays** | A. Cooper 2022 (5th/6th swap), Ridley (conditional 5th/4th) ([ABC7/Barnwell](https://abc7.com/post/nfl-trades-2022-23-hindsight-evaluations-deals/17880381/)); Mayfield 2022 (seller absorbed $10.5M of $18.858M, got a conditional late pick) ([PFF](https://pff.com/news/draft-nfl-contracts-primer-how-much-cap-space-teams-need-fifth-year-option-deep-dive-and-more)) |

Contract status changes who pays the cash more than it changes the pick count. **Sellers who retain salary raise the return.** Tannehill 2019 ($5M retained) brought a 4th. Von Miller 2021 ($9M) brought a 2nd and a 3rd. Roquan Smith 2022 ($4.8M) brought a 2nd and a 5th. Quinn 2022 ($7.1M) brought a 4th, a deal PFF reads as about $7M buying pick 133. In pure dumps the acquirer is paid in picks for taking salary, as Cleveland was when it took $16M of a QB's salary in 2017 and also received a 2018 2nd. Reliability: Medium-High ([PFF](https://pff.com/news/draft-nfl-contracts-primer-how-much-cap-space-teams-need-fifth-year-option-deep-dive-and-more)). Trades built around a new extension still cost one to two firsts, so **the acquirer pays twice, in picks and then in a market contract**. Firsts traded for veterans rose from 5 in 2011–16 to **13 in March 2016–March 2021** ([CBS Sports](https://www.cbssports.com/nfl/news/history-of-nfl-teams-trading-first-round-draft-picks-for-veterans-winners-losers-from-last-five-years)). WR and CB first-rounders are the most often traded, at 27 of 90 since 2011 ([SumerSports](https://sumersports.com/the-zone/fifth-year-options-revisited/)). On who wins, Barnwell's hindsight review of **23 trades from 2022–23 scored acquirers 11, sellers 10 and lose-lose 2**. Sellers won big on aging or big-contract QBs and veterans, while acquirers won on younger players ([ABC7/Barnwell](https://abc7.com/post/nfl-trades-2022-23-hindsight-evaluations-deals/17880381/)). CBS judged about half of 13 first-for-veteran deals from 2016–20 won by the acquirer ([CBS Sports](https://www.cbssports.com/nfl/news/history-of-nfl-teams-trading-first-round-draft-picks-for-veterans-winners-losers-from-last-five-years)). **No large-sample statistical study of player-for-pick trades, and no published price regression by position and age, exists.**

## Where nothing public exists

The game's tuning should treat these as open: the soak sets the values, and no sourced band can check them. **An APY-by-age curve by position** is behind Over The Cap's premium filters. **Dollars per AV or per WAR by position** would need PFR's AV joined to contract data. **A matched comparison of re-sign against open-market pay**, and a numeric tag discount, are also missing. **Second-contract rates for rounds 4–7 and for undrafted players** are in premium data only. **Round-by-round star rates past round 1 for 2005 onward** have not been published. **The share of a team's total surplus that comes from rookie deals** has no source either. **Post-2020 drift of trade prices away from the Johnson chart** is covered only by a paywalled PFF piece. **Per-slot outcome variance tables** are not published, but Brill and Wyner's open code (GitHub snoopryan123/NFL_draft_chart_Ryan) could reproduce them. **A statistical study of player-for-pick trade outcomes** has not been done. The Rich Hill chart has no primary-source values. Massey and Thaler's 2013 journal parameters and per-pick surplus tables were not retrieved, so the 2005 working-paper figures stand in for them.

## Suggested bands for the game's soak checks (all inferences)

Everything in this section is **inference from the findings above, not a published figure**. It describes player types generically and uses no real league, team or player names. Money is given as a share of the cap, so the bands survive the game's own cap and growth. Where the real-world sources conflict, the band is set wide and the conflict is noted. The game's current starting pick chart (1,000 / 433 / 197 / 90 at picks 1 / 10 / 32 / 64) already matches the real trade convention exactly. That fits the "market layer" role below, but it should not be the "true worth" curve.

### Pick value from slot history (#69 Q5)

The soak-measured **expected worth of players taken at each slot** should land in the performance band. The AI **market chart** should stay steep. The gap between them is intended.

| Pick | True worth from slot history, % of pick 1 (inference) | AI market chart, % of pick 1 (inference) | Rookie surplus, % of the peak slot (inference) |
|---|---|---|---|
| 1 | 100 | 100 | 55–70 |
| 10 | 60–90 | 40–55 | 90–100 (peak band 8–16) |
| 32 | 40–66 | 15–22 | 75–90 |
| 64 | 25–41 | 5–10 | 50–60 |
| 100 | 15–26 | 2–4 | 28–36 |
| 150 | 8–17 | 0.7–1.5 | 15–21 |
| 200 | 3–11 | 0.2–0.5 | 5–9 |
| 250 | 2–7 | ~0.1 | 0–3 |

Two shape checks go with these levels. Surplus by slot must peak inside picks 8–16 and must not peak at pick 1. Unless the top pick is a franchise QB, pick 1's surplus should sit at 55–70% of the peak. Round 1's worth should also vary between classes much more than later rounds do: a coefficient of variation across seasons of about 20–35% for round 1, against about 10–20% for rounds 2–7. For **future picks**, the AI market should discount next year's first by about 0.4–0.7 times, so that next year's round n trades roughly like this year's round n−1. Late rounds should be discounted less. The true-worth side should discount by only about 10–25%. The game's current starting multipliers (0.85 for next year, 0.6 for two years out) sit at the analyst end for next year. They are too gentle for a market that should reproduce the real convention. For **trade-ups**, the AI should price them at or up to about 20% above the market chart. Measured against true worth, that is a 30–70% overpay. **The trading-down side should end up ahead on realised worth in about 55–65% of trade-ups**, and every QB-driven trade-up made with picks alone should cost more than its true worth.

### Draft rates by round (#69 Q7, with #21)

| Outcome (one fixed definition each) | R1 | R2 | R3 | R4 | R5 | R6 | R7 | Undrafted |
|---|---|---|---|---|---|---|---|---|
| Full-time starter 4+ seasons | 63–78% | 42–56% | 24–34% | 16–24% | 11–19% | 6–12% | 4–8% | 1–3% each |
| Second contract, any team | 45–60% | 38–48% | 27–37% | 18–27% | 12–20% | 7–14% | 4–10% | 2–6% |
| Bust: ≤1 full season as starter | top 5: 10–20%; mid R1: 20–35%; late R1: 30–50% | — | — | — | — | — | — | — |
| ≥1 all-star selection | top 10: 50–68%; late R1: 40–50% | about half of R1 | — | — | low single digits from R5 | — | — | rare, about 40%+ of them specialists |
| Multiple first-team all-league selections | — | — | ~0.5% across R3–R7 combined | — | — | — | — | — |
| Career length, seasons (mean) | 7.5–9 | 6–7.5 | 5.5–7 | 4.5–6 | 4.5–6 | 4–5 | 3–4 | below R7 |
| Option year exercised (first-rounders) | 55–65% | — | — | — | — | — | — | — |

These bands rest on the sources above. Starter rates come from the 2000–19 four-year count, with about ±7 points early and ±3–4 late. Rounds 1–3 second-contract rates come from the snippet-level 2010–17 figures. Rounds 4–7 and undrafted are extrapolated and unsourced. The bust gradient is from the round-1 pick study, with its late-round level lowered to stay consistent with the 70% starter rate. Career length is from a single class. As rough checks, each round's four-year-starter rate should be 0.55–0.75 times the previous round's, adjacent picks at the same position should come out "better" only 52–58% of the time, and AI team drafting skill should correlate below 0.10 year to year and only 0.10–0.25 across three-season blocks.

**Position modifiers on the round baseline:**

| Player type | Modifier on round baseline (inference) |
|---|---|
| Interior linemen, safeties, tight ends | +10 to +15 points early |
| Offensive linemen | stay best in late rounds |
| Edge rushers and corners in round 1 | about −10 |
| QBs from round 2 on | about −15; a late-round passer becomes a multi-year starter only about 5–9% of the time |
| Late-round running backs | about 5–9% |
| First-round running backs | hit at about the base rate but get option years and second deals well below it ("productive but not paid") |

Undrafted players should make an opening roster about 15–25% of the time, scaling up with signing guarantee. Undrafted players should fill about 25–35% of active rosters league-wide.

### Market tracks worth (#69 Q3, with #34)

| Position group | Top contract as % of cap (inference) |
|---|---|
| Franchise passer | 20–24% |
| Edge rusher | 14–17% |
| Wide receiver | 12–15% |
| Interior defensive lineman | 12–15% |
| Corner | 9–12% |
| Offensive tackle | 9–12% |
| Center, guard, safety | 7–10% |
| Off-ball linebacker | 6–9% (occasional spikes to 11%) |
| Running back | 6–8.5% |
| Tight end | 6–8% |
| Kicker | 1.5–2.5% |
| Punter | 1–2% |

**Ordering check:** the passer must lead by at least 4 points, and the RB and TE must not exceed the corner or tackle in the median season. The top 15–20 contracts by cap share should all be passers.

**Free-agent overpay checks:**

| Check | Band (inference) |
|---|---|
| Top-50 free agents whose realised worth over the deal meets or beats the contract | 35–45% |
| Most expensive decile vs the lower half of the top 50 | the top decile must not succeed more often |
| Signees whose year-2 worth beats year 1 | 25–40% |
| Signees whose year-3 worth beats year 1 | 15–25% |
| Mean surplus for veteran deals (true worth minus pay) | negative |
| Mean surplus for rookie deals | positive |

**Contract structure checks:**

| Check | Band (inference) |
|---|---|
| Guaranteed share of headline value | 50–62% |
| Average free-agent length | 1.8–2.3 years |
| Average length, top-tier deals | 3–4.5 years |
| Average age at signing | 27.5–29.5 |
| Ages 24–27 vs 28+ | 24–27 should beat 28+ on realised value |
| Running backs | value and pay drop off from about 28 |

**Contract fates across multi-year veteran deals:**

| Fate or rule | Band (inference) |
|---|---|
| Expire | 25–35% |
| Released | 45–56% |
| Pay cut | 8–15% |
| Extended | 2–6% |
| Completion rate | about 1/length, within ±10 points |
| Most-released player types | corners, RBs and WRs |
| Least-released player types | passers, left tackles and kickers |

Re-signing should come in **5–15% cheaper in dollars** than the same player's open-market price. This is an inference with no published figure behind it. Re-signers should not show better value per dollar than outside signings, because teams keep the players they overrate.

### Price parity (#69 Q6, ±15%)

Real-world anchors for the exchange rate between picks, prospects and pros, read on the AI market chart:

| Player type | Expected market value in picks (inference) |
|---|---|
| Prime franchise passer, about 26–31 | 2–3 firsts' market value plus about a second |
| Elite young non-passer at a premium position (pass rusher, corner, tackle, interior lineman) at the end of his rookie deal or on a new market deal | 1.5–2.2 mid-first market values |
| Very good young starter at a non-RB position | 0.8–1.3 mid-first values |
| Star aged about 29+, or any veteran on a big guaranteed deal | 0.25–0.5 of a mid-first (a second to a third) |
| Expiring rental, elite RB, or bridge passer | a second at most, usually a third |
| Contract dump | negative value |

Seller-retained cash should buy picks at roughly **2.5–5% of the cap per Day-2 or Day-3 pick**. That is a *calc* from $5–9M per pick against caps of about $183–208M. The acquirer should pay twice, in picks and then in a market contract.

On the **true-worth** side, the ±15% parity check should hold three ways. A prospect valued at the expected worth of his slot should equal that slot's pick value. A pro with equal expected worth over the same horizon, net of his salary, should equal both.

**Win-share checks for player-for-pick trades:**

| Trade type | Acquirer win share (inference) |
|---|---|
| All player-for-pick trades | 40–60% |
| Younger player on a cheap deal | above 50% |
| Older player on a big guaranteed deal | below 50% |

If the AI market and true worth agree to within ±15% everywhere, the human player has no draft-market edge to find. The real-world gap of two to six times past pick 10 should survive in the market layer, softened by analytics-leaning GM types.

## Conclusion

The research changes the framing of #69's parity check. In the real league, picks, prospects and pros are not priced at parity. The market pays for the chance of a star, discounts next year's picks by about a round, and overpays to move up. Free agency overpays as a group, and most deals end early. Parity holds only on the performance side, where a mid-first pick, its expected player, and an equivalent veteran net of salary come out roughly even. The game's single worth function should therefore be the performance curve. The AI market should be a separate layer that leans steep and star-chasing, more so for QB-needy teams. The size of that gap is a tuning dial for difficulty, not a bug to remove.

The second implication is that position does most of the work. A hit at RB yields almost no surplus; a hit at edge or QB yields most of it. Late-round passers almost never become starters, and interior linemen beat their draft slot. #34's position values, applied once through replacement levels, will produce most of these patterns on their own, which makes them the best single test of whether the one-weight design works. The thinnest evidence is on age pricing and re-signing. Those bands should be held loosely until the soak's own history fills them.
