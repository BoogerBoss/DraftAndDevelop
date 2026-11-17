# Aging curves: offensive skill positions (QB, RB, FB, WR, TE)

Research notes for the sim's player development targets. Each area has [peak, peakEnd]. "Peak" is when natural growth stops. "PeakEnd" is when decline starts to outweigh practice.

## General caveats (apply to every position)

- **Survivorship bias is the main distortion.** Only good players keep getting snaps. That pushes the late-career ends of naive curves up, and it hides declines because declining players drop out of the sample.
  - PFF's WAR-per-snap curve shows a fake spike after 35 for exactly this reason.
  - Football Perspective's RB study notes the same effect on its 150-carry threshold.
- **The delta method (year-over-year change for the same player) partly corrects for this.** But the players who fell off a cliff and retired still drop out, so true declines are steeper than published ones.
- **Most public curves are fantasy-points based**, which mixes role/usage with ability. Approximate Value (AV) is also usage-driven: a backup with good ratings scores low.
- **There is no clean public curve of physical ability against age** (NGS top speed, separation or YAC) for any position. Evidence on which abilities fade first is mostly mechanism plus anecdote, noted as such below.
- **Career-length averages (RB 2.6 yrs, WR/TE ~2.8, QB ~4.4) cover every player, including washouts.** Players who stuck last far longer, so use the "stuck" figures below for retirement targets.
- **Tracking data from non-NFL elite football (soccer) puts speed peaks at about 25.7, explosiveness at about 26 and endurance at about 24.8** (MDPI study). This is a useful anchor for when general athletic qualities peak in pro athletes.

---

## QB

### Findings
- **Overall peak (older studies): 27–29.**
  - Football Perspective (Chase Stuart, value over replacement, 77 retired QBs who entered 1970+): peak at 29, prime 26–30. At 24 a QB delivers only about 40% of peak value. Elite QBs have flatter curves.
  - Football Perspective Relative ANY/A, delta method: peak at 27. The author flags selection bias.
  - Era-indexed NY/A and ANY/A, from the same site's table:

    | Age | QBs in sample | Index (100 = league average) |
    |---|---|---|
    | 30 | 58 | ~108–109 |
    | 32 | 47 | ~108 |
    | 34 | 36 | ~104 |
    | 36 | 22 | ~104–106 |

    In other words, surviving QBs hold about 95–100% of their age-30 efficiency through 34–36. The decline among survivors is shallow.
- **Modern view: peak 29–33.** The Athletic (2025, games-played by age, 2000–2025) says QBs "often peak between 29 and 33." Brady and Brees produced elite seasons at 40+. In 2018, three QBs aged 37 or older each posted 14+ AV, the first time since 1960 (FiveThirtyEight/Neil Paine, 2019).
- **Decline:**
  - Rotowire delta method (2000–15): completion %, Y/A and yards per completion are flat to 30, then drop. TD rate starts falling at 28. INT rate keeps rising to about 34. Rushing output falls almost from the first season.
  - PFF (2012, top-15 fantasy QBs since 1970): stride at 25, solid from 25 to about 36, with the sharpest drop after the 14th season.
  - PFF on Brady: arm strength (raw aDOT) starts falling at about 35.
- **The cliff at 36+ is bimodal.** Of 29 retired QBs who had a 10+ AV season at 36 or older, 12 (41%) declined gradually and 17 (59%) collapsed or retired (Manning, Young and Gannon went from MVP level to done within one season). At 40–41 only four QBs ever posted 10+ AV (Brady, Favre, Moon, Testaverde). Nobody has posted more than 5 AV at 42+.
- **What declines first and what improves late:**
  - Declines first: rushing and scrambling (from about 26–27; ESPN found QB rushing fantasy output fell 14–26% from 26 to 27), then deep-ball and arm strength (about 35).
  - Improves early: INT rate improves sharply in years 2–3 (The 33rd Team, PFF).
  - SIS: experience matters most on 5-step drops (r = 0.46, EPA), the full-read concepts. Quick game shows little experience effect, which suggests reading the field (mental) keeps developing.
  - Sack avoidance improves with experience in anecdotes (McNair's sack rate turned elite from 29). There is no population study.
- **Longevity and representation:** QBs are 34% of all players with 200+ snaps at age 36+ and 55% at 38+ (PFF), despite being only about 3.8% of players.
- **Typical starter age:** 2023 opening-day starters averaged 27, the second-youngest group since 1956 (CBS Sports). All QBs (starters and backups) averaged 28.4 in 2024 (Stathead via aggregators; unverified).
- **Oldest realistic starters:** Brady at 45 was elite. Brees started at 41, Rodgers at about 41–42 (2024–25), Flacco at about 40 (2025), Favre at 41. Realistic sim ceiling: an elite QB starts to 40–42, a typical good starter retires at about 35–38.
- **Career length for QBs who stuck:** franchise QBs usually play 12–17 seasons, retiring at about 35–38 (from the PFF composite plus the 36+ cohort above). The all-player average is about 4.4 years.

### Recommended [peak, peakEnd]

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 27/32 | **26/30** | Rushing output and mobility fall from 26–27. Arm and throwing power fade at about 35, so if arm strength sits in physical, give it a later decline or move it to technical. |
| Technical | 31/36 | **31/36** (unchanged) | Accuracy, completion % and Y/A are flat to about 30, and survivors hold about 95–100% to 34–36. |
| Mental | 33/38 | **34/39** | Read and progression skill, sack avoidance and INT avoidance keep improving. Mental is what carries 36–40-year-old QBs. |

- **Expected overall peak: 29–32, prime about 27–34.** The designer's target of 30–32 is supported by modern data. Older pre-2000 studies say 27–29, but they predate the modern rules that protect QBs.
- **To move the soak from 29.5 to about 31,** the cleaner lever is to weight QB overall toward technical and mental (physical weight ≤ 20%) rather than pushing peaks later still.
- **Add a late-career cliff risk** (for example a per-season chance from 36 that peakEnd arrives early) so the 41%-gradual / 59%-collapse pattern appears.

### Sources
- https://www.footballperspective.com/quarterback-age-curves/ — VOR-based QB age curve, 77 QBs, peak 29, prime 26–30, era-indexed NY/A and ANY/A by age.
- https://www.footballperspective.com/another-quarterback-aging-curve-post-adjusted-net-yards-per-attempt-edition/ — delta-method Relative ANY/A, peak 27, with selection-bias note.
- https://neilpaine.substack.com/p/tom-brady-and-drew-brees-have-blown — FiveThirtyEight 2019 piece: 36+ QB outcomes (12 of 29 gradual), 40+ and 42+ AV rarity.
- https://www.rotowire.com/football/article.php?id=30084 — delta-method QB curves by stat, 2000–15 (completion %, Y/A after 30, TD rate after 28, INT rate).
- https://www.pff.com/news/age-of-decline-qb — 2012 composite of top-15 QBs since 1970: solid from 25 to about 36, sharp drop after year 14.
- https://pff.com/news/nfl-quarterback-aging-tom-brady-tampa-bay-buccaneers-2021 — aDOT (arm) begins falling at about 35.
- https://pff.com/news/nfl-investigating-positional-aging-curves-with-pff-war — WAR curves, survivorship spike, QB share of 36+ and 38+ snaps.
- https://thedenforum.com/t/theathletic-at-what-age-do-nfl-players-peak-we-look-at-quarterbacks-running-backs-and-every-other-position/48977 — repost of The Athletic 2025: QBs peak 29–33.
- https://global.espn.com/fantasy/football/story/_/id/37933720/2023-fantasy-football-players-peak-decline-quarterback-running-back-wide-receiver — QB rushing decline from 26 to 27.
- https://www.sportsinfosolutions.com/?p=1247 — experience effect is largest on 5-step drops.
- https://www.the33rdteam.com/?p=1935 — INT rate improves sharply in years 2–3.
- https://www.cbssports.com/nfl/news/state-of-the-qb-position-in-2024-five-trends-to-know-including-historic-youth-movement-richer-deals — 2023 opening-day QB starters averaged 27.

---

## RB

### Findings
- **Overall peak: 24–26.**
  - Football Perspective (723 RBs since 1970, delta method on rushing yards, 150+ carries in back-to-back seasons): peak 26, then steady decline.
  - Rotowire (673 RBs, 1961–2010, segmented regression): yards per season highest at about 24, productive until 27, decline accelerates at 30.
  - PFF (120 RBs, 2000–17): value highest in the rookie deal, around year 4.
  - 4for4 (2025): best year about 26, near peak from entry to 28.
  - Bleacher Report (AV, 1978+): max AV at 26.
- **Steepness of decline:**
  - Football Perspective, average rushing-yard change per year:

    | Ages | Change per year |
    |---|---|
    | 26→27 | about −50 yds |
    | 27→30 | −75 to −110 yds |
    | 31 | about −200 yds |
    | 32 | about −240 yds |

  - ESPN (2023), since 2010: PPR points per game fell 16.8% from 26 to 27, 8.4% from 27 to 28, and 15.3% from 28 to 29. Since 2000, the drop from 28 to 29 was 25.2% per game and 37% in total.
  - 4for4: about 40% of baseline by 33.
  - Rough % of peak: about 90% at 28, 75–80% at 30, 55–65% at 32, about 40% at 33–34.
- **What declines first:**
  - Elusiveness and contact balance: yards after contact and forced missed tackles fall with experience (DLF 2014, tight correlation).
  - Top speed and burst: anecdotal NGS evidence, e.g. McCaffrey at 28 topping out at 16–17 mph in 2024.
  - Injury accumulation is the biggest driver of the falloff (4for4).
  - Outliers: Henry ran for 1,900+ yards at 31. Gore started into his mid-30s.
  - No evidence of skills that improve late beyond about 26–27 (pass protection and vision are anecdotal).
- **Career length:** all-player average about 2.6 years. Of RBs who ever had a 100-carry season, only about 25% were still playing at 30 (Rotowire). Starters who stick typically retire at about 29–31.
- **Oldest realistic starters:** about 31–32 is the realistic ceiling for a lead back (Henry). Gore at 37 was a rotational outlier.
- **Typical starter age:** median lead back about 25–26 (estimate, not sourced). Bleacher Report's qualifying-starter count peaks at 27 and falls steeply from 27 to 34. Players aged 28+ took only 13.8% of RB touches in 2022, and 29+ only 8.4% (ESPN).

### Recommended [peak, peakEnd]

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 24/27 | **23/27** | Speed, burst and contact balance are the first to go. The production peak is 24–26, with a steady fade from 27. |
| Technical | 25/29 | **25/29** (keep) | Ball skills, pass protection and route skill keep developing to about 25. |
| Mental | 27/31 | **27/31** (keep) | Vision and protection reads are the only things holding older backs up. |

- **Expected overall peak: 25–26, prime about 23–28.** The soak's 26 is on target.
- **Make the post-peakEnd physical decline steep**, about 8–12% of peak per year from 29, so value is about 40% by 33.

### Sources
- https://www.footballperspective.com/a-closer-look-at-running-back-aging-patterns-part-ii/ — 723 RBs, delta method: peak 26, per-age yard changes, cliff at 31–32.
- https://www.footballperspective.com/a-closer-look-at-running-back-aging-patterns/ — Part I of the same series.
- https://www.rotowire.com/football/article.php?id=20883 — 673 RBs, 1961–2010, piecewise regression: productive to 27, decline accelerates at 30, only 25% reach 30.
- https://global.espn.com/fantasy/football/story/_/id/37933720/2023-fantasy-football-players-peak-decline-quarterback-running-back-wide-receiver — year-over-year % declines from 26 to 29 and touch share for 28+.
- https://4for4.com/2025/preseason/production-curves-positional-breakouts-prime-years-and-falloffs-age — RB best year about 26, prime to 28, about 40% by 33, injuries as the main driver.
- https://www.pff.com/news/fantasy-football-metrics-that-matter-aging-curves-by-position — RB value peaks within the rookie contract.
- https://bleacherreport.com/articles/1686669-when-does-age-catch-up-to-nfl-players — AV by age: RB max AV at 26, starter count peaks at 27.
- https://dynastyleaguefootball.com/2014/09/05/choosing-a-fantasy-running-back-a-contact-sport/ — yards after contact and missed tackles fall with experience.
- https://heavy.com/sports/nfl/san-francisco-49ers/a-step-slower-on-field-analytics-paint-concerning-picture-for-49ers-star-player/ — NGS top-speed anecdote for a 28-year-old RB.

---

## FB

### Findings
- **No published FB aging study exists.** FBs are not covered by any of the fantasy or AV studies, and AV is too usage-driven at about 15–30% of snaps to be useful.
- **Inference:** the FB role is mostly lead blocking plus occasional receiving, so it leans on strength, technique and assignment knowledge rather than top speed. Blockers (OL) decline later than skill players (PFF).
- **Longevity examples (general knowledge, not from a study):** Lorenzo Neal played to 37, Vonta Leach to 33 and Kyle Juszczyk was still a Pro Bowl-level FB at 33–34. FB careers that stick commonly run about 8–12 seasons, ending at about 31–34.
- **Typical starter age:** about 27–29 (estimate). Many FBs are converted RBs or TEs who settle into the role mid-career.

### Recommended [peak, peakEnd]

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 25/29 | **25/29** (keep) | Strength holds longer than speed, and FBs need little top speed. |
| Technical | 27/31 | **28/32** | Lead-block technique behaves like an OL skill and keeps improving to about 28. |
| Mental | 29/33 | **29/33** (keep) | Assignment and blitz pickup. |

- **Expected overall peak: 27–29, with a flat prime to about 31.** This is low confidence: it is an analogy to TE and OL, not FB data.

### Sources
- https://pff.com/news/nfl-investigating-athleticism-and-its-effect-on-aging-curves — notes that linemen and blockers decline a bit later than other positions.
- No FB-specific study was found. The longevity examples above are general knowledge.

---

## WR

### Findings
- **Overall peak: 25–27, prime 25–28.**
  - numberFire: 12 of 28 Pro Bowl WRs peaked at 26–27.
  - Rotowire/Bales: peak about 26, best three-year window 25–27, a semi-steep drop at about 28 and another at 33.
  - 4for4 (2025): peak 26–28. As % of baseline: rookies about 80%, 93% at 23, 91% at 24.
  - PFF (87 WRs, 2000–17): rookies 74% of career baseline, peak in season 5, below baseline from season 8 (about age 29–30).
  - ESPN: the biggest jumps come in year 2 (+43–45%) and year 4→5 (+24.5%).
  - Bleacher Report's AV piece is an outlier, putting peak AV at 32, almost certainly a survivorship artefact among elite long-career WRs.
- **Decline:** the first drop from peak comes at 29. WRs stay at or above baseline through about 31, fall steeply at 32–33, and average about 74% of baseline after that (4for4). Rough % of peak: about 95% at 30, 80–85% at 32, about 70% at 34.
- **What declines first:** separation and top speed. Example: Davante Adams averaged 2.6 yds of NGS separation at 31 against a 3.0 career average. This is anecdotal; there is no population study. Route craft and contested catch skill let technicians (Fitzgerald, Rice) last into their mid or late 30s, typically in a slot or possession role.
- **Late improvement:** the WR learning curve is steep (years 2 and 5 jumps). That is route running and coverage reading developing to about 26–27.
- **Career length:** all-player average about 2.8 years. WRs who stick typically retire at about 31–34.
- **Oldest realistic starters:** Rice started to 40 and Fitzgerald to 37 as outliers. Few WRs aged 32+ have recently produced at WR1 level (Rotoballer: no WR 32 or older has averaged 15+ PPR points per game since 2020).
- **Typical starter age:** about 26–27 (estimate; the prime-age cohort dominates starting lineups).

### Recommended [peak, peakEnd]

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 25/29 | **25/29** (keep) | Speed and separation hold to about 29, then fall. |
| Technical | 27/31 | **27/31** (keep) | Route craft develops to year 5 (about 26–27) and keeps older possession WRs viable. |
| Mental | 29/33 | **28/32** | Small pull-in, so the overall peak lands at 26–27 rather than 28. |

- **Expected overall peak: 26–27, prime 25–29.** The soak's 28 is about one year late.
- **If the overall peak stays at 28, shift the physical peakEnd to 28.** Physical dominates WR overall.

### Sources
- https://4for4.com/2025/preseason/production-curves-positional-breakouts-prime-years-and-falloffs-age — WR % of baseline by age, peak 26–28, steep drop at 32–33.
- https://www.pff.com/news/fantasy-football-metrics-that-matter-aging-curves-by-position — 87 WRs: peak in season 5, below baseline from season 8.
- https://www.pff.com/news/age-of-decline-wr — PFF WR age-of-decline series.
- https://numberfire.com/nfl/news/4628/when-do-elite-wide-receivers-hit-their-primes/amp — 28 Pro Bowl WRs, 12 peaked at 26–27.
- https://www.rotoballer.com/?p=1391491 — WR age cliff, Adams separation anecdote, 32+ production rarity.
- https://global.espn.com/fantasy/football/story/_/id/37933720/2023-fantasy-football-players-peak-decline-quarterback-running-back-wide-receiver — WR jumps in years 2 and 5.
- https://bleacherreport.com/articles/1686669-when-does-age-catch-up-to-nfl-players — AV peak at 32 (survivorship-biased outlier).

---

## TE

### Findings
- **Overall peak: about 26–28, with a long, flat prime.**
  - 4for4: peak about 26, near peak through 32, regression from 31, about 89% of baseline at 34. Only 10 TEs reached 34.
  - Footballguys: peak 27.45 (TE seasons over 170 PPR points).
  - FantasyPros: peak share of top-3 finishes at 30 (small sample).
  - PFF: TEs are slow developers. Rookies reach only 33% of career baseline, jumping to 94% in year 2 (sample of 10). Very few top-12 seasons come before 24.
  - ESPN: year 1→2 up 98.5%, then no significant decline until about 30.
  - Bleacher Report (AV): qualifier count peaks at 26, and average AV falls from year 7 to year 10.
- **Decline:** most sources show a drop from about 31. Fantasy analysts suggest about 31 for ordinary TEs and 33–34 for elite ones. Witten declined steadily from 31 to 38. Gonzalez was the outlier who improved late. Rough % of peak: about 95–100% at 30, about 90% at 32, 80–90% at 34 for survivors.
- **What declines first:** speed and YAC (physical) first. Blocking technique and route and zone savvy last. The steep learning curve (33%→94%) suggests technical and mental skill drive the early rise.
- **Career length:** all-player average about 2.85 years. TEs who stick typically retire at about 32–35.
- **Oldest realistic starters:** Gonzalez (37) and Witten (38) as outliers. Kelce and Kittle were still top-tier into their early to mid 30s.
- **Typical starter age:** about 27–28 (estimate). Starters skew older than WR because of the slow development.

### Recommended [peak, peakEnd]

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 25/29 | **25/29** (keep) | Athletic decline from about 29–30. |
| Technical | 28/32 | **28/32** (keep) | Blocking and route craft hold the prime flat into the early 30s. |
| Mental | 30/34 | **30/34** (keep) | Matches the "regress from 31, decent to 34" pattern. |

- **Expected overall peak: 27–29, prime 25–31, gentle decline to about 34.** The soak's 28 is on target.
- **Make the early climb steep:** rookie TEs should start at a lower share of potential than WRs, about 70% of their eventual peak overall against about 80% for WRs.

### Sources
- https://4for4.com/2025/preseason/production-curves-positional-breakouts-prime-years-and-falloffs-age — TE peak about 26, regression from 31, 89% at 34, small sample.
- https://www.footballguys.com/article/2025-when-to-expect-an-elite-tight-end-to-decline-fantasy-football — TE peak 27.45.
- https://fantasypros.com/2018/07/fantasy-football-at-what-age-does-a-tight-end-decline-2018 — top-3 finishes peak at 30.
- https://www.pff.com/news/fantasy-football-dynasty-age-tendencies-of-the-top-tight-ends — slow developers, few top-12 seasons before 24, no cliff for productive TEs.
- https://football.razzball.com/tight-end-age-analysis/ — Gonzalez late improvement, Witten steady decline from 31 to 38.
- https://global.espn.com/fantasy/football/story/_/id/37933720/2023-fantasy-football-players-peak-decline-quarterback-running-back-wide-receiver — TE year 1→2 +98.5%, flat until about 30.

---

## Cross-position sources
- https://www.mdpi.com/2411-5142/10/4/385 — elite (soccer) footballers: speed peak about 25.7, explosiveness about 26, endurance about 24.8.
- https://www.statista.com/statistics/240102/average-career-length-of-nfl-players-by-position/ — average career length by position, all players.
- https://runrepeat.com/nfl-player-career-length — career-length compilation (QB about 4.4, RB about 2.6).
- https://ar5iv.arxiv.org/html/2110.14017 — Schuckers, Lopez and Macdonald: imputation methods to correct survivorship bias in aging curves (method reference).

## Summary table

| Pos | Physical | Technical | Mental | Expected overall peak | Data confidence |
|---|---|---|---|---|---|
| QB | 26/30 | 31/36 | 34/39 | 29–32 (prime 27–34) | Medium-high |
| RB | 23/27 | 25/29 | 27/31 | 25–26 (prime 23–28) | High |
| FB | 25/29 | 28/32 | 29/33 | 27–29 | Low (analogy) |
| WR | 25/29 | 27/31 | 28/32 | 26–27 (prime 25–29) | Medium-high |
| TE | 25/29 | 28/32 | 30/34 | 27–29 (prime 25–31) | Medium (small samples) |

Note: the median starter ages marked "estimate" and the oldest-player and longevity examples come from general knowledge, not a sourced dataset.
