# NFL Man Coverage, Man Techniques, and Pressure Packages (Blitz / Fire Zone)

Scope note: These notes are for building defensive AI in a deterministic simulation. Coaching terminology differs from team to team, so the names below (Rat, Lurk, Hole, Robber, Cross) are labels for *mechanisms*. The mechanisms are what the engine needs. Several sources (Sharp Football, xandolabs, PFF) returned 403 errors or paywalls, so some items rest on search snippets. Those are flagged.

## 1. Man coverage families: who is in man, who is free, and assignment rules

### Takeaway
Every man coverage is "N rushers + M deep zone players + the rest matched man-to-man on eligibles, plus 0–2 'free' underneath defenders (rat/lurk/hole/robber)." The only things that change between variants are where the free defender comes from and what he does: hole, QB spy, double a receiver, or add-on rusher. Running backs are covered by box players with conditional rules: if the back releases, cover him; if he blocks, rush (green dog / hug) or become a hole player.

### Cited Findings
- **Cover 1 base:** 4-man rush, one post-snap high safety, five man defenders on the five eligibles, and one free defender who helps in an area, doubles a receiver, or spies the QB. Cover 1 has been the most-used 3rd-down pass coverage in every season PFF has charted. — [SumerSports, "The many variations of Cover 1"](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **Passing strength for Cover 1 rotation:** the side with more or better receivers, weighted WR > TE > RB. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **1 Lurk (SumerSports usage):** the down safety mans an eligible (often the TE), the other safety plays deep middle, and two LBs "lever" the RB. The LB on the side opposite the RB's release becomes the hole player and cuts off short middle routes or reads the QB. Some teams have him double a receiver instead. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **1 Robber:** the down safety rotates down from the side away from passing strength. This lets the defense play deeper crossers with leverage or bracket a shifty receiver. A variant drops the robber to the first-down-marker depth (Saban tree "1 Cross"). — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **1 Hole:** the down safety comes from the passing-strength side and the LBs stay in man. It is hard to tell apart from 1 Robber. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **MatchQuarters (Cody Alexander) definitions, which flip some of the labels above:**
  - **Rat** is a blitz tag: the DE opposite the pressure becomes the vision dropper.
  - **Lurk:** 4-man rush, and the LB opposite the RB is the vision dropper.
  - **Hole:** 4-man rush, and the strong safety (passing-strength side) is the dropper.
  - **Cross:** 4-man rush, and the weak safety (away from the nickel) is the dropper.
  - The author notes some coaches flip Lurk and Hole.
  - "The 1 indicates a rat"; removing the rat gives Cover 0.
  - — [MatchQuarters, Coverage 101: Cover 1 tools](https://www.matchquarters.com/p/coverage-101-cover-1-tools-rat-lurk-cross-hole)
- **Free-defender role (MatchQuarters):** the extra defender serves three purposes: vision dropper, screen deterrent, and "cut-off valve" against crossing routes. — [MatchQuarters](https://www.matchquarters.com/p/coverage-101-cover-1-tools-rat-lurk-cross-hole)
- **NFL Cover 1 situational usage:** often called on medium downs (about 3–6 yards to go) with a plain 4-man rush where the edges rush. Most staffs pair Cover 1 with 5-man pressures; fire zones are also common. — [MatchQuarters](https://www.matchquarters.com/p/coverage-101-cover-1-tools-rat-lurk-cross-hole)
- **1 Double (Jersey #):** from a two-high pre-snap look, the safety opposite the targeted receiver rotates to the middle, and the safety on the marked receiver's side doubles him. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **1 Double Lurk:** a drop-8 look with two low hole players, usually LBs starting near the line. If the down safety also plays off the RB's release, Belichick calls it "1 Mole." — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **1 Double Robber:** drop-8. The deep-middle player is a LB, and both high safeties step down to control the seams. Used on 3rd-and-long to take away the intermediate middle. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **1 Bandit (RB rule example):** NT and MIKE attack the A-gaps, and both edges play off the RB. The edge on the RB's release side mans him; the opposite edge becomes a hole dropper. If the RB stays in, the defense has 7 defenders on 4 receivers. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **1 Rat / "Belly 1 Rat" (labeled a college term by SumerSports):** two players lever the RB, at least one of them on the line. One is the hole player. The other mans the RB if he releases, or becomes an add-on "hug" rusher if he stays in, which makes the rush 5. 1 Bandit instead keeps two hole droppers. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **Cover 1 with a 5-man rush (5-0):** five rushers on five OL, one deep middle player, five man defenders. OL usually protect man-to-man, though some protect by gap. If the RB is in protection he takes an off-ball blitzer. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **Green dog:** a man defender (LB or S) assigned to a RB or TE rushes when his man stays in to block. If the man releases, he covers him. — [ITP Glossary: Green Dog](https://scoutingacademy.com/itp-glossary-green-dog-blitz/); [Jon Svec, "Blitz and engage"](https://jonsvec.substack.com/p/blitz-and-engage)
- **Hug vs green dog:**
  - A hug rusher usually starts down at the LOS, rushes "through" the RB, and fits inside him (a "plug" rusher fits outside).
  - A green dog starts off the ball and adds to the rush once he sees his coverage responsibility block.
  - — [MatchQuarters, Hug rush / shared rush](https://www.matchquarters.com/p/hug-rush-shared-rush-man-pressure-mechanics); [SI Seahawks Schematic Detective](https://www.si.com/nfl/seahawks/news/seahawks-schematic-detective-backer-fire-zones-and-1-hug-games)
- **2-Man (2 Man Under / "Cover 5"):** two deep-half safeties plus five underneath man defenders.
  - Because help is over the top, underneath defenders can press aggressively and accept finishing in trail position.
  - A half-field safety with two threats on his side squeezes to the single remaining deep threat once one receiver breaks shallow.
  - With a 4-down front, the lone LB usually takes the RB. In a 3-down variant, the extra LB takes the RB to whichever side he releases, and the other LB spies the QB.
  - Weaknesses: light box (especially QB draw), deep middle, and crossers.
  - Usually paired with a 4-man (or 3-man) rush.
  - — [Jon Svec, "An intro to Two-Man"](https://jonsvec.substack.com/p/an-intro-to-two-man); [ITP Glossary: 2 Man](https://scoutingacademy.com/itp-glossary-2-man/)
- **2-Man situational use:** described as a sound coverage on 3rd-and-7+. — [Viqtory Sports, Cover 5 / 2-Man guide](https://www.viqtorysports.com/what-is-cover-5-in-football/) (coaching blog, not NFL-specific)

### Inferences
- **Engine model:** `ManCoverage { rushers[], deepZones[] (0, 1 or 2), manPairs[defender→eligible], freeDefenders[] with role ∈ {hole, spy, double(target), robber(depth≈1st-down marker)} }`.
- **Default man assignment ladder:**
  - CBs → #1 receivers.
  - Nickel / strong safety → #2 slot or TE.
  - LBs → RB / TE.
  - Count receivers outside-in per side.
- **RB conditional state machine for the LB/edge assigned to him:**
  - On RB release → man-cover him.
  - On RB block → choose one of: green dog (add rusher), hug (rush through the RB), or hole/spy drop.
- **Double-team logic:**
  - Bracket / 1 Double = two defenders on one target. The deep player (safety) takes vertical and the man defender takes underneath. This is a reasonable default, but no source here spelled out the inside/outside split. See Gaps.

### Gaps
- No primary NFL playbook text was found giving the exact bracket split ("top/bottom" vs "in/out") or bracket usage rates.
- MatchQuarters' deeper Cover 1 content (corner technique, RB rules) is paywalled. The definitions above come from the free excerpt.

## 2. Man techniques: press, off, trail, bail, leverage, catch point, separation at breaks

### Takeaway
Few published sources give exact yard numbers for individual technique. The usable principles are below. For quantification, PFF's 2023 "open rate" data gives realistic win-rate targets: receivers are open about 33% of routes against press versus about 62% against non-press. Open rate against man varies more by route than against zone. Corners and seams get open more against man; hitches and in-breakers get open more against zone.

### Cited Findings
- **Press basics (coaching blogs, not NFL-official):**
  - Jab or "step" for patience, then a "kick" step for position. The defender opens his hips and moves with the receiver without crossing his feet.
  - Jam to the chest, mirror the release, and disrupt the route timing.
  - One staff teaches the press sequence as "feet, open, hands."
  - The Seahawks' "step-kick" press emphasizes staying on top and leading the receiver rather than trailing him.
  - — [ESPN Seahawks blog, step-kick](https://www.espn.com/blog/seattle-seahawks/post/_/id/14964/step-kick-is-one-secret-to-seahawks-success-on-defense); [coaching-college-football blog, Man Press Technique](https://coaching-college-football.blogspot.com/2016/12/man-press-technique-part-2-of-2.html); [USA Football, training DB eyes in press](https://blogs.usafootball.com/blog/952/training-the-eyes-of-a-defensive-back-in-press-coverage)
- **Trail is tied to help.** Coaching guidance says not to use trail technique in press man without safety help (Cover 0). With deep help (2-Man), trailing is acceptable and lets the defender undercut short and intermediate breaks. — [coaching-college-football blog](https://coaching-college-football.blogspot.com/2016/12/man-press-technique-part-2-of-2.html); [Jon Svec, Two-Man](https://jonsvec.substack.com/p/an-intro-to-two-man); [Viqtory Sports, Cover 5](https://www.viqtorysports.com/what-is-cover-5-in-football/)
- **Trail in 2-Man has a run-defense cost.** Corners have their backs to the LOS, so the defense is vulnerable to the run. — [Viqtory Sports](https://www.viqtorysports.com/what-is-cover-5-in-football/)
- **Bail / leverage in fire-zone thirds:** corners "bail" (sink and stack the receiver), play outside leverage, funnel inside to the middle-third safety, and match #1 vertically. If #1 is not vertical, the corner looks to #2 or #3. — [Bleacher Report NFL 101: Zone Blitz](https://bleacherreport.com/articles/2102559-nfl-101-breaking-down-the-basics-of-the-zone-blitz)
- **Tighter coverage under pressure.** When the blitz may not get home, defenders "play tighter" on receivers. — [MatchQuarters](https://www.matchquarters.com/p/coverage-101-cover-1-tools-rat-lurk-cross-hole)
- **PFF 2023 open-rate definitions:**
  - "Open" = the receiver is outside arm's length of the coverage defender, with at least one step of separation, at the route's proper timing.
  - "Not open" = within arm's length.
  - — [PFF route concept and separation study (2023 season)](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- **PFF 2023 open rates against press vs off:** 33.2% vs press, 62.2% vs non-press. Only seam, post, and crossing routes averaged positive separation grades against press. — [PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- **PFF 2023 open rates by route, man vs zone:**

  | Route | vs Man | vs Zone | Overall |
  |---|---|---|---|
  | Hitch | 46.8% | 57.3% | 54.6% |
  | Whip | 57.7% | 65.6% (top vs zone) | n/a |
  | Seam | 42.4% | 26.9% | 29.7% |
  | Corner | 43.5% | 22.1% | 27.5% |
  | Slant | 63.9% (top route vs man) | n/a | n/a |
  | Go | n/a | n/a | 26.1% |

  - Route-level open rates swing ±5.7% against man vs ±2.4% against zone.
  - Corners were targeted on 18.4% of snaps against man vs 10.8% against zone.
  - — [PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- **Value of an open window (PFF, since 2020):**

  | Window | EPA/dropback | Comp% | YAC/rec |
  |---|---|---|---|
  | Open | +0.35 | 77.9% | 5.4 |
  | Tight | −0.41 | 24.5% | 2.3 |

  — [PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- **NGS "average separation"** = yards between the receiver and the nearest defender at catch or incompletion. No public NGS man-vs-zone split was found. — [NFL NGS metrics glossary 2025](https://www.nfl.com/_amp/next-gen-stats-new-advanced-metrics-you-need-to-know-for-the-2025-nfl-season); [4for4, Understanding NGS](https://www.4for4.com/2020/preseason/understanding-nfl-next-gen-stats)

### Inferences
- **Technique by help level:**
  - No help (Cover 0): inside leverage, stay on top, no trail.
  - Deep-middle help (Cover 1): outside or press-head-up leverage, funnel inside.
  - Two-deep help (2-Man): inside or underneath leverage, trail allowed.
  - This is consistent with the sources, but the exact leverage per coverage is my synthesis.
- **Route-break model:** use per-route probabilities that the receiver ends up outside arm's length. Seed them from the PFF table, e.g. P(open | man, slant) ≈ 0.64, P(open | man, hitch) ≈ 0.47, and corner ≈ 0.44 vs man but 0.22 vs zone. Apply a press multiplier of about 0.53 (33.2 / 62.2) to non-seam/post/cross routes when the defender jams successfully.
- **Catch-point outcome:** map open vs tight to completion ≈ 78% vs 25%.

### Gaps
- No sourced NFL numbers were found for off-man cushion depths (commonly cited informally as 5–7 or 7–9 yards), pedal and read-step counts, or hip-pocket distance. xandolabs' corner technique pages returned 403.
- No sourced rule was found for "play the hands vs play the ball" at the catch point. Coaching convention: play the hands when trailing or beaten, turn and play the ball when in phase. This is unverified.
- No public yards-of-separation figure at the break was found. PFF uses a binary open/not-open measure.

## 3. Banjo / combo / switch rules vs stacks, bunches, crossers, rubs, mesh

### Takeaway
Man defenses handle condensed or stacked receivers by turning two or three man assignments into "match by release":
- **In/Out:** two defenders at the same depth on both shoulders; one takes the first inside release, the other the first outside release.
- **Banjo / switch:** one defender presses, one plays off, and they swap on crossing releases.
- **Bunch "point" press:** press the point man from an inside shade and banjo the other two.

Banjo is weaker against true stacks because the rear receiver can hide.

### Cited Findings
- **Banjo:** a switch call inside man coverage for two receivers close enough to create traffic. Typically one DB presses at the LOS and the other plays off, and they trade routes that cross so neither gets picked. Sources disagree on whether it is "man or zone"; best read as man with release-based exchange. — [ITP Glossary: Banjo](https://scoutingacademy.com/itp-glossary-banjo-coverage/); [Football Nation USA, Banjo](https://www.footballnationusa.com/post/what-is-banjo-coverage-football-switch-call)
- **In/Out vs stack/bunch:** both defenders align off the stack at the same level, with tight leverage on each shoulder of the stack. Stacks and tight bunches near the LOS often draw an In/Out call. Banjo is described as less effective against a stack because the rear receiver can hide. — [Coaches Insider, man-coverage beaters: stacks, bunches, mesh](https://coachesinsider.com/football/effective-strategies-for-dealing-with-man-coverage-beaters-stacks-bunches-and-mesh-article/); [Breakdown Sports, Cover 1 adjustments](https://breakdownsports.blogspot.com/2014/08/football-fundamentals-cover-1-adjustments-playbook.html)
- **Bunch "point man" press:**
  - Align with an inside shade on the point and jam inside-out, because his space is restricted by the outside receiver.
  - Do not let him get inside early, which would give the two off-ball receivers free releases.
  - Banjo the other two receivers.
  - Delaying the point man's release disrupts at least one other route.
  - — [All Eyes DB Camp, Defend That: Bunch Set Point Man](https://alleyesdbcamp.beehiiv.com/p/defend-that-bunch-set-point-man)
- **The free Cover 1 defender (rat/lurk/robber) is the crosser "cut-off valve"**, and 1 Robber exists specifically to play deeper crossers with leverage. — [MatchQuarters](https://www.matchquarters.com/p/coverage-101-cover-1-tools-rat-lurk-cross-hole); [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **Rub concepts:** USA Football covers how to defend rubs and how offenses counter. Defenses generally use banjo or "switch" and depth/level separation so defenders are not at the same plane as the pick. — [USA Football, Rub concepts](https://blogs.usafootball.com/blog/4177/rub-concepts-how-to-defend-them-and-how-offenses-can-counteract-it) (page not fetched; snippet-level)

### Inferences
- **Engine rule:** when two eligibles on the same side align within about 2 yards laterally, or stacked, of each other, replace their two man pairs with a release-match pair:
  - Defender A takes the first receiver to break outside.
  - Defender B takes the first to break inside or vertical.
  - Freeze the assignment at around 1–2 seconds post-snap (or at the first break).
- **Bunch of 3:** point defender presses (inside shade); the other two run In/Out on the remaining receivers.
- **Mesh / crossers in pure man:** the trailing man defender goes "over the top" of the rub or under at depth. The rat/lurk defender robs the crosser at about 5–8 yards. The depths are synthesis; no source gave numbers.

### Gaps
- No NFL-specific yardage thresholds were found for when a "close split" triggers banjo, or for the exact first-out / first-in timing. The coachkou substack on bunch/stack returned 404.
- No sourced data was found on how often NFL defenses get beaten by rubs versus man.

## 4. Blitzes and pressures: 5/6-man, fire zones, simulated pressures, Cover 0, hot rules, rates and outcomes

### Takeaway
- **Fire zone:** 5 rushers with 3-under/3-deep zone behind them. The pieces are two seam-to-flat ("bronco") droppers matching #2, one middle hook/hole matching #3, and three deep-third players, with corners bailing.
- **Man pressure:** Cover 1 with 5 rushers, or Cover 0 with 6+.
- **Cover 0** is rare: about 4–4.5% of NFL snaps (2023).
- **League blitz rate** has been roughly flat at about 25–26% (2021–2025), while man-coverage share fell from about 31% (2020) to about 23–26%.

### Cited Findings
- **Fire zone structure:** rush 5, cover with 3 deep + 3 underneath; this is the most common fire-zone coverage. — [Wikipedia, Zone blitz](https://en.wikipedia.org/wiki/Zone_blitz); [MatchQuarters](https://www.matchquarters.com/p/coverage-101-cover-1-tools-rat-lurk-cross-hole)
- **Fire-zone dropper rules (NFL 101, "Under Smash" example):**
  - Open-side DE: seam-flat, matching #2.
  - WILL: middle hook, matching #3, especially against 3-level floods.
  - SS: closed-side seam-flat, matching #2.
  - FS: deep middle third.
  - Both CBs: bail, then 1/3 with outside leverage, funneling to the FS and matching #1 vertical; if #1 does not go vertical, look to #2/#3.
  - Rushers: SAM and MIKE blitz the closed side; the closed-side DE long-scoops to the A-gap; NT scoops to the opposite A-gap; the open-side DT takes contain; SAM also has contain.
  - Nickel variant: 4 DL plus the nickel off the edge.
  - — [Bleacher Report NFL 101: Zone Blitz](https://bleacherreport.com/articles/2102559-nfl-101-breaking-down-the-basics-of-the-zone-blitz)
- **Hot-throw rules:**
  - The pressure look forces a hot read to the flat; the seam-flat defender drives on the flat receiver, who becomes the new #2.
  - When the RB releases to the flat, the middle hook pushes inside to the new #3.
  - The seam-flat defender is a "bronco" technique: cushion #2 vertically and jump any flat throw.
  - — [Bleacher Report](https://bleacherreport.com/articles/2102559-nfl-101-breaking-down-the-basics-of-the-zone-blitz)
- **Dropper depths (coaching sources):**
  - Seam-flat defender works off at about 10–12 yards while collisioning verticals. — [PlaybookTech, Nickel Knife 3 fire zone](https://firstdown.playbooktech.com/coaches-community/nickel-knife-3-fire-zone)
  - Seam droppers' curl/flat area runs from just inside the hash to the sideline at 12–15 yards. — [xandolabs](https://www.xandolabs.com/?p=16402)
  - #2 droppers must be physical on any vertical and reroute receivers. — [xandolabs, Streamlining fire zone coverage](https://www.xandolabs.com/?p=107507)
  - Note: these depths are from high school/college clinic sources.
- **Drop-8 variants:** 1 Double Lurk and 1 Double Robber. — [SumerSports](https://sumersports.com/the-zone/the-many-variations-of-cover-1/)
- **Simulated pressure / creeper:** pre-snap look of pressure that may still be a zone scheme. A nickel look can appear to be man pressure while being zone. — [Bleacher Report](https://bleacherreport.com/articles/2102559-nfl-101-breaking-down-the-basics-of-the-zone-blitz)
- **Cover 0 usage:**
  - League average "just over 4%" of snaps; the Eagles saw it on about 11% and the Bills on 6.8%. — [MatchQuarters, "Sending the house"](https://www.matchquarters.com/p/sending-the-house-a-lesson-from-the)
  - Fantasy Points reports 4.0% league-wide in 2023. — [Fantasy Points, NFL Coverage Bible](https://www.fantasypoints.com/nfl/articles/2024/nfl-coverage-bible-a-fantasy-study)
  - Detroit (2024) ran Cover 0 on 5.1% on the season and 17.7% in one game. — [PFF](https://www.pff.com/news/nfl-schematic-lessons-learned-2024-nfl-season) (snippet-level)
- **Cover 0 / six-man example (2023):**
  - Tampa Bay raised its six-man rate from 14.5% to 18%, used a 6-2 front vs 12 personnel, and blitzed 55% overall / 70% of Eagles pass plays.
  - The Eagles' offense posted −0.295 EPA vs Cover 0 (25th); the Bills +0.388 (6th).
  - Tampa's 2023 blitz rate was 45% (pass blitz rate 50%).
  - — [MatchQuarters](https://www.matchquarters.com/p/sending-the-house-a-lesson-from-the)
- **League blitz and man rates (Sharp Football Analysis tables; search-snippet level, single source):**

  | Season | Man coverage | Blitz rate |
  |---|---|---|
  | 2020 | 30.8% | n/a |
  | 2021 | 27.9% | ~25.3% |
  | 2022 | 24.4% | ~25.8% |
  | 2023 | 24.0% | ~26.0% |
  | 2024 | 26.0% | ~25.3% |
  | 2025 | 22.6% | ~25.9% |

  — [Sharp Football 2022 preview](https://www.sharpfootballanalysis.com/analysis/defense-blitz-coverage-staley-fangio-2022-sharp-football-preview); [Sharp Football (2023 offensive analysis)](https://www.sharpfootballanalysis.com/fantasy/nfl-offensive-analysis-struggles-2023/). Not independently verified.
- **League pressure and sack trend:**
  - QB pressure rate: 26.8% (2022) → 28.5% (2023) → 30.1% (2024).
  - Sack rate: 7.1% (2023) → 7.8% (2024).
  - The average team blitzed 1.2 percentage points more in 2024. The Jets went from 16.4% to 27.6%.
  - — [Yardbarker, "NFL defenses are bringing blitzing back"](https://www.yardbarker.com/nfl/articles/nfl_defenses_are_bringing_blitzing_back/s1_17304_41038171) (secondary aggregator; snippet-level)
- **Blitz vs non-blitz pressure examples (NGS, 2023):**
  - 49ers: blitzed on 21.7% of dropbacks (30th), with a 55.1% pressure rate when blitzing (2nd); 64.8% on 3rd-down blitzes (1st); overall pressure rate 38.5%.
  - Chiefs: 36.7% overall pressure rate; average time to pressure 2.78 s; 73 unblocked pressures (11.3% unblocked rate, led NFL); blitzed on 52.4% in Super Bowl LVIII.
  - Bucs: sent 6+ rushers on 12.4% of dropbacks (3rd highest).
  - — [NFL.com NGS, "How defensive pressure defined the 2023 season"](https://www.nfl.com/news/next-gen-stats-how-defensive-pressure-defined-the-2023-nfl-season)
- **Unblocked pressure:** PFF's "Unlocked Pressure Rate" measures the share of blitzes that produce an unblocked pressure. — [PFF](https://pff.com/news/nfl-unlocked-pressure-rate-week-6)
- **Example team blitz profile:** Broncos at a 50.8% pass blitz rate, 40.4% pressure rate, 9.8% sack rate. The season is unclear (likely 2024 under Vance Joseph). — [PFF Week 7 insights](https://pff.com/news/nfl-pff-grades-data-key-insights-for-every-nfl-week-7-game)

### Inferences
- **Engine defaults:**
  - Blitz (5+ rushers) on about 25% of dropbacks, as a league-average defense.
  - Man coverage on about 23–27% of snaps.
  - Cover 0 on about 4% of snaps, concentrated on 3rd/4th-and-short, red zone, and vs specific opponents.
- **Blitz vs no-blitz pressure:** a top team gets about 55% pressure when blitzing against about 38% overall. A plausible league baseline is about 40–45% pressure on blitzes vs about 27–30% on 4-man rushes, but that split is not directly sourced (see Gaps).
- **Fire-zone dropper logic is pattern-match:**
  - Seam-flat: carry #2 vertical to about 10–15 yards; break on any flat throw; re-index #2 when a back releases to the flat.
  - Hook/hole: match #3.
  - Deep thirds: outside leverage, match #1 vertical.
- **Cover 0 man rules:** every eligible is manned, no deep help, so DBs must play inside leverage or on top (no trail). Anyone whose man blocks becomes a hug/green-dog rusher. This is synthesized from the trail-without-help rule and the green-dog definition.

### Gaps
- No public league-wide split was found for pressure rate, sack rate, or EPA when blitzing vs not blitzing for 2021–2025. Sharp Football and NGS pages that may contain it returned 403 or did not surface it. ESPN pass-rush win rate pages were not reached.
- No NFL-sourced data was found on how often QBs throw hot, or on hot-route success vs Cover 0.
- The Sharp Football rates are single-source and snippet-level. They need verification against FTN/PFF.

## 5. How man vs zone affects run defense

### Takeaway
Man defenders have their eyes and backs turned to their receivers, especially in trail technique, so they contribute little early run support. 2-Man and Cover 0 are light-box structures that are vulnerable to runs and QB draws. Zone defenders (and the Cover 1 hole/rat player) face the backfield and can fit the run faster.

### Cited Findings
- In 2-Man, corners in trail have their backs to the LOS, which makes the defense vulnerable to the run; safeties must key quickly to support. — [Viqtory Sports, Cover 5](https://www.viqtorysports.com/what-is-cover-5-in-football/)
- 2-Man lightens the box, and its listed vulnerabilities include the run and QB draw. — [Jon Svec, Two-Man](https://jonsvec.substack.com/p/an-intro-to-two-man)
- The Cover 1 free defender is a "vision dropper" (eyes on the QB) and screen deterrent; MatchQuarters suggests "cheat" QB-spy depth techniques against running QBs. — [MatchQuarters](https://www.matchquarters.com/p/coverage-101-cover-1-tools-rat-lurk-cross-hole)
- In 2-Man with a 3-down front, one LB spies the QB. — [Jon Svec](https://jonsvec.substack.com/p/an-intro-to-two-man)

### Inferences
- **Engine:** give man defenders a run-recognition delay that grows with distance from the box and with trail or turned-hip state (eyes on receiver). Give zone and free defenders immediate backfield eyes. Man coverage should leave fewer run fitters at the snap: in Cover 1, the box gets the rat; in 2-Man, no safety comes down.
- Scramble and QB-draw risk is higher against man because defenders' backs are turned. A spy or rat should be the designated QB-contain player.

### Gaps
- No quantitative NFL data was found (e.g. yards per carry or rushing EPA vs man vs zone shells, or QB scramble rate vs man).
