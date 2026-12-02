# NFL off-ball linebacker keys, reaction and how they are fooled

Research notes, 2026-12-02. These build on `research_notes/Defensive keys and run fits/notes.md` (which already covers the three keying systems, guard-picture tables, flow types, covered/uncovered guard rule, conflict-defender basics, Ferraiola's headline 1.07 / 2.29 yd bite, and C-grade key-truth estimates). Nothing there is repeated except where new detail is added.

Grades: **A** = measured or tracking data; **B** = NFL coach/player/film source; **C** = inference. *College* and *older* (pre-2010) are labelled. Sourcing caveat: most hits were press features and Substacks. The Eager and Seth paper full text, PFF premium pieces and Kaggle notebooks were not readable. Search-snippet-only claims are flagged "(snippet)".

## Q1. What NFL linebackers key, and how it changes by front and scheme

### Takeaway
The NFL sources found confirm that pro LBs read OL-plus-back combinations (guard/center or guard/fullback), but they lean on pre-snap diagnosis (formation, stance, depth, tendency) far more than college teaching material suggests. Scheme-tree-specific key rules (Seattle Cover 3, Fangio, Saleh, Belichick) were not found in public sources at NFL-level detail.

### Cited Findings
- Kuechly (Panthers, 2014) starts from the **fullback-guard or center-guard combination, chosen by formation**: "One of those guys is going to tell you where the play is going." Example key: "If the guard downblocks and the fullback inserts in the B gap it's a lead weak or a play action." **[B]** — [Fox Sports/AP, Sep 9 2014](https://www.foxsports.com/stories/nfl/middle-linebackers-have-become-nfls-defensive-qbs)
- Kuechly on rules over freelancing: "We just do what our rules say and we should be all right." Broncos LB Wesley Woodyard: "You got to control the A gap … in the run game." **[B]** — [Fox Sports/AP 2014](https://www.foxsports.com/stories/nfl/middle-linebackers-have-become-nfls-defensive-qbs)
- Saints LB Craig Robertson (2017 film, Rams game) reads mostly **pre-snap**: TE stance (Higbee's **even feet = split-zone block**, staggered = less), the RB's depth (5 yds instead of the usual 7–8 on 3rd-and-1 = inside dive), the **guard's hand placement = pull/trap**, #3's alignment to rule out a flat route, wide C–G split = A-gap blitz opening, and learned snap cadence. He says he can tell run from "formation, down-and-distance and tendency." **[B]** — [Benoit, SI, May 16 2018](https://www.si.com/nfl/2018/05/16/linebacker-reads-plays-snap-film-study-craig-robertson-new-orleans-saints)
- Bobby Wagner (Seahawks) keys the **pulling guard** to find the play side, while also watching the TE who may block him. Separately, he reads keys quickly, identifies the scheme and where it hits, and moves to the point of attack with shoulders square and eyes in the backfield. **[B] (snippets, analyst description)** — [Bullock's Film Room](https://markbullock.substack.com/p/linebackers-bobby-wagner-and-frankie); [Playbook/FirstDown](https://firstdown.playbooktech.com/coaches-community/wagner-lets-his-eyes-take-him-to-the-ball)
- Fred Warner (49ers, Saleh/Ryans/Wilks tree): in zone he "doesn't overreact to receivers in his zone" but reads the **QB's eyes** and jumps routes. His pre-snap work depends on scanning the offense for tendencies. **[B] (snippets, film columns 2018–2023)** — [49ersWebzone 2018 film room](https://www.49erswebzone.com/articles/1918-film-room-fred-warner-became-important-player-defense/); [SF Chronicle 2023](https://preview-prod.w.sfchronicle.com/sports/49ers/article/fred-warner-linebacker-sf-18423190.php)
- Fangio tree: the system keeps safeties deep to **read run/pass** and often rotates from a two-high pre-snap shell to single-high post-snap. Light boxes vs two-high mean the defense is often **out-gapped** (fewer box defenders than gaps), so LBs must fit more than one gap or rely on a safety fitting late. **[B] (snippets)** — [MatchQuarters, Fangio tree pt 3](https://www.matchquarters.com/p/the-fangio-trees-roots-keep-growing-part-3); [SI Seahawks, Jordyn Brooks film](https://www.si.com/nfl/seahawks/news/film-breakdown-jordyn-brooks-brings-run-dominance-to-seahawks)
- A generic two-LB fit behind a three-man front: "two linebackers behind the three DL read the flow of the run, one fitting the play-side A-gap and the other fitting the play-side C-gap" (Texas Tech vs Seattle comparison, *college/generic*) **[B] (snippet)** — [Dusty Evely, stopping the run from two high](https://dustyevely.substack.com/p/stopping-the-run-from-two-high)

### Inferences
- **[C]** NFL LBs get much of their "read" before the snap (stance, depth, splits, cadence, tendency). For the sim, a pre-snap **diagnosis prior** (tendency + tells) should bias the post-snap key read; a high-IQ LB starts with a better prior, not just a faster read.
- **[C]** Kuechly's "pick the key pair by formation" implies the key is **personnel-dependent**: vs 21 personnel the FB is part of the key; vs 11 personnel, the center-guard pair. This supports a key that changes per play, not per player.
- **[C]** Two-high light-box defences (Fangio tree) ask the LBs to be right more often with less help, so key errors cost more there than in an eight-man-box Seattle Cover 3.

### Gaps
- No public NFL source spelling out scheme-tree key rules (Seattle Cover 3 vs Fangio vs Saleh vs Belichick). Belichick-specific LB keys: nothing found. MatchQuarters pieces were snippet-only.
- No full Warner, Roquan Smith or Wagner film-session transcript (NFL Film Session episodes are video on Peacock; not readable).
- No verbatim Wagner quote on reading play-action or RPOs.

## Q2. Measured reaction: tracking-data studies

### Takeaway
No public NFL study gives a linebacker **reaction time** (snap to run/pass decision) in seconds. What exists is **displacement on play-action**: about 1 yd vertical and 2.3 yd lateral within 0.5 s of the fake on outside-zone PA, 7.5 yds of "wasted ground" per PA play for the Mike, and a strong trade-off between fast run flow and PA bite.

### Cited Findings
- Eager and Seth (SumerSports), *JQAS* 2023, vol. 19 no. 3, pp. 171–185: **Bite Distance Under Expected (BDUE)** and **Ground Covered Over Expected (GCOE)**, 2017–2020 NFL tracking data, LBs and other box players on PA. The two metrics are "heavily correlated", i.e. a LB who does not bite on PA gives ground vs the run **[A]**. No coefficient was available publicly. — [DOI 10.1515/jqas-2022-0091](https://doi.org/10.1515/jqas-2022-0091); [SumerSports summary](https://sumersports.com/the-zone/sumersports-eager-and-seth-publish-paper-on-linebacker-analysis/)
- FiveThirtyEight (Hermsmeyer, 2019, NGS): on the average PA pass, the **middle linebacker covers 7.5 yards of wasted ground** **[A, snippet; page now redirects]**. — [FiveThirtyEight (offline)](https://fivethirtyeight.com/features/can-nfl-coaches-overuse-play-action-they-havent-yet)
- Ferraiola (May 4 2023; 2021 weeks 1–8 BDB tracking + PFF): **[A]** — [Ferraiola](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)
  - Window: **snap → PA event + 0.5 s**. Off-ball LBs only (PFF MLB/LLB/RLB/LILB/RILB).
  - Top drivers of **lateral** bite: (1) **OL flow** (tackles' lateral movement snap→fake), (2) **outside zone** as the faked concept, (3) LB's snap location, (4) OL flow the other way. Others: QB under center, power, defenders in box, previous run concept = outside zone.
  - Top drivers of **vertical** bite: LB snap location first; MOFC (one-high) coverage had some importance.
  - Outside zone: 2.29 yd lateral (highest), 1.07 yd vertical (3rd highest). Outside zone had nearly 3x the LB observations of the next concept, power (552). Counter PA notably pulls LBs **toward the LOS** (small sample).
  - Team findings: 49ers moved LBs laterally more than expected but were below expected vertically. Their PA EPA rose from **0.10/play (22nd) to 0.38/play (2nd)** across 2021 halves. They were 31st in BDUE. Colts LBs Shaquille Leonard and Bobby Okereke "known for not biting up" but were susceptible to lateral movement.
  - Bite over expected had only a weak relationship with EPA/play.
- The NFL publishes no "trigger time" metric. NGS tracks at 10 Hz via shoulder-pad RFID **[A]** — [arXiv STRAIN, Nguyen & Yurko](https://arxiv.org/pdf/2305.10262)

### Inferences
- **[C]** Lateral bite is driven by **what the OL does** (flow), not just the back, so even guard/triangle keyers get pulled laterally by wide zone. Vertical bite is driven mostly by **alignment** (depth/width) and one-high structure.
- **[C]** From 7.5 yds of wasted ground per PA play and ~1–2.3 yds of displacement in the first 0.5 s after the fake, most of the PA cost comes from **momentum and recovery**, not the first step. The sim should model recovery (decel + turn) as the main penalty.
- **[C]** Lateral and vertical bite appear to be separate traits (the Colts and 49ers profiles differ). A LB rating pair "downhill discipline" vs "flow discipline" would capture this.
- **[C]** Engine starting point: reaction to OL hat level ~0.2–0.4 s (consistent with the prior notes' ~18 ticks) — no public NFL measurement supports a specific value.

### Gaps
- No published NFL LB reaction time to run/pass in seconds, and no per-LB public BDUE/GCOE leaderboard values (leaderboards are images or paywalled).
- No tracking study found on pin-pull, split zone or RPO displacement specifically.
- No study of bite fading within a game beyond the 2019 FiveThirtyEight claim cited in the prior notes. No study of bite fading across a career.
- Andruzzi's Kaggle "Defender Bite Velocity" notebook was referenced but not retrieved.

## Q3. How NFL offences fool LBs, and data by concept

### Takeaway
Wide zone (lateral OL flow) and under-center PA displace LBs most, and under-center PA showed the largest YPA gain over non-PA in 2018 data. RPOs make up about 9.5% of NFL plays (2021–25) with a higher success rate but lower yards per play than non-RPO plays, and their efficiency has fallen as conflict defenders trigger faster.

### Cited Findings
- **Play-action by alignment (SIS, 2018, 11 personnel):** under center **8.7 YPA with PA vs 6.2 without**; shotgun **7.2 vs 6.7**. "The edge gained is severely muted" in shotgun **[A]** — [Sharp Football Analysis](https://www.sharpfootballanalysis.com/?p=7160) (snippet). **Contradicted in part** by a later Sharp piece on the same season: shotgun PA had higher completion %, EPA/dropback and success rate **[A, snippet]** — [Sharp, best time to use PA](https://www.sharpfootballanalysis.com/analysis/the-best-time-to-utilize-play-action/amp/)
- All passing over the last decade: shotgun **0.05 EPA/play**, under center **0.15** (Greenberg, via SI) **[A, snippet]** — [SI](https://www.si.com/nfl/nfl-latest-offensive-trend-hiding-plain-sight-week-1)
- 2025 league-wide: PA **0.054 EPA/play** vs non-PA **−0.031** **[A, snippet, PFF premium]** — [PFF 2026 fantasy PA/motion/RPO](https://www.pff.com/news/fantasy-football-2026-how-play-action-pre-snap-motion-and-rpo-rates-define-2026-fantasy-value)
- **RPOs (PFF, Carragher, Jun 25 2026)** **[A]** — [PFF](https://www.pff.com/news/nfl-analyzing-the-effectiveness-of-rpos-over-the-last-five-nfl-seasons):
  - Usage: 3.84% (2016) → peak **10.52% (2023)** → 8.96% (2024) → **7.95% (2025)**. 9.5% over 2021–25.
  - 2021–25: RPO **4.53 yds/play, 52.3% success** vs non-RPO **5.43 yds/play, 48.1% success**.
  - Nearly three-quarters of RPOs end as runs. Only 20 RPOs gained 30+ yds in 2025.
  - Mahomes' average RPO time to throw: **1.17 s** (four seasons) — the window a conflict LB has to be right.
  - 2025 usage by situation: early downs 9.0%, 3rd down 5.0%, 4th down 3.1%.
- PFF (2025 trends, snippet): RPO **−0.030 EPA/play vs −0.015** non-RPO. PFF attributes the decline to "improved defensive discipline against conflict players and faster downhill triggers" **[A/B, snippet]** — [PFF five trends 2025](https://www.pff.com/news/nfl-is-evolving-five-schematic-trends-that-have-shaped-the-2025-season)
- The QB's RPO decision is largely driven by **how the LB reacts to the RB's fake** **[B, snippet]** — [The 33rd Team](https://www.the33rdteam.com/?p=54732)
- **Wide zone + boot (Shanahan tree):** wide zone "yanks linebackers out of the middle of the field and forces them to flow to the sideline", which sets up PA and boot. Film shows both ILBs crashing downhill on the fake, opening crossers behind them. An F-back **sift** block creates split flow, i.e. an extra stimulus for the LB **[B, snippets]** — [49ersWebzone, Shanahan run game & PA](https://www.49erswebzone.com/articles/1663-kyle-shanahan-uses-run-game-play-action-pass/); [USA Football, Shanahan 21 personnel](https://blogs.usafootball.com/blog/5275/how-kyle-shanahan-s-21-personnel-offensive-sets-confuse-defenses)
- **Rams PA vs outside zone (2020):** PA off an outside-zone look gained +22 yds, the outside-zone run off the same look +4 **[A, single example]** — [Ferraiola](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)
- **Controlling the Mike (Washington vs Seattle, 2012 playoff, Shanahan wide zone/zone read):** **[B]** — [Kirby, Throw Deep, Aug 19 2015](https://throwdeep.substack.com/p/how-washington-used-rg3-and-the-wide-zone-to-control-the-mike-linebacker-9bc77886e4a7)
  - Wide zone aimed at the C gap: Alfred Morris gained ~4 yds before contact, 9 total, because Wagner's alignment left him behind the flow.
  - Zone read gave Wagner "multiple players moving in different directions", causing hesitation. The LT/LG combo climbed to him.
  - Z motion pulled all three LBs toward the strong side, then the run went behind Wagner (cutback).
  - Bunch toss: the Z **cracked** Wagner, the RT pulled to the corner.
- **Split zone:** a TE's even-footed stance tipped split zone to Robertson pre-snap **[B]** — [SI 2018](https://www.si.com/nfl/2018/05/16/linebacker-reads-plays-snap-film-study-craig-robertson-new-orleans-saints)

### Inferences
- **[C]** Concept → false-key effect for the sim's concept tags:
  - **Wide zone / outside-zone PA**: true OL lateral flow, so guard-keyers bite laterally (largest measured lateral bite). Boot punishes the backside LB who flows.
  - **Under-center PA**: larger vertical bite and bigger YPA gain than shotgun PA (2018 data; contested).
  - **Counter PA**: pulls LBs toward the LOS (small sample).
  - **RPO**: the decision window is ~1.2 s; the conflict LB is read off his reaction to the RB fake.
  - **Motion**: shifts LB alignment and first step, setting up cutbacks.
  - **Zone read**: multiple directions create hesitation (slower read), not necessarily a wrong one.
- **[C]** RPO efficiency falling since 2023 alongside "faster downhill triggers" suggests defences took the run-first conflict-player option. For the sim, an RPO-heavy offense vs a disciplined, fast-trigger LB should be close to neutral, not a free win.

### Gaps
- No public data on **pin-pull**, **false pull/counter-bash** or **split zone** success rates in the NFL, or on how they displace LBs.
- No NFL RPO split by defensive shell (one-high vs two-high) or by conflict-defender type (not in the PFF article).
- Under-center vs shotgun PA results conflict and are 2018 data; no current split was found (could be pulled from nflfastR).
- No Bowen, Kollmann, Nguyen, Galina or Diante Lee LB-key breakdowns were retrievable in this pass.
