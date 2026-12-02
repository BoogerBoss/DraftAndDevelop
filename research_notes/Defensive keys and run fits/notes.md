# Defensive keys and run fits (backlog #135, widened)

Research notes, 2026-12-02. They cover what each defender reads after the snap, and which run-fit role he plays. They build on:
- `E:/football/reports/NFL zone defender rules.md`: zone read-action tables, the `runPassReadTicks` high-hat/low-hat convention, and the "run force belongs to whoever owns the flat" table (Cover 3 Sky/Buzz/Cloud, Cover 2 squat corner, Chancellor's A-gap fit vs play-action). None of that is repeated here.
- `E:/football/reports/NFL man coverage technique.md`: press/off-man and free-defender rules.
- `research_notes/Pre snap triggers and motion/defence_identifiers.md`: pre-snap tells (stances, splits, depth). This file starts at the snap.

**Grades** (same scale as the reports): **A** = measured or tracking data; **B** = one or more coaching or film sources; **C** = inference or engine default, flagged for tuning. *Older* marks pre-2010 material.

**Sourcing caveat.** Most key teaching is published by college and high-school clinicians (AFCA, USA Football/Kuchar, Glazier, coaching Substacks). The NFL-specific material is Bowen's NFL 101 series (2014) and team film notes. X&O Labs, MatchQuarters and MGoBlog pages were paywalled or blocked (403), so their content is only cited from search snippets. No public source measures how often a given key is "true". All key-reliability numbers below are **C** estimates.

---

## 0. The model in one paragraph

Every defender has one **primary key**: a player, or a small group, that he watches for the first ~0.3–0.6 s. He classifies what he sees into a small set of **pictures**, then executes a role action: his gap, or force, spill, alley, cutback, or a pass drop. After he commits he moves his eyes to the ball. The **closer the key is to the ball**, the faster and more truthful it is, but the more it can be faked. A lineman's block is hard to fake without changing the play. A back's path or a QB's mesh is easy to fake. The **farther the defender is from the ball**, the longer his read window, and the later and more reliable his fit. This trade-off is the main lever for the sim.

---

## 1. Defensive line

### 1.1 Keys by technique
| Technique type | Key | Why | Grade |
|---|---|---|---|
| One-gap shade (1, 3, 5, 7) | Near shoulder / knee of the man he's shaded on (some staffs: inside knee, or hand + near foot) | First body part to move; tells block direction | B ([DLine Examples](https://dlineexamples.substack.com/p/1-and-2-gap-key-fundamentals); [AFCA, Brace 2023](https://www.afca.com/the-fundamentals-of-defensive-line/) "inside knee") |
| Two-gap head-up (0, 2, 4, two-gap 5 in 3-4) | Blocker's helmet ("screws"/"V of the neck"), lock out, find ball, shed to ball side | Head goes where the play goes; head-up gives a clean view | B (same; [Viqtory two-gap](https://www.viqtorysports.com/how-to-coach-the-two-gap-technique/): knock-back 1–2 yds, lock out, find the RB) |
| "Attack"/penetrate (pass downs, attack fronts, wide-9) | **Ball** movement (get-off on the snap), react on the run | Fastest get-off; reads on the way | B ([AFCA, Brace](https://www.afca.com/the-fundamentals-of-defensive-line/): "attack-read" stance on run downs, "attack" stance on pass downs) |
| Double-team key | "V of the neck" of the man you're aligned on, not the adjacent lineman; feel pressure, drop the pressure leg | Avoids looking for the double and getting moved | B ([Kuchar, USA Football 2015](https://blogs.usafootball.com/blog/678/defensive-line-techniques-for-defeating-doubleteam-blocks)) |

Two-gap vs one-gap trade-off **[B/C]**. Two-gappers give ground slowly and keep the guards off the linebackers, which is the classic 3-4 job ([Bowen 4-3 primer, 2014](https://bleacherreport.com/articles/1999358-nfl-101-the-basics-of-the-4-3-defensive-front) contrasts 4-3 "one-gap"). They need size and strength and produce little pass rush. One-gappers get upfield faster, but they leave cutback seams if they over-run. In practice 5-techs in 3-4 fronts are asked to do both, by call ([search summary](https://dlineexamples.substack.com/p/1-and-2-gap-key-fundamentals)).

### 1.2 Picture → reaction table (one-gap lineman)
| Picture (key's first move) | Reaction | Grade |
|---|---|---|
| Base (straight at me) | Hands to the chest, win extension, hold the gap, peek for the ball, shed to the ball | B |
| Reach (lateral step to my outside) | Push with the outside hand, pull with the inside hand ("push-pull"), flatten the blocker, never get hooked | B ([Kuchar](https://blogs.usafootball.com/blog/583/defensive-line-techniques-for-defeating-one-on-one-blocks)) |
| Down block (key blocks inside, away from me) | Squeeze down his hip to close the space; **look inside for the trap/kick-out** and wrong-arm or box it by call | B ([Kuchar](https://blogs.usafootball.com/blog/678/defensive-line-techniques-for-defeating-doubleteam-blocks); [Breakdown Sports, trap](https://breakdownsports.blogspot.com/2014/10/lets-speak-technique-defending-trap-kick-block-squeeze-wrong-arm-defensive-line-end-tackle.html)) |
| Double (drive/vertical: power, counter) | Hold the point; drop the pressure leg, split or anchor; don't get driven to the LB | B |
| Combo (horizontal: zone/scoop) | Play it like a reach; "get skinny", keep gap integrity so neither blocker climbs cleanly | B |
| Away / pull (key steps away or pulls) | Flatten down the line, chase on the backside; check boot/reverse/counter before over-pursuing | B ([DLine Examples](https://dlineexamples.substack.com/p/1-and-2-gap-key-fundamentals) "scan down the line for counter, boot, reverse") |
| Pass set (high hat, kick-step) | Rush in your **lane** with a planned move | B |
| Pass set, then the OL **lets you go** / retraces | **Screen or draw**: retrace and chase the OL you were over; eyes on his path, not the QB/RB | B ([AFCA, Brace](https://www.afca.com/the-fundamentals-of-defensive-line/)) |
| Zone read, unblocked (left alone) | Squeeze/shuffle down the line, read the mesh; take dive or QB by call (see §3.6) | B |

### 1.3 Edge player vs gap schemes: spill, box, dent
When the end is "left alone" on a down block and a kick-out or pull comes at him:
- **Spill (wrong-arm)**: attack the **inside** half of the kicker with the outside arm and stay square, closing the inside hole so the ball bounces wide to the force and alley players. The end must keep his feet running, because a stalemate opens a lane. **[B]** ([Viqtory spill/box/dent](https://www.viqtorysports.com/how-to-play-pulling-guards-spill-box-dent/); [Svec, power fits](https://jonsvec.substack.com/p/power-run-fits))
- **Box (squeeze/keep outside arm free)**: take on the **outside** half and keep the ball inside to the LBs. Use it when LB and safety speed is not good enough to spill. **[B]** ([Svec, box vs spill](https://jonsvec.substack.com/p/box-vs-spill))
- **Dent**: big ends take the puller like a base block and shed to either side. **[B]**
The choice is a **defensive call / scheme flag**, not a read. It decides who the force player and the next fitter are (§3).

### 1.4 Rush lanes and contain
- Four to five lanes: outside each tackle, each guard, and the center's midline. Alignment sets each rusher's lane (a 3-tech's lane runs through the B gap). Leaving the lane opens an escape route and a throwing window **[B]** ([Football Nation USA, contain rush](https://www.footballnationusa.com/post/what-is-contain-rush-football)). Edge rushers keep the QB inside ("contain"). Interior rushers push the front of the pocket. The backside DE attacks the QB's back shoulder. The backside DT "keeps a rush lane that pushes the front of the QB" **[B]** ([AFCA, Brace](https://www.afca.com/the-fundamentals-of-defensive-line/)).
- A stunt is a **planned** lane exchange. An unplanned swap, such as a DT drifting outside after a bull, is a lane break **[B]** ([Stunt Busters](https://msurma51.github.io/stunt-busters)).
- Contain is traded off against speed to the QB. Against mobile QBs, defenses call "contain rush" or "mush" and the edges stop rushing upfield past the QB's depth **[B/C]**.
- A **spy** is a second-level player (LB/S) who mirrors the QB rather than rushing **[B]** (same).
- Drill reaction from Brace: when the QB pulls the ball down, the front-side DT/DE stop and jump vertical for a pursuit angle **[B]**.

---

## 2. Linebackers

### 2.1 The three keying systems
| System | What he watches | Strength | Weakness | Grade |
|---|---|---|---|---|
| **Guard key** | Guard (usually the one he's aligned on or nearest) | Linemen can't fake run/pass or pull; a high hat means pass, a pull shows a gap scheme instantly | Slower to see the **direction** on zone; blind to the back's cut; RPO OL "run-block" while the QB throws | B ([Coaches Insider, Henrick 2015](https://coachesinsider.com/football/meshing-the-3-3-and-the-4-2-defenses-article/); B/R 2008 *older*: "eyes on the guards about 98% of the time") |
| **Backfield / flow key** | Near back or both backs (flow: tight, full, fast, split) | Fast, gives direction, simple for young players | Fooled by counter steps, fakes, jet/QB mesh, misdirection | B ([USA Football flow reads](https://blogs.usafootball.com/blog/5988/teaching-running-back-flow-reads-to-inside-linebackers); [Viqtory](https://www.viqtorysports.com/how-to-coach-triangle-reads-for-linebackers/): back-only readers are "susceptible to counter runs and quarterback fakes") |
| **Triangle** | Guard(s) + center (or G-T for a B-gap backer) → then the near back | OL picture first (pull/zone/pass), back second for direction/cutback and PA | Needs eye discipline; slower to learn; can still be late on fast flow | B ([Svec, triangle](https://jonsvec.substack.com/p/intro-to-lb-triangle-reads); [Viqtory](https://www.viqtorysports.com/how-to-coach-triangle-reads-for-linebackers/)) |

Triangle by alignment **[B]**: an A-gap or head-up-guard backer reads G–C–near back. A B-gap backer reads C–G–T, then the back ([Svec](https://jonsvec.substack.com/p/intro-to-lb-triangle-reads)). Many staffs teach "read the play-side guard for direction, then pick up the near back's path" ([USA Football](https://blogs.usafootball.com/blog/5988/teaching-running-back-flow-reads-to-inside-linebackers)). A Ferris State clinic keys the Mike on "the running back through the guard" ([Glazier, Caserta](https://www.glazierclinics.com/football-coach-resources/ferris-states-linebacker-secrets-championship-run-fits-made-simple)).

### 2.2 Key by front and by covered/uncovered guard **[B/C]**
- **3-4 / odd fronts (two-gap DL)**: the guards are usually **uncovered** (no DL on them), so the ILBs key the guards directly. The uncovered guard climbs straight to the backer, and the rule is to come downhill and get pads under him ([B/R 2008, *older*](https://bleacherreport.com/articles/80044-inside-linebacker-xs-and-os-how-they-see-the-game)). The guard read is clean because he has nothing in front of him.
- **4-3 Over/Under (one-gap DL)**: the shaded guard is **covered** by a 1 or 3 technique, so his move (down, reach, combo) is mostly about the DL. The stacked or bubble backer reads the **uncovered** lineman (often the center or the other guard) plus the back, i.e. a triangle. Mike is A/B and the Will is backside B/A plus cutback ([Bowen 4-3 primer](https://bleacherreport.com/articles/1999358-nfl-101-the-basics-of-the-4-3-defensive-front)).
- **Rule of thumb for the sim [C]**: key = the nearest **uncovered** OL, then the near back. A covered key gives a later or noisier read.

### 2.3 Guard picture → linebacker action
| Guard does | Means | LB action | Grade |
|---|---|---|---|
| Low hat, fires at me | Run, inside zone/iso/duo | Downhill, fill own gap, take on with the correct shoulder (spill or box by call) | B |
| Low hat, lateral (reach/scoop) | Outside zone/stretch | Shuffle/scrape over the top, stay inside-out on the ball; backside backer checks cutback | B |
| Down block on the DL | Gap scheme (power/counter), trap | Fill the vacated spot fast; look for the puller or FB at the LOS | B ([B/R 2008](https://bleacherreport.com/articles/80044-inside-linebacker-xs-and-os-how-they-see-the-game)) |
| Combo with C/T, then climbs | Zone double | Hit the guard before he climbs; don't let him get square | B |
| **Pulls** | Power/counter/trap/GT | "Pull = go": play-side backer beats the puller to the spot (spill or box by call); backside backer follows the puller over the top, checks cutback | B ([Svec, power fits](https://jonsvec.substack.com/p/power-run-fits): Mike sees the pull, then reads the front-side tackle; Will flows and checks cutback) |
| **High hat** (pass set) | Pass, draw or screen | Check draw (back's path, guard sets then invites), then drop to the pass landmark | B ([Henrick, Coaches Insider 2015](https://coachesinsider.com/football/meshing-the-3-3-and-the-4-2-defenses-article/)) |
| High hat, then releases downfield | Screen | Retrace toward the screen side, find the back/receiver | C |

### 2.4 Flow types (backfield key)
From [USA Football flow reads](https://blogs.usafootball.com/blog/5988/teaching-running-back-flow-reads-to-inside-linebackers) **[B]**:
- **Tight flow** (dive/trap/iso, no lateral step): step up, attack the lead block at the LOS.
- **Full flow** (inside zone, power, sprint draw; downhill with a lateral step): shuffle, press the next open window, stay square ("if the back is in the box, so are you").
- **Fast flow** (toss, jet, stretch, speed option): open the hips and get out of the box; dip-rip and run past cut-off blocks. The backside safety owns cutback.
- **Split flow** (counter, split zone, misdirection): the backside backer checks for a pulling guard. If there is no pull, he rock-steps and presses the next gap.

### 2.5 Play-action and RPO: measured bite **[A]**
- NFL tracking work by Eager & Seth (SumerSports, *J. Quant. Anal. Sports*, 2022/23) defines **Bite Distance Under Expected** and **Ground Covered Over Expected**. They find that LBs who flow fastest to the run are the ones who bite most on play-action: a real trade-off, "heavily correlated" ([SumerSports](https://sumersports.com/the-zone/sumersports-eager-and-seth-publish-paper-on-linebacker-analysis/)). No coefficient was available publicly.
- Ferraiola, from 2021 NFL weeks 1–8 tracking (Big Data Bowl) + PFF concepts: off-ball LB **vertical bite ≈ 1.07 yds** on outside-zone PA (3rd highest concept) and **lateral bite ≈ 2.29 yds** (highest), measured snap → PA event + 0.5 s. Bite over expected showed **little relationship to EPA/play** ([Ferraiola](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)).
- An earlier NGS-based finding (FiveThirtyEight, 2019): LBs bite about as much on the 11th play-action of a game as the 1st. In other words, PA works regardless of run frequency **[A, secondary; original page now redirects]**.
- Teaching: after biting, "pull the chute", i.e. gain depth fast and get to the coverage landmark ([Svec, defending PA](https://lbchalktalk.substack.com/p/defending-play-action)) **[B]**. The guard's high hat is the anti-PA cue. Chancellor's NFL rep (zone report) shows a defender honouring the fake, then switching on high hats and the TE release **[B]**.

### 2.6 RPO: the conflict defender
- An apex/overhang player with a **primary box gap + a pass window** is the **conflict defender**. One with no box gap is a **bonus defender** who can take the throw first ([Coaches Insider, man vs RPO](https://coachesinsider.com/football/defending-rpos-with-man-coverage)) **[B]**. His mantra is "slow to go and fast once they know". He sits about 5 yds deep, splitting the EMOL and #2 **[B]**.
- Common fixes **[B]**: (a) the box player fits the run first, the apex holds the window, and the safety fits late or rotates down; (b) play man, so there is no conflict defender; (c) give the apex player a pass-first key (#2) and let a safety replace his run fit.
- For the sim **[C]**: RPOs read **one** defender. If his run/pass decision is driven by the OL (guard key), he will fit the run while the ball is thrown behind him. If he keys #2, he is right on the pass but late on the run.

---

## 3. Run-fit roles

### 3.1 Role definitions (generic)
| Role | Who (typical) | Job | Primary key | Grade |
|---|---|---|---|---|
| **Force / contain** | Widest underneath defender outside the box on the run side: flat player | Attack the ball carrier's outside shoulder; turn the ball back inside or make it go very wide/deep. On run away: hold (RPO/boot/reverse), then fold to the first open gap | EMOL (TE/tackle) block + #1/#2's block (crack?) + back's path | B ([AFCA, 2nd-level fits](https://www.afca.com/simplifying-your-2nd-level-run-fits/)) |
| **Spill** player | Edge DL vs kick/pull (wrong-arm); or inside LB "spill" fitting inside-out | Close the inside, bounce the ball wide to force/alley | Kicker's inside half; for an LB, ball carrier's near hip inside-out | B |
| **Box / squeeze** player | Edge that keeps the outside arm free | Keep the ball inside to the LBs | Kicker's outside half | B |
| **Stack** | Overhang/apex between the force player and the spill/vice player | Downhill run → play like force; wide flow → get into a spill relationship | Run direction + type | B (AFCA) |
| **Vice** (2 ILBs) | Inside LBs in 30s alignment | Run to: take the ball square, outside arm sends it back to the partner; run away: spill | Run inside the box + partner | B (AFCA) |
| **Alley** | Defender filling between the force player and the box: half safety (Cover 2), quarters safety, rolled safety | Fill inside the force and outside the last box defender; tackle what bounces | #2 (or EMOL) block; QB's eyes | B ([Bowen Cover 2](https://bleacherreport.com/articles/2039934-nfl-101-introducing-the-basics-of-cover-2): safeties fill "between cornerback and edge of formation") |
| **Cutback / backside** | Backside LB (Will) and the backside safety or deep player | Shuffle with square shoulders to the ball, inside-out; never over-run | Ball carrier + backside guard (pull?) | B ([Bowen 4-3](https://bleacherreport.com/articles/1999358-nfl-101-the-basics-of-the-4-3-defensive-front); USA Football flow reads) |
| **Dive / QB / pitch** (option) | Assigned by the option call | Own one option threat | Mesh, QB's shoulders, pitch relationship | B (§3.6) |

Force variants: a **cloud** force (corner as force in two-high, a hard, close force) or a **sky** force (safety as force, slower but deeper). Some staffs use "contain" for an edge player who must not be outflanked even if he gives up the inside **[B]**.

### 3.2 Who gets which role, by coverage
Assignments below come from the AFCA second-level article, Bowen's NFL 101 series and quarters clinics; zone-report table rows are not duplicated.

| Coverage | Force (run side) | Alley / second fitter | Cutback / backside | Notes | Grade |
|---|---|---|---|---|---|
| Cover 2 / Tampa 2 | **Corner** (hard/cloud; does **not** fold on run away) | Half safety in the alley | Backside half safety + Will | Corners must read #1 for crack; late force on outside run vs squat corner | B ([AFCA](https://www.afca.com/simplifying-your-2nd-level-run-fits/); Bowen Cover 2) |
| Cover 3 Sky (strong rotation) | Rotated **strong safety** (force/fold) | Sam as stack, Mike spill | Will force/fold weak; backside safety from the middle third | Corner is deep third: no run fit until the pass is ruled out | B (AFCA) |
| Cover 3 Buzz | Outside LB / overhang (curl-flat) | Buzz safety as an inside (often A-gap) fitter | Post safety late | Chancellor rep: buzz safety fits inside vs PA | B (zone report) |
| Cover 3 Cloud / closed-side corner | **Corner** (on the TE side) | Safety | — | Bowen: corner is primary support on the TE side | B ([Bowen Cover 3](https://bleacherreport.com/articles/2047445-nfl-101-introducing-the-basics-of-cover-3)) |
| Quarters (Cover 4) | Overhang/apex OLB or the DE (box/spill call); the **safety becomes force or alley by key** | Run-side safety in the alley or D gap when #2 blocks | Backside safety: shuffle to LB depth, inside-out, cutback/boot | 9-man fit possible; corners are **not** in the fit until #1 blocks (crack) | B ([B/R Cover 4](https://bleacherreport.com/articles/2094989-nfl-101-introducing-the-basics-of-cover-4); [Youth Football Online quarters](https://youthfootballonline.com/quarters-coverage-in-football-alignment-and-assignments/)) |
| Cover 6 (quarter-quarter-half) | Quarters side: as quarters; half side: corner (cloud) | Safeties | — | Mixes the two | C |
| Cover 1 (man-free) | Usually the **rolled-down safety** (robber/strong) or the man on the TE when he blocks ("man-to-run": the defender on a blocking TE becomes an extra fitter) | Free safety alley, late | Backside LB | B/C ([Bowen Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1); SS reads #2 for run/pass) |
| Cover 0 / pressure | Blitzer on the edge (contain) | None deep: every gap filled by a body | None | Any missed tackle = touchdown | C |
| Weak rotation (Cover 7 variants) | Boundary safety rotates down as **weak-side force** | — | — | Strong-side DE "surfs/sifts" when the tackle blocks away to push the ball into the rotation | B ([Cason, USA Football 2019](https://blogs.usafootball.com/blog/7422/college-coach-details-quarters-coverage-part-2)) |

General rule (already in the zone report): **force = whoever owns the flat on that side**. Added here: in two-high, the alley player is the **safety**, and his fit time scales with depth. In one-high, the alley player is usually the **robber/buzz/second LB**, and the post safety is the last line, never the first fitter.

### 3.3 Keys for force and alley players
- **Force player** reads the EMOL (TE or tackle) and #1/#2's first move **[B]**:
  - TE/tackle **base or reach** on me → set the edge with the outside arm free, squeeze.
  - TE **releases** → pass (or boot): play the flat/curl-flat.
  - TE **blocks down** → ball is coming outside; squeeze and look for the kicker or puller (spill or box per call).
  - Receiver **cracks** inside on me → keep attacking; the corner **crack-replaces** (§4.2).
- **Quarters safety** keys **#2** (the TE, or a slot). #2 blocks or shows a low hat → run, fill alley/D gap. #2 releases vertical → carry him. #2 releases out/under → help on #1 **[B]** ([Youth Football Online](https://youthfootballonline.com/quarters-coverage-in-football-alignment-and-assignments/); [2-Read run fits, 2011 blog — older](https://sportnewslatest1.blogspot.com/2011/05/2-readblue-coverage-run-fits.html)). With **no #2** (the boundary in 2x1, or a tight/slot-less set), many teams key the **EMOL or the near guard / the backfield (triangle)** instead. That is "the guard in some quarters schemes" **[B/C]** (MatchQuarters "belly-key" technique, paywalled; [snippet](https://www.matchquarters.com/p/belly-key-fall-back-technique-clinic-spacing)).
- **Cover 2 half safety** reads #1/#2 release. If #1 blocks, his eyes go inside and he fills the alley **[B]** (zone report).
- **Cover 3 rotated safety (sky)** keys #2/TE, then the ball **[B]**.

### 3.4 Run away from the fit: fold, hold, cutback
- A force player on **run away** buzzes his feet to hold against RPO, boot or reverse, then folds to the first open gap **[B]** ([AFCA](https://www.afca.com/simplifying-your-2nd-level-run-fits/)).
- The backside safety in quarters shuffles to about LB depth, square, and takes the cutback or boot **[B]**.
- The backside DE squeezes and chases, but must check boot, reverse and counter before he flattens **[B]**.

### 3.5 Box vs spill changes the whole chain **[B]**
- **Spill**: the edge wrong-arms → the ball bounces → **force** (corner/safety/overhang) must keep leverage outside → the **alley** fitter and the scraping LB tackle. This needs fast LBs and safeties.
- **Box**: the edge keeps outside leverage → the ball stays inside → the **LBs fill** inside-out, and the force player is an extra or second fitter.
- MGoBlog (Michigan) also describes a hybrid: the force player dives inside the kick-out while another defender pops outside ("quick check to force the ballcarrier to bounce") (search snippet; page blocked).

### 3.6 Option and RPO: dive, QB, pitch
- First question: **who has the dive, who has the QB, who has the pitch** **[B]** ([X&O Labs triple option, snippet](https://www.xandolabs.com/?p=12311)). A common triple answer: the DE takes the dive, the ILB scrapes to the QB, the OLB/overhang takes the pitch, and the corner widens with the pitch in triple **[B]** ([Bowen read option, 2014](https://bleacherreport.com/articles/2079353-nfl-101-introducing-the-read-option)).
- **Scrape exchange**: the unblocked end crashes the dive, and the LB scrapes over the top for the QB. **Counters**: the OT climbs to the scraper, or an arc or insert block takes the scraper; the end crashing too early leaves no B-gap player **[B]** ([Bowen](https://bleacherreport.com/articles/2079353-nfl-101-introducing-the-read-option); [X&O Labs gap exchange, snippet](https://xando.secureorderingonline.com/share/coaching-the-gap-exchange-vs-the-zone-read)).
- **Gap exchange ("eat")**: the end squeezes the tackle to keep the LB clean. If the tackle blocks the end, the LB becomes the plus-one and fits his gap rather than scraping **[B]**.
- **Slow-play / "shuffle"**: the end shuffles to stay between dive and QB. The cost is yards on the dive **[B]**.
- The unblocked edge **keys the mesh**, not the QB's eyes. Offensive coaches read his shoulders: **square = keep, turned in = give** **[B/C]**.

---

## 4. Defensive backs

### 4.1 Corners
| Coverage / role | Primary key | Run/pass trigger | Grade |
|---|---|---|---|
| Man (press/off) | Receiver (hips, then hands) | None: run support only after the receiver blocks | B (man report) |
| Off zone (Cover 3 / quarters MOD) | **#1 through the QB** (quick-game) at the snap, then #1's stem | #1 blocks → run; but in deep-third/MOD he stays **pass first** (PA protection), then fills late | B (zone report) |
| Cover 2 / cloud | **#1 release and the EMOL/back** (triangle of #1, TE, back) | #1 blocks or the back's flow comes outside → force, squeeze from outside in | B |
| Crack-replace | #1 shortening his split / turning his shoulders inside = crack | Trigger on run confirmation (pull, fast flow, toss); attack outside-in under control at ~45°; become the new force | B ([Football Nation USA](https://www.footballnationusa.com/post/what-is-crack-replace-how-corners-restore-the-edge); [Bowen power, 2014](https://bleacherreport.com/articles/2064621-nfl-101-introducing-the-power-running-game) "crack replace … 45-degree angle") |

"**Eyes to the QB in zone**" is in the zone report (spot-drop players). For corners specifically, the quick-game read is QB plus #1 for the first 3 steps, then **eyes back to #1** ("watch the QB thru 3 steps") **[C, snippet]** (zone report).

### 4.2 Crack-replace failure modes **[B]**
- Square to the receiver too long → the offense gets the edge.
- Overrunning upfield → the back cuts under him.
- A late exchange → nobody has force.
- Offensive counters: a **flat release** (looks like crack, then goes out), QB boot, or RPO.
NFL coaching quotes (Chargers) tie bad crack-replace to long runs (per [Football Nation USA](https://www.footballnationusa.com/post/what-is-crack-replace-how-corners-restore-the-edge)).

### 4.3 Safeties
| Role | Key | Notes | Grade |
|---|---|---|---|
| Quarters safety (2-read, run-side) | #2 (TE or slot) | Flat-foot read, no backpedal; #2 block = run fit; #2 vertical = carry | B (B/R Cover 4) |
| Quarters safety, no #2 / boundary | EMOL, or the near guard / triangle | "Belly-key"; boundary safety fits off #3 into the weak-side fit (Lehigh "solo") | B/C ([X&O Labs Lehigh, snippet](https://www.xandolabs.com/?p=155881)) |
| Cover 2 half safety | #1's release (pass), then #2 / the EMOL for run | Alley fill; late because of 15–18 yd depth | B (zone report) |
| Cover 1/3 post (FS) | QB's eyes / backfield, middle of the field | Never the first fitter; leverage from the inside out, last line | B |
| Rotated / robber / buzz | TE/#2 or the triangle (OL + back) | Fits fast; most exposed to PA | B (Chancellor rep) |
| Man-to-run (Cover 1 SS on the TE) | TE: block = run, release = man | Quick run/pass decision, read by the receiver not the OL | B ([Bowen Cover 1](https://bleacherreport.com/articles/2032934-nfl-101-introducing-the-basics-of-cover-1)) |

**Timing [C]**: the zone report's convention (+0.15 s per extra yard of safety depth) is kept. Add a key-type delay: a safety keying **#2's block** decides about as fast as a guard key (~0.3 s), but if #2 **arc-releases or flat-releases** (RPO/PA) the decision slips about 0.2–0.4 s **[C]**.

---

## 5. Pass rush keys (reading the QB set)
- Rushers key the **ball** for get-off on passing downs and their **man's set** after. A kick-step or set means pass. Low hats mean run: play the run on the way **[B]**.
- **Draw tells**: the OL set soft and invite the rusher upfield, the guard "pass sets" then drives, and the back delays at the QB's side. The answer is to retrace to the man you were over and squeeze the draw **[B]** (AFCA, Brace).
- **Screen tells**: the OL let you go easily, release flat or downfield, and the QB drifts deep or keeps his eyes away. The answer is retrace and chase **[B]**.
- **Contain**: edges must keep the QB inside, i.e. no rush **past the QB's depth** without inside help. The edge player's key on a bootleg is the QB leaving with no ball given **[B]**.
- **Spy** (LB, S or a dropped DL) mirrors the QB at about 5–8 yds depth. He triggers on the QB crossing the LOS or breaking contain **[B/C]**.

---

## 6. What fools each key (reliability)

| Key | Fooled by | Mechanism | Grade |
|---|---|---|---|
| Guard (LB) | **RPOs** (OL run-block, QB throws behind the LB); **draw** (high hat, then run); **zone vs gap disguise** (guard down-blocks on both); **false pulls / "influence" pulls** (guard pulls the wrong way, e.g. counter-bash); **pin-pull** | The guard's block is real, but its meaning changes | B/C |
| Near back / flow (LB) | Counter step, split zone, jet/QB mesh fakes, play-action, toss-crack, reverse | Back's first step is cheap to fake | B (Viqtory; Bowen power 2014 "force second-level flow") |
| Triangle | Slower than either alone; RPO glance; PA with an OL "run" look | — | B/C |
| DL man key | Influence/trap blocks (the OL "lets you go" to set up a trap); screens (invite rush); draws; zone read (unblocked, left alone on purpose) | Being unblocked is itself a false key | B ([DLine Examples](https://dlineexamples.substack.com/p/1-and-2-gap-key-fundamentals); Breakdown Sports trap) |
| Force player on TE/EMOL | TE arc/release past the force (arc block on the alley), TE "slice" across the formation, boot after a down block | — | B/C |
| Quarters safety on #2 | **Play-action with #2 blocking, then releasing** (sells run for a beat); **#2 blocks and #1 runs the post/dig behind** (classic quarters-beater); RPO glance or bubble | The safety is the most PA-exposed defender in two-high | B (B/R Cover 4: "play action baits the safeties, leaving the corners exposed") |
| Corner on #1 (crack) | Fake crack then wheel/go (crack-and-go); flat release | — | B |
| Edge on the mesh (option) | QB holding the mesh; arc block; pass option to the flat | — | B |
| Contain rusher | Bootleg after strong flow; QB draw after a deep set | — | B |

### 6.1 How often are keys "true"? (estimates) **[C]**
No public source measures it. B/R (2008, *older*) claims ILBs watch the guards "98% of the time". That is how much they watch, not how accurate the key is. Engine starting values follow, to be tuned against the outcome targets below:
- OL **run/pass** (high vs low hat): ~90% true on plain runs and dropbacks. Draws, PA and RPO make up the false cases. In the NFL, play-action is roughly a quarter of dropbacks (see the pass timing report), so the effective truth rate vs PA-heavy teams is lower.
- OL **direction / scheme** (pull = gap scheme to the pull side): ~80–85%. False pulls, counter-bash and influence plays make up the rest.
- **Back's first step** for direction: ~70–75%. Counter, split zone and misdirection are common in modern run games.
- **#2's block** for run/pass: ~80%, lower vs RPO and PA-heavy offenses.
- The **ball** (snap) for get-off: 100% for timing, 0% for play type.

### 6.2 Measured anchors (A)
- LB vertical bite ~1 yd, lateral ~2.3 yd on outside-zone PA within 0.5 s (NFL 2021) ([Ferraiola](https://josephferraiola.substack.com/p/lateral-bite-distance-the-second)).
- Faster run-flow LBs bite more on PA (Eager & Seth) ([SumerSports](https://sumersports.com/the-zone/sumersports-eager-and-seth-publish-paper-on-linebacker-analysis/)).
- Bite does not habituate within a game (FiveThirtyEight 2019, NGS; page offline, cited via search).
- PA gains over a straight dropback only on throws of 8+ air yards (same).

---

## 7. Sim recommendations (generic names)

### 7.1 Data model **[C]**
Each defender per play gets:
- `primaryKey`: one of `ball`, `manOver`, `nearUncoveredOL`, `guardPair`, `triangle(OLset, back)`, `nearBack`, `EMOL`, `rec2`, `rec1`, `QB`, `mesh`.
- `role`: `gap(X)`, `force`, `spill`, `box`, `stack`, `vice`, `alley`, `cutback`, `dive`, `qb`, `pitch`, `contain`, `spy`, `passDrop`, set by front + coverage + call (spill vs box flag).
- `readTicks`: base by key type (ball 0; manOver ~10; OL key ~18; triangle ~24; back ~12; #2 ~18; QB ~20), + depth penalty, − awareness rating.
- `falseKeyProb(key, playType)`: probability that the key shows the wrong picture on this concept (table above). An **eye-discipline / play-recognition** rating sets whether the defender **bites** on a false picture and how far: about 1 yd vertical / 2 yd lateral baseline, scaling to 3+ yds for poor ratings. A **recovery** ("pull the chute") check follows.

### 7.2 Concepts carry their false-key tags
Each offensive run, PA or RPO concept lists which keys it shows falsely. For example: counter = back false + guard pull true (wrong direction for back-keyers); counter-bash = guard pull false; split zone = back false + guard true; boot = OL/back false for the backside force; RPO = OL false for the conflict player; screen/draw = OL pass set false. This lets defensive key choice (guard vs back vs triangle) matter by opponent.

### 7.3 Five most important rules for the sim
1. **Every defender reads one key, classifies it into a picture within a key-specific read window, then executes a role. Keys closer to the ball are faster but easier to fake.** Guard/OL keys are honest on run vs pass and on pulls. Backfield keys give direction faster but bite on counters and fakes. Deep keys (#2, QB) are slow but reliable. Model the read window plus a false-key chance per concept, not perfect knowledge.
2. **Every run-side fit must have a force player, a spill/box edge decision, an alley fitter and a cutback player, assigned by front + coverage**, not by position. Force = the flat owner (Cover 2 corner, Cover 3 rotated safety or overhang, quarters overhang). Alley = the safety in two-high, the robber or second LB in one-high. Cutback = the backside LB plus the backside deep player. Missing or late roles (crack without replace, spill without fast force) should create the explosive runs.
3. **Play-action and RPO beat the defender whose key says "run" while his job says "pass".** These are the conflict apex, the quarters safety on #2 and the buzz safety. Use the measured bite (~1 yd vertical, ~2.3 yd lateral by 0.5 s on PA) as the baseline, scaled by an eye-discipline rating and traded off against run-flow speed: faster flowers bite more. Bite should not decay with PA frequency within a game.
4. **Unblocked is a key.** A lineman left alone (zone read, trap, influence, screen) must squeeze and look inside rather than chase upfield. An end crashing too early on option or trap gives up the play. Draw and screen are recognised from the OL "letting you go", and the answer is to retrace.
5. **Rush lanes and contain bind the pass rush.** Edges keep the QB inside, interior rushers push the pocket's front, and stunts are the only planned lane swap. A lane break (over-rush, lost contain) opens QB scrambles proportional to QB mobility. Spies mirror the QB rather than rush.

---

## 8. Gaps and suggested backlog items
- No public measurement of key truth rates or LB/safety read times. All are **C**. Tune against outcome targets: explosive run rate by coverage shell, PA EPA vs non-PA, RPO success vs one-high and two-high.
- X&O Labs quarters safety (Bryant), Lehigh "solo" and MatchQuarters "belly-key" are paywalled. Their content is only known from snippets.
- No sourced NFL-specific screen/draw recognition timing.
- **Suggested backlog items**:
  - (a) A **false-key tag table** per offensive run, PA and RPO concept (feeds rule 1 / §7.2).
  - (b) A **defensive call flag for spill vs box** per front, with the matching force/alley reassignment.
  - (c) A **crack-replace and "man-to-run" exchange** in the coverage data rows.
  - (d) An **option assignment table** (dive/QB/pitch per front and call, including scrape and gap exchange).
  - (e) An **eye-discipline vs run-flow trade-off** in the LB/safety ratings map, so the "fast but bites" archetype emerges.
  - (f) **QB-mobility-dependent contain rush** calls.
