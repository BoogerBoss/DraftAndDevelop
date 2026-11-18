# NFL Man Coverage: Assignment and Leverage Rules

Scope: this file adds to `research_notes/NFL defensive coverage review/man_and_pressure.md`. That file already covers Cover 1 free-defender variants (Rat, Lurk, Hole, Robber, Cross, 1 Double), RB green-dog and hug rules, banjo and in/out basics, press technique, fire zones, and the PFF 2023 open-rate table. None of that is repeated here.

Confidence grades:
- **A**: charting data, or several agreeing sources.
- **B**: a single source.
- **C**: convention or inference.

Several key sources were not readable:
- Paywalled or 402: PFF premium, Fantasy Points Coverage Bible, MatchQuarters bracket episodes, Football Film Room full posts.
- 404: coachkou bunch/stack post.

Some items therefore rest on search snippets and are marked "snippet". NFL-specific numeric depths for man defenders are mostly missing from public sources.

## 1. Leverage and depth by available help (Cover 1 / Cover 0 / 2-Man)

### Takeaway
Leverage follows one rule: **take away the side where you have no help and give up the side where help lives.**
- **Cover 1** (help in the deep middle, plus a hole player underneath): outside shade, funnel inside. Off corners sit about 7–8 yards deep. Against a wide "plus" split, flip to inside shade and use the sideline as help.
- **Cover 0** (no help anywhere): "can't get beat inside." Never shade underneath and never trail. Stay on top, and do not use trap or squat technique except in the red zone.
- **2-Man** (two deep-half safeties): play inside or underneath leverage and trail the receiver's hip. Corners may press or play off, because the halves safety owns anything over the top.

### Cited Findings
- **Cover 1 shade and funnel (B, NFL film author Matt Bowen).** Cover 1 is played "from an outside leverage position," using the FS in the middle. Defenders align on the outside shoulder or outside eye and keep that leverage through the route. They take away outside-breaking routes and funnel receivers inside the numbers, to the FS over the top and the hole defender underneath. This gives two levels of help: FS deep, and Mike in the hole for slants and Hi-Lo crossers. — [Bleacher Report NFL 101: Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Off-man depth and footwork in Cover 1 (B).** Off corners align about 7–8 yards deep and outside. They flat-foot read against 3-step routes and start the pedal only when the cushion is threatened. — [Bleacher Report NFL 101: Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Plus-split exception (B).** When the receiver aligns 2–3 yards outside the numbers, the corner may play inside shade to take away the slant and smash. The sideline acts as help against the fade and comeback. — [Bleacher Report NFL 101: Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Robber call keeps the outside shade (B, NFL film).** In 1 Robber, the man defenders shade the outside shoulder, which forces the receiver either inside toward the robber or to work hard to break outside. Raiders 2022 film: the corner "runs" the in-breaking TE into the robber, who undercuts him. — [SI Horseshoe Huddle, Cover One Robber](https://www.si.com/nfl/colts/film/gus-glossary-cover-one-robber)
- **Attack the perimeter (B, coaching).** Offenses beat Cover 1 by attacking the perimeter "away from where the deep safety can help." Outside leverage exists to funnel routes toward that help. — [Throw Deep Publishing, Five Cover 1 beaters](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters)
- **Cover 0 basics (A for the structure).** Cover 0 has no deep help: "Expect no safety help," "be ready to break on anything short." Typical assignments: CBs on X/Z, SS on the TE, FS on the slot, Sam on the RB (rush if the back stays in). The other LBs blitz and show it late. — [Throw Deep Publishing, What is Cover 0](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-0-in-football)
- **Cover 0 leverage (C/B, snippets).**
  - A Ravens (2005, Rex Ryan) playbook excerpt gives the Cover 0 rule that coverage defenders "can not get beat inside." — [Scribd, 2005 Baltimore Ravens (snippet)](https://www.scribd.com/doc/228639834/2005-Baltimore-Ravens-Rex-Ryan)
  - A DB camp says to avoid trap technique in Cover 0 except in the red zone ("too risky without a deep safety behind you"). It lists pedal technique as the best fit for Cover 0. — [All Eyes DB Camp (snippet)](https://alleyesdbcamp.beehiiv.com/p/3-man-techniques-all-safeties-should-master)
  - A generic shading rule (from a video-game strategy site, lowest weight): "Don't shade inside if you have no middle help. Don't shade underneath if you have no deep help." — [civil.gg (snippet)](https://civil.gg/tips/cfb-26-man-coverage-shading-guide)
  - **Conflict:** the Ravens rule says protect inside, while the shading rule says inside shade is wrong without middle help. The reconciliation is in Inferences.
- **2-Man: trail with inside or underneath leverage (A for trail, B for leverage).** The five underneath defenders usually play trail technique because they have help over the top. One coaching guide says each underneath defender uses inside leverage. Corners need not press and can play off. — [ITP Glossary: 2 Man](https://scoutingacademy.com/itp-glossary-2-man/); [Viqtory Sports, Cover 5 / 2-Man](https://www.viqtorysports.com/what-is-cover-5-in-football/)
  - **Conflict:** another guide describes an outside-leverage 2-Man variant that funnels inside to help "instead of the trail-man technique." Treat it as a coaching variant (search snippet, same Viqtory family). — [Viqtory Sports](https://www.viqtorysports.com/what-is-cover-5-in-football/)
- **Trail when help is over the top (B, NFL film, 49ers vs Davante Adams).** Against a doubled outside WR, the safety played over the top and the CB trailed because he had over-the-top help. On 3rd-and-8, the CB was in man with inside leverage and the safety over the top. Coaching point: "knowing where your help is." — [Coach Kou, Bracket or double a WR/TE](https://coachkoufootball.substack.com/p/coaching-defense-effective-ways-to)
- **Press-man trail rule (B, coaching).** Do not use trail technique in press man without safety help. — [coaching-college-football blog](https://coaching-college-football.blogspot.com/2016/12/man-press-technique-part-2-of-2.html)

### Inferences (C)
- **Leverage table for the engine.** Base it on a per-defender `help` set ⊆ {deepMiddle, deepOutsideHalf, underInside, underOutside, sideline}.

  | Coverage | Shade | Depth | Technique when beaten |
  |---|---|---|---|
  | Cover 1 | outside eye (~1 yd outside) | press, or off 7–8 yd | inside release → stay on hip and let the FS / hole player handle it; never give up outside |
  | Cover 1, plus split (WR ≥ 2 yd outside the numbers) | inside eye | — | sideline = help |
  | Cover 0 | inside eye, or head-up "on top" | press, or off 5–7 yd and deeper than the WR's speed allows | never trail; pedal / bail to stay on top; protect inside first, then deep |
  | 2-Man | inside / underneath | press or 5–7 yd | trail at the hip (~1 yd behind, inside), undercut breaks, concede vertical to the halves safety |

  The Cover 1 shade, plus-split exception and 7–8 yd off depth are sourced. The Cover 0 and 2-Man depths are inference.
- **Reconciling the Cover 0 conflict.** In Cover 0 the inside threat (slant/post through the open middle) is the most dangerous, and there is no hole player. So protect inside, but from depth and on top, not with an underneath trail. Implement it as inside shade plus a "stay on top" constraint: the defender's depth must stay at or beyond the WR's depth plus about 1 yd until the break.
- **Run-support key.** Run-support weight should fall as trail commitment rises (already noted in the earlier file).

### Gaps
- No NFL source gave press vs off frequency per coverage, or exact off depths for Cover 0 or 2-Man.
- The 2-Man leverage sources conflict (inside-trail vs outside-funnel variant). No NFL film source settled it, although trail with deep help is consistent across sources.

## 2. Matchup rules: who covers whom, travel, and formation adjustments

### Takeaway
The default ladder is CB → #1, nickel → slot, SS/LB → TE, LB → RB, counting receivers outside-in. It is modified by:
- **Travel**: a star CB follows a WR, or a defender follows a motion man.
- **Bracket** of a priority receiver.
- **Formation checks**: against stacks and bunches, defenders convert to release-match (in/out, 3-way, press the point). Against tight splits, "lock" (pure man) requires the defenders to be at different depths so they don't pick each other.

### Cited Findings
- **Assignment ladder (B, NFL film).** Corners take #1 (X/Z). The SS takes the TE / #2 on the closed side and works to his hip to help inside. LBs take the backs and may green-dog. In nickel, the nickel takes the closed-side slot, and the SS rotates down from two-high to take the TE. One LB takes the RB and the other becomes the hole player. Defenders "travel" with receivers by alignment or motion. — [Bleacher Report NFL 101: Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Cover 0 assignment example (B, coaching).** CBs on X/Z, SS on the TE, FS on the slot, Sam on the RB. A DL can take the RB in a DL-in-coverage variant. — [Throw Deep, Cover 0](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-0-in-football)
- **NFL bracket-plus-man example (B, film).** Patriots, 2016:
  - Ryan was over the top receiver, with McCourty stepping up from deep post-snap to bracket him.
  - Harmon rotated to the deep middle.
  - Chung took the TE in man.
  - Butler was 1-on-1 on #2 with Harmon as deep help.
  - — [Mark Bullock, Washington coverages part 3: man](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)
- **Super Bowl LIII game plan (B).** The Patriots bracketed Robert Woods and played "man on everybody else." — [Coach Kou](https://coachkoufootball.substack.com/p/coaching-defense-effective-ways-to)
- **Stack options (B, coaching).**
  - Press-and-off: press the on-line receiver, play off on the other. Clear but predictable.
  - Press-choice: one defender presses and takes either receiver.
  - In/Out with both defenders "at the same depth": the inside defender takes the first inside or second outside route, and the outside defender takes the first outside or second inside route. Against snag, jump the in or out cut as it declares, then "lock on."
  - — [Coaches Insider, man-coverage beaters: stacks, bunches, mesh](https://coachesinsider.com/football/effective-strategies-for-dealing-with-man-coverage-beaters-stacks-bunches-and-mesh-article/)
- **Bunch options (B, coaching).**
  - **3-Way**: outside defender takes the first out, inside defender takes the first in, and the middle defender aligns slightly deeper and takes the deepest middle route. Defenders give ground and let the bunch "sort itself out."
  - **Press the point**: one defender presses the point man and the other two bracket the remaining receivers. Risk: the presser gets rubbed.
  - **Lock it up** (pure man): "all three defenders must absolutely align at different levels" to avoid picking each other.
  - **Zone check**, for example Cover 2.
  - — [Coaches Insider](https://coachesinsider.com/football/effective-strategies-for-dealing-with-man-coverage-beaters-stacks-bunches-and-mesh-article/)
- **Motion vs Cover 1 (B).** Motion can create a man matchup the defense can't win, such as a defender trailing across the formation on a sprint to the flat. Bowen's NFL 101 describes a "jump" call against shallow and motion routes: the FS cuts the shallow receiver while the corner replaces him deep. — [Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters); [Bleacher Report NFL 101](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)

### Inferences (C)
- **Engine assignment pass, run pre-snap after the formation settles:**
  1. Identify any bracket target, or a travel CB's target.
  2. CBs take the outermost receivers per side.
  3. Nickel / dime takes the next slot inside.
  4. Next is SS or LB on the TE, chosen by matchup tag.
  5. LBs take the RBs, using the RB state machine from the earlier file.
  6. Leftover defenders become free (hole / robber / rusher).
- **Motion.** If the motion man crosses the formation, a "travel" defender follows him; otherwise run a "lock/swap" check by re-running the ladder. Bowen's "travel" implies following is common in the NFL, but no rate was found.
- **Condensed-split trigger:** two receivers within ~2 yd laterally, or stacked (depth difference ≥ 1 yd), on the same side → in/out at equal depth. Three such receivers → 3-way, with the middle defender ~1–2 yd deeper. If the call is lock, stagger the defenders' depths by ≥ 1.5 yd. The yard thresholds are inference.

### Gaps
- No NFL charting was found on travel rates or on how often teams use in/out vs lock against bunch.

## 3. Combination handling: banjo, switch / cut the crosser, lock vs combo vs bracket, rub avoidance

### Takeaway
Three tools handle combinations:
- **Release-based exchange** (banjo, in/out, 3-way) at the snap.
- **Post-snap trade on crossers** ("cut the crosser" / switch). A defender with a better angle, usually a safety or the hole player, takes the crosser, and the original man defender peels off to replace him.
- **Pre-assigned over/under paths through mesh.** CBs go over, safeties and LBs go under. When there is a spare defender, he doubles one mesh runner and the man defender on that runner releases and zones with his eyes inside.

**Brackets** come in two forms:
- **In/out (horizontal)**: usually for slots and TEs.
- **Over/under (vertical)**: usually for outside WRs.

In each case the man defender takes leverage *away* from his helper.

### Cited Findings
- **Mesh rules (B, coaching).**
  - With a spare defender, he doubles one mesh receiver and takes the crosser from depth; the defender who now has help "releases his receiver and zones up with eyes inside."
  - Without help, defenders pre-declare "under" and "over": "cornerbacks are taught to get over the mesh, while safeties and linebackers stay under." The article adds that "it does not matter who does what" as long as there is a plan.
  - Think mesh on any immediate inside release, and get hands on the receiver to re-route him.
  - — [Coaches Insider](https://coachesinsider.com/football/effective-strategies-for-dealing-with-man-coverage-beaters-stacks-bunches-and-mesh-article/)
- **Cut the crosser (B, NFL film, 2020 NFC Championship, 3rd-and-5).** Tampa Bay was in 2-Man. Cutting the crosser is "a trade-off of receivers in man coverage that gives the defense better angles on the crosser." Safety Andrew Adams cut Allen Lazard's shallow crosser "since he had a clear path and a better angle." It is described as hard for the QB to see pre-snap. — [Football Film Room, Cutting the crosser (preview)](https://www.footballfilmroom.com/p/cutting-the-crosser); [snippet](https://footballfilmroom.substack.com/p/cutting-the-crosser-248)
- **Hole player cuts, trailer replaces (B, NFL film, Washington).**
  - The hole player scans for a crosser and cuts it "with a significant leverage advantage." Then "the trailing coverage defender will then peel off and replace the hole defender in the middle of the field," searching for other crossers.
  - With a five-man rush, the safety plays shallower, cuts the crosser, and signals the LB to take over the hole.
  - 1-Plug: a LB sinks into the hole when the safety is matched on the TE.
  - — [Mark Bullock](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)
- **"Jump" call (B, NFL 101).** The FS cuts the shallow and the corner replaces deep. — [Bleacher Report NFL 101: Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Bracket geometry (B, coaching with NFL film).**
  - **Slot**: bracket inside and outside. Example: Sam inside / safety outside, or Sam outside / safety inside. Against Jefferson at #2, the safety takes an inside break and the CB takes an outside break, and "once the move happens the other player will pass it off and look for work."
  - **Bucs**: Sam outside leverage on Evans with inside help. A LB plays inside leverage on Gronkowski with the safety helping outside.
  - **#1 WR (Giants vs DeVonta Smith)**: CB outside leverage, safety helps inside.
  - **Outside WR**: high-low or over-under. The front man is in man and a defender helps over the top (49ers vs Adams: CB trails, safety over the top).
  - **Chiefs (2023 playoffs)**: Hill doubled at the line, Waddle with over-the-top help, Waddle bracketed again on motion.
  - — [Coach Kou](https://coachkoufootball.substack.com/p/coaching-defense-effective-ways-to)
- **Bracket taxonomy (B).** Under/over (vertical bracket) vs in/out (horizontal bracket). A nickel and safety may "in and out" the slot in the red zone, and the in/out call keeps man defenders from chasing through picks and rubs. — [runcodhit, Bracket coverage basics (snippet)](https://runcodhit.blogspot.com/2010/10/bracket-coverage-part-i-basics.html); [PlaybookTech, Red zone bracket (snippet)](https://firstdown.playbooktech.com/coaches-community/red-zone-bracket-coverage-is)
- **Rub / pick concepts that beat man (B).** The post-corner "scissors creates a natural pick in the red zone." Mesh crossers "cross their routes over each other" so defenders collide; this is a listed Cover 0 beater. — [Throw Deep, Cover 1 beaters](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters); [Throw Deep, Cover 0](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-0-in-football)

### Inferences (C)
- **Engine combo states per defender pair:**
  - `LOCK` (pure man; requires a depth stagger).
  - `INOUT` (equal depth; the assignment freezes at the first declared break, ≤ ~1.0 s).
  - `BRACKET_INOUT(target)`: the man defender takes leverage opposite the helper's side.
  - `BRACKET_OVERUNDER(target)`: the man defender takes underneath / inside leverage and trails, while the helper sits on top at ~12–15 yd.
  - `SWITCH`: on a crossing path inside 5–6 yd, the defender whose receiver is crossing *toward* the other's zone hands off, and they exchange.
- **Rub avoidance rule.** When a defender's path to his man intersects another receiver within ~1.5 yd, choose a path:
  - CB → OVER (behind and above the trash).
  - LB/S → UNDER (in front).
  - If a free defender is assigned, release to the hole with eyes inside.

  The over-for-CB / under-for-LB rule is sourced (coaching); the distance is inference.
- **Crosser cut by the free player.** The hole or robber defender targets the first crosser entering his zone with angle advantage. The original man defender then becomes the hole player (Washington rule).

### Gaps
- No NFL source was found for the term "level" as a rub-avoidance call. It probably refers to pre-assigned depth separation, but this is unverified.
- No public timing rule was found for when a switch is allowed (first step vs at the break).

## 4. Robber / lurk / hole player: depth, keys, when to jump

### Takeaway
The robber or hole player sits in the middle hole, shallower than the first-down marker (deeper in "1 Cross"). He reads the QB's eyes and the first crosser or inside breaker, and he jumps when a receiver breaks inside toward him. His leverage partners (outside-shaded man defenders) feed routes into him. Public sources give no numeric NFL depth.

### Cited Findings
- **Robber mechanics (B, NFL film).** The SS drops into the hole from a two-high shell while the FS drifts to the middle. Its purpose is to "eliminate inside crossing concepts." The robber "jumps on the route" when a receiver breaks inside; in the example the corner's outside shade sent the TE into the robber. — [SI Horseshoe Huddle](https://www.si.com/nfl/colts/film/gus-glossary-cover-one-robber)
- **Robber reads the QB (B, explainer).** He reads the QB, with crossers and QB eyes as his keys. — [Football Nation USA (snippet)](https://www.footballnationusa.com/post/what-is-robber-coverage-football); [cfbtrack (snippet)](https://cfbtrack.com/football-plays/defensive-coverages/cover-1-robber)
- **Hole player scans for crossers (B, NFL film, Washington).** The hole player cuts with leverage. With a 5-man rush the safety sits shallower. — [Mark Bullock](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)
- **Hole defender handles slants and Hi-Lo crossers underneath (B).** — [Bleacher Report NFL 101](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Prior file (not repeated):** robber depth at the first-down marker in 1 Cross (SumerSports), and the MatchQuarters vision-dropper and cut-off-valve roles.

### Inferences (C)
- **Hole player state machine:**
  - At the snap, drop to `holeDepth`: ~8–10 yd in Hole/Robber, ~5–7 yd in Lurk/Rat, or the first-down marker in 1 Cross.
  - Eyes go to the QB.
  - If a receiver enters the area within ±5 yd laterally of the ball on an inside-breaking or crossing path, and the QB's facing direction is within ~20° of that receiver, drive on him.
  - Otherwise, after the QB's first hitch or ~2.5 s, become the QB spy/contain.
  - Only one jump per play. After the jump, the vacated man defender who handed off peels to the hole.

### Gaps
- No NFL source gave numeric hole or robber depths or reaction timing. Coaching sources give only qualitative rules.

## 5. Safety rules in man

### Takeaway
In man, safeties have four jobs:
- Take the TE or slot from depth: rotate down from two-high, align at the hip, and help inside.
- Act as the deep-middle Cover 1 player, who cuts posts and seams and may "jump" the shallow.
- Act as halves players in 2-Man, squeezing to the lone vertical.
- Act as bracket partners: inside help on a slot or #1, over-the-top help on an outside WR.

Inverting (the CB rotates deep while the safety comes down) appears in "jump" calls.

### Cited Findings
- **SS on the TE (B).** The SS plays #2 / the TE on the closed side "to the hip to help inside." In nickel he rotates down from two-high to take the TE. — [Bleacher Report NFL 101](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Deep-middle FS (B).** The FS needs range and ball skills to cut off seams and posts. On a jump call he cuts the shallow while the corner replaces him deep (an inversion). — [Bleacher Report NFL 101](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Post-snap bracket from depth (B).** McCourty stepped up from deep to bracket the top WR post-snap while Harmon rotated to the middle. — [Mark Bullock](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)
- **2-Man halves safeties can play vertical routes more aggressively (B, snippet).** — [ITP Glossary 2-Man](https://scoutingacademy.com/itp-glossary-2-man/)
- **Safety cuts the crosser in 2-Man (B, NFL film, 2020 NFCCG Bucs).** — [Football Film Room](https://www.footballfilmroom.com/p/cutting-the-crosser)
- **Safety pulled down by the deep dig (B, snippet).** When the safety has to come down to defend underneath routes, the CB loses his inside help as the deep dig fills in behind. — [inkl/Athletic-syndicated mesh part II (snippet)](https://inkl.com/news/nfl-mesh-concepts-how-defenses-try-to-stop-mesh-routes-disguised-by-wideouts-part-ii)

### Inferences (C)
- **Safety-on-TE alignment:** ~5–7 yd deep, inside eye of the TE, then man at the hip. This is inference. The NFL 101 source gives the "hip, help inside" idea but no depth.
- **2-Man halves safety:** align ~12–14 yd at the hash or just outside it. Read the #1/#2 verticals and squeeze to the lone vertical (prior file). He may cut a crosser that comes into his area under 10 yd only if no vertical threatens his half.

### Gaps
- No NFL depth or landmark numbers were found for man-safety alignment. The Cover 2 zone safety (15–18 yd, top of the numbers, from Bleacher Report NFL 101: Cover 2) is a different coverage and should not be copied over.

## 6. Man vs zone outcomes and situational usage

### Takeaway
League-level beaters of man coverage:
- **Slant**: highest open rate vs man, 63.9% (prior file).
- **Crossers / mesh / rubs**: crossers "thrive" vs man.
- **Corner**: 43.5% open vs man vs 22.1% vs zone.
- **Seam**: also better vs man.
- **Slot fade**.

League man usage is about 22–26% of dropbacks. Zone has been about 66% of dropbacks since 2020. Man is concentrated on 3rd down and in the red zone, but no public red-zone man percentage was found.

### Cited Findings
- **Crossers vs man (B).** PFF 2025: "crossers thrive against man coverage." Jameson Williams led the NFL with 368 yards on crossers. — [PFF, Best WR on each route 2025 (snippet)](https://www.pff.com/news/nfl-best-wide-receiver-on-each-route-in-2025?mm-view=app)
- **Corner route vs man (A, charting).** Open rate rises to 43.5% (+16.0 percentage points) vs man. Open windows are worth +0.35 EPA/dropback and tight windows −0.41. — [PFF separation study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- **Man beaters are easier to identify (B).** SumerSports says there is "not a lot of crossover" between beating man and beating zone, so man beaters are easier to identify. — [SumerSports, Examining WR metrics (snippet)](https://sumersports.com/the-zone/examining-wide-receiver-metrics/)
- **Slot fade (B, coaching).** "The most well-known man beater across football." — [Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters)
- **Mesh (B, coaching).** Shallow crossers plus inside routes create "traffic" defenders must fight through. — [Football Film Room, Mesh (snippet)](https://footballfilmroom.substack.com/p/mesh)
- **Hi-Lo crossers and slant/smash vs Cover 1 (B).** Hi-Lo crossers put the corner in trail and attack the seam; slant and smash attack inside, which an outside-shaded corner concedes. — [Bleacher Report NFL 101](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)
- **Cover 0 beaters (B).** Picks and mesh, deep clears plus a draw, QB scrambles, and any single beaten defender ("he has no help"). — [Throw Deep, Cover 0](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-0-in-football)
- **Usage (A for the trend, B for the exact numbers).**
  - Man coverage league-wide: 30.8% (2020), 27.9% (2021), 24.3% (2022), 24.0% (2023).
  - About 66.4% of dropbacks since 2020 faced zone.
  - — [Sharp Football coverage schemes (snippet)](https://www.sharpfootballanalysis.com/stats-nfl/nfl-coverage-schemes/); [the33rdteam, NFL man/zone schemes (snippet)](https://www.the33rdteam.com/breaking-down-nfl-man-zone-coverage-schemes/)
  - **Discrepancy:** the 2022 figure is 24.3% here and 24.4% in the prior file.
- **Team man rates (B, snippet, season unclear).** Browns 45.7%, Lions 33.7%, Broncos 32.8%. — [Sharp Football](https://www.sharpfootballanalysis.com/stats-nfl/nfl-coverage-schemes/)
- **Red zone and 3rd down (C, coaching).** "Defenses still predominantly play man coverage in the Red Zone and Goal Line," and man looks are expected on 3rd down and in the red zone. PFF excludes "quirky goal line and red zone defenses" from its man-rate rankings, so published man rates understate red-zone man usage. — [Tempo Lab, Red zone mastery (snippet)](https://coachtannersmith.substack.com/p/red-zone-mastery); [Football Film Room (snippet)](https://footballfilmroom.substack.com/p/defending-trips-bunch); [PFF man-coverage ranking (snippet)](https://pff.com/news/pro-ranking-nfl-defenses-by-man-coverage-percentage)
- **3rd-and-short to medium is "man-coverage territory" (B, NFL film).** — [Football Film Room, Cutting the crosser](https://www.footballfilmroom.com/p/cutting-the-crosser)

### Inferences (C)
- **Engine call-sheet weights for man coverage (any of Cover 0/1/2-Man):**

  | Situation | Man weight |
  |---|---|
  | Base, 1st & 10 | ~0.18–0.20 |
  | 3rd & 1–6 | ~0.40 |
  | 3rd & 7+ | ~0.25 (2-Man / 1 Double Robber, from the prior file) |
  | Red zone inside the 10 | ~0.45 |
  | Goal line | ~0.55, with Cover 0 ~0.10–0.15 |

  These numbers are not sourced. The league ~24% overall rate is the calibration anchor.
- **Route-vs-man modifiers:** slant ×1.35, corner ×1.6, seam ×1.5, crossers ×1.3 relative to zone, and hitch ×0.8. These are derived from the PFF open-rate table in the prior file. Crossers have no PFF open rate, so their modifier is inference.

### Gaps
- No public NFL red-zone man-coverage percentage, and no rate by down or distance; these are behind PFF, FTN and Fantasy Points paywalls.
- No public EPA or completion split vs man for mesh, rub or crosser concepts. The PFF coverage-beaters article covers only Cover 3.
- No NGS man-vs-zone separation split.
