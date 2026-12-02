# Route conversions and coverage-technique matchups: frequency and measured outcomes

Scope note: the existing report `E:\football\reports\NFL man coverage technique.md` already holds the press definition (NGS: under 3 yd cushion), press rates by team and corner, StatsBomb's 1.5 s press depth figure, the 6.1 yd average cushion and the NGS separation-by-route numbers. Those are not repeated here except where a new split is added. Overall finding: **public data on option-route frequency, miscommunication interceptions and route-by-technique outcomes is very thin.** PFF and NGS chart these internally but publish only fragments. Much of what a sim needs here must be estimated and labelled as such.

## Q1. How often are option/choice routes run or routes converted?

### Takeaway
I found no public figure for the share of routes or targets that are option or choice routes, or for how often converted routes break each way. The NGS route-recognition model does not have an option class at all. The only usable material is qualitative system descriptions, mainly of the Brady/McDaniels Patriots.

### Cited Findings
- NGS route recognition (trained on all 2018–19 pass plays, over 100,000 WR routes) classifies 10 wideout routes (screen, flat, slant, crossing, out, in, hitch, corner, post, go) and 5 backfield routes. **Option routes are not a class.** A converted route is recorded as whatever shape it ended up as — [NFL.com NGS route model](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- NGS wideout route mix, 2018–19 league average (route share / target rate / air yards per target): go 22.3% / 10.8% / 23.7; hitch 18.3% / 20.1% / 7.7; crossing 11.6% / 24.8% / 7.3; out 10.1% / 27.8% / 8.3; in 8.9% / 16.9% / 10.4; post 7.8% / 15.0% / 21.3; flat 6.8% / 17.9% / 1.7; slant 6.2% / 25.2% / 6.0; corner 4.5% / 14.6% / 21.0; WR screen 3.4% / 40.7% / -2.3. This is a baseline the end-state route distribution (after conversions) should match — [NFL.com NGS](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- PFF most-targeted routes 2021–25 (targets): hitch 12,543; out 9,798; crossing 8,537; backfield flare 6,387; flat 5,718; comeback only 471 (24th) — [PFF route analysis](https://www.pff.com/news/nfl-route-analysis-the-most-and-least-effective-routes-over-the-last-five-years)
- PFF slot vs outside route shares (older, about 2015–16): slot receivers ran crossing routes on 16.5% of routes vs 8.4% for outside receivers — [Steelers Depot summarising PFF](https://steelersdepot.com/2016/07/pff-highlights-rise-slot-receiver-past-decade/) (secondary, old)
- Qualitative, Patriots: the slot receiver (#2) on an option route reads the slot defender's leverage and breaks out or in, and the QB makes the same read against man or zone — [Medium, hpwestfootball](https://medium.com/@hpwestfootball/the-new-england-patriots-offensive-scheme-explained-slot-receivers-option-routes-397bc2f82cf8) (blog, unquantified)
- Qualitative, Patriots (2018 breakdown): against Cover 2 the slot/TE option route was a favourite call; against Cover 3 the offense tended to throw seams, comebacks and hitches — same source (blog)
- ESPN described the Super Bowl LI-era Patriots offense as built on option routes, with different option rules on dropback and play-action passes — [ESPN, Patriots go plays](https://africa.espn.com/nfl/story/_/id/18609488/illustrating-new-england-patriots-go-plays-josh-mcdaniels-super-bowl-li-2016-nfl-playoffs) (qualitative)

### Inferences
- No measured option-route rate exists publicly. Any sim value is a design estimate. A defensible approach is to make option routes a play-design attribute: common in Erhardt-Perkins/Patriots-style systems (slot and TE option on many dropbacks), rare in Shanahan-style systems that use fixed routes and play action. That split is my inference from the qualitative sources, not a measured rate.
- Because NGS records the final shape, the post-conversion route mix should still land close to the NGS table above (hitch and out heavy on targets, go heavy on routes run).

### Gaps
- Option-route share of routes or targets, by team or system: not published (PFF and NGS do not expose it).
- Break-direction split on option routes (in vs out vs sit): no data found.
- Rate of sight adjustments and hot conversions (for example, go converted to a hitch against off coverage, or slant converted on a blitz): no data found.

## Q2. Outcomes by coverage technique and route

### Takeaway
The best public splits are PFF's 2023 open rates (route by man vs zone, and press vs non-press) and the NGS route EPA table. No source gives completion, yards or EPA for specific route-by-technique pairs (fade vs press, hitch vs off, comeback vs bail, route vs cloud corner). Those must be built from separation logic.

### Cited Findings
- **NGS production by route, 2018–19 (EPA per target / catch rate / CROE):** post +0.48 / 51.2% / +1.9%; corner +0.43 / 45.0% / +1.4%; in +0.31 / 62.0% / -0.8%; crossing +0.27 / 69.0% / -0.7%; slant +0.26 / 67.4% / -2.4%; out +0.25 / 67.4% / +2.1%; go +0.19 / 34.1% / -2.1%; hitch +0.15 / 69.3% / +1.4%; flat +0.07 / 79.7% / -0.2%; WR screen -0.08 / 90.0% / +1.5% — [NFL.com NGS](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- Go routes outside the numbers: +0.13 EPA/target; inside the numbers: +0.42. Outside go targets were four times as common — [NFL.com NGS](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- **PFF open rate by route, man vs zone (2023):** corner 43.5% vs man, 22.1% vs zone (27.5% overall); hitch 46.8% vs man, 57.3% vs zone (54.6% overall); seam 42.4% vs man, 26.9% vs zone; whip 57.7% vs man, 65.6% vs zone; slant 63.9% vs man (best route vs man; about 62.7% overall, derived). The average route-to-route spread was ±5.7 points vs man and ±2.4 vs zone — [PFF route & separation study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- Note the seam row is internally odd (higher open rate vs man than zone, yet the article's difference column says seam is -15.6 vs zone). Treat seam figures with caution — same source
- Corner routes were targeted on 18.4% of snaps vs man and 10.8% vs zone — same source
- **Press vs non-press open rate (2023):** 33.2% vs 62.2%. Only seam, post and crossing routes had a positive average separation grade against press — same source. (The press open-rate pair is already in the man-coverage report; the route detail is new.)
- League open-window vs tight-window passing since 2020: EPA/dropback 0.35 vs -0.41; completion 77.9% vs 24.5%; YAC 5.4 vs 2.3 — same source
- League average open rates: go 26.1%, seam 29.7% — same source
- PFF 2021–25 route outcomes: go 29.4% completion, 33.9 yards per completion, over a quarter of completions are TDs, 36.4% contested catch rate (third behind back-shoulder and end-zone fade); comeback 51.6% completion, passer rating 67.1 (lowest of any route), time to throw over 3.0 s; wheel 43.0% caught; crossers 15.8% contested catch rate, 483 TDs and 299 INTs (most of any route) — [PFF route analysis](https://www.pff.com/news/nfl-route-analysis-the-most-and-least-effective-routes-over-the-last-five-years)
- PFF drop rates by route, 2021–25: backfield wheel 10.9%, stick-nod 10.0%, slant 9.6%, go 9.5%, comeback 9.3%, out 4.8% — same source
- Cover 3 vs the over (deep crosser) route: 72% completion, over 10 yards per attempt, 112.3 passer rating on 435 dropbacks (PFF, published Aug 2021; seasons not stated) — [PFF Coverage Beaters](https://www.pff.com/news/nfl-coverage-beaters-top-route-attack-nfl-coverages)
- Fades: an unofficial count of 2021–22 data found 61 of 125 end-zone fades caught (48.8%) vs 28 of 94 (29.8%) on other go targets. This is fades vs go routes, not vs press — [GitHub issue, sunday-personnel](https://github.com/MPags02/sunday-personnel/issues/37) (unofficial, small sample)
- Receivers vs press: in 2016, Michael Thomas caught 76.0% (38/50) of targets against press and Adam Thielen 79.2% — [ESPN](https://www.espn.com/blog/new-orleans-saints/post/_/id/32063/how-saints-michael-thomas-lives-up-to-cant-guard-mike-reputation) (elite-receiver outliers, small samples)
- Man vs zone at the team level: since 2018, zone allowed 10.4% less EPA per play and 22.8% less WPA per play than man — [Squarespace blog, man vs zone](https://sphere-violet-aj87.squarespace.com/blog/man-vs-zone-defense-which-one-is-most-efficient-against-passing-plays) (unattributed blog; low confidence)
- A Big Data Bowl 2026 write-up reports man coverage allowed 2.16 yd separation vs 3.41 for zone, but higher EPA per completion (0.345 vs 0.111) — [Medium, BDB 2026](https://medium.com/@shambhaviadhikari/nfl-big-data-bowl-2026-e94a31980429) (single student analysis; unverified)
- Sumer Sports: man coverage is used more on high-leverage plays, and outcomes on man plays have a wider spread than on zone plays — [SumerSports](https://sumersports.com/the-zone/examining-wide-receiver-metrics/)

### Inferences
- Tuning targets the sim can hit: press roughly halves the open rate (62% to 33%). Vertical and crossing stems are the routes that still separate against press, which supports fade, seam and post as press-beaters and hitch, out and comeback as weak against press.
- Hitches do best against zone and off coverage (57% open vs zone, 47% vs man); corners do best against man (44% vs 22%). This fits "hitch vs off/zone" and "corner vs man, or vs a squatting Cover 2 corner" as the conversion logic.
- Comebacks have the worst passer rating of any route (67.1) despite good separation quality. In a sim, a comeback against bail/Cover 3 should be a long-developing, lower-value throw, not an automatic win.
- Man coverage should produce a wider outcome spread (fewer completions, more explosives when beaten) than zone.

### Gaps
- No published numbers for: fade vs press, hitch vs off, comeback vs bail, routes vs a Cover 2 cloud/squat corner, or route EPA split by coverage family (Cover 1/2/3/4). CoverageIQ (statrankings.com) has per-coverage route tables for 2025, but its numbers were not retrievable as text.
- No completion, yards or EPA split by corner leverage (inside vs outside shade) at the break.

## Q3. Interceptions and incompletions from miscommunication or wrong routes

### Takeaway
PFF charts miscommunication as an incompletion type, but no public article gives its rate. The best available bound: about one-third of NFL interceptions (2016–25) came on throws PFF did not grade as turnover-worthy. Miscommunication is one of several causes inside that third.

### Cited Findings
- PFF 2016–25: 1,441 interceptions came on non-turnover-worthy throws, described as about one in three of all INTs. Turnover-worthy throws are 3.08% of attempts and 49.09% of them are intercepted; non-turnover-worthy throws are intercepted 0.79% of the time. Receiver-drop INTs: 2.99% (denominator unclear) — [PFF, hidden story behind QB interceptions](https://www.pff.com/news/nfl-hidden-story-behind-quarterback-interceptions)
- Burrow example: of 35 career INTs, 12 were charted as his fault. Seven were tied to a mix of miscommunication, receivers stopping routes and drops (combined, not separated) — [PFF, unlucky interceptions](https://www.pff.com/news/nfl-unlucky-interceptions-joe-burrow-dak-prescott) (search snippet; paywalled)
- QB-fault INT shares: Herbert 37.1%, Mac Jones 38.5% (career, among the lowest) — same source (snippet)
- PFF's incompletion taxonomy (2015 article, 2014 season) puts "miscommunication" and Hail Marys in an "other" bucket, separate from on-target (receiver-fault: drops, falls, bad routes), off-target and defense-forced incompletions. No rate is published. 2014 league averages: passes defensed 6.0% of attempts, drops 5.6%, throwaways 3.6% — [PFF, why not all passes are completions](https://www.pff.com/why-not-all-passes-are-completions/) (old, 2014)
- Opinion estimate: barely half of 400-plus season INTs are explicitly the QB's fault, with the rest partly from poorly run routes and miscommunication — [SI Vault 2015](https://vault.si.com/vault/2015/10/19/bone-pick) (single writer's estimate, not charted)

### Inferences
- With about 1 in 3 INTs not QB-fault, and tips, drops, Hail Marys and defensive plays sharing that third, miscommunication or wrong-route INTs are plausibly **about 5–15% of all interceptions**. This is my estimate, not a measured figure. With roughly 2.2–2.5% league INT rate, that implies about 0.1–0.35% of attempts. Any sim "wrong read on an option route" mechanic should stay inside this envelope.

### Gaps
- No public league-wide miscommunication incompletion or INT rate (PFF and FTN chart it behind paywalls).
- No data linking miscommunication to option routes specifically.

## Q4. Cushion, alignment and route choice

### Takeaway
Beyond what the man-coverage report already holds (NGS press under 3 yd; average cushion about 6.1 yd; slot cushions deeper), I found no public data relating cushion to which route was run or converted. Bail and squat depths are coaching figures, not tracking figures.

### Cited Findings
- NGS defines press as under 3 yards of cushion pre-snap — [ESPN, M. Thomas](https://www.espn.com/blog/new-orleans-saints/post/_/id/32063/how-saints-michael-thomas-lives-up-to-cant-guard-mike-reputation); also in the existing report
- An NGS trends page lists press at about 50% of defensive looks, with no season or sample stated — [NFL Next Gen Trends](https://www.nfl.com/stats/ngs/trends) (unclear definition; treat cautiously; the existing report's 30–50% of outside-corner snaps is better grounded)
- A.J. Brown vs press (2024): 37.3% target rate and 3.5 yards per route run — [Fox Sports NGS](https://www.foxsports.com/stories/nfl/ten-best-next-gen-stats-know-about-super-bowl-lix) (already in the existing report)
- A Big Data Bowl finalist's man/zone classifier was 77% accurate. Its top features were CB-to-WR distance, defender speed and whether the CB was looking at the WR or the QB — [Michael Morris, BDB 2021 finalist review](https://michael-morris.us/2021/03/big-data-bowl.en-us/)

### Inferences
- Cushion is the main pre-snap tell that coverage models use, so a sim receiver or QB converting routes off cushion (under 3 yd: fade/back-shoulder/slant; 7+ yd: hitch/quick out) is consistent with how analysts read coverage. The thresholds are coaching convention, not measured conversion triggers.

### Gaps
- No tracking study ties cushion depth to route chosen or converted, or gives typical bail/squat depths.

## Q5. Public analytics on route recognition and separation by technique

### Takeaway
Route recognition from tracking data is well established (NGS's model; several Big Data Bowl 2019 entries). Studies of separation by technique are limited to press vs non-press (StatsBomb, PFF), which the existing report already covers. No public study classifies corner technique (bail, squat, cloud) from tracking data.

### Cited Findings
- NGS route model: separation at the target is post 2.4 yd, corner 2.3, go 1.8. Time to throw caps 4.6 s for WR routes, and 4.4 s was the 75th percentile of time to throw in 2018–19 — [NFL.com NGS](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- 2019 Big Data Bowl entries: model-based functional-data clustering of routes; about 35,000 hand-labelled routes used to train a CNN; another found 12 route clusters worked best — [NFL Ops BDB, SFU](https://operations.nfl.com/media/3670/big-data-bowl-sfu.pdf); [Sterken](https://operations.nfl.com/media/3671/big-data-bowl-sterken.pdf); [Syracuse Falk](https://falk.syr.edu/sport-analytics/2019/01/02/big-data-bowl/)
- "NFL Ghosts" (arXiv 2024) evaluates defender positioning with conditional density estimation. Ghost-defender work shows corners over-committing inside give up outside completions (play-level example) — [arXiv 2406.17220](https://arxiv.org/pdf/2406.17220); [tothemean](https://tothemean.com/2021/02/21/nfl-ghost-defenders.html)
- PFF: receivers' ability vs man and vs zone has little crossover. Man-beaters can be identified more reliably than zone-beaters — [PFF route & separation study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses) (per search snippet)

### Inferences
- A separate "vs man" receiver skill (release and route-running) that matters more than any "vs zone" skill is supported by PFF's finding that man-beating is the more stable, distinguishing trait.

### Gaps
- No public tracking study of bail, squat or cloud technique outcomes, or of leverage at the break versus completion probability. The Big Data Bowl 2026/2027 datasets on Kaggle could support such a study, but no published result was found.
