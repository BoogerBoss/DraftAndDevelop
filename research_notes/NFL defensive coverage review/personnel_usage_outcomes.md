# NFL Personnel Groupings, Coverage Usage, and Outcome Rates (2019-2025)

Research scope note: Several primary data sources (PFF, Sharp Football Analysis, FTN, Pro-Football-Reference season tables, NFL.com NGS articles on two-high) returned HTTP 403/404/500 or were paywalled for automated fetching. Where a number comes only from a search-engine snippet of a page (not a full fetch), it is flagged "(snippet)". The most solid data block here is the TruMedia coverage-by-season table (usage and EPA/dropback, 2019-2024) quoted by CBS Sports.

## 1. Defensive personnel: base vs nickel vs dime usage

### Takeaway
Nickel (5 DB) is the NFL's default defense, roughly 59-67% of snaps in 2023-2025; base (4 DB, 4-3 or 3-4) is about 21-30%, and dime (6 DB) about 9-10%. Base usage rose in 2025 as offenses used more 12/13 personnel.

### Cited Findings
- PFF league averages, defensive packages (snippet): **2023: Base 21.22%, Nickel 67.16%, Dime 9.87%. 2024: Base 23.29%, Nickel 65.21%, Dime 9.88%. 2025: Base 29.64%, Nickel 59.04%, Dime 9.36%.** Paywalled article; numbers come from the publicly indexed table — [PFF: tracking base, nickel and dime trends](https://www.pff.com/news/fantasy-football-tracking-base-nickel-and-dime-trends-to-exploit-2026-fantasy-matchups/)
- Nickel "has been the primary defense in the NFL for over a decade, used in about 67% of plays" in 2024. Detroit played the most base snaps in 2024 (44%), and the LA Rams were second (36%) (snippet) — [MatchQuarters (Cody Alexander), Lions 2024 defense](https://www.matchquarters.com/p/tdetroit-lions-2024-defense-scheme-hybrid-players-glenn-sheppard)
- Several other sites give 2024 nickel at about 62-68%. Many are low-quality or AI-generated and inconsistent (one claimed 28% nickel). Disregard those — search results, e.g. [bottegadelsarto.com aggregator pages](https://www.shop.bottegadelsarto.com/feed/nickel-defense-explained-how-it-changes-the-field-every-snap-645676)

### Inferences
- Suggested sim prior for 2024: nickel 65%, base 23%, dime 10%, other (quarter, goal line, big nickel) about 2%. For a 2025-like environment: nickel 59%, base 30%, dime 9%.
- Base share tracks offensive heaviness. 2025's base increase (about +6 points) coincides with the rise in 12/13 personnel noted below. Team spread is large: Detroit was about 44% base in 2024 against a league average of about 23%.
- Big nickel (3 S + 2 CB) is usually counted inside "nickel" by PFF-style tallies. I found no separate league rate.

### Gaps
- 4-3 vs 3-4 front split: no reliable league-wide public number found. Most teams now list "multiple"/odd-even hybrid fronts.
- No public cross-tab of defensive personnel by offensive personnel (e.g. % nickel vs 11). The PFF article likely has it, but it is paywalled.
- Quarter (7 DB) and goal-line package rates were not found.

## 2. Offensive personnel usage

### Takeaway
11 personnel (1 RB, 1 TE, 3 WR) is still the majority grouping at about 58-62%, but heavier sets (12, 13) have grown steadily since 2023. 2+ TE usage was about 30% in 2024.

### Cited Findings
- 2024 preseason/first-half sample: 11 personnel **62% (down from 66% in 2023)**, 12 personnel **29% (up from 23%)**. Two-or-more-TE league average **30% in 2024, up from 26% in 2023** (snippet) — [Sharp Football Analysis, NFL personnel groupings 2024](https://www.sharpfootballanalysis.com/analysis/nfl-preseason-personnel-grouping/amp/)
- PFF offensive packages page (season not labelled, likely most recent): **11 = 58.11%, 12 = 24.26%, 21 = 6.85%** (snippet) — [PFF Offensive Packages](https://pff.com/offensive-packages)
- Sumer Sports personnel tool shows a 2024 league-average 11 usage of about 60.7% (Vikings 56.55%). Column labels were ambiguous (snippet) — [SumerSports personnel tendency](https://sumersports.com/teams/offensive/personnel-tendency/?teams=MIN)
- 2024 Seahawks ran 11 personnel on 77.4% of plays, 3rd-highest in the league (snippet) — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/analysis/nfl-preseason-personnel-grouping/amp/)
- Heavy personnel was a theme of the 2025 season (Super Bowl LX, Patriots vs Seahawks) — [NFL.com trend watch: heavy personnel](https://amp.nfl.com/news/nfl-trend-watch-heavy-personnel-could-shape-super-bowl-lx-showdown-between-patriots-and-seahawks); PFF: "heavier groupings are shrinking the fantasy flex pool" — [PFF](https://www.pff.com/news/fantasy-football-nfl-personnel-trends-how-heavier-groupings-are-shrinking-the-fantasy-flex-pool) (both paywall-limited; numbers not retrieved)
- Three-or-more-WR sets fell to their lowest share since 2019, and man coverage rose for the first time in Sharp's charted sample (snippet; season appears to be 2024-25) — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/?p=106745)

### Inferences
- Suggested sim prior (2024-ish): 11 ≈ 60%, 12 ≈ 22-25%, 21 ≈ 6-7%, 13 ≈ 3-5%, 22 ≈ 1-2%, 10/other ≈ 1-3%, with the remainder in goal-line and jumbo sets. Only the 11/12/21 values are sourced; 13, 22 and 10 are filled to sum to 100 and are not sourced.
- Defensive matching rule of thumb (consistent with the base/nickel numbers): 11 → nickel (most teams), 12 → split base/nickel depending on team philosophy (Detroit and the Rams go base more), 21/22/13 → base, 10/empty → nickel or dime. Model this as a team-specific "base vs 12" tendency parameter.

### Gaps
- A verified full-season 2024 or 2025 table for every grouping (13, 22, 10) was not retrieved. Sharp's frequency pages were blocked (403).
- Pass rate by personnel grouping was not retrieved.

## 3. Coverage usage rates (by season, shell, man/zone, team)

### Takeaway
Cover 3 is the most common coverage (about 33-36% of dropbacks, 2021-2024). Cover 1 fell from about 30% (2019) to about 19-21% (2023-24). Quarters (Cover 4) rose steadily from 10% to 15%. Cover 0 is a rare call at about 4%. The "two-high" share is reported very differently by different vendors, so define it explicitly in the sim.

### Cited Findings
- **TruMedia coverage usage, % of dropbacks** — [CBS Sports, Sept 2024; 2024 row = Weeks 1-2 only](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed)

| Season | C0 | C1 | C2 | C3 | C4 | C6 | "Two-high" (C2+C4+C6 approx.) |
|---|---|---|---|---|---|---|---|
| 2019 | 3.3 | 29.7 | 10.4 | 31.6 | 10.1 | 6.3 | 26.8 |
| 2020 | 3.9 | 25.4 | 10.6 | 32.8 | 11.6 | 7.0 | 29.2 |
| 2021 | 4.1 | 22.5 | 11.4 | 34.2 | 11.5 | 8.2 | 31.1 |
| 2022 | 3.5 | 19.8 | 11.4 | 36.5 | 12.8 | 8.3 | 32.5 |
| 2023 | 4.1 | 19.0 | 10.5 | 35.6 | 14.2 | 9.5 | 34.2 |
| 2024* | 3.9 | 20.9 | 10.7 | 33.7 | 15.4 | 8.5 | 34.6 |

  (The remaining roughly 7-10% is presumably 2-Man, prevent, combination or "other" coverages not in the table.)
- Early 2024: about 53% of plays came with a single-high safety; Cover 3 was 33.8% (TruMedia) — [the33rdteam](https://the33rdteam.com/?p=74981) (snippet); [CBS Sports](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed)
- MatchQuarters 2024 (through Week 3): **C3 32.9%, C1 21.3%, Quarters 15.9%, C2 10.7%, C6 8.4%, C0 4.3%**. Pre-snap disguise rate was about 30% in 2024, up nearly 5 points from 2023 — [theScore](https://www.thescore.com/nfl/news/3084522)
- **Conflict on "two-high" share:**
  - theScore, citing TruMedia, gives two-high at 20% (2020), 22.6% (2023 peak) and 21.6% (2024 through Week 3) — [theScore](https://www.thescore.com/nfl/news/3084522)
  - Next Gen Stats is cited as **44% of pass attempts with a two-high look in 2019 vs 63% in 2024** (snippet) — [NFL.com, the coverage that turned the Seahawks into Super Bowl winners](https://amp.nfl.com/news/the-coverage-that-turned-the-seahawks-into-super-bowl-winners-and-is-taking-the-nfl-by-storm) (fetch failed, HTTP 500)
  - These differ because NGS counts the pre-snap shell (MOFO look), while TruMedia/MatchQuarters count the post-snap coverage played. Teams show two-high and rotate to single-high (disguise rate about 30%).
- Man coverage rose in 2024 for the first time in Sharp's charted sample (no exact % retrieved) — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/?p=106745)
- Team man/zone spread, PFF season-to-date in Week 15 of 2024: e.g. one team 83.0% zone / 15.4% man, another 77.1% zone / 21.2% man (snippet) — [PFF Week 15 IDP report](https://www.pff.com/news/fantasy-football-nfl-week-15-fantasy-idp-report)
- Fangio-tree example: Jonathan Gannon's 2023 Cardinals "prioritized zone over everything else" and had a 16.5% third-down blitz rate, the lowest in that sample — [Acme Packing Company](https://www.acmepackingcompany.com/green-bay-packers-analysis/84780/jonathan-gannons-2023-cardinals-defense-prioritized-zone-over-everything-else)

### Inferences
- Implied man rate ≈ C0 + C1 + 2-Man ≈ 25-30% of dropbacks (2022-2024), and zone ≈ 70-75%. This is consistent with PFF team splits of about 15-21% man for zone-heavy teams, and more for man-heavy teams. A sim default of **man 27% / zone 73%** is reasonable.
- Suggested 2024 post-snap coverage distribution for the sim: C3 33%, C1 21%, C4 15%, C2 11%, C6 8.5%, C0 4%, 2-Man/other 7.5%. Pre-snap shell: about 55-60% two-high shown, with about 30% of snaps disguised (rotating shells).
- Team archetypes: Fangio/Vance Joseph/Gannon/Staley "quarters" teams should push C4+C6 to about 30-40% and man to about 15%. Single-high man teams (e.g. Brian Flores-style blitz teams) should push C1+C0 to 35%+.

### Gaps
- Full-season 2024 and 2025 coverage tables were not retrieved (the 2024 row above is Weeks 1-2).
- Coverage splits by down and distance, red zone and two-minute were not found publicly. The Sharp/PFF situational splits are paywalled.
- No exact league man% from NGS or PFF was retrieved.

## 4. Outcomes by coverage and league passing baselines

### Takeaway
Coverage-level EPA/dropback differences are small (mostly within about ±0.08) and unstable year to year. The coverage call matters far less than pressure and QB quality, so sim outcome differences between coverages should be modest. Two-high suppresses depth: aDOT 6.6 and 9% of throws at 20+ air yards (2024), versus about 7.8 and 11.6% in 2020.

### Cited Findings
- **TruMedia EPA per dropback by coverage** — [CBS Sports](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed)

| Season | C0 | C1 | C2 | C3 | C4 | C6 | Two-high |
|---|---|---|---|---|---|---|---|
| 2019 | -0.01 | 0.04 | 0.03 | 0.07 | 0.05 | 0.06 | 0.04 |
| 2020 | 0.02 | 0.02 | 0.08 | 0.02 | 0.01 | 0.03 | 0.04 |
| 2021 | 0.11 | 0.03 | 0.02 | 0.02 | 0.05 | 0.01 | 0.03 |
| 2022 | -0.14 | 0.04 | -0.05 | 0.01 | -0.01 | 0.07 | 0.00 |
| 2023 | -0.01 | 0.03 | -0.03 | -0.02 | 0.00 | 0.01 | -0.01 |
| 2024* | 0.03 | -0.03 | 0.06 | -0.03 | -0.08 | 0.06 | 0.00 |

- Against two-high coverage — [CBS Sports](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed):
  - aDOT 7.8 yd (2020) vs 6.6 yd (2024)
  - Average throw 1.9 yd short of the sticks (2020) vs 3.2 yd short (2024)
  - Share of passes at 20+ air yards: 11.6% (2020) vs 9.0% (2024)
  - 15+ air-yard passes vs two-high (early 2024): 50% success rate, 13.3 Y/A, +0.65 EPA/dropback, 35.3% explosive rate, 8.1% TD, 5.1% INT, 19.9% off-target, 2.9% drop
- League passing averages, 2024 (Pro-Football-Reference season-by-season table, snippet; full page blocked by 403): **Cmp% 65.3, Y/A 7.1, Sack% 6.9, INT% 2.2**. Per team-game: 21.4 completions / 32.7 attempts, 217.6 net pass yards, 1.5 pass TD, 0.7 INT — [Pro-Football-Reference](https://www.pro-football-reference.com/years/NFL/passing.htm)
  - Note: a search summary that derived a "12% sack rate" from per-game figures is wrong; use PFR's 6.9%.
- Tight window (≤1 yd separation at catch/incompletion, NGS definition): league-average tight-window target rate **about 14.7%** (season not clearly stated, likely 2024) — [RotoBaller NGS review](https://www.rotoballer.com/next-gen-stats-review-wr-te-fantasy-football-outlooks-2025/1582073?amp=1)
- Pressure (NGS, 2023 season) — [NFL.com NGS: how defensive pressure defined 2023](https://www.nfl.com/news/next-gen-stats-how-defensive-pressure-defined-the-2023-nfl-season):
  - Chiefs: 36.7% pressure rate (12th in the league), quick pressure (<2.5 s) 15.2%, average time to pressure 2.78 s (26th), unblocked pressure rate 11.3% (league-best)
  - 49ers: 38.5% pressure rate (10th), blitz rate only 21.7% (30th), 55.1% pressure rate when blitzing (2nd)
  - Buccaneers: sent 6+ rushers 12.4% of the time (3rd)
  - Chiefs blitzed 52.4% in Super Bowl LVIII
  - Implication: the league-average pressure rate is in the mid-30s%, and a 21.7% blitz rate ranks near the bottom.
- League blitz rate: about 27.2% of all downs and **31.9% of pass plays** (season unclear, likely 2023) — [MatchQuarters, Vikings Flores 6-1 scheme](https://www.matchquarters.com/p/brian-flores-vikings-defensive-scheme-breakdown-6-1-defense-red-zone). Team blitz rates in 2024 ranged from about 22% to 40%+ — [PFF Week 17 IDP report](https://www.pff.com/news/fantasy-football-nfl-week-17-fantasy-idp-utilization-report)
- In 2024 (Weeks 1-11), the league as a whole performed worse against man than against zone (FTN; exact numbers blocked) — [FTN Fantasy](https://ftnfantasy.com/?p=136789)

### Inferences
- Sim baseline (2024): Cmp% 65%, Y/A 7.1, sack% about 7%, INT% about 2.2%, TD% about 4.5% (1.5 TD / 32.7 att ≈ 4.6%, derived). Pressure rate about 35%, blitz rate about 28-32% of dropbacks, tight-window targets about 15%.
- Use coverage-specific modifiers only around ±0.05 EPA/dropback. Main structural effects to encode:
  - Two-high: lowers aDOT (about -1 yd) and the deep-throw share (about -2.5 points), and raises the check-down share.
  - Single-high, Cover 1/0: man coverage gives fewer completions but more explosive plays if beaten. Cover 0 is high-variance, with EPA swinging from -0.14 to +0.11 by season.
- Deep-ball outcome rates (15+ air yards, about 50% success, 5% INT, 8% TD) can parameterize the vertical-throw model.

### Gaps
- League average time to throw (generally about 2.7-2.8 s in NGS, from background knowledge only, not sourced here), average separation, CPOE baselines, drop rate, YAC/completion, air yards/attempt, and Cmp% by depth band (e.g. 20+ air yards) were not retrieved with citations.
- Completion % and YPA by individual coverage were not retrieved. TruMedia gives EPA only.
- League-wide sack and pressure rate vs man vs zone was not found.

## 5. Situational tendencies (3rd down, red zone, two-minute)

### Takeaway
Public data is thin. The documented points are: blitzing is concentrated on third down for most teams; zone-first teams blitz far less on third down (about 16.5% for the 2023 Cardinals); and blitz efficiency varies hugely by team.

### Cited Findings
- 49ers (2023): blitzed on 29% of third downs (19th in the league, so the league median third-down blitz rate is about 29-30%), with a league-best 64.8% pressure rate on those blitzes — [NFL.com NGS](https://www.nfl.com/news/next-gen-stats-how-defensive-pressure-defined-the-2023-nfl-season)
- Cardinals (2023, Gannon): 16.5% third-down blitz rate, lowest in the sample — [Acme Packing Company](https://www.acmepackingcompany.com/green-bay-packers-analysis/84780/jonathan-gannons-2023-cardinals-defense-prioritized-zone-over-everything-else)
- Early-down run blitz rates were about 25% in 2023 (excluding Minnesota) — [MatchQuarters, early-down run pressures](https://www.matchquarters.com/p/early-down-run-pressures-simulated-blitz-thresholds-saints-buccaneers-patriots)
- Brian Flores' Vikings use a "6-1" red-zone/pressure structure. The article covers red-zone scheme but no league number was retrieved — [MatchQuarters](https://www.matchquarters.com/p/brian-flores-vikings-defensive-scheme-breakdown-6-1-defense-red-zone)

### Inferences
- Sim rules consistent with the above (direction sourced loosely, magnitudes are estimates):
  - 3rd-and-long (7+): raise dime usage, raise two-high/quarters/Cover 2 and drop-8 or simulated pressure, keep the blitz rate near or below average, and play sticks-aware zone (throws short of the sticks are fine for the defense).
  - 3rd-and-short (1-3): raise single-high man (C1/C0) and the blitz rate (30-40%), and use base/heavy personnel against heavy sets.
  - Red zone: compressed field. Raise man and Cover 0 usage and lower deep-safety value; use team-specific schemes such as the Flores 6-1.
  - Two-minute (leading late): raise prevent/two-high deep zone and dime/quarter and lower the blitz rate. Trailing teams blitz more.
- Use team archetype parameters (blitz rate 16-40%, man rate 15-40%) rather than one league profile.

### Gaps
- No public league-wide numbers were found for coverage % by down and distance, red-zone coverage mix, Cover 0 rate in the red zone, or two-minute coverage tendencies. These live in PFF Premium, SIS DataHub and Sharp Football Stats (paywalled or blocked by 403 here).
