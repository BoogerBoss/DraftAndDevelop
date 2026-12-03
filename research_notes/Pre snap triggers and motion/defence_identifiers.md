# Defensive pre-snap identifiers: offensive tells, formation checks, tendencies and reliability

Compiled 2026-12-02. Scope: NFL and major-college, 2010-2026. Material from before 2010, or undated pieces that look older, is tagged **[older]**. This file builds on `E:\football\research_notes\Pre-snap reads catalogue\catalogue.md` (sections 2 and 4.1). It does not repeat that list. It adds rules, triggers, reliability figures and sources. Check names differ by staff. Generic labels are used first, with staff names in brackets.

Source quality key: **[fetched]** means the page was read this session. **[snippet]** means only a search-result summary was seen. Treat snippet-only claims as weaker.

---

## Q1. Offensive tells by player (OL, backs, TE, receivers, QB)

### Takeaway
Only a few individual tells have public numbers behind them, and those numbers are large when the tell is real. The best case is a 2025 NFL tackle whose hand position split pass from run 90/78 over about 440 snaps. Most "rules" are coaching heuristics: back depth 8 yds vs 5 yds, tight vs wide splits, plus splits. They are scheme-specific, and good offences teach players to hide them. A sim should make tells a per-player, per-team trait with a strength value, not a league-wide rule.

### Cited Findings

**OL stance and weight**
- Ryan Paganetti (analytics consultant; worked with Eagles, Jaguars, Raiders) charted 2025 Patriots RT Morgan Moses in shotgun on early downs, in run-or-pass-plausible situations. Hands together in a two-point stance: pass on **90% of 202 plays**. Hands apart: run on **78% of 238 plays**. Paganetti says he found the tell from Moses's prior season with the Jets, and the Raiders used it in their 2025 Week 1 win. Another team's player asked him to keep it quiet. Seattle's use of it in Super Bowl LX is **unconfirmed**. The article notes three early-down sacks with Moses's hands together. This is a one-analyst X post reported by a blog — [BroBible, 18 Nov 2026](https://brobible.com/sports/article/morgan-moses-patriots-super-bowl-lx-hands-tell-pass-run/) [fetched]
- Former NFL QB Matt Cassel lists the sources of tells: formation; "differences between run sets and pass sets"; OL and TE alignment; and "pressure applied to the front hand". He says defences calling out an offence's plays happens "maybe three or four times in a season, depending on the team", usually by veteran film-study defenders (Luke Kuechly is his example). Defenders are sometimes wrong, and offences exploit over-pursuit, e.g. with a pop pass — [NBC Sports Boston, Cassel, 9 Nov 2022](https://www.nbcsportsboston.com/nfl/new-england-patriots/cassel-are-patriots-tipping-plays-inside-the-nfls-guessing-game/273042/) [fetched]
- 2018: broadcaster Chris Spielman (ex-LB) said Lions LT Taylor Decker's head movement gave run vs pass away: head "inside" = run, eyes up = pass. Decker said he looks at whoever he is blocking on every play type and thinks "many players do something similar" — [PFT, 20 Sep 2018](https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/lions-tackle-taylor-decker-not-worried-hes-tipping-plays) [fetched]
- Coaching material says the run stance must match the pass stance, because defenders watch for "tipping". Changed stances are allowed only in short yardage, goal line and obvious passing situations. A scouting example cites a guard in a two-point stance, slightly deeper off the ball and on his heels, as a pass clue — [Active.com, "The 3 Stances of Offensive Linemen"](https://www.active.com/football/Articles/The_3_Stances_of_Offensive_Linemen.htm) [snippet]
- A defensive line scouting guide defines "tells" as pre-snap mannerisms that identify pass or run. It warns against adding one-off tells to the scouting report without checking them on more film — [D-Line Examples, "How to create a scouting report"](https://dlineexamples.substack.com/p/d-line-examples-066) [snippet]
- Coaching sources disagree on heel weight in a two-point stance. Some say heels never down; some say weight split between heels and balls of the feet. So "heels = pass" is a team-specific tell, not a universal one — [search results across OL stance guides, incl. Glazier Clinics](https://glazierclinics.com/football-coach-resources/free-football-drills-offensive-line-proper-stance-guards-tackles) [snippet]
- The reverse direction (offence reading DL tells), as a size check on how strong tells can be: Rams RG Austin Blythe said the 2018 Cowboys tipped "90 percent" of their defensive plays. Cues were a DT aligned wider (slant), a DT shaded to the tackle (stunt), which hand was down, and a player leaning. The Rams used them to pick runs and set up for stunts — [CBS Sports, 18 Jan 2019](https://www.cbssports.com/nfl/news/cowboys-tipped-90-percent-of-their-defensive-plays-to-rams-with-obvious-tips-and-tells) [fetched]

**Back depth and offset**
- Matt Bowen (ex-NFL safety), "Inside the playbook: RB alignments". Back at **8 yds = "high run alert"**; back shortened to **5 yds = "high pass alert"**. Any offset back: alert for "divide" motion into the core (to a bunch). Strong I: Power O (guard pulls, FB kicks out). Base I: lead strong/open and play-action. Dot (back directly behind QB under centre): always alert for boot. Back "chowed" at the outside leg of the tackle: set to release into the route, so pass. **[older: dated 19 Jun 2012]** although the URL shows 2026 — [National Football Post, Bowen](https://www.nationalfootballpost.com/2026/05/29/inside-the-playbook-rb-alignments) [fetched]
- In a traditional shotgun set, defences can expect most runs to go **opposite the back's side**, because a zone back aligns opposite his run side. Pistol "removes much of that predictability" — [search summary of a Texas HS coaching piece](https://texashsfootball.com/?p=40497) [snippet]; X&O Labs (Mike Kuchar) calls the offset back's location "a viable tell" for run location — [X&O Labs](https://www.xandolabs.com/?p=17625) [snippet; page 403]
- Ohio State example: mid-zone more often with the back offset; Duo or Wide Zone more from pistol or under centre. Back position tells the scheme as well as the side — [Rivals, "Fulton analysis: run game defined"](https://ohiostate.rivals.com/news/fulton-analysis-run-game-defined) [snippet]
- How defences code it (2021, Jenks HS DC Adam Gaylor; method used in Hudl). Tailback "Plus" = offset to run strength, "Minus" = offset away, "Pistol", "Dot". Y / H-back "Near / Far / Home" relative to run strength. For core TEs, the horizontal spot is Seal (outside the OT), Snug (crossing the OT's body) or Sniff (B gap to C). RB depth relative to QB is 0, 1 or 2. Run tendencies are then cross-tabbed by this RB + Y relationship — [Hudl blog, Gaylor, 26 Aug 2021](https://hudl.com/blog/what-studying-the-y-tailback-relationship-reveals-for-run-tendencies) [fetched; HS level, but the coding method matches pro and college charting]

**Receiver splits (the numbers rules)**
- **Plus split** (2-3 yds outside the top of the numbers): the defender can take away inside-breaking routes by alignment and use the sideline as help. With an outside release, only comeback and fade remain realistic — [Bleacher Report, "NFL 101: Basics of Cover 1" / route tree, Matt Bowen](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1) [snippet]
- **Reduced / "nasty" split** (inside the numbers, near the core): the receiver usually needs an inside release. Defenders "always" must be alert to reverse / ghost action and crack. Defences flag it — [Bleacher Report, "NFL 101: route tree"](https://bleacherreport.com/articles/2016841-nfl-101-breaking-down-the-basics-of-the-route-tree) [snippet]
- Michael Felder (ex-college DB), 2018. A **cut (tight) split eliminates slant, dig and post**. A receiver **outside the numbers or at the edge eliminates quick outs, deep outs and post-corners**. Corners alert safeties, LBs and DEs when a receiver cut-splits or motions — [Bleacher Report, Felder, 7 Jun 2018](https://bleacherreport.com/articles/1745443-how-to-read-and-react-a-college-cornerbacks-guide-to-pre-snap-pass-defense) [fetched]
- One staff's corner rule sheet: under split (tightened to the top of the numbers) → corner takes outside leverage. Over or minus split toward the bottom of the numbers → corner aligns on the receiver's inside shoulder. A "90-percent rule" for minus splits (detail not visible). Cover 2 corner vs "average" spacing (between the numbers and the hash) → press with outside leverage — [X&O Labs, "Cover Two corner techniques based on receiver leverage"](https://www.xandolabs.com/the-lab/position-groups/cornerbacks/defending-pass-game-cornerbacks/cover-two-corner-techniques-based-on-receiver-leverage/) and uploaded rule sheets on Scribd [snippet; Scribd authorship unknown]
- Offensive side of the same rule: splits fall into normal, wide and tight, and the split "dictates" the route family. Coaches deliberately use tight splits for full-field crossers and to "bait" defenders — [PlaybookTech, "Bait the defense with your receiver splits"](https://firstdown.playbooktech.com/coaches-community/bait-the-defense-with-your-receiver-splits) [snippet]

**TE and QB tells**
- Cassel names TE alignment as a tell source, alongside a motion example: a slip screen tipped by motion out of a stack (his Cowboys example) — [NBC Sports Boston, 2022](https://www.nbcsportsboston.com/nfl/new-england-patriots/cassel-are-patriots-tipping-plays-inside-the-nfls-guessing-game/273042/) [fetched]
- Cadence: defences study QB cadence from TV and film. In 2024-25 the Rams imitated Jalen Hurts's cadence vs the tush push (confirmed by DE Kobie Turner to ESPN). Intentionally mimicking the cadence to draw a false start is a "disconcerting signals" foul, but hard to call — [ESPN, tush push / disconcerting signals](https://www.espn.com/nfl/story/_/id/46356840/nfl-tush-push-rule-disconcerting-signals-officiating-philadelphia-eagles-kansas-city-chiefs) [snippet]
- The Falcons' coach accused the 2025 Patriots of simulating Atlanta's snap count, which he said led to a bad snap — [PFT](https://www.nbcsports.com/nfl/profootballtalk/rumor-mill/news/falcons-say-patriots-simulated-snap-count-before-late-intentional-grounding-penalty) [snippet]

### Inferences
- A sim rule set could work like this. Each tell is a (cue, implied outcome, hit rate) triple owned by a player or team. The defence "knows" a tell only if film-study or awareness rolls pass, and acts on it only above a confidence threshold. Moses-type tells: 78-90% hit rate, but rare (Cassel's "three or four times a season" for play call-outs).
- Default hit rates, labelled as **estimates** where no source exists:
  - Back depth / offset tells: moderate, roughly 60-75% for the side of a shotgun zone run. Low vs pistol.
  - Receiver-split route elimination: high for what is ruled out (geometry), low for picking the exact route.
  - Stance tells: near 50% (no information) for disciplined OL; 75-90% for a "leaky" player.
- Split rules are best modelled as **eliminating** route families (geometry), not predicting one route. A plus split rules out the in-breakers; a cut split rules out the out-breakers and the slant, dig and post. This matches both Felder and Bowen and needs no hit rate.

### Gaps
- No public league-wide hit rate for back-offset → run-direction in the NFL. The NFL Football Ops NGS piece on "pass rate by RB alignment" ([link](https://operations.nfl.com/gameday/analytics/stats-articles/can-next-gen-stats-help-predict-pass-plays)) returned 404.
- No sourced data on OL split width as a run/pass or scheme tell at the pro level. The catalogue claim (wider = pass or gap; tighter = zone) is coaching folklore here, not verified.
- No sourced data on TE stance tells, or on QB eye or cadence tells as run/pass predictors.
- X&O Labs and MGoBlog pages returned 403, so offset-back details are snippet-only.

---

## Q2. Formation and personnel identifiers, and the checks they trigger

### Takeaway
Defences declare strength by one of three rules: to the TE (run strength), to the most receivers (passing strength), or to the field. They have a small set of formation checks: 2x2, 3x1 (trips), empty, bunch/stack, heavy, unbalanced/nub. The main trips family is: backside man on the single receiver (Mable / Skate), the backside safety poaching #3 (Poach / Solo), or the trips-side corner locked on #1 (Stubbie). Clinic writers warn that each fixed check is a tendency offences will farm.

### Cited Findings

**Declaring strength**
- Playbooks surfaced by search use three conventions. Set strength to the TE side first, then the multiple-receiver side, then default to the field on balanced sets. Some schemes set strength to passing strength instead. Glossaries define Field/Boundary, Tight/Open (TE side), Strong/Weak (passing strength). One playbook: "only a TE trade will switch a strength call — motion DOES NOT change the strength" — unattributed coaching playbook documents in search results (e.g. [The Call Sheet #004](https://the-call-sheet.beehiiv.com/p/004)) [snippet; staff-specific]
- In Saban-family Cover 3, "Rip"/"Liz" tell the defence which side the safety drops into the box (strength call), against 2x2 — [Pats Pulpit, 2019](https://www.patspulpit.com/2019/3/4/18234062/film-room-pattern-match-zone-rip-liz-cover-3-match-mable-nick-saban-cleveland-browns); [USA Football](https://blogs.usafootball.com/blog/5615/how-to-understand-nick-saban-s-pattern-match-cover-3-defense) [snippet]

**vs 3x1 / trips: single-high family**
- **Mable** (Saban Cover 3 vs 3x1) means "manning the single-receiver backside, and pushing the zone coverage to the passing numbers". Trips side plays Cover 3 match, backside corner man on X. Rules:
  - The Will (backside LB) matches backflow toward him; if flow is away, he takes the first crosser.
  - The Mike keys #3: if #3 goes inside, Mike "robots" (drops to depth and jumps the inside-breaker); if #3 goes outside, Mike pushes to the strong hook.
  - The Sam keys #2.
  - The SS keys #1/#2: he jumps #2 out, or buzzes if #2 goes in.
  - The corner matches the first vertical.
  - Motion does not change the coverage, only who is accounted for.
  - Rip/Liz becomes "the same as Mable" when 2x2 moves to 3x1.
  Same idea as "Skate" in Cover 6 — [Brophy Football, Aug 2010](http://brophyfootball.blogspot.com/2010/08/nick-saban-cover-3-adaptation.html) [fetched; coach-community reading of Saban clinic, 2010]

**vs 3x1 / trips: two-high (Quarters) family** (2019-2025 49ers under Saleh; terms differ by staff)
- **Poach**: backside safety takes #3 deep and over. If #3 is not vertical, he either "cones" backside #1 with the corner or "foxes" the post. The tag "3-to-X": the weak safety buzzes to the weak hook to bracket X when #3 has no vertical release.
- **Stubbie**: trips-side corner locked on #1 "everywhere he goes". Nickel has #2 unless #3 goes to the flat. SS runs the vertical with help from the poacher. Rules handle receivers who switch releases (rubs).
- **Sky** (vs trips): corner outside and deep on #1; nickel low and outside (flat); safety first inside vertical; backside man lock.
- **Box** (vs trips bunch): corner = first deep outside, SS = first deep inside, nickel = first low outside, Mike = first low inside (#3 hook). Defenders play off, to avoid picks. Common red-zone call; can add backside Poach.
- **Cover 6 / Cover 8** combos set by which side the passing strength (and nickel) is on: quarters to strength (6), or Cover 2 to strength with the backside safety poaching (8).
  — [West Coast Football Substack, "49ers film room: Robert Saleh's quarters variants", 24 Jul 2025](https://westcoastfootball.substack.com/p/49ers-film-room-robert-salehs-quarters-variants) [fetched]
- **Naming disagreement:** the backside-safety trips adjustment is called **Poach** (Saban, Belichick, Smart) or **Solo** (Patterson) — [Blitzology, Mar 2018](http://www.blitzology.com/2018/03/adding-pressure-to-split-field-coverage.html) [snippet]. Video-game coaching menus define **Solo** differently: the backside corner follows the lone receiver, freeing a poach player (CFB 27 guide), vs Solo letting the backside safety poach #3 (a Madden guide) — [CollegeFootball.gg](https://collegefootball.gg/cfb-27-features-tons-of-new-defensive-adjustments-heres-what-each-does/); [ManMatchMadden](https://manmatchmadden.substack.com/p/how-poach-works-in-madden-and-college) [snippet; game sources, not coaching]. **Use generic names** in the sim: "backside safety poaches #3", "backside corner isolated (man)", "trips-side corner locks #1".

**vs empty**
- Good teams carry "2-3 calls vs empty", and some just play their 3x1 check. Generic defences make protection easy for the offence — [Coach Kou search summary](https://coachkoufootball.substack.com/p/man-to-man-pressure-concepts-vs-empty) [snippet]
- Coach Kou (May 2025), defending empty:
  - Some defences check *to* pressure or Cover 0 vs empty; others keep the huddle call.
  - A safety or LB walking out on a flexed RB or TE usually signals man.
  - Some teams re-check when the back motions back in.
  - Pressure options: 5-man pressure with man free; "read-it" pressures keyed on the guard's step (guard steps to the LB → LB drops; steps away → LB rushes); Cover 3 sims dropping a DE or LB to passing strength; Baylor's 5-man pressure with a special zone to the 3-WR side and man to the 2-WR side; Falcons' 4-over-3 zone to trips with backside man.
  - Offences often throw hot off "#6" in 5-man (empty) protection.
  — [Coach Kou, "Bringing pressure vs empty", 2 May 2025](https://coachkoufootball.substack.com/p/different-football-pressures-and) [fetched]
- Disagreement on blitz check-outs: an AFCA piece argues a blitz is "useless" if the defence must check out whenever the offence goes empty, so pressure paths should be built to work vs any formation — [AFCA](https://www.afca.com/?p=17621) [snippet]. Other staffs check out of pressure vs empty (catalogue 2.4). **Both exist.**

**vs heavy (12/13/21/22), unbalanced, nub, bunch**
- Heavy personnel: Fangio "Storm" check (Cover 2 roll to play the run and disguise vs 12/21). See catalogue S5. Not repeated here.
- Unbalanced: "When the offence becomes unbalanced, the defence needs to become unbalanced". Shift the front to the unbalanced side ("balance up the unbalanced") and run the call from there — [X&O Labs, Kuchar](https://www.xandolabs.com/?p=20568) [snippet]; [Coaches Insider / AFM, Drew Christ (CCSU DC), 14 Jan 2016](https://coachesinsider.com/football/shrug-off-predictability-with-formation-adjustments-not-checks-article/) [fetched]
- Unbalanced with ineligible players on the line (covered TE or "nub" with tackle over): defences "typically don't have a lot of answers". The covered TE still blocks, so he must be fitted as a blocker, not a receiver — [MGoBlog, "Technical Flyover"](https://www.mgoblog.com/comment/244267414) [snippet; college]
- Drew Christ (2016) case study. His defence's single unbalanced check (edge pressure plus Cover 0) was **attacked 40 times** by opponents who found it on film. It left a weak cover player on the offence's best receiver. His bunch check (to Cover 2 with a 2-man backside) was beaten by verticals from the bunch, high-low on the perimeter, and a tailback swing / crack. His rule: align to formation and keep the full call menu ("formation adjustments, not checks"). Keep only 1-2 rigid checks, for real schematic problems — [Coaches Insider, Christ, 2016](https://coachesinsider.com/football/shrug-off-predictability-with-formation-adjustments-not-checks-article/) [fetched; FCS]

### Inferences
- Sim ruleset: the formation class is chosen first {2x2, 3x1, 3x1-nub/backside TE, empty 3x2/4x1, bunch/stack, heavy 2-back, unbalanced}. Then a per-team **check table** maps class → coverage modifier:
  - 3x1 → one of {backside man iso (Mable/Skate), poach #3, lock #1 (Stubbie), bunch-Box}.
  - Empty → {keep call, check to 4-man zone, check to 0 / 5-man man-free}.
  - Unbalanced → {shift front, plus a fixed coverage}.
- The number of checks per class is a "defensive IQ / complexity" dial. A check table with one entry per class should give the offence a growing exploit bonus once scouted (Christ's 40-attack example).
- Strength rule (TE / passing / field) should be a team setting. Motion should flip strength only if the team's rule says so (some playbooks: only a TE trade flips it).

### Gaps
- No primary Saban or Smart clinic text was fetched. Mable and Rip/Liz rules come from a 2010 coach-blog reading. MatchQuarters (Cody Alexander) pages returned 403.
- No public frequency of each trips check in the NFL (how often Poach vs Stubbie vs Mable).
- No sourced detail on nub-TE strength rules (whether the defence sets strength to the nub TE or to the 2-WR side) beyond general statements.

---

## Q3. Tendency identifiers (charts, formation-into-play, self-scout) and how much defences trust them

### Takeaway
Pre-snap alignment alone predicts run vs pass well but imperfectly. One 2022 tracking model scored AUC about 0.77. Personnel (WR count) is among the strongest single features. Analysts call a situation "predictable" at 80%+ run or pass. Staffs self-scout weekly to break their own tendencies. Defences act on tendencies as alerts and leans, not certainties. A wrong guess is exploitable.

### Cited Findings
- A model trained on 2022 NFL pre-snap tracking (x,y of all 22 players plus formation features) classified run vs pass with **test AUC about 0.774** (train 0.788). Teams whose alignments were easier to classify had weaker run-blocking grades (**r about -0.49**). Eagles and Bears were among the least predictable and graded well. One season, observational — [ForeToData, "Pre-snap tells NFL", James Young](https://jamesyoung93.github.io/foretodata/posts/pre-snap-tells-nfl) [fetched]
- The number of WRs on the field has "a direct and powerful relationship" with pass likelihood; heavy groupings point to runs — [CMU SURE 2025, "Predicting Plays, Revaluing Rushers"](https://www.stat.cmu.edu/cmsac/sure/2025/showcase/football_commanders/report.html) [snippet; page did not render]
- A Substack analysis labels a formation "predictable" if it leads to run or pass **at least 80% of the time**, using only formations with 15+ snaps — [JJ Groner, "How pre-snap data influences play type and EPA"](https://jjgroner.substack.com/p/how-pre-snap-data-influences-play) [snippet]
- Raw run/pass ratios are confounded by game state. PROE (pass rate over expected for down, distance and score) is the better tendency measure — [nfelo, NFL team tendencies](https://nfeloapp.com/nfl-power-ratings/nfl-team-tendencies) [snippet]
- Defensive charting is cross-tabbed by down and distance, personnel, formation, field zone and back/Y relationship (Hudl columns). See Q1 — [Hudl, Gaylor 2021](https://hudl.com/blog/what-studying-the-y-tailback-relationship-reveals-for-run-tendencies) [fetched]
- Corner-level use: personnel (including "near-exclusive" run or pass players), formation and down-distance set the corner's expectation and depth. E.g. 3rd-and-7 → a 5-yd drop becomes 7 yds; 3rd-and-15 → about 10 yds, conceding the short throw — [Bleacher Report, Felder 2018](https://bleacherreport.com/articles/1745443-how-to-read-and-react-a-college-cornerbacks-guide-to-pre-snap-pass-defense) [fetched]
- Self-scout: Kentucky passing game coordinator Andrew Coverdale describes self-scout as having two purposes: tendency breakers, and finding tells in formations, motions, alignments and personnel — [Coach & Coordinator podcast](https://coachandcoordinator.com/?p=14789) [snippet]. A Berry College DC self-scouts his own calls ("if I'm calling a ton of coverage on second and long… a good offense will notice") and disguises to break them — [Coach & Coordinator](https://coachandcoordinator.com/self-scout-defense-football/) [snippet]
- Offences' fixes once a tell is found (Cassel): change formation strength but run the same play; change formation; add pre-snap wrinkles; install "complementary plays" that look identical pre-snap — [NBC Sports Boston 2022](https://www.nbcsportsboston.com/nfl/new-england-patriots/cassel-are-patriots-tipping-plays-inside-the-nfls-guessing-game/273042/) [fetched]

### Inferences
- An AUC of about 0.77 from alignment alone means a defence reading alignment perfectly is right much more often than chance, but far from always. Adding down, distance and score would raise it (not measured here). A sim could give the defence a run/pass prior from (personnel, formation, D&D, back alignment). It would then sharpen or blur that prior by the offence's "predictability" rating.
- An 80% formation-tendency cut-off is a reasonable sim threshold for when a defence "trusts" a tendency enough to change the call (e.g. a run blitz or a pass-rush package). Below that it should only shade alignment. This threshold is an analyst convention, not a coaching standard.

### Gaps
- No public figure on how often NFL defences change calls because of a tendency, or how much they trust tendencies vs live reads.
- No league-wide predictability ranking was fetched. Team-level 2025 rankings were mentioned in snippets only.

---

## Q4. Reliability of offensive tells and how offences break them

### Takeaway
Hard numbers exist only for a few case studies: Moses 90/78 (2025), Cowboys DL "90 percent" by player claim (2018), and model AUC about 0.77 (2022). Coaches describe true play call-outs as occasional. Offences break tells with uniform stances, same-look formations, complementary plays, shifts and motion, pistol (removes offset direction), and baiting splits. Defenders who trust a tell blindly can be punished.

### Cited Findings
- Moses hands tell: 90% pass on 202 hands-together snaps; 78% run on 238 hands-apart snaps (2025 early downs). Exploited by at least one opponent (Raiders, Week 1) per the analyst who found it — [BroBible 2026](https://brobible.com/sports/article/morgan-moses-patriots-super-bowl-lx-hands-tell-pass-run/) [fetched; single-source claim]
- Rams OL said the 2018 Cowboys DL tipped "90 percent" of plays (alignment width, hand down, lean). A player's quote, not charted data — [CBS Sports 2019](https://www.cbssports.com/nfl/news/cowboys-tipped-90-percent-of-their-defensive-plays-to-rams-with-obvious-tips-and-tells) [fetched]
- Frequency of real call-outs: "maybe three or four times in a season, depending on the team" (Cassel). Defenders are sometimes wrong and get exploited — [NBC Sports Boston 2022](https://www.nbcsportsboston.com/nfl/new-england-patriots/cassel-are-patriots-tipping-plays-inside-the-nfls-guessing-game/273042/) [fetched]
- Pistol removes the shotgun-offset direction tell — [TexasHSFootball](https://texashsfootball.com/?p=40497) [snippet]
- Offences use tight splits deliberately to bait defenders — [PlaybookTech](https://firstdown.playbooktech.com/coaches-community/bait-the-defense-with-your-receiver-splits) [snippet]. Split tendencies vary "by league, conference and team" — [search summary of corner coaching pieces](https://bleacherreport.com/articles/1745443-how-to-read-and-react-a-college-cornerbacks-guide-to-pre-snap-pass-defense) [snippet]
- Motion and shifts break the man/zone read and force defensive re-declaration. Data in catalogue S1, S2, S4, S9; not repeated.
- Bowen's back-depth rules (8 yds run, 5 yds pass) are from 2012 [older]. Since then shotgun and pistol use has grown and under-centre usage only recently rebounded (catalogue S18, S19). Depth tells mainly apply to under-centre sets.

### Inferences
- Model each tell with three parameters: **base hit rate** (how often the cue matches the outcome), **prevalence** (share of players/teams who have it), and **decay** (how fast an offence fixes it once exploited). Suggested **estimates**, unsourced unless noted:
  - Individual OL stance tell: hit rate 0.75-0.90 (Moses), prevalence low (a few players league-wide), decay over weeks once publicised.
  - Shotgun back offset → zone run away: hit rate about 0.6-0.75, prevalence high among zone teams, near 0.5 from pistol.
  - Under-centre back depth 7-8 yds → run: hit rate 0.6-0.7 [est].
  - Receiver split → route family eliminated: about 0.9+ for the eliminated family (geometry). Splits are deliberately used as bait, so model a "false tell" chance that rises with offensive IQ.
  - Formation/personnel → run/pass: model-level AUC 0.77; tie it to the offence's predictability rating.
- Defensive response should scale with confidence. Low confidence → shade leverage or depth. High confidence (≥0.8) → change the call (check to a run blitz, jump a route). Over-commitment should open "counter" outcomes (pop pass, boot, reverse), which Cassel and Bowen both describe.

### Gaps
- No controlled study of receiver-split reliability, TE stance tells or QB eye tells.
- No public measure of how fast offences fix a tell once found. Moses's tell lasted at least from 2024 (Jets) into the 2025 Super Bowl, which suggests some tells persist for seasons. This is a single case.
- College-specific reliability data was not found. College tempo and hold-and-look (pre-2024 radios) likely lowered defensive tell use, but this is unsourced.
