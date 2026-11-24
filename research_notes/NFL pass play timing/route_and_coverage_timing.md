# NFL route timing and coverage reaction after the snap

Scope note: NFL unless labelled. "Measured" = tracking/charting data; "Coaching" = rules of thumb from coaching material (not measured). About 18 tool calls were used. Several things the brief asked for (separation-vs-time curves by route, defender break reaction times, ESPN Route Win Rate league tables) could not be found in public sources; see the Gaps sections.

## 1. Route timing: stem depths, time to the break, drop matched to route

### Takeaway
Public measured data gives no snap-to-break time for each route. What exists is coaching guidance: the 3-step game (shotgun 1-step) throws at about 1.3-1.5 s to routes breaking at about 5 yd; the 5-step game throws at about 1.8-2.5 s to 10-12 yd routes; the 7-step game goes to deep comebacks (about 20 yd) and go routes thrown to a spot. Measured NFL anchors: league average time to throw is 2.80 s (2023), most passes come out 2-3 s after the snap, and the NGS route classifier caps routes at 4.6 s (WR) and 4.0 s (backfield).

### Cited Findings
**Measured (NFL)**
- League-average time to throw: 2.80 s in 2023 — [RotoBaller NGS review 2023](https://www.rotoballer.com/next-gen-stats-review-2023-quarterbacks/1342687) (via search summary)
- "Most passes" are thrown 2-3 s after the snap. Completion odds drop significantly after 3 s (NGS CP model, 2016-18 data) — [NFL.com NGS Completion Probability](https://www.nfl.com/news/next-gen-stats-introduction-to-completion-probability-0ap3000000964655)
- NGS Route Recognition caps routes at 4.6 s after the snap for wideouts and 4.0 s for backfield routes. The 75th-percentile time to throw over 2018-19 was 4.4 s. WR screens averaged 1.6 s to throw (2018-19) — [NFL.com NGS Route Recognition](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- PFF drop-depth bands: 4-6 yd = 3-step game (1 step from shotgun); 7-8 yd = 5-step (3 from gun); 9+ yd = 7-step — [PFF QBs in Focus: Drop-back depth](https://www.pff.com/news/qbs-in-focus-drop-back-depth) (via search summary)
- SIS 2018-19, under centre: average throw depth 8.3 yd off a 3-step drop, 11.5 yd off a 5-step and 13.3 yd off a 7-step. Pressure rates were 30% / 40% / 43% — [Sharp Football Analysis: how drop depth affects QBs](https://www.sharpfootballanalysis.com/analysis/how-drop-depth-affects-our-view-of-quarterbacks/amp/) (via search summary)
- Air yards per target by WR route (2018-19 NGS): go 23.7, post 21.3, corner 21.0, in 10.4, out 8.3, hitch 7.7, crossing 7.3, slant 6.0, flat 1.7, WR screen -2.3. These act as a proxy for catch depth by route — [NFL.com Route Recognition](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- WR route mix (share of routes run, 2018-19): go 22.3%, hitch 18.3%, crossing 11.6%, out 10.1%, in 8.9%, post 7.8%, flat 6.8%, slant 6.2%, corner 4.5%, WR screen 3.4% — [NFL.com Route Recognition](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)

**Coaching rules of thumb (not measured)**
- Bill Walsh 49ers notes:
  - 3-step drop: the receiver takes about 5 steps. The QB throws the quick out after three quick steps. Hitch: receiver takes 3 big + 2 small steps, then turns back. Slant: receiver breaks after 5-7 steps.
  - 5-step drop: routes at 10-12 yd (square-out on 5 quick receiver steps; square-in, flanker post and curl thrown on 5 big QB steps + hitch, "on time").
  - 7-step drop: go route thrown to a spot after a 7-step + hitch. Deep comeback: receiver runs 20 yd full speed, plants and comes back; the QB releases as the receiver plants.
  - Commenters on the post add: hitch 5-6 yd upfield, quick out breaks at about 5 yd, and a 5-step drop ends about 7 yd deep.
  - [Smart Football: Bill Walsh's 49ers notes on dropback passing](http://smartfootball.blogspot.com/2009/04/bill-walshs-49ers-notes-on-dropback.html)
- Coaching forum timings: 3-step throw at about 1.3 s (5-yd out, receiver breaking at about 1.5 s; hitch release about 1.3 s). 5-step throw at about 1.8 s against a 10-yd out. Another guide targets 1.5 s (3-step) and 2.5 s (5-step). On a timing route the receiver takes at least 2 more steps than the QB — [jcfb forum: QB/receiver timing](https://jcfb.forums.net/thread/18303/qb-receiver-timing-rhythm); [jcfb: 3 step dropback pass offense](https://jcfb.forums.net/thread/16356/3-step-dropback-pass-offense) (via search summary; forum-level sources, mostly high school/college context)
- Slant breaks after about 3 steps at 4-5 yd. Hitch is 5-6 yd, plant, turn back. Both are thrown on rhythm as the QB's last step lands — [Flagsketch slant guide](https://flagsketch.com/strategy/coaching-guides/slant-route/); [playbookgamer quick-pass guide](https://playbookgamer.com/quick-pass-screen-concepts-guide/) (low-authority, via search summary)
- A 5-step drop is used for timed, quick intermediate routes. The QB should start his throwing motion by the time his 5th step lands — [Human Kinetics: five- and seven-step drops](https://us.humankinetics.com/blogs/excerpt/five-and-seven-step-drops); [Viqtory Sports 3/5/7 drops](https://www.viqtorysports.com/3-5-7-step-drops/) (via search summary)

### Inferences
- A workable sim timetable (an inference from the figures above, not a measured table):
  - Quick game (slant, hitch, quick out, flat), break at 4-6 yd: break about 1.0-1.5 s, throw 1.2-1.6 s.
  - Intermediate (out, dig, curl), break at 10-12 yd: break about 1.8-2.3 s, throw 2.0-2.6 s.
  - Deep breaking routes (comeback, corner, post), break at 15-20 yd: break about 2.5-3.0 s, throw about 2.6-3.2 s.
  - Go/seam: no break; thrown to a spot about 2.5-3.0 s.
  - The 2.8 s league time to throw falls in the intermediate band. Throws after 3 s lose completion probability.
- WR sprint speeds of about 8-9 yd/s after the release make about 1.1-1.5 s to 5 yd (accelerating) and about 2.0-2.3 s to 12 yd plausible. This is derived, not sourced; check it against the sim's own speed model.

### Gaps
- No public NFL tracking table of snap-to-break time or break depth by route type. NGS has the data but does not publish it. Drag/shallow, wheel and swing timing were not found in any source.
- The coaching seconds come from forums and youth/HS-oriented sources and are not NFL-validated.

## 2. Separation: at throw, at catch, over time, share "open"

### Takeaway
The main measured anchors:
- NGS average separation (at catch/incompletion) runs about 2.3-2.4 yd on targeted post/corner routes and 1.8 yd on go routes (2018-19).
- PFF charting (2023): about 63% of slants are "open" (one step or more), versus about 30% of seams and 26% of go routes. Open rate vs press is 33% against 62% without press.
- Short-area separation windows (2+ yd for 0.3 s or longer, within 10 yd) appear on 93% of WR routes vs zone against 68% vs man (2021 BDB data).
- After the throw, separation to the nearest defender falls from about 3.4 yd at release to about 1.5 yd 2 s later (BDB 2026 write-up).

### Cited Findings
**Measured**
- NGS definition: average separation = distance between the receiver and the nearest defender at the catch or incompletion — [Wikipedia: Next Gen Stats](https://en.wikipedia.org/wiki/Next_Gen_Stats); [4for4 Understanding NGS](https://www.4for4.com/2020/preseason/understanding-nfl-next-gen-stats)
- Average separation on targeted routes (2018-19 NGS): post 2.4 yd, corner 2.3 yd, go 1.8 yd — [NFL.com Route Recognition](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- NGS CP doc (2018): "most passes" have under 4 yd of target separation. Example: Rodgers to Allison, 2.1 yd of separation at release fell to 0.9 yd at catch on a 60.3-yd air throw — [NFL.com NGS Completion Probability](https://www.nfl.com/news/next-gen-stats-introduction-to-completion-probability-0ap3000000964655)
- PFF definition of "open" (2023 charting): outside arm's length, at least one step of separation, at the route's proper timing.
  - League open rates by route: slant about 62.7% (highest among non-gimme routes), corner 27.5%, hitch 54.6%, seam 29.7%, go 26.1%. Screens, quick outs, jet/ghost leaks and backfield flares/pivots/outs were all over 90% open and excluded.
  - Comeback had the highest separation grade among downfield routes.
  - Open vs press 33.2%; not pressed 62.2%.
  - [PFF route concept and separation study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- Man vs zone open rates (PFF 2023):
  - Slant vs man 63.9%.
  - Corner: man 43.5% vs zone 22.1%.
  - Hitch: man 46.8% vs zone 57.3%.
  - Whip: man 57.7% vs zone 65.6%.
  - Seam: man 42.4% vs zone 26.9%.
  - Average route swing ±5.7 pts vs man, ±2.4 vs zone.
  - Corner routes are targeted on 18.4% of snaps vs man and 10.8% vs zone.
  - [PFF study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- Team open-window throw rates, 2023 (share of attempts to an open receiver): Chiefs 88.7% (1st), Ravens 85.7%, Lions 85.0%, 49ers 84.3% (8th) — [PFF study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- BDB-based student project (2021 season wks 1-8, 5,436 short passes, PFF coverage labels).
  - A "separation window" means 2+ yd from every defender, 0-10 yd past the LOS, held 0.3 s or longer, before the QB's median short-pass release time.
  - The window occurred on 93% of resolved WR routes vs zone (8,744/9,733) and 68% vs man (2,955/4,035). Bounds: zone 83-94%, man 50-77%.
  - Zone stays above man at 1.5 / 2.0 / 2.5 yd thresholds.
  - [GitHub beat-the-clock-nfl](https://github.com/rahul0311/beat-the-clock-nfl) (non-peer-reviewed)
- ESPN Open Score (Seth Walder, 2022) measures openness 0.2 s before release. Inputs/benchmarks: route type, route depth, coverage, alignment, sideline distance, time after snap, down/distance, play action. Scale 0-99, 50 ≈ league average. Year-to-year correlation 0.61 — [ESPN receiver tracking metrics](https://global.espn.com/nfl/story/_/id/34649390/espn-receiver-tracking-metrics-how-new-nfl-stats-work-open-catch-yac-scores)
- Coverage type is hard to read at the snap. Man/zone classification probabilities "change substantially" from the snap to a few seconds of burn-in — [arXiv 1906.11373](https://arxiv.org/pdf/1906.11373)

### Inferences
- Short and quick in/out-breaking routes against zone are open about 90% of the time in the short area. Deep vertical routes (go/seam) are "open" only about 26-30% of the time. A sim that makes go routes open more than about a third of the time vs typical coverage is likely too generous.
- Man coverage hurts hitches and whips (zone-beaters) and helps corner/seam/slant (man-beaters, through leverage breaks). The sim's coverage AI should produce this sign pattern.
- Separation at catch is smaller than at throw by roughly 1-2 yd on deep balls (Rodgers example 2.1 → 0.9; BDB decay 3.4 → 1.5 over 2 s of flight). Closing over the flight scales with air time.

### Gaps
- No published league curve of separation vs time since the snap (when it peaks), overall or by man/zone. NGS and BDB data allow it, but no public analysis was found.
- No league-wide NGS separation-by-route table beyond post/corner/go. League average NGS separation at catch (about 2.8-3.0 yd in my recollection) was not confirmed by a source in this session, so do not use it unverified.
- ESPN "Route Win Rate" league numbers were not found. ESPN's public receiver metric is Open Score; per-route Open Score breakdowns are not published.

## 3. Defender reaction and closing on the ball

### Takeaway
Hard measured reaction times (defender break latency after release) were not found publicly. The available anchors: ESPN times Open Score at 0.2 s before release because defenders break on the QB's shoulders; nearest-defender distance shrinks on average from about 3.4 yd at release to about 1.5 yd 2 s into the flight; tight-window (<1 yd) throws complete about 32% (2023, partial season).

### Cited Findings
- ESPN chose 0.2 s before release as the openness moment because defenders read the QB's shoulders and break as he releases — [ESPN receiver tracking metrics](https://global.espn.com/nfl/story/_/id/34649390/espn-receiver-tracking-metrics-how-new-nfl-stats-work-open-catch-yac-scores)
- BDB 2026 write-up (post-throw tracking, 10 Hz): separation at frame 1 (throw) averaged 3.42 yd and fell to 1.51 yd by frame 20 (about 2.0 s later). Not split by coverage — [Medium: NFL Big Data Bowl 2026, quantifying separation, reaction time](https://medium.com/@shambhaviadhikari/nfl-big-data-bowl-2026-e94a31980429) (via search summary; non-peer-reviewed)
- NGS "tight window" = defender within 1 yd of the receiver at completion/incompletion. "Aggressiveness" is the share of attempts into tight windows — [CRAN nflreadr NGS dictionary](https://cran.r-project.org/web/packages/nflreadr/vignettes/dictionary_nextgen_stats.html); [Detroit News, Dec 2023](https://www.detroitnews.com/story/sports/nfl/lions/2023/12/20/lions-goff-posting-league-leading-eye-opening-numbers-when-making-tight-window-throws/71986496007/)
- Tight-window throws (<1 yd), 2023 through mid-December: league 32.1% completion, 39.6 passer rating. Leader Goff 47.7% — [Detroit News](https://www.detroitnews.com/story/sports/nfl/lions/2023/12/20/lions-goff-posting-league-leading-eye-opening-numbers-when-making-tight-window-throws/71986496007/)
- League-average tight-window target rate for receivers: 14.7% — [RotoBaller NGS review WR/TE](https://www.rotoballer.com/next-gen-stats-review-2024-wide-receivers-and-tight-ends/1582073) (via search summary; season label unclear, likely 2024)
- QB aggressiveness examples (2024 analysis): Mahomes 10.17% (comp 66.9%), Stafford 15.54% (65.56%), Allen 13.64% (62.48%) — [rg.org: quarterback caution](https://rg.org/research/sports-data-analysis/quarterback-caution-leads-to-team-success-in-nfl) (via search summary)
- NGS, 2023: Sneed (44.7%) and C. Ward (41.8%) were 2 of 7 defenders to force tight windows on 40%+ of their 10+ air-yard targets — [NGS on X](https://x.com/NextGenStats/status/1755678290134868349)
- PFF (since 2020): throws to open receivers complete 77.9% (EPA/db +0.35, YAC 5.4). Throws into tight coverage complete 24.5% (EPA/db -0.41, YAC 2.3) — [PFF study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- 2021 BDB methods for defender closing: credit closing as the drop in catch probability from throw to arrival; DB closing speed measured only between pass release and arrival — [mrkaye97 2021 BDB submission](https://mrkaye97.github.io/posts/2021-01-07-our-2021-big-data-bowl-submission/index.html); [StatsBomb Tom Brady data biography #3](https://blogarchive.statsbomb.com/articles/football/tom-brady-data-biography-3-the-new-data-paradigm/)

### Inferences
- Model a defender break that starts at or very near the release (reading the QB). Average nearest-defender closing of about 1 yd/s of separation over the flight (3.4 → 1.5 yd over 2 s) is a usable tuning target. It is net closing, which includes the receiver also moving.
- Tight-window share about 15% of targets with about 30-35% completion; open throws about 75-80% completion. Those are two good calibration points for the sim's catch model.

### Gaps
- No published distribution of zone-defender reaction latency (e.g. 0.2-0.4 s) or DB closing speeds in yd/s. The data exists (BDB 2021/2026) but no clean summary was found.
- Contested-catch rates at the catch point (PFF/SIS contested catch %) were not gathered this session.

## 4. Outcomes by route, depth and coverage; separation → completion

### Takeaway
NGS 2018-19 catch rate by WR route: screen 90%, flat 80%, hitch 69%, crossing 69%, slant 67%, out 67%, in 62%, post 51%, corner 45%, go 34%. EPA/target is highest for post (+0.48) and corner (+0.43). The NGS CP model gives about 80% completion at 10 yd of air distance, about 20% beyond 40, and about 30% just inside the sideline. Separation is a top input but its curve is not published.

### Cited Findings
- Production by WR route, 2018-19 (NGS) — [NFL.com Route Recognition](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model):

  | Route | EPA/tgt | Catch rate | CROE | Target rate | Air yds/tgt |
  |---|---|---|---|---|---|
  | Post | +0.48 | 51.2% | +1.9% | 15.0% | 21.3 |
  | Corner | +0.43 | 45.0% | +1.4% | 14.6% | 21.0 |
  | In | +0.31 | 62.0% | -0.8% | 16.9% | 10.4 |
  | Crossing | +0.27 | 69.0% | -0.7% | 24.8% | 7.3 |
  | Slant | +0.26 | 67.4% | -2.4% | 25.2% | 6.0 |
  | Out | +0.25 | 67.4% | +2.1% | 27.8% | 8.3 |
  | Go | +0.19 | 34.1% | -2.1% | 10.8% | 23.7 |
  | Hitch | +0.15 | 69.3% | +1.4% | 20.1% | 7.7 |
  | Flat | +0.07 | 79.7% | -0.2% | 17.9% | 1.7 |
  | WR screen | -0.08 | 90.0% | +1.5% | 40.7% | -2.3 |

  Go route EPA/target: +0.13 outside the numbers, +0.42 inside.
- NGS CP model (introduced 2018; trained on 36,000+ attempts since 2016; r² 0.98 actual vs expected on a 10% holdout).
  - Inputs: air distance, air yards, target separation, pass-rush separation, QB speed at throw, sideline separation, time to throw (10+ factors).
  - Effects: about 80% at 10 air-distance yards; about 20% at 40+; sideline separation drops fast inside 5 yd, about 30% just inside the white; QB speed above 8 mph drops odds sharply; after 3 s the odds decline.
  - [NFL.com NGS Completion Probability](https://www.nfl.com/news/next-gen-stats-introduction-to-completion-probability-0ap3000000964655)
- Open vs tight (PFF, since 2020): 77.9% vs 24.5% completion — [PFF study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- Under 1 yd of separation (NGS, 2023 partial): 32.1% completion — [Detroit News](https://www.detroitnews.com/story/sports/nfl/lions/2023/12/20/lions-goff-posting-league-leading-eye-opening-numbers-when-making-tight-window-throws/71986496007/)

### Inferences
- A separation → completion curve consistent with these points: <1 yd ≈ 25-35%, "one step or more" ≈ 75-80%, multiplied down by air distance (≈80% at 10 yd → ≈20% at 40+ yd) and sideline proximity.
- Depth matters more than separation for go routes: 1.8 yd separation yet 34% catch rate.

### Gaps
- No public per-route completion split by man vs zone (only PFF open rates). No published numeric separation→CP partial-dependence curve from NGS.

## 5. Does open-ness change through a play / later reads

### Takeaway
Charted read data (PFF 2018-19) shows QBs throw to the first read about 69-85% of the time (individual QBs; no league average published). Non-first-read throws are much less efficient: e.g. Rodgers 46.4% / 6.0 YPA. No public data on how often a later read is more open than the first.

### Cited Findings
- PFF 2018-19, first-read share of attempts (100+ att): highest Fitzpatrick 84.7%, Trubisky 84.6%, Newton 84.5%; lowest Minshew 69.1%, Roethlisberger 69.8%, Brissett 71.1%; Rodgers 71.8%, L. Jackson 73.9% — [PFF first/second read rankings](https://www.pff.com/news/nfl-ranking-the-best-quarterbacks-on-first-and-second-read-throws-patrick-mahomes-drew-brees-aaron-rodgers)
- First-read efficiency: Brees 72.1% / 8.9 YPA, Mahomes 62.2% / 8.7. Non-first-read: Wilson 58.9% / 7.57, Mahomes 55.2% / 8.02, Rodgers 46.4% / 6.0. Grade drop-off first → non-first read: Goff 90.3 → 47.1, Tannehill 79.6 → 41.9. First-read aDOT is "significantly further downfield" — [PFF](https://www.pff.com/news/nfl-ranking-the-best-quarterbacks-on-first-and-second-read-throws-patrick-mahomes-drew-brees-aaron-rodgers)
- PFF does not count a throw as first-read if the QB moved off the first read and came back — [PFF First-Read Passing Grade](https://www.pff.com/news/nfl-first-read-passing-grade-week-7)
- Josh Allen first-read rate 56.7% in 2024 — [Dynasty Nerds](https://www.dynastynerds.com/analytics/top-fantasy-stats-qb-rb-wr-te/) (via search summary)
- FTN-charted 2025 leaders (single social post, unverified): designated receiver Rodgers 16.3%, first read D. Jones 67.9%, second read Stafford 20.0%, checkdown Love 18.0%, scramble J. Daniels / C. Williams 22.7% — [SFdata9ers on X](https://x.com/sfdata9ers/status/1988741848811335712)

### Inferences
- A sim target: first read thrown on roughly 60-80% of attempts, second read about 15-20%, checkdown about 10-18%, scramble/other remainder. Later-read throws complete about 5-15 points lower than first-read throws for the same QB, partly because they come later (after 3 s the CP falls) and partly from coverage rotation.
- Because open rates differ so much by route (slant ~63% vs go ~26%), a progression from a deep first read to a short later read can find a more-open receiver. The measured cost is time, not openness.

### Gaps
- No public league-wide breakdown of throws by read number, nor any measure of "later read more open than first read". FTN and PFF chart reads but publish mostly QB-level leaderboards behind paywalls.
