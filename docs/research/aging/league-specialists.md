# League-wide aging + specialist aging: research notes (Nov 2026)

Confidence tags: [S] = sourced number, [D] = derived by me from sourced numbers, [E] = estimate/judgement (no direct source found).

## 1. Specialists (K, P, LS)

Kickers
- [S] No peer-reviewed kicker age curve exists. Best study: 369 kickers 1960-2018 (Pads of the Hands). After controlling for career length, kickers with 4-10 seasons begin declining around their 7th season, 11-16-season kickers peak around season 7 and slide slightly from ~season 12, and 16+-season "super agers" plateau around season 12. Normalised: decline starts ~75% of the way through a career. The author recommends modelling by seasons-in-league rather than age.
- [S] Kickers with 3 or fewer seasons have markedly lower career FG% — the early-career washout is an accuracy filter, not aging.
- [S] Fantasy Index (2017): pooled Vinatieri/Bryant/Dawson made 75% (63/84) of 50+ yd tries at ages 36-41, vs 32% (11/34) at 30-35 and ~68% at 23-29. Small sample, and confounded by era (league-wide long FG% rose a lot over that period), but no sign of leg-strength collapse before ~41.
- [D] Kickers aged 40+ (Fantasy Index 2025, 7 kickers, 18 seasons): FG% by age is 86% (40), 90% (41), 84% (42), 89% (43), 80% (44), 85% (45-46), then 68% at 47 (Vinatieri's last season). Pooled ~84-85%, close to the league average of that era. That makes a real cliff at around 45-47 for the very best.
- [S] Single case (Vinatieri): flat from 24 to 46, then a sharp drop at 47.
- [S] Oldest active (2025 season): Nick Folk and Matt Prater, both 41 (they turn 42 during the 2026 season). Aaron Rodgers (QB, 42) was the oldest player overall. History: Morten Andersen kicked to 47, George Blanda to 48.
- [S] Career length: kickers have the longest average career of any position, at 4.4 years (RunRepeat, 2019 data). Another tally gives K/P 4.87. Records: K 25 seasons, P 21 seasons.

Punters
- [S] No age-curve study found. Average punter age is about 28.5 (Joker Mag 2024, unverified). Jeff Feagles holds the record at 21 seasons. Thomas Morstead was active at about 36-38.
- [E] Treat punter leg strength like kicker leg strength. Punter hang-time and net average depend more on raw leg power than FG accuracy does, so the physical decline matters slightly more.

Long snappers
- [S] Long snappers are the oldest position group, averaging about 31 years (nearly 3 years older than the next-oldest group), with a typical career of about 7.5 seasons (NBC News, Sept 2025, unsourced internally).
- [S] Examples: Morgan Cox was 39 in his 16th season (2025). Josh Harris was 36 in his 14th season. J.J. Jansen holds the long-snapper record at 282+ games (17 seasons, through about age 39).
- [E] Long snappers are cut for a bad snap or for cost, rarely for athletic decline, so their careers end through replacement by a cheaper player more than through rating decay.

Survivorship caveat: every specialist "improves into the late 30s" curve is built from the few who survived. Weak kickers wash out in years 1-3, which inflates the apparent improvement with age. The true within-player curve is probably flat from ~27 to ~38, with slow leg decay, not a rise.

### Recommended specialist [peak, peakEnd]
Current settings: physical 27/33, technical 29/36, mental 31/38.

| Area | K | P | LS | Rationale |
|---|---|---|---|---|
| Physical (leg power / snap velocity) | 26 / 34 | 26 / 33 | 26 / 33 | No evidence of meaningful leg-strength loss before the mid-30s. The decline after peakEnd should be gentle (about 1%/yr, consistent with masters-sprinter power loss) so a top K is still viable at 40-42. |
| Technical (accuracy, placement, snap accuracy) | 28 / 38 | 28 / 37 | 28 / 38 | The accuracy plateau lasts about 10+ seasons. The 40+ cohort still hits ~85%. |
| Mental (composure, consistency) | 30 / 40 | 30 / 39 | 30 / 40 | Data show only small rises with experience, so treat mental as slow-growing and very late-fading. |

These shift peakEnd about 1-2 years later than now and peak about 1 year earlier. The tail behaviour matters more than the numbers: after peakEnd, physical decline should be about 1-2 rating points per year (not a cliff), so that roughly 1-3 specialists league-wide are active at age 40+. Survival to 45+ should be very rare (about 1 per decade).

## 2. League-wide age

- [S] NFL Week 1 2026 (NFL.com Kickoff Weekend rosters): league average age 26.43, team range 25.09 (MIA) to 27.49 (SF). Players 30+: 9.00 per team on average (range 2-14). Rookies and first-year players: 9.06 per team. Average experience: 4.47 years.
- [D] 2025 after 53-man cutdowns (PhillyVoice): the mean of the 32 team means is about 26.24, with a range of 25.23 (GB) to 28.09 (WAS). Players 29+: 375 league-wide, about 11.7 per team, or about 22%.
- [S] Stathead, Oct 2024: all-player average age 26.6. Only 6 RBs were 30+ (under 5% of RBs), and 31 of 366 DBs (8.5%) were 30+.
- [S] Snap-weighted league age (Football Outsiders, via The Ringer 2016): 27.2 in 2006 and 26.6 in 2015, the lowest on record. The number of players aged 31+ fell by about 20% over that decade. In 2015, 25 players aged 21 or younger appeared in a game.
- [D] Share 30+ is about 9.0/53, or 17% (16-18% if practice-squad and IR players are excluded or included). The 2025 share 29+ is about 22%.
- [E] Share 33+ has no direct source. My estimate is about 4-6% (2-3 per team), made up mostly of QBs, K/P/LS, a few OL and edge rushers. Share 35+ is about 1.5-2.5%.
- [S] Trend: the 30+ share of production has collapsed since around 2011. Footballguys shows 30+ players' share of 1,000-yd receivers falling from about 33% (1993-2010) to 7.7% (2017-22). For 120-tackle seasons it fell from 27.5% (2005-10) to 9.7%, and 30+ RB touch share fell from 19.6% (2003) to 8.7% (2022). Pass-rushers (10+ sack seasons by 30+ players: 21-28%) and OL decline less. The usual explanation is the 2011 CBA rookie wage scale.
- Position ages: no reliable recent table. Sourced fragments: LS about 31 (oldest group), punters about 28.5, RB youngest at about 25.5. QBs have the widest age spread. PFF: QBs are 3.8% of 200-snap players overall but 34% at age 36+ and 55% at 38+.
- Distribution shape [E]: right-skewed. The mode is at 24-25 (roster-filling rookies and second-year players at 22-24), the median is about 26, the thin tail runs past 30, and the long tail at 35+ is QBs and specialists. The mean sits about 0.3-0.5 above the median.

=> The soak's 28.2 mean age is about 1.7 years too old. Real 53-man rosters average 26.2-26.6. Starter-only or snap-weighted figures are about 26.6-27.5 [E].

## 3. Career length and retirement age

| Measure | Value | Population | Source |
|---|---|---|---|
| NFLPA "average career" | 3.3 yrs | Everyone who signed, including those who never played; 1987-96 | NFLPA via Constangy |
| Sharp Football (2011) | 5.0 yrs mean | Players drafted 2002-07 | via Constangy |
| NFL (2011) | 6.0 yrs | Players on an opening-day roster as rookies, 1993-2002 | NFL via Constangy |
| 3+ seasons with 3+ games | 7.1 yrs | Players who survived the early cuts | RunRepeat |
| 1st-round picks | 9.3 yrs | | RunRepeat |
| Pro Bowlers | 11.7 yrs | | RunRepeat |
| Long snappers | about 7.5 yrs | | NBC News |
| Kickers | 4.4 yrs (longest); RB 2.57 (shortest) | All signers | RunRepeat / Statista |
| WSJ 2008-14 | Average fell from 4.99 to 2.66 | PFR-based | via RunRepeat / Ringer |
| Average retirement age | 27.6 | Unclear (RBC Wealth Mgmt) | RunRepeat |

- Medians: no sourced median career length found. [E] Career length is heavily right-skewed. If the mean is 5-6 years for players who reach a regular-season roster, the median is about 3-4 years.
- Second contract [E]: the rookie deal is 4 years (5 for 1st-rounders). Players who sign a second contract (roughly 35-45% of drafted players) typically play 8-10+ seasons, which matches the 7.1-year (3+ seasons) and 9.3-year (1st round) figures. The "3.3 years" figure comes from the bottom half washing out.
- Retirement age by position: no reliable sourced table, only content-farm pages. [E] These are derived from a draft age of about 22 plus position career length and the 30+ shares above:
  RB 26-28 · WR/CB/S 27-29 · LB/TE/DL 28-30 · OL 29-31 · QB 29-32 (backups play long) · K/P 30-34 · LS 31-35.
  League-wide median retirement age is about 27-28 for anyone who played a game, or 30-32 for players who reached a second contract.

## 4. Athletic decline

- [S] Sprint: the peak 100 m age is about 25.3 for men (Agudo-Ortega et al. 2024, n=4,398). Masters data show maximal force, velocity and power falling about 1%/yr, or 5-6% per decade in sprint velocity, mostly through stride length rather than stride frequency. The decline is modest through the 30s and steep after about 65. This is general-population and athlete data; football-specific data are anecdotal.
- [S] Next Gen Stats (2016-) mainly records ball-carrier max speed. No published speed-by-age curve exists. Anecdotes: Tyreek Hill had the league-best speed at 30, and Derrick Henry was still a top-speed ball carrier at 30. 40-yard time is a weak proxy for game speed (Howard 4.59 and Ginn 4.28 have both hit about 22 mph).
- [S] Production curves (4for4 2025): RBs peak at about 26, stay flat to 28, and drop noticeably at 29-31, reaching about 40% of baseline by 33. The main driver is accumulated injury. WRs are prime from 26-28, near baseline through 31, then fall off steeply at 32-33 (about 74% of baseline). TEs are prime at about 26, show no regression until about 31, and reach about 89% at 34 (n=10, survivorship). PFF: linemen decline a bit later than other positions.
- [S] PFF WAR aging: raw curves show a spike after 35, which is survivorship. PFF uses each age's share of total WAR instead. Players still taking 200+ snaps after 30 are mostly very good players.
- [S] Football Perspective-style year-to-year deltas: RBs gain about 10% from 22 to 23 and lose about 15% from 27 to 28.
- [S] Footballguys: aging may look more like "stable, then sudden drop" than a smooth slide. Individual paths are lumpy even when the average curve is smooth.
- [E] Injury effect: the RB decline is driven mainly by accumulated injury, and Madden explicitly regresses ratings after injuries. A sim should model injuries as a permanent physical hit (e.g. -1 to -4 on physical ratings after major injuries), stacked on age decline. That produces the "sudden drop" shape and spreads peak ages.
- Implication: Physical peak at about 25-27 with about 1%/yr loss in raw speed through the early 30s, accelerating after about 30-31 for contact positions. Skill and mental areas peak later, around 27-31. The overall rating should peak at about 26-27 for RB/WR/CB, 27-29 for OL/DL/LB/TE, and 28-32 for QB.

## 5. How other management games handle it

- Football Manager: in a community 10-season study (FM24), outfield players peak at about 24, decline slowly to 31, then fall sharply. Guides say physical attributes peak at 24-28 and decline from about 30, technical attributes hold longer, and mental attributes peak at about 28-32. An FM23 bug report complains that aging is too limited (a 33-year-old lost almost nothing physically) and that squads are too static. A common complaint is that decline after 30 is too rapid for some players and too mild for others. Per-player variation comes from hidden attributes (Natural Fitness, Professionalism, Injury Proneness), which spreads peak ages.
- OOTP: has league-level "Development Target Age" and "Aging Target Age" (younger/normal/older/much older) plus development and aging speed sliders. Moving the target ages shifts when change happens, while the speed sliders control how fast. Community note: slower aging or faster development noticeably raises league talent, which inflates ratings. Players debate realism and often complain of "cliff" declines.
- Madden franchise: regression is driven by age, poor performance and injury, and mostly happens in the offseason. XP and goals can slow it. Complaints (EA forums, Madden 26/27): retirement logic is too aggressive and age-capped (QBs gone by about 35, RBs about 32, WRs about 33, T.J. Watt retiring at 32 while rated 92). Commissioners want override tools.
- Front Office Football and Draft Day Sports Pro Football: no public documentation of their aging models was found. FOFC forum threads ask when players decline, with no clear answer. Not verified.
- GoalLineGM (another football GM game): advertises position-specific aging, with QBs lasting longer and RBs declining faster.
- Common complaints to avoid: (a) everyone peaking at the same age, so individual variation is needed (a hidden per-player peak offset of about ±2 years plus injury hits); (b) cliffs at a fixed age; (c) retirement keyed purely to age rather than rating, contract and market; (d) slow aging causing league rating inflation over 10-20 seasons; (e) static squads.

## Recommended soak sanity ranges (10-20 seasons, 53-man active rosters)

| Metric | Target | Hard fail | Basis |
|---|---|---|---|
| League mean age | 26.2-26.9 | <25.8 or >27.3 | [S] 26.24-26.6 (2024-26) |
| Mean age of starters (snap-weighted) | 26.8-27.6 | >28.3 | [S]/[E] 26.6 snap-weighted (2015); slightly older now |
| Team mean age spread | about 25.0-28.1 | All teams within ±0.5 | [S] |
| Share 30+ | 14-19% (about 7.5-10 per team) | >24% | [S] 9.0/team |
| Share 33+ | 3-6% | >9% | [E] |
| Share 35+ | 1-2.5% | >4% | [E] |
| Oldest active | 40-43 (K/P/LS or QB) | <38 or >46 | [S] |
| Players 40+ | 1-4 league-wide | 0 for 3+ consecutive seasons | [S] |
| Median retirement age, all who played a game | 27-29 | >30.5 | [S]/[E] 27.6 average |
| Median retirement age, second-contract players | 30-32 | | [E] |
| Retirement by group | RB 26-28, WR/DB 27-29, LB/DL/TE 28-30, OL 29-31, QB 29-32, K/P 30-34, LS 31-35 | RB median ≥ OL median | [E] |
| Median career length (played 1+ game) | 3-5 seasons; mean 4.5-6 | Median >6 | [S] 5.0-6.0 mean |
| Mean career for 3+-season survivors | 6.5-8 | | [S] 7.1 |
| Specialist mean career | K/P about 6-9, LS about 7-9 (among those who stick) | | [S] LS 7.5 |
| Position mean ages | RB lowest (about 25-25.8), LS highest (about 30-31.5), K/P about 28-30 | | [S] |
| Median overall peak age | 26-28 (RB/WR/CB 25-27, QB 28-31) | Single peak age for >40% of players | [S]/[E] |

Reading of the first soak: a mean age of 28.2 is too old, and a median retirement age of 30 is about 2 years late for the full population. Either washouts of fringe young players are too rare (the bottom of the roster should churn: about 9 rookies or first-year players per team each year) or veterans keep jobs too long. Check how many 22-24-year-olds are cut and replaced each season before slowing aging further. The 10th-90th percentile range of 25-34 and max of 41 are fine. A median peak of 28 (26-31) is about 1 year late for skill positions and fine for QB/OL.

## Sources
- https://padsofthehands.blogspot.com/2019/09 — 369-kicker FG% study, 1960-2018; decline at about 75% of career, around seasons 7-12.
- https://fantasyindex.com/2017/02/25/factoid/kickers — 50+ yd FG% by age for three long-career kickers.
- https://fantasyindex.com/2025/03/01/around-the-nfl/older-kickers-looking-for-work — FG% for kickers aged 40+ (seven kickers).
- https://fantasyindex.com/2014/02/11/factoid/kickers-and-age — kickers tend to improve with age; young kickers struggle more.
- https://medium.com/@calebsmith_87504/impact-of-age-on-nfl-player-performance-efficiency-stats-part-5-e6d39d4a2109 — Vinatieri case: flat 24-46, drop at 47.
- https://www.nbcnews.com/sports/nfl/nfls-thankless-job-perk-best-job-security-rcna225081 — LS average age 31, career about 7.5 seasons, oldest snappers.
- https://www.panthers.com/news/record-setter-jj-jansen-becomes-the-longest-serving-long-snapper-ever-this-weekend-panthers-history-trey-junkin — Jansen long-snapper record.
- https://www.si.com/nfl/who-are-the-oldest-players-in-the-nfl-right-now — oldest active 2025: Rodgers 42, Folk and Prater 41.
- https://nfl.com/news/a-look-at-2026-nfl-kickoff-weekend-rosters — 2026 Week 1: average age 26.43, 9.0 players 30+ per team.
- https://www.phillyvoice.com/ranking-nfl-teams-age-after-53-man-cutdowns-2025-edition/ — 2025 team mean ages and 29+ counts.
- https://www.sportskeeda.com/nfl/what-average-age-nfl-player-all-need-know — Stathead Oct 2024: average age 26.6, RB and DB 30+ counts (via search summary; page blocked).
- https://www.theringer.com/2016/9/7/16077250/the-nfl-has-an-age-problem-7068825845e4 — snap-weighted age 27.2 (2006) to 26.6 (2015); 31+ players down 20%.
- https://www.footballguys.com/article/2023-dynasty-in-theory-80-careers-are-shorter — collapse in 30+ production share after 2011, by position.
- https://footballguys.com/article/2024-dynasty-in-theory-how-do-players-age — age-curve methods converge; RB year-to-year deltas.
- https://4for4.com/2025/preseason/production-curves-positional-breakouts-prime-years-and-falloffs-age — RB/WR/TE prime and falloff ages.
- https://www.pff.com/news/nfl-investigating-positional-aging-curves-with-pff-war — WAR-share method; QB and survivorship skew at 36+.
- https://www.pff.com/news/nfl-investigating-athleticism-and-its-effect-on-aging-curves — athleticism vs aging setup (results paywalled); linemen decline later.
- https://www.constangy.com/employment-labor-insider/stop-saying-the-average-nfl-career-is-about-three-years — 3.3 vs 5.0 vs 6.0 career-length denominators.
- https://runrepeat.com/nfl-player-career-length — 3.3 average, K 4.4, RB 2.57, first round 9.3, Pro Bowl 11.7, 3+ seasons 7.1, retirement age 27.6.
- https://www.statista.com/statistics/240102/average-career-length-of-nfl-players-by-position/ — career length by position (underlying RunRepeat figures).
- https://www.jhse.es/index.php/jhse/article/download/optimal-age-performance-window-100-metre-sprinters/293/18658 — peak 100 m age about 25.3 for men.
- https://sportsperformancebulletin.com/training/sprint-training-getting-older-staying-fast — masters sprint decline about 1%/yr; stride-length loss.
- https://www.ncaa.com/news/trackfield-outdoor-men/article/2024-12-05/can-fastest-nfl-players-beat-ncaa-track-stars-heres-what-numbers-say — NGS speed context; 40-yard time vs game speed.
- https://sortitoutsi.net/content/67377/when-do-players-peak-in-football-manager-the-advise-from-si-is-a-lie — FM24 peak about 24, sharp drop after 31 (via search summary).
- https://community.sports-interactive.com/bugtracker/previous-versions/football-manager-2023-bugs-tracker/757_medical-and-development-centre-training-and-finances/232-aging-effects-are-too-limited-squads-too-static-r14000 — FM23 "aging too limited" report.
- https://www.footballgpt.co/fm/fm-attributes — FM physical, technical and mental peak windows.
- https://forums.ootpdevelopments.com/showthread.php?p=5101001 — OOTP target-age and aging-speed settings discussion.
- https://help.ea.com/en/articles/madden-nfl/progression-regression-franchise-mode/ — Madden regression drivers: age, performance, injury.
- https://forums.ea.com/discussions/madden-nfl-27-franchise-en/madden-27-franchise-core-nfl-simulation-kills-immersion-again-/13635840 — complaints about early, age-capped retirements.
- https://forums.ea.com/discussions/madden-nfl-26-bug-reports-en/glitchesbugsissues-that-should-be-fixed/12494027 — position age caps (QB 35, RB 32, WR about 33).
- https://www.goallinegm.com/features — position-specific aging in another football GM game.
