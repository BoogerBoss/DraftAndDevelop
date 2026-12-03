# Value of pro American football draft picks: curves, surplus, trade market, predictability

Scope note: every curve below is shown as a share of pick 1 (pick 1 = 100%) so they can be compared. Where a source publishes points, the raw points are given as well. "Approximate Value" (AV) is Pro-Football-Reference's single-number career value metric. "APY" means average per year of a contract. Eras matter: the rookie wage scale arrived with the 2011 collective agreement, so pre-2011 cost and surplus curves (Massey & Thaler) had much steeper rookie pay at the top.

## Q1. Published pick value curves (relative value of picks 1, 10, 32, 64, 100, 150, 200, 250)

### Takeaway
The traditional trade chart (Jimmy Johnson) and the curve fitted to real trades (Massey & Thaler's Weibull) are very steep: pick 10 is about 40-55% of pick 1, and pick 64 is about 5-9%. Performance-based curves are much flatter: pick 10 is about 57-89% of pick 1, and pick 64 is about 23-41%. Second-contract curves (Fitzgerald-Spielberger, Baldwin on-field) sit at the flat end.

### Comparison table (% of pick 1)

| Pick | Johnson chart (trade convention, early 1990s) | Massey-Thaler Weibull, trade market 1988-2004 (same-year fit) | Stuart AV chart (career AV) | Fitzgerald-Spielberger / OTC (2nd contract, 2011-15 classes) | Baldwin on-field value (2nd contract % cap, 2011-2020 classes, non-QB) | Baldwin SURPLUS (on-field minus rookie cost) |
|---|---|---|---|---|---|---|
| 1 | 100 (3000 pts) | 100 | 100 (34.6 AV) | 100 (3000 pts) | 100 | 100 (63 pts) |
| 10 | 43.3 (1300) | 50.2 | 57.5 (19.9) | 61.1 (1833) | 89 | 151 (95 pts) |
| 32 | 19.7 (590) | 19.4 | 36.1 (12.5) | 41.5 (1244) | 66 | 129 (81 pts) |
| 64 | 9.0 (270) | 6.8 | 23.4 (8.1) | 29.7 (892) | 41 | 87 (55 pts) |
| 100 | 3.3 (100) | 2.5 | 15.3 (5.3) | 22.2 (666) | 26 | 51 (32 pts) |
| 150 | 1.0 (31.4) | 0.7 | 7.8 (2.7) | 15.4 (461) | 17 | 29 (18 pts) |
| 200 | 0.4 (11.4) | 0.2 | 2.6 (0.9) | 10.5 (315) | 10 | 11 (7 pts) |
| 250 | n/a (chart stops at 224 = 2 pts) | 0.1 | n/a (224 = 0.1 AV) | 6.7 (202) | 7 | 1.6 (1 pt) |

Sources for the columns: Johnson and Stuart AV: [Football Perspective draft value chart](https://www.footballperspective.com/draft-value-chart/). Weibull: computed by me from the parameters in [Massey & Thaler NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf) (see below). Fitzgerald-Spielberger: [Over The Cap chart](https://overthecap.com/draft-trade-value-chart). Baldwin: [Open Source Football, "NFL draft value chart" (2023, updated 2024-25)](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/).

### Cited Findings
- **Johnson chart.** It values pick 1 at 3,000 points, pick 32 at 590, and pick 64 at 270. It covers only the first 224 picks because it predates compensatory and conditional-pick trading. It was built in the early 1990s by the Cowboys from gut instinct and past trades. Reliability: high as a description of the convention, but it is not empirical. — [NBC Sports Washington](https://www.nbcwashington.com/news/sports/nfl/nfl-draft-pick-trade-value-chart-breakdown/); [Brill & Wyner, CMSAC 2024](https://www.stat.cmu.edu/cmsac/conference/2024/assets/pdf/Brill24.pdf)
- **Johnson values at other picks.** Pick 10 = 1300, 33 = 580, 100 = 100, 150 = 31.4, 200 = 11.4, 224 = 2. — [Football Perspective](https://www.footballperspective.com/draft-value-chart/)
- **Stuart AV chart.** It is built on career Approximate Value (posts dated Nov 2012). Pick 1 = 34.6, 10 = 19.9, 32 = 12.5, 64 = 8.1, 100 = 5.3, 150 = 2.7, 200 = 0.9, 224 = 0.1. On this chart pick 100 is about 15% of pick 1, against about 3% on Johnson. A secondary source describes it as built on 38 years of data. Reliability: medium-high. The method is documented in linked posts, but the page itself doesn't state the seasons. — [Football Perspective](https://www.footballperspective.com/draft-value-chart/)
- **Massey & Thaler trade-market curve.** Value of pick t relative to pick 1 = exp(-λ(t-1)^β).
  - Same-year trades (n = 213): λ = .148, β = .700, R² = 0.999. Pick 10 = 50%, pick 20 = 31%, pick 30 = 21% of pick 1.
  - Including future picks (n = 276): λ = .121, β = .730, so pick 10 = 55%.
  - The curve got steeper over time. In 1988-96, λ = .092 and β = .775 (pick 10 = 60%, pick 30 = 29%). In 1997-2004, λ = .249 and β = .608 (pick 10 = 39%, pick 30 = 15%).
  - A team told the authors that "everybody has one" of these charts, and that its own was close to the 1997-2004 fit.
  - The 1988-2004 sample is from the working-paper version. The published version (Management Science 2013) uses a larger trade sample; Paine cites 1,078 draft-pick trades from 1983-2008.
  - Reliability: high (peer-reviewed), but the era is old. — [Massey & Thaler NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf); [Neil Paine](https://neilpaine.substack.com/p/no-team-can-beat-the-draft)
- **Weibull values I computed** from the same-year parameters: pick 64 = 6.8%, 100 = 2.5%, 150 = 0.7%, 200 = 0.2%. With the 1997-2004 parameters: pick 32 = 13.4%, 64 = 4.5%. This is my arithmetic from the published parameters; the paper only plots the first 100 picks. — derived from [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)
- **Massey & Thaler headline.** Pick 1 was valued in trades as much as picks 10 and 11 combined, and as much as the last four first-round picks combined. — [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)
- **Fitzgerald-Spielberger chart (2020).** It is built from the second contracts of 2011-2015 draft classes. Each contract is expressed as a percentage of the average of the top-5 APY at the player's position, then smoothed across neighbouring picks. Pick 1 is anchored at 3,000 to match Johnson. Points: 1 = 3000, 10 = 1833, 32 = 1244, 64 = 892, 100 = 666, 150 = 461, 200 = 315, 250 = 202. Reliability: medium-high; the sample is only five draft classes. — [Over The Cap](https://overthecap.com/draft-trade-value-chart)
- **Baldwin (Open Source Football).** On-field value is second-contract APY as a percent of the cap. Players with no second contract score zero, and the curve is smoothed across picks. The sample is draft classes 2011-2020, non-QBs only.
  - Pick 1 costs about $41M in total (about $10.2M a year, 4.1% of the cap). Its on-field value is 6.5% of the cap, so its surplus is about 2.4% of the cap.
  - On-field points: 1 = 100, 10 = 89, 32 = 66, 64 = 41, 100 = 26, 150 = 17, 200 = 10, 250 = 7.
  - Reliability: high for a public model. The code and data are open. — [Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)
- **Baldwin's view of other charts.** He says Johnson, Stuart/PFR and Fitzgerald-Spielberger all overvalue top picks when those picks aren't used on QBs, and that Johnson is "nowhere close" to true value. — [Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)
- **PFF WAR chart (non-QB).** Pick 33 is worth 56% of pick 1. Other charts put pick 33 at 35.5% (AV), 19.3% (Johnson) and 40.9% (Fitzgerald-Spielberger). PFF converts WAR to money as 1 WAR = 20% of the cap: replacement level is 3 wins, and an average team earns 5 WAR using 100% of the cap. Reliability: medium; the article is partly paywalled. — [PFF, "Revisiting the Loser's Curse"](https://www.pff.com/news/nfl-revisiting-the-losers-curse-the-surplus-value-of-draft-picks)
- **Brill & Wyner (2013-2023 picks, outcome = second-contract APY % of cap).**
  - The Johnson and Weibull trade-market curves are "quite similar" to each other, and much steeper than expected-performance or expected-surplus curves.
  - Both the mean and the standard deviation of outcome fall convexly with pick number, so the chance of an elite outcome falls much faster than the mean.
  - The trade-market curve closely matches a curve proportional to P(second-contract APY > 15% of cap). Only 16 players (about 0.57%) of 2013-2023 draftees clear that bar.
  - — [Brill & Wyner, CMSAC 2024](https://www.stat.cmu.edu/cmsac/conference/2024/assets/pdf/Brill24.pdf)

### Inferences
- For a game there are two separate curves. One is a "market" curve that AI general managers trade on (Johnson or Weibull shape: pick 10 ≈ 45-50%, pick 32 ≈ 15-20%, pick 64 ≈ 5-9%). The other is a "true expected value" curve that drives player-outcome generation (Fitzgerald-Spielberger or Baldwin shape: pick 10 ≈ 60-89%, pick 32 ≈ 40-66%, pick 64 ≈ 30-41%). The gap between them is the exploitable edge a smart human player should find.
- A modern OTC-style chart (pick 250 ≈ 7% of pick 1) gives late picks far more value than Johnson (pick 224 ≈ 0.07%). Late-round picks should never be close to worthless in the true-value model.

### Gaps
- I couldn't retrieve the Pro-Football-Reference chart page (HTTP 403), so the Stuart values come from the Football Perspective mirror. The seasons behind the Stuart AV values aren't stated on that page.
- I didn't extract the published 2013 Management Science parameter estimates. The Weibull numbers here are from the 2005 NBER working paper.
- I found no published Rich Hill chart values from a primary source.

## Q2. Surplus value by slot (on-field value minus rookie contract cost)

### Takeaway
Every surplus study finds that pick 1 is not the most surplus-rich pick. Pre-2011, Massey & Thaler put the peak at about pick 43, early round 2. Under the 2011 wage scale, Baldwin puts the peak at picks 12-14, where surplus is about 1.6x that of pick 1, with a secondary bump at pick 33. Brill & Wyner's 2013-2023 fit also peaks in the middle of round 1.

### Cited Findings
- **Massey & Thaler (pre-2011 rookie pay).** Surplus rises through the first round and into the second. The lowess curve peaks at about $750,000 per player-year at pick 43, then declines over the next 200 picks. Surplus is positive everywhere. The last first-round pick produces more surplus than pick 1 on average, "and costs one quarter the price." Historically, pick 1 earned about 60% more over the rookie deal than pick 7. Performance data are from the 1991-2002 seasons. — [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)
- **Massey & Thaler on the curve's tail.** The upturn at the end of the draft is "primarily due to a single outlier", Tom Brady at pick 199. — [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)
- **Baldwin (2011-2020 classes, rookie-scale era).**
  - Surplus points (0-100 scale) by pick: 1 = 63, 10 = 95, 12 and 14 = 100 (peak), 13 = 99, 32 = 81, 33 = 86 (local high), 64 = 55, 100 = 32, 150 = 18, 200 = 7, 250 = 1.
  - The same picks in surplus APY (% of cap): 1 = 2.33, 10 = 3.49, 32 = 2.98, 64 = 2.02, 100 = 1.16, 150 = 0.66, 200 = 0.27, 250 = 0.05.
  - Pick 1 is below picks 5-33 generally.
  - — [Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)
- **Brill & Wyner (2013-2023).**
  - Expected surplus relative to pick 1 is above 1 throughout round 1 and peaks in the middle of round 1.
  - Under nonlinear, eliteness-weighted valuations, the loser's curse "diminishes significantly": the surplus peaks "barely lie above 1".
  - A companion arXiv paper argues there is no loser's curse if a team is seeking an elite QB.
  - — [Brill & Wyner, CMSAC 2024](https://www.stat.cmu.edu/cmsac/conference/2024/assets/pdf/Brill24.pdf); [arXiv 2411.10400](https://arxiv.org/html/2411.10400v4)
- **PFF summary.** PFF summarizes the surplus peak as falling "somewhere between the late first round and early second round". — [PFF](https://www.pff.com/news/nfl-revisiting-the-losers-curse-the-surplus-value-of-draft-picks)
- **Value by round (OTC, 2011-2019 classes).** Second-contract APY as a share of the cap four years later averages:
  - Round 1: 5.3% (SD 1.5%, by class from 2.0% in 2015 to 6.8% in 2019)
  - Round 2: 3.2%
  - Round 3: 2.5%
  - Round 4: 1.6%
  - Round 5: 1.3%
  - Round 6: 0.8%
  - Round 7: 0.5%
  - — [Over The Cap, discounting future picks](https://overthecap.com/discounting-of-future-nfl-draft-picks)

### Inferences
- A rookie-scale game economy should reproduce a surplus curve that peaks around pick 10-15 and stays high through about pick 35. Pick 1's surplus should be about 60-65% of that peak, and pick 250's surplus should be close to zero.
- The QB exception matters. Baldwin excludes QBs, and Brill & Wyner show that the curve steepens for elite-QB seekers. Top picks spent on a franchise QB can carry more surplus.

### Gaps
- I found no public surplus figures by round in dollars for the post-2020 rookie scale. The PFF piece's per-round numbers are in images or behind the paywall.

## Q3. How teams actually trade picks: exchange rates, future-pick discount, trade-up overpay

### Takeaway
Real trades still follow a Johnson-like steep curve. They imply discounting future picks by about one round, which is roughly 100-175% a year. Trade-ups usually lose value: in non-QB trade-ups in rounds 1-3 from 2013-2022, the trade-down team won 85 and the trade-up team won 49, with 6 ties. Premiums of 50-70% over performance-based value are common in first-round trade-ups.

### Cited Findings
- **Fit to trades.** Massey & Thaler's Weibull fits draft-day trades with R² = 0.999, suggesting "a well understood market price" for picks. — [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)
- **Market unchanged.** The gap between the trade market and expected-value curves "hasn't changed since the publication of Massey and Thaler (2013)", and the Weibull and Johnson curves are near-identical. — [Brill & Wyner](https://www.stat.cmu.edu/cmsac/conference/2024/assets/pdf/Brill24.pdf)
- **Future-pick discount, Massey & Thaler.**
  - The estimated discount rate is 173.8% per year (se .141). By sub-period it is 159% (1988-96) and 173.5% (1997-2004).
  - The market follows a rule of thumb: this year's round n equals next year's round n-1. 18 of 26 one-for-one future-pick trades follow it exactly, and all 8 exceptions are in round 4 or later.
  - On the trade curve, mid-round values relative to pick 1 are .39 (round 1), .12 (round 2) and .05 (round 3).
  - The rate needed to equate mid-round-1 with mid-round-2 is 225%; for round 2 with round 3 it is 140%.
  - — [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)
- **Future-pick discount, modern era.** Duquette & Cebula studied 61 trades from 2011-2022 that mixed current- and future-year picks. They find annualized discount rates averaging more than 100% a year, with the median also over 100% after adjusting for uncertainty. Published in Managerial Finance 51(7), 2025. — [Emerald](https://www.emerald.com/mf/article/51/7/1160/1255041/The-NFL-as-not-for-long-the-NFL-draft-and-teams)
- **Future-pick discount, SIS.** Treating a future pick as one fewer year of production gives a first-rounder about 72% of current value. Tuning the discount so future-pick trades match the excess value seen in current-pick trades implies about one-third of current value. The sample is nine first-round future-pick trades from five drafts. Reliability: low-medium (small n). — [Sports Info Solutions](https://www.sportsinfosolutions.com/?p=7743)
- **Future-pick discount, individual trades (Stuart, 2013).** Atlanta got about 67 cents on the dollar for the future picks in the Julio Jones trade. The Raiders' future second (pick 48) was marked down from 420 to 175 Johnson points, about 42 cents. The Saints got about 47% for their future 1st in the Ingram trade, and the Colts about 70% for a future 5th. Stuart says there is no established discount rate. — [Football Perspective](https://www.footballperspective.com/thoughts-on-discount-rates-when-trading-nfl-draft-picks/)
- **Dissent on discounting.** OTC's Fitzgerald finds round-level value variance across classes too small to justify a full-round drop. He suggests at most moving a future first from pick 16 to about pick 23-24, roughly a 20% drop, and says "I can't see the evidence of dropping a pick a full round." Baldwin himself discounts future picks by 10% in his worked example. — [Over The Cap](https://overthecap.com/discounting-of-future-nfl-draft-picks); [Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)
- **Where future picks land (OTC).** Next-year win change by prior-year wins:
  - 0-4.5 wins: +3.4 wins, 83.7% improved
  - 11+ wins: -2.27 wins, 66.3% got worse
  - — [Over The Cap](https://overthecap.com/discounting-of-future-nfl-draft-picks)
- **Trade-up outcomes (ESPN, Walder).** Of 140 non-QB trade-ups in rounds 1-3 from 2013-2022, the trade-down team won 85, the trade-up team won 49, and 6 were ties. "Won" is judged by total AV through 2022.
  - Example premiums on ESPN's AV-based chart: Chiefs 2022 (pick 21) 56%, roughly even on Johnson (816 vs 800). Texans 2023 (pick 3) about 70%, the second-largest first-round non-QB overpay since 2004. Steelers 2019 (pick 10) 64%.
  - The article calls the Johnson chart "wildly overconfident".
  - Reliability: medium-high; one outlet's model.
  - — [ESPN](https://global.espn.com/nfl/draft2024/story/_/id/39964243/nfl-draft-seven-cliches-trading-why-flawed-process)
- **Average trade-up premium (SIS).** The average current-year first-round trade-up moved up 5 slots and paid 24 Total Points of excess expected four-year production, equal to the value of pick 109. — [Sports Info Solutions](https://www.sportsinfosolutions.com/?p=7743)
- **Baldwin examples.** The Jets' trade-up for Vera-Tucker cost 65 surplus points, more than pick 1 itself (63). In the Lions-Vikings trade, the Vikings gained 48 surplus points, equal to pick 73. — [Open Source Football](https://www.opensourcefootball.com/posts/2023-02-23-nfl-draft-value-chart/)
- **Historical case.** The 2004 Giants paid the market price to move from 4 to 1 (Eli Manning), consistent with prior pick-1 trades. — [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)

### Inferences
- AI trade logic for realism: price trades on a Johnson or Weibull curve. Discount next-year picks by about one round, roughly 0.4-0.6x for a first and less steeply in late rounds, consistent with 100-175% a year. Pay about a 10-20% premium on top of chart value when trading up for a targeted player.
- Brill & Wyner offer a defensible in-game rationale for the steep market: AI general managers that value eliteness (the probability of a star) rather than expected value. Weighting that toward QB-needy teams would let the steepness vary by context.

### Gaps
- I found no public study quantifying how much modern (post-2020) trade prices have drifted from the Johnson chart. PFF's Spielberger piece ("Have NFL teams changed the way they value draft picks in trades") is paywalled.

## Q4. Predictability of outcomes by slot, and whether drafting skill persists

### Takeaway
Outcomes are very noisy. The higher of two adjacent picks at a position outperforms the lower one only 51-58% of the time. Team and general manager draft performance shows near-zero year-to-year correlation (0.02-0.07), with only a weak signal over multi-year windows (0.12-0.24). Chance simulations can explain the best teams' records.

### Cited Findings
- **Adjacent picks (Massey & Thaler).** Across all rounds, a player starts more games than the next player taken at his position 53% of the time, and makes more Pro Bowls 51% of the time. In round 1 the figures are 58% (starts) and 55% (Pro Bowls). Comparing players four picks apart raises the starts figure to 58% overall and 69% in round 1, but the Pro Bowl figure stays flat. Only the Pro Bowl curve is as steep as rookie compensation. — [NBER WP 11270](https://www.nber.org/system/files/working_papers/w11270/w11270.pdf)
- **Outcome spread by slot (Brill & Wyner).** Both the mean and the standard deviation of second-contract % of cap decline convexly with pick number. Top picks have fat right tails, and late picks collapse into a "bust spike" near zero (they model the probability of an outcome at or below 0.5% of cap with a logistic in pick number). Only 0.57% of 2013-2023 picks reached at least 15% of cap. — [Brill & Wyner](https://www.stat.cmu.edu/cmsac/conference/2024/assets/pdf/Brill24.pdf)
- **Round-1 value varies by class.** It ranged from 2.0% to 6.8% of cap across 2011-2019, a coefficient of variation of about 28%. Rounds 2-7 vary much less (SD 0.2-0.5 percentage points). — [Over The Cap](https://overthecap.com/discounting-of-future-nfl-draft-picks)
- **Finding the best player (Lisk, via Paine).** Top-five picks turn out to be the best career player 10.3% of the time; first-rounders outside the top 10 about 5%. — [Neil Paine](https://neilpaine.substack.com/p/no-team-can-beat-the-draft)
- **Persistence (Paine, AV relative to slot expectation).**
  - Team year-to-year correlation: 0.06 on total value, 0.02 per pick.
  - GM per-pick year-to-year: 0.03.
  - GM three-year block to the next three-year block: 0.24 ("weak at best").
  - Top GMs by this measure (Polian, A.J. Smith) were later fired after poor drafts.
  - — [Neil Paine](https://neilpaine.substack.com/p/no-team-can-beat-the-draft)
- **Persistence (Stuart, drafts since 1970).** The correlation between a team's draft grade one year and the next is 0.07. Cited via a search summary; I didn't open the original. — [Football Perspective](http://www.footballperspective.com/are-certain-teams-better-at-drafting-than-others/)
- **Persistence (Football Outsiders, 2010-2019).** A team's one-season result correlates with its average over the other nine seasons at 0.122. Cited via a search summary; the page returned 404 on fetch. — [Football Outsiders](https://www.footballoutsiders.com/stat-analysis/2020/nfl-drafting-efficiency-2010-2019)
- **Chance simulation (PFF, Eric Eager / Riske line).** The metric is PFF WAR over four years, as a percentile within the outcome distribution for the pick's position and slot.
  - The best team over 2017-2020 (Colts, 64th percentile) would be matched by pure chance about 25% of the time.
  - The best team over 2006-2020 (Saints, 56th percentile across 15 drafts) about 52% of the time.
  - The author concludes the rankings "can be explained entirely by chance". He estimates about 10 more years at that pace are needed for 90% confidence that the Saints' GM is above average.
  - — [PFF](https://www.pff.com/news/nfl-historical-draft-success-for-all-32-nfl-teams)
- **Draft value and winning (PFF).** The correlation of draft-class value with team success is highest in years 2-3 (0.31, 0.30) and about 0.07 by year 5. Cited via a search summary. — [PFF Riske](https://www.pff.com/news/draft-riske-how-to-identify-future-success-via-a-good-nfl-draft)

### Inferences
- In-game scouting should be noisy enough that adjacent picks are near coin flips (about 53-58% "better"), while the slot mean and variance still fall steeply. A distribution per slot, with a bust spike growing with pick number and a right tail shrinking convexly, matches Brill & Wyner's model.
- AI team drafting "skill" should be small and mostly hidden. Single-year results should look random (r ≈ 0.05), with a modest edge visible only over 3+ year windows (r ≈ 0.1-0.25).

### Gaps
- Massey's "Flipping Coins in the War Room" (MIT SSAC 2011) slides are image-only. I couldn't extract its numbers.
- I found no published per-slot variance table in public form. Brill & Wyner's code and data are on GitHub (snoopryan123/NFL_draft_chart_Ryan) and could reproduce one.
