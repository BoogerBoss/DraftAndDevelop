# Code every zone defender as a read-action table

Every NFL zone defender can be written as the same small machine: take a landmark at a set depth, keep eyes on one key (the QB for spot-drop players, #2 or #3 for match players), classify that key's release at about 5 yards or 4 steps, then wall, carry or pass off by a per-call table, and leave the landmark only when the ball is thrown. Underneath players differ mainly in which way they go first. A **hard flat** player (Cover 2 squat corner, Cloud corner) reroutes #1 inside within **5 yards** and sits on the flat, while a **soft flat or curl-flat** player (Cover 3 Sky/Buzz) sinks to an aiming point of **12 yards at the top of the numbers** and widens only when the QB's shoulders cross his face ([Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques); [Throw Deep, trap install](https://throwdeeppublishing.com/blogs/news/installing-trap-coverage-techniques-and-coaching-points)). Deep players all obey one invariant: stay deeper than the deepest receiver in the zone until the ball is out, then drive top-down on a 45-degree angle to the receiver's inside shoulder. Cover 2 safeties align at **15 yards and work to 18** at the snap, at the top of the numbers ([Bleacher Report, Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)). The Cover 3 post safety leans **60/40** toward one seam ([SI, Seahawks Cover 3](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)). That matters for the sim because the known weaknesses of each coverage come straight out of these rules. Spot-drop Cover 3 must lose seams to four verticals, a squat corner must give up the 10–12-yard sideline "hole shot", and a Tampa 2 Mike who drops without urgency must leak the dig. Getting the rules right makes the right plays come open without scripting them. The caveat is sourcing. Almost nothing here comes from NFL tracking data or a real NFL playbook. The rules come from NFL film breakdowns (Seattle, Washington, Bowen's NFL 101 series) and college or high-school clinics, so most grade **B** (one source) and every number the engine needs beyond those is a **C** default flagged for tuning. Coverage-level material (shells, usage, landmarks for the whole call, the Rip/Liz and Quarters call tables, personnel and league tuning targets) is in the earlier report, `E:/football/reports/NFL defensive coverage review.md`, and is referenced here rather than repeated.

Confidence grades used throughout: **[A]** charting data or several agreeing sources; **[B]** one source, usually a clinic or NFL film article; **[C]** convention or engineering inference with no source, offered as a sim default to tune. Depths are yards from the line of scrimmage. Tick values assume the sim's fixed 60 Hz step.

## One shared loop drives every zone defender, with five global parameters

The earlier report sets the per-play phases (pre-snap count, depth-before-width drop, classification at about 5–7 yards, then carry/hand-off and break on the throw). This report adds the parameters each role needs. The engine should hold them in one table so that coverages differ only in data. Four facts anchor it. Underneath defenders "play with vision on the quarterback", use peripheral vision for nearby routes, and "get tight to the receiver" when the QB looks at a target near them; that comes from NFL film of Washington's Tampa 2 **[B]** ([Bullock's Film Room](https://markbullock.substack.com/p/commanders-scheme-breakdown-tampa)). The curl-flat player breaks to the flat "when quarterback's shoulders cross defender's face" and is told "don't focus on routes" **[B]** ([Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques)). The point at which a release counts as "vertical" varies by staff ("five, seven, or 10 yards") **[B]** ([PFN, What is Quarters](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/)). In a two-read clinic system, a 4-step trigger replaced an earlier 5-yard rule **[B]** ([Throw Deep, 2 Read](https://throwdeeppublishing.com/blogs/news/one-coverage-that-solves-a-ton-of-problems)). Deep players drive top-down only on the throw **[B]** ([Bleacher Report, Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)).

| Parameter | Meaning | Sim default | Range seen | Conf. |
|---|---|---|---|---|
| `runPassReadTicks` | Time spent reading high hat / low hat before dropping | 15 ticks (0.25 s), +12 ticks on play-action | none measured | C |
| `releaseClassifyAt` | When a key receiver is labelled vertical / out / under | 5 yds of stem **or** 40 ticks (≈4 steps, 0.67 s), whichever first | 3 "scootch" steps to 10 yds | B (thresholds), C (choice) |
| `verticalThreshold` per call | Depth past which #2 is a vertical threat for the safety's rule | 6 yds; MEG 5–7, MOD 5–9, 2-Read 7, Palms 5 / 4 steps | 5–10 yds | B |
| `underneathHandoffDepth` | Depth where a walled or carried vertical is handed to a deep defender | 10–12 yds (zone wall); 12–15 yds (match carry) | 10–15 | C / B |
| `breakReaction` | Delay from QB release (or shoulder commit) to driving on the ball | 9–21 ticks (0.15–0.35 s), driven by a rating | none measured | C |
| `shoulderCommit` | QB facing held toward one target long enough to drift the underneath player | 6 ticks (0.1 s) stable facing within ±15° | none measured | C |

Every decision should lock at a fixed tick and never be re-evaluated from floating-point noise. The one exception is an explicit call, such as "under", "push" or "smash", which goes on a call bus that is resolved once per tick in player-id order. That keeps the loop deterministic and replayable without losing the reactive feel.

## Underneath defenders go depth first, wall before they carry, and break on the shoulders

### Hard flat and soft flat trade the hole shot against the flat completion

Coaches teach the same flat player a "hard" and a "passive or base" technique. For Cover 2 corners that means "Trap vs. 'Soft' Squat or a Base technique" **[B]** ([MatchQuarters, Trap vs Base, Chargers/Minter](https://www.matchquarters.com/p/db-101-trap-vs-a-base-technique-cover-2-la-chargers-jesse-minter)). The hard corner physically disrupts #1's release and the timing of the pass. The clinic cost is that he is "often late on outside run actions and bubbles" and leaves a hole shot between the corner and the safety **[B]** ([X&O Labs, search snippet](https://www.xandolabs.com/?p=10430)). That hole is "usually around 10–12 yards deep" along the sideline **[B]** ([Throw Deep, trap install](https://throwdeeppublishing.com/blogs/news/installing-trap-coverage-techniques-and-coaching-points)). With no flat threat the trap corner does not stand still: he will "shuffle, pivot, and sink (a.k.a. the sail technique), and get eyes on the QB" **[B]** (same source). Read #2 to the flat, and "if #2 doesn't show to the flat, they keep sinking" **[B]** ([Coach Kou](https://coachkoufootball.substack.com/p/coaching-defense-clinic-playing-cover)). The soft or base version sinks under #1 against two verticals while the overhang carries #2 and the safety splits both, summed up as "ball brings you to the flat" **[B]** ([MatchQuarters comments](https://www.matchquarters.com/p/db-101-trap-vs-a-base-technique-cover-2-la-chargers-jesse-minter/comments)).

The Cover 3 curl-flat player is the opposite default. Pete Carroll calls him a "buzz" defender to stress "starting with depth and then buzzing to the flat if necessary" **[B, NFL]** ([SI All Seahawks](https://www.si.com/nfl/seahawks/news/seahawks-losing-the-tuff-cover-3-buzz-and-sky-scheme-battle)). The tag names only who plays that flat. Sky puts the safety in the flat, Cloud puts the corner there with the safety rolling to the deep third, and Buzz bumps a linebacker to the curl-flat while the safety drops to the hook **[B]** ([Throw Deep glossary](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-3-in-football)). A Cloud corner therefore plays hard-flat rules from outside #1. A Sky safety arrives late to a quick flat throw because he starts from depth, and the only source for that weakness is an aggregator snippet **[C]**.

| Role | Alignment | Read | Trigger | Action | Depth / landmark | Conf. |
|---|---|---|---|---|---|---|
| Hard flat (Cover 2 trap, Cloud corner) | Press or 3–5 yds, outside shade of #1 | #1 release, then #2 | Snap | Jam/reroute #1 inside; never allow outside release (it widens the safety) | Contact window 0–5 yds | B |
| same | — | #2 | #2 out/flat before his 4th vertical step | Drive downhill on #2, tackle short | Settle 5–8 yds (C) | B trigger, C depth |
| same | — | #2 | #2 vertical before 5 yds, no flat threat | Shuffle, glance #1, sail: sink under #1, eyes to QB | Sink to 10–12 yds, 1–2 yds inside the numbers | B |
| same | — | Run key | Outside run / bubble | Force, but with a late fit (cost the sim should keep) | — | B |
| Soft / base flat | 5–7 yds off (C) | QB, peripheral #2 | Snap | Open and sink under #1 | 10–12 yds under #1 | B / C |
| same | — | QB | Throw to flat, or #2/#3 already in flat when QB shoulders turn | Break down to the flat, rally and tackle | — | B |
| Cover 3 curl-flat (Sky safety, Buzz LB, apex) | Apex, outside shade of #2 | QB shoulders, peripheral #2 | Snap | Reroute anything within reach (≈1.5 yds); punch at the exit angle; eyes stay on QB | Aim 12 yds, top of the numbers | B |
| same | — | QB | Shoulders cross his face toward flat | Widen to flat, keep inside-out on flat route | Flat at 5–8 yds (C) | B |
| same | — | #2 | #2 stem vertical (wheel threat) | Do not jump flat until #2 shows not-vertical; run with the wheel | — | B |

The defaults reproduce what each technique gives up. The hard flat concedes the hole shot and arrives late on bubbles. The soft flat concedes a catch-and-tackle in front of him, which the defense accepts by design. In the sim, a hard-flat corner should not be able to reach a 12-yard sideline throw on time once he has driven on a flat route, and a soft-flat player should not be able to stop a 4-yard flat completion.

### Curl-flat and seam-flat players carry #2 only when the call says so

The clinic sources disagree on whether the flat-side underneath player carries a vertical #2, and the disagreement resolves by call. In Cover 2 the outside linebackers "are not expected to carry the #2 receiver vertically" and only wall him **[B]** ([X&O Labs, snippet](https://www.xandolabs.com/?p=22180)). Bowen's NFL description of Cover 3, on the other hand, has the curl-flat player spy #2 on any out or vertical **[B]** ([Bleacher Report, Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)). In Seattle's NFL Buzz, the down safety matched the TE's seam from his underneath zone, "gained depth and leverage on the stem", kept "one eye on Peyton", and released the seam only after the post safety had passed off a crosser; the pre-snap call is "seam alert" against 2x2 **[B, NFL]** ([SI, Chancellor](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)). An apex "catch" technique adds the mechanism. Align on #2's outside shade and catch-reroute him inside. If he goes "up or out" he is yours man-to-man, and if he goes inside you zone off to the curl. The catch kills the slot's momentum and forces the QB to put air on the seam throw **[B]** ([All Eyes DB Camp](https://alleyesdbcamp.beehiiv.com/p/how-to-defend-that-seam-routes-in-cover-3)). Fangio's NFL system names the apex rule "bang-to-buzz": work hard through #2, then zone over the flat **[B]** ([MatchQuarters, Fangio system](https://www.matchquarters.com/p/unlocking-the-fangio-coverage-system)). One college staff defines the "seam" zone as roughly 2 yards outside the hash to 2 yards inside the numbers **[B]** ([X&O Labs, snippet](https://www.xandolabs.com/?p=8033)).

| Call | #2 vertical | #2 out / flat | #2 inside | Wheel by #2 | Conf. |
|---|---|---|---|---|---|
| Cover 2 / Tampa 2 OLB | Wall inside off the line, do not carry; sink to 10–12 hook-curl | Widen under #1 only if corner is not already on it | Wall, pass to hook/Mike | Corner/safety problem | B |
| Spot-drop Cover 3 curl-flat | Reroute, then carry to 10–12 yds and release to the deep third | Widen on QB shoulders | Pass to hook, sink to curl at 12 | Must carry | B / C |
| Cover 3 "seam alert" / Soft Sky / Rip-Liz seam player | Man on #2 with outside-under leverage until the deep player declares (12–15 yds) | Man on #2 to the flat | Call "under", come off, squeeze toward the hooks | Carry | B |
| Quarters apex | Wall #2's inside release, do not carry (safety owns #2 vertical); check flat, gain depth, read QB | Man #2 to the flat ("first to the flat" in Cover 7) | Wall, then curl-flat | Carry if #2 | B |
| Fire-zone seam-flat | Cushion #2 vertical from 10–12 yds, collision | Jump any flat throw | Wall | Carry | B (earlier report) |

The sim rule for each seam-flat or curl-flat player is a `carriesVertical2` flag plus a release depth. Seattle's tape shows the price of handing this job off badly. Two Seahawks defenders ended in the same zone and left the middle hook empty, which came from curl-flat and hook communication **[B, NFL]** ([SI, Seahawks third-down film](https://www.si.com/nfl/seahawks/news/seattle-seahawks-pete-carroll-third-down-defense-struggles-film-study-los-angeles-rams)). The engine should allow that failure only through a mental-error roll, not through geometry.

### Hook and middle-hole players wall, relate to the QB's eyes, and pass crossers on

The hook defender's job in practice is to wall #2 first and then settle into the hook once the route declares **[B]** ([Viqtory, wall-off](https://www.viqtorysports.com/?p=34561)). His drop is tied to the quarterback, so that "when the quarterback stops, the linebackers stop their drop" **[B, youth clinic]** ([Youth Football Online](https://youthfootballonline.com/linebacker-zone-drop-drills)). In Buzz, the down safety plays hook-to-curl in the middle "to attack crossing routes" **[B]** ([Throw Deep glossary](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-3-in-football)). One clinic claims Cover 2's five underneath players work in a 0–7 yard band **[B]** ([Viqtory, Tampa 2](https://www.viqtorysports.com/tampa-2-coverage-in-football-explained-with-images/)). That conflicts with the 10–12 yard hook-curl landmark in the earlier report. The 0–7 figure reads as start depth, so the sim should use 10–12 as the settle depth **[C]**.

| Role | Landmark | Read | Trigger | Action | Conf. |
|---|---|---|---|---|---|
| Hook / hook-curl (zone) | 10–12 yds, 1–2 yds inside the hash on his side | QB, peripheral #2/#3 | Snap | Wall #2 if he releases inside; open toward strength | B / C |
| same | — | QB | QB sets feet (drop ends) | Stop drop at current depth, square up | B |
| same | — | QB | QB eyes / shoulders commit to a target within ~5 yds | Tighten to that receiver's throwing lane | B |
| same | — | Crosser | Crosser enters his zone | Collide if within reach; open in the crosser's direction and pass him to the next hook or middle player (zone), or carry him (match call) | B / C |
| same | — | Back | Back stays in to block | Middle hole at the second level, read QB deep to short | B |
| Middle hole (plain Cover 2) | 10–12 yds, middle | QB | — | Rob in-breakers; concedes throws 3–5 yds behind him | B |

Engine guard **[C]**: two hook defenders must not settle within about 5 yards of each other unless a mental-error roll fires. The term "zone turn" turned up in no source with a definition, so the pass-off motion above is a convention.

### The Tampa 2 Mike runs a tempo drop keyed on the inside receiver

The Tampa Mike exists to close the 3–5 yard gap behind the plain Cover 2 middle defender **[B]** ([Viqtory, Tampa 2](https://www.viqtorysports.com/tampa-2-coverage-in-football-explained-with-images/)). His drop is a "tempo" drop: he sprints through the middle only if a receiver threatens him, and otherwise slows and robs anyone running over the middle with his head on a swivel **[B]** (same). Washington's NFL film shows him dropping "just a little deeper" than the other underneath players, into "the hole between the two levels". That depth lets the safeties gain width. He opens to the three-receiver side and gains depth as the outside receiver runs a deep cross, ending "in the perfect position to match his route" **[B, NFL]** ([Bullock's Film Room](https://markbullock.substack.com/p/commanders-scheme-breakdown-tampa)). Against Tampa 2 the offense expects the Mike to "open up the #3 receiver" **[B]** ([Alex Byrne, Bucs install](https://alexbyrne.substack.com/p/bucs-pass-install)). Once he attaches to a vertical "it's like man coverage". He is beatable when he gains depth "without urgency", which lets a dig slip behind or in front of him, and a clear-out route over his head empties the deep middle because he "cannot see the ball" **[B]** ([Emory Wilhite](https://emorywilhite.substack.com/p/how-to-throw-down-the-middle-against)). Published depth figures conflict: 10–12 yards for the inside seam, 12–15 yards opening to strength, and about 7 yards straight back **[B/C]** ([xsosfootball](https://www.xsosfootball.com/?p=7557); [Football Advantage](https://footballadvantage.com/?p=434)). The NFL "Taser" tag locks the Mike on #3 instead of running the pole **[B]** ([MatchQuarters, Locking the Mike](https://www.matchquarters.com/p/locking-the-mike-in-3x1-coverage)).

| State | Read | Trigger | Action | Depth | Conf. |
|---|---|---|---|---|---|
| RunCheck | OL hats, back | Low hat or run read in `runPassReadTicks` | Abort drop, fit as box LB (draw beats him because his first step is depth) | — | B / C |
| Open | #3 (inside receiver to strength) | Snap + high hat | Open hips toward #3 / trips side | — | B |
| Sprint | #3 or any inside receiver | Vertical past 8–10 yds into the deep middle | Run with him man-style, inside-trail, until safety depth | Carry to 18–20 yds | B / C |
| Settle | QB | No vertical in the middle by 10–12 yds | Slow, eyes on QB, rob digs and crossers entering his window | 10–12 (sim default 12) | B / C |
| Match cross | Outside receiver | Deep cross enters his window | Gain depth and match | 12–15 | B |
| Flip | QB | QB eyes come back weak | Redirect hips weak (rating-gated) | — | B |
| Taser tag | #3 | Snap | Man on #3, no pole run | — | B |

### Palms and Cover 2 Read resolve #1 and #2 by #2's fourth step

In 2-Read the corner slow-pedals reading #2. If #2 breaks out before his first vertical step, or within the first four steps of a vertical stem, the corner "hammers" him. Routes that break later belong to the vertical coverage. The 4-step rule replaced an earlier 5-yard rule **[B, college]** ([Throw Deep, 2 Read](https://throwdeeppublishing.com/blogs/news/one-coverage-that-solves-a-ton-of-problems)). In the same system the corner aligns at 6–8 yards with outside leverage on #1. Safeties align at 10–12 yards, 2 yards inside #2 (Aranda puts them 2 outside), and an aggressor safety plays at 6–8 against 11 personnel with the Y in the core. The apex aligns over #2 if #2 is split, or in a tight 5 or 7 technique with eyes on the end man's high or low hat if #2 is in the core. Inside linebackers play hook-to-curl and reroute crossers **[B]** (same). The Palms summaries agree on the outcome. #2 out means the corner traps and the safety caps #1. #2 vertical means the corner "protects #1" and the safety matches #2. #2 inside means the corner stays outside and the safety shifts to #1 or the crosser. The safety "cannot grab the vertical receiver" to ease the exchange **[B]** ([Football Nation USA, Palms](https://www.footballnationusa.com/post/what-is-palms-coverage-how-two-read-quarters-traps-the-flat)). One source sets the vertical threshold at "past linebacker depth" instead **[B]** ([X&O Labs, snippet](https://www.xandolabs.com/?p=13906)); the sim uses 4 steps (40 ticks) or 5 yards, whichever comes first, and locks the corner's choice at that tick **[C]**.

| #2 release (locked at 40 ticks / 5 yds) | Corner | Safety | Apex | Hook | Conf. |
|---|---|---|---|---|---|
| Out / flat | Drive downhill, trap #2 | Gain width, cap #1 over the top | Expand underneath to curl, stay under #1 | Hook-to-curl, reroute crossers | B |
| Vertical | Stay on #1 (deep quarter) | Lock #2, inside leverage | Wall #2 inside, then carry or relate by call | Hook, read QB | B |
| Inside | Stay outside on #1 | Read the opposite #2 for the post; rob #1's dig only if no vertical | Wall #2 inside, then curl-flat | Collide the crosser | B |
| #2 in core, wide split to #1 (LOCK) | Plays #1 with less help | Aggressor at 6–8 | Tight 5/7 technique, read EMOL hat | — | B |

Offenses attack Palms with #2 pushing straight up the seam, post-wheel against the corner, switch releases that change who is #1 and #2 after the snap, motion, crossers that occupy the backside safety, and RPOs **[B]** ([Football Nation USA](https://www.footballnationusa.com/post/what-is-palms-coverage-how-two-read-quarters-traps-the-flat)). The sim should make switch releases legitimately hard by fixing receiver numbering at the snap and updating it only at the classify tick.

### Pattern-match vocabulary maps to five engine verbs

The match calls (Rip/Liz, Quarters, Cover 7, Cover 2 match) reuse a small vocabulary, and each term can be one engine verb. **Wall** keeps #2 from releasing vertically inside you without carrying him, then checks the flat and gains depth reading the QB **[B]** ([PFN](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/)). **Carry** runs with a vertical until a deep defender takes him **[B]** ([USA Football, Rip/Liz HS](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage)). **Collision** reroutes anything within wingspan with a punch at the exit angle **[B]** ([Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques)). **Under**: the outside defender sees his man break inside, calls it, and comes off while the next inside defender takes the in-breaker **[B]** ([USA Football 7272](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage)). **Push** means "I will push my man by one receiver over": when #3 runs straight to the flat ("fast 3") the hook hands #3 to the apex and takes over the apex's job **[B]** ([USA Football, Cover 7](https://blogs.usafootball.com/blog/7382/college-coach-details-quarters-coverage)). **Robot** sends the hook toward the middle looking for the dig, then he matches bottom-up **[B]** ([USA Football 7272](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage)).

The Rip/Liz underneath details below extend the earlier report's Match 3 paragraph and come from a high-school coordinator describing Saban's system, so they grade **[B]** with an NFL lineage (the Steelers ran it, though that page returned 403) ([USA Football 7272](https://blogs.usafootball.com/blog/7272/high-school-coordinator-explains-the-details-of-rip-liz-coverage); [Throw Deep, Rip/Liz install](https://throwdeeppublishing.com/blogs/news/installing-rip-liz-match-coverage)).

| Player | Key | Trigger | Action | Conf. |
|---|---|---|---|---|
| Seam / curl-flat | #2 | Still vertical after 3 "scootch" steps | #2 is "in the seam": carry vertical and out | B |
| same | #2 | Not in the seam | Plain Cover 3 curl-flat; read EMOL to near back; watch for fast 3 | B |
| same | #2 out, back in the down | — | Open to curl, hold until #2 out-leverages, then expand | B |
| same | #2 under | "Under" | Come off, squeeze the under route toward the hooks | B |
| same | Smash (#1 short, #2 corner) | "Smash" | Leave #2, hunt #1's up-field hip | B |
| same | Fast 3 with #2 vertical/out | — | "Sail": width over depth, flip hips, rally to the flat | B |
| Strong hook | #3 | #3 in the down | Match #3 | B |
| same | #3 check-release to flat | — | Carry #3 through to the flat ("final 3 through") | B |
| same | Fast 3 | — | Flood toward it, expand to curl, push to #2's low inside hip | B |
| Weak hook | Fast 3 away | — | "Bingo" to weak hook, read weak #2 for early in-routes; if none, replace strong hook | B |
| Hooks | Under call / mesh (double under) | — | Robot to middle for dig, match bottom-up; on mesh both robot and finish in the hook | B |
| Hook (drive call) | Crossers | — | Take the final crosser back to his side as a true zone drop | B |

Quarters underneath rules come from an NFL-focused explainer and a college Cover 7 clinic **[B]** ([PFN](https://www.profootballnetwork.com/what-is-quarters-coverage-the-basic-xs-and-os-behind-the-nfls-two-high-revolution/); [USA Football 7382](https://blogs.usafootball.com/blog/7382/college-coach-details-quarters-coverage)). The apex is man on #2 "first and foremost, but with exceptions". He walls #2's inside vertical and does not keep carrying, leaves #2 to carry #1 on the corner's "under" call, darts out to #1 on "smash", and takes #3 to the flat on the hook's "push". In Cover 7 he mans the first receiver to the flat. The hook is generally responsible for the back. The Cover 7 Mike has "no zone integrity (eyes on No. 3)". If the back stays in, the hook plays the middle hole reading the QB deep to short. An inside linebacker in two-high match must carry a back vertical up the seam, because the weak safety is out-leveraged by the corner route. A linebacker carrying a vertical hands him to help on arrival or settles into the hook-curl. Man-match versions are vulnerable to tight splits with shallow crosses and mesh, and the clinic recommends zone-match against those teams; zone-match leaves the flats a "no cover zone" until the throw **[B]** ([USA Football 7382](https://blogs.usafootball.com/blog/7382/college-coach-details-quarters-coverage)). Cover 2 match is the simplest: the outside linebackers wall #2 only, the corners read #2 to the flat and otherwise sink under #1, and Taser locks the Mike on #3 **[B]** (sources above).

## Deep defenders stay deeper than the deepest threat and break only on the throw

### The Cover 3 corner owns everything vertical in his third and funnels inside breaks

Bowen's NFL 101 has Cover 3 corners at "seven to eight yards" off or in press-bail, a press alignment that opens and sinks at the snap. The corner "plays any vertical concepts, splitting two verticals to the same side", and funnels deep inside breaks (dig, post) to the free safety **[B]** ([Bleacher Report, Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)). Seattle's nickel version presses with an outside shade and pattern-matches any vertical stem. Against Smash, the same corner drops #1's hitch and sinks to take #2's corner route **[B, NFL]** (same; consistent with the Saban Smash exception in the earlier report). An open-side corner against a slot formation "flat-foot reads the three-step game" before pedalling to keep his cushion **[B]**. On some calls the closed-side (TE-side) corner is contain/force: he clears his TE key, then bails **[B]** (same). Cal's deep-third technique uses a crossover run to "stay on top of the vertical routes", turns underneath to high-point rather than speed-turning, and has the nickel carry the wheel so the corner keeps his third **[B, college]** ([MatchQuarters, Cal](https://www.matchquarters.com/p/deep-third-technique-vs-4-load-wheel-hezekiah-masses-cal)). No source gave an NFL rule for coming off to a curl or comeback, or for handling double moves, so those rows are **[C]**.

| Read | Trigger | Action | Depth / landmark | Conf. |
|---|---|---|---|---|
| Alignment | Pre-snap | Off 7–8 yds outside leverage, or press-bail; flat-foot read vs 3-step-likely open-side look | — | B |
| Run/pass key (closed-side force calls only) | TE blocks down / reach | Contain/force, then bail on pass | — | B |
| #1 vertical | Snap | Bail with crossover run, stay on top | Cushion = max(7, deepest receiver in third + 2) until the throw; landmark 1–2 yds inside the numbers | B / C |
| Two verticals in his third (#1 and #2 outside the hash) | Both past 10 yds | Split them at depth, favour #1; post safety takes the seam | — | B |
| Dig / post by #1 | Inside break past 12 yds | Funnel to post safety, do not chase inside; zone back to the third | — | B |
| Curl / comeback by #1 (≤12 yds) | No other vertical threat in his third **and** QB set to his side | Drive on the **release**, not the break | — | C |
| Smash (#1 hitch, #2 corner) | #2 breaks outside at 10–12 yds | Leave hitch, sink to the corner route | — | B |
| Wheel by #2 / back | Wheel turns up | Hand to the nickel/curl-flat carrier; corner keeps the third | — | B |
| Double move (stop-and-go) | — | Unbeatable if he waits for the release; a `gamble` trait lets him jump the break and get beaten | — | C |

### The Cover 3 post safety leans 60/40 and must lose a seam to spot-drop four verticals

The post safety's technique is "similar to Cover 1". He must "gain depth to create a downhill, 45-degree angle" to the post or dig, reach "the bottom of the numbers" against an outside 9, and "split the formation" against a slot set **[B]** ([Bleacher Report, Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)). Seattle leaned him "60-40 in his middle deep 1/3 to one seam" while the down safety "matches the second seam route from his underneath zone". The source states the shell is "weak down the seams, and therefore especially vulnerable to four vertical routes" **[B, NFL]** ([SI, Chancellor](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)). Carroll's Soft Sky answer makes it explicit. A pre-snap "zebra" (seam alert) call, mostly against 2x2 with an in-line TE, sends the down safety with the second seam, and the post safety shades 60/40 away from him and "stays over the boundary seam and prevents any post" **[B, NFL]** ([USA Football, Soft Sky](https://blogs.usafootball.com/blog/7141/soft-sky-how-pete-carroll-defends-four-verts-from-middle-of-the-field-close)). The QB's counter-read, throwing the seam away from the side the safety cheats to, comes only from coaching material **[C]** ([Throw Deep, five plays that beat Cover 3](https://throwdeeppublishing.com/blogs/football-glossary/five-plays-that-beat-cover-3)).

| Read | Trigger | Action | Depth / landmark | Conf. |
|---|---|---|---|---|
| Pre-snap | Seam alert / Soft Sky called | Shade 60/40 away from the seam carrier | Align 12–15 yds | B |
| Pre-snap | No carrier | Shade 60/40 to trips / field side (convention) | 12–15 | C |
| OL hats → #2/#3 verticals → QB | Snap | Gain depth, stay square, never wider than the far hash before the throw | Settle 18–20; depth ≥ deepest inside vertical + 3 | B / C |
| Two seams, one carried | Both #2 vertical past 10 yds | Take the uncarried seam | — | B / C |
| Two seams, none carried (spot-drop) | Same | Stay in the middle, read QB eyes, break on release; one seam completes by design | — | C |
| Post / dig | Inside break | Downhill 45° to the receiver's inside shoulder on the throw | — | B |
| Outside 9 | Throw | Reach the bottom of the numbers by arrival (tune range: ~17 yds lateral in a ~1.4 s air time plus reaction) | — | B / C |

The earlier report already framed four verticals as a test case. Here it becomes a hard acceptance test: spot-drop Cover 3 with the post safety on these rules should give up seam completions against 4-verts, and a seam-alert call should cut them sharply.

### The Cover 2 half safety keys #1's release and must not drift past 18–20 yards

Bowen gives the clearest NFL numbers in the whole research set. Tampa 2 safeties "align at a depth of 15 yards and work to 18 yards at the snap", landmark the top of the numbers, and stay square to the QB against 4-verts. "Green 2" starts them at 18 pre-snap, and one safety playing "30 yards off the ball" was an error that opened the window **[B, NFL]** ([Bleacher Report, Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)). The safety's key is #1's release. An outside release with a wide split means fade or comeback, leaving no room for a deep out or 7. An inside release to a vertical stem means dig, 7 or post. A flat or inside release means 3-step slant or shallow. If the receiver blocks, eyes go inside and the safety fills the alley. "Red 2" safeties flat-foot read through run/pass keys and drive top-down on 3-step throws. Corners must jam #1 inside because an outside release "will widen the safeties off their landmarks" **[B]** (same). Tampa 2 safeties own only the deep zone outside the hashes, and the Mike takes the middle **[B]** ([Wikipedia, Zone defense](https://en.wikipedia.org/wiki/Zone_defense_in_American_football)). The 2-Man squeeze rule in the earlier report carries over: a half safety with two threats squeezes to the remaining deep threat once one breaks shallow.

| Read (#1 release, then #2) | Trigger | Action | Depth / width | Conf. |
|---|---|---|---|---|
| Alignment | Pre-snap | 15 yds (18 on "Green"); flat-foot on "Red" | — | B |
| #1 outside release, wide split | First 3 steps | Widen toward the top of the numbers; expect fade/comeback | Work to 18 | B |
| #1 inside release, vertical stem | — | Play dig, 7, post from inside-out | 18, between hash and numbers | B |
| #1 flat / inside short | — | Drive top-down on 3-step / shallow | — | B |
| #1 blocks | — | Eyes inside, fill the alley | — | B |
| Two verticals in his half | Both past 10 yds | Position at the midpoint of the two stems, clamped hash-to-numbers, biased outside on #1 outside release | 18–20, never past ~22 | C |
| One of two threats breaks shallow | Break | Squeeze to the remaining deep threat | — | B |
| Post from his side's #2 (plain Cover 2) | Nothing vertical outside him | Take the post; otherwise the post seam is open by design | — | C |
| Throw | Release | Drive top-down | — | B |

The honey hole between a squat corner at 10–12 and a half safety at 18 is a convention, not documented in the fetched sources **[C]**. In the engine it falls out of the hard-flat table and the safety's widening speed, so no special rule is needed.

### Quarters deep players read #2 against a per-call vertical depth

The earlier report's Quarters table (MOD, MEG, 2-Read, Robber, Switch, Solo, Poach) holds the call logic. Three deep-player details are new. First, "every defense will have a point considered 'vertical'", whether five, seven or ten yards, and clinic examples include 5 yards, about 7 and "more than 8" **[B, conflicting]** ([X&O Labs](https://www.xandolabs.com/?p=7659); [Viqtory](https://www.viqtorysports.com/?p=8549)). Second, an eye rule seen only in a clinic snippet says to "watch the QB thru 3 steps before snapping eyes back to #1", and "if #2 is vertical — lock on #2" **[C]** ([Scribd Cover 4](https://www.scribd.com/doc/208458722/Cover-4)). Third, the corner plays MOD on #1 (cover deep, zone off to the deep fourth if #1 is short or inside) with inside leverage against double posts, and run fits can involve "as many as nine players" **[B]** ([Viqtory, Cover 4](https://www.viqtorysports.com/cover-4-in-football-coverage-guide/)).

| Player | Read | Trigger | Action | Default | Conf. |
|---|---|---|---|---|---|
| Safety | Run/pass via #2 | #2 blocks / low hat | Fill (alley or gap by call) | — | B |
| Safety | #2 | Vertical past `verticalThreshold` | Lock: man on #2 with inside leverage | 7 yds (MEG 5–7, MOD 5–9) | B |
| Safety | #2 | Out / under before threshold | Eyes to #1, rob his inside break; if #1 also short, eyes to QB, find work | — | B |
| Safety | Read-step timing | Snap | Flat-foot / slow-pedal for ~3 QB steps, then commit | 36–54 ticks (0.6–0.9 s) | C |
| Safety (lock) | Deep cross by #2 | Crosser heads to far side | Pass to the opposite safety if that safety's #2 is not vertical; else carry | — | C |
| Corner | #1 | Vertical | Man, inside-over leverage | — | B |
| Corner | #1 | Short / inside | Zone off to the deep quarter, look for #2 vertical | — | B |
| Corner | Double posts | — | Inside leverage on #1 | — | B |

### The Cover 1 free safety is a lone post who never declares early

In Cover 1, corners align on the outside shoulder and "funnel those receivers" to the deep middle. The free safety must "take away the seam/post" with clean angles and needs "range and ball skills" **[B, NFL]** ([Bleacher Report, Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)). A "jump" call lets him cut a short motion route at the receiver's inside shoulder while a corner replaces him deep **[B]** (same). The source puts off-man corners at 7–8 yards. He cannot help both sides when two receivers threaten opposite seams **[C]** ([USA Football, island corner](https://blogs.usafootball.com/blog/6609/how-to-protect-the-cornerback-on-an-island)). The sim uses 12–14 yards at the snap and a 15–18 yard settle depth, with eyes on the QB and no man assignment **[C]**. He breaks on the QB's front-shoulder turn plus release and takes an angle to the inside shoulder without over-running **[B for the angle]**. Two opposite seams, or a post paired with a route that holds him, should beat him by design.

### Rotation and disguise are alignment records that move on the snap

Little new exists beyond the earlier report's rotation paragraph. Two-high shells do not imply two-high coverage, since many teams show two-high and rotate at the snap **[B]** ([Sharp Football](https://www.sharpfootballanalysis.com/analysis/defense-blitz-coverage-staley-fangio-2022-sharp-football-preview/amp/)). Seattle's strong safety often plays the hook "from depth, which can disguise the coverage pre-snap" **[B, NFL]** ([SI, Chancellor](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)). The engine rule **[C]** is that rotation starts on the snap tick. A safety rotating down from 12–14 yards needs about 1.0–1.5 s (60–90 ticks) to reach a curl-flat landmark at 10–12. That delay leaves a brief seam and flat window, the counterplay a late rotation should give up. The safety rotating to the post starts at his shell depth and works to 18–20. Disguise costs depth and time, never correctness: a disguised defender runs the same table from a worse starting point.

### Breaking on the ball is the same rule for every deep player

The sources agree on four techniques. Deep players drive "top-down" on the throw **[B]** ([Bleacher Report, Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)). They take a downhill 45-degree angle to post and dig **[B]** ([Bleacher Report, Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)). They aim at the inside shoulder and do not over-run **[B]** ([Bleacher Report, Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)). They turn underneath to high-point rather than speed-turning **[B, college]** ([MatchQuarters, Cal](https://www.matchquarters.com/p/deep-third-technique-vs-4-load-wheel-hezekiah-masses-cal)). The engine trigger for deep zone players is the QB's release, never the receiver's break **[C]**. The pursuit target is the predicted catch point, offset toward the receiver's inside-upfield shoulder, after `breakReaction`. The only documented player who leaves a deep-ish responsibility before the throw is an underneath match player. Chancellor peeled off his carried seam to an underneath receiver once the post safety was over the top **[B]**.

## Run force belongs to whoever owns the flat on that side

The Sky, Cloud and Buzz tags name the strong-side run-force player as well as the flat player **[B]** ([SI All Seahawks](https://www.si.com/nfl/seahawks/news/seahawks-losing-the-tuff-cover-3-buzz-and-sky-scheme-battle); [Throw Deep glossary](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-3-in-football)). In base Cover 3 the strong safety walks down as the primary force while the linebacker bumps to curl-flat **[B]** ([Bleacher Report, Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)). In Seattle's 3-4 structure, the weak-side SAM is both force player and curl-flat defender, and when he is out of position the alley opens **[B, NFL]** ([SI, Hurtt/Stick](https://www.si.com/nfl/seahawks/news/how-clint-hurtts-3-4-seahawks-defense-can-lean-on-pete-carrolls-stick-experience-part-1)). The Cover 3 curl-flat player's run gap is outside #2 **[B]** ([Glazier, Cassity](https://www.glazierclinics.com/football-coach-resources/cover-3-breakdown-elite-curl/flat-defender-techniques)). Chancellor, as the Buzz safety, had an A-gap fit against play-action. He read his triangle, honoured the fake, then switched to pass on the OL's high hats and the TE's vertical release **[B, NFL]** ([SI, Chancellor](https://www.si.com/nfl/seahawks/gm-report/analysis-kam-chancellor-super-bowl-xlviii-and-how-seahawks-play-cover-3)). Cover 2 safeties fill the alley "between cornerback and edge of formation", and in a slot look the strong safety fills the closed-side C gap **[B]** ([Bleacher Report, Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2)). Quarters teams call Sky (Four Read) on first down to get a nine-man box **[B]** ([MatchQuarters, Match Quarters pt 2](https://www.matchquarters.com/p/how-i-teach-match-quarters-pt-2)).

| Call | Force (outside) | Alley / inside fill | Deep run support | Conf. |
|---|---|---|---|---|
| Cover 3 Sky | Rotated safety | Hook LB | Post safety, last line, late | B |
| Cover 3 Buzz | Curl-flat LB / nickel | Down safety (hook; gap fit vs PA) | Post safety | B |
| Cover 3 Cloud | Cloud corner | Rotated safety | Post safety | B / C |
| Cover 3, closed-side corner call | Corner (then bails on pass) | Curl-flat | Post safety | B |
| Cover 2 / Tampa 2 | Squat corner (late on outside runs) | Half safety in the alley; closed-side C gap from SS in slot looks | — | B |
| Quarters / Sky-Four | Apex / OLB | Both safeties off #2's release (up to 9 in the fit) | — | B |

The run/pass decision for every zone player is a high-hat / low-hat read over `runPassReadTicks`. The read window lengthens on play-action, and that delay costs drop depth **[C]**. That one parameter reproduces the Chancellor play: an eye-discipline rating sets how far and how long a defender bites. The research found no measured read time and no measured safety fit timing. One engine convention reproduces the light-box cost of two-high shells: each extra yard of safety depth adds about 0.15 s (9 ticks) to his run fit **[C]**.

## No public data measures zone defenders, so tune outcomes instead of positions

No public NGS, PFF or SIS figure was found for underneath defender depth at the throw, break or reaction time, flat-throw completion rate by coverage, safety depth at the snap, or safety closing speed. NGS credits targets to the nearest defender at arrival and has coverage-responsibility models that label zones, including the flat, but it does not publish per-zone numbers **[B]** ([NFL.com, NGS 2025 metrics](https://www.nfl.com/_amp/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season); [AWS, NGS coverage](https://aws.amazon.com/blogs/media/nfl-next-gen-stats-and-aws-decode-defense-coverage-patterns)). Academic tracking work models defender positioning but released no zone summaries usable here **[B]** ([arXiv 2406.17220](https://arxiv.org/html/2406.17220v2)). The usable numbers are outcomes, and the earlier report's tuning table already holds most of them (coverage mix, aDOT 6.6 against two-high, 20+ air-yard share ~9%, 15+ air-yard results against two-high).

Three additions belong in `tools/tune`. ESPN/NGS counted two deep safeties on **45.9%** of 2024 dropbacks, the highest since 2016 **[A]** ([ESPN](https://www.espn.in/nfl/story/_/id/41530933/nfl-quarterbacks-passing-decline-patrick-mahomes)). That figure sits between TruMedia's ~34.6% two-high *coverage* and the ~63% two-high *look* figure, because each counts something different, so the sim must report all three under their own definitions and never merge them. PFF defines an explosive pass as a 15+ yard completion, and teams allowing an explosive-pass rate of **16.0% or more** missed the playoffs 87% of the time since 2014 **[B]** ([PFF](https://www.pff.com/news/nfl-draft-trends-how-explosive-play-rate-influences-defensive-back-picks)). A league-average sim defense should sit comfortably below that line. The engine should also hit about **1 yard lower aDOT against two-high than against single-high**, an inference from the TruMedia trend rather than a published split **[C]** ([CBS Sports/TruMedia](https://www.cbssports.com/nfl/news/whats-really-behind-the-nfls-offensive-struggles-through-two-weeks-and-how-they-can-be-fixed)).

Because the defender rules have no direct calibration data, the most valuable checks are scenario tests that assert *which* receiver comes open rather than how far a defender dropped.

| Scenario test | Expected result if the rules are right | Conf. of expectation |
|---|---|---|
| 4 verticals vs spot-drop Cover 3 | One seam open on most reps; post safety ends between seams | B |
| 4 verticals vs Cover 3 seam alert / Rip-Liz | Seam windows shrink sharply; outside 9s contested by corners | B |
| Smash vs Cover 2 trap corner | Corner route open in the 10–12 yd hole along the sideline | B |
| Smash vs Rip/Liz | Corner drops hitch, takes corner route; hitch completes short | B |
| Clear-out post + dig vs Tampa 2 with low-urgency Mike | Dig completes behind the Mike | B |
| Same vs high-urgency Mike | Dig contested; clear-out carried | B |
| Flat route vs Cover 3 curl-flat | Completion, tackle within ~3–5 yds after catch | B / C |
| Bubble / outside run vs hard-flat corner | Late force, positive yardage | B |
| Mesh vs Cover 7 man-match | Crossers come free more often than vs zone-match | B |
| Play-action vs low eye-discipline Buzz safety | Seam behind him opens | B |

Each test should run seed-fixed in the headless tuner, with the state hash checked across reruns. That turns the qualitative weaknesses the sources describe into regression tests that hold while the numbers are tuned.

## Conclusion

The most useful finding is that the per-role rules are more consistent than the coverage names suggest. Every underneath player is one of three types: hard flat (contact, then sit), curl-first (depth, then widen on the shoulders), or hook (wall, then relate to the QB's eyes). Every deep player obeys the same invariant of depth over the deepest threat until the release. What separates Cover 2, Cover 3, Tampa 2, Palms and the match calls is mostly the `carriesVertical2` flag, the per-call vertical threshold, and who owns the flat for run force. That means the defensive AI can be about a dozen parameterised behaviours driven by data rows, and a new coverage is a new row rather than new code. The open question is calibration. The geometry is well described, but reaction times, read windows and settle depths are engineering defaults, not measurements.

The research also turned up a design choice worth making on purpose. The sources consistently tie each coverage's weakness to a specific *disciplined* behaviour: the hard-flat corner's commitment, the post safety's refusal to choose a seam, the Mike's depth-first drop. Those weaknesses should come from correct play, not from AI mistakes. Mistakes (biting on play-action, two hooks in one zone, a corner jumping a double move) belong on separate, rating-driven rolls. Keeping the two apart lets the offence learn real NFL answers to each coverage, and lets players feel defender quality as discipline rather than as speed. If NFL Big Data Bowl tracking data is processed later, the first values to replace are `breakReaction`, underneath settle depth at the throw, and Cover 3 post-safety depth, because the scenario tests above are most sensitive to those three.
