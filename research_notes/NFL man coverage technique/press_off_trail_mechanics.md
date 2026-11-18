# NFL Man-Coverage Technique: Press, Off-Man, Trail and the Break (body mechanics and timing for the sim)

Scope and method:
- This file adds to `research_notes/NFL defensive coverage review/man_and_pressure.md`. It does not repeat that file's material: PFF 2023 open rates (33.2% vs press, 62.2% vs non-press), open rates by route vs man and zone, step-kick basics, the trail-needs-help rule, and the open/tight completion values.
- Confidence grades:
  - A = tracking/charting data or several agreeing sources.
  - B = a single source.
  - C = coaching convention or my inference.
- Tick conversions assume 60 Hz (1 tick = 0.0167 s; 0.1 s = 6 ticks).
- **Public tracking data on DB body mechanics is thin.** NGS publishes outcomes (cushion, separation, tight-window %, press rate). It does not publish pedal speed, read-step counts or break reaction time. Many technique numbers below come from coaching material (college/HS clinic level), and are marked as such.
- Several key pages could not be read: the MatchQuarters Jabbar Muhammad off-man episode had no transcript, the NFL.com 2022 coverage top-10 returned a 500 error, and xandolabs pages were blocked earlier.

---

## 1. Press: alignment, jam timing, footwork, what a missed jam costs, and how press changes route timing

### Takeaway
"Press" is defined by tracking providers as a cushion under about 2–3 yards. NFL outside corners press on roughly 30–54% of snaps depending on the team and player. Press compresses the receiver's early route: at 1.5 s after the snap, NFL receivers are about 0.5 yard less far downfield against press (2.63 vs 3.14 yd, about 16% less). Press also lowers separation but raises target rate, and the EPA effect is about neutral. No public source quantifies how many yards a clean release wins.

### Cited Findings
- **Definitions of press:**
  - NGS (via a Zebra / Next Gen Stats release): press = a receiver with **less than 3 yards of cushion**. (A, the NGS standard) — [Silicon UK / Zebra NGS press release](https://www.silicon.co.uk/press-release/data-experts-share-super-bowl-lix-predictions-through-lens-of-next-gen-stats)
  - NFL.com NGS 2025: "lined up within 3 yards of a receiver" counts as a press alignment. (A) — [NFL.com, Top 10 shutdown CBs 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)
  - StatsBomb uses a stricter definition: the defender is within **2 yards of the LOS** and within **1 yard laterally** of the receiver at the snap. (B) — [StatsBomb, Investigating the effectiveness of press coverage](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/)
  - SumerSports describes press/close coverage as "usually less than 5 yards" at the snap. (B, looser usage) — [SumerSports, DB pose estimation](https://sumersports.com/the-zone/defensive-back-scouting-using-pose-estimation-to-measure-hip-fluidity)
- **Press rates:**
  - The Chiefs' outside corners pressed on **51.5%** of snaps, the NFL high (2024). (A) — [Zebra NGS release](https://www.silicon.co.uk/press-release/data-experts-share-super-bowl-lix-predictions-through-lens-of-next-gen-stats)
  - Individual 2025 rates:
    - Sauce Gardner: **53.7%** (up from 32.4% in 2024).
    - Trent McDuffie: **45.1%**.
    - A.J. Terrell: **44.4%**.
    - (A) — [NFL.com NGS 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)
- **Press delays the release (the key timing number).** Receiver downfield distance at **1.5 s** after the snap:
  - NFL: **3.14 yd non-pressed vs 2.63 yd pressed**.
  - College: 3.36 vs 2.65.
  - The best NFL presser, Joshua Williams (KC), held receivers to **1.8 yd** at 1.5 s. DaRon Bland was worst among qualifiers at **3.65 yd**.
  - The sample excluded plays with time-to-throw under 2 s.
  - (B, a single tracking study with an unstated sample size) — [StatsBomb](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/)
- **Press lowers separation but is not a free win.**
  - Most NFL and FBS corners allowed lower separation when pressing. Cooper DeJean (college) allowed about **2 yd pressing vs over 4.5 yd off**.
  - Pressing defenders were *more* likely to be targeted.
  - The EPA-allowed trend vs press rate was "about as flat as can be."
  - (B) — [StatsBomb](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/)
- **Elite press outcomes:**
  - Gardner allowed only **1 open receiver on 37 press targets (2.8%)** since 2024.
  - McDuffie: 8 catches, 83 yd and 5 PDs on 14 press targets.
  - Quinyon Mitchell: 6 of 16 for 54 yd vs press.
  - (A, NGS) — [NFL.com NGS 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)
- **Elite receivers vs press:** A.J. Brown (2024) had a **37.3% target rate** and **3.5 yards per route** vs press, both highest among receivers with 100+ press routes. (A) — [Zebra NGS release](https://www.silicon.co.uk/press-release/data-experts-share-super-bowl-lix-predictions-through-lens-of-next-gen-stats)
- **Press footwork progression (college clinic outline):** eyes → feet → hands. The drill steps are:
  1. Retreat step.
  2. Retreat with club.
  3. Partner club.
  4. Trail.
  5. "5 yard."

  (C, slide outline only) — [Scribd corner PowerPoint, via search](https://www.scribd.com/presentation/442565910/corner-powerpoint-pptx)

### Inferences
- **Sim alignment:**
  - Press depth = 1.0 yd (anything under 3.0 yd counts as "press" for stats).
  - Shade = 0.5–1.0 yd inside or outside of the receiver, depending on help (see the leverage table in `man_and_pressure.md`).
  - (C)
- **Jam model.** Treat the press contest as a 0.3–0.8 s (18–48 tick) engagement resolved by press rating vs release rating.
  - Calibrate so that a *league-average* jam delays the receiver about **0.5 yd at t = 1.5 s (90 ticks)** relative to an unpressed release. For a receiver accelerating to about 8–9 yd/s, that is roughly **0.06–0.10 s**.
  - Calibrate an *elite* jam to about **1.3 yd** (3.14 − 1.8), roughly 0.15–0.25 s.
  - (C, derived from StatsBomb B)
- **Missed jam (whiff).** No source gave a number.
  - A defensible model: the defender has committed his weight forward or sideways, so he loses his reaction time plus a turn. That is about 0.3–0.5 s, which at a receiver speed of 8–9 yd/s gives the receiver a **2–4 yd** vertical head start.
  - This is consistent with DeJean's 2 yd pressing vs 4.5 yd off spread, and with the general rule that a beaten presser needs deep help.
  - (C)
- **5-yard contact window.** Allow jam/reroute contact only while the receiver is within 5 yd of the LOS and the ball is not in the air. After that, contact is a penalty roll. See Gaps for the sourcing.

### Gaps
- No public figure was found for "yards won on a clean release" or for jam success rates.
- The NFL illegal-contact rule (contact allowed within 5 yards of the LOS; Rule 8, Section 4 in recent rulebooks) was not fetched this session. It is a well-known rule, but verify it at [operations.nfl.com rulebook](https://operations.nfl.com/the-rules/nfl-rulebook/) before coding.
- No step-count or tick-level description of step-kick, mirror or "open the gate" was found from NFL sources. Only the ESPN step-kick piece cited in the earlier file exists.

---

## 2. Off-man: cushion depth, pedal vs shuffle vs bail, read steps, opening the hips, the cushion break point

### Takeaway
- **Cushion.** NFL receivers face about **6 yards** of average pre-snap cushion (NGS). Outside receivers see less (under about 5.7 yd) and slot receivers more (over about 6.5 yd).
- **Alignment.** Coaching alignments for off-man are 6–7 yd, with outside or inside shade set by which breaks the defender must stop.
- **Pedal.** The corner pedals (or shuffles/"scootches") while reading the receiver's pace and feet. Coaches limit the pedal to about 5–7 yd of retreat.
- **Cushion break.** When the receiver closes to about **3–4 yd** (the cushion break), or reaches about 7 yd downfield at full speed, the corner must turn and run. Opening early is punished by stems and double moves.

### Cited Findings
- **NGS cushion definition:** cushion = distance between the receiver and his nearest defender at the snap, on plays where he was targeted. (A) — [JetsXFactor, NGS separation metrics 2021](https://jetsxfactor.com/2022/06/26/ny-jets-receiver-separation-metrics/); [4for4, Understanding NGS](https://www.4for4.com/2020/preseason/understanding-nfl-next-gen-stats)
- **Average cushion:**
  - 2021: about **6.1 yd** for 98 qualified WRs and about **5.8 yd** for TEs. (A/B) — [JetsXFactor](https://jetsxfactor.com/2022/06/26/ny-jets-receiver-separation-metrics/)
  - A separate RotoBaller sample also found 6.1 yd. (B) — [RotoBaller NGS review](https://www.rotoballer.com/next-gen-stats-review-2023-wide-receivers-and-tight-ends/1334129)
- **Cushion by alignment (2025):** WRs with 100+ targets averaging **≥6.5 yd** cushion were all slot-heavy players. Those **under 5.7 yd** were outside receivers. (B) — [Fantasy Index, receivers with room to operate](https://fantasyindex.com/2026/02/19/factoid/receivers-with-room-to-operate)
- **Off-man alignment (coaching):** "six–seven yards off the wide receivers."
  - Outside alignment protects against out-breakers; inside alignment protects against in-breakers.
  - Landmarks:
    - At midfield, 1 yd above the numbers.
    - On the hash, the field corner sits halfway between the hash and the numbers.
    - The boundary corner sits at the bottom of the numbers.
  - (C, coaching blog) — [Gridiron Strategies, Off-man free techniques](https://gridironstrategies.com/article/off-man-free-techniques)
- **Cushion break point:** a receiver who gets inside about **3–4 yards** of the corner forces a turn-and-run. (C) — [Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)
- **Alternative "7-yard" trigger:** one coaching snippet says that once the WR reaches 7 yd at speed "he is breaking upfield," so open the hips and run. Another says to backpedal **no more than about 5 yd** before transitioning. (C, search-snippet level; the originating pages were not individually verified) — [search results incl. Viqtory Sports, How to coach off-man](https://www.viqtorysports.com/how-to-coach-off-man-coverage/)
- **Pedal drill length:** "start in a backpedal for 7–10 yards," turn 180°, then sprint about 10 yd. Feet no more than 6 inches apart in the stance. Short arm action, because "long arm motions create long steps." Don't open the hips early: receivers stem to exploit an early open. (C, DB camp) — [All Eyes DB Camp, improving off-man](https://alleyesdbcamp.beehiiv.com/p/how-i-improve-off-man-coverage-for-my-clients)
- **Reading the receiver (no step counts):**
  - Match his pace: full sprint means open and run when the cushion breaks.
  - Chop or throttle the feet with his feet until his foot plants.
  - The receiver breaks opposite his plant foot.
  - (C) — [Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)
- **Pedal pace (Bowen-style breakdown).** Match pedal pace to receiver speed and depth: deep vs a fast receiver means a normal pace; tight vs a fast receiver means a faster pace. Turn only when the receiver forces you out of the pedal, then keep your eyes on his outside hip. (C/B) — [Bleacher Report, Defensive Back X's and O's](https://bleacherreport.com/articles/74644-defensive-back-xs-and-os)
- **Shuffle/"scootch."** Oregon's off-man teaching includes a pre-snap "proactive (peir) step" and a "transition from backpedal to scootch." It also reads the WR's **departure angle** to predict the route. Only topic headings were visible. (C) — [MatchQuarters DB 101, Jabbar Muhammad](https://www.matchquarters.com/p/db-101-jabbar-muhammad-off-man-technique-oregon)
- **Release types the off corner must read:** vertical, angle, "radical" (2–3 yd in or out), influence and speed. (C) — [Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)
- **Hip transition, measured.** From NFL Combine pose estimation (40 DBs, about 10k frames, 2016–2023):
  - Peak hip angular velocity in the backpedal-and-transition drill is **150–180°/s**.
  - A **90° hip rotation** is used as the threshold for "transitioned into a sprint."
  - Corners showed a slight correlation between 40 time and transition time. Safeties showed an inverse one.
  - (B) — [SumerSports, DB pose estimation](https://sumersports.com/the-zone/defensive-back-scouting-using-pose-estimation-to-measure-hip-fluidity)
- **Down-and-distance logic is qualitative only:** on 3rd-and-12 conceding a short catch and tackling works; on 3rd-and-3 it loses the down. There is "no universal number of yards." (C) — [Football Nation USA, cushion](https://www.footballnationusa.com/post/what-is-cushion-football-coverage)

### Inferences
- **Hip-turn time.** At a peak of 150–180°/s, a 90° turn takes **at least 0.50–0.60 s (30–36 ticks)**. The average rate is below peak, so the true value is likely 0.55–0.75 s.
  - During this window the DB is not accelerating straight downfield. Model a **speed/position loss of about 1–2 yd** against a receiver at full speed (8.5–9.5 yd/s × about 0.15–0.25 s of net delay over pure sprinting).
  - (C, derived from the B value)
- **Sim cushion defaults (pre-snap depth off the receiver):**

  | Situation | Outside CB | Slot defender |
  |---|---|---|
  | Base | 6–7 yd | 6.5–8 yd |
  | 3rd & long (≥8) | 8–9 yd ("play off the sticks") | 8–9 yd |
  | 3rd & short / red zone | 3–5 yd or press | 3–5 yd or press |

  - Clamp the cushion against the field and the end line.
  - Wider receiver splits (near the sideline) let the corner play tighter with inside shade, because the sideline is help. Condensed splits favor outside shade. (C)
- **Pedal phase state machine:**
  1. Read steps: about 2–3 pedal steps (0.3–0.5 s) while reading the release.
  2. Pedal/shuffle while maintaining cushion.
  3. Transition when cushion ≤ 3.5 yd, *or* the receiver passes about 7 yd downfield at ≥ 85% top speed, *or* the receiver plants (break).
  4. On a plant → plant-and-drive. On a cushion break → open the gate (hip turn) and run.
  - Cap the total pedal at about 5–7 yd of retreat.
  - The step counts are clinic convention (C). No NFL source gave them.
- **Backpedal speed.** Not sourced (see Gaps). A common sim assumption is a pedal top speed of about 55–65% of forward top speed (about 5–6 yd/s for a DB with 9.5 yd/s top speed). This is an unverified convention (C).

### Gaps
- No public NGS split of cushion by down and distance.
- No measured backpedal top speed or pedal acceleration.
- No NFL-sourced read-step count.
- No published hip-turn time in seconds (only angular rate).
- The MatchQuarters off-man episode text (scootch / departure angle) is paywalled or video-only.

---

## 3. Trail technique: hip-pocket position, when it is allowed, how it defends in-breakers vs the deep ball

### Takeaway
In trail, the corner sits **about one step (about 1 yd) behind and slightly inside** the receiver, in his "back/hip pocket," with his back to the LOS. He undercuts short and intermediate breaks and concedes the over-the-top throw to a deep safety. It belongs in 2-Man (and Cover 1 with inside-help rules), not Cover 0. An in-phase "hip" trail defender is still in phase, and good trail players are rated by recovery speed.

### Cited Findings
- **Definition:** the corner plays "a step behind the receiver with his back to the line of scrimmage." It is used in coverages like Cover 2 Man because deep defenders take away what trail leaves open. It takes away underneath routes and forces throws over the top to where a safety helps. (B/C) — [Scouting Academy glossary, Trail Technique](https://scoutingacademy.com/glossary-entry-trail-technique/)
- **Phase language:** corners trail "in their back pocket." As long as the corner is not in front of the receiver he is still in phase, and when trailing he is in phase "hip." (C) — [search result: Scouting Academy / coaching sources](https://scoutingacademy.com/glossary-entry-trail-technique/)
- **Turn-and-run finish (hip-to-hip relationship):** "Put your elbow into his elbow." Look back for the ball only when hip-to-hip. (C) — [Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)
- **No trail without help** (Cover 0 / press with no safety). This is already sourced in `man_and_pressure.md`. Recovery speed and awareness are prerequisites. (B) — [Scouting Academy glossary](https://scoutingacademy.com/glossary-entry-trail-technique/)
- **Cover 4 corner variants:** a corner can trail to force the safety to chase the 7 (corner) route. (B) — [Bleacher Report NFL 101, Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)

### Inferences
- **Sim hip pocket target position:**
  - About 1.0 yd behind the receiver's hip (trailing), and 0.5 yd to the inside (2-Man) or outside (help-side dependent).
  - Fail state: more than 2 yd behind. At that point he is out of phase, and a throw over the top is uncontested by him.
  - (C)
- **Against in-breakers (slant, dig, shallow):** the trail defender is already on the receiver's hip and on the inside path. Reaction is only "turn shoulders and run the inside track," so effective separation gained at the break is small (about 0.5–1 yd). (C)
- **Against the deep ball:** the trail defender cannot play the ball without crossing the receiver. Hand off to the safety's leverage; if no safety arrives, allow a "play the hands" rake attempt at the catch point. (C)

### Gaps
- No tracking-based measurement of hip-pocket distance was found.
- No data on completion rate vs trail technique specifically.

---

## 4. The break: separation gained by route, defender reaction time, and route-runner vs defender skill

### Takeaway
NFL average separation at the target is about **2–3 yards** overall:
- Elite corners allow about **2.0–2.2 yd** per target.
- Go routes average **1.8 yd**, posts **2.4 yd** and corners **2.3 yd** (2018–19 NGS).

The receiver's edge comes from the plant-and-drive. A good DB break is **two steps**: a plant that stops backward momentum, then a drive. Each extra step ("stepping in the bucket," high pad level) costs roughly one more step (about 0.1–0.2 s). No public tracking study gives a DB break reaction time in seconds.

### Cited Findings
- **NGS route separation (2018–19 wideout routes, targeted receivers, yards to nearest defender):**

  | Route | Separation | Catch rate | Route share |
  |---|---|---|---|
  | Post | 2.4 yd | 51.2% | 7.8% |
  | Corner | 2.3 yd | 45% | 4.5% |
  | Go | 1.8 yd | 34.1% | 22.3% |

  Catch rates without separation values:
  - Hitch 69.3%.
  - Out 67.4%.
  - Slant 67.4%.
  - In 62%.
  - Cross 69%.
  - Flat 79.7%.
  - Screen 90%.

  (A) — [NFL.com NGS route recognition model](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)
- **PFF 2023 quality of separation:** slants had the highest open rate league-wide, while **comeback routes generated the highest quality of separation**. (B) — [PFF route concept and separation study](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)
- **Separation allowed by elite corners:**
  - Joe Haden: **2.2 yd** per target (2020), 5th-lowest with a 50-target minimum. (A) — [NFL.com NGS top 10 coverage 2020](https://amp.nfl.com/news/next-gen-stats-top-10-coverage-players-in-2020-49ers-lb-fred-warner-crashes-db-h)
  - Riley Moss: 2.2 yd (2024), tied 3rd-lowest. (A) — [SI Mile High Huddle](https://www.si.com/nfl/broncos/onsi/news/riley-moss-broncos-crucial-nextgen-stat)
  - Gonzalez: about 2 yd at ball arrival (2025), 5th-lowest. (A) — [NFL.com NGS 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)
  - Top corners in 2019 ranged from 2.2 to 3.4 yd. (B, search snippet) — [CBS Boston, Patriots NGS 2019](https://www.cbsnews.com/amp/boston/news/patriots-top-two-cornerbacks-nfl-next-gen-coverage-stats-from-2019)
- **Break mechanics (DB).** The break should take **two steps**:
  1. A plant that stops backward momentum.
  2. A drive step that closes the gap.

  "The defender should only need to make up a step or two." Stepping in the bucket or a high pad level adds an extra step. A corner forced out of his pedal must turn his hips, accelerate and get his eyes right, which is where he loses ground. (C/B) — [Bleacher Report, Defensive Back X's and O's](https://bleacherreport.com/articles/74644-defensive-back-xs-and-os)
- **Plant–point–drive (coaching):**
  - Plant foot "directly underneath your body or in the tube," turned sideways in a "T."
  - Point step within 1 ft of the plant, toes at the receiver's upfield shoulder.
  - Eyes on the upfield shoulder.
  - The ball is caught about **4–6 yd past the recognition point on inside routes** and **8–10 yd on routes breaking away**.
  - Drive through to 2 yd beyond the catch.
  - (C) — [Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)
- **Break angle:** Panthers / USA Football drill, a **45° downhill break** out of the pedal, with feet under the hips and short arm and stride. (C) — [USA Football, Panthers 45-degree downhill break](https://blogs.usafootball.com/blog/1681/skills-and-drills-carolina-panthers-45-degree-downhill-break-defensive-backs)
- **The receiver's side of the break:** separation is created *coming out* of the break by driving into the ground and re-accelerating. A receiver who sinks but cannot re-accelerate stays covered, and a sloppy drive step gives the defender time to recover. (C) — [Coach and Coordinator, Kevin Callahan WR breakpoint fundamentals](https://coachandcoordinator.com/wide-receiver-breakpoint-fundamentals-kevin-callahan/)
- **Tracking studies:**
  - A 2021 Big Data Bowl entry split DB credit into "closing" (change in catch probability from throw to arrival) and "breakup." Neither reaction time nor closing speed was reported as a standalone number. (B) — [Kaye et al., 2021 Big Data Bowl submission](https://mrkaye97.github.io/posts/2021-01-07-our-2021-big-data-bowl-submission/index.html)
  - BDB tracking runs at **10 Hz**, which limits reaction-time resolution to 0.1 s. (A) — [NFL Big Data Bowl overview](https://operations.nfl.com/the-game/big-data-bowl/2019-big-data-bowl)

### Inferences
- **Separation-at-break model:** sep_at_break = v_WR × (t_react + t_plant_extra) − closing gained by angle.
  - Defender reaction to the receiver's plant: base about **0.20–0.30 s (12–18 ticks)** for an average corner, a human visual-motor reaction floor plus a read.
  - Plant cost: about **0.10–0.15 s (6–9 ticks)** for a clean two-step break, plus about 0.10–0.15 s per extra step for poor technique.
  - With the receiver at about 7–8 yd/s out of the cut, that produces about 1.5–3 yd of raw separation. Over the rest of the route it should drift to the NGS 2–2.5 yd average at the target.
  - (C. The reaction time is a general human-performance convention and was **not found in a football tracking source**.)
- **Route modifiers (relative to the average break; C, ordered from NGS/PFF):**
  - Comeback/curl: largest separation, because the defender's backward momentum must be reversed. Use about +0.5 yd.
  - Slant: high open rate but small yards. The break is early and short, so the window is open quickly.
  - Out: moderate. Outside leverage negates it.
  - Dig: moderate.
  - Post/corner: about 2.3–2.4 yd.
  - Go: 1.8 yd (no break, only speed).
- **Skill scaling:**
  - Elite corners allow about 2.0–2.2 yd at target vs a league-typical 2.5–3 yd. That is roughly 0.5–1.0 yd less.
  - Elite separators (e.g. A.J. Brown vs press) should gain about +0.5–1 yd over average at the break.
  - Map ratings so that a ±2 SD rating difference moves sep_at_break by about ±1 yd and t_react by about ±0.1 s.
  - (C)

### Gaps
- No public league-average separation at the target split by man vs zone.
- No separation-in-yards values for slant, out, curl or dig from NGS. Only post, corner and go were found.
- No tracking-measured DB reaction time to a receiver's break.

---

## 5. Physical limits: backpedal vs forward speed, pedal-to-sprint transition, closing on the ball

### Takeaway
Public data covers only hip angular velocity (150–180°/s peak) and coaching benchmarks. Backpedal speed, pedal-to-sprint time and closing speed after the throw are **not published** in any source found. The sim must use derived or conventional values and tune them against separation targets.

### Cited Findings
- **Hip transition:** peak hip angular velocity is 150–180°/s, with a 90° rotation as the "transitioned" threshold. (B) — [SumerSports](https://sumersports.com/the-zone/defensive-back-scouting-using-pose-estimation-to-measure-hip-fluidity)
- **Backward running biomechanics (non-football lab study):** backward runners spend more time on the ground than forward runners at max and at equal speed. This implies a lower top speed backward. (B) — [University of Oregon backward running study](https://pages.uoregon.edu/btbates/backward/alan2.htm)
- **Combine drill benchmark:** a DB's backpedal-and-react drill time should "roughly mirror" his 40 time. (C) — [Coaches Insider, DB combine drills](https://coachesinsider.com/football/defensive-backs-specific-combine-drills)
- **Top speeds:** DBs can exceed **9.4 m/s (about 10.3 yd/s, 21 mph)**, yet sprint very little in games. (B) — [SimpliFaster, backward running](https://simplifaster.com/?p=44198)

### Inferences
- **Sim physics defaults** (C, tune against NGS separation):

  | Quantity | Value |
  |---|---|
  | Forward top speed | 9.5–10.3 yd/s (rating-scaled) |
  | Backpedal top speed | about 0.55–0.65 × forward (5.5–6.5 yd/s) |
  | Pedal acceleration | about 60% of forward acceleration |
  | Hip turn (pedal → sprint) | 0.5–0.7 s (30–42 ticks), speed held at about 50% of pedal speed |
  | Plant-and-drive deceleration | stop backward motion in about 0.15 s, then accelerate downhill at full forward acceleration |

- **Closing speed on a thrown ball:** a DB who reads the throw at release (reaction about 0.2–0.3 s after release) can close about 1–1.5 yd during a 0.8–1.0 s ball flight on a 10-yard throw. This is consistent with NGS elite corners allowing about 2 yd at arrival vs about 2.5–3 at the throw. (C)

### Gaps
- No NGS or BDB public number for DB backpedal speed, pedal-to-sprint time in seconds, or closing speed after the throw.

---

## 6. How ratings matter: measurable differences between elite and average corners

### Takeaway
NGS gives concrete elite-vs-average spreads to tune ratings against:

| Metric | Elite corners | League average |
|---|---|---|
| Target rate | 10–12% | 15.1% (2024) |
| Separation at target | about 2.0–2.2 yd | not published |
| Tight-window rate in man (<1 yd) | 40–52% | not published |
| Open-receiver rate when targeted | under 10% (best) | not published |
| Yards per coverage snap | 0.4–0.5 | not published |
| Completion % allowed | under 50% | not published |

### Cited Findings
- **Target rate:** the 2024 CB average is **15.1%** of coverage snaps. Surtain had 10.4% (6th-lowest of 116 with 300+ snaps), Lenoir 11.6%, Terrell 11.2% and Still 11.1%. (A) — [NFL.com NGS 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)
- **Tight-window rate in man (<1 yd separation):** Gardner about 52% (league high, about 10 points above anyone but Surtain), Surtain 51.5% and Dean 40.0%. (A) — [NFL.com NGS 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)
- **Open-receiver rate on targets:** Terrell 6.3% (lowest, 10-target minimum) and Dean 18.8% (7th-lowest, 20-target minimum). (A) — [NFL.com NGS 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)
- **Yards per coverage snap:** Terrell 0.4 (fewest), Lenoir 0.5. (A) — same source.
- **Plays on the ball:** Surtain had 26.5% of targets (3rd-highest).
  - Downfield (10+ air yards) completion allowed: Stingley 15.4% in 2024, the lowest since 2018.
  - (A) — same source.
- **Time in tight coverage:** McDuffie had 7 min 12.7 s since 2024, about 1 minute more than anyone else. (A) — same source.

### Inferences
- **Rating map:**
  - Coverage rating → separation at target: elite 2.0 yd, average about 2.6 yd, poor about 3.3 yd.
  - Press rating → release delay at 1.5 s: elite 1.3 yd, average 0.5 yd, poor about 0 or a whiff.
  - Ball-skills rating → play-on-ball rate: elite about 25% of targets, average about 12–15%.
  - Tune `tools/tune` to hit an average target rate of about 15% and an elite tight-window rate in man of about 50%.
  - (C)

### Gaps
- The league averages for tight-window rate, open rate on targets and separation allowed are not stated in the public NGS articles found. The NFL.com 2022 coverage top-10 page returned HTTP 500.
