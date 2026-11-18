# Let help decide every man defender's leverage

Man coverage in the sim should come down to one rule plus four techniques. The rule: **a man defender takes away the side where he has no help and gives up the side where help lives.** Cover 1 corners shade outside and funnel receivers to the post safety and the hole player. Cover 0 defenders protect inside from on top and never trail. 2-Man defenders play inside or underneath and trail at the hip, because the halves safeties own everything over the top ([Bleacher Report, NFL 101 Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1); [Scouting Academy, 2 Man](https://scoutingacademy.com/itp-glossary-2-man/); [coaching-college-football](https://coaching-college-football.blogspot.com/2016/12/man-press-technique-part-2-of-2.html)). The techniques are press, off-man, trail and the break. Tracking data gives these technique targets:

| Measure | Value | Source |
|---|---|---|
| Press definition | under 3 yards of cushion | [NFL.com NGS](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far) |
| Average pre-snap cushion | about 6 yards | [JetsXFactor](https://jetsxfactor.com/2022/06/26/ny-jets-receiver-separation-metrics/) |
| Receiver depth 1.5 s after the snap | 2.63 yd pressed vs 3.14 yd not pressed | [StatsBomb](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/) |
| Separation at the target, by route | go 1.8 yd, corner 2.3 yd, post 2.4 yd | [NFL.com NGS route model](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model) |
| Separation allowed by elite corners | about 2.0–2.2 yd per target | [NFL.com NGS 2020](https://amp.nfl.com/news/next-gen-stats-top-10-coverage-players-in-2020-49ers-lb-fred-warner-crashes-db-h) |

The body-mechanics numbers the engine needs most are not published anywhere found: backpedal speed, read-step counts, how long the hip turn takes, how fast a defender reacts to the break, and how many yards a clean release wins. This report derives each of them from what is measured and marks it **[C]**: a tuning knob to fit against the NGS outcomes above, not a fact. For tuning, two things matter most:

- **Press is close to neutral in EPA.** It lowers separation but raises the defender's target rate ([StatsBomb](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/)).
- **Man coverage is about 22–26% of NFL dropbacks**, concentrated on third down and in the red zone ([Sharp Football](https://www.sharpfootballanalysis.com/stats-nfl/nfl-coverage-schemes/)).

Coverage-level structure is already covered in the earlier report, `E:/football/reports/NFL defensive coverage review.md`: the Cover 1 free-defender variants, the RB green-dog and hug rules, fire zones, coverage mix and league tuning targets. Deep-zone and Cover 1 post-safety rules are in `E:/football/reports/NFL zone defender rules.md`. This report refers to both rather than repeating them.

Confidence grades used throughout:

- **[A]** tracking or charting data, or several agreeing sources.
- **[B]** one source, usually NFL film writing or a clinic.
- **[C]** convention or engineering inference.

Ticks assume the sim's fixed 60 Hz step (1 tick = 0.0167 s; 0.1 s = 6 ticks). Depths are yards from the receiver or from the line of scrimmage (LOS), as stated.

## Help available sets shade, depth and the "beaten" behavior

Every man defender should carry a `help` set, built from {deepMiddle, deepHalfSameSide, holeUnderneath, sideline}. One table then turns that set into leverage. The sourced core of the table comes from Matt Bowen's NFL 101 Cover 1 breakdown **[B, NFL film]** ([Bleacher Report](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)):

- Cover 1 is played "from an outside leverage position," on the receiver's outside shoulder or outside eye.
- Outside-breaking routes are taken away and receivers are funneled inside the numbers, to the free safety over the top and to the Mike in the hole for slants and Hi-Lo crossers.
- Off corners align about **7–8 yards** deep. They flat-foot read three-step routes and pedal only when the cushion is threatened.
- **Plus-split exception:** when a receiver aligns 2–3 yards outside the numbers, the corner may flip to inside shade and treat the sideline as help against the fade and the comeback.

Two other sources show why the shade is outside:

- Raiders film in 1 Robber shows the corner "running" an in-breaking tight end into the robber **[B]** ([SI, Cover One Robber](https://www.si.com/nfl/colts/film/gus-glossary-cover-one-robber)).
- Offenses beat Cover 1 by attacking the perimeter "away from where the deep safety can help" **[B]** ([Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters)).

The sources conflict on Cover 0:

- A 2005 Ravens playbook excerpt says coverage players "can not get beat inside" **[B, snippet]** ([Scribd](https://www.scribd.com/doc/228639834/2005-Baltimore-Ravens-Rex-Ryan)).
- A low-authority video-game shading guide says not to shade inside without middle help ([civil.gg](https://civil.gg/tips/cfb-26-man-coverage-shading-guide)).

The NFL playbook wins. The reconciliation is to protect inside *from on top*: inside shade, plus a hard constraint that the defender's depth stays at least one yard past the receiver's depth until the break. A DB camp also advises against trap or squat technique in Cover 0 outside the red zone, and names pedal technique as the best fit **[B, snippet]** ([All Eyes DB Camp](https://alleyesdbcamp.beehiiv.com/p/3-man-techniques-all-safeties-should-master)).

2-Man has an unsettled variant. Most sources describe inside or underneath leverage with trail. One coaching family describes an outside-funnel variant ([Viqtory Sports](https://www.viqtorysports.com/what-is-cover-5-in-football/)). The engine should default to inside-trail and keep outside-funnel as a call tag.

| Coverage (help) | Shade | Pre-snap depth | Stays on top? | When beaten | Conf. |
|---|---|---|---|---|---|
| Cover 1 (deepMiddle + hole) | Outside eye, about 0.5–1.0 yd outside | Press 1.0 yd, or off 7–8 yd | Yes, vs outside breaks | Inside release: stay on the hip and let the free safety or hole player take it. Never concede outside | B (shade, depth); C (yards of shade) |
| Cover 1, plus split (receiver ≥ 2 yd outside the numbers) | Inside eye | As Cover 1 | Yes | Sideline counts as help vs fade and comeback | B |
| Cover 0 (none) | Inside eye or head-up | Press 1.0 yd, or off 5–7 yd and deep enough for the receiver's speed | **Always**: own depth ≥ receiver depth + 1.0 yd until the break | Never trail. Pedal or bail to stay on top | B (inside rule); C (depths, +1 yd) |
| 2-Man (deepHalf × 2) | Inside or underneath | Press, or 5–7 yd | No | Trail at the hip and undercut the break. Concede vertical to the half safety | A (trail with help); B (leverage); C (depth) |
| Any, red zone, defender's back near the end line | Inside | 3–5 yd or press | End line is help | Squat or trap allowed | B (red-zone exception); C |

Two more inputs adjust the table:

- **Field position.** Wide splits near the sideline let the corner play tighter with inside shade, because the boundary helps. Condensed splits favor outside shade **[C]**.
- **Run support.** The earlier report sets run-support weight to fall as trail commitment rises **[C]**. Trail corners have their backs to the LOS **[B]** ([Viqtory Sports](https://www.viqtorysports.com/what-is-cover-5-in-football/)).

## Press wins about half a yard at 1.5 seconds, and a whiff gives back 2–4 yards

### Definitions and rates

Tracking providers define press loosely:

- NGS counts any receiver with **less than 3 yards of cushion** **[A]** ([NFL.com NGS 2025](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far); [Zebra NGS release](https://www.silicon.co.uk/press-release/data-experts-share-super-bowl-lix-predictions-through-lens-of-next-gen-stats)).
- StatsBomb is stricter: within **2 yards of the LOS and within 1 yard laterally** at the snap **[B]** ([StatsBomb](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/)).

The sim should record "press" by the NGS rule, so its stats are comparable to published ones.

How often corners press varies widely:

- The Chiefs' outside corners pressed on **51.5%** of snaps in 2024, the league high **[A]** ([Zebra NGS](https://www.silicon.co.uk/press-release/data-experts-share-super-bowl-lix-predictions-through-lens-of-next-gen-stats)).
- In 2025, Sauce Gardner pressed on **53.7%** (up from 32.4%), Trent McDuffie on **45.1%** and A.J. Terrell on **44.4%** **[A]** ([NFL.com NGS](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)).

A team-level press rate of roughly **30–50% of outside-corner snaps** is therefore realistic, with press-heavy teams at the top of that range.

### What press does to the route

The one measured timing effect comes from StatsBomb tracking **[B; one study with an unstated sample, excluding throws under 2 s]** ([StatsBomb](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/)):

- NFL receivers are **3.14 yards downfield at 1.5 s when not pressed, and 2.63 yards when pressed**, about 16% less.
- The best presser in the sample, Joshua Williams, held receivers to **1.8 yards**. DaRon Bland was the worst qualifier at **3.65**.
- Most corners allowed less separation when pressing. Cooper DeJean, in college, allowed about **2 yards pressing and over 4.5 off**.
- Pressing defenders were *more* likely to be targeted, and EPA allowed vs press rate was "about as flat as can be."

PFF's 2023 open rates show the same effect at the catch point: **33.2% open vs press and 62.2% vs non-press** **[A]** ([PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)).

Elite pressers produce outlier results **[A]** ([NFL.com NGS](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far)):

- Gardner allowed one open receiver on 37 press targets (2.8%) since 2024.
- McDuffie allowed 8 catches for 83 yards with 5 pass breakups on 14 press targets.

On the receiver side, A.J. Brown led all receivers with 100+ press routes in 2024, with a **37.3% target rate and 3.5 yards per route run** vs press **[A]** ([Zebra NGS](https://www.silicon.co.uk/press-release/data-experts-share-super-bowl-lix-predictions-through-lens-of-next-gen-stats)). The sim must therefore let elite releasers punish press, not just survive it.

### Technique

Press technique is taught as:

- a jab or "step" for patience;
- a "kick" step for position;
- open hips without crossing the feet;
- hands to the chest, then mirror the release.

**[B]** ([ESPN, Seahawks step-kick](https://www.espn.com/blog/seattle-seahawks/post/_/id/14964/step-kick-is-one-secret-to-seahawks-success-on-defense); [coaching-college-football](https://coaching-college-football.blogspot.com/2016/12/man-press-technique-part-2-of-2.html)). One clinic teaches the order eyes → feet → hands, then a retreat step and a club **[C]** ([Scribd corner outline](https://www.scribd.com/presentation/442565910/corner-powerpoint-pptx)). No step counts or tick timings exist in any NFL source found.

The engine models press as one contest. The calibration below is derived from StatsBomb **[C]**:

| Parameter | Average | Elite | Poor | Notes |
|---|---|---|---|---|
| `pressDepth` | 1.0 yd | 1.0 yd | 1.0 yd | Shade 0.5–1.0 yd toward the no-help side |
| Engagement window | 18–48 ticks (0.3–0.8 s) | — | — | Contest resolved by press rating vs release rating |
| Release delay (win) | 4–6 ticks (0.06–0.10 s) → **0.5 yd at t = 90** | 9–15 ticks (0.15–0.25 s) → **1.3 yd** | ~0 | Hits 3.14 → 2.63 yd and Williams's 1.8 yd |
| Whiff (receiver wins clean) | Defender loses reaction time plus a turn: 18–30 ticks (0.3–0.5 s) → **2–4 yd** head start | — | — | Matches DeJean's 2 yd vs 4.5 yd spread |
| Contact window | Receiver within 5 yd of the LOS and ball not thrown | — | — | Past that, contact rolls for illegal contact or holding |

Two caveats apply:

- The 5-yard contact rule (NFL Rule 8, Section 4) is well known, but the rulebook was not fetched in this research. Verify it at [operations.nfl.com](https://operations.nfl.com/the-rules/nfl-rulebook/) before coding.
- A whiff with no help behind it (Cover 0) is the defense's worst state. The sim should produce it often enough that Cover 0 shows its documented boom-or-bust spread.

### Press read → action table **[C, from B technique]**

| Read (ticks 0–48) | Action |
|---|---|
| Receiver's release goes toward the help side | Kick-slide and mirror without opening early. Allow the release to the help, with hands on |
| Receiver's release goes toward the no-help side | Jam on the near shoulder and reroute. Win the contest → delay. Lose → whiff state |
| Receiver goes vertical, defender in phase (hip-to-hip) | Turn and run on the receiver's hip. Elbow into elbow. Look back only when hip-to-hip ([Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)) |
| Whiff, help over the top | Trail technique: recover to the hip pocket |
| Whiff, no help | Sprint to regain top-side position. If the gap is over 2 yd at the throw, play the hands at the catch point |
| Receiver past 5 yd, ball not thrown | Hands off. Any contact is a penalty roll |

## Off-man corners sit 6–8 yards deep and turn when the cushion drops to 3–4

### Measured cushion

NGS defines cushion as the distance from the receiver to his nearest defender at the snap, on targeted plays **[A]** ([4for4](https://www.4for4.com/2020/preseason/understanding-nfl-next-gen-stats)).

- League average is about **6.1 yards** for wideouts and **5.8 for tight ends** (2021) **[A]** ([JetsXFactor](https://jetsxfactor.com/2022/06/26/ny-jets-receiver-separation-metrics/); [RotoBaller](https://www.rotoballer.com/next-gen-stats-review-2023-wide-receivers-and-tight-ends/1334129)).
- In 2025, every 100-target receiver averaging **6.5+ yards** of cushion was slot-heavy, and every one **under 5.7** was an outside receiver **[B]** ([Fantasy Index](https://fantasyindex.com/2026/02/19/factoid/receivers-with-room-to-operate)).

The 6-yard average blends press snaps (about 1 yard) with off snaps. Off-man depth itself must therefore be deeper than 6: Bowen's 7–8 yards for Cover 1 and the clinic figure of 6–7 both fit.

### Technique sources

- Coaching sources align off-man at "six–seven yards." Outside alignment protects against out-breakers and inside alignment against in-breakers. Landmarks are set by the hash **[C]** ([Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)).
- The corner matches the receiver's pace, chops his feet until the receiver plants, and expects the break opposite the plant foot. A receiver who closes inside about **3–4 yards** forces the turn-and-run **[C]** ([Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques)).
- Clinic guidance caps the pedal at about 5–7 yards of retreat. Opening the hips early invites stems and double moves **[C]** ([All Eyes DB Camp](https://alleyesdbcamp.beehiiv.com/p/how-i-improve-off-man-coverage-for-my-clients); [Viqtory Sports](https://www.viqtorysports.com/how-to-coach-off-man-coverage/)).
- Oregon's off-man teaching includes a "scootch" (shuffle) transition out of the backpedal and reads the receiver's **departure angle** to predict the route **[C, headings only]** ([MatchQuarters, Jabbar Muhammad](https://www.matchquarters.com/p/db-101-jabbar-muhammad-off-man-technique-oregon)).
- Bowen's Cover 1 corners flat-foot read three-step routes before they pedal **[B]** ([Bleacher Report](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)).

### The hip turn: the one measured mechanical number

SumerSports pose estimation of 40 Combine DBs measured peak hip angular velocity of **150–180°/s** in the backpedal-transition drill, using a 90° rotation as the threshold for "transitioned" **[B]** ([SumerSports](https://sumersports.com/the-zone/defensive-back-scouting-using-pose-estimation-to-measure-hip-fluidity)). A 90° turn at peak rate takes at least 0.50–0.60 s. Average rate is below peak, so the engine's hip turn is **30–42 ticks (0.5–0.7 s)**. Speed is held at about half of pedal speed during the turn, which costs **1–2 yards** against a receiver at full speed **[C, derived]**.

Backpedal top speed is unpublished. Lab work shows backward runners spend more time on the ground than forward runners **[B]** ([University of Oregon](https://pages.uoregon.edu/btbates/backward/alan2.htm)). The sim's 0.55–0.65 × forward speed is a convention **[C]**.

### Off-man parameters

| Parameter | Value | Ticks | Conf. |
|---|---|---|---|
| Cushion, outside CB, base | 6–7 yd (Cover 1: 7–8) | — | B/C |
| Cushion, slot defender, base | 6.5–8 yd | — | B (NGS slot vs outside), C |
| Cushion, 3rd and 8+ | 8–9 yd ("off the sticks") | — | C ([Football Nation USA](https://www.footballnationusa.com/post/what-is-cushion-football-coverage): no universal number) |
| Cushion, 3rd and short or red zone | 3–5 yd or press | — | C |
| Read steps (flat-foot or slow pedal) | 2–3 steps | 18–30 (0.3–0.5 s) | B (flat-foot), C (count) |
| Backpedal top speed | 0.55–0.65 × forward (5.5–6.5 yd/s) | — | C |
| Pedal acceleration | 0.6 × forward | — | C |
| Maximum pedal retreat | 5–7 yd | — | C |
| Cushion-break trigger | gap ≤ 3.5 yd, or receiver past 7 yd downfield at ≥ 85% top speed | — | C (from clinic 3–4 yd and 7 yd) |
| Hip turn ("open the gate") | 90°, speed held at 50% | 30–42 (0.5–0.7 s) | B (rate), C (time) |

### Off-man read → action table **[C]**

| State | Read | Action |
|---|---|---|
| READ | Quick-game release (receiver's depth ≤ 3 yd at tick 30, or the QB's drop is complete) | Sit, then plant and drive on the first break |
| READ | Vertical release at speed | Start the pedal and match the receiver's pace |
| READ | Release toward the no-help side ("radical" 2–3 yd release) | Shuffle or scootch laterally while keeping the shade |
| PEDAL | Receiver plants (deceleration over 4 yd/s² with heading change > 30°) | Plant-and-drive toward the break side (see the break section) |
| PEDAL | Cushion ≤ 3.5 yd, or depth and speed trigger | Open the gate toward the receiver's release side, then run in phase |
| PEDAL | Retreat cap reached and receiver still stemming | Transition to a shuffle and keep eyes on the hips |
| RUN (in phase) | Receiver breaks | Break with the drive-step cost below |
| RUN (in phase) | Ball thrown, defender hip-to-hip | Turn the head and play the ball |
| RUN (out of phase, > 2 yd) | Ball thrown | Play the hands at the catch point. No head turn |

Bail is the Cover 3 and fire-zone corner's technique, not a man technique. It belongs to the zone report: sink, stack the receiver, outside leverage, funnel to the post. In Cover 0 man, "bail" means the same open-and-sink action used only to stay on top. Treat it as a pedal variant that opens at the snap.

## Trail lives one yard behind the hip and only with help over the top

Trail means playing "a step behind the receiver with his back to the line of scrimmage." It takes away underneath routes and forces throws over the top, where a safety helps. It belongs to coverages like 2-Man **[B]** ([Scouting Academy, Trail Technique](https://scoutingacademy.com/glossary-entry-trail-technique/)).

- Trailing in the receiver's back pocket counts as in phase ("hip"), as long as the defender is not in front of the receiver **[C]** (same).
- Trail is not taught in press man without safety help **[B]** ([coaching-college-football](https://coaching-college-football.blogspot.com/2016/12/man-press-technique-part-2-of-2.html)).
- NFL film of the 49ers bracketing Davante Adams shows the corner trailing *because* the safety was over the top. The coaching point is "knowing where your help is" **[B]** ([Coach Kou](https://coachkoufootball.substack.com/p/coaching-defense-effective-ways-to)).
- Cover 4 corners can also trail on purpose, forcing the safety to chase the corner route **[B]** ([Bleacher Report, Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4)).

No tracking source measures hip-pocket distance or completion rate against trail. The engine geometry below is **[C]**:

| Parameter | Value |
|---|---|
| Target slot | 1.0 yd behind the receiver's near hip; 0.5 yd inside in 2-Man, or toward the no-help side otherwise |
| In-phase tolerance | ≤ 2.0 yd behind. Past that: OUT_OF_PHASE, and the throw over the top is uncontested by him |
| Separation gained by in-breakers (slant, dig, shallow) | 0.5–1.0 yd. The defender is already on the inside track |
| Deep ball | Hand off to the safety. If no safety arrives by the catch point, play the hands |
| Run-recognition delay | Highest of any man state (back to the LOS) |

## The break decides separation, and NGS puts it at 1.8–2.4 yards at the target

### Measured outcomes

NGS route data for targeted wideouts in 2018–19 **[A]** ([NFL.com NGS route model](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model)):

- **Go routes average 1.8 yards** of separation with a 34.1% catch rate.
- **Corners average 2.3 yards** with a 45% catch rate.
- **Posts average 2.4 yards** with a 51.2% catch rate.

Catch rates without separation values:

| Route | Catch rate |
|---|---|
| Hitch | 69.3% |
| Out | 67.4% |
| Slant | 67.4% |
| In | 62% |
| Cross | 69% |
| Flat | 79.7% |
| Screen | 90% |

PFF found that slants have the highest open rate league-wide, while **comebacks generate the highest quality of separation** **[B]** ([PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)).

### Break mechanics

A good DB break takes **two steps**: a plant that stops backward momentum, then a drive. Stepping in the bucket or a high pad level adds a step. A corner forced out of his pedal loses ground turning his hips and finding the receiver with his eyes **[B]** ([Bleacher Report, DB X's and O's](https://bleacherreport.com/articles/74644-defensive-back-xs-and-os)).

Clinic detail **[C]** ([Gridiron Strategies](https://gridironstrategies.com/article/off-man-free-techniques); [USA Football, Panthers drill](https://blogs.usafootball.com/blog/1681/skills-and-drills-carolina-panthers-45-degree-downhill-break-defensive-backs)):

- The plant foot sits under the body, then a point step within a foot of it.
- Eyes go to the receiver's upfield shoulder, on a **45° downhill** angle.
- The catch comes **4–6 yards past the recognition point on inside routes and 8–10 on routes breaking away.**

From the receiver's side, separation comes out of the break by driving into the ground and re-accelerating. A receiver who sinks but cannot re-accelerate stays covered **[C]** ([Coach and Coordinator](https://coachandcoordinator.com/wide-receiver-breakpoint-fundamentals-kevin-callahan/)).

No tracking study publishes a DB's reaction time to the break. Big Data Bowl data runs at 10 Hz, which limits that resolution anyway **[A]** ([NFL Big Data Bowl](https://operations.nfl.com/the-game/big-data-bowl/2019-big-data-bowl)).

### Break model **[C]**

Raw separation at the break is:

`sep = v_WR × (t_react + t_plant + n_extraSteps × t_step) − angleGain`

| Term | Average | Elite | Poor |
|---|---|---|---|
| `t_react` (to the receiver's plant) | 15 ticks (0.25 s) | 9 ticks (0.15 s) | 21 ticks (0.35 s) |
| `t_plant` (clean two-step break) | 6–9 ticks | 6 | 9 |
| Extra steps (bucket step, high pads) | 0–1 | 0 | 1–2 |
| `t_step` per extra step | 6–9 ticks | — | — |
| Receiver re-acceleration out of the cut | 7–8 yd/s | Elite route-runner +0.5–1.0 yd net | — |

With these values a typical break produces 1.5–3 yards of raw separation. Closing during the ball's flight (below) pulls that down toward the NGS figure of about 2–2.5 at the target.

### Route modifiers vs man

The route modifiers come from PFF's 2023 man-vs-zone open rates. The earlier review lists them in full; the man-relevant rows are:

| Route | Open rate vs man |
|---|---|
| Slant | 63.9% (top route vs man) |
| Whip | 57.7% |
| Hitch | 46.8% (vs 57.3% vs zone) |
| Corner | 43.5% (vs 22.1% vs zone) |
| Seam | 42.4% (vs 26.9% vs zone) |

**[A]** ([PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)). Only seams, posts and crossers averaged positive separation grades against press **[A]** (same). PFF also says "crossers thrive against man coverage" **[B]** ([PFF 2025, snippet](https://www.pff.com/news/nfl-best-wide-receiver-on-each-route-in-2025?mm-view=app)), and the slot fade is called "the most well-known man beater" **[B]** ([Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters)).

| Route | Break-separation modifier (man) | Open-rate multiplier vs zone baseline | Basis |
|---|---|---|---|
| Go / fade | none (speed only); target 1.8 yd | — | A (NGS) |
| Post | target 2.4 yd | — | A (NGS) |
| Corner | target 2.3 yd | ×1.6–2.0 | A |
| Seam | +0.3 yd | ×1.5 | A (rate); C (yards) |
| Slant | early, short break; opens fast | ×1.35 | A (rate); C |
| Comeback / curl | +0.5 yd (the defender's backward momentum must reverse) | — | B (quality); C (yards) |
| Out | 0 vs inside shade, −0.5 yd vs outside shade | — | C |
| Dig / in | 0 | — | C |
| Crosser / shallow | +0.3 yd, +rub chance | ×1.3 | B (rate); C (yards) |
| Hitch | −0.3 yd | ×0.8 | A (rate); C |

### Closing on the ball **[C]**

The defender reacts 12–18 ticks after the QB's release, then closes at full forward acceleration toward the predicted catch point, aimed at the receiver's upfield shoulder. On a 10-yard throw with 0.8–1.0 s of flight, that gains about **1–1.5 yards**, consistent with elite corners allowing about 2 yards at arrival. The catch-point resolution uses PFF's window values:

| Window | Completion % | EPA per dropback |
|---|---|---|
| Open | 77.9% | +0.35 |
| Tight | 24.5% | −0.41 |

**[A]** ([PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses)).

## Assignments and combinations reduce to five pair states

### Assignment ladder

Bowen's NFL ladder **[B]** ([Bleacher Report](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)):

- Corners take the #1 receivers.
- The strong safety takes the closed-side tight end or #2 and works "to the hip to help inside."
- In nickel, the nickel takes the slot, and the strong safety rotates down from two-high to take the tight end.
- One linebacker takes the back and the other becomes the hole player.
- Defenders "travel" with receivers by alignment or motion.

The Cover 0 example has corners on X and Z, the strong safety on the tight end, the free safety on the slot and the Sam on the back **[B]** ([Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-0-in-football)).

Brackets sit on top of this ladder:

- The Patriots bracketed Robert Woods in Super Bowl LIII and played "man on everybody else" **[B]** ([Coach Kou](https://coachkoufootball.substack.com/p/coaching-defense-effective-ways-to)).
- Their 2016 film shows McCourty stepping up from depth to bracket the top receiver while Harmon rotated to the post **[B]** ([Mark Bullock](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)).

Engine pass, run once after the formation settles and again on motion **[C]**:

1. Bracket or travel targets first.
2. Corners on the outermost receivers.
3. Nickel or dime on the next slot.
4. Strong safety or linebacker on the tight end, by matchup tag.
5. Linebackers on the backs, using the RB state machine in the earlier report.
6. Leftover defenders go free (hole, robber or rusher).
7. Ties are broken by defender id, for determinism.

On cross-formation motion, a travel defender follows; otherwise the ladder re-runs (a "lock/swap" check). Motion is itself a Cover 1 beater, because it can force a defender to trail across the formation **[B]** ([Throw Deep](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters)). No source gives NFL travel rates.

### Combination rules

Most combination rules come from one coaching source **[B]** ([Coaches Insider](https://coachesinsider.com/football/effective-strategies-for-dealing-with-man-coverage-beaters-stacks-bunches-and-mesh-article/)):

- **In/Out** puts two defenders at the same depth. The inside defender takes the first inside or second outside route; the outside defender takes the first outside or second inside route. They jump the declared cut, then lock on.
- **Bunch 3-Way:** the outside defender takes the first out, the inside defender the first in, and the middle defender aligns slightly deeper and takes the deepest middle route.
- **Bunch "lock it up":** pure man is legal only if "all three defenders … align at different levels."
- **Bunch "press the point":** an inside-shade jam that stops the point man from getting inside early **[B]** ([All Eyes DB Camp](https://alleyesdbcamp.beehiiv.com/p/defend-that-bunch-set-point-man)).

Mesh has two pre-assigned answers **[B]** (Coaches Insider):

- With a spare defender, he doubles one mesh runner, and the man defender who now has help "releases his receiver and zones up with eyes inside."
- Without one, "cornerbacks are taught to get over the mesh, while safeties and linebackers stay under."

Crossers can also be traded post-snap:

- In the 2020 NFC Championship, Tampa Bay's safety "cut" Allen Lazard's shallow crosser out of 2-Man "since he had a clear path and a better angle" **[B, NFL film]** ([Football Film Room](https://www.footballfilmroom.com/p/cutting-the-crosser)).
- Washington's hole player cuts a crosser "with a significant leverage advantage." The trailing man defender then "peel[s] off and replace[s] the hole defender" **[B, NFL film]** ([Mark Bullock](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)).

Brackets split by alignment **[B]** ([Coach Kou](https://coachkoufootball.substack.com/p/coaching-defense-effective-ways-to); [runcodhit, snippet](https://runcodhit.blogspot.com/2010/10/bracket-coverage-part-i-basics.html)):

- A slot or tight end gets a horizontal in/out bracket. Against Justin Jefferson at #2, the safety took inside breaks and the corner outside, and "once the move happens the other player will pass it off and look for work."
- An outside #1 gets a vertical over/under bracket: the corner trails underneath and the safety stays on top.

In every bracket the man defender plays leverage *away* from his helper.

| Pair state | Trigger | Rule | Freeze / timing | Conf. |
|---|---|---|---|---|
| `LOCK` | Default; or bunch "lock" call | Pure man. Defenders' depths staggered by ≥ 1.5 yd when receivers are condensed | — | B (stagger); C (1.5 yd) |
| `INOUT` | Two eligibles on one side within 2 yd laterally, or stacked (depth gap ≥ 1 yd) | Equal depth. First in / first out | Freeze at the first declared break or tick 60 (1.0 s) | B (rule); C (thresholds) |
| `THREEWAY` | Three-man bunch | Outside defender: first out. Inside defender: first in. Middle defender, 1–2 yd deeper: deepest middle | As INOUT | B; C (depth) |
| `BRACKET_INOUT(t)` | Slot or tight end marked as priority | Man defender plays leverage opposite the helper; the first breaker goes to the defender on that side; the other "looks for work" | At the break | B |
| `BRACKET_OVERUNDER(t)` | Outside #1 marked | Man defender inside or underneath, trailing; helper on top at 12–15 yd | — | B (shape); C (depth) |
| `CUT` | A crosser enters a free or deep defender's area with an angle advantage, under 5–6 yd deep | Cutter takes the crosser; the original defender peels to the hole or zone, eyes inside | One cut per play | B; C (depth) |

**Rub avoidance [B rule, C distance].** When a defender's path to his man passes within 1.5 yards of another receiver, corners go OVER (behind the trash) and safeties and linebackers go UNDER. If a free defender has doubled that runner, the man defender releases and zones with his eyes inside.

The cost of failure is what makes rubs work: post-corner "scissors" and mesh crossers are listed beaters of Cover 1 and Cover 0 **[B]** ([Throw Deep, Cover 1](https://throwdeeppublishing.com/blogs/football-glossary/five-cover-one-beaters); [Throw Deep, Cover 0](https://throwdeeppublishing.com/blogs/football-glossary/what-is-cover-0-in-football)). The sim should model a collision that costs the defender **10–20 ticks** **[C]**, and an In/Out call should erase most of that cost. No source quantifies rub success rates, and no source gives a timing rule for when a switch is allowed.

## Free defenders and safeties cut the first crosser and guard the middle

The robber or hole player exists to "eliminate inside crossing concepts":

- He drops into the hole from a two-high shell while the other safety drifts to the middle.
- He jumps when a receiver breaks inside toward him, fed there by outside-shaded corners **[B, NFL film]** ([SI](https://www.si.com/nfl/colts/film/gus-glossary-cover-one-robber)).
- His keys are the QB's eyes and the crossers **[B, snippet]** ([Football Nation USA](https://www.footballnationusa.com/post/what-is-robber-coverage-football)).
- With a five-man rush, Washington's safety plays shallower, cuts the crosser and signals the linebacker to take the hole. In "1-Plug," a linebacker sinks to the hole when the safety is matched on the tight end **[B]** ([Mark Bullock](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)).

The free-defender variants and the "1 Cross" first-down-marker depth are in the earlier review. No public source gives NFL hole depths in yards.

| Hole / robber state | Read | Action | Conf. |
|---|---|---|---|
| DROP | Snap | Hole/Robber to 8–10 yd; Lurk/Rat to 5–7 yd; 1 Cross to the first-down marker. Eyes on the QB | C (depths); B (eyes) |
| SCAN | Receiver enters ±5 yd of the ball laterally on an inside-breaking or crossing path | Mark him as the cut candidate | B (rule); C (box) |
| JUMP | Candidate marked **and** QB facing within 20° of him (or QB's front shoulder turns to him) | Drive on his inside-upfield shoulder. The vacated man defender peels to the hole | B; C (20°) |
| SPY | No jump by the QB's first hitch or tick 150 (2.5 s) | Become the QB spy and contain player | C |
| Jump call | Pre-snap shallow or motion-to-flat tag | Free safety cuts the shallow and the corner replaces deep (inversion) | B ([Bleacher Report](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)) |

Safeties in man have four jobs:

- **Man on a tight end or slot**, aligned "to the hip to help inside" **[B]** ([Bleacher Report](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)). Sim alignment 5–7 yards deep on the inside eye **[C]**.
- **Cover 1 post.** Run the post-safety table in the zone report.
- **2-Man half safety**, aligned 12–14 yards at or just outside the hash **[C]**. He can play verticals aggressively because the man defenders trail underneath **[B]** ([Scouting Academy](https://scoutingacademy.com/itp-glossary-2-man/)). He squeezes to the lone vertical when one of his two threats breaks shallow (earlier review). He may cut a crosser under 10 yards only if no vertical threatens his half **[C]**.
- **Bracket helper**, stepping up from depth post-snap to the over or inside position **[B]** ([Mark Bullock](https://markbullock.substack.com/p/washington-coverages-part-3-man-coverage)).

Pulling a safety down has a cost: a deep dig fills in behind him, and the corner loses his inside help **[B, snippet]** ([inkl/Athletic](https://inkl.com/news/nfl-mesh-concepts-how-defenses-try-to-stop-mesh-routes-disguised-by-wideouts-part-ii)). Do not copy the Cover 2 zone safety's 15–18-yard alignment into 2-Man.

## Man is a third-down and red-zone call at about a quarter of dropbacks

League man rates **[A for the trend, B for exact figures]** ([Sharp Football](https://www.sharpfootballanalysis.com/stats-nfl/nfl-coverage-schemes/); [the33rdteam](https://www.the33rdteam.com/breaking-down-nfl-man-zone-coverage-schemes/)):

| Season | Man coverage |
|---|---|
| 2020 | 30.8% |
| 2021 | 27.9% |
| 2022 | 24.3% |
| 2023 | 24.0% |

The earlier notes list 24.4% for 2022, plus 26.0% for 2024 and 22.6% for 2025, from a single Sharp source. About two-thirds of dropbacks since 2020 have faced zone. Team rates spread widely: the Browns 45.7%, Lions 33.7% and Broncos 32.8% in one snippet with an unclear season **[B]**.

Third-and-short to medium is "man-coverage territory" **[B, NFL film]** ([Football Film Room](https://www.footballfilmroom.com/p/cutting-the-crosser)). Cover 1 is the most-used third-down coverage in every PFF-charted season (earlier review). PFF excludes "quirky goal line and red zone defenses" from its man-rate rankings, so published rates *understate* red-zone man **[B]** ([PFF, snippet](https://pff.com/news/pro-ranking-nfl-defenses-by-man-coverage-percentage)). No public red-zone or by-down man percentage was found; those numbers sit behind PFF, FTN and Fantasy Points paywalls.

Engine call-sheet weights for any man family (Cover 0, Cover 1, 2-Man), calibrated so the season blend lands near 24% **[C]**:

| Situation | P(man) | Notes |
|---|---|---|
| 1st and 10, base | 0.18–0.20 | |
| 2nd and medium | 0.22 | |
| 3rd and 1–6 | 0.40 | Cover 1 dominant; Cover 0 on short yardage |
| 3rd and 7+ | 0.25 | Mostly 2-Man and 1 Double Robber |
| Red zone, inside the 10 | 0.45 | Squat or trap allowed; end line counts as help |
| Goal line | 0.55 | Cover 0 at 0.10–0.15 |
| Overall check | ~0.24 | Cover 0 ~4% of snaps (earlier review) |

## Ratings map and tuning targets

### Ratings map **[C, anchored on A outcomes]**

Every rating maps linearly onto a parameter range between the "poor" and "elite" anchors. Contests draw from the game's single PCG32 stream in defender-id order, so replays reproduce.

| Rating | Drives | Poor | Average | Elite | Anchor |
|---|---|---|---|---|---|
| Press (DB) vs Release (WR) | Delay at t = 90 ticks; whiff chance | 0 yd / 25% whiff | 0.5 yd / 12% | 1.3 yd / 4% | StatsBomb 3.14 → 2.63, Williams 1.8 [B] |
| Man coverage | Separation at target; trail tolerance | 3.3 yd | 2.6 yd | 2.0 yd | NGS elite 2.0–2.2 [A] |
| Play recognition | `t_react` to the break; read-step count | 21 ticks; 3 steps | 15; 2–3 | 9; 2 | ±0.1 s across ±2 SD [C] |
| Agility / hips | Hip-turn ticks; extra-step chance | 42; 40% | 36; 20% | 30; 5% | 150–180°/s [B] |
| Speed | Forward top speed; pedal = 0.6 × | 9.5 yd/s | 9.9 | 10.3 | DBs top 10.3 yd/s ([SimpliFaster](https://simplifaster.com/?p=44198)) [B] |
| Ball skills | Plays on the ball per target | 8% | 12–15% | 25% | Surtain 26.5% [A] |
| Route running (WR) | Plant cost; re-acceleration | +0.5 yd to the defender | 0 | −0.5 to −1.0 yd | [C] |

### Tuning targets for `tools/tune`

| Metric | Target | Conf. | Source |
|---|---|---|---|
| Press rate, outside CB | 30–50% (press-heavy team ~52%) | A | [Zebra NGS](https://www.silicon.co.uk/press-release/data-experts-share-super-bowl-lix-predictions-through-lens-of-next-gen-stats); [NFL.com](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far) |
| Receiver depth at 1.5 s, pressed vs not | 2.63 vs 3.14 yd | B | [StatsBomb](https://blogarchive.statsbomb.com/articles/football/investigating-the-effectiveness-of-press-coverage/) |
| Open rate, press vs off | 33% vs 62% | A | [PFF](https://pff.com/news/nfl-pff-route-concept-and-separation-study-which-receivers-and-routes-are-creating-the-most-separation-for-nfl-offenses) |
| EPA vs press rate | Flat (no tuned advantage) | B | StatsBomb |
| Mean cushion at snap | ~6.1 yd WR, ~5.8 yd TE; slot > 6.5, outside < 5.7 | A/B | [JetsXFactor](https://jetsxfactor.com/2022/06/26/ny-jets-receiver-separation-metrics/); [Fantasy Index](https://fantasyindex.com/2026/02/19/factoid/receivers-with-room-to-operate) |
| Separation at target | Go 1.8, corner 2.3, post 2.4 yd | A | [NFL.com NGS](https://www.nfl.com/news/next-gen-stats-intro-to-new-route-recognition-model) |
| Open rate vs man by route | Slant 64%, hitch 47%, corner 44%, seam 42% | A | PFF |
| Completion %, open vs tight window | 78% vs 25% | A | PFF |
| CB target rate | League 15.1%; elite 10–12% | A | [NFL.com](https://www.nfl.com/news/ranking-the-top-10-shutdown-cornerbacks-of-the-2025-nfl-season-so-far) |
| Tight-window (< 1 yd) rate in man, elite CB | 40–52% | A | NFL.com |
| Open receivers allowed per target, elite CB | 6–19% | A | NFL.com |
| Yards per coverage snap, elite CB | 0.4–0.5 | A | NFL.com |
| Man share of dropbacks | 22–26% | A/B | Sharp |
| Corner targeted, man vs zone | 18.4% vs 10.8% of snaps | A | PFF |

## Conclusion

The research favors one design: make man coverage **defensive geometry driven by the help set**, not per-coverage scripts. Shade, depth, whether trail is legal, the "stay on top" constraint and the rub path all fall out of which help each defender has. Cover 0, Cover 1 and 2-Man then differ only in data, just as zone calls do in the earlier specs. The structural weaknesses then appear on their own:

- Cover 1 concedes slants and Hi-Lo crossers to the inside, where its hole player lives.
- Cover 0 turns every whiff into a touchdown chance.
- 2-Man gives up the deep middle and QB draws.

The press finding is a useful warning for tuning. Press measurably compresses routes and wins tight windows, but its EPA effect is flat because it gets targeted more and loses big when beaten. A sim that makes press strictly better is wrong, even if every separation number looks right.

The biggest open problem is that every tick-level mechanic is derived, not measured: pedal speed, hip-turn time, break reaction and whiff cost. The only real anchors are outcomes:

- receiver depth at 1.5 s;
- separation at the target by route;
- open rates against press and against man;
- elite-corner target and tight-window rates.

The practical consequence for M4 is to tune those four or five outcome distributions together, and to treat each [C] tick value as a free parameter they constrain. Two things are worth revisiting if paywalled data becomes available: NGS separation split by man vs zone, and red-zone and by-down man rates.
