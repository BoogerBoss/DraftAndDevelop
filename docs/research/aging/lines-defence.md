# NFL aging curves: OL, interior DL, Edge, LB, CB, S

Research notes for the player-development model (physical / technical / mental, each with [peak, peakEnd]).
Compiled 2026-11-17.

## How good is the evidence?

Public, quantitative, position-split aging curves for non-skill positions are rare.
- **PFF's WAR aging study** (Timo Riske) is the best-designed one: share of WAR by age per position, weighted by snaps. It is paywalled; only its method and survivorship warnings are public.
- **Best open numbers:**
  - Football Perspective's tackle AV study (78 tackles).
  - Football Perspective's AV-weighted median age by unit, 1970-2016.
  - Mile High Huddle (SI) "Performance Value" curves for DB, DL and LB.
  - Bleacher Report's AV-by-experience study.
  - Footballguys counts of 30+ seasons.
  - CBS / TruMedia data on 35+ pass rushers.
  - AP data on linemen aged 35+.
- I found no published study that splits CB from S, or interior DL from edge, by age. Those splits below are inferred from the physical demands plus anecdotes, and are flagged as such.
- **Survivorship bias:** only good players are still on the field at 32+, so curves of active players overstate late-career level. Football Perspective's "full cohort" curve, which counts retired players as zero, is about 30 points lower at 34 than the active-only curve. PFF warns that the 36+ data are dominated by QBs. **For the sim, use the active-player curve shape for "a typical survivor", and let retirement logic handle attrition.**
- **Era effect:** the NFL got younger after the 2011 CBA because cheap rookies replaced veterans. Since about 2020 it has partly rebounded (recovery tech, managed workloads). Medians from the 1990s run about 1 year older than recent ones.

## Cross-position facts

- **AV-weighted median age by unit, 1970-2016** (Football Perspective):
  - DL 27.0 (range 26.1-27.6; about 26.5 recently)
  - LB 26.6 (range 25.5-27.8)
  - DB 26.5 (narrowest range)
  - This is the age by which half of each unit's production has been made, so it sits about 1-2 years **before** the peak of the curve.
- **Performance Value peak ages** (Mile High Huddle / SI, Broncos analytics; method only loosely described):
  - DB 27, rising until first free agency, falling below career mean after 30.
  - DL 29, the oldest peak, then a "rapid" fall; DL rarely beat their own career mean after 32.
  - LB 26, then near-peak for about 3 more years, a slow slide to 29, then a rapid fall.
- **AV by years of experience** (Bleacher Report, starters with 14+ starts, 1978+):
  - Players who start for 5+ years average about 10.5 seasons. There is "no age of doom", but even the best lose a step after about 12 seasons.
  - OL: peak AV climbs to year 7 and plateaus through years 8-12.
  - DL: the fastest early rise; years 12-15 drop "swift and shocking".
  - LB: qualifiers peak in year 3.
  - DB: the best DBs often peak almost immediately; the qualifier count peaks in year 3 and then declines steadily.
- **PFF (athleticism and aging):**
  - Linemen break out later (year 3-4, about age 24-26) and decline later than any other position.
  - Most other positions have a flat learning curve after year 2.
- **Footballguys, share of big seasons by players aged 30+:**

  | Measure | Share 30+ | 1993-98 | 2017-22 | Note |
  |---|---|---|---|---|
  | 10+ sack seasons | 21-28% since 1999 | 39% | 21% | Pass rushers kept their late-career share best |
  | 120-tackle (LB) seasons | 27% → 9.7% | 27% | 9.7% | Big drop in late-career share |
  | OL starting 14+ games at age 34+ | about 9/yr → about 5-6/yr | about 9/yr | about 5-6/yr | Counts, not shares |

- **Linemen (OL + DL) starting at age 35+** (AP, 2026):
  - About 10/season in 2001-05, about 3/season in 2006-19, about 6/season recently.
  - 12 in 2025 (6 OL, 6 DL); peak of 16 in 2001.
- **Career length** (Statista / WSJ, all players including fringe ones):
  - OL 3.6 yrs, DL 3.2, LB 3.0, CB 2.9. No reliable safety figure found.
  - Players who stick (5+ years as a starter) last about 10 seasons, i.e. to about 31-32.
  - Average NFL retirement age is about 27.6 (RBC, all players).
- **Sports science** (Allen & Hopkins 2015, systematic review): sprint and explosive-power events peak in the mid-20s, about 25. Skill and experience components peak later. That matches the sim's physical < technical < mental ordering.

---

## Offensive line

**Findings**
- **Tackles** (Football Perspective; 78 tackles with 4+ seasons of AV ≥ 8, entering 1970+): peak at **28** (AV 9.1).

  | Age | Active only (% of peak) | Full cohort (% of peak) |
  |---|---|---|
  | 30 | 89% | 84% |
  | 32 | 80% | 70% |
  | 34 | 68% | 40% |
  | 36 | 57% | 10% |

  - Still active: 72 of 78 at 30, 66 at 32, 46 at 34, 13 at 36.
  - The author thinks the curve **understates** decline, because older OL earn AV on reputation.
- The Athletic (2026): tackles get "perhaps a full decade" of prime from the late 20s. Guard and center primes are a bit shorter.
- PFF: linemen break out in year 3-4 and decline later than other positions.
- **Oldest realistic starters:** Ray Brown (43), Andrew Whitworth (LT at 40), Jackie Slater (41), Jason Peters (late 30s). In 2025-26, Trent Williams (37-38) still had the best pressure rate allowed among tackles, and Lane Johnson was 36.
- About 5-6 OL a year start 14+ games at age 34+.
- **Which abilities move:**
  - Speed and agility (handling speed rushers, pulling, second level) fade first.
  - Strength holds into the early 30s.
  - Hand use, technique and line communication/IDs hold or improve; centers in particular are valued for calls.
  - Late-career availability is managed with lighter practice.
- **Median starter age:** about 27-28 (OL units averaged about 27-29.6 in 2015 team data).

**Recommended**

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 26/30 | **26/30** (keep) | Strength peaks in the late 20s; foot speed goes first. |
| Technical | 28/33 | **28/33** (keep) | Matches the AV peak at 28 and a slow fall to 80% at 32. |
| Mental | 30/35 | **30/36** | Communication and recognition carry 34-36-year-old survivors. |

**Expected overall peak: 27-29 (target 28).** The soak's 29 is fine to 1 year late. If you want it nearer 28, move technical to 27/33.

## Interior DL (DT / NT / 3-tech)

**Findings**
- **DL as a group:**
  - AV-weighted median age 27.0, the oldest defensive unit (Football Perspective).
  - Performance Value peak at **29**, then a rapid fall; rarely above career mean after 32 (Mile High Huddle).
  - The fastest early AV rise, then a "swift" drop in years 12-15 (Bleacher Report).
- No study splits DT from edge.
  - The Athletic (2026) says interior DTs are "aging better than ever". Jonathan Allen (31) puts it down to strength not fading.
  - About 3-6 DL a year start at 35+ (AP).
- **Oldest realistic starters:** Calais Campbell (37-39), Ndamukong Suh and Vince Wilfork (about 34-35), Kevin Williams (34-35), Bruce Smith (DE, 40). Interior run-stuffers last longest.
- **Which abilities move:**
  - First-step quickness and lateral pursuit fade first (the 3-tech pass rush suffers).
  - Strength and anchor (two-gapping, run defense) hold into the early 30s.
  - Hand technique and recognizing blocking schemes improve into the late 20s.
- **Median starter age:** about 27.

**Recommended**

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 25/29 | **26/30** | Strength-heavy; matches DL's later group peak (27-29). |
| Technical | 27/31 | **28/32** | |
| Mental | 29/33 | **29/34** | |

**Expected overall peak: 27-29 (target 28).** It should then fall faster than OL past 31, which the DL group data show.

## Edge rushers (DE / OLB rushers)

**Findings**
- **Sack seasons:**
  - 30+ players still produce 21-28% of all 10+ sack seasons (Footballguys). That is the most stable late-career share of any defensive role, so elite rushers hold up into the early 30s.
  - The CBS historical piece says sack production roughly evens out with age for elite rushers (Bruce Smith, Reggie White).
- **Age 35+** (CBS / TruMedia, 22 player-seasons, 2017-24): averages of 425 snaps, 4.6 sacks and about 31 pressures. 5 of the 22 played under 250 snaps.
  - Rough baseline: a prime starter has about 800+ snaps, 9-12 sacks and 50-70 pressures. So 35+ survivors run at about 40-50% of prime per season.
- **ESPN (2026):**
  - Pass-rush win rate (PRWR) is used, with an age term, in the sack projection model. The model builds in drop-offs for rushers past about 30 (Myles Garrett, Trey Hendrickson at 32).
  - T.J. Watt at 31 had an 11.7% PRWR, lowest of the top 10. Executives called him "in decline", citing lost burst and get-off after lower-body injuries.
  - Micah Parsons (about 25-26) was at 24.6%.
- Practitioner consensus (IDP/fantasy writers): decline usually begins between 29 and 31.
- **Oldest realistic starters:** Julius Peppers (38), Cameron Jordan (35-36), Von Miller (35), Cameron Wake (35-37), Terrell Suggs (36), Dwight Freeney (36-37, as a situational rusher).
- **Which abilities move:**
  - Burst / get-off and bend (ankle flexion, dipping the corner) go first, often helped along by lower-body injuries.
  - Long-arm power rush, a library of hand moves and setting up tackles hold.
  - Veterans shift to power and counters, and to situational snaps.
- **Median starter age:** about 26-27.

**Recommended**

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 25/29 | **25/28** | Burst and bend are speed-power traits; earlier than DT. |
| Technical | 27/31 | **27/32** | Pass-rush moves keep improving and hold. |
| Mental | 29/33 | **28/33** | |

**Expected overall peak: 26-28 (target 27).** Production should hold fairly well to about 30-31, then decline. The soak's 28 is about 1 year late, which the earlier physical end fixes.

## Linebackers (off-ball)

**Findings**
- **Peak age:**
  - AV-weighted median age 26.6 (Football Perspective).
  - Performance Value peaks at **26**, holds near peak for about 3 years, slides to 29, then falls fast. Many LBs still beat the position mean after 30 (Mile High Huddle).
  - An IDP AV analysis also puts the peak at the age-26 season, holding into the late 20s.
- The 30+ share of 120-tackle seasons fell from about 27% (1990s/2005-10) to **9.7% in 2017-22** (Footballguys). The modern, coverage-heavy LB role ages worse.
- **Oldest realistic starters:** Clay Matthews Jr. (40), London Fletcher (38), Ray Lewis (37), Bobby Wagner (34-35, with a 90.7 PFF grade at 32), Demario Davis (35-36, with 82.7+ grades in 3 of 5 seasons past 30), Lavonte David (34-35, coverage grades declining).
- **Which abilities move:**
  - Range, pursuit speed and man coverage on backs/TEs fade first (David's coverage grades fell 2 years running).
  - Play recognition, run fits and defensive play-calling hold and carry survivors.
- **Median starter age:** about 26.

**Recommended**

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 24/28 | **24/27** | Speed/coverage-driven modern role. |
| Technical | 26/30 | **26/30** (keep) | |
| Mental | 28/32 | **28/33** | Recognition carries 30+ survivors. |

**Expected overall peak: 25-27 (target 26).** Expect a plateau to about 29, then a steeper drop. The soak's 28 is about 2 years late; the main lever is the earlier physical end (and possibly a lower mental weight in the LB overall).

## Cornerbacks

**Findings**
- **DBs** (CB+S, no split): peak at **27** on Performance Value, declining slowly until 30, then sharply. Signing a DB after 30 is "a much bigger risk" (Mile High Huddle).
- **Starts and honors** (2020s Dolphins analysis, via inkl; that page refused automated fetches, so this comes from the search snippet):
  - The number of 12+ start seasons drops off clearly at **29**.
  - Pro Bowl selections decline every year after **27**.
- **Bleacher Report:**
  - Many top DBs are already near peak as rookies (Patrick Peterson).
  - Speed-dependent perimeter players decline earlier and more sharply.
  - Examples: Champ Bailey (35) and Ike Taylor (33) collapsed in 2013.
- **Speed:** cornerbacks pushing into their early-to-mid 30s rarely stay elite, mainly because of lost long speed and quick-twitch (CBS, on Joe Haden). Revis at 31-32 ("I'm old") is the classic cliff.
- **Counter-examples:** Xavier Rhodes went from a 44.7 to a 77.5 coverage grade at 29→30. Johnathan Joseph had career years at 30+. Brent Grimes had elite seasons at 32-33.
- **Oldest realistic starters:** Darrell Green (42, a rare outlier), Terence Newman (38), Champ Bailey (35), Charles Woodson (35, then moved to S), Brent Grimes (34), Patrick Peterson (32-33, moved to S).
- **Which abilities move:**
  - Long speed, recovery speed and change of direction (hip flip, plant-and-drive) go first. Prime CBs run about 21-22 mph tops; a loss of 0.5-1 mph exposes them to deep balls.
  - Press technique, route anticipation and zone eyes improve into the late 20s, which lets zone/slot CBs last longer than man/island CBs.
- **Median starter age:** about 26.

**Recommended**

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 24/28 | **24/27** | Speed and COD are the earliest decliners, and the most valuable for CBs. |
| Technical | 26/30 | **26/30** (keep) | |
| Mental | 28/32 | **28/32** (keep) | |

**Expected overall peak: 26-27 (target 26.5).** Expect about 90% of peak at 30, about 75% at 32 and about 55-60% at 34 for survivors (my estimate from the DB curve shape). The soak's 27 is OK.

## Safeties

**Findings**
- There is no safety-only curve. DB data (peak 27, decline after 30) apply, but safety relies less on long speed and more on range, angles and recognition.
- An unverified community table (FantasyPros forum) puts the end of prime about 1 year later for S (about 30) than for CB (about 29).
- **CB to S moves with age** are the common way to extend a career:
  - Rod Woodson moved at 34 (in 1999) and played 5 more seasons, with 24 INTs as a safety.
  - Charles Woodson moved at 35 (in 2012) after 14 seasons at CB and played 4 more years at S.
  - Patrick Peterson moved to S at 33 (2023). Jalen Ramsey has been discussed following Woodson's path.
  - Denver: even part-time S work extends a CB's career (Jammer).
  - Reasoning: the move swaps man-coverage speed demands for read-and-react (mental) value.
- **Oldest realistic starters:** Rod Woodson (38), Eric Weddle (33-34 at a 92.4 PFF grade; Super Bowl at 36), Darren Sharper (about 34), Brian Dawkins (35), Ed Reed (35), Kareem Jackson (35).
- **Which abilities move:**
  - Deep range and closing speed go first, as do tackling/collision durability for box safeties.
  - Recognition, disguise, communication and ball skills hold.
- **Median starter age:** about 26-27.

**Recommended**

| Area | Current | Recommended | Reasoning |
|---|---|---|---|
| Physical | 25/29 | **25/28** | |
| Technical | 27/31 | **27/31** (keep) | |
| Mental | 29/33 | **29/34** | Recognition-heavy role ages more gently than CB. |

**Expected overall peak: 27-28 (target 27.5).** The soak's 29 is about 1-1.5 years late. If a CB→S move exists in the sim, apply it at about 30-33, when physical drops below technical/mental.

---

## Suggested % of peak for survivors (inferred)

These figures are interpolated: OL is from the Football Perspective tackle table; the other positions use the shape descriptions above.

| Position | Peak | at 30 | at 32 | at 34 |
|---|---|---|---|---|
| OL | 28 | ~89% | ~80% | ~68% |
| iDL | 28 | ~88% | ~75% | ~60% |
| Edge | 27 | ~88% | ~75% | ~55-60% |
| LB | 26 | ~85% | ~70% | ~55% |
| CB | 26.5 | ~85-90% | ~72% | ~55% |
| S | 27.5 | ~90% | ~78% | ~62% |

**Retirement for players who stick** (inferred): typically 31-33 for OL, 30-32 for DL/Edge, 30-31 for LB/CB, and 31-32 for S. Realistic starters at 35+ exist for OL, DL/Edge and S (about 5-6 linemen a year), but at CB they are exceptional.

## Sources

**Studies with data**
- https://footballperspective.com/dbrickashaw-ferguson-and-how-tackles-age : tackle AV by age, peak 28, active vs full cohort.
- https://footballperspective.com/more-thoughts-on-median-age-of-defensive-players : AV-weighted median age, DL 27.0 / LB 26.6 / DB 26.5.
- https://www.si.com/nfl/broncos/news/denver-broncos-free-agent-d-line-targets-revealed-by-advanced-analytics : Performance Value peaks, DL 29, LB 26.
- https://www.si.com/nfl/broncos/news/advanced-analytics-reveal-if-denver-broncos-were-wise-to-acquire-cb-a-j-bouye : DB peak 27, decline after 30.
- https://bleacherreport.com/articles/1686669-when-does-age-catch-up-to-nfl-players : AV by years of experience, OL/DL/LB/DB, about 10.5-season careers for players who stick.
- https://www.footballguys.com/article/2023-dynasty-in-theory-80-careers-are-shorter : share of 30+ seasons (10+ sacks, 120 tackles, OL 34+ starts).
- https://www.cbssports.com/nfl/news/what-should-commanders-expect-from-von-miller-how-pass-rushers-have-fared-this-late-in-their-careers : 35+ edge seasons (TruMedia), 4.6 sacks / 31 pressures average.
- https://www.adn.com/sports/national-sports/2026/08/18/formula-for-extending-the-careers-of-nfl-linemen-less-practice-maximum-care/ : AP count of linemen starting at 35+, by era.
- https://www.pff.com/news/nfl-investigating-athleticism-and-its-effect-on-aging-curves : linemen break out later and decline later (paywalled detail).
- https://www.pff.com/news/nfl-investigating-positional-aging-curves-with-pff-war : WAR-share method and survivorship / QB-skew caveats (results paywalled).
- https://www.statista.com/statistics/240102/average-career-length-of-nfl-players-by-position/ : career length by position.
- https://doi.org/10.1007/s40279-015-0354-3 : Allen & Hopkins 2015, sprint/power peaks in the mid-20s.

**Reporting and anecdote**
- https://www.espn.com/nfl/story/_/id/49237026/ranking-nfl-top-10-edge-rushers-2026-execs-coaches-scouts : PRWR and age-related decline in edge rushers (Watt).
- https://www.cbssports.com/nfl/news/sacking-father-time-elite-pass-rushers-productive-into-their-30s : historical elite rushers productive into their 30s.
- https://thedenforum.com/t/theathletic-at-what-age-do-nfl-players-peak-we-look-at-quarterbacks-running-backs-and-every-other-position/48977 : The Athletic 2026 (repost); tackle primes are long, interior DL aging well.
- https://bleacherreport.com/articles/1821344-how-nfl-players-fall-apart : speed-dependent DBs decline earlier and more sharply.
- https://www.pff.com/news/pro-oldies-but-goodies-kareem-jackson-johnathan-joseph-are-having-career-years-at-30-plus-years-old : DB counter-examples at 30+.
- https://www.nfl.com/news/nfl-s-30-best-players-over-30-entering-2021-season : Rhodes' coverage grade rising at 30, other 30+ examples.
- https://www.pff.com/news/nfl-ranking-top-30-players-over-30-2024-nfl-season-trent-williams-george-kittle : LB/OL late-career grades (Wagner, Davis, David, Williams).
- https://www.pff.com/news/highest-graded-tackles-from-the-2025-nfl-season-penei-sewell-leads-the-pack : Trent Williams elite at 37.
- https://www.profootballhof.com/news/andrew-whitworth-defying-father-time : oldest LT starter (40).
- https://nfl.com/news/jalen-ramsey-emulating-charles-woodson-move-to-safety-later-in-career : CB→S path.
- https://www.denverbroncos.com/news/cornerback-to-safety-a-tough-transition-10279482 : CB→S transition extends careers.
- https://www.Wikipedia.org/wiki/Rod_Woodson : moved to S at 34, played to 38.

**Notes on reliability**
- The CB "12+ start seasons drop at 29 / Pro Bowls fall after 27" figure comes from inkl's Dolphins piece. The page refused automated fetches, so it is unverified beyond the search snippet.
- "Oldest starter" names and ages are partly from memory and should be checked against PFR.
