# Deep zone defender rules (safeties and deep corners) for a deterministic sim

Scope note: this adds to `E:/football/reports/NFL defensive coverage review.md` (landmark table, rotation paragraph, Rip/Liz and Quarters match tables). Rules already stated there are referenced, not repeated. Confidence grades: **A** = charting data or several agreeing sources, **B** = one source, **C** = convention or inference (no source; flagged as such). Research was limited to about 17 tool calls; several of the best clinic sources (MatchQuarters, X&O Labs) are paywalled or block fetches, so NFL-specific numeric technique values are thin. Every numeric technique value below is clinic or film-article grade, not tracking data.

## Cover 3 deep-third corner

### Takeaway
The deep-third corner aligns about 7–8 yards off (or presses and bails), sinks to the outside third, plays any vertical in his third and splits two verticals to his side, and funnels deep inside breaks (dig, post) to the post safety. He must stay deeper than the deepest receiver in his third. No source gave an NFL rule for when he may come off to a curl or comeback, or how he handles double moves.

### Cited Findings
- Both corners drop to the outside third. They align off "at a depth of seven to eight yards" or play press-bail: align in press, then open and sink. Bailing before the snap creates a cushion (B) — [Bleacher Report, NFL 101 Cover 3 (Matt Bowen)](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- The corner "plays any vertical concepts, splitting two verticals to the same side," and must funnel deep inside breaks (dig, post) to the free safety (B) — [Bleacher Report Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- In the Seahawks nickel variant, corners press with an outside shade and pattern-match any vertical stem (jam #1, run with the vertical). Against Smash they drop #1 (the hitch) and sink to the outside third to take #2's corner route (B) — [Bleacher Report Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3); this matches the Smash exception in the existing report (Brophy/Saban)
- An open-side corner against a slot formation "flat-foot reads the three-step game," then pedals to keep the cushion in the outside third. This is a backpedal/flat-foot variant, not a pure bail (B) — [Bleacher Report Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- Run support: a closed-side corner (the TE side, in some calls) can be primary contain/force. He clears his run/pass key (the TE) and then bails to the outside third (B) — [Bleacher Report Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- The Seattle corner was "pressed on the line of scrimmage in read 1/3 technique" (B, one play) — [SI / Seahawks GM Report](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)
- The off-ball bail plus a sideways crossover run is used to "stay on top of the vertical routes." The source also teaches turning underneath (not speed-turning) to high-point the ball, and uses the nickel/overhang to carry the wheel in squat/trail so the corner keeps the third (B, college: Cal) — [MatchQuarters, deep-third technique vs 4-load wheel](https://www.matchquarters.com/p/deep-third-technique-vs-4-load-wheel-hezekiah-masses-cal) (summary page only; details paywalled)
- A CoachTube bail course: corners align at the line, go straight into a crossover run at the snap, and discourage short throws by alignment while staying on top of deep routes (C, course blurb) — [CoachTube CB bail technique](https://coachtube.com/course/football/cb-bail-man-to-man-technique/12029372)
- The existing report already gives a bail to 12–15 yards, a landmark 1–2 yards inside the numbers and "deeper than the deepest" (B/C, USA Football) — [USA Football](https://blogs.usafootball.com/blog/5615/blank)

### Inferences
- Engine rule (C): `cornerCushion = max(minCushion, depth of deepest receiver in his third + 2 yd)`, with `minCushion ≈ 7` pre-break. Use "bail" (open hips at the snap, crossover run) when he is in press or against speed, and a "pedal/flat-foot" read when off against a 3-step-likely look.
- Coming off to the curl/comeback (C): only when no other receiver threatens his third vertically (no #2 wheel or seam heading outside) and #1 has broken at 12 yards or shorter with the QB's shoulders set to that side. Then drive on the throw, not on the break.
- Double moves (C): if he never jumps the break before the ball is released, a stop-and-go cannot beat him. In the sim, the corner may drive only on "ball released" for curls/comebacks in Cover 3. An AI "gamble" trait could let him jump at the break and expose the double move.
- Seam vs #1 vertical (C, following the Bleacher Report "split two verticals" rule): with #1 vertical and #2 vertical outside the hash, position between them at depth, favor #1 (outside), and let the post safety take the seam.

### Gaps
- No NFL source gave a numeric "come off to curl" rule, double-move rule, or bail depth by time.
- No tracking data on corner depth by coverage.

## Cover 3 post / middle-third safety (MOFC)

### Takeaway
He aligns in the deep middle, sometimes shaded 60/40 toward one seam, gains depth, and keeps a downhill 45-degree angle to post or dig. He must be able to reach the bottom of the numbers against an outside 9. Against four verticals the base 3-deep structure is weak in the seams. NFL match teams (Seattle) solve this by having the down safety or hook player carry the second seam ("seam alert"/"Soft Sky"), with the post safety taking the other seam or post.

### Cited Findings
- The post safety's technique is "similar to Cover 1": he must "gain depth to create a downhill, 45-degree angle" to the post or dig, and get to "the bottom of the numbers" versus the outside 9. Against a slot set he "splits the formation" in his drop (B) — [Bleacher Report Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- Seattle leans the high safety "60-40 in his middle deep 1/3 to one seam," and the down (strong) safety "matches the second seam route from his underneath zone." The shell is "weak down the seams, and therefore especially vulnerable to four vertical routes" (B) — [SI / Seahawks GM Report](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)
- In Soft Sky (Pete Carroll's 4-verts answer from MOFC), a pre-snap "zebra" (seam alert) call is made mostly against 2x2 with an in-line TE. The down safety drops with the second seam. The MOF safety shades 60/40 away from the down safety and "stays over the boundary seam and prevents any post" (B) — [USA Football, Soft Sky](https://blogs.usafootball.com/blog/7141/soft-sky-how-pete-carroll-defends-four-verts-from-middle-of-the-field-close)
- The down safety reads his triangle, honors play-action, keeps "one eye on" the QB, carries the seam-running TE, then peels off to an underneath receiver sliding into his zone (B, Chancellor in SB XLVIII) — [SI / Seahawks GM Report](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)
- Offensive read rule: the QB watches the free safety and throws the seam away from the side he cheats to (C, coaching/blog material) — [search summary of QB-read sources incl. Throw Deep "Five plays that beat Cover 3"](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-3)
- The existing report's Rip/Liz rules (seam player carries #2 vertical past about 12–15 yards with outside-under leverage, the FS helps on the seam) apply here (B) — [Brophy Football (Saban)](https://brophyfootball.blogspot.com/2010/08/nick-saban-cover-3-adaptation-ripliz-to.html)

### Inferences
- Depth (C): align 12–15 yards (existing report), settle 18–20, and keep depth ≥ deepest inside vertical + 3 yards until the ball is thrown.
- Two seams (C, following Seattle): pre-snap shade 60/40 toward the side with no down safety or seam carrier (trips side or field by default). Post-snap, if both #2s are vertical and one is carried by a match defender, take the uncarried one. If neither is carried (spot-drop Cover 3), stay in the middle, read the QB's eyes, and break on release. This is the designed weakness. Encode it so 4-verts versus spot-drop Cover 3 produces seam completions.
- Width limit (C): he must be able to reach the bottom of the numbers on a 9 by ball arrival, so he should never be wider than the far hash before the throw.
- Read order (C): run/pass key (the OL "high hats") → #2/#3 verticals (count them) → QB eyes/shoulders.

### Gaps
- No source quantified post-safety depth from NFL tracking, or a measured rule for which seam he favors in base spot-drop Cover 3. "Favor the field / trips side" is convention only.

## Cover 2 half safety

### Takeaway
Bowen's NFL description: align about 15 yards, work to 18 at the snap, landmark the top of the numbers, read #1's release as the run/pass and route key, stay square to the QB, and drive top-down on throws. Being too deep (30 yards) is as bad as too shallow. The corners must jam #1 inside, because an outside release widens the safeties off their landmarks.

### Cited Findings
- Tampa 2 safeties "align at a depth of 15 yards and work to 18 yards at the snap," landmark the top of the numbers, and are square to the QB against 4 verticals. "Green 2" starts them at 18 pre-snap. One safety at "30 yards off the ball" was an error that widened the window (B) — [Bleacher Report, NFL 101 Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)
- Read keys: the safety reads #1's release. Outside release (plus split) means fade or comeback, with no room for a deep out or 7. An inside release to a vertical stem means play the dig, 7 and possible post. A flat/inside release means 3-step (slant) or shallow drive. If the WR blocks, eyes go inside and he fills the alley (B) — [Bleacher Report Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)
- "Red 2": safeties flat-foot read and shuffle through run/pass keys rather than backpedal, and drive top-down on 3-step routes (B) — [Bleacher Report Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)
- Corners jam to prevent an outside release because it "will widen the safeties off their landmarks." They sink to protect against 9/7 routes and react to the flat (B) — [Bleacher Report Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)
- Run support: safeties fill the alley ("between cornerback and edge of formation"). In a slot look the strong safety fills the closed-side C gap (B) — [Bleacher Report Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)
- Tampa 2 safeties own only the deep zone outside the hash marks, and the Mike takes the middle (B) — [Wikipedia, Zone defense](https://en.wikipedia.org/wiki/Zone_defense_in_American_football)
- The 2-Man rule from the existing report: a half safety with two threats squeezes to the remaining deep threat once one breaks shallow (B) — [Jon Svec](https://jonsvec.substack.com/p/an-intro-to-two-man)

### Inferences
- Width (C): position = midpoint of #1 and #2 vertical stems, clamped between the hash and the top of the numbers, and biased outside when #1 has an outside release. "Split the difference" was not found verbatim in a source.
- Honey hole (C): the hole between the squat corner (about 10–12 yd) and the half safety (18 yd) along the sideline. The safety's widening speed decides whether a corner/fade there completes. Tie the safety's width to #1's release side.
- Post (C): in plain Cover 2, no one owns the post between the safeties. Each safety takes the post only if it comes from his side's #2 and nothing is vertical outside him.

### Gaps
- No source gave a numeric #2-release rule for the Cover 2 safety (Bowen keys #1). The "honey hole" was not documented in the fetched sources.

## Quarters safety and corner deep rules

### Takeaway
The safety reads #2. If #2 goes "vertical" he locks on him. If #2 goes out or under, the safety robs #1 (or eyes the QB and finds work). The threshold for "vertical" varies by staff, from 5 to 10 yards. Safeties are run-fit players (up to 9 in the fit) because #2's release gives a fast run/pass read.

### Cited Findings
- "Every defense will have a point considered 'vertical'… whether it be five, seven, or 10 yards." Other clinics use 5 yards ("past a certain landmark (we say 5 yards)"), about 7, and "more than 8 yards" (B, conflicting clinic sources) — [search summary incl. X&O Labs](https://www.xandolabs.com/?p=7659), [Viqtory](https://www.viqtorysports.com/?p=8549), [Youth Football Online](https://youthfootballonline.com/?p=16719); the existing report's MOD (5–9), MEG (5–7) and 2-Read (~7) values come from [Breakdown Sports](https://breakdownsports.blogspot.com/2015/05/football-fundamentals-cover-4-defense-playbook.html)
- Eye rule seen in clinic material: "watch the QB thru 3 steps before snapping eyes back to #1"; "if #2 is vertical — lock on #2" (C, clinic, search snippet only) — [Scribd Cover 4 doc](https://www.scribd.com/doc/208458722/Cover-4)
- Safeties support the corner on in- or out-breaking #2. If #2 is vertical, "the safety will cover them." Corners play MOD: #1 deep → cover; #1 short/inside → zone off to the deep fourth. Inside leverage on #1 versus double posts. Run fits can involve "as many as nine players" (B) — [Viqtory Cover 4 guide](https://www.viqtorysports.com/cover-4-in-football-coverage-guide/)
- Sky (Four Read) is the first-down call for Quarters teams to get a nine-man box (B) — [MatchQuarters, How I teach Match Quarters pt 2](https://www.matchquarters.com/p/how-i-teach-match-quarters-pt-2)

### Inferences
- Engine (C): use `verticalThreshold` as a per-call parameter (MEG 5–7, MOD 5–9, base 7, safe default 7). Read the step as flat-foot or slow-pedal for about 3 QB steps (≈0.6–0.9 s), then commit.
- Lock vs poach (C): "lock" = man on #2 once it is vertical. "Poach" (3x1, existing report) = the backside safety reads #3 and robs inside. Deep cross: a lock safety passes the crosser to the opposite safety if that safety's #2 is not vertical. Otherwise he carries (Cover 1 cross-style). There is no fetched source for this; it is a convention.

### Gaps
- MatchQuarters/X&O Labs full rule texts were paywalled or 403. No NFL-specific timing data for the read step.

## Cover 1 free safety

### Takeaway
He is the lone post helper behind man. Corners funnel inside to him (outside leverage). He takes away seam/post with clean angles, using the same downhill 45° technique as the Cover 3 post. He can "jump" short motion routes, with a corner replacing him deep in some calls. Two opposite seams or a post with a holding route beat him by design.

### Cited Findings
- Corners align on the outside shoulder and "funnel those receivers to the Mike 'backer or Thomas in the deep middle." The FS must "take away the seam/post" with clean angles and needs "range and ball skills" (B) — [Bleacher Report, NFL 101 Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- "Jump" call: the FS cuts a short motion route, taking an angle to the receiver's inside shoulder, and the corner replaces him deep in the middle (B) — [Bleacher Report Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- Off-man corners in this scheme play 7–8 yards off, and corners in a plus split align 2–3 yards outside the numbers (B) — [Bleacher Report Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- The post safety cannot help both matchups when two receivers threaten opposite seams (C, coaching site) — [USA Football, protecting the corner on an island](https://blogs.usafootball.com/blog/6609/how-to-protect-the-cornerback-on-an-island)

### Inferences
- Depth (C): about 12–14 yards at the snap, settling 15–18, and eyes on the QB (he has no man). Break on the QB's front-shoulder turn plus release. Range per second follows from sprint speed; tune so that he can cover from the middle to the numbers (~17 yd) in the air time of a 40-yard throw (~1.4 s plus reaction).

### Gaps
- No NFL source gave the Cover 1 FS alignment depth numerically, or tracking data on range.

## Rotation and disguise

### Takeaway
Rotation is post-snap (on the snap). The existing report already covers who rotates (Rip/Liz, Sky/Buzz/Cloud). Little new was found. The key empirical fact is that pre-snap shell ≠ post-snap coverage, and two-high shells became the majority look.

### Cited Findings
- "Two-high shell" does not imply two-high coverage, since many teams show two-high and rotate at the snap (B) — [search summary citing Sharp Football](https://www.sharpfootballanalysis.com/analysis/defense-blitz-coverage-staley-fangio-2022-sharp-football-preview/amp/)
- The Seattle strong safety plays the hook "often from depth, which can disguise the coverage pre-snap" (B) — [SI / Seahawks GM Report](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)

### Inferences
- (C) Start the rotation at the snap. The rotating safety needs about 1.0–1.5 s to reach the curl-flat at 10–12 yards from 12–14 deep. A late rotation leaves the seam/flat briefly open, which is the counterplay the sim should allow.

### Gaps
- No timing measurement of NFL rotations was found. The rotation search returned irrelevant results.

## Ball skills, breaking on throws

### Takeaway
Sources agree on "drive top-down on the throw," a 45° downhill angle to post/dig, turning underneath to high-point, and not over-running (taking an angle to the receiver's inside shoulder). Deep players stay deep until the ball is out. Chancellor peeling off a carried seam to an underneath receiver is the documented exception (an underneath/match player, not the post safety).

### Cited Findings
- Downhill 45° angle to post/dig (B) — [Bleacher Report Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- Drive "top-down" on throws (B) — [Bleacher Report Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)
- Angle to the inside shoulder and do not over-run (B) — [Bleacher Report Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- Turn underneath to high-point rather than speed-turn (B, college) — [MatchQuarters Cal](https://www.matchquarters.com/p/deep-third-technique-vs-4-load-wheel-hezekiah-masses-cal)

### Inferences
- (C) Break trigger = QB release (not the receiver's break) for deep zone players. Path = intercept point at the ball's arrival, aimed at the receiver's inside/upfield shoulder. Add reaction delay as a rating-driven parameter (0.15–0.35 s).

### Gaps
- No closing-speed or range data (NGS/PFF) was found for safeties.

## Run support from deep players

### Takeaway
In two-high, safeties are alley/fill players (Cover 2 alley; Quarters up to 9-man fits; Sky gives a 9-man box). In one-high, the post safety is the last line, and run support comes from the rotated/down safety. Corners can be force players in some Cover 3 calls.

### Cited Findings
- Cover 2 safeties fill the alley. In a slot look the SS fills the closed-side C gap (B) — [Bleacher Report Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)
- Quarters gets up to 9 in the fit (B) — [Viqtory](https://www.viqtorysports.com/cover-4-in-football-coverage-guide/); Sky gives a 9-man box (B) — [MatchQuarters](https://www.matchquarters.com/p/how-i-teach-match-quarters-pt-2)
- Seattle's down safety had an A-gap run fit on the analyzed play (B) — [SI](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)
- The Cover 3 closed-side corner can be contain/force, then bails (B) — [Bleacher Report Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)
- Cover 2 leaves only seven in the box (B) — [Wikipedia, Zone defense](https://en.wikipedia.org/wiki/Zone_defense_in_American_football)

### Inferences
- (C) Depth-time trade-off: the sim should let a deeper safety commit later to the run (each extra yard of depth ≈ +0.15 s to the fit), which reproduces the light-box cost of two-high.

### Gaps
- No measured data on safety run-fit timing.

## Measured numbers

### Takeaway
Two-high usage rose sharply from 2019 to 2024. Offenses respond by throwing shorter: ADOT versus two-high fell from 7.8 to 6.6, and the 20+ yard share fell from 11.6% to 9%. Throws of 15+ air yards against two-high still produce about a 35% explosive rate. A clean league split of explosive rate by single-high versus two-high was not found, and neither was NGS safety depth at the snap.

### Cited Findings
- Tru Media two-high usage: 26.8% (2019), 29.2%, 31.1%, 32.5%, 34.2% (2023), 34.6% (2024 weeks 1–2). EPA/dropback versus two-high: 0.04 → 0.00. Cover 1: 29.7% → 20.9%. Cover 3: 31.6% → 33.7% (A, one charting provider) — [CBS Sports](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed)
- Versus two-high: ADOT 7.8 (2020) → 6.6 (2024). 20+ air-yard share 11.6% → 9%. On 15+ air-yard throws versus two-high in 2024: 13.3 YPA, 0.65 EPA/dropback, 50% success, 35.3% explosive (B, provider not named) — [CBS Sports](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed)
- ESPN/NGS: QBs faced two deep safeties on 45.9% of dropbacks in 2024, the highest since 2016 (A) — [ESPN](https://www.espn.in/nfl/story/_/id/41530933/nfl-quarterbacks-passing-decline-patrick-mahomes). The NFL/NGS figure of 63% two-high "looks" in 2024 (44% in 2019) comes from a search snippet of a now-404 NFL page, and it counts pre-snap looks, not coverages (B) — [NFL edge-operations (404 at fetch)](https://edge-operations.nfl.com/gameday/analytics/stats-articles/how-defensive-schemes-are-shaping-the-nfls-passing-game-in-2024)
- Conflict: Tru Media's 34.6% (two-high coverage) and ESPN/NGS's 45.9% (two deep safeties) and NFL's 63% (two-high looks) differ by definition (shell versus post-snap coverage, and how Cover 6/2-Man are counted). Do not merge them.
- PFF: explosive pass = 15+ yard completion. Teams allowing ≥16.0% explosive-pass rate missed the playoffs 87% of the time since 2014 (B) — [PFF](https://www.pff.com/news/nfl-draft-trends-how-explosive-play-rate-influences-defensive-back-picks)
- QB-read clinic heuristic: a FS 5–7 yards deeper than the other DBs suggests zone (C) — [Scribd coverage recognition](https://www.scribd.com/presentation/10597489/Coverage-Recognition)

### Inferences
- Tuning target (C): the sim's ADOT versus two-high should be about 1 yard lower than versus single-high, and two-high EPA/dropback about 0.03 lower in modern seasons.

### Gaps
- No NGS figure for average safety depth at the snap by coverage, no deep-completion % by shell, and no safety closing-speed or range metric was found within the call budget. Candidates to look up later: NGS "two-high rate" team pages, SIS coverage splits, and SumerSports safety articles.
