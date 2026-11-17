# Underneath zone defender rules (NFL-style) — spec notes for the sim

Scope: underneath roles only (flat, curl-flat/seam-flat/buzz, hook/hook-curl, middle hole, Tampa 2 Mike). Read alongside `E:/football/reports/NFL defensive coverage review.md` (landmark table rows "Cover 2 corner (squat/hang)", "Cover 2 underneath (5)", "Tampa 2 Mike", "Tampa 2 hook/seam", "Cover 3 curl-flat", "Cover 3 hook-curl"). This file adds to that table; it does not repeat it.

Source-quality warning (applies to every section): free, fetchable NFL-level material on underneath rules is thin. Most rule-level detail sits behind paywalls (MatchQuarters full articles, X&O Labs returned HTTP 403, Glazier Drive presentations). What follows is mostly clinic summaries and NFL film-breakdown pieces. Confidence grades: A = charting data or several agreeing sources; B = one source; C = convention/inference. Very little here reaches A.

## 1. Hard flat vs soft flat: Cover 2 squat/cloud corner vs Cover 3 Sky/Buzz curl-flat

### Takeaway
"Hard" vs "soft" is a technique pair coaches carry for the same flat player: hard = squat/trap (disrupt #1 at the line, sit on the flat, drive on anything short-outside); soft = base/"soft squat" (sink under #1 until a flat threat appears; "ball brings you to the flat"). The Cover 3 curl-flat ("buzz") player is the opposite default: depth first (sink into the curl lane), then widen to the flat on the QB's shoulders.

### Cited Findings
- Coaches "carry a 'hard' and passive or base technique"; for Cover 2 corners this means "Trap vs. 'Soft' Squat or a Base technique" — confidence B — [MatchQuarters, DB 101: Trap vs Base technique (Cover 2, LA Chargers / Jesse Minter)](https://www.matchquarters.com/p/db-101-trap-vs-a-base-technique-cover-2-la-chargers-jesse-minter) (landing page only; rules themselves paywalled).
- Soft squat rule vs two verticals: base corner sinks under #1, the overhang carries #2, the safety midpoints both; "Ball brings you to the flat" — B (coaching comment thread) — [MatchQuarters comments](https://www.matchquarters.com/p/db-101-trap-vs-a-base-technique-cover-2-la-chargers-jesse-minter/comments).
- Squat technique strength: physically disrupts #1's release and the timing of the pass; weaknesses: "often late on outside run actions and bubbles" and "harder to defend the hole shot between the Corner and the Cover 2 Safety" (college clinic, Eastern Washington corners coach) — B, college — [X&O Labs (search snippet; page 403)](https://www.xandolabs.com/?p=10430).
- Trap/hard technique: as #2 gets vertical "before the 5 yard marker", corner shuffles out, glances at #1, punches #1; the "hole shot" (behind corner, before safety gets width, near sideline) is "usually around 10–12 yards deep" — B, clinic — [Throw Deep Publishing, Installing Trap Coverage](https://throwdeeppublishing.com/blogs/news/installing-trap-coverage-techniques-and-coaching-points).
- Trap corner without a flat threat: "shuffle, pivot, and sink (a.k.a. the sail technique), and get eyes on the QB" — B, clinic — [Throw Deep Publishing, Installing Trap Coverage](https://throwdeeppublishing.com/blogs/news/installing-trap-coverage-techniques-and-coaching-points).
- Cover 2 corner as flat player: read #2 to the flat; "If #2 doesn't show to the flat, they keep sinking"; in 2x2 play the flat "on the outside shoulder, funneling everything inside" — B, clinic — [Coach Kou, Cover 2 clinic](https://coachkoufootball.substack.com/p/coaching-defense-clinic-playing-cover).
- Cover 3 curl-flat: "Initial aiming point: 12 yards, top of numbers"; "Read quarterback's shoulder progression", "Don't focus on routes"; "Break to flat when quarterback's shoulders cross defender's face"; reroute anything within wingspan, "punch out at exit angle"; keep vision on QB during reroute; run gap is outside #2 — B, college/HS clinic (Skyler Cassity) — [Glazier](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques).
- Pete Carroll calls the curl-flat player a "buzz" defender to stress "starting with depth and then buzzing to the flat if necessary" — B (NFL, Seahawks) — [SI All Seahawks](https://www.si.com/nfl/seahawks/news/seahawks-losing-the-tuff-cover-3-buzz-and-sky-scheme-battle).
- Curl-flat defenders "buzz through (or hold off) the curl (sink into throwing lane) and widen with the flat"; must not be out-leveraged to the flat; must run with a wheel by #2 — B, clinic — [X&O Labs (search snippet; page 403)](https://www.xandolabs.com/?p=22180).
- Sky vs Cloud vs Buzz name who is the strong-side flat/force player: Sky = safety, Cloud = corner (safety rolls over to the deep third), Buzz = linebacker in the curl-flat with the safety dropping to the hook — B — [Throw Deep, What is Cover 3](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-3-in-football); [SI All Seahawks](https://www.si.com/nfl/seahawks/news/seahawks-losing-the-tuff-cover-3-buzz-and-sky-scheme-battle); [Civil.gg (video-game guide, low quality)](https://civil.gg/tips/cover-3-cloud-cfb-26-guide).
- Sky weakness: a quick pass to #2 while the safety is still rotating — C (aggregator snippet only) — search result, no reliable primary found.
- Cover 3 Cloud (corner flat, safety over the top) is strong against trips-side screens; weak against two seams — C (gaming/youth sources) — [Civil.gg](https://civil.gg/tips/cover-3-cloud-cfb-26-guide).

### Inferences
- Sim model: give each flat defender a `flatTechnique` enum {Hard, Soft}. Hard: alignment 0–5 yds on #1 (press/squat), jam window to ~5 yds, then settle 5–8 yds and drive on any #2/#3 flat release; sink only on "two verticals". Soft/base: open to ~10–12 yds under #1 (see earlier report table), break down to the flat only on throw or QB shoulders. Curl-flat (Cover 3): first landmark 10–12 yds top of the numbers, widen when the QB's shoulders turn to the flat or #2/#3 run to the flat.
- What each concedes: Hard flat concedes the hole shot (10–12 yds deep, sideline, behind corner) and a late run fit on outside runs/bubbles (cited). Soft flat / curl-first concedes completions in the flat in front of him (catch-and-tackle), which the defense accepts.
- Cloud vs Sky as rules: Cloud corner is a hard flat player (squat-style rules, short distance to the flat, alignment outside #1); Sky safety comes from depth/apex, so he arrives late to a quick flat but is a better run-force player (inferred from cited Sky weakness + Sky = force player).

### Gaps
- No NFL source gives exact squat-corner settle depth; the 5-yard reroute and 10–12 sink come from clinic sources and the earlier report.
- No NFL-specific "soft flat depth" number found (paywalls).

## 2. Curl-flat / seam-flat / buzz player: drop, landmark, wall #2, carry the seam

### Takeaway
Depth first, then flat. First aiming point ~12 yds top of the numbers (clinic); reroute #2 inside if within reach; in match versions he matches #2 vertical/out ("seam alert"), and passes #2 inside to the hook player.

### Cited Findings
- Aiming point 12 yds, top of numbers; reroute within wingspan; break to flat when QB shoulders cross his face — B, clinic — [Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques).
- One staff defines the "seam" zone as roughly 2 yds outside the hash to 2 yds inside the numbers; called "seam" (rather than curl/flat) to stress rerouting #2 — B, college staff — [X&O Labs (search snippet; page 403)](https://www.xandolabs.com/?p=8033).
- Apex catch technique vs Cover 3 seams: align outside shade of #2, catch-reroute him inside; "if he went up or out" the apex has him man-to-man; "if he went inside, they zoned off to the curl area"; the catch stopped the slot's momentum and a trailing defender came after; QB had to put air on the throw — B, clinic — [All Eyes DB Camp](https://alleyesdbcamp.beehiiv.com/p/how-to-defend-that-seam-routes-in-cover-3).
- Drop-8 "3 flats" version: apex spot-drops to the flat "and climb if there was no threat"; corners play "between 1 and 2" to rob #2's seam — B — [All Eyes DB Camp](https://alleyesdbcamp.beehiiv.com/p/how-to-defend-that-seam-routes-in-cover-3).
- Fangio-system (NFL) apex rule: "bang-to-buzz" — work hard through #2 then zone over the flat; deep defenders hold landmarks until the throw — B — [MatchQuarters, Unlocking the Fangio coverage system (snippet)](https://www.matchquarters.com/p/unlocking-the-fangio-coverage-system).
- Seahawks (NFL) Buzz: down safety matched the #2 seam from his underneath zone; "gained depth and leverage on the stem" of the TE; Seattle calls "seam alert" vs 2x2; he released the seam only when the post safety had passed off the crosser — B — [SI, Kam Chancellor and how Seahawks play Cover 3](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3).
- Sources disagree on who carries #2 vertical: in one, curl-flat players "spy" #2 and defend him on any out or vertical route; in Cover 2 sources OLBs "are not expected to carry the #2 receiver vertically" (wall only) — B, conflict noted — [Bleacher Report NFL 101 Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3); [X&O Labs (snippet)](https://www.xandolabs.com/?p=22180).
- Cover 3's chronic weakness is the seam — B — [Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-3-in-football); [All Eyes DB Camp](https://alleyesdbcamp.beehiiv.com/p/how-to-defend-that-seam-routes-in-cover-3).

### Inferences
- Sim rule set (C): pre-snap at apex (outside shade #2). At snap: if #2 within ~1.5 yds lateral reach, collision/reroute inside (cost: small delay to his drop). Then: #2 vertical → carry/match to ~10–12 yds (zone variant) or man him (match variant, "seam alert") until the deep defender declares; #2 inside → pass to hook player, sink to curl landmark; #2/#3 out to flat → widen, stay on top of flat route's depth but under #1's curl; hot/flat throw → break on release (sim: reaction delay then pursue catch point; tackle-for-short-gain is the design outcome).
- "Wheel by #2" must be carried by the curl-flat (cited), so he cannot jump the flat until #2's stem shows not-vertical.

### Gaps
- No NFL number for "carry the seam to X yards" was found. Clinic convention (not sourced here) is ~10–12 yds handoff; treat as C.

## 3. Hook / hook-curl / middle hole / low hole defenders

### Takeaway
Hook players wall #2 (Cover 2) or match #3 (Cover 3 match), sink to ~10–12 yds near the hash, keep eyes on the QB with peripheral vision on routes, and tighten to a receiver when the QB looks there. Crossers: walled and passed to the next defender (zone), or carried (match).

### Cited Findings
- Underneath defenders "play with vision on the quarterback", use peripheral vision for nearby routes, and "adjust their coverage to get tight to the receiver" when the QB looks at a target near them (NFL film breakdown, Commanders Tampa 2) — B — [Bullock's Film Room](https://markbullock.substack.com/p/commanders-scheme-breakdown-tampa).
- Hook vs wall: hook = gain depth to hook/curl and read the QB; wall = used when a route threatens the middle; in practice LB walls #2 first, then settles into hook once the route declares — B, clinic — [Viqtory, LB Wall-Off Technique](https://www.viqtorysports.com/?p=34561).
- "When the quarterback stops, the linebackers stop their drop" — B, youth/clinic — [Youth Football Online, LB zone drop drills](https://youthfootballonline.com/linebacker-zone-drop-drills).
- Cover 2 OLB primary pass responsibility is to wall #2; not expected to carry #2 vertically — B, clinic — [X&O Labs (snippet)](https://www.xandolabs.com/?p=22180).
- Cover 2 underneath five "space the field evenly" (clinic claims 0–7 yds) — B, low-detail — [Viqtory Tampa 2 guide](https://www.viqtorysports.com/tampa-2-coverage-in-football-explained-with-images/). Note: the earlier report gives hook-curl at 10–12; the 0–7 figure seems to describe zone *start* not settle depth — conflict, prefer 10–12.
- Seattle (NFL) Cover 3 losses traced to curl-flat/hook communication: two defenders ended in the same zone and the middle hook was left empty — B — [SI, Seahawks third-down film study](https://www.si.com/nfl/seahawks/news/seattle-seahawks-pete-carroll-third-down-defense-struggles-film-study-los-angeles-rams).
- In Buzz the down safety plays hook-to-curl in the middle "to attack crossing routes" — B — [Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-3-in-football).

### Inferences
- Sim: hook landmark 10–12 yds, ~1–2 yds inside the hash on his side (earlier report). Eyes: QB-primary; "relate" to the nearest inside threat. Crosser: collide/wall if within reach, then pass off (zone turn = open toward the crosser's direction and hand him to the next hook/middle player); match variants carry #3 instead. Add an anti-bug: two hook defenders must not settle within N yds of each other (cited Seattle failure mode = real but should be rare).

### Gaps
- No NFL source for exact hash spacing; no source for "zone turn" mechanics in detail.

## 4. Tampa 2 Mike

### Takeaway
Opens to the passing strength (or toward #3/the trips side), runs a "tempo drop": sprints only if a vertical threatens the deep middle, otherwise settles and robs digs/crossers. When he attaches to a vertical it becomes man coverage. Offenses beat him with a route over his head, a curl/dig behind a lazy drop, 4 verticals, and the draw.

### Cited Findings
- Tempo drop: sprints through the middle only if a receiver threatens him; if nothing enters the deep middle he slows and robs a receiver "running over the middle"; head on a "swivel" — B — [Viqtory Tampa 2](https://www.viqtorysports.com/tampa-2-coverage-in-football-explained-with-images/).
- NFL film (Commanders): Mike "drops just a little deeper" than other underneath players, plays "in the hole between the two levels", which lets the safeties gain width; opens to the three-receiver side and "gains depth as he reads the outside receiver running a basic cross", ending "in the perfect position to match his route" — B — [Bullock's Film Room](https://markbullock.substack.com/p/commanders-scheme-breakdown-tampa).
- Vs Tampa 2 the Mike "will open up the #3 receiver" (offensive install view, Buccaneers) — B — [Alex Byrne, Bucs' Pass Install](https://alexbyrne.substack.com/p/bucs-pass-install) (snippet).
- Depth: one source says Mike gets to 10–12 yds to play the inside seam; another says he opens to strength and reaches 12–15 yds; another says ~7 yds straight back — conflicting, B/C — [search summaries of Viqtory/xsosfootball/footballadvantage](https://www.xsosfootball.com/?p=7557); [Football Advantage](https://footballadvantage.com/?p=434).
- Safeties in Tampa 2 go to ~18 yds to drive top-down on verticals (the 18 is safety depth, not Mike) — C (snippet) — [monahanthinger blog](https://monahanthinger92.blogspot.com/2022/12/how-to-beat-cover-2-defense.html).
- Attached to a vertical "it's like man coverage"; Mike "often just comes out of nowhere and sticks to the vertical", but is beatable when he gets depth "without urgency" (deep curl/dig slips in behind/in front), and a clear route over him empties the deep middle because he "cannot see the ball" — B — [Emory Wilhite, How to throw down the middle](https://emorywilhite.substack.com/p/how-to-throw-down-the-middle-against).
- 4 verticals: stretch safeties wide, leaving two verticals on the Mike — B (snippet) — search summary of [Bleacher Report NFL 101 Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2).
- Plain Cover 2 middle-hole defender gives up throws "3–5 yards" behind him; Tampa Mike exists to close that — B — [Viqtory](https://www.viqtorysports.com/tampa-2-coverage-in-football-explained-with-images/).
- NFL variant "Taser": a Tampa 2 tag that locks the Mike on #3 instead of pole-running — B — [MatchQuarters, Locking the Mike in 3x1](https://www.matchquarters.com/p/locking-the-mike-in-3x1-coverage) (paywalled beyond intro).
- Mike must have the hips to redirect when the QB comes back to the weak side — B (snippet) — [Wikipedia Tampa 2](https://en.wikipedia.com/wiki/Tampa_2).

### Inferences
- Sim state machine (C): Read = #3 (or inside-most receiver to strength) at snap; open hips to strength/#3 side. If #3 (or any inside receiver) is vertical past ~8–10 yds → Sprint, carry him man-style to ~18–20 (earlier report value) until safety depth. Else → Settle at 10–12, eyes on QB, rob crossers/digs entering his window; on a deep-cross from the outside receiver, gain depth and match (cited Commanders example). Weak-side flip on QB eyes. Draw/run read: if run key shows, he is a box fitter and his drop is aborted — draw works because his first step is depth.

### Gaps
- No NFL primary (Dungy/Kiffin/Lovie Smith playbook text) was fetchable; exact read key (#3 vs QB vs inside release) is not settled in public sources.

## 5. Run-force rules

### Takeaway
Force player = the flat player on that side: Cover 2 / Tampa 2 / Cloud = corner; Sky = rotated safety; Buzz = OLB/nickel bumped to the curl-flat (safety becomes an inside hook/alley player). Quarters force comes from the apex/OLB with safeties as alley players (from earlier report).

### Cited Findings
- Sky/Cloud/Buzz name "which player is the designated run force defender on the strong side" — B (aggregator snippet) — search summary; consistent with [SI All Seahawks](https://www.si.com/nfl/seahawks/news/seahawks-losing-the-tuff-cover-3-buzz-and-sky-scheme-battle) and [Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-3-in-football).
- Base Cover 3: strong safety walks down as the primary force player while the linebacker bumps to the curl-flat — B — [Bleacher Report NFL 101 Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3).
- Seattle 3-4 structure: weak-side SAM is the force player who also covers the curl-flat; out of position = alley open — B — [SI All Seahawks, Hurtt/Stick](https://www.si.com/nfl/seahawks/news/how-clint-hurtts-3-4-seahawks-defense-can-lean-on-pete-carrolls-stick-experience-part-1).
- Cover 3 curl-flat run gap: outside #2 — B, clinic — [Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques).
- Squat corner (Cover 2) is "often late on outside run actions and bubbles" — B — [X&O Labs snippet](https://www.xandolabs.com/?p=10430).
- Buzz safety (Chancellor) had an A-gap fit vs play-action; read his "triangle", respected play-action, then "high hats" from the OL and the TE's vertical release to switch to pass — B (NFL) — [SI, Kam Chancellor](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3).
- Tampa 2 Sam/Will must shed blocks and play the run — B — [Viqtory](https://www.viqtorysports.com/tampa-2-coverage-in-football-explained-with-images/).

### Inferences
- High hat (OL stand up in pass set) → begin drop; low hat (OL fire out) → fit the run. In the sim, the underneath defender's drop should start after a short read window (e.g. 0.2–0.4 s, C, unsourced) whose length grows on play-action; play-action fakes extend it and cost depth (Chancellor example).

### Gaps
- No source found giving a measured read time, and no NFL-sourced Quarters force rules in this pass (rely on earlier report).

## 6. Eye discipline

### Takeaway
Underneath zone defenders read the QB (shoulders/eyes) and feel routes peripherally; they break when the QB's shoulders turn/commit, and close tight to a receiver when the QB's eyes go there. Match defenders read receivers (#2/#3) through the first ~5–7 yds, then go to the QB.

### Cited Findings
- "Read quarterback's shoulder progression"; "Don't focus on routes"; break to flat when shoulders cross the defender's face; vision on QB during reroute — B, clinic — [Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques).
- Vision on the QB, peripheral vision on routes, tighten when the QB looks to a target near them (NFL Tampa 2 film) — B — [Bullock's Film Room](https://markbullock.substack.com/p/commanders-scheme-breakdown-tampa).
- Buzz safety kept "one eye on Peyton" while matching the seam — B (NFL) — [SI, Kam Chancellor](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3).
- Seattle zone defenders "taking the cheese" (eye discipline breakdown) vs Cardinals — B — [SI, Don't Take the Cheese](https://www.si.com/nfl/seahawks/gm-report/dont-take-the-cheese-seahawks-zone-coverage-exhibits-ill-discipline-vs-cardinals) (title only reviewed).

### Inferences
- Sim: each underneath defender holds `eyeTarget` ∈ {QB, receiverKey}. Pre-break: QB. React to QB "shoulder commit" (QB facing direction stable toward a target for ≥ N ticks) by drifting to that throwing lane; react to the throw with a reaction delay. Play-action: an "eye discipline" rating sets the chance/duration the defender bites (steps forward) on the fake.

### Gaps
- No public measured "break on the shoulders" reaction time.

## 7. Measured numbers

### Takeaway
No public NGS/PFF/SIS figures were found for underneath-zone defender depth at throw, reaction/break time, or flat-throw completion/yards by coverage.

### Cited Findings
- NGS credits targets to the nearest defender at arrival, and has newer coverage-responsibility models that label zones incl. the flat; numbers are not published per zone — B — [NFL.com, NGS new metrics 2025](https://www.nfl.com/_amp/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season); [AWS, NGS coverage patterns](https://aws.amazon.com/blogs/media/nfl-next-gen-stats-and-aws-decode-defense-coverage-patterns).
- Academic tracking work (NFL Ghosts) models defender positioning with conditional density estimation — useful for method, no underneath-zone summary numbers retrieved — [arXiv 2406.17220](https://arxiv.org/html/2406.17220v2).

### Inferences
- Tuning targets for underneath behaviour must come from the earlier report's section 9 outcome targets (completion %, YPA) rather than direct defender-depth data.

### Gaps
- Completion % / yards vs flat throws by coverage: not found publicly (PFF/SIS premium). Underneath defender depth at throw: not found. Break/reaction times: not found. NFL Big Data Bowl tracking data (Kaggle) could produce these but was not analysed here.

## 8. Palms / Cover 2 Read / 2-Trap: how corner, safety, apex and hook split #1 and #2 (scope addition)

### Takeaway
The read key is #2's release. If #2 goes out/flat fast, the corner jumps ("traps"/"hammers") #2 and the safety caps #1 deep. If #2 goes vertical, the corner stays on #1 and the safety takes #2. If #2 goes inside, the corner stays outside on #1 and the safety's eyes go to #1, the dig, or the opposite post. The apex walls #2 inward, then plays curl-flat under #1, and carries or relates to a vertical #2 according to the call. Sources disagree on where "vertical" begins: 5 yards, "past linebacker depth", or "4 vertical steps". No single NFL number was found.

### Read → action table (one side, 2x2)

| #2 release | Corner | Safety | Apex / nickel | Hook (Mike/Will) | Conf. |
|---|---|---|---|---|---|
| Out/flat immediately (bubble, arrow, flat), before his first vertical steps or within first 4 | Drive downhill, trap/hammer #2 | Gain width, cap #1 (over the top) | Expand underneath to curl; stay under #1 | Hook-to-curl, reroute crossers | B |
| Vertical (past the threshold) | Stay on #1 ("protect #1") | Lock/match #2 | Wall #2 inside first, then carry or relate underneath by call | Hook, reroute crossers, read QB | B |
| Inside (dig, drag, crosser) | Stay disciplined outside on #1 | Read opposite #2 for the post; rob #1's dig only if no vertical threat | Wall/reroute #2 inside, then curl-flat | Collision/reroute the crosser underneath | B |
| #2 in the core (TE/H-back) with wide space to #1: LOCK call | Plays #1 with less help (safety can't get over #1 if #2 goes out) | Aggressor at 6–8 yds | Aligns tight (5 or 7 technique), eyes on EMOL high/low hat | — | B |

### Cited Findings
- Trigger: corner slow-pedals reading #2. If #2 breaks out before his first vertical step, or within the first four steps of a vertical release, the corner attacks and "hammers" him. Routes breaking later belong to the vertical coverage. The 4-step trigger replaced an earlier five-yard rule. Confidence B, clinic. [Throw Deep, 2 Read Coverage](https://throwdeeppublishing.com/blogs/news/one-coverage-that-solves-a-ton-of-problems).
- Alignments in that system: corner 6–8 yds with outside leverage on #1; safeties 10–12 yds, 2 yds inside #2 (Aranda's version aligns 2 yds outside); aggressor safety 6–8 yds vs 11 personnel with Y in the core; protector 10–12 yds. B, clinic. [Throw Deep, 2 Read Coverage](https://throwdeeppublishing.com/blogs/news/one-coverage-that-solves-a-ton-of-problems).
- Safety: if #2 is not vertical, slow-pedal, then read the opposite #2 for the post, and rob #1's dig only if no vertical threat develops. LOCK call when #2 is in the core with a lot of space to #1. B. [Throw Deep, 2 Read Coverage](https://throwdeeppublishing.com/blogs/news/one-coverage-that-solves-a-ton-of-problems).
- OLB/apex: apex alignment if #2 is split, tight 5/7 technique if #2 is in the core; eyes on EMOL (high/low hat). On #2 out/flat: drop and reroute #2 inside, then drop to curl-flat, matching any flat threat while staying under #1. Inside LBs: 30 technique, hook-to-curl, reroute crossers underneath. B. [Throw Deep, 2 Read Coverage](https://throwdeeppublishing.com/blogs/news/one-coverage-that-solves-a-ton-of-problems).
- Palms summary: #2 out → corner drives and traps the route, safety helps over #1, apex expands underneath. #2 vertical → corner protects #1, safety "commonly matches No. 2", apex "carries or relates underneath according to the call". #2 inside → corner stays on the outside route, safety shifts to #1 or the inside crosser. The safety "cannot grab the vertical receiver" to make the exchange easier. B. [Football Nation USA, What is Palms](https://www.footballnationusa.com/post/what-is-palms-coverage-how-two-read-quarters-traps-the-flat).
- How offenses attack Palms: #2 pushing straight up the seam (stresses the safety), post-wheel (tests the corner), switch releases that change who is #1/#2 after the snap, motion, crossers that occupy the backside safety, and RPOs. B. [Football Nation USA](https://www.footballnationusa.com/post/what-is-palms-coverage-how-two-read-quarters-traps-the-flat).
- Threshold conflict: "If number two is vertical (past linebacker depth) stay on number one". B. [X&O Labs (search snippet; page 403)](https://www.xandolabs.com/?p=13906). This conflicts with the 4-step rule ([Throw Deep](https://throwdeeppublishing.com/blogs/news/one-coverage-that-solves-a-ton-of-problems)) and with "about five yards" (search snippet, source not verified). The sim needs to pick one.
- On #2 out, one version has the corner rob #2's out while the safety picks up #1; another has the corner attack the flat with the safety helping over #1. The outcome is the same. B. [Viqtory Palms guide (snippet)](https://www.viqtorysports.com/?p=1870); [Football Nation USA](https://www.footballnationusa.com/post/what-is-palms-coverage-how-two-read-quarters-traps-the-flat).
- The trap/squat corner concedes the hole shot (10–12 yds deep near the sideline) and is late on outside runs and bubbles (see section 1). B. [Throw Deep, trap install](https://throwdeeppublishing.com/blogs/news/installing-trap-coverage-techniques-and-coaching-points).

### Inferences
- Sim threshold (C): classify #2's release at ~5 yds depth or 4 steps (~0.6–0.8 s after the snap). `out` if lateral velocity toward the sideline dominates before that point; `vertical` if he is still stemming upfield past it; `inside` if lateral velocity toward the ball dominates. The corner's decision locks at that tick, which keeps it deterministic.

### Gaps
- No NFL playbook text found for Palms thresholds. The Throw Deep/Aranda material is college-level.

## 9. Pattern-match rules for underneath defenders (Cover 3 match, Quarters, Cover 2 match)

### Takeaway
Underneath match players play man on a key receiver until a trigger fires and zone otherwise. The curl-flat/seam/apex player matches #2: carries #2 vertical and out, walls #2 inside and gives him to the hook. The hook player matches #3 (or plays "final 3 through"). Calls ("under", "push", "smash", "fast 3", "robot") reassign players. Inside breakers are passed inward; vertical and outward routes are carried.

### Glossary (as defined in sources)
- **Wall**: keep #2 from releasing vertically inside you, without carrying him further; then check the flat and gain depth reading the QB. B. [PFN, What is Quarters](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/); [Viqtory wall-off (snippet)](https://www.viqtorysports.com/?p=34561).
- **Carry**: run with a vertical route (match man) until a deep defender takes him or the handoff point. B. [USA Football Rip/Liz (HS)](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage).
- **Collision/reroute**: reroute anything within wingspan; punch at the exit angle. B. [Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques).
- **Under**: an outside defender sees his man break inside under him, calls "under" and comes off; the next inside defender takes the in-breaker. B. [USA Football Rip/Liz](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage); [PFN](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/).
- **Push**: "I will push my man by one receiver over". The hook hands #3 to the apex, and takes over the apex's job, when #3 runs straight to the flat ("fast 3"). B. [USA Football, Cover 7](https://blogs.usafootball.com/blog/7382/college-coach-details-quarters-coverage); [PFN](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/).
- **Robot**: the hook rolls toward the middle looking for the dig, then matches bottom-up. B. [USA Football Rip/Liz](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage).
- **Zone turn**: no source with a definition was found (see Gaps).

### Cover 3 match (Rip/Liz) underneath: read → action

| Player | Read | Trigger | Action | Conf. |
|---|---|---|---|---|
| Seam / curl-flat (overhang, rotated safety on call side) | #2 | Still vertical after 3 "scootch" steps | #2 is "in the seam": carry #2 vertical (and out) | B |
| same | #2 | Not in the seam | Play Cover 3 curl-flat; read EMOL to near back; watch for "fast 3" | B |
| same | #2 out, back in the down | — | Open to the curl, hold until #2 out-leverages, then expand | B |
| same | #2 under (inside) | "Under" call | Come off #2; open and squeeze the under route toward the hooks | B |
| same | Smash (#1 short, #2 corner) | "Smash" call | Leave #2, "Hunt 1" (up-field hip of #1) | B |
| same | Fast 3 (back to the flat at the snap) with #2 vertical/out | — | "Sail": fight for width over depth, flip hips, rally to the flat | B |
| Strong hook | #3 | #3 in the down | Match #3 | B |
| same | #3 check-releases to the flat | — | Carry #3 through to the flat ("final 3 through"), since the overhang may be on #2 vertical | B |
| same | Fast 3 | — | Flood toward the fast 3, expand to the curl, push to the low inside hip of #2 | B |
| Weak hook | Fast 3 away | — | "Bingo" drop to the weak hook, read weak #2 for early in-routes; if none, push back and replace the strong hook | B |
| Hook | Under call | — | Robot to the middle for the dig, match bottom-up; opposite hook zones and matches the final 3 | B |
| Both hooks | Mesh | Double under | Both robot, end back in the hook | B |
| Hook 3 player (drive call) | Crossers | — | Takes the final crosser coming back to his side as a true zone drop | B |

Sources for the table: [USA Football, HS coordinator explains Rip/Liz](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage) (HS level, describing Saban's system); [Throw Deep, Installing Rip/Liz](https://throwdeeppublishing.com/blogs/news/installing-rip-liz-match-coverage).
- Rip/Liz numbers from the same HS source: MOF safety aligns at 14 yds and backpedals to 20. Outside "divider" is 5 yds inside the top of the numbers (ball on the opposite hash), 1 yd inside (ball in the middle), bottom of the numbers (ball on the near hash). B, HS. [USA Football 7272](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage).
- Rip/Liz requires the two seam players "to carry #2 vertically and out". B. [USA Football, Saban pattern-match Cover 3](https://blogs.usafootball.com/blog/5615/blank) (search snippet).
- Saban-level adjustment: the Mike makes a "Push" call to the apex and takes over the apex's job (inside-trail man on #2, with the safety bracketing outside). B, college. [USA Football](https://blogs.usafootball.com/blog/5615/blank) (search snippet).
- The Steelers (NFL) ran Rip/Liz match. Not verified: the page returned 403. [Steelers Depot film room](https://steelersdepot.com/2016/07/film-room-pittsburghs-ripliz-match).

### Quarters / Cover 7 underneath: read → action

| Player | Read | Trigger | Action | Conf. |
|---|---|---|---|---|
| Apex | #2 | Default | Man on #2 "first and foremost, but with exceptions"; wall #2's inside vertical release and do not keep carrying him; then check the flat, gain depth, read the QB | B (NFL explainer) |
| Apex | #1/#2 | Corner "under" call | Leave #2, carry #1 | B |
| Apex | — | Corner "smash" call | Dart out to cover #1 | B |
| Apex | #3 | Hook "push" call (#3 fast to the flat) | Take #3 to the flat; the hook takes the apex's job | B |
| Apex (Cover 7) | First to the flat | Default ("F2F") | Man the first receiver to the flat; expect #2 until "push" | B |
| Apex (Cover 7) | #2 in/out with no fast #3 | — | Take #2 across the field | B |
| Hook | Back (#3) | Back releases | Generally responsible for the back; the Cover 7 Mike has "no zone integrity (eyes on No. 3)" | B |
| Hook | Back | Back stays in to block | Middle hole at the second level, read the QB deep to short | B |
| Hook | Fast 3 | — | "Push" call, then find the new #3 and man him | B |
| ILB | Back vertical up the seam (two-high match) | — | Must carry the back vertical up the seam (weak safety is out-leveraged by the corner route) | B |
| LB carrying a vertical | — | Help arrives | Hand him off to help, or settle into the hook/curl | B |

Sources for the table: [PFN, What is Quarters (NFL two-high)](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/); [USA Football, College coach details Quarters (Cover 7)](https://blogs.usafootball.com/blog/7382/college-coach-details-quarters-coverage); [Wesley Ross, Stubbie and Stump](https://wesleyrossfootball.substack.com/p/defeating-stubbie-and-stump-coverage) (snippet); [Viqtory wall-off](https://www.viqtorysports.com/?p=34561) (snippet). The earlier report's MOD/MEG/2-Read/Robber/Switch tables cover the corner and safety side.
- "Vertical" is defined as 5, 7 or 10 yards depending on the call. This is tied to the safety's rule, not the apex. B. [PFN](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/).
- Man-match vs zone-match: in man-match a defender holds his man until that receiver's action triggers a switch; in zone-match defenders drop to an area with eyes on the QB, and the flats have a "no cover zone" where nobody is manned until the throw. Cover 7 (man-match) is vulnerable to tight splits with shallow crosses and mesh, and zone-match is recommended against those teams. B. [USA Football Cover 7](https://blogs.usafootball.com/blog/7382/college-coach-details-quarters-coverage).
- Fangio-system apex "bang-to-buzz": work hard through #2, then zone the flat. B. [MatchQuarters (snippet)](https://www.matchquarters.com/p/unlocking-the-fangio-coverage-system).

### Cover 2 match underneath
- Cover 2 OLBs wall #2 and are not expected to carry #2 vertically. B. [X&O Labs (snippet)](https://www.xandolabs.com/?p=22180).
- Cover 2 corners read #2 to the flat; with no flat threat they keep sinking under #1. B. [Coach Kou](https://coachkoufootball.substack.com/p/coaching-defense-clinic-playing-cover).
- The Tampa 2 tag "Taser" locks the Mike on #3 (NFL usage per MatchQuarters). B. [MatchQuarters, Locking the Mike in 3x1](https://www.matchquarters.com/p/locking-the-mike-in-3x1-coverage).

### Inferences
- Sim encoding (C): every underneath defender gets a `key` (#2, #3, first-to-flat, back) and a `matchUntil` rule. Vertical: carry until handoff depth D or until a deep defender is within R. Inside: pass "under" to the next inside defender. Outside: carry. Calls (under/push/smash/robot) go on a call bus resolved at fixed ticks so the result stays deterministic. Default handoff depth 10–12 yds (C; the clinic seam player zones off at 10–12, see section 2).
- Who carries a vertical #2/#3: the Cover 3 match seam player carries; the Quarters apex walls but does not carry (the safety takes #2 vertical); the Cover 2 OLB walls only; the Tampa 2 Mike carries #3 or the inside vertical deep.

### Gaps
- No public NFL playbook text (Saban/Belichick/Fangio) with exact yard thresholds was found. The best numbers are HS/college: 3 scootch steps, 4 steps, 5/7/10 yds.
- "Zone turn" is not defined in any source found.
