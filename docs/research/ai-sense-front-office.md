# AI sense audit: real front-office behaviour benchmarks (2015+), 2026-11-30

Purpose: give a soak "sense audit" real-league numbers to flag AI team decisions a fan would call illogical.
Tags: **[D]** data-backed (published table or my count from one), **[C]** exec/analyst claim, **[I]** my inference.
"Cap %" = share of that year's salary cap (2024 $255.4M, 2025 $279.2M, 2026 $301.2M).
Not redone here (cite instead): trade volume, timing, returns -> [trade-patterns.md](trade-patterns.md);
FA prices, tags, who reaches FA -> [fa-contract-prices.md](fa-contract-prices.md); cuts, PS, waivers, in-season churn ->
[ai-roster-cuts.md](ai-roster-cuts.md); draft behaviour -> [ai-draft-logic.md](ai-draft-logic.md).

## 1. Free agency

**Spending per team (2026 FA window, OTC tracker, 447 contracts) [D][24], my calc of players x APY / cap:**

| Measure | Value |
|---|---|
| New FA APY committed per team | median **19% of cap**, IQR 15–26%, mean 21% |
| Range | 9.6% (JAX), 11.1% (PHI) ... 37.9% (LV), 39.7% (TEN), 40.0% (WAS) |
| Contracts per team | median 13, range 10–24 |
| Total guarantees per team | $28M (PHI) to $224M (LV) |

- [D] The heaviest spenders are usually teams with new regimes or big cap space (2026: TEN, LV, WAS; 2025: MIN $245M and NE $215M total value) [24][31b]. Defending contenders spend least (PHI, JAX, DET in 2026) [24].
- [D] 78% of FA signings are 1-year deals, ~29% at minimum; only ~10% above 3% of cap ([fa-contract-prices.md](fa-contract-prices.md) §1, §5).
- **Big contracts.** [D] At QB, WR and CB a top-10 player almost never changes teams in FA (~0–5% a year). At Edge, DL and OL it is rare (~5–15%); at RB, LB and S it is common (~30–40% of the current top-12 came through FA) (fa-contract-prices §3). [I] So new-team FA deals that rank top-10 at the position come to ~5–10 league-wide a year, **~0.2–0.3 per team**. Top-10-APY deals of all kinds (mostly extensions) come to ~30–40 a year, **~1 per team**. Two or more top-10 *FA* signings by one team in one year: [I] ~1 team a year (2024 PHI Barkley; 2026 LV and TEN spent at that level).
- **Positional spend.** [D] FA dollars go mostly to OL (15%), Edge (15–17%), WR (10–11%), CB (11%), DL (9–10%); QB is only 5–6% of FA money, because starting QBs are extended or traded, not bought (fa-contract-prices §2).
- **QB money on a QB2 while a young starter is on a rookie deal.** [D/I] I found **no case 2015–2026** of a team paying starter money (>10% of cap) to a veteran QB2 behind a rookie-deal starter. Nearby cases:
  - ATL 2024 did the reverse: Cousins at $45M APY, then drafted Penix 8th. It was the most criticised QB move of the cycle [C].
  - IND 2025 signed D. Jones at $14M (5%) to compete with Richardson [D].
  - "Bridge veteran" deals ≤5% of cap alongside a young QB are normal: 2–4 teams a year (NYG 2025 Wilson $10.5M with Dart; PIT 2024 Wilson/Fields) [I].
  - The top backup QB cap figures are usually ≤3–4% of cap. Cousins' 2025 $27.5M base as ATL's backup was a stranded contract, not a plan [D][searches].
- **Cap space at season start.**

  | Snapshot | Median | IQR | Range | Teams <2% of cap | Teams >15% |
  |---|---|---|---|---|---|
  | 2025, Jul 14 (top-51) [D][22] | $23.9M (**8.5%**) | $17.4M–32.6M | $0.1M (BUF) – $61M (NE) | 4 | 3 |
  | 2024, Aug 1 (top-51) [D][23] | $16.7M (**6.5%**) | $9.3M–24.9M | $3.1M (ATL) – $40.4M (NE) | 3–4 | 1 |

  [D] Every team is compliant by Week 1. About **10 of 32 entered March 2026 over the cap** (DAL $56M over) and fixed it with restructures and cuts [21]. [C] OTC: the space falls further after 53-man rosters and in-season moves [OTC].

## 2. Re-signings, tags, extensions, options

- **Own FAs.** [D] Re-signings make up **~24–34% of in-window UFA signings** (2021–26 Spotrac: 66–76% go to a new team) (fa-contract-prices §2). Re-sign share is highest for LS/FB/specialists (45–49%) and lowest at Edge/WR/QB (17–24%). [I] Adding pre-market extensions, a team keeps roughly **30–40% of its pending UFAs**, and nearly all of its pending stars under 29.
- **Tags.** [D] Franchise and transition tags: ~9 (2021), ~8 (2022), 6 (2023), 8–9 (2024), **2 (2025, fewest since 1994)**, 4 (2026) (fa-contract-prices §3). That is 0–1 per team, and most teams tag no one in a given year. [C] Most tagged players are extended before the July deadline.
- **Stars reaching the market:** see §1. [D] The last top-tier QB to change teams in FA was Cousins in 2024.
- **Extension timing (drafted stars).**
  - [D] The first-rounders extended right after year 3 (first eligibility) averaged **2.9 a class** for 2014–22 eligibility, with a high of 6 (2017 class) [11]. [C] The trend is rising: the 2022 class had ~6–7 by late 2025 (Stingley, G. Wilson, Gardner, Hutchinson, J. Williams…) [11][searches].
  - **QBs** [D, my count]: of the 1st-round QBs 2016–21 who got a second deal from the drafting team, **9 of 13 signed right after year 3** (Goff, Wentz, Mahomes, Watson, Allen, Murray, Herbert, Burrow, Lawrence). 3 signed after year 4 (D. Jones, Tua, Love) and 1 after year 5 via the tag (L. Jackson). [C] A year-3 QB extension is "standard procedure" and usually resets or nears the market [11].
- **5th-year option exercise** (OTC, 2018+ classes) [D][8]:

  | Pick | 1–5 | 6–10 | 11–15 | 16–20 | 21–25 | 26–32 | All |
  |---|---|---|---|---|---|---|---|
  | Exercised | 75% | 75% | 70% | 55% | 55% | **25%** | **57%** |

  - By class: 2021 18 of 30 eligible (60%), 2022 19 of 31 (61%), 2023 22 of 31 (71%) [9].
  - By position (2011+, SumerSports): TE 89%, DI 71%, T 65%, CB 64%, WR 58%, ED 54%, QB 54%, LB 46%, **RB 38%** [10].
  - The option is skipped when a player has already been extended or traded. ~30% of 1st-round WR/CB picks are traded before the option [10].

## 3. Player trades between teams (volume and timing: [trade-patterns.md](trade-patterns.md))

- [D] 48–70 player trades a year since 2023, split ~30% March–April, ~33% August cut-down, ~32% in-season (trade-patterns §1). 27 players were traded in-season in 2025, the most in 25 seasons [31]. Deadline day: 6–10 trades (2022–26).
- **Who sells at the deadline** [D, my compile of 2024–25 headline deals, records at the time, approximate]:

  | Deal | Seller (record) | Buyer (record) |
  |---|---|---|
  | Hopkins 2024 | TEN 1-5 | KC 6-0 [32] |
  | Cooper 2024 | CLE 1-5 | BUF 4-2 |
  | Lattimore 2024 | NO 2-7 | WAS 7-2 |
  | Za'Darius Smith 2024 | CLE 2-7 | DET 7-1 |
  | D. Johnson 2024 | CAR 1-6 | BAL 5-3 |
  | Gardner 2025 | NYJ 1-7 | IND 7-2 [31] |
  | Shaheed 2025 | NO 1-8 | SEA 6-2 |
  | Phillips 2025 | MIA 2-7 | PHI 6-2 |
  | Q. Williams 2025 | NYJ 1-7 | DAL 3-5-1 |
  | Adams 2024 | LV 2-4 | NYJ 2-4 |

  [I] Sellers of starters are almost all **≤ .300 at the deadline**. Buyers are mostly **≥ .600**, with ~1–2 a year at or below .500 (NYJ 2024, DAL 2025) [C: analysts treat near-.500 teams as the "hold or either" group].
- **A contender trading away a starter in season.** [I] Rare: ~0–1 a year. When it happens it is a swap of starters (BAL–LAC Oweh for Gilman, Oct 2025, with BAL at 1-5, so not a contender) or a disgruntled player. A team at ≥ .600 selling a healthy starter for picks alone: none found in 2022–25.
- **Returns.** [D] 55–65% of player trades return only day-3 or conditional picks. Rentals bring a 3rd or later. A 1st only comes for young stars on long deals (Gardner: two 1sts) (trade-patterns §3–4).

## 4. Depth charts and starters

- **Rookie 1st-round QBs as Week-1 starters, 2015–25** [D, my count from game logs; spot-check before hard-coding]:

  | Draft slot | QBs | Week-1 starter | Started by midseason (wk 9) |
  |---|---|---|---|
  | 1–3 | 18 | **13 (72%)** | 17 (94%), Goff the exception |
  | 4–12 | 12 | 2 (17%) (Richardson, Nix) | 9 (75%) |
  | 13–32 | 7 | 1 (14%) (Mac Jones) | 4 (57%) |
  | All | 37 | 16 (43%) | 30 (81%) |

  - Long-run base rates: 29% of 1st-round QBs started Week 1 in 1967–2013, and 58% made a first start by game 8 [12]. Since 2010 it has been ~40% [13].
  - No. 1 overall picks: 13 of 19 started Week 1 historically [12]; 7 of 9 in 2015–25 (not Goff; Mayfield came on in relief in wk 3).
  - [D] No QB drafted in rounds 5–7 has started Week 1 as a rookie since the merger [13b]. **2026 had zero rookie Week-1 starters, only the 2nd time in 19 seasons** [14].
- **QB churn.** [D] **63 QBs started a game in 2025** and a record 66 did in 2023. **10 teams used 3+ starters in 2025**, the 3rd most in the 32-team era [15]. [D, my count] Performance benchings of a Week-1 starter run **~5–7 a season**:
  - 2024: Young, Minshew, D. Jones, Levis, Cousins, Brissett-to-Maye.
  - 2025: Wilson-to-Dart, Flacco-to-Gabriel, Rattler-to-Shough, Fields/Taylor, Tua-to-Ewers.
  - [C] Early 2026 had none through midseason [NFL.com].
- **Pay vs playing time.** [I] The highest-paid QB on a roster starts at ~29–31 of 32 teams. The exceptions are a stranded veteran behind a drafted QB (ATL late 2024–25) or an expensive starter injured or suspended (CLE Watson). At other positions, a healthy top-paid player not starting is [I] near zero. Benching for performance is normal only for players on cheap or expiring deals.
- **Veteran vs rookie.** [C] Top-10 non-QB picks start from Week 1 almost by default; day-3 rookies rarely do ([ai-draft-logic.md](ai-draft-logic.md)). [I] A team that drafts a QB in the top 3 and keeps a mediocre veteran in front of him past midseason is a ~1-in-18 event (Goff 2016).

## 5. Cap health over years

- **Dead money per team** (OTC via PFR, December snapshots) [D][16][17], my calc as % of cap:

  | Year | Median | IQR | Min | Max | Teams >25% | League total |
  |---|---|---|---|---|---|---|
  | 2024 | 19.7% | 11.5–24.3% | 3.6% (CIN) | 33.4% (DEN, Wilson $53M) | 6 | ~$1.5B |
  | 2025 | 14.7% | 11.0–29.8% | 3.1% (CHI) | 38.6% (NO) | 9 | $1.66B (avg $51.9M) |

  [D] Over 2019–25, cumulative dead cap ran from $151M (CIN) to $453M (PHI), a **3x spread** between franchises [18]. The same teams sit low most years (CIN, KC, IND), so cap style is a stable team trait [I].
- **Restructures.** [C] Most teams convert salary to bonus every March. In 2026 four QB restructures alone created ~$127M of room (KC Mahomes cut his 2026 hit from $78.2M to $34.7M) [20]. [I] Typical: 1–4 restructures per team a year. A few teams (CIN, NE historically) rarely restructure, and a few do it every year (NO, PHI, CLE, DAL, KC).
- **Void years.** [D] PHI carried ~$452M of future void-year hits (May 2025), the league high; SF was 4th at $138M [19]. [C] NO is the most aggressive user. [I] About a third of teams use void years heavily and about a third barely use them.
- **Cap hell.** [D] ~10 teams sit over the coming year's cap each February (2026: DAL +$56M, MIN +$45M, KC, NO, GB, DET) [21]. [C] Projected overages two years out are common on paper (BAL ~$65M over 2027 as of Aug 2026; SF the only team over two years out) [20]. [I] The real "can't field a roster" state, with space under 2% of cap after restructures, hits ~3–4 teams at camp each year (§1 table). None has been forced into a fire sale in 2015–26; the fix is cuts and post-June-1 releases.

## 6. Rebuild vs contend

- [D] At least 4 new playoff teams every season since 1990 [30]. Worst-to-first division winners: ~1.3 a year since 2002, with zero in 2024 and two in 2025 (NE 14 wins, CHI) [29]. [C] Win% correlates only ~0.3–0.4 year to year (common analytics claim). [I] So a 3-year contention window is the norm and 5+ straight playoff years is elite.
- **Roster age vs direction** [D][28]. 2025 cutdown averages ran 25.2 (GB) to 28.1 (WAS); 30 of 32 teams fell within
  25.5–26.7. Contenders sit at both ends (PHI 2nd-youngest, PIT 31st). The number of players aged 29+ runs 4 (GB) to 25 (WAS). [I] Age is a weak signal of direction. QB contract status and the record are the strong ones.
- **Sell vs buy by record:** see §3. [C] A team stays a seller after the deadline into the offseason when it also changes coach or GM (NYJ 2025, TEN 2024–25).
- **Full rebuild length** [I, from cases]: teardown to winning record usually takes **2–3 seasons** (DET 2021–23, HOU 2020–22 then 10-7 with a rookie QB, CHI 2022–24, NE 2023–24 then 14-3 in 2025). It runs longer without a hit at QB (NYJ: 14 straight seasons out of the playoffs through 2024; CLE). [C] Rebuilds are framed by QB and cap, not years.

## 7. In-season replacements (rules and PS: [ai-roster-cuts.md](ai-roster-cuts.md))

- **Injury load** [D][25]: 2025 man-games missed per team averaged **192**, ranging 83 (LV) to 303 (ARI). [D] The league high for IR placements was 34 (TEN 2022) [26]. [I] A typical team makes **15–22 IR placements** (incl. camp and season-ending), 10–18 of them in season (ai-roster-cuts §6), and has 8–15 on IR at season end (MIA 2024: 14) [searches].
- **Players used:** [D] ~67 per team (2023). The record is 91 (TEN 2021) (ai-roster-cuts §6).
- **PS elevations.** Rule: 2 per game and 3 per player per season (resets for the postseason) [27b]. [D] In 2020, with COVID-era rules, the average team had made ~12 elevations by Week 11 [27]. [I] Under the current rules, ~15–30 per team per season, which is about 1–2 per game.
- **Time to replace an injured starter.** [C] The next man up on the 53 starts the next game. The open roster spot is filled within 1–3 days, first by a PS promotion or elevation, then by a street FA (usually a vested veteran or a former player). [I] A team leaving a starting spot empty or playing a non-position player for 2+ games while healthy backups sit is ~never.

## 8. Staff hires and firings

- **HC firings per season** (SI) [D][1]: 2017 ~7 (SI's 2017 list mixes in two late-2016 firings), 2018 8, 2019 5, 2020 7, 2021 8, 2022 5, 2023 8–9, 2024 7, 2025 8 (season labels; 10 head-coach openings in the 2026 cycle counting Tomlin's exit) [37]. **Mean ~7 (22%), range 5–10.** Black Monday: 1–4, mean ~2.
- **In-season firings / interims** [D][2]: 27 interim coaches 2015–25, **2–3 a year**. 3 kept the job (Mularkey 2015, Marrone 2016, Pierce 2023), **~11%**. Interims were 20-30 in their first game since 2000 [34].
- **Tenure** [C][33]: average HC/GM tenure ~3 years. [C] At least 59% of teams entered 2026 with a 1st–3rd-year coach. [C] After Tomlin and Harbaugh left, Reid is the only HC with 10+ years in his job.
- **Quick hooks** [D][3]: ~11 one-and-done HCs in the 10 years to Jan 2025 (incl. in-season). Pete Carroll (LV, 2025) makes ~12 in 2015–25, **~1 a year**. [D, my count] Fired after ≤2 seasons, 2015–25: ~18 of ~70 firings (~25%). Examples: Tomsula, Kelly, Wilks, Kitchens, Meyer, Culley, Hackett, L. Smith, Reich (CAR), Mayo, Pierce, Carroll, McAdoo, Judge, Jackson, McDaniels, Callahan.
- **Records of fired coaches** [I from the lists]: typically ≤ .400 in the firing season. Firings after a winning season are rare (~1 every 2–3 years: Carroll SEA 2023 at 9-8; Garrett DAL 2019 at 8-8 and McCarthy DAL 2024 at 7-10 were contract expiries). Long-tenured winners go after a down year, not a playoff year (Harbaugh 2025, Vrabel 2023, Pederson 2020, 3 years after a Super Bowl).
- **GM firings** [D, my count, approx]: ~4 a year:
  - 2023 season: Ziegler and Telesco (both in season), Fitterer, plus WAS's ownership reset.
  - 2024 season: Douglas (in season), Carthon (2 seasons, 9-25), Telesco (LV, 1 season), Baalke.
  - 2025 season: Grier (in season), Adofo-Mensah, Fontenot [35][37].
  - [C] GM retreads are rare, so Telesco's rehire was notable [35]. [I] The GM and HC go together in ~half of firings.
- **Coordinator turnover** [D][6][7]: 2026: **21 new OCs and 14 new DCs (35 of 64 jobs)**. OC changes were 15 in 2024 and 15 in 2025; [C] about half the league changes at least one coordinator a year.
- **Hire profiles** [D][4][5]:
  - Since 2000: retreads 32%, OCs 23%, DCs 23%, college ~10%.
  - Since 2005: OCs 28%, retreads 26%.
  - Another 83-hire sample: 17% former HCs, 27% OCs, 28% DCs, 13% position coaches, 13% college.
  - [D] Retreads inherit worse teams (6.05 wins a year before) [5].
  - 2026: the first four jobs went to ex-HCs (Harbaugh, Stefanski, Saleh, McCarthy) [36]. 2025: 2 of 7 (Vrabel, Carroll).

---

## Soak targets and odd-move rules

**1. Free agency**
- Targets: new-FA APY per team median ~19% of cap (IQR 15–26%, max ~40%); 10–24 FA contracts per team (median 13); ~1 top-10-APY deal per team per year, mostly extensions, with new-team top-10 FA deals ~0.2–0.3 per team; QB ≤ ~6% of league FA dollars; Week-1 cap space median 6.5–8.5% of cap, 3–4 teams under 2%, 1–3 above 15%.
- Almost never: Starter money (>10% of cap) for a QB2 behind a rookie-deal starter: 0 cases 2015–26 | A top-10 QB, WR or CB changing teams in FA: ~0–5% of those players a year | One team signing 3+ top-10-at-position free agents in a year: [I] <1 a year | A defending top-4 seed being the top FA spender: [I] ~0 (2026's four lowest spenders were contenders).

**2. Re-signings, tags, extensions**
- Targets: re-signings ~25–34% of FA-window signings; 2–9 tags a league-year (≤1 per team); first-rounders extended right after year 3: ~3–7 a class; 5th-year options exercised ~57% overall (top-10 75%, picks 26–32 25%, RB lowest ~38%); successful 1st-round QBs extended right after year 3 ~70%.
- Almost never: Letting a pre-29 star QB, WR or CB walk with no tag, trade or extension: ~0–1 a year | Tagging 2 players in one year: [I] none found 2021–26 | Exercising a late-1st RB's option without him starting: [I] rare | Extending a QB before he is eligible, or not extending a top-10 QB entering year 4: [I] ~1 a year (Lamar 2022 is the archetype, and it ended in a tag).

**3. Player trades**
- Targets: 48–70 player trades a year (~1/3 offseason, ~1/3 cut-down, ~1/3 in season); 15–27 in-season trades; 6–10 on deadline day; sellers of starters ≤ .300 at the deadline; buyers ≥ .600 in ~80% of deals.
- Almost never: A ≥ .600 team trading a healthy starter for picks only: 0 found in 2022–25 | A 1st-round pick for a rental: ~0 (rentals bring a 3rd or later) | A .300-or-worse team buying a veteran rental: [I] ≤1 a year.

**4. Depth charts**
- Targets: top-3-pick rookie QBs start Week 1 ~70% and by midseason ~95%; picks 4–12 ~17% and ~75%; 55–66 QBs start a game per season; 5–10 teams use 3+ starters; 5–7 performance benchings a season.
- Almost never: A healthy highest-paid non-QB not starting: ~0 | A round 5–7 rookie QB starting Week 1: 0 since 1970 | A top-3 QB still benched behind a healthy veteran after Week 9: 1 in 18 (Goff 2016) | Benching a QB on a top-10 contract for performance: ~1 every 1–2 years (Cousins 2024).

**5. Cap health**
- Targets: dead money median 15–20% of cap, IQR ~11–30%, max ~33–39%, 6–9 teams above 25%; ~10 teams over next year's cap in February, 0 at Week 1; cumulative dead cap differs ~3x between the most and least frugal teams; style persists for years.
- Almost never: A team over the cap at Week 1: 0 | Dead money above ~40% of cap in a season: 0 in 2024–25 | All 32 teams running the same cap style (the soak should show both restructure-heavy and frugal teams).

**6. Rebuild vs contend**
- Targets: ≥4 (typically 5–7) new playoff teams a year; ~1–2 worst-to-first division winners a year (0 in some years); teardown-to-winning ~2–3 seasons with a QB hit; average roster ages within ~25.2–28.1, with 30 of 32 teams within 25.5–26.7.
- Almost never: A team selling starters at the deadline and then spending top-of-market in FA with the same regime: [I] rare; it usually follows a GM or HC change | A 10+-win team blowing it up (trading several prime starters for picks) the following spring: [I] ~0 a year outside QB or cap-forced cases | 4+ straight losing seasons with no coach or GM change: [I] ~1 franchise a decade.

**7. In-season replacements**
- Targets: ~190 man-games lost per team (range ~80–300); 15–22 IR placements per team-season (max ~34); ~67 players used per team; ~15–30 PS elevations per team-season (≤2 per game).
- Almost never: A starting slot left empty, or a non-position player starting, for 2+ games while a healthy backup or PS player exists: ~0 | Not filling an open 53 spot within a week: [I] ~0 | Elevating one PS player a 4th time without signing him to the 53: 0 (the rule forbids it).

**8. Staff**
- Targets: 5–10 HC firings a season (mean ~7, ~22%); 2–3 in-season firings, of which ~11% of interims are kept; ~1 one-and-done a year; ~25% of firings at ≤2 seasons; ~4 GM firings a year; 30–35 new coordinators a year (about half the league); hires ~25–30% retreads, ~25–28% OCs, ~23–28% DCs, ~10% college.
- Almost never: Firing a coach after a winning season: ~1 every 2–3 years | Firing a coach after a playoff win without a collapse the next year: ~0–1 a year | Hiring a GM retread: rare (Telesco 2024 noted as unusual) | More than 10 HC changes in a cycle: 0 since 2015 (max 10 in 2026 incl. a departure).

---

## Sources
1. SI, NFL head coach firings by year (2017–2025): https://www.si.com/nfl/nfl-head-coach-firings-by-year
2. PFR, The NFL's interim coaches since 2000 (Oct 2025): https://www.profootballrumors.com/2025/10/the-nfls-interim-coaches-since-2000
3. ESPN, one-and-done HCs: https://africa.espn.com/nfl/story/_/id/43314065/one-done-nfl-head-coaches-non-interim
4. Football Perspective, where teams find HCs: https://www.footballperspective.com/where-do-teams-find-new-head-coaches/
5. CBS, which coaching archetype fares best: https://www.cbssports.com/nfl/news/nfl-coaching-carousel-which-coaching-archetype-fares-best
6. CBS, 2026 coordinator hires (21 OC / 14 DC): https://www.cbssports.com/nfl/news/nfl-coaching-grades-2026-offensive-defensive-coordinator-hires
7. Fantasy Footballers, OC turnover by year: https://www.thefantasyfootballers.com/analysis/nfl-coaching-turnover-how-offensive-staffs-are-built-out/
8. OTC, fifth-year option outcomes by pick: https://overthecap.com/fifth-year-option-outcomes
9. PFT, 2021/2022/2023 option counts: https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/18-of-32-first-round-picks-from-2021-had-their-fifth-year-options-picked-up ; https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/12-players-from-the-2022-draft-class-have-their-fifth-year-option-declined ; https://nbcsports.com/nfl/profootballtalk/rumor-mill/news/final-fifth-year-option-list-for-2023-first-round-picks
10. SumerSports, fifth-year options revisited (by position): https://sumersports.com/the-zone/fifth-year-options-revisited/
11. CBS (Corry), history of first-round extensions (Jun 2023): https://www.cbssports.com/nfl/news/agents-take-a-look-at-the-history-of-first-round-pick-contract-extensions-and-an-emerging-trend
12. Football Perspective, are 1st-round QBs starting earlier (1967–2013): https://www.footballperspective.com/are-first-round-quarterbacks-starting-earlier/
13. theScore (19 of 65, 1999–2020): https://thescore.com/nfl/news/2192706 ; 13b USA Today via AOL, rookie Week-1 starters since 1970: https://www.aol.com/many-rookie-quarterbacks-started-week-100104346.html
14. Fox, no rookie QB Week 1 (2026): https://amp.foxsports.com/stories/nfl/just-second-time-19-seasons-no-rookie-qb-will-start-week-1
15. NFL.com, all 63 starting QBs of 2025: https://www.nfl.com/_amp/ranking-all-63-starting-quarterbacks-from-the-2025-nfl-season
16. PFR, 2025 dead money by team (Dec 17 2025): https://www.profootballrumors.com/2025/12/2025-nfl-dead-money-by-team
17. PFR, 2024 dead money by team (Nov 27 2024): https://www.profootballrumors.com/2024/11/2024-nfl-dead-money-by-team
18. The Big Lead, dead cap 2019–25 by team: https://www.thebiglead.com/?p=124048
19. Yardbarker, void-year totals (PHI $452M, SF $138M): https://www.yardbarker.com/nfl/articles/roger_goodells_focus_on_potential_nfl_rule_change_could_force_the_49ers_to_dramatically_pivot_future_team_building_strategy/s1_17313_42263692
20. CapSheet, Borrowing against 2027 (Aug 2026): https://capsheetofficial.substack.com/p/borrowing-against-2027
21. B/R, 2026 cap space after $301.2M cap (10 teams over): https://bleacherreport.com/articles/25395590-nfl-teams-updated-salary-cap-space-2026-free-agency-after-record-3012m-number
22. B/R, cap space by team, Jul 2025: https://bleacherreport.com/articles/25225725-nfl-teams-updated-salary-cap-2025-ahead-training-camp
23. B/R, cap space by team, Aug 2024: https://bleacherreport.com/articles/10130278-nfl-teams-updated-salary-cap-for-2024-ahead-of-preseason-action
24. OTC, free agency spending (2026 window): https://overthecap.com/free-agency-spending ; 31b CBS 2025 FA winners/losers (MIN, NE totals): https://www.cbssports.com/nfl/news/2025-nfl-free-agency-winners-and-losers-great-offseason-for-vikings-veteran-wrs-cowboys-have-work-to-do
25. Rotowire, most injured teams of 2025 (man-games): https://www.rotowire.com/football/article/most-injured-nfl-teams-of-2025-102815
26. Titans league-high 34 IR placements, 2022: https://inkl.com/news/the-league-high-34-players-titans-placed-on-ir-in-2022
27. OTC, PS elevation tracker week 11 (2020): https://overthecap.com/practice-squad-elevation-tracker-week-11 ; 27b SI, PS rules: https://www.si.com/nfl/what-are-the-nfl-practice-squad-rules
28. PhillyVoice, team ages after 2025 cutdowns: https://www.phillyvoice.com/ranking-nfl-teams-age-after-53-man-cutdowns-2025-edition/
29. Worst-to-first: NFL.com 2025 candidates (none in 2024): https://www.nfl.com/_amp/2025-nfl-season-ranking-all-eight-candidates-to-go-from-worst-to-first-in-division-races ; 2025 NE/CHI: https://www.newstribune.com/news/2026/jan/15/bears-patriots-latest-to-provide-hope-of-turnarounds-for-nfls-18-non-playoff-teams/
30. 4+ new playoff teams streak since 1990: https://nflspinzone.com/2023/01/10/incredible-nfl-playoffs-streak-extends-33-seasons
31. NFL.com, 2025 in-season trade tracker: https://www.nfl.com/news/nfl-trade-deadline-track-every-move-since-start-of-2025-regular-season
32. CBS, 2024 deadline tracker: https://www.cbssports.com/nfl/news/2024-nfl-trade-deadline-tracker-recapping-every-deal-made-around-league/
33. The Ringer (citing NYT, ~3-year tenure): https://theringer.com/2025/01/10/nfl/nfl-hiring-cycle-coaching-carousel-woody-johnson-rex-ryan-las-vegas-raiders-tom-brady-bill-belichick-mike-vrabel ; CBS on Reid as longest tenured: https://www.cbssports.com/nfl/news/mike-tomlin-parts-ways-with-steelers-who-is-now-longest-tenured-coach/
34. NFL.com, interim coach bump data: https://www.nfl.com/news/mike-mccoy-titans-vs-patriots-sunday-is-interim-coach-bump-real
35. NFL.com, Titans fire Carthon: https://www.nfl.com/news/titans-fire-general-manager-ran-carthon-after-two-seasons ; Raiders fire Telesco: https://www.nfl.com/_amp/raiders-fire-general-manager-tom-telesco-after-just-one-season
36. PFT, first four 2026 jobs to ex-HCs: https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/the-first-four-jobs-have-gone-to-candidates-with-head-coaching-experience
37. NFL.com 2026 HC/GM tracker: https://www.nfl.com/news/nfl-coaching-gm-tracker-latest-news-interviews-developments-2026-hiring-cycle ; NBC 10 openings: https://www.nbcnewyork.com/news/sports/nfl/tracking-new-nfl-head-coach-front-office-hires-2026-offseason/
- Internal: trade-patterns.md, fa-contract-prices.md, ai-roster-cuts.md, ai-draft-logic.md (same folder).

Caveats: "my count" rows were compiled from memory of game logs and transaction news, not a database pull. PFR and
Spotrac transaction tables were blocked or paywalled, so IR and elevation counts are inferences. Spot-check those before
using them as hard limits.
