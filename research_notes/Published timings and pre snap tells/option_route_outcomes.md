# Option and choice route outcomes in pro football: published numbers

Scope note: these notes add to `E:/football/reports/Route conversions by coverage technique.md` and `E:/football/reports/NFL man coverage technique.md`. They do not repeat numbers already in those reports: the NGS 2018–19 route share and EPA table, the PFF 2023 press 33.2/62.2% open rates, the hitch/corner/slant man-zone open rates, open vs tight 77.9/24.5% completion, the PFF route-analysis comeback/go/crosser rows, or the PFF "1 in 3 interceptions not turnover-worthy" figure. The headline finding of this pass is negative. After about 16 searches and fetches across PFF, SIS, ESPN, NGS, FTN, Big Data Bowl write-ups and coaching material, **no public source publishes option- or choice-route usage rates, conversion rates or success-by-coverage figures.** Public route taxonomies record the final route shape, not whether the route was an option. The numbers below are the nearest published proxies, and each is labelled with its reliability.

Reliability labels: **High** = fetched primary analytics article with stated definition and sample. **Medium** = primary source, but a partial sample, a snippet only, or an unstated method. **Low** = search snippet only, single anecdote, or out of the 2018–2026 window.

## Usage rates of option/choice routes and which receiver types run them

### Takeaway
No public 2018–2026 source gives the share of routes or dropbacks that are option or choice routes. Charting companies track 30–40+ route types, but the public write-ups that list them use final-shape classes (slant, out, curl, post and so on) and never show an "option" class. The only usage evidence is qualitative: option routes are short, slot-run, two-way (in/out) routes with a 1.5–2 s read-and-throw window.

### Cited Findings
- SIS says it tracks "approximately 40 routes" (elsewhere "more than 40 different route types & groups"). Its public route-efficiency piece (2019 college season) reports only curl, out, slant, post, corner and a "vertical" group (fade, go/fly, seam). No option route is shown. Reliability: High for the taxonomy statement, but it shows no option numbers. — [SIS, Most Efficient Wide Receivers by Route](https://www.sportsinfosolutions.com/?p=1277)
- ESPN's route model (NGS-based, Oct 2022) tracks "over 30 route names". It ranks routes by yards per route run rather than yards per target, to reduce non-target bias. The rankings are paywalled, and the visible text mentions no option, choice or sit route. Reliability: Medium (paywalled). — [ESPN, Ranking the most efficient NFL routes](https://africa.espn.com/nfl/insider/story/_/id/34731848/ranking-most-efficient-nfl-routes-which-teams-players-quarterbacks-run-best-worst-most-often)
- PFF's 2025 "best wide receiver on each route" article uses these categories: slant, out, in/dig, hitch, go, post, corner, crossers and WR screens. It has no option category. Reliability: High (fetched). — [PFF 2025](https://www.pff.com/news/nfl-best-wide-receiver-on-each-route-in-2025?mm-view=app)
- Route-mix context from that article (2025 season):
  - Post routes were "more than four times as common" as corner routes.
  - Ja'Marr Chase was aligned outside on 89% of his out-route targets, with a 10.3-yard aDOT, three yards deeper than Diggs and St. Brown on outs.
  
  Reliability: High (fetched), but player-level. — [PFF 2025](https://www.pff.com/news/nfl-best-wide-receiver-on-each-route-in-2025?mm-view=app)
- Option routes are "usually run by slot receivers" at short range. Pittsburgh's "2 Way Go" option let Hines Ward cut left or right at a break depth of **4, 6, 8 or 14 yards** (set per call). The quarterback had **1.5 to 2 seconds** to read and throw. Named option specialists (2009) were Welker, Stokley, Ward, Mason and Houshmandzadeh. Reliability: Low (2009, outside the window; reporter account with player and coach quotes). — [ESPN, Wickersham 2009](https://www.espn.com/nfl/columns/story?columnist=wickersham_seth&id=4605676)
- Slot share of all wide receiver routes rose from under 33% in 2009 to nearly 37% in 2015. This bounds the pool of receivers who most often get option routes. Reliability: Low for current use (pre-2018; search snippet of a PFF article). — [PFF, The rise of the NFL slot receiver](https://www.pff.com/news/pro-the-rise-of-the-nfl-slot-receiver)
- In 2025, FTN counted **1,834 targets** to tight ends and backs split out wide or into the slot, down from 1,978 in 2023. Trey McBride drew 102 slot targets. These are the non-WR players most likely to run option routes from the slot. Reliability: Medium (search snippet; FTN charting). — [FTN, 2025 Slot-Wide Stats for TE/RB](https://ftnfantasy.com/nfl/2025-slot-wide-stats-for-te-rb-trey-mcbride-cool)

### Inferences
- Because no public class exists, the sim cannot calibrate option usage directly. The calibration path from the earlier report still stands: tune conversion frequency so that the post-conversion route mix matches the measured NGS route shares.
- The 1.5–2 s read window (2009, Low) is consistent with the earlier report's step-5 commit and step-7 break. It can serve as a sanity bound on quarterback release time for short option routes.
- Slot share (~37%+ of WR routes) and TE/RB slot targets (~1,800–2,000 per season) give an upper bound on the population eligible for the `OPTION_SHORT` rule.

### Gaps
- No public share of routes or dropbacks that are option, choice or sit routes, for any season 2018–2026. It sits in SIS, PFF or TruMedia charting behind paywalls, if those companies chart it at all.
- No public split of option-route outcomes into in, out and sit.
- No current list of option-route usage by position (slot WR vs TE vs RB).

## How often receivers and QBs misread conversions

### Takeaway
No league-wide miscommunication or wrong-route rate is published. The best public numbers are QB-level PFF fault splits. In those, around 34–39% of a quarterback's interceptions are charted as his fault. Miscommunication, receivers stopping routes and drops are lumped together.

### Cited Findings
- **Joe Burrow:** 12 of 35 interceptions (34.3%) were charted as his fault. **Seven came from a combination of miscommunication, receivers stopping their routes and dropped passes**, a combined bucket that PFF does not split. Sixteen were defense-forced. The window is "the past seven seasons, postseason included". Reliability: Medium (fetched, but the categories are lumped). — [PFF, unlucky interceptions](https://www.pff.com/news/nfl-unlucky-interceptions-joe-burrow-dak-prescott)
- Other quarterbacks in the same article:
  - Justin Herbert: 13 of 35 interceptions QB-fault (37.1%), with three from drops. That section says "past three seasons", which conflicts with the article's seven-season window.
  - Mac Jones: 38.5% QB-fault.
  - Dak Prescott: nine interceptions since 2016 came off drops, tied for most in the NFL.
  
  Reliability: Medium. — [PFF](https://www.pff.com/news/nfl-unlucky-interceptions-joe-burrow-dak-prescott)
- PFF's non-QB-fault bucket is described as "dropped pass, receiver slipped, etc." The article does not say whether wrong routes or tips fall in it. Reliability: Medium. — [PFF](https://www.pff.com/news/nfl-unlucky-interceptions-joe-burrow-dak-prescott)
- Sports Illustrated (2015) said that across "all 400-plus picks thrown over an entire NFL season … barely half were the explicit fault of the quarterback". The rest trace to poorly run routes and miscommunication, among other causes. Reliability: Low (2015, an unquantified film-review claim). — [SI Vault, "Bone pick"](https://vault.si.com/vault/2015/10/19/bone-pick)
- Matt Leinart (former QB, media) claimed that half of all interceptions are not on the quarterback. Reliability: Low (opinion, syndicated). — [KUTV](https://kutv.com/sports/throwbacks/matt-leinart-says-half-of-ints-are-not-qbs-fault)

### Inferences
- The two measured-ish bounds disagree: PFF league-wide says about 1/3 of interceptions are non-turnover-worthy (earlier report), while the SI and Leinart claims put it at about 1/2. Use PFF's 1/3 as the tuning anchor. The QB-level 34–39% QB-fault rates suggest some quarterbacks run well above it, around 60%+ non-fault.
- In Burrow's case, miscommunication, route-stopping and drops together made 7 of 35 interceptions (20%). Drops alone probably take a meaningful slice of that. That is consistent with the earlier report's estimate that conversion disagreements cause about 5–15% of interceptions, and does not contradict it.

### Gaps
- No public count of interceptions or incompletions charted specifically as "miscommunication" or "wrong route", league-wide or by season. PFF charts miscommunication as an incompletion type, but publishes no rate.
- No data on misread rates by experience or pair familiarity.

## Success by coverage: man vs zone, and by technique (inside leverage, press, off)

### Takeaway
No published success-by-coverage figures exist for option routes. The new public numbers are general: PFF's 2023 study details (the average man/zone swing per route, the whip route, league seam and go open rates, open-window YAC, the definition of "open") and player-level yards per route run vs man and zone. None of it is broken down by defender leverage.

### Cited Findings
- **PFF 2023 open-rate study, additional details** (regular season, min. 50 routes for the man/zone table). Reliability: High. — [PFF route concept and separation study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
  - Definition: "open" means outside a coverage defender's arm's length, with at least one step of separation, within the route's proper timing.
  - The table excludes routes with open rates above 90%: screens, quick outs, leaks, flares, pivots and outs (as listed).
  - Whip (in-breaking) route: **57.7% open vs man, 65.6% vs zone (+7.9 vs zone)**. Seam: 42.4% vs man, 26.9% vs zone.
  - Overall to man: corner 27.5% → 43.5% (+16.0); hitch 54.6% → 46.8% (−7.8); slant +1.2 vs man.
  - **The average route's open rate moves ±5.7 points against man and ±2.4 points against zone**, relative to its overall rate.
  - League-wide open rate: seam 29.7%, go 26.1%.
  - In open vs tight windows (since 2020), YAC per reception is 5.4 vs 2.3.
  - Team share of attempts to open windows: Chiefs 88.7%, Ravens 85.7%, Lions 85.0%, 49ers 84.3%. Slant open rate ran from 74% (Jaguars) down to 45.1% (Falcons).
- **Player yards per route run vs man and zone (2021 regular season, PFF):**
  - Kupp: 4.33 vs man, 2.73 vs zone. He lined up inside on 65.5% of snaps.
  - Chase 3.38 vs man; Jefferson 3.30 vs man and 2.72 vs zone.
  - Deebo Samuel: 3.62 vs zone. Davante Adams: 2.83 vs zone.
  - Diggs led the league with 59 targets against man. 24 receivers had more than 59 targets against zone, and Kupp had 96.
  
  Reliability: High (fetched), player-level. — [PFF, best receivers vs man and zone](https://www.pff.com/news/nfl-best-receivers-vs-man-and-zone-coverages)
- **2024–2025 player examples vs man:**
  - A.J. Brown: 4.31 YPRR vs man in 2024 (TruMedia, min. 275 routes).
  - Puka Nacua: 5.29 YPRR vs man when aligned wide.
  - Jaxon Smith-Njigba (2025): 21 of 26 man targets for 377 yards and 4 TD, with a league-high 4.28 YPRR vs man (as of Week 17).
  
  Reliability: Medium-Low (search snippets, not fetched). — [AP via KIRO7](https://www.kiro7.com/news/national/stat-fantasy/T4ZFYPLKA4FGZKNVV755SYPYTU/); [PFF Week 17 2025 WR rankings](https://www.pff.com/news/nfl-wide-receiver-rankings-week-17-2025)
- Coaching description of the option against zone: the receiver reads whether the flat is "open" or "closed". A "closed" flat means a Cover 2 or cloud corner, so he does not break out. Reliability: Low (snippet, coaching). — [X&O Labs, Freund](https://www.xandolabs.com/?p=19257)

### Inferences
- The ±5.7 vs ±2.4 point swing means coverage type matters more than twice as much against man as against zone. That is the setting an option route exploits, since it converts to whichever branch is open. A sim check: option routes should gain most of their edge over fixed routes in man coverage.
- Whip (an in-breaking route with an outside fake, close kin to the slot option) opens more against zone (65.6%) than man (57.7%). So even the man-beater family of short in-breakers finds zone voids more often. This supports giving the `OPTION_SHORT` sit-vs-zone branch a high base open rate.
- Elite slot and option-type receivers produce 4+ YPRR vs man against roughly 2.7 vs zone (Kupp 2021). That supports a large man/zone ratings effect for top route runners.

### Gaps
- No public open rate, YPRR, success rate or separation for option or choice routes, overall or split by man/zone.
- No public split of route success by defender leverage (inside vs outside) or by off coverage, for any route.
- No public outcomes for specific conversion pairings (fade vs press, hitch vs off, sit vs zone).

## Route-level success-by-coverage tables from public analytics sites

### Takeaway
The only public route-by-coverage table remains PFF's 2023 open-rate study: four routes vs man and zone, plus a press split. Everything else (SIS, ESPN/NGS, FTN, TruMedia route-by-coverage tables) is paywalled or only partly visible. Big Data Bowl write-ups classify routes and measure separation, but publish no option-route success tables.

### Cited Findings
- PFF 2023 man/zone open-rate table (min. 50 routes): hitch 46.8/57.3, whip 57.7/65.6, seam 42.4/26.9, corner 43.5/22.1 (man/zone %). Reliability: High. — [PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- 2019 Big Data Bowl winner (Sterken): a CNN ("RouteNet") classified about 35,000 receiver traces and scored route combinations by win probability added. No option class. Reliability: Medium (snippet of the official PDF). — [NFL Ops, Sterken](https://operations.nfl.com/media/3671/big-data-bowl-sterken.pdf)
- Other Big Data Bowl entries (SFU clustering, a convex-hull separation finalist) built route-combination separation analyses. A 2026 student write-up warned that separation "may not be the definitive metric" depending on man vs zone assignment. Reliability: Medium-Low (snippets). — [NFL Ops, SFU](https://operations.nfl.com/media/3670/big-data-bowl-sfu.pdf); [Data School](https://www.thedataschool.co.uk/james-gastaldello/dashboard-week-day-4-62)
- SIS 2019 college yards per target by route (best performers, for scale): curl 16.5 (Lamb), out 11.9 (White), slant 16.2 (Jennings), post 27.7 (Campbell), corner 16.3 (Duvernay), vertical 34.0 (Higgins). The NCAA average yards per reception on slants was just over 13. Reliability: High (fetched), but college leaders, not league means. — [SIS](https://www.sportsinfosolutions.com/?p=1277)
- An unsourced coaching-site claim that option routes average "~15 yards per attempt" should not be used: it gives no sample or method. Reliability: Low. — [Football Nation USA](https://www.footballnationusa.com/post/what-is-an-option-route-in-football)

### Inferences
- For calibration, treat the PFF four-route table plus the ±5.7/±2.4 average swing as the only route-by-coverage anchors. Option-route outcomes should emerge from whichever converted route results, rather than being tuned as their own class.

### Gaps
- SIS, FTN, TruMedia and NGS route-by-coverage tables exist commercially, but were not visible in public pages.
- No MIT Sloan paper on option or choice routes turned up in these searches. One was not specifically ruled out by a Sloan-site search.
- Public Big Data Bowl write-ups (2019–2026) found here do not isolate option or choice routes.
